// ==WindhawkMod==
// @id              explorer-translucent-menus
// @name            Explorer Translucent Menus
// @name:zh-CN      Explorer 上下文菜单半透明
// @description     Translucent materials and optional borderless classic context menus for File Explorer
// @description:zh-CN 对 Explorer 经典上下文菜单应用半透明材质
// @version         1.4.1
// @author          alkali210
// @github          https://github.com/alkali210
// @include         explorer.exe
// @architecture    x86-64
// @compilerOptions -ldwmapi -luxtheme -lgdi32 -ladvapi32 -lcomctl32 -lmsimg32
// @license         GPL-3.0-or-later
// ==/WindhawkMod==

// Source code is published under The GNU General Public License v3.0.
//
// For bug reports and feature requests, please open an issue here:
// https://github.com/ramensoftware/windhawk-mods/issues
//
// For pull requests, development takes place here:
// https://github.com/alkali210/my-windhawk-mods

// clang-format off
// ==WindhawkModReadme==
/*
# Explorer Translucent Menus

Apply translucent materials to classic Win32 popup menus in File Explorer.
Windows continues to provide menu items, layout, commands, keyboard navigation,
and shell extensions. Windows 11's modern context menu is left unchanged.

This is an Explorer-only, menu-focused alternative to the archived
[TranslucentFlyouts](https://github.com/ALTaleX531/TranslucentFlyouts) project.
It covers classic popup menus hosted by `explorer.exe`, including desktop and
File Explorer context menus. It leaves the main Explorer window background,
ordinary controls, and other processes unchanged.

## Screenshots

Materials in light and dark themes

![materials](https://raw.githubusercontent.com/alkali210/my-windhawk-mods/main/explorer-translucent-menus/screenshots/01-materials-v141.png)

Tint and transparency adjustments

![tint](https://raw.githubusercontent.com/alkali210/my-windhawk-mods/main/explorer-translucent-menus/screenshots/02-tint-transparency-v141.png)

Borders, submenus, hover highlights, and file tooltips

![Borders, submenus, custom hover highlight colors and corner radii, and a translucent file tooltip](https://raw.githubusercontent.com/alkali210/my-windhawk-mods/main/explorer-translucent-menus/screenshots/03-border-highlight-v141.png)

## Requirements

- Windows 11 22H2 or later (build 22621+), 64-bit.
- Desktop composition and Windows transparency effects enabled.
- No other renderer modifying the same Explorer menus.

To open a classic context menu on Windows 11, select **Show more options** or
use **Shift+F10**. Select **Native** to disable all hooks. For a temporary bypass,
enable **Hold Ctrl to bypass** in the settings, then hold **Ctrl** before opening
a menu.

## Materials and Tint

| Material | Tint opacity |
| --- | --- |
| Native | No modifications |
| Solid | Always opaque |
| Transparent | Adjustable, no blur |
| Acrylic | Adjustable tint over blur |
| Modern Acrylic | Adjustable tint color, fixed opacity |
| System Acrylic | Fixed Windows recipe |
| Mica / Mica Alt | Fixed Windows recipes |

Tint opacity changes the material, not text or icons. Theme selection controls
the light or dark palette.

**Match text and symbols to menu theme** is on by default. When **Menu theme**
is explicitly set to Light or Dark, menu text and symbols (including title bar
system command glyphs) use that palette even if another customization mixes
light and dark foreground colors. This includes Shell-drawn captions on the
desktop context menu, with distinct colors for disabled commands.
**Follow Windows** or turning this option off keeps native foreground colors.
Menu item icons are not recolored.

## Hover highlight

**Hover highlight color** accepts `#RRGGBB` (for example, `#FF6A00`),
`accent` to follow the Windows system accent color, or `auto` (default) to keep
the existing light and dark colors; invalid values also use those colors.
Opacity is adjustable separately.
The corner radius and inset are measured in device-independent pixels (DIP).
Enable **Align classic menu highlight margins** to expand the hover highlight
horizontally to the full item row on native Win32/UAH menus (such as the title
bar menu) so left and right margins match the top and bottom edges.
These settings have no effect when highlight opacity is 0 (native highlight).

When upgrading from a version without these groups, re-enter any custom
material, tint, theme, highlight, or click animation values. Windhawk stores
grouped settings under new keys. Settings outside the groups carry over.

## Appearance

**Corner style** controls the `DWM_WINDOW_CORNER_PREFERENCE` applied to
modified menus: **Square**, **Small rounded (`DWMWCP_ROUNDSMALL`, default)**, or
**Large rounded (`DWMWCP_ROUND`)**. Modified tooltips and InfoTips use
`DWMWCP_ROUNDSMALL` whenever rounded corners are enabled (even when menus use
`DWMWCP_ROUND`, matching Windows 11 XAML tooltips), and square corners when set
to **Square**.

Enable **Hide menu border** (enabled by default) to suppress the outline on
modified menus and tooltips completely. When **Hide menu border** is disabled,
**Menu border color** controls the outline: `native` (default) keeps the Windows
theme border, `accent` uses the Windows system accent color, and `#RRGGBB`
(for example, `#FF6A00`) draws a custom DWM border color. Hidden, accent, and
custom color modes suppress the inner GDI/UxTheme outline so there is no double
border, preserve menu dimensions, work with rounded or square corners, and
protect the DWM border attribute from later Shell/UxTheme updates while the
menu is tracked. Native mode and Ctrl bypass retain the complete Windows
appearance.

Enable **Apply material to title bar menu** to also style File Explorer's
window menu, opened by right-clicking the title bar or pressing `Alt+Space`.
It uses the same material, theme, border, corner, highlight, and mouse click
animation settings as context menus. Opening animations and keyboard command
activation remain native.

Enable **Apply material to file information tooltips** to give File Explorer's
file-list and desktop icon InfoTips the same material, tint, theme, corners,
and border setting.
Windows still supplies the text, layout, hover delay, and animations. A
tooltip keeps its material through the native fade-out.

Enable **Apply material to navigation pane label tooltips** to style the full
label that appears when you hover over a truncated name in File Explorer's
navigation pane. Windows still controls when and where the label opens and
how it dismisses. Other navigation, toolbar, and taskbar tooltips are unchanged.

Enable **Apply material to status bar view button tooltips** to style the
tooltips that appear when you hover over the Details and Large thumbnails
buttons in File Explorer's status bar. Other window and toolbar tooltips are
unchanged.

These four options are enabled by default on new installs and can be turned
off independently.

**Tooltip horizontal extra padding** and **Tooltip vertical extra padding** add
extra DPI-scaled inner padding (in DIP, 0–64, default 0) to modified file
InfoTips and status bar tooltips to approximate Windows 11 XAML tooltips (for
example, 4 horizontal and 2 vertical on top of the native theme margins).
Navigation pane in-place label tooltips keep native padding so their text stays
aligned over the truncated item.

Unloading or reloading the mod clears its state from existing tooltip windows
before they can be reused.

### Menu item click animation

Under **Hover highlight**, **Menu item click animation** offers three choices
after mouse selection:

| Choice | Behavior after clicking a command |
| --- | --- |
| Windows animation | Keep the system selection fade, including its possible black background |
| Close immediately | Dismiss without a selection fade |
| Recreate fade animation (default) | Fade a snapshot of the fully composited item (default 350 ms, configurable via **Click fade duration**) |

Replay captures the visible hover appearance before the pressed-state paint,
including the material, text, and icons. The fade is clipped to the custom
highlight even when Windows drew the item offscreen. The non-interactive
overlay runs on a separate thread, so menu command delivery does not wait
for it to show or finish the fade. By default, a new click fade replaces an
earlier one; enable **Allow overlapping click fades** (off by default) to let
multiple fades play at the same time (useful with longer fade durations).
It respects Windows' selection-fade and UI-effects settings and never changes
global animation preferences.

Instant and Replay use the tracked root menu's `MNS_NOTIFYBYPOS` style for
command notifications and return values, including selections in submenus.

Legacy icon repair converts copied RGB bitmaps to premultiplied alpha. Optional
background removal clears only matching corner-connected white, black, or
magenta regions. Disable background removal for icons with intentional borders.
Transfers that declare per-pixel alpha, and bitmaps with ambiguous partial
alpha, retain the original GDI behavior. The mod does not guess whether an
existing alpha bitmap is straight or premultiplied.

## Scope and rendering approach

This mod keeps the Shell's immersive owner-draw enabled and preserves native
menu layout, commands, and shell extensions. Effects are scoped to supported
classic popups while a menu is tracked. Preparation validates resources before
applying effects and exposes the popup to drawing hooks only after commit.
Only successful state changes are recorded for cleanup. Memory DCs are left
to Windows unless they match the exact target of a synchronous Shell
`WM_DRAWITEM` or native popup drawing message. This preserves the native
opening animation for menus drawn offscreen, including scrollbar context menus.
GDI and UxTheme hooks are installed in Explorer, but forward to Windows outside
a tracked menu. The scope is the popup effect, rather than a replacement for
Explorer's overall interface rendering.

[Translucent Windows](https://windhawk.net/mods/translucent-windows) and
[Win32 UI Modernizer](https://windhawk.net/mods/win32-ui-modernizer) already
offer translucent classic menus. Translucent Windows shares background-effect
configuration between windows and flyouts, with menu drawing integrated into
its broader theme-rendering path. Win32 UI Modernizer lets users disable its
Explorer section and other general features, but its modern menu modes disable
immersive owner-draw and also modernize ComboBox dropdowns.

The purpose of this separate implementation is to provide a dedicated popup
renderer that retains the Shell's owner-draw path and can accompany a separate
Explorer background renderer. Restricting process targets or adding material
presets alone does not provide that rendering behavior. An equivalent mode in
a broader UI mod would need to isolate menu rendering and preserve immersive
owner-draw as well.

## Compatibility

Do not enable this mod alongside another renderer modifying the same Explorer menus.

- **Translucent Windows:** disable **Windows theme custom rendering** and **Flyout effects** to remove its direct flyout rendering.
- **Win32 UI Modernizer:** set **Menus and dropdowns** to **Native (no modernization)**.

Other enabled features may still affect Explorer's shared drawing paths.
To continue using those mods in other applications while avoiding their Explorer hooks,
exclude `explorer.exe` from their targets.

This mod leaves Explorer's main window backdrop untouched and can complement ExplorerBlurMica.
If the selected menu theme is opposite to the system color theme, and ExplorerBlurMica is used, then a mismatch between menu symbols (arrows, dots) and text may be observed in the explorer main window.

Compatible with WinUI Context Menu Animation (disable Fade-in and enable
Translucent Windows compatibility mode).

Including other processes (such as `taskmgr.exe`) can also apply the effects of this
mod to the Win32 menus of those processes. However, this mod is designed for
`explorer.exe` and has not been extensively tested with other processes.

The implementation uses version-dependent Windows interfaces: the composition
attribute exports, UxTheme ordinal 74, the DarkMode::Menu theme, native menu
layout, activation and drawing messages, and Shell window properties. It does not
read private Shell item structures, patch instructions, download symbols, or
replace the menu loop.

## Troubleshooting

Enable log output in Windhawk's Advanced tab to record menu preparation,
material and border application results, native fallback reasons, and cleanup.
There is no separate logging setting in this mod. Native mode registers no
menu hooks, so it reports initialization rather than individual menu openings.

For the title bar option, the initialization line reports `titleBarMenu=1`
when enabled. Look for `Title bar menu` owner, entry, and system-menu lines,
followed by the material result. With Windhawk logging disabled, these lines
are not emitted even if the mod is loaded.

For file-list and desktop icon InfoTips, look for `fileInfoTips=1` at
initialization and a `File InfoTip` line when a tooltip receives the material.
For truncated navigation labels, look for `navigationTooltips=1` and a
`Navigation label tooltip` line.
For status bar view button tooltips, look for `statusBarTooltips=1` and a
`Status bar tooltip` line.
The `Material ... applied=1` log means DWM accepted the backdrop settings;
it does not confirm that the native tooltip background was cleared.

## Credits and license

Informed by [TranslucentFlyouts](https://github.com/ALTaleX531/TranslucentFlyouts),
[Translucent Windows](https://windhawk.net/mods/translucent-windows), and
[Custom Cached Context Menu](https://github.com/Bolt-Scripts/custom-cached-context-menu).
This implementation is distributed under GPL-3.0-or-later.

*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- materialsAndTint:
    - backgroundEffect: acrylic
      $name: Background material
      $name:zh-CN: 背景材质
      $description: Applies only to classic Explorer popup menus. Native disables all modifications.
      $description:zh-CN: 仅适用于文件资源管理器经典弹出菜单。选择“原生”将禁用所有修改。
      $options:
      - none: Native
      - solid: Solid
      - transparent: Transparent
      - acrylic: Acrylic (adjustable tint)
      - modern-acrylic: Modern Acrylic
      - system: System Acrylic
      - mica: Mica
      - mica-alt: Mica Alt
      $options:zh-CN:
      - none: 原生
      - solid: 纯色
      - transparent: 透明
      - acrylic: Acrylic（可调色调）
      - modern-acrylic: Modern Acrylic
      - system: System Acrylic
      - mica: Mica
      - mica-alt: Mica Alt
    - theme: auto
      $name: Menu theme
      $name:zh-CN: 菜单主题
      $description: Select the palette for modified menus.
      $description:zh-CN: 为已修改的菜单选择配色主题。
      $options:
      - auto: Follow Windows
      - light: Light
      - dark: Dark
      $options:zh-CN:
      - auto: 跟随 Windows
      - light: 浅色
      - dark: 深色
    - matchMenuForeground: true
      $name: Match text and symbols to menu theme
      $name:zh-CN: 使文字和符号与菜单主题匹配
      $description: Use the selected Light or Dark palette for menu text and system symbols, including title bar menu glyphs. Follow Windows keeps native colors. Menu item icons are unchanged.
      $description:zh-CN: 使用所选的浅色或深色配色绘制菜单文字和系统符号（包括标题栏菜单字形）。选择“跟随 Windows”时保留原生颜色。菜单项图标不受影响。
    - tintOpacity: 35
      $name: Tint opacity
      $name:zh-CN: 色调不透明度
      $description: 0-100. Applies to Acrylic and Transparent.
      $description:zh-CN: 0-100。适用于 Acrylic 和透明材质。
    - lightTint: "#F5F5F5"
      $name: Light tint color
      $name:zh-CN: 浅色主题色调颜色
      $description: "#RRGGBB color for Solid, Transparent, Acrylic and Modern Acrylic in the light theme."
      $description:zh-CN: "浅色主题下用于纯色、透明、Acrylic 和 Modern Acrylic 的 #RRGGBB 颜色值。"
    - darkTint: "#202020"
      $name: Dark tint color
      $name:zh-CN: 深色主题色调颜色
      $description: "#RRGGBB color for Solid, Transparent, Acrylic and Modern Acrylic in the dark theme."
      $description:zh-CN: "深色主题下用于纯色、透明、Acrylic 和 Modern Acrylic 的 #RRGGBB 颜色值。"
  $name: Materials and Tint
  $name:zh-CN: 材质与色调
- hoverHighlight:
    - highlightOpacity: 28
      $name: Hover highlight opacity
      $name:zh-CN: 悬停高亮不透明度
      $description: 1-100 for the custom highlight. Set to 0 to use the native highlight.
      $description:zh-CN: 1-100 用于自定义高亮。设为 0 以使用原生高亮。
    - highlightColor: auto
      $name: Hover highlight color
      $name:zh-CN: 悬停高亮颜色
      $description: "#RRGGBB for both themes, accent for the Windows accent color, or auto for the default light and dark colors. Applies only to the custom highlight."
      $description:zh-CN: "同时用于浅色和深色主题的 #RRGGBB 颜色值，填写 accent 使用 Windows 系统强调色，或填写 auto 使用默认的浅色和深色颜色。仅适用于自定义高亮。"
    - highlightRadius: 4
      $name: Hover highlight corner radius
      $name:zh-CN: 悬停高亮圆角半径
      $description: Non-negative DIP, scaled with display DPI. Set to 0 for square corners.
      $description:zh-CN: 非负 DIP 值，随显示器 DPI 缩放。设为 0 表示直角。
    - highlightInset: 0
      $name: Hover highlight inset
      $name:zh-CN: 悬停高亮内边距
      $description: Non-negative DIP on all sides, scaled with display DPI. A large inset can hide the highlight.
      $description:zh-CN: 四周的非负 DIP 值，随显示器 DPI 缩放。过大的内边距可能会隐藏高亮。
    - alignUahHighlight: true
      $name: Align classic menu highlight margins
      $name:zh-CN: 对齐经典菜单悬停高亮边距
      $description: Expand the hover highlight horizontally on native Win32 menus (such as the title bar menu) so left and right margins match the top and bottom edges.
      $description:zh-CN: 在原生 Win32 菜单（例如标题栏菜单）上水平扩展悬停高亮，使左右边距与上下边距对齐。
    - selectionFade: replay
      $name: Menu item click animation
      $name:zh-CN: 菜单项点击动画
      $description: Applies to modified menus only. Native can briefly show a black background; Replay fades a snapshot of the composited item. Menu opening animations are unchanged.
      $description:zh-CN: 仅适用于已修改的菜单。“Windows 动画”可能会短暂出现黑色背景；“重现淡出动画”会对合成后的菜单项快照执行淡出效果。菜单打开动画不受影响。
      $options:
      - native: Windows animation (may show black background)
      - instant: Close immediately
      - replay: Recreate fade animation
      $options:zh-CN:
      - native: Windows 动画（可能出现黑色背景）
      - instant: 立即关闭
      - replay: 重现淡出动画
    - selectionFadeDuration: 350
      $name: Click fade duration (ms)
      $name:zh-CN: 点击淡出动画时长（毫秒）
      $description: Duration in milliseconds for Recreate fade animation (50-2000, default 350). Set to 0 to use the default 350 ms.
      $description:zh-CN: “重现淡出动画”的持续时间，单位为毫秒（50-2000，默认 350）。设为 0 时使用默认 350 毫秒。
    - selectionFadeMultiple: false
      $name: Allow overlapping click fades
      $name:zh-CN: 允许多个点击淡出动画同时存在
      $description: Allow multiple Recreate fade animations to play simultaneously instead of replacing the previous one. Useful with long fade durations.
      $description:zh-CN: 允许多个“重现淡出动画”同时播放，而不是在新的点击开始时截断上一个动画。适合配合较长的淡出时长使用。
  $name: Hover highlight
  $name:zh-CN: 悬停高亮
- cornerStyle: small
  $name: Corner style
  $name:zh-CN: 圆角样式
  $description: Corner rounding for modified menus. Tooltips use small rounded corners (DWMWCP_ROUNDSMALL) when rounded corners are enabled, even if menus use DWMWCP_ROUND.
  $description:zh-CN: 已修改菜单的圆角样式。启用圆角时，即使菜单选择 DWMWCP_ROUND，Tooltip 仍使用小圆角（DWMWCP_ROUNDSMALL）。
  $options:
  - none: Square (DWMWCP_DONOTROUND)
  - small: Small rounded (DWMWCP_ROUNDSMALL)
  - round: Large rounded (DWMWCP_ROUND)
  $options:zh-CN:
  - none: 直角（DWMWCP_DONOTROUND）
  - small: 小圆角（DWMWCP_ROUNDSMALL）
  - round: 大圆角（DWMWCP_ROUND）
- hideMenuBorder: true
  $name: Hide menu border
  $name:zh-CN: 隐藏菜单边框
  $description: Suppress the outline on modified menus and tooltips without changing their size. When enabled, Menu border color is ignored.
  $description:zh-CN: 隐藏已修改菜单和 Tooltip 的外边框，且不改变其尺寸。启用时将忽略菜单边框颜色设置。
- borderColor: native
  $name: Menu border color
  $name:zh-CN: 菜单边框颜色
  $description: "Used when Hide menu border is disabled: native to keep the Windows border, accent for the Windows accent color, or #RRGGBB for a custom DWM border color. Applies to modified menus and tooltips."
  $description:zh-CN: "关闭“隐藏菜单边框”时生效：填写 native 保留 Windows 原生边框，accent 使用 Windows 系统强调色，或填写 #RRGGBB 使用自定义 DWM 边框颜色。适用于已修改的菜单和 Tooltip。"
- styleWindowMenu: true
  $name: Apply material to title bar menu
  $name:zh-CN: 对标题栏菜单应用材质
  $description: Apply the same appearance and mouse click animation settings to File Explorer's title bar menu (right-click or Alt+Space).
  $description:zh-CN: 将相同的外观和鼠标点击动画设置应用于文件资源管理器的标题栏菜单（右键点击或按 Alt+Space）。
- styleFileInfoTips: true
  $name: Apply material to file information tooltips
  $name:zh-CN: 对文件信息 Tooltip 应用材质
  $description: Use the menu material, tint, theme, corners and border setting for file-list and desktop icon tooltips.
  $description:zh-CN: 将菜单的材质、色调、主题、圆角和边框设置应用于文件列表和桌面图标的 Tooltip。
- styleNavigationTooltips: true
  $name: Apply material to navigation pane label tooltips
  $name:zh-CN: 对导航窗格标签 Tooltip 应用材质
  $description: Style the full labels that appear when hovering over truncated item names in File Explorer's navigation pane. Other navigation and toolbar tooltips are unchanged.
  $description:zh-CN: 为悬停在文件资源管理器导航窗格中被截断的项目名称上时显示的完整标签应用样式。其他导航和工具栏 Tooltip 保持不变。
- styleStatusBarTooltips: true
  $name: Apply material to status bar view button tooltips
  $name:zh-CN: 对状态栏视图切换按钮 Tooltip 应用材质
  $description: Style the tooltips that appear when hovering over the Details and Large thumbnails view buttons in File Explorer's status bar. Other window and toolbar tooltips are unchanged.
  $description:zh-CN: 为悬停在文件资源管理器状态栏的详细信息和大缩略图视图切换按钮上时显示的 Tooltip 应用样式。其他窗口和工具栏 Tooltip 保持不变。
- tooltipPaddingX: 0
  $name: Tooltip horizontal extra padding (DIP)
  $name:zh-CN: Tooltip 水平额外边距（DIP）
  $description: Extra left and right inner padding in DIP (0-64, default 0) for modified file InfoTips and status bar tooltips. Navigation pane in-place label tooltips keep native padding.
  $description:zh-CN: 为已修改的文件信息 Tooltip 和状态栏按钮 Tooltip 添加左右额外内边距（DIP，0-64，默认 0）。导航窗格原地标签 Tooltip 保持原生边距。
- tooltipPaddingY: 0
  $name: Tooltip vertical extra padding (DIP)
  $name:zh-CN: Tooltip 垂直额外边距（DIP）
  $description: Extra top and bottom inner padding in DIP (0-64, default 0) for modified file InfoTips and status bar tooltips. Navigation pane in-place label tooltips keep native padding.
  $description:zh-CN: 为已修改的文件信息 Tooltip 和状态栏按钮 Tooltip 添加上下额外内边距（DIP，0-64，默认 0）。导航窗格原地标签 Tooltip 保持原生边距。
- repairIcons: true
  $name: Repair legacy icon transparency
  $name:zh-CN: 修复旧版图标透明度
  $description: Convert copied legacy RGB icons to premultiplied alpha without modifying the source bitmaps.
  $description:zh-CN: 将复制的旧版 RGB 图标转换为预乘 Alpha，而不修改源位图。
- removeIconBackground: true
  $name: Remove legacy icon backgrounds
  $name:zh-CN: 移除旧版图标背景
  $description: Remove corner-connected white, black, or magenta backgrounds. Disable for icons with intentional solid borders.
  $description:zh-CN: 移除与边角相连的白色、黑色或品红色背景。如果图标本身带有实色边框，请禁用此选项。
- ctrlBypass: false
  $name: Hold Ctrl to bypass
  $name:zh-CN: 按住 Ctrl 键临时绕过
  $description: Hold Ctrl before opening a menu to keep its complete native appearance and behavior.
  $description:zh-CN: 打开菜单前按住 Ctrl 键，以保留完整的原生外观和行为。
*/
// ==/WindhawkModSettings==
// clang-format on

#include <commctrl.h>
#include <dwmapi.h>
#include <uxtheme.h>
#include <vsstyle.h>
#include <vssym32.h>
#include <windows.h>
#include <algorithm>
#include <atomic>
#include <cmath>
#include <cwchar>
#include <memory>
#include <new>

#include <windhawk_utils.h>

// Keep logging transparent to callers of the hooked Windows APIs. Wh_Log
// supplies Windhawk's enable switch and lazy argument evaluation.
#define ETM_LOG(...)                       \
    do {                                   \
        DWORD savedError = GetLastError(); \
        Wh_Log(__VA_ARGS__);               \
        SetLastError(savedError);          \
    } while (false)

namespace etm {

// MENU_POPUPITEM_FOCUSABLE from the Windows 11 SDK. Windhawk 1.7.3 ships
// an older vsstyle.h that stops at MENU_SYSTEMRESTORE.
constexpr int kPopupItemFocusable = 27;
constexpr int kPopupItemKeyboardFocus = 26;
enum class Material {
    Native,
    Solid,
    Transparent,
    Acrylic,
    ModernAcrylic,
    SystemAcrylic,
    Mica,
    MicaAlt
};

enum class SelectionFade { Native, Instant, Replay };

constexpr DWORD kDefaultSelectionReplayDuration = 350;
constexpr DWORD kMinSelectionReplayDuration = 50;
constexpr DWORD kMaxSelectionReplayDuration = 2000;

DWORD ParseSelectionFadeDuration(int value) {
    if (value <= 0)
        return kDefaultSelectionReplayDuration;
    if (value < static_cast<int>(kMinSelectionReplayDuration))
        return kMinSelectionReplayDuration;
    if (value > static_cast<int>(kMaxSelectionReplayDuration))
        return kMaxSelectionReplayDuration;
    return static_cast<DWORD>(value);
}

SelectionFade ParseSelectionFade(PCWSTR value) {
    if (value && !_wcsicmp(value, L"native"))
        return SelectionFade::Native;
    if (value && !_wcsicmp(value, L"instant"))
        return SelectionFade::Instant;
    return SelectionFade::Replay;
}

enum class CornerStyle { Square, Small, Round };

CornerStyle ParseCornerStyle(PCWSTR value) {
    if (value && !_wcsicmp(value, L"none"))
        return CornerStyle::Square;
    if (value && !_wcsicmp(value, L"round"))
        return CornerStyle::Round;
    return CornerStyle::Small;
}

DWORD CornerPreference(CornerStyle style, bool tooltip) {
    switch (style) {
        case CornerStyle::Square:
            return DWMWCP_DONOTROUND;
        case CornerStyle::Round:
            return tooltip ? DWMWCP_ROUNDSMALL : DWMWCP_ROUND;
        case CornerStyle::Small:
        default:
            return DWMWCP_ROUNDSMALL;
    }
}

PCWSTR MaterialName(Material material) {
    constexpr PCWSTR names[] = {
        L"native",         L"solid",          L"transparent", L"acrylic",
        L"modern-acrylic", L"system-acrylic", L"mica",        L"mica-alt"};
    unsigned index = static_cast<unsigned>(material);
    return index < ARRAYSIZE(names) ? names[index] : L"unknown";
}

Material ParseMaterial(PCWSTR value) {
    if (!value)
        return Material::Acrylic;
    struct Choice {
        PCWSTR name;
        Material value;
    };
    constexpr Choice choices[] = {{L"none", Material::Native},
                                  {L"solid", Material::Solid},
                                  {L"transparent", Material::Transparent},
                                  {L"acrylic", Material::Acrylic},
                                  {L"modern-acrylic", Material::ModernAcrylic},
                                  {L"system", Material::SystemAcrylic},
                                  {L"mica", Material::Mica},
                                  {L"mica-alt", Material::MicaAlt}};
    for (auto choice : choices)
        if (!_wcsicmp(value, choice.name))
            return choice.value;
    return Material::Acrylic;
}
bool IsSystemMaterial(Material value) {
    return value == Material::SystemAcrylic || value == Material::Mica ||
           value == Material::MicaAlt;
}
int ClampPercent(int value) {
    return value < 0 ? 0 : value > 100 ? 100 : value;
}
COLORREF ParseRgbColor(PCWSTR value, COLORREF fallback) {
    if (!value)
        return fallback;
    if (*value == L'#')
        ++value;
    if (wcslen(value) != 6)
        return fallback;
    for (unsigned i = 0; i < 6; ++i)
        if (!((value[i] >= L'0' && value[i] <= L'9') ||
              (value[i] >= L'a' && value[i] <= L'f') ||
              (value[i] >= L'A' && value[i] <= L'F')))
            return fallback;
    unsigned rgb = wcstoul(value, nullptr, 16);
    return RGB((rgb >> 16) & 255, (rgb >> 8) & 255, rgb & 255);
}

void ParseHighlightColorSetting(PCWSTR value, COLORREF& color, bool& useAccent) {
    if (value && !_wcsicmp(value, L"accent")) {
        color = CLR_INVALID;
        useAccent = true;
        return;
    }
    useAccent = false;
    color = ParseRgbColor(value, CLR_INVALID);
}

enum class BorderMode { Native, Hidden, Custom, Accent };

void ParseBorderColorSetting(bool hideMenuBorder,
                             PCWSTR value,
                             BorderMode& mode,
                             COLORREF& color) {
    color = CLR_INVALID;
    if (hideMenuBorder) {
        mode = BorderMode::Hidden;
        return;
    }
    if (!value || !*value || !_wcsicmp(value, L"native") ||
        !_wcsicmp(value, L"auto")) {
        mode = BorderMode::Native;
        return;
    }
    if (!_wcsicmp(value, L"accent")) {
        mode = BorderMode::Accent;
        return;
    }
    COLORREF parsed = ParseRgbColor(value, CLR_INVALID);
    if (parsed != CLR_INVALID) {
        mode = BorderMode::Custom;
        color = parsed;
        return;
    }
    mode = BorderMode::Native;
}

constexpr int kMaxTooltipPadding = 64;

int ClampTooltipPadding(int value) {
    return value < 0 ? 0 : value > kMaxTooltipPadding ? kMaxTooltipPadding : value;
}

struct Settings {
    CornerStyle cornerStyle = CornerStyle::Small;
    bool ctrlBypass;
    Material material = Material::Acrylic;
    int tintOpacity = 35;
    COLORREF lightTint = RGB(245, 245, 245);
    COLORREF darkTint = RGB(32, 32, 32);
    int theme = 0;  // 0=auto, 1=light, 2=dark
    bool matchMenuForeground = true;
    int highlightOpacity = 28;
    COLORREF highlightColor = CLR_INVALID;  // Default color for the popup theme.
    bool highlightUseAccent = false;
    int highlightRadius = 4;
    int highlightInset = 0;
    bool alignUahHighlight = false;
    bool repairIcons = true;
    bool removeIconBackground = true;
    BorderMode borderMode = BorderMode::Native;
    COLORREF borderColor = CLR_INVALID;
    bool styleWindowMenu = false;
    bool styleFileInfoTips = false;
    bool styleNavigationTooltips = false;
    bool styleStatusBarTooltips = false;
    int tooltipPaddingX = 0;
    int tooltipPaddingY = 0;
    SelectionFade selectionFade = SelectionFade::Replay;
    DWORD selectionFadeDuration = kDefaultSelectionReplayDuration;
    bool selectionFadeMultiple = false;

    bool SuppressNativeBorder() const { return borderMode != BorderMode::Native; }
    bool MatchMenuForeground() const { return matchMenuForeground && theme != 0; }
    bool StyleTooltips() const {
        return styleFileInfoTips || styleNavigationTooltips || styleStatusBarTooltips;
    }
    bool HasTooltipPadding() const {
        return tooltipPaddingX > 0 || tooltipPaddingY > 0;
    }
};
SRWLOCK g_settingsLock = SRWLOCK_INIT;
Settings g_settings{};  // Synchronized by g_settingsLock for hot updates.

Settings ReadSettings() {
    AcquireSRWLockShared(&g_settingsLock);
    Settings snapshot = g_settings;
    ReleaseSRWLockShared(&g_settingsLock);
    return snapshot;
}
std::atomic<bool> g_stopping{false};
std::atomic<unsigned> g_calls{0};
struct CallGuard {
    CallGuard() { g_calls.fetch_add(1, std::memory_order_acquire); }
    ~CallGuard() { g_calls.fetch_sub(1, std::memory_order_release); }
};
using GetThemeClass_t = HRESULT(WINAPI*)(HTHEME, LPWSTR, int);
GetThemeClass_t g_getThemeClass = nullptr;
decltype(&TrackPopupMenu) g_trackPopupMenu = nullptr;
decltype(&TrackPopupMenuEx) g_trackPopupMenuEx = nullptr;
decltype(&CreateWindowExW) g_createWindowEx = nullptr;
SRWLOCK g_surfaceSubclassLock = SRWLOCK_INIT;
decltype(&DrawThemeBackground) g_drawThemeBackground = nullptr;
decltype(&DrawThemeBackgroundEx) g_drawThemeBackgroundEx = nullptr;
decltype(&DrawThemeText) g_drawThemeText = nullptr;
decltype(&DrawThemeTextEx) g_drawThemeTextEx = nullptr;
decltype(&CreateCompatibleDC) g_createCompatibleDC = nullptr;
decltype(&DeleteDC) g_deleteDC = nullptr;
decltype(&DrawTextW) g_drawText = nullptr;
decltype(&FillRect) g_fillRect = nullptr;
decltype(&BitBlt) g_bitBlt = nullptr;
decltype(&StretchBlt) g_stretchBlt = nullptr;
decltype(&AlphaBlend) g_alphaBlend = nullptr;
decltype(&DwmSetWindowAttribute) g_dwmSetWindowAttribute = nullptr;

// Optional user32 composition exports. These are undocumented, unlike the
// system-backdrop alternative; no offsets or symbol lookups are used.
struct AccentPolicy {
    int state;
    int flags;
    DWORD
    color;  // AABBGGRR, not COLORREF with an opacity applied to the window.
    int animation;
};
struct CompositionData {
    int attribute;
    void* data;
    SIZE_T size;
};
using CompositionAttribute_t = BOOL(WINAPI*)(HWND, CompositionData*);
CompositionAttribute_t g_setComposition = nullptr;
CompositionAttribute_t g_getComposition = nullptr;

bool NeedsFullReload(const Settings& current, const Settings& next) {
    if (current.material == Material::Native &&
        next.material == Material::Native)
        return false;
    if (current.material == Material::Native ||
        next.material == Material::Native)
        return true;
    if (!IsSystemMaterial(next.material) && !g_setComposition)
        return true;
    if (current.MatchMenuForeground() != next.MatchMenuForeground())
        return true;
    if (current.styleWindowMenu != next.styleWindowMenu)
        return true;
    if (current.StyleTooltips() != next.StyleTooltips())
        return true;
    return false;
}

bool ApplyHotSettings(const Settings& next) {
    AcquireSRWLockExclusive(&g_settingsLock);
    const bool reload = NeedsFullReload(g_settings, next);
    if (!reload)
        g_settings = next;
    ReleaseSRWLockExclusive(&g_settingsLock);
    return !reload;
}
constexpr UINT kUahDrawMenu = 0x0091;
constexpr UINT kUahDrawMenuItem = 0x0092;
constexpr UINT kUahNcPaintMenuPopup = 0x0095;
constexpr UINT kMenuGetHandle = 0x01e1;  // MN_GETHMENU
constexpr UINT kMenuSizeWindow = 0x01e2;
constexpr UINT kMenuButtonDown = 0x01ed;  // MN_BUTTONDOWN
constexpr UINT kMenuButtonUp = 0x01ef;    // MN_BUTTONUP
thread_local unsigned t_textDepth = 0;
thread_local unsigned t_observerDepth = 0;
thread_local unsigned t_bitmapDepth = 0;
thread_local unsigned t_bypassDepth = 0;
struct BitmapGuard {
    BitmapGuard() { ++t_bitmapDepth; }
    ~BitmapGuard() { --t_bitmapDepth; }
};
struct ObserverGuard {
    ObserverGuard() { ++t_observerDepth; }
    ~ObserverGuard() { --t_observerDepth; }
};
struct TextGuard {
    TextGuard() { ++t_textDepth; }
    ~TextGuard() { --t_textDepth; }
};

// The highlight paint and replay mask must use the same DPI-scaled shape.
struct HighlightGeometry {
    int width;
    int height;
    float inset;
    float radius;

    bool Empty() const {
        return inset * 2 >= width || inset * 2 >= height;
    }

    float Coverage(int x, int y) const {
        float px = x + 0.5f, py = y + 0.5f;
        if (radius == 0) {
            return px >= inset && px < width - inset &&
                           py >= inset && py < height - inset
                       ? 1.0f
                       : 0.0f;
        }
        float cx = px < inset + radius ? inset + radius
                   : px > width - inset - radius ? width - inset - radius
                                                 : px;
        float cy = py < inset + radius ? inset + radius
                   : py > height - inset - radius ? height - inset - radius
                                                  : py;
        float dx = px - cx, dy = py - cy;
        if (dx == 0 && dy == 0)
            return 1.0f;
        float coverage = radius + 0.5f - std::sqrt(dx * dx + dy * dy);
        return coverage < 0 ? 0 : coverage > 1 ? 1 : coverage;
    }
};

HighlightGeometry GetHighlightGeometry(const Settings& settings,
                                       int width,
                                       int height,
                                       UINT dpi) {
    if (!dpi)
        dpi = 96;
    LONGLONG insetPixels =
        (static_cast<LONGLONG>(settings.highlightInset) * dpi + 48) / 96;
    LONGLONG radiusPixels =
        (static_cast<LONGLONG>(settings.highlightRadius) * dpi + 48) / 96;
    float halfSide = static_cast<float>(width < height ? width : height) / 2;
    float inset = static_cast<float>(insetPixels);
    if (inset > halfSide)
        inset = halfSide;
    float radius = static_cast<float>(radiusPixels);
    if (radius > halfSide - inset)
        radius = halfSide - inset;
    return {width, height, inset, radius};
}

HighlightGeometry GetHighlightGeometry(int width, int height, UINT dpi) {
    return GetHighlightGeometry(ReadSettings(), width, height, dpi);
}

enum class ReplayHighlightSpace { None, Screen, Item };

struct Backdrop {
    HWND hwnd;
    bool blurChanged;
    bool frameChanged;
    bool backdropChanged;
    bool cornerChanged;
    bool darkChanged;
    bool dark;
    bool haveBackdrop;
    bool haveCorner;
    bool haveDark;
    DWORD oldBackdrop;
    DWORD oldCorner;
    DWORD appliedCorner;
    BOOL oldDark;
    COLORREF oldBorderColor;
    COLORREF appliedBorderColor;
    bool haveBorderColor;
    bool borderManaged;
    bool borderColorChanged;
    AccentPolicy oldAccent;
    bool haveAccent;
    bool accentChanged;
    bool applying;
};

// POD TLS only. In particular, nothing runs a destructor at process shutdown.
struct SelectionReplay;
struct Popup : Backdrop {
    HMENU menu;
    HBRUSH oldBrush;
    HTHEME palette;
    bool brushChanged;
    bool active;
    bool subclassed;
    bool preparing;
    bool layingOut;
    RECT replayHighlightRect;
    UINT replayHighlightItemId;
    ReplayHighlightSpace replayHighlightSpace;
    RECT windowMenuRow;  // Selected UAH item in popup client coordinates.
    UINT windowMenuRowId;
    SelectionReplay* clickReplay;
    UINT replayPosition;
    COLORREF accentColor;
    bool haveAccentColor;
};

// Replay helpers preserve last error. Capture runs on the popup's owning
// thread in physical screen coordinates. Submit takes ownership after native
// dismissal, without waiting for the worker to present the bitmap.
// Stop is terminal and must run outside the replay worker, before mod unload.
struct SelectionReplay {
    RECT screenRect;
    HBITMAP bitmap;
    SelectionReplay* next;
};

constexpr size_t kMaxSelectionReplays = 8;
constexpr PCWSTR kSelectionReplayClass =
    L"ExplorerTranslucentMenus.SelectionReplay";
SRWLOCK g_selectionReplayLock = SRWLOCK_INIT;
HANDLE g_selectionReplayThread = nullptr;
HANDLE g_selectionReplayStop = nullptr;
HANDLE g_selectionReplayRequest = nullptr;
bool g_selectionReplayStopping = false;  // Protected by the SRW lock.
std::atomic<SelectionReplay*> g_selectionReplayPending{nullptr};

struct SelectionReplayErrorGuard {
    DWORD error = GetLastError();
    ~SelectionReplayErrorGuard() { SetLastError(error); }
};
struct SelectionReplayLockGuard {
    SelectionReplayLockGuard() {
        AcquireSRWLockExclusive(&g_selectionReplayLock);
    }
    ~SelectionReplayLockGuard() {
        ReleaseSRWLockExclusive(&g_selectionReplayLock);
    }
};

void DiscardSelectionReplay(SelectionReplay* replay) {
    SelectionReplayErrorGuard errorGuard;
    if (!replay)
        return;
    if (replay->bitmap)
        DeleteObject(replay->bitmap);
    HeapFree(GetProcessHeap(), 0, replay);
}

void DiscardSelectionReplayList(SelectionReplay* head) {
    while (head) {
        SelectionReplay* next = head->next;
        head->next = nullptr;
        DiscardSelectionReplay(head);
        head = next;
    }
}

SelectionReplay* ReverseSelectionReplayList(SelectionReplay* head) {
    SelectionReplay* reversed = nullptr;
    while (head) {
        SelectionReplay* next = head->next;
        head->next = reversed;
        reversed = head;
        head = next;
    }
    return reversed;
}

struct SelectionReplaySurface {
    HWND hwnd = nullptr;
    HDC dc = nullptr;
    HGDIOBJ oldBitmap = nullptr;
    SelectionReplay* replay = nullptr;
    ULONGLONG started = 0;
    ULONGLONG order = 0;
    DWORD duration = kDefaultSelectionReplayDuration;
    BYTE alpha = 255;
};

void ClearSelectionReplaySurface(SelectionReplaySurface& surface) {
    if (surface.hwnd && IsWindow(surface.hwnd))
        DestroyWindow(surface.hwnd);
    if (surface.dc) {
        if (surface.oldBitmap)
            SelectObject(surface.dc, surface.oldBitmap);
        DeleteDC(surface.dc);
    }
    // The bitmap is never deleted while selected into a DC.
    DiscardSelectionReplay(surface.replay);
    surface = {};
}

LRESULT CALLBACK SelectionReplayWindowProc(HWND hwnd, UINT message,
                                          WPARAM wParam, LPARAM lParam) {
    switch (message) {
        case WM_NCHITTEST:
            return HTTRANSPARENT;
        case WM_MOUSEACTIVATE:
            return MA_NOACTIVATE;
        case WM_ERASEBKGND:
            return 1;
        case WM_PAINT:
            ValidateRect(hwnd, nullptr);
            return 0;
        case WM_CLOSE:
            return 0;
        case WM_DISPLAYCHANGE:
            // Coordinates/pixels are no longer trustworthy after a mode change.
            DestroyWindow(hwnd);
            return 0;
    }
    return DefWindowProcW(hwnd, message, wParam, lParam);
}

bool PresentSelectionReplay(const SelectionReplaySurface& surface,
                            const SelectionReplay* replay, BYTE alpha) {
    POINT destination{replay->screenRect.left, replay->screenRect.top};
    POINT source{};
    SIZE size{replay->screenRect.right - replay->screenRect.left,
              replay->screenRect.bottom - replay->screenRect.top};
    // The captured pixels are premultiplied; only overall opacity changes here.
    BLENDFUNCTION blend{AC_SRC_OVER, 0, alpha, AC_SRC_ALPHA};
    return UpdateLayeredWindow(surface.hwnd, nullptr, &destination, &size,
                               surface.dc, &source, 0, &blend, ULW_ALPHA) != FALSE;
}

bool CreateSelectionReplaySurface(HINSTANCE instance, SelectionReplay* replay,
                                  SelectionReplaySurface& surface) {
    surface.replay = replay;
    surface.dc = CreateCompatibleDC(nullptr);
    if (!surface.dc)
        return false;
    surface.oldBitmap = SelectObject(surface.dc, replay->bitmap);
    if (!surface.oldBitmap || surface.oldBitmap == HGDI_ERROR) {
        surface.oldBitmap = nullptr;
        return false;
    }
    surface.hwnd = CreateWindowExW(
        WS_EX_LAYERED | WS_EX_TRANSPARENT | WS_EX_TOOLWINDOW | WS_EX_NOACTIVATE |
            WS_EX_TOPMOST,
        kSelectionReplayClass, L"", WS_POPUP, replay->screenRect.left,
        replay->screenRect.top,
        replay->screenRect.right - replay->screenRect.left,
        replay->screenRect.bottom - replay->screenRect.top, nullptr, nullptr,
        instance, nullptr);
    if (!surface.hwnd || !PresentSelectionReplay(surface, replay, 255) ||
        !SetWindowPos(surface.hwnd, HWND_TOPMOST, 0, 0, 0, 0,
                      SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE |
                          SWP_SHOWWINDOW))
        return false;
    surface.started = GetTickCount64();
    surface.duration = ParseSelectionFadeDuration(
        static_cast<int>(ReadSettings().selectionFadeDuration));
    surface.alpha = 255;
    return true;
}

DWORD WINAPI SelectionReplayThreadProc(void*) {
    // All overlay coordinates, including windows created for other Explorer UI
    // threads, use physical pixels. This changes only this dedicated thread.
    if (!SetThreadDpiAwarenessContext(DPI_AWARENESS_CONTEXT_PER_MONITOR_AWARE_V2))
        return 0;
    HMODULE instance = nullptr;
    if (!GetModuleHandleExW(
            GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS |
                GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
            reinterpret_cast<PCWSTR>(&SelectionReplayWindowProc), &instance))
        return 0;
    WNDCLASSEXW windowClass{sizeof(windowClass)};
    windowClass.lpfnWndProc = SelectionReplayWindowProc;
    windowClass.hInstance = instance;
    windowClass.lpszClassName = kSelectionReplayClass;
    if (!RegisterClassExW(&windowClass))
        return 0;

    SelectionReplaySurface surfaces[kMaxSelectionReplays]{};
    ULONGLONG nextOrder = 0;
    auto clearAllSurfaces = [&]() {
        for (auto& surface : surfaces) {
            if (surface.replay)
                ClearSelectionReplaySurface(surface);
        }
    };
    auto startReplay = [&](SelectionReplay* replay, bool allowMultiple) {
        if (!allowMultiple) {
            clearAllSurfaces();
            if (!CreateSelectionReplaySurface(instance, replay, surfaces[0])) {
                ClearSelectionReplaySurface(surfaces[0]);
            } else {
                surfaces[0].order = ++nextOrder;
            }
            return;
        }
        SelectionReplaySurface* slot = nullptr;
        for (auto& surface : surfaces) {
            if (!surface.replay) {
                slot = &surface;
                break;
            }
        }
        if (!slot) {
            slot = &surfaces[0];
            for (size_t i = 1; i < kMaxSelectionReplays; ++i) {
                if (surfaces[i].order < slot->order)
                    slot = &surfaces[i];
            }
            ClearSelectionReplaySurface(*slot);
        }
        if (!CreateSelectionReplaySurface(instance, replay, *slot)) {
            ClearSelectionReplaySurface(*slot);
        } else {
            slot->order = ++nextOrder;
        }
    };

    HANDLE events[] = {g_selectionReplayStop, g_selectionReplayRequest};
    bool quit = false;
    while (!quit) {
        DWORD timeout = INFINITE;
        ULONGLONG now = GetTickCount64();
        for (auto& surface : surfaces) {
            if (!surface.replay)
                continue;
            const DWORD duration = surface.duration;
            ULONGLONG elapsed = now >= surface.started ? now - surface.started : 0;
            if (!IsWindow(surface.hwnd) || elapsed >= duration) {
                ClearSelectionReplaySurface(surface);
                continue;
            }
            BYTE alpha = static_cast<BYTE>(255 - elapsed * 255 / duration);
            if (alpha != surface.alpha) {
                if (!PresentSelectionReplay(surface, surface.replay, alpha)) {
                    ClearSelectionReplaySurface(surface);
                    continue;
                }
                surface.alpha = alpha;
            }
            ULONGLONG remaining = duration - elapsed;
            DWORD wait = static_cast<DWORD>(remaining < 16 ? remaining : 16);
            if (wait < timeout)
                timeout = wait;
        }
        DWORD result = MsgWaitForMultipleObjectsEx(
            ARRAYSIZE(events), events, timeout, QS_ALLINPUT,
            MWMO_INPUTAVAILABLE);
        if (result == WAIT_OBJECT_0 || result == WAIT_FAILED)
            break;
        if (result == WAIT_OBJECT_0 + 1) {
            if (SelectionReplay* pending = g_selectionReplayPending.exchange(
                    nullptr, std::memory_order_acq_rel)) {
                const bool allowMultiple = ReadSettings().selectionFadeMultiple;
                if (!allowMultiple) {
                    // pending is the LIFO head, so it is the newest request.
                    SelectionReplay* older = pending->next;
                    pending->next = nullptr;
                    DiscardSelectionReplayList(older);
                    startReplay(pending, false);
                } else {
                    SelectionReplay* fifo = ReverseSelectionReplayList(pending);
                    size_t total = 0;
                    for (SelectionReplay* item = fifo; item; item = item->next)
                        ++total;
                    while (total > kMaxSelectionReplays && fifo) {
                        SelectionReplay* drop = fifo;
                        fifo = fifo->next;
                        drop->next = nullptr;
                        DiscardSelectionReplay(drop);
                        --total;
                    }
                    while (fifo) {
                        SelectionReplay* next = fifo->next;
                        fifo->next = nullptr;
                        startReplay(fifo, true);
                        fifo = next;
                    }
                }
            }
        } else if (result == WAIT_OBJECT_0 + ARRAYSIZE(events)) {
            // Bound each batch so message traffic cannot starve stop or fade.
            MSG message;
            for (unsigned count = 0;
                 count < 64 && PeekMessageW(&message, nullptr, 0, 0, PM_REMOVE);
                 ++count) {
                if (message.message == WM_QUIT) {
                    quit = true;
                    break;
                }
                DispatchMessageW(&message);
            }
        }
    }
    clearAllSurfaces();
    UnregisterClassW(kSelectionReplayClass, instance);
    return 0;
}

// Called with the lock held and only after thread termination (or before any
// thread was created). The worker never takes this lock or sends to an owner UI.
void CloseSelectionReplayWorkerHandles() {
    if (g_selectionReplayThread)
        CloseHandle(g_selectionReplayThread);
    if (g_selectionReplayStop)
        CloseHandle(g_selectionReplayStop);
    if (g_selectionReplayRequest)
        CloseHandle(g_selectionReplayRequest);
    g_selectionReplayThread = nullptr;
    g_selectionReplayStop = nullptr;
    g_selectionReplayRequest = nullptr;
    DiscardSelectionReplayList(g_selectionReplayPending.exchange(
        nullptr, std::memory_order_acq_rel));
}

bool EnsureSelectionReplayWorker() {
    if (g_selectionReplayThread) {
        DWORD result = WaitForSingleObject(g_selectionReplayThread, 0);
        if (result == WAIT_TIMEOUT)
            return true;
        if (result != WAIT_OBJECT_0)
            return false;
        CloseSelectionReplayWorkerHandles();
    }
    g_selectionReplayStop = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    g_selectionReplayRequest = CreateEventW(nullptr, FALSE, FALSE, nullptr);
    if (!g_selectionReplayStop || !g_selectionReplayRequest) {
        CloseSelectionReplayWorkerHandles();
        return false;
    }
    g_selectionReplayThread = CreateThread(
        nullptr, 0, SelectionReplayThreadProc, nullptr, 0, nullptr);
    if (!g_selectionReplayThread) {
        CloseSelectionReplayWorkerHandles();
        return false;
    }
    return true;
}

// In single-replay mode, the newest queued replay replaces any unclaimed
// request. In multi-replay mode, requests push onto a lock-free LIFO stack
// drained atomically by the worker via exchange(nullptr).
bool SubmitSelectionReplay(SelectionReplay* replay) {
    SelectionReplayErrorGuard errorGuard;
    if (!replay)
        return false;
    replay->next = nullptr;
    const bool allowMultiple = ReadSettings().selectionFadeMultiple;
    bool queued = false;
    SelectionReplay* toDiscard = nullptr;
    {
        SelectionReplayLockGuard lockGuard;
        if (!g_selectionReplayStopping && EnsureSelectionReplayWorker()) {
            if (allowMultiple) {
                SelectionReplay* head =
                    g_selectionReplayPending.load(std::memory_order_relaxed);
                do {
                    replay->next = head;
                } while (!g_selectionReplayPending.compare_exchange_weak(
                    head, replay, std::memory_order_release,
                    std::memory_order_relaxed));
            } else {
                toDiscard = g_selectionReplayPending.exchange(
                    replay, std::memory_order_acq_rel);
            }
            replay = nullptr;
            queued = SetEvent(g_selectionReplayRequest) != FALSE;
            if (!queued)
                DiscardSelectionReplayList(g_selectionReplayPending.exchange(
                    nullptr, std::memory_order_acq_rel));
        }
    }
    DiscardSelectionReplay(replay);
    DiscardSelectionReplayList(toDiscard);
    return queued;
}

bool SelectionReplayContains(const RECT& outer, const RECT& inner) {
    return outer.left <= inner.left && outer.top <= inner.top &&
           outer.right >= inner.right && outer.bottom >= inner.bottom;
}

bool SelectionReplayCaptureVisible(HWND popup, const RECT& screenRect) {
    if (!IsWindow(popup) || !IsWindowVisible(popup) || IsIconic(popup) ||
        GetWindowThreadProcessId(popup, nullptr) != GetCurrentThreadId() ||
        GetClassLongPtrW(popup, GCW_ATOM) != 32768)
        return false;
    RECT bounds;
    DWORD cloaked = 0;
    if (!GetWindowRect(popup, &bounds) ||
        !SelectionReplayContains(bounds, screenRect) ||
        FAILED(DwmGetWindowAttribute(popup, DWMWA_CLOAKED, &cloaked,
                                     sizeof(cloaked))) ||
        cloaked)
        return false;

    // Conservatively reject any visible top-level window above the popup whose
    // bounding rectangle intersects the row. This intentionally rejects some
    // transparent/shaped-window overlaps rather than replaying foreign pixels.
    HWND above = GetTopWindow(nullptr);
    for (unsigned count = 0; above && count < 4096; ++count) {
        if (above == popup)
            return true;
        if (IsWindowVisible(above) && !IsIconic(above)) {
            RECT other;
            RECT intersection;
            if (!GetWindowRect(above, &other))
                return false;
            if (IntersectRect(&intersection, &screenRect, &other)) {
                DWORD otherCloaked = 0;
                if (FAILED(DwmGetWindowAttribute(
                        above, DWMWA_CLOAKED, &otherCloaked,
                        sizeof(otherCloaked))) ||
                    !otherCloaked)
                    return false;
            }
        }
        above = GetWindow(above, GW_HWNDNEXT);
    }
    return false;
}

void ApplyReplayHighlightMask(DWORD* pixels, const HighlightGeometry& geometry) {
    for (int y = 0; y < geometry.height; ++y) {
        for (int x = 0; x < geometry.width; ++x) {
            DWORD& pixel = pixels[y * geometry.width + x];
            unsigned alpha = static_cast<unsigned>(
                geometry.Coverage(x, y) * 255.0f + 0.5f);
            if (!alpha) {
                pixel = 0;
            } else if (alpha == 255) {
                pixel |= 0xff000000;
            } else {
                unsigned blue = ((pixel & 0xff) * alpha + 127) / 255;
                unsigned green = (((pixel >> 8) & 0xff) * alpha + 127) / 255;
                unsigned red = (((pixel >> 16) & 0xff) * alpha + 127) / 255;
                pixel = (alpha << 24) | (red << 16) | (green << 8) | blue;
            }
        }
    }
}

SelectionReplay* CaptureSelectionReplay(HWND popup, const RECT& screenRect,
                                        bool maskHighlight) {
    SelectionReplayErrorGuard errorGuard;
    if (g_stopping.load(std::memory_order_relaxed) ||
        GetAwarenessFromDpiAwarenessContext(GetThreadDpiAwarenessContext()) !=
            DPI_AWARENESS_PER_MONITOR_AWARE)
        return nullptr;
    LONGLONG width = static_cast<LONGLONG>(screenRect.right) - screenRect.left;
    LONGLONG height = static_cast<LONGLONG>(screenRect.bottom) - screenRect.top;
    if (width <= 0 || height <= 0 || width > 16384 || height > 16384 ||
        width * height > 16 * 1024 * 1024)
        return nullptr;
    HighlightGeometry geometry{};
    if (maskHighlight) {
        geometry = GetHighlightGeometry(static_cast<int>(width),
                                        static_cast<int>(height),
                                        GetDpiForWindow(popup));
        if (geometry.Empty())
            return nullptr;
    }

    // Requiring one real monitor also rejects virtual-desktop gaps and partial
    // off-screen captures. Rows crossing a monitor seam fail conservatively.
    MONITORINFO monitor{sizeof(monitor)};
    HMONITOR handle = MonitorFromRect(&screenRect, MONITOR_DEFAULTTONULL);
    BOOL composition = FALSE;
    if (!handle || !GetMonitorInfoW(handle, &monitor) ||
        !SelectionReplayContains(monitor.rcMonitor, screenRect) ||
        FAILED(DwmIsCompositionEnabled(&composition)) || !composition)
        return nullptr;
    // An earlier overlay may still be visible. Reject overlapping windows
    // rather than waiting for the worker to cancel it before capture.
    // Flush this UI thread's GDI work and wait for its composed screen image.
    if (!GdiFlush() || FAILED(DwmFlush()) ||
        !SelectionReplayCaptureVisible(popup, screenRect))
        return nullptr;

    auto replay = static_cast<SelectionReplay*>(
        HeapAlloc(GetProcessHeap(), HEAP_ZERO_MEMORY, sizeof(SelectionReplay)));
    if (!replay)
        return nullptr;
    replay->screenRect = screenRect;
    HDC desktop = GetDC(nullptr);
    HDC memory = desktop ? CreateCompatibleDC(desktop) : nullptr;
    BITMAPINFO info{};
    info.bmiHeader.biSize = sizeof(info.bmiHeader);
    info.bmiHeader.biWidth = static_cast<LONG>(width);
    info.bmiHeader.biHeight = -static_cast<LONG>(height);
    info.bmiHeader.biPlanes = 1;
    info.bmiHeader.biBitCount = 32;
    info.bmiHeader.biCompression = BI_RGB;
    void* pixels = nullptr;
    if (memory)
        replay->bitmap = CreateDIBSection(desktop, &info, DIB_RGB_COLORS,
                                          &pixels, nullptr, 0);
    HGDIOBJ old = replay->bitmap ? SelectObject(memory, replay->bitmap) : nullptr;
    bool captured = false;
    if (old && old != HGDI_ERROR && pixels) {
        captured = BitBlt(memory, 0, 0, static_cast<int>(width),
                          static_cast<int>(height), desktop, screenRect.left,
                          screenRect.top, SRCCOPY | CAPTUREBLT) != FALSE;
        // Complete all GDI writes before either inspecting or handing off the
        // bitmap. Never preserve the desktop DC or a UI-owned memory DC.
        if (!GdiFlush())
            captured = false;
        if (captured) {
            auto* bitmapPixels = static_cast<DWORD*>(pixels);
            if (maskHighlight) {
                ApplyReplayHighlightMask(bitmapPixels, geometry);
            } else {
                for (LONGLONG i = 0; i < width * height; ++i)
                    bitmapPixels[i] |= 0xff000000;
            }
        }
    }
    if (old && old != HGDI_ERROR)
        SelectObject(memory, old);
    if (memory)
        DeleteDC(memory);
    if (desktop)
        ReleaseDC(nullptr, desktop);
    if (!captured || !SelectionReplayCaptureVisible(popup, screenRect)) {
        DiscardSelectionReplay(replay);
        return nullptr;
    }
    return replay;
}

void StopSelectionReplays() {
    SelectionReplayErrorGuard errorGuard;
    HANDLE thread;
    {
        SelectionReplayLockGuard lockGuard;
        if (g_selectionReplayStopping)
            return;
        g_selectionReplayStopping = true;
        thread = g_selectionReplayThread;
        if (thread)
            SetEvent(g_selectionReplayStop);
    }
    // Join on unload only, with no lock held across the wait.
    if (thread)
        WaitForSingleObject(thread, INFINITE);
    SelectionReplayLockGuard lockGuard;
    CloseSelectionReplayWorkerHandles();
}

struct MenuScope;
thread_local MenuScope* t_scope = nullptr;
SRWLOCK g_scopesLock = SRWLOCK_INIT;
MenuScope* g_scopes = nullptr;

bool IsClassicPopup(HWND hwnd) {
    return hwnd && GetClassLongPtrW(hwnd, GCW_ATOM) == 32768;
}

bool ConflictingModuleLoaded() {
    constexpr PCWSTR names[] = {
        L"StartAllBackX64.dll", L"StartIsBack64.dll",
        L"StartIsBack32.dll",   L"TFMain64.dll",
        L"TFMain32.dll",        L"TranslucentFlyouts.dll"};
    for (PCWSTR name : names) {
        if (GetModuleHandleW(name))
            return true;
    }
    return false;
}

bool EffectsAllowed(const Settings& settings, PCWSTR* reason = nullptr) {
    auto reject = [reason](PCWSTR value) {
        if (reason)
            *reason = value;
        return false;
    };
    if (reason)
        *reason = L"allowed";
    if (settings.material == Material::Native)
        return reject(L"native material");
    if (g_stopping.load(std::memory_order_relaxed))
        return reject(L"mod stopping");
    if (ConflictingModuleLoaded())
        return reject(L"conflicting renderer");
    if (settings.ctrlBypass && (GetAsyncKeyState(VK_CONTROL) & 0x8000))
        return reject(L"Ctrl bypass");
    HIGHCONTRASTW hc{sizeof(hc)};
    BOOL composition = FALSE;
    if (!SystemParametersInfoW(SPI_GETHIGHCONTRAST, sizeof(hc), &hc, 0))
        return reject(L"high-contrast query failed");
    if (hc.dwFlags & HCF_HIGHCONTRASTON)
        return reject(L"high contrast");
    if (GetSystemMetrics(SM_REMOTESESSION))
        return reject(L"remote session");
    if (FAILED(DwmIsCompositionEnabled(&composition)) || !composition)
        return reject(L"composition unavailable");
    if (!IsAppThemed())
        return reject(L"visual styles unavailable");

    DWORD enabled = 1;
    DWORD size = sizeof(enabled);
    // Missing value means Windows default (enabled). Other read errors bypass.
    LSTATUS status = RegGetValueW(
        HKEY_CURRENT_USER,
        L"Software\\Microsoft\\Windows\\CurrentVersion\\Themes\\Personalize",
        L"EnableTransparency", RRF_RT_REG_DWORD, nullptr, &enabled, &size);
    if (status == ERROR_FILE_NOT_FOUND)
        return true;
    if (status != ERROR_SUCCESS)
        return reject(L"transparency setting unreadable");
    return enabled ? true : reject(L"transparency disabled");
}

bool EffectsAllowed(PCWSTR* reason = nullptr) {
    return EffectsAllowed(ReadSettings(), reason);
}

bool SystemUsesDarkMenus() {
    DWORD light = 1;
    DWORD size = sizeof(light);
    RegGetValueW(
        HKEY_CURRENT_USER,
        L"Software\\Microsoft\\Windows\\CurrentVersion\\Themes\\Personalize",
        L"AppsUseLightTheme", RRF_RT_REG_DWORD, nullptr, &light, &size);
    return !light;
}

bool UsesDarkMenus(const Settings& settings) {
    return settings.theme ? settings.theme == 2 : SystemUsesDarkMenus();
}

COLORREF SystemAccentColor() {
    SelectionReplayErrorGuard errorGuard;
    auto readRegistryColor = [](PCWSTR subkey, PCWSTR name, COLORREF& out) {
        DWORD value = 0;
        DWORD size = sizeof(value);
        if (RegGetValueW(HKEY_CURRENT_USER, subkey, name, RRF_RT_REG_DWORD,
                         nullptr, &value, &size) != ERROR_SUCCESS)
            return false;
        out = static_cast<COLORREF>(value & 0x00ffffff);
        return true;
    };
    COLORREF color = CLR_INVALID;
    if (readRegistryColor(L"Software\\Microsoft\\Windows\\DWM",
                          L"AccentColor", color) ||
        readRegistryColor(
            L"Software\\Microsoft\\Windows\\CurrentVersion\\Explorer\\Accent",
            L"AccentColorMenu", color))
        return color;
    DWORD argb = 0;
    BOOL opaque = FALSE;
    if (SUCCEEDED(DwmGetColorizationColor(&argb, &opaque)))
        return RGB((argb >> 16) & 255, (argb >> 8) & 255, argb & 255);
    return CLR_INVALID;
}

// Only recognize the shell's own owner-draw PROPERTY. Never dereference its
// private item-data structure (its layout changes across Windows releases).
bool IsSupportedMenu(HMENU menu, HWND owner, bool* shellOwnerDraw = nullptr) {
    if (shellOwnerDraw)
        *shellOwnerDraw = false;
    int count = GetMenuItemCount(menu);
    if (count <= 0 || count > 4096)
        return false;
    for (int i = 0; i < count; ++i) {
        MENUITEMINFOW item{sizeof(item)};
        item.fMask = MIIM_FTYPE | MIIM_DATA | MIIM_ID;
        if (!GetMenuItemInfoW(menu, i, TRUE, &item))
            return false;
        if (item.fType & MFT_OWNERDRAW) {
            wchar_t property[96];
            swprintf_s(property, L"ImmersiveContextMenuArray_%lu-%lu",
                       static_cast<ULONG>(item.dwItemData),
                       static_cast<ULONG>(item.wID));
            if (!owner || !GetPropW(owner, property))
                return false;
            if (shellOwnerDraw)
                *shellOwnerDraw = true;
        }
    }
    return true;
}

bool ReadBackdrop(Backdrop& backdrop, const Settings& settings) {
    HWND hwnd = backdrop.hwnd;
    backdrop.haveBackdrop = SUCCEEDED(DwmGetWindowAttribute(
        hwnd, DWMWA_SYSTEMBACKDROP_TYPE, &backdrop.oldBackdrop,
        sizeof(backdrop.oldBackdrop)));
    if (!backdrop.haveBackdrop)
        return false;
    backdrop.haveCorner = SUCCEEDED(DwmGetWindowAttribute(
        hwnd, DWMWA_WINDOW_CORNER_PREFERENCE, &backdrop.oldCorner,
        sizeof(backdrop.oldCorner)));
    backdrop.haveDark = SUCCEEDED(DwmGetWindowAttribute(
        hwnd, DWMWA_USE_IMMERSIVE_DARK_MODE, &backdrop.oldDark,
        sizeof(backdrop.oldDark)));
    if (settings.SuppressNativeBorder())
        backdrop.haveBorderColor = SUCCEEDED(DwmGetWindowAttribute(
            hwnd, DWMWA_BORDER_COLOR, &backdrop.oldBorderColor,
            sizeof(backdrop.oldBorderColor)));
    if (g_getComposition) {
        CompositionData data{19, &backdrop.oldAccent, sizeof(backdrop.oldAccent)};
        backdrop.haveAccent = g_getComposition(hwnd, &data) != FALSE;
    }
    return true;
}

bool EnableBackdropAlpha(Backdrop& backdrop) {
    HRGN region = CreateRectRgn(0, 0, -1, -1);
    if (!region)
        return false;
    DWM_BLURBEHIND blur{DWM_BB_ENABLE | DWM_BB_BLURREGION, TRUE, region, FALSE};
    HRESULT result = DwmEnableBlurBehindWindow(backdrop.hwnd, &blur);
    DeleteObject(region);
    if (SUCCEEDED(result))
        backdrop.blurChanged = true;
    return SUCCEEDED(result);
}

bool ApplyBackdrop(Backdrop& popup, const Settings& settings,
                   bool tooltip = false) {
    if (popup.applying)
        return false;
    popup.applying = true;
    bool success = false;
    BOOL dark = popup.dark;
    // Apply theme before the material; changing it afterwards can invalidate
    // the DWM recipe that was just configured.
    if (popup.haveDark) {
        HRESULT darkResult = DwmSetWindowAttribute(
            popup.hwnd, DWMWA_USE_IMMERSIVE_DARK_MODE, &dark, sizeof(dark));
        popup.darkChanged |= SUCCEEDED(darkResult);
        ETM_LOG(L"Theme hwnd=%p dark=%d hr=0x%08lx", popup.hwnd, dark,
                darkResult);
    } else {
        ETM_LOG(
            L"Theme hwnd=%p: previous value unreadable; keeping native state",
            popup.hwnd);
    }
    if (IsSystemMaterial(settings.material)) {
        // Preserve the menu's native non-client policy. Forcing DWMNCRP_ENABLED
        // adds a delayed DWM frame: at 144 DPI an owned child contracted by one
        // physical pixel about 170 ms after showing, despite a fixed HWND rect.
        // The previous version never extended the frame over the client area.
        // An accepted backdrop attribute alone doesn't establish that surface.
        MARGINS margins{-1, -1, -1, -1};
        DWORD backdrop =
            settings.material == Material::Mica      ? DWMSBT_MAINWINDOW
            : settings.material == Material::MicaAlt ? DWMSBT_TABBEDWINDOW
                                                     : DWMSBT_TRANSIENTWINDOW;
        HRESULT frameResult =
            DwmExtendFrameIntoClientArea(popup.hwnd, &margins);
        bool extended = SUCCEEDED(frameResult);
        popup.frameChanged |= extended;
        HRESULT backdropResult = S_FALSE;
        if (extended) {
            backdropResult =
                DwmSetWindowAttribute(popup.hwnd, DWMWA_SYSTEMBACKDROP_TYPE,
                                      &backdrop, sizeof(backdrop));
            success = SUCCEEDED(backdropResult);
            popup.backdropChanged |= success;
        }
        ETM_LOG(
            L"Material hwnd=%p material=%s backdrop=%lu frameHr=0x%08lx "
            L"backdropAttempted=%d backdropHr=0x%08lx applied=%d",
            popup.hwnd, MaterialName(settings.material), backdrop,
            frameResult, extended, backdropResult, success);
        // Backdrop/alpha first, Accent disabled last. A menu never activates,
        // so notify DWM of the active appearance without requesting another
        // window-position/frame calculation after native menu layout.
        if (success && g_setComposition) {
            AccentPolicy disabled{};
            CompositionData data{19, &disabled, sizeof(disabled)};
            BOOL applied = g_setComposition(popup.hwnd, &data);
            DWORD error = applied ? ERROR_SUCCESS : GetLastError();
            if (applied)
                popup.accentChanged = true;
            ETM_LOG(L"AccentDisabled hwnd=%p applied=%d lastError=%lu",
                    popup.hwnd, applied, error);
        }
        if (success) {
            DefWindowProcW(popup.hwnd, WM_NCACTIVATE, TRUE, 0);
        }
    } else if (g_setComposition) {
        // Do not stack the fixed, bright system Acrylic recipe with Accent.
        DWORD backdrop = DWMSBT_NONE;
        HRESULT clearResult = DwmSetWindowAttribute(
            popup.hwnd, DWMWA_SYSTEMBACKDROP_TYPE, &backdrop, sizeof(backdrop));
        popup.backdropChanged |= SUCCEEDED(clearResult);
        if (FAILED(clearResult)) {
            ETM_LOG(L"BackdropClear hwnd=%p hr=0x%08lx", popup.hwnd,
                    clearResult);
            popup.applying = false;
            return false;
        }
        int opacity = settings.material == Material::Solid ? 100
                      : settings.material == Material::ModernAcrylic
                          ? 35  // Fixed recipe; do not vary its input alpha.
                          : ClampPercent(settings.tintOpacity);
        // Alpha=0 has special semantics on some builds, so keep it nonzero.
        unsigned alpha = (opacity * 255 + 50) / 100;
        if (!alpha)
            alpha = 1;
        COLORREF tint = popup.dark ? settings.darkTint : settings.lightTint;
        int state = 4, flags = 0;
        switch (settings.material) {
            case Material::Solid:
                state = 1;
                flags = 2;
                break;
            case Material::Transparent:
                state = 2;
                flags = 2;
                break;
            case Material::ModernAcrylic:
                flags = 2;
                break;
            default:
                break;
        }
        AccentPolicy accent{state, flags, (alpha << 24) | tint, 0};
        CompositionData data{19, &accent, sizeof(accent)};
        success = g_setComposition(popup.hwnd, &data) != FALSE;
        DWORD error = success ? ERROR_SUCCESS : GetLastError();
        if (success)
            popup.accentChanged = true;
        ETM_LOG(
            L"Material hwnd=%p material=%s state=%d flags=0x%x "
            L"color=0x%08lx applied=%d lastError=%lu",
            popup.hwnd, MaterialName(settings.material), state, flags,
            accent.color, success, error);
    } else {
        ETM_LOG(
            L"Material hwnd=%p material=%s unavailable: composition export "
            L"missing",
            popup.hwnd, MaterialName(settings.material));
    }
    if (!success) {
        popup.applying = false;
        return false;
    }
    DWORD corner = CornerPreference(settings.cornerStyle, tooltip);
    popup.appliedCorner = corner;
    if (popup.haveCorner) {
        HRESULT cornerResult =
            DwmSetWindowAttribute(popup.hwnd, DWMWA_WINDOW_CORNER_PREFERENCE,
                                  &corner, sizeof(corner));
        popup.cornerChanged |= SUCCEEDED(cornerResult);
        ETM_LOG(L"Corner hwnd=%p pref=%lu hr=0x%08lx", popup.hwnd,
                corner, cornerResult);
    } else {
        ETM_LOG(
            L"Corner hwnd=%p: previous value unreadable; keeping native state",
            popup.hwnd);
    }
    popup.borderManaged = settings.SuppressNativeBorder();
    if (popup.borderManaged) {
        COLORREF border = DWMWA_COLOR_NONE;
        PCWSTR action = L"hide";
        if (settings.borderMode == BorderMode::Custom) {
            border = settings.borderColor;
            action = L"custom";
        } else if (settings.borderMode == BorderMode::Accent) {
            COLORREF accent = SystemAccentColor();
            border = accent != CLR_INVALID ? accent : DWMWA_COLOR_DEFAULT;
            action = L"accent";
        }
        popup.appliedBorderColor = border;
        HRESULT borderResult = DwmSetWindowAttribute(
            popup.hwnd, DWMWA_BORDER_COLOR, &border, sizeof(border));
        popup.borderColorChanged = SUCCEEDED(borderResult);
        ETM_LOG(L"Border hwnd=%p action=%s color=0x%08lx hr=0x%08lx",
                popup.hwnd, action, border, borderResult);
    } else {
        ETM_LOG(L"Border hwnd=%p action=keep-native", popup.hwnd);
    }
    popup.applying = false;
    return success;
}

bool HasBackdropChanges(const Backdrop& backdrop) {
    return backdrop.blurChanged || backdrop.frameChanged ||
           backdrop.accentChanged || backdrop.backdropChanged ||
           backdrop.cornerChanged || backdrop.darkChanged ||
           backdrop.borderColorChanged;
}

bool HasPopupChanges(const Popup& popup) {
    return popup.brushChanged || HasBackdropChanges(popup);
}

void RestoreBackdrop(Backdrop& popup, bool destroying);

void RestorePopup(Popup& popup, bool destroying = false) {
    DiscardSelectionReplay(popup.clickReplay);
    popup.clickReplay = nullptr;
    popup.replayHighlightSpace = ReplayHighlightSpace::None;
    if (!popup.active && !popup.palette && !HasPopupChanges(popup))
        return;
    popup.active = false;  // Rendering stays inert throughout rollback.
    if (popup.palette) {
        CloseThemeData(popup.palette);
        popup.palette = nullptr;
    }
    if (popup.brushChanged) {
        if (!IsMenu(popup.menu)) {
            popup.brushChanged = false;
        } else {
            MENUINFO info{sizeof(info)};
            info.fMask = MIM_BACKGROUND;
            if (GetMenuInfo(popup.menu, &info)) {
                if (info.hbrBack != GetStockObject(BLACK_BRUSH)) {
                    popup.brushChanged = false;  // Another writer owns it now.
                } else {
                    info.hbrBack = popup.oldBrush;
                    if (SetMenuInfo(popup.menu, &info))
                        popup.brushChanged = false;
                }
            }
        }
    }
    RestoreBackdrop(popup, destroying);
    ETM_LOG(L"Cleanup hwnd=%p menu=%p brushPending=%d", popup.hwnd, popup.menu,
            popup.brushChanged);
}

void RestoreBackdrop(Backdrop& popup, bool destroying = false) {
    // Window-owned effects die with the HWND. Do not expose a native/bright
    // last frame by resetting attributes during WM_DESTROY/WM_NCDESTROY.
    if (destroying || !IsWindow(popup.hwnd)) {
        popup.blurChanged = popup.frameChanged = popup.accentChanged = false;
        popup.backdropChanged = popup.cornerChanged = popup.darkChanged = false;
        popup.borderColorChanged = false;
        return;
    }
    if (popup.accentChanged && g_setComposition) {
        AccentPolicy accent =
            popup.haveAccent ? popup.oldAccent : AccentPolicy{};
        CompositionData data{19, &accent, sizeof(accent)};
        if (g_setComposition(popup.hwnd, &data))
            popup.accentChanged = false;
        if (!popup.haveAccent)
            ETM_LOG(
                L"Cleanup hwnd=%p accent reset is best-effort: previous policy "
                L"unreadable",
                popup.hwnd);
    }
    // No public getters exist for the prior frame margins or blur region.
    // Undo only our successful writes; these two inverses are best-effort,
    // not restoration of an unknown third-party configuration.
    if (popup.frameChanged) {
        MARGINS margins{};
        if (SUCCEEDED(DwmExtendFrameIntoClientArea(popup.hwnd, &margins)))
            popup.frameChanged = false;
        ETM_LOG(L"Cleanup hwnd=%p frame reset is best-effort", popup.hwnd);
    }
    if (popup.blurChanged) {
        DWM_BLURBEHIND blur{};
        blur.dwFlags = DWM_BB_ENABLE;
        if (SUCCEEDED(DwmEnableBlurBehindWindow(popup.hwnd, &blur)))
            popup.blurChanged = false;
        ETM_LOG(L"Cleanup hwnd=%p blur reset is best-effort", popup.hwnd);
    }
    if (popup.backdropChanged) {
        DWORD backdrop = popup.haveBackdrop ? popup.oldBackdrop : DWMSBT_AUTO;
        if (SUCCEEDED(DwmSetWindowAttribute(popup.hwnd,
                                            DWMWA_SYSTEMBACKDROP_TYPE,
                                            &backdrop, sizeof(backdrop))))
            popup.backdropChanged = false;
        if (!popup.haveBackdrop)
            ETM_LOG(
                L"Cleanup hwnd=%p backdrop reset is best-effort: previous "
                L"value unreadable",
                popup.hwnd);
    }
    if (popup.cornerChanged && popup.haveCorner &&
        SUCCEEDED(
            DwmSetWindowAttribute(popup.hwnd, DWMWA_WINDOW_CORNER_PREFERENCE,
                                  &popup.oldCorner, sizeof(popup.oldCorner))))
        popup.cornerChanged = false;
    if (popup.darkChanged && popup.haveDark &&
        SUCCEEDED(DwmSetWindowAttribute(popup.hwnd,
                                        DWMWA_USE_IMMERSIVE_DARK_MODE,
                                        &popup.oldDark, sizeof(popup.oldDark))))
        popup.darkChanged = false;
    if (popup.borderColorChanged) {
        COLORREF border =
            popup.haveBorderColor ? popup.oldBorderColor : DWMWA_COLOR_DEFAULT;
        HRESULT result = DwmSetWindowAttribute(popup.hwnd, DWMWA_BORDER_COLOR,
                                               &border, sizeof(border));
        if (SUCCEEDED(result))
            popup.borderColorChanged = false;
        ETM_LOG(
            L"Border hwnd=%p action=restore color=0x%08lx hr=0x%08lx saved=%d",
            popup.hwnd, border, result, popup.haveBorderColor);
    }
    ETM_LOG(
        L"Backdrop cleanup hwnd=%p pending blur=%d frame=%d accent=%d "
        L"backdrop=%d corner=%d dark=%d border=%d",
        popup.hwnd, popup.blurChanged, popup.frameChanged,
        popup.accentChanged, popup.backdropChanged,
        popup.cornerChanged, popup.darkChanged, popup.borderColorChanged);
}

LRESULT CALLBACK MenuMessages(int code, WPARAM wParam, LPARAM lParam);
LRESULT CALLBACK MenuOwnerSubclass(HWND hwnd,
                                   UINT message,
                                   WPARAM wParam,
                                   LPARAM lParam,
                                   UINT_PTR id,
                                   DWORD_PTR data);
LRESULT CALLBACK MenuPopupSubclass(HWND hwnd,
                                   UINT message,
                                   WPARAM wParam,
                                   LPARAM lParam,
                                   UINT_PTR id,
                                   DWORD_PTR data);

struct UahPaintTarget {
    HWND hwnd;
    HDC dc;
    const DRAWITEMSTRUCT* item;
};

struct MenuScope {
    MenuScope* previous = nullptr;
    MenuScope* next = nullptr;
    DWORD threadId = GetCurrentThreadId();
    HHOOK messageHook = nullptr;
    bool ownerSubclass = false;
    HWND owner = nullptr;
    HMENU rootMenu = nullptr;
    const bool windowMenu;
    Popup popups[32]{};
    unsigned count = 0;
    HWND paintingWindow = nullptr;
    const DRAWITEMSTRUCT* drawingItem = nullptr;
    const UahPaintTarget* uahPaint = nullptr;
    bool allowed = false;
    bool clickCommand = false;
    UINT commandId = 0;
    LPARAM commandPoint = 0;
    UINT commandPosition = 0;
    HMENU commandMenu = nullptr;
    DWORD commandStyle = 0;
    SelectionReplay* commandReplay = nullptr;

    explicit MenuScope(HMENU menu, HWND menuOwner, bool requestEffects,
                       bool windowMenu = false)
        : previous(t_scope), owner(menuOwner), rootMenu(menu),
          windowMenu(windowMenu) {
        // Even a bypassed nested call must hide the outer call's drawing scope.
        t_scope = this;
        AcquireSRWLockExclusive(&g_scopesLock);
        next = g_scopes;
        g_scopes = this;
        ReleaseSRWLockExclusive(&g_scopesLock);
        if (!requestEffects)
            return;
        messageHook = SetWindowsHookExW(WH_CALLWNDPROC, MenuMessages, nullptr,
                                        GetCurrentThreadId());
        if (!messageHook) {
            DWORD error = GetLastError();
            ETM_LOG(L"Could not observe this menu thread: %lu", error);
            return;
        }
        if (windowMenu)
            return;  // Native window menu items do not need owner subclassing.
        // The owner is on this UI thread while its menu is tracked. A real
        // subclass gives WM_DRAWITEM a synchronous, valid parameter lifetime;
        // menu-window CWP/return notifications are not guaranteed to be paired.
        if (!owner ||
            GetWindowThreadProcessId(owner, nullptr) != GetCurrentThreadId() ||
            !SetWindowSubclass(owner, MenuOwnerSubclass,
                               reinterpret_cast<UINT_PTR>(this),
                               reinterpret_cast<DWORD_PTR>(this))) {
            DWORD error = GetLastError();
            ETM_LOG(L"Menu callbacks unavailable owner=%p lastError=%lu", owner,
                    error);
            UnhookWindowsHookEx(messageHook);
            messageHook = nullptr;
            return;
        }
        ownerSubclass = true;
        // Stay inert through setup. The tracking wrapper enables rendering
        // only after buffered painting and its final bypass check succeed.
    }

    bool Ready() const { return messageHook && (windowMenu || ownerSubclass); }

    void DetachCallbacks() {
        allowed = false;
        if (messageHook) {
            UnhookWindowsHookEx(messageHook);
            messageHook = nullptr;
        }
        if (ownerSubclass) {
            RemoveWindowSubclass(owner, MenuOwnerSubclass,
                                 reinterpret_cast<UINT_PTR>(this));
            ownerSubclass = false;
        }
    }

    ~MenuScope() {
        // Keep the scope on TLS until the callbacks are unregistered.
        DetachCallbacks();
        DiscardSelectionReplay(commandReplay);
        for (unsigned i = 0; i < count; ++i) {
            if (popups[i].subclassed)
                RemoveWindowSubclass(popups[i].hwnd, MenuPopupSubclass,
                                     reinterpret_cast<UINT_PTR>(this));
            RestorePopup(popups[i]);
        }
        t_scope = previous;
        AcquireSRWLockExclusive(&g_scopesLock);
        MenuScope** cursor = &g_scopes;
        while (*cursor && *cursor != this)
            cursor = &(*cursor)->next;
        if (*cursor)
            *cursor = next;
        ReleaseSRWLockExclusive(&g_scopesLock);
    }

    Popup* Find(HWND hwnd) {
        for (unsigned i = 0; i < count; ++i)
            if (popups[i].hwnd == hwnd)
                return &popups[i];
        return nullptr;
    }

    Popup* Watch(HWND hwnd) {
        if (!allowed || (windowMenu && !rootMenu) ||
            g_stopping.load(std::memory_order_relaxed))
            return nullptr;
        Popup* popup = Find(hwnd);
        if (!popup) {
            if (count == ARRAYSIZE(popups) || !IsClassicPopup(hwnd))
                return nullptr;
            popup = &popups[count++];
            *popup = {};
            popup->hwnd = hwnd;
        }
        if (!popup->subclassed)
            popup->subclassed =
                SetWindowSubclass(hwnd, MenuPopupSubclass,
                                  reinterpret_cast<UINT_PTR>(this),
                                  reinterpret_cast<DWORD_PTR>(this)) != FALSE;
        if (!popup->subclassed) {
            DWORD error = GetLastError();
            ETM_LOG(L"Menu subclass failed hwnd=%p lastError=%lu", hwnd, error);
        }
        return popup->subclassed ? popup : nullptr;
    }

    void Prepare(HWND hwnd) {
        Popup* reusable = Watch(hwnd);
        if (!reusable || reusable->active || reusable->preparing ||
            reusable->layingOut)
            return;
        if (HasPopupChanges(*reusable) || reusable->palette) {
            RestorePopup(*reusable);
            if (HasPopupChanges(*reusable)) {
                ETM_LOG(
                    L"Preparation deferred hwnd=%p: previous cleanup is still "
                    L"pending",
                    hwnd);
                return;
            }
        }
        struct Preparation {
            Popup* popup;
            explicit Preparation(Popup* value) : popup(value) {
                popup->preparing = true;
            }
            ~Preparation() { popup->preparing = false; }
        } preparation(reusable);
        HMENU menu = nullptr;
        if (windowMenu) {
            // GetMenuBarInfo(OBJID_CLIENT) fails on native system popups.
            // Accept only the handle reported by this owner's notification.
            menu = reinterpret_cast<HMENU>(
                SendMessageW(hwnd, kMenuGetHandle, 0, 0));
            if (menu != rootMenu)
                return;
        } else {
            MENUBARINFO bar{sizeof(bar)};
            if (GetMenuBarInfo(hwnd, OBJID_CLIENT, 0, &bar))
                menu = bar.hMenu;
        }
        bool shellOwnerDraw = false;
        // During early layout the HWND can exist before it has a valid HMENU.
        // Do not cache that transient failure as a permanently skipped popup.
        if (!menu || GetMenuItemCount(menu) <= 0) {
            ETM_LOG(L"Preparation pending hwnd=%p: menu handle/items not ready",
                    hwnd);
            return;
        }
        if (!IsSupportedMenu(menu, owner, &shellOwnerDraw) ||
            (windowMenu && shellOwnerDraw)) {
            ETM_LOG(
                L"Native fallback hwnd=%p menu=%p: unsupported menu/owner-draw",
                hwnd, menu);
            return;
        }
        MENUINFO info{sizeof(info)};
        info.fMask = MIM_BACKGROUND;
        if (!GetMenuInfo(menu, &info)) {
            DWORD error = GetLastError();
            ETM_LOG(
                L"Preparation failed hwnd=%p menu=%p stage=GetMenuInfo "
                L"lastError=%lu",
                hwnd, menu, error);
            return;
        }
        if (!shellOwnerDraw && info.hbrBack &&
            info.hbrBack != GetSysColorBrush(COLOR_MENU) &&
            info.hbrBack != reinterpret_cast<HBRUSH>(COLOR_MENU + 1)) {
            ETM_LOG(L"Native fallback hwnd=%p menu=%p: custom background brush",
                    hwnd, menu);
            return;
        }
        const Settings settings = ReadSettings();
        Popup& popup = *reusable;
        bool subclassed = popup.subclassed;
        popup = {};
        popup.subclassed = subclassed;
        popup.preparing = true;
        popup.hwnd = hwnd;
        popup.menu = menu;
        popup.oldBrush = info.hbrBack;
        popup.dark = UsesDarkMenus(settings);
        if (settings.highlightUseAccent) {
            popup.accentColor = SystemAccentColor();
            popup.haveAccentColor = true;
        }
        ETM_LOG(
            L"Preparing hwnd=%p menu=%p material=%s theme=%s shellOwnerDraw=%d",
            hwnd, popup.menu, MaterialName(settings.material),
            popup.dark ? L"dark" : L"light", shellOwnerDraw);
        if (!ReadBackdrop(popup, settings)) {
            ETM_LOG(L"Native fallback hwnd=%p: previous backdrop is unreadable",
                    hwnd);
            return;
        }
        popup.palette =
            OpenThemeData(hwnd, popup.dark ? L"DarkMode::Menu" : L"Menu");
        if (!popup.palette) {
            DWORD error = GetLastError();
            ETM_LOG(
                L"Preparation failed hwnd=%p stage=OpenThemeData lastError=%lu",
                hwnd, error);
            RestorePopup(popup);
            return;
        }
        // System menus can use the default menu. Change only the popup HWND
        // and its painting, never the system menu's shared brush.
        if (!windowMenu) {
            info.hbrBack = static_cast<HBRUSH>(GetStockObject(BLACK_BRUSH));
            if (!SetMenuInfo(popup.menu, &info)) {
                DWORD error = GetLastError();
                ETM_LOG(
                    L"Preparation failed hwnd=%p stage=SetMenuInfo lastError=%lu",
                    hwnd, error);
                RestorePopup(popup);
                return;
            }
            popup.brushChanged = true;
        }
        if (!EnableBackdropAlpha(popup)) {
            ETM_LOG(L"Preparation failed hwnd=%p stage=backdrop alpha", hwnd);
            RestorePopup(popup);
            return;
        }
        if (!ApplyBackdrop(popup, settings)) {
            ETM_LOG(L"Preparation failed hwnd=%p stage=material", hwnd);
            RestorePopup(popup);
            return;
        }
        if (!IsClassicPopup(hwnd) || !popup.subclassed ||
            g_stopping.load(std::memory_order_relaxed)) {
            RestorePopup(popup);
            return;
        }
        popup.active = true;  // Commit only a complete, live popup.
        ETM_LOG(
            L"Prepared hwnd=%p menu=%p material=%s borderMode=%d "
            L"borderApplied=%d",
            hwnd, popup.menu, MaterialName(settings.material),
            static_cast<int>(settings.borderMode), popup.borderColorChanged);
    }

    void PrepareMenu(HMENU menu) {
        for (unsigned i = 0; i < count; ++i)
            if (popups[i].menu == menu && popups[i].active)
                return;
        struct Search {
            MenuScope* scope;
            HMENU menu;
        } search{this, menu};
        EnumThreadWindows(
            GetCurrentThreadId(),
            [](HWND hwnd, LPARAM param) -> BOOL {
                auto& search = *reinterpret_cast<Search*>(param);
                if (IsClassicPopup(hwnd)) {
                    MENUBARINFO bar{sizeof(bar)};
                    if (GetMenuBarInfo(hwnd, OBJID_CLIENT, 0, &bar) &&
                        bar.hMenu == search.menu) {
                        search.scope->Prepare(hwnd);
                        return FALSE;
                    }
                }
                return TRUE;
            },
            reinterpret_cast<LPARAM>(&search));
    }
};

LRESULT CALLBACK MenuMessages(int code, WPARAM wParam, LPARAM lParam) {
    if (t_observerDepth)
        return CallNextHookEx(nullptr, code, wParam, lParam);
    ObserverGuard observer;
    MenuScope* scope = t_scope;
    if (code >= 0 && scope && scope->allowed) {
        const auto& message = *reinterpret_cast<const CWPSTRUCT*>(lParam);
        if (scope->windowMenu && !scope->rootMenu &&
            message.hwnd == scope->owner && message.message == WM_INITMENUPOPUP &&
            HIWORD(message.lParam)) {
            scope->rootMenu = reinterpret_cast<HMENU>(message.wParam);
            ETM_LOG(L"Title bar system menu owner=%p menu=%p", scope->owner,
                    scope->rootMenu);
        }
        if (IsClassicPopup(message.hwnd)) {
            if (message.message == kMenuSizeWindow ||
                message.message == WM_WINDOWPOSCHANGING)
                scope->Watch(message.hwnd);
            // Compatibility fallback if a popup did not expose the layout
            // message. Never initialize a backdrop from a non-client message.
            if (message.message == WM_PAINT ||
                message.message == WM_ERASEBKGND ||
                message.message == WM_PRINT ||
                message.message == WM_PRINTCLIENT)
                scope->Prepare(message.hwnd);
            if (message.message == WM_DESTROY) {
                if (Popup* popup = scope->Find(message.hwnd))
                    RestorePopup(*popup, true);
                if (scope->paintingWindow == message.hwnd)
                    scope->paintingWindow = nullptr;
            }
            if (message.message == WM_NCDESTROY) {
                // The popup subclass removes itself before clearing the HWND.
                // Clearing it here would make its synchronous cleanup miss it.
                if (Popup* popup = scope->Find(message.hwnd);
                    popup && !popup->subclassed)
                    popup->hwnd = nullptr;
            }
        }
    }
    return CallNextHookEx(nullptr, code, wParam, lParam);
}

HRESULT WINAPI DwmSetWindowAttributeHook(HWND hwnd,
                                         DWORD attribute,
                                         LPCVOID value,
                                         DWORD size) {
    if (!t_scope) {
        [[clang::musttail]] return g_dwmSetWindowAttribute(hwnd, attribute,
                                                           value, size);
    }
    CallGuard call;
    Popup* popup = nullptr;
    if (value && t_scope && t_scope->allowed &&
        !g_stopping.load(std::memory_order_relaxed)) {
        popup = t_scope->Find(hwnd);
        if (!popup || !popup->active)
            popup = nullptr;
    }
    // Shell/UxTheme can write border color and corner preference again after
    // post-layout preparation, including when showing a child. Protect only an
    // already modified HWND; native/bypassed/unsupported menus pass through.
    if (popup && attribute == DWMWA_BORDER_COLOR &&
        size == sizeof(COLORREF) && popup->borderManaged) {
        COLORREF border = popup->appliedBorderColor;
        HRESULT result =
            g_dwmSetWindowAttribute(hwnd, attribute, &border, size);
        if (SUCCEEDED(result))
            popup->borderColorChanged = true;
        if (!popup->applying)
            ETM_LOG(L"Border hwnd=%p action=protect effective=0x%08lx hr=0x%08lx",
                    hwnd, border, result);
        return result;
    }
    if (popup && attribute == DWMWA_WINDOW_CORNER_PREFERENCE &&
        size == sizeof(DWORD) && popup->haveCorner) {
        DWORD corner = popup->appliedCorner;
        HRESULT result =
            g_dwmSetWindowAttribute(hwnd, attribute, &corner, size);
        if (SUCCEEDED(result))
            popup->cornerChanged = true;
        if (!popup->applying)
            ETM_LOG(L"Corner hwnd=%p action=protect effective=%lu hr=0x%08lx",
                    hwnd, corner, result);
        return result;
    }
    return g_dwmSetWindowAttribute(hwnd, attribute, value, size);
}

bool ClearBorderPixels(HDC dc, const RECT& outer, const RECT& client) {
    int saved = SaveDC(dc);
    if (!saved)
        return false;
    bool success = ExcludeClipRect(dc, client.left, client.top, client.right,
                                   client.bottom) != ERROR &&
                   PatBlt(dc, outer.left, outer.top, outer.right - outer.left,
                          outer.bottom - outer.top, BLACKNESS);
    RestoreDC(dc, saved);
    return success;
}

bool GetBorderRects(HWND hwnd, RECT& outer, RECT& client) {
    if (!GetWindowRect(hwnd, &outer) || !GetClientRect(hwnd, &client))
        return false;
    SetLastError(ERROR_SUCCESS);
    if (!MapWindowPoints(hwnd, HWND_DESKTOP, reinterpret_cast<POINT*>(&client),
                         2) &&
        GetLastError())
        return false;
    OffsetRect(&client, -outer.left, -outer.top);
    OffsetRect(&outer, -outer.left, -outer.top);
    return true;
}

bool PaintBorderlessFrame(HWND hwnd, WPARAM updateRegion) {
    RECT outer{}, client{};
    if (!GetBorderRects(hwnd, outer, client))
        return false;
    HRGN clip = nullptr;
    if (updateRegion > 1) {
        clip = CreateRectRgn(0, 0, 0, 0);
        if (!clip)
            return false;
        if (CombineRgn(clip, reinterpret_cast<HRGN>(updateRegion), nullptr,
                       RGN_COPY) == ERROR) {
            DeleteObject(clip);
            return false;
        }
    }
    HDC dc = GetDCEx(hwnd, clip,
                     DCX_WINDOW | DCX_CACHE | (clip ? DCX_INTERSECTRGN : 0));
    if (!dc) {
        if (clip)
            DeleteObject(clip);
        return false;
    }
    // GetDCEx owns the copied region after success. The message's original
    // region remains valid if rendering fails and native processing is needed.
    bool success = ClearBorderPixels(dc, outer, client);
    ReleaseDC(hwnd, dc);
    return success;
}

bool ResolveReplayHighlight(const Popup& popup, const RECT& itemRect,
                            UINT itemId, RECT& highlightRect) {
    highlightRect = popup.replayHighlightRect;
    if (popup.replayHighlightSpace == ReplayHighlightSpace::Item) {
        if (popup.replayHighlightItemId != itemId)
            return false;
        OffsetRect(&highlightRect, itemRect.left, itemRect.top);
    } else if (popup.replayHighlightSpace != ReplayHighlightSpace::Screen) {
        return false;
    }
    return !IsRectEmpty(&highlightRect) &&
           SelectionReplayContains(itemRect, highlightRect);
}

bool GetReplayItemRect(const MenuScope& scope, const Popup& popup,
                       UINT position, UINT itemId, RECT& rect) {
    if (!scope.windowMenu)
        return GetMenuItemRect(scope.owner, popup.menu, position, &rect);
    // GetMenuItemRect can't locate the native system popup. UAH supplies its
    // selected row before painting, even when the opening frame uses a DIB.
    if (popup.windowMenuRowId != itemId || IsRectEmpty(&popup.windowMenuRow))
        return false;
    RECT client{};
    if (!GetClientRect(popup.hwnd, &client) ||
        !SelectionReplayContains(client, popup.windowMenuRow))
        return false;
    rect = popup.windowMenuRow;
    SetLastError(ERROR_SUCCESS);
    return MapWindowPoints(popup.hwnd, HWND_DESKTOP,
                           reinterpret_cast<POINT*>(&rect), 2) ||
           GetLastError() == ERROR_SUCCESS;
}

void CaptureMenuClick(MenuScope& scope, Popup& popup, WPARAM position) {
    SelectionReplayErrorGuard errorGuard;
    DiscardSelectionReplay(popup.clickReplay);
    popup.clickReplay = nullptr;
    if (!popup.active)
        return;
    const Settings settings = ReadSettings();
    if (settings.selectionFade != SelectionFade::Replay)
        return;
    int count = GetMenuItemCount(popup.menu);
    if (count <= 0 || position >= static_cast<UINT>(count))
        return;
    MENUITEMINFOW item{sizeof(item)};
    item.fMask = MIIM_ID | MIIM_STATE | MIIM_FTYPE | MIIM_SUBMENU;
    BOOL enabled = FALSE;
    BOOL effects = FALSE;
    RECT rect{};
    if (GetMenuItemInfoW(popup.menu, static_cast<UINT>(position), TRUE, &item) &&
        !item.hSubMenu && !(item.fType & MFT_SEPARATOR) &&
        !(item.fState & (MFS_DISABLED | MFS_GRAYED)) &&
        SystemParametersInfoW(SPI_GETSELECTIONFADE, 0, &enabled, 0) && enabled &&
        SystemParametersInfoW(SPI_GETUIEFFECTS, 0, &effects, 0) && effects &&
        GetReplayItemRect(scope, popup, static_cast<UINT>(position), item.wID,
                          rect)) {
        bool maskHighlight = settings.highlightOpacity != 0;
        RECT captureRect = rect;
        if (maskHighlight &&
            !ResolveReplayHighlight(popup, rect, item.wID, captureRect))
            return;
        popup.clickReplay =
            CaptureSelectionReplay(popup.hwnd, captureRect, maskHighlight);
        popup.replayPosition = static_cast<UINT>(position);
    }
}

bool HandleMenuClick(MenuScope& scope, Popup& popup, WPARAM position,
                     LPARAM clickPoint) {
    SelectionReplayErrorGuard errorGuard;
    if (!popup.active || ReadSettings().selectionFade == SelectionFade::Native)
        return false;
    if (scope.clickCommand)
        return true;
    int count = GetMenuItemCount(popup.menu);
    if (count <= 0 || position >= static_cast<UINT>(count))
        return false;
    MENUITEMINFOW item{sizeof(item)};
    item.fMask = MIIM_ID | MIIM_STATE | MIIM_FTYPE | MIIM_SUBMENU;
    // Windows uses the tracked root's style even when a submenu differs.
    MENUINFO info{sizeof(info)};
    info.fMask = MIM_STYLE;
    if (!GetMenuItemInfoW(popup.menu, static_cast<UINT>(position), TRUE, &item) ||
        (!scope.windowMenu && !GetMenuInfo(scope.rootMenu, &info)) ||
        item.hSubMenu ||
        (item.fType & MFT_SEPARATOR) ||
        (item.fState & (MFS_DISABLED | MFS_GRAYED)))
        return false;

    if (!popup.clickReplay || popup.replayPosition != position)
        CaptureMenuClick(scope, popup, position);
    SelectionReplay* replay = popup.clickReplay;
    popup.clickReplay = nullptr;
    // EndMenu uses the native cancellation/cleanup path without asking Windows
    // to snapshot this transparent item. Keep command delivery separate: the
    // tracking wrapper applies the caller's return/notification flags exactly.
    if (!EndMenu()) {
        DiscardSelectionReplay(replay);
        return false;
    }
    scope.clickCommand = true;
    scope.commandId = item.wID;
    scope.commandPoint = clickPoint;
    scope.commandPosition = static_cast<UINT>(position);
    scope.commandMenu = popup.menu;
    scope.commandStyle = info.dwStyle;
    scope.commandReplay = replay;
    return true;
}

HDC UahDrawDC(HMENU menu, UINT message, LPARAM lParam) {
    if (!lParam)
        return nullptr;
    if (message == kUahDrawMenuItem) {
        // UAHDRAWMENUITEM starts with a DRAWITEMSTRUCT.
        const auto& item = *reinterpret_cast<const DRAWITEMSTRUCT*>(lParam);
        if (item.CtlType == ODT_MENU &&
            reinterpret_cast<HMENU>(item.hwndItem) == menu)
            return item.hDC;
    } else if (message == kUahDrawMenu || message == kUahNcPaintMenuPopup) {
        struct UahMenuPrefix {
            HMENU menu;
            HDC dc;
        };
        const auto& draw = *reinterpret_cast<const UahMenuPrefix*>(lParam);
        if (draw.menu == menu)
            return draw.dc;
    }
    return nullptr;
}

LRESULT CALLBACK MenuPopupSubclass(HWND hwnd,
                                   UINT message,
                                   WPARAM wParam,
                                   LPARAM lParam,
                                   UINT_PTR id,
                                   DWORD_PTR data) {
    auto scope = reinterpret_cast<MenuScope*>(data);
    Popup* popup = scope->Find(hwnd);
    if (message == WM_NCDESTROY) {
        RemoveWindowSubclass(hwnd, MenuPopupSubclass, id);
        if (popup) {
            RestorePopup(*popup, true);
            popup->subclassed = false;
            popup->hwnd = nullptr;
        }
        return DefSubclassProc(hwnd, message, wParam, lParam);
    }
    if (!popup || scope != t_scope || !scope->allowed ||
        g_stopping.load(std::memory_order_relaxed))
        return DefSubclassProc(hwnd, message, wParam, lParam);
    // Freeze the hover appearance before Windows paints a pressed item.
    if (message == kMenuButtonDown)
        CaptureMenuClick(*scope, *popup, wParam);
    // MN_BUTTONUP is native menu-item activation, not a raw mouse-up.
    if (message == kMenuButtonUp && HandleMenuClick(*scope, *popup, wParam, lParam))
        return 0;
    if (popup->active) {
        if (HDC dc = UahDrawDC(popup->menu, message, lParam)) {
            // UAH paints the outline independently of DWM. Otherwise leave
            // that draw native, including on the opening frame's memory DC.
            if (message == kUahNcPaintMenuPopup) {
                if (ReadSettings().SuppressNativeBorder())
                    return TRUE;
                return DefSubclassProc(hwnd, message, wParam, lParam);
            }
            // The opening frame can be drawn to a memory DC. Bind only the
            // exact synchronous UAH target, separately from Shell WM_DRAWITEM.
            UahPaintTarget paint{
                hwnd, dc, message == kUahDrawMenuItem
                    ? reinterpret_cast<const DRAWITEMSTRUCT*>(lParam)
                    : nullptr};
            const auto* previousPaint = scope->uahPaint;
            scope->uahPaint = &paint;
            if (const auto* item = paint.item;
                scope->windowMenu && item &&
                ReadSettings().selectionFade == SelectionFade::Replay) {
                if (item->itemState & ODS_SELECTED) {
                    popup->windowMenuRow = item->rcItem;
                    popup->windowMenuRowId = item->itemID;
                } else if (popup->windowMenuRowId == item->itemID) {
                    popup->windowMenuRow = {};
                }
            }
            LRESULT result = DefSubclassProc(hwnd, message, wParam, lParam);
            scope->uahPaint = previousPaint;
            return result;
        }
    }
    if (message == WM_NCPAINT && popup->active &&
        ReadSettings().SuppressNativeBorder() &&
        PaintBorderlessFrame(hwnd, wParam))
        return 0;
    if (message == WM_PRINT && popup->active && (lParam & PRF_NONCLIENT) &&
        ReadSettings().SuppressNativeBorder()) {
        LRESULT result = DefSubclassProc(hwnd, message, wParam, lParam);
        RECT outer{}, client{};
        if (GetBorderRects(hwnd, outer, client))
            ClearBorderPixels(reinterpret_cast<HDC>(wParam), outer, client);
        return result;
    }
    if (message == kMenuSizeWindow) {
        // Unlike CWP return notifications, a real subclass guarantees a
        // synchronous after-layout point. Windows has finished initializing
        // the popup, but hasn't presented its first frame yet.
        bool wasLayingOut = popup->layingOut;
        popup->layingOut = true;
        LRESULT result = DefSubclassProc(hwnd, message, wParam, lParam);
        popup->layingOut = wasLayingOut;
        if (!wasLayingOut)
            scope->Prepare(hwnd);
        return result;
    }
    if (message == WM_WINDOWPOSCHANGING && lParam &&
        (reinterpret_cast<const WINDOWPOS*>(lParam)->flags & SWP_SHOWWINDOW))
        scope->Prepare(hwnd);
    return DefSubclassProc(hwnd, message, wParam, lParam);
}

struct ShellTextPaint {
    HDC target = nullptr;
    HDC inlineDCs[4];
    std::unique_ptr<HDC[]> extraDCs;
    size_t dcCount = 0;
    size_t dcCapacity = ARRAYSIZE(inlineDCs);
    bool dark = false;

    HDC* DCs() { return extraDCs ? extraDCs.get() : inlineDCs; }

    size_t FindDC(HDC dc) {
        const HDC* dcs = DCs();
        for (size_t i = 0; i < dcCount; ++i) {
            if (dcs[i] == dc)
                return i;
        }
        return dcCount;
    }

    void AddDC(HDC dc) {
        if (dcCount == dcCapacity) {
            SelectionReplayErrorGuard errorGuard;
            const size_t capacity = dcCapacity * 2;
            std::unique_ptr<HDC[]> grown(new (std::nothrow) HDC[capacity]);
            if (!grown)
                return;
            const HDC* dcs = DCs();
            for (size_t i = 0; i < dcCount; ++i)
                grown[i] = dcs[i];
            extraDCs.swap(grown);
            dcCapacity = capacity;
        }
        DCs()[dcCount++] = dc;
    }
};
thread_local ShellTextPaint* t_shellTextPaint = nullptr;

LRESULT CALLBACK MenuOwnerSubclass(HWND hwnd,
                                   UINT message,
                                   WPARAM wParam,
                                   LPARAM lParam,
                                   UINT_PTR id,
                                   DWORD_PTR data) {
    auto scope = reinterpret_cast<MenuScope*>(data);
    if (scope != t_scope || !scope->allowed)
        return DefSubclassProc(hwnd, message, wParam, lParam);
    ShellTextPaint textPaint;
    struct DrawingContext {
        MenuScope* scope;
        HWND oldWindow;
        const DRAWITEMSTRUCT* oldItem;
        ShellTextPaint* oldTextPaint;
        ~DrawingContext() {
            scope->paintingWindow = oldWindow;
            scope->drawingItem = oldItem;
            t_shellTextPaint = oldTextPaint;
        }
    } context{scope, scope->paintingWindow, scope->drawingItem, t_shellTextPaint};
    t_shellTextPaint = nullptr;
    scope->paintingWindow = nullptr;
    scope->drawingItem = nullptr;
    if (message == WM_DRAWITEM && lParam) {
        const auto& item = *reinterpret_cast<const DRAWITEMSTRUCT*>(lParam);
        if (item.CtlType == ODT_MENU) {
            scope->PrepareMenu(reinterpret_cast<HMENU>(item.hwndItem));
            for (unsigned i = 0; i < scope->count; ++i) {
                Popup& popup = scope->popups[i];
                if (popup.menu == reinterpret_cast<HMENU>(item.hwndItem) &&
                    popup.active) {
                    scope->paintingWindow = popup.hwnd;
                    scope->drawingItem =
                        &item;  // Valid until DefSubclassProc returns.
                    if (ReadSettings().MatchMenuForeground()) {
                        textPaint.target = item.hDC;
                        textPaint.dark = popup.dark;
                        t_shellTextPaint = &textPaint;
                    }
                    break;
                }
            }
        }
    }
    return DefSubclassProc(hwnd, message, wParam, lParam);
}

bool MatchPaintTarget(const MenuScope& scope, HDC dc, HWND& hwnd,
                      const DRAWITEMSTRUCT*& item) {
    if (scope.drawingItem && scope.drawingItem->hDC == dc) {
        hwnd = scope.paintingWindow;
        item = scope.drawingItem;
    } else if (scope.uahPaint && scope.uahPaint->dc == dc) {
        hwnd = scope.uahPaint->hwnd;
        item = scope.uahPaint->item;
    } else {
        return false;
    }
    return true;
}

// Require a positive DC association, never the last observed popup. A memory
// DC must match the exact synchronous Shell or native popup drawing target.
Popup* DrawingPopupForDC(HDC dc, const DRAWITEMSTRUCT** drawItem = nullptr) {
    MenuScope* scope = t_scope;
    if (!scope || !scope->allowed || g_stopping.load(std::memory_order_relaxed))
        return nullptr;
    HWND hwnd;
    const DRAWITEMSTRUCT* item = nullptr;
    if (!MatchPaintTarget(*scope, dc, hwnd, item)) {
        if (drawItem)
            return nullptr;
        hwnd = WindowFromDC(dc);
    } else if (drawItem) {
        *drawItem = item;
    }
    if (!hwnd || !IsClassicPopup(hwnd))
        return nullptr;
    Popup* popup = scope->Find(hwnd);
    return popup && popup->active && !popup->preparing && !popup->applying
               ? popup
               : nullptr;
}

HDC WINAPI CreateCompatibleDCHook(HDC source) {
    auto* paint = t_shellTextPaint;
    // Shell creates a DIB DC from the exact WM_DRAWITEM DC, not a UxTheme
    // buffered paint from that DC. Never infer ownership from a generic memory DC.
    if (!paint || paint->target != source || t_textDepth ||
        g_stopping.load(std::memory_order_relaxed)) {
        [[clang::musttail]] return g_createCompatibleDC(source);
    }
    CallGuard call;
    HDC dc = g_createCompatibleDC(source);
    if (dc)
        paint->AddDC(dc);
    return dc;
}

BOOL WINAPI DeleteDCHook(HDC dc) {
    if (auto* paint = t_shellTextPaint; paint && dc) {
        const size_t index = paint->FindDC(dc);
        if (index != paint->dcCount) {
            CallGuard call;
            BOOL deleted = g_deleteDC(dc);
            if (deleted) {
                --paint->dcCount;
                if (index != paint->dcCount)
                    paint->DCs()[index] = paint->DCs()[paint->dcCount];
            }
            return deleted;
        }
    }
    [[clang::musttail]] return g_deleteDC(dc);
}

const ShellTextPaint* ShellTextPaintForDC(HDC dc) {
    auto* paint = t_shellTextPaint;
    return paint && dc && !t_textDepth &&
                   !g_stopping.load(std::memory_order_relaxed) &&
                   paint->FindDC(dc) != paint->dcCount
               ? paint : nullptr;
}

bool IsMenuTheme(HTHEME theme) {
    wchar_t name[64]{};
    return SUCCEEDED(g_getThemeClass(theme, name, ARRAYSIZE(name))) &&
           _wcsicmp(name, L"Menu") == 0;
}

Popup* DrawingPopup(HTHEME theme, HDC dc) {
    Popup* popup = DrawingPopupForDC(dc);
    return popup && IsMenuTheme(theme) ? popup : nullptr;
}

struct IconSurface {
    HBITMAP bitmap = nullptr;
    HDC dc = nullptr;
    HGDIOBJ old = nullptr;
    ~IconSurface() {
        if (old && old != HGDI_ERROR)
            SelectObject(dc, old);
        if (dc)
            DeleteDC(dc);
        if (bitmap)
            DeleteObject(bitmap);
    }
};

void RememberReplayHighlight(Popup& popup, HDC dc, const RECT& rect) {
    SelectionReplayErrorGuard errorGuard;
    POINT corners[]{{rect.left, rect.top}, {rect.right, rect.bottom}};
    if (!LPtoDP(dc, corners, ARRAYSIZE(corners)))
        return;
    RECT bounds{
        corners[0].x < corners[1].x ? corners[0].x : corners[1].x,
        corners[0].y < corners[1].y ? corners[0].y : corners[1].y,
        corners[0].x > corners[1].x ? corners[0].x : corners[1].x,
        corners[0].y > corners[1].y ? corners[0].y : corners[1].y};
    if (IsRectEmpty(&bounds))
        return;
    if (popup.hwnd && WindowFromDC(dc) == popup.hwnd) {
        POINT origin{};
        if (!GetDCOrgEx(dc, &origin))
            return;
        OffsetRect(&bounds, origin.x, origin.y);
        popup.replayHighlightRect = bounds;
        popup.replayHighlightSpace = ReplayHighlightSpace::Screen;
        return;
    }
    // A verified drawing DC may belong to the owner or be a memory DC.
    // Remember its bounds relative to the item until its screen rect is known.
    const DRAWITEMSTRUCT* item;
    HWND hwnd;
    if (!t_scope || !MatchPaintTarget(*t_scope, dc, hwnd, item) ||
        hwnd != popup.hwnd || !item ||
        item->CtlType != ODT_MENU || !(item->itemState & ODS_SELECTED) ||
        reinterpret_cast<HMENU>(item->hwndItem) != popup.menu)
        return;
    POINT itemCorners[]{{item->rcItem.left, item->rcItem.top},
                        {item->rcItem.right, item->rcItem.bottom}};
    if (!LPtoDP(dc, itemCorners, ARRAYSIZE(itemCorners)))
        return;
    RECT itemRect{
        itemCorners[0].x < itemCorners[1].x ? itemCorners[0].x : itemCorners[1].x,
        itemCorners[0].y < itemCorners[1].y ? itemCorners[0].y : itemCorners[1].y,
        itemCorners[0].x > itemCorners[1].x ? itemCorners[0].x : itemCorners[1].x,
        itemCorners[0].y > itemCorners[1].y ? itemCorners[0].y : itemCorners[1].y};
    if (!SelectionReplayContains(itemRect, bounds))
        return;
    OffsetRect(&bounds, -itemRect.left, -itemRect.top);
    popup.replayHighlightRect = bounds;
    popup.replayHighlightItemId = item->itemID;
    popup.replayHighlightSpace = ReplayHighlightSpace::Item;
}

void FillHighlightBits(RGBQUAD* bits, int stride,
                       const HighlightGeometry& geometry, COLORREF color,
                       int opacity) {
    if (geometry.Empty() || opacity <= 0)
        return;
    const unsigned fullAlpha = static_cast<unsigned>(opacity * 2.55f + 0.5f);
    const RGBQUAD solidPixel{
        static_cast<BYTE>((GetBValue(color) * fullAlpha + 127) / 255),
        static_cast<BYTE>((GetGValue(color) * fullAlpha + 127) / 255),
        static_cast<BYTE>((GetRValue(color) * fullAlpha + 127) / 255),
        static_cast<BYTE>(fullAlpha)};
    const int width = geometry.width;
    const int height = geometry.height;
    const float inset = geometry.inset;
    const float radius = geometry.radius;

    auto fillSpan = [](RGBQUAD* row, int x0, int x1, RGBQUAD value) {
        for (int x = x0; x < x1; ++x)
            row[x] = value;
    };

    if (radius == 0.0f) {
        const int x0 = std::max(0, static_cast<int>(std::ceil(inset - 0.5f)));
        const int x1 = std::min(width, static_cast<int>(std::ceil(width - inset - 0.5f)));
        const int y0 = std::max(0, static_cast<int>(std::ceil(inset - 0.5f)));
        const int y1 = std::min(height, static_cast<int>(std::ceil(height - inset - 0.5f)));
        for (int y = y0; y < y1; ++y)
            fillSpan(bits + y * stride, x0, x1, solidPixel);
        return;
    }

    const float opacityScale = opacity * 2.55f;
    const BYTE red = GetRValue(color);
    const BYTE green = GetGValue(color);
    const BYTE blue = GetBValue(color);
    auto shadePixel = [&](RGBQUAD* row, int x, int y) {
        float coverage = geometry.Coverage(x, y);
        if (coverage <= 0.0f)
            return;
        if (coverage >= 1.0f) {
            row[x] = solidPixel;
            return;
        }
        unsigned alpha = static_cast<unsigned>(coverage * opacityScale + 0.5f);
        row[x] = {
            static_cast<BYTE>((blue * alpha + 127) / 255),
            static_cast<BYTE>((green * alpha + 127) / 255),
            static_cast<BYTE>((red * alpha + 127) / 255),
            static_cast<BYTE>(alpha)};
    };

    // BPPF_ERASE already zeroed bits; skip exterior pixels and bulk-fill the
    // interior spans where rounded-corner coverage is identically 1.
    const int xStart = std::max(0, static_cast<int>(std::floor(inset)));
    const int xEnd = std::min(width, static_cast<int>(std::ceil(width - inset)));
    const int yStart = std::max(0, static_cast<int>(std::floor(inset)));
    const int yEnd = std::min(height, static_cast<int>(std::ceil(height - inset)));

    const int ySolidTop = std::min(yEnd, std::max(yStart, static_cast<int>(std::ceil(inset))));
    const int ySolidBottom = std::max(ySolidTop, std::min(yEnd, static_cast<int>(std::floor(height - inset))));
    const int xSolidLeft = std::min(xEnd, std::max(xStart, static_cast<int>(std::ceil(inset))));
    const int xSolidRight = std::max(xSolidLeft, std::min(xEnd, static_cast<int>(std::floor(width - inset))));

    const int yFlatTop = std::min(yEnd, std::max(yStart, static_cast<int>(std::ceil(inset + radius - 0.5f))));
    const int yFlatBottom = std::max(yFlatTop, std::min(yEnd, static_cast<int>(std::floor(height - inset - radius + 0.5f))));
    const int xFlatLeft = std::min(xEnd, std::max(xStart, static_cast<int>(std::ceil(inset + radius - 0.5f))));
    const int xFlatRight = std::max(xFlatLeft, std::min(xEnd, static_cast<int>(std::floor(width - inset - radius + 0.5f))));

    for (int y = yStart; y < yEnd; ++y) {
        RGBQUAD* row = bits + y * stride;
        if (y >= yFlatTop && y < yFlatBottom) {
            for (int x = xStart; x < xSolidLeft; ++x)
                shadePixel(row, x, y);
            fillSpan(row, xSolidLeft, xSolidRight, solidPixel);
            for (int x = xSolidRight; x < xEnd; ++x)
                shadePixel(row, x, y);
        } else if (y >= ySolidTop && y < ySolidBottom) {
            for (int x = xStart; x < xFlatLeft; ++x)
                shadePixel(row, x, y);
            fillSpan(row, xFlatLeft, xFlatRight, solidPixel);
            for (int x = xFlatRight; x < xEnd; ++x)
                shadePixel(row, x, y);
        } else {
            for (int x = xStart; x < xEnd; ++x)
                shadePixel(row, x, y);
        }
    }
}

bool DrawHighlight(Popup& popup, HDC dc, const RECT* rect, const RECT* clip) {
    if (!rect || IsRectEmpty(rect))
        return false;
    const Settings settings = ReadSettings();
    if (!settings.highlightOpacity)
        return false;
    if (settings.selectionFade == SelectionFade::Replay)
        popup.replayHighlightSpace = ReplayHighlightSpace::None;
    TextGuard guard;
    int saved = SaveDC(dc);
    if (!saved)
        return false;
    if (clip)
        IntersectClipRect(dc, clip->left, clip->top, clip->right, clip->bottom);
    BP_PAINTPARAMS params{sizeof(params)};
    params.dwFlags = BPPF_ERASE;
    // NULL blend function commits raw ARGB by copy. Repainting a hot item
    // replaces its alpha instead of accumulating it over the previous frame.
    HDC bufferDC = nullptr;
    HPAINTBUFFER buffer =
        BeginBufferedPaint(dc, rect, BPBF_TOPDOWNDIB, &params, &bufferDC);
    if (!buffer) {
        RestoreDC(dc, saved);
        return false;
    }
    RGBQUAD* bits = nullptr;
    int stride = 0;
    HRESULT result = GetBufferedPaintBits(buffer, &bits, &stride);
    int width = rect->right - rect->left, height = rect->bottom - rect->top;
    if (SUCCEEDED(result) && (!bits || stride < width))
        result = E_FAIL;
    if (SUCCEEDED(result)) {
        HighlightGeometry geometry = GetHighlightGeometry(
            settings, width, height, GetDpiForWindow(popup.hwnd));
        int opacity = ClampPercent(settings.highlightOpacity);
        COLORREF color = settings.highlightColor;
        if (settings.highlightUseAccent) {
            if (!popup.haveAccentColor) {
                popup.accentColor = SystemAccentColor();
                popup.haveAccentColor = true;
            }
            color = popup.accentColor;
        }
        if (color == CLR_INVALID)
            color = popup.dark ? RGB(128, 192, 255) : RGB(0, 105, 190);
        FillHighlightBits(bits, stride, geometry, color, opacity);
    }
    if (FAILED(result)) {
        EndBufferedPaint(buffer, FALSE);
        RestoreDC(dc, saved);
        return false;
    }
    HRESULT end = EndBufferedPaint(buffer, TRUE);
    if (FAILED(end)) {
        ETM_LOG(L"Highlight commit failed hwnd=%p hr=0x%08lx", popup.hwnd, end);
        RedrawWindow(popup.hwnd, nullptr, nullptr,
                     RDW_INVALIDATE | RDW_ERASE | RDW_NOCHILDREN);
    } else if (settings.selectionFade == SelectionFade::Replay)
        RememberReplayHighlight(popup, dc, *rect);
    RestoreDC(dc, saved);
    return SUCCEEDED(end);
}

RECT AdjustUahItemRect(HDC dc, const RECT& rect) {
    if (!t_scope || !t_scope->uahPaint)
        return rect;
    const auto* uah = t_scope->uahPaint;
    if (uah->dc != dc || !uah->item)
        return rect;
    const Settings settings = ReadSettings();
    if (!settings.alignUahHighlight || !settings.highlightOpacity)
        return rect;
    const RECT& item = uah->item->rcItem;
    if (IsRectEmpty(&item) ||
        rect.left < item.left || rect.right > item.right ||
        rect.top < item.top || rect.bottom > item.bottom)
        return rect;
    return {item.left, rect.top, item.right, rect.bottom};
}

bool PaintHotItem(HTHEME theme,
                  HDC dc,
                  int part,
                  int state,
                  const RECT* rect,
                  const RECT* clip) {
    if (!rect || IsRectEmpty(rect))
        return false;
    bool keyboardFocus = part == kPopupItemKeyboardFocus;
    if (!keyboardFocus &&
        ((part != MENU_POPUPITEM && part != kPopupItemFocusable) ||
         (state != MPI_HOT && state != MPI_DISABLEDHOT)))
        return false;
    Popup* popup = DrawingPopup(theme, dc);
    if (!popup)
        return false;
    RECT target = AdjustUahItemRect(dc, *rect);
    return DrawHighlight(*popup, dc, &target, clip);
}

bool ClearBackground(HTHEME theme,
                     HDC dc,
                     int part,
                     int state,
                     const RECT* rect,
                     const RECT* clip) {
    if (!rect || IsRectEmpty(rect))
        return false;
    switch (part) {
        case MENU_POPUPBACKGROUND:
        case MENU_POPUPGUTTER:
            break;
        case MENU_POPUPBORDERS:
            if (!ReadSettings().SuppressNativeBorder())
                return false;
            break;
        case MENU_POPUPITEM:
        case kPopupItemFocusable:
            if (state == MPI_HOT || state == MPI_DISABLEDHOT)
                return false;
            break;
        default:
            return false;  // Keep native highlights, checks, arrows and
                           // separators.
    }
    Popup* popup = DrawingPopup(theme, dc);
    if (!popup)
        return false;
    RECT area = (part == MENU_POPUPITEM || part == kPopupItemFocusable)
                    ? AdjustUahItemRect(dc, *rect)
                    : *rect;
    if (clip && !IntersectRect(&area, &area, clip))
        return true;
    // BLACKNESS writes zero-alpha pixels to a composited GDI menu surface.
    return PatBlt(dc, area.left, area.top, area.right - area.left,
                  area.bottom - area.top, BLACKNESS) != FALSE;
}

struct InfoTipPaint {
    HWND hwnd;
    HDC printDC;
    HTHEME theme;
    bool dark;
    bool unthemed;
    int padX;
    int padY;
};
thread_local const InfoTipPaint* t_infoTipPaint = nullptr;

const InfoTipPaint* InfoTipPaintForDC(HDC dc) {
    const auto* paint = t_infoTipPaint;
    return paint && !g_stopping.load(std::memory_order_relaxed) &&
                   (paint->printDC ? paint->printDC == dc
                                   : WindowFromDC(dc) == paint->hwnd)
               ? paint : nullptr;
}

bool PaintInfoTipBackground(HTHEME theme, HDC dc, int part, int state,
                            const RECT* rect, const RECT* clip) {
    if (!rect || IsRectEmpty(rect) || part != TTP_STANDARD)
        return false;
    const auto* paint = InfoTipPaintForDC(dc);
    if (!paint)
        return false;
    // The list-view tooltip can draw with a different Tooltip theme handle
    // from GetWindowTheme(hwnd). The scoped DC still identifies the surface.
    if (theme != paint->theme) {
        wchar_t themeClass[32];
        if (FAILED(g_getThemeClass(theme, themeClass, ARRAYSIZE(themeClass))) ||
            _wcsicmp(themeClass, L"Tooltip") != 0)
            return false;
    }
    RECT area = *rect;
    if (!ReadSettings().SuppressNativeBorder()) {
        // The standard tooltip theme is an image with a one-pixel outline.
        // DTBG_OMITCONTENT still draws its opaque center. Keep only the edge.
        InflateRect(&area, -1, -1);
        if (IsRectEmpty(&area))
            return false;
        int saved = SaveDC(dc);
        if (!saved)
            return false;
        bool clipped = (!clip || IntersectClipRect(dc, clip->left, clip->top,
                                                    clip->right, clip->bottom) != ERROR) &&
                       ExcludeClipRect(dc, area.left, area.top, area.right,
                                       area.bottom) != ERROR;
        t_infoTipPaint = nullptr;
        HRESULT result = clipped
            ? g_drawThemeBackgroundEx(theme, dc, part, state, rect, nullptr)
            : E_FAIL;
        t_infoTipPaint = paint;
        RestoreDC(dc, saved);
        if (FAILED(result))
            return false;
    }
    if (clip && !IntersectRect(&area, &area, clip))
        return true;
    return PatBlt(dc, area.left, area.top, area.right - area.left,
                  area.bottom - area.top, BLACKNESS) != FALSE;
}

COLORREF MenuTextColor(bool dark, bool disabled) {
    return dark ? (disabled ? RGB(155, 155, 155) : RGB(245, 245, 245))
                : (disabled ? RGB(120, 120, 120) : RGB(25, 25, 25));
}

void SetMenuTextColor(DTTOPTS& options, bool dark, int state) {
    if (options.dwFlags & DTT_STATEID)
        state = options.iStateId;
    options.dwFlags |= DTT_TEXTCOLOR;
    options.crText = MenuTextColor(dark, state == MPI_DISABLED || state == MPI_DISABLEDHOT);
}

HTHEME MenuBackgroundTheme(HTHEME theme, HDC dc, int part) {
    if (part < MENU_POPUPCHECK || part > kPopupItemFocusable)
        return theme;
    const Popup* popup = DrawingPopup(theme, dc);
    if (!popup)
        return theme;
    if (part == MENU_POPUPCHECK || part == MENU_POPUPCHECKBACKGROUND ||
        part == MENU_POPUPSUBMENU ||
        (part >= MENU_SYSTEMCLOSE && part <= MENU_SYSTEMRESTORE))
        return ReadSettings().MatchMenuForeground() ? popup->palette : theme;
    return popup->palette;
}

HRESULT WINAPI DrawThemeBackgroundHook(HTHEME theme,
                                       HDC dc,
                                       int part,
                                       int state,
                                       const RECT* rect,
                                       const RECT* clip) {
    if (!t_scope && !t_infoTipPaint) {
        [[clang::musttail]] return g_drawThemeBackground(theme, dc, part, state,
                                                         rect, clip);
    }
    CallGuard call;
    if (t_infoTipPaint && PaintInfoTipBackground(theme, dc, part, state, rect, clip))
        return S_OK;
    if (PaintHotItem(theme, dc, part, state, rect, clip))
        return S_OK;
    if (ClearBackground(theme, dc, part, state, rect, clip))
        return S_OK;
    return g_drawThemeBackground(MenuBackgroundTheme(theme, dc, part), dc,
                                 part, state, rect, clip);
}

HRESULT WINAPI DrawThemeBackgroundExHook(HTHEME theme,
                                         HDC dc,
                                         int part,
                                         int state,
                                         const RECT* rect,
                                         const DTBGOPTS* opts) {
    if (!t_scope && !t_infoTipPaint) {
        [[clang::musttail]] return g_drawThemeBackgroundEx(theme, dc, part,
                                                           state, rect, opts);
    }
    CallGuard call;
    if (t_infoTipPaint && (!opts || (opts->dwSize == sizeof(*opts) &&
                                   !(opts->dwFlags & ~DTBG_CLIPRECT))) &&
        PaintInfoTipBackground(theme, dc, part, state, rect,
            opts && (opts->dwFlags & DTBG_CLIPRECT) ? &opts->rcClip : nullptr))
        return S_OK;
    // Preserve uncommon omit-border/content and mirrored drawing options.
    if ((!opts || (opts->dwSize == sizeof(*opts) &&
                   !(opts->dwFlags & ~DTBG_CLIPRECT))) &&
        PaintHotItem(
            theme, dc, part, state, rect,
            opts && (opts->dwFlags & DTBG_CLIPRECT) ? &opts->rcClip : nullptr))
        return S_OK;
    if ((!opts || (opts->dwSize == sizeof(*opts) &&
                   !(opts->dwFlags & ~DTBG_CLIPRECT))) &&
        ClearBackground(
            theme, dc, part, state, rect,
            opts && (opts->dwFlags & DTBG_CLIPRECT) ? &opts->rcClip : nullptr))
        return S_OK;
    return g_drawThemeBackgroundEx(MenuBackgroundTheme(theme, dc, part), dc,
                                   part, state, rect, opts);
}

bool DrawCompositedText(HTHEME& theme,
                        HDC dc,
                        int part,
                        int state,
                        PCWSTR text,
                        int length,
                        DWORD flags,
                        RECT* rect,
                        const DTTOPTS* options,
                        bool composite,
                        HRESULT* result) {
    if (!rect || IsRectEmpty(rect) || (flags & DT_CALCRECT) ||
        (part != MENU_POPUPITEM && part != kPopupItemFocusable) ||
        (options && (options->dwSize != sizeof(*options) ||
                     (options->dwFlags & DTT_CALCRECT))))
        return false;
    const Popup* popup = DrawingPopup(theme, dc);
    if (!popup)
        return false;
    const bool matching = ReadSettings().MatchMenuForeground();
    if (matching)
        theme = popup->palette;
    if (!composite)
        return false;
    if (options && (options->dwFlags & DTT_CALLBACK)) {
        if (!matching)
            return false;
        DTTOPTS adjusted = *options;
        SetMenuTextColor(adjusted, popup->dark, state);
        TextGuard guard;
        *result = g_drawThemeTextEx(theme, dc, part, state, text, length,
                                    flags, rect, &adjusted);
        return true;
    }
    TextGuard textGuard;
    // Top-down DIB is required by DTT_COMPOSITED. Clear only the temporary
    // buffer; EndBufferedPaint alpha-blends the glyphs over the existing menu.
    BP_PAINTPARAMS paint{sizeof(paint)};
    paint.dwFlags = BPPF_ERASE;
    BLENDFUNCTION blend{AC_SRC_OVER, 0, 255, AC_SRC_ALPHA};
    paint.pBlendFunction = &blend;
    HDC bufferDC = nullptr;
    HPAINTBUFFER buffer =
        BeginBufferedPaint(dc, rect, BPBF_TOPDOWNDIB, &paint, &bufferDC);
    if (!buffer)
        return false;
    DTTOPTS opts{};
    if (options)
        opts = *options;
    opts.dwSize = sizeof(opts);
    opts.dwFlags |= DTT_COMPOSITED;
    if (matching)
        SetMenuTextColor(opts, popup->dark, state);
    HGDIOBJ font = GetCurrentObject(dc, OBJ_FONT);
    if (font)
        SelectObject(bufferDC, font);
    RECT bounds = *rect;
    *result = g_drawThemeTextEx(theme, bufferDC, part, state, text, length,
                                flags, &bounds, &opts);
    HRESULT end = EndBufferedPaint(buffer, SUCCEEDED(*result));
    return SUCCEEDED(*result) && SUCCEEDED(end);
}

HRESULT WINAPI DrawThemeTextHook(HTHEME theme,
                                 HDC dc,
                                 int part,
                                 int state,
                                 PCWSTR text,
                                 int length,
                                 DWORD flags,
                                 DWORD flags2,
                                 const RECT* rect) {
    if (!t_scope) {
        [[clang::musttail]] return g_drawThemeText(theme, dc, part, state, text,
                                                   length, flags, flags2, rect);
    }
    CallGuard call;
    RECT bounds = rect ? *rect : RECT{};
    HRESULT result;
    if (DrawCompositedText(theme, dc, part, state, text, length,
                           flags, &bounds, nullptr, !flags2, &result))
        return result;
    return g_drawThemeText(theme, dc, part, state, text, length, flags, flags2,
                           rect);
}

HRESULT WINAPI DrawThemeTextExHook(HTHEME theme,
                                   HDC dc,
                                   int part,
                                   int state,
                                   PCWSTR text,
                                   int length,
                                   DWORD flags,
                                   RECT* rect,
                                   const DTTOPTS* options) {
    if (!t_scope) {
        [[clang::musttail]] return g_drawThemeTextEx(
            theme, dc, part, state, text, length, flags, rect, options);
    }
    CallGuard call;
    // Explorer owner-draw composites captions into its own DIB. Change the
    // color there, retaining its callback, font and alpha blend.
    const auto* paint = ShellTextPaintForDC(dc);
    if (paint && !(flags & DT_CALCRECT) &&
        (part == MENU_POPUPITEM || part == kPopupItemFocusable) &&
        options && options->dwSize == sizeof(*options) &&
        (options->dwFlags & DTT_COMPOSITED) && !(options->dwFlags & DTT_CALCRECT) &&
        IsMenuTheme(theme)) {
        DTTOPTS adjusted = *options;
        SetMenuTextColor(adjusted, paint->dark, state);
        TextGuard guard;
        return g_drawThemeTextEx(theme, dc, part, state, text, length, flags, rect,
                                 &adjusted);
    }
    HRESULT result;
    if (DrawCompositedText(theme, dc, part, state, text, length, flags, rect,
                           options, true, &result))
        return result;
    return g_drawThemeTextEx(theme, dc, part, state, text, length, flags, rect,
                             options);
}

// Work only on an owned copy obtained through public GDI. Never modify a menu
// bitmap, the selected source bitmap, or Shell's private item-data structures.
bool PrepareIconBitmap(HDC source,
                       HBITMAP original,
                       const BITMAP& sourceInfo,
                       POINT origin,
                       int width,
                       int height,
                       IconSurface& target) {
    DIBSECTION originalSection{};
    bool originalDib =
        GetObjectW(original, sizeof(originalSection), &originalSection) ==
            sizeof(originalSection) &&
        originalSection.dsBm.bmBits;
    HBITMAP copy = static_cast<HBITMAP>(CopyImage(
        original, IMAGE_BITMAP, 0, 0, originalDib ? LR_CREATEDIBSECTION : 0));
    if (!copy || copy == original)
        return false;
    DIBSECTION section{};
    int objectSize = GetObjectW(copy, sizeof(section), &section);
    BITMAPINFO info{};
    info.bmiHeader = {sizeof(BITMAPINFOHEADER), width, -height, 1, 32, BI_RGB};
    RGBQUAD* pixels = nullptr;
    target.bitmap =
        CreateDIBSection(nullptr, &info, DIB_RGB_COLORS,
                         reinterpret_cast<void**>(&pixels), nullptr, 0);
    bool read = false;
    GdiFlush();  // Synchronize GDI before CPU reads from the owned copy.
    if (target.bitmap && pixels && objectSize == sizeof(DIBSECTION) &&
        section.dsBm.bmBits) {
        const BITMAP& bitmap = section.dsBm;
        int bytes = bitmap.bmBitsPixel / 8;
        bool rgb = section.dsBmih.biCompression == BI_RGB ||
                   (section.dsBmih.biCompression == BI_BITFIELDS &&
                    bytes == 4 && section.dsBitfields[0] == 0x00ff0000 &&
                    section.dsBitfields[1] == 0x0000ff00 &&
                    section.dsBitfields[2] == 0x000000ff);
        if (rgb && bitmap.bmPlanes == 1 && (bytes == 3 || bytes == 4) &&
            bitmap.bmWidth == sourceInfo.bmWidth &&
            bitmap.bmHeight == sourceInfo.bmHeight &&
            bitmap.bmWidthBytes >= bitmap.bmWidth * bytes &&
            (section.dsBmih.biHeight == bitmap.bmHeight ||
             section.dsBmih.biHeight == -bitmap.bmHeight)) {
            const auto data = static_cast<const BYTE*>(bitmap.bmBits);
            for (int y = 0; y < height; ++y) {
                int row = section.dsBmih.biHeight < 0
                              ? origin.y + y
                              : bitmap.bmHeight - 1 - origin.y - y;
                for (int x = 0; x < width; ++x) {
                    const BYTE* pixel = data + row * bitmap.bmWidthBytes +
                                        (origin.x + x) * bytes;
                    pixels[y * width + x] = {pixel[0], pixel[1], pixel[2],
                                             bytes == 4 ? pixel[3] : BYTE{0}};
                }
            }
            read = true;
        }
    } else if (target.bitmap && pixels && objectSize == sizeof(BITMAP) &&
               !section.dsBm.bmBits) {
        // Only an unselected DDB is passed to GetDIBits. DIB sections above
        // are read directly, using their explicit orientation and stride.
        auto sourcePixels = static_cast<RGBQUAD*>(HeapAlloc(
            GetProcessHeap(), 0,
            sourceInfo.bmWidth * sourceInfo.bmHeight * sizeof(RGBQUAD)));
        info.bmiHeader.biWidth = sourceInfo.bmWidth;
        info.bmiHeader.biHeight = -sourceInfo.bmHeight;
        read = sourcePixels &&
               GetDIBits(source, copy, 0, sourceInfo.bmHeight, sourcePixels,
                         &info, DIB_RGB_COLORS) == sourceInfo.bmHeight;
        if (read)
            for (int y = 0; y < height; ++y)
                for (int x = 0; x < width; ++x)
                    pixels[y * width + x] =
                        sourcePixels[(origin.y + y) * sourceInfo.bmWidth +
                                     origin.x + x];
        if (sourcePixels)
            HeapFree(GetProcessHeap(), 0, sourcePixels);
    }
    DeleteObject(copy);
    if (!read)
        return false;
    // Neither DIB metadata nor channel values identify straight vs.
    // premultiplied alpha. Only RGB transfers with uniformly absent/opaque
    // alpha can be repaired; preserve all other representations natively.
    if (sourceInfo.bmBitsPixel == 32) {
        bool anyAlpha = false, allOpaque = true;
        for (int i = 0; i < width * height; ++i) {
            anyAlpha |= pixels[i].rgbReserved != 0;
            allOpaque &= pixels[i].rgbReserved == 255;
        }
        if (anyAlpha && !allOpaque)
            return false;
    }
    for (int i = 0; i < width * height; ++i)
        pixels[i].rgbReserved = 255;

    // Remove only a connected corner background, never interior white/black
    // details. Existing semi-transparent assets keep their original alpha.
    if (ReadSettings().removeIconBackground) {
        RGBQUAD key = pixels[0];
        auto matchesKey = [key](const RGBQUAD& p) {
            return std::abs(int(p.rgbRed) - key.rgbRed) <= 8 &&
                   std::abs(int(p.rgbGreen) - key.rgbGreen) <= 8 &&
                   std::abs(int(p.rgbBlue) - key.rgbBlue) <= 8;
        };
        bool neutral =
            (key.rgbRed > 235 && key.rgbGreen > 235 && key.rgbBlue > 235) ||
            (key.rgbRed < 16 && key.rgbGreen < 16 && key.rgbBlue < 16) ||
            (key.rgbRed > 235 && key.rgbBlue > 235 && key.rgbGreen < 16);
        unsigned corners = matchesKey(pixels[width - 1]) +
                           matchesKey(pixels[(height - 1) * width]) +
                           matchesKey(pixels[width * height - 1]);
        if (neutral && corners >= 2) {
            auto queue = static_cast<unsigned*>(HeapAlloc(
                GetProcessHeap(), 0, width * height * sizeof(unsigned)));
            if (queue) {
                unsigned head = 0, tail = 0;
                auto add = [&](int index) {
                    if (pixels[index].rgbReserved &&
                        matchesKey(pixels[index])) {
                        pixels[index] = {};
                        queue[tail++] = static_cast<unsigned>(index);
                    }
                };
                add(0);
                add(width - 1);
                add((height - 1) * width);
                add(width * height - 1);
                while (head < tail) {
                    unsigned index = queue[head++];
                    int x = index % width, y = index / width;
                    if (x)
                        add(index - 1);
                    if (x + 1 < width)
                        add(index + 1);
                    if (y)
                        add(index - width);
                    if (y + 1 < height)
                        add(index + width);
                }
                HeapFree(GetProcessHeap(), 0, queue);
            }
        }
    }
    for (int i = 0; i < width * height; ++i)
        if (!pixels[i].rgbReserved)
            pixels[i] = {};
    target.dc = CreateCompatibleDC(source);
    if (!target.dc)
        return false;
    target.old = SelectObject(target.dc, target.bitmap);
    return target.old && target.old != HGDI_ERROR;
}

bool PrepareIcon(HDC source,
                 int sx,
                 int sy,
                 int width,
                 int height,
                 IconSurface& target) {
    HBITMAP original =
        static_cast<HBITMAP>(GetCurrentObject(source, OBJ_BITMAP));
    BITMAP sourceInfo{};
    if (!original ||
        GetObjectW(original, sizeof(sourceInfo), &sourceInfo) !=
            sizeof(sourceInfo) ||
        sourceInfo.bmBitsPixel <= 1 || sourceInfo.bmWidth < 2 ||
        sourceInfo.bmHeight < 2 || sourceInfo.bmWidth > 256 ||
        sourceInfo.bmHeight > 256 || width < 2 || height < 2 ||
        GetMapMode(source) != MM_TEXT)
        return false;
    // Restrict repair to an unscaled source rectangle. Leave transformed and
    // mirrored transfers to GDI instead of guessing which bitmap pixels apply.
    if (GetGraphicsMode(source) == GM_ADVANCED) {
        XFORM transform{};
        if (!GetWorldTransform(source, &transform) || transform.eM11 != 1 ||
            transform.eM22 != 1 || transform.eM12 != 0 || transform.eM21 != 0 ||
            transform.eDx != 0 || transform.eDy != 0)
            return false;
    }
    POINT origin{sx, sy};
    if ((GetLayout(source) & LAYOUT_RTL) || !LPtoDP(source, &origin, 1) ||
        origin.x < 0 || origin.y < 0 || width > sourceInfo.bmWidth ||
        height > sourceInfo.bmHeight || origin.x > sourceInfo.bmWidth - width ||
        origin.y > sourceInfo.bmHeight - height)
        return false;
    return PrepareIconBitmap(source, original, sourceInfo, origin, width,
                             height, target);
}

bool IsIconTransfer(HDC destination, HDC source, int width, int height) {
    return !t_bitmapDepth && !t_textDepth &&
           t_scope && t_scope->drawingItem && destination != source &&
           destination == t_scope->drawingItem->hDC && width >= 4 &&
           height >= 4 && width <= 128 && height <= 128 &&
           width * 2 >= height && height * 2 >= width &&
           ReadSettings().repairIcons &&
           DrawingPopupForDC(destination);
}

BOOL WINAPI BitBltHook(HDC destination,
                       int x,
                       int y,
                       int width,
                       int height,
                       HDC source,
                       int sx,
                       int sy,
                       DWORD operation) {
    if (!t_scope) {
        [[clang::musttail]] return g_bitBlt(destination, x, y, width, height,
                                            source, sx, sy, operation);
    }
    CallGuard call;
    if (operation == SRCCOPY &&
        IsIconTransfer(destination, source, width, height)) {
        BitmapGuard guard;
        IconSurface icon;
        if (PrepareIcon(source, sx, sy, width, height, icon)) {
            BLENDFUNCTION blend{AC_SRC_OVER, 0, 255, AC_SRC_ALPHA};
            if (g_alphaBlend(destination, x, y, width, height, icon.dc, 0, 0,
                             width, height, blend)) {
                return TRUE;
            }
        }
    }
    return g_bitBlt(destination, x, y, width, height, source, sx, sy,
                    operation);
}

BOOL WINAPI StretchBltHook(HDC destination,
                           int x,
                           int y,
                           int width,
                           int height,
                           HDC source,
                           int sx,
                           int sy,
                           int sw,
                           int sh,
                           DWORD operation) {
    if (!t_scope) {
        [[clang::musttail]] return g_stretchBlt(destination, x, y, width,
                                                height, source, sx, sy, sw, sh,
                                                operation);
    }
    CallGuard call;
    if (operation == SRCCOPY &&
        IsIconTransfer(destination, source, width, height)) {
        BitmapGuard guard;
        IconSurface icon;
        if (PrepareIcon(source, sx, sy, sw, sh, icon)) {
            BLENDFUNCTION blend{AC_SRC_OVER, 0, 255, AC_SRC_ALPHA};
            if (g_alphaBlend(destination, x, y, width, height, icon.dc, 0, 0,
                             sw, sh, blend)) {
                return TRUE;
            }
        }
    }
    return g_stretchBlt(destination, x, y, width, height, source, sx, sy, sw,
                        sh, operation);
}

BOOL WINAPI AlphaBlendHook(HDC destination,
                           int x,
                           int y,
                           int width,
                           int height,
                           HDC source,
                           int sx,
                           int sy,
                           int sw,
                           int sh,
                           BLENDFUNCTION blend) {
    if (!t_scope) {
        [[clang::musttail]] return g_alphaBlend(
            destination, x, y, width, height, source, sx, sy, sw, sh, blend);
    }
    CallGuard call;
    if (IsIconTransfer(destination, source, width, height) &&
        blend.BlendOp == AC_SRC_OVER && !blend.BlendFlags &&
        !blend.AlphaFormat) {
        BitmapGuard guard;
        IconSurface icon;
        if (PrepareIcon(source, sx, sy, sw, sh, icon)) {
            BLENDFUNCTION repairedBlend = blend;
            repairedBlend.AlphaFormat = AC_SRC_ALPHA;
            if (g_alphaBlend(destination, x, y, width, height, icon.dc, 0, 0,
                             sw, sh, repairedBlend)) {
                return TRUE;
            }
        }
    }
    return g_alphaBlend(destination, x, y, width, height, source, sx, sy, sw,
                        sh, blend);
}

int WINAPI FillRectHook(HDC dc, const RECT* rect, HBRUSH brush) {
    if (!t_scope && !t_infoTipPaint) {
        [[clang::musttail]] return g_fillRect(dc, rect, brush);
    }
    CallGuard call;
    if (const auto* paint = !t_textDepth && rect && !IsRectEmpty(rect) && brush
                                ? InfoTipPaintForDC(dc)
                                : nullptr;
        paint && paint->unthemed) {
        return PatBlt(dc, rect->left, rect->top, rect->right - rect->left,
                      rect->bottom - rect->top, BLACKNESS)
                   ? 1
                   : 0;
    }
    // An unrelated double-buffered control can repaint during the menu loop.
    // Only accept the DC from the verified, synchronous WM_DRAWITEM context.
    Popup* popup = !t_textDepth && rect && t_scope && t_scope->drawingItem &&
                           t_scope->drawingItem->hDC == dc
                       ? DrawingPopupForDC(dc)
                       : nullptr;
    if (popup && brush) {
        const DRAWITEMSTRUCT* item = t_scope->drawingItem;
        bool selected = item && (item->itemState & ODS_SELECTED);
        bool fullRow = item &&
                       rect->right - rect->left >=
                           item->rcItem.right - item->rcItem.left - 12 &&
                       rect->bottom - rect->top >=
                           item->rcItem.bottom - item->rcItem.top - 2;
        bool background = brush == popup->oldBrush ||
                          brush == GetSysColorBrush(COLOR_MENU) ||
                          brush == reinterpret_cast<HBRUSH>(COLOR_MENU + 1) ||
                          brush == GetStockObject(BLACK_BRUSH);
        LOGBRUSH info{};
        if (!background &&
            GetObjectW(brush, sizeof(info), &info) == sizeof(info) &&
            info.lbStyle == BS_SOLID && info.lbColor == GetSysColor(COLOR_MENU))
            background = true;
        if (selected && fullRow && DrawHighlight(*popup, dc, rect, nullptr))
            return 1;
        if (background && !selected) {
            return PatBlt(dc, rect->left, rect->top, rect->right - rect->left,
                          rect->bottom - rect->top, BLACKNESS)
                       ? 1
                       : 0;
        }
    }
    return g_fillRect(dc, rect, brush);
}

int WINAPI
DrawTextHook(HDC dc, PCWSTR text, int length, RECT* rect, UINT flags) {
    if (!t_scope && !t_infoTipPaint) {
        [[clang::musttail]] return g_drawText(dc, text, length, rect, flags);
    }
    CallGuard call;
    if (t_textDepth || !rect || IsRectEmpty(rect) ||
        (flags & (DT_CALCRECT | DT_MODIFYSTRING | DT_INTERNAL)))
        return g_drawText(dc, text, length, rect, flags);

    RECT drawRect = *rect;
    HTHEME theme;
    int part, state;
    COLORREF color;
    if (const auto* paint = InfoTipPaintForDC(dc)) {
        theme = paint->theme;
        part = TTP_STANDARD;
        state = TTSS_NORMAL;
        color = paint->dark ? RGB(245, 245, 245) : RGB(25, 25, 25);
        if (paint->padX || paint->padY)
            OffsetRect(&drawRect, paint->padX, paint->padY);
    } else {
        const DRAWITEMSTRUCT* item;
        const Popup* popup = DrawingPopupForDC(dc, &item);
        if (!popup || !item)
            return g_drawText(dc, text, length, rect, flags);
        const bool matching = ReadSettings().MatchMenuForeground();
        if (!matching && item != t_scope->drawingItem)
            return g_drawText(dc, text, length, rect, flags);
        bool disabled = item->itemState & (ODS_DISABLED | ODS_GRAYED);
        theme = popup->palette;
        part = MENU_POPUPITEM;
        state = disabled ? MPI_DISABLED : MPI_NORMAL;
        color = matching ? MenuTextColor(popup->dark, disabled) : GetTextColor(dc);
    }

    TextGuard textGuard;
    BP_PAINTPARAMS params{sizeof(params)};
    params.dwFlags = BPPF_ERASE;
    BLENDFUNCTION blend{AC_SRC_OVER, 0, 255, AC_SRC_ALPHA};
    params.pBlendFunction = &blend;
    HDC bufferDC = nullptr;
    HPAINTBUFFER buffer =
        BeginBufferedPaint(dc, &drawRect, BPBF_TOPDOWNDIB, &params, &bufferDC);
    if (!buffer)
        return g_drawText(dc, text, length, rect, flags);
    if (HGDIOBJ font = GetCurrentObject(dc, OBJ_FONT))
        SelectObject(bufferDC, font);
    SetBkMode(bufferDC, TRANSPARENT);
    SetTextColor(bufferDC, color);
    int height = 0;
    DTTOPTS opts{sizeof(opts)};
    opts.dwFlags = DTT_COMPOSITED | DTT_TEXTCOLOR | DTT_CALLBACK;
    opts.crText = color;
    opts.lParam = reinterpret_cast<LPARAM>(&height);
    opts.pfnDrawTextCallback = [](HDC target, LPWSTR content, int count,
                                  LPRECT bounds, UINT format,
                                  LPARAM param) -> int {
        int result = g_drawText(target, content, count, bounds, format);
        *reinterpret_cast<int*>(param) = result;
        return result;
    };
    RECT bounds = drawRect;
    HRESULT result = g_drawThemeTextEx(theme, bufferDC, part, state, text,
                                       length, flags, &bounds, &opts);
    HRESULT end = EndBufferedPaint(buffer, SUCCEEDED(result));
    if (FAILED(result) || FAILED(end))
        return g_drawText(dc, text, length, rect, flags);
    return height;
}

template <typename Invoke>
BOOL TrackMenu(HMENU menu, HWND owner, UINT flags, Invoke invoke) {
    CallGuard call;
    DWORD incomingError = GetLastError();
    PCWSTR reason = L"nested bypass";
    bool requestEffects = !t_bypassDepth && EffectsAllowed(&reason);
    bool buffered = false;
    BOOL result;
    DWORD resultError;
    {
        MenuScope scope(menu, owner, requestEffects);
        // BufferedPaint must be initialized on each rendering thread. Pending
        // callbacks remain inert so initialization cannot modify a popup.
        if (scope.Ready()) {
            HRESULT paintResult = BufferedPaintInit();
            buffered = SUCCEEDED(paintResult);
            if (!buffered) {
                reason = L"buffered painting unavailable";
                ETM_LOG(L"BufferedPaintInit owner=%p hr=0x%08lx", owner,
                        paintResult);
            }
        } else if (requestEffects) {
            reason = L"menu callbacks unavailable";
        }
        const Settings activeSettings = ReadSettings();
        if (buffered && EffectsAllowed(activeSettings, &reason))
            scope.allowed = true;
        ETM_LOG(
            L"Tracking owner=%p material=%s effects=%d reason=%s flags=0x%x",
            owner, MaterialName(activeSettings.material), scope.allowed, reason,
            flags);
        if (scope.allowed) {
            SetLastError(incomingError);
            result = invoke(flags);
            resultError = GetLastError();
            if (scope.clickCommand) {
                // Queue only after the native popup is gone: its saved-bits
                // teardown must not overwrite a newly shown replay surface.
                bool queued = SubmitSelectionReplay(scope.commandReplay);
                scope.commandReplay = nullptr;
                ETM_LOG(L"Click owner=%p command=%u mode=%u replayQueued=%d",
                        owner, scope.commandId,
                        static_cast<unsigned>(ReadSettings().selectionFade), queued);
                // Position-based menus do not return a command ID, even with
                // TPM_RETURNCMD; that flag still suppresses notifications.
                result = flags & TPM_RETURNCMD
                             ? (scope.commandStyle & MNS_NOTIFYBYPOS
                                    ? 0
                                    : scope.commandId)
                             : TRUE;
                if (!(flags & (TPM_RETURNCMD | TPM_NONOTIFY))) {
                    if (scope.commandStyle & MNS_NOTIFYBYPOS)
                        PostMessageW(owner, WM_MENUCOMMAND,
                                     scope.commandPosition,
                                     reinterpret_cast<LPARAM>(scope.commandMenu));
                    else
                        PostMessageW(owner, WM_COMMAND, scope.commandId, 0);
                }
            }
        } else {
            // Ctrl may have become pressed during setup, or setup may have
            // failed. Finish all rendering cleanup BEFORE invoking Windows,
            // and forward the original flags through every fallback path.
            scope.DetachCallbacks();
            if (buffered) {
                BufferedPaintUnInit();
                buffered = false;
            }
            struct Bypass {
                Bypass() { ++t_bypassDepth; }
                ~Bypass() { --t_bypassDepth; }
            } bypass;
            SetLastError(incomingError);
            result = invoke(flags);
            resultError = GetLastError();
        }
    }
    if (buffered)
        BufferedPaintUnInit();
    ETM_LOG(L"Tracking ended owner=%p result=%d lastError=%lu", owner, result,
            resultError);
    SetLastError(resultError);
    return result;
}

BOOL WINAPI TrackPopupMenuHook(HMENU menu,
                               UINT flags,
                               int x,
                               int y,
                               int reserved,
                               HWND owner,
                               const RECT* exclude) {
    return TrackMenu(menu, owner, flags, [&](UINT actualFlags) {
        return g_trackPopupMenu(menu, actualFlags, x, y, reserved, owner,
                                exclude);
    });
}

BOOL WINAPI TrackPopupMenuExHook(HMENU menu,
                                 UINT flags,
                                 int x,
                                 int y,
                                 HWND owner,
                                 LPTPMPARAMS params) {
    return TrackMenu(menu, owner, flags, [&](UINT actualFlags) {
        return g_trackPopupMenuEx(menu, actualFlags, x, y, owner, params);
    });
}

bool OpensWindowMenu(UINT message, WPARAM wParam, LPARAM lParam) {
    if (message == WM_SYSCOMMAND) {
        UINT command = static_cast<UINT>(wParam) & 0xfff0;
        return command == SC_MOUSEMENU || command == SC_KEYMENU;
    }
    if (message == WM_NCRBUTTONUP)
        return wParam == HTCAPTION || wParam == HTSYSMENU;
    return message == WM_CONTEXTMENU && lParam != -1;
}

LRESULT CALLBACK WindowMenuOwnerSubclass(HWND hwnd, UINT message, WPARAM wParam,
                                          LPARAM lParam, DWORD_PTR) {
    if (t_scope || !OpensWindowMenu(message, wParam, lParam))
        return DefSubclassProc(hwnd, message, wParam, lParam);

    DWORD incomingError = GetLastError();
    PCWSTR reason;
    if (!EffectsAllowed(&reason)) {
        ETM_LOG(L"Title bar menu bypass owner=%p reason=%s", hwnd, reason);
        SetLastError(incomingError);
        return DefSubclassProc(hwnd, message, wParam, lParam);
    }

    CallGuard call;
    bool buffered;
    LRESULT result;
    DWORD resultError;
    {
        // Explorer can enter the menu loop without calling the exported
        // DefWindowProcW. Observe the owner before forwarding its message;
        // only a system WM_INITMENUPOPUP authorizes rendering.
        MenuScope scope(nullptr, hwnd, true, true);
        HRESULT paint = scope.Ready() ? BufferedPaintInit() : E_FAIL;
        buffered = SUCCEEDED(paint);
        if (!buffered)
            reason = L"menu callbacks or buffered painting unavailable";
        scope.allowed = buffered && EffectsAllowed(&reason);
        ETM_LOG(L"Title bar menu entry owner=%p message=0x%x effects=%d reason=%s",
                hwnd, message, scope.allowed, reason);
        if (!scope.allowed)
            scope.DetachCallbacks();
        SetLastError(incomingError);
        result = DefSubclassProc(hwnd, message, wParam, lParam);
        resultError = GetLastError();
        if (scope.clickCommand) {
            // The native loop has dismissed the popup. Preserve synchronous
            // WM_SYSCOMMAND and its original mouse coordinates.
            scope.DetachCallbacks();
            bool queued = SubmitSelectionReplay(scope.commandReplay);
            scope.commandReplay = nullptr;
            ETM_LOG(L"Title bar click owner=%p command=0x%x replayQueued=%d",
                    hwnd, scope.commandId, queued);
            SendMessageW(hwnd, WM_SYSCOMMAND, scope.commandId, scope.commandPoint);
        }
    }
    if (buffered)
        BufferedPaintUnInit();
    SetLastError(resultError);
    return result;
}

constexpr PCWSTR kExplorerWindowClass = L"CabinetWClass";

bool WindowClassIs(HWND hwnd, PCWSTR expected) {
    wchar_t name[32];
    return hwnd && GetClassNameW(hwnd, name, ARRAYSIZE(name)) &&
           _wcsicmp(name, expected) == 0;
}

bool IsLocalWindow(HWND hwnd) {
    DWORD pid = 0;
    return GetWindowThreadProcessId(hwnd, &pid) && pid == GetCurrentProcessId();
}

bool IsWindowMenuOwner(HWND hwnd) {
    return IsLocalWindow(hwnd) && WindowClassIs(hwnd, kExplorerWindowClass);
}

bool IsDesktopHost(HWND hwnd) {
    return IsLocalWindow(hwnd) &&
        (WindowClassIs(hwnd, L"Progman") || WindowClassIs(hwnd, L"WorkerW"));
}

constexpr PCWSTR kInfoTipStateProperty = L"ExplorerTranslucentMenus.InfoTipState";
UINT g_detachInfoTipMessage;

HWND FindVisibleShellView(HWND duiHost) {
    for (HWND sink = FindWindowExW(duiHost, nullptr, L"CtrlNotifySink", nullptr);
         sink;
         sink = FindWindowExW(duiHost, sink, L"CtrlNotifySink", nullptr)) {
        if (!IsWindowVisible(sink))
            continue;
        HWND view = FindWindowExW(sink, nullptr, L"SHELLDLL_DefView", nullptr);
        if (view && IsWindowVisible(view))
            return view;
    }
    return nullptr;
}

bool PointerInStatusBarBand(HWND duiHost) {
    HWND shellView = FindVisibleShellView(duiHost);
    if (!shellView)
        return false;
    RECT duiRect{}, viewRect{};
    POINT cursor{};
    if (!GetWindowRect(duiHost, &duiRect) ||
        !GetWindowRect(shellView, &viewRect) ||
        !GetCursorPos(&cursor))
        return false;
    if (IsRectEmpty(&duiRect) || IsRectEmpty(&viewRect) ||
        viewRect.bottom <= duiRect.top || viewRect.bottom >= duiRect.bottom)
        return false;
    RECT band{duiRect.left, viewRect.bottom, duiRect.right, duiRect.bottom};
    return PtInRect(&band, cursor) != FALSE;
}

PCWSTR InfoTipLabel(HWND source) {
    if (WindowClassIs(source, WC_TREEVIEWW))
        return L"Navigation label tooltip";
    if (WindowClassIs(GetAncestor(source, GA_PARENT), L"DUIViewWndClassName"))
        return L"Status bar tooltip";
    return L"File InfoTip";
}

HWND InfoTipSource(HWND hwnd, bool& noCurrentTool, bool show, HWND activeSource) {
    HWND owner = GetWindow(hwnd, GW_OWNER);
    if (GetWindowLongPtrW(hwnd, GWL_STYLE) & TTS_BALLOON)
        return nullptr;
    TOOLINFOW tool{sizeof(tool)};
    if (!SendMessageW(hwnd, TTM_GETCURRENTTOOLW, 0, reinterpret_cast<LPARAM>(&tool))) {
        noCurrentTool = true;
        return nullptr;
    }
    HWND target = (tool.uFlags & TTF_IDISHWND)
        ? reinterpret_cast<HWND>(tool.uId) : tool.hwnd;
    if (GetWindowThreadProcessId(target, nullptr) != GetCurrentThreadId())
        return nullptr;

    HWND root = GetAncestor(target, GA_ROOT);
    if (owner && owner != root)
        return nullptr;

    HWND parent = GetAncestor(target, GA_PARENT);
    const Settings settings = ReadSettings();
    if (settings.styleNavigationTooltips && owner && IsWindowMenuOwner(owner) &&
        WindowClassIs(parent, L"NamespaceTreeControl") &&
        WindowClassIs(target, WC_TREEVIEWW) &&
        !(GetWindowLongPtrW(target, GWL_STYLE) & TVS_INFOTIP) &&
        TreeView_GetToolTips(target) == hwnd)
        return target;

    if (settings.styleStatusBarTooltips && owner && IsWindowMenuOwner(owner) &&
        WindowClassIs(target, L"DirectUIHWND") && IsWindowVisible(target) &&
        WindowClassIs(parent, L"DUIViewWndClassName") &&
        WindowClassIs(GetAncestor(parent, GA_PARENT), L"ShellTabWindowClass")) {
        // Keep an active status bar presentation styled during repaints and
        // fade-out even after the pointer leaves the status bar band.
        if (!show && activeSource == target)
            return target;
        if ((show || !IsWindowVisible(hwnd)) && PointerInStatusBarBand(target))
            return target;
        return nullptr;
    }

    if (!settings.styleFileInfoTips || !WindowClassIs(parent, L"SHELLDLL_DefView"))
        return nullptr;
    if (owner && IsWindowMenuOwner(owner) && WindowClassIs(target, L"DirectUIHWND"))
        return target;

    // The desktop list view's tooltip can be ownerless. Match the control
    // it actually uses rather than accepting all tooltips on the desktop thread.
    if (IsDesktopHost(root) && WindowClassIs(target, WC_LISTVIEWW) &&
        ListView_GetToolTips(target) == hwnd)
        return target;
    return nullptr;
}

bool SupportsTooltipPadding(HWND source) {
    return source && !WindowClassIs(source, WC_TREEVIEWW);
}

int ScaleDip(int dip, UINT dpi) {
    if (dip <= 0)
        return 0;
    if (!dpi)
        dpi = 96;
    return static_cast<int>((static_cast<LONGLONG>(dip) * dpi + 48) / 96);
}

bool ExpandTooltipWindowPos(HWND hwnd, WINDOWPOS& pos, int padX, int padY) {
    if (padX <= 0 && padY <= 0)
        return false;
    RECT current{};
    bool haveCurrent = false;
    int x = pos.x;
    int y = pos.y;
    int cx = pos.cx;
    int cy = pos.cy;
    if (pos.flags & (SWP_NOSIZE | SWP_NOMOVE)) {
        haveCurrent = GetWindowRect(hwnd, &current) && !IsRectEmpty(&current);
        if (pos.flags & SWP_NOSIZE) {
            if (!haveCurrent)
                return false;
            cx = current.right - current.left;
            cy = current.bottom - current.top;
        }
        if ((pos.flags & SWP_NOMOVE) && haveCurrent) {
            x = current.left;
            y = current.top;
        }
    }
    if (cx <= 0 || cy <= 0)
        return false;
    cx += padX * 2;
    cy += padY * 2;
    int clampedX = x;
    int clampedY = y;
    if (!(pos.flags & SWP_NOMOVE) || haveCurrent) {
        RECT probe{x, y, x + cx, y + cy};
        MONITORINFO monitor{sizeof(monitor)};
        HMONITOR handle = MonitorFromRect(&probe, MONITOR_DEFAULTTONEAREST);
        if (handle && GetMonitorInfoW(handle, &monitor)) {
            if (clampedX + cx > monitor.rcMonitor.right)
                clampedX = monitor.rcMonitor.right - cx;
            if (clampedY + cy > monitor.rcMonitor.bottom)
                clampedY = monitor.rcMonitor.bottom - cy;
            if (clampedX < monitor.rcMonitor.left)
                clampedX = monitor.rcMonitor.left;
            if (clampedY < monitor.rcMonitor.top)
                clampedY = monitor.rcMonitor.top;
        }
    }
    pos.cx = cx;
    pos.cy = cy;
    pos.flags &= ~SWP_NOSIZE;
    if (clampedX != x || clampedY != y) {
        pos.x = clampedX;
        pos.y = clampedY;
        pos.flags &= ~SWP_NOMOVE;
    }
    return true;
}

struct InfoTipState {
    Backdrop backdrop{};
    HWND source = nullptr;
    HTHEME palette = nullptr;
    SIZE expandedSize{};
    int padX = 0;
    int padY = 0;
    unsigned calls = 0;
    bool busy = false;
    bool styled = false;
    bool buffered = false;
    bool hasExpandedSize = false;
    bool detached = false;
    bool destroying = false;

    void ClearPadding() {
        expandedSize = {};
        padX = 0;
        padY = 0;
        hasExpandedSize = false;
    }

    void Reset() {
        styled = false;
        source = nullptr;
        ClearPadding();
        busy = true;
        if (palette) {
            CloseThemeData(palette);
            palette = nullptr;
        }
        if (HasBackdropChanges(backdrop))
            RestoreBackdrop(backdrop, destroying);
        if (buffered) {
            BufferedPaintUnInit();
            buffered = false;
        }
        busy = false;
    }
};

struct InfoTipCall {
    InfoTipState& state;
    explicit InfoTipCall(InfoTipState& s) : state(s) { ++state.calls; }
    ~InfoTipCall() {
        if (!--state.calls && state.detached) {
            SelectionReplayErrorGuard errorGuard;
            state.Reset();
            delete &state;
        }
    }
};

LRESULT CALLBACK InfoTipSubclass(HWND hwnd, UINT message, WPARAM wp, LPARAM lp,
                                  DWORD_PTR) {
    CallGuard call;
    const bool detach = message == g_detachInfoTipMessage || message == WM_NCDESTROY;
    auto* pos = (message == WM_WINDOWPOSCHANGING ||
                 message == WM_WINDOWPOSCHANGED)
        ? reinterpret_cast<WINDOWPOS*>(lp) : nullptr;
    const bool show = pos && message == WM_WINDOWPOSCHANGING &&
                      (pos->flags & SWP_SHOWWINDOW);
    const bool resize = !show && pos && message == WM_WINDOWPOSCHANGING &&
                        !(pos->flags & (SWP_HIDEWINDOW | SWP_NOSIZE)) &&
                        pos->cx > 0 && pos->cy > 0;
    const bool hide = pos && message == WM_WINDOWPOSCHANGED &&
                      (pos->flags & SWP_HIDEWINDOW);
    const bool paint = message == WM_PAINT || message == WM_PRINTCLIENT ||
                       (message == WM_PRINT && (lp & PRF_CLIENT));
    if (!detach && !show && !resize && !hide && !paint)
        return DefSubclassProc(hwnd, message, wp, lp);

    DWORD incoming = GetLastError();
    const InfoTipPaint* previousPaint = t_infoTipPaint;
    if (paint)
        t_infoTipPaint = nullptr;
    auto* state = static_cast<InfoTipState*>(GetPropW(hwnd, kInfoTipStateProperty));
    if (resize && (!state || !state->hasExpandedSize) &&
        !ReadSettings().HasTooltipPadding()) {
        SetLastError(incoming);
        return DefSubclassProc(hwnd, message, wp, lp);
    }
    HWND source = nullptr;
    if (!detach && !hide && (!state || !state->busy) &&
        !g_stopping.load(std::memory_order_relaxed)) {
        bool noCurrentTool = false;
        HWND activeSource = (paint && !show && !resize && state && state->styled &&
                             IsWindowVisible(hwnd))
                                ? state->source
                                : nullptr;
        source = InfoTipSource(hwnd, noCurrentTool, show || resize, activeSource);
        // Querying a control sends a synchronous message. Read the property
        // again in case that dispatch detached the subclass.
        auto* current = static_cast<InfoTipState*>(GetPropW(hwnd, kInfoTipStateProperty));
        if (state && !current)
            source = nullptr;
        // comctl32 clears its current tool before the fade-out timer hides
        // the HWND. Repainting that last frame must not drop its backdrop.
        else if (paint && current && current->styled && noCurrentTool &&
                 IsWindowVisible(hwnd))
            source = current->source;
        state = current;
    }
    if (!state && source && !g_stopping.load(std::memory_order_relaxed)) {
        state = new (std::nothrow) InfoTipState;
        if (state && !SetPropW(hwnd, kInfoTipStateProperty, state)) {
            delete state;
            state = nullptr;
        }
    }
    if (!state) {
        SetLastError(incoming);
        LRESULT result = DefSubclassProc(hwnd, message, wp, lp);
        t_infoTipPaint = previousPaint;
        return result;
    }
    InfoTipCall lifetime(*state);
    if (detach) {
        RemovePropW(hwnd, kInfoTipStateProperty);
        state->styled = false;
        state->detached = true;
        state->destroying = message == WM_NCDESTROY;
        if (!state->destroying && IsWindowVisible(hwnd))
            InvalidateRect(hwnd, nullptr, TRUE);
    } else if (resize && !state->styled && !state->busy) {
        // Comctl32 sizes a hidden tooltip via SetWindowPos(SWP_NOACTIVATE)
        // before SWP_SHOWWINDOW or AnimateWindow. Expand the rect here without
        // mutating comctl32 margins or changing DWM timing.
        state->ClearPadding();
        if (source && SupportsTooltipPadding(source)) {
            const Settings settings = ReadSettings();
            if (settings.HasTooltipPadding() && EffectsAllowed(settings)) {
                const UINT dpi = GetDpiForWindow(hwnd);
                const int padX = ScaleDip(
                    ClampTooltipPadding(settings.tooltipPaddingX), dpi);
                const int padY = ScaleDip(
                    ClampTooltipPadding(settings.tooltipPaddingY), dpi);
                if (ExpandTooltipWindowPos(hwnd, *pos, padX, padY)) {
                    state->padX = padX;
                    state->padY = padY;
                    state->expandedSize = {pos->cx, pos->cy};
                    state->hasExpandedSize = true;
                }
            }
        }
    } else if (!hide && !state->busy && state->source != source) {
        const bool hadPendingPadding = !state->styled && state->hasExpandedSize;
        const SIZE pendingSize = state->expandedSize;
        const int pendingPadX = state->padX;
        const int pendingPadY = state->padY;
        state->Reset();
        state->source = source;
        if (!state->detached && source && !HasBackdropChanges(state->backdrop)) {
            const Settings settings = ReadSettings();
            if (EffectsAllowed(settings)) {
                HTHEME theme = GetWindowTheme(hwnd);
                if (!theme)
                    state->palette = OpenThemeData(nullptr, L"Tooltip");
                if (theme || state->palette) {
                    state->busy = true;
                    auto& backdrop = state->backdrop;
                    backdrop = {};
                    backdrop.hwnd = hwnd;
                    backdrop.dark = UsesDarkMenus(settings);
                    state->buffered = SUCCEEDED(BufferedPaintInit());
                    state->styled = state->buffered &&
                        ReadBackdrop(backdrop, settings) &&
                        EnableBackdropAlpha(backdrop) &&
                        ApplyBackdrop(backdrop, settings, true) &&
                        !state->detached;
                    state->busy = false;
                    if (state->styled) {
                        if (SupportsTooltipPadding(source)) {
                            if (hadPendingPadding) {
                                state->padX = pendingPadX;
                                state->padY = pendingPadY;
                                state->expandedSize = pendingSize;
                                state->hasExpandedSize = true;
                            } else if (pos && message == WM_WINDOWPOSCHANGING &&
                                       settings.HasTooltipPadding()) {
                                const UINT dpi = GetDpiForWindow(hwnd);
                                const int padX = ScaleDip(
                                    ClampTooltipPadding(settings.tooltipPaddingX), dpi);
                                const int padY = ScaleDip(
                                    ClampTooltipPadding(settings.tooltipPaddingY), dpi);
                                if (ExpandTooltipWindowPos(hwnd, *pos, padX, padY)) {
                                    state->padX = padX;
                                    state->padY = padY;
                                    state->expandedSize = {pos->cx, pos->cy};
                                    state->hasExpandedSize = true;
                                }
                            }
                        }
                        ETM_LOG(L"%s hwnd=%p view=%p material=%s",
                                InfoTipLabel(source), hwnd, source,
                                MaterialName(settings.material));
                    } else {
                        state->Reset();
                        state->source = source;  // Keep this presentation native.
                    }
                }
            }
        }
    } else if ((resize || (show && !(pos->flags & SWP_NOSIZE) &&
                           pos->cx > 0 && pos->cy > 0)) &&
               state->styled && !state->busy &&
               source == state->source && SupportsTooltipPadding(source)) {
        // Tooltip text changed while staying visible (e.g. moving between
        // adjacent status bar buttons without hiding). Re-apply extra padding
        // to the newly measured native size.
        const Settings settings = ReadSettings();
        const bool sizeEcho = state->hasExpandedSize &&
                              (pos->flags & SWP_NOMOVE) &&
                              pos->cx == state->expandedSize.cx &&
                              pos->cy == state->expandedSize.cy;
        if (!sizeEcho) {
            const UINT dpi = GetDpiForWindow(hwnd);
            const int padX = ScaleDip(
                ClampTooltipPadding(settings.tooltipPaddingX), dpi);
            const int padY = ScaleDip(
                ClampTooltipPadding(settings.tooltipPaddingY), dpi);
            if ((padX > 0 || padY > 0) &&
                ExpandTooltipWindowPos(hwnd, *pos, padX, padY)) {
                state->padX = padX;
                state->padY = padY;
                state->expandedSize = {pos->cx, pos->cy};
                state->hasExpandedSize = true;
            } else {
                state->ClearPadding();
            }
        }
    }

    InfoTipPaint target{};
    if (paint && source && state->styled && !state->busy) {
        HTHEME windowTheme = GetWindowTheme(hwnd);
        HTHEME paintTheme = windowTheme ? windowTheme : state->palette;
        target = {hwnd, reinterpret_cast<HDC>(wp), paintTheme,
                  state->backdrop.dark, windowTheme == nullptr,
                  state->padX, state->padY};
        if (target.theme)
            t_infoTipPaint = &target;
    }
    SetLastError(incoming);
    LRESULT result = DefSubclassProc(hwnd, message, wp, lp);
    t_infoTipPaint = previousPaint;
    if (hide && !state->busy && !state->detached) {
        SelectionReplayErrorGuard errorGuard;
        state->Reset();
    }
    return result;
}

void AttachInfoTip(HWND hwnd) {
    // Only attach to top-level tooltips so EnumWindows detaches every subclass
    // on unload. Pure WS_CHILD tooltips keep a non-desktop parent even after
    // comctl32 clears WS_CHILD from their style.
    if (GetAncestor(hwnd, GA_PARENT) != GetDesktopWindow())
        return;
    HWND owner = GetWindow(hwnd, GW_OWNER);
    if (!owner || IsWindowMenuOwner(owner) || IsDesktopHost(owner))
        WindhawkUtils::SetWindowSubclassFromAnyThread(hwnd, InfoTipSubclass, 0);
}

void AttachWindowMenuOwner(HWND hwnd) {
    BOOL attached = WindhawkUtils::SetWindowSubclassFromAnyThread(
        hwnd, WindowMenuOwnerSubclass, 0);
    ETM_LOG(L"Title bar menu owner=%p subclassed=%d", hwnd, attached);
}

BOOL CALLBACK VisitExplorerSurfaces(HWND hwnd, LPARAM attach) {
    const Settings settings = ReadSettings();
    if (settings.styleWindowMenu && IsWindowMenuOwner(hwnd)) {
        if (attach)
            AttachWindowMenuOwner(hwnd);
        else
            WindhawkUtils::RemoveWindowSubclassFromAnyThread(
                hwnd, WindowMenuOwnerSubclass);
    }
    if (settings.StyleTooltips() && IsLocalWindow(hwnd) &&
        WindowClassIs(hwnd, TOOLTIPS_CLASSW)) {
        if (attach) {
            AttachInfoTip(hwnd);
        } else {
            // Clean up on the window thread even if state publication is in
            // flight. A cross-thread property check can miss that state.
            SendMessageW(hwnd, g_detachInfoTipMessage, 0, 0);
            WindhawkUtils::RemoveWindowSubclassFromAnyThread(hwnd, InfoTipSubclass);
        }
    }
    return TRUE;
}

HWND WINAPI CreateWindowExWHook(DWORD exStyle, PCWSTR className,
                                PCWSTR windowName, DWORD style, int x, int y,
                                int width, int height, HWND parent, HMENU menu,
                                HINSTANCE instance, LPVOID param) {
    if (((style & (WS_CHILD | WS_POPUP)) == WS_CHILD) || !className ||
        (!IS_INTRESOURCE(className) &&
         _wcsicmp(className, kExplorerWindowClass) != 0 &&
         _wcsicmp(className, TOOLTIPS_CLASSW) != 0)) {
        [[clang::musttail]] return g_createWindowEx(
            exStyle, className, windowName, style, x, y, width, height, parent,
            menu, instance, param);
    }
    CallGuard call;
    HWND hwnd = g_createWindowEx(exStyle, className, windowName, style, x, y,
                                width, height, parent, menu, instance, param);
    DWORD error = GetLastError();
    if (hwnd) {
        const Settings settings = ReadSettings();
        // The new window is on this thread; no cross-thread send under the lock.
        AcquireSRWLockShared(&g_surfaceSubclassLock);
        if (!g_stopping.load(std::memory_order_relaxed)) {
            if (settings.styleWindowMenu && IsWindowMenuOwner(hwnd))
                AttachWindowMenuOwner(hwnd);
            else if (settings.StyleTooltips() && WindowClassIs(hwnd, TOOLTIPS_CLASSW))
                AttachInfoTip(hwnd);
        }
        ReleaseSRWLockShared(&g_surfaceSubclassLock);
    }
    SetLastError(error);
    return hwnd;
}

Settings LoadSettingsFromWindhawk() {
    Settings settings{};
    settings.material = ParseMaterial(
        WindhawkUtils::StringSetting::make(L"materialsAndTint.backgroundEffect"));
    settings.tintOpacity = Wh_GetIntSetting(L"materialsAndTint.tintOpacity");
    settings.lightTint = ParseRgbColor(
        WindhawkUtils::StringSetting::make(L"materialsAndTint.lightTint"),
        RGB(245, 245, 245));
    settings.darkTint = ParseRgbColor(
        WindhawkUtils::StringSetting::make(L"materialsAndTint.darkTint"),
        RGB(32, 32, 32));
    auto themeSetting =
        WindhawkUtils::StringSetting::make(L"materialsAndTint.theme");
    settings.theme = !_wcsicmp(themeSetting, L"dark")    ? 2
                     : !_wcsicmp(themeSetting, L"light") ? 1
                                                         : 0;
    settings.matchMenuForeground =
        Wh_GetIntSetting(L"materialsAndTint.matchMenuForeground") != 0;
    settings.highlightOpacity =
        ClampPercent(Wh_GetIntSetting(L"hoverHighlight.highlightOpacity"));
    ParseHighlightColorSetting(
        WindhawkUtils::StringSetting::make(L"hoverHighlight.highlightColor"),
        settings.highlightColor, settings.highlightUseAccent);
    int highlightRadius = Wh_GetIntSetting(L"hoverHighlight.highlightRadius");
    int highlightInset = Wh_GetIntSetting(L"hoverHighlight.highlightInset");
    settings.highlightRadius = highlightRadius < 0 ? 0 : highlightRadius;
    settings.highlightInset = highlightInset < 0 ? 0 : highlightInset;
    settings.alignUahHighlight =
        Wh_GetIntSetting(L"hoverHighlight.alignUahHighlight") != 0;
    settings.selectionFade = ParseSelectionFade(
        WindhawkUtils::StringSetting::make(L"hoverHighlight.selectionFade"));
    settings.selectionFadeDuration = ParseSelectionFadeDuration(
        Wh_GetIntSetting(L"hoverHighlight.selectionFadeDuration"));
    settings.selectionFadeMultiple =
        Wh_GetIntSetting(L"hoverHighlight.selectionFadeMultiple") != 0;
    settings.repairIcons = Wh_GetIntSetting(L"repairIcons") != 0;
    settings.removeIconBackground =
        Wh_GetIntSetting(L"removeIconBackground") != 0;
    settings.cornerStyle = ParseCornerStyle(
        WindhawkUtils::StringSetting::make(L"cornerStyle"));
    const bool hideMenuBorder = Wh_GetIntSetting(L"hideMenuBorder") != 0;
    ParseBorderColorSetting(
        hideMenuBorder,
        WindhawkUtils::StringSetting::make(L"borderColor"),
        settings.borderMode, settings.borderColor);
    settings.styleWindowMenu = Wh_GetIntSetting(L"styleWindowMenu") != 0;
    settings.styleFileInfoTips = Wh_GetIntSetting(L"styleFileInfoTips") != 0;
    settings.styleNavigationTooltips =
        Wh_GetIntSetting(L"styleNavigationTooltips") != 0;
    settings.styleStatusBarTooltips =
        Wh_GetIntSetting(L"styleStatusBarTooltips") != 0;
    settings.tooltipPaddingX =
        ClampTooltipPadding(Wh_GetIntSetting(L"tooltipPaddingX"));
    settings.tooltipPaddingY =
        ClampTooltipPadding(Wh_GetIntSetting(L"tooltipPaddingY"));
    settings.ctrlBypass = Wh_GetIntSetting(L"ctrlBypass") != 0;
    return settings;
}

}  // namespace etm

BOOL Wh_ModInit() {
    using namespace etm;
    // DWMWA_SYSTEMBACKDROP_TYPE requires Windows 11 22H2. RtlGetVersion avoids
    // manifest-dependent version virtualization; no symbol lookup is involved.
    using RtlGetVersion_t = LONG(WINAPI*)(OSVERSIONINFOW*);
    auto versionFn = reinterpret_cast<RtlGetVersion_t>(
        GetProcAddress(GetModuleHandleW(L"ntdll.dll"), "RtlGetVersion"));
    OSVERSIONINFOW version{sizeof(version)};
    if (!versionFn || versionFn(&version) < 0 ||
        version.dwBuildNumber < 22621) {
        ETM_LOG(L"Requires Windows 11 22H2, build 22621 or newer");
        return FALSE;
    }
    const Settings settings = LoadSettingsFromWindhawk();
    if (settings.material == Material::Native) {
        AcquireSRWLockExclusive(&g_settingsLock);
        g_settings = settings;
        ReleaseSRWLockExclusive(&g_settingsLock);
        ETM_LOG(L"Native mode: no hooks registered, no window effects changed");
        return TRUE;
    }
    HMODULE theme = GetModuleHandleW(L"uxtheme.dll");
    g_getThemeClass = reinterpret_cast<GetThemeClass_t>(
        GetProcAddress(theme, MAKEINTRESOURCEA(74)));
    if (!g_getThemeClass)
        return FALSE;
    // Validate the undocumented export before registering any hooks.
    HTHEME probe = OpenThemeData(nullptr, L"Menu");
    wchar_t themeName[64]{};
    bool valid =
        probe &&
        SUCCEEDED(g_getThemeClass(probe, themeName, ARRAYSIZE(themeName))) &&
        _wcsicmp(themeName, L"Menu") == 0;
    if (probe)
        CloseThemeData(probe);
    if (!valid) {
        ETM_LOG(L"Menu theme identification unavailable");
        return FALSE;
    }
    HMODULE user = GetModuleHandleW(L"user32.dll");
    g_setComposition = reinterpret_cast<CompositionAttribute_t>(
        GetProcAddress(user, "SetWindowCompositionAttribute"));
    g_getComposition = reinterpret_cast<CompositionAttribute_t>(
        GetProcAddress(user, "GetWindowCompositionAttribute"));
    if (!IsSystemMaterial(settings.material) &&
        settings.material != Material::Native && !g_setComposition) {
        ETM_LOG(L"Adjustable Acrylic is unavailable; choose System Acrylic");
        return FALSE;
    }
    if (settings.StyleTooltips()) {
        g_detachInfoTipMessage =
            RegisterWindowMessageW(L"ExplorerTranslucentMenus.DetachInfoTip." WH_MOD_ID);
        if (!g_detachInfoTipMessage)
            return FALSE;
    }
    AcquireSRWLockExclusive(&g_settingsLock);
    g_settings = settings;
    ReleaseSRWLockExclusive(&g_settingsLock);
    g_stopping.store(false, std::memory_order_relaxed);

    if (!WindhawkUtils::SetFunctionHook(TrackPopupMenu, TrackPopupMenuHook,
                                        &g_trackPopupMenu) ||
        !WindhawkUtils::SetFunctionHook(TrackPopupMenuEx, TrackPopupMenuExHook,
                                        &g_trackPopupMenuEx) ||
        !WindhawkUtils::SetFunctionHook(DrawThemeBackground,
                                        DrawThemeBackgroundHook,
                                        &g_drawThemeBackground) ||
        !WindhawkUtils::SetFunctionHook(DrawThemeBackgroundEx,
                                        DrawThemeBackgroundExHook,
                                        &g_drawThemeBackgroundEx) ||
        !WindhawkUtils::SetFunctionHook(DrawThemeText, DrawThemeTextHook,
                                        &g_drawThemeText) ||
        !WindhawkUtils::SetFunctionHook(DrawThemeTextEx, DrawThemeTextExHook,
                                        &g_drawThemeTextEx) ||
        !WindhawkUtils::SetFunctionHook(DrawTextW, DrawTextHook, &g_drawText) ||
        !WindhawkUtils::SetFunctionHook(FillRect, FillRectHook, &g_fillRect) ||
        !WindhawkUtils::SetFunctionHook(BitBlt, BitBltHook, &g_bitBlt) ||
        !WindhawkUtils::SetFunctionHook(StretchBlt, StretchBltHook,
                                        &g_stretchBlt) ||
        !WindhawkUtils::SetFunctionHook(AlphaBlend, AlphaBlendHook,
                                        &g_alphaBlend))
        return FALSE;
    if (settings.MatchMenuForeground() &&
        (!WindhawkUtils::SetFunctionHook(CreateCompatibleDC, CreateCompatibleDCHook,
                                         &g_createCompatibleDC) ||
         !WindhawkUtils::SetFunctionHook(DeleteDC, DeleteDCHook, &g_deleteDC)))
        return FALSE;
    if (!WindhawkUtils::SetFunctionHook(DwmSetWindowAttribute,
                                        DwmSetWindowAttributeHook,
                                        &g_dwmSetWindowAttribute))
        return FALSE;
    if ((settings.styleWindowMenu || settings.StyleTooltips()) &&
        !WindhawkUtils::SetFunctionHook(CreateWindowExW, CreateWindowExWHook,
                                        &g_createWindowEx))
        return FALSE;
    ETM_LOG(L"Initialized on Windows build %lu material=%s titleBarMenu=%d fileInfoTips=%d navigationTooltips=%d statusBarTooltips=%d",
            version.dwBuildNumber, MaterialName(settings.material),
            settings.styleWindowMenu, settings.styleFileInfoTips,
            settings.styleNavigationTooltips, settings.styleStatusBarTooltips);
    return TRUE;
}

void Wh_ModAfterInit() {
    if (etm::g_createWindowEx)
        EnumWindows(etm::VisitExplorerSurfaces, TRUE);
}

void Wh_ModBeforeUninit() {
    AcquireSRWLockExclusive(&etm::g_surfaceSubclassLock);
    etm::g_stopping.store(true, std::memory_order_relaxed);
    ReleaseSRWLockExclusive(&etm::g_surfaceSubclassLock);
    etm::StopSelectionReplays();
    // Cancel active loops on their owning UI threads before removing the
    // owner observers. Do not hold the scope lock across subclass removal.
    AcquireSRWLockShared(&etm::g_scopesLock);
    for (etm::MenuScope* scope = etm::g_scopes; scope; scope = scope->next) {
        if (scope->owner)
            PostMessageW(scope->owner, WM_CANCELMODE, 0, 0);
        PostThreadMessageW(scope->threadId, WM_CANCELMODE, 0, 0);
    }
    ReleaseSRWLockShared(&etm::g_scopesLock);
    if (etm::g_createWindowEx)
        EnumWindows(etm::VisitExplorerSurfaces, FALSE);
}

void Wh_ModUninit() {
    // Windhawk has now removed the detours, so no new calls can enter. A thread
    // may still be inside TrackPopupMenu or a drawing callback: drain
    // explicitly. There is deliberately no timeout that would leave a dangling
    // callback.
    while (etm::g_calls.load(std::memory_order_acquire))
        Sleep(10);
}

BOOL Wh_ModSettingsChanged(BOOL* reload) {
    using namespace etm;
    const Settings next = LoadSettingsFromWindhawk();
    if (ApplyHotSettings(next)) {
        if (reload)
            *reload = FALSE;
        ETM_LOG(
            L"Settings hot-updated material=%s theme=%d tintOpacity=%d "
            L"highlightOpacity=%d cornerStyle=%d borderMode=%d "
            L"selectionFade=%u fadeMs=%lu",
            MaterialName(next.material), next.theme, next.tintOpacity,
            next.highlightOpacity, static_cast<int>(next.cornerStyle),
            static_cast<int>(next.borderMode),
            static_cast<unsigned>(next.selectionFade),
            next.selectionFadeDuration);
        return TRUE;
    }
    if (reload)
        *reload = TRUE;
    ETM_LOG(L"Settings change requires reload material=%s",
            MaterialName(next.material));
    return TRUE;
}

#undef ETM_LOG

// ==WindhawkMod==
// @id              floating-taskbar
// @name            Floating Taskbar
// @name:zh-CN      悬浮任务栏
// @description     Turns the Windows 11 taskbar into a floating rounded bar with configurable width, height, spacing, corners, colors and gradients. Blank areas click through; tray menus and Quick Settings follow the bar.
// @description:zh-CN 将 Windows 11 任务栏变为独立的悬浮圆角条，可调整长度、区域高度、悬浮间距、圆角与背景颜色/渐变；空白区域点击穿透，托盘菜单和快速设置面板对齐悬浮条右端。
// @version         2.3.1
// @author          chaochenzhudian
// @github          https://github.com/chaochenzhudian
// @include         explorer.exe
// @include         ShellHost.exe
// @architecture    x86-64
// @compilerOptions -ldwmapi -lgdi32 -lole32 -loleaut32 -lruntimeobject -luser32 -lwindowsapp
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Floating Taskbar / 悬浮任务栏

![Floating Taskbar with left-aligned taskbar icons](https://raw.githubusercontent.com/chaochenzhudian/windhawk-mods/assets/floating-taskbar/assets/floating-taskbar-left.png)

*Left-aligned taskbar layout with the linear gradient background / 左对齐任务栏布局与线性渐变背景效果*

---

## English

Turns the Windows 11 taskbar (both primary and secondary monitors) into a centered, floating rounded bar with customizable dimensions, corner radii, and backgrounds.

### Features

- **Floating Layout & Dimensions**: Customize the floating bar width (fixed pixel width or auto-fit to content), taskbar area height, bottom floating gap, and bar corner radius. Taskbar icons and system tray items are automatically vertically centered inside the bar, and taskbar icons can optionally be left-aligned while the mod is enabled without changing Windows settings.
- **Hover & Visual Polish**: Customize the corner radius of tray and (when enabled) taskbar app hover highlights, optionally hide all taskbar app button highlights while preserving system tray highlights, apply rounded corners to taskbar tooltips, hide the Start button focus rectangle, and clean up stacked multi-window taskbar highlights.
- **Flexible Background Styles**: Choose from 7 background modes:
  - **Follow system**: Keeps the default Windows taskbar background.
  - **Transparent**: Fully transparent background.
  - **Translucent color**: Custom color (`#RRGGBB` / `#AARRGGBB`; alpha is overridden by background opacity) combined with configurable opacity (`0–100`).
  - **Frosted blur**: Real-time frosted glass blur tinted with the custom background color (`#RRGGBB` / `#AARRGGBB`; alpha is overridden by background opacity, as only **Solid color** preserves `#AARRGGBB` alpha) and opacity (`0–100`).
  - **Solid color**: Custom color that preserves the alpha channel when using `#AARRGGBB`.
  - **Linear gradient**: Two-color gradient with configurable opacity, angle (`0°` left-to-right, `45°` top-left to bottom-right, `90°` top-to-bottom, `180°` right-to-left), and start/end stop positions (`0–100%`).
  - **Custom XAML**: Supply any valid XAML brush (e.g., `<SolidColorBrush Color="#CC202020" />`). Leaving it empty falls back to the system background.
- **Click-Through Empty Space**: Empty areas around and beneath the floating bar pass mouse clicks through to windows underneath and automatically update when layout or tray width changes.
- **Tray & Quick Settings Alignment**: Automatically keeps the system tray positioned inside the right edge of the floating bar, including the Windows 11 25H2 layout where the tray is hosted inside `TaskbarFrame`. Quick Settings is aligned with the right edge of the bar without visible jumping on Windows 11 24H2 and later, where it is hosted as `ControlCenterWindow` in `ShellHost.exe`.
- **Popups & Window Animations**: Anchors tray overflow flyouts above the tray chevron, aligns app Jump Lists above the clicked or focused taskbar button, positions system tray context menus near the pointer, and redirects taskbar minimize/restore animations to the corresponding buttons on the floating bar.

### Notes & Compatibility

- **Physical Pixels & Mixed DPI**: Width, area height, bottom gap, and corner radii are specified in physical pixels. The same values will appear differently on monitors with different DPI scaling.
- **Multi-Window Highlight Cleanup**: When **Hide app button highlights** is disabled, multi-window taskbar buttons are detected via Chinese (`个运行窗口`) and English (`running window`) accessibility names (on other Windows display languages, those highlights may not be hidden). When enabled, all taskbar app button highlights are hidden regardless of display language while system tray highlights remain visible.
- **Minimize / Restore Animation Matching**: Matches a window to its floating taskbar button using its `AppUserModelID` and executable path against button `AutomationId`, with normalized title matching as a fallback, so it works across Windows display languages.
- **Quick Settings Compatibility**: Quick Settings alignment requires Windows 11 24H2 or later. On earlier builds, the mod does not inject into the legacy `ShellExperienceHost.exe` Quick Settings implementation, so that alignment is not applied.
- **Differences from Other Mods**: Compared to *Windows 11 Taskbar Styler*, *Taskbar height and icon size*, and *MacOS Style Dock*, this mod integrates click-through outer space, system tray & Quick Settings alignment, automatic tray layout reassertion, tooltip rounding, Start button focus-ring cleanup, and multi-window highlight cleanup. Because it modifies properties on `RootGrid` and `BackgroundFill`, combining it with a *Taskbar Styler* theme that targets the same elements is not supported.
- **Credits**: The frosted blur effect implementation is based on the blur brush in *Windows 11 Taskbar Styler* (originally from *TranslucentTB*, GPL-3.0).
- **Enable / Disable**: Use Windhawk's built-in mod toggle; all taskbar modifications are restored automatically when disabled.

Contact email: chaochenzhudian@gmail.com

---

## 中文说明

将 Windows 11 任务栏（支持主显示器与副显示器）转换为居中悬浮的独立圆角条，支持自由调整尺寸、圆角与背景样式。

### 核心功能

- **悬浮布局与尺寸定制**：可自定义悬浮条长度（固定像素宽度或按内容自动适应）、任务栏区域高度、底部悬浮间距以及任务栏圆角半径；任务栏图标与系统托盘内容会在悬浮条内自动垂直居中，并支持在启用期间将任务栏图标设为左对齐而不改动 Windows 系统设置。
- **悬停与视觉细节优化**：可自定义托盘及（未隐藏时）任务栏应用待选框的圆角半径；可选隐藏任务栏应用按钮待选框并保留系统托盘待选框；自动将任务栏悬停提示（ToolTip）调整为圆角；隐藏开始按钮焦点外框，并清理多窗口任务的叠加高亮效果。
- **多样化背景画刷**：内置 7 种背景模式：
  - **跟随系统**：沿用 Windows 原生任务栏背景。
  - **完全透明**：透明背景。
  - **色彩通透定制**：自定义颜色（`#RRGGBB` / `#AARRGGBB`，`AA` 通道由背景透明度覆盖）并配合背景透明度（`0–100`）。
  - **磨砂模糊**：实时磨砂玻璃模糊背景，支持配合背景颜色（`#RRGGBB` / `#AARRGGBB`，`AA` 通道由背景透明度覆盖，仅**纯色**样式保留颜色自带透明度）与背景透明度（`0–100`）自由改色。
  - **纯色**：纯色背景，使用 `#AARRGGBB` 时保留颜色自带的透明度。
  - **线性渐变**：双色渐变，支持设置透明度、渐变角度（`0°` 从左到右、`45°` 左上到右下、`90°` 从上到下、`180°` 从右到左）以及起止渐变位置（`0–100%`）。
  - **自定义 XAML**：支持填入任意合法 XAML 画刷（示例：`<SolidColorBrush Color="#CC202020" />`），留空时跟随系统背景。
- **空白区域点击穿透**：悬浮条两侧及底部间隙的透明区域支持鼠标点击穿透，并在布局或托盘宽度变化时自动同步可点击区域。
- **托盘与面板跟随对齐**：自动将系统托盘保持在悬浮条右端，并兼容 Windows 11 25H2 将托盘放入 `TaskbarFrame` 的布局；在 Windows 11 24H2 及更高版本中，让由 `ShellHost.exe` 托管的快速设置面板（`ControlCenterWindow`）对齐悬浮条右端且打开时无明显跳动。
- **弹出菜单与窗口动画**：将托盘溢出面板锚定在托盘折叠箭头上方，将应用右键跳转列表对齐到对应任务栏按钮上方，将系统托盘右键菜单对齐到鼠标附近，并将任务栏最小化/恢复动画重定向到悬浮条上的对应任务栏按钮。

### 注意事项与兼容性

- **物理像素与多 DPI**：长度、区域高度、悬浮间距和圆角均以物理像素计算，在不同缩放比例的显示器上视觉尺寸会有所不同。
- **多窗口高亮清理**：关闭**隐藏应用待选框**时，多窗口状态通过任务栏按钮的中文（`个运行窗口`）或英文（`running window`）辅助功能名称识别（在其他 Windows 显示语言下可能无法隐藏该高亮）。开启后会在所有显示语言下隐藏全部任务栏应用按钮待选框，同时保留系统托盘待选框。
- **最小化/恢复动画匹配**：通过窗口的 `AppUserModelID` 与可执行文件路径匹配按钮 `AutomationId`，并以规范化标题匹配作为回退，可兼容任意 Windows 显示语言。
- **快速设置兼容性**：快速设置面板对齐需要 Windows 11 24H2 或更高版本。在更早的版本中，本 Mod 不会注入旧版 `ShellExperienceHost.exe` 快速设置实现，因此不会应用该对齐。
- **与其他 Mod 的区别与冲突**：相比 *Windows 11 Taskbar Styler*、*Taskbar height and icon size* 和 *MacOS Style Dock*，本 Mod 额外整合了外围空白区点击穿透、托盘与快速设置面板对齐、托盘布局自动保持、提示框圆角、开始按钮焦点框隐藏以及多窗口高亮清理。由于本 Mod 会修改 `RootGrid` 和 `BackgroundFill` 属性，不支持与同时修改这些属性的 *Taskbar Styler* 主题混用。
- **致谢**：磨砂模糊画刷的 Composition 特效实现参考了 *Windows 11 Taskbar Styler*（源自 *TranslucentTB*，GPL-3.0）。
- **启用与禁用**：直接使用 Windhawk 自带的 Mod 开关即可，禁用或卸载时会自动还原原始任务栏状态。

联系邮箱：chaochenzhudian@gmail.com
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- floatingBar:
  - taskbarWidth: 1250
    $name: Taskbar width
    $name:zh-CN: 任务栏长度
    $description: >-
      Total width of the floating bar, including the system tray area, in
      physical pixels. 0 uses the content width.
    $description:zh-CN: >-
      悬浮条的总长度（包含右下角系统托盘区），单位为物理像素。0 表示根据内容自动宽度。
  - taskbarAreaHeight: 75
    $name: Taskbar area height
    $name:zh-CN: 任务栏区域高度
    $description: >-
      Height from the top of the floating bar to the bottom of the screen in
      physical pixels. 0 follows the system taskbar height. The floating bar
      height is this value minus the bottom gap.
    $description:zh-CN: >-
      悬浮条顶端到屏幕底端的距离（即整个“任务栏区域”的高度），单位为物理像素。
      0 表示跟随系统任务栏高度。悬浮条高度 = 本项 − 悬浮间距。
  - floatMargin: 8
    $name: Bottom gap
    $name:zh-CN: 悬浮间距
    $description: >-
      Distance from the bottom of the floating bar to the bottom of the screen
      in physical pixels.
    $description:zh-CN: >-
      悬浮条底端到屏幕底端的距离，单位为物理像素。
  - cornerRadius: 20
    $name: Taskbar corner radius
    $name:zh-CN: 任务栏圆角半径
    $description: Corner radius of the floating bar in physical pixels.
    $description:zh-CN: 悬浮条的圆角半径，单位为物理像素。
  - hoverCornerRadius: 15
    $name: Hover highlight corner radius
    $name:zh-CN: 任务栏待选框圆角半径
    $description: >-
      Corner radius of system tray hover highlights and (when not hidden)
      taskbar app hover highlights in physical pixels. 0 uses square corners.
    $description:zh-CN: >-
      系统托盘及（未隐藏时）任务栏应用悬停待选框的圆角半径，单位为物理像素。
      0 表示直角。
  - hideTaskButtonHighlights: true
    $name: Hide app button highlights
    $name:zh-CN: 隐藏应用待选框
    $description: >-
      Hide hover, press, and active highlight boxes on taskbar app buttons while
      keeping system tray highlights. When disabled, only stacked multi-window
      highlights are hidden.
    $description:zh-CN: >-
      隐藏任务栏应用按钮的悬停、按下与活动状态待选框，同时保留系统托盘待选框。
      关闭时仅隐藏多窗口叠加高亮。
  - forceLeftAlignedIcons: true
    $name: Force left-aligned icons
    $name:zh-CN: 强制任务栏图标左对齐
    $description: >-
      Align taskbar icons to the left while the mod is enabled without changing
      Windows settings. Turn off to follow your Windows taskbar alignment
      setting.
    $description:zh-CN: >-
      启用本 Mod 期间将任务栏图标保持为左侧对齐，不会修改 Windows 系统设置；
      关闭后沿用系统自身的任务栏对齐方式，禁用或卸载本 Mod 时自动还原。
  $name: Floating taskbar
  $name:zh-CN: 悬浮任务栏
- taskbarBackgroundBrush:
  - backgroundStyle: system
    $name: Background style
    $name:zh-CN: 背景画刷
    $description: >-
      Choose the floating bar background. Presets use the color, opacity, and
      gradient settings below. Custom XAML uses the XAML setting below.
    $description:zh-CN: >-
      选择悬浮条背景样式。预设会使用下方的颜色、透明度和渐变参数；
      “自定义 XAML”留空时等同跟随系统。
    $options:
    - custom: Custom XAML
    - system: Follow system
    - transparent: Transparent
    - translucent: Translucent color
    - frosted: Frosted blur
    - solid: Solid color
    - gradient: Linear gradient
    $options:zh-CN:
    - custom: 自定义 XAML
    - system: 跟随系统
    - transparent: 完全透明
    - translucent: 色彩通透定制
    - frosted: 磨砂模糊
    - solid: 纯色
    - gradient: 线性渐变
  - backgroundColor: "#e0c3ff"
    $name: Background color
    $name:zh-CN: 背景颜色
    $description: >-
      Color used by the translucent, frosted blur, and solid styles. Use
      #RRGGBB or #AARRGGBB. The solid style preserves the color's own alpha.
    $description:zh-CN: >-
      用于色彩通透定制、磨砂模糊和纯色样式，格式为 #RRGGBB 或 #AARRGGBB。
      纯色样式会保留颜色自带的透明度。
  - backgroundOpacity: 55
    $name: Background opacity
    $name:zh-CN: 背景透明度
    $description: >-
      0 is fully transparent, 100 is fully opaque. Used by the translucent,
      frosted blur, and gradient styles.
    $description:zh-CN: >-
      0 = 完全透明，100 = 完全不透明。用于色彩通透定制、磨砂模糊和渐变样式。
  - gradientColor1: "#FFFFFF"
    $name: Gradient start color
    $name:zh-CN: 渐变起始颜色
    $description: Linear gradient start color in #RRGGBB or #AARRGGBB format.
    $description:zh-CN: 线性渐变的起始颜色，格式为 #RRGGBB 或 #AARRGGBB。
  - gradientColor2: "#00C853"
    $name: Gradient end color
    $name:zh-CN: 渐变结束颜色
    $description: Linear gradient end color in #RRGGBB or #AARRGGBB format.
    $description:zh-CN: 线性渐变的结束颜色，格式为 #RRGGBB 或 #AARRGGBB。
  - gradientAngle: 0
    $name: Gradient angle
    $name:zh-CN: 渐变角度
    $description: >-
      0 is left to right, 45 is top-left to bottom-right, 90 is top to bottom,
      and 180 is right to left.
    $description:zh-CN: >-
      0 = 从左到右，45 = 左上到右下，90 = 从上到下，180 = 从右到左。
  - gradientStartPosition: 40
    $name: Gradient start position (%)
    $name:zh-CN: 渐变起始位置（%）
    $description: First color position along the gradient; 0 is start, 100 is end.
    $description:zh-CN: 第一个颜色在渐变方向上的落点，0 = 起点，100 = 终点。
  - gradientEndPosition: 80
    $name: Gradient end position (%)
    $name:zh-CN: 渐变结束位置（%）
    $description: Second color position along the gradient; 0 is start, 100 is end.
    $description:zh-CN: 第二个颜色在渐变方向上的落点，0 = 起点，100 = 终点。
  - backgroundBrush: ""
    $name: Custom XAML
    $name:zh-CN: 自定义 XAML
    $description: >-
      Used when Background style is Custom XAML. Leave empty to follow the
      system background. Example:
      <SolidColorBrush Color="#CC202020" />
    $description:zh-CN: >-
      仅当背景画刷选择“自定义 XAML”时使用，留空则沿用系统背景。
      示例：<SolidColorBrush Color="#CC202020" />
  $name: Taskbar background
  $name:zh-CN: 任务栏背景
*/
// ==/WindhawkModSettings==

#include <windhawk_utils.h>

#include <dwmapi.h>
#include <propsys.h>
#include <windowsx.h>

#undef GetCurrentTime

#include <winrt/base.h>
#include <winrt/Windows.Foundation.h>
#include <winrt/Windows.Foundation.Collections.h>
#include <winrt/Windows.Graphics.Effects.h>
#include <winrt/Windows.UI.h>
#include <winrt/Windows.UI.Composition.h>
#include <winrt/Windows.UI.Input.h>
#include <winrt/Windows.UI.ViewManagement.h>
#include <winrt/Windows.UI.Xaml.h>
#include <winrt/Windows.UI.Xaml.Automation.h>
#include <winrt/Windows.UI.Xaml.Automation.Peers.h>
#include <winrt/Windows.UI.Xaml.Controls.h>
#include <winrt/Windows.UI.Xaml.Controls.Primitives.h>
#include <winrt/Windows.UI.Xaml.Hosting.h>
#include <winrt/Windows.UI.Xaml.Input.h>
#include <winrt/Windows.UI.Xaml.Markup.h>
#include <winrt/Windows.UI.Xaml.Media.h>
#include <winrt/Windows.UI.Xaml.Shapes.h>
#include <winrt/Microsoft.UI.Xaml.Controls.h>
#include <algorithm>
#include <atomic>
#include <cmath>
#include <cstdint>
#include <cwctype>
#include <functional>
#include <limits>
#include <mutex>
#include <optional>
#include <string>
#include <string_view>
#include <vector>

using namespace winrt::Windows::UI::Xaml;
using namespace winrt::Windows::UI::Xaml::Automation;
using namespace winrt::Windows::UI::Xaml::Controls;
using namespace winrt::Windows::UI::Xaml::Hosting;
using namespace winrt::Windows::UI::Xaml::Markup;
using namespace winrt::Windows::UI::Xaml::Media;

namespace muxc = winrt::Microsoft::UI::Xaml::Controls;

enum class BackgroundStyle {
    custom,
    system,
    transparent,
    translucent,
    frosted,
    solid,
    gradient,
};

struct BackgroundSettings {
    BackgroundStyle style = BackgroundStyle::system;
    std::wstring color = L"#e0c3ff";
    int opacity = 55;
    std::wstring gradientColor1 = L"#FFFFFF";
    std::wstring gradientColor2 = L"#00C853";
    int gradientAngle = 0;
    int gradientStartPosition = 40;
    int gradientEndPosition = 80;
    std::wstring customXaml;
};

// Settings are loaded by the mod thread and read by taskbar UI threads.
std::atomic<int> g_settingTaskbarWidth{0};
std::atomic<int> g_settingTaskbarAreaHeight{0};
std::atomic<int> g_settingFloatMargin{0};
std::atomic<int> g_settingCornerRadius{0};
std::atomic<int> g_settingHoverCornerRadius{15};
std::atomic<bool> g_settingHideTaskButtonHighlights{true};
std::atomic<bool> g_settingForceLeftAlignedIcons{true};
std::atomic<double> g_hoverRadiusDip{8.0};
std::atomic<double> g_systemTaskbarContentHeightDip{0.0};
std::mutex g_settingsMutex;
BackgroundSettings g_backgroundSettings;

std::atomic<unsigned> g_settingsVersion{1};
std::atomic<bool> g_unloading{false};
std::atomic<bool> g_taskbarViewDllLoaded{false};
std::atomic<bool> g_systemTrayDllLoaded{false};
// Counts the hook functions that are currently running, so that the mod can
// wait for them to finish before its code gets unloaded.
std::atomic<int> g_hookCallCounter{0};
std::atomic<bool> g_loggedMissingRootGrid{false};
std::atomic<bool> g_loggedMissingRects{false};
std::atomic<bool> g_loggedMissingTray{false};
std::atomic<bool> g_loggedMissingIsland{false};
std::atomic<bool> g_loggedRegionBusy{false};
std::atomic<bool> g_loggedMissingXamlRoot{false};
std::atomic<bool> g_loggedNoDirectApply{false};
std::atomic<bool> g_loggedStripUnknown{false};

class HookScope {
   public:
    HookScope() {
        g_hookCallCounter.fetch_add(1);
    }

    ~HookScope() {
        g_hookCallCounter.fetch_sub(1);
    }
};

void* g_ctaskBandTaskListWndSiteVftable = nullptr;
void* g_csecondaryTaskBandTaskListWndSiteVftable = nullptr;
void* g_taskbarHostFrameHeight = nullptr;
using CTaskBand_GetTaskbarHost_t = void*(WINAPI*)(void* pThis, void** result);
CTaskBand_GetTaskbarHost_t CTaskBand_GetTaskbarHost_Original = nullptr;
using CSecondaryTaskBand_GetTaskbarHost_t =
    void*(WINAPI*)(void* pThis, void** result);
CSecondaryTaskBand_GetTaskbarHost_t CSecondaryTaskBand_GetTaskbarHost_Original =
    nullptr;
using RefCountDecref_t = void(WINAPI*)(void* pThis);
RefCountDecref_t RefCountDecref_Original = nullptr;

enum class HoverShapeKind {
    Control,
    Border,
    Grid,
    ContentPresenter,
};

struct SavedHoverShape {
    winrt::weak_ref<FrameworkElement> element;
    HoverShapeKind kind = HoverShapeKind::Border;
    CornerRadius cornerRadius{};
    int64_t callbackToken = 0;
    double originalHeight = std::numeric_limits<double>::quiet_NaN();
    double originalMaxHeight = std::numeric_limits<double>::infinity();
    VerticalAlignment originalAlignment{VerticalAlignment::Stretch};
    Thickness originalMargin{};
    double targetHeight = std::numeric_limits<double>::quiet_NaN();
    bool layoutSaved = false;
    int64_t heightToken = 0;
    int64_t maxHeightToken = 0;
    int64_t alignmentToken = 0;
    int64_t marginToken = 0;
};

struct SavedVerticalLayout {
    winrt::weak_ref<FrameworkElement> element;
    double originalHeight = std::numeric_limits<double>::quiet_NaN();
    VerticalAlignment originalAlignment{VerticalAlignment::Stretch};
    Thickness originalMargin{};
    double targetHeight = std::numeric_limits<double>::quiet_NaN();
    VerticalAlignment targetAlignment{VerticalAlignment::Center};
    int64_t heightToken = 0;
    int64_t alignmentToken = 0;
    int64_t marginToken = 0;
};

struct SavedMultiWindowHighlight {
    winrt::weak_ref<FrameworkElement> element;
    bool hadLocalOpacity = false;
    double opacity = 1.0;
    bool hadLocalVisibility = false;
    Visibility visibility{Visibility::Visible};
    bool compositionVisible = true;
    int64_t opacityToken = 0;
    int64_t visibilityToken = 0;
};

struct SavedTaskButtonNameCallback {
    winrt::weak_ref<FrameworkElement> button;
    int64_t token = 0;
};

struct SavedFocusVisual {
    winrt::weak_ref<Control> element;
    bool hadLocalUseSystemFocusVisuals = false;
    bool originalUseSystemFocusVisuals = true;
    bool hadLocalPrimaryThickness = false;
    Thickness originalPrimaryThickness{};
    bool hadLocalSecondaryThickness = false;
    Thickness originalSecondaryThickness{};
    int64_t useSystemFocusVisualsToken = 0;
    int64_t primaryThicknessToken = 0;
    int64_t secondaryThicknessToken = 0;
};

struct SavedTaskbarToolTip {
    winrt::weak_ref<ToolTip> toolTip;
    CornerRadius originalCornerRadius{};
    winrt::event_token openedToken{};
    DWORD threadId = 0;
};

struct SavedTaskbarAncestorHeight {
    winrt::weak_ref<FrameworkElement> element;
    bool heightLocalStateSaved = false;
    bool heightHadLocalValue = false;
    double originalHeight = std::numeric_limits<double>::quiet_NaN();
    bool alignmentLocalStateSaved = false;
    bool alignmentHadLocalValue = false;
    VerticalAlignment originalAlignment{VerticalAlignment::Stretch};
    bool alignToBottom = false;
};

struct AppliedTaskbarState {
    DWORD threadId = 0;
    unsigned version = 0;
    winrt::weak_ref<FrameworkElement> frame;
    winrt::weak_ref<Grid> rootGrid;
    winrt::weak_ref<FrameworkElement> tray;
    winrt::weak_ref<Shapes::Rectangle> gradientOverlay;
    Brush gradientOverlayOriginalFill = nullptr;
    bool gradientOverlayApplied = false;
    Brush cachedFrostedBrush = nullptr;
    winrt::Windows::UI::Color cachedFrostedTint{};
    bool cachedFrostedFallback = false;
    bool hasCachedFrostedBrush = false;
    bool trayArranged = false;
    bool traySaved = false;
    double savedFrameMinWidth = 0;
    double savedFrameMaxWidth = std::numeric_limits<double>::infinity();
    double savedFrameMaxHeight = std::numeric_limits<double>::infinity();
    HorizontalAlignment savedFrameAlignment{HorizontalAlignment::Stretch};
    double savedFrameHeight = std::numeric_limits<double>::quiet_NaN();
    VerticalAlignment savedFrameVerticalAlignment{VerticalAlignment::Stretch};
    Thickness savedFrameMargin{};
    bool frameHeightSet = false;
    bool frameMarginSet = false;
    double savedRootGridMinWidth = 0;
    double savedRootGridMaxWidth = std::numeric_limits<double>::infinity();
    double savedRootGridWidth = std::numeric_limits<double>::quiet_NaN();
    HorizontalAlignment savedRootGridAlignment{HorizontalAlignment::Stretch};
    bool rootGridMinWidthHadLocalValue = false;
    bool rootGridMaxWidthHadLocalValue = false;
    bool rootGridWidthHadLocalValue = false;
    bool rootGridAlignmentHadLocalValue = false;
    bool rootGridWidthSaved = false;
    // Explorer hosts TaskbarFrame inside Border > ScrollContentPresenter >
    // ScrollViewer. All of them must grow with the configured area height;
    // changing only the frame leaves the outer ScrollViewer clipping it.
    std::vector<SavedTaskbarAncestorHeight> savedAncestorHeights;
    Thickness savedTrayMargin{};
    double savedTrayHeight = std::numeric_limits<double>::quiet_NaN();
    VerticalAlignment savedTrayVerticalAlignment{VerticalAlignment::Stretch};
    std::vector<SavedHoverShape> savedHoverShapes;
    std::vector<SavedMultiWindowHighlight> savedMultiWindowHighlights;
    std::vector<SavedTaskButtonNameCallback> savedTaskButtonNameCallbacks;
    std::vector<SavedVerticalLayout> savedVerticalLayouts;
    std::vector<SavedFocusVisual> savedFocusVisuals;
    winrt::weak_ref<muxc::ItemsRepeater> taskButtonRepeater;
    muxc::ItemsRepeater::ElementPrepared_revoker
        taskButtonRepeaterRevoker;
    FrameworkElement::SizeChanged_revoker rootGridSizeChangedRevoker;
    FrameworkElement::SizeChanged_revoker traySizeChangedRevoker;
    ULONGLONG lastApplyTick = 0;
    HWND taskbarWnd = nullptr;
    HWND islandHwnd = nullptr;
    HWND topLevelWnd = nullptr;
    RECT appliedRegion{};
    RECT desiredRegion{};
    bool hasAppliedRegion = false;
    int regionRetries = 0;
    int chevronCenterX = 0;
    bool hasChevronCenterX = false;
};

std::mutex g_appliedMutex;
[[clang::no_destroy]] std::optional<std::vector<AppliedTaskbarState>>
    g_appliedTaskbarStates{std::in_place};
std::vector<SavedTaskbarToolTip> g_savedTaskbarToolTips;

std::atomic<HWND> g_controlCenterWnd{nullptr};
std::atomic<HWND> g_overflowFlyoutWnd{nullptr};
std::atomic<int> g_lastOverflowAnchorCenterX{0};
std::atomic<bool> g_hasLastOverflowAnchorCenterX{false};

HWINEVENTHOOK g_controlCenterWinEventHook = nullptr;
HWINEVENTHOOK g_taskbarPopupShowHook = nullptr;
HANDLE g_controlCenterHookThread = nullptr;
std::atomic<DWORD> g_controlCenterHookThreadId{0};
std::atomic<bool> g_controlCenterHookStop{false};
std::atomic<ULONGLONG> g_lastControlCenterFixTick{0};
std::atomic<double> g_lastPillWidthPx{0.0};
constexpr double kControlCenterRightInsetDip = 12.8;
std::mutex g_layoutCalibrationMutex;
HANDLE g_layoutCalibrationTimerQueue = nullptr;
HANDLE g_layoutCalibrationTimer = nullptr;
bool g_layoutCalibrationScheduled = false;
size_t g_layoutCalibrationStep = 0;
HANDLE g_regionSyncTimer = nullptr;
bool g_regionSyncScheduled = false;

thread_local HMONITOR g_cachedTaskbarMonitor = nullptr;
thread_local HWND g_cachedTaskbarMonitorWnd = nullptr;

// The mod runs both in the taskbar process (explorer.exe) and in the process
// which hosts the Quick Settings panel (ShellHost.exe on recent Windows
// versions), as the latter is the one that positions the panel.
enum class HostKind {
    Taskbar,
    ControlCenter,
};

HostKind g_hostKind = HostKind::Taskbar;

bool EqualsIgnoreCase(PCWSTR left, PCWSTR right) {
    return _wcsicmp(left, right) == 0;
}

bool IsTaskbarClassName(PCWSTR className) {
    return EqualsIgnoreCase(className, L"Shell_TrayWnd") ||
           EqualsIgnoreCase(className, L"Shell_SecondaryTrayWnd");
}

bool IsOverflowFlyoutClassName(PCWSTR className) {
    return EqualsIgnoreCase(className,
                            L"TopLevelWindowForOverflowXamlIsland");
}

bool IsControlCenterClassName(PCWSTR className) {
    return EqualsIgnoreCase(className, L"ControlCenterWindow");
}

HostKind GetHostKind() {
    WCHAR executablePath[MAX_PATH];
    if (!GetModuleFileName(nullptr, executablePath,
                           ARRAYSIZE(executablePath))) {
        return HostKind::Taskbar;
    }

    PCWSTR executableName = wcsrchr(executablePath, L'\\');
    executableName = executableName ? executableName + 1 : executablePath;

    if (EqualsIgnoreCase(executableName, L"ShellHost.exe")) {
        return HostKind::ControlCenter;
    }

    return HostKind::Taskbar;
}

// A window which is owned by another process can only be moved after it has
// already been shown, which makes it visibly jump. Instead, the taskbar side
// publishes the position that it wants as a property of the panel window, and
// the process which hosts the panel applies it while the window is being
// moved.
constexpr WCHAR kControlCenterTargetRightProp[] =
    L"FloatingTaskbarControlCenterTargetRight";
constexpr WCHAR kControlCenterPillWidthProp[] =
    L"FloatingTaskbarControlCenterPillWidth";

HWND FindTaskbarWindowOnMonitor(HMONITOR monitor);
HWND FindTaskbarWindowAtPoint(POINT point);
double GetTaskbarWindowScale(HWND taskbarWnd);
void ScheduleTaskbarLayoutCalibration();
bool TryComputeOverflowFlyoutTargetLeft(HWND overflowWnd,
                                        int overflowWidth,
                                        int& targetLeft);

using SetWindowPos_t = decltype(&SetWindowPos);
SetWindowPos_t SetWindowPos_Original;
using MoveWindow_t = decltype(&MoveWindow);
MoveWindow_t MoveWindow_Original;

using CTaskBand_WndProc_t = __int64(WINAPI*)(
    void* pThis,
    void* hWnd,
    unsigned int msg,
    unsigned __int64 wParam,
    __int64 lParam);
CTaskBand_WndProc_t CTaskBand_WndProc_Original;

using CTaskBand_HandleGetMinRect_t = void(WINAPI*)(
    void* pThis,
    HWND hWnd,
    POINTS* pts);
CTaskBand_HandleGetMinRect_t CTaskBand_HandleGetMinRect_Original;

using CTaskBand_HandleGetTaskbarIconRect_t = __int64(WINAPI*)(
    void* pThis,
    HWND hWnd,
    RECT* pRect);
CTaskBand_HandleGetTaskbarIconRect_t
    CTaskBand_HandleGetTaskbarIconRect_Original;

using CTaskListWnd_ComputeJumpViewPosition_t = HRESULT(WINAPI*)(
    void* pThis,
    void* taskBtnGroup,
    int param2,
    winrt::Windows::Foundation::Point* point,
    HorizontalAlignment* horizontalAlignment,
    VerticalAlignment* verticalAlignment);
CTaskListWnd_ComputeJumpViewPosition_t
    CTaskListWnd_ComputeJumpViewPosition_Original;

bool TryGetTaskbarClickPoint(POINT& outPoint, HWND* outTaskbarWnd = nullptr) {
    const DWORD msgPos = GetMessagePos();
    POINT msgPt{
        GET_X_LPARAM(msgPos),
        GET_Y_LPARAM(msgPos),
    };
    if (HWND taskbarWnd = FindTaskbarWindowAtPoint(msgPt)) {
        outPoint = msgPt;
        if (outTaskbarWnd) {
            *outTaskbarWnd = taskbarWnd;
        }
        return true;
    }

    POINT cursorPt{};
    if (GetCursorPos(&cursorPt)) {
        if (HWND taskbarWnd = FindTaskbarWindowAtPoint(cursorPt)) {
            outPoint = cursorPt;
            if (outTaskbarWnd) {
                *outTaskbarWnd = taskbarWnd;
            }
            return true;
        }
    }

    return false;
}

SHORT MinRectSignedLowWord(LONG value) {
    return static_cast<SHORT>(static_cast<WORD>(value & 0xFFFF));
}

SHORT MinRectSignedHighWord(LONG value) {
    return static_cast<SHORT>(
        static_cast<WORD>((static_cast<DWORD>(value) >> 16) & 0xFFFF));
}

LONG MinRectPackPoint(LONG x, LONG y) {
    return static_cast<LONG>(
        (static_cast<DWORD>(static_cast<WORD>(y)) << 16) |
        static_cast<DWORD>(static_cast<WORD>(x)));
}

int GetTaskButtonWindowCount(FrameworkElement const& button);
winrt::hstring GetTaskButtonAutomationName(FrameworkElement const& button);
winrt::hstring GetTaskButtonAutomationId(FrameworkElement const& button);
HWND FindIslandWindow(HWND taskbarWnd);

std::wstring LowercaseForMatch(std::wstring value) {
    for (WCHAR& character : value) {
        character = static_cast<WCHAR>(std::towlower(character));
    }
    return value;
}

bool IsInvisibleFormatChar(WCHAR character) {
    const WORD codeUnit = static_cast<WORD>(character);
    return codeUnit == 0x200B || codeUnit == 0x200C ||
           codeUnit == 0x200D || codeUnit == 0xFEFF ||
           codeUnit == 0x00AD;
}

std::wstring StripInvisibleForMatch(std::wstring const& value) {
    std::wstring stripped;
    stripped.reserve(value.size());
    for (WCHAR character : value) {
        if (!IsInvisibleFormatChar(character)) {
            stripped.push_back(static_cast<WCHAR>(std::towlower(character)));
        }
    }
    return stripped;
}

std::wstring NormalizeForMatch(std::wstring const& value) {
    std::wstring normalized;
    normalized.reserve(value.size());
    for (WCHAR character : value) {
        const bool invisibleOrSeparator =
            IsInvisibleFormatChar(character) || std::iswspace(character) ||
            character == L'-' || character == L'_' ||
            character == L'|' || character == L':' ||
            character == L'.' || character == L'/' ||
            character == L'\\' || character == L'(' ||
            character == L')' || character == L'[' ||
            character == L']';
        if (!invisibleOrSeparator) {
            normalized.push_back(
                static_cast<WCHAR>(std::towlower(character)));
        }
    }
    return normalized;
}

bool IsMatchSeparator(WCHAR character) {
    return IsInvisibleFormatChar(character) || std::iswspace(character) ||
           character == L'-' || character == L'_' ||
           character == L'|' || character == L':' ||
           character == L'.' || character == L'/' ||
           character == L'\\' || character == L'(' ||
           character == L')' || character == L'[' ||
           character == L']';
}

std::wstring ExtractTaskButtonGroupName(std::wstring const& loweredName) {
    std::wstring name = loweredName;
    auto trimTrailingSpaces = [](std::wstring& s) {
        while (!s.empty() && std::iswspace(s.back())) {
            s.pop_back();
        }
    };
    trimTrailingSpaces(name);

    constexpr std::wstring_view kPinnedZh = L" 已固定";
    constexpr std::wstring_view kPinnedEn = L" pinned";
    if (name.size() >= kPinnedZh.size() &&
        name.compare(name.size() - kPinnedZh.size(), kPinnedZh.size(),
                     kPinnedZh) == 0) {
        name.resize(name.size() - kPinnedZh.size());
        trimTrailingSpaces(name);
    } else if (name.size() >= kPinnedEn.size() &&
               name.compare(name.size() - kPinnedEn.size(), kPinnedEn.size(),
                            kPinnedEn) == 0) {
        name.resize(name.size() - kPinnedEn.size());
        trimTrailingSpaces(name);
    }

    size_t markerPos = name.find(L"个运行窗口");
    if (markerPos == std::wstring::npos) {
        markerPos = name.find(L"running window");
    }
    if (markerPos != std::wstring::npos) {
        const size_t separator = name.rfind(L" - ", markerPos);
        if (separator != std::wstring::npos) {
            name.resize(separator);
        }
    }

    trimTrailingSpaces(name);
    return StripInvisibleForMatch(name);
}

constexpr PROPERTYKEY kAppUserModelIdPropertyKey = {
    {0x9F4C2855, 0x9F79, 0x4B39,
     {0xA8, 0xD0, 0xE1, 0xD4, 0x2D, 0xE1, 0xD5, 0xF3}},
    5};

void GetWindowMatchIdentifiers(HWND targetWindow,
                               std::wstring& appId,
                               std::wstring& exePath,
                               std::wstring& exeStem) {
    appId.clear();
    exePath.clear();
    exeStem.clear();
    if (!targetWindow || !IsWindow(targetWindow)) {
        return;
    }

    using SHGetPropertyStoreForWindow_t =
        HRESULT(WINAPI*)(HWND, REFIID, void**);
    static const auto pSHGetPropertyStoreForWindow = []() {
        HMODULE shell32 = GetModuleHandleW(L"shell32.dll");
        if (!shell32) {
            shell32 = LoadLibraryExW(L"shell32.dll", nullptr,
                                     LOAD_LIBRARY_SEARCH_SYSTEM32);
        }
        return shell32 ? reinterpret_cast<SHGetPropertyStoreForWindow_t>(
                             GetProcAddress(shell32,
                                            "SHGetPropertyStoreForWindow"))
                       : nullptr;
    }();

    auto tryReadWindowAppId = [&](HWND window) {
        if (!pSHGetPropertyStoreForWindow || !window || !IsWindow(window)) {
            return;
        }
        IPropertyStore* store = nullptr;
        if (SUCCEEDED(pSHGetPropertyStoreForWindow(
                window, __uuidof(IPropertyStore),
                reinterpret_cast<void**>(&store))) &&
            store) {
            PROPVARIANT pv;
            PropVariantInit(&pv);
            if (SUCCEEDED(store->GetValue(kAppUserModelIdPropertyKey, &pv)) &&
                pv.vt == VT_LPWSTR && pv.pwszVal && pv.pwszVal[0] != L'\0') {
                appId = pv.pwszVal;
            }
            PropVariantClear(&pv);
            store->Release();
        }
    };

    tryReadWindowAppId(targetWindow);
    if (appId.empty()) {
        HWND rootOwner = GetAncestor(targetWindow, GA_ROOTOWNER);
        if (rootOwner && rootOwner != targetWindow) {
            tryReadWindowAppId(rootOwner);
        }
    }

    WCHAR className[128]{};
    const bool hasClass =
        GetClassNameW(targetWindow, className, ARRAYSIZE(className)) > 0;
    if (hasClass && EqualsIgnoreCase(className, L"CabinetWClass") &&
        appId.empty()) {
        appId = L"Microsoft.Windows.Explorer";
    }

    DWORD pid = 0;
    GetWindowThreadProcessId(targetWindow, &pid);
    bool isDetachedAppFrame = false;
    if (hasClass && EqualsIgnoreCase(className, L"ApplicationFrameWindow") &&
        pid != 0) {
        struct CoreWindowSearch {
            DWORD framePid;
            DWORD corePid;
        };
        CoreWindowSearch search{pid, 0};
        EnumChildWindows(
            targetWindow,
            [](HWND child, LPARAM lParam) -> BOOL {
                auto* ctx = reinterpret_cast<CoreWindowSearch*>(lParam);
                WCHAR childClass[64]{};
                if (!GetClassNameW(child, childClass, ARRAYSIZE(childClass)) ||
                    !EqualsIgnoreCase(childClass,
                                      L"Windows.UI.Core.CoreWindow")) {
                    return TRUE;
                }
                DWORD childPid = 0;
                GetWindowThreadProcessId(child, &childPid);
                if (childPid != 0 && childPid != ctx->framePid) {
                    ctx->corePid = childPid;
                    return FALSE;
                }
                return TRUE;
            },
            reinterpret_cast<LPARAM>(&search));
        if (search.corePid != 0) {
            pid = search.corePid;
        } else {
            // Minimized UWP windows detach their CoreWindow from
            // ApplicationFrameWindow; avoid treating ApplicationFrameHost.exe
            // as the target app executable.
            isDetachedAppFrame = true;
        }
    }

    if (pid == 0 || isDetachedAppFrame) {
        return;
    }

    HANDLE process =
        OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION, FALSE, pid);
    if (!process) {
        return;
    }

    WCHAR pathBuffer[1024]{};
    DWORD pathLen = ARRAYSIZE(pathBuffer);
    if (QueryFullProcessImageNameW(process, 0, pathBuffer, &pathLen) &&
        pathLen > 0) {
        exePath.assign(pathBuffer, pathLen);
        const size_t slashPos = exePath.find_last_of(L"\\/");
        std::wstring fileName = slashPos == std::wstring::npos
                                    ? exePath
                                    : exePath.substr(slashPos + 1);
        if (fileName.size() > 4 &&
            EqualsIgnoreCase(fileName.c_str() + fileName.size() - 4, L".exe")) {
            fileName.resize(fileName.size() - 4);
        }
        exeStem = std::move(fileName);
    }

    if (appId.empty()) {
        using GetApplicationUserModelId_t =
            LONG(WINAPI*)(HANDLE, UINT32*, PWSTR);
        static const auto pGetApplicationUserModelId = []() {
            HMODULE kernel32 = GetModuleHandleW(L"kernel32.dll");
            return kernel32
                       ? reinterpret_cast<GetApplicationUserModelId_t>(
                             GetProcAddress(kernel32,
                                            "GetApplicationUserModelId"))
                       : nullptr;
        }();
        if (pGetApplicationUserModelId) {
            WCHAR aumidBuffer[256]{};
            UINT32 aumidLen = ARRAYSIZE(aumidBuffer);
            if (pGetApplicationUserModelId(process, &aumidLen, aumidBuffer) ==
                    ERROR_SUCCESS &&
                aumidBuffer[0] != L'\0') {
                appId = aumidBuffer;
            }
        }
    }

    CloseHandle(process);
}

std::wstring ExtractLastIdSegment(std::wstring const& id) {
    const size_t sep = id.find_last_of(L".!\\");
    return sep == std::wstring::npos ? id : id.substr(sep + 1);
}

bool EndsWithPathFileNameIgnoreCase(std::wstring const& path,
                                    std::wstring const& fileName) {
    if (fileName.empty() || path.size() <= fileName.size()) {
        return false;
    }
    const size_t offset = path.size() - fileName.size();
    return path[offset - 1] == L'\\' &&
           EqualsIgnoreCase(path.c_str() + offset, fileName.c_str());
}

bool ContainsWholeMatchPhrase(std::wstring const& haystack,
                              std::wstring const& needle) {
    if (haystack.empty() || needle.empty() || needle.size() > haystack.size()) {
        return false;
    }

    for (size_t position = haystack.find(needle); position != std::wstring::npos;
         position = haystack.find(needle, position + 1)) {
        const size_t end = position + needle.size();
        const bool leftBoundary =
            position == 0 || IsMatchSeparator(haystack[position - 1]);
        const bool rightBoundary =
            end == haystack.size() || IsMatchSeparator(haystack[end]);
        if (leftBoundary && rightBoundary) {
            return true;
        }
    }

    return false;
}

int GetTaskButtonTitleMatchScore(
    std::wstring const& title,
    std::wstring const& normalizedTitle,
    std::wstring const& groupName,
    std::wstring const& normalizedGroupName) {
    if (normalizedTitle.empty() || normalizedGroupName.empty()) {
        return 0;
    }
    if (normalizedTitle == normalizedGroupName) {
        return 10000 + static_cast<int>(
                           std::min(normalizedTitle.size(),
                                    static_cast<size_t>(1000)));
    }
    if (!ContainsWholeMatchPhrase(title, groupName) &&
        !ContainsWholeMatchPhrase(groupName, title)) {
        return 0;
    }

    return static_cast<int>(
        std::min(std::min(normalizedTitle.size(), normalizedGroupName.size()),
                 static_cast<size_t>(1000)));
}

void CollectTaskButtons(
    FrameworkElement const& element,
    std::vector<FrameworkElement>& runningButtons,
    std::vector<FrameworkElement>& allButtons,
    int depth = 0) {
    if (!element || depth > 40) {
        return;
    }

    try {
        if (winrt::get_class_name(element) == L"Taskbar.TaskListButton") {
            allButtons.push_back(element);
            if (GetTaskButtonWindowCount(element) > 0) {
                runningButtons.push_back(element);
            }
        }

        const int childCount = VisualTreeHelper::GetChildrenCount(element);
        for (int index = 0; index < childCount; ++index) {
            FrameworkElement child = nullptr;
            try {
                child = VisualTreeHelper::GetChild(element, index)
                            .try_as<FrameworkElement>();
            } catch (...) {
            }
            if (child) {
                CollectTaskButtons(child, runningButtons, allButtons,
                                   depth + 1);
            }
        }
    } catch (...) {
    }
}

bool TryGetElementScreenRect(FrameworkElement const& element,
                             UIElement const& contentElement,
                             POINT islandOrigin,
                             double scale,
                             RECT& outRect);

bool FindCurrentTaskButtonRect(
    HWND taskbarWnd,
    HWND targetWindow,
    RECT& resultRect) {
    if (g_unloading || !taskbarWnd || !IsWindow(taskbarWnd) ||
        !targetWindow || !IsWindow(targetWindow)) {
        return false;
    }

    try {
        const DWORD currentThreadId = GetCurrentThreadId();
        FrameworkElement taskbarFrame = nullptr;
        {
            std::lock_guard<std::mutex> lock(g_appliedMutex);
            if (!g_appliedTaskbarStates) {
                return false;
            }
            for (auto const& applied : *g_appliedTaskbarStates) {
                if (applied.threadId != currentThreadId ||
                    applied.taskbarWnd != taskbarWnd) {
                    continue;
                }
                taskbarFrame = applied.frame.get();
                if (taskbarFrame) {
                    break;
                }
            }
        }

        HWND islandWnd = FindIslandWindow(taskbarWnd);
        if (!taskbarFrame || !islandWnd || !IsWindow(islandWnd)) {
            return false;
        }

        XamlRoot xamlRoot = taskbarFrame.XamlRoot();
        if (!xamlRoot) {
            return false;
        }
        UIElement contentElement = xamlRoot.Content().try_as<UIElement>();
        if (!contentElement) {
            return false;
        }

        std::wstring windowAppId;
        std::wstring exePath;
        std::wstring exeStem;
        GetWindowMatchIdentifiers(targetWindow, windowAppId, exePath, exeStem);
        const std::wstring normalizedWindowAppId =
            NormalizeForMatch(windowAppId);
        const std::wstring normalizedExeStem = NormalizeForMatch(exeStem);
        const std::wstring strippedExeStem = StripInvisibleForMatch(exeStem);
        std::wstring exeFileName;
        if (!exePath.empty()) {
            const size_t slashPos = exePath.find_last_of(L"\\/");
            exeFileName = slashPos == std::wstring::npos
                              ? exePath
                              : exePath.substr(slashPos + 1);
        }

        WCHAR titleBuffer[512]{};
        const int titleLength = InternalGetWindowText(
            targetWindow, titleBuffer, ARRAYSIZE(titleBuffer));
        const std::wstring title =
            titleLength > 0
                ? StripInvisibleForMatch(
                      {titleBuffer, static_cast<size_t>(titleLength)})
                : std::wstring{};
        const std::wstring normalizedTitle = NormalizeForMatch(title);

        if (title.empty() && windowAppId.empty() && exePath.empty()) {
            return false;
        }

        std::vector<FrameworkElement> runningButtons;
        std::vector<FrameworkElement> allButtons;
        CollectTaskButtons(taskbarFrame, runningButtons, allButtons);

        double scale = 0.0;
        try {
            scale = xamlRoot.RasterizationScale();
        } catch (...) {
        }
        if (scale <= 0) {
            scale = GetTaskbarWindowScale(taskbarWnd);
        }
        if (scale <= 0) {
            return false;
        }
        POINT islandOrigin{};
        if (!ClientToScreen(islandWnd, &islandOrigin)) {
            return false;
        }

        auto scoreAndSelect =
            [&](std::vector<FrameworkElement> const& buttons, RECT& outRect) {
                RECT bestRect{};
                int bestScore = 0;
                for (auto const& button : buttons) {
                    winrt::hstring automationName =
                        GetTaskButtonAutomationName(button);
                    const std::wstring name = LowercaseForMatch(
                        {automationName.c_str(), automationName.size()});
                    const std::wstring groupName =
                        ExtractTaskButtonGroupName(name);
                    const std::wstring normalizedGroupName =
                        NormalizeForMatch(groupName);

                    winrt::hstring automationId =
                        GetTaskButtonAutomationId(button);
                    std::wstring buttonAppId(automationId.c_str(),
                                             automationId.size());
                    constexpr std::wstring_view kAppIdPrefix = L"Appid: ";
                    if (buttonAppId.size() >= kAppIdPrefix.size() &&
                        _wcsnicmp(buttonAppId.c_str(), kAppIdPrefix.data(),
                                  kAppIdPrefix.size()) == 0) {
                        buttonAppId.erase(0, kAppIdPrefix.size());
                    } else {
                        buttonAppId.clear();
                    }

                    int matchScore = 0;
                    if (!buttonAppId.empty()) {
                        if ((!windowAppId.empty() &&
                             EqualsIgnoreCase(buttonAppId.c_str(),
                                              windowAppId.c_str())) ||
                            (!exePath.empty() &&
                             EqualsIgnoreCase(buttonAppId.c_str(),
                                              exePath.c_str()))) {
                            matchScore = 30000;
                        } else if ((!normalizedWindowAppId.empty() &&
                                    NormalizeForMatch(buttonAppId) ==
                                        normalizedWindowAppId) ||
                                   (!exeFileName.empty() &&
                                    EndsWithPathFileNameIgnoreCase(
                                        buttonAppId, exeFileName))) {
                            matchScore = 25000;
                        } else if (exeStem.size() >= 2) {
                            std::wstring idForSegment = buttonAppId;
                            if (idForSegment.size() > 4 &&
                                EqualsIgnoreCase(
                                    idForSegment.c_str() +
                                        idForSegment.size() - 4,
                                    L".exe")) {
                                idForSegment.resize(idForSegment.size() - 4);
                            }
                            const std::wstring lastSeg =
                                ExtractLastIdSegment(idForSegment);
                            const std::wstring strippedLastSeg =
                                StripInvisibleForMatch(lastSeg);
                            if (EqualsIgnoreCase(lastSeg.c_str(),
                                                 exeStem.c_str()) ||
                                ContainsWholeMatchPhrase(
                                    StripInvisibleForMatch(buttonAppId),
                                    strippedExeStem)) {
                                matchScore =
                                    20000 +
                                    static_cast<int>(std::min(
                                        exeStem.size(),
                                        static_cast<size_t>(1000)));
                            } else if (strippedLastSeg.size() >= 3 &&
                                       ContainsWholeMatchPhrase(
                                           strippedExeStem, strippedLastSeg)) {
                                matchScore =
                                    18000 +
                                    static_cast<int>(std::min(
                                        strippedLastSeg.size(),
                                        static_cast<size_t>(1000)));
                            }
                        }
                    }

                    if (matchScore == 0 && exeStem.size() >= 2 &&
                        !normalizedExeStem.empty()) {
                        if (normalizedExeStem == normalizedGroupName) {
                            matchScore =
                                20000 + static_cast<int>(std::min(
                                            normalizedExeStem.size(),
                                            static_cast<size_t>(1000)));
                        } else if (groupName.size() >= 3 &&
                                   ContainsWholeMatchPhrase(strippedExeStem,
                                                            groupName)) {
                            matchScore =
                                15000 + static_cast<int>(std::min(
                                            groupName.size(),
                                            static_cast<size_t>(1000)));
                        }
                    }

                    if (matchScore == 0 && !title.empty()) {
                        matchScore = GetTaskButtonTitleMatchScore(
                            title, normalizedTitle, groupName,
                            normalizedGroupName);
                    }

                    if (matchScore <= bestScore) {
                        continue;
                    }

                    RECT candidate{};
                    if (TryGetElementScreenRect(button, contentElement,
                                                islandOrigin, scale,
                                                candidate)) {
                        bestRect = candidate;
                        bestScore = matchScore;
                    }
                }
                if (bestScore > 0) {
                    outRect = bestRect;
                    return true;
                }
                return false;
            };

        if (scoreAndSelect(runningButtons, resultRect)) {
            return true;
        }
        return scoreAndSelect(allButtons, resultRect);
    } catch (...) {
        return false;
    }
}

bool TryResolveTaskbarButtonRectForWindow(HWND targetWindow,
                                          RECT const* hintRect,
                                          RECT& currentButtonRect) {
    if (g_unloading || !targetWindow || !IsWindow(targetWindow)) {
        return false;
    }

    HWND triedTaskbarWnd = nullptr;
    auto tryMonitor = [&](HMONITOR monitor) {
        if (!monitor) {
            return false;
        }
        HWND taskbarWnd = FindTaskbarWindowOnMonitor(monitor);
        if (!taskbarWnd || taskbarWnd == triedTaskbarWnd) {
            return false;
        }
        triedTaskbarWnd = taskbarWnd;
        return FindCurrentTaskButtonRect(taskbarWnd, targetWindow,
                                         currentButtonRect);
    };

    if (hintRect && hintRect->right > hintRect->left &&
        hintRect->bottom > hintRect->top) {
        if (tryMonitor(MonitorFromRect(hintRect, MONITOR_DEFAULTTONEAREST))) {
            return true;
        }
    }

    WINDOWPLACEMENT wp{};
    wp.length = sizeof(wp);
    if (GetWindowPlacement(targetWindow, &wp) &&
        wp.rcNormalPosition.right > wp.rcNormalPosition.left &&
        wp.rcNormalPosition.bottom > wp.rcNormalPosition.top) {
        if (tryMonitor(MonitorFromRect(&wp.rcNormalPosition,
                                       MONITOR_DEFAULTTONEAREST))) {
            return true;
        }
    }

    return tryMonitor(
        MonitorFromWindow(targetWindow, MONITOR_DEFAULTTONEAREST));
}

void WINAPI CTaskBand_HandleGetMinRect_Hook(void* pThis,
                                            HWND hWnd,
                                            POINTS* pts) {
    HookScope hookScope;

    CTaskBand_HandleGetMinRect_Original(pThis, hWnd, pts);

    if (g_unloading || !hWnd || !pts || !IsWindow(hWnd)) {
        return;
    }

    try {
        RECT hintRect{pts[0].x, pts[0].y, pts[1].x, pts[1].y};
        RECT currentButtonRect{};
        if (TryResolveTaskbarButtonRectForWindow(hWnd, &hintRect,
                                                 currentButtonRect)) {
            pts[0].x = static_cast<SHORT>(currentButtonRect.left);
            pts[0].y = static_cast<SHORT>(currentButtonRect.top);
            pts[1].x = static_cast<SHORT>(currentButtonRect.right);
            pts[1].y = static_cast<SHORT>(currentButtonRect.bottom);
        }
    } catch (...) {
    }
}

__int64 WINAPI CTaskBand_HandleGetTaskbarIconRect_Hook(void* pThis,
                                                       HWND hWnd,
                                                       RECT* pRect) {
    HookScope hookScope;

    const __int64 result =
        CTaskBand_HandleGetTaskbarIconRect_Original(pThis, hWnd, pRect);

    if (g_unloading || !hWnd || !pRect || !IsWindow(hWnd) ||
        FAILED(static_cast<HRESULT>(result))) {
        return result;
    }

    try {
        RECT hintRect = *pRect;
        RECT currentButtonRect{};
        if (TryResolveTaskbarButtonRectForWindow(hWnd, &hintRect,
                                                 currentButtonRect)) {
            *pRect = currentButtonRect;
        }
    } catch (...) {
    }

    return result;
}

void CorrectShellHookMinRect(
    UINT msg,
    WPARAM wParam,
    LPARAM lParam) {
    if (g_unloading || CTaskBand_HandleGetMinRect_Original) {
        return;
    }

    try {
        static const UINT shellHookMessage =
            RegisterWindowMessageW(L"SHELLHOOK");
        constexpr WPARAM kShellGetMinRect = 5;
        if (!shellHookMessage || msg != shellHookMessage ||
            wParam != kShellGetMinRect || !lParam) {
            return;
        }

        struct ShellHookInfo {
            HWND hwnd;
            RECT rect;
        };
        auto* info = reinterpret_cast<ShellHookInfo*>(lParam);
        if (!info->hwnd || !IsWindow(info->hwnd)) {
            return;
        }

        // Recent Windows 11 shell builds pack the two corners into the first
        // two LONGs (left/top and right/bottom) and leave the remaining RECT
        // empty.
        const bool packed =
            info->rect.right == 0 && info->rect.bottom == 0;
        RECT hintRect{};
        if (packed) {
            hintRect.left = MinRectSignedLowWord(info->rect.left);
            hintRect.top = MinRectSignedHighWord(info->rect.left);
            hintRect.right = MinRectSignedLowWord(info->rect.top);
            hintRect.bottom = MinRectSignedHighWord(info->rect.top);
        } else {
            hintRect = info->rect;
        }

        RECT currentButtonRect{};
        if (!TryResolveTaskbarButtonRectForWindow(info->hwnd, &hintRect,
                                                  currentButtonRect)) {
            return;
        }

        if (packed) {
            info->rect.left =
                MinRectPackPoint(currentButtonRect.left, currentButtonRect.top);
            info->rect.top = MinRectPackPoint(currentButtonRect.right,
                                              currentButtonRect.bottom);
            info->rect.right = 0;
            info->rect.bottom = 0;
        } else {
            info->rect = currentButtonRect;
        }
    } catch (...) {
    }
}

__int64 WINAPI CTaskBand_WndProc_Hook(
    void* pThis,
    void* hWnd,
    unsigned int msg,
    unsigned __int64 wParam,
    __int64 lParam) {
    HookScope hookScope;

    const __int64 result =
        CTaskBand_WndProc_Original(pThis, hWnd, msg, wParam, lParam);
    CorrectShellHookMinRect(msg, static_cast<WPARAM>(wParam),
                            static_cast<LPARAM>(lParam));
    return result;
}

bool TryGetElementScreenRect(FrameworkElement const& element,
                             UIElement const& contentElement,
                             POINT islandOrigin,
                             double scale,
                             RECT& outRect) {
    const double width = element.ActualWidth();
    const double height = element.ActualHeight();
    if (width <= 0 || height <= 0) {
        return false;
    }

    winrt::Windows::Foundation::Rect bounds{};
    try {
        bounds = element.TransformToVisual(nullptr).TransformBounds(
            {0.0f, 0.0f, static_cast<float>(width),
             static_cast<float>(height)});
    } catch (...) {
        if (!contentElement) {
            return false;
        }
        bounds = element.TransformToVisual(contentElement).TransformBounds(
            {0.0f, 0.0f, static_cast<float>(width),
             static_cast<float>(height)});
    }

    RECT candidate{
        islandOrigin.x + static_cast<int>(std::lround(bounds.X * scale)),
        islandOrigin.y + static_cast<int>(std::lround(bounds.Y * scale)),
        islandOrigin.x +
            static_cast<int>(std::lround((bounds.X + bounds.Width) * scale)),
        islandOrigin.y +
            static_cast<int>(std::lround((bounds.Y + bounds.Height) * scale)),
    };
    if (candidate.right <= candidate.left ||
        candidate.bottom <= candidate.top) {
        return false;
    }

    outRect = candidate;
    return true;
}

bool TryFindTaskButtonCenterXAtPoint(HWND taskbarWnd,
                                     POINT screenPt,
                                     int& outCenterX) {
    if (g_unloading || !taskbarWnd || !IsWindow(taskbarWnd)) {
        return false;
    }

    try {
        const DWORD currentThreadId = GetCurrentThreadId();
        FrameworkElement taskbarFrame = nullptr;
        {
            std::lock_guard<std::mutex> lock(g_appliedMutex);
            if (!g_appliedTaskbarStates) {
                return false;
            }
            for (auto const& applied : *g_appliedTaskbarStates) {
                if (applied.threadId != currentThreadId ||
                    applied.taskbarWnd != taskbarWnd) {
                    continue;
                }
                taskbarFrame = applied.frame.get();
                if (taskbarFrame) {
                    break;
                }
            }
        }

        HWND islandWnd = FindIslandWindow(taskbarWnd);
        if (!taskbarFrame || !islandWnd || !IsWindow(islandWnd)) {
            return false;
        }

        XamlRoot xamlRoot = taskbarFrame.XamlRoot();
        if (!xamlRoot) {
            return false;
        }
        UIElement contentElement = xamlRoot.Content().try_as<UIElement>();
        if (!contentElement) {
            return false;
        }

        double scale = 0.0;
        try {
            scale = xamlRoot.RasterizationScale();
        } catch (...) {
        }
        if (scale <= 0) {
            scale = GetTaskbarWindowScale(taskbarWnd);
        }
        if (scale <= 0) {
            return false;
        }

        POINT islandOrigin{};
        if (!ClientToScreen(islandWnd, &islandOrigin)) {
            return false;
        }

        std::vector<FrameworkElement> runningButtons;
        std::vector<FrameworkElement> allButtons;
        CollectTaskButtons(taskbarFrame, runningButtons, allButtons);

        bool foundHorizontalMatch = false;
        int bestHorizontalCenterX = 0;
        int bestVerticalDist = std::numeric_limits<int>::max();
        for (auto const& button : allButtons) {
            RECT btnRect{};
            if (!TryGetElementScreenRect(button, contentElement, islandOrigin,
                                         scale, btnRect)) {
                continue;
            }
            const int centerX = (btnRect.left + btnRect.right) / 2;
            if (PtInRect(&btnRect, screenPt)) {
                outCenterX = centerX;
                return true;
            }
            if (screenPt.x >= btnRect.left && screenPt.x <= btnRect.right) {
                const int verticalDist =
                    screenPt.y < btnRect.top
                        ? btnRect.top - screenPt.y
                        : (screenPt.y > btnRect.bottom
                               ? screenPt.y - btnRect.bottom
                               : 0);
                if (verticalDist < bestVerticalDist) {
                    bestVerticalDist = verticalDist;
                    bestHorizontalCenterX = centerX;
                    foundHorizontalMatch = true;
                }
            }
        }

        if (foundHorizontalMatch) {
            outCenterX = bestHorizontalCenterX;
            return true;
        }
    } catch (...) {
    }

    return false;
}

bool TryFindFocusedTaskButtonCenterX(int& outCenterX) {
    if (g_unloading) {
        return false;
    }

    try {
        const DWORD currentThreadId = GetCurrentThreadId();
        struct CandidateFrame {
            FrameworkElement frame;
            HWND taskbarWnd = nullptr;
        };
        std::vector<CandidateFrame> candidates;
        {
            std::lock_guard<std::mutex> lock(g_appliedMutex);
            if (!g_appliedTaskbarStates) {
                return false;
            }
            for (auto const& applied : *g_appliedTaskbarStates) {
                if (applied.threadId != currentThreadId) {
                    continue;
                }
                if (auto frame = applied.frame.get()) {
                    candidates.push_back({frame, applied.taskbarWnd});
                }
            }
        }

        for (auto const& candidate : candidates) {
            XamlRoot xamlRoot = candidate.frame.XamlRoot();
            if (!xamlRoot) {
                continue;
            }
            auto focusedObj =
                winrt::Windows::UI::Xaml::Input::FocusManager::
                    GetFocusedElement(xamlRoot);
            FrameworkElement focusedEl =
                focusedObj ? focusedObj.try_as<FrameworkElement>() : nullptr;
            while (focusedEl) {
                if (winrt::get_class_name(focusedEl) ==
                    L"Taskbar.TaskListButton") {
                    HWND taskbarWnd = candidate.taskbarWnd;
                    HWND islandWnd =
                        taskbarWnd ? FindIslandWindow(taskbarWnd) : nullptr;
                    UIElement contentElement =
                        xamlRoot.Content().try_as<UIElement>();
                    double scale = 0.0;
                    try {
                        scale = xamlRoot.RasterizationScale();
                    } catch (...) {
                    }
                    if (scale <= 0 && taskbarWnd) {
                        scale = GetTaskbarWindowScale(taskbarWnd);
                    }
                    POINT islandOrigin{};
                    RECT btnRect{};
                    if (islandWnd && scale > 0 &&
                        ClientToScreen(islandWnd, &islandOrigin) &&
                        TryGetElementScreenRect(focusedEl, contentElement,
                                                islandOrigin, scale, btnRect)) {
                        outCenterX = (btnRect.left + btnRect.right) / 2;
                        return true;
                    }
                    break;
                }
                focusedEl = VisualTreeHelper::GetParent(focusedEl)
                                .try_as<FrameworkElement>();
            }
        }
    } catch (...) {
    }

    return false;
}

HRESULT WINAPI CTaskListWnd_ComputeJumpViewPosition_Hook(
    void* pThis,
    void* taskBtnGroup,
    int param2,
    winrt::Windows::Foundation::Point* point,
    HorizontalAlignment* horizontalAlignment,
    VerticalAlignment* verticalAlignment) {
    HookScope hookScope;

    HRESULT ret = CTaskListWnd_ComputeJumpViewPosition_Original(
        pThis, taskBtnGroup, param2, point, horizontalAlignment,
        verticalAlignment);

    if (g_unloading || FAILED(ret) || !point) {
        return ret;
    }

    POINT clickPt{};
    HWND taskbarWnd = nullptr;
    const bool hasClickPt = TryGetTaskbarClickPoint(clickPt, &taskbarWnd);
    int buttonCenterX = 0;
    if (hasClickPt &&
        TryFindTaskButtonCenterXAtPoint(taskbarWnd, clickPt, buttonCenterX)) {
        point->X = static_cast<float>(buttonCenterX);
    } else if (TryFindFocusedTaskButtonCenterX(buttonCenterX)) {
        point->X = static_cast<float>(buttonCenterX);
    } else if (hasClickPt) {
        point->X = static_cast<float>(clickPt.x);
    }

    return ret;
}

bool IsOwnControlCenterWindow(HWND hWnd) {
    if (!hWnd) {
        return false;
    }

    DWORD processId = 0;
    if (!GetWindowThreadProcessId(hWnd, &processId) ||
        processId != GetCurrentProcessId()) {
        return false;
    }

    WCHAR className[64];
    if (!GetClassName(hWnd, className, ARRAYSIZE(className))) {
        return false;
    }

    return IsControlCenterClassName(className);
}

bool IsControlCenterWindowVisible(HWND hWnd) {
    if (!hWnd || !IsWindowVisible(hWnd)) {
        return false;
    }

    DWORD cloaked = 0;
    if (SUCCEEDED(DwmGetWindowAttribute(hWnd, DWMWA_CLOAKED, &cloaked,
                                        sizeof(cloaked))) &&
        cloaked != 0) {
        return false;
    }

    return true;
}

bool IsTaskbarWindowClass(HWND hWnd) {
    if (!hWnd) {
        return false;
    }

    WCHAR className[64];
    if (!GetClassNameW(hWnd, className, ARRAYSIZE(className))) {
        return false;
    }

    return IsTaskbarClassName(className);
}

void EnsureTaskbarWindowHeight(HWND hWnd, int areaHeightPx) {
    if (!hWnd || areaHeightPx <= 0) {
        return;
    }

    RECT rect{};
    if (!GetWindowRect(hWnd, &rect)) {
        return;
    }

    int currentHeight = rect.bottom - rect.top;
    if (currentHeight <= 0 || currentHeight >= areaHeightPx) {
        return;
    }

    int newY = rect.top;
    MONITORINFO monitorInfo{};
    monitorInfo.cbSize = sizeof(monitorInfo);
    HMONITOR monitor = MonitorFromWindow(hWnd, MONITOR_DEFAULTTONEAREST);
    if (monitor && GetMonitorInfoW(monitor, &monitorInfo)) {
        int monitorBottom = monitorInfo.rcMonitor.bottom;
        if (rect.bottom >= monitorBottom - 2 &&
            rect.bottom <= monitorBottom + 2) {
            newY = monitorBottom - areaHeightPx;
        }
    }

    SetWindowPos_Original
        ? SetWindowPos_Original(hWnd, nullptr, rect.left, newY,
                                rect.right - rect.left, areaHeightPx,
                                SWP_NOZORDER | SWP_NOACTIVATE)
        : SetWindowPos(hWnd, nullptr, rect.left, newY, rect.right - rect.left,
                       areaHeightPx, SWP_NOZORDER | SWP_NOACTIVATE);
}

BOOL WINAPI SetWindowPos_Hook(HWND hWnd,
                              HWND hWndInsertAfter,
                              int X,
                              int Y,
                              int cx,
                              int cy,
                              UINT uFlags) {
    HookScope hookScope;

    if (g_hostKind == HostKind::Taskbar && !g_unloading && hWnd) {
        WCHAR className[96]{};
        const bool hasClassName =
            GetClassNameW(hWnd, className, ARRAYSIZE(className)) > 0;
        if (hasClassName && IsOverflowFlyoutClassName(className)) {
            g_overflowFlyoutWnd.store(hWnd);
            if (!(uFlags & SWP_HIDEWINDOW)) {
                RECT popupRect{};
                const bool hasRect = GetWindowRect(hWnd, &popupRect) != FALSE;
                const int currentWidth =
                    hasRect ? popupRect.right - popupRect.left : 0;
                const int overflowWidth =
                    (uFlags & SWP_NOSIZE) || cx <= 0 ? currentWidth : cx;
                int targetX = 0;
                if (overflowWidth > 0 &&
                    TryComputeOverflowFlyoutTargetLeft(hWnd, overflowWidth,
                                                       targetX)) {
                    X = targetX;
                    if ((uFlags & SWP_NOMOVE) && hasRect) {
                        Y = popupRect.top;
                        uFlags &= ~SWP_NOMOVE;
                    }
                }
            }
        }

        const int areaHeightPx = g_settingTaskbarAreaHeight.load();
        const bool isTaskbarWindow =
            areaHeightPx > 0 && hasClassName && IsTaskbarClassName(className);
        if (isTaskbarWindow) {
            RECT rect{};
            const bool hasRect = GetWindowRect(hWnd, &rect) != FALSE;
            int currentWidth = hasRect ? rect.right - rect.left : 0;
            int currentHeight = hasRect ? rect.bottom - rect.top : 0;
            int requestedWidth =
                (uFlags & SWP_NOSIZE) ? currentWidth : cx;
            int requestedHeight =
                (uFlags & SWP_NOSIZE) ? currentHeight : cy;
            const bool hasExplicitPosAndSize =
                !(uFlags & SWP_NOSIZE) && !(uFlags & SWP_NOMOVE);

            if ((hasExplicitPosAndSize ||
                 (currentWidth > 0 && currentHeight > 0)) &&
                requestedWidth > 0 && requestedHeight > 0 &&
                requestedHeight < areaHeightPx) {
                int newX = X;
                int newY = Y;
                if (uFlags & SWP_NOMOVE) {
                    if (hasRect) {
                        newX = rect.left;
                        newY = rect.top;
                    }
                } else if (hasRect && Y == 0 && rect.top != 0) {
                    newY = rect.top;
                }

                bool anchoredToBottom = false;
                MONITORINFO monitorInfo{};
                monitorInfo.cbSize = sizeof(monitorInfo);
                RECT requestedRect{newX, newY, newX + requestedWidth,
                                   newY + requestedHeight};
                HMONITOR monitor =
                    MonitorFromRect(&requestedRect, MONITOR_DEFAULTTONEAREST);
                if (monitor && GetMonitorInfoW(monitor, &monitorInfo)) {
                    int monitorBottom = monitorInfo.rcMonitor.bottom;
                    int originalBottom = newY + requestedHeight;
                    if (originalBottom >= monitorBottom - 2 &&
                        originalBottom <= monitorBottom + 2) {
                        newY = monitorBottom - areaHeightPx;
                        anchoredToBottom = true;
                    }
                }

                if (anchoredToBottom ||
                    (currentWidth > 0 && currentHeight > 0)) {
                    uFlags &= ~(SWP_NOSIZE | SWP_NOMOVE);
                    return SetWindowPos_Original(
                        hWnd, hWndInsertAfter, newX, newY, requestedWidth,
                        areaHeightPx, uFlags);
                }
            }
        }

        int previousTaskbarHeight = 0;
        if (isTaskbarWindow) {
            RECT previousRect{};
            if (GetWindowRect(hWnd, &previousRect)) {
                previousTaskbarHeight = previousRect.bottom - previousRect.top;
            }
        }
        const BOOL result = SetWindowPos_Original(
            hWnd, hWndInsertAfter, X, Y, cx, cy, uFlags);
        RECT resizedRect{};
        if (result && isTaskbarWindow && previousTaskbarHeight > 0 &&
            previousTaskbarHeight < areaHeightPx &&
            GetWindowRect(hWnd, &resizedRect) &&
            resizedRect.bottom - resizedRect.top >= areaHeightPx) {
            // Explorer itself performs the initial expansion from the native
            // 60-pixel window to the configured 75-pixel area after the mod's
            // first Loaded pass. Reassert after that native resize completes;
            // doing it before this point leaves the XAML host at 48 DIP.
            ScheduleTaskbarLayoutCalibration();
        }
        return result;
    }

    if (g_hostKind != HostKind::ControlCenter || g_unloading ||
        !IsOwnControlCenterWindow(hWnd)) {
        return SetWindowPos_Original(hWnd, hWndInsertAfter, X, Y, cx, cy,
                                     uFlags);
    }

    if ((uFlags & SWP_HIDEWINDOW) ||
        (!IsWindowVisible(hWnd) && !(uFlags & SWP_SHOWWINDOW))) {
        return SetWindowPos_Original(hWnd, hWndInsertAfter, X, Y, cx, cy,
                                     uFlags);
    }

    ULONG_PTR targetRightPx =
        (ULONG_PTR)GetPropW(hWnd, kControlCenterTargetRightProp);
    if (!targetRightPx) {
        return SetWindowPos_Original(hWnd, hWndInsertAfter, X, Y, cx, cy,
                                     uFlags);
    }

    RECT currentRect{};
    if (!GetWindowRect(hWnd, &currentRect)) {
        return SetWindowPos_Original(hWnd, hWndInsertAfter, X, Y, cx, cy,
                                     uFlags);
    }

    const int width =
        (uFlags & SWP_NOSIZE) ? currentRect.right - currentRect.left : cx;
    const int height =
        (uFlags & SWP_NOSIZE) ? currentRect.bottom - currentRect.top : cy;
    if (width <= 0 || height <= 0) {
        return SetWindowPos_Original(hWnd, hWndInsertAfter, X, Y, cx, cy,
                                     uFlags);
    }

    const int destinationLeft = (uFlags & SWP_NOMOVE) ? currentRect.left : X;
    const int destinationTop = (uFlags & SWP_NOMOVE) ? currentRect.top : Y;
    RECT destinationRect{destinationLeft, destinationTop,
                         destinationLeft + width, destinationTop + height};
    HMONITOR targetMonitor =
        MonitorFromRect(&destinationRect, MONITOR_DEFAULTTONEAREST);

    ULONG_PTR pillWidthPx =
        (ULONG_PTR)GetPropW(hWnd, kControlCenterPillWidthProp);
    HWND taskbarWnd = FindTaskbarWindowOnMonitor(targetMonitor);
    if (taskbarWnd && pillWidthPx > 0) {
        RECT taskbarRect{};
        if (GetWindowRect(taskbarWnd, &taskbarRect)) {
            const double scale = GetTaskbarWindowScale(taskbarWnd);
            const double windowWidthPx =
                taskbarRect.right - taskbarRect.left;
            const double clampedPillWidth =
                std::min(static_cast<double>(pillWidthPx), windowWidthPx);
            const double barRightPx =
                taskbarRect.left + (windowWidthPx + clampedPillWidth) / 2.0;
            if (scale > 0) {
                targetRightPx = static_cast<ULONG_PTR>(std::lround(
                    barRightPx + std::lround(kControlCenterRightInsetDip *
                                             scale)));
            }
        }
    }

    if (uFlags & SWP_NOMOVE) {
        // The window is being resized, adjust its position as well.
        uFlags &= ~SWP_NOMOVE;
        X = currentRect.left;
        Y = currentRect.top;
    }

    X = static_cast<int>(targetRightPx) - width;

    return SetWindowPos_Original(hWnd, hWndInsertAfter, X, Y, cx, cy,
                                 uFlags);
}

BOOL WINAPI MoveWindow_Hook(HWND hWnd,
                            int X,
                            int Y,
                            int nWidth,
                            int nHeight,
                            BOOL bRepaint) {
    HookScope hookScope;

    if (g_hostKind == HostKind::Taskbar && !g_unloading && hWnd) {
        WCHAR className[96]{};
        const bool hasClassName =
            GetClassNameW(hWnd, className, ARRAYSIZE(className)) > 0;
        if (hasClassName && IsOverflowFlyoutClassName(className)) {
            g_overflowFlyoutWnd.store(hWnd);
            int targetX = 0;
            if (nWidth > 0 &&
                TryComputeOverflowFlyoutTargetLeft(hWnd, nWidth, targetX)) {
                X = targetX;
            }
            return MoveWindow_Original(hWnd, X, Y, nWidth, nHeight, bRepaint);
        }

        const int areaHeightPx = g_settingTaskbarAreaHeight.load();
        if (areaHeightPx > 0 && nWidth > 0 && nHeight > 0 &&
            nHeight < areaHeightPx && hasClassName &&
            IsTaskbarClassName(className)) {
            int newY = Y;
            MONITORINFO monitorInfo{};
            monitorInfo.cbSize = sizeof(monitorInfo);
            RECT requestedRect{X, Y, X + nWidth, Y + nHeight};
            HMONITOR monitor =
                MonitorFromRect(&requestedRect, MONITOR_DEFAULTTONEAREST);
            if (monitor && GetMonitorInfoW(monitor, &monitorInfo)) {
                int monitorBottom = monitorInfo.rcMonitor.bottom;
                if (Y + nHeight >= monitorBottom - 2 &&
                    Y + nHeight <= monitorBottom + 2) {
                    newY = monitorBottom - areaHeightPx;
                }
            }

            return MoveWindow_Original(hWnd, X, newY, nWidth, areaHeightPx,
                                       bRepaint);
        }
    }

    return MoveWindow_Original(hWnd, X, Y, nWidth, nHeight, bRepaint);
}

BackgroundStyle ParseBackgroundStyle(std::wstring const& value) {
    struct StyleName {
        PCWSTR name;
        BackgroundStyle style;
    };

    constexpr StyleName styleNames[] = {
        {L"system", BackgroundStyle::system},
        {L"transparent", BackgroundStyle::transparent},
        {L"translucent", BackgroundStyle::translucent},
        {L"frosted", BackgroundStyle::frosted},
        {L"solid", BackgroundStyle::solid},
        {L"gradient", BackgroundStyle::gradient},
    };

    for (auto const& entry : styleNames) {
        if (EqualsIgnoreCase(value.c_str(), entry.name)) {
            return entry.style;
        }
    }

    return BackgroundStyle::custom;
}

void LoadSettings() {
    auto readString = [](PCWSTR name) {
        WindhawkUtils::StringSetting setting =
            WindhawkUtils::StringSetting::make(name);
        return std::wstring(setting.get());
    };
    auto readNonNegativeInt = [](PCWSTR name) {
        return std::max(Wh_GetIntSetting(name), 0);
    };

    BackgroundSettings background;
    background.style = ParseBackgroundStyle(
        readString(L"taskbarBackgroundBrush.backgroundStyle"));

    background.color = readString(L"taskbarBackgroundBrush.backgroundColor");
    background.opacity = std::clamp(
        Wh_GetIntSetting(L"taskbarBackgroundBrush.backgroundOpacity"), 0, 100);
    background.gradientColor1 = readString(L"taskbarBackgroundBrush.gradientColor1");
    background.gradientColor2 = readString(L"taskbarBackgroundBrush.gradientColor2");
    background.gradientAngle =
        Wh_GetIntSetting(L"taskbarBackgroundBrush.gradientAngle");
    background.gradientStartPosition = std::clamp(
        Wh_GetIntSetting(L"taskbarBackgroundBrush.gradientStartPosition"), 0, 100);
    background.gradientEndPosition = std::clamp(
        Wh_GetIntSetting(L"taskbarBackgroundBrush.gradientEndPosition"), 0, 100);
    background.customXaml = readString(L"taskbarBackgroundBrush.backgroundBrush");

    const int taskbarWidth = readNonNegativeInt(L"floatingBar.taskbarWidth");
    const int taskbarAreaHeight =
        readNonNegativeInt(L"floatingBar.taskbarAreaHeight");
    const int floatMargin = readNonNegativeInt(L"floatingBar.floatMargin");
    const int cornerRadius = readNonNegativeInt(L"floatingBar.cornerRadius");
    const int hoverCornerRadius =
        std::clamp(Wh_GetIntSetting(L"floatingBar.hoverCornerRadius"), 0, 1000);
    const bool hideTaskButtonHighlights =
        Wh_GetIntSetting(L"floatingBar.hideTaskButtonHighlights") != 0;
    const bool forceLeftAlignedIcons =
        Wh_GetIntSetting(L"floatingBar.forceLeftAlignedIcons") != 0;

    g_settingTaskbarWidth = taskbarWidth;
    g_settingTaskbarAreaHeight = taskbarAreaHeight;
    g_settingFloatMargin = floatMargin;
    g_settingCornerRadius = cornerRadius;
    g_settingHoverCornerRadius = hoverCornerRadius;
    g_settingHideTaskButtonHighlights = hideTaskButtonHighlights;
    g_settingForceLeftAlignedIcons = forceLeftAlignedIcons;

    {
        std::lock_guard<std::mutex> lock(g_settingsMutex);
        g_backgroundSettings = std::move(background);
    }
}

void ResetLoggedFlags() {
    g_loggedMissingRootGrid = false;
    g_loggedMissingRects = false;
    g_loggedMissingTray = false;
    g_loggedMissingIsland = false;
    g_loggedRegionBusy = false;
    g_loggedMissingXamlRoot = false;
    g_loggedNoDirectApply = false;
    g_loggedStripUnknown = false;
}

std::wstring_view AsWStringView(winrt::hstring const& value) {
    return {value.c_str(), value.size()};
}

bool ClassNameEquals(winrt::hstring const& className,
                     std::wstring_view expectedClassName) {
    return AsWStringView(className) == expectedClassName;
}

bool ClassNameEndsWith(winrt::hstring const& className,
                       std::wstring_view suffix) {
    const std::wstring_view name = AsWStringView(className);
    if (!name.ends_with(suffix)) {
        return false;
    }

    const size_t suffixOffset = name.size() - suffix.size();
    return suffixOffset == 0 || name[suffixOffset - 1] == L'.';
}

bool ElementNameEquals(FrameworkElement const& element,
                       std::wstring_view expectedName) {
    return AsWStringView(element.Name()) == expectedName;
}

FrameworkElement FindChildByPredicate(
    FrameworkElement const& root,
    std::function<bool(FrameworkElement const&)> const& predicate,
    int depth = 0) {
    if (!root || depth > 40) {
        return nullptr;
    }

    int count = 0;
    try {
        count = VisualTreeHelper::GetChildrenCount(root);
    } catch (...) {
        return nullptr;
    }

    for (int i = 0; i < count; i++) {
        FrameworkElement child = nullptr;
        try {
            child =
                VisualTreeHelper::GetChild(root, i).try_as<FrameworkElement>();
        } catch (...) {
        }

        if (!child) {
            continue;
        }

        bool matched = false;
        try {
            matched = predicate(child);
        } catch (...) {
        }
        if (matched) {
            return child;
        }

        FrameworkElement found = FindChildByPredicate(child, predicate, depth + 1);
        if (found) {
            return found;
        }
    }

    return nullptr;
}

CornerRadius GetHoverShapeRadius(FrameworkElement const& element,
                                 HoverShapeKind kind) {
    try {
        switch (kind) {
        case HoverShapeKind::Control:
            if (auto control = element.try_as<Control>()) {
                return control.CornerRadius();
            }
            break;
        case HoverShapeKind::Border:
            if (auto border = element.try_as<Border>()) {
                return border.CornerRadius();
            }
            break;
        case HoverShapeKind::Grid:
            if (auto grid = element.try_as<Grid>()) {
                return grid.CornerRadius();
            }
            break;
        case HoverShapeKind::ContentPresenter:
            if (auto presenter = element.try_as<ContentPresenter>()) {
                return presenter.CornerRadius();
            }
            break;
        }
    } catch (...) {
    }
    return CornerRadius{};
}

void SetHoverShapeRadius(FrameworkElement const& element,
                         HoverShapeKind kind,
                         CornerRadius radius) {
    try {
        switch (kind) {
        case HoverShapeKind::Control:
            if (auto control = element.try_as<Control>()) {
                control.CornerRadius(radius);
            }
            break;
        case HoverShapeKind::Border:
            if (auto border = element.try_as<Border>()) {
                border.CornerRadius(radius);
            }
            break;
        case HoverShapeKind::Grid:
            if (auto grid = element.try_as<Grid>()) {
                grid.CornerRadius(radius);
            }
            break;
        case HoverShapeKind::ContentPresenter:
            if (auto presenter = element.try_as<ContentPresenter>()) {
                presenter.CornerRadius(radius);
            }
            break;
        }
    } catch (...) {
    }
}

// Taskbar tooltips use an 8 DIP outer corner. The standard ToolTip template
// forwards CornerRadius to ContentPresenter#LayoutRoot through TemplateBinding.
constexpr double kTaskbarToolTipCornerRadiusDip = 8.0;

void ApplyTaskbarToolTipCornerRadius(ToolTip const& toolTip);

void SaveAndApplyTaskbarToolTipCornerRadius(ToolTip const& toolTip) {
    if (!toolTip || g_unloading) {
        return;
    }

    bool alreadySaved = false;
    {
        std::lock_guard<std::mutex> lock(g_appliedMutex);
        for (auto it = g_savedTaskbarToolTips.begin();
             it != g_savedTaskbarToolTips.end();) {
            auto savedToolTip = it->toolTip.get();
            if (!savedToolTip) {
                it = g_savedTaskbarToolTips.erase(it);
                continue;
            }
            if (savedToolTip == toolTip) {
                alreadySaved = true;
                break;
            }
            ++it;
        }
    }

    if (!alreadySaved) {
        SavedTaskbarToolTip saved;
        saved.toolTip = winrt::make_weak(toolTip);
        saved.originalCornerRadius = toolTip.CornerRadius();
        saved.threadId = GetCurrentThreadId();
        try {
            auto weakToolTip = saved.toolTip;
            saved.openedToken = toolTip.Opened(
                [weakToolTip](auto const&, auto const&) {
                    HookScope hookScope;
                    if (g_unloading) {
                        return;
                    }
                    try {
                        if (auto currentToolTip = weakToolTip.get()) {
                            ApplyTaskbarToolTipCornerRadius(currentToolTip);
                        }
                    } catch (...) {
                    }
                });
        } catch (...) {
            saved.openedToken = {};
        }

        winrt::event_token duplicateToken{};
        {
            std::lock_guard<std::mutex> lock(g_appliedMutex);
            if (g_unloading) {
                duplicateToken = saved.openedToken;
            } else {
                bool exists = false;
                for (auto const& item : g_savedTaskbarToolTips) {
                    if (item.toolTip.get() == toolTip) {
                        exists = true;
                        break;
                    }
                }
                if (exists) {
                    duplicateToken = saved.openedToken;
                } else {
                    g_savedTaskbarToolTips.push_back(std::move(saved));
                }
            }
        }
        if (duplicateToken) {
            try {
                toolTip.Opened(duplicateToken);
            } catch (...) {
            }
        }
    }

    const double radius = kTaskbarToolTipCornerRadiusDip;
    CornerRadius current = toolTip.CornerRadius();
    if (std::abs(current.TopLeft - radius) > 0.05 ||
        std::abs(current.TopRight - radius) > 0.05 ||
        std::abs(current.BottomRight - radius) > 0.05 ||
        std::abs(current.BottomLeft - radius) > 0.05) {
        toolTip.CornerRadius(
            CornerRadius{radius, radius, radius, radius});
    }
}

void ApplyTaskbarToolTipCornerRadius(ToolTip const& toolTip) {
    if (!toolTip) {
        return;
    }

    try {
        SaveAndApplyTaskbarToolTipCornerRadius(toolTip);
    } catch (...) {
    }
}

void ApplyTaskbarToolTipCornerRadiiRecursive(
    FrameworkElement const& root,
    int depth = 0) {
    if (!root || depth > 32) {
        return;
    }

    try {
        auto attachedToolTip = ToolTipService::GetToolTip(root);
        if (auto toolTip = attachedToolTip.try_as<ToolTip>()) {
            ApplyTaskbarToolTipCornerRadius(toolTip);
        }
    } catch (...) {
    }

    int count = 0;
    try {
        count = VisualTreeHelper::GetChildrenCount(root);
    } catch (...) {
        return;
    }

    for (int i = 0; i < count; i++) {
        FrameworkElement child = nullptr;
        try {
            child =
                VisualTreeHelper::GetChild(root, i).try_as<FrameworkElement>();
        } catch (...) {
        }
        if (child) {
            ApplyTaskbarToolTipCornerRadiiRecursive(child, depth + 1);
        }
    }
}

void ApplyOpenTaskbarToolTipCornerRadii(XamlRoot const& xamlRoot) {
    if (!xamlRoot) {
        return;
    }

    try {
        for (auto const& popup :
             VisualTreeHelper::GetOpenPopupsForXamlRoot(xamlRoot)) {
            auto child =
                popup.Child().try_as<FrameworkElement>();
            if (!child) {
                continue;
            }

            if (auto toolTip = child.try_as<ToolTip>()) {
                ApplyTaskbarToolTipCornerRadius(toolTip);
                continue;
            }

            FrameworkElement toolTipElement = FindChildByPredicate(
                child, [](FrameworkElement const& element) {
                    return element.try_as<ToolTip>() != nullptr;
                });
            if (toolTipElement) {
                ApplyTaskbarToolTipCornerRadius(
                    toolTipElement.try_as<ToolTip>());
            }
        }
    } catch (...) {
    }
}

void RestoreTaskbarToolTipCornerRadiiOnCurrentThread() {
    const DWORD threadId = GetCurrentThreadId();
    std::vector<SavedTaskbarToolTip> pending;
    {
        std::lock_guard<std::mutex> lock(g_appliedMutex);
        for (auto it = g_savedTaskbarToolTips.begin();
             it != g_savedTaskbarToolTips.end();) {
            if (it->threadId == threadId) {
                pending.push_back(std::move(*it));
                it = g_savedTaskbarToolTips.erase(it);
            } else {
                ++it;
            }
        }
    }

    for (auto const& saved : pending) {
        if (auto toolTip = saved.toolTip.get()) {
            try {
                if (saved.openedToken) {
                    toolTip.Opened(saved.openedToken);
                }
                toolTip.CornerRadius(saved.originalCornerRadius);
            } catch (...) {
            }
        }
    }
}

DependencyProperty GetHoverShapeRadiusProperty(HoverShapeKind kind) {
    switch (kind) {
    case HoverShapeKind::Control:
        return Control::CornerRadiusProperty();
    case HoverShapeKind::Border:
        return Border::CornerRadiusProperty();
    case HoverShapeKind::Grid:
        return Grid::CornerRadiusProperty();
    case HoverShapeKind::ContentPresenter:
        return ContentPresenter::CornerRadiusProperty();
    }
    return nullptr;
}

bool NearlyEqual(double a, double b, double tolerance = 0.05);

void UnregisterTrayHoverBoxCallbacks(SavedHoverShape& saved) {
    auto element = saved.element.get();
    if (!element) {
        return;
    }

    try {
        if (saved.heightToken) {
            element.UnregisterPropertyChangedCallback(
                FrameworkElement::HeightProperty(), saved.heightToken);
            saved.heightToken = 0;
        }
        if (saved.maxHeightToken) {
            element.UnregisterPropertyChangedCallback(
                FrameworkElement::MaxHeightProperty(),
                saved.maxHeightToken);
            saved.maxHeightToken = 0;
        }
        if (saved.alignmentToken) {
            element.UnregisterPropertyChangedCallback(
                FrameworkElement::VerticalAlignmentProperty(),
                saved.alignmentToken);
            saved.alignmentToken = 0;
        }
        if (saved.marginToken) {
            element.UnregisterPropertyChangedCallback(
                FrameworkElement::MarginProperty(), saved.marginToken);
            saved.marginToken = 0;
        }
    } catch (...) {
    }
}

void ApplyTrayHoverBoxTarget(SavedHoverShape const& saved) {
    auto element = saved.element.get();
    if (!element || std::isnan(saved.targetHeight)) {
        return;
    }

    try {
        if (!NearlyEqual(element.Height(), saved.targetHeight)) {
            element.Height(saved.targetHeight);
        }
        if (!NearlyEqual(element.MaxHeight(), saved.targetHeight)) {
            element.MaxHeight(saved.targetHeight);
        }
        if (element.VerticalAlignment() != VerticalAlignment::Center) {
            element.VerticalAlignment(VerticalAlignment::Center);
        }

        Thickness margin = element.Margin();
        if (std::abs(margin.Top) > 0.05 ||
            std::abs(margin.Bottom) > 0.05) {
            margin.Top = 0;
            margin.Bottom = 0;
            element.Margin(margin);
        }
    } catch (...) {
    }
}

void RegisterTrayHoverBoxCallbacks(SavedHoverShape& saved) {
    auto element = saved.element.get();
    if (!element || std::isnan(saved.targetHeight)) {
        return;
    }

    const double targetHeight = saved.targetHeight;
    try {
        saved.heightToken = element.RegisterPropertyChangedCallback(
            FrameworkElement::HeightProperty(),
            [targetHeight](DependencyObject const& sender,
                           DependencyProperty const&) {
                HookScope hookScope;
                if (g_unloading) {
                    return;
                }
                try {
                    auto element = sender.try_as<FrameworkElement>();
                    if (element &&
                        !NearlyEqual(element.Height(), targetHeight)) {
                        element.Height(targetHeight);
                    }
                } catch (...) {
                }
            });
        saved.maxHeightToken = element.RegisterPropertyChangedCallback(
            FrameworkElement::MaxHeightProperty(),
            [targetHeight](DependencyObject const& sender,
                           DependencyProperty const&) {
                HookScope hookScope;
                if (g_unloading) {
                    return;
                }
                try {
                    auto element = sender.try_as<FrameworkElement>();
                    if (element &&
                        !NearlyEqual(element.MaxHeight(), targetHeight)) {
                        element.MaxHeight(targetHeight);
                    }
                } catch (...) {
                }
            });
        saved.alignmentToken = element.RegisterPropertyChangedCallback(
            FrameworkElement::VerticalAlignmentProperty(),
            [](DependencyObject const& sender, DependencyProperty const&) {
                HookScope hookScope;
                if (g_unloading) {
                    return;
                }
                try {
                    auto element = sender.try_as<FrameworkElement>();
                    if (element &&
                        element.VerticalAlignment() !=
                            VerticalAlignment::Center) {
                        element.VerticalAlignment(VerticalAlignment::Center);
                    }
                } catch (...) {
                }
            });
        saved.marginToken = element.RegisterPropertyChangedCallback(
            FrameworkElement::MarginProperty(),
            [](DependencyObject const& sender, DependencyProperty const&) {
                HookScope hookScope;
                if (g_unloading) {
                    return;
                }
                try {
                    auto element = sender.try_as<FrameworkElement>();
                    if (!element) {
                        return;
                    }
                    Thickness margin = element.Margin();
                    if (std::abs(margin.Top) > 0.05 ||
                        std::abs(margin.Bottom) > 0.05) {
                        margin.Top = 0;
                        margin.Bottom = 0;
                        element.Margin(margin);
                    }
                } catch (...) {
                }
            });
    } catch (...) {
    }
}

void SaveAndApplyTrayHoverBoxLayout(SavedHoverShape& saved,
                                    FrameworkElement const& element,
                                    double height) {
    if (!element || !(height > 0)) {
        return;
    }

    try {
        if (!saved.layoutSaved) {
            saved.originalHeight = element.Height();
            saved.originalMaxHeight = element.MaxHeight();
            saved.originalAlignment = element.VerticalAlignment();
            saved.originalMargin = element.Margin();
            saved.layoutSaved = true;
        }
    } catch (...) {
        return;
    }

    UnregisterTrayHoverBoxCallbacks(saved);
    saved.targetHeight = height;
    RegisterTrayHoverBoxCallbacks(saved);
    ApplyTrayHoverBoxTarget(saved);
}

bool IsHoverBackgroundElement(FrameworkElement const& element) {
    return ElementNameEquals(element, L"BackgroundElement") ||
           ElementNameEquals(element, L"BackgroundBorder");
}

// Some taskbar and tray highlights expose CornerRadius directly on their
// owning Control instead of using a named BackgroundElement/BackgroundBorder.
// Treat both representations as the same visual card so they cannot drift
// apart when Explorer changes its template.
bool IsDirectHoverShapeHost(FrameworkElement const& element) {
    try {
        auto className = winrt::get_class_name(element);
        return ClassNameEquals(className, L"SystemTray.ChevronIconView") ||
               ClassNameEquals(className, L"SystemTray.IconView") ||
               ClassNameEquals(className, L"SystemTray.NormalButton") ||
               ClassNameEquals(className, L"SystemTray.NotifyIconView") ||
               ClassNameEquals(className, L"SystemTray.OmniButton") ||
               ClassNameEquals(className, L"SystemTray.SystemTrayFrame");
    } catch (...) {
        return false;
    }
}

bool IsHoverShapeTarget(FrameworkElement const& element) {
    return IsHoverBackgroundElement(element) ||
           IsDirectHoverShapeHost(element);
}

void HideMultiWindowHighlight(AppliedTaskbarState& record,
                              FrameworkElement const& element) {
    bool alreadySaved = false;
    for (auto const& saved : record.savedMultiWindowHighlights) {
        if (saved.element.get() == element) {
            alreadySaved = true;
            break;
        }
    }

    if (!alreadySaved) {
        SavedMultiWindowHighlight saved;
        saved.element = winrt::make_weak(element);
        try {
            auto unsetValue = DependencyProperty::UnsetValue();
            saved.hadLocalOpacity =
                element.ReadLocalValue(UIElement::OpacityProperty()) !=
                unsetValue;
            if (saved.hadLocalOpacity) {
                saved.opacity = element.Opacity();
            }
            saved.hadLocalVisibility =
                element.ReadLocalValue(UIElement::VisibilityProperty()) !=
                unsetValue;
            if (saved.hadLocalVisibility) {
                saved.visibility = element.Visibility();
            }
            saved.compositionVisible =
                ElementCompositionPreview::GetElementVisual(element)
                    .IsVisible();
        } catch (...) {
            return;
        }

        try {
            saved.opacityToken = element.RegisterPropertyChangedCallback(
                UIElement::OpacityProperty(),
                [](DependencyObject const& sender, DependencyProperty const&) {
                    HookScope hookScope;
                    if (g_unloading) {
                        return;
                    }
                    try {
                        auto element = sender.try_as<FrameworkElement>();
                        if (element) {
                            ElementCompositionPreview::GetElementVisual(element)
                                .IsVisible(false);
                            if (element.Opacity() != 0.0) {
                                element.Opacity(0.0);
                            }
                        }
                    } catch (...) {
                    }
                });
            saved.visibilityToken = element.RegisterPropertyChangedCallback(
                UIElement::VisibilityProperty(),
                [](DependencyObject const& sender, DependencyProperty const&) {
                    HookScope hookScope;
                    if (g_unloading) {
                        return;
                    }
                    try {
                        auto element = sender.try_as<FrameworkElement>();
                        if (element) {
                            ElementCompositionPreview::GetElementVisual(element)
                                .IsVisible(false);
                            if (element.Visibility() != Visibility::Collapsed) {
                                element.Visibility(Visibility::Collapsed);
                            }
                        }
                    } catch (...) {
                    }
                });
        } catch (...) {
            try {
                if (saved.opacityToken) {
                    element.UnregisterPropertyChangedCallback(
                        UIElement::OpacityProperty(), saved.opacityToken);
                }
                if (saved.visibilityToken) {
                    element.UnregisterPropertyChangedCallback(
                        UIElement::VisibilityProperty(),
                        saved.visibilityToken);
                }
            } catch (...) {
            }
            return;
        }

        record.savedMultiWindowHighlights.push_back(std::move(saved));
    }

    try {
        ElementCompositionPreview::GetElementVisual(element).IsVisible(false);
        element.Opacity(0.0);
        element.Visibility(Visibility::Collapsed);
    } catch (...) {
    }
}

winrt::Windows::UI::Xaml::Automation::Peers::AutomationPeer
GetTaskButtonAutomationPeer(FrameworkElement const& button) {
    try {
        auto peer = winrt::Windows::UI::Xaml::Automation::Peers::
            FrameworkElementAutomationPeer::FromElement(button);
        if (!peer) {
            peer = winrt::Windows::UI::Xaml::Automation::Peers::
                FrameworkElementAutomationPeer::CreatePeerForElement(button);
        }
        return peer;
    } catch (...) {
    }
    return nullptr;
}

winrt::hstring GetTaskButtonAutomationName(FrameworkElement const& button) {
    try {
        winrt::hstring name = AutomationProperties::GetName(button);
        if (!name.empty()) {
            return name;
        }
        if (auto peer = GetTaskButtonAutomationPeer(button)) {
            return peer.GetName();
        }
    } catch (...) {
    }
    return {};
}

winrt::hstring GetTaskButtonAutomationId(FrameworkElement const& button) {
    try {
        winrt::hstring id = AutomationProperties::GetAutomationId(button);
        if (!id.empty()) {
            return id;
        }
        if (auto peer = GetTaskButtonAutomationPeer(button)) {
            return peer.GetAutomationId();
        }
    } catch (...) {
    }
    return {};
}

int GetTaskButtonWindowCount(FrameworkElement const& button) {
    try {
        const auto automationName = GetTaskButtonAutomationName(button);
        const std::wstring_view text = AsWStringView(automationName);
        size_t windowCountMarker = text.find(L"个运行窗口");
        if (windowCountMarker == std::wstring_view::npos) {
            windowCountMarker = text.find(L"running window");
        }
        if (windowCountMarker == std::wstring_view::npos) {
            return 0;
        }

        size_t numberEnd = windowCountMarker;
        while (numberEnd > 0 &&
               (text[numberEnd - 1] == L' ' ||
                text[numberEnd - 1] == L'-' ||
                text[numberEnd - 1] == L':')) {
            --numberEnd;
        }

        const size_t numberDigitsEnd = numberEnd;
        while (numberEnd > 0 && text[numberEnd - 1] >= L'0' &&
               text[numberEnd - 1] <= L'9') {
            --numberEnd;
        }
        if (numberDigitsEnd > numberEnd) {
            unsigned count = 0;
            for (size_t i = numberEnd; i < numberDigitsEnd; ++i) {
                const unsigned digit =
                    static_cast<unsigned>(text[i] - L'0');
                if (count >
                    (static_cast<unsigned>(std::numeric_limits<int>::max()) -
                     digit) /
                        10) {
                    return 0;
                }
                count = count * 10 + digit;
            }
            return static_cast<int>(count);
        }
    } catch (...) {
    }
    return 0;
}

void RefreshTaskButtonVisuals(FrameworkElement const& button);

void EnsureTaskButtonNameCallback(AppliedTaskbarState& record,
                                  FrameworkElement const& button) {
    for (auto const& saved : record.savedTaskButtonNameCallbacks) {
        if (saved.button.get() == button) {
            return;
        }
    }

    SavedTaskButtonNameCallback saved;
    saved.button = winrt::make_weak(button);
    try {
        saved.token = button.RegisterPropertyChangedCallback(
            AutomationProperties::NameProperty(),
            [](DependencyObject const& sender, DependencyProperty const&) {
                HookScope hookScope;
                if (g_unloading) {
                    return;
                }
                try {
                    if (auto changedButton =
                            sender.try_as<FrameworkElement>()) {
                        RefreshTaskButtonVisuals(changedButton);
                    }
                } catch (...) {
                }
            });
    } catch (...) {
        return;
    }
    record.savedTaskButtonNameCallbacks.push_back(std::move(saved));
}

void HideMultiWindowVisualsRecursive(FrameworkElement const& root,
                                     AppliedTaskbarState& record,
                                     int depth = 0,
                                     int multiWindowDepth = -1) {
    if (!root || depth > 40) {
        return;
    }

    bool isTaskButton = false;
    try {
        isTaskButton =
            ClassNameEquals(winrt::get_class_name(root),
                            L"Taskbar.TaskListButton");
    } catch (...) {
    }

    if (isTaskButton) {
        EnsureTaskButtonNameCallback(record, root);
        if (g_settingHideTaskButtonHighlights.load() ||
            GetTaskButtonWindowCount(root) > 1) {
            multiWindowDepth = 0;
        }
    }

    const bool hideElement =
        ElementNameEquals(root, L"MultiWindowElement") ||
        (multiWindowDepth >= 0 && multiWindowDepth <= 20 &&
         IsHoverBackgroundElement(root));
    if (hideElement) {
        HideMultiWindowHighlight(record, root);
    }

    int count = 0;
    try {
        count = VisualTreeHelper::GetChildrenCount(root);
    } catch (...) {
        return;
    }
    for (int i = 0; i < count; i++) {
        FrameworkElement child = nullptr;
        try {
            child =
                VisualTreeHelper::GetChild(root, i).try_as<FrameworkElement>();
        } catch (...) {
        }
        if (child) {
            HideMultiWindowVisualsRecursive(
                child, record, depth + 1,
                multiWindowDepth >= 0 ? multiWindowDepth + 1 : -1);
        }
    }
}

bool IsVisualDescendantOf(FrameworkElement const& element,
                          FrameworkElement const& ancestor) {
    if (!element || !ancestor) {
        return false;
    }

    DependencyObject current = element;
    for (int depth = 0; current && depth <= 40; ++depth) {
        if (current == ancestor) {
            return true;
        }
        try {
            current = VisualTreeHelper::GetParent(current);
        } catch (...) {
            return false;
        }
    }
    return false;
}

bool IsVisualSiblingOf(FrameworkElement const& element,
                       FrameworkElement const& sibling) {
    if (!element || !sibling || element == sibling) {
        return false;
    }

    try {
        DependencyObject parentA = VisualTreeHelper::GetParent(element);
        DependencyObject parentB = VisualTreeHelper::GetParent(sibling);
        return parentA && parentB && parentA == parentB;
    } catch (...) {
        return false;
    }
}

void AttachTaskButtonRepeaterHook(AppliedTaskbarState& record,
                                  FrameworkElement const& frame) {
    FrameworkElement repeaterElement = FindChildByPredicate(
        frame, [](FrameworkElement const& element) {
            return ElementNameEquals(element, L"TaskbarFrameRepeater");
        });
    muxc::ItemsRepeater repeater = nullptr;
    if (repeaterElement) {
        repeater = repeaterElement.try_as<muxc::ItemsRepeater>();
    }
    if (!repeater) {
        return;
    }
    if (record.taskButtonRepeater.get() == repeater) {
        return;
    }

    record.taskButtonRepeaterRevoker.revoke();
    try {
        record.taskButtonRepeater = winrt::make_weak(repeater);
        record.taskButtonRepeaterRevoker = repeater.ElementPrepared(
            winrt::auto_revoke,
            [](muxc::ItemsRepeater const&,
               muxc::ItemsRepeaterElementPreparedEventArgs const& args) {
                HookScope hookScope;
                if (g_unloading) {
                    return;
                }
                try {
                    if (auto element =
                            args.Element().try_as<FrameworkElement>()) {
                        RefreshTaskButtonVisuals(element);
                    }
                } catch (...) {
                }
            });
    } catch (...) {
        record.taskButtonRepeater = {};
        record.taskButtonRepeaterRevoker.revoke();
    }
}

void RestoreMultiWindowHighlights(
    std::vector<SavedMultiWindowHighlight> const& savedHighlights) {
    for (auto const& saved : savedHighlights) {
        if (auto element = saved.element.get()) {
            try {
                if (saved.opacityToken) {
                    element.UnregisterPropertyChangedCallback(
                        UIElement::OpacityProperty(), saved.opacityToken);
                }
                if (saved.visibilityToken) {
                    element.UnregisterPropertyChangedCallback(
                        UIElement::VisibilityProperty(),
                        saved.visibilityToken);
                }
                ElementCompositionPreview::GetElementVisual(element)
                    .IsVisible(saved.compositionVisible);
                if (saved.hadLocalOpacity) {
                    element.Opacity(saved.opacity);
                } else {
                    element.ClearValue(UIElement::OpacityProperty());
                }
                if (saved.hadLocalVisibility) {
                    element.Visibility(saved.visibility);
                } else {
                    element.ClearValue(UIElement::VisibilityProperty());
                }
            } catch (...) {
            }
        }
    }
}

void RestoreTaskButtonNameCallbacks(
    std::vector<SavedTaskButtonNameCallback> const& savedCallbacks) {
    for (auto const& saved : savedCallbacks) {
        if (auto button = saved.button.get()) {
            try {
                if (saved.token) {
                    button.UnregisterPropertyChangedCallback(
                        AutomationProperties::NameProperty(), saved.token);
                }
            } catch (...) {
            }
        }
    }
}

bool IsZeroThickness(Thickness const& value) {
    return std::abs(value.Left) <= 0.05 && std::abs(value.Top) <= 0.05 &&
           std::abs(value.Right) <= 0.05 && std::abs(value.Bottom) <= 0.05;
}

bool IsStartButtonElement(FrameworkElement const& element) {
    try {
        const auto automationId =
            AutomationProperties::GetAutomationId(element);
        const std::wstring_view id = AsWStringView(automationId);
        if (id == L"StartButton") {
            return true;
        }
        if (id.empty() &&
            ClassNameEquals(winrt::get_class_name(element),
                            L"Taskbar.ExperienceToggleButton") &&
            ElementNameEquals(element, L"LaunchListButton")) {
            return true;
        }
    } catch (...) {
    }
    return false;
}

void HideFocusVisual(AppliedTaskbarState& record, Control const& control) {
    if (!control) {
        return;
    }

    bool alreadySaved = false;
    for (auto const& saved : record.savedFocusVisuals) {
        if (saved.element.get() == control) {
            alreadySaved = true;
            break;
        }
    }

    if (!alreadySaved) {
        SavedFocusVisual saved;
        saved.element = winrt::make_weak(control);
        try {
            auto unsetValue = DependencyProperty::UnsetValue();
            saved.hadLocalUseSystemFocusVisuals =
                control.ReadLocalValue(
                    Control::UseSystemFocusVisualsProperty()) != unsetValue;
            if (saved.hadLocalUseSystemFocusVisuals) {
                saved.originalUseSystemFocusVisuals =
                    control.UseSystemFocusVisuals();
            }
            saved.hadLocalPrimaryThickness =
                control.ReadLocalValue(
                    FrameworkElement::FocusVisualPrimaryThicknessProperty()) !=
                unsetValue;
            if (saved.hadLocalPrimaryThickness) {
                saved.originalPrimaryThickness =
                    control.FocusVisualPrimaryThickness();
            }
            saved.hadLocalSecondaryThickness =
                control.ReadLocalValue(
                    FrameworkElement::
                        FocusVisualSecondaryThicknessProperty()) != unsetValue;
            if (saved.hadLocalSecondaryThickness) {
                saved.originalSecondaryThickness =
                    control.FocusVisualSecondaryThickness();
            }

            saved.useSystemFocusVisualsToken =
                control.RegisterPropertyChangedCallback(
                    Control::UseSystemFocusVisualsProperty(),
                    [](DependencyObject const& sender,
                       DependencyProperty const&) {
                        HookScope hookScope;
                        if (g_unloading) {
                            return;
                        }
                        try {
                            auto ctrl = sender.try_as<Control>();
                            if (ctrl && ctrl.UseSystemFocusVisuals()) {
                                ctrl.UseSystemFocusVisuals(false);
                            }
                        } catch (...) {
                        }
                    });
            saved.primaryThicknessToken =
                control.RegisterPropertyChangedCallback(
                    FrameworkElement::FocusVisualPrimaryThicknessProperty(),
                    [](DependencyObject const& sender,
                       DependencyProperty const&) {
                        HookScope hookScope;
                        if (g_unloading) {
                            return;
                        }
                        try {
                            auto el = sender.try_as<FrameworkElement>();
                            if (el &&
                                !IsZeroThickness(
                                    el.FocusVisualPrimaryThickness())) {
                                el.FocusVisualPrimaryThickness(
                                    Thickness{0, 0, 0, 0});
                            }
                        } catch (...) {
                        }
                    });
            saved.secondaryThicknessToken =
                control.RegisterPropertyChangedCallback(
                    FrameworkElement::FocusVisualSecondaryThicknessProperty(),
                    [](DependencyObject const& sender,
                       DependencyProperty const&) {
                        HookScope hookScope;
                        if (g_unloading) {
                            return;
                        }
                        try {
                            auto el = sender.try_as<FrameworkElement>();
                            if (el &&
                                !IsZeroThickness(
                                    el.FocusVisualSecondaryThickness())) {
                                el.FocusVisualSecondaryThickness(
                                    Thickness{0, 0, 0, 0});
                            }
                        } catch (...) {
                        }
                    });
        } catch (...) {
            try {
                if (saved.useSystemFocusVisualsToken) {
                    control.UnregisterPropertyChangedCallback(
                        Control::UseSystemFocusVisualsProperty(),
                        saved.useSystemFocusVisualsToken);
                }
                if (saved.primaryThicknessToken) {
                    control.UnregisterPropertyChangedCallback(
                        FrameworkElement::FocusVisualPrimaryThicknessProperty(),
                        saved.primaryThicknessToken);
                }
                if (saved.secondaryThicknessToken) {
                    control.UnregisterPropertyChangedCallback(
                        FrameworkElement::
                            FocusVisualSecondaryThicknessProperty(),
                        saved.secondaryThicknessToken);
                }
            } catch (...) {
            }
            return;
        }

        record.savedFocusVisuals.push_back(std::move(saved));
    }

    try {
        if (control.UseSystemFocusVisuals()) {
            control.UseSystemFocusVisuals(false);
        }
        if (!IsZeroThickness(control.FocusVisualPrimaryThickness())) {
            control.FocusVisualPrimaryThickness(Thickness{0, 0, 0, 0});
        }
        if (!IsZeroThickness(control.FocusVisualSecondaryThickness())) {
            control.FocusVisualSecondaryThickness(Thickness{0, 0, 0, 0});
        }
    } catch (...) {
    }
}

void HideControlFocusVisualsRecursive(FrameworkElement const& root,
                                      AppliedTaskbarState& record,
                                      int depth = 0) {
    if (!root || depth > 40) {
        return;
    }

    if (auto control = root.try_as<Control>()) {
        HideFocusVisual(record, control);
    }

    int count = 0;
    try {
        count = VisualTreeHelper::GetChildrenCount(root);
    } catch (...) {
        return;
    }

    for (int i = 0; i < count; i++) {
        FrameworkElement child = nullptr;
        try {
            child =
                VisualTreeHelper::GetChild(root, i).try_as<FrameworkElement>();
        } catch (...) {
        }
        if (child) {
            HideControlFocusVisualsRecursive(child, record, depth + 1);
        }
    }
}

void HideStartButtonFocusVisual(FrameworkElement const& root,
                                AppliedTaskbarState& record) {
    if (!root) {
        return;
    }

    FrameworkElement startButton =
        IsStartButtonElement(root)
            ? root
            : FindChildByPredicate(root, IsStartButtonElement);
    if (startButton) {
        HideControlFocusVisualsRecursive(startButton, record);
    }
}

void RestoreFocusVisuals(
    std::vector<SavedFocusVisual> const& savedFocusVisuals) {
    for (auto const& saved : savedFocusVisuals) {
        if (auto control = saved.element.get()) {
            try {
                if (saved.useSystemFocusVisualsToken) {
                    control.UnregisterPropertyChangedCallback(
                        Control::UseSystemFocusVisualsProperty(),
                        saved.useSystemFocusVisualsToken);
                }
                if (saved.primaryThicknessToken) {
                    control.UnregisterPropertyChangedCallback(
                        FrameworkElement::FocusVisualPrimaryThicknessProperty(),
                        saved.primaryThicknessToken);
                }
                if (saved.secondaryThicknessToken) {
                    control.UnregisterPropertyChangedCallback(
                        FrameworkElement::
                            FocusVisualSecondaryThicknessProperty(),
                        saved.secondaryThicknessToken);
                }
                if (saved.hadLocalUseSystemFocusVisuals) {
                    control.UseSystemFocusVisuals(
                        saved.originalUseSystemFocusVisuals);
                } else {
                    control.ClearValue(
                        Control::UseSystemFocusVisualsProperty());
                }
                if (saved.hadLocalPrimaryThickness) {
                    control.FocusVisualPrimaryThickness(
                        saved.originalPrimaryThickness);
                } else {
                    control.ClearValue(
                        FrameworkElement::
                            FocusVisualPrimaryThicknessProperty());
                }
                if (saved.hadLocalSecondaryThickness) {
                    control.FocusVisualSecondaryThickness(
                        saved.originalSecondaryThickness);
                } else {
                    control.ClearValue(
                        FrameworkElement::
                            FocusVisualSecondaryThicknessProperty());
                }
            } catch (...) {
            }
        }
    }
}

bool NearlyEqual(double a, double b, double tolerance) {
    if (std::isnan(a) || std::isnan(b)) {
        return std::isnan(a) && std::isnan(b);
    }
    return std::abs(a - b) <= tolerance;
}

void UnregisterVerticalLayoutCallbacks(SavedVerticalLayout& saved) {
    auto element = saved.element.get();
    if (!element) {
        return;
    }

    try {
        if (saved.heightToken) {
            element.UnregisterPropertyChangedCallback(
                FrameworkElement::HeightProperty(), saved.heightToken);
            saved.heightToken = 0;
        }
        if (saved.alignmentToken) {
            element.UnregisterPropertyChangedCallback(
                FrameworkElement::VerticalAlignmentProperty(),
                saved.alignmentToken);
            saved.alignmentToken = 0;
        }
        if (saved.marginToken) {
            element.UnregisterPropertyChangedCallback(
                FrameworkElement::MarginProperty(), saved.marginToken);
            saved.marginToken = 0;
        }
    } catch (...) {
    }
}

void RegisterVerticalLayoutCallbacks(SavedVerticalLayout& saved) {
    auto element = saved.element.get();
    if (!element) {
        return;
    }

    const double targetHeight = saved.targetHeight;
    const VerticalAlignment targetAlignment = saved.targetAlignment;
    try {
        saved.heightToken = element.RegisterPropertyChangedCallback(
            FrameworkElement::HeightProperty(),
            [targetHeight](DependencyObject const& sender,
                           DependencyProperty const&) {
                HookScope hookScope;
                if (g_unloading || std::isnan(targetHeight)) {
                    return;
                }
                try {
                    auto element = sender.try_as<FrameworkElement>();
                    if (element &&
                        !NearlyEqual(element.Height(), targetHeight)) {
                        element.Height(targetHeight);
                    }
                } catch (...) {
                }
            });

        saved.alignmentToken = element.RegisterPropertyChangedCallback(
            FrameworkElement::VerticalAlignmentProperty(),
            [targetAlignment](DependencyObject const& sender,
                              DependencyProperty const&) {
                HookScope hookScope;
                if (g_unloading) {
                    return;
                }
                try {
                    auto element = sender.try_as<FrameworkElement>();
                    if (element &&
                        element.VerticalAlignment() != targetAlignment) {
                        element.VerticalAlignment(targetAlignment);
                    }
                } catch (...) {
                }
            });

        saved.marginToken = element.RegisterPropertyChangedCallback(
            FrameworkElement::MarginProperty(),
            [](DependencyObject const& sender, DependencyProperty const&) {
                HookScope hookScope;
                if (g_unloading) {
                    return;
                }
                try {
                    auto element = sender.try_as<FrameworkElement>();
                    if (!element) {
                        return;
                    }
                    Thickness margin = element.Margin();
                    if (std::abs(margin.Top) > 0.05 ||
                        std::abs(margin.Bottom) > 0.05) {
                        margin.Top = 0;
                        margin.Bottom = 0;
                        element.Margin(margin);
                    }
                } catch (...) {
                }
            });
    } catch (...) {
    }
}

void ApplyVerticalLayoutTarget(SavedVerticalLayout const& saved) {
    auto element = saved.element.get();
    if (!element) {
        return;
    }

    try {
        if (!std::isnan(saved.targetHeight) &&
            !NearlyEqual(element.Height(), saved.targetHeight)) {
            element.Height(saved.targetHeight);
        }
        if (element.VerticalAlignment() != saved.targetAlignment) {
            element.VerticalAlignment(saved.targetAlignment);
        }

        Thickness margin = element.Margin();
        if (std::abs(margin.Top) > 0.05 ||
            std::abs(margin.Bottom) > 0.05) {
            margin.Top = 0;
            margin.Bottom = 0;
            element.Margin(margin);
        }
    } catch (...) {
    }
}

void SaveAndApplyVerticalLayout(std::vector<SavedVerticalLayout>& layouts,
                                FrameworkElement const& element,
                                double targetHeight,
                                VerticalAlignment targetAlignment) {
    if (!element) {
        return;
    }

    for (auto& saved : layouts) {
        if (saved.element.get() == element) {
            const bool bothTargetHeightsNaN =
                std::isnan(saved.targetHeight) && std::isnan(targetHeight);
            const bool heightTargetChanged =
                !bothTargetHeightsNaN &&
                saved.targetHeight != targetHeight;
            const bool alignmentTargetChanged =
                saved.targetAlignment != targetAlignment;
            if (heightTargetChanged || alignmentTargetChanged) {
                UnregisterVerticalLayoutCallbacks(saved);
                saved.targetHeight = targetHeight;
                saved.targetAlignment = targetAlignment;
                RegisterVerticalLayoutCallbacks(saved);
            }
            ApplyVerticalLayoutTarget(saved);
            return;
        }
    }

    SavedVerticalLayout saved;
    saved.element = winrt::make_weak(element);
    try {
        saved.originalHeight = element.Height();
        saved.originalAlignment = element.VerticalAlignment();
        saved.originalMargin = element.Margin();
        saved.targetHeight = targetHeight;
        saved.targetAlignment = targetAlignment;
    } catch (...) {
        return;
    }
    RegisterVerticalLayoutCallbacks(saved);

    layouts.push_back(std::move(saved));
    ApplyVerticalLayoutTarget(layouts.back());
}

void RestoreVerticalLayouts(
    std::vector<SavedVerticalLayout> const& layouts) {
    for (auto const& saved : layouts) {
        if (auto element = saved.element.get()) {
            try {
                SavedVerticalLayout layoutCopy = saved;
                UnregisterVerticalLayoutCallbacks(layoutCopy);
                element.Height(saved.originalHeight);
                element.VerticalAlignment(saved.originalAlignment);
                element.Margin(saved.originalMargin);
            } catch (...) {
            }
        }
    }
}

double GetSystemTaskbarContentHeightDip() {
    double height = g_systemTaskbarContentHeightDip.load();
    return height > 0 ? height : 48.0;
}

double GetCenteredContentHeightDip(double barHeight) {
    return std::max(
        1.0, std::min(barHeight, GetSystemTaskbarContentHeightDip()));
}

void ApplyVerticalCenteringRecursive(FrameworkElement const& root,
                                     AppliedTaskbarState& record,
                                     int depth = 0) {
    if (!root || depth > 32) {
        return;
    }

    try {
        const bool namedRow =
            ElementNameEquals(root, L"MainStack") ||
            ElementNameEquals(root, L"NonActivatableStack") ||
            ElementNameEquals(root, L"ControlCenterButton") ||
            ElementNameEquals(root, L"NotificationCenterButton") ||
            ElementNameEquals(root, L"ShowDesktopStack");
        const bool omniButton =
            ClassNameEndsWith(winrt::get_class_name(root), L"OmniButton");
        if (namedRow || omniButton) {
            SaveAndApplyVerticalLayout(
                record.savedVerticalLayouts, root,
                std::numeric_limits<double>::quiet_NaN(),
                VerticalAlignment::Center);
        }
    } catch (...) {
    }

    int count = 0;
    try {
        count = VisualTreeHelper::GetChildrenCount(root);
    } catch (...) {
        return;
    }

    for (int i = 0; i < count; i++) {
        FrameworkElement child = nullptr;
        try {
            child =
                VisualTreeHelper::GetChild(root, i).try_as<FrameworkElement>();
        } catch (...) {
        }
        if (child) {
            ApplyVerticalCenteringRecursive(child, record, depth + 1);
        }
    }
}

void ApplyCenteredTrayContent(AppliedTaskbarState& record,
                              FrameworkElement const& trayElement,
                              double barHeight) {
    if (!trayElement || !(barHeight > 0)) {
        return;
    }

    FrameworkElement trayFrameGrid = FindChildByPredicate(
        trayElement, [](FrameworkElement const& element) {
            return ElementNameEquals(element, L"SystemTrayFrameGrid");
        });
    if (trayFrameGrid) {
        SaveAndApplyVerticalLayout(
            record.savedVerticalLayouts, trayFrameGrid, barHeight,
            VerticalAlignment::Stretch);
    }
    ApplyVerticalCenteringRecursive(trayElement, record);
}

void ApplyCenteredTaskbarContent(AppliedTaskbarState& record,
                                 FrameworkElement const& frame,
                                 FrameworkElement const& trayElement,
                                 double barHeight) {
    if (!(barHeight > 0)) {
        return;
    }

    FrameworkElement iconRepeater = FindChildByPredicate(
        frame, [](FrameworkElement const& element) {
            return ElementNameEquals(element, L"TaskbarFrameRepeater");
        });
    if (iconRepeater) {
        SaveAndApplyVerticalLayout(
            record.savedVerticalLayouts, iconRepeater,
            GetCenteredContentHeightDip(barHeight),
            VerticalAlignment::Center);
    }

    ApplyVerticalCenteringRecursive(frame, record);

    ApplyCenteredTrayContent(record, trayElement, barHeight);
}

void RestoreHoverShapes(std::vector<SavedHoverShape> const& savedShapes) {
    for (auto const& saved : savedShapes) {
        if (auto element = saved.element.get()) {
            try {
                if (saved.layoutSaved) {
                    SavedHoverShape layoutCopy = saved;
                    UnregisterTrayHoverBoxCallbacks(layoutCopy);
                    element.Height(saved.originalHeight);
                    element.MaxHeight(saved.originalMaxHeight);
                    element.VerticalAlignment(saved.originalAlignment);
                    element.Margin(saved.originalMargin);
                }

                DependencyProperty property =
                    GetHoverShapeRadiusProperty(saved.kind);
                if (property && saved.callbackToken) {
                    element.UnregisterPropertyChangedCallback(
                        property, saved.callbackToken);
                }
                SetHoverShapeRadius(element, saved.kind,
                                    saved.cornerRadius);
            } catch (...) {
            }
        }
    }
}

void ApplyHoverShapesRecursive(FrameworkElement const& root,
                               AppliedTaskbarState& record,
                               double radius,
                               bool trayContext = false,
                               int depth = 0) {
    if (!root || depth > 32) {
        return;
    }

    if (IsHoverShapeTarget(root)) {
        const bool namedBackground = IsHoverBackgroundElement(root);
        HoverShapeKind kind;
        bool supported = false;
        if (root.try_as<Control>()) {
            kind = HoverShapeKind::Control;
            supported = true;
        } else if (root.try_as<Border>()) {
            kind = HoverShapeKind::Border;
            supported = true;
        } else if (root.try_as<Grid>()) {
            kind = HoverShapeKind::Grid;
            supported = true;
        } else if (root.try_as<ContentPresenter>()) {
            kind = HoverShapeKind::ContentPresenter;
            supported = true;
        }

        if (supported) {
            SavedHoverShape* savedShape = nullptr;
            for (auto& saved : record.savedHoverShapes) {
                if (saved.element.get() == root) {
                    savedShape = &saved;
                    break;
                }
            }

            if (!savedShape) {
                SavedHoverShape saved;
                saved.element = winrt::make_weak(root);
                saved.kind = kind;
                saved.cornerRadius = GetHoverShapeRadius(root, kind);

                DependencyProperty property =
                    GetHoverShapeRadiusProperty(kind);
                if (property) {
                    saved.callbackToken =
                        root.RegisterPropertyChangedCallback(
                            property,
                            [kind](DependencyObject const& sender,
                                   DependencyProperty const&) {
                                HookScope hookScope;
                                if (g_unloading) {
                                    return;
                                }
                                try {
                                    auto element =
                                        sender.try_as<FrameworkElement>();
                                    if (!element) {
                                        return;
                                    }

                                    double target = g_hoverRadiusDip.load();
                                    if (auto xamlRoot = element.XamlRoot()) {
                                        double scale =
                                            xamlRoot.RasterizationScale();
                                        if (scale > 0) {
                                            target =
                                                static_cast<double>(
                                                    g_settingHoverCornerRadius
                                                        .load()) /
                                                scale;
                                        }
                                    }
                                    CornerRadius current =
                                        GetHoverShapeRadius(element, kind);
                                    if (std::abs(current.TopLeft - target) >
                                            0.05 ||
                                        std::abs(current.TopRight - target) >
                                            0.05 ||
                                        std::abs(current.BottomRight - target) >
                                            0.05 ||
                                        std::abs(current.BottomLeft - target) >
                                            0.05) {
                                        SetHoverShapeRadius(
                                            element, kind,
                                            CornerRadius{
                                                target, target, target,
                                                target});
                                    }
                                } catch (...) {
                                }
                            });
                }

                record.savedHoverShapes.push_back(std::move(saved));
                savedShape = &record.savedHoverShapes.back();
            }

            if (namedBackground && trayContext) {
                double hoverHeight =
                    std::max(1.0,
                             GetSystemTaskbarContentHeightDip() - 14.0);
                SaveAndApplyTrayHoverBoxLayout(*savedShape, root,
                                               hoverHeight);
            }

            SetHoverShapeRadius(
                root, kind, CornerRadius{radius, radius, radius, radius});
        }
    }

    int count = 0;
    try {
        count = VisualTreeHelper::GetChildrenCount(root);
    } catch (...) {
        return;
    }

    for (int i = 0; i < count; i++) {
        FrameworkElement child = nullptr;
        try {
            child =
                VisualTreeHelper::GetChild(root, i).try_as<FrameworkElement>();
        } catch (...) {
        }
        if (child) {
            ApplyHoverShapesRecursive(child, record, radius, trayContext,
                                      depth + 1);
        }
    }
}

void CollectBackgroundRects(FrameworkElement const& root,
                            std::vector<FrameworkElement>& result,
                            int depth = 0) {
    if (!root || depth > 40) {
        return;
    }

    int count = 0;
    try {
        count = VisualTreeHelper::GetChildrenCount(root);
    } catch (...) {
        return;
    }

    for (int i = 0; i < count; i++) {
        FrameworkElement child = nullptr;
        try {
            child =
                VisualTreeHelper::GetChild(root, i).try_as<FrameworkElement>();
        } catch (...) {
        }

        if (!child) {
            continue;
        }

        try {
            auto className = winrt::get_class_name(child);
            if (ClassNameEquals(className, L"Taskbar.TaskbarBackground") &&
                ElementNameEquals(child, L"HoverFlyoutBackgroundControl")) {
                continue;
            }

            if (ClassNameEndsWith(className, L"Rectangle") &&
                (ElementNameEquals(child, L"BackgroundFill") ||
                 ElementNameEquals(child, L"BackgroundStroke"))) {
                result.push_back(child);
            }
        } catch (...) {
        }

        CollectBackgroundRects(child, result, depth + 1);
    }
}

Grid FindRootGrid(FrameworkElement const& frame) {
    FrameworkElement rootElement = FindChildByPredicate(
        frame, [](FrameworkElement const& element) {
            return ElementNameEquals(element, L"RootGrid");
        });
    return rootElement ? rootElement.try_as<Grid>() : nullptr;
}

Brush FindOriginalBackgroundBrush(
    std::vector<FrameworkElement> const& backgroundRects) {
    for (auto const& element : backgroundRects) {
        if (ElementNameEquals(element, L"BackgroundFill")) {
            if (auto rect = element.try_as<Shapes::Rectangle>()) {
                return rect.Fill();
            }
        }
    }

    return nullptr;
}

int HexDigitValue(wchar_t ch) {
    if (ch >= L'0' && ch <= L'9') {
        return ch - L'0';
    }
    if (ch >= L'a' && ch <= L'f') {
        return ch - L'a' + 10;
    }
    if (ch >= L'A' && ch <= L'F') {
        return ch - L'A' + 10;
    }
    return -1;
}

bool ParseHexColor(std::wstring_view value,
                   unsigned& rgb,
                   unsigned& alpha,
                   bool& hasAlpha) {
    if (!value.empty() && value.front() == L'#') {
        value.remove_prefix(1);
    }
    if (value.size() != 6 && value.size() != 8) {
        return false;
    }

    unsigned parsed = 0;
    for (wchar_t ch : value) {
        int digit = HexDigitValue(ch);
        if (digit < 0) {
            return false;
        }
        parsed = (parsed << 4) | static_cast<unsigned>(digit);
    }

    if (value.size() == 6) {
        rgb = parsed;
        alpha = 0xFF;
        hasAlpha = false;
    } else {
        alpha = (parsed >> 24) & 0xFF;
        rgb = parsed & 0xFFFFFF;
        hasAlpha = true;
    }
    return true;
}

struct ParsedBackgroundColor {
    unsigned rgb = 0x202020;
    unsigned alpha = 0xFF;
    bool hasAlpha = false;
};

ParsedBackgroundColor ParseBackgroundColor(std::wstring_view value,
                                           std::wstring_view fallback) {
    ParsedBackgroundColor result;
    unsigned alpha = 0xFF;
    bool hasAlpha = false;
    if (ParseHexColor(value, result.rgb, alpha, hasAlpha)) {
        result.alpha = alpha;
        result.hasAlpha = hasAlpha;
        return result;
    }
    if (ParseHexColor(fallback, result.rgb, alpha, hasAlpha)) {
        result.alpha = alpha;
        result.hasAlpha = hasAlpha;
        return result;
    }
    return result;
}

winrt::Windows::UI::Color MakeColor(unsigned rgb, unsigned alpha) {
    return winrt::Windows::UI::Color{
        static_cast<uint8_t>(alpha & 0xFF),
        static_cast<uint8_t>((rgb >> 16) & 0xFF),
        static_cast<uint8_t>((rgb >> 8) & 0xFF),
        static_cast<uint8_t>(rgb & 0xFF)};
}

unsigned AlphaFromOpacity(int opacityPercent) {
    return static_cast<unsigned>(
        std::lround(std::clamp(opacityPercent, 0, 100) * 255.0 / 100.0));
}

std::wstring EnsureXamlNamespace(std::wstring xaml) {
    size_t firstTag = xaml.find(L'<');
    if (firstTag == std::wstring::npos) {
        return xaml;
    }

    size_t firstTagClose = xaml.find(L'>', firstTag);
    if (firstTagClose == std::wstring::npos) {
        return xaml;
    }

    size_t xmlnsPos = xaml.find(L"xmlns", firstTag);
    if (xmlnsPos != std::wstring::npos && xmlnsPos < firstTagClose) {
        return xaml;
    }

    size_t insertPos = xaml.find_first_of(L" \t\r\n/>", firstTag + 1);
    if (insertPos == std::wstring::npos || insertPos > firstTagClose) {
        insertPos = firstTagClose;
    }
    xaml.insert(insertPos,
                L" xmlns=\"http://schemas.microsoft.com/winfx/2006/xaml/"
                L"presentation\"");
    return xaml;
}

namespace FrostedBackdrop {

constexpr float kFrostedBlurAmount = 20.0f;

constexpr GUID kClsidD2D1Composite = {
    0x48fc9f51, 0xf6ac, 0x48f1, {0x8b, 0x58, 0x3b, 0x28, 0xac, 0x46, 0xf7, 0x6d}};
constexpr GUID kClsidD2D1Flood = {
    0x61c23c20, 0xae69, 0x4d8e, {0x94, 0xcf, 0x50, 0x07, 0x8d, 0xf6, 0x38, 0xf2}};
constexpr GUID kClsidD2D1GaussianBlur = {
    0x1feb6d69, 0x2fe6, 0x4ac9, {0x8c, 0x58, 0x1d, 0x7f, 0x93, 0xe7, 0xa6, 0xa5}};

constexpr UINT kD2D1CompositePropMode = 0;
constexpr UINT32 kD2D1CompositeModeSourceOver = 0;
constexpr UINT kD2D1FloodPropColor = 0;
constexpr UINT kD2D1GaussianBlurPropStandardDeviation = 0;
constexpr UINT kD2D1GaussianBlurPropOptimization = 1;
constexpr UINT kD2D1GaussianBlurPropBorderMode = 2;
constexpr UINT32 kD2D1GaussianBlurOptimizationBalanced = 1;
constexpr UINT32 kD2D1BorderModeHard = 1;

enum GRAPHICS_EFFECT_PROPERTY_MAPPING : int32_t {
    GRAPHICS_EFFECT_PROPERTY_MAPPING_UNKNOWN = 0,
    GRAPHICS_EFFECT_PROPERTY_MAPPING_DIRECT = 1,
};

using AbiPropertyValue =
    winrt::impl::abi_t<winrt::Windows::Foundation::IPropertyValue>;
using AbiGraphicsEffectSource =
    winrt::impl::abi_t<winrt::Windows::Graphics::Effects::IGraphicsEffectSource>;

#undef INTERFACE
#define INTERFACE IGraphicsEffectD2D1Interop
DECLARE_INTERFACE_IID_(IGraphicsEffectD2D1Interop,
                       IUnknown,
                       "2FC57384-A068-44D7-A331-30982FCF7177") {
    STDMETHOD(GetEffectId)(GUID* id) PURE;
    STDMETHOD(GetNamedPropertyMapping)(
        LPCWSTR name,
        UINT* index,
        GRAPHICS_EFFECT_PROPERTY_MAPPING* mapping) PURE;
    STDMETHOD(GetPropertyCount)(UINT* count) PURE;
    STDMETHOD(GetProperty)(UINT index, AbiPropertyValue** value) PURE;
    STDMETHOD(GetSource)(UINT index, AbiGraphicsEffectSource** source) PURE;
    STDMETHOD(GetSourceCount)(UINT* count) PURE;
};
#undef INTERFACE

}  // namespace FrostedBackdrop

template <>
inline constexpr winrt::guid
    winrt::impl::guid_v<FrostedBackdrop::IGraphicsEffectD2D1Interop>{
        0x2FC57384,
        0xA068,
        0x44D7,
        {0xA3, 0x31, 0x30, 0x98, 0x2F, 0xCF, 0x71, 0x77}};

namespace FrostedBackdrop {

HRESULT DetachPropertyValue(
    winrt::Windows::Foundation::IInspectable const& boxed,
    AbiPropertyValue** value) noexcept {
    try {
        auto prop = boxed.as<winrt::Windows::Foundation::IPropertyValue>();
        *value = static_cast<AbiPropertyValue*>(winrt::detach_abi(prop));
        return S_OK;
    } catch (...) {
        return winrt::to_hresult();
    }
}

struct GaussianBlurEffect
    : winrt::implements<GaussianBlurEffect,
                        winrt::Windows::Graphics::Effects::IGraphicsEffect,
                        winrt::Windows::Graphics::Effects::IGraphicsEffectSource,
                        IGraphicsEffectD2D1Interop> {
    HRESULT STDMETHODCALLTYPE GetEffectId(GUID* id) noexcept override {
        if (!id) {
            return E_INVALIDARG;
        }
        *id = kClsidD2D1GaussianBlur;
        return S_OK;
    }

    HRESULT STDMETHODCALLTYPE GetNamedPropertyMapping(
        LPCWSTR name,
        UINT* index,
        GRAPHICS_EFFECT_PROPERTY_MAPPING* mapping) noexcept override {
        if (!name || !index || !mapping) {
            return E_INVALIDARG;
        }
        const std::wstring_view nameView(name);
        if (nameView == L"BlurAmount") {
            *index = kD2D1GaussianBlurPropStandardDeviation;
            *mapping = GRAPHICS_EFFECT_PROPERTY_MAPPING_DIRECT;
            return S_OK;
        }
        if (nameView == L"Optimization") {
            *index = kD2D1GaussianBlurPropOptimization;
            *mapping = GRAPHICS_EFFECT_PROPERTY_MAPPING_DIRECT;
            return S_OK;
        }
        if (nameView == L"BorderMode") {
            *index = kD2D1GaussianBlurPropBorderMode;
            *mapping = GRAPHICS_EFFECT_PROPERTY_MAPPING_DIRECT;
            return S_OK;
        }
        return E_INVALIDARG;
    }

    HRESULT STDMETHODCALLTYPE GetPropertyCount(UINT* count) noexcept override {
        if (!count) {
            return E_INVALIDARG;
        }
        *count = 3;
        return S_OK;
    }

    HRESULT STDMETHODCALLTYPE GetProperty(
        UINT index,
        AbiPropertyValue** value) noexcept override {
        if (!value) {
            return E_INVALIDARG;
        }
        switch (index) {
        case kD2D1GaussianBlurPropStandardDeviation:
            return DetachPropertyValue(
                winrt::Windows::Foundation::PropertyValue::CreateSingle(
                    BlurAmount),
                value);
        case kD2D1GaussianBlurPropOptimization:
            return DetachPropertyValue(
                winrt::Windows::Foundation::PropertyValue::CreateUInt32(
                    kD2D1GaussianBlurOptimizationBalanced),
                value);
        case kD2D1GaussianBlurPropBorderMode:
            return DetachPropertyValue(
                winrt::Windows::Foundation::PropertyValue::CreateUInt32(
                    kD2D1BorderModeHard),
                value);
        default:
            return E_BOUNDS;
        }
    }

    HRESULT STDMETHODCALLTYPE GetSource(
        UINT index,
        AbiGraphicsEffectSource** source) noexcept override {
        if (!source) {
            return E_INVALIDARG;
        }
        if (index != 0) {
            return E_BOUNDS;
        }
        winrt::copy_to_abi(Source, *reinterpret_cast<void**>(source));
        return S_OK;
    }

    HRESULT STDMETHODCALLTYPE GetSourceCount(UINT* count) noexcept override {
        if (!count) {
            return E_INVALIDARG;
        }
        *count = 1;
        return S_OK;
    }

    winrt::hstring Name() {
        return m_name;
    }

    void Name(winrt::hstring const& name) {
        m_name = name;
    }

    winrt::Windows::Graphics::Effects::IGraphicsEffectSource Source{nullptr};
    float BlurAmount = kFrostedBlurAmount;

   private:
    winrt::hstring m_name{L"GaussianBlurEffect"};
};

struct FloodEffect
    : winrt::implements<FloodEffect,
                        winrt::Windows::Graphics::Effects::IGraphicsEffect,
                        winrt::Windows::Graphics::Effects::IGraphicsEffectSource,
                        IGraphicsEffectD2D1Interop> {
    HRESULT STDMETHODCALLTYPE GetEffectId(GUID* id) noexcept override {
        if (!id) {
            return E_INVALIDARG;
        }
        *id = kClsidD2D1Flood;
        return S_OK;
    }

    HRESULT STDMETHODCALLTYPE GetNamedPropertyMapping(
        LPCWSTR name,
        UINT* index,
        GRAPHICS_EFFECT_PROPERTY_MAPPING* mapping) noexcept override {
        if (!name || !index || !mapping) {
            return E_INVALIDARG;
        }
        if (std::wstring_view(name) == L"Color") {
            *index = kD2D1FloodPropColor;
            *mapping = GRAPHICS_EFFECT_PROPERTY_MAPPING_DIRECT;
            return S_OK;
        }
        return E_INVALIDARG;
    }

    HRESULT STDMETHODCALLTYPE GetPropertyCount(UINT* count) noexcept override {
        if (!count) {
            return E_INVALIDARG;
        }
        *count = 1;
        return S_OK;
    }

    HRESULT STDMETHODCALLTYPE GetProperty(
        UINT index,
        AbiPropertyValue** value) noexcept override {
        if (!value) {
            return E_INVALIDARG;
        }
        if (index != kD2D1FloodPropColor) {
            return E_BOUNDS;
        }
        const float rgba[4] = {
            Color.R / 255.0f,
            Color.G / 255.0f,
            Color.B / 255.0f,
            Color.A / 255.0f,
        };
        return DetachPropertyValue(
            winrt::Windows::Foundation::PropertyValue::CreateSingleArray(rgba),
            value);
    }

    HRESULT STDMETHODCALLTYPE GetSource(
        UINT,
        AbiGraphicsEffectSource** source) noexcept override {
        if (!source) {
            return E_INVALIDARG;
        }
        return E_BOUNDS;
    }

    HRESULT STDMETHODCALLTYPE GetSourceCount(UINT* count) noexcept override {
        if (!count) {
            return E_INVALIDARG;
        }
        *count = 0;
        return S_OK;
    }

    winrt::hstring Name() {
        return m_name;
    }

    void Name(winrt::hstring const& name) {
        m_name = name;
    }

    winrt::Windows::UI::Color Color{};

   private:
    winrt::hstring m_name{L"FloodEffect"};
};

struct CompositeEffect
    : winrt::implements<CompositeEffect,
                        winrt::Windows::Graphics::Effects::IGraphicsEffect,
                        winrt::Windows::Graphics::Effects::IGraphicsEffectSource,
                        IGraphicsEffectD2D1Interop> {
    HRESULT STDMETHODCALLTYPE GetEffectId(GUID* id) noexcept override {
        if (!id) {
            return E_INVALIDARG;
        }
        *id = kClsidD2D1Composite;
        return S_OK;
    }

    HRESULT STDMETHODCALLTYPE GetNamedPropertyMapping(
        LPCWSTR name,
        UINT* index,
        GRAPHICS_EFFECT_PROPERTY_MAPPING* mapping) noexcept override {
        if (!name || !index || !mapping) {
            return E_INVALIDARG;
        }
        if (std::wstring_view(name) == L"Mode") {
            *index = kD2D1CompositePropMode;
            *mapping = GRAPHICS_EFFECT_PROPERTY_MAPPING_DIRECT;
            return S_OK;
        }
        return E_INVALIDARG;
    }

    HRESULT STDMETHODCALLTYPE GetPropertyCount(UINT* count) noexcept override {
        if (!count) {
            return E_INVALIDARG;
        }
        *count = 1;
        return S_OK;
    }

    HRESULT STDMETHODCALLTYPE GetProperty(
        UINT index,
        AbiPropertyValue** value) noexcept override {
        if (!value) {
            return E_INVALIDARG;
        }
        if (index != kD2D1CompositePropMode) {
            return E_BOUNDS;
        }
        return DetachPropertyValue(
            winrt::Windows::Foundation::PropertyValue::CreateUInt32(
                kD2D1CompositeModeSourceOver),
            value);
    }

    HRESULT STDMETHODCALLTYPE GetSource(
        UINT index,
        AbiGraphicsEffectSource** source) noexcept override {
        if (!source) {
            return E_INVALIDARG;
        }
        if (index >= Sources.size()) {
            return E_BOUNDS;
        }
        winrt::copy_to_abi(Sources[index], *reinterpret_cast<void**>(source));
        return S_OK;
    }

    HRESULT STDMETHODCALLTYPE GetSourceCount(UINT* count) noexcept override {
        if (!count) {
            return E_INVALIDARG;
        }
        *count = static_cast<UINT>(Sources.size());
        return S_OK;
    }

    winrt::hstring Name() {
        return m_name;
    }

    void Name(winrt::hstring const& name) {
        m_name = name;
    }

    std::vector<winrt::Windows::Graphics::Effects::IGraphicsEffectSource>
        Sources;

   private:
    winrt::hstring m_name{L"CompositeEffect"};
};

bool ShouldUseFrostedFallback() {
    try {
        winrt::Windows::UI::ViewManagement::UISettings uiSettings;
        if (!uiSettings.AdvancedEffectsEnabled()) {
            return true;
        }
    } catch (...) {
    }

    SYSTEM_POWER_STATUS powerStatus{};
    if (GetSystemPowerStatus(&powerStatus) &&
        powerStatus.SystemStatusFlag != 0) {
        return true;
    }

    return false;
}

struct FrostedBlurBrush : XamlCompositionBrushBaseT<FrostedBlurBrush> {
    FrostedBlurBrush(UIElement const& hostElement,
                     float blurAmount,
                     winrt::Windows::UI::Color tintColor)
        : m_compositor(
              ElementCompositionPreview::GetElementVisual(hostElement)
                  .Compositor()),
          m_blurAmount(blurAmount),
          m_tintColor(tintColor) {
        FallbackColor(winrt::Windows::UI::Color{
            0xFF, tintColor.R, tintColor.G, tintColor.B});
    }

    void OnConnected() {
        HookScope hookScope;
        if (CompositionBrush() || g_unloading) {
            return;
        }

        try {
            if (ShouldUseFrostedFallback()) {
                CompositionBrush(m_compositor.CreateColorBrush(
                    winrt::Windows::UI::Color{
                        0xFF, m_tintColor.R, m_tintColor.G, m_tintColor.B}));
                return;
            }

            auto backdropBrush = m_compositor.CreateBackdropBrush();

            auto blurEffect = winrt::make_self<GaussianBlurEffect>();
            blurEffect->Source =
                winrt::Windows::UI::Composition::
                    CompositionEffectSourceParameter(L"backdrop");
            blurEffect->BlurAmount = m_blurAmount;

            auto floodEffect = winrt::make_self<FloodEffect>();
            floodEffect->Color = m_tintColor;

            auto compositeEffect = winrt::make_self<CompositeEffect>();
            compositeEffect->Sources = {*blurEffect, *floodEffect};

            auto factory = m_compositor.CreateEffectFactory(*compositeEffect);
            auto effectBrush = factory.CreateBrush();
            effectBrush.SetSourceParameter(L"backdrop", backdropBrush);

            CompositionBrush(effectBrush);
        } catch (winrt::hresult_error const& ex) {
            Wh_Log(L"Failed to create frosted blur effect: %08X",
                   static_cast<unsigned int>(ex.code()));
        } catch (...) {
        }
    }

    void OnDisconnected() {
        HookScope hookScope;
        try {
            if (auto brush = CompositionBrush()) {
                brush.Close();
                CompositionBrush(nullptr);
            }
        } catch (...) {
        }
    }

   private:
    winrt::Windows::UI::Composition::Compositor m_compositor;
    float m_blurAmount;
    winrt::Windows::UI::Color m_tintColor;
};

}  // namespace FrostedBackdrop

Brush CreateBackgroundBrush(BackgroundSettings const& settings,
                            UIElement const& hostElement) {
    try {
        switch (settings.style) {
        case BackgroundStyle::custom: {
            if (settings.customXaml.empty()) {
                return nullptr;
            }
            try {
                return XamlReader::Load(winrt::hstring(
                                            EnsureXamlNamespace(
                                                settings.customXaml)))
                    .try_as<Brush>();
            } catch (winrt::hresult_error const& ex) {
                Wh_Log(L"Failed to parse custom background brush: %08X",
                       static_cast<unsigned int>(ex.code()));
                return nullptr;
            }
        }

        case BackgroundStyle::system:
            return nullptr;

        case BackgroundStyle::transparent: {
            SolidColorBrush brush;
            brush.Color(MakeColor(0, 0));
            return brush;
        }

        case BackgroundStyle::solid: {
            ParsedBackgroundColor color =
                ParseBackgroundColor(settings.color, L"#e0c3ff");
            SolidColorBrush brush;
            brush.Color(MakeColor(
                color.rgb, color.hasAlpha ? color.alpha : 0xFF));
            return brush;
        }

        case BackgroundStyle::translucent: {
            ParsedBackgroundColor color =
                ParseBackgroundColor(settings.color, L"#e0c3ff");
            SolidColorBrush brush;
            brush.Color(MakeColor(color.rgb,
                                  AlphaFromOpacity(settings.opacity)));
            return brush;
        }

        case BackgroundStyle::frosted: {
            if (!hostElement) {
                return nullptr;
            }
            ParsedBackgroundColor color =
                ParseBackgroundColor(settings.color, L"#e0c3ff");
            winrt::Windows::UI::Color tintColor =
                MakeColor(color.rgb, AlphaFromOpacity(settings.opacity));
            return winrt::make<FrostedBackdrop::FrostedBlurBrush>(
                hostElement, FrostedBackdrop::kFrostedBlurAmount, tintColor);
        }

        case BackgroundStyle::gradient: {
            ParsedBackgroundColor color1 =
                ParseBackgroundColor(settings.gradientColor1, L"#FFFFFF");
            ParsedBackgroundColor color2 =
                ParseBackgroundColor(settings.gradientColor2, L"#00C853");
            unsigned alpha = AlphaFromOpacity(settings.opacity);

            LinearGradientBrush brush;
            GradientStop stop1;
            stop1.Color(MakeColor(color1.rgb, alpha));
            stop1.Offset(
                std::clamp(settings.gradientStartPosition, 0, 100) / 100.0);
            GradientStop stop2;
            stop2.Color(MakeColor(color2.rgb, alpha));
            stop2.Offset(
                std::clamp(settings.gradientEndPosition, 0, 100) / 100.0);
            brush.GradientStops().Append(stop1);
            brush.GradientStops().Append(stop2);

            double angle =
                settings.gradientAngle * 3.14159265358979323846 / 180.0;
            double dx = std::cos(angle);
            double dy = std::sin(angle);
            brush.StartPoint(winrt::Windows::Foundation::Point{
                static_cast<float>(0.5 - dx / 2),
                static_cast<float>(0.5 - dy / 2)});
            brush.EndPoint(winrt::Windows::Foundation::Point{
                static_cast<float>(0.5 + dx / 2),
                static_cast<float>(0.5 + dy / 2)});
            return brush;
        }
        }
    } catch (winrt::hresult_error const& ex) {
        Wh_Log(L"Failed to create background brush (style=%d): %08X",
               static_cast<int>(settings.style),
               static_cast<unsigned int>(ex.code()));
    } catch (...) {
    }

    return nullptr;
}

XamlRoot GetXamlRootForTaskbarWindow(HWND taskbarWnd);
HWND FindTaskbarWindowForXamlRoot(XamlRoot const& xamlRoot);
HWND FindTaskbarWindowForFrame(FrameworkElement const& frame);
FrameworkElement FindTaskbarFrameInXamlRoot(XamlRoot const& xamlRoot);

double GetTaskbarWindowScale(HWND taskbarWnd) {
    if (taskbarWnd) {
        UINT dpi = GetDpiForWindow(taskbarWnd);
        if (dpi) {
            return static_cast<double>(dpi) / 96.0;
        }
    }

    return 0.0;
}

double GetWindowWidthDip(HWND taskbarWnd, double scale) {
    if (!taskbarWnd || scale <= 0) {
        return 0.0;
    }

    RECT rect{};
    if (!GetWindowRect(taskbarWnd, &rect)) {
        return 0.0;
    }

    double width = (rect.right - rect.left) / scale;
    return width > 0 ? width : 0.0;
}

double GetWindowHeightDip(HWND taskbarWnd, double scale) {
    if (!taskbarWnd || scale <= 0) {
        return 0.0;
    }

    RECT rect{};
    if (!GetWindowRect(taskbarWnd, &rect)) {
        return 0.0;
    }

    double height = (rect.bottom - rect.top) / scale;
    return height > 0 ? height : 0.0;
}

double GetTaskbarScale(FrameworkElement const& frame) {
    try {
        if (auto xamlRoot = frame.XamlRoot()) {
            double rasterizationScale = xamlRoot.RasterizationScale();
            if (rasterizationScale > 0) {
                return rasterizationScale;
            }
        }
    } catch (...) {
    }

    return 1.0;
}

double GetEffectiveScale(FrameworkElement const& frame, HWND taskbarWnd) {
    double scale = GetTaskbarWindowScale(taskbarWnd);
    if (scale <= 0) {
        scale = GetTaskbarScale(frame);
    }
    return scale;
}

double GetTaskbarAreaHeightDip(int areaHeightSetting,
                               FrameworkElement const& frame,
                               HWND taskbarWnd,
                               double scale) {
    if (areaHeightSetting > 0 && scale > 0) {
        return areaHeightSetting / scale;
    }

    try {
        double height = frame.ActualHeight();
        if (height > 0) {
            return height;
        }
    } catch (...) {
    }

    return GetWindowHeightDip(taskbarWnd, scale);
}

double GetTaskbarWidthDip(int taskbarWidthSetting,
                          FrameworkElement const& frame,
                          HWND taskbarWnd,
                          double scale) {
    if (taskbarWidthSetting <= 0) {
        return 0.0;
    }

    double width = taskbarWidthSetting / scale;

    double windowWidth = GetWindowWidthDip(taskbarWnd, scale);
    if (windowWidth <= 0) {
        try {
            if (auto xamlRoot = frame.XamlRoot()) {
                windowWidth = xamlRoot.Size().Width;
            }
        } catch (...) {
        }
    }

    if (windowWidth > 0 && width > windowWidth) {
        width = windowWidth;
    }

    return width;
}

double GetFloatMarginDip(int floatMarginSetting, double scale) {
    if (scale <= 0) {
        return 0.0;
    }

    return floatMarginSetting / scale;
}

double GetFrameHeightDip(int areaHeightSetting, double scale) {
    if (areaHeightSetting <= 0 || scale <= 0) {
        return 0.0;
    }

    return areaHeightSetting / scale;
}

double GetBarHeightDip(double areaHeight, double floatMargin) {
    if (areaHeight <= 0) {
        return 0.0;
    }

    // When Explorer starts, its HWND is still at the system taskbar height
    // while the XAML is being initialized. Do not derive the floating bar's
    // height from that transient HWND height. The configured taskbar-area
    // height is authoritative; using the old 48-DIP window height made the
    // first frame persist as the short bar seen after an Explorer restart.
    double barHeight = areaHeight - floatMargin;
    if (barHeight < 1) {
        barHeight = 1;
    }

    return barHeight;
}

double GetTrayGapDip(int taskbarWidthSetting,
                     FrameworkElement const& frame,
                     FrameworkElement const& trayElement,
                     HWND taskbarWnd,
                     double scale) {
    // On newer taskbar implementations the tray is an item inside the
    // TaskbarFrame rather than a sibling of it. It already follows the frame's
    // right edge, so applying the old sibling margin would push it outside the
    // floating bar. Also bail out if the tray is not currently a direct sibling
    // of the frame (e.g. transiently detached during visual tree updates).
    if (!trayElement || !IsVisualSiblingOf(trayElement, frame)) {
        return 0.0;
    }

    double windowWidth = GetWindowWidthDip(taskbarWnd, scale);

    double pillWidth = 0.0;
    if (taskbarWidthSetting > 0) {
        pillWidth = GetTaskbarWidthDip(taskbarWidthSetting, frame, taskbarWnd,
                                       scale);
    } else {
        try {
            pillWidth = frame.ActualWidth();
        } catch (...) {
        }
    }

    if (windowWidth <= 0 || pillWidth <= 0 || windowWidth <= pillWidth) {
        return 0.0;
    }

    double gap = (windowWidth - pillWidth) / 2.0;

    double trayWidth = 0.0;
    if (trayElement) {
        try {
            trayWidth = trayElement.ActualWidth();
        } catch (...) {
        }
    }

    if (trayWidth > 0 && gap > windowWidth - trayWidth) {
        gap = windowWidth - trayWidth;
    }

    return gap > 0 ? gap : 0.0;
}

FrameworkElement FindTaskbarTray(FrameworkElement const& frame) {
    FrameworkElement parent = nullptr;
    try {
        parent = VisualTreeHelper::GetParent(frame).try_as<FrameworkElement>();
    } catch (...) {
        return nullptr;
    }

    if (!parent) {
        return nullptr;
    }

    int count = 0;
    try {
        count = VisualTreeHelper::GetChildrenCount(parent);
    } catch (...) {
        return nullptr;
    }

    for (int i = 0; i < count; i++) {
        FrameworkElement child = nullptr;
        try {
            child =
                VisualTreeHelper::GetChild(parent, i).try_as<FrameworkElement>();
        } catch (...) {
        }

        if (!child) {
            continue;
        }

        try {
            if (ClassNameEquals(winrt::get_class_name(child),
                                L"SystemTray.SystemTrayFrame")) {
                return child;
            }
        } catch (...) {
        }
    }

    // Windows 11 25H2 hosts the tray as a TaskbarExtensionElement item in the
    // frame's TaskbarFrameRepeater:
    //   TaskbarFrame > RootGrid > TaskbarFrameRepeater
    //     > TaskbarExtensionElement > ContentPresenter > SystemTrayFrame
    //
    // Search by the stable SystemTrayFrame class instead of relying on the
    // intermediate wrapper names, which have changed between builds.
    try {
        return FindChildByPredicate(
            frame, [](FrameworkElement const& element) {
                try {
                    return ClassNameEquals(winrt::get_class_name(element),
                                           L"SystemTray.SystemTrayFrame");
                } catch (...) {
                    return false;
                }
            });
    } catch (...) {
        return nullptr;
    }
}

// A freshly created taskbar keeps the native 48-DIP height on the Border and
// ScrollViewer around TaskbarFrame. Set the complete hosting chain, otherwise
// the outer ScrollViewer clips the frame back to the system taskbar height.
void SetAncestorHeightsForFrame(FrameworkElement const& frame,
                                double heightDip,
                                AppliedTaskbarState& record) {
    if (!(heightDip > 0)) {
        return;
    }

    try {
        FrameworkElement current =
            VisualTreeHelper::GetParent(frame).try_as<FrameworkElement>();
        for (int depth = 0; current && depth < 8; depth++) {
            const bool isScrollViewer = ClassNameEquals(
                winrt::get_class_name(current),
                L"Windows.UI.Xaml.Controls.ScrollViewer");
            bool alreadySaved = false;
            for (auto const& saved : record.savedAncestorHeights) {
                if (saved.element.get() == current) {
                    alreadySaved = true;
                    break;
                }
            }
            if (!alreadySaved) {
                SavedTaskbarAncestorHeight saved;
                saved.element = winrt::make_weak(current);
                saved.alignToBottom = isScrollViewer;
                try {
                    auto unsetValue = DependencyProperty::UnsetValue();
                    saved.heightHadLocalValue =
                        current.ReadLocalValue(
                            FrameworkElement::HeightProperty()) !=
                        unsetValue;
                    if (saved.heightHadLocalValue) {
                        saved.originalHeight = current.Height();
                    }
                    saved.heightLocalStateSaved = true;
                    if (isScrollViewer) {
                        saved.alignmentHadLocalValue =
                            current.ReadLocalValue(
                                FrameworkElement::VerticalAlignmentProperty()) !=
                            unsetValue;
                        if (saved.alignmentHadLocalValue) {
                            saved.originalAlignment =
                                current.VerticalAlignment();
                        }
                        saved.alignmentLocalStateSaved = true;
                    }
                } catch (...) {
                }
                record.savedAncestorHeights.push_back(std::move(saved));
            }

            current.Height(heightDip);
            current.InvalidateMeasure();
            if (isScrollViewer) {
                // Explorer centers the 48-DIP ScrollViewer. With Center
                // alignment its parent's old 48-DIP slot still constrains a
                // taller explicit height. Bottom alignment lets it extend
                // upward inside the already expanded taskbar area.
                current.VerticalAlignment(VerticalAlignment::Bottom);
                if (auto outerParent = VisualTreeHelper::GetParent(current)
                                           .try_as<FrameworkElement>()) {
                    outerParent.InvalidateMeasure();
                }
                break;
            }
            current = VisualTreeHelper::GetParent(current)
                          .try_as<FrameworkElement>();
        }
    } catch (...) {
    }
}

HWND FindIslandWindow(HWND taskbarWnd) {
    if (!taskbarWnd) {
        return nullptr;
    }

    return FindWindowExW(
        taskbarWnd, nullptr,
        L"Windows.UI.Composition.DesktopWindowContentBridge", nullptr);
}

struct FindTaskbarWindowContext {
    HMONITOR monitor;
    HWND result;
};

BOOL CALLBACK FindTaskbarWindowOnMonitorEnumProc(HWND hWnd, LPARAM lParam) {
    auto context = reinterpret_cast<FindTaskbarWindowContext*>(lParam);

    WCHAR className[64];
    if (!GetClassName(hWnd, className, ARRAYSIZE(className))) {
        return TRUE;
    }

    if (!IsTaskbarClassName(className)) {
        return TRUE;
    }

    if (MonitorFromWindow(hWnd, MONITOR_DEFAULTTONULL) != context->monitor) {
        return TRUE;
    }

    context->result = hWnd;
    return FALSE;
}

HWND FindTaskbarWindowOnMonitor(HMONITOR monitor) {
    if (g_cachedTaskbarMonitorWnd &&
        g_cachedTaskbarMonitor == monitor &&
        IsWindow(g_cachedTaskbarMonitorWnd) &&
        MonitorFromWindow(g_cachedTaskbarMonitorWnd,
                          MONITOR_DEFAULTTONULL) == monitor &&
        IsTaskbarWindowClass(g_cachedTaskbarMonitorWnd)) {
        return g_cachedTaskbarMonitorWnd;
    }

    FindTaskbarWindowContext context{monitor, nullptr};
    EnumWindows(FindTaskbarWindowOnMonitorEnumProc,
                reinterpret_cast<LPARAM>(&context));

    if (!context.result) {
        context.result = FindWindowW(L"Shell_TrayWnd", nullptr);
    }

    g_cachedTaskbarMonitor = monitor;
    g_cachedTaskbarMonitorWnd = context.result;
    return context.result;
}

HWND FindTaskbarWindowAtPoint(POINT point) {
    HMONITOR monitor =
        MonitorFromPoint(point, MONITOR_DEFAULTTONEAREST);
    if (!monitor) {
        return nullptr;
    }

    HWND taskbarWnd = FindTaskbarWindowOnMonitor(monitor);
    RECT taskbarRect{};
    if (!taskbarWnd || !GetWindowRect(taskbarWnd, &taskbarRect) ||
        !PtInRect(&taskbarRect, point)) {
        return nullptr;
    }

    return taskbarWnd;
}

void RepositionControlCenterWindow(HWND controlCenterWnd) {
    if (g_unloading || !controlCenterWnd || !IsWindow(controlCenterWnd)) {
        return;
    }

    const int taskbarWidthSetting = g_settingTaskbarWidth.load();

    HWND taskbarWnd = FindTaskbarWindowOnMonitor(
        MonitorFromWindow(controlCenterWnd, MONITOR_DEFAULTTONEAREST));
    if (!taskbarWnd) {
        return;
    }

    RECT taskbarRect{};
    RECT controlCenterRect{};
    if (!GetWindowRect(taskbarWnd, &taskbarRect) ||
        !GetWindowRect(controlCenterWnd, &controlCenterRect)) {
        return;
    }

    const double scale = GetTaskbarWindowScale(taskbarWnd);
    if (scale <= 0) {
        return;
    }

    const double controlCenterWidth =
        static_cast<double>(controlCenterRect.right - controlCenterRect.left);

    const double windowWidthPx =
        static_cast<double>(taskbarRect.right - taskbarRect.left);
    double pillWidthPx =
        taskbarWidthSetting > 0
            ? static_cast<double>(taskbarWidthSetting)
            : g_lastPillWidthPx.load();
    if (pillWidthPx <= 0) {
        return;
    }
    if (pillWidthPx > windowWidthPx) {
        pillWidthPx = windowWidthPx;
    }

    const double barRightPx = static_cast<double>(taskbarRect.left) +
                              (windowWidthPx + pillWidthPx) / 2.0;
    const long targetRightPx =
        std::lround(barRightPx + std::lround(kControlCenterRightInsetDip *
                                             scale));

    // Publish the target position for the process which hosts the panel, which
    // applies it while the window is being moved. This way, the panel is in the
    // right place as soon as it appears instead of jumping there later on.
    SetPropW(controlCenterWnd, kControlCenterTargetRightProp,
             (HANDLE)(ULONG_PTR)targetRightPx);
    SetPropW(controlCenterWnd, kControlCenterPillWidthProp,
             (HANDLE)(ULONG_PTR)std::lround(pillWidthPx));

    if (!IsControlCenterWindowVisible(controlCenterWnd) ||
        controlCenterWidth <= 0) {
        return;
    }

    const long newLeft = std::lround(targetRightPx - controlCenterWidth);

    if (controlCenterRect.left == newLeft) {
        return;
    }

    SetWindowPos(controlCenterWnd, nullptr, newLeft, controlCenterRect.top, 0,
                 0, SWP_NOSIZE | SWP_NOZORDER | SWP_NOACTIVATE |
                        SWP_ASYNCWINDOWPOS);
}

BOOL CALLBACK RepositionControlCenterEnumProc(HWND hWnd, LPARAM) {
    WCHAR className[64];
    if (GetClassName(hWnd, className, ARRAYSIZE(className)) &&
        IsControlCenterClassName(className)) {
        RepositionControlCenterWindow(hWnd);
    }

    return TRUE;
}

bool IsControlCenterWindow(HWND hWnd) {
    if (!hWnd || !IsWindow(hWnd)) {
        return false;
    }

    WCHAR className[64];
    if (!GetClassName(hWnd, className, ARRAYSIZE(className))) {
        return false;
    }

    return IsControlCenterClassName(className);
}

void RefreshControlCenterWindow() {
    if (IsControlCenterWindow(g_controlCenterWnd.load())) {
        return;
    }

    g_controlCenterWnd.store(nullptr);

    HWND found = FindWindowW(L"ControlCenterWindow", nullptr);
    if (IsControlCenterWindow(found)) {
        g_controlCenterWnd.store(found);
    }
}

void RepositionControlCenterCached() {
    if (g_unloading) {
        return;
    }

    g_lastControlCenterFixTick = GetTickCount64();
    RefreshControlCenterWindow();

    if (HWND controlCenterWnd = g_controlCenterWnd.load()) {
        RepositionControlCenterWindow(controlCenterWnd);
    }
}

void RepositionControlCenterWindows() {
    if (g_unloading) {
        return;
    }

    g_lastControlCenterFixTick = GetTickCount64();
    RefreshControlCenterWindow();
    EnumWindows(RepositionControlCenterEnumProc, 0);
}

bool TryComputeChevronCenterX(FrameworkElement const& trayElement,
                              HWND taskbarWnd,
                              HWND islandHwnd,
                              int& outCenterX) {
    if (!trayElement || !taskbarWnd || !IsWindow(taskbarWnd)) {
        return false;
    }

    if (!islandHwnd || !IsWindow(islandHwnd)) {
        islandHwnd = FindIslandWindow(taskbarWnd);
        if (!islandHwnd || !IsWindow(islandHwnd)) {
            return false;
        }
    }

    try {
        FrameworkElement chevron = FindChildByPredicate(
            trayElement, [](FrameworkElement const& el) {
                return ClassNameEquals(winrt::get_class_name(el),
                                       L"SystemTray.ChevronIconView") &&
                       el.ActualWidth() > 0 && el.ActualHeight() > 0;
            });
        if (!chevron) {
            chevron = FindChildByPredicate(
                trayElement, [](FrameworkElement const& el) {
                    if (el.ActualWidth() <= 0 || el.ActualHeight() <= 0) {
                        return false;
                    }
                    if (ElementNameEquals(el, L"ChevronIconView")) {
                        return true;
                    }
                    if (ClassNameEquals(winrt::get_class_name(el),
                                        L"SystemTray.NormalButton")) {
                        const auto name = AutomationProperties::GetName(el);
                        const std::wstring_view text = AsWStringView(name);
                        return text == L"显示隐藏的图标" ||
                               text == L"Show hidden icons";
                    }
                    return false;
                });
        }
        if (!chevron) {
            return false;
        }

        XamlRoot xamlRoot = chevron.XamlRoot();
        if (!xamlRoot) {
            xamlRoot = trayElement.XamlRoot();
        }
        UIElement contentElement =
            xamlRoot ? xamlRoot.Content().try_as<UIElement>() : nullptr;

        double scale = 0.0;
        if (xamlRoot) {
            try {
                scale = xamlRoot.RasterizationScale();
            } catch (...) {
            }
        }
        if (scale <= 0) {
            scale = GetTaskbarWindowScale(taskbarWnd);
        }
        if (scale <= 0) {
            return false;
        }

        POINT islandOrigin{};
        if (!ClientToScreen(islandHwnd, &islandOrigin)) {
            return false;
        }

        RECT chevronRect{};
        if (!TryGetElementScreenRect(chevron, contentElement, islandOrigin,
                                     scale, chevronRect)) {
            return false;
        }

        outCenterX = (chevronRect.left + chevronRect.right) / 2;
        return true;
    } catch (...) {
        return false;
    }
}

bool TryComputeOverflowFlyoutTargetLeft(HWND overflowWnd,
                                        int overflowWidth,
                                        int& targetLeft) {
    if (overflowWidth <= 0 || !overflowWnd || !IsWindow(overflowWnd)) {
        return false;
    }

    POINT cursor{};
    const bool hasCursor = GetCursorPos(&cursor) != FALSE;
    HWND cursorTaskbar = hasCursor ? FindTaskbarWindowAtPoint(cursor) : nullptr;
    HWND taskbarWnd = cursorTaskbar;
    HMONITOR monitor = nullptr;
    if (taskbarWnd) {
        monitor = MonitorFromWindow(taskbarWnd, MONITOR_DEFAULTTONEAREST);
    } else {
        monitor = MonitorFromWindow(overflowWnd, MONITOR_DEFAULTTONEAREST);
        taskbarWnd = monitor ? FindTaskbarWindowOnMonitor(monitor) : nullptr;
    }

    bool hasAnchor = false;
    int anchorCenterX = 0;

    if (taskbarWnd) {
        const DWORD currentThreadId = GetCurrentThreadId();
        bool canQueryLive = false;
        winrt::weak_ref<FrameworkElement> weakTray;
        winrt::weak_ref<FrameworkElement> weakFrame;
        HWND islandHwnd = nullptr;
        {
            std::lock_guard<std::mutex> lock(g_appliedMutex);
            if (g_appliedTaskbarStates) {
                for (auto const& applied : *g_appliedTaskbarStates) {
                    if (applied.taskbarWnd != taskbarWnd) {
                        continue;
                    }
                    if (applied.threadId == currentThreadId) {
                        weakTray = applied.tray;
                        weakFrame = applied.frame;
                        islandHwnd = applied.islandHwnd;
                        canQueryLive = true;
                    }
                    if (applied.hasChevronCenterX) {
                        anchorCenterX = applied.chevronCenterX;
                        hasAnchor = true;
                    }
                    break;
                }
            }
        }

        if (canQueryLive) {
            FrameworkElement trayElement = nullptr;
            try {
                trayElement = weakTray.get();
                if (!trayElement) {
                    if (auto frame = weakFrame.get()) {
                        trayElement = FindTaskbarTray(frame);
                    }
                }
            } catch (...) {
            }
            int liveCenterX = 0;
            if (trayElement &&
                TryComputeChevronCenterX(trayElement, taskbarWnd, islandHwnd,
                                         liveCenterX)) {
                anchorCenterX = liveCenterX;
                hasAnchor = true;
                std::lock_guard<std::mutex> lock(g_appliedMutex);
                if (g_appliedTaskbarStates) {
                    for (auto& applied : *g_appliedTaskbarStates) {
                        if (applied.taskbarWnd == taskbarWnd &&
                            applied.threadId == currentThreadId) {
                            applied.chevronCenterX = liveCenterX;
                            applied.hasChevronCenterX = true;
                            break;
                        }
                    }
                }
            }
        }
    }

    if (!hasAnchor) {
        if (hasCursor && cursorTaskbar) {
            anchorCenterX = cursor.x;
            hasAnchor = true;
        } else if (g_hasLastOverflowAnchorCenterX.load()) {
            anchorCenterX = g_lastOverflowAnchorCenterX.load();
            hasAnchor = true;
        } else {
            return false;
        }
    }

    g_lastOverflowAnchorCenterX.store(anchorCenterX);
    g_hasLastOverflowAnchorCenterX.store(true);

    targetLeft = anchorCenterX - overflowWidth / 2;
    if (monitor) {
        MONITORINFO monitorInfo{};
        monitorInfo.cbSize = sizeof(monitorInfo);
        if (GetMonitorInfoW(monitor, &monitorInfo)) {
            const int minLeft = monitorInfo.rcWork.left;
            const int maxLeft = std::max(
                minLeft,
                static_cast<int>(monitorInfo.rcWork.right) - overflowWidth);
            targetLeft = std::clamp(targetLeft, minLeft, maxLeft);
        }
    }

    return true;
}

void PositionTaskbarPopupWindow(HWND overflowWnd) {
    if (g_unloading || !overflowWnd || !IsWindow(overflowWnd)) {
        return;
    }

    WCHAR className[96]{};
    if (!GetClassNameW(overflowWnd, className, ARRAYSIZE(className)) ||
        !IsOverflowFlyoutClassName(className)) {
        return;
    }

    DWORD processId = 0;
    const DWORD windowThreadId =
        GetWindowThreadProcessId(overflowWnd, &processId);
    if (!windowThreadId || processId != GetCurrentProcessId()) {
        return;
    }

    const UINT swpFlags =
        SWP_NOSIZE | SWP_NOZORDER | SWP_NOACTIVATE |
        (windowThreadId != GetCurrentThreadId() ? SWP_ASYNCWINDOWPOS : 0);

    RECT overflowRect{};
    if (!GetWindowRect(overflowWnd, &overflowRect)) {
        return;
    }

    const int overflowWidth = overflowRect.right - overflowRect.left;
    if (overflowWidth <= 0) {
        return;
    }

    g_overflowFlyoutWnd.store(overflowWnd);
    int targetLeft = 0;
    if (TryComputeOverflowFlyoutTargetLeft(overflowWnd, overflowWidth,
                                           targetLeft) &&
        targetLeft != overflowRect.left) {
        SetWindowPos_Original(overflowWnd, nullptr, targetLeft,
                              overflowRect.top, 0, 0, swpFlags);
    }
}

void CALLBACK TaskbarPopupShown(HWINEVENTHOOK hook,
                                  DWORD event,
                                  HWND hWnd,
                                  LONG idObject,
                                  LONG idChild,
                                  DWORD threadId,
                                  DWORD time) {
    HookScope hookScope;
    (void)hook;
    (void)threadId;
    (void)time;

    if (g_unloading || event != EVENT_OBJECT_SHOW ||
        idObject != OBJID_WINDOW || idChild != CHILDID_SELF || !hWnd) {
        return;
    }

    if (IsControlCenterWindow(hWnd)) {
        // Fallback for builds which show Quick Settings with a separate
        // ShowWindow call instead of another hooked SetWindowPos call.
        g_controlCenterWnd.store(hWnd);
        RepositionControlCenterWindow(hWnd);
        return;
    }

    PositionTaskbarPopupWindow(hWnd);
}

void CALLBACK ControlCenterLocationChanged(HWINEVENTHOOK hook,
                                           DWORD event,
                                           HWND hWnd,
                                           LONG idObject,
                                           LONG idChild,
                                           DWORD threadId,
                                           DWORD time) {
    HookScope hookScope;
    (void)hook;
    (void)event;
    (void)threadId;
    (void)time;

    if (g_unloading || idObject != OBJID_WINDOW || idChild != 0 || !hWnd) {
        return;
    }

    if (hWnd == g_overflowFlyoutWnd.load()) {
        if (IsWindowVisible(hWnd)) {
            PositionTaskbarPopupWindow(hWnd);
        }
        return;
    }

    if (HWND known = g_controlCenterWnd.load()) {
        if (hWnd == known) {
            RepositionControlCenterWindow(hWnd);
            return;
        }
        if (IsWindow(known)) {
            return;
        }
    }

    if (IsControlCenterWindow(hWnd)) {
        g_controlCenterWnd.store(hWnd);
        RepositionControlCenterWindow(hWnd);
        return;
    }

    const ULONGLONG now = GetTickCount64();
    if (now - g_lastControlCenterFixTick.load() <= 600) {
        return;
    }
    g_lastControlCenterFixTick = now;

    RefreshControlCenterWindow();
    if (hWnd == g_controlCenterWnd.load()) {
        RepositionControlCenterWindow(hWnd);
    }
}

DWORD WINAPI ControlCenterHookThreadProc(LPVOID) {
    MSG message{};
    PeekMessageW(&message, nullptr, WM_USER, WM_USER, PM_NOREMOVE);
    g_controlCenterHookThreadId.store(GetCurrentThreadId());

    if (g_controlCenterHookStop.load()) {
        return 0;
    }

    g_controlCenterWinEventHook =
        SetWinEventHook(EVENT_OBJECT_LOCATIONCHANGE,
                        EVENT_OBJECT_LOCATIONCHANGE, nullptr,
                        ControlCenterLocationChanged, 0, 0,
                        WINEVENT_OUTOFCONTEXT);
    g_taskbarPopupShowHook =
        SetWinEventHook(EVENT_OBJECT_SHOW, EVENT_OBJECT_SHOW, nullptr,
                        TaskbarPopupShown, 0, 0, WINEVENT_OUTOFCONTEXT);
    if (!g_controlCenterWinEventHook || !g_taskbarPopupShowHook) {
        if (g_controlCenterWinEventHook) {
            UnhookWinEvent(g_controlCenterWinEventHook);
            g_controlCenterWinEventHook = nullptr;
        }
        if (g_taskbarPopupShowHook) {
            UnhookWinEvent(g_taskbarPopupShowHook);
            g_taskbarPopupShowHook = nullptr;
        }
        return 0;
    }

    while (!g_controlCenterHookStop.load() &&
           GetMessageW(&message, nullptr, 0, 0) > 0) {
        TranslateMessage(&message);
        DispatchMessageW(&message);
    }

    if (g_controlCenterWinEventHook) {
        UnhookWinEvent(g_controlCenterWinEventHook);
        g_controlCenterWinEventHook = nullptr;
    }
    if (g_taskbarPopupShowHook) {
        UnhookWinEvent(g_taskbarPopupShowHook);
        g_taskbarPopupShowHook = nullptr;
    }

    return 0;
}

void InstallControlCenterHook() {
    if (g_controlCenterHookThread) {
        return;
    }

    g_controlCenterHookStop = false;
    g_controlCenterHookThread =
        CreateThread(nullptr, 0, ControlCenterHookThreadProc, nullptr, 0,
                     nullptr);
}

void StopControlCenterHookThread() {
    if (!g_controlCenterHookThread) {
        return;
    }

    g_controlCenterHookStop = true;
    for (int i = 0; i < 100 && !g_controlCenterHookThreadId.load(); ++i) {
        Sleep(1);
    }
    const DWORD threadId = g_controlCenterHookThreadId.load();
    do {
        if (threadId) {
            PostThreadMessageW(threadId, WM_QUIT, 0, 0);
        }
    } while (WaitForSingleObject(g_controlCenterHookThread, 20) ==
             WAIT_TIMEOUT);
    CloseHandle(g_controlCenterHookThread);
    g_controlCenterHookThread = nullptr;
    g_controlCenterHookThreadId = 0;
}

void RemoveControlCenterHook() {
    StopControlCenterHookThread();
    if (HWND controlCenterWnd = g_controlCenterWnd.load();
        controlCenterWnd && IsWindow(controlCenterWnd)) {
        RemovePropW(controlCenterWnd, kControlCenterTargetRightProp);
        RemovePropW(controlCenterWnd, kControlCenterPillWidthProp);
    }
    EnumWindows(
        [](HWND hWnd, LPARAM) -> BOOL {
            if (IsControlCenterWindow(hWnd)) {
                RemovePropW(hWnd, kControlCenterTargetRightProp);
                RemovePropW(hWnd, kControlCenterPillWidthProp);
            }
            return TRUE;
        },
        0);
    g_controlCenterWnd.store(nullptr);
    g_overflowFlyoutWnd.store(nullptr);
    g_hasLastOverflowAnchorCenterX.store(false);
    g_lastPillWidthPx.store(0.0);
}

bool TryGetElementRectInContent(
    FrameworkElement const& element,
    UIElement const& contentElement,
    winrt::Windows::Foundation::Rect& resultRect) {
    if (!element || !contentElement) {
        return false;
    }

    try {
        double width = element.ActualWidth();
        double height = element.ActualHeight();
        if (width <= 0 || height <= 0) {
            return false;
        }

        resultRect =
            element.TransformToVisual(contentElement)
                .TransformBounds({0.0f, 0.0f, static_cast<float>(width),
                                  static_cast<float>(height)});
        return resultRect.Width > 0 && resultRect.Height > 0;
    } catch (...) {
    }

    return false;
}

void ScheduleRegionSyncAfterLayout();

bool TryComputeClickThroughRegionRect(FrameworkElement const& frame,
                                      FrameworkElement const& rootGrid,
                                      FrameworkElement const& trayElement,
                                      HWND taskbarWnd,
                                      HWND islandHwnd,
                                      HWND topLevelWnd,
                                      RECT& regionRect) {
    if (!frame || !rootGrid || !islandHwnd || !IsWindow(islandHwnd) ||
        !topLevelWnd || !IsWindow(topLevelWnd)) {
        return false;
    }

    UIElement contentElement = nullptr;
    try {
        if (auto xamlRoot = frame.XamlRoot()) {
            contentElement = xamlRoot.Content().try_as<UIElement>();
        }
    } catch (...) {
    }
    if (!contentElement) {
        return false;
    }

    winrt::Windows::Foundation::Rect pillDip{};
    if (!TryGetElementRectInContent(rootGrid, contentElement, pillDip)) {
        return false;
    }

    winrt::Windows::Foundation::Rect trayDip{};
    const bool trayIsInsidePill =
        trayElement && IsVisualDescendantOf(trayElement, rootGrid);
    const bool hasTrayRect =
        !trayIsInsidePill &&
        TryGetElementRectInContent(trayElement, contentElement, trayDip);

    double scale = 0.0;
    UINT dpi = GetDpiForWindow(islandHwnd);
    if (dpi) {
        scale = static_cast<double>(dpi) / 96.0;
    }
    if (scale <= 0) {
        scale = GetTaskbarScale(frame);
    }
    if (scale <= 0) {
        return false;
    }

    RECT topLevelRect{};
    if (!GetWindowRect(topLevelWnd, &topLevelRect)) {
        return false;
    }

    POINT islandOrigin{0, 0};
    if (!ClientToScreen(islandHwnd, &islandOrigin)) {
        return false;
    }

    int topLevelWidth = topLevelRect.right - topLevelRect.left;
    int topLevelHeight = topLevelRect.bottom - topLevelRect.top;

    auto toWindowRect = [&](winrt::Windows::Foundation::Rect const& dip) {
        int left =
            (islandOrigin.x - topLevelRect.left) +
            static_cast<int>(std::lround(dip.X * scale));
        int top = (islandOrigin.y - topLevelRect.top) +
                  static_cast<int>(std::lround(dip.Y * scale));
        int right = left + static_cast<int>(std::lround(dip.Width * scale));
        int bottom = top + static_cast<int>(std::lround(dip.Height * scale));
        RECT rect{std::max(0, std::min(left, topLevelWidth)),
                  std::max(0, std::min(top, topLevelHeight)),
                  std::max(0, std::min(right, topLevelWidth)),
                  std::max(0, std::min(bottom, topLevelHeight))};
        return rect;
    };

    regionRect = toWindowRect(pillDip);

    if (hasTrayRect) {
        RECT trayRect = toWindowRect(trayDip);
        UnionRect(&regionRect, &regionRect, &trayRect);
    }

    // A fixed width describes the complete floating bar. Do not derive its
    // horizontal click-through bounds from RootGrid.ActualWidth: Explorer can
    // briefly arrange (or permanently constrain) that element to its natural
    // content width after the mod has applied the configured width. Using that
    // smaller rectangle here feeds back into SetWindowRgn and clips away the
    // right half of the bar, including the tray and both right corners.
    const int configuredWidthPx = g_settingTaskbarWidth.load();
    if (configuredWidthPx > 0 && taskbarWnd && IsWindow(taskbarWnd)) {
        RECT taskbarRect{};
        if (GetWindowRect(taskbarWnd, &taskbarRect)) {
            const int taskbarWidth = taskbarRect.right - taskbarRect.left;
            if (taskbarWidth > 0) {
                const int pillWidth = std::min(configuredWidthPx, taskbarWidth);
                const int pillLeftScreen =
                    taskbarRect.left + (taskbarWidth - pillWidth) / 2;
                const int pillLeftRelative =
                    static_cast<int>(pillLeftScreen - topLevelRect.left);
                const int pillLeft = std::clamp(
                    pillLeftRelative, 0, topLevelWidth);
                const int pillRight = std::clamp(
                    pillLeft + pillWidth, 0, topLevelWidth);
                if (pillRight > pillLeft) {
                    regionRect.left = pillLeft;
                    regionRect.right = pillRight;
                }
            }
        }
    }

    return regionRect.right > regionRect.left &&
           regionRect.bottom > regionRect.top;
}

void UpdateTaskbarClickThroughRegion(
    FrameworkElement const& frame,
    FrameworkElement const& rootGrid,
    FrameworkElement const& trayElement,
    HWND taskbarWnd,
    HWND& recordedTaskbarWnd,
    HWND& recordedIslandHwnd,
    HWND& recordedTopLevelWnd,
    RECT& recordedAppliedRegion,
    RECT& recordedDesiredRegion,
    bool& recordedHasAppliedRegion) {
    if (g_unloading || !taskbarWnd || !IsWindow(taskbarWnd) || !frame) {
        return;
    }

    if (recordedTaskbarWnd != taskbarWnd) {
        recordedTaskbarWnd = taskbarWnd;
        recordedIslandHwnd = nullptr;
        recordedTopLevelWnd = nullptr;
        recordedHasAppliedRegion = false;
        recordedDesiredRegion = {};
    }

    HWND islandHwnd = recordedIslandHwnd;
    if (!islandHwnd || !IsWindow(islandHwnd)) {
        islandHwnd = FindIslandWindow(taskbarWnd);
        if (!islandHwnd) {
            if (!g_loggedMissingIsland.exchange(true)) {
                Wh_Log(L"Taskbar XAML island window not found");
            }
            return;
        }
        recordedIslandHwnd = islandHwnd;
    }

    g_loggedMissingIsland = false;

    HWND topLevelWnd = GetAncestor(islandHwnd, GA_ROOT);
    if (!topLevelWnd) {
        return;
    }

    RECT regionRect{};
    if (!TryComputeClickThroughRegionRect(frame, rootGrid, trayElement,
                                          taskbarWnd, islandHwnd, topLevelWnd,
                                          regionRect)) {
        return;
    }

    RECT currentRegionBox{};
    bool hasRegion = GetWindowRgnBox(topLevelWnd, &currentRegionBox) != ERROR;
    bool regionIsOurs =
        hasRegion && recordedHasAppliedRegion &&
        EqualRect(&currentRegionBox, &recordedAppliedRegion);

    if (hasRegion && !regionIsOurs) {
        RECT topLevelRect{};
        if (!GetWindowRect(topLevelWnd, &topLevelRect)) {
            return;
        }
        RECT fullRegionBox{0, 0, topLevelRect.right - topLevelRect.left,
                           topLevelRect.bottom - topLevelRect.top};
        if (!EqualRect(&currentRegionBox, &fullRegionBox)) {
            if (!g_loggedRegionBusy.exchange(true)) {
                Wh_Log(L"Taskbar window region is owned by Explorer");
            }
            return;
        }
    }

    if (regionIsOurs && EqualRect(&recordedDesiredRegion, &regionRect)) {
        return;
    }

    const int cornerDiameter = std::max(
        0, 2 * g_settingCornerRadius.load());
    HRGN region =
        cornerDiameter > 0
            ? CreateRoundRectRgn(regionRect.left, regionRect.top,
                                 regionRect.right + 1,
                                 regionRect.bottom + 1, cornerDiameter,
                                 cornerDiameter)
            : CreateRectRgn(regionRect.left, regionRect.top,
                            regionRect.right, regionRect.bottom);
    if (!region) {
        return;
    }

    if (SetWindowRgn(topLevelWnd, region, TRUE)) {
        recordedTopLevelWnd = topLevelWnd;
        recordedDesiredRegion = regionRect;
        RECT actualRegionBox{};
        if (GetWindowRgnBox(topLevelWnd, &actualRegionBox) != ERROR) {
            recordedAppliedRegion = actualRegionBox;
        } else {
            recordedAppliedRegion = regionRect;
        }
        recordedHasAppliedRegion = true;
    } else {
        DeleteObject(region);
    }
}

void UpdateTaskbarClickThroughRegion(
    FrameworkElement const& rootGrid,
    FrameworkElement const& trayElement,
    AppliedTaskbarState& record,
    HWND taskbarWnd) {
    UpdateTaskbarClickThroughRegion(
        record.frame.get(), rootGrid, trayElement, taskbarWnd,
        record.taskbarWnd, record.islandHwnd, record.topLevelWnd,
        record.appliedRegion, record.desiredRegion, record.hasAppliedRegion);
}

thread_local bool g_regionRefreshInProgress = false;

void RefreshTrayIconHoverShapes(FrameworkElement const& trayDescendant);

void RefreshClickThroughRegionForFrame(FrameworkElement const& targetFrame) {
    if (g_unloading || !targetFrame || g_regionRefreshInProgress) {
        return;
    }

    struct RegionRefreshScope {
        bool& flag;
        ~RegionRefreshScope() {
            flag = false;
        }
    };
    g_regionRefreshInProgress = true;
    RegionRefreshScope scope{g_regionRefreshInProgress};

    struct RegionRefreshTarget {
        winrt::weak_ref<Grid> rootGrid;
        winrt::weak_ref<FrameworkElement> tray;
        bool trayArranged = false;
        HWND taskbarWnd = nullptr;
        HWND islandHwnd = nullptr;
        HWND topLevelWnd = nullptr;
        RECT appliedRegion{};
        RECT desiredRegion{};
        bool hasAppliedRegion = false;
        int chevronCenterX = 0;
        bool hasChevronCenterX = false;
        bool found = false;
    };

    const DWORD threadId = GetCurrentThreadId();
    RegionRefreshTarget target{};
    {
        std::lock_guard<std::mutex> lock(g_appliedMutex);
        if (!g_appliedTaskbarStates) {
            return;
        }
        for (auto const& applied : *g_appliedTaskbarStates) {
            if (applied.threadId != threadId) {
                continue;
            }
            if (applied.frame.get() == targetFrame) {
                target.rootGrid = applied.rootGrid;
                target.tray = applied.tray;
                target.trayArranged = applied.trayArranged;
                target.taskbarWnd = applied.taskbarWnd;
                target.islandHwnd = applied.islandHwnd;
                target.topLevelWnd = applied.topLevelWnd;
                target.appliedRegion = applied.appliedRegion;
                target.desiredRegion = applied.desiredRegion;
                target.hasAppliedRegion = applied.hasAppliedRegion;
                target.found = true;
                break;
            }
        }
    }

    if (!target.found) {
        return;
    }

    Grid rootGrid = target.rootGrid.get();
    if (!rootGrid) {
        return;
    }

    HWND taskbarWnd = target.taskbarWnd;
    if (!taskbarWnd || !IsWindow(taskbarWnd)) {
        taskbarWnd = FindTaskbarWindowForFrame(targetFrame);
    }
    if (!taskbarWnd || !IsWindow(taskbarWnd)) {
        return;
    }

    FrameworkElement trayElement = target.tray.get();
    if (!trayElement) {
        trayElement = FindTaskbarTray(targetFrame);
    }

    try {
        const int taskbarWidthSetting = g_settingTaskbarWidth.load();
        double scale = GetEffectiveScale(targetFrame, taskbarWnd);

        if (trayElement && target.trayArranged && scale > 0) {
            const bool trayInsideFrame =
                IsVisualDescendantOf(trayElement, targetFrame);
            const bool trayIsSibling =
                !trayInsideFrame && IsVisualSiblingOf(trayElement, targetFrame);
            if (trayIsSibling) {
                double gapDip = GetTrayGapDip(taskbarWidthSetting, targetFrame,
                                              trayElement, taskbarWnd, scale);
                Thickness trayMargin = trayElement.Margin();
                if (std::abs(trayMargin.Left) > 0.05 ||
                    std::abs(trayMargin.Right - gapDip) > 0.05) {
                    trayMargin.Left = 0;
                    trayMargin.Right = gapDip;
                    trayElement.Margin(trayMargin);
                }
            } else if (trayInsideFrame) {
                Thickness trayMargin = trayElement.Margin();
                if (std::abs(trayMargin.Left) > 0.05 ||
                    std::abs(trayMargin.Right) > 0.05) {
                    trayMargin.Left = 0;
                    trayMargin.Right = 0;
                    trayElement.Margin(trayMargin);
                }

                if (taskbarWidthSetting > 0) {
                    const double expectedWidth = GetTaskbarWidthDip(
                        taskbarWidthSetting, targetFrame, taskbarWnd, scale);
                    bool drifted =
                        expectedWidth > 0 &&
                        rootGrid.ActualWidth() < expectedWidth - 2.0;
                    if (!drifted) {
                        if (auto xamlRoot = targetFrame.XamlRoot()) {
                            if (auto contentElement =
                                    xamlRoot.Content().try_as<UIElement>()) {
                                winrt::Windows::Foundation::Rect pillDip{};
                                winrt::Windows::Foundation::Rect trayDip{};
                                if (TryGetElementRectInContent(
                                        rootGrid, contentElement, pillDip) &&
                                    TryGetElementRectInContent(
                                        trayElement, contentElement, trayDip)) {
                                    if ((pillDip.X + pillDip.Width) -
                                            (trayDip.X + trayDip.Width) >
                                        8.0) {
                                        drifted = true;
                                    }
                                }
                            }
                        }
                    }
                    if (drifted && expectedWidth > 0) {
                        targetFrame.MinWidth(expectedWidth);
                        targetFrame.MaxWidth(expectedWidth);
                        targetFrame.HorizontalAlignment(
                            HorizontalAlignment::Center);
                        rootGrid.MinWidth(expectedWidth);
                        rootGrid.MaxWidth(expectedWidth);
                        rootGrid.Width(expectedWidth);
                        rootGrid.HorizontalAlignment(
                            HorizontalAlignment::Center);
                        targetFrame.InvalidateMeasure();
                        targetFrame.InvalidateArrange();
                        ScheduleTaskbarLayoutCalibration();
                    }
                }
            }
        }

        if (taskbarWidthSetting == 0 && scale > 0) {
            double pillWidthPx = rootGrid.ActualWidth() * scale;
            if (pillWidthPx > 0) {
                g_lastPillWidthPx.store(pillWidthPx);
            }
        }
    } catch (...) {
    }

    UpdateTaskbarClickThroughRegion(
        targetFrame, rootGrid, trayElement, taskbarWnd, target.taskbarWnd,
        target.islandHwnd, target.topLevelWnd, target.appliedRegion,
        target.desiredRegion, target.hasAppliedRegion);

    if (trayElement) {
        int chevronX = 0;
        if (TryComputeChevronCenterX(trayElement, taskbarWnd,
                                     target.islandHwnd, chevronX)) {
            target.chevronCenterX = chevronX;
            target.hasChevronCenterX = true;
        }
    }

    {
        std::lock_guard<std::mutex> lock(g_appliedMutex);
        if (!g_appliedTaskbarStates) {
            return;
        }
        for (auto& applied : *g_appliedTaskbarStates) {
            if (applied.threadId != threadId) {
                continue;
            }
            if (applied.frame.get() == targetFrame) {
                applied.taskbarWnd = target.taskbarWnd;
                applied.islandHwnd = target.islandHwnd;
                applied.topLevelWnd = target.topLevelWnd;
                applied.appliedRegion = target.appliedRegion;
                applied.desiredRegion = target.desiredRegion;
                applied.hasAppliedRegion = target.hasAppliedRegion;
                if (target.hasAppliedRegion) {
                    applied.regionRetries = 0;
                }
                if (target.hasChevronCenterX) {
                    applied.chevronCenterX = target.chevronCenterX;
                    applied.hasChevronCenterX = true;
                }
                break;
            }
        }
    }

    if (trayElement) {
        RefreshTrayIconHoverShapes(trayElement);
    }
}

void RefreshClickThroughRegionsOnCurrentThread(PVOID) {
    if (g_unloading) {
        return;
    }

    const DWORD threadId = GetCurrentThreadId();
    std::vector<winrt::weak_ref<FrameworkElement>> frames;
    {
        std::lock_guard<std::mutex> lock(g_appliedMutex);
        if (!g_appliedTaskbarStates) {
            return;
        }
        for (auto const& applied : *g_appliedTaskbarStates) {
            if (applied.threadId == threadId) {
                frames.push_back(applied.frame);
            }
        }
    }

    for (auto const& weakFrame : frames) {
        if (auto frame = weakFrame.get()) {
            RefreshClickThroughRegionForFrame(frame);
        }
    }
}

void RemoveClickThroughRegion(AppliedTaskbarState const& record) {
    if (!record.hasAppliedRegion || !record.topLevelWnd ||
        !IsWindow(record.topLevelWnd)) {
        return;
    }

    RECT currentRegionBox{};
    if (GetWindowRgnBox(record.topLevelWnd, &currentRegionBox) == ERROR ||
        !EqualRect(&currentRegionBox, &record.appliedRegion)) {
        return;
    }

    SetWindowRgn(record.topLevelWnd, nullptr, TRUE);
}

void RestoreGradientOverlayFill(AppliedTaskbarState const& record) {
    if (!record.gradientOverlayApplied) {
        return;
    }

    if (auto overlay = record.gradientOverlay.get()) {
        try {
            overlay.Fill(record.gradientOverlayOriginalFill);
        } catch (...) {
        }
    }
}

void DetachAppliedTaskbarCallbacks(AppliedTaskbarState& record) {
    RestoreGradientOverlayFill(record);
    record.gradientOverlayOriginalFill = nullptr;
    record.gradientOverlayApplied = false;
    record.cachedFrostedBrush = nullptr;
    record.hasCachedFrostedBrush = false;

    RestoreTaskButtonNameCallbacks(record.savedTaskButtonNameCallbacks);
    RestoreMultiWindowHighlights(record.savedMultiWindowHighlights);
    RestoreVerticalLayouts(record.savedVerticalLayouts);
    RestoreHoverShapes(record.savedHoverShapes);
    RestoreFocusVisuals(record.savedFocusVisuals);
    record.taskButtonRepeaterRevoker.revoke();
    record.rootGridSizeChangedRevoker.revoke();
    record.traySizeChangedRevoker.revoke();
    record.taskButtonRepeater = {};
    record.savedTaskButtonNameCallbacks.clear();
    record.savedMultiWindowHighlights.clear();
    record.savedVerticalLayouts.clear();
    record.savedHoverShapes.clear();
    record.savedFocusVisuals.clear();
}

void RestoreRootGridWidthProperties(
    Grid const& rootGrid,
    AppliedTaskbarState const& record) {
    if (record.rootGridWidthSaved) {
        if (record.rootGridMinWidthHadLocalValue) {
            rootGrid.MinWidth(record.savedRootGridMinWidth);
        } else {
            rootGrid.ClearValue(FrameworkElement::MinWidthProperty());
        }
        if (record.rootGridMaxWidthHadLocalValue) {
            rootGrid.MaxWidth(record.savedRootGridMaxWidth);
        } else {
            rootGrid.ClearValue(FrameworkElement::MaxWidthProperty());
        }
        if (record.rootGridWidthHadLocalValue) {
            rootGrid.Width(record.savedRootGridWidth);
        } else {
            rootGrid.ClearValue(FrameworkElement::WidthProperty());
        }
        if (record.rootGridAlignmentHadLocalValue) {
            rootGrid.HorizontalAlignment(record.savedRootGridAlignment);
        } else {
            rootGrid.ClearValue(
                FrameworkElement::HorizontalAlignmentProperty());
        }
        return;
    }

    rootGrid.ClearValue(FrameworkElement::MinWidthProperty());
    rootGrid.ClearValue(FrameworkElement::MaxWidthProperty());
    rootGrid.ClearValue(FrameworkElement::WidthProperty());
    rootGrid.ClearValue(FrameworkElement::HorizontalAlignmentProperty());
}

bool RestoreFrame(AppliedTaskbarState& record) {
    bool restored = true;
    RemoveClickThroughRegion(record);

    auto frame = record.frame.get();
    if (frame) {
        try {
            frame.MinWidth(record.savedFrameMinWidth);
            frame.MaxWidth(record.savedFrameMaxWidth);
            frame.HorizontalAlignment(record.savedFrameAlignment);
            frame.VerticalAlignment(record.savedFrameVerticalAlignment);
            if (record.frameHeightSet) {
                frame.MaxHeight(record.savedFrameMaxHeight);
                frame.Height(record.savedFrameHeight);
            }
            if (record.frameMarginSet) {
                frame.Margin(record.savedFrameMargin);
            }
        } catch (...) {
            restored = false;
        }

        for (auto const& saved : record.savedAncestorHeights) {
            if (auto ancestor = saved.element.get()) {
                try {
                    if (saved.heightLocalStateSaved &&
                        !saved.heightHadLocalValue) {
                        ancestor.ClearValue(
                            FrameworkElement::HeightProperty());
                    } else if (saved.heightHadLocalValue) {
                        ancestor.Height(saved.originalHeight);
                    }
                    if (saved.alignToBottom) {
                        if (saved.alignmentLocalStateSaved) {
                            if (saved.alignmentHadLocalValue) {
                                ancestor.VerticalAlignment(
                                    saved.originalAlignment);
                            } else {
                                ancestor.ClearValue(
                                    FrameworkElement::
                                        VerticalAlignmentProperty());
                            }
                        }
                    }
                } catch (...) {
                }
            }
        }

        if (auto tray = record.tray.get()) {
            try {
                tray.Margin(record.savedTrayMargin);
                tray.Height(record.savedTrayHeight);
                tray.VerticalAlignment(record.savedTrayVerticalAlignment);
            } catch (...) {
            }
        }

        Grid rootGrid = record.rootGrid.get();
        if (!rootGrid) {
            rootGrid = FindRootGrid(frame);
        }
        if (rootGrid) {
            try {
                RestoreRootGridWidthProperties(rootGrid, record);
                rootGrid.ClearValue(Grid::CornerRadiusProperty());
                rootGrid.ClearValue(Panel::BackgroundProperty());
                rootGrid.ClearValue(FrameworkElement::MarginProperty());
                rootGrid.ClearValue(FrameworkElement::HeightProperty());
                rootGrid.ClearValue(
                    FrameworkElement::VerticalAlignmentProperty());
            } catch (...) {
            }
        }
    }

    if (Grid rootGrid = record.rootGrid.get()) {
        std::vector<FrameworkElement> backgroundRects;
        CollectBackgroundRects(rootGrid, backgroundRects);
        for (auto const& element : backgroundRects) {
            try {
                element.ClearValue(UIElement::VisibilityProperty());
            } catch (...) {
            }
        }
    }

    DetachAppliedTaskbarCallbacks(record);
    return restored;
}

thread_local bool g_applyInProgress = false;
thread_local int g_measureOverrideDepth = 0;

bool ApplyToFrame(FrameworkElement const& frame, HWND knownTaskbarWnd = nullptr) {
    if (g_unloading || !frame || g_applyInProgress) {
        return false;
    }

    struct ApplyScope {
        bool& flag;
        ~ApplyScope() {
            flag = false;
        }
    };
    g_applyInProgress = true;
    ApplyScope applyScope{g_applyInProgress};

    const int taskbarWidthSetting = g_settingTaskbarWidth.load();
    const int taskbarAreaHeightSetting = g_settingTaskbarAreaHeight.load();
    const int floatMarginSetting = g_settingFloatMargin.load();
    const int cornerRadiusSetting = g_settingCornerRadius.load();
    const int hoverCornerRadiusSetting =
        g_settingHoverCornerRadius.load();
    const unsigned settingsVersion = g_settingsVersion.load();

    Grid rootGrid = FindRootGrid(frame);
    if (!rootGrid) {
        if (!g_loggedMissingRootGrid.exchange(true)) {
            Wh_Log(L"RootGrid not found, will retry on the next layout");
        }
        return false;
    }

    g_loggedMissingRootGrid = false;

    HWND taskbarWnd = knownTaskbarWnd;
    if (!taskbarWnd || !IsWindow(taskbarWnd)) {
        taskbarWnd = FindTaskbarWindowForFrame(frame);
    }

    std::vector<FrameworkElement> backgroundRects;
    CollectBackgroundRects(rootGrid, backgroundRects);

    if (backgroundRects.empty()) {
        if (!g_loggedMissingRects.exchange(true)) {
            Wh_Log(L"Background rectangles not found");
        }
    } else {
        g_loggedMissingRects = false;
    }

    if (g_systemTaskbarContentHeightDip.load() <= 0) {
        double contentHeight = 0.0;
        try {
            contentHeight = frame.ActualHeight();
        } catch (...) {
        }
        if (!(contentHeight > 0) || contentHeight > 60.0) {
            contentHeight = 48.0;
        }
        g_systemTaskbarContentHeightDip = contentHeight;
    }
    if (taskbarAreaHeightSetting > 0) {
        EnsureTaskbarWindowHeight(taskbarWnd, taskbarAreaHeightSetting);
    }
    double scale = GetEffectiveScale(frame, taskbarWnd);
    auto toDip = [scale](int pixels) {
        return static_cast<double>(pixels) / scale;
    };

    FrameworkElement trayElement = FindTaskbarTray(frame);
    if (!trayElement && !g_loggedMissingTray.exchange(true)) {
        Wh_Log(L"System tray frame not found next to the taskbar frame");
    }
    if (trayElement) {
        g_loggedMissingTray = false;
    }

    AppliedTaskbarState record{};
    bool hasRecord = false;
    std::vector<AppliedTaskbarState> expiredRecords;
    {
        std::lock_guard<std::mutex> lock(g_appliedMutex);
        if (!g_appliedTaskbarStates) {
            return false;
        }
        auto& appliedStates = *g_appliedTaskbarStates;
        for (auto it = appliedStates.begin(); it != appliedStates.end();) {
            auto appliedFrame = it->frame.get();
            if (!appliedFrame) {
                expiredRecords.push_back(std::move(*it));
                it = appliedStates.erase(it);
            } else if (appliedFrame == frame) {
                record = std::move(*it);
                hasRecord = true;
                it = appliedStates.erase(it);
            } else {
                ++it;
            }
        }
    }

    for (auto& expired : expiredRecords) {
        RestoreFrame(expired);
    }

    if (hasRecord && record.taskbarWnd && record.taskbarWnd != taskbarWnd) {
        RemoveClickThroughRegion(record);
        record.islandHwnd = nullptr;
        record.topLevelWnd = nullptr;
        record.hasAppliedRegion = false;
    }

    record.threadId = GetCurrentThreadId();
    record.taskbarWnd = taskbarWnd;
    try {
        record.frame = winrt::make_weak(frame);
        record.rootGrid = winrt::make_weak(rootGrid);
    } catch (winrt::hresult_error const& ex) {
        Wh_Log(L"Failed to create frame weak references: %08X",
               static_cast<unsigned int>(ex.code()));
        return false;
    }

    record.savedHoverShapes.erase(
        std::remove_if(record.savedHoverShapes.begin(),
                       record.savedHoverShapes.end(),
                       [](SavedHoverShape const& saved) {
                           return !saved.element.get();
                       }),
        record.savedHoverShapes.end());
    record.savedVerticalLayouts.erase(
        std::remove_if(record.savedVerticalLayouts.begin(),
                       record.savedVerticalLayouts.end(),
                       [](SavedVerticalLayout const& saved) {
                           return !saved.element.get();
                       }),
        record.savedVerticalLayouts.end());
    record.savedMultiWindowHighlights.erase(
        std::remove_if(record.savedMultiWindowHighlights.begin(),
                       record.savedMultiWindowHighlights.end(),
                       [](SavedMultiWindowHighlight const& saved) {
                           return !saved.element.get();
                       }),
        record.savedMultiWindowHighlights.end());
    record.savedTaskButtonNameCallbacks.erase(
        std::remove_if(record.savedTaskButtonNameCallbacks.begin(),
                       record.savedTaskButtonNameCallbacks.end(),
                       [](SavedTaskButtonNameCallback const& saved) {
                           return !saved.button.get();
                       }),
        record.savedTaskButtonNameCallbacks.end());
    record.savedFocusVisuals.erase(
        std::remove_if(record.savedFocusVisuals.begin(),
                       record.savedFocusVisuals.end(),
                       [](SavedFocusVisual const& saved) {
                           return !saved.element.get();
                       }),
        record.savedFocusVisuals.end());

    RestoreMultiWindowHighlights(record.savedMultiWindowHighlights);
    record.savedMultiWindowHighlights.clear();
    AttachTaskButtonRepeaterHook(record, frame);
    HideMultiWindowVisualsRecursive(rootGrid, record);

    if (!hasRecord) {
        try {
            record.savedFrameMinWidth = frame.MinWidth();
            record.savedFrameMaxWidth = frame.MaxWidth();
            record.savedFrameMaxHeight = frame.MaxHeight();
            record.savedFrameAlignment = frame.HorizontalAlignment();
            record.savedFrameHeight = frame.Height();
            record.savedFrameVerticalAlignment = frame.VerticalAlignment();
            record.savedFrameMargin = frame.Margin();
        } catch (...) {
        }

        try {
            auto unsetValue = DependencyProperty::UnsetValue();
            record.rootGridMinWidthHadLocalValue =
                rootGrid.ReadLocalValue(FrameworkElement::MinWidthProperty()) !=
                unsetValue;
            record.rootGridMaxWidthHadLocalValue =
                rootGrid.ReadLocalValue(FrameworkElement::MaxWidthProperty()) !=
                unsetValue;
            record.rootGridWidthHadLocalValue =
                rootGrid.ReadLocalValue(FrameworkElement::WidthProperty()) !=
                unsetValue;
            record.rootGridAlignmentHadLocalValue =
                rootGrid.ReadLocalValue(
                    FrameworkElement::HorizontalAlignmentProperty()) !=
                unsetValue;
            if (record.rootGridMinWidthHadLocalValue) {
                record.savedRootGridMinWidth = rootGrid.MinWidth();
            }
            if (record.rootGridMaxWidthHadLocalValue) {
                record.savedRootGridMaxWidth = rootGrid.MaxWidth();
            }
            if (record.rootGridWidthHadLocalValue) {
                record.savedRootGridWidth = rootGrid.Width();
            }
            if (record.rootGridAlignmentHadLocalValue) {
                record.savedRootGridAlignment =
                    rootGrid.HorizontalAlignment();
            }
            record.rootGridWidthSaved = true;
        } catch (...) {
        }
    }

    double appliedFrameHeightDip = 0.0;

    try {
        if (taskbarWidthSetting > 0) {
            double pillWidth = GetTaskbarWidthDip(taskbarWidthSetting, frame,
                                                  taskbarWnd, scale);
            frame.MinWidth(pillWidth);
            frame.MaxWidth(pillWidth);
            frame.HorizontalAlignment(HorizontalAlignment::Center);
            rootGrid.MinWidth(pillWidth);
            rootGrid.MaxWidth(pillWidth);
            rootGrid.Width(pillWidth);
            rootGrid.HorizontalAlignment(HorizontalAlignment::Center);
        } else {
            frame.MinWidth(record.savedFrameMinWidth);
            frame.MaxWidth(record.savedFrameMaxWidth);
            RestoreRootGridWidthProperties(rootGrid, record);
        }

        frame.HorizontalAlignment(HorizontalAlignment::Center);

        if (taskbarAreaHeightSetting > 0) {
            frame.VerticalAlignment(VerticalAlignment::Bottom);
            frame.MaxHeight(std::numeric_limits<double>::infinity());
            appliedFrameHeightDip =
                GetFrameHeightDip(taskbarAreaHeightSetting, scale);
            if (appliedFrameHeightDip > 0) {
                frame.Height(appliedFrameHeightDip);
                record.frameHeightSet = true;
            }
        } else {
            frame.VerticalAlignment(record.savedFrameVerticalAlignment);
            if (record.frameHeightSet) {
                frame.MaxHeight(record.savedFrameMaxHeight);
                frame.Height(record.savedFrameHeight);
                record.frameHeightSet = false;
            }
            if (!record.savedAncestorHeights.empty()) {
                for (auto const& saved : record.savedAncestorHeights) {
                    if (auto ancestor = saved.element.get()) {
                        try {
                            if (saved.heightLocalStateSaved &&
                                !saved.heightHadLocalValue) {
                                ancestor.ClearValue(
                                    FrameworkElement::HeightProperty());
                            } else if (saved.heightHadLocalValue) {
                                ancestor.Height(saved.originalHeight);
                            }
                            if (saved.alignToBottom &&
                                saved.alignmentLocalStateSaved) {
                                if (saved.alignmentHadLocalValue) {
                                    ancestor.VerticalAlignment(
                                        saved.originalAlignment);
                                } else {
                                    ancestor.ClearValue(
                                        FrameworkElement::
                                            VerticalAlignmentProperty());
                                }
                            }
                        } catch (...) {
                        }
                    }
                }
                record.savedAncestorHeights.clear();
            }
        }

        frame.Margin(Thickness{0, 0, 0, 0});
        record.frameMarginSet = true;
    } catch (winrt::hresult_error const& ex) {
        Wh_Log(L"Failed to apply frame properties: %08X %s",
               static_cast<unsigned int>(ex.code()), ex.message().c_str());
        RestoreFrame(record);
        return false;
    }

    if (record.frameHeightSet && appliedFrameHeightDip > 0) {
        SetAncestorHeightsForFrame(frame, appliedFrameHeightDip, record);
    }

    double areaHeight = GetTaskbarAreaHeightDip(taskbarAreaHeightSetting, frame,
                                                taskbarWnd, scale);
    double floatMargin = GetFloatMarginDip(floatMarginSetting, scale);
    double barHeight = GetBarHeightDip(areaHeight, floatMargin);

    if (areaHeight <= 0 && !g_loggedStripUnknown.exchange(true)) {
        Wh_Log(L"Taskbar strip height not available yet");
    }
    if (areaHeight > 0) {
        g_loggedStripUnknown = false;
    }

    try {
        double cornerRadius = toDip(cornerRadiusSetting);
        rootGrid.CornerRadius(
            CornerRadius{cornerRadius, cornerRadius, cornerRadius,
                         cornerRadius});

        if (areaHeight > 0) {
            rootGrid.Height(barHeight);
            rootGrid.VerticalAlignment(VerticalAlignment::Bottom);
            rootGrid.Margin(Thickness{0, 0, 0, floatMargin});
        } else {
            rootGrid.ClearValue(FrameworkElement::HeightProperty());
            rootGrid.ClearValue(FrameworkElement::VerticalAlignmentProperty());
            rootGrid.Margin(Thickness{0, 0, 0, 0});
        }
    } catch (winrt::hresult_error const& ex) {
        Wh_Log(L"Failed to apply grid properties: %08X %s",
               static_cast<unsigned int>(ex.code()), ex.message().c_str());
        RestoreFrame(record);
        return false;
    }

    if (trayElement) {
        if (!record.traySaved) {
            try {
                record.savedTrayMargin = trayElement.Margin();
                record.savedTrayHeight = trayElement.Height();
                record.savedTrayVerticalAlignment =
                    trayElement.VerticalAlignment();
                record.traySaved = true;
            } catch (...) {
            }
        }

        const bool trayInsideFrame =
            IsVisualDescendantOf(trayElement, frame);
        const bool trayIsSibling =
            !trayInsideFrame && IsVisualSiblingOf(trayElement, frame);
        double gapDip =
            trayIsSibling
                ? GetTrayGapDip(taskbarWidthSetting, frame, trayElement,
                                taskbarWnd, scale)
                : 0.0;

        try {
            if (areaHeight > 0) {
                // Lock the tray row itself, not only its inner controls.
                // Explorer can reset its height, alignment, or margin without
                // a frame event, which moves the whole panel asynchronously.
                SaveAndApplyVerticalLayout(record.savedVerticalLayouts,
                                           trayElement, barHeight,
                                           VerticalAlignment::Top);
                if (trayIsSibling) {
                    Thickness trayMargin = trayElement.Margin();
                    if (std::abs(trayMargin.Left) > 0.05 ||
                        std::abs(trayMargin.Right - gapDip) > 0.05) {
                        trayMargin.Left = 0;
                        trayMargin.Right = gapDip;
                        trayElement.Margin(trayMargin);
                    }
                } else if (trayInsideFrame) {
                    Thickness trayMargin = trayElement.Margin();
                    if (std::abs(trayMargin.Left) > 0.05 ||
                        std::abs(trayMargin.Right) > 0.05) {
                        trayMargin.Left = 0;
                        trayMargin.Right = 0;
                        trayElement.Margin(trayMargin);
                    }
                }
            } else {
                trayElement.Height(record.savedTrayHeight);
                trayElement.VerticalAlignment(
                    record.savedTrayVerticalAlignment);
                if (trayIsSibling) {
                    trayElement.Margin(Thickness{0, 0, gapDip, 0});
                } else if (trayInsideFrame) {
                    Thickness trayMargin = trayElement.Margin();
                    if (std::abs(trayMargin.Left) > 0.05 ||
                        std::abs(trayMargin.Right) > 0.05) {
                        trayMargin.Left = 0;
                        trayMargin.Right = 0;
                        trayElement.Margin(trayMargin);
                    }
                }
            }
            record.trayArranged = true;
        } catch (winrt::hresult_error const& ex) {
            Wh_Log(L"Failed to apply tray properties: %08X",
                   static_cast<unsigned int>(ex.code()));
        }
    }

    if (areaHeight > 0) {
        ApplyCenteredTaskbarContent(record, frame, trayElement, barHeight);
    }

    const bool shouldCommitFrameHeightLayout = record.frameHeightSet;

    double hoverRadius = toDip(hoverCornerRadiusSetting);
    g_hoverRadiusDip = hoverRadius;
    ApplyHoverShapesRecursive(rootGrid, record, hoverRadius, false);
    HideStartButtonFocusVisual(rootGrid, record);
    if (trayElement) {
        ApplyHoverShapesRecursive(trayElement, record, hoverRadius, true);
    }

    // Update ToolTips already attached to taskbar controls.
    ApplyTaskbarToolTipCornerRadiiRecursive(rootGrid);
    if (trayElement) {
        ApplyTaskbarToolTipCornerRadiiRecursive(trayElement);
    }
    try {
        ApplyOpenTaskbarToolTipCornerRadii(rootGrid.XamlRoot());
    } catch (...) {
    }

    BackgroundSettings backgroundSettings;
    {
        std::lock_guard<std::mutex> lock(g_settingsMutex);
        backgroundSettings = g_backgroundSettings;
    }

    RestoreGradientOverlayFill(record);
    record.gradientOverlay = winrt::weak_ref<Shapes::Rectangle>{};
    record.gradientOverlayOriginalFill = nullptr;
    record.gradientOverlayApplied = false;

    try {
        Brush customBrush = nullptr;
        if (backgroundSettings.style == BackgroundStyle::frosted) {
            ParsedBackgroundColor color =
                ParseBackgroundColor(backgroundSettings.color, L"#e0c3ff");
            const winrt::Windows::UI::Color tintColor =
                MakeColor(color.rgb, AlphaFromOpacity(backgroundSettings.opacity));
            const bool useFallback =
                FrostedBackdrop::ShouldUseFrostedFallback();
            if (record.hasCachedFrostedBrush && record.cachedFrostedBrush &&
                record.cachedFrostedTint == tintColor &&
                record.cachedFrostedFallback == useFallback) {
                customBrush = record.cachedFrostedBrush;
            } else {
                customBrush = CreateBackgroundBrush(backgroundSettings, rootGrid);
                record.cachedFrostedBrush = customBrush;
                record.cachedFrostedTint = tintColor;
                record.cachedFrostedFallback = useFallback;
                record.hasCachedFrostedBrush = customBrush != nullptr;
            }
        } else {
            record.cachedFrostedBrush = nullptr;
            record.hasCachedFrostedBrush = false;
            customBrush = CreateBackgroundBrush(backgroundSettings, rootGrid);
        }

        Brush backgroundBrush =
            customBrush ? customBrush
                        : FindOriginalBackgroundBrush(backgroundRects);

        Shapes::Rectangle gradientOverlay = nullptr;
        if (backgroundSettings.style == BackgroundStyle::gradient) {
            for (auto const& element : backgroundRects) {
                if (ElementNameEquals(element, L"BackgroundFill")) {
                    gradientOverlay = element.try_as<Shapes::Rectangle>();
                    if (gradientOverlay) {
                        break;
                    }
                }
            }
        }

        if (backgroundSettings.style == BackgroundStyle::gradient &&
            customBrush && gradientOverlay) {
            ParsedBackgroundColor baseColor = ParseBackgroundColor(
                backgroundSettings.gradientColor1, L"#FFFFFF");
            SolidColorBrush baseBrush;
            baseBrush.Color(MakeColor(baseColor.rgb, 0xFF));

            record.gradientOverlayOriginalFill = gradientOverlay.Fill();
            record.gradientOverlay = winrt::make_weak(gradientOverlay);
            record.gradientOverlayApplied = true;

            rootGrid.Background(baseBrush);
            gradientOverlay.Fill(customBrush);
            gradientOverlay.Visibility(Visibility::Visible);
        } else if (backgroundBrush) {
            if (rootGrid.Background() != backgroundBrush) {
                rootGrid.Background(backgroundBrush);
            }
        } else {
            rootGrid.ClearValue(Panel::BackgroundProperty());
        }
    } catch (winrt::hresult_error const& ex) {
        Wh_Log(L"Failed to apply background: %08X",
               static_cast<unsigned int>(ex.code()));
    }

    Shapes::Rectangle appliedGradientOverlay =
        record.gradientOverlayApplied ? record.gradientOverlay.get() : nullptr;
    for (auto const& element : backgroundRects) {
        if (appliedGradientOverlay && element == appliedGradientOverlay) {
            continue;
        }
        try {
            element.Visibility(Visibility::Collapsed);
        } catch (...) {
        }
    }

    record.version = settingsVersion;
    record.lastApplyTick = GetTickCount64();
    try {
        record.tray = winrt::weak_ref<FrameworkElement>{};
        if (trayElement) {
            record.tray = winrt::make_weak(trayElement);
        }
    } catch (winrt::hresult_error const& ex) {
        Wh_Log(L"Failed to create weak references: %08X",
               static_cast<unsigned int>(ex.code()));
    }

    UpdateTaskbarClickThroughRegion(rootGrid, trayElement, record, taskbarWnd);
    if (!record.hasAppliedRegion) {
        record.regionRetries++;
    }
    if (trayElement) {
        int chevronX = 0;
        if (TryComputeChevronCenterX(trayElement, taskbarWnd,
                                     record.islandHwnd, chevronX)) {
            record.chevronCenterX = chevronX;
            record.hasChevronCenterX = true;
        }
    }

    record.rootGridSizeChangedRevoker.revoke();
    record.traySizeChangedRevoker.revoke();
    try {
        auto weakFrame = record.frame;
        record.rootGridSizeChangedRevoker = rootGrid.SizeChanged(
            winrt::auto_revoke,
            [weakFrame](auto const&, SizeChangedEventArgs const&) {
                HookScope hookScope;
                if (g_unloading) {
                    return;
                }
                if (auto currentFrame = weakFrame.get()) {
                    RefreshClickThroughRegionForFrame(currentFrame);
                }
            });
        if (trayElement) {
            record.traySizeChangedRevoker = trayElement.SizeChanged(
                winrt::auto_revoke,
                [weakFrame](auto const&, SizeChangedEventArgs const&) {
                    HookScope hookScope;
                    if (g_unloading) {
                        return;
                    }
                    if (auto currentFrame = weakFrame.get()) {
                        RefreshClickThroughRegionForFrame(currentFrame);
                    }
                });
        }
    } catch (...) {
    }

    bool storedRecord = false;
    {
        std::lock_guard<std::mutex> lock(g_appliedMutex);
        if (!g_unloading && g_appliedTaskbarStates) {
            g_appliedTaskbarStates->push_back(std::move(record));
            storedRecord = true;
        }
    }
    if (!storedRecord) {
        RestoreFrame(record);
        return false;
    }

    if (shouldCommitFrameHeightLayout) {
        // Commit the expanded frame and ancestor chain only after the record is
        // back in g_appliedTaskbarStates, and avoid re-entrant UpdateLayout()
        // while inside MeasureOverride.
        try {
            frame.InvalidateMeasure();
            if (g_measureOverrideDepth == 0) {
                frame.UpdateLayout();
                RefreshClickThroughRegionForFrame(frame);
            }
        } catch (winrt::hresult_error const& ex) {
            Wh_Log(L"Failed to update taskbar layout: %08X %s",
                   static_cast<unsigned int>(ex.code()),
                   ex.message().c_str());
        } catch (...) {
            Wh_Log(L"Failed to update taskbar layout: unknown exception");
        }
    }

    try {
        double pillWidthPx = taskbarWidthSetting > 0
                                 ? static_cast<double>(taskbarWidthSetting)
                                 : rootGrid.ActualWidth() * scale;
        if (pillWidthPx > 0) {
            g_lastPillWidthPx.store(pillWidthPx);
        }
    } catch (...) {
    }

    ScheduleRegionSyncAfterLayout();

    if (GetTickCount64() - g_lastControlCenterFixTick.load() > 500) {
        RepositionControlCenterWindows();
    }

    return true;
}

thread_local bool g_refreshingTaskButtonVisuals = false;

void RefreshTaskButtonVisuals(FrameworkElement const& button) {
    if (g_unloading || !button || g_refreshingTaskButtonVisuals) {
        return;
    }

    struct RefreshGuard {
        bool& flag;
        ~RefreshGuard() {
            flag = false;
        }
    };
    g_refreshingTaskButtonVisuals = true;
    RefreshGuard guard{g_refreshingTaskButtonVisuals};

    try {
        const DWORD threadId = GetCurrentThreadId();
        XamlRoot xamlRoot = button.XamlRoot();
        if (!xamlRoot) {
            return;
        }
        AppliedTaskbarState record{};
        bool found = false;
        {
            std::lock_guard<std::mutex> lock(g_appliedMutex);
            if (!g_appliedTaskbarStates) {
                return;
            }
            for (auto it = g_appliedTaskbarStates->begin();
                 it != g_appliedTaskbarStates->end(); ++it) {
                if (it->threadId != threadId) {
                    continue;
                }
                Grid rootGrid = it->rootGrid.get();
                if (!rootGrid || rootGrid.XamlRoot() != xamlRoot) {
                    continue;
                }
                record = std::move(*it);
                g_appliedTaskbarStates->erase(it);
                found = true;
                break;
            }
        }
        if (!found) {
            return;
        }

        try {
            record.savedMultiWindowHighlights.erase(
                std::remove_if(record.savedMultiWindowHighlights.begin(),
                               record.savedMultiWindowHighlights.end(),
                               [](SavedMultiWindowHighlight const& saved) {
                                   return !saved.element.get();
                               }),
                record.savedMultiWindowHighlights.end());
            record.savedTaskButtonNameCallbacks.erase(
                std::remove_if(record.savedTaskButtonNameCallbacks.begin(),
                               record.savedTaskButtonNameCallbacks.end(),
                               [](SavedTaskButtonNameCallback const& saved) {
                                   return !saved.button.get();
                               }),
                record.savedTaskButtonNameCallbacks.end());

            if (!g_settingHideTaskButtonHighlights.load()) {
                std::vector<SavedMultiWindowHighlight> buttonHighlights;
                auto it = record.savedMultiWindowHighlights.begin();
                while (it != record.savedMultiWindowHighlights.end()) {
                    auto element = it->element.get();
                    if (element && IsVisualDescendantOf(element, button)) {
                        buttonHighlights.push_back(std::move(*it));
                        it = record.savedMultiWindowHighlights.erase(it);
                    } else {
                        ++it;
                    }
                }
                RestoreMultiWindowHighlights(buttonHighlights);
            }

            HideMultiWindowVisualsRecursive(button, record);
            if (IsStartButtonElement(button)) {
                HideControlFocusVisualsRecursive(button, record);
            }
        } catch (...) {
        }

        bool restoredBack = false;
        {
            std::lock_guard<std::mutex> lock(g_appliedMutex);
            if (!g_unloading && g_appliedTaskbarStates) {
                g_appliedTaskbarStates->push_back(std::move(record));
                restoredBack = true;
            }
        }
        if (!restoredBack) {
            RestoreFrame(record);
        }
    } catch (...) {
    }
}

thread_local bool g_refreshingTrayHoverShapes = false;

void RefreshTrayIconHoverShapes(FrameworkElement const& trayDescendant) {
    if (g_unloading || !trayDescendant || g_refreshingTrayHoverShapes) {
        return;
    }

    struct RefreshGuard {
        bool& flag;
        ~RefreshGuard() {
            flag = false;
        }
    };
    g_refreshingTrayHoverShapes = true;
    RefreshGuard guard{g_refreshingTrayHoverShapes};

    try {
        const DWORD threadId = GetCurrentThreadId();
        XamlRoot xamlRoot = trayDescendant.XamlRoot();
        if (!xamlRoot) {
            return;
        }

        AppliedTaskbarState record{};
        bool found = false;
        {
            std::lock_guard<std::mutex> lock(g_appliedMutex);
            if (!g_appliedTaskbarStates) {
                return;
            }
            for (auto it = g_appliedTaskbarStates->begin();
                 it != g_appliedTaskbarStates->end(); ++it) {
                if (it->threadId != threadId) {
                    continue;
                }
                auto frame = it->frame.get();
                if (!frame || frame.XamlRoot() != xamlRoot) {
                    continue;
                }
                record = std::move(*it);
                g_appliedTaskbarStates->erase(it);
                found = true;
                break;
            }
        }
        if (!found) {
            return;
        }

        try {
            FrameworkElement frame = record.frame.get();
            FrameworkElement trayElement = record.tray.get();
            if (!trayElement && frame) {
                trayElement = FindTaskbarTray(frame);
            }

            if (trayElement &&
                (trayDescendant == trayElement ||
                 IsVisualDescendantOf(trayDescendant, trayElement))) {
                record.savedHoverShapes.erase(
                    std::remove_if(record.savedHoverShapes.begin(),
                                   record.savedHoverShapes.end(),
                                   [](SavedHoverShape const& saved) {
                                       return !saved.element.get();
                                   }),
                    record.savedHoverShapes.end());

                double scale = 0.0;
                if (frame) {
                    scale = GetEffectiveScale(frame, record.taskbarWnd);
                }
                if (scale <= 0) {
                    try {
                        scale = xamlRoot.RasterizationScale();
                    } catch (...) {
                    }
                }
                if (scale <= 0) {
                    scale = 1.0;
                }

                const double hoverRadius =
                    static_cast<double>(g_settingHoverCornerRadius.load()) /
                    scale;
                ApplyHoverShapesRecursive(trayDescendant, record, hoverRadius,
                                          true);
                ApplyTaskbarToolTipCornerRadiiRecursive(trayDescendant);
            }
        } catch (...) {
        }

        bool restoredBack = false;
        {
            std::lock_guard<std::mutex> lock(g_appliedMutex);
            if (!g_unloading && g_appliedTaskbarStates) {
                g_appliedTaskbarStates->push_back(std::move(record));
                restoredBack = true;
            }
        }
        if (!restoredBack) {
            RestoreFrame(record);
        }
    } catch (...) {
    }
}

struct TaskbarReapplySnapshot {
    winrt::weak_ref<Grid> rootGrid;
    winrt::weak_ref<FrameworkElement> tray;
    bool trayArranged = false;
    HWND taskbarWnd = nullptr;
    HWND islandHwnd = nullptr;
    HWND topLevelWnd = nullptr;
    RECT appliedRegion{};
    bool hasAppliedRegion = false;
    int regionRetries = 0;
    struct VerticalLayoutSnapshot {
        winrt::weak_ref<FrameworkElement> element;
        double targetHeight = std::numeric_limits<double>::quiet_NaN();
        VerticalAlignment targetAlignment{VerticalAlignment::Center};
    };
    std::vector<VerticalLayoutSnapshot> savedVerticalLayouts;
};

// Revalidates the properties of an existing state record without changing it.
// The caller applies the existing 500 ms throttle after this check.
bool NeedsTaskbarReapply(FrameworkElement const& appliedFrame,
                         TaskbarReapplySnapshot const& applied,
                         int taskbarWidthSetting,
                         int taskbarAreaHeightSetting,
                         int floatMarginSetting,
                         int cornerRadiusSetting) {
    bool needsApply = false;

    HWND taskbarWnd = applied.taskbarWnd;
    if (!taskbarWnd || !IsWindow(taskbarWnd)) {
        taskbarWnd = FindTaskbarWindowForFrame(appliedFrame);
    }
    double scale = GetEffectiveScale(appliedFrame, taskbarWnd);
    const double expectedWidth =
        taskbarWidthSetting > 0
            ? GetTaskbarWidthDip(taskbarWidthSetting, appliedFrame,
                                 taskbarWnd, scale)
            : 0.0;

    if (taskbarWidthSetting > 0) {
        double currentWidth = appliedFrame.ActualWidth();
        if (currentWidth <= 0 ||
            std::abs(currentWidth - expectedWidth) > 2.0) {
            needsApply = true;
        }
        if (std::abs(appliedFrame.MinWidth() - expectedWidth) > 0.5 ||
            std::abs(appliedFrame.MaxWidth() - expectedWidth) > 0.5) {
            needsApply = true;
        }
    }

    if (appliedFrame.HorizontalAlignment() != HorizontalAlignment::Center) {
        needsApply = true;
    }

    Thickness frameMargin = appliedFrame.Margin();
    if (std::abs(frameMargin.Left) > 0.5 ||
        std::abs(frameMargin.Top) > 0.5 ||
        std::abs(frameMargin.Right) > 0.5 ||
        std::abs(frameMargin.Bottom) > 0.5) {
        needsApply = true;
    }

    if (auto appliedRootGrid = applied.rootGrid.get()) {
        double expectedRadius =
            scale > 0 ? cornerRadiusSetting / scale : 0.0;
        if (taskbarWidthSetting > 0 && scale > 0) {
            double currentGridWidth = appliedRootGrid.Width();
            if (std::isnan(currentGridWidth) ||
                std::abs(currentGridWidth - expectedWidth) > 2.0) {
                needsApply = true;
            }
            if (std::abs(appliedRootGrid.MinWidth() - expectedWidth) > 0.5 ||
                std::abs(appliedRootGrid.MaxWidth() - expectedWidth) > 0.5 ||
                appliedRootGrid.HorizontalAlignment() !=
                    HorizontalAlignment::Center) {
                needsApply = true;
            }

            const double actualGridWidth = appliedRootGrid.ActualWidth();
            if (actualGridWidth <= 0 ||
                std::abs(actualGridWidth - expectedWidth) > 2.0) {
                needsApply = true;
            }
        }

        CornerRadius radius = appliedRootGrid.CornerRadius();
        if (std::abs(radius.TopLeft - expectedRadius) > 0.5 ||
            std::abs(radius.TopRight - expectedRadius) > 0.5 ||
            std::abs(radius.BottomRight - expectedRadius) > 0.5 ||
            std::abs(radius.BottomLeft - expectedRadius) > 0.5) {
            needsApply = true;
        }
    }

    double areaHeight = GetTaskbarAreaHeightDip(
        taskbarAreaHeightSetting, appliedFrame, taskbarWnd, scale);
    double floatMargin = GetFloatMarginDip(floatMarginSetting, scale);
    double barHeight = GetBarHeightDip(areaHeight, floatMargin);

    if (!needsApply && areaHeight > 0) {
        if (auto appliedRootGrid = applied.rootGrid.get()) {
            double currentHeight = appliedRootGrid.Height();
            double actualHeight = appliedRootGrid.ActualHeight();
            if (std::isnan(currentHeight) ||
                std::abs(currentHeight - barHeight) > 0.5 ||
                actualHeight <= 0 ||
                std::abs(actualHeight - barHeight) > 1.5) {
                needsApply = true;
            } else {
                Thickness margin = appliedRootGrid.Margin();
                if (std::abs(margin.Bottom - floatMargin) > 0.5 ||
                    appliedRootGrid.VerticalAlignment() !=
                        VerticalAlignment::Bottom) {
                    needsApply = true;
                }
            }
        } else {
            needsApply = true;
        }
    }

    if (!needsApply && taskbarAreaHeightSetting > 0) {
        double expectedAreaHeight =
            GetFrameHeightDip(taskbarAreaHeightSetting, scale);
        double currentAreaHeight = appliedFrame.Height();
        double actualAreaHeight = appliedFrame.ActualHeight();
        if (std::isnan(currentAreaHeight) ||
            std::abs(currentAreaHeight - expectedAreaHeight) > 0.5 ||
            actualAreaHeight <= 0 ||
            std::abs(actualAreaHeight - expectedAreaHeight) > 1.5 ||
            appliedFrame.VerticalAlignment() != VerticalAlignment::Bottom) {
            needsApply = true;
        }
    }

    if (!needsApply && taskbarAreaHeightSetting > 0) {
        double expectedAreaHeight =
            GetFrameHeightDip(taskbarAreaHeightSetting, scale);
        try {
            FrameworkElement current =
                VisualTreeHelper::GetParent(appliedFrame)
                    .try_as<FrameworkElement>();
            for (int depth = 0; current && depth < 8; depth++) {
                const bool isScrollViewer = ClassNameEquals(
                    winrt::get_class_name(current),
                    L"Windows.UI.Xaml.Controls.ScrollViewer");
                const double ancestorHeight = current.Height();
                const double ancestorActualHeight = current.ActualHeight();
                if (std::isnan(ancestorHeight) ||
                    std::abs(ancestorHeight - expectedAreaHeight) > 0.5 ||
                    ancestorActualHeight <= 0 ||
                    std::abs(ancestorActualHeight - expectedAreaHeight) > 1.5 ||
                    (isScrollViewer &&
                     current.VerticalAlignment() !=
                         VerticalAlignment::Bottom)) {
                    needsApply = true;
                    break;
                }
                if (isScrollViewer) {
                    break;
                }
                current = VisualTreeHelper::GetParent(current)
                              .try_as<FrameworkElement>();
            }
        } catch (...) {
        }
    }

    if (!needsApply && taskbarAreaHeightSetting > 0 && taskbarWnd &&
        IsWindow(taskbarWnd)) {
        RECT taskbarRect{};
        if (GetWindowRect(taskbarWnd, &taskbarRect)) {
            int currentTaskbarHeight = taskbarRect.bottom - taskbarRect.top;
            if (currentTaskbarHeight > 0 &&
                currentTaskbarHeight < taskbarAreaHeightSetting) {
                needsApply = true;
            }
        }
    }

    if (!needsApply && !applied.trayArranged && FindTaskbarTray(appliedFrame)) {
        needsApply = true;
    }

    if (!needsApply && applied.trayArranged) {
        FrameworkElement currentTray = FindTaskbarTray(appliedFrame);
        if (currentTray) {
            const bool trayInsideFrame =
                IsVisualDescendantOf(currentTray, appliedFrame);
            const bool trayIsSibling =
                !trayInsideFrame &&
                IsVisualSiblingOf(currentTray, appliedFrame);
            double gapDip =
                trayIsSibling
                    ? GetTrayGapDip(taskbarWidthSetting, appliedFrame,
                                    currentTray, taskbarWnd, scale)
                    : 0.0;
            Thickness margin = currentTray.Margin();
            if ((trayIsSibling &&
                 (std::abs(margin.Right - gapDip) > 0.5 ||
                  std::abs(margin.Left) > 0.5)) ||
                (trayInsideFrame &&
                 (std::abs(margin.Right) > 0.5 ||
                  std::abs(margin.Left) > 0.5)) ||
                std::abs(margin.Top) > 0.5 ||
                std::abs(margin.Bottom) > 0.5) {
                needsApply = true;
            }

            if (!needsApply && areaHeight > 0) {
                double currentTrayHeight = currentTray.Height();
                if (std::isnan(currentTrayHeight) ||
                    std::abs(currentTrayHeight - barHeight) > 0.5 ||
                    currentTray.VerticalAlignment() !=
                        VerticalAlignment::Top) {
                    needsApply = true;
                }
            }
        }
    }

    if (!needsApply) {
        for (auto const& saved : applied.savedVerticalLayouts) {
            auto element = saved.element.get();
            if (!element) {
                continue;
            }
            Thickness margin = element.Margin();
            if ((!std::isnan(saved.targetHeight) &&
                 !NearlyEqual(element.Height(), saved.targetHeight, 0.5)) ||
                element.VerticalAlignment() != saved.targetAlignment ||
                std::abs(margin.Top) > 0.5 ||
                std::abs(margin.Bottom) > 0.5) {
                needsApply = true;
                break;
            }
        }
    }

    if (!needsApply) {
        if (!applied.hasAppliedRegion) {
            needsApply = applied.regionRetries < 20;
        } else if (applied.topLevelWnd && IsWindow(applied.topLevelWnd)) {
            RECT currentRegionBox{};
            if (GetWindowRgnBox(applied.topLevelWnd, &currentRegionBox) ==
                ERROR) {
                needsApply = true;
            } else if (!EqualRect(&currentRegionBox,
                                  &applied.appliedRegion)) {
                RECT topLevelRect{};
                if (GetWindowRect(applied.topLevelWnd, &topLevelRect)) {
                    RECT fullRegionBox{
                        0, 0, topLevelRect.right - topLevelRect.left,
                        topLevelRect.bottom - topLevelRect.top};
                    if (EqualRect(&currentRegionBox, &fullRegionBox)) {
                        needsApply = true;
                    }
                }
            } else if (auto appliedRootGrid = applied.rootGrid.get()) {
                FrameworkElement trayElement = applied.tray.get();
                if (!trayElement) {
                    trayElement = FindTaskbarTray(appliedFrame);
                }
                RECT desiredRegionRect{};
                if (TryComputeClickThroughRegionRect(
                        appliedFrame, appliedRootGrid, trayElement, taskbarWnd,
                        applied.islandHwnd, applied.topLevelWnd,
                        desiredRegionRect) &&
                    !EqualRect(&applied.appliedRegion, &desiredRegionRect)) {
                    needsApply = true;
                }
            }
        }
    }

    return needsApply;
}

void ApplyToFrameWhenNeeded(void* taskbarFrameThis) {
    if (g_unloading) {
        return;
    }

    try {
        FrameworkElement frame = nullptr;
        static_cast<IUnknown*>(taskbarFrameThis)
            ->QueryInterface(winrt::guid_of<FrameworkElement>(),
                             winrt::put_abi(frame));
        if (!frame) {
            return;
        }

        if (!ClassNameEquals(winrt::get_class_name(frame),
                             L"Taskbar.TaskbarFrame")) {
            return;
        }

        // Skip frames that aren't in the visual tree yet. Right after Explorer
        // starts, MeasureOverride and OnApplyTemplate run before the frame is
        // loaded. OnLoaded and the multi-stage calibration apply the layout
        // later.
        if (!frame.IsLoaded() || !frame.XamlRoot()) {
            return;
        }

        if (GetTickCount64() - g_lastControlCenterFixTick.load() > 400) {
            RepositionControlCenterCached();
        }

        const ULONGLONG now = GetTickCount64();
        const unsigned settingsVersion = g_settingsVersion.load();
        const int taskbarWidthSetting = g_settingTaskbarWidth.load();
        const int taskbarAreaHeightSetting =
            g_settingTaskbarAreaHeight.load();
        const int floatMarginSetting = g_settingFloatMargin.load();
        const int cornerRadiusSetting = g_settingCornerRadius.load();

        bool needsApply = true;
        bool shouldCheckReapply = false;
        HWND taskbarWnd = nullptr;
        TaskbarReapplySnapshot snapshot{};
        {
            std::lock_guard<std::mutex> lock(g_appliedMutex);
            if (!g_appliedTaskbarStates) {
                return;
            }

            for (auto const& applied : *g_appliedTaskbarStates) {
                auto appliedFrame = applied.frame.get();
                if (!appliedFrame || appliedFrame != frame) {
                    continue;
                }

                taskbarWnd = applied.taskbarWnd;

                if (applied.version != settingsVersion) {
                    break;
                }

                if ((now - applied.lastApplyTick) < 500) {
                    return;
                }

                snapshot.rootGrid = applied.rootGrid;
                snapshot.tray = applied.tray;
                snapshot.trayArranged = applied.trayArranged;
                snapshot.taskbarWnd = applied.taskbarWnd;
                snapshot.islandHwnd = applied.islandHwnd;
                snapshot.topLevelWnd = applied.topLevelWnd;
                snapshot.appliedRegion = applied.appliedRegion;
                snapshot.hasAppliedRegion = applied.hasAppliedRegion;
                snapshot.regionRetries = applied.regionRetries;
                snapshot.savedVerticalLayouts.reserve(
                    applied.savedVerticalLayouts.size());
                for (auto const& layout : applied.savedVerticalLayouts) {
                    snapshot.savedVerticalLayouts.push_back({
                        layout.element,
                        layout.targetHeight,
                        layout.targetAlignment,
                    });
                }
                shouldCheckReapply = true;
                break;
            }
        }

        if (shouldCheckReapply) {
            needsApply = NeedsTaskbarReapply(
                frame, snapshot, taskbarWidthSetting, taskbarAreaHeightSetting,
                floatMarginSetting, cornerRadiusSetting);
        }

        if (needsApply) {
            ApplyToFrame(frame, taskbarWnd);
        }
    } catch (winrt::hresult_error const& ex) {
        Wh_Log(L"ApplyToFrameWhenNeeded failed: %08X",
               static_cast<unsigned int>(ex.code()));
    } catch (...) {
    }
}

HWND FindAppliedTaskbarWindowForFrame(FrameworkElement const& frame) {
    if (!frame || g_unloading) {
        return nullptr;
    }

    std::lock_guard<std::mutex> lock(g_appliedMutex);
    if (!g_appliedTaskbarStates) {
        return nullptr;
    }

    for (auto const& applied : *g_appliedTaskbarStates) {
        auto appliedFrame = applied.frame.get();
        if (appliedFrame && appliedFrame == frame) {
            return applied.taskbarWnd;
        }
    }

    return nullptr;
}

XamlRoot GetXamlRootFromTaskbarHostSharedPtr(void* taskbarHostSharedPtr[2]) {
    if (!taskbarHostSharedPtr[0] && !taskbarHostSharedPtr[1]) {
        return nullptr;
    }

    struct RefCountGuard {
        void* controlBlock;
        ~RefCountGuard() {
            if (controlBlock && RefCountDecref_Original) {
                RefCountDecref_Original(controlBlock);
            }
        }
    };
    RefCountGuard refCountGuard{taskbarHostSharedPtr[1]};

    if (!taskbarHostSharedPtr[0]) {
        return nullptr;
    }

    size_t taskbarElementIUnknownOffset = 0x10;

#if defined(_M_X64)
    const BYTE* frameHeightBytes =
        static_cast<const BYTE*>(g_taskbarHostFrameHeight);
    if (frameHeightBytes && frameHeightBytes[0] == 0x48 &&
        frameHeightBytes[1] == 0x83 && frameHeightBytes[2] == 0xEC &&
        frameHeightBytes[4] == 0x48 && frameHeightBytes[5] == 0x83 &&
        frameHeightBytes[6] == 0xC1 && frameHeightBytes[7] <= 0x7F) {
        taskbarElementIUnknownOffset = frameHeightBytes[7];
    } else {
        Wh_Log(L"Unsupported TaskbarHost::FrameHeight");
        return nullptr;
    }
#elif defined(_M_ARM64)
    const DWORD* frameHeightInstructions =
        static_cast<const DWORD*>(g_taskbarHostFrameHeight);
    if (frameHeightInstructions &&
        frameHeightInstructions[0] == 0xD503237F &&
        (frameHeightInstructions[1] & 0xFFC07FFF) == 0xA9807BFD &&
        frameHeightInstructions[2] == 0x910003FD &&
        (frameHeightInstructions[3] & 0xFFF00FE0) == 0xF8400C00) {
        taskbarElementIUnknownOffset =
            (frameHeightInstructions[3] >> 12) & 0xFF;
    } else {
        Wh_Log(L"Unsupported TaskbarHost::FrameHeight");
        return nullptr;
    }
#else
#error "Unsupported architecture"
#endif

    auto* taskbarElementIUnknown = *reinterpret_cast<IUnknown**>(
        reinterpret_cast<BYTE*>(taskbarHostSharedPtr[0]) +
        taskbarElementIUnknownOffset);

    FrameworkElement taskbarElement = nullptr;
    if (taskbarElementIUnknown) {
        taskbarElementIUnknown->QueryInterface(
            winrt::guid_of<FrameworkElement>(), winrt::put_abi(taskbarElement));
    }

    XamlRoot result = nullptr;
    if (taskbarElement) {
        try {
            result = taskbarElement.XamlRoot();
        } catch (...) {
        }
    }

    return result;
}

XamlRoot GetXamlRootForTaskbarWindow(HWND taskbarWnd) {
    if (!CTaskBand_GetTaskbarHost_Original || !g_taskbarHostFrameHeight) {
        return nullptr;
    }

    WCHAR className[64];
    if (!GetClassName(taskbarWnd, className, ARRAYSIZE(className))) {
        return nullptr;
    }

    const bool isSecondary =
        EqualsIgnoreCase(className, L"Shell_SecondaryTrayWnd");

    HWND taskSwitchWnd = nullptr;
    void* expectedVftable = nullptr;

    if (isSecondary) {
        if (!g_csecondaryTaskBandTaskListWndSiteVftable ||
            !CSecondaryTaskBand_GetTaskbarHost_Original) {
            return nullptr;
        }
        taskSwitchWnd =
            FindWindowExW(taskbarWnd, nullptr, L"WorkerW", nullptr);
        expectedVftable = g_csecondaryTaskBandTaskListWndSiteVftable;
    } else {
        if (!g_ctaskBandTaskListWndSiteVftable) {
            return nullptr;
        }
        taskSwitchWnd =
            static_cast<HWND>(GetProp(taskbarWnd, L"TaskbandHWND"));
        expectedVftable = g_ctaskBandTaskListWndSiteVftable;
    }

    if (!taskSwitchWnd) {
        return nullptr;
    }

    void* taskBand = reinterpret_cast<void*>(
        GetWindowLongPtr(taskSwitchWnd, 0));
    if (!taskBand) {
        return nullptr;
    }

    void* siteCandidate = taskBand;
    bool foundVftable = false;
    for (int i = 0; i < 20; i++) {
        if (*static_cast<void**>(siteCandidate) == expectedVftable) {
            foundVftable = true;
            break;
        }
        siteCandidate = static_cast<BYTE*>(siteCandidate) + sizeof(void*);
    }

    if (!foundVftable) {
        return nullptr;
    }

    void* taskbarHostSharedPtr[2]{};
    if (isSecondary) {
        CSecondaryTaskBand_GetTaskbarHost_Original(siteCandidate,
                                                   taskbarHostSharedPtr);
    } else {
        CTaskBand_GetTaskbarHost_Original(siteCandidate,
                                          taskbarHostSharedPtr);
    }

    return GetXamlRootFromTaskbarHostSharedPtr(taskbarHostSharedPtr);
}

struct TaskbarWindowForXamlRootContext {
    XamlRoot xamlRoot;
    DWORD threadId = 0;
    HWND result = nullptr;
};

BOOL CALLBACK FindTaskbarWindowForXamlRootEnumProc(HWND hWnd, LPARAM lParam) {
    auto context =
        reinterpret_cast<TaskbarWindowForXamlRootContext*>(lParam);

    DWORD processId = 0;
    WCHAR className[64];
    DWORD threadId = GetWindowThreadProcessId(hWnd, &processId);
    if (!threadId || processId != GetCurrentProcessId() ||
        threadId != context->threadId ||
        !GetClassName(hWnd, className, ARRAYSIZE(className)) ||
        !IsTaskbarClassName(className)) {
        return TRUE;
    }

    XamlRoot windowXamlRoot = GetXamlRootForTaskbarWindow(hWnd);
    if (windowXamlRoot && windowXamlRoot == context->xamlRoot) {
        context->result = hWnd;
        return FALSE;
    }

    return TRUE;
}

HWND FindTaskbarWindowForXamlRoot(XamlRoot const& xamlRoot) {
    if (!xamlRoot) {
        return nullptr;
    }

    TaskbarWindowForXamlRootContext context{xamlRoot, GetCurrentThreadId(),
                                            nullptr};
    EnumWindows(FindTaskbarWindowForXamlRootEnumProc,
                reinterpret_cast<LPARAM>(&context));
    return context.result;
}

HWND FindTaskbarWindowForFrame(FrameworkElement const& frame) {
    if (!frame) {
        return nullptr;
    }

    try {
        return FindTaskbarWindowForXamlRoot(frame.XamlRoot());
    } catch (...) {
    }

    return nullptr;
}

FrameworkElement FindTaskbarFrameInXamlRoot(XamlRoot const& xamlRoot) {
    if (!xamlRoot) {
        return nullptr;
    }

    FrameworkElement contentElement = nullptr;
    try {
        contentElement = xamlRoot.Content().try_as<FrameworkElement>();
    } catch (...) {
    }

    if (!contentElement) {
        return nullptr;
    }

    if (ClassNameEquals(winrt::get_class_name(contentElement),
                        L"Taskbar.TaskbarFrame")) {
        return contentElement;
    }

    return FindChildByPredicate(contentElement,
                                [](FrameworkElement const& element) {
                                    return ClassNameEquals(
                                        winrt::get_class_name(element),
                                        L"Taskbar.TaskbarFrame");
                                });
}

void ApplyNowOnTaskbarThread(PVOID taskbarWindowParam) {
    HWND taskbarWnd = static_cast<HWND>(taskbarWindowParam);
    if (g_unloading) {
        return;
    }

    try {
        XamlRoot xamlRoot = GetXamlRootForTaskbarWindow(taskbarWnd);
        if (!xamlRoot) {
            if (!g_loggedMissingXamlRoot.exchange(true)) {
                Wh_Log(L"Taskbar XAML root not found");
            }
            return;
        }

        g_loggedMissingXamlRoot = false;

        FrameworkElement frame = FindTaskbarFrameInXamlRoot(xamlRoot);
        if (!frame) {
            if (!g_loggedNoDirectApply.exchange(true)) {
                Wh_Log(L"Taskbar frame not found in the XAML root");
            }
            return;
        }

        g_loggedNoDirectApply = false;

        ApplyToFrame(frame, taskbarWnd);
    } catch (winrt::hresult_error const& ex) {
        Wh_Log(L"ApplyNowOnTaskbarThread failed: %08X",
               static_cast<unsigned int>(ex.code()));
    } catch (...) {
    }
}

using RunFromWindowThreadProc_t = void (*)(PVOID);
bool RunFromWindowThread(HWND hWnd,
                         RunFromWindowThreadProc_t proc,
                         PVOID procParam);
void ForEachTaskbarWindow(void (*proc)(HWND));

void ApplyToAllTaskbarsNow();
void KickTaskbarHeightUpdate();

bool HasUndersizedTaskbarWindow(int areaHeightPx) {
    if (areaHeightPx <= 0) {
        return false;
    }

    struct SearchContext {
        int areaHeightPx;
        DWORD processId;
        bool undersized;
    };

    SearchContext context{areaHeightPx, GetCurrentProcessId(), false};
    EnumWindows(
        [](HWND hWnd, LPARAM lParam) -> BOOL {
            auto* ctx = reinterpret_cast<SearchContext*>(lParam);
            DWORD pid = 0;
            if (!GetWindowThreadProcessId(hWnd, &pid) ||
                pid != ctx->processId || !IsTaskbarWindowClass(hWnd)) {
                return TRUE;
            }

            RECT rect{};
            if (GetWindowRect(hWnd, &rect)) {
                int height = rect.bottom - rect.top;
                if (height > 0 && height < ctx->areaHeightPx) {
                    ctx->undersized = true;
                    return FALSE;
                }
            }

            if (HWND islandHwnd = FindIslandWindow(hWnd)) {
                RECT islandRect{};
                if (GetWindowRect(islandHwnd, &islandRect)) {
                    int islandHeight = islandRect.bottom - islandRect.top;
                    if (islandHeight > 0 && islandHeight < ctx->areaHeightPx) {
                        ctx->undersized = true;
                        return FALSE;
                    }
                }
            }

            return TRUE;
        },
        reinterpret_cast<LPARAM>(&context));

    return context.undersized;
}

void RefreshAllClickThroughRegionsNow() {
    struct SearchContext {
        DWORD processId;
        std::vector<DWORD> seenThreads;
        std::vector<HWND> windows;
    };

    SearchContext context{GetCurrentProcessId(), {}, {}};
    EnumWindows(
        [](HWND hWnd, LPARAM lParam) -> BOOL {
            auto* ctx = reinterpret_cast<SearchContext*>(lParam);
            DWORD pid = 0;
            DWORD threadId = GetWindowThreadProcessId(hWnd, &pid);
            if (!threadId || pid != ctx->processId ||
                !IsTaskbarWindowClass(hWnd)) {
                return TRUE;
            }

            if (std::find(ctx->seenThreads.begin(), ctx->seenThreads.end(),
                          threadId) == ctx->seenThreads.end()) {
                ctx->seenThreads.push_back(threadId);
                ctx->windows.push_back(hWnd);
            }

            return TRUE;
        },
        reinterpret_cast<LPARAM>(&context));

    for (HWND hWnd : context.windows) {
        RunFromWindowThread(hWnd, RefreshClickThroughRegionsOnCurrentThread,
                            nullptr);
    }
}

constexpr DWORD kLayoutCalibrationDelaysMs[] = {300, 600, 900};

VOID CALLBACK LayoutCalibrationTimerProc(PVOID, BOOLEAN) {
    HookScope hookScope;

    bool shouldApply = false;
    {
        std::lock_guard<std::mutex> lock(g_layoutCalibrationMutex);
        HANDLE completedTimer = g_layoutCalibrationTimer;
        g_layoutCalibrationTimer = nullptr;
        HANDLE queue = g_layoutCalibrationTimerQueue;
        shouldApply = g_layoutCalibrationScheduled;
        g_layoutCalibrationScheduled = false;

        if (shouldApply && !g_unloading && queue) {
            ++g_layoutCalibrationStep;
            if (g_layoutCalibrationStep <
                ARRAYSIZE(kLayoutCalibrationDelaysMs)) {
                HANDLE nextTimer = nullptr;
                if (CreateTimerQueueTimer(
                        &nextTimer, queue, LayoutCalibrationTimerProc, nullptr,
                        kLayoutCalibrationDelaysMs[g_layoutCalibrationStep], 0,
                        WT_EXECUTEONLYONCE)) {
                    g_layoutCalibrationTimer = nextTimer;
                    g_layoutCalibrationScheduled = true;
                }
            }
        }

        if (completedTimer && queue) {
            DeleteTimerQueueTimer(queue, completedTimer, nullptr);
        }
    }

    if (shouldApply && !g_unloading) {
        ApplyToAllTaskbarsNow();
        const int areaHeightPx = g_settingTaskbarAreaHeight.load();
        if (areaHeightPx > 0 && HasUndersizedTaskbarWindow(areaHeightPx)) {
            KickTaskbarHeightUpdate();
            ApplyToAllTaskbarsNow();
        }
    }
}

VOID CALLBACK RegionSyncTimerProc(PVOID, BOOLEAN) {
    HookScope hookScope;

    bool shouldSync = false;
    {
        std::lock_guard<std::mutex> lock(g_layoutCalibrationMutex);
        HANDLE completedTimer = g_regionSyncTimer;
        g_regionSyncTimer = nullptr;
        HANDLE queue = g_layoutCalibrationTimerQueue;
        shouldSync = g_regionSyncScheduled;
        g_regionSyncScheduled = false;

        if (completedTimer && queue) {
            DeleteTimerQueueTimer(queue, completedTimer, nullptr);
        }
    }

    if (shouldSync && !g_unloading) {
        RefreshAllClickThroughRegionsNow();
    }
}

void ScheduleRegionSyncAfterLayout() {
    if (g_unloading) {
        return;
    }

    constexpr DWORD kRegionSyncDelayMs = 50;
    std::lock_guard<std::mutex> lock(g_layoutCalibrationMutex);
    if (g_regionSyncScheduled || g_unloading) {
        return;
    }

    if (!g_layoutCalibrationTimerQueue) {
        g_layoutCalibrationTimerQueue = CreateTimerQueue();
    }
    if (!g_layoutCalibrationTimerQueue) {
        return;
    }

    g_regionSyncScheduled = true;
    HANDLE timer = nullptr;
    if (!CreateTimerQueueTimer(&timer, g_layoutCalibrationTimerQueue,
                               RegionSyncTimerProc, nullptr,
                               kRegionSyncDelayMs, 0, WT_EXECUTEONLYONCE)) {
        g_regionSyncScheduled = false;
    } else {
        g_regionSyncTimer = timer;
    }
}

// A freshly loaded or natively resized taskbar can finish Explorer's layout
// after the hook which requested the work has returned. Coalesce those
// requests into bounded timer-queue callbacks instead of re-entering Explorer's
// layout code synchronously.
void ScheduleTaskbarLayoutCalibration() {
    if (g_unloading) {
        return;
    }

    std::lock_guard<std::mutex> lock(g_layoutCalibrationMutex);
    if (g_layoutCalibrationScheduled || g_unloading) {
        return;
    }

    if (!g_layoutCalibrationTimerQueue) {
        g_layoutCalibrationTimerQueue = CreateTimerQueue();
    }
    if (!g_layoutCalibrationTimerQueue) {
        return;
    }

    g_layoutCalibrationStep = 0;
    g_layoutCalibrationScheduled = true;
    HANDLE timer = nullptr;
    if (!CreateTimerQueueTimer(&timer, g_layoutCalibrationTimerQueue,
                               LayoutCalibrationTimerProc, nullptr,
                               kLayoutCalibrationDelaysMs[0], 0,
                               WT_EXECUTEONLYONCE)) {
        g_layoutCalibrationScheduled = false;
    } else {
        g_layoutCalibrationTimer = timer;
    }
}

void StopLayoutCalibrationTimer() {
    HANDLE timerQueue = nullptr;
    {
        std::lock_guard<std::mutex> lock(g_layoutCalibrationMutex);
        g_layoutCalibrationScheduled = false;
        g_layoutCalibrationTimer = nullptr;
        g_layoutCalibrationStep = 0;
        g_regionSyncScheduled = false;
        g_regionSyncTimer = nullptr;
        timerQueue = g_layoutCalibrationTimerQueue;
        g_layoutCalibrationTimerQueue = nullptr;
    }

    if (timerQueue) {
        DeleteTimerQueueEx(timerQueue, INVALID_HANDLE_VALUE);
    }
}

using TaskbarSettings_Alignment_t = int(WINAPI*)(void* pThis);
TaskbarSettings_Alignment_t TaskbarSettings_Alignment_Original = nullptr;
int WINAPI TaskbarSettings_Alignment_Hook(void* pThis) {
    HookScope hookScope;

    const int original = TaskbarSettings_Alignment_Original(pThis);
    if (!g_unloading && g_settingForceLeftAlignedIcons.load()) {
        return 0;  // TaskbarAlignment::Left
    }
    return original;
}

using TaskbarSettings_get_Alignment_t = HRESULT(WINAPI*)(void* pThis,
                                                         int* value);
TaskbarSettings_get_Alignment_t TaskbarSettings_get_Alignment_Original =
    nullptr;
HRESULT WINAPI TaskbarSettings_get_Alignment_Hook(void* pThis, int* value) {
    HookScope hookScope;

    const HRESULT result = TaskbarSettings_get_Alignment_Original(pThis, value);
    if (SUCCEEDED(result) && value && !g_unloading &&
        g_settingForceLeftAlignedIcons.load()) {
        *value = 0;  // TaskbarAlignment::Left
    }
    return result;
}

bool HookTaskbarDllSymbols() {
    HMODULE module = LoadLibraryEx(L"taskbar.dll", nullptr,
                                   LOAD_LIBRARY_SEARCH_SYSTEM32);
    if (!module) {
        Wh_Log(L"Failed to load taskbar.dll");
        return false;
    }

    WindhawkUtils::SYMBOL_HOOK taskbarDllHooks[] = {
        {
            {LR"(const CTaskBand::`vftable'{for `ITaskListWndSite'})"},
            &g_ctaskBandTaskListWndSiteVftable,
            nullptr,
            true,
        },
        {
            {LR"(const CSecondaryTaskBand::`vftable'{for `ITaskListWndSite'})"},
            &g_csecondaryTaskBandTaskListWndSiteVftable,
            nullptr,
            true,
        },
        {
            {LR"(public: virtual class std::shared_ptr<class TaskbarHost> __cdecl CTaskBand::GetTaskbarHost(void)const )"},
            &CTaskBand_GetTaskbarHost_Original,
            nullptr,
            true,
        },
        {
            {LR"(public: int __cdecl TaskbarHost::FrameHeight(void)const )"},
            &g_taskbarHostFrameHeight,
            nullptr,
            true,
        },
        {
            {LR"(public: virtual class std::shared_ptr<class TaskbarHost> __cdecl CSecondaryTaskBand::GetTaskbarHost(void)const )"},
            &CSecondaryTaskBand_GetTaskbarHost_Original,
            nullptr,
            true,
        },
        {
            {LR"(protected: virtual __int64 __cdecl CTaskBand::v_WndProc(struct HWND__ *,unsigned int,unsigned __int64,__int64))"},
            &CTaskBand_WndProc_Original,
            CTaskBand_WndProc_Hook,
            true,
        },
        {
            {LR"(protected: void __cdecl CTaskBand::_HandleGetMinRect(struct HWND__ *,struct tagPOINTS *))"},
            &CTaskBand_HandleGetMinRect_Original,
            CTaskBand_HandleGetMinRect_Hook,
            true,
        },
        {
            {LR"(protected: __int64 __cdecl CTaskBand::_HandleGetTaskbarIconRect(struct HWND__ *,struct tagRECT *))"},
            &CTaskBand_HandleGetTaskbarIconRect_Original,
            CTaskBand_HandleGetTaskbarIconRect_Hook,
            true,
        },
        {
            {LR"(protected: long __cdecl CTaskListWnd::_ComputeJumpViewPosition(struct ITaskBtnGroup *,int,struct Windows::Foundation::Point &,enum Windows::UI::Xaml::HorizontalAlignment &,enum Windows::UI::Xaml::VerticalAlignment &)const )"},
            &CTaskListWnd_ComputeJumpViewPosition_Original,
            CTaskListWnd_ComputeJumpViewPosition_Hook,
            true,
        },
        {
            {LR"(public: void __cdecl std::_Ref_count_base::_Decref(void))"},
            &RefCountDecref_Original,
            nullptr,
            true,
        },
        {
            {LR"(public: enum winrt::WindowsUdk::UI::Shell::TaskbarAlignment __cdecl winrt::WindowsUdk::UI::Shell::implementation::TaskbarSettings::Alignment(void))"},
            &TaskbarSettings_Alignment_Original,
            TaskbarSettings_Alignment_Hook,
            true,
        },
        {
            {LR"(public: virtual int __cdecl winrt::impl::produce<struct winrt::WindowsUdk::UI::Shell::implementation::TaskbarSettings,struct winrt::WindowsUdk::UI::Shell::ITaskbarSettings>::get_Alignment(int *))"},
            &TaskbarSettings_get_Alignment_Original,
            TaskbarSettings_get_Alignment_Hook,
            true,
        },
    };

    if (!HookSymbols(module, taskbarDllHooks, ARRAYSIZE(taskbarDllHooks))) {
        Wh_Log(L"HookSymbols failed for taskbar.dll");
        return false;
    }

    return true;
}

using TaskbarFrame_MeasureOverride_t =
    int(WINAPI*)(void* pThis,
                 winrt::Windows::Foundation::Size size,
                 winrt::Windows::Foundation::Size* resultSize);
TaskbarFrame_MeasureOverride_t TaskbarFrame_MeasureOverride_Original;
int WINAPI TaskbarFrame_MeasureOverride_Hook(
    void* pThis,
    winrt::Windows::Foundation::Size size,
    winrt::Windows::Foundation::Size* resultSize) {
    HookScope hookScope;

    struct MeasureDepthScope {
        int& depth;
        MeasureDepthScope(int& d) : depth(d) { ++depth; }
        ~MeasureDepthScope() { --depth; }
    };
    MeasureDepthScope measureDepthScope{g_measureOverrideDepth};

    int ret = TaskbarFrame_MeasureOverride_Original(pThis, size, resultSize);
    if (!g_unloading) {
        ApplyToFrameWhenNeeded(pThis);
    }

    // Taskbar.TaskbarFrame computes its own desired size from the current
    // content. Explorer uses that result to size the XAML host even when the
    // frame and RootGrid already have their configured Width/MinWidth/MaxWidth
    // values. ApplyToFrameWhenNeeded runs after the original measure, so its
    // property changes cannot affect the result being returned by this pass.
    // Publish the configured width while the measure result is still ours;
    // otherwise the host stays at the natural content width and clips the
    // right side of the floating bar.
    if (!g_unloading && ret >= 0 && resultSize) {
        try {
            FrameworkElement frame = nullptr;
            static_cast<IUnknown*>(pThis)
                ->QueryInterface(winrt::guid_of<FrameworkElement>(),
                                 winrt::put_abi(frame));

            const int taskbarWidthSetting = g_settingTaskbarWidth.load();
            if (frame && taskbarWidthSetting > 0 &&
                frame.IsLoaded() && frame.XamlRoot() &&
                ClassNameEquals(winrt::get_class_name(frame),
                                L"Taskbar.TaskbarFrame")) {
                HWND taskbarWnd =
                    FindAppliedTaskbarWindowForFrame(frame);
                if (!taskbarWnd || !IsWindow(taskbarWnd)) {
                    taskbarWnd = FindTaskbarWindowForFrame(frame);
                }
                if (taskbarWnd && IsWindow(taskbarWnd) && !g_unloading) {
                    const double scale =
                        GetEffectiveScale(frame, taskbarWnd);
                    const double requestedWidth = GetTaskbarWidthDip(
                        taskbarWidthSetting, frame, taskbarWnd, scale);
                    if (requestedWidth > 0 &&
                        std::isfinite(requestedWidth)) {
                        resultSize->Width =
                            static_cast<float>(requestedWidth);
                    }
                }
            }
        } catch (...) {
        }
    }

    return ret;
}

using TaskbarFrame_OnApplyTemplate_t = int(WINAPI*)(void* pThis);
TaskbarFrame_OnApplyTemplate_t TaskbarFrame_OnApplyTemplate_Original;
int WINAPI TaskbarFrame_OnApplyTemplate_Hook(void* pThis) {
    HookScope hookScope;

    int ret = TaskbarFrame_OnApplyTemplate_Original(pThis);
    ApplyToFrameWhenNeeded(pThis);
    return ret;
}

using TaskbarFrame_OnLoaded_t =
    void(WINAPI*)(void* pThis, void* sender, void* args);
TaskbarFrame_OnLoaded_t TaskbarFrame_OnLoaded_Original;
void WINAPI TaskbarFrame_OnLoaded_Hook(void* pThis, void* sender, void* args) {
    HookScope hookScope;

    TaskbarFrame_OnLoaded_Original(pThis, sender, args);
    ApplyToFrameWhenNeeded(pThis);
    ScheduleTaskbarLayoutCalibration();
}

using TaskbarFrame_OnPointerMoved_t =
    int(WINAPI*)(void* pThis, void* args);
TaskbarFrame_OnPointerMoved_t TaskbarFrame_OnPointerMoved_Original;
int WINAPI TaskbarFrame_OnPointerMoved_Hook(void* pThis, void* args) {
    HookScope hookScope;

    int ret = TaskbarFrame_OnPointerMoved_Original(pThis, args);
    ApplyToFrameWhenNeeded(pThis);
    return ret;
}

using ApplyTaskbarTooltipPlacement_t = void(__cdecl*)(
    ToolTip const& toolTip,
    int taskbarLocation,
    winrt::Windows::Foundation::Size primarySize,
    winrt::Windows::Foundation::Size secondarySize,
    bool flag1,
    bool flag2);
ApplyTaskbarTooltipPlacement_t ApplyTaskbarTooltipPlacement_Original;

void __cdecl ApplyTaskbarTooltipPlacement_Hook(
    ToolTip const& toolTip,
    int taskbarLocation,
    winrt::Windows::Foundation::Size primarySize,
    winrt::Windows::Foundation::Size secondarySize,
    bool flag1,
    bool flag2) {
    HookScope hookScope;

    ApplyTaskbarTooltipPlacement_Original(
        toolTip, taskbarLocation, primarySize, secondarySize, flag1, flag2);

    // Change only the outer corner radius of taskbar ToolTips.
    if (!g_unloading) {
        ApplyTaskbarToolTipCornerRadius(toolTip);
    }
}

HMODULE GetTaskbarViewModuleHandle() {
    HMODULE module = GetModuleHandle(L"Taskbar.View.dll");
    if (!module) {
        module = GetModuleHandle(L"ExplorerExtensions.dll");
    }
    return module;
}

void ReassertFramePropertiesOnCurrentThread() {
    if (g_unloading) {
        return;
    }

    DWORD threadId = GetCurrentThreadId();
    struct ReassertTarget {
        winrt::weak_ref<FrameworkElement> frame;
        winrt::weak_ref<Grid> rootGrid;
        winrt::weak_ref<FrameworkElement> tray;
        std::vector<SavedTaskbarAncestorHeight> savedAncestorHeights;
        std::vector<SavedVerticalLayout> savedVerticalLayouts;
        HWND taskbarWnd = nullptr;
    };
    std::vector<ReassertTarget> targets;
    {
        std::lock_guard<std::mutex> lock(g_appliedMutex);
        if (!g_appliedTaskbarStates) {
            return;
        }
        for (auto& applied : *g_appliedTaskbarStates) {
            if (applied.threadId == threadId) {
                targets.push_back({
                    applied.frame,
                    applied.rootGrid,
                    applied.tray,
                    applied.savedAncestorHeights,
                    applied.savedVerticalLayouts,
                    applied.taskbarWnd,
                });
            }
        }
    }

    bool needsRegionSync = false;

    for (auto& target : targets) {
        auto frame = target.frame.get();
        if (!frame) {
            continue;
        }

        try {
            const int taskbarWidthSetting = g_settingTaskbarWidth.load();
            const int taskbarAreaHeightSetting =
                g_settingTaskbarAreaHeight.load();
            const int floatMarginSetting = g_settingFloatMargin.load();

            HWND taskbarWnd = target.taskbarWnd;
            if (!taskbarWnd || !IsWindow(taskbarWnd)) {
                taskbarWnd = FindTaskbarWindowForFrame(frame);
            }
            if (taskbarAreaHeightSetting > 0) {
                EnsureTaskbarWindowHeight(taskbarWnd, taskbarAreaHeightSetting);
            }

            double scale = GetEffectiveScale(frame, taskbarWnd);
            double areaHeight = GetTaskbarAreaHeightDip(
                taskbarAreaHeightSetting, frame, taskbarWnd, scale);
            double floatMargin = GetFloatMarginDip(floatMarginSetting, scale);
            double barHeight = GetBarHeightDip(areaHeight, floatMargin);

            auto tray = target.tray.get();
            bool needFullApply = !tray && FindTaskbarTray(frame) != nullptr;
            if (!needFullApply && tray && areaHeight > 0 && barHeight > 0) {
                for (auto const& saved : target.savedVerticalLayouts) {
                    if (saved.element.get() == tray &&
                        !std::isnan(saved.targetHeight) &&
                        !NearlyEqual(saved.targetHeight, barHeight, 0.5)) {
                        needFullApply = true;
                        break;
                    }
                }
            }
            if (needFullApply) {
                ApplyToFrame(frame, taskbarWnd);
                continue;
            }

            if (taskbarWidthSetting > 0) {
                double pillWidth = GetTaskbarWidthDip(
                    taskbarWidthSetting, frame, taskbarWnd, scale);
                frame.MinWidth(pillWidth);
                frame.MaxWidth(pillWidth);
                frame.HorizontalAlignment(HorizontalAlignment::Center);
                if (auto rootGrid = target.rootGrid.get()) {
                    rootGrid.MinWidth(pillWidth);
                    rootGrid.MaxWidth(pillWidth);
                    rootGrid.Width(pillWidth);
                    rootGrid.HorizontalAlignment(HorizontalAlignment::Center);
                }
            }

            frame.HorizontalAlignment(HorizontalAlignment::Center);
            frame.Margin(Thickness{0, 0, 0, 0});

            if (taskbarAreaHeightSetting > 0 && scale > 0) {
                frame.MaxHeight(std::numeric_limits<double>::infinity());
                double frameHeightDip =
                    GetFrameHeightDip(taskbarAreaHeightSetting, scale);
                if (frameHeightDip > 0) {
                    frame.Height(frameHeightDip);
                    // Explorer's frame height update can also shrink the
                    // containing Border/ScrollViewer back to 48 DIP.
                    for (auto const& saved : target.savedAncestorHeights) {
                        if (auto ancestor = saved.element.get()) {
                            ancestor.Height(frameHeightDip);
                            if (saved.alignToBottom) {
                                ancestor.VerticalAlignment(
                                    VerticalAlignment::Bottom);
                            }
                        }
                    }
                }
                frame.VerticalAlignment(VerticalAlignment::Bottom);
            }

            if (areaHeight > 0 && barHeight > 0) {
                if (auto rootGrid = target.rootGrid.get()) {
                    rootGrid.Height(barHeight);
                    rootGrid.VerticalAlignment(VerticalAlignment::Bottom);
                    rootGrid.Margin(Thickness{0, 0, 0, floatMargin});
                }

                if (tray) {
                    const bool trayInsideFrame =
                        IsVisualDescendantOf(tray, frame);
                    const bool trayIsSibling =
                        !trayInsideFrame && IsVisualSiblingOf(tray, frame);
                    tray.Height(barHeight);
                    tray.VerticalAlignment(VerticalAlignment::Top);
                    if (trayIsSibling) {
                        double gapDip = GetTrayGapDip(taskbarWidthSetting,
                                                      frame, tray, taskbarWnd,
                                                      scale);
                        tray.Margin(Thickness{0, 0, gapDip, 0});
                    } else if (trayInsideFrame) {
                        Thickness trayMargin = tray.Margin();
                        if (std::abs(trayMargin.Left) > 0.05 ||
                            std::abs(trayMargin.Right) > 0.05) {
                            trayMargin.Left = 0;
                            trayMargin.Right = 0;
                            tray.Margin(trayMargin);
                        }
                    }
                }

                for (auto const& saved : target.savedVerticalLayouts) {
                    ApplyVerticalLayoutTarget(saved);
                }
            }

            if (taskbarAreaHeightSetting > 0 && scale > 0) {
                frame.InvalidateMeasure();
                frame.UpdateLayout();
            }
            needsRegionSync = true;
        } catch (...) {
        }
    }

    if (needsRegionSync) {
        ScheduleRegionSyncAfterLayout();
    }
}

using TaskbarController_UpdateFrameHeight_t = void(WINAPI*)(void* pThis);
TaskbarController_UpdateFrameHeight_t
    TaskbarController_UpdateFrameHeight_Original;
void WINAPI TaskbarController_UpdateFrameHeight_Hook(void* pThis) {
    HookScope hookScope;

    TaskbarController_UpdateFrameHeight_Original(pThis);
    ReassertFramePropertiesOnCurrentThread();
}

using TaskListButton_OnApplyTemplate_t = int(WINAPI*)(void* pThis);
TaskListButton_OnApplyTemplate_t TaskListButton_OnApplyTemplate_Original;
int WINAPI TaskListButton_OnApplyTemplate_Hook(void* pThis) {
    HookScope hookScope;

    int ret = TaskListButton_OnApplyTemplate_Original(pThis);
    if (!g_unloading && pThis) {
        try {
            FrameworkElement button = nullptr;
            static_cast<IUnknown*>(pThis)
                ->QueryInterface(winrt::guid_of<FrameworkElement>(),
                                 winrt::put_abi(button));
            if (button) {
                RefreshTaskButtonVisuals(button);
            }
        } catch (...) {
        }
    }
    return ret;
}

using TaskListButton_OnLoaded_t =
    void(WINAPI*)(void* pThis,
                  winrt::Windows::Foundation::IInspectable const* sender,
                  void* args);
TaskListButton_OnLoaded_t TaskListButton_OnLoaded_Original;
void WINAPI TaskListButton_OnLoaded_Hook(
    void* pThis,
    winrt::Windows::Foundation::IInspectable const* sender,
    void* args) {
    HookScope hookScope;

    TaskListButton_OnLoaded_Original(pThis, sender, args);
    if (!g_unloading && sender && *sender) {
        try {
            if (auto button = sender->try_as<FrameworkElement>()) {
                RefreshTaskButtonVisuals(button);
            }
        } catch (...) {
        }
    }
}

using TaskListButton_OnPointerEntered_t = int(WINAPI*)(void* pThis, void* args);
TaskListButton_OnPointerEntered_t TaskListButton_OnPointerEntered_Original;
int WINAPI TaskListButton_OnPointerEntered_Hook(void* pThis, void* args) {
    HookScope hookScope;

    int ret = TaskListButton_OnPointerEntered_Original(pThis, args);
    if (!g_unloading && pThis) {
        try {
            FrameworkElement button = nullptr;
            static_cast<IUnknown*>(pThis)
                ->QueryInterface(winrt::guid_of<FrameworkElement>(),
                                 winrt::put_abi(button));
            if (button) {
                RefreshTaskButtonVisuals(button);
            }
        } catch (...) {
        }
    }
    return ret;
}

using TaskListButton_put_IsMultiWindow_t = int(WINAPI*)(void* pThis,
                                                        bool value);
TaskListButton_put_IsMultiWindow_t TaskListButton_put_IsMultiWindow_Original;
int WINAPI TaskListButton_put_IsMultiWindow_Hook(void* pThis, bool value) {
    HookScope hookScope;

    int ret = TaskListButton_put_IsMultiWindow_Original(pThis, value);
    if (!g_unloading && pThis) {
        try {
            FrameworkElement button = nullptr;
            static_cast<IUnknown*>(pThis)
                ->QueryInterface(winrt::guid_of<FrameworkElement>(),
                                 winrt::put_abi(button));
            if (button) {
                RefreshTaskButtonVisuals(button);
            }
        } catch (...) {
        }
    }
    return ret;
}

using TaskListButton_put_IsRunning_t = int(WINAPI*)(void* pThis, bool value);
TaskListButton_put_IsRunning_t TaskListButton_put_IsRunning_Original;
int WINAPI TaskListButton_put_IsRunning_Hook(void* pThis, bool value) {
    HookScope hookScope;

    int ret = TaskListButton_put_IsRunning_Original(pThis, value);
    if (!g_unloading && pThis) {
        try {
            FrameworkElement button = nullptr;
            static_cast<IUnknown*>(pThis)
                ->QueryInterface(winrt::guid_of<FrameworkElement>(),
                                 winrt::put_abi(button));
            if (button) {
                RefreshTaskButtonVisuals(button);
            }
        } catch (...) {
        }
    }
    return ret;
}

bool HookTaskbarViewDllSymbols(HMODULE module) {
    // Taskbar.View.dll, ExplorerExtensions.dll
    WindhawkUtils::SYMBOL_HOOK hooks[] = {
        {
            {
                LR"(public: virtual int __cdecl winrt::impl::produce<struct winrt::Taskbar::implementation::TaskbarFrame,struct winrt::Windows::UI::Xaml::IFrameworkElementOverrides>::MeasureOverride(struct winrt::Windows::Foundation::Size,struct winrt::Windows::Foundation::Size *))",
            },
            &TaskbarFrame_MeasureOverride_Original,
            TaskbarFrame_MeasureOverride_Hook,
        },
        {
            {
                LR"(public: virtual int __cdecl winrt::impl::produce<struct winrt::Taskbar::implementation::TaskbarFrame,struct winrt::Windows::UI::Xaml::IFrameworkElementOverrides>::OnApplyTemplate(void))",
                LR"(public: void __cdecl winrt::Taskbar::implementation::TaskbarFrame::OnApplyTemplate(void))",
            },
            &TaskbarFrame_OnApplyTemplate_Original,
            TaskbarFrame_OnApplyTemplate_Hook,
            true,
        },
        {
            {
                LR"(private: void __cdecl winrt::Taskbar::implementation::TaskbarFrame::OnLoaded(struct winrt::Windows::Foundation::IInspectable const &,struct winrt::Windows::UI::Xaml::RoutedEventArgs const &))",
            },
            &TaskbarFrame_OnLoaded_Original,
            TaskbarFrame_OnLoaded_Hook,
            true,
        },
        {
            {
                LR"(public: virtual int __cdecl winrt::impl::produce<struct winrt::Taskbar::implementation::TaskbarFrame,struct winrt::Windows::UI::Xaml::Controls::IControlOverrides>::OnPointerMoved(void *))",
            },
            &TaskbarFrame_OnPointerMoved_Original,
            TaskbarFrame_OnPointerMoved_Hook,
            true,
        },
        {
            {
                LR"(private: void __cdecl winrt::Taskbar::implementation::TaskbarController::UpdateFrameHeight(void))",
            },
            &TaskbarController_UpdateFrameHeight_Original,
            TaskbarController_UpdateFrameHeight_Hook,
            true,
        },
        {
            {
                LR"(void __cdecl TaskbarLocationHelpers::ApplyTaskbarTooltipPlacement(struct winrt::Windows::UI::Xaml::Controls::ToolTip const &,enum winrt::WindowsUdk::UI::Shell::TaskbarLocation,struct winrt::Windows::Foundation::Size,struct winrt::Windows::Foundation::Size,bool,bool))",
            },
            &ApplyTaskbarTooltipPlacement_Original,
            ApplyTaskbarTooltipPlacement_Hook,
            true,
        },
        {
            {
                LR"(public: virtual int __cdecl winrt::impl::produce<struct winrt::Taskbar::implementation::TaskListButton,struct winrt::Windows::UI::Xaml::IFrameworkElementOverrides>::OnApplyTemplate(void))",
            },
            &TaskListButton_OnApplyTemplate_Original,
            TaskListButton_OnApplyTemplate_Hook,
            true,
        },
        {
            {
                LR"(private: void __cdecl winrt::Taskbar::implementation::TaskListButton::OnLoaded(struct winrt::Windows::Foundation::IInspectable const &,struct winrt::Windows::UI::Xaml::RoutedEventArgs const &))",
            },
            &TaskListButton_OnLoaded_Original,
            TaskListButton_OnLoaded_Hook,
            true,
        },
        {
            {
                LR"(public: virtual int __cdecl winrt::impl::produce<struct winrt::Taskbar::implementation::TaskListButton,struct winrt::Windows::UI::Xaml::Controls::IControlOverrides>::OnPointerEntered(void *))",
            },
            &TaskListButton_OnPointerEntered_Original,
            TaskListButton_OnPointerEntered_Hook,
            true,
        },
        {
            {
                LR"(public: virtual int __cdecl winrt::impl::produce<struct winrt::Taskbar::implementation::TaskListButton,struct winrt::Taskbar::ITaskListButton>::put_IsMultiWindow(bool))",
            },
            &TaskListButton_put_IsMultiWindow_Original,
            TaskListButton_put_IsMultiWindow_Hook,
            true,
        },
        {
            {
                LR"(public: virtual int __cdecl winrt::impl::produce<struct winrt::Taskbar::implementation::TaskListButton,struct winrt::Taskbar::ITaskListButton>::put_IsRunning(bool))",
            },
            &TaskListButton_put_IsRunning_Original,
            TaskListButton_put_IsRunning_Hook,
            true,
        },
    };

    if (!HookSymbols(module, hooks, ARRAYSIZE(hooks))) {
        Wh_Log(L"HookSymbols failed");
        return false;
    }

    return true;
}

bool HookSystemTrayDllSymbols(HMODULE module);

using LoadLibraryExW_t = decltype(&LoadLibraryExW);
LoadLibraryExW_t LoadLibraryExW_Original;

HMODULE WINAPI LoadLibraryExW_Hook(LPCWSTR lpLibFileName,
                                   HANDLE hFile,
                                   DWORD dwFlags) {
    HookScope hookScope;

    HMODULE module = LoadLibraryExW_Original(lpLibFileName, hFile, dwFlags);
    if (!module || g_unloading ||
        (g_taskbarViewDllLoaded && g_systemTrayDllLoaded)) {
        return module;
    }

    if (!g_taskbarViewDllLoaded && GetTaskbarViewModuleHandle() == module) {
        if (!g_taskbarViewDllLoaded.exchange(true)) {
            if (HookTaskbarViewDllSymbols(module)) {
                Wh_ApplyHookOperations();
                ScheduleTaskbarLayoutCalibration();
            }
        }
    }

    if (!g_systemTrayDllLoaded && GetModuleHandle(L"SystemTray.dll") == module) {
        if (!g_systemTrayDllLoaded.exchange(true)) {
            if (HookSystemTrayDllSymbols(module)) {
                Wh_ApplyHookOperations();
                ScheduleTaskbarLayoutCalibration();
            }
        }
    }

    return module;
}

struct ForEachTaskbarWindowContext {
    void (*proc)(HWND);
};

BOOL CALLBACK ForEachTaskbarWindowEnumProc(HWND hWnd, LPARAM lParam) {
    auto context = reinterpret_cast<ForEachTaskbarWindowContext*>(lParam);

    DWORD processId = 0;
    WCHAR className[64];
    if (!GetWindowThreadProcessId(hWnd, &processId) ||
        processId != GetCurrentProcessId() ||
        !GetClassName(hWnd, className, ARRAYSIZE(className))) {
        return TRUE;
    }

    if (!IsTaskbarClassName(className)) {
        return TRUE;
    }

    context->proc(hWnd);
    return TRUE;
}

void ForEachTaskbarWindow(void (*proc)(HWND)) {
    ForEachTaskbarWindowContext context{proc};
    EnumWindows(ForEachTaskbarWindowEnumProc,
                reinterpret_cast<LPARAM>(&context));
}

struct FindFirstTaskbarWindowContext {
    HWND result;
};

BOOL CALLBACK FindFirstTaskbarWindowEnumProc(HWND hWnd, LPARAM lParam) {
    auto context = reinterpret_cast<FindFirstTaskbarWindowContext*>(lParam);

    DWORD processId = 0;
    WCHAR className[64];
    if (!GetWindowThreadProcessId(hWnd, &processId) ||
        processId != GetCurrentProcessId() ||
        !GetClassName(hWnd, className, ARRAYSIZE(className)) ||
        !IsTaskbarClassName(className)) {
        return TRUE;
    }

    context->result = hWnd;
    return FALSE;
}

HWND FindFirstTaskbarWindow() {
    FindFirstTaskbarWindowContext context{nullptr};
    EnumWindows(FindFirstTaskbarWindowEnumProc,
                reinterpret_cast<LPARAM>(&context));
    return context.result;
}

void KickTaskbarRelayout() {
    ForEachTaskbarWindow([](HWND hWnd) {
        SendMessageTimeoutW(hWnd, WM_SETTINGCHANGE, SPI_SETLOGICALDPIOVERRIDE,
                            0, SMTO_ABORTIFHUNG | SMTO_NORMAL, 1000, nullptr);
    });
}

bool RunFromWindowThread(HWND hWnd,
                         RunFromWindowThreadProc_t proc,
                         PVOID procParam) {
    static const UINT runFromWindowThreadRegisteredMsg =
        RegisterWindowMessage(L"Windhawk_RunFromWindowThread_" WH_MOD_ID);
    struct RunFromWindowThreadContext {
        RunFromWindowThreadProc_t proc;
        PVOID procParam;
    };

    if (!hWnd || !IsWindow(hWnd)) {
        return false;
    }

    DWORD threadId = GetWindowThreadProcessId(hWnd, nullptr);
    if (threadId == 0) {
        return false;
    }

    if (threadId == GetCurrentThreadId()) {
        proc(procParam);
        return true;
    }

    HHOOK hook = SetWindowsHookEx(
        WH_CALLWNDPROC,
        [](int nCode, WPARAM wParam, LPARAM lParam) -> LRESULT {
            if (nCode == HC_ACTION) {
                const CWPSTRUCT* cwp = (const CWPSTRUCT*)lParam;
                if (cwp->message == runFromWindowThreadRegisteredMsg) {
                    auto* context =
                        reinterpret_cast<RunFromWindowThreadContext*>(
                            cwp->lParam);
                    context->proc(context->procParam);
                }
            }
            return CallNextHookEx(nullptr, nCode, wParam, lParam);
        },
        nullptr, threadId);
    if (!hook) {
        return false;
    }

    RunFromWindowThreadContext context{proc, procParam};
    SendMessage(hWnd, runFromWindowThreadRegisteredMsg, 0,
                reinterpret_cast<LPARAM>(&context));

    UnhookWindowsHookEx(hook);
    return true;
}

using PositionContextMenuPopup_t = void(WINAPI*)(void const* popup,
                                                 Grid const* anchorGrid,
                                                 double layoutParameter1,
                                                 int taskbarLocation,
                                                 double layoutParameter2);
PositionContextMenuPopup_t PositionContextMenuPopup_Original;
void WINAPI PositionContextMenuPopup_Hook(void const* popup,
                                          Grid const* anchorGrid,
                                          double layoutParameter1,
                                          int taskbarLocation,
                                          double layoutParameter2) {
    HookScope hookScope;

    PositionContextMenuPopup_Original(popup, anchorGrid, layoutParameter1,
                                      taskbarLocation, layoutParameter2);

    if (g_unloading || taskbarLocation != 3 || !popup || !anchorGrid ||
        !*anchorGrid) {
        return;
    }

    try {
        auto popupObject =
            *static_cast<winrt::Windows::UI::Xaml::Controls::Primitives::
                             Popup const*>(popup);
        if (!popupObject) {
            return;
        }

        double menuWidthDip = 0.0;
        double menuHeightDip = 0.0;
        if (auto child = popupObject.Child()) {
            if (auto childElement = child.try_as<FrameworkElement>()) {
                menuWidthDip = childElement.ActualWidth();
                menuHeightDip = childElement.ActualHeight();
            }
        }

        XamlRoot xamlRoot = (*anchorGrid).XamlRoot();
        if (!xamlRoot) {
            return;
        }
        HWND taskbarWnd = FindTaskbarWindowForXamlRoot(xamlRoot);
        if (!taskbarWnd) {
            return;
        }
        double scale = GetTaskbarWindowScale(taskbarWnd);
        if (scale <= 0) {
            scale = 1.0;
        }
        HWND islandHwnd = FindIslandWindow(taskbarWnd);
        if (menuWidthDip <= 1.0 || menuHeightDip <= 1.0 || !islandHwnd) {
            return;
        }

        UIElement contentElement = nullptr;
        if (auto root = xamlRoot.Content()) {
            contentElement = root.try_as<UIElement>();
        }
        winrt::Windows::Foundation::Rect anchorRect{};
        if (!contentElement ||
            !TryGetElementRectInContent(*anchorGrid, contentElement,
                                        anchorRect)) {
            return;
        }

        POINT islandOrigin{};
        if (!ClientToScreen(islandHwnd, &islandOrigin)) {
            return;
        }

        auto pointInsideAnchor = [&](POINT pt, double& outDipX) {
            double dipX = (pt.x - islandOrigin.x) / scale;
            double dipY = (pt.y - islandOrigin.y) / scale;
            if (dipX >= anchorRect.X &&
                dipX <= anchorRect.X + anchorRect.Width &&
                dipY >= anchorRect.Y &&
                dipY <= anchorRect.Y + anchorRect.Height) {
                outDipX = dipX;
                return true;
            }
            return false;
        };

        double cursorDipX = 0.0;
        const DWORD msgPos = GetMessagePos();
        POINT msgPt{
            GET_X_LPARAM(msgPos),
            GET_Y_LPARAM(msgPos),
        };
        if (!pointInsideAnchor(msgPt, cursorDipX)) {
            POINT cursor{};
            if (!GetCursorPos(&cursor) ||
                !pointInsideAnchor(cursor, cursorDipX)) {
                return;
            }
        }
        popupObject.HorizontalOffset(cursorDipX - menuWidthDip / 2.0);
        popupObject.VerticalOffset(-(menuHeightDip + 4.0));
    } catch (...) {
    }
}

using IconView_OnApplyTemplate_t = int(WINAPI*)(void* pThis);
IconView_OnApplyTemplate_t IconView_OnApplyTemplate_Original;
int WINAPI IconView_OnApplyTemplate_Hook(void* pThis) {
    HookScope hookScope;

    int ret = IconView_OnApplyTemplate_Original(pThis);
    if (!g_unloading && pThis) {
        try {
            FrameworkElement iconView = nullptr;
            static_cast<IUnknown*>(pThis)
                ->QueryInterface(winrt::guid_of<FrameworkElement>(),
                                 winrt::put_abi(iconView));
            if (iconView) {
                RefreshTrayIconHoverShapes(iconView);
            }
        } catch (...) {
        }
    }
    return ret;
}

using NotifyIconView_OnLoaded_t =
    void(WINAPI*)(void* pThis,
                  winrt::Windows::Foundation::IInspectable const* sender,
                  void* args);
NotifyIconView_OnLoaded_t NotifyIconView_OnLoaded_Original;
void WINAPI NotifyIconView_OnLoaded_Hook(
    void* pThis,
    winrt::Windows::Foundation::IInspectable const* sender,
    void* args) {
    HookScope hookScope;

    NotifyIconView_OnLoaded_Original(pThis, sender, args);
    if (!g_unloading && sender && *sender) {
        try {
            if (auto iconView = sender->try_as<FrameworkElement>()) {
                RefreshTrayIconHoverShapes(iconView);
            }
        } catch (...) {
        }
    }
}

using NotifyIconView_OnPointerEntered_t =
    void(WINAPI*)(void* pThis,
                  winrt::Windows::Foundation::IInspectable const* sender,
                  void* args);
NotifyIconView_OnPointerEntered_t NotifyIconView_OnPointerEntered_Original;
void WINAPI NotifyIconView_OnPointerEntered_Hook(
    void* pThis,
    winrt::Windows::Foundation::IInspectable const* sender,
    void* args) {
    HookScope hookScope;

    NotifyIconView_OnPointerEntered_Original(pThis, sender, args);
    if (!g_unloading && sender && *sender) {
        try {
            if (auto iconView = sender->try_as<FrameworkElement>()) {
                RefreshTrayIconHoverShapes(iconView);
            }
        } catch (...) {
        }
    }
}

double GetDragDropIslandScale(HWND hwnd,
                              HWND islandHwnd,
                              XamlRoot const& xamlRoot) {
    double scale = 0.0;
    if (xamlRoot) {
        try {
            scale = xamlRoot.RasterizationScale();
        } catch (...) {
        }
    }
    if (scale <= 0 && IsTaskbarWindowClass(hwnd)) {
        const DWORD currentThreadId = GetCurrentThreadId();
        FrameworkElement frame = nullptr;
        {
            std::lock_guard<std::mutex> lock(g_appliedMutex);
            if (g_appliedTaskbarStates) {
                for (auto const& applied : *g_appliedTaskbarStates) {
                    if (applied.threadId == currentThreadId &&
                        applied.taskbarWnd == hwnd) {
                        frame = applied.frame.get();
                        if (frame) {
                            break;
                        }
                    }
                }
            }
        }
        if (frame) {
            try {
                if (auto frameXamlRoot = frame.XamlRoot()) {
                    scale = frameXamlRoot.RasterizationScale();
                }
            } catch (...) {
            }
        }
    }
    if (scale <= 0 && islandHwnd) {
        scale = GetTaskbarWindowScale(islandHwnd);
    }
    if (scale <= 0 && hwnd) {
        scale = GetTaskbarWindowScale(hwnd);
    }
    return scale;
}

using DragDropManager_ElementPointToScreenPoint_t = POINT*(WINAPI*)(
    void* pThis,
    POINT* outPoint,
    void const* iconView,
    HWND hwnd,
    winrt::Windows::UI::Xaml::Input::PointerRoutedEventArgs const* args);
DragDropManager_ElementPointToScreenPoint_t
    DragDropManager_ElementPointToScreenPoint_Original;
POINT* WINAPI DragDropManager_ElementPointToScreenPoint_Hook(
    void* pThis,
    POINT* outPoint,
    void const* iconView,
    HWND hwnd,
    winrt::Windows::UI::Xaml::Input::PointerRoutedEventArgs const* args) {
    HookScope hookScope;

    POINT* result = DragDropManager_ElementPointToScreenPoint_Original(
        pThis, outPoint, iconView, hwnd, args);
    if (g_unloading || !result || !hwnd || !IsWindow(hwnd) || !args ||
        !*args) {
        return result;
    }

    try {
        HWND islandHwnd = FindIslandWindow(hwnd);
        if (!islandHwnd || !IsWindow(islandHwnd)) {
            islandHwnd = hwnd;
        }

        POINT islandOrigin{0, 0};
        if (!ClientToScreen(islandHwnd, &islandOrigin)) {
            return result;
        }

        const double scale =
            GetDragDropIslandScale(hwnd, islandHwnd, nullptr);
        if (!(scale > 0)) {
            return result;
        }

        auto pointerPoint = (*args).GetCurrentPoint(nullptr);
        if (!pointerPoint) {
            return result;
        }
        const auto pos = pointerPoint.Position();
        if (!std::isfinite(pos.X) || !std::isfinite(pos.Y)) {
            return result;
        }

        result->x =
            islandOrigin.x + static_cast<int>(std::lround(pos.X * scale));
        result->y =
            islandOrigin.y + static_cast<int>(std::lround(pos.Y * scale));
    } catch (...) {
    }

    return result;
}

using DragDropManager_ScreenRectForElement_t = RECT*(WINAPI*)(
    void* pThis,
    RECT* outRect,
    FrameworkElement const* element,
    HWND hwnd);
DragDropManager_ScreenRectForElement_t
    DragDropManager_ScreenRectForElement_Original;
RECT* WINAPI DragDropManager_ScreenRectForElement_Hook(
    void* pThis,
    RECT* outRect,
    FrameworkElement const* element,
    HWND hwnd) {
    HookScope hookScope;

    RECT* result = DragDropManager_ScreenRectForElement_Original(
        pThis, outRect, element, hwnd);
    if (g_unloading || !result || !element || !*element || !hwnd ||
        !IsWindow(hwnd)) {
        return result;
    }

    try {
        HWND islandHwnd = FindIslandWindow(hwnd);
        if (!islandHwnd || !IsWindow(islandHwnd)) {
            islandHwnd = hwnd;
        }

        POINT islandOrigin{0, 0};
        if (!ClientToScreen(islandHwnd, &islandOrigin)) {
            return result;
        }

        XamlRoot xamlRoot = (*element).XamlRoot();
        const double scale =
            GetDragDropIslandScale(hwnd, islandHwnd, xamlRoot);
        if (!(scale > 0)) {
            return result;
        }

        const double width = (*element).ActualWidth();
        const double height = (*element).ActualHeight();
        if (!(width > 0) || !(height > 0)) {
            return result;
        }

        const auto bounds =
            (*element)
                .TransformToVisual(nullptr)
                .TransformBounds({0.0f, 0.0f, static_cast<float>(width),
                                  static_cast<float>(height)});
        if (!(bounds.Width > 0) || !(bounds.Height > 0)) {
            return result;
        }

        RECT candidate{
            islandOrigin.x +
                static_cast<int>(std::lround(bounds.X * scale)),
            islandOrigin.y +
                static_cast<int>(std::lround(bounds.Y * scale)),
            islandOrigin.x +
                static_cast<int>(
                    std::lround((bounds.X + bounds.Width) * scale)),
            islandOrigin.y +
                static_cast<int>(
                    std::lround((bounds.Y + bounds.Height) * scale)),
        };
        if (candidate.right > candidate.left &&
            candidate.bottom > candidate.top) {
            *result = candidate;
        }
    } catch (...) {
    }

    return result;
}

bool HookSystemTrayDllSymbols(HMODULE module) {
    WindhawkUtils::SYMBOL_HOOK systemTrayDllHooks[] = {
        {
            {
                LR"(private: struct tagPOINT __cdecl winrt::SystemTray::implementation::DragDropManager::ElementPointToScreenPoint(struct winrt::SystemTray::implementation::NotifyIconView const &,struct HWND__ *,struct winrt::Windows::UI::Xaml::Input::PointerRoutedEventArgs const &))",
            },
            &DragDropManager_ElementPointToScreenPoint_Original,
            DragDropManager_ElementPointToScreenPoint_Hook,
            true,
        },
        {
            {
                LR"(private: struct tagRECT __cdecl winrt::SystemTray::implementation::DragDropManager::ScreenRectForElement(struct winrt::Windows::UI::Xaml::FrameworkElement const &,struct HWND__ *))",
            },
            &DragDropManager_ScreenRectForElement_Original,
            DragDropManager_ScreenRectForElement_Hook,
            true,
        },
        {
            {
                LR"(void __cdecl ContextMenuPositionHelper::PositionContextMenuPopup(struct winrt::Windows::UI::Xaml::Controls::Primitives::Popup const &,struct winrt::Windows::UI::Xaml::Controls::Grid const &,double,enum winrt::WindowsUdk::UI::Shell::TaskbarLocation,double))",
                LR"(public: static void __cdecl ContextMenuPositionHelper::PositionContextMenuPopup(struct winrt::Windows::UI::Xaml::Controls::Primitives::Popup const &,struct winrt::Windows::UI::Xaml::Controls::Grid const &,double,enum winrt::WindowsUdk::UI::Shell::TaskbarLocation,double))",
            },
            &PositionContextMenuPopup_Original,
            PositionContextMenuPopup_Hook,
            true,
        },
        {
            {
                LR"(public: virtual int __cdecl winrt::impl::produce<struct winrt::SystemTray::implementation::IconView,struct winrt::Windows::UI::Xaml::IFrameworkElementOverrides>::OnApplyTemplate(void))",
            },
            &IconView_OnApplyTemplate_Original,
            IconView_OnApplyTemplate_Hook,
            true,
        },
        {
            {
                LR"(private: void __cdecl winrt::SystemTray::implementation::NotifyIconView::OnLoaded(struct winrt::Windows::Foundation::IInspectable const &,struct winrt::Windows::UI::Xaml::RoutedEventArgs const &))",
            },
            &NotifyIconView_OnLoaded_Original,
            NotifyIconView_OnLoaded_Hook,
            true,
        },
        {
            {
                LR"(private: void __cdecl winrt::SystemTray::implementation::NotifyIconView::OnPointerEntered(struct winrt::Windows::Foundation::IInspectable const &,struct winrt::Windows::UI::Xaml::Input::PointerRoutedEventArgs const &))",
            },
            &NotifyIconView_OnPointerEntered_Original,
            NotifyIconView_OnPointerEntered_Hook,
            true,
        },
    };

    if (!HookSymbols(module, systemTrayDllHooks,
                     ARRAYSIZE(systemTrayDllHooks))) {
        Wh_Log(L"HookSymbols failed for SystemTray.dll");
        return false;
    }

    return true;
}

void KickTaskbarHeightUpdate() {
    ForEachTaskbarWindow([](HWND hWnd) {
        HWND rebarWnd =
            FindWindowExW(hWnd, nullptr, L"ReBarWindow32", nullptr);
        if (!rebarWnd) {
            return;
        }

        HWND taskSwitchWnd =
            FindWindowExW(rebarWnd, nullptr, L"MSTaskSwWClass", nullptr);
        if (taskSwitchWnd) {
            SendMessageW(taskSwitchWnd, 0x452, 3, 0);
        }
    });
}

void ApplyToAllTaskbarsNow() {
    ForEachTaskbarWindow([](HWND hWnd) {
        RunFromWindowThread(hWnd, ApplyNowOnTaskbarThread, hWnd);
    });
}

void ReapplyOnCurrentThread(PVOID) {
    DWORD threadId = GetCurrentThreadId();
    struct ReapplyTarget {
        winrt::weak_ref<FrameworkElement> frame;
        HWND taskbarWnd = nullptr;
    };
    std::vector<ReapplyTarget> targets;

    {
        std::lock_guard<std::mutex> lock(g_appliedMutex);
        if (!g_appliedTaskbarStates) {
            return;
        }
        for (auto const& applied : *g_appliedTaskbarStates) {
            if (applied.threadId == threadId) {
                targets.push_back({applied.frame, applied.taskbarWnd});
            }
        }
    }

    for (auto const& target : targets) {
        if (auto element = target.frame.get()) {
            try {
                ApplyToFrame(element, target.taskbarWnd);
            } catch (...) {
            }
        }
    }
}

void RestoreOnCurrentThread(PVOID) {
    DWORD threadId = GetCurrentThreadId();
    RestoreTaskbarToolTipCornerRadiiOnCurrentThread();
    std::vector<AppliedTaskbarState> pending;

    {
        std::lock_guard<std::mutex> lock(g_appliedMutex);
        if (!g_appliedTaskbarStates) {
            return;
        }
        auto& appliedStates = *g_appliedTaskbarStates;
        for (auto it = appliedStates.begin(); it != appliedStates.end();) {
            if (it->threadId == threadId) {
                pending.push_back(std::move(*it));
                it = appliedStates.erase(it);
            } else {
                ++it;
            }
        }
    }

    std::vector<AppliedTaskbarState> failed;
    for (auto& applied : pending) {
        bool restored = false;
        try {
            restored = RestoreFrame(applied);
        } catch (...) {
        }

        if (!restored) {
            failed.push_back(std::move(applied));
        }
    }

    if (!failed.empty() && !g_unloading) {
        std::lock_guard<std::mutex> lock(g_appliedMutex);
        if (!g_appliedTaskbarStates) {
            return;
        }
        for (auto& applied : failed) {
            g_appliedTaskbarStates->push_back(std::move(applied));
        }
    }
}

void ReleaseAppliedTaskbarStatesOnCurrentThread(PVOID) {
    const DWORD threadId = GetCurrentThreadId();
    RestoreTaskbarToolTipCornerRadiiOnCurrentThread();
    std::vector<AppliedTaskbarState> pending;
    {
        std::lock_guard<std::mutex> lock(g_appliedMutex);
        if (g_appliedTaskbarStates) {
            auto& appliedStates = *g_appliedTaskbarStates;
            for (auto it = appliedStates.begin(); it != appliedStates.end();) {
                if (it->threadId == threadId) {
                    pending.push_back(std::move(*it));
                    it = appliedStates.erase(it);
                } else {
                    ++it;
                }
            }
        }
    }

    pending.clear();

    {
        std::lock_guard<std::mutex> lock(g_appliedMutex);
        if (g_appliedTaskbarStates && g_appliedTaskbarStates->empty()) {
            g_appliedTaskbarStates.reset();
        }
    }
}

void KickTaskbarAlignmentRefresh(bool wait = false) {
    if (wait) {
        ForEachTaskbarWindow([](HWND hWnd) {
            SendMessageW(hWnd, WM_SETTINGCHANGE, 0,
                         reinterpret_cast<LPARAM>(L"TraySettings"));
        });
    } else {
        ForEachTaskbarWindow([](HWND hWnd) {
            SendMessageTimeoutW(
                hWnd, WM_SETTINGCHANGE, 0,
                reinterpret_cast<LPARAM>(L"TraySettings"),
                SMTO_ABORTIFHUNG | SMTO_NORMAL, 1000, nullptr);
        });
    }
}

BOOL Wh_ModInit() {
    LoadSettings();

    g_hostKind = GetHostKind();

    // The Quick Settings panel is positioned by the process which hosts it, so
    // the mod is loaded into that process as well and adjusts the position
    // there. Only the taskbar process needs the separate MoveWindow path.
    if (g_hostKind == HostKind::ControlCenter) {
        WindhawkUtils::SetFunctionHook(SetWindowPos, SetWindowPos_Hook,
                                       &SetWindowPos_Original);
        return TRUE;
    }

    WindhawkUtils::SetFunctionHook(SetWindowPos, SetWindowPos_Hook,
                                   &SetWindowPos_Original);
    WindhawkUtils::SetFunctionHook(MoveWindow, MoveWindow_Hook,
                                   &MoveWindow_Original);

    if (!HookTaskbarDllSymbols()) {
        Wh_Log(L"Taskbar symbols are not available, the taskbar window won't "
               L"be found by the mod");
    }

    // The LoadLibraryExW hook is needed as long as one of the modules isn't
    // loaded yet, so that its symbols can be hooked when it is.
    bool delayLoadingNeeded = false;

    if (HMODULE systemTrayModule = GetModuleHandle(L"SystemTray.dll")) {
        g_systemTrayDllLoaded = true;
        HookSystemTrayDllSymbols(systemTrayModule);
    } else {
        delayLoadingNeeded = true;
    }

    if (HMODULE taskbarViewModule = GetTaskbarViewModuleHandle()) {
        g_taskbarViewDllLoaded = true;
        if (!HookTaskbarViewDllSymbols(taskbarViewModule)) {
            return FALSE;
        }
    } else {
        delayLoadingNeeded = true;
    }

    if (delayLoadingNeeded) {
        HMODULE kernelBaseModule = GetModuleHandle(L"kernelbase.dll");
        auto pKernelBaseLoadLibraryExW =
            (decltype(&LoadLibraryExW))GetProcAddress(kernelBaseModule,
                                                      "LoadLibraryExW");
        WindhawkUtils::SetFunctionHook(pKernelBaseLoadLibraryExW,
                                       LoadLibraryExW_Hook,
                                       &LoadLibraryExW_Original);
    }

    return TRUE;
}

void Wh_ModAfterInit() {
    if (g_hostKind == HostKind::ControlCenter) {
        return;
    }

    const bool forceLeft = g_settingForceLeftAlignedIcons.load();
    if (forceLeft) {
        KickTaskbarAlignmentRefresh();
    }

    ApplyToAllTaskbarsNow();
    KickTaskbarRelayout();
    KickTaskbarHeightUpdate();
    if (forceLeft) {
        ScheduleTaskbarLayoutCalibration();
    }

    InstallControlCenterHook();

    RepositionControlCenterWindows();
}

void Wh_ModSettingsChanged() {
    const bool prevForceLeft = g_settingForceLeftAlignedIcons.load();
    LoadSettings();
    const bool alignmentSettingChanged =
        g_settingForceLeftAlignedIcons.load() != prevForceLeft;
    g_settingsVersion.fetch_add(1);
    ResetLoggedFlags();

    if (g_hostKind == HostKind::ControlCenter) {
        return;
    }

    if (g_unloading) {
        return;
    }

    if (alignmentSettingChanged) {
        KickTaskbarAlignmentRefresh();
    }

    ForEachTaskbarWindow([](HWND hWnd) {
        RunFromWindowThread(hWnd, RestoreOnCurrentThread, nullptr);
    });

    ApplyToAllTaskbarsNow();
    KickTaskbarHeightUpdate();

    ForEachTaskbarWindow([](HWND hWnd) {
        RunFromWindowThread(hWnd, ReapplyOnCurrentThread, nullptr);
    });

    const int areaHeightPx = g_settingTaskbarAreaHeight.load();
    if (areaHeightPx > 0 || alignmentSettingChanged) {
        ScheduleTaskbarLayoutCalibration();
    }

    RepositionControlCenterWindows();
}

void Wh_ModBeforeUninit() {
    g_unloading = true;
    StopLayoutCalibrationTimer();

    if (g_hostKind == HostKind::ControlCenter) {
        return;
    }

    ForEachTaskbarWindow([](HWND hWnd) {
        RunFromWindowThread(hWnd, RestoreOnCurrentThread, nullptr);
    });

    if (HWND releaseTaskbarWnd = FindFirstTaskbarWindow()) {
        RunFromWindowThread(releaseTaskbarWnd,
                            ReleaseAppliedTaskbarStatesOnCurrentThread, nullptr);
    }

    if (g_settingForceLeftAlignedIcons.load()) {
        KickTaskbarAlignmentRefresh(true);
    }
    KickTaskbarRelayout();
    KickTaskbarHeightUpdate();
    RemoveControlCenterHook();
}

void Wh_ModUninit() {
    // Hooks are already removed at this point, but another thread may still be
    // running one of the hook functions, so wait for it to finish before the
    // mod's code is unloaded.
    while (g_hookCallCounter.load() > 0) {
        Sleep(100);
    }
}

// ==WindhawkMod==
// @id              taskbar-iphone-duo-status
// @name            iPhone Duo Style Taskbar Status Icon
// @name:zh-CN      iPhone Duo 风格任务栏融合状态图标
// @description     Combines Wi-Fi, battery, and volume tray icons into an iPhone Duo circular status indicator on Windows 11
// @description:zh-CN 将 Windows 11 任务栏的 Wi-Fi、电量和音量状态融合为一个 iPhone Duo 风格圆形图标
// @version         1.1.1
// @author          Song2770
// @github          https://github.com/Song2770
// @include         explorer.exe
// @architecture    x86-64
// @compilerOptions -lole32 -loleaut32 -lruntimeobject -lversion
// @license         MIT
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# iPhone Duo Style Taskbar Status Icon

![Taskbar icon](https://raw.githubusercontent.com/Song2770/taskbar-iphone-duo-status/main/docs/taskbar-icon.png)

Combines the Windows 11 Wi-Fi, sound, and battery quick settings indicators into one iPhone Duo-inspired circular status icon.

- **Upper 220-degree arc:** battery progress, with continuous volume as a fallback on systems without a battery.
- **Center:** three-level Wi-Fi signal, Ethernet, or an offline slash.
- **Lower gap:** four volume dots, shown as hollow rings while muted.
- **Native interaction:** Quick Settings opens on click, hover styling is retained, and scrolling still changes the system volume.
- **Hover refresh:** hovering requests a fresh status read and plays a short one-shot animation.
- **Customization:** overall size, ring thickness, track opacity, animation duration, or instant updates with animations disabled.
- **Unload:** XAML handlers and native property values are restored when the mod is disabled.

Windows 11 only. Supports both `Taskbar.View.dll` and the newer `SystemTray.dll` layout.

## 中文说明

将 Windows 11 任务栏右侧的 Wi-Fi、声音和电量状态融合为一个 iPhone Duo 风格圆形状态图标：

- **上半圆弧（220°）**：实时电量进度；无电池设备显示连续音量弧。
- **圆心区域**：三级 Wi-Fi 信号、有线以太网或断网斜杠。
- **下方缺口**：四档音量圆点，静音时显示为空心圆环。
- **原生交互**：保留快速设置点击、悬停样式和滚轮调节音量。
- **悬停刷新**：鼠标进入时重新读取状态，并播放一次短暂动画。
- **外观自定义**：可调整整体尺寸、圆环粗细、轨道透明度、动画时长，或关闭动画立即更新。

仅支持 Windows 11，兼容旧版 `Taskbar.View.dll` 与新版 `SystemTray.dll` / `Taskbar.TaskbarFrame`。
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- colorStyle: semantic
  $name: Color style
  $name:zh-CN: 配色模式
  $description: Semantic colors highlight charging, low battery, battery saver, mute, and offline states; monochrome follows the taskbar foreground color.
  $description:zh-CN: 语义色模式在充电、低电、省电、静音和断网时显示提示色；纯单色模式始终跟随任务栏前景色。
  $options:
  - semantic: Semantic colors
  - monochrome: Monochrome
  $options:zh-CN:
  - semantic: 语义色（默认）
  - monochrome: 纯单色
- iconSize: 28
  $name: Icon size
  $name:zh-CN: 图标尺寸
  $description: Overall icon size in pixels, from 16 to 48. The default is 28.
  $description:zh-CN: 图标整体尺寸，可输入 16–48 像素，默认 28。
- animations: true
  $name: Smooth animations
  $name:zh-CN: 平滑动画
  $description: Animate battery/volume arc changes, network switches, and volume dots. Disable for immediate updates.
  $description:zh-CN: 为电量/音量弧、网络切换和音量圆点添加过渡动画；关闭后立即更新。
- animationDuration: 220
  $name: Animation duration (ms)
  $name:zh-CN: 动画时长（毫秒）
  $description: Duration of visual transitions when smooth animations are enabled (80–800).
  $description:zh-CN: 开启平滑动画时的过渡时长（80–800）。
- ringThickness: "2.0"
  $name: Ring thickness
  $name:zh-CN: 圆环粗细
  $options:
  - "1.4": Thin
  - "2.0": Regular
  - "2.6": Bold
  - "3.2": Extra bold
  $options:zh-CN:
  - "1.4": 细
  - "2.0": 标准
  - "2.6": 粗
  - "3.2": 特粗
- trackOpacity: 22
  $name: Ring track opacity (%)
  $name:zh-CN: 圆环轨道透明度（%）
  $description: Opacity of the unfilled ring track (0–60).
  $description:zh-CN: 未填充圆环轨道的透明度（0–60）。
- lowBatteryThreshold: 20
  $name: Low battery threshold (%)
  $name:zh-CN: 低电量警告阈值 (%)
  $description: In semantic mode, the battery arc turns red when an unplugged battery is at or below this percentage (5–50).
  $description:zh-CN: 语义色模式下，未充电电量低于或等于该阈值时电量弧变红（范围 5–50）。
- tooltipOffset: 12
  $name: Tooltip top offset (px)
  $name:zh-CN: Tooltip 上方间距 (px)
  $description: Vertical space between the taskbar top edge and the tooltip (default 12, range 0–48).
  $description:zh-CN: Tooltip 与任务栏顶边的垂直间距（默认 12，范围 0–48）。
*/
// ==/WindhawkModSettings==

#include <algorithm>
#include <array>
#include <cmath>
#include <cstdint>
#include <string>

// ============================================================================
// Pure Core: Geometry, State Mapping, Color Decision, Tooltip Formatting
// Kept self-contained without OS headers so it can be unit-tested directly.
// ============================================================================
namespace duo_core {

constexpr double kPi = 3.14159265358979323846;
constexpr double kCanvasSize = 24.0;
constexpr double kCenterX = 12.0;
constexpr double kCenterY = 12.0;
constexpr double kRingRadius = 9.5;
constexpr double kArcStartDeg = -110.0;  // Relative to 12 o'clock, clockwise
constexpr double kArcTotalSweepDeg = 220.0;

// 4 volume dots on the same concentric circle (r = 9.5), left to right along
// the bottom 140° gap: 218°, 193°, 167°, 142° clockwise from 12 o'clock.
constexpr std::array<double, 4> kVolumeDotAnglesDeg = {
    218.0,
    193.0,
    167.0,
    142.0,
};

enum class ColorStyle {
    kSemantic,
    kMonochrome,
};

enum class NetworkKind {
    kOffline,
    kWifi,
    kEthernet,
};

enum class ColorRole {
    kForeground,
    kChargingGreen,
    kLowRed,
    kSaverYellow,
    kAlertRed,
};

enum class UiLanguage {
    kEnglish,
    kChineseSimplified,
    kChineseTraditional,
    kJapanese,
    kKorean,
};

struct ModSettings {
    ColorStyle colorStyle = ColorStyle::kSemantic;
    int iconSize = 28;
    int lowBatteryThreshold = 20;
    int tooltipOffset = 12;
    bool animations = true;
    int animationDurationMs = 220;
    double ringThickness = 2.0;
    double trackOpacity = 0.22;
};

struct StatusSnapshot {
    bool hasBattery = true;
    int batteryPercent = 100;  // 0..100
    bool isCharging = false;
    bool isBatterySaver = false;

    NetworkKind networkKind = NetworkKind::kOffline;
    int wifiLevel = 0;  // 0..3 (1=dot only, 2=dot+inner arc, 3=full)

    int volumePercent = 50;  // 0..100
    bool isMuted = false;

    bool operator==(const StatusSnapshot& other) const = default;
};

struct Point2D {
    double x = 0.0;
    double y = 0.0;
};

struct ArcGeometry {
    Point2D start;
    Point2D end;
    bool isLargeArc = false;
    bool visible = false;
};

struct RenderPlan {
    ArcGeometry fillArc;
    ColorRole arcColor = ColorRole::kForeground;

    NetworkKind networkKind = NetworkKind::kOffline;
    int wifiLevel = 0;  // 0..3 (dot + 2 arcs = 3 total levels)
    ColorRole offlineSlashColor = ColorRole::kForeground;

    bool volumeMuted = false;
    int volumeActiveDots = 0;  // 0..4
    ColorRole muteRingColor = ColorRole::kForeground;
};

inline Point2D PointOnRing(double degFromTopClockwise,
                           double radius = kRingRadius) {
    const double rad = degFromTopClockwise * kPi / 180.0;
    return {
        kCenterX + radius * std::sin(rad),
        kCenterY - radius * std::cos(rad),
    };
}

inline ArcGeometry ComputeArcGeometry(double ratio) {
    const double clamped = std::clamp(ratio, 0.0, 1.0);
    const double sweep = kArcTotalSweepDeg * clamped;

    ArcGeometry geom;
    geom.start = PointOnRing(kArcStartDeg);
    if (sweep <= 0.5) {
        geom.end = geom.start;
        geom.isLargeArc = false;
        geom.visible = false;
        return geom;
    }

    geom.end = PointOnRing(kArcStartDeg + sweep);
    geom.isLargeArc = sweep > 180.0;
    geom.visible = true;
    return geom;
}

inline int MapRawWifiSignalBars(int rawBars0To5) {
    // 3 visual levels: 1 (dot only), 2 (dot + inner arc), 3 (dot + 2 arcs).
    if (rawBars0To5 <= 1) {
        return 1;
    }
    if (rawBars0To5 <= 3) {
        return 2;
    }
    return 3;
}

inline int ComputeVolumeActiveDots(int volumePercent, bool isMuted) {
    if (isMuted || volumePercent <= 0) {
        return 0;
    }
    if (volumePercent <= 25) {
        return 1;
    }
    if (volumePercent <= 50) {
        return 2;
    }
    if (volumePercent <= 75) {
        return 3;
    }
    return 4;
}

inline double ResolveArcRatio(const StatusSnapshot& snap) {
    if (snap.hasBattery) {
        return std::clamp(snap.batteryPercent, 0, 100) / 100.0;
    }
    if (snap.isMuted) {
        return 0.0;
    }
    return std::clamp(snap.volumePercent, 0, 100) / 100.0;
}

inline RenderPlan BuildRenderPlan(const StatusSnapshot& snap,
                                  const ModSettings& settings) {
    RenderPlan plan;
    plan.fillArc = ComputeArcGeometry(ResolveArcRatio(snap));
    plan.networkKind = snap.networkKind;
    plan.wifiLevel = std::clamp(snap.wifiLevel, 0, 3);
    plan.volumeMuted = snap.isMuted;
    plan.volumeActiveDots =
        ComputeVolumeActiveDots(snap.volumePercent, snap.isMuted);

    const bool semantic = (settings.colorStyle == ColorStyle::kSemantic);
    if (semantic) {
        if (snap.hasBattery) {
            if (snap.isCharging) {
                plan.arcColor = ColorRole::kChargingGreen;
            } else if (snap.batteryPercent <= settings.lowBatteryThreshold) {
                plan.arcColor = ColorRole::kLowRed;
            } else if (snap.isBatterySaver) {
                plan.arcColor = ColorRole::kSaverYellow;
            } else {
                plan.arcColor = ColorRole::kForeground;
            }
        } else {
            plan.arcColor = ColorRole::kForeground;
        }
        plan.muteRingColor = ColorRole::kAlertRed;
        plan.offlineSlashColor = ColorRole::kAlertRed;
    } else {
        plan.arcColor = ColorRole::kForeground;
        plan.muteRingColor = ColorRole::kForeground;
        plan.offlineSlashColor = ColorRole::kForeground;
    }

    return plan;
}

struct TooltipStrings {
    const wchar_t* wifiStrong;
    const wchar_t* wifiGood;
    const wchar_t* wifiWeak;
    const wchar_t* ethernetConnected;
    const wchar_t* networkOffline;
    const wchar_t* batteryPrefix;
    const wchar_t* chargingSuffix;
    const wchar_t* saverSuffix;
    const wchar_t* acPowerLine;
    const wchar_t* volumeMuted;
    const wchar_t* volumePrefix;
};

inline TooltipStrings GetTooltipStrings(UiLanguage lang) {
    switch (lang) {
        case UiLanguage::kChineseSimplified:
            return {
                L"Wi-Fi\uFF1A\u6EE1\u683C",              // Wi-Fi：满格
                L"Wi-Fi\uFF1A\u826F\u597D",              // Wi-Fi：良好
                L"Wi-Fi\uFF1A\u8F83\u5F31",              // Wi-Fi：较弱
                L"\u4EE5\u592A\u7F51\uFF1A\u5DF2\u8FDE\u63A5",  // 以太网：已连接
                L"\u7F51\u7EDC\uFF1A\u672A\u8FDE\u63A5",        // 网络：未连接
                L"\u7535\u91CF\uFF1A",                          // 电量：
                L"\uFF08\u5145\u7535\u4E2D\uFF09",              // （充电中）
                L"\uFF08\u7701\u7535\u6A21\u5F0F\uFF09",        // （省电模式）
                L"\u7535\u91CF\uFF1A\u5DF2\u63A5\u901A\u7535\u6E90",  // 电量：已接通电源
                L"\u97F3\u91CF\uFF1A\u9759\u97F3",              // 音量：静音
                L"\u97F3\u91CF\uFF1A",                          // 音量：
            };
        case UiLanguage::kChineseTraditional:
            return {
                L"Wi-Fi\uFF1A\u6EFF\u683C",              // Wi-Fi：滿格
                L"Wi-Fi\uFF1A\u826F\u597D",              // Wi-Fi：良好
                L"Wi-Fi\uFF1A\u8F03\u5F31",              // Wi-Fi：較弱
                L"\u4E59\u592A\u7DB2\u8DEF\uFF1A\u5DF2\u9023\u7DDA",  // 乙太網路：已連線
                L"\u7DB2\u8DEF\uFF1A\u672A\u9023\u7DDA",        // 網路：未連線
                L"\u96FB\u91CF\uFF1A",                          // 電量：
                L"\uFF08\u5145\u96FB\u4E2D\uFF09",              // （充電中）
                L"\uFF08\u7701\u96FB\u6A21\u5F0F\uFF09",        // （省電模式）
                L"\u96FB\u91CF\uFF1A\u5DF2\u63A5\u901A\u96FB\u6E90",  // 電量：已接通電源
                L"\u97F3\u91CF\uFF1A\u975C\u97F3",              // 音量：靜音
                L"\u97F3\u91CF\uFF1A",                          // 音量：
            };
        case UiLanguage::kJapanese:
            return {
                L"Wi-Fi\uFF1A\u5F37",                           // Wi-Fi：強
                L"Wi-Fi\uFF1A\u826F\u597D",                     // Wi-Fi：良好
                L"Wi-Fi\uFF1A\u5F31",                           // Wi-Fi：弱
                L"\u30A4\u30FC\u30B5\u30CD\u30C3\u30C8\uFF1A\u63A5\u7D9A\u6E08\u307F",  // イーサネット：接続済み
                L"\u30CD\u30C3\u30C8\u30EF\u30FC\u30AF\uFF1A\u672A\u63A5\u7D9A",  // ネットワーク：未接続
                L"\u30D0\u30C3\u30C6\u30EA\u30FC\uFF1A",        // バッテリー：
                L"\uFF08\u5145\u96FB\u4E2D\uFF09",              // （充電中）
                L"\uFF08\u7BC0\u96FB\u30E2\u30FC\u30C9\uFF09",  // （節電モード）
                L"\u96FB\u6E90\uFF1AAC \u63A5\u7D9A",           // 電源：AC 接続
                L"\u97F3\u91CF\uFF1A\u30DF\u30E5\u30FC\u30C8",  // 音量：ミュート
                L"\u97F3\u91CF\uFF1A",                          // 音量：
            };
        case UiLanguage::kKorean:
            return {
                L"Wi-Fi: \uAC15\uD568",                         // Wi-Fi: 강함
                L"Wi-Fi: \uC591\uD638",                         // Wi-Fi: 양호
                L"Wi-Fi: \uC57D\uD568",                         // Wi-Fi: 약함
                L"\uC774\uB354\uB137: \uC5F0\uACB0\uB428",      // 이더넷: 연결됨
                L"\uB124\uD2B8\uC6CC\uD06C: \uC5F0\uACB0 \uC548 \uB428",  // 네트워크: 연결 안 됨
                L"\uBC30\uD130\uB9AC: ",                        // 배터리: 
                L" (\uCDA9\uC804 \uC911)",                      //  (충전 중)
                L" (\uC808\uC804 \uBAA8\uB4DC)",                //  (절전 모드)
                L"\uC804\uC6D0: AC \uC5F0\uACB0\uB428",         // 전원: AC 연결됨
                L"\uBCFC\uB968: \uC74C\uC18C\uAC70",            // 볼륨: 음소거
                L"\uBCFC\uB968: ",                              // 볼륨: 
            };
        case UiLanguage::kEnglish:
        default:
            return {
                L"Wi-Fi: Strong",
                L"Wi-Fi: Good",
                L"Wi-Fi: Weak",
                L"Ethernet: Connected",
                L"Network: Offline",
                L"Battery: ",
                L" (Charging)",
                L" (Battery Saver)",
                L"Power: AC Connected",
                L"Volume: Muted",
                L"Volume: ",
            };
    }
}

inline std::wstring FormatTooltipText(
    const StatusSnapshot& snap,
    UiLanguage lang = UiLanguage::kChineseSimplified) {
    const auto str = GetTooltipStrings(lang);

    // Line 1: Network
    std::wstring line1;
    switch (snap.networkKind) {
        case NetworkKind::kWifi:
            if (snap.wifiLevel >= 3) {
                line1 = str.wifiStrong;
            } else if (snap.wifiLevel == 2) {
                line1 = str.wifiGood;
            } else {
                line1 = str.wifiWeak;
            }
            break;
        case NetworkKind::kEthernet:
            line1 = str.ethernetConnected;
            break;
        case NetworkKind::kOffline:
        default:
            line1 = str.networkOffline;
            break;
    }

    // Line 2: Battery / Power
    std::wstring line2;
    if (snap.hasBattery) {
        line2 = std::wstring(str.batteryPrefix) +
                std::to_wstring(std::clamp(snap.batteryPercent, 0, 100)) +
                L"%";
        if (snap.isCharging) {
            line2 += str.chargingSuffix;
        } else if (snap.isBatterySaver) {
            line2 += str.saverSuffix;
        }
    } else {
        line2 = str.acPowerLine;
    }

    // Line 3: Volume
    std::wstring line3;
    if (snap.isMuted) {
        line3 = str.volumeMuted;
    } else {
        line3 = std::wstring(str.volumePrefix) +
                std::to_wstring(std::clamp(snap.volumePercent, 0, 100)) +
                L"%";
    }

    return line1 + L"\n" + line2 + L"\n" + line3;
}

}  // namespace duo_core

#include <windhawk_utils.h>

#include <endpointvolume.h>
#include <mmdeviceapi.h>
#include <objbase.h>

#include <atomic>
#include <chrono>
#include <functional>
#include <list>
#include <memory>
#include <mutex>
#include <optional>
#include <thread>
#include <vector>

#undef GetCurrentTime

#include <winrt/Windows.Foundation.Collections.h>
#include <winrt/Windows.Foundation.h>
#include <winrt/Windows.Networking.Connectivity.h>
#include <winrt/Windows.System.Power.h>
#include <winrt/Windows.UI.Core.h>
#include <winrt/Windows.UI.Xaml.Controls.Primitives.h>
#include <winrt/Windows.UI.Xaml.Controls.h>
#include <winrt/Windows.UI.Xaml.Input.h>
#include <winrt/Windows.UI.Xaml.Media.h>
#include <winrt/Windows.UI.Xaml.Shapes.h>
#include <winrt/Windows.UI.Xaml.h>
#include <winrt/Windows.UI.h>
#include <winrt/base.h>

using namespace winrt::Windows::UI::Xaml;
using winrt::Windows::Foundation::Point;
using winrt::Windows::Foundation::Rect;
using winrt::Windows::Foundation::Size;

namespace {

// Explicit GUIDs to avoid -luuid linker discrepancies under llvm-mingw.
constexpr GUID kIidIUnknown = {
    0x00000000,
    0x0000,
    0x0000,
    {0xC0, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x46},
};
constexpr GUID kClsidMMDeviceEnumerator = {
    0xBCDE0395,
    0xE52F,
    0x467C,
    {0x8E, 0x3D, 0xC4, 0x57, 0x92, 0x91, 0x69, 0x2E},
};
constexpr GUID kIidIMMDeviceEnumerator = {
    0xA95664D2,
    0x9614,
    0x4F35,
    {0xA7, 0x46, 0xDE, 0x8D, 0xB6, 0x36, 0x17, 0xE6},
};
constexpr GUID kIidIAudioEndpointVolume = {
    0x5CDF2C82,
    0x841E,
    0x4546,
    {0x97, 0x22, 0x0C, 0xF7, 0x40, 0x78, 0x22, 0x9A},
};
constexpr GUID kIidIAudioEndpointVolumeCallback = {
    0x657804FA,
    0xD6AD,
    0x4496,
    {0x8A, 0x60, 0x35, 0x27, 0x52, 0xAF, 0x4F, 0x89},
};
constexpr GUID kIidIMMNotificationClient = {
    0x7991EEC9,
    0x7E89,
    0x4D85,
    {0x83, 0x90, 0x6C, 0x70, 0x3C, 0xEC, 0x60, 0xC0},
};

constexpr PCWSTR kDuoRootName = L"DuoStatusRoot";
constexpr double kTrackOpacity = 0.22;
constexpr double kInactiveWifiOpacity = 0.24;

// Shared settings & status state (thread-safe).
std::mutex g_stateMutex;
duo_core::ModSettings g_settings;
duo_core::StatusSnapshot g_snapshot;

std::atomic<bool> g_systemTrayModuleHooked{false};
std::atomic<bool> g_unloading{false};
std::atomic<bool> g_refreshDirty{false};

// Background monitor thread control.
HANDLE g_stopEvent = nullptr;
HANDLE g_refreshEvent = nullptr;
HANDLE g_audioRebindEvent = nullptr;
[[clang::no_destroy]] std::optional<std::thread> g_monitorThread;

// UI-thread-only WinRT state.
// Use [[clang::no_destroy]] std::optional to guarantee explicit release on UI
// thread before DLL unload.
using FrameworkElementLoadedEventRevoker = winrt::impl::event_revoker<
    IFrameworkElement,
    &winrt::impl::abi<IFrameworkElement>::type::remove_Loaded>;

[[clang::no_destroy]] std::optional<
    std::list<FrameworkElementLoadedEventRevoker>>
    g_autoRevokerList{std::in_place};

struct DuoMountedView {
    winrt::weak_ref<FrameworkElement> controlCenterButton;
    winrt::weak_ref<Controls::Grid> rootGrid;
    winrt::weak_ref<FrameworkElement> originalContentPresenter;
    winrt::weak_ref<Controls::Viewbox> duoViewbox;

    // Shape elements updated in-place to avoid recreating visual subtrees.
    Shapes::Path arcTrack{nullptr};
    Shapes::Path arcFill{nullptr};
    Media::ArcSegment arcFillSegment{nullptr};

    Controls::Canvas wifiGroup{nullptr};
    Shapes::Path wifiArcs[2]{nullptr, nullptr};
    Shapes::Ellipse wifiDot{nullptr};

    Controls::Canvas ethernetGroup{nullptr};
    Shapes::Rectangle ethBody{nullptr};
    Shapes::Path ethBase{nullptr};

    Controls::Canvas offlineGroup{nullptr};
    Shapes::Path offlineArcs[2]{nullptr, nullptr};
    Shapes::Ellipse offlineDot{nullptr};
    Shapes::Line offlineSlash{nullptr};

    Shapes::Ellipse volumeDots[4]{nullptr, nullptr, nullptr, nullptr};

    struct ChildTooltipWatch {
        winrt::weak_ref<FrameworkElement> element;
        int64_t propChangedToken = 0;
    };

    struct SavedProperty {
        winrt::weak_ref<FrameworkElement> element;
        DependencyProperty property{nullptr};
        winrt::Windows::Foundation::IInspectable value{nullptr};
    };

    Controls::ToolTip duoToolTip{nullptr};
    std::vector<ChildTooltipWatch> suppressedChildTooltips;
    std::vector<std::shared_ptr<SavedProperty>> savedProperties;

    winrt::Windows::UI::Xaml::DispatcherTimer animationTimer{nullptr};
    winrt::event_token animationTickToken{};
    bool visualStateInitialized = false;
    bool animationActive = false;
    double currentArcRatio = 0.0;
    double currentArcOpacity = 1.0;
    double animationStartArcRatio = 0.0;
    double animationTargetArcRatio = 0.0;
    double animationStartArcOpacity = 1.0;
    double animationTargetArcOpacity = 1.0;
    std::array<double, 4> currentVolumeOpacity{};
    std::array<double, 4> animationStartVolumeOpacity{};
    std::array<double, 4> animationTargetVolumeOpacity{};
    std::array<double, 3> currentNetworkOpacity{};
    std::array<double, 3> animationStartNetworkOpacity{};
    std::array<double, 3> animationTargetNetworkOpacity{};
    std::chrono::steady_clock::time_point animationStartTime{};
    duo_core::RenderPlan animationPlan;
    duo_core::ModSettings animationSettings;
    bool forceAnimationOnNextUpdate = false;

    winrt::event_token pointerEnteredToken{};
    winrt::event_token toolTipOpenedToken{};
    winrt::event_token themeChangedToken{};
    winrt::event_token sizeChangedToken{};
};

[[clang::no_destroy]] std::optional<std::vector<DuoMountedView>>
    g_mountedViews{std::in_place};

// Forward declarations.
using RunFromWindowThreadProc_t = void(WINAPI*)(void* parameter);
HWND FindCurrentProcessTaskbarWnd();
bool RunFromWindowThread(HWND hWnd,
                         RunFromWindowThreadProc_t proc,
                         void* procParam);
void RefreshMountedViewsOnTaskbarThread();
void UnmountView(DuoMountedView& view);
duo_core::UiLanguage DetectSystemUiLanguage();
void ApplyTooltipText(Controls::ToolTip const& tip, winrt::hstring const& text);
void SyncToolTipAnchor(Controls::ToolTip const& tip,
                       FrameworkElement const& button,
                       int tooltipOffset);
void ConfigureTransparentHitLayer(FrameworkElement contentPresenter,
                                  double targetHitWidth,
                                  DuoMountedView& view);
void UpdateMountedViewVisuals(DuoMountedView& view,
                              const duo_core::StatusSnapshot& snap,
                              const duo_core::ModSettings& settings);

// ============================================================================
// Theme Palette Helpers
// ============================================================================
winrt::Windows::UI::Color ResolveThemeColor(duo_core::ColorRole role,
                                            bool isLightTheme) {
    using winrt::Windows::UI::Color;
    switch (role) {
        case duo_core::ColorRole::kChargingGreen:
            return isLightTheme ? Color{0xFF, 0x24, 0x8A, 0x3D}
                                : Color{0xFF, 0x30, 0xD1, 0x58};
        case duo_core::ColorRole::kLowRed:
        case duo_core::ColorRole::kAlertRed:
            return isLightTheme ? Color{0xFF, 0xD7, 0x00, 0x15}
                                : Color{0xFF, 0xFF, 0x45, 0x3A};
        case duo_core::ColorRole::kSaverYellow:
            return isLightTheme ? Color{0xFF, 0xC9, 0x8A, 0x00}
                                : Color{0xFF, 0xFF, 0xD6, 0x0A};
        case duo_core::ColorRole::kForeground:
        default:
            return isLightTheme ? Color{0xE4, 0x00, 0x00, 0x00}
                                : Color{0xFF, 0xFF, 0xFF, 0xFF};
    }
}

Media::SolidColorBrush MakeBrush(duo_core::ColorRole role, bool isLightTheme) {
    return Media::SolidColorBrush(ResolveThemeColor(role, isLightTheme));
}

// ============================================================================
// XAML Vector Construction (24x24 Logical Canvas)
// ============================================================================
Shapes::Path CreateSingleArcPath(double startX,
                                 double startY,
                                 double endX,
                                 double endY,
                                 double radius,
                                 bool isLargeArc,
                                 double strokeThickness,
                                 Media::ArcSegment* outSegment = nullptr) {
    Media::ArcSegment arc;
    arc.Point(Point{static_cast<float>(endX), static_cast<float>(endY)});
    arc.Size(Size{static_cast<float>(radius), static_cast<float>(radius)});
    arc.SweepDirection(Media::SweepDirection::Clockwise);
    arc.IsLargeArc(isLargeArc);

    Media::PathFigure figure;
    figure.StartPoint(
        Point{static_cast<float>(startX), static_cast<float>(startY)});
    figure.IsClosed(false);
    figure.IsFilled(false);
    figure.Segments().Append(arc);

    Media::PathGeometry geometry;
    geometry.Figures().Append(figure);

    Shapes::Path path;
    path.Data(geometry);
    path.StrokeThickness(strokeThickness);
    path.StrokeStartLineCap(Media::PenLineCap::Round);
    path.StrokeEndLineCap(Media::PenLineCap::Round);

    if (outSegment) {
        *outSegment = arc;
    }
    return path;
}

Controls::Viewbox BuildDuoStatusViewbox(DuoMountedView& view, int iconSize) {
    Controls::Canvas canvas;
    canvas.Width(duo_core::kCanvasSize);
    canvas.Height(duo_core::kCanvasSize);

    // 1. Upper 220° battery track + dynamic fill arc.
    const auto fullArc = duo_core::ComputeArcGeometry(1.0);
    view.arcTrack = CreateSingleArcPath(
        fullArc.start.x, fullArc.start.y, fullArc.end.x, fullArc.end.y,
        duo_core::kRingRadius, true, 2.0);
    view.arcTrack.Opacity(kTrackOpacity);
    canvas.Children().Append(view.arcTrack);

    view.arcFill = CreateSingleArcPath(
        fullArc.start.x, fullArc.start.y, fullArc.end.x, fullArc.end.y,
        duo_core::kRingRadius, true, 2.0, &view.arcFillSegment);
    canvas.Children().Append(view.arcFill);

    // 2. Center network icons (3 mutually exclusive sub-canvases).
    // 2a. Wi-Fi (3 levels total: dot + 2 arcs).
    view.wifiGroup = Controls::Canvas();
    view.wifiGroup.Width(duo_core::kCanvasSize);
    view.wifiGroup.Height(duo_core::kCanvasSize);

    // Inner arc (level 2) & outer arc (level 3), centered around (12, 15.4).
    view.wifiArcs[0] =
        CreateSingleArcPath(9.47, 13.13, 14.53, 13.13, 3.4, false, 1.5);
    view.wifiArcs[1] =
        CreateSingleArcPath(7.54, 11.39, 16.46, 11.39, 6.0, false, 1.5);
    for (int i = 0; i < 2; ++i) {
        view.wifiGroup.Children().Append(view.wifiArcs[i]);
    }

    // Bottom dot (level 1).
    view.wifiDot = Shapes::Ellipse();
    view.wifiDot.Width(2.3);
    view.wifiDot.Height(2.3);
    Controls::Canvas::SetLeft(view.wifiDot, 12.0 - 1.15);
    Controls::Canvas::SetTop(view.wifiDot, 15.4 - 1.15);
    view.wifiGroup.Children().Append(view.wifiDot);
    canvas.Children().Append(view.wifiGroup);

    // 2b. Ethernet (minimal jack silhouette).
    view.ethernetGroup = Controls::Canvas();
    view.ethernetGroup.Width(duo_core::kCanvasSize);
    view.ethernetGroup.Height(duo_core::kCanvasSize);

    view.ethBody = Shapes::Rectangle();
    view.ethBody.Width(7.6);
    view.ethBody.Height(5.4);
    view.ethBody.RadiusX(1.2);
    view.ethBody.RadiusY(1.2);
    view.ethBody.StrokeThickness(1.35);
    Controls::Canvas::SetLeft(view.ethBody, 8.2);
    Controls::Canvas::SetTop(view.ethBody, 9.2);
    view.ethernetGroup.Children().Append(view.ethBody);

    {
        Media::PathGeometry baseGeom;
        auto addSeg = [&](float x1, float y1, float x2, float y2) {
            Media::PathFigure fig;
            fig.StartPoint(Point{x1, y1});
            fig.IsClosed(false);
            fig.IsFilled(false);
            Media::LineSegment seg;
            seg.Point(Point{x2, y2});
            fig.Segments().Append(seg);
            baseGeom.Figures().Append(fig);
        };
        addSeg(10.2f, 14.6f, 10.2f, 16.2f);
        addSeg(13.8f, 14.6f, 13.8f, 16.2f);
        addSeg(9.2f, 16.2f, 14.8f, 16.2f);

        view.ethBase = Shapes::Path();
        view.ethBase.Data(baseGeom);
        view.ethBase.StrokeThickness(1.25);
        view.ethBase.StrokeStartLineCap(Media::PenLineCap::Round);
        view.ethBase.StrokeEndLineCap(Media::PenLineCap::Round);
        view.ethernetGroup.Children().Append(view.ethBase);
    }
    canvas.Children().Append(view.ethernetGroup);

    // 2c. Offline (dimmed 3-level Wi-Fi + diagonal slash).
    view.offlineGroup = Controls::Canvas();
    view.offlineGroup.Width(duo_core::kCanvasSize);
    view.offlineGroup.Height(duo_core::kCanvasSize);

    view.offlineArcs[0] =
        CreateSingleArcPath(9.47, 13.13, 14.53, 13.13, 3.4, false, 1.5);
    view.offlineArcs[1] =
        CreateSingleArcPath(7.54, 11.39, 16.46, 11.39, 6.0, false, 1.5);
    for (int i = 0; i < 2; ++i) {
        view.offlineArcs[i].Opacity(kInactiveWifiOpacity);
        view.offlineGroup.Children().Append(view.offlineArcs[i]);
    }

    view.offlineDot = Shapes::Ellipse();
    view.offlineDot.Width(2.3);
    view.offlineDot.Height(2.3);
    view.offlineDot.Opacity(kInactiveWifiOpacity);
    Controls::Canvas::SetLeft(view.offlineDot, 12.0 - 1.15);
    Controls::Canvas::SetTop(view.offlineDot, 15.4 - 1.15);
    view.offlineGroup.Children().Append(view.offlineDot);

    view.offlineSlash = Shapes::Line();
    view.offlineSlash.X1(8.2);
    view.offlineSlash.Y1(9.2);
    view.offlineSlash.X2(15.8);
    view.offlineSlash.Y2(16.4);
    view.offlineSlash.StrokeThickness(1.5);
    view.offlineSlash.StrokeStartLineCap(Media::PenLineCap::Round);
    view.offlineSlash.StrokeEndLineCap(Media::PenLineCap::Round);
    view.offlineGroup.Children().Append(view.offlineSlash);
    canvas.Children().Append(view.offlineGroup);

    // 3. Bottom 4 concentric volume dots (left -> right).
    for (int i = 0; i < 4; ++i) {
        const auto pt = duo_core::PointOnRing(duo_core::kVolumeDotAnglesDeg[i]);
        Shapes::Ellipse dot;
        dot.Width(2.5);
        dot.Height(2.5);
        Controls::Canvas::SetLeft(dot, pt.x - 1.25);
        Controls::Canvas::SetTop(dot, pt.y - 1.25);
        view.volumeDots[i] = dot;
        canvas.Children().Append(dot);
    }

    Controls::Viewbox viewbox;
    viewbox.Name(kDuoRootName);
    viewbox.Width(static_cast<double>(iconSize));
    viewbox.Height(static_cast<double>(iconSize));
    viewbox.Margin(Thickness{4.0, 0.0, 4.0, 0.0});
    viewbox.HorizontalAlignment(HorizontalAlignment::Center);
    viewbox.VerticalAlignment(VerticalAlignment::Center);
    viewbox.IsHitTestVisible(false);
    viewbox.Child(canvas);

    view.duoViewbox = winrt::make_weak(viewbox);
    return viewbox;
}

std::array<double, 4> GetTargetVolumeOpacity(
    const duo_core::RenderPlan& plan,
    const duo_core::ModSettings& settings) {
    std::array<double, 4> opacity{};
    for (int i = 0; i < 4; ++i) {
        opacity[i] = plan.volumeMuted
                         ? 0.90
                         : (i < plan.volumeActiveDots ? 1.0
                                                      : settings.trackOpacity);
    }
    return opacity;
}

std::array<double, 3> GetTargetNetworkOpacity(
    const duo_core::RenderPlan& plan) {
    std::array<double, 3> opacity{};
    int index = 2;
    if (plan.networkKind == duo_core::NetworkKind::kWifi) {
        index = 0;
    } else if (plan.networkKind == duo_core::NetworkKind::kEthernet) {
        index = 1;
    }
    opacity[index] = 1.0;
    return opacity;
}

void ApplyMountedViewVisuals(DuoMountedView& view,
                             const duo_core::RenderPlan& plan,
                             const duo_core::ModSettings& settings,
                             double arcRatio,
                             double arcOpacity,
                             const std::array<double, 4>& volumeOpacity,
                             const std::array<double, 3>& networkOpacity) {
    auto button = view.controlCenterButton.get();
    if (!button) {
        return;
    }

    const bool isLight = (button.ActualTheme() == ElementTheme::Light);
    const auto arc = duo_core::ComputeArcGeometry(arcRatio);
    auto fgBrush = MakeBrush(duo_core::ColorRole::kForeground, isLight);
    auto arcBrush = MakeBrush(plan.arcColor, isLight);

    view.arcTrack.Stroke(fgBrush);
    view.arcTrack.StrokeThickness(settings.ringThickness);
    view.arcTrack.Opacity(settings.trackOpacity);
    view.arcFill.StrokeThickness(settings.ringThickness);
    view.arcFill.Opacity(arcOpacity);
    if (arc.visible) {
        view.arcFillSegment.Point(
            Point{static_cast<float>(arc.end.x), static_cast<float>(arc.end.y)});
        view.arcFillSegment.IsLargeArc(arc.isLargeArc);
        view.arcFill.Stroke(arcBrush);
        view.arcFill.Visibility(Visibility::Visible);
    } else {
        view.arcFill.Visibility(Visibility::Collapsed);
    }

    auto applyNetworkGroup = [](FrameworkElement const& group, double opacity) {
        group.Opacity(opacity);
        group.Visibility(opacity > 0.001 ? Visibility::Visible
                                        : Visibility::Collapsed);
    };
    applyNetworkGroup(view.wifiGroup, networkOpacity[0]);
    applyNetworkGroup(view.ethernetGroup, networkOpacity[1]);
    applyNetworkGroup(view.offlineGroup, networkOpacity[2]);

    view.wifiDot.Fill(fgBrush);
    view.wifiDot.Opacity(plan.wifiLevel >= 1 ? 1.0 : kInactiveWifiOpacity);
    for (int i = 0; i < 2; ++i) {
        view.wifiArcs[i].Stroke(fgBrush);
        view.wifiArcs[i].Opacity(plan.wifiLevel >= i + 2
                                     ? 1.0
                                     : kInactiveWifiOpacity);
    }
    view.ethBody.Stroke(fgBrush);
    view.ethBase.Stroke(fgBrush);
    for (int i = 0; i < 2; ++i) {
        view.offlineArcs[i].Stroke(fgBrush);
    }
    view.offlineDot.Fill(fgBrush);
    view.offlineSlash.Stroke(
        MakeBrush(plan.offlineSlashColor, isLight));

    auto muteBrush = MakeBrush(plan.muteRingColor, isLight);
    for (int i = 0; i < 4; ++i) {
        auto dot = view.volumeDots[i];
        const auto pt =
            duo_core::PointOnRing(duo_core::kVolumeDotAnglesDeg[i]);
        dot.Visibility(Visibility::Visible);
        if (plan.volumeMuted) {
            dot.Width(2.3);
            dot.Height(2.3);
            Controls::Canvas::SetLeft(dot, pt.x - 1.15);
            Controls::Canvas::SetTop(dot, pt.y - 1.15);
            dot.Fill(Media::Brush{nullptr});
            dot.Stroke(muteBrush);
            dot.StrokeThickness(0.95);
        } else {
            dot.Width(2.5);
            dot.Height(2.5);
            Controls::Canvas::SetLeft(dot, pt.x - 1.25);
            Controls::Canvas::SetTop(dot, pt.y - 1.25);
            dot.Fill(fgBrush);
            dot.Stroke(Media::Brush{nullptr});
            dot.StrokeThickness(0.0);
        }
        dot.Opacity(volumeOpacity[i]);
    }
}

void StopViewAnimation(DuoMountedView& view) {
    if (view.animationTimer) {
        view.animationTimer.Stop();
    }
    view.animationActive = false;
}

void OnMountedViewAnimationTick(DuoMountedView& view) {
    if (!view.animationActive || g_unloading) {
        StopViewAnimation(view);
        return;
    }

    const double durationMs =
        (std::max)(1, view.animationSettings.animationDurationMs);
    const auto elapsed = std::chrono::steady_clock::now() -
                         view.animationStartTime;
    const double progress =
        std::clamp(std::chrono::duration<double, std::milli>(elapsed).count() /
                       durationMs,
                   0.0, 1.0);
    const double eased = 1.0 - std::pow(1.0 - progress, 3.0);

    view.currentArcRatio =
        view.animationStartArcRatio +
        (view.animationTargetArcRatio - view.animationStartArcRatio) * eased;
    view.currentArcOpacity =
        view.animationStartArcOpacity +
        (view.animationTargetArcOpacity - view.animationStartArcOpacity) * eased;
    for (int i = 0; i < 4; ++i) {
        view.currentVolumeOpacity[i] =
            view.animationStartVolumeOpacity[i] +
            (view.animationTargetVolumeOpacity[i] -
             view.animationStartVolumeOpacity[i]) *
                eased;
    }
    for (int i = 0; i < 3; ++i) {
        view.currentNetworkOpacity[i] =
            view.animationStartNetworkOpacity[i] +
            (view.animationTargetNetworkOpacity[i] -
             view.animationStartNetworkOpacity[i]) *
                eased;
    }

    ApplyMountedViewVisuals(
        view, view.animationPlan, view.animationSettings,
        view.currentArcRatio, view.currentArcOpacity, view.currentVolumeOpacity,
        view.currentNetworkOpacity);

    if (progress >= 1.0) {
        StopViewAnimation(view);
    }
}

void EnsureViewAnimationTimer(DuoMountedView& view) {
    auto button = view.controlCenterButton.get();
    if (!button) {
        return;
    }

    if (!view.animationTimer) {
        winrt::Windows::UI::Xaml::DispatcherTimer timer;
        timer.Interval(winrt::Windows::Foundation::TimeSpan{
            std::chrono::milliseconds(16)});
        auto weakButton = winrt::make_weak(button);
        view.animationTickToken = timer.Tick(
            [weakButton](winrt::Windows::Foundation::IInspectable const&,
                         winrt::Windows::Foundation::IInspectable const&) {
                if (g_unloading || !g_mountedViews) {
                    return;
                }
                auto button = weakButton.get();
                if (!button) {
                    return;
                }
                for (auto& mounted : *g_mountedViews) {
                    if (mounted.controlCenterButton.get() == button) {
                        OnMountedViewAnimationTick(mounted);
                        break;
                    }
                }
            });
        view.animationTimer = timer;
    }
    view.animationTimer.Start();
}

bool NearlyEqual(double a, double b) {
    return std::abs(a - b) < 0.001;
}

bool AnimationTargetsEqual(
    double arcA,
    const std::array<double, 4>& volumeA,
    const std::array<double, 3>& networkA,
    double arcB,
    const std::array<double, 4>& volumeB,
    const std::array<double, 3>& networkB) {
    if (!NearlyEqual(arcA, arcB)) {
        return false;
    }
    for (int i = 0; i < 4; ++i) {
        if (!NearlyEqual(volumeA[i], volumeB[i])) {
            return false;
        }
    }
    for (int i = 0; i < 3; ++i) {
        if (!NearlyEqual(networkA[i], networkB[i])) {
            return false;
        }
    }
    return true;
}

void UpdateMountedViewVisuals(DuoMountedView& view,
                              const duo_core::StatusSnapshot& snap,
                              const duo_core::ModSettings& settings) {
    auto button = view.controlCenterButton.get();
    auto viewbox = view.duoViewbox.get();
    if (!button || !viewbox) {
        return;
    }

    const auto plan = duo_core::BuildRenderPlan(snap, settings);
    const double targetSize = static_cast<double>(settings.iconSize);
    const double targetHitWidth = targetSize + 8.0;
    if (viewbox.Width() != targetSize) {
        viewbox.Width(targetSize);
        viewbox.Height(targetSize);
    }
    if (auto cp = view.originalContentPresenter.get()) {
        if (cp.Width() != targetHitWidth || cp.Opacity() != 0.0 ||
            cp.Visibility() != Visibility::Visible) {
            ConfigureTransparentHitLayer(cp, targetHitWidth, view);
        }
    }

    const auto targetVolumeOpacity = GetTargetVolumeOpacity(plan, settings);
    const auto targetNetworkOpacity = GetTargetNetworkOpacity(plan);
    const double targetArcRatio = duo_core::ResolveArcRatio(snap);
    const bool forcePulse = view.forceAnimationOnNextUpdate;
    view.forceAnimationOnNextUpdate = false;

    if (!view.visualStateInitialized || !settings.animations ||
        settings.animationDurationMs <= 0) {
        StopViewAnimation(view);
        view.currentArcRatio = targetArcRatio;
        view.currentArcOpacity = 1.0;
        view.currentVolumeOpacity = targetVolumeOpacity;
        view.currentNetworkOpacity = targetNetworkOpacity;
        view.visualStateInitialized = true;
        ApplyMountedViewVisuals(
            view, plan, settings, view.currentArcRatio, view.currentArcOpacity,
            view.currentVolumeOpacity, view.currentNetworkOpacity);
    } else if (forcePulse) {
        view.animationPlan = plan;
        view.animationSettings = settings;
        view.animationStartArcRatio = view.currentArcRatio;
        view.animationTargetArcRatio = targetArcRatio;
        view.animationStartArcOpacity = 0.35;
        view.animationTargetArcOpacity = 1.0;
        for (int i = 0; i < 4; ++i) {
            view.animationStartVolumeOpacity[i] = targetVolumeOpacity[i] * 0.35;
            view.animationTargetVolumeOpacity[i] = targetVolumeOpacity[i];
        }
        for (int i = 0; i < 3; ++i) {
            view.animationStartNetworkOpacity[i] = targetNetworkOpacity[i] * 0.35;
            view.animationTargetNetworkOpacity[i] = targetNetworkOpacity[i];
        }
        view.animationStartTime = std::chrono::steady_clock::now();
        view.animationActive = true;
        EnsureViewAnimationTimer(view);
        ApplyMountedViewVisuals(
            view, plan, settings, view.animationStartArcRatio,
            view.animationStartArcOpacity, view.animationStartVolumeOpacity,
            view.animationStartNetworkOpacity);
    } else if (
        view.animationActive &&
        AnimationTargetsEqual(
            view.animationTargetArcRatio, view.animationTargetVolumeOpacity,
            view.animationTargetNetworkOpacity, targetArcRatio,
            targetVolumeOpacity, targetNetworkOpacity)) {
        view.animationPlan = plan;
        view.animationSettings = settings;
        ApplyMountedViewVisuals(
            view, view.animationPlan, view.animationSettings,
            view.currentArcRatio, view.currentArcOpacity,
            view.currentVolumeOpacity,
            view.currentNetworkOpacity);
    } else if (AnimationTargetsEqual(
                   view.currentArcRatio, view.currentVolumeOpacity,
                   view.currentNetworkOpacity, targetArcRatio,
                   targetVolumeOpacity, targetNetworkOpacity)) {
        StopViewAnimation(view);
        view.currentArcOpacity = 1.0;
        ApplyMountedViewVisuals(
            view, plan, settings, targetArcRatio, view.currentArcOpacity,
            targetVolumeOpacity, targetNetworkOpacity);
    } else {
        view.animationPlan = plan;
        view.animationSettings = settings;
        view.animationStartArcRatio = view.currentArcRatio;
        view.animationTargetArcRatio = targetArcRatio;
        view.animationStartArcOpacity = view.currentArcOpacity;
        view.animationTargetArcOpacity = 1.0;
        view.animationStartVolumeOpacity = view.currentVolumeOpacity;
        view.animationTargetVolumeOpacity = targetVolumeOpacity;
        view.animationStartNetworkOpacity = view.currentNetworkOpacity;
        view.animationTargetNetworkOpacity = targetNetworkOpacity;
        view.animationStartTime = std::chrono::steady_clock::now();
        view.animationActive = true;
        EnsureViewAnimationTimer(view);
        ApplyMountedViewVisuals(
            view, plan, settings, view.animationStartArcRatio,
            view.animationStartArcOpacity, view.animationStartVolumeOpacity,
            view.animationStartNetworkOpacity);
    }

    if (view.duoToolTip) {
        ApplyTooltipText(
            view.duoToolTip,
            winrt::hstring(
                duo_core::FormatTooltipText(snap, DetectSystemUiLanguage())));
        SyncToolTipAnchor(view.duoToolTip, button, settings.tooltipOffset);
    }
}

void RefreshAllMountedViewsOnUiThread() {
    if (!g_mountedViews || g_unloading) {
        return;
    }

    duo_core::StatusSnapshot snapCopy;
    duo_core::ModSettings settingsCopy;
    {
        std::lock_guard<std::mutex> lock(g_stateMutex);
        snapCopy = g_snapshot;
        settingsCopy = g_settings;
    }

    for (auto it = g_mountedViews->begin(); it != g_mountedViews->end();) {
        if (!it->controlCenterButton.get() || !it->duoViewbox.get()) {
            UnmountView(*it);
            it = g_mountedViews->erase(it);
        } else {
            ++it;
        }
    }

    for (auto& view : *g_mountedViews) {
        try {
            UpdateMountedViewVisuals(view, snapCopy, settingsCopy);
        } catch (...) {
            Wh_Log(L"UpdateMountedViewVisuals error %08X", winrt::to_hresult());
        }
    }
}

void RequestUiRefreshFromAnyThread() {
    if (g_unloading) {
        return;
    }

    g_refreshDirty = true;
    if (g_refreshEvent) {
        SetEvent(g_refreshEvent);
    }
}

void RefreshMountedViewsOnTaskbarThread() {
    if (g_unloading) {
        return;
    }

    HWND taskbar = FindCurrentProcessTaskbarWnd();
    if (!taskbar) {
        return;
    }

    // A sent message runs synchronously on the taskbar thread and returns only
    // after the refresh has finished, so StopMonitorThread can guarantee that
    // no mod code remains queued when the DLL is unloaded.
    RunFromWindowThread(
        taskbar, [](void*) { RefreshAllMountedViewsOnUiThread(); }, nullptr);
}

// ============================================================================
// System Status Collectors (Background Thread)
// ============================================================================
void ReadBatteryStatus(duo_core::StatusSnapshot& out) {
    SYSTEM_POWER_STATUS sps{};
    if (GetSystemPowerStatus(&sps)) {
        const bool noBattery = (sps.BatteryFlag == 128) ||
                               ((sps.BatteryFlag & 128) != 0) ||
                               (sps.BatteryFlag == 255 &&
                                sps.BatteryLifePercent == 255);
        out.hasBattery = !noBattery;
        if (out.hasBattery) {
            out.batteryPercent =
                (sps.BatteryLifePercent <= 100) ? sps.BatteryLifePercent : 100;
            out.isCharging = (sps.ACLineStatus == 1) ||
                             ((sps.BatteryFlag & 8) != 0);
            out.isBatterySaver = (sps.SystemStatusFlag == 1);
        } else {
            out.batteryPercent = 100;
            out.isCharging = false;
            out.isBatterySaver = false;
        }
    }

    // Refine EnergySaverStatus via WinRT PowerManager when available.
    try {
        using winrt::Windows::System::Power::EnergySaverStatus;
        using winrt::Windows::System::Power::PowerManager;
        if (out.hasBattery) {
            out.isBatterySaver =
                (PowerManager::EnergySaverStatus() == EnergySaverStatus::On);
        }
    } catch (...) {
    }
}

void ReadNetworkStatus(duo_core::StatusSnapshot& out) {
    out.networkKind = duo_core::NetworkKind::kOffline;
    out.wifiLevel = 0;

    try {
        using namespace winrt::Windows::Networking::Connectivity;
        auto profile = NetworkInformation::GetInternetConnectionProfile();
        if (!profile) {
            return;
        }

        const auto level = profile.GetNetworkConnectivityLevel();
        if (level == NetworkConnectivityLevel::None) {
            return;
        }

        if (profile.IsWlanConnectionProfile()) {
            out.networkKind = duo_core::NetworkKind::kWifi;
            auto bars = profile.GetSignalBars();
            if (bars) {
                out.wifiLevel = duo_core::MapRawWifiSignalBars(
                    static_cast<int>(bars.Value()));
            } else {
                out.wifiLevel = 3;
            }
            return;
        }

        // Connected via Ethernet or other wired/non-WLAN active interface.
        out.networkKind = duo_core::NetworkKind::kEthernet;
        out.wifiLevel = 0;
    } catch (...) {
    }
}

class AudioEndpointCallback final : public IAudioEndpointVolumeCallback {
   public:
    HRESULT STDMETHODCALLTYPE QueryInterface(REFIID riid,
                                             void** ppvObject) override {
        if (!ppvObject) {
            return E_POINTER;
        }
        if (riid == kIidIUnknown ||
            riid == kIidIAudioEndpointVolumeCallback) {
            *ppvObject = static_cast<IAudioEndpointVolumeCallback*>(this);
            AddRef();
            return S_OK;
        }
        *ppvObject = nullptr;
        return E_NOINTERFACE;
    }

    ULONG STDMETHODCALLTYPE AddRef() override { return ++m_refCount; }

    ULONG STDMETHODCALLTYPE Release() override {
        ULONG count = --m_refCount;
        if (count == 0) {
            delete this;
        }
        return count;
    }

    HRESULT STDMETHODCALLTYPE
    OnNotify(PAUDIO_VOLUME_NOTIFICATION_DATA pNotify) override {
        if (pNotify && !g_unloading) {
            bool changed = false;
            {
                std::lock_guard<std::mutex> lock(g_stateMutex);
                const int vol = std::clamp(
                    static_cast<int>(std::lround(pNotify->fMasterVolume * 100.0f)),
                    0, 100);
                const bool muted = (pNotify->bMuted != FALSE);
                if (g_snapshot.volumePercent != vol ||
                    g_snapshot.isMuted != muted) {
                    g_snapshot.volumePercent = vol;
                    g_snapshot.isMuted = muted;
                    changed = true;
                }
            }
            if (changed) {
                RequestUiRefreshFromAnyThread();
            }
        }
        return S_OK;
    }

   private:
    std::atomic<ULONG> m_refCount{1};
};

class AudioDeviceNotificationClient final : public IMMNotificationClient {
   public:
    HRESULT STDMETHODCALLTYPE QueryInterface(REFIID riid,
                                             void** ppvObject) override {
        if (!ppvObject) {
            return E_POINTER;
        }
        if (riid == kIidIUnknown || riid == kIidIMMNotificationClient) {
            *ppvObject = static_cast<IMMNotificationClient*>(this);
            AddRef();
            return S_OK;
        }
        *ppvObject = nullptr;
        return E_NOINTERFACE;
    }

    ULONG STDMETHODCALLTYPE AddRef() override { return ++m_refCount; }

    ULONG STDMETHODCALLTYPE Release() override {
        ULONG count = --m_refCount;
        if (count == 0) {
            delete this;
        }
        return count;
    }

    HRESULT STDMETHODCALLTYPE OnDeviceStateChanged(LPCWSTR, DWORD) override {
        if (g_audioRebindEvent && !g_unloading) {
            SetEvent(g_audioRebindEvent);
        }
        return S_OK;
    }

    HRESULT STDMETHODCALLTYPE OnDeviceAdded(LPCWSTR) override { return S_OK; }

    HRESULT STDMETHODCALLTYPE OnDeviceRemoved(LPCWSTR) override {
        if (g_audioRebindEvent && !g_unloading) {
            SetEvent(g_audioRebindEvent);
        }
        return S_OK;
    }

    HRESULT STDMETHODCALLTYPE OnDefaultDeviceChanged(EDataFlow flow,
                                                     ERole role,
                                                     LPCWSTR) override {
        if (flow == eRender && role == eConsole && g_audioRebindEvent &&
            !g_unloading) {
            SetEvent(g_audioRebindEvent);
        }
        return S_OK;
    }

    HRESULT STDMETHODCALLTYPE OnPropertyValueChanged(LPCWSTR,
                                                     const PROPERTYKEY) override {
        return S_OK;
    }

   private:
    std::atomic<ULONG> m_refCount{1};
};

void MonitorThreadProc() {
    const HRESULT comHr = CoInitializeEx(nullptr, COINIT_MULTITHREADED);

    IMMDeviceEnumerator* enumerator = nullptr;
    IAudioEndpointVolume* endpointVolume = nullptr;
    AudioEndpointCallback* volCallback = new AudioEndpointCallback();
    AudioDeviceNotificationClient* devClient =
        new AudioDeviceNotificationClient();

    auto unbindAudioEndpoint = [&]() {
        if (endpointVolume) {
            endpointVolume->UnregisterControlChangeNotify(volCallback);
            endpointVolume->Release();
            endpointVolume = nullptr;
        }
    };

    auto bindAudioEndpoint = [&](duo_core::StatusSnapshot& snap) {
        unbindAudioEndpoint();
        if (!enumerator) {
            return;
        }

        IMMDevice* device = nullptr;
        if (SUCCEEDED(enumerator->GetDefaultAudioEndpoint(eRender, eConsole,
                                                          &device)) &&
            device) {
            if (SUCCEEDED(device->Activate(kIidIAudioEndpointVolume,
                                           CLSCTX_INPROC_SERVER, nullptr,
                                           reinterpret_cast<void**>(
                                               &endpointVolume))) &&
                endpointVolume) {
                float scalar = 0.0f;
                BOOL muted = FALSE;
                if (SUCCEEDED(
                        endpointVolume->GetMasterVolumeLevelScalar(&scalar))) {
                    snap.volumePercent = std::clamp(
                        static_cast<int>(std::lround(scalar * 100.0f)), 0, 100);
                }
                if (SUCCEEDED(endpointVolume->GetMute(&muted))) {
                    snap.isMuted = (muted != FALSE);
                }
                endpointVolume->RegisterControlChangeNotify(volCallback);
            }
            device->Release();
        }
    };

    if (SUCCEEDED(CoCreateInstance(kClsidMMDeviceEnumerator, nullptr,
                                   CLSCTX_INPROC_SERVER,
                                   kIidIMMDeviceEnumerator,
                                   reinterpret_cast<void**>(&enumerator))) &&
        enumerator) {
        enumerator->RegisterEndpointNotificationCallback(devClient);
    }

    // Subscribe WinRT PowerManager & NetworkInformation events.
    winrt::event_token netToken{};
    winrt::event_token pwrChargeToken{};
    winrt::event_token pwrBatteryToken{};
    winrt::event_token pwrSupplyToken{};
    winrt::event_token pwrSaverToken{};

    auto triggerRefresh = []() {
        if (g_refreshEvent && !g_unloading) {
            SetEvent(g_refreshEvent);
        }
    };

    try {
        using winrt::Windows::Networking::Connectivity::NetworkInformation;
        netToken = NetworkInformation::NetworkStatusChanged(
            [triggerRefresh](auto const&) { triggerRefresh(); });
    } catch (...) {
    }

    try {
        using winrt::Windows::System::Power::PowerManager;
        pwrChargeToken = PowerManager::RemainingChargePercentChanged(
            [triggerRefresh](auto const&, auto const&) { triggerRefresh(); });
        pwrBatteryToken = PowerManager::BatteryStatusChanged(
            [triggerRefresh](auto const&, auto const&) { triggerRefresh(); });
        pwrSupplyToken = PowerManager::PowerSupplyStatusChanged(
            [triggerRefresh](auto const&, auto const&) { triggerRefresh(); });
        pwrSaverToken = PowerManager::EnergySaverStatusChanged(
            [triggerRefresh](auto const&, auto const&) { triggerRefresh(); });
    } catch (...) {
    }

    // Initial full snapshot read.
    {
        duo_core::StatusSnapshot initialSnap;
        ReadBatteryStatus(initialSnap);
        ReadNetworkStatus(initialSnap);
        bindAudioEndpoint(initialSnap);

        bool changed = false;
        {
            std::lock_guard<std::mutex> lock(g_stateMutex);
            if (g_snapshot != initialSnap) {
                g_snapshot = initialSnap;
                changed = true;
            }
        }
        if (changed) {
            g_refreshDirty = false;
            RefreshMountedViewsOnTaskbarThread();
        }
    }

    HANDLE waitHandles[3] = {g_stopEvent, g_audioRebindEvent, g_refreshEvent};
    constexpr DWORD kFallbackPollMs = 10000;

    while (!g_unloading) {
        const DWORD waitResult =
            WaitForMultipleObjects(3, waitHandles, FALSE, kFallbackPollMs);
        if (waitResult == WAIT_OBJECT_0 || g_unloading) {
            break;
        }

        duo_core::StatusSnapshot nextSnap;
        {
            std::lock_guard<std::mutex> lock(g_stateMutex);
            nextSnap = g_snapshot;
        }

        if (waitResult == WAIT_OBJECT_0 + 1) {
            bindAudioEndpoint(nextSnap);
        }

        ReadBatteryStatus(nextSnap);
        ReadNetworkStatus(nextSnap);

        bool changed = false;
        {
            std::lock_guard<std::mutex> lock(g_stateMutex);
            if (g_snapshot != nextSnap) {
                g_snapshot = nextSnap;
                changed = true;
            }
        }

        const bool refreshRequested = g_refreshDirty.exchange(false);
        if (changed || refreshRequested) {
            RefreshMountedViewsOnTaskbarThread();
        }
    }

    // Cleanup WinRT subscriptions & COM audio interfaces cleanly.
    try {
        using winrt::Windows::Networking::Connectivity::NetworkInformation;
        if (netToken) {
            NetworkInformation::NetworkStatusChanged(netToken);
        }
    } catch (...) {
    }
    try {
        using winrt::Windows::System::Power::PowerManager;
        if (pwrChargeToken) {
            PowerManager::RemainingChargePercentChanged(pwrChargeToken);
        }
        if (pwrBatteryToken) {
            PowerManager::BatteryStatusChanged(pwrBatteryToken);
        }
        if (pwrSupplyToken) {
            PowerManager::PowerSupplyStatusChanged(pwrSupplyToken);
        }
        if (pwrSaverToken) {
            PowerManager::EnergySaverStatusChanged(pwrSaverToken);
        }
    } catch (...) {
    }

    unbindAudioEndpoint();
    if (enumerator) {
        enumerator->UnregisterEndpointNotificationCallback(devClient);
        enumerator->Release();
        enumerator = nullptr;
    }
    volCallback->Release();
    devClient->Release();

    if (SUCCEEDED(comHr)) {
        CoUninitialize();
    }
}

void StartMonitorThread() {
    g_stopEvent = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    g_refreshEvent = CreateEventW(nullptr, FALSE, FALSE, nullptr);
    g_audioRebindEvent = CreateEventW(nullptr, FALSE, FALSE, nullptr);
    g_monitorThread.emplace(MonitorThreadProc);
}

void StopMonitorThread() {
    if (g_stopEvent) {
        SetEvent(g_stopEvent);
    }
    if (g_monitorThread) {
        if (g_monitorThread->joinable()) {
            g_monitorThread->join();
        }
        g_monitorThread.reset();
    }
    if (g_stopEvent) {
        CloseHandle(g_stopEvent);
        g_stopEvent = nullptr;
    }
    if (g_refreshEvent) {
        CloseHandle(g_refreshEvent);
        g_refreshEvent = nullptr;
    }
    if (g_audioRebindEvent) {
        CloseHandle(g_audioRebindEvent);
        g_audioRebindEvent = nullptr;
    }
}

// ============================================================================
// XAML Visual Tree Helpers & Taskbar Integration
// ============================================================================
HWND FindCurrentProcessTaskbarWnd() {
    HWND hTaskbarWnd = nullptr;
    EnumWindows(
        [](HWND hWnd, LPARAM lParam) -> BOOL {
            DWORD dwProcessId = 0;
            WCHAR className[32]{};
            if (GetWindowThreadProcessId(hWnd, &dwProcessId) &&
                dwProcessId == GetCurrentProcessId() &&
                GetClassNameW(hWnd, className, ARRAYSIZE(className)) &&
                _wcsicmp(className, L"Shell_TrayWnd") == 0) {
                *reinterpret_cast<HWND*>(lParam) = hWnd;
                return FALSE;
            }
            return TRUE;
        },
        reinterpret_cast<LPARAM>(&hTaskbarWnd));
    return hTaskbarWnd;
}

FrameworkElement EnumParentElements(
    FrameworkElement element,
    std::function<bool(FrameworkElement)> enumCallback) {
    auto parent = element;
    while (true) {
        parent = Media::VisualTreeHelper::GetParent(parent)
                     .try_as<FrameworkElement>();
        if (!parent) {
            return nullptr;
        }
        if (enumCallback(parent)) {
            return parent;
        }
    }
}

FrameworkElement GetParentElementByName(FrameworkElement element, PCWSTR name) {
    return EnumParentElements(element, [name](FrameworkElement parent) {
        return parent.Name() == name;
    });
}

FrameworkElement EnumChildElements(
    FrameworkElement element,
    std::function<bool(FrameworkElement)> enumCallback) {
    const int childrenCount = Media::VisualTreeHelper::GetChildrenCount(element);
    for (int i = 0; i < childrenCount; ++i) {
        auto child = Media::VisualTreeHelper::GetChild(element, i)
                         .try_as<FrameworkElement>();
        if (!child) {
            continue;
        }
        if (enumCallback(child)) {
            return child;
        }
    }
    return nullptr;
}

FrameworkElement FindChildByName(FrameworkElement element, PCWSTR name) {
    return EnumChildElements(element, [name](FrameworkElement child) {
        return child.Name() == name;
    });
}

FrameworkElement FindChildByClassName(FrameworkElement element,
                                      PCWSTR className) {
    return EnumChildElements(element, [className](FrameworkElement child) {
        return winrt::get_class_name(child) == className;
    });
}

// Compatible with both legacy SystemTrayFrame root and newer Taskbar.TaskbarFrame
// repeater layout.
FrameworkElement FindSystemTrayFrame(FrameworkElement xamlRootContent) {
    if (winrt::get_class_name(xamlRootContent) != L"Taskbar.TaskbarFrame") {
        return FindChildByClassName(xamlRootContent,
                                    L"SystemTray.SystemTrayFrame");
    }

    FrameworkElement child = xamlRootContent;
    if (!(child = FindChildByName(child, L"RootGrid")) ||
        !(child = FindChildByName(child, L"TaskbarFrameRepeater"))) {
        return nullptr;
    }

    FrameworkElement systemTrayFrame = nullptr;
    EnumChildElements(child, [&systemTrayFrame](FrameworkElement item) {
        if (winrt::get_class_name(item) != L"Taskbar.TaskbarExtensionElement") {
            return false;
        }
        auto extensionElement = item.try_as<Controls::ContentControl>();
        auto content =
            extensionElement
                ? extensionElement.Content().try_as<FrameworkElement>()
                : nullptr;
        if (!content ||
            winrt::get_class_name(content) != L"SystemTray.SystemTrayFrame") {
            return false;
        }
        systemTrayFrame = content;
        return true;
    });

    return systemTrayFrame;
}

FrameworkElement FindChildPanel(FrameworkElement element) {
    return EnumChildElements(element, [](FrameworkElement child) {
        return !!child.try_as<Controls::Panel>();
    });
}

bool IsVolumeIconView(FrameworkElement iconView) {
    if (!iconView) {
        return false;
    }

    FrameworkElement child = iconView;
    if (!(child = FindChildByName(child, L"ContainerGrid"))) {
        return false;
    }
    if (auto cp = FindChildByName(child, L"ContentPresenter")) {
        child = cp;
    }
    if (!(child = FindChildByName(child, L"ContentGrid")) ||
        !(child = FindChildByClassName(child, L"SystemTray.TextIconContent")) ||
        !(child = FindChildByName(child, L"ContainerGrid")) ||
        !(child = FindChildByName(child, L"Base")) ||
        !(child = FindChildByName(child, L"InnerTextBlock"))) {
        return false;
    }

    auto textBlock = child.try_as<Controls::TextBlock>();
    if (!textBlock) {
        return false;
    }

    auto text = textBlock.Text();
    if (text.size() != 1) {
        return false;
    }

    switch (text[0]) {
        case L'\uE74F':  // Mute
        case L'\uE992':  // Volume0
        case L'\uE993':  // Volume1
        case L'\uE994':  // Volume2
        case L'\uE995':  // Volume3
        case L'\uEA85':  // VolumeDisabled
        case L'\uEBC5':  // VolumeBars
            return true;
        default:
            return false;
    }
}

void WalkVisualSubtree(FrameworkElement root,
                       int maxDepth,
                       const std::function<void(FrameworkElement)>& visitor) {
    if (!root || maxDepth < 0) {
        return;
    }
    visitor(root);
    if (maxDepth == 0) {
        return;
    }
    const int count = Media::VisualTreeHelper::GetChildrenCount(root);
    for (int i = 0; i < count; ++i) {
        if (auto child = Media::VisualTreeHelper::GetChild(root, i)
                             .try_as<FrameworkElement>()) {
            WalkVisualSubtree(child, maxDepth - 1, visitor);
        }
    }
}

thread_local bool g_inTooltipGuard = false;

struct TooltipGuardScope {
    bool prev;
    TooltipGuardScope() : prev(g_inTooltipGuard) { g_inTooltipGuard = true; }
    ~TooltipGuardScope() { g_inTooltipGuard = prev; }
};

duo_core::UiLanguage DetectSystemUiLanguage() {
    const LANGID langId = GetUserDefaultUILanguage();
    switch (PRIMARYLANGID(langId)) {
        case LANG_CHINESE: {
            const WORD sub = SUBLANGID(langId);
            if (sub == SUBLANG_CHINESE_SIMPLIFIED ||
                sub == SUBLANG_CHINESE_SINGAPORE) {
                return duo_core::UiLanguage::kChineseSimplified;
            }
            return duo_core::UiLanguage::kChineseTraditional;
        }
        case LANG_JAPANESE:
            return duo_core::UiLanguage::kJapanese;
        case LANG_KOREAN:
            return duo_core::UiLanguage::kKorean;
        default:
            return duo_core::UiLanguage::kEnglish;
    }
}

winrt::hstring GetLatestTooltipHString() {
    duo_core::StatusSnapshot snapCopy;
    {
        std::lock_guard<std::mutex> lock(g_stateMutex);
        snapCopy = g_snapshot;
    }
    return winrt::hstring(
        duo_core::FormatTooltipText(snapCopy, DetectSystemUiLanguage()));
}

void SyncToolTipAnchor(Controls::ToolTip const& tip,
                       FrameworkElement const& button,
                       int tooltipOffset) {
    if (!tip || !button) {
        return;
    }
    using Controls::Primitives::PlacementMode;

    // Anchor via PlacementRect so WinUI docks to the button's top edge
    // (taskbar top border) instead of the mouse cursor's Y coordinate, then
    // inflates upward by tooltipOffset px.
    const float w =
        static_cast<float>((std::max)(button.ActualWidth(), 32.0));
    const float h =
        static_cast<float>((std::max)(button.ActualHeight(), 40.0));
    tip.Placement(PlacementMode::Top);
    tip.PlacementTarget(button);
    tip.PlacementRect(Rect{0.0f, 0.0f, w, h});
    tip.VerticalOffset(static_cast<double>(tooltipOffset));
}

void ApplyTooltipText(Controls::ToolTip const& tip, winrt::hstring const& text) {
    if (!tip) {
        return;
    }
    auto current = winrt::unbox_value_or<winrt::hstring>(tip.Content(), L"");
    if (current != text) {
        TooltipGuardScope guard;
        tip.Content(winrt::box_value(text));
    }
}

std::shared_ptr<DuoMountedView::SavedProperty> SaveLocalValue(
    FrameworkElement const& element,
    DependencyProperty const& property,
    DuoMountedView& view) {
    for (auto const& saved : view.savedProperties) {
        if (saved->element.get() == element && saved->property == property) {
            return saved;
        }
    }

    auto saved = std::make_shared<DuoMountedView::SavedProperty>();
    saved->element = winrt::make_weak(element);
    saved->property = property;
    saved->value = element.ReadLocalValue(property);
    view.savedProperties.push_back(saved);
    return saved;
}

void RestoreLocalValues(DuoMountedView& view) {
    for (auto it = view.savedProperties.rbegin();
         it != view.savedProperties.rend(); ++it) {
        auto element = (*it)->element.get();
        if (!element) {
            continue;
        }
        try {
            if ((*it)->value == DependencyProperty::UnsetValue()) {
                element.ClearValue((*it)->property);
            } else {
                element.SetValue((*it)->property, (*it)->value);
            }
        } catch (...) {
            Wh_Log(L"RestoreLocalValues error %08X", winrt::to_hresult());
        }
    }
    view.savedProperties.clear();
}

void SuppressElementTooltip(FrameworkElement target, DuoMountedView& view) {
    if (!target) {
        return;
    }

    auto saved = SaveLocalValue(
        target, Controls::ToolTipService::ToolTipProperty(), view);

    if (Controls::ToolTipService::GetToolTip(target)) {
        TooltipGuardScope guard;
        Controls::ToolTipService::SetToolTip(
            target, winrt::Windows::Foundation::IInspectable{nullptr});
    }

    for (const auto& entry : view.suppressedChildTooltips) {
        if (entry.element.get() == target) {
            return;
        }
    }

    auto weakTarget = winrt::make_weak(target);
    int64_t token = target.RegisterPropertyChangedCallback(
        Controls::ToolTipService::ToolTipProperty(),
        [weakTarget, saved](DependencyObject const&, DependencyProperty const&) {
            if (g_unloading || g_inTooltipGuard) {
                return;
            }
            auto el = weakTarget.get();
            if (!el || !Controls::ToolTipService::GetToolTip(el)) {
                return;
            }
            saved->value = el.ReadLocalValue(
                Controls::ToolTipService::ToolTipProperty());
            TooltipGuardScope guard;
            Controls::ToolTipService::SetToolTip(
                el, winrt::Windows::Foundation::IInspectable{nullptr});
        });

    view.suppressedChildTooltips.push_back({
        winrt::make_weak(target),
        token,
    });
}

void ConfigureTransparentHitLayer(FrameworkElement contentPresenter,
                                  double targetHitWidth,
                                  DuoMountedView& view) {
    if (!contentPresenter) {
        return;
    }

    // Keep native ContentPresenter visible and hit-testable at Opacity=0 so
    // left-clicking opens Quick Settings and scrolling over the icon adjusts
    // system volume via Windows 11's native Volume tray icon handler.
    SaveLocalValue(contentPresenter, UIElement::VisibilityProperty(), view);
    SaveLocalValue(contentPresenter, UIElement::OpacityProperty(), view);
    SaveLocalValue(contentPresenter, FrameworkElement::WidthProperty(), view);
    SaveLocalValue(contentPresenter, FrameworkElement::MaxWidthProperty(), view);
    SaveLocalValue(contentPresenter,
                   FrameworkElement::HorizontalAlignmentProperty(), view);
    SaveLocalValue(contentPresenter,
                   FrameworkElement::VerticalAlignmentProperty(), view);
    contentPresenter.Visibility(Visibility::Visible);
    contentPresenter.Opacity(0.0);
    contentPresenter.Width(targetHitWidth);
    contentPresenter.MaxWidth(targetHitWidth);
    contentPresenter.HorizontalAlignment(HorizontalAlignment::Stretch);
    contentPresenter.VerticalAlignment(VerticalAlignment::Stretch);

    FrameworkElement itemsPresenter = FindChildByClassName(
        contentPresenter, L"Windows.UI.Xaml.Controls.ItemsPresenter");
    FrameworkElement panel =
        itemsPresenter ? FindChildPanel(itemsPresenter) : nullptr;
    if (!panel) {
        return;
    }

    std::vector<FrameworkElement> itemContainers;
    EnumChildElements(panel, [&](FrameworkElement itemContainer) {
        itemContainers.push_back(itemContainer);
        return false;
    });
    if (itemContainers.empty()) {
        return;
    }

    // Prefer the native Volume icon as the sole transparent hit target so
    // hover-wheel adjusts system volume AND click opens Quick Settings.
    int activeIndex = -1;
    for (int i = 0; i < static_cast<int>(itemContainers.size()); ++i) {
        auto iconView = FindChildByName(itemContainers[i], L"SystemTrayIcon");
        if (IsVolumeIconView(iconView)) {
            activeIndex = i;
            break;
        }
    }
    if (activeIndex < 0) {
        // Default Windows 11 order in ControlCenterButton: [0]=Net, [1]=Volume, [2]=Battery.
        activeIndex = (itemContainers.size() >= 2) ? 1 : 0;
    }

    for (int i = 0; i < static_cast<int>(itemContainers.size()); ++i) {
        auto& itemContainer = itemContainers[i];
        auto iconView = FindChildByName(itemContainer, L"SystemTrayIcon");
        auto containerGrid =
            iconView ? FindChildByName(iconView, L"ContainerGrid") : nullptr;

        if (i == activeIndex) {
            SaveLocalValue(itemContainer, UIElement::VisibilityProperty(), view);
            SaveLocalValue(itemContainer, FrameworkElement::WidthProperty(), view);
            SaveLocalValue(itemContainer, FrameworkElement::MaxWidthProperty(),
                           view);
            SaveLocalValue(
                itemContainer, FrameworkElement::HorizontalAlignmentProperty(),
                view);
            SaveLocalValue(itemContainer,
                           FrameworkElement::VerticalAlignmentProperty(), view);
            itemContainer.Visibility(Visibility::Visible);
            itemContainer.Width(targetHitWidth);
            itemContainer.MaxWidth(targetHitWidth);
            itemContainer.HorizontalAlignment(HorizontalAlignment::Stretch);
            itemContainer.VerticalAlignment(VerticalAlignment::Stretch);
            if (iconView) {
                SaveLocalValue(iconView, FrameworkElement::WidthProperty(), view);
                SaveLocalValue(
                    iconView, FrameworkElement::HorizontalAlignmentProperty(),
                    view);
                SaveLocalValue(
                    iconView, FrameworkElement::VerticalAlignmentProperty(),
                    view);
                iconView.Width(targetHitWidth);
                iconView.HorizontalAlignment(HorizontalAlignment::Stretch);
                iconView.VerticalAlignment(VerticalAlignment::Stretch);
            }
            if (containerGrid) {
                SaveLocalValue(containerGrid, FrameworkElement::WidthProperty(),
                               view);
                SaveLocalValue(
                    containerGrid,
                    FrameworkElement::HorizontalAlignmentProperty(), view);
                SaveLocalValue(
                    containerGrid,
                    FrameworkElement::VerticalAlignmentProperty(), view);
                containerGrid.Width(targetHitWidth);
                containerGrid.HorizontalAlignment(HorizontalAlignment::Stretch);
                containerGrid.VerticalAlignment(VerticalAlignment::Stretch);
            }

            // Suppress every child tooltip in the Volume icon subtree so the
            // Top-aligned 3-line ToolTip on ControlCenterButton is always used.
            WalkVisualSubtree(itemContainer, 10, [&](FrameworkElement node) {
                const bool isTopHitNode =
                    (node == itemContainer || node == iconView ||
                     node == containerGrid);
                if (Controls::ToolTipService::GetToolTip(node) ||
                    isTopHitNode) {
                    SuppressElementTooltip(node, view);
                }
            });
        } else {
            SaveLocalValue(itemContainer, UIElement::VisibilityProperty(), view);
            itemContainer.Visibility(Visibility::Collapsed);
            WalkVisualSubtree(itemContainer, 8, [&](FrameworkElement node) {
                if (Controls::ToolTipService::GetToolTip(node)) {
                    SuppressElementTooltip(node, view);
                }
            });
        }
    }
}

Controls::ToolTip TryFindNativeTrayToolTip(
    FrameworkElement controlCenterButton,
    FrameworkElement contentPresenter) {
    auto inspectElement = [](FrameworkElement el) -> Controls::ToolTip {
        if (!el) {
            return nullptr;
        }
        auto existing = Controls::ToolTipService::GetToolTip(el);
        return existing ? existing.try_as<Controls::ToolTip>() : nullptr;
    };

    if (auto tip = inspectElement(controlCenterButton)) {
        return tip;
    }

    // Deep-scan ControlCenterButton children for any native ToolTip instance.
    if (contentPresenter) {
        Controls::ToolTip found{nullptr};
        WalkVisualSubtree(contentPresenter, 10, [&](FrameworkElement node) {
            if (!found) {
                found = inspectElement(node);
            }
        });
        if (found) {
            return found;
        }
    }

    // Check sibling NotificationCenterButton (clock/notification area).
    if (auto trayGrid =
            GetParentElementByName(controlCenterButton, L"SystemTrayFrameGrid")) {
        if (auto notifBtn =
                FindChildByName(trayGrid, L"NotificationCenterButton")) {
            Controls::ToolTip found{nullptr};
            WalkVisualSubtree(notifBtn, 10, [&](FrameworkElement node) {
                if (!found) {
                    found = inspectElement(node);
                }
            });
            if (found) {
                return found;
            }
        }
    }

    return nullptr;
}

void SetupAlignedToolTip(FrameworkElement controlCenterButton,
                         FrameworkElement contentPresenter,
                         DuoMountedView& view,
                         const duo_core::StatusSnapshot& snap,
                         int tooltipOffset) {
    using Controls::Primitives::PlacementMode;

    Controls::ToolTip toolTip;
    toolTip.Content(winrt::box_value(winrt::hstring(
        duo_core::FormatTooltipText(snap, DetectSystemUiLanguage()))));

    if (auto nativeTip = TryFindNativeTrayToolTip(controlCenterButton,
                                                  contentPresenter)) {
        try {
            if (auto nativeStyle = nativeTip.Style()) {
                toolTip.Style(nativeStyle);
            }
            Wh_Log(L"Inherited native tray tooltip style (offset=%d)",
                   tooltipOffset);
        } catch (...) {
        }
    }

    SyncToolTipAnchor(toolTip, controlCenterButton, tooltipOffset);

    auto weakTip = winrt::make_weak(toolTip);
    auto weakButton = winrt::make_weak(controlCenterButton);
    view.toolTipOpenedToken = toolTip.Opened(
        [weakTip, weakButton](winrt::Windows::Foundation::IInspectable const&,
                              RoutedEventArgs const&) {
            if (g_unloading || g_inTooltipGuard) {
                return;
            }
            auto tip = weakTip.get();
            if (!tip) {
                return;
            }
            ApplyTooltipText(tip, GetLatestTooltipHString());
            if (auto btn = weakButton.get()) {
                int offset = 12;
                {
                    std::lock_guard<std::mutex> lock(g_stateMutex);
                    offset = g_settings.tooltipOffset;
                }
                SyncToolTipAnchor(tip, btn, offset);
            }
        });

    view.sizeChangedToken = controlCenterButton.SizeChanged(
        [weakTip, weakButton](winrt::Windows::Foundation::IInspectable const&,
                              SizeChangedEventArgs const&) {
            if (g_unloading) {
                return;
            }
            auto tip = weakTip.get();
            auto btn = weakButton.get();
            if (!tip || !btn) {
                return;
            }
            int offset = 12;
            {
                std::lock_guard<std::mutex> lock(g_stateMutex);
                offset = g_settings.tooltipOffset;
            }
            SyncToolTipAnchor(tip, btn, offset);
        });

    SaveLocalValue(controlCenterButton,
                   Controls::ToolTipService::ToolTipProperty(), view);
    SaveLocalValue(controlCenterButton,
                   Controls::ToolTipService::PlacementProperty(), view);
    SaveLocalValue(controlCenterButton,
                   Controls::ToolTipService::PlacementTargetProperty(), view);
    Controls::ToolTipService::SetPlacement(controlCenterButton,
                                           PlacementMode::Top);
    Controls::ToolTipService::SetPlacementTarget(controlCenterButton,
                                                 controlCenterButton);
    Controls::ToolTipService::SetToolTip(controlCenterButton, toolTip);

    view.duoToolTip = toolTip;
}

void UnmountView(DuoMountedView& view) {
    StopViewAnimation(view);
    if (view.animationTimer && view.animationTickToken) {
        view.animationTimer.Tick(view.animationTickToken);
        view.animationTickToken = {};
        view.animationTimer = nullptr;
    }

    try {
        if (view.duoToolTip && view.toolTipOpenedToken) {
            view.duoToolTip.Opened(view.toolTipOpenedToken);
            view.toolTipOpenedToken = {};
        }
    } catch (...) {
        Wh_Log(L"Removing tooltip Opened handler failed %08X",
               winrt::to_hresult());
    }

    for (auto const& entry : view.suppressedChildTooltips) {
        if (auto child = entry.element.get()) {
            try {
                if (entry.propChangedToken) {
                    child.UnregisterPropertyChangedCallback(
                        Controls::ToolTipService::ToolTipProperty(),
                        entry.propChangedToken);
                }
            } catch (...) {
                Wh_Log(L"Removing tooltip property callback failed %08X",
                       winrt::to_hresult());
            }
        }
    }
    view.suppressedChildTooltips.clear();

    if (auto button = view.controlCenterButton.get()) {
        try {
            if (view.pointerEnteredToken) {
                button.PointerEntered(view.pointerEnteredToken);
                view.pointerEnteredToken = {};
            }
            if (view.themeChangedToken) {
                button.ActualThemeChanged(view.themeChangedToken);
                view.themeChangedToken = {};
            }
            if (view.sizeChangedToken) {
                button.SizeChanged(view.sizeChangedToken);
                view.sizeChangedToken = {};
            }
        } catch (...) {
            Wh_Log(L"Removing button event handlers failed %08X",
                   winrt::to_hresult());
        }
    }

    try {
        if (auto rootGrid = view.rootGrid.get()) {
            if (auto viewbox = view.duoViewbox.get()) {
                uint32_t idx = 0;
                if (rootGrid.Children().IndexOf(viewbox, idx)) {
                    rootGrid.Children().RemoveAt(idx);
                }
            }
        }
    } catch (...) {
        Wh_Log(L"Removing Duo status view failed %08X", winrt::to_hresult());
    }

    RestoreLocalValues(view);
    view.duoToolTip = nullptr;
}

void RestoreAllMountedViewsOnUiThread() {
    if (!g_mountedViews) {
        return;
    }

    for (auto& view : *g_mountedViews) {
        UnmountView(view);
    }
    g_mountedViews.reset();
}

bool MountOrUpdateControlCenterButton(FrameworkElement controlCenterButton) {
    if (!controlCenterButton || !g_mountedViews) {
        return false;
    }

    auto rootGridEl = FindChildByClassName(controlCenterButton,
                                           L"Windows.UI.Xaml.Controls.Grid");
    auto rootGrid = rootGridEl ? rootGridEl.try_as<Controls::Grid>() : nullptr;
    if (!rootGrid) {
        Wh_Log(L"Failed to locate ControlCenterButton root Grid");
        return false;
    }

    auto contentPresenter = FindChildByName(rootGrid, L"ContentPresenter");
    if (!contentPresenter) {
        Wh_Log(L"Failed to locate ControlCenterButton ContentPresenter");
        return false;
    }

    if (g_unloading) {
        return true;
    }

    for (auto it = g_mountedViews->begin(); it != g_mountedViews->end();) {
        if (!it->controlCenterButton.get() || !it->duoViewbox.get()) {
            UnmountView(*it);
            it = g_mountedViews->erase(it);
        } else {
            ++it;
        }
    }

    duo_core::StatusSnapshot snapCopy;
    duo_core::ModSettings settingsCopy;
    {
        std::lock_guard<std::mutex> lock(g_stateMutex);
        snapCopy = g_snapshot;
        settingsCopy = g_settings;
    }

    const double targetHitWidth = static_cast<double>(settingsCopy.iconSize) + 8.0;

    // Check if already mounted on this button.
    for (auto& view : *g_mountedViews) {
        if (view.controlCenterButton.get() == controlCenterButton &&
            view.duoViewbox.get()) {
            ConfigureTransparentHitLayer(contentPresenter, targetHitWidth, view);
            UpdateMountedViewVisuals(view, snapCopy, settingsCopy);
            return true;
        }
    }

    // Remove any orphaned DuoStatusRoot before fresh mount.
    if (auto orphan = FindChildByName(rootGrid, kDuoRootName)) {
        uint32_t idx = 0;
        if (rootGrid.Children().IndexOf(orphan, idx)) {
            rootGrid.Children().RemoveAt(idx);
        }
    }

    DuoMountedView mounted;
    mounted.controlCenterButton = winrt::make_weak(controlCenterButton);
    mounted.rootGrid = winrt::make_weak(rootGrid);
    mounted.originalContentPresenter = winrt::make_weak(contentPresenter);

    auto viewbox = BuildDuoStatusViewbox(mounted, settingsCopy.iconSize);
    if (!viewbox) {
        Wh_Log(L"BuildDuoStatusViewbox returned null");
        return false;
    }

    if (const uint32_t colCount = rootGrid.ColumnDefinitions().Size();
        colCount > 1) {
        Controls::Grid::SetColumnSpan(viewbox, static_cast<int32_t>(colCount));
    }
    if (const uint32_t rowCount = rootGrid.RowDefinitions().Size();
        rowCount > 1) {
        Controls::Grid::SetRowSpan(viewbox, static_cast<int32_t>(rowCount));
    }

    rootGrid.Children().Append(viewbox);

    try {
        SetupAlignedToolTip(controlCenterButton, contentPresenter, mounted,
                            snapCopy, settingsCopy.tooltipOffset);
    } catch (...) {
        Wh_Log(L"SetupAlignedToolTip error %08X", winrt::to_hresult());
    }

    try {
        ConfigureTransparentHitLayer(contentPresenter, targetHitWidth, mounted);
    } catch (...) {
        Wh_Log(L"ConfigureTransparentHitLayer error %08X", winrt::to_hresult());
    }

    mounted.themeChangedToken = controlCenterButton.ActualThemeChanged(
        [](FrameworkElement const&,
           winrt::Windows::Foundation::IInspectable const&) {
            if (!g_unloading) {
                RefreshAllMountedViewsOnUiThread();
            }
        });

    auto weakButton = winrt::make_weak(controlCenterButton);
    mounted.pointerEnteredToken = controlCenterButton.PointerEntered(
        [weakButton](winrt::Windows::Foundation::IInspectable const&,
                     winrt::Windows::UI::Xaml::Input::
                         PointerRoutedEventArgs const&) {
            if (g_unloading || !g_mountedViews) {
                return;
            }
            auto button = weakButton.get();
            if (!button) {
                return;
            }
            for (auto& mounted : *g_mountedViews) {
                if (mounted.controlCenterButton.get() == button) {
                    mounted.forceAnimationOnNextUpdate = true;
                    RequestUiRefreshFromAnyThread();
                    break;
                }
            }
        });

    UpdateMountedViewVisuals(mounted, snapCopy, settingsCopy);

    g_mountedViews->push_back(std::move(mounted));

    Wh_Log(L"Mounted DuoStatusRoot (size=%d)", settingsCopy.iconSize);
    return true;
}

bool ApplyStyleToXamlRoot(XamlRoot xamlRoot) {
    if (!xamlRoot) {
        Wh_Log(L"ApplyStyleToXamlRoot: xamlRoot is null");
        return false;
    }

    try {
        FrameworkElement rootContent =
            xamlRoot.Content().try_as<FrameworkElement>();
        if (!rootContent) {
            Wh_Log(L"ApplyStyleToXamlRoot: rootContent is null");
            return false;
        }

        FrameworkElement trayFrame = FindSystemTrayFrame(rootContent);
        if (!trayFrame) {
            Wh_Log(L"ApplyStyleToXamlRoot: SystemTrayFrame not found (root=%s)",
                   winrt::get_class_name(rootContent).c_str());
            return false;
        }

        FrameworkElement trayGrid =
            FindChildByName(trayFrame, L"SystemTrayFrameGrid");
        if (!trayGrid) {
            Wh_Log(L"ApplyStyleToXamlRoot: SystemTrayFrameGrid not found");
            return false;
        }

        auto controlCenterButton =
            FindChildByName(trayGrid, L"ControlCenterButton");
        if (!controlCenterButton) {
            Wh_Log(L"ApplyStyleToXamlRoot: ControlCenterButton not found");
            return false;
        }

        return MountOrUpdateControlCenterButton(controlCenterButton);
    } catch (...) {
        Wh_Log(L"ApplyStyleToXamlRoot exception %08X", winrt::to_hresult());
        return false;
    }
}

// ============================================================================
// SystemTray & Taskbar.dll Symbol Hooks (Aligned with Official Windhawk Mods)
// ============================================================================
using IconView_IconView_t = void*(WINAPI*)(void* pThis);
IconView_IconView_t IconView_IconView_Original;
void* WINAPI IconView_IconView_Hook(void* pThis) {
    void* ret = IconView_IconView_Original(pThis);

    if (g_unloading || !g_autoRevokerList) {
        return ret;
    }

    FrameworkElement iconView = nullptr;
    ((IUnknown**)pThis)[1]->QueryInterface(winrt::guid_of<FrameworkElement>(),
                                           winrt::put_abi(iconView));
    if (!iconView) {
        return ret;
    }

    g_autoRevokerList->emplace_back();
    auto autoRevokerIt = g_autoRevokerList->end();
    --autoRevokerIt;

    *autoRevokerIt = iconView.Loaded(
        winrt::auto_revoke_t{},
        [autoRevokerIt](winrt::Windows::Foundation::IInspectable const& sender,
                        RoutedEventArgs const&) {
            if (g_autoRevokerList) {
                g_autoRevokerList->erase(autoRevokerIt);
            }
            if (g_unloading) {
                return;
            }
            auto loadedIcon = sender.try_as<FrameworkElement>();
            if (!loadedIcon) {
                return;
            }
            if (winrt::get_class_name(loadedIcon) == L"SystemTray.IconView" &&
                loadedIcon.Name() == L"SystemTrayIcon") {
                if (auto controlCenterButton = GetParentElementByName(
                        loadedIcon, L"ControlCenterButton")) {
                    MountOrUpdateControlCenterButton(controlCenterButton);
                }
            }
        });

    return ret;
}

using SystemTrayFrame_ConfigureWrapGridColumns_t =
    void(WINAPI*)(void* element, unsigned int itemCount, double width);
SystemTrayFrame_ConfigureWrapGridColumns_t
    SystemTrayFrame_ConfigureWrapGridColumns_Original;
void WINAPI
SystemTrayFrame_ConfigureWrapGridColumns_Hook(void* element,
                                              unsigned int itemCount,
                                              double width) {
    SystemTrayFrame_ConfigureWrapGridColumns_Original(element, itemCount,
                                                      width);
    if (g_unloading) {
        return;
    }

    try {
        DependencyObject depObj = nullptr;
        winrt::copy_from_abi(depObj, *(void**)element);
        auto fe = depObj.try_as<FrameworkElement>();
        if (fe && fe.Name() == L"ControlCenterButton") {
            MountOrUpdateControlCenterButton(fe);
        }
    } catch (...) {
    }
}

void* CTaskBand_ITaskListWndSite_vftable;
void* CSecondaryTaskBand_ITaskListWndSite_vftable;
using CTaskBand_GetTaskbarHost_t = void*(WINAPI*)(void* pThis, void** result);
CTaskBand_GetTaskbarHost_t CTaskBand_GetTaskbarHost_Original;
void* TaskbarHost_FrameHeight_Original;
using CSecondaryTaskBand_GetTaskbarHost_t = void*(WINAPI*)(void* pThis,
                                                           void** result);
CSecondaryTaskBand_GetTaskbarHost_t CSecondaryTaskBand_GetTaskbarHost_Original;
using std__Ref_count_base__Decref_t = void(WINAPI*)(void* pThis);
std__Ref_count_base__Decref_t std__Ref_count_base__Decref_Original;

XamlRoot XamlRootFromTaskbarHostSharedPtr(void* taskbarHostSharedPtr[2]) {
    if (!taskbarHostSharedPtr[0] && !taskbarHostSharedPtr[1]) {
        return nullptr;
    }

    size_t taskbarElementIUnknownOffset = 0x10;
#if defined(_M_X64)
    {
        const BYTE* b = (const BYTE*)TaskbarHost_FrameHeight_Original;
        if (b[0] == 0x48 && b[1] == 0x83 && b[2] == 0xEC && b[4] == 0x48 &&
            b[5] == 0x83 && b[6] == 0xC1 && b[7] <= 0x7F) {
            taskbarElementIUnknownOffset = b[7];
        } else {
            Wh_Log(L"Unsupported TaskbarHost::FrameHeight prologue");
        }
    }
#elif defined(_M_ARM64)
    {
        const DWORD* p = (const DWORD*)TaskbarHost_FrameHeight_Original;
        if (p[0] == 0xD503237F && (p[1] & 0xFFC07FFF) == 0xA9807BFD &&
            p[2] == 0x910003FD && (p[3] & 0xFFF00FE0) == 0xF8400C00) {
            taskbarElementIUnknownOffset = (p[3] >> 12) & 0xFF;
        } else {
            Wh_Log(L"Unsupported TaskbarHost::FrameHeight prologue");
        }
    }
#else
#error "Unsupported architecture"
#endif

    auto* taskbarElementIUnknown =
        *(IUnknown**)((BYTE*)taskbarHostSharedPtr[0] +
                      taskbarElementIUnknownOffset);

    FrameworkElement taskbarElement = nullptr;
    if (taskbarElementIUnknown) {
        taskbarElementIUnknown->QueryInterface(
            winrt::guid_of<FrameworkElement>(), winrt::put_abi(taskbarElement));
    }

    auto result = taskbarElement ? taskbarElement.XamlRoot() : nullptr;
    std__Ref_count_base__Decref_Original(taskbarHostSharedPtr[1]);
    return result;
}

XamlRoot GetTaskbarXamlRoot(HWND hTaskbarWnd) {
    HWND hTaskSwWnd = (HWND)GetPropW(hTaskbarWnd, L"TaskbandHWND");
    if (!hTaskSwWnd) {
        return nullptr;
    }

    void* taskBand = (void*)GetWindowLongPtrW(hTaskSwWnd, 0);
    if (!taskBand) {
        return nullptr;
    }

    void* taskBandForSite = taskBand;
    for (int i = 0; *(void**)taskBandForSite != CTaskBand_ITaskListWndSite_vftable;
         ++i) {
        if (i == 20) {
            return nullptr;
        }
        taskBandForSite = (void**)taskBandForSite + 1;
    }

    void* taskbarHostSharedPtr[2]{};
    CTaskBand_GetTaskbarHost_Original(taskBandForSite, taskbarHostSharedPtr);
    return XamlRootFromTaskbarHostSharedPtr(taskbarHostSharedPtr);
}

XamlRoot GetSecondaryTaskbarXamlRoot(HWND hSecondaryTaskbarWnd) {
    HWND hTaskSwWnd = FindWindowExW(hSecondaryTaskbarWnd, nullptr, L"WorkerW",
                                    nullptr);
    if (!hTaskSwWnd) {
        return nullptr;
    }

    void* taskBand = (void*)GetWindowLongPtrW(hTaskSwWnd, 0);
    if (!taskBand) {
        return nullptr;
    }

    void* taskBandForSite = taskBand;
    for (int i = 0;
         *(void**)taskBandForSite != CSecondaryTaskBand_ITaskListWndSite_vftable;
         ++i) {
        if (i == 20) {
            return nullptr;
        }
        taskBandForSite = (void**)taskBandForSite + 1;
    }

    void* taskbarHostSharedPtr[2]{};
    CSecondaryTaskBand_GetTaskbarHost_Original(taskBandForSite,
                                               taskbarHostSharedPtr);
    return XamlRootFromTaskbarHostSharedPtr(taskbarHostSharedPtr);
}

bool RunFromWindowThread(HWND hWnd,
                         RunFromWindowThreadProc_t proc,
                         void* procParam) {
    static const UINT runMsg =
        RegisterWindowMessageW(L"Windhawk_RunFromWindowThread_" WH_MOD_ID);

    struct PARAM {
        RunFromWindowThreadProc_t proc;
        void* procParam;
    };

    DWORD dwThreadId = GetWindowThreadProcessId(hWnd, nullptr);
    if (dwThreadId == 0) {
        return false;
    }
    if (dwThreadId == GetCurrentThreadId()) {
        proc(procParam);
        return true;
    }

    HHOOK hook = SetWindowsHookExW(
        WH_CALLWNDPROC,
        [](int nCode, WPARAM wParam, LPARAM lParam) -> LRESULT {
            if (nCode == HC_ACTION) {
                const auto* cwp = reinterpret_cast<const CWPSTRUCT*>(lParam);
                if (cwp->message == runMsg) {
                    auto* param = reinterpret_cast<PARAM*>(cwp->lParam);
                    param->proc(param->procParam);
                }
            }
            return CallNextHookEx(nullptr, nCode, wParam, lParam);
        },
        nullptr, dwThreadId);
    if (!hook) {
        return false;
    }

    PARAM param{proc, procParam};
    SendMessageW(hWnd, runMsg, 0, reinterpret_cast<LPARAM>(&param));
    UnhookWindowsHookEx(hook);
    return true;
}

void LoadSettings() {
    duo_core::ModSettings next;

    PCWSTR colorStyleStr = Wh_GetStringSetting(L"colorStyle");
    if (wcscmp(colorStyleStr, L"monochrome") == 0) {
        next.colorStyle = duo_core::ColorStyle::kMonochrome;
    } else {
        next.colorStyle = duo_core::ColorStyle::kSemantic;
    }
    Wh_FreeStringSetting(colorStyleStr);

    next.iconSize = std::clamp(Wh_GetIntSetting(L"iconSize"), 16, 48);

    next.animations = Wh_GetIntSetting(L"animations") != 0;
    next.animationDurationMs =
        std::clamp(Wh_GetIntSetting(L"animationDuration"), 80, 800);

    PCWSTR ringThicknessStr = Wh_GetStringSetting(L"ringThickness");
    if (wcscmp(ringThicknessStr, L"1.4") == 0) {
        next.ringThickness = 1.4;
    } else if (wcscmp(ringThicknessStr, L"2.6") == 0) {
        next.ringThickness = 2.6;
    } else if (wcscmp(ringThicknessStr, L"3.2") == 0) {
        next.ringThickness = 3.2;
    } else {
        next.ringThickness = 2.0;
    }
    Wh_FreeStringSetting(ringThicknessStr);

    next.trackOpacity =
        std::clamp(Wh_GetIntSetting(L"trackOpacity"), 0, 60) / 100.0;
    next.lowBatteryThreshold =
        std::clamp(Wh_GetIntSetting(L"lowBatteryThreshold"), 5, 50);

    next.tooltipOffset =
        std::clamp(Wh_GetIntSetting(L"tooltipOffset"), 0, 48);

    std::lock_guard<std::mutex> lock(g_stateMutex);
    g_settings = next;
}

void ApplyToAllTaskbars(bool rebuild = false) {
    HWND hTaskbarWnd = FindCurrentProcessTaskbarWnd();
    if (!hTaskbarWnd) {
        Wh_Log(L"No Shell_TrayWnd found");
        return;
    }

    bool rebuildRequested = rebuild;
    RunFromWindowThread(
        hTaskbarWnd,
        [](void* parameter) {
            const bool rebuild = *static_cast<const bool*>(parameter);
            if (g_autoRevokerList) {
                g_autoRevokerList->clear();
            }

            if (g_unloading) {
                RestoreAllMountedViewsOnUiThread();
            } else if (rebuild) {
                RestoreAllMountedViewsOnUiThread();
                g_mountedViews.emplace();
            }

            EnumThreadWindows(
                GetCurrentThreadId(),
                [](HWND hWnd, LPARAM) -> BOOL {
                    WCHAR className[32]{};
                    if (!GetClassNameW(hWnd, className, ARRAYSIZE(className))) {
                        return TRUE;
                    }

                    XamlRoot xamlRoot = nullptr;
                    if (_wcsicmp(className, L"Shell_TrayWnd") == 0) {
                        xamlRoot = GetTaskbarXamlRoot(hWnd);
                    } else if (_wcsicmp(className, L"Shell_SecondaryTrayWnd") ==
                               0) {
                        xamlRoot = GetSecondaryTaskbarXamlRoot(hWnd);
                    } else {
                        return TRUE;
                    }

                    if (!xamlRoot) {
                        Wh_Log(L"Getting XamlRoot failed for %s", className);
                    } else {
                        ApplyStyleToXamlRoot(xamlRoot);
                    }
                    return TRUE;
                },
                0);

            if (g_unloading) {
                g_autoRevokerList.reset();
            }
        },
        &rebuildRequested);
}

bool HookSystemTraySymbols(HMODULE module) {
    // SystemTray.dll, Taskbar.View.dll, ExplorerExtensions.dll
    WindhawkUtils::SYMBOL_HOOK systemTrayHooks[] = {
        {
            {LR"(public: __cdecl winrt::SystemTray::implementation::IconView::IconView(void))"},
            &IconView_IconView_Original,
            IconView_IconView_Hook,
        },
        {
            {LR"(private: static void __cdecl winrt::SystemTray::implementation::SystemTrayFrame::ConfigureWrapGridColumns(struct winrt::Windows::UI::Xaml::DependencyObject const &,unsigned int,double))"},
            &SystemTrayFrame_ConfigureWrapGridColumns_Original,
            SystemTrayFrame_ConfigureWrapGridColumns_Hook,
            true,
        },
    };

    return WindhawkUtils::HookSymbols(module, systemTrayHooks,
                                      ARRAYSIZE(systemTrayHooks));
}

VS_FIXEDFILEINFO* GetModuleVersionInfo(HMODULE hModule) {
    void* pFixedFileInfo = nullptr;
    UINT uPtrLen = 0;

    HRSRC hResource =
        FindResourceW(hModule, MAKEINTRESOURCEW(VS_VERSION_INFO), RT_VERSION);
    if (hResource) {
        HGLOBAL hGlobal = LoadResource(hModule, hResource);
        if (hGlobal) {
            void* pData = LockResource(hGlobal);
            if (pData) {
                if (!VerQueryValueW(pData, L"\\", &pFixedFileInfo, &uPtrLen) ||
                    uPtrLen == 0) {
                    pFixedFileInfo = nullptr;
                }
            }
        }
    }
    return static_cast<VS_FIXEDFILEINFO*>(pFixedFileInfo);
}

HMODULE GetSystemTrayModuleHandle() {
    HMODULE module = GetModuleHandleW(L"SystemTray.dll");
    if (!module) {
        module = GetModuleHandleW(L"Taskbar.View.dll");
        if (module) {
            // Starting with Taskbar.View.dll 2604+, SystemTray moved into
            // SystemTray.dll.
            VS_FIXEDFILEINFO* fixedFileInfo = GetModuleVersionInfo(module);
            WORD moduleMajor =
                fixedFileInfo ? HIWORD(fixedFileInfo->dwFileVersionMS) : 0;
            if (!moduleMajor || moduleMajor >= 2604) {
                module = nullptr;
            }
        }
    }
    if (!module) {
        module = GetModuleHandleW(L"ExplorerExtensions.dll");
    }
    return module;
}

void HandleLoadedModuleIfSystemTray(HMODULE module) {
    if (!g_systemTrayModuleHooked && GetSystemTrayModuleHandle() == module &&
        !g_systemTrayModuleHooked.exchange(true)) {
        if (HookSystemTraySymbols(module)) {
            Wh_ApplyHookOperations();
        }
    }
}

using LoadLibraryExW_t = decltype(&LoadLibraryExW);
LoadLibraryExW_t LoadLibraryExW_Original;
HMODULE WINAPI LoadLibraryExW_Hook(LPCWSTR lpLibFileName,
                                   HANDLE hFile,
                                   DWORD dwFlags) {
    HMODULE module = LoadLibraryExW_Original(lpLibFileName, hFile, dwFlags);
    if (module) {
        HandleLoadedModuleIfSystemTray(module);
    }
    return module;
}

bool HookTaskbarDllSymbols() {
    HMODULE module =
        LoadLibraryExW(L"taskbar.dll", nullptr, LOAD_LIBRARY_SEARCH_SYSTEM32);
    if (!module) {
        Wh_Log(L"Failed to load taskbar.dll");
        return false;
    }

    WindhawkUtils::SYMBOL_HOOK taskbarDllHooks[] = {
        {
            {LR"(const CTaskBand::`vftable'{for `ITaskListWndSite'})"},
            &CTaskBand_ITaskListWndSite_vftable,
        },
        {
            {LR"(const CSecondaryTaskBand::`vftable'{for `ITaskListWndSite'})"},
            &CSecondaryTaskBand_ITaskListWndSite_vftable,
        },
        {
            {LR"(public: virtual class std::shared_ptr<class TaskbarHost> __cdecl CTaskBand::GetTaskbarHost(void)const )"},
            &CTaskBand_GetTaskbarHost_Original,
        },
        {
            {LR"(public: int __cdecl TaskbarHost::FrameHeight(void)const )"},
            &TaskbarHost_FrameHeight_Original,
        },
        {
            {LR"(public: virtual class std::shared_ptr<class TaskbarHost> __cdecl CSecondaryTaskBand::GetTaskbarHost(void)const )"},
            &CSecondaryTaskBand_GetTaskbarHost_Original,
        },
        {
            {LR"(public: void __cdecl std::_Ref_count_base::_Decref(void))"},
            &std__Ref_count_base__Decref_Original,
        },
    };

    return WindhawkUtils::HookSymbols(module, taskbarDllHooks,
                                      ARRAYSIZE(taskbarDllHooks));
}

}  // namespace

// ============================================================================
// Windhawk Mod Lifecycle Entrypoints
// ============================================================================
BOOL Wh_ModInit() {
    Wh_Log(L"Init taskbar-iphone-duo-status");

    LoadSettings();

    if (HMODULE systemTrayModule = GetSystemTrayModuleHandle()) {
        g_systemTrayModuleHooked = true;
        if (!HookSystemTraySymbols(systemTrayModule)) {
            return FALSE;
        }
    } else {
        HMODULE kernelBaseModule = GetModuleHandleW(L"kernelbase.dll");
        auto pLoadLibraryExW = reinterpret_cast<decltype(&LoadLibraryExW)>(
            GetProcAddress(kernelBaseModule, "LoadLibraryExW"));
        WindhawkUtils::SetFunctionHook(pLoadLibraryExW, LoadLibraryExW_Hook,
                                       &LoadLibraryExW_Original);
    }

    if (!HookTaskbarDllSymbols()) {
        return FALSE;
    }

    return TRUE;
}

void Wh_ModAfterInit() {
    if (!g_systemTrayModuleHooked) {
        if (HMODULE systemTrayModule = GetSystemTrayModuleHandle()) {
            if (!g_systemTrayModuleHooked.exchange(true)) {
                if (HookSystemTraySymbols(systemTrayModule)) {
                    Wh_ApplyHookOperations();
                }
            }
        }
    }

    // Populate initial synchronous power snapshot before first render.
    {
        duo_core::StatusSnapshot initial;
        ReadBatteryStatus(initial);
        std::lock_guard<std::mutex> lock(g_stateMutex);
        g_snapshot = initial;
    }

    ApplyToAllTaskbars();
    StartMonitorThread();
}

void Wh_ModBeforeUninit() {
    g_unloading = true;
    StopMonitorThread();
    ApplyToAllTaskbars();
}

void Wh_ModUninit() {
    Wh_Log(L"Uninit taskbar-iphone-duo-status");
}

void Wh_ModSettingsChanged() {
    LoadSettings();
    ApplyToAllTaskbars(true);
}


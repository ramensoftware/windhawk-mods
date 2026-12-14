// ==WindhawkMod==
// @id              taskbar-tray-system-icon-tweaks-plus
// @name            Taskbar tray system icon tweaks PLUS+
// @description     Customize system tray icons, hover reveal, and clock visibility across monitors.
// @description:ru-RU Настройка системных значков, появления при наведении и часов на мониторах.
// @version         1.0
// @author          deevyking
// @github          https://github.com/deevyking
// @license         GPL-3.0
// @include         explorer.exe
// @architecture    x86-64
// @compilerOptions -lole32 -loleaut32 -lruntimeobject -lversion -luiautomationcore
// ==/WindhawkMod==

// Source code is published under The GNU General Public License v3.0.
//
// For bug reports and feature requests, please open an issue here:
// https://github.com/ramensoftware/windhawk-mods/issues
//
// For pull requests, development takes place here:
// https://github.com/ramensoftware/windhawk-mods

// ==WindhawkModReadme==
/*
# Taskbar tray system icon tweaks PLUS+

Based on the original Taskbar tray system icon tweaks mod by
[m417z](https://github.com/m417z). The original license and project credit
are preserved.

Customize Windows 11 system tray icons, reveal them as the pointer approaches,
and choose which taskbars show the clock. Hover icons can appear together or
sequentially. The dynamic keyboard layout indicator uses the Windows language
icon and supports installed languages and layouts.

On Windows 11, network, volume, and (on battery-powered devices) battery share
the Quick Settings button and move as one group. Primary and secondary taskbars
are supported. A pinned battery stays visible while other icons follow their
own settings.

## Русский

Мод основан на оригинальном Taskbar tray system icon tweaks авторства
[m417z](https://github.com/m417z); авторство исходного проекта и лицензия
сохранены.

Мод позволяет настраивать системные значки Windows 11, показывать их при
приближении указателя, выбирать панели задач для часов и задавать режим
анимации появления значков. Динамический индикатор раскладки использует
системный значок языка Windows и поддерживает установленные языки и раскладки.

В Windows 11 сеть, громкость и, на устройствах с батареей, батарея находятся
в общей кнопке быстрых настроек. Поддерживаются основная и дополнительные
панели задач. Закреплённая батарея остаётся видимой при появлении значков по
наведению.
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- hideVolumeIcon: false
  $name: Hide volume icon
  $name:ru-RU: Скрыть значок громкости
  $description: Hide the volume icon from the system tray.
  $description:ru-RU: Скрыть значок громкости в системном трее.

- hideNetworkIcon: false
  $name: Hide network icon
  $name:ru-RU: Скрыть значок сети
  $description: Hide the network icon from the system tray.
  $description:ru-RU: Скрыть значок сети в системном трее.

- hideBatteryIcon: false
  $name: Hide battery icon
  $name:ru-RU: Скрыть значок батареи
  $description: Hide the battery icon from the system tray.
  $description:ru-RU: Скрыть значок батареи в системном трее.

- pinBatteryIcon: false
  $name: Keep battery icon visible
  $name:ru-RU: Всегда показывать значок батареи
  $description: Keep the battery visible while hover reveal hides other icons. Overrides Hide battery icon.
  $description:ru-RU: Оставлять батарею видимой, когда остальные значки скрыты до наведения. Имеет приоритет над настройкой «Скрыть значок батареи».

- grayscaleBatteryIcon: false
  $name: Use a monochrome battery icon
  $name:ru-RU: Монохромный значок батареи
  $description: Show the battery icon in the standard text color instead of using its colored style.
  $description:ru-RU: Показывать значок батареи стандартным цветом текста вместо цветного.

- hideMicrophoneIcon: false
  $name: Hide microphone icon
  $name:ru-RU: Скрыть значок микрофона
  $description: Hide the microphone icon from the system tray.
  $description:ru-RU: Скрыть значок микрофона в системном трее.

- hideGeolocationIcon: false
  $name: Hide location icon
  $name:ru-RU: Скрыть значок геолокации
  $description: Hide the location icon from the system tray.
  $description:ru-RU: Скрыть значок геолокации в системном трее.

- hideStudioEffectsIcon: false
  $name: Hide Studio Effects icon
  $name:ru-RU: Скрыть значок Studio Effects
  $description: Hide the Windows Studio Effects icon from the system tray.
  $description:ru-RU: Скрыть значок Windows Studio Effects в системном трее.

- hideRecallIcon: false
  $name: Hide Recall icon
  $name:ru-RU: Скрыть значок Recall
  $description: Hide the Recall icon from the system tray.
  $description:ru-RU: Скрыть значок Recall в системном трее.

- hideLanguageBar: false
  $name: Hide language bar
  $name:ru-RU: Скрыть языковую панель
  $description: Hide the Windows language bar.
  $description:ru-RU: Скрыть языковую панель Windows.

- hideLanguageSupplementaryIcons: false
  $name: Hide additional language bar icons
  $name:ru-RU: Скрыть дополнительные значки языковой панели
  $description: Hide supplementary icons shown by the Windows language bar.
  $description:ru-RU: Скрыть дополнительные значки языковой панели Windows.

- dynamicLanguageBar: false
  $name: Dynamic keyboard layout indicator
  $name:ru-RU: Динамический индикатор раскладки
  $description: Move the language indicator left of the tray chevron. Show it after a layout change or a click in an editable text field, then hide it.
  $description:ru-RU: Переместить индикатор левее стрелки трея. Показывать его после смены раскладки или щелчка по редактируемому текстовому полю, затем скрывать.

- languageAnimationSpeedPercent: 100
  $name: Layout indicator animation speed (%)
  $name:ru-RU: Скорость анимации индикатора раскладки (%)
  $description: Set the fade duration for the layout indicator. 100% is 350 ms; lower values are slower. Supported values range from 5 to 500.
  $description:ru-RU: Задаёт длительность анимации индикатора. При 100% она длится 350 мс; меньшие значения замедляют её. Допустимый диапазон — от 5 до 500.

- hideBellIcon: never
  $name: Hide notification bell
  $name:ru-RU: Скрывать значок уведомлений
  $description: Choose when to hide the notification bell.
  $description:ru-RU: Выберите, когда скрывать значок уведомлений.
  $options:
    - never: Never
    - whenInactive: When there are no new notifications
    - whenInactiveAndNoDnd: When there are no new notifications and Do Not Disturb is off
    - always: Always
  $options:ru-RU:
    - never: Никогда
    - whenInactive: Когда нет новых уведомлений
    - whenInactiveAndNoDnd: Когда нет новых уведомлений и выключен режим «Не беспокоить»
    - always: Всегда

- showDesktopButtonWidth: 12
  $name: Show desktop button width
  $name:ru-RU: Ширина кнопки «Показать рабочий стол»
  $description: Set the width of the Show desktop button. On a vertical taskbar, this sets its height.
  $description:ru-RU: Задаёт ширину кнопки «Показать рабочий стол». На вертикальной панели задач задаёт её высоту.

- chevronSpacing: 4
  $name: Hidden icons chevron spacing (px)
  $name:ru-RU: Отступ стрелки скрытых значков (px)
  $description: Set the extra gap between the tray chevron and system icons.
  $description:ru-RU: Задаёт дополнительный зазор между стрелкой трея и системными значками.

- trayAreaOffset: 0
  $name: Tray area offset (px)
  $name:ru-RU: Отступ области трея от края (px)
  $description: Move the system icon group and chevron inward from the screen edge. The clock stays in its native position.
  $description:ru-RU: Сдвигает группу системных значков и стрелку внутрь от края экрана. Часы остаются на штатном месте.

- hoverReveal: false
  $name: Reveal icons near the pointer
  $name:ru-RU: Показывать значки при приближении указателя
  $description: Fade tray icons in near the pointer. The clock remains visible according to Show date and time.
  $description:ru-RU: Плавно показывать значки трея рядом с указателем. Часы остаются видимыми согласно настройке отображения даты и времени.

- hoverRadiusPercent: 100
  $name: Reveal radius (%)
  $name:ru-RU: Радиус появления (%)
  $description: Set the reveal distance from the tray area as a percentage of its longest side. 0 reveals icons only when the pointer is inside the area.
  $description:ru-RU: Задаёт расстояние появления от области трея в процентах от её длинной стороны. При 0 значки появляются, только когда указатель находится внутри области.

- hoverSpeedPercent: 100
  $name: Hover animation speed (%)
  $name:ru-RU: Скорость анимации при наведении (%)
  $description: Set the fade duration. 100% is 350 ms; lower values are slower. Supported values range from 5 to 500.
  $description:ru-RU: Задаёт длительность анимации. При 100% она длится 350 мс; меньшие значения замедляют её. Допустимый диапазон — от 5 до 500.

- hoverAnimationMode: together
  $name: Hover animation mode
  $name:ru-RU: Режим анимации при наведении
  $description: Choose whether tray icons appear at once or in sequence.
  $description:ru-RU: Выберите, показывать значки трея одновременно или по очереди.
  $options:
    - together: All at once
    - sequential: Sequentially
  $options:ru-RU:
    - together: Все сразу
    - sequential: По очереди

- clockDisplayMode: all
  $name: Show date and time
  $name:ru-RU: Показывать дату и время
  $description: Choose which taskbars display the clock and date.
  $description:ru-RU: Выберите, на каких панелях задач показывать часы и дату.
  $options:
    - none: None
    - primary: Primary monitor only
    - secondary: Secondary monitors only
    - all: All monitors
  $options:ru-RU:
    - none: Не показывать
    - primary: Только на основном мониторе
    - secondary: Только на дополнительных мониторах
    - all: На всех мониторах
*/
// ==/WindhawkModSettings==

#include <windhawk_utils.h>

#include <algorithm>
#include <array>
#include <atomic>
#include <chrono>
#include <cmath>
#include <functional>
#include <iterator>
#include <limits>
#include <list>
#include <new>
#include <optional>
#include <string>
#include <vector>

#include <UIAutomation.h>

#undef GetCurrentTime

#include <winrt/Windows.Foundation.Collections.h>
#include <winrt/Windows.Foundation.h>
#include <winrt/Windows.UI.Composition.h>
#include <winrt/Windows.UI.Core.h>
#include <winrt/Windows.UI.Xaml.Automation.h>
#include <winrt/Windows.UI.Xaml.Controls.h>
#include <winrt/Windows.UI.Xaml.Hosting.h>
#include <winrt/Windows.UI.Xaml.Media.h>
#include <winrt/Windows.UI.Xaml.h>
#include <winrt/base.h>

using namespace winrt::Windows::UI::Xaml;
namespace Foundation = winrt::Windows::Foundation;
namespace XamlHosting = winrt::Windows::UI::Xaml::Hosting;

enum class HideBellIcon {
    never,
    whenInactive,
    whenInactiveAndNoDnd,
    always,
};

enum class ClockDisplayMode {
    none,
    primary,
    secondary,
    all,
};

enum class HoverAnimationMode {
    together,
    sequential,
};

struct {
    bool hideVolumeIcon;
    bool hideNetworkIcon;
    bool hideBatteryIcon;
    bool pinBatteryIcon;
    bool grayscaleBatteryIcon;
    bool hideMicrophoneIcon;
    bool hideGeolocationIcon;
    bool hideStudioEffectsIcon;
    bool hideRecallIcon;
    bool hideLanguageBar;
    bool hideLanguageSupplementaryIcons;
    HideBellIcon hideBellIcon;
    int showDesktopButtonWidth;
    int chevronSpacing;
    int trayAreaOffset;
    bool dynamicLanguageBar;
    int languageAnimationSpeedPercent;
    bool hoverReveal;
    int hoverRadiusPercent;
    int hoverSpeedPercent;
    HoverAnimationMode hoverAnimationMode;
    ClockDisplayMode clockDisplayMode;
} g_settings;

bool IsClockEnabledOnTaskbar(bool isPrimaryTaskbar) {
    return g_settings.clockDisplayMode == ClockDisplayMode::all ||
           (g_settings.clockDisplayMode == ClockDisplayMode::primary &&
            isPrimaryTaskbar) ||
           (g_settings.clockDisplayMode == ClockDisplayMode::secondary &&
            !isPrimaryTaskbar);
}

std::atomic<bool> g_systemTrayModuleHooked;
std::atomic<bool> g_unloading;

using FrameworkElementLoadedEventRevoker = winrt::impl::event_revoker<
    IFrameworkElement,
    &winrt::impl::abi<IFrameworkElement>::type::remove_Loaded>;

[[clang::no_destroy]] std::optional<
    std::list<FrameworkElementLoadedEventRevoker>> g_autoRevokerList{
    std::in_place};

struct MainStackTextBlockState {
    winrt::weak_ref<Controls::TextBlock> textBlock;
    int64_t textChangedToken{0};
};

std::vector<MainStackTextBlockState> g_mainStackTextBlockStates;

struct BellIconState {
    winrt::weak_ref<FrameworkElement> element;
    int64_t automationNameChangedToken{0};
};

std::vector<BellIconState> g_bellIconStates;

winrt::weak_ref<FrameworkElement> g_controlCenterPanel;
winrt::event_token g_controlCenterPanelSizeChangedToken;

struct BatteryTextBlockState {
    winrt::weak_ref<Controls::TextBlock> textBlock;
    Media::Brush savedForeground{nullptr};
    int64_t foregroundChangedToken{0};
};

[[clang::no_destroy]] std::optional<std::vector<BatteryTextBlockState>>
    g_batteryTextBlockStates{std::in_place};

// Local MinWidth/MaxWidth values (MinHeight/MaxHeight if vertical) replaced by
// the show desktop size override, nullopt for a property that had no local
// value.
struct ShowDesktopSizeState {
    winrt::weak_ref<FrameworkElement> element;
    bool vertical;
    std::optional<double> savedMin;
    std::optional<double> savedMax;
};

std::vector<ShowDesktopSizeState> g_showDesktopSizeStates;

struct OrientationStatesSubscription {
    winrt::weak_ref<VisualStateGroup> group;
    winrt::event_token currentStateChangedToken;
};

std::vector<OrientationStatesSubscription> g_orientationStatesSubscriptions;

struct TrayHoverElementState {
    winrt::weak_ref<FrameworkElement> element;
    float originalOpacity;
    float lastTargetOpacity;
};

struct TrayHoverSizeChangedSubscription {
    winrt::weak_ref<FrameworkElement> element;
    winrt::event_token token{};
};

struct TrayHoverState {
    winrt::weak_ref<FrameworkElement> frame;
    winrt::weak_ref<XamlRoot> xamlRoot;
    HWND taskbarWnd;
    bool isPrimaryTaskbar{};
    std::vector<winrt::weak_ref<FrameworkElement>> boundsElements;
    std::vector<TrayHoverElementState> elements;
    HoverAnimationMode animationMode{HoverAnimationMode::together};
    std::vector<TrayHoverSizeChangedSubscription> sizeChangedSubscriptions;
    winrt::event_token frameSizeChangedToken{};
    winrt::event_token layoutUpdatedToken{};
    Foundation::Rect boundsRect{};
    bool boundsValid{};
    bool boundsDirty{true};
    ULONGLONG boundsLastRefresh{};
    ULONGLONG targetTreeLastCheck{};
    POINT taskbarClientOriginScreen{};
    float frameOriginX{};
    float frameOriginY{};
    double rasterizationScale{1.0};
    bool cursorTransformValid{};
};

std::vector<TrayHoverState> g_trayHoverStates;

struct DynamicLanguageState {
    winrt::weak_ref<FrameworkElement> element;
    int64_t visibilityChangedToken{0};
    Visibility originalVisibility;
    float originalOpacity;
    bool shown;
    bool fadingOut;
    ULONGLONG collapseAt;
};

struct LanguagePlacementState {
    winrt::weak_ref<FrameworkElement> parent;
    winrt::weak_ref<FrameworkElement> languageStack;
    winrt::weak_ref<FrameworkElement> chevronStack;
    bool isGrid;
    int languageColumn;
    int languageRow;
    int chevronColumn;
    int chevronRow;
    std::vector<winrt::weak_ref<FrameworkElement>> originalPanelOrder;
};

std::vector<DynamicLanguageState> g_dynamicLanguageStates;
std::vector<LanguagePlacementState> g_languagePlacementStates;
ULONGLONG g_languageIndicatorHideAt;
UINT_PTR g_behaviorTimerId;
ULONGLONG g_behaviorTimerDeadline;
UINT_PTR g_startupApplyRetryTimerId;
unsigned int g_startupApplyRetryAttempts;
std::atomic<bool> g_startupApplyWorkerRunning;
bool g_primaryTaskbarFrameReady;
UINT_PTR g_hoverUpdateTimerId;
std::atomic<bool> g_hoverUpdatePending{false};
std::atomic<HWND> g_hoverMessageWindow{nullptr};
std::atomic<DWORD> g_hoverUiThreadId{0};
std::atomic<DWORD> g_taskbarUiThreadId{0};
constexpr UINT kHoverRequestMessage = WM_APP + 0x3A3;
constexpr UINT kHoverShutdownMessage = WM_APP + 0x3A4;
constexpr UINT_PTR kHoverUpdateTimerId = 1;
std::atomic<bool> g_uiAutomationUnavailableLogged;
std::atomic<bool> g_dynamicLanguageBarEnabled{false};
std::atomic<bool> g_hoverRevealEnabled{false};
std::atomic<bool> g_inputMonitorNeeded{false};
std::atomic<bool> g_foregroundMonitorThreadRunning{false};
std::atomic<DWORD> g_foregroundMonitorThreadId{0};
std::atomic<HANDLE> g_foregroundMonitorThreadHandle{nullptr};
constexpr UINT kForegroundMonitorUpdateMessage = WM_APP + 0x3A2;
constexpr UINT kForegroundWindowChangedMessage = WM_APP + 0x3A5;
constexpr wchar_t kHoverMessageWindowClassName[] =
    L"Windhawk_TrayHoverUpdate_" WH_MOD_ID;
std::atomic<bool> g_textInputClickWorkerRunning{false};
std::atomic<HANDLE> g_textInputClickRequestEvent{nullptr};
SRWLOCK g_textInputClickEventLock = SRWLOCK_INIT;
std::atomic<LONG> g_textInputClickX{0};
std::atomic<LONG> g_textInputClickY{0};
std::atomic<bool> g_textInputClickPending{false};
std::atomic<HANDLE> g_textInputClickWorkerHandle{nullptr};
std::atomic<bool> g_keyboardLayoutCheckPending{false};
std::atomic<HWND> g_keyboardLayoutSnapshotWindow{nullptr};
std::atomic<DWORD> g_keyboardLayoutSnapshotThreadId{0};
std::atomic<HKL> g_keyboardLayoutSnapshot{nullptr};
std::atomic<bool> g_fullscreenMode{false};
std::atomic<bool> g_foregroundMonitorAvailable{false};
bool g_fullscreenUiState{};
std::atomic<ULONGLONG> g_languagePanelInteractionUntil{0};
std::atomic<ULONGLONG> g_keyboardLayoutSelectionUntil{0};
std::atomic<ULONGLONG> g_lastLayoutChangeIndicatorAt{0};
std::atomic<HWND> g_trackedForegroundWindow{nullptr};
std::atomic<bool> g_rawInputRegistered{false};
std::atomic<bool> g_rawKeyboardRegistered{false};
SRWLOCK g_rawInputRegistrationLock = SRWLOCK_INIT;
struct KeyboardLayoutBaseline {
    HWND window{};
    DWORD threadId{};
    HKL keyboardLayout{};
    ULONGLONG lastSeen{};
};
std::array<KeyboardLayoutBaseline, 32> g_keyboardLayoutBaselines{};
SRWLOCK g_keyboardLayoutBaselinesLock = SRWLOCK_INIT;
constexpr UINT kKeyboardModifierShift = 0x01;
constexpr UINT kKeyboardModifierAlt = 0x02;
constexpr UINT kKeyboardModifierCtrl = 0x04;
constexpr UINT kKeyboardModifierWin = 0x08;
UINT g_pressedKeyboardModifiers{};
bool g_keyboardLayoutSwitchChordArmed{};

std::atomic<HWND> g_cachedFullscreenForegroundWindow{nullptr};


struct TaskbarWindowRect {
    HWND window{};
    RECT rect{};
};

SRWLOCK g_taskbarRectCacheLock = SRWLOCK_INIT;
std::array<TaskbarWindowRect, 16> g_taskbarRectCache{};
size_t g_taskbarRectCacheCount{};
ULONGLONG g_taskbarRectCacheUpdatedAt{};

struct ClockVisibilityState {
    winrt::weak_ref<FrameworkElement> element;
    Visibility originalVisibility;
    Visibility appliedVisibility;
    double originalWidth;
    double originalMinWidth;
    double originalMaxWidth;
    bool originalHitTestVisible;
};

std::vector<ClockVisibilityState> g_clockVisibilityStates;

struct ChevronSpacingState {
    winrt::weak_ref<FrameworkElement> element;
    Thickness originalMargin;
};

std::vector<ChevronSpacingState> g_chevronSpacingStates;

struct ElementTranslationState {
    winrt::weak_ref<FrameworkElement> element;
    Media::Transform originalTransform{nullptr};
    Media::Transform appliedTransform{nullptr};
    Media::TranslateTransform offsetTransform{nullptr};
};

struct TrayAreaOffsetState {
    HWND taskbarWnd{};
    ElementTranslationState frame;
    ElementTranslationState clockButton;
};

std::vector<TrayAreaOffsetState> g_trayAreaOffsetStates;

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

bool IsChildOfElementByName(FrameworkElement element, PCWSTR name) {
    return !!GetParentElementByName(element, name);
}

FrameworkElement GetParentElementByClassName(FrameworkElement element,
                                             PCWSTR className) {
    return EnumParentElements(element, [className](FrameworkElement parent) {
        return winrt::get_class_name(parent) == className;
    });
}

bool IsChildOfElementByClassName(FrameworkElement element, PCWSTR className) {
    return !!GetParentElementByClassName(element, className);
}

FrameworkElement EnumChildElements(
    FrameworkElement element,
    std::function<bool(FrameworkElement)> enumCallback) {
    int childrenCount = Media::VisualTreeHelper::GetChildrenCount(element);

    for (int i = 0; i < childrenCount; i++) {
        auto child = Media::VisualTreeHelper::GetChild(element, i)
                         .try_as<FrameworkElement>();
        if (!child) {
            Wh_Log(L"Failed to get child %d of %d", i + 1, childrenCount);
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

void CollectDescendantsByClassName(
    FrameworkElement element,
    PCWSTR className,
    std::vector<FrameworkElement>& result) {
    try {
        int childrenCount = Media::VisualTreeHelper::GetChildrenCount(element);
        for (int i = 0; i < childrenCount; i++) {
            auto child = Media::VisualTreeHelper::GetChild(element, i)
                             .try_as<FrameworkElement>();
            if (!child) {
                continue;
            }

            if (winrt::get_class_name(child) == className) {
                result.push_back(child);
            }
            CollectDescendantsByClassName(child, className, result);
        }
    } catch (...) {
        Wh_Log(L"Failed to enumerate XAML descendants of %s", className);
    }
}

void CollectDescendantsByName(FrameworkElement element,
                              PCWSTR name,
                              std::vector<FrameworkElement>& result) {
    try {
        int childrenCount = Media::VisualTreeHelper::GetChildrenCount(element);
        for (int i = 0; i < childrenCount; i++) {
            auto child = Media::VisualTreeHelper::GetChild(element, i)
                             .try_as<FrameworkElement>();
            if (!child) {
                continue;
            }

            if (child.Name() == name) {
                result.push_back(child);
            }
            CollectDescendantsByName(child, name, result);
        }
    } catch (...) {
        Wh_Log(L"Failed to enumerate XAML descendants named %s", name);
    }
}

bool IsClockRelatedElement(
    FrameworkElement element,
    const std::vector<FrameworkElement>& clockStacks,
    const std::vector<FrameworkElement>& clockContentElements,
    bool protectNotificationCenterButton);

void CollectNativeSystemTrayHoverTargets(
    FrameworkElement element,
    std::vector<FrameworkElement>& result,
    const std::vector<FrameworkElement>& clockStacks,
    const std::vector<FrameworkElement>& clockContentElements,
    bool protectNotificationCenterButton) {
    try {
        int childrenCount = Media::VisualTreeHelper::GetChildrenCount(element);
        for (int i = 0; i < childrenCount; i++) {
            auto child = Media::VisualTreeHelper::GetChild(element, i)
                             .try_as<FrameworkElement>();
            if (!child) {
                continue;
            }

            const auto className = winrt::get_class_name(child);
            const bool insideProtectedNotificationButton =
                protectNotificationCenterButton &&
                (child.Name() == L"NotificationCenterButton" ||
                 IsChildOfElementByName(child,
                                        L"NotificationCenterButton"));
            const bool isClockContent =
                child.Name() == L"SecondaryClockStack" ||
                className == L"SystemTray.DateTimeIconContent" ||
                IsChildOfElementByName(child, L"SecondaryClockStack") ||
                IsChildOfElementByClassName(
                    child, L"SystemTray.DateTimeIconContent");
            if (insideProtectedNotificationButton || isClockContent) {
                continue;
            }

            const bool isNativeHoverTarget =
                (className == L"SystemTray.IconView" &&
                 child.Name() == L"SystemTrayIcon") ||
                className == L"SystemTray.ChevronIconView" ||
                className == L"SystemTray.NotifyIconView";
            if (isNativeHoverTarget) {
                if (IsClockRelatedElement(child, clockStacks,
                                          clockContentElements,
                                          protectNotificationCenterButton)) {
                    continue;
                }
                result.push_back(child);
                continue;
            }

            CollectNativeSystemTrayHoverTargets(
                child, result, clockStacks, clockContentElements,
                protectNotificationCenterButton);
        }
    } catch (...) {
        Wh_Log(L"Failed to enumerate native tray icon views");
    }
}

FrameworkElement FindChildPanel(FrameworkElement element) {
    return EnumChildElements(element, [](FrameworkElement child) {
        return !!child.try_as<Controls::Panel>();
    });
}

// The native vertical taskbar switches the tray to a vertical layout with a
// state of this group. A tray which is rotated as a whole keeps the horizontal
// layout.
VisualStateGroup GetOrientationStatesGroup(
    FrameworkElement systemTrayFrameGrid) {
    for (const auto& group :
         VisualStateManager::GetVisualStateGroups(systemTrayFrameGrid)) {
        if (group.Name() == L"OrientationStates") {
            return group;
        }
    }

    return nullptr;
}

bool IsVerticalOrientationState(VisualStateGroup orientationStates) {
    auto currentState =
        orientationStates ? orientationStates.CurrentState() : nullptr;
    return currentState && currentState.Name() == L"VerticalOrientation";
}

// https://stackoverflow.com/a/3382894
std::wstring StringToHex(std::wstring_view input) {
    static const WCHAR kHexDigits[] = L"0123456789ABCDEF";

    std::wstring output;
    output.reserve(input.length() * 5);
    for (WCHAR c : input) {
        output.push_back(kHexDigits[(c >> 12) & 15]);
        output.push_back(kHexDigits[(c >> 8) & 15]);
        output.push_back(kHexDigits[(c >> 4) & 15]);
        output.push_back(kHexDigits[c & 15]);
        output.push_back(L' ');
    }

    if (!output.empty() && output.back() == L' ') {
        output.resize(output.length() - 1);
    }

    return output;
}

enum class SystemTrayIconIdent {
    kUnknown,
    kNone,
    kVolume,
    kNetwork,
    kBattery,
    kMicrophone,
    kGeolocation,
    kMicrophoneAndGeolocation,
    kBellEmpty,
    kBellEmptyDnd,
    kBellFull,
    kBellFullDnd,
    kLanguage,
    kStudioEffects,
    kRecall,
};

SystemTrayIconIdent IdentifySystemTrayIconFromText(std::wstring_view text) {
    switch (text.length()) {
        case 0:
            return SystemTrayIconIdent::kNone;

        case 1:
            break;

        default:
            return SystemTrayIconIdent::kUnknown;
    }

    switch (text[0]) {
        case L'\uE74F':  // Mute
        case L'\uE992':  // Volume0
        case L'\uE993':  // Volume1
        case L'\uE994':  // Volume2
        case L'\uE995':  // Volume3
        case L'\uEA85':  // VolumeDisabled
        case L'\uEBC5':  // VolumeBars
            return SystemTrayIconIdent::kVolume;

        case L'\uE709':  // Airplane
        case L'\uE7F4':  // TVMonitor
        case L'\uE839':  // Ethernet
        case L'\uE86C':  // SignalBars1
        case L'\uE86D':  // SignalBars2
        case L'\uE86E':  // SignalBars3
        case L'\uE86F':  // SignalBars4
        case L'\uE870':  // SignalBars5
        case L'\uEAA1':  // Drinks
        case L'\uEAA2':  // DropShot
        case L'\uEAA3':  // FlavorProfile
        case L'\uEAA4':  // Float
        case L'\uEAA5':  // FluteGlass
        case L'\uEAA8':  // GobletGlass
        case L'\uEC1E':  // SignalRoaming
        case L'\uEC3C':  // MobWifi1
        case L'\uEC3D':  // MobWifi2
        case L'\uEC3E':  // MobWifi3
        case L'\uEC3F':  // MobWifi4
        case L'\uF384':  // NetworkOffline
        case L'\uF8C0':  // SysLocationArrow
        case L'\uF8C1':  // SysMicrophone
        case L'\uF8C2':  // SysVideo
        case L'\uF8C3':  // SysWifi4
        case L'\uF8C4':  // SysWifi3
        case L'\uF8C5':  // SysWifi2
        case L'\uF8C6':  // SysWifi1
        case L'\uF8C7':  // SysSignalBars5
        case L'\uF8C8':  // SysSignalBars4
        case L'\uF8C9':  // SysSignalBars3
        case L'\uF8CA':  // SysSignalBars2
        case L'\uF8CB':  // SysSignalBars1
        case L'\uF8CC':  // SysNetworkOffline
            return SystemTrayIconIdent::kNetwork;

        // Charging levels.
        case L'\uE3C1':  // Private Use
        case L'\uE3C2':  // Private Use
        case L'\uE3C3':  // Private Use
        case L'\uE3C4':  // Private Use
        case L'\uE3C5':  // Private Use
        case L'\uE3C6':  // Private Use
        case L'\uE3C7':  // Private Use
        case L'\uE3C8':  // Private Use
        case L'\uE3C9':  // Private Use
        case L'\uE3CA':  // Private Use
        case L'\uE3CB':  // Private Use
        case L'\uE408':  // Private Use
        case L'\uE409':  // Private Use
        case L'\uE40A':  // Private Use
        case L'\uE40B':  // Private Use
        case L'\uE40C':  // Private Use
        case L'\uE40D':  // Private Use
        case L'\uE40E':  // Private Use
        case L'\uE40F':  // Private Use
        case L'\uE410':  // Private Use
        case L'\uE411':  // Private Use
        case L'\uE412':  // Private Use
        case L'\uE413':  // Private Use
        case L'\uE414':  // Private Use
        case L'\uE415':  // Private Use
        case L'\uE416':  // Private Use
        case L'\uE417':  // Private Use
        case L'\uE418':  // Private Use
        case L'\uE419':  // Private Use
        case L'\uE41A':  // Private Use
        case L'\uE41B':  // Private Use
        case L'\uE41C':  // Private Use
        case L'\uE41D':  // Private Use
        case L'\uEBA0':  // MobBattery0
        case L'\uEBA1':  // MobBattery1
        case L'\uEBA2':  // MobBattery2
        case L'\uEBA3':  // MobBattery3
        case L'\uEBA4':  // MobBattery4
        case L'\uEBA5':  // MobBattery5
        case L'\uEBA6':  // MobBattery6
        case L'\uEBA7':  // MobBattery7
        case L'\uEBA8':  // MobBattery8
        case L'\uEBA9':  // MobBattery9
        case L'\uEBAA':  // MobBattery10
        case L'\uEBAB':  // MobBatteryCharging0
        case L'\uEBAC':  // MobBatteryCharging1
        case L'\uEBAD':  // MobBatteryCharging2
        case L'\uEBAE':  // MobBatteryCharging3
        case L'\uEBAF':  // MobBatteryCharging4
        case L'\uEBB0':  // MobBatteryCharging5
        case L'\uEBB1':  // MobBatteryCharging6
        case L'\uEBB2':  // MobBatteryCharging7
        case L'\uEBB3':  // MobBatteryCharging8
        case L'\uEBB4':  // MobBatteryCharging9
        case L'\uEBB5':  // MobBatteryCharging10
        case L'\uEBB6':  // MobBatterySaver0
        case L'\uEBB7':  // MobBatterySaver1
        case L'\uEBB8':  // MobBatterySaver2
        case L'\uEBB9':  // MobBatterySaver3
        case L'\uEBBA':  // MobBatterySaver4
        case L'\uEBBB':  // MobBatterySaver5
        case L'\uEBBC':  // MobBatterySaver6
        case L'\uEBBD':  // MobBatterySaver7
        case L'\uEBBE':  // MobBatterySaver8
        case L'\uEBBF':  // MobBatterySaver9
        case L'\uEBC0':  // MobBatterySaver10
        // Misc.
        case L'\uEB17':
        case L'\uEC02':
        case L'\uF1E8':
            return SystemTrayIconIdent::kBattery;

        case L'\uE361':  // Private Use
        case L'\uE720':  // Microphone
        case L'\uEC71':  // MicOn
            return SystemTrayIconIdent::kMicrophone;

        case L'\uE37A':
            return SystemTrayIconIdent::kGeolocation;

        case L'\uF47F':
            return SystemTrayIconIdent::kMicrophoneAndGeolocation;

        case L'\uF2A3':  // Empty bell
            return SystemTrayIconIdent::kBellEmpty;

        case L'\uF285':  // Empty bell, Do Not Disturb
            return SystemTrayIconIdent::kBellEmptyDnd;

        case L'\uF2A5':  // Full bell
            return SystemTrayIconIdent::kBellFull;

        case L'\uF2A8':  // Full bell, Do Not Disturb
            return SystemTrayIconIdent::kBellFullDnd;

        // Language supplementary icons.
        // Found by installing all the built-in input methods from:
        // https://learn.microsoft.com/en-us/windows-hardware/manufacture/desktop/windows-language-pack-default-values?view=windows-11#input-method-editors
        // and identifying the icon code in the fonts Segoe Fluent and
        // AXPIcons.ttf.
        // https://learn.microsoft.com/en-us/windows/apps/design/style/segoe-fluent-icons-font
        // %SystemRoot%\SystemApps\MicrosoftWindows.Client.Core_cw5n1h2txyewy\SystemTray\Assets\AXPIcons.ttf
        case L'\uE4D7':  // (Maybe) English Private mode
        case L'\uE4D8':  // (Maybe) Chinese Private mode
        case L'\uE5BF':  // (Maybe) English mode locked
        case L'\uE97E':  // HalfAlpha
        case L'\uE97F':  // FullAlpha
        case L'\uE980':  // Key12On (Korean mode)
        case L'\uE982':  // QWERTYOn (Chinese mode)
        case L'\uE983':  // QWERTYOff (English mode)
        case L'\uE986':  // FullHiragana
        case L'\uE987':  // FullKatakana
        case L'\uE988':  // HalfKatakana
        case L'\uEB90':  // StatusErrorFull (Input method disabled)
        case L'\uEE41':  // FullHiraganaPrivateMode
        case L'\uEE42':  // FullKatakanaPrivateMode
        case L'\uEE43':  // HalfAlphaPrivateMode
        case L'\uEE44':  // HalfKatakanaPrivateMode
        case L'\uEE45':  // FullAlphaPrivateMode
        case L'\uEE75':  // (Maybe) HalfAlpha
        case L'\uEE76':  // (Maybe) HalfAlphaPrivateMode
            return SystemTrayIconIdent::kLanguage;

        case L'\uEABC':
            return SystemTrayIconIdent::kStudioEffects;

        // From:
        // C:\Windows\SystemApps\MicrosoftWindows.Client.Core_cw5n1h2txyewy\SystemTray\Assets\RecallIcons.ttf
        case L'\uEC83':
        case L'\uEADD':
        case L'\uEB16':
        case L'\uEF97':
        case L'\uF1C6':
            return SystemTrayIconIdent::kRecall;
    }

    return SystemTrayIconIdent::kUnknown;
}

// A wrap grid places each item in the cell of its index, so a hidden item keeps
// its cell. Move the visible items with margins to the cells they'd have
// without the hidden ones, in as many columns as the taskbar uses for that many
// items, and trim the rows that are left empty. Returns the number of visible
// items, or nullopt if the items are unknown.
std::optional<int> UpdateWrapGridHiddenItems(
    Controls::WrapGrid wrapGrid,
    std::function<bool(FrameworkElement)> isContainerHidden) {
    auto itemsControl = Controls::ItemsControl::GetItemsOwner(wrapGrid);
    if (!itemsControl) {
        Wh_Log(L"Failed to get items owner");
        return std::nullopt;
    }

    int itemCount = itemsControl.Items().Size();
    auto getContainer = [&itemsControl](int index) {
        return itemsControl.ContainerFromIndex(index)
            .try_as<FrameworkElement>();
    };

    int visibleCount = 0;
    for (int i = 0; i < itemCount; i++) {
        auto container = getContainer(i);
        if (!container || !isContainerHidden(container)) {
            visibleCount++;
        }
    }

    // The default layout is right even if the grid isn't configured for the
    // current items yet, e.g. right after an item is removed.
    if (visibleCount == itemCount) {
        for (int i = 0; i < itemCount; i++) {
            if (auto container = getContainer(i)) {
                container.ClearValue(FrameworkElement::MarginProperty());
            }
        }
        wrapGrid.ClearValue(FrameworkElement::MaxHeightProperty());
        return visibleCount;
    }

    int columns = wrapGrid.MaximumRowsOrColumns();
    double itemWidth = wrapGrid.ItemWidth();
    double itemHeight = wrapGrid.ItemHeight();
    if (wrapGrid.Orientation() != Controls::Orientation::Horizontal ||
        columns < 1 || !(itemWidth > 0) || !(itemHeight > 0)) {
        Wh_Log(L"Unsupported WrapGrid");
        return visibleCount;
    }

    // The taskbar uses a column for each item, up to a maximum.
    int visibleColumns = std::min(visibleCount, columns);
    double visibleItemWidth = visibleColumns == columns
                                  ? itemWidth
                                  : itemWidth * columns / visibleColumns;

    int visibleIndex = 0;
    for (int i = 0; i < itemCount; i++) {
        auto container = getContainer(i);
        if (!container) {
            visibleIndex++;
            continue;
        }

        if (isContainerHidden(container)) {
            container.ClearValue(FrameworkElement::MarginProperty());
            continue;
        }

        int column = i % columns;
        int row = i / columns;
        int visibleColumn = visibleIndex % visibleColumns;
        int visibleRow = visibleIndex / visibleColumns;

        double x = column * itemWidth;
        double y = row * itemHeight;
        double visibleX = visibleColumn * visibleItemWidth;
        double visibleY = visibleRow * itemHeight;
        visibleIndex++;

        if (visibleX == x && visibleY == y && visibleItemWidth == itemWidth) {
            container.ClearValue(FrameworkElement::MarginProperty());
        } else {
            container.Margin(Thickness{
                visibleX - x,
                visibleY - y,
                x + itemWidth - visibleX - visibleItemWidth,
                y - visibleY,
            });
        }
    }

    int rows = (itemCount + columns - 1) / columns;
    int visibleRows = visibleColumns
                          ? (visibleCount + visibleColumns - 1) / visibleColumns
                          : 0;
    if (visibleRows < rows) {
        wrapGrid.MaxHeight(visibleRows * itemHeight);
    } else {
        wrapGrid.ClearValue(FrameworkElement::MaxHeightProperty());
    }

    return visibleCount;
}

void UpdateMainStackWrapGridOfIcon(FrameworkElement notifyIconViewElement) {
    auto contentPresenter =
        Media::VisualTreeHelper::GetParent(notifyIconViewElement);
    auto wrapGrid = contentPresenter
                        ? Media::VisualTreeHelper::GetParent(contentPresenter)
                              .try_as<Controls::WrapGrid>()
                        : nullptr;
    if (!wrapGrid) {
        return;
    }

    UpdateWrapGridHiddenItems(wrapGrid, [](FrameworkElement container) {
        auto iconView = FindChildByName(container, L"SystemTrayIcon");
        return iconView && iconView.Visibility() == Visibility::Collapsed;
    });
}

void ApplyMainStackIconViewStyle(FrameworkElement notifyIconViewElement) {
    const bool needsMainStackFiltering =
        g_settings.hideMicrophoneIcon || g_settings.hideGeolocationIcon ||
        g_settings.hideStudioEffectsIcon || g_settings.hideRecallIcon ||
        (g_settings.hideBatteryIcon && !g_settings.pinBatteryIcon);
    if (!needsMainStackFiltering && !g_unloading) {
        if (notifyIconViewElement.Visibility() != Visibility::Visible) {
            notifyIconViewElement.Visibility(Visibility::Visible);
            UpdateMainStackWrapGridOfIcon(notifyIconViewElement);
        }
        return;
    }

    FrameworkElement systemTrayTextIconContent = nullptr;

    FrameworkElement child = notifyIconViewElement;
    if ((child = FindChildByName(child, L"ContainerGrid")) &&
        (child = FindChildByName(child, L"ContentPresenter")) &&
        (child = FindChildByName(child, L"ContentGrid")) &&
        (child = FindChildByClassName(child, L"SystemTray.TextIconContent"))) {
        systemTrayTextIconContent = child;
    } else {
        Wh_Log(L"Failed to get SystemTray.TextIconContent");
        return;
    }

    Controls::TextBlock innerTextBlock = nullptr;

    child = systemTrayTextIconContent;
    if ((child = FindChildByName(child, L"ContainerGrid")) &&
        (child = FindChildByName(child, L"Base")) &&
        (child = FindChildByName(child, L"InnerTextBlock"))) {
        innerTextBlock = child.as<Controls::TextBlock>();
    } else {
        Wh_Log(L"Failed to get InnerTextBlock");
        return;
    }

    auto shouldHide = [](Controls::TextBlock innerTextBlock) {
        auto text = innerTextBlock.Text();
        auto systemTrayIconIdent = IdentifySystemTrayIconFromText(text);

        bool hide = false;
        if (!g_unloading) {
            switch (systemTrayIconIdent) {
                case SystemTrayIconIdent::kBattery:
                    hide = g_settings.hideBatteryIcon &&
                           !g_settings.pinBatteryIcon;
                    break;

                case SystemTrayIconIdent::kMicrophone:
                    hide = g_settings.hideMicrophoneIcon;
                    break;

                case SystemTrayIconIdent::kGeolocation:
                    hide = g_settings.hideGeolocationIcon;
                    break;

                case SystemTrayIconIdent::kMicrophoneAndGeolocation:
                    hide = g_settings.hideMicrophoneIcon &&
                           g_settings.hideGeolocationIcon;
                    break;

                case SystemTrayIconIdent::kStudioEffects:
                    hide = g_settings.hideStudioEffectsIcon;
                    break;

                case SystemTrayIconIdent::kRecall:
                    hide = g_settings.hideRecallIcon;
                    break;

                case SystemTrayIconIdent::kNone:
                    // Happens when the icon is about to disappear.
                    break;

                default:
                    Wh_Log(L"Failed");
                    break;
            }
        }

        Wh_Log(L"Main stack icon %d (%s), hide=%d", (int)systemTrayIconIdent,
               StringToHex(text).c_str(), hide);

        return hide;
    };

    bool hide = shouldHide(innerTextBlock);

    notifyIconViewElement.Visibility(hide ? Visibility::Collapsed
                                          : Visibility::Visible);
    UpdateMainStackWrapGridOfIcon(notifyIconViewElement);

    if (g_unloading) {
        return;
    }

    std::erase_if(
        g_mainStackTextBlockStates,
        [](const MainStackTextBlockState& s) { return !s.textBlock.get(); });

    for (const auto& state : g_mainStackTextBlockStates) {
        if (state.textBlock.get() == innerTextBlock) {
            return;
        }
    }

    auto notifyIconViewElementWeakRef = winrt::make_weak(notifyIconViewElement);
    g_mainStackTextBlockStates.push_back({
        .textBlock = innerTextBlock,
        .textChangedToken = innerTextBlock.RegisterPropertyChangedCallback(
            Controls::TextBlock::TextProperty(),
            [notifyIconViewElementWeakRef, shouldHide](
                DependencyObject sender, DependencyProperty property) {
                auto innerTextBlock = sender.try_as<Controls::TextBlock>();
                if (!innerTextBlock) {
                    return;
                }

                auto notifyIconViewElement = notifyIconViewElementWeakRef.get();
                if (!notifyIconViewElement) {
                    return;
                }

                bool hide = shouldHide(innerTextBlock);

                Wh_Log(L"Main stack icon, hide=%d", hide);

                notifyIconViewElement.Visibility(hide ? Visibility::Collapsed
                                                      : Visibility::Visible);
                UpdateMainStackWrapGridOfIcon(notifyIconViewElement);
            }),
    });
}

int GetAnimationDurationMs(int speedPercent) {
    // At 100%, animations take 350 ms. The expanded range makes low and high
    // values visibly distinct while keeping durations practical at the edges.
    return std::clamp(35000 / std::max(speedPercent, 1), 30, 2500);
}

void AnimateElementOpacity(FrameworkElement element, float opacity,
                           int durationMs) {
    auto visual = XamlHosting::ElementCompositionPreview::GetElementVisual(
        element);
    auto animation = visual.Compositor().CreateScalarKeyFrameAnimation();
    animation.InsertKeyFrame(1.0f, opacity);
    animation.Duration(std::chrono::milliseconds(durationMs));
    visual.StartAnimation(L"Opacity", animation);
}

DynamicLanguageState* FindDynamicLanguageState(FrameworkElement element) {
    auto it = std::find_if(
        g_dynamicLanguageStates.begin(), g_dynamicLanguageStates.end(),
        [&element](const DynamicLanguageState& state) {
            return state.element.get() == element;
        });
    return it == g_dynamicLanguageStates.end() ? nullptr : &*it;
}

void ShowDynamicLanguageIndicators();
void UpdateDynamicLanguageIndicators(ULONGLONG now);
bool IsCachedFullscreenForegroundApp();
bool UpdateKeyboardLayoutBaseline(HWND window, DWORD threadId, HKL layout);
bool ObserveForegroundKeyboardLayout(bool allowPanelSelection);
bool ObserveForegroundKeyboardLayoutOnUserInput();
void ShowKeyboardLayoutChangeIndicator();
void UpdateRawInputRegistration(HWND window, bool forceRefresh = false);
void HandleRawInput(HWND window, HRAWINPUT rawInputHandle);
void UpdateBehaviorTimerSchedule();

void RevealDynamicLanguageElement(DynamicLanguageState& state,
                                  int durationMs) {
    auto element = state.element.get();
    if (!element || state.originalVisibility != Visibility::Visible) {
        return;
    }

    bool needsFadeIn = !state.shown || state.fadingOut;
    state.shown = true;
    state.fadingOut = false;
    state.collapseAt = 0;
    try {
        if (element.Visibility() != Visibility::Visible) {
            element.Visibility(Visibility::Visible);
        }

        auto visual = XamlHosting::ElementCompositionPreview::GetElementVisual(
            element);
        if (needsFadeIn) {
            visual.StopAnimation(L"Opacity");
            visual.Opacity(0.0f);
            try {
                AnimateElementOpacity(element, state.originalOpacity,
                                      durationMs);
            } catch (...) {
                visual.StopAnimation(L"Opacity");
                visual.Opacity(state.originalOpacity);
            }
        }
    } catch (...) {
        // A failed animation must not leave the indicator transparent.
        try {
            auto visual = XamlHosting::ElementCompositionPreview::GetElementVisual(
                element);
            visual.StopAnimation(L"Opacity");
            visual.Opacity(state.originalOpacity);
        } catch (...) {
        }
        try {
            element.Visibility(Visibility::Visible);
        } catch (...) {
        }
        Wh_Log(L"Failed to reveal dynamic language indicator");
    }
}

void DynamicLanguageVisibilityChanged(DependencyObject sender,
                                      DependencyProperty) {
    if (g_unloading) {
        return;
    }

    auto element = sender.try_as<FrameworkElement>();
    auto state = element ? FindDynamicLanguageState(element) : nullptr;
    if (!state) {
        return;
    }

    if (!state->shown) {
        try {
            auto visual = XamlHosting::ElementCompositionPreview::GetElementVisual(
                element);
            visual.StopAnimation(L"Opacity");
            visual.Opacity(0.0f);
        } catch (...) {
        }
        if (element.Visibility() != Visibility::Collapsed) {
            element.Visibility(Visibility::Collapsed);
        }
    }
}

void RegisterDynamicLanguageElement(FrameworkElement element) {
    std::erase_if(g_dynamicLanguageStates, [](const DynamicLanguageState& s) {
        return !s.element.get();
    });

    if (auto state = FindDynamicLanguageState(element)) {
        Visibility target = state->shown ? Visibility::Visible
                                         : Visibility::Collapsed;
        if (element.Visibility() != target) {
            element.Visibility(target);
        }
        return;
    }

    try {
        auto visual = XamlHosting::ElementCompositionPreview::GetElementVisual(
            element);
        float originalOpacity = visual.Opacity();
        Visibility originalVisibility = element.Visibility();
        if (originalVisibility != Visibility::Visible) {
            return;
        }

        g_dynamicLanguageStates.push_back({
            .element = element,
            .originalVisibility = originalVisibility,
            .originalOpacity = originalOpacity,
            .shown = false,
            .fadingOut = false,
            .collapseAt = 0,
        });
        auto& state = g_dynamicLanguageStates.back();
        state.visibilityChangedToken = element.RegisterPropertyChangedCallback(
            UIElement::VisibilityProperty(),
            DynamicLanguageVisibilityChanged);
        if (element.Visibility() != Visibility::Collapsed) {
            element.Visibility(Visibility::Collapsed);
        }
        if (GetTickCount64() < g_languageIndicatorHideAt) {
            RevealDynamicLanguageElement(
                state,
                GetAnimationDurationMs(
                    g_settings.languageAnimationSpeedPercent));
            UpdateBehaviorTimerSchedule();
        }
    } catch (...) {
        Wh_Log(L"Failed to initialize dynamic language indicator");
    }
}

void RestoreDynamicLanguageElement(FrameworkElement element) {
    auto it = std::find_if(
        g_dynamicLanguageStates.begin(), g_dynamicLanguageStates.end(),
        [&element](const DynamicLanguageState& state) {
            return state.element.get() == element;
        });
    if (it == g_dynamicLanguageStates.end()) {
        return;
    }

    try {
        element.UnregisterPropertyChangedCallback(
            UIElement::VisibilityProperty(), it->visibilityChangedToken);
    } catch (...) {
    }

    try {
        auto visual = XamlHosting::ElementCompositionPreview::GetElementVisual(
            element);
        visual.StopAnimation(L"Opacity");
        visual.Opacity(it->originalOpacity);
        element.Visibility(it->originalVisibility);
    } catch (...) {
        Wh_Log(L"Failed to restore dynamic language indicator");
    }

    g_dynamicLanguageStates.erase(it);
}

void RestoreDynamicLanguageStates() {
    for (const auto& state : g_dynamicLanguageStates) {
        auto element = state.element.get();
        if (!element) {
            continue;
        }

        try {
            element.UnregisterPropertyChangedCallback(
                UIElement::VisibilityProperty(), state.visibilityChangedToken);
        } catch (...) {
        }

        try {
            auto visual = XamlHosting::ElementCompositionPreview::GetElementVisual(
                element);
            visual.StopAnimation(L"Opacity");
            visual.Opacity(state.originalOpacity);
            element.Visibility(state.originalVisibility);
        } catch (...) {
        }
    }

    g_dynamicLanguageStates.clear();
    g_languageIndicatorHideAt = 0;
}

void ShowDynamicLanguageIndicators() {
    if (g_unloading || !g_settings.dynamicLanguageBar) {
        return;
    }

    const ULONGLONG now = GetTickCount64();
    g_languageIndicatorHideAt = now + 1600;
    const int durationMs =
        GetAnimationDurationMs(g_settings.languageAnimationSpeedPercent);
    for (auto& state : g_dynamicLanguageStates) {
        RevealDynamicLanguageElement(state, durationMs);
    }

    UpdateBehaviorTimerSchedule();
}

void UpdateDynamicLanguageIndicators(ULONGLONG now) {
    if (!g_settings.dynamicLanguageBar || g_unloading) {
        return;
    }

    const int durationMs =
        GetAnimationDurationMs(g_settings.languageAnimationSpeedPercent);
    for (auto& state : g_dynamicLanguageStates) {
        auto element = state.element.get();
        if (!element) {
            state.shown = false;
            state.fadingOut = false;
            state.collapseAt = 0;
            continue;
        }
        if (!state.shown) {
            continue;
        }

        if (!state.fadingOut && now >= g_languageIndicatorHideAt) {
            try {
                AnimateElementOpacity(element, 0.0f, durationMs);
                state.fadingOut = true;
                state.collapseAt = now + durationMs;
            } catch (...) {
                Wh_Log(L"Failed to fade dynamic language indicator");
                state.collapseAt = now;
                state.fadingOut = true;
            }
        }

        if (state.fadingOut && now >= state.collapseAt) {
            state.shown = false;
            state.fadingOut = false;
            state.collapseAt = 0;
            try {
                auto visual = XamlHosting::ElementCompositionPreview::GetElementVisual(
                    element);
                visual.StopAnimation(L"Opacity");
            } catch (...) {
            }
            try {
                auto visual = XamlHosting::ElementCompositionPreview::GetElementVisual(
                    element);
                visual.Opacity(0.0f);
            } catch (...) {
            }
            try {
                if (element.Visibility() != Visibility::Collapsed) {
                    element.Visibility(Visibility::Collapsed);
                }
            } catch (...) {
                Wh_Log(L"Failed to collapse dynamic language indicator");
            }
        }
    }

    if (std::none_of(g_dynamicLanguageStates.begin(),
                     g_dynamicLanguageStates.end(),
                     [](const DynamicLanguageState& state) {
                         return state.shown;
                     })) {
        g_languageIndicatorHideAt = 0;
    }
}

bool GetElementBoundsInFrame(FrameworkElement element, FrameworkElement frame,
                             Foundation::Rect* bounds) {
    try {
        auto origin = element.TransformToVisual(frame).TransformPoint({0, 0});
        double width = element.ActualWidth();
        double height = element.ActualHeight();
        if (width > 0 && height > 0) {
            *bounds = element.TransformToVisual(frame).TransformBounds(
                Foundation::Rect{0, 0, static_cast<float>(width),
                                 static_cast<float>(height)});
        } else {
            *bounds = Foundation::Rect{origin.X, origin.Y, 0, 0};
        }
        return true;
    } catch (...) {
        return false;
    }
}

bool IsLanguageStackPhysicallyRightOfChevron(FrameworkElement frame,
                                             FrameworkElement languageStack,
                                             FrameworkElement chevronStack) {
    Foundation::Rect languageBounds{};
    Foundation::Rect chevronBounds{};
    if (GetElementBoundsInFrame(languageStack, frame, &languageBounds) &&
        GetElementBoundsInFrame(chevronStack, frame, &chevronBounds) &&
        languageBounds.Width > 0 && chevronBounds.Width > 0) {
        return languageBounds.X + languageBounds.Width / 2.0f >
               chevronBounds.X + chevronBounds.Width / 2.0f;
    }

    auto grid = frame.try_as<Controls::Grid>();
    if (grid) {
        int languageColumn = Controls::Grid::GetColumn(languageStack);
        int chevronColumn = Controls::Grid::GetColumn(chevronStack);
        return grid.FlowDirection() == FlowDirection::RightToLeft
                   ? languageColumn < chevronColumn
                   : languageColumn > chevronColumn;
    }

    auto panel = frame.try_as<Controls::Panel>();
    if (panel) {
        uint32_t languageIndex = 0;
        uint32_t chevronIndex = 0;
        auto children = panel.Children();
        if (children.IndexOf(languageStack, languageIndex) &&
            children.IndexOf(chevronStack, chevronIndex)) {
            return frame.FlowDirection() == FlowDirection::RightToLeft
                       ? languageIndex < chevronIndex
                       : languageIndex > chevronIndex;
        }
    }

    return false;
}

void ApplyDynamicLanguagePlacement(FrameworkElement frame) {
    if (g_unloading || !g_settings.dynamicLanguageBar) {
        return;
    }

    auto languageStack = FindChildByName(frame, L"NonActivatableStack");
    auto chevronStack = FindChildByName(frame, L"NotifyIconStack");
    if (!languageStack || !chevronStack ||
        !IsLanguageStackPhysicallyRightOfChevron(frame, languageStack,
                                                 chevronStack)) {
        return;
    }

    auto placementIt = std::find_if(
        g_languagePlacementStates.begin(), g_languagePlacementStates.end(),
        [&languageStack](const LanguagePlacementState& state) {
            return state.languageStack.get() == languageStack;
        });
    bool placementSaved = placementIt != g_languagePlacementStates.end();

    if (auto grid = frame.try_as<Controls::Grid>()) {
        int languageColumn = Controls::Grid::GetColumn(languageStack);
        int languageRow = Controls::Grid::GetRow(languageStack);
        int chevronColumn = Controls::Grid::GetColumn(chevronStack);
        int chevronRow = Controls::Grid::GetRow(chevronStack);
        if (!placementSaved) {
            g_languagePlacementStates.push_back({
                .parent = frame,
                .languageStack = languageStack,
                .chevronStack = chevronStack,
                .isGrid = true,
                .languageColumn = languageColumn,
                .languageRow = languageRow,
                .chevronColumn = chevronColumn,
                .chevronRow = chevronRow,
            });
        }
        Controls::Grid::SetColumn(languageStack, chevronColumn);
        Controls::Grid::SetRow(languageStack, chevronRow);
        Controls::Grid::SetColumn(chevronStack, languageColumn);
        Controls::Grid::SetRow(chevronStack, languageRow);
        return;
    }

    if (auto panel = frame.try_as<Controls::Panel>()) {
        auto children = panel.Children();
        uint32_t languageIndex = 0;
        uint32_t chevronIndex = 0;
        if (!children.IndexOf(languageStack, languageIndex) ||
            !children.IndexOf(chevronStack, chevronIndex)) {
            return;
        }

        if (!placementSaved) {
            LanguagePlacementState state{};
            state.parent = frame;
            state.languageStack = languageStack;
            state.chevronStack = chevronStack;
            state.isGrid = false;
            for (uint32_t i = 0; i < children.Size(); i++) {
                state.originalPanelOrder.push_back(winrt::make_weak(
                    children.GetAt(i).try_as<FrameworkElement>()));
            }
            g_languagePlacementStates.push_back(std::move(state));
        }
        children.Move(languageIndex, chevronIndex);
    }
}

void RestoreLanguagePlacement() {
    for (const auto& state : g_languagePlacementStates) {
        auto parent = state.parent.get();
        auto languageStack = state.languageStack.get();
        auto chevronStack = state.chevronStack.get();
        if (!parent || !languageStack || !chevronStack) {
            continue;
        }

        try {
            if (state.isGrid) {
                Controls::Grid::SetColumn(languageStack,
                                          state.languageColumn);
                Controls::Grid::SetRow(languageStack, state.languageRow);
                Controls::Grid::SetColumn(chevronStack, state.chevronColumn);
                Controls::Grid::SetRow(chevronStack, state.chevronRow);
            } else if (auto panel = parent.try_as<Controls::Panel>()) {
                auto children = panel.Children();
                for (uint32_t targetIndex = 0;
                     targetIndex < state.originalPanelOrder.size();
                     targetIndex++) {
                    auto target =
                        state.originalPanelOrder[targetIndex].get();
                    uint32_t currentIndex = 0;
                    if (target && targetIndex < children.Size() &&
                        children.IndexOf(target, currentIndex) &&
                        currentIndex != targetIndex) {
                        children.Move(currentIndex, targetIndex);
                    }
                }
            }
        } catch (...) {
            Wh_Log(L"Failed to restore language indicator position");
        }
    }

    g_languagePlacementStates.clear();
}

void ApplyNonActivatableStackIconViewStyle(
    FrameworkElement notifyIconViewElement) {
    FrameworkElement child = notifyIconViewElement;
    bool hide = false;
    bool isMainLanguageIcon = false;
    if ((child = FindChildByName(child, L"ContainerGrid")) &&
        (child = FindChildByName(child, L"ContentPresenter")) &&
        (child = FindChildByName(child, L"ContentGrid"))) {
        child = EnumChildElements(child, [&hide, &isMainLanguageIcon](FrameworkElement child) {
            auto className = winrt::get_class_name(child);
            if (className == L"SystemTray.TextIconContent") {
                Controls::TextBlock innerTextBlock = nullptr;

                if ((child = FindChildByName(child, L"ContainerGrid")) &&
                    (child = FindChildByName(child, L"Base")) &&
                    (child = FindChildByName(child, L"InnerTextBlock"))) {
                    innerTextBlock = child.as<Controls::TextBlock>();
                } else {
                    Wh_Log(L"Failed to get InnerTextBlock");
                    return false;
                }

                auto text = innerTextBlock.Text();
                auto systemTrayIconIdent = IdentifySystemTrayIconFromText(text);

                if (systemTrayIconIdent == SystemTrayIconIdent::kLanguage) {
                    Wh_Log(L"Language supplementary icon %d (%s)",
                           (int)systemTrayIconIdent, StringToHex(text).c_str());
                    hide = g_settings.hideLanguageSupplementaryIcons;
                    return true;
                } else {
                    Wh_Log(L"Language bar unknown icon %d (%s)",
                           (int)systemTrayIconIdent, StringToHex(text).c_str());
                    return false;
                }
            } else if (className == L"SystemTray.ImageIconContent") {
                Wh_Log(L"Language supplementary icon (image)");
                hide = g_settings.hideLanguageSupplementaryIcons;
                return true;
            } else if (className == L"SystemTray.LanguageTextIconContent" ||
                       className == L"SystemTray.LanguageImageIconContent") {
                Wh_Log(L"Language bar main icon");
                isMainLanguageIcon = true;
                hide = g_settings.hideLanguageBar;
                return true;
            }

            Wh_Log(L"Unsupported class name %s of child", className.c_str());
            return false;
        });
    }

    if (!child) {
        // Some input methods use LanguageImageIconContent/ImageIconContent
        // instead of LanguageTextIconContent/TextIconContent with icon fonts.
        // If the language bar is hidden and the user switches from a "text"
        // input method to a "image" input method, the invisible element will
        // not be populated with the new type of icon content but become empty
        // instead. Then the icon will be permanently hidden even after
        // disabling the mod. This code forces the empty element to become
        // visible and populated, fixing this issue.
        if (Media::VisualTreeHelper::GetChildrenCount(notifyIconViewElement) ==
            0) {
            notifyIconViewElement.Visibility(Visibility::Visible);
        }
        return;
    }

    hide = !g_unloading && hide;

    Wh_Log(L"Language bar, hide=%d", hide);

    if (isMainLanguageIcon && !hide && !g_unloading &&
        g_settings.dynamicLanguageBar) {
        // The static hide option can leave this view Collapsed without a
        // dynamic-state record. Make it visible before recording the original
        // state so turning that option off can always restore dynamic mode.
        if (notifyIconViewElement.Visibility() != Visibility::Visible) {
            notifyIconViewElement.Visibility(Visibility::Visible);
        }
        RegisterDynamicLanguageElement(notifyIconViewElement);
        return;
    }

    RestoreDynamicLanguageElement(notifyIconViewElement);

    Visibility targetVisibility = hide ? Visibility::Collapsed
                                       : Visibility::Visible;
    if (notifyIconViewElement.Visibility() != targetVisibility) {
        notifyIconViewElement.Visibility(targetVisibility);
    }
}

// Path inside SystemTray.BatteryIconContent:
// Grid#ContainerGrid > StackPanel > Grid > TextBlock.
//
// The system sets a colored Foreground brush on each battery TextBlock.
// Clearing the local Foreground value lets the inherited TextFillColorPrimary
// take over, giving a grayscale look. The system re-applies the colored brush
// on theme changes (and similar updates), so we listen for ForegroundProperty
// changes, save the latest value (so we can restore it on disable), and clear
// it again.
void ApplyBatteryIconGrayscaleStyle(FrameworkElement batteryIconContent) {
    bool grayscale = !g_unloading && g_settings.grayscaleBatteryIcon;

    // Drop any state for TextBlocks that no longer exist.
    std::erase_if(
        *g_batteryTextBlockStates,
        [](const BatteryTextBlockState& s) { return !s.textBlock.get(); });

    // Nothing to apply and nothing to restore - skip the tree traversal.
    if (!grayscale && g_batteryTextBlockStates->empty()) {
        return;
    }

    FrameworkElement grid = nullptr;

    FrameworkElement child = batteryIconContent;
    if ((child = FindChildByName(child, L"ContainerGrid")) &&
        (child = FindChildByClassName(
             child, L"Windows.UI.Xaml.Controls.StackPanel")) &&
        (child =
             FindChildByClassName(child, L"Windows.UI.Xaml.Controls.Grid"))) {
        grid = child;
    } else {
        Wh_Log(L"Failed to navigate to battery Grid");
        return;
    }

    EnumChildElements(grid, [grayscale](FrameworkElement textChild) {
        auto textBlock = textChild.try_as<Controls::TextBlock>();
        if (!textBlock) {
            return false;
        }

        auto it = g_batteryTextBlockStates->begin();
        for (; it != g_batteryTextBlockStates->end(); ++it) {
            if (it->textBlock.get() == textBlock) {
                break;
            }
        }
        bool managed = (it != g_batteryTextBlockStates->end());

        if (grayscale && !managed) {
            auto localForeground =
                textBlock
                    .ReadLocalValue(Controls::TextBlock::ForegroundProperty())
                    .try_as<Media::Brush>();
            if (!localForeground) {
                // No local Foreground set, so clearing would be a no-op and
                // there'd be nothing meaningful to restore later.
                return false;
            }

            BatteryTextBlockState state;
            state.textBlock = textBlock;
            state.savedForeground = localForeground;
            state.foregroundChangedToken =
                textBlock.RegisterPropertyChangedCallback(
                    Controls::TextBlock::ForegroundProperty(),
                    [](DependencyObject sender, DependencyProperty) {
                        auto tb = sender.try_as<Controls::TextBlock>();
                        if (!tb) {
                            return;
                        }
                        auto fg =
                            tb.ReadLocalValue(
                                  Controls::TextBlock::ForegroundProperty())
                                .try_as<Media::Brush>();
                        if (!fg) {
                            return;
                        }
                        for (auto& s : *g_batteryTextBlockStates) {
                            if (s.textBlock.get() == tb) {
                                s.savedForeground = fg;
                                break;
                            }
                        }
                        tb.as<DependencyObject>().ClearValue(
                            Controls::TextBlock::ForegroundProperty());
                    });
            g_batteryTextBlockStates->push_back(std::move(state));
            textBlock.as<DependencyObject>().ClearValue(
                Controls::TextBlock::ForegroundProperty());
        } else if (!grayscale && managed) {
            try {
                textBlock.UnregisterPropertyChangedCallback(
                    Controls::TextBlock::ForegroundProperty(),
                    it->foregroundChangedToken);
            } catch (...) {
            }
            try {
                textBlock.Foreground(it->savedForeground);
            } catch (...) {
            }
            g_batteryTextBlockStates->erase(it);
        }
        return false;
    });
}

void SetItemContainerMargin(FrameworkElement container,
                            double before,
                            double after,
                            bool vertical) {
    if (before == 0 && after == 0) {
        container.ClearValue(FrameworkElement::MarginProperty());
    } else if (vertical) {
        container.Margin(Thickness{0, before, 0, after});
    } else {
        container.Margin(Thickness{before, 0, after, 0});
    }
}

// A hidden icon keeps its (empty) item container in the panel, and the panel
// adds Spacing for every child regardless of visibility or size. Cancel the
// extra spacing with negative margins on the neighboring visible items. Returns
// whether any item is visible.
bool UpdateControlCenterButtonStackPanel(FrameworkElement stackPanel) {
    double spacing = 0;
    bool vertical = false;
    if (auto panel = stackPanel.try_as<Controls::StackPanel>()) {
        spacing = panel.Spacing();
        vertical = panel.Orientation() == Controls::Orientation::Vertical;
    }

    // Margins are assigned once the next visible item (or the end) is known,
    // so that the trailing hidden items can be folded into the after margin.
    FrameworkElement pendingContainer = nullptr;
    double pendingBefore = 0;
    int hiddenRun = 0;

    EnumChildElements(stackPanel, [&](FrameworkElement child) {
        auto childClassName = winrt::get_class_name(child);
        if (childClassName != L"Windows.UI.Xaml.Controls.ContentPresenter") {
            Wh_Log(L"Unsupported class name %s of child",
                   childClassName.c_str());
            return false;
        }

        auto systemTrayIconElement = FindChildByName(child, L"SystemTrayIcon")
                                         .try_as<Controls::Control>();
        if (!systemTrayIconElement) {
            Wh_Log(L"Failed to get SystemTrayIcon of child");
            return false;
        }

        if (!systemTrayIconElement.IsEnabled()) {
            hiddenRun++;
            return false;
        }

        if (pendingContainer) {
            SetItemContainerMargin(pendingContainer, pendingBefore, 0,
                                   vertical);
        }

        pendingContainer = child;
        pendingBefore = -spacing * hiddenRun;
        hiddenRun = 0;
        return false;
    });

    if (pendingContainer) {
        SetItemContainerMargin(pendingContainer, pendingBefore,
                               -spacing * hiddenRun, vertical);
    }

    return !!pendingContainer;
}

// Hides the button if all icons are hidden.
void UpdateControlCenterButtonPanel(FrameworkElement panel) {
    bool anyVisible;
    if (auto wrapGrid = panel.try_as<Controls::WrapGrid>()) {
        auto visibleCount =
            UpdateWrapGridHiddenItems(wrapGrid, [](FrameworkElement container) {
                auto systemTrayIconElement =
                    FindChildByName(container, L"SystemTrayIcon")
                        .try_as<Controls::Control>();
                return systemTrayIconElement &&
                       !systemTrayIconElement.IsEnabled();
            });
        if (!visibleCount) {
            return;
        }

        anyVisible = *visibleCount > 0;
    } else {
        anyVisible = UpdateControlCenterButtonStackPanel(panel);
    }

    // The button template has some width of its own (e.g. the background
    // border margins), so an empty panel alone doesn't make it disappear.
    FrameworkElement controlCenterButton =
        GetParentElementByName(panel, L"ControlCenterButton");
    if (!controlCenterButton) {
        Wh_Log(L"Failed to get ControlCenterButton");
        return;
    }

    controlCenterButton.Visibility(anyVisible ? Visibility::Visible
                                              : Visibility::Collapsed);
}

void ApplyControlCenterButtonIconStyle(FrameworkElement systemTrayIconElement) {
    FrameworkElement contentGrid = nullptr;

    FrameworkElement child = systemTrayIconElement;
    if ((child = FindChildByName(child, L"ContainerGrid")) &&
        (child = FindChildByName(child, L"ContentGrid"))) {
        contentGrid = child;
    } else {
        Wh_Log(L"Failed to get ContentGrid");
        return;
    }

    bool hide = false;
    FrameworkElement systemTrayTextIconContent =
        FindChildByClassName(contentGrid, L"SystemTray.BatteryIconContent");
    if (systemTrayTextIconContent) {
        if (!g_unloading) {
            hide = g_settings.hideBatteryIcon &&
                           !g_settings.pinBatteryIcon;
        }

        Wh_Log(L"System battery tray icon, hide=%d", hide);

        ApplyBatteryIconGrayscaleStyle(systemTrayTextIconContent);
    } else {
        systemTrayTextIconContent =
            FindChildByClassName(contentGrid, L"SystemTray.TextIconContent");
        if (!systemTrayTextIconContent) {
            Wh_Log(L"Failed to get SystemTray.TextIconContent");
            return;
        }

        Controls::TextBlock innerTextBlock = nullptr;

        child = systemTrayTextIconContent;
        if ((child = FindChildByName(child, L"ContainerGrid")) &&
            (child = FindChildByName(child, L"Base")) &&
            (child = FindChildByName(child, L"InnerTextBlock"))) {
            innerTextBlock = child.as<Controls::TextBlock>();
        } else {
            Wh_Log(L"Failed to get InnerTextBlock");
            return;
        }

        auto text = innerTextBlock.Text();
        auto systemTrayIconIdent = IdentifySystemTrayIconFromText(text);

        if (!g_unloading) {
            switch (systemTrayIconIdent) {
                case SystemTrayIconIdent::kVolume:
                    hide = g_settings.hideVolumeIcon;
                    break;

                case SystemTrayIconIdent::kNetwork:
                    hide = g_settings.hideNetworkIcon;
                    break;

                case SystemTrayIconIdent::kBattery:
                    hide = g_settings.hideBatteryIcon &&
                           !g_settings.pinBatteryIcon;
                    break;

                default:
                    Wh_Log(L"Failed");
                    break;
            }
        }

        Wh_Log(L"System tray icon %d (%s), hide=%d", (int)systemTrayIconIdent,
               StringToHex(text).c_str(), hide);
    }

    bool hidden =
        systemTrayTextIconContent.Visibility() == Visibility::Collapsed;
    if (hide != hidden) {
        systemTrayTextIconContent.Visibility(hide ? Visibility::Collapsed
                                                  : Visibility::Visible);
        if (auto control = systemTrayIconElement.try_as<Controls::Control>()) {
            control.IsEnabled(!hide);
        } else {
            Wh_Log(L"Failed");
        }
    }

    // The layout depends on the siblings too, e.g. a newly added visible icon
    // must show the button even if this icon's own state is unchanged.
    FrameworkElement parent = systemTrayIconElement;
    if ((parent = Media::VisualTreeHelper::GetParent(parent)
                      .try_as<FrameworkElement>()) &&
        winrt::get_class_name(parent) ==
            L"Windows.UI.Xaml.Controls.ContentPresenter" &&
        (parent = Media::VisualTreeHelper::GetParent(parent)
                      .try_as<FrameworkElement>()) &&
        parent.try_as<Controls::Panel>()) {
        // Removing an item container changes the size of a stack panel, which
        // is the only signal that the margins of the remaining items are
        // stale. The panel is replaced when the taskbar layout changes.
        const bool needsVisibilityLayoutFix =
            !g_unloading &&
            (g_settings.hideVolumeIcon || g_settings.hideNetworkIcon ||
             (g_settings.hideBatteryIcon && !g_settings.pinBatteryIcon));
        if (needsVisibilityLayoutFix &&
            g_controlCenterPanel.get() != parent) {
            if (auto previousPanel = g_controlCenterPanel.get()) {
                try {
                    previousPanel.SizeChanged(
                        g_controlCenterPanelSizeChangedToken);
                } catch (...) {
                }
            }

            g_controlCenterPanel = parent;
            g_controlCenterPanelSizeChangedToken = parent.SizeChanged(
                [](winrt::Windows::Foundation::IInspectable const& sender,
                   SizeChangedEventArgs const& e) {
                    Wh_Log(L">");

                    auto panel = sender.try_as<FrameworkElement>();
                    if (!panel) {
                        Wh_Log(L"Failed to get sender");
                        return;
                    }

                    UpdateControlCenterButtonPanel(panel);
                });
        }

        if (needsVisibilityLayoutFix) {
            UpdateControlCenterButtonPanel(parent);
        }
    } else {
        Wh_Log(L"Failed");
    }
}

void ApplyBellIconStyle(FrameworkElement systemTrayIconElement);

// When the clock is hidden, the bell icon behaves differently - its content is
// recreated each time the bell icon changes. Therefore we retry until the
// content is there.
void ApplyBellIconStyleWithRetry(FrameworkElement systemTrayIconElement,
                                 int attempt) {
    Wh_Log(L"> %d", attempt);

    if (attempt == 10 || g_unloading) {
        return;
    }

    FrameworkElement containerGrid =
        FindChildByName(systemTrayIconElement, L"ContainerGrid");
    if (!containerGrid) {
        systemTrayIconElement.Dispatcher().TryRunAsync(
            winrt::Windows::UI::Core::CoreDispatcherPriority::Low,
            [systemTrayIconElement, attempt]() {
                ApplyBellIconStyleWithRetry(systemTrayIconElement, attempt + 1);
            });
        return;
    }

    ApplyBellIconStyle(systemTrayIconElement);
}

void ApplyBellIconStyle(FrameworkElement systemTrayIconElement) {
    FrameworkElement containerGrid =
        FindChildByName(systemTrayIconElement, L"ContainerGrid");
    if (!containerGrid) {
        Wh_Log(L"Failed to get ContainerGrid");
        return;
    }

    FrameworkElement systemTrayTextIconContent = nullptr;
    bool hasContentPresenterForMissingClock = true;

    // When the clock is hidden, the element path is:
    //
    // #ContainerGrid > #ContentPresenter > #ContentGrid >
    // SystemTray.TextIconContent
    //
    // When the clock is visible, ContentPresenter is missing:
    //
    // #ContainerGrid > #ContentGrid > SystemTray.TextIconContent
    FrameworkElement child =
        FindChildByName(containerGrid, L"ContentPresenter");
    if (!child) {
        hasContentPresenterForMissingClock = false;
        child = containerGrid;
    }

    if ((child = FindChildByName(child, L"ContentGrid")) &&
        (child = FindChildByClassName(child, L"SystemTray.TextIconContent"))) {
        systemTrayTextIconContent = child;
    } else {
        // Wh_Log(L"Failed to get SystemTray.TextIconContent");
        return;
    }

    auto contentPresenter =
        Media::VisualTreeHelper::GetParent(systemTrayIconElement)
            .try_as<FrameworkElement>();

    bool hide = false;

    if (!g_unloading) {
        if (g_settings.hideBellIcon == HideBellIcon::always) {
            hide = true;
        } else if (g_settings.hideBellIcon == HideBellIcon::whenInactive ||
                   g_settings.hideBellIcon ==
                       HideBellIcon::whenInactiveAndNoDnd) {
            Controls::TextBlock innerTextBlock = nullptr;

            child = systemTrayTextIconContent;
            if ((child = FindChildByName(child, L"ContainerGrid")) &&
                (child = FindChildByName(child, L"Base")) &&
                (child = FindChildByName(child, L"InnerTextBlock"))) {
                innerTextBlock = child.as<Controls::TextBlock>();
            } else {
                Wh_Log(L"Failed to get InnerTextBlock");
                return;
            }

            auto shouldHide = [](Controls::TextBlock innerTextBlock) {
                auto text = innerTextBlock.Text();
                auto systemTrayIconIdent = IdentifySystemTrayIconFromText(text);
                switch (systemTrayIconIdent) {
                    case SystemTrayIconIdent::kBellEmpty:
                        return true;

                    case SystemTrayIconIdent::kBellEmptyDnd:
                        return g_settings.hideBellIcon !=
                               HideBellIcon::whenInactiveAndNoDnd;

                    case SystemTrayIconIdent::kBellFull:
                    case SystemTrayIconIdent::kBellFullDnd:
                        return false;

                    default:
                        Wh_Log(L"Unknown bell icon %d (%s)",
                               (int)systemTrayIconIdent,
                               StringToHex(text).c_str());
                        return false;
                }
            };

            hide = shouldHide(innerTextBlock);

            std::erase_if(g_bellIconStates, [](const BellIconState& s) {
                return !s.element.get();
            });

            bool registered = std::any_of(
                g_bellIconStates.begin(), g_bellIconStates.end(),
                [&systemTrayIconElement](const BellIconState& s) {
                    return s.element.get() == systemTrayIconElement;
                });
            if (!registered) {
                g_bellIconStates.push_back({
                    .element = systemTrayIconElement,
                    .automationNameChangedToken =
                        systemTrayIconElement.RegisterPropertyChangedCallback(
                            Automation::AutomationProperties::NameProperty(),
                            [](DependencyObject sender,
                               DependencyProperty property) {
                                Wh_Log(L">");

                                auto bellSystemTrayIconElement =
                                    sender.try_as<FrameworkElement>();
                                if (!bellSystemTrayIconElement) {
                                    Wh_Log(L"Failed to get sender");
                                    return;
                                }

                                ApplyBellIconStyleWithRetry(
                                    bellSystemTrayIconElement, 0);
                            }),
                });
            }
        }
    }

    Wh_Log(L"Bell icon, hide=%d", hide);

    systemTrayTextIconContent.Visibility(hide ? Visibility::Collapsed
                                              : Visibility::Visible);

    if (contentPresenter) {
        if (hide && hasContentPresenterForMissingClock) {
            contentPresenter.MaxWidth(0);
        } else {
            contentPresenter.ClearValue(FrameworkElement::MaxWidthProperty());
        }
    }
}

std::pair<DependencyProperty, DependencyProperty> GetMinMaxSizeProperties(
    bool vertical) {
    if (vertical) {
        return {FrameworkElement::MinHeightProperty(),
                FrameworkElement::MaxHeightProperty()};
    }

    return {FrameworkElement::MinWidthProperty(),
            FrameworkElement::MaxWidthProperty()};
}

void RestoreShowDesktopSize(const ShowDesktopSizeState& state) {
    auto element = state.element.get();
    if (!element) {
        return;
    }

    auto [minProperty, maxProperty] = GetMinMaxSizeProperties(state.vertical);
    if (state.savedMin) {
        element.SetValue(minProperty, winrt::box_value(*state.savedMin));
    } else {
        element.ClearValue(minProperty);
    }
    if (state.savedMax) {
        element.SetValue(maxProperty, winrt::box_value(*state.savedMax));
    } else {
        element.ClearValue(maxProperty);
    }
}

// MinWidth/MaxWidth take precedence over an explicit Width, so they override
// the width without having to replace the Width value itself, and the same
// goes for the height. The local values are saved the first time an element is
// seen along an axis.
void OverrideShowDesktopSize(FrameworkElement element,
                             double size,
                             bool vertical) {
    auto [minProperty, maxProperty] = GetMinMaxSizeProperties(vertical);

    // After a taskbar orientation change, undo the override along the other
    // axis.
    std::erase_if(
        g_showDesktopSizeStates, [&](const ShowDesktopSizeState& state) {
            if (state.vertical == vertical || state.element.get() != element) {
                return false;
            }

            RestoreShowDesktopSize(state);
            return true;
        });

    bool managed = false;
    for (const auto& state : g_showDesktopSizeStates) {
        if (state.element.get() == element && state.vertical == vertical) {
            managed = true;
            break;
        }
    }

    if (!managed) {
        g_showDesktopSizeStates.push_back({
            .element = element,
            .vertical = vertical,
            .savedMin = element.ReadLocalValue(minProperty).try_as<double>(),
            .savedMax = element.ReadLocalValue(maxProperty).try_as<double>(),
        });
    }

    element.SetValue(minProperty, winrt::box_value(size));
    element.SetValue(maxProperty, winrt::box_value(size));
}

bool ApplyShowDesktopStackStyle(FrameworkElement container);

// The icon view isn't necessarily recreated when the tray orientation changes,
// so the show desktop size is re-applied for the new orientation.
void SubscribeToOrientationChanges(FrameworkElement systemTrayFrameGrid,
                                   VisualStateGroup orientationStates) {
    std::erase_if(
        g_orientationStatesSubscriptions,
        [](const OrientationStatesSubscription& s) { return !s.group.get(); });

    for (const auto& subscription : g_orientationStatesSubscriptions) {
        if (subscription.group.get() == orientationStates) {
            return;
        }
    }

    auto systemTrayFrameGridWeakRef = winrt::make_weak(systemTrayFrameGrid);
    g_orientationStatesSubscriptions.push_back({
        .group = orientationStates,
        .currentStateChangedToken = orientationStates.CurrentStateChanged(
            [systemTrayFrameGridWeakRef](
                winrt::Windows::Foundation::IInspectable const& sender,
                VisualStateChangedEventArgs const& e) {
                Wh_Log(L">");

                auto systemTrayFrameGrid = systemTrayFrameGridWeakRef.get();
                if (!systemTrayFrameGrid) {
                    return;
                }

                if (auto showDesktopStack = FindChildByName(
                        systemTrayFrameGrid, L"ShowDesktopStack")) {
                    ApplyShowDesktopStackStyle(showDesktopStack);
                }
            }),
    });
}

void ApplyShowDesktopStyle(FrameworkElement systemTrayIconElement) {
    if (g_unloading) {
        // Restored in ApplySettings.
        return;
    }

    auto showDesktopStack =
        GetParentElementByName(systemTrayIconElement, L"ShowDesktopStack");
    if (!showDesktopStack) {
        Wh_Log(L"Failed");
        return;
    }

    // Drop any state for elements that no longer exist.
    std::erase_if(g_showDesktopSizeStates, [](const ShowDesktopSizeState& s) {
        return !s.element.get();
    });

    auto systemTrayFrameGrid =
        GetParentElementByName(showDesktopStack, L"SystemTrayFrameGrid");
    auto orientationStates =
        systemTrayFrameGrid ? GetOrientationStatesGroup(systemTrayFrameGrid)
                            : nullptr;
    if (orientationStates) {
        SubscribeToOrientationChanges(systemTrayFrameGrid, orientationStates);
    }

    bool vertical = IsVerticalOrientationState(orientationStates);

    // The width setting is the extent of the button along the taskbar.
    int size = g_settings.showDesktopButtonWidth;
    Wh_Log(L"Show desktop button, size=%d, vertical=%d", size, vertical);

    OverrideShowDesktopSize(systemTrayIconElement, size, vertical);
    OverrideShowDesktopSize(showDesktopStack, size, vertical);

    // The container grid has an explicit width (height if vertical), which
    // keeps its content at the default size regardless of the size of the icon
    // view.
    auto containerGrid =
        FindChildByName(systemTrayIconElement, L"ContainerGrid");
    if (containerGrid) {
        OverrideShowDesktopSize(containerGrid, size, vertical);
    } else {
        Wh_Log(L"Failed to get ContainerGrid");
    }
}

bool ApplyMainStackStyle(FrameworkElement container) {
    FrameworkElement panel = nullptr;

    FrameworkElement child = container;
    if ((child = FindChildByName(child, L"Content")) &&
        (child = FindChildByName(child, L"IconStack")) &&
        (child = FindChildByClassName(
             child, L"Windows.UI.Xaml.Controls.ItemsPresenter")) &&
        (child = FindChildPanel(child))) {
        panel = child;
    }

    if (!panel) {
        return false;
    }

    EnumChildElements(panel, [](FrameworkElement child) {
        auto childClassName = winrt::get_class_name(child);
        if (childClassName != L"Windows.UI.Xaml.Controls.ContentPresenter") {
            Wh_Log(L"Unsupported class name %s of child",
                   childClassName.c_str());
            return false;
        }

        FrameworkElement systemTrayIconElement =
            FindChildByName(child, L"SystemTrayIcon");
        if (!systemTrayIconElement) {
            Wh_Log(L"Failed to get SystemTrayIcon of child");
            return false;
        }

        ApplyMainStackIconViewStyle(systemTrayIconElement);
        return false;
    });

    return true;
}

bool ApplyNonActivatableStackStyle(FrameworkElement container) {
    FrameworkElement panel = nullptr;

    FrameworkElement child = container;
    if ((child = FindChildByName(child, L"Content")) &&
        (child = FindChildByName(child, L"IconStack")) &&
        (child = FindChildByClassName(
             child, L"Windows.UI.Xaml.Controls.ItemsPresenter")) &&
        (child = FindChildPanel(child))) {
        panel = child;
    }

    if (!panel) {
        return false;
    }

    EnumChildElements(panel, [](FrameworkElement child) {
        auto childClassName = winrt::get_class_name(child);
        if (childClassName != L"Windows.UI.Xaml.Controls.ContentPresenter") {
            Wh_Log(L"Unsupported class name %s of child",
                   childClassName.c_str());
            return false;
        }

        FrameworkElement systemTrayIconElement =
            FindChildByName(child, L"SystemTrayIcon");
        if (!systemTrayIconElement) {
            Wh_Log(L"Failed to get SystemTrayIcon of child");
            return false;
        }

        ApplyNonActivatableStackIconViewStyle(systemTrayIconElement);
        return false;
    });

    return true;
}

bool ApplyControlCenterButtonStyle(FrameworkElement controlCenterButton) {
    FrameworkElement panel = nullptr;

    FrameworkElement child = controlCenterButton;
    if ((child =
             FindChildByClassName(child, L"Windows.UI.Xaml.Controls.Grid")) &&
        (child = FindChildByName(child, L"ContentPresenter")) &&
        (child = FindChildByClassName(
             child, L"Windows.UI.Xaml.Controls.ItemsPresenter")) &&
        (child = FindChildPanel(child))) {
        panel = child;
    }

    if (!panel) {
        return false;
    }

    EnumChildElements(panel, [](FrameworkElement child) {
        auto childClassName = winrt::get_class_name(child);
        if (childClassName != L"Windows.UI.Xaml.Controls.ContentPresenter") {
            Wh_Log(L"Unsupported class name %s of child",
                   childClassName.c_str());
            return false;
        }

        FrameworkElement systemTrayIconElement =
            FindChildByName(child, L"SystemTrayIcon");
        if (!systemTrayIconElement) {
            Wh_Log(L"Failed to get SystemTrayIcon of child");
            return false;
        }

        ApplyControlCenterButtonIconStyle(systemTrayIconElement);
        return false;
    });

    return true;
}

bool ApplyNotificationCenterButtonStyle(FrameworkElement controlCenterButton) {
    FrameworkElement panel = nullptr;

    FrameworkElement child = controlCenterButton;
    if ((child =
             FindChildByClassName(child, L"Windows.UI.Xaml.Controls.Grid")) &&
        (child = FindChildByName(child, L"ContentPresenter")) &&
        (child = FindChildByClassName(
             child, L"Windows.UI.Xaml.Controls.ItemsPresenter")) &&
        (child = FindChildPanel(child))) {
        panel = child;
    }

    if (!panel) {
        return false;
    }

    EnumChildElements(panel, [](FrameworkElement child) {
        auto childClassName = winrt::get_class_name(child);
        if (childClassName != L"Windows.UI.Xaml.Controls.ContentPresenter") {
            Wh_Log(L"Unsupported class name %s of child",
                   childClassName.c_str());
            return false;
        }

        FrameworkElement systemTrayIconElement =
            FindChildByName(child, L"SystemTrayIcon");
        if (!systemTrayIconElement) {
            Wh_Log(L"Failed to get SystemTrayIcon of child");
            return false;
        }

        ApplyBellIconStyle(systemTrayIconElement);
        return false;
    });

    return true;
}

bool ApplyShowDesktopStackStyle(FrameworkElement container) {
    FrameworkElement panel = nullptr;

    FrameworkElement child = container;
    if ((child = FindChildByName(child, L"Content")) &&
        (child = FindChildByName(child, L"IconStack")) &&
        (child = FindChildByClassName(
             child, L"Windows.UI.Xaml.Controls.ItemsPresenter")) &&
        (child = FindChildPanel(child))) {
        panel = child;
    }

    if (!panel) {
        return false;
    }

    EnumChildElements(panel, [](FrameworkElement child) {
        auto childClassName = winrt::get_class_name(child);
        if (childClassName != L"Windows.UI.Xaml.Controls.ContentPresenter") {
            Wh_Log(L"Unsupported class name %s of child",
                   childClassName.c_str());
            return false;
        }

        FrameworkElement systemTrayIconElement =
            FindChildByName(child, L"SystemTrayIcon");
        if (!systemTrayIconElement) {
            Wh_Log(L"Failed to get SystemTrayIcon of child");
            return false;
        }

        ApplyShowDesktopStyle(systemTrayIconElement);
        return false;
    });

    return true;
}

// On newer builds, the XAML root content is the taskbar frame, and the tray
// frame is an item of its repeater.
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

FrameworkElement FindSystemTrayFrameGrid(XamlRoot xamlRoot) {
    if (!xamlRoot) {
        return nullptr;
    }

    auto rootContent = xamlRoot.Content().try_as<FrameworkElement>();
    auto trayFrame = rootContent ? FindSystemTrayFrame(rootContent) : nullptr;
    return trayFrame ? FindChildByName(trayFrame, L"SystemTrayFrameGrid")
                     : nullptr;
}

bool ApplyStyle(XamlRoot xamlRoot, bool isPrimaryTaskbar, HWND hTaskbarWnd);
void ApplyTrayHoverEffects(FrameworkElement systemTrayFrameGrid,
                           XamlRoot xamlRoot,
                           HWND hTaskbarWnd,
                           bool isPrimaryTaskbar);

bool IsSameOrAncestorElement(FrameworkElement ancestor,
                             FrameworkElement element) {
    DependencyObject current = element;
    while (current) {
        if (current == ancestor) {
            return true;
        }
        current = Media::VisualTreeHelper::GetParent(current);
    }

    return false;
}

bool IsClockRelatedElement(
    FrameworkElement element,
    const std::vector<FrameworkElement>& clockStacks,
    const std::vector<FrameworkElement>& clockContentElements,
    bool protectNotificationCenterButton) {
    if (!element) {
        return false;
    }

    try {
        // Check the element and its ancestors. This protects the clock subtree
        // without treating a common tray parent which merely contains the
        // clock as a clock element itself.
        DependencyObject current = element;
        for (int ancestorDepth = 0; current && ancestorDepth < 4;
             ++ancestorDepth) {
            if (auto frameworkElement = current.try_as<FrameworkElement>()) {
                const auto name = frameworkElement.Name();
                const auto className = winrt::get_class_name(frameworkElement);
                if (name == L"SecondaryClockStack" ||
                    className == L"SystemTray.DateTimeIconContent" ||
                    (protectNotificationCenterButton &&
                     name == L"NotificationCenterButton")) {
                    return true;
                }
            }
            current = Media::VisualTreeHelper::GetParent(current);
        }

        for (const auto& clockStack : clockStacks) {
            if (IsSameOrAncestorElement(clockStack, element)) {
                return true;
            }
        }

        for (const auto& clockContent : clockContentElements) {
            if (IsSameOrAncestorElement(clockContent, element)) {
                return true;
            }
        }

        // On current Windows builds the secondary clock content can be wrapped
        // in its own SystemTrayIcon. Inspect descendants only for that exact
        // icon, never for broad tray containers such as MainStack or Pane.
        if (element.Name() == L"SystemTrayIcon" &&
            winrt::get_class_name(element) == L"SystemTray.IconView") {
            std::vector<FrameworkElement> nestedClockContent;
            CollectDescendantsByClassName(
                element, L"SystemTray.DateTimeIconContent",
                nestedClockContent);
            if (!nestedClockContent.empty()) {
                return true;
            }
            std::vector<FrameworkElement> nestedClockStacks;
            CollectDescendantsByName(element, L"SecondaryClockStack",
                                     nestedClockStacks);
            if (!nestedClockStacks.empty()) {
                return true;
            }
        }
    } catch (...) {
        // If the XAML tree changes while it is inspected, keep that element
        // untouched rather than risking an animation over the clock.
        return true;
    }

    return false;
}

void RefreshTrayHoverBounds(TrayHoverState& state, FrameworkElement frame) {
    double left = std::numeric_limits<double>::max();
    double top = std::numeric_limits<double>::max();
    double right = std::numeric_limits<double>::lowest();
    double bottom = std::numeric_limits<double>::lowest();

    for (const auto& weakElement : state.boundsElements) {
        try {
            auto element = weakElement.get();
            if (!element || element.Visibility() != Visibility::Visible) {
                continue;
            }

            double width = element.ActualWidth();
            double height = element.ActualHeight();
            if (!(width > 0) || !(height > 0)) {
                continue;
            }

            auto bounds = element.TransformToVisual(frame).TransformBounds(
                Foundation::Rect{0, 0, static_cast<float>(width),
                                 static_cast<float>(height)});
            left = std::min(left, static_cast<double>(bounds.X));
            top = std::min(top, static_cast<double>(bounds.Y));
            right = std::max(right,
                             static_cast<double>(bounds.X + bounds.Width));
            bottom = std::max(bottom,
                              static_cast<double>(bounds.Y + bounds.Height));
        } catch (...) {
            // A disappearing XAML element is skipped; the remaining bounds
            // still provide a safe reveal region.
        }
    }

    state.boundsValid = left <= right && top <= bottom;
    state.boundsRect = state.boundsValid
                           ? Foundation::Rect{
                                 static_cast<float>(left),
                                 static_cast<float>(top),
                                 static_cast<float>(right - left),
                                 static_cast<float>(bottom - top)}
                           : Foundation::Rect{};

    state.cursorTransformValid = false;
    try {
        auto xamlRoot = state.xamlRoot.get();
        auto rootContent =
            xamlRoot ? xamlRoot.Content().try_as<FrameworkElement>() : nullptr;
        if (rootContent) {
            auto frameOrigin = frame.TransformToVisual(rootContent)
                                   .TransformPoint({0, 0});
            double scale = xamlRoot.RasterizationScale();
            POINT clientOriginScreen{};
            if (scale > 0 && ClientToScreen(state.taskbarWnd,
                                            &clientOriginScreen)) {
                state.frameOriginX = frameOrigin.X;
                state.frameOriginY = frameOrigin.Y;
                state.rasterizationScale = scale;
                state.taskbarClientOriginScreen = clientOriginScreen;
                state.cursorTransformValid = true;
            }
        }
    } catch (...) {
        state.cursorTransformValid = false;
    }

    state.boundsDirty = false;
    state.boundsLastRefresh = GetTickCount64();
}

Foundation::Point GetCachedCursorPositionInTray(const TrayHoverState& state,
                                                POINT screenPosition) {
    constexpr float kInvalidCoordinate = -1.0e20f;
    if (!state.cursorTransformValid || !(state.rasterizationScale > 0)) {
        return {kInvalidCoordinate, kInvalidCoordinate};
    }

    const double clientX = static_cast<double>(screenPosition.x) -
                           state.taskbarClientOriginScreen.x;
    const double clientY = static_cast<double>(screenPosition.y) -
                           state.taskbarClientOriginScreen.y;
    return {static_cast<float>(clientX / state.rasterizationScale -
                               state.frameOriginX),
            static_cast<float>(clientY / state.rasterizationScale -
                               state.frameOriginY)};
}

void InvalidateTrayHoverBounds(
    const winrt::weak_ref<FrameworkElement>& weakFrame) {
    auto frame = weakFrame.get();
    if (!frame) {
        return;
    }

    auto state = std::find_if(
        g_trayHoverStates.begin(), g_trayHoverStates.end(),
        [&frame](const TrayHoverState& item) {
            return item.frame.get() == frame;
        });
    if (state != g_trayHoverStates.end()) {
        state->boundsDirty = true;
    }
}

void RefreshStaleTrayHoverTargets(
    const winrt::weak_ref<FrameworkElement>& weakFrame,
    HWND taskbarWnd,
    bool isPrimaryTaskbar) {
    auto frame = weakFrame.get();
    if (!frame || g_unloading ||
        !g_hoverRevealEnabled.load(std::memory_order_acquire)) {
        return;
    }

    auto state = std::find_if(
        g_trayHoverStates.begin(), g_trayHoverStates.end(),
        [&frame](const TrayHoverState& item) {
            return item.frame.get() == frame;
        });
    if (state == g_trayHoverStates.end()) {
        return;
    }

    const ULONGLONG now = GetTickCount64();
    if (state->targetTreeLastCheck &&
        now - state->targetTreeLastCheck < 500) {
        return;
    }
    state->targetTreeLastCheck = now;
    // LayoutUpdated also covers position-only changes, which don't raise
    // SizeChanged. Rebuild the tray hit rectangle on the next coalesced input.
    state->boundsDirty = true;

    bool stale = false;
    try {
        auto xamlRoot = frame.XamlRoot();
        stale = !xamlRoot || state->xamlRoot.get() != xamlRoot;
        for (const auto& elementState : state->elements) {
            auto element = elementState.element.get();
            if (!element || !IsSameOrAncestorElement(frame, element) ||
                IsClockRelatedElement(
                    element, {}, {},
                    IsClockEnabledOnTaskbar(isPrimaryTaskbar))) {
                stale = true;
                break;
            }
        }
        if (!stale) {
            for (const auto& weakElement : state->boundsElements) {
                auto element = weakElement.get();
                if (!element || !IsSameOrAncestorElement(frame, element)) {
                    stale = true;
                    break;
                }
            }
        }

        if (stale) {
            ApplyTrayHoverEffects(frame, xamlRoot, taskbarWnd,
                                  isPrimaryTaskbar);
        }
    } catch (...) {
        // A XAML tree can be in the middle of replacement during layout.
        // Leave the next LayoutUpdated event free to retry.
    }
}

void SubscribeTrayHoverBoundsInvalidation(TrayHoverState& state) {
    auto frame = state.frame.get();
    if (!frame) {
        return;
    }

    auto weakFrame = state.frame;
    const HWND taskbarWnd = state.taskbarWnd;
    const bool isPrimaryTaskbar = state.isPrimaryTaskbar;
    try {
        state.frameSizeChangedToken = frame.SizeChanged(
            [weakFrame](winrt::Windows::Foundation::IInspectable const&,
                        SizeChangedEventArgs const&) {
                InvalidateTrayHoverBounds(weakFrame);
            });
    } catch (...) {
    }

    try {
        state.layoutUpdatedToken = frame.LayoutUpdated(
            [weakFrame, taskbarWnd, isPrimaryTaskbar](
                winrt::Windows::Foundation::IInspectable const&,
                winrt::Windows::Foundation::IInspectable const&) {
                RefreshStaleTrayHoverTargets(weakFrame, taskbarWnd,
                                             isPrimaryTaskbar);
            });
    } catch (...) {
    }

    try {
        state.sizeChangedSubscriptions.reserve(state.boundsElements.size());
    } catch (...) {
        return;
    }
    for (const auto& weakElement : state.boundsElements) {
        auto element = weakElement.get();
        if (!element || element == frame) {
            continue;
        }

        try {
            auto token = element.SizeChanged(
                [weakFrame](winrt::Windows::Foundation::IInspectable const&,
                            SizeChangedEventArgs const&) {
                    InvalidateTrayHoverBounds(weakFrame);
                });
            state.sizeChangedSubscriptions.push_back({weakElement, token});
        } catch (...) {
        }
    }
}

void UpdateTrayHoverOpacity(TrayHoverState& state,
                            Foundation::Point point) {
    double left = state.boundsValid ? state.boundsRect.X
                                    : std::numeric_limits<double>::max();
    double top = state.boundsValid ? state.boundsRect.Y
                                  : std::numeric_limits<double>::max();
    double right = state.boundsValid
                       ? state.boundsRect.X + state.boundsRect.Width
                       : std::numeric_limits<double>::lowest();
    double bottom = state.boundsValid
                        ? state.boundsRect.Y + state.boundsRect.Height
                        : std::numeric_limits<double>::lowest();

    double distance = std::numeric_limits<double>::max();
    if (left <= right && top <= bottom) {
        double cursorX = static_cast<double>(point.X);
        double cursorY = static_cast<double>(point.Y);
        double dx = std::max({left - cursorX, 0.0, cursorX - right});
        double dy = std::max({top - cursorY, 0.0, cursorY - bottom});
        distance = std::sqrt(dx * dx + dy * dy);
    }

    double trayRegionSize =
        left <= right && top <= bottom
            ? std::max(right - left, bottom - top)
            : 0;
    double radius = trayRegionSize *
                    static_cast<double>(g_settings.hoverRadiusPercent) / 100.0;
    bool reveal = false;
    if (radius <= 0) {
        reveal = distance == 0;
    } else if (distance != std::numeric_limits<double>::max()) {
        reveal = distance <= radius;
    }
    int durationMs = GetAnimationDurationMs(g_settings.hoverSpeedPercent);
    size_t revealOrder = 0;
    for (auto& elementState : state.elements) {
        const size_t currentRevealOrder = revealOrder++;
        const float opacity =
            reveal ? elementState.originalOpacity : 0.0f;
        // Change the target only when the pointer crosses the reveal boundary.
        // Restarting a composition animation on every mouse move made the
        // tray appear to jitter during high-rate pointer input and capture.
        if (elementState.lastTargetOpacity == opacity) {
            continue;
        }

        auto element = elementState.element.get();
        if (!element) {
            continue;
        }

        try {
            auto visual = XamlHosting::ElementCompositionPreview::GetElementVisual(
                element);
            auto animation = visual.Compositor().CreateScalarKeyFrameAnimation();
            animation.InsertKeyFrame(1.0f, opacity);
            animation.Duration(std::chrono::milliseconds(durationMs));
            if (reveal &&
                state.animationMode == HoverAnimationMode::sequential) {
                constexpr int kSequentialStepDelayMs = 45;
                animation.DelayTime(std::chrono::milliseconds(
                    static_cast<int64_t>(currentRevealOrder) *
                    kSequentialStepDelayMs));
            }
            visual.StartAnimation(L"Opacity", animation);
            elementState.lastTargetOpacity = opacity;
        } catch (...) {
            try {
                auto visual =
                    XamlHosting::ElementCompositionPreview::GetElementVisual(
                        element);
                visual.StopAnimation(L"Opacity");
                visual.Opacity(opacity);
                elementState.lastTargetOpacity = opacity;
            } catch (...) {
                Wh_Log(L"Failed to update tray icon opacity");
            }
        }
    }
}

void RestoreTrayHoverState(TrayHoverState& state);

void UpdateTrayHoverAtScreenPoint(POINT screenPosition) {
    if (IsCachedFullscreenForegroundApp()) {
        return;
    }

    for (auto it = g_trayHoverStates.begin();
         it != g_trayHoverStates.end();) {
        auto frame = it->frame.get();
        auto xamlRoot = it->xamlRoot.get();
        bool stale = !frame || !xamlRoot;
        if (!stale) {
            try {
                stale = frame.XamlRoot() != xamlRoot;
            } catch (...) {
                stale = true;
            }
        }
        if (stale) {
            RestoreTrayHoverState(*it);
            it = g_trayHoverStates.erase(it);
            continue;
        }

        const size_t oldElementCount = it->elements.size();
        const size_t oldBoundsCount = it->boundsElements.size();
        std::erase_if(it->elements,
                      [](const TrayHoverElementState& elementState) {
                          return !elementState.element.get();
                      });
        std::erase_if(it->boundsElements,
                      [](const auto& weakElement) {
                          return !weakElement.get();
                      });
        if (oldElementCount != it->elements.size() ||
            oldBoundsCount != it->boundsElements.size()) {
            it->boundsDirty = true;
        }

        ULONGLONG now = GetTickCount64();
        if (it->boundsDirty || !it->boundsLastRefresh ||
            now - it->boundsLastRefresh >= 5000) {
            RefreshTrayHoverBounds(*it, frame);
        }

        auto point = GetCachedCursorPositionInTray(*it, screenPosition);
        UpdateTrayHoverOpacity(*it, point);
        ++it;
    }
}

void RestoreTrayHoverState(TrayHoverState& state) {
    for (const auto& subscription : state.sizeChangedSubscriptions) {
        try {
            if (auto element = subscription.element.get()) {
                element.SizeChanged(subscription.token);
            }
        } catch (...) {
        }
    }
    state.sizeChangedSubscriptions.clear();

    try {
        if (auto frame = state.frame.get(); frame &&
            state.frameSizeChangedToken.value) {
            frame.SizeChanged(state.frameSizeChangedToken);
        }
    } catch (...) {
    }
    state.frameSizeChangedToken = {};

    try {
        if (auto frame = state.frame.get(); frame &&
            state.layoutUpdatedToken.value) {
            frame.LayoutUpdated(state.layoutUpdatedToken);
        }
    } catch (...) {
    }
    state.layoutUpdatedToken = {};

    for (const auto& elementState : state.elements) {
        auto element = elementState.element.get();
        if (!element) {
            continue;
        }

        try {
            auto visual =
                XamlHosting::ElementCompositionPreview::GetElementVisual(
                    element);
            visual.StopAnimation(L"Opacity");
            visual.Opacity(elementState.originalOpacity);
        } catch (...) {
        }
    }

}

void ClearTrayHoverEffects() {
    for (auto& state : g_trayHoverStates) {
        RestoreTrayHoverState(state);
    }
    g_trayHoverStates.clear();
    g_hoverUpdatePending.store(false, std::memory_order_release);
}

bool IsBatterySystemTrayIcon(FrameworkElement element) {
    std::vector<FrameworkElement> batteryIconContents;
    CollectDescendantsByClassName(element, L"SystemTray.BatteryIconContent",
                                  batteryIconContents);
    return !batteryIconContents.empty();
}

void ApplyTrayHoverEffects(FrameworkElement systemTrayFrameGrid,
                           XamlRoot xamlRoot,
                           HWND hTaskbarWnd,
                           bool isPrimaryTaskbar) {
    if (g_unloading || !g_settings.hoverReveal) {
        return;
    }

    for (auto it = g_trayHoverStates.begin();
         it != g_trayHoverStates.end();) {
        auto frame = it->frame.get();
        auto oldRoot = it->xamlRoot.get();
        bool stale = !frame || !oldRoot;
        if (!stale) {
            try {
                stale = frame.XamlRoot() != oldRoot;
            } catch (...) {
                stale = true;
            }
        }
        if (stale) {
            RestoreTrayHoverState(*it);
            it = g_trayHoverStates.erase(it);
        } else {
            ++it;
        }
    }

    static constexpr PCWSTR kHoverTargetRoots[] = {
        L"NotifyIconStack", L"NotificationAreaIcons", L"MainStack",
        L"NonActivatableStack", L"ControlCenterButton",
        L"NotificationCenterButton",
    };
    static constexpr PCWSTR kTrayBoundsElements[] = {
        L"NotifyIconStack", L"NotificationAreaIcons", L"MainStack",
        L"NonActivatableStack", L"ControlCenterButton",
        L"NotificationCenterButton",
    };

    std::vector<FrameworkElement> clockStacks;
    CollectDescendantsByName(systemTrayFrameGrid, L"SecondaryClockStack",
                             clockStacks);
    std::vector<FrameworkElement> clockContentElements;
    CollectDescendantsByClassName(systemTrayFrameGrid,
                                  L"SystemTray.DateTimeIconContent",
                                  clockContentElements);

    const bool clockVisible = IsClockEnabledOnTaskbar(isPrimaryTaskbar);
    std::vector<FrameworkElement> protectedClockElements;
    auto addProtectedClockElement = [&protectedClockElements](
                                        FrameworkElement element) {
        if (element &&
            std::find(protectedClockElements.begin(),
                      protectedClockElements.end(), element) ==
                protectedClockElements.end()) {
            protectedClockElements.push_back(element);
        }
    };
    if (clockVisible) {
        for (const auto& element : clockStacks) {
            addProtectedClockElement(element);
        }
        for (const auto& element : clockContentElements) {
            addProtectedClockElement(element);
        }
        addProtectedClockElement(
            FindChildByName(systemTrayFrameGrid, L"NotificationCenterButton"));

        // Some recent taskbar builds place the date content inside a generic
        // SystemTrayIcon. Protect that wrapper as well as the content itself.
        std::vector<FrameworkElement> systemTrayIcons;
        CollectDescendantsByClassName(systemTrayFrameGrid,
                                      L"SystemTray.IconView",
                                      systemTrayIcons);
        for (const auto& element : systemTrayIcons) {
            if (element.Name() == L"SystemTrayIcon" &&
                IsClockRelatedElement(element, clockStacks,
                                      clockContentElements, true)) {
                addProtectedClockElement(element);
            }
        }
    }

    auto forceClockElementsVisible = [&]() {
        if (!clockVisible) {
            return;
        }

        for (const auto& element : protectedClockElements) {
            try {
                auto visual =
                    XamlHosting::ElementCompositionPreview::GetElementVisual(
                        element);
                visual.StopAnimation(L"Opacity");
                visual.Opacity(1.0f);
            } catch (...) {
            }
            try {
                if (element.Visibility() != Visibility::Visible) {
                    element.Visibility(Visibility::Visible);
                }
            } catch (...) {
            }
        }
    };

    std::vector<FrameworkElement> hoverElements;
    auto appendTopmostHoverElement = [&](FrameworkElement candidate) {
        if (!candidate) {
            return;
        }

        auto isAncestor = [](FrameworkElement ancestor,
                             FrameworkElement element) {
            try {
                return IsSameOrAncestorElement(ancestor, element);
            } catch (...) {
                return false;
            }
        };

        for (auto it = hoverElements.begin(); it != hoverElements.end();) {
            if (*it == candidate || isAncestor(*it, candidate)) {
                // An existing parent already controls this element's opacity.
                return;
            }
            if (isAncestor(candidate, *it)) {
                // Prefer the new parent so an element and its parent never
                // receive separate, potentially out-of-sync animations.
                it = hoverElements.erase(it);
            } else {
                ++it;
            }
        }

        hoverElements.push_back(candidate);
    };
    auto addTopmostHoverElement = [&](FrameworkElement candidate) {
        if (candidate &&
            !IsClockRelatedElement(candidate, clockStacks,
                                   clockContentElements, clockVisible)) {
            appendTopmostHoverElement(candidate);
        }
    };

    for (PCWSTR name : kHoverTargetRoots) {
        if (g_settings.dynamicLanguageBar &&
            wcscmp(name, L"NonActivatableStack") == 0) {
            continue;
        }
        if (auto root = FindChildByName(systemTrayFrameGrid, name)) {
            const bool isControlCenterButton =
                wcscmp(name, L"ControlCenterButton") == 0;
            const bool isNotificationCenterButton =
                wcscmp(name, L"NotificationCenterButton") == 0;

            if (isNotificationCenterButton && clockVisible) {
                // The whole button and every descendant stay visible with
                // the clock enabled; never fade its bell or date subtree.
                continue;
            }

            if (isNotificationCenterButton ||
                (isControlCenterButton && !g_settings.pinBatteryIcon)) {
                // With no visible clock, or with an unpinned quick-settings
                // group, animate the whole button as one visual element.
                addTopmostHoverElement(root);
                continue;
            }

            std::vector<FrameworkElement> rootTargets;
            CollectNativeSystemTrayHoverTargets(
                root, rootTargets, clockStacks, clockContentElements,
                clockVisible);
            for (const auto& element : rootTargets) {
                if (g_settings.pinBatteryIcon &&
                    IsBatterySystemTrayIcon(element)) {
                    continue;
                }

                auto parent = Media::VisualTreeHelper::GetParent(element)
                                  .try_as<FrameworkElement>();
                bool hasItemContainer =
                    parent && winrt::get_class_name(parent) ==
                                  L"Windows.UI.Xaml.Controls.ContentPresenter";
                FrameworkElement opacityTarget =
                    hasItemContainer ? parent : element;
                if (opacityTarget != element &&
                    IsClockRelatedElement(opacityTarget, clockStacks,
                                          clockContentElements,
                                          clockVisible)) {
                    // This presenter also contains the clock; animate only
                    // the separately verified tray icon instead.
                    opacityTarget = element;
                }
                appendTopmostHoverElement(opacityTarget);
            }
        }
    }

    std::vector<FrameworkElement> boundsElements;
    for (const auto& element : clockStacks) {
        boundsElements.push_back(element);
    }
    for (PCWSTR name : kTrayBoundsElements) {
        if (auto element = FindChildByName(systemTrayFrameGrid, name)) {
            boundsElements.push_back(element);
        }
    }
    for (const auto& element : clockContentElements) {
        boundsElements.push_back(element);
    }

    const bool vertical = IsVerticalOrientationState(
        GetOrientationStatesGroup(systemTrayFrameGrid));
    std::stable_sort(
        hoverElements.begin(), hoverElements.end(),
        [systemTrayFrameGrid, vertical](FrameworkElement first,
                                        FrameworkElement second) {
            Foundation::Rect firstBounds{};
            Foundation::Rect secondBounds{};
            bool firstValid = GetElementBoundsInFrame(
                first, systemTrayFrameGrid, &firstBounds);
            bool secondValid = GetElementBoundsInFrame(
                second, systemTrayFrameGrid, &secondBounds);
            if (firstValid != secondValid) {
                return firstValid;
            }
            if (!firstValid) {
                return false;
            }

            if (vertical) {
                if (firstBounds.Y != secondBounds.Y) {
                    return firstBounds.Y < secondBounds.Y;
                }
                return firstBounds.X < secondBounds.X;
            }
            if (firstBounds.X != secondBounds.X) {
                return firstBounds.X < secondBounds.X;
            }
            return firstBounds.Y < secondBounds.Y;
        });

    auto existingState = std::find_if(
        g_trayHoverStates.begin(), g_trayHoverStates.end(),
        [&systemTrayFrameGrid](const TrayHoverState& state) {
            return state.frame.get() == systemTrayFrameGrid;
        });
    std::vector<FrameworkElement> formerlyClockTargets;
    if (existingState != g_trayHoverStates.end()) {
        const size_t oldElementCount = existingState->elements.size();
        const size_t oldBoundsCount = existingState->boundsElements.size();
        std::erase_if(existingState->elements,
                      [](const TrayHoverElementState& elementState) {
                          return !elementState.element.get();
                      });
        std::erase_if(existingState->boundsElements,
                      [](const auto& weakElement) {
                          return !weakElement.get();
                      });
        bool sameTargets =
            oldElementCount == existingState->elements.size() &&
            existingState->elements.size() == hoverElements.size();
        bool sameBounds =
            oldBoundsCount == existingState->boundsElements.size() &&
            existingState->boundsElements.size() == boundsElements.size();
        bool sameAnimationMode =
            existingState->animationMode == g_settings.hoverAnimationMode;
        for (const auto& elementState : existingState->elements) {
            auto element = elementState.element.get();
            if (element &&
                IsClockRelatedElement(element, clockStacks,
                                      clockContentElements, clockVisible)) {
                formerlyClockTargets.push_back(element);
            }
        }
        if (!formerlyClockTargets.empty()) {
            sameTargets = false;
        }
        if (sameTargets) {
            for (size_t i = 0; i < hoverElements.size(); ++i) {
                if (existingState->elements[i].element.get() !=
                    hoverElements[i]) {
                    sameTargets = false;
                    break;
                }
            }
        }
        if (sameBounds) {
            for (const auto& bound : boundsElements) {
                if (std::none_of(
                        existingState->boundsElements.begin(),
                        existingState->boundsElements.end(),
                        [&bound](const auto& stateBound) {
                            return stateBound.get() == bound;
                        })) {
                    sameBounds = false;
                    break;
                }
            }
        }
        bool sameHost = existingState->taskbarWnd == hTaskbarWnd &&
                        existingState->isPrimaryTaskbar == isPrimaryTaskbar &&
                        existingState->xamlRoot.get() == xamlRoot;
        if (sameTargets && sameBounds && sameAnimationMode && sameHost) {
            forceClockElementsVisible();
            return;
        }

        RestoreTrayHoverState(*existingState);
        g_trayHoverStates.erase(existingState);
    }

    // Restore legacy targets which may have captured a date-bearing wrapper
    // before the stronger clock subtree filter was applied.
    for (const auto& element : formerlyClockTargets) {
        addProtectedClockElement(element);
    }
    forceClockElementsVisible();

    TrayHoverState state{};
    state.frame = systemTrayFrameGrid;
    state.xamlRoot = xamlRoot;
    state.taskbarWnd = hTaskbarWnd;
    state.isPrimaryTaskbar = isPrimaryTaskbar;
    state.animationMode = g_settings.hoverAnimationMode;
    for (const auto& element : boundsElements) {
        state.boundsElements.push_back(element);
    }
    for (const auto& element : hoverElements) {
        try {
            auto visual = XamlHosting::ElementCompositionPreview::GetElementVisual(
                element);
            float opacity = visual.Opacity();
            state.elements.push_back({element, opacity, opacity});
        } catch (...) {
            Wh_Log(L"Failed to get native tray icon visual");
        }
    }

    if (state.boundsElements.empty()) {
        return;
    }

    g_trayHoverStates.push_back(std::move(state));
    SubscribeTrayHoverBoundsInvalidation(g_trayHoverStates.back());

    POINT cursorPosition{};
    if (GetCursorPos(&cursorPosition)) {
        UpdateTrayHoverAtScreenPoint(cursorPosition);
    }
}

bool SameLayoutValue(double first, double second) {
    return first == second || (std::isnan(first) && std::isnan(second));
}

void SetClockElementVisibility(FrameworkElement element, bool show) {
    if (!element || g_unloading) {
        return;
    }

    Visibility targetVisibility =
        show ? Visibility::Visible : Visibility::Collapsed;
    std::erase_if(g_clockVisibilityStates,
                  [](const ClockVisibilityState& state) {
                      return !state.element.get();
                  });
    auto state = std::find_if(
        g_clockVisibilityStates.begin(), g_clockVisibilityStates.end(),
        [&element](const ClockVisibilityState& item) {
            return item.element.get() == element;
        });
    bool wasHiddenByMod = false;
    if (state == g_clockVisibilityStates.end()) {
        g_clockVisibilityStates.push_back(
            {element, element.Visibility(), targetVisibility, element.Width(),
             element.MinWidth(), element.MaxWidth(),
             element.IsHitTestVisible()});
        state = std::prev(g_clockVisibilityStates.end());
    } else {
        wasHiddenByMod = state->appliedVisibility == Visibility::Collapsed;
    }
    state->appliedVisibility = targetVisibility;

    if (show && wasHiddenByMod) {
        if (!SameLayoutValue(element.Width(), state->originalWidth)) {
            element.Width(state->originalWidth);
        }
        if (!SameLayoutValue(element.MinWidth(), state->originalMinWidth)) {
            element.MinWidth(state->originalMinWidth);
        }
        if (!SameLayoutValue(element.MaxWidth(), state->originalMaxWidth)) {
            element.MaxWidth(state->originalMaxWidth);
        }
        if (element.IsHitTestVisible() != state->originalHitTestVisible) {
            element.IsHitTestVisible(state->originalHitTestVisible);
        }
    } else if (!show) {
        if (!SameLayoutValue(element.Width(), 0)) {
            element.Width(0);
        }
        if (!SameLayoutValue(element.MinWidth(), 0)) {
            element.MinWidth(0);
        }
        if (!SameLayoutValue(element.MaxWidth(), 0)) {
            element.MaxWidth(0);
        }
        if (element.IsHitTestVisible()) {
            element.IsHitTestVisible(false);
        }
    }

    if (element.Visibility() != targetVisibility) {
        element.Visibility(targetVisibility);
    }
}

void ApplyChevronSpacing(FrameworkElement systemTrayFrameGrid) {
    if (g_unloading) {
        return;
    }

    std::erase_if(g_chevronSpacingStates,
                  [](const ChevronSpacingState& state) {
                      return !state.element.get();
                  });

    auto chevronStack =
        FindChildByName(systemTrayFrameGrid, L"NotifyIconStack");
    if (!chevronStack) {
        return;
    }

    if (g_settings.chevronSpacing == 0) {
        auto state = std::find_if(
            g_chevronSpacingStates.begin(), g_chevronSpacingStates.end(),
            [&chevronStack](const ChevronSpacingState& item) {
                return item.element.get() == chevronStack;
            });
        if (state != g_chevronSpacingStates.end()) {
            chevronStack.Margin(state->originalMargin);
            g_chevronSpacingStates.erase(state);
        }
        return;
    }

    auto state = std::find_if(
        g_chevronSpacingStates.begin(), g_chevronSpacingStates.end(),
        [&chevronStack](const ChevronSpacingState& item) {
            return item.element.get() == chevronStack;
        });
    if (state == g_chevronSpacingStates.end()) {
        g_chevronSpacingStates.push_back(
            {chevronStack, chevronStack.Margin()});
        state = std::prev(g_chevronSpacingStates.end());
    }

    Thickness margin = state->originalMargin;
    double spacing = g_settings.chevronSpacing;
    auto orientationStates = GetOrientationStatesGroup(systemTrayFrameGrid);
    if (IsVerticalOrientationState(orientationStates)) {
        margin.Bottom += spacing;
    } else if (systemTrayFrameGrid.FlowDirection() ==
               FlowDirection::RightToLeft) {
        margin.Left += spacing;
    } else {
        margin.Right += spacing;
    }

    auto currentMargin = chevronStack.Margin();
    if (currentMargin.Left != margin.Left ||
        currentMargin.Top != margin.Top ||
        currentMargin.Right != margin.Right ||
        currentMargin.Bottom != margin.Bottom) {
        chevronStack.Margin(margin);
    }
}

void RestoreChevronSpacing() {
    for (const auto& state : g_chevronSpacingStates) {
        if (auto element = state.element.get()) {
            try {
                element.Margin(state.originalMargin);
            } catch (...) {
            }
        }
    }

    g_chevronSpacingStates.clear();
}

void RestoreElementTranslation(const ElementTranslationState& state);

void SetElementTranslation(ElementTranslationState& state,
                           FrameworkElement element,
                           double offsetX,
                           double offsetY) {
    if (!element) {
        return;
    }

    if (state.element.get() == element && state.offsetTransform) {
        try {
            if (element.RenderTransform() == state.appliedTransform) {
                state.offsetTransform.X(offsetX);
                state.offsetTransform.Y(offsetY);
                return;
            }
        } catch (...) {
        }
        RestoreElementTranslation(state);
    } else if (state.element.get()) {
        RestoreElementTranslation(state);
    }

    auto originalTransform = element.RenderTransform();
    auto appliedTransform = Media::TransformGroup();
    if (originalTransform) {
        appliedTransform.Children().Append(originalTransform);
    }

    auto offsetTransform = Media::TranslateTransform();
    offsetTransform.X(offsetX);
    offsetTransform.Y(offsetY);
    appliedTransform.Children().Append(offsetTransform);
    element.RenderTransform(appliedTransform);

    state.element = element;
    state.originalTransform = originalTransform;
    state.appliedTransform = appliedTransform;
    state.offsetTransform = offsetTransform;
}

void RestoreElementTranslation(const ElementTranslationState& state) {
    auto element = state.element.get();
    if (!element || !state.appliedTransform) {
        return;
    }

    try {
        if (element.RenderTransform() == state.appliedTransform) {
            element.RenderTransform(state.originalTransform);
        }
    } catch (...) {
    }
}

void ApplyTrayAreaOffset(FrameworkElement systemTrayFrameGrid,
                         HWND taskbarWnd) {
    for (auto it = g_trayAreaOffsetStates.begin();
         it != g_trayAreaOffsetStates.end();) {
        if (it->frame.element.get()) {
            ++it;
            continue;
        }

        RestoreElementTranslation(it->clockButton);
        it = g_trayAreaOffsetStates.erase(it);
    }

    auto state = std::find_if(
        g_trayAreaOffsetStates.begin(), g_trayAreaOffsetStates.end(),
        [taskbarWnd](const TrayAreaOffsetState& item) {
            return item.taskbarWnd == taskbarWnd;
        });

    if (state != g_trayAreaOffsetStates.end() &&
        state->frame.element.get() != systemTrayFrameGrid) {
        RestoreElementTranslation(state->clockButton);
        RestoreElementTranslation(state->frame);
        *state = TrayAreaOffsetState{};
        state->taskbarWnd = taskbarWnd;
    }

    if (g_unloading || g_settings.trayAreaOffset == 0) {
        if (state != g_trayAreaOffsetStates.end()) {
            RestoreElementTranslation(state->clockButton);
            RestoreElementTranslation(state->frame);
            g_trayAreaOffsetStates.erase(state);
        }
        return;
    }

    bool vertical = IsVerticalOrientationState(
        GetOrientationStatesGroup(systemTrayFrameGrid));
    double offsetX = vertical ? 0 : -g_settings.trayAreaOffset;
    double offsetY = vertical ? -g_settings.trayAreaOffset : 0;

    if (state == g_trayAreaOffsetStates.end()) {
        g_trayAreaOffsetStates.emplace_back();
        state = std::prev(g_trayAreaOffsetStates.end());
        state->taskbarWnd = taskbarWnd;
    }

    SetElementTranslation(state->frame, systemTrayFrameGrid, offsetX, offsetY);

    // The clock and its flyout button stay in their native position while the
    // rest of the tray cluster moves inward from the screen edge.
    auto clockButton =
        FindChildByName(systemTrayFrameGrid, L"NotificationCenterButton");
    if (clockButton) {
        SetElementTranslation(state->clockButton, clockButton, -offsetX,
                              -offsetY);
    } else {
        RestoreElementTranslation(state->clockButton);
        state->clockButton = ElementTranslationState{};
    }
}

void RestoreTrayAreaOffset() {
    for (const auto& state : g_trayAreaOffsetStates) {
        RestoreElementTranslation(state.clockButton);
        RestoreElementTranslation(state.frame);
    }
    g_trayAreaOffsetStates.clear();
}

void ApplyClockDisplayMode(FrameworkElement systemTrayFrameGrid,
                           bool isPrimaryTaskbar) {
    if (g_unloading) {
        return;
    }

    bool show = IsClockEnabledOnTaskbar(isPrimaryTaskbar);

    std::vector<FrameworkElement> clockStacks;
    CollectDescendantsByName(systemTrayFrameGrid, L"SecondaryClockStack",
                             clockStacks);
    for (const auto& element : clockStacks) {
        SetClockElementVisibility(element, show);
    }

    // This is the clickable shell button for the date, calendar, and
    // notification flyout. Hiding only its clock content leaves an invisible
    // hit target behind on monitors where the clock is disabled.
    if (auto notificationCenterButton =
            FindChildByName(systemTrayFrameGrid, L"NotificationCenterButton")) {
        SetClockElementVisibility(notificationCenterButton, show);
    }

    std::vector<FrameworkElement> dateTimeElements;
    CollectDescendantsByClassName(systemTrayFrameGrid,
                                  L"SystemTray.DateTimeIconContent",
                                  dateTimeElements);
    for (const auto& element : dateTimeElements) {
        SetClockElementVisibility(element, show);
    }
}

void RestoreClockDisplayMode() {
    for (const auto& state : g_clockVisibilityStates) {
        if (auto element = state.element.get()) {
            try {
                if (element.Visibility() == state.appliedVisibility) {
                    element.Visibility(state.originalVisibility);
                }
                if (SameLayoutValue(element.Width(), 0)) {
                    element.Width(state.originalWidth);
                }
                if (SameLayoutValue(element.MinWidth(), 0)) {
                    element.MinWidth(state.originalMinWidth);
                }
                if (SameLayoutValue(element.MaxWidth(), 0)) {
                    element.MaxWidth(state.originalMaxWidth);
                }
                if (!element.IsHitTestVisible()) {
                    element.IsHitTestVisible(state.originalHitTestVisible);
                }
            } catch (...) {
            }
        }
    }

    g_clockVisibilityStates.clear();
}

bool ApplyStyle(XamlRoot xamlRoot, bool isPrimaryTaskbar, HWND hTaskbarWnd) {
    FrameworkElement systemTrayFrameGrid = FindSystemTrayFrameGrid(xamlRoot);
    if (!systemTrayFrameGrid) {
        return false;
    }

    bool somethingSucceeded = false;

    ApplyTrayAreaOffset(systemTrayFrameGrid, hTaskbarWnd);
    ApplyChevronSpacing(systemTrayFrameGrid);
    ApplyClockDisplayMode(systemTrayFrameGrid, isPrimaryTaskbar);
    ApplyDynamicLanguagePlacement(systemTrayFrameGrid);

    FrameworkElement mainStack =
        FindChildByName(systemTrayFrameGrid, L"MainStack");
    if (mainStack) {
        somethingSucceeded |= ApplyMainStackStyle(mainStack);
    }

    FrameworkElement nonActivatableStack =
        FindChildByName(systemTrayFrameGrid, L"NonActivatableStack");
    if (nonActivatableStack) {
        somethingSucceeded |=
            ApplyNonActivatableStackStyle(nonActivatableStack);
    }

    FrameworkElement controlCenterButton =
        FindChildByName(systemTrayFrameGrid, L"ControlCenterButton");
    if (controlCenterButton) {
        somethingSucceeded |=
            ApplyControlCenterButtonStyle(controlCenterButton);
    }

    FrameworkElement notificationCenterButton =
        FindChildByName(systemTrayFrameGrid, L"NotificationCenterButton");
    if (notificationCenterButton) {
        somethingSucceeded |=
            ApplyNotificationCenterButtonStyle(notificationCenterButton);
    }

    FrameworkElement showDesktopStack =
        FindChildByName(systemTrayFrameGrid, L"ShowDesktopStack");
    if (showDesktopStack) {
        somethingSucceeded |= ApplyShowDesktopStackStyle(showDesktopStack);
    }

    // Apply after clock/bell styling so the hover target list reflects the
    // effective visibility of the clock and the user's bell setting.
    ApplyTrayHoverEffects(systemTrayFrameGrid, xamlRoot, hTaskbarWnd,
                          isPrimaryTaskbar);

    return somethingSucceeded;
}

using IconView_IconView_t = void*(WINAPI*)(void* pThis);
IconView_IconView_t IconView_IconView_Original;
void* WINAPI IconView_IconView_Hook(void* pThis) {
    Wh_Log(L">");

    void* ret = IconView_IconView_Original(pThis);

    // A new icon view has nothing to restore, and the revoker list is released
    // while unloading.
    if (g_unloading) {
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
                        RoutedEventArgs const& e) {
            Wh_Log(L">");

            g_autoRevokerList->erase(autoRevokerIt);

            auto iconView = sender.try_as<FrameworkElement>();
            if (!iconView) {
                return;
            }

            auto className = winrt::get_class_name(iconView);
            Wh_Log(L"className: %s", className.c_str());

            if (className == L"SystemTray.IconView") {
                if (iconView.Name() == L"SystemTrayIcon") {
                    if (IsChildOfElementByName(iconView, L"MainStack")) {
                        ApplyMainStackIconViewStyle(iconView);
                    } else if (IsChildOfElementByName(iconView,
                                                      L"NonActivatableStack")) {
                        ApplyNonActivatableStackIconViewStyle(iconView);
                    } else if (IsChildOfElementByName(iconView,
                                                      L"ControlCenterButton")) {
                        ApplyControlCenterButtonIconStyle(iconView);
                    } else if (IsChildOfElementByName(
                                   iconView, L"NotificationCenterButton")) {
                        ApplyBellIconStyle(iconView);
                    } else if (IsChildOfElementByName(iconView,
                                                      L"ShowDesktopStack")) {
                        ApplyShowDesktopStyle(iconView);
                    }
                }

                // Refresh parent tray layout only when an icon is created or
                // loaded. This replaces the 100-500 ms taskbar-wide rescans.
                if (auto systemTrayFrameGrid =
                        GetParentElementByName(iconView,
                                               L"SystemTrayFrameGrid")) {
                    if (g_settings.dynamicLanguageBar) {
                        ApplyDynamicLanguagePlacement(systemTrayFrameGrid);
                    }
                    if (g_settings.chevronSpacing > 0) {
                        ApplyChevronSpacing(systemTrayFrameGrid);
                    }
                    if (g_settings.hoverReveal) {
                        auto hoverState = std::find_if(
                            g_trayHoverStates.begin(),
                            g_trayHoverStates.end(),
                            [&systemTrayFrameGrid](const TrayHoverState& item) {
                                return item.frame.get() ==
                                       systemTrayFrameGrid;
                            });
                        if (hoverState != g_trayHoverStates.end()) {
                            const HWND taskbarWnd = hoverState->taskbarWnd;
                            const bool isPrimaryTaskbar =
                                hoverState->isPrimaryTaskbar;
                            try {
                                ApplyTrayHoverEffects(
                                    systemTrayFrameGrid,
                                    systemTrayFrameGrid.XamlRoot(),
                                    taskbarWnd, isPrimaryTaskbar);
                            } catch (...) {
                                Wh_Log(L"Failed to refresh tray hover targets");
                            }
                        }
                    }
                }
            }
        });

    return ret;
}

// Sets the columns and item width of a wrap grid for all of its icons,
// including the hidden ones, e.g. when icons are added or removed. The hidden
// icons are excluded from the layout again afterwards.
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

    const bool updateMainStack =
        g_settings.hideMicrophoneIcon || g_settings.hideGeolocationIcon ||
        g_settings.hideStudioEffectsIcon || g_settings.hideRecallIcon ||
        (g_settings.hideBatteryIcon && !g_settings.pinBatteryIcon);
    const bool updateControlCenter =
        g_settings.hideVolumeIcon || g_settings.hideNetworkIcon ||
        (g_settings.hideBatteryIcon && !g_settings.pinBatteryIcon);
    if (!updateMainStack && !updateControlCenter) {
        return;
    }

    try {
        DependencyObject dependencyObject = nullptr;
        winrt::copy_from_abi(dependencyObject, *(void**)element);
        auto frameworkElement = dependencyObject.try_as<FrameworkElement>();
        if (!frameworkElement) {
            return;
        }

        auto name = frameworkElement.Name();
        Wh_Log(L"> %s %u", name.c_str(), itemCount);

        if (name == L"MainStack" && updateMainStack) {
            ApplyMainStackStyle(frameworkElement);
        } else if (name == L"ControlCenterButton" && updateControlCenter) {
            ApplyControlCenterButtonStyle(frameworkElement);
        }
    } catch (...) {
        HRESULT hr = winrt::to_hresult();
        Wh_Log(L"Error %08X", hr);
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
        // 48:83EC 28 | sub rsp,28
        // 48:83C1 48 | add rcx,48
        const BYTE* b = (const BYTE*)TaskbarHost_FrameHeight_Original;
        if (b[0] == 0x48 && b[1] == 0x83 && b[2] == 0xEC && b[4] == 0x48 &&
            b[5] == 0x83 && b[6] == 0xC1 && b[7] <= 0x7F) {
            taskbarElementIUnknownOffset = b[7];
        } else {
            Wh_Log(L"Unsupported TaskbarHost::FrameHeight");
        }
    }
#elif defined(_M_ARM64)
    {
        // 7f2303d5 pacibsp
        // fd7bbfa9 stp     fp, lr, [sp, #-0x10]!
        // fd030091 mov     fp, sp
        // 080c41f8 ldr     x8, [x0, #0x10]!
        const DWORD* p = (const DWORD*)TaskbarHost_FrameHeight_Original;
        if (p[0] == 0xD503237F && (p[1] & 0xFFC07FFF) == 0xA9807BFD &&
            p[2] == 0x910003FD && (p[3] & 0xFFF00FE0) == 0xF8400C00) {
            taskbarElementIUnknownOffset = (p[3] >> 12) & 0xFF;
        } else {
            Wh_Log(L"Unsupported TaskbarHost::FrameHeight");
        }
    }
#else
#error "Unsupported architecture"
#endif

    auto* taskbarElementIUnknown =
        *(IUnknown**)((BYTE*)taskbarHostSharedPtr[0] +
                      taskbarElementIUnknownOffset);

    FrameworkElement taskbarElement = nullptr;
    taskbarElementIUnknown->QueryInterface(winrt::guid_of<FrameworkElement>(),
                                           winrt::put_abi(taskbarElement));

    auto result = taskbarElement ? taskbarElement.XamlRoot() : nullptr;

    std__Ref_count_base__Decref_Original(taskbarHostSharedPtr[1]);

    return result;
}

XamlRoot GetTaskbarXamlRoot(HWND hTaskbarWnd) {
    HWND hTaskSwWnd = (HWND)GetProp(hTaskbarWnd, L"TaskbandHWND");
    if (!hTaskSwWnd) {
        return nullptr;
    }

    void* taskBand = (void*)GetWindowLongPtr(hTaskSwWnd, 0);
    void* taskBandForTaskListWndSite = taskBand;
    for (int i = 0; *(void**)taskBandForTaskListWndSite !=
                    CTaskBand_ITaskListWndSite_vftable;
         i++) {
        if (i == 20) {
            return nullptr;
        }

        taskBandForTaskListWndSite = (void**)taskBandForTaskListWndSite + 1;
    }

    void* taskbarHostSharedPtr[2]{};
    CTaskBand_GetTaskbarHost_Original(taskBandForTaskListWndSite,
                                      taskbarHostSharedPtr);

    return XamlRootFromTaskbarHostSharedPtr(taskbarHostSharedPtr);
}

XamlRoot GetSecondaryTaskbarXamlRoot(HWND hSecondaryTaskbarWnd) {
    HWND hTaskSwWnd =
        (HWND)FindWindowEx(hSecondaryTaskbarWnd, nullptr, L"WorkerW", nullptr);
    if (!hTaskSwWnd) {
        return nullptr;
    }

    void* taskBand = (void*)GetWindowLongPtr(hTaskSwWnd, 0);
    void* taskBandForTaskListWndSite = taskBand;
    for (int i = 0; *(void**)taskBandForTaskListWndSite !=
                    CSecondaryTaskBand_ITaskListWndSite_vftable;
         i++) {
        if (i == 20) {
            return nullptr;
        }

        taskBandForTaskListWndSite = (void**)taskBandForTaskListWndSite + 1;
    }

    void* taskbarHostSharedPtr[2]{};
    CSecondaryTaskBand_GetTaskbarHost_Original(taskBandForTaskListWndSite,
                                               taskbarHostSharedPtr);

    return XamlRootFromTaskbarHostSharedPtr(taskbarHostSharedPtr);
}

using RunFromWindowThreadProc_t = void(WINAPI*)(void* parameter);

bool RunFromWindowThread(HWND hWnd,
                         RunFromWindowThreadProc_t proc,
                         void* procParam) {
    static const UINT runFromWindowThreadRegisteredMsg =
        RegisterWindowMessage(L"Windhawk_RunFromWindowThread_" WH_MOD_ID);

    struct RUN_FROM_WINDOW_THREAD_PARAM {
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

    // This short-lived hook is restricted to Explorer's own taskbar thread;
    // it marshals XAML work and is never installed in other processes.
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

bool IsBlockedInteractiveControlType(int controlType) {
    switch (controlType) {
        case UIA_ButtonControlTypeId:
        case UIA_CheckBoxControlTypeId:
        case UIA_HyperlinkControlTypeId:
        case UIA_ListControlTypeId:
        case UIA_ListItemControlTypeId:
        case UIA_MenuItemControlTypeId:
        case UIA_RadioButtonControlTypeId:
        case UIA_SplitButtonControlTypeId:
        case UIA_TabControlTypeId:
        case UIA_TabItemControlTypeId:
        case UIA_TreeItemControlTypeId:
            return true;
    }
    return false;
}

bool IsBoundaryControlType(int controlType) {
    return controlType == UIA_DocumentControlTypeId ||
           controlType == UIA_GroupControlTypeId ||
           controlType == UIA_PaneControlTypeId ||
           controlType == UIA_WindowControlTypeId;
}

bool IsTextRangeEditable(IUIAutomationElement* element) {
    IUIAutomationTextPattern* textPattern = nullptr;
    if (FAILED(element->GetCurrentPatternAs(
            UIA_TextPatternId, IID_PPV_ARGS(&textPattern))) ||
        !textPattern) {
        return false;
    }

    IUIAutomationTextRange* documentRange = nullptr;
    HRESULT rangeResult = textPattern->get_DocumentRange(&documentRange);
    textPattern->Release();
    if (FAILED(rangeResult) || !documentRange) {
        return false;
    }

    VARIANT readOnlyValue;
    VariantInit(&readOnlyValue);
    HRESULT attributeResult =
        documentRange->GetAttributeValue(UIA_IsReadOnlyAttributeId,
                                         &readOnlyValue);
    documentRange->Release();

    bool editable = SUCCEEDED(attributeResult) &&
                    readOnlyValue.vt == VT_BOOL &&
                    readOnlyValue.boolVal == VARIANT_FALSE;
    VariantClear(&readOnlyValue);
    return editable;
}

bool IsEditableEditControl(IUIAutomationElement* element) {
    IUIAutomationValuePattern* valuePattern = nullptr;
    if (SUCCEEDED(element->GetCurrentPatternAs(
            UIA_ValuePatternId, IID_PPV_ARGS(&valuePattern))) &&
        valuePattern) {
        BOOL isReadOnly = TRUE;
        bool gotReadOnly =
            SUCCEEDED(valuePattern->get_CurrentIsReadOnly(&isReadOnly));
        valuePattern->Release();
        if (gotReadOnly) {
            return !isReadOnly;
        }
    }

    // Multiline edit controls may expose Text without exposing Value.
    return IsTextRangeEditable(element);
}

bool IsEditableTextEditControl(IUIAutomationElement* element) {
    IUIAutomationTextEditPattern* textEditPattern = nullptr;
    if (FAILED(element->GetCurrentPatternAs(
            UIA_TextEditPatternId, IID_PPV_ARGS(&textEditPattern))) ||
        !textEditPattern) {
        return false;
    }
    textEditPattern->Release();
    return IsTextRangeEditable(element);
}

bool IsPointInsideElementBounds(POINT point,
                                IUIAutomationElement* element) {
    RECT bounds{};
    if (FAILED(element->get_CurrentBoundingRectangle(&bounds)) ||
        bounds.right <= bounds.left || bounds.bottom <= bounds.top) {
        return false;
    }
    return point.x >= bounds.left && point.x < bounds.right &&
           point.y >= bounds.top && point.y < bounds.bottom;
}

bool IsClickOnBlockedInteractiveElement(
    IUIAutomationElement* hitElement,
    IUIAutomationTreeWalker* walker) {
    IUIAutomationElement* current = hitElement;
    if (current) current->AddRef();

    // Detect a text node inside an interactive control, but stop at document
    // and container boundaries. Ancestors are never accepted as input fields.
    for (int depth = 0; current && depth < 4; ++depth) {
        int controlType = 0;
        if (FAILED(current->get_CurrentControlType(&controlType))) {
            current->Release();
            return true;
        }
        if (IsBlockedInteractiveControlType(controlType)) {
            current->Release();
            return true;
        }
        if (IsBoundaryControlType(controlType) || !walker) {
            current->Release();
            return false;
        }

        IUIAutomationElement* parent = nullptr;
        HRESULT parentResult = walker->GetParentElement(current, &parent);
        current->Release();
        current = SUCCEEDED(parentResult) ? parent : nullptr;
    }

    if (current) current->Release();
    return false;
}

bool IsEditableTextInputAtPoint(POINT point,
                                IUIAutomation* uiAutomation,
                                IUIAutomationTreeWalker* walker) {
    if (!uiAutomation || !walker) return false;

    IUIAutomationElement* hitElement = nullptr;
    if (FAILED(uiAutomation->ElementFromPoint(point, &hitElement)) ||
        !hitElement) {
        return false;
    }
    bool blocked = IsClickOnBlockedInteractiveElement(hitElement, walker);
    hitElement->Release();
    if (blocked) return false;

    IUIAutomationElement* focusedElement = nullptr;
    if (FAILED(uiAutomation->GetFocusedElement(&focusedElement)) ||
        !focusedElement) {
        return false;
    }

    BOOL hasKeyboardFocus = FALSE;
    BOOL isEnabled = FALSE;
    int controlType = 0;
    bool gotState =
        SUCCEEDED(focusedElement->get_CurrentHasKeyboardFocus(
            &hasKeyboardFocus)) &&
        SUCCEEDED(focusedElement->get_CurrentIsEnabled(&isEnabled)) &&
        SUCCEEDED(focusedElement->get_CurrentControlType(&controlType));

    bool editable = false;
    if (gotState && hasKeyboardFocus && isEnabled &&
        !IsBlockedInteractiveControlType(controlType)) {
        if (controlType == UIA_EditControlTypeId) {
            editable = IsEditableEditControl(focusedElement);
        } else if (controlType != UIA_ComboBoxControlTypeId) {
            // Document/contenteditable and rich-text inputs must expose
            // TextEdit and a writable text range.
            editable = IsEditableTextEditControl(focusedElement);
        }
    }

    bool pointMatchesFocusedElement =
        editable && IsPointInsideElementBounds(point, focusedElement);
    focusedElement->Release();
    return pointMatchesFocusedElement;
}

struct TextInputClickWorkerRequest {
    HANDLE requestEvent;
    HMODULE workerModule;
};

void SignalTextInputWorker() {
    AcquireSRWLockShared(&g_textInputClickEventLock);
    if (HANDLE requestEvent =
            g_textInputClickRequestEvent.load(std::memory_order_acquire)) {
        SetEvent(requestEvent);
    }
    ReleaseSRWLockShared(&g_textInputClickEventLock);
}

void SetTextInputWorkerRequestEvent(HANDLE requestEvent) {
    AcquireSRWLockExclusive(&g_textInputClickEventLock);
    g_textInputClickRequestEvent.store(requestEvent, std::memory_order_release);
    ReleaseSRWLockExclusive(&g_textInputClickEventLock);
}

bool IsFullscreenWindow(HWND window) {
    if (!window) {
        return false;
    }

    if (GetWindowLongPtrW(window, GWL_EXSTYLE) & WS_EX_TOOLWINDOW) {
        return false;
    }

    WCHAR className[128]{};
    if (GetClassNameW(window, className, ARRAYSIZE(className))) {
        static constexpr PCWSTR kNonFullscreenShellClasses[] = {
            L"Progman",
            L"WorkerW",
            L"Shell_TrayWnd",
            L"Shell_SecondaryTrayWnd",
            L"Windows.UI.Core.CoreWindow",
            L"XamlExplorerHostIslandWindow",
            L"TopLevelWindowForOverflowXamlIsland",
        };
        for (PCWSTR shellClass : kNonFullscreenShellClasses) {
            if (_wcsicmp(className, shellClass) == 0) {
                return false;
            }
        }
    }

    DWORD processId = 0;
    if (!GetWindowThreadProcessId(window, &processId) ||
        processId == GetCurrentProcessId()) {
        return false;
    }

    // Explorer and the modern shell hosts can create full-monitor windows
    // (desktop surfaces, Start, search, lock/notification overlays). Their
    // geometry must never engage game fullscreen sleep mode.
    SetLastError(ERROR_SUCCESS);
    HANDLE process = OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION, FALSE,
                                 processId);
    if (!process && GetLastError() == ERROR_ACCESS_DENIED) {
        // Protected system windows, including consent.exe/UAC, are not games.
        return false;
    }
    if (process) {
        WCHAR imagePath[MAX_PATH]{};
        DWORD imagePathLength = ARRAYSIZE(imagePath);
        const bool gotImagePath = QueryFullProcessImageNameW(
            process, 0, imagePath, &imagePathLength);
        CloseHandle(process);
        if (gotImagePath) {
            PCWSTR executableName = wcsrchr(imagePath, L'\\');
            executableName = executableName ? executableName + 1 : imagePath;
            static constexpr PCWSTR kNonFullscreenShellProcesses[] = {
                L"explorer.exe",
                L"SearchHost.exe",
                L"StartMenuExperienceHost.exe",
                L"ShellExperienceHost.exe",
                L"LockApp.exe",
                L"TextInputHost.exe",
            };
            for (PCWSTR shellProcess : kNonFullscreenShellProcesses) {
                if (_wcsicmp(executableName, shellProcess) == 0) {
                    return false;
                }
            }
        }
    }

    RECT windowRect{};
    if (!GetWindowRect(window, &windowRect)) {
        return false;
    }

    HMONITOR monitor = MonitorFromWindow(window, MONITOR_DEFAULTTONEAREST);
    MONITORINFO monitorInfo{sizeof(MONITORINFO)};
    if (!monitor || !GetMonitorInfoW(monitor, &monitorInfo)) {
        return false;
    }

    constexpr LONG tolerance = 2;
    return windowRect.left <= monitorInfo.rcMonitor.left + tolerance &&
           windowRect.top <= monitorInfo.rcMonitor.top + tolerance &&
           windowRect.right >= monitorInfo.rcMonitor.right - tolerance &&
           windowRect.bottom >= monitorInfo.rcMonitor.bottom - tolerance;
}

bool IsFullscreenForegroundApp() {
    HWND foregroundWindow = GetForegroundWindow();
    bool isFullscreen = IsFullscreenWindow(foregroundWindow);
    g_fullscreenMode.store(isFullscreen, std::memory_order_release);
    g_cachedFullscreenForegroundWindow.store(
        isFullscreen ? foregroundWindow : nullptr, std::memory_order_release);
    return isFullscreen;
}

bool IsCachedFullscreenForegroundApp() {
    HWND cachedWindow = g_cachedFullscreenForegroundWindow.load(
        std::memory_order_acquire);
    if (!cachedWindow) {
        return false;
    }

    if (!IsWindow(cachedWindow) || !IsWindowVisible(cachedWindow)) {
        HWND expectedWindow = cachedWindow;
        if (g_cachedFullscreenForegroundWindow.compare_exchange_strong(
                expectedWindow, nullptr, std::memory_order_acq_rel)) {
            g_fullscreenMode.store(false, std::memory_order_release);
            UpdateRawInputRegistration(
                g_hoverMessageWindow.load(std::memory_order_acquire), true);
        }
        return false;
    }

    return GetForegroundWindow() == cachedWindow;
}

void RefreshTaskbarWindowRectCache(bool force = false) {
    const ULONGLONG now = GetTickCount64();
    AcquireSRWLockShared(&g_taskbarRectCacheLock);
    const bool fresh = g_taskbarRectCacheUpdatedAt &&
                       now - g_taskbarRectCacheUpdatedAt < 5000;
    ReleaseSRWLockShared(&g_taskbarRectCacheLock);
    if (!force && fresh) {
        return;
    }

    std::array<TaskbarWindowRect, 16> refreshed{};
    size_t refreshedCount = 0;
    struct EnumContext {
        std::array<TaskbarWindowRect, 16>* entries;
        size_t* count;
    } context{&refreshed, &refreshedCount};
    EnumWindows(
        [](HWND window, LPARAM parameter) -> BOOL {
            auto* context = reinterpret_cast<EnumContext*>(parameter);
            if (*context->count >= context->entries->size()) {
                return FALSE;
            }

            DWORD processId = 0;
            WCHAR className[64]{};
            if (!GetWindowThreadProcessId(window, &processId) ||
                processId != GetCurrentProcessId() ||
                !GetClassNameW(window, className, ARRAYSIZE(className)) ||
                (_wcsicmp(className, L"Shell_TrayWnd") != 0 &&
                 _wcsicmp(className, L"Shell_SecondaryTrayWnd") != 0)) {
                return TRUE;
            }

            RECT rect{};
            if (GetWindowRect(window, &rect)) {
                (*context->entries)[(*context->count)++] = {window, rect};
            }
            return TRUE;
        },
        reinterpret_cast<LPARAM>(&context));

    AcquireSRWLockExclusive(&g_taskbarRectCacheLock);
    g_taskbarRectCache = refreshed;
    g_taskbarRectCacheCount = refreshedCount;
    g_taskbarRectCacheUpdatedAt = now;
    ReleaseSRWLockExclusive(&g_taskbarRectCacheLock);
}

bool FindCachedTaskbarAtPoint(POINT point,
                              HWND* taskbarWindow,
                              RECT* taskbarRect) {
    RefreshTaskbarWindowRectCache();
    bool found = false;
    AcquireSRWLockShared(&g_taskbarRectCacheLock);
    for (size_t i = 0; i < g_taskbarRectCacheCount; ++i) {
        const auto& entry = g_taskbarRectCache[i];
        if (point.x >= entry.rect.left && point.x < entry.rect.right &&
            point.y >= entry.rect.top && point.y < entry.rect.bottom) {
            if (taskbarWindow) {
                *taskbarWindow = entry.window;
            }
            if (taskbarRect) {
                *taskbarRect = entry.rect;
            }
            found = true;
            break;
        }
    }
    ReleaseSRWLockShared(&g_taskbarRectCacheLock);
    return found;
}

bool IsTaskbarTrayAreaAtPoint(POINT point) {
    HWND cachedTaskbarWindow = nullptr;
    RECT taskbarRect{};
    // Most clicks are outside the taskbar. Reject them using the cached taskbar
    // rectangles before asking the window manager which window is under the
    // cursor.
    if (!FindCachedTaskbarAtPoint(point, &cachedTaskbarWindow, &taskbarRect)) {
        return false;
    }

    HWND window = WindowFromPoint(point);
    if (!window) {
        return false;
    }

    HWND rootWindow = GetAncestor(window, GA_ROOT);
    if (!rootWindow) {
        rootWindow = window;
    }
    HWND rootOwnerWindow = GetAncestor(window, GA_ROOTOWNER);

    // A fullscreen game can have a separate overlay window at the click point.
    // Check both the hit window and its owner before contacting UI Automation.
    if (IsFullscreenWindow(rootWindow) ||
        (rootOwnerWindow != rootWindow && IsFullscreenWindow(rootOwnerWindow))) {
        return true;
    }

    // WindowFromPoint can return a child of the taskbar. GA_ROOT resolves it to
    // the cached Shell_TrayWnd/Shell_SecondaryTrayWnd without another class-name
    // query or GetWindowRect call.
    if (rootWindow != cachedTaskbarWindow &&
        rootOwnerWindow != cachedTaskbarWindow) {
        return false;
    }

    LONG trayExtent = std::max<LONG>(200, GetSystemMetrics(SM_CXSMICON) * 12);
    if (taskbarRect.right - taskbarRect.left >=
        taskbarRect.bottom - taskbarRect.top) {
        return point.x >= taskbarRect.right - trayExtent &&
               point.x <= taskbarRect.right;
    }

    return point.y >= taskbarRect.bottom - trayExtent &&
           point.y <= taskbarRect.bottom;
}

void ShowDynamicLanguageIndicatorsOnTaskbar() {
    if (g_unloading ||
        !g_dynamicLanguageBarEnabled.load(std::memory_order_acquire)) {
        return;
    }

    if (HWND taskbarWnd = FindCurrentProcessTaskbarWnd()) {
        RunFromWindowThread(
            taskbarWnd,
            [](void*) { ShowDynamicLanguageIndicators(); }, nullptr);
    }
}

void ExitTextInputClickWorker(HANDLE requestEvent, HMODULE workerModule) {
    AcquireSRWLockExclusive(&g_textInputClickEventLock);
    HANDLE expectedEvent = requestEvent;
    if (g_textInputClickRequestEvent.compare_exchange_strong(
            expectedEvent, nullptr, std::memory_order_acq_rel)) {
        CloseHandle(requestEvent);
    }
    ReleaseSRWLockExclusive(&g_textInputClickEventLock);
    g_textInputClickWorkerRunning.store(false, std::memory_order_release);
    FreeLibraryAndExitThread(workerModule, 0);
}

DWORD WINAPI TextInputClickWorker(void* parameter) {
    auto request = static_cast<TextInputClickWorkerRequest*>(parameter);
    if (!request) {
        return 0;
    }
    HANDLE requestEvent = request->requestEvent;
    HMODULE workerModule = request->workerModule;
    delete request;

    bool uiAutomationInitializationAttempted = false;
    bool uninitializeCom = false;
    bool canUseUiAutomation = false;
    winrt::com_ptr<IUIAutomation> uiAutomation;
    winrt::com_ptr<IUIAutomationTreeWalker> rawViewWalker;

    auto initializeUiAutomation = [&]() {
        if (uiAutomationInitializationAttempted) {
            return;
        }
        uiAutomationInitializationAttempted = true;

        HRESULT coInitializeResult =
            CoInitializeEx(nullptr, COINIT_MULTITHREADED);
        uninitializeCom = SUCCEEDED(coInitializeResult);
        canUseUiAutomation = SUCCEEDED(coInitializeResult) ||
                             coInitializeResult == RPC_E_CHANGED_MODE;
        if (FAILED(coInitializeResult) &&
            coInitializeResult != RPC_E_CHANGED_MODE) {
            if (!g_uiAutomationUnavailableLogged.exchange(true)) {
                Wh_Log(L"COM initialization failed for text-field checks, error=0x%08X",
                       coInitializeResult);
            }
            return;
        }

        HRESULT automationResult = CoCreateInstance(
            __uuidof(CUIAutomation), nullptr, CLSCTX_INPROC_SERVER,
            IID_PPV_ARGS(uiAutomation.put()));
        if (FAILED(automationResult)) {
            if (!g_uiAutomationUnavailableLogged.exchange(true)) {
                Wh_Log(L"UI Automation unavailable, text-field trigger disabled");
            }
            canUseUiAutomation = false;
            return;
        }

        HRESULT walkerResult = uiAutomation->get_RawViewWalker(
            rawViewWalker.put());
        if (FAILED(walkerResult) || !rawViewWalker) {
            if (!g_uiAutomationUnavailableLogged.exchange(true)) {
                Wh_Log(L"UI Automation tree walker unavailable");
            }
            canUseUiAutomation = false;
        }
    };

    while (!g_unloading) {
        DWORD waitResult = WaitForSingleObject(requestEvent, INFINITE);
        if (waitResult != WAIT_OBJECT_0 || g_unloading) {
            break;
        }

        bool hasLayoutCheck = g_keyboardLayoutCheckPending.exchange(
            false, std::memory_order_acq_rel);
        bool hasClick =
            g_textInputClickPending.exchange(false, std::memory_order_acq_rel);
        if (!g_dynamicLanguageBarEnabled.load(std::memory_order_acquire)) {
            continue;
        }
        if (!hasClick && !hasLayoutCheck) {
            continue;
        }

        // Let the system apply a keyboard-layout hotkey and let clicked apps
        // expose their new focused UIA element.
        Sleep(80);

        if (hasLayoutCheck) {
            HWND snapshotWindow = g_keyboardLayoutSnapshotWindow.load(
                std::memory_order_acquire);
            DWORD snapshotThreadId = g_keyboardLayoutSnapshotThreadId.load(
                std::memory_order_acquire);
            HKL previousLayout =
                g_keyboardLayoutSnapshot.load(std::memory_order_acquire);
            HWND foregroundWindow = GetForegroundWindow();
            DWORD foregroundThreadId = foregroundWindow
                                           ? GetWindowThreadProcessId(
                                                 foregroundWindow, nullptr)
                                           : 0;
            HKL currentLayout = foregroundThreadId
                                    ? GetKeyboardLayout(foregroundThreadId)
                                    : nullptr;
            if (snapshotWindow && foregroundWindow == snapshotWindow &&
                snapshotThreadId == foregroundThreadId && previousLayout &&
                currentLayout && currentLayout != previousLayout &&
                !IsFullscreenForegroundApp() && !g_unloading &&
                g_dynamicLanguageBarEnabled.load(std::memory_order_acquire)) {
                UpdateKeyboardLayoutBaseline(snapshotWindow,
                                             snapshotThreadId, currentLayout);
                g_keyboardLayoutSelectionUntil.store(0,
                                                     std::memory_order_release);
                ShowKeyboardLayoutChangeIndicator();
            }
        }

        if (!hasClick) {
            continue;
        }

        POINT point{g_textInputClickX.load(std::memory_order_acquire),
                    g_textInputClickY.load(std::memory_order_acquire)};
        // A click in the system tray may have selected an input language. The
        // foreground monitor retains the prior window's baseline and confirms
        // a real layout change when focus returns.
        ObserveForegroundKeyboardLayout(true);
        // Skip fullscreen and tray clicks before contacting UI Automation.
        if (IsFullscreenForegroundApp() || IsTaskbarTrayAreaAtPoint(point)) {
            continue;
        }

        initializeUiAutomation();
        if (canUseUiAutomation &&
            IsEditableTextInputAtPoint(point, uiAutomation.get(),
                                       rawViewWalker.get()) &&
            !g_unloading &&
            g_dynamicLanguageBarEnabled.load(std::memory_order_acquire)) {
            ShowDynamicLanguageIndicatorsOnTaskbar();
        }
    }

    rawViewWalker = nullptr;
    uiAutomation = nullptr;
    if (uninitializeCom) {
        CoUninitialize();
    }
    ExitTextInputClickWorker(requestEvent, workerModule);
    return 0;
}

void StartTextInputClickWorker() {
    if (g_textInputClickWorkerRunning.exchange(true,
                                               std::memory_order_acq_rel)) {
        return;
    }

    HANDLE requestEvent = CreateEventW(nullptr, FALSE, FALSE, nullptr);
    if (!requestEvent) {
        g_textInputClickWorkerRunning.store(false, std::memory_order_release);
        Wh_Log(L"Failed to create text-field worker event, error=%u",
               GetLastError());
        return;
    }

    HMODULE workerModule = nullptr;
    if (!GetModuleHandleExW(
            GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS,
            reinterpret_cast<LPCWSTR>(&TextInputClickWorker),
            &workerModule)) {
        CloseHandle(requestEvent);
        g_textInputClickWorkerRunning.store(false, std::memory_order_release);
        Wh_Log(L"Failed to retain module for text-field worker, error=%u",
               GetLastError());
        return;
    }

    auto request = new (std::nothrow) TextInputClickWorkerRequest{
        requestEvent, workerModule};
    if (!request) {
        FreeLibrary(workerModule);
        CloseHandle(requestEvent);
        g_textInputClickWorkerRunning.store(false, std::memory_order_release);
        return;
    }

    SetTextInputWorkerRequestEvent(requestEvent);
    HANDLE worker = CreateThread(nullptr, 0, TextInputClickWorker, request, 0,
                                 nullptr);
    if (!worker) {
        DWORD error = GetLastError();
        SetTextInputWorkerRequestEvent(nullptr);
        FreeLibrary(workerModule);
        delete request;
        CloseHandle(requestEvent);
        g_textInputClickWorkerRunning.store(false, std::memory_order_release);
        Wh_Log(L"Failed to start text-field worker, error=%u", error);
        return;
    }

    HANDLE previous = g_textInputClickWorkerHandle.exchange(
        worker, std::memory_order_acq_rel);
    if (previous) {
        CloseHandle(previous);
    }
}

void QueueTextInputClickCheck(POINT point) {
    if (g_unloading ||
        !g_dynamicLanguageBarEnabled.load(std::memory_order_acquire)) {
        return;
    }

    g_textInputClickX.store(point.x, std::memory_order_relaxed);
    g_textInputClickY.store(point.y, std::memory_order_relaxed);
    if (!g_textInputClickPending.exchange(true, std::memory_order_acq_rel)) {
        SignalTextInputWorker();
    }
}

LRESULT CALLBACK HoverMessageWindowProc(HWND window,
                                        UINT message,
                                        WPARAM wParam,
                                        LPARAM lParam);
void CALLBACK HoverUpdateTimerProc(HWND window,
                                   UINT,
                                   UINT_PTR timerId,
                                   DWORD);
UINT GetKeyboardModifierMask(DWORD virtualKey);

void HandleForegroundWindowChanged() {
    HWND foregroundWindow = GetForegroundWindow();
    const bool fullscreen = IsFullscreenWindow(foregroundWindow);
    g_fullscreenMode.store(fullscreen, std::memory_order_release);
    g_cachedFullscreenForegroundWindow.store(
        fullscreen ? foregroundWindow : nullptr, std::memory_order_release);

    HWND messageWindow =
        g_hoverMessageWindow.load(std::memory_order_acquire);
    // Reassert the registration on every foreground change outside fullscreen.
    // Windows can drop a process' Raw Input target after resume or device
    // topology changes while our cached registration flags remain true.
    UpdateRawInputRegistration(messageWindow, !fullscreen);

    const bool fullscreenTransition = g_fullscreenUiState != fullscreen;
    g_fullscreenUiState = fullscreen;
    if (fullscreen) {
        g_languagePanelInteractionUntil.store(0, std::memory_order_release);
        g_keyboardLayoutSelectionUntil.store(0, std::memory_order_release);
        g_pressedKeyboardModifiers = 0;
        g_keyboardLayoutSwitchChordArmed = false;
        g_keyboardLayoutCheckPending.store(false, std::memory_order_release);
        g_hoverUpdatePending.store(false, std::memory_order_release);
        if (messageWindow && g_hoverUpdateTimerId) {
            KillTimer(messageWindow, g_hoverUpdateTimerId);
            g_hoverUpdateTimerId = 0;
        }
    } else {
        if (!g_dynamicLanguageBarEnabled.load(std::memory_order_acquire)) {
            g_pressedKeyboardModifiers = 0;
            g_keyboardLayoutSwitchChordArmed = false;
            g_keyboardLayoutCheckPending.store(false,
                                               std::memory_order_release);
            g_keyboardLayoutSelectionUntil.store(0,
                                                 std::memory_order_release);
        }
        ObserveForegroundKeyboardLayout(true);
    }

    if (fullscreenTransition) {
        if (HWND taskbarWindow = FindCurrentProcessTaskbarWnd()) {
            RunFromWindowThread(
                taskbarWindow,
                [](void* parameter) {
                    if (parameter) {
                        RestoreDynamicLanguageStates();
                    }
                    UpdateBehaviorTimerSchedule();
                },
                fullscreen ? reinterpret_cast<void*>(1) : nullptr);
        }
    }
}

bool CreateHoverMessageWindow() {
    if (g_hoverMessageWindow.load(std::memory_order_acquire)) {
        return true;
    }

    HMODULE module = nullptr;
    if (!GetModuleHandleExW(
            GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS |
                GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
            reinterpret_cast<LPCWSTR>(&HoverMessageWindowProc), &module)) {
        Wh_Log(L"Failed to get module for hover message window, error=%u",
               GetLastError());
        return false;
    }

    WNDCLASSEXW windowClass{sizeof(windowClass)};
    windowClass.lpfnWndProc = HoverMessageWindowProc;
    windowClass.hInstance = module;
    windowClass.lpszClassName = kHoverMessageWindowClassName;
    if (!RegisterClassExW(&windowClass) &&
        GetLastError() != ERROR_CLASS_ALREADY_EXISTS) {
        Wh_Log(L"Failed to register hover message window class, error=%u",
               GetLastError());
        return false;
    }

    HWND window = CreateWindowExW(0, kHoverMessageWindowClassName, L"", 0,
                                  0, 0, 0, 0, HWND_MESSAGE, nullptr, module,
                                  nullptr);
    if (!window) {
        Wh_Log(L"Failed to create hover message window, error=%u",
               GetLastError());
        UnregisterClassW(kHoverMessageWindowClassName, module);
        return false;
    }

    g_hoverUiThreadId.store(GetCurrentThreadId(), std::memory_order_release);
    g_hoverMessageWindow.store(window, std::memory_order_release);
    HandleForegroundWindowChanged();
    return true;
}

void DestroyHoverMessageWindow() {
    HWND window = g_hoverMessageWindow.exchange(nullptr,
                                                std::memory_order_acq_rel);
    if (window) {
        UpdateRawInputRegistration(window);
        if (g_hoverUpdateTimerId) {
            KillTimer(window, g_hoverUpdateTimerId);
            g_hoverUpdateTimerId = 0;
        }
        DestroyWindow(window);

        HMODULE module = nullptr;
        if (GetModuleHandleExW(
                GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS |
                    GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
                reinterpret_cast<LPCWSTR>(&HoverMessageWindowProc), &module)) {
            UnregisterClassW(kHoverMessageWindowClassName, module);
        }
    }
}

LRESULT CALLBACK HoverMessageWindowProc(HWND window,
                                        UINT message,
                                        WPARAM wParam,
                                        LPARAM lParam) {
    if (message == WM_INPUT) {
        HandleRawInput(window, reinterpret_cast<HRAWINPUT>(lParam));
        return DefWindowProcW(window, message, wParam, lParam);
    }

    if (message == kForegroundWindowChangedMessage) {
        HandleForegroundWindowChanged();
        return 0;
    }
    if (message == kHoverRequestMessage) {
        if (g_unloading ||
            !g_hoverRevealEnabled.load(std::memory_order_acquire)) {
            g_hoverUpdatePending.store(false, std::memory_order_release);
            return 0;
        }
        if (g_hoverUpdatePending.load(std::memory_order_acquire) &&
            !g_hoverUpdateTimerId) {
            g_hoverUpdateTimerId = SetTimer(
                window, kHoverUpdateTimerId, 33, HoverUpdateTimerProc);
            if (!g_hoverUpdateTimerId) {
                Wh_Log(L"Failed to start tray hover timer, error=%u",
                       GetLastError());
                g_hoverUpdatePending.store(false,
                                           std::memory_order_release);
            }
        }
        return 0;
    }

    if (message == kHoverShutdownMessage) {
        UpdateRawInputRegistration(window);
        if (g_hoverUpdateTimerId) {
            KillTimer(window, g_hoverUpdateTimerId);
            g_hoverUpdateTimerId = 0;
        }
        DestroyWindow(window);
        g_hoverMessageWindow.store(nullptr, std::memory_order_release);
        HMODULE module = nullptr;
        if (GetModuleHandleExW(
                GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS |
                    GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
                reinterpret_cast<LPCWSTR>(&HoverMessageWindowProc), &module)) {
            UnregisterClassW(kHoverMessageWindowClassName, module);
        }
        return 0;
    }

    return DefWindowProcW(window, message, wParam, lParam);
}

void CALLBACK HoverUpdateTimerProc(HWND window,
                                   UINT,
                                   UINT_PTR timerId,
                                   DWORD) {
    if (g_unloading ||
        !g_hoverRevealEnabled.load(std::memory_order_acquire)) {
        KillTimer(window, timerId);
        g_hoverUpdateTimerId = 0;
        g_hoverUpdatePending.store(false, std::memory_order_release);
        return;
    }

    if (g_hoverUpdatePending.exchange(false, std::memory_order_acq_rel)) {
        POINT point{};
        if (GetCursorPos(&point)) {
            try {
                UpdateTrayHoverAtScreenPoint(point);
            } catch (...) {
                Wh_Log(L"Failed to update tray hover state");
            }
        } else {
            // Keep the live timer for one more retry if the cursor query fails.
            g_hoverUpdatePending.store(true, std::memory_order_release);
        }
    }

    // Composition animations continue on the compositor. This short-lived
    // timer coalesces Raw Input mouse movement and stops when input settles.
    if (!g_hoverUpdatePending.load(std::memory_order_acquire)) {
        KillTimer(window, timerId);
        g_hoverUpdateTimerId = 0;
    }
}

bool CaptureKeyboardLayoutSnapshot() {
    HWND foregroundWindow = GetForegroundWindow();
    DWORD threadId = foregroundWindow
                         ? GetWindowThreadProcessId(foregroundWindow, nullptr)
                         : 0;
    HKL keyboardLayout = threadId ? GetKeyboardLayout(threadId) : nullptr;
    if (!foregroundWindow || !threadId || !keyboardLayout) {
        return false;
    }

    g_keyboardLayoutSnapshotWindow.store(foregroundWindow,
                                         std::memory_order_relaxed);
    g_keyboardLayoutSnapshotThreadId.store(threadId,
                                           std::memory_order_relaxed);
    g_keyboardLayoutSnapshot.store(keyboardLayout, std::memory_order_release);
    return true;
}

bool UpdateKeyboardLayoutBaseline(HWND window, DWORD threadId, HKL layout) {
    if (!window || !threadId || !layout) {
        return false;
    }

    const ULONGLONG now = GetTickCount64();
    bool changed = false;
    AcquireSRWLockExclusive(&g_keyboardLayoutBaselinesLock);

    KeyboardLayoutBaseline* slot = nullptr;
    KeyboardLayoutBaseline* empty = nullptr;
    KeyboardLayoutBaseline* oldest = &g_keyboardLayoutBaselines[0];
    for (auto& baseline : g_keyboardLayoutBaselines) {
        if (baseline.window == window && baseline.threadId == threadId) {
            slot = &baseline;
            break;
        }
        if (!baseline.window && !empty) {
            empty = &baseline;
        }
        if (baseline.lastSeen < oldest->lastSeen) {
            oldest = &baseline;
        }
    }

    if (!slot) {
        slot = empty ? empty : oldest;
    } else if (slot->window == window && slot->threadId == threadId) {
        changed = slot->keyboardLayout != layout;
    }

    *slot = {window, threadId, layout, now};
    ReleaseSRWLockExclusive(&g_keyboardLayoutBaselinesLock);
    return changed;
}

bool ObserveForegroundKeyboardLayout(bool allowPanelSelection) {
    HWND foregroundWindow = GetForegroundWindow();
    g_trackedForegroundWindow.store(foregroundWindow,
                                    std::memory_order_release);
    DWORD threadId = foregroundWindow
                         ? GetWindowThreadProcessId(foregroundWindow, nullptr)
                         : 0;
    HKL layout = threadId ? GetKeyboardLayout(threadId) : nullptr;
    bool changed = UpdateKeyboardLayoutBaseline(foregroundWindow, threadId,
                                                layout);
    if (!changed || !allowPanelSelection || g_fullscreenMode.load(
                                                    std::memory_order_acquire) ||
        !g_dynamicLanguageBarEnabled.load(std::memory_order_acquire)) {
        return false;
    }

    ULONGLONG interactionUntil =
        g_languagePanelInteractionUntil.load(std::memory_order_acquire);
    ULONGLONG selectionUntil =
        g_keyboardLayoutSelectionUntil.load(std::memory_order_acquire);
    ULONGLONG now = GetTickCount64();
    const bool panelInteractionPending =
        interactionUntil && now <= interactionUntil;
    const bool keyboardSelectionPending =
        selectionUntil && now <= selectionUntil;
    if (!panelInteractionPending && !keyboardSelectionPending) {
        return false;
    }

    g_languagePanelInteractionUntil.store(0, std::memory_order_release);
    g_keyboardLayoutSelectionUntil.store(0, std::memory_order_release);
    ShowKeyboardLayoutChangeIndicator();
    return true;
}

bool ObserveForegroundKeyboardLayoutOnUserInput() {
    if (!g_dynamicLanguageBarEnabled.load(std::memory_order_acquire) ||
        g_fullscreenMode.load(std::memory_order_acquire)) {
        return false;
    }

    HWND foregroundWindow = GetForegroundWindow();
    if (!foregroundWindow ||
        foregroundWindow !=
            g_trackedForegroundWindow.load(std::memory_order_acquire)) {
        return false;
    }

    DWORD threadId = GetWindowThreadProcessId(foregroundWindow, nullptr);
    HKL layout = threadId ? GetKeyboardLayout(threadId) : nullptr;
    if (!UpdateKeyboardLayoutBaseline(foregroundWindow, threadId, layout)) {
        return false;
    }

    g_keyboardLayoutSelectionUntil.store(0, std::memory_order_release);
    g_languagePanelInteractionUntil.store(0, std::memory_order_release);
    ShowKeyboardLayoutChangeIndicator();
    return true;
}

void ShowKeyboardLayoutChangeIndicator() {
    if (g_unloading ||
        !g_dynamicLanguageBarEnabled.load(std::memory_order_acquire) ||
        g_fullscreenMode.load(std::memory_order_acquire)) {
        return;
    }

    const ULONGLONG now = GetTickCount64();
    ULONGLONG lastShown = g_lastLayoutChangeIndicatorAt.load(
        std::memory_order_acquire);
    while (now - lastShown >= 300 || !lastShown) {
        if (g_lastLayoutChangeIndicatorAt.compare_exchange_weak(
                lastShown, now, std::memory_order_acq_rel)) {
            ShowDynamicLanguageIndicatorsOnTaskbar();
            return;
        }
    }
}

void UpdateRawInputRegistration(HWND window, bool forceRefresh) {
    const bool shouldRegisterMouse =
        window && !g_unloading &&
        g_inputMonitorNeeded.load(std::memory_order_acquire) &&
        g_foregroundMonitorAvailable.load(std::memory_order_acquire) &&
        !g_fullscreenMode.load(std::memory_order_acquire);
    const bool shouldRegisterKeyboard =
        shouldRegisterMouse &&
        g_dynamicLanguageBarEnabled.load(std::memory_order_acquire);

    AcquireSRWLockExclusive(&g_rawInputRegistrationLock);
    const bool mouseRegistered =
        g_rawInputRegistered.load(std::memory_order_acquire);
    const bool keyboardRegistered =
        g_rawKeyboardRegistered.load(std::memory_order_acquire);
    if (!forceRefresh && shouldRegisterMouse == mouseRegistered &&
        shouldRegisterKeyboard == keyboardRegistered) {
        ReleaseSRWLockExclusive(&g_rawInputRegistrationLock);
        return;
    }

    RAWINPUTDEVICE devices[2]{};
    // Raw Input allows one target window per device class in this process.
    // Registration is limited to this mod's active feature lifetime.
    devices[0].usUsagePage = 0x01;
    devices[0].usUsage = 0x02;  // Generic Desktop / Mouse.
    devices[1].usUsagePage = 0x01;
    devices[1].usUsage = 0x06;  // Generic Desktop / Keyboard.

    if (shouldRegisterMouse) {
        devices[0].dwFlags = RIDEV_INPUTSINK;
        devices[0].hwndTarget = window;
    } else {
        // RIDEV_REMOVE requires a null target window.
        devices[0].dwFlags = RIDEV_REMOVE;
    }
    if (shouldRegisterKeyboard) {
        devices[1].dwFlags = RIDEV_INPUTSINK;
        devices[1].hwndTarget = window;
    } else {
        devices[1].dwFlags = RIDEV_REMOVE;
    }

    if (!RegisterRawInputDevices(devices, ARRAYSIZE(devices),
                                 sizeof(RAWINPUTDEVICE))) {
        Wh_Log(L"Failed to %s raw input devices, error=%u",
               (shouldRegisterMouse || shouldRegisterKeyboard) ? L"register"
                                                               : L"remove",
               GetLastError());
        ReleaseSRWLockExclusive(&g_rawInputRegistrationLock);
        return;
    }

    g_rawInputRegistered.store(shouldRegisterMouse,
                               std::memory_order_release);
    g_rawKeyboardRegistered.store(shouldRegisterKeyboard,
                                  std::memory_order_release);
    ReleaseSRWLockExclusive(&g_rawInputRegistrationLock);
}

void HandleRawInput(HWND window, HRAWINPUT rawInputHandle) {
    if (!g_rawInputRegistered.load(std::memory_order_acquire) || g_unloading ||
        g_fullscreenMode.load(std::memory_order_acquire)) {
        return;
    }

    RAWINPUT rawInput{};
    UINT dataSize = sizeof(rawInput);
    UINT result = GetRawInputData(rawInputHandle, RID_INPUT, &rawInput,
                                  &dataSize, sizeof(RAWINPUTHEADER));
    if (result == static_cast<UINT>(-1) || result > sizeof(rawInput)) {
        return;
    }

    if (rawInput.header.dwType == RIM_TYPEMOUSE) {
        const USHORT buttonFlags = rawInput.data.mouse.usButtonFlags;
        if ((buttonFlags & RI_MOUSE_LEFT_BUTTON_DOWN) &&
            g_dynamicLanguageBarEnabled.load(std::memory_order_acquire)) {
            POINT point{};
            if (GetCursorPos(&point)) {
                if (IsTaskbarTrayAreaAtPoint(point)) {
                    g_languagePanelInteractionUntil.store(
                        GetTickCount64() + 5000, std::memory_order_release);
                }
                const ULONGLONG selectionUntil =
                    g_keyboardLayoutSelectionUntil.load(
                        std::memory_order_acquire);
                if (selectionUntil && GetTickCount64() <= selectionUntil) {
                    g_keyboardLayoutCheckPending.store(
                        true, std::memory_order_release);
                    SignalTextInputWorker();
                }
                QueueTextInputClickCheck(point);
            }
        }

        const bool mouseMoved =
            (rawInput.data.mouse.usFlags & MOUSE_MOVE_ABSOLUTE) ||
            rawInput.data.mouse.lLastX || rawInput.data.mouse.lLastY;
        if (g_hoverRevealEnabled.load(std::memory_order_acquire) && mouseMoved &&
            !g_hoverUpdatePending.exchange(true, std::memory_order_acq_rel)) {
            if (!PostMessageW(window, kHoverRequestMessage, 0, 0)) {
                g_hoverUpdatePending.store(false, std::memory_order_release);
            }
        }
        return;
    }

    if (rawInput.header.dwType != RIM_TYPEKEYBOARD ||
        !g_rawKeyboardRegistered.load(std::memory_order_acquire) ||
        !g_dynamicLanguageBarEnabled.load(std::memory_order_acquire)) {
        return;
    }

    const RAWKEYBOARD& keyboard = rawInput.data.keyboard;
    if (keyboard.VKey == 0xFF) {
        return;
    }

    const bool keyUp = (keyboard.Flags & RI_KEY_BREAK) != 0;
    const UINT modifierMask = GetKeyboardModifierMask(keyboard.VKey);
    if (!keyUp) {
        g_pressedKeyboardModifiers |= modifierMask;
        const bool altShift =
            (g_pressedKeyboardModifiers &
             (kKeyboardModifierAlt | kKeyboardModifierShift)) ==
            (kKeyboardModifierAlt | kKeyboardModifierShift);
        const bool ctrlShift =
            (g_pressedKeyboardModifiers &
             (kKeyboardModifierCtrl | kKeyboardModifierShift)) ==
            (kKeyboardModifierCtrl | kKeyboardModifierShift);
        const bool winSpace =
            keyboard.VKey == VK_SPACE &&
            (g_pressedKeyboardModifiers & kKeyboardModifierWin);
        if (!g_keyboardLayoutSwitchChordArmed &&
            (altShift || ctrlShift || winSpace)) {
            g_keyboardLayoutSwitchChordArmed = CaptureKeyboardLayoutSnapshot();
        }
    } else {
        const bool layoutHotkeyKeyReleased =
            modifierMask == kKeyboardModifierShift ||
            modifierMask == kKeyboardModifierAlt ||
            modifierMask == kKeyboardModifierCtrl ||
            keyboard.VKey == VK_SPACE;
        if (g_keyboardLayoutSwitchChordArmed && layoutHotkeyKeyReleased) {
            if (keyboard.VKey == VK_SPACE &&
                (g_pressedKeyboardModifiers & kKeyboardModifierWin)) {
                g_keyboardLayoutSelectionUntil.store(
                    GetTickCount64() + 5000, std::memory_order_release);
            }
            g_keyboardLayoutCheckPending.store(true, std::memory_order_release);
            SignalTextInputWorker();
            g_keyboardLayoutSwitchChordArmed = false;
        } else {
            const ULONGLONG selectionUntil =
                g_keyboardLayoutSelectionUntil.load(
                    std::memory_order_acquire);
            const bool selectionNavigationKey =
                keyboard.VKey == VK_RETURN || keyboard.VKey == VK_TAB ||
                (keyboard.VKey >= VK_LEFT && keyboard.VKey <= VK_DOWN);
            if (selectionUntil && GetTickCount64() <= selectionUntil &&
                selectionNavigationKey) {
                g_keyboardLayoutCheckPending.store(
                    true, std::memory_order_release);
                SignalTextInputWorker();
            }
        }
        g_pressedKeyboardModifiers &= ~modifierMask;
        ObserveForegroundKeyboardLayoutOnUserInput();
    }
}

UINT GetKeyboardModifierMask(DWORD virtualKey) {
    switch (virtualKey) {
        case VK_SHIFT:
        case VK_LSHIFT:
        case VK_RSHIFT:
            return kKeyboardModifierShift;
        case VK_MENU:
        case VK_LMENU:
        case VK_RMENU:
            return kKeyboardModifierAlt;
        case VK_CONTROL:
        case VK_LCONTROL:
        case VK_RCONTROL:
            return kKeyboardModifierCtrl;
        case VK_LWIN:
        case VK_RWIN:
            return kKeyboardModifierWin;
    }
    return 0;
}

void CALLBACK ForegroundWindowEventProc(HWINEVENTHOOK,
                                        DWORD event,
                                        HWND,
                                        LONG,
                                        LONG,
                                        DWORD,
                                        DWORD) {
    if (event != EVENT_SYSTEM_FOREGROUND || g_unloading) {
        return;
    }

    HWND foregroundWindow = GetForegroundWindow();
    const bool fullscreen = IsFullscreenWindow(foregroundWindow);
    g_fullscreenMode.store(fullscreen, std::memory_order_release);
    g_cachedFullscreenForegroundWindow.store(
        fullscreen ? foregroundWindow : nullptr, std::memory_order_release);
    if (fullscreen) {
        g_languagePanelInteractionUntil.store(0, std::memory_order_release);
        UpdateRawInputRegistration(
            g_hoverMessageWindow.load(std::memory_order_acquire));
    }

    if (HWND window = g_hoverMessageWindow.load(std::memory_order_acquire)) {
        PostMessageW(window, kForegroundWindowChangedMessage, 0, 0);
    }
}

struct ForegroundMonitorThreadRequest {
    HMODULE workerModule;
};

DWORD WINAPI ForegroundMonitorThreadProc(void* parameter) {
    auto request = static_cast<ForegroundMonitorThreadRequest*>(parameter);
    if (!request) {
        return 0;
    }
    HMODULE workerModule = request->workerModule;
    delete request;

    MSG message{};
    PeekMessageW(&message, nullptr, WM_USER, WM_USER, PM_NOREMOVE);
    g_foregroundMonitorThreadId.store(GetCurrentThreadId(), std::memory_order_release);

    HWINEVENTHOOK foregroundHook = nullptr;
    auto updateHook = [&]() {
        const bool shouldInstall =
            !g_unloading && g_inputMonitorNeeded.load(std::memory_order_acquire);
        if (shouldInstall && !foregroundHook) {
            // OUTOFCONTEXT keeps the callback in Explorer; no DLL is injected
            // into the application whose foreground window changed.
            foregroundHook = SetWinEventHook(
                EVENT_SYSTEM_FOREGROUND, EVENT_SYSTEM_FOREGROUND, nullptr,
                ForegroundWindowEventProc, 0, 0, WINEVENT_OUTOFCONTEXT);
            g_foregroundMonitorAvailable.store(foregroundHook != nullptr,
                                               std::memory_order_release);
            if (!foregroundHook) {
                Wh_Log(L"Failed to install foreground WinEvent hook, error=%u",
                       GetLastError());
            } else if (HWND window = g_hoverMessageWindow.load(
                           std::memory_order_acquire)) {
                PostMessageW(window, kForegroundWindowChangedMessage, 0, 0);
            }
        } else if (!shouldInstall && foregroundHook) {
            UnhookWinEvent(foregroundHook);
            foregroundHook = nullptr;
            g_foregroundMonitorAvailable.store(false,
                                               std::memory_order_release);
        }
    };

    updateHook();
    while (!g_unloading) {
        BOOL result = GetMessageW(&message, nullptr, 0, 0);
        if (result <= 0) {
            break;
        }
        if (message.message == kForegroundMonitorUpdateMessage) {
            updateHook();
            continue;
        }
        TranslateMessage(&message);
        DispatchMessageW(&message);
    }

    if (foregroundHook) {
        UnhookWinEvent(foregroundHook);
    }
    g_foregroundMonitorAvailable.store(false, std::memory_order_release);
    g_foregroundMonitorThreadId.store(0, std::memory_order_release);
    g_foregroundMonitorThreadRunning.store(false, std::memory_order_release);
    FreeLibraryAndExitThread(workerModule, 0);
    return 0;
}

void StartForegroundMonitorThread() {
    if (g_foregroundMonitorThreadRunning.exchange(true, std::memory_order_acq_rel)) {
        return;
    }

    HMODULE workerModule = nullptr;
    if (!GetModuleHandleExW(
            GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS,
            reinterpret_cast<LPCWSTR>(&ForegroundWindowEventProc),
            &workerModule)) {
        g_foregroundMonitorThreadRunning.store(false, std::memory_order_release);
        Wh_Log(L"Failed to retain module for foreground monitor, error=%u",
               GetLastError());
        return;
    }

    auto request =
        new (std::nothrow) ForegroundMonitorThreadRequest{workerModule};
    if (!request) {
        FreeLibrary(workerModule);
        g_foregroundMonitorThreadRunning.store(false, std::memory_order_release);
        return;
    }

    HANDLE worker = CreateThread(nullptr, 0, ForegroundMonitorThreadProc,
                                 request, 0, nullptr);
    if (!worker) {
        DWORD error = GetLastError();
        FreeLibrary(workerModule);
        delete request;
        g_foregroundMonitorThreadRunning.store(false, std::memory_order_release);
        Wh_Log(L"Failed to start foreground monitor, error=%u", error);
        return;
    }
    HANDLE previous =
        g_foregroundMonitorThreadHandle.exchange(worker, std::memory_order_acq_rel);
    if (previous) {
        CloseHandle(previous);
    }
}
void CALLBACK BehaviorTimerProc(HWND, UINT, UINT_PTR, DWORD);

void UpdateBehaviorTimerSchedule() {
    const ULONGLONG now = GetTickCount64();
    const bool indicatorActive = !g_unloading && g_settings.dynamicLanguageBar &&
        std::any_of(g_dynamicLanguageStates.begin(),
                    g_dynamicLanguageStates.end(),
                    [](const DynamicLanguageState& state) {
                        return state.shown;
                    });

    ULONGLONG nextDeadline = 0;
    if (indicatorActive) {
        for (const auto& state : g_dynamicLanguageStates) {
            if (!state.shown) {
                continue;
            }

            ULONGLONG deadline = state.fadingOut
                                     ? state.collapseAt
                                     : g_languageIndicatorHideAt;
            if (deadline && (!nextDeadline || deadline < nextDeadline)) {
                nextDeadline = deadline;
            }
        }
    }

    if (!nextDeadline) {
        if (g_behaviorTimerId) {
            KillTimer(nullptr, g_behaviorTimerId);
            g_behaviorTimerId = 0;
        }
        g_behaviorTimerDeadline = 0;
        return;
    }

    // Keep an absolute deadline, not just a repeating interval. Every timer
    // is one-shot and is recreated when a show event moves the deadline.
    if (g_behaviorTimerId && g_behaviorTimerDeadline == nextDeadline) {
        return;
    }
    if (g_behaviorTimerId) {
        KillTimer(nullptr, g_behaviorTimerId);
        g_behaviorTimerId = 0;
    }

    ULONGLONG delay = nextDeadline > now ? nextDeadline - now : 1;
    UINT interval = static_cast<UINT>(
        std::clamp<ULONGLONG>(delay, 1, MAXDWORD));

    g_behaviorTimerId = SetTimer(nullptr, 0, interval, BehaviorTimerProc);
    if (!g_behaviorTimerId) {
        Wh_Log(L"Failed to start behavior timer, error=%u", GetLastError());
        g_behaviorTimerDeadline = 0;

        // If Windows refuses the timer, fail closed: hide the indicator now
        // rather than leave a taskbar element stuck on screen indefinitely.
        const ULONGLONG failureTime = GetTickCount64();
        g_languageIndicatorHideAt = failureTime;
        for (auto& state : g_dynamicLanguageStates) {
            if (state.shown) {
                state.fadingOut = true;
                state.collapseAt = failureTime;
            }
        }
        UpdateDynamicLanguageIndicators(failureTime);
        return;
    }
    g_behaviorTimerDeadline = nextDeadline;
}

void CALLBACK BehaviorTimerProc(HWND, UINT, UINT_PTR timerId, DWORD) {
    if (!timerId || timerId != g_behaviorTimerId) {
        return;
    }

    // SetTimer with a null window is periodic unless killed. Kill it before
    // processing so each callback represents exactly one scheduled deadline.
    KillTimer(nullptr, timerId);
    g_behaviorTimerId = 0;
    g_behaviorTimerDeadline = 0;

    const ULONGLONG now = GetTickCount64();
    UpdateDynamicLanguageIndicators(now);
    UpdateBehaviorTimerSchedule();
}

void UpdateBehaviorHooks() {
    bool hoverEnabled = !g_unloading && g_settings.hoverReveal;
    g_hoverRevealEnabled.store(hoverEnabled, std::memory_order_release);

    if (g_unloading) {
        g_dynamicLanguageBarEnabled.store(false, std::memory_order_release);
        g_textInputClickPending.store(false, std::memory_order_release);
        g_keyboardLayoutCheckPending.store(false, std::memory_order_release);
        g_languagePanelInteractionUntil.store(0, std::memory_order_release);
        g_keyboardLayoutSelectionUntil.store(0, std::memory_order_release);
        g_fullscreenMode.store(false, std::memory_order_release);
        g_cachedFullscreenForegroundWindow.store(nullptr,
                                                  std::memory_order_release);
        SignalTextInputWorker();
    } else if (g_settings.dynamicLanguageBar) {
        g_dynamicLanguageBarEnabled.store(true, std::memory_order_release);
        RefreshTaskbarWindowRectCache(true);
        StartTextInputClickWorker();
        SignalTextInputWorker();
    } else {
        g_dynamicLanguageBarEnabled.store(false, std::memory_order_release);
        g_textInputClickPending.store(false, std::memory_order_release);
        g_keyboardLayoutCheckPending.store(false, std::memory_order_release);
        g_languagePanelInteractionUntil.store(0, std::memory_order_release);
        g_keyboardLayoutSelectionUntil.store(0, std::memory_order_release);
        SignalTextInputWorker();
    }

    if (!hoverEnabled) {
        g_hoverUpdatePending.store(false, std::memory_order_release);
    }

    bool needInputMonitor = !g_unloading &&
                            (g_settings.hoverReveal ||
                             g_settings.dynamicLanguageBar);
    g_inputMonitorNeeded.store(needInputMonitor, std::memory_order_release);
    if (needInputMonitor) {
        StartForegroundMonitorThread();
        if (g_foregroundMonitorThreadRunning.load(std::memory_order_acquire)) {
            DWORD threadId =
                g_foregroundMonitorThreadId.load(std::memory_order_acquire);
            if (threadId) {
                PostThreadMessageW(threadId,
                                   kForegroundMonitorUpdateMessage, 0, 0);
            }
        }
    } else {
        g_hoverUpdatePending.store(false, std::memory_order_release);
        if (g_foregroundMonitorThreadRunning.load(std::memory_order_acquire)) {
            DWORD threadId =
                g_foregroundMonitorThreadId.load(std::memory_order_acquire);
            if (threadId) {
                PostThreadMessageW(
                    threadId,
                    g_unloading ? WM_QUIT : kForegroundMonitorUpdateMessage,
                    0, 0);
            }
        }
    }

    bool needHoverMessageWindow =
        hoverEnabled &&
        g_hoverRevealEnabled.load(std::memory_order_acquire);
    bool needLanguageWindow =
        !g_unloading &&
        g_dynamicLanguageBarEnabled.load(std::memory_order_acquire);

    if (needHoverMessageWindow || needLanguageWindow) {
        if (!CreateHoverMessageWindow() && needHoverMessageWindow) {
            g_hoverRevealEnabled.store(false, std::memory_order_release);
        }
    } else {
        DestroyHoverMessageWindow();
        g_hoverUpdatePending.store(false, std::memory_order_release);
    }

    if (HWND window =
            g_hoverMessageWindow.load(std::memory_order_acquire)) {
        PostMessageW(window, kForegroundWindowChangedMessage, 0, 0);
    }

    UpdateBehaviorTimerSchedule();
}

void LoadSettings() {
    g_settings.hideVolumeIcon = Wh_GetIntSetting(L"hideVolumeIcon");
    g_settings.hideNetworkIcon = Wh_GetIntSetting(L"hideNetworkIcon");
    g_settings.hideBatteryIcon = Wh_GetIntSetting(L"hideBatteryIcon");
    g_settings.pinBatteryIcon = Wh_GetIntSetting(L"pinBatteryIcon");
    g_settings.grayscaleBatteryIcon = Wh_GetIntSetting(L"grayscaleBatteryIcon");
    g_settings.hideMicrophoneIcon = Wh_GetIntSetting(L"hideMicrophoneIcon");
    g_settings.hideGeolocationIcon = Wh_GetIntSetting(L"hideGeolocationIcon");
    g_settings.hideStudioEffectsIcon =
        Wh_GetIntSetting(L"hideStudioEffectsIcon");
    g_settings.hideRecallIcon = Wh_GetIntSetting(L"hideRecallIcon");
    g_settings.hideLanguageBar = Wh_GetIntSetting(L"hideLanguageBar");
    g_settings.hideLanguageSupplementaryIcons =
        Wh_GetIntSetting(L"hideLanguageSupplementaryIcons");

    PCWSTR hideBellIcon = Wh_GetStringSetting(L"hideBellIcon");
    g_settings.hideBellIcon = HideBellIcon::never;
    if (wcscmp(hideBellIcon, L"whenInactive") == 0) {
        g_settings.hideBellIcon = HideBellIcon::whenInactive;
    } else if (wcscmp(hideBellIcon, L"whenInactiveAndNoDnd") == 0) {
        g_settings.hideBellIcon = HideBellIcon::whenInactiveAndNoDnd;
    } else if (wcscmp(hideBellIcon, L"always") == 0) {
        g_settings.hideBellIcon = HideBellIcon::always;
    }
    Wh_FreeStringSetting(hideBellIcon);

    g_settings.showDesktopButtonWidth =
        std::clamp(Wh_GetIntSetting(L"showDesktopButtonWidth"), 0, 800);
    g_settings.chevronSpacing =
        std::clamp(Wh_GetIntSetting(L"chevronSpacing"), 0, 64);
    g_settings.trayAreaOffset =
        std::clamp(Wh_GetIntSetting(L"trayAreaOffset"), 0, 256);

    g_settings.dynamicLanguageBar =
        Wh_GetIntSetting(L"dynamicLanguageBar");
    g_settings.languageAnimationSpeedPercent =
        std::clamp(Wh_GetIntSetting(L"languageAnimationSpeedPercent"), 5,
                   500);
    g_settings.hoverReveal = Wh_GetIntSetting(L"hoverReveal");
    g_settings.hoverRadiusPercent =
        std::max(Wh_GetIntSetting(L"hoverRadiusPercent"), 0);
    g_settings.hoverSpeedPercent =
        std::clamp(Wh_GetIntSetting(L"hoverSpeedPercent"), 5, 500);

    PCWSTR hoverAnimationMode = Wh_GetStringSetting(L"hoverAnimationMode");
    g_settings.hoverAnimationMode = HoverAnimationMode::together;
    if (hoverAnimationMode &&
        wcscmp(hoverAnimationMode, L"sequential") == 0) {
        g_settings.hoverAnimationMode = HoverAnimationMode::sequential;
    }
    Wh_FreeStringSetting(hoverAnimationMode);

    PCWSTR clockDisplayMode = Wh_GetStringSetting(L"clockDisplayMode");
    g_settings.clockDisplayMode = ClockDisplayMode::all;
    if (clockDisplayMode) {
        if (wcscmp(clockDisplayMode, L"none") == 0) {
            g_settings.clockDisplayMode = ClockDisplayMode::none;
        } else if (wcscmp(clockDisplayMode, L"primary") == 0) {
            g_settings.clockDisplayMode = ClockDisplayMode::primary;
        } else if (wcscmp(clockDisplayMode, L"secondary") == 0) {
            g_settings.clockDisplayMode = ClockDisplayMode::secondary;
        } else if (wcscmp(clockDisplayMode, L"all") == 0) {
            g_settings.clockDisplayMode = ClockDisplayMode::all;
        }
    }
    Wh_FreeStringSetting(clockDisplayMode);
}

void ApplySettings();
void ApplyCurrentSettingsOnTaskbarThread(HWND taskbarWnd);

struct StartupApplyWorkerRequest {
    HMODULE module;
};

DWORD WINAPI StartupApplyWorkerProc(void* parameter) {
    auto request = static_cast<StartupApplyWorkerRequest*>(parameter);
    if (!request) {
        return 0;
    }

    HMODULE workerModule = request->module;
    delete request;

    // Wait for Explorer to create its taskbar window, then apply the already
    // loaded Windhawk settings once on the taskbar thread. Do not reload or
    // reset the settings while waiting.
    for (int attempt = 0; attempt < 40 && !g_unloading; attempt++) {
        if (HWND taskbarWnd = FindCurrentProcessTaskbarWnd()) {
            if (RunFromWindowThread(
                    taskbarWnd,
                    [](void* parameter) {
                        if (!g_unloading) {
                            ApplyCurrentSettingsOnTaskbarThread(
                                static_cast<HWND>(parameter));
                        }
                    },
                    taskbarWnd)) {
                break;
            }
        }

        Sleep(250);
    }

    g_startupApplyWorkerRunning = false;
    FreeLibraryAndExitThread(workerModule, 0);
    return 0;
}

void StartStartupApplyWorker() {
    if (g_unloading || g_startupApplyWorkerRunning.exchange(true)) {
        return;
    }

    auto request = new (std::nothrow) StartupApplyWorkerRequest{};
    if (!request) {
        g_startupApplyWorkerRunning = false;
        return;
    }

    if (!GetModuleHandleExW(
            GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS,
            reinterpret_cast<LPCWSTR>(&StartupApplyWorkerProc),
            &request->module)) {
        delete request;
        g_startupApplyWorkerRunning = false;
        Wh_Log(L"Failed to retain module for taskbar startup retry, error=%u",
               GetLastError());
        return;
    }

    HANDLE worker = CreateThread(nullptr, 0, StartupApplyWorkerProc, request,
                                 0, nullptr);
    if (!worker) {
        DWORD error = GetLastError();
        FreeLibrary(request->module);
        delete request;
        g_startupApplyWorkerRunning = false;
        Wh_Log(L"Failed to start taskbar startup retry, error=%u", error);
        return;
    }

    CloseHandle(worker);
}

void CALLBACK StartupApplyRetryTimerProc(HWND hWnd,
                                         UINT,
                                         UINT_PTR timerId,
                                         DWORD);

template <typename Callback>
void SafeWinRTCleanup(PCWSTR operation, Callback&& callback) noexcept {
    try {
        callback();
    } catch (...) {
        Wh_Log(L"Ignoring exception during cleanup: %s", operation);
    }
}

void ApplyCurrentSettingsOnTaskbarThread(HWND taskbarWnd) {
    g_taskbarUiThreadId.store(GetCurrentThreadId(), std::memory_order_release);
    g_primaryTaskbarFrameReady = false;

    // Reapply the current in-memory settings to the taskbar tree. This path is
    // also used after startup delay and deliberately skips teardown/restoration.
    EnumThreadWindows(
        GetCurrentThreadId(),
        [](HWND hWnd, LPARAM) -> BOOL {
            WCHAR className[32];
            if (!GetClassName(hWnd, className, ARRAYSIZE(className))) {
                return TRUE;
            }

            bool isPrimaryTaskbar =
                _wcsicmp(className, L"Shell_TrayWnd") == 0;
            XamlRoot xamlRoot = nullptr;
            if (isPrimaryTaskbar) {
                xamlRoot = GetTaskbarXamlRoot(hWnd);
            } else if (_wcsicmp(className, L"Shell_SecondaryTrayWnd") == 0) {
                xamlRoot = GetSecondaryTaskbarXamlRoot(hWnd);
            } else {
                return TRUE;
            }

            if (!xamlRoot) {
                Wh_Log(L"Getting XamlRoot failed");
            } else {
                if (isPrimaryTaskbar && FindSystemTrayFrameGrid(xamlRoot)) {
                    g_primaryTaskbarFrameReady = true;
                }
                if (!ApplyStyle(xamlRoot, isPrimaryTaskbar, hWnd)) {
                    Wh_Log(L"ApplyStyle failed");
                }
            }

            return TRUE;
        },
        0);

    // Wh_ModBeforeUninit performs the one authoritative hook shutdown after
    // ApplySettings has restored the XAML state. Avoid unregistering twice.
    if (!g_unloading) {
        UpdateBehaviorHooks();
    }

    if (g_primaryTaskbarFrameReady || g_unloading) {
        if (g_startupApplyRetryTimerId) {
            KillTimer(taskbarWnd, g_startupApplyRetryTimerId);
            g_startupApplyRetryTimerId = 0;
        }
        g_startupApplyRetryAttempts = 0;
    } else if (!g_startupApplyRetryTimerId) {
        g_startupApplyRetryAttempts = 0;
        g_startupApplyRetryTimerId =
            SetTimer(taskbarWnd, 0, 250, StartupApplyRetryTimerProc);
        if (!g_startupApplyRetryTimerId) {
            Wh_Log(L"Failed to schedule taskbar initialization retry, error=%u",
                   GetLastError());
        }
    }

    if (g_unloading) {
        SafeWinRTCleanup(L"loaded event revoker list", [] {
            g_autoRevokerList.reset();
        });
        SafeWinRTCleanup(L"battery state storage", [] {
            g_batteryTextBlockStates.reset();
        });
    }
}

void CALLBACK StartupApplyRetryTimerProc(HWND hWnd,
                                        UINT,
                                        UINT_PTR timerId,
                                        DWORD) {
    if (g_unloading || ++g_startupApplyRetryAttempts > 40) {
        KillTimer(hWnd, timerId);
        if (g_startupApplyRetryTimerId == timerId) {
            g_startupApplyRetryTimerId = 0;
        }
        g_startupApplyRetryAttempts = 0;
        return;
    }

    // The primary taskbar window exists, but its XAML tree can arrive a little
    // later. Apply to that frame once it is ready instead of repeatedly
    // tearing down and rebuilding all already-applied settings.
    auto xamlRoot = GetTaskbarXamlRoot(hWnd);
    if (!FindSystemTrayFrameGrid(xamlRoot)) {
        return;
    }

    KillTimer(hWnd, timerId);
    if (g_startupApplyRetryTimerId == timerId) {
        g_startupApplyRetryTimerId = 0;
    }
    g_startupApplyRetryAttempts = 0;
    g_primaryTaskbarFrameReady = true;
    ApplyStyle(xamlRoot, true, hWnd);
}

void ApplySettings() {
    Wh_Log(L"Applying settings");

    HWND hTaskbarWnd = FindCurrentProcessTaskbarWnd();
    if (!hTaskbarWnd) {
        Wh_Log(L"No taskbar found");
        StartStartupApplyWorker();
        return;
    }

    if (!RunFromWindowThread(
        hTaskbarWnd,
        [](void* pParam) {
            HWND taskbarWnd = static_cast<HWND>(pParam);
            SafeWinRTCleanup(L"tray hover state", [] {
                ClearTrayHoverEffects();
            });
            SafeWinRTCleanup(L"tray area offset", [] {
                RestoreTrayAreaOffset();
            });
            SafeWinRTCleanup(L"clock display mode", [] {
                RestoreClockDisplayMode();
            });
            SafeWinRTCleanup(L"chevron spacing", [] {
                RestoreChevronSpacing();
            });
            SafeWinRTCleanup(L"dynamic language state", [] {
                RestoreDynamicLanguageStates();
            });
            SafeWinRTCleanup(L"language placement", [] {
                RestoreLanguagePlacement();
            });
            g_primaryTaskbarFrameReady = false;

            SafeWinRTCleanup(L"loaded event revokers", [] {
                if (g_autoRevokerList) {
                    g_autoRevokerList->clear();
                }
            });

            for (const auto& state : g_bellIconStates) {
                if (auto element = state.element.get()) {
                    SafeWinRTCleanup(L"notification icon callback", [&] {
                        element.UnregisterPropertyChangedCallback(
                            Automation::AutomationProperties::NameProperty(),
                            state.automationNameChangedToken);
                    });
                }
            }
            SafeWinRTCleanup(L"notification icon state vector", [] {
                g_bellIconStates.clear();
            });

            for (const auto& state : g_mainStackTextBlockStates) {
                if (auto textBlock = state.textBlock.get()) {
                    SafeWinRTCleanup(L"text block callback", [&] {
                        textBlock.UnregisterPropertyChangedCallback(
                            Controls::TextBlock::TextProperty(),
                            state.textChangedToken);
                    });
                }
            }
            SafeWinRTCleanup(L"text block state vector", [] {
                g_mainStackTextBlockStates.clear();
            });

            if (auto controlCenterPanel = g_controlCenterPanel.get()) {
                SafeWinRTCleanup(L"control center size callback", [&] {
                    controlCenterPanel.SizeChanged(
                        g_controlCenterPanelSizeChangedToken);
                });
                g_controlCenterPanel = nullptr;
                g_controlCenterPanelSizeChangedToken = {};
            }

            // Unregister and restore battery TextBlock foregrounds. ApplyStyle
            // below will re-register if grayscale is still enabled. This also
            // covers stale entries whose icon view was destroyed.
            if (g_batteryTextBlockStates) {
                for (auto& state : *g_batteryTextBlockStates) {
                    auto textBlock = state.textBlock.get();
                    if (!textBlock) {
                        continue;
                    }
                    SafeWinRTCleanup(L"battery foreground callback", [&] {
                        textBlock.UnregisterPropertyChangedCallback(
                            Controls::TextBlock::ForegroundProperty(),
                            state.foregroundChangedToken);
                    });
                    SafeWinRTCleanup(L"battery foreground restore", [&] {
                        textBlock.Foreground(state.savedForeground);
                    });
                }
            }
            SafeWinRTCleanup(L"battery state vector", [] {
                if (g_batteryTextBlockStates) {
                    g_batteryTextBlockStates->clear();
                }
            });

            for (const auto& subscription : g_orientationStatesSubscriptions) {
                if (auto group = subscription.group.get()) {
                    SafeWinRTCleanup(L"orientation state callback", [&] {
                        group.CurrentStateChanged(
                            subscription.currentStateChangedToken);
                    });
                }
            }
            SafeWinRTCleanup(L"orientation subscription vector", [] {
                g_orientationStatesSubscriptions.clear();
            });

            // Restore the show desktop size overrides. ApplyStyle below
            // re-applies them unless the mod is unloading.
            for (const auto& state : g_showDesktopSizeStates) {
                SafeWinRTCleanup(L"show desktop size restore", [&] {
                    RestoreShowDesktopSize(state);
                });
            }
            SafeWinRTCleanup(L"show desktop state vector", [] {
                g_showDesktopSizeStates.clear();
            });

            SafeWinRTCleanup(L"taskbar settings apply", [&] {
                ApplyCurrentSettingsOnTaskbarThread(taskbarWnd);
            });
        },
        hTaskbarWnd)) {
        StartStartupApplyWorker();
    }
}

bool HookSystemTraySymbols(HMODULE module) {
    // SystemTray.dll, Taskbar.View.dll
    WindhawkUtils::SYMBOL_HOOK symbolHooks[] = {
        {
            {LR"(public: __cdecl winrt::SystemTray::implementation::IconView::IconView(void))"},
            &IconView_IconView_Original,
            IconView_IconView_Hook,
        },
        {
            {LR"(private: static void __cdecl winrt::SystemTray::implementation::SystemTrayFrame::ConfigureWrapGridColumns(struct winrt::Windows::UI::Xaml::DependencyObject const &,unsigned int,double))"},
            &SystemTrayFrame_ConfigureWrapGridColumns_Original,
            SystemTrayFrame_ConfigureWrapGridColumns_Hook,
            true,  // Only used with the native vertical taskbar.
        },
    };

    if (!HookSymbols(module, symbolHooks, ARRAYSIZE(symbolHooks))) {
        Wh_Log(L"HookSymbols failed");
        return false;
    }

    return true;
}

VS_FIXEDFILEINFO* GetModuleVersionInfo(HMODULE hModule, UINT* puPtrLen) {
    void* pFixedFileInfo = nullptr;
    UINT uPtrLen = 0;

    HRSRC hResource =
        FindResource(hModule, MAKEINTRESOURCE(VS_VERSION_INFO), RT_VERSION);
    if (hResource) {
        HGLOBAL hGlobal = LoadResource(hModule, hResource);
        if (hGlobal) {
            void* pData = LockResource(hGlobal);
            if (pData) {
                if (!VerQueryValue(pData, L"\\", &pFixedFileInfo, &uPtrLen) ||
                    uPtrLen == 0) {
                    pFixedFileInfo = nullptr;
                    uPtrLen = 0;
                }
            }
        }
    }

    if (puPtrLen) {
        *puPtrLen = uPtrLen;
    }

    return (VS_FIXEDFILEINFO*)pFixedFileInfo;
}

HMODULE GetSystemTrayModuleHandle() {
    HMODULE module = GetModuleHandle(L"SystemTray.dll");
    if (!module) {
        module = GetModuleHandle(L"Taskbar.View.dll");
        if (module) {
            // Starting with Taskbar.View.dll 2604.8002.200.6000, the SystemTray
            // types moved out of Taskbar.View.dll into SystemTray.dll, so don't
            // hook Taskbar.View.dll at this version and above.
            VS_FIXEDFILEINFO* fixedFileInfo =
                GetModuleVersionInfo(module, nullptr);
            WORD moduleMajor =
                fixedFileInfo ? HIWORD(fixedFileInfo->dwFileVersionMS) : 0;
            if (!moduleMajor || moduleMajor >= 2604) {
                Wh_Log(L"Skipping Taskbar.View.dll version %d", moduleMajor);
                module = nullptr;
            }
        }
    }
    if (!module) {
        module = GetModuleHandle(L"ExplorerExtensions.dll");
    }

    return module;
}

void HandleLoadedModuleIfSystemTray(HMODULE module, LPCWSTR lpLibFileName) {
    if (!g_systemTrayModuleHooked && GetSystemTrayModuleHandle() == module &&
        !g_systemTrayModuleHooked.exchange(true)) {
        Wh_Log(L"Loaded %s", lpLibFileName);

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
        HandleLoadedModuleIfSystemTray(module, lpLibFileName);
    }

    return module;
}

bool HookTaskbarDllSymbols() {
    HMODULE module =
        LoadLibraryEx(L"taskbar.dll", nullptr, LOAD_LIBRARY_SEARCH_SYSTEM32);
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

    return HookSymbols(module, taskbarDllHooks, ARRAYSIZE(taskbarDllHooks));
}

BOOL Wh_ModInit() {
    Wh_Log(L">");

    // Reset the shutdown flag so a fresh Windhawk initialization always
    // restores the hooks and settings, including after Explorer restarts.
    g_unloading = false;
    g_primaryTaskbarFrameReady = false;
    g_startupApplyRetryAttempts = 0;

    LoadSettings();

    if (HMODULE systemTrayModule = GetSystemTrayModuleHandle()) {
        g_systemTrayModuleHooked = true;
        if (!HookSystemTraySymbols(systemTrayModule)) {
            return FALSE;
        }
    } else {
        Wh_Log(L"System tray module not loaded yet");

        HMODULE kernelBaseModule = GetModuleHandle(L"kernelbase.dll");
        auto pKernelBaseLoadLibraryExW =
            (decltype(&LoadLibraryExW))GetProcAddress(kernelBaseModule,
                                                      "LoadLibraryExW");
        WindhawkUtils::SetFunctionHook(pKernelBaseLoadLibraryExW,
                                       LoadLibraryExW_Hook,
                                       &LoadLibraryExW_Original);
    }

    if (!HookTaskbarDllSymbols()) {
        return FALSE;
    }

    return TRUE;
}

void Wh_ModAfterInit() {
    Wh_Log(L">");

    if (!g_systemTrayModuleHooked) {
        if (HMODULE systemTrayModule = GetSystemTrayModuleHandle()) {
            if (!g_systemTrayModuleHooked.exchange(true)) {
                Wh_Log(L"Got system tray module");

                if (HookSystemTraySymbols(systemTrayModule)) {
                    Wh_ApplyHookOperations();
                }
            }
        }
    }

    ApplySettings();
}

void StopBackgroundHooksForUnload() {
    g_hoverRevealEnabled.store(false, std::memory_order_release);
    g_dynamicLanguageBarEnabled.store(false, std::memory_order_release);
    g_inputMonitorNeeded.store(false, std::memory_order_release);
    g_hoverUpdatePending.store(false, std::memory_order_release);
    g_textInputClickPending.store(false, std::memory_order_release);
    g_keyboardLayoutCheckPending.store(false, std::memory_order_release);

    SignalTextInputWorker();

    if (HWND window =
            g_hoverMessageWindow.load(std::memory_order_acquire)) {
        UpdateRawInputRegistration(window);
        DWORD_PTR messageResult = 0;
        if (!SendMessageTimeoutW(window, kHoverShutdownMessage, 0, 0,
                                 SMTO_ABORTIFHUNG | SMTO_BLOCK, 200,
                                 &messageResult)) {
            PostMessageW(window, kHoverShutdownMessage, 0, 0);
        }
    }
    if (DWORD threadId =
            g_foregroundMonitorThreadId.load(std::memory_order_acquire)) {
        PostThreadMessageW(threadId, WM_QUIT, 0, 0);
    }
}

void WaitForBackgroundWorkersBeforeUnload() {
    DWORD taskbarUiThreadId =
        g_taskbarUiThreadId.load(std::memory_order_acquire);
    if (!taskbarUiThreadId) {
        taskbarUiThreadId =
            g_hoverUiThreadId.load(std::memory_order_acquire);
    }
    const bool onTaskbarUiThread =
        taskbarUiThreadId == GetCurrentThreadId();

    auto waitAndClose = [](std::atomic<HANDLE>& storedHandle,
                           DWORD timeoutMs,
                           PCWSTR workerName) {
        HANDLE worker = storedHandle.exchange(nullptr,
                                              std::memory_order_acq_rel);
        if (!worker) {
            return;
        }

        DWORD waitResult = WaitForSingleObject(worker, timeoutMs);
        if (waitResult == WAIT_TIMEOUT) {
            Wh_Log(L"Timed out waiting for %s; worker retains its module ref",
                   workerName);
        } else if (waitResult == WAIT_FAILED) {
            Wh_Log(L"Failed waiting for %s, error=%u", workerName,
                   GetLastError());
        }
        CloseHandle(worker);
    };

    // The foreground monitor never calls into the taskbar UI, so it can be
    // joined even when unload was initiated on that UI thread.
    waitAndClose(g_foregroundMonitorThreadHandle, 500, L"foreground monitor thread");

    // The text worker can be inside RunFromWindowThread waiting for this UI
    // thread. Never wait for it from the taskbar thread itself.
    waitAndClose(g_textInputClickWorkerHandle,
                 onTaskbarUiThread ? 0 : 750,
                 L"text-input worker");
}

void Wh_ModBeforeUninit() {
    Wh_Log(L">");

    g_unloading = true;

    ApplySettings();
    StopBackgroundHooksForUnload();
    WaitForBackgroundWorkersBeforeUnload();
}

void Wh_ModUninit() {
    Wh_Log(L">");
}

void Wh_ModSettingsChanged() {
    Wh_Log(L">");

    LoadSettings();

    ApplySettings();
}

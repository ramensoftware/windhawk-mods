// ==WindhawkMod==
// @id              taskbar-volume-percentage
// @name            Taskbar Volume Percentage Indicator
// @description     Customizes the Windows 11 taskbar volume indicator with real-time percentage, custom colors, and styles
// @version         1.12.1
// @author          gilnett
// @github          https://github.com/gilnett
// @architecture    x86-64
// @include         explorer.exe
// @compilerOptions -lole32 -loleaut32 -lruntimeobject -lversion
// @donateUrl       https://buymeacoffee.com/gilnett
// @license         GPL-3.0
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Taskbar Volume Percentage Indicator

Customizes the appearance of the Windows 11 taskbar volume indicator with the current volume level in real time.

Choose to display the volume as a percentage, a number, with a prefix, or alongside the native speaker icon, with full control over colors, fonts, and mute styling.

![Taskbar Volume Percentage Preview 1](https://i.imgur.com/vjwali8.png)
![Taskbar Volume Percentage Preview 2](https://i.imgur.com/rbVvlEg.png)
![Taskbar Volume Percentage Preview 3](https://i.imgur.com/27iyViO.png)
![Taskbar Volume Percentage Preview 4](https://i.imgur.com/1alQd1j.png)

## Settings

- **Display style**: Format of the volume indicator in the taskbar:
  - Percentage (`50%`)
  - Number only (`50`)
  - Prefix and percentage (`50% Vol` or `Vol 50%`, with custom prefix)
  - Icon and percentage (`50% 🔊` or `🔊 50%`)
  - Native icon and percentage
  - Native icon and number
- **Element position**: Placement of the icon or prefix relative to the volume text for styles that include both:
  - On the right (default)
  - On the left
- **Custom prefix**: Text prefix used with the "Prefix and percentage" style (default: `Vol `).
- **Mute display style**: Style of the mute indicator when audio is muted:
  - Same as Display style (Keep volume level) (default)
  - MUT
  - Mute
  - 0%
  - Cross symbol (`✕`)
  - Mute emoji (`🔇`)
  - Native mute icon
  - Native mute icon and text
  - Native mute icon and 0%
  - Custom text
- **Custom mute text**: Text used when the "Custom text" or "Native mute icon and text" mute style is selected (default: `Mute`).
- **Mute visual cue for volume text**: Visual cue applied to the volume text when audio is muted and "Same as Display style" is selected:
  - Strikethrough text (default)
  - Dimmed (reduced opacity)
  - Strikethrough and dimmed
  - None (keep text unchanged)
- **Mute dimmed opacity percentage**: Opacity percentage (10 to 90) used when the dimmed cue is active (default: `50`).
- **Volume color**: Custom hex color (e.g. `#00FF00` or `#FF55AAFF`) for the volume text and native icon. Leave empty to use the default system theme color.
- **Mute color**: Custom hex color (e.g. `#FF4444` or `#FFFF4444`) for the volume text and native icon when audio is muted. Leave empty to use the volume color or system theme color.
- **Icon spacing**: Space between the icon and the text (default: `-1` for automatic, `0` to disable, or any other number for a fixed size in pixels).
- **Container width**: Width of the volume area (default: `-1` for automatic, `0` to disable, or any other number for a fixed size in pixels).
- **Volume font size**: Size in pixels for the volume text indicator. Set to `0` to use the default size.
- **Prefix font size**: Size in pixels for the prefix text. Set to `0` to use the default size.
- **Icon and logo size**: Size in pixels for native volume/mute icons and emoji icons. Set to `0` to use the Windows default size.
- **Custom font family**: Name of any font installed in Windows (e.g. `JetBrains Mono`, `Fira Code`, `Bahnschrift`, `Consolas`, `Digital-7`). Leave empty to use the default taskbar font.
- **Text vertical offset**: Vertical offset in pixels for the volume text. Positive values shift downward, negative values shift upward (default: `0`).
- **Icon vertical offset**: Vertical offset in pixels for the native volume and mute icons. Positive values shift downward, negative values shift upward (default: `0`).

## Compatibility

- Only Windows 11 is supported.
- Supported Architectures: x64 and ARM64.
- Automatically detects and displays the current system volume immediately when enabled.
- Compatible with [Taskbar Volume Control](https://windhawk.net/mods/taskbar-volume-control) for adjusting the volume with the mouse wheel anywhere on the taskbar.
- Compatible with [Windows 11 Taskbar Styler](https://windhawk.net/mods/windows-11-taskbar-styler):
  - Spacing is managed via `Grid.ColumnSpacing`, leaving all custom `Margin` rules set by Taskbar Styler intact.
  - Custom font sizes and foreground colors on `TextBlock#InnerTextBlock` are automatically detected and mirrored.
  - The volume text block can also be styled directly via `TextBlock#VolumePercentageSubBlock`.

## Support

If you find this mod useful, you can support its development and maintenance:
- [Support on Buy Me a Coffee](https://buymeacoffee.com/gilnett)

## Credits

- Inspired by the taskbar visual customization concepts from [m417z](https://github.com/m417z) and [taskbar-tray-system-icon-tweaks](https://windhawk.net/mods/taskbar-tray-system-icon-tweaks).
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- displayStyle: percentage
  $name: Display style
  $description: >-
    Format of the volume indicator. "Native icon" styles use the Windows
    speaker glyph from the system font alongside the number or percentage.
  $options:
  - percentage: Percentage
  - number: Number only
  - prefix: Prefix and percentage
  - emoji: Icon and percentage
  - glyphRight: Native icon and percentage
  - glyphNumber: Native icon and number
- elementPosition: right
  $name: Element position
  $description: >-
    Placement of the icon or prefix relative to the volume text for styles
    that include an additional element.
  $options:
  - right: On the right
  - left: On the left
- customPrefix: "Vol "
  $name: Custom prefix
  $description: Used with the "Prefix and percentage" display style.
- muteStyle: currentVolume
  $name: Mute display style
  $options:
  - currentVolume: Same as Display style (Keep volume level)
  - mut: MUT
  - mute: Mute
  - zero: 0%
  - cross: "✕ (Cross symbol)"
  - emoji: "🔇 (Mute emoji)"
  - glyph: Native mute icon
  - glyphText: Native mute icon and text
  - glyphZero: Native mute icon and 0%
  - custom: Custom text
- customMuteText: "Mute"
  $name: Custom mute text
  $description: >-
    Used with the "Custom text" and "Native mute icon and text" mute display
    styles.
- muteTextCue: strikethrough
  $name: Mute visual cue for volume text
  $description: >-
    Visual indication applied to the volume text when audio is muted and "Same
    as Display style" is selected.
  $options:
  - strikethrough: Strikethrough text
  - dimmed: Dimmed (reduced opacity)
  - strikethroughAndDimmed: Strikethrough and dimmed
  - none: None (keep text unchanged)
- muteOpacity: 50
  $name: Mute dimmed opacity percentage
  $description: >-
    Opacity percentage (10 to 90) used when the dimmed cue is active. Defaults
    to 50%.
- textColor: ""
  $name: Volume color
  $description: >-
    Custom hex color (e.g. "#00FF00" or "#FF55AAFF") for the volume text and
    native icon. Leave empty to use the default system theme color.
- muteTextColor: ""
  $name: Mute color
  $description: >-
    Custom hex color (e.g. "#FF4444" or "#FFFF4444") for the volume text and
    native icon when audio is muted. Leave empty to use the volume color or
    system theme color.
- iconSpacing: -1
  $name: Icon spacing
  $description: >-
    Space between the icon and the text. Set to -1 for automatic spacing, or
    to 0 to disable it. Any other number sets the space in pixels.
- containerWidth: -1
  $name: Container width
  $description: >-
    Width of the volume area. Set to -1 for automatic width, or to 0 to
    disable it. Any other number sets the width in pixels.
- fontSize: 0
  $name: Volume font size
  $description: >-
    Font size in pixels for the volume number or percentage text. Set to 0 to
    use the default size.
- prefixSize: 0
  $name: Prefix font size
  $description: >-
    Font size in pixels for the prefix text. Set to 0 to use the default size.
- iconSize: 0
  $name: Icon and logo size
  $description: >-
    Size in pixels for native volume/mute icons and emoji icons. Set to 0 to
    use the Windows default size.
- customFontFamily: ""
  $name: Custom font family
  $description: >-
    Name of any font installed in Windows (e.g. "JetBrains Mono", "Fira Code",
    "Bahnschrift", "Consolas", "Digital-7"). Leave empty to use the default
    taskbar font.
- verticalOffset: 0
  $name: Text vertical offset
  $description: >-
    Vertical offset in pixels for the volume text. Positive values shift
    downward, negative values shift upward. Set to 0 for default alignment.
- iconVerticalOffset: 0
  $name: Icon vertical offset
  $description: >-
    Vertical offset in pixels for the native volume and mute icons. Positive
    values shift downward, negative values shift upward. Set to 0 for default
    alignment.
*/
// ==/WindhawkModSettings==

#include <endpointvolume.h>
#include <mmdeviceapi.h>
#include <windhawk_api.h>
#include <windhawk_utils.h>

#include <algorithm>
#include <atomic>
#include <cmath>
#include <cstdint>
#include <cwctype>
#include <list>
#include <mutex>
#include <optional>
#include <string>
#include <string_view>
#include <vector>

#undef GetCurrentTime

#include <winrt/base.h>
#include <winrt/Windows.Foundation.Collections.h>
#include <winrt/Windows.Foundation.h>
#include <winrt/Windows.UI.h>
#include <winrt/Windows.UI.Text.h>
#include <winrt/Windows.UI.Xaml.Controls.h>
#include <winrt/Windows.UI.Xaml.Data.h>
#include <winrt/Windows.UI.Xaml.Documents.h>
#include <winrt/Windows.UI.Xaml.h>
#include <winrt/Windows.UI.Xaml.Media.h>

using namespace winrt::Windows::UI::Xaml;

enum class DisplayStyle {
    percentage,
    number,
    prefix,
    emoji,
    glyphRight,
    glyphNumber,
};

enum class ElementPosition {
    right,
    left,
};

enum class MuteStyle {
    currentVolume,
    mut,
    mute,
    zero,
    cross,
    emoji,
    glyph,
    glyphText,
    glyphZero,
    custom,
};

enum class MuteTextCue {
    strikethrough,
    dimmed,
    strikethroughAndDimmed,
    none,
};

struct {
    DisplayStyle displayStyle{};
    ElementPosition elementPosition{};
    WindhawkUtils::StringSetting customPrefix;
    MuteStyle muteStyle{};
    WindhawkUtils::StringSetting customMuteText;
    MuteTextCue muteTextCue{};
    int muteOpacity = 50;
    int containerWidth = -1;
    int iconSpacing = -1;
    double fontSize = 0.0;
    double prefixSize = 0.0;
    double iconSize = 0.0;
    WindhawkUtils::StringSetting customFontFamily;
    int verticalOffset = 0;
    int iconVerticalOffset = 0;
    bool hasTextColor = false;
    winrt::Windows::UI::Color textColor{};
    bool hasMuteTextColor = false;
    winrt::Windows::UI::Color muteTextColor{};
} g_settings;

std::atomic<bool> g_unloading;
std::atomic<bool> g_systemTrayModuleHooked;

std::atomic<int> g_settingsGeneration;

std::mutex g_volumeStateMutex;
bool g_hasVolumeState;
float g_volumeLevel;
bool g_isMuted;

double g_maxObservedWidth = 0.0;

struct VolumeDataModel {
    void* pThis = nullptr;
    winrt::weak_ref<winrt::Windows::Foundation::IInspectable> weakRef;
};
std::vector<VolumeDataModel> g_volumeDataModels;

void* g_gettingCurrentDataModel;

winrt::hstring g_spatialSoundName;

[[clang::no_destroy]] winrt::Windows::Foundation::IUnknown g_volumeIconData;

std::wstring g_volumeText;

bool g_volumeTextChanged;

struct TrackedIconView {
    winrt::weak_ref<FrameworkElement> iconView;
    bool hasCustomWidth = false;
    winrt::Windows::Foundation::IInspectable origMinWidth{nullptr};
    winrt::Windows::Foundation::IInspectable origWidth{nullptr};
    winrt::Windows::Foundation::IInspectable origAlignment{nullptr};
};
[[clang::no_destroy]] std::optional<std::vector<TrackedIconView>>
    g_volumeIconViews{std::in_place};

struct TrackedVolumeContent {
    winrt::weak_ref<FrameworkElement> textIconContent;
    winrt::weak_ref<Controls::Grid> containerGrid;
    winrt::weak_ref<FrameworkElement> baseElement;
    winrt::weak_ref<FrameworkElement> underlayElement;
    winrt::weak_ref<Controls::TextBlock> subBlock;
    bool isCustomLayoutConfigured = false;
    bool isBaseVisuallyHidden = false;
    bool lastDualBoxMode = false;
    bool hasIconOffset = false;
    bool hasTextOffset = false;
    bool hasCustomForegroundApplied = false;
    winrt::Windows::Foundation::IInspectable origUnderlayVisibility{nullptr};
    winrt::Windows::Foundation::IInspectable origBaseVisibility{nullptr};
    winrt::Windows::Foundation::IInspectable origBaseOpacity{nullptr};
    winrt::Windows::Foundation::IInspectable origBaseWidth{nullptr};
    winrt::Windows::Foundation::IInspectable origBaseMaxWidth{nullptr};
    winrt::Windows::Foundation::IInspectable origBaseIsHitTestVisible{nullptr};
    winrt::Windows::Foundation::IInspectable origUnderlayAlignment{nullptr};
    winrt::Windows::Foundation::IInspectable origBaseAlignment{nullptr};
    winrt::Windows::Foundation::IInspectable origUnderlayColumn{nullptr};
    winrt::Windows::Foundation::IInspectable origBaseColumn{nullptr};
    winrt::Windows::Foundation::IInspectable origBaseMargin{nullptr};
    winrt::Windows::Foundation::IInspectable origUnderlayMargin{nullptr};
    winrt::Windows::Foundation::IInspectable origContainerGridAlignment{nullptr};
    winrt::Windows::Foundation::IInspectable origContainerGridColumnSpacing{
        nullptr};
    winrt::Windows::Foundation::IInspectable origTextIconContentAlignment{
        nullptr};
    winrt::Windows::Foundation::IInspectable origBaseFontSize{nullptr};
    winrt::Windows::Foundation::IInspectable origBaseMinWidth{nullptr};
    winrt::Windows::Foundation::IInspectable origUnderlayFontSize{nullptr};
    winrt::Windows::Foundation::IInspectable origUnderlayMinWidth{nullptr};
    winrt::Windows::Foundation::IInspectable origBaseForeground{nullptr};
    winrt::Windows::Foundation::IInspectable origUnderlayForeground{nullptr};
    winrt::weak_ref<Controls::TextBlock> observedInnerTextBlock;
    int64_t fontSizeCallbackToken = 0;
    int64_t foregroundCallbackToken = 0;
    bool lastNativeGlyph = false;
    int layoutSettingsGeneration = -1;
};
[[clang::no_destroy]] std::optional<std::vector<TrackedVolumeContent>>
    g_trackedVolumeContents{std::in_place};

using FrameworkElementLayoutUpdatedEventRevoker = winrt::impl::event_revoker<
    IFrameworkElement,
    &winrt::impl::abi<IFrameworkElement>::type::remove_LayoutUpdated>;

[[clang::no_destroy]] std::optional<
    std::list<FrameworkElementLayoutUpdatedEventRevoker>>
    g_autoRevokerList{std::in_place};

HANDLE g_audioStopEvent = nullptr;
HANDLE g_audioChangeEvent = nullptr;
HANDLE g_audioThread = nullptr;

static BOOL CALLBACK EnumWindowsTaskbarProc(HWND hWnd, LPARAM lParam) {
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
}

HWND FindCurrentProcessTaskbarWnd() {
    HWND hTaskbarWnd = nullptr;
    EnumWindows(EnumWindowsTaskbarProc, reinterpret_cast<LPARAM>(&hTaskbarWnd));
    return hTaskbarWnd;
}

using RunFromWindowThreadProc_t = void (*)(void* parameter);

struct RUN_FROM_WINDOW_THREAD_PARAM {
    RunFromWindowThreadProc_t proc = nullptr;
    void* procParam = nullptr;
    bool executed = false;
    HANDLE doneEvent = nullptr;
};

std::mutex g_runFromWindowThreadMutex;
std::atomic<UINT> g_runFromWindowThreadMsg{0};
std::atomic<HWND> g_runFromWindowThreadExpectedHwnd{nullptr};
std::atomic<RUN_FROM_WINDOW_THREAD_PARAM*> g_runFromWindowThreadPending{nullptr};

static LRESULT CALLBACK CallWndProcHook(int nCode,
                                        WPARAM wParam,
                                        LPARAM lParam) {
    if (nCode == HC_ACTION) {
        const auto* cwp = reinterpret_cast<const CWPSTRUCT*>(lParam);
        const UINT targetMsg =
            g_runFromWindowThreadMsg.load(std::memory_order_acquire);
        if (cwp && targetMsg != 0 && cwp->message == targetMsg &&
            cwp->hwnd == g_runFromWindowThreadExpectedHwnd.load(
                             std::memory_order_acquire)) {
            auto* param = g_runFromWindowThreadPending.exchange(
                nullptr, std::memory_order_acq_rel);
            if (param) {
                HANDLE doneEvent = param->doneEvent;
                if (param->proc) {
                    param->executed = true;
                    try {
                        param->proc(param->procParam);
                    } catch (...) {
                        Wh_Log(L"Exception in RunFromWindowThread callback");
                    }
                }
                if (doneEvent) {
                    SetEvent(doneEvent);
                }
            }
        }
    }

    return CallNextHookEx(nullptr, nCode, wParam, lParam);
}

bool RunFromWindowThread(HWND hWnd,
                         RunFromWindowThreadProc_t proc,
                         void* procParam = nullptr,
                         DWORD timeoutMs = 5000) {
    if (!hWnd || !IsWindow(hWnd) || !proc) {
        return false;
    }

    DWORD dwThreadId = GetWindowThreadProcessId(hWnd, nullptr);
    if (dwThreadId == 0) {
        return false;
    }

    if (dwThreadId == GetCurrentThreadId()) {
        proc(procParam);
        return true;
    }

    UINT msg = g_runFromWindowThreadMsg.load(std::memory_order_acquire);
    if (msg == 0) {
        msg = RegisterWindowMessageW(L"Windhawk_RunFromWindowThread_" WH_MOD_ID);
        if (msg != 0) {
            g_runFromWindowThreadMsg.store(msg, std::memory_order_release);
        }
    }
    if (msg == 0) {
        return false;
    }

    std::lock_guard<std::mutex> lock(g_runFromWindowThreadMutex);

    HANDLE doneEvent = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    if (!doneEvent) {
        return false;
    }

    RUN_FROM_WINDOW_THREAD_PARAM param{};
    param.proc = proc;
    param.procParam = procParam;
    param.executed = false;
    param.doneEvent = doneEvent;

    g_runFromWindowThreadExpectedHwnd.store(hWnd, std::memory_order_release);
    g_runFromWindowThreadPending.store(&param, std::memory_order_release);

    HHOOK hook = SetWindowsHookExW(WH_CALLWNDPROC, CallWndProcHook, nullptr,
                                   dwThreadId);
    if (!hook) {
        g_runFromWindowThreadPending.store(nullptr, std::memory_order_release);
        g_runFromWindowThreadExpectedHwnd.store(nullptr,
                                                std::memory_order_release);
        CloseHandle(doneEvent);
        return false;
    }

    DWORD_PTR sendRes = 0;
    if (timeoutMs == INFINITE) {
        SendMessageW(hWnd, msg, 0, 0);
    } else {
        SendMessageTimeoutW(hWnd, msg, 0, 0, SMTO_ABORTIFHUNG | SMTO_NORMAL,
                            timeoutMs, &sendRes);
    }

    if (!g_runFromWindowThreadPending.exchange(nullptr,
                                               std::memory_order_acq_rel)) {
        WaitForSingleObject(doneEvent, INFINITE);
    }

    g_runFromWindowThreadExpectedHwnd.store(nullptr, std::memory_order_release);
    UnhookWindowsHookEx(hook);
    CloseHandle(doneEvent);

    return param.executed;
}

bool RunFromTaskbarThread(RunFromWindowThreadProc_t proc,
                          DWORD timeoutMs = 5000) {
    HWND hTaskbarWnd = FindCurrentProcessTaskbarWnd();
    return hTaskbarWnd &&
           RunFromWindowThread(hTaskbarWnd, proc, nullptr, timeoutMs);
}

FrameworkElement GetParentElementByClassName(FrameworkElement const& element,
                                             PCWSTR className) {
    auto parent = element;
    while ((parent = Media::VisualTreeHelper::GetParent(parent)
                         .try_as<FrameworkElement>())) {
        if (winrt::get_class_name(parent) == className) {
            return parent;
        }
    }

    return nullptr;
}

FrameworkElement FindChildByName(FrameworkElement const& element, PCWSTR name) {
    int childrenCount = Media::VisualTreeHelper::GetChildrenCount(element);
    for (int i = 0; i < childrenCount; i++) {
        if (auto child = Media::VisualTreeHelper::GetChild(element, i)
                             .try_as<FrameworkElement>()) {
            if (child.Name() == name) {
                return child;
            }
        }
    }

    return nullptr;
}

FrameworkElement FindChildByClassName(FrameworkElement const& element,
                                      PCWSTR className) {
    int childrenCount = Media::VisualTreeHelper::GetChildrenCount(element);
    for (int i = 0; i < childrenCount; i++) {
        if (auto child = Media::VisualTreeHelper::GetChild(element, i)
                             .try_as<FrameworkElement>()) {
            if (winrt::get_class_name(child) == className) {
                return child;
            }
        }
    }

    return nullptr;
}

bool IsDualBoxStyle() {
    return g_settings.displayStyle == DisplayStyle::glyphRight ||
           g_settings.displayStyle == DisplayStyle::glyphNumber;
}

std::wstring FormatVolumeText(float volumeLevel, bool isMuted) {
    if (isMuted && g_settings.muteStyle != MuteStyle::currentVolume) {
        std::wstring customText = g_settings.customMuteText.get();
        return (g_settings.muteStyle == MuteStyle::mute)        ? L"Mute"
               : (g_settings.muteStyle == MuteStyle::zero)      ? L"0%"
               : (g_settings.muteStyle == MuteStyle::cross)     ? L"\u2715"
               : (g_settings.muteStyle == MuteStyle::emoji)     ? L"\U0001F507"
               : (g_settings.muteStyle == MuteStyle::glyph)     ? L"\uE74F"
               : (g_settings.muteStyle == MuteStyle::glyphZero) ? L"0%"
               : (g_settings.muteStyle == MuteStyle::glyphText)
                   ? (!customText.empty() ? customText : L"Mute")
               : (g_settings.muteStyle == MuteStyle::custom)
                   ? customText
                   : L"MUT";
    }

    float clampedVolume =
        std::isfinite(volumeLevel) ? std::clamp(volumeLevel, 0.0f, 1.0f) : 0.0f;
    int percentage = std::clamp(
        static_cast<int>(std::lround(clampedVolume * 100.0f)), 0, 100);
    std::wstring number = std::to_wstring(percentage);

    if (g_settings.displayStyle == DisplayStyle::number ||
        g_settings.displayStyle == DisplayStyle::glyphNumber) {
        return number;
    }
    if (g_settings.displayStyle == DisplayStyle::prefix) {
        PCWSTR prefix = g_settings.customPrefix.get();
        std::wstring rawPrefix = prefix ? prefix : L"";
        if (g_settings.elementPosition == ElementPosition::right) {
            auto start = rawPrefix.find_first_not_of(L" \t\r\n");
            if (start == std::wstring::npos) {
                return number + L"%";
            }
            auto end = rawPrefix.find_last_not_of(L" \t\r\n");
            std::wstring trimmed = rawPrefix.substr(start, end - start + 1);
            return number + L"% " + trimmed;
        }
        return rawPrefix + number + L"%";
    }
    if (g_settings.displayStyle == DisplayStyle::emoji) {
        PCWSTR emojiIcon =
            (isMuted && g_settings.muteStyle == MuteStyle::currentVolume)
                ? L"\U0001F507"
                : L"\U0001F50A";
        if (g_settings.elementPosition == ElementPosition::left) {
            return std::wstring(emojiIcon) + L" " + number + L"%";
        }
        return number + L"% " + emojiIcon;
    }

    return number + L"%";
}

double CalculateAutoWidth() {
    std::wstring maxVolText = FormatVolumeText(1.0f, false);
    std::wstring muteText = FormatVolumeText(0.0f, true);
    size_t maxLen = (std::max)(maxVolText.length(), muteText.length());

    double volFontSize =
        (g_settings.fontSize > 0) ? (g_settings.fontSize * 0.85) : 10.0;
    double prefixFontSize = (g_settings.prefixSize > 0)
                                ? (g_settings.prefixSize * 0.85)
                                : 10.0;
    double iconW = (g_settings.iconSize > 0) ? g_settings.iconSize : 16.0;

    double estimatedWidth = 10.0;
    if (g_settings.displayStyle == DisplayStyle::prefix) {
        PCWSTR prefix = g_settings.customPrefix.get();
        size_t prefLen = prefix ? wcslen(prefix) : 4;
        estimatedWidth += (static_cast<double>(prefLen) * prefixFontSize) +
                          (4.0 * volFontSize);
    } else if (g_settings.displayStyle == DisplayStyle::emoji) {
        estimatedWidth += (4.0 * volFontSize) + iconW + 6.0;
    } else if (g_settings.displayStyle == DisplayStyle::number ||
               g_settings.displayStyle == DisplayStyle::glyphNumber) {
        estimatedWidth += (3.0 * volFontSize);
    } else {
        estimatedWidth += (static_cast<double>(maxLen) * volFontSize);
    }

    if (IsDualBoxStyle()) {
        double gap = (g_settings.iconSpacing < 0)
                         ? 4.0
                         : static_cast<double>(g_settings.iconSpacing);
        estimatedWidth += iconW + gap;
    }

    double baseFloor = (g_settings.displayStyle == DisplayStyle::glyphRight)    ? 56.0
                       : (g_settings.displayStyle == DisplayStyle::emoji)       ? 56.0
                       : (g_settings.displayStyle == DisplayStyle::glyphNumber) ? 48.0
                       : (g_settings.displayStyle == DisplayStyle::prefix)      ? 64.0
                       : (g_settings.displayStyle == DisplayStyle::percentage)  ? 40.0
                                                                                : 32.0;

    double dynamicFloor = baseFloor;
    if (g_settings.fontSize > 0) {
        dynamicFloor +=
            (g_settings.fontSize - 12.0) * static_cast<double>(maxLen) * 0.85;
    }
    if (g_settings.prefixSize > 0 &&
        g_settings.displayStyle == DisplayStyle::prefix) {
        dynamicFloor += (g_settings.prefixSize - 12.0) * 4.0 * 0.85;
    }
    if (g_settings.iconSize > 0 &&
        (IsDualBoxStyle() || g_settings.displayStyle == DisplayStyle::emoji)) {
        dynamicFloor += (g_settings.iconSize - 16.0);
    }

    return (std::max)({estimatedWidth, dynamicFloor, 32.0});
}

double GetContainerWidth() {
    bool hasVolumeState = false;
    {
        std::lock_guard<std::mutex> lock(g_volumeStateMutex);
        hasVolumeState = g_hasVolumeState;
    }
    if (g_unloading || !hasVolumeState || g_settings.containerWidth == 0) {
        return 0;
    }

    if (g_settings.containerWidth > 0) {
        return g_settings.containerWidth;
    }

    if (g_maxObservedWidth > 0.0) {
        return g_maxObservedWidth;
    }

    return CalculateAutoWidth();
}

void RestoreLocalProperty(
    FrameworkElement const& target,
    DependencyProperty const& dp,
    winrt::Windows::Foundation::IInspectable const& orig) {
    if (target) {
        if (!orig || orig == DependencyProperty::UnsetValue()) {
            target.ClearValue(dp);
        } else {
            target.SetValue(dp, orig);
        }
    }
}

void ApplyIconViewWidth(TrackedIconView& tracked,
                        FrameworkElement const& iconView) {
    double width = GetContainerWidth();
    if (width > 0) {
        if (!tracked.hasCustomWidth) {
            tracked.origMinWidth =
                iconView.ReadLocalValue(FrameworkElement::MinWidthProperty());
            tracked.origWidth =
                iconView.ReadLocalValue(FrameworkElement::WidthProperty());
            tracked.origAlignment = iconView.ReadLocalValue(
                FrameworkElement::HorizontalAlignmentProperty());
            tracked.hasCustomWidth = true;
        }
        iconView.MinWidth(width);
        iconView.Width(width);
        iconView.HorizontalAlignment(HorizontalAlignment::Center);
    } else if (tracked.hasCustomWidth) {
        RestoreLocalProperty(iconView, FrameworkElement::MinWidthProperty(),
                             tracked.origMinWidth);
        RestoreLocalProperty(iconView, FrameworkElement::WidthProperty(),
                             tracked.origWidth);
        RestoreLocalProperty(iconView,
                             FrameworkElement::HorizontalAlignmentProperty(),
                             tracked.origAlignment);
        tracked.hasCustomWidth = false;
    }
}

void PruneVolumeDataModels() {
    std::erase_if(g_volumeDataModels, [](const auto& dataModel) {
        return !dataModel.weakRef.get();
    });
}

VolumeDataModel* FindVolumeDataModel(void* pThis) {
    for (auto& dataModel : g_volumeDataModels) {
        if (dataModel.pThis == pThis) {
            return &dataModel;
        }
    }

    return nullptr;
}

void RememberVolumeDataModel(
    void* pThis,
    winrt::Windows::Foundation::IInspectable const& dataModel) {
    PruneVolumeDataModels();

    if (g_unloading || FindVolumeDataModel(pThis)) {
        return;
    }

    Wh_Log(L"Volume data model %p", pThis);
    g_volumeDataModels.push_back({pThis, dataModel});
}

void RememberVolumeIconView(FrameworkElement const& iconView) {
    if (!g_volumeIconViews) {
        return;
    }

    std::erase_if(*g_volumeIconViews,
                  [](const auto& tracked) { return !tracked.iconView.get(); });

    for (const auto& tracked : *g_volumeIconViews) {
        if (tracked.iconView.get() == iconView) {
            return;
        }
    }

    Wh_Log(L"Volume icon view %p", winrt::get_abi(iconView));
    g_volumeIconViews->push_back({iconView});
}

void ApplyVolumeIconViewsWidth() {
    if (!g_volumeIconViews) {
        return;
    }

    for (auto& tracked : *g_volumeIconViews) {
        if (auto iconView = tracked.iconView.get()) {
            ApplyIconViewWidth(tracked, iconView);
        }
    }
}

template <typename F>
void SafeXamlCall(F&& func) {
    try {
        func();
    } catch (...) {
        Wh_Log(L"Error %08X", winrt::to_hresult());
    }
}

void UnregisterTrackedCallbacks(TrackedVolumeContent& tracked) {
    if (tracked.fontSizeCallbackToken != 0 ||
        tracked.foregroundCallbackToken != 0) {
        if (auto observed = tracked.observedInnerTextBlock.get()) {
            if (tracked.fontSizeCallbackToken != 0) {
                try {
                    observed.UnregisterPropertyChangedCallback(
                        Controls::TextBlock::FontSizeProperty(),
                        tracked.fontSizeCallbackToken);
                } catch (winrt::hresult_error const& ex) {
                    Wh_Log(L"Error unregistering font size callback: %08X",
                           ex.code());
                }
            }
            if (tracked.foregroundCallbackToken != 0) {
                try {
                    observed.UnregisterPropertyChangedCallback(
                        Controls::TextBlock::ForegroundProperty(),
                        tracked.foregroundCallbackToken);
                } catch (winrt::hresult_error const& ex) {
                    Wh_Log(L"Error unregistering foreground callback: %08X",
                           ex.code());
                }
            }
        }
        tracked.fontSizeCallbackToken = 0;
        tracked.foregroundCallbackToken = 0;
        tracked.observedInnerTextBlock = nullptr;
    }
}

void PruneTrackedVolumeContents() {
    if (!g_trackedVolumeContents) {
        return;
    }

    std::erase_if(*g_trackedVolumeContents, [](auto& tracked) {
        if (!tracked.textIconContent.get()) {
            UnregisterTrackedCallbacks(tracked);
            return true;
        }
        return false;
    });
}

TrackedVolumeContent* FindTrackedVolumeContent(
    FrameworkElement const& textIconContent) {
    if (!g_trackedVolumeContents) {
        return nullptr;
    }

    for (auto& tracked : *g_trackedVolumeContents) {
        if (tracked.textIconContent.get() == textIconContent) {
            return &tracked;
        }
    }

    return nullptr;
}

constexpr double kDefaultIconFontSize = 16.0;

void ApplyIconFontSize(
    FrameworkElement const& el,
    double size,
    winrt::Windows::Foundation::IInspectable const& origFontSize,
    winrt::Windows::Foundation::IInspectable const& origMinWidth) {
    if (!el) {
        return;
    }

    if (FrameworkElement tbEl = FindChildByName(el, L"InnerTextBlock")) {
        if (auto tb = tbEl.try_as<Controls::TextBlock>()) {
            if (size > 0) {
                tb.FontSize(size);
                el.MinWidth(size);
            } else {
                RestoreLocalProperty(tb, Controls::TextBlock::FontSizeProperty(),
                                     origFontSize);
                RestoreLocalProperty(el, FrameworkElement::MinWidthProperty(),
                                     origMinWidth);
            }
        }
    }
}

void RestoreVolumeLayout(TrackedVolumeContent& tracked) {
    UnregisterTrackedCallbacks(tracked);

    auto containerGrid = tracked.containerGrid.get();
    if (!containerGrid) {
        return;
    }

    auto subBlock = tracked.subBlock.get();
    if (!subBlock) {
        if (FrameworkElement child =
                FindChildByName(containerGrid, L"VolumePercentageSubBlock")) {
            subBlock = child.try_as<Controls::TextBlock>();
        }
    }

    if (subBlock) {
        uint32_t index = 0;
        if (containerGrid.Children().IndexOf(subBlock, index)) {
            containerGrid.Children().RemoveAt(index);
        }
        tracked.subBlock = nullptr;
    }

    if (!tracked.isCustomLayoutConfigured) {
        return;
    }

    containerGrid.ColumnDefinitions().Clear();

    if (tracked.hasIconOffset) {
        if (auto base = tracked.baseElement.get()) {
            RestoreLocalProperty(base, FrameworkElement::MarginProperty(),
                                 tracked.origBaseMargin);
        }
        if (auto underlay = tracked.underlayElement.get()) {
            RestoreLocalProperty(underlay, FrameworkElement::MarginProperty(),
                                 tracked.origUnderlayMargin);
        }
        tracked.hasIconOffset = false;
    }

    if (auto base = tracked.baseElement.get()) {
        if (tracked.isBaseVisuallyHidden) {
            RestoreLocalProperty(base, UIElement::OpacityProperty(),
                                 tracked.origBaseOpacity);
            RestoreLocalProperty(base, FrameworkElement::WidthProperty(),
                                 tracked.origBaseWidth);
            RestoreLocalProperty(base, FrameworkElement::MaxWidthProperty(),
                                 tracked.origBaseMaxWidth);
            RestoreLocalProperty(base, UIElement::IsHitTestVisibleProperty(),
                                 tracked.origBaseIsHitTestVisible);
            tracked.isBaseVisuallyHidden = false;
        }
        RestoreLocalProperty(base, FrameworkElement::MinWidthProperty(),
                             tracked.origBaseMinWidth);
        RestoreLocalProperty(base, UIElement::VisibilityProperty(),
                             tracked.origBaseVisibility);
        RestoreLocalProperty(base,
                             FrameworkElement::HorizontalAlignmentProperty(),
                             tracked.origBaseAlignment);
        RestoreLocalProperty(base, Controls::Grid::ColumnProperty(),
                             tracked.origBaseColumn);
        if (FrameworkElement tbEl = FindChildByName(base, L"InnerTextBlock")) {
            if (auto tb = tbEl.try_as<Controls::TextBlock>()) {
                tb.ClearValue(Controls::TextBlock::TextAlignmentProperty());
                tb.ClearValue(FrameworkElement::HorizontalAlignmentProperty());
                RestoreLocalProperty(tb, Controls::TextBlock::FontSizeProperty(),
                                     tracked.origBaseFontSize);
                if (tracked.hasCustomForegroundApplied) {
                    RestoreLocalProperty(
                        tb, Controls::TextBlock::ForegroundProperty(),
                        tracked.origBaseForeground);
                    tracked.origBaseForeground = nullptr;
                }
            }
        }
    }
    if (auto underlay = tracked.underlayElement.get()) {
        RestoreLocalProperty(underlay, FrameworkElement::MinWidthProperty(),
                             tracked.origUnderlayMinWidth);
        RestoreLocalProperty(underlay, UIElement::VisibilityProperty(),
                             tracked.origUnderlayVisibility);
        RestoreLocalProperty(underlay,
                             FrameworkElement::HorizontalAlignmentProperty(),
                             tracked.origUnderlayAlignment);
        RestoreLocalProperty(underlay, Controls::Grid::ColumnProperty(),
                             tracked.origUnderlayColumn);
        if (FrameworkElement tbEl =
                FindChildByName(underlay, L"InnerTextBlock")) {
            if (auto tb = tbEl.try_as<Controls::TextBlock>()) {
                tb.ClearValue(Controls::TextBlock::TextAlignmentProperty());
                tb.ClearValue(FrameworkElement::HorizontalAlignmentProperty());
                RestoreLocalProperty(tb, Controls::TextBlock::FontSizeProperty(),
                                     tracked.origUnderlayFontSize);
                if (tracked.hasCustomForegroundApplied) {
                    RestoreLocalProperty(
                        tb, Controls::TextBlock::ForegroundProperty(),
                        tracked.origUnderlayForeground);
                    tracked.origUnderlayForeground = nullptr;
                }
            }
        }
    }
    tracked.hasCustomForegroundApplied = false;

    RestoreLocalProperty(containerGrid,
                         FrameworkElement::HorizontalAlignmentProperty(),
                         tracked.origContainerGridAlignment);
    RestoreLocalProperty(containerGrid, Controls::Grid::ColumnSpacingProperty(),
                         tracked.origContainerGridColumnSpacing);
    if (auto tic = tracked.textIconContent.get()) {
        RestoreLocalProperty(tic,
                             FrameworkElement::HorizontalAlignmentProperty(),
                             tracked.origTextIconContentAlignment);
    }

    tracked.hasTextOffset = false;
    tracked.lastDualBoxMode = false;
    tracked.lastNativeGlyph = false;
    tracked.isCustomLayoutConfigured = false;
}

void RestoreAllVolumeLayouts() {
    if (g_autoRevokerList) {
        g_autoRevokerList->clear();
    }
    if (g_trackedVolumeContents) {
        for (auto& tracked : *g_trackedVolumeContents) {
            UnregisterTrackedCallbacks(tracked);
        }
        for (auto& tracked : *g_trackedVolumeContents) {
            RestoreVolumeLayout(tracked);
        }
    }
}

void SyncSubBlockFontFamily(Controls::TextBlock const& subBlock) {
    if (!subBlock) {
        return;
    }
    PCWSTR fontSetting = g_settings.customFontFamily.get();
    std::wstring_view fontName = fontSetting ? fontSetting : L"";
    while (!fontName.empty() && iswspace(fontName.front())) {
        fontName.remove_prefix(1);
    }
    while (!fontName.empty() && iswspace(fontName.back())) {
        fontName.remove_suffix(1);
    }

    if (!fontName.empty()) {
        std::wstring fontChain =
            std::wstring(fontName) + L", Segoe UI Variable Text, Segoe UI";
        subBlock.FontFamily(Media::FontFamily(fontChain));
        return;
    }

    subBlock.ClearValue(Controls::TextBlock::FontFamilyProperty());
}

double GetSubBlockFontSize(Controls::TextBlock const& source) {
    if (g_settings.fontSize > 0) {
        return g_settings.fontSize;
    }
    // With iconSize set, the mod owns the source value - don't copy it.
    if (g_settings.iconSize <= 0 && source) {
        double sourceSize = source.FontSize();
        if (std::abs(sourceSize - kDefaultIconFontSize) > 0.01) {
            return sourceSize; // Customized, e.g. by Taskbar Styler.
        }
    }
    return 12.0;
}

void SyncSubBlockFontSize(Controls::TextBlock const& subBlock,
                          Controls::TextBlock const& source) {
    if (!subBlock) {
        return;
    }
    subBlock.FontSize(GetSubBlockFontSize(source));
}

void SyncVolumeColors(TrackedVolumeContent& tracked) {
    static thread_local bool s_isSyncingColors = false;
    if (s_isSyncingColors || g_unloading) {
        return;
    }
    struct SyncGuard {
        bool& flag;
        explicit SyncGuard(bool& f) : flag(f) { flag = true; }
        ~SyncGuard() { flag = false; }
    } guard(s_isSyncingColors);

    auto subBlock = tracked.subBlock.get();
    auto baseElement = tracked.baseElement.get();
    auto underlayElement = tracked.underlayElement.get();

    Controls::TextBlock baseTb = nullptr;
    if (baseElement) {
        if (FrameworkElement tbEl =
                FindChildByName(baseElement, L"InnerTextBlock")) {
            baseTb = tbEl.try_as<Controls::TextBlock>();
        }
    }

    Controls::TextBlock underlayTb = nullptr;
    if (underlayElement) {
        if (FrameworkElement tbEl =
                FindChildByName(underlayElement, L"InnerTextBlock")) {
            underlayTb = tbEl.try_as<Controls::TextBlock>();
        }
    }

    bool useCustomModColor = false;
    winrt::Windows::UI::Color customColor{};
    if (g_isMuted && g_settings.hasMuteTextColor) {
        useCustomModColor = true;
        customColor = g_settings.muteTextColor;
    } else if (g_settings.hasTextColor) {
        useCustomModColor = true;
        customColor = g_settings.textColor;
    }

    if (useCustomModColor) {
        if (!tracked.hasCustomForegroundApplied) {
            if (baseTb) {
                tracked.origBaseForeground = baseTb.ReadLocalValue(
                    Controls::TextBlock::ForegroundProperty());
            }
            if (underlayTb) {
                tracked.origUnderlayForeground = underlayTb.ReadLocalValue(
                    Controls::TextBlock::ForegroundProperty());
            }
            tracked.hasCustomForegroundApplied = true;
        }

        auto applyBrushIfChanged = [](Controls::TextBlock const& tb,
                                      winrt::Windows::UI::Color targetColor) {
            if (!tb) {
                return;
            }
            if (auto brush = tb.Foreground().try_as<Media::SolidColorBrush>()) {
                if (brush.Color() == targetColor) {
                    return;
                }
            }
            tb.Foreground(Media::SolidColorBrush(targetColor));
        };

        applyBrushIfChanged(subBlock, customColor);
        applyBrushIfChanged(baseTb, customColor);
        applyBrushIfChanged(underlayTb, customColor);
        return;
    }

    if (tracked.hasCustomForegroundApplied) {
        if (baseTb) {
            RestoreLocalProperty(baseTb,
                                 Controls::TextBlock::ForegroundProperty(),
                                 tracked.origBaseForeground);
            tracked.origBaseForeground = nullptr;
        }
        if (underlayTb) {
            RestoreLocalProperty(underlayTb,
                                 Controls::TextBlock::ForegroundProperty(),
                                 tracked.origUnderlayForeground);
            tracked.origUnderlayForeground = nullptr;
        }
        if (subBlock) {
            subBlock.ClearValue(Controls::TextBlock::ForegroundProperty());
            if (baseTb) {
                Data::Binding foregroundBinding;
                foregroundBinding.Source(baseTb);
                foregroundBinding.Path(PropertyPath(L"Foreground"));
                subBlock.SetBinding(Controls::TextBlock::ForegroundProperty(),
                                    foregroundBinding);
            }
        }
        tracked.hasCustomForegroundApplied = false;
    }
}

void BindSubBlockTextStyle(TrackedVolumeContent& tracked,
                           Controls::TextBlock const& subBlock,
                           Controls::TextBlock const& source) {
    if (source &&
        subBlock.ReadLocalValue(Controls::TextBlock::FontWeightProperty()) ==
            DependencyProperty::UnsetValue()) {
        Data::Binding weightBinding;
        weightBinding.Source(source);
        weightBinding.Path(PropertyPath(L"FontWeight"));
        subBlock.SetBinding(Controls::TextBlock::FontWeightProperty(),
                            weightBinding);
    }

    if (source && !tracked.hasCustomForegroundApplied &&
        subBlock.ReadLocalValue(Controls::TextBlock::ForegroundProperty()) ==
            DependencyProperty::UnsetValue()) {
        Data::Binding foregroundBinding;
        foregroundBinding.Source(source);
        foregroundBinding.Path(PropertyPath(L"Foreground"));
        subBlock.SetBinding(Controls::TextBlock::ForegroundProperty(),
                            foregroundBinding);
    }

    SyncSubBlockFontSize(subBlock, source);

    auto tic = tracked.textIconContent.get();

    if (tracked.fontSizeCallbackToken == 0 ||
        tracked.foregroundCallbackToken == 0 ||
        tracked.observedInnerTextBlock.get() != source) {
        if (auto prevSource = tracked.observedInnerTextBlock.get()) {
            if (tracked.fontSizeCallbackToken != 0) {
                try {
                    prevSource.UnregisterPropertyChangedCallback(
                        Controls::TextBlock::FontSizeProperty(),
                        tracked.fontSizeCallbackToken);
                } catch (winrt::hresult_error const& ex) {
                    Wh_Log(L"Error unregistering font size callback: %08X",
                           ex.code());
                }
                tracked.fontSizeCallbackToken = 0;
            }
            if (tracked.foregroundCallbackToken != 0) {
                try {
                    prevSource.UnregisterPropertyChangedCallback(
                        Controls::TextBlock::ForegroundProperty(),
                        tracked.foregroundCallbackToken);
                } catch (winrt::hresult_error const& ex) {
                    Wh_Log(L"Error unregistering foreground callback: %08X",
                           ex.code());
                }
                tracked.foregroundCallbackToken = 0;
            }
        }

        tracked.observedInnerTextBlock = source;
        if (source) {
            try {
                tracked.fontSizeCallbackToken =
                    source.RegisterPropertyChangedCallback(
                        Controls::TextBlock::FontSizeProperty(),
                        [subBlockWeak = winrt::make_weak(subBlock)](
                            DependencyObject const& sender,
                            DependencyProperty const&) {
                            if (auto tb = sender.try_as<Controls::TextBlock>()) {
                                if (auto sub = subBlockWeak.get()) {
                                    SyncSubBlockFontSize(sub, tb);
                                }
                            }
                        });
            } catch (winrt::hresult_error const& ex) {
                Wh_Log(L"Error registering font size callback: %08X", ex.code());
                tracked.fontSizeCallbackToken = 0;
            }

            if (tic) {
                try {
                    tracked.foregroundCallbackToken =
                        source.RegisterPropertyChangedCallback(
                            Controls::TextBlock::ForegroundProperty(),
                            [ticWeak = winrt::make_weak(tic)](
                                DependencyObject const&,
                                DependencyProperty const&) {
                                SafeXamlCall([ticWeak] {
                                    if (g_unloading) {
                                        return;
                                    }
                                    if (auto el = ticWeak.get()) {
                                        if (TrackedVolumeContent* t =
                                                FindTrackedVolumeContent(el)) {
                                            SyncVolumeColors(*t);
                                        }
                                    }
                                });
                            });
                } catch (winrt::hresult_error const& ex) {
                    Wh_Log(L"Error registering foreground callback: %08X",
                           ex.code());
                    tracked.foregroundCallbackToken = 0;
                }
            }
        }
    }

    SyncSubBlockFontFamily(subBlock);
    SyncVolumeColors(tracked);
}

Controls::TextBlock GetOrCreateSubBlock(TrackedVolumeContent& tracked,
                                        Controls::Grid const& containerGrid,
                                        FrameworkElement const& baseElement) {
    Controls::TextBlock subBlock = nullptr;
    if (auto existingSubBlock = tracked.subBlock.get()) {
        subBlock = std::move(existingSubBlock);
    } else {
        FrameworkElement child =
            FindChildByName(containerGrid, L"VolumePercentageSubBlock");
        if (child) {
            subBlock = child.try_as<Controls::TextBlock>();
        }
    }

    if (!subBlock) {
        subBlock = Controls::TextBlock();
        subBlock.Name(L"VolumePercentageSubBlock");
        subBlock.VerticalAlignment(VerticalAlignment::Center);
        SyncSubBlockFontFamily(subBlock);
        SyncSubBlockFontSize(subBlock, nullptr);

        containerGrid.Children().Append(subBlock);
        tracked.subBlock = subBlock;
    }

    FrameworkElement textBlockEl =
        FindChildByName(baseElement, L"InnerTextBlock");
    if (textBlockEl) {
        if (auto innerTextBlock = textBlockEl.try_as<Controls::TextBlock>()) {
            BindSubBlockTextStyle(tracked, subBlock, innerTextBlock);
        }
    } else {
        SyncSubBlockFontSize(subBlock, nullptr);
        SyncSubBlockFontFamily(subBlock);
    }

    return subBlock;
}

void UpdateSubBlockContent(Controls::TextBlock const& subBlock,
                           bool isMuted,
                           float volumeLevel) {
    if (!subBlock) {
        return;
    }

    bool applyMuteCue =
        isMuted && g_settings.muteStyle == MuteStyle::currentVolume;

    if (applyMuteCue) {
        bool doStrikethrough =
            g_settings.muteTextCue == MuteTextCue::strikethrough ||
            g_settings.muteTextCue == MuteTextCue::strikethroughAndDimmed;
        bool doDim =
            g_settings.muteTextCue == MuteTextCue::dimmed ||
            g_settings.muteTextCue == MuteTextCue::strikethroughAndDimmed;

        subBlock.TextDecorations(
            doStrikethrough
                ? winrt::Windows::UI::Text::TextDecorations::Strikethrough
                : winrt::Windows::UI::Text::TextDecorations::None);
        subBlock.Opacity(
            doDim ? (static_cast<double>(g_settings.muteOpacity) / 100.0)
                  : 1.0);
    } else {
        subBlock.TextDecorations(
            winrt::Windows::UI::Text::TextDecorations::None);
        subBlock.Opacity(1.0);
    }

    if (isMuted && g_settings.muteStyle != MuteStyle::currentVolume) {
        if (g_settings.muteStyle == MuteStyle::emoji) {
            double effectiveIconSize = (g_settings.iconSize > 0)
                                           ? g_settings.iconSize
                                           : kDefaultIconFontSize;
            subBlock.Text(L"");
            subBlock.Inlines().Clear();
            Documents::Run run;
            run.Text(L"\U0001F507");
            run.FontSize(effectiveIconSize);
            subBlock.Inlines().Append(run);
            return;
        }
        subBlock.Inlines().Clear();
        subBlock.Text(FormatVolumeText(volumeLevel, isMuted));
        return;
    }

    float clampedVolume =
        std::isfinite(volumeLevel) ? std::clamp(volumeLevel, 0.0f, 1.0f) : 0.0f;
    int percentage = std::clamp(
        static_cast<int>(std::lround(clampedVolume * 100.0f)), 0, 100);
    std::wstring number = std::to_wstring(percentage);

    if (g_settings.displayStyle == DisplayStyle::prefix) {
        PCWSTR prefix = g_settings.customPrefix.get();
        std::wstring rawPrefix = prefix ? prefix : L"";
        std::wstring numPart = number + L"%";
        std::wstring prefPart;

        if (g_settings.elementPosition == ElementPosition::right) {
            auto start = rawPrefix.find_first_not_of(L" \t\r\n");
            auto end = rawPrefix.find_last_not_of(L" \t\r\n");
            if (start != std::wstring::npos) {
                prefPart = L" " + rawPrefix.substr(start, end - start + 1);
            }
        } else {
            prefPart = rawPrefix;
        }

        subBlock.Text(L"");
        subBlock.Inlines().Clear();

        Documents::Run prefRun;
        prefRun.Text(prefPart);
        if (g_settings.prefixSize > 0) {
            prefRun.FontSize(g_settings.prefixSize);
        }

        Documents::Run volRun;
        volRun.Text(numPart);
        if (g_settings.fontSize > 0) {
            volRun.FontSize(g_settings.fontSize);
        }

        if (g_settings.elementPosition == ElementPosition::right) {
            subBlock.Inlines().Append(volRun);
            subBlock.Inlines().Append(prefRun);
        } else {
            subBlock.Inlines().Append(prefRun);
            subBlock.Inlines().Append(volRun);
        }
        return;
    }

    if (g_settings.displayStyle == DisplayStyle::emoji) {
        double effectiveIconSize = (g_settings.iconSize > 0)
                                       ? g_settings.iconSize
                                       : kDefaultIconFontSize;
        std::wstring numPart = number + L"%";
        std::wstring emojiPart =
            (isMuted && g_settings.muteStyle == MuteStyle::currentVolume)
                ? L"\U0001F507"
                : L"\U0001F50A";

        subBlock.Text(L"");
        subBlock.Inlines().Clear();

        Documents::Run emojiRun;
        emojiRun.Text(emojiPart);
        emojiRun.FontSize(effectiveIconSize);

        Documents::Run volRun;
        volRun.Text(numPart);
        if (g_settings.fontSize > 0) {
            volRun.FontSize(g_settings.fontSize);
        }

        Documents::Run spaceRun;
        spaceRun.Text(L" ");
        if (g_settings.fontSize > 0) {
            spaceRun.FontSize(g_settings.fontSize);
        }

        if (g_settings.elementPosition == ElementPosition::left) {
            subBlock.Inlines().Append(emojiRun);
            subBlock.Inlines().Append(spaceRun);
            subBlock.Inlines().Append(volRun);
        } else {
            subBlock.Inlines().Append(volRun);
            subBlock.Inlines().Append(spaceRun);
            subBlock.Inlines().Append(emojiRun);
        }
        return;
    }

    subBlock.Inlines().Clear();
    subBlock.Text(FormatVolumeText(volumeLevel, isMuted));
}

void MeasureMaxContainerWidth(Controls::Grid const& containerGrid,
                              Controls::TextBlock const& subBlock,
                              bool useNativeGlyph) {
    if (useNativeGlyph || !containerGrid || !subBlock) {
        return;
    }
    try {
        auto measureCandidate = [&](float vol, bool muted) {
            UpdateSubBlockContent(subBlock, muted, vol);
            containerGrid.Measure(
                winrt::Windows::Foundation::Size{1000.0f, 1000.0f});
            double candWidth =
                static_cast<double>(containerGrid.DesiredSize().Width) + 6.0;
            if (candWidth > g_maxObservedWidth) {
                g_maxObservedWidth = candWidth;
            }
        };
        measureCandidate(1.0f, false);
        measureCandidate(0.0f, true);
    } catch (...) {
        Wh_Log(L"MeasureMaxContainerWidth error: %08X", winrt::to_hresult());
    }
    UpdateSubBlockContent(subBlock, g_isMuted, g_volumeLevel);
    ApplyVolumeIconViewsWidth();
}

void SetupVolumeLayout(FrameworkElement const& textIconContent) {
    if (g_unloading) {
        return;
    }

    FrameworkElement containerEl =
        FindChildByName(textIconContent, L"ContainerGrid");
    if (!containerEl) {
        return;
    }
    auto containerGrid = containerEl.try_as<Controls::Grid>();
    if (!containerGrid) {
        return;
    }

    FrameworkElement baseElement = FindChildByName(containerGrid, L"Base");
    if (!baseElement) {
        return;
    }
    FrameworkElement underlayElement =
        FindChildByName(containerGrid, L"Underlay");

    PruneTrackedVolumeContents();

    TrackedVolumeContent* tracked = FindTrackedVolumeContent(textIconContent);
    if (!tracked) {
        if (!g_trackedVolumeContents) {
            g_trackedVolumeContents.emplace();
        }
        TrackedVolumeContent newTracked;
        newTracked.textIconContent = textIconContent;
        newTracked.containerGrid = containerGrid;
        newTracked.baseElement = baseElement;
        newTracked.underlayElement = underlayElement;
        g_trackedVolumeContents->push_back(std::move(newTracked));
        tracked = &g_trackedVolumeContents->back();
    } else {
        tracked->containerGrid = containerGrid;
        tracked->baseElement = baseElement;
        tracked->underlayElement = underlayElement;
    }

    auto applyLayout = [](FrameworkElement const& el, int col, Visibility vis) {
        if (el) {
            el.Visibility(vis);
            el.HorizontalAlignment(HorizontalAlignment::Center);
            Controls::Grid::SetColumn(el, col);
        }
    };

    if (!tracked->isCustomLayoutConfigured) {
        if (auto base = tracked->baseElement.get()) {
            tracked->origBaseVisibility =
                base.ReadLocalValue(UIElement::VisibilityProperty());
            tracked->origBaseAlignment = base.ReadLocalValue(
                FrameworkElement::HorizontalAlignmentProperty());
            tracked->origBaseColumn =
                base.ReadLocalValue(Controls::Grid::ColumnProperty());
            tracked->origBaseMinWidth =
                base.ReadLocalValue(FrameworkElement::MinWidthProperty());
            tracked->origBaseOpacity =
                base.ReadLocalValue(UIElement::OpacityProperty());
            tracked->origBaseWidth =
                base.ReadLocalValue(FrameworkElement::WidthProperty());
            tracked->origBaseMaxWidth =
                base.ReadLocalValue(FrameworkElement::MaxWidthProperty());
            tracked->origBaseIsHitTestVisible =
                base.ReadLocalValue(UIElement::IsHitTestVisibleProperty());
            if (FrameworkElement tbEl = FindChildByName(base, L"InnerTextBlock")) {
                tracked->origBaseFontSize =
                    tbEl.ReadLocalValue(Controls::TextBlock::FontSizeProperty());
            }
        }
        if (auto underlay = tracked->underlayElement.get()) {
            tracked->origUnderlayVisibility =
                underlay.ReadLocalValue(UIElement::VisibilityProperty());
            tracked->origUnderlayAlignment = underlay.ReadLocalValue(
                FrameworkElement::HorizontalAlignmentProperty());
            tracked->origUnderlayColumn =
                underlay.ReadLocalValue(Controls::Grid::ColumnProperty());
            tracked->origUnderlayMinWidth =
                underlay.ReadLocalValue(FrameworkElement::MinWidthProperty());
            if (FrameworkElement tbEl =
                    FindChildByName(underlay, L"InnerTextBlock")) {
                tracked->origUnderlayFontSize = tbEl.ReadLocalValue(
                    Controls::TextBlock::FontSizeProperty());
            }
        }
        tracked->origContainerGridAlignment = containerGrid.ReadLocalValue(
            FrameworkElement::HorizontalAlignmentProperty());
        tracked->origContainerGridColumnSpacing = containerGrid.ReadLocalValue(
            Controls::Grid::ColumnSpacingProperty());
        tracked->origTextIconContentAlignment = textIconContent.ReadLocalValue(
            FrameworkElement::HorizontalAlignmentProperty());
    }

    if (GetContainerWidth() > 0) {
        containerGrid.HorizontalAlignment(HorizontalAlignment::Center);
        textIconContent.HorizontalAlignment(HorizontalAlignment::Center);
    }

    if (g_settings.iconVerticalOffset != 0) {
        if (!tracked->hasIconOffset) {
            tracked->origBaseMargin =
                baseElement.ReadLocalValue(FrameworkElement::MarginProperty());
            if (underlayElement) {
                tracked->origUnderlayMargin = underlayElement.ReadLocalValue(
                    FrameworkElement::MarginProperty());
            }
            tracked->hasIconOffset = true;
        }
        double off = static_cast<double>(g_settings.iconVerticalOffset);
        baseElement.Margin(Thickness{0, off, 0, -off});
        if (underlayElement) {
            underlayElement.Margin(Thickness{0, off, 0, -off});
        }
    } else if (tracked->hasIconOffset) {
        RestoreLocalProperty(baseElement, FrameworkElement::MarginProperty(),
                             tracked->origBaseMargin);
        RestoreLocalProperty(underlayElement,
                             FrameworkElement::MarginProperty(),
                             tracked->origUnderlayMargin);
        tracked->hasIconOffset = false;
    }

    Controls::TextBlock subBlock =
        GetOrCreateSubBlock(*tracked, containerGrid, baseElement);

    if (g_settings.verticalOffset != 0) {
        double off = static_cast<double>(g_settings.verticalOffset);
        subBlock.Margin(Thickness{0, off, 0, -off});
        tracked->hasTextOffset = true;
    } else if (tracked->hasTextOffset) {
        subBlock.ClearValue(FrameworkElement::MarginProperty());
        tracked->hasTextOffset = false;
    }

    ApplyIconFontSize(baseElement, g_settings.iconSize,
                      tracked->origBaseFontSize, tracked->origBaseMinWidth);
    ApplyIconFontSize(underlayElement, g_settings.iconSize,
                      tracked->origUnderlayFontSize,
                      tracked->origUnderlayMinWidth);

    bool isDualBoxRequested = IsDualBoxStyle();
    bool isMuteDualBox = isDualBoxRequested && g_isMuted &&
                         (g_settings.muteStyle == MuteStyle::currentVolume ||
                          g_settings.muteStyle == MuteStyle::glyphText ||
                          g_settings.muteStyle == MuteStyle::glyphZero);
    bool showDualBox = isDualBoxRequested && (!g_isMuted || isMuteDualBox);

    bool useNativeGlyph =
        g_isMuted && g_settings.muteStyle == MuteStyle::glyph;

    if (tracked->isCustomLayoutConfigured &&
        tracked->layoutSettingsGeneration == g_settingsGeneration &&
        tracked->lastDualBoxMode == showDualBox &&
        tracked->lastNativeGlyph == useNativeGlyph) {
        if (!useNativeGlyph) {
            if (auto subBlock = tracked->subBlock.get()) {
                UpdateSubBlockContent(subBlock, g_isMuted, g_volumeLevel);
            }
        }
        SyncVolumeColors(*tracked);
        return;
    }

    if (!showDualBox) {
        containerGrid.ColumnDefinitions().Clear();
        containerGrid.ColumnSpacing(0.0);

        if (useNativeGlyph) {
            if (tracked->isBaseVisuallyHidden) {
                RestoreLocalProperty(baseElement, UIElement::OpacityProperty(),
                                     tracked->origBaseOpacity);
                RestoreLocalProperty(baseElement, FrameworkElement::WidthProperty(),
                                     tracked->origBaseWidth);
                RestoreLocalProperty(baseElement,
                                     FrameworkElement::MaxWidthProperty(),
                                     tracked->origBaseMaxWidth);
                RestoreLocalProperty(baseElement,
                                     UIElement::IsHitTestVisibleProperty(),
                                     tracked->origBaseIsHitTestVisible);
                tracked->isBaseVisuallyHidden = false;
            }

            subBlock.Text(L"");
            subBlock.Visibility(Visibility::Collapsed);
            if (FrameworkElement textBlockEl =
                    FindChildByName(baseElement, L"InnerTextBlock")) {
                if (auto innerTextBlock =
                        textBlockEl.try_as<Controls::TextBlock>()) {
                    innerTextBlock.TextAlignment(TextAlignment::Center);
                    innerTextBlock.HorizontalAlignment(
                        HorizontalAlignment::Center);
                }
            }
            if (FrameworkElement underlayTextBlockEl =
                    FindChildByName(underlayElement, L"InnerTextBlock")) {
                if (auto underlayTextBlock =
                        underlayTextBlockEl.try_as<Controls::TextBlock>()) {
                    underlayTextBlock.TextAlignment(TextAlignment::Center);
                    underlayTextBlock.HorizontalAlignment(
                        HorizontalAlignment::Center);
                }
            }

            applyLayout(baseElement, 0, Visibility::Visible);
            applyLayout(underlayElement, 0, Visibility::Visible);
        } else {
            UpdateSubBlockContent(subBlock, g_isMuted, g_volumeLevel);
            subBlock.HorizontalAlignment(HorizontalAlignment::Center);
            subBlock.Visibility(Visibility::Visible);
            Controls::Grid::SetColumn(subBlock, 0);

            // Keep baseElement visible so WinUI theme updates and foreground callbacks
            // propagate to InnerTextBlock, but visually hide it.
            tracked->isBaseVisuallyHidden = true;
            baseElement.Visibility(Visibility::Visible);
            baseElement.Opacity(0.0);
            baseElement.Width(0.0);
            baseElement.MaxWidth(0.0);
            baseElement.IsHitTestVisible(false);
            Controls::Grid::SetColumn(baseElement, 0);

            applyLayout(underlayElement, 0, Visibility::Collapsed);
        }

        MeasureMaxContainerWidth(containerGrid, subBlock, useNativeGlyph);

        tracked->lastDualBoxMode = false;
        tracked->lastNativeGlyph = useNativeGlyph;
        tracked->layoutSettingsGeneration = g_settingsGeneration;
        tracked->isCustomLayoutConfigured = true;
        SyncVolumeColors(*tracked);
        return;
    }

    if (tracked->isBaseVisuallyHidden) {
        RestoreLocalProperty(baseElement, UIElement::OpacityProperty(),
                             tracked->origBaseOpacity);
        RestoreLocalProperty(baseElement, FrameworkElement::WidthProperty(),
                             tracked->origBaseWidth);
        RestoreLocalProperty(baseElement, FrameworkElement::MaxWidthProperty(),
                             tracked->origBaseMaxWidth);
        RestoreLocalProperty(baseElement, UIElement::IsHitTestVisibleProperty(),
                             tracked->origBaseIsHitTestVisible);
        tracked->isBaseVisuallyHidden = false;
    }

    if (containerGrid.ColumnDefinitions().Size() < 2) {
        containerGrid.ColumnDefinitions().Clear();
        Controls::ColumnDefinition col0, col1;
        col0.Width(GridLength{1.0, GridUnitType::Auto});
        col1.Width(GridLength{1.0, GridUnitType::Auto});
        containerGrid.ColumnDefinitions().Append(col0);
        containerGrid.ColumnDefinitions().Append(col1);
    }

    double spacing = (g_settings.iconSpacing < 0)
                         ? 4.0
                         : static_cast<double>(g_settings.iconSpacing);
    containerGrid.ColumnSpacing(spacing);

    if (g_settings.elementPosition == ElementPosition::left) {
        applyLayout(baseElement, 0, Visibility::Visible);
        applyLayout(underlayElement, 0, Visibility::Visible);

        UpdateSubBlockContent(subBlock, g_isMuted, g_volumeLevel);
        subBlock.HorizontalAlignment(HorizontalAlignment::Left);
        subBlock.Visibility(Visibility::Visible);
        Controls::Grid::SetColumn(subBlock, 1);
    } else {
        UpdateSubBlockContent(subBlock, g_isMuted, g_volumeLevel);
        subBlock.HorizontalAlignment(HorizontalAlignment::Right);
        subBlock.Visibility(Visibility::Visible);
        Controls::Grid::SetColumn(subBlock, 0);

        applyLayout(baseElement, 1, Visibility::Visible);
        applyLayout(underlayElement, 1, Visibility::Visible);
    }

    MeasureMaxContainerWidth(containerGrid, subBlock, false);

    tracked->lastDualBoxMode = true;
    tracked->lastNativeGlyph = false;
    tracked->layoutSettingsGeneration = g_settingsGeneration;
    tracked->isCustomLayoutConfigured = true;
    SyncVolumeColors(*tracked);
}

void UpdateAllVolumeLayouts() {
    PruneTrackedVolumeContents();

    if (!g_trackedVolumeContents) {
        return;
    }

    std::vector<FrameworkElement> targets;
    targets.reserve(g_trackedVolumeContents->size());
    for (auto& tracked : *g_trackedVolumeContents) {
        if (auto textIconContent = tracked.textIconContent.get()) {
            targets.push_back(textIconContent);
        }
    }

    for (auto const& textIconContent : targets) {
        SetupVolumeLayout(textIconContent);
    }
}

bool IsVolumeTextIconContent(FrameworkElement const& textIconContent) {
    FrameworkElement container =
        FindChildByName(textIconContent, L"ContainerGrid");
    if (!container) {
        return false;
    }

    if (FindChildByName(container, L"VolumePercentageSubBlock")) {
        return true;
    }

    FrameworkElement baseChild = FindChildByName(container, L"Base");
    if (!baseChild) {
        return false;
    }

    auto textBlock = FindChildByName(baseChild, L"InnerTextBlock")
                         .try_as<Controls::TextBlock>();
    if (!textBlock) {
        return false;
    }

    std::wstring text{textBlock.Text()};
    if (!g_volumeText.empty() && text == g_volumeText) {
        return true;
    }
    if (!text.empty()) {
        wchar_t ch = text[0];
        return ch == L'\uE74F' || ch == L'\uEA85' || ch == L'\uEBC5' ||
               (ch >= L'\uE992' && ch <= L'\uE995');
    }

    return false;
}

bool IsVolumeIconViewLookupPending(FrameworkElement const& textIconContent) {
    if (g_unloading || g_volumeText.empty()) {
        return false;
    }

    return g_volumeTextChanged || !FindTrackedVolumeContent(textIconContent);
}

using TextIconContentViewModel_SetText_t = void(WINAPI*)(void*, winrt::hstring*);
TextIconContentViewModel_SetText_t TextIconContentViewModel_BaseText_Original;
TextIconContentViewModel_SetText_t
    TextIconContentViewModel_UnderlayText_Original;

void RefreshVolumeIcons();

void LookUpVolumeIconView(FrameworkElement const& textIconContent) {
    if (!IsVolumeTextIconContent(textIconContent)) {
        return;
    }

    auto iconView =
        GetParentElementByClassName(textIconContent, L"SystemTray.IconView");
    if (!iconView) {
        Wh_Log(L"Failed to get SystemTray.IconView");
        return;
    }

    bool wasEmpty =
        !g_trackedVolumeContents || g_trackedVolumeContents->empty();

    g_volumeTextChanged = false;

    RememberVolumeIconView(iconView);

    if (!g_autoRevokerList) {
        g_autoRevokerList.emplace();
    }

    g_autoRevokerList->emplace_back();
    auto autoRevokerIt = g_autoRevokerList->end();
    --autoRevokerIt;

    *autoRevokerIt = iconView.LayoutUpdated(
        winrt::auto_revoke_t{},
        [autoRevokerIt, wasEmpty,
         textIconContentWeak = winrt::make_weak(textIconContent)](
            winrt::Windows::Foundation::IInspectable const&,
            winrt::Windows::Foundation::IInspectable const&) mutable {
            const bool wasEmptyLocal = wasEmpty;
            auto textIconContentWeakLocal = std::move(textIconContentWeak);
            if (g_autoRevokerList) {
                g_autoRevokerList->erase(autoRevokerIt);
            }

            SafeXamlCall([wasEmptyLocal, textIconContentWeakLocal] {
                if (auto textIconContent = textIconContentWeakLocal.get()) {
                    SetupVolumeLayout(textIconContent);
                }
                ApplyVolumeIconViewsWidth();
                if (wasEmptyLocal && IsDualBoxStyle()) {
                    RefreshVolumeIcons();
                }
            });
        });
}

using VolumeSystemTrayIconDataModel_UpdateVolume_t =
    void(WINAPI*)(void*, float, bool, winrt::hstring*);
VolumeSystemTrayIconDataModel_UpdateVolume_t
    VolumeSystemTrayIconDataModel_UpdateVolume_Original;

using VolumeSystemTrayIconDataModel_get_CurrentData_t =
    HRESULT(WINAPI*)(void*, void**);
VolumeSystemTrayIconDataModel_get_CurrentData_t
    VolumeSystemTrayIconDataModel_get_CurrentData_Original;

using VolumeSystemTrayIconDataModel_CurrentData_t =
    void*(WINAPI*)(void*, void**);
VolumeSystemTrayIconDataModel_CurrentData_t
    VolumeSystemTrayIconDataModel_CurrentData_Original;

using TextIconContentViewModel_UpdateStyles_t = void(WINAPI*)(void*, void**);
TextIconContentViewModel_UpdateStyles_t
    TextIconContentViewModel_UpdateStyles_Original;

using TextIconContent_MeasureOverride_t =
    int(WINAPI*)(void*,
                 winrt::Windows::Foundation::Size,
                 winrt::Windows::Foundation::Size*);
TextIconContent_MeasureOverride_t TextIconContent_MeasureOverride_Original;

void WINAPI VolumeSystemTrayIconDataModel_UpdateVolume_Hook(
    void* pThis,
    float volumeLevel,
    bool isMuted,
    winrt::hstring* spatialSoundName) {
    Wh_Log(L"> tid=%u volume=%.2f muted=%d", GetCurrentThreadId(), volumeLevel,
           isMuted);

    float curVolume = 0.0f;
    bool curMuted = false;
    bool stateChanged = false;

    {
        std::lock_guard<std::mutex> lock(g_volumeStateMutex);
        if (!g_hasVolumeState || g_volumeLevel != volumeLevel ||
            g_isMuted != isMuted) {
            stateChanged = true;
        }
        g_volumeLevel = volumeLevel;
        g_isMuted = isMuted;
        g_hasVolumeState = true;
        curVolume = volumeLevel;
        curMuted = isMuted;

        if (spatialSoundName) {
            g_spatialSoundName = *spatialSoundName;
        } else {
            g_spatialSoundName.clear();
        }
    }

    VolumeSystemTrayIconDataModel_UpdateVolume_Original(
        pThis, volumeLevel, isMuted, spatialSoundName);

    if (stateChanged && !g_unloading) {
        SafeXamlCall([curVolume, curMuted] {
            g_volumeText = FormatVolumeText(curVolume, curMuted);
            g_volumeTextChanged = true;
            UpdateAllVolumeLayouts();
            ApplyVolumeIconViewsWidth();
        });
    }
}

HRESULT WINAPI
VolumeSystemTrayIconDataModel_get_CurrentData_Hook(void* pThis,
                                                   void** iconData) {
    g_gettingCurrentDataModel = pThis;
    HRESULT hr = VolumeSystemTrayIconDataModel_get_CurrentData_Original(
        pThis, iconData);
    g_gettingCurrentDataModel = nullptr;
    return hr;
}

void* WINAPI VolumeSystemTrayIconDataModel_CurrentData_Hook(void* pThis,
                                                            void** iconData) {
    Wh_Log(L">");

    void* ret =
        VolumeSystemTrayIconDataModel_CurrentData_Original(pThis, iconData);

    g_volumeIconData = nullptr;
    if (g_unloading) {
        return ret;
    }

    if (iconData) {
        winrt::copy_from_abi(g_volumeIconData, *iconData);
    }

    SafeXamlCall([pThis] {
        if (g_gettingCurrentDataModel) {
            winrt::Windows::Foundation::IInspectable dataModel = nullptr;
            winrt::copy_from_abi(dataModel, g_gettingCurrentDataModel);
            if (dataModel) {
                RememberVolumeDataModel(pThis, dataModel);
            }
        }
    });

    return ret;
}

void WINAPI TextIconContentViewModel_UpdateStyles_Hook(void* pThis,
                                                       void** iconData) {
    TextIconContentViewModel_UpdateStyles_Original(pThis, iconData);

    bool hasVolumeState = false;
    float curVolume = 0.0f;
    bool curMuted = false;
    {
        std::lock_guard<std::mutex> lock(g_volumeStateMutex);
        hasVolumeState = g_hasVolumeState;
        curVolume = g_volumeLevel;
        curMuted = g_isMuted;
    }

    bool isVolume = (g_volumeIconData && iconData &&
                     *iconData == winrt::get_abi(g_volumeIconData));
    if (g_unloading || !hasVolumeState || !isVolume) {
        return;
    }

    Wh_Log(L"> tid=%u Volume view model %p", GetCurrentThreadId(), pThis);

    SafeXamlCall([pThis, curVolume, curMuted] {
        g_volumeText = FormatVolumeText(curVolume, curMuted);
        g_volumeTextChanged = true;

        if (IsDualBoxStyle()) {
            if (!g_trackedVolumeContents || g_trackedVolumeContents->empty()) {
                winrt::hstring triggerText{g_volumeText};
                TextIconContentViewModel_BaseText_Original(pThis, &triggerText);
                (void)winrt::detach_abi(triggerText);
                return;
            }
        } else {
            winrt::hstring baseText{g_volumeText};
            TextIconContentViewModel_BaseText_Original(pThis, &baseText);
            (void)winrt::detach_abi(baseText);

            winrt::hstring underlayText;
            TextIconContentViewModel_UnderlayText_Original(pThis, &underlayText);
            (void)winrt::detach_abi(underlayText);
        }

        UpdateAllVolumeLayouts();
        ApplyVolumeIconViewsWidth();
    });
}

int WINAPI TextIconContent_MeasureOverride_Hook(
    void* pThis,
    winrt::Windows::Foundation::Size size,
    winrt::Windows::Foundation::Size* resultSize) {
    int ret = TextIconContent_MeasureOverride_Original(pThis, size, resultSize);

    if (g_unloading || !pThis) {
        return ret;
    }

    try {
        FrameworkElement textIconContent = nullptr;
        static_cast<IUnknown*>(pThis)->QueryInterface(
            winrt::guid_of<FrameworkElement>(), winrt::put_abi(textIconContent));

        if (textIconContent && IsVolumeTextIconContent(textIconContent)) {
            if (resultSize && resultSize->Width > 0) {
                double measuredWithPadding =
                    static_cast<double>(resultSize->Width) + 6.0;
                if (measuredWithPadding > g_maxObservedWidth) {
                    g_maxObservedWidth = measuredWithPadding;
                    g_volumeTextChanged = true;
                    ApplyVolumeIconViewsWidth();
                }
            }

            if (IsVolumeIconViewLookupPending(textIconContent)) {
                LookUpVolumeIconView(textIconContent);
            }
        }
    } catch (const winrt::hresult_error& e) {
        Wh_Log(L"TextIconContent_MeasureOverride_Hook HRESULT error: 0x%08X",
               static_cast<unsigned>(e.code()));
    } catch (...) {
        Wh_Log(L"TextIconContent_MeasureOverride_Hook unknown exception");
    }

    return ret;
}

void RefreshVolumeIcons() {
    float volumeLevel;
    bool isMuted;
    winrt::hstring spatialSoundName;
    {
        std::lock_guard<std::mutex> lock(g_volumeStateMutex);
        if (!g_hasVolumeState) {
            return;
        }
        volumeLevel = g_volumeLevel;
        isMuted = g_isMuted;
        spatialSoundName = g_spatialSoundName;
    }

    PruneVolumeDataModels();

    std::vector<std::pair<winrt::Windows::Foundation::IInspectable, void*>>
        targets;
    targets.reserve(g_volumeDataModels.size());
    for (const auto& dataModel : g_volumeDataModels) {
        if (auto strong = dataModel.weakRef.get()) {
            targets.emplace_back(std::move(strong), dataModel.pThis);
        }
    }

    for (const auto& [strong, pThis] : targets) {
        winrt::hstring soundNameCopy{spatialSoundName};
        VolumeSystemTrayIconDataModel_UpdateVolume_Original(
            pThis, volumeLevel, isMuted, &soundNameCopy);
        (void)winrt::detach_abi(soundNameCopy);
    }
}

bool HookSystemTraySymbols(HMODULE module) {
    // SystemTray.dll, Taskbar.View.dll
    WindhawkUtils::SYMBOL_HOOK symbolHooks[] = {
        {{LR"(public: void __cdecl winrt::SystemTray::implementation::VolumeSystemTrayIconDataModel::UpdateVolume(float,bool,struct winrt::hstring))"},
         &VolumeSystemTrayIconDataModel_UpdateVolume_Original,
         VolumeSystemTrayIconDataModel_UpdateVolume_Hook},
        {{LR"(public: virtual int __cdecl winrt::impl::produce<struct winrt::SystemTray::implementation::VolumeSystemTrayIconDataModel,struct winrt::SystemTray::IIconDataModel>::get_CurrentData(void * *))"},
         &VolumeSystemTrayIconDataModel_get_CurrentData_Original,
         VolumeSystemTrayIconDataModel_get_CurrentData_Hook},
        {{LR"(public: struct winrt::SystemTray::IconData __cdecl winrt::SystemTray::implementation::VolumeSystemTrayIconDataModel::CurrentData(void))"},
         &VolumeSystemTrayIconDataModel_CurrentData_Original,
         VolumeSystemTrayIconDataModel_CurrentData_Hook},
        {{LR"(private: void __cdecl winrt::SystemTray::implementation::TextIconContentViewModel::UpdateStyles(struct winrt::SystemTray::IconData const &))"},
         &TextIconContentViewModel_UpdateStyles_Original,
         TextIconContentViewModel_UpdateStyles_Hook},
        {{LR"(public: void __cdecl winrt::SystemTray::implementation::TextIconContentViewModel::BaseText(struct winrt::hstring))"},
         &TextIconContentViewModel_BaseText_Original},
        {{LR"(public: void __cdecl winrt::SystemTray::implementation::TextIconContentViewModel::UnderlayText(struct winrt::hstring))"},
         &TextIconContentViewModel_UnderlayText_Original},
        {{LR"(public: virtual int __cdecl winrt::impl::produce<struct winrt::SystemTray::implementation::TextIconContent,struct winrt::Windows::UI::Xaml::IFrameworkElementOverrides>::MeasureOverride(struct winrt::Windows::Foundation::Size,struct winrt::Windows::Foundation::Size *))"},
         &TextIconContent_MeasureOverride_Original,
         TextIconContent_MeasureOverride_Hook},
    };

    if (!WindhawkUtils::HookSymbols(module, symbolHooks,
                                    ARRAYSIZE(symbolHooks))) {
        Wh_Log(L"HookSymbols failed");
        return false;
    }

    return true;
}

VS_FIXEDFILEINFO* GetModuleVersionInfo(HMODULE hModule, UINT* puPtrLen) {
    void* pFixedFileInfo = nullptr;
    UINT uPtrLen = 0;

    if (HRSRC hRes = FindResource(hModule, MAKEINTRESOURCE(VS_VERSION_INFO), RT_VERSION)) {
        if (HGLOBAL hGlobal = LoadResource(hModule, hRes)) {
            if (void* pData = LockResource(hGlobal)) {
                if (!VerQueryValue(pData, L"\\", &pFixedFileInfo, &uPtrLen) || uPtrLen == 0) {
                    pFixedFileInfo = nullptr;
                    uPtrLen = 0;
                }
            }
        }
    }

    if (puPtrLen) {
        *puPtrLen = uPtrLen;
    }

    return static_cast<VS_FIXEDFILEINFO*>(pFixedFileInfo);
}

HMODULE GetSystemTrayModuleHandle() {
    HMODULE module = GetModuleHandle(L"SystemTray.dll");
    if (!module) {
        module = GetModuleHandle(L"Taskbar.View.dll");
        if (module) {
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

    return module;
}

void HandleLoadedModuleIfSystemTray(HMODULE module, LPCWSTR lpLibFileName) {
    if (!g_systemTrayModuleHooked && GetSystemTrayModuleHandle() == module &&
        !g_systemTrayModuleHooked.exchange(true)) {
        Wh_Log(L"Loaded %s", lpLibFileName ? lpLibFileName : L"(null)");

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

bool TryParseColor(std::wstring_view str, winrt::Windows::UI::Color& color) {
    if (str.empty()) {
        return false;
    }
    if (str.front() == L'#') {
        str.remove_prefix(1);
    }
    if (str.length() != 6 && str.length() != 8) {
        return false;
    }
    uint32_t val = 0;
    for (wchar_t c : str) {
        val <<= 4;
        if (c >= L'0' && c <= L'9') {
            val |= static_cast<uint32_t>(c - L'0');
        } else if (c >= L'a' && c <= L'f') {
            val |= static_cast<uint32_t>(c - L'a' + 10);
        } else if (c >= L'A' && c <= L'F') {
            val |= static_cast<uint32_t>(c - L'A' + 10);
        } else {
            return false;
        }
    }
    if (str.length() == 6) {
        color.A = 255;
        color.R = static_cast<uint8_t>((val >> 16) & 0xFF);
        color.G = static_cast<uint8_t>((val >> 8) & 0xFF);
        color.B = static_cast<uint8_t>(val & 0xFF);
    } else {
        color.A = static_cast<uint8_t>((val >> 24) & 0xFF);
        color.R = static_cast<uint8_t>((val >> 16) & 0xFF);
        color.G = static_cast<uint8_t>((val >> 8) & 0xFF);
        color.B = static_cast<uint8_t>(val & 0xFF);
    }
    return true;
}

void InitVolumeStateFromCoreAudio() {
    {
        std::lock_guard<std::mutex> lock(g_volumeStateMutex);
        if (g_hasVolumeState) {
            return;
        }
    }

    winrt::com_ptr<IMMDeviceEnumerator> enumerator;
    HRESULT hr = CoCreateInstance(__uuidof(MMDeviceEnumerator), nullptr,
                                  CLSCTX_INPROC_SERVER,
                                  __uuidof(IMMDeviceEnumerator),
                                  enumerator.put_void());
    if (FAILED(hr) || !enumerator) {
        return;
    }

    winrt::com_ptr<IMMDevice> defaultDevice;
    hr = enumerator->GetDefaultAudioEndpoint(eRender, eConsole,
                                             defaultDevice.put());
    if (FAILED(hr) || !defaultDevice) {
        return;
    }

    winrt::com_ptr<IAudioEndpointVolume> endpointVolume;
    hr = defaultDevice->Activate(__uuidof(IAudioEndpointVolume),
                                 CLSCTX_INPROC_SERVER, nullptr,
                                 endpointVolume.put_void());
    if (FAILED(hr) || !endpointVolume) {
        return;
    }

    float masterVolume = 0.0f;
    hr = endpointVolume->GetMasterVolumeLevelScalar(&masterVolume);
    if (FAILED(hr)) {
        return;
    }

    BOOL isMuted = FALSE;
    hr = endpointVolume->GetMute(&isMuted);
    if (FAILED(hr)) {
        return;
    }

    {
        std::lock_guard<std::mutex> lock(g_volumeStateMutex);
        if (g_hasVolumeState) {
            return;
        }
        g_volumeLevel = masterVolume;
        g_isMuted = (isMuted != FALSE);
        g_hasVolumeState = true;
        g_volumeText = FormatVolumeText(g_volumeLevel, g_isMuted);
        g_volumeTextChanged = true;
        Wh_Log(L"CoreAudio initial volume: %.2f muted=%d", g_volumeLevel,
               g_isMuted);
    }
}

struct EndpointState {
    bool hasEndpoint = false;
    float volume = 0.0f;
    bool muted = false;
};

class AudioDeviceNotificationClient final : public IMMNotificationClient {
  public:
    AudioDeviceNotificationClient() = default;
    AudioDeviceNotificationClient(const AudioDeviceNotificationClient&) =
        delete;
    AudioDeviceNotificationClient& operator=(
        const AudioDeviceNotificationClient&) = delete;

    ULONG STDMETHODCALLTYPE AddRef() override {
        return m_refCount.fetch_add(1, std::memory_order_relaxed) + 1;
    }

    ULONG STDMETHODCALLTYPE Release() override {
        ULONG count = m_refCount.fetch_sub(1, std::memory_order_acq_rel) - 1;
        if (count == 0) {
            delete this;
        }
        return count;
    }

    HRESULT STDMETHODCALLTYPE QueryInterface(REFIID riid,
                                             void** ppvObject) override {
        if (!ppvObject) {
            return E_POINTER;
        }
        if (IsEqualIID(riid, __uuidof(IUnknown)) ||
            IsEqualIID(riid, __uuidof(IMMNotificationClient))) {
            *ppvObject = static_cast<IMMNotificationClient*>(this);
            AddRef();
            return S_OK;
        }
        *ppvObject = nullptr;
        return E_NOINTERFACE;
    }

    HRESULT STDMETHODCALLTYPE OnDeviceStateChanged(LPCWSTR /*pwstrDeviceId*/,
                                                   DWORD /*dwNewState*/) override {
        if (g_audioChangeEvent && !g_unloading.load(std::memory_order_acquire)) {
            SetEvent(g_audioChangeEvent);
        }
        return S_OK;
    }

    HRESULT STDMETHODCALLTYPE OnDeviceAdded(LPCWSTR /*pwstrDeviceId*/) override {
        return S_OK;
    }

    HRESULT STDMETHODCALLTYPE
    OnDeviceRemoved(LPCWSTR /*pwstrDeviceId*/) override {
        return S_OK;
    }

    HRESULT STDMETHODCALLTYPE
    OnDefaultDeviceChanged(EDataFlow flow,
                           ERole role,
                           LPCWSTR /*pwstrDefaultDeviceId*/) override {
        if (flow == eRender && role == eConsole && g_audioChangeEvent &&
            !g_unloading.load(std::memory_order_acquire)) {
            SetEvent(g_audioChangeEvent);
        }
        return S_OK;
    }

    HRESULT STDMETHODCALLTYPE
    OnPropertyValueChanged(LPCWSTR /*pwstrDeviceId*/,
                           const PROPERTYKEY /*key*/) override {
        return S_OK;
    }

  private:
    ~AudioDeviceNotificationClient() = default;
    std::atomic<ULONG> m_refCount{1};
};

EndpointState QueryDefaultAudioEndpointState(IMMDeviceEnumerator* enumerator) {
    EndpointState state{};
    if (!enumerator) {
        return state;
    }

    winrt::com_ptr<IMMDevice> defaultDevice;
    HRESULT hr = enumerator->GetDefaultAudioEndpoint(eRender, eConsole,
                                                     defaultDevice.put());
    if (FAILED(hr) || !defaultDevice) {
        return state;
    }

    winrt::com_ptr<IAudioEndpointVolume> endpointVolume;
    hr = defaultDevice->Activate(__uuidof(IAudioEndpointVolume),
                                 CLSCTX_INPROC_SERVER, nullptr,
                                 endpointVolume.put_void());
    if (FAILED(hr) || !endpointVolume) {
        return state;
    }

    float masterVolume = 0.0f;
    BOOL rawMuted = FALSE;
    if (SUCCEEDED(endpointVolume->GetMasterVolumeLevelScalar(&masterVolume)) &&
        SUCCEEDED(endpointVolume->GetMute(&rawMuted))) {
        state.hasEndpoint = true;
        state.volume = masterVolume;
        state.muted = (rawMuted != FALSE);
    }

    return state;
}

DWORD WINAPI AudioMonitorThread(LPVOID /*lpParam*/) {
    struct ComInitGuard {
        HRESULT hr = CoInitializeEx(nullptr, COINIT_MULTITHREADED);
        ComInitGuard() = default;
        ComInitGuard(const ComInitGuard&) = delete;
        ComInitGuard& operator=(const ComInitGuard&) = delete;
        ~ComInitGuard() {
            if (SUCCEEDED(hr)) {
                CoUninitialize();
            }
        }
    } comGuard;

    if (FAILED(comGuard.hr)) {
        Wh_Log(L"AudioMonitorThread CoInitializeEx failed: 0x%08X",
               static_cast<unsigned>(comGuard.hr));
        return 0;
    }

    {
        winrt::com_ptr<IMMDeviceEnumerator> enumerator;
        HRESULT hr = CoCreateInstance(__uuidof(MMDeviceEnumerator), nullptr,
                                      CLSCTX_INPROC_SERVER,
                                      __uuidof(IMMDeviceEnumerator),
                                      enumerator.put_void());
        if (FAILED(hr) || !enumerator) {
            Wh_Log(L"AudioMonitorThread IMMDeviceEnumerator failed: 0x%08X",
                   static_cast<unsigned>(hr));
            return 0;
        }

        winrt::com_ptr<AudioDeviceNotificationClient> client;
        client.attach(new AudioDeviceNotificationClient());

        hr = enumerator->RegisterEndpointNotificationCallback(client.get());
        if (FAILED(hr)) {
            Wh_Log(
                L"AudioMonitorThread RegisterEndpointNotificationCallback "
                L"failed: 0x%08X",
                static_cast<unsigned>(hr));
            return 0;
        }

        constexpr int kMaxDispatchRetries = 5;
        int consecutiveDispatchFailures = 0;
        HANDLE handles[] = {g_audioStopEvent, g_audioChangeEvent};
        while (WaitForMultipleObjects(ARRAYSIZE(handles), handles, FALSE,
                                      INFINITE) == WAIT_OBJECT_0 + 1) {
            if (g_unloading.load(std::memory_order_acquire)) {
                break;
            }

            EndpointState state =
                QueryDefaultAudioEndpointState(enumerator.get());

            HWND hTaskbarWnd = FindCurrentProcessTaskbarWnd();
            if (!hTaskbarWnd) {
                consecutiveDispatchFailures = 0;
                continue;
            }

            bool applied = RunFromWindowThread(
                hTaskbarWnd,
                [](void* param) {
                    if (g_unloading) {
                        return;
                    }

                    const auto& st = *static_cast<const EndpointState*>(param);
                    if (!st.hasEndpoint) {
                        bool becameDisconnected = false;
                        {
                            std::lock_guard<std::mutex> lock(
                                g_volumeStateMutex);
                            if (g_hasVolumeState) {
                                g_hasVolumeState = false;
                                becameDisconnected = true;
                            }
                        }

                        if (becameDisconnected) {
                            g_volumeText.clear();
                            g_volumeTextChanged = true;
                            Wh_Log(
                                L"Audio endpoint disconnected; restoring "
                                L"native glyph");
                            SafeXamlCall([] {
                                RestoreAllVolumeLayouts();
                                ApplyVolumeIconViewsWidth();
                            });
                        }
                        return;
                    }

                    bool stateChanged = false;
                    {
                        std::lock_guard<std::mutex> lock(g_volumeStateMutex);
                        if (!g_hasVolumeState || g_volumeLevel != st.volume ||
                            g_isMuted != st.muted) {
                            g_volumeLevel = st.volume;
                            g_isMuted = st.muted;
                            g_hasVolumeState = true;
                            stateChanged = true;
                        }
                    }

                    if (stateChanged) {
                        g_volumeText = FormatVolumeText(st.volume, st.muted);
                        g_volumeTextChanged = true;
                        Wh_Log(L"Audio endpoint updated: %.2f muted=%d",
                               st.volume, st.muted);
                        SafeXamlCall([] {
                            RefreshVolumeIcons();
                            UpdateAllVolumeLayouts();
                            ApplyVolumeIconViewsWidth();
                        });
                    }
                },
                &state, 2000);

            if (applied) {
                consecutiveDispatchFailures = 0;
            } else if (!g_unloading.load(std::memory_order_acquire)) {
                if (consecutiveDispatchFailures < kMaxDispatchRetries) {
                    ++consecutiveDispatchFailures;
                    if (WaitForSingleObject(g_audioStopEvent, 500) ==
                        WAIT_TIMEOUT) {
                        SetEvent(g_audioChangeEvent);
                    } else {
                        break;
                    }
                } else {
                    Wh_Log(
                        L"AudioMonitorThread: taskbar thread unresponsive "
                        L"after %d retries",
                        kMaxDispatchRetries);
                    consecutiveDispatchFailures = 0;
                }
            }
        }

        enumerator->UnregisterEndpointNotificationCallback(client.get());
    }

    return 0;
}

void StartAudioMonitor() {
    g_audioStopEvent = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    if (!g_audioStopEvent) {
        Wh_Log(L"CreateEventW(g_audioStopEvent) failed: %lu", GetLastError());
        return;
    }

    g_audioChangeEvent = CreateEventW(nullptr, FALSE, FALSE, nullptr);
    if (!g_audioChangeEvent) {
        Wh_Log(L"CreateEventW(g_audioChangeEvent) failed: %lu", GetLastError());
        CloseHandle(g_audioStopEvent);
        g_audioStopEvent = nullptr;
        return;
    }

    g_audioThread =
        CreateThread(nullptr, 0, AudioMonitorThread, nullptr, 0, nullptr);
    if (!g_audioThread) {
        Wh_Log(L"CreateThread(AudioMonitorThread) failed: %lu", GetLastError());
        CloseHandle(g_audioChangeEvent);
        g_audioChangeEvent = nullptr;
        CloseHandle(g_audioStopEvent);
        g_audioStopEvent = nullptr;
    }
}

void StopAudioMonitor() {
    if (g_audioStopEvent) {
        SetEvent(g_audioStopEvent);
    }
    if (g_audioThread) {
        WaitForSingleObject(g_audioThread, INFINITE);
        CloseHandle(g_audioThread);
        g_audioThread = nullptr;
    }
    if (g_audioChangeEvent) {
        CloseHandle(g_audioChangeEvent);
        g_audioChangeEvent = nullptr;
    }
    if (g_audioStopEvent) {
        CloseHandle(g_audioStopEvent);
        g_audioStopEvent = nullptr;
    }
}

void LoadSettings() {
    auto displayStyle = WindhawkUtils::StringSetting::make(L"displayStyle");
    std::wstring_view ds = displayStyle.get();
    g_settings.displayStyle = (ds == L"number")        ? DisplayStyle::number
                              : (ds == L"prefix")      ? DisplayStyle::prefix
                              : (ds == L"emoji")       ? DisplayStyle::emoji
                              : (ds == L"glyphRight")  ? DisplayStyle::glyphRight
                              : (ds == L"glyphNumber") ? DisplayStyle::glyphNumber
                              : (ds == L"glyph")       ? DisplayStyle::glyphRight
                              : (ds == L"nativeIcon")  ? DisplayStyle::glyphRight
                              : (ds == L"nativeIconNumber")
                                  ? DisplayStyle::glyphNumber
                                  : DisplayStyle::percentage;

    auto elementPosition =
        WindhawkUtils::StringSetting::make(L"elementPosition");
    std::wstring_view ep = elementPosition.get();
    g_settings.elementPosition =
        (ep == L"left") ? ElementPosition::left : ElementPosition::right;

    g_settings.customPrefix =
        WindhawkUtils::StringSetting::make(L"customPrefix");

    auto muteStyle = WindhawkUtils::StringSetting::make(L"muteStyle");
    std::wstring_view ms = muteStyle.get();
    g_settings.muteStyle = (ms == L"mut")         ? MuteStyle::mut
                           : (ms == L"mute")      ? MuteStyle::mute
                           : (ms == L"zero")      ? MuteStyle::zero
                           : (ms == L"cross")     ? MuteStyle::cross
                           : (ms == L"emoji")     ? MuteStyle::emoji
                           : (ms == L"glyph")     ? MuteStyle::glyph
                           : (ms == L"glyphText") ? MuteStyle::glyphText
                           : (ms == L"glyphZero") ? MuteStyle::glyphZero
                           : (ms == L"custom")    ? MuteStyle::custom
                                                  : MuteStyle::currentVolume;

    g_settings.customMuteText =
        WindhawkUtils::StringSetting::make(L"customMuteText");

    auto muteTextCue = WindhawkUtils::StringSetting::make(L"muteTextCue");
    std::wstring_view mtc = muteTextCue.get();
    g_settings.muteTextCue =
        (mtc == L"dimmed")
            ? MuteTextCue::dimmed
        : (mtc == L"strikethroughAndDimmed")
            ? MuteTextCue::strikethroughAndDimmed
        : (mtc == L"none")
            ? MuteTextCue::none
            : MuteTextCue::strikethrough;

    int opacity = Wh_GetIntSetting(L"muteOpacity");
    if (opacity <= 0) {
        opacity = 50;
    } else if (opacity < 10) {
        opacity = 10;
    } else if (opacity > 90) {
        opacity = 90;
    }
    g_settings.muteOpacity = opacity;

    g_settings.iconSpacing = Wh_GetIntSetting(L"iconSpacing");

    g_settings.containerWidth = Wh_GetIntSetting(L"containerWidth");

    g_settings.fontSize = Wh_GetIntSetting(L"fontSize");
    if (g_settings.fontSize < 0) {
        g_settings.fontSize = 0;
    }

    g_settings.prefixSize = Wh_GetIntSetting(L"prefixSize");
    if (g_settings.prefixSize < 0) {
        g_settings.prefixSize = 0;
    }

    g_settings.iconSize = Wh_GetIntSetting(L"iconSize");
    if (g_settings.iconSize < 0) {
        g_settings.iconSize = 0;
    }

    g_settings.customFontFamily =
        WindhawkUtils::StringSetting::make(L"customFontFamily");

    g_settings.verticalOffset = Wh_GetIntSetting(L"verticalOffset");
    g_settings.iconVerticalOffset = Wh_GetIntSetting(L"iconVerticalOffset");

    auto textColorSetting = WindhawkUtils::StringSetting::make(L"textColor");
    std::wstring_view tc = textColorSetting.get();
    winrt::Windows::UI::Color parsedTextColor{};
    if (TryParseColor(tc, parsedTextColor)) {
        g_settings.hasTextColor = true;
        g_settings.textColor = parsedTextColor;
    } else {
        g_settings.hasTextColor = false;
        g_settings.textColor = {};
    }

    auto muteTextColorSetting =
        WindhawkUtils::StringSetting::make(L"muteTextColor");
    std::wstring_view mtcColor = muteTextColorSetting.get();
    winrt::Windows::UI::Color parsedMuteTextColor{};
    if (TryParseColor(mtcColor, parsedMuteTextColor)) {
        g_settings.hasMuteTextColor = true;
        g_settings.muteTextColor = parsedMuteTextColor;
    } else {
        g_settings.hasMuteTextColor = false;
        g_settings.muteTextColor = {};
    }

    g_maxObservedWidth = 0.0;

    g_settingsGeneration++;
}

bool ContainsCaseInsensitive(std::wstring_view text, std::wstring_view sub) {
    if (sub.empty()) {
        return true;
    }
    if (text.size() < sub.size()) {
        return false;
    }
    auto it = std::search(
        text.begin(), text.end(), sub.begin(), sub.end(),
        [](wchar_t c1, wchar_t c2) {
            return std::towlower(c1) == std::towlower(c2);
        });
    return it != text.end();
}

bool IsSecondaryExplorerProcess() {
    PCWSTR cmdLine = GetCommandLineW();
    if (!cmdLine || !*cmdLine) {
        return false;
    }

    std::wstring_view cmdView{cmdLine};
    return ContainsCaseInsensitive(cmdView, L"/factory") ||
           ContainsCaseInsensitive(cmdView, L"-Embedding") ||
           ContainsCaseInsensitive(cmdView, L"/separate");
}

void* CTaskBand_ITaskListWndSite_vftable = nullptr;

using CTaskBand_GetTaskbarHost_t = void*(WINAPI*)(void* pThis, void** result);
CTaskBand_GetTaskbarHost_t CTaskBand_GetTaskbarHost_Original = nullptr;

void* TaskbarHost_FrameHeight_Original = nullptr;

using std__Ref_count_base__Decref_t = void(WINAPI*)(void* pThis);
std__Ref_count_base__Decref_t std__Ref_count_base__Decref_Original = nullptr;

XamlRoot GetTaskbarXamlRoot(HWND hTaskbarWnd) {
    if (!CTaskBand_ITaskListWndSite_vftable ||
        !CTaskBand_GetTaskbarHost_Original ||
        !std__Ref_count_base__Decref_Original) {
        return nullptr;
    }

    HWND hTaskSwWnd =
        reinterpret_cast<HWND>(GetProp(hTaskbarWnd, L"TaskbandHWND"));
    if (!hTaskSwWnd) {
        return nullptr;
    }

    void* taskBand =
        reinterpret_cast<void*>(GetWindowLongPtr(hTaskSwWnd, 0));
    if (!taskBand) {
        return nullptr;
    }

    void* taskBandForTaskListWndSite = taskBand;
    for (int i = 0; *reinterpret_cast<void**>(taskBandForTaskListWndSite) !=
                    CTaskBand_ITaskListWndSite_vftable;
         i++) {
        if (i == 20) {
            return nullptr;
        }

        taskBandForTaskListWndSite =
            reinterpret_cast<void**>(taskBandForTaskListWndSite) + 1;
    }

    void* taskbarHostSharedPtr[2]{};
    CTaskBand_GetTaskbarHost_Original(taskBandForTaskListWndSite,
                                      taskbarHostSharedPtr);
    if (!taskbarHostSharedPtr[0] && !taskbarHostSharedPtr[1]) {
        return nullptr;
    }

    size_t taskbarElementIUnknownOffset = 0x10;

#if defined(_M_X64)
    if (TaskbarHost_FrameHeight_Original) {
        // 48:83EC 28 | sub rsp,28
        // 48:83C1 48 | add rcx,48
        const auto* b =
            reinterpret_cast<const BYTE*>(TaskbarHost_FrameHeight_Original);
        if (b[0] == 0x48 && b[1] == 0x83 && b[2] == 0xEC && b[4] == 0x48 &&
            b[5] == 0x83 && b[6] == 0xC1 && b[7] <= 0x7F) {
            taskbarElementIUnknownOffset = b[7];
        } else {
            Wh_Log(L"Unsupported TaskbarHost::FrameHeight");
        }
    }
#elif defined(_M_ARM64)
    if (TaskbarHost_FrameHeight_Original) {
        // 7f2303d5 pacibsp
        // fd7bbfa9 stp     fp, lr, [sp, #-0x10]!
        // fd030091 mov     fp, sp
        // 080c41f8 ldr     x8, [x0, #0x10]!
        const auto* p =
            reinterpret_cast<const DWORD*>(TaskbarHost_FrameHeight_Original);
        if (p[0] == 0xD503237F && (p[1] & 0xFFC07FFF) == 0xA9807BFD &&
            p[2] == 0x910003FD && (p[3] & 0xFFF00FE0) == 0xF8400C00) {
            taskbarElementIUnknownOffset = (p[3] >> 12) & 0xFF;
        } else {
            Wh_Log(L"Unsupported TaskbarHost::FrameHeight");
        }
    }
#endif

    FrameworkElement taskbarElement = nullptr;
    if (taskbarHostSharedPtr[0]) {
        auto* taskbarElementIUnknown = *reinterpret_cast<IUnknown**>(
            reinterpret_cast<BYTE*>(taskbarHostSharedPtr[0]) +
            taskbarElementIUnknownOffset);
        if (taskbarElementIUnknown) {
            taskbarElementIUnknown->QueryInterface(
                winrt::guid_of<FrameworkElement>(),
                winrt::put_abi(taskbarElement));
        }
    }

    auto result = taskbarElement ? taskbarElement.XamlRoot() : nullptr;

    if (taskbarHostSharedPtr[1]) {
        std__Ref_count_base__Decref_Original(taskbarHostSharedPtr[1]);
    }

    return result;
}

bool WalkAndSetupVolumeIcon(FrameworkElement const& element) {
    if (!element || g_unloading) {
        return false;
    }

    bool hasVolumeState = false;
    {
        std::lock_guard<std::mutex> lock(g_volumeStateMutex);
        hasVolumeState = g_hasVolumeState;
    }
    if (!hasVolumeState || !g_systemTrayModuleHooked) {
        return false;
    }

    if (winrt::get_class_name(element) == L"SystemTray.TextIconContent") {
        if (IsVolumeTextIconContent(element)) {
            auto iconView = GetParentElementByClassName(element,
                                                        L"SystemTray.IconView");
            if (iconView) {
                RememberVolumeIconView(iconView);
                SetupVolumeLayout(element);
                ApplyVolumeIconViewsWidth();
                if (IsDualBoxStyle()) {
                    RefreshVolumeIcons();
                }
                Wh_Log(L"Discovered and initialized volume icon via XAML tree walk");
                return true;
            }
        }
    }

    int childrenCount = Media::VisualTreeHelper::GetChildrenCount(element);
    for (int i = 0; i < childrenCount; i++) {
        if (auto child = Media::VisualTreeHelper::GetChild(element, i)
                             .try_as<FrameworkElement>()) {
            if (WalkAndSetupVolumeIcon(child)) {
                return true;
            }
        }
    }

    return false;
}

bool HookTaskbarDllSymbols() {
    HMODULE module = GetModuleHandleW(L"taskbar.dll");
    if (!module) {
        module = LoadLibraryExW(L"taskbar.dll", nullptr,
                                LOAD_LIBRARY_SEARCH_SYSTEM32);
    }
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
            {LR"(public: virtual class std::shared_ptr<class TaskbarHost> __cdecl CTaskBand::GetTaskbarHost(void)const )"},
            &CTaskBand_GetTaskbarHost_Original,
        },
        {
            {LR"(public: int __cdecl TaskbarHost::FrameHeight(void)const )"},
            &TaskbarHost_FrameHeight_Original,
            nullptr,
            true,
        },
        {
            {LR"(public: void __cdecl std::_Ref_count_base::_Decref(void))"},
            &std__Ref_count_base__Decref_Original,
        },
    };

    return WindhawkUtils::HookSymbols(module, taskbarDllHooks,
                                      ARRAYSIZE(taskbarDllHooks));
}

BOOL Wh_ModInit() {
    Wh_Log(L">");

    if (IsSecondaryExplorerProcess()) {
        Wh_Log(L"Skipping secondary explorer process");
        return FALSE;
    }

    if (!g_volumeIconViews) {
        g_volumeIconViews.emplace();
    }
    if (!g_trackedVolumeContents) {
        g_trackedVolumeContents.emplace();
    }
    if (!g_autoRevokerList) {
        g_autoRevokerList.emplace();
    }

    LoadSettings();

    InitVolumeStateFromCoreAudio();

    if (HMODULE systemTrayModule = GetSystemTrayModuleHandle()) {
        g_systemTrayModuleHooked = true;
        if (!HookSystemTraySymbols(systemTrayModule)) {
            return FALSE;
        }
    } else {
        Wh_Log(L"System tray module not loaded yet");

        HMODULE kernelBaseModule = GetModuleHandle(L"kernelbase.dll");
        auto pKernelBaseLoadLibraryExW =
            kernelBaseModule
                ? reinterpret_cast<decltype(&LoadLibraryExW)>(
                      GetProcAddress(kernelBaseModule, "LoadLibraryExW"))
                : nullptr;
        if (pKernelBaseLoadLibraryExW) {
            WindhawkUtils::SetFunctionHook(pKernelBaseLoadLibraryExW,
                                           LoadLibraryExW_Hook,
                                           &LoadLibraryExW_Original);
        } else {
            Wh_Log(L"Failed to resolve kernelbase!LoadLibraryExW");
        }
    }

    HookTaskbarDllSymbols();

    StartAudioMonitor();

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
                } else {
                    g_systemTrayModuleHooked = false;
                }
            }
        }
    }

    bool hasVolumeState = false;
    {
        std::lock_guard<std::mutex> lock(g_volumeStateMutex);
        hasVolumeState = g_hasVolumeState;
    }

    if (!hasVolumeState || !g_systemTrayModuleHooked) {
        return;
    }

    RunFromTaskbarThread([](void*) {
        SafeXamlCall([] {
            HWND hTaskbarWnd = FindCurrentProcessTaskbarWnd();
            if (!hTaskbarWnd) {
                return;
            }
            auto xamlRoot = GetTaskbarXamlRoot(hTaskbarWnd);
            if (!xamlRoot) {
                return;
            }
            FrameworkElement root = xamlRoot.Content().try_as<FrameworkElement>();
            if (!root) {
                return;
            }
            FrameworkElement systemTrayFrameGrid = nullptr;
            if (auto frame = FindChildByClassName(root, L"SystemTray.SystemTrayFrame")) {
                systemTrayFrameGrid = FindChildByName(frame, L"SystemTrayFrameGrid");
            }
            WalkAndSetupVolumeIcon(systemTrayFrameGrid ? systemTrayFrameGrid : root);
        });
    });
}

void Wh_ModBeforeUninit() {
    Wh_Log(L">");

    g_unloading = true;

    StopAudioMonitor();

    auto cleanupTask = [](void*) {
        if (g_autoRevokerList) {
            g_autoRevokerList->clear();
        }

        SafeXamlCall([] {
            RestoreAllVolumeLayouts();
            RefreshVolumeIcons();
            ApplyVolumeIconViewsWidth();
        });

        if (g_trackedVolumeContents) {
            g_trackedVolumeContents->clear();
            g_trackedVolumeContents.reset();
        }
        if (g_volumeIconViews) {
            g_volumeIconViews->clear();
            g_volumeIconViews.reset();
        }
        if (g_autoRevokerList) {
            g_autoRevokerList.reset();
        }

        g_volumeText.clear();
        g_volumeTextChanged = false;
        g_volumeIconData = nullptr;
        g_volumeDataModels.clear();
        g_spatialSoundName.clear();
        g_maxObservedWidth = 0.0;
    };

    bool cleanedUp = false;
    for (int attempt = 0; attempt < 5; ++attempt) {
        if (RunFromTaskbarThread(cleanupTask, INFINITE)) {
            cleanedUp = true;
            break;
        }
        Sleep(50);
    }

    if (!cleanedUp) {
        Wh_Log(
            L"Taskbar thread unreachable during uninit; skipping UI-affine "
            L"revoker reset to prevent RPC_E_WRONG_THREAD");
    }
}

void Wh_ModUninit() {
    Wh_Log(L">");
}

void Wh_ModSettingsChanged() {
    Wh_Log(L">");

    HWND hTaskbarWnd = FindCurrentProcessTaskbarWnd();
    if (hTaskbarWnd) {
        RunFromWindowThread(
            hTaskbarWnd,
            [](void*) {
                LoadSettings();

                SafeXamlCall([] {
                    UpdateAllVolumeLayouts();
                    RefreshVolumeIcons();
                    ApplyVolumeIconViewsWidth();
                });
            },
            nullptr, INFINITE);
    } else {
        LoadSettings();
    }
}

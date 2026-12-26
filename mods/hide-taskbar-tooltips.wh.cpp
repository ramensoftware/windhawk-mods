// ==WindhawkMod==
// @id              hide-taskbar-tooltips
// @name            Hide Taskbar Tooltips
// @description     Suppresses native Windows 11 XAML hover tooltips in Explorer, with selective area filtering and optional hover delay tuning.
// @version         1.5.0
// @author          gilnett
// @github          https://github.com/gilnett
// @include         explorer.exe
// @architecture    x86-64
// @compilerOptions -lruntimeobject
// @donateUrl       https://buymeacoffee.com/gilnett
// @license         GPL-3.0
// ==/WindhawkMod==

// Source code is published under The GNU General Public License v3.0.

// ==WindhawkModReadme==
/*
# Hide Taskbar Tooltips

Suppresses native Windows 11 XAML hover tooltips in Explorer, covering:
- Taskbar app icon tooltips and labels on hover
- Windows Start button hover tooltip
- System tray status icons tooltips (Network, Volume, Battery, Clock)

If you also wish to hide application window preview thumbnails, use the [Disable Taskbar Thumbnails](https://windhawk.net/mods/taskbar-thumbnails) mod, which can be used alongside this mod.

## Preview

**Before** (native Windows 11 tooltip on hover):  
![Before](https://i.imgur.com/XW2Ygxq.png)

**After** (tooltip suppressed):  
![After](https://i.imgur.com/IBPlzQf.png)

## Settings

- **Taskbar Application Tooltips**: Controls hover tooltips and labels over pinned or running taskbar application buttons (`Hidden`, `Visible (native delay)`, or `Visible (custom hover delay)`). Defaults to `Hidden`.
- **Taskbar Application Hover Delay (ms)**: Used when set to `Visible (custom hover delay)`. `0` = instant display, `1` to `10000` = custom delay in milliseconds.
- **Start Button Tooltip**: Controls the hover tooltip over the Windows Start button (`Hidden`, `Visible (native delay)`, or `Visible (custom hover delay)`). Defaults to `Hidden`.
- **Start Button Hover Delay (ms)**: Used when set to `Visible (custom hover delay)`. `0` = instant display, `1` to `10000` = custom delay in milliseconds.
- **System Tray & Status Tooltips**: Controls hover tooltips over system status icons (Network, Volume, Battery, and Clock) (`Hidden`, `Visible (native delay)`, or `Visible (custom hover delay)`). Defaults to `Hidden`.
- **System Tray Hover Delay (ms)**: Used when set to `Visible (custom hover delay)`. `0` = instant display, `1` to `10000` = custom delay in milliseconds.
- **System Tray Overflow Tooltips**: Controls hover tooltips for hidden application icons inside the system tray overflow drawer (`Hidden`, `Visible (native delay)`, or `Visible (custom hover delay)`). Defaults to `Hidden`.
- **System Tray Overflow Hover Delay (ms)**: Used when set to `Visible (custom hover delay)`. `0` = instant display, `1` to `10000` = custom delay in milliseconds.

## Compatibility

- Only Windows 11 is supported.
- On multi-monitor setups, the System Tray custom hover delay on secondary taskbars (native clock and cloned multi-tray icons) is learned automatically after the first hover over that secondary tray.

## Support

If you find this mod useful, you can support its development and maintenance:
- [Support on Buy Me a Coffee](https://buymeacoffee.com/gilnett)
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- taskbarAppTooltipMode: hidden
  $name: Taskbar Application Tooltips
  $description: >-
    Controls hover tooltips and labels appearing over pinned or running taskbar
    application buttons.
  $options:
  - hidden: Hidden
  - native: Visible (native delay)
  - customDelay: Visible (custom hover delay)
- taskbarAppHoverDelayMs: 0
  $name: Taskbar Application Hover Delay (ms)
  $description: >-
    Used when set to "Visible (custom hover delay)". Set to 0 for instant
    display, or 1-10000 for custom delay in milliseconds.
- startButtonTooltipMode: hidden
  $name: Start Button Tooltip
  $description: >-
    Controls the hover tooltip appearing over the Windows Start button.
  $options:
  - hidden: Hidden
  - native: Visible (native delay)
  - customDelay: Visible (custom hover delay)
- startButtonHoverDelayMs: 0
  $name: Start Button Hover Delay (ms)
  $description: >-
    Used when set to "Visible (custom hover delay)". Set to 0 for instant
    display, or 1-10000 for custom delay in milliseconds.
- systemTrayTooltipMode: hidden
  $name: System Tray & Status Tooltips
  $description: >-
    Controls hover tooltips over system status icons (Network, Volume, Battery,
    and Clock).
  $options:
  - hidden: Hidden
  - native: Visible (native delay)
  - customDelay: Visible (custom hover delay)
- systemTrayHoverDelayMs: 0
  $name: System Tray Hover Delay (ms)
  $description: >-
    Used when set to "Visible (custom hover delay)". Set to 0 for instant
    display, or 1-10000 for custom delay in milliseconds.
- trayOverflowTooltipMode: hidden
  $name: System Tray Overflow Tooltips
  $description: >-
    Controls hover tooltips for hidden application icons inside the system tray
    overflow drawer.
  $options:
  - hidden: Hidden
  - native: Visible (native delay)
  - customDelay: Visible (custom hover delay)
- trayOverflowHoverDelayMs: 0
  $name: System Tray Overflow Hover Delay (ms)
  $description: >-
    Used when set to "Visible (custom hover delay)". Set to 0 for instant
    display, or 1-10000 for custom delay in milliseconds.
*/
// ==/WindhawkModSettings==

#include <windhawk_api.h>
#include <windhawk_utils.h>

#include <inspectable.h>
#include <roapi.h>
#include <weakreference.h>
#include <windows.h>
#include <winstring.h>
#include <wrl/client.h>
#include <wrl/wrappers/corewrappers.h>

#include <algorithm>
#include <atomic>
#include <cstdint>
#include <mutex>
#include <string_view>
#include <unordered_map>

using Microsoft::WRL::ComPtr;
using Microsoft::WRL::Wrappers::HString;
using Microsoft::WRL::Wrappers::HStringReference;

struct WinrtSize {
    float Width;
    float Height;
};

struct WinrtPoint {
    float X;
    float Y;
};

struct WinrtRect {
    float X;
    float Y;
    float Width;
    float Height;
};

// {5C526665-F60E-4912-AF59-5FE0680F089D}
static constexpr GUID kIID_IDependencyObject = {
    0x5C526665,
    0xF60E,
    0x4912,
    {0xAF, 0x59, 0x5F, 0xE0, 0x68, 0x0F, 0x08, 0x9D}};

// {7DE5D75F-4415-429F-B523-699BDB8C30DB}
static constexpr GUID kIID_IToolTip = {
    0x7DE5D75F,
    0x4415,
    0x429F,
    {0xB5, 0x23, 0x69, 0x9B, 0xDB, 0x8C, 0x30, 0xDB}};

// {89839403-B538-49E3-A430-3AC037DC6FE0}
static constexpr GUID kIID_IToolTipFactory = {
    0x89839403,
    0xB538,
    0x49E3,
    {0xA4, 0x30, 0x3A, 0xC0, 0x37, 0xDC, 0x6F, 0xE0}};

// {A26DD1DC-CD44-435C-BE94-01D6241C231C}
static constexpr GUID kIID_IContentControl = {
    0xA26DD1DC,
    0xCD44,
    0x435C,
    {0xBE, 0x94, 0x01, 0xD6, 0x24, 0x1C, 0x23, 0x1C}};

// {E75758C4-D25D-4B1D-971F-596F17F12BAA}
static constexpr GUID kIID_IVisualTreeHelperStatics = {
    0xE75758C4,
    0xD25D,
    0x4B1D,
    {0x97, 0x1F, 0x59, 0x6F, 0x17, 0xF1, 0x2B, 0xAA}};

// {86E649F8-E245-48AA-A8C8-D1073ED76319}
static constexpr GUID kIID_IToolTipServiceStatics = {
    0x86E649F8,
    0xE245,
    0x48AA,
    {0xA8, 0xC8, 0xD1, 0x07, 0x3E, 0xD7, 0x63, 0x19}};

struct IToolTipAbi : public IInspectable {
    virtual HRESULT STDMETHODCALLTYPE get_HorizontalOffset(double* value) = 0;
    virtual HRESULT STDMETHODCALLTYPE put_HorizontalOffset(double value) = 0;
    virtual HRESULT STDMETHODCALLTYPE get_IsOpen(boolean* value) = 0;
    virtual HRESULT STDMETHODCALLTYPE put_IsOpen(boolean value) = 0;
    virtual HRESULT STDMETHODCALLTYPE get_Placement(int32_t* value) = 0;
    virtual HRESULT STDMETHODCALLTYPE put_Placement(int32_t value) = 0;
    virtual HRESULT STDMETHODCALLTYPE
    get_PlacementTarget(IInspectable** value) = 0;
};

struct IToolTipFactoryAbi : public IInspectable {
    virtual HRESULT STDMETHODCALLTYPE
    CreateInstance(IInspectable* baseInterface,
                   IInspectable** innerInterface,
                   IToolTipAbi** value) = 0;
};

struct IContentControlAbi : public IInspectable {
    virtual HRESULT STDMETHODCALLTYPE get_Content(IInspectable** value) = 0;
};

struct IToolTipServiceStaticsAbi : public IInspectable {
    virtual HRESULT STDMETHODCALLTYPE
    get_PlacementProperty(IInspectable** value) = 0;
    virtual HRESULT STDMETHODCALLTYPE GetPlacement(IInspectable* element,
                                                   int32_t* value) = 0;
    virtual HRESULT STDMETHODCALLTYPE SetPlacement(IInspectable* element,
                                                   int32_t value) = 0;
    virtual HRESULT STDMETHODCALLTYPE
    get_PlacementTargetProperty(IInspectable** value) = 0;
    virtual HRESULT STDMETHODCALLTYPE
    GetPlacementTarget(IInspectable* element, IInspectable** value) = 0;
    virtual HRESULT STDMETHODCALLTYPE
    SetPlacementTarget(IInspectable* element, IInspectable* value) = 0;
    virtual HRESULT STDMETHODCALLTYPE
    get_ToolTipProperty(IInspectable** value) = 0;
    virtual HRESULT STDMETHODCALLTYPE GetToolTip(IInspectable* element,
                                                 IInspectable** value) = 0;
};

struct IVisualTreeHelperStaticsAbi : public IInspectable {
    virtual HRESULT STDMETHODCALLTYPE
    FindElementsInHostCoordinatesPoint(WinrtPoint intersectingPoint,
                                       IInspectable* subtree,
                                       IInspectable** elements) = 0;
    virtual HRESULT STDMETHODCALLTYPE
    FindElementsInHostCoordinatesRect(WinrtRect intersectingRect,
                                      IInspectable* subtree,
                                      IInspectable** elements) = 0;
    virtual HRESULT STDMETHODCALLTYPE
    FindAllElementsInHostCoordinatesPoint(WinrtPoint intersectingPoint,
                                          IInspectable* subtree,
                                          boolean includeAllElements,
                                          IInspectable** elements) = 0;
    virtual HRESULT STDMETHODCALLTYPE
    FindAllElementsInHostCoordinatesRect(WinrtRect intersectingRect,
                                         IInspectable* subtree,
                                         boolean includeAllElements,
                                         IInspectable** elements) = 0;
    virtual HRESULT STDMETHODCALLTYPE GetChild(IInspectable* reference,
                                               int32_t childIndex,
                                               IInspectable** child) = 0;
    virtual HRESULT STDMETHODCALLTYPE GetChildrenCount(IInspectable* reference,
                                                       int32_t* count) = 0;
    virtual HRESULT STDMETHODCALLTYPE GetParent(IInspectable* reference,
                                                IInspectable** parent) = 0;
};

// {B618FD7B-32D0-4970-9C42-7C039AC7BE78}
static constexpr GUID kIID_IAutomationPropertiesStatics = {
    0xB618FD7B,
    0x32D0,
    0x4970,
    {0x9C, 0x42, 0x7C, 0x03, 0x9A, 0xC7, 0xBE, 0x78}};

struct IAutomationPropertiesStaticsAbi : public IInspectable {
    virtual HRESULT STDMETHODCALLTYPE
    get_AcceleratorKeyProperty(void** value) = 0;
    virtual HRESULT STDMETHODCALLTYPE GetAcceleratorKey(void* element,
                                                        HSTRING* result) = 0;
    virtual HRESULT STDMETHODCALLTYPE SetAcceleratorKey(void* element,
                                                        HSTRING value) = 0;
    virtual HRESULT STDMETHODCALLTYPE get_AccessKeyProperty(void** value) = 0;
    virtual HRESULT STDMETHODCALLTYPE GetAccessKey(void* element,
                                                   HSTRING* result) = 0;
    virtual HRESULT STDMETHODCALLTYPE SetAccessKey(void* element,
                                                   HSTRING value) = 0;
    virtual HRESULT STDMETHODCALLTYPE
    get_AutomationIdProperty(void** value) = 0;
    virtual HRESULT STDMETHODCALLTYPE GetAutomationId(void* element,
                                                      HSTRING* result) = 0;
};

static HString GetRuntimeClassName(IUnknown* pUnk) {
    HString str;
    if (!pUnk) {
        return str;
    }
    ComPtr<IInspectable> spInsp;
    if (SUCCEEDED(pUnk->QueryInterface(__uuidof(IInspectable), &spInsp)) &&
        spInsp) {
        spInsp->GetRuntimeClassName(str.GetAddressOf());
    }
    return str;
}

static std::wstring_view GetStringView(const HString& str) {
    unsigned int len = 0;
    const wchar_t* raw = str.GetRawBuffer(&len);
    return raw ? std::wstring_view(raw, len) : std::wstring_view{};
}

static ComPtr<IVisualTreeHelperStaticsAbi> GetVisualTreeHelperStatics() {
    ComPtr<IVisualTreeHelperStaticsAbi> spStatics;
    RoGetActivationFactory(
        HStringReference(L"Windows.UI.Xaml.Media.VisualTreeHelper").Get(),
        kIID_IVisualTreeHelperStatics, &spStatics);
    return spStatics;
}

static ComPtr<IAutomationPropertiesStaticsAbi>
GetAutomationPropertiesStatics() {
    ComPtr<IAutomationPropertiesStaticsAbi> spStatics;
    RoGetActivationFactory(
        HStringReference(L"Windows.UI.Xaml.Automation.AutomationProperties")
            .Get(),
        kIID_IAutomationPropertiesStatics, &spStatics);
    return spStatics;
}

static ComPtr<IInspectable> GetVisualTreeParent(
    IVisualTreeHelperStaticsAbi* pHelper, IUnknown* pElement) {
    ComPtr<IInspectable> spParent;
    if (!pHelper || !pElement) {
        return spParent;
    }
    ComPtr<IInspectable> spDepObj;
    if (FAILED(pElement->QueryInterface(kIID_IDependencyObject, &spDepObj)) ||
        !spDepObj) {
        return spParent;
    }
    pHelper->GetParent(spDepObj.Get(), &spParent);
    return spParent;
}

static bool IsElementStartButton(IUnknown* pElement) {
    if (!pElement) {
        return false;
    }
    ComPtr<IInspectable> spDepObj;
    if (FAILED(pElement->QueryInterface(kIID_IDependencyObject, &spDepObj)) ||
        !spDepObj) {
        return false;
    }
    ComPtr<IAutomationPropertiesStaticsAbi> spAutomationStatics =
        GetAutomationPropertiesStatics();
    if (!spAutomationStatics) {
        return false;
    }
    HString autoId;
    if (SUCCEEDED(spAutomationStatics->GetAutomationId(spDepObj.Get(),
                                                       autoId.GetAddressOf()))) {
        unsigned int len = 0;
        const wchar_t* raw = autoId.GetRawBuffer(&len);
        if (raw && std::wstring_view(raw, len) == L"StartButton") {
            return true;
        }
    }
    return false;
}

static bool IsWindows11OrGreater() {
    HMODULE hNtdll = GetModuleHandleW(L"ntdll.dll");
    if (!hNtdll) {
        return false;
    }

    using fnRtlGetNtVersionNumbers =
        void(WINAPI*)(LPDWORD major, LPDWORD minor, LPDWORD build);
    auto RtlGetNtVersionNumbers =
        reinterpret_cast<fnRtlGetNtVersionNumbers>(
            GetProcAddress(hNtdll, "RtlGetNtVersionNumbers"));
    if (!RtlGetNtVersionNumbers) {
        return false;
    }

    DWORD major = 0, minor = 0, build = 0;
    RtlGetNtVersionNumbers(&major, &minor, &build);
    build &= ~0xF0000000;
    return (major > 10) || (major == 10 && build >= 22000);
}

static std::atomic<DWORD> g_taskbarThreadId{0};
static std::atomic<HWND> g_taskbarWnd{nullptr};
static std::atomic<bool> g_uninitializing{false};
static thread_local int t_startButtonHoverDepth = 0;
static thread_local bool t_startButtonHovered = false;
static thread_local POINT t_startButtonAnchorPt{};
static thread_local bool t_hasStartButtonAnchor = false;

static void ClearStartButtonHoverState() {
    t_startButtonHovered = false;
    t_hasStartButtonAnchor = false;
}

enum class ToolTipMode : uint8_t {
    Hidden = 0,
    Native = 1,
    CustomDelay = 2,
};

static PCWSTR ToolTipModeName(ToolTipMode mode) {
    switch (mode) {
    case ToolTipMode::Native:
        return L"native";
    case ToolTipMode::CustomDelay:
        return L"customDelay";
    case ToolTipMode::Hidden:
    default:
        return L"hidden";
    }
}

static ToolTipMode LoadToolTipMode(PCWSTR name) {
    WindhawkUtils::StringSetting modeSetting =
        WindhawkUtils::StringSetting::make(name);
    PCWSTR value = modeSetting.get();
    if (wcscmp(value, L"native") == 0) {
        return ToolTipMode::Native;
    }
    if (wcscmp(value, L"customDelay") == 0) {
        return ToolTipMode::CustomDelay;
    }
    return ToolTipMode::Hidden;
}

struct Settings {
    std::atomic<ToolTipMode> taskbarAppTooltipMode{ToolTipMode::Hidden};
    std::atomic<ToolTipMode> startButtonTooltipMode{ToolTipMode::Hidden};
    std::atomic<ToolTipMode> systemTrayTooltipMode{ToolTipMode::Hidden};
    std::atomic<ToolTipMode> trayOverflowTooltipMode{ToolTipMode::Hidden};
    std::atomic<int> taskbarAppHoverDelayMs{0};
    std::atomic<int> startButtonHoverDelayMs{0};
    std::atomic<int> systemTrayHoverDelayMs{0};
    std::atomic<int> trayOverflowHoverDelayMs{0};
} g_settings;

static void LoadSettings() {
    g_settings.taskbarAppTooltipMode.store(
        LoadToolTipMode(L"taskbarAppTooltipMode"), std::memory_order_relaxed);
    g_settings.startButtonTooltipMode.store(
        LoadToolTipMode(L"startButtonTooltipMode"), std::memory_order_relaxed);
    g_settings.systemTrayTooltipMode.store(
        LoadToolTipMode(L"systemTrayTooltipMode"), std::memory_order_relaxed);
    g_settings.trayOverflowTooltipMode.store(
        LoadToolTipMode(L"trayOverflowTooltipMode"), std::memory_order_relaxed);

    auto loadDelay = [](PCWSTR name) {
        return std::clamp(Wh_GetIntSetting(name), 0, 10000);
    };
    g_settings.taskbarAppHoverDelayMs.store(
        loadDelay(L"taskbarAppHoverDelayMs"), std::memory_order_relaxed);
    g_settings.startButtonHoverDelayMs.store(
        loadDelay(L"startButtonHoverDelayMs"), std::memory_order_relaxed);
    g_settings.systemTrayHoverDelayMs.store(
        loadDelay(L"systemTrayHoverDelayMs"), std::memory_order_relaxed);
    g_settings.trayOverflowHoverDelayMs.store(
        loadDelay(L"trayOverflowHoverDelayMs"), std::memory_order_relaxed);
}

struct StartButtonHoverScope {
    StartButtonHoverScope() {
        t_startButtonHoverDepth++;
    }
    ~StartButtonHoverScope() {
        t_startButtonHoverDepth--;
    }
};

enum class ToolTipArea {
    Unknown,
    TaskbarApp,
    StartButton,
    SystemTray,
    TrayOverflow,
};

struct TrackedToolTip {
    ComPtr<IWeakReference> weakRef;
    ToolTipArea area{ToolTipArea::Unknown};
};

static std::unordered_map<void*, TrackedToolTip> s_trackedToolTips;
static std::mutex s_toolTipsMutex;

struct SecondaryTrayCacheEntry {
    RECT barRect{};
    RECT trayRect{};
};

static std::unordered_map<HWND, SecondaryTrayCacheEntry> s_secondaryTrayRects;
static std::mutex s_secondaryTrayMutex;

static bool AreRectsEqual(const RECT& a, const RECT& b) {
    return a.left == b.left && a.top == b.top && a.right == b.right &&
           a.bottom == b.bottom;
}

static void RecordSecondaryTrayHit() {
    POINT pt{};
    if (!GetCursorPos(&pt)) {
        return;
    }
    HWND hPointWnd = WindowFromPoint(pt);
    HWND hRoot = hPointWnd ? GetAncestor(hPointWnd, GA_ROOT) : nullptr;
    if (!hRoot) {
        return;
    }
    WCHAR rootClass[64] = {0};
    if (!GetClassNameW(hRoot, rootClass, ARRAYSIZE(rootClass)) ||
        _wcsicmp(rootClass, L"Shell_SecondaryTrayWnd") != 0) {
        return;
    }
    RECT barRect{};
    if (!GetWindowRect(hRoot, &barRect)) {
        return;
    }

    UINT dpi = GetDpiForWindow(hRoot);
    if (dpi == 0) {
        dpi = 96;
    }
    const int pad = MulDiv(24, static_cast<int>(dpi), 96);
    const bool isRtl = (GetWindowLongW(hRoot, GWL_EXSTYLE) & WS_EX_LAYOUTRTL) !=
                       0;

    RECT newTrayRect = barRect;
    if (isRtl) {
        newTrayRect.right =
            std::min<LONG>(barRect.right, pt.x + static_cast<LONG>(pad));
    } else {
        newTrayRect.left =
            std::max<LONG>(barRect.left, pt.x - static_cast<LONG>(pad));
    }

    std::lock_guard<std::mutex> lock(s_secondaryTrayMutex);
    constexpr size_t kMaxSecondaryTaskbars = 16;
    auto it = s_secondaryTrayRects.find(hRoot);
    if (it != s_secondaryTrayRects.end() &&
        AreRectsEqual(it->second.barRect, barRect)) {
        if (isRtl) {
            it->second.trayRect.right =
                std::max<LONG>(it->second.trayRect.right, newTrayRect.right);
        } else {
            it->second.trayRect.left =
                std::min<LONG>(it->second.trayRect.left, newTrayRect.left);
        }
        return;
    }
    if (s_secondaryTrayRects.size() >= kMaxSecondaryTaskbars) {
        s_secondaryTrayRects.clear();
    }
    s_secondaryTrayRects.insert_or_assign(
        hRoot, SecondaryTrayCacheEntry{barRect, newTrayRect});
}

static void ClampSecondaryTrayForTaskListHover() {
    POINT pt{};
    if (!GetCursorPos(&pt)) {
        return;
    }
    HWND hPointWnd = WindowFromPoint(pt);
    HWND hRoot = hPointWnd ? GetAncestor(hPointWnd, GA_ROOT) : nullptr;
    if (!hRoot) {
        return;
    }
    WCHAR rootClass[64] = {0};
    if (!GetClassNameW(hRoot, rootClass, ARRAYSIZE(rootClass)) ||
        _wcsicmp(rootClass, L"Shell_SecondaryTrayWnd") != 0) {
        return;
    }
    RECT barRect{};
    if (!GetWindowRect(hRoot, &barRect)) {
        return;
    }
    const bool isRtl = (GetWindowLongW(hRoot, GWL_EXSTYLE) & WS_EX_LAYOUTRTL) !=
                       0;

    std::lock_guard<std::mutex> lock(s_secondaryTrayMutex);
    auto it = s_secondaryTrayRects.find(hRoot);
    if (it == s_secondaryTrayRects.end()) {
        return;
    }
    if (!AreRectsEqual(it->second.barRect, barRect)) {
        s_secondaryTrayRects.erase(it);
        return;
    }
    if (PtInRect(&it->second.trayRect, pt)) {
        if (isRtl) {
            it->second.trayRect.right =
                std::max<LONG>(barRect.left, pt.x - 1);
        } else {
            it->second.trayRect.left =
                std::min<LONG>(barRect.right, pt.x + 1);
        }
    }
}

static bool IsPointInSecondaryTray(HWND hSecondaryTray, POINT pt) {
    RECT barRect{};
    if (!hSecondaryTray || !GetWindowRect(hSecondaryTray, &barRect)) {
        return false;
    }

    std::lock_guard<std::mutex> lock(s_secondaryTrayMutex);
    auto it = s_secondaryTrayRects.find(hSecondaryTray);
    if (it == s_secondaryTrayRects.end()) {
        return false;
    }
    if (!AreRectsEqual(it->second.barRect, barRect)) {
        s_secondaryTrayRects.erase(it);
        return false;
    }
    return PtInRect(&it->second.trayRect, pt) != FALSE;
}

static constexpr std::atomic<ToolTipMode> Settings::* kAreaModes[] = {
    nullptr,                            // ToolTipArea::Unknown
    &Settings::taskbarAppTooltipMode,   // ToolTipArea::TaskbarApp
    &Settings::startButtonTooltipMode,  // ToolTipArea::StartButton
    &Settings::systemTrayTooltipMode,   // ToolTipArea::SystemTray
    &Settings::trayOverflowTooltipMode, // ToolTipArea::TrayOverflow
};

static constexpr std::atomic<int> Settings::* kAreaDelays[] = {
    nullptr,                             // ToolTipArea::Unknown
    &Settings::taskbarAppHoverDelayMs,   // ToolTipArea::TaskbarApp
    &Settings::startButtonHoverDelayMs,  // ToolTipArea::StartButton
    &Settings::systemTrayHoverDelayMs,   // ToolTipArea::SystemTray
    &Settings::trayOverflowHoverDelayMs, // ToolTipArea::TrayOverflow
};

static bool IsAreaSuppressed(ToolTipArea area) {
    const auto idx = static_cast<size_t>(area);
    if (idx >= std::size(kAreaModes) || !kAreaModes[idx]) {
        return false;
    }
    return (g_settings.*kAreaModes[idx]).load(std::memory_order_relaxed) ==
           ToolTipMode::Hidden;
}

static void RegisterToolTip(void* pToolTip, ToolTipArea area) {
    if (!pToolTip || area == ToolTipArea::Unknown) {
        return;
    }

    ComPtr<IWeakReferenceSource> spWeakSource;
    if (FAILED(static_cast<IUnknown*>(pToolTip)->QueryInterface(
            IID_PPV_ARGS(&spWeakSource))) ||
        !spWeakSource) {
        return;
    }

    ComPtr<IWeakReference> spWeakRef;
    if (FAILED(spWeakSource->GetWeakReference(&spWeakRef)) || !spWeakRef) {
        return;
    }

    std::lock_guard<std::mutex> lock(s_toolTipsMutex);
    constexpr size_t kMaxTrackedToolTips = 500;
    if (s_trackedToolTips.size() >= kMaxTrackedToolTips &&
        s_trackedToolTips.find(pToolTip) == s_trackedToolTips.end()) {
        for (auto it = s_trackedToolTips.begin();
             it != s_trackedToolTips.end();) {
            ComPtr<IInspectable> spAlive;
            if (!it->second.weakRef ||
                FAILED(it->second.weakRef->Resolve(
                    __uuidof(IInspectable), &spAlive)) ||
                !spAlive) {
                it = s_trackedToolTips.erase(it);
            } else {
                ++it;
            }
        }
        if (s_trackedToolTips.size() >= kMaxTrackedToolTips) {
            s_trackedToolTips.clear();
        }
    }

    s_trackedToolTips.insert_or_assign(
        pToolTip, TrackedToolTip{std::move(spWeakRef), area});
}

static ToolTipArea LookupRegisteredToolTip(void* pToolTip) {
    if (!pToolTip) {
        return ToolTipArea::Unknown;
    }

    std::lock_guard<std::mutex> lock(s_toolTipsMutex);
    auto it = s_trackedToolTips.find(pToolTip);
    if (it == s_trackedToolTips.end()) {
        return ToolTipArea::Unknown;
    }

    ComPtr<IInspectable> spAlive;
    if (!it->second.weakRef ||
        FAILED(it->second.weakRef->Resolve(__uuidof(IInspectable),
                                           &spAlive)) ||
        !spAlive) {
        s_trackedToolTips.erase(it);
        return ToolTipArea::Unknown;
    }

    return it->second.area;
}

static bool IsInNotificationAreaOverflow(IVisualTreeHelperStaticsAbi* pHelper,
                                         IUnknown* pElement) {
    if (!pHelper || !pElement) {
        return false;
    }
    ComPtr<IInspectable> current;
    if (FAILED(pElement->QueryInterface(__uuidof(IInspectable), &current))) {
        return false;
    }
    for (int depth = 0; current && depth < 24;
         depth++, current = GetVisualTreeParent(pHelper, current.Get())) {
        if (GetStringView(GetRuntimeClassName(current.Get())) ==
            L"SystemTray.NotificationAreaOverflow") {
            return true;
        }
    }
    return false;
}

static bool IsInNotificationAreaOverflow(IUnknown* pElement) {
    ComPtr<IVisualTreeHelperStaticsAbi> spVisualHelper =
        GetVisualTreeHelperStatics();
    return IsInNotificationAreaOverflow(spVisualHelper.Get(), pElement);
}

static ToolTipArea IdentifyCallerArea() {
    void* stack[32];
    USHORT frames = CaptureStackBackTrace(1, 32, stack, nullptr);
    HMODULE hSystemTray = GetModuleHandleW(L"SystemTray.dll");
    HMODULE hTaskbarView = GetModuleHandleW(L"Taskbar.View.dll");

    for (USHORT i = 0; i < frames; i++) {
        HMODULE hMod = nullptr;
        if (GetModuleHandleExW(
                GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS |
                    GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
                reinterpret_cast<LPCWSTR>(stack[i]),
                &hMod)) {
            if (hMod == hSystemTray) {
                return ToolTipArea::SystemTray;
            }
            if (hMod == hTaskbarView) {
                return ToolTipArea::TaskbarApp;
            }
        }
    }
    return ToolTipArea::Unknown;
}

static ToolTipArea InspectPlacementTargetArea(void* pIToolTip) {
    if (!pIToolTip) {
        return ToolTipArea::Unknown;
    }
    auto* pUnk = static_cast<IUnknown*>(pIToolTip);
    ComPtr<IToolTipAbi> spToolTip;
    if (FAILED(pUnk->QueryInterface(kIID_IToolTip, &spToolTip)) || !spToolTip) {
        return ToolTipArea::Unknown;
    }

    ComPtr<IInspectable> target;
    if (SUCCEEDED(spToolTip->get_PlacementTarget(&target)) && target) {
        ComPtr<IVisualTreeHelperStaticsAbi> spVisualHelper =
            GetVisualTreeHelperStatics();
        if (IsInNotificationAreaOverflow(spVisualHelper.Get(), target.Get())) {
            return ToolTipArea::TrayOverflow;
        }

        ComPtr<IInspectable> current = target;
        for (int depth = 0; current && depth < 16; depth++) {
            HString name = GetRuntimeClassName(current.Get());
            std::wstring_view sv = GetStringView(name);
            if (!sv.empty()) {
                if (sv.find(L"ExperienceToggleButton") !=
                    std::wstring_view::npos) {
                    return IsElementStartButton(current.Get())
                               ? ToolTipArea::StartButton
                               : ToolTipArea::TaskbarApp;
                }
                if (sv.find(L"TaskListButton") != std::wstring_view::npos ||
                    sv.find(L"OverflowToggleButton") !=
                        std::wstring_view::npos) {
                    return ToolTipArea::TaskbarApp;
                }
                if (sv.find(L"SystemTray") != std::wstring_view::npos ||
                    sv.find(L"Tray") != std::wstring_view::npos ||
                    sv.find(L"Clock") != std::wstring_view::npos ||
                    sv.find(L"StatusArea") != std::wstring_view::npos) {
                    return ToolTipArea::SystemTray;
                }
                if (sv.find(L"Taskbar") != std::wstring_view::npos) {
                    return ToolTipArea::TaskbarApp;
                }
            }
            current = GetVisualTreeParent(spVisualHelper.Get(), current.Get());
        }
    }

    // In Taskbar.View.dll, PlacementTarget() is null when CToolTipService
    // invokes ToolTip::put_IsOpen on a timer. TaskListButton sets Content()
    // to a StackPanel.
    ComPtr<IContentControlAbi> spContentCtrl;
    if (SUCCEEDED(pUnk->QueryInterface(kIID_IContentControl, &spContentCtrl)) &&
        spContentCtrl) {
        ComPtr<IInspectable> content;
        if (SUCCEEDED(spContentCtrl->get_Content(&content)) && content) {
            HString contentClass = GetRuntimeClassName(content.Get());
            std::wstring_view csv = GetStringView(contentClass);
            if (csv == L"Windows.UI.Xaml.Controls.StackPanel") {
                return ToolTipArea::TaskbarApp;
            }
        }
    }
    return ToolTipArea::Unknown;
}

static ToolTipArea IdentifyToolTipArea(void* pThis) {
    if (!pThis) {
        return ToolTipArea::Unknown;
    }

    // 1. Check registered pointer cache
    ToolTipArea cached = LookupRegisteredToolTip(pThis);
    if (cached != ToolTipArea::Unknown) {
        return cached;
    }

    if (t_startButtonHoverDepth > 0) {
        RegisterToolTip(pThis, ToolTipArea::StartButton);
        return ToolTipArea::StartButton;
    }

    // 2. Inspect PlacementTarget runtime class & visual tree
    ToolTipArea targetArea = InspectPlacementTargetArea(pThis);
    if (targetArea != ToolTipArea::Unknown) {
        RegisterToolTip(pThis, targetArea);
        return targetArea;
    }

    // 3. Fallback: check call stack caller module
    ToolTipArea callerArea = IdentifyCallerArea();
    if (callerArea != ToolTipArea::Unknown) {
        RegisterToolTip(pThis, callerArea);
        return callerArea;
    }

    return ToolTipArea::Unknown;
}

static BOOL CALLBACK EnumWindowsTaskbarProc(HWND hWnd, LPARAM lParam) {
    DWORD dwProcessId = 0;
    WCHAR className[32] = {0};
    if (GetWindowThreadProcessId(hWnd, &dwProcessId) &&
        dwProcessId == GetCurrentProcessId() &&
        GetClassNameW(hWnd, className, ARRAYSIZE(className)) &&
        _wcsicmp(className, L"Shell_TrayWnd") == 0) {
        *reinterpret_cast<HWND*>(lParam) = hWnd;
        return FALSE;
    }
    return TRUE;
}

static HWND FindCurrentProcessTaskbarWnd() {
    HWND hTaskbarWnd = nullptr;
    EnumWindows(EnumWindowsTaskbarProc, reinterpret_cast<LPARAM>(&hTaskbarWnd));
    return hTaskbarWnd;
}

static HWND GetTaskbarWnd() {
    HWND hWnd = g_taskbarWnd.load(std::memory_order_relaxed);
    if (hWnd && IsWindow(hWnd)) {
        return hWnd;
    }
    hWnd = FindCurrentProcessTaskbarWnd();
    if (hWnd) {
        g_taskbarWnd.store(hWnd, std::memory_order_relaxed);
        DWORD threadId = GetWindowThreadProcessId(hWnd, nullptr);
        if (threadId) {
            g_taskbarThreadId.store(threadId, std::memory_order_relaxed);
        }
    }
    return hWnd;
}

static bool IsTaskbarXamlCaller(void* returnAddress) {
    HMODULE caller = nullptr;
    if (!GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS |
                                GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
                            static_cast<LPCWSTR>(returnAddress), &caller) ||
        caller != GetModuleHandleW(L"Windows.UI.Xaml.dll")) {
        return false;
    }

    HWND hTaskbarWnd = GetTaskbarWnd();
    return hTaskbarWnd &&
           GetWindowThreadProcessId(hTaskbarWnd, nullptr) == GetCurrentThreadId();
}

static bool HasAnyCustomHoverDelay() {
    return g_settings.taskbarAppTooltipMode.load(std::memory_order_relaxed) ==
               ToolTipMode::CustomDelay ||
           g_settings.startButtonTooltipMode.load(std::memory_order_relaxed) ==
               ToolTipMode::CustomDelay ||
           g_settings.systemTrayTooltipMode.load(std::memory_order_relaxed) ==
               ToolTipMode::CustomDelay ||
           g_settings.trayOverflowTooltipMode.load(std::memory_order_relaxed) ==
               ToolTipMode::CustomDelay;
}

static ToolTipArea DetectCursorToolTipArea() {
    POINT pt{};
    bool hasCursor = (GetCursorPos(&pt) != FALSE);
    HWND hRoot = nullptr;
    WCHAR rootClass[64] = {0};
    bool hasRootClass = false;

    if (hasCursor) {
        HWND hPointWnd = WindowFromPoint(pt);
        hRoot = hPointWnd ? GetAncestor(hPointWnd, GA_ROOT) : nullptr;
        if (hRoot && GetClassNameW(hRoot, rootClass, ARRAYSIZE(rootClass))) {
            hasRootClass = true;
            if (_wcsicmp(rootClass, L"TopLevelWindowForOverflowXamlIsland") ==
                    0 ||
                _wcsicmp(rootClass, L"NotifyIconOverflowWindow") == 0) {
                ClearStartButtonHoverState();
                return ToolTipArea::TrayOverflow;
            }
        }

        HWND hTaskbarWnd = GetTaskbarWnd();
        if (hTaskbarWnd) {
            HWND hTrayNotify =
                FindWindowExW(hTaskbarWnd, nullptr, L"TrayNotifyWnd", nullptr);
            RECT trayRect{};
            if (hTrayNotify && GetWindowRect(hTrayNotify, &trayRect) &&
                PtInRect(&trayRect, pt)) {
                ClearStartButtonHoverState();
                return ToolTipArea::SystemTray;
            }
        }

        if (hasRootClass &&
            _wcsicmp(rootClass, L"Shell_SecondaryTrayWnd") == 0 &&
            IsPointInSecondaryTray(hRoot, pt)) {
            ClearStartButtonHoverState();
            return ToolTipArea::SystemTray;
        }
    }

    if (t_startButtonHoverDepth > 0) {
        return ToolTipArea::StartButton;
    }

    if (t_startButtonHovered) {
        bool onTaskbar =
            hasRootClass &&
            (_wcsicmp(rootClass, L"Shell_TrayWnd") == 0 ||
             _wcsicmp(rootClass, L"Shell_SecondaryTrayWnd") == 0);
        if (!onTaskbar) {
            ClearStartButtonHoverState();
        } else if (hasCursor && t_hasStartButtonAnchor) {
            UINT dpi = hRoot ? GetDpiForWindow(hRoot) : 96;
            if (dpi == 0) {
                dpi = 96;
            }
            int maxDist = MulDiv(64, static_cast<int>(dpi), 96);
            int dx = (pt.x >= t_startButtonAnchorPt.x)
                         ? (pt.x - t_startButtonAnchorPt.x)
                         : (t_startButtonAnchorPt.x - pt.x);
            int dy = (pt.y >= t_startButtonAnchorPt.y)
                         ? (pt.y - t_startButtonAnchorPt.y)
                         : (t_startButtonAnchorPt.y - pt.y);
            if (dx > maxDist || dy > maxDist) {
                ClearStartButtonHoverState();
            } else {
                return ToolTipArea::StartButton;
            }
        } else {
            return ToolTipArea::StartButton;
        }
    }

    return ToolTipArea::TaskbarApp;
}

static bool TryResolveCustomHoverDelayMs(ToolTipArea area, int& outDelayMs) {
    const auto idx = static_cast<size_t>(area);
    if (idx >= std::size(kAreaModes) || !kAreaModes[idx] || !kAreaDelays[idx]) {
        return false;
    }
    if ((g_settings.*kAreaModes[idx]).load(std::memory_order_relaxed) !=
        ToolTipMode::CustomDelay) {
        return false;
    }
    outDelayMs =
        (g_settings.*kAreaDelays[idx]).load(std::memory_order_relaxed);
    return true;
}

using SystemParametersInfoW_t = decltype(&SystemParametersInfoW);
static SystemParametersInfoW_t SystemParametersInfoW_Original = nullptr;

static BOOL WINAPI SystemParametersInfoW_Hook(UINT uiAction,
                                              UINT uiParam,
                                              PVOID pvParam,
                                              UINT fWinIni) {
    if (uiAction == SPI_GETMOUSEHOVERTIME && pvParam &&
        HasAnyCustomHoverDelay() &&
        IsTaskbarXamlCaller(__builtin_return_address(0))) {
        int delayMs = 0;
        if (TryResolveCustomHoverDelayMs(DetectCursorToolTipArea(), delayMs)) {
            *static_cast<UINT*>(pvParam) =
                static_cast<UINT>((delayMs + 1) / 2);
            return TRUE;
        }
    }
    return SystemParametersInfoW_Original(uiAction, uiParam, pvParam, fWinIni);
}

// WinRT IToolTip ABI: put_IsOpen is at vtable index 9
using ToolTip_put_IsOpen_t = HRESULT(__stdcall*)(void* pThis, boolean value);
static ToolTip_put_IsOpen_t g_toolTipPutIsOpenOriginal = nullptr;
static std::atomic<bool> g_putIsOpenHooked{false};

static HRESULT __stdcall ToolTip_put_IsOpen_Hook(void* pThis, boolean value) {
    if (g_uninitializing.load(std::memory_order_relaxed)) {
        if (g_toolTipPutIsOpenOriginal) {
            return g_toolTipPutIsOpenOriginal(pThis, value);
        }
        return S_OK;
    }

    if (!value) {
        if (g_toolTipPutIsOpenOriginal) {
            return g_toolTipPutIsOpenOriginal(pThis, value);
        }
        return S_OK;
    }

    bool hideApps =
        g_settings.taskbarAppTooltipMode.load(std::memory_order_relaxed) ==
        ToolTipMode::Hidden;
    bool hideStart =
        g_settings.startButtonTooltipMode.load(std::memory_order_relaxed) ==
        ToolTipMode::Hidden;
    bool hideTray =
        g_settings.systemTrayTooltipMode.load(std::memory_order_relaxed) ==
        ToolTipMode::Hidden;
    bool hideDrawer =
        g_settings.trayOverflowTooltipMode.load(std::memory_order_relaxed) ==
        ToolTipMode::Hidden;

    if (hideApps && hideStart && hideTray && hideDrawer) {
        // All areas suppressed: always suppress with zero overhead
        return S_OK;
    }

    if (!hideApps && !hideStart && !hideTray && !hideDrawer) {
        // All areas visible: allow opening immediately with zero overhead
        return g_toolTipPutIsOpenOriginal ? g_toolTipPutIsOpenOriginal(pThis, value) : S_OK;
    }

    ToolTipArea area = IdentifyToolTipArea(pThis);
    if (IsAreaSuppressed(area)) {
        // Hidden area: always suppress permanently
        return S_OK;
    }

    if (g_toolTipPutIsOpenOriginal) {
        return g_toolTipPutIsOpenOriginal(pThis, value);
    }
    return S_OK;
}

static bool SuppressToolTip(void* pToolTip) {
    if (!g_taskbarThreadId.load(std::memory_order_relaxed)) {
        g_taskbarThreadId.store(GetCurrentThreadId(),
                                std::memory_order_relaxed);
    }

    if (!pToolTip) {
        return false;
    }

    void* pIToolTip = *(reinterpret_cast<void**>(pToolTip));
    if (!pIToolTip) {
        return false;
    }

    // Verify and obtain true IToolTip vtable via QueryInterface
    IUnknown* unk = reinterpret_cast<IUnknown*>(pIToolTip);
    ComPtr<IToolTipAbi> spToolTip;
    if (FAILED(unk->QueryInterface(kIID_IToolTip, &spToolTip)) || !spToolTip) {
        return false;
    }

    void** vtable = *reinterpret_cast<void***>(spToolTip.Get());
    if (!vtable || !vtable[9]) {
        return false;
    }

    auto put_IsOpen = reinterpret_cast<ToolTip_put_IsOpen_t>(vtable[9]);

    // Install global hook on ToolTip::put_IsOpen exactly once if not already hooked eagerly
    if (!g_putIsOpenHooked.exchange(true)) {
        WindhawkUtils::SetFunctionHook(
            reinterpret_cast<void*>(put_IsOpen),
            reinterpret_cast<void*>(ToolTip_put_IsOpen_Hook),
            reinterpret_cast<void**>(&g_toolTipPutIsOpenOriginal));
        Wh_ApplyHookOperations();
        Wh_Log(
            L"[HOOK] Hooked ToolTip::put_IsOpen on first live instance");
    }

    // Immediately close the tooltip instance
    put_IsOpen(spToolTip.Get(), FALSE);
    return true;
}

using RunFromWindowThreadProc_t = void(WINAPI*)(void* parameter);

static UINT GetRunFromWindowThreadMessage() {
    static const UINT message =
        RegisterWindowMessageW(L"Windhawk_RunFromWindowThread_" WH_MOD_ID);
    return message;
}

struct RunFromWindowThreadParam {
    RunFromWindowThreadProc_t proc;
    void* procParam;
};

static LRESULT CALLBACK CallWndProcHook(int nCode,
                                        WPARAM wParam,
                                        LPARAM lParam) {
    if (nCode == HC_ACTION) {
        const auto* cwp = reinterpret_cast<const CWPSTRUCT*>(lParam);
        if (cwp->message == GetRunFromWindowThreadMessage()) {
            auto* param =
                reinterpret_cast<RunFromWindowThreadParam*>(cwp->lParam);
            if (param && param->proc) {
                param->proc(param->procParam);
            }
        }
    }
    return CallNextHookEx(nullptr, nCode, wParam, lParam);
}

static bool RunFromWindowThread(HWND hWnd,
                                RunFromWindowThreadProc_t proc,
                                void* procParam) {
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
        CallWndProcHook,
        nullptr, dwThreadId);
    if (!hook) {
        return false;
    }

    RunFromWindowThreadParam param{proc, procParam};
    SendMessageW(hWnd, GetRunFromWindowThreadMessage(), 0,
                 reinterpret_cast<LPARAM>(&param));

    UnhookWindowsHookEx(hook);
    return true;
}

static void WINAPI EagerHookToolTipOnTaskbarThread(void* /*procParam*/) {
    ComPtr<IToolTipFactoryAbi> spFactory;
    if (FAILED(RoGetActivationFactory(
            HStringReference(L"Windows.UI.Xaml.Controls.ToolTip").Get(),
            kIID_IToolTipFactory, &spFactory)) ||
        !spFactory) {
        return;
    }

    ComPtr<IInspectable> spInner;
    ComPtr<IToolTipAbi> spToolTip;
    if (SUCCEEDED(spFactory->CreateInstance(nullptr, &spInner, &spToolTip)) &&
        spToolTip) {
        void** vtable = *reinterpret_cast<void***>(spToolTip.Get());
        if (vtable && vtable[9]) {
            auto put_IsOpen = reinterpret_cast<ToolTip_put_IsOpen_t>(vtable[9]);
            if (!g_putIsOpenHooked.exchange(true)) {
                WindhawkUtils::SetFunctionHook(
                    reinterpret_cast<void*>(put_IsOpen),
                    reinterpret_cast<void*>(ToolTip_put_IsOpen_Hook),
                    reinterpret_cast<void**>(&g_toolTipPutIsOpenOriginal));
                Wh_ApplyHookOperations();
                Wh_Log(
                    L"[HOOK] Hooked ToolTip::put_IsOpen eagerly on "
                    L"Taskbar UI thread");
            }
        }
    }
}

static void EnsurePutIsOpenHooked() {
    if (!g_putIsOpenHooked.load(std::memory_order_relaxed)) {
        EagerHookToolTipOnTaskbarThread(nullptr);
    }
}

static void InitEagerToolTipHook() {
    HWND hTaskbarWnd = FindCurrentProcessTaskbarWnd();
    if (hTaskbarWnd) {
        g_taskbarWnd.store(hTaskbarWnd, std::memory_order_relaxed);
        DWORD threadId = GetWindowThreadProcessId(hTaskbarWnd, nullptr);
        g_taskbarThreadId.store(threadId, std::memory_order_relaxed);
        Wh_Log(
            L"[HOOK] Dispatching eager ToolTip hook to Taskbar window %p "
            L"(thread %u)",
            hTaskbarWnd, threadId);
        RunFromWindowThread(hTaskbarWnd, EagerHookToolTipOnTaskbarThread,
                            nullptr);
    } else {
        Wh_Log(L"[HOOK] Taskbar window not found yet for eager ToolTip hook");
    }
}

// SystemTray.dll: TaskbarLocationHelpers::PositionTaskbarTooltip
using PositionTaskbarTooltip_t = void(__cdecl*)(void* pToolTip,
                                                void* pTarget,
                                                int location,
                                                bool b1,
                                                bool b2);
static PositionTaskbarTooltip_t PositionTaskbarTooltip_Original = nullptr;

static void __cdecl PositionTaskbarTooltip_Hook(void* pToolTip,
                                                void* pTarget,
                                                int location,
                                                bool b1,
                                                bool b2) {
    EnsurePutIsOpenHooked();
    ClearStartButtonHoverState();
    void* pIToolTip =
        pToolTip ? *(reinterpret_cast<void**>(pToolTip)) : nullptr;

    bool isOverflow = false;
    void* pITarget = pTarget ? *(reinterpret_cast<void**>(pTarget)) : nullptr;
    if (pITarget &&
        IsInNotificationAreaOverflow(static_cast<IUnknown*>(pITarget))) {
        isOverflow = true;
    }

    ToolTipArea area =
        isOverflow ? ToolTipArea::TrayOverflow : ToolTipArea::SystemTray;
    if (area == ToolTipArea::SystemTray) {
        RecordSecondaryTrayHit();
    }
    if (pIToolTip) {
        RegisterToolTip(pIToolTip, area);
    }

    if (!IsAreaSuppressed(area)) {
        if (PositionTaskbarTooltip_Original) {
            PositionTaskbarTooltip_Original(pToolTip, pTarget, location, b1,
                                            b2);
        }
        return;
    }

    if (!SuppressToolTip(pToolTip) && PositionTaskbarTooltip_Original) {
        PositionTaskbarTooltip_Original(pToolTip, pTarget, location, b1, b2);
    }
}

// SystemTray.dll & Taskbar.View.dll: TaskbarLocationHelpers::ApplyTaskbarTooltipPlacement (4 params)
using ApplyTaskbarTooltipPlacement_t = void(__cdecl*)(void* pToolTip,
                                                      int location,
                                                      WinrtSize size1,
                                                      WinrtSize size2);

static ApplyTaskbarTooltipPlacement_t
    ApplyTaskbarTooltipPlacement_Tray_Original = nullptr;

static void __cdecl ApplyTaskbarTooltipPlacement_Tray_Hook(void* pToolTip,
                                                           int location,
                                                           WinrtSize size1,
                                                           WinrtSize size2) {
    EnsurePutIsOpenHooked();
    ClearStartButtonHoverState();
    void* pIToolTip =
        pToolTip ? *(reinterpret_cast<void**>(pToolTip)) : nullptr;

    ToolTipArea area = ToolTipArea::SystemTray;
    if (pIToolTip) {
        area = LookupRegisteredToolTip(pIToolTip);
        if (area == ToolTipArea::Unknown) {
            ToolTipArea inspected = InspectPlacementTargetArea(pIToolTip);
            area = (inspected == ToolTipArea::TrayOverflow)
                       ? ToolTipArea::TrayOverflow
                       : ToolTipArea::SystemTray;
            RegisterToolTip(pIToolTip, area);
        }
    }

    if (area == ToolTipArea::SystemTray) {
        RecordSecondaryTrayHit();
    }

    if (!IsAreaSuppressed(area)) {
        if (ApplyTaskbarTooltipPlacement_Tray_Original) {
            ApplyTaskbarTooltipPlacement_Tray_Original(pToolTip, location,
                                                       size1, size2);
        }
        return;
    }

    if (!SuppressToolTip(pToolTip) &&
        ApplyTaskbarTooltipPlacement_Tray_Original) {
        ApplyTaskbarTooltipPlacement_Tray_Original(pToolTip, location, size1,
                                                   size2);
    }
}

static ApplyTaskbarTooltipPlacement_t
    ApplyTaskbarTooltipPlacement_View_Original = nullptr;

static void __cdecl ApplyTaskbarTooltipPlacement_View_Hook(void* pToolTip,
                                                           int location,
                                                           WinrtSize size1,
                                                           WinrtSize size2) {
    EnsurePutIsOpenHooked();
    void* pIToolTip =
        pToolTip ? *(reinterpret_cast<void**>(pToolTip)) : nullptr;
    ToolTipArea area =
        (t_startButtonHoverDepth > 0) ? ToolTipArea::StartButton
                                      : ToolTipArea::TaskbarApp;
    if (pIToolTip) {
        if (t_startButtonHoverDepth > 0) {
            RegisterToolTip(pIToolTip, ToolTipArea::StartButton);
        } else {
            ToolTipArea cached = LookupRegisteredToolTip(pIToolTip);
            if (cached != ToolTipArea::Unknown) {
                area = cached;
            } else {
                ToolTipArea inspected = InspectPlacementTargetArea(pIToolTip);
                area = (inspected == ToolTipArea::StartButton)
                           ? ToolTipArea::StartButton
                           : ToolTipArea::TaskbarApp;
                RegisterToolTip(pIToolTip, area);
            }
        }
    }
    if (!IsAreaSuppressed(area)) {
        if (ApplyTaskbarTooltipPlacement_View_Original) {
            ApplyTaskbarTooltipPlacement_View_Original(pToolTip, location,
                                                       size1, size2);
        }
        return;
    }
    if (!SuppressToolTip(pToolTip) &&
        ApplyTaskbarTooltipPlacement_View_Original) {
        ApplyTaskbarTooltipPlacement_View_Original(pToolTip, location, size1,
                                                   size2);
    }
}

// Taskbar.View.dll: TaskbarLocationHelpers::ApplyTaskbarTooltipPlacement (6 params)
using ApplyTaskbarTooltipPlacement6_t = void(__cdecl*)(void* pToolTip,
                                                       int location,
                                                       WinrtSize size1,
                                                       WinrtSize size2,
                                                       bool b1,
                                                       bool b2);
static ApplyTaskbarTooltipPlacement6_t ApplyTaskbarTooltipPlacement6_Original =
    nullptr;

static void __cdecl ApplyTaskbarTooltipPlacement6_Hook(void* pToolTip,
                                                       int location,
                                                       WinrtSize size1,
                                                       WinrtSize size2,
                                                       bool b1,
                                                       bool b2) {
    EnsurePutIsOpenHooked();
    void* pIToolTip =
        pToolTip ? *(reinterpret_cast<void**>(pToolTip)) : nullptr;
    ToolTipArea area =
        (t_startButtonHoverDepth > 0) ? ToolTipArea::StartButton
                                      : ToolTipArea::TaskbarApp;
    if (pIToolTip) {
        if (t_startButtonHoverDepth > 0) {
            RegisterToolTip(pIToolTip, ToolTipArea::StartButton);
        } else {
            ToolTipArea cached = LookupRegisteredToolTip(pIToolTip);
            if (cached != ToolTipArea::Unknown) {
                area = cached;
            } else {
                ToolTipArea inspected = InspectPlacementTargetArea(pIToolTip);
                area = (inspected == ToolTipArea::StartButton)
                           ? ToolTipArea::StartButton
                           : ToolTipArea::TaskbarApp;
                RegisterToolTip(pIToolTip, area);
            }
        }
    }
    if (!IsAreaSuppressed(area)) {
        if (ApplyTaskbarTooltipPlacement6_Original) {
            ApplyTaskbarTooltipPlacement6_Original(pToolTip, location, size1,
                                                   size2, b1, b2);
        }
        return;
    }
    if (!SuppressToolTip(pToolTip) && ApplyTaskbarTooltipPlacement6_Original) {
        ApplyTaskbarTooltipPlacement6_Original(pToolTip, location, size1, size2,
                                               b1, b2);
    }
}

// Hover state hooks in Taskbar.View.dll
using ExperienceToggleButton_UpdateHover_t = void(__cdecl*)(void* pThis,
                                                            bool isHover);
static ExperienceToggleButton_UpdateHover_t
    ExperienceToggleButton_UpdateHover_Original = nullptr;

static void RegisterStartButtonToolTipFromInstance(void* pThis) {
    if (!pThis) {
        return;
    }
    // In C++/WinRT composable classes (ExperienceToggleButton :
    // ToggleButtonT), offset +sizeof(void*) holds m_inner (the base
    // ToggleButton IInspectable*).
    auto* pInner = *(reinterpret_cast<IUnknown* const*>(pThis) + 1);
    if (!pInner || !IsElementStartButton(pInner)) {
        return;
    }
    ComPtr<IInspectable> spDepObj;
    if (FAILED(pInner->QueryInterface(kIID_IDependencyObject, &spDepObj)) ||
        !spDepObj) {
        return;
    }

    ComPtr<IToolTipServiceStaticsAbi> spService;
    if (FAILED(RoGetActivationFactory(
            HStringReference(L"Windows.UI.Xaml.Controls.ToolTipService").Get(),
            kIID_IToolTipServiceStatics, &spService)) ||
        !spService) {
        return;
    }

    ComPtr<IInspectable> spToolTipObj;
    if (SUCCEEDED(spService->GetToolTip(spDepObj.Get(), &spToolTipObj)) &&
        spToolTipObj) {
        ComPtr<IToolTipAbi> spToolTip;
        if (SUCCEEDED(spToolTipObj->QueryInterface(kIID_IToolTip, &spToolTip)) &&
            spToolTip) {
            RegisterToolTip(spToolTip.Get(), ToolTipArea::StartButton);
            if (IsAreaSuppressed(ToolTipArea::StartButton)) {
                spToolTip->put_IsOpen(FALSE);
            }
        }
    }
}

static void __cdecl ExperienceToggleButton_UpdateHover_Hook(void* pThis,
                                                            bool isHover) {
    EnsurePutIsOpenHooked();
    auto* pInner = pThis ? *(reinterpret_cast<IUnknown* const*>(pThis) + 1)
                         : nullptr;
    if (pInner && IsElementStartButton(pInner)) {
        if (isHover) {
            t_startButtonHovered = true;
            t_hasStartButtonAnchor =
                (GetCursorPos(&t_startButtonAnchorPt) != FALSE);
        } else {
            ClearStartButtonHoverState();
        }
        RegisterStartButtonToolTipFromInstance(pThis);
        StartButtonHoverScope scope;
        if (ExperienceToggleButton_UpdateHover_Original) {
            ExperienceToggleButton_UpdateHover_Original(pThis, isHover);
        }
    } else {
        ClearStartButtonHoverState();
        if (ExperienceToggleButton_UpdateHover_Original) {
            ExperienceToggleButton_UpdateHover_Original(pThis, isHover);
        }
    }
}

using TaskListButton_UpdateHover_t = void(__cdecl*)(void* pThis);
static TaskListButton_UpdateHover_t TaskListButton_UpdateHover_Original =
    nullptr;

static void __cdecl TaskListButton_UpdateHover_Hook(void* pThis) {
    EnsurePutIsOpenHooked();
    ClearStartButtonHoverState();
    ClampSecondaryTrayForTaskListHover();
    if (!IsAreaSuppressed(ToolTipArea::TaskbarApp)) {
        if (TaskListButton_UpdateHover_Original) {
            TaskListButton_UpdateHover_Original(pThis);
        }
    }
}

using OverflowToggleButton_UpdateHover_t = void(__cdecl*)(void* pThis);
static OverflowToggleButton_UpdateHover_t
    OverflowToggleButton_UpdateHover_Original = nullptr;

static void __cdecl OverflowToggleButton_UpdateHover_Hook(void* pThis) {
    EnsurePutIsOpenHooked();
    ClearStartButtonHoverState();
    if (!IsAreaSuppressed(ToolTipArea::TaskbarApp)) {
        if (OverflowToggleButton_UpdateHover_Original) {
            OverflowToggleButton_UpdateHover_Original(pThis);
        }
    }
}

// Hover state hook in SystemTray.dll
static std::atomic<bool> g_systemTrayHooked{false};
static std::atomic<bool> g_taskbarViewHooked{false};

static bool HookSystemTraySymbols(HMODULE module) {
    Wh_Log(L"[HOOK] Hooking SystemTray symbols (module=%p)", module);
    // SystemTray.dll
    WindhawkUtils::SYMBOL_HOOK systemTrayHooks[] = {
        {
            {
                LR"(void __cdecl TaskbarLocationHelpers::PositionTaskbarTooltip(struct winrt::Windows::UI::Xaml::Controls::ToolTip const &,struct winrt::Windows::UI::Xaml::FrameworkElement const &,enum winrt::WindowsUdk::UI::Shell::TaskbarLocation,bool,bool))",
                LR"(void __cdecl TaskbarLocationHelpers::PositionTaskbarTooltip(struct winrt::Windows::UI::Xaml::Controls::ToolTip const &,struct winrt::Windows::UI::Xaml::FrameworkElement const &,enum winrt::WindowsUdk::Shell::TaskbarLocation,bool,bool))",
            },
            &PositionTaskbarTooltip_Original,
            PositionTaskbarTooltip_Hook,
            true,
        },
        {
            {
                LR"(void __cdecl TaskbarLocationHelpers::ApplyTaskbarTooltipPlacement(struct winrt::Windows::UI::Xaml::Controls::ToolTip const &,enum winrt::WindowsUdk::UI::Shell::TaskbarLocation,struct winrt::Windows::Foundation::Size,struct winrt::Windows::Foundation::Size))",
                LR"(void __cdecl TaskbarLocationHelpers::ApplyTaskbarTooltipPlacement(struct winrt::Windows::UI::Xaml::Controls::ToolTip const &,enum winrt::WindowsUdk::Shell::TaskbarLocation,struct winrt::Windows::Foundation::Size,struct winrt::Windows::Foundation::Size))",
            },
            &ApplyTaskbarTooltipPlacement_Tray_Original,
            ApplyTaskbarTooltipPlacement_Tray_Hook,
            true,
        },
    };

    bool res = WindhawkUtils::HookSymbols(module, systemTrayHooks,
                                          ARRAYSIZE(systemTrayHooks));
    if (!res) {
        Wh_Log(L"[HOOK] HookSystemTraySymbols failed or partially degraded");
    } else {
        Wh_Log(L"[HOOK] HookSystemTraySymbols completed (result=1)");
    }
    return res;
}

static bool HookTaskbarViewSymbols(HMODULE module) {
    Wh_Log(L"[HOOK] Hooking Taskbar.View symbols (module=%p)", module);
    // Taskbar.View.dll
    WindhawkUtils::SYMBOL_HOOK taskbarViewHooks[] = {
        {
            {
                LR"(public: void __cdecl winrt::Taskbar::implementation::ExperienceToggleButton::UpdateToolTipPlacementForHoverState(bool))",
            },
            &ExperienceToggleButton_UpdateHover_Original,
            ExperienceToggleButton_UpdateHover_Hook,
            true,
        },
        {
            {
                LR"(public: void __cdecl winrt::Taskbar::implementation::TaskListButton::UpdateToolTipPlacementForHoverState(void))",
            },
            &TaskListButton_UpdateHover_Original,
            TaskListButton_UpdateHover_Hook,
            true,
        },
        {
            {
                LR"(public: void __cdecl winrt::Taskbar::implementation::OverflowToggleButton::UpdateToolTipPlacementForHoverState(void))",
            },
            &OverflowToggleButton_UpdateHover_Original,
            OverflowToggleButton_UpdateHover_Hook,
            true,
        },
        {
            {
                LR"(void __cdecl TaskbarLocationHelpers::ApplyTaskbarTooltipPlacement(struct winrt::Windows::UI::Xaml::Controls::ToolTip const &,enum winrt::WindowsUdk::UI::Shell::TaskbarLocation,struct winrt::Windows::Foundation::Size,struct winrt::Windows::Foundation::Size,bool,bool))",
                LR"(void __cdecl TaskbarLocationHelpers::ApplyTaskbarTooltipPlacement(struct winrt::Windows::UI::Xaml::Controls::ToolTip const &,enum winrt::WindowsUdk::Shell::TaskbarLocation,struct winrt::Windows::Foundation::Size,struct winrt::Windows::Foundation::Size,bool,bool))",
            },
            &ApplyTaskbarTooltipPlacement6_Original,
            ApplyTaskbarTooltipPlacement6_Hook,
            true,
        },
        {
            {
                LR"(void __cdecl TaskbarLocationHelpers::ApplyTaskbarTooltipPlacement(struct winrt::Windows::UI::Xaml::Controls::ToolTip const &,enum winrt::WindowsUdk::UI::Shell::TaskbarLocation,struct winrt::Windows::Foundation::Size,struct winrt::Windows::Foundation::Size))",
                LR"(void __cdecl TaskbarLocationHelpers::ApplyTaskbarTooltipPlacement(struct winrt::Windows::UI::Xaml::Controls::ToolTip const &,enum winrt::WindowsUdk::Shell::TaskbarLocation,struct winrt::Windows::Foundation::Size,struct winrt::Windows::Foundation::Size))",
            },
            &ApplyTaskbarTooltipPlacement_View_Original,
            ApplyTaskbarTooltipPlacement_View_Hook,
            true,
        },
    };

    bool res = WindhawkUtils::HookSymbols(module, taskbarViewHooks,
                                          ARRAYSIZE(taskbarViewHooks));
    if (!res) {
        Wh_Log(L"[HOOK] HookTaskbarViewSymbols failed or partially degraded");
    } else {
        Wh_Log(L"[HOOK] HookTaskbarViewSymbols completed (result=1)");
    }
    return res;
}

static void HandleLoadedModule(HMODULE module) {
    if (!module) {
        return;
    }

    if (!g_systemTrayHooked && GetModuleHandleW(L"SystemTray.dll") == module) {
        if (!g_systemTrayHooked.exchange(true)) {
            Wh_Log(L"[INIT] Loaded SystemTray.dll dynamically");
            HookSystemTraySymbols(module);
            Wh_ApplyHookOperations();
        }
    } else if (!g_taskbarViewHooked &&
               GetModuleHandleW(L"Taskbar.View.dll") == module) {
        if (!g_taskbarViewHooked.exchange(true)) {
            Wh_Log(L"[INIT] Loaded Taskbar.View.dll dynamically");
            HookTaskbarViewSymbols(module);
            Wh_ApplyHookOperations();
        }
    }
}

using LoadLibraryExW_t = decltype(&LoadLibraryExW);
static LoadLibraryExW_t LoadLibraryExW_Original = nullptr;

static HMODULE WINAPI LoadLibraryExW_Hook(LPCWSTR lpLibFileName,
                                          HANDLE hFile,
                                          DWORD dwFlags) {
    HMODULE module = LoadLibraryExW_Original(lpLibFileName, hFile, dwFlags);
    if (module) {
        HandleLoadedModule(module);
    }
    return module;
}

BOOL Wh_ModInit() {
    Wh_Log(L"[INIT] Initializing Hide Taskbar Tooltips mod v" WH_MOD_VERSION);

    if (!IsWindows11OrGreater()) {
        Wh_Log(L"[INIT] Only Windows 11 is supported");
        return FALSE;
    }

    g_uninitializing.store(false, std::memory_order_relaxed);
    LoadSettings();

    HWND hTaskbarWnd = FindCurrentProcessTaskbarWnd();
    if (hTaskbarWnd) {
        g_taskbarWnd.store(hTaskbarWnd, std::memory_order_relaxed);
        g_taskbarThreadId.store(GetWindowThreadProcessId(hTaskbarWnd, nullptr),
                                std::memory_order_relaxed);
    }

    bool hookedAny = false;

    WindhawkUtils::SetFunctionHook(SystemParametersInfoW,
                                   SystemParametersInfoW_Hook,
                                   &SystemParametersInfoW_Original);

    if (HMODULE systemTrayModule = GetModuleHandleW(L"SystemTray.dll")) {
        g_systemTrayHooked = true;
        if (HookSystemTraySymbols(systemTrayModule)) {
            hookedAny = true;
        }
    }

    if (HMODULE taskbarViewModule = GetModuleHandleW(L"Taskbar.View.dll")) {
        g_taskbarViewHooked = true;
        if (HookTaskbarViewSymbols(taskbarViewModule)) {
            hookedAny = true;
        }
    }

    bool waitingForModules = false;
    if (!g_systemTrayHooked || !g_taskbarViewHooked) {
        HMODULE kernelBaseModule = GetModuleHandleW(L"kernelbase.dll");
        if (kernelBaseModule) {
            auto pKernelBaseLoadLibraryExW =
                reinterpret_cast<decltype(&LoadLibraryExW)>(
                    GetProcAddress(kernelBaseModule, "LoadLibraryExW"));
            if (pKernelBaseLoadLibraryExW) {
                WindhawkUtils::SetFunctionHook(pKernelBaseLoadLibraryExW,
                                               LoadLibraryExW_Hook,
                                               &LoadLibraryExW_Original);
                waitingForModules = true;
            }
        }
    }

    return hookedAny || waitingForModules;
}

void Wh_ModAfterInit() {
    InitEagerToolTipHook();
    Wh_Log(
        L"[INIT] Hide Taskbar Tooltips active (systemTray=%d, taskbarView=%d)",
        static_cast<int>(g_systemTrayHooked.load()),
        static_cast<int>(g_taskbarViewHooked.load()));
}

void Wh_ModSettingsChanged() {
    LoadSettings();
    Wh_Log(
        L"[SETTINGS] Updated settings (taskbarApp=%s/%dms, "
        L"startButton=%s/%dms, systemTray=%s/%dms, trayOverflow=%s/%dms)",
        ToolTipModeName(
            g_settings.taskbarAppTooltipMode.load(std::memory_order_relaxed)),
        g_settings.taskbarAppHoverDelayMs.load(std::memory_order_relaxed),
        ToolTipModeName(
            g_settings.startButtonTooltipMode.load(std::memory_order_relaxed)),
        g_settings.startButtonHoverDelayMs.load(std::memory_order_relaxed),
        ToolTipModeName(
            g_settings.systemTrayTooltipMode.load(std::memory_order_relaxed)),
        g_settings.systemTrayHoverDelayMs.load(std::memory_order_relaxed),
        ToolTipModeName(
            g_settings.trayOverflowTooltipMode.load(std::memory_order_relaxed)),
        g_settings.trayOverflowHoverDelayMs.load(std::memory_order_relaxed));
}

void Wh_ModBeforeUninit() {
    g_uninitializing.store(true, std::memory_order_relaxed);
}

void Wh_ModUninit() {
    Wh_Log(L"[UNINIT] Uninitializing Hide Taskbar Tooltips mod");
    {
        std::lock_guard<std::mutex> lock(s_toolTipsMutex);
        s_trackedToolTips.clear();
    }
    {
        std::lock_guard<std::mutex> lock(s_secondaryTrayMutex);
        s_secondaryTrayRects.clear();
    }
}

// ==WindhawkMod==
// @id              quick-settings-extra-dim
// @name            Extra Dim in Quick Settings
// @description     Adds a display dimming slider and an on/off button below the volume slider.
// @version         1.5
// @author          DoubleCrunch
// @github          https://github.com/Double-Crunch
// @include         ShellHost.exe
// @include         explorer.exe
// @architecture    x86-64
// @license         MIT
// @compilerOptions -ladvapi32 -lcomctl32 -lgdi32 -lole32 -loleaut32 -lruntimeobject -luuid
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
Quick Settings has an Extra Dim slider below the Windows sliders, with a
power toggle on its right. While the toggle is on, the slider sets the
opacity of a click-through black layer on each connected display. The
maximum is 90%. Hover over the slider and scroll up to increase dimming
or down to decrease it by 3 percentage points per notch. To use the same
shortcut over the network icon on the primary taskbar, turn on
**Enable scrolling on network icon** in Settings. The mod remembers the level
and toggle across shell restarts.

Targets the Windows 11 25H2 Quick Settings layout hosted by ShellHost.exe.
**Disable dimming** in the mod's Settings turns off all overlays, including
when Quick Settings is unavailable. The stored level and toggle are restored
when this setting is turned off. The Quick Settings controls are greyed out
and the shortcuts are released while dimming is disabled.

The global shortcuts can be changed in Windhawk Settings. By default,
Win+Shift+D toggles dimming, and Win+Shift+[ or Win+Shift+] changes the level
by 3 percentage points. The bracket shortcuts use Windows' OEM bracket key
codes, so their physical keys can vary by keyboard layout. You can also use
keys such as Left and Right.

Inspired by Extra Dim by DpakB. This mod puts software dimming in Quick
Settings, with no separate tray icon or control panel. It works alongside
the display's native brightness controls, including on external monitors.
The Control Center discovery technique is documented by the Windows 11
Control Center Buttons project.

![Extra Dim slider in Windows Quick Settings](https://i.imgur.com/7s0EFgn.png)
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- DisableDimming: false
  $name: Disable dimming
  $description: Temporarily turn off dimming even when the Quick Settings toggle is on.
- ToggleHotkey: "Win + Shift + D"
  $name: Toggle dimming hotkey
  $description: Enter a shortcut such as Win + Shift + D. Clear the field to disable it.
- LowerHotkey: "Win + Shift + ["
  $name: Lower dimming by 3% hotkey
  $description: The [ key is the US-layout label for this shortcut. On another layout, try Ctrl + Alt + Left. Clear to disable.
- RaiseHotkey: "Win + Shift + ]"
  $name: Raise dimming by 3% hotkey
  $description: The ] key is the US-layout label for this shortcut. On another layout, try Ctrl + Alt + Right. Clear to disable.
- EnableNetworkIconScrolling: false
  $name: Enable scrolling on network icon
  $description: Adjust Extra Dim by scrolling over the Wi-Fi or network icon on the primary taskbar.
*/
// ==/WindhawkModSettings==

#include <sddl.h>
#include <windhawk_utils.h>
#undef GetCurrentTime
#include <winrt/Windows.Foundation.Collections.h>
#include <winrt/Windows.UI.Input.h>
#include <winrt/Windows.UI.Xaml.Automation.h>
#include <winrt/Windows.UI.Xaml.Controls.h>
#include <winrt/Windows.UI.Xaml.Controls.Primitives.h>
#include <winrt/Windows.UI.Xaml.Input.h>
#include <winrt/Windows.UI.Xaml.Media.h>

#include <algorithm>
#include <atomic>
#include <cmath>
#include <cwchar>
#include <cwctype>
#include <optional>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

namespace {
using namespace winrt::Windows::UI::Xaml;
using namespace winrt::Windows::UI::Xaml::Controls;
using winrt::Windows::Foundation::IInspectable;
using winrt::Windows::Foundation::IReference;

constexpr wchar_t kOverlayClass[] = L"Windhawk.QuickSettingsExtraDim.Overlay";
constexpr wchar_t kControllerClass[] = L"Windhawk.QuickSettingsExtraDim.Controller";
constexpr wchar_t kRendererClass[] = L"Windhawk.QuickSettingsExtraDim.Renderer";
constexpr UINT kDetach = WM_APP + 1;
constexpr UINT kSyncDimControls = WM_APP + 2;
constexpr UINT kToggleHotkey = 1;
constexpr UINT kLowerHotkey = 2;
constexpr UINT kRaiseHotkey = 3;
constexpr UINT_PTR kSaveStateTimer = 2;
constexpr UINT kSaveStateDelay = 250;
constexpr DWORD kEnabledFlag = 0x100;
constexpr int kDefaultDim = 35;
constexpr int kMaxDim = 90;
constexpr double kRowHeight = 40;

HINSTANCE g_instance;
std::atomic<HWND> g_controller;
std::atomic<bool> g_unloading;
bool g_isExplorer;
HWND g_renderer;
winrt::handle g_stateChanged;
winrt::handle g_stateMapping;
volatile LONG* g_liveState;
std::wstring g_stateValue;
int g_savedState = -1;
std::atomic<bool> g_reloadHotkeys;
bool g_syncingControls;
winrt::handle g_rendererStop;
winrt::handle g_rendererThread;
bool g_dimEnabled;
int g_dimLevel = kDefaultDim;

bool ValidState(int value) {
    return value >= 0 && (value & ~(kEnabledFlag | 0xFFu)) == 0 &&
           (value & 0xFFu) <= kMaxDim;
}

int ReadStoredState() {
    const int stored = Wh_GetIntValue(g_stateValue.c_str(), -1);
    return ValidState(stored) ? stored : kDefaultDim;
}

bool InitDimChannel() {
    winrt::handle token;
    alignas(TOKEN_USER) BYTE buffer[sizeof(TOKEN_USER) + SECURITY_MAX_SID_SIZE];
    DWORD size = 0;
    if (!OpenProcessToken(GetCurrentProcess(), TOKEN_QUERY, token.put()) ||
        !GetTokenInformation(token.get(), TokenUser, buffer, sizeof(buffer), &size)) {
        return false;
    }

    PWSTR userSid = nullptr;
    const auto* user = reinterpret_cast<const TOKEN_USER*>(buffer);
    if (!ConvertSidToStringSidW(user->User.Sid, &userSid)) {
        return false;
    }
    g_stateValue = L"State_";
    g_stateValue += userSid;
    LocalFree(userSid);

    const std::wstring baseName = L"Local\\Windhawk_" WH_MOD_ID L"_" + g_stateValue;
    g_stateChanged.attach(CreateEventW(nullptr, FALSE, FALSE, (baseName + L"_Changed").c_str()));
    g_stateMapping.attach(CreateFileMappingW(INVALID_HANDLE_VALUE, nullptr, PAGE_READWRITE,
        0, sizeof(LONG), (baseName + L"_Live").c_str()));
    if (!g_stateChanged || !g_stateMapping) {
        return false;
    }

    g_liveState = static_cast<volatile LONG*>(MapViewOfFile(
        g_stateMapping.get(), FILE_MAP_WRITE, 0, 0, sizeof(LONG)));
    if (!g_liveState) {
        return false;
    }

    // Zero denotes an uninitialized mapping. Keep a newer value published by the other process.
    if (InterlockedCompareExchange(g_liveState, 0, 0) == 0) {
        InterlockedCompareExchange(g_liveState, ReadStoredState() + 1, 0);
    }
    return true;
}

int DecodeLiveState(LONG encoded) {
    return encoded > 0 && ValidState(encoded - 1) ? encoded - 1 : kDefaultDim;
}

int ReadLiveState() {
    return DecodeLiveState(InterlockedCompareExchange(g_liveState, 0, 0));
}

void LoadDimState() {
    const int value = ReadLiveState();
    g_dimLevel = value & 0xFFu;
    g_dimEnabled = (value & kEnabledFlag) != 0;
}

template <typename Update>
void UpdateLiveState(Update update) {
    LONG current = InterlockedCompareExchange(g_liveState, 0, 0);
    for (;;) {
        const LONG next = update(DecodeLiveState(current)) + 1;
        if (next == current) {
            return;
        }

        const LONG observed = InterlockedCompareExchange(g_liveState, next, current);
        if (observed == current) {
            SetEvent(g_stateChanged.get());
            return;
        }
        current = observed;
    }
}

// Explorer saves changes from Quick Settings and the hotkeys.
void FlushDimState() {
    const int state = ReadLiveState();
    if (state != g_savedState) {
        if (Wh_SetIntValue(g_stateValue.c_str(), state)) {
            g_savedState = state;
        } else {
            Wh_Log(L"Saving the Extra Dim state failed");
        }
    }
}

void ScheduleDimSave(HWND hwnd) {
    if (ReadLiveState() != g_savedState &&
        !SetTimer(hwnd, kSaveStateTimer, kSaveStateDelay, nullptr)) {
        FlushDimState();
    }
}

UINT ModifierKey(std::wstring_view name) {
    if (name == L"WIN" || name == L"WINDOWS") return MOD_WIN;
    if (name == L"CTRL" || name == L"CONTROL") return MOD_CONTROL;
    if (name == L"ALT") return MOD_ALT;
    if (name == L"SHIFT") return MOD_SHIFT;
    return 0;
}

UINT MainKey(std::wstring_view name) {
    if (name.size() == 1) {
        const wchar_t key = name.front();
        if ((key >= L'A' && key <= L'Z') || (key >= L'0' && key <= L'9')) {
            return key;
        }
        if (key == L'[') return VK_OEM_4;
        if (key == L']') return VK_OEM_6;
    }

    if (name.size() >= 2 && name.size() <= 3 && name.front() == L'F') {
        UINT number = 0;
        for (wchar_t digit : name.substr(1)) {
            if (digit < L'0' || digit > L'9') {
                return 0;
            }
            number = number * 10 + digit - L'0';
        }
        return number >= 1 && number <= 24 ? VK_F1 + number - 1 : 0;
    }

    constexpr std::pair<std::wstring_view, UINT> keys[]{
        {L"SPACE", VK_SPACE}, {L"UP", VK_UP}, {L"DOWN", VK_DOWN},
        {L"LEFT", VK_LEFT}, {L"RIGHT", VK_RIGHT}, {L"HOME", VK_HOME}, {L"END", VK_END},
        {L"PAGEUP", VK_PRIOR}, {L"PAGEDOWN", VK_NEXT}, {L"INSERT", VK_INSERT},
        {L"DELETE", VK_DELETE}, {L"ESC", VK_ESCAPE}, {L"ENTER", VK_RETURN},
    };

    for (const auto& [label, key] : keys) {
        if (name == label) {
            return key;
        }
    }
    return 0;
}

std::wstring_view TrimHotkeyToken(std::wstring_view token) {
    const auto start = token.find_first_not_of(L" \t");
    if (start == token.npos) {
        return {};
    }
    return token.substr(start, token.find_last_not_of(L" \t") - start + 1);
}

bool ParseHotkey(std::wstring_view text, UINT& modifiers, UINT& key) {
    modifiers = 0;
    while (true) {
        const auto plus = text.find(L'+');
        std::wstring token(TrimHotkeyToken(text.substr(0, plus)));
        for (wchar_t& c : token) {
            c = std::towupper(c);
        }

        if (plus == text.npos) {
            key = MainKey(token);
            return key != 0;
        }

        const UINT modifier = ModifierKey(token);
        if (!modifier || (modifiers & modifier)) {
            return false;
        }
        modifiers |= modifier;
        text.remove_prefix(plus + 1);
    }
}

void UnregisterDimHotkeys(HWND hwnd) {
    UnregisterHotKey(hwnd, kToggleHotkey);
    UnregisterHotKey(hwnd, kLowerHotkey);
    UnregisterHotKey(hwnd, kRaiseHotkey);
}

void RegisterDimHotkeys(HWND hwnd) {
    UnregisterDimHotkeys(hwnd);
    if (Wh_GetIntSetting(L"DisableDimming")) {
        return;
    }

    const auto registerHotkey = [hwnd](UINT id, PCWSTR name) {
        const auto value = WindhawkUtils::StringSetting::make(name);
        const auto text = TrimHotkeyToken(value.get());
        if (text.empty()) {
            return;
        }

        UINT modifiers = 0;
        UINT key = 0;
        if (!ParseHotkey(text, modifiers, key)) {
            Wh_Log(L"Invalid Extra Dim hotkey: %ls (%ls)", name, value.get());
            return;
        }

        const UINT flags = modifiers | (id == kToggleHotkey ? MOD_NOREPEAT : 0);
        if (!RegisterHotKey(hwnd, id, flags, key)) {
            Wh_Log(L"Could not register Extra Dim hotkey %ls: %lu", name, GetLastError());
        }
    };

    registerHotkey(kToggleHotkey, L"ToggleHotkey");
    registerHotkey(kLowerHotkey, L"LowerHotkey");
    registerHotkey(kRaiseHotkey, L"RaiseHotkey");
}

constexpr int kDimStep = 3;

int AdjustDimLevel(int state, int change) {
    const int level = state & 0xFF;
    const int next = std::clamp(level + change, 0, kMaxDim);
    return (state & kEnabledFlag) | next;
}

bool ApplyDimWheel(int delta, int& remainder) {
    const long long total = static_cast<long long>(remainder) + delta;
    const int notches = static_cast<int>(total / WHEEL_DELTA);
    remainder = static_cast<int>(total % WHEEL_DELTA);
    if (!notches) return false;

    UpdateLiveState([notches](int state) {
        return AdjustDimLevel(state, notches * kDimStep);
    });
    return true;
}

int ApplyHotkeyToState(int state, UINT id) {
    if (id == kToggleHotkey) {
        return state ^ kEnabledFlag;
    }

    return AdjustDimLevel(state, id == kRaiseHotkey ? kDimStep : -kDimStep);
}

struct Overlay {
    HWND window;
    RECT bounds;
};

std::vector<Overlay> g_overlays;

struct Placement {
    FrameworkElement element;
    int row;
    int span;
    int appliedRow;
    int appliedSpan;
};

struct Injection {
    Grid host{nullptr};
    Grid controls{nullptr};
    Slider level{nullptr};
    Primitives::ToggleButton toggle{nullptr};
    RowDefinition row{nullptr};
    Primitives::RangeBase::ValueChanged_revoker valueChanged;
    UIElement::PointerWheelChanged_revoker wheelChanged;
    Primitives::ButtonBase::Click_revoker toggleClicked;
    FrameworkElement::LayoutUpdated_revoker layoutUpdated;
    winrt::weak_ref<Slider> nativeVolume;
    winrt::weak_ref<FrameworkElement> nativeOutput;
    winrt::weak_ref<Primitives::ButtonBase> nativeMute;
    std::vector<Placement> placements;
};

// The controller releases the XAML references and event revokers on the UI thread.
[[clang::no_destroy]] std::optional<Injection> g_panel;

struct ScopedMonitorDpi {
    DPI_AWARENESS_CONTEXT previous =
        SetThreadDpiAwarenessContext(DPI_AWARENESS_CONTEXT_PER_MONITOR_AWARE_V2);

    ~ScopedMonitorDpi() {
        if (previous) {
            SetThreadDpiAwarenessContext(previous);
        }
    }
};

LRESULT CALLBACK OverlayProc(HWND hwnd, UINT message, WPARAM wParam, LPARAM lParam) {
    switch (message) {
        case WM_NCHITTEST:
            return HTTRANSPARENT;
        case WM_MOUSEACTIVATE:
            return MA_NOACTIVATE;
    }
    return DefWindowProcW(hwnd, message, wParam, lParam);
}

constexpr UINT_PTR kOverlayOrderTimer = 1;
constexpr UINT kOverlayOrderInterval = 500;
constexpr UINT kOverlayOrderFlags = SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE;

void RemoveOverlays() {
    if (g_renderer) {
        KillTimer(g_renderer, kOverlayOrderTimer);
    }
    for (const auto& layer : g_overlays) {
        DestroyWindow(layer.window);
    }
    g_overlays.clear();
}

BOOL CALLBACK CollectMonitor(HMONITOR, HDC, RECT* rect, LPARAM data) {
    if (rect->right <= rect->left || rect->bottom <= rect->top) {
        return TRUE;
    }
    try {
        reinterpret_cast<std::vector<RECT>*>(data)->push_back(*rect);
        return TRUE;
    } catch (...) {
        return FALSE;
    }
}

HWND CreateDimOverlay(const RECT& rect) {
    constexpr DWORD styles = WS_EX_LAYERED | WS_EX_TRANSPARENT | WS_EX_NOACTIVATE |
                             WS_EX_TOOLWINDOW | WS_EX_TOPMOST;
    constexpr DWORD kNotificationBand = 4;
    using CreateWindowInBandFn =
        HWND(WINAPI*)(DWORD, PCWSTR, PCWSTR, DWORD, int, int, int, int,
                       HWND, HMENU, HINSTANCE, void*, DWORD);
    static const auto createInBand = reinterpret_cast<CreateWindowInBandFn>(
        GetProcAddress(GetModuleHandleW(L"user32.dll"), "CreateWindowInBand"));

    const int width = rect.right - rect.left;
    const int height = rect.bottom - rect.top;

    // Create this window in Explorer so it can use the notification band when
    // Windows allows it. Explorer also outlives the Quick Settings UI.
    if (createInBand) {
        const HWND layer = createInBand(styles, kOverlayClass, L"", WS_POPUP,
            rect.left, rect.top, width, height, nullptr, nullptr, g_instance, nullptr,
            kNotificationBand);
        if (layer) {
            Wh_Log(L"Created an Extra Dim overlay in the notification band");
            return layer;
        }
        Wh_Log(L"Using a desktop Extra Dim overlay. Notification band error: %lu",
               GetLastError());
    }

    return CreateWindowExW(styles, kOverlayClass, L"", WS_POPUP, rect.left, rect.top,
                           width, height, nullptr, nullptr, g_instance, nullptr);
}

bool ApplyDim() {
    if (Wh_GetIntSetting(L"DisableDimming") || !g_dimEnabled || g_dimLevel == 0) {
        RemoveOverlays();
        return true;
    }

    ScopedMonitorDpi dpi;
    std::vector<RECT> monitors;
    if (!EnumDisplayMonitors(nullptr, nullptr, CollectMonitor,
                             reinterpret_cast<LPARAM>(&monitors)) ||
        monitors.empty()) {
        return false;
    }

    const bool sameLayout = monitors.size() == g_overlays.size() &&
        std::equal(monitors.begin(), monitors.end(), g_overlays.begin(),
                   [](const RECT& rect, const Overlay& layer) {
                       return EqualRect(&rect, &layer.bounds) != FALSE;
                   });
    const BYTE alpha = static_cast<BYTE>((g_dimLevel * 255 + 50) / 100);

    if (!sameLayout) {
        RemoveOverlays();
        g_overlays.reserve(monitors.size());
        for (const auto& rect : monitors) {
            const HWND layer = CreateDimOverlay(rect);
            if (!layer) {
                Wh_Log(L"Creating an Extra Dim overlay failed: %lu", GetLastError());
                return false;
            }
            g_overlays.push_back({layer, rect});
        }
    }

    const UINT flags = kOverlayOrderFlags | (sameLayout ? 0 : SWP_SHOWWINDOW);
    for (const auto& layer : g_overlays) {
        // Set opacity before a newly created window is made visible.
        if (!SetLayeredWindowAttributes(layer.window, 0, alpha, LWA_ALPHA) ||
            !SetWindowPos(layer.window, HWND_TOPMOST, 0, 0, 0, 0, flags)) {
            Wh_Log(L"Showing an Extra Dim overlay failed: %lu", GetLastError());
            return false;
        }
    }

    if (!sameLayout) {
        if (!SetTimer(g_renderer, kOverlayOrderTimer, kOverlayOrderInterval, nullptr)) {
            Wh_Log(L"Could not keep the Extra Dim overlay on top: %lu", GetLastError());
        }
    }
    return true;
}

void RefreshDim() {
    LoadDimState();
    try {
        if (ApplyDim()) {
            return;
        }
    } catch (...) {
        Wh_Log(L"Updating the Extra Dim overlays failed");
    }
    RemoveOverlays();
}

FrameworkElement FindNamed(const DependencyObject& root, PCWSTR name, int depth) {
    if (auto element = root.try_as<FrameworkElement>(); element && element.Name() == name) {
        return element;
    }
    if (depth == 0) {
        return nullptr;
    }

    const int children = Media::VisualTreeHelper::GetChildrenCount(root);
    for (int i = 0; i < children; ++i) {
        if (auto result = FindNamed(Media::VisualTreeHelper::GetChild(root, i), name, depth - 1)) {
            return result;
        }
    }
    return nullptr;
}

constexpr UINT_PTR kFindTrayTimer = 3;
constexpr UINT kFindTrayAgain = WM_APP + 3;
constexpr UINT kFindTrayInterval = 500;
constexpr unsigned kMaxTrayAttempts = 60;
using GetTaskbarHostFn = void*(WINAPI*)(void*, void**);
using ReleaseTaskbarHostFn = void(WINAPI*)(void*);

void* g_taskbarSiteVtable;
GetTaskbarHostFn g_getTaskbarHost;
ReleaseTaskbarHostFn g_releaseTaskbarHost;
std::optional<size_t> g_taskbarXamlOffset;
std::atomic<bool> g_networkWheelRequested;
std::atomic<bool> g_trayDimmingDisabled;
std::atomic<HWND> g_trayWindow;
UINT g_refreshTrayWheel;
winrt::weak_ref<FrameworkElement> g_trayRoot;
[[clang::no_destroy]] UIElement::PointerWheelChanged_revoker g_trayWheel;
[[clang::no_destroy]] FrameworkElement::Unloaded_revoker g_trayUnloaded;
unsigned g_findTrayAttempts;
unsigned g_attachTrayAttempts;

void ReadTrayWheelSettings() {
    g_trayDimmingDisabled.store(Wh_GetIntSetting(L"DisableDimming") != 0);
    g_networkWheelRequested.store(Wh_GetIntSetting(L"EnableNetworkIconScrolling") != 0);
}

bool TrayWheelEnabled() {
    return !g_unloading.load() && g_networkWheelRequested.load();
}

std::optional<size_t> ReadTaskbarXamlOffset(const void* frameHeight) {
    // FrameHeight accesses the field containing the taskbar XAML element.
    size_t offset;
#if defined(_M_X64) || defined(__x86_64__)
    // sub rsp, XX / add rcx, XX
    const auto code = static_cast<const BYTE*>(frameHeight);
    if (code[0] != 0x48 || code[1] != 0x83 || code[2] != 0xEC ||
        code[4] != 0x48 || code[5] != 0x83 || code[6] != 0xC1 || code[7] > 0x7F) {
        return std::nullopt;
    }
    offset = code[7];
#elif defined(_M_ARM64) || defined(__aarch64__)
    // pacibsp / stp fp, lr, [sp, #-XX]! / mov fp, sp / ldr xN, [x0, #XX]!
    const auto code = static_cast<const DWORD*>(frameHeight);
    if (code[0] != 0xD503237F || (code[1] & 0xFFC07FFF) != 0xA9807BFD ||
        code[2] != 0x910003FD || (code[3] & 0xFFF00FE0) != 0xF8400C00) {
        return std::nullopt;
    }
    offset = (code[3] >> 12) & 0xFF;
#else
#error "Unsupported taskbar architecture"
#endif
    if (offset % alignof(void*) != 0) {
        return std::nullopt;
    }
    return offset;
}

bool ResolveTaskbarSymbols() {
    const HMODULE module = GetModuleHandleW(L"taskbar.dll");
    if (!module) return false;

    void* frameHeight = nullptr;
    const WindhawkUtils::SYMBOL_HOOK taskbarDllHooks[]{
        {{LR"(const CTaskBand::`vftable'{for `ITaskListWndSite'})"}, &g_taskbarSiteVtable},
        {{LR"(public: virtual class std::shared_ptr<class TaskbarHost> __cdecl CTaskBand::GetTaskbarHost(void)const )"},
         &g_getTaskbarHost},
        {{LR"(public: int __cdecl TaskbarHost::FrameHeight(void)const )"}, &frameHeight},
        {{LR"(public: void __cdecl std::_Ref_count_base::_Decref(void))"}, &g_releaseTaskbarHost},
    };
    if (!WindhawkUtils::HookSymbols(module, taskbarDllHooks, ARRAYSIZE(taskbarDllHooks))) {
        Wh_Log(L"Could not resolve taskbar symbols for the Extra Dim network shortcut");
        return false;
    }

    g_taskbarXamlOffset = ReadTaskbarXamlOffset(frameHeight);
    if (!g_taskbarXamlOffset) {
        Wh_Log(L"Unsupported TaskbarHost::FrameHeight for the Extra Dim network shortcut");
        return false;
    }
    return true;
}

FrameworkElement ReadTaskbarRoot(HWND taskbar) {
    const auto taskband = reinterpret_cast<HWND>(GetPropW(taskbar, L"TaskbandHWND"));
    if (!taskband || !g_taskbarXamlOffset) return nullptr;

    const auto object = static_cast<uintptr_t>(GetWindowLongPtrW(taskband, 0));
    if (!object) return nullptr;

    for (size_t index = 0; index <= 20; ++index) {
        auto site = reinterpret_cast<void*>(object + index * sizeof(void*));
        void* vtable = nullptr;
        if (!ReadProcessMemory(GetCurrentProcess(), site, &vtable, sizeof(vtable), nullptr)) {
            return nullptr;
        }
        if (vtable != g_taskbarSiteVtable) continue;

        void* host[2]{};
        g_getTaskbarHost(site, host);
        FrameworkElement element{nullptr};
        if (host[0]) {
            ::IUnknown* abi = nullptr;
            const auto field = static_cast<const BYTE*>(host[0]) + *g_taskbarXamlOffset;
            if (ReadProcessMemory(GetCurrentProcess(), field, &abi, sizeof(abi), nullptr) && abi) {
                abi->QueryInterface(winrt::guid_of<FrameworkElement>(), winrt::put_abi(element));
            }
        }
        if (host[1]) g_releaseTaskbarHost(host[1]);

        if (element) {
            if (const auto root = element.XamlRoot()) {
                return root.Content().try_as<FrameworkElement>();
            }
        }
        return nullptr;
    }
    return nullptr;
}

bool IsNetworkGlyph(const winrt::hstring& text) {
    if (text.size() != 1) return false;

    const wchar_t glyph = text[0];
    return glyph == L'\uE701' || glyph == L'\uE709' || glyph == L'\uE839' ||
           glyph == L'\uF384' || glyph == L'\uF8CC' ||
           (glyph >= L'\uE86C' && glyph <= L'\uE870') ||
           (glyph >= L'\uEAA1' && glyph <= L'\uEAA5') || glyph == L'\uEAA8' ||
           (glyph >= L'\uEC3C' && glyph <= L'\uEC3F') ||
           (glyph >= L'\uF8C3' && glyph <= L'\uF8CB');
}

bool PointerOverElement(const FrameworkElement& element, const Input::PointerRoutedEventArgs& args) {
    if (element.Visibility() != Visibility::Visible) return false;
    const auto point = args.GetCurrentPoint(element).Position();
    return point.X >= 0 && point.Y >= 0 &&
           point.X < element.ActualWidth() && point.Y < element.ActualHeight();
}

bool PointerOverNetwork(const DependencyObject& node, const Input::PointerRoutedEventArgs& args,
                        FrameworkElement icon = nullptr, int depth = 16) {
    if (const auto element = node.try_as<FrameworkElement>()) {
        if (element.Visibility() != Visibility::Visible) return false;
        const auto type = winrt::get_class_name(element);
        if (type == L"SystemTray.NetworkButton") return PointerOverElement(element, args);
        if (type == L"SystemTray.IconView") icon = element;

        if (const auto text = element.try_as<TextBlock>(); text && IsNetworkGlyph(text.Text())) {
            return PointerOverElement(icon ? icon : element, args);
        }
    }

    if (!depth) return false;
    const int count = Media::VisualTreeHelper::GetChildrenCount(node);
    for (int i = 0; i < count; ++i) {
        if (PointerOverNetwork(Media::VisualTreeHelper::GetChild(node, i), args, icon, depth - 1)) {
            return true;
        }
    }
    return false;
}

bool IsNetworkWheel(const Input::PointerRoutedEventArgs& args) {
    auto source = args.OriginalSource().try_as<DependencyObject>();
    while (source) {
        if (const auto element = source.try_as<FrameworkElement>()) {
            const auto name = element.Name();
            if (name == L"SeparateQuickSettingsXamlNetwork") return PointerOverElement(element, args);
            if (name == L"ControlCenterButton") return PointerOverNetwork(element, args);
        }
        source = Media::VisualTreeHelper::GetParent(source);
    }
    return false;
}

void DisconnectTrayRoot() {
    g_trayWheel.revoke();
    g_trayUnloaded.revoke();
    g_trayRoot = {};
}

bool AttachTrayWheel(HWND taskbar) {
    if (const auto existing = g_trayRoot.get(); existing && existing.IsLoaded()) return true;
    DisconnectTrayRoot();

    const auto root = ReadTaskbarRoot(taskbar);
    if (!root || !root.IsLoaded()) return false;

    g_trayWheel = root.PointerWheelChanged(
        winrt::auto_revoke,
        [remainder = 0](const IInspectable&, const Input::PointerRoutedEventArgs& args) mutable {
            if (!TrayWheelEnabled() || g_trayDimmingDisabled.load()) {
                remainder = 0;
                return;
            }

            try {
                const auto properties = args.GetCurrentPoint(nullptr).Properties();
                const int delta = properties.MouseWheelDelta();
                if (!delta || properties.IsHorizontalMouseWheel() || !IsNetworkWheel(args)) {
                    remainder = 0;
                    return;
                }

                args.Handled(true);
                ApplyDimWheel(delta, remainder);
            } catch (...) {
                Wh_Log(L"Could not handle scrolling over the network icon");
            }
        });
    g_trayUnloaded = root.Unloaded(winrt::auto_revoke, [taskbar](const auto&, const auto&) {
        if (TrayWheelEnabled()) PostMessageW(taskbar, g_refreshTrayWheel, TRUE, 0);
    });
    g_trayRoot = winrt::make_weak(root);
    Wh_Log(L"Extra Dim network icon wheel listener attached");
    return true;
}

LRESULT CALLBACK TrayWindowProc(HWND hwnd, UINT message, WPARAM wParam, LPARAM lParam, DWORD_PTR renderer) {
    if (message == WM_NCDESTROY || (message == g_refreshTrayWheel && lParam)) {
        KillTimer(hwnd, g_refreshTrayWheel);
        DisconnectTrayRoot();
        if (message == WM_NCDESTROY) {
            g_trayWindow.store(nullptr);
            if (TrayWheelEnabled()) {
                PostMessageW(reinterpret_cast<HWND>(renderer), kFindTrayAgain, 0, 0);
            }
        }
    } else if (message == g_refreshTrayWheel ||
               (message == WM_TIMER && wParam == g_refreshTrayWheel)) {
        if (message == g_refreshTrayWheel && wParam) {
            g_attachTrayAttempts = 0;
            DisconnectTrayRoot();
        }

        if (TrayWheelEnabled()) {
            try {
                if (AttachTrayWheel(hwnd)) {
                    KillTimer(hwnd, g_refreshTrayWheel);
                    return 0;
                }
            } catch (...) {
                DisconnectTrayRoot();
            }
            if (++g_attachTrayAttempts < kMaxTrayAttempts) {
                SetTimer(hwnd, g_refreshTrayWheel, kFindTrayInterval, nullptr);
                return 0;
            }
            Wh_Log(L"Could not attach Extra Dim to the taskbar XAML root");
        }
        KillTimer(hwnd, g_refreshTrayWheel);
        return 0;
    }

    return DefSubclassProc(hwnd, message, wParam, lParam);
}

void FindTrayForWheel(HWND renderer) {
    const HWND taskbar = FindWindowW(L"Shell_TrayWnd", nullptr);
    DWORD owner = 0;
    if (!taskbar || !GetWindowThreadProcessId(taskbar, &owner) || owner != GetCurrentProcessId()) {
        if (++g_findTrayAttempts >= kMaxTrayAttempts) KillTimer(renderer, kFindTrayTimer);
        return;
    }
    KillTimer(renderer, kFindTrayTimer);

    if (!g_taskbarXamlOffset && !ResolveTaskbarSymbols()) {
        return;
    }
    // The setting may have changed while Windhawk resolved the symbols.
    if (!TrayWheelEnabled()) return;
    if (!g_refreshTrayWheel) {
        g_refreshTrayWheel = RegisterWindowMessageW(L"Windhawk.ExtraDim.RefreshTrayWheel");
    }
    if (g_refreshTrayWheel &&
        WindhawkUtils::SetWindowSubclassFromAnyThread(
            taskbar, TrayWindowProc, reinterpret_cast<DWORD_PTR>(renderer))) {
        g_trayWindow.store(taskbar);
        PostMessageW(taskbar, g_refreshTrayWheel, TRUE, 0);
    }
}

void RemoveTrayWheel() {
    if (const HWND taskbar = g_trayWindow.exchange(nullptr)) {
        SendMessageW(taskbar, g_refreshTrayWheel, FALSE, 1);
        WindhawkUtils::RemoveWindowSubclassFromAnyThread(taskbar, TrayWindowProc);
    }
}

void UpdateTrayWheel(HWND renderer) {
    if (!TrayWheelEnabled()) {
        KillTimer(renderer, kFindTrayTimer);
        RemoveTrayWheel();
    } else if (!g_trayWindow.load()) {
        g_findTrayAttempts = 0;
        SetTimer(renderer, kFindTrayTimer, kFindTrayInterval, nullptr);
    }
}

void RemovePanel() {
    if (!g_panel) {
        return;
    }

    g_panel->layoutUpdated.revoke();
    g_panel->wheelChanged.revoke();
    g_panel->valueChanged.revoke();
    g_panel->toggleClicked.revoke();

    if (g_panel->host) {
        auto children = g_panel->host.Children();
        uint32_t index = 0;
        if (g_panel->controls && children.IndexOf(g_panel->controls, index)) {
            children.RemoveAt(index);
        }

        for (const auto& placement : g_panel->placements) {
            if (Grid::GetRow(placement.element) == placement.appliedRow) {
                Grid::SetRow(placement.element, placement.row);
            }
            if (Grid::GetRowSpan(placement.element) == placement.appliedSpan) {
                Grid::SetRowSpan(placement.element, placement.span);
            }
        }

        auto rows = g_panel->host.RowDefinitions();
        for (uint32_t i = 0; i < rows.Size(); ++i) {
            if (rows.GetAt(i) == g_panel->row) {
                rows.RemoveAt(i);
                break;
            }
        }
    }
    g_panel.reset();
}

FontIcon MakeIcon(PCWSTR glyph) {
    FontIcon icon;
    icon.FontFamily(Media::FontFamily(L"Segoe Fluent Icons"));
    icon.FontSize(16);
    icon.Glyph(glyph);
    return icon;
}

template <typename T>
T FindControl(const DependencyObject& root, int depth, const DependencyObject& skip = nullptr) {
    if (root == skip) {
        return nullptr;
    }
    if (auto element = root.try_as<T>()) {
        return element;
    }
    if (depth > 0) {
        const int count = Media::VisualTreeHelper::GetChildrenCount(root);
        for (int i = 0; i < count; ++i) {
            if (auto child = FindControl<T>(Media::VisualTreeHelper::GetChild(root, i),
                                            depth - 1, skip)) {
                return child;
            }
        }
    }
    return nullptr;
}

void AlignWithVolume(const FrameworkElement& sliders, const Grid& row, const FontIcon& icon,
                     const Slider& level, const Primitives::ToggleButton& toggle,
                     const FontIcon& toggleIcon) {
    if (!g_panel || row.ActualWidth() <= 0) {
        return;
    }

    auto output = g_panel->nativeOutput.get();
    auto volume = g_panel->nativeVolume.get();
    auto mute = g_panel->nativeMute.get();
    if (!output || !output.IsLoaded() || !volume || !volume.IsLoaded()) {
        output = FindNamed(sliders, L"VolumeL2Button", 20);
        if (!output) {
            return;
        }

        auto parent = Media::VisualTreeHelper::GetParent(output);
        volume = nullptr;
        for (int depth = 0; parent && parent != sliders && depth < 6; ++depth) {
            if ((volume = FindControl<Slider>(parent, 5))) {
                mute = FindControl<Primitives::ButtonBase>(parent, 5, output);
                g_panel->nativeOutput = winrt::make_weak(output);
                g_panel->nativeVolume = winrt::make_weak(volume);
                g_panel->nativeMute = mute ? winrt::make_weak(mute) : nullptr;
                break;
            }
            parent = Media::VisualTreeHelper::GetParent(parent);
        }
    }
    if (!volume || volume.ActualWidth() <= 0 || output.ActualWidth() <= 0) {
        return;
    }

    const auto align = [&row](const FrameworkElement& target, const FrameworkElement& reference) {
        if (reference.ActualWidth() <= 0 || reference.ActualHeight() <= 0) {
            return;
        }

        const float left = reference.TransformToVisual(row).TransformPoint({0, 0}).X;
        if (Grid::GetColumnSpan(target) == 1) {
            Grid::SetColumn(target, 0);
            Grid::SetColumnSpan(target, 3);
            target.HorizontalAlignment(HorizontalAlignment::Left);
        }
        if (target.Margin() != Thickness{left, 0, 0, 0}) {
            target.Margin(Thickness{left, 0, 0, 0});
        }
        if (target.Width() != reference.ActualWidth()) {
            target.Width(reference.ActualWidth());
        }
        if (target.Height() != reference.ActualHeight()) {
            target.Height(reference.ActualHeight());
        }
    };

    align(level, volume);
    align(toggle, output);

    if (mute && mute.IsLoaded()) {
        align(icon, mute);
    }
    if (auto outputIcon = FindControl<FontIcon>(output, 8);
        outputIcon && toggleIcon.FontSize() != outputIcon.FontSize()) {
        toggleIcon.FontSize(outputIcon.FontSize());
    }

    const double height = (std::max)({kRowHeight, volume.ActualHeight(), output.ActualHeight()});
    if (row.Height() != height) {
        row.Height(height);
    }
}

void SyncDimControls() {
    LoadDimState();
    if (!g_panel || !g_panel->level || !g_panel->toggle) {
        return;
    }

    g_syncingControls = true;
    try {
        const bool enabled = !Wh_GetIntSetting(L"DisableDimming");
        g_panel->level.IsEnabled(enabled);
        g_panel->toggle.IsEnabled(enabled);
        g_panel->level.Value(g_dimLevel);
        g_panel->toggle.IsChecked(
            winrt::box_value(enabled && g_dimEnabled).as<IReference<bool>>());
    } catch (...) {
        Wh_Log(L"Could not synchronize Extra Dim controls");
    }
    g_syncingControls = false;
}

Grid BuildControls(const FrameworkElement& sliders) {
    LoadDimState();

    Grid controls;
    controls.Name(L"WindhawkQuickSettingsExtraDim");
    controls.Height(kRowHeight);
    controls.Margin(Thickness{12, 0, 12, 3});

    for (const auto& width : {GridLength{32, GridUnitType::Pixel},
                              GridLength{1, GridUnitType::Star},
                              GridLength{36, GridUnitType::Pixel}}) {
        ColumnDefinition column;
        column.Width(width);
        controls.ColumnDefinitions().Append(column);
    }

    auto icon = MakeIcon(L"\uE706");
    icon.VerticalAlignment(VerticalAlignment::Center);
    Media::TranslateTransform iconOffset;
    iconOffset.Y(-3.5);
    icon.RenderTransform(iconOffset);
    controls.Children().Append(icon);

    Slider level;
    level.Minimum(0);
    level.Maximum(kMaxDim);
    level.StepFrequency(1);
    level.SmallChange(1);
    level.LargeChange(5);
    level.Value(g_dimLevel);
    level.Margin(Thickness{0, 0, 8, 0});
    level.VerticalAlignment(VerticalAlignment::Center);
    Automation::AutomationProperties::SetName(level, L"Extra dim level");
    Grid::SetColumn(level, 1);
    controls.Children().Append(level);

    Primitives::ToggleButton toggle;
    toggle.Width(36);
    toggle.Height(32);

    Media::ScaleTransform scale;
    scale.ScaleX(0.7);
    scale.ScaleY(0.7);
    toggle.RenderTransformOrigin({0.5f, 0.5f});

    Media::TranslateTransform offset;
    offset.Y(-2.0);

    Media::TransformGroup transform;
    transform.Children().Append(scale);
    transform.Children().Append(offset);
    toggle.RenderTransform(transform);

    toggle.Padding(Thickness{0, 0, 0, 0});
    toggle.VerticalAlignment(VerticalAlignment::Center);
    const auto toggleIcon = MakeIcon(L"\uE7E8");
    toggle.Content(toggleIcon);
    toggle.IsChecked(winrt::box_value(g_dimEnabled).as<IReference<bool>>());
    Automation::AutomationProperties::SetName(toggle, L"Extra dim");
    ToolTipService::SetToolTip(toggle, winrt::box_value(L"Toggle extra dim"));
    Grid::SetColumn(toggle, 2);
    controls.Children().Append(toggle);

    g_panel->level = level;
    g_panel->toggle = toggle;

    g_panel->valueChanged = level.ValueChanged(winrt::auto_revoke,
        [](const IInspectable&, const Primitives::RangeBaseValueChangedEventArgs& args) {
            const int next = std::clamp(static_cast<int>(std::lround(args.NewValue())), 0, kMaxDim);
            if (!g_unloading.load() && !g_syncingControls) {
                UpdateLiveState([next](int state) { return (state & kEnabledFlag) | next; });
            }
        });

    g_panel->wheelChanged = level.PointerWheelChanged(
        winrt::auto_revoke,
        [remainder = 0](const IInspectable& sender,
                        const Input::PointerRoutedEventArgs& args) mutable {
            const auto slider = sender.as<Slider>();
            if (g_unloading.load() || !slider.IsEnabled()) {
                return;
            }

            const auto properties = args.GetCurrentPoint(slider).Properties();
            const int delta = properties.MouseWheelDelta();
            if (delta == 0 || properties.IsHorizontalMouseWheel()) {
                return;
            }
            args.Handled(true);

            if (ApplyDimWheel(delta, remainder)) SyncDimControls();
        });

    g_panel->toggleClicked = toggle.Click(winrt::auto_revoke,
        [](const IInspectable& sender, const RoutedEventArgs&) {
            if (!g_unloading.load()) {
                const auto button = sender.as<Primitives::ToggleButton>();
                const auto checked = button.IsChecked();
                const bool enabled = checked && checked.Value();
                UpdateLiveState([enabled](int state) {
                    return (state & 0xFF) | (enabled ? kEnabledFlag : 0);
                });
            }
        });

    g_panel->layoutUpdated = controls.LayoutUpdated(winrt::auto_revoke,
        [group = winrt::make_weak(sliders), row = winrt::make_weak(controls),
         icon, level, toggle, toggleIcon](const IInspectable&, const IInspectable&) {
            if (g_unloading.load()) {
                return;
            }

            try {
                if (const auto panel = row.get()) {
                    if (const auto nativeSliders = group.get()) {
                        AlignWithVolume(nativeSliders, panel, icon, level, toggle, toggleIcon);
                    }
                }
            } catch (...) {
                // Layout can run while the native row is being rebuilt.
            }
        });

    return controls;
}

bool AttachPanel(const FrameworkElement& view) {
    auto host = FindNamed(view, L"L1Grid", 8).try_as<Grid>();
    if (!host) {
        return false;
    }
    if (g_panel && g_panel->host == host) {
        SyncDimControls();
        return true;
    }

    auto children = host.Children();
    FrameworkElement sliders{nullptr};
    for (const auto& child : children) {
        auto element = child.try_as<FrameworkElement>();
        if (element && element.Name() == L"SlidersGroup") {
            sliders = element;
            break;
        }
    }
    if (!sliders) {
        return false;
    }

    auto rows = host.RowDefinitions();
    const int levelRow = Grid::GetRow(sliders);
    const int insertAt = levelRow + Grid::GetRowSpan(sliders);
    if (levelRow < 0 || static_cast<uint32_t>(levelRow) >= rows.Size() ||
        insertAt <= levelRow || static_cast<uint32_t>(insertAt) > rows.Size()) {
        return false;
    }

    RemovePanel();
    g_panel.emplace();
    g_panel->host = host;

    try {
        g_panel->controls = BuildControls(sliders);
        g_panel->row = RowDefinition();
        g_panel->row.Height(GridLength{1, GridUnitType::Auto});

        for (const auto& child : children) {
            auto element = child.try_as<FrameworkElement>();
            if (!element) {
                continue;
            }

            const int row = Grid::GetRow(element);
            const int span = Grid::GetRowSpan(element);
            int newRow = row;
            int newSpan = span;
            if (row >= insertAt) {
                ++newRow;
            } else if (row + span > insertAt ||
                       (row < levelRow && row + span == insertAt &&
                        element.try_as<Border>())) {
                ++newSpan;
            }

            if (row != newRow || span != newSpan) {
                g_panel->placements.push_back({element, row, span, newRow, newSpan});
            }
        }

        rows.InsertAt(insertAt, g_panel->row);
        for (const auto& placement : g_panel->placements) {
            if (placement.row != placement.appliedRow) {
                Grid::SetRow(placement.element, placement.appliedRow);
            }
            if (placement.span != placement.appliedSpan) {
                Grid::SetRowSpan(placement.element, placement.appliedSpan);
            }
        }

        Grid::SetRow(g_panel->controls, insertAt);
        Grid::SetColumn(g_panel->controls, Grid::GetColumn(sliders));
        Grid::SetColumnSpan(g_panel->controls, Grid::GetColumnSpan(sliders));
        children.Append(g_panel->controls);
        SyncDimControls();
    } catch (...) {
        RemovePanel();
        throw;
    }

    Wh_Log(L"Added Extra Dim below the Quick Settings sliders");
    return true;
}

LRESULT CALLBACK ControllerProc(HWND hwnd, UINT message, WPARAM wParam, LPARAM lParam) {
    if (message == kDetach) {
        DestroyWindow(hwnd);
        return 0;
    }

    if (message == kSyncDimControls && !g_unloading.load()) {
        SyncDimControls();
        return 0;
    }

    if (message == WM_DESTROY && g_controller.load() == hwnd) {
        try {
            RemovePanel();
        } catch (...) {
            Wh_Log(L"Removing the Extra Dim row failed: 0x%08X",
                   static_cast<unsigned>(winrt::to_hresult()));
        }
        g_controller.store(nullptr);
        return 0;
    }

    return DefWindowProcW(hwnd, message, wParam, lParam);
}

LRESULT CALLBACK RendererProc(HWND hwnd, UINT message, WPARAM wParam, LPARAM lParam) {
    if (message == WM_HOTKEY && !g_unloading.load() && !Wh_GetIntSetting(L"DisableDimming") &&
        (wParam == kToggleHotkey || wParam == kLowerHotkey || wParam == kRaiseHotkey)) {
        UpdateLiveState([wParam](int state) {
            return ApplyHotkeyToState(state, static_cast<UINT>(wParam));
        });
        return 0;
    }

    if (message == kFindTrayAgain) {
        UpdateTrayWheel(hwnd);
        return 0;
    }

    if (message == WM_TIMER && wParam == kFindTrayTimer) {
        if (TrayWheelEnabled()) {
            FindTrayForWheel(hwnd);
        } else {
            KillTimer(hwnd, kFindTrayTimer);
        }
        return 0;
    }

    if (message == WM_TIMER && wParam == kSaveStateTimer) {
        KillTimer(hwnd, kSaveStateTimer);
        FlushDimState();
        return 0;
    }

    if (message == WM_DISPLAYCHANGE && g_dimEnabled && !g_unloading.load()) {
        RefreshDim();
        return 0;
    }

    if (message == WM_TIMER && wParam == kOverlayOrderTimer) {
        if (!g_unloading.load()) {
            for (const auto& layer : g_overlays) {
                SetWindowPos(layer.window, HWND_TOPMOST, 0, 0, 0, 0, kOverlayOrderFlags);
            }
        }
        return 0;
    }

    return DefWindowProcW(hwnd, message, wParam, lParam);
}

DWORD WINAPI RunRenderer(void*) {
    const HANDLE stop = g_rendererStop.get();

    for (;;) {
        if (const HWND shell = GetShellWindow()) {
            DWORD shellPid = 0;
            GetWindowThreadProcessId(shell, &shellPid);
            if (shellPid) {
                if (shellPid != GetCurrentProcessId()) {
                    return 0;
                }
                break;
            }
        }
        if (WaitForSingleObject(stop, 200) != WAIT_TIMEOUT) {
            return 0;
        }
    }

    const HWND hwnd = CreateWindowExW(WS_EX_TOOLWINDOW | WS_EX_NOACTIVATE,
        kRendererClass, L"", WS_POPUP, 0, 0, 0, 0, nullptr, nullptr, g_instance, nullptr);
    if (!hwnd) {
        Wh_Log(L"Creating the Extra Dim renderer failed: %lu", GetLastError());
        return 1;
    }

    g_renderer = hwnd;
    g_savedState = Wh_GetIntValue(g_stateValue.c_str(), -1);
    RegisterDimHotkeys(hwnd);
    RefreshDim();
    ScheduleDimSave(hwnd);
    UpdateTrayWheel(hwnd);

    HANDLE events[]{stop, g_stateChanged.get()};
    bool quitting = false;
    while (!quitting) {
        const DWORD wait = MsgWaitForMultipleObjectsEx(
            ARRAYSIZE(events), events, INFINITE, QS_ALLINPUT, MWMO_INPUTAVAILABLE);

        if (wait == WAIT_OBJECT_0 + 1) {
            if (g_reloadHotkeys.exchange(false)) {
                RegisterDimHotkeys(hwnd);
                UpdateTrayWheel(hwnd);
            }

            RefreshDim();
            ScheduleDimSave(hwnd);

            if (const HWND controller = FindWindowW(kControllerClass, nullptr)) {
                PostMessageW(controller, kSyncDimControls, 0, 0);
            }
        } else if (wait == WAIT_OBJECT_0 + ARRAYSIZE(events)) {
            MSG msg;
            while (PeekMessageW(&msg, nullptr, 0, 0, PM_REMOVE)) {
                if (msg.message == WM_QUIT ||
                    WaitForSingleObject(stop, 0) == WAIT_OBJECT_0) {
                    quitting = true;
                    break;
                }
                TranslateMessage(&msg);
                DispatchMessageW(&msg);
            }
        } else {
            break;
        }
    }

    UnregisterDimHotkeys(hwnd);
    FlushDimState();
    RemoveOverlays();
    DestroyWindow(hwnd);
    g_renderer = nullptr;
    return 0;
}

bool EnsureController() {
    if (const HWND hwnd = g_controller.load()) {
        return GetWindowThreadProcessId(hwnd, nullptr) == GetCurrentThreadId();
    }

    HWND hwnd = CreateWindowExW(WS_EX_TOOLWINDOW | WS_EX_NOACTIVATE,
                                kControllerClass, L"", WS_POPUP, 0, 0, 0, 0,
                                nullptr, nullptr, g_instance, nullptr);
    if (!hwnd) {
        Wh_Log(L"Creating the Extra Dim controller failed: %lu", GetLastError());
        return false;
    }

    HWND expected = nullptr;
    if (!g_controller.compare_exchange_strong(expected, hwnd)) {
        DestroyWindow(hwnd);
        return GetWindowThreadProcessId(expected, nullptr) == GetCurrentThreadId();
    }
    if (g_unloading.load()) {
        DestroyWindow(hwnd);
        return false;
    }
    return true;
}

using GotFocus = HRESULT(WINAPI*)(void*, void*);
GotFocus g_originalGotFocus;
std::atomic<bool> g_hookAttempted;

HRESULT WINAPI ControlCenterGotFocus(void* self, void* args) {
    const HRESULT result = g_originalGotFocus(self, args);
    if (FAILED(result) || g_unloading.load()) {
        return result;
    }

    try {
        FrameworkElement view{nullptr};
        if (SUCCEEDED(static_cast<::IUnknown*>(self)->QueryInterface(
                winrt::guid_of<FrameworkElement>(), winrt::put_abi(view))) &&
            view && EnsureController()) {
            AttachPanel(view);
        }
    } catch (...) {
        Wh_Log(L"Adding the Extra Dim row failed: 0x%08X",
               static_cast<unsigned>(winrt::to_hresult()));
    }
    return result;
}

bool HookControlCenter(HMODULE module, bool applyNow) {
    if (g_unloading.load() || g_hookAttempted.exchange(true)) {
        return true;
    }

    const WindhawkUtils::SYMBOL_HOOK controlCenterDllHooks[]{
        {
            {LR"(public: virtual int __cdecl winrt::impl::produce<struct winrt::ControlCenter::implementation::ControlCenterView,struct winrt::Windows::UI::Xaml::Controls::IControlOverrides>::OnGotFocus(void *))"},
            &g_originalGotFocus,
            ControlCenterGotFocus,
        },
    };

    if (!WindhawkUtils::HookSymbols(module, controlCenterDllHooks, ARRAYSIZE(controlCenterDllHooks)) ||
        (applyNow && !Wh_ApplyHookOperations())) {
        Wh_Log(L"The Quick Settings focus hook could not be installed on this Windows build");
        return false;
    }
    return true;
}

using LoadLibraryExWFn = decltype(&LoadLibraryExW);
LoadLibraryExWFn g_originalLoadLibraryExW;

HMODULE WINAPI LoadLibraryExW_Hook(PCWSTR path, HANDLE file, DWORD flags) {
    const HMODULE module = g_originalLoadLibraryExW(path, file, flags);

    if (module && path && !g_hookAttempted.load() && !g_unloading.load()) {
        std::wstring_view name(path);
        if (const auto slash = name.find_last_of(L"\\/"); slash != std::wstring_view::npos) {
            name.remove_prefix(slash + 1);
        }

        if (_wcsicmp(name.data(), L"ControlCenter.dll") == 0 ||
            _wcsicmp(name.data(), L"ControlCenter") == 0) {
            if (const HMODULE loaded = GetModuleHandleW(L"ControlCenter.dll")) {
                HookControlCenter(loaded, true);
            }
        }
    }
    return module;
}

void UnregisterWindows() {
    if (g_isExplorer) {
        UnregisterClassW(kRendererClass, g_instance);
        UnregisterClassW(kOverlayClass, g_instance);
    } else {
        UnregisterClassW(kControllerClass, g_instance);
    }

    if (g_liveState) {
        UnmapViewOfFile(const_cast<LONG*>(g_liveState));
        g_liveState = nullptr;
    }
    g_stateMapping.close();
    g_stateChanged.close();
}

}  // namespace

BOOL Wh_ModInit() {
    wchar_t image[MAX_PATH];
    const DWORD length = GetModuleFileNameW(nullptr, image, ARRAYSIZE(image));
    if (!length || length >= ARRAYSIZE(image)) {
        return FALSE;
    }

    const auto filename = wcsrchr(image, L'\\');
    g_isExplorer = filename && _wcsicmp(filename + 1, L"explorer.exe") == 0;

    if (!GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS |
                                GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
                            reinterpret_cast<PCWSTR>(&OverlayProc), &g_instance)) {
        return FALSE;
    }

    if (!InitDimChannel()) {
        Wh_Log(L"Could not initialize the Extra Dim state channel: %lu", GetLastError());
        UnregisterWindows();
        return FALSE;
    }

    if (g_isExplorer) {
        ReadTrayWheelSettings();
        WNDCLASSW overlay{};
        overlay.lpfnWndProc = OverlayProc;
        overlay.hInstance = g_instance;
        overlay.hbrBackground = static_cast<HBRUSH>(GetStockObject(BLACK_BRUSH));
        overlay.lpszClassName = kOverlayClass;

        WNDCLASSW renderer{};
        renderer.lpfnWndProc = RendererProc;
        renderer.hInstance = g_instance;
        renderer.lpszClassName = kRendererClass;

        if (RegisterClassW(&overlay) && RegisterClassW(&renderer)) {
            g_rendererStop.attach(CreateEventW(nullptr, TRUE, FALSE, nullptr));
            if (g_rendererStop) {
                g_rendererThread.attach(CreateThread(nullptr, 0, RunRenderer, nullptr, 0, nullptr));
            }
        }
        if (!g_rendererThread) {
            Wh_Log(L"Starting the Extra Dim renderer failed: %lu", GetLastError());
            g_rendererStop.close();
            UnregisterWindows();
        }
        return !!g_rendererThread;
    }

    LoadDimState();

    WNDCLASSW controller{};
    controller.lpfnWndProc = ControllerProc;
    controller.hInstance = g_instance;
    controller.lpszClassName = kControllerClass;
    if (!RegisterClassW(&controller)) {
        UnregisterWindows();
        return FALSE;
    }

    bool hooked = false;
    if (const HMODULE loaded = GetModuleHandleW(L"ControlCenter.dll")) {
        hooked = HookControlCenter(loaded, false);
    } else if (const HMODULE kernel = GetModuleHandleW(L"kernelbase.dll")) {
        const auto target =
            reinterpret_cast<LoadLibraryExWFn>(GetProcAddress(kernel, "LoadLibraryExW"));
        if (target) {
            hooked = WindhawkUtils::SetFunctionHook(
                target, LoadLibraryExW_Hook, &g_originalLoadLibraryExW);
        }
    }
    if (!hooked) {
        UnregisterWindows();
    }
    return hooked;
}

void Wh_ModAfterInit() {
    if (!g_isExplorer && !g_hookAttempted.load()) {
        if (const HMODULE loaded = GetModuleHandleW(L"ControlCenter.dll")) {
            HookControlCenter(loaded, true);
        }
    }
}

void Wh_ModBeforeUninit() {
    g_unloading.store(true);
}

void Wh_ModSettingsChanged() {
    if (g_isExplorer && g_stateChanged) {
        ReadTrayWheelSettings();
        g_reloadHotkeys.store(true);
        SetEvent(g_stateChanged.get());
    }
}

void Wh_ModUninit() {
    if (g_isExplorer) {
        if (g_rendererThread) {
            SetEvent(g_rendererStop.get());
            WaitForSingleObject(g_rendererThread.get(), INFINITE);
            g_rendererThread.close();
            g_rendererStop.close();
        }
        RemoveTrayWheel();
    } else if (const HWND hwnd = g_controller.load()) {
        SendMessageW(hwnd, kDetach, 0, 0);
    }
    UnregisterWindows();
}

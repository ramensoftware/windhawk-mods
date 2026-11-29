// ==WindhawkMod==
// @id              win10vd-in-win11vd
// @name            Windows 10 Virtual Desktop animations
// @description     Restores native Windows 10 virtual desktop switch animations on Windows 11
// @version         1.6
// @author          iamfromreallife
// @github          https://github.com/iamfromreallife
// @include         explorer.exe
// @architecture    x86-64
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
Restores the native Windows 10 virtual desktop transition on Windows 11 using the legacy DWM transition API, without custom overlays.

## Supported switches

- Ctrl+Win+Left/Right, including applications simulating these shortcuts.
- Compatible precision touchpad desktop-switch gestures. The swipe itself remains native Windows 11; the mod replaces the committed transition and shortens the native finish animation.
- Task View, taskbar switches, cross-desktop window activation and touchscreen gestures are not intentionally modified.

## Requirements

Windows 11, 64-bit. The previous implementation was tested on x64 build 26300.9974. This revised implementation uses symbols instead of build-specific offsets; native ARM64 and the revised implementation have not yet been verified. Unsupported symbol paths retain native behavior or prevent initialization. An initial symbol download may be necessary.

## Compatibility

Do not combine with [Disable Virtual Desktop Transition Animation](https://windhawk.net/mods/disable-virtual-desktop-transition), [Smooth Virtual Desktop Switching](https://windhawk.net/mods/smooth-virtual-desktop-switching) or [Faster Virtual Desktop Switching](https://windhawk.net/mods/faster-virtual-desktop-switching). They hook overlapping Windows functions.

The optional popup suppression overlaps with [Disable Virtual Desktop Popups](https://windhawk.net/mods/virtual-desktop-popups-disable). Prefer using only one of these mods. Suppression is limited to resolved desktop notification callbacks and may not cover all builds.

The mod uses undocumented Windows interfaces, so future Windows updates may affect compatibility.
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- removeDesktopPopups: false
  $name: Remove desktop indicator popups
  $description: Hides desktop notifications on builds with supported notification callbacks.
*/
// ==/WindhawkModSettings==

#define _WIN32_WINNT 0x0A00
#include <windows.h>
#include <windhawk_api.h>
#include <windhawk_utils.h>
#include <atomic>
#include <cstdint>

struct IVirtualDesktop;

namespace {
using CycleFn = HRESULT (*)(void*, int);
using SwitchFn = HRESULT (*)(void*, IVirtualDesktop*);
using SwitchMonitorFn = HRESULT (*)(void*, HMONITOR, IVirtualDesktop*);
using AdjacentFn = HRESULT (*)(void*, IVirtualDesktop*, int, IVirtualDesktop**);
using BeginFn = HRESULT (WINAPI*)(int, const GUID*);
using WindowFn = HRESULT (WINAPI*)(HWND, int);
using EndFn = HRESULT (WINAPI*)(int);
using FlushFn = HRESULT (WINAPI*)();
using PopupFn = HRESULT (*)(void*, IVirtualDesktop*, int);
using PreferenceFn = bool (*)(void*);
using GestureContextCommitFn = HRESULT (*)(void*, void*, int, bool);
using GestureWindowCommitFn = HRESULT (*)(void*, void*, unsigned, float, bool);
using GestureSwitchFn = HRESULT (*)(void*, IVirtualDesktop*, int);
using GestureTimingFn = HRESULT (*)(void*, unsigned, unsigned, void*, void*, void*, double*, unsigned, bool);

CycleFn g_cycle = nullptr;
SwitchFn g_switch = nullptr;
SwitchFn g_animatedSwitch = nullptr;
SwitchMonitorFn g_switchMonitor = nullptr;
SwitchMonitorFn g_animatedMonitor = nullptr;
BeginFn g_begin = nullptr;
WindowFn g_window = nullptr;
EndFn g_end = nullptr;
FlushFn g_flush = nullptr;
PopupFn g_popup = nullptr;
using PopupOldFn = HRESULT (*)(void*, IVirtualDesktop*);
PopupOldFn g_popupOld = nullptr;
PreferenceFn g_preference = nullptr;
GestureContextCommitFn g_gestureContextCommit = nullptr;
GestureWindowCommitFn g_gestureWindowCommit = nullptr;
GestureSwitchFn g_gestureSwitch = nullptr;
AdjacentFn g_gestureAdjacent = nullptr;
AdjacentFn g_gestureAdjacentInternal = nullptr;
GestureTimingFn g_gestureTiming = nullptr;
bool g_touchpadReady = false;
struct GestureState {
    IVirtualDesktop* destination = nullptr;
    int direction = -1;
    bool attempted = false;
    bool switched = false;
    bool shortening = false;
    unsigned shortened = 0;
};
thread_local GestureState* g_gestureState = nullptr;
struct GestureScope {
    GestureState* previous;
    explicit GestureScope(GestureState* state) : previous(g_gestureState) { g_gestureState = state; }
    ~GestureScope() { g_gestureState = previous; }
};
decltype(&SystemParametersInfoW) g_spi = nullptr;
std::atomic<bool> g_enabled{false};
std::atomic<bool> g_removePopups{false};
std::atomic_flag g_busy = ATOMIC_FLAG_INIT;
thread_local unsigned g_legacyDepth = 0;
thread_local int g_hotkeyDirection = -1;

constexpr GUID kTransitionGuid = {0xe322e3ee,0xc875,0x48e8,{0xbc,0x8a,0x6a,0x7a,0x87,0x97,0xa9,0x3c}};
constexpr int kTransitionType = 0x5a;
constexpr int LegacyTarget(int direction) { return direction == 0 ? 0x4c : 0x4b; }

struct BusyGuard { ~BusyGuard() { g_busy.clear(std::memory_order_release); } };
struct LegacyScope {
    LegacyScope() { ++g_legacyDepth; }
    ~LegacyScope() { --g_legacyDepth; }
};

struct HotkeyScope {
    int previous;
    explicit HotkeyScope(int direction) : previous(g_hotkeyDirection) { g_hotkeyDirection = direction; }
    ~HotkeyScope() { g_hotkeyDirection = previous; }
};

bool IsWindows11() {
    using RtlGetVersionFn = LONG (WINAPI*)(OSVERSIONINFOW*);
    HMODULE ntdll = GetModuleHandleW(L"ntdll.dll");
    if (!ntdll) return false;
    auto getVersion = reinterpret_cast<RtlGetVersionFn>(GetProcAddress(ntdll, "RtlGetVersion"));
    OSVERSIONINFOW v{};
    v.dwOSVersionInfoSize = sizeof(v);
    const LONG status = getVersion ? getVersion(&v) : -1;
    Wh_Log(L"Windows version=%lu.%lu build=%lu RtlGetVersion=0x%08lX", v.dwMajorVersion, v.dwMinorVersion, v.dwBuildNumber, static_cast<unsigned long>(status));
    return getVersion && status == 0 && v.dwMajorVersion == 10 && v.dwBuildNumber >= 22000;
}

HMODULE SystemModule(PCWSTR name) {
    HMODULE module = GetModuleHandleW(name);
    if (!module) module = LoadLibraryExW(name, nullptr, LOAD_LIBRARY_SEARCH_SYSTEM32);
    Wh_Log(L"Module %ls loaded=%d", name, module != nullptr);
    return module;
}

HRESULT PopupHook(void* self, IVirtualDesktop* desktop, int type) {
    if (g_enabled.load() && g_removePopups.load()) { Wh_Log(L"Desktop popup suppressed"); return S_OK; }
    return g_popup(self, desktop, type);
}

HRESULT PopupOldHook(void* self, IVirtualDesktop* desktop) {
    if (g_enabled.load() && g_removePopups.load()) { Wh_Log(L"Desktop popup suppressed"); return S_OK; }
    return g_popupOld(self, desktop);
}

bool SuppressNativeSlide() { return g_enabled.load() && g_legacyDepth != 0; }
template<typename Switch> bool RunLegacySwitch(HWND shell, int direction, Switch&& doSwitch, HRESULT& result, bool* completed = nullptr) {
    if (completed) *completed = false;
    LegacyScope scope;
    const HRESULT beginResult = g_begin(kTransitionType, &kTransitionGuid);
    Wh_Log(L"Legacy request: direction=%d type=0x%X Begin=0x%08lX", direction, kTransitionType, static_cast<unsigned long>(beginResult));
    if (FAILED(beginResult)) return false;
    bool requestOpen = true;
    auto completeRequest = [&]() -> HRESULT {
        if (!requestOpen) return S_OK;
        requestOpen = false;
        const HRESULT endResult = g_end(kTransitionType);
        Wh_Log(L"End=0x%08lX", static_cast<unsigned long>(endResult));
        return endResult;
    };
    bool snapshotReady = false;
    const HRESULT submit = g_window(shell, LegacyTarget(direction));
    Wh_Log(L"TransitionWindow target=0x%X hr=0x%08lX", LegacyTarget(direction), static_cast<unsigned long>(submit));
    if (FAILED(submit)) {
        if (SUCCEEDED(completeRequest())) return false;
    } else {
        const HRESULT flushResult = g_flush();
        Wh_Log(L"DwmFlush=0x%08lX", static_cast<unsigned long>(flushResult));
        if (FAILED(flushResult)) completeRequest();
        else snapshotReady = true;
    }
    result = doSwitch();
    Wh_Log(L"Native SwitchDesktop=0x%08lX", static_cast<unsigned long>(result));
    const HRESULT completion = completeRequest();
    if (completed) *completed = snapshotReady && SUCCEEDED(completion);
    return true;
}
HWND LocalShellWindow() {
    HWND shell = GetShellWindow();
    DWORD pid = 0;
    return shell && GetWindowThreadProcessId(shell, &pid) && pid == GetCurrentProcessId() ? shell : nullptr;
}

HRESULT GestureContextCommitHook(void* self, void* handler, int velocity, bool touchscreen) {
    GestureState state;
    const bool active = g_enabled.load() && g_touchpadReady && !touchscreen && !g_legacyDepth && g_hotkeyDirection < 0 && !g_gestureState;
    GestureScope scope(active ? &state : nullptr);
    Wh_Log(L"Context commit: touchscreen=%d velocity=%d legacyEligible=%d", touchscreen, velocity, active);
    const HRESULT hr = g_gestureContextCommit(self, handler, velocity, touchscreen);
    Wh_Log(L"Context complete: hr=0x%08lX direction=%d attempted=%d switched=%d shortened=%u", static_cast<unsigned long>(hr), state.direction, state.attempted, state.switched, state.shortened);
    return hr;
}

HRESULT ObserveGestureAdjacent(AdjacentFn original, void* self, IVirtualDesktop* from, int direction, IVirtualDesktop** to) {
    const HRESULT hr = original(self, from, direction, to);
    auto* state = g_gestureState;
    if (state && !state->attempted && g_touchpadReady) {
        state->destination = nullptr;
        state->direction = -1;
        IVirtualDesktop* selected = nullptr;
        if (SUCCEEDED(hr) && to && (selected = *to) && selected && selected != from && (direction == 3 || direction == 4)) {
            state->destination = selected;
            state->direction = direction - 3;
        }
        Wh_Log(L"Native adjacent lookup: direction=%d hr=0x%08lX validDestination=%d", direction, static_cast<unsigned long>(hr), state->destination != nullptr);
    }
    return hr;
}

HRESULT GestureAdjacentHook(void* self, IVirtualDesktop* from, int direction, IVirtualDesktop** to) {
    return ObserveGestureAdjacent(g_gestureAdjacent, self, from, direction, to);
}

HRESULT GestureAdjacentInternalHook(void* self, IVirtualDesktop* from, int direction, IVirtualDesktop** to) {
    return ObserveGestureAdjacent(g_gestureAdjacentInternal, self, from, direction, to);
}

HRESULT GestureSwitchHook(void* self, IVirtualDesktop* desktop, int type) {
    auto* state = g_gestureState;
    if (!g_enabled.load() || !state || state->attempted || g_legacyDepth) return g_gestureSwitch(self, desktop, type);
    Wh_Log(L"Native switch: type=%d direction=%d targetMatches=%d", type, state->direction, desktop && desktop == state->destination);
    if (!desktop || desktop != state->destination || state->direction < 0 || state->direction > 1 || (type != 0 && type != 2)) return g_gestureSwitch(self, desktop, type);
    state->attempted = true;
    HWND shell = LocalShellWindow();
    if (!shell || g_busy.test_and_set(std::memory_order_acquire)) {
        Wh_Log(L"Native fallback: shell unavailable or legacy request busy");
        return g_gestureSwitch(self, desktop, type);
    }
    BusyGuard busy;
    HRESULT result = S_OK;
    bool nativeCalled = false;
    bool requestCompleted = false;
    const bool handled = RunLegacySwitch(shell, state->direction, [&]{
        nativeCalled = true;
        return g_gestureSwitch(self, desktop, type);
    }, result, &requestCompleted);
    if (!handled) {
        Wh_Log(L"Legacy request unavailable; native fallback");
        return g_gestureSwitch(self, desktop, type);
    }
    state->switched = nativeCalled && SUCCEEDED(result) && requestCompleted;
    Wh_Log(L"Legacy touchpad route: switchHr=0x%08lX completed=%d", static_cast<unsigned long>(result), state->switched);
    return result;
}

HRESULT GestureWindowCommitHook(void* self, void* handler, unsigned token, float target, bool touchscreen) {
    auto* state = g_gestureState;
    const bool shorten = g_enabled.load() && state && state->switched && !touchscreen && (target == 1.0f || target == -1.0f);
    Wh_Log(L"Window commit: touchscreen=%d token=%u target=%f shorten=%d", touchscreen, token, static_cast<double>(target), shorten);
    const bool previous = state && state->shortening;
    if (state) state->shortening = shorten;
    const HRESULT hr = g_gestureWindowCommit(self, handler, token, target, touchscreen);
    if (state) state->shortening = previous;
    return hr;
}

HRESULT GestureTimingHook(void* self, unsigned delay, unsigned duration, void* timing, void* storyboard, void* variable, double* values, unsigned count, bool force) {
    auto* state = g_gestureState;
    if (g_enabled.load() && state && state->shortening && duration != 0) {
        ++state->shortened;
        Wh_Log(L"Finish native swipe storyboard: delay=%u duration=%u -> 1ms", delay, duration);
        delay = 0;
        duration = 1;
    }
    return g_gestureTiming(self, delay, duration, timing, storyboard, variable, values, count, force);
}

template<typename Switch> bool TryNativeSelectedDesktop(Switch&& doSwitch, HRESULT& result) {
    if (!g_enabled.load() || g_hotkeyDirection < 0 || g_hotkeyDirection > 1) return false;
    HWND shell = LocalShellWindow();
    if (!shell) return false;
    if (g_busy.test_and_set(std::memory_order_acquire)) { Wh_Log(L"Legacy request busy: using native switch"); return false; }
    BusyGuard busy;
    Wh_Log(L"Route: native-selected desktop direction=%d", g_hotkeyDirection);
    return RunLegacySwitch(shell,g_hotkeyDirection,doSwitch,result);
}
HRESULT AnimatedSwitchHook(void* self, IVirtualDesktop* desktop) {
    if (SuppressNativeSlide()) return g_switch(self, desktop);
    HRESULT result = S_OK;
    if (self && desktop && TryNativeSelectedDesktop([&]{return g_switch(self,desktop);},result)) return result;
    Wh_Log(L"Stock SwitchDesktopWithAnimation: hotkeyDirection=%d", g_hotkeyDirection);
    return g_animatedSwitch(self, desktop);
}
HRESULT AnimatedMonitorHook(void* self,HMONITOR monitor,IVirtualDesktop* desktop) {
    if (SuppressNativeSlide()) return g_switchMonitor(self,monitor,desktop);
    HRESULT result = S_OK;
    if (self && desktop && TryNativeSelectedDesktop([&]{return g_switchMonitor(self,monitor,desktop);},result)) return result;
    Wh_Log(L"Stock monitor SwitchDesktopWithAnimation: hotkeyDirection=%d", g_hotkeyDirection);
    return g_animatedMonitor(self,monitor,desktop);
}
BOOL WINAPI SpiHook(UINT action, UINT param, PVOID output, UINT flags) {
    if (SuppressNativeSlide() && action == SPI_GETCLIENTAREAANIMATION && output) {
        *static_cast<BOOL*>(output) = FALSE;
        return TRUE;
    }
    return g_spi(action, param, output, flags);
}
bool PreferenceHook(void* self) {
    return SuppressNativeSlide() ? false : g_preference(self);
}

HRESULT CycleHook(void* self, int direction) {
    GestureScope suspendGesture(nullptr);
    if (SuppressNativeSlide()) return S_OK;
    HotkeyScope scope(direction == 0 || direction == 1 ? direction : -1);
    return g_cycle(self, direction);
}

bool ResolveDwm(HMODULE dwm) {
    auto begin = GetProcAddress(dwm, MAKEINTRESOURCEA(145));
    auto window = GetProcAddress(dwm, MAKEINTRESOURCEA(139));
    auto end = GetProcAddress(dwm, MAKEINTRESOURCEA(140));
    auto flush = GetProcAddress(dwm, "DwmFlush");
    if (!begin || !window || !end || !flush) return false;
    void *namedBegin = nullptr, *namedWindow = nullptr, *namedEnd = nullptr;
    WindhawkUtils::SYMBOL_HOOK dwmapiDllHooks[] = {
        {{L"DwmpBeginTransitionRequestWithGUID"}, &namedBegin, nullptr},
        {{L"DwmpTransitionWindow"}, &namedWindow, nullptr},
        {{L"DwmpEndTransitionRequest"}, &namedEnd, nullptr},
    };
    if (!WindhawkUtils::HookSymbols(dwm, dwmapiDllHooks, ARRAYSIZE(dwmapiDllHooks)) ||
        namedBegin != reinterpret_cast<void*>(begin) ||
        namedWindow != reinterpret_cast<void*>(window) ||
        namedEnd != reinterpret_cast<void*>(end)) {
        return false;
    }
    g_begin=reinterpret_cast<BeginFn>(begin);
    g_window=reinterpret_cast<WindowFn>(window);
    g_end=reinterpret_cast<EndFn>(end);
    g_flush=reinterpret_cast<FlushFn>(flush);
    return true;
}

// Resolve all requested symbols in a single call per DLL. Hook optional
// functions only after the necessary companion symbols are available.
bool InstallHooks(HMODULE shell, HMODULE twin) {
    CycleFn cycle = nullptr;
    SwitchFn animated = nullptr;
    SwitchMonitorFn animatedMonitor = nullptr;
    GestureContextCommitFn context = nullptr;
    GestureWindowCommitFn window = nullptr;
    GestureSwitchFn nativeSwitch = nullptr;
    AdjacentFn adjacent = nullptr, adjacentInternal = nullptr;
    GestureTimingFn timing = nullptr;
    PopupFn popup = nullptr;
    PopupOldFn popupOld = nullptr;
    PreferenceFn preference = nullptr;
    // twinui.pcshell.dll
    WindhawkUtils::SYMBOL_HOOK twinuiPcshellDllHooks[] = {
        {{L"private: long __cdecl CVirtualDesktopHotkeyHandler::_CycleInDirection(enum VirtualDesktopSwitchDirection)"}, reinterpret_cast<void**>(&cycle), nullptr},
        {{L"public: virtual long __cdecl CVirtualDesktopManager::SwitchDesktopWithAnimation(struct IVirtualDesktop *)"}, reinterpret_cast<void**>(&animated), nullptr, true},
        {{L"public: virtual long __cdecl CVirtualDesktopManager::SwitchDesktop(struct IVirtualDesktop *)"}, reinterpret_cast<void**>(&g_switch), nullptr, true},
        {{L"public: virtual long __cdecl CVirtualDesktopManager::SwitchDesktopWithAnimation(struct HMONITOR__ *,struct IVirtualDesktop *)"}, reinterpret_cast<void**>(&animatedMonitor), nullptr, true},
        {{L"public: virtual long __cdecl CVirtualDesktopManager::SwitchDesktop(struct HMONITOR__ *,struct IVirtualDesktop *)"}, reinterpret_cast<void**>(&g_switchMonitor), nullptr, true},
        {{L"public: long __cdecl VirtualDesktopGestureContext::Commit(struct IVirtualDesktopGestureHandlerPrivate *,int,bool)"}, reinterpret_cast<void**>(&context), nullptr, true},
        {{L"public: long __cdecl VirtualDesktopGestureWindow::Commit(struct IVirtualDesktopGestureHandlerPrivate *,unsigned int,float,bool)"}, reinterpret_cast<void**>(&window), nullptr, true},
        {{L"private: long __cdecl CVirtualDesktopManager::SwitchDesktopInternalPrivate(struct IVirtualDesktop *,enum VirtualDesktopSwitchType)"}, reinterpret_cast<void**>(&nativeSwitch), nullptr, true},
        {{L"public: virtual long __cdecl CVirtualDesktopManager::GetAdjacentDesktop(struct IVirtualDesktop *,unsigned int,struct IVirtualDesktop * *)"}, reinterpret_cast<void**>(&adjacent), nullptr, true},
        {{L"public: virtual long __cdecl CVirtualDesktopManager::GetAdjacentDesktopInternal(struct IVirtualDesktop *,unsigned int,struct IVirtualDesktop * *)"}, reinterpret_cast<void**>(&adjacentInternal), nullptr, true},
    };
    if (!WindhawkUtils::HookSymbols(shell, twinuiPcshellDllHooks, ARRAYSIZE(twinuiPcshellDllHooks))) return false;

    if (!g_switch || animated == g_switch) animated = nullptr;
    if (!g_switchMonitor || animatedMonitor == g_switchMonitor) animatedMonitor = nullptr;
    if (!cycle || (!animated && !animatedMonitor)) return false;
    if (animated && animatedMonitor &&
        reinterpret_cast<void*>(animated) == reinterpret_cast<void*>(animatedMonitor)) return false;

    if (twin) {
        WindhawkUtils::SYMBOL_HOOK twinuiDllHooks[] = {
        {{L"public: virtual long __cdecl CAudioFlyoutController::VirtualDesktopSwitched(struct IVirtualDesktop *)"}, reinterpret_cast<void**>(&popupOld), nullptr, true},
        {{L"public: virtual long __cdecl CAudioFlyoutController::VirtualDesktopSwitched(struct IVirtualDesktop *,enum VirtualDesktopSwitchType)"}, reinterpret_cast<void**>(&popup), nullptr, true},
        {{L"public: virtual bool __cdecl CSwitchThumbnailDeviceManager::AnimationsEnabled(void)"}, reinterpret_cast<void**>(&preference), nullptr, true},
        {{L"private: long __cdecl CDCompAbstractThumbnail::_AddTransition(unsigned int,unsigned int,struct TA_TIMINGFUNCTION *,struct IUIAnimationStoryboard2 *,struct IUIAnimationVariable2 *,double * const,unsigned int,bool)"}, reinterpret_cast<void**>(&timing), nullptr, true},
        };
        if (!WindhawkUtils::HookSymbols(twin, twinuiDllHooks, ARRAYSIZE(twinuiDllHooks))) {
            popup = nullptr;
            popupOld = nullptr;
            preference = nullptr;
            timing = nullptr;
        }
    }

    auto hook = [](auto target, auto replacement, auto& original) {
        return WindhawkUtils::SetFunctionHook(target, replacement, &original) && original;
    };

    if (animated && !hook(animated, AnimatedSwitchHook, g_animatedSwitch)) return false;
    if (animatedMonitor && !hook(animatedMonitor, AnimatedMonitorHook, g_animatedMonitor)) return false;
    if (!hook(cycle, CycleHook, g_cycle) ||
        !hook(SystemParametersInfoW, SpiHook, g_spi)) return false;

    if (popupOld && popup &&
        reinterpret_cast<void*>(popupOld) == reinterpret_cast<void*>(popup)) {
        // Different signatures cannot safely share one hook.
        popup = nullptr;
        popupOld = nullptr;
    }
    if (popup) hook(popup, PopupHook, g_popup);
    if (popupOld) hook(popupOld, PopupOldHook, g_popupOld);
    if (preference) hook(preference, PreferenceHook, g_preference);

    // Keep touchpad hooks inactive unless the complete path is available.
    if (adjacent == adjacentInternal) adjacentInternal = nullptr;
    if (context && window && nativeSwitch && (adjacent || adjacentInternal) && timing) {
        void* targets[] = {
            reinterpret_cast<void*>(context), reinterpret_cast<void*>(window),
            reinterpret_cast<void*>(nativeSwitch), reinterpret_cast<void*>(adjacent),
            reinterpret_cast<void*>(adjacentInternal), reinterpret_cast<void*>(timing),
        };
        bool unique = true;
        for (size_t i = 0; i < ARRAYSIZE(targets); ++i) {
            for (size_t j = i + 1; j < ARRAYSIZE(targets); ++j) {
                if (targets[i] && targets[i] == targets[j]) unique = false;
            }
        }
        if (unique) {
            g_touchpadReady =
                (!adjacent || hook(adjacent, GestureAdjacentHook, g_gestureAdjacent)) &&
                (!adjacentInternal || hook(adjacentInternal, GestureAdjacentInternalHook, g_gestureAdjacentInternal)) &&
                hook(nativeSwitch, GestureSwitchHook, g_gestureSwitch) &&
                hook(timing, GestureTimingHook, g_gestureTiming) &&
                hook(window, GestureWindowCommitHook, g_gestureWindowCommit) &&
                hook(context, GestureContextCommitHook, g_gestureContextCommit);
        }
    }
    Wh_Log(L"Touchpad hooks available: %d", g_touchpadReady);
    return true;
}
} // namespace

BOOL Wh_ModInit() {
    if (!IsWindows11()) return FALSE;
    HMODULE shell = SystemModule(L"twinui.pcshell.dll");
    HMODULE dwm = SystemModule(L"dwmapi.dll");
    HMODULE twin = SystemModule(L"twinui.dll");
    if (!shell || !dwm || !ResolveDwm(dwm) || !InstallHooks(shell, twin)) {
        Wh_Log(L"Initialization failed: required symbols or hooks unavailable");
        return FALSE;
    }
    g_removePopups = Wh_GetIntSetting(L"removeDesktopPopups") != 0;
    g_enabled = true;
    return TRUE;
}

void Wh_ModSettingsChanged() {
    g_removePopups = Wh_GetIntSetting(L"removeDesktopPopups") != 0;
}

void Wh_ModBeforeUninit() {
    g_enabled = false;
}

// ==WindhawkMod==
// @id              win10vd-in-win11vd
// @name            Windows 10 Virtual Desktop animations
// @description     Restores native Windows 10 virtual desktop switch animations on Windows 11
// @version         1.7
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

Windows 11, 64-bit. The previous implementation was tested on x64 build 26300.9974. This implementation resolves symbols once per DLL. On x64, it also validates an earlier hotkey route needed on builds where the normal animated-switch hook is bypassed. Native ARM64 uses the symbol-based native-selected route; native ARM64 and this revision have not yet been verified. Unsupported symbol paths retain native behavior or prevent initialization. An initial symbol download may be necessary.

## Compatibility

Do not combine with [Disable Virtual Desktop Transition Animation](https://windhawk.net/mods/disable-virtual-desktop-transition), [Smooth Virtual Desktop Switching](https://windhawk.net/mods/smooth-virtual-desktop-switching) or [Faster Virtual Desktop Switching](https://windhawk.net/mods/faster-virtual-desktop-switching). They hook overlapping Windows functions.

The optional popup suppression overlaps with [Disable Virtual Desktop Popups](https://windhawk.net/mods/virtual-desktop-popups-disable). Prefer using only one of these mods. Suppression is limited to resolved desktop notification callbacks and may not cover all builds.

The mod uses undocumented Windows interfaces, so future Windows updates may affect compatibility. The earlier x64 route is guarded by function-layout and vtable checks; a known-image fallback requires matching PE/PDB identity and entry bytes. It is necessary because the native-selected-only implementation in version 1.6 did not display the legacy transition on the author's machine.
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
#include <array>
#include <cstring>

struct IVirtualDesktop;

namespace {
using CycleFn = HRESULT (*)(void*, int);
using SwitchFn = HRESULT (*)(void*, IVirtualDesktop*);
using SwitchMonitorFn = HRESULT (*)(void*, HMONITOR, IVirtualDesktop*);
using AdjacentFn = HRESULT (*)(void*, IVirtualDesktop*, int, IVirtualDesktop**);
#if defined(__x86_64__) || defined(_M_X64)
using CurrentFn = HRESULT (*)(void*, IVirtualDesktop**);
using SpecialRouteFn = HRESULT (*)(void*, IVirtualDesktop*, BOOL*);
#endif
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
#if defined(__x86_64__) || defined(_M_X64)
struct NativeLayout {
    HMODULE shell = nullptr;
    size_t managerOffset = 0;
    size_t currentSlot = 0, adjacentSlot = 0;
    uintptr_t knownTable = 0;
    CurrentFn current = nullptr;
    AdjacentFn adjacent = nullptr;
    SpecialRouteFn special = nullptr;
};
NativeLayout g_layout;

#endif
std::atomic<bool> g_enabled{false};
std::atomic<bool> g_removePopups{false};
std::atomic_flag g_busy = ATOMIC_FLAG_INIT;
thread_local unsigned g_legacyDepth = 0;
thread_local int g_hotkeyDirection = -1;

constexpr GUID kTransitionGuid = {0xe322e3ee,0xc875,0x48e8,{0xbc,0x8a,0x6a,0x7a,0x87,0x97,0xa9,0x3c}};
constexpr int kTransitionType = 0x5a;
constexpr int LegacyTarget(int direction) { return direction == 0 ? 0x4c : 0x4b; }

#if defined(__x86_64__) || defined(_M_X64)
struct DesktopRef {
    IVirtualDesktop* p = nullptr;
    ~DesktopRef() { if (p) reinterpret_cast<IUnknown*>(p)->Release(); }
};
#endif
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

#if defined(__x86_64__) || defined(_M_X64)
template<typename T> bool ReadNative(uintptr_t address, T& value) {
    SIZE_T count = 0;
    return address && ReadProcessMemory(GetCurrentProcess(), reinterpret_cast<const void*>(address),
                                        &value, sizeof(value), &count) && count == sizeof(value);
}

bool MatchesNativeImage(HMODULE module, DWORD stamp, DWORD imageSize, const GUID& pdb) {
    const auto base = reinterpret_cast<uintptr_t>(module);
    IMAGE_DOS_HEADER dos{};
    IMAGE_NT_HEADERS64 nt{};
    if (!ReadNative(base, dos) || dos.e_magic != IMAGE_DOS_SIGNATURE || dos.e_lfanew < 0 || dos.e_lfanew > 4096 ||
        !ReadNative(base + dos.e_lfanew, nt) || nt.Signature != IMAGE_NT_SIGNATURE ||
        nt.FileHeader.Machine != IMAGE_FILE_MACHINE_AMD64 || nt.OptionalHeader.Magic != IMAGE_NT_OPTIONAL_HDR64_MAGIC) return false;
    Wh_Log(L"Image timestamp=0x%08lX size=0x%08lX expected timestamp=0x%08lX size=0x%08lX", static_cast<unsigned long>(nt.FileHeader.TimeDateStamp), static_cast<unsigned long>(nt.OptionalHeader.SizeOfImage), static_cast<unsigned long>(stamp), static_cast<unsigned long>(imageSize));
    if (nt.FileHeader.TimeDateStamp != stamp || nt.OptionalHeader.SizeOfImage != imageSize ||
        nt.OptionalHeader.NumberOfRvaAndSizes <= IMAGE_DIRECTORY_ENTRY_DEBUG) return false;
    const auto& dir = nt.OptionalHeader.DataDirectory[IMAGE_DIRECTORY_ENTRY_DEBUG];
    if (!dir.VirtualAddress || dir.Size > 4096 || dir.VirtualAddress >= imageSize || dir.Size > imageSize - dir.VirtualAddress) return false;
    struct CodeView { DWORD magic; GUID id; DWORD age; };
    static_assert(sizeof(CodeView) == 24);
    for (unsigned i = 0; i < dir.Size / sizeof(IMAGE_DEBUG_DIRECTORY); ++i) {
        IMAGE_DEBUG_DIRECTORY entry{};
        if (!ReadNative(base + dir.VirtualAddress + i * sizeof(entry), entry)) return false;
        if (entry.Type != IMAGE_DEBUG_TYPE_CODEVIEW || entry.SizeOfData < 24 ||
            entry.AddressOfRawData >= imageSize || 24 > imageSize - entry.AddressOfRawData) continue;
        CodeView cv{};
        if (ReadNative(base + entry.AddressOfRawData, cv) && cv.magic == 0x53445352) {
            Wh_Log(L"CodeView GUID=%08lX-%04X-%04X-%02X%02X-%02X%02X%02X%02X%02X%02X age=%lu", cv.id.Data1, static_cast<unsigned>(cv.id.Data2), static_cast<unsigned>(cv.id.Data3), static_cast<unsigned>(cv.id.Data4[0]), static_cast<unsigned>(cv.id.Data4[1]), static_cast<unsigned>(cv.id.Data4[2]), static_cast<unsigned>(cv.id.Data4[3]), static_cast<unsigned>(cv.id.Data4[4]), static_cast<unsigned>(cv.id.Data4[5]), static_cast<unsigned>(cv.id.Data4[6]), static_cast<unsigned>(cv.id.Data4[7]), cv.age);
            if (IsEqualGUID(cv.id, pdb) && cv.age == 1) return true;
        }
    }
    return false;
}

template<size_t N> bool MatchesEntry(uintptr_t address, const unsigned char (&expected)[N]) {
    unsigned char actual[N]{};
    return ReadNative(address, actual) && std::memcmp(actual, expected, N) == 0;
}

bool ImageAddress(HMODULE module, uintptr_t address, bool executable) {
    MEMORY_BASIC_INFORMATION mbi{};
    if (!module || !address || !VirtualQuery(reinterpret_cast<const void*>(address), &mbi, sizeof(mbi)) ||
        mbi.AllocationBase != module || mbi.State != MEM_COMMIT || (mbi.Protect & PAGE_GUARD)) return false;
    const DWORD p = mbi.Protect & 0xff;
    return executable ? (p == PAGE_EXECUTE || p == PAGE_EXECUTE_READ || p == PAGE_EXECUTE_READWRITE || p == PAGE_EXECUTE_WRITECOPY)
                      : (p == PAGE_READONLY);
}

template<typename T> unsigned long long DiagnosticRva(HMODULE module, T address) {
    const auto value = reinterpret_cast<uintptr_t>(address);
    const auto base = reinterpret_cast<uintptr_t>(module);
    return value && value >= base ? static_cast<unsigned long long>(value-base) : 0;
}
unsigned long long DiagnosticRva(HMODULE module, uintptr_t address) {
    const auto base = reinterpret_cast<uintptr_t>(module);
    return address && address >= base ? static_cast<unsigned long long>(address-base) : 0;
}

struct CodeRange {
    uintptr_t address = 0;
    size_t size = 0;
    std::array<unsigned char, 4096> bytes{};
};
bool ReadFunction(HMODULE module, uintptr_t address, CodeRange& out) {
    if (!ImageAddress(module, address, true)) return false;
    using LookupFn = PRUNTIME_FUNCTION (WINAPI*)(DWORD64, PDWORD64, void*);
    auto lookup = reinterpret_cast<LookupFn>(GetProcAddress(GetModuleHandleW(L"ntdll.dll"), "RtlLookupFunctionEntry"));
    if (!lookup) return false;
    DWORD64 base = 0;
    auto entry = lookup(address, &base, nullptr);
    if (!entry || base != reinterpret_cast<uintptr_t>(module) || base + entry->BeginAddress != address ||
        entry->EndAddress <= entry->BeginAddress) return false;
    out.size = entry->EndAddress - entry->BeginAddress;
    out.address = address;
    if (out.size > out.bytes.size() || !ImageAddress(module, address + out.size - 1, true)) return false;
    SIZE_T count = 0;
    return ReadProcessMemory(GetCurrentProcess(), reinterpret_cast<const void*>(address), out.bytes.data(), out.size, &count) && count == out.size;
}

template<size_t N> bool Pattern(const CodeRange& code, size_t at, const int (&pattern)[N]) {
    if (at > code.size || N > code.size - at) return false;
    for (size_t j = 0; j < N; ++j)
        if (pattern[j] >= 0 && code.bytes[at+j] != pattern[j]) return false;
    return true;
}
template<typename T> T Operand(const CodeRange& code, size_t at) {
    T value{};
    if (at <= code.size && sizeof(T) <= code.size-at) std::memcpy(&value, code.bytes.data()+at, sizeof(T));
    return value;
}

bool DiscoverLayout(HMODULE shell, uintptr_t cycle, NativeLayout& layout) {
    CodeRange code{};
    if (!ReadFunction(shell, cycle, code)) { Wh_Log(L"DiscoverLayout rejected: hotkey function bounds unavailable"); return false; }
    constexpr int managerLoad[] = {0x49,0x8b,0x7e,-1,0x48,0x8b,0x07,0x48,0x8b,0x98,-1,-1,-1,-1};
    constexpr int routeCall[] = {0x83,0x64,0x24,-1,0x00,0x4c,0x8d,0x44,0x24,-1,0x48,0x8b,0x54,0x24,-1,0xe8,-1,-1,-1,-1,0x85,0xc0,0x0f,0x85,-1,-1,-1,-1,0x39,0x44,0x24,-1,0x0f,0x84,-1,-1,-1,-1};
    constexpr int directionMap[] = {0x41,0x8b,0xc7,0xf7,0xd8,0x1b,0xf6,0xf7,0xde};
    constexpr int adjacentArgument[] = {0x44,0x8d,0x46,0x03};
    size_t loads[2]{}, loadCount = 0, route = 0, routeCount = 0;
    for (size_t i = 0; i < code.size; ++i) {
        if (Pattern(code,i,managerLoad)) {
            if (loadCount == 2) { Wh_Log(L"DiscoverLayout rejected: more than two manager loads"); return false; }
            loads[loadCount++] = i;
        }
        if (Pattern(code,i,routeCall)) { route = i; ++routeCount; }
    }
    Wh_Log(L"Layout scan: bytes=%llu managerLoads=%llu routeMatches=%llu", static_cast<unsigned long long>(code.size), static_cast<unsigned long long>(loadCount), static_cast<unsigned long long>(routeCount));
    if (loadCount != 2 || routeCount != 1 || loads[1] >= route) { Wh_Log(L"DiscoverLayout rejected: manager/route patterns"); return false; }
    const unsigned offset = code.bytes[loads[0]+3];
    const auto first = Operand<uint32_t>(code,loads[0]+10);
    const auto second = Operand<uint32_t>(code,loads[1]+10);
    Wh_Log(L"Layout candidate: managerOffset=0x%X currentVtableOffset=0x%X adjacentVtableOffset=0x%X", offset, static_cast<unsigned>(first), static_cast<unsigned>(second));
    if (offset == 0 || offset > 0x78 || offset % sizeof(void*) || offset != code.bytes[loads[1]+3] ||
        first % sizeof(void*) || second % sizeof(void*) || first < 3*sizeof(void*) || second <= first || second > 95*sizeof(void*)) { Wh_Log(L"DiscoverLayout rejected: invalid offsets"); return false; }
    bool directionOk = false, adjacentOk = false;
    for (size_t i = loads[0]+sizeof(managerLoad)/sizeof(int); i < loads[1]; ++i)
        if (Pattern(code,i,directionMap)) directionOk = true;
    for (size_t i = loads[1]+sizeof(managerLoad)/sizeof(int); i < route; ++i)
        if (Pattern(code,i,adjacentArgument)) adjacentOk = true;
    if (!directionOk || !adjacentOk || code.bytes[route+3] != code.bytes[route+9] || code.bytes[route+3] != code.bytes[route+31]) { Wh_Log(L"DiscoverLayout rejected: direction mapping or route argument pattern"); return false; }
    const int64_t branch1 = static_cast<int64_t>(route+28)+Operand<int32_t>(code,route+24);
    const int64_t branch2 = static_cast<int64_t>(route+38)+Operand<int32_t>(code,route+34);
    if (branch1 != branch2 || branch1 < 0 || branch1 >= static_cast<int64_t>(code.size)) { Wh_Log(L"DiscoverLayout rejected: branch targets"); return false; }
    const auto special = code.address+route+20+static_cast<int64_t>(Operand<int32_t>(code,route+16));
    CodeRange helper{};
    constexpr int helperEntry[] = {0x4c,0x8b,0xdc,0x49,0x89,0x5b,0x10,0x49,0x89,0x4b,0x08,0x57,0x48,0x83,0xec,0x20,0x49,0x8b,0xf8,0x48,0x8b,0xca,0x48,0x8b,0x02,0x49,0x83,0x63,0x08,0x00,0x4d,0x8d,0x43,0x08,0x48,0x8d,0x15,-1,-1,-1,-1,0x48,0x8b,0x00,0xe8,-1,-1,-1,-1};
    constexpr int helperMethod[] = {0x48,0x8b,0x4c,0x24,0x30,0x48,0x8b,0x01,0x48,0x8b,0xd7,0x48,0x8b,0x40,0x40,0xe8,-1,-1,-1,-1};
    if (!ReadFunction(shell,special,helper) || !Pattern(helper,0,helperEntry)) { Wh_Log(L"DiscoverLayout rejected: special-route helper entry"); return false; }
    bool methodOk = false;
    for (size_t i=sizeof(helperEntry)/sizeof(int); i<helper.size; ++i)
        if (Pattern(helper,i,helperMethod)) methodOk = true;
    if (!methodOk) { Wh_Log(L"DiscoverLayout rejected: special-route helper method"); return false; }
    const auto iidAddress = special+41+static_cast<int64_t>(Operand<int32_t>(helper,37));
    constexpr GUID remoteIid = {0xc9be252c,0xe386,0x425e,{0xb3,0x3c,0xca,0x42,0x21,0x12,0xf5,0x1f}};
    GUID actual{};
    if (!ImageAddress(shell,iidAddress,false) || !ReadNative(iidAddress,actual) || !IsEqualGUID(actual,remoteIid)) { Wh_Log(L"DiscoverLayout rejected: remote interface GUID"); return false; }
    layout.managerOffset=offset;
    layout.currentSlot=first/sizeof(void*);
    layout.adjacentSlot=second/sizeof(void*);
    layout.special=reinterpret_cast<SpecialRouteFn>(special);
    Wh_Log(L"DiscoverLayout accepted: managerOffset=0x%llX currentSlot=%llu adjacentSlot=%llu specialRva=0x%llX", static_cast<unsigned long long>(layout.managerOffset), static_cast<unsigned long long>(layout.currentSlot), static_cast<unsigned long long>(layout.adjacentSlot), DiagnosticRva(shell,special));
    return true;
}

#endif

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

#if defined(__x86_64__) || defined(_M_X64)
bool TryLegacyCycle(void* self, int direction, HRESULT& result) {
    if (!g_enabled.load() || !g_layout.special || !self || (direction != 0 && direction != 1)) return false;
    if (g_busy.test_and_set(std::memory_order_acquire)) { Wh_Log(L"Legacy request busy: using native switch"); return false; }
    BusyGuard busy;
    uintptr_t manager = 0, table = 0, current = 0, adjacent = 0;
    const auto& layout = g_layout;
    if (!ReadNative(reinterpret_cast<uintptr_t>(self) + layout.managerOffset, manager) || !manager) {
        Wh_Log(L"Early route rejected: manager field unreadable or null"); return false;
    }
    if (!ReadNative(manager, table) || !ImageAddress(layout.shell,table,false) ||
        (layout.knownTable && table != layout.knownTable)) {
        Wh_Log(L"Early route rejected: vtable validation; actual RVA=0x%llX expected RVA=0x%llX", DiagnosticRva(layout.shell,table), DiagnosticRva(layout.shell,layout.knownTable)); return false;
    }
    if (!ReadNative(table + layout.currentSlot * sizeof(void*), current) || current != reinterpret_cast<uintptr_t>(layout.current)) {
        Wh_Log(L"Early route rejected: GetCurrentDesktop slot=%llu actual RVA=0x%llX resolved RVA=0x%llX", static_cast<unsigned long long>(layout.currentSlot), DiagnosticRva(layout.shell,current), DiagnosticRva(layout.shell,layout.current)); return false;
    }
    if (!ReadNative(table + layout.adjacentSlot * sizeof(void*), adjacent) || adjacent != reinterpret_cast<uintptr_t>(layout.adjacent)) {
        Wh_Log(L"Early route rejected: GetAdjacentDesktop slot=%llu actual RVA=0x%llX resolved RVA=0x%llX", static_cast<unsigned long long>(layout.adjacentSlot), DiagnosticRva(layout.shell,adjacent), DiagnosticRva(layout.shell,layout.adjacent)); return false;
    }
    bool switchFound = false;
    if (layout.knownTable) {
        uintptr_t entry = 0;
        switchFound = ReadNative(table+9*sizeof(void*),entry) && entry==reinterpret_cast<uintptr_t>(g_switch);
    }
    for (size_t slot = 3; !layout.knownTable && slot < layout.currentSlot; ++slot) {
        uintptr_t entry = 0;
        const auto address = table + slot*sizeof(void*);
        if (!ImageAddress(layout.shell,address,false) || !ReadNative(address,entry) || !ImageAddress(layout.shell,entry,true)) break;
        if (entry == reinterpret_cast<uintptr_t>(g_switch)) { switchFound = true; break; }
    }
    if (!switchFound) { Wh_Log(L"Early route rejected: SwitchDesktop not found in manager vtable"); return false; }
    HWND shell = LocalShellWindow();
    if (!shell) return false;
    DesktopRef from, to;
    auto* mgr = reinterpret_cast<void*>(manager);
    result = reinterpret_cast<CurrentFn>(current)(mgr, &from.p);
    Wh_Log(L"GetCurrentDesktop hr=0x%08lX valid=%d", static_cast<unsigned long>(result), from.p != nullptr);
    if (FAILED(result) || !from.p) return false;
    result = reinterpret_cast<AdjacentFn>(adjacent)(mgr, from.p, direction + 3, &to.p);
    Wh_Log(L"GetAdjacentDesktop hr=0x%08lX valid=%d same=%d", static_cast<unsigned long>(result), to.p != nullptr, to.p == from.p);
    if (FAILED(result) || !to.p || to.p == from.p) return false;
    BOOL specialRoute = FALSE;
    const HRESULT routeHr = layout.special(self, to.p, &specialRoute);
    Wh_Log(L"Special route predicate hr=0x%08lX flag=%d", static_cast<unsigned long>(routeHr), static_cast<int>(specialRoute));
    if (routeHr == S_OK && specialRoute != FALSE) return false;
    if (!g_enabled.load()) return false;
    Wh_Log(L"Route: early native DWM switch direction=%d", direction);
    return RunLegacySwitch(shell,direction,[&]{return g_switch(mgr,to.p);},result);
}

#endif

HRESULT CycleHook(void* self, int direction) {
    GestureScope suspendGesture(nullptr);
    if (SuppressNativeSlide()) return S_OK;
#if defined(__x86_64__) || defined(_M_X64)
    HRESULT result = S_OK;
    if (TryLegacyCycle(self, direction, result)) return result;
    // When the verified early route is available, a declined switch must keep
    // the native handler's special-route and boundary behavior.
    HotkeyScope scope(!g_layout.special && (direction == 0 || direction == 1) ? direction : -1);
#else
    HotkeyScope scope(direction == 0 || direction == 1 ? direction : -1);
#endif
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
#if defined(__x86_64__) || defined(_M_X64)
    CurrentFn current = nullptr, currentInternal = nullptr;
#endif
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
#if defined(__x86_64__) || defined(_M_X64)
        {{L"public: virtual long __cdecl CVirtualDesktopManager::GetCurrentDesktop(struct IVirtualDesktop * *)"}, reinterpret_cast<void**>(&current), nullptr, true},
        {{L"public: virtual long __cdecl CVirtualDesktopManager::GetCurrentDesktopInternal(struct IVirtualDesktop * *)"}, reinterpret_cast<void**>(&currentInternal), nullptr, true},
#endif
        {{L"public: virtual long __cdecl CVirtualDesktopManager::GetAdjacentDesktop(struct IVirtualDesktop *,unsigned int,struct IVirtualDesktop * *)"}, reinterpret_cast<void**>(&adjacent), nullptr, true},
        {{L"public: virtual long __cdecl CVirtualDesktopManager::GetAdjacentDesktopInternal(struct IVirtualDesktop *,unsigned int,struct IVirtualDesktop * *)"}, reinterpret_cast<void**>(&adjacentInternal), nullptr, true},
    };
    if (!WindhawkUtils::HookSymbols(shell, twinuiPcshellDllHooks, ARRAYSIZE(twinuiPcshellDllHooks))) return false;

    if (!g_switch || animated == g_switch) animated = nullptr;
    if (!g_switchMonitor || animatedMonitor == g_switchMonitor) animatedMonitor = nullptr;
    if (!cycle || (!animated && !animatedMonitor)) return false;
    if (animated && animatedMonitor &&
        reinterpret_cast<void*>(animated) == reinterpret_cast<void*>(animatedMonitor)) return false;

#if defined(__x86_64__) || defined(_M_X64)
    // On newer builds the hotkey handler may bypass SwitchDesktopWithAnimation.
    // v1.6's native-selected-only route failed on the author's machine.
    // Validate the earlier route before any hooks modify the target code.
    NativeLayout layout{};
    layout.shell = shell;
    if (g_switch && (currentInternal || current) && (adjacentInternal || adjacent) &&
        DiscoverLayout(shell, reinterpret_cast<uintptr_t>(cycle), layout)) {
        layout.current = currentInternal ? currentInternal : current;
        layout.adjacent = adjacentInternal ? adjacentInternal : adjacent;
    }
    const auto base = reinterpret_cast<uintptr_t>(shell);
    constexpr GUID pdb = {0xb81d419f,0x7567,0x47a5,{0x6e,0x74,0xd3,0xe3,0xd2,0xd5,0x74,0xff}};
    if (!layout.special && MatchesNativeImage(shell,0x4630d73d,0x9ea000,pdb)) {
        Wh_Log(L"Checking known shell layout fallback");
        constexpr unsigned char cycleEntry[] = {0x48,0x89,0x5c,0x24,0x18,0x48,0x89,0x74,0x24,0x20,0x57,0x41,0x56,0x41,0x57};
        constexpr unsigned char animatedEntry[] = {0x48,0x89,0x5c,0x24,0x10,0x48,0x89,0x74,0x24,0x18,0x57,0x48,0x81,0xec,0xa0,0x00};
        constexpr unsigned char switchEntry[] = {0x48,0x89,0x5c,0x24,0x10,0x57,0x48,0x83,0xec,0x20,0x48,0x8b,0xfa,0x48,0x8b,0xd9};
        constexpr unsigned char routeEntry[] = {0x4c,0x8b,0xdc,0x49,0x89,0x5b,0x10,0x49,0x89,0x4b,0x08,0x57,0x48,0x83,0xec,0x20};
        if (reinterpret_cast<uintptr_t>(cycle) == base+0x5bdba4 && reinterpret_cast<uintptr_t>(g_switch) == base+0x5ba1d0 && MatchesEntry(base+0x5bdba4,cycleEntry) && MatchesEntry(base+0x5bad00,animatedEntry) && MatchesEntry(base+0x5ba1d0,switchEntry) && MatchesEntry(base+0x5bd740,routeEntry)) {
        layout.managerOffset=0x18; layout.currentSlot=46; layout.adjacentSlot=48;
        layout.knownTable=base+0x7cd860;
        layout.current=reinterpret_cast<CurrentFn>(base+0x8c4b0);
        layout.adjacent=reinterpret_cast<AdjacentFn>(base+0x5b63b0);
        layout.special=reinterpret_cast<SpecialRouteFn>(base+0x5bd740);
        }
    }

    g_layout = layout;
    Wh_Log(L"Verified early hotkey route available: %d", g_layout.special != nullptr);
#endif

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

// ==WindhawkMod==
// @id              win10vd-in-win11vd
// @name            Windows 10 Virtual Desktop animations
// @description     Restores native Windows 10 virtual desktop switch animations on Windows 11
// @version         1.5
// @author          iamfromreallife
// @github          https://github.com/iamfromreallife
// @include         explorer.exe
// @architecture    amd64
// @compilerOptions -luser32
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
This mod replaces windows 11 virtual desktop switch animations with the much faster and smoother ones from Windows 10.

It also adds an option to disable desktop indicator popups.
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- removeDesktopPopups: false
  $name: Remove desktop indicator popups
  $description: Hides the desktop name/number popup without hiding volume or brightness indicators.
- enableDiagnosticLogging: false
  $name: Enable diagnostic logging
  $description: Enables detailed mod diagnostics. Also enable Debug logging in the Advanced tab to collect logs. Reload the mod to capture initialization and symbol resolution.
*/
// ==/WindhawkModSettings==

#define _WIN32_WINNT 0x0A00
#include <windows.h>
#include <objbase.h>
#include <windhawk_api.h>
#include <windhawk_utils.h>
#include <array>
#include <atomic>
#include <cstdint>
#include <cstring>

struct IVirtualDesktop;

namespace {
using CycleFn = HRESULT (*)(void*, int);
using SwitchFn = HRESULT (*)(void*, IVirtualDesktop*);
using SwitchMonitorFn = HRESULT (*)(void*, HMONITOR, IVirtualDesktop*);
using CurrentFn = HRESULT (*)(void*, IVirtualDesktop**);
using AdjacentFn = HRESULT (*)(void*, IVirtualDesktop*, int, IVirtualDesktop**);
using SpecialRouteFn = HRESULT (*)(void*, IVirtualDesktop*, BOOL*);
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
using IndicatorTextFn = HRESULT (WINAPI*)(void*, void*, bool);
IndicatorTextFn g_indicatorText = nullptr;
PreferenceFn g_preference = nullptr;
GestureContextCommitFn g_gestureContextCommit = nullptr;
GestureWindowCommitFn g_gestureWindowCommit = nullptr;
GestureSwitchFn g_gestureSwitch = nullptr;
AdjacentFn g_gestureAdjacent = nullptr;
AdjacentFn g_gestureAdjacentInternal = nullptr;
GestureTimingFn g_gestureTiming = nullptr;
bool g_touchpadReady = false;
uintptr_t g_contextStart = 0, g_contextEnd = 0;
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

std::atomic<bool> g_enabled{false};
std::atomic<bool> g_removePopups{false};
std::atomic<bool> g_diagnosticLogging{false};
#define VD10_LOG(...) do { \
    if (g_diagnosticLogging.load(std::memory_order_relaxed)) { \
        Wh_Log(__VA_ARGS__); \
    } \
} while (false)
std::atomic_flag g_busy = ATOMIC_FLAG_INIT;
thread_local unsigned g_legacyDepth = 0;
thread_local int g_hotkeyDirection = -1;

constexpr GUID kTransitionGuid = {0xe322e3ee,0xc875,0x48e8,{0xbc,0x8a,0x6a,0x7a,0x87,0x97,0xa9,0x3c}};
constexpr int kTransitionType = 0x5a;
constexpr int LegacyTarget(int direction) { return direction == 0 ? 0x4c : 0x4b; }

struct DesktopRef {
    IVirtualDesktop* p = nullptr;
    ~DesktopRef() { if (p) reinterpret_cast<IUnknown*>(p)->Release(); }
};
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
    VD10_LOG(L"[VD10] Windows version=%lu.%lu build=%lu RtlGetVersion=0x%08lX", v.dwMajorVersion, v.dwMinorVersion, v.dwBuildNumber, static_cast<unsigned long>(status));
    return getVersion && status == 0 && v.dwMajorVersion == 10 && v.dwBuildNumber >= 22000;
}

HMODULE SystemModule(PCWSTR name) {
    HMODULE module = GetModuleHandleW(name);
    if (!module) module = LoadLibraryExW(name, nullptr, LOAD_LIBRARY_SEARCH_SYSTEM32);
    VD10_LOG(L"[VD10] Module %ls loaded=%d", name, module != nullptr);
    return module;
}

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
    VD10_LOG(L"[VD10] Image timestamp=0x%08lX size=0x%08lX expected timestamp=0x%08lX size=0x%08lX", static_cast<unsigned long>(nt.FileHeader.TimeDateStamp), static_cast<unsigned long>(nt.OptionalHeader.SizeOfImage), static_cast<unsigned long>(stamp), static_cast<unsigned long>(imageSize));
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
            VD10_LOG(L"[VD10] CodeView GUID=%08lX-%04X-%04X-%02X%02X-%02X%02X%02X%02X%02X%02X age=%lu", cv.id.Data1, static_cast<unsigned>(cv.id.Data2), static_cast<unsigned>(cv.id.Data3), static_cast<unsigned>(cv.id.Data4[0]), static_cast<unsigned>(cv.id.Data4[1]), static_cast<unsigned>(cv.id.Data4[2]), static_cast<unsigned>(cv.id.Data4[3]), static_cast<unsigned>(cv.id.Data4[4]), static_cast<unsigned>(cv.id.Data4[5]), static_cast<unsigned>(cv.id.Data4[6]), static_cast<unsigned>(cv.id.Data4[7]), cv.age);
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
    if (!ReadFunction(shell, cycle, code)) { VD10_LOG(L"[VD10] DiscoverLayout rejected: hotkey function bounds unavailable"); return false; }
    constexpr int managerLoad[] = {0x49,0x8b,0x7e,-1,0x48,0x8b,0x07,0x48,0x8b,0x98,-1,-1,-1,-1};
    constexpr int routeCall[] = {0x83,0x64,0x24,-1,0x00,0x4c,0x8d,0x44,0x24,-1,0x48,0x8b,0x54,0x24,-1,0xe8,-1,-1,-1,-1,0x85,0xc0,0x0f,0x85,-1,-1,-1,-1,0x39,0x44,0x24,-1,0x0f,0x84,-1,-1,-1,-1};
    constexpr int directionMap[] = {0x41,0x8b,0xc7,0xf7,0xd8,0x1b,0xf6,0xf7,0xde};
    constexpr int adjacentArgument[] = {0x44,0x8d,0x46,0x03};
    size_t loads[2]{}, loadCount = 0, route = 0, routeCount = 0;
    for (size_t i = 0; i < code.size; ++i) {
        if (Pattern(code,i,managerLoad)) {
            if (loadCount == 2) { VD10_LOG(L"[VD10] DiscoverLayout rejected: more than two manager loads"); return false; }
            loads[loadCount++] = i;
        }
        if (Pattern(code,i,routeCall)) { route = i; ++routeCount; }
    }
    VD10_LOG(L"[VD10] Layout scan: bytes=%llu managerLoads=%llu routeMatches=%llu", static_cast<unsigned long long>(code.size), static_cast<unsigned long long>(loadCount), static_cast<unsigned long long>(routeCount));
    if (loadCount != 2 || routeCount != 1 || loads[1] >= route) { VD10_LOG(L"[VD10] DiscoverLayout rejected: manager/route patterns"); return false; }
    const unsigned offset = code.bytes[loads[0]+3];
    const auto first = Operand<uint32_t>(code,loads[0]+10);
    const auto second = Operand<uint32_t>(code,loads[1]+10);
    VD10_LOG(L"[VD10] Layout candidate: managerOffset=0x%X currentVtableOffset=0x%X adjacentVtableOffset=0x%X", offset, static_cast<unsigned>(first), static_cast<unsigned>(second));
    if (offset == 0 || offset > 0x78 || offset % sizeof(void*) || offset != code.bytes[loads[1]+3] ||
        first % sizeof(void*) || second % sizeof(void*) || first < 3*sizeof(void*) || second <= first || second > 95*sizeof(void*)) { VD10_LOG(L"[VD10] DiscoverLayout rejected: invalid offsets"); return false; }
    bool directionOk = false, adjacentOk = false;
    for (size_t i = loads[0]+sizeof(managerLoad)/sizeof(int); i < loads[1]; ++i)
        if (Pattern(code,i,directionMap)) directionOk = true;
    for (size_t i = loads[1]+sizeof(managerLoad)/sizeof(int); i < route; ++i)
        if (Pattern(code,i,adjacentArgument)) adjacentOk = true;
    if (!directionOk || !adjacentOk || code.bytes[route+3] != code.bytes[route+9] || code.bytes[route+3] != code.bytes[route+31]) { VD10_LOG(L"[VD10] DiscoverLayout rejected: direction mapping or route argument pattern"); return false; }
    const int64_t branch1 = static_cast<int64_t>(route+28)+Operand<int32_t>(code,route+24);
    const int64_t branch2 = static_cast<int64_t>(route+38)+Operand<int32_t>(code,route+34);
    if (branch1 != branch2 || branch1 < 0 || branch1 >= static_cast<int64_t>(code.size)) { VD10_LOG(L"[VD10] DiscoverLayout rejected: branch targets"); return false; }
    const auto special = code.address+route+20+static_cast<int64_t>(Operand<int32_t>(code,route+16));
    CodeRange helper{};
    constexpr int helperEntry[] = {0x4c,0x8b,0xdc,0x49,0x89,0x5b,0x10,0x49,0x89,0x4b,0x08,0x57,0x48,0x83,0xec,0x20,0x49,0x8b,0xf8,0x48,0x8b,0xca,0x48,0x8b,0x02,0x49,0x83,0x63,0x08,0x00,0x4d,0x8d,0x43,0x08,0x48,0x8d,0x15,-1,-1,-1,-1,0x48,0x8b,0x00,0xe8,-1,-1,-1,-1};
    constexpr int helperMethod[] = {0x48,0x8b,0x4c,0x24,0x30,0x48,0x8b,0x01,0x48,0x8b,0xd7,0x48,0x8b,0x40,0x40,0xe8,-1,-1,-1,-1};
    if (!ReadFunction(shell,special,helper) || !Pattern(helper,0,helperEntry)) { VD10_LOG(L"[VD10] DiscoverLayout rejected: special-route helper entry"); return false; }
    bool methodOk = false;
    for (size_t i=sizeof(helperEntry)/sizeof(int); i<helper.size; ++i)
        if (Pattern(helper,i,helperMethod)) methodOk = true;
    if (!methodOk) { VD10_LOG(L"[VD10] DiscoverLayout rejected: special-route helper method"); return false; }
    const auto iidAddress = special+41+static_cast<int64_t>(Operand<int32_t>(helper,37));
    constexpr GUID remoteIid = {0xc9be252c,0xe386,0x425e,{0xb3,0x3c,0xca,0x42,0x21,0x12,0xf5,0x1f}};
    GUID actual{};
    if (!ImageAddress(shell,iidAddress,false) || !ReadNative(iidAddress,actual) || !IsEqualGUID(actual,remoteIid)) { VD10_LOG(L"[VD10] DiscoverLayout rejected: remote interface GUID"); return false; }
    layout.managerOffset=offset;
    layout.currentSlot=first/sizeof(void*);
    layout.adjacentSlot=second/sizeof(void*);
    layout.special=reinterpret_cast<SpecialRouteFn>(special);
    VD10_LOG(L"[VD10] DiscoverLayout accepted: managerOffset=0x%llX currentSlot=%llu adjacentSlot=%llu specialRva=0x%llX", static_cast<unsigned long long>(layout.managerOffset), static_cast<unsigned long long>(layout.currentSlot), static_cast<unsigned long long>(layout.adjacentSlot), DiagnosticRva(shell,special));
    return true;
}

HRESULT PopupHook(void* self, IVirtualDesktop* desktop, int type) {
    if (g_enabled.load() && g_removePopups.load()) { VD10_LOG(L"[VD10] Desktop popup suppressed"); return S_OK; }
    return g_popup(self, desktop, type);
}

HRESULT PopupOldHook(void* self, IVirtualDesktop* desktop) {
    if (g_enabled.load() && g_removePopups.load()) { VD10_LOG(L"[VD10] Desktop popup suppressed"); return S_OK; }
    return g_popupOld(self, desktop);
}

bool IsDesktopTextCaller(uintptr_t caller) {
    HMODULE twin = GetModuleHandleW(L"twinui.dll");
    return ImageAddress(twin, caller, true);
}

HRESULT DispatchIndicatorText(void* self, void* text, bool flag, uintptr_t caller) {
    if (g_enabled.load() && g_removePopups.load() && IsDesktopTextCaller(caller)) {
        VD10_LOG(L"[VD10] Desktop ShowText suppressed");
        return S_OK;
    }
    return g_indicatorText(self, text, flag);
}

HRESULT WINAPI IndicatorTextHook(void* self, void* text, bool flag) {
    return DispatchIndicatorText(self, text, flag,
                                 reinterpret_cast<uintptr_t>(__builtin_return_address(0)));
}

void InstallIndicatorTextHook() {
    HMODULE indicator = SystemModule(L"Windows.Internal.HardwareConfirmator.dll");
    if (!indicator) return;
    // Windows.Internal.HardwareConfirmator.dll
    WindhawkUtils::SYMBOL_HOOK hardwareConfirmatorHooks[] = {
        {{L"public: virtual int __cdecl winrt::impl::produce<struct winrt::Windows::Internal::HardwareConfirmator::implementation::HardwareConfirmatorHost,struct winrt::Windows::Internal::HardwareConfirmator::IHardwareConfirmatorHost>::ShowText(void *,bool)"},
         reinterpret_cast<void**>(&g_indicatorText), reinterpret_cast<void*>(IndicatorTextHook), true},
    };
    const bool resolved = WindhawkUtils::HookSymbols(indicator, hardwareConfirmatorHooks, ARRAYSIZE(hardwareConfirmatorHooks));
    VD10_LOG(L"[VD10] HardwareConfirmator ShowText: resolver=%d hooked=%d", resolved, g_indicatorText != nullptr);
}

bool SuppressNativeSlide() { return g_enabled.load() && g_legacyDepth != 0; }
template<typename Switch> bool RunLegacySwitch(HWND shell, int direction, Switch&& doSwitch, HRESULT& result, bool* completed = nullptr) {
    if (completed) *completed = false;
    LegacyScope scope;
    const HRESULT beginResult = g_begin(kTransitionType, &kTransitionGuid);
    VD10_LOG(L"[VD10] Legacy request: direction=%d type=0x%X Begin=0x%08lX", direction, kTransitionType, static_cast<unsigned long>(beginResult));
    if (FAILED(beginResult)) return false;
    bool requestOpen = true;
    auto completeRequest = [&]() -> HRESULT {
        if (!requestOpen) return S_OK;
        requestOpen = false;
        const HRESULT endResult = g_end(kTransitionType);
        VD10_LOG(L"[VD10] End=0x%08lX", static_cast<unsigned long>(endResult));
        return endResult;
    };
    bool snapshotReady = false;
    const HRESULT submit = g_window(shell, LegacyTarget(direction));
    VD10_LOG(L"[VD10] TransitionWindow target=0x%X hr=0x%08lX", LegacyTarget(direction), static_cast<unsigned long>(submit));
    if (FAILED(submit)) {
        if (SUCCEEDED(completeRequest())) return false;
    } else {
        const HRESULT flushResult = g_flush();
        VD10_LOG(L"[VD10] DwmFlush=0x%08lX", static_cast<unsigned long>(flushResult));
        if (FAILED(flushResult)) completeRequest();
        else snapshotReady = true;
    }
    result = doSwitch();
    VD10_LOG(L"[VD10] Native SwitchDesktop=0x%08lX", static_cast<unsigned long>(result));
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
    VD10_LOG(L"[VD10-TOUCH] Context commit: touchscreen=%d velocity=%d legacyEligible=%d", touchscreen, velocity, active);
    const HRESULT hr = g_gestureContextCommit(self, handler, velocity, touchscreen);
    VD10_LOG(L"[VD10-TOUCH] Context complete: hr=0x%08lX direction=%d attempted=%d switched=%d shortened=%u", static_cast<unsigned long>(hr), state.direction, state.attempted, state.switched, state.shortened);
    return hr;
}

HRESULT ObserveGestureAdjacent(AdjacentFn original, void* self, IVirtualDesktop* from, int direction, IVirtualDesktop** to, uintptr_t caller) {
    const HRESULT hr = original(self, from, direction, to);
    auto* state = g_gestureState;
    if (state && !state->attempted && caller >= g_contextStart && caller < g_contextEnd) {
        state->destination = nullptr;
        state->direction = -1;
        IVirtualDesktop* selected = nullptr;
        if (SUCCEEDED(hr) && to && ReadNative(reinterpret_cast<uintptr_t>(to), selected) && selected && selected != from && (direction == 3 || direction == 4)) {
            state->destination = selected;
            state->direction = direction - 3;
        }
        VD10_LOG(L"[VD10-TOUCH] Native adjacent lookup: direction=%d hr=0x%08lX validDestination=%d", direction, static_cast<unsigned long>(hr), state->destination != nullptr);
    }
    return hr;
}

HRESULT GestureAdjacentHook(void* self, IVirtualDesktop* from, int direction, IVirtualDesktop** to) {
    return ObserveGestureAdjacent(g_gestureAdjacent, self, from, direction, to, reinterpret_cast<uintptr_t>(__builtin_return_address(0)));
}

HRESULT GestureAdjacentInternalHook(void* self, IVirtualDesktop* from, int direction, IVirtualDesktop** to) {
    return ObserveGestureAdjacent(g_gestureAdjacentInternal, self, from, direction, to, reinterpret_cast<uintptr_t>(__builtin_return_address(0)));
}

HRESULT GestureSwitchHook(void* self, IVirtualDesktop* desktop, int type) {
    auto* state = g_gestureState;
    if (!g_enabled.load() || !state || state->attempted || g_legacyDepth) return g_gestureSwitch(self, desktop, type);
    VD10_LOG(L"[VD10-TOUCH] Native switch: type=%d direction=%d targetMatches=%d", type, state->direction, desktop && desktop == state->destination);
    if (!desktop || desktop != state->destination || state->direction < 0 || state->direction > 1 || (type != 0 && type != 2)) return g_gestureSwitch(self, desktop, type);
    state->attempted = true;
    HWND shell = LocalShellWindow();
    if (!shell || g_busy.test_and_set(std::memory_order_acquire)) {
        VD10_LOG(L"[VD10-TOUCH] Native fallback: shell unavailable or legacy request busy");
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
        VD10_LOG(L"[VD10-TOUCH] Legacy request unavailable; native fallback");
        return g_gestureSwitch(self, desktop, type);
    }
    state->switched = nativeCalled && SUCCEEDED(result) && requestCompleted;
    VD10_LOG(L"[VD10-TOUCH] Legacy touchpad route: switchHr=0x%08lX completed=%d", static_cast<unsigned long>(result), state->switched);
    return result;
}

HRESULT GestureWindowCommitHook(void* self, void* handler, unsigned token, float target, bool touchscreen) {
    auto* state = g_gestureState;
    const bool shorten = g_enabled.load() && state && state->switched && !touchscreen && (target == 1.0f || target == -1.0f);
    VD10_LOG(L"[VD10-TOUCH] Window commit: touchscreen=%d token=%u target=%f shorten=%d", touchscreen, token, static_cast<double>(target), shorten);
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
        VD10_LOG(L"[VD10-TOUCH] Finish native swipe storyboard: delay=%u duration=%u -> 1ms", delay, duration);
        delay = 0;
        duration = 1;
    }
    return g_gestureTiming(self, delay, duration, timing, storyboard, variable, values, count, force);
}

template<typename Switch> bool TryNativeSelectedDesktop(Switch&& doSwitch, HRESULT& result) {
    if (!g_enabled.load() || g_layout.special || g_hotkeyDirection < 0 || g_hotkeyDirection > 1) return false;
    HWND shell = LocalShellWindow();
    if (!shell) return false;
    if (g_busy.test_and_set(std::memory_order_acquire)) { VD10_LOG(L"[VD10] Legacy request busy: reentrant switch skipped"); result = S_OK; return true; }
    BusyGuard busy;
    VD10_LOG(L"[VD10] Route: native-selected desktop direction=%d", g_hotkeyDirection);
    return RunLegacySwitch(shell,g_hotkeyDirection,doSwitch,result);
}
HRESULT AnimatedSwitchHook(void* self, IVirtualDesktop* desktop) {
    if (SuppressNativeSlide()) return g_switch(self, desktop);
    HRESULT result = S_OK;
    if (self && desktop && TryNativeSelectedDesktop([&]{return g_switch(self,desktop);},result)) return result;
    VD10_LOG(L"[VD10] Stock SwitchDesktopWithAnimation: hotkeyDirection=%d", g_hotkeyDirection);
    return g_animatedSwitch(self, desktop);
}
HRESULT AnimatedMonitorHook(void* self,HMONITOR monitor,IVirtualDesktop* desktop) {
    if (SuppressNativeSlide()) return g_switchMonitor(self,monitor,desktop);
    HRESULT result = S_OK;
    if (self && desktop && TryNativeSelectedDesktop([&]{return g_switchMonitor(self,monitor,desktop);},result)) return result;
    VD10_LOG(L"[VD10] Stock monitor SwitchDesktopWithAnimation: hotkeyDirection=%d", g_hotkeyDirection);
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

bool TryLegacyCycle(void* self, int direction, HRESULT& result) {
    if (!g_enabled.load() || !g_layout.special || !self || (direction != 0 && direction != 1)) return false;
    if (g_busy.test_and_set(std::memory_order_acquire)) { VD10_LOG(L"[VD10] Legacy request busy: reentrant switch skipped"); result = S_OK; return true; }
    BusyGuard busy;
    uintptr_t manager = 0, table = 0, current = 0, adjacent = 0;
    const auto& layout = g_layout;
    if (!ReadNative(reinterpret_cast<uintptr_t>(self) + layout.managerOffset, manager) || !manager) {
        VD10_LOG(L"[VD10] Early route rejected: manager field unreadable or null"); return false;
    }
    if (!ReadNative(manager, table) || !ImageAddress(layout.shell,table,false) ||
        (layout.knownTable && table != layout.knownTable)) {
        VD10_LOG(L"[VD10] Early route rejected: vtable validation; actual RVA=0x%llX expected RVA=0x%llX", DiagnosticRva(layout.shell,table), DiagnosticRva(layout.shell,layout.knownTable)); return false;
    }
    if (!ReadNative(table + layout.currentSlot * sizeof(void*), current) || current != reinterpret_cast<uintptr_t>(layout.current)) {
        VD10_LOG(L"[VD10] Early route rejected: GetCurrentDesktop slot=%llu actual RVA=0x%llX resolved RVA=0x%llX", static_cast<unsigned long long>(layout.currentSlot), DiagnosticRva(layout.shell,current), DiagnosticRva(layout.shell,layout.current)); return false;
    }
    if (!ReadNative(table + layout.adjacentSlot * sizeof(void*), adjacent) || adjacent != reinterpret_cast<uintptr_t>(layout.adjacent)) {
        VD10_LOG(L"[VD10] Early route rejected: GetAdjacentDesktop slot=%llu actual RVA=0x%llX resolved RVA=0x%llX", static_cast<unsigned long long>(layout.adjacentSlot), DiagnosticRva(layout.shell,adjacent), DiagnosticRva(layout.shell,layout.adjacent)); return false;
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
    if (!switchFound) { VD10_LOG(L"[VD10] Early route rejected: SwitchDesktop not found in manager vtable"); return false; }
    HWND shell = LocalShellWindow();
    if (!shell) return false;
    DesktopRef from, to;
    auto* mgr = reinterpret_cast<void*>(manager);
    result = reinterpret_cast<CurrentFn>(current)(mgr, &from.p);
    VD10_LOG(L"[VD10] GetCurrentDesktop hr=0x%08lX valid=%d", static_cast<unsigned long>(result), from.p != nullptr);
    if (FAILED(result) || !from.p) return false;
    result = reinterpret_cast<AdjacentFn>(adjacent)(mgr, from.p, direction + 3, &to.p);
    VD10_LOG(L"[VD10] GetAdjacentDesktop hr=0x%08lX valid=%d same=%d", static_cast<unsigned long>(result), to.p != nullptr, to.p == from.p);
    if (FAILED(result) || !to.p || to.p == from.p) return true;
    BOOL specialRoute = FALSE;
    const HRESULT routeHr = layout.special(self, to.p, &specialRoute);
    VD10_LOG(L"[VD10] Special route predicate hr=0x%08lX flag=%d", static_cast<unsigned long>(routeHr), static_cast<int>(specialRoute));
    if (routeHr == S_OK && specialRoute != FALSE) return false;
    if (!g_enabled.load()) return false;
    VD10_LOG(L"[VD10] Route: early native DWM switch direction=%d", direction);
    return RunLegacySwitch(shell,direction,[&]{return g_switch(mgr,to.p);},result);
}

HRESULT CycleHook(void* self, int direction) {
    GestureScope suspendGesture(nullptr);
    VD10_LOG(L"[VD10] Hotkey cycle direction=%d", direction);
    if (SuppressNativeSlide()) { VD10_LOG(L"[VD10] Reentrant cycle suppressed"); return S_OK; }
    HRESULT result = S_OK;
    if (TryLegacyCycle(self, direction, result)) {
        VD10_LOG(L"[VD10] Hotkey handled hr=0x%08lX", static_cast<unsigned long>(result));
        return result;
    }
    HotkeyScope scope(!g_layout.special && (direction == 0 || direction == 1) ? direction : -1);
    VD10_LOG(L"[VD10] Calling original hotkey handler: native-selected route eligible=%d", g_hotkeyDirection >= 0);
    result = g_cycle(self, direction);
    VD10_LOG(L"[VD10] Original hotkey handler hr=0x%08lX", static_cast<unsigned long>(result));
    return result;
}

bool ResolveDwm(HMODULE dwm) {
    auto begin = GetProcAddress(dwm, MAKEINTRESOURCEA(145));
    auto window = GetProcAddress(dwm, MAKEINTRESOURCEA(139));
    auto end = GetProcAddress(dwm, MAKEINTRESOURCEA(140));
    auto flush = GetProcAddress(dwm, "DwmFlush");
    VD10_LOG(L"[VD10] DWM exports: Begin=0x%llX Window=0x%llX End=0x%llX Flush=0x%llX", DiagnosticRva(dwm,begin), DiagnosticRva(dwm,window), DiagnosticRva(dwm,end), DiagnosticRva(dwm,flush));
    if (!begin || !window || !end || !flush) return false;
    constexpr GUID pdb = {0xbbc0d51f,0xde94,0x8952,{0xbe,0x0c,0x45,0x7f,0xc4,0xdb,0x8c,0x0f}};
    const auto base = reinterpret_cast<uintptr_t>(dwm);
    if (MatchesNativeImage(dwm,0x08886f6a,0x2e000,pdb)) {
        VD10_LOG(L"[VD10] DWM known-image path");
        if (reinterpret_cast<uintptr_t>(begin)!=base+0xb460 || reinterpret_cast<uintptr_t>(window)!=base+0x9e50 || reinterpret_cast<uintptr_t>(end)!=base+0xa9a0) return false;
    } else {
        VD10_LOG(L"[VD10] DWM dynamic symbol path");
        void *namedBegin=nullptr,*namedWindow=nullptr,*namedEnd=nullptr;
        WindhawkUtils::SYMBOL_HOOK dwmapiDllHooks[] = {
            {{L"DwmpBeginTransitionRequestWithGUID"}, &namedBegin, nullptr},
            {{L"DwmpTransitionWindow"}, &namedWindow, nullptr},
            {{L"DwmpEndTransitionRequest"}, &namedEnd, nullptr},
        };
        const bool resolved = WindhawkUtils::HookSymbols(dwm,dwmapiDllHooks,ARRAYSIZE(dwmapiDllHooks));
        VD10_LOG(L"[VD10] DWM symbol resolver=%d named Begin=0x%llX Window=0x%llX End=0x%llX", resolved, DiagnosticRva(dwm,namedBegin), DiagnosticRva(dwm,namedWindow), DiagnosticRva(dwm,namedEnd));
        if (!resolved || namedBegin!=reinterpret_cast<void*>(begin) || namedWindow!=reinterpret_cast<void*>(window) || namedEnd!=reinterpret_cast<void*>(end)) return false;
    }
    g_begin=reinterpret_cast<BeginFn>(begin);
    g_window=reinterpret_cast<WindowFn>(window);
    g_end=reinterpret_cast<EndFn>(end);
    g_flush=reinterpret_cast<FlushFn>(flush);
    return true;
}

bool ResolveShell(HMODULE shell, void*& cycle, void*& animated, void*& animatedMonitor) {
    NativeLayout layout{};
    layout.shell=shell;
    const auto base = reinterpret_cast<uintptr_t>(shell);
    constexpr GUID pdb = {0xb81d419f,0x7567,0x47a5,{0x6e,0x74,0xd3,0xe3,0xd2,0xd5,0x74,0xff}};
    if (MatchesNativeImage(shell,0x4630d73d,0x9ea000,pdb)) {
        VD10_LOG(L"[VD10] Shell known-image path");
        constexpr unsigned char cycleEntry[] = {0x48,0x89,0x5c,0x24,0x18,0x48,0x89,0x74,0x24,0x20,0x57,0x41,0x56,0x41,0x57};
        constexpr unsigned char animatedEntry[] = {0x48,0x89,0x5c,0x24,0x10,0x48,0x89,0x74,0x24,0x18,0x57,0x48,0x81,0xec,0xa0,0x00};
        constexpr unsigned char switchEntry[] = {0x48,0x89,0x5c,0x24,0x10,0x57,0x48,0x83,0xec,0x20,0x48,0x8b,0xfa,0x48,0x8b,0xd9};
        constexpr unsigned char routeEntry[] = {0x4c,0x8b,0xdc,0x49,0x89,0x5b,0x10,0x49,0x89,0x4b,0x08,0x57,0x48,0x83,0xec,0x20};
        if (!MatchesEntry(base+0x5bdba4,cycleEntry) || !MatchesEntry(base+0x5bad00,animatedEntry) || !MatchesEntry(base+0x5ba1d0,switchEntry) || !MatchesEntry(base+0x5bd740,routeEntry)) return false;
        cycle=reinterpret_cast<void*>(base+0x5bdba4);
        animated=reinterpret_cast<void*>(base+0x5bad00);
        g_switch=reinterpret_cast<SwitchFn>(base+0x5ba1d0);
        layout.managerOffset=0x18; layout.currentSlot=46; layout.adjacentSlot=48;
        layout.knownTable=base+0x7cd860;
        layout.current=reinterpret_cast<CurrentFn>(base+0x8c4b0);
        layout.adjacent=reinterpret_cast<AdjacentFn>(base+0x5b63b0);
        layout.special=reinterpret_cast<SpecialRouteFn>(base+0x5bd740);
    } else {
        VD10_LOG(L"[VD10] Shell dynamic symbol path");
        // twinui.pcshell.dll
        WindhawkUtils::SYMBOL_HOOK twinuiPcshellHooks[] = {
            {{L"private: long __cdecl CVirtualDesktopHotkeyHandler::_CycleInDirection(enum VirtualDesktopSwitchDirection)"}, &cycle, nullptr},
            {{L"public: virtual long __cdecl CVirtualDesktopManager::SwitchDesktopWithAnimation(struct IVirtualDesktop *)"}, &animated, nullptr, true},
            {{L"public: virtual long __cdecl CVirtualDesktopManager::SwitchDesktop(struct IVirtualDesktop *)"}, reinterpret_cast<void**>(&g_switch), nullptr, true},
            {{L"public: virtual long __cdecl CVirtualDesktopManager::SwitchDesktopWithAnimation(struct HMONITOR__ *,struct IVirtualDesktop *)"}, &animatedMonitor, nullptr, true},
            {{L"public: virtual long __cdecl CVirtualDesktopManager::SwitchDesktop(struct HMONITOR__ *,struct IVirtualDesktop *)"}, reinterpret_cast<void**>(&g_switchMonitor), nullptr, true},
            {{L"public: virtual long __cdecl CVirtualDesktopManager::GetCurrentDesktopInternal(struct IVirtualDesktop * *)", L"public: virtual long __cdecl CVirtualDesktopManager::GetCurrentDesktop(struct IVirtualDesktop * *)"}, reinterpret_cast<void**>(&layout.current), nullptr, true},
            {{L"public: virtual long __cdecl CVirtualDesktopManager::GetAdjacentDesktopInternal(struct IVirtualDesktop *,unsigned int,struct IVirtualDesktop * *)", L"public: virtual long __cdecl CVirtualDesktopManager::GetAdjacentDesktop(struct IVirtualDesktop *,unsigned int,struct IVirtualDesktop * *)"}, reinterpret_cast<void**>(&layout.adjacent), nullptr, true},
        };
        const bool resolved = WindhawkUtils::HookSymbols(shell,twinuiPcshellHooks,ARRAYSIZE(twinuiPcshellHooks));
        VD10_LOG(L"[VD10] Shell symbol resolver=%d Cycle=0x%llX Animated=0x%llX Switch=0x%llX AnimatedMonitor=0x%llX SwitchMonitor=0x%llX", resolved, DiagnosticRva(shell,cycle), DiagnosticRva(shell,animated), DiagnosticRva(shell,g_switch), DiagnosticRva(shell,animatedMonitor), DiagnosticRva(shell,g_switchMonitor));
        VD10_LOG(L"[VD10] Resolved current alternative RVA=0x%llX adjacent alternative RVA=0x%llX (see Windhawk detailed symbol log for matching names)", DiagnosticRva(shell,layout.current), DiagnosticRva(shell,layout.adjacent));
        if (!resolved || !cycle) return false;
        if (!animated || !g_switch) { animated=nullptr; g_switch=nullptr; }
        if (!animatedMonitor || !g_switchMonitor) { animatedMonitor=nullptr; g_switchMonitor=nullptr; }
        if (!animated && !animatedMonitor) return false;
        if (animated && animatedMonitor && animated == animatedMonitor) return false;
        if (!(animated && layout.current && layout.adjacent && DiscoverLayout(shell,reinterpret_cast<uintptr_t>(cycle),layout))) {
            VD10_LOG(L"[VD10] Early route unavailable: animated=%d current=%d adjacent=%d; trying native-selected route", animated != nullptr, layout.current != nullptr, layout.adjacent != nullptr);
            layout=NativeLayout{};
            layout.shell=shell;
        }

    }
    VD10_LOG(L"[VD10] Shell resolved: earlyRoute=%d managerOffset=0x%llX currentSlot=%llu adjacentSlot=%llu currentRVA=0x%llX adjacentRVA=0x%llX", layout.special != nullptr, static_cast<unsigned long long>(layout.managerOffset), static_cast<unsigned long long>(layout.currentSlot), static_cast<unsigned long long>(layout.adjacentSlot), DiagnosticRva(shell,layout.current), DiagnosticRva(shell,layout.adjacent));
    g_layout=layout;
    return true;
}

bool InstallLegacy(HMODULE shell, HMODULE dwm) {
    void *cycle=nullptr,*animated=nullptr,*animatedMonitor=nullptr;
    if (!ResolveShell(shell,cycle,animated,animatedMonitor)) { VD10_LOG(L"[VD10] Initialization failed: shell resolution"); return false; }
    if (!ResolveDwm(dwm)) { VD10_LOG(L"[VD10] Initialization failed: DWM resolution or ordinal mismatch"); return false; }
    if (animated && (!Wh_SetFunctionHook(animated,reinterpret_cast<void*>(AnimatedSwitchHook),reinterpret_cast<void**>(&g_animatedSwitch)) || !g_animatedSwitch)) { VD10_LOG(L"[VD10] Initialization failed: AnimatedSwitch hook"); return false; }
    if (animatedMonitor && (!Wh_SetFunctionHook(animatedMonitor,reinterpret_cast<void*>(AnimatedMonitorHook),reinterpret_cast<void**>(&g_animatedMonitor)) || !g_animatedMonitor)) { VD10_LOG(L"[VD10] Initialization failed: AnimatedMonitor hook"); return false; }
    const bool installed = Wh_SetFunctionHook(cycle,reinterpret_cast<void*>(CycleHook),reinterpret_cast<void**>(&g_cycle)) && g_cycle &&
           Wh_SetFunctionHook(reinterpret_cast<void*>(SystemParametersInfoW),reinterpret_cast<void*>(SpiHook),reinterpret_cast<void**>(&g_spi)) && g_spi;
    VD10_LOG(L"[VD10] Hook installation: success=%d hotkey=%d SPI=%d animated=%d monitor=%d", installed, g_cycle != nullptr, g_spi != nullptr, g_animatedSwitch != nullptr, g_animatedMonitor != nullptr);
    return installed;
}

void InstallOptionalHooks() {
    HMODULE twin = SystemModule(L"twinui.dll");
    if (!twin) return;
    constexpr GUID twinPdb = {0x912bce8e,0x937a,0x7ec4,{0x3d,0xa2,0x00,0x5c,0xee,0xd8,0x90,0x04}};
    const auto base = reinterpret_cast<uintptr_t>(twin);
    if (MatchesNativeImage(twin,0x81d8de5e,0x51e000,twinPdb)) {
        constexpr unsigned char popupEntry[] = {0x48,0x89,0x5c,0x24,0x08,0x55,0x56,0x57,0x41,0x56,0x41,0x57,0x48,0x8b,0xec};
        constexpr unsigned char preferenceEntry[] = {0x8a,0x81,0xa8,0x00,0x00,0x00,0xc3};
        if (MatchesEntry(base+0x35cf20,popupEntry))
            Wh_SetFunctionHook(reinterpret_cast<void*>(base+0x35cf20),reinterpret_cast<void*>(PopupHook),reinterpret_cast<void**>(&g_popup));
        if (MatchesEntry(base+0x1c2820,preferenceEntry))
            Wh_SetFunctionHook(reinterpret_cast<void*>(base+0x1c2820),reinterpret_cast<void*>(PreferenceHook),reinterpret_cast<void**>(&g_preference));
        if (g_popup && g_preference) return;
        if (!g_popup) {
            WindhawkUtils::SYMBOL_HOOK twinuiDllHook[] = {
                {{L"public: virtual long __cdecl CAudioFlyoutController::VirtualDesktopSwitched(struct IVirtualDesktop *,enum VirtualDesktopSwitchType)"}, reinterpret_cast<void**>(&g_popup), reinterpret_cast<void*>(PopupHook), true},
            };
            WindhawkUtils::HookSymbols(twin,twinuiDllHook,ARRAYSIZE(twinuiDllHook));
        }
        return;
    }
    WindhawkUtils::SYMBOL_HOOK twinuiDllHooks[] = {
        {{L"public: virtual long __cdecl CAudioFlyoutController::VirtualDesktopSwitched(struct IVirtualDesktop *)"}, reinterpret_cast<void**>(&g_popupOld), reinterpret_cast<void*>(PopupOldHook), true},
        {{L"public: virtual long __cdecl CAudioFlyoutController::VirtualDesktopSwitched(struct IVirtualDesktop *,enum VirtualDesktopSwitchType)"}, reinterpret_cast<void**>(&g_popup), reinterpret_cast<void*>(PopupHook), true},
        {{L"public: virtual bool __cdecl CSwitchThumbnailDeviceManager::AnimationsEnabled(void)"}, reinterpret_cast<void**>(&g_preference), reinterpret_cast<void*>(PreferenceHook), true},
    };
    WindhawkUtils::HookSymbols(twin,twinuiDllHooks,ARRAYSIZE(twinuiDllHooks));
}

void InstallTouchpadHooks(HMODULE shell) {
    HMODULE twin = SystemModule(L"twinui.dll");
    if (!twin) return;
    void *context=nullptr, *window=nullptr, *nativeSwitch=nullptr, *adjacent=nullptr, *adjacentInternal=nullptr, *timing=nullptr;
    constexpr GUID shellPdb = {0xb81d419f,0x7567,0x47a5,{0x6e,0x74,0xd3,0xe3,0xd2,0xd5,0x74,0xff}};
    constexpr GUID twinPdb = {0x912bce8e,0x937a,0x7ec4,{0x3d,0xa2,0x00,0x5c,0xee,0xd8,0x90,0x04}};
    if (MatchesNativeImage(shell,0x4630d73d,0x9ea000,shellPdb)) {
        const auto base = reinterpret_cast<uintptr_t>(shell);
        constexpr unsigned char contextEntry[] = {0x48,0x89,0x5c,0x24,0x18,0x55,0x56,0x57,0x41,0x54};
        constexpr unsigned char windowEntry[] = {0x48,0x89,0x5c,0x24,0x10,0x48,0x89,0x74,0x24,0x18,0x55,0x57,0x41,0x56};
        constexpr unsigned char switchEntry[] = {0x48,0x89,0x5c,0x24,0x20,0x55,0x56,0x57,0x41,0x54};
        constexpr unsigned char adjacentEntry[] = {0x4c,0x8b,0xdc,0x49,0x89,0x5b,0x10,0x49,0x89,0x6b,0x18};
        if (MatchesEntry(base+0x5c0928,contextEntry) && MatchesEntry(base+0x5c10a0,windowEntry) &&
            MatchesEntry(base+0x5ba5b4,switchEntry) && MatchesEntry(base+0x5b6310,adjacentEntry)) {
            context=reinterpret_cast<void*>(base+0x5c0928);
            window=reinterpret_cast<void*>(base+0x5c10a0);
            nativeSwitch=reinterpret_cast<void*>(base+0x5ba5b4);
            adjacent=reinterpret_cast<void*>(base+0x5b6310);
        }
    }
    if (!context) {
        // twinui.pcshell.dll
        WindhawkUtils::SYMBOL_HOOK twinuiPcshellHooks[] = {
            {{L"public: long __cdecl VirtualDesktopGestureContext::Commit(struct IVirtualDesktopGestureHandlerPrivate *,int,bool)"}, &context, nullptr, true},
            {{L"public: long __cdecl VirtualDesktopGestureWindow::Commit(struct IVirtualDesktopGestureHandlerPrivate *,unsigned int,float,bool)"}, &window, nullptr, true},
            {{L"private: long __cdecl CVirtualDesktopManager::SwitchDesktopInternalPrivate(struct IVirtualDesktop *,enum VirtualDesktopSwitchType)"}, &nativeSwitch, nullptr, true},
            {{L"public: virtual long __cdecl CVirtualDesktopManager::GetAdjacentDesktop(struct IVirtualDesktop *,unsigned int,struct IVirtualDesktop * *)"}, &adjacent, nullptr, true},
            {{L"public: virtual long __cdecl CVirtualDesktopManager::GetAdjacentDesktopInternal(struct IVirtualDesktop *,unsigned int,struct IVirtualDesktop * *)"}, &adjacentInternal, nullptr, true},
        };
        if (!WindhawkUtils::HookSymbols(shell,twinuiPcshellHooks,ARRAYSIZE(twinuiPcshellHooks))) {
            VD10_LOG(L"[VD10-TOUCH] Shell gesture symbol resolution failed");
            return;
        }
    }
    if (MatchesNativeImage(twin,0x81d8de5e,0x51e000,twinPdb)) {
        constexpr unsigned char timingEntry[] = {0x48,0x8b,0xc4,0x55,0x53,0x56,0x57,0x41,0x54,0x41,0x55,0x41,0x56,0x41,0x57};
        const auto address = reinterpret_cast<uintptr_t>(twin)+0xa1ba8;
        if (MatchesEntry(address,timingEntry)) timing=reinterpret_cast<void*>(address);
    }
    if (!timing) {
        WindhawkUtils::SYMBOL_HOOK twinuiDllHook[] = {
            {{L"private: long __cdecl CDCompAbstractThumbnail::_AddTransition(unsigned int,unsigned int,struct TA_TIMINGFUNCTION *,struct IUIAnimationStoryboard2 *,struct IUIAnimationVariable2 *,double * const,unsigned int,bool)"}, &timing, nullptr, true},
        };
        if (!WindhawkUtils::HookSymbols(twin,twinuiDllHook,ARRAYSIZE(twinuiDllHook))) return;
    }
    VD10_LOG(L"[VD10-TOUCH] Resolved: context=0x%llX window=0x%llX switch=0x%llX adjacent=0x%llX internalAdjacent=0x%llX timing=0x%llX", DiagnosticRva(shell,context), DiagnosticRva(shell,window), DiagnosticRva(shell,nativeSwitch), DiagnosticRva(shell,adjacent), DiagnosticRva(shell,adjacentInternal), DiagnosticRva(twin,timing));
    if (!context || !window || !nativeSwitch || (!adjacent && !adjacentInternal) || !timing) {
        VD10_LOG(L"[VD10-TOUCH] Unsupported gesture path: required symbols unavailable; native touchpad retained");
        return;
    }
    void* shellTargets[] = {context, window, nativeSwitch, adjacent, adjacentInternal};
    for (auto target : shellTargets) if (target && !ImageAddress(shell,reinterpret_cast<uintptr_t>(target),true)) return;
    if (!ImageAddress(twin,reinterpret_cast<uintptr_t>(timing),true)) return;
    if (adjacent == adjacentInternal) adjacentInternal = nullptr;
    void* uniqueTargets[] = {context, window, nativeSwitch, adjacent, adjacentInternal, timing};
    for (size_t i=0; i<ARRAYSIZE(uniqueTargets); ++i) for (size_t j=i+1; j<ARRAYSIZE(uniqueTargets); ++j)
        if (uniqueTargets[i] && uniqueTargets[i] == uniqueTargets[j]) return;
    CodeRange gestureCode{};
    if (!ReadFunction(shell,reinterpret_cast<uintptr_t>(context),gestureCode)) {
        VD10_LOG(L"[VD10-TOUCH] Cannot verify gesture context bounds; native touchpad retained");
        return;
    }
    g_contextStart = gestureCode.address;
    g_contextEnd = gestureCode.address + gestureCode.size;
    auto hook = [](void* target, void* replacement, auto& original) {
        return Wh_SetFunctionHook(target,replacement,reinterpret_cast<void**>(&original)) && original;
    };
    const bool installed =
        (!adjacent || hook(adjacent,reinterpret_cast<void*>(GestureAdjacentHook),g_gestureAdjacent)) &&
        (!adjacentInternal || hook(adjacentInternal,reinterpret_cast<void*>(GestureAdjacentInternalHook),g_gestureAdjacentInternal)) &&
        hook(nativeSwitch,reinterpret_cast<void*>(GestureSwitchHook),g_gestureSwitch) &&
        hook(timing,reinterpret_cast<void*>(GestureTimingHook),g_gestureTiming) &&
        hook(window,reinterpret_cast<void*>(GestureWindowCommitHook),g_gestureWindowCommit) &&
        hook(context,reinterpret_cast<void*>(GestureContextCommitHook),g_gestureContextCommit);
    g_touchpadReady = installed;
    VD10_LOG(L"[VD10-TOUCH] Optional gesture hooks installed=%d", installed);
}
} 

BOOL Wh_ModInit() {
    g_diagnosticLogging.store(Wh_GetIntSetting(L"enableDiagnosticLogging") != 0, std::memory_order_relaxed);
    VD10_LOG(L"[VD10] Diagnostic build 1.5 initialization");
    if (!IsWindows11()) { VD10_LOG(L"[VD10] Initialization rejected: unsupported Windows version"); return FALSE; }
    HMODULE shell = SystemModule(L"twinui.pcshell.dll");
    HMODULE dwm = SystemModule(L"dwmapi.dll");
    if (!shell || !dwm || !InstallLegacy(shell, dwm)) { VD10_LOG(L"[VD10] Initialization failed"); return FALSE; }
    g_removePopups = Wh_GetIntSetting(L"removeDesktopPopups") != 0;
    InstallOptionalHooks();
    InstallIndicatorTextHook();
    InstallTouchpadHooks(shell);
    g_enabled = true;
    VD10_LOG(L"[VD10] Initialization successful: popupSetting=%d popupNew=%d popupOld=%d ShowText=%d preference=%d", g_removePopups.load(), g_popup != nullptr, g_popupOld != nullptr, g_indicatorText != nullptr, g_preference != nullptr);
    return TRUE;
}
void Wh_ModSettingsChanged() {
    g_diagnosticLogging.store(Wh_GetIntSetting(L"enableDiagnosticLogging") != 0, std::memory_order_relaxed);
    g_removePopups = Wh_GetIntSetting(L"removeDesktopPopups") != 0;
    VD10_LOG(L"[VD10] Settings changed: removeDesktopPopups=%d", g_removePopups.load());
}
void Wh_ModBeforeUninit() { g_enabled = false; VD10_LOG(L"[VD10] Unloading"); }

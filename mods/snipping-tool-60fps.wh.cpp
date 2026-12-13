// ==WindhawkMod==
// @id              snipping-tool-60fps
// @name            Snipping Tool 60 FPS
// @description     Set Snipping Tool's recording frame rate (60 FPS by default)
// @version         0.2.0
// @author          HeyOkay
// @github          https://github.com/HeyOkay
// @include         SnippingTool.exe
// @architecture    x86-64
// @compilerOptions -lruntimeobject -lole32 -loleaut32 -luser32
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Snipping Tool 60 FPS

Sets the frame rate of new MP4 encoding profiles created directly by Snipping
Tool. The default is 60 FPS. Change **Target frame rate** in the mod's settings
to an integer from 30 to 120. Higher values are capped at 120 FPS. Values below 30 use 60 FPS.
Enable **Match monitor refresh rate** to use the current refresh rate of the
monitor under the pointer when a new profile is created. The refresh rate is
rounded to the nearest integer and capped at 120 FPS. If the display query
fails, the manual FPS value is used.

Above 60 FPS the mod also shortens the minimum update interval of new Windows
Graphics Capture sessions when supported by Windows. This allows more frames
to reach the recorder. Older systems without `GraphicsCaptureSession.MinUpdateInterval`
keep their original capture cadence. The encoder can repeat frames when capture
or rendering is slower than the requested rate.

The caller must belong to the process's main executable. Calls made by other
DLLs are left unchanged. This check distinguishes calling modules, not recording
from editing: MP4 export profiles created directly by the app are also affected.

Settings apply to new profiles and sessions without restarting Snipping Tool. An ongoing
recording keeps its original profile. Existing recordings and saved videos
are not modified in place.
Disable the mod to restore the original behavior for subsequent operations.

Compatibility depends on the app using this public CreateMp4 path. An app update
that changes its encoding path may require adaptation. Targets x64 and ARM64;
on-device testing has been performed on x64 only. Capture performance depends
on display updates, the selected area, hardware, and encoder throughput.

Diagnostics use Windhawk's optional logging. No custom log files are created.
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- fps: 60
  $name: Target frame rate
  $name:ru-RU: Частота кадров
  $description: >-
    Integer from 30 to 120 FPS. Higher values use 120. Values below 30 use 60.
    Applies to new recordings and other new app-owned MP4 profiles.
    An ongoing recording is not changed.
  $description:ru-RU: >-
    От 30 до 120 FPS. Значения выше 120 ограничиваются до 120, ниже 30 заменяются на 60.
    Применяется к новым записям и другим новым профилям MP4 приложения.
    Текущая запись не меняется.
- matchMonitorRefreshRate: false
  $name: Match monitor refresh rate
  $name:ru-RU: Использовать частоту обновления монитора
  $description: >-
    Use the current refresh rate of the monitor under the pointer when a new
    profile is created, rounded to the nearest integer FPS. Limited to 120 FPS.
    Falls back to the manual FPS if the query fails.
  $description:ru-RU: >-
    Использовать текущую герцовку монитора под указателем при создании нового
    профиля с округлением до целого FPS. Максимум 120 FPS. При ошибке
    определения частоты используется ручное значение FPS.
*/
// ==/WindhawkModSettings==

#include <windows.h>
#include <roapi.h>
#include <algorithm>
#include <atomic>
#include <vector>
#include <windhawk_utils.h>
#include <winrt/Windows.Foundation.h>
#include <winrt/Windows.Graphics.Capture.h>
#include <winrt/Windows.Media.MediaProperties.h>

namespace {
using namespace winrt::Windows::Graphics::Capture;
using winrt::Windows::Graphics::SizeInt32;
using winrt::Windows::Media::MediaProperties::MediaEncodingProfile;
using winrt::Windows::Media::MediaProperties::IMediaEncodingProfileStatics;

constexpr uint32_t kDefaultFps = 60;
constexpr uint32_t kMaxFps = 120;
constexpr uint32_t kMatchMonitor = 1u << 16;
constexpr uint32_t kManualFpsMask = kMatchMonitor - 1;
std::atomic<uint32_t> g_settings{kDefaultFps};
HMODULE g_appModule{};
HMODULE g_factoryModule{};
HMODULE g_poolModules[2]{};
HMODULE g_sessionModule{};
SRWLOCK g_hookLock = SRWLOCK_INIT;
bool g_unloading = false;

// IInspectable's six slots, followed by CreateM4a, CreateMp3, CreateWma, CreateMp4.
constexpr size_t kCreateMp4Slot = 9;
using CreateMp4 = int32_t(WINAPI*)(void*, int32_t, void**) noexcept;
CreateMp4 g_createMp4{};
using CreatePool = int32_t(WINAPI*)(void*, void*, int32_t, int32_t, SizeInt32, void**) noexcept;
using CreateSession = int32_t(WINAPI*)(void*, void*, void**) noexcept;
CreatePool g_createPool{}, g_createFreePool{};
CreateSession g_createSession{};

void LoadSettings() {
    const int value = Wh_GetIntSetting(L"fps");
    const uint32_t fps = value < 30 ? kDefaultFps : (std::min)(uint32_t(value), kMaxFps);
    const bool matchMonitor = Wh_GetIntSetting(L"matchMonitorRefreshRate") != 0;
    g_settings.store(fps | (matchMonitor ? kMatchMonitor : 0), std::memory_order_relaxed);
    Wh_Log(L"Target frame rate=%u (configured=%d), match monitor=%d", fps, value, matchMonitor);
}

uint32_t GetMonitorFps() noexcept {
    POINT point{};
    HMONITOR monitor = GetCursorPos(&point)
                           ? MonitorFromPoint(point, MONITOR_DEFAULTTOPRIMARY)
                           : MonitorFromWindow(nullptr, MONITOR_DEFAULTTOPRIMARY);
    MONITORINFOEXW info{};
    info.cbSize = sizeof(info);
    if (!GetMonitorInfoW(monitor, reinterpret_cast<MONITORINFO*>(&info))) return 0;

    // DisplayConfig preserves fractional refresh rates (e.g. 59.94 -> 60),
    // unlike DEVMODE's integer frequency. Query active paths only and retry
    // briefly if the display topology changes between sizing and querying.
    try {
        constexpr UINT32 flags = QDC_ONLY_ACTIVE_PATHS | QDC_VIRTUAL_MODE_AWARE;
        for (int attempt = 0; attempt < 3; ++attempt) {
            UINT32 pathCount = 0, modeCount = 0;
            if (GetDisplayConfigBufferSizes(flags, &pathCount, &modeCount) != ERROR_SUCCESS) break;
            if (!pathCount || !modeCount) break;
            std::vector<DISPLAYCONFIG_PATH_INFO> paths(pathCount);
            std::vector<DISPLAYCONFIG_MODE_INFO> modes(modeCount);
            const LONG status = QueryDisplayConfig(flags, &pathCount, paths.data(),
                                                   &modeCount, modes.data(), nullptr);
            if (status == ERROR_INSUFFICIENT_BUFFER) continue;
            if (status != ERROR_SUCCESS) break;
            for (UINT32 i = 0; i < pathCount; ++i) {
                const auto& path = paths[i];
                if (!path.targetInfo.targetAvailable) continue;
                DISPLAYCONFIG_SOURCE_DEVICE_NAME name{};
                name.header.type = DISPLAYCONFIG_DEVICE_INFO_GET_SOURCE_NAME;
                name.header.size = sizeof(name);
                name.header.adapterId = path.sourceInfo.adapterId;
                name.header.id = path.sourceInfo.id;
                if (DisplayConfigGetDeviceInfo(&name.header) != ERROR_SUCCESS ||
                    _wcsicmp(name.viewGdiDeviceName, info.szDevice) != 0) continue;
                const auto rate = path.targetInfo.refreshRate;
                if (rate.Numerator && rate.Denominator) {
                    const uint32_t fps = (uint64_t{rate.Numerator} + rate.Denominator / 2) /
                                         rate.Denominator;
                    if (fps) return fps;
                }
            }
            break;
        }
    } catch (...) {}

    DEVMODEW mode{};
    mode.dmSize = sizeof(mode);
    if (EnumDisplaySettingsExW(info.szDevice, ENUM_CURRENT_SETTINGS, &mode, 0) &&
        (mode.dmFields & DM_DISPLAYFREQUENCY) && mode.dmDisplayFrequency > 1) {
        return mode.dmDisplayFrequency;
    }
    return 0;
}

bool CalledByApp(void* caller) noexcept {
    HMODULE callerModule{};
    return GetModuleHandleExW(
        GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS | GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
        reinterpret_cast<PCWSTR>(caller), &callerModule) && callerModule == g_appModule;
}

uint32_t TargetFps(uint32_t settings, uint32_t& monitorFps) noexcept {
    monitorFps = (settings & kMatchMonitor) ? GetMonitorFps() : 0;
    return monitorFps ? (std::min)(monitorFps, kMaxFps) : settings & kManualFpsMask;
}

int32_t WINAPI CreateSessionHook(void* self, void* item, void** result) noexcept {
    const uint32_t settings = g_settings.load(std::memory_order_relaxed);
    const int32_t hr = g_createSession(self, item, result);
    if (FAILED(hr) || !result || !*result || !CalledByApp(__builtin_return_address(0))) return hr;

    uint32_t monitorFps{};
    const uint32_t fps = TargetFps(settings, monitorFps);
    if (fps <= 60) return hr;
    try {
        GraphicsCaptureSession session{nullptr};
        winrt::copy_from_abi(session, *result);
        auto interval = session.try_as<IGraphicsCaptureSession5>();
        if (!interval) {
            Wh_Log(L"MinUpdateInterval unavailable, keeping system capture cadence");
            return hr;
        }
        // Leave one millisecond of scheduling margin for capture jitter.
        const auto previous = interval.MinUpdateInterval();
        const uint32_t periodMs = 1000 / fps;
        const auto target = std::chrono::milliseconds(periodMs > 1 ? periodMs - 1 : 1);
        if (previous > target) {
            interval.MinUpdateInterval(target);
            Wh_Log(L"Capture at %u FPS: minimum interval %lld -> %lld (100 ns)",
                   fps, previous.count(), interval.MinUpdateInterval().count());
        }
    } catch (winrt::hresult_error const& error) {
        Wh_Log(L"Capture interval failed: 0x%08X", static_cast<unsigned>(error.code().value));
    } catch (...) {
        Wh_Log(L"Unexpected error configuring capture interval");
    }
    return hr;
}

// CreateCaptureSession is an instance method. Resolve it from the first real
// pool, avoiding a D3D device allocation and GPU initialization at app startup.
void ObservePool(void* pool) noexcept {
    AcquireSRWLockExclusive(&g_hookLock);
    if (!g_unloading && !g_createSession) {
        // IDirect3D11CaptureFramePool: IInspectable, Recreate, TryGetNextFrame,
        // add_FrameArrived, remove_FrameArrived, CreateCaptureSession.
        auto method = reinterpret_cast<CreateSession>((*reinterpret_cast<void***>(pool))[10]);
        if (GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS,
                               reinterpret_cast<PCWSTR>(method), &g_sessionModule)) {
            if (!WindhawkUtils::SetFunctionHook(method, CreateSessionHook, &g_createSession)) {
                FreeLibrary(g_sessionModule);
                g_sessionModule = nullptr;
                Wh_Log(L"Cannot hook CreateCaptureSession");
            } else if (!Wh_ApplyHookOperations()) {
                Wh_Log(L"Cannot apply CreateCaptureSession hook");
            }
        }
    }
    ReleaseSRWLockExclusive(&g_hookLock);
}

template<CreatePool& original>
int32_t WINAPI CreatePoolHook(void* self, void* device, int32_t format, int32_t buffers,
                              SizeInt32 size, void** result) noexcept {
    const int32_t hr = original(self, device, format, buffers, size, result);
    if (SUCCEEDED(hr) && result && *result && CalledByApp(__builtin_return_address(0))) {
        ObservePool(*result);
    }
    return hr;
}

int32_t WINAPI CreateMp4Hook(void* self, int32_t quality, void** result) noexcept {
    void* caller = __builtin_return_address(0);
    const bool fromApp = CalledByApp(caller);

    // Each new profile gets one snapshot. Settings updates cannot alter a
    // profile that has already been returned to an ongoing recording.
    const uint32_t settings = g_settings.load(std::memory_order_relaxed);
    int32_t hr = g_createMp4(self, quality, result);
    if (FAILED(hr) || !result || !*result) {
        Wh_Log(L"CreateMp4 caller=%p app=%d quality=%d HRESULT=0x%08X",
               caller, fromApp, quality, static_cast<unsigned>(hr));
        return hr;
    }

    try {
        MediaEncodingProfile profile{nullptr};
        winrt::copy_from_abi(profile, *result);
        auto video = profile.Video();
        if (!video) {
            Wh_Log(L"CreateMp4 caller=%p app=%d quality=%d has no video properties",
                   caller, fromApp, quality);
            return hr;
        }
        auto ratio = video.FrameRate();
        if (!ratio) {
            Wh_Log(L"CreateMp4 caller=%p app=%d quality=%d has no frame rate",
                   caller, fromApp, quality);
            return hr;
        }
        const uint32_t oldNumerator = ratio.Numerator();
        const uint32_t oldDenominator = ratio.Denominator();
        Wh_Log(L"CreateMp4 caller=%p app=%d quality=%d original=%u/%u",
               caller, fromApp, quality, oldNumerator, oldDenominator);
        if (!fromApp) return hr;

        uint32_t monitorFps{};
        const uint32_t fps = TargetFps(settings, monitorFps);

        try {
            ratio.Denominator(1);
            ratio.Numerator(fps);
        } catch (...) {
            try {
                ratio.Numerator(oldNumerator);
                ratio.Denominator(oldDenominator);
            } catch (...) {}
            throw;
        }
        Wh_Log(L"CreateMp4 set=%u/%u bitrate=%u size=%ux%u monitor=%u",
               ratio.Numerator(), ratio.Denominator(), video.Bitrate(), video.Width(), video.Height(), monitorFps);
    } catch (winrt::hresult_error const& error) {
        Wh_Log(L"CreateMp4 profile change failed: 0x%08X", static_cast<unsigned>(error.code().value));
    } catch (...) {
        Wh_Log(L"CreateMp4 profile change failed with an unexpected exception");
    }
    return hr;
}

template<typename Interface, CreatePool& original>
void HookPoolFactory(HMODULE& module) noexcept {
    try {
        auto factory = winrt::get_activation_factory<Interface>(
            winrt::name_of<Direct3D11CaptureFramePool>());
        auto method = reinterpret_cast<CreatePool>((*reinterpret_cast<void***>(winrt::get_abi(factory)))[6]);
        if (GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS,
                               reinterpret_cast<PCWSTR>(method), &module) &&
            WindhawkUtils::SetFunctionHook(method, CreatePoolHook<original>, &original)) return;
    } catch (...) {}
    Wh_Log(L"Capture pool factory hook unavailable");
}

void ReleaseModules() noexcept {
    if (g_sessionModule) FreeLibrary(g_sessionModule);
    for (auto module : g_poolModules) {
        if (module) FreeLibrary(module);
    }
    if (g_factoryModule) {
        FreeLibrary(g_factoryModule);
        g_factoryModule = nullptr;
    }
}
}

BOOL Wh_ModInit() {
    LoadSettings();
    g_appModule = GetModuleHandleW(nullptr);
    if (!g_appModule) return FALSE;

    const HRESULT apartment = RoInitialize(RO_INIT_MULTITHREADED);
    if (FAILED(apartment) && apartment != RPC_E_CHANGED_MODE) {
        Wh_Log(L"RoInitialize failed: 0x%08X", static_cast<unsigned>(apartment));
        return FALSE;
    }

    void* createMp4 = nullptr;
    try {
        // The factory is local: its reference is released while this apartment
        // is still initialized. Only an owned code-module reference survives.
        // Use the name/Interface overload: the Class/Interface overload also
        // keeps a hidden static C++/WinRT cache reference beyond this scope.
        auto factory = winrt::get_activation_factory<IMediaEncodingProfileStatics>(
            winrt::name_of<MediaEncodingProfile>());
        void* function = (*reinterpret_cast<void***>(winrt::get_abi(factory)))[kCreateMp4Slot];
        if (GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS,
                              reinterpret_cast<PCWSTR>(function), &g_factoryModule)) {
            createMp4 = function;
        } else {
            Wh_Log(L"Cannot retain CreateMp4 implementation module: %lu", GetLastError());
        }
    } catch (winrt::hresult_error const& error) {
        Wh_Log(L"Cannot obtain CreateMp4: 0x%08X", static_cast<unsigned>(error.code().value));
    } catch (...) {
        Wh_Log(L"Cannot obtain CreateMp4: unexpected exception");
    }
    // Keep the implementation DLL mapped through deferred hook application and
    // normal hook removal, even if RoUninitialize drops COM's own DLL reference.
    if (!createMp4 || !WindhawkUtils::SetFunctionHook(
                          reinterpret_cast<CreateMp4>(createMp4), CreateMp4Hook, &g_createMp4)) {
        if (SUCCEEDED(apartment)) RoUninitialize();
        ReleaseModules();
        return FALSE;
    }
    HookPoolFactory<IDirect3D11CaptureFramePoolStatics, g_createPool>(g_poolModules[0]);
    HookPoolFactory<IDirect3D11CaptureFramePoolStatics2, g_createFreePool>(g_poolModules[1]);
    if (SUCCEEDED(apartment)) RoUninitialize();
    return TRUE;
}

void Wh_ModAfterInit() {
    Wh_Log(L"Snipping Tool 60 FPS " WH_MOD_VERSION L" ready: public API, caller-module filtering");
}

void Wh_ModBeforeUninit() {
    AcquireSRWLockExclusive(&g_hookLock);
    g_unloading = true;
    ReleaseSRWLockExclusive(&g_hookLock);
}

void Wh_ModUninit() {
    ReleaseModules();
}

void Wh_ModSettingsChanged() {
    LoadSettings();
}

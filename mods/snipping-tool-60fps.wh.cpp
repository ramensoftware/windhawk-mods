// ==WindhawkMod==
// @id              snipping-tool-60fps
// @name            Snipping Tool 60 FPS
// @description     Set Snipping Tool's own MP4 encoding profiles to 60 FPS through the public WinRT API
// @version         0.2.0
// @author          HeyOkay
// @github          https://github.com/HeyOkay
// @include         SnippingTool.exe
// @architecture    amd64
// @compilerOptions -lruntimeobject -lole32 -loleaut32
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Snipping Tool 60 FPS

Sets new MP4 encoding profiles created directly by Snipping Tool to 60 FPS.
Uses the public Windows Runtime `MediaEncodingProfile.CreateMp4` interface,
without private function addresses, object offsets, or executable-version hashes.

The caller must belong to the process's main executable. Calls made by other
DLLs are left unchanged. This check distinguishes calling modules, not recording
from editing: MP4 export profiles created directly by the app are also affected.

Applies to new profiles; existing recordings and videos are not modified.
Disable the mod to restore the original behavior for subsequent operations.

Compatibility depends on the app using this public CreateMp4 path. An app update
that changes its encoding path may require adaptation. x64 builds are supported;
ARM64 runtime behavior has not been verified. Capture performance still depends
on display updates, the selected area, hardware, and encoder throughput.

Diagnostics use Windhawk's optional logging. No custom log files are created.
*/
// ==/WindhawkModReadme==

#include <windows.h>
#include <roapi.h>
#include <winrt/Windows.Foundation.h>
#include <winrt/Windows.Media.MediaProperties.h>

namespace {
using winrt::Windows::Media::MediaProperties::MediaEncodingProfile;
using winrt::Windows::Media::MediaProperties::IMediaEncodingProfileStatics;

constexpr uint32_t kFps = 60;
HMODULE g_appModule{};
HMODULE g_factoryModule{};

// IInspectable's six slots, followed by CreateM4a, CreateMp3, CreateWma, CreateMp4.
constexpr size_t kCreateMp4Slot = 9;
using CreateMp4 = int32_t(WINAPI*)(void*, int32_t, void**);
CreateMp4 g_createMp4{};

int32_t WINAPI CreateMp4Hook(void* self, int32_t quality, void** result) noexcept {
    // Capture in the hook itself, not in a helper whose caller would be this DLL.
    void* caller = __builtin_return_address(0);
    HMODULE callerModule{};
    const bool fromApp = GetModuleHandleExW(
        GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS | GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
        reinterpret_cast<PCWSTR>(caller), &callerModule) && callerModule == g_appModule;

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

        try {
            ratio.Denominator(1);
            ratio.Numerator(kFps);
        } catch (...) {
            try {
                ratio.Numerator(oldNumerator);
                ratio.Denominator(oldDenominator);
            } catch (...) {}
            throw;
        }
        Wh_Log(L"CreateMp4 set=%u/%u bitrate=%u size=%ux%u",
               ratio.Numerator(), ratio.Denominator(), video.Bitrate(), video.Width(), video.Height());
    } catch (winrt::hresult_error const& error) {
        Wh_Log(L"CreateMp4 profile change failed: 0x%08X", static_cast<unsigned>(error.code().value));
    } catch (...) {
        Wh_Log(L"CreateMp4 profile change failed with an unexpected exception");
    }
    return hr;
}

void ReleaseFactoryModule() noexcept {
    if (g_factoryModule) {
        FreeLibrary(g_factoryModule);
        g_factoryModule = nullptr;
    }
}
}

BOOL Wh_ModInit() {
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
    if (SUCCEEDED(apartment)) RoUninitialize();

    // Keep the implementation DLL mapped through deferred hook application and
    // normal hook removal, even if RoUninitialize drops COM's own DLL reference.
    if (!createMp4 || !Wh_SetFunctionHook(createMp4, reinterpret_cast<void*>(CreateMp4Hook),
                                         reinterpret_cast<void**>(&g_createMp4))) {
        ReleaseFactoryModule();
        return FALSE;
    }
    return TRUE;
}

void Wh_ModAfterInit() {
    Wh_Log(L"Snipping Tool 60 FPS 0.2.0 ready: public API, caller-module filtering");
}

void Wh_ModUninit() {
    // Windhawk has already removed the hook and finished its active calls.
    ReleaseFactoryModule();
}

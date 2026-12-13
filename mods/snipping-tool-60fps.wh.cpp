// ==WindhawkMod==
// @id              snipping-tool-60fps
// @name            Snipping Tool 60 FPS
// @description     Record new Snipping Tool videos at 60 FPS using its native recording pipeline
// @version         0.1.1
// @author          HeyOkay
// @github          https://github.com/HeyOkay
// @include         SnippingTool.exe
// @architecture    x86-64
// @compilerOptions -lruntimeobject -lole32 -loleaut32 -lbcrypt
// ==/WindhawkMod==
// ==WindhawkModReadme==
/*
# Snipping Tool 60 FPS

Sets the recording profile to 60 FPS before Snipping Tool calculates its bitrate
and initializes frame selection. Uses the built-in capture, audio and MP4 encoder.

Supported application: **Microsoft.ScreenSketch 11.2609.15.0, x64**.
The exact executable is checked before hooks are installed. Other executable
versions are left unchanged.

The setting applies to **new recordings**. Disable the mod to return to stock
behavior for subsequent recordings. Capture and encoding performance still depend
on the selected screen area, hardware, and display content.

A small `status-<PID>.log` in the mod's Windhawk storage records initialization and
recording profiles. It contains no screen pixels or audio, and stops growing at
1 MiB. No per-frame hooks or timer/timestamp changes are used.
*/
// ==/WindhawkModReadme==

#include <windows.h>
#include <roapi.h>
#include <bcrypt.h>
#include <winrt/Windows.Foundation.h>
#include <winrt/Windows.Media.MediaProperties.h>
#include <cstdio>
#include <cstring>

namespace {
using winrt::Windows::Media::MediaProperties::MediaEncodingProfile;
using winrt::Windows::Media::MediaProperties::IMediaEncodingProfileStatics;

constexpr char kVersion[] = "0.1.1";
constexpr uint32_t kFps = 60;
constexpr uintptr_t kEncoderInitializeRva = 0x8AB60;
constexpr size_t kEncoderProfileOffset = 0xB8;
constexpr unsigned char kEncoderPrologue[] = {
    0x48,0x8B,0xC4,0x48,0x89,0x58,0x18,0x48,0x89,0x70,0x20,0x88,0x50,0x10,0x57,0x41,
    0x54,0x41,0x55,0x41,0x56,0x41,0x57,0x48,0x81,0xEC,0xF0,0x02,0x00,0x00,0x0F,0x29};
constexpr unsigned char kExecutableSha256[] = {
    0x6c,0xc3,0x30,0x4e,0xa2,0xa1,0xfb,0x45,0x28,0x04,0x9c,0x9c,0x30,0x56,0x92,0xb6,
    0x00,0x9c,0x9b,0x1f,0x9f,0x30,0x36,0x7f,0xef,0x28,0xc0,0xba,0xe9,0x73,0x28,0x52};

HANDLE g_log = INVALID_HANDLE_VALUE;
SRWLOCK g_logLock = SRWLOCK_INIT;
IMediaEncodingProfileStatics g_profileFactory{nullptr};
HMODULE g_factoryModule{};
bool g_factoryHookRegistered{};
bool g_hooksReady{};
thread_local unsigned g_encoderScope = 0;

using EncoderInitialize = void(*)(void*, bool);
using CreateMp4 = int32_t(WINAPI*)(void*, int32_t, void**);
EncoderInitialize g_encoderInitialize{};
CreateMp4 g_createMp4{};

// Only recording initialization is logged, not the per-frame capture path.
void Log(const char* event, uint32_t numerator = 0, uint32_t denominator = 0,
         uint32_t bitrate = 0, uint32_t width = 0, uint32_t height = 0,
         int32_t error = 0) noexcept {
    char row[512];
    int count = snprintf(row, sizeof(row),
        "{\"event\":\"%s\",\"version\":\"%s\",\"pid\":%lu,\"ticks\":%llu,"
        "\"fps_num\":%u,\"fps_den\":%u,\"bitrate\":%u,\"width\":%u,\"height\":%u,\"error\":%d}\n",
        event, kVersion, GetCurrentProcessId(), GetTickCount64(), numerator,
        denominator, bitrate, width, height, error);
    if (count <= 0 || count >= static_cast<int>(sizeof(row))) return;
    AcquireSRWLockExclusive(&g_logLock);
    if (g_log != INVALID_HANDLE_VALUE) {
        LARGE_INTEGER size{};
        if (GetFileSizeEx(g_log, &size) && size.QuadPart + count <= 1024 * 1024) {
            DWORD written;
            WriteFile(g_log, row, static_cast<DWORD>(count), &written, nullptr);
        }
    }
    ReleaseSRWLockExclusive(&g_logLock);
    Wh_Log(L"%S", row);
}

void OpenLog() noexcept {
    wchar_t storage[32768];
    if (!Wh_GetModStoragePath(storage, std::size(storage))) return;
    CreateDirectoryW(storage, nullptr);
    wchar_t path[32768];
    if (swprintf_s(path, L"%ls\\status-%lu.log", storage, GetCurrentProcessId()) < 0) return;
    g_log = CreateFileW(path, FILE_APPEND_DATA | FILE_READ_ATTRIBUTES,
                        FILE_SHARE_READ | FILE_SHARE_WRITE, nullptr,
                        OPEN_ALWAYS, FILE_ATTRIBUTE_NORMAL, nullptr);
}

bool ExactExecutableHash() noexcept {
    wchar_t path[32768];
    DWORD length = GetModuleFileNameW(nullptr, path, std::size(path));
    if (!length || length >= std::size(path)) return false;
    HANDLE file = CreateFileW(path, GENERIC_READ, FILE_SHARE_READ | FILE_SHARE_WRITE | FILE_SHARE_DELETE,
                              nullptr, OPEN_EXISTING, FILE_FLAG_SEQUENTIAL_SCAN, nullptr);
    if (file == INVALID_HANDLE_VALUE) return false;
    BCRYPT_ALG_HANDLE algorithm{};
    BCRYPT_HASH_HANDLE hash{};
    bool ok = BCryptOpenAlgorithmProvider(&algorithm, BCRYPT_SHA256_ALGORITHM, nullptr, 0) >= 0;
    if (ok) ok = BCryptCreateHash(algorithm, &hash, nullptr, 0, nullptr, 0, 0) >= 0;
    unsigned char buffer[32768], digest[32]{};
    DWORD bytes;
    while (ok) {
        if (!ReadFile(file, buffer, sizeof(buffer), &bytes, nullptr)) { ok = false; break; }
        if (!bytes) break;
        ok = BCryptHashData(hash, buffer, bytes, 0) >= 0;
    }
    if (ok) ok = BCryptFinishHash(hash, digest, sizeof(digest), 0) >= 0;
    if (hash) BCryptDestroyHash(hash);
    if (algorithm) BCryptCloseAlgorithmProvider(algorithm, 0);
    CloseHandle(file);
    return ok && memcmp(digest, kExecutableSha256, sizeof(digest)) == 0;
}

bool SupportedExecutable(unsigned char* base) noexcept {
    auto dos = reinterpret_cast<IMAGE_DOS_HEADER*>(base);
    if (dos->e_magic != IMAGE_DOS_SIGNATURE) return false;
    auto nt = reinterpret_cast<IMAGE_NT_HEADERS64*>(base + dos->e_lfanew);
    return nt->Signature == IMAGE_NT_SIGNATURE &&
           nt->FileHeader.Machine == IMAGE_FILE_MACHINE_AMD64 &&
           nt->FileHeader.TimeDateStamp == 0x6AB41345 &&
           nt->OptionalHeader.SizeOfImage == 0x26E000 &&
           ExactExecutableHash() &&
           memcmp(base + kEncoderInitializeRva, kEncoderPrologue, sizeof(kEncoderPrologue)) == 0;
}

void LogProfile(const char* event, void* raw) noexcept {
    if (!raw) { Log("profile_missing"); return; }
    try {
        MediaEncodingProfile profile{nullptr};
        winrt::copy_from_abi(profile, raw);
        auto video = profile.Video();
        if (!video) { Log("video_properties_missing"); return; }
        auto ratio = video.FrameRate();
        if (!ratio) { Log("frame_rate_missing"); return; }
        Log(event, ratio.Numerator(), ratio.Denominator(), video.Bitrate(), video.Width(), video.Height());
    } catch (winrt::hresult_error const& error) { Log("profile_read_failed", 0, 0, 0, 0, 0, error.code().value); }
      catch (...) { Log("profile_read_exception"); }
}

int32_t WINAPI CreateMp4Hook(void* self, int32_t quality, void** result) noexcept {
    int32_t hr = g_createMp4(self, quality, result);
    if (!g_encoderScope || FAILED(hr) || !result || !*result) return hr;
    try {
        MediaEncodingProfile profile{nullptr};
        winrt::copy_from_abi(profile, *result);
        auto video = profile.Video();
        if (!video) { Log("video_properties_missing"); return hr; }
        auto ratio = video.FrameRate();
        if (!ratio) { Log("frame_rate_missing"); return hr; }
        const uint32_t oldNumerator = ratio.Numerator();
        const uint32_t oldDenominator = ratio.Denominator();
        Log("recording_profile_original", oldNumerator, oldDenominator);
        try {
            ratio.Denominator(1);
            ratio.Numerator(kFps);
        } catch (...) {
            // Return the profile to its original valid ratio if a setter fails.
            try { ratio.Numerator(oldNumerator); ratio.Denominator(oldDenominator); } catch (...) {}
            throw;
        }
        LogProfile("recording_profile_set", *result);
    } catch (winrt::hresult_error const& error) { Log("set_60fps_failed", 0, 0, 0, 0, 0, error.code().value); }
      catch (...) { Log("set_60fps_exception"); }
    return hr;
}

// Scope the public factory hook to the native recorder's synchronous initialization.
// Other CreateMp4 calls (preview, thumbnails, editing, etc.) retain their behavior.
void EncoderInitializeHook(void* self, bool option) {
    struct Scope {
        Scope() noexcept { ++g_encoderScope; }
        ~Scope() { --g_encoderScope; }
    };
    {
        Scope scope;
        g_encoderInitialize(self, option);
    }
    // The verified native function owns the profile at this exact offset.
    void* profile = *reinterpret_cast<void**>(static_cast<unsigned char*>(self) + kEncoderProfileOffset);
    LogProfile("recording_initialized", profile);
}

void CloseLog() noexcept {
    AcquireSRWLockExclusive(&g_logLock);
    if (g_log != INVALID_HANDLE_VALUE) { CloseHandle(g_log); g_log = INVALID_HANDLE_VALUE; }
    ReleaseSRWLockExclusive(&g_logLock);
}
void ReleaseFactory() noexcept {
    g_profileFactory = nullptr;
    // Called after Windhawk removes hooks, or when no hook was registered.
    if (g_factoryModule) { FreeLibrary(g_factoryModule); g_factoryModule = nullptr; }
}
}

BOOL Wh_ModInit() {
    OpenLog();
    Log("loading");
    auto base = reinterpret_cast<unsigned char*>(GetModuleHandleW(nullptr));
    if (!base || !SupportedExecutable(base)) {
        Log("unsupported_executable");
        CloseLog();
        return FALSE;
    }
    Log("executable_guard_passed");
    HRESULT apartment = RoInitialize(RO_INIT_MULTITHREADED);
    bool ok = false;
    try {
        g_profileFactory = winrt::get_activation_factory<MediaEncodingProfile, IMediaEncodingProfileStatics>();
        void* createMp4 = (*reinterpret_cast<void***>(winrt::get_abi(g_profileFactory)))[9];
        // A WinRT activation-factory reference alone does not retain its code DLL:
        // RoUninitialize can unload Windows.Media.dll before hooks are applied.
        // Hold an explicit reference to the actual implementation module until
        // Wh_ModUninit, which runs after Windhawk has removed the hooks.
        if (GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS,
                              reinterpret_cast<PCWSTR>(createMp4), &g_factoryModule)) {
            Log("factory_module_retained");
            g_factoryHookRegistered = Wh_SetFunctionHook(createMp4, reinterpret_cast<void*>(CreateMp4Hook), reinterpret_cast<void**>(&g_createMp4));
            ok = g_factoryHookRegistered &&
                 Wh_SetFunctionHook(base + kEncoderInitializeRva, reinterpret_cast<void*>(EncoderInitializeHook), reinterpret_cast<void**>(&g_encoderInitialize));
        } else Log("factory_module_retain_failed", 0, 0, 0, 0, 0, static_cast<int32_t>(GetLastError()));
    } catch (winrt::hresult_error const& error) { Log("initialize_failed", 0, 0, 0, 0, 0, error.code().value); }
      catch (...) { Log("initialize_exception"); }
    if (SUCCEEDED(apartment)) RoUninitialize();
    g_hooksReady = ok;
    if (!ok) {
        Log("hooks_failed");
        // Keep a partially registered public hook and its module alive until
        // normal hook removal. Without the native scope hook it changes nothing.
        if (g_factoryHookRegistered) return TRUE;
        ReleaseFactory();
        CloseLog();
        return FALSE;
    }
    return TRUE;
}
void Wh_ModAfterInit() { Log(g_hooksReady ? "ready" : "inactive_hook_failure", kFps, 1); }
void Wh_ModUninit() {
    Log("unloaded");
    ReleaseFactory();
    CloseLog();
}

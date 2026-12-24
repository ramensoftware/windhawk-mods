// ==WindhawkMod==
// @id              resolution-swap
// @name            Quick Resolution Swap
// @description     Switch resolution and refresh rate in one click from the system tray. Built for quick swaps between FPS games and desktop use.
// @version         1.4
// @author          Dienkdt
// @github          https://github.com/dienbinhthuongg
// @license         MIT
// @include         windhawk.exe
// @compilerOptions -lgdi32 -ldwmapi -luxtheme -ladvapi32
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Quick Resolution Swap

## Introduction

**Switch your primary monitor’s resolution and refresh rate in one click.** Quick Resolution Swap is built for players who use one display setup for FPS games and another for everyday use.

On first run, the mod detects the primary monitor’s native resolution and offers up to four presets for Full HD, 1440p (QHD), or 4K (UHD). The available choices depend on the modes Windows reports for your display.

| System tray icon | Tray menu | Preset editor |
| :---: | :---: | :---: |
| ![Quick Resolution Swap system tray icon](https://raw.githubusercontent.com/dienbinhthuongg/windhawk-mods/1fd3d4798594e9d504f86e224306580d84bee16d/docs/quick-resolution-swap/quick-resolution-swap-tray-icon.png) | ![Right-click menu for choosing a resolution preset](https://raw.githubusercontent.com/dienbinhthuongg/windhawk-mods/1fd3d4798594e9d504f86e224306580d84bee16d/docs/quick-resolution-swap/quick-resolution-swap-tray-menu.jpg) | ![Preset editor showing four FPS presets at 240 Hz](https://raw.githubusercontent.com/dienbinhthuongg/windhawk-mods/1fd3d4798594e9d504f86e224306580d84bee16d/docs/quick-resolution-swap/quick-resolution-swap-presets.jpg) |

## How to use

1. **Left-click** the tray icon to cycle through your saved presets.
2. **Right-click** the icon to select a preset directly. The active preset has a check mark.
3. Choose **Edit presets… → Add preset…** to pick a suggested FPS mode or create a custom preset. The mod fills in the highest supported refresh rate for the selected resolution. You can edit the rate before saving.
4. Click **Save** to store up to ten presets. Use the tray icon to apply one.

When testing a new NVIDIA custom mode, select **Keep mode** within 15 seconds. The previous mode is restored automatically when the timer expires.

## Display changes

The mod switches the primary display for the current Windows session. It stores
your presets using Windhawk's own storage. When disabled, it restores a display
mode it changed if the display is still using the mod's last applied mode.
New NVIDIA custom modes are previewed with a 15-second rollback timer.
Confirmed custom modes can be reused during the current mod session.

Unlike [Auto Refresh Rate](https://windhawk.net/mods/auto-refresh-rate), this mod
lets you switch resolution and refresh rate together from the tray. Its presets
are applied on demand.
*/
// ==/WindhawkModReadme==

#include <windows.h>
#include <shellapi.h>
#include <dwmapi.h>
#include <uxtheme.h>
#include <algorithm>
#include <array>
#include <cwchar>
#include <iterator>
#include <vector>

#define RESOLUTION_SWITCHER_VERSION L"1.4"

static const GUID RESOLUTION_TRAY_GUID = {
    0x7A8D31F2, 0x52C4, 0x4A91, {0xB7, 0x26, 0x9D, 0x41, 0xE8, 0x53, 0x6C, 0x12}
};

static constexpr int MAX_PRESETS = 10;
static constexpr UINT WM_TRAY_CALLBACK = WM_APP + 1;
static constexpr UINT WM_RELOAD_SETTINGS = WM_APP + 2;
static constexpr UINT_PTR CONFIRM_TIMER = 2;
static constexpr UINT MENU_PRESET_BASE = 1001;
static constexpr UINT MENU_SETTINGS = 1101;
static constexpr UINT MENU_OPEN_WINDHAWK = 1103;

struct Preset {
    int width;
    int height;
    int refresh;
    bool operator==(const Preset&) const = default;
};

struct PresetList {
    int count;
    Preset modes[MAX_PRESETS];
};
static_assert(sizeof(PresetList) == 124);

static constexpr wchar_t kPresetStorage[] = L"presets_v2";
static PresetList g_presets{};
static HINSTANCE g_hInstance;
static HANDLE g_trayThread;
static HWND volatile g_trayHwnd;
static volatile LONG g_shutdownRequested;
static HICON g_trayIcon;
static bool g_trayVersion4;
static bool g_switching;
static WCHAR g_windhawkPath[MAX_PATH];
static UINT g_taskbarCreatedMsg;

static bool ValidPreset(Preset mode)
{
    return mode.width >= 1 && mode.width <= 9999 &&
           mode.height >= 1 && mode.height <= 9999 &&
           mode.refresh >= 1 && mode.refresh <= 9999;
}

struct DisplayState {
    WCHAR name[CCHDEVICENAME];
    WCHAR monitorId[128];
    DEVMODEW mode;
};

static void ReadMonitorId(PCWSTR display, WCHAR (&id)[128])
{
    id[0] = L'\0';
    for (DWORD index = 0;; ++index) {
        DISPLAY_DEVICEW monitor{sizeof(monitor)};
        if (!EnumDisplayDevicesW(display, index, &monitor, EDD_GET_DEVICE_INTERFACE_NAME)) {
            return;
        }
        if (monitor.StateFlags & DISPLAY_DEVICE_ACTIVE) {
            wcscpy_s(id, monitor.DeviceID);
            return;
        }
    }
}

static bool IsSameMonitor(const DisplayState& display)
{
    if (!display.monitorId[0]) {
        return false;
    }
    WCHAR currentId[128];
    ReadMonitorId(display.name, currentId);
    return wcscmp(currentId, display.monitorId) == 0;
}

static bool ReadPrimaryDisplay(DisplayState* display)
{
    for (DWORD index = 0;; ++index) {
        DISPLAY_DEVICEW device{sizeof(device)};
        if (!EnumDisplayDevicesW(nullptr, index, &device, 0)) {
            return false;
        }
        if (device.StateFlags & DISPLAY_DEVICE_PRIMARY_DEVICE) {
            wcscpy_s(display->name, device.DeviceName);
            ReadMonitorId(display->name, display->monitorId);
            display->mode = {};
            display->mode.dmSize = sizeof(display->mode);
            return EnumDisplaySettingsExW(display->name, ENUM_CURRENT_SETTINGS, &display->mode, 0);
        }
    }
}

static Preset FromDisplayMode(const DEVMODEW& mode)
{
    return {static_cast<int>(mode.dmPelsWidth), static_cast<int>(mode.dmPelsHeight),
            static_cast<int>(mode.dmDisplayFrequency)};
}

static Preset CurrentPreset()
{
    DisplayState display{};
    return ReadPrimaryDisplay(&display) ? FromDisplayMode(display.mode) : Preset{};
}

static bool IsModeActive(const DisplayState& display, Preset target)
{
    DEVMODEW current{};
    current.dmSize = sizeof(current);
    return EnumDisplaySettingsExW(display.name, ENUM_CURRENT_SETTINGS, &current, 0) &&
           FromDisplayMode(current) == target;
}

static LONG ChangeMode(const DisplayState& display, DEVMODEW mode, DWORD flags)
{
    mode.dmFields &= DM_PELSWIDTH | DM_PELSHEIGHT | DM_BITSPERPEL |
                     DM_DISPLAYFREQUENCY | DM_DISPLAYORIENTATION |
                     DM_DISPLAYFLAGS | DM_DISPLAYFIXEDOUTPUT;
    return ChangeDisplaySettingsExW(display.name, &mode, nullptr, flags, nullptr);
}

struct WindowsDisplayChange {
    DisplayState original;
    Preset applied;
};

[[clang::no_destroy]] static std::vector<WindowsDisplayChange> g_windowsChanges;

static void RecordWindowsMode(const DisplayState& before, Preset target)
{
    if (!before.monitorId[0]) {
        return;
    }
    const auto position = std::find_if(g_windowsChanges.begin(), g_windowsChanges.end(),
        [&before](const WindowsDisplayChange& change) {
            return wcscmp(change.original.name, before.name) == 0;
        });
    if (position == g_windowsChanges.end()) {
        g_windowsChanges.push_back({before, target});
        return;
    }
    if (wcscmp(position->original.monitorId, before.monitorId) != 0 ||
        position->applied != FromDisplayMode(before.mode)) {
        position->original = before;
    }
    position->applied = target;
}

static void RestoreWindowsModes()
{
    for (const auto& change : g_windowsChanges) {
        const Preset original = FromDisplayMode(change.original.mode);
        if (original != change.applied && IsSameMonitor(change.original) &&
            IsModeActive(change.original, change.applied)) {
            const LONG result = ChangeMode(change.original, change.original.mode, 0);
            Wh_Log(L"Restoring the original Windows mode: %ld", result);
        }
    }
    g_windowsChanges.clear();
}

static bool ApplyWindowsMode(const DisplayState& display, Preset target)
{
    for (DWORD index = 0;; ++index) {
        DEVMODEW candidate{};
        candidate.dmSize = sizeof(candidate);
        if (!EnumDisplaySettingsExW(display.name, index, &candidate, 0)) {
            return false;
        }
        if (FromDisplayMode(candidate) != target ||
            candidate.dmBitsPerPel != display.mode.dmBitsPerPel ||
            candidate.dmDisplayOrientation != display.mode.dmDisplayOrientation ||
            candidate.dmDisplayFlags != display.mode.dmDisplayFlags ||
            ChangeMode(display, candidate, CDS_TEST) != DISP_CHANGE_SUCCESSFUL) {
            continue;
        }
        LONG result = ChangeMode(display, candidate, 0);
        if (IsModeActive(display, target)) {
            RecordWindowsMode(display, target);
            Wh_Log(L"Temporary Windows mode applied (%ld)", result);
            return true;
        }
        Wh_Log(L"Windows display mode did not become active (%ld)", result);
        if (!IsModeActive(display, FromDisplayMode(display.mode))) {
            ChangeMode(display, display.mode, 0);
            return false;
        }
    }
}

static int FindActivePreset(Preset current)
{
    for (int i = 0; i < g_presets.count; ++i) {
        if (g_presets.modes[i] == current) {
            return i;
        }
    }
    return -1;
}

static HWND TrayWindow()
{
    return static_cast<HWND>(InterlockedCompareExchangePointer(
        reinterpret_cast<void* volatile*>(&g_trayHwnd), nullptr, nullptr));
}

static void SetTrayWindow(HWND hwnd)
{
    InterlockedExchangePointer(reinterpret_cast<void* volatile*>(&g_trayHwnd), hwnd);
}

struct Resolution {
    int width;
    int height;
    bool operator==(const Resolution&) const = default;
};

static Resolution ResolutionOf(Preset preset)
{
    return {preset.width, preset.height};
}

struct DisplayProfiles {
    Resolution native{};
    Preset current{};
    std::vector<Preset> modes;
};

static Resolution ReadPreferredResolution(const DisplayState& display)
{
    for (int retry = 0; retry < 3; ++retry) {
        UINT32 pathCount = 0;
        UINT32 modeCount = 0;
        if (GetDisplayConfigBufferSizes(QDC_ONLY_ACTIVE_PATHS, &pathCount, &modeCount) != ERROR_SUCCESS) {
            return {};
        }
        std::vector<DISPLAYCONFIG_PATH_INFO> paths(pathCount);
        std::vector<DISPLAYCONFIG_MODE_INFO> modes(modeCount);
        const LONG result = QueryDisplayConfig(QDC_ONLY_ACTIVE_PATHS, &pathCount, paths.data(),
                                               &modeCount, modes.data(), nullptr);
        if (result == ERROR_INSUFFICIENT_BUFFER) {
            continue;
        }
        if (result != ERROR_SUCCESS) {
            return {};
        }
        for (UINT32 i = 0; i < pathCount; ++i) {
            const auto& path = paths[i];
            DISPLAYCONFIG_SOURCE_DEVICE_NAME source{};
            source.header = {DISPLAYCONFIG_DEVICE_INFO_GET_SOURCE_NAME, sizeof(source),
                             path.sourceInfo.adapterId, path.sourceInfo.id};
            if (DisplayConfigGetDeviceInfo(&source.header) != ERROR_SUCCESS ||
                wcscmp(source.viewGdiDeviceName, display.name) != 0) {
                continue;
            }
            DISPLAYCONFIG_TARGET_PREFERRED_MODE preferred{};
            preferred.header = {DISPLAYCONFIG_DEVICE_INFO_GET_TARGET_PREFERRED_MODE, sizeof(preferred),
                                path.targetInfo.adapterId, path.targetInfo.id};
            if (DisplayConfigGetDeviceInfo(&preferred.header) != ERROR_SUCCESS ||
                !preferred.width || !preferred.height) {
                continue;
            }
            Resolution native{static_cast<int>(preferred.width), static_cast<int>(preferred.height)};
            if (display.mode.dmDisplayOrientation == DMDO_90 || display.mode.dmDisplayOrientation == DMDO_270) {
                std::swap(native.width, native.height);
            }
            return native;
        }
        return {};
    }
    return {};
}

static DisplayProfiles ReadDisplayProfiles()
{
    DisplayProfiles profiles;
    DisplayState display{};
    if (!ReadPrimaryDisplay(&display)) {
        return profiles;
    }
    profiles.current = FromDisplayMode(display.mode);
    profiles.native = ReadPreferredResolution(display);
    if (!profiles.native.width) {
        profiles.native = ResolutionOf(profiles.current);
    }
    if (ValidPreset(profiles.current) && profiles.current.refresh > 1) {
        profiles.modes.push_back(profiles.current);
    }
    for (DWORD index = 0;; ++index) {
        DEVMODEW mode{};
        mode.dmSize = sizeof(mode);
        if (!EnumDisplaySettingsExW(display.name, index, &mode, 0)) {
            break;
        }
        const Preset preset = FromDisplayMode(mode);
        if (mode.dmBitsPerPel != display.mode.dmBitsPerPel ||
            mode.dmDisplayOrientation != display.mode.dmDisplayOrientation ||
            mode.dmDisplayFlags != display.mode.dmDisplayFlags ||
            !ValidPreset(preset) || preset.refresh <= 1) {
            continue;
        }
        auto same = std::find_if(profiles.modes.begin(), profiles.modes.end(),
            [preset](Preset item) { return ResolutionOf(item) == ResolutionOf(preset); });
        if (same == profiles.modes.end()) {
            profiles.modes.push_back(preset);
        } else {
            same->refresh = std::max(same->refresh, preset.refresh);
        }
    }
    return profiles;
}

static int HighestRefresh(const DisplayProfiles& profiles, Resolution resolution)
{
    auto mode = std::find_if(profiles.modes.begin(), profiles.modes.end(),
        [resolution](Preset item) { return ResolutionOf(item) == resolution; });
    return mode == profiles.modes.end() ? 0 : mode->refresh;
}

static std::vector<Preset> SuggestedPresets(const DisplayProfiles& display)
{
    // Prefer familiar FPS resolutions, with higher-resolution options on larger panels.
    static constexpr Resolution fhd[] = {
        {1280, 960}, {1440, 1080}, {1728, 1080}, {1024, 768}, {1600, 900}, {1280, 720}
    };
    static constexpr Resolution qhd[] = {
        {1920, 1440}, {2304, 1440}, {1440, 1080}, {1920, 1080}, {1280, 960}, {1024, 768}
    };
    static constexpr Resolution uhd[] = {
        {2880, 2160}, {3456, 2160}, {2560, 1440}, {1920, 1440}, {1920, 1080}, {1280, 960}
    };
    const auto native = display.native;
    const int shortSide = std::min(native.width, native.height);
    const auto& candidates = shortSide >= 2160 ? uhd : (shortSide >= 1440 ? qhd : fhd);
    std::vector<Preset> result;
    auto add = [&](Resolution size) {
        if (size.width > native.width || size.height > native.height ||
            std::any_of(result.begin(), result.end(),
                        [size](Preset mode) { return ResolutionOf(mode) == size; })) {
            return;
        }
        const int rate = HighestRefresh(display, size);
        if (rate) {
            result.push_back({size.width, size.height, rate});
        }
    };
    add(native);
    for (Resolution candidate : candidates) {
        add(candidate);
    }
    if (result.empty() && ValidPreset(display.current)) {
        result.push_back(display.current);
    }
    return result;
}

static PresetList LoadSettings()
{
    PresetList loaded{};
    if (Wh_GetBinaryValue(kPresetStorage, &loaded, sizeof(loaded)) == sizeof(loaded) &&
        loaded.count >= 1 && loaded.count <= MAX_PRESETS &&
        std::all_of(loaded.modes, loaded.modes + loaded.count, ValidPreset)) {
        for (int i = loaded.count; i < MAX_PRESETS; ++i) {
            if (!ValidPreset(loaded.modes[i])) {
                loaded.modes[i] = {};
            }
        }
        return loaded;
    }
    if (Wh_GetBinaryValue(L"presets_v1", &loaded, sizeof(loaded)) == sizeof(loaded) &&
        loaded.count >= 1 && loaded.count <= MAX_PRESETS &&
        std::all_of(loaded.modes, loaded.modes + loaded.count, ValidPreset)) {
        for (int i = loaded.count; i < MAX_PRESETS; ++i) {
            // Blank slots in earlier builds were filled with the old factory values.
            const Preset legacyDefault = i == 1 ? Preset{1728, 1080, 240} : Preset{1920, 1080, 60};
            if (!ValidPreset(loaded.modes[i]) || loaded.modes[i] == legacyDefault) {
                loaded.modes[i] = {};
            }
        }
        return loaded;
    }
    const int legacyCount = Wh_GetIntValue(L"preset_count", 0);
    if (legacyCount > 0) {
        loaded = {};
        loaded.count = std::clamp(legacyCount, 1, MAX_PRESETS);
        for (int i = 0; i < MAX_PRESETS; ++i) {
            const Preset defaults = i == 1 ? Preset{1728, 1080, 240} : Preset{1920, 1080, 60};
            WCHAR key[32];
            swprintf(key, ARRAYSIZE(key), L"preset%d_width", i + 1);
            const int width = Wh_GetIntValue(key, defaults.width);
            swprintf(key, ARRAYSIZE(key), L"preset%d_height", i + 1);
            const int height = Wh_GetIntValue(key, defaults.height);
            swprintf(key, ARRAYSIZE(key), L"preset%d_refresh", i + 1);
            const int refresh = Wh_GetIntValue(key, defaults.refresh);
            const Preset mode{width, height, refresh};
            if (i < loaded.count || (ValidPreset(mode) && mode != defaults)) {
                loaded.modes[i] = ValidPreset(mode) ? mode : defaults;
            }
        }
        return loaded;
    }

    const auto suggestions = SuggestedPresets(ReadDisplayProfiles());
    loaded = {};
    loaded.count = static_cast<int>(std::min<size_t>(suggestions.size(), 4));
    std::copy_n(suggestions.begin(), loaded.count, loaded.modes);
    if (!loaded.count) {
        loaded.count = 1;
        loaded.modes[0] = {1920, 1080, 60};
    }
    return loaded;
}

typedef unsigned int NvU32_RS;
typedef unsigned short NvU16_RS;
typedef unsigned char NvU8_RS;
typedef int NvAPI_Status_RS;

typedef void* (__cdecl *NvApiQueryInterface_RS)(unsigned int);
typedef NvAPI_Status_RS (__cdecl *NvApiInitialize_RS)();
typedef NvAPI_Status_RS (__cdecl *NvApiGetPrimaryDisplayId_RS)(NvU32_RS*);
typedef NvAPI_Status_RS (__cdecl *NvApiGetTiming_RS)(NvU32_RS, void*, void*);
typedef NvAPI_Status_RS (__cdecl *NvApiTryCustomDisplay_RS)(NvU32_RS*, NvU32_RS, void*);
typedef NvAPI_Status_RS (__cdecl *NvApiEnumCustomDisplay_RS)(NvU32_RS, NvU32_RS, void*);

#define RS_NVAPI_OK                    0
#define RS_NVAPI_ID_INITIALIZE         0x0150E828u
#define RS_NVAPI_ID_GET_PRIMARY        0x1E9D8A31u
#define RS_NVAPI_ID_GET_TIMING         0x175167E9u
#define RS_NVAPI_ID_TRY_CUSTOM         0x1F7DB630u
#define RS_NVAPI_ID_ENUM_CUSTOM        0xA2072D59u
#define RS_NVAPI_ID_REVERT_CUSTOM      0xCBBD40F0u

struct RS_NV_VIEWPORTF
{
    float x;
    float y;
    float w;
    float h;
};

#pragma pack(push, 8)
struct RS_NV_TIMINGEXT
{
    NvU32_RS flag;
    NvU16_RS rr;
    NvU16_RS _pad_rr;
    NvU32_RS rrx1k;
    NvU32_RS aspect;
    NvU16_RS rep;
    NvU16_RS _pad_rep;
    NvU32_RS status;
    NvU8_RS name[40];
};

struct RS_NV_TIMING
{
    NvU16_RS HVisible;
    NvU16_RS HBorder;
    NvU16_RS HFrontPorch;
    NvU16_RS HSyncWidth;
    NvU16_RS HTotal;
    NvU8_RS HSyncPol;
    NvU8_RS _pad_HSyncPol;

    NvU16_RS VVisible;
    NvU16_RS VBorder;
    NvU16_RS VFrontPorch;
    NvU16_RS VSyncWidth;
    NvU16_RS VTotal;
    NvU8_RS VSyncPol;
    NvU8_RS _pad_VSyncPol;

    NvU16_RS interlaced;
    NvU16_RS _pad_interlaced;
    NvU32_RS pclk;
    RS_NV_TIMINGEXT etc;
};

struct RS_NV_CUSTOM_DISPLAY
{
    NvU32_RS version;
    NvU32_RS width;
    NvU32_RS height;
    NvU32_RS depth;
    NvU32_RS colorFormat;
    RS_NV_VIEWPORTF srcPartition;
    float xRatio;
    float yRatio;
    RS_NV_TIMING timing;
    NvU32_RS hwModeSetOnly : 1;
    NvU32_RS _reserved_hw : 31;
};
#pragma pack(pop)

static_assert(sizeof(RS_NV_TIMINGEXT) == 64, "NV_TIMINGEXT size mismatch");
static_assert(sizeof(RS_NV_TIMING) == 96, "NV_TIMING size mismatch");
static_assert(sizeof(RS_NV_CUSTOM_DISPLAY) == 144, "NV_CUSTOM_DISPLAY size mismatch");

struct NvTimingInput {
    NvU32_RS version;
    NvU32_RS width;
    NvU32_RS height;
    float refresh;
    NvU32_RS flags;
    NvU32_RS type;
};
static_assert(sizeof(NvTimingInput) == 24);

using NvRevert = NvAPI_Status_RS (__cdecl*)(NvU32_RS*, NvU32_RS);

static HMODULE g_nvapiModule;

struct NvidiaTrial {
    NvU32_RS displayId;
    NvRevert revert;
    DisplayState previous;
    Preset target;
    RS_NV_CUSTOM_DISPLAY customMode;
    bool existing;
};

struct ConfirmedNvidiaMode {
    NvU32_RS displayId;
    Preset target;
    RS_NV_CUSTOM_DISPLAY mode;
};

static NvidiaTrial g_activeNvidiaTrial{};
[[clang::no_destroy]] static std::vector<ConfirmedNvidiaMode> g_confirmedNvidiaModes;

static NvApiQueryInterface_RS GetNvApi()
{
    if (!g_nvapiModule) {
#ifdef _WIN64
        LPCWSTR dll = L"nvapi64.dll";
#else
        LPCWSTR dll = L"nvapi.dll";
#endif
        HMODULE module = LoadLibraryExW(dll, nullptr, LOAD_LIBRARY_SEARCH_SYSTEM32);
        if (!module) {
            return nullptr;
        }
        auto query = reinterpret_cast<NvApiQueryInterface_RS>(
            GetProcAddress(module, "nvapi_QueryInterface"));
        auto initialize = query ? reinterpret_cast<NvApiInitialize_RS>(
            query(RS_NVAPI_ID_INITIALIZE)) : nullptr;
        if (!initialize || initialize() != RS_NVAPI_OK) {
            FreeLibrary(module);
            return nullptr;
        }
        g_nvapiModule = module;
        return query;
    }
    return reinterpret_cast<NvApiQueryInterface_RS>(
        GetProcAddress(g_nvapiModule, "nvapi_QueryInterface"));
}

static bool RevertTrial(NvidiaTrial trial)
{
    if (!IsSameMonitor(trial.previous)) {
        return false;
    }
    const Preset previous = FromDisplayMode(trial.previous.mode);
    const auto status = trial.revert(&trial.displayId, 1);
    Wh_Log(L"NVIDIA revert result: %d", status);
    if (!IsModeActive(trial.previous, previous)) {
        ChangeMode(trial.previous, trial.previous.mode, 0);
    }
    return IsModeActive(trial.previous, previous);
}

static bool EndActiveNvidiaTrial()
{
    const NvidiaTrial trial = g_activeNvidiaTrial;
    if (!trial.displayId) {
        return true;
    }
    if (IsSameMonitor(trial.previous) && IsModeActive(trial.previous, trial.target) &&
        !RevertTrial(trial)) {
        return false;
    }
    g_activeNvidiaTrial = {};
    return true;
}

static unsigned NvRefresh(const RS_NV_TIMING& timing)
{
    if (timing.etc.rr > 1) {
        return timing.etc.rr;
    }
    return (timing.etc.rrx1k + 500) / 1000;
}

static bool TryNvidiaMode(NvApiTryCustomDisplay_RS tryMode, RS_NV_CUSTOM_DISPLAY mode,
                          NvidiaTrial* trial)
{
    mode.hwModeSetOnly = 0;
    const auto status = tryMode(&trial->displayId, 1, &mode);
    Wh_Log(L"NVIDIA modeset result: %d (existing: %d)", status, trial->existing);
    if (status == RS_NVAPI_OK && IsModeActive(trial->previous, trial->target)) {
        trial->customMode = mode;
        return true;
    }
    if (status == RS_NVAPI_OK ||
        !IsModeActive(trial->previous, FromDisplayMode(trial->previous.mode))) {
        RevertTrial(*trial);
    }
    return false;
}

static bool StartNvidiaTrial(const DisplayState& display, Preset target, NvidiaTrial* trial)
{
    auto query = GetNvApi();
    if (!query || !display.monitorId[0] || display.mode.dmDisplayOrientation != DMDO_DEFAULT) {
        return false;
    }
    auto getPrimary = reinterpret_cast<NvApiGetPrimaryDisplayId_RS>(query(RS_NVAPI_ID_GET_PRIMARY));
    auto getTiming = reinterpret_cast<NvApiGetTiming_RS>(query(RS_NVAPI_ID_GET_TIMING));
    auto tryMode = reinterpret_cast<NvApiTryCustomDisplay_RS>(query(RS_NVAPI_ID_TRY_CUSTOM));
    auto list = reinterpret_cast<NvApiEnumCustomDisplay_RS>(query(RS_NVAPI_ID_ENUM_CUSTOM));
    auto revert = reinterpret_cast<NvRevert>(query(RS_NVAPI_ID_REVERT_CUSTOM));
    NvU32_RS displayId = 0;
    if (!getPrimary || !tryMode || !list || !revert ||
        getPrimary(&displayId) != RS_NVAPI_OK || !displayId) {
        return false;
    }

    constexpr NvU32_RS version = sizeof(RS_NV_CUSTOM_DISPLAY) | (1u << 16);
    RS_NV_CUSTOM_DISPLAY compatibleSignal{};
    unsigned bestMatch = 0;
    *trial = {displayId, revert, display, target, {}, false};
    const auto confirmed = std::find_if(g_confirmedNvidiaModes.begin(), g_confirmedNvidiaModes.end(),
        [displayId, target](const ConfirmedNvidiaMode& mode) {
            return mode.displayId == displayId && mode.target == target;
        });
    if (confirmed != g_confirmedNvidiaModes.end()) {
        trial->existing = true;
        return TryNvidiaMode(tryMode, confirmed->mode, trial);
    }
    const auto width = static_cast<unsigned>(target.width);
    const auto height = static_cast<unsigned>(target.height);
    const auto rate = static_cast<unsigned>(target.refresh);
    for (NvU32_RS index = 0; index < 256; ++index) {
        RS_NV_CUSTOM_DISPLAY candidate{};
        candidate.version = version;
        if (list(displayId, index, &candidate) != RS_NVAPI_OK) {
            break;
        }
        if (NvRefresh(candidate.timing) != rate) {
            continue;
        }
        if (candidate.width == width && candidate.height == height) {
            trial->existing = true;
            return TryNvidiaMode(tryMode, candidate, trial);
        }

        // The source size can be smaller than the signal reaching the monitor.
        // Reuse this display's own stored signal without changing its timings.
        if (width > candidate.timing.HVisible || height > candidate.timing.VVisible ||
            !candidate.timing.pclk || candidate.timing.interlaced) {
            continue;
        }
        const unsigned match = 1 +
            (candidate.width == candidate.timing.HVisible &&
             candidate.height == candidate.timing.VVisible) +
            2 * (candidate.width == display.mode.dmPelsWidth &&
                 candidate.height == display.mode.dmPelsHeight &&
                 rate == display.mode.dmDisplayFrequency);
        if (match > bestMatch) {
            compatibleSignal = candidate;
            bestMatch = match;
        }
    }

    if (getTiming) {
        constexpr NvU32_RS kAutomaticTiming = 1;
        constexpr NvU32_RS kA8R8G8B8 = 21;
        NvTimingInput input{
            sizeof(NvTimingInput) | (1u << 16),
            width, height,
            static_cast<float>(target.refresh), 0, kAutomaticTiming
        };
        RS_NV_CUSTOM_DISPLAY mode{};
        mode.version = version;
        mode.width = input.width;
        mode.height = input.height;
        mode.depth = 32;
        mode.colorFormat = kA8R8G8B8;
        mode.srcPartition = {0, 0, 1, 1};
        mode.xRatio = 1;
        mode.yRatio = 1;
        const auto status = getTiming(displayId, &input, &mode.timing);
        Wh_Log(L"NVIDIA automatic timing result: %d", status);
        if (status == RS_NVAPI_OK && TryNvidiaMode(tryMode, mode, trial)) {
            return true;
        }
    }

    if (!bestMatch || !IsModeActive(display, FromDisplayMode(display.mode))) {
        return false;
    }
    compatibleSignal.width = width;
    compatibleSignal.height = height;
    Wh_Log(L"Trying %d x %d with this display's saved %u x %u signal at %u Hz",
           target.width, target.height, static_cast<unsigned>(compatibleSignal.timing.HVisible),
           static_cast<unsigned>(compatibleSignal.timing.VVisible), rate);
    return TryNvidiaMode(tryMode, compatibleSignal, trial);
}

static HICON CreateResolutionSwitchIcon()
{
    static const unsigned char iconImage[] = {
        0x28, 0x00, 0x00, 0x00, 0x20, 0x00, 0x00, 0x00, 0x32, 0x00, 0x00, 0x00, 0x01, 0x00, 0x20, 0x00,
        0x00, 0x00, 0x00, 0x00, 0x80, 0x0C, 0x00, 0x00, 0x13, 0x0B, 0x00, 0x00, 0x13, 0x0B, 0x00, 0x00,
        0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xFF, 0xFF, 0xFF, 0x06, 0xFF, 0xFF, 0xFF, 0x61,
        0xFF, 0xFF, 0xFF, 0xD6, 0xFF, 0xFF, 0xFF, 0xF9, 0xFF, 0xFF, 0xFF, 0xFA, 0xFF, 0xFF, 0xFF, 0xFA,
        0xFF, 0xFF, 0xFF, 0xFA, 0xFF, 0xFF, 0xFF, 0xFA, 0xFF, 0xFF, 0xFF, 0xFA, 0xFF, 0xFF, 0xFF, 0xFA,
        0xFF, 0xFF, 0xFF, 0xFA, 0xFF, 0xFF, 0xFF, 0xFA, 0xFF, 0xFF, 0xFF, 0xFA, 0xFF, 0xFF, 0xFF, 0xFA,
        0xFF, 0xFF, 0xFF, 0xFA, 0xFF, 0xFF, 0xFF, 0xFA, 0xFF, 0xFF, 0xFF, 0xFA, 0xFF, 0xFF, 0xFF, 0xFA,
        0xFF, 0xFF, 0xFF, 0xFA, 0xFF, 0xFF, 0xFF, 0xFA, 0xFF, 0xFF, 0xFF, 0xFA, 0xFF, 0xFF, 0xFF, 0xFA,
        0xFF, 0xFF, 0xFF, 0xFA, 0xFF, 0xFF, 0xFF, 0xFA, 0xFF, 0xFF, 0xFF, 0xFA, 0xFF, 0xFF, 0xFF, 0xFA,
        0xFF, 0xFF, 0xFF, 0xFA, 0xFF, 0xFF, 0xFF, 0xFA, 0xFF, 0xFF, 0xFF, 0xF9, 0xFF, 0xFF, 0xFF, 0xD6,
        0xFF, 0xFF, 0xFF, 0x61, 0xFF, 0xFF, 0xFF, 0x06, 0xFF, 0xFF, 0xFF, 0x5B, 0xFF, 0xFF, 0xFF, 0xEA,
        0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF,
        0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF,
        0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF,
        0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF,
        0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF,
        0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF,
        0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF,
        0xFF, 0xFF, 0xFF, 0xEA, 0xFF, 0xFF, 0xFF, 0x5B, 0xFF, 0xFF, 0xFF, 0xCC, 0xFF, 0xFF, 0xFF, 0xFF,
        0xFF, 0xFF, 0xFF, 0xE3, 0xFF, 0xFF, 0xFF, 0x83, 0xFF, 0xFF, 0xFF, 0x6F, 0xFF, 0xFF, 0xFF, 0x70,
        0xFF, 0xFF, 0xFF, 0x70, 0xFF, 0xFF, 0xFF, 0x70, 0xFF, 0xFF, 0xFF, 0x70, 0xFF, 0xFF, 0xFF, 0x70,
        0xFF, 0xFF, 0xFF, 0x70, 0xFF, 0xFF, 0xFF, 0x70, 0xFF, 0xFF, 0xFF, 0x70, 0xFF, 0xFF, 0xFF, 0x70,
        0xFF, 0xFF, 0xFF, 0x70, 0xFF, 0xFF, 0xFF, 0x70, 0xFF, 0xFF, 0xFF, 0x70, 0xFF, 0xFF, 0xFF, 0x70,
        0xFF, 0xFF, 0xFF, 0x70, 0xFF, 0xFF, 0xFF, 0x70, 0xFF, 0xFF, 0xFF, 0x70, 0xFF, 0xFF, 0xFF, 0x70,
        0xFF, 0xFF, 0xFF, 0x70, 0xFF, 0xFF, 0xFF, 0x70, 0xFF, 0xFF, 0xFF, 0x70, 0xFF, 0xFF, 0xFF, 0x70,
        0xFF, 0xFF, 0xFF, 0x70, 0xFF, 0xFF, 0xFF, 0x6F, 0xFF, 0xFF, 0xFF, 0x83, 0xFF, 0xFF, 0xFF, 0xE3,
        0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xCC, 0xFF, 0xFF, 0xFF, 0xF5, 0xFF, 0xFF, 0xFF, 0xFF,
        0xFF, 0xFF, 0xFF, 0x91, 0xFF, 0xFF, 0xFF, 0x02, 0xFF, 0xFF, 0xFF, 0x00, 0x00, 0x00, 0x00, 0x00,
        0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
        0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
        0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
        0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
        0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
        0x00, 0x00, 0x00, 0x00, 0xFF, 0xFF, 0xFF, 0x00, 0xFF, 0xFF, 0xFF, 0x02, 0xFF, 0xFF, 0xFF, 0x91,
        0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xF5, 0xFF, 0xFF, 0xFF, 0xFA, 0xFF, 0xFF, 0xFF, 0xFF,
        0xFF, 0xFF, 0xFF, 0x7F, 0xFF, 0xFF, 0xFF, 0x00, 0xFF, 0xFF, 0xFF, 0x04, 0xFF, 0xFF, 0xFF, 0x1C,
        0xFF, 0xFF, 0xFF, 0x20, 0xFF, 0xFF, 0xFF, 0x1F, 0xFF, 0xFF, 0xFF, 0x1F, 0xFF, 0xFF, 0xFF, 0x1F,
        0xFF, 0xFF, 0xFF, 0x1F, 0xFF, 0xFF, 0xFF, 0x0B, 0xFF, 0xFF, 0xFF, 0x00, 0x00, 0x00, 0x00, 0x00,
        0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
        0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
        0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
        0x00, 0x00, 0x00, 0x00, 0xFF, 0xFF, 0xFF, 0x00, 0xFF, 0xFF, 0xFF, 0x00, 0xFF, 0xFF, 0xFF, 0x7F,
        0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFA, 0xFF, 0xFF, 0xFF, 0xF9, 0xFF, 0xFF, 0xFF, 0xFF,
        0xFF, 0xFF, 0xFF, 0x7F, 0xFF, 0xFF, 0xFF, 0x00, 0xFF, 0xFF, 0xFF, 0x1B, 0xFF, 0xFF, 0xFF, 0xC6,
        0xFF, 0xFF, 0xFF, 0xE2, 0xFF, 0xFF, 0xFF, 0xE0, 0xFF, 0xFF, 0xFF, 0xE0, 0xFF, 0xFF, 0xFF, 0xE0,
        0xFF, 0xFF, 0xFF, 0xDB, 0xFF, 0xFF, 0xFF, 0x4F, 0xFF, 0xFF, 0xFF, 0x00, 0x00, 0x00, 0x00, 0x00,
        0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
        0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
        0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
        0x00, 0x00, 0x00, 0x00, 0xFF, 0xFF, 0xFF, 0x00, 0xFF, 0xFF, 0xFF, 0x00, 0xFF, 0xFF, 0xFF, 0x80,
        0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xF9, 0xFF, 0xFF, 0xFF, 0xF9, 0xFF, 0xFF, 0xFF, 0xFF,
        0xFF, 0xFF, 0xFF, 0x7F, 0xFF, 0xFF, 0xFF, 0x00, 0xFF, 0xFF, 0xFF, 0x1F, 0xFF, 0xFF, 0xFF, 0xE1,
        0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF,
        0xFF, 0xFF, 0xFF, 0xF8, 0xFF, 0xFF, 0xFF, 0x5B, 0xFF, 0xFF, 0xFF, 0x00, 0x00, 0x00, 0x00, 0x00,
        0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
        0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
        0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
        0x00, 0x00, 0x00, 0x00, 0xFF, 0xFF, 0xFF, 0x00, 0xFF, 0xFF, 0xFF, 0x00, 0xFF, 0xFF, 0xFF, 0x80,
        0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xF9, 0xFF, 0xFF, 0xFF, 0xF9, 0xFF, 0xFF, 0xFF, 0xFF,
        0xFF, 0xFF, 0xFF, 0x7F, 0xFF, 0xFF, 0xFF, 0x00, 0xFF, 0xFF, 0xFF, 0x1F, 0xFF, 0xFF, 0xFF, 0xE0,
        0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xBF, 0xFF, 0xFF, 0xFF, 0x7C, 0xFF, 0xFF, 0xFF, 0x80,
        0xFF, 0xFF, 0xFF, 0x7E, 0xFF, 0xFF, 0xFF, 0x2E, 0xFF, 0xFF, 0xFF, 0x00, 0x00, 0x00, 0x00, 0x00,
        0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
        0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
        0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
        0x00, 0x00, 0x00, 0x00, 0xFF, 0xFF, 0xFF, 0x00, 0xFF, 0xFF, 0xFF, 0x00, 0xFF, 0xFF, 0xFF, 0x80,
        0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xF9, 0xFF, 0xFF, 0xFF, 0xF9, 0xFF, 0xFF, 0xFF, 0xFF,
        0xFF, 0xFF, 0xFF, 0x7F, 0xFF, 0xFF, 0xFF, 0x00, 0xFF, 0xFF, 0xFF, 0x1F, 0xFF, 0xFF, 0xFF, 0xE0,
        0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0x7E, 0xFF, 0xFF, 0xFF, 0x00, 0xFF, 0xFF, 0xFF, 0x00,
        0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
        0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
        0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
        0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
        0x00, 0x00, 0x00, 0x00, 0xFF, 0xFF, 0xFF, 0x00, 0xFF, 0xFF, 0xFF, 0x00, 0xFF, 0xFF, 0xFF, 0x80,
        0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xF9, 0xFF, 0xFF, 0xFF, 0xF9, 0xFF, 0xFF, 0xFF, 0xFF,
        0xFF, 0xFF, 0xFF, 0x7F, 0xFF, 0xFF, 0xFF, 0x00, 0xFF, 0xFF, 0xFF, 0x1F, 0xFF, 0xFF, 0xFF, 0xE0,
        0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0x80, 0xFF, 0xFF, 0xFF, 0x00, 0xFF, 0xFF, 0xFF, 0x00,
        0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
        0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
        0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
        0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
        0x00, 0x00, 0x00, 0x00, 0xFF, 0xFF, 0xFF, 0x00, 0xFF, 0xFF, 0xFF, 0x00, 0xFF, 0xFF, 0xFF, 0x80,
        0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xF9, 0xFF, 0xFF, 0xFF, 0xF9, 0xFF, 0xFF, 0xFF, 0xFF,
        0xFF, 0xFF, 0xFF, 0x7F, 0xFF, 0xFF, 0xFF, 0x00, 0xFF, 0xFF, 0xFF, 0x1F, 0xFF, 0xFF, 0xFF, 0xE0,
        0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0x7F, 0xFF, 0xFF, 0xFF, 0x00, 0xFF, 0xFF, 0xFF, 0x00,
        0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
        0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
        0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
        0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
        0x00, 0x00, 0x00, 0x00, 0xFF, 0xFF, 0xFF, 0x00, 0xFF, 0xFF, 0xFF, 0x00, 0xFF, 0xFF, 0xFF, 0x80,
        0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xF9, 0xFF, 0xFF, 0xFF, 0xF9, 0xFF, 0xFF, 0xFF, 0xFF,
        0xFF, 0xFF, 0xFF, 0x7F, 0xFF, 0xFF, 0xFF, 0x00, 0xFF, 0xFF, 0xFF, 0x0E, 0xFF, 0xFF, 0xFF, 0x65,
        0xFF, 0xFF, 0xFF, 0x75, 0xFF, 0xFF, 0xFF, 0x39, 0xFF, 0xFF, 0xFF, 0x00, 0xFF, 0xFF, 0xFF, 0x00,
        0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
        0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
        0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
        0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
        0x00, 0x00, 0x00, 0x00, 0xFF, 0xFF, 0xFF, 0x00, 0xFF, 0xFF, 0xFF, 0x00, 0xFF, 0xFF, 0xFF, 0x80,
        0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xF9, 0xFF, 0xFF, 0xFF, 0xF9, 0xFF, 0xFF, 0xFF, 0xFF,
        0xFF, 0xFF, 0xFF, 0x7F, 0xFF, 0xFF, 0xFF, 0x00, 0xFF, 0xFF, 0xFF, 0x00, 0x00, 0x00, 0x00, 0x00,
        0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
        0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
        0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
        0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
        0xFF, 0xFF, 0xFF, 0x00, 0xFF, 0xFF, 0xFF, 0x00, 0xFF, 0xFF, 0xFF, 0x10, 0xFF, 0xFF, 0xFF, 0x21,
        0xFF, 0xFF, 0xFF, 0x1C, 0xFF, 0xFF, 0xFF, 0x04, 0xFF, 0xFF, 0xFF, 0x00, 0xFF, 0xFF, 0xFF, 0x80,
        0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xF9, 0xFF, 0xFF, 0xFF, 0xF9, 0xFF, 0xFF, 0xFF, 0xFF,
        0xFF, 0xFF, 0xFF, 0x7F, 0xFF, 0xFF, 0xFF, 0x00, 0xFF, 0xFF, 0xFF, 0x00, 0x00, 0x00, 0x00, 0x00,
        0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
        0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
        0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
        0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
        0xFF, 0xFF, 0xFF, 0x00, 0xFF, 0xFF, 0xFF, 0x00, 0xFF, 0xFF, 0xFF, 0x71, 0xFF, 0xFF, 0xFF, 0xE7,
        0xFF, 0xFF, 0xFF, 0xC6, 0xFF, 0xFF, 0xFF, 0x1B, 0xFF, 0xFF, 0xFF, 0x00, 0xFF, 0xFF, 0xFF, 0x80,
        0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xF9, 0xFF, 0xFF, 0xFF, 0xF9, 0xFF, 0xFF, 0xFF, 0xFF,
        0xFF, 0xFF, 0xFF, 0x7F, 0xFF, 0xFF, 0xFF, 0x00, 0xFF, 0xFF, 0xFF, 0x00, 0x00, 0x00, 0x00, 0x00,
        0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
        0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
        0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
        0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
        0xFF, 0xFF, 0xFF, 0x00, 0xFF, 0xFF, 0xFF, 0x00, 0xFF, 0xFF, 0xFF, 0x80, 0xFF, 0xFF, 0xFF, 0xFF,
        0xFF, 0xFF, 0xFF, 0xE1, 0xFF, 0xFF, 0xFF, 0x1F, 0xFF, 0xFF, 0xFF, 0x00, 0xFF, 0xFF, 0xFF, 0x80,
        0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xF9, 0xFF, 0xFF, 0xFF, 0xF9, 0xFF, 0xFF, 0xFF, 0xFF,
        0xFF, 0xFF, 0xFF, 0x7F, 0xFF, 0xFF, 0xFF, 0x00, 0xFF, 0xFF, 0xFF, 0x00, 0x00, 0x00, 0x00, 0x00,
        0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
        0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
        0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
        0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
        0xFF, 0xFF, 0xFF, 0x00, 0xFF, 0xFF, 0xFF, 0x00, 0xFF, 0xFF, 0xFF, 0x7F, 0xFF, 0xFF, 0xFF, 0xFF,
        0xFF, 0xFF, 0xFF, 0xE0, 0xFF, 0xFF, 0xFF, 0x1F, 0xFF, 0xFF, 0xFF, 0x00, 0xFF, 0xFF, 0xFF, 0x80,
        0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xF9, 0xFF, 0xFF, 0xFF, 0xF9, 0xFF, 0xFF, 0xFF, 0xFF,
        0xFF, 0xFF, 0xFF, 0x7F, 0xFF, 0xFF, 0xFF, 0x00, 0xFF, 0xFF, 0xFF, 0x00, 0x00, 0x00, 0x00, 0x00,
        0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
        0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
        0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
        0x00, 0x00, 0x00, 0x00, 0xFF, 0xFF, 0xFF, 0x00, 0xFF, 0xFF, 0xFF, 0x11, 0xFF, 0xFF, 0xFF, 0x2C,
        0xFF, 0xFF, 0xFF, 0x2B, 0xFF, 0xFF, 0xFF, 0x26, 0xFF, 0xFF, 0xFF, 0x94, 0xFF, 0xFF, 0xFF, 0xFF,
        0xFF, 0xFF, 0xFF, 0xE0, 0xFF, 0xFF, 0xFF, 0x1F, 0xFF, 0xFF, 0xFF, 0x00, 0xFF, 0xFF, 0xFF, 0x80,
        0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xF9, 0xFF, 0xFF, 0xFF, 0xF9, 0xFF, 0xFF, 0xFF, 0xFF,
        0xFF, 0xFF, 0xFF, 0x7F, 0xFF, 0xFF, 0xFF, 0x00, 0xFF, 0xFF, 0xFF, 0x00, 0x00, 0x00, 0x00, 0x00,
        0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
        0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
        0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
        0x00, 0x00, 0x00, 0x00, 0xFF, 0xFF, 0xFF, 0x00, 0xFF, 0xFF, 0xFF, 0x5C, 0xFF, 0xFF, 0xFF, 0xE5,
        0xFF, 0xFF, 0xFF, 0xE9, 0xFF, 0xFF, 0xFF, 0xE8, 0xFF, 0xFF, 0xFF, 0xF4, 0xFF, 0xFF, 0xFF, 0xFF,
        0xFF, 0xFF, 0xFF, 0xE0, 0xFF, 0xFF, 0xFF, 0x1F, 0xFF, 0xFF, 0xFF, 0x00, 0xFF, 0xFF, 0xFF, 0x80,
        0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xF9, 0xFF, 0xFF, 0xFF, 0xF9, 0xFF, 0xFF, 0xFF, 0xFF,
        0xFF, 0xFF, 0xFF, 0x7F, 0xFF, 0xFF, 0xFF, 0x00, 0xFF, 0xFF, 0xFF, 0x00, 0x00, 0x00, 0x00, 0x00,
        0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
        0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
        0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
        0x00, 0x00, 0x00, 0x00, 0xFF, 0xFF, 0xFF, 0x00, 0xFF, 0xFF, 0xFF, 0x66, 0xFF, 0xFF, 0xFF, 0xFB,
        0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF,
        0xFF, 0xFF, 0xFF, 0xE0, 0xFF, 0xFF, 0xFF, 0x1F, 0xFF, 0xFF, 0xFF, 0x00, 0xFF, 0xFF, 0xFF, 0x80,
        0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xF9, 0xFF, 0xFF, 0xFF, 0xF9, 0xFF, 0xFF, 0xFF, 0xFF,
        0xFF, 0xFF, 0xFF, 0x7F, 0xFF, 0xFF, 0xFF, 0x00, 0xFF, 0xFF, 0xFF, 0x00, 0x00, 0x00, 0x00, 0x00,
        0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
        0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
        0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
        0x00, 0x00, 0x00, 0x00, 0xFF, 0xFF, 0xFF, 0x00, 0xFF, 0xFF, 0xFF, 0x2E, 0xFF, 0xFF, 0xFF, 0x73,
        0xFF, 0xFF, 0xFF, 0x70, 0xFF, 0xFF, 0xFF, 0x70, 0xFF, 0xFF, 0xFF, 0x70, 0xFF, 0xFF, 0xFF, 0x72,
        0xFF, 0xFF, 0xFF, 0x65, 0xFF, 0xFF, 0xFF, 0x0E, 0xFF, 0xFF, 0xFF, 0x00, 0xFF, 0xFF, 0xFF, 0x7F,
        0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xF9, 0xFF, 0xFF, 0xFF, 0xF9, 0xFF, 0xFF, 0xFF, 0xFF,
        0xFF, 0xFF, 0xFF, 0x82, 0xFF, 0xFF, 0xFF, 0x00, 0xFF, 0xFF, 0xFF, 0x00, 0x00, 0x00, 0x00, 0x00,
        0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
        0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
        0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
        0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
        0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
        0x00, 0x00, 0x00, 0x00, 0xFF, 0xFF, 0xFF, 0x00, 0xFF, 0xFF, 0xFF, 0x00, 0xFF, 0xFF, 0xFF, 0x82,
        0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xF9, 0xFF, 0xFF, 0xFF, 0xE5, 0xFF, 0xFF, 0xFF, 0xFF,
        0xFF, 0xFF, 0xFF, 0xBE, 0xFF, 0xFF, 0xFF, 0x2F, 0xFF, 0xFF, 0xFF, 0x1D, 0xFF, 0xFF, 0xFF, 0x1F,
        0xFF, 0xFF, 0xFF, 0x1F, 0xFF, 0xFF, 0xFF, 0x1F, 0xFF, 0xFF, 0xFF, 0x1F, 0xFF, 0xFF, 0xFF, 0x1F,
        0xFF, 0xFF, 0xFF, 0x1F, 0xFF, 0xFF, 0xFF, 0x1F, 0xFF, 0xFF, 0xFF, 0x1F, 0xFF, 0xFF, 0xFF, 0x1F,
        0xFF, 0xFF, 0xFF, 0x1F, 0xFF, 0xFF, 0xFF, 0x1F, 0xFF, 0xFF, 0xFF, 0x1F, 0xFF, 0xFF, 0xFF, 0x1F,
        0xFF, 0xFF, 0xFF, 0x1F, 0xFF, 0xFF, 0xFF, 0x1F, 0xFF, 0xFF, 0xFF, 0x1F, 0xFF, 0xFF, 0xFF, 0x1F,
        0xFF, 0xFF, 0xFF, 0x1F, 0xFF, 0xFF, 0xFF, 0x1F, 0xFF, 0xFF, 0xFF, 0x1F, 0xFF, 0xFF, 0xFF, 0x1F,
        0xFF, 0xFF, 0xFF, 0x1F, 0xFF, 0xFF, 0xFF, 0x1D, 0xFF, 0xFF, 0xFF, 0x2F, 0xFF, 0xFF, 0xFF, 0xBE,
        0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xE5, 0xFF, 0xFF, 0xFF, 0x94, 0xFF, 0xFF, 0xFF, 0xFC,
        0xFF, 0xFF, 0xFF, 0xFD, 0xFF, 0xFF, 0xFF, 0xE7, 0xFF, 0xFF, 0xFF, 0xDF, 0xFF, 0xFF, 0xFF, 0xE0,
        0xFF, 0xFF, 0xFF, 0xE0, 0xFF, 0xFF, 0xFF, 0xE0, 0xFF, 0xFF, 0xFF, 0xE0, 0xFF, 0xFF, 0xFF, 0xE0,
        0xFF, 0xFF, 0xFF, 0xE0, 0xFF, 0xFF, 0xFF, 0xE0, 0xFF, 0xFF, 0xFF, 0xE0, 0xFF, 0xFF, 0xFF, 0xE0,
        0xFF, 0xFF, 0xFF, 0xE0, 0xFF, 0xFF, 0xFF, 0xE0, 0xFF, 0xFF, 0xFF, 0xE0, 0xFF, 0xFF, 0xFF, 0xE0,
        0xFF, 0xFF, 0xFF, 0xE0, 0xFF, 0xFF, 0xFF, 0xE0, 0xFF, 0xFF, 0xFF, 0xE0, 0xFF, 0xFF, 0xFF, 0xE0,
        0xFF, 0xFF, 0xFF, 0xE0, 0xFF, 0xFF, 0xFF, 0xE0, 0xFF, 0xFF, 0xFF, 0xE0, 0xFF, 0xFF, 0xFF, 0xE0,
        0xFF, 0xFF, 0xFF, 0xE0, 0xFF, 0xFF, 0xFF, 0xDF, 0xFF, 0xFF, 0xFF, 0xE7, 0xFF, 0xFF, 0xFF, 0xFD,
        0xFF, 0xFF, 0xFF, 0xFC, 0xFF, 0xFF, 0xFF, 0x94, 0xFF, 0xFF, 0xFF, 0x1E, 0xFF, 0xFF, 0xFF, 0xA3,
        0xFF, 0xFF, 0xFF, 0xF3, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF,
        0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF,
        0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF,
        0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF,
        0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF,
        0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF,
        0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xF3,
        0xFF, 0xFF, 0xFF, 0xA3, 0xFF, 0xFF, 0xFF, 0x1E, 0xFF, 0xFF, 0xFF, 0x00, 0xFF, 0xFF, 0xFF, 0x10,
        0xFF, 0xFF, 0xFF, 0x5A, 0xFF, 0xFF, 0xFF, 0x87, 0xFF, 0xFF, 0xFF, 0x8A, 0xFF, 0xFF, 0xFF, 0x89,
        0xFF, 0xFF, 0xFF, 0x89, 0xFF, 0xFF, 0xFF, 0x89, 0xFF, 0xFF, 0xFF, 0x89, 0xFF, 0xFF, 0xFF, 0x89,
        0xFF, 0xFF, 0xFF, 0x89, 0xFF, 0xFF, 0xFF, 0x89, 0xFF, 0xFF, 0xFF, 0x89, 0xFF, 0xFF, 0xFF, 0x89,
        0xFF, 0xFF, 0xFF, 0x89, 0xFF, 0xFF, 0xFF, 0x89, 0xFF, 0xFF, 0xFF, 0x89, 0xFF, 0xFF, 0xFF, 0x89,
        0xFF, 0xFF, 0xFF, 0x89, 0xFF, 0xFF, 0xFF, 0x89, 0xFF, 0xFF, 0xFF, 0x89, 0xFF, 0xFF, 0xFF, 0x89,
        0xFF, 0xFF, 0xFF, 0x89, 0xFF, 0xFF, 0xFF, 0x89, 0xFF, 0xFF, 0xFF, 0x89, 0xFF, 0xFF, 0xFF, 0x89,
        0xFF, 0xFF, 0xFF, 0x89, 0xFF, 0xFF, 0xFF, 0x8A, 0xFF, 0xFF, 0xFF, 0x87, 0xFF, 0xFF, 0xFF, 0x5A,
        0xFF, 0xFF, 0xFF, 0x10, 0xFF, 0xFF, 0xFF, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
        0x00, 0x00, 0x00, 0x00, 0x0F, 0xFF, 0xFF, 0xF0, 0x10, 0x0F, 0xFF, 0xF8, 0x10, 0x0F, 0xFF, 0xF8,
        0x10, 0x0F, 0xFF, 0xF8, 0x10, 0x0F, 0xFF, 0xF8, 0x10, 0xFF, 0xFF, 0xF8, 0x10, 0xFF, 0xFF, 0xF8,
        0x10, 0xFF, 0xFF, 0xF8, 0x10, 0xFF, 0xFF, 0xF8, 0x1F, 0xFF, 0xFF, 0x08, 0x1F, 0xFF, 0xFF, 0x08,
        0x1F, 0xFF, 0xFF, 0x08, 0x1F, 0xFF, 0xFF, 0x08, 0x1F, 0xFF, 0xF0, 0x08, 0x1F, 0xFF, 0xF0, 0x08,
        0x1F, 0xFF, 0xF0, 0x08, 0x1F, 0xFF, 0xF0, 0x08, 0x1F, 0xFF, 0xFF, 0xF8, 0x00, 0x00, 0x00, 0x00,
        0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x80, 0x00, 0x00, 0x01
    };

    HICON icon = CreateIconFromResourceEx(
        const_cast<PBYTE>(iconImage),
        sizeof(iconImage),
        TRUE,
        0x00030000,
        32,
        25,
        LR_DEFAULTCOLOR
    );

    if (!icon)
        return LoadIconW(nullptr, IDI_APPLICATION);

    return icon;
}

static constexpr WCHAR kSettingsClass[] = L"ResolutionSwapSettings";
static constexpr WCHAR kConfirmClass[] = L"ResolutionSwapConfirmMode";
static constexpr DWORD kWindowStyle = WS_OVERLAPPED | WS_CAPTION | WS_SYSMENU | WS_CLIPCHILDREN;
static constexpr DWORD kWindowExStyle = WS_EX_DLGMODALFRAME | WS_EX_CONTROLPARENT;
static constexpr int kSettingsWidth = 370;
static constexpr int kColumnX[] = {105, 189, 273};
static constexpr int kColumnWidth = 74;
static constexpr int kRowsTop = 64;
static constexpr int kFooterHeight = 49;
static constexpr int kErrorHeight = 23;
static constexpr int kInputHeight = 17;
static constexpr int kRowLabelBase = 2100;
static constexpr int kFieldBase = 2200;
static constexpr int kCurrent = 2300;
static constexpr int kFeedback = 2301;
static constexpr int kAdd = 2302;
static constexpr int kRemove = 2303;
static constexpr int kKeep = 2304;
static constexpr int kRevert = 2305;

struct Palette {
    COLORREF background, surface, footer, field, button, text, muted, line, accent, accentText, warning;
};
static Palette g_palette;

struct SettingsWindow {
    HWND hwnd;
    HWND current;
    HWND headers[4];
    HWND rowLabels[MAX_PRESETS];
    HWND edits[MAX_PRESETS][3];
    HWND feedback;
    HWND add;
    HWND remove;
    HWND cancel;
    HWND save;
    HFONT font;
    HFONT statusFont;
    HBRUSH background;
    HBRUSH surface;
    HBRUSH field;
    HBRUSH footer;
    int count;
    int rowHeight;
    UINT dpi;
    bool hasError;
    bool editingProgrammatically;
    bool restorable[MAX_PRESETS];
    bool automaticRate[MAX_PRESETS];
    DisplayProfiles profiles;
};
[[clang::no_destroy]] static SettingsWindow g_settings{};

struct ConfirmationWindow {
    HWND hwnd;
    HWND countdown;
    HFONT font;
    ULONGLONG deadline;
    NvidiaTrial trial;
};
static ConfirmationWindow g_confirmation{};

static void RefreshTrayIcon(HWND hwnd);
static void NotifyTray(HWND hwnd, LPCWSTR message);
static void FinishTrial(HWND tray, bool keep);

static int Scale(int dip, UINT dpi)
{
    return MulDiv(dip, dpi, USER_DEFAULT_SCREEN_DPI);
}

static HFONT UiFont(UINT dpi, int height, int weight)
{
    return CreateFontW(-Scale(height, dpi), 0, 0, 0, weight, FALSE, FALSE, FALSE,
                       DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
                       CLEARTYPE_QUALITY, DEFAULT_PITCH, L"Segoe UI");
}

static HWND Child(HWND parent, LPCWSTR type, LPCWSTR title, DWORD style, int id,
                  DWORD exStyle = 0)
{
    return CreateWindowExW(exStyle, type, title, WS_CHILD | style, 0, 0, 0, 0, parent,
                           reinterpret_cast<HMENU>(static_cast<INT_PTR>(id)), g_hInstance, nullptr);
}

static void Place(HWND hwnd, int x, int y, int width, int height, UINT dpi)
{
    MoveWindow(hwnd, Scale(x, dpi), Scale(y, dpi), Scale(width, dpi), Scale(height, dpi), TRUE);
}

static RECT WorkArea(HWND hwnd)
{
    MONITORINFO monitor{sizeof(monitor)};
    GetMonitorInfoW(MonitorFromWindow(hwnd, MONITOR_DEFAULTTOPRIMARY), &monitor);
    return monitor.rcWork;
}

static void SizeWindow(HWND hwnd, int clientWidth, int clientHeight, UINT dpi, bool center)
{
    RECT size{0, 0, Scale(clientWidth, dpi), Scale(clientHeight, dpi)};
    AdjustWindowRectExForDpi(&size, kWindowStyle, FALSE, kWindowExStyle, dpi);
    const RECT work = WorkArea(hwnd);
    const int width = size.right - size.left;
    const int height = size.bottom - size.top;
    RECT current{};
    GetWindowRect(hwnd, &current);
    int x = center ? (work.left + work.right - width) / 2 : current.left;
    int y = center ? (work.top + work.bottom - height) / 2 : current.top;
    x = std::clamp(x, static_cast<int>(work.left),
                   std::max(static_cast<int>(work.left), static_cast<int>(work.right) - width));
    y = std::clamp(y, static_cast<int>(work.top),
                   std::max(static_cast<int>(work.top), static_cast<int>(work.bottom) - height));
    SetWindowPos(hwnd, nullptr, x, y, width, height, SWP_NOZORDER | SWP_NOACTIVATE);
}

static void UpdateSettingsAppearance()
{
    auto& s = g_settings;
    HIGHCONTRASTW contrast{sizeof(contrast)};
    SystemParametersInfoW(SPI_GETHIGHCONTRAST, sizeof(contrast), &contrast, 0);
    const bool highContrast = (contrast.dwFlags & HCF_HIGHCONTRASTON) != 0;
    BOOL dark = !highContrast;
    const COLORREF defaultColor = DWMWA_COLOR_DEFAULT;
    if (highContrast) {
        g_palette = {
            GetSysColor(COLOR_WINDOW), GetSysColor(COLOR_WINDOW), GetSysColor(COLOR_WINDOW),
            GetSysColor(COLOR_WINDOW), GetSysColor(COLOR_BTNFACE),
            GetSysColor(COLOR_WINDOWTEXT), GetSysColor(COLOR_WINDOWTEXT), GetSysColor(COLOR_WINDOWTEXT),
            GetSysColor(COLOR_HIGHLIGHT), GetSysColor(COLOR_HIGHLIGHTTEXT), GetSysColor(COLOR_WINDOWTEXT)
        };
    } else {
        g_palette = {RGB(32, 32, 32), RGB(43, 43, 43), RGB(27, 27, 27),
                     RGB(36, 36, 36), RGB(49, 49, 49), RGB(250, 250, 250),
                     RGB(187, 187, 187), RGB(85, 85, 85), RGB(96, 205, 255),
                     RGB(8, 24, 33), RGB(255, 176, 153)};
    }
    const auto corners = highContrast ? DWMWCP_DEFAULT : DWMWCP_ROUND;
    const COLORREF caption = highContrast ? defaultColor : g_palette.background;
    const COLORREF captionText = highContrast ? defaultColor : g_palette.text;
    DwmSetWindowAttribute(s.hwnd, DWMWA_USE_IMMERSIVE_DARK_MODE, &dark, sizeof(dark));
    DwmSetWindowAttribute(s.hwnd, DWMWA_WINDOW_CORNER_PREFERENCE, &corners, sizeof(corners));
    DwmSetWindowAttribute(s.hwnd, DWMWA_CAPTION_COLOR, &caption, sizeof(caption));
    DwmSetWindowAttribute(s.hwnd, DWMWA_TEXT_COLOR, &captionText, sizeof(captionText));
    DeleteObject(s.background);
    DeleteObject(s.surface);
    DeleteObject(s.field);
    DeleteObject(s.footer);
    s.background = CreateSolidBrush(g_palette.background);
    s.surface = CreateSolidBrush(g_palette.surface);
    s.field = CreateSolidBrush(g_palette.field);
    s.footer = CreateSolidBrush(g_palette.footer);
    RedrawWindow(s.hwnd, nullptr, nullptr, RDW_INVALIDATE | RDW_ERASE | RDW_ALLCHILDREN);
}

static BOOL CALLBACK SetControlFont(HWND hwnd, LPARAM font)
{
    SendMessageW(hwnd, WM_SETFONT, font, TRUE);
    return TRUE;
}

static void UpdateSettingsFonts()
{
    auto& s = g_settings;
    HFONT previous = s.font;
    HFONT previousStatus = s.statusFont;
    s.font = UiFont(s.dpi, 13, FW_NORMAL);
    s.statusFont = UiFont(s.dpi, 14, FW_SEMIBOLD);
    EnumChildWindows(s.hwnd, SetControlFont, reinterpret_cast<LPARAM>(s.font));
    SendMessageW(s.current, WM_SETFONT, reinterpret_cast<WPARAM>(s.statusFont), TRUE);
    DeleteObject(previous);
    DeleteObject(previousStatus);
}

static void ShowCurrentMode()
{
    if (!g_settings.hwnd) {
        return;
    }
    Preset mode = CurrentPreset();
    WCHAR text[112] = L"Current · Display unavailable";
    if (mode.width) {
        swprintf(text, ARRAYSIZE(text), L"Current · %d × %d at %d Hz",
                 mode.width, mode.height, mode.refresh);
    }
    SetWindowTextW(g_settings.current, text);
}

static void LayoutSettings(bool center)
{
    auto& s = g_settings;
    const UINT dpi = s.dpi;
    const RECT work = WorkArea(s.hwnd);
    const int workHeight = MulDiv(work.bottom - work.top, USER_DEFAULT_SCREEN_DPI, dpi);
    const int errorHeight = s.hasError ? kErrorHeight : 0;
    s.rowHeight = std::clamp((workHeight - kRowsTop - kFooterHeight - errorHeight - 36) / s.count,
                             22, 29);
    const int rowsEnd = kRowsTop + s.count * s.rowHeight;
    const int footer = rowsEnd + errorHeight;

    Place(s.current, 16, 9, 338, 23, dpi);
    Place(s.headers[0], 23, 40, 77, 20, dpi);
    for (int field = 0; field < 3; ++field) {
        Place(s.headers[field + 1], kColumnX[field], 40, kColumnWidth, 20, dpi);
    }
    for (int row = 0; row < MAX_PRESETS; ++row) {
        const int y = kRowsTop + row * s.rowHeight;
        Place(s.rowLabels[row], 23, y + (s.rowHeight - 20) / 2, 77, 20, dpi);
        ShowWindow(s.rowLabels[row], row < s.count ? SW_SHOWNA : SW_HIDE);
        for (int field = 0; field < 3; ++field) {
            Place(s.edits[row][field], kColumnX[field] + 4, y + (s.rowHeight - kInputHeight) / 2,
                  kColumnWidth - 8, kInputHeight, dpi);
            ShowWindow(s.edits[row][field], row < s.count ? SW_SHOWNA : SW_HIDE);
        }
    }
    Place(s.feedback, 16, rowsEnd + 7, 338, 20, dpi);
    ShowWindow(s.feedback, s.hasError ? SW_SHOWNA : SW_HIDE);
    Place(s.add, 14, footer + 13, 78, 27, dpi);
    Place(s.remove, 98, footer + 13, 88, 27, dpi);
    Place(s.cancel, 212, footer + 13, 68, 27, dpi);
    Place(s.save, 286, footer + 13, 70, 27, dpi);
    EnableWindow(s.add, s.count < MAX_PRESETS);
    EnableWindow(s.remove, s.count > 1);
    SizeWindow(s.hwnd, kSettingsWidth, footer + kFooterHeight, dpi, center);
    InvalidateRect(s.hwnd, nullptr, TRUE);
}

static void SettingsFeedback(LPCWSTR message = nullptr)
{
    const bool needsLayout = g_settings.hasError != (message != nullptr);
    g_settings.hasError = message != nullptr;
    SetWindowTextW(g_settings.feedback, message ? message : L"");
    if (needsLayout) {
        LayoutSettings(false);
    }
}

static bool ReadField(HWND field, int* value)
{
    WCHAR text[5]{};
    if (GetWindowTextLengthW(field) > 4 || !GetWindowTextW(field, text, ARRAYSIZE(text))) {
        return false;
    }
    int result = 0;
    for (const WCHAR* digit = text; *digit; ++digit) {
        if (*digit < L'0' || *digit > L'9') {
            return false;
        }
        result = result * 10 + (*digit - L'0');
    }
    if (!result) {
        return false;
    }
    *value = result;
    return true;
}

static void WriteField(HWND field, int value)
{
    WCHAR text[8];
    swprintf(text, ARRAYSIZE(text), L"%d", value);
    SetWindowTextW(field, text);
}

static void UpdatePresetRate(int row)
{
    auto& s = g_settings;
    if (!s.automaticRate[row]) {
        return;
    }
    Resolution size{};
    if (!ReadField(s.edits[row][0], &size.width) || !ReadField(s.edits[row][1], &size.height)) {
        return;
    }
    const int refresh = HighestRefresh(s.profiles, size);
    if (refresh) {
        s.editingProgrammatically = true;
        WriteField(s.edits[row][2], refresh);
        s.editingProgrammatically = false;
    }
}

static void InsertPresetChoice(HMENU menu, UINT id, WCHAR* title)
{
    MENUITEMINFOW item{sizeof(item)};
    item.fMask = MIIM_FTYPE | MIIM_ID | MIIM_STRING | MIIM_DATA;
    item.fType = MFT_OWNERDRAW;
    item.wID = id;
    item.dwTypeData = title;
    item.dwItemData = reinterpret_cast<ULONG_PTR>(title);
    InsertMenuItemW(menu, GetMenuItemCount(menu), TRUE, &item);
}

static void AddPresetFromMenu()
{
    auto& s = g_settings;
    s.profiles = ReadDisplayProfiles();
    auto suggestions = SuggestedPresets(s.profiles);
    const Preset custom = suggestions.empty() ? Preset{} : suggestions.front();
    std::erase_if(suggestions, [&](Preset suggestion) {
        for (int row = 0; row < s.count; ++row) {
            Preset draft{};
            if (ReadField(s.edits[row][0], &draft.width) && ReadField(s.edits[row][1], &draft.height) &&
                ReadField(s.edits[row][2], &draft.refresh) && draft == suggestion) {
                return true;
            }
        }
        return false;
    });
    constexpr UINT kRestore = 100;
    constexpr UINT kCustom = 101;
    const int row = s.count;
    HMENU menu = CreatePopupMenu();
    if (!menu) {
        return;
    }
    MENUINFO appearance{sizeof(appearance)};
    appearance.fMask = MIM_BACKGROUND;
    appearance.hbrBack = s.surface;
    SetMenuInfo(menu, &appearance);
    WCHAR restoreTitle[] = L"Restore previous preset";
    WCHAR customTitle[] = L"Custom preset…";
    std::vector<std::array<WCHAR, 85>> titles(suggestions.size());
    for (size_t i = 0; i < suggestions.size(); ++i) {
        const auto mode = suggestions[i];
        swprintf(titles[i].data(), titles[i].size(), L"%d × %d · %d Hz%ls", mode.width, mode.height,
                 mode.refresh, ResolutionOf(mode) == s.profiles.native ? L" (native)" : L"");
        InsertPresetChoice(menu, static_cast<UINT>(i + 1), titles[i].data());
    }
    if (s.restorable[row] && !suggestions.empty()) {
        AppendMenuW(menu, MF_SEPARATOR, 0, nullptr);
    }
    if (s.restorable[row]) {
        InsertPresetChoice(menu, kRestore, restoreTitle);
    }
    if (ValidPreset(custom)) {
        InsertPresetChoice(menu, kCustom, customTitle);
    }
    if (!GetMenuItemCount(menu)) {
        DestroyMenu(menu);
        SettingsFeedback(L"Display modes unavailable. Reconnect the display and try again.");
        return;
    }
    RECT button{};
    GetWindowRect(s.add, &button);
    const HWND editor = s.hwnd;
    TPMPARAMS popup{sizeof(popup), button};
    const UINT choice = TrackPopupMenuEx(menu, TPM_RETURNCMD | TPM_NONOTIFY | TPM_LEFTBUTTON,
                                         button.left, button.bottom, editor, &popup);
    DestroyMenu(menu);
    if (!choice || s.hwnd != editor) {
        return;
    }
    if (choice != kRestore) {
        const Preset mode = choice == kCustom ? custom : suggestions[choice - 1];
        s.editingProgrammatically = true;
        WriteField(s.edits[row][0], mode.width);
        WriteField(s.edits[row][1], mode.height);
        WriteField(s.edits[row][2], mode.refresh);
        s.editingProgrammatically = false;
        s.automaticRate[row] = true;
    }
    s.restorable[row] = true;
    ++s.count;
    if (s.hasError) {
        SettingsFeedback();
    } else {
        LayoutSettings(false);
    }
    SetFocus(s.edits[row][0]);
    SendMessageW(s.edits[row][0], EM_SETSEL, 0, -1);
}

static void SaveFromWindow()
{
    auto& s = g_settings;
    if (std::any_of(s.automaticRate, s.automaticRate + s.count, [](bool enabled) { return enabled; })) {
        s.profiles = ReadDisplayProfiles();
    }
    PresetList updated = g_presets;
    updated.count = s.count;
    for (int row = 0; row < s.count; ++row) {
        UpdatePresetRate(row);
        Preset& mode = updated.modes[row];
        int* values[] = {&mode.width, &mode.height, &mode.refresh};
        LPCWSTR fields[] = {L"width", L"height", L"refresh rate"};
        for (int field = 0; field < 3; ++field) {
            HWND input = s.edits[row][field];
            if (!ReadField(input, values[field])) {
                WCHAR message[100];
                swprintf(message, ARRAYSIZE(message),
                         L"Enter a %ls from 1 to 9999 for preset %d.", fields[field], row + 1);
                SettingsFeedback(message);
                SetFocus(input);
                SendMessageW(input, EM_SETSEL, 0, -1);
                return;
            }
        }
    }
    if (!Wh_SetBinaryValue(kPresetStorage, &updated, sizeof(updated))) {
        SettingsFeedback(L"Could not save presets. Your edits are still here.");
        return;
    }
    g_presets = updated;
    RefreshTrayIcon(TrayWindow());
    DestroyWindow(s.hwnd);
}

static void PaintRounded(HDC dc, const RECT& bounds, HBRUSH fill, COLORREF edge, int diameter)
{
    HPEN pen = CreatePen(PS_SOLID, 1, edge);
    auto oldBrush = SelectObject(dc, fill);
    auto oldPen = SelectObject(dc, pen);
    RoundRect(dc, bounds.left, bounds.top, bounds.right, bounds.bottom, diameter, diameter);
    SelectObject(dc, oldBrush);
    SelectObject(dc, oldPen);
    DeleteObject(pen);
}

static void PaintSettingsBackground(HDC dc)
{
    const auto& s = g_settings;
    RECT client{};
    GetClientRect(s.hwnd, &client);
    FillRect(dc, &client, s.background);
    RECT panel{Scale(14, s.dpi), Scale(36, s.dpi), client.right - Scale(14, s.dpi),
               Scale(kRowsTop + s.count * s.rowHeight + 3, s.dpi)};
    PaintRounded(dc, panel, s.surface, g_palette.surface, Scale(8, s.dpi));

    const HWND focus = GetFocus();
    const int inputPadding = Scale(std::min(3, (s.rowHeight - kInputHeight - 1) / 2), s.dpi);
    for (int row = 0; row < s.count; ++row) {
        for (HWND input : s.edits[row]) {
            RECT field{};
            GetWindowRect(input, &field);
            MapWindowPoints(nullptr, s.hwnd, reinterpret_cast<POINT*>(&field), 2);
            InflateRect(&field, Scale(4, s.dpi), inputPadding);
            PaintRounded(dc, field, s.field, input == focus ? g_palette.accent : g_palette.line,
                         Scale(5, s.dpi));
        }
    }

    RECT footer = client;
    footer.top = client.bottom - Scale(kFooterHeight - 6, s.dpi);
    FillRect(dc, &footer, s.footer);
    footer.bottom = footer.top + 1;
    HBRUSH line = CreateSolidBrush(g_palette.surface);
    FillRect(dc, &footer, line);
    DeleteObject(line);
}

static void DrawSettingsButton(const DRAWITEMSTRUCT& item)
{
    const bool primary = item.CtlID == IDOK;
    const bool disabled = (item.itemState & ODS_DISABLED) != 0;
    const bool pressed = (item.itemState & ODS_SELECTED) != 0;
    const bool focused = (item.itemState & ODS_FOCUS) != 0;
    const COLORREF fill = primary ? g_palette.accent : (pressed ? g_palette.field : g_palette.button);
    const COLORREF edge = focused || pressed ? g_palette.accent : g_palette.line;
    FillRect(item.hDC, &item.rcItem, g_settings.footer);
    HBRUSH brush = CreateSolidBrush(fill);
    RECT bounds = item.rcItem;
    PaintRounded(item.hDC, bounds, brush, primary ? fill : edge, Scale(7, g_settings.dpi));
    DeleteObject(brush);

    SetBkMode(item.hDC, TRANSPARENT);
    SetTextColor(item.hDC, primary ? g_palette.accentText
                                  : (disabled ? g_palette.muted : g_palette.text));
    WCHAR text[32]{};
    GetWindowTextW(item.hwndItem, text, ARRAYSIZE(text));
    if (pressed) {
        OffsetRect(&bounds, 0, 1);
    }
    DrawTextW(item.hDC, text, -1, &bounds, DT_CENTER | DT_VCENTER | DT_SINGLELINE);
    if (focused) {
        InflateRect(&bounds, -3, -3);
        DrawFocusRect(item.hDC, &bounds);
    }
}

static void DrawPresetMenuItem(const DRAWITEMSTRUCT& item)
{
    const bool selected = (item.itemState & ODS_SELECTED) != 0;
    RECT bounds = item.rcItem;
    HBRUSH fill = CreateSolidBrush(selected ? g_palette.accent : g_palette.surface);
    FillRect(item.hDC, &bounds, fill);
    DeleteObject(fill);
    bounds.left += Scale(12, g_settings.dpi);
    auto oldFont = SelectObject(item.hDC, g_settings.font);
    SetBkMode(item.hDC, TRANSPARENT);
    SetTextColor(item.hDC, selected ? g_palette.accentText : g_palette.text);
    DrawTextW(item.hDC, reinterpret_cast<LPCWSTR>(item.itemData), -1, &bounds,
              DT_SINGLELINE | DT_VCENTER | DT_NOPREFIX);
    SelectObject(item.hDC, oldFont);
}

static LRESULT CALLBACK SettingsWndProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam)
{
    auto& s = g_settings;
    switch (msg) {
    case WM_CREATE: {
        s.hwnd = hwnd;
        s.count = g_presets.count;
        s.dpi = GetDpiForWindow(hwnd);
        const DWORD label = WS_VISIBLE | SS_CENTERIMAGE | SS_NOPREFIX;
        s.current = Child(hwnd, L"STATIC", L"", label, kCurrent);
        LPCWSTR headers[] = {L"Preset", L"Width (px)", L"Height (px)", L"Rate (Hz)"};
        for (int i = 0; i < 4; ++i) {
            s.headers[i] = Child(hwnd, L"STATIC", headers[i], label | (i ? SS_CENTER : SS_LEFT), 0);
        }
        for (int row = 0; row < MAX_PRESETS; ++row) {
            WCHAR name[20];
            swprintf(name, ARRAYSIZE(name), L"Preset %d", row + 1);
            s.rowLabels[row] = Child(hwnd, L"STATIC", name, SS_CENTERIMAGE, kRowLabelBase + row);
            const Preset mode = g_presets.modes[row];
            s.restorable[row] = ValidPreset(mode);
            const int values[] = {mode.width, mode.height, mode.refresh};
            for (int field = 0; field < 3; ++field) {
                WCHAR value[8]{};
                if (s.restorable[row]) {
                    swprintf(value, ARRAYSIZE(value), L"%d", values[field]);
                }
                s.edits[row][field] = Child(hwnd, L"EDIT", value,
                    WS_TABSTOP | ES_NUMBER | ES_CENTER | ES_AUTOHSCROLL,
                    kFieldBase + row * 3 + field);
                SendMessageW(s.edits[row][field], EM_SETLIMITTEXT, 4, 0);
            }
        }
        s.feedback = Child(hwnd, L"STATIC", L"", SS_CENTERIMAGE | SS_NOPREFIX, kFeedback);
        const DWORD button = WS_VISIBLE | WS_TABSTOP | BS_OWNERDRAW;
        s.add = Child(hwnd, L"BUTTON", L"Add preset…", button, kAdd);
        s.remove = Child(hwnd, L"BUTTON", L"Remove last", button, kRemove);
        s.cancel = Child(hwnd, L"BUTTON", L"Cancel", button, IDCANCEL);
        s.save = Child(hwnd, L"BUTTON", L"Save", button, IDOK);
        UpdateSettingsFonts();
        UpdateSettingsAppearance();
        ShowCurrentMode();
        LayoutSettings(true);
        return 0;
    }
    case WM_DPICHANGED: {
        s.dpi = HIWORD(wParam);
        auto suggested = reinterpret_cast<const RECT*>(lParam);
        SetWindowPos(hwnd, nullptr, suggested->left, suggested->top, 0, 0,
                     SWP_NOSIZE | SWP_NOACTIVATE | SWP_NOZORDER);
        UpdateSettingsFonts();
        LayoutSettings(false);
        return 0;
    }
    case WM_SETTINGCHANGE:
    case WM_THEMECHANGED:
    case WM_SYSCOLORCHANGE:
        UpdateSettingsAppearance();
        LayoutSettings(false);
        return 0;
    case WM_ERASEBKGND:
        PaintSettingsBackground(reinterpret_cast<HDC>(wParam));
        return 1;
    case WM_CTLCOLORSTATIC: {
        HDC dc = reinterpret_cast<HDC>(wParam);
        HWND child = reinterpret_cast<HWND>(lParam);
        const int id = GetDlgCtrlID(child);
        const bool row = id >= kRowLabelBase && id < kRowLabelBase + MAX_PRESETS;
        const bool header = std::find(std::begin(s.headers), std::end(s.headers), child) != std::end(s.headers);
        SetBkMode(dc, TRANSPARENT);
        SetTextColor(dc, id == kCurrent || row ? g_palette.text
            : (id == kFeedback && s.hasError ? g_palette.warning : g_palette.muted));
        return reinterpret_cast<LRESULT>(row || header ? s.surface : s.background);
    }
    case WM_CTLCOLOREDIT: {
        HDC dc = reinterpret_cast<HDC>(wParam);
        SetTextColor(dc, g_palette.text);
        SetBkColor(dc, g_palette.field);
        return reinterpret_cast<LRESULT>(s.field);
    }
    case WM_MEASUREITEM: {
        auto& item = *reinterpret_cast<MEASUREITEMSTRUCT*>(lParam);
        if (item.CtlType == ODT_MENU) {
            item.itemWidth = Scale(194, s.dpi);
            item.itemHeight = Scale(26, s.dpi);
            return TRUE;
        }
        break;
    }
    case WM_DRAWITEM: {
        const auto& item = *reinterpret_cast<const DRAWITEMSTRUCT*>(lParam);
        if (item.CtlType == ODT_MENU) {
            DrawPresetMenuItem(item);
        } else {
            DrawSettingsButton(item);
        }
        return TRUE;
    }
    case WM_COMMAND: {
        const int id = LOWORD(wParam);
        if (id == IDOK) {
            SaveFromWindow();
        } else if (id == IDCANCEL) {
            DestroyWindow(hwnd);
        } else if (id == kAdd && s.count < MAX_PRESETS) {
            AddPresetFromMenu();
        } else if (id == kRemove && s.count > 1) {
            --s.count;
            LayoutSettings(false);
            SettingsFeedback();
            SetFocus(s.count > 1 ? s.remove : s.add);
        } else if (id >= kFieldBase && id < kFieldBase + 3 * MAX_PRESETS) {
            const int row = (id - kFieldBase) / 3;
            const int field = (id - kFieldBase) % 3;
            if (HIWORD(wParam) == EN_CHANGE && !s.editingProgrammatically) {
                if (field == 2) {
                    s.automaticRate[row] = false;
                }
                if (s.hasError) {
                    SettingsFeedback();
                }
            } else if (HIWORD(wParam) == EN_SETFOCUS || HIWORD(wParam) == EN_KILLFOCUS) {
                InvalidateRect(hwnd, nullptr, TRUE);
                if (HIWORD(wParam) == EN_KILLFOCUS && field < 2) {
                    UpdatePresetRate(row);
                }
            }
        }
        return 0;
    }
    case WM_DESTROY:
        return 0;
    case WM_NCDESTROY:
        DeleteObject(s.background);
        DeleteObject(s.surface);
        DeleteObject(s.field);
        DeleteObject(s.footer);
        DeleteObject(s.font);
        DeleteObject(s.statusFont);
        s = {};
        break;
    }
    return DefWindowProcW(hwnd, msg, wParam, lParam);
}

static void OpenSettings()
{
    if (!g_settings.hwnd) {
        HWND hwnd = CreateWindowExW(kWindowExStyle, kSettingsClass, L"Resolution Swap Settings",
                                   kWindowStyle, CW_USEDEFAULT, CW_USEDEFAULT, 0, 0, nullptr,
                                   nullptr, g_hInstance, nullptr);
        if (!hwnd) {
            NotifyTray(TrayWindow(), L"Could not open the preset editor.");
            return;
        }
    }
    ShowWindow(g_settings.hwnd, SW_RESTORE);
    SetForegroundWindow(g_settings.hwnd);
    if (!IsChild(g_settings.hwnd, GetFocus())) {
        SetFocus(g_settings.edits[0][0]);
        SendMessageW(g_settings.edits[0][0], EM_SETSEL, 0, -1);
    }
}

static void UpdateConfirmation()
{
    const ULONGLONG now = GetTickCount64();
    if (now >= g_confirmation.deadline) {
        FinishTrial(TrayWindow(), false);
        return;
    }
    const auto mode = g_confirmation.trial.target;
    WCHAR message[128];
    swprintf(message, ARRAYSIZE(message), L"%d × %d at %d Hz\r\nRestoring the previous mode in %u s.",
             mode.width, mode.height, mode.refresh,
             static_cast<unsigned>((g_confirmation.deadline - now + 999) / 1000));
    SetWindowTextW(g_confirmation.countdown, message);
}

static LRESULT CALLBACK ConfirmWndProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam)
{
    switch (msg) {
    case WM_CREATE: {
        const UINT dpi = GetDpiForWindow(hwnd);
        g_confirmation.font = UiFont(dpi, 15, FW_NORMAL);
        HWND label = Child(hwnd, L"STATIC", L"", WS_VISIBLE | SS_NOPREFIX, 0);
        HWND revert = Child(hwnd, L"BUTTON", L"Revert", WS_VISIBLE | WS_TABSTOP | BS_DEFPUSHBUTTON, kRevert);
        HWND keep = Child(hwnd, L"BUTTON", L"Keep mode", WS_VISIBLE | WS_TABSTOP, kKeep);
        if (!label || !revert || !keep) {
            return -1;
        }
        g_confirmation.countdown = label;
        EnumChildWindows(hwnd, SetControlFont, reinterpret_cast<LPARAM>(g_confirmation.font));
        Place(label, 20, 18, 320, 49, dpi);
        Place(revert, 152, 73, 84, 29, dpi);
        Place(keep, 244, 73, 96, 29, dpi);
        SizeWindow(hwnd, 360, 120, dpi, true);
        return 0;
    }
    case WM_COMMAND:
        if (LOWORD(wParam) == kKeep || LOWORD(wParam) == kRevert || LOWORD(wParam) == IDCANCEL) {
            FinishTrial(TrayWindow(), LOWORD(wParam) == kKeep);
            return 0;
        }
        break;
    case WM_CLOSE:
        FinishTrial(TrayWindow(), false);
        return 0;
    case WM_NCDESTROY:
        DeleteObject(g_confirmation.font);
        g_confirmation.font = nullptr;
        g_confirmation.countdown = nullptr;
        break;
    }
    return DefWindowProcW(hwnd, msg, wParam, lParam);
}

static bool ConfirmNewMode(HWND tray, NvidiaTrial trial)
{
    g_confirmation.trial = trial;
    g_confirmation.hwnd = CreateWindowExW(kWindowExStyle | WS_EX_TOPMOST, kConfirmClass,
        L"Keep this display mode?", kWindowStyle, CW_USEDEFAULT, CW_USEDEFAULT, 0, 0, nullptr,
        nullptr, g_hInstance, nullptr);
    if (!g_confirmation.hwnd ||
        !SetTimer(tray, CONFIRM_TIMER, 250, nullptr)) {
        if (g_confirmation.hwnd) {
            DestroyWindow(g_confirmation.hwnd);
        }
        g_confirmation = {};
        return false;
    }
    g_confirmation.deadline = GetTickCount64() + 15000;
    UpdateConfirmation();
    ShowWindow(g_confirmation.hwnd, SW_SHOW);
    SetForegroundWindow(g_confirmation.hwnd);
    SetFocus(GetDlgItem(g_confirmation.hwnd, kRevert));
    return true;
}

static NOTIFYICONDATAW TrayData(HWND hwnd)
{
    NOTIFYICONDATAW data{};
    data.cbSize = sizeof(data);
    data.hWnd = hwnd;
    data.uID = 1;
    data.guidItem = RESOLUTION_TRAY_GUID;
    data.uFlags = NIF_GUID;
    return data;
}

static void RefreshTrayIcon(HWND hwnd)
{
    if (!hwnd) {
        return;
    }
    auto data = TrayData(hwnd);
    data.uFlags |= NIF_MESSAGE | NIF_ICON | NIF_TIP | NIF_SHOWTIP;
    data.uCallbackMessage = WM_TRAY_CALLBACK;
    data.hIcon = g_trayIcon;
    const Preset mode = CurrentPreset();
    if (mode.width) {
        const int active = FindActivePreset(mode);
        if (active >= 0) {
            swprintf(data.szTip, ARRAYSIZE(data.szTip), L"Resolution Swap\nPreset %d · %d × %d at %d Hz",
                     active + 1, mode.width, mode.height, mode.refresh);
        } else {
            swprintf(data.szTip, ARRAYSIZE(data.szTip), L"Resolution Swap\n%d × %d at %d Hz",
                     mode.width, mode.height, mode.refresh);
        }
    } else {
        wcscpy_s(data.szTip, L"Resolution Swap");
    }
    if (!Shell_NotifyIconW(NIM_MODIFY, &data) && Shell_NotifyIconW(NIM_ADD, &data)) {
        data.uVersion = NOTIFYICON_VERSION_4;
        g_trayVersion4 = Shell_NotifyIconW(NIM_SETVERSION, &data);
    }
    ShowCurrentMode();
}

static void NotifyTray(HWND hwnd, LPCWSTR message)
{
    auto data = TrayData(hwnd);
    data.uFlags |= NIF_INFO;
    data.dwInfoFlags = NIIF_WARNING | NIIF_RESPECT_QUIET_TIME;
    wcscpy_s(data.szInfoTitle, L"Resolution Swap");
    wcsncpy_s(data.szInfo, message, _TRUNCATE);
    Shell_NotifyIconW(NIM_MODIFY, &data);
    Wh_Log(L"%s", message);
}

static void FinishTrial(HWND tray, bool keep)
{
    NvidiaTrial trial = g_confirmation.trial;
    KillTimer(tray, CONFIRM_TIMER);
    DestroyWindow(g_confirmation.hwnd);
    g_confirmation = {};

    if (keep && IsSameMonitor(trial.previous) && IsModeActive(trial.previous, trial.target)) {
        g_activeNvidiaTrial = trial;
        if (g_confirmedNvidiaModes.size() == MAX_PRESETS) {
            g_confirmedNvidiaModes.erase(g_confirmedNvidiaModes.begin());
        }
        g_confirmedNvidiaModes.push_back({trial.displayId, trial.target, trial.customMode});
    } else if (!RevertTrial(trial)) {
        NotifyTray(tray, L"Could not restore the previous mode. Check Windows display settings.");
    }
    g_switching = false;
    RefreshTrayIcon(tray);
}

static bool ApplyPreset(HWND hwnd, int index)
{
    if (g_switching) {
        return false;
    }
    const Preset target = g_presets.modes[index];
    DisplayState display{};
    if (!ReadPrimaryDisplay(&display)) {
        NotifyTray(hwnd, L"The primary display is unavailable.");
        return false;
    }
    if (FromDisplayMode(display.mode) == target) {
        return true;
    }
    g_switching = true;
    if (!EndActiveNvidiaTrial() || !ReadPrimaryDisplay(&display)) {
        g_switching = false;
        NotifyTray(hwnd, L"Could not end the previous custom mode or read the primary display.");
        return false;
    }
    if (FromDisplayMode(display.mode) == target || ApplyWindowsMode(display, target)) {
        g_switching = false;
        RefreshTrayIcon(hwnd);
        return true;
    }
    NvidiaTrial trial{};
    if (IsModeActive(display, FromDisplayMode(display.mode)) &&
        StartNvidiaTrial(display, target, &trial)) {
        if (trial.existing) {
            g_activeNvidiaTrial = trial;
            g_switching = false;
            RefreshTrayIcon(hwnd);
            return true;
        } else if (ConfirmNewMode(hwnd, trial)) {
            RefreshTrayIcon(hwnd);
            return true;
        } else {
            RevertTrial(trial);
        }
    }
    WCHAR message[150];
    swprintf(message, ARRAYSIZE(message), L"Preset %d could not apply %d × %d at %d Hz.",
             index + 1, target.width, target.height, target.refresh);
    g_switching = false;
    RefreshTrayIcon(hwnd);
    NotifyTray(hwnd, message);
    return false;
}

static void CyclePreset(HWND hwnd)
{
    if (g_switching) {
        return;
    }
    static ULONGLONG lastClick;
    static int failedIndex = -1;
    static Preset failedFrom{};
    static Preset failedTarget{};
    const ULONGLONG now = GetTickCount64();
    if (lastClick && now - lastClick < 250) {
        return;
    }
    lastClick = now;
    const Preset current = CurrentPreset();
    int start = FindActivePreset(current);
    if (current == failedFrom && failedIndex >= 0 && failedIndex < g_presets.count &&
        g_presets.modes[failedIndex] == failedTarget) {
        start = failedIndex;
    }
    for (int offset = 1; offset <= g_presets.count; ++offset) {
        const int index = (start + offset) % g_presets.count;
        if (g_presets.modes[index] != current) {
            failedIndex = ApplyPreset(hwnd, index) ? -1 : index;
            failedFrom = current;
            failedTarget = g_presets.modes[index];
            return;
        }
    }
}

static void ShowTrayMenu(HWND hwnd, POINT position)
{
    HMENU menu = CreatePopupMenu();
    if (!menu) {
        return;
    }
    const Preset current = CurrentPreset();
    for (int i = 0; i < g_presets.count; ++i) {
        const Preset mode = g_presets.modes[i];
        WCHAR text[96];
        swprintf(text, ARRAYSIZE(text), L"Preset %d    %d × %d  ·  %d Hz",
                 i + 1, mode.width, mode.height, mode.refresh);
        UINT flags = MF_STRING;
        if (mode == current) {
            flags |= MF_CHECKED;
        }
        if (g_switching) {
            flags |= MF_GRAYED;
        }
        AppendMenuW(menu, flags, MENU_PRESET_BASE + i, text);
    }
    AppendMenuW(menu, MF_SEPARATOR, 0, nullptr);
    AppendMenuW(menu, MF_STRING, MENU_SETTINGS, L"Edit presets…");
    AppendMenuW(menu, MF_STRING, MENU_OPEN_WINDHAWK, L"Open Windhawk");
    SetForegroundWindow(hwnd);
    UINT command = TrackPopupMenu(menu, TPM_RETURNCMD | TPM_NONOTIFY | TPM_RIGHTBUTTON,
                                  position.x, position.y, 0, hwnd, nullptr);
    DestroyMenu(menu);
    PostMessageW(hwnd, WM_NULL, 0, 0);
    if (!IsWindow(hwnd) || InterlockedCompareExchange(&g_shutdownRequested, 0, 0)) {
        return;
    }
    if (command >= MENU_PRESET_BASE && command < MENU_PRESET_BASE + g_presets.count) {
        ApplyPreset(hwnd, static_cast<int>(command - MENU_PRESET_BASE));
    } else if (command == MENU_SETTINGS) {
        OpenSettings();
    } else if (command == MENU_OPEN_WINDHAWK) {
        ShellExecuteW(nullptr, L"open", g_windhawkPath, nullptr, nullptr, SW_SHOWNORMAL);
    }
}

static LRESULT CALLBACK TrayWndProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam)
{
    if (g_taskbarCreatedMsg && msg == g_taskbarCreatedMsg) {
        RefreshTrayIcon(hwnd);
        return 0;
    }
    switch (msg) {
    case WM_TRAY_CALLBACK: {
        const UINT event = LOWORD(lParam);
        if ((g_trayVersion4 && event == WM_CONTEXTMENU) ||
            (!g_trayVersion4 && event == WM_RBUTTONUP)) {
            POINT point{static_cast<SHORT>(LOWORD(wParam)), static_cast<SHORT>(HIWORD(wParam))};
            if (!g_trayVersion4 || (point.x == -1 && point.y == -1)) {
                GetCursorPos(&point);
            }
            ShowTrayMenu(hwnd, point);
        } else if ((g_trayVersion4 && (event == NIN_SELECT || event == NIN_KEYSELECT)) ||
                   (!g_trayVersion4 && event == WM_LBUTTONUP)) {
            CyclePreset(hwnd);
        }
        return 0;
    }
    case WM_RELOAD_SETTINGS:
        g_presets = LoadSettings();
        RefreshTrayIcon(hwnd);
        return 0;
    case WM_DISPLAYCHANGE:
        RefreshTrayIcon(hwnd);
        if (g_settings.hwnd) {
            LayoutSettings(false);
        }
        return 0;
    case WM_TIMER:
        if (wParam == CONFIRM_TIMER && g_confirmation.hwnd) {
            UpdateConfirmation();
        }
        return 0;
    case WM_CLOSE:
        EndMenu();
        if (g_confirmation.hwnd) {
            FinishTrial(hwnd, false);
        }
        if (g_settings.hwnd) {
            DestroyWindow(g_settings.hwnd);
        }
        if (!EndActiveNvidiaTrial()) {
            Wh_Log(L"Could not restore the mode that preceded the NVIDIA trial");
        }
        RestoreWindowsModes();
        g_confirmedNvidiaModes.clear();
        DestroyWindow(hwnd);
        return 0;
    case WM_DESTROY: {
        auto data = TrayData(hwnd);
        Shell_NotifyIconW(NIM_DELETE, &data);
        SetTrayWindow(nullptr);
        PostQuitMessage(0);
        return 0;
    }
    }
    return DefWindowProcW(hwnd, msg, wParam, lParam);
}

static bool RouteDialogMessage(HWND dialog, MSG* msg, int enterCommand)
{
    if (!dialog || (msg->hwnd != dialog && !IsChild(dialog, msg->hwnd))) {
        return false;
    }
    if (msg->message == WM_KEYDOWN && msg->wParam == VK_ESCAPE) {
        SendMessageW(dialog, WM_CLOSE, 0, 0);
        return true;
    }
    if (msg->message == WM_KEYDOWN && msg->wParam == VK_RETURN) {
        const int focusId = GetDlgCtrlID(msg->hwnd);
        const int command = focusId == IDOK || focusId == IDCANCEL || focusId == kAdd ||
            focusId == kRemove || focusId == kRevert || focusId == kKeep ? focusId : enterCommand;
        if (IsWindowEnabled(GetDlgItem(dialog, command))) {
            SendMessageW(dialog, WM_COMMAND, command, 0);
        }
        return true;
    }
    return IsDialogMessageW(dialog, msg);
}

static DWORD WINAPI TrayThreadProc(LPVOID)
{
    constexpr WCHAR trayClass[] = L"ResolutionSwitcherTrayWindowClass";
    SetThreadDpiAwarenessContext(DPI_AWARENESS_CONTEXT_PER_MONITOR_AWARE_V2);
    g_taskbarCreatedMsg = RegisterWindowMessageW(L"TaskbarCreated");
    const WNDCLASSW classes[] = {
        {0, TrayWndProc, 0, 0, g_hInstance, nullptr, LoadCursorW(nullptr, IDC_ARROW), nullptr,
         nullptr, trayClass},
        {0, SettingsWndProc, 0, 0, g_hInstance, nullptr, LoadCursorW(nullptr, IDC_ARROW), nullptr,
         nullptr, kSettingsClass},
        {0, ConfirmWndProc, 0, 0, g_hInstance, nullptr, LoadCursorW(nullptr, IDC_ARROW),
         GetSysColorBrush(COLOR_WINDOW), nullptr, kConfirmClass}
    };
    for (const auto& wc : classes) {
        if (!RegisterClassW(&wc)) {
            Wh_Log(L"Could not register Resolution Swap window class (%lu)", GetLastError());
            return 1;
        }
    }
    g_trayIcon = CreateResolutionSwitchIcon();
    HWND hwnd = CreateWindowExW(WS_EX_TOOLWINDOW, trayClass, L"Resolution Swap", WS_POPUP,
                                0, 0, 0, 0, nullptr, nullptr, g_hInstance, nullptr);
    if (hwnd) {
        g_presets = LoadSettings();
        SetTrayWindow(hwnd);
        if (InterlockedCompareExchange(&g_shutdownRequested, 0, 0)) {
            SendMessageW(hwnd, WM_CLOSE, 0, 0);
        } else {
            RefreshTrayIcon(hwnd);
        }
        MSG message{};
        while (GetMessageW(&message, nullptr, 0, 0) > 0) {
            if (!RouteDialogMessage(g_confirmation.hwnd, &message, kRevert) &&
                !RouteDialogMessage(g_settings.hwnd, &message, IDOK)) {
                TranslateMessage(&message);
                DispatchMessageW(&message);
            }
        }
    }
    if (g_trayIcon != LoadIconW(nullptr, IDI_APPLICATION)) {
        DestroyIcon(g_trayIcon);
    }
    if (g_nvapiModule) {
        FreeLibrary(g_nvapiModule);
    }
    for (const auto& wc : classes) {
        UnregisterClassW(wc.lpszClassName, wc.hInstance);
    }
    return 0;
}

BOOL WhTool_ModInit()
{
    g_hInstance = GetModuleHandleW(nullptr);
    const DWORD length = GetModuleFileNameW(nullptr, g_windhawkPath, ARRAYSIZE(g_windhawkPath));
    if (!length || length >= ARRAYSIZE(g_windhawkPath)) {
        return FALSE;
    }
    WCHAR* fileName = wcsrchr(g_windhawkPath, L'\\');
    if (!fileName ||
        wcscpy_s(fileName + 1, ARRAYSIZE(g_windhawkPath) - (fileName + 1 - g_windhawkPath),
                 L"windhawk.exe") != 0) {
        return FALSE;
    }
    g_trayThread = CreateThread(nullptr, 0, TrayThreadProc, nullptr, 0, nullptr);
    Wh_Log(L"Resolution Swap %s initialization: %s", RESOLUTION_SWITCHER_VERSION,
           g_trayThread ? L"started" : L"failed");
    return g_trayThread != nullptr;
}

void WhTool_ModSettingsChanged()
{
    if (HWND hwnd = TrayWindow()) {
        PostMessageW(hwnd, WM_RELOAD_SETTINGS, 0, 0);
    }
}

void WhTool_ModUninit()
{
    InterlockedExchange(&g_shutdownRequested, 1);
    if (HWND hwnd = TrayWindow()) {
        PostMessageW(hwnd, WM_CLOSE, 0, 0);
    }
    if (g_trayThread) {
        WaitForSingleObject(g_trayThread, INFINITE);
        CloseHandle(g_trayThread);
        g_trayThread = nullptr;
    }
}

////////////////////////////////////////////////////////////////////////////////
// Windhawk tool mod implementation for mods which don't need to inject to other
// processes or hook other functions. Context:
// https://github.com/ramensoftware/windhawk/wiki/Mods-as-tools:-Running-mods-in-a-dedicated-process
//
// The mod will load and run in a dedicated windhawk.exe process.
//
// Paste the code below as part of the mod code, and use these callbacks:
// * WhTool_ModInit
// * WhTool_ModSettingsChanged
// * WhTool_ModUninit
//
// Currently, other callbacks are not supported.

bool g_isToolModProcessLauncher;
HANDLE g_toolModProcessMutex;

void WINAPI EntryPoint_Hook() {
    Wh_Log(L">");
    ExitThread(0);
}

BOOL Wh_ModInit() {
    DWORD sessionId;
    if (ProcessIdToSessionId(GetCurrentProcessId(), &sessionId) &&
        sessionId == 0) {
        return FALSE;
    }

    bool isExcluded = false;
    bool isToolModProcess = false;
    bool isCurrentToolModProcess = false;
    int argc;
    LPWSTR* argv = CommandLineToArgvW(GetCommandLine(), &argc);
    if (!argv) {
        Wh_Log(L"CommandLineToArgvW failed");
        return FALSE;
    }

    for (int i = 1; i < argc; i++) {
        if (wcscmp(argv[i], L"-service") == 0 ||
            wcscmp(argv[i], L"-service-start") == 0 ||
            wcscmp(argv[i], L"-service-stop") == 0) {
            isExcluded = true;
            break;
        }
    }

    for (int i = 1; i < argc - 1; i++) {
        if (wcscmp(argv[i], L"-tool-mod") == 0) {
            isToolModProcess = true;
            if (wcscmp(argv[i + 1], WH_MOD_ID) == 0) {
                isCurrentToolModProcess = true;
            }
            break;
        }
    }

    LocalFree(argv);

    if (isExcluded) {
        return FALSE;
    }

    if (isCurrentToolModProcess) {
        g_toolModProcessMutex =
            CreateMutex(nullptr, TRUE, L"windhawk-tool-mod_" WH_MOD_ID);
        if (!g_toolModProcessMutex) {
            Wh_Log(L"CreateMutex failed");
            ExitProcess(1);
        }

        if (GetLastError() == ERROR_ALREADY_EXISTS) {
            Wh_Log(L"Tool mod already running (%s)", WH_MOD_ID);
            ExitProcess(1);
        }

        if (!WhTool_ModInit()) {
            ExitProcess(1);
        }

        IMAGE_DOS_HEADER* dosHeader =
            (IMAGE_DOS_HEADER*)GetModuleHandle(nullptr);
        IMAGE_NT_HEADERS* ntHeaders =
            (IMAGE_NT_HEADERS*)((BYTE*)dosHeader + dosHeader->e_lfanew);

        DWORD entryPointRVA = ntHeaders->OptionalHeader.AddressOfEntryPoint;
        void* entryPoint = (BYTE*)dosHeader + entryPointRVA;

        Wh_SetFunctionHook(entryPoint, (void*)EntryPoint_Hook, nullptr);
        return TRUE;
    }

    if (isToolModProcess) {
        return FALSE;
    }

    g_isToolModProcessLauncher = true;
    return TRUE;
}

void Wh_ModAfterInit() {
    if (!g_isToolModProcessLauncher) {
        return;
    }

    WCHAR currentProcessPath[MAX_PATH];
    switch (GetModuleFileName(nullptr, currentProcessPath,
                              ARRAYSIZE(currentProcessPath))) {
        case 0:
        case ARRAYSIZE(currentProcessPath):
            Wh_Log(L"GetModuleFileName failed");
            return;
    }

    WCHAR
    commandLine[MAX_PATH + 2 +
                (sizeof(L" -tool-mod \"" WH_MOD_ID "\"") / sizeof(WCHAR)) - 1];
    swprintf_s(commandLine, L"\"%s\" -tool-mod \"%s\"", currentProcessPath,
               WH_MOD_ID);

    HMODULE kernelModule = GetModuleHandle(L"kernelbase.dll");
    if (!kernelModule) {
        kernelModule = GetModuleHandle(L"kernel32.dll");
        if (!kernelModule) {
            Wh_Log(L"No kernelbase.dll/kernel32.dll");
            return;
        }
    }

    using CreateProcessInternalW_t = BOOL(WINAPI*)(
        HANDLE hUserToken, LPCWSTR lpApplicationName, LPWSTR lpCommandLine,
        LPSECURITY_ATTRIBUTES lpProcessAttributes,
        LPSECURITY_ATTRIBUTES lpThreadAttributes, WINBOOL bInheritHandles,
        DWORD dwCreationFlags, LPVOID lpEnvironment, LPCWSTR lpCurrentDirectory,
        LPSTARTUPINFOW lpStartupInfo,
        LPPROCESS_INFORMATION lpProcessInformation,
        PHANDLE hRestrictedUserToken);
    CreateProcessInternalW_t pCreateProcessInternalW =
        (CreateProcessInternalW_t)GetProcAddress(kernelModule,
                                                 "CreateProcessInternalW");
    if (!pCreateProcessInternalW) {
        Wh_Log(L"No CreateProcessInternalW");
        return;
    }

    STARTUPINFO si{
        .cb = sizeof(STARTUPINFO),
        .dwFlags = STARTF_FORCEOFFFEEDBACK,
    };
    PROCESS_INFORMATION pi;
    if (!pCreateProcessInternalW(nullptr, currentProcessPath, commandLine,
                                 nullptr, nullptr, FALSE, NORMAL_PRIORITY_CLASS,
                                 nullptr, nullptr, &si, &pi, nullptr)) {
        Wh_Log(L"CreateProcess failed");
        return;
    }

    CloseHandle(pi.hProcess);
    CloseHandle(pi.hThread);
}

void Wh_ModSettingsChanged() {
    if (g_isToolModProcessLauncher) {
        return;
    }

    WhTool_ModSettingsChanged();
}

void Wh_ModUninit() {
    if (g_isToolModProcessLauncher) {
        return;
    }

    WhTool_ModUninit();
    ExitProcess(0);
}

// ==WindhawkMod==
// @id              smart-process-priority-ram-optimizer
// @name            Smart Process Priority & RAM Optimizer
// @description     Boosts foreground responsiveness, shields audio, network, and AI workloads, throttles runaway background CPU, and safely reclaims idle memory.
// @version         1.1.4
// @author          gilnett
// @github          https://github.com/gilnett
// @include         windhawk.exe
// @compilerOptions -DWIN32_LEAN_AND_MEAN -lpsapi -lole32 -lshell32 -ldwmapi -ladvapi32 -lpowrprof -liphlpapi
// @donateUrl       https://buymeacoffee.com/gilnett
// @license         GPL-3.0
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Smart Process Priority & RAM Optimizer

Dynamically manages process priorities and memory allocation to keep foreground applications responsive and prevent background tasks from causing system hitches.

## Expectations
- **What it does**: Mitigates micro-stutters and input latency spikes caused by background processes competing for CPU resources.
- **What it does not do**: It does not increase maximum hardware performance or raw gaming FPS.
- **Plug & Play**: Safe, balanced defaults work out of the box without requiring any configuration.
- **Advanced tuning**: Deeper options (e.g., EcoQoS, P/E-core scheduling, dynamic power schemes) are disabled by default.

## Key Features

### 1. Foreground Priority Boost
- Elevates the CPU priority of the active window and its related child processes.
- Optionally directs the active application to Performance Cores via Windows CPU Sets on hybrid architectures.

### 2. Background Throttling
- Temporarily reduces the CPU priority of background processes exceeding defined utilization thresholds.
- Engages when system-wide CPU contention is detected, or when a runaway process saturates a single CPU core (>= 80%).
- Optionally restricts throttled tasks to Efficiency Cores via CPU Sets or applies Windows EcoQoS.

### 3. Audio & Network Protection
- Shields processes with active audio playback from throttling and memory trimming via WASAPI real-time peak metering.
- Intelligently distinguishes sustained media playback from transient alert chimes or short system notifications.
- Shields processes performing active network transfers from throttling.

### 4. Compute & AI Workload Protection
- Prevents throttling of intensive background computation, shader compilation, and local AI inference tasks.

### 5. Memory Optimization
- Gradually trims unused working set memory from idle applications via Windows memory APIs.
- Automatically suspends trimming on battery power and during post-sleep transitions.
- Includes a configurable hotkey (`Ctrl+Alt+F11`) with audio confirmation for manual memory cleanup.
- **Hotkey conflict**: If another action is already assigned to `Ctrl+Alt+F11`, you must change that assignment or the emergency cleanup hotkey will not work.

### 6. Dynamic Performance Power Scheme
- Automatically engages High Performance, Ultimate Performance, or a custom power plan GUID during demanding workloads on AC power.
- Note: Switches the system-wide power plan (or Windows power mode overlay) for all users. The original setting is restored upon returning to desktop or when the mod is disabled while on AC power. If the mod is disabled while on battery, or if the PC crashes, loses power, or a user signs out while a performance plan or the *Best Performance* power overlay is active, it can stay active as the plugged-in mode until the mod is re-enabled or restarts on AC power (or permanently if it is not re-enabled or is removed while engaged).
- On Modern Standby (S0ix) laptops or Windows editions where the classic *High Performance* or *Ultimate Performance* scheme is absent, the mod automatically falls back to the native Windows 10/11 *Best Performance* power overlay (`PowerSetActiveOverlayScheme`) without requiring administrator privileges, and restores the previous overlay when returning to idle on AC power.
- To optionally create the classic *High Performance* or *Ultimate Performance* scheme in an administrator prompt:
  ```cmd
  powercfg -duplicatescheme 8c5e7fda-e8bf-4a96-9a85-a6e23a8c635c
  powercfg -duplicatescheme e9a42b02-d5df-448d-aa00-03f14749eb61
  ```
  Windows creates an assigned unique GUID for the duplicate. Set **Dynamic Power Plan Selection** to `Custom GUID` and
  paste the printed GUID into **Custom Power Plan GUID** (the built-in *Ultimate Performance* option only applies
  to Windows editions where it is pre-installed natively, such as Windows Pro for Workstations).

### 7. Inactive Browser & Web App Tab Trimming
- Detects dormant background browser and Electron renderers and trims their unused memory while keeping active UI and tabs intact.
- Dynamically adapts to multi-process web architectures (Chromium, Gecko, Electron, etc.) without hardcoded process names.

## Settings

All settings are optional and pre-configured for balanced out-of-the-box use.
Advanced options (e.g., EcoQoS, P/E-core scheduling, power schemes) can be enabled in the mod settings if desired.

### Priority & CPU Scheduling
- **1. Foreground Priority Boost (ProBalance)**: Automatically increases the CPU priority of the active foreground window family (`true` by default).
- **Foreground Priority Level**: Priority class assigned to the active foreground application (`Above Normal` or `High`).
- **Suggest P-Cores to Foreground Window**: Directs the active foreground app to Performance Cores on hybrid CPUs via CPU Sets (`false` by default).
- **Dynamic Performance Power Scheme**: Temporarily activates the configured power scheme during demanding workloads on AC power (`false` by default).
- **Dynamic Power Plan Selection**: Select High Performance, Ultimate Performance, or Custom GUID (`highPerformance` by default).
- **Custom Power Plan GUID**: GUID string of a custom power plan when Custom GUID is chosen.
- **Game Alt-Tab Grace Period (seconds)**: Duration in seconds to retain game protections and power scheme after switching away from a full-screen game (default: 30 seconds).
- **2. Throttle CPU-Heavy Background Processes**: Temporarily lowers the priority of background processes consuming excessive CPU (`true` by default).
- **Restrict Throttled Background Apps to E-Cores**: Confines throttled background tasks to Efficiency Cores on hybrid CPUs via CPU Sets (`false` by default).
- **Windows Efficiency Mode (EcoQoS)**: Applies Windows power throttling to background processes (`false` by default).
- **Background CPU Threshold (%)**: Percentage of CPU usage required to throttle a background process (5% to 50%, default: 15%).
- **System Contention Trigger Threshold (%)**: Total system CPU usage required before background throttling engages (default: 60%). Single-core saturation (>= 80% of one core) also triggers throttling.

### Workload Protection Shields
- **3. Audio & Music Protection Shield**: Shields applications actively streaming or playing audio (Spotify, YouTube, DAWs, games) against throttling and memory sweeps (`true` by default).
- **Network Activity Shield (Streaming & Downloads)**: Protects background applications actively downloading files, streaming media, or handling VoIP calls (`true` by default).
- **Protect Local AI & Shader Compilers**: Prevents throttling or memory trimming during local AI inference (Ollama, LM Studio) and background shader compilation (`true` by default).
- **Custom AI & Model Processes**: Optional comma-separated list of executable names to treat as protected AI workloads.

### Memory Optimization & Working Set Trimming
- **4. Standard Free RAM Threshold (%)**: Percentage of available physical memory below which background memory cleanup is triggered (0 = Auto-Adaptive, 5% to 80%).
- **Clean Minimized Windows**: Reclaims unused memory in the background from applications minimized to the taskbar after a 30-second inactivity guard (`true` by default).
- **Inactive Browser & Web App Tabs Memory Trim**: Safely reclaims unused memory from dormant background browser tabs and Electron web renderers (`true` by default).
- **Pause on Battery Power**: Suspends memory cleanups and background throttling on battery power to maximize laptop battery life (`true` by default).
- **Early Memory Cap for Heavy Apps**: Reclaims memory from listed heavy apps once their memory exceeds the configured cap (`true` by default).
- **Heavy Apps Memory Cap (MB)**: Maximum memory threshold before an inactive listed application is cleaned (0 = Auto-Adaptive from 4 GB upward, or 100 to 4000 MB, default: 0).
- **Process Startup Grace Period (seconds)**: Minimum age in seconds a newly spawned process must reach before being eligible for memory trimming or priority throttling (1 to 60s, default: 5s).
- **Heavy Memory Hogs Process List**: Optional comma-separated list of additional applications to monitor for preemptive memory trimming beyond standard web/Electron runtimes.
- **5. Emergency Clean Hotkey (Ctrl+Alt+F11)**: Enables the `Ctrl+Alt+F11` shortcut to trigger an immediate memory reclamation pass (`true` by default).
- **Emergency Hotkey Audio Feedback**: Emits a subtle confirmation chime when memory reclamation initiated by `Ctrl+Alt+F11` finishes (`true` by default).
- **Excluded Processes (Immunity List)**: Optional comma-separated list of executable names that must never be throttled or trimmed. Windows system components and Windhawk are protected automatically.

## Compatibility
- Supported OS: Windows 11 (all versions including 24H2).
- Windows 10: Untested and unsupported (not officially validated, though core Win32 APIs may function).
- Supported Architectures: x86 (32-bit), x64 (64-bit), and ARM64.
- Compatible with standard and hybrid Intel/AMD CPUs (P/E-cores).
- Avoid running alongside similar tools (e.g., Process Lasso, Mem Reduct) to prevent conflicting adjustments.

## Support
If you find this mod useful, you can support its development and maintenance:
- [Support on Buy Me a Coffee](https://buymeacoffee.com/gilnett)

## Credits & Acknowledgments
- **Process Lasso (Bitsum)**: Inspiration for the ProBalance concept and foreground responsiveness prioritization.
- **LiveTuner (LT)**: Inspiration for dynamic real-time priority tuning heuristics.
- **ISLC (Intelligent Standby List Cleaner by Wagnardsoft)**: Inspiration for adaptive threshold triggers and gaming memory management.
- **Mem Reduct (Henry++)**: Inspiration for safe working-set trimming techniques.
*/
// ==/WindhawkModReadme==

// clang-format off
// ==WindhawkModSettings==
/*
- enableProBalance: true
  $name: 1. Foreground Priority Boost (ProBalance)
  $description: Automatically increases the CPU priority of the active foreground window family for maximum responsiveness.
- foregroundPriorityLevel: "aboveNormal"
  $name: Foreground Priority Level
  $description: Priority class assigned to the active foreground application.
  $options:
    - "aboveNormal": Above Normal (Balanced & Safe)
    - "high": High (Maximum Performance)
- enableForegroundCpuSets: false
  $name: Suggest P-Cores to Foreground Window
  $description: Directs the active foreground app to Performance Cores (P-cores) on hybrid Intel/AMD CPUs to eliminate micro-stutter.
- enableDynamicPowerPlan: false
  $name: Dynamic Performance Power Scheme
  $description: Automatically engages the configured power scheme while a heavy application or game is active on AC power, and restores your plan on desktop.
- powerPlanSelection: "highPerformance"
  $name: Dynamic Power Plan Selection
  $description: Choose which power scheme to engage for demanding foreground workloads on AC power.
  $options:
    - "highPerformance": High Performance (Default)
    - "ultimatePerformance": Ultimate Performance
    - "custom": Custom GUID
- customPowerPlanGuid: ""
  $name: Custom Power Plan GUID
  $description: GUID of a custom power plan to engage when Custom GUID is selected (paste the GUID printed by powercfg).
- gameAltTabGracePeriodSeconds: 30
  $name: Game Alt-Tab Grace Period (seconds)
  $description: Duration in seconds to retain game protections and power scheme after switching away from a full-screen game (0 to 300s, default 30s).
- enableBackgroundThrottling: true
  $name: 2. Throttle CPU-Heavy Background Processes
  $description: Temporarily lowers the priority of background processes consuming excessive CPU while you are working.
- enableBackgroundCpuSets: false
  $name: Restrict Throttled Background Apps to E-Cores
  $description: Confines throttled background tasks to Efficiency Cores (E-cores) on hybrid Intel/AMD CPUs, reserving P-cores for your active app.
- enableEcoQosManagement: false
  $name: Windows Efficiency Mode (EcoQoS)
  $description: Applies Windows power throttling to background processes, scheduling them on efficiency cores.
- backgroundCpuThrottleThresholdPercent: 15
  $name: Background CPU Threshold (%)
  $description: Percentage of CPU usage required to throttle a background process (5% to 50%).
- systemCpuContentionThresholdPercent: 60
  $name: System Contention Trigger Threshold (%)
  $description: Total system CPU usage required before background throttling engages (e.g. 60%). Single-core saturation (>= 80% of one core) also engages throttling to prevent thread contention on that core.
- enableAudioShielding: true
  $name: 3. Audio & Music Protection Shield
  $description: Shields applications actively streaming or playing audio (Spotify, YouTube, DAWs, games) against throttling and memory sweeps.
- enableNetworkShielding: true
  $name: Network Activity Shield (Streaming & Downloads)
  $description: Protects background applications actively downloading files, streaming media, or handling VoIP calls.
- enableSmartAiOptimization: true
  $name: Protect Local AI & Shader Compilers
  $description: Prevents throttling or memory trimming during local AI generation (Ollama, LM Studio) or background shader compilation.
- customAiProcesses: ""
  $name: Custom AI & Model Processes
  $description: Optional comma-separated list of executable names to treat as local AI workloads.
- freeRamThresholdPercent: 0
  $name: 4. Standard Free RAM Threshold (%)
  $description: Percentage of available physical memory below which background memory cleanup is triggered (0 = Auto-Adaptive across any RAM size from 4 GB upward, 5% to 80%).
- trimMinimizedWindows: true
  $name: Clean Minimized Windows
  $description: Reclaims unused memory in the background from applications minimized to the taskbar.
- enableBrowserTabTrim: true
  $name: Inactive Browser & Web App Tabs Memory Trim
  $description: Safely reclaims unused memory from dormant background browser tabs and Electron web renderer processes without affecting active UI or playback.
- pauseOnBattery: true
  $name: Pause on Battery Power
  $description: Suspends memory cleanups and background throttling on battery to maximize laptop battery life.
- enableElectronMemoryCap: true
  $name: Early Memory Cap for Heavy Apps
  $description: Reclaims memory from listed heavy apps once their memory exceeds the configured cap (soft memory priority above the RAM threshold, hard trim only under RAM pressure).
- electronMemoryCapMb: 0
  $name: Heavy Apps Memory Cap (MB)
  $description: Maximum memory threshold before an inactive listed application is cleaned (0 = Auto-Adaptive from 4 GB upward, or 100 to 4000 MB).
- processStartupGraceSeconds: 5
  $name: Process Startup Grace Period (seconds)
  $description: Minimum age in seconds a newly spawned process must reach before being eligible for memory trimming or priority throttling (1 to 60s, default 5s). Prevents page faults and access violations during process initialization and JIT compilation.
- customTargetList: ""
  $name: Heavy Memory Hogs Process List
  $description: Optional comma-separated list of additional applications to monitor for preemptive memory trimming beyond standard web/Electron apps.
- enablePanicHotkey: true
  $name: 5. Emergency Clean Hotkey (Ctrl+Alt+F11)
  $description: Enables the Ctrl+Alt+F11 shortcut to trigger an immediate memory reclamation pass.
- enableHotkeySound: true
  $name: Emergency Hotkey Audio Feedback
  $description: Emits a subtle confirmation chime when memory reclamation initiated by Ctrl+Alt+F11 is completely finished.
- excludedProcesses: ""
  $name: Excluded Processes (Immunity List)
  $description: Optional comma-separated list of executable names that must never be throttled or trimmed. Windows system components and Windhawk are protected automatically.
*/
// ==/WindhawkModSettings==
// clang-format on

#ifndef UNICODE
#define UNICODE
#endif
#ifndef _UNICODE
#define _UNICODE
#endif
#ifndef _WIN32_WINNT
#define _WIN32_WINNT 0x0A00
#endif

#include <powrprof.h>

#include <objbase.h>
#include <windhawk_utils.h>

#include <appmodel.h>
#include <audiopolicy.h>
#include <dwmapi.h>
#include <iphlpapi.h>
#include <mmdeviceapi.h>
#include <psapi.h>
#include <shellapi.h>
#include <tlhelp32.h>

#include <algorithm>
#include <atomic>
#include <chrono>
#include <cmath>
#include <cstdint>
#include <deque>
#include <mutex>
#include <optional>
#include <string>
#include <thread>
#include <unordered_map>
#include <unordered_set>
#include <vector>

// ---------------------------------------------------------------------------
// NTDLL & Low-Level Definitions
// ---------------------------------------------------------------------------

typedef NTSTATUS(NTAPI* pfnNtQueryInformationProcess)(
    HANDLE ProcessHandle, INT ProcessInformationClass, PVOID ProcessInformation,
    ULONG ProcessInformationLength, PULONG ReturnLength);

typedef NTSTATUS(NTAPI* pfnNtSetInformationProcess)(
    HANDLE ProcessHandle, INT ProcessInformationClass, PVOID ProcessInformation,
    ULONG ProcessInformationLength);

typedef NTSTATUS(NTAPI* pfnNtQuerySystemInformation)(
    INT SystemInformationClass, PVOID SystemInformation,
    ULONG SystemInformationLength, PULONG ReturnLength);

struct SpproUnicodeString {
    USHORT Length;
    USHORT MaximumLength;
    PWSTR Buffer;
};

struct SpproSystemProcessInfo {
    ULONG NextEntryOffset;
    ULONG NumberOfThreads;
    LARGE_INTEGER Reserved1[3];
    LARGE_INTEGER CreateTime;
    LARGE_INTEGER UserTime;
    LARGE_INTEGER KernelTime;
    SpproUnicodeString ImageName;
    LONG BasePriority;
    HANDLE UniqueProcessId;
};

static constexpr INT kSystemProcessInformationClass = 5;
static constexpr NTSTATUS kStatusInfoLengthMismatch = static_cast<NTSTATUS>(0xC0000004L);

typedef HRESULT(WINAPI* pfnSHQueryUserNotificationState)(
    QUERY_USER_NOTIFICATION_STATE* pquns);

static constexpr INT ProcessIoPriorityInfoClass = 33;
enum IoPriorityHint : uint8_t {
    IoPriorityVeryLow = 0,
    IoPriorityLow = 1,
    IoPriorityNormal = 2,
    IoPriorityHigh = 3,
};

#ifndef PROCESS_POWER_THROTTLING_CURRENT_VERSION
typedef struct _PROCESS_POWER_THROTTLING_STATE {
    ULONG Version;
    ULONG ControlMask;
    ULONG StateMask;
} PROCESS_POWER_THROTTLING_STATE, *PPROCESS_POWER_THROTTLING_STATE;
#define PROCESS_POWER_THROTTLING_CURRENT_VERSION 1
#define PROCESS_POWER_THROTTLING_EXECUTION_SPEED 0x1u
#endif
#ifndef PROCESS_POWER_THROTTLING_IGNORE_TIMER_RESOLUTION
#define PROCESS_POWER_THROTTLING_IGNORE_TIMER_RESOLUTION 0x4u
#endif
#ifndef AF_INET
#define AF_INET 2
#endif
#ifndef AF_INET6
#define AF_INET6 23
#endif
static constexpr INT ProcessPowerThrottlingInfoClass = 4;

typedef BOOL(WINAPI* pfnGetSystemCpuSetInformation)(
    PSYSTEM_CPU_SET_INFORMATION Information, ULONG BufferLength,
    PULONG ReturnedLength, HANDLE Process, ULONG Flags);

typedef BOOL(WINAPI* pfnSetProcessDefaultCpuSets)(
    HANDLE Process, const ULONG* CpuSetIds, ULONG CpuSetIdCount);

static pfnNtQueryInformationProcess g_pfnNtQueryInformationProcess = nullptr;
static pfnNtSetInformationProcess g_pfnNtSetInformationProcess = nullptr;
static pfnSHQueryUserNotificationState g_pfnSHQueryUserNotificationState =
    nullptr;
static pfnGetSystemCpuSetInformation g_pfnGetSystemCpuSetInformation = nullptr;
static pfnSetProcessDefaultCpuSets g_pfnSetProcessDefaultCpuSets = nullptr;

static constexpr UINT_PTR kPanicHotkeyId = 0xA1CE;

// Minimal anti-spin interval between cleanup passes (per-process cooldowns and
// page-fault backoff provide real anti-thrashing without blocking new idle hogs)
static constexpr int kTriggerCooldownSec = 10;
static constexpr DWORDLONG kMinRamGrowthForReevaluationBytes =
    500ULL * 1024ULL * 1024ULL;
static constexpr int kLogTopAppsCount = 5;
static constexpr int kTopAppsLogThresholdMb = 500;

// ---------------------------------------------------------------------------
// Priority Class Ranking & CPU Core Helpers
// ---------------------------------------------------------------------------
// Win32 priority class values are non-monotonic bit flags. This helper maps
// them to a linear rank for relative comparisons.
static int PriorityClassToRank(DWORD priorityClass) {
    switch (priorityClass) {
    case IDLE_PRIORITY_CLASS:
        return 1;
    case BELOW_NORMAL_PRIORITY_CLASS:
        return 2;
    case NORMAL_PRIORITY_CLASS:
        return 3;
    case ABOVE_NORMAL_PRIORITY_CLASS:
        return 4;
    case HIGH_PRIORITY_CLASS:
        return 5;
    case REALTIME_PRIORITY_CLASS:
        return 6;
    default:
        return 0;
    }
}

static DWORD GetSystemCoreCount() {
    static const DWORD numCores = [] {
        DWORD count = GetActiveProcessorCount(ALL_PROCESSOR_GROUPS);
        if (count == 0) {
            SYSTEM_INFO si;
            GetSystemInfo(&si);
            count = si.dwNumberOfProcessors;
        }
        return (std::max)(count, (DWORD)1);
    }();
    return numCores;
}

struct SystemHardwareProfile {
    double totalRamGb = 0.0;
    DWORD coreCount = 0;
    bool isLowCoreCount = false;       // <= 4 cores
    bool isHybridCpu = false;          // Heterogeneous CPU architecture
    std::vector<ULONG> pCoreCpuSetIds; // Performance core IDs
    std::vector<ULONG> eCoreCpuSetIds; // Efficiency core IDs
};

static const SystemHardwareProfile& GetHardwareProfile() {
    static const SystemHardwareProfile profile = [] {
        SystemHardwareProfile p;
        MEMORYSTATUSEX mem{};
        mem.dwLength = sizeof(mem);
        if (GlobalMemoryStatusEx(&mem)) {
            p.totalRamGb = mem.ullTotalPhys / (1024.0 * 1024.0 * 1024.0);
        }
        p.coreCount = GetSystemCoreCount();
        p.isLowCoreCount = (p.coreCount <= 4);

        HMODULE hK32 = GetModuleHandleW(L"kernel32.dll");
        if (hK32) {
            g_pfnGetSystemCpuSetInformation =
                (pfnGetSystemCpuSetInformation)GetProcAddress(
                    hK32, "GetSystemCpuSetInformation");
            g_pfnSetProcessDefaultCpuSets =
                (pfnSetProcessDefaultCpuSets)GetProcAddress(
                    hK32, "SetProcessDefaultCpuSets");
        }

        if (g_pfnGetSystemCpuSetInformation) {
            ULONG len = 0;
            g_pfnGetSystemCpuSetInformation(nullptr, 0, &len, GetCurrentProcess(), 0);
            if (len > 0 && len <= 65536) {
                std::vector<BYTE> buf(len);
                if (g_pfnGetSystemCpuSetInformation(
                        reinterpret_cast<PSYSTEM_CPU_SET_INFORMATION>(buf.data()), len,
                        &len, GetCurrentProcess(), 0)) {
                    BYTE maxEff = 0;
                    BYTE minEff = 255;
                    ULONG offset = 0;
                    while (offset + sizeof(SYSTEM_CPU_SET_INFORMATION) <= len) {
                        auto* item = reinterpret_cast<PSYSTEM_CPU_SET_INFORMATION>(
                            buf.data() + offset);
                        if (item->Size == 0) {
                            break;
                        }
                        if (item->Type == CpuSetInformation) {
                            BYTE eff = item->CpuSet.EfficiencyClass;
                            if (eff > maxEff)
                                maxEff = eff;
                            if (eff < minEff)
                                minEff = eff;
                        }
                        offset += item->Size;
                    }
                    if (maxEff > minEff) {
                        p.isHybridCpu = true;
                        offset = 0;
                        while (offset + sizeof(SYSTEM_CPU_SET_INFORMATION) <= len) {
                            auto* item = reinterpret_cast<PSYSTEM_CPU_SET_INFORMATION>(
                                buf.data() + offset);
                            if (item->Size == 0) {
                                break;
                            }
                            if (item->Type == CpuSetInformation) {
                                if (item->CpuSet.EfficiencyClass == maxEff) {
                                    p.pCoreCpuSetIds.push_back(item->CpuSet.Id);
                                } else if (item->CpuSet.EfficiencyClass < maxEff) {
                                    // Collects all efficiency cores (standard E-cores and LP E-cores on Core Ultra architectures)
                                    p.eCoreCpuSetIds.push_back(item->CpuSet.Id);
                                }
                            }
                            offset += item->Size;
                        }
                    }
                }
            }
        }

        return p;
    }();
    return profile;
}

// Calculates effective free RAM threshold based on installed hardware and user setting.
// If userSettingPercent <= 0 (Auto Mode):
// Dynamically selects proactive thresholds tailored to memory capacity:
// - <= 8 GB:  25% standard / 40% tiered hogs (leaves 2.0 GB - 3.2 GB buffer)
// - <= 16 GB: 30% standard / 50% tiered hogs (leaves 4.8 GB - 8.0 GB buffer)
// - <= 32 GB: 20% standard / 30% tiered hogs (leaves 6.4 GB - 9.6 GB buffer)
// - > 32 GB:  15% standard / 25% tiered hogs (leaves 9.6 GB - 16.0 GB buffer on 64 GB)
// If userSettingPercent > 0:
// The explicit user setting overrides automatic calculation directly.
static double GetEffectiveRamThreshold(int userSettingPercent, double totalRamGb, bool isTieredHogs = false) {
    if (userSettingPercent > 0) {
        double base = static_cast<double>(userSettingPercent);
        double minLimit = isTieredHogs ? 10.0 : 5.0;
        double maxLimit = isTieredHogs ? 95.0 : 90.0;
        double target = isTieredHogs ? (base + 15.0) : base;
        return std::clamp(target, minLimit, maxLimit);
    }

    // Continuous monotonic curve across any RAM size (4 GB, 6 GB, 8 GB, 12 GB, 13.8 GB, 16 GB, 24 GB, 32 GB, 48 GB, 64+ GB)
    double safeTotalGb = (std::max)(totalRamGb, 2.0);
    double targetFreeGb = std::clamp(0.8 + 0.17 * safeTotalGb, 1.0, 7.5);
    double standardPct = std::clamp((targetFreeGb / safeTotalGb) * 100.0, 10.0, 35.0);
    if (isTieredHogs) {
        return std::clamp(standardPct + 12.0, 18.0, 45.0);
    }
    return standardPct;
}

static bool IsHardTrimPermittedByRamPressure(int userSettingPercent,
                                             double totalRamGb,
                                             double availPhysGb) {
    double safeTotalGb = (std::max)(totalRamGb, 2.0);
    double freePct = (availPhysGb / safeTotalGb) * 100.0;
    double thresholdPct = GetEffectiveRamThreshold(userSettingPercent, safeTotalGb, false);
    if (freePct > thresholdPct) {
        return false;
    }
    if (userSettingPercent <= 0 && availPhysGb > 8.0) {
        return false;
    }
    return true;
}

static int GetEffectiveElectronCapMb(int userSettingCapMb, double totalRamGb) {
    if (userSettingCapMb > 0) {
        return std::clamp(userSettingCapMb, 100, 4000);
    }
    double safeTotalGb = (std::max)(totalRamGb, 2.0);
    return std::clamp(static_cast<int>(std::lround(110.0 + 13.0 * safeTotalGb)), 150, 1024);
}

// ---------------------------------------------------------------------------
// Settings Structure & Enums
// ---------------------------------------------------------------------------

enum class ForegroundPrioritySetting : uint8_t {
    AboveNormal,
    High,
};

struct ModSettings {
    bool enableProBalance = true;
    ForegroundPrioritySetting foregroundPriorityLevel =
        ForegroundPrioritySetting::AboveNormal;
    bool enableForegroundCpuSets = false;
    bool enableBackgroundCpuSets = false;
    bool enableBackgroundThrottling = true;
    int backgroundCpuThrottleThresholdPercent = 15;
    int systemCpuContentionThresholdPercent = 60;
    bool enableEcoQosManagement = false;
    bool enableNetworkShielding = true;
    bool enableSmartAiOptimization = true;
    static constexpr int aiInactivityGraceMinutes = 5;
    std::vector<std::wstring> customAiProcesses;
    bool enableAudioShielding = true;
    static constexpr bool enableMultitaskingAdaptation = true;
    static constexpr bool enableGameModeDetection = true;
    int freeRamThresholdPercent = 0;
    static constexpr bool enableTieredRamThreshold = true;
    static constexpr bool enableIdleBoost = true;
    static constexpr int idleThresholdMinutes = 15;
    bool trimMinimizedWindows = true;
    static constexpr bool enableProcessAging = true;
    static constexpr int recentActivityGraceMinutes = 3;
    static constexpr bool enableProcessTreeTrimming = true;
    bool enableElectronMemoryCap = true;
    int electronMemoryCapMb = 0;
    static constexpr bool cleanBackgroundWorkingSets = true;
    static constexpr DWORD minProcessMemoryToTrimMb = 50;
    std::vector<std::wstring> customTargetList;
    std::vector<std::wstring> excludedProcesses;
    bool enablePanicHotkey = true;
    bool enableHotkeySound = true;
    bool enableDynamicPowerPlan = false;
    GUID targetPowerPlanGuid = {
        0x8c5e7fda, 0xe8bf, 0x4a96, {0x9a, 0x85, 0xa6, 0xe2, 0x3a, 0x8c, 0x63, 0x5c}};
    bool enableBrowserTabTrim = true;
    static constexpr int browserTabInactivityMinutes = 10;
    int gameAltTabGracePeriodSeconds = 30;
    static constexpr int ioActivityWriteThresholdKbps = 250;
    static constexpr int ioActivityTransferThresholdKbps = 100;
    static constexpr int compressionBurstHysteresisSeconds = 20;
    bool pauseOnBattery = true;
    int processStartupGraceSeconds = 5;
    static constexpr int checkIntervalSec = 10;
};

static ModSettings g_settings;
static std::mutex g_settingsMutex;

static ModSettings GetSettingsSnapshot() {
    std::lock_guard<std::mutex> lock(g_settingsMutex);
    return g_settings;
}

// ---------------------------------------------------------------------------
// Worker / Hook Thread State
// ---------------------------------------------------------------------------

static std::atomic<bool> g_workerRunning{false};
static HANDLE g_stopEvent = nullptr;
static HANDLE g_wakeEvent = nullptr;
static SRWLOCK g_wakeEventLock = SRWLOCK_INIT;

static void SignalWakeEvent() noexcept {
    AcquireSRWLockShared(&g_wakeEventLock);
    if (g_wakeEvent) {
        SetEvent(g_wakeEvent);
    }
    ReleaseSRWLockShared(&g_wakeEventLock);
}

static void CloseWakeEventSafe() noexcept {
    HANDLE hToClose = nullptr;
    AcquireSRWLockExclusive(&g_wakeEventLock);
    hToClose = g_wakeEvent;
    g_wakeEvent = nullptr;
    ReleaseSRWLockExclusive(&g_wakeEventLock);
    if (hToClose) {
        CloseHandle(hToClose);
    }
}
[[clang::no_destroy]] static std::optional<std::thread> g_workerThread;

static std::atomic<bool> g_hookThreadRunning{false};
static HANDLE g_hookThreadHandle = nullptr;
static HANDLE g_hookThreadReadyEvent = nullptr;
static DWORD g_hookThreadId = 0;
static HWINEVENTHOOK g_winEventHook = nullptr;
static HWINEVENTHOOK g_minimizeWinEventHook = nullptr;
static std::atomic<bool> g_panicHotkeyRegistered{false};
static std::atomic<bool> g_systemSuspended{false};

static std::atomic<bool> g_forceCleanupRequested{false};
static std::atomic<bool> g_gameSweepRequested{false};

// Unified priority management state (foreground boost & background throttling),
// guarded by g_priorityMutex so neither feature can misread or overwrite
// an original priority set by the other.
static std::recursive_mutex g_priorityMutex;

// Soft-trimmed memory priority tracker, guarded by g_priorityMutex.
// Holds an open handle to prevent PID recycling and guarantees full reversibility.
struct SoftTrimmedMemoryInfo {
    HANDLE hProcess = nullptr;
    ULONG originalMemoryPriority = 5; // MEMORY_PRIORITY_NORMAL
};
static std::unordered_map<DWORD, SoftTrimmedMemoryInfo> g_softTrimmedProcesses;

struct BoostedProcessEntry {
    DWORD pid = 0;
    uint64_t creationTime = 0;
    std::wstring procName;
    HANDLE hProcess = nullptr;
    DWORD originalPriority = NORMAL_PRIORITY_CLASS;
    DWORD targetPriority = ABOVE_NORMAL_PRIORITY_CLASS;
    ULONG originalIoPriority = IoPriorityNormal;
    ULONG originalMemoryPriority = 5; // MEMORY_PRIORITY_NORMAL
    bool cpuSetsApplied = false;
};

struct FamilyIdentity {
    DWORD rootPid = 0;
    uint64_t creationTime = 0;
    std::wstring rootName;
    std::wstring fullImagePath;

    bool IsValid() const {
        return rootPid != 0 && creationTime != 0;
    }

    bool SameRoot(const FamilyIdentity& other) const {
        return IsValid() && other.IsValid() && rootPid == other.rootPid &&
               creationTime == other.creationTime;
    }

    void Clear() {
        rootPid = 0;
        creationTime = 0;
        rootName.clear();
        fullImagePath.clear();
    }
};

static std::atomic<DWORD> g_currentBoostedPid{0};
static FamilyIdentity g_currentBoostedFamily;
static std::vector<BoostedProcessEntry> g_boostedProcesses;

static std::atomic<ULONGLONG> g_lastFocusChangeTick{0};

// ---------------------------------------------------------------------------
// Dynamic Power Plan Management (High / Ultimate / Custom Scheme on Demand)
// ---------------------------------------------------------------------------

static const GUID kGuidHighPerformance = {
    0x8c5e7fda, 0xe8bf, 0x4a96, {0x9a, 0x85, 0xa6, 0xe2, 0x3a, 0x8c, 0x63, 0x5c}};
static const GUID kGuidBestPerformanceOverlay = {
    0xded574b5, 0x45a0, 0x4f42, {0x87, 0x37, 0x46, 0x34, 0x5c, 0x09, 0xc2, 0x38}};

typedef DWORD(WINAPI* pfnPowerSetActiveOverlayScheme)(const GUID* OverlaySchemeGuid);
typedef DWORD(WINAPI* pfnPowerGetOverlayScheme)(GUID* OverlaySchemeGuid);

enum class OverlayEngageResult : uint8_t {
    Engaged = 0,
    AlreadyActive = 1,
    Failed = 2,
};

static bool g_usedPowerOverlayFallback = false;
static std::atomic<bool> g_pendingOverlayRestoreOnAc{false};

static bool IsOnAcPower() {
    SYSTEM_POWER_STATUS sps{};
    if (GetSystemPowerStatus(&sps)) {
        return sps.ACLineStatus != 0;
    }
    return true;
}

static bool IsPowerSchemePresent(const GUID& targetGuid) {
    DWORD index = 0;
    GUID schemeGuid{};
    DWORD bufSize = sizeof(schemeGuid);
    while (PowerEnumerate(nullptr, nullptr, nullptr, ACCESS_SCHEME, index,
                          reinterpret_cast<UCHAR*>(&schemeGuid), &bufSize) == ERROR_SUCCESS) {
        if (IsEqualGUID(schemeGuid, targetGuid)) {
            return true;
        }
        ++index;
        bufSize = sizeof(schemeGuid);
    }
    return false;
}

static bool TryGetConfiguredPowerOverlay(GUID& outOverlay) {
    HMODULE hPowrProf = GetModuleHandleW(L"powrprof.dll");
    if (!hPowrProf) {
        return false;
    }
    auto pfnGetOverlay = reinterpret_cast<pfnPowerGetOverlayScheme>(
        GetProcAddress(hPowrProf, "PowerGetActualOverlayScheme"));
    if (!pfnGetOverlay) {
        pfnGetOverlay = reinterpret_cast<pfnPowerGetOverlayScheme>(
            GetProcAddress(hPowrProf, "PowerGetEffectiveOverlayScheme"));
    }
    if (!pfnGetOverlay) {
        return false;
    }
    return pfnGetOverlay(&outOverlay) == ERROR_SUCCESS;
}

static OverlayEngageResult TryEngageBestPerformanceOverlay(GUID& outOriginalOverlay) {
    HMODULE hPowrProf = GetModuleHandleW(L"powrprof.dll");
    if (!hPowrProf) {
        return OverlayEngageResult::Failed;
    }
    auto pfnSetOverlay = reinterpret_cast<pfnPowerSetActiveOverlayScheme>(
        GetProcAddress(hPowrProf, "PowerSetActiveOverlayScheme"));
    if (!pfnSetOverlay) {
        return OverlayEngageResult::Failed;
    }
    GUID currentOverlay{};
    if (!TryGetConfiguredPowerOverlay(currentOverlay)) {
        return OverlayEngageResult::Failed;
    }
    if (IsEqualGUID(currentOverlay, kGuidBestPerformanceOverlay)) {
        return OverlayEngageResult::AlreadyActive;
    }
    DWORD res = pfnSetOverlay(&kGuidBestPerformanceOverlay);
    if (res != ERROR_SUCCESS) {
        Wh_Log(L"[Power] PowerSetActiveOverlayScheme failed (error %lu).", res);
        return OverlayEngageResult::Failed;
    }
    outOriginalOverlay = currentOverlay;
    return OverlayEngageResult::Engaged;
}

static bool TryRestorePowerOverlay(const GUID& origOverlay, DWORD* outError = nullptr) {
    HMODULE hPowrProf = GetModuleHandleW(L"powrprof.dll");
    if (!hPowrProf) {
        if (outError) {
            *outError = ERROR_MOD_NOT_FOUND;
        }
        return false;
    }
    auto pfnSetOverlay = reinterpret_cast<pfnPowerSetActiveOverlayScheme>(
        GetProcAddress(hPowrProf, "PowerSetActiveOverlayScheme"));
    if (!pfnSetOverlay) {
        if (outError) {
            *outError = ERROR_PROC_NOT_FOUND;
        }
        return false;
    }
    DWORD res = pfnSetOverlay(&origOverlay);
    if (outError) {
        *outError = res;
    }
    return res == ERROR_SUCCESS;
}
static const GUID kGuidUltimatePerformance = {
    0xe9a42b02, 0xd5df, 0x448d, {0xaa, 0x00, 0x03, 0xf1, 0x47, 0x49, 0xeb, 0x61}};

static GUID ParsePowerPlanGuid(const std::wstring& raw, const GUID& fallback) {
    if (raw.empty()) {
        return fallback;
    }
    std::wstring formatted = raw;
    formatted.erase(
        std::remove_if(formatted.begin(), formatted.end(), iswspace),
        formatted.end());
    if (formatted.empty()) {
        return fallback;
    }
    if (formatted.front() != L'{') {
        formatted = L"{" + formatted + L"}";
    }
    GUID result{};
    if (CLSIDFromString(formatted.c_str(), &result) == NOERROR) {
        return result;
    }
    Wh_Log(L"[Power] Invalid custom power plan GUID '%s'. Falling back to High Performance.",
           raw.c_str());
    return fallback;
}

static std::mutex g_powerSchemeMutex;
static GUID g_originalPowerScheme{};
static bool g_hasOriginalPowerScheme = false;
static std::atomic<bool> g_isPerformancePlanEngaged{false};
static GUID g_engagedPowerPlanGuid{};
static GUID g_lastFailedPowerPlanGuid{};
static bool g_hasFailedPowerPlanGuid = false;

static uint64_t GetProcessCreationTimeU64(HANDLE hProc);

struct PowerEngagedOwner {
    DWORD pid = 0;
    uint64_t creationTime = 0;
};

// Async background dispatcher for non-blocking ACPI power plan switches
static std::atomic<bool> g_desiredPerformancePlan{false};
static std::atomic<bool> g_powerWorkerRunning{false};
static HANDLE g_powerWakeEvent = nullptr;
[[clang::no_destroy]] static std::optional<std::thread> g_powerWorkerThread;

static bool IsPowerEngagedOwnerAlive(const PowerEngagedOwner& owner) {
    if (owner.pid == 0 || owner.creationTime == 0) {
        return false;
    }

    // Primary: Query kernel process table via NtQuerySystemInformation(SystemProcessInformation).
    // Works across all user sessions (Fast User Switching) without OpenProcess or named mutexes,
    // and matches both PID and 100ns EPROCESS.CreateTime to eliminate PID recycling and squatting.
    HMODULE hNtdll = GetModuleHandleW(L"ntdll.dll");
    auto pfnNtQuerySysInfo =
        hNtdll ? reinterpret_cast<pfnNtQuerySystemInformation>(
                     GetProcAddress(hNtdll, "NtQuerySystemInformation"))
               : nullptr;
    if (pfnNtQuerySysInfo) {
        ULONG bufSize = 256 * 1024;
        std::vector<BYTE> buffer;
        for (int attempt = 0; attempt < 4; ++attempt) {
            if (bufSize > 16 * 1024 * 1024) {
                break;
            }
            buffer.resize(bufSize);
            ULONG retLen = 0;
            NTSTATUS status = pfnNtQuerySysInfo(
                kSystemProcessInformationClass, buffer.data(), bufSize, &retLen);
            if (status == kStatusInfoLengthMismatch) {
                bufSize = (retLen > bufSize) ? (retLen + 65536) : (bufSize * 2);
                continue;
            }
            if (status >= 0) {
                size_t offset = 0;
                while (offset + sizeof(SpproSystemProcessInfo) <= buffer.size()) {
                    const auto* spi =
                        reinterpret_cast<const SpproSystemProcessInfo*>(buffer.data() + offset);
                    DWORD entryPid =
                        static_cast<DWORD>(reinterpret_cast<uintptr_t>(spi->UniqueProcessId));
                    if (entryPid == owner.pid) {
                        uint64_t entryCt = static_cast<uint64_t>(spi->CreateTime.QuadPart);
                        return entryCt == owner.creationTime;
                    }
                    if (spi->NextEntryOffset == 0 ||
                        spi->NextEntryOffset > buffer.size() - offset) {
                        break;
                    }
                    offset += spi->NextEntryOffset;
                }
                return false;
            }
            break;
        }
    }

    // Fallback: same-session OpenProcess + CreationTime verification
    HANDLE hProc = OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION, FALSE, owner.pid);
    if (!hProc) {
        return false;
    }
    uint64_t ct = GetProcessCreationTimeU64(hProc);
    CloseHandle(hProc);
    return (ct != 0 && ct == owner.creationTime);
}

static void SavePowerSchemeState(const GUID& originalGuid,
                                 const GUID& engagedGuid,
                                 bool engaged,
                                 bool isOverlay = false) {
    if (engaged) {
        PowerEngagedOwner owner{GetCurrentProcessId(),
                                GetProcessCreationTimeU64(GetCurrentProcess())};
        Wh_SetBinaryValue(L"PowerEngagedOwner", &owner, sizeof(owner));
    } else {
        Wh_DeleteValue(L"PowerEngagedOwner");
    }
    Wh_SetBinaryValue(L"OriginalPowerScheme", &originalGuid, sizeof(GUID));
    Wh_SetBinaryValue(L"EngagedPowerScheme", &engagedGuid, sizeof(GUID));
    Wh_SetIntValue(L"PowerSchemeIsOverlay", isOverlay ? 1 : 0);
    Wh_SetIntValue(L"HighPerformanceEngaged", engaged ? 1 : 0);
}

static void ClearPowerSchemeState() {
    Wh_DeleteValue(L"PowerEngagedOwner");
    Wh_DeleteValue(L"HighPerformanceEngaged");
    Wh_DeleteValue(L"HighPerformanceEngagedPid");
    Wh_DeleteValue(L"PowerSchemeIsOverlay");
    Wh_DeleteValue(L"EngagedPowerScheme");
    Wh_DeleteValue(L"OriginalPowerScheme");
}

static void RestoreOriginalPowerScheme(bool forUninit = false) {
    GUID origScheme{};
    GUID engagedGuid{};
    bool usedOverlay = false;
    {
        std::lock_guard<std::mutex> lock(g_powerSchemeMutex);
        if ((!g_isPerformancePlanEngaged.load() &&
             !g_pendingOverlayRestoreOnAc.load()) ||
            !g_hasOriginalPowerScheme) {
            return;
        }
        origScheme = g_originalPowerScheme;
        engagedGuid = g_engagedPowerPlanGuid;
        usedOverlay = g_usedPowerOverlayFallback;
    }

    if (usedOverlay) {
        if (!IsOnAcPower()) {
            bool newlyDeferred = false;
            {
                std::lock_guard<std::mutex> lock(g_powerSchemeMutex);
                g_isPerformancePlanEngaged.store(false);
                newlyDeferred = !g_pendingOverlayRestoreOnAc.exchange(true);
                if (forUninit) {
                    Wh_DeleteValue(L"PowerEngagedOwner");
                }
            }
            if (newlyDeferred) {
                Wh_Log(L"[Power] Deferring Windows power overlay restore until AC power returns.");
            }
            return;
        }

        GUID currentOverlay{};
        if (TryGetConfiguredPowerOverlay(currentOverlay) &&
            !IsEqualGUID(currentOverlay, engagedGuid)) {
            std::lock_guard<std::mutex> lock(g_powerSchemeMutex);
            g_isPerformancePlanEngaged.store(false);
            g_pendingOverlayRestoreOnAc.store(false);
            g_hasOriginalPowerScheme = false;
            g_usedPowerOverlayFallback = false;
            g_engagedPowerPlanGuid = GUID{};
            ClearPowerSchemeState();
            Wh_Log(L"[Power] Active Windows power overlay was modified externally; skipping restore.");
            return;
        }

        DWORD err = ERROR_SUCCESS;
        bool ok = TryRestorePowerOverlay(origScheme, &err);
        {
            std::lock_guard<std::mutex> lock(g_powerSchemeMutex);
            g_isPerformancePlanEngaged.store(false);
            g_pendingOverlayRestoreOnAc.store(false);
            g_hasOriginalPowerScheme = false;
            g_usedPowerOverlayFallback = false;
            g_engagedPowerPlanGuid = GUID{};
            ClearPowerSchemeState();
        }
        if (ok) {
            Wh_Log(L"[Power] Restored original Windows power overlay.");
        } else {
            Wh_Log(L"[Power] Failed to restore original Windows power overlay (error %lu).", err);
        }
        return;
    }

    GUID* pCurrent = nullptr;
    if (PowerGetActiveScheme(nullptr, &pCurrent) == ERROR_SUCCESS && pCurrent) {
        bool currentMatchesEngaged =
            IsEqualGUID(*pCurrent, engagedGuid);
        LocalFree(pCurrent);
        if (!currentMatchesEngaged) {
            // User manually switched power schemes during workload; do not overwrite user's choice
            std::lock_guard<std::mutex> lock(g_powerSchemeMutex);
            g_isPerformancePlanEngaged.store(false);
            g_hasOriginalPowerScheme = false;
            g_engagedPowerPlanGuid = GUID{};
            ClearPowerSchemeState();
            Wh_Log(L"[Power] Active power plan was modified externally; skipping restore.");
            return;
        }
    }
    DWORD res = PowerSetActiveScheme(nullptr, &origScheme);
    {
        std::lock_guard<std::mutex> lock(g_powerSchemeMutex);
        g_isPerformancePlanEngaged.store(false);
        g_hasOriginalPowerScheme = false;
        g_engagedPowerPlanGuid = GUID{};
        ClearPowerSchemeState();
    }
    if (res == ERROR_SUCCESS) {
        Wh_Log(L"[Power] Restored original system power plan.");
    } else {
        Wh_Log(L"[Power] Failed to restore original system power plan (error %lu).", res);
    }
}

static void EngageTargetPowerScheme(const GUID& targetGuid) {
    if (g_pendingOverlayRestoreOnAc.load(std::memory_order_acquire) &&
        IsOnAcPower()) {
        RestoreOriginalPowerScheme();
    }

    bool alreadyEngaged = false;
    bool usedOverlay = false;
    {
        std::lock_guard<std::mutex> lock(g_powerSchemeMutex);
        if (g_hasFailedPowerPlanGuid &&
            IsEqualGUID(g_lastFailedPowerPlanGuid, targetGuid)) {
            return;
        }
        if (g_isPerformancePlanEngaged.load()) {
            if (IsEqualGUID(g_engagedPowerPlanGuid, targetGuid)) {
                return;
            }
            alreadyEngaged = true;
            usedOverlay = g_usedPowerOverlayFallback;
        }
    }

    const bool targetPresent = IsPowerSchemePresent(targetGuid);

    if (alreadyEngaged) {
        if (usedOverlay && !targetPresent) {
            return;
        }
        if (usedOverlay || !targetPresent) {
            RestoreOriginalPowerScheme();
        } else {
            // Swapping target classic scheme while already engaged (e.g. settings changed during workload)
            DWORD res = PowerSetActiveScheme(nullptr, &targetGuid);
            std::lock_guard<std::mutex> lock(g_powerSchemeMutex);
            if (res == ERROR_SUCCESS) {
                g_engagedPowerPlanGuid = targetGuid;
                SavePowerSchemeState(g_originalPowerScheme, targetGuid,
                                     /*engaged=*/true, /*isOverlay=*/false);
                wchar_t guidStr[64]{};
                StringFromGUID2(targetGuid, guidStr, ARRAYSIZE(guidStr));
                Wh_Log(L"[Power] Switched active performance power plan to %s.", guidStr);
            } else {
                g_lastFailedPowerPlanGuid = targetGuid;
                g_hasFailedPowerPlanGuid = true;
                wchar_t guidStr[64]{};
                StringFromGUID2(targetGuid, guidStr, ARRAYSIZE(guidStr));
                Wh_Log(
                    L"[Power] PowerSetActiveScheme failed for target power plan %s (error %lu). Skipping until settings change.",
                    guidStr, res);
            }
            return;
        }
    }

    if (!targetPresent) {
        if (!IsOnAcPower()) {
            return;
        }
        GUID origOverlay{};
        OverlayEngageResult ovRes = TryEngageBestPerformanceOverlay(origOverlay);
        if (ovRes == OverlayEngageResult::Engaged) {
            std::lock_guard<std::mutex> lock(g_powerSchemeMutex);
            g_originalPowerScheme = origOverlay;
            g_hasOriginalPowerScheme = true;
            g_usedPowerOverlayFallback = true;
            g_pendingOverlayRestoreOnAc.store(false);
            g_isPerformancePlanEngaged.store(true);
            g_engagedPowerPlanGuid = kGuidBestPerformanceOverlay;
            SavePowerSchemeState(origOverlay, kGuidBestPerformanceOverlay,
                                 /*engaged=*/true, /*isOverlay=*/true);
            Wh_Log(
                L"[Power] Target classic power scheme absent on this device; engaged Windows Best Performance overlay.");
            return;
        }
        if (ovRes == OverlayEngageResult::AlreadyActive) {
            return;
        }
        std::lock_guard<std::mutex> lock(g_powerSchemeMutex);
        g_lastFailedPowerPlanGuid = targetGuid;
        g_hasFailedPowerPlanGuid = true;
        wchar_t guidStr[64]{};
        StringFromGUID2(targetGuid, guidStr, ARRAYSIZE(guidStr));
        Wh_Log(
            L"[Power] Target power scheme %s not present and overlay fallback unavailable. Skipping until settings change.",
            guidStr);
        return;
    }

    GUID* pCurrent = nullptr;
    if (PowerGetActiveScheme(nullptr, &pCurrent) == ERROR_SUCCESS && pCurrent) {
        if (IsEqualGUID(*pCurrent, targetGuid)) {
            LocalFree(pCurrent);
            return;
        }

        GUID originalGuid = *pCurrent;
        LocalFree(pCurrent);

        DWORD res = PowerSetActiveScheme(nullptr, &targetGuid);
        std::lock_guard<std::mutex> lock(g_powerSchemeMutex);
        if (res == ERROR_SUCCESS) {
            g_originalPowerScheme = originalGuid;
            g_hasOriginalPowerScheme = true;
            g_usedPowerOverlayFallback = false;
            g_isPerformancePlanEngaged.store(true);
            g_engagedPowerPlanGuid = targetGuid;
            SavePowerSchemeState(g_originalPowerScheme, targetGuid,
                                 /*engaged=*/true, /*isOverlay=*/false);
            wchar_t guidStr[64]{};
            StringFromGUID2(targetGuid, guidStr, ARRAYSIZE(guidStr));
            Wh_Log(
                L"[Power] Switched system power plan to performance plan %s for active foreground workload.",
                guidStr);
        } else {
            g_lastFailedPowerPlanGuid = targetGuid;
            g_hasFailedPowerPlanGuid = true;
            wchar_t guidStr[64]{};
            StringFromGUID2(targetGuid, guidStr, ARRAYSIZE(guidStr));
            Wh_Log(
                L"[Power] PowerSetActiveScheme failed for target power plan %s (error %lu). Skipping until settings change.",
                guidStr, res);
        }
    }
}

static void PowerSchemeWorkerProc() {
    try {
        while (g_powerWorkerRunning.load(std::memory_order_relaxed)) {
            DWORD waitRes = WaitForSingleObject(g_powerWakeEvent, INFINITE);
            if (!g_powerWorkerRunning.load(std::memory_order_relaxed)) {
                break;
            }
            if (waitRes == WAIT_OBJECT_0) {
                bool target =
                    g_desiredPerformancePlan.load(std::memory_order_acquire);
                if (target) {
                    ModSettings settings = GetSettingsSnapshot();
                    EngageTargetPowerScheme(settings.targetPowerPlanGuid);
                } else {
                    RestoreOriginalPowerScheme();
                }
            }
        }
    } catch (...) {
        Wh_Log(L"[Power] PowerSchemeWorkerProc unhandled exception caught.");
    }
}

static void RequestPerformancePlanAsync(bool engage) {
    g_desiredPerformancePlan.store(engage, std::memory_order_release);
    if (g_powerWakeEvent) {
        SetEvent(g_powerWakeEvent);
    }
}

static void CheckAndRecoverCrashedPowerScheme() {
    if (!Wh_GetIntValue(L"HighPerformanceEngaged", 0)) {
        return;
    }

    PowerEngagedOwner owner{};
    if (Wh_GetBinaryValue(L"PowerEngagedOwner", &owner, sizeof(owner)) ==
            sizeof(owner) &&
        IsPowerEngagedOwnerAlive(owner)) {
        // The tool process that engaged the scheme is still actively running
        return;
    }

    GUID savedOriginal{};
    if (Wh_GetBinaryValue(L"OriginalPowerScheme", &savedOriginal,
                          sizeof(savedOriginal)) != sizeof(savedOriginal)) {
        ClearPowerSchemeState();
        return;
    }

    GUID savedEngaged{};
    bool hasSavedEngaged = (Wh_GetBinaryValue(L"EngagedPowerScheme", &savedEngaged,
                                              sizeof(savedEngaged)) == sizeof(savedEngaged));
    bool isOverlay = Wh_GetIntValue(L"PowerSchemeIsOverlay", 0) != 0;

    if (isOverlay) {
        if (!IsOnAcPower()) {
            std::lock_guard<std::mutex> lock(g_powerSchemeMutex);
            g_originalPowerScheme = savedOriginal;
            g_engagedPowerPlanGuid =
                hasSavedEngaged ? savedEngaged : kGuidBestPerformanceOverlay;
            g_hasOriginalPowerScheme = true;
            g_usedPowerOverlayFallback = true;
            g_pendingOverlayRestoreOnAc.store(true);
            Wh_Log(
                L"[Power] Deferring crashed Windows power overlay recovery until AC power returns.");
            return;
        }

        bool shouldRestore = true;
        GUID currentOverlay{};
        if (TryGetConfiguredPowerOverlay(currentOverlay)) {
            if (hasSavedEngaged && !IsEqualGUID(currentOverlay, savedEngaged)) {
                shouldRestore = false;
            }
        }

        if (shouldRestore) {
            DWORD err = ERROR_SUCCESS;
            if (TryRestorePowerOverlay(savedOriginal, &err)) {
                Wh_Log(
                    L"[Power] Recovered and restored original Windows power overlay after previous crash or shutdown.");
            } else {
                Wh_Log(
                    L"[Power] Failed to recover original Windows power overlay after crash (error %lu).",
                    err);
            }
        } else {
            Wh_Log(
                L"[Power] Power overlay recovery: active overlay does not match engaged mode; skipping restore.");
        }
        ClearPowerSchemeState();
        return;
    }

    bool shouldRestore = true;
    GUID* pCurrent = nullptr;
    if (PowerGetActiveScheme(nullptr, &pCurrent) == ERROR_SUCCESS && pCurrent) {
        if (hasSavedEngaged && !IsEqualGUID(*pCurrent, savedEngaged)) {
            // Active plan is no longer the one engaged by the mod (user changed it or switched manually)
            shouldRestore = false;
        }
        LocalFree(pCurrent);
    }

    if (shouldRestore) {
        DWORD res = PowerSetActiveScheme(nullptr, &savedOriginal);
        if (res == ERROR_SUCCESS) {
            Wh_Log(
                L"[Power] Recovered and restored original power scheme after previous crash or shutdown.");
        } else {
            Wh_Log(
                L"[Power] Failed to recover original power scheme after crash (error %lu).",
                res);
        }
    } else {
        Wh_Log(L"[Power] Power scheme recovery: active plan does not match engaged scheme; skipping restore.");
    }
    ClearPowerSchemeState();
}

// Background CPU-throttling state, guarded by g_priorityMutex.
// We hold an open handle for each throttled process to prevent Windows from
// recycling its PID.
struct ThrottledProcessInfo {
    HANDLE hProcess = nullptr;
    DWORD originalPriority = NORMAL_PRIORITY_CLASS;
    ULONG originalIoPriority = IoPriorityNormal;
    ULONG originalMemoryPriority = 5; // MEMORY_PRIORITY_NORMAL
    bool ecoQosApplied = false;
    PROCESS_POWER_THROTTLING_STATE originalPowerState{};
    bool hasOriginalPowerState = false;
    bool cpuSetsApplied = false;
    DWORD staleSampleCount = 0;
};
static std::unordered_map<DWORD, ThrottledProcessInfo>
    g_throttledProcesses; // pid -> info
struct CpuSample {
    ULONGLONG kernelPlusUser100ns = 0;
    std::chrono::steady_clock::time_point sampleTime{};
};
static std::unordered_map<DWORD, CpuSample> g_cpuSamples;
static std::unordered_map<DWORD, CpuSample> g_browserTabCpuSamples;
static std::atomic<int> g_consecutiveEmptyCleanupPasses{0};
static std::atomic<int> g_lastCleanupFreePctX10{1000};

// AI Workload Tracking (Inference Activity Timestamps & Dynamic Classification)
enum class AiClassification : uint8_t {
    Unknown = 0,
    Pending,
    IsAi,
    NotAi,
};

struct AiProcessClassification {
    AiClassification status = AiClassification::Unknown;
    std::chrono::steady_clock::time_point firstSeen{};
    std::chrono::steady_clock::time_point lastEvaluated{};
};

static std::unordered_map<DWORD, AiProcessClassification> g_aiProcessCache;
static std::unordered_map<DWORD, std::chrono::steady_clock::time_point>
    g_aiLastInferenceTime;
// Last known working-set size per AI pid; a meaningful change is used as a
// second "still active" signal alongside CPU usage (see
// UpdateAiProcessActivity).
static std::unordered_map<DWORD, SIZE_T> g_aiLastWorkingSetSize;
static std::unordered_map<DWORD, CpuSample> g_aiCpuSamples;

// Focus / Trim Bookkeeping & Multitasking Tracker
static std::mutex g_focusMapMutex;
static std::unordered_map<DWORD, std::chrono::steady_clock::time_point>
    g_processLastFocusedTime;
static std::unordered_map<DWORD, std::chrono::steady_clock::time_point>
    g_processLastMinimizedTime;
static std::deque<std::chrono::steady_clock::time_point> g_focusSwitchHistory;

// Only touched by the worker thread.
static std::unordered_map<DWORD, std::chrono::steady_clock::time_point>
    g_processLastTrimmed;

// ---------------------------------------------------------------------------
// Window State Map (Forward declaration for Sanctuary & ProBalance)
// ---------------------------------------------------------------------------

struct WindowState {
    bool hasVisibleWindow = false;
    bool hasVisibleNonMinimizedWindow = false;
    bool isMinimized = false;
};

static std::unordered_map<DWORD, WindowState> BuildWindowStateMapCached();

// Game-sweep debounce; touched by the watchdog worker thread.
static DWORD g_lastGameSweepPid = 0;
static std::chrono::steady_clock::time_point g_lastGameSweepTime{};
static std::mutex g_gameSanctuaryMutex;
static DWORD g_gameSanctuaryPid = 0;
static HANDLE g_gameSanctuaryHandle = nullptr;
static FILETIME g_gameSanctuaryCreateTime{};
static std::chrono::steady_clock::time_point g_gameLastForegroundTime{};

static void SetGameSanctuary(DWORD pid) {
    std::lock_guard<std::mutex> lock(g_gameSanctuaryMutex);
    g_gameLastForegroundTime = std::chrono::steady_clock::now();
    if (g_gameSanctuaryPid == pid && g_gameSanctuaryHandle) {
        // Validate that the handle still points to the same process instance
        // by checking both liveness and creation-time signature.
        if (WaitForSingleObject(g_gameSanctuaryHandle, 0) == WAIT_TIMEOUT) {
            FILETIME ct{}, x{}, y{}, z{};
            if (GetProcessTimes(g_gameSanctuaryHandle, &ct, &x, &y, &z) &&
                ct.dwLowDateTime == g_gameSanctuaryCreateTime.dwLowDateTime &&
                ct.dwHighDateTime == g_gameSanctuaryCreateTime.dwHighDateTime) {
                return; // Same PID, same process instance — keep sanctuary.
            }
        }
    }
    if (g_gameSanctuaryHandle) {
        CloseHandle(g_gameSanctuaryHandle);
        g_gameSanctuaryHandle = nullptr;
    }
    g_gameSanctuaryPid = 0;
    g_gameSanctuaryCreateTime = {};
    if (pid == 0) {
        return;
    }
    HANDLE handle = OpenProcess(SYNCHRONIZE | PROCESS_QUERY_LIMITED_INFORMATION,
                                FALSE, pid);
    if (handle && WaitForSingleObject(handle, 0) == WAIT_TIMEOUT) {
        FILETIME ct{}, x{}, y{}, z{};
        if (GetProcessTimes(handle, &ct, &x, &y, &z)) {
            g_gameSanctuaryPid = pid;
            g_gameSanctuaryHandle = handle;
            g_gameSanctuaryCreateTime = ct;
        } else {
            CloseHandle(handle);
        }
    } else if (handle) {
        CloseHandle(handle);
    }
}

static DWORD GetLiveGameSanctuaryPid() {
    std::lock_guard<std::mutex> lock(g_gameSanctuaryMutex);
    if (!g_gameSanctuaryHandle ||
        WaitForSingleObject(g_gameSanctuaryHandle, 0) != WAIT_TIMEOUT) {
        if (g_gameSanctuaryHandle) {
            CloseHandle(g_gameSanctuaryHandle);
            g_gameSanctuaryHandle = nullptr;
        }
        g_gameSanctuaryPid = 0;
        g_gameSanctuaryCreateTime = {};
        return 0;
    }
    // Verify creation-time signature to guard against PID reuse.
    FILETIME ct{}, x{}, y{}, z{};
    if (GetProcessTimes(g_gameSanctuaryHandle, &ct, &x, &y, &z)) {
        if (ct.dwLowDateTime != g_gameSanctuaryCreateTime.dwLowDateTime ||
            ct.dwHighDateTime != g_gameSanctuaryCreateTime.dwHighDateTime) {
            // PID was reused by a different process — clear sanctuary.
            CloseHandle(g_gameSanctuaryHandle);
            g_gameSanctuaryHandle = nullptr;
            g_gameSanctuaryPid = 0;
            g_gameSanctuaryCreateTime = {};
            return 0;
        }
    }
    return g_gameSanctuaryPid;
}

static void ClearGameSanctuary() {
    std::lock_guard<std::mutex> lock(g_gameSanctuaryMutex);
    if (g_gameSanctuaryHandle) {
        CloseHandle(g_gameSanctuaryHandle);
        g_gameSanctuaryHandle = nullptr;
    }
    g_gameSanctuaryPid = 0;
    g_gameSanctuaryCreateTime = {};
    g_gameLastForegroundTime = {};
}

// Returns true when a verified game process is active in foreground,
// or within a configurable Alt-Tab grace period after losing focus.
static bool IsGamingLockdownActive(DWORD fgPid,
                                   std::chrono::steady_clock::time_point now,
                                   int gracePeriodSeconds = 30) {
    DWORD sanctuaryPid = GetLiveGameSanctuaryPid();
    if (sanctuaryPid == 0) {
        return false;
    }
    if (fgPid == sanctuaryPid) {
        std::lock_guard<std::mutex> lock(g_gameSanctuaryMutex);
        g_gameLastForegroundTime = now;
        return true;
    }

    // Check window state of the sanctuary process:
    // If the game window has been minimized or no longer has any visible window,
    // the user explicitly shelved or closed it — release lockdown immediately.
    auto windowStates = BuildWindowStateMapCached();
    auto itWs = windowStates.find(sanctuaryPid);
    if (itWs != windowStates.end() && itWs->second.isMinimized) {
        ClearGameSanctuary();
        return false;
    }
    if (itWs == windowStates.end() || !itWs->second.hasVisibleWindow) {
        ClearGameSanctuary();
        return false;
    }

    // Maintain sanctuary immunity and memory lockdown for configured grace period after Alt-Tab
    // only while the game window remains open / unminimized in the background.
    std::lock_guard<std::mutex> lock(g_gameSanctuaryMutex);
    auto elapsedSec = std::chrono::duration_cast<std::chrono::seconds>(
                          now - g_gameLastForegroundTime)
                          .count();
    if (elapsedSec > static_cast<int64_t>(gracePeriodSeconds)) {
        if (g_gameSanctuaryHandle) {
            CloseHandle(g_gameSanctuaryHandle);
            g_gameSanctuaryHandle = nullptr;
        }
        g_gameSanctuaryPid = 0;
        g_gameSanctuaryCreateTime = {};
        g_gameLastForegroundTime = {};
        return false;
    }
    return true;
}

static std::chrono::steady_clock::time_point g_lastTriggerCleanTime{};
static std::chrono::steady_clock::time_point g_lastIdleCleanTime{};
static bool g_wasIdle = false;

// Tracks elevated or system processes skipped in user session
static std::atomic<DWORD> g_accessDeniedCount{0};

// Dynamic Immunity Cache: remembers PIDs failing OpenProcess with ERROR_ACCESS_DENIED
// (anti-cheat, PPL) to skip redundant query calls.
static std::mutex g_immunitySetMutex;
static std::unordered_set<DWORD> g_accessDeniedImmunitySet;

static bool IsAccessDeniedImmune(DWORD pid) {
    std::lock_guard<std::mutex> lock(g_immunitySetMutex);
    return g_accessDeniedImmunitySet.count(pid) != 0;
}

static void RecordAccessDeniedImmunity(DWORD pid) {
    std::lock_guard<std::mutex> lock(g_immunitySetMutex);
    g_accessDeniedImmunitySet.insert(pid);
}

static void PruneAccessDeniedImmunity(const std::unordered_set<DWORD>& alivePids) {
    std::lock_guard<std::mutex> lock(g_immunitySetMutex);
    for (auto it = g_accessDeniedImmunitySet.begin();
         it != g_accessDeniedImmunitySet.end();) {
        it = (alivePids.count(*it) == 0) ? g_accessDeniedImmunitySet.erase(it)
                                         : std::next(it);
    }
}

// Session stats.
static std::chrono::steady_clock::time_point g_modStartTime{};
static std::atomic<ULONGLONG> g_sessionBytesReclaimed{0};
static std::atomic<DWORDLONG> g_lastCleanAvailPhys{0};
static std::atomic<DWORD> g_sessionCleanupPasses{0};
static std::atomic<DWORD> g_sessionProcessesTrimmedTotal{0};
static std::atomic<DWORD> g_sessionProcessesSoftTrimmedTotal{0};
static std::atomic<DWORD> g_sessionBoostTransitions{0};
static std::atomic<DWORD> g_sessionThrottleTransitions{0};
static std::atomic<ULONGLONG> g_lastResumeTick{0};
static std::atomic<bool> g_resetSamplesRequested{false};

// ---------------------------------------------------------------------------
// Helpers
// ---------------------------------------------------------------------------

template <typename TMap>
static void PruneDeadPids(TMap& map, const std::unordered_set<DWORD>& alivePids) {
    for (auto it = map.begin(); it != map.end();) {
        it = (alivePids.count(it->first) == 0) ? map.erase(it) : std::next(it);
    }
}

static std::wstring ToLower(std::wstring str) {
    std::transform(str.begin(), str.end(), str.begin(), ::towlower);
    return str;
}

static std::wstring Trim(const std::wstring& str) {
    size_t first = str.find_first_not_of(L" \t\r\n");
    if (first == std::wstring::npos)
        return L"";
    size_t last = str.find_last_not_of(L" \t\r\n");
    return str.substr(first, (last - first + 1));
}

static std::vector<std::wstring> ParseProcessList(const std::wstring& input) {
    std::vector<std::wstring> result;
    std::wstring current;
    auto flush = [&]() {
        // NOLINTNEXTLINE(bugprone-unused-local-non-trivial-variable)
        std::wstring trimmed = ToLower(Trim(current));
        if (!trimmed.empty()) {
            result.push_back(trimmed);
        }
        current.clear();
    };
    for (wchar_t c : input) {
        if (c == L',' || c == L'\n' || c == L'\r') {
            flush();
        } else {
            current.push_back(c);
        }
    }
    flush();
    return result;
}

static bool IsOnBatteryPower() {
    SYSTEM_POWER_STATUS sps{};
    if (GetSystemPowerStatus(&sps)) {
        // ACLineStatus == 0: Running on true battery power (not plugged into AC)
        return sps.ACLineStatus == 0;
    }
    return false;
}

static bool IsEnergySaverActive() {
    SYSTEM_POWER_STATUS sps{};
    if (GetSystemPowerStatus(&sps)) {
        // SystemStatusFlag == 1: Windows Battery Saver or Windows 11 24H2 Energy Saver active
        return sps.SystemStatusFlag == 1;
    }
    return false;
}

static void UpdateDynamicPowerPlanState(const ModSettings& settings,
                                        bool inGamingLockdown) {
    if (!settings.enableDynamicPowerPlan || IsOnBatteryPower() ||
        IsEnergySaverActive()) {
        if (g_isPerformancePlanEngaged.load(std::memory_order_relaxed) ||
            (g_pendingOverlayRestoreOnAc.load(std::memory_order_relaxed) &&
             IsOnAcPower())) {
            RequestPerformancePlanAsync(false);
        }
        return;
    }

    bool shouldEngage = inGamingLockdown;
    bool currentlyEngaged =
        g_isPerformancePlanEngaged.load(std::memory_order_relaxed);
    bool pendingOverlayRestore =
        g_pendingOverlayRestoreOnAc.load(std::memory_order_relaxed);

    if (shouldEngage != currentlyEngaged ||
        (!shouldEngage && pendingOverlayRestore)) {
        RequestPerformancePlanAsync(shouldEngage);
    }
}

static DWORD GetWindowProcessIdResolved(HWND hwnd) {
    if (!hwnd)
        return 0;
    DWORD pid = 0;
    GetWindowThreadProcessId(hwnd, &pid);
    if (pid == 0)
        return 0;

    WCHAR className[256];
    if (GetClassNameW(hwnd, className, ARRAYSIZE(className)) > 0) {
        if (wcscmp(className, L"ApplicationFrameWindow") == 0) {
            // 1. Try direct child Windows.UI.Core.CoreWindow lookup
            HWND hCore = FindWindowExW(hwnd, nullptr, L"Windows.UI.Core.CoreWindow", nullptr);
            if (hCore) {
                DWORD corePid = 0;
                GetWindowThreadProcessId(hCore, &corePid);
                if (corePid != 0 && corePid != pid) {
                    return corePid;
                }
            }
            // 2. Direct immediate child window inspect without recursive tree enum
            HWND hChild = FindWindowExW(hwnd, nullptr, nullptr, nullptr);
            while (hChild) {
                DWORD childPid = 0;
                GetWindowThreadProcessId(hChild, &childPid);
                if (childPid != 0 && childPid != pid) {
                    return childPid;
                }
                hChild = FindWindowExW(hwnd, hChild, nullptr, nullptr);
            }
        }
    }
    return pid;
}

static DWORD GetForegroundProcessId() {
    HWND fgWnd = GetForegroundWindow();
    if (!fgWnd)
        return 0;
    return GetWindowProcessIdResolved(fgWnd);
}

static DWORD GetSystemIdleSeconds() {
    LASTINPUTINFO lii;
    lii.cbSize = sizeof(LASTINPUTINFO);
    if (!GetLastInputInfo(&lii))
        return 0;
    DWORD idleMs = GetTickCount() - lii.dwTime;
    return idleMs / 1000;
}

static std::wstring FormatUptime(std::chrono::steady_clock::time_point start,
                                 std::chrono::steady_clock::time_point now) {
    int64_t totalSeconds =
        std::chrono::duration_cast<std::chrono::seconds>(now - start).count();
    if (totalSeconds < 0)
        totalSeconds = 0;
    int64_t hours = totalSeconds / 3600;
    int64_t minutes = (totalSeconds % 3600) / 60;
    int64_t seconds = totalSeconds % 60;

    wchar_t buf[64];
    if (hours > 0) {
        swprintf_s(buf, L"%lldh %lldm", hours, minutes);
    } else if (minutes > 0) {
        swprintf_s(buf, L"%lldm %llds", minutes, seconds);
    } else {
        swprintf_s(buf, L"%llds", seconds);
    }
    return buf;
}

static std::wstring BuildSessionStatsString() {
    auto now = std::chrono::steady_clock::now();
    // NOLINTNEXTLINE(bugprone-unused-local-non-trivial-variable)
    std::wstring uptime = FormatUptime(g_modStartTime, now);
    ULONGLONG reclaimedMb =
        g_sessionBytesReclaimed.load(std::memory_order_relaxed) /
        (1024ULL * 1024ULL);

    wchar_t buf[512];
    swprintf_s(buf, _countof(buf),
               L"SmartOptimizer Session Report\n"
               L"  Uptime: %s\n"
               L"  RAM reclaimed: %llu MB trimmed from working sets (%u passes)\n"
               L"  ProBalance boosts: %u transitions\n"
               L"  Background throttles: %u transitions\n"
               L"  Processes trimmed: %u hard, %u soft deprioritized",
               uptime.c_str(), reclaimedMb,
               g_sessionCleanupPasses.load(std::memory_order_relaxed),
               g_sessionBoostTransitions.load(std::memory_order_relaxed),
               g_sessionThrottleTransitions.load(std::memory_order_relaxed),
               g_sessionProcessesTrimmedTotal.load(std::memory_order_relaxed),
               g_sessionProcessesSoftTrimmedTotal.load(std::memory_order_relaxed));
    return buf;
}

static bool IsInList(const std::wstring& name,
                     const std::vector<std::wstring>& list) {
    for (const auto& item : list) {
        if (name == item)
            return true;
    }
    return false;
}

// Critical OS authentication dialogs excluded from priority modifications.
static bool IsEssentialSystemSecurityProcess(const std::wstring& name) {
    static const std::unordered_set<std::wstring> kEssential = {
        L"explorer.exe", L"dwm.exe", L"sihost.exe", L"taskhostw.exe", L"ctfmon.exe",
        L"logonui.exe", L"lockapp.exe", L"consent.exe", L"credentialuibroker.exe",
        L"smartscreen.exe", L"securityhealthservice.exe", L"securityhealthsystray.exe",
        L"audiodg.exe", L"splwow64.exe", L"printfilterpipelinesvc.exe", L"spoolsv.exe",
        L"wudfhost.exe", L"devicecensus.exe",
        L"tiworker.exe", L"trustedinstaller.exe", L"msiexec.exe",
        L"dismhost.exe", L"dism.exe",
        L"syntpenh.exe", L"syntphelper.exe", L"etdctrl.exe", L"etdcontrol.exe",
        L"alpspad.exe", L"hcontrol.exe"};
    return kEssential.count(ToLower(name)) != 0;
}

static bool IsWindhawkProcess(HANDLE hProcess) {
    static const std::wstring s_windhawkDir = []() {
        WCHAR path[MAX_PATH];
        if (GetModuleFileNameW(nullptr, path, ARRAYSIZE(path)) > 0) {
            WCHAR* pSlash = wcsrchr(path, L'\\');
            if (pSlash) {
                *pSlash = L'\0';
            }
            return ToLower(path);
        }
        return std::wstring();
    }();
    if (s_windhawkDir.empty()) {
        return false;
    }
    WCHAR procPath[MAX_PATH];
    DWORD size = ARRAYSIZE(procPath);
    if (QueryFullProcessImageNameW(hProcess, 0, procPath, &size) && size > 0) {
        std::wstring lowerProc = ToLower(procPath);
        if (lowerProc.starts_with(s_windhawkDir)) {
            return true;
        }
    }
    return false;
}

#ifndef LIST_MODULES_ALL
#define LIST_MODULES_ALL 0x03
#endif

struct ProcessCommandLineUnicodeString {
    USHORT Length = 0;
    USHORT MaximumLength = 0;
    PWSTR Buffer = nullptr;
};

static std::wstring GetProcessCommandLine(HANDLE hProcess) {
    if (!g_pfnNtQueryInformationProcess || !hProcess)
        return {};

    try {
        ULONG returnLength = 0;
        // ProcessCommandLineInformation is 60
        NTSTATUS status = g_pfnNtQueryInformationProcess(
            hProcess, 60, nullptr, 0, &returnLength);

        // ProcessCommandLineInformation query must return STATUS_BUFFER_TOO_SMALL (0xC0000023),
        // STATUS_INFO_LENGTH_MISMATCH (0xC0000004) or STATUS_SUCCESS (0) to indicate a valid length.
        if (status != static_cast<NTSTATUS>(0x00000000) &&
            status != static_cast<NTSTATUS>(0xC0000004L) &&
            status != static_cast<NTSTATUS>(0xC0000023L)) {
            return {};
        }

        // Windows command lines cannot exceed 32,767 characters (~65,534 bytes).
        // Cap returnLength strictly to 128 KB to prevent huge/corrupt allocations.
        if (returnLength == 0 || returnLength > 131072) {
            return {};
        }

        std::vector<BYTE> buffer(returnLength + sizeof(WCHAR) * 2);
        status = g_pfnNtQueryInformationProcess(
            hProcess, 60, buffer.data(), returnLength, &returnLength);
        if (status < 0 || buffer.size() < sizeof(ProcessCommandLineUnicodeString)) {
            return {};
        }

        auto* pus =
            reinterpret_cast<ProcessCommandLineUnicodeString*>(buffer.data());
        if (pus->Length == 0 || pus->Buffer == nullptr || pus->Length > returnLength) {
            return {};
        }

        size_t charCount = pus->Length / sizeof(WCHAR);
        uintptr_t bufStart = reinterpret_cast<uintptr_t>(buffer.data());
        uintptr_t bufEnd = bufStart + buffer.size();
        uintptr_t strStart = reinterpret_cast<uintptr_t>(pus->Buffer);

        if (strStart >= bufStart && strStart <= bufEnd &&
            static_cast<size_t>(bufEnd - strStart) >= pus->Length) {
            return std::wstring(pus->Buffer, charCount);
        }
    } catch (...) {
        return {};
    }
    return {};
}

static bool DoesCommandLineMatchAiMarkers(const std::wstring& cmdline) {
    if (cmdline.empty())
        return false;
    std::wstring lowerCmd = ToLower(cmdline);

    static constexpr std::wstring_view kMarkers[] = {
        L".gguf",
        L".safetensors",
        L".onnx",
        L"--model",
        L"ollama",
        L"comfyui",
        L"vllm",
        L"koboldcpp",
        L"text-generation-webui",
        L"sd-webui",
        L"diffusers",
        L"llama_cpp",
        L"transformers",
        L"stable-diffusion"};

    for (const auto& marker : kMarkers) {
        if (lowerCmd.find(marker) != std::wstring::npos)
            return true;
    }
    return false;
}

static bool IsKnownHeavyElectronApp(const std::wstring& name) {
    static const std::unordered_set<std::wstring> kElectronApps = {
        L"discord.exe", L"slack.exe", L"teams.exe", L"telegram.exe",
        L"whatsapp.exe", L"signal.exe", L"skype.exe", L"spotify.exe",
        L"code.exe", L"steamwebhelper.exe", L"antigravity.exe"};
    return kElectronApps.count(ToLower(name)) != 0;
}

static bool IsKnownBrowserProcessName(const std::wstring& name) {
    static const std::unordered_set<std::wstring> kBrowsers = {
        L"zen.exe", L"firefox.exe", L"chrome.exe", L"msedge.exe",
        L"brave.exe", L"opera.exe", L"vivaldi.exe", L"waterfox.exe",
        L"librewolf.exe", L"floorp.exe"};
    return kBrowsers.count(ToLower(name)) != 0;
}

static bool IsKnownMediaPlayerOrIde(const std::wstring& name) {
    static const std::unordered_set<std::wstring> kApps = {
        L"vlc.exe", L"mpv.exe", L"mpc-hc64.exe", L"mpc-be64.exe",
        L"potplayermini64.exe", L"devenv.exe", L"rider64.exe", L"idea64.exe"};
    return kApps.count(ToLower(name)) != 0;
}

static bool IsCompilerOrLspProcessName(const std::wstring& name) {
    static const std::unordered_set<std::wstring> kBuild = {
        L"cl.exe", L"clang++.exe", L"clang.exe", L"clangd.exe",
        L"rustc.exe", L"rust-analyzer.exe", L"cargo.exe", L"lld-link.exe",
        L"link.exe", L"gcc.exe", L"g++.exe", L"ninja.exe", L"msbuild.exe"};
    return kBuild.count(ToLower(name)) != 0;
}

static bool IsTerminalHostProcessName(const std::wstring& name) {
    static const std::unordered_set<std::wstring> kTerms = {
        L"cmd.exe", L"powershell.exe", L"pwsh.exe", L"windowsterminal.exe",
        L"conhost.exe"};
    return kTerms.count(ToLower(name)) != 0;
}

// Immutable per-process identity cache keyed by (PID, CreationTime) to avoid repeated
// NtQueryInformationProcess / EnumProcessModulesEx calls and prevent PID-reuse TOCTOU.
struct ProcessIdentityEntry {
    uint64_t creationTime = 0;
    std::wstring commandLine;
    bool hasCommandLine = false;
    bool has3dModuleChecked = false;
    bool has3dModule = false;
    std::chrono::steady_clock::time_point has3dModuleCheckedTime{};
};

static std::mutex g_identityCacheMutex;
static std::unordered_map<DWORD, ProcessIdentityEntry> g_identityCache;

static uint64_t GetProcessCreationTimeU64(HANDLE hProc) {
    if (!hProc) {
        return 0;
    }
    FILETIME ct{}, et{}, kt{}, ut{};
    if (!GetProcessTimes(hProc, &ct, &et, &kt, &ut)) {
        return 0;
    }
    ULARGE_INTEGER uli{};
    uli.LowPart = ct.dwLowDateTime;
    uli.HighPart = ct.dwHighDateTime;
    return uli.QuadPart;
}

static std::wstring GetProcessCommandLineCached(DWORD pid, HANDLE hProc) {
    if (!hProc) {
        return {};
    }
    uint64_t ct = GetProcessCreationTimeU64(hProc);
    if (ct != 0) {
        std::lock_guard<std::mutex> lock(g_identityCacheMutex);
        auto it = g_identityCache.find(pid);
        if (it != g_identityCache.end() && it->second.creationTime == ct &&
            it->second.hasCommandLine) {
            return it->second.commandLine;
        }
    }
    std::wstring cmd = GetProcessCommandLine(hProc);
    if (ct != 0) {
        std::lock_guard<std::mutex> lock(g_identityCacheMutex);
        auto& entry = g_identityCache[pid];
        if (entry.creationTime != ct) {
            entry = {};
            entry.creationTime = ct;
        }
        entry.commandLine = cmd;
        entry.hasCommandLine = true;
    }
    return cmd;
}

// Returns std::nullopt when modules cannot be enumerated (e.g. 32-bit Windhawk 1.x
// querying a 64-bit process, access denied, or API failure). Unknown results are not cached.
static std::optional<bool> DoesProcessLoad3dGraphicsModules(DWORD pid) {
    if (pid == 0 || IsAccessDeniedImmune(pid)) {
        return std::nullopt;
    }
    HANDLE hQuery = OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION, FALSE, pid);
    if (!hQuery) {
        if (GetLastError() == ERROR_ACCESS_DENIED) {
            RecordAccessDeniedImmunity(pid);
        }
        return std::nullopt;
    }
    uint64_t ct = GetProcessCreationTimeU64(hQuery);
    CloseHandle(hQuery);

    auto now = std::chrono::steady_clock::now();
    if (ct != 0) {
        std::lock_guard<std::mutex> lock(g_identityCacheMutex);
        auto it = g_identityCache.find(pid);
        if (it != g_identityCache.end() && it->second.creationTime == ct &&
            it->second.has3dModuleChecked) {
            if (it->second.has3dModule) {
                return true;
            }
            if ((now - it->second.has3dModuleCheckedTime) <
                std::chrono::seconds(60)) {
                return false;
            }
        }
    }

    static const bool isSelfWow64 = []() {
        BOOL wow64 = FALSE;
        return (IsWow64Process(GetCurrentProcess(), &wow64) && wow64);
    }();

    HANDLE hModProc = OpenProcess(PROCESS_QUERY_INFORMATION | PROCESS_VM_READ, FALSE, pid);
    if (!hModProc) {
        if (GetLastError() == ERROR_ACCESS_DENIED) {
            RecordAccessDeniedImmunity(pid);
        }
        return std::nullopt;
    }

    if (isSelfWow64) {
        BOOL targetWow64 = FALSE;
        if (!IsWow64Process(hModProc, &targetWow64) || !targetWow64) {
            CloseHandle(hModProc);
            return std::nullopt;
        }
    }

    HMODULE hMods[256];
    DWORD cbNeeded = 0;
    if (!EnumProcessModulesEx(hModProc, hMods, sizeof(hMods), &cbNeeded,
                              LIST_MODULES_ALL)) {
        CloseHandle(hModProc);
        return std::nullopt;
    }

    bool found3d = false;
    DWORD count = (std::min)(static_cast<DWORD>(cbNeeded / sizeof(HMODULE)),
                             static_cast<DWORD>(ARRAYSIZE(hMods)));
    for (DWORD i = 0; i < count; ++i) {
        wchar_t modName[MAX_PATH]{};
        if (GetModuleBaseNameW(hModProc, hMods[i], modName,
                               ARRAYSIZE(modName))) {
            std::wstring lower = ToLower(modName);
            if (lower == L"dxgi.dll" || lower == L"d3d11.dll" ||
                lower == L"d3d12.dll" || lower == L"vulkan-1.dll" ||
                lower == L"opengl32.dll" || lower == L"d3d9.dll") {
                found3d = true;
                break;
            }
        }
    }
    CloseHandle(hModProc);

    if (ct != 0) {
        std::lock_guard<std::mutex> lock(g_identityCacheMutex);
        auto& entry = g_identityCache[pid];
        if (entry.creationTime != ct) {
            entry = {};
            entry.creationTime = ct;
        }
        entry.has3dModule = found3d;
        entry.has3dModuleChecked = true;
        entry.has3dModuleCheckedTime = now;
    }
    return found3d;
}

static void PruneIdentityCache(const std::unordered_set<DWORD>& alivePids) {
    std::lock_guard<std::mutex> lock(g_identityCacheMutex);
    for (auto it = g_identityCache.begin(); it != g_identityCache.end();) {
        if (alivePids.count(it->first) == 0) {
            it = g_identityCache.erase(it);
        } else {
            ++it;
        }
    }
}

static bool IsWebOrElectronRuntime(DWORD pid, HANDLE hProc, const std::wstring& name) {
    if (IsKnownHeavyElectronApp(name)) {
        return true;
    }
    if (hProc) {
        std::wstring cmd = GetProcessCommandLineCached(pid, hProc);
        if (!cmd.empty()) {
            std::wstring lower = ToLower(cmd);
            if (lower.find(L"--type=renderer") != std::wstring::npos ||
                lower.find(L"--type=gpu-process") != std::wstring::npos ||
                lower.find(L"--type=utility") != std::wstring::npos ||
                lower.find(L"-contentproc") != std::wstring::npos) {
                return true;
            }
        }
    }
    return false;
}

static std::mutex g_rendererActivityMutex;
static std::unordered_map<DWORD, std::chrono::steady_clock::time_point>
    g_rendererLastActiveTime;

static bool IsBrowserRendererCommandLine(const std::wstring& cmd) {
    if (cmd.empty()) {
        return false;
    }
    std::wstring lower = ToLower(cmd);
    return (lower.find(L"--type=renderer") != std::wstring::npos ||
            lower.find(L"-contentproc") != std::wstring::npos);
}

static bool IsMediaWorkerCommandLine(const std::wstring& cmd) {
    if (cmd.empty()) {
        return false;
    }
    std::wstring lower = ToLower(cmd);
    return (lower.find(L"--utility-sub-type=audio") != std::wstring::npos ||
            lower.find(L"--type=renderer") != std::wstring::npos ||
            lower.find(L"-contentproc") != std::wstring::npos);
}

static bool DoesProcessLoadAiModules(HANDLE hProcess) {
    // Under 32-bit WOW64 (Windhawk 1.x), EnumProcessModulesEx fails with ERROR_PARTIAL_COPY
    // on 64-bit processes. Skip module inspection if the tool process is WOW64 and the target is 64-bit.
    static const bool isSelfWow64 = []() {
        BOOL wow64 = FALSE;
        return (IsWow64Process(GetCurrentProcess(), &wow64) && wow64);
    }();

    if (isSelfWow64) {
        BOOL targetWow64 = FALSE;
        if (!IsWow64Process(hProcess, &targetWow64) || !targetWow64) {
            return false;
        }
    }

    HMODULE hMods[256];
    DWORD cbNeeded = 0;
    if (!EnumProcessModulesEx(hProcess, hMods, sizeof(hMods), &cbNeeded,
                              LIST_MODULES_ALL)) {
        return false;
    }

    DWORD count = cbNeeded / sizeof(HMODULE);
    if (count > static_cast<DWORD>(std::size(hMods))) {
        count = static_cast<DWORD>(std::size(hMods));
    }

    WCHAR modName[MAX_PATH];
    for (DWORD i = 0; i < count; ++i) {
        if (hMods[i] == nullptr)
            continue;
        DWORD len = GetModuleBaseNameW(hProcess, hMods[i], modName,
                                       static_cast<DWORD>(std::size(modName)));
        if (len == 0)
            continue;

        for (DWORD j = 0; j < len; ++j) {
            modName[j] = static_cast<WCHAR>(::towlower(modName[j]));
        }
        std::wstring_view sv(modName, len);

        if (sv.find(L"ggml") != std::wstring_view::npos ||
            sv.find(L"llama") != std::wstring_view::npos ||
            sv.find(L"cublas") != std::wstring_view::npos ||
            sv.find(L"cudart") != std::wstring_view::npos ||
            sv.find(L"cudnn") != std::wstring_view::npos ||
            sv.find(L"onnxruntime") != std::wstring_view::npos ||
            sv.find(L"torch") != std::wstring_view::npos ||
            sv.find(L"libtorch") != std::wstring_view::npos ||
            sv.find(L"c10_cuda") != std::wstring_view::npos ||
            sv.find(L"amdhip") != std::wstring_view::npos ||
            sv.find(L"rocblas") != std::wstring_view::npos ||
            sv.find(L"openvino") != std::wstring_view::npos) {
            return true;
        }
    }
    return false;
}

static uint64_t GetProcessAgeSeconds(HANDLE hProcess) {
    FILETIME ftCreation{}, ftExit{}, ftKernel{}, ftUser{};
    if (!GetProcessTimes(hProcess, &ftCreation, &ftExit, &ftKernel, &ftUser))
        return 0;

    ULARGE_INTEGER ulCreation{};
    ulCreation.LowPart = ftCreation.dwLowDateTime;
    ulCreation.HighPart = ftCreation.dwHighDateTime;

    FILETIME ftNow{};
    GetSystemTimeAsFileTime(&ftNow);
    ULARGE_INTEGER ulNow{};
    ulNow.LowPart = ftNow.dwLowDateTime;
    ulNow.HighPart = ftNow.dwHighDateTime;

    if (ulNow.QuadPart > ulCreation.QuadPart) {
        return (ulNow.QuadPart - ulCreation.QuadPart) / 10000000ULL;
    }
    return 0;
}

// ---------------------------------------------------------------------------
// Dynamic AI & Tensor Workload Detection
// ---------------------------------------------------------------------------

static bool IsAiProcess(DWORD pid,
                        const std::wstring& name,
                        const ModSettings& settings) {
    if (!settings.enableSmartAiOptimization || pid <= 4)
        return false;

    if (IsInList(name, settings.excludedProcesses) ||
        IsEssentialSystemSecurityProcess(name)) {
        return false;
    }

    if (IsInList(name, settings.customAiProcesses))
        return true;

    auto now = std::chrono::steady_clock::now();
    auto itCache = g_aiProcessCache.find(pid);
    if (itCache != g_aiProcessCache.end()) {
        if (itCache->second.status == AiClassification::IsAi) {
            auto elapsed = std::chrono::duration_cast<std::chrono::seconds>(
                               now - itCache->second.lastEvaluated)
                               .count();
            if (elapsed < 300) {
                return true;
            }
        }
        if (itCache->second.status == AiClassification::NotAi) {
            auto elapsed = std::chrono::duration_cast<std::chrono::seconds>(
                               now - itCache->second.lastEvaluated)
                               .count();
            int64_t ttl = 60 + static_cast<int64_t>(pid % 15);
            if (elapsed < ttl)
                return false;
        }
        if (itCache->second.status == AiClassification::Pending) {
            auto elapsed = std::chrono::duration_cast<std::chrono::seconds>(
                               now - itCache->second.lastEvaluated)
                               .count();
            if (elapsed < 5)
                return false;
        }
    }

    auto firstSeen = (itCache != g_aiProcessCache.end())
                         ? itCache->second.firstSeen
                         : now;

    // Check loaded tensor modules first (requires VM read) — respect access-denied immunity first
    if (IsAccessDeniedImmune(pid)) {
        return false;
    }
    HANDLE hProcess =
        OpenProcess(PROCESS_QUERY_INFORMATION | PROCESS_VM_READ, FALSE, pid);
    if (hProcess) {
        if (DoesProcessLoadAiModules(hProcess)) {
            g_aiProcessCache[pid] = {AiClassification::IsAi, firstSeen, now};
            CloseHandle(hProcess);
            return true;
        }
        CloseHandle(hProcess);
    } else if (GetLastError() == ERROR_ACCESS_DENIED) {
        RecordAccessDeniedImmunity(pid);
        return false;
    }

    // Fallback: command-line arguments and startup age via query-limited handle
    hProcess = OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION, FALSE, pid);
    if (hProcess) {
        if (DoesCommandLineMatchAiMarkers(GetProcessCommandLine(hProcess))) {
            g_aiProcessCache[pid] = {AiClassification::IsAi, firstSeen, now};
            CloseHandle(hProcess);
            return true;
        }

        uint64_t age = GetProcessAgeSeconds(hProcess);
        CloseHandle(hProcess);

        if (age < 5) {
            g_aiProcessCache[pid] = {AiClassification::Pending, firstSeen, now};
            return false;
        }

        g_aiProcessCache[pid] = {AiClassification::NotAi, firstSeen, now};
        return false;
    }

    return false;
}

// ---------------------------------------------------------------------------
// Generic Process Classification (name-list independent)
// ---------------------------------------------------------------------------

// Checks if PID belongs to the interactive user session, excluding session-0 services.
static bool IsInteractiveSessionProcess(DWORD pid) {
    static const DWORD ourSessionId = [] {
        DWORD sid = 0;
        ProcessIdToSessionId(GetCurrentProcessId(), &sid);
        return sid;
    }();
    DWORD sid = 0;
    if (!ProcessIdToSessionId(pid, &sid))
        return false;
    return sid == ourSessionId;
}

// Packaged (UWP/MSIX) apps are managed by Windows PLM and excluded from throttling.
static bool IsPackagedApp(HANDLE hProcess) {
    UINT32 len = 0;
    LONG rc = GetPackageFullName(hProcess, &len, nullptr);
    return rc != APPMODEL_ERROR_NO_PACKAGE && len > 0;
}

// ---------------------------------------------------------------------------
// Process Classification & Bounded O(1) Cache
// ---------------------------------------------------------------------------

enum class ProcessClass : uint8_t {
    Unknown = 0,
    System,
    Packaged,
    AiEngine,
    UserApp
};

struct ProcessClassEntry {
    ProcessClass cls = ProcessClass::Unknown;
    std::chrono::steady_clock::time_point cachedAt{};
};

static std::mutex g_classifyCacheMutex;
static std::unordered_map<DWORD, ProcessClassEntry> g_processClassCache;
static constexpr auto kClassifyCacheTtl = std::chrono::seconds(60);

static bool IsPackagedAppCached(DWORD pid, HANDLE hProcess) {
    if (!hProcess) {
        return false;
    }
    auto now = std::chrono::steady_clock::now();
    {
        std::lock_guard<std::mutex> lock(g_classifyCacheMutex);
        auto it = g_processClassCache.find(pid);
        if (it != g_processClassCache.end() &&
            (now - it->second.cachedAt) < kClassifyCacheTtl) {
            if (it->second.cls == ProcessClass::Packaged) {
                return true;
            }
            if (it->second.cls == ProcessClass::System ||
                it->second.cls == ProcessClass::AiEngine) {
                return false;
            }
        }
    }

    bool isPkg = IsPackagedApp(hProcess);
    {
        std::lock_guard<std::mutex> lock(g_classifyCacheMutex);
        if (g_processClassCache.size() >= 512) {
            g_processClassCache.clear();
        }
        auto& entry = g_processClassCache[pid];
        entry.cachedAt = now;
        if (isPkg) {
            entry.cls = ProcessClass::Packaged;
        } else if (entry.cls == ProcessClass::Unknown) {
            entry.cls = ProcessClass::UserApp;
        }
    }
    return isPkg;
}

static void PruneClassifyCache(const std::unordered_set<DWORD>& alivePids) {
    std::lock_guard<std::mutex> lock(g_classifyCacheMutex);
    for (auto it = g_processClassCache.begin(); it != g_processClassCache.end();) {
        it = (alivePids.count(it->first) == 0) ? g_processClassCache.erase(it)
                                               : std::next(it);
    }
}

// ---------------------------------------------------------------------------
// Multitasking vs Immersion Tracker
// ---------------------------------------------------------------------------

static void RecordFocusSwitch(DWORD pid) {
    auto now = std::chrono::steady_clock::now();
    std::lock_guard<std::mutex> lock(g_focusMapMutex);
    g_processLastFocusedTime[pid] = now;
    g_focusSwitchHistory.push_back(now);

    while (!g_focusSwitchHistory.empty()) {
        auto diff = std::chrono::duration_cast<std::chrono::seconds>(
                        now - g_focusSwitchHistory.front())
                        .count();
        if (diff > 60 || g_focusSwitchHistory.size() > 500) {
            g_focusSwitchHistory.pop_front();
        } else {
            break;
        }
    }
}

static bool IsActiveMultiTaskingMode() {
    auto now = std::chrono::steady_clock::now();
    std::lock_guard<std::mutex> lock(g_focusMapMutex);
    // Re-validate the 60s window here too: RecordFocusSwitch() only prunes
    // on a NEW switch, so stale entries would otherwise linger forever.
    while (!g_focusSwitchHistory.empty()) {
        auto diff = std::chrono::duration_cast<std::chrono::seconds>(
                        now - g_focusSwitchHistory.front())
                        .count();
        if (diff > 60 || g_focusSwitchHistory.size() > 500) {
            g_focusSwitchHistory.pop_front();
        } else {
            break;
        }
    }
    return g_focusSwitchHistory.size() >= 3;
}

// ---------------------------------------------------------------------------
// Audio Session Shield (WASAPI Real-Time Protection)
// ---------------------------------------------------------------------------

static std::wstring GetProcessNameByPid(DWORD pid);

static bool IsWallpaperEngineProcess(const std::wstring& name) {
    static const std::unordered_set<std::wstring> kWallpaperProcs = {
        L"wallpaper32.exe", L"wallpaper64.exe",
        L"webwallpaper32.exe", L"webwallpaper64.exe",
        L"ui32.exe"};
    return kWallpaperProcs.count(name) != 0;
}

#ifndef __IAudioMeterInformation_INTERFACE_DEFINED__
#define __IAudioMeterInformation_INTERFACE_DEFINED__
static constexpr IID IID_IAudioMeterInformation = {
    0xC02216F6,
    0x8C67,
    0x4B5B,
    {0x9D, 0x00, 0xD0, 0x08, 0xE7, 0x3E, 0x00, 0x64}};

struct IAudioMeterInformation : public IUnknown {
    virtual HRESULT STDMETHODCALLTYPE GetPeakValue(float* pfPeak) = 0;
    virtual HRESULT STDMETHODCALLTYPE GetMeteringChannelCount(UINT* pnChannelCount) = 0;
    virtual HRESULT STDMETHODCALLTYPE GetChannelsPeakValues(UINT32 u32ChannelCount, float* afPeakValues) = 0;
    virtual HRESULT STDMETHODCALLTYPE QueryHardwareSupport(DWORD* pdwHardwareSupportMask) = 0;
};
#endif

static void ScanDeviceAudioSessions(IMMDevice* pDevice,
                                    std::unordered_set<DWORD>& audioPids) {
    if (!pDevice)
        return;
    IAudioSessionManager2* pSessionManager = nullptr;
    HRESULT hr =
        pDevice->Activate(__uuidof(IAudioSessionManager2), CLSCTX_ALL, nullptr,
                          reinterpret_cast<void**>(&pSessionManager));
    if (SUCCEEDED(hr) && pSessionManager) {
        IAudioSessionEnumerator* pSessionList = nullptr;
        hr = pSessionManager->GetSessionEnumerator(&pSessionList);
        if (SUCCEEDED(hr) && pSessionList) {
            int count = 0;
            pSessionList->GetCount(&count);
            for (int i = 0; i < count; i++) {
                IAudioSessionControl* pSessionControl = nullptr;
                if (SUCCEEDED(pSessionList->GetSession(i, &pSessionControl)) &&
                    pSessionControl) {
                    AudioSessionState state = AudioSessionStateInactive;
                    if (SUCCEEDED(pSessionControl->GetState(&state)) &&
                        state == AudioSessionStateActive) {
                        // Check if session is muted or master volume is silent
                        ISimpleAudioVolume* pSimpleVol = nullptr;
                        if (SUCCEEDED(pSessionControl->QueryInterface(
                                __uuidof(ISimpleAudioVolume),
                                reinterpret_cast<void**>(&pSimpleVol))) &&
                            pSimpleVol) {
                            BOOL isMuted = FALSE;
                            float masterVol = 1.0f;
                            bool muted = (SUCCEEDED(pSimpleVol->GetMute(&isMuted)) && isMuted);
                            bool silent = (SUCCEEDED(pSimpleVol->GetMasterVolume(&masterVol)) && masterVol <= 0.0001f);
                            pSimpleVol->Release();
                            if (muted || silent) {
                                pSessionControl->Release();
                                continue;
                            }
                        }

                        // Discard silent or dormant audio sessions holding an open stream with no audible output
                        IAudioMeterInformation* pMeter = nullptr;
                        if (SUCCEEDED(pSessionControl->QueryInterface(
                                IID_IAudioMeterInformation,
                                reinterpret_cast<void**>(&pMeter))) &&
                            pMeter) {
                            float peak = 0.0f;
                            HRESULT hrPeak = pMeter->GetPeakValue(&peak);
                            pMeter->Release();
                            if (SUCCEEDED(hrPeak) && peak <= 0.0005f) {
                                pSessionControl->Release();
                                continue;
                            }
                        }

                        IAudioSessionControl2* pControl2 = nullptr;
                        if (SUCCEEDED(pSessionControl->QueryInterface(
                                __uuidof(IAudioSessionControl2),
                                reinterpret_cast<void**>(&pControl2))) &&
                            pControl2) {
                            DWORD pid = 0;
                            if (SUCCEEDED(pControl2->GetProcessId(&pid)) && pid != 0) {
                                if (!IsWallpaperEngineProcess(GetProcessNameByPid(pid))) {
                                    audioPids.insert(pid);
                                }
                            }
                            pControl2->Release();
                        }
                    }
                    pSessionControl->Release();
                }
            }
            pSessionList->Release();
        }
        pSessionManager->Release();
    }
}

static std::unordered_set<DWORD> GetActiveAudioProcessIdsFallback() {
    std::unordered_set<DWORD> audioPids;

    bool weInitializedCom = false;
    HRESULT hrCom = CoInitializeEx(nullptr, COINIT_MULTITHREADED);
    if (SUCCEEDED(hrCom)) {
        weInitializedCom = true;
    }

    IMMDeviceEnumerator* pEnumerator = nullptr;
    HRESULT hr = CoCreateInstance(__uuidof(MMDeviceEnumerator), nullptr,
                                  CLSCTX_ALL, __uuidof(IMMDeviceEnumerator),
                                  reinterpret_cast<void**>(&pEnumerator));
    if (SUCCEEDED(hr) && pEnumerator) {
        // 1. Enumerate all active audio render endpoints (headphones, speakers, virtual channels)
        IMMDeviceCollection* pRenderCollection = nullptr;
        hr = pEnumerator->EnumAudioEndpoints(eRender, DEVICE_STATE_ACTIVE, &pRenderCollection);
        if (SUCCEEDED(hr) && pRenderCollection) {
            UINT devCount = 0;
            pRenderCollection->GetCount(&devCount);
            for (UINT i = 0; i < devCount; ++i) {
                IMMDevice* pDevice = nullptr;
                if (SUCCEEDED(pRenderCollection->Item(i, &pDevice)) && pDevice) {
                    ScanDeviceAudioSessions(pDevice, audioPids);
                    pDevice->Release();
                }
            }
            pRenderCollection->Release();
        }

        // 2. Enumerate all active audio capture endpoints (microphones, line-in, headsets)
        IMMDeviceCollection* pCaptureCollection = nullptr;
        hr = pEnumerator->EnumAudioEndpoints(eCapture, DEVICE_STATE_ACTIVE, &pCaptureCollection);
        if (SUCCEEDED(hr) && pCaptureCollection) {
            UINT devCount = 0;
            pCaptureCollection->GetCount(&devCount);
            for (UINT i = 0; i < devCount; ++i) {
                IMMDevice* pDevice = nullptr;
                if (SUCCEEDED(pCaptureCollection->Item(i, &pDevice)) && pDevice) {
                    ScanDeviceAudioSessions(pDevice, audioPids);
                    pDevice->Release();
                }
            }
            pCaptureCollection->Release();
        }

        pEnumerator->Release();
    }

    if (weInitializedCom) {
        CoUninitialize();
    }

    return audioPids;
}

static std::wstring GetProcessNameByPid(DWORD pid);

// Event-driven WASAPI audio session monitor (IMMNotificationClient +
// IAudioSessionNotification + IAudioSessionEvents). Eliminates 1500 ms endpoint
// polling while keeping all COM calls strictly outside m_mutex.
class WasapiAudioMonitor {
  public:
    bool Start() {
        if (m_started.exchange(true, std::memory_order_acq_rel)) {
            return true;
        }

        IMMDeviceEnumerator* pEnum = nullptr;
        HRESULT hr = CoCreateInstance(__uuidof(MMDeviceEnumerator), nullptr,
                                      CLSCTX_ALL, __uuidof(IMMDeviceEnumerator),
                                      reinterpret_cast<void**>(&pEnum));
        if (FAILED(hr) || !pEnum) {
            m_started.store(false, std::memory_order_release);
            return false;
        }

        auto* devClient = new (std::nothrow) DeviceNotificationClient(this);
        if (!devClient) {
            pEnum->Release();
            m_started.store(false, std::memory_order_release);
            return false;
        }

        pEnum->RegisterEndpointNotificationCallback(devClient);
        {
            std::lock_guard<std::mutex> lock(m_mutex);
            m_pEnumerator = pEnum;
            m_pDeviceClient = devClient;
        }

        RescanAllEndpoints();
        return true;
    }

    void Stop() {
        if (!m_started.exchange(false, std::memory_order_acq_rel)) {
            return;
        }
        ClearAllSubscriptions();

        IMMDeviceEnumerator* pEnum = nullptr;
        DeviceNotificationClient* devClient = nullptr;
        {
            std::lock_guard<std::mutex> lock(m_mutex);
            pEnum = m_pEnumerator;
            m_pEnumerator = nullptr;
            devClient = m_pDeviceClient;
            m_pDeviceClient = nullptr;
        }
        if (pEnum && devClient) {
            pEnum->UnregisterEndpointNotificationCallback(devClient);
        }
        if (devClient) {
            devClient->DetachOwner();
            devClient->Release();
        }
        if (pEnum) {
            pEnum->Release();
        }
    }

    bool IsRunning() const {
        return m_started.load(std::memory_order_acquire);
    }

    bool ConsumeDeferredWake() {
        return m_wakeDeferred.exchange(false, std::memory_order_acq_rel);
    }

    void ProcessPendingEvents() {
        if (!m_started.load(std::memory_order_acquire)) {
            return;
        }
        if (m_needsRescan.exchange(false, std::memory_order_acq_rel)) {
            RescanAllEndpoints();
            return;
        }

        // 1. Drain sessions queued by OnSessionCreated (all COM registration runs on worker thread)
        std::vector<IAudioSessionControl*> pending;
        {
            std::lock_guard<std::mutex> lock(m_mutex);
            pending.swap(m_pendingAttach);
        }
        for (IAudioSessionControl* pCtrl : pending) {
            if (pCtrl) {
                if (m_started.load(std::memory_order_acquire)) {
                    AttachSession(pCtrl);
                }
                pCtrl->Release();
            }
        }

        // 2. Drain sessions marked expired/disconnected by callbacks (all Unregister/Release on worker)
        if (m_hasExpired.exchange(false, std::memory_order_acq_rel)) {
            std::vector<TrackedSession> expiredSessions;
            {
                std::lock_guard<std::mutex> lock(m_mutex);
                for (auto it = m_sessions.begin(); it != m_sessions.end();) {
                    if (it->expired) {
                        expiredSessions.push_back(*it);
                        it = m_sessions.erase(it);
                    } else {
                        ++it;
                    }
                }
            }
            for (auto& s : expiredSessions) {
                if (s.pControl && s.pEvents) {
                    s.pControl->UnregisterAudioSessionNotification(s.pEvents);
                }
                if (s.pEvents) {
                    s.pEvents->DetachOwner();
                    s.pEvents->Release();
                }
                if (s.pMeter) {
                    s.pMeter->Release();
                }
                if (s.pControl) {
                    s.pControl->Release();
                }
            }
        }
    }

    std::unordered_set<DWORD> GetActiveAudiblePids() {
        ProcessPendingEvents();

        // Snapshot active, non-muted, non-expired sessions under lock, then verify peak outside lock
        struct Candidate {
            DWORD pid = 0;
            IAudioMeterInformation* pMeter = nullptr;
        };
        std::vector<Candidate> candidates;
        {
            std::lock_guard<std::mutex> lock(m_mutex);
            candidates.reserve(m_sessions.size());
            for (const auto& s : m_sessions) {
                if (!s.expired && s.active && !s.muted && s.volume > 0.0001f && s.pid != 0) {
                    if (s.pMeter) {
                        s.pMeter->AddRef();
                    }
                    candidates.push_back({s.pid, s.pMeter});
                }
            }
        }

        std::unordered_set<DWORD> result;
        for (auto& c : candidates) {
            bool audible = true;
            if (c.pMeter) {
                float peak = 0.0f;
                HRESULT hrPeak = c.pMeter->GetPeakValue(&peak);
                if (FAILED(hrPeak) || peak <= 0.0005f) {
                    audible = false;
                }
                c.pMeter->Release();
            }
            if (audible && !IsWallpaperEngineProcess(GetProcessNameByPid(c.pid))) {
                result.insert(c.pid);
            }
        }
        return result;
    }

  private:
    class SessionEventsListener;
    class SessionNotificationListener;

    struct TrackedSession {
        IAudioSessionControl* pControl = nullptr;
        IAudioMeterInformation* pMeter = nullptr;
        SessionEventsListener* pEvents = nullptr;
        DWORD pid = 0;
        bool active = false;
        bool muted = false;
        float volume = 1.0f;
        bool expired = false;
    };

    struct TrackedManager {
        IAudioSessionManager2* pManager = nullptr;
        SessionNotificationListener* pNotification = nullptr;
    };

    class SessionEventsListener final : public IAudioSessionEvents {
      public:
        SessionEventsListener(WasapiAudioMonitor* owner, IAudioSessionControl* key)
            : m_owner(owner), m_key(key) {}

        ULONG STDMETHODCALLTYPE AddRef() override {
            return static_cast<ULONG>(InterlockedIncrement(&m_ref));
        }
        ULONG STDMETHODCALLTYPE Release() override {
            ULONG r = static_cast<ULONG>(InterlockedDecrement(&m_ref));
            if (r == 0) {
                delete this;
            }
            return r;
        }
        HRESULT STDMETHODCALLTYPE QueryInterface(REFIID riid, void** ppv) override {
            if (!ppv) {
                return E_POINTER;
            }
            if (riid == __uuidof(IUnknown) || riid == __uuidof(IAudioSessionEvents)) {
                *ppv = static_cast<IAudioSessionEvents*>(this);
                AddRef();
                return S_OK;
            }
            *ppv = nullptr;
            return E_NOINTERFACE;
        }

        HRESULT STDMETHODCALLTYPE OnDisplayNameChanged(LPCWSTR, LPCGUID) override {
            return S_OK;
        }
        HRESULT STDMETHODCALLTYPE OnIconPathChanged(LPCWSTR, LPCGUID) override {
            return S_OK;
        }
        HRESULT STDMETHODCALLTYPE OnSimpleVolumeChanged(float NewVolume, BOOL NewMute,
                                                        LPCGUID) override {
            try {
                if (auto* owner = m_owner.load(std::memory_order_acquire)) {
                    owner->OnSessionVolumeChanged(m_key, NewVolume, NewMute != FALSE);
                }
                return S_OK;
            } catch (...) {
                Wh_Log(L"[WASAPI] Exception in OnSimpleVolumeChanged");
                return E_FAIL;
            }
        }
        HRESULT STDMETHODCALLTYPE OnChannelVolumeChanged(DWORD, float[], DWORD,
                                                         LPCGUID) override {
            return S_OK;
        }
        HRESULT STDMETHODCALLTYPE OnGroupingParamChanged(LPCGUID, LPCGUID) override {
            return S_OK;
        }
        HRESULT STDMETHODCALLTYPE OnStateChanged(AudioSessionState NewState) override {
            try {
                if (auto* owner = m_owner.load(std::memory_order_acquire)) {
                    owner->OnSessionStateChanged(m_key, NewState);
                }
                return S_OK;
            } catch (...) {
                Wh_Log(L"[WASAPI] Exception in OnStateChanged");
                return E_FAIL;
            }
        }
        HRESULT STDMETHODCALLTYPE OnSessionDisconnected(AudioSessionDisconnectReason) override {
            try {
                if (auto* owner = m_owner.load(std::memory_order_acquire)) {
                    owner->OnSessionDisconnected(m_key);
                }
                return S_OK;
            } catch (...) {
                Wh_Log(L"[WASAPI] Exception in OnSessionDisconnected");
                return E_FAIL;
            }
        }

        void DetachOwner() noexcept { m_owner.store(nullptr, std::memory_order_release); }

      private:
        LONG m_ref = 1;
        std::atomic<WasapiAudioMonitor*> m_owner{nullptr};
        IAudioSessionControl* m_key = nullptr;
    };

    class SessionNotificationListener final : public IAudioSessionNotification {
      public:
        explicit SessionNotificationListener(WasapiAudioMonitor* owner) : m_owner(owner) {}

        ULONG STDMETHODCALLTYPE AddRef() override {
            return static_cast<ULONG>(InterlockedIncrement(&m_ref));
        }
        ULONG STDMETHODCALLTYPE Release() override {
            ULONG r = static_cast<ULONG>(InterlockedDecrement(&m_ref));
            if (r == 0) {
                delete this;
            }
            return r;
        }
        HRESULT STDMETHODCALLTYPE QueryInterface(REFIID riid, void** ppv) override {
            if (!ppv) {
                return E_POINTER;
            }
            if (riid == __uuidof(IUnknown) || riid == __uuidof(IAudioSessionNotification)) {
                *ppv = static_cast<IAudioSessionNotification*>(this);
                AddRef();
                return S_OK;
            }
            *ppv = nullptr;
            return E_NOINTERFACE;
        }

        HRESULT STDMETHODCALLTYPE OnSessionCreated(IAudioSessionControl* NewSession) override {
            try {
                // Microsoft WASAPI contract: never call RegisterAudioSessionNotification or final
                // Release inside OnSessionCreated. Queue for the MTA worker thread instead.
                if (auto* owner = m_owner.load(std::memory_order_acquire);
                    owner && NewSession) {
                    owner->QueuePendingSession(NewSession);
                }
                return S_OK;
            } catch (...) {
                Wh_Log(L"[WASAPI] Exception in OnSessionCreated");
                return E_FAIL;
            }
        }

        void DetachOwner() noexcept { m_owner.store(nullptr, std::memory_order_release); }

      private:
        LONG m_ref = 1;
        std::atomic<WasapiAudioMonitor*> m_owner{nullptr};
    };

    class DeviceNotificationClient final : public IMMNotificationClient {
      public:
        explicit DeviceNotificationClient(WasapiAudioMonitor* owner) : m_owner(owner) {}

        ULONG STDMETHODCALLTYPE AddRef() override {
            return static_cast<ULONG>(InterlockedIncrement(&m_ref));
        }
        ULONG STDMETHODCALLTYPE Release() override {
            ULONG r = static_cast<ULONG>(InterlockedDecrement(&m_ref));
            if (r == 0) {
                delete this;
            }
            return r;
        }
        HRESULT STDMETHODCALLTYPE QueryInterface(REFIID riid, void** ppv) override {
            if (!ppv) {
                return E_POINTER;
            }
            if (riid == __uuidof(IUnknown) || riid == __uuidof(IMMNotificationClient)) {
                *ppv = static_cast<IMMNotificationClient*>(this);
                AddRef();
                return S_OK;
            }
            *ppv = nullptr;
            return E_NOINTERFACE;
        }

        HRESULT STDMETHODCALLTYPE OnDeviceStateChanged(LPCWSTR, DWORD) override {
            try {
                if (auto* owner = m_owner.load(std::memory_order_acquire)) {
                    owner->MarkNeedsRescan();
                }
                return S_OK;
            } catch (...) {
                Wh_Log(L"[WASAPI] Exception in OnDeviceStateChanged");
                return E_FAIL;
            }
        }
        HRESULT STDMETHODCALLTYPE OnDeviceAdded(LPCWSTR) override {
            try {
                if (auto* owner = m_owner.load(std::memory_order_acquire)) {
                    owner->MarkNeedsRescan();
                }
                return S_OK;
            } catch (...) {
                Wh_Log(L"[WASAPI] Exception in OnDeviceAdded");
                return E_FAIL;
            }
        }
        HRESULT STDMETHODCALLTYPE OnDeviceRemoved(LPCWSTR) override {
            try {
                if (auto* owner = m_owner.load(std::memory_order_acquire)) {
                    owner->MarkNeedsRescan();
                }
                return S_OK;
            } catch (...) {
                Wh_Log(L"[WASAPI] Exception in OnDeviceRemoved");
                return E_FAIL;
            }
        }
        HRESULT STDMETHODCALLTYPE OnDefaultDeviceChanged(EDataFlow, ERole, LPCWSTR) override {
            try {
                if (auto* owner = m_owner.load(std::memory_order_acquire)) {
                    owner->MarkNeedsRescan();
                }
                return S_OK;
            } catch (...) {
                Wh_Log(L"[WASAPI] Exception in OnDefaultDeviceChanged");
                return E_FAIL;
            }
        }
        HRESULT STDMETHODCALLTYPE OnPropertyValueChanged(LPCWSTR, const PROPERTYKEY) override {
            return S_OK;
        }

        void DetachOwner() noexcept { m_owner.store(nullptr, std::memory_order_release); }

      private:
        LONG m_ref = 1;
        std::atomic<WasapiAudioMonitor*> m_owner{nullptr};
    };

    void WakeWorkerRateLimited() {
        if (!m_started.load(std::memory_order_acquire)) {
            return;
        }
        ULONGLONG now = GetTickCount64();
        ULONGLONG prev = m_lastWakeTick.load(std::memory_order_relaxed);
        if (now >= prev && (now - prev) < 1000) {
            m_wakeDeferred.store(true, std::memory_order_release);
            return;
        }
        if (m_lastWakeTick.compare_exchange_strong(prev, now, std::memory_order_acq_rel)) {
            m_wakeDeferred.store(false, std::memory_order_release);
            SignalWakeEvent();
        } else {
            m_wakeDeferred.store(true, std::memory_order_release);
        }
    }

    void MarkNeedsRescan() {
        m_needsRescan.store(true, std::memory_order_release);
        WakeWorkerRateLimited();
    }

    void QueuePendingSession(IAudioSessionControl* pSessionControl) {
        if (!pSessionControl || !m_started.load(std::memory_order_acquire)) {
            return;
        }
        pSessionControl->AddRef();
        bool queued = false;
        {
            std::lock_guard<std::mutex> lock(m_mutex);
            if (m_started.load(std::memory_order_acquire) && m_pendingAttach.size() < 256) {
                m_pendingAttach.push_back(pSessionControl);
                queued = true;
            }
        }
        if (queued) {
            WakeWorkerRateLimited();
        } else {
            // Only releases our own AddRef from two lines above (not the caller's final reference)
            pSessionControl->Release();
        }
    }

    void AttachSession(IAudioSessionControl* pSessionControl) {
        if (!pSessionControl || !m_started.load(std::memory_order_acquire)) {
            return;
        }

        DWORD pid = 0;
        IAudioSessionControl2* pControl2 = nullptr;
        if (SUCCEEDED(pSessionControl->QueryInterface(
                __uuidof(IAudioSessionControl2),
                reinterpret_cast<void**>(&pControl2))) &&
            pControl2) {
            pControl2->GetProcessId(&pid);
            pControl2->Release();
        }
        if (pid == 0) {
            return;
        }

        AudioSessionState state = AudioSessionStateInactive;
        pSessionControl->GetState(&state);
        if (state == AudioSessionStateExpired) {
            return;
        }

        bool muted = false;
        float volume = 1.0f;
        ISimpleAudioVolume* pSimpleVol = nullptr;
        if (SUCCEEDED(pSessionControl->QueryInterface(
                __uuidof(ISimpleAudioVolume),
                reinterpret_cast<void**>(&pSimpleVol))) &&
            pSimpleVol) {
            BOOL isMuted = FALSE;
            if (SUCCEEDED(pSimpleVol->GetMute(&isMuted))) {
                muted = (isMuted != FALSE);
            }
            pSimpleVol->GetMasterVolume(&volume);
            pSimpleVol->Release();
        }

        IAudioMeterInformation* pMeter = nullptr;
        pSessionControl->QueryInterface(IID_IAudioMeterInformation,
                                        reinterpret_cast<void**>(&pMeter));

        auto* listener = new (std::nothrow) SessionEventsListener(this, pSessionControl);
        if (!listener) {
            if (pMeter) {
                pMeter->Release();
            }
            return;
        }

        // Insert into m_sessions BEFORE RegisterAudioSessionNotification so an immediate
        // OnSessionDisconnected / Expired RPC callback cannot be dropped and leak the session.
        pSessionControl->AddRef();
        bool inserted = false;
        {
            std::lock_guard<std::mutex> lock(m_mutex);
            bool duplicate = false;
            for (const auto& existing : m_sessions) {
                if (existing.pControl == pSessionControl) {
                    duplicate = true;
                    break;
                }
            }
            if (!duplicate && m_started.load(std::memory_order_acquire)) {
                m_sessions.push_back({pSessionControl, pMeter, listener, pid,
                                      state == AudioSessionStateActive, muted, volume, false});
                inserted = true;
            }
        }

        if (!inserted) {
            listener->DetachOwner();
            listener->Release();
            if (pMeter) {
                pMeter->Release();
            }
            pSessionControl->Release();
            return;
        }

        if (FAILED(pSessionControl->RegisterAudioSessionNotification(listener))) {
            {
                std::lock_guard<std::mutex> lock(m_mutex);
                for (auto it = m_sessions.begin(); it != m_sessions.end(); ++it) {
                    if (it->pControl == pSessionControl) {
                        m_sessions.erase(it);
                        break;
                    }
                }
            }
            listener->DetachOwner();
            listener->Release();
            if (pMeter) {
                pMeter->Release();
            }
            pSessionControl->Release();
            return;
        }
    }

    void OnSessionStateChanged(IAudioSessionControl* key, AudioSessionState newState) {
        if (newState == AudioSessionStateExpired) {
            MarkSessionExpired(key);
            return;
        }
        bool wake = false;
        {
            std::lock_guard<std::mutex> lock(m_mutex);
            for (auto& s : m_sessions) {
                if (s.pControl == key) {
                    bool wasActive = s.active;
                    s.active = (newState == AudioSessionStateActive);
                    if (!wasActive && s.active && !s.muted && s.volume > 0.0001f) {
                        wake = true;
                    }
                    break;
                }
            }
        }
        if (wake) {
            WakeWorkerRateLimited();
        }
    }

    void OnSessionVolumeChanged(IAudioSessionControl* key, float newVol, bool newMute) {
        bool wake = false;
        {
            std::lock_guard<std::mutex> lock(m_mutex);
            for (auto& s : m_sessions) {
                if (s.pControl == key) {
                    bool wasAudible = s.active && !s.muted && s.volume > 0.0001f;
                    s.volume = newVol;
                    s.muted = newMute;
                    bool nowAudible = s.active && !s.muted && s.volume > 0.0001f;
                    if (!wasAudible && nowAudible) {
                        wake = true;
                    }
                    break;
                }
            }
        }
        if (wake) {
            WakeWorkerRateLimited();
        }
    }

    void OnSessionDisconnected(IAudioSessionControl* key) {
        MarkSessionExpired(key);
    }

    void MarkSessionExpired(IAudioSessionControl* key) {
        // Microsoft WASAPI contract: never call UnregisterAudioSessionNotification or final
        // Release inside IAudioSessionEvents callbacks. Mark expired for worker cleanup.
        bool marked = false;
        {
            std::lock_guard<std::mutex> lock(m_mutex);
            for (auto& s : m_sessions) {
                if (s.pControl == key) {
                    s.expired = true;
                    s.active = false;
                    marked = true;
                    break;
                }
            }
        }
        if (marked) {
            m_hasExpired.store(true, std::memory_order_release);
        }
    }

    void ClearAllSubscriptions() {
        std::vector<IAudioSessionControl*> pending;
        std::vector<TrackedSession> sessions;
        std::vector<TrackedManager> managers;
        {
            std::lock_guard<std::mutex> lock(m_mutex);
            pending.swap(m_pendingAttach);
            sessions.swap(m_sessions);
            managers.swap(m_managers);
        }
        for (IAudioSessionControl* pCtrl : pending) {
            if (pCtrl) {
                pCtrl->Release();
            }
        }
        for (auto& s : sessions) {
            if (s.pControl && s.pEvents) {
                s.pControl->UnregisterAudioSessionNotification(s.pEvents);
            }
            if (s.pEvents) {
                s.pEvents->DetachOwner();
                s.pEvents->Release();
            }
            if (s.pMeter) {
                s.pMeter->Release();
            }
            if (s.pControl) {
                s.pControl->Release();
            }
        }
        for (auto& m : managers) {
            if (m.pManager && m.pNotification) {
                m.pManager->UnregisterSessionNotification(m.pNotification);
            }
            if (m.pNotification) {
                m.pNotification->DetachOwner();
                m.pNotification->Release();
            }
            if (m.pManager) {
                m.pManager->Release();
            }
        }
    }

    void AttachEndpoint(IMMDevice* pDevice) {
        if (!pDevice) {
            return;
        }
        IAudioSessionManager2* pMgr = nullptr;
        if (FAILED(pDevice->Activate(__uuidof(IAudioSessionManager2), CLSCTX_ALL, nullptr,
                                     reinterpret_cast<void**>(&pMgr))) ||
            !pMgr) {
            return;
        }

        auto* notif = new (std::nothrow) SessionNotificationListener(this);
        if (notif && SUCCEEDED(pMgr->RegisterSessionNotification(notif))) {
            pMgr->AddRef();
            bool registered = false;
            {
                std::lock_guard<std::mutex> lock(m_mutex);
                if (m_started.load(std::memory_order_acquire)) {
                    m_managers.push_back({pMgr, notif});
                    registered = true;
                }
            }
            if (!registered) {
                pMgr->UnregisterSessionNotification(notif);
                notif->DetachOwner();
                notif->Release();
                pMgr->Release();
                pMgr->Release();
                return;
            }
        } else if (notif) {
            notif->DetachOwner();
            notif->Release();
        }

        IAudioSessionEnumerator* pEnum = nullptr;
        if (SUCCEEDED(pMgr->GetSessionEnumerator(&pEnum)) && pEnum) {
            int count = 0;
            pEnum->GetCount(&count);
            for (int i = 0; i < count; ++i) {
                IAudioSessionControl* pCtrl = nullptr;
                if (SUCCEEDED(pEnum->GetSession(i, &pCtrl)) && pCtrl) {
                    AttachSession(pCtrl);
                    pCtrl->Release();
                }
            }
            pEnum->Release();
        }
        pMgr->Release();
    }

    void RescanAllEndpoints() {
        ClearAllSubscriptions();
        IMMDeviceEnumerator* pEnum = nullptr;
        {
            std::lock_guard<std::mutex> lock(m_mutex);
            if (!m_pEnumerator || !m_started.load(std::memory_order_acquire)) {
                return;
            }
            pEnum = m_pEnumerator;
            pEnum->AddRef();
        }

        EDataFlow flows[2] = {eRender, eCapture};
        for (EDataFlow flow : flows) {
            IMMDeviceCollection* pCol = nullptr;
            if (SUCCEEDED(pEnum->EnumAudioEndpoints(flow, DEVICE_STATE_ACTIVE, &pCol)) && pCol) {
                UINT count = 0;
                pCol->GetCount(&count);
                for (UINT i = 0; i < count; ++i) {
                    IMMDevice* pDev = nullptr;
                    if (SUCCEEDED(pCol->Item(i, &pDev)) && pDev) {
                        AttachEndpoint(pDev);
                        pDev->Release();
                    }
                }
                pCol->Release();
            }
        }
        pEnum->Release();
    }

    std::atomic<bool> m_started{false};
    std::atomic<bool> m_needsRescan{false};
    std::atomic<bool> m_hasExpired{false};
    std::atomic<bool> m_wakeDeferred{false};
    std::atomic<ULONGLONG> m_lastWakeTick{0};
    std::mutex m_mutex;
    IMMDeviceEnumerator* m_pEnumerator = nullptr;
    DeviceNotificationClient* m_pDeviceClient = nullptr;
    std::vector<TrackedManager> m_managers;
    std::vector<TrackedSession> m_sessions;
    std::vector<IAudioSessionControl*> m_pendingAttach;
};

static WasapiAudioMonitor g_wasapiAudioMonitor;

static std::unordered_set<DWORD> GetActiveAudioProcessIds() {
    if (g_wasapiAudioMonitor.IsRunning()) {
        return g_wasapiAudioMonitor.GetActiveAudiblePids();
    }
    return GetActiveAudioProcessIdsFallback();
}

// Forward declarations for audio sanctuary & process state management
static bool SetProcessMemoryPriorityHint(HANDLE hProcess, ULONG priority);
static bool ResetProcessEcoQoS(HANDLE hProcess);
static bool RestoreAndEraseThrottledProcessLocked(DWORD pid);
static bool RestoreAndEraseThrottledProcess(DWORD pid);
static bool RestoreAndEraseSoftTrimmedProcessLocked(DWORD pid);
static bool RestoreAndEraseSoftTrimmedProcess(DWORD pid);

static std::wstring GetProcessNameByPid(DWORD pid) {
    if (pid == 0 || pid == 4) {
        return L"system";
    }
    HANDLE hProcess = OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION, FALSE, pid);
    if (hProcess) {
        WCHAR path[MAX_PATH];
        DWORD size = ARRAYSIZE(path);
        if (QueryFullProcessImageNameW(hProcess, 0, path, &size)) {
            CloseHandle(hProcess);
            const wchar_t* pSlash = wcsrchr(path, L'\\');
            return ToLower(pSlash ? (pSlash + 1) : path);
        }
        CloseHandle(hProcess);
    }
    return L"process";
}

// Cached WASAPI audio sessions with two-tier duration and hysteresis grace period.
static std::chrono::steady_clock::time_point g_audioPidsCacheTime{};
static std::unordered_set<DWORD> g_audioPidsCache;
static std::unordered_map<DWORD, std::chrono::steady_clock::time_point>
    g_audioPidFirstActive;
static std::unordered_map<DWORD, std::chrono::steady_clock::time_point>
    g_audioPidLastActive;
static std::unordered_set<DWORD> g_loggedSanctuaryPids;

static bool IsSustainedAudioStream(DWORD pid,
                                   std::chrono::steady_clock::time_point now) {
    auto it = g_audioPidFirstActive.find(pid);
    if (it == g_audioPidFirstActive.end()) {
        return false;
    }
    auto durMs = std::chrono::duration_cast<std::chrono::milliseconds>(
                     now - it->second)
                     .count();
    return durMs >= 1500;
}

static std::unordered_set<DWORD>
GetActiveAudioProcessIdsCached(const ModSettings& settings) {
    if (!settings.enableAudioShielding) {
        return {};
    }
    auto now = std::chrono::steady_clock::now();
    // Refresh interval: 1500 ms
    if (g_audioPidsCacheTime.time_since_epoch().count() != 0 &&
        std::chrono::duration_cast<std::chrono::milliseconds>(
            now - g_audioPidsCacheTime)
                .count() < 1500) {
        return g_audioPidsCache;
    }

    auto rawPids = GetActiveAudioProcessIds();

    // 1. Instant Elastic Rebound: for any audio stream newly started or resumed,
    // if it was throttled by the mod, restore it immediately to normal operation.
    for (DWORD pid : rawPids) {
        auto [it, inserted] = g_audioPidFirstActive.try_emplace(pid, now);
        if (inserted) {
            RestoreAndEraseThrottledProcess(pid);
            RestoreAndEraseSoftTrimmedProcess(pid);
        }
        g_audioPidLastActive[pid] = now;

        // Tier 2: Sustained audio stream (>= 1.5s) engages full audio protection logging
        auto durMs = std::chrono::duration_cast<std::chrono::milliseconds>(
                         now - it->second)
                         .count();
        if (durMs >= 1500) {
            if (g_loggedSanctuaryPids.insert(pid).second) {
                std::wstring procName = GetProcessNameByPid(pid);
                Wh_Log(L"[Sanctuary] Audio playback active: %s (PID %u)",
                       procName.c_str(), pid);
            }
        }
    }

    // 2. Sanctuary Grace Period: maintain protection for active sessions
    std::unordered_set<DWORD> combined;
    for (auto it = g_audioPidLastActive.begin();
         it != g_audioPidLastActive.end();) {
        DWORD pid = it->first;
        auto elapsed = std::chrono::duration_cast<std::chrono::seconds>(
                           now - it->second)
                           .count();
        bool wasSustained = (g_loggedSanctuaryPids.count(pid) != 0);

        // 5-second silence hysteresis grace period ensures VoIP calls, DAWs and speech pauses don't drop protection
        if (elapsed <= 5) {
            combined.insert(pid);
            ++it;
        } else {
            if (wasSustained) {
                std::wstring procName = GetProcessNameByPid(pid);
                Wh_Log(L"[Sanctuary] Audio playback ended: %s (PID %u)",
                       procName.c_str(), pid);
            }
            g_audioPidFirstActive.erase(pid);
            g_loggedSanctuaryPids.erase(pid);
            it = g_audioPidLastActive.erase(it);
        }
    }

    g_audioPidsCache = std::move(combined);
    g_audioPidsCacheTime = now;
    return g_audioPidsCache;
}

static std::mutex g_networkPidsMutex;
static std::chrono::steady_clock::time_point g_networkPidsCacheTime{};
static std::unordered_set<DWORD> g_networkPidsCache;

static std::unordered_set<DWORD>
GetActiveNetworkProcessIdsCached(const ModSettings& settings) {
    if (!settings.enableNetworkShielding) {
        return {};
    }

    auto now = std::chrono::steady_clock::now();
    {
        std::lock_guard<std::mutex> lock(g_networkPidsMutex);
        if (g_networkPidsCacheTime.time_since_epoch().count() != 0) {
            auto elapsedMs =
                std::chrono::duration_cast<std::chrono::milliseconds>(
                    now - g_networkPidsCacheTime)
                    .count();
            if (elapsedMs < 1500) {
                return g_networkPidsCache;
            }
        }
    }

    std::unordered_set<DWORD> activePids;

    // Query IPv4 TCP Table
    DWORD size = 0;
    if (GetExtendedTcpTable(nullptr, &size, FALSE, AF_INET,
                            TCP_TABLE_OWNER_PID_ALL, 0) ==
        ERROR_INSUFFICIENT_BUFFER) {
        std::vector<BYTE> buffer(size);
        if (GetExtendedTcpTable(buffer.data(), &size, FALSE,
                                AF_INET,
                                TCP_TABLE_OWNER_PID_ALL,
                                0) == NO_ERROR) {
            auto* pTable =
                reinterpret_cast<const MIB_TCPTABLE_OWNER_PID*>(buffer.data());
            for (DWORD i = 0; i < pTable->dwNumEntries; ++i) {
                const auto& row = pTable->table[i];
                if (row.dwState == MIB_TCP_STATE_ESTAB &&
                    row.dwOwningPid != 0 && row.dwOwningPid != 4) {
                    BYTE firstByte =
                        static_cast<BYTE>(row.dwRemoteAddr & 0xFF);
                    if (firstByte != 127) {
                        activePids.insert(row.dwOwningPid);
                    }
                }
            }
        }
    }

    // Query IPv6 TCP Table
    size = 0;
    if (GetExtendedTcpTable(nullptr, &size, FALSE, AF_INET6,
                            TCP_TABLE_OWNER_PID_ALL, 0) ==
        ERROR_INSUFFICIENT_BUFFER) {
        std::vector<BYTE> buffer(size);
        if (GetExtendedTcpTable(buffer.data(), &size, FALSE,
                                AF_INET6,
                                TCP_TABLE_OWNER_PID_ALL,
                                0) == NO_ERROR) {
            auto* pTable =
                reinterpret_cast<const MIB_TCP6TABLE_OWNER_PID*>(buffer.data());
            for (DWORD i = 0; i < pTable->dwNumEntries; ++i) {
                const auto& row = pTable->table[i];
                if (row.dwState == MIB_TCP_STATE_ESTAB &&
                    row.dwOwningPid != 0 && row.dwOwningPid != 4) {
                    bool isLoopback = true;
                    for (int b = 0; b < 15; ++b) {
                        if (row.ucRemoteAddr[b] != 0) {
                            isLoopback = false;
                            break;
                        }
                    }
                    if (row.ucRemoteAddr[15] != 1) {
                        isLoopback = false;
                    }

                    if (!isLoopback) {
                        activePids.insert(row.dwOwningPid);
                    }
                }
            }
        }
    }

    // Query IPv4 UDP Table
    size = 0;
    if (GetExtendedUdpTable(nullptr, &size, FALSE, AF_INET,
                            UDP_TABLE_OWNER_PID, 0) ==
        ERROR_INSUFFICIENT_BUFFER) {
        std::vector<BYTE> buffer(size);
        if (GetExtendedUdpTable(buffer.data(), &size, FALSE,
                                AF_INET,
                                UDP_TABLE_OWNER_PID,
                                0) == NO_ERROR) {
            auto* pTable =
                reinterpret_cast<const MIB_UDPTABLE_OWNER_PID*>(
                    buffer.data());
            for (DWORD i = 0; i < pTable->dwNumEntries; ++i) {
                const auto& row = pTable->table[i];
                if (row.dwOwningPid != 0 && row.dwOwningPid != 4) {
                    if ((row.dwLocalAddr & 0xFF) != 127) {
                        activePids.insert(row.dwOwningPid);
                    }
                }
            }
        }
    }

    // Query IPv6 UDP Table
    size = 0;
    if (GetExtendedUdpTable(nullptr, &size, FALSE, AF_INET6,
                            UDP_TABLE_OWNER_PID, 0) ==
        ERROR_INSUFFICIENT_BUFFER) {
        std::vector<BYTE> buffer(size);
        if (GetExtendedUdpTable(buffer.data(), &size, FALSE,
                                AF_INET6,
                                UDP_TABLE_OWNER_PID,
                                0) == NO_ERROR) {
            auto* pTable6 =
                reinterpret_cast<const MIB_UDP6TABLE_OWNER_PID*>(
                    buffer.data());
            for (DWORD i = 0; i < pTable6->dwNumEntries; ++i) {
                const auto& row = pTable6->table[i];
                if (row.dwOwningPid != 0 && row.dwOwningPid != 4) {
                    bool isLoopback = true;
                    for (int b = 0; b < 15; ++b) {
                        if (row.ucLocalAddr[b] != 0) {
                            isLoopback = false;
                            break;
                        }
                    }
                    if (row.ucLocalAddr[15] != 1) {
                        isLoopback = false;
                    }

                    if (!isLoopback) {
                        activePids.insert(row.dwOwningPid);
                    }
                }
            }
        }
    }

    {
        std::lock_guard<std::mutex> lock(g_networkPidsMutex);
        g_networkPidsCache = activePids;
        g_networkPidsCacheTime = now;
    }
    return activePids;
}

// ---------------------------------------------------------------------------
// Process Snapshot Cache (single toolhelp snapshot per watchdog cycle)
// ---------------------------------------------------------------------------

struct ProcessSnapshotEntry {
    DWORD pid = 0;
    DWORD parentPid = 0;
    DWORD threadCount = 0;
    std::wstring name;
};

static std::mutex g_processSnapshotCacheMutex;
static std::chrono::steady_clock::time_point g_processSnapshotCacheTime{};
static FILETIME g_processSnapshotCacheFileTime{};
static std::vector<ProcessSnapshotEntry> g_processSnapshotCache;

static std::vector<ProcessSnapshotEntry> CaptureProcessSnapshotCached(
    FILETIME* outSnapshotFileTime = nullptr) {
    std::lock_guard<std::mutex> lock(g_processSnapshotCacheMutex);
    try {
        auto now = std::chrono::steady_clock::now();
        if (g_processSnapshotCacheTime.time_since_epoch().count() != 0 &&
            std::chrono::duration_cast<std::chrono::milliseconds>(
                now - g_processSnapshotCacheTime)
                    .count() < 1000) {
            if (outSnapshotFileTime) {
                *outSnapshotFileTime = g_processSnapshotCacheFileTime;
            }
            return g_processSnapshotCache;
        }

        HANDLE hSnap = CreateToolhelp32Snapshot(TH32CS_SNAPPROCESS, 0);
        if (hSnap == INVALID_HANDLE_VALUE) {
            if (outSnapshotFileTime) {
                *outSnapshotFileTime = g_processSnapshotCacheFileTime;
            }
            return g_processSnapshotCache;
        }

        std::vector<ProcessSnapshotEntry> result;
        PROCESSENTRY32W pe{};
        pe.dwSize = sizeof(pe);
        if (Process32FirstW(hSnap, &pe)) {
            do {
                ProcessSnapshotEntry entry;
                entry.pid = pe.th32ProcessID;
                entry.parentPid = pe.th32ParentProcessID;
                entry.threadCount = pe.cntThreads;
                entry.name = ToLower(pe.szExeFile);
                result.push_back(std::move(entry));
            } while (Process32NextW(hSnap, &pe));
        }
        CloseHandle(hSnap);

        FILETIME snapFileTime{};
        GetSystemTimePreciseAsFileTime(&snapFileTime);

        g_processSnapshotCache = std::move(result);
        g_processSnapshotCacheTime = now;
        g_processSnapshotCacheFileTime = snapFileTime;
        if (outSnapshotFileTime) {
            *outSnapshotFileTime = g_processSnapshotCacheFileTime;
        }
        return g_processSnapshotCache;
    } catch (...) {
        if (outSnapshotFileTime) {
            *outSnapshotFileTime = g_processSnapshotCacheFileTime;
        }
        return g_processSnapshotCache;
    }
}

// ---------------------------------------------------------------------------
// Process Tree Helper
// ---------------------------------------------------------------------------

static void CollectDescendants(
    DWORD rootPid, const std::unordered_map<DWORD, std::vector<DWORD>>& childrenOf,
    std::vector<DWORD>& outDescendants, std::unordered_set<DWORD>& visited) {
    auto it = childrenOf.find(rootPid);
    if (it == childrenOf.end())
        return;
    for (DWORD childPid : it->second) {
        if (visited.count(childPid))
            continue;
        visited.insert(childPid);
        outDescendants.push_back(childPid);
        CollectDescendants(childPid, childrenOf, outDescendants, visited);
    }
}

// ---------------------------------------------------------------------------
// I/O & Memory Priority & EcoQoS Helpers
// ---------------------------------------------------------------------------

static ULONG GetProcessIoPriorityHint(HANDLE hProcess) {
    if (!g_pfnNtQueryInformationProcess)
        return IoPriorityNormal;
    ULONG ioPriority = IoPriorityNormal;
    ULONG returnLength = 0;
    NTSTATUS status = g_pfnNtQueryInformationProcess(
        hProcess, ProcessIoPriorityInfoClass, &ioPriority, sizeof(ioPriority),
        &returnLength);
    if (status >= 0) {
        return ioPriority;
    }
    return IoPriorityNormal;
}

static void SetProcessIoPriorityHint(HANDLE hProcess, ULONG priority) {
    if (!g_pfnNtSetInformationProcess)
        return;
    // User-mode applications operate at IoPriorityNormal (2), IoPriorityLow (1), or
    // IoPriorityVeryLow (0). IoPriorityHigh (3) is reserved for kernel MMCSS audio and
    // system paging, which requires SeIncreaseBasePriorityPrivilege. Clamping to IoPriorityNormal
    // ensures unprivileged execution with zero security errors.
    if (priority > IoPriorityNormal) {
        priority = IoPriorityNormal;
    }
    g_pfnNtSetInformationProcess(
        hProcess, ProcessIoPriorityInfoClass, &priority, sizeof(priority));
}

static ULONG GetProcessMemoryPriorityHint(HANDLE hProcess) {
    MEMORY_PRIORITY_INFORMATION mpi{};
    if (GetProcessInformation(hProcess, ProcessMemoryPriority, &mpi, sizeof(mpi))) {
        return mpi.MemoryPriority;
    }
    return 5; // MEMORY_PRIORITY_NORMAL
}

static bool SetProcessMemoryPriorityHint(HANDLE hProcess, ULONG priority) {
    MEMORY_PRIORITY_INFORMATION mpi{};
    mpi.MemoryPriority = priority;
    return SetProcessInformation(hProcess, ProcessMemoryPriority, &mpi, sizeof(mpi)) != 0;
}

static bool QueryProcessEcoQoS(HANDLE hProcess,
                               PROCESS_POWER_THROTTLING_STATE* outState) {
    if (!outState) {
        return false;
    }
    ZeroMemory(outState, sizeof(*outState));
    outState->Version = PROCESS_POWER_THROTTLING_CURRENT_VERSION;
    return GetProcessInformation(
               hProcess,
               (PROCESS_INFORMATION_CLASS)ProcessPowerThrottlingInfoClass,
               outState, sizeof(*outState)) != 0;
}

static bool SetProcessEcoQoS(HANDLE hProcess, bool enableThrottling) {
    PROCESS_POWER_THROTTLING_STATE state{};
    state.Version = PROCESS_POWER_THROTTLING_CURRENT_VERSION;
    state.ControlMask = PROCESS_POWER_THROTTLING_EXECUTION_SPEED |
                        PROCESS_POWER_THROTTLING_IGNORE_TIMER_RESOLUTION;
    state.StateMask =
        enableThrottling ? (PROCESS_POWER_THROTTLING_EXECUTION_SPEED |
                            PROCESS_POWER_THROTTLING_IGNORE_TIMER_RESOLUTION)
                         : 0;
    return SetProcessInformation(hProcess,
                                 (PROCESS_INFORMATION_CLASS)ProcessPowerThrottlingInfoClass,
                                 &state, sizeof(state)) != 0;
}

// Resets power throttling to return control to Windows OS power management.
// Per Microsoft SetProcessInformation / PROCESS_POWER_THROTTLING_STATE docs,
// ControlMask = 0 and StateMask = 0 restores system-managed power throttling.
static bool ResetProcessEcoQoS(HANDLE hProcess) {
    PROCESS_POWER_THROTTLING_STATE state{};
    state.Version = PROCESS_POWER_THROTTLING_CURRENT_VERSION;
    state.ControlMask = 0;
    state.StateMask = 0;
    return SetProcessInformation(hProcess,
                                 (PROCESS_INFORMATION_CLASS)ProcessPowerThrottlingInfoClass,
                                 &state, sizeof(state)) != 0;
}

// ---------------------------------------------------------------------------
// Foreground Priority Boost
// ---------------------------------------------------------------------------

// Checks if process has terminated without requiring SYNCHRONIZE rights.
static bool IsProcessTerminated(HANDLE hProcess) {
    if (!hProcess)
        return true;
    DWORD exitCode = 0;
    if (GetExitCodeProcess(hProcess, &exitCode) && exitCode != STILL_ACTIVE) {
        return true;
    }
    DWORD waitRes = WaitForSingleObject(hProcess, 0);
    return (waitRes == WAIT_OBJECT_0);
}

// Must be called while holding g_priorityMutex.
static void RestoreForegroundBoostLocked() {
    if (!g_boostedProcesses.empty()) {
        const auto& primary = g_boostedProcesses.front();
        const wchar_t* pName =
            !primary.procName.empty() ? primary.procName.c_str() : L"process";
        if (g_boostedProcesses.size() > 1) {
            Wh_Log(
                L"[ProBalance] Restoring priority for %s (PID %u) and %zu related processes",
                pName, primary.pid, g_boostedProcesses.size() - 1);
        } else {
            Wh_Log(L"[ProBalance] Restoring priority for %s (PID %u)",
                   pName, primary.pid);
        }
    }
    for (auto& entry : g_boostedProcesses) {
        if (entry.hProcess) {
            if (!IsProcessTerminated(entry.hProcess)) {
                DWORD currentPrio = GetPriorityClass(entry.hProcess);
                // Undo only our own boost; keep any priority the app or user set since then.
                if (currentPrio == entry.targetPriority) {
                    SetPriorityClass(entry.hProcess, entry.originalPriority);
                }
                SetProcessIoPriorityHint(entry.hProcess, entry.originalIoPriority);
                SetProcessMemoryPriorityHint(entry.hProcess, entry.originalMemoryPriority);
                if (entry.cpuSetsApplied && g_pfnSetProcessDefaultCpuSets) {
                    g_pfnSetProcessDefaultCpuSets(entry.hProcess, nullptr, 0);
                }
            }
            CloseHandle(entry.hProcess);
        }
    }
    g_boostedProcesses.clear();
    g_currentBoostedFamily.Clear();
    g_currentBoostedPid.store(0, std::memory_order_release);
}

static bool IsShellOrLauncherProcessName(const std::wstring& name) {
    std::wstring lower = ToLower(name);
    return (lower == L"explorer.exe" ||
            lower == L"userinit.exe" ||
            lower == L"cmd.exe" ||
            lower == L"powershell.exe" ||
            lower == L"pwsh.exe" ||
            lower == L"windowsterminal.exe" ||
            lower == L"services.exe" ||
            lower == L"svchost.exe" ||
            lower == L"searchhost.exe" ||
            lower == L"shellexperiencehost.exe" ||
            lower == L"startmenuexperiencehost.exe" ||
            lower == L"lockapp.exe" ||
            lower == L"textinputhost.exe" ||
            lower == L"windhawk.exe" ||
            lower == L"windhawk-mod.exe");
}

static bool IsGenericRuntimeHostName(const std::wstring& name) {
    std::wstring lower = ToLower(name);
    return (lower == L"java.exe" ||
            lower == L"javaw.exe" ||
            lower == L"python.exe" ||
            lower == L"pythonw.exe" ||
            lower == L"node.exe" ||
            lower == L"dotnet.exe" ||
            lower == L"rundll32.exe" ||
            lower == L"dllhost.exe" ||
            lower == L"msedgewebview2.exe" ||
            lower == L"applicationframehost.exe" ||
            lower == L"wscript.exe" ||
            lower == L"cscript.exe" ||
            lower == L"conhost.exe");
}

static bool QueryProcessIdentityInfo(DWORD pid, uint64_t* outCreationTime,
                                     std::wstring* outFullPath = nullptr) {
    if (outCreationTime) {
        *outCreationTime = 0;
    }
    if (outFullPath) {
        outFullPath->clear();
    }
    if (pid == 0 || pid == 4) {
        return false;
    }
    HANDLE hProc = OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION, FALSE, pid);
    if (!hProc) {
        return false;
    }
    uint64_t ct = GetProcessCreationTimeU64(hProc);
    if (outCreationTime) {
        *outCreationTime = ct;
    }
    if (outFullPath) {
        WCHAR pathBuf[MAX_PATH]{};
        DWORD len = ARRAYSIZE(pathBuf);
        if (QueryFullProcessImageNameW(hProc, 0, pathBuf, &len) && len > 0) {
            *outFullPath = ToLower(std::wstring(pathBuf, len));
        }
    }
    CloseHandle(hProc);
    return ct != 0;
}

static FamilyIdentity ResolveApplicationRoot(
    DWORD pid,
    const std::unordered_map<DWORD, DWORD>& parentOf,
    const std::unordered_map<DWORD, std::wstring>& nameByPid) {
    FamilyIdentity id{};
    auto itStartName = nameByPid.find(pid);
    if (itStartName == nameByPid.end()) {
        return id;
    }

    DWORD cur = pid;
    uint64_t curCt = 0;
    QueryProcessIdentityInfo(cur, &curCt);
    std::unordered_set<DWORD> visited;
    visited.insert(cur);

    for (int depth = 0; depth < 8; ++depth) {
        auto itP = parentOf.find(cur);
        if (itP == parentOf.end() || itP->second == 0 || itP->second == 4) {
            break;
        }
        DWORD parentPid = itP->second;
        if (!visited.insert(parentPid).second) {
            break;
        }
        auto itPName = nameByPid.find(parentPid);
        auto itCName = nameByPid.find(cur);
        if (itPName == nameByPid.end() || itCName == nameByPid.end()) {
            break;
        }
        if (IsShellOrLauncherProcessName(itPName->second)) {
            break;
        }
        // Prevent crossing third-party launcher boundaries (e.g. fpilot.exe -> photos.exe)
        if (_wcsicmp(itPName->second.c_str(), itCName->second.c_str()) != 0) {
            break;
        }
        uint64_t parentCt = 0;
        if (!QueryProcessIdentityInfo(parentPid, &parentCt) || curCt == 0 ||
            parentCt > curCt) {
            break;
        }
        cur = parentPid;
        curCt = parentCt;
    }

    id.rootPid = cur;
    auto itRootName = nameByPid.find(cur);
    if (itRootName != nameByPid.end()) {
        id.rootName = itRootName->second;
    }
    QueryProcessIdentityInfo(cur, &id.creationTime, &id.fullImagePath);
    return id;
}

static double SampleCpuPercent(
    DWORD pid, HANDLE hProcess,
    std::unordered_map<DWORD, CpuSample>& sampleMap = g_cpuSamples,
    int64_t maxSampleAgeMs = 0);

static void UpdateForegroundBoost(DWORD newForegroundPid,
                                  const ModSettings& settings) {
    try {
        std::lock_guard<std::recursive_mutex> lock(g_priorityMutex);

        DWORD currentPid = GetCurrentProcessId();

        if (!settings.enableProBalance) {
            RestoreForegroundBoostLocked();
            return;
        }

        DWORD previousBoostedPid =
            g_currentBoostedPid.load(std::memory_order_relaxed);
        if (newForegroundPid == previousBoostedPid) {
            return;
        }

        if (newForegroundPid == 0 || newForegroundPid == currentPid ||
            newForegroundPid == 4) {
            RestoreForegroundBoostLocked();
            return;
        }

        RestoreAndEraseSoftTrimmedProcessLocked(newForegroundPid);

        // Discover process tree descendants (helpers, renderers, workers)
        FILETIME snapshotFileTime{};
        std::vector<ProcessSnapshotEntry> snapshot =
            CaptureProcessSnapshotCached(&snapshotFileTime);
        std::unordered_map<DWORD, std::vector<DWORD>> childrenOf;
        std::unordered_map<DWORD, std::wstring> nameByPid;
        std::unordered_map<DWORD, DWORD> parentOf;
        for (const auto& entry : snapshot) {
            childrenOf[entry.parentPid].push_back(entry.pid);
            nameByPid[entry.pid] = entry.name;
            parentOf[entry.pid] = entry.parentPid;
        }

        auto itRootName = nameByPid.find(newForegroundPid);
        std::wstring rootName =
            (itRootName != nameByPid.end()) ? itRootName->second : L"";
        bool isShellOrLauncher = IsShellOrLauncherProcessName(rootName);

        FamilyIdentity newFamily =
            ResolveApplicationRoot(newForegroundPid, parentOf, nameByPid);
        uint64_t newFgCreationTime = 0;
        QueryProcessIdentityInfo(newForegroundPid, &newFgCreationTime);

        // 3-Tier Family Continuity:
        //   Tier 1: Direct membership in currently boosted set (verified by CreationTime)
        //   Tier 2: Transitive Root Process Tracking (same rootPid + creationTime)
        //   Tier 3: Detached-window fallback via normalized full executable path
        //           (excluding shells, launchers, and generic runtime hosts)
        bool isFamilyContinuation = false;
        if (previousBoostedPid != 0 && !isShellOrLauncher) {
            for (const auto& entry : g_boostedProcesses) {
                if (entry.pid == newForegroundPid && entry.creationTime != 0 &&
                    entry.creationTime == newFgCreationTime) {
                    isFamilyContinuation = true;
                    break;
                }
            }

            if (!isFamilyContinuation && newFamily.SameRoot(g_currentBoostedFamily)) {
                isFamilyContinuation = true;
            }

            if (!isFamilyContinuation && g_currentBoostedFamily.IsValid() &&
                newFamily.IsValid() &&
                !IsGenericRuntimeHostName(newFamily.rootName) &&
                !IsGenericRuntimeHostName(g_currentBoostedFamily.rootName) &&
                !newFamily.fullImagePath.empty() &&
                !g_currentBoostedFamily.fullImagePath.empty() &&
                _wcsicmp(newFamily.fullImagePath.c_str(),
                         g_currentBoostedFamily.fullImagePath.c_str()) == 0) {
                isFamilyContinuation = true;
            }
        }

        if (!isFamilyContinuation) {
            RestoreForegroundBoostLocked();
        } else {
            auto it = g_boostedProcesses.begin();
            while (it != g_boostedProcesses.end()) {
                if (!it->hProcess || IsProcessTerminated(it->hProcess)) {
                    if (it->hProcess) {
                        CloseHandle(it->hProcess);
                    }
                    it = g_boostedProcesses.erase(it);
                } else {
                    ++it;
                }
            }
        }

        // Decision 3: Verify primary foreground process is openable before collecting
        // descendants, so an elevated/unopenable parent never silently boosts cmd.exe children.
        bool primaryOpenable = false;
        if (newForegroundPid != 0 && newForegroundPid != 4 &&
            newForegroundPid != currentPid &&
            !IsAccessDeniedImmune(newForegroundPid)) {
            HANDLE hProbe = OpenProcess(
                PROCESS_SET_INFORMATION | PROCESS_QUERY_LIMITED_INFORMATION | SYNCHRONIZE,
                FALSE, newForegroundPid);
            if (hProbe) {
                primaryOpenable = true;
                CloseHandle(hProbe);
            } else if (GetLastError() == ERROR_ACCESS_DENIED) {
                RecordAccessDeniedImmunity(newForegroundPid);
                g_accessDeniedCount.fetch_add(1, std::memory_order_relaxed);
            }
        }

        std::vector<DWORD> pidsToBoost;
        if (primaryOpenable) {
            pidsToBoost.push_back(newForegroundPid);
            std::unordered_set<DWORD> visited;
            visited.insert(newForegroundPid);

            if (!isShellOrLauncher) {
                CollectDescendants(newForegroundPid, childrenOf, pidsToBoost, visited);
            }
        }

        DWORD targetPriority =
            (settings.foregroundPriorityLevel == ForegroundPrioritySetting::High)
                ? HIGH_PRIORITY_CLASS
                : ABOVE_NORMAL_PRIORITY_CLASS;
        constexpr ULONG targetIo = IoPriorityNormal;

        size_t initialBoostedCount = g_boostedProcesses.size();
        bool foregroundBoosted = false;
        std::wstring fgName = !rootName.empty() ? rootName : L"process";

        for (DWORD pid : pidsToBoost) {
            if (pid == 0 || pid == 4 || pid == currentPid)
                continue;
            if (IsAccessDeniedImmune(pid))
                continue;

            bool alreadyElevated = false;
            for (const auto& entry : g_boostedProcesses) {
                if (entry.pid == pid) {
                    alreadyElevated = true;
                    break;
                }
            }
            if (alreadyElevated) {
                continue;
            }

            auto itName = nameByPid.find(pid);
            if (itName != nameByPid.end() && IsEssentialSystemSecurityProcess(itName->second)) {
                continue; // Never alter priority of UAC (consent.exe), Windows Hello, or login UI
            }

            if (!IsInteractiveSessionProcess(pid)) {
                continue;
            }

            HANDLE hProc =
                OpenProcess(PROCESS_SET_INFORMATION | PROCESS_QUERY_LIMITED_INFORMATION | SYNCHRONIZE,
                            FALSE, pid);
            if (!hProc) {
                if (GetLastError() == ERROR_ACCESS_DENIED) {
                    RecordAccessDeniedImmunity(pid);
                    g_accessDeniedCount.fetch_add(1, std::memory_order_relaxed);
                }
                continue;
            }

            // Anti-PID-recycling TOCTOU guard: verify live image name and creation time
            // against the process snapshot before boosting
            std::wstring liveName;
            {
                wchar_t imgBuf[MAX_PATH]{};
                DWORD imgLen = ARRAYSIZE(imgBuf);
                if (QueryFullProcessImageNameW(hProc, 0, imgBuf, &imgLen) &&
                    imgLen > 0) {
                    const wchar_t* slash = wcsrchr(imgBuf, L'\\');
                    liveName = ToLower(slash ? (slash + 1) : imgBuf);
                }
            }
            bool pidReused = false;
            if (itName != nameByPid.end()) {
                if (!liveName.empty() && liveName != itName->second) {
                    pidReused = true;
                }
                if (!pidReused &&
                    (snapshotFileTime.dwLowDateTime != 0 ||
                     snapshotFileTime.dwHighDateTime != 0)) {
                    FILETIME ftCreate{};
                    FILETIME ftExit{};
                    FILETIME ftKernel{};
                    FILETIME ftUser{};
                    if (GetProcessTimes(hProc, &ftCreate, &ftExit, &ftKernel,
                                        &ftUser) &&
                        CompareFileTime(&ftCreate, &snapshotFileTime) > 0) {
                        pidReused = true;
                    }
                }
            }
            if (pidReused || IsWindhawkProcess(hProc) ||
                (!liveName.empty() &&
                 IsEssentialSystemSecurityProcess(liveName))) {
                CloseHandle(hProc);
                continue;
            }

            // Do not propagate foreground AboveNormal boost to dormant browser renderer tabs
            if (pid != newForegroundPid) {
                std::wstring childCmd = GetProcessCommandLineCached(pid, hProc);
                if (IsBrowserRendererCommandLine(childCmd)) {
                    double childCpu = SampleCpuPercent(pid, hProc);
                    if (childCpu >= 0.0 && childCpu <= 0.5) {
                        CloseHandle(hProc);
                        continue;
                    }
                }
            }

            DWORD origPriority = NORMAL_PRIORITY_CLASS;
            ULONG origIoPriority = IoPriorityNormal;
            ULONG origMemoryPriority = 5; // MEMORY_PRIORITY_NORMAL

            // If previously throttled by background throttler, recover true pre-throttled states
            auto itThrottled = g_throttledProcesses.find(pid);
            if (itThrottled != g_throttledProcesses.end()) {
                origPriority = itThrottled->second.originalPriority;
                origIoPriority = itThrottled->second.originalIoPriority;
                origMemoryPriority = itThrottled->second.originalMemoryPriority;
                bool ecoQosWasApplied = itThrottled->second.ecoQosApplied;
                bool hasOrigPowerState = itThrottled->second.hasOriginalPowerState;
                PROCESS_POWER_THROTTLING_STATE origPowerState =
                    itThrottled->second.originalPowerState;
                bool cpuSetsWasApplied = itThrottled->second.cpuSetsApplied;
                if (itThrottled->second.hProcess) {
                    CloseHandle(itThrottled->second.hProcess);
                }
                g_throttledProcesses.erase(itThrottled);

                SetPriorityClass(hProc, origPriority);
                SetProcessIoPriorityHint(hProc, origIoPriority);
                SetProcessMemoryPriorityHint(hProc, origMemoryPriority);
                if (ecoQosWasApplied) {
                    if (hasOrigPowerState && origPowerState.ControlMask != 0) {
                        SetProcessInformation(
                            hProc,
                            (PROCESS_INFORMATION_CLASS)ProcessPowerThrottlingInfoClass,
                            &origPowerState, sizeof(origPowerState));
                    } else {
                        ResetProcessEcoQoS(hProc);
                    }
                }
                if (cpuSetsWasApplied && g_pfnSetProcessDefaultCpuSets) {
                    g_pfnSetProcessDefaultCpuSets(hProc, nullptr, 0);
                }
            } else {
                DWORD prevPriority = GetPriorityClass(hProc);
                origPriority = (prevPriority != 0) ? prevPriority : NORMAL_PRIORITY_CLASS;
                origIoPriority = GetProcessIoPriorityHint(hProc);
                origMemoryPriority = GetProcessMemoryPriorityHint(hProc);
                // If previously soft-trimmed, ensure restored memory priority returns to NORMAL
                if (origMemoryPriority < 5 /* MEMORY_PRIORITY_NORMAL */) {
                    origMemoryPriority = 5;
                }
            }

            // Only elevate if original priority was normal or below
            int origRank = PriorityClassToRank(origPriority);
            if (origRank > 0 && origRank <= PriorityClassToRank(NORMAL_PRIORITY_CLASS)) {
                if (SetPriorityClass(hProc, targetPriority)) {
                    SetProcessMemoryPriorityHint(hProc, 5 /* MEMORY_PRIORITY_NORMAL */);
                    SetProcessIoPriorityHint(hProc, targetIo);

                    // Assign P-cores to the primary foreground process on hybrid architectures
                    bool appliedCpuSets = false;
                    const SystemHardwareProfile& hw = GetHardwareProfile();
                    if (settings.enableForegroundCpuSets && pid == newForegroundPid &&
                        hw.isHybridCpu && g_pfnSetProcessDefaultCpuSets && !hw.pCoreCpuSetIds.empty()) {
                        if (g_pfnSetProcessDefaultCpuSets(hProc, hw.pCoreCpuSetIds.data(),
                                                          static_cast<ULONG>(hw.pCoreCpuSetIds.size()))) {
                            appliedCpuSets = true;
                        }
                    }

                    if (pid == newForegroundPid) {
                        foregroundBoosted = true;
                        if (itName != nameByPid.end()) {
                            fgName = itName->second;
                        }
                        g_sessionBoostTransitions.fetch_add(1, std::memory_order_relaxed);
                    }

                    BoostedProcessEntry entry;
                    entry.pid = pid;
                    entry.creationTime = GetProcessCreationTimeU64(hProc);
                    if (itName != nameByPid.end()) {
                        entry.procName = itName->second;
                    }
                    entry.hProcess = hProc;
                    entry.originalPriority = origPriority;
                    entry.targetPriority = targetPriority;
                    entry.originalIoPriority = origIoPriority;
                    entry.originalMemoryPriority = origMemoryPriority;
                    entry.cpuSetsApplied = appliedCpuSets;
                    g_boostedProcesses.push_back(entry);
                    continue;
                }
            }

            CloseHandle(hProc);
        }

        size_t addedCount = g_boostedProcesses.size() - initialBoostedCount;
        if (foregroundBoosted) {
            size_t childCount = (addedCount > 1) ? (addedCount - 1) : 0;
            if (childCount > 0) {
                Wh_Log(
                    L"[ProBalance] Elevating foreground %s (PID %u) and %zu child processes -> Priority: %s",
                    fgName.c_str(), newForegroundPid, childCount,
                    (targetPriority == HIGH_PRIORITY_CLASS) ? L"High" : L"AboveNormal");
            } else {
                Wh_Log(
                    L"[ProBalance] Elevating foreground %s (PID %u) -> Priority: %s",
                    fgName.c_str(), newForegroundPid,
                    (targetPriority == HIGH_PRIORITY_CLASS) ? L"High" : L"AboveNormal");
            }
        } else if (addedCount > 0) {
            // Primary foreground process was already elevated; log child boosts under parent identity
            Wh_Log(
                L"[ProBalance] Elevating %zu child processes for foreground %s (PID %u) -> Priority: %s",
                addedCount, fgName.c_str(), newForegroundPid,
                (targetPriority == HIGH_PRIORITY_CLASS) ? L"High" : L"AboveNormal");
        }

        if (!isFamilyContinuation) {
            g_currentBoostedFamily = std::move(newFamily);
        }
        g_currentBoostedPid.store(newForegroundPid, std::memory_order_release);
    } catch (const std::exception& ex) {
        Wh_Log(L"[PROBALANCE] Exception in UpdateForegroundBoost: %S", ex.what());
    } catch (...) {
        Wh_Log(L"[PROBALANCE] Unknown exception in UpdateForegroundBoost");
    }
}

// ---------------------------------------------------------------------------
// Background CPU/I/O Throttling with Audio & AI Workload Protection
// ---------------------------------------------------------------------------

static double
SampleCpuPercent(DWORD pid, HANDLE hProcess,
                 std::unordered_map<DWORD, CpuSample>& sampleMap,
                 int64_t maxSampleAgeMs) {
    FILETIME creation, exit, kernel, user;
    if (!GetProcessTimes(hProcess, &creation, &exit, &kernel, &user))
        return -1.0;

    ULARGE_INTEGER k, u;
    k.LowPart = kernel.dwLowDateTime;
    k.HighPart = kernel.dwHighDateTime;
    u.LowPart = user.dwLowDateTime;
    u.HighPart = user.dwHighDateTime;
    ULONGLONG totalTime100ns = k.QuadPart + u.QuadPart;
    auto now = std::chrono::steady_clock::now();

    double cpuPercent = -1.0;
    auto it = sampleMap.find(pid);
    if (it != sampleMap.end()) {
        ULONGLONG delta100ns =
            (totalTime100ns > it->second.kernelPlusUser100ns)
                ? (totalTime100ns - it->second.kernelPlusUser100ns)
                : 0;
        auto deltaWallMs = std::chrono::duration_cast<std::chrono::milliseconds>(
                               now - it->second.sampleTime)
                               .count();
        if (deltaWallMs > 0 &&
            (maxSampleAgeMs <= 0 || deltaWallMs <= maxSampleAgeMs)) {
            double deltaTimeMs = delta100ns / 10000.0;
            cpuPercent =
                (deltaTimeMs / (double)deltaWallMs) * 100.0 / GetSystemCoreCount();
        }
    }

    sampleMap[pid] = {totalTime100ns, now};
    return cpuPercent;
}

struct ProcessIoActivity {
    bool isWritingDisk = false;
    bool isTransferringNetworkOrIo = false;
};

struct IoSample {
    ULONGLONG writeBytes = 0;
    ULONGLONG totalTransferBytes = 0;
    std::chrono::steady_clock::time_point sampleTime{};
    ProcessIoActivity lastActivity{};
};
static std::unordered_map<DWORD, IoSample> g_ioSamples;
static std::unordered_map<DWORD, std::chrono::steady_clock::time_point>
    g_ioLastWriteBurst;

// Detects active disk writes and network/IO streams using dynamic configurable thresholds.
// Features a burst hysteresis timer to shield archive decompression (e.g. 7-Zip LZMA2 pauses in RAM).
static ProcessIoActivity GetProcessIoActivity(DWORD pid, HANDLE hProcess,
                                              const ModSettings& settings) {
    ProcessIoActivity activity{};
    IO_COUNTERS io{};
    if (!GetProcessIoCounters(hProcess, &io))
        return activity;

    auto now = std::chrono::steady_clock::now();
    ULONGLONG totalBytes =
        io.ReadTransferCount + io.WriteTransferCount + io.OtherTransferCount;

    double writeThresholdBps =
        static_cast<double>(settings.ioActivityWriteThresholdKbps) * 1024.0;
    double transferThresholdBps =
        static_cast<double>(settings.ioActivityTransferThresholdKbps) * 1024.0;

    auto it = g_ioSamples.find(pid);
    if (it == g_ioSamples.end()) {
        g_ioSamples[pid] = {io.WriteTransferCount, totalBytes, now, activity};
        return activity;
    }

    double deltaWallMs =
        (double)std::chrono::duration_cast<std::chrono::milliseconds>(
            now - it->second.sampleTime)
            .count();
    if (deltaWallMs < 500.0) {
        return it->second.lastActivity;
    }

    if (deltaWallMs >= 500.0) {
        if (io.WriteTransferCount > it->second.writeBytes) {
            double deltaBytes =
                (double)(io.WriteTransferCount - it->second.writeBytes);
            double writeRateBps = (deltaBytes / deltaWallMs) * 1000.0;
            if (writeRateBps >= writeThresholdBps) {
                activity.isWritingDisk = true;
                g_ioLastWriteBurst[pid] = now;
            }
        }
        if (totalBytes > it->second.totalTransferBytes) {
            double deltaTotal =
                (double)(totalBytes - it->second.totalTransferBytes);
            double totalRateBps = (deltaTotal / deltaWallMs) * 1000.0;
            if (totalRateBps >= transferThresholdBps) {
                activity.isTransferringNetworkOrIo = true;
            }
        }
        it->second = {io.WriteTransferCount, totalBytes, now, activity};
    }

    // Compression & installation burst hysteresis: maintain write protection
    // during compute pauses in RAM (e.g. LZMA2 dictionary builds)
    if (!activity.isWritingDisk) {
        auto itBurst = g_ioLastWriteBurst.find(pid);
        if (itBurst != g_ioLastWriteBurst.end()) {
            auto elapsedBurstSec =
                std::chrono::duration_cast<std::chrono::seconds>(now -
                                                                 itBurst->second)
                    .count();
            if (elapsedBurstSec <=
                static_cast<int64_t>(
                    settings.compressionBurstHysteresisSeconds)) {
                activity.isWritingDisk = true;
            }
        }
    }

    return activity;
}

// Samples system-wide CPU usage across all cores to gate background throttling.
static double SampleSystemCpuPercent() {
    static FILETIME prevIdle{}, prevKernel{}, prevUser{};
    static bool hasPrev = false;

    FILETIME idle, kernel, user;
    if (!GetSystemTimes(&idle, &kernel, &user)) {
        return -1.0;
    }

    ULARGE_INTEGER i, k, u;
    i.LowPart = idle.dwLowDateTime;
    i.HighPart = idle.dwHighDateTime;
    k.LowPart = kernel.dwLowDateTime;
    k.HighPart = kernel.dwHighDateTime;
    u.LowPart = user.dwLowDateTime;
    u.HighPart = user.dwHighDateTime;

    if (!hasPrev) {
        prevIdle = idle;
        prevKernel = kernel;
        prevUser = user;
        hasPrev = true;
        return -1.0;
    }

    ULARGE_INTEGER pi, pk, pu;
    pi.LowPart = prevIdle.dwLowDateTime;
    pi.HighPart = prevIdle.dwHighDateTime;
    pk.LowPart = prevKernel.dwLowDateTime;
    pk.HighPart = prevKernel.dwHighDateTime;
    pu.LowPart = prevUser.dwLowDateTime;
    pu.HighPart = prevUser.dwHighDateTime;

    prevIdle = idle;
    prevKernel = kernel;
    prevUser = user;

    ULONGLONG idleDelta = (i.QuadPart > pi.QuadPart) ? (i.QuadPart - pi.QuadPart) : 0;
    ULONGLONG kernelDelta = (k.QuadPart > pk.QuadPart) ? (k.QuadPart - pk.QuadPart) : 0;
    ULONGLONG userDelta = (u.QuadPart > pu.QuadPart) ? (u.QuadPart - pu.QuadPart) : 0;

    // In GetSystemTimes, kernel time includes idle time across all cores.
    ULONGLONG totalDelta = kernelDelta + userDelta;
    if (totalDelta == 0) {
        return 0.0;
    }

    if (idleDelta > totalDelta) {
        idleDelta = totalDelta;
    }

    ULONGLONG busyDelta = totalDelta - idleDelta;
    double percent = (static_cast<double>(busyDelta) * 100.0) / static_cast<double>(totalDelta);
    return (std::clamp)(percent, 0.0, 100.0);
}

static bool RestoreAndEraseThrottledProcessLocked(DWORD pid) {
    auto it = g_throttledProcesses.find(pid);
    if (it == g_throttledProcesses.end()) {
        return false;
    }
    HANDLE hSaved = it->second.hProcess;
    DWORD originalPriority = it->second.originalPriority;
    ULONG originalIoPriority = it->second.originalIoPriority;
    ULONG originalMemoryPriority = it->second.originalMemoryPriority;
    bool ecoQosApplied = it->second.ecoQosApplied;
    PROCESS_POWER_THROTTLING_STATE originalPowerState =
        it->second.originalPowerState;
    bool hasOriginalPowerState = it->second.hasOriginalPowerState;
    bool cpuSetsApplied = it->second.cpuSetsApplied;
    g_throttledProcesses.erase(it);

    if (hSaved) {
        if (!IsProcessTerminated(hSaved)) {
            SetPriorityClass(hSaved, originalPriority);
            SetProcessIoPriorityHint(hSaved, originalIoPriority);
            SetProcessMemoryPriorityHint(hSaved, originalMemoryPriority);
            if (ecoQosApplied) {
                if (hasOriginalPowerState &&
                    originalPowerState.ControlMask != 0) {
                    SetProcessInformation(
                        hSaved,
                        (PROCESS_INFORMATION_CLASS)ProcessPowerThrottlingInfoClass,
                        &originalPowerState, sizeof(originalPowerState));
                } else {
                    ResetProcessEcoQoS(hSaved);
                }
            }
            if (cpuSetsApplied && g_pfnSetProcessDefaultCpuSets) {
                g_pfnSetProcessDefaultCpuSets(hSaved, nullptr, 0);
            }
        }
        CloseHandle(hSaved);
    }
    return true;
}

static bool RestoreAndEraseThrottledProcess(DWORD pid) {
    std::lock_guard<std::recursive_mutex> lock(g_priorityMutex);
    return RestoreAndEraseThrottledProcessLocked(pid);
}

static bool RestoreAndEraseSoftTrimmedProcessLocked(DWORD pid) {
    auto it = g_softTrimmedProcesses.find(pid);
    if (it == g_softTrimmedProcesses.end()) {
        return false;
    }
    HANDLE hSaved = it->second.hProcess;
    ULONG originalMemoryPriority = it->second.originalMemoryPriority;
    g_softTrimmedProcesses.erase(it);

    if (hSaved) {
        if (!IsProcessTerminated(hSaved)) {
            SetProcessMemoryPriorityHint(hSaved, originalMemoryPriority);
        }
        CloseHandle(hSaved);
    }
    return true;
}

static bool RestoreAndEraseSoftTrimmedProcess(DWORD pid) {
    std::lock_guard<std::recursive_mutex> lock(g_priorityMutex);
    return RestoreAndEraseSoftTrimmedProcessLocked(pid);
}

static void RestoreAllThrottledProcesses() {
    std::lock_guard<std::recursive_mutex> lock(g_priorityMutex);
    for (auto& kv : g_throttledProcesses) {
        auto& info = kv.second;
        if (info.hProcess) {
            if (!IsProcessTerminated(info.hProcess)) {
                SetPriorityClass(info.hProcess, info.originalPriority);
                SetProcessIoPriorityHint(info.hProcess, info.originalIoPriority);
                SetProcessMemoryPriorityHint(info.hProcess, info.originalMemoryPriority);
                if (info.ecoQosApplied) {
                    if (info.hasOriginalPowerState &&
                        info.originalPowerState.ControlMask != 0) {
                        SetProcessInformation(
                            info.hProcess,
                            (PROCESS_INFORMATION_CLASS)ProcessPowerThrottlingInfoClass,
                            &info.originalPowerState,
                            sizeof(info.originalPowerState));
                    } else {
                        ResetProcessEcoQoS(info.hProcess);
                    }
                }
                if (info.cpuSetsApplied && g_pfnSetProcessDefaultCpuSets) {
                    g_pfnSetProcessDefaultCpuSets(info.hProcess, nullptr, 0);
                }
            }
            CloseHandle(info.hProcess);
        }
    }
    g_throttledProcesses.clear();
}

static void RestoreAllSoftTrimmedProcesses() {
    std::lock_guard<std::recursive_mutex> lock(g_priorityMutex);
    for (auto& kv : g_softTrimmedProcesses) {
        if (kv.second.hProcess) {
            if (!IsProcessTerminated(kv.second.hProcess)) {
                SetProcessMemoryPriorityHint(kv.second.hProcess, kv.second.originalMemoryPriority);
            }
            CloseHandle(kv.second.hProcess);
        }
    }
    g_softTrimmedProcesses.clear();
}

static void PruneTerminatedSoftTrimmedProcesses() {
    std::lock_guard<std::recursive_mutex> lock(g_priorityMutex);
    for (auto it = g_softTrimmedProcesses.begin();
         it != g_softTrimmedProcesses.end();) {
        if (IsProcessTerminated(it->second.hProcess)) {
            if (it->second.hProcess) {
                CloseHandle(it->second.hProcess);
            }
            it = g_softTrimmedProcesses.erase(it);
        } else {
            ++it;
        }
    }
}

// ---------------------------------------------------------------------------
// Window State Map
// ---------------------------------------------------------------------------

static BOOL CALLBACK EnumWindowStateProc(HWND hwnd, LPARAM lParam) {
    try {
        if (!hwnd || !lParam) {
            return TRUE;
        }
        auto* map = reinterpret_cast<std::unordered_map<DWORD, WindowState>*>(lParam);
        if (!IsWindowVisible(hwnd))
            return TRUE;

        // Exclude cloaked windows (inactive virtual desktops, suspended UWP apps)
        int cloaked = 0;
        if (SUCCEEDED(DwmGetWindowAttribute(hwnd, DWMWA_CLOAKED, &cloaked, sizeof(cloaked))) &&
            cloaked != 0) {
            return TRUE;
        }

        // Ignore stub or zero-sized helper windows
        RECT rc{};
        if (GetWindowRect(hwnd, &rc)) {
            if ((rc.right - rc.left) <= 1 || (rc.bottom - rc.top) <= 1) {
                return TRUE;
            }
        }

        DWORD rawPid = 0;
        GetWindowThreadProcessId(hwnd, &rawPid);
        DWORD resolvedPid = GetWindowProcessIdResolved(hwnd);

        auto recordState = [&](DWORD targetPid) {
            if (targetPid == 0) {
                return;
            }
            auto& state = (*map)[targetPid];
            state.hasVisibleWindow = true;
            if (IsIconic(hwnd)) {
                if (!state.hasVisibleNonMinimizedWindow) {
                    state.isMinimized = true;
                }
            } else {
                state.hasVisibleNonMinimizedWindow = true;
                state.isMinimized = false;
            }
        };

        recordState(resolvedPid);
        if (rawPid != resolvedPid && rawPid != 0) {
            recordState(rawPid);
        }
        return TRUE;
    } catch (...) {
        Wh_Log(L"[UI] Exception caught in EnumWindowStateProc");
        return TRUE;
    }
}

static std::mutex g_windowStateCacheMutex;
static std::chrono::steady_clock::time_point g_windowStateCacheTime{};
static std::unordered_map<DWORD, WindowState> g_windowStateCache;

static std::unordered_map<DWORD, WindowState> BuildWindowStateMapCached() {
    auto now = std::chrono::steady_clock::now();
    {
        std::lock_guard<std::mutex> lock(g_windowStateCacheMutex);
        if (g_windowStateCacheTime.time_since_epoch().count() != 0 &&
            std::chrono::duration_cast<std::chrono::milliseconds>(
                now - g_windowStateCacheTime)
                    .count() < 2000) {
            return g_windowStateCache;
        }
    }

    // Snapshot & Release: enumerate top-level windows outside mutex
    try {
        std::unordered_map<DWORD, WindowState> map;
        EnumWindows(EnumWindowStateProc, reinterpret_cast<LPARAM>(&map));

        std::lock_guard<std::mutex> lock(g_windowStateCacheMutex);
        g_windowStateCache = map;
        g_windowStateCacheTime = now;
        return map;
    } catch (const std::exception& ex) {
        Wh_Log(L"[WindowState] Exception in BuildWindowStateMapCached: %S", ex.what());
        std::lock_guard<std::mutex> lock(g_windowStateCacheMutex);
        return g_windowStateCache;
    } catch (...) {
        Wh_Log(L"[WindowState] Unknown exception in BuildWindowStateMapCached");
        std::lock_guard<std::mutex> lock(g_windowStateCacheMutex);
        return g_windowStateCache;
    }
}

// ---------------------------------------------------------------------------
// Audio Process Tree Expansion Helper (Topological Liveness Sanctuary)
// ---------------------------------------------------------------------------

struct AudioWorkerSample {
    ULONGLONG streamBytes = 0;
    ULONGLONG cpuTime100ns = 0;
    std::chrono::steady_clock::time_point sampleTime{};
};

static std::unordered_map<DWORD, AudioWorkerSample> g_audioWorkerSamples;
static std::unordered_map<DWORD, std::chrono::steady_clock::time_point>
    g_audioWorkerActiveUntil;
static std::unordered_set<DWORD> g_loggedAudioWorkers;

static std::unordered_set<DWORD>
ExpandAudioProcessShield(const std::unordered_set<DWORD>& rawAudioPids,
                         const std::vector<ProcessSnapshotEntry>& processList,
                         const std::unordered_map<DWORD, std::vector<DWORD>>& childrenOf,
                         const std::unordered_map<DWORD, DWORD>& parentOf,
                         const std::unordered_map<DWORD, WindowState>& windowStates) {
    auto now = std::chrono::steady_clock::now();
    std::unordered_map<DWORD, std::wstring> nameByPid;
    std::unordered_set<DWORD> alivePids;
    for (const auto& entry : processList) {
        nameByPid[entry.pid] = entry.name;
        alivePids.insert(entry.pid);
    }

    // Always prune dead or expired audio worker entries, even while another stream remains active.
    // Keep g_loggedAudioWorkers intact here so Enter/Leave logging stays strictly event-driven.
    for (auto it = g_audioWorkerSamples.begin(); it != g_audioWorkerSamples.end();) {
        if (alivePids.count(it->first) == 0) {
            it = g_audioWorkerSamples.erase(it);
        } else {
            ++it;
        }
    }
    for (auto it = g_audioWorkerActiveUntil.begin(); it != g_audioWorkerActiveUntil.end();) {
        if (alivePids.count(it->first) == 0 || now >= it->second) {
            it = g_audioWorkerActiveUntil.erase(it);
        } else {
            ++it;
        }
    }

    if (rawAudioPids.empty()) {
        for (DWORD endedPid : g_loggedAudioWorkers) {
            auto itN = nameByPid.find(endedPid);
            const wchar_t* namePtr = (itN != nameByPid.end()) ? itN->second.c_str() : L"process";
            Wh_Log(L"[Sanctuary] Audio worker ended: %s (PID %u)", namePtr, endedPid);
        }
        g_loggedAudioWorkers.clear();
        g_audioWorkerActiveUntil.clear();
        return {};
    }

    std::unordered_set<DWORD> activeAudioPids = rawAudioPids;

    for (DWORD aPid : rawAudioPids) {
        // If the audio stream is transient (< 1500 ms), shield the PID itself directly
        // but do not expand the tree to prevent spurious inspection of background helpers.
        if (!IsSustainedAudioStream(aPid, now)) {
            activeAudioPids.insert(aPid);
            continue;
        }

        // Never expand descendants if the audio PID itself is a shell or launcher (e.g. explorer.exe)
        auto itSelfName = nameByPid.find(aPid);
        if (itSelfName == nameByPid.end() ||
            IsShellOrLauncherProcessName(itSelfName->second)) {
            activeAudioPids.insert(aPid);
            continue;
        }
        const std::wstring& selfName = itSelfName->second;

        // 1. Walk up parentOf within the same application lineage without crossing
        //    shell boundaries or third-party launchers (e.g. file managers)
        std::unordered_set<DWORD> ancestors{aPid};
        DWORD cur = aPid;
        DWORD rootPid = aPid;
        while (true) {
            auto itP = parentOf.find(cur);
            if (itP == parentOf.end() || itP->second == 0 || itP->second == 4) {
                break;
            }
            DWORD parentPid = itP->second;
            auto itName = nameByPid.find(parentPid);
            if (itName == nameByPid.end() ||
                IsShellOrLauncherProcessName(itName->second) ||
                _wcsicmp(itName->second.c_str(), selfName.c_str()) != 0) {
                break;
            }
            // Verify parent process is alive and created before child (prevents climbing dead/recycled PIDs)
            HANDLE hParent = OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION, FALSE, parentPid);
            if (!hParent) {
                break;
            }
            FILETIME pCreate{}, pExit{}, pKernel{}, pUser{};
            FILETIME cCreate{}, cExit{}, cKernel{}, cUser{};
            bool validParent = false;
            HANDLE hCur = OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION, FALSE, cur);
            if (hCur) {
                if (GetProcessTimes(hParent, &pCreate, &pExit, &pKernel, &pUser) &&
                    GetProcessTimes(hCur, &cCreate, &cExit, &cKernel, &cUser)) {
                    if (CompareFileTime(&pCreate, &cCreate) <= 0) {
                        validParent = true;
                    }
                }
                CloseHandle(hCur);
            }
            CloseHandle(hParent);
            if (!validParent) {
                break;
            }

            if (!ancestors.insert(parentPid).second) {
                break;
            }
            cur = parentPid;
            rootPid = cur;
        }

        // Always protect the direct ancestral lineage orchestrating the audio session
        for (DWORD anc : ancestors) {
            activeAudioPids.insert(anc);
        }

        // 2. Collect all descendant processes across the application tree
        std::vector<DWORD> treeMembers;
        std::unordered_set<DWORD> visited;
        CollectDescendants(rootPid, childrenOf, treeMembers, visited);

        // Inspect descendants to avoid shielding dormant helpers or unrelated child apps
        for (DWORD dPid : treeMembers) {
            if (activeAudioPids.count(dPid)) {
                continue;
            }
            auto itDescName = nameByPid.find(dPid);
            if (itDescName == nameByPid.end() ||
                _wcsicmp(itDescName->second.c_str(), selfName.c_str()) != 0) {
                continue;
            }

            // A visible, non-minimized GUI window has active user presence
            auto wsIt = windowStates.find(dPid);
            if (wsIt != windowStates.end() && wsIt->second.hasVisibleWindow &&
                !wsIt->second.isMinimized) {
                activeAudioPids.insert(dPid);
                continue;
            }

            // For headless/background workers, inspect command line to verify media worker role
            HANDLE hProc = OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION, FALSE, dPid);
            if (hProc) {
                std::wstring cmd = GetProcessCommandLineCached(dPid, hProc);
                if (!IsMediaWorkerCommandLine(cmd)) {
                    CloseHandle(hProc);
                    continue;
                }

                bool isLively = false;
                IO_COUNTERS io{};
                FILETIME creation{}, exit{}, kernel{}, user{};
                if (GetProcessIoCounters(hProc, &io) &&
                    GetProcessTimes(hProc, &creation, &exit, &kernel, &user)) {
                    ULARGE_INTEGER k{}, u{};
                    k.LowPart = kernel.dwLowDateTime;
                    k.HighPart = kernel.dwHighDateTime;
                    u.LowPart = user.dwLowDateTime;
                    u.HighPart = user.dwHighDateTime;
                    ULONGLONG curCpu100ns = k.QuadPart + u.QuadPart;
                    ULONGLONG curStreamBytes =
                        io.ReadTransferCount + io.WriteTransferCount;

                    auto itSample = g_audioWorkerSamples.find(dPid);
                    if (itSample != g_audioWorkerSamples.end()) {
                        double deltaSec =
                            (double)std::chrono::duration_cast<
                                std::chrono::milliseconds>(
                                now - itSample->second.sampleTime)
                                .count() /
                            1000.0;
                        if (deltaSec >= 1.0) {
                            double bytesPerSec =
                                (curStreamBytes >= itSample->second.streamBytes)
                                    ? ((double)(curStreamBytes -
                                                itSample->second.streamBytes) /
                                       deltaSec)
                                    : 0.0;
                            double cpuTimeMs =
                                (curCpu100ns >= itSample->second.cpuTime100ns)
                                    ? ((double)(curCpu100ns -
                                                itSample->second.cpuTime100ns) /
                                       10000.0)
                                    : 0.0;
                            double cpuPercent =
                                (cpuTimeMs / (deltaSec * 1000.0)) * 100.0 /
                                GetSystemCoreCount();

                            // Threshold: >= 64 KB/s streaming throughput or >= 2.0% CPU decoding
                            if (bytesPerSec >= 65536.0 || cpuPercent >= 2.0) {
                                isLively = true;
                                // 15s hysteresis (> checkIntervalSec 10s) avoids flapping while releasing closed tabs cleanly
                                g_audioWorkerActiveUntil[dPid] =
                                    now + std::chrono::seconds(15);
                            }
                            itSample->second = {curStreamBytes, curCpu100ns,
                                                now};
                        }
                    } else {
                        g_audioWorkerSamples[dPid] = {curStreamBytes, curCpu100ns,
                                                      now};
                    }
                }
                CloseHandle(hProc);

                // Hysteresis hold: maintain sanctuary state across momentary network buffers
                if (!isLively) {
                    auto itHyst = g_audioWorkerActiveUntil.find(dPid);
                    if (itHyst != g_audioWorkerActiveUntil.end() &&
                        now < itHyst->second) {
                        isLively = true;
                    }
                }

                if (isLively) {
                    activeAudioPids.insert(dPid);
                    if (g_loggedAudioWorkers.insert(dPid).second) {
                        std::wstring dName = GetProcessNameByPid(dPid);
                        Wh_Log(
                            L"[Sanctuary] Audio worker active: %s (PID %u, parent=%u)",
                            dName.c_str(), dPid, rootPid);
                    }
                }
            }
        }
    }

    // Event-driven Leave transition: log once and remove any previously active worker no longer shielded
    for (auto it = g_loggedAudioWorkers.begin(); it != g_loggedAudioWorkers.end();) {
        if (activeAudioPids.count(*it) == 0) {
            auto itN = nameByPid.find(*it);
            const wchar_t* namePtr = (itN != nameByPid.end()) ? itN->second.c_str() : L"process";
            Wh_Log(L"[Sanctuary] Audio worker ended: %s (PID %u)", namePtr, *it);
            it = g_loggedAudioWorkers.erase(it);
        } else {
            ++it;
        }
    }

    return activeAudioPids;
}

// ---------------------------------------------------------------------------
// Dedicated AI Activity Tracker (Independent of Window & Throttle State)
// ---------------------------------------------------------------------------

static void UpdateAiProcessActivity(const ModSettings& settings) {
    if (!settings.enableSmartAiOptimization)
        return;

    try {
        auto now = std::chrono::steady_clock::now();
        std::vector<ProcessSnapshotEntry> processList =
            CaptureProcessSnapshotCached();
        std::unordered_set<DWORD> alivePids;
        alivePids.reserve(processList.size());
        for (const auto& entry : processList) {
            alivePids.insert(entry.pid);
        }

        for (const auto& entry : processList) {
            if (!IsAiProcess(entry.pid, entry.name, settings))
                continue;

            DWORD pid = entry.pid;
            if (pid == 0 || pid == 4)
                continue;

            // Freshly detected AI process: initialize timestamp so it starts protected
            g_aiLastInferenceTime.try_emplace(pid, now);

            HANDLE hProc = OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION, FALSE, pid);
            if (!hProc)
                continue;

            double cpuPercent = SampleCpuPercent(pid, hProc, g_aiCpuSamples);
            if (cpuPercent >= 2.0) {
                g_aiLastInferenceTime[pid] = now;
            }

            PROCESS_MEMORY_COUNTERS_EX pmc{};
            pmc.cb = sizeof(pmc);
            if (GetProcessMemoryInfo(hProc,
                                     reinterpret_cast<PROCESS_MEMORY_COUNTERS*>(&pmc),
                                     sizeof(pmc))) {
                auto itWs = g_aiLastWorkingSetSize.find(pid);
                if (itWs != g_aiLastWorkingSetSize.end()) {
                    if (pmc.WorkingSetSize > itWs->second &&
                        (pmc.WorkingSetSize - itWs->second) > 8ull * 1024 * 1024) {
                        g_aiLastInferenceTime[pid] = now;
                    }
                }
                g_aiLastWorkingSetSize[pid] = pmc.WorkingSetSize;
            }
            CloseHandle(hProc);
        }

        // Prune dead AI processes even if background throttling is disabled
        PruneDeadPids(g_aiLastInferenceTime, alivePids);
        PruneDeadPids(g_aiLastWorkingSetSize, alivePids);
        PruneDeadPids(g_aiCpuSamples, alivePids);
        PruneDeadPids(g_aiProcessCache, alivePids);
    } catch (const std::exception& ex) {
        Wh_Log(L"[AI] Exception in UpdateAiProcessActivity: %S", ex.what());
    } catch (...) {
        Wh_Log(L"[AI] Unknown exception in UpdateAiProcessActivity");
    }
}

// ---------------------------------------------------------------------------
// Heuristic Compute Sanctuary (Zero-hardcoding detection for voluntary heavy compute)
// ---------------------------------------------------------------------------

static bool IsVoluntaryComputeTask(
    DWORD pid,
    HANDLE hProcess,
    DWORD threadCount,
    double cpuPercent,
    bool isThrottled,
    const std::unordered_map<DWORD, DWORD>& parentOf,
    const std::unordered_map<DWORD, WindowState>& windowStates,
    const ModSettings& settings,
    DWORD coreCount,
    const std::unordered_map<DWORD, std::wstring>* procNames = nullptr,
    bool isDormantRenderer = false,
    double freeRamPercent = 100.0) {
    // DirectStorage & Game Sanctuary full tree immunity
    DWORD gameSanctuaryPid = GetLiveGameSanctuaryPid();
    if (gameSanctuaryPid != 0) {
        if (pid == gameSanctuaryPid) {
            return true;
        }
        DWORD checkAnc = pid;
        for (int depth = 0; depth < 8; ++depth) {
            auto itP = parentOf.find(checkAnc);
            if (itP == parentOf.end() || itP->second == 0 || itP->second == 4) {
                break;
            }
            if (itP->second == gameSanctuaryPid) {
                return true;
            }
            checkAnc = itP->second;
        }
    }

    // Protect compilers and LSP servers even with < 4 threads
    if (procNames) {
        auto itSelfName = procNames->find(pid);
        if (itSelfName != procNames->end() && IsCompilerOrLspProcessName(itSelfName->second)) {
            return true;
        }
    }

    // Cooperative priority: processes already at BELOW_NORMAL or IDLE are skipped
    if (!isThrottled) {
        DWORD prio = GetPriorityClass(hProcess);
        if (prio == BELOW_NORMAL_PRIORITY_CLASS || prio == IDLE_PRIORITY_CLASS) {
            return true;
        }
    }

    auto now = std::chrono::steady_clock::now();

    // Lineage check: shield workers descended from active or recently focused GUI applications.
    // Skipped for browser renderers that already passed the dedicated dormancy check.
    if (!isDormantRenderer) {
        int graceMinutes = settings.recentActivityGraceMinutes;
        if (graceMinutes < 2)
            graceMinutes = 2;
        auto maxInactiveDuration = std::chrono::minutes(graceMinutes);

        DWORD current = pid;
        for (int depth = 0; depth < 8; ++depth) {
            auto itParent = parentOf.find(current);
            if (itParent == parentOf.end() || itParent->second == 0 || itParent->second == 4) {
                break;
            }
            DWORD parentPid = itParent->second;
            if (parentPid == current)
                break; // Avoid cycles

            // Do not climb past shell processes (e.g. explorer.exe); Explorer's taskbar/desktop
            // must not immunize every application in the user session.
            if (procNames) {
                auto itName = procNames->find(parentPid);
                if (itName != procNames->end()) {
                    if (IsTerminalHostProcessName(itName->second) && cpuPercent >= 5.0) {
                        auto itTermWin = windowStates.find(parentPid);
                        if (itTermWin != windowStates.end() &&
                            itTermWin->second.hasVisibleWindow &&
                            !itTermWin->second.isMinimized) {
                            return true;
                        }
                        std::lock_guard<std::mutex> lock(g_focusMapMutex);
                        auto itTermFocus = g_processLastFocusedTime.find(parentPid);
                        if (itTermFocus != g_processLastFocusedTime.end() &&
                            (now - itTermFocus->second) <= std::chrono::minutes(10)) {
                            return true;
                        }
                    }
                    if (IsShellOrLauncherProcessName(itName->second)) {
                        break;
                    }
                }
            }

            if (freeRamPercent > 20.0) {
                auto itWin = windowStates.find(parentPid);
                if (itWin != windowStates.end() && itWin->second.hasVisibleWindow &&
                    !itWin->second.isMinimized) {
                    return true;
                }
            }

            {
                std::lock_guard<std::mutex> lock(g_focusMapMutex);
                auto itFocus = g_processLastFocusedTime.find(parentPid);
                if (itFocus != g_processLastFocusedTime.end()) {
                    if ((now - itFocus->second) <= maxInactiveDuration) {
                        return true;
                    }
                }
            }

            current = parentPid;
        }
    }

    // Universal Shader & Parallel Compute Heuristic
    // Headless multi-threaded compute task (PSO compilation, DX12/Vulkan shader workers, asset prep)
    auto wsIt = windowStates.find(pid);
    bool hasVisibleGui = (wsIt != windowStates.end() && wsIt->second.hasVisibleWindow && !wsIt->second.isMinimized);
    if (!hasVisibleGui && threadCount >= 4 && cpuPercent >= 15.0) {
        DWORD curAnc = pid;
        for (int depth = 0; depth < 8; ++depth) {
            auto itP = parentOf.find(curAnc);
            if (itP == parentOf.end() || itP->second == 0 || itP->second == 4) {
                break;
            }
            if (procNames) {
                auto itName = procNames->find(itP->second);
                if (itName != procNames->end() && IsShellOrLauncherProcessName(itName->second)) {
                    break;
                }
            }
            auto itWin = windowStates.find(itP->second);
            if (itWin != windowStates.end() && itWin->second.hasVisibleWindow) {
                return true;
            }
            std::lock_guard<std::mutex> lock(g_focusMapMutex);
            auto itF = g_processLastFocusedTime.find(itP->second);
            if (itF != g_processLastFocusedTime.end() && (now - itF->second) <= std::chrono::minutes(30)) {
                return true;
            }
            curAnc = itP->second;
        }
    }

    // Parallel compute heuristic: multi-threaded worker pools scaling with core count
    DWORD minParallelThreads = (coreCount > 4) ? (coreCount / 2) : 4;
    if (threadCount >= minParallelThreads && cpuPercent >= 15.0) {
        {
            std::lock_guard<std::mutex> lock(g_focusMapMutex);
            auto itSelfFocus = g_processLastFocusedTime.find(pid);
            if (itSelfFocus != g_processLastFocusedTime.end()) {
                if ((now - itSelfFocus->second) <= std::chrono::minutes(30)) {
                    return true;
                }
            }
        }
        DWORD curAnc = pid;
        for (int depth = 0; depth < 8; ++depth) {
            auto itP = parentOf.find(curAnc);
            if (itP == parentOf.end() || itP->second == 0 || itP->second == 4)
                break;
            if (procNames) {
                auto itName = procNames->find(itP->second);
                if (itName != procNames->end() && IsShellOrLauncherProcessName(itName->second)) {
                    break;
                }
            }
            auto itWin = windowStates.find(itP->second);
            if (itWin != windowStates.end() && itWin->second.hasVisibleWindow && !itWin->second.isMinimized) {
                return true;
            }
            std::lock_guard<std::mutex> lock(g_focusMapMutex);
            auto itF = g_processLastFocusedTime.find(itP->second);
            if (itF != g_processLastFocusedTime.end() && (now - itF->second) <= std::chrono::minutes(30)) {
                return true;
            }
            curAnc = itP->second;
        }
    }

    // Heavy compute sanctuary: protects active background compute tasks (>= 2000 MB, >= 4 threads, >= 5% CPU)
    // Never treat idle memory-heavy apps or browser renderers as active compute tasks.
    if (cpuPercent >= 5.0 && threadCount >= 4) {
        std::wstring cmdLine = GetProcessCommandLineCached(pid, hProcess);
        if (!IsBrowserRendererCommandLine(cmdLine)) {
            PROCESS_MEMORY_COUNTERS pmc{};
            pmc.cb = sizeof(pmc);
            if (GetProcessMemoryInfo(hProcess, &pmc, sizeof(pmc))) {
                SIZE_T wsMb = pmc.WorkingSetSize / (1024ULL * 1024ULL);
                if (wsMb >= 2000) {
                    return true;
                }
            }
        }
    }

    return false;
}

// ---------------------------------------------------------------------------
// Central Action & Immunity Arbiter (Mediator / Policy Engine)
// ---------------------------------------------------------------------------

enum class ActionType : uint8_t {
    ThrottleCpu,
    TrimWorkingSet
};

enum class VetoReason : uint16_t {
    None = 0,
    KernelSecurity = 1 << 0,        // System PID, essential dialogs, or excluded (Weight: 1000)
    AntiCheatProtected = 1 << 1,    // Access denied / anti-cheat PPL (Weight: 1000)
    NonInteractiveSession = 1 << 2, // Non-interactive session 0 services (Weight: 1000)
    ForegroundOrFamily = 1 << 3,    // Foreground process or UI descendant helpers (Weight: 980)
    AudioSessionActive = 1 << 4,    // Active WASAPI audio session (Weight: 950)
    AiInferenceActive = 1 << 5,     // Active local AI token generation (Weight: 900)
    AiGracePeriod = 1 << 6,         // Dormant AI within warm grace period (Weight: 900)
    VoluntaryCompute = 1 << 7,      // Multi-threaded voluntary compute workload (Weight: 880)
    DiskWriteActive = 1 << 8,       // Active disk write transfer (Weight: 850)
    NetworkStreaming = 1 << 9,      // Active network download or VoIP stream (Weight: 800)
    VisibleGuiWindow = 1 << 10,     // Visible non-minimized GUI window (Weight: 750)
    UserRecentFocus = 1 << 11,      // Recent user interaction grace (Weight: 600)
    PackagedApp = 1 << 12,          // UWP/MSIX managed by Windows PLM (Weight: 450)
    StartupGracePeriod = 1 << 13,   // Process in startup / initialization phase (Weight: 1000)
};

struct DecisionResult {
    bool isAllowed = false;
    VetoReason primaryVeto = VetoReason::None;
    const wchar_t* explanation = L"Allowed";
};

struct SystemActionArbiter {
    const ModSettings& settings;
    DWORD currentPid{0};
    DWORD foregroundPid{0};
    const std::unordered_set<DWORD>& activeAudioPids;
    const std::unordered_set<DWORD>& immuneFamilyPids;
    std::chrono::steady_clock::time_point now{};
    const std::unordered_map<DWORD, std::wstring>* procNames{nullptr};
    const std::unordered_set<DWORD>* activeNetworkPids{nullptr};

    SystemActionArbiter(const ModSettings& inSettings,
                        DWORD inCurrentPid,
                        DWORD inForegroundPid,
                        const std::unordered_set<DWORD>& inActiveAudioPids,
                        const std::unordered_set<DWORD>& inImmuneFamilyPids,
                        std::chrono::steady_clock::time_point inNow,
                        const std::unordered_map<DWORD, std::wstring>* inProcNames = nullptr,
                        const std::unordered_set<DWORD>* inActiveNetworkPids = nullptr)
        : settings(inSettings),
          currentPid(inCurrentPid),
          foregroundPid(inForegroundPid),
          activeAudioPids(inActiveAudioPids),
          immuneFamilyPids(inImmuneFamilyPids),
          now(inNow),
          procNames(inProcNames),
          activeNetworkPids(inActiveNetworkPids) {}

    [[nodiscard]] DecisionResult EvaluatePreOpen(
        DWORD pid,
        const std::wstring& name,
        ActionType action,
        const std::unordered_map<DWORD, WindowState>* windowStates = nullptr,
        int64_t graceSeconds = 0) const {
        if (pid == 0 || pid == 4 || pid == currentPid) {
            return {false, VetoReason::KernelSecurity, L"System / Self PID"};
        }
        if (IsInList(name, settings.excludedProcesses) ||
            IsEssentialSystemSecurityProcess(name)) {
            return {false, VetoReason::KernelSecurity,
                    L"Excluded or Essential System Process"};
        }
        if (IsAccessDeniedImmune(pid)) {
            return {false, VetoReason::AntiCheatProtected,
                    L"Anti-Cheat / PPL Protected (Cached)"};
        }
        if (!IsInteractiveSessionProcess(pid)) {
            return {false, VetoReason::NonInteractiveSession,
                    L"Non-Interactive Session (Session 0)"};
        }
        if (foregroundPid != 0 && pid == foregroundPid) {
            return {false, VetoReason::ForegroundOrFamily,
                    L"Active Foreground Application"};
        }
        if (immuneFamilyPids.count(pid)) {
            return {false, VetoReason::ForegroundOrFamily,
                    L"Foreground Family / Visible UI Helper"};
        }
        if (settings.enableAudioShielding && activeAudioPids.count(pid)) {
            return {false, VetoReason::AudioSessionActive,
                    L"Active WASAPI Audio Session"};
        }
        if (settings.enableSmartAiOptimization &&
            IsAiProcess(pid, name, settings)) {
            auto itAi = g_aiLastInferenceTime.find(pid);
            if (itAi == g_aiLastInferenceTime.end()) {
                return {false, VetoReason::AiInferenceActive,
                        L"AI Process (Freshly detected, protected)"};
            }
            if (action == ActionType::TrimWorkingSet) {
                auto inactiveAiSec =
                    std::chrono::duration_cast<std::chrono::seconds>(now -
                                                                     itAi->second)
                        .count();
                if (inactiveAiSec <
                    static_cast<int64_t>(settings.aiInactivityGraceMinutes) *
                        60) {
                    return {false, VetoReason::AiGracePeriod,
                            L"AI Model Warmth Grace Period Active"};
                }
            }
        }
        if (windowStates) {
            auto wsIt = windowStates->find(pid);
            bool hasVisibleWindow =
                (wsIt != windowStates->end() && wsIt->second.hasVisibleWindow);
            bool isMinimized =
                (wsIt != windowStates->end() && wsIt->second.isMinimized);

            if (action == ActionType::ThrottleCpu) {
                if (hasVisibleWindow && !isMinimized) {
                    return {false, VetoReason::VisibleGuiWindow,
                            L"Visible Non-Minimized GUI Window"};
                }
            } else if (action == ActionType::TrimWorkingSet) {
                if (!settings.trimMinimizedWindows && isMinimized) {
                    return {false, VetoReason::VisibleGuiWindow,
                            L"Minimized Windows Trimming Disabled"};
                }
                if (hasVisibleWindow && !isMinimized) {
                    return {false, VetoReason::VisibleGuiWindow,
                            L"Visible Non-Minimized GUI Window"};
                }
                if (settings.enableProcessAging && graceSeconds > 0) {
                    std::lock_guard<std::mutex> lock(g_focusMapMutex);
                    auto itFocus = g_processLastFocusedTime.find(pid);
                    if (itFocus != g_processLastFocusedTime.end()) {
                        auto inactiveSeconds =
                            std::chrono::duration_cast<std::chrono::seconds>(
                                now - itFocus->second)
                                .count();
                        if (inactiveSeconds < graceSeconds) {
                            return {false, VetoReason::UserRecentFocus,
                                    L"Recent User Interaction Grace Period"};
                        }
                    }
                    auto itMin = g_processLastMinimizedTime.find(pid);
                    if (itMin != g_processLastMinimizedTime.end()) {
                        auto minElapsedSec =
                            std::chrono::duration_cast<std::chrono::seconds>(
                                now - itMin->second)
                                .count();
                        if (minElapsedSec < 30) {
                            return {false, VetoReason::UserRecentFocus,
                                    L"Recent Window Minimize Grace Period"};
                        }
                    }
                }
            }
        }
        return {true, VetoReason::None, L"Eligible for Inspection"};
    }

    [[nodiscard]] DecisionResult EvaluatePostOpen(
        DWORD pid,
        HANDLE hProcess,
        ActionType action,
        const ProcessIoActivity& ioAct,
        bool isThrottled = false,
        DWORD threadCount = 0,
        double cpuPercent = 0.0,
        const std::unordered_map<DWORD, DWORD>* parentOf = nullptr,
        const std::unordered_map<DWORD, WindowState>* windowStates =
            nullptr,
        bool isDormantRenderer = false,
        double freeRamPercent = 100.0) const {
        uint64_t ageSec = GetProcessAgeSeconds(hProcess);
        if (ageSec < static_cast<uint64_t>(settings.processStartupGraceSeconds)) {
            return {false, VetoReason::StartupGracePeriod,
                    L"Process in Startup / Initialization Phase"};
        }
        if (IsWindhawkProcess(hProcess)) {
            return {false, VetoReason::KernelSecurity,
                    L"Windhawk Host / Sub-process Family"};
        }

        if (action == ActionType::TrimWorkingSet) {
            if (pid == foregroundPid || immuneFamilyPids.count(pid)) {
                return {false, VetoReason::ForegroundOrFamily,
                        L"Foreground Application or Family"};
            }
            if (windowStates) {
                auto wsIt = windowStates->find(pid);
                if (wsIt != windowStates->end() && wsIt->second.hasVisibleWindow &&
                    !wsIt->second.isMinimized) {
                    return {false, VetoReason::VisibleGuiWindow,
                            L"Visible Non-Minimized GUI Window"};
                }
            }
            // Protect active AI inference, model staging, and Shared GPU Memory
            if (settings.enableSmartAiOptimization) {
                auto itAi = g_aiLastInferenceTime.find(pid);
                if (itAi != g_aiLastInferenceTime.end()) {
                    auto elapsedSec = std::chrono::duration_cast<std::chrono::seconds>(
                                          now - itAi->second)
                                          .count();
                    if (elapsedSec <
                        static_cast<int64_t>(settings.aiInactivityGraceMinutes) * 60) {
                        return {false, VetoReason::AiInferenceActive,
                                L"Protected Local AI Model / VRAM Shared GPU Memory"};
                    }
                }
            }
            // Protect active voluntary compute and shader staging from working set trimming
            if (parentOf && windowStates) {
                const SystemHardwareProfile& hw = GetHardwareProfile();
                if (IsVoluntaryComputeTask(pid, hProcess, threadCount, cpuPercent,
                                           false, *parentOf, *windowStates,
                                           settings, hw.coreCount, procNames,
                                           isDormantRenderer, freeRamPercent)) {
                    return {false, VetoReason::VoluntaryCompute,
                            L"Protected Compute / Shader / GPU Staging Workload"};
                }
            }
        }
        if (IsPackagedAppCached(pid, hProcess)) {
            return {false, VetoReason::PackagedApp,
                    L"UWP/MSIX App Managed by Windows PLM"};
        }
        if (action == ActionType::ThrottleCpu &&
            settings.enableSmartAiOptimization) {
            auto itAi = g_aiLastInferenceTime.find(pid);
            if (itAi != g_aiLastInferenceTime.end()) {
                bool isGenerating =
                    (std::chrono::duration_cast<std::chrono::seconds>(
                         now - itAi->second)
                         .count() < 10);
                if (isGenerating) {
                    return {false, VetoReason::AiInferenceActive,
                            L"Active Local AI Token Generation"};
                }
            }
        }
        if (action == ActionType::ThrottleCpu && parentOf && windowStates) {
            const SystemHardwareProfile& hw = GetHardwareProfile();
            if (IsVoluntaryComputeTask(pid, hProcess, threadCount, cpuPercent,
                                       isThrottled, *parentOf, *windowStates,
                                       settings, hw.coreCount, procNames)) {
                return {false, VetoReason::VoluntaryCompute,
                        L"Voluntary Cooperative Compute Workload"};
            }
        }
        if (action == ActionType::ThrottleCpu && ioAct.isWritingDisk) {
            return {false, VetoReason::DiskWriteActive,
                    L"Active Disk Write Transfer"};
        }
        if (settings.enableNetworkShielding) {
            bool hasNetSockets =
                (activeNetworkPids && activeNetworkPids->count(pid) != 0);
            if (hasNetSockets && ioAct.isTransferringNetworkOrIo) {
                return {false, VetoReason::NetworkStreaming,
                        L"Active Network Download / Streaming / VoIP"};
            }
        }
        return {true, VetoReason::None, L"Action Approved"};
    }
};

static std::unordered_map<DWORD, std::chrono::steady_clock::time_point> g_lastCalmSampleTime;
static std::unordered_map<DWORD, int> g_singleCoreSatHits;

static void ApplyBackgroundThrottling(const ModSettings& settings,
                                      DWORD foregroundPid) {
    if (!settings.enableBackgroundThrottling) {
        RestoreAllThrottledProcesses();
        return;
    }
    if (foregroundPid == 0)
        return;

    try {
        // If foreground process was throttled or soft-trimmed, restore and erase it immediately
        RestoreAndEraseThrottledProcess(foregroundPid);
        RestoreAndEraseSoftTrimmedProcess(foregroundPid);

        DWORD currentPid = GetCurrentProcessId();

        // Guarantee that the active foreground process never retains a demoted memory priority
        if (foregroundPid != 0 && foregroundPid != 4 && foregroundPid != currentPid) {
            HANDLE hFg = OpenProcess(
                PROCESS_SET_INFORMATION | PROCESS_QUERY_LIMITED_INFORMATION, FALSE,
                foregroundPid);
            if (hFg) {
                SetProcessMemoryPriorityHint(hFg, 5 /* MEMORY_PRIORITY_NORMAL */);
                CloseHandle(hFg);
            }
        }

        auto now = std::chrono::steady_clock::now();

        // Shield active audio sessions from being throttled.
        std::unordered_set<DWORD> rawAudioPids;
        if (settings.enableAudioShielding) {
            rawAudioPids = GetActiveAudioProcessIdsCached(settings);
        }
        std::unordered_set<DWORD> activeNetworkPids;
        if (settings.enableNetworkShielding) {
            activeNetworkPids = GetActiveNetworkProcessIdsCached(settings);
        }

        // Sample overall system CPU usage for ProBalance contention gating.
        double systemCpuPercent = SampleSystemCpuPercent();
        bool systemUnderContention =
            (settings.systemCpuContentionThresholdPercent <= 0) ||
            (systemCpuPercent >= settings.systemCpuContentionThresholdPercent);
        bool systemContentionCleared =
            (settings.systemCpuContentionThresholdPercent > 0) &&
            (systemCpuPercent >= 0.0) &&
            (systemCpuPercent < settings.systemCpuContentionThresholdPercent * 0.7);

        std::vector<ProcessSnapshotEntry> snapshot = CaptureProcessSnapshotCached();
        std::unordered_set<DWORD> alivePids;
        std::unordered_map<DWORD, std::wstring> procNames;
        std::unordered_map<DWORD, std::vector<DWORD>> childrenOf;
        std::unordered_map<DWORD, DWORD> parentOf;
        std::unordered_map<DWORD, DWORD> threadCounts;
        for (const auto& entry : snapshot) {
            alivePids.insert(entry.pid);
            procNames[entry.pid] = entry.name;
            childrenOf[entry.parentPid].push_back(entry.pid);
            parentOf[entry.pid] = entry.parentPid;
            threadCounts[entry.pid] = entry.threadCount;
        }

        std::unordered_map<DWORD, WindowState> windowStates = BuildWindowStateMapCached();

        // Expand audio shield to entire process tree & executable family
        std::unordered_set<DWORD> activeAudioPids =
            ExpandAudioProcessShield(rawAudioPids, snapshot, childrenOf, parentOf, windowStates);

        // Immunize the entire active foreground family from background throttling
        std::unordered_set<DWORD> fgFamilyPids;
        if (foregroundPid != 0) {
            fgFamilyPids.insert(foregroundPid);
            std::vector<DWORD> fgDescendants;
            std::unordered_set<DWORD> visited;
            CollectDescendants(foregroundPid, childrenOf, fgDescendants, visited);
            for (DWORD fgChild : fgDescendants) {
                fgFamilyPids.insert(fgChild);
            }
        }

        // Immunize descendants of visible windows to prevent IPC priority inversions
        std::unordered_set<DWORD> visibleFamilyPids = fgFamilyPids;
        for (const auto& kv : windowStates) {
            if (kv.second.hasVisibleWindow && !kv.second.isMinimized) {
                visibleFamilyPids.insert(kv.first);
                // Do not collect descendants of shell/launcher processes (e.g. explorer.exe);
                // Explorer's visible taskbar/desktop window must not immunize every application in the user session.
                auto itName = procNames.find(kv.first);
                if (itName != procNames.end() && IsShellOrLauncherProcessName(itName->second)) {
                    continue;
                }
                std::vector<DWORD> desc;
                std::unordered_set<DWORD> visited;
                CollectDescendants(kv.first, childrenOf, desc, visited);
                for (DWORD dPid : desc) {
                    visibleFamilyPids.insert(dPid);
                }
            }
        }

        DWORD gameSanctuaryPid = GetLiveGameSanctuaryPid();
        auto sanctuaryRoot = procNames.find(gameSanctuaryPid);
        if (sanctuaryRoot != procNames.end() &&
            !IsShellOrLauncherProcessName(sanctuaryRoot->second)) {
            std::vector<DWORD> sanctuaryDescendants;
            std::unordered_set<DWORD> visited;
            CollectDescendants(gameSanctuaryPid, childrenOf, sanctuaryDescendants, visited);
            visibleFamilyPids.insert(gameSanctuaryPid);
            for (DWORD sanctuaryChild : sanctuaryDescendants) {
                visibleFamilyPids.insert(sanctuaryChild);
            }
        }

        SystemActionArbiter arbiter{settings, currentPid, foregroundPid,
                                    activeAudioPids, visibleFamilyPids, now, &procNames,
                                    &activeNetworkPids};

        // PERF-01: Persistent differential sampling watchlist for calm background processes
        // (file-scope g_lastCalmSampleTime, cleared on sleep/resume)

        for (DWORD pid : alivePids) {
            if (pid == 0 || pid == 4 || pid == currentPid)
                continue;

            // PERF-01: Filter non-interactive Session 0 system services early
            DWORD sessionId = 0;
            if (ProcessIdToSessionId(pid, &sessionId) && sessionId == 0) {
                continue;
            }

            bool isThrottled = false;
            {
                std::lock_guard<std::recursive_mutex> lock(g_priorityMutex);
                isThrottled = (g_throttledProcesses.count(pid) != 0);
            }

            // PERF-01: Differential sampling watchlist.
            // Calm background processes (< 5% CPU in previous cycle and not throttled)
            // are only sampled once every 30 seconds to minimize idle CPU overhead.
            if (!isThrottled) {
                auto itCalm = g_lastCalmSampleTime.find(pid);
                if (itCalm != g_lastCalmSampleTime.end()) {
                    auto elapsedCalm = std::chrono::duration_cast<std::chrono::seconds>(
                                           now - itCalm->second)
                                           .count();
                    if (elapsedCalm < 30) {
                        continue; // Skip querying calm background process
                    }
                }
            }

            const std::wstring& name = procNames[pid];
            auto preCheck = arbiter.EvaluatePreOpen(pid, name, ActionType::ThrottleCpu,
                                                    &windowStates);
            if (!preCheck.isAllowed) {
                if (preCheck.primaryVeto == VetoReason::ForegroundOrFamily ||
                    preCheck.primaryVeto == VetoReason::AudioSessionActive ||
                    preCheck.primaryVeto == VetoReason::VisibleGuiWindow) {
                    RestoreAndEraseThrottledProcess(pid);
                }
                continue;
            }

            HANDLE hProc =
                OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION | PROCESS_SET_INFORMATION | SYNCHRONIZE,
                            FALSE, pid);
            if (!hProc) {
                if (GetLastError() == ERROR_ACCESS_DENIED) {
                    RecordAccessDeniedImmunity(pid);
                    g_accessDeniedCount.fetch_add(1, std::memory_order_relaxed);
                }
                continue;
            }

            double cpuPercent = SampleCpuPercent(pid, hProc);
            if (cpuPercent >= 0.0 && cpuPercent < 5.0 && !isThrottled) {
                g_lastCalmSampleTime[pid] = now;
            } else {
                g_lastCalmSampleTime.erase(pid); // Place on active high-frequency watchlist
            }

            DWORD threads = 0;
            auto itThCnt = threadCounts.find(pid);
            if (itThCnt != threadCounts.end()) {
                threads = itThCnt->second;
            }

            ProcessIoActivity ioAct = GetProcessIoActivity(pid, hProc, settings);

            auto postCheck = arbiter.EvaluatePostOpen(
                pid, hProc, ActionType::ThrottleCpu, ioAct, isThrottled, threads,
                cpuPercent, &parentOf, &windowStates);
            if (!postCheck.isAllowed) {
                if (isThrottled &&
                    (postCheck.primaryVeto == VetoReason::AiInferenceActive ||
                     postCheck.primaryVeto == VetoReason::VoluntaryCompute ||
                     postCheck.primaryVeto == VetoReason::NetworkStreaming)) {
                    RestoreAndEraseThrottledProcess(pid);
                }
                CloseHandle(hProc);
                continue;
            }

            const SystemHardwareProfile& hw = GetHardwareProfile();
            double singleCorePercent = cpuPercent * static_cast<double>(hw.coreCount);
            bool singleCoreRaw = (singleCorePercent >= 80.0);
            bool singleCoreSaturated = false;
            if (singleCoreRaw) {
                int hits = ++g_singleCoreSatHits[pid];
                singleCoreSaturated = (systemUnderContention || hits >= 2);
            } else {
                g_singleCoreSatHits.erase(pid);
            }
            bool isCpuHeavy =
                (cpuPercent >= settings.backgroundCpuThrottleThresholdPercent) ||
                singleCoreSaturated;

            bool isCpuCalm =
                (cpuPercent >= 0) &&
                (cpuPercent < settings.backgroundCpuThrottleThresholdPercent / 2.0) &&
                (singleCorePercent < 40.0);

            bool isNetworkTransfer =
                (activeNetworkPids.count(pid) != 0 &&
                 ioAct.isTransferringNetworkOrIo);

            if (isThrottled &&
                (ioAct.isWritingDisk || isNetworkTransfer)) {
                // Restore every mod-controlled resource before allowing active transfers.
                RestoreAndEraseThrottledProcess(pid);
                isThrottled = false;
            }

            if (isCpuHeavy && !isThrottled && (systemUnderContention || singleCoreSaturated)) {
                DWORD prevPriority = GetPriorityClass(hProc);
                if (PriorityClassToRank(prevPriority) >
                        PriorityClassToRank(IDLE_PRIORITY_CLASS) &&
                    PriorityClassToRank(prevPriority) <=
                        PriorityClassToRank(NORMAL_PRIORITY_CLASS)) {
                    // Floor throttling at BELOW_NORMAL to prevent priority inversion deadlocks on IPC/mutexes
                    DWORD targetThrottlePrio = BELOW_NORMAL_PRIORITY_CLASS;

                    if (PriorityClassToRank(prevPriority) >
                        PriorityClassToRank(targetThrottlePrio)) {
                        ULONG prevIo = GetProcessIoPriorityHint(hProc);
                        ULONG prevMem = GetProcessMemoryPriorityHint(hProc);
                        bool appliedEcoQos = false;
                        bool appliedCpuSets = false;
                        PROCESS_POWER_THROTTLING_STATE origPowerState{};
                        bool hasOrigPower = false;
                        {
                            std::lock_guard<std::recursive_mutex> lock(g_priorityMutex);
                            if (pid != g_currentBoostedPid.load(std::memory_order_relaxed) &&
                                g_throttledProcesses.count(pid) == 0) {
                                if (SetPriorityClass(hProc, targetThrottlePrio)) {
                                    SetProcessMemoryPriorityHint(hProc, 1 /* MEMORY_PRIORITY_VERY_LOW */);

                                    // Never degrade I/O priority or apply EcoQoS on active disk/network transfers
                                    if (!ioAct.isWritingDisk && !isNetworkTransfer) {
                                        SetProcessIoPriorityHint(hProc, IoPriorityLow);
                                        if (settings.enableEcoQosManagement) {
                                            PROCESS_POWER_THROTTLING_STATE currentPower{};
                                            bool hasPowerInfo = QueryProcessEcoQoS(hProc, &currentPower);
                                            bool isExplicitOptOut = hasPowerInfo &&
                                                                    (currentPower.ControlMask & PROCESS_POWER_THROTTLING_EXECUTION_SPEED) &&
                                                                    !(currentPower.StateMask & PROCESS_POWER_THROTTLING_EXECUTION_SPEED);

                                            if (!isExplicitOptOut) {
                                                if (hasPowerInfo) {
                                                    origPowerState = currentPower;
                                                    hasOrigPower = true;
                                                }
                                                appliedEcoQos =
                                                    SetProcessEcoQoS(hProc, /*enableThrottling=*/true);
                                            }
                                        }
                                    }

                                    // Hybrid Architecture: Confine throttled background process to E-cores
                                    const SystemHardwareProfile& hwProfile = GetHardwareProfile();
                                    if (settings.enableBackgroundCpuSets && hwProfile.isHybridCpu &&
                                        g_pfnSetProcessDefaultCpuSets && !hwProfile.eCoreCpuSetIds.empty()) {
                                        if (g_pfnSetProcessDefaultCpuSets(
                                                hProc, hwProfile.eCoreCpuSetIds.data(),
                                                static_cast<ULONG>(hwProfile.eCoreCpuSetIds.size()))) {
                                            appliedCpuSets = true;
                                        }
                                    }

                                    g_sessionThrottleTransitions.fetch_add(1, std::memory_order_relaxed);
                                    Wh_Log(
                                        L"[Throttler] Throttling background %s (PID %u): CPU load %.1f%% >= %d%% -> Priority: %s | I/O: Low%s%s",
                                        name.c_str(), pid, cpuPercent,
                                        settings.backgroundCpuThrottleThresholdPercent,
                                        L"BelowNormal",
                                        appliedEcoQos ? L" | EcoQoS" : L"",
                                        appliedCpuSets ? L" | E-Cores Confined" : L"");

                                    g_throttledProcesses[pid] = {hProc, prevPriority, prevIo,
                                                                 prevMem, appliedEcoQos, origPowerState,
                                                                 hasOrigPower, appliedCpuSets, 0};

                                    hProc = nullptr;
                                    // Transferred handle ownership to g_throttledProcesses to prevent PID reuse
                                }
                            }
                        }
                    }
                }
            } else if (isThrottled && (isCpuCalm || systemContentionCleared)) {
                RestoreAndEraseThrottledProcess(pid);
            } else if (isThrottled && cpuPercent < 0) {
                // Restore process after 5 consecutive missing CPU samples
                bool shouldRestore = false;
                {
                    std::lock_guard<std::recursive_mutex> lock(g_priorityMutex);
                    auto itTh = g_throttledProcesses.find(pid);
                    if (itTh != g_throttledProcesses.end()) {
                        if (++itTh->second.staleSampleCount >= 5) {
                            shouldRestore = true;
                        }
                    }
                }
                if (shouldRestore) {
                    RestoreAndEraseThrottledProcess(pid);
                }
            } else if (isThrottled) {
                std::lock_guard<std::recursive_mutex> lock(g_priorityMutex);
                auto itTh = g_throttledProcesses.find(pid);
                if (itTh != g_throttledProcesses.end()) {
                    itTh->second.staleSampleCount = 0;
                }
            }

            if (hProc) {
                CloseHandle(hProc);
            }
        }

        std::vector<HANDLE> deadHandles;
        {
            std::lock_guard<std::recursive_mutex> lock(g_priorityMutex);
            for (auto it = g_throttledProcesses.begin();
                 it != g_throttledProcesses.end();) {
                if (IsProcessTerminated(it->second.hProcess) ||
                    alivePids.count(it->first) == 0) {
                    deadHandles.push_back(it->second.hProcess);
                    it = g_throttledProcesses.erase(it);
                } else {
                    ++it;
                }
            }
        }
        for (HANDLE h : deadHandles) {
            if (h) {
                CloseHandle(h);
            }
        }

        PruneDeadPids(g_cpuSamples, alivePids);
        PruneDeadPids(g_lastCalmSampleTime, alivePids);
        PruneDeadPids(g_singleCoreSatHits, alivePids);
        PruneIdentityCache(alivePids);
        PruneDeadPids(g_ioSamples, alivePids);
        PruneDeadPids(g_ioLastWriteBurst, alivePids);
        PruneDeadPids(g_audioWorkerSamples, alivePids);
        PruneDeadPids(g_audioWorkerActiveUntil, alivePids);
        PruneDeadPids(g_aiLastInferenceTime, alivePids);
        PruneDeadPids(g_aiLastWorkingSetSize, alivePids);
        PruneDeadPids(g_aiProcessCache, alivePids);
        {
            std::lock_guard<std::mutex> lock(g_focusMapMutex);
            PruneDeadPids(g_processLastFocusedTime, alivePids);
            PruneDeadPids(g_processLastMinimizedTime, alivePids);
        }
        PruneAccessDeniedImmunity(alivePids);
        PruneClassifyCache(alivePids);
    } catch (const std::exception& ex) {
        Wh_Log(L"[THROTTLE] Exception in ApplyBackgroundThrottling: %S", ex.what());
    } catch (...) {
        Wh_Log(L"[THROTTLE] Unknown exception in ApplyBackgroundThrottling");
    }
}

// ---------------------------------------------------------------------------
// Fullscreen / Direct3D & Windows GameConfigStore Game Detection
// ---------------------------------------------------------------------------

static std::mutex g_gameConfigStoreMutex;
static std::unordered_set<std::wstring> g_gameConfigStoreFullPaths;
static std::chrono::steady_clock::time_point g_lastGameConfigStoreScan{};

static void RefreshGameConfigStoreCache() {
    auto now = std::chrono::steady_clock::now();
    std::lock_guard<std::mutex> lock(g_gameConfigStoreMutex);
    if (g_lastGameConfigStoreScan.time_since_epoch().count() != 0 &&
        std::chrono::duration_cast<std::chrono::minutes>(now - g_lastGameConfigStoreScan).count() < 10) {
        return; // Cache valid for 10 minutes
    }
    g_gameConfigStoreFullPaths.clear();
    try {
        HKEY hParent = nullptr;
        if (RegOpenKeyExW(HKEY_CURRENT_USER, L"System\\GameConfigStore\\Children", 0, KEY_READ, &hParent) == ERROR_SUCCESS) {
            DWORD subkeyCount = 0;
            DWORD maxSubkeyLen = 0;
            if (RegQueryInfoKeyW(hParent, nullptr, nullptr, nullptr, &subkeyCount, &maxSubkeyLen, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr) == ERROR_SUCCESS) {
                if (maxSubkeyLen == 0 || maxSubkeyLen > 1024) {
                    maxSubkeyLen = 260;
                }
                std::vector<wchar_t> subkeyName(maxSubkeyLen + 1);
                for (DWORD i = 0; i < subkeyCount; ++i) {
                    DWORD nameLen = static_cast<DWORD>(subkeyName.size());
                    if (RegEnumKeyExW(hParent, i, subkeyName.data(), &nameLen, nullptr, nullptr, nullptr, nullptr) == ERROR_SUCCESS) {
                        HKEY hSub = nullptr;
                        if (RegOpenKeyExW(hParent, subkeyName.data(), 0, KEY_READ, &hSub) == ERROR_SUCCESS) {
                            wchar_t pathBuf[MAX_PATH]{};
                            DWORD flags = 0;
                            DWORD flagsSize = sizeof(flags);
                            DWORD flagsType = 0;
                            bool isGame = true;
                            if (RegQueryValueExW(hSub, L"Flags", nullptr, &flagsType, reinterpret_cast<LPBYTE>(&flags), &flagsSize) == ERROR_SUCCESS && flagsType == REG_DWORD) {
                                // Flags bitmask: 0x1 = Game title registered in Windows, 0x10 = Xbox GameDVR monitored game
                                if ((flags & 0x11) == 0) {
                                    isGame = false;
                                }
                            }
                            if (isGame) {
                                DWORD bufSize = sizeof(pathBuf);
                                if (RegGetValueW(hSub, nullptr, L"MatchedExeFullPath", RRF_RT_REG_SZ, nullptr, pathBuf, &bufSize) == ERROR_SUCCESS && pathBuf[0] != L'\0') {
                                    g_gameConfigStoreFullPaths.insert(ToLower(pathBuf));
                                }
                            }
                            RegCloseKey(hSub);
                        }
                    }
                }
            }
            RegCloseKey(hParent);
        }
    } catch (const std::exception& ex) {
        Wh_Log(L"[GAMING] Exception in RefreshGameConfigStoreCache: %S", ex.what());
    } catch (...) {
        Wh_Log(L"[GAMING] Unknown exception in RefreshGameConfigStoreCache");
    }
    g_lastGameConfigStoreScan = now;
}

static bool IsRegisteredWindowsGame(HANDLE hProc) {
    if (!hProc) {
        return false;
    }
    RefreshGameConfigStoreCache();
    wchar_t imagePath[MAX_PATH]{};
    DWORD pathLen = _countof(imagePath);
    if (!QueryFullProcessImageNameW(hProc, 0, imagePath, &pathLen) || pathLen == 0) {
        return false;
    }
    std::lock_guard<std::mutex> lock(g_gameConfigStoreMutex);
    return (g_gameConfigStoreFullPaths.count(ToLower(imagePath)) != 0);
}

static bool IsLikelyGameOrFullscreenWindow(HWND hwnd, DWORD pid) {
    if (!hwnd || !IsWindowVisible(hwnd) || pid == 0)
        return false;

    // Exclude shell and desktop window classes carrying WS_POPUP to prevent false-positive sweeps
    wchar_t className[64]{};
    GetClassNameW(hwnd, className, _countof(className));
    static const std::unordered_set<std::wstring> kSystemClasses = {
        L"Shell_TrayWnd",
        L"Progman",
        L"WorkerW",
        L"#32768", // Win32 menu
        L"#32769", // Desktop
        L"tooltips_class32",
        L"IME",
        L"MSCTFIME UI",
        L"Windows.UI.Core.CoreWindow", // UWP shell overlays
        L"ApplicationFrameWindow",     // UWP / Modern App frame
        L"Windows.UI.Composition.DesktopWindowContentBridge",
        L"XamlExplorerHostIslandWindow",
        L"MultitaskingViewFrame",
        L"ForegroundStaging"};
    if (kSystemClasses.count(className) != 0)
        return false;

    // Resolve process name first so Windows shell/system processes (e.g. explorer.exe loading dxgi/d3d11)
    // can never be misclassified as a 3D game.
    std::wstring procName;
    std::vector<ProcessSnapshotEntry> snapshot = CaptureProcessSnapshotCached();
    for (const auto& entry : snapshot) {
        if (entry.pid == pid) {
            procName = entry.name;
            break;
        }
    }
    if (!procName.empty() &&
        (IsShellOrLauncherProcessName(procName) ||
         IsEssentialSystemSecurityProcess(procName))) {
        return false;
    }

    // Direct3D exclusive fullscreen check (fast-path, Windows Shell certified).
    if (g_pfnSHQueryUserNotificationState) {
        QUERY_USER_NOTIFICATION_STATE quns = QUNS_NOT_PRESENT;
        if (SUCCEEDED(g_pfnSHQueryUserNotificationState(&quns))) {
            if (quns == QUNS_RUNNING_D3D_FULL_SCREEN) {
                return true;
            }
        }
    }

    // Official Windows Game Bar / GameConfigStore registry check (exact full path only)
    HANDLE hProc = OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION, FALSE, pid);
    std::wstring cmdLine;
    if (hProc) {
        bool regGame = IsRegisteredWindowsGame(hProc);
        if (regGame) {
            CloseHandle(hProc);
            return true;
        }
        cmdLine = GetProcessCommandLineCached(pid, hProc);
        CloseHandle(hProc);
    }

    // Check borderless windowed mode covering monitor:
    // Exclude browsers (fullscreen video/F11), Electron apps, video players, and IDEs,
    // and require at least one 3D graphics DLL loaded in the process.
    HMONITOR hMon = MonitorFromWindow(hwnd, MONITOR_DEFAULTTONULL);
    if (hMon) {
        MONITORINFO mi{};
        mi.cbSize = sizeof(mi);
        if (GetMonitorInfoW(hMon, &mi)) {
            RECT rc{};
            if (GetWindowRect(hwnd, &rc)) {
                if (rc.left <= mi.rcMonitor.left && rc.top <= mi.rcMonitor.top &&
                    rc.right >= mi.rcMonitor.right && rc.bottom >= mi.rcMonitor.bottom) {
                    LONG style = GetWindowLongW(hwnd, GWL_STYLE);
                    if (!(style & WS_THICKFRAME) && !(style & WS_CAPTION)) {
                        if (IsKnownBrowserProcessName(procName) ||
                            IsKnownHeavyElectronApp(procName) ||
                            IsKnownMediaPlayerOrIde(procName) ||
                            IsBrowserRendererCommandLine(cmdLine)) {
                            return false;
                        }
                        return DoesProcessLoad3dGraphicsModules(pid).value_or(true);
                    }
                }
            }
        }
    }

    return false;
}

static void MaybeRequestGameSweep(DWORD pid, HWND hwnd,
                                  const ModSettings& settings) {
    if (!settings.enableGameModeDetection || pid == 0)
        return;
    if (!IsLikelyGameOrFullscreenWindow(hwnd, pid))
        return;

    // Keep the detected game family protected after Alt-Tab while Unity continues
    // streaming assets, compiling shaders, or writing save data in the background.
    SetGameSanctuary(pid);

    if (pid == g_lastGameSweepPid)
        return;

    auto now = std::chrono::steady_clock::now();
    auto elapsedMin = std::chrono::duration_cast<std::chrono::minutes>(
                          now - g_lastGameSweepTime)
                          .count();
    if (elapsedMin < 2)
        return;

    MEMORYSTATUSEX mem{};
    mem.dwLength = sizeof(mem);
    if (GlobalMemoryStatusEx(&mem)) {
        double freeRamPercent =
            (static_cast<double>(mem.ullAvailPhys) / mem.ullTotalPhys) * 100.0;
        if (freeRamPercent > 25.0) {
            return;
        }
    }

    g_lastGameSweepPid = pid;
    g_lastGameSweepTime = now;

    Wh_Log(
        L"[Sanctuary] 3D / Fullscreen game detected (PID %u). Requesting pre-game RAM sweep...",
        pid);

    g_gameSweepRequested.store(true);
    SignalWakeEvent();
}

// ---------------------------------------------------------------------------
// Working-Set Trimming
// ---------------------------------------------------------------------------

struct AppTrimEntry {
    std::wstring procName;
    DWORD pid = 0;
    bool isSoftTrim = false;
    SIZE_T bytesFreed = 0;
    SIZE_T beforeBytes = 0;
    SIZE_T afterBytes = 0;
};

struct TrimStats {
    DWORD processesTrimmed = 0;
    DWORD processesSoftTrimmed = 0;
    DWORD processesHardTrimmed = 0;
    DWORD processesSkippedRecent = 0;
    SIZE_T bytesReclaimed = 0;
    std::vector<AppTrimEntry> topApps;
};

struct TrimAttemptResult {
    bool trimmed = false;
    bool isSoftTrim = false;
    SIZE_T freedBytes = 0;
    SIZE_T beforeBytes = 0;
    SIZE_T afterBytes = 0;
};

struct PageFaultBackoffEntry {
    uint64_t creationTime = 0;
    DWORD lastFaultCount = 0;
    int cooldownSec = 180;
};

static std::mutex g_pageFaultBackoffMutex;
static std::unordered_map<DWORD, PageFaultBackoffEntry> g_pageFaultBackoff;

static int GetProcessTrimBackoffCooldownSec(DWORD pid, uint64_t creationTime) {
    if (creationTime == 0) {
        return 180;
    }
    std::lock_guard<std::mutex> lock(g_pageFaultBackoffMutex);
    auto it = g_pageFaultBackoff.find(pid);
    if (it == g_pageFaultBackoff.end() || it->second.creationTime != creationTime) {
        return 180;
    }
    return it->second.cooldownSec;
}

static void RecordHardTrimPageFaultSample(DWORD pid,
                                          uint64_t creationTime,
                                          DWORD currentFaultCount) {
    if (creationTime == 0) {
        return;
    }
    std::lock_guard<std::mutex> lock(g_pageFaultBackoffMutex);
    auto it = g_pageFaultBackoff.find(pid);
    if (it == g_pageFaultBackoff.end() || it->second.creationTime != creationTime) {
        g_pageFaultBackoff[pid] = {creationTime, currentFaultCount, 180};
        return;
    }
    DWORD deltaFaults = (currentFaultCount >= it->second.lastFaultCount)
                            ? (currentFaultCount - it->second.lastFaultCount)
                            : 0;
    if (deltaFaults >= 5000) {
        it->second.cooldownSec = (it->second.cooldownSec < 600) ? 600 : 1800;
    } else {
        it->second.cooldownSec = 180;
    }
    it->second.lastFaultCount = currentFaultCount;
}

static void PrunePageFaultBackoff(const std::unordered_set<DWORD>& alivePids) {
    std::lock_guard<std::mutex> lock(g_pageFaultBackoffMutex);
    for (auto it = g_pageFaultBackoff.begin(); it != g_pageFaultBackoff.end();) {
        if (alivePids.count(it->first) == 0) {
            it = g_pageFaultBackoff.erase(it);
        } else {
            ++it;
        }
    }
}

static bool IsCurrentSystemUnderRamPressureForHardTrim(const ModSettings& settings) {
    MEMORYSTATUSEX mem{};
    mem.dwLength = sizeof(mem);
    if (!GlobalMemoryStatusEx(&mem) || mem.ullTotalPhys == 0) {
        return false;
    }
    double totalGb = static_cast<double>(mem.ullTotalPhys) / (1024.0 * 1024.0 * 1024.0);
    double availGb = static_cast<double>(mem.ullAvailPhys) / (1024.0 * 1024.0 * 1024.0);
    return IsHardTrimPermittedByRamPressure(settings.freeRamThresholdPercent, totalGb, availGb);
}

static TrimAttemptResult
TryTrimProcess(DWORD pid, const std::wstring& procName,
               const SystemActionArbiter& arbiter,
               const std::unordered_map<DWORD, WindowState>* windowStates = nullptr,
               bool emergency = false,
               bool forceHardTrim = false,
               const std::unordered_map<DWORD, DWORD>* parentOf = nullptr,
               DWORD threadCount = 0,
               double cpuPercent = 0.0,
               bool capOnly = false,
               bool isDormantRenderer = false,
               double freeRamPercent = 100.0) {
    TrimAttemptResult result;
    const ModSettings& settings = arbiter.settings;
    auto now = arbiter.now;
    const SystemHardwareProfile& hw = GetHardwareProfile();
    int effectiveCapMb = GetEffectiveElectronCapMb(settings.electronMemoryCapMb, hw.totalRamGb);

    if (IsInList(procName, settings.excludedProcesses) ||
        IsEssentialSystemSecurityProcess(procName)) {
        return result;
    }

    if (IsAccessDeniedImmune(pid))
        return result;

    // Request PROCESS_SET_QUOTA only for hard trim operations (soft trim needs only PROCESS_SET_INFORMATION + SYNCHRONIZE)
    DWORD accessRights =
        PROCESS_SET_INFORMATION | PROCESS_QUERY_LIMITED_INFORMATION | SYNCHRONIZE;
    if (forceHardTrim || emergency) {
        accessRights |= PROCESS_SET_QUOTA;
    }

    HANDLE hProc = OpenProcess(accessRights, FALSE, pid);
    if (!hProc) {
        if (GetLastError() == ERROR_ACCESS_DENIED) {
            RecordAccessDeniedImmunity(pid);
            g_accessDeniedCount.fetch_add(1, std::memory_order_relaxed);
        }
        return result;
    }

    uint64_t origCreationTime = GetProcessCreationTimeU64(hProc);

    // Fast-path: When invoked strictly for early memory cap enforcement (capOnly),
    // pre-screen working set size and runtime type before expensive I/O, CPU, and thread analysis.
    if (capOnly) {
        PROCESS_MEMORY_COUNTERS_EX pmcPre{};
        pmcPre.cb = sizeof(pmcPre);
        if (GetProcessMemoryInfo(
                hProc, reinterpret_cast<PROCESS_MEMORY_COUNTERS*>(&pmcPre),
                sizeof(pmcPre))) {
            SIZE_T wsMbPre = pmcPre.WorkingSetSize / (1024ULL * 1024ULL);
            if (wsMbPre < static_cast<SIZE_T>(effectiveCapMb)) {
                CloseHandle(hProc);
                return result;
            }
            bool isTargetListedPre =
                (!settings.customTargetList.empty() &&
                 IsInList(procName, settings.customTargetList)) ||
                IsWebOrElectronRuntime(pid, hProc, procName);
            if (!isTargetListedPre) {
                CloseHandle(hProc);
                return result;
            }
        } else {
            CloseHandle(hProc);
            return result;
        }
    }

    ProcessIoActivity ioAct = GetProcessIoActivity(pid, hProc, settings);
    if (cpuPercent <= 0.0) {
        cpuPercent = SampleCpuPercent(pid, hProc);
    }
    auto postCheck = arbiter.EvaluatePostOpen(
        pid, hProc, ActionType::TrimWorkingSet, ioAct, false, threadCount, cpuPercent, parentOf,
        windowStates, isDormantRenderer, freeRamPercent);
    if (!postCheck.isAllowed) {
        CloseHandle(hProc);
        return result;
    }

    PROCESS_MEMORY_COUNTERS_EX pmc;
    ZeroMemory(&pmc, sizeof(pmc));
    pmc.cb = sizeof(pmc);

    if (GetProcessMemoryInfo(hProc,
                             reinterpret_cast<PROCESS_MEMORY_COUNTERS*>(&pmc),
                             sizeof(pmc))) {
        SIZE_T wsMb = pmc.WorkingSetSize / (1024ULL * 1024ULL);
        bool isTargetListed = (!settings.customTargetList.empty() &&
                               IsInList(procName, settings.customTargetList)) ||
                              IsWebOrElectronRuntime(pid, hProc, procName);
        bool isMemoryCapExceeded =
            settings.enableElectronMemoryCap && isTargetListed &&
            (wsMb >= static_cast<SIZE_T>(effectiveCapMb));

        if (capOnly && !isMemoryCapExceeded) {
            CloseHandle(hProc);
            return result;
        }

        if (wsMb >= settings.minProcessMemoryToTrimMb) {
            if (!forceHardTrim) {
                int cooldownSec = GetProcessTrimBackoffCooldownSec(pid, origCreationTime);
                auto itTrim = g_processLastTrimmed.find(pid);
                if (itTrim != g_processLastTrimmed.end()) {
                    auto diffSec = std::chrono::duration_cast<std::chrono::seconds>(
                                       now - itTrim->second)
                                       .count();
                    if (diffSec < cooldownSec) {
                        CloseHandle(hProc);
                        return result;
                    }
                }
            }

            // Hard eviction (SetProcessWorkingSetSize) is reserved for emergency pressure,
            // explicit forceHardTrim, or memory caps ONLY when the system is actually under
            // adaptive RAM pressure (above threshold, downgrade cleanly to MEMORY_PRIORITY_LOW).
            bool allowCapHardTrim =
                isMemoryCapExceeded && IsCurrentSystemUnderRamPressureForHardTrim(settings);
            if (forceHardTrim || emergency || allowCapHardTrim) {
                // If hard trim is requested due to memory cap but handle lacks quota, attempt upgrade
                if (!(accessRights & PROCESS_SET_QUOTA)) {
                    HANDLE hQuotaProc = OpenProcess(
                        accessRights | PROCESS_SET_QUOTA, FALSE, pid);
                    if (hQuotaProc) {
                        // Security TOCTOU guard: verify CreationTime matches before acting on upgraded handle
                        uint64_t upgradedCt = GetProcessCreationTimeU64(hQuotaProc);
                        if (origCreationTime != 0 && upgradedCt == origCreationTime) {
                            CloseHandle(hProc);
                            hProc = hQuotaProc;
                            accessRights |= PROCESS_SET_QUOTA;
                        } else {
                            CloseHandle(hQuotaProc);
                        }
                    }
                }

                if (accessRights & PROCESS_SET_QUOTA) {
                    SIZE_T beforeBytes = pmc.WorkingSetSize;
                    if (SetProcessWorkingSetSize(hProc, static_cast<SIZE_T>(-1),
                                                 static_cast<SIZE_T>(-1))) {
                        g_processLastTrimmed[pid] = now;
                        g_aiLastWorkingSetSize.erase(pid);
                        RecordHardTrimPageFaultSample(pid, origCreationTime, pmc.PageFaultCount);

                        PROCESS_MEMORY_COUNTERS_EX afterPmc;
                        ZeroMemory(&afterPmc, sizeof(afterPmc));
                        afterPmc.cb = sizeof(afterPmc);
                        if (GetProcessMemoryInfo(
                                hProc,
                                reinterpret_cast<PROCESS_MEMORY_COUNTERS*>(&afterPmc),
                                sizeof(afterPmc))) {
                            if (beforeBytes > afterPmc.WorkingSetSize) {
                                result.trimmed = true;
                                result.isSoftTrim = false;
                                result.beforeBytes = beforeBytes;
                                result.afterBytes = afterPmc.WorkingSetSize;
                                result.freedBytes =
                                    beforeBytes - afterPmc.WorkingSetSize;
                            }
                        }
                    }
                } else {
                    // Fall back to soft trim
                    ULONG currentMemPri = GetProcessMemoryPriorityHint(hProc);
                    if (currentMemPri > 2 /* MEMORY_PRIORITY_LOW */) {
                        {
                            std::lock_guard<std::recursive_mutex> lock(g_priorityMutex);
                            if (g_softTrimmedProcesses.count(pid) == 0) {
                                HANDLE hHeld = nullptr;
                                if (DuplicateHandle(
                                        GetCurrentProcess(), hProc, GetCurrentProcess(),
                                        &hHeld,
                                        PROCESS_SET_INFORMATION | PROCESS_QUERY_LIMITED_INFORMATION | SYNCHRONIZE,
                                        FALSE, 0)) {
                                    g_softTrimmedProcesses[pid] = {hHeld, currentMemPri};
                                }
                            }
                        }
                        SetProcessMemoryPriorityHint(
                            hProc, 2 /* MEMORY_PRIORITY_LOW */);
                        g_processLastTrimmed[pid] = now;

                        result.trimmed = true;
                        result.isSoftTrim = true;
                        result.beforeBytes = pmc.WorkingSetSize;
                        result.afterBytes = pmc.WorkingSetSize;
                        result.freedBytes = 0;
                    }
                }
            } else {
                // Soft trim: demote memory priority to let standby list manager gradually reclaim pages
                ULONG currentMemPri = GetProcessMemoryPriorityHint(hProc);
                if (currentMemPri > 2 /* MEMORY_PRIORITY_LOW */) {
                    {
                        std::lock_guard<std::recursive_mutex> lock(g_priorityMutex);
                        if (g_softTrimmedProcesses.count(pid) == 0) {
                            HANDLE hHeld = nullptr;
                            if (DuplicateHandle(
                                    GetCurrentProcess(), hProc, GetCurrentProcess(),
                                    &hHeld,
                                    PROCESS_SET_INFORMATION | PROCESS_QUERY_LIMITED_INFORMATION | SYNCHRONIZE,
                                    FALSE, 0)) {
                                g_softTrimmedProcesses[pid] = {hHeld, currentMemPri};
                            }
                        }
                    }
                    SetProcessMemoryPriorityHint(
                        hProc, 2 /* MEMORY_PRIORITY_LOW */);
                    g_processLastTrimmed[pid] = now;

                    result.trimmed = true;
                    result.isSoftTrim = true;
                    result.beforeBytes = pmc.WorkingSetSize;
                    result.afterBytes = pmc.WorkingSetSize;
                    result.freedBytes = 0;
                }
            }
        }
    }

    CloseHandle(hProc);
    return result;
}

// Autonomous Early Memory Cap Pass: enforces quota limits on targeted apps (e.g. Electron helpers)
// periodically (every 60s) without waiting for system-wide RAM pressure, routed through arbiter guards.
static void PerformEarlyMemoryCapSweep(const ModSettings& settings, DWORD foregroundPid) {
    if (!settings.enableElectronMemoryCap) {
        return;
    }

    static std::chrono::steady_clock::time_point s_lastCapPassTime{};
    auto now = std::chrono::steady_clock::now();
    auto elapsedSec =
        std::chrono::duration_cast<std::chrono::seconds>(now - s_lastCapPassTime).count();
    if (elapsedSec < 60) {
        return;
    }
    s_lastCapPassTime = now;

    std::vector<ProcessSnapshotEntry> processList = CaptureProcessSnapshotCached();
    DWORD currentPid = GetCurrentProcessId();

    std::unordered_map<DWORD, std::vector<DWORD>> childrenOf;
    std::unordered_map<DWORD, DWORD> parentOf;
    std::unordered_map<DWORD, std::wstring> procNames;
    for (const auto& entry : processList) {
        childrenOf[entry.parentPid].push_back(entry.pid);
        parentOf[entry.pid] = entry.parentPid;
        procNames[entry.pid] = entry.name;
    }

    std::unordered_map<DWORD, WindowState> windowStates = BuildWindowStateMapCached();

    std::unordered_set<DWORD> rawAudioPids;
    if (settings.enableAudioShielding) {
        rawAudioPids = GetActiveAudioProcessIdsCached(settings);
    }
    std::unordered_set<DWORD> activeAudioPids =
        ExpandAudioProcessShield(rawAudioPids, processList, childrenOf, parentOf, windowStates);

    std::unordered_set<DWORD> activeNetworkPids;
    if (settings.enableNetworkShielding) {
        activeNetworkPids = GetActiveNetworkProcessIdsCached(settings);
    }

    std::unordered_set<DWORD> immuneFamilyPids;
    if (foregroundPid != 0) {
        immuneFamilyPids.insert(foregroundPid);
        std::vector<DWORD> fgDescendants;
        std::unordered_set<DWORD> visited;
        CollectDescendants(foregroundPid, childrenOf, fgDescendants, visited);
        for (DWORD fgChild : fgDescendants) {
            immuneFamilyPids.insert(fgChild);
        }
    }

    for (const auto& kv : windowStates) {
        if (kv.second.hasVisibleWindow && !kv.second.isMinimized) {
            immuneFamilyPids.insert(kv.first);
            auto itName = procNames.find(kv.first);
            if (itName != procNames.end() && IsShellOrLauncherProcessName(itName->second)) {
                continue;
            }
            std::vector<DWORD> desc;
            std::unordered_set<DWORD> visited;
            CollectDescendants(kv.first, childrenOf, desc, visited);
            for (DWORD dPid : desc) {
                immuneFamilyPids.insert(dPid);
            }
        }
    }

    DWORD gameSanctuaryPid = GetLiveGameSanctuaryPid();
    if (gameSanctuaryPid != 0) {
        auto itSanctName = procNames.find(gameSanctuaryPid);
        if (itSanctName == procNames.end() ||
            !IsShellOrLauncherProcessName(itSanctName->second)) {
            immuneFamilyPids.insert(gameSanctuaryPid);
            std::vector<DWORD> sanctuaryDescendants;
            std::unordered_set<DWORD> visited;
            CollectDescendants(gameSanctuaryPid, childrenOf, sanctuaryDescendants, visited);
            for (DWORD sChild : sanctuaryDescendants) {
                immuneFamilyPids.insert(sChild);
            }
        }
    }

    SystemActionArbiter arbiter{settings, currentPid, foregroundPid,
                                activeAudioPids, immuneFamilyPids, now, &procNames,
                                &activeNetworkPids};

    int64_t graceSeconds = static_cast<int64_t>(settings.recentActivityGraceMinutes) * 60;

    for (const auto& entry : processList) {
        DWORD pid = entry.pid;
        if (immuneFamilyPids.count(pid) != 0) {
            continue;
        }

        auto preDec = arbiter.EvaluatePreOpen(pid, entry.name, ActionType::TrimWorkingSet,
                                              &windowStates, graceSeconds);
        if (!preDec.isAllowed) {
            continue;
        }

        TrimAttemptResult attempt = TryTrimProcess(
            pid, entry.name, arbiter, &windowStates,
            /*emergency=*/false, /*forceHardTrim=*/false, &parentOf,
            entry.threadCount, /*cpuPercent=*/0.0, /*capOnly=*/true);

        if (attempt.trimmed && !attempt.isSoftTrim) {
            const SystemHardwareProfile& hwLog = GetHardwareProfile();
            int capLogMb = GetEffectiveElectronCapMb(settings.electronMemoryCapMb, hwLog.totalRamGb);
            g_sessionProcessesTrimmedTotal.fetch_add(1, std::memory_order_relaxed);
            g_sessionBytesReclaimed.fetch_add(attempt.freedBytes, std::memory_order_relaxed);
            Wh_Log(
                L"[Memory] [Early Memory Cap] Enforced cap on %s (PID %u): %zu MB >= %d MB limit (reclaimed %zu MB)",
                entry.name.c_str(), pid,
                static_cast<size_t>(attempt.beforeBytes / (1024ULL * 1024ULL)),
                capLogMb,
                static_cast<size_t>(attempt.freedBytes / (1024ULL * 1024ULL)));
        }
    }
}

static TrimStats TrimBackgroundWorkingSets(const ModSettings& settings,
                                           DWORD foregroundPid,
                                           double freeRamPercent,
                                           bool emergency = false,
                                           bool hogsOnly = false,
                                           bool forceHardTrim = false) {
    TrimStats stats;
    auto now = std::chrono::steady_clock::now();

    bool isMultiTasking =
        settings.enableMultitaskingAdaptation && IsActiveMultiTaskingMode();

    int effectiveGraceMinutes = settings.recentActivityGraceMinutes;
    if (isMultiTasking) {
        effectiveGraceMinutes *= 4;
    } else if (freeRamPercent >= 30.0) {
        effectiveGraceMinutes *= 2;
    }
    int64_t graceSeconds = static_cast<int64_t>(effectiveGraceMinutes) * 60;

    std::unordered_set<DWORD> rawAudioPids;
    if (settings.enableAudioShielding) {
        rawAudioPids = GetActiveAudioProcessIdsCached(settings);
    }
    std::unordered_set<DWORD> activeNetworkPids;
    if (settings.enableNetworkShielding) {
        activeNetworkPids = GetActiveNetworkProcessIdsCached(settings);
    }

    DWORD currentPid = GetCurrentProcessId();
    std::vector<ProcessSnapshotEntry> processList =
        CaptureProcessSnapshotCached();
    std::unordered_set<DWORD> alivePids;
    for (const auto& entry : processList) {
        alivePids.insert(entry.pid);
    }

    std::unordered_map<DWORD, std::vector<DWORD>> childrenOf;
    std::unordered_map<DWORD, DWORD> parentOf;
    std::unordered_map<DWORD, const ProcessSnapshotEntry*> byPid;
    std::unordered_map<DWORD, std::wstring> procNames;
    for (const auto& entry : processList) {
        childrenOf[entry.parentPid].push_back(entry.pid);
        parentOf[entry.pid] = entry.parentPid;
        byPid[entry.pid] = &entry;
        procNames[entry.pid] = entry.name;
    }

    std::unordered_map<DWORD, WindowState> windowStates = BuildWindowStateMapCached();

    // Expand audio shielding to the whole process tree & executable family
    std::unordered_set<DWORD> activeAudioPids =
        ExpandAudioProcessShield(rawAudioPids, processList, childrenOf, parentOf, windowStates);

    auto isRendererPid = [&](DWORD p) -> bool {
        if (!settings.enableBrowserTabTrim || IsAccessDeniedImmune(p)) {
            return false;
        }
        HANDLE hP = OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION, FALSE, p);
        if (!hP) {
            if (GetLastError() == ERROR_ACCESS_DENIED) {
                RecordAccessDeniedImmunity(p);
            }
            return false;
        }
        std::wstring cmd = GetProcessCommandLineCached(p, hP);
        CloseHandle(hP);
        return IsBrowserRendererCommandLine(cmd);
    };

    std::vector<AppTrimEntry> trimmedEntries;
    std::unordered_set<DWORD> immuneFamilyPids;
    if (foregroundPid != 0) {
        immuneFamilyPids.insert(foregroundPid);
        std::vector<DWORD> fgDescendants;
        std::unordered_set<DWORD> visited;
        CollectDescendants(foregroundPid, childrenOf, fgDescendants, visited);
        for (DWORD fgChild : fgDescendants) {
            // Do not immunize browser tab renderer children so the dedicated browser pass
            // can downgrade/trim dormant tabs even while the browser window is visible.
            if (isRendererPid(fgChild)) {
                continue;
            }
            immuneFamilyPids.insert(fgChild);
        }
    }

    // Immunize descendants of visible non-minimized windows (e.g. apps on secondary monitors)
    // while RAM is comfortable (> 20% free). Under high pressure (<= 20% free), rely on
    // foregroundPid, audio/network/game shields, and recent-focus grace instead of blindly
    // shielding occluded background windows (e.g. VSCodium / msedgewebview2).
    if (freeRamPercent > 20.0) {
        for (const auto& kv : windowStates) {
            if (kv.second.hasVisibleWindow && !kv.second.isMinimized) {
                immuneFamilyPids.insert(kv.first);
                auto itName = procNames.find(kv.first);
                if (itName != procNames.end() && IsShellOrLauncherProcessName(itName->second)) {
                    continue;
                }
                std::vector<DWORD> desc;
                std::unordered_set<DWORD> visited;
                CollectDescendants(kv.first, childrenOf, desc, visited);
                for (DWORD dPid : desc) {
                    if (isRendererPid(dPid)) {
                        continue;
                    }
                    immuneFamilyPids.insert(dPid);
                }
            }
        }
    }

    DWORD gameSanctuaryPid = GetLiveGameSanctuaryPid();
    auto sanctuaryRoot = byPid.find(gameSanctuaryPid);
    if (sanctuaryRoot != byPid.end() &&
        !IsShellOrLauncherProcessName(sanctuaryRoot->second->name)) {
        std::vector<DWORD> sanctuaryDescendants;
        std::unordered_set<DWORD> visited;
        CollectDescendants(gameSanctuaryPid, childrenOf, sanctuaryDescendants, visited);
        immuneFamilyPids.insert(gameSanctuaryPid);
        for (DWORD sanctuaryChild : sanctuaryDescendants) {
            immuneFamilyPids.insert(sanctuaryChild);
        }
    }

    std::unordered_set<DWORD> handledPids = immuneFamilyPids;

    SystemActionArbiter arbiter{settings, currentPid, foregroundPid,
                                activeAudioPids, immuneFamilyPids, now, &procNames,
                                &activeNetworkPids};

    auto tryTrimAndRecord = [&](DWORD pid, const std::wstring& name,
                                DWORD threads = 0, double cpu = 0.0,
                                bool isDormantRenderer = false) {
        TrimAttemptResult attempt =
            TryTrimProcess(pid, name, arbiter, &windowStates, emergency,
                           forceHardTrim, &parentOf, threads, cpu, false,
                           isDormantRenderer, freeRamPercent);
        if (attempt.trimmed) {
            stats.processesTrimmed++;
            if (attempt.isSoftTrim) {
                stats.processesSoftTrimmed++;
            } else {
                stats.processesHardTrimmed++;
                stats.bytesReclaimed += attempt.freedBytes;
            }
            AppTrimEntry appEntry;
            appEntry.procName = name;
            appEntry.pid = pid;
            appEntry.isSoftTrim = attempt.isSoftTrim;
            appEntry.bytesFreed = attempt.freedBytes;
            appEntry.beforeBytes = attempt.beforeBytes;
            appEntry.afterBytes = attempt.afterBytes;
            trimmedEntries.push_back(std::move(appEntry));
        }
    };

    auto shouldTrimProcess = [&](DWORD p, const std::wstring& n) -> bool {
        if (handledPids.count(p))
            return false;

        // Browser renderers are evaluated exclusively in the dedicated browser tab pass
        if (isRendererPid(p)) {
            return false;
        }

        auto preDec = arbiter.EvaluatePreOpen(p, n, ActionType::TrimWorkingSet,
                                              &windowStates, graceSeconds);
        bool isTargetListed = (!settings.customTargetList.empty() &&
                               IsInList(n, settings.customTargetList)) ||
                              IsKnownHeavyElectronApp(n);
        bool capEligible = false;

        if (!preDec.isAllowed) {
            // Check if process exceeded Electron memory cap, which can override UserRecentFocus grace period
            if (preDec.primaryVeto == VetoReason::UserRecentFocus &&
                settings.enableElectronMemoryCap && isTargetListed &&
                p != foregroundPid) {
                if (IsAccessDeniedImmune(p)) {
                    return false;
                }
                HANDLE hPeek =
                    OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION, FALSE, p);
                if (hPeek) {
                    PROCESS_MEMORY_COUNTERS_EX pmc{};
                    pmc.cb = sizeof(pmc);
                    if (GetProcessMemoryInfo(
                            hPeek, reinterpret_cast<PROCESS_MEMORY_COUNTERS*>(&pmc),
                            sizeof(pmc))) {
                        SIZE_T wsMb = pmc.WorkingSetSize / (1024ULL * 1024ULL);
                        int effectiveCapMb = GetEffectiveElectronCapMb(
                            settings.electronMemoryCapMb, GetHardwareProfile().totalRamGb);
                        if (wsMb >= static_cast<SIZE_T>(effectiveCapMb)) {
                            capEligible = true;
                        }
                    }
                    CloseHandle(hPeek);
                } else if (GetLastError() == ERROR_ACCESS_DENIED) {
                    RecordAccessDeniedImmunity(p);
                }
            }

            if (preDec.primaryVeto == VetoReason::UserRecentFocus && !capEligible) {
                if (!forceHardTrim) {
                    stats.processesSkippedRecent++;
                    return false;
                }
            } else if (!capEligible) {
                return false;
            }
        }

        if (hogsOnly) {
            // Tier 1 (moderate RAM pressure): trim only targeted, minimized, or deeply inactive processes
            if (!isTargetListed && !capEligible) {
                return false;
            }
            auto wsIt = windowStates.find(p);
            bool hasVisibleWindow =
                (wsIt != windowStates.end() && wsIt->second.hasVisibleWindow);
            bool isMinimized =
                (wsIt != windowStates.end() && wsIt->second.isMinimized);
            if (hasVisibleWindow && !isMinimized) {
                return false;
            }
            if (settings.enableProcessAging) {
                std::lock_guard<std::mutex> lock(g_focusMapMutex);
                auto itFocus = g_processLastFocusedTime.find(p);
                if (itFocus != g_processLastFocusedTime.end()) {
                    auto inactiveSec =
                        std::chrono::duration_cast<std::chrono::seconds>(
                            now - itFocus->second)
                            .count();
                    if (inactiveSec < 15LL * 60) {
                        return false;
                    }
                } else {
                    // Initialize timestamp to allow the 15-minute grace period to run
                    g_processLastFocusedTime[p] = now;
                    return false;
                }
            }
        }

        return true;
    };

    for (const auto& entry : processList) {
        if (!g_workerRunning.load(std::memory_order_relaxed)) {
            break;
        }
        DWORD pid = entry.pid;
        const std::wstring& procName = entry.name;
        if (!shouldTrimProcess(pid, procName))
            continue;

        handledPids.insert(pid);
        tryTrimAndRecord(pid, procName, entry.threadCount);

        if (settings.enableProcessTreeTrimming) {
            std::vector<DWORD> descendants;
            std::unordered_set<DWORD> visited;
            CollectDescendants(pid, childrenOf, descendants, visited);
            for (DWORD childPid : descendants) {
                if (!g_workerRunning.load(std::memory_order_relaxed)) {
                    break;
                }
                auto childIt = byPid.find(childPid);
                if (childIt == byPid.end())
                    continue;
                const std::wstring& childName = childIt->second->name;
                if (!shouldTrimProcess(childPid, childName))
                    continue;

                handledPids.insert(childPid);
                tryTrimAndRecord(childPid, childName, childIt->second->threadCount);
            }
        }
    }

    // Dedicated Smart Browser Inactive Tab & Renderer Trim Pass
    if (settings.enableBrowserTabTrim) {
        int64_t configuredTabSec =
            static_cast<int64_t>(settings.browserTabInactivityMinutes) * 60;
        int64_t tabInactivitySeconds =
            (freeRamPercent <= 15.0 || emergency)
                ? (std::min)(configuredTabSec, static_cast<int64_t>(30))
                : configuredTabSec;
        for (const auto& entry : processList) {
            DWORD pid = entry.pid;
            if (pid == 0 || pid == 4 || pid == foregroundPid ||
                handledPids.count(pid)) {
                continue;
            }
            // Exclude main browser UI windows
            auto wsIt = windowStates.find(pid);
            if (wsIt != windowStates.end() && wsIt->second.hasVisibleWindow) {
                continue;
            }

            // Never trim processes actively playing audio or transmitting network data
            if (activeAudioPids.count(pid) || activeNetworkPids.count(pid)) {
                continue;
            }

            // Generic browser tab/renderer detection via architecture command-line flags
            HANDLE hProc = OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION, FALSE, pid);
            if (!hProc) {
                continue;
            }
            std::wstring cmd = GetProcessCommandLineCached(pid, hProc);
            if (!IsBrowserRendererCommandLine(cmd)) {
                CloseHandle(hProc);
                continue;
            }

            double cpuPercent = SampleCpuPercent(pid, hProc, g_browserTabCpuSamples,
                                                 /*maxSampleAgeMs=*/120000);
            double procAgeSec = GetProcessAgeSeconds(hProc);
            CloseHandle(hProc);

            if (cpuPercent < 0.0) {
                // First sample has no CPU delta yet: avoid trimming active audio/video tabs at t=0s
                continue;
            }

            bool isDormant = false;
            {
                std::lock_guard<std::mutex> lock(g_rendererActivityMutex);
                auto itAct = g_rendererLastActiveTime.find(pid);
                if (cpuPercent > 0.5) {
                    // Active tab (e.g. video streaming, web games, dynamic scripts)
                    g_rendererLastActiveTime[pid] = now;
                    RestoreAndEraseSoftTrimmedProcess(pid);
                } else if (itAct != g_rendererLastActiveTime.end()) {
                    auto inactiveSec =
                        std::chrono::duration_cast<std::chrono::seconds>(
                            now - itAct->second)
                            .count();
                    if (inactiveSec >= tabInactivitySeconds) {
                        isDormant = true;
                    }
                } else {
                    if (procAgeSec >= static_cast<double>(tabInactivitySeconds)) {
                        g_rendererLastActiveTime[pid] =
                            now - std::chrono::seconds(tabInactivitySeconds);
                        isDormant = true;
                    } else {
                        g_rendererLastActiveTime[pid] = now;
                    }
                }
            }

            if (isDormant) {
                handledPids.insert(pid);
                tryTrimAndRecord(pid, entry.name, entry.threadCount, cpuPercent,
                                 /*isDormantRenderer=*/true);
            }
        }
    }

    std::sort(trimmedEntries.begin(), trimmedEntries.end(),
              [](const AppTrimEntry& a, const AppTrimEntry& b) {
                  return a.bytesFreed > b.bytesFreed;
              });

    size_t count =
        (std::min)(static_cast<size_t>(kLogTopAppsCount), trimmedEntries.size());
    stats.topApps.assign(trimmedEntries.begin(), trimmedEntries.begin() + count);

    {
        std::lock_guard<std::mutex> lock(g_focusMapMutex);
        PruneDeadPids(g_processLastFocusedTime, alivePids);
        PruneDeadPids(g_processLastMinimizedTime, alivePids);
    }
    {
        std::lock_guard<std::mutex> lock(g_rendererActivityMutex);
        PruneDeadPids(g_rendererLastActiveTime, alivePids);
    }
    PruneDeadPids(g_processLastTrimmed, alivePids);
    PruneDeadPids(g_browserTabCpuSamples, alivePids);
    PruneAccessDeniedImmunity(alivePids);
    PruneClassifyCache(alivePids);
    PruneIdentityCache(alivePids);
    PrunePageFaultBackoff(alivePids);

    return stats;
}

// ---------------------------------------------------------------------------
// Cleanup Pass Dispatcher
// ---------------------------------------------------------------------------

static void PerformMemoryCleanup(const wchar_t* triggerReason,
                                 bool allowWorkingSetTrim = true,
                                 bool hogsOnly = false,
                                 bool forceHardTrim = false) {
    if (!g_workerRunning.load(std::memory_order_relaxed)) {
        return;
    }

    try {
        ModSettings settings = GetSettingsSnapshot();

        // Suppress all memory purges during active gaming sessions except explicit panic triggers
        if (IsGamingLockdownActive(GetForegroundProcessId(),
                                   std::chrono::steady_clock::now(),
                                   settings.gameAltTabGracePeriodSeconds)) {
            if (wcscmp(triggerReason, L"[Panic Hotkey Trigger]") != 0 &&
                wcscmp(triggerReason, L"[Pre-Game Sweep]") != 0) {
                return;
            }
        }

        DWORD accessDenied = g_accessDeniedCount.exchange(0);
        if (accessDenied > 0) {
            Wh_Log(
                L"[Sanctuary] Notice: %u elevated/system processes skipped (access denied; mod runs in user session).",
                accessDenied);
        }

        MEMORYSTATUSEX memBefore;
        memBefore.dwLength = sizeof(memBefore);
        if (!GlobalMemoryStatusEx(&memBefore) || memBefore.ullTotalPhys == 0) {
            return;
        }

        double freeRamPercent =
            (static_cast<double>(memBefore.ullAvailPhys) / memBefore.ullTotalPhys) *
            100.0;
        DWORD fgPid = GetForegroundProcessId();

        // Below 10% free RAM, switch to hard trims and the 30s browser-tab window
        // while preserving per-process page-fault backoff cooldowns.
        bool emergency = freeRamPercent <= 10.0;

        TrimStats trimStats;
        if (settings.cleanBackgroundWorkingSets && allowWorkingSetTrim) {
            trimStats = TrimBackgroundWorkingSets(settings, fgPid, freeRamPercent,
                                                  emergency, hogsOnly, forceHardTrim);
        }

        MEMORYSTATUSEX memAfter;
        memAfter.dwLength = sizeof(memAfter);
        if (!GlobalMemoryStatusEx(&memAfter)) {
            return;
        }

        // Record available physical RAM and update adaptive empty-pass backoff
        g_lastCleanAvailPhys.store(memAfter.ullAvailPhys, std::memory_order_relaxed);
        double freeAfterPct =
            (static_cast<double>(memAfter.ullAvailPhys) / memAfter.ullTotalPhys) * 100.0;
        g_lastCleanupFreePctX10.store(static_cast<int>(freeAfterPct * 10.0),
                                      std::memory_order_relaxed);
        if (trimStats.processesTrimmed > 0) {
            g_consecutiveEmptyCleanupPasses.store(0, std::memory_order_relaxed);
        } else {
            int curEmpty = g_consecutiveEmptyCleanupPasses.load(std::memory_order_relaxed);
            if (curEmpty < 10) {
                g_consecutiveEmptyCleanupPasses.store(curEmpty + 1, std::memory_order_relaxed);
            }
        }

        DWORDLONG freedTotalBytes = trimStats.bytesReclaimed;

        g_sessionCleanupPasses.fetch_add(1, std::memory_order_relaxed);
        g_sessionBytesReclaimed.fetch_add(static_cast<ULONGLONG>(freedTotalBytes), std::memory_order_relaxed);
        g_sessionProcessesTrimmedTotal.fetch_add(trimStats.processesHardTrimmed, std::memory_order_relaxed);
        g_sessionProcessesSoftTrimmedTotal.fetch_add(trimStats.processesSoftTrimmed, std::memory_order_relaxed);

        double freedMb = freedTotalBytes / (1024.0 * 1024.0);
        double availAfterGb = memAfter.ullAvailPhys / (1024.0 * 1024.0 * 1024.0);
        double totalGb = memBefore.ullTotalPhys / (1024.0 * 1024.0 * 1024.0);
        double sessionGb = g_sessionBytesReclaimed.load(std::memory_order_relaxed) / (1024.0 * 1024.0 * 1024.0);
        // NOLINTNEXTLINE(bugprone-unused-local-non-trivial-variable)
        std::wstring uptime =
            FormatUptime(g_modStartTime, std::chrono::steady_clock::now());

        wchar_t detailStr[256];
        if (trimStats.processesHardTrimmed > 0 && trimStats.processesSoftTrimmed > 0) {
            swprintf_s(detailStr, _countof(detailStr),
                       L"%.1f MB trimmed (%u hard, %u soft deprioritized)",
                       freedMb, trimStats.processesHardTrimmed, trimStats.processesSoftTrimmed);
        } else if (trimStats.processesSoftTrimmed > 0) {
            swprintf_s(detailStr, _countof(detailStr),
                       L"0.0 MB trimmed (%u soft deprioritized)",
                       trimStats.processesSoftTrimmed);
        } else {
            swprintf_s(detailStr, _countof(detailStr),
                       L"%.1f MB trimmed", freedMb);
        }

        Wh_Log(
            L"[Memory] %s -> %s (Avail: %.2f/%.1f GB | %u trimmed [%u soft, %u hard], %u kept warm) | Session: %.2f GB trimmed across %u passes (%u hard, %u soft), %s uptime",
            triggerReason, detailStr, availAfterGb, totalGb,
            trimStats.processesTrimmed, trimStats.processesSoftTrimmed,
            trimStats.processesHardTrimmed, trimStats.processesSkippedRecent,
            sessionGb, g_sessionCleanupPasses.load(std::memory_order_relaxed),
            g_sessionProcessesTrimmedTotal.load(std::memory_order_relaxed),
            g_sessionProcessesSoftTrimmedTotal.load(std::memory_order_relaxed),
            uptime.c_str());

        bool gainWorthLogging =
            freedTotalBytes >= static_cast<DWORDLONG>(kTopAppsLogThresholdMb) * 1024 * 1024 ||
            trimStats.processesSoftTrimmed > 0;

        if (!trimStats.topApps.empty() && gainWorthLogging) {
            Wh_Log(L"[Memory] Top reclaimed memory consumers:");
            int rank = 1;
            for (const auto& app : trimStats.topApps) {
                double beforeMb = app.beforeBytes / (1024.0 * 1024.0);
                double afterMb = app.afterBytes / (1024.0 * 1024.0);
                if (app.isSoftTrim) {
                    Wh_Log(
                        L"[Memory]   #%d. %s (PID %u): deprioritized (soft trim, working set: %.1f MB)",
                        rank++, app.procName.c_str(), app.pid, beforeMb);
                } else {
                    double appFreedMb = app.bytesFreed / (1024.0 * 1024.0);
                    Wh_Log(
                        L"[Memory]   #%d. %s (PID %u): -%.1f MB (%.1f MB -> %.1f MB)",
                        rank++, app.procName.c_str(), app.pid, appFreedMb, beforeMb, afterMb);
                }
            }
        }

        if (wcscmp(triggerReason, L"[Panic Hotkey Trigger]") == 0) {
            // NOLINTNEXTLINE(bugprone-unused-local-non-trivial-variable)
            std::wstring report = BuildSessionStatsString();
            Wh_Log(L"[Memory] %s", report.c_str());
            if (settings.enableHotkeySound) {
                MessageBeep(MB_OK);
            }
        }
    } catch (const std::exception& ex) {
        Wh_Log(L"[CLEANUP] Exception in PerformMemoryCleanup: %S", ex.what());
    } catch (...) {
        Wh_Log(L"[CLEANUP] Unknown exception in PerformMemoryCleanup");
    }
}

// ---------------------------------------------------------------------------
// Event Hook Thread (Instant Foreground Detection + Panic Hotkey)
// ---------------------------------------------------------------------------

static void HandleForegroundChanged(HWND hwnd) {
    DWORD pid = GetWindowProcessIdResolved(hwnd);
    if (pid == 0 || pid == 4 || pid == GetCurrentProcessId()) {
        if (pid == 0 && g_currentBoostedPid.load(std::memory_order_relaxed) != 0) {
            std::lock_guard<std::recursive_mutex> lock(g_priorityMutex);
            RestoreForegroundBoostLocked();
        }
        return;
    }

    if (pid != g_currentBoostedPid.load(std::memory_order_relaxed)) {
        RecordFocusSwitch(pid);
        g_lastFocusChangeTick.store(GetTickCount64(), std::memory_order_release);

        // Wake worker immediately to record original priority and apply boost
        SignalWakeEvent();
    }
}

static void CALLBACK WinEventProc(HWINEVENTHOOK /*hook*/, DWORD event,
                                  HWND hwnd, LONG idObject, LONG /*idChild*/,
                                  DWORD /*idEventThread*/,
                                  DWORD /*dwmsEventTime*/) {
    try {
        if (!hwnd || idObject != OBJID_WINDOW)
            return;

        if (event == EVENT_SYSTEM_FOREGROUND) {
            HandleForegroundChanged(hwnd);
        } else if (event == EVENT_SYSTEM_MINIMIZESTART) {
            DWORD pid = GetWindowProcessIdResolved(hwnd);
            if (pid != 0) {
                std::lock_guard<std::mutex> lock(g_focusMapMutex);
                g_processLastMinimizedTime[pid] = std::chrono::steady_clock::now();
            }
        } else if (event == EVENT_SYSTEM_MINIMIZEEND) {
            DWORD pid = GetWindowProcessIdResolved(hwnd);
            if (pid != 0) {
                std::lock_guard<std::mutex> lock(g_focusMapMutex);
                g_processLastMinimizedTime.erase(pid);
            }
        }
    } catch (...) {
        Wh_Log(L"[UI] Exception caught in WinEventProc");
    }
}

static LRESULT CALLBACK PowerWndProc(HWND hwnd, UINT uMsg, WPARAM wParam,
                                     LPARAM lParam) {
    try {
        if (uMsg == WM_POWERBROADCAST) {
            if (wParam == PBT_APMSUSPEND) {
                Wh_Log(
                    L"[Power] System entering sleep, restoring priorities and pausing engine");
                g_systemSuspended.store(true);
                {
                    std::lock_guard<std::recursive_mutex> lock(g_priorityMutex);
                    RestoreForegroundBoostLocked();
                }
                RestoreAllThrottledProcesses();
            } else if (wParam == PBT_APMRESUMEAUTOMATIC ||
                       wParam == PBT_APMRESUMESUSPEND) {
                g_lastResumeTick.store(GetTickCount64(), std::memory_order_release);
                g_resetSamplesRequested.store(true, std::memory_order_release);
                Wh_Log(
                    L"[Power] System resumed from sleep, starting 30s warm-up period");
                auto now = std::chrono::steady_clock::now();
                {
                    std::lock_guard<std::mutex> lock(g_focusMapMutex);
                    for (auto& entry : g_processLastFocusedTime) {
                        entry.second = now;
                    }
                    g_processLastMinimizedTime.clear();
                    g_focusSwitchHistory.clear();
                }
                g_systemSuspended.store(false);
                HWND hFg = GetForegroundWindow();
                if (hFg) {
                    HandleForegroundChanged(hFg);
                }
                SignalWakeEvent();
            }
            return TRUE;
        }
    } catch (...) {
        Wh_Log(L"[Power] Exception caught in PowerWndProc");
    }
    return DefWindowProcW(hwnd, uMsg, wParam, lParam);
}

static DWORD WINAPI HookThreadProc(LPVOID) {
    struct HookThreadExitGuard {
        ~HookThreadExitGuard() noexcept {
            g_hookThreadRunning.store(false, std::memory_order_release);
        }
    } exitGuard;
    try {
        // Ensure message queue is created immediately so PostThreadMessageW never
        // fails
        MSG msg;
        PeekMessageW(&msg, nullptr, WM_USER, WM_USER, PM_NOREMOVE);

        WNDCLASSEXW wc{};
        wc.cbSize = sizeof(wc);
        wc.lpfnWndProc = PowerWndProc;
        wc.hInstance = GetModuleHandleW(nullptr);
        wc.lpszClassName = L"SmartOptimizerPowerMsgWnd";
        RegisterClassExW(&wc);

        HWND hPowerWnd =
            CreateWindowExW(0, wc.lpszClassName, nullptr, 0, 0, 0, 0, 0,
                            HWND_MESSAGE, nullptr, wc.hInstance, nullptr);
        HPOWERNOTIFY hPowerNotify = nullptr;
        if (hPowerWnd) {
            hPowerNotify = RegisterSuspendResumeNotification(
                hPowerWnd, DEVICE_NOTIFY_WINDOW_HANDLE);
        }

        g_winEventHook = SetWinEventHook(
            EVENT_SYSTEM_FOREGROUND, EVENT_SYSTEM_FOREGROUND, nullptr, WinEventProc,
            0, 0, WINEVENT_OUTOFCONTEXT | WINEVENT_SKIPOWNPROCESS);
        g_minimizeWinEventHook = SetWinEventHook(
            EVENT_SYSTEM_MINIMIZESTART, EVENT_SYSTEM_MINIMIZEEND, nullptr, WinEventProc,
            0, 0, WINEVENT_OUTOFCONTEXT | WINEVENT_SKIPOWNPROCESS);

        {
            ModSettings settings = GetSettingsSnapshot();
            if (settings.enablePanicHotkey) {
                BOOL hotkeyOk = RegisterHotKey(
                    nullptr, kPanicHotkeyId,
                    MOD_CONTROL | MOD_ALT | MOD_NOREPEAT, VK_F11);
                g_panicHotkeyRegistered.store(hotkeyOk);
                if (!hotkeyOk) {
                    Wh_Log(L"RegisterHotKey failed for Ctrl+Alt+F11 (error %lu)", GetLastError());
                }
            }
        }

        if (g_hookThreadReadyEvent) {
            SetEvent(g_hookThreadReadyEvent);
        }

        while (g_hookThreadRunning.load()) {
            BOOL result = GetMessageW(&msg, nullptr, 0, 0);
            if (result <= 0)
                break;

            if (msg.message == WM_HOTKEY && msg.wParam == kPanicHotkeyId) {
                Wh_Log(
                    L"[Memory] Panic hotkey triggered (Ctrl+Alt+F11). Requesting immediate working set sweep...");
                g_forceCleanupRequested.store(true);
                SignalWakeEvent();
            } else if (msg.message == WM_APP) {
                if (msg.wParam == 1 && !g_panicHotkeyRegistered.load()) {
                    g_panicHotkeyRegistered.store(
                        RegisterHotKey(nullptr, kPanicHotkeyId,
                                       MOD_CONTROL | MOD_ALT | MOD_NOREPEAT, VK_F11));
                } else if (msg.wParam == 0 && g_panicHotkeyRegistered.load()) {
                    UnregisterHotKey(nullptr, kPanicHotkeyId);
                    g_panicHotkeyRegistered.store(false);
                }
            }

            TranslateMessage(&msg);
            DispatchMessageW(&msg);
        }

        if (g_panicHotkeyRegistered.load()) {
            UnregisterHotKey(nullptr, kPanicHotkeyId);
            g_panicHotkeyRegistered.store(false);
        }
        if (g_winEventHook) {
            UnhookWinEvent(g_winEventHook);
            g_winEventHook = nullptr;
        }
        if (g_minimizeWinEventHook) {
            UnhookWinEvent(g_minimizeWinEventHook);
            g_minimizeWinEventHook = nullptr;
        }
        if (hPowerNotify) {
            UnregisterSuspendResumeNotification(hPowerNotify);
            hPowerNotify = nullptr;
        }
        if (hPowerWnd) {
            DestroyWindow(hPowerWnd);
            hPowerWnd = nullptr;
        }
        UnregisterClassW(wc.lpszClassName, wc.hInstance);
    } catch (...) {
        Wh_Log(L"Unhandled exception in HookThreadProc");
    }
    return 0;
}

// ---------------------------------------------------------------------------
// Watchdog Worker Thread
// ---------------------------------------------------------------------------

static void MemoryOptimizerWorker() {
    HRESULT hrCom = CoInitializeEx(nullptr, COINIT_MULTITHREADED);

    Wh_Log(L"Memory & Priority Optimizer engine started.");

    try {
        HANDLE waitHandles[2] = {g_stopEvent, g_wakeEvent};
        g_modStartTime = std::chrono::steady_clock::now();
        g_lastIdleCleanTime = g_modStartTime;
        g_lastTriggerCleanTime =
            g_modStartTime - std::chrono::seconds(kTriggerCooldownSec);

        bool isWarmupPass = true;

        while (g_workerRunning.load()) {
            ModSettings settings = GetSettingsSnapshot();

            try {
                if (settings.enableAudioShielding) {
                    if (!g_wasapiAudioMonitor.IsRunning()) {
                        g_wasapiAudioMonitor.Start();
                    } else {
                        g_wasapiAudioMonitor.ProcessPendingEvents();
                    }
                } else if (g_wasapiAudioMonitor.IsRunning()) {
                    g_wasapiAudioMonitor.Stop();
                }
                if (g_systemSuspended.load()) {
                    DWORD waitRes = WaitForSingleObject(g_stopEvent, 1000);
                    if (waitRes == WAIT_OBJECT_0) {
                        break;
                    }
                    continue;
                }

                PruneTerminatedSoftTrimmedProcesses();

                bool onBattery = settings.pauseOnBattery && IsOnBatteryPower();

                if (g_forceCleanupRequested.exchange(false)) {
                    PerformMemoryCleanup(L"[Panic Hotkey Trigger]",
                                         /*allowWorkingSetTrim=*/true, /*hogsOnly=*/false,
                                         /*forceHardTrim=*/true);
                }
                if (g_gameSweepRequested.exchange(false)) {
                    Wh_Log(L"Fullscreen game detected, running pre-game memory sweep.");
                    PerformMemoryCleanup(L"[Pre-Game Sweep]", /*allowWorkingSetTrim=*/true,
                                         /*hogsOnly=*/false, /*forceHardTrim=*/true);
                }

                if (g_resetSamplesRequested.exchange(false, std::memory_order_acq_rel)) {
                    g_cpuSamples.clear();
                    g_browserTabCpuSamples.clear();
                    g_lastCalmSampleTime.clear();
                    g_singleCoreSatHits.clear();
                    g_ioSamples.clear();
                    g_audioWorkerSamples.clear();
                    g_audioWorkerActiveUntil.clear();
                    g_loggedAudioWorkers.clear();
                    g_aiCpuSamples.clear();
                }

                // Slow-path debounce: wait for focus stabilization before running tree discovery and CPU sampling
                ULONGLONG lastFocusTick =
                    g_lastFocusChangeTick.load(std::memory_order_acquire);
                if (lastFocusTick != 0) {
                    ULONGLONG nowTick = GetTickCount64();
                    if (nowTick >= lastFocusTick) {
                        ULONGLONG elapsedMs = nowTick - lastFocusTick;
                        if (elapsedMs < 200) {
                            DWORD waitMs = static_cast<DWORD>(200 - elapsedMs);
                            DWORD waitRes = WaitForSingleObject(g_stopEvent, waitMs);
                            if (waitRes == WAIT_OBJECT_0) {
                                break;
                            }
                        }
                    }
                }

                DWORD fgPid = GetForegroundProcessId();
                if (fgPid != 0) {
                    UpdateForegroundBoost(fgPid, settings);
                    MaybeRequestGameSweep(fgPid, GetForegroundWindow(), settings);
                }

                bool recentlyResumed = false;
                ULONGLONG resumeTick = g_lastResumeTick.load(std::memory_order_acquire);
                if (resumeTick != 0) {
                    ULONGLONG nowTick = GetTickCount64();
                    if (nowTick >= resumeTick && (nowTick - resumeTick) < 30000) {
                        recentlyResumed = true;
                    }
                }

                static bool s_lastOnBatteryState = false;
                if (onBattery != s_lastOnBatteryState) {
                    s_lastOnBatteryState = onBattery;
                    if (onBattery) {
                        Wh_Log(
                            L"[Power] Battery power active, pausing background throttling and memory cleanup");
                    } else {
                        Wh_Log(
                            L"[Power] AC power restored, resuming background optimization and throttling");
                    }
                }

                if (!onBattery && !recentlyResumed) {
                    UpdateAiProcessActivity(settings);
                    ApplyBackgroundThrottling(settings, GetForegroundProcessId());
                } else if (onBattery || recentlyResumed) {
                    RestoreAllThrottledProcesses();
                }

                bool inGamingLockdown =
                    IsGamingLockdownActive(fgPid, std::chrono::steady_clock::now(),
                                           settings.gameAltTabGracePeriodSeconds);
                UpdateDynamicPowerPlanState(settings, inGamingLockdown);

                if (!onBattery && !recentlyResumed && !inGamingLockdown) {
                    PerformEarlyMemoryCapSweep(settings, fgPid);
                }

                static bool s_lastGamingLockdownState = false;
                if (inGamingLockdown != s_lastGamingLockdownState) {
                    s_lastGamingLockdownState = inGamingLockdown;
                    if (inGamingLockdown) {
                        Wh_Log(
                            L"[Sanctuary] Game active, memory trimming suspended");
                    } else {
                        Wh_Log(
                            L"[Sanctuary] Game inactive, resuming memory management");
                    }
                }

                if (!onBattery && !recentlyResumed && !inGamingLockdown) {
                    MEMORYSTATUSEX mem;
                    mem.dwLength = sizeof(mem);
                    if (GlobalMemoryStatusEx(&mem)) {
                        double freePercent =
                            (static_cast<double>(mem.ullAvailPhys) / mem.ullTotalPhys) * 100.0;
                        auto now = std::chrono::steady_clock::now();

                        bool shouldClean = false;
                        std::wstring reason;

                        auto elapsedSinceTrigger =
                            std::chrono::duration_cast<std::chrono::seconds>(
                                now - g_lastTriggerCleanTime)
                                .count();
                        int emptyPasses =
                            g_consecutiveEmptyCleanupPasses.load(std::memory_order_relaxed);
                        int lastFreeX10 =
                            g_lastCleanupFreePctX10.load(std::memory_order_relaxed);
                        int curFreeX10 = static_cast<int>(freePercent * 10.0);
                        if (lastFreeX10 - curFreeX10 >= 20) {
                            emptyPasses = 0; // Free RAM dropped by >= 2.0%: react immediately
                            g_consecutiveEmptyCleanupPasses.store(0, std::memory_order_relaxed);
                        }
                        int adaptiveCooldownSec = (emptyPasses <= 0)
                                                      ? kTriggerCooldownSec
                                                      : ((emptyPasses == 1) ? 30 : 60);
                        bool triggerCooldownElapsed =
                            elapsedSinceTrigger >= adaptiveCooldownSec;

                        const SystemHardwareProfile& hw = GetHardwareProfile();
                        double effectiveFreeRamThreshold = GetEffectiveRamThreshold(
                            settings.freeRamThresholdPercent, hw.totalRamGb, /*isTieredHogs=*/false);
                        double effectiveTieredThreshold = GetEffectiveRamThreshold(
                            settings.freeRamThresholdPercent, hw.totalRamGb, /*isTieredHogs=*/true);

                        // Reset or update baseline to prevent hysteresis deadlock
                        DWORDLONG lastAvail = g_lastCleanAvailPhys.load(std::memory_order_relaxed);
                        double resetThreshold = settings.enableTieredRamThreshold
                                                    ? effectiveTieredThreshold
                                                    : effectiveFreeRamThreshold;
                        if (freePercent > resetThreshold) {
                            if (lastAvail != 0) {
                                g_lastCleanAvailPhys.store(0, std::memory_order_relaxed);
                                lastAvail = 0;
                            }
                        } else if (lastAvail != 0 && mem.ullAvailPhys > lastAvail) {
                            g_lastCleanAvailPhys.store(mem.ullAvailPhys, std::memory_order_relaxed);
                            lastAvail = mem.ullAvailPhys;
                        }

                        // Hysteresis: ensure consumed RAM has meaningfully increased since last cleanup
                        // when RAM is above 20% free; under high pressure (<= 20% free), allow
                        // immediate reevaluation so newly idle hogs can be reclaimed right away.
                        bool ramGrowthConditionMet = true;
                        if (freePercent > 20.0 && lastAvail != 0) {
                            if (mem.ullAvailPhys + kMinRamGrowthForReevaluationBytes > lastAvail) {
                                ramGrowthConditionMet = false;
                            }
                        }

                        // Smart threshold trigger
                        bool hogsOnly = false;
                        if (!isWarmupPass) {
                            if (freePercent <= effectiveFreeRamThreshold &&
                                triggerCooldownElapsed && ramGrowthConditionMet) {
                                shouldClean = true;
                                hogsOnly = false;
                                wchar_t buf[160];
                                swprintf_s(buf, L"[%s: Free RAM %.1f%% <= %.1f%% (adapted for %.1f GB)]",
                                           (settings.freeRamThresholdPercent <= 0) ? L"Auto Standard Threshold" : L"Custom Standard Threshold",
                                           freePercent, effectiveFreeRamThreshold, hw.totalRamGb);
                                reason = buf;
                                g_lastTriggerCleanTime = now;
                            } else if (settings.enableTieredRamThreshold &&
                                       freePercent <= effectiveTieredThreshold &&
                                       triggerCooldownElapsed && ramGrowthConditionMet) {
                                shouldClean = true;
                                hogsOnly = true;
                                wchar_t buf[160];
                                swprintf_s(
                                    buf,
                                    L"[%s: Free RAM %.1f%% <= %.1f%% (adapted for %.1f GB, Inactive Hogs Only)]",
                                    (settings.freeRamThresholdPercent <= 0) ? L"Auto Tiered Threshold" : L"Custom Tiered Threshold",
                                    freePercent, effectiveTieredThreshold, hw.totalRamGb);
                                reason = buf;
                                g_lastTriggerCleanTime = now;
                            }
                        }

                        // Idle trigger: sweeps on entering idle state with minimum cooldown and memory pressure check
                        DWORD idleSec = GetSystemIdleSeconds();
                        DWORD idleThresholdSec =
                            static_cast<DWORD>(settings.idleThresholdMinutes) * 60;
                        bool isSystemIdle = (idleSec >= idleThresholdSec);

                        if (!shouldClean && !isWarmupPass && settings.enableIdleBoost && isSystemIdle &&
                            triggerCooldownElapsed) {
                            auto elapsedSinceIdleClean =
                                std::chrono::duration_cast<std::chrono::minutes>(
                                    now - g_lastIdleCleanTime)
                                    .count();
                            int idleIntervalMin = 10;
                            if (!g_wasIdle || elapsedSinceIdleClean >= idleIntervalMin) {
                                if (freePercent <= effectiveFreeRamThreshold) {
                                    shouldClean = true;
                                    hogsOnly = false;
                                    wchar_t buf[160];
                                    swprintf_s(buf,
                                               L"[Idle Trigger: idle for %u min (Free RAM %.1f%% <= "
                                               L"%.1f%%)]",
                                               idleSec / 60, freePercent,
                                               effectiveFreeRamThreshold);
                                    reason = buf;
                                    g_lastIdleCleanTime = now;
                                    g_lastTriggerCleanTime = now;
                                }
                            }
                        }

                        // 4. Critical emergency safety: if free RAM drops to <= 10.0%,
                        // intervene immediately even during the first cycle.
                        if (!shouldClean && freePercent <= 10.0 && triggerCooldownElapsed) {
                            shouldClean = true;
                            hogsOnly = false;
                            wchar_t buf[128];
                            swprintf_s(buf, L"[Critical Emergency: Free RAM %.1f%% <= 10.0%%]",
                                       freePercent);
                            reason = buf;
                            g_lastTriggerCleanTime = now;
                        }

                        if (!isSystemIdle) {
                            g_wasIdle = false;
                        } else if (shouldClean) {
                            g_wasIdle = true;
                        }

                        if (shouldClean) {
                            PerformMemoryCleanup(reason.c_str(), /*allowWorkingSetTrim=*/true,
                                                 hogsOnly, /*forceHardTrim=*/false);
                        }
                    }
                }

                isWarmupPass = false;
            } catch (const std::exception& ex) {
                Wh_Log(L"[WORKER] Recovered from exception in optimization cycle: %S", ex.what());
            } catch (...) {
                Wh_Log(L"[WORKER] Recovered from unknown exception in optimization cycle");
            }

            DWORD waitSec = (DWORD)std::clamp(settings.checkIntervalSec, 1, 60);
            DWORD waitMs = waitSec * 1000;
            if (g_wasapiAudioMonitor.IsRunning() &&
                g_wasapiAudioMonitor.ConsumeDeferredWake()) {
                waitMs = (std::min)(waitMs, 1000UL);
            }
            DWORD waitRes = WaitForMultipleObjects(ARRAYSIZE(waitHandles), waitHandles,
                                                   FALSE, waitMs);

            if (waitRes == WAIT_OBJECT_0) {
                break;
            } else if (waitRes == WAIT_OBJECT_0 + 1) {
                ResetEvent(g_wakeEvent);
            }
        }
    } catch (const std::exception& ex) {
        Wh_Log(L"Fatal exception in MemoryOptimizerWorker: %S", ex.what());
    } catch (...) {
        Wh_Log(L"Fatal unhandled exception in MemoryOptimizerWorker");
    }

    {
        std::lock_guard<std::recursive_mutex> lock(g_priorityMutex);
        RestoreForegroundBoostLocked();
    }

    RestoreAllThrottledProcesses();

    g_wasapiAudioMonitor.Stop();

    Wh_Log(L"Memory & Priority Optimizer engine stopped cleanly.");

    if (hrCom == S_OK || hrCom == S_FALSE) {
        CoUninitialize();
    }
}

// ---------------------------------------------------------------------------
// Settings Loader
// ---------------------------------------------------------------------------

static void LoadSettings() {
    std::lock_guard<std::mutex> lock(g_settingsMutex);

    // Section 1: Foreground Responsiveness & CPU Balancing
    g_settings.enableProBalance = Wh_GetIntSetting(L"enableProBalance") != 0;

    auto prioStr = WindhawkUtils::StringSetting::make(L"foregroundPriorityLevel");
    if (wcscmp(prioStr.get(), L"high") == 0) {
        g_settings.foregroundPriorityLevel = ForegroundPrioritySetting::High;
    } else {
        g_settings.foregroundPriorityLevel = ForegroundPrioritySetting::AboveNormal;
    }

    g_settings.enableForegroundCpuSets =
        Wh_GetIntSetting(L"enableForegroundCpuSets") != 0;

    g_settings.enableBackgroundCpuSets =
        Wh_GetIntSetting(L"enableBackgroundCpuSets") != 0;

    g_settings.enableBackgroundThrottling =
        Wh_GetIntSetting(L"enableBackgroundThrottling") != 0;

    int bgThrottle =
        (int)Wh_GetIntSetting(L"backgroundCpuThrottleThresholdPercent");
    g_settings.backgroundCpuThrottleThresholdPercent =
        std::clamp(bgThrottle, 5, 50);

    int sysContention =
        (int)Wh_GetIntSetting(L"systemCpuContentionThresholdPercent");
    g_settings.systemCpuContentionThresholdPercent =
        std::clamp(sysContention, 0, 95);

    g_settings.enableEcoQosManagement =
        Wh_GetIntSetting(L"enableEcoQosManagement") != 0;

    g_settings.enableAudioShielding =
        Wh_GetIntSetting(L"enableAudioShielding") != 0;

    g_settings.enableNetworkShielding =
        Wh_GetIntSetting(L"enableNetworkShielding") != 0;

    // Section 2: Smart Memory Management
    int thresh = (int)Wh_GetIntSetting(L"freeRamThresholdPercent");
    g_settings.freeRamThresholdPercent = (thresh <= 0) ? 0 : std::clamp(thresh, 5, 80);

    g_settings.trimMinimizedWindows =
        Wh_GetIntSetting(L"trimMinimizedWindows") != 0;

    g_settings.enableBrowserTabTrim =
        Wh_GetIntSetting(L"enableBrowserTabTrim") != 0;

    g_settings.pauseOnBattery = Wh_GetIntSetting(L"pauseOnBattery") != 0;

    g_settings.enableElectronMemoryCap =
        Wh_GetIntSetting(L"enableElectronMemoryCap") != 0;

    int capMb = (int)Wh_GetIntSetting(L"electronMemoryCapMb");
    g_settings.electronMemoryCapMb = (capMb <= 0) ? 0 : std::clamp(capMb, 100, 4000);

    int startupGrace = (int)Wh_GetIntSetting(L"processStartupGraceSeconds");
    g_settings.processStartupGraceSeconds = std::clamp(startupGrace, 1, 60);

    // Section 3: Hardware & Workload Protection
    g_settings.enableSmartAiOptimization =
        Wh_GetIntSetting(L"enableSmartAiOptimization") != 0;

    g_settings.enableDynamicPowerPlan =
        Wh_GetIntSetting(L"enableDynamicPowerPlan") != 0;
    if (!g_settings.enableDynamicPowerPlan) {
        RequestPerformancePlanAsync(false);
    }

    auto planSelStr = WindhawkUtils::StringSetting::make(L"powerPlanSelection");
    if (wcscmp(planSelStr.get(), L"ultimatePerformance") == 0) {
        g_settings.targetPowerPlanGuid = kGuidUltimatePerformance;
    } else if (wcscmp(planSelStr.get(), L"custom") == 0) {
        auto customGuidStr =
            WindhawkUtils::StringSetting::make(L"customPowerPlanGuid");
        g_settings.targetPowerPlanGuid = ParsePowerPlanGuid(
            customGuidStr.get(), kGuidHighPerformance);
    } else {
        g_settings.targetPowerPlanGuid = kGuidHighPerformance;
    }

    {
        std::lock_guard<std::mutex> lock(g_powerSchemeMutex);
        g_hasFailedPowerPlanGuid = false;
    }

    int gameGrace = (int)Wh_GetIntSetting(L"gameAltTabGracePeriodSeconds");
    g_settings.gameAltTabGracePeriodSeconds = std::clamp(gameGrace, 0, 300);

    // Section 4: Process Lists & Hotkeys
    auto customListStr = WindhawkUtils::StringSetting::make(L"customTargetList");
    g_settings.customTargetList = ParseProcessList(customListStr.get());

    auto customAiStr = WindhawkUtils::StringSetting::make(L"customAiProcesses");
    g_settings.customAiProcesses = ParseProcessList(customAiStr.get());

    auto exclListStr = WindhawkUtils::StringSetting::make(L"excludedProcesses");
    g_settings.excludedProcesses = ParseProcessList(exclListStr.get());

    g_settings.enablePanicHotkey = Wh_GetIntSetting(L"enablePanicHotkey") != 0;
    g_settings.enableHotkeySound = Wh_GetIntSetting(L"enableHotkeySound") != 0;

    // Hardware-Aware Auto-Tuning:
    // Automatically adapt thresholds to the machine's physical hardware capacity.
    const SystemHardwareProfile& hw = GetHardwareProfile();
    if (hw.isLowCoreCount) {
        if (g_settings.systemCpuContentionThresholdPercent > 50) {
            g_settings.systemCpuContentionThresholdPercent = 50;
        }
    }
}

// ---------------------------------------------------------------------------
// Mod Lifecycle Entry Points (Tool Mod)
// ---------------------------------------------------------------------------

BOOL WhTool_ModInit() {
    Wh_Log(L"[Boot] Initializing Smart Process Priority & RAM Optimizer...");

    const SystemHardwareProfile& hw = GetHardwareProfile();
    Wh_Log(
        L"[Boot] Hardware Profile: %.1f GB RAM, %u CPU cores%s.",
        hw.totalRamGb,
        hw.coreCount,
        hw.isHybridCpu ? L" (hybrid P/E cores)" : L"");

    HMODULE hNtdll = GetModuleHandleW(L"ntdll.dll");
    if (hNtdll) {
        g_pfnNtSetInformationProcess = (pfnNtSetInformationProcess)GetProcAddress(
            hNtdll, "NtSetInformationProcess");
        g_pfnNtQueryInformationProcess =
            (pfnNtQueryInformationProcess)GetProcAddress(
                hNtdll, "NtQueryInformationProcess");
    }

    HMODULE hShell32 = GetModuleHandleW(L"shell32.dll");
    if (hShell32) {
        g_pfnSHQueryUserNotificationState =
            (pfnSHQueryUserNotificationState)GetProcAddress(
                hShell32, "SHQueryUserNotificationState");
    }

    CheckAndRecoverCrashedPowerScheme();

    LoadSettings();

    g_stopEvent = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    g_wakeEvent = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    g_hookThreadReadyEvent = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    g_powerWakeEvent = CreateEventW(nullptr, FALSE, FALSE, nullptr);

    if (!g_stopEvent || !g_wakeEvent || !g_hookThreadReadyEvent || !g_powerWakeEvent) {
        Wh_Log(L"Fatal Error: Failed to create synchronization events.");
        if (g_stopEvent) {
            CloseHandle(g_stopEvent);
            g_stopEvent = nullptr;
        }
        if (g_wakeEvent) {
            CloseHandle(g_wakeEvent);
            g_wakeEvent = nullptr;
        }
        if (g_hookThreadReadyEvent) {
            CloseHandle(g_hookThreadReadyEvent);
            g_hookThreadReadyEvent = nullptr;
        }
        if (g_powerWakeEvent) {
            CloseHandle(g_powerWakeEvent);
            g_powerWakeEvent = nullptr;
        }
        return FALSE;
    }

    g_powerWorkerRunning.store(true, std::memory_order_release);
    g_powerWorkerThread.emplace(PowerSchemeWorkerProc);

    g_hookThreadRunning.store(true);
    DWORD hookThreadId = 0;
    g_hookThreadHandle =
        CreateThread(nullptr, 0, HookThreadProc, nullptr, 0, &hookThreadId);
    g_hookThreadId = hookThreadId;
    if (g_hookThreadHandle) {
        WaitForSingleObject(g_hookThreadReadyEvent, 3000);
    } else {
        Wh_Log(L"Warning: Failed to start event-hook thread; falling back to polling-only detection.");
        g_hookThreadRunning.store(false);
    }

    g_workerRunning.store(true);
    g_workerThread.emplace(MemoryOptimizerWorker);

    Wh_Log(L"[Boot] Mod engine initialized successfully.");
    return TRUE;
}

static void LogSettingsTransitions(const ModSettings& oldSettings,
                                   const ModSettings& newSettings) {
    if (oldSettings.enableDynamicPowerPlan != newSettings.enableDynamicPowerPlan) {
        if (newSettings.enableDynamicPowerPlan) {
            wchar_t guidStr[64]{};
            StringFromGUID2(newSettings.targetPowerPlanGuid, guidStr, ARRAYSIZE(guidStr));
            Wh_Log(
                L"[Power] Dynamic Performance Power Scheme: ON (Target: %s)",
                guidStr);
        } else {
            Wh_Log(L"[Power] Dynamic Performance Power Scheme: OFF");
        }
    } else if (newSettings.enableDynamicPowerPlan &&
               !IsEqualGUID(oldSettings.targetPowerPlanGuid, newSettings.targetPowerPlanGuid)) {
        wchar_t guidStr[64]{};
        StringFromGUID2(newSettings.targetPowerPlanGuid, guidStr, ARRAYSIZE(guidStr));
        Wh_Log(
            L"[Power] Dynamic Power Scheme target updated: %s",
            guidStr);
    }

    if (oldSettings.enableForegroundCpuSets != newSettings.enableForegroundCpuSets) {
        Wh_Log(
            L"[ProBalance] P-Core affinity for foreground app: %s",
            newSettings.enableForegroundCpuSets ? L"ON" : L"OFF");
    }

    if (oldSettings.enableProBalance != newSettings.enableProBalance) {
        Wh_Log(
            L"[ProBalance] Foreground Priority Boost (ProBalance): %s",
            newSettings.enableProBalance ? L"ON" : L"OFF");
    } else if (oldSettings.foregroundPriorityLevel != newSettings.foregroundPriorityLevel) {
        Wh_Log(
            L"[ProBalance] Foreground Priority Level: %s",
            (newSettings.foregroundPriorityLevel == ForegroundPrioritySetting::High)
                ? L"High"
                : L"AboveNormal");
    }

    if (oldSettings.enableBackgroundThrottling != newSettings.enableBackgroundThrottling) {
        Wh_Log(
            L"[Throttler] Background CPU Throttling: %s",
            newSettings.enableBackgroundThrottling ? L"ON" : L"OFF");
    }
    if (oldSettings.enableEcoQosManagement != newSettings.enableEcoQosManagement) {
        Wh_Log(
            L"[Throttler] Windows Efficiency Mode (EcoQoS) for background: %s",
            newSettings.enableEcoQosManagement ? L"ON" : L"OFF");
    }
    if (oldSettings.enableBackgroundCpuSets != newSettings.enableBackgroundCpuSets) {
        Wh_Log(
            L"[Throttler] E-Core confinement for background apps: %s",
            newSettings.enableBackgroundCpuSets ? L"ON" : L"OFF");
    }

    if (oldSettings.enableAudioShielding != newSettings.enableAudioShielding) {
        Wh_Log(
            L"[Sanctuary] Audio & Music Protection Shield: %s",
            newSettings.enableAudioShielding ? L"ON" : L"OFF");
    }
    if (oldSettings.enableNetworkShielding != newSettings.enableNetworkShielding) {
        Wh_Log(
            L"[Sanctuary] Network Activity Shield: %s",
            newSettings.enableNetworkShielding ? L"ON" : L"OFF");
    }

    if (oldSettings.trimMinimizedWindows != newSettings.trimMinimizedWindows) {
        Wh_Log(
            L"[Memory] Clean Minimized Windows: %s",
            newSettings.trimMinimizedWindows ? L"ON" : L"OFF");
    }
    if (oldSettings.enableBrowserTabTrim != newSettings.enableBrowserTabTrim) {
        Wh_Log(
            L"[Memory] Inactive Browser & Web App Tabs Trim: %s",
            newSettings.enableBrowserTabTrim ? L"ON" : L"OFF");
    }
    if (oldSettings.freeRamThresholdPercent != newSettings.freeRamThresholdPercent) {
        if (newSettings.freeRamThresholdPercent <= 0) {
            Wh_Log(L"[Memory] Standard Free RAM Threshold: Auto-Adaptive");
        } else {
            Wh_Log(
                L"[Memory] Standard Free RAM Threshold: %d%%",
                newSettings.freeRamThresholdPercent);
        }
    }
}

void WhTool_ModSettingsChanged() {
    Wh_Log(L"[Boot] Settings updated. Reloading configuration...");
    ModSettings oldSettings = GetSettingsSnapshot();
    LoadSettings();
    ModSettings newSettings = GetSettingsSnapshot();

    LogSettingsTransitions(oldSettings, newSettings);

    // If foreground boost was disabled, restore boosted process immediately.
    // Note: Background throttling restoration is handled safely by the worker
    // thread upon waking to avoid cross-thread data races on throttled processes.
    if (!newSettings.enableProBalance) {
        std::lock_guard<std::recursive_mutex> lock(g_priorityMutex);
        RestoreForegroundBoostLocked();
    } else {
        // Reset cached boosted PID so changes to priority level or CPU sets take effect immediately.
        g_currentBoostedPid.store(0, std::memory_order_release);
    }

    if (g_hookThreadRunning.load() && g_hookThreadId != 0) {
        if (newSettings.enablePanicHotkey && !g_panicHotkeyRegistered.load()) {
            PostThreadMessageW(g_hookThreadId, WM_APP, 1, 0);
        } else if (!newSettings.enablePanicHotkey && g_panicHotkeyRegistered.load()) {
            PostThreadMessageW(g_hookThreadId, WM_APP, 0, 0);
        }
    }

    if (newSettings.enableDynamicPowerPlan &&
        g_isPerformancePlanEngaged.load()) {
        RequestPerformancePlanAsync(true);
    }

    SignalWakeEvent();
}

void WhTool_ModUninit() {
    Wh_Log(L"[Shutdown] Deinitializing mod engine...");

    if (g_workerRunning.load()) {
        g_workerRunning.store(false);
        if (g_stopEvent) {
            SetEvent(g_stopEvent);
        }
    }

    const bool wasHookRunning =
        g_hookThreadRunning.exchange(false, std::memory_order_acq_rel);
    if (g_hookThreadHandle) {
        if (wasHookRunning && g_hookThreadId != 0) {
            PostThreadMessageW(g_hookThreadId, WM_QUIT, 0, 0);
        }
        WaitForSingleObject(g_hookThreadHandle, 3000);
        CloseHandle(g_hookThreadHandle);
        g_hookThreadHandle = nullptr;
    }

    if (g_workerThread && g_workerThread->joinable()) {
        g_workerThread->join();
        g_workerThread.reset();
    }

    if (g_powerWorkerRunning.load()) {
        g_powerWorkerRunning.store(false, std::memory_order_release);
        if (g_powerWakeEvent) {
            SetEvent(g_powerWakeEvent);
        }
        if (g_powerWorkerThread && g_powerWorkerThread->joinable()) {
            g_powerWorkerThread->join();
        }
        g_powerWorkerThread.reset();
    }
    if (g_powerWakeEvent) {
        CloseHandle(g_powerWakeEvent);
        g_powerWakeEvent = nullptr;
    }

    RestoreAllThrottledProcesses();
    RestoreAllSoftTrimmedProcesses();
    g_browserTabCpuSamples.clear();
    g_audioPidLastActive.clear();
    g_audioPidsCache.clear();
    g_audioWorkerSamples.clear();
    g_audioWorkerActiveUntil.clear();
    g_loggedAudioWorkers.clear();
    g_lastCalmSampleTime.clear();
    g_singleCoreSatHits.clear();
    {
        std::lock_guard<std::mutex> lock(g_identityCacheMutex);
        g_identityCache.clear();
    }
    {
        std::lock_guard<std::mutex> lock(g_pageFaultBackoffMutex);
        g_pageFaultBackoff.clear();
    }
    {
        std::lock_guard<std::recursive_mutex> lock(g_priorityMutex);
        RestoreForegroundBoostLocked();
    }
    RestoreOriginalPowerScheme(/*forUninit=*/true);
    size_t immuneCount = 0;
    {
        std::lock_guard<std::mutex> lock(g_immunitySetMutex);
        immuneCount = g_accessDeniedImmunitySet.size();
        g_accessDeniedImmunitySet.clear();
    }
    {
        std::lock_guard<std::mutex> lock(g_classifyCacheMutex);
        g_processClassCache.clear();
    }
    ClearGameSanctuary();

    if (g_stopEvent) {
        CloseHandle(g_stopEvent);
        g_stopEvent = nullptr;
    }
    CloseWakeEventSafe();
    if (g_hookThreadReadyEvent) {
        CloseHandle(g_hookThreadReadyEvent);
        g_hookThreadReadyEvent = nullptr;
    }

    {
        double sessionGb = g_sessionBytesReclaimed.load(std::memory_order_relaxed) / (1024.0 * 1024.0 * 1024.0);
        // NOLINTNEXTLINE(bugprone-unused-local-non-trivial-variable)
        std::wstring uptime =
            FormatUptime(g_modStartTime, std::chrono::steady_clock::now());
        Wh_Log(L"========================================");
        Wh_Log(L"Smart Process Priority & RAM Optimizer");
        Wh_Log(L"Session Summary Report:");
        Wh_Log(L"  Total Uptime: %s", uptime.c_str());
        Wh_Log(L"  Total RAM Reclaimed: %.2f GB trimmed from working sets across %u passes (%u hard, %u soft trimmings)",
               sessionGb,
               g_sessionCleanupPasses.load(std::memory_order_relaxed),
               g_sessionProcessesTrimmedTotal.load(std::memory_order_relaxed),
               g_sessionProcessesSoftTrimmedTotal.load(std::memory_order_relaxed));
        Wh_Log(L"  ProBalance Boost Transitions: %u",
               g_sessionBoostTransitions.load());
        Wh_Log(L"  Background Throttle Transitions: %u",
               g_sessionThrottleTransitions.load());
        Wh_Log(L"  Skipped (Access Denied / Elevated): %zu",
               immuneCount);
        Wh_Log(L"========================================");
    }

    Wh_Log(L"Mod unloaded cleanly.");
}

// clang-format off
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
// clang-format on

// ==WindhawkMod==
// @id              live-video-wallpaper
// @name            Live Video Wallpaper
// @description     Play MP4 videos as your Windows desktop wallpaper using hardware-accelerated Media Foundation rendering with a built-in runtime performance profiler (`Ctrl+Alt+D` to toggle HUD).
// @version         1.2
// @author          AKS HAY
// @github          https://github.com/sysakshay
// @license         GPL-3.0
// @include         explorer.exe
// @compilerOptions -ladvapi32 -lshell32 -lgdi32 -lshlwapi -lcomdlg32 -ldwmapi -lmfplat -lmfuuid -luuid -ld3d11 -ldxgi -lole32 -loleaut32 -lpsapi -lwtsapi32
// ==/WindhawkMod==
// ==WindhawkModReadme==
/*
# Live Video Wallpaper

> ## ⚠️ **`QUICK NOTES`**
> * **Supported Formats:** Plays local `.mp4`, `.m4v`, `.mov`, `.wmv`, and `.webm` files (or entire folders) using hardware-accelerated **Direct3D 11 + Windows Media Foundation**.
> * **Fastest Setup:** Press **`Ctrl + Alt + G`** on the desktop to pick a single video, multi-select (`Ctrl`/`Shift`), or click **Select This Folder**.
> * **Windows 11 Context Menu:** Enable **Explorer Right-Click Menu** in Settings to see *"Set as live wallpaper"* (under **Show more options** on Windows 11).
> * **Smart Pause & Recovery:** Automatically pauses when all monitors are covered by fullscreen apps, on laptop battery (configurable), or when locked, and recovers from `Win+D` / Show Desktop and D3D device loss.

---
&nbsp;

# 🏞️ Feature Gallery

### `Selecting Wallpapers & Folders`

| Action&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp; | Preview |
| --- | --- |
| **Pick a Video (`Ctrl + Alt + G`)** | ![Selecting Wallpaper](https://raw.githubusercontent.com/sysakshay/wh-live-wallpaper/main/previews/selecting_wallpaper.gif) |
| **Select a Folder (`Select This Folder`)** | ![Selecting Folder](https://raw.githubusercontent.com/sysakshay/wh-live-wallpaper/main/previews/selecting_folder.gif) |

---

### `Playlist & Cycling`

| Action&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp; | Preview |
| --- | --- |
| **Cycle Wallpapers (`Ctrl + Alt + ← / →`)** | ![Cycling Wallpaper](https://raw.githubusercontent.com/sysakshay/wh-live-wallpaper/main/previews/cycling_wallpaper.gif) |

Enable **Cycle this wallpaper automatically** in Settings (active only when a folder with 2+ videos or multiple files are selected) to switch **after each video ends** or on a **timed interval** (`30s` to `1h`), in **sequential** or **shuffle** order.

---

### `Performance Profiler HUD`

| Feature&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp; | Preview |
| --- | --- |
| **Live Diagnostics (`Ctrl + Alt + D`)** | ![Performance Profiler HUD](https://raw.githubusercontent.com/sysakshay/wh-live-wallpaper/main/previews/live_wallpaper_profiler.png) |

Enable `Ctrl + Alt + D` in Settings to inspect live **Video FPS**, **Frame Pace (`P95` / `P99`)**, **Pipeline budget bar**, **Explorer CPU / RAM**, **Dedicated & Shared VRAM**, and smoothed stage timings (`Decode`, `Transfer`, `Present`, `Occlusion`). Zero overhead when disabled.

---
&nbsp;

# 🎮 Controls & Hotkeys

| Shortcut | Action | What it does |
| :--- | :--- | :--- |
| **`Ctrl + Alt + G`** | **📂 Pick Wallpaper** | Open the picker to choose a single video, multi-select videos, or **Select This Folder** |
| **`Ctrl + Alt + ← / →`** | **◀▶ Cycle Wallpaper** | Switch to the previous or next video in the active folder or selection |
| **`Ctrl + Alt + H`** | **🙈 Show / Hide** | Hide and pause the live wallpaper and audio, or show and resume playback |
| **`Ctrl + Alt + D`** | **📊 Profiler HUD** | Toggle the live diagnostics overlay (off by default — enable in Settings) |

---
&nbsp;

# ⚙️ Settings Overview

| Section | Options | Notes |
| :--- | :--- | :--- |
| **🎬 Wallpaper Source** | Video or folder path | Accepts a local file or directory path (or use `Ctrl + Alt + G`) |
| **🔁 Playlist & Cycling** | Auto-cycle, Timing, Order | Active only when multiple wallpapers or a folder with 2+ videos are selected |
| **🖥️ Display & Scaling** | `Fill` / `Cover` / `Fit` + `Span` / `Clone` | Per-monitor aspect scaling in `Clone`, or one continuous video in `Span` |
| **🔊 Audio** | Mute toggle, Volume (`0%`–`100%`) | Automatically restores mute/volume state when unpausing |
| **⚡ Power & Performance** | Target FPS (`Monitor` / `60` / `30` / `15`), Battery mode, Occlusion rate | Pauses on fullscreen apps, battery (optional), and lock/RDP |
| **⌨️ Shortcuts & Menu** | Hotkey toggles + Explorer right-click menu | Optional *"Set as live wallpaper"* context menu item (virtualized in Explorer, no registry writes) |

---
&nbsp;

# ⚡ Architecture & Optimizations

| Area | How it works |
| :--- | :--- |
| **Direct DX11 + Offscreen Fallback** | Renders directly into the DXGI flip-model (`DXGI_SWAP_EFFECT_FLIP_DISCARD`) back buffer when supported, falling back cleanly to an offscreen `B8G8R8A8_UNORM` target if needed. |
| **Desktop Embedding** | Attaches behind `SHELLDLL_DefView` (supporting both classic top-level `WorkerW` and Windows 11 24H2+ `Progman` child `WorkerW`), with `Win+D` / Show Desktop protection and cold-boot watchdog recovery. |
| **Zero Input Latency** | Uses `HTTRANSPARENT`, `WS_EX_TRANSPARENT`, and `WS_DISABLED` so desktop clicks, selection boxes, and right-click menus have 0 ms delay. |
| **Fast Occlusion Screening** | Uses `EVENT_SYSTEM_FOREGROUND` plus cached monitor rects and bounding-box early-outs to skip hidden, cloaked, and transparent overlay windows. |

---
&nbsp;

# ℹ️ Credits & Links

* **Author:** AKS HAY ([GitHub](https://github.com/sysakshay))
* **Repository:** [sysakshay/wh-live-wallpaper](https://github.com/sysakshay/wh-live-wallpaper)
* **License:** GPL-3.0
*/
// ==/WindhawkModReadme==

// clang-format off
// ==WindhawkModSettings==
/*
- source:
  - videoPath: ""
    $name: 📁 Video or folder path
    $description: |-
      ⮩ Press [Ctrl + Alt + G] on the desktop to pick file(s) or a folder.
      Or paste a local path below (.mp4, .m4v, .mov, .wmv, .webm).
  $name: 🎬 Wallpaper Source
  $description: Choose a local video or folder for your desktop.

- cycling:
  - autoCycleWallpapers: false
    $name: 🔄 Cycle this wallpaper automatically
    $description: >-
      Only active when multiple wallpapers are selected (via Ctrl+Alt+G multi-select or a folder with
      2+ videos). Ignored when only a single wallpaper is selected.
  - autoCycleTiming: after_video
    $name: ⏱️ When to cycle
    $description: Trigger condition for switching to the next wallpaper while automatic cycling is enabled.
    $options:
      - after_video: 🎬 After current video ends
      - "30": ⏱️ Every 30 seconds
      - "60": ⏱️ Every 1 minute
      - "300": 🕒 Every 5 minutes
      - "900": 🕒 Every 15 minutes
      - "1800": 🕒 Every 30 minutes
      - "3600": 🕐 Every 1 hour
  - autoCycleOrder: sequential
    $name: 🔀 How to cycle (order)
    $description: Playback order used when cycling through your selected wallpapers.
    $options:
      - sequential: ➡️ Sequential (in order)
      - shuffle: 🎲 Shuffle (random, no immediate repeat)
  $name: 🔁 Playlist & Cycling
  $description: Configure automatic switching when multiple wallpapers or a folder are selected.

- display:
  - fitMode: fill
    $name: 📐 Scaling mode
    $description: How the video fits inside each display area.
    $options:
      - fill: 🟦 Fill / Stretch — Fill entire screen (stretches if aspect differs)
      - cover: 🟩 Cover / Zoom — Fill screen without distortion (crops edges)
      - fit: ⬛ Fit / Letterbox — Preserve full frame with black bars
  - displayLayout: span
    $name: 🖵 Multi-monitor layout
    $description: Span one continuous video across all monitors, or clone it independently on each screen.
    $options:
      - span: 🌐 Span all screens (one continuous video)
      - clone: 🪞 Clone on each screen (same video per monitor)
  $name: 🖥️ Display & Scaling
  $description: Control video aspect ratio scaling and multi-monitor behavior.

- audio:
  - audioMuted: true
    $name: 🔇 Mute audio output
    $description: Silence any audio track embedded in the wallpaper video.
  - audioVolume: "100"
    $name: 🎚️ Audio volume
    $description: Output volume percentage when audio is unmuted.
    $options:
      - "100": 🔊 100% (Maximum)
      - "90": 🔊 90%
      - "80": 🔊 80%
      - "70": 🔉 70%
      - "60": 🔉 60%
      - "50": 🔉 50%
      - "40": 🔈 40%
      - "30": 🔈 30%
      - "20": 🔈 20%
      - "10": 🔈 10%
      - "0": 🔇 0% (Muted)
  $name: 🔊 Audio
  $description: Control embedded video audio playback and volume level.

- performance:
  - targetFps: "60"
    $name: 🎞️ Target frame rate (FPS)
    $description: Maximum render frame rate, or sync directly to your monitor refresh rate.
    $options:
      - monitor: 🟢 Monitor refresh rate (V-Sync)
      - "60": 🟢 60 FPS (Smooth)
      - "30": 🟡 30 FPS (Balanced)
      - "15": 🔵 15 FPS (Low power)
  - batteryMode: pause
    $name: 🔋 Battery saving mode
    $description: Playback behavior when a laptop is unplugged from AC power.
    $options:
      - pause: 🟢 Pause video (maximum battery life)
      - drop: 🟡 Drop to 15 FPS (reduced power)
      - normal: 🔴 Play normally (ignore battery)
  - occlusionInterval: normal
    $name: 👁️ Fullscreen pause check interval
    $description: Background safety-net polling rate for detecting fullscreen apps covering the desktop.
    $options:
      - fast: 🔴 Fast (100 ms)
      - normal: 🟢 Normal (250 ms — Recommended)
      - relaxed: 🟡 Relaxed / Battery Saver (500 ms)
  $name: ⚡ Power & Performance
  $description: Tune frame rate, laptop battery saving, and fullscreen occlusion checks.

- controls:
  - filePickerHotkey: true
    $name: 📂 [Ctrl + Alt + G] — Pick video(s) or folder
    $description: Open the interactive picker for a single video, multi-select, or folder.
  - cycleHotkey: true
    $name: ◀▶ [Ctrl + Alt + ← / →] — Switch wallpaper
    $description: Cycle backward or forward through your active folder or selection.
  - visibilityHotkey: true
    $name: 🙈 [Ctrl + Alt + H] — Show / Hide wallpaper
    $description: Toggle wallpaper visibility and pause playback.
  - contextMenuEnabled: false
    $name: 🖱️ Explorer Right-Click Menu — "Set as live wallpaper"
    $description: >-
      Add a right-click entry on video files in Windows Explorer (shown under "Show more options"
      on Windows 11).
  - profilerHotkey: false
    $name: 📊 [Ctrl + Alt + D] — Performance Profiler HUD
    $description: Toggle the live GPU/FPS diagnostics overlay (disabled by default).
  $name: ⌨️ Shortcuts & Explorer Menu
  $description: Toggle global desktop hotkeys and Windows Explorer integration.
*/
// ==/WindhawkModSettings==
// clang-format on


// ============================================================================
// Global / System Includes
// ============================================================================
#include <algorithm>
#include <atomic>
#include <commdlg.h>
#include <d3d11.h>
#include <dwmapi.h>
#include <dxgi1_2.h>
#include <dxgi1_4.h>
#include <mfapi.h>
#include <mferror.h>
#include <mfmediaengine.h>
#include <mutex>
#include <optional>
#include <psapi.h>
#include <shlwapi.h>
#include <shobjidl.h>
#include <stdio.h>
#include <string>
#include <unordered_map>
#include <unordered_set>
#include <vector>
#include <windhawk_utils.h>
#include <windows.h>
#include <wtsapi32.h>

// ============================================================================
// Project Headers
// ============================================================================
// ============================================================================
// PerformanceProfiler.h
// Professional-Grade Runtime Profiling & Diagnostics System for Windhawk Mods
// ============================================================================
//
// This module provides comprehensive CPU, GPU, VRAM, RAM, and Frame Timing
// diagnostics modeled after built-in developer profiling systems in Unity,
// Unreal Engine, and Chrome Tracing.
//
// CRITICAL DESIGN GUARANTEES:
// 1. Zero Runtime Overhead when Disabled (Mode 0): Every profiling entry point
//    is guarded by an inline relaxed atomic branch check. When disabled, section
//    timers, QPC queries, and memory inspections do not execute.
// 2. Pure Instrumentation: Does not alter rendering logic, architecture, or
//    playback timing.
// 3. Native Windows APIs Only: Uses QueryPerformanceCounter, GetProcessTimes,
//    GetThreadTimes, K32GetProcessMemoryInfo, and DXGI memory queries.
// 4. Thread-Safe & Allocation-Free During Rendering: Uses static circular ring
//    buffers and lock-free atomic counters to eliminate heap churn.
// ============================================================================



// ---------------------------------------------------------------------------
// Minimal COM smart pointer (kept dependency-free rather than relying on
// <wrl/client.h>, which isn't reliably available in this MinGW toolchain).
// ---------------------------------------------------------------------------
template <typename T> struct ComPtr {
  T *ptr = nullptr;
  ComPtr() = default;
  ComPtr(T *p) : ptr(p) {
    if (ptr)
      ptr->AddRef();
  }
  ComPtr(const ComPtr &other) {
    ptr = other.ptr;
    if (ptr)
      ptr->AddRef();
  }
  ComPtr(ComPtr &&other) noexcept : ptr(other.ptr) { other.ptr = nullptr; }
  ComPtr &operator=(T *p) {
    if (ptr != p) {
      Reset();
      ptr = p;
      if (ptr)
        ptr->AddRef();
    }
    return *this;
  }
  ComPtr &operator=(const ComPtr &other) {
    if (this != &other) {
      Reset();
      ptr = other.ptr;
      if (ptr)
        ptr->AddRef();
    }
    return *this;
  }
  ComPtr &operator=(ComPtr &&other) noexcept {
    if (this != &other) {
      Reset();
      ptr = other.ptr;
      other.ptr = nullptr;
    }
    return *this;
  }
  ~ComPtr() { Reset(); }
  void Reset() {
    if (ptr) {
      ptr->Release();
      ptr = nullptr;
    }
  }
  T **operator&() {
    // Prevent leaks: release any existing object before handing out the
    // raw pointer for a COM creation call to overwrite.
    Reset();
    return &ptr;
  }
  T *operator->() const { return ptr; }
  T *Get() const { return ptr; }
  operator T *() const { return ptr; }
};

// ----------------------------------------------------------------------------
// Profiler Operating Modes
// ----------------------------------------------------------------------------
enum class ProfilerMode {
  Disabled = 0, // Zero overhead (single relaxed atomic check)
  Overlay = 1   // Live on-screen statistics and bottleneck analysis
};

// ----------------------------------------------------------------------------
// Rolling Ring Buffer (History & Histogram Calculation)
// Fixed-capacity circular buffer avoiding dynamic allocations during rendering.
// ----------------------------------------------------------------------------
template <size_t Capacity> class RollingHistory {
public:
  float values[Capacity] = {};
  size_t count = 0;
  size_t head = 0;

  void Record(float v) {
    values[head] = v;
    head = (head + 1) % Capacity;
    if (count < Capacity) {
      count++;
    }
  }

  void Reset() {
    count = 0;
    head = 0;
  }

  float GetAverage() const {
    if (count == 0)
      return 0.0f;
    double sum = 0.0;
    for (size_t i = 0; i < count; ++i) {
      sum += values[i];
    }
    return static_cast<float>(sum / count);
  }

  float GetMin() const {
    if (count == 0)
      return 0.0f;
    float m = values[0];
    for (size_t i = 1; i < count; ++i) {
      if (values[i] < m)
        m = values[i];
    }
    return m;
  }

  float GetMax() const {
    if (count == 0)
      return 0.0f;
    float m = values[0];
    for (size_t i = 1; i < count; ++i) {
      if (values[i] > m)
        m = values[i];
    }
    return m;
  }

  // Computes two statistical percentiles in a single sorting pass to avoid
  // duplicate sorting overhead when querying both P95 and P99 simultaneously.
  void GetSortedPercentiles(float p1, float p2, float &out1, float &out2) const {
    if (count == 0) {
      out1 = 0.0f;
      out2 = 0.0f;
      return;
    }
    if (count == 1) {
      out1 = values[0];
      out2 = values[0];
      return;
    }

    float temp[Capacity];
    for (size_t i = 0; i < count; ++i) {
      temp[i] = values[i];
    }
    std::sort(temp, temp + count);
    size_t idx1 = static_cast<size_t>(p1 * (count - 1));
    if (idx1 >= count)
      idx1 = count - 1;
    size_t idx2 = static_cast<size_t>(p2 * (count - 1));
    if (idx2 >= count)
      idx2 = count - 1;
    out1 = temp[idx1];
    out2 = temp[idx2];
  }
};

// ----------------------------------------------------------------------------
// Section Timer for Code Brackets
// Tracks high-precision execution metrics across individual code sections.
// ----------------------------------------------------------------------------
struct SectionTimer {
  LONGLONG totalTicks = 0;
  LONGLONG lastTicks = 0;
  LONGLONG minTicks = LLONG_MAX;
  LONGLONG maxTicks = 0;
  double emaTicks = 0.0;
  UINT64 callCount = 0;

  void RecordTicks(LONGLONG ticks) {
    totalTicks += ticks;
    lastTicks = ticks;
    if (callCount == 0) {
      emaTicks = static_cast<double>(ticks);
    } else {
      emaTicks = (emaTicks * 0.85) + (static_cast<double>(ticks) * 0.15);
    }
    if (ticks < minTicks)
      minTicks = ticks;
    if (ticks > maxTicks)
      maxTicks = ticks;
    callCount++;
  }

  float GetAvgMs(double ticksPerMs) const {
    if (callCount == 0 || ticksPerMs <= 0.0)
      return 0.0f;
    return static_cast<float>(emaTicks / ticksPerMs);
  }

  float GetMaxMs(double ticksPerMs) const {
    if (callCount == 0 || ticksPerMs <= 0.0)
      return 0.0f;
    return static_cast<float>(static_cast<double>(maxTicks) / ticksPerMs);
  }

  void Reset() {
    totalTicks = 0;
    lastTicks = 0;
    minTicks = LLONG_MAX;
    maxTicks = 0;
    emaTicks = 0.0;
    callCount = 0;
  }
};

// ----------------------------------------------------------------------------
// Comprehensive Diagnostic State Structs
// ----------------------------------------------------------------------------

struct CPUStats {
  float explorerProcessPct = 0.0f;
  float wallpaperThreadPct = 0.0f;
  float averagePct = 0.0f;
  float peakPct = 0.0f;
};

struct GPUStats {
  UINT64 dedicatedVRAMBytes = 0;
  UINT64 sharedGPUBytes = 0;
  float frameTimeMs = 0.0f;
  float presentLatencyMs = 0.0f;
  bool idle = false;
  bool saturated = false;
  bool decodeLimited = false;
  bool presentationLimited = false;
};

struct MemoryStats {
  UINT64 workingSetBytes = 0;
  UINT64 commitSizeBytes = 0;
  UINT64 peakWorkingSetBytes = 0;
  UINT64 peakCommitBytes = 0;
  bool continuousGrowthWarning = false;
};

struct VideoStats {
  int width = 0;
  int height = 0;
  float fps = 0.0f;
  wchar_t codec[32] = L"Unknown";
};

struct RenderingStats {
  float targetFPS = 60.0f;
  float actualFPS = 0.0f;
  float averageFPS = 0.0f;
  float avgFrameTimeMs = 0.0f;
  float worstFrameTimeMs = 0.0f;
  float bestFrameTimeMs = 0.0f;
  float p99FrameTimeMs = 0.0f;
  float p95FrameTimeMs = 0.0f;
  UINT64 missedFrames = 0;
  UINT64 successfulPresent = 0;
  UINT64 failedPresent = 0;
  UINT64 successfulTransfer = 0;
  UINT64 failedTransfer = 0;
  float tickRate = 0.0f;
  float cpuRenderTimeMs = 0.0f;
};

struct DeviceHealth {
  UINT32 dxgiDeviceLostCount = 0;
  UINT32 dxgiResetCount = 0;
  UINT32 mfErrorCount = 0;
  UINT32 recoveryCount = 0;
  UINT32 reloadCount = 0;
  UINT32 resizeCount = 0;
  UINT32 displayChangeCount = 0;
};

struct WindowsState {
  int batteryPct = -1; // -1 if on desktop / no battery
  bool fullscreenPauseActive = false;
  bool batteryPauseActive = false;
  bool sessionPauseActive = false;
  bool wallpaperHidden = false;
  int refreshRate = 60;
  int screenWidth = 0;
  int screenHeight = 0;
  int numMonitors = 1;
};

struct ResourceStats {
  UINT32 textures = 0;
  UINT32 swapChains = 0;
  UINT32 mediaEngines = 0;
  UINT32 videoSurfaces = 0;
  UINT32 liveComObjects = 0;
};

// ----------------------------------------------------------------------------
// Static Profiler Engine API
// ----------------------------------------------------------------------------
class Profiler {
public:
  static void Initialize(ID3D11Device *device, IDXGISwapChain *swapChain);
  static void Shutdown();

  static inline ProfilerMode GetMode() {
    return g_mode.load(std::memory_order_relaxed);
  }
  static void SetMode(ProfilerMode mode);
  static void CycleMode();

  static inline bool IsEnabled() {
    return GetMode() != ProfilerMode::Disabled;
  }

  // --------------------------------------------------------------------------
  // Frame & Bracket Timing Gates (Inline & Zero-Overhead when Disabled)
  // --------------------------------------------------------------------------
  static inline void BeginFrame(DWORD frameNumber) {
    if (!IsEnabled())
      return;
    BeginFrameImpl(frameNumber);
  }

  static inline void RecordTickCall() {
    if (!IsEnabled())
      return;
    RecordTickCallImpl();
  }

  static inline void EndFrame() {
    if (!IsEnabled())
      return;
    EndFrameImpl();
  }

  static inline void BeginSection(const char *name) {
    if (!IsEnabled())
      return;
    BeginSectionImpl(name);
  }

  static inline void EndSection(const char *name) {
    if (!IsEnabled())
      return;
    EndSectionImpl(name);
  }

  // --------------------------------------------------------------------------
  // Event & Metric Recording API
  // --------------------------------------------------------------------------
  static inline void RecordPresent(HRESULT hr, double durationMs) {
    if (!IsEnabled())
      return;
    RecordPresentImpl(hr, durationMs);
  }

  static inline void RecordTransfer(HRESULT hr) {
    if (!IsEnabled())
      return;
    RecordTransferImpl(hr);
  }

  static inline void RecordEvent(const wchar_t *eventName) {
    if (!IsEnabled())
      return;
    RecordEventImpl(eventName);
  }

  static inline void RecordVideoMetadata(int w, int h, const wchar_t *codecStr,
                                         float fps) {
    if (!IsEnabled())
      return;
    RecordVideoMetadataImpl(w, h, codecStr, fps);
  }

  static inline void UpdateWindowsState(bool fullscreenPaused,
                                        bool batteryPaused, bool sessionPaused,
                                        bool hidden, bool onBattery,
                                        int targetFps = 60, int refreshHz = 60,
                                        int numMonitors = 1, int screenW = 0,
                                        int screenH = 0) {
    if (!IsEnabled())
      return;
    UpdateWindowsStateImpl(fullscreenPaused, batteryPaused, sessionPaused,
                           hidden, onBattery, targetFps, refreshHz, numMonitors,
                           screenW, screenH);
  }

  static inline void UpdateResourceStats(int textures, int swapChains,
                                         int mediaEngines, int videoSurfaces,
                                         int liveComObjects) {
    if (!IsEnabled())
      return;
    UpdateResourceStatsImpl(textures, swapChains, mediaEngines, videoSurfaces,
                            liveComObjects);
  }

  // --------------------------------------------------------------------------
  // Diagnostics Rendering & Output
  // --------------------------------------------------------------------------
  static void DrawOverlay(HWND hwnd, ID3D11Texture2D *targetTexture);

private:
  static std::atomic<ProfilerMode> g_mode;

  static void BeginFrameImpl(DWORD frameNumber);
  static void EndFrameImpl();
  static void BeginSectionImpl(const char *name);
  static void EndSectionImpl(const char *name);
  static void RecordPresentImpl(HRESULT hr, double durationMs);
  static void RecordTransferImpl(HRESULT hr);
  static void RecordEventImpl(const wchar_t *eventName);
  static void RecordVideoMetadataImpl(int w, int h, const wchar_t *codecStr,
                                      float fps);
  static void UpdateWindowsStateImpl(bool fullscreenPaused, bool batteryPaused,
                                     bool sessionPaused, bool hidden,
                                     bool onBattery, int targetFps,
                                     int refreshHz, int numMonitors,
                                     int screenW, int screenH);
  static void UpdateResourceStatsImpl(int textures, int swapChains,
                                      int mediaEngines, int videoSurfaces,
                                      int liveComObjects);
  static void RecordCPU();
  static void RecordMemory();
  static void RecordTickCallImpl();
};
// ============================================================================
// CPP Implementations
// ============================================================================
// ============================================================================
// PerformanceProfiler.cpp
// Professional-Grade Runtime Profiling & Diagnostics System for Windhawk Mods
// ============================================================================
//
// Implements high-precision QPC timing, circular ring buffer statistics,
// psapi process memory queries, DXGI VRAM tracking, bottleneck detection,
// periodic 5-second logging, and live on-screen overlay rendering.
// ============================================================================


// ----------------------------------------------------------------------------
// Static Profiler State
// ----------------------------------------------------------------------------
std::atomic<ProfilerMode> Profiler::g_mode{ProfilerMode::Disabled};

namespace {
LARGE_INTEGER s_qpcFreq = {};
double s_ticksPerMs = 1.0;

// Rolling histories
RollingHistory<60> s_history60;

// Named section timers
struct SectionEntry {
  const char *rawPtr;
  char name[64];
  SectionTimer timer;
};
SectionEntry s_sections[16] = {};
int s_numSections = 0;

// Section call stack (supports up to 8 nested BeginSection/EndSection levels)
struct SectionStackItem {
  SectionTimer *timer;
  LONGLONG startTicks;
};
SectionStackItem s_sectionStack[8] = {};
int s_stackDepth = 0;

// Frame timing state
LONGLONG s_frameStartTicks = 0;
DWORD s_currentFrameNum = 0;
LONGLONG s_lastCPUCheckTicks = 0;
LONGLONG s_lastTickRateWindowTicks = 0;
UINT32 s_tickCallCountInWindow = 0;
LONGLONG s_lastFramePresentTicks = 0;
LONGLONG s_fpsWindowStartTicks = 0;
UINT32 s_fpsWindowFrames = 0;
float s_lastHudDrawMs = 0.0f;

// CPU utilization tracking
ULONGLONG s_lastProcessTime = 0;
ULONGLONG s_lastThreadTime = 0;
int s_numProcessors = 1;

// Global diagnostic structures
CPUStats s_cpuStats = {};
GPUStats s_gpuStats = {};
MemoryStats s_memStats = {};
VideoStats s_videoStats = {};
RenderingStats s_renderStats = {};
DeviceHealth s_deviceHealth = {};
WindowsState s_winState = {};
ResourceStats s_resourceStats = {};

// DXGI adapter reference for VRAM queries
[[clang::no_destroy]] ComPtr<IDXGIAdapter3> s_dxgiAdapter3;

// Cached D3D11 device and offscreen texture for overlay rendering when backbuffer is flip-model
[[clang::no_destroy]] ComPtr<ID3D11Device> s_d3dDevice;
[[clang::no_destroy]] ComPtr<ID3D11DeviceContext> s_d3dContext;
[[clang::no_destroy]] ComPtr<ID3D11Texture2D> s_overlayTexture;

// Cached overlay lines and GDI font handles
struct OverlayCache {
  enum class RowKind { Normal, Section, Spacer };
  struct Line {
    wchar_t text[128];
    wchar_t rightText[48];
    COLORREF color;
    COLORREF rightColor;
    RowKind kind;
  } lines[24];
  int numLines = 0;
  wchar_t statusBadge[32] = L"OPTIMAL";
  COLORREF statusColor = RGB(90, 235, 130);
  LONGLONG lastUpdateTicks = 0;
  HFONT hFontRegular = nullptr;
  HFONT hFontBold = nullptr;

  void ReleaseFonts() {
    if (hFontRegular) {
      DeleteObject(hFontRegular);
      hFontRegular = nullptr;
    }
    if (hFontBold) {
      DeleteObject(hFontBold);
      hFontBold = nullptr;
    }
  }

  ~OverlayCache() { ReleaseFonts(); }
};
OverlayCache s_overlayCache;

// Helper to retrieve or register a section by name without allocations
SectionTimer *GetOrRegisterSection(const char *name) {
  for (int i = 0; i < s_numSections; ++i) {
    if (s_sections[i].rawPtr == name || strcmp(s_sections[i].name, name) == 0) {
      return &s_sections[i].timer;
    }
  }
  if (s_numSections < 16) {
    int idx = s_numSections++;
    s_sections[idx].rawPtr = name;
    strncpy(s_sections[idx].name, name, sizeof(s_sections[idx].name) - 1);
    s_sections[idx].name[sizeof(s_sections[idx].name) - 1] = '\0';
    s_sections[idx].timer.Reset();
    return &s_sections[idx].timer;
  }
  return nullptr;
}

// Converts FILETIME pair (kernel + user) to 100ns units
ULONGLONG FileTimeToULL(const FILETIME &ftKernel, const FILETIME &ftUser) {
  ULARGE_INTEGER uKernel, uUser;
  uKernel.LowPart = ftKernel.dwLowDateTime;
  uKernel.HighPart = ftKernel.dwHighDateTime;
  uUser.LowPart = ftUser.dwLowDateTime;
  uUser.HighPart = ftUser.dwHighDateTime;
  return uKernel.QuadPart + uUser.QuadPart;
}

void FormatBudgetBar(float ratio, wchar_t *buf, size_t bufChars) {
  constexpr int kWidth = 10;
  int filled = static_cast<int>(ratio * kWidth + 0.5f);
  if (ratio > 0.0f && filled == 0)
    filled = 1;
  if (filled < 0)
    filled = 0;
  if (filled > kWidth)
    filled = kWidth;
  if (bufChars < kWidth + 3)
    return;
  buf[0] = L'[';
  for (int i = 0; i < kWidth; ++i) {
    buf[1 + i] = (i < filled) ? L'=' : L'-';
  }
  buf[1 + kWidth] = L']';
  buf[2 + kWidth] = L'\0';
}
} // namespace

// ----------------------------------------------------------------------------
// Initialization & Shutdown
// ----------------------------------------------------------------------------
void Profiler::Initialize(ID3D11Device *device, IDXGISwapChain *swapChain) {
  QueryPerformanceFrequency(&s_qpcFreq);
  if (s_qpcFreq.QuadPart > 0) {
    s_ticksPerMs = static_cast<double>(s_qpcFreq.QuadPart) / 1000.0;
  }

  SYSTEM_INFO sysInfo = {};
  GetSystemInfo(&sysInfo);
  s_numProcessors =
      sysInfo.dwNumberOfProcessors > 0 ? sysInfo.dwNumberOfProcessors : 1;

  s_history60.Reset();
  s_numSections = 0;
  s_stackDepth = 0;
  s_frameStartTicks = 0;
  s_lastFramePresentTicks = 0;
  s_fpsWindowStartTicks = 0;
  s_fpsWindowFrames = 0;
  s_lastHudDrawMs = 0.0f;

  s_d3dDevice.Reset();
  s_d3dContext.Reset();
  s_overlayTexture.Reset();
  if (device) {
    s_d3dDevice = device;
    device->GetImmediateContext(&s_d3dContext);
  }

  // Attempt to acquire IDXGIAdapter3 for video memory queries
  s_dxgiAdapter3.Reset();
  if (device) {
    ComPtr<IDXGIDevice> dxgiDevice;
    if (SUCCEEDED(
            device->QueryInterface(__uuidof(IDXGIDevice), (void **)&dxgiDevice))) {
      ComPtr<IDXGIAdapter> dxgiAdapter;
      if (SUCCEEDED(dxgiDevice->GetAdapter(&dxgiAdapter))) {
        dxgiAdapter->QueryInterface(__uuidof(IDXGIAdapter3),
                                    (void **)&s_dxgiAdapter3);
      }
    }
  }

  LARGE_INTEGER now;
  QueryPerformanceCounter(&now);
  s_lastCPUCheckTicks = now.QuadPart;

  FILETIME ftCreation, ftExit, ftKernel, ftUser;
  if (GetProcessTimes(GetCurrentProcess(), &ftCreation, &ftExit, &ftKernel,
                      &ftUser)) {
    s_lastProcessTime = FileTimeToULL(ftKernel, ftUser);
  }
  if (GetThreadTimes(GetCurrentThread(), &ftCreation, &ftExit, &ftKernel,
                     &ftUser)) {
    s_lastThreadTime = FileTimeToULL(ftKernel, ftUser);
  }

  Wh_Log(L"PerformanceProfiler: Initialized (Frequency: %lld Hz, Processors: "
         L"%d, VRAM Query Supported: %d)",
         s_qpcFreq.QuadPart, s_numProcessors,
         s_dxgiAdapter3.Get() != nullptr ? 1 : 0);
}

void Profiler::Shutdown() {
  s_overlayCache.ReleaseFonts();
  s_dxgiAdapter3.Reset();
  s_d3dDevice.Reset();
  s_d3dContext.Reset();
  s_overlayTexture.Reset();
  s_history60.Reset();
  Wh_Log(L"PerformanceProfiler: Shutdown complete");
}

void Profiler::SetMode(ProfilerMode mode) {
  ProfilerMode old = g_mode.exchange(mode, std::memory_order_relaxed);
  if (old != mode) {
    if (mode == ProfilerMode::Disabled) {
      s_overlayTexture.Reset();
      s_overlayCache.ReleaseFonts();
    } else {
      s_overlayCache.lastUpdateTicks = 0;
    }
    const wchar_t *statusStr = (mode == ProfilerMode::Disabled) ? L"OFF" : L"ON";
    Wh_Log(L"PerformanceProfiler: Toggled %s", statusStr);
  }
}

void Profiler::CycleMode() {
  static ULONGLONG s_lastCycleTick = 0;
  ULONGLONG now = GetTickCount64();
  if (now - s_lastCycleTick < 250) {
    return;
  }
  s_lastCycleTick = now;

  ProfilerMode current = GetMode();
  ProfilerMode next = (current == ProfilerMode::Disabled) ? ProfilerMode::Overlay : ProfilerMode::Disabled;
  SetMode(next);
}

// ----------------------------------------------------------------------------
// Frame & Section Bracket Implementations
// ----------------------------------------------------------------------------
void Profiler::RecordTickCallImpl() {
  LARGE_INTEGER now;
  QueryPerformanceCounter(&now);
  if (s_lastTickRateWindowTicks == 0) {
    s_lastTickRateWindowTicks = now.QuadPart;
  }
  s_tickCallCountInWindow++;
  LONGLONG elapsed = now.QuadPart - s_lastTickRateWindowTicks;
  if (elapsed >= s_qpcFreq.QuadPart / 2) {
    s_renderStats.tickRate =
        static_cast<float>(s_tickCallCountInWindow) * static_cast<float>(s_qpcFreq.QuadPart) / static_cast<float>(elapsed);
    s_tickCallCountInWindow = 0;
    s_lastTickRateWindowTicks = now.QuadPart;
  }
}

void Profiler::BeginFrameImpl(DWORD frameNumber) {
  LARGE_INTEGER now;
  QueryPerformanceCounter(&now);
  s_frameStartTicks = now.QuadPart;
  s_currentFrameNum = frameNumber;
  s_stackDepth = 0; // Reset stack safety guard
  s_lastHudDrawMs = 0.0f;

  // Update CPU & Memory statistics periodically (~every 250 ms)
  if (s_frameStartTicks - s_lastCPUCheckTicks >=
      static_cast<LONGLONG>(s_qpcFreq.QuadPart * 0.25)) {
    RecordCPU();
    RecordMemory();
    s_lastCPUCheckTicks = s_frameStartTicks;
  }
}

void Profiler::EndFrameImpl() {
  LARGE_INTEGER now;
  QueryPerformanceCounter(&now);
  LONGLONG deltaTicks = now.QuadPart - s_frameStartTicks;
  float totalCpuMs = static_cast<float>(deltaTicks / s_ticksPerMs);
  float pipelineMs = (totalCpuMs > s_lastHudDrawMs) ? (totalCpuMs - s_lastHudDrawMs) : 0.0f;
  s_renderStats.cpuRenderTimeMs = pipelineMs;
  s_gpuStats.frameTimeMs = pipelineMs;

  float budgetMs = (s_renderStats.targetFPS > 0.0f)
                       ? (1000.0f / s_renderStats.targetFPS)
                       : 16.67f;
  if (pipelineMs > budgetMs) {
    s_renderStats.missedFrames++;
  }

  // Detect bottlenecks using smoothed section timings
  SectionTimer *presentTimer = GetOrRegisterSection("Present");
  SectionTimer *transferTimer = GetOrRegisterSection("TransferVideoFrame");
  SectionTimer *tickTimer = GetOrRegisterSection("OnVideoStreamTick");

  float presentMs = presentTimer ? presentTimer->GetAvgMs(s_ticksPerMs) : 0.0f;
  float transferMs = transferTimer ? transferTimer->GetAvgMs(s_ticksPerMs) : 0.0f;
  float decodeMs = tickTimer ? tickTimer->GetAvgMs(s_ticksPerMs) : 0.0f;

  s_gpuStats.decodeLimited = (decodeMs > 5.0f || transferMs > 5.0f);
  s_gpuStats.presentationLimited = (presentMs > budgetMs * 0.65f && presentMs > 8.0f);
  s_gpuStats.saturated = (pipelineMs >= budgetMs && !s_gpuStats.decodeLimited &&
                          !s_gpuStats.presentationLimited);
  s_gpuStats.idle = (!s_gpuStats.decodeLimited && !s_gpuStats.presentationLimited &&
                     !s_gpuStats.saturated);
}

void Profiler::BeginSectionImpl(const char *name) {
  if (s_stackDepth >= 8)
    return;
  SectionTimer *timer = GetOrRegisterSection(name);
  if (!timer)
    return;

  LARGE_INTEGER now;
  QueryPerformanceCounter(&now);
  s_sectionStack[s_stackDepth].timer = timer;
  s_sectionStack[s_stackDepth].startTicks = now.QuadPart;
  s_stackDepth++;
}

void Profiler::EndSectionImpl(const char *name) {
  if (s_stackDepth <= 0)
    return;
  LARGE_INTEGER now;
  QueryPerformanceCounter(&now);

  s_stackDepth--;
  SectionStackItem &item = s_sectionStack[s_stackDepth];
  LONGLONG elapsed = now.QuadPart - item.startTicks;
  if (item.timer) {
    item.timer->RecordTicks(elapsed);
  }
}

// ----------------------------------------------------------------------------
// Recording Helpers
// ----------------------------------------------------------------------------
void Profiler::RecordPresentImpl(HRESULT hr, double durationMs) {
  if (SUCCEEDED(hr)) {
    s_renderStats.successfulPresent++;

    LARGE_INTEGER now;
    QueryPerformanceCounter(&now);
    if (s_fpsWindowStartTicks == 0) {
      s_fpsWindowStartTicks = now.QuadPart;
    }
    s_fpsWindowFrames++;
    LONGLONG windowElapsed = now.QuadPart - s_fpsWindowStartTicks;
    if (windowElapsed >= s_qpcFreq.QuadPart / 2) {
      s_renderStats.actualFPS =
          static_cast<float>(s_fpsWindowFrames) * static_cast<float>(s_qpcFreq.QuadPart) /
          static_cast<float>(windowElapsed);
      s_fpsWindowFrames = 0;
      s_fpsWindowStartTicks = now.QuadPart;
    }

    if (s_lastFramePresentTicks != 0 && now.QuadPart > s_lastFramePresentTicks) {
      LONGLONG deltaTicks = now.QuadPart - s_lastFramePresentTicks;
      float frameIntervalMs = static_cast<float>(deltaTicks / s_ticksPerMs);
      // Ignore long idle/pause gaps (>1.5s) from skewing frame-pacing stats
      if (frameIntervalMs < 1500.0f) {
        s_history60.Record(frameIntervalMs);
      }
    }
    s_lastFramePresentTicks = now.QuadPart;

    s_renderStats.avgFrameTimeMs = s_history60.GetAverage();
    if (s_renderStats.avgFrameTimeMs > 0.0f) {
      s_renderStats.averageFPS = 1000.0f / s_renderStats.avgFrameTimeMs;
      if (s_renderStats.actualFPS <= 0.0f) {
        s_renderStats.actualFPS = s_renderStats.averageFPS;
      }
    } else {
      s_renderStats.averageFPS = 0.0f;
    }
    s_renderStats.worstFrameTimeMs = s_history60.GetMax();
    s_renderStats.bestFrameTimeMs = s_history60.GetMin();
    s_history60.GetSortedPercentiles(0.95f, 0.99f, s_renderStats.p95FrameTimeMs,
                                     s_renderStats.p99FrameTimeMs);
  } else {
    s_renderStats.failedPresent++;
    if (hr == DXGI_ERROR_DEVICE_REMOVED || hr == DXGI_ERROR_DEVICE_RESET) {
      s_deviceHealth.dxgiDeviceLostCount++;
    }
  }
  s_gpuStats.presentLatencyMs = static_cast<float>(durationMs);
}

void Profiler::RecordTransferImpl(HRESULT hr) {
  if (SUCCEEDED(hr)) {
    s_renderStats.successfulTransfer++;
  } else {
    s_renderStats.failedTransfer++;
  }
}

void Profiler::RecordEventImpl(const wchar_t *eventName) {
  if (wcscmp(eventName, L"DeviceLost") == 0) {
    s_deviceHealth.dxgiDeviceLostCount++;
  } else if (wcscmp(eventName, L"DeviceReset") == 0) {
    s_deviceHealth.dxgiResetCount++;
  } else if (wcscmp(eventName, L"Recover") == 0) {
    s_deviceHealth.recoveryCount++;
  } else if (wcscmp(eventName, L"Reload") == 0) {
    s_deviceHealth.reloadCount++;
  } else if (wcscmp(eventName, L"Resize") == 0) {
    s_deviceHealth.resizeCount++;
  } else if (wcscmp(eventName, L"DisplayChange") == 0) {
    s_deviceHealth.displayChangeCount++;
  } else if (wcscmp(eventName, L"MFError") == 0) {
    s_deviceHealth.mfErrorCount++;
  }
}

void Profiler::RecordVideoMetadataImpl(int w, int h, const wchar_t *codecStr,
                                       float fps) {
  s_videoStats.width = w;
  s_videoStats.height = h;
  s_videoStats.fps = fps;
  if (codecStr) {
    wcsncpy(s_videoStats.codec, codecStr,
            sizeof(s_videoStats.codec) / sizeof(wchar_t) - 1);
    s_videoStats.codec[sizeof(s_videoStats.codec) / sizeof(wchar_t) - 1] = L'\0';
  }
}

void Profiler::UpdateWindowsStateImpl(bool fullscreenPaused,
                                      bool batteryPaused, bool sessionPaused,
                                      bool hidden, bool onBattery,
                                      int targetFps, int refreshHz,
                                      int numMonitors, int screenW,
                                      int screenH) {
  s_winState.fullscreenPauseActive = fullscreenPaused;
  s_winState.batteryPauseActive = batteryPaused;
  s_winState.sessionPauseActive = sessionPaused;
  s_winState.wallpaperHidden = hidden;
  s_winState.batteryPct = onBattery ? 0 : -1;
  s_winState.refreshRate = refreshHz > 0 ? refreshHz : 60;
  s_winState.numMonitors = numMonitors > 0 ? numMonitors : 1;
  s_winState.screenWidth = screenW;
  s_winState.screenHeight = screenH;
  s_renderStats.targetFPS =
      static_cast<float>(targetFps > 0 ? targetFps : s_winState.refreshRate);
}

void Profiler::UpdateResourceStatsImpl(int textures, int swapChains,
                                       int mediaEngines, int videoSurfaces,
                                       int liveComObjects) {
  s_resourceStats.textures = textures;
  s_resourceStats.swapChains = swapChains;
  s_resourceStats.mediaEngines = mediaEngines;
  s_resourceStats.videoSurfaces = videoSurfaces;
  s_resourceStats.liveComObjects = liveComObjects;
}

// ----------------------------------------------------------------------------
// Internal System Metrics Collection
// ----------------------------------------------------------------------------
void Profiler::RecordCPU() {
  LARGE_INTEGER now;
  QueryPerformanceCounter(&now);
  double deltaWallSec =
      static_cast<double>(now.QuadPart - s_lastCPUCheckTicks) /
      static_cast<double>(s_qpcFreq.QuadPart);
  if (deltaWallSec <= 0.0)
    return;

  FILETIME ftCreation, ftExit, ftKernel, ftUser;
  if (GetProcessTimes(GetCurrentProcess(), &ftCreation, &ftExit, &ftKernel,
                      &ftUser)) {
    ULONGLONG curProcTime = FileTimeToULL(ftKernel, ftUser);
    ULONGLONG deltaProcTicks = curProcTime - s_lastProcessTime;
    s_lastProcessTime = curProcTime;

    double procSec = static_cast<double>(deltaProcTicks) * 1e-7;
    s_cpuStats.explorerProcessPct =
        static_cast<float>((procSec / deltaWallSec) / s_numProcessors * 100.0);
  }

  if (GetThreadTimes(GetCurrentThread(), &ftCreation, &ftExit, &ftKernel,
                     &ftUser)) {
    ULONGLONG curThreadTime = FileTimeToULL(ftKernel, ftUser);
    ULONGLONG deltaThreadTicks = curThreadTime - s_lastThreadTime;
    s_lastThreadTime = curThreadTime;

    double threadSec = static_cast<double>(deltaThreadTicks) * 1e-7;
    s_cpuStats.wallpaperThreadPct =
        static_cast<float>((threadSec / deltaWallSec) * 100.0);
  }

  s_cpuStats.averagePct = (s_cpuStats.averagePct * 0.9f) +
                          (s_cpuStats.explorerProcessPct * 0.1f);
  if (s_cpuStats.explorerProcessPct > s_cpuStats.peakPct) {
    s_cpuStats.peakPct = s_cpuStats.explorerProcessPct;
  }
}

void Profiler::RecordMemory() {
  PROCESS_MEMORY_COUNTERS pmc = {};
  if (K32GetProcessMemoryInfo(GetCurrentProcess(), &pmc, sizeof(pmc))) {
    UINT64 prevWorkingSet = s_memStats.workingSetBytes;
    s_memStats.workingSetBytes = pmc.WorkingSetSize;
    s_memStats.commitSizeBytes = pmc.PagefileUsage;
    s_memStats.peakWorkingSetBytes = pmc.PeakWorkingSetSize;
    s_memStats.peakCommitBytes = pmc.PeakPagefileUsage;

    if (pmc.WorkingSetSize > prevWorkingSet + 1024 * 1024) {
      s_memStats.continuousGrowthWarning = true;
    } else if (pmc.WorkingSetSize <= prevWorkingSet) {
      s_memStats.continuousGrowthWarning = false;
    }
  }

  if (s_dxgiAdapter3.Get()) {
    DXGI_QUERY_VIDEO_MEMORY_INFO localMem = {};
    if (SUCCEEDED(s_dxgiAdapter3->QueryVideoMemoryInfo(
            0, DXGI_MEMORY_SEGMENT_GROUP_LOCAL, &localMem))) {
      s_gpuStats.dedicatedVRAMBytes = localMem.CurrentUsage;
    }
    DXGI_QUERY_VIDEO_MEMORY_INFO nonLocalMem = {};
    if (SUCCEEDED(s_dxgiAdapter3->QueryVideoMemoryInfo(
            0, DXGI_MEMORY_SEGMENT_GROUP_NON_LOCAL, &nonLocalMem))) {
      s_gpuStats.sharedGPUBytes = nonLocalMem.CurrentUsage;
    }
  }
}

// ----------------------------------------------------------------------------
// Overlay Rendering & Logging
// ----------------------------------------------------------------------------
void Profiler::DrawOverlay(HWND hwnd, ID3D11Texture2D *targetTexture) {
  if (!IsEnabled())
    return;

  LARGE_INTEGER hudStart = {};
  QueryPerformanceCounter(&hudStart);

  if (s_overlayCache.lastUpdateTicks == 0 ||
      (hudStart.QuadPart - s_overlayCache.lastUpdateTicks) >=
          static_cast<LONGLONG>(s_qpcFreq.QuadPart * 0.30)) {
    s_overlayCache.numLines = 0;

    auto AddRow = [&](const wchar_t *text, COLORREF clr,
                      const wchar_t *rightText = L"",
                      COLORREF rightClr = RGB(160, 175, 195),
                      OverlayCache::RowKind kind = OverlayCache::RowKind::Normal) {
      if (s_overlayCache.numLines < 24) {
        auto &row = s_overlayCache.lines[s_overlayCache.numLines++];
        wcsncpy(row.text, text, ARRAYSIZE(row.text) - 1);
        row.text[ARRAYSIZE(row.text) - 1] = L'\0';
        wcsncpy(row.rightText, rightText ? rightText : L"",
                ARRAYSIZE(row.rightText) - 1);
        row.rightText[ARRAYSIZE(row.rightText) - 1] = L'\0';
        row.color = clr;
        row.rightColor = rightClr;
        row.kind = kind;
      }
    };

    const COLORREF clrSection = RGB(115, 195, 255);
    const COLORREF clrText = RGB(224, 230, 240);
    const COLORREF clrMuted = RGB(138, 154, 178);
    const COLORREF clrGood = RGB(90, 235, 130);
    const COLORREF clrWarn = RGB(255, 205, 70);
    const COLORREF clrCrit = RGB(255, 95, 95);

    SectionTimer *presentTimer = GetOrRegisterSection("Present");
    SectionTimer *transferTimer = GetOrRegisterSection("TransferVideoFrame");
    SectionTimer *decodeTimer = GetOrRegisterSection("OnVideoStreamTick");
    SectionTimer *occlusionTimer = GetOrRegisterSection("OcclusionCheck");

    float presentAvg = presentTimer ? presentTimer->GetAvgMs(s_ticksPerMs) : 0.0f;
    float presentMax = presentTimer ? presentTimer->GetMaxMs(s_ticksPerMs) : 0.0f;
    float transferAvg = transferTimer ? transferTimer->GetAvgMs(s_ticksPerMs) : 0.0f;
    float transferMax = transferTimer ? transferTimer->GetMaxMs(s_ticksPerMs) : 0.0f;
    float decodeAvg = decodeTimer ? decodeTimer->GetAvgMs(s_ticksPerMs) : 0.0f;
    float decodeMax = decodeTimer ? decodeTimer->GetMaxMs(s_ticksPerMs) : 0.0f;
    float occAvg = occlusionTimer ? occlusionTimer->GetAvgMs(s_ticksPerMs) : 0.0f;
    float occMax = occlusionTimer ? occlusionTimer->GetMaxMs(s_ticksPerMs) : 0.0f;

    float targetFps = s_renderStats.targetFPS > 0.0f ? s_renderStats.targetFPS : 60.0f;
    float budgetMs = 1000.0f / targetFps;
    float pipelineMs = s_renderStats.cpuRenderTimeMs;
    float budgetRatio = (budgetMs > 0.0f) ? (pipelineMs / budgetMs) : 0.0f;

    // Determine overall status pill
    if (s_winState.sessionPauseActive || s_winState.fullscreenPauseActive ||
        s_winState.batteryPauseActive || s_winState.wallpaperHidden) {
      wcscpy(s_overlayCache.statusBadge, L"\x25CF PAUSED");
      s_overlayCache.statusColor = clrMuted;
    } else if (s_gpuStats.decodeLimited) {
      wcscpy(s_overlayCache.statusBadge, L"\x25CF DECODE BOUND");
      s_overlayCache.statusColor = clrWarn;
    } else if (s_gpuStats.presentationLimited) {
      wcscpy(s_overlayCache.statusBadge, L"\x25CF DWM SYNC");
      s_overlayCache.statusColor = clrWarn;
    } else if (s_gpuStats.saturated) {
      wcscpy(s_overlayCache.statusBadge, L"\x25CF OVER BUDGET");
      s_overlayCache.statusColor = clrCrit;
    } else {
      wcscpy(s_overlayCache.statusBadge, L"\x25CF OPTIMAL");
      s_overlayCache.statusColor = clrGood;
    }

    wchar_t lBuf[128];
    wchar_t rBuf[48];
    wchar_t barBuf[16];

    // Section 1: Playback & Timing
    AddRow(L"PLAYBACK & TIMING", clrSection, L"", clrMuted, OverlayCache::RowKind::Section);

    float vidFps = s_renderStats.actualFPS > 0.0f ? s_renderStats.actualFPS : s_renderStats.averageFPS;
    _snwprintf(lBuf, 127, L"Video FPS    : %5.1f fps", vidFps);
    _snwprintf(rBuf, 47, L"Loop %4.1f / %.0f Hz", s_renderStats.tickRate, targetFps);
    AddRow(lBuf, clrText, rBuf, clrMuted);

    COLORREF ftClr = (s_renderStats.p95FrameTimeMs <= 45.0f) ? clrGood : clrWarn;
    _snwprintf(lBuf, 127, L"Frame Pace   : %5.1f ms avg", s_renderStats.avgFrameTimeMs);
    _snwprintf(rBuf, 47, L"P95 %.1f | P99 %.1f", s_renderStats.p95FrameTimeMs, s_renderStats.p99FrameTimeMs);
    AddRow(lBuf, clrText, rBuf, ftClr);

    FormatBudgetBar(budgetRatio, barBuf, ARRAYSIZE(barBuf));
    COLORREF pipeClr = (budgetRatio <= 0.50f) ? clrGood : ((budgetRatio <= 0.90f) ? clrWarn : clrCrit);
    _snwprintf(lBuf, 127, L"Pipeline     : %5.2f / %.1f ms", pipelineMs, budgetMs);
    _snwprintf(rBuf, 47, L"%s %3.0f%%", barBuf, budgetRatio * 100.0f);
    AddRow(lBuf, clrText, rBuf, pipeClr);

    COLORREF cpuClr = (s_cpuStats.explorerProcessPct <= 2.5f)
                          ? clrGood
                          : ((s_cpuStats.explorerProcessPct <= 5.5f) ? clrWarn : clrCrit);
    _snwprintf(lBuf, 127, L"Explorer CPU : %5.2f %%", s_cpuStats.explorerProcessPct);
    _snwprintf(rBuf, 47, L"Thread %.2f %%", s_cpuStats.wallpaperThreadPct);
    AddRow(lBuf, clrText, rBuf, cpuClr);

    // Section 2: Stage Breakdown
    AddRow(L"PIPELINE STAGES", clrSection, L"AVG  /  PEAK", clrMuted, OverlayCache::RowKind::Section);

    _snwprintf(lBuf, 127, L"Decode       : %5.2f / %5.2f ms", decodeAvg, decodeMax);
    _snwprintf(rBuf, 47, L"Transfer %4.2f / %4.2f", transferAvg, transferMax);
    AddRow(lBuf, clrText, rBuf, clrText);

    _snwprintf(lBuf, 127, L"Present      : %5.2f / %5.2f ms", presentAvg, presentMax);
    _snwprintf(rBuf, 47, L"Occl %4.2f / %4.2f", occAvg, occMax);
    AddRow(lBuf, clrText, rBuf, clrText);

    // Section 3: Memory & System
    AddRow(L"MEMORY & SYSTEM", clrSection, L"", clrMuted, OverlayCache::RowKind::Section);

    UINT64 dedMB = s_gpuStats.dedicatedVRAMBytes / (1024 * 1024);
    UINT64 shMB = s_gpuStats.sharedGPUBytes / (1024 * 1024);
    _snwprintf(lBuf, 127, L"GPU VRAM     : %llu MB Ded", dedMB);
    _snwprintf(rBuf, 47, L"%llu MB Shared", shMB);
    AddRow(lBuf, clrText, rBuf, clrMuted);

    UINT64 wsMB = s_memStats.workingSetBytes / (1024 * 1024);
    UINT64 commitMB = s_memStats.commitSizeBytes / (1024 * 1024);
    COLORREF memClr = (wsMB <= 180) ? clrGood : ((wsMB <= 320) ? clrWarn : clrCrit);
    _snwprintf(lBuf, 127, L"Explorer RAM : %llu MB WS", wsMB);
    _snwprintf(rBuf, 47, L"%llu MB Commit", commitMB);
    AddRow(lBuf, clrText, rBuf, memClr);

    _snwprintf(lBuf, 127, L"Source       : %dx%d", s_videoStats.width, s_videoStats.height);
    _snwprintf(rBuf, 47, L"%s | %d Disp @ %dHz",
               s_videoStats.codec, s_winState.numMonitors, s_winState.refreshRate);
    AddRow(lBuf, clrText, rBuf, clrMuted);

    const wchar_t *stateStr = L"Active";
    if (s_winState.sessionPauseActive)
      stateStr = L"Paused (Lock)";
    else if (s_winState.fullscreenPauseActive)
      stateStr = L"Paused (Occluded)";
    else if (s_winState.batteryPauseActive)
      stateStr = L"Paused (Battery)";
    UINT32 totalErr = s_deviceHealth.mfErrorCount + s_deviceHealth.dxgiDeviceLostCount;
    COLORREF healthClr = (totalErr == 0 && s_renderStats.missedFrames == 0) ? clrGood : clrWarn;
    _snwprintf(lBuf, 127, L"Health       : %s (%s)", stateStr,
               s_winState.batteryPct < 0 ? L"AC" : L"Battery");
    _snwprintf(rBuf, 47, L"Late:%llu Rec:%u Err:%u",
               s_renderStats.missedFrames, s_deviceHealth.recoveryCount, totalErr);
    AddRow(lBuf, clrText, rBuf, healthClr);

    AddRow(L"Ctrl+Alt+G Pick  \x2022  \x2190/\x2192 Cycle  \x2022  H Hide  \x2022  D HUD",
           clrMuted, L"", clrMuted, OverlayCache::RowKind::Spacer);

    s_overlayCache.lastUpdateTicks = hudStart.QuadPart;
  }

  HDC hdc = nullptr;
  ComPtr<IDXGISurface1> dxgiSurface;
  bool usingDxgiSurface = false;
  bool usingOffscreenOverlayTexture = false;
  UINT texW = 1920;
  UINT texH = 1080;

  if (targetTexture) {
    D3D11_TEXTURE2D_DESC tDesc = {};
    targetTexture->GetDesc(&tDesc);
    texW = tDesc.Width;
    texH = tDesc.Height;
  }

  if (targetTexture &&
      SUCCEEDED(targetTexture->QueryInterface(__uuidof(IDXGISurface1),
                                              (void **)&dxgiSurface))) {
    if (SUCCEEDED(dxgiSurface->GetDC(FALSE, &hdc))) {
      usingDxgiSurface = true;
    }
  }

  if (!hdc && targetTexture) {
    if (!s_d3dDevice.Get()) {
      targetTexture->GetDevice(&s_d3dDevice);
      if (s_d3dDevice.Get()) {
        s_d3dDevice->GetImmediateContext(&s_d3dContext);
      }
    }
    if (s_d3dDevice.Get() && s_d3dContext.Get()) {
      D3D11_TEXTURE2D_DESC desc = {};
      targetTexture->GetDesc(&desc);

      D3D11_TEXTURE2D_DESC curDesc = {};
      if (s_overlayTexture.Get()) {
        s_overlayTexture->GetDesc(&curDesc);
      }
      if (!s_overlayTexture.Get() || curDesc.Width != desc.Width ||
          curDesc.Height != desc.Height) {
        s_overlayTexture.Reset();
        D3D11_TEXTURE2D_DESC overDesc = desc;
        overDesc.MipLevels = 1;
        overDesc.ArraySize = 1;
        overDesc.BindFlags = D3D11_BIND_RENDER_TARGET | D3D11_BIND_SHADER_RESOURCE;
        overDesc.MiscFlags = D3D11_RESOURCE_MISC_GDI_COMPATIBLE;
        overDesc.Usage = D3D11_USAGE_DEFAULT;
        s_d3dDevice->CreateTexture2D(&overDesc, nullptr, &s_overlayTexture);
      }

      if (s_overlayTexture.Get()) {
        s_d3dContext->CopyResource(s_overlayTexture.Get(), targetTexture);
        if (SUCCEEDED(s_overlayTexture->QueryInterface(__uuidof(IDXGISurface1),
                                                       (void **)&dxgiSurface))) {
          if (SUCCEEDED(dxgiSurface->GetDC(FALSE, &hdc))) {
            usingDxgiSurface = true;
            usingOffscreenOverlayTexture = true;
          }
        }
      }
    }
  }

  if (!hdc && hwnd) {
    hdc = GetDC(hwnd);
  }

  if (hdc) {
    if (!s_overlayCache.hFontRegular) {
      s_overlayCache.hFontRegular = CreateFontW(
          14, 0, 0, 0, FW_NORMAL, FALSE, FALSE, FALSE, DEFAULT_CHARSET,
          OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS, CLEARTYPE_QUALITY,
          FIXED_PITCH | FF_MODERN, L"Consolas");
    }
    if (!s_overlayCache.hFontBold) {
      s_overlayCache.hFontBold = CreateFontW(
          14, 0, 0, 0, FW_BOLD, FALSE, FALSE, FALSE, DEFAULT_CHARSET,
          OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS, CLEARTYPE_QUALITY,
          FIXED_PITCH | FF_MODERN, L"Consolas");
    }

    int cardW = 510;
    if (texW > 64 && static_cast<int>(texW) - 32 < cardW) {
      cardW = static_cast<int>(texW) - 32;
    }
    int cardX = 16;
    if (s_winState.numMonitors > 1) {
      int vx = GetSystemMetrics(SM_XVIRTUALSCREEN);
      int candidateX = -vx + 16;
      if (candidateX >= 16 && candidateX + cardW + 16 <= static_cast<int>(texW)) {
        cardX = candidateX;
      }
    }
    int cardY = 16;
    if (s_winState.numMonitors > 1) {
      int vy = GetSystemMetrics(SM_YVIRTUALSCREEN);
      int candidateY = -vy + 16;
      if (candidateY >= 16 && candidateY + 340 <= static_cast<int>(texH)) {
        cardY = candidateY;
      }
    }

    const int padX = 14;
    const int headerH = 30;
    const int rowH = 18;
    const int sectionPadTop = 6;
    int contentH = headerH + 8;
    for (int i = 0; i < s_overlayCache.numLines; ++i) {
      if (s_overlayCache.lines[i].kind == OverlayCache::RowKind::Section) {
        contentH += sectionPadTop + rowH + 3;
      } else if (s_overlayCache.lines[i].kind == OverlayCache::RowKind::Spacer) {
        contentH += 8 + rowH;
      } else {
        contentH += rowH;
      }
    }
    int cardH = contentH + 10;

    RECT cardRect = {cardX, cardY, cardX + cardW, cardY + cardH};
    HBRUSH bgBrush = CreateSolidBrush(RGB(14, 17, 24));
    FillRect(hdc, &cardRect, bgBrush);
    DeleteObject(bgBrush);

    RECT headerRect = {cardX + 1, cardY + 1, cardX + cardW - 1, cardY + headerH};
    HBRUSH hdrBrush = CreateSolidBrush(RGB(22, 30, 44));
    FillRect(hdc, &headerRect, hdrBrush);
    DeleteObject(hdrBrush);

    RECT accentRect = {cardX + 1, cardY + 1, cardX + cardW - 1, cardY + 3};
    HBRUSH accentBrush = CreateSolidBrush(RGB(72, 175, 255));
    FillRect(hdc, &accentRect, accentBrush);
    DeleteObject(accentBrush);

    HBRUSH borderBrush = CreateSolidBrush(RGB(56, 78, 108));
    FrameRect(hdc, &cardRect, borderBrush);
    DeleteObject(borderBrush);

    HPEN divPen = CreatePen(PS_SOLID, 1, RGB(42, 54, 72));
    HGDIOBJ oldPen = SelectObject(hdc, divPen);
    HFONT hOldFont = (HFONT)SelectObject(hdc, s_overlayCache.hFontBold);
    SetBkMode(hdc, TRANSPARENT);

    // Header title & status pill
    RECT titleRc = {cardX + padX, cardY + 4, cardX + cardW - padX, cardY + headerH};
    SetTextColor(hdc, RGB(235, 242, 255));
    DrawTextW(hdc, L"LIVE WALLPAPER PROFILER", -1, &titleRc,
              DT_LEFT | DT_VCENTER | DT_SINGLELINE | DT_NOCLIP | DT_NOPREFIX);
    SetTextColor(hdc, s_overlayCache.statusColor);
    DrawTextW(hdc, s_overlayCache.statusBadge, -1, &titleRc,
              DT_RIGHT | DT_VCENTER | DT_SINGLELINE | DT_NOCLIP | DT_NOPREFIX);

    int y = cardY + headerH + 8;
    for (int i = 0; i < s_overlayCache.numLines; ++i) {
      const auto &row = s_overlayCache.lines[i];
      if (row.kind == OverlayCache::RowKind::Section) {
        y += sectionPadTop;
        MoveToEx(hdc, cardX + padX, y - 2, nullptr);
        LineTo(hdc, cardX + cardW - padX, y - 2);
        SelectObject(hdc, s_overlayCache.hFontBold);
      } else if (row.kind == OverlayCache::RowKind::Spacer) {
        y += 8;
        MoveToEx(hdc, cardX + padX, y - 3, nullptr);
        LineTo(hdc, cardX + cardW - padX, y - 3);
        SelectObject(hdc, s_overlayCache.hFontRegular);
      } else {
        SelectObject(hdc, s_overlayCache.hFontRegular);
      }

      RECT rcRow = {cardX + padX, y, cardX + cardW - padX, y + rowH};
      SetTextColor(hdc, row.color);
      DrawTextW(hdc, row.text, -1, &rcRow,
                DT_LEFT | DT_VCENTER | DT_SINGLELINE | DT_NOCLIP | DT_NOPREFIX);
      if (row.rightText[0] != L'\0') {
        SetTextColor(hdc, row.rightColor);
        DrawTextW(hdc, row.rightText, -1, &rcRow,
                  DT_RIGHT | DT_VCENTER | DT_SINGLELINE | DT_NOCLIP | DT_NOPREFIX);
      }
      y += rowH + (row.kind == OverlayCache::RowKind::Section ? 3 : 0);
    }

    SelectObject(hdc, hOldFont);
    SelectObject(hdc, oldPen);
    DeleteObject(divPen);

    if (usingDxgiSurface && dxgiSurface.Get()) {
      dxgiSurface->ReleaseDC(nullptr);
    } else if (hwnd) {
      ReleaseDC(hwnd, hdc);
    }

    if (usingOffscreenOverlayTexture && s_overlayTexture.Get() && s_d3dContext.Get() && targetTexture) {
      s_d3dContext->CopyResource(targetTexture, s_overlayTexture.Get());
    }
  }

  LARGE_INTEGER hudEnd = {};
  QueryPerformanceCounter(&hudEnd);
  if (s_ticksPerMs > 0.0) {
    s_lastHudDrawMs = static_cast<float>((hudEnd.QuadPart - hudStart.QuadPart) / s_ticksPerMs);
  }
}
// ============================================================================
// Main Translation Unit (LiveVideoWallpaper.cpp)
// ============================================================================

#ifndef WS_EX_NOREDIRECTIONBITMAP
#define WS_EX_NOREDIRECTIONBITMAP 0x00200000L
#endif

#ifndef DWMWA_EXTENDED_FRAME_BOUNDS
#define DWMWA_EXTENDED_FRAME_BOUNDS 9
#endif
#ifndef DWMWA_CLOAKED
#define DWMWA_CLOAKED 14
#endif

#ifndef MOD_NOREPEAT
#define MOD_NOREPEAT 0x4000
#endif



// ---------------------------------------------------------------------------
// Window / message constants
// ---------------------------------------------------------------------------

HWND g_wallpaperWnd = nullptr;
HWND g_ipcWnd = nullptr;
HANDLE g_shutdownEvent = nullptr;
const UINT_PTR kRenderTimerId = 1;
const UINT_PTR kZOrderTimerId = 2;
const UINT_PTR kOcclusionTimerId = 3;
const UINT_PTR kSourceRetryTimerId = 4;
const UINT_PTR kAutoCycleTimerId = 6;
UINT_PTR g_watchdogTimerId = 0;
const UINT kWatchdogIntervalMs = 2000;
const int kHotkeyId = 1;
const int kVisibilityHotkeyId = 2;
const int kProfilerHotkeyId = 3;
const int kNextWallpaperHotkeyId = 4;
const int kPrevWallpaperHotkeyId = 5;
const wchar_t kWindowClassName[] = L"VideoWallpaperEngine_WorkerWindow";
const wchar_t kIpcWindowClassName[] = L"VideoWallpaperEngine_IPC";
const wchar_t kContextMenuMarker[] = L"wh_live_wallpaper_set";
const wchar_t kContextMenuVerbName[] = L"LiveVideoWallpaper";
const UINT kMsgReloadSource = WM_APP + 1;
const UINT kMsgMediaEngineEvent = WM_APP + 2;
const UINT kMsgUpdateSettings = WM_APP + 3;
constexpr ULONG_PTR kCopyDataSetWallpaperMagic = 0x574C5750u; // 'WLWP'

// ---------------------------------------------------------------------------
// Settings
// ---------------------------------------------------------------------------

enum class BatteryMode { Pause, DropFps, Normal };

// g_videoPath is written from Wh_ModSettingsChanged (called on whatever
// thread Windhawk invokes it from) and read from the wallpaper thread
// (ResolveVideoSource) -- both sides go through g_pathLock rather than
// touching the std::wstring directly, since a bare reassignment racing a
// concurrent read is undefined behavior, not just "usually fine".
//
// fitStretch/batteryMode are read every frame/tick on the wallpaper
// thread, so they're plain atomics instead of being behind the same lock
// -- correct without adding any lock contention to the render path.
CRITICAL_SECTION g_pathLock;
std::wstring g_videoPath;
std::vector<std::wstring> g_playlistPaths;
std::atomic<int> g_fitMode{0}; // 0 = fill/stretch, 1 = cover/zoom, 2 = fit/letterbox
std::atomic<bool> g_cloneDisplays{false};
std::atomic<BatteryMode> g_batteryMode{BatteryMode::Pause};
std::atomic<int> g_targetFps{60};
std::atomic<bool> g_audioMuted{true};
std::atomic<int> g_audioVolume{100};
std::atomic<int> g_occlusionIntervalMs{250};
std::atomic<bool> g_filePickerHotkey{true};
std::atomic<bool> g_cycleHotkey{true};
std::atomic<bool> g_autoCycleWallpapers{false};
std::atomic<int> g_autoCycleTimingSec{0}; // 0 = after current video ends, >0 = interval seconds
std::atomic<bool> g_autoCycleShuffle{false};
std::atomic<bool> g_visibilityHotkey{true};
std::atomic<bool> g_profilerHotkey{false};
std::atomic<bool> g_contextMenuEnabled{false};
std::atomic<bool> g_ownsDesktop{false};

std::wstring ReadStoredPath(PCWSTR name);

std::vector<std::wstring> DeserializePlaylist(const std::wstring &raw) {
  std::vector<std::wstring> result;
  size_t start = 0;
  while (start < raw.size()) {
    size_t sep = raw.find(L'|', start);
    if (sep == std::wstring::npos)
      sep = raw.size();
    if (sep > start) {
      result.push_back(raw.substr(start, sep - start));
    }
    start = sep + 1;
  }
  return result;
}

void SaveStoredPlaylist(const std::vector<std::wstring> &paths) {
  int prevCount = Wh_GetIntValue(L"LastPickedPlaylistCount", 0);
  int newCount = static_cast<int>(paths.size());
  Wh_SetIntValue(L"LastPickedPlaylistCount", newCount);
  for (int i = 0; i < newCount; ++i) {
    wchar_t key[48];
    swprintf_s(key, L"LastPickedPlaylistItem%d", i);
    Wh_SetStringValue(key, paths[i].c_str());
  }
  for (int i = newCount; i < prevCount; ++i) {
    wchar_t key[48];
    swprintf_s(key, L"LastPickedPlaylistItem%d", i);
    Wh_DeleteValue(key);
  }
  Wh_DeleteValue(L"LastPickedPlaylist");
}

std::vector<std::wstring> LoadStoredPlaylist() {
  int count = Wh_GetIntValue(L"LastPickedPlaylistCount", 0);
  if (count > 0) {
    std::vector<std::wstring> result;
    result.reserve(static_cast<size_t>(count));
    for (int i = 0; i < count; ++i) {
      wchar_t key[48];
      swprintf_s(key, L"LastPickedPlaylistItem%d", i);
      std::wstring item = ReadStoredPath(key);
      if (!item.empty()) {
        result.push_back(std::move(item));
      }
    }
    return result;
  }
  return DeserializePlaylist(ReadStoredPath(L"LastPickedPlaylist"));
}

std::wstring GetVideoPathSetting() {
  EnterCriticalSection(&g_pathLock);
  std::wstring copy = g_videoPath;
  LeaveCriticalSection(&g_pathLock);
  return copy;
}

std::vector<std::wstring> GetPlaylistSetting() {
  EnterCriticalSection(&g_pathLock);
  std::vector<std::wstring> copy = g_playlistPaths;
  LeaveCriticalSection(&g_pathLock);
  return copy;
}

// Reads all settings and applies them. Returns the *previous* videoPath
// so Wh_ModSettingsChanged can tell whether the source actually changed,
// as opposed to just fitMode/batteryMode -- only a real source change
// needs to interrupt playback with a reload.
static std::wstring s_lastWindhawkSettingVideoPath;
static bool s_lastSettingLoaded = false;

std::wstring ReadStoredPath(PCWSTR name) {
  std::wstring storedPath(32768, L'\0');
  if (Wh_GetStringValue(name, storedPath.data(), storedPath.size()) == 0)
    return L"";
  return storedPath.c_str();
}

std::wstring LoadSettings() {
  PCWSTR videoPathSettingRaw = Wh_GetStringSetting(L"source.videoPath");
  std::wstring settingPath = videoPathSettingRaw ? videoPathSettingRaw : L"";
  if (videoPathSettingRaw)
    Wh_FreeStringSetting(videoPathSettingRaw);
  if (settingPath.empty()) {
    PCWSTR legacyPathRaw = Wh_GetStringSetting(L"videoPath");
    if (legacyPathRaw && *legacyPathRaw != L'\0') {
      settingPath = legacyPathRaw;
    }
    if (legacyPathRaw)
      Wh_FreeStringSetting(legacyPathRaw);
  }

  EnterCriticalSection(&g_pathLock);
  std::wstring oldPath = g_videoPath;
  if (!s_lastSettingLoaded) {
    s_lastWindhawkSettingVideoPath = ReadStoredPath(L"LastSettingVideoPath");
    s_lastSettingLoaded = true;
  }

  // Check if the user explicitly changed the videoPath setting text inside the Windhawk UI
  if (settingPath != s_lastWindhawkSettingVideoPath) {
    s_lastWindhawkSettingVideoPath = settingPath;
    Wh_SetStringValue(L"LastSettingVideoPath", settingPath.c_str());
    g_videoPath = settingPath;
    g_playlistPaths.clear();
    Wh_SetStringValue(L"LastPickedVideoPath", settingPath.c_str());
    SaveStoredPlaylist({});
  }

  // Restore the last picker choice if the settings path is empty on startup.
  if (g_videoPath.empty()) {
    g_videoPath = ReadStoredPath(L"LastPickedVideoPath");
  }
  if (g_playlistPaths.empty() && settingPath.empty()) {
    g_playlistPaths = LoadStoredPlaylist();
  }

  PCWSTR fitModeStr = Wh_GetStringSetting(L"display.fitMode");
  if (fitModeStr) {
    if (wcscmp(fitModeStr, L"cover") == 0) {
      g_fitMode = 1;
    } else if (wcscmp(fitModeStr, L"fit") == 0) {
      g_fitMode = 2;
    } else {
      g_fitMode = 0;
    }
    Wh_FreeStringSetting(fitModeStr);
  } else {
    g_fitMode = 0;
  }

  PCWSTR displayLayoutStr = Wh_GetStringSetting(L"display.displayLayout");
  g_cloneDisplays = displayLayoutStr && wcscmp(displayLayoutStr, L"clone") == 0;
  if (displayLayoutStr)
    Wh_FreeStringSetting(displayLayoutStr);

  PCWSTR batteryModeStr = Wh_GetStringSetting(L"performance.batteryMode");
  BatteryMode newBatteryMode = BatteryMode::Pause;
  if (batteryModeStr) {
    if (wcscmp(batteryModeStr, L"drop") == 0) {
      newBatteryMode = BatteryMode::DropFps;
    } else if (wcscmp(batteryModeStr, L"normal") == 0) {
      newBatteryMode = BatteryMode::Normal;
    }
    Wh_FreeStringSetting(batteryModeStr);
  }
  g_batteryMode = newBatteryMode;

  PCWSTR targetFpsStr = Wh_GetStringSetting(L"performance.targetFps");
  int newTargetFps = 60;
  if (targetFpsStr) {
    if (wcscmp(targetFpsStr, L"monitor") == 0) {
      newTargetFps = 0;
    } else {
      newTargetFps = _wtoi(targetFpsStr);
      if (newTargetFps <= 0) newTargetFps = 60;
    }
    Wh_FreeStringSetting(targetFpsStr);
  }
  g_targetFps = newTargetFps;

  int audioMutedInt = Wh_GetIntSetting(L"audio.audioMuted");
  g_audioMuted = (audioMutedInt != 0);

  PCWSTR audioVolumeStr = Wh_GetStringSetting(L"audio.audioVolume");
  int newVolume = 100;
  if (audioVolumeStr) {
    newVolume = _wtoi(audioVolumeStr);
    if (newVolume < 0) newVolume = 0;
    if (newVolume > 100) newVolume = 100;
    Wh_FreeStringSetting(audioVolumeStr);
  }
  g_audioVolume = newVolume;

  PCWSTR occlusionIntervalStr = Wh_GetStringSetting(L"performance.occlusionInterval");
  int newOcclusionMs = 250;
  if (occlusionIntervalStr) {
    if (wcscmp(occlusionIntervalStr, L"fast") == 0) {
      newOcclusionMs = 100;
    } else if (wcscmp(occlusionIntervalStr, L"relaxed") == 0) {
      newOcclusionMs = 500;
    } else {
      newOcclusionMs = 250;
    }
    Wh_FreeStringSetting(occlusionIntervalStr);
  }
  g_occlusionIntervalMs = newOcclusionMs;
  g_filePickerHotkey = Wh_GetIntSetting(L"controls.filePickerHotkey") != 0;
  g_cycleHotkey = Wh_GetIntSetting(L"controls.cycleHotkey") != 0;
  g_autoCycleWallpapers = Wh_GetIntSetting(L"cycling.autoCycleWallpapers") != 0;

  PCWSTR autoCycleTimingStr = Wh_GetStringSetting(L"cycling.autoCycleTiming");
  int newAutoCycleSec = 0;
  if (autoCycleTimingStr) {
    if (wcscmp(autoCycleTimingStr, L"after_video") != 0) {
      int parsed = _wtoi(autoCycleTimingStr);
      if (parsed > 0)
        newAutoCycleSec = parsed;
    }
    Wh_FreeStringSetting(autoCycleTimingStr);
  }
  g_autoCycleTimingSec = newAutoCycleSec;

  PCWSTR autoCycleOrderStr = Wh_GetStringSetting(L"cycling.autoCycleOrder");
  g_autoCycleShuffle =
      autoCycleOrderStr && wcscmp(autoCycleOrderStr, L"shuffle") == 0;
  if (autoCycleOrderStr)
    Wh_FreeStringSetting(autoCycleOrderStr);

  g_visibilityHotkey = Wh_GetIntSetting(L"controls.visibilityHotkey") != 0;
  g_profilerHotkey = Wh_GetIntSetting(L"controls.profilerHotkey") != 0;
  g_contextMenuEnabled = Wh_GetIntSetting(L"controls.contextMenuEnabled") != 0;

  LeaveCriticalSection(&g_pathLock);
  return oldPath;
}

// ---------------------------------------------------------------------------
// Window / message constants
// ---------------------------------------------------------------------------

// Undocumented Progman message that triggers creation of the
// behind-desktop WorkerW window on classic shell builds.
constexpr UINT WM_SPAWN_WORKER = 0x052C;

bool g_topLevelMode = false;
bool g_wtsRegistered = false;
int g_sourceRetryAttempts = 0;
std::atomic<int> g_mfErrorRecoveryCount{0};
std::atomic<int> g_consecutiveSourceFailures{0};
bool g_wallpaperHidden = false;
bool g_isOnBattery = false;

bool ResolveVideoSource(std::wstring &outPath);
bool ShouldAutoCycleOnEnd();
void UpdateAutoCycleState();
bool TryAdvanceAfterSourceFailure();

UINT ComputeBackoffDelayMs(int attempt) {
  static constexpr UINT kDelays[] = {1000, 2000, 3000, 5000, 10000, 15000, 30000, 60000};
  if (attempt <= 1)
    return kDelays[0];
  size_t idx = static_cast<size_t>(attempt - 1);
  if (idx >= ARRAYSIZE(kDelays))
    idx = ARRAYSIZE(kDelays) - 1;
  return kDelays[idx];
}

// ---------------------------------------------------------------------------
// Media Foundation notify callback
// ---------------------------------------------------------------------------
//
// EventNotify is invoked on an internal Media Foundation work-queue thread,
// NOT the wallpaper thread. It must not touch the engine, D3D objects, or
// window state directly -- everything is forwarded via PostMessage and
// handled back on the wallpaper thread's own message loop, same as
// kMsgReloadSource already does.

class MediaEngineNotify : public IMFMediaEngineNotify {
public:
  explicit MediaEngineNotify(HWND targetWnd) : refCount(1), wnd(targetWnd) {}
  virtual ~MediaEngineNotify() = default;

  STDMETHODIMP QueryInterface(REFIID riid, void **ppv) override {
    if (!ppv)
      return E_POINTER;
    if (riid == IID_IUnknown || riid == __uuidof(IMFMediaEngineNotify)) {
      *ppv = static_cast<IMFMediaEngineNotify *>(this);
      AddRef();
      return S_OK;
    }
    *ppv = nullptr;
    return E_NOINTERFACE;
  }
  STDMETHODIMP_(ULONG) AddRef() override {
    return InterlockedIncrement(&refCount);
  }
  STDMETHODIMP_(ULONG) Release() override {
    ULONG c = InterlockedDecrement(&refCount);
    if (c == 0)
      delete this;
    return c;
  }

  STDMETHODIMP EventNotify(DWORD event, DWORD_PTR param1,
                           DWORD param2) override {
    PostMessageW(wnd, kMsgMediaEngineEvent, (WPARAM)event, (LPARAM)param1);
    return S_OK;
  }

private:
  volatile LONG refCount;
  HWND wnd;
};

// ---------------------------------------------------------------------------
// Video player: D3D11 device, DXGI swap chain bound to the wallpaper HWND,
// and the Media Foundation media engine that decodes into it.
// ---------------------------------------------------------------------------

struct MonitorRects {
  std::vector<RECT>* rects;
  POINT origin;
  int width;
  int height;

  static BOOL CALLBACK Collect(HMONITOR, HDC, LPRECT monitor, LPARAM param) {
    auto* data = reinterpret_cast<MonitorRects*>(param);
    RECT rect = {monitor->left - data->origin.x,
                 monitor->top - data->origin.y,
                 monitor->right - data->origin.x,
                 monitor->bottom - data->origin.y};
    rect.left = (std::max)(0L, rect.left);
    rect.top = (std::max)(0L, rect.top);
    rect.right = (std::min)(static_cast<LONG>(data->width), rect.right);
    rect.bottom = (std::min)(static_cast<LONG>(data->height), rect.bottom);
    if (rect.right > rect.left && rect.bottom > rect.top)
      data->rects->push_back(rect);
    return TRUE;
  }
};

struct VideoPlayer {
  ComPtr<ID3D11Device> d3dDevice;
  ComPtr<ID3D11DeviceContext> d3dContext;
  ComPtr<IDXGISwapChain1> swapChain;
  ComPtr<IMFDXGIDeviceManager> dxgiManager;
  ComPtr<IMFMediaEngine> engine;
  MediaEngineNotify *notify = nullptr; // ref-owned by `engine` after creation
  UINT resetToken = 0;

  // TransferVideoFrame's target -- deliberately NOT the swap chain's own
  // back buffer. Flip-model (DXGI_SWAP_EFFECT_FLIP_DISCARD) back buffers
  // have presentation-timing constraints that Media Foundation's internal
  // video processor isn't necessarily written to respect; writing into an
  // ordinary offscreen render target and then CopyResource-ing that into
  // the actual back buffer each frame is the documented-safe pattern.
  ComPtr<ID3D11Texture2D> renderTarget;
  ComPtr<ID3D11RenderTargetView> renderTargetRTV;
  ComPtr<ID3D11RenderTargetView> tempRTV;
  ID3D11Texture2D* tempRTVTex = nullptr;

  void ResetRTVs() {
    renderTargetRTV.Reset();
    tempRTV.Reset();
    tempRTVTex = nullptr;
  }

  enum class TransferMode { Unknown, DirectBackBuffer, OffscreenFallback };
  TransferMode transferMode = TransferMode::Unknown;

  bool loaded = false;
  bool canPlay = false;
  bool wantsPlay =
      false; // true once caller asked to play, even if CANPLAY hasn't fired yet
  bool needsInitialFrame = false; // true right after load until frame 0 is presented
  bool pausedForFullscreen = false;
  bool pausedForBattery = false;
  bool pausedForSession = false;
  bool pausedForLock = false;
  bool pausedForRemote = false;
  DWORD loadStartTickMs = 0;
  DWORD lastLoadRetryTickMs = 0;
  DWORD canPlayTickMs = 0;
  int loadTimeoutRetryCount = 0;

  DWORD cachedVideoW = 0;
  DWORD cachedVideoH = 0;
  RECT cachedDestRect = {0, 0, 0, 0};
  bool destRectValid = false;

  int width = 0;
  int height = 0;
  std::vector<RECT> displayRects;
  bool displayRectsHaveGaps = true;

  void RefreshDisplayRects() {
    displayRects.clear();
    if (!boundHwnd || !g_cloneDisplays.load()) {
      displayRects.push_back({0, 0, width, height});
      displayRectsHaveGaps = false;
      return;
    }

    POINT origin = {0, 0};
    ClientToScreen(boundHwnd, &origin);
    MonitorRects data{&displayRects, origin, width, height};
    EnumDisplayMonitors(nullptr, nullptr, MonitorRects::Collect,
                        reinterpret_cast<LPARAM>(&data));
    if (displayRects.empty())
      displayRects.push_back({0, 0, width, height});

    LONGLONG monitorArea = 0;
    for (const RECT& rect : displayRects) {
      monitorArea += static_cast<LONGLONG>(rect.right - rect.left) *
                     static_cast<LONGLONG>(rect.bottom - rect.top);
    }
    LONGLONG surfaceArea = static_cast<LONGLONG>(width) * height;
    displayRectsHaveGaps = monitorArea < surfaceArea;
  }

  bool InitD3DAndSwapChain(HWND hwnd, int w, int h) {
    boundHwnd = hwnd;
    width = w;
    height = h;
    RefreshDisplayRects();

    // VIDEO_SUPPORT: required for the device to be usable for hardware
    // video decode/processing at all -- without it, Media Foundation
    // may still accept the device but hit driver-level trouble doing
    // real decode work against it, matching what we're seeing.
    UINT deviceFlags =
        D3D11_CREATE_DEVICE_BGRA_SUPPORT | D3D11_CREATE_DEVICE_VIDEO_SUPPORT;
    D3D_FEATURE_LEVEL featureLevel;
    HRESULT hr = D3D11CreateDevice(nullptr, D3D_DRIVER_TYPE_HARDWARE, nullptr,
                                   deviceFlags, nullptr, 0, D3D11_SDK_VERSION,
                                   &d3dDevice, &featureLevel, &d3dContext);
    if (FAILED(hr)) {
      Wh_Log(L"VideoPlayer::InitD3DAndSwapChain: D3D11CreateDevice (VIDEO_SUPPORT) failed, hr=0x%08lX; retrying without VIDEO_SUPPORT",
             (unsigned long)hr);
      hr = D3D11CreateDevice(nullptr, D3D_DRIVER_TYPE_HARDWARE, nullptr,
                             D3D11_CREATE_DEVICE_BGRA_SUPPORT, nullptr, 0,
                             D3D11_SDK_VERSION, &d3dDevice, &featureLevel,
                             &d3dContext);
    }
    if (FAILED(hr)) {
      Wh_Log(L"VideoPlayer::InitD3DAndSwapChain: D3D11CreateDevice failed, "
             L"hr=0x%08lX",
             (unsigned long)hr);
      return false;
    }

    // Enable multithread protection -- required when sharing the device
    // with Media Foundation's internal decoder/video-processor threads.
    // Without this, concurrent access causes an immediate GPU fault
    // (DXGI_ERROR_DEVICE_REMOVED) the moment real decode work begins.
    {
      ComPtr<ID3D10Multithread> multithread;
      hr = d3dDevice->QueryInterface(__uuidof(ID3D10Multithread),
                                     (void **)&multithread);
      if (SUCCEEDED(hr)) {
        multithread->SetMultithreadProtected(TRUE);
      }
    }

    ComPtr<IDXGIDevice> dxgiDevice;
    hr = d3dDevice->QueryInterface(__uuidof(IDXGIDevice), (void **)&dxgiDevice);
    if (FAILED(hr))
      return false;

    ComPtr<IDXGIAdapter> dxgiAdapter;
    hr = dxgiDevice->GetAdapter(&dxgiAdapter);
    if (FAILED(hr))
      return false;

    ComPtr<IDXGIFactory2> dxgiFactory;
    hr = dxgiAdapter->GetParent(__uuidof(IDXGIFactory2), (void **)&dxgiFactory);
    if (FAILED(hr))
      return false;

    DXGI_SWAP_CHAIN_DESC1 scDesc = {};
    scDesc.Width = w;
    scDesc.Height = h;
    scDesc.Format = DXGI_FORMAT_B8G8R8A8_UNORM;
    scDesc.SampleDesc.Count = 1;
    scDesc.BufferUsage = DXGI_USAGE_RENDER_TARGET_OUTPUT;
    scDesc.BufferCount = 2;
    scDesc.SwapEffect = DXGI_SWAP_EFFECT_FLIP_DISCARD;

    hr = dxgiFactory->CreateSwapChainForHwnd(d3dDevice.Get(), hwnd, &scDesc,
                                             nullptr, nullptr, &swapChain);
    if (FAILED(hr)) {
      Wh_Log(L"VideoPlayer::InitD3DAndSwapChain: CreateSwapChainForHwnd "
             L"failed, hr=0x%08lX",
             (unsigned long)hr);
      return false;
    }

    hr = MFCreateDXGIDeviceManager(&resetToken, &dxgiManager);
    if (FAILED(hr)) {
      Wh_Log(L"VideoPlayer::InitD3DAndSwapChain: MFCreateDXGIDeviceManager "
             L"failed, hr=0x%08lX",
             (unsigned long)hr);
      return false;
    }
    hr = dxgiManager->ResetDevice(d3dDevice.Get(), resetToken);
    if (FAILED(hr)) {
      Wh_Log(
          L"VideoPlayer::InitD3DAndSwapChain: ResetDevice failed, hr=0x%08lX",
          (unsigned long)hr);
      return false;
    }

    if (transferMode == TransferMode::OffscreenFallback) {
      if (!CreateRenderTarget(w, h))
        return false;
    }

    Profiler::Initialize(d3dDevice.Get(), swapChain.Get());
    return true;
  }

  // (Re)creates the offscreen texture TransferVideoFrame writes into.
  // Must be called any time width/height changes (initial creation and
  // Resize()).
  bool CreateRenderTarget(int w, int h) {
    renderTarget.Reset();
    ResetRTVs();

    D3D11_TEXTURE2D_DESC desc = {};
    desc.Width = w;
    desc.Height = h;
    desc.MipLevels = 1;
    desc.ArraySize = 1;
    desc.Format = DXGI_FORMAT_B8G8R8A8_UNORM;
    desc.SampleDesc.Count = 1;
    desc.Usage = D3D11_USAGE_DEFAULT;
    desc.BindFlags = D3D11_BIND_RENDER_TARGET;
    desc.MiscFlags = Profiler::IsEnabled() ? D3D11_RESOURCE_MISC_GDI_COMPATIBLE : 0;

    HRESULT hr = d3dDevice->CreateTexture2D(&desc, nullptr, &renderTarget);
    if (FAILED(hr)) {
      Wh_Log(L"VideoPlayer::CreateRenderTarget: CreateTexture2D failed, "
             L"hr=0x%08lX",
             (unsigned long)hr);
      return false;
    }
    return true;
  }

  void ClearTexture(ID3D11Texture2D* tex) {
    if (!tex || !d3dDevice.Get() || !d3dContext.Get()) return;
    ComPtr<ID3D11RenderTargetView>* rtvPtr = nullptr;
    if (tex == renderTarget.Get()) {
      rtvPtr = std::addressof(renderTargetRTV);
    } else {
      if (tempRTVTex != tex) {
        tempRTV.Reset();
        tempRTVTex = tex;
      }
      rtvPtr = std::addressof(tempRTV);
    }
    if (!rtvPtr->Get()) {
      HRESULT hr = d3dDevice->CreateRenderTargetView(tex, nullptr, &(*rtvPtr));
      if (FAILED(hr)) return;
    }
    static const float kBlack[4] = {0.0f, 0.0f, 0.0f, 1.0f};
    d3dContext->ClearRenderTargetView(rtvPtr->Get(), kBlack);
  }

  bool InitMediaEngine(HWND notifyTargetWnd) {
    ComPtr<IMFAttributes> attrs;
    HRESULT hr = MFCreateAttributes(&attrs, 3);
    if (FAILED(hr))
      return false;

    notify = new MediaEngineNotify(notifyTargetWnd);
    hr = attrs->SetUnknown(MF_MEDIA_ENGINE_CALLBACK, (IUnknown *)notify);
    if (FAILED(hr))
      return false;

    hr = attrs->SetUnknown(MF_MEDIA_ENGINE_DXGI_MANAGER, dxgiManager.Get());
    if (FAILED(hr))
      return false;

    // TransferVideoFrame's D3D11 path expects this to match the swap
    // chain's back buffer format (B8G8R8A8_UNORM above).
    hr = attrs->SetUINT32(MF_MEDIA_ENGINE_VIDEO_OUTPUT_FORMAT,
                          DXGI_FORMAT_B8G8R8A8_UNORM);
    if (FAILED(hr))
      return false;

    ComPtr<IMFMediaEngineClassFactory> factory;
    hr = CoCreateInstance(CLSID_MFMediaEngineClassFactory, nullptr,
                          CLSCTX_INPROC_SERVER, IID_PPV_ARGS(&factory));
    if (FAILED(hr)) {
      Wh_Log(L"VideoPlayer::InitMediaEngine: "
             L"CoCreateInstance(MFMediaEngineClassFactory) "
             L"failed, hr=0x%08lX",
             (unsigned long)hr);
      return false;
    }

    hr = factory->CreateInstance(0, attrs.Get(), &engine);
    if (FAILED(hr)) {
      Wh_Log(L"VideoPlayer::InitMediaEngine: CreateInstance failed, hr=0x%08lX",
             (unsigned long)hr);
      return false;
    }

    engine->SetLoop(ShouldAutoCycleOnEnd() ? FALSE : TRUE);
    engine->SetMuted(g_audioMuted.load() ? TRUE : FALSE);
    engine->SetVolume(static_cast<double>(g_audioVolume.load()) / 100.0);

    return true;
  }

  // file:// URL builder. UrlCreateFromPathW (shlwapi, already linked) is
  // the real RFC3986-aware Win32 API for this -- it correctly escapes
  // '#', '%', '&', '+', non-ASCII characters, etc, which a hand-rolled
  // escaper handling only backslashes and spaces would mangle.
  static std::wstring BuildFileUrl(const std::wstring &path) {
    // INTERNET_MAX_URL_LENGTH (2048 + 36) without pulling in wininet.h.
    constexpr DWORD kMaxUrlLength = 2084;
    wchar_t urlBuf[kMaxUrlLength] = {};
    DWORD urlLen = ARRAYSIZE(urlBuf);
    HRESULT hr = UrlCreateFromPathW(path.c_str(), urlBuf, &urlLen, 0);
    if (SUCCEEDED(hr)) {
      return std::wstring(urlBuf);
    }

    Wh_Log(L"VideoPlayer::BuildFileUrl: UrlCreateFromPathW failed for %s, "
           L"hr=0x%08lX, falling back to minimal escaper",
           path.c_str(), (unsigned long)hr);
    std::wstring result;
    result.reserve(path.size() + 16);
    result += L"file:///";
    for (wchar_t c : path) {
      if (c == L'\\') {
        result += L'/';
      } else if (c == L' ') {
        result += L"%20";
      } else {
        result += c;
      }
    }
    return result;
  }

  bool Load(const std::wstring &path) {
    Profiler::BeginSection("VideoLoading");
    struct LoadGuard {
      ~LoadGuard() { Profiler::EndSection("VideoLoading"); }
    } loadGuard;

    if (deviceLost || !engine.Get() || !d3dDevice.Get()) {
      if (!Recover())
        return false;
    }
    if (!engine.Get())
      return false;

    engine->SetLoop(ShouldAutoCycleOnEnd() ? FALSE : TRUE);
    loaded = false;
    canPlay = false;
    needsInitialFrame = true;

    std::wstring url = BuildFileUrl(path);
    BSTR bstrUrl = SysAllocString(url.c_str());
    if (!bstrUrl)
      return false;

    HRESULT hr = engine->SetSource(bstrUrl);
    SysFreeString(bstrUrl);

    if (FAILED(hr)) {
      Wh_Log(L"VideoPlayer::Load: SetSource failed for %s, hr=0x%08lX",
             path.c_str(), (unsigned long)hr);
      return false;
    }

    loaded = true;
    wantsPlay = true;
    destRectValid = false;
    loadStartTickMs = GetTickCount();
    canPlayTickMs = 0;
    Wh_Log(L"VideoPlayer::Load: source set to %s", path.c_str());
    return true;
  }

  // Called on the occlusion timer (every 250ms) regardless of readiness.
  // A load that never becomes playable and never raises
  // MF_MEDIA_ENGINE_EVENT_ERROR either used to just sit there silently
  // forever. Retry transient startup and decoder failures without a hard
  // stop; after the first few attempts, slow down to avoid repeatedly
  // rebuilding the media engine for an unsupported or unavailable file.
  void CheckLoadTimeout() {
    if (canPlay || deviceLost)
      return;
    if (loadStartTickMs == 0)
      return;
    if (GetTickCount() - loadStartTickMs <= 12000)
      return;

    DWORD now = GetTickCount();
    UINT delayMs = ComputeBackoffDelayMs(loadTimeoutRetryCount + 1);
    if (loadTimeoutRetryCount >= 2 && lastLoadRetryTickMs != 0 &&
        now - lastLoadRetryTickMs < delayMs) {
      return;
    }

    loadTimeoutRetryCount++;
    lastLoadRetryTickMs = now;
    // Zero this out so the next attempt starts a fresh 12s readiness window.
    loadStartTickMs = 0;
    Profiler::RecordEvent(L"LoadTimeout");
    Wh_Log(L"VideoPlayer: video did not become playable within 12s of Load() "
           L"(attempt %d) -- reloading",
           loadTimeoutRetryCount);
    if (loadTimeoutRetryCount >= 2 && TryAdvanceAfterSourceFailure()) {
      loadTimeoutRetryCount = 0;
      lastLoadRetryTickMs = 0;
      return;
    }
    if (boundHwnd) {
      OnDeviceLost();
    }
  }

  // Called when MF_MEDIA_ENGINE_EVENT_CANPLAY (or similar readiness event)
  // arrives via kMsgMediaEngineEvent, back on the wallpaper thread.
  bool IsEffectivePaused() const {
    return pausedForFullscreen || pausedForBattery || pausedForSession ||
           g_wallpaperHidden;
  }

  bool ShouldPauseNow() const {
    // The first frame may be rendered while paused for battery/fullscreen,
    // but a hidden wallpaper should not decode or play audio at all.
    return IsEffectivePaused() && (!needsInitialFrame || g_wallpaperHidden);
  }

  static int GetMonitorRefreshRateHz() {
    static int s_cachedHz = 60;
    static DWORD s_lastQueryTick = 0;
    DWORD now = GetTickCount();
    if (s_lastQueryTick != 0 && now - s_lastQueryTick < 2000) {
      return s_cachedHz;
    }
    s_lastQueryTick = now;
    HDC hdc = GetDC(nullptr);
    int vrefresh = 60;
    if (hdc) {
      vrefresh = GetDeviceCaps(hdc, VREFRESH);
      ReleaseDC(nullptr, hdc);
    }
    if (vrefresh <= 0)
      vrefresh = 60;
    s_cachedHz = vrefresh;
    return vrefresh;
  }

  static UINT GetMonitorRefreshIntervalMs() {
    int target = g_targetFps.load();
    if (target > 0) {
      return (std::max)(1u, 1000u / static_cast<UINT>(target));
    }
    return (std::max)(1u, 1000u / static_cast<UINT>(GetMonitorRefreshRateHz()));
  }

  void UpdatePlaybackState() {
    Wh_Log(L"VideoPlayer::UpdatePlaybackState: engine=%d canPlay=%d IsEffectivePaused=%d (fullscreen=%d, battery=%d, session=%d) wantsPlay=%d needsInitial=%d",
           engine.Get() != nullptr, canPlay ? 1 : 0, IsEffectivePaused() ? 1 : 0,
           pausedForFullscreen ? 1 : 0, pausedForBattery ? 1 : 0, pausedForSession ? 1 : 0, wantsPlay ? 1 : 0, needsInitialFrame ? 1 : 0);
    if (!engine.Get() || !canPlay) {
      if (boundHwnd)
        KillTimer(boundHwnd, kRenderTimerId);
      return;
    }
    if (engine.Get()) {
      engine->SetMuted(g_audioMuted.load() ? TRUE : FALSE);
      engine->SetVolume(static_cast<double>(g_audioVolume.load()) / 100.0);
    }
    if (ShouldPauseNow()) {
      engine->Pause();
      if (boundHwnd)
        KillTimer(boundHwnd, kRenderTimerId);
    } else if (wantsPlay) {
      engine->Play();
      if (boundHwnd) {
        UINT interval =
            (g_isOnBattery && g_batteryMode.load() == BatteryMode::DropFps)
                ? 66
                : GetMonitorRefreshIntervalMs();
        SetTimer(boundHwnd, kRenderTimerId, interval, nullptr);
      }
    }
  }

  void OnCanPlay() {
    canPlay = true;
    loadTimeoutRetryCount = 0;
    lastLoadRetryTickMs = 0;
    g_mfErrorRecoveryCount.store(0, std::memory_order_relaxed);
    g_consecutiveSourceFailures.store(0, std::memory_order_relaxed);
    g_sourceRetryAttempts = 0;
    if (canPlayTickMs == 0) {
      canPlayTickMs = GetTickCount();
    }
    DWORD videoW = 0, videoH = 0;
    if (SUCCEEDED(engine->GetNativeVideoSize(&videoW, &videoH)) && videoW > 0 && videoH > 0) {
      cachedVideoW = videoW;
      cachedVideoH = videoH;
      destRectValid = false;
      Profiler::RecordVideoMetadata((int)videoW, (int)videoH,
                                    L"Media Foundation", 0.0f);
    }
    if (engine.Get()) {
      engine->SetMuted(g_audioMuted.load() ? TRUE : FALSE);
      engine->SetVolume(static_cast<double>(g_audioVolume.load()) / 100.0);
    }
    Wh_Log(L"VideoPlayer::OnCanPlay: canPlay=true, wantsPlay=%d, "
           L"pausedForFullscreen=%d, pausedForBattery=%d",
           wantsPlay ? 1 : 0, pausedForFullscreen ? 1 : 0,
           pausedForBattery ? 1 : 0);
    UpdatePlaybackState();
  }

  void SetPausedForFullscreen(bool paused) {
    if (paused == pausedForFullscreen)
      return;
    pausedForFullscreen = paused;
    if (paused) {
      Wh_Log(L"VideoPlayer::SetPausedForFullscreen: pausing (fullscreen app "
             L"took focus)");
    } else {
      Wh_Log(L"VideoPlayer::SetPausedForFullscreen: unpausing");
    }
    UpdatePlaybackState();
  }

  void SetPausedForBattery(bool paused) {
    if (paused == pausedForBattery)
      return;
    pausedForBattery = paused;
    if (paused) {
      Wh_Log(L"VideoPlayer::SetPausedForBattery: pausing (running on battery)");
    } else {
      Wh_Log(L"VideoPlayer::SetPausedForBattery: unpausing");
    }
    UpdatePlaybackState();
  }

  void UpdateSessionPauseFlag() {
    bool paused = pausedForLock || pausedForRemote;
    if (paused == pausedForSession)
      return;
    pausedForSession = paused;
    if (paused) {
      Wh_Log(L"VideoPlayer::SetPausedForSession: pausing (session locked or RDP)");
    } else {
      Wh_Log(L"VideoPlayer::SetPausedForSession: unpausing");
    }
    UpdatePlaybackState();
  }

  void SetPausedForLock(bool paused) {
    if (paused == pausedForLock)
      return;
    pausedForLock = paused;
    UpdateSessionPauseFlag();
  }

  void SetPausedForRemote(bool paused) {
    if (paused == pausedForRemote)
      return;
    pausedForRemote = paused;
    UpdateSessionPauseFlag();
  }

  void OnSystemResume() {
    Wh_Log(L"VideoPlayer::OnSystemResume: system resumed or display changed");
    if (d3dDevice.Get() && FAILED(d3dDevice->GetDeviceRemovedReason())) {
      OnDeviceLost();
      return;
    }
    if (engine.Get()) {
      if (wantsPlay && !IsEffectivePaused()) {
        engine->Play();
      }
    }
  }

  void Resize(int w, int h) {
    if (!swapChain.Get() || (w == width && h == height))
      return;
    width = w;
    height = h;
    RefreshDisplayRects();
    destRectValid = false;
    ResetRTVs();
    HRESULT hr =
        swapChain->ResizeBuffers(0, w, h, DXGI_FORMAT_B8G8R8A8_UNORM, 0);
    if (FAILED(hr)) {
      Wh_Log(L"VideoPlayer::Resize: ResizeBuffers failed, hr=0x%08lX",
             (unsigned long)hr);
      if (hr == DXGI_ERROR_DEVICE_REMOVED || hr == DXGI_ERROR_DEVICE_RESET) {
        OnDeviceLost();
      }
      return;
    }
    if (transferMode == TransferMode::OffscreenFallback || renderTarget.Get()) {
      CreateRenderTarget(w, h);
    }
    Profiler::RecordEvent(L"Resize");
  }

  void ComputeDestRect(RECT &dest, int fitMode) {
    Profiler::BeginSection("ComputeDestRect");
    struct DestGuard {
      ~DestGuard() { Profiler::EndSection("ComputeDestRect"); }
    } destGuard;
    if (fitMode != 2 || !engine.Get()) {
      dest = {0, 0, width, height};
      if (engine.Get() && (cachedVideoW == 0 || cachedVideoH == 0)) {
        DWORD videoW = 0, videoH = 0;
        if (SUCCEEDED(engine->GetNativeVideoSize(&videoW, &videoH)) && videoW > 0 && videoH > 0) {
          cachedVideoW = videoW;
          cachedVideoH = videoH;
        }
      }
      return;
    }
    if (destRectValid && cachedDestRect.right > 0) {
      dest = cachedDestRect;
      return;
    }

    DWORD videoW = cachedVideoW, videoH = cachedVideoH;
    if (videoW == 0 || videoH == 0) {
      if (FAILED(engine->GetNativeVideoSize(&videoW, &videoH)) || videoW == 0 || videoH == 0) {
        dest = {0, 0, width, height};
        return;
      }
      cachedVideoW = videoW;
      cachedVideoH = videoH;
    }
    float scaleX = (float)width / videoW;
    float scaleY = (float)height / videoH;
    float scale = (scaleX < scaleY) ? scaleX : scaleY;
    int drawW = (int)(videoW * scale);
    int drawH = (int)(videoH * scale);
    dest.left = (width - drawW) / 2;
    dest.top = (height - drawH) / 2;
    dest.right = dest.left + drawW;
    dest.bottom = dest.top + drawH;
    cachedDestRect = dest;
    destRectValid = true;
  }

  // Called on the render timer. Returns true if a frame was presented.
  bool deviceLost = false;
  HWND boundHwnd = nullptr;

  // Full teardown-and-rebuild of the D3D device, swap chain, DXGI device
  // manager, and media engine. Needed after DXGI_ERROR_DEVICE_REMOVED/
  // RESET, since none of those objects are usable again once the
  // underlying device is gone -- there's no partial-repair path, the
  // whole chain has to be recreated from scratch.
  bool Recover() {
    Profiler::RecordEvent(L"Recover");
    if (!boundHwnd && g_wallpaperWnd) {
      boundHwnd = g_wallpaperWnd;
    }
    if (!boundHwnd)
      return false;
    Wh_Log(L"VideoPlayer::Recover: rebuilding D3D device/swap chain/media engine after device loss or cold-start failure");

    HWND hwnd = boundHwnd;
    int w = width > 0 ? width : GetSystemMetrics(SM_CXVIRTUALSCREEN);
    int h = height > 0 ? height : GetSystemMetrics(SM_CYVIRTUALSCREEN);
    Shutdown();

    if (!InitD3DAndSwapChain(hwnd, w, h) || !InitMediaEngine(hwnd)) {
      Wh_Log(L"VideoPlayer::Recover: rebuild failed, wallpaper will retry on next source reload");
      if (hwnd && IsWindowVisible(hwnd)) {
        ShowWindow(hwnd, SW_HIDE);
      }
      return false;
    }

    deviceLost = false;
    Wh_Log(L"VideoPlayer::Recover: rebuild succeeded");
    return true;
  }

  // Logs *why* the device was lost (driver crash/timeout/hang recovery,
  // out of memory, etc) -- this is the single most useful piece of
  // diagnostic info for a TDR-style GPU hang, so always try to capture it
  // the moment device loss is first detected.
  void LogDeviceRemovedReason() {
    if (!d3dDevice.Get())
      return;
    HRESULT reason = d3dDevice->GetDeviceRemovedReason();
    Wh_Log(L"VideoPlayer: D3D device lost, reason=0x%08lX",
           (unsigned long)reason);
  }

  // Called the moment device loss is first detected, from any of the
  // three Tick() call sites below. Stops the media engine immediately
  // (it has no idea its D3D device is dead and will otherwise keep
  // internally retrying decode and firing MF_MEDIA_ENGINE_EVENT_ERROR
  // repeatedly, as seen in the log, until something tells it to stop).
  // Full rebuild happens later, in Recover(), triggered by the next
  // Load() call -- not here, since a Load() may never come.
  void OnDeviceLost() {
    Profiler::RecordEvent(L"DeviceLost");
    if (deviceLost)
      return; // already handled
    deviceLost = true;
    LogDeviceRemovedReason();
    if (engine.Get()) {
      engine->Shutdown();
    }
    // Trigger recovery: kMsgReloadSource → ReloadWallpaperSource() →
    // Load() → Recover() rebuilds the entire D3D/MF stack.
    if (boundHwnd) {
      PostMessageW(boundHwnd, kMsgReloadSource, 0, 0);
    }
  }

  // Diagnostic-only counters/state for Tick() -- see the logging added
  // inside Tick() itself below.
  UINT tickCallCount = 0;
  UINT tickSuccessCount = 0;
  DWORD lastTickLogMs = 0;

  // Frame-rate throttle and stall-detection timestamps.
  // These are member variables (not function-local statics) so that
  // Shutdown() can reset them, preventing stale timestamps from the
  // previous device lifetime from triggering false stall-recovery
  // reloads after Recover() rebuilds the pipeline.
  DWORD lastDropFpsTick = 0;
  DWORD lastSuccessTickMs = 0;

  bool Tick(int fitMode, bool isOnBattery) {
    tickCallCount++;
    if (Profiler::IsEnabled()) {
      Profiler::RecordTickCall();
      int refreshHz = GetMonitorRefreshRateHz();
      int effTargetFps =
          (isOnBattery && g_batteryMode.load(std::memory_order_relaxed) == BatteryMode::DropFps)
              ? 15
              : (g_targetFps.load(std::memory_order_relaxed) > 0
                     ? g_targetFps.load(std::memory_order_relaxed)
                     : refreshHz);
      int monCount = GetSystemMetrics(SM_CMONITORS);
      if (monCount <= 0)
        monCount = 1;
      Profiler::UpdateWindowsState(pausedForFullscreen, pausedForBattery,
                                   pausedForSession, g_wallpaperHidden,
                                   isOnBattery, effTargetFps, refreshHz,
                                   monCount, width, height);
    }

    if (deviceLost || !engine.Get() || !canPlay || ShouldPauseNow() ||
        !swapChain.Get() || (transferMode == TransferMode::OffscreenFallback && !renderTarget.Get())) {
// Throttled diagnostic: if we're perpetually blocked on one of
// these gate conditions (most likely canPlay never becoming
// true), say so periodically instead of being silent forever.
#ifdef DEBUG
      DWORD now = GetTickCount();
      if (now - lastTickLogMs > 3000) {
        lastTickLogMs = now;
        Wh_Log(L"VideoPlayer::Tick: gated -- deviceLost=%d hasEngine=%d "
               L"canPlay=%d IsEffectivePaused=%d hasSwapChain=%d "
               L"hasRenderTarget=%d transferMode=%d",
               deviceLost ? 1 : 0, engine.Get() != nullptr, canPlay ? 1 : 0,
               IsEffectivePaused() ? 1 : 0, swapChain.Get() != nullptr,
               renderTarget.Get() != nullptr, (int)transferMode);
      }
#endif
      return false;
    }

    if (g_batteryMode.load() == BatteryMode::DropFps && isOnBattery) {
      DWORD now = GetTickCount();
      if (now - lastDropFpsTick < 66 && lastDropFpsTick != 0) {
        return false;
      }
      lastDropFpsTick = now;
    }

    LONGLONG pts = 0;
    Profiler::BeginSection("OnVideoStreamTick");
    HRESULT hr = engine->OnVideoStreamTick(&pts);
    Profiler::EndSection("OnVideoStreamTick");
    DWORD now = GetTickCount();
    if (hr != S_OK) {
#ifdef DEBUG
      if (now - lastTickLogMs > 3000) {
        lastTickLogMs = now;
        Wh_Log(L"VideoPlayer::Tick: OnVideoStreamTick not ready, hr=0x%08lX, "
               L"tickCalls=%u tickSuccesses=%u currentTime=%.3fs",
               (unsigned long)hr, tickCallCount, tickSuccessCount,
               engine->GetCurrentTime());
      }
#endif
      // If stalled while active and unpaused (>4s after last frame or >12s right
      // after boot/CANPLAY for 4K decoder warmup before frame 0 presents), recover:
      if (canPlay && wantsPlay && !IsEffectivePaused()) {
        if ((lastSuccessTickMs != 0 && (now - lastSuccessTickMs > 4000)) ||
            (lastSuccessTickMs == 0 && canPlayTickMs != 0 && (now - canPlayTickMs > 12000))) {
          Wh_Log(L"VideoPlayer::Tick: stalled after sleep/lock/boot (without "
                 L"ready frame), triggering recovery");
          lastSuccessTickMs = now;
          canPlayTickMs = now;
          OnDeviceLost();
        }
      }
      return false;
    }
    lastSuccessTickMs = now;

    tickSuccessCount++;

    Profiler::BeginFrame(tickSuccessCount);
    struct FrameGuard {
      ~FrameGuard() { Profiler::EndFrame(); }
    } frameGuard;

    RECT spanDest;
    ComputeDestRect(spanDest, fitMode);

    bool clone = g_cloneDisplays.load() && displayRects.size() > 1;

    ComPtr<ID3D11Texture2D> backBuffer;
    hr = swapChain->GetBuffer(0, __uuidof(ID3D11Texture2D),
                              (void **)&backBuffer);
    if (FAILED(hr)) {
      if (hr == DXGI_ERROR_DEVICE_REMOVED || hr == DXGI_ERROR_DEVICE_RESET) {
        OnDeviceLost();
      }
      return false;
    }

    // Fit leaves letterbox borders; clone can also leave gaps between monitors.
    // Clear those areas before drawing the current frame.
    if (fitMode == 2 || (clone && displayRectsHaveGaps)) {
      ClearTexture(backBuffer.Get());
      if (renderTarget.Get()) {
        ClearTexture(renderTarget.Get());
      }
    }

    if ((fitMode == 1 || (clone && fitMode == 2)) && engine.Get() &&
        (cachedVideoW == 0 || cachedVideoH == 0)) {
      DWORD videoW = 0, videoH = 0;
      if (SUCCEEDED(engine->GetNativeVideoSize(&videoW, &videoH)) && videoW > 0 && videoH > 0) {
        cachedVideoW = videoW;
        cachedVideoH = videoH;
      }
    }

    static const MFARGB kBorderColor = {0, 0, 0, 0xFF};
    auto transferDisplays = [&](ID3D11Texture2D* target) -> HRESULT {
      size_t count = clone ? displayRects.size() : 1;
      for (size_t i = 0; i < count; ++i) {
        RECT area = clone ? displayRects[i] : RECT{0, 0, width, height};
        RECT dest = clone ? area : spanDest;
        int areaW = area.right - area.left;
        int areaH = area.bottom - area.top;
        MFVideoNormalizedRect src = {0.0f, 0.0f, 1.0f, 1.0f};
        bool cropped = false;
        if (cachedVideoW > 0 && cachedVideoH > 0 && areaW > 0 && areaH > 0) {
          float videoAspect = static_cast<float>(cachedVideoW) / cachedVideoH;
          float areaAspect = static_cast<float>(areaW) / areaH;
          if (fitMode == 1) {
            if (videoAspect > areaAspect) {
              float cropW = areaAspect / videoAspect;
              src.left = (1.0f - cropW) / 2.0f;
              src.right = src.left + cropW;
              cropped = true;
            } else if (videoAspect < areaAspect) {
              float cropH = videoAspect / areaAspect;
              src.top = (1.0f - cropH) / 2.0f;
              src.bottom = src.top + cropH;
              cropped = true;
            }
          } else if (clone && fitMode == 2) {
            float scale = (std::min)(static_cast<float>(areaW) / cachedVideoW,
                                     static_cast<float>(areaH) / cachedVideoH);
            int drawW = static_cast<int>(cachedVideoW * scale);
            int drawH = static_cast<int>(cachedVideoH * scale);
            dest.left = area.left + (areaW - drawW) / 2;
            dest.top = area.top + (areaH - drawH) / 2;
            dest.right = dest.left + drawW;
            dest.bottom = dest.top + drawH;
          }
        }
        HRESULT result = engine->TransferVideoFrame(target, cropped ? &src : nullptr,
                                                    &dest, &kBorderColor);
        if (FAILED(result))
          return result;
      }
      return S_OK;
    };

    const bool profilerOn = Profiler::IsEnabled();
    static LARGE_INTEGER s_qpcFreq = {};
    if (profilerOn && s_qpcFreq.QuadPart == 0) {
      QueryPerformanceFrequency(&s_qpcFreq);
    }

    LARGE_INTEGER tStart = {}, tEnd = {};
    if (profilerOn) {
      Profiler::BeginSection("TransferVideoFrame");
    }
    bool usedDirectBackBuffer = false;
    if (transferMode == TransferMode::DirectBackBuffer || transferMode == TransferMode::Unknown) {
      hr = transferDisplays(backBuffer.Get());
      if (SUCCEEDED(hr)) {
        if (transferMode == TransferMode::Unknown) {
          Wh_Log(L"VideoPlayer::Tick: direct TransferVideoFrame to backBuffer succeeded; locking in DirectBackBuffer mode");
        }
        transferMode = TransferMode::DirectBackBuffer;
        usedDirectBackBuffer = true;
      } else if (transferMode == TransferMode::Unknown) {
        Wh_Log(L"VideoPlayer::Tick: direct TransferVideoFrame to backBuffer failed (hr=0x%08lX); switching to offscreen fallback mode and lazy-creating renderTarget", (unsigned long)hr);
        transferMode = TransferMode::OffscreenFallback;
      }
    }
    if (transferMode == TransferMode::OffscreenFallback) {
      if (!renderTarget.Get()) {
        CreateRenderTarget(width, height);
        ClearTexture(renderTarget.Get());
      }
      if (renderTarget.Get()) {
        hr = transferDisplays(renderTarget.Get());
        usedDirectBackBuffer = false;
      } else {
        hr = E_FAIL;
      }
    }
    if (profilerOn) {
      Profiler::EndSection("TransferVideoFrame");
      Profiler::RecordTransfer(hr);
    }
    if (FAILED(hr)) {
#ifdef DEBUG
      if (now - lastTickLogMs > 3000) {
        lastTickLogMs = now;
        Wh_Log(L"VideoPlayer::Tick: TransferVideoFrame failed, hr=0x%08lX",
               (unsigned long)hr);
      }
#endif
      if (hr == DXGI_ERROR_DEVICE_REMOVED || hr == DXGI_ERROR_DEVICE_RESET) {
        OnDeviceLost();
      }
      return false;
    }

    if (profilerOn) {
      if (cachedVideoW > 0 && cachedVideoH > 0) {
        const wchar_t *pathMode =
            (transferMode == TransferMode::DirectBackBuffer)
                ? L"Direct DX11"
                : ((transferMode == TransferMode::OffscreenFallback)
                       ? L"Offscreen"
                       : L"DX11");
        Profiler::RecordVideoMetadata((int)cachedVideoW, (int)cachedVideoH,
                                      pathMode, 0.0f);
      }
      int activeTextures = (renderTarget.Get() ? 1 : 0) + (backBuffer.Get() ? 1 : 0);
      int activeSwapChains = swapChain.Get() ? 1 : 0;
      int activeMediaEngines = engine.Get() ? 1 : 0;
      int activeSurfaces = 0; // Media Foundation internals are not observable here.
      int activeComObjects = (d3dDevice.Get() ? 1 : 0) + (d3dContext.Get() ? 1 : 0) + (swapChain.Get() ? 1 : 0) +
                             (dxgiManager.Get() ? 1 : 0) + (engine.Get() ? 1 : 0) + (renderTarget.Get() ? 1 : 0) +
                             (backBuffer.Get() ? 1 : 0);
      Profiler::UpdateResourceStats(activeTextures, activeSwapChains, activeMediaEngines, activeSurfaces, activeComObjects);

      ID3D11Texture2D *overlayTarget = usedDirectBackBuffer ? backBuffer.Get() : renderTarget.Get();
      Profiler::DrawOverlay(boundHwnd, overlayTarget);
    }

    if (!usedDirectBackBuffer && renderTarget.Get()) {
      Profiler::BeginSection("CopyResource");
      d3dContext->CopyResource(backBuffer.Get(), renderTarget.Get());
      Profiler::EndSection("CopyResource");
    }

    if (profilerOn) {
      QueryPerformanceCounter(&tStart);
      Profiler::BeginSection("Present");
    }
    hr = swapChain->Present(1, 0);
    if (profilerOn) {
      Profiler::EndSection("Present");
      QueryPerformanceCounter(&tEnd);
      double presentMs = (s_qpcFreq.QuadPart > 0)
                             ? (static_cast<double>(tEnd.QuadPart - tStart.QuadPart) * 1000.0 /
                                static_cast<double>(s_qpcFreq.QuadPart))
                             : 0.0;
      Profiler::RecordPresent(hr, presentMs);
    }

    if (SUCCEEDED(hr) && !g_wallpaperHidden && boundHwnd &&
        !IsWindowVisible(boundHwnd)) {
      ShowWindow(boundHwnd, SW_SHOWNOACTIVATE);
      SetWindowPos(boundHwnd, HWND_BOTTOM, 0, 0, 0, 0,
                   SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE | SWP_SHOWWINDOW);
    }
    if (SUCCEEDED(hr) && needsInitialFrame) {
      needsInitialFrame = false;
      Wh_Log(L"VideoPlayer: initial frame presented successfully");
      UpdatePlaybackState();
    }

    if (FAILED(hr) &&
        (hr == DXGI_ERROR_DEVICE_REMOVED || hr == DXGI_ERROR_DEVICE_RESET)) {
      OnDeviceLost();
      return false;
    }
    return true;
  }

  void Shutdown() {
    Profiler::Shutdown();
    if (engine.Get()) {
      engine->Shutdown();
    }
    engine.Reset();
    notify = nullptr;
    ResetRTVs();
    swapChain.Reset();
    renderTarget.Reset();
    dxgiManager.Reset();
    d3dContext.Reset();
    d3dDevice.Reset();
    loaded = false;
    canPlay = false;
    wantsPlay = false;
    pausedForFullscreen = false;
    pausedForBattery = false;
    pausedForSession = false;
    pausedForLock = false;
    pausedForRemote = false;
    loadStartTickMs = 0;
    canPlayTickMs = 0;
    transferMode = TransferMode::Unknown;
    deviceLost = false;
    boundHwnd = nullptr;
    // Reset frame-timing state so stale timestamps from the previous
    // device lifetime don't trigger false stall-recovery reloads.
    tickCallCount = 0;
    tickSuccessCount = 0;
    lastTickLogMs = 0;
    lastDropFpsTick = 0;
    lastSuccessTickMs = 0;
  }
};

[[clang::no_destroy]] std::optional<VideoPlayer> g_player;

// ---------------------------------------------------------------------------
// Window finding (unchanged from the working GIF build)
// ---------------------------------------------------------------------------

struct ClassicWorkerSearch {
  HWND progman;
  DWORD currentPid;
  HWND workerW;
};

BOOL CALLBACK EnumWindowsProc(HWND hwnd, LPARAM lParam) {
  auto *search = reinterpret_cast<ClassicWorkerSearch *>(lParam);
  if (hwnd == search->progman) {
    return TRUE;
  }
  wchar_t className[32] = {};
  if (!GetClassNameW(hwnd, className, ARRAYSIZE(className)) ||
      wcscmp(className, L"WorkerW") != 0) {
    return TRUE;
  }
  HWND shellDllDefView =
      FindWindowExW(hwnd, nullptr, L"SHELLDLL_DefView", nullptr);
  if (shellDllDefView) {
    HWND candidate = FindWindowExW(nullptr, hwnd, L"WorkerW", nullptr);
    if (candidate) {
      DWORD candidatePid = 0;
      GetWindowThreadProcessId(candidate, &candidatePid);
      if (candidatePid == search->currentPid &&
          !FindWindowExW(candidate, nullptr, L"SHELLDLL_DefView", nullptr)) {
        search->workerW = candidate;
      }
    }
    return FALSE;
  }
  return TRUE;
}

HWND FindClassicTopLevelWorkerW(HWND progman, bool verbose = true) {
  ClassicWorkerSearch search = {progman, GetCurrentProcessId(), nullptr};
  EnumWindows(EnumWindowsProc, reinterpret_cast<LPARAM>(&search));
  if (search.workerW) {
    if (verbose) {
      Wh_Log(L"FindClassicTopLevelWorkerW: found top-level WorkerW sibling 0x%p",
             search.workerW);
    }
    return search.workerW;
  }
  return nullptr;
}

BOOL CALLBACK EnumDefViewProc(HWND hwnd, LPARAM lParam) {
  wchar_t className[32] = {};
  if (GetClassNameW(hwnd, className, ARRAYSIZE(className)) &&
      wcscmp(className, L"WorkerW") == 0 &&
      FindWindowExW(hwnd, nullptr, L"SHELLDLL_DefView", nullptr) != nullptr) {
    *reinterpret_cast<bool *>(lParam) = true;
    return FALSE;
  }
  return TRUE;
}

bool HasDesktopDefView(HWND progman) {
  if (progman && FindWindowExW(progman, nullptr, L"SHELLDLL_DefView", nullptr)) {
    return true;
  }
  bool found = false;
  EnumWindows(EnumDefViewProc, reinterpret_cast<LPARAM>(&found));
  return found;
}

HWND FindChildWorkerW(HWND progman, bool verbose = true) {
  HWND workerW = nullptr;
  while ((workerW = FindWindowExW(progman, workerW, L"WorkerW", nullptr)) !=
         nullptr) {
    HWND defView =
        FindWindowExW(workerW, nullptr, L"SHELLDLL_DefView", nullptr);
    if (!defView) {
      if (verbose) {
        Wh_Log(
            L"FindChildWorkerW: found child WorkerW 0x%p (no SHELLDLL_DefView)",
            workerW);
      }
      return workerW;
    }
  }
  if (verbose) {
    Wh_Log(L"FindChildWorkerW: no usable child WorkerW found under Progman");
  }
  return nullptr;
}

HWND TryFindClassicWorkerWWithRetries(HWND progman) {
  for (int attempt = 0; attempt < 8; attempt++) {
    if (WaitForSingleObject(g_shutdownEvent, 0) == WAIT_OBJECT_0)
      return nullptr;
    HWND workerW = FindClassicTopLevelWorkerW(progman, attempt == 0);
    if (workerW)
      return workerW;
    HWND childWorkerW = FindChildWorkerW(progman, attempt == 0);
    if (childWorkerW)
      return childWorkerW;
    DWORD_PTR result = 0;
    SendMessageTimeoutW(progman, WM_SPAWN_WORKER, 0, 0, SMTO_ABORTIFHUNG, 300,
                        &result);
    if (WaitForSingleObject(g_shutdownEvent, 200) == WAIT_OBJECT_0)
      return nullptr;
  }
  Wh_Log(L"TryFindClassicWorkerWWithRetries: no usable WorkerW (sibling or "
         L"child) on this build");
  return nullptr;
}

void GetVirtualScreenRect(RECT &rc) {
  rc.left = GetSystemMetrics(SM_XVIRTUALSCREEN);
  rc.top = GetSystemMetrics(SM_YVIRTUALSCREEN);
  rc.right = rc.left + GetSystemMetrics(SM_CXVIRTUALSCREEN);
  rc.bottom = rc.top + GetSystemMetrics(SM_CYVIRTUALSCREEN);
}

void PinBehindTargetWindow() {
  if (!g_wallpaperWnd || g_wallpaperHidden)
    return;

  static HWND s_cachedWorkerW = nullptr;
  static DWORD s_lastSpawnWorkerTickMs = 0;
  static DWORD s_lastWorkerVerifyTickMs = 0;
  HWND activeWorkerW = nullptr;
  HWND currentParent = GetParent(g_wallpaperWnd);
  bool wasTopLevel = g_topLevelMode;
  bool reparented = false;
  bool sizeChanged = false;

  // Fast path: already pinned to our valid cached WorkerW host -- re-verify
  // periodically (every 5s) or if hidden so cold-boot/theme WorkerW recreation
  // never leaves the wallpaper window trapped inside a stale WorkerW.
  DWORD nowTick = GetTickCount();
  if (!g_topLevelMode && currentParent && currentParent == s_cachedWorkerW &&
      IsWindow(currentParent) && IsWindowVisible(currentParent) &&
      s_lastWorkerVerifyTickMs != 0 &&
      (nowTick - s_lastWorkerVerifyTickMs < 5000)) {
    activeWorkerW = currentParent;
  } else {
    s_lastWorkerVerifyTickMs = nowTick;
    HWND progman = FindWindowW(L"Progman", nullptr);
    if (progman) {
      HWND childWorker = FindChildWorkerW(progman, false);
      HWND topWorker = FindClassicTopLevelWorkerW(progman, false);

      // Keep an existing child WorkerW host on raised-desktop builds (Win11 24H2+)
      // instead of letting a transient top-level WorkerW created by Show Desktop
      // steal ownership of the wallpaper window.
      if (currentParent && currentParent == childWorker) {
        activeWorkerW = currentParent;
      } else if (topWorker) {
        activeWorkerW = topWorker;
      } else if (childWorker) {
        activeWorkerW = childWorker;
      } else if (s_cachedWorkerW && IsWindow(s_cachedWorkerW)) {
        activeWorkerW = s_cachedWorkerW;
      }

      if (!activeWorkerW) {
        DWORD now = GetTickCount();
        if (s_lastSpawnWorkerTickMs == 0 || now - s_lastSpawnWorkerTickMs >= 3000) {
          s_lastSpawnWorkerTickMs = now;
          DWORD_PTR result = 0;
          SendMessageTimeoutW(progman, WM_SPAWN_WORKER, 0, 0, SMTO_ABORTIFHUNG,
                              100, &result);
          topWorker = FindClassicTopLevelWorkerW(progman, false);
          childWorker = FindChildWorkerW(progman, false);
          activeWorkerW = topWorker ? topWorker : childWorker;
        }
      }
      s_cachedWorkerW = activeWorkerW;
    }
  }

  if (activeWorkerW) {
    // Show Desktop can hide the WorkerW layer without destroying it. A child
    // wallpaper window still exists in that case, so the thread watchdog
    // cannot detect the loss of visibility. Restore the desktop host without
    // activating it before pinning our child back into place.
    HWND rootHost = GetAncestor(activeWorkerW, GA_ROOT);
    if (rootHost && !IsWindowVisible(rootHost)) {
      Wh_Log(L"PinBehindTargetWindow: desktop root host was hidden; showing it again");
      ShowWindow(rootHost, SW_SHOWNOACTIVATE);
    }
    if (!IsWindowVisible(activeWorkerW)) {
      Wh_Log(L"PinBehindTargetWindow: WorkerW host was hidden; showing it again");
      ShowWindow(activeWorkerW, SW_SHOWNOACTIVATE);
    }

    // If we were previously top-level or attached to a stale/destroyed WorkerW parent,
    // reparent dynamically to the active WorkerW hosting desktop icons.
    reparented = g_topLevelMode || currentParent != activeWorkerW;
    if (reparented) {
      Wh_Log(L"PinBehindTargetWindow: attaching wallpaper window to active WorkerW 0x%p (old parent 0x%p, topLevel=%d)",
             activeWorkerW, currentParent, g_topLevelMode ? 1 : 0);
      g_topLevelMode = false;
      SetParent(g_wallpaperWnd, activeWorkerW);
      DWORD style = GetWindowLongW(g_wallpaperWnd, GWL_STYLE);
      style = (style & ~WS_POPUP) | WS_CHILD | WS_CLIPSIBLINGS | WS_DISABLED;
      SetWindowLongW(g_wallpaperWnd, GWL_STYLE, style);
      DWORD exStyle = GetWindowLongW(g_wallpaperWnd, GWL_EXSTYLE);
      exStyle = (exStyle & ~WS_EX_TOOLWINDOW) | WS_EX_TRANSPARENT | WS_EX_NOACTIVATE;
      SetWindowLongW(g_wallpaperWnd, GWL_EXSTYLE, exStyle);
    }

    // Ensure origin and dimensions match activeWorkerW client area.
    RECT rcHost = {};
    if (GetClientRect(activeWorkerW, &rcHost)) {
      int w = rcHost.right - rcHost.left;
      int h = rcHost.bottom - rcHost.top;
      if (w <= 0 || h <= 0) {
        w = GetSystemMetrics(SM_CXVIRTUALSCREEN);
        h = GetSystemMetrics(SM_CYVIRTUALSCREEN);
      }
      sizeChanged = (w > 0 && h > 0 && g_player && (w != g_player->width || h != g_player->height));
      if (w > 0 && h > 0 && (reparented || sizeChanged)) {
        if (sizeChanged) {
          Wh_Log(L"PinBehindTargetWindow: host dimensions changed to %dx%d, resizing", w, h);
        }
        UINT flags = SWP_NOZORDER | SWP_NOACTIVATE | (reparented ? SWP_FRAMECHANGED : 0);
        SetWindowPos(g_wallpaperWnd, nullptr, 0, 0, w, h, flags);
        if (sizeChanged && g_player) {
          g_player->Resize(w, h);
        }
      }
    }
  } else if (!g_topLevelMode) {
    // WorkerW disappeared or detached; switch to top-level fallback mode.
    Wh_Log(L"PinBehindTargetWindow: WorkerW detached, switching to top-level fallback mode");
    g_topLevelMode = true;
    reparented = true;
    if (currentParent) {
      SetParent(g_wallpaperWnd, nullptr);
    }
    DWORD style = GetWindowLongW(g_wallpaperWnd, GWL_STYLE);
    style = (style & ~(WS_CHILD | WS_DISABLED)) | WS_POPUP | WS_CLIPSIBLINGS;
    SetWindowLongW(g_wallpaperWnd, GWL_STYLE, style);
    DWORD exStyle = GetWindowLongW(g_wallpaperWnd, GWL_EXSTYLE);
    exStyle |= WS_EX_TOOLWINDOW | WS_EX_TRANSPARENT | WS_EX_NOACTIVATE;
    SetWindowLongW(g_wallpaperWnd, GWL_EXSTYLE, exStyle);
    RECT vr;
    GetVirtualScreenRect(vr);
    SetWindowPos(g_wallpaperWnd, HWND_BOTTOM, vr.left, vr.top,
                 vr.right - vr.left, vr.bottom - vr.top,
                 SWP_NOACTIVATE | SWP_FRAMECHANGED);
  }

  // Keep at the bottom of Z-order only when needed (top-level mode, reparented,
  // or a sibling appeared below us inside WorkerW).
  if (g_topLevelMode || reparented ||
      GetWindow(g_wallpaperWnd, GW_HWNDNEXT) != nullptr) {
    SetWindowPos(g_wallpaperWnd, HWND_BOTTOM, 0, 0, 0, 0,
                 SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE | SWP_NOREDRAW);
  }
  if (reparented || sizeChanged) {
    if (g_player)
      g_player->RefreshDisplayRects();
  }

  // If rendering is active and initial frame is ready, ensure our window hasn't
  // been hidden or minimized by Show Desktop / Explorer during theme transitions.
  if (g_player && g_player->canPlay && !g_player->needsInitialFrame &&
      !g_wallpaperHidden &&
      (!IsWindowVisible(g_wallpaperWnd) || IsIconic(g_wallpaperWnd))) {
    ShowWindow(g_wallpaperWnd, SW_SHOWNOACTIVATE);
  }

  // Flip-model swap chains created while top-level can stall or go black after
  // reparenting into WorkerW (or vice versa); rebuild once on mode transition.
  if (wasTopLevel != g_topLevelMode && g_player && g_player->swapChain.Get() &&
      !g_player->deviceLost) {
    Wh_Log(L"PinBehindTargetWindow: window mode transitioned (topLevel %d -> %d); rebuilding swap chain",
           wasTopLevel ? 1 : 0, g_topLevelMode ? 1 : 0);
    g_player->OnDeviceLost();
  }
}

// ---------------------------------------------------------------------------
// Multi-monitor-aware fullscreen pause detection
// ---------------------------------------------------------------------------

// RAII guard for GDI HRGN handles -- ensures DeleteObject is called on
// all exit paths without manual bookkeeping.
struct HRGNGuard {
  HRGN h = nullptr;
  HRGNGuard() = default;
  ~HRGNGuard() {
    if (h)
      DeleteObject(h);
  }
  // Non-copyable.
  HRGNGuard(const HRGNGuard &) = delete;
  HRGNGuard &operator=(const HRGNGuard &) = delete;
};

struct ScreenMonitorRects {
  std::vector<RECT> rects;
  static BOOL CALLBACK Collect(HMONITOR, HDC, LPRECT monitor, LPARAM param) {
    reinterpret_cast<ScreenMonitorRects*>(param)->rects.push_back(*monitor);
    return TRUE;
  }
};

std::atomic<bool> g_occlusionMonitorsDirty{true};

const std::vector<RECT> &GetCachedMonitorRects() {
  static ScreenMonitorRects s_cached;
  if (g_occlusionMonitorsDirty.exchange(false, std::memory_order_relaxed) ||
      s_cached.rects.empty()) {
    s_cached.rects.clear();
    EnumDisplayMonitors(nullptr, nullptr, ScreenMonitorRects::Collect,
                        reinterpret_cast<LPARAM>(&s_cached));
  }
  return s_cached.rects;
}

bool IsDesktopFullyCovered(bool forceCheck = false) {
  static DWORD lastCheckTick = 0;
  static bool cachedResult = false;
  DWORD now = GetTickCount();
  int checkIntervalMs = g_occlusionIntervalMs.load(std::memory_order_relaxed);
  if (!forceCheck && now - lastCheckTick < static_cast<DWORD>(checkIntervalMs) && lastCheckTick != 0) {
    return cachedResult;
  }
  lastCheckTick = now;

  Profiler::BeginSection("OcclusionCheck");
  struct OcclusionGuard {
    ~OcclusionGuard() { Profiler::EndSection("OcclusionCheck"); }
  } occGuard;

  // Determine target screen bounds that our wallpaper covers.
  // If g_wallpaperWnd exists and has valid bounds, use it; otherwise use
  // virtual screen bounds.
  RECT rcTarget = {};
  if (!g_wallpaperWnd || !GetWindowRect(g_wallpaperWnd, &rcTarget) ||
      IsRectEmpty(&rcTarget)) {
    GetVirtualScreenRect(rcTarget);
  }

  static HWND s_desktopHost = nullptr;
  if (s_desktopHost && !IsWindow(s_desktopHost)) {
    s_desktopHost = nullptr;
  }

  HRGNGuard uncoveredGuard;
  HWND hwnd = GetTopWindow(nullptr);
  HWND foreground = GetAncestor(GetForegroundWindow(), GA_ROOT);
  while (hwnd) {
    // Fast O(1) stop conditions: our own window, direct parent, or known
    // desktop host
    if (hwnd == g_wallpaperWnd ||
        (g_wallpaperWnd && hwnd == GetParent(g_wallpaperWnd)) ||
        (s_desktopHost && hwnd == s_desktopHost)) {
      break;
    }

    // Fast-path filter: immediately skip hidden or minimized windows
    // right up front before making string or attribute queries.
    if (!IsWindowVisible(hwnd) || IsIconic(hwnd)) {
      hwnd = GetWindow(hwnd, GW_HWNDNEXT);
      continue;
    }

    LONG exStyle = GetWindowLongW(hwnd, GWL_EXSTYLE);

    // 1. Skip click-through / transparent hit-test windows (e.g. Discord
    // overlay, RTSS overlay, recording indicator borders, crosshairs).
    if (exStyle & WS_EX_TRANSPARENT) {
      hwnd = GetWindow(hwnd, GW_HWNDNEXT);
      continue;
    }

    // 2. Skip tool windows unless they explicitly opt into being taskbar app
    // windows (e.g. NVIDIA GeForce recording overlay, floating status popups,
    // hidden background helpers).
    if ((exStyle & WS_EX_TOOLWINDOW) && !(exStyle & WS_EX_APPWINDOW)) {
      hwnd = GetWindow(hwnd, GW_HWNDNEXT);
      continue;
    }

    // 3. Skip non-activating overlay/indicator windows (e.g. Game Bar
    // background capture, performance monitors, widgets that never take
    // keyboard focus).
    if ((exStyle & WS_EX_NOACTIVATE) && !(exStyle & WS_EX_APPWINDOW)) {
      hwnd = GetWindow(hwnd, GW_HWNDNEXT);
      continue;
    }

    // Fast bounding screening: GetWindowRect is orders of magnitude faster
    // than DWM attribute queries or class name strings. If the coarse rect
    // doesn't even intersect our target screen bounds, skip this window
    // immediately without calling DWM or string APIs!
    RECT wr = {};
    if (!GetWindowRect(hwnd, &wr) || IsRectEmpty(&wr)) {
      hwnd = GetWindow(hwnd, GW_HWNDNEXT);
      continue;
    }
    RECT dummyFast;
    if (!IntersectRect(&dummyFast, &wr, &rcTarget)) {
      hwnd = GetWindow(hwnd, GW_HWNDNEXT);
      continue;
    }

    wchar_t className[64] = {};
    GetClassNameW(hwnd, className, ARRAYSIZE(className));
    if (wcscmp(className, L"Progman") == 0) {
      break;
    }
    if (wcscmp(className, L"WorkerW") == 0) {
      if (FindWindowExW(hwnd, nullptr, L"SHELLDLL_DefView", nullptr) !=
          nullptr) {
        s_desktopHost = hwnd;
        break;
      }
      hwnd = GetWindow(hwnd, GW_HWNDNEXT);
      continue;
    }

    // Check cloaked by DWM (e.g. UWP background apps or windows on other
    // virtual desktops)
    DWORD cloaked = 0;
    if (SUCCEEDED(DwmGetWindowAttribute(hwnd, DWMWA_CLOAKED, &cloaked,
                                        sizeof(cloaked))) &&
        cloaked != 0) {
      hwnd = GetWindow(hwnd, GW_HWNDNEXT);
      continue;
    }

    // Check layered/transparent windows
    if (exStyle & WS_EX_LAYERED) {
      BYTE alpha = 0;
      DWORD flags = 0;
      if (GetLayeredWindowAttributes(hwnd, nullptr, &alpha, &flags)) {
        // If nearly invisible alpha OR chroma-keyed (transparent background
        // cutouts), skip
        if (((flags & LWA_ALPHA) && alpha < 15) || (flags & LWA_COLORKEY)) {
          hwnd = GetWindow(hwnd, GW_HWNDNEXT);
          continue;
        }
      }
    }

    // Refine to true visible bounds (excluding invisible DWM drop shadows
    // around normal windows)
    if (FAILED(DwmGetWindowAttribute(hwnd, DWMWA_EXTENDED_FRAME_BOUNDS, &wr,
                                     sizeof(wr)))) {
      if (!GetWindowRect(hwnd, &wr)) {
        hwnd = GetWindow(hwnd, GW_HWNDNEXT);
        continue;
      }
    }

    // A maximized window is not necessarily fullscreen: it may leave room for
    // the taskbar or show its title bar. Keep the actual DWM-visible bounds.
    // Borderless fullscreen has no caption or thick frame, so detect it from
    // the foreground window's visible bounds and add only that monitor to the
    // covered region below.
    bool foregroundFullscreen = false;
    if (foreground && hwnd == foreground && hwnd != GetDesktopWindow()) {
      HMONITOR mon = MonitorFromWindow(hwnd, MONITOR_DEFAULTTONEAREST);
      MONITORINFO mi = {};
      mi.cbSize = sizeof(mi);
      if (GetMonitorInfoW(mon, &mi) &&
          wr.left <= mi.rcMonitor.left + 4 &&
          wr.top <= mi.rcMonitor.top + 4 &&
          wr.right >= mi.rcMonitor.right - 4 &&
          wr.bottom >= mi.rcMonitor.bottom - 4) {
        wr = mi.rcMonitor;
        foregroundFullscreen = true;
      }
    }

    // Borderless windows without WS_CAPTION/WS_THICKFRAME that are NOT
    // fullscreen foreground apps or explicit taskbar app windows are helper
    // and overlay windows, not desktop occluders.
    if (!foregroundFullscreen && !(exStyle & WS_EX_APPWINDOW)) {
      LONG style = GetWindowLongW(hwnd, GWL_STYLE);
      if (!(style & WS_CAPTION) && !(style & WS_THICKFRAME)) {
        hwnd = GetWindow(hwnd, GW_HWNDNEXT);
        continue;
      }
    }

    // Fast-path check: if this single window completely covers our target rect
    // right now, return true immediately without allocating any GDI regions or
    // calling CombineRgn!
    if (wr.left <= rcTarget.left + 4 && wr.top <= rcTarget.top + 4 &&
        wr.right >= rcTarget.right - 4 && wr.bottom >= rcTarget.bottom - 4) {
      if (!cachedResult) {
        wchar_t title[128] = {};
        GetWindowTextW(hwnd, title, ARRAYSIZE(title));
        Wh_Log(L"IsDesktopFullyCovered: covered (fast-path) by hwnd=0x%p class='%s' title='%s' rect=[%ld,%ld,%ld,%ld]",
               hwnd, className, title, wr.left, wr.top, wr.right, wr.bottom);
      }
      cachedResult = true;
      return true;
    }

    // Check if this window intersects our target at all before doing region
    // math
    RECT dummy;
    if (IntersectRect(&dummy, &wr, &rcTarget)) {
      // Lazy-initialize the uncovered region only when encountering the first
      // overlapping window
      if (!uncoveredGuard.h) {
        uncoveredGuard.h = CreateRectRgnIndirect(&rcTarget);
      }
      HRGN hrgnWnd = CreateRectRgnIndirect(&wr);
      if (hrgnWnd) {
        CombineRgn(uncoveredGuard.h, uncoveredGuard.h, hrgnWnd, RGN_DIFF);
        DeleteObject(hrgnWnd);
      }

    }

    hwnd = GetWindow(hwnd, GW_HWNDNEXT);
  }

  // Pause only after every monitor that intersects the wallpaper surface is
  // covered. A fullscreen app on one screen must not pause videos on the others.
  if (uncoveredGuard.h) {
    const std::vector<RECT> &monitors = GetCachedMonitorRects();
    bool foundMonitor = false;
    bool allMonitorsCovered = true;
    HRGN monitorRegion = CreateRectRgn(0, 0, 0, 0);
    HRGN uncoveredMonitor = CreateRectRgn(0, 0, 0, 0);
    for (const RECT& monitor : monitors) {
      RECT visibleMonitor = {};
      if (!IntersectRect(&visibleMonitor, &monitor, &rcTarget))
        continue;
      foundMonitor = true;
      if (!monitorRegion || !uncoveredMonitor ||
          !SetRectRgn(monitorRegion, visibleMonitor.left, visibleMonitor.top,
                      visibleMonitor.right, visibleMonitor.bottom) ||
          CombineRgn(uncoveredMonitor, uncoveredGuard.h, monitorRegion,
                     RGN_AND) == ERROR) {
        allMonitorsCovered = false;
      } else {
        RECT uncoveredBounds = {};
        int regionType = GetRgnBox(uncoveredMonitor, &uncoveredBounds);
        LONGLONG remainingArea = static_cast<LONGLONG>(uncoveredBounds.right - uncoveredBounds.left) *
                                 static_cast<LONGLONG>(uncoveredBounds.bottom - uncoveredBounds.top);
        LONGLONG monitorArea = static_cast<LONGLONG>(visibleMonitor.right - visibleMonitor.left) *
                               static_cast<LONGLONG>(visibleMonitor.bottom - visibleMonitor.top);
        if (regionType == ERROR ||
            (regionType != NULLREGION &&
             (uncoveredBounds.right - uncoveredBounds.left <= 4 ||
              uncoveredBounds.bottom - uncoveredBounds.top <= 4 ||
              (monitorArea > 0 && remainingArea >= monitorArea / 10)))) {
          allMonitorsCovered = false;
        }
      }
      if (!allMonitorsCovered)
        break;
    }
    if (monitorRegion)
      DeleteObject(monitorRegion);
    if (uncoveredMonitor)
      DeleteObject(uncoveredMonitor);
    cachedResult = foundMonitor && allMonitorsCovered;
    return cachedResult;
  }

  // uncoveredGuard's destructor handles DeleteObject automatically.
  cachedResult = false;
  return false;
}

// ---------------------------------------------------------------------------
// Battery / power management helper
// ---------------------------------------------------------------------------

void CheckBatteryState() {
  if (!g_player)
    return;
  BatteryMode mode = g_batteryMode.load(std::memory_order_relaxed);
  if (mode == BatteryMode::Normal) {
    g_isOnBattery = false;
    g_player->SetPausedForBattery(false);
    return;
  }

  static DWORD lastBatteryCheckTick = 0;
  DWORD now = GetTickCount();
  if (now - lastBatteryCheckTick < 3000 && lastBatteryCheckTick != 0) {
    return;
  }
  lastBatteryCheckTick = now;

  Profiler::BeginSection("BatteryCheck");
  struct BatteryGuard {
    ~BatteryGuard() { Profiler::EndSection("BatteryCheck"); }
  } batGuard;

  SYSTEM_POWER_STATUS status = {};
  if (GetSystemPowerStatus(&status)) {
    g_isOnBattery = (status.ACLineStatus == 0);
  } else {
    g_isOnBattery = false;
  }

  if (mode == BatteryMode::Pause) {
    g_player->SetPausedForBattery(g_isOnBattery);
  } else {
    g_player->SetPausedForBattery(false);
  }
}

// ---------------------------------------------------------------------------
// Window procedure
// ---------------------------------------------------------------------------

bool IsDesktopFullyCovered(bool forceCheck);
void PickAndLoadVideoViaDialogAsync(HWND ownerWnd);
bool ResolveVideoSource(std::wstring &outPath);
bool ShouldAutoCycleOnEnd();
void UpdateAutoCycleState();
void ReloadWallpaperSource();
void CycleWallpaperVideo(int delta, bool useConfiguredOrder = false);

HWINEVENTHOOK g_hWinEventHook = nullptr;

VOID CALLBACK WinEventProc(HWINEVENTHOOK hWinEventHook, DWORD event, HWND hwnd,
                           LONG idObject, LONG idChild, DWORD dwEventThread,
                           DWORD dwmsEventTime) {
  if (!g_wallpaperWnd || !g_player || g_wallpaperHidden || g_player->pausedForSession)
    return;
  if (event == EVENT_SYSTEM_FOREGROUND || event == EVENT_SYSTEM_MINIMIZEEND || event == EVENT_SYSTEM_MINIMIZESTART) {
    PinBehindTargetWindow();
    if (!g_player->pausedForBattery) {
      bool covered = IsDesktopFullyCovered(true);
      g_player->SetPausedForFullscreen(covered);
    }
  }
}

LRESULT CALLBACK WallpaperWndProc(HWND hwnd, UINT msg, WPARAM wParam,
                                  LPARAM lParam) {
  switch (msg) {
  case WM_NCHITTEST:
    return HTTRANSPARENT;
  case WM_MOUSEACTIVATE:
    return MA_NOACTIVATEANDEAT;
  case WM_SETFOCUS:
    return 0;
  case WM_CONTEXTMENU:
  case WM_RBUTTONDOWN:
  case WM_RBUTTONUP:
  case WM_LBUTTONDOWN:
  case WM_LBUTTONUP:
    return 0;
  case WM_ERASEBKGND:
    return 1;
  case WM_PAINT: {
    PAINTSTRUCT ps;
    BeginPaint(hwnd, &ps);
    EndPaint(hwnd, &ps);
    return 0;
  }
  case WM_TIMER: {
    if (!g_player)
      return 0;
    if (wParam == kRenderTimerId) {
      g_player->Tick(g_fitMode.load(std::memory_order_relaxed), g_isOnBattery);
    } else if (wParam == kOcclusionTimerId) {
      g_player->CheckLoadTimeout();
      CheckBatteryState();
      g_player->SetPausedForRemote(GetSystemMetrics(SM_REMOTESESSION) != 0);
      if (!g_wallpaperHidden && !g_player->pausedForBattery &&
          !g_player->pausedForSession) {
        bool covered = IsDesktopFullyCovered();
        g_player->SetPausedForFullscreen(covered);
      }
    } else if (wParam == kZOrderTimerId) {
      if (!g_wallpaperHidden && !g_player->pausedForSession) {
        PinBehindTargetWindow();
      }
    } else if (wParam == kSourceRetryTimerId) {
      KillTimer(hwnd, kSourceRetryTimerId);
      ReloadWallpaperSource();
    } else if (wParam == kAutoCycleTimerId) {
      if (g_autoCycleWallpapers.load() && g_autoCycleTimingSec.load() > 0 &&
          !g_player->IsEffectivePaused() && g_player->canPlay) {
        CycleWallpaperVideo(1, true);
      }
    }
    return 0;
  }
  case kMsgReloadSource: {
    g_sourceRetryAttempts = 0;
    ReloadWallpaperSource();
    return 0;
  }
  case kMsgMediaEngineEvent: {
    if (!g_player)
      return 0;
    DWORD event = (DWORD)wParam;
    if (event == MF_MEDIA_ENGINE_EVENT_CANPLAY) {
      g_player->OnCanPlay();
    } else if (event == MF_MEDIA_ENGINE_EVENT_LOADEDMETADATA) {
      // Some containers/codecs reliably fire LOADEDMETADATA but
      // are flaky about CANPLAY specifically -- treat both as
      // "ready", same as the D3D9/GIF-era player did. OnCanPlay()
      // is idempotent (just sets canPlay=true again and re-checks
      // wantsPlay), so it's safe to call from both events.
      Wh_Log(L"WallpaperWndProc: MF_MEDIA_ENGINE_EVENT_LOADEDMETADATA");
      g_player->OnCanPlay();
    } else if (event == MF_MEDIA_ENGINE_EVENT_ENDED) {
      if (ShouldAutoCycleOnEnd()) {
        Wh_Log(L"WallpaperWndProc: MF_MEDIA_ENGINE_EVENT_ENDED -- auto-cycling");
        CycleWallpaperVideo(1, true);
      }
    } else if (event == MF_MEDIA_ENGINE_EVENT_ERROR) {
      Profiler::RecordEvent(L"MFError");
      Wh_Log(L"WallpaperWndProc: MF_MEDIA_ENGINE_EVENT_ERROR, param1=%ld",
             (long)lParam);
      if (g_player->loaded && !g_player->deviceLost) {
        g_player->deviceLost = true;
        if (g_player->engine.Get()) {
          g_player->engine->Shutdown();
        }
        int errCount =
            g_mfErrorRecoveryCount.fetch_add(1, std::memory_order_relaxed) + 1;
        if (errCount >= 2 && TryAdvanceAfterSourceFailure()) {
          g_mfErrorRecoveryCount.store(0, std::memory_order_relaxed);
          return 0;
        }
        UINT delayMs = ComputeBackoffDelayMs(errCount);
        Wh_Log(L"WallpaperWndProc: scheduling recovery #%d in %u ms after MF error",
               errCount, (unsigned)delayMs);
        SetTimer(hwnd, kSourceRetryTimerId, delayMs, nullptr);
      }
    } else if (event != MF_MEDIA_ENGINE_EVENT_TIMEUPDATE &&
               event != (DWORD)18) {
      // Filter TIMEUPDATE (spams every ~250ms) -- check both the
      // symbolic constant and the literal 18 since MinGW headers may
      // define different enum values than the Windows SDK.
      Wh_Log(L"WallpaperWndProc: media engine event %lu, param1=%ld",
             (unsigned long)event, (long)lParam);
    }
    return 0;
  }
  case WM_HOTKEY: {
    if (wParam == kHotkeyId) {
      PickAndLoadVideoViaDialogAsync(hwnd);
    } else if (wParam == kVisibilityHotkeyId) {
      g_wallpaperHidden = !g_wallpaperHidden;
      if (g_player)
        g_player->UpdatePlaybackState();
      ShowWindow(hwnd, g_wallpaperHidden ? SW_HIDE : SW_SHOWNOACTIVATE);
      if (!g_wallpaperHidden) {
        PinBehindTargetWindow();
      }
      Wh_Log(L"Visibility toggled, hidden=%d", g_wallpaperHidden ? 1 : 0);
    } else if (wParam == kProfilerHotkeyId) {
      Profiler::CycleMode();
    } else if (wParam == kNextWallpaperHotkeyId) {
      CycleWallpaperVideo(1);
    } else if (wParam == kPrevWallpaperHotkeyId) {
      CycleWallpaperVideo(-1);
    }
    return 0;
  }
  case WM_POWERBROADCAST: {
    if (wParam == PBT_APMRESUMEAUTOMATIC || wParam == PBT_APMRESUMESUSPEND ||
        wParam == PBT_APMPOWERSTATUSCHANGE) {
      Wh_Log(L"WallpaperWndProc: WM_POWERBROADCAST (wParam=0x%04lX)",
             (unsigned long)wParam);
      CheckBatteryState();
      if (g_player) {
        g_player->SetPausedForRemote(GetSystemMetrics(SM_REMOTESESSION) != 0);
        g_player->OnSystemResume();
      }
    }
    return TRUE;
  }
  case WM_DISPLAYCHANGE: {
    Wh_Log(L"WallpaperWndProc: WM_DISPLAYCHANGE");
    if (g_player)
      g_player->destRectValid = false;
    g_occlusionMonitorsDirty.store(true, std::memory_order_relaxed);

    // A monitor being added/removed/resized changes the bounds we need
    // to cover -- previously only the dest-rect cache was invalidated,
    // so the window itself (and the player's swap chain) kept the old
    // size until the next manual reload, leaving clipping or letterbox
    // artifacts on the new layout.
    if (g_topLevelMode) {
      RECT vr;
      GetVirtualScreenRect(vr);
      int w = vr.right - vr.left;
      int h = vr.bottom - vr.top;
      SetWindowPos(hwnd, nullptr, vr.left, vr.top, w, h,
                   SWP_NOZORDER | SWP_NOACTIVATE);
      if (g_player)
        g_player->Resize(w, h);
      PinBehindTargetWindow();
    } else {
      HWND parent = GetParent(hwnd);
      if (parent) {
        RECT hostClient = {};
        GetClientRect(parent, &hostClient);
        int w = hostClient.right - hostClient.left;
        int h = hostClient.bottom - hostClient.top;
        if (w > 0 && h > 0) {
          SetWindowPos(hwnd, nullptr, 0, 0, w, h,
                       SWP_NOZORDER | SWP_NOACTIVATE);
          if (g_player)
            g_player->Resize(w, h);
        }
      }
    }

    if (g_player) {
      g_player->RefreshDisplayRects();
      g_player->OnSystemResume();
    }
    return 0;
  }
  case WM_WTSSESSION_CHANGE: {
    Wh_Log(L"WallpaperWndProc: WM_WTSSESSION_CHANGE wParam=%lu", (unsigned long)wParam);
    if (g_player) {
      if (wParam == WTS_SESSION_LOCK) {
        g_player->SetPausedForLock(true);
      } else if (wParam == WTS_SESSION_UNLOCK) {
        g_player->SetPausedForLock(false);
      } else if (wParam == WTS_REMOTE_CONNECT) {
        g_player->SetPausedForRemote(true);
      } else if (wParam == WTS_REMOTE_DISCONNECT ||
                 wParam == WTS_CONSOLE_CONNECT) {
        g_player->SetPausedForRemote(GetSystemMetrics(SM_REMOTESESSION) != 0);
      }
    }
    return 0;
  }
  case WM_DESTROY:
    KillTimer(hwnd, kRenderTimerId);
    KillTimer(hwnd, kZOrderTimerId);
    KillTimer(hwnd, kOcclusionTimerId);
    KillTimer(hwnd, kSourceRetryTimerId);
    KillTimer(hwnd, kAutoCycleTimerId);
    WTSUnRegisterSessionNotification(hwnd);
    if (hwnd == g_wallpaperWnd) {
      g_wtsRegistered = false;
    }
    UnregisterHotKey(hwnd, kHotkeyId);
    UnregisterHotKey(hwnd, kVisibilityHotkeyId);
    UnregisterHotKey(hwnd, kProfilerHotkeyId);
    UnregisterHotKey(hwnd, kNextWallpaperHotkeyId);
    UnregisterHotKey(hwnd, kPrevWallpaperHotkeyId);
    if (hwnd == g_wallpaperWnd && g_player)
      g_player->Shutdown();
    return 0;
  case WM_NCDESTROY: {
    LRESULT result = DefWindowProcW(hwnd, msg, wParam, lParam);
    if (hwnd == g_wallpaperWnd) {
      g_wallpaperWnd = nullptr;
      Wh_Log(L"WallpaperWndProc: wallpaper window was destroyed");
    }
    return result;
  }
  }
  return DefWindowProcW(hwnd, msg, wParam, lParam);
}

// ---------------------------------------------------------------------------
// Source loading -- local file only, no network/download support
// ---------------------------------------------------------------------------

static const wchar_t *const kSupportedVideoExts[] = {
    L".mp4", L".m4v", L".mov", L".wmv", L".webm"};

bool IsSupportedVideoExtension(PCWSTR path) {
  if (!path)
    return false;
  PCWSTR ext = PathFindExtensionW(path);
  if (!ext || *ext == L'\0')
    return false;
  for (const wchar_t *supported : kSupportedVideoExts) {
    if (_wcsicmp(ext, supported) == 0)
      return true;
  }
  return false;
}

std::wstring NormalizeDirectoryPath(std::wstring dir) {
  while (dir.size() > 3 && (dir.back() == L'\\' || dir.back() == L'/')) {
    dir.pop_back();
  }
  return dir;
}

std::vector<std::wstring> CollectVideosInDirectory(const std::wstring &dirPath) {
  std::vector<std::wstring> result;
  std::wstring dir = NormalizeDirectoryPath(dirPath);
  if (dir.empty())
    return result;

  std::wstring pattern = dir;
  if (pattern.back() != L'\\' && pattern.back() != L'/')
    pattern += L'\\';
  pattern += L'*';

  WIN32_FIND_DATAW fd = {};
  HANDLE hFind = FindFirstFileW(pattern.c_str(), &fd);
  if (hFind == INVALID_HANDLE_VALUE)
    return result;

  do {
    if (fd.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY)
      continue;
    if (!IsSupportedVideoExtension(fd.cFileName))
      continue;
    std::wstring fullPath = dir;
    if (fullPath.back() != L'\\' && fullPath.back() != L'/')
      fullPath += L'\\';
    fullPath += fd.cFileName;
    result.push_back(std::move(fullPath));
  } while (FindNextFileW(hFind, &fd));

  FindClose(hFind);
  std::sort(result.begin(), result.end(),
            [](const std::wstring &a, const std::wstring &b) {
              return _wcsicmp(a.c_str(), b.c_str()) < 0;
            });
  return result;
}

size_t NextRandomIndexExcluding(size_t count, size_t currentIndex) {
  static ULONGLONG rngState = 0;
  if (rngState == 0) {
    LARGE_INTEGER qpc = {};
    QueryPerformanceCounter(&qpc);
    rngState = static_cast<ULONGLONG>(qpc.QuadPart) ^
               (static_cast<ULONGLONG>(GetCurrentThreadId()) << 32) ^
               0x9E3779B97F4A7C15ULL;
  }
  rngState ^= rngState >> 12;
  rngState ^= rngState << 25;
  rngState ^= rngState >> 27;
  ULONGLONG r = rngState * 0x2545F4914F6CDD1DULL;
  if (count <= 1)
    return 0;
  if (currentIndex < count) {
    size_t offset = 1 + static_cast<size_t>(r % (count - 1));
    return (currentIndex + offset) % count;
  }
  return static_cast<size_t>(r % count);
}

bool GetActiveWallpaperList(std::vector<std::wstring> &outVideos,
                            std::wstring &outCurrentFile,
                            bool &outIsMultiSource,
                            bool includeParentFolderForSingleFile) {
  outVideos.clear();
  outCurrentFile.clear();
  outIsMultiSource = false;

  std::vector<std::wstring> playlist = GetPlaylistSetting();
  if (playlist.size() > 1) {
    for (const auto &item : playlist) {
      DWORD attrs = GetFileAttributesW(item.c_str());
      if (attrs != INVALID_FILE_ATTRIBUTES &&
          !(attrs & FILE_ATTRIBUTE_DIRECTORY)) {
        outVideos.push_back(item);
      }
    }
    if (!outVideos.empty()) {
      outCurrentFile = GetVideoPathSetting();
      outIsMultiSource = (outVideos.size() > 1);
      return true;
    }
  }

  std::wstring configuredPath = GetVideoPathSetting();
  if (configuredPath.empty())
    return false;

  DWORD attrs = GetFileAttributesW(configuredPath.c_str());
  if (attrs == INVALID_FILE_ATTRIBUTES)
    return false;

  if (attrs & FILE_ATTRIBUTE_DIRECTORY) {
    outVideos = CollectVideosInDirectory(configuredPath);
    outCurrentFile = ReadStoredPath(L"LastCycledVideoPath");
    outIsMultiSource = (outVideos.size() > 1);
    return !outVideos.empty();
  }

  outCurrentFile = configuredPath;
  if (includeParentFolderForSingleFile) {
    size_t sep = configuredPath.find_last_of(L"\\/");
    if (sep != std::wstring::npos) {
      std::wstring dirPath = (sep == 2 && configuredPath[1] == L':')
                                 ? configuredPath.substr(0, 3)
                                 : configuredPath.substr(0, sep);
      outVideos = CollectVideosInDirectory(dirPath);
    }
  }
  return !outVideos.empty();
}

bool HasMultipleSelectedWallpapers() {
  std::vector<std::wstring> videos;
  std::wstring currentFile;
  bool isMultiSource = false;
  return GetActiveWallpaperList(videos, currentFile, isMultiSource, false) &&
         isMultiSource;
}

bool ShouldAutoCycleOnEnd() {
  return g_autoCycleWallpapers.load() && g_autoCycleTimingSec.load() == 0 &&
         HasMultipleSelectedWallpapers();
}

void UpdateAutoCycleState() {
  bool cycleOnEnd = ShouldAutoCycleOnEnd();
  if (g_player && g_player->engine.Get()) {
    g_player->engine->SetLoop(cycleOnEnd ? FALSE : TRUE);
  }
  if (g_wallpaperWnd) {
    int timingSec = g_autoCycleTimingSec.load();
    if (g_autoCycleWallpapers.load() && timingSec > 0 &&
        HasMultipleSelectedWallpapers()) {
      SetTimer(g_wallpaperWnd, kAutoCycleTimerId,
               static_cast<UINT>(timingSec) * 1000u, nullptr);
    } else {
      KillTimer(g_wallpaperWnd, kAutoCycleTimerId);
    }
  }
}

bool ResolveVideoSource(std::wstring &outPath) {
  std::vector<std::wstring> playlist = GetPlaylistSetting();
  if (playlist.size() > 1) {
    std::wstring current = GetVideoPathSetting();
    for (const auto &v : playlist) {
      if (!current.empty() && _wcsicmp(v.c_str(), current.c_str()) == 0 &&
          PathFileExistsW(v.c_str())) {
        outPath = v;
        return true;
      }
    }
    for (const auto &v : playlist) {
      if (PathFileExistsW(v.c_str())) {
        outPath = v;
        return true;
      }
    }
    Wh_Log(L"ResolveVideoSource: none of the playlist video files exist");
    return false;
  }

  std::wstring path = GetVideoPathSetting();
  if (path.empty()) {
    Wh_Log(L"Video file path is empty");
    return false;
  }
  DWORD attrs = GetFileAttributesW(path.c_str());
  if (attrs == INVALID_FILE_ATTRIBUTES) {
    Wh_Log(L"Video file or folder path missing or invalid: %s", path.c_str());
    return false;
  }
  if (attrs & FILE_ATTRIBUTE_DIRECTORY) {
    auto videos = CollectVideosInDirectory(path);
    if (videos.empty()) {
      Wh_Log(L"No supported video files found in directory: %s", path.c_str());
      return false;
    }
    std::wstring lastCycled = ReadStoredPath(L"LastCycledVideoPath");
    if (!lastCycled.empty()) {
      for (const auto &v : videos) {
        if (_wcsicmp(v.c_str(), lastCycled.c_str()) == 0) {
          outPath = v;
          return true;
        }
      }
    }
    outPath = videos.front();
    Wh_SetStringValue(L"LastCycledVideoPath", outPath.c_str());
    return true;
  }
  outPath = path;
  return true;
}

void CycleWallpaperVideo(int delta, bool useConfiguredOrder) {
  std::vector<std::wstring> videos;
  std::wstring currentFile;
  bool isMultiSource = false;
  if (!GetActiveWallpaperList(videos, currentFile, isMultiSource, true) ||
      videos.empty()) {
    Wh_Log(L"CycleWallpaperVideo: no supported videos available to cycle");
    return;
  }

  size_t count = videos.size();
  size_t currentIndex = count;
  for (size_t i = 0; i < count; ++i) {
    if (!currentFile.empty() &&
        _wcsicmp(videos[i].c_str(), currentFile.c_str()) == 0) {
      currentIndex = i;
      break;
    }
  }

  if (count == 1 && currentIndex == 0) {
    Wh_Log(L"CycleWallpaperVideo: only one supported video available");
    return;
  }

  size_t nextIndex = 0;
  if (useConfiguredOrder && g_autoCycleShuffle.load()) {
    nextIndex = NextRandomIndexExcluding(count, currentIndex);
  } else if (currentIndex < count) {
    nextIndex = (delta >= 0) ? ((currentIndex + 1) % count)
                             : ((currentIndex + count - 1) % count);
  } else {
    nextIndex = (delta >= 0) ? 0 : (count - 1);
  }

  const std::wstring &nextPath = videos[nextIndex];
  Wh_Log(L"CycleWallpaperVideo: switching to [%zu/%zu] %s", nextIndex + 1, count,
         nextPath.c_str());

  bool isDirectorySetting = false;
  if (!isMultiSource || GetPlaylistSetting().size() <= 1) {
    std::wstring configuredPath = GetVideoPathSetting();
    DWORD attrs = !configuredPath.empty()
                      ? GetFileAttributesW(configuredPath.c_str())
                      : INVALID_FILE_ATTRIBUTES;
    isDirectorySetting = (attrs != INVALID_FILE_ATTRIBUTES) &&
                         (attrs & FILE_ATTRIBUTE_DIRECTORY);
  }

  if (!isDirectorySetting) {
    EnterCriticalSection(&g_pathLock);
    g_videoPath = nextPath;
    LeaveCriticalSection(&g_pathLock);
    Wh_SetStringValue(L"LastPickedVideoPath", nextPath.c_str());
  }
  Wh_SetStringValue(L"LastCycledVideoPath", nextPath.c_str());

  if (!useConfiguredOrder) {
    g_consecutiveSourceFailures.store(0, std::memory_order_relaxed);
    g_mfErrorRecoveryCount.store(0, std::memory_order_relaxed);
  }
  g_sourceRetryAttempts = 0;
  ReloadWallpaperSource();
}

bool TryAdvanceAfterSourceFailure() {
  std::vector<std::wstring> videos;
  std::wstring currentFile;
  bool isMultiSource = false;
  if (!GetActiveWallpaperList(videos, currentFile, isMultiSource, false) ||
      !isMultiSource || videos.size() <= 1) {
    return false;
  }
  int prevFailures = g_consecutiveSourceFailures.load(std::memory_order_relaxed);
  if (prevFailures >= static_cast<int>(videos.size())) {
    return false;
  }
  int failNum =
      g_consecutiveSourceFailures.fetch_add(1, std::memory_order_relaxed) + 1;
  Wh_Log(L"TryAdvanceAfterSourceFailure: skipping unplayable item (%d/%zu)",
         failNum, videos.size());
  CycleWallpaperVideo(1, true);
  return true;
}

HANDLE g_pickerThread = nullptr;
DWORD g_pickerThreadId = 0;

constexpr DWORD kSelectFolderButtonId = 1001;

class PickerDialogEvents : public IFileDialogEvents,
                           public IFileDialogControlEvents {
public:
  PickerDialogEvents() : refCount(1) {}
  virtual ~PickerDialogEvents() = default;

  std::wstring selectedFolderPath;

  STDMETHODIMP QueryInterface(REFIID riid, void **ppv) override {
    if (!ppv)
      return E_POINTER;
    if (riid == IID_IUnknown || riid == __uuidof(IFileDialogEvents)) {
      *ppv = static_cast<IFileDialogEvents *>(this);
      AddRef();
      return S_OK;
    }
    if (riid == __uuidof(IFileDialogControlEvents)) {
      *ppv = static_cast<IFileDialogControlEvents *>(this);
      AddRef();
      return S_OK;
    }
    *ppv = nullptr;
    return E_NOINTERFACE;
  }

  STDMETHODIMP_(ULONG) AddRef() override {
    return InterlockedIncrement(&refCount);
  }

  STDMETHODIMP_(ULONG) Release() override {
    ULONG c = InterlockedDecrement(&refCount);
    if (c == 0)
      delete this;
    return c;
  }

  // IFileDialogEvents
  STDMETHODIMP OnFileOk(IFileDialog *) override { return S_OK; }
  STDMETHODIMP OnFolderChanging(IFileDialog *, IShellItem *) override { return S_OK; }
  STDMETHODIMP OnFolderChange(IFileDialog *) override { return S_OK; }
  STDMETHODIMP OnSelectionChange(IFileDialog *) override { return S_OK; }
  STDMETHODIMP OnShareViolation(IFileDialog *, IShellItem *,
                                FDE_SHAREVIOLATION_RESPONSE *) override {
    return E_NOTIMPL;
  }
  STDMETHODIMP OnTypeChange(IFileDialog *) override { return S_OK; }
  STDMETHODIMP OnOverwrite(IFileDialog *, IShellItem *,
                           FDE_OVERWRITE_RESPONSE *) override {
    return E_NOTIMPL;
  }

  // IFileDialogControlEvents
  STDMETHODIMP OnItemSelected(IFileDialogCustomize *, DWORD, DWORD) override {
    return S_OK;
  }
  STDMETHODIMP OnCheckButtonToggled(IFileDialogCustomize *, DWORD,
                                    BOOL) override {
    return S_OK;
  }
  STDMETHODIMP OnControlActivating(IFileDialogCustomize *, DWORD) override {
    return S_OK;
  }
  STDMETHODIMP OnButtonClicked(IFileDialogCustomize *pfdc,
                               DWORD dwIDCtl) override {
    if (dwIDCtl != kSelectFolderButtonId || !pfdc)
      return S_OK;

    ComPtr<IFileDialog> dlg;
    if (FAILED(pfdc->QueryInterface(IID_PPV_ARGS(&dlg))) || !dlg.Get())
      return S_OK;

    ComPtr<IShellItem> targetItem;
    ComPtr<IShellItem> selectedItem;
    if (SUCCEEDED(dlg->GetCurrentSelection(&selectedItem)) &&
        selectedItem.Get()) {
      SFGAOF attrs = 0;
      if (SUCCEEDED(selectedItem->GetAttributes(
              SFGAO_FOLDER | SFGAO_FILESYSTEM | SFGAO_STREAM, &attrs)) &&
          (attrs & SFGAO_FOLDER) && (attrs & SFGAO_FILESYSTEM) &&
          !(attrs & SFGAO_STREAM)) {
        targetItem = selectedItem;
      }
    }
    if (!targetItem.Get()) {
      dlg->GetFolder(&targetItem);
    }

    if (targetItem.Get()) {
      PWSTR path = nullptr;
      if (SUCCEEDED(targetItem->GetDisplayName(SIGDN_FILESYSPATH, &path)) &&
          path) {
        selectedFolderPath = path;
        CoTaskMemFree(path);
        dlg->Close(HRESULT_FROM_WIN32(ERROR_CANCELLED));
      }
    }
    return S_OK;
  }

private:
  volatile LONG refCount;
};

DWORD WINAPI FilePickerThreadProc(LPVOID param) {
  if (WaitForSingleObject(g_shutdownEvent, 0) == WAIT_OBJECT_0)
    return 0;
  HRESULT comHr = CoInitializeEx(nullptr, COINIT_APARTMENTTHREADED);
  if (FAILED(comHr)) {
    Wh_Log(L"FilePickerThreadProc: COM initialization failed, hr=0x%08lX",
           static_cast<unsigned long>(comHr));
    return 1;
  }
  HWND ownerWnd = static_cast<HWND>(param);
  HWND tempOwner =
      CreateWindowExW(WS_EX_TOPMOST, L"STATIC", L"", WS_POPUP, 0, 0, 0, 0,
                      nullptr, nullptr, GetModuleHandleW(nullptr), nullptr);
  if (tempOwner) {
    SetWindowPos(tempOwner, HWND_TOPMOST, 0, 0, 0, 0,
                 SWP_NOMOVE | SWP_NOSIZE | SWP_SHOWWINDOW);
    SetForegroundWindow(tempOwner);
  }

  std::vector<std::wstring> pickedFiles;
  std::wstring pickedFolder;

  ComPtr<IFileOpenDialog> fileDialog;
  HRESULT dlgHr = CoCreateInstance(CLSID_FileOpenDialog, nullptr,
                                   CLSCTX_INPROC_SERVER,
                                   IID_PPV_ARGS(&fileDialog));
  if (SUCCEEDED(dlgHr) && fileDialog.Get()) {
    DWORD options = 0;
    if (SUCCEEDED(fileDialog->GetOptions(&options))) {
      fileDialog->SetOptions(options | FOS_FORCEFILESYSTEM | FOS_FILEMUSTEXIST |
                             FOS_PATHMUSTEXIST | FOS_NOCHANGEDIR |
                             FOS_ALLOWMULTISELECT);
    }

    static const COMDLG_FILTERSPEC kFilters[] = {
        {L"Video files (*.mp4;*.m4v;*.mov;*.wmv;*.webm)",
         L"*.mp4;*.m4v;*.mov;*.wmv;*.webm"},
        {L"All files (*.*)", L"*.*"},
    };
    fileDialog->SetFileTypes(ARRAYSIZE(kFilters), kFilters);
    fileDialog->SetFileTypeIndex(1);
    fileDialog->SetTitle(L"Pick video(s) or a folder for your wallpaper");

    std::wstring currentSetting = GetVideoPathSetting();
    if (!currentSetting.empty()) {
      DWORD attrs = GetFileAttributesW(currentSetting.c_str());
      std::wstring initialFolder;
      if (attrs != INVALID_FILE_ATTRIBUTES && (attrs & FILE_ATTRIBUTE_DIRECTORY)) {
        initialFolder = currentSetting;
      } else {
        size_t sep = currentSetting.find_last_of(L"\\/");
        if (sep != std::wstring::npos) {
          initialFolder = (sep == 2 && currentSetting[1] == L':')
                              ? currentSetting.substr(0, 3)
                              : currentSetting.substr(0, sep);
        }
      }
      if (!initialFolder.empty()) {
        ComPtr<IShellItem> folderItem;
        if (SUCCEEDED(SHCreateItemFromParsingName(
                initialFolder.c_str(), nullptr, IID_PPV_ARGS(&folderItem))) &&
            folderItem.Get()) {
          fileDialog->SetFolder(folderItem.Get());
        }
      }
    }

    ComPtr<IFileDialogCustomize> customize;
    if (SUCCEEDED(fileDialog->QueryInterface(IID_PPV_ARGS(&customize))) &&
        customize.Get()) {
      customize->AddPushButton(kSelectFolderButtonId, L"Select This Folder");
    }

    PickerDialogEvents *rawEvents = new PickerDialogEvents();
    ComPtr<PickerDialogEvents> events(rawEvents);
    rawEvents->Release();
    DWORD cookie = 0;
    bool advised =
        SUCCEEDED(fileDialog->Advise(static_cast<IFileDialogEvents *>(events.Get()),
                                     &cookie));

    HRESULT showHr = S_OK;
    if (WaitForSingleObject(g_shutdownEvent, 0) != WAIT_OBJECT_0) {
      showHr = fileDialog->Show(tempOwner ? tempOwner : ownerWnd);
    }
    if (advised) {
      fileDialog->Unadvise(cookie);
    }

    if (WaitForSingleObject(g_shutdownEvent, 0) != WAIT_OBJECT_0) {
      if (!events->selectedFolderPath.empty()) {
        pickedFolder = events->selectedFolderPath;
      } else if (SUCCEEDED(showHr)) {
        ComPtr<IShellItemArray> results;
        if (SUCCEEDED(fileDialog->GetResults(&results)) && results.Get()) {
          DWORD count = 0;
          if (SUCCEEDED(results->GetCount(&count))) {
            for (DWORD i = 0; i < count; ++i) {
              ComPtr<IShellItem> item;
              if (SUCCEEDED(results->GetItemAt(i, &item)) && item.Get()) {
                PWSTR path = nullptr;
                if (SUCCEEDED(item->GetDisplayName(SIGDN_FILESYSPATH, &path)) &&
                    path) {
                  pickedFiles.emplace_back(path);
                  CoTaskMemFree(path);
                }
              }
            }
          }
        }
      }
    }
  } else {
    wchar_t fileBuffer[32768] = {};
    OPENFILENAMEW ofn = {};
    ofn.lStructSize = sizeof(ofn);
    ofn.hwndOwner = tempOwner ? tempOwner : ownerWnd;
    ofn.lpstrFilter =
        L"Video files (*.mp4;*.m4v;*.mov;*.wmv;*.webm)\0*.mp4;*.m4v;*.mov;*.wmv;*.webm\0All files (*.*)\0*.*\0";
    ofn.lpstrFile = fileBuffer;
    ofn.nMaxFile = ARRAYSIZE(fileBuffer);
    ofn.lpstrTitle = L"Pick a video for your wallpaper";
    ofn.Flags = OFN_FILEMUSTEXIST | OFN_PATHMUSTEXIST | OFN_NOCHANGEDIR;

    if (WaitForSingleObject(g_shutdownEvent, 0) != WAIT_OBJECT_0 &&
        GetOpenFileNameW(&ofn)) {
      pickedFiles.emplace_back(fileBuffer);
    }
  }

  if (tempOwner)
    DestroyWindow(tempOwner);

  if ((!pickedFolder.empty() || !pickedFiles.empty()) &&
      WaitForSingleObject(g_shutdownEvent, 0) != WAIT_OBJECT_0) {
    if (!pickedFolder.empty()) {
      Wh_Log(L"FilePickerThreadProc: picked folder %s", pickedFolder.c_str());
      EnterCriticalSection(&g_pathLock);
      g_videoPath = pickedFolder;
      g_playlistPaths.clear();
      LeaveCriticalSection(&g_pathLock);

      Wh_SetStringValue(L"LastPickedVideoPath", pickedFolder.c_str());
      SaveStoredPlaylist({});
      Wh_SetStringValue(L"LastCycledVideoPath", L"");
    } else if (pickedFiles.size() == 1) {
      Wh_Log(L"FilePickerThreadProc: picked file %s", pickedFiles[0].c_str());
      EnterCriticalSection(&g_pathLock);
      g_videoPath = pickedFiles[0];
      g_playlistPaths.clear();
      LeaveCriticalSection(&g_pathLock);

      Wh_SetStringValue(L"LastPickedVideoPath", pickedFiles[0].c_str());
      SaveStoredPlaylist({});
      Wh_SetStringValue(L"LastCycledVideoPath", pickedFiles[0].c_str());
    } else {
      Wh_Log(L"FilePickerThreadProc: picked %zu files (first=%s)",
             pickedFiles.size(), pickedFiles[0].c_str());
      EnterCriticalSection(&g_pathLock);
      g_videoPath = pickedFiles[0];
      g_playlistPaths = pickedFiles;
      LeaveCriticalSection(&g_pathLock);

      Wh_SetStringValue(L"LastPickedVideoPath", pickedFiles[0].c_str());
      SaveStoredPlaylist(pickedFiles);
      Wh_SetStringValue(L"LastCycledVideoPath", pickedFiles[0].c_str());
    }
    g_consecutiveSourceFailures.store(0, std::memory_order_relaxed);
    g_mfErrorRecoveryCount.store(0, std::memory_order_relaxed);

    if (ownerWnd && IsWindow(ownerWnd) &&
        WaitForSingleObject(g_shutdownEvent, 0) != WAIT_OBJECT_0) {
      PostMessageW(ownerWnd, kMsgReloadSource, 0, 0);
    }
  }
  CoUninitialize();
  return 0;
}

void PickAndLoadVideoViaDialogAsync(HWND ownerWnd) {
  if (WaitForSingleObject(g_shutdownEvent, 0) == WAIT_OBJECT_0)
    return;
  if (g_pickerThread) {
    if (WaitForSingleObject(g_pickerThread, 0) != WAIT_OBJECT_0)
      return;
    CloseHandle(g_pickerThread);
    g_pickerThread = nullptr;
  }
  g_pickerThread = CreateThread(nullptr, 0, FilePickerThreadProc,
                                (LPVOID)ownerWnd, 0, &g_pickerThreadId);
}

BOOL CALLBACK ClosePickerDialog(HWND hwnd, LPARAM) {
  wchar_t className[32];
  if (GetClassNameW(hwnd, className, ARRAYSIZE(className)) &&
      wcscmp(className, L"#32770") == 0) {
    PostMessageW(hwnd, WM_CLOSE, 0, 0);
  }
  return TRUE;
}

void ReloadWallpaperSource() {
  if (!g_player)
    return;
  Profiler::RecordEvent(L"Reload");
  std::wstring path;
  if (!ResolveVideoSource(path)) {
    g_sourceRetryAttempts++;
    UINT delayMs = ComputeBackoffDelayMs(g_sourceRetryAttempts);
    Wh_Log(L"ReloadWallpaperSource: could not resolve a video source (attempt %d, retry in %u ms)",
           g_sourceRetryAttempts, (unsigned)delayMs);
    if (g_wallpaperWnd && IsWindowVisible(g_wallpaperWnd)) {
      ShowWindow(g_wallpaperWnd, SW_HIDE);
    }
    if (g_wallpaperWnd)
      SetTimer(g_wallpaperWnd, kSourceRetryTimerId, delayMs, nullptr);
    return;
  }
  if (!g_player->Load(path)) {
    g_sourceRetryAttempts++;
    UINT delayMs = ComputeBackoffDelayMs(g_sourceRetryAttempts);
    Wh_Log(L"ReloadWallpaperSource: player load/recover failed (attempt %d, retry in %u ms)",
           g_sourceRetryAttempts, (unsigned)delayMs);
    if (g_wallpaperWnd && IsWindowVisible(g_wallpaperWnd)) {
      ShowWindow(g_wallpaperWnd, SW_HIDE);
    }
    if (g_wallpaperWnd)
      SetTimer(g_wallpaperWnd, kSourceRetryTimerId, delayMs, nullptr);
    return;
  }
  g_sourceRetryAttempts = 0;
  if (g_wallpaperWnd) {
    KillTimer(g_wallpaperWnd, kSourceRetryTimerId);
  }
  UpdateAutoCycleState();
}

// ---------------------------------------------------------------------------
// Mod lifecycle
// ---------------------------------------------------------------------------

HANDLE g_thread = nullptr;
DWORD g_threadId = 0;
HANDLE g_messageQueueReadyEvent = nullptr;
HMODULE g_modInstance = nullptr;
bool g_mfStarted = false;
bool g_comInitialized = false;

std::mutex g_vfsMutex;
[[clang::no_destroy]] std::optional<std::unordered_map<HKEY, std::wstring>>
    g_vfsKeyPaths;
[[clang::no_destroy]] std::optional<std::unordered_set<HKEY>>
    g_vfsFakeHandles;

std::wstring ToLowerASCII(std::wstring_view sv) {
  std::wstring out(sv);
  for (wchar_t &ch : out) {
    if (ch >= L'A' && ch <= L'Z') {
      ch = static_cast<wchar_t>(ch - L'A' + L'a');
    }
  }
  return out;
}

void TrimTrailingBackslashes(std::wstring &s) {
  while (!s.empty() && s.back() == L'\\') {
    s.pop_back();
  }
}

bool ContainsRelevantVfsKeyword(const std::wstring &lower) {
  return lower == L"hkey_current_user\\software" ||
         lower == L"hkey_current_user\\software\\classes" ||
         lower.find(L"systemfileassociations") != std::wstring::npos;
}

enum class VfsNode { None, ExtRoot, ShellParent, Verb, Command };

VfsNode ClassifyVfsPath(std::wstring path) {
  TrimTrailingBackslashes(path);
  std::wstring lower = ToLowerASCII(path);

  constexpr const wchar_t *kPrefixes[] = {
      L"hkey_classes_root\\systemfileassociations\\",
      L"hkey_current_user\\software\\classes\\systemfileassociations\\",
  };
  std::wstring rel;
  bool matchedPrefix = false;
  for (const wchar_t *prefix : kPrefixes) {
    size_t plen = wcslen(prefix);
    if (lower.size() > plen && lower.compare(0, plen, prefix) == 0) {
      rel = lower.substr(plen);
      matchedPrefix = true;
      break;
    }
  }
  if (!matchedPrefix)
    return VfsNode::None;

  for (const wchar_t *ext : kSupportedVideoExts) {
    if (rel == ext)
      return VfsNode::ExtRoot;
    std::wstring extShell = std::wstring(ext) + L"\\shell";
    if (rel == extShell)
      return VfsNode::ShellParent;
    std::wstring extVerb = extShell + L"\\livevideowallpaper";
    if (rel == extVerb)
      return VfsNode::Verb;
    if (rel == extVerb + L"\\command")
      return VfsNode::Command;
  }
  return VfsNode::None;
}

std::wstring BuildContextMenuPrefix(bool quoted) {
  wchar_t sysDir[MAX_PATH] = {};
  UINT sysLen = GetSystemDirectoryW(sysDir, ARRAYSIZE(sysDir));
  std::wstring exe = (sysLen > 0 && sysLen < ARRAYSIZE(sysDir))
                         ? (std::wstring(sysDir) + L"\\rundll32.exe")
                         : L"C:\\Windows\\System32\\rundll32.exe";
  std::wstring out;
  if (quoted) {
    out = L"\"" + exe + L"\"";
  } else {
    out = exe;
  }
  out += L" user32.dll,GetDesktopWindow ";
  out += kContextMenuMarker;
  return out;
}

bool IsPredefinedHKey(HKEY hKey) {
  ULONG_PTR v = reinterpret_cast<ULONG_PTR>(hKey);
  ULONG_PTR base = reinterpret_cast<ULONG_PTR>(HKEY_CLASSES_ROOT);
  return v >= base && v <= base + 0xFFu;
}

std::wstring GetTrackedVfsPath(HKEY hKey) {
  if (!hKey)
    return L"";
  if (hKey == HKEY_CLASSES_ROOT)
    return L"HKEY_CLASSES_ROOT";
  if (hKey == HKEY_CURRENT_USER)
    return L"HKEY_CURRENT_USER";
  if (IsPredefinedHKey(hKey))
    return L"";

  std::lock_guard<std::mutex> lock(g_vfsMutex);
  if (!g_vfsKeyPaths)
    return L"";
  auto it = g_vfsKeyPaths->find(hKey);
  return (it != g_vfsKeyPaths->end()) ? it->second : L"";
}

void TrackVfsKey(HKEY hKey, std::wstring path) {
  if (!hKey || IsPredefinedHKey(hKey))
    return;
  TrimTrailingBackslashes(path);
  std::lock_guard<std::mutex> lock(g_vfsMutex);
  if (!g_vfsKeyPaths)
    return;
  if (!ContainsRelevantVfsKeyword(ToLowerASCII(path))) {
    g_vfsKeyPaths->erase(hKey);
    return;
  }
  (*g_vfsKeyPaths)[hKey] = std::move(path);
}

void UntrackVfsKey(HKEY hKey) {
  if (!hKey || IsPredefinedHKey(hKey))
    return;
  std::lock_guard<std::mutex> lock(g_vfsMutex);
  if (g_vfsKeyPaths) {
    g_vfsKeyPaths->erase(hKey);
  }
}

HKEY CreateFakeVfsHandle(std::wstring path) {
  TrimTrailingBackslashes(path);
  int *dummy = new int(1);
  HKEY fake = reinterpret_cast<HKEY>(dummy);
  std::lock_guard<std::mutex> lock(g_vfsMutex);
  if (g_vfsKeyPaths && g_vfsFakeHandles) {
    (*g_vfsKeyPaths)[fake] = std::move(path);
    g_vfsFakeHandles->insert(fake);
    return fake;
  }
  delete dummy;
  return nullptr;
}

bool IsFakeVfsHandle(HKEY hKey) {
  if (!hKey || IsPredefinedHKey(hKey))
    return false;
  std::lock_guard<std::mutex> lock(g_vfsMutex);
  return g_vfsFakeHandles && g_vfsFakeHandles->count(hKey) > 0;
}

void FreeFakeVfsHandle(HKEY hKey) {
  std::lock_guard<std::mutex> lock(g_vfsMutex);
  if (g_vfsFakeHandles && g_vfsFakeHandles->erase(hKey) > 0) {
    if (g_vfsKeyPaths) {
      g_vfsKeyPaths->erase(hKey);
    }
    delete reinterpret_cast<int *>(hKey);
  }
}

bool GetVfsChildSubKeyName(VfsNode node, DWORD index, std::wstring &outName) {
  if (index != 0)
    return false;
  switch (node) {
  case VfsNode::ExtRoot:
    outName = L"shell";
    return true;
  case VfsNode::ShellParent:
    outName = kContextMenuVerbName;
    return true;
  case VfsNode::Verb:
    outName = L"command";
    return true;
  default:
    return false;
  }
}

LSTATUS ProvideVfsStringValue(LPDWORD lpType, LPBYTE lpData, LPDWORD lpcbData,
                              const std::wstring &str) {
  if (lpType)
    *lpType = REG_SZ;
  DWORD requiredBytes = static_cast<DWORD>((str.size() + 1) * sizeof(wchar_t));
  if (!lpData) {
    if (lpcbData)
      *lpcbData = requiredBytes;
    return ERROR_SUCCESS;
  }
  if (!lpcbData)
    return ERROR_INVALID_PARAMETER;
  if (*lpcbData < requiredBytes) {
    *lpcbData = requiredBytes;
    return ERROR_MORE_DATA;
  }
  memcpy(lpData, str.c_str(), requiredBytes);
  *lpcbData = requiredBytes;
  return ERROR_SUCCESS;
}

bool TryProvideVfsValue(const std::wstring &path, LPCWSTR lpValueName,
                        LPDWORD lpType, LPBYTE lpData, LPDWORD lpcbData,
                        LSTATUS &outStatus) {
  if (!g_contextMenuEnabled.load(std::memory_order_relaxed))
    return false;
  VfsNode node = ClassifyVfsPath(path);
  if (node != VfsNode::Verb && node != VfsNode::Command)
    return false;

  std::wstring valName = lpValueName ? lpValueName : L"";
  if (node == VfsNode::Verb) {
    if (valName.empty() || _wcsicmp(valName.c_str(), L"MUIVerb") == 0) {
      outStatus = ProvideVfsStringValue(lpType, lpData, lpcbData,
                                        L"Set as live wallpaper");
      return true;
    }
    return false;
  }
  if (valName.empty()) {
    std::wstring cmd = BuildContextMenuPrefix(true) + L" \"%1\"";
    outStatus = ProvideVfsStringValue(lpType, lpData, lpcbData, cmd);
    return true;
  }
  return false;
}

using RegOpenKeyExW_t = decltype(&RegOpenKeyExW);
using RegOpenKeyW_t = decltype(&RegOpenKeyW);
using RegCloseKey_t = decltype(&RegCloseKey);
using RegQueryValueExW_t = decltype(&RegQueryValueExW);
using RegGetValueW_t = decltype(&RegGetValueW);
using RegEnumKeyExW_t = decltype(&RegEnumKeyExW);
using RegEnumKeyW_t = decltype(&RegEnumKeyW);
using RegQueryInfoKeyW_t = decltype(&RegQueryInfoKeyW);

RegOpenKeyExW_t RegOpenKeyExWOriginal = nullptr;
RegOpenKeyW_t RegOpenKeyWOriginal = nullptr;
RegCloseKey_t RegCloseKeyOriginal = nullptr;
RegQueryValueExW_t RegQueryValueExWOriginal = nullptr;
RegGetValueW_t RegGetValueWOriginal = nullptr;
RegEnumKeyExW_t RegEnumKeyExWOriginal = nullptr;
RegEnumKeyW_t RegEnumKeyWOriginal = nullptr;
RegQueryInfoKeyW_t RegQueryInfoKeyWOriginal = nullptr;

LSTATUS WINAPI RegOpenKeyExWHook(HKEY hKey, LPCWSTR lpSubKey, DWORD ulOptions,
                                 REGSAM samDesired, PHKEY phkResult) {
  std::wstring parentPath;
  bool parentIsFake = false;
  {
    std::lock_guard<std::mutex> lock(g_vfsMutex);
    parentIsFake = !IsPredefinedHKey(hKey) && g_vfsFakeHandles &&
                   g_vfsFakeHandles->count(hKey) > 0;
    if (parentIsFake && g_vfsKeyPaths) {
      auto it = g_vfsKeyPaths->find(hKey);
      if (it != g_vfsKeyPaths->end())
        parentPath = it->second;
    }
  }

  if (parentIsFake) {
    std::wstring fullPath = parentPath;
    if (lpSubKey && *lpSubKey) {
      if (!fullPath.empty())
        fullPath += L"\\";
      fullPath += lpSubKey;
    }
    if (g_contextMenuEnabled.load(std::memory_order_relaxed) &&
        ClassifyVfsPath(fullPath) != VfsNode::None) {
      if (phkResult)
        *phkResult = CreateFakeVfsHandle(fullPath);
      return ERROR_SUCCESS;
    }
    return ERROR_FILE_NOT_FOUND;
  }

  LSTATUS status =
      RegOpenKeyExWOriginal(hKey, lpSubKey, ulOptions, samDesired, phkResult);
  std::wstring basePath = GetTrackedVfsPath(hKey);
  if (!basePath.empty()) {
    std::wstring fullPath = basePath;
    if (lpSubKey && *lpSubKey) {
      if (!fullPath.empty())
        fullPath += L"\\";
      fullPath += lpSubKey;
    }
    if (status == ERROR_SUCCESS && phkResult && *phkResult) {
      TrackVfsKey(*phkResult, fullPath);
    } else if ((status == ERROR_FILE_NOT_FOUND ||
                status == ERROR_PATH_NOT_FOUND) &&
               phkResult &&
               g_contextMenuEnabled.load(std::memory_order_relaxed) &&
               ClassifyVfsPath(fullPath) != VfsNode::None) {
      *phkResult = CreateFakeVfsHandle(fullPath);
      return ERROR_SUCCESS;
    }
  }
  return status;
}

LSTATUS WINAPI RegOpenKeyWHook(HKEY hKey, LPCWSTR lpSubKey, PHKEY phkResult) {
  if (IsFakeVfsHandle(hKey)) {
    return RegOpenKeyExWHook(hKey, lpSubKey, 0, MAXIMUM_ALLOWED, phkResult);
  }
  if (!RegOpenKeyWOriginal) {
    return RegOpenKeyExWHook(hKey, lpSubKey, 0, MAXIMUM_ALLOWED, phkResult);
  }

  LSTATUS status = RegOpenKeyWOriginal(hKey, lpSubKey, phkResult);
  std::wstring basePath = GetTrackedVfsPath(hKey);
  if (!basePath.empty()) {
    std::wstring fullPath = basePath;
    if (lpSubKey && *lpSubKey) {
      if (!fullPath.empty())
        fullPath += L"\\";
      fullPath += lpSubKey;
    }
    if (status == ERROR_SUCCESS && phkResult && *phkResult &&
        *phkResult != hKey) {
      TrackVfsKey(*phkResult, fullPath);
    } else if ((status == ERROR_FILE_NOT_FOUND ||
                status == ERROR_PATH_NOT_FOUND) &&
               phkResult &&
               g_contextMenuEnabled.load(std::memory_order_relaxed) &&
               ClassifyVfsPath(fullPath) != VfsNode::None) {
      *phkResult = CreateFakeVfsHandle(fullPath);
      return ERROR_SUCCESS;
    }
  }
  return status;
}

LSTATUS WINAPI RegCloseKeyHook(HKEY hKey) {
  if (IsFakeVfsHandle(hKey)) {
    FreeFakeVfsHandle(hKey);
    return ERROR_SUCCESS;
  }
  UntrackVfsKey(hKey);
  return RegCloseKeyOriginal(hKey);
}

LSTATUS WINAPI RegQueryValueExWHook(HKEY hKey, LPCWSTR lpValueName,
                                    LPDWORD lpReserved, LPDWORD lpType,
                                    LPBYTE lpData, LPDWORD lpcbData) {
  std::wstring path = GetTrackedVfsPath(hKey);
  if (!path.empty()) {
    LSTATUS outStatus = ERROR_FILE_NOT_FOUND;
    if (TryProvideVfsValue(path, lpValueName, lpType, lpData, lpcbData,
                           outStatus)) {
      return outStatus;
    }
  }
  if (IsFakeVfsHandle(hKey))
    return ERROR_FILE_NOT_FOUND;
  return RegQueryValueExWOriginal(hKey, lpValueName, lpReserved, lpType, lpData,
                                  lpcbData);
}

LSTATUS WINAPI RegGetValueWHook(HKEY hkey, LPCWSTR lpSubKey, LPCWSTR lpValue,
                                DWORD dwFlags, LPDWORD pdwType, PVOID pvData,
                                LPDWORD pcbData) {
  bool isFake = IsFakeVfsHandle(hkey);
  std::wstring path = GetTrackedVfsPath(hkey);
  if (!path.empty()) {
    if (lpSubKey && *lpSubKey) {
      path += L"\\";
      path += lpSubKey;
    }
    LSTATUS outStatus = ERROR_FILE_NOT_FOUND;
    if (TryProvideVfsValue(path, lpValue, pdwType,
                           static_cast<LPBYTE>(pvData), pcbData, outStatus)) {
      DWORD typeMask = dwFlags & 0xFFFFu;
      if (typeMask != 0 && !(typeMask & (RRF_RT_REG_SZ | RRF_RT_REG_EXPAND_SZ))) {
        return ERROR_UNSUPPORTED_TYPE;
      }
      return outStatus;
    }
  }
  if (isFake)
    return ERROR_FILE_NOT_FOUND;
  return RegGetValueWOriginal(hkey, lpSubKey, lpValue, dwFlags, pdwType,
                              pvData, pcbData);
}

LSTATUS WriteVfsEnumName(LPCWSTR name, LPWSTR lpName, LPDWORD lpcchName,
                         PFILETIME lpftLastWriteTime) {
  size_t len = wcslen(name);
  if (lpcchName) {
    if (lpName && *lpcchName < len + 1) {
      *lpcchName = static_cast<DWORD>(len + 1);
      return ERROR_MORE_DATA;
    }
    if (lpName)
      wcscpy_s(lpName, *lpcchName, name);
    *lpcchName = static_cast<DWORD>(len);
  } else if (lpName) {
    return ERROR_INVALID_PARAMETER;
  }
  if (lpftLastWriteTime)
    GetSystemTimeAsFileTime(lpftLastWriteTime);
  return ERROR_SUCCESS;
}

void InspectRealSubKeys(HKEY hKey, LPCWSTR targetName, DWORD &outRealCount,
                        bool &outHasTarget) {
  outRealCount = 0;
  outHasTarget = false;
  wchar_t tmpBuf[256];
  while (true) {
    DWORD tmpCch = ARRAYSIZE(tmpBuf);
    LSTATUS rc = RegEnumKeyExWOriginal(hKey, outRealCount, tmpBuf, &tmpCch,
                                       nullptr, nullptr, nullptr, nullptr);
    if (rc != ERROR_SUCCESS)
      break;
    if (targetName && _wcsicmp(tmpBuf, targetName) == 0)
      outHasTarget = true;
    outRealCount++;
  }
}

LSTATUS WINAPI RegEnumKeyExWHook(HKEY hKey, DWORD dwIndex, LPWSTR lpName,
                                 LPDWORD lpcchName, LPDWORD lpReserved,
                                 LPWSTR lpClass, LPDWORD lpcchClass,
                                 PFILETIME lpftLastWriteTime) {
  if (IsFakeVfsHandle(hKey)) {
    VfsNode node = ClassifyVfsPath(GetTrackedVfsPath(hKey));
    std::wstring subName;
    if (!g_contextMenuEnabled.load(std::memory_order_relaxed) ||
        !GetVfsChildSubKeyName(node, dwIndex, subName)) {
      return ERROR_NO_MORE_ITEMS;
    }
    return WriteVfsEnumName(subName.c_str(), lpName, lpcchName,
                            lpftLastWriteTime);
  }

  LSTATUS status = RegEnumKeyExWOriginal(hKey, dwIndex, lpName, lpcchName,
                                         lpReserved, lpClass, lpcchClass,
                                         lpftLastWriteTime);
  if (status == ERROR_NO_MORE_ITEMS &&
      g_contextMenuEnabled.load(std::memory_order_relaxed)) {
    std::wstring path = GetTrackedVfsPath(hKey);
    VfsNode node = ClassifyVfsPath(path);
    std::wstring targetSubKey;
    if (GetVfsChildSubKeyName(node, 0, targetSubKey)) {
      DWORD realCount = 0;
      bool alreadyExists = false;
      InspectRealSubKeys(hKey, targetSubKey.c_str(), realCount, alreadyExists);
      if (!alreadyExists && dwIndex == realCount) {
        return WriteVfsEnumName(targetSubKey.c_str(), lpName, lpcchName,
                                lpftLastWriteTime);
      }
    }
  }
  return status;
}

LSTATUS WINAPI RegEnumKeyWHook(HKEY hKey, DWORD dwIndex, LPWSTR lpName,
                               DWORD cchName) {
  if (IsFakeVfsHandle(hKey)) {
    VfsNode node = ClassifyVfsPath(GetTrackedVfsPath(hKey));
    std::wstring subName;
    if (!g_contextMenuEnabled.load(std::memory_order_relaxed) ||
        !GetVfsChildSubKeyName(node, dwIndex, subName)) {
      return ERROR_NO_MORE_ITEMS;
    }
    if (!lpName || cchName <= subName.size())
      return ERROR_MORE_DATA;
    wcscpy_s(lpName, cchName, subName.c_str());
    return ERROR_SUCCESS;
  }

  LSTATUS status = RegEnumKeyWOriginal(hKey, dwIndex, lpName, cchName);
  if (status == ERROR_NO_MORE_ITEMS &&
      g_contextMenuEnabled.load(std::memory_order_relaxed)) {
    VfsNode node = ClassifyVfsPath(GetTrackedVfsPath(hKey));
    std::wstring targetSubKey;
    if (GetVfsChildSubKeyName(node, 0, targetSubKey)) {
      DWORD realCount = 0;
      bool alreadyExists = false;
      InspectRealSubKeys(hKey, targetSubKey.c_str(), realCount, alreadyExists);
      if (!alreadyExists && dwIndex == realCount) {
        if (!lpName || cchName <= targetSubKey.size())
          return ERROR_MORE_DATA;
        wcscpy_s(lpName, cchName, targetSubKey.c_str());
        return ERROR_SUCCESS;
      }
    }
  }
  return status;
}

LSTATUS WINAPI RegQueryInfoKeyWHook(
    HKEY hKey, LPWSTR lpClass, LPDWORD lpcchClass, LPDWORD lpReserved,
    LPDWORD lpcSubKeys, LPDWORD lpcbMaxSubKeyLen, LPDWORD lpcbMaxClassLen,
    LPDWORD lpcValues, LPDWORD lpcbMaxValueNameLen, LPDWORD lpcbMaxValueLen,
    LPDWORD lpcbSecurityDescriptor, PFILETIME lpftLastWriteTime) {
  if (IsFakeVfsHandle(hKey)) {
    VfsNode node = ClassifyVfsPath(GetTrackedVfsPath(hKey));
    if (!g_contextMenuEnabled.load(std::memory_order_relaxed) ||
        node == VfsNode::None) {
      return ERROR_FILE_NOT_FOUND;
    }
    std::wstring child;
    bool hasSub = GetVfsChildSubKeyName(node, 0, child);
    if (lpcchClass)
      *lpcchClass = 0;
    if (lpClass && lpcchClass)
      lpClass[0] = L'\0';
    if (lpcSubKeys)
      *lpcSubKeys = hasSub ? 1u : 0u;
    if (lpcbMaxSubKeyLen)
      *lpcbMaxSubKeyLen = hasSub ? static_cast<DWORD>(child.size()) : 0u;
    if (lpcbMaxClassLen)
      *lpcbMaxClassLen = 0;
    bool hasVal = (node == VfsNode::Verb || node == VfsNode::Command);
    if (lpcValues)
      *lpcValues = hasVal ? 1u : 0u;
    if (lpcbMaxValueNameLen)
      *lpcbMaxValueNameLen = (node == VfsNode::Verb) ? 7u : 0u;
    if (lpcbMaxValueLen)
      *lpcbMaxValueLen =
          hasVal ? static_cast<DWORD>((MAX_PATH + 128) * sizeof(wchar_t)) : 0u;
    if (lpcbSecurityDescriptor)
      *lpcbSecurityDescriptor = 0;
    if (lpftLastWriteTime)
      GetSystemTimeAsFileTime(lpftLastWriteTime);
    return ERROR_SUCCESS;
  }

  LSTATUS status = RegQueryInfoKeyWOriginal(
      hKey, lpClass, lpcchClass, lpReserved, lpcSubKeys, lpcbMaxSubKeyLen,
      lpcbMaxClassLen, lpcValues, lpcbMaxValueNameLen, lpcbMaxValueLen,
      lpcbSecurityDescriptor, lpftLastWriteTime);
  if (status == ERROR_SUCCESS &&
      g_contextMenuEnabled.load(std::memory_order_relaxed)) {
    VfsNode node = ClassifyVfsPath(GetTrackedVfsPath(hKey));
    std::wstring targetSubKey;
    if (GetVfsChildSubKeyName(node, 0, targetSubKey)) {
      DWORD realCount = 0;
      bool alreadyExists = false;
      InspectRealSubKeys(hKey, targetSubKey.c_str(), realCount, alreadyExists);
      if (!alreadyExists) {
        if (lpcSubKeys)
          *lpcSubKeys = realCount + 1;
        if (lpcbMaxSubKeyLen && *lpcbMaxSubKeyLen < targetSubKey.size())
          *lpcbMaxSubKeyLen = static_cast<DWORD>(targetSubKey.size());
      }
    }
  }
  return status;
}

bool ExtractPathFromContextMenuCommand(LPCWSTR cmdLine, std::wstring &outPath) {
  if (!cmdLine)
    return false;
  while (*cmdLine == L' ' || *cmdLine == L'\t')
    ++cmdLine;

  std::wstring quotedPrefix = BuildContextMenuPrefix(true);
  std::wstring unquotedPrefix = BuildContextMenuPrefix(false);
  const wchar_t *afterMarker = nullptr;
  if (_wcsnicmp(cmdLine, quotedPrefix.c_str(), quotedPrefix.size()) == 0) {
    afterMarker = cmdLine + quotedPrefix.size();
  } else if (_wcsnicmp(cmdLine, unquotedPrefix.c_str(), unquotedPrefix.size()) ==
             0) {
    afterMarker = cmdLine + unquotedPrefix.size();
  } else {
    return false;
  }
  if (*afterMarker != L' ' && *afterMarker != L'\t')
    return false;

  const wchar_t *p = afterMarker;
  while (*p == L' ' || *p == L'\t')
    ++p;
  if (*p == L'\0')
    return false;
  if (*p == L'"') {
    ++p;
    const wchar_t *end = wcschr(p, L'"');
    if (!end || end == p)
      return false;
    outPath.assign(p, end - p);
  } else {
    outPath.assign(p);
    while (!outPath.empty() &&
           (outPath.back() == L' ' || outPath.back() == L'\t')) {
      outPath.pop_back();
    }
  }
  return !outPath.empty();
}

using CreateProcessW_t = BOOL(WINAPI *)(
    LPCWSTR, LPWSTR, LPSECURITY_ATTRIBUTES, LPSECURITY_ATTRIBUTES, BOOL, DWORD,
    LPVOID, LPCWSTR, LPSTARTUPINFOW, LPPROCESS_INFORMATION);
CreateProcessW_t pOriginalCreateProcessW = nullptr;

bool ApplyPickedContextMenuVideo(const std::wstring &pickedPath) {
  DWORD attrs = GetFileAttributesW(pickedPath.c_str());
  if (attrs != INVALID_FILE_ATTRIBUTES && !(attrs & FILE_ATTRIBUTE_DIRECTORY)) {
    Wh_Log(L"Explorer context menu selected video: %s", pickedPath.c_str());
    EnterCriticalSection(&g_pathLock);
    g_videoPath = pickedPath;
    g_playlistPaths.clear();
    LeaveCriticalSection(&g_pathLock);
    Wh_SetStringValue(L"LastPickedVideoPath", pickedPath.c_str());
    SaveStoredPlaylist({});
    Wh_SetStringValue(L"LastCycledVideoPath", pickedPath.c_str());
    g_consecutiveSourceFailures.store(0, std::memory_order_relaxed);
    g_mfErrorRecoveryCount.store(0, std::memory_order_relaxed);
    if (g_threadId) {
      PostThreadMessageW(g_threadId, kMsgReloadSource, 0, 0);
    }
    return true;
  }
  Wh_Log(L"Explorer context menu video missing or invalid: %s",
         pickedPath.c_str());
  return false;
}

LRESULT CALLBACK IpcWndProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam) {
  if (msg == WM_COPYDATA) {
    const auto *cds = reinterpret_cast<const COPYDATASTRUCT *>(lParam);
    if (cds && cds->dwData == kCopyDataSetWallpaperMagic && cds->lpData &&
        cds->cbData >= sizeof(wchar_t) &&
        (cds->cbData % sizeof(wchar_t)) == 0) {
      const wchar_t *raw = static_cast<const wchar_t *>(cds->lpData);
      size_t maxChars = cds->cbData / sizeof(wchar_t);
      size_t len = wcsnlen(raw, maxChars);
      if (len > 0 && len < maxChars) {
        std::wstring pickedPath(raw, len);
        return ApplyPickedContextMenuVideo(pickedPath) ? TRUE : FALSE;
      }
    }
    return FALSE;
  }
  return DefWindowProcW(hwnd, msg, wParam, lParam);
}

bool HandleContextMenuCreateProcess(LPCWSTR lpCommandLine) {
  if (!g_contextMenuEnabled.load(std::memory_order_relaxed) || !lpCommandLine)
    return false;
  std::wstring pickedPath;
  if (!ExtractPathFromContextMenuCommand(lpCommandLine, pickedPath))
    return false;

  if (!g_ownsDesktop.load(std::memory_order_relaxed)) {
    HWND targetWnd = FindWindowExW(HWND_MESSAGE, nullptr, kIpcWindowClassName, nullptr);
    if (targetWnd) {
      COPYDATASTRUCT cds = {};
      cds.dwData = kCopyDataSetWallpaperMagic;
      cds.cbData = static_cast<DWORD>((pickedPath.size() + 1) * sizeof(wchar_t));
      cds.lpData = const_cast<wchar_t *>(pickedPath.c_str());
      SendMessageTimeoutW(targetWnd, WM_COPYDATA, 0,
                          reinterpret_cast<LPARAM>(&cds),
                          SMTO_ABORTIFHUNG | SMTO_NORMAL, 2000, nullptr);
      Wh_Log(L"Explorer context menu forwarded video to desktop IPC window: %s",
             pickedPath.c_str());
    } else {
      Wh_Log(L"Explorer context menu could not locate desktop IPC window");
    }
    return true;
  }

  ApplyPickedContextMenuVideo(pickedPath);
  return true;
}

BOOL WINAPI CreateProcessW_Hook(LPCWSTR lpApplicationName,
                                LPWSTR lpCommandLine,
                                LPSECURITY_ATTRIBUTES lpProcessAttributes,
                                LPSECURITY_ATTRIBUTES lpThreadAttributes,
                                BOOL bInheritHandles,
                                DWORD dwCreationFlags,
                                LPVOID lpEnvironment,
                                LPCWSTR lpCurrentDirectory,
                                LPSTARTUPINFOW lpStartupInfo,
                                LPPROCESS_INFORMATION lpProcessInformation) {
  if (HandleContextMenuCreateProcess(lpCommandLine)) {
    SetLastError(ERROR_CANCELLED);
    return FALSE;
  }
  return pOriginalCreateProcessW(
      lpApplicationName, lpCommandLine, lpProcessAttributes, lpThreadAttributes,
      bInheritHandles, dwCreationFlags, lpEnvironment, lpCurrentDirectory,
      lpStartupInfo, lpProcessInformation);
}

void RegisterConfiguredHotkeys() {
  if (!g_wallpaperWnd)
    return;
  UnregisterHotKey(g_wallpaperWnd, kHotkeyId);
  UnregisterHotKey(g_wallpaperWnd, kVisibilityHotkeyId);
  UnregisterHotKey(g_wallpaperWnd, kProfilerHotkeyId);
  UnregisterHotKey(g_wallpaperWnd, kNextWallpaperHotkeyId);
  UnregisterHotKey(g_wallpaperWnd, kPrevWallpaperHotkeyId);
  if (g_filePickerHotkey.load() &&
      !RegisterHotKey(g_wallpaperWnd, kHotkeyId,
                      MOD_CONTROL | MOD_ALT | MOD_NOREPEAT, 'G')) {
    Wh_Log(L"File picker hotkey Ctrl+Alt+G is unavailable");
  }
  if (g_cycleHotkey.load()) {
    if (!RegisterHotKey(g_wallpaperWnd, kNextWallpaperHotkeyId,
                        MOD_CONTROL | MOD_ALT | MOD_NOREPEAT, VK_RIGHT)) {
      Wh_Log(L"Next wallpaper hotkey Ctrl+Alt+Right is unavailable");
    }
    if (!RegisterHotKey(g_wallpaperWnd, kPrevWallpaperHotkeyId,
                        MOD_CONTROL | MOD_ALT | MOD_NOREPEAT, VK_LEFT)) {
      Wh_Log(L"Previous wallpaper hotkey Ctrl+Alt+Left is unavailable");
    }
  }
  if (g_visibilityHotkey.load() &&
      !RegisterHotKey(g_wallpaperWnd, kVisibilityHotkeyId,
                      MOD_CONTROL | MOD_ALT | MOD_NOREPEAT, 'H')) {
    Wh_Log(L"Visibility hotkey Ctrl+Alt+H is unavailable");
  }
  if (g_profilerHotkey.load() &&
      !RegisterHotKey(g_wallpaperWnd, kProfilerHotkeyId,
                      MOD_CONTROL | MOD_ALT | MOD_NOREPEAT, 'D')) {
    Wh_Log(L"Profiler hotkey Ctrl+Alt+D is unavailable");
  }
}

bool CreateWallpaperWindow() {
  if (WaitForSingleObject(g_shutdownEvent, 0) == WAIT_OBJECT_0)
    return false;

  HWND progman = FindWindowW(L"Progman", nullptr);
  HWND shellWindow = GetShellWindow();
  DWORD shellPid = 0;
  DWORD progmanPid = 0;
  DWORD currentPid = GetCurrentProcessId();
  if (!progman || !shellWindow ||
      !GetWindowThreadProcessId(shellWindow, &shellPid) ||
      !GetWindowThreadProcessId(progman, &progmanPid) ||
      shellPid != currentPid || progmanPid != currentPid) {
    return false;
  }

  HWND classicWorkerW = TryFindClassicWorkerWWithRetries(progman);
  if (WaitForSingleObject(g_shutdownEvent, 0) == WAIT_OBJECT_0)
    return false;
  g_topLevelMode = (classicWorkerW == nullptr);

  int x, y, width, height;
  HWND parentWnd = nullptr;
  DWORD style, exStyle;
  if (g_topLevelMode) {
    RECT vr;
    GetVirtualScreenRect(vr);
    x = vr.left;
    y = vr.top;
    width = vr.right - vr.left;
    height = vr.bottom - vr.top;
    style = WS_POPUP | WS_CLIPSIBLINGS;
    exStyle = WS_EX_TOOLWINDOW | WS_EX_NOACTIVATE | WS_EX_TRANSPARENT;
    Wh_Log(L"CreateWallpaperWindow: using top-level fallback mode");
  } else {
    RECT hostClient = {};
    if (!GetClientRect(classicWorkerW, &hostClient))
      return false;
    x = 0;
    y = 0;
    width = hostClient.right - hostClient.left;
    height = hostClient.bottom - hostClient.top;
    if (width <= 0 || height <= 0) {
      width = GetSystemMetrics(SM_CXVIRTUALSCREEN);
      height = GetSystemMetrics(SM_CYVIRTUALSCREEN);
    }
    parentWnd = classicWorkerW;
    style = WS_CHILD | WS_CLIPSIBLINGS | WS_DISABLED;
    exStyle = WS_EX_TRANSPARENT | WS_EX_NOACTIVATE;
    Wh_Log(L"CreateWallpaperWindow: attaching to WorkerW 0x%p", classicWorkerW);
  }

  g_wallpaperWnd = CreateWindowExW(
      exStyle, kWindowClassName, L"VideoWallpaperEngine", style, x, y,
      width, height, parentWnd, nullptr, g_modInstance, nullptr);
  if (!g_wallpaperWnd) {
    Wh_Log(L"CreateWallpaperWindow: CreateWindowExW failed, error=%lu",
           GetLastError());
    return false;
  }

  if (g_topLevelMode) {
    SetWindowPos(g_wallpaperWnd, HWND_BOTTOM, x, y, width, height,
                 SWP_NOACTIVATE | SWP_HIDEWINDOW);
  } else {
    SetWindowPos(g_wallpaperWnd, nullptr, 0, 0, width, height,
                 SWP_NOZORDER | SWP_NOACTIVATE | SWP_HIDEWINDOW);
    SetWindowPos(g_wallpaperWnd, HWND_BOTTOM, 0, 0, 0, 0,
                 SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE);
  }

  if (!g_player || !g_player->InitD3DAndSwapChain(g_wallpaperWnd, width, height) ||
      !g_player->InitMediaEngine(g_wallpaperWnd)) {
    Wh_Log(L"CreateWallpaperWindow: video player initialization failed");
    if (g_player)
      g_player->Shutdown();
    HWND failedWnd = g_wallpaperWnd;
    DestroyWindow(failedWnd);
    if (g_wallpaperWnd == failedWnd)
      g_wallpaperWnd = nullptr;
    return false;
  }

  SetTimer(g_wallpaperWnd, kZOrderTimerId, 1000, nullptr);
  SetTimer(g_wallpaperWnd, kRenderTimerId,
           VideoPlayer::GetMonitorRefreshIntervalMs(), nullptr);
  SetTimer(g_wallpaperWnd, kOcclusionTimerId, g_occlusionIntervalMs.load(),
           nullptr);
  g_wtsRegistered = (WTSRegisterSessionNotification(
                         g_wallpaperWnd, NOTIFY_FOR_THIS_SESSION) != FALSE);
  if (!g_wtsRegistered) {
    Wh_Log(L"CreateWallpaperWindow: WTSRegisterSessionNotification failed (err=%lu), will retry",
           (unsigned long)GetLastError());
  }
  CheckBatteryState();
  if (g_player) {
    g_player->SetPausedForRemote(GetSystemMetrics(SM_REMOTESESSION) != 0);
  }

  if (!g_hWinEventHook) {
    g_hWinEventHook = SetWinEventHook(
        EVENT_SYSTEM_FOREGROUND, EVENT_SYSTEM_MINIMIZEEND,
        nullptr, WinEventProc, 0, 0,
        WINEVENT_OUTOFCONTEXT | WINEVENT_SKIPOWNPROCESS);
  }

  RegisterConfiguredHotkeys();
  PinBehindTargetWindow();
  ReloadWallpaperSource();
  Wh_Log(L"CreateWallpaperWindow: wallpaper window is ready");
  return true;
}

DWORD WINAPI WallpaperThreadProc(LPVOID) {
  MSG startupMsg;
  PeekMessageW(&startupMsg, nullptr, 0, 0, PM_NOREMOVE);
  SetEvent(g_messageQueueReadyEvent);

  HWND progman = nullptr;
  DWORD currentPid = GetCurrentProcessId();
  int foreignShellChecks = 0;
  for (;;) {
    if (WaitForSingleObject(g_shutdownEvent, 0) == WAIT_OBJECT_0)
      break;
    HWND shellWindow = GetShellWindow();
    if (shellWindow) {
      DWORD shellPid = 0;
      GetWindowThreadProcessId(shellWindow, &shellPid);
      if (shellPid != currentPid) {
        // During an Explorer restart or cold-login handoff, the previous shell
        // may briefly still own GetShellWindow(). Wait up to 5s before exiting.
        if (++foreignShellChecks >= 10) {
          Wh_Log(L"WallpaperThreadProc: this Explorer process does not own the desktop; stopping this instance");
          progman = nullptr;
          break;
        }
        if (WaitForSingleObject(g_shutdownEvent, 500) == WAIT_OBJECT_0)
          break;
        continue;
      }
      foreignShellChecks = 0;
    }
    progman = FindWindowW(L"Progman", nullptr);
    DWORD progmanPid = 0;
    if (progman && shellWindow &&
        GetWindowThreadProcessId(progman, &progmanPid) &&
        progmanPid == currentPid) {
      break;
    }
    progman = nullptr;
    if (WaitForSingleObject(g_shutdownEvent, 500) == WAIT_OBJECT_0)
      break;
  }
  if (!progman) {
    Wh_Log(L"WallpaperThreadProc: desktop is unavailable or owned by another Explorer process");
    return 0;
  }

  // On cold boot, Progman can exist briefly before Explorer creates
  // SHELLDLL_DefView. Give it up to 5s so WorkerW spawning attaches cleanly
  // instead of prematurely falling back to top-level mode.
  for (int i = 0; i < 10 && !HasDesktopDefView(progman); ++i) {
    if (WaitForSingleObject(g_shutdownEvent, 500) == WAIT_OBJECT_0)
      return 0;
  }

  g_ownsDesktop = true;

  while (WaitForSingleObject(g_shutdownEvent, 0) != WAIT_OBJECT_0) {
    HRESULT comHr = CoInitializeEx(nullptr, COINIT_APARTMENTTHREADED);
    g_comInitialized = SUCCEEDED(comHr);
    if (g_comInitialized)
      break;
    Wh_Log(L"WallpaperThreadProc: CoInitializeEx failed, retrying in 5s, hr=0x%08lX",
           (unsigned long)comHr);
    if (WaitForSingleObject(g_shutdownEvent, 5000) == WAIT_OBJECT_0)
      return 0;
  }
  if (!g_comInitialized)
    return 0;

  while (WaitForSingleObject(g_shutdownEvent, 0) != WAIT_OBJECT_0) {
    HRESULT mfHr = MFStartup(MF_VERSION, MFSTARTUP_FULL);
    g_mfStarted = SUCCEEDED(mfHr);
    if (g_mfStarted)
      break;
    Wh_Log(L"WallpaperThreadProc: MFStartup failed, retrying in 5s, hr=0x%08lX",
           (unsigned long)mfHr);
    if (WaitForSingleObject(g_shutdownEvent, 5000) == WAIT_OBJECT_0) {
      CoUninitialize();
      g_comInitialized = false;
      return 0;
    }
  }
  if (!g_mfStarted) {
    CoUninitialize();
    g_comInitialized = false;
    return 0;
  }

  WNDCLASSW wc = {};
  wc.lpfnWndProc = WallpaperWndProc;
  wc.hInstance = g_modInstance;
  wc.lpszClassName = kWindowClassName;
  wc.hbrBackground = (HBRUSH)GetStockObject(BLACK_BRUSH);
  if (!RegisterClassW(&wc)) {
    Wh_Log(L"WallpaperThreadProc: failed to register window class, error=%lu",
           GetLastError());
    MFShutdown();
    if (g_comInitialized) CoUninitialize();
    return 1;
  }

  WNDCLASSW ipcWc = {};
  ipcWc.lpfnWndProc = IpcWndProc;
  ipcWc.hInstance = g_modInstance;
  ipcWc.lpszClassName = kIpcWindowClassName;
  if (RegisterClassW(&ipcWc)) {
    g_ipcWnd = CreateWindowExW(0, kIpcWindowClassName, nullptr, 0, 0, 0, 0, 0,
                               HWND_MESSAGE, nullptr, g_modInstance, nullptr);
  }

  g_player.emplace();
  g_watchdogTimerId = SetTimer(nullptr, 0, kWatchdogIntervalMs, nullptr);
  CreateWallpaperWindow();

  if (WaitForSingleObject(g_shutdownEvent, 0) == WAIT_OBJECT_0)
    PostQuitMessage(0);

  MSG msg;
  while (GetMessageW(&msg, nullptr, 0, 0) > 0) {
    if (msg.message == WM_TIMER && !msg.hwnd &&
        g_watchdogTimerId != 0 && msg.wParam == g_watchdogTimerId) {
      if (!g_wallpaperWnd || !IsWindow(g_wallpaperWnd)) {
        if (g_wallpaperWnd)
          g_wallpaperWnd = nullptr;
        g_wtsRegistered = false;
        Wh_Log(L"WallpaperThreadProc: watchdog rebuilding missing wallpaper window");
        if (g_player)
          g_player->Shutdown();
        CreateWallpaperWindow();
      } else {
        if (!g_wtsRegistered) {
          g_wtsRegistered = (WTSRegisterSessionNotification(
                                 g_wallpaperWnd, NOTIFY_FOR_THIS_SESSION) != FALSE);
          if (g_wtsRegistered) {
            Wh_Log(L"WallpaperThreadProc: WTSRegisterSessionNotification succeeded on retry");
          }
        }
        if (!g_hWinEventHook) {
          g_hWinEventHook = SetWinEventHook(
              EVENT_SYSTEM_FOREGROUND, EVENT_SYSTEM_MINIMIZEEND,
              nullptr, WinEventProc, 0, 0,
              WINEVENT_OUTOFCONTEXT | WINEVENT_SKIPOWNPROCESS);
          if (g_hWinEventHook) {
            Wh_Log(L"WallpaperThreadProc: SetWinEventHook succeeded on retry");
          }
        }
        if (g_player && g_player->pausedForLock &&
            !GetSystemMetrics(SM_REMOTESESSION)) {
          LPWSTR wtsBuf = nullptr;
          DWORD wtsBytes = 0;
          if (WTSQuerySessionInformationW(WTS_CURRENT_SERVER_HANDLE,
                                          WTS_CURRENT_SESSION, WTSSessionInfoEx,
                                          &wtsBuf, &wtsBytes) &&
              wtsBuf) {
            if (wtsBytes >= sizeof(WTSINFOEXW)) {
              const auto *info = reinterpret_cast<const WTSINFOEXW *>(wtsBuf);
              if (info->Level == 1 &&
                  info->Data.WTSInfoExLevel1.SessionFlags ==
                      WTS_SESSIONSTATE_UNLOCK) {
                Wh_Log(L"WallpaperThreadProc: watchdog detected unlocked session while pausedForLock=1; resuming");
                g_player->SetPausedForLock(false);
              }
            }
            WTSFreeMemory(wtsBuf);
          }
        }
        if (g_player && !g_player->deviceLost && g_player->d3dDevice.Get()) {
          HRESULT removedReason = g_player->d3dDevice->GetDeviceRemovedReason();
          if (FAILED(removedReason)) {
            Wh_Log(L"WallpaperThreadProc: watchdog detected removed D3D device (hr=0x%08lX)",
                   (unsigned long)removedReason);
            g_player->OnDeviceLost();
          }
        }
        if (g_player && !g_player->deviceLost && g_player->canPlay &&
            g_player->wantsPlay && !g_player->ShouldPauseNow() &&
            g_player->lastSuccessTickMs != 0 &&
            (GetTickCount() - g_player->lastSuccessTickMs > 6000)) {
          Wh_Log(L"WallpaperThreadProc: watchdog restarting stalled render loop");
          g_player->UpdatePlaybackState();
          g_player->lastSuccessTickMs = GetTickCount();
        }
      }
      continue;
    }
    if (msg.message == kMsgReloadSource) {
      g_sourceRetryAttempts = 0;
      ReloadWallpaperSource();
      continue;
    }
    if (msg.message == kMsgUpdateSettings) {
      RegisterConfiguredHotkeys();
      if (g_player) {
        g_player->RefreshDisplayRects();
        if (g_wallpaperWnd) {
          SetTimer(g_wallpaperWnd, kOcclusionTimerId, g_occlusionIntervalMs.load(), nullptr);
        }
        if (g_player->engine.Get()) {
          g_player->engine->SetMuted(g_audioMuted.load() ? TRUE : FALSE);
          g_player->engine->SetVolume(static_cast<double>(g_audioVolume.load()) / 100.0);
        }
        g_player->UpdatePlaybackState();
      }
      UpdateAutoCycleState();
      continue;
    }
    TranslateMessage(&msg);
    DispatchMessageW(&msg);
  }

  Wh_Log(L"WallpaperThreadProc: message loop exiting");

  if (g_watchdogTimerId) {
    KillTimer(nullptr, g_watchdogTimerId);
    g_watchdogTimerId = 0;
  }
  if (g_player)
    g_player->Shutdown();

  if (g_hWinEventHook) {
    UnhookWinEvent(g_hWinEventHook);
    g_hWinEventHook = nullptr;
  }
  if (g_wallpaperWnd) {
    WTSUnRegisterSessionNotification(g_wallpaperWnd);
    g_wtsRegistered = false;
    UnregisterHotKey(g_wallpaperWnd, kHotkeyId);
    UnregisterHotKey(g_wallpaperWnd, kVisibilityHotkeyId);
    UnregisterHotKey(g_wallpaperWnd, kProfilerHotkeyId);
    UnregisterHotKey(g_wallpaperWnd, kNextWallpaperHotkeyId);
    UnregisterHotKey(g_wallpaperWnd, kPrevWallpaperHotkeyId);
    DestroyWindow(g_wallpaperWnd);
    g_wallpaperWnd = nullptr;
  }
  if (g_ipcWnd) {
    DestroyWindow(g_ipcWnd);
    g_ipcWnd = nullptr;
  }
  UnregisterClassW(kIpcWindowClassName, g_modInstance);
  g_player.reset();
  UnregisterClassW(kWindowClassName, g_modInstance);

  if (g_mfStarted)
    MFShutdown();
  if (g_comInitialized)
    CoUninitialize();

  return 0;
}

void *FindSysApiFunc(const char *name) {
  HMODULE hKb = GetModuleHandleW(L"kernelbase.dll");
  if (hKb) {
    void *p = reinterpret_cast<void *>(GetProcAddress(hKb, name));
    if (p)
      return p;
  }
  HMODULE hAdv = GetModuleHandleW(L"advapi32.dll");
  if (!hAdv)
    hAdv = LoadLibraryW(L"advapi32.dll");
  if (hAdv) {
    return reinterpret_cast<void *>(GetProcAddress(hAdv, name));
  }
  return nullptr;
}

BOOL Wh_ModInit() {
  Wh_Log(L"Init");
  if (!GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS |
                           GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
                           reinterpret_cast<LPCWSTR>(&Wh_ModInit),
                           &g_modInstance)) {
    return FALSE;
  }
  InitializeCriticalSection(&g_pathLock);
  LoadSettings();

  if (g_contextMenuEnabled.load()) {
    g_vfsKeyPaths.emplace();
    g_vfsFakeHandles.emplace();

    if (auto *pCreateProcessW = reinterpret_cast<CreateProcessW_t>(
            FindSysApiFunc("CreateProcessW"))) {
      WindhawkUtils::SetFunctionHook(pCreateProcessW, CreateProcessW_Hook,
                                     &pOriginalCreateProcessW);
    }

    auto hookReg = [](const char *name, auto hookFn, auto **origFn) -> bool {
      void *target = FindSysApiFunc(name);
      if (!target)
        return false;
      return WindhawkUtils::SetFunctionHook(
                 reinterpret_cast<decltype(hookFn)>(target), hookFn, origFn) !=
             FALSE;
    };
    bool regOk =
        hookReg("RegOpenKeyExW", RegOpenKeyExWHook, &RegOpenKeyExWOriginal) &&
        hookReg("RegCloseKey", RegCloseKeyHook, &RegCloseKeyOriginal) &&
        hookReg("RegQueryValueExW", RegQueryValueExWHook,
                &RegQueryValueExWOriginal) &&
        hookReg("RegGetValueW", RegGetValueWHook, &RegGetValueWOriginal) &&
        hookReg("RegEnumKeyExW", RegEnumKeyExWHook, &RegEnumKeyExWOriginal);
    if (!regOk) {
      Wh_Log(
          L"Wh_ModInit: warning — core virtual registry hooks failed to attach");
    }
    hookReg("RegOpenKeyW", RegOpenKeyWHook, &RegOpenKeyWOriginal);
    hookReg("RegEnumKeyW", RegEnumKeyWHook, &RegEnumKeyWOriginal);
    hookReg("RegQueryInfoKeyW", RegQueryInfoKeyWHook, &RegQueryInfoKeyWOriginal);
  }

  g_shutdownEvent = CreateEventW(nullptr, TRUE, FALSE, nullptr);
  g_messageQueueReadyEvent = CreateEventW(nullptr, TRUE, FALSE, nullptr);
  if (!g_shutdownEvent || !g_messageQueueReadyEvent) {
    if (g_shutdownEvent) CloseHandle(g_shutdownEvent);
    if (g_messageQueueReadyEvent) CloseHandle(g_messageQueueReadyEvent);
    DeleteCriticalSection(&g_pathLock);
    return FALSE;
  }
  g_thread =
      CreateThread(nullptr, 0, WallpaperThreadProc, nullptr, 0, &g_threadId);
  if (!g_thread) {
    Wh_Log(L"Failed to create wallpaper thread, error=%lu", GetLastError());
    CloseHandle(g_shutdownEvent);
    CloseHandle(g_messageQueueReadyEvent);
    DeleteCriticalSection(&g_pathLock);
    return FALSE;
  }
  return TRUE;
}

void Wh_ModUninit() {
  Wh_Log(L"Uninit");
  SetEvent(g_shutdownEvent);
  if (g_thread) {
    WaitForSingleObject(g_messageQueueReadyEvent, INFINITE);
    PostThreadMessageW(g_threadId, WM_QUIT, 0, 0);
    WaitForSingleObject(g_thread, INFINITE);
    CloseHandle(g_thread);
    g_thread = nullptr;
  }
  if (g_pickerThread) {
    while (WaitForSingleObject(g_pickerThread, 100) == WAIT_TIMEOUT) {
      EnumThreadWindows(g_pickerThreadId, ClosePickerDialog, 0);
    }
    CloseHandle(g_pickerThread);
    g_pickerThread = nullptr;
  }
  {
    std::lock_guard<std::mutex> lock(g_vfsMutex);
    if (g_vfsFakeHandles) {
      for (HKEY fake : *g_vfsFakeHandles) {
        delete reinterpret_cast<int *>(fake);
      }
    }
    g_vfsFakeHandles.reset();
    g_vfsKeyPaths.reset();
  }
  CloseHandle(g_messageQueueReadyEvent);
  CloseHandle(g_shutdownEvent);
  DeleteCriticalSection(&g_pathLock);
}

BOOL Wh_ModSettingsChanged(BOOL *bReload) {
  Wh_Log(L"SettingsChanged");
  bool prevContextMenu = g_contextMenuEnabled.load();
  std::wstring oldPath = LoadSettings();
  if (g_contextMenuEnabled.load() != prevContextMenu) {
    Wh_Log(L"Wh_ModSettingsChanged: contextMenuEnabled changed; reloading mod");
    *bReload = TRUE;
    return TRUE;
  }
  std::wstring newPath = GetVideoPathSetting();
  if (newPath != oldPath) {
    g_consecutiveSourceFailures.store(0, std::memory_order_relaxed);
    g_mfErrorRecoveryCount.store(0, std::memory_order_relaxed);
  }
  if (g_threadId) {
    if (newPath != oldPath) {
      PostThreadMessageW(g_threadId, kMsgReloadSource, 0, 0);
    }
    PostThreadMessageW(g_threadId, kMsgUpdateSettings, 0, 0);
  }
  return TRUE;
}
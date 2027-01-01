// ==WindhawkMod==
// @id              drag-to-scroll
// @name            Drag to Scroll
// @description     Hold Right/Middle-Click (with or without Ctrl) and drag to scroll smoothly across browsers, documents, editors, and File Explorer—with inertial momentum, flick speed boost, and hands-free cruising.
// @version         1.4.0
// @author          ArvindSaini978
// @github          https://github.com/ArvindSaini978
// @homepage        https://github.com/ArvindSaini978/my-windhawk-mods
// @license         MIT
// @include         *
// @exclude         unsecapp.exe
// @exclude         sihost.exe
// @exclude         TextInputHost.exe
// @exclude         RuntimeBroker.exe
// @exclude         UserOOBEBroker.exe
// @exclude         StartMenuExperienceHost.exe
// @exclude         SearchHost.exe
// @exclude         FileCoAuth.exe
// @exclude         OneDrive.exe
// @exclude         OneDrive.Sync.Service.exe
// @exclude         conhost.exe
// @exclude         ShellExperienceHost.exe
// @exclude         Widgets.exe
// @compilerOptions -luser32 -lgdi32 -lcrypt32 -ladvapi32
// ==/WindhawkMod==

// clang-format off

// ==WindhawkModReadme==
/*
# Drag to Scroll

Hold **`Ctrl` + Right-Click**, **`Ctrl` + Middle-Click**, or just **Right-Click** / **Middle-Click** and drag your mouse to scroll naturally and effortlessly across desktop apps—including web browsers (Chrome, Edge, Firefox), documents (Word, PDFs), code editors (VS Code), and File Explorer.

## 🖼️ Previews

### Vertical & Horizontal Scrolling with Dynamic Axis Switch
![Drag to Scroll Demo 1](https://raw.githubusercontent.com/ArvindSaini978/my-windhawk-mods/0d0a3c6ccffc07b44dbd31169331d6d30877021b/assets/dts_preview_1.webp)

### Hands-Free Continuous Cruising
![Drag to Scroll Demo 2](https://raw.githubusercontent.com/ArvindSaini978/my-windhawk-mods/0d0a3c6ccffc07b44dbd31169331d6d30877021b/assets/dts_preview_2.webp)

---

## ⚡ Quick Start (How to Use)

* **Choose Your Trigger:** Go to settings to select your preferred activation method: `Ctrl + Right-Click` or `Ctrl + Middle-Click` (deliberate, supports cruising), or `Right-Click Only` / `Middle-Click Only` (single-button, disables cruising).
* **To Scroll:** Hold down your chosen trigger, and move your mouse up, down, left, or right.
* **To Stop:** Release your active mouse button (Right-Click or Middle-Click).
* **Normal Clicks Always Work:** Just tap your trigger button in place without dragging—it passes straight through to open context menus, open links in new tabs, or close tabs as usual, regardless of which trigger mode you use.
* **Need an App's Own `Ctrl` + Click Shortcut?** Just tap `Ctrl` + your trigger button in place without moving your mouse—it passes straight through to trigger the app's native shortcut or context menu as usual.
* **Hands-Free Cruising (Optional):** Turn on *Continuous Cruising* in settings (requires `Ctrl + Right-Click` or `Ctrl + Middle-Click`). Drag to start moving, keep holding your chosen anchor (`Ctrl` or your active Mouse Button) while releasing the other input, and the page will glide continuously on its own. Releasing the anchor, clicking another button, spinning the scroll wheel, or pressing a key stops the glide instantly.
* **To Glide with Inertia (Optional):** Turn on *Inertial (Momentum) Scrolling* in settings, then release a drag—or let go of your cruising anchor—to let the page glide smoothly to a natural stop, just like a smartphone or precision touchpad. Pausing briefly before releasing stops dead for exact line-by-line control.
* **To Stop or Interact Mid-Glide:** Left-click, right-click, middle-click, press a key, or spin your scroll wheel at any time—the inertial glide stops immediately and your click or keypress goes straight through on the first try. You can also hold your drag trigger and move to seamlessly catch and start a new drag.

---

## 🛡️ Recommended Setup (Best Balance of Control & Safety)

While **Continuous Cruising**, **Out-of-Bounds Dragging**, and **Inertial Scrolling** are disabled by default (and **Axis Mode** defaults to `Locked Axis`) to keep initial scrolling simple and predictable, enabling them together unlocks the full power of the mod. Here is the recommended configuration:

* **Trigger Key Combination:** `Ctrl + Right-Click (Supports Cruising)` — Preserves native right-click dragging in File Explorer, browsers, and creative tools while unlocking hands-free cruising. (If you prefer single-handed scrolling without affecting right-drag menus, `Middle-Click Only` is a great alternative.)
* **Axis Mode:** `Dynamic Axis Switch (Switch Axis Mid-Drag)` — Keeps straight vertical or horizontal drags locked on track while letting you smoothly turn between axes mid-drag without releasing the mouse button (requires **Enable Horizontal Scrolling**).
* **Allow Out-of-Bounds Dragging:** `Enabled` — Lets you drag and cruise comfortably without stopping when your cursor crosses window borders or reaches the edge of your monitor.
* **Continuous Cruising (Hands-Free):** `Enabled` — Glide through long articles, logs, and source code effortlessly.
* **Cruising Anchor Key:** `Hold Mouse Button (Release Ctrl)` — **Recommended** (or choose `Hold Ctrl (Release Mouse Button)` if using `Ctrl + Middle-Click` to avoid holding the wheel down).
* **Dynamic Velocity Mode:** `Standard (Smooth & Controlled)` — Gives you 1:1 precision on slow movements with a gentle boost on quick flicks.
* **Ultra-Smooth Scrolling:** `Enabled` — Delivers fluid, trackpad-style scrolling increments.
* **Inertial (Momentum) Scrolling:** `Enabled` (Glide Distance `30`) — Delivers a natural, smoothly slowing glide after releasing a drag or ending a cruise.

> 💡 **Why choose "Hold Mouse Button" as your Cruising Anchor?**
> When you keep your active Mouse Button held down to cruise (releasing `Ctrl`), the scrolling window keeps hold of mouse input. Compared to the `Hold Ctrl` anchor during out-of-bounds dragging, this gives you two practical benefits:
> 1. **Safer Stop Clicks:** Because mouse clicks stay directed to the scrolling window while the mouse button is held, stopping the glide won't accidentally click windows behind it—even if your cursor is over Administrator apps (like Task Manager), Windows system surfaces (Start Menu, Settings, Calculator), or classic Command Prompt windows.
> 2. **Consistent Custom Cursor:** Because a physical mouse button remains held, Windows keeps the custom high-contrast cruising cursor visible across the screen instead of reverting to the standard arrow outside the window.

---

## ✨ Why You'll Love It (Key Highlights)

* 🎛️ **Customizable Triggers:** Choose between `Ctrl + Right-Click`, `Right-Click Only`, `Ctrl + Middle-Click`, or `Middle-Click Only` to perfectly match your mouse and workflow.
* 🎯 **Smart Axis Control:** Keep scrolling strictly on track with **Locked Axis** to prevent accidental diagonal wobbling, or enable **Dynamic Axis Switch** to deliberately turn between vertical and horizontal scrolling mid-drag without ever releasing the mouse button.
* 👁️ **High-Contrast, All-Surface Cursors:** Custom drag cursors with protective outlines are built directly into the mod. Whether you use pure Dark Mode, bright white documents, or customized themes, the cursor stays crisp, sharp, and easy to follow.
* 🔍 **Zero Accidental Zooming:** Holding `Ctrl` while scrolling in web browsers usually messes up your page zoom. If you use a `Ctrl +` trigger mode, this mod automatically shields your browser during dragging, cruising, and inertial scrolling, so you never accidentally zoom in or out.
* 🚀 **Consistent Dynamic Velocity:** Choose your preferred flick responsiveness (`Off`, `Gentle`, `Standard`, `Fast`, or `Ultra Fast`) that feels consistently smooth whether you use a standard office mouse or a high-speed gaming mouse.
* 🪟 **Seamless Out-of-Bounds Dragging *(Optional)*:** Enable this in settings to keep scrolling smoothly even if your mouse cursor wanders off the edge of the window or screen.
* 📱 **Touchscreen or Traditional Feel:** Choose between natural pull-to-scroll (moving down drags content down, just like a phone or tablet) or classic wheel style in settings.
* 🌊 **Inertial (Momentum) Scrolling *(Optional)*:** Release a drag or cruise anchor for a smooth, natural glide with instant click-through stopping, smart pause detection, and adjustable glide distance.

---

## ⚠️ Compatibility & Good to Know

* **Third-Party Smooth-Scrolling Mods / Extensions:** If you use another system-wide smooth-scrolling mod or browser extension alongside Inertial Scrolling and notice double-smoothing or sluggish stops, disable **Inertial (Momentum) Scrolling** (or both **Inertial (Momentum) Scrolling** and **Ultra-Smooth Scrolling**) in settings.
* **Right-Click Only Mode Trade-offs:** If you select the "Right-Click Only" trigger, cruising is disabled and right-mouse dragging is overridden globally. Native right-drag features in other apps (like Explorer's right-drag file copying or browser mouse gestures) will trigger scrolling instead. Additionally, quickly tapping right-click may occasionally register as a double-right-click in certain list views.
* **Middle-Click Mode Trade-offs:** In "Middle-Click Only" mode, cruising is disabled and middle-mouse dragging is overridden globally. In both Middle-Click modes (`Ctrl + Middle-Click` and `Middle-Click Only`), tapping Middle-Click in place without moving past the deadzone passes through natively so opening links in new tabs and closing tabs keep working (tapping on empty page space in apps with native autoscroll will still activate their built-in autoscroll icon, while dragging past the deadzone suppresses it cleanly). Stray scroll-wheel ticks emitted while pressing, dragging, or releasing the wheel button are automatically filtered out.
* **Non-Scrollable Inputs & Shell Surfaces:** Non-scrollable Win32 text inputs (such as File Explorer inline rename boxes, address bars, and single-line dialog inputs), popup menus, and Windows Taskbar / thumbnail preview surfaces are automatically bypassed so context menus and clicks work natively with zero delay.
* **Cruising Cursor Visibility:** When using the "Hold Ctrl" cruising anchor, your custom drag cursor will revert to the standard Windows arrow anytime it leaves the application window (such as hovering over the desktop, taskbar, or other apps). This happens because Windows requires a physical mouse button to be held down to keep a custom cursor visible globally. Use the "Hold Mouse Button" anchor if you want the custom cursor to stay visible across the entire screen.
* **Cross-Process Cruising Clicks (Ctrl-Anchor Mode):** When cruising with the `Ctrl` anchor and Out-of-Bounds dragging enabled, clicking on standard desktop apps (like browsers, Notepad, or File Explorer) stops the glide cleanly without clicking the app behind your cursor. However, clicking on Windows system surfaces (Start Menu, Settings, Calculator), Administrator windows (like Task Manager) from a standard app, or classic Command Prompt windows (`conhost.exe`) will stop cruising while allowing that click through.
* **Microsoft Store & Modern UWP Apps (Not Supported):** Modern packaged apps installed from the Microsoft Store (such as Calculator, Weather, Microsoft To Do) as well as Windows system surfaces handle mouse input differently from classic desktop apps and are not supported.
* **Creative Tools, 3D/CAD Apps & Online Games:** Software with native Right-Click or Middle-Click dragging shortcuts (such as Blender, Figma, or CAD applications) or games protected by anti-cheat systems (e.g., Vanguard, BattlEye, Easy Anti-Cheat) may conflict with global mouse hooks. You can safely exclude those specific programs under the mod's **Advanced** tab in Windhawk.
* **Portable Windhawk & Elevation:** The mod works in Administrator apps when using the standard Windhawk service. If you are using portable Windhawk without running it as Administrator, elevated application windows cannot be targeted.
* **Console Windows (`conhost.exe`):** This mod intentionally excludes classic Command Prompt windows (`conhost.exe`) by default for input compatibility.

---

### 🧩 More from this author
* **[Explorer Custom Shortcuts](https://windhawk.net/mods/explorer-custom-shortcuts)** – Customizable keyboard shortcuts for File Explorer: open terminal, copy paths, create files/folders, toggle hidden items, and launch apps with hotkeys.
* **[WinRAR Tweaks](https://windhawk.net/mods/winrar-tweaks)** – All-in-one quality-of-life enhancements for WinRAR that modernize navigation and file size readability without altering archive behavior.

### Author & Attribution
* **Created and maintained by ArvindSaini978 ([GitHub](https://github.com/ArvindSaini978)).**
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- trigger_mode: "CtrlRMB"
  $name: "Trigger Key Combination"
  $description: "Select which input gesture activates drag scrolling. Continuous Cruising is only available in Ctrl + Right-Click and Ctrl + Middle-Click modes."
  $options:
    - "CtrlRMB": "Ctrl + Right-Click (Supports Cruising)"
    - "RMBOnly": "Right-Click Only (Cruising Disabled)"
    - "CtrlMMB": "Ctrl + Middle-Click (Supports Cruising)"
    - "MMBOnly": "Middle-Click Only (Cruising Disabled)"
- touch_style: true
  $name: "Natural / Touchscreen Scrolling"
  $description: "Drag down to pull content down (like a touchscreen). Disable to scroll like a standard mouse wheel."
- enable_horizontal: true
  $name: "Enable Horizontal Scrolling"
  $description: "Drag left or right to scroll sideways through wide documents, spreadsheets, and web pages."
- axis_mode: "Locked"
  $name: "Axis Mode"
  $description: "Controls how vertical and horizontal scrolling behave during a drag. Only applies when Horizontal Scrolling is enabled."
  $options:
    - "Locked": "Locked Axis (Straight-Line Lock)"
    - "Dynamic": "Dynamic Axis Switch (Switch Axis Mid-Drag)"
- allow_out_of_bounds: false
  $name: "Allow Out-of-Bounds Dragging"
  $description: "Continue scrolling even if the mouse cursor leaves the application window while dragging."
- enable_cruising: false
  $name: "Continuous Cruising (Hands-Free)"
  $description: "Keep holding your chosen anchor input while releasing the other to let the page scroll on its own. Stops on release, click, scroll wheel, or keypress. (Requires 'Ctrl + Right-Click' or 'Ctrl + Middle-Click' trigger mode)."
- cruise_anchor: "RMB"
  $name: "Cruising Anchor Key"
  $description: "Only used when Continuous Cruising is enabled. Choose whether to keep holding Ctrl or your active trigger Mouse Button while releasing the other to start gliding."
  $options:
    - "Ctrl": "Hold Ctrl (Release Mouse Button)"
    - "RMB": "Hold Mouse Button (Release Ctrl)"
    - "Either": "Either (Release one, hold the other)"
- pixels_per_notch: 45
  $name: "Drag Distance per Step (Pixels)"
  $description: "Distance in pixels required to trigger one scroll step (minimum 10 px). Lower numbers scroll faster; higher numbers make it gentler and more controlled."
- deadzone: 5
  $name: "Drag Deadzone (Pixels)"
  $description: "How many pixels your mouse must move before scrolling starts (minimum 3 px). Tapping your chosen trigger in place without dragging passes through as a normal click or shortcut."
- velocity_mode: "Standard"
  $name: "Dynamic Velocity Mode"
  $description: "Scales scroll speed with mouse movement—flick quickly to fly through pages, or drag slowly for exact line-by-line control."
  $options:
    - "Off": "Off (Strict 1:1 - No Flick Boost)"
    - "Gentle": "Gentle (Very Subtle Boost)"
    - "Standard": "Standard (Smooth & Controlled)"
    - "Fast": "Fast (Strong Flick Boost)"
    - "UltraFast": "Ultra Fast (Extreme Speed)"
- smooth_wheel: true
  $name: "Ultra-Smooth Scrolling"
  $description: "Enables silky, trackpad-style smooth scrolling. Disable this if scrolling feels jittery or unresponsive in older programs."
- enable_inertia: false
  $name: "Inertial (Momentum) Scrolling"
  $description: "Keep scrolling smoothly with natural deceleration after releasing a drag or ending a cruise. Pausing briefly before release stops immediately."
- inertia_glide: 30
  $name: "Inertia Glide Distance (1-100)"
  $description: "Controls how far the page glides when Inertial Scrolling is enabled. Lower values stop sooner; higher values glide farther."
*/
// ==/WindhawkModSettings==

// clang-format on

// Include Win32, Cryptography, Windhawk API, and C++ standard library headers
#include <wincrypt.h>
#include <windhawk_api.h>
#include <windhawk_utils.h>
#include <windows.h>
#include <algorithm>
#include <atomic>
#include <cmath>
#include <cstdint>
#include <cstdlib>
#include <cstring>
#include <cwctype>

// Define mod-wide constants, state enums, and configuration structures
struct ScrollTypes {
    static constexpr ULONG_PTR kMaskExtraInfo = 0x5343524C;    // Tag: 'SCRL'
    static constexpr ULONG_PTR kReplayExtraInfo = 0x5245504C;  // Tag: 'REPL'
    static constexpr int kSmoothScrollChunk = 5;
    static constexpr int kWorkerSmoothChunk = 1;
    static constexpr int kMaxWheelDelta = 32400;
    static constexpr ULONGLONG kGracePeriodMs = 250;
    static constexpr ULONGLONG kMmbReleaseBounceMs = 100;
    static constexpr int kWorkerTickMs = 8;

    // Dynamic axis switch distance-decayed intent vector parameters
    static constexpr double kDynamicDecayDistPx = 25.0;
    static constexpr double kDynamicMinDistPx = 14.0;
    static constexpr double kDynamicSwitchRatio = 1.5;

    // Inertial scrolling physics & release detection parameters
    static constexpr double kMinLaunchSpeedPxPerSec = 45.0;
    static constexpr double kMinCruiseLaunchSpeedPxPerSec = 45.0;
    static constexpr double kMaxLaunchSpeedPxPerSec = 4500.0;
    static constexpr double kVelocityWindowSec = 0.100;
    static constexpr double kPauseRampStartSec = 0.035;
    static constexpr double kPauseCutoffSec = 0.095;
    static constexpr double kStopSpeedSmoothPxPerSec = 36.0;
    static constexpr double kDiscreteStopLinesPerSec = 4.5;
    static constexpr double kSteppedWheelNotchesPerSec = 2.5;
    static constexpr double kMinTauSec = 0.10;
    static constexpr double kMaxTauSec = 0.85;
    static constexpr double kMaxCoastDurationSec = 5.0;

    enum class ScrollState : int {
        Idle = 0,
        Pending,
        Scrolling,
        Cruising,
        Coasting
    };
    enum class TriggerMode : int {
        CtrlRmb = 0,
        RmbOnly = 1,
        CtrlMmb = 2,
        MmbOnly = 3
    };
    enum class TriggerButton : int { Right = 0, Middle = 1 };
    enum class AxisMode : int { Locked = 0, Dynamic };
    enum class DragAxis : int { VerticalOnly = 0, HorizontalOnly };
    enum class CruiseAnchor : int { Ctrl = 0, MouseButton };

    static constexpr bool TriggerModeUsesCtrl(TriggerMode mode) {
        return mode == TriggerMode::CtrlRmb || mode == TriggerMode::CtrlMmb;
    }

    static constexpr TriggerButton TriggerModeButton(TriggerMode mode) {
        return (mode == TriggerMode::CtrlMmb || mode == TriggerMode::MmbOnly)
                   ? TriggerButton::Middle
                   : TriggerButton::Right;
    }

    struct SettingsSnapshot {
        TriggerMode trigger_mode = TriggerMode::CtrlRmb;
        bool touch_style = true;
        bool enable_horizontal = true;
        AxisMode axis_mode = AxisMode::Locked;
        bool allow_out_of_bounds = false;
        bool enable_cruising = false;
        int cruise_anchor = 1;
        bool enable_inertia = false;
        int inertia_glide = 30;
        double pixels_per_notch = 45.0;
        int deadzone = 5;
        int velocity_mode = 2;
        bool smooth_wheel = true;

        bool UsesCtrl() const { return TriggerModeUsesCtrl(trigger_mode); }
        TriggerButton Button() const { return TriggerModeButton(trigger_mode); }
    };

    struct CruiseContext {
        POINT anchorPt = {0, 0};
        RECT windowBounds = {0, 0, 0, 0};
        double pixels_per_notch = 45.0;
        int deadzone = 5;
        bool touch_style = true;
        bool smooth_wheel = true;
        bool enable_horizontal = true;
        bool allow_out_of_bounds = false;
        bool enable_inertia = false;
        int inertia_glide = 30;
        DragAxis axis = DragAxis::VerticalOnly;
        HWND targetHwnd = nullptr;
        HWND rootHwnd = nullptr;
        bool isDiscrete = false;
        CruiseAnchor anchor = CruiseAnchor::Ctrl;
        TriggerButton triggerButton = TriggerButton::Right;
        uint32_t generation = 0;
    };

    struct CoastContext {
        double velocityPxPerSec = 0.0;
        double tauSec = 0.320;
        double pixels_per_notch = 45.0;
        bool smooth_wheel = true;
        bool enable_horizontal = true;
        bool isDiscrete = false;
        DragAxis axis = DragAxis::VerticalOnly;
        HWND targetHwnd = nullptr;
        HWND rootHwnd = nullptr;
        HWND initialForeground = nullptr;
        POINT dispatchPt = {0, 0};
        uint32_t generation = 0;
    };

    // Map user glide setting [1..100] linearly to exponential decay constant
    // tau (from kMinTauSec to kMaxTauSec)
    static double ComputeInertiaTauSec(int glideSetting) {
        const int clamped = std::clamp(glideSetting, 1, 100);
        const double t = static_cast<double>(clamped - 1) / 99.0;
        return kMinTauSec + t * (kMaxTauSec - kMinTauSec);
    }

    // Compute crisp coast stop speed tailored to pixel-smooth, stepped-wheel,
    // and discrete line-by-line Win32 controls
    static double ComputeCoastStopSpeed(bool isDiscrete,
                                        bool smoothWheel,
                                        double pixelsPerNotch) {
        if (isDiscrete) {
            return std::max(kMinLaunchSpeedPxPerSec,
                            pixelsPerNotch * kDiscreteStopLinesPerSec);
        }
        if (!smoothWheel) {
            return std::max(kMinLaunchSpeedPxPerSec,
                            pixelsPerNotch * kSteppedWheelNotchesPerSec);
        }
        return kStopSpeedSmoothPxPerSec;
    }
};

// Provide RAII locking for Win32 CRITICAL_SECTION objects
struct ScopedCriticalSection {
    CRITICAL_SECTION* cs;

    explicit ScopedCriticalSection(CRITICAL_SECTION* section) : cs(section) {
        if (cs) {
            EnterCriticalSection(cs);
        }
    }

    ~ScopedCriticalSection() {
        if (cs) {
            LeaveCriticalSection(cs);
        }
    }

    ScopedCriticalSection(const ScopedCriticalSection&) = delete;
    ScopedCriticalSection& operator=(const ScopedCriticalSection&) = delete;
};

// Provide lightweight RAII locking for Win32 SRWLOCK objects
struct ScopedSrwLock {
    SRWLOCK* lock;

    explicit ScopedSrwLock(SRWLOCK* srw) : lock(srw) {
        if (lock) {
            AcquireSRWLockExclusive(lock);
        }
    }

    ~ScopedSrwLock() {
        if (lock) {
            ReleaseSRWLockExclusive(lock);
        }
    }

    ScopedSrwLock(const ScopedSrwLock&) = delete;
    ScopedSrwLock& operator=(const ScopedSrwLock&) = delete;
};

// Manage thread-safe atomic storage and loading of user settings
struct SettingsManager {
    inline static std::atomic<int> trigger_mode{
        static_cast<int>(ScrollTypes::TriggerMode::CtrlRmb)};
    inline static std::atomic<bool> touch_style{true};
    inline static std::atomic<bool> enable_horizontal{true};
    inline static std::atomic<int> axis_mode{0};
    inline static std::atomic<bool> allow_out_of_bounds{false};
    inline static std::atomic<bool> enable_cruising{false};
    inline static std::atomic<int> cruise_anchor{1};
    inline static std::atomic<bool> enable_inertia{false};
    inline static std::atomic<int> inertia_glide{30};
    inline static std::atomic<int> pixels_per_notch{45};
    inline static std::atomic<int> deadzone{5};
    inline static std::atomic<int> velocity_mode{2};
    inline static std::atomic<bool> smooth_wheel{true};

    // Load settings from Windhawk storage using atomic relaxed stores
    static void Load() {
        // Parse trigger mode ("CtrlRMB" is the default)
        auto triggerStr = WindhawkUtils::StringSetting::make(L"trigger_mode");
        ScrollTypes::TriggerMode parsedTrigger =
            ScrollTypes::TriggerMode::CtrlRmb;
        if (wcscmp(triggerStr.get(), L"RMBOnly") == 0) {
            parsedTrigger = ScrollTypes::TriggerMode::RmbOnly;
        } else if (wcscmp(triggerStr.get(), L"CtrlMMB") == 0) {
            parsedTrigger = ScrollTypes::TriggerMode::CtrlMmb;
        } else if (wcscmp(triggerStr.get(), L"MMBOnly") == 0) {
            parsedTrigger = ScrollTypes::TriggerMode::MmbOnly;
        }
        trigger_mode.store(static_cast<int>(parsedTrigger),
                           std::memory_order_relaxed);

        touch_style.store(Wh_GetIntSetting(L"touch_style") != 0,
                          std::memory_order_relaxed);
        enable_horizontal.store(Wh_GetIntSetting(L"enable_horizontal") != 0,
                                std::memory_order_relaxed);

        // Parse axis mode ("Locked" is the default)
        auto axisModeStr = WindhawkUtils::StringSetting::make(L"axis_mode");
        int parsedAxisMode =
            (wcscmp(axisModeStr.get(), L"Dynamic") == 0)
                ? static_cast<int>(ScrollTypes::AxisMode::Dynamic)
                : static_cast<int>(ScrollTypes::AxisMode::Locked);
        axis_mode.store(parsedAxisMode, std::memory_order_relaxed);

        allow_out_of_bounds.store(Wh_GetIntSetting(L"allow_out_of_bounds") != 0,
                                  std::memory_order_relaxed);
        enable_cruising.store(Wh_GetIntSetting(L"enable_cruising") != 0,
                              std::memory_order_relaxed);

        // Parse cruising anchor mode ("RMB" / Hold Mouse Button is the default)
        int parsedAnchor = 1;
        auto anchorStr = WindhawkUtils::StringSetting::make(L"cruise_anchor");
        if (wcscmp(anchorStr.get(), L"Ctrl") == 0) {
            parsedAnchor = 0;
        } else if (wcscmp(anchorStr.get(), L"Either") == 0) {
            parsedAnchor = 2;
        }
        cruise_anchor.store(parsedAnchor, std::memory_order_relaxed);

        enable_inertia.store(Wh_GetIntSetting(L"enable_inertia") != 0,
                             std::memory_order_relaxed);
        inertia_glide.store(
            std::clamp(Wh_GetIntSetting(L"inertia_glide"), 1, 100),
            std::memory_order_relaxed);

        // Clamp step distance and drag deadzone to safe integer ranges
        pixels_per_notch.store(
            std::clamp(Wh_GetIntSetting(L"pixels_per_notch"), 10, 10000),
            std::memory_order_relaxed);
        deadzone.store(std::clamp(Wh_GetIntSetting(L"deadzone"), 3, 1000),
                       std::memory_order_relaxed);

        int parsedVel = 2;
        auto velStr = WindhawkUtils::StringSetting::make(L"velocity_mode");
        if (wcscmp(velStr.get(), L"Off") == 0) {
            parsedVel = 0;
        } else if (wcscmp(velStr.get(), L"Gentle") == 0) {
            parsedVel = 1;
        } else if (wcscmp(velStr.get(), L"Standard") == 0) {
            parsedVel = 2;
        } else if (wcscmp(velStr.get(), L"Fast") == 0) {
            parsedVel = 3;
        } else if (wcscmp(velStr.get(), L"UltraFast") == 0) {
            parsedVel = 4;
        }
        velocity_mode.store(parsedVel, std::memory_order_relaxed);

        smooth_wheel.store(Wh_GetIntSetting(L"smooth_wheel") != 0,
                           std::memory_order_relaxed);
    }

    // Capture a consistent lock-free snapshot of settings for input processing
    static ScrollTypes::SettingsSnapshot Snapshot() {
        ScrollTypes::SettingsSnapshot snap;
        snap.trigger_mode = static_cast<ScrollTypes::TriggerMode>(
            trigger_mode.load(std::memory_order_relaxed));
        snap.touch_style = touch_style.load(std::memory_order_relaxed);
        snap.enable_horizontal =
            enable_horizontal.load(std::memory_order_relaxed);
        snap.axis_mode = static_cast<ScrollTypes::AxisMode>(
            axis_mode.load(std::memory_order_relaxed));
        // Force Locked vertical-only behavior when horizontal scrolling is off
        if (!snap.enable_horizontal) {
            snap.axis_mode = ScrollTypes::AxisMode::Locked;
        }
        snap.allow_out_of_bounds =
            allow_out_of_bounds.load(std::memory_order_relaxed);
        snap.enable_cruising = enable_cruising.load(std::memory_order_relaxed);
        snap.cruise_anchor = cruise_anchor.load(std::memory_order_relaxed);
        // Force cruising off if a single-button mode (RMBOnly / MMBOnly) is
        // active
        if (!snap.UsesCtrl()) {
            snap.enable_cruising = false;
        }
        snap.enable_inertia = enable_inertia.load(std::memory_order_relaxed);
        snap.inertia_glide = inertia_glide.load(std::memory_order_relaxed);
        snap.pixels_per_notch = static_cast<double>(
            pixels_per_notch.load(std::memory_order_relaxed));
        snap.deadzone = deadzone.load(std::memory_order_relaxed);
        snap.velocity_mode = velocity_mode.load(std::memory_order_relaxed);
        snap.smooth_wheel = smooth_wheel.load(std::memory_order_relaxed);
        return snap;
    }
};

// Store original Win32 API function pointers populated by Windhawk hooks
struct OriginalApis {
    using DispatchMessageW_t = LRESULT(WINAPI*)(const MSG*);
    using DispatchMessageA_t = LRESULT(WINAPI*)(const MSG*);
    using GetKeyState_t = SHORT(WINAPI*)(int);
    using GetAsyncKeyState_t = SHORT(WINAPI*)(int);
    using GetKeyboardState_t = BOOL(WINAPI*)(PBYTE);
    using SetCursor_t = HCURSOR(WINAPI*)(HCURSOR);

    inline static DispatchMessageW_t DispatchMessageW = nullptr;
    inline static DispatchMessageA_t DispatchMessageA = nullptr;
    inline static GetKeyState_t GetKeyState = nullptr;
    inline static GetAsyncKeyState_t GetAsyncKeyState = nullptr;
    inline static GetKeyboardState_t GetKeyboardState = nullptr;
    inline static SetCursor_t SetCursor = nullptr;
};

// clang-format off
// Store embedded Base64-encoded high-DPI cursor assets inside a struct
struct CursorAssets {
    static constexpr const char* kVerticalBase64 =
        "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";
    static constexpr const char* kHorizontalBase64 =
        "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";
    static constexpr const char* kCruisingBase64 =
        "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";
};
// clang-format on

// Decode, cache, and clean up custom high-DPI cursors in a thread-safe manner
struct CursorManager {
    inline static INIT_ONCE initOnce = INIT_ONCE_STATIC_INIT;
    inline static HCURSOR curSizeNS = nullptr;
    inline static HCURSOR curSizeWE = nullptr;
    inline static HCURSOR curCruising = nullptr;

    // Safely decode a Base64 ICO/CUR payload with alignment-safe, 64-bit bounds
    // checks
    static HCURSOR CreateFromBase64(const char* base64Str) {
        if (!base64Str) {
            return nullptr;
        }

        // Query decoded binary buffer size from Base64 string
        DWORD binSize = 0;
        if (!CryptStringToBinaryA(base64Str, 0, CRYPT_STRING_BASE64, nullptr,
                                  &binSize, nullptr, nullptr) ||
            binSize < 22) {
            return nullptr;
        }

        // Allocate temporary heap buffer and decode Base64 payload
        auto* pData = static_cast<unsigned char*>(malloc(binSize));
        if (!pData) {
            return nullptr;
        }

        if (!CryptStringToBinaryA(base64Str, 0, CRYPT_STRING_BASE64, pData,
                                  &binSize, nullptr, nullptr) ||
            binSize < 22) {
            free(pData);
            return nullptr;
        }

        // Read ICONDIR and ICONDIRENTRY fields via memcpy to avoid unaligned UB
        WORD fileType = 0;
        DWORD dwBytesInRes = 0;
        DWORD dwImageOffset = 0;
        std::memcpy(&fileType, pData + 2, sizeof(WORD));
        std::memcpy(&dwBytesInRes, pData + 14, sizeof(DWORD));
        std::memcpy(&dwImageOffset, pData + 18, sizeof(DWORD));

        HCURSOR hResult = nullptr;

        // Validate resource slice using 64-bit arithmetic to prevent overflow
        const uint64_t endOffset = static_cast<uint64_t>(dwImageOffset) +
                                   static_cast<uint64_t>(dwBytesInRes);
        if (dwBytesInRes >= 8 && endOffset <= static_cast<uint64_t>(binSize)) {
            const unsigned char* pImg = pData + dwImageOffset;
            bool isPng = (pImg[0] == 0x89 && pImg[1] == 'P' && pImg[2] == 'N' &&
                          pImg[3] == 'G');
            BOOL loadAsIcon = (fileType == 1 || isPng) ? TRUE : FALSE;

            // Materialize raw icon resource and scale to system cursor metrics
            HICON hRaw = CreateIconFromResourceEx(
                const_cast<PBYTE>(pImg), dwBytesInRes, loadAsIcon, 0x00030000,
                0, 0, LR_DEFAULTCOLOR);
            if (hRaw) {
                int targetWidth = GetSystemMetrics(SM_CXCURSOR);
                int targetHeight = GetSystemMetrics(SM_CYCURSOR);
                if (targetWidth <= 0) {
                    targetWidth = 32;
                }
                if (targetHeight <= 0) {
                    targetHeight = 32;
                }

                HICON hScaled = static_cast<HICON>(
                    CopyImage(hRaw, IMAGE_ICON, targetWidth, targetHeight,
                              LR_COPYRETURNORG));
                DestroyIcon(hRaw);

                // Convert scaled icon into a cursor with a centered hotspot
                if (hScaled) {
                    ICONINFO ii = {};
                    if (GetIconInfo(hScaled, &ii)) {
                        ii.fIcon = FALSE;
                        ii.xHotspot = static_cast<DWORD>(targetWidth / 2);
                        ii.yHotspot = static_cast<DWORD>(targetHeight / 2);

                        hResult = static_cast<HCURSOR>(CreateIconIndirect(&ii));

                        if (ii.hbmColor) {
                            DeleteObject(ii.hbmColor);
                        }
                        if (ii.hbmMask) {
                            DeleteObject(ii.hbmMask);
                        }
                    }
                    DestroyIcon(hScaled);
                }
            }
        }

        free(pData);
        return hResult;
    }

    // Initialize cursor handles exactly once across all process threads
    static BOOL CALLBACK InitOnceCallback(PINIT_ONCE, PVOID, PVOID*) {
        curSizeNS = CreateFromBase64(CursorAssets::kVerticalBase64);
        curSizeWE = CreateFromBase64(CursorAssets::kHorizontalBase64);
        curCruising = CreateFromBase64(CursorAssets::kCruisingBase64);
        return TRUE;
    }

    // Return the active custom cursor for the given scroll state and axis
    static HCURSOR GetCursorForState(ScrollTypes::ScrollState state,
                                     ScrollTypes::DragAxis axis) {
        if (state == ScrollTypes::ScrollState::Idle ||
            state == ScrollTypes::ScrollState::Coasting) {
            return nullptr;
        }

        InitOnceExecuteOnce(&initOnce, InitOnceCallback, nullptr, nullptr);

        if (state == ScrollTypes::ScrollState::Pending ||
            state == ScrollTypes::ScrollState::Cruising) {
            return curCruising;
        }
        if (state == ScrollTypes::ScrollState::Scrolling) {
            return (axis == ScrollTypes::DragAxis::HorizontalOnly) ? curSizeWE
                                                                   : curSizeNS;
        }
        return nullptr;
    }

    // Apply the custom cursor using the original unhooked SetCursor when
    // available
    static void ApplyScrollCursor(ScrollTypes::ScrollState state,
                                  ScrollTypes::DragAxis axis) {
        HCURSOR hTarget = GetCursorForState(state, axis);
        if (hTarget) {
            if (OriginalApis::SetCursor) {
                OriginalApis::SetCursor(hTarget);
            } else {
                SetCursor(hTarget);
            }
        }
    }

    // Restore the standard arrow cursor on the calling GUI thread
    static void RestoreArrowCursor() {
        HCURSOR hArrow = LoadCursorW(nullptr, IDC_ARROW);
        if (OriginalApis::SetCursor) {
            OriginalApis::SetCursor(hArrow);
        } else {
            SetCursor(hArrow);
        }
    }

    // Destroy cached GDI cursor handles during mod unload
    static void DestroyAll() {
        if (curSizeNS) {
            DestroyCursor(curSizeNS);
            curSizeNS = nullptr;
        }
        if (curSizeWE) {
            DestroyCursor(curSizeWE);
            curSizeWE = nullptr;
        }
        if (curCruising) {
            DestroyCursor(curCruising);
            curCruising = nullptr;
        }
        initOnce = INIT_ONCE_STATIC_INIT;
    }
};

// Coordinate cross-process Ctrl-cruise click swallowing via per-session,
// per-elevation POD shared memory and an HWND marker property on hooked apps
struct SharedCruiseManager {
    static constexpr ULONGLONG kHeartbeatTimeoutMs = 150;

    // Pure POD layout accessed exclusively via Win32 Interlocked intrinsics to
    // avoid cross-process C++ object-lifetime undefined behavior
    struct alignas(8) SharedBlock {
        volatile LONG cruisingPid;
        LONG reserved;
        volatile LONGLONG heartbeatTick;
    };
    static_assert(sizeof(SharedBlock) == 16, "SharedBlock must stay 16 bytes");

    inline static HANDLE hMapFile = nullptr;
    inline static SharedBlock* pShared = nullptr;
    inline static wchar_t hookedPropName[64] = {};
    inline static std::atomic<HWND> lastTaggedHwnd{nullptr};

    static LONGLONG AtomicLoad64(volatile LONGLONG* ptr) {
        return InterlockedCompareExchange64(ptr, 0, 0);
    }

    static void AtomicStore64(volatile LONGLONG* ptr, LONGLONG val) {
        LONGLONG cur = *ptr;
        while (true) {
            LONGLONG prev = InterlockedCompareExchange64(ptr, val, cur);
            if (prev == cur) {
                break;
            }
            cur = prev;
        }
    }

    static bool IsProcessElevated() {
        bool elevated = false;
        HANDLE hToken = nullptr;
        if (OpenProcessToken(GetCurrentProcess(), TOKEN_QUERY, &hToken)) {
            TOKEN_ELEVATION te = {};
            DWORD cbSize = sizeof(te);
            if (GetTokenInformation(hToken, TokenElevation, &te, sizeof(te),
                                    &cbSize)) {
                elevated = (te.TokenIsElevated != 0);
            }
            CloseHandle(hToken);
        }
        return elevated;
    }

    static BOOL CALLBACK TagEnumProc(HWND hWnd, LPARAM lParam) {
        DWORD pid = 0;
        GetWindowThreadProcessId(hWnd, &pid);
        if (pid == static_cast<DWORD>(lParam) && hookedPropName[0] != L'\0') {
            if (!GetPropW(hWnd, hookedPropName)) {
                SetPropW(hWnd, hookedPropName, reinterpret_cast<HANDLE>(1));
            }
        }
        return TRUE;
    }

    static BOOL CALLBACK UntagEnumProc(HWND hWnd, LPARAM lParam) {
        DWORD pid = 0;
        GetWindowThreadProcessId(hWnd, &pid);
        if (pid == static_cast<DWORD>(lParam) && hookedPropName[0] != L'\0') {
            RemovePropW(hWnd, hookedPropName);
        }
        return TRUE;
    }

    // Open or create per-session, per-elevation shared memory so standard and
    // elevated processes never block each other with ERROR_ACCESS_DENIED
    static void Init() {
        hookedPropName[0] = L'\0';
        DWORD sessionId = 0;
        ProcessIdToSessionId(GetCurrentProcessId(), &sessionId);
        const int elevFlag = IsProcessElevated() ? 1 : 0;

        wchar_t mapName[96] = {};
        wsprintfW(mapName, L"Local\\Windhawk_DragToScroll_Cruise_v1_%lu_E%d",
                  static_cast<unsigned long>(sessionId), elevFlag);

        hMapFile =
            CreateFileMappingW(INVALID_HANDLE_VALUE, nullptr, PAGE_READWRITE, 0,
                               sizeof(SharedBlock), mapName);
        if (!hMapFile) {
            return;
        }

        void* view = MapViewOfFile(hMapFile, FILE_MAP_ALL_ACCESS, 0, 0,
                                   sizeof(SharedBlock));
        if (!view) {
            CloseHandle(hMapFile);
            hMapFile = nullptr;
            return;
        }

        pShared = static_cast<SharedBlock*>(view);
        wsprintfW(hookedPropName, L"Windhawk_DragToScroll_Hooked_1_4_E%d",
                  elevFlag);
        lastTaggedHwnd.store(nullptr, std::memory_order_relaxed);

        // Pre-tag existing top-level windows in this process so cold-start
        // clicks on already-open background windows are recognized immediately
        EnumWindows(TagEnumProc, static_cast<LPARAM>(GetCurrentProcessId()));
    }

    static void Uninit() {
        ClearSelf();
        lastTaggedHwnd.store(nullptr, std::memory_order_relaxed);
        hookedPropName[0] = L'\0';
        if (pShared) {
            UnmapViewOfFile(pShared);
            pShared = nullptr;
        }
        if (hMapFile) {
            CloseHandle(hMapFile);
            hMapFile = nullptr;
        }
    }

    // Tag newly created top-level windows only when shared memory is active
    static void TagWindowRootIfNeeded(HWND hWnd, bool allowFastCache = false) {
        if (!pShared || hookedPropName[0] == L'\0' || !hWnd) {
            return;
        }
        if (allowFastCache &&
            lastTaggedHwnd.load(std::memory_order_relaxed) == hWnd) {
            return;
        }
        if (!IsWindow(hWnd)) {
            return;
        }
        HWND hRoot = GetAncestor(hWnd, GA_ROOT);
        if (!hRoot) {
            hRoot = hWnd;
        }
        if (!GetPropW(hRoot, hookedPropName)) {
            SetPropW(hRoot, hookedPropName, reinterpret_cast<HANDLE>(1));
        }
        lastTaggedHwnd.store(hWnd, std::memory_order_relaxed);
    }

    static void RemoveProcessWindowTags() {
        if (hookedPropName[0] != L'\0') {
            EnumWindows(UntagEnumProc,
                        static_cast<LPARAM>(GetCurrentProcessId()));
        }
    }

    static bool IsWindowInHookedProcess(HWND hWnd) {
        if (!pShared || hookedPropName[0] == L'\0' || !hWnd ||
            !IsWindow(hWnd)) {
            return false;
        }
        HWND hRoot = GetAncestor(hWnd, GA_ROOT);
        if (!hRoot) {
            hRoot = hWnd;
        }
        return GetPropW(hRoot, hookedPropName) != nullptr;
    }

    // Publish or refresh this process as the active Ctrl-cruising owner
    static void PublishHeartbeat() {
        if (!pShared) {
            return;
        }
        AtomicStore64(&pShared->heartbeatTick,
                      static_cast<LONGLONG>(GetTickCount64()));
        InterlockedExchange(&pShared->cruisingPid,
                            static_cast<LONG>(GetCurrentProcessId()));
    }

    // Check if this process is still registered as the active cruiser
    static bool IsSelfStillCruising() {
        if (!pShared) {
            return true;
        }
        LONG owner = InterlockedCompareExchange(&pShared->cruisingPid, 0, 0);
        return static_cast<DWORD>(owner) == GetCurrentProcessId();
    }

    // Clear shared ownership if owned by this process
    static void ClearSelf() {
        if (!pShared) {
            return;
        }
        LONG selfPid = static_cast<LONG>(GetCurrentProcessId());
        InterlockedCompareExchange(&pShared->cruisingPid, 0, selfPid);
    }

    // Called by OTHER processes on mouse button down when local state is Idle:
    // atomically claims and cancels remote Ctrl-cruising if heartbeat is fresh
    static bool TryCancelRemoteCruiseOnClick() {
        if (!pShared) {
            return false;
        }
        LONG ownerPid = InterlockedCompareExchange(&pShared->cruisingPid, 0, 0);
        if (ownerPid == 0 ||
            static_cast<DWORD>(ownerPid) == GetCurrentProcessId()) {
            return false;
        }

        ULONGLONG hb =
            static_cast<ULONGLONG>(AtomicLoad64(&pShared->heartbeatTick));
        ULONGLONG now = GetTickCount64();
        if (hb == 0 || (now >= hb && (now - hb) > kHeartbeatTimeoutMs)) {
            InterlockedCompareExchange(&pShared->cruisingPid, 0, ownerPid);
            return false;
        }

        return InterlockedCompareExchange(&pShared->cruisingPid, 0, ownerPid) ==
               ownerPid;
    }
};

// Track polling-rate-independent mouse velocity (px/sec) using QPC timestamps
// and a fixed-size ring buffer for accurate inertial release physics
struct VelocityTracker {
    static constexpr size_t kMaxSamples = 64;

    struct Sample {
        int64_t qpc = 0;
        double dtSec = 0.0;
        double rawDx = 0.0;
        double rawDy = 0.0;
        double velFactor = 1.0;
    };

    Sample samples[kMaxSamples] = {};
    size_t head = 0;
    size_t count = 0;
    int64_t lastQpc = 0;
    double emaSpeedPxPerSec = 0.0;

    static double GetQpcInvFreq() {
        static const double invFreq = []() {
            LARGE_INTEGER freq = {};
            if (QueryPerformanceFrequency(&freq) && freq.QuadPart > 0) {
                return 1.0 / static_cast<double>(freq.QuadPart);
            }
            return 1.0e-7;
        }();
        return invFreq;
    }

    static int64_t NowQpc() {
        LARGE_INTEGER counter = {};
        QueryPerformanceCounter(&counter);
        return counter.QuadPart;
    }

    static double QpcDeltaSec(int64_t startQpc, int64_t endQpc) {
        if (endQpc <= startQpc) {
            return 0.0;
        }
        return static_cast<double>(endQpc - startQpc) * GetQpcInvFreq();
    }

    void Reset(int64_t nowQpc = 0) {
        head = 0;
        count = 0;
        lastQpc = nowQpc;
        emaSpeedPxPerSec = 0.0;
    }

    // Compute polling-rate-independent smoothed drag speed (px/sec) and record
    // sample into the rolling release buffer
    void RecordMove(int rawDx,
                    int rawDy,
                    int64_t nowQpc,
                    int velocityMode,
                    double& outVelocityFactor) {
        double dt = (lastQpc != 0) ? QpcDeltaSec(lastQpc, nowQpc) : 0.008;
        if (dt <= 0.0) {
            dt = 0.001;
        }

        const double clampedDt = std::clamp(dt, 0.001, 0.100);
        const double instDist =
            std::hypot(static_cast<double>(rawDx), static_cast<double>(rawDy));
        const double instSpeed = instDist / clampedDt;

        // Time-constant EMA (~30 ms) stays consistent across 125-1000 Hz mice
        const double alpha = 1.0 - std::exp(-clampedDt / 0.030);
        if (count == 0) {
            emaSpeedPxPerSec = instSpeed;
        } else {
            emaSpeedPxPerSec =
                emaSpeedPxPerSec * (1.0 - alpha) + instSpeed * alpha;
        }

        // Compute dynamic flick boost factor matching v1.2.0 125 Hz feel curve
        // while weighting EMA heavily to eliminate Win32 message-jitter surging
        double velocityFactor = 1.0;
        if (velocityMode > 0) {
            const double blendedSpeed =
                (emaSpeedPxPerSec * 0.80) + (instSpeed * 0.20);
            const double equiv125HzDist = blendedSpeed * 0.008;

            double slope = 0.02;
            double maxCap = 1.6;
            switch (velocityMode) {
                case 1:
                    slope = 0.01;
                    maxCap = 1.3;
                    break;
                case 2:
                    slope = 0.02;
                    maxCap = 1.6;
                    break;
                case 3:
                    slope = 0.05;
                    maxCap = 2.5;
                    break;
                case 4:
                    slope = 0.09;
                    maxCap = 4.0;
                    break;
            }
            velocityFactor =
                std::clamp(1.0 + (equiv125HzDist * slope), 1.0, maxCap);
        }
        outVelocityFactor = velocityFactor;

        samples[head] = {nowQpc, clampedDt, static_cast<double>(rawDx),
                         static_cast<double>(rawDy), velocityFactor};
        head = (head + 1) % kMaxSamples;
        if (count < kMaxSamples) {
            ++count;
        }
        lastQpc = nowQpc;
    }

    // Compute recency-weighted release velocity over the recent ~100 ms window.
    // Returns signed raw axis velocity (px/sec) and signed boosted velocity
    // (including dynamic velocity boost) so coast launch matches drag speed.
    bool ComputeReleaseVelocity(ScrollTypes::DragAxis axis,
                                int64_t nowQpc,
                                double& outRawAxisVelPxPerSec,
                                double& outBoostedAxisVelPxPerSec) const {
        outRawAxisVelPxPerSec = 0.0;
        outBoostedAxisVelPxPerSec = 0.0;

        if (count == 0 || lastQpc == 0) {
            return false;
        }

        const double pauseSec = QpcDeltaSec(lastQpc, nowQpc);
        if (pauseSec >= ScrollTypes::kPauseCutoffSec) {
            return false;
        }

        double weightedRawDisp = 0.0;
        double weightedBoostDisp = 0.0;
        double weightedTime = 0.0;

        for (size_t i = 0; i < count; ++i) {
            const size_t idx = (head + kMaxSamples - 1 - i) % kMaxSamples;
            const Sample& s = samples[idx];
            const double ageSec = QpcDeltaSec(s.qpc, nowQpc);
            if (ageSec > ScrollTypes::kVelocityWindowSec) {
                break;
            }

            // Linear recency weight: 1.0 for newest sample, 0.3 at window edge
            const double recency = std::clamp(
                1.0 - (ageSec / ScrollTypes::kVelocityWindowSec), 0.0, 1.0);
            const double w = 0.30 + (0.70 * recency);

            const double axisDisp =
                (axis == ScrollTypes::DragAxis::HorizontalOnly) ? s.rawDx
                                                                : s.rawDy;
            weightedRawDisp += w * axisDisp;
            weightedBoostDisp += w * (axisDisp * s.velFactor);
            weightedTime += w * s.dtSec;
        }

        // Guard against single sub-millisecond jitter spike
        if (weightedTime < 0.004) {
            return false;
        }

        // Gently attenuate velocity if the user hesitated briefly (35-95 ms)
        double pauseAttenuation = 1.0;
        if (pauseSec > ScrollTypes::kPauseRampStartSec) {
            pauseAttenuation = (ScrollTypes::kPauseCutoffSec - pauseSec) /
                               (ScrollTypes::kPauseCutoffSec -
                                ScrollTypes::kPauseRampStartSec);
            pauseAttenuation = std::clamp(pauseAttenuation, 0.0, 1.0);
        }

        outRawAxisVelPxPerSec =
            (weightedRawDisp / weightedTime) * pauseAttenuation;
        outBoostedAxisVelPxPerSec =
            (weightedBoostDisp / weightedTime) * pauseAttenuation;
        if (outRawAxisVelPxPerSec * outBoostedAxisVelPxPerSec <= 0.0) {
            outBoostedAxisVelPxPerSec = outRawAxisVelPxPerSec;
        }
        return true;
    }
};

// Track recently posted WM_MOUSEWHEEL / WM_MOUSEHWHEEL signatures so real
// unmodified hardware wheel events are never mistaken for synthesized events
struct SynthWheelTracker {
    static constexpr size_t kCapacity = 256;
    static constexpr ULONGLONG kEntryExpiryMs = 1000;

    struct Entry {
        UINT msg;
        WPARAM wParam;
        LPARAM lParam;
        ULONGLONG tick;
        bool valid;
    };

    inline static SRWLOCK lock = SRWLOCK_INIT;
    inline static Entry entries[kCapacity] = {};
    inline static size_t head = 0;

    static void Record(UINT msg, WPARAM wParam, LPARAM lParam) {
        ScopedSrwLock guard(&lock);
        entries[head] = {msg, wParam, lParam, GetTickCount64(), true};
        head = (head + 1) % kCapacity;
    }

    static bool TryConsume(UINT msg, WPARAM wParam, LPARAM lParam) {
        ScopedSrwLock guard(&lock);
        const ULONGLONG now = GetTickCount64();
        for (size_t i = 0; i < kCapacity; ++i) {
            Entry& e = entries[i];
            if (!e.valid) {
                continue;
            }
            if (now >= e.tick && (now - e.tick) > kEntryExpiryMs) {
                e.valid = false;
                continue;
            }
            if (e.msg == msg && e.wParam == wParam && e.lParam == lParam) {
                e.valid = false;
                return true;
            }
        }
        return false;
    }

    static void Clear() {
        ScopedSrwLock guard(&lock);
        for (size_t i = 0; i < kCapacity; ++i) {
            entries[i].valid = false;
        }
        head = 0;
    }
};

// Hold shared atomic flags and synchronized drag/cruise/coast session state
struct RuntimeState {
    inline static std::atomic<ScrollTypes::ScrollState> state{
        ScrollTypes::ScrollState::Idle};
    inline static std::atomic<ScrollTypes::DragAxis> activeAxis{
        ScrollTypes::DragAxis::VerticalOnly};
    inline static std::atomic<ScrollTypes::TriggerButton> activeTriggerButton{
        ScrollTypes::TriggerButton::Right};
    inline static std::atomic<uint32_t> cruiseGen{0};
    inline static std::atomic<ULONGLONG> lastScrollEndTime{0};
    inline static std::atomic<ULONGLONG> lastMmbUpTime{0};
    inline static std::atomic<bool> ctrlHeldFromDrag{false};
    inline static std::atomic<bool> swallowTriggerButtonUp{false};
    inline static std::atomic<UINT> swallowButtonUp{0};

    inline static CRITICAL_SECTION stateCs = {};
    inline static bool csInitialized = false;
    inline static bool shuttingDown = false;

    inline static HANDLE hCruiseThread = nullptr;
    inline static HANDLE stopEvent = nullptr;
    inline static HANDLE cruiseEvent = nullptr;
    inline static ScrollTypes::CruiseContext cruiseCtx = {};
    inline static ScrollTypes::CoastContext coastCtx = {};

    inline static HWND captureHwnd = nullptr;
    inline static DWORD captureThreadId = 0;
    inline static HWND scrollTargetHwnd = nullptr;
    inline static bool scrollTargetIsDiscrete = false;
    inline static bool replayTapOnTriggerButtonUp = false;
    inline static POINT anchorPt = {0, 0};
    inline static POINT lastPt = {0, 0};
    inline static double accumY = 0.0;
    inline static double accumX = 0.0;
    inline static double dynamicIntentX = 0.0;
    inline static double dynamicIntentY = 0.0;
    inline static RECT windowBounds = {0, 0, 0, 0};
    inline static VelocityTracker velocityTracker = {};

    // Check whether Ctrl masking should remain active for scroll, coast-with-
    // held-Ctrl, or compositor drain grace period
    static bool IsInScrollOrGracePeriod() {
        const auto mode = static_cast<ScrollTypes::TriggerMode>(
            SettingsManager::trigger_mode.load(std::memory_order_relaxed));
        if (!ScrollTypes::TriggerModeUsesCtrl(mode)) {
            return false;
        }
        const ScrollTypes::ScrollState st =
            state.load(std::memory_order_acquire);
        if (st == ScrollTypes::ScrollState::Pending ||
            st == ScrollTypes::ScrollState::Scrolling ||
            st == ScrollTypes::ScrollState::Cruising) {
            return true;
        }
        if (st == ScrollTypes::ScrollState::Coasting &&
            ctrlHeldFromDrag.load(std::memory_order_acquire)) {
            return true;
        }
        ULONGLONG endTick = lastScrollEndTime.load(std::memory_order_relaxed);
        if (endTick == 0) {
            return false;
        }
        const ULONGLONG now = GetTickCount64();
        return (now < endTick) ||
               ((now - endTick) < ScrollTypes::kGracePeriodMs);
    }
};

// Encapsulate hardware key queries, window target resolution, and scroll
// emission
struct ScrollDispatcher {
    // Check whether Windows has swapped primary and secondary mouse buttons
    static bool AreButtonsSwapped() {
        return GetSystemMetrics(SM_SWAPBUTTON) != 0;
    }

    // Query if a key is physically held down right now
    static bool IsVkCurrentlyDown(int vk) {
        SHORT val = OriginalApis::GetAsyncKeyState
                        ? OriginalApis::GetAsyncKeyState(vk)
                        : GetAsyncKeyState(vk);
        return (val & 0x8000) != 0;
    }

    // Query physical Ctrl key state
    static bool IsCtrlPhysicallyDown() { return IsVkCurrentlyDown(VK_CONTROL); }

    // Query physical state of the logical Right Mouse Button (swap-aware)
    static bool IsRmbPhysicallyDown() {
        int vk = AreButtonsSwapped() ? VK_LBUTTON : VK_RBUTTON;
        return IsVkCurrentlyDown(vk);
    }

    // Query physical state of the Middle Mouse Button (never swapped)
    static bool IsMmbPhysicallyDown() { return IsVkCurrentlyDown(VK_MBUTTON); }

    // Query physical state of the specified trigger mouse button
    static bool IsTriggerButtonPhysicallyDown(
        ScrollTypes::TriggerButton triggerBtn) {
        return (triggerBtn == ScrollTypes::TriggerButton::Middle)
                   ? IsMmbPhysicallyDown()
                   : IsRmbPhysicallyDown();
    }

    // Detect any mouse button held down globally except an optionally ignored
    // trigger button (swap-aware for LMB/RMB only, never MMB)
    static bool IsNonIgnoredMouseButtonDown(
        bool ignoreTriggerBtn,
        ScrollTypes::TriggerButton triggerBtn) {
        const bool swapped = AreButtonsSwapped();
        const int logicalLmbVk = swapped ? VK_RBUTTON : VK_LBUTTON;
        const int logicalRmbVk = swapped ? VK_LBUTTON : VK_RBUTTON;

        if (IsVkCurrentlyDown(logicalLmbVk) || IsVkCurrentlyDown(VK_XBUTTON1) ||
            IsVkCurrentlyDown(VK_XBUTTON2)) {
            return true;
        }
        const bool ignoreRmb =
            ignoreTriggerBtn &&
            (triggerBtn == ScrollTypes::TriggerButton::Right);
        const bool ignoreMmb =
            ignoreTriggerBtn &&
            (triggerBtn == ScrollTypes::TriggerButton::Middle);

        if (!ignoreRmb && IsVkCurrentlyDown(logicalRmbVk)) {
            return true;
        }
        if (!ignoreMmb && IsVkCurrentlyDown(VK_MBUTTON)) {
            return true;
        }
        return false;
    }

    // Detect any non-anchor mouse click globally during cruising
    static bool IsCancelMouseButtonPressed(
        ScrollTypes::CruiseAnchor anchor,
        ScrollTypes::TriggerButton triggerBtn) {
        return IsNonIgnoredMouseButtonDown(
            anchor == ScrollTypes::CruiseAnchor::MouseButton, triggerBtn);
    }

    // Detect any mouse button held down globally during coasting (optionally
    // ignoring the active trigger button when still held from a trailing
    // Ctrl-first release)
    static bool IsForeignCoastCancelClickPressed(
        bool ignoreTriggerBtn,
        ScrollTypes::TriggerButton triggerBtn) {
        return IsNonIgnoredMouseButtonDown(ignoreTriggerBtn, triggerBtn);
    }

    // Detect navigation or cancel keys pressed during hands-free cruising
    static bool IsInterruptKeyPressed() {
        static constexpr int kInterruptKeys[] = {
            VK_ESCAPE, VK_RETURN, VK_SPACE, VK_TAB,  VK_LEFT, VK_UP,
            VK_RIGHT,  VK_DOWN,   VK_PRIOR, VK_NEXT, VK_HOME, VK_END};
        for (int vk : kInterruptKeys) {
            if (IsVkCurrentlyDown(vk)) {
                return true;
            }
        }
        return false;
    }

    // Return the top-level root window for a given HWND
    static HWND GetWindowRoot(HWND hWnd) {
        if (!hWnd) {
            return nullptr;
        }
        HWND hRoot = GetAncestor(hWnd, GA_ROOT);
        return hRoot ? hRoot : hWnd;
    }

    // Verify that a window handle is alive and belongs to the current process
    static bool IsSameProcessWindow(HWND hWnd) {
        if (!hWnd || !IsWindow(hWnd)) {
            return false;
        }
        DWORD pid = 0;
        GetWindowThreadProcessId(hWnd, &pid);
        return pid == GetCurrentProcessId();
    }

    // Case-insensitively check whether a Win32 class name represents a RichEdit
    // control
    static bool IsRichEditClass(const WCHAR* cls) {
        if (!cls) {
            return false;
        }
        WCHAR lowerCls[64] = {};
        for (int i = 0; cls[i] && i < 63; ++i) {
            lowerCls[i] = static_cast<WCHAR>(towlower(cls[i]));
        }
        return wcsstr(lowerCls, L"richedit") != nullptr;
    }

    // Match non-scrollable Windows shell root windows (Taskbar, thumbnails,
    // tray overflow) inside explorer.exe so taskbar clicks never hijack
    static bool IsBypassedShellRootClass(const WCHAR* cls) {
        return (_wcsicmp(cls, L"Shell_TrayWnd") == 0 ||
                _wcsicmp(cls, L"Shell_SecondaryTrayWnd") == 0 ||
                _wcsicmp(cls, L"TaskListThumbnailWnd") == 0 ||
                _wcsicmp(cls, L"NotifyIconOverflowWindow") == 0 ||
                _wcsicmp(cls, L"TopLevelWindowForOverflowXamlIsland") == 0);
    }

    // Detect non-scrollable Win32 Edit / single-line RichEdit controls, popup
    // menus, and Taskbar surfaces so clicks pass straight through natively
    static bool ShouldBypassControl(HWND hWnd) {
        if (!hWnd || !IsWindow(hWnd)) {
            return false;
        }

        WCHAR cls[64] = {};
        if (GetClassNameW(hWnd, cls, ARRAYSIZE(cls)) <= 0) {
            return false;
        }

        // Never hijack standard Win32 popup context menus
        if (_wcsicmp(cls, L"#32768") == 0) {
            return true;
        }

        // Bypass Windows Taskbar, thumbnail previews, and tray overflow flyouts
        HWND hRoot = GetWindowRoot(hWnd);
        if (hRoot && hRoot != hWnd) {
            WCHAR rootCls[64] = {};
            if (GetClassNameW(hRoot, rootCls, ARRAYSIZE(rootCls)) > 0 &&
                IsBypassedShellRootClass(rootCls)) {
                return true;
            }
        } else if (IsBypassedShellRootClass(cls)) {
            return true;
        }

        const LONG_PTR style = GetWindowLongPtrW(hWnd, GWL_STYLE);
        const bool isMultiLine = (style & ES_MULTILINE) != 0;

        if (_wcsicmp(cls, L"Edit") == 0) {
            // Single-line Edit controls cannot scroll vertically
            if (!isMultiLine) {
                return true;
            }
            // Multi-line Edit controls without scrollbar styles (such as File
            // Explorer's Icon-view inline rename box) are not scrollable
            if ((style & (WS_VSCROLL | WS_HSCROLL)) == 0) {
                return true;
            }
            return false;
        }

        // Windows 11 Notepad's RichEditD2DPT does not set ES_MULTILINE in
        // GWL_STYLE; always keep it enabled as a scrollable document surface
        if (_wcsicmp(cls, L"RichEditD2DPT") == 0) {
            return false;
        }

        if (IsRichEditClass(cls) && !isMultiLine) {
            // Single-line classic RichEdit inputs are bypassed; multi-line
            // RichEdit editors remain enabled
            return true;
        }

        return false;
    }

    // Verify target window stays alive, visible, unminimized, and foreground
    // throughout inertial coasting
    static bool IsWindowValidForCoast(HWND hTarget,
                                      HWND hRoot,
                                      HWND& trackedForeground) {
        if (!IsSameProcessWindow(hTarget)) {
            return false;
        }
        if (hRoot &&
            (!IsWindow(hRoot) || !IsWindowVisible(hRoot) || IsIconic(hRoot))) {
            return false;
        }
        HWND currentFg = GetForegroundWindow();
        if (hRoot && currentFg == hRoot) {
            trackedForeground = hRoot;
            return true;
        }
        if (trackedForeground && currentFg != trackedForeground) {
            return false;
        }
        return true;
    }

    // Resolve the scroll target HWND safely within the current process and
    // detect discrete controls
    static bool ResolveScrollTarget(POINT pt,
                                    HWND fallbackHwnd,
                                    HWND& outTarget) {
        HWND hTarget = WindowFromPoint(pt);
        if (!IsSameProcessWindow(hTarget)) {
            hTarget =
                IsSameProcessWindow(fallbackHwnd) ? fallbackHwnd : nullptr;
        }
        if (!hTarget) {
            outTarget = nullptr;
            return false;
        }

        // Redirect list-view column header drags to the parent list-view
        // control
        WCHAR cls[64] = {};
        GetClassNameW(hTarget, cls, ARRAYSIZE(cls));
        if (_wcsicmp(cls, L"SysHeader32") == 0) {
            HWND hParent = GetParent(hTarget);
            if (IsSameProcessWindow(hParent)) {
                hTarget = hParent;
                GetClassNameW(hTarget, cls, ARRAYSIZE(cls));
            }
        }

        outTarget = hTarget;

        // Match classic Win32 controls that prefer discrete line/character
        // scroll steps
        return (_wcsicmp(cls, L"SysListView32") == 0 ||
                _wcsicmp(cls, L"SysTreeView32") == 0 ||
                _wcsicmp(cls, L"Edit") == 0 || _wcsicmp(cls, L"ListBox") == 0 ||
                IsRichEditClass(cls));
    }

    // Extract whole scroll steps from floating-point accumulator while
    // preserving remainder
    static int TakeWholeSteps(double& accum, int step) {
        if (step <= 0) {
            return 0;
        }
        int notches = static_cast<int>(accum / step);
        if (notches != 0) {
            accum -= static_cast<double>(notches) * static_cast<double>(step);
            return notches;
        }
        return 0;
    }

    // Send discrete scrollbar messages safely without cross-thread SendMessage
    // deadlocks
    static void SendDiscreteScrollMessage(HWND hTarget, UINT msg, WPARAM cmd) {
        if (!IsSameProcessWindow(hTarget)) {
            return;
        }
        if (GetWindowThreadProcessId(hTarget, nullptr) ==
            GetCurrentThreadId()) {
            SendMessageW(hTarget, msg, cmd, 0);
        } else {
            PostMessageW(hTarget, msg, cmd, 0);
        }
    }

    // Notify discrete Win32 controls when a scroll sequence finishes
    static void EndDiscreteScroll(HWND hTarget, bool isDiscrete) {
        if (isDiscrete && IsSameProcessWindow(hTarget)) {
            SendDiscreteScrollMessage(hTarget, WM_VSCROLL, SB_ENDSCROLL);
            SendDiscreteScrollMessage(hTarget, WM_HSCROLL, SB_ENDSCROLL);
        }
    }

    // Inject hardware-level masked mouse wheel input as a fallback
    static void SendMaskedWheelInput(int delta, DWORD wheelFlag) {
        if (delta == 0) {
            return;
        }
        INPUT input = {};
        input.type = INPUT_MOUSE;
        input.mi.dwFlags = wheelFlag;
        input.mi.mouseData = static_cast<DWORD>(static_cast<LONG>(delta));
        input.mi.dwExtraInfo = ScrollTypes::kMaskExtraInfo;
        SendInput(1, &input, sizeof(INPUT));
    }

    // Dispatch vertical or horizontal scroll increments to discrete controls or
    // modern wheel targets
    static void DispatchAxis(int notchCount,
                             HWND hTarget,
                             bool isDiscrete,
                             bool smoothWheel,
                             POINT pt,
                             bool horizontal,
                             bool allowSendInputFallback,
                             int smoothChunkSize) {
        if (notchCount == 0) {
            return;
        }
        if (isDiscrete && hTarget) {
            if (!IsSameProcessWindow(hTarget)) {
                return;
            }
            const UINT discreteMsg = horizontal ? WM_HSCROLL : WM_VSCROLL;
            const WPARAM cmd =
                horizontal ? ((notchCount > 0) ? SB_LINERIGHT : SB_LINELEFT)
                           : ((notchCount > 0) ? SB_LINEUP : SB_LINEDOWN);
            const int count = std::min(std::abs(notchCount), 64);
            for (int i = 0; i < count; ++i) {
                SendDiscreteScrollMessage(hTarget, discreteMsg, cmd);
            }
            return;
        }

        // Clamp wheel delta to signed 16-bit bounds to avoid HIWORD wraparound
        const int chunkSize = smoothWheel ? smoothChunkSize : WHEEL_DELTA;
        const long long rawDelta = static_cast<long long>(notchCount) *
                                   static_cast<long long>(chunkSize);
        const int delta = static_cast<int>(
            std::clamp<long long>(rawDelta, -ScrollTypes::kMaxWheelDelta,
                                  ScrollTypes::kMaxWheelDelta));

        if (hTarget && !IsSameProcessWindow(hTarget)) {
            return;
        }
        if (hTarget) {
            const UINT wheelMsg = horizontal ? WM_MOUSEHWHEEL : WM_MOUSEWHEEL;
            const WPARAM wp = MAKEWPARAM(0, delta);
            const LPARAM lp = MAKELPARAM(pt.x, pt.y);
            SynthWheelTracker::Record(wheelMsg, wp, lp);
            if (PostMessageW(hTarget, wheelMsg, wp, lp)) {
                return;
            }
        }
        if (allowSendInputFallback) {
            SendMaskedWheelInput(
                delta, horizontal ? MOUSEEVENTF_HWHEEL : MOUSEEVENTF_WHEEL);
        }
    }

    // Dispatch vertical scroll increments
    static void DispatchVertical(
        int notchCount,
        HWND hTarget,
        bool isDiscrete,
        bool smoothWheel,
        POINT pt,
        bool allowSendInputFallback = true,
        int smoothChunkSize = ScrollTypes::kSmoothScrollChunk) {
        DispatchAxis(notchCount, hTarget, isDiscrete, smoothWheel, pt, false,
                     allowSendInputFallback, smoothChunkSize);
    }

    // Dispatch horizontal scroll increments
    static void DispatchHorizontal(
        int notchCount,
        HWND hTarget,
        bool isDiscrete,
        bool smoothWheel,
        POINT pt,
        bool allowSendInputFallback = true,
        int smoothChunkSize = ScrollTypes::kSmoothScrollChunk) {
        DispatchAxis(notchCount, hTarget, isDiscrete, smoothWheel, pt, true,
                     allowSendInputFallback, smoothChunkSize);
    }

    // Ask the owning GUI thread to refresh its cursor after background cruising
    // ends
    static void RequestGuiCursorRefresh(HWND hTarget) {
        POINT pt = {};
        if (GetCursorPos(&pt)) {
            HWND hUnder = WindowFromPoint(pt);
            if (IsSameProcessWindow(hUnder)) {
                PostMessageW(hUnder, WM_SETCURSOR,
                             reinterpret_cast<WPARAM>(hUnder),
                             MAKELPARAM(HTCLIENT, WM_MOUSEMOVE));
                return;
            }
        }
        if (IsSameProcessWindow(hTarget)) {
            PostMessageW(hTarget, WM_SETCURSOR,
                         reinterpret_cast<WPARAM>(hTarget),
                         MAKELPARAM(HTCLIENT, WM_MOUSEMOVE));
        }
    }
};

// Manage the shared background worker thread for continuous cruising and
// inertial coasting
struct CruiseController {
    // VSync-locked frame pacer (DwmFlush) with power-safe high-resolution
    // waitable timer fallback: loads dwmapi lazily on the worker thread, stays
    // unarmed while idle, and guards against immediate returns in RDP/sleep
    struct HighResPacer {
        using DwmFlush_t = HRESULT(WINAPI*)();
        static constexpr DWORD kHighResTimerFlag = 0x00000002;
        static constexpr DWORD kLoadSearchSystem32 = 0x00000800;

        HMODULE hDwmApi;
        DwmFlush_t pDwmFlush;
        HANDLE hTimer;
        int fastFlushStreak;

        HighResPacer()
            : hDwmApi(nullptr),
              pDwmFlush(nullptr),
              hTimer(nullptr),
              fastFlushStreak(0) {
            hDwmApi =
                LoadLibraryExW(L"dwmapi.dll", nullptr, kLoadSearchSystem32);
            if (hDwmApi) {
                pDwmFlush = reinterpret_cast<DwmFlush_t>(
                    GetProcAddress(hDwmApi, "DwmFlush"));
            }
            hTimer = CreateWaitableTimerExW(nullptr, nullptr, kHighResTimerFlag,
                                            TIMER_MODIFY_STATE | SYNCHRONIZE);
        }

        ~HighResPacer() {
            if (hTimer) {
                CancelWaitableTimer(hTimer);
                CloseHandle(hTimer);
                hTimer = nullptr;
            }
            if (hDwmApi) {
                FreeLibrary(hDwmApi);
                hDwmApi = nullptr;
                pDwmFlush = nullptr;
            }
        }

        HighResPacer(const HighResPacer&) = delete;
        HighResPacer& operator=(const HighResPacer&) = delete;

        // Sleep for intervalMs while staying immediately wakeable by stopEvent
        bool WaitInterruptible(HANDLE stopEvent, int intervalMs) {
            if (WaitForSingleObject(stopEvent, 0) == WAIT_OBJECT_0) {
                return false;
            }
            if (hTimer) {
                LARGE_INTEGER dueTime = {};
                dueTime.QuadPart = -static_cast<LONGLONG>(intervalMs) * 10000LL;
                if (SetWaitableTimer(hTimer, &dueTime, 0, nullptr, nullptr,
                                     FALSE)) {
                    HANDLE waitHandles[2] = {stopEvent, hTimer};
                    DWORD res =
                        WaitForMultipleObjects(2, waitHandles, FALSE, INFINITE);
                    if (res == WAIT_OBJECT_0 || res == WAIT_FAILED) {
                        CancelWaitableTimer(hTimer);
                        return false;
                    }
                    return true;
                }
            }
            return WaitForSingleObject(stopEvent,
                                       static_cast<DWORD>(intervalMs)) !=
                   WAIT_OBJECT_0;
        }

        // Wait for the next display VSync via DwmFlush, automatically falling
        // back to WaitInterruptible if DWM isn't pacing
        bool WaitNextFrame(HANDLE stopEvent, int fallbackIntervalMs) {
            if (WaitForSingleObject(stopEvent, 0) == WAIT_OBJECT_0) {
                return false;
            }
            if (pDwmFlush) {
                const int64_t t0 = VelocityTracker::NowQpc();
                const HRESULT hr = pDwmFlush();
                if (WaitForSingleObject(stopEvent, 0) == WAIT_OBJECT_0) {
                    return false;
                }
                const double elapsedMs = VelocityTracker::QpcDeltaSec(
                                             t0, VelocityTracker::NowQpc()) *
                                         1000.0;
                if (SUCCEEDED(hr)) {
                    if (elapsedMs >= 1.5) {
                        fastFlushStreak = 0;
                        return true;
                    }
                    // Allow a single short wake when initially locking phase,
                    // then stay on the timer fallback until VSync paces again
                    if (fastFlushStreak == 0) {
                        fastFlushStreak = 1;
                        return true;
                    }
                }
            }
            return WaitInterruptible(stopEvent, fallbackIntervalMs);
        }
    };

    // Compute signed scroll-directed pixel velocity matching current cruising
    // rate (returns 0.0 if within deadzone or out of bounds)
    static double ComputeCruiseCoastVelocity(
        const ScrollTypes::CruiseContext& ctx,
        POINT curPt) {
        if (!ctx.enable_inertia) {
            return 0.0;
        }
        if (!ctx.allow_out_of_bounds && !PtInRect(&ctx.windowBounds, curPt)) {
            return 0.0;
        }

        // Match QPC-integrated cruising rates: 1.75 notches/sec for wheel
        // targets and 5.25 lines/sec for discrete Win32 controls
        const double rateMultiplier = ctx.isDiscrete ? 5.25 : 1.75;

        if (ctx.axis == ScrollTypes::DragAxis::VerticalOnly) {
            const int distY = curPt.y - ctx.anchorPt.y;
            if (std::abs(distY) < ctx.deadzone) {
                return 0.0;
            }
            const double dirY = ctx.touch_style ? 1.0 : -1.0;
            return std::clamp(
                static_cast<double>(distY) * dirY * rateMultiplier,
                -ScrollTypes::kMaxLaunchSpeedPxPerSec,
                ScrollTypes::kMaxLaunchSpeedPxPerSec);
        }

        if (ctx.axis == ScrollTypes::DragAxis::HorizontalOnly &&
            ctx.enable_horizontal) {
            const int distX = curPt.x - ctx.anchorPt.x;
            if (std::abs(distX) < ctx.deadzone) {
                return 0.0;
            }
            const double dirX = ctx.touch_style ? -1.0 : 1.0;
            return std::clamp(
                static_cast<double>(distX) * dirX * rateMultiplier,
                -ScrollTypes::kMaxLaunchSpeedPxPerSec,
                ScrollTypes::kMaxLaunchSpeedPxPerSec);
        }

        return 0.0;
    }

    // Lazily create the single background worker thread while holding stateCs
    static bool EnsureWorkerThreadLocked() {
        if (RuntimeState::shuttingDown || !RuntimeState::stopEvent ||
            !RuntimeState::cruiseEvent) {
            return false;
        }
        if (!RuntimeState::hCruiseThread) {
            RuntimeState::hCruiseThread =
                CreateThread(nullptr, 0, WorkerThreadProc, nullptr, 0, nullptr);
            if (!RuntimeState::hCruiseThread) {
                return false;
            }
        }
        return true;
    }

    // Populate CoastContext and expose Coasting state while holding stateCs
    static bool StartCoastLocked(double velocityPxPerSec,
                                 const ScrollTypes::SettingsSnapshot& cfg,
                                 ScrollTypes::DragAxis axis,
                                 HWND targetHwnd,
                                 HWND rootHwnd,
                                 bool isDiscrete,
                                 POINT dispatchPt,
                                 bool ctrlHeldFromDrag,
                                 bool setDrainGrace) {
        if (!targetHwnd || !ScrollDispatcher::IsSameProcessWindow(targetHwnd)) {
            return false;
        }
        if (!EnsureWorkerThreadLocked()) {
            return false;
        }

        const uint32_t nextGen =
            RuntimeState::cruiseGen.fetch_add(1, std::memory_order_acq_rel) + 1;

        RuntimeState::coastCtx.velocityPxPerSec =
            std::clamp(velocityPxPerSec, -ScrollTypes::kMaxLaunchSpeedPxPerSec,
                       ScrollTypes::kMaxLaunchSpeedPxPerSec);
        RuntimeState::coastCtx.tauSec =
            ScrollTypes::ComputeInertiaTauSec(cfg.inertia_glide);
        RuntimeState::coastCtx.pixels_per_notch = cfg.pixels_per_notch;
        RuntimeState::coastCtx.smooth_wheel = cfg.smooth_wheel;
        RuntimeState::coastCtx.enable_horizontal = cfg.enable_horizontal;
        RuntimeState::coastCtx.isDiscrete = isDiscrete;
        RuntimeState::coastCtx.axis = axis;
        RuntimeState::coastCtx.targetHwnd = targetHwnd;
        RuntimeState::coastCtx.rootHwnd = rootHwnd;
        RuntimeState::coastCtx.initialForeground = GetForegroundWindow();
        RuntimeState::coastCtx.dispatchPt = dispatchPt;
        RuntimeState::coastCtx.generation = nextGen;

        SharedCruiseManager::ClearSelf();
        RuntimeState::ctrlHeldFromDrag.store(ctrlHeldFromDrag,
                                             std::memory_order_release);
        if (setDrainGrace) {
            RuntimeState::lastScrollEndTime.store(GetTickCount64(),
                                                  std::memory_order_relaxed);
        }

        RuntimeState::state.store(ScrollTypes::ScrollState::Coasting,
                                  std::memory_order_release);
        SetEvent(RuntimeState::cruiseEvent);
        return true;
    }

    // Finalize cruise state safely from the worker thread only if the active
    // generation still matches this worker pass
    static void EndCruiseFromWorker(const ScrollTypes::CruiseContext& ctx) {
        bool ended = false;
        {
            ScopedCriticalSection lock(&RuntimeState::stateCs);
            if (RuntimeState::cruiseGen.load(std::memory_order_relaxed) ==
                    ctx.generation &&
                RuntimeState::state.load(std::memory_order_relaxed) ==
                    ScrollTypes::ScrollState::Cruising) {
                SharedCruiseManager::ClearSelf();
                RuntimeState::lastScrollEndTime.store(
                    GetTickCount64(), std::memory_order_relaxed);
                RuntimeState::ctrlHeldFromDrag.store(false,
                                                     std::memory_order_release);
                RuntimeState::state.store(ScrollTypes::ScrollState::Idle,
                                          std::memory_order_release);
                if (RuntimeState::scrollTargetHwnd == ctx.targetHwnd) {
                    RuntimeState::scrollTargetHwnd = nullptr;
                    RuntimeState::scrollTargetIsDiscrete = false;
                }
                ended = true;
            }
        }
        if (ended) {
            ScrollDispatcher::EndDiscreteScroll(ctx.targetHwnd, ctx.isDiscrete);
            ScrollDispatcher::RequestGuiCursorRefresh(ctx.targetHwnd);
        }
    }

    // Hand off a naturally ended cruise (anchor released) into inertial
    // coasting from the worker thread, or stop cleanly if velocity is too low
    static void HandoffCruiseToCoastFromWorker(
        const ScrollTypes::CruiseContext& ctx,
        POINT curPt) {
        const double coastVel = ComputeCruiseCoastVelocity(ctx, curPt);
        const double minCoastSpeed = std::max(
            ScrollTypes::kMinCruiseLaunchSpeedPxPerSec,
            ScrollTypes::ComputeCoastStopSpeed(ctx.isDiscrete, ctx.smooth_wheel,
                                               ctx.pixels_per_notch));
        const bool canCoast =
            std::abs(coastVel) > minCoastSpeed &&
            ScrollDispatcher::IsSameProcessWindow(ctx.targetHwnd);

        bool transitionedToCoast = false;
        bool endedToIdle = false;
        {
            ScopedCriticalSection lock(&RuntimeState::stateCs);
            if (RuntimeState::cruiseGen.load(std::memory_order_relaxed) ==
                    ctx.generation &&
                RuntimeState::state.load(std::memory_order_relaxed) ==
                    ScrollTypes::ScrollState::Cruising) {
                SharedCruiseManager::ClearSelf();
                if (canCoast) {
                    ScrollTypes::SettingsSnapshot coastCfg =
                        SettingsManager::Snapshot();
                    coastCfg.inertia_glide = ctx.inertia_glide;
                    coastCfg.pixels_per_notch = ctx.pixels_per_notch;
                    coastCfg.smooth_wheel = ctx.smooth_wheel;
                    coastCfg.enable_horizontal = ctx.enable_horizontal;

                    const bool setDrain =
                        (ctx.anchor == ScrollTypes::CruiseAnchor::Ctrl);
                    transitionedToCoast = StartCoastLocked(
                        coastVel, coastCfg, ctx.axis, ctx.targetHwnd,
                        ctx.rootHwnd, ctx.isDiscrete, ctx.anchorPt, false,
                        setDrain);
                }

                if (!transitionedToCoast) {
                    RuntimeState::lastScrollEndTime.store(
                        GetTickCount64(), std::memory_order_relaxed);
                    RuntimeState::ctrlHeldFromDrag.store(
                        false, std::memory_order_release);
                    RuntimeState::state.store(ScrollTypes::ScrollState::Idle,
                                              std::memory_order_release);
                    if (RuntimeState::scrollTargetHwnd == ctx.targetHwnd) {
                        RuntimeState::scrollTargetHwnd = nullptr;
                        RuntimeState::scrollTargetIsDiscrete = false;
                    }
                    endedToIdle = true;
                }
            }
        }

        if (endedToIdle) {
            ScrollDispatcher::EndDiscreteScroll(ctx.targetHwnd, ctx.isDiscrete);
        }
        if (transitionedToCoast || endedToIdle) {
            ScrollDispatcher::RequestGuiCursorRefresh(ctx.targetHwnd);
        }
    }

    // Finalize coast state safely from the worker thread only if the active
    // generation still matches this worker pass
    static void EndCoastFromWorker(const ScrollTypes::CoastContext& ctx) {
        bool ended = false;
        {
            ScopedCriticalSection lock(&RuntimeState::stateCs);
            if (RuntimeState::cruiseGen.load(std::memory_order_relaxed) ==
                    ctx.generation &&
                RuntimeState::state.load(std::memory_order_relaxed) ==
                    ScrollTypes::ScrollState::Coasting) {
                if (RuntimeState::ctrlHeldFromDrag.exchange(
                        false, std::memory_order_acq_rel)) {
                    RuntimeState::lastScrollEndTime.store(
                        GetTickCount64(), std::memory_order_relaxed);
                }
                RuntimeState::state.store(ScrollTypes::ScrollState::Idle,
                                          std::memory_order_release);
                if (RuntimeState::scrollTargetHwnd == ctx.targetHwnd) {
                    RuntimeState::scrollTargetHwnd = nullptr;
                    RuntimeState::scrollTargetIsDiscrete = false;
                }
                ended = true;
            }
        }
        if (ended) {
            ScrollDispatcher::EndDiscreteScroll(ctx.targetHwnd, ctx.isDiscrete);
        }
    }

    // Run VSync-paced, QPC dt-integrated hands-free cruising loop
    static bool RunCruiseLoop(const ScrollTypes::CruiseContext& ctx,
                              HighResPacer& pacer) {
        double cruiseAccumY = 0.0;
        double cruiseAccumX = 0.0;
        ULONGLONG remoteButtonDownSince = 0;
        int64_t prevQpc = VelocityTracker::NowQpc();

        while (RuntimeState::state.load(std::memory_order_acquire) ==
                   ScrollTypes::ScrollState::Cruising &&
               RuntimeState::cruiseGen.load(std::memory_order_acquire) ==
                   ctx.generation) {
            if (WaitForSingleObject(RuntimeState::stopEvent, 0) ==
                WAIT_OBJECT_0) {
                SharedCruiseManager::ClearSelf();
                return false;
            }

            // Stop immediately if a remote hooked process swallowed a cancel
            // click and cleared our shared cruisingPid
            if (ctx.anchor == ScrollTypes::CruiseAnchor::Ctrl) {
                if (!SharedCruiseManager::IsSelfStillCruising()) {
                    EndCruiseFromWorker(ctx);
                    return true;
                }
                SharedCruiseManager::PublishHeartbeat();
            }

            // Hard-stop if the target window closed, an interrupt key fired,
            // or Ctrl was pressed down during Mouse-Button-anchored cruising
            const bool ctrlPressedDuringBtnCruise =
                (ctx.anchor == ScrollTypes::CruiseAnchor::MouseButton &&
                 ScrollDispatcher::IsCtrlPhysicallyDown());
            if ((ctx.targetHwnd &&
                 !ScrollDispatcher::IsSameProcessWindow(ctx.targetHwnd)) ||
                ScrollDispatcher::IsInterruptKeyPressed() ||
                ctrlPressedDuringBtnCruise) {
                EndCruiseFromWorker(ctx);
                return true;
            }

            POINT curPt = {};
            if (!GetCursorPos(&curPt)) {
                EndCruiseFromWorker(ctx);
                return true;
            }

            // Normal anchor release transitions smoothly into inertia if
            // enabled
            const bool anchorReleased =
                (ctx.anchor == ScrollTypes::CruiseAnchor::Ctrl &&
                 !ScrollDispatcher::IsCtrlPhysicallyDown()) ||
                (ctx.anchor == ScrollTypes::CruiseAnchor::MouseButton &&
                 !ScrollDispatcher::IsTriggerButtonPhysicallyDown(
                     ctx.triggerButton));
            if (anchorReleased) {
                HandoffCruiseToCoastFromWorker(ctx, curPt);
                return true;
            }

            // Clicks on this process's windows are cancelled and swallowed by
            // ProcessMessage (and with MouseButton anchor, SetCapture routes
            // all clicks there). For Ctrl-anchored clicks over ANOTHER process:
            // - If that process is unhooked/UWP/elevated, stop immediately.
            // - If that process has our mod hooked at the same elevation, let
            //   its ProcessMessage swallow the click and clear
            //   SharedCruiseManager first, with an 80 ms fallback if hung.
            if (ctx.anchor == ScrollTypes::CruiseAnchor::Ctrl) {
                if (ScrollDispatcher::IsCancelMouseButtonPressed(
                        ctx.anchor, ctx.triggerButton)) {
                    HWND hPointWnd = WindowFromPoint(curPt);
                    if (!ScrollDispatcher::IsSameProcessWindow(hPointWnd)) {
                        if (!SharedCruiseManager::IsWindowInHookedProcess(
                                hPointWnd)) {
                            EndCruiseFromWorker(ctx);
                            return true;
                        }
                        ULONGLONG now = GetTickCount64();
                        if (remoteButtonDownSince == 0) {
                            remoteButtonDownSince = now;
                        } else if (now >= remoteButtonDownSince &&
                                   (now - remoteButtonDownSince) >= 80) {
                            EndCruiseFromWorker(ctx);
                            return true;
                        }
                    }
                } else {
                    remoteButtonDownSince = 0;
                }
            }

            if (!ctx.allow_out_of_bounds &&
                !PtInRect(&ctx.windowBounds, curPt)) {
                EndCruiseFromWorker(ctx);
                return true;
            }

            const int64_t nowQpc = VelocityTracker::NowQpc();
            double dt = VelocityTracker::QpcDeltaSec(prevQpc, nowQpc);
            prevQpc = nowQpc;
            dt = std::clamp(dt, 0.0, 0.050);

            if (dt > 0.0) {
                int distX = (ctx.axis == ScrollTypes::DragAxis::HorizontalOnly)
                                ? (curPt.x - ctx.anchorPt.x)
                                : 0;
                int distY = (ctx.axis == ScrollTypes::DragAxis::VerticalOnly)
                                ? (curPt.y - ctx.anchorPt.y)
                                : 0;

                // Accumulate and dispatch vertical or horizontal cruise steps
                // using real elapsed dt so speed is timer-resolution
                // independent
                if (ctx.axis == ScrollTypes::DragAxis::VerticalOnly &&
                    std::abs(distY) >= ctx.deadzone) {
                    const double directionY = ctx.touch_style ? 1.0 : -1.0;
                    const double notchRateY =
                        static_cast<double>(distY) / ctx.pixels_per_notch;

                    if (ctx.isDiscrete) {
                        cruiseAccumY += notchRateY * directionY * 5.25 * dt;
                        if (int lines = ScrollDispatcher::TakeWholeSteps(
                                cruiseAccumY, 1)) {
                            ScrollDispatcher::DispatchVertical(
                                lines, ctx.targetHwnd, true, ctx.smooth_wheel,
                                ctx.anchorPt);
                        }
                    } else {
                        cruiseAccumY +=
                            notchRateY * directionY * WHEEL_DELTA * 1.75 * dt;
                        const int step = ctx.smooth_wheel
                                             ? ScrollTypes::kWorkerSmoothChunk
                                             : WHEEL_DELTA;
                        if (int chunks = ScrollDispatcher::TakeWholeSteps(
                                cruiseAccumY, step)) {
                            ScrollDispatcher::DispatchVertical(
                                chunks, ctx.targetHwnd, false, ctx.smooth_wheel,
                                ctx.anchorPt, true, step);
                        }
                    }
                } else if (ctx.axis == ScrollTypes::DragAxis::HorizontalOnly &&
                           ctx.enable_horizontal &&
                           std::abs(distX) >= ctx.deadzone) {
                    const double directionX = ctx.touch_style ? -1.0 : 1.0;
                    const double notchRateX =
                        static_cast<double>(distX) / ctx.pixels_per_notch;

                    if (ctx.isDiscrete) {
                        cruiseAccumX += notchRateX * directionX * 5.25 * dt;
                        if (int chars = ScrollDispatcher::TakeWholeSteps(
                                cruiseAccumX, 1)) {
                            ScrollDispatcher::DispatchHorizontal(
                                chars, ctx.targetHwnd, true, ctx.smooth_wheel,
                                ctx.anchorPt);
                        }
                    } else {
                        cruiseAccumX +=
                            notchRateX * directionX * WHEEL_DELTA * 1.75 * dt;
                        const int step = ctx.smooth_wheel
                                             ? ScrollTypes::kWorkerSmoothChunk
                                             : WHEEL_DELTA;
                        if (int chunks = ScrollDispatcher::TakeWholeSteps(
                                cruiseAccumX, step)) {
                            ScrollDispatcher::DispatchHorizontal(
                                chunks, ctx.targetHwnd, false, ctx.smooth_wheel,
                                ctx.anchorPt, true, step);
                        }
                    }
                }
            }

            if (!pacer.WaitNextFrame(RuntimeState::stopEvent,
                                     ScrollTypes::kWorkerTickMs)) {
                SharedCruiseManager::ClearSelf();
                return false;
            }
        }
        return true;
    }

    // Run power-safe, QPC-integrated exponential decay loop for inertial
    // coasting without altering global OS timer resolution
    static bool RunCoastLoop(const ScrollTypes::CoastContext& ctx,
                             HighResPacer& pacer) {
        double vel = ctx.velocityPxPerSec;
        double coastAccum = 0.0;
        const double stopSpeed = ScrollTypes::ComputeCoastStopSpeed(
            ctx.isDiscrete, ctx.smooth_wheel, ctx.pixels_per_notch);

        const int64_t startQpc = VelocityTracker::NowQpc();
        int64_t prevQpc = startQpc;
        HWND trackedForeground = ctx.initialForeground;

        while (RuntimeState::state.load(std::memory_order_acquire) ==
                   ScrollTypes::ScrollState::Coasting &&
               RuntimeState::cruiseGen.load(std::memory_order_acquire) ==
                   ctx.generation) {
            if (!pacer.WaitNextFrame(RuntimeState::stopEvent,
                                     ScrollTypes::kWorkerTickMs)) {
                return false;
            }

            if (RuntimeState::state.load(std::memory_order_acquire) !=
                    ScrollTypes::ScrollState::Coasting ||
                RuntimeState::cruiseGen.load(std::memory_order_acquire) !=
                    ctx.generation) {
                return true;
            }

            // Release Ctrl shield promptly if Ctrl was physically lifted
            if (RuntimeState::ctrlHeldFromDrag.load(
                    std::memory_order_acquire) &&
                !ScrollDispatcher::IsCtrlPhysicallyDown()) {
                RuntimeState::lastScrollEndTime.store(
                    GetTickCount64(), std::memory_order_relaxed);
                RuntimeState::ctrlHeldFromDrag.store(false,
                                                     std::memory_order_release);
            }

            // Abort permanently on focus loss, minimize, or target window close
            if (!ScrollDispatcher::IsWindowValidForCoast(
                    ctx.targetHwnd, ctx.rootHwnd, trackedForeground)) {
                EndCoastFromWorker(ctx);
                return true;
            }

            // Silently stop coasting if the user clicks on another app or the
            // taskbar without swallowing that foreign click
            const bool ignoreTriggerBtn =
                RuntimeState::swallowTriggerButtonUp.load(
                    std::memory_order_acquire);
            const ScrollTypes::TriggerButton activeBtn =
                RuntimeState::activeTriggerButton.load(
                    std::memory_order_acquire);
            if (ScrollDispatcher::IsForeignCoastCancelClickPressed(
                    ignoreTriggerBtn, activeBtn)) {
                POINT curPt = {};
                if (GetCursorPos(&curPt)) {
                    HWND hUnder = WindowFromPoint(curPt);
                    if (!ScrollDispatcher::IsSameProcessWindow(hUnder)) {
                        EndCoastFromWorker(ctx);
                        return true;
                    }
                }
            }

            const int64_t nowQpc = VelocityTracker::NowQpc();
            const double totalSec =
                VelocityTracker::QpcDeltaSec(startQpc, nowQpc);
            double dt = VelocityTracker::QpcDeltaSec(prevQpc, nowQpc);
            prevQpc = nowQpc;

            if (totalSec >= ScrollTypes::kMaxCoastDurationSec ||
                std::abs(vel) < stopSpeed) {
                EndCoastFromWorker(ctx);
                return true;
            }

            dt = std::clamp(dt, 0.0005, 0.050);

            // Analytical exponential integral: exact distance across any
            // monitor refresh rate or timer wake granularity
            const double decay = std::exp(-dt / ctx.tauSec);
            const double stepPx = vel * ctx.tauSec * (1.0 - decay);
            vel *= decay;

            if (ctx.axis == ScrollTypes::DragAxis::VerticalOnly) {
                if (ctx.isDiscrete) {
                    coastAccum += stepPx / ctx.pixels_per_notch;
                    if (int lines =
                            ScrollDispatcher::TakeWholeSteps(coastAccum, 1)) {
                        ScrollDispatcher::DispatchVertical(
                            lines, ctx.targetHwnd, true, ctx.smooth_wheel,
                            ctx.dispatchPt, false);
                    }
                } else {
                    coastAccum += stepPx * (static_cast<double>(WHEEL_DELTA) /
                                            ctx.pixels_per_notch);
                    const int step = ctx.smooth_wheel
                                         ? ScrollTypes::kWorkerSmoothChunk
                                         : WHEEL_DELTA;
                    if (int chunks = ScrollDispatcher::TakeWholeSteps(
                            coastAccum, step)) {
                        ScrollDispatcher::DispatchVertical(
                            chunks, ctx.targetHwnd, false, ctx.smooth_wheel,
                            ctx.dispatchPt, false, step);
                    }
                }
            } else if (ctx.axis == ScrollTypes::DragAxis::HorizontalOnly &&
                       ctx.enable_horizontal) {
                if (ctx.isDiscrete) {
                    coastAccum += stepPx / ctx.pixels_per_notch;
                    if (int chars =
                            ScrollDispatcher::TakeWholeSteps(coastAccum, 1)) {
                        ScrollDispatcher::DispatchHorizontal(
                            chars, ctx.targetHwnd, true, ctx.smooth_wheel,
                            ctx.dispatchPt, false);
                    }
                } else {
                    coastAccum += stepPx * (static_cast<double>(WHEEL_DELTA) /
                                            ctx.pixels_per_notch);
                    const int step = ctx.smooth_wheel
                                         ? ScrollTypes::kWorkerSmoothChunk
                                         : WHEEL_DELTA;
                    if (int chunks = ScrollDispatcher::TakeWholeSteps(
                            coastAccum, step)) {
                        ScrollDispatcher::DispatchHorizontal(
                            chunks, ctx.targetHwnd, false, ctx.smooth_wheel,
                            ctx.dispatchPt, false, step);
                    }
                }
            }

            if (std::abs(vel) < stopSpeed) {
                EndCoastFromWorker(ctx);
                return true;
            }
        }
        return true;
    }

    // Shared background worker dispatching both Cruising and Coasting phases
    static DWORD WINAPI WorkerThreadProc(LPVOID) {
        HighResPacer pacer;
        HANDLE handles[2] = {RuntimeState::stopEvent,
                             RuntimeState::cruiseEvent};
        while (true) {
            DWORD waitRes = WaitForMultipleObjects(2, handles, FALSE, INFINITE);
            if (waitRes == WAIT_OBJECT_0 || waitRes == WAIT_FAILED) {
                return 0;
            }

            ScrollTypes::ScrollState activeState =
                ScrollTypes::ScrollState::Idle;
            ScrollTypes::CruiseContext cruiseSnapshot = {};
            ScrollTypes::CoastContext coastSnapshot = {};
            {
                ScopedCriticalSection lock(&RuntimeState::stateCs);
                if (RuntimeState::shuttingDown) {
                    return 0;
                }
                activeState =
                    RuntimeState::state.load(std::memory_order_relaxed);
                if (activeState == ScrollTypes::ScrollState::Cruising) {
                    cruiseSnapshot = RuntimeState::cruiseCtx;
                } else if (activeState == ScrollTypes::ScrollState::Coasting) {
                    coastSnapshot = RuntimeState::coastCtx;
                }
            }

            if (activeState == ScrollTypes::ScrollState::Cruising) {
                if (!RunCruiseLoop(cruiseSnapshot, pacer)) {
                    return 0;
                }
            } else if (activeState == ScrollTypes::ScrollState::Coasting) {
                if (!RunCoastLoop(coastSnapshot, pacer)) {
                    return 0;
                }
            }
        }
    }

    // Populate cruise context, publish shared heartbeat BEFORE exposing
    // Cruising state, and lazily create the worker thread under lock protection
    static bool Start(ScrollTypes::CruiseAnchor anchor,
                      ScrollTypes::TriggerButton triggerBtn,
                      const ScrollTypes::SettingsSnapshot& cfg) {
        ScopedCriticalSection lock(&RuntimeState::stateCs);
        if (!EnsureWorkerThreadLocked()) {
            return false;
        }

        const uint32_t nextGen =
            RuntimeState::cruiseGen.fetch_add(1, std::memory_order_acq_rel) + 1;

        RuntimeState::cruiseCtx.anchorPt = RuntimeState::anchorPt;
        RuntimeState::cruiseCtx.windowBounds = RuntimeState::windowBounds;
        RuntimeState::cruiseCtx.pixels_per_notch = cfg.pixels_per_notch;
        RuntimeState::cruiseCtx.deadzone = cfg.deadzone;
        RuntimeState::cruiseCtx.touch_style = cfg.touch_style;
        RuntimeState::cruiseCtx.smooth_wheel = cfg.smooth_wheel;
        RuntimeState::cruiseCtx.enable_horizontal = cfg.enable_horizontal;
        RuntimeState::cruiseCtx.allow_out_of_bounds = cfg.allow_out_of_bounds;
        RuntimeState::cruiseCtx.enable_inertia = cfg.enable_inertia;
        RuntimeState::cruiseCtx.inertia_glide = cfg.inertia_glide;
        RuntimeState::cruiseCtx.axis =
            RuntimeState::activeAxis.load(std::memory_order_relaxed);
        RuntimeState::cruiseCtx.targetHwnd = RuntimeState::scrollTargetHwnd;
        RuntimeState::cruiseCtx.rootHwnd =
            ScrollDispatcher::GetWindowRoot(RuntimeState::scrollTargetHwnd);
        RuntimeState::cruiseCtx.isDiscrete =
            RuntimeState::scrollTargetIsDiscrete;
        RuntimeState::cruiseCtx.anchor = anchor;
        RuntimeState::cruiseCtx.triggerButton = triggerBtn;
        RuntimeState::cruiseCtx.generation = nextGen;

        if (anchor == ScrollTypes::CruiseAnchor::Ctrl) {
            SharedCruiseManager::PublishHeartbeat();
        } else {
            SharedCruiseManager::ClearSelf();
        }

        RuntimeState::ctrlHeldFromDrag.store(false, std::memory_order_release);
        RuntimeState::state.store(ScrollTypes::ScrollState::Cruising,
                                  std::memory_order_release);
        SetEvent(RuntimeState::cruiseEvent);
        return true;
    }

    // Attempt to launch inertial coasting from the just-finished drag gesture
    static bool TryStartCoastFromDrag(const ScrollTypes::SettingsSnapshot& cfg,
                                      bool ctrlStillHeld,
                                      bool setDrainGrace) {
        if (!cfg.enable_inertia) {
            return false;
        }

        ScopedCriticalSection lock(&RuntimeState::stateCs);
        const ScrollTypes::DragAxis axis =
            RuntimeState::activeAxis.load(std::memory_order_relaxed);
        if (axis == ScrollTypes::DragAxis::HorizontalOnly &&
            !cfg.enable_horizontal) {
            return false;
        }

        double rawAxisVel = 0.0;
        double boostedAxisVel = 0.0;
        if (!RuntimeState::velocityTracker.ComputeReleaseVelocity(
                axis, VelocityTracker::NowQpc(), rawAxisVel, boostedAxisVel)) {
            return false;
        }

        // Gate launch on raw hand speed to ignore sub-pixel micro-jitter
        if (std::abs(rawAxisVel) < ScrollTypes::kMinLaunchSpeedPxPerSec) {
            return false;
        }

        const double dir = (axis == ScrollTypes::DragAxis::HorizontalOnly)
                               ? (cfg.touch_style ? -1.0 : 1.0)
                               : (cfg.touch_style ? 1.0 : -1.0);
        const double scrollVel = std::clamp(
            boostedAxisVel * dir, -ScrollTypes::kMaxLaunchSpeedPxPerSec,
            ScrollTypes::kMaxLaunchSpeedPxPerSec);
        const double stopSpeed = ScrollTypes::ComputeCoastStopSpeed(
            RuntimeState::scrollTargetIsDiscrete, cfg.smooth_wheel,
            cfg.pixels_per_notch);
        if (std::abs(scrollVel) <= stopSpeed) {
            return false;
        }

        HWND target = RuntimeState::scrollTargetHwnd;
        HWND root = ScrollDispatcher::GetWindowRoot(
            RuntimeState::captureHwnd ? RuntimeState::captureHwnd : target);
        return StartCoastLocked(scrollVel, cfg, axis, target, root,
                                RuntimeState::scrollTargetIsDiscrete,
                                RuntimeState::anchorPt, ctrlStillHeld,
                                setDrainGrace);
    }

    // Attempt to hand off an active cruise into inertial coasting from the GUI
    // thread when the cruise anchor is released
    static bool TryStartCoastFromCruiseAnchorRelease(
        ScrollTypes::CruiseAnchor expectedAnchor) {
        POINT curPt = {};
        if (!GetCursorPos(&curPt)) {
            return false;
        }

        ScopedCriticalSection lock(&RuntimeState::stateCs);
        const ScrollTypes::ScrollState liveState =
            RuntimeState::state.load(std::memory_order_relaxed);
        if (liveState == ScrollTypes::ScrollState::Coasting) {
            return true;
        }
        if (liveState != ScrollTypes::ScrollState::Cruising) {
            return false;
        }
        const ScrollTypes::CruiseContext& cctx = RuntimeState::cruiseCtx;
        if (cctx.anchor != expectedAnchor || !cctx.enable_inertia) {
            return false;
        }

        const double coastVel = ComputeCruiseCoastVelocity(cctx, curPt);
        const double minCoastSpeed = std::max(
            ScrollTypes::kMinCruiseLaunchSpeedPxPerSec,
            ScrollTypes::ComputeCoastStopSpeed(
                cctx.isDiscrete, cctx.smooth_wheel, cctx.pixels_per_notch));
        if (std::abs(coastVel) <= minCoastSpeed) {
            return false;
        }

        ScrollTypes::SettingsSnapshot coastCfg = SettingsManager::Snapshot();
        coastCfg.inertia_glide = cctx.inertia_glide;
        coastCfg.pixels_per_notch = cctx.pixels_per_notch;
        coastCfg.smooth_wheel = cctx.smooth_wheel;
        coastCfg.enable_horizontal = cctx.enable_horizontal;

        const bool setDrain =
            (expectedAnchor == ScrollTypes::CruiseAnchor::Ctrl);
        return StartCoastLocked(coastVel, coastCfg, cctx.axis, cctx.targetHwnd,
                                cctx.rootHwnd, cctx.isDiscrete, cctx.anchorPt,
                                false, setDrain);
    }
};

// Process intercepted Win32 mouse and keyboard messages for drag-to-scroll
struct InputEngine {
    enum class CruiseCancelFilter : int {
        Any = 0,
        OnlyCtrlAnchor,
        OnlyMouseButtonAnchor
    };

    static bool IsCtrlVk(WPARAM vk) {
        return vk == VK_CONTROL || vk == VK_LCONTROL || vk == VK_RCONTROL;
    }

    static bool IsTriggerButtonDownMsg(UINT msg,
                                       ScrollTypes::TriggerButton btn) {
        if (btn == ScrollTypes::TriggerButton::Middle) {
            return msg == WM_MBUTTONDOWN || msg == WM_MBUTTONDBLCLK;
        }
        return msg == WM_RBUTTONDOWN || msg == WM_RBUTTONDBLCLK;
    }

    static bool IsTriggerButtonUpMsg(UINT msg, ScrollTypes::TriggerButton btn) {
        return msg == GetTriggerButtonUpMsg(btn);
    }

    static UINT GetTriggerButtonUpMsg(ScrollTypes::TriggerButton btn) {
        return (btn == ScrollTypes::TriggerButton::Middle) ? WM_MBUTTONUP
                                                           : WM_RBUTTONUP;
    }

    static WPARAM GetTriggerButtonWParamFlag(ScrollTypes::TriggerButton btn) {
        return (btn == ScrollTypes::TriggerButton::Middle) ? MK_MBUTTON
                                                           : MK_RBUTTON;
    }

    static bool IsMatchingButtonUp(UINT msg, UINT expectedClientUp) {
        switch (expectedClientUp) {
            case WM_LBUTTONUP:
                return msg == WM_LBUTTONUP || msg == WM_NCLBUTTONUP;
            case WM_RBUTTONUP:
                return msg == WM_RBUTTONUP || msg == WM_NCRBUTTONUP;
            case WM_MBUTTONUP:
                return msg == WM_MBUTTONUP || msg == WM_NCMBUTTONUP;
            case WM_XBUTTONUP:
                return msg == WM_XBUTTONUP || msg == WM_NCXBUTTONUP;
            default:
                return false;
        }
    }

    static UINT MapButtonDownToClientUp(UINT msg) {
        switch (msg) {
            case WM_LBUTTONDOWN:
            case WM_LBUTTONDBLCLK:
            case WM_NCLBUTTONDOWN:
            case WM_NCLBUTTONDBLCLK:
                return WM_LBUTTONUP;
            case WM_RBUTTONDOWN:
            case WM_RBUTTONDBLCLK:
            case WM_NCRBUTTONDOWN:
            case WM_NCRBUTTONDBLCLK:
                return WM_RBUTTONUP;
            case WM_MBUTTONDOWN:
            case WM_MBUTTONDBLCLK:
            case WM_NCMBUTTONDOWN:
            case WM_NCMBUTTONDBLCLK:
                return WM_MBUTTONUP;
            case WM_XBUTTONDOWN:
            case WM_XBUTTONDBLCLK:
            case WM_NCXBUTTONDOWN:
            case WM_NCXBUTTONDBLCLK:
                return WM_XBUTTONUP;
            default:
                return 0;
        }
    }

    // Detach capture ownership under lock and return handles for post-lock
    // cleanup
    static void DetachCaptureLocked(DWORD currentTid,
                                    bool detachDiscreteTarget,
                                    HWND& outReleaseCaptureHwnd,
                                    HWND& outDiscreteHwnd,
                                    bool& outIsDiscrete) {
        outReleaseCaptureHwnd = nullptr;
        outDiscreteHwnd = nullptr;
        outIsDiscrete = false;

        if (RuntimeState::captureHwnd &&
            RuntimeState::captureThreadId == currentTid) {
            outReleaseCaptureHwnd = RuntimeState::captureHwnd;
            RuntimeState::captureHwnd = nullptr;
            RuntimeState::captureThreadId = 0;
        } else if (!ScrollDispatcher::IsSameProcessWindow(
                       RuntimeState::captureHwnd)) {
            RuntimeState::captureHwnd = nullptr;
            RuntimeState::captureThreadId = 0;
        }

        if (detachDiscreteTarget) {
            outDiscreteHwnd = RuntimeState::scrollTargetHwnd;
            outIsDiscrete = RuntimeState::scrollTargetIsDiscrete;
            RuntimeState::scrollTargetHwnd = nullptr;
            RuntimeState::scrollTargetIsDiscrete = false;
        }
    }

    // Release mouse capture on the owning GUI thread and end discrete scrollbar
    // tracking
    static void PerformPostLockCleanup(HWND hReleaseCap,
                                       HWND hDiscreteTarget,
                                       bool isDiscrete) {
        if (hReleaseCap && GetCapture() == hReleaseCap) {
            ReleaseCapture();
        }
        ScrollDispatcher::EndDiscreteScroll(hDiscreteTarget, isDiscrete);
    }

    // Cancel an active cruising session cleanly from the GUI thread, handling
    // anchor filtering, button-up swallowing, discrete scroll cleanup, and
    // cursor restoration in one place
    static bool CancelCruising(
        DWORD currentTid,
        HWND refreshHwnd,
        bool clearGracePeriod,
        CruiseCancelFilter filter = CruiseCancelFilter::Any,
        UINT swallowUpMsg = 0,
        ScrollTypes::TriggerButton activeBtn =
            ScrollTypes::TriggerButton::Right,
        bool clearSwallowIfTriggerUp = false) {
        HWND hRelCap = nullptr;
        HWND hDisc = nullptr;
        bool isDisc = false;
        bool cancelled = false;
        {
            ScopedCriticalSection lock(&RuntimeState::stateCs);
            if (RuntimeState::state.load(std::memory_order_relaxed) ==
                ScrollTypes::ScrollState::Cruising) {
                const bool anchorMatches =
                    (filter == CruiseCancelFilter::Any) ||
                    (filter == CruiseCancelFilter::OnlyCtrlAnchor &&
                     RuntimeState::cruiseCtx.anchor ==
                         ScrollTypes::CruiseAnchor::Ctrl) ||
                    (filter == CruiseCancelFilter::OnlyMouseButtonAnchor &&
                     RuntimeState::cruiseCtx.anchor ==
                         ScrollTypes::CruiseAnchor::MouseButton);

                if (anchorMatches) {
                    RuntimeState::lastScrollEndTime.store(
                        clearGracePeriod ? 0 : GetTickCount64(),
                        std::memory_order_relaxed);
                    RuntimeState::cruiseGen.fetch_add(
                        1, std::memory_order_acq_rel);
                    RuntimeState::ctrlHeldFromDrag.store(
                        false, std::memory_order_release);
                    RuntimeState::state.store(ScrollTypes::ScrollState::Idle,
                                              std::memory_order_release);
                    SharedCruiseManager::ClearSelf();

                    if (clearSwallowIfTriggerUp) {
                        RuntimeState::swallowTriggerButtonUp.store(
                            false, std::memory_order_relaxed);
                    }

                    if (!RuntimeState::swallowTriggerButtonUp.load(
                            std::memory_order_relaxed)) {
                        if (swallowUpMsg != 0) {
                            RuntimeState::swallowButtonUp.store(
                                swallowUpMsg, std::memory_order_relaxed);
                        }
                        DetachCaptureLocked(currentTid, true, hRelCap, hDisc,
                                            isDisc);
                    } else {
                        if (swallowUpMsg != 0 &&
                            swallowUpMsg != GetTriggerButtonUpMsg(activeBtn)) {
                            RuntimeState::swallowButtonUp.store(
                                swallowUpMsg, std::memory_order_relaxed);
                        }
                        hDisc = RuntimeState::scrollTargetHwnd;
                        isDisc = RuntimeState::scrollTargetIsDiscrete;
                        RuntimeState::scrollTargetHwnd = nullptr;
                        RuntimeState::scrollTargetIsDiscrete = false;
                    }
                    cancelled = true;
                }
            }
        }
        if (cancelled) {
            PerformPostLockCleanup(hRelCap, hDisc, isDisc);
            CursorManager::RestoreArrowCursor();
            ScrollDispatcher::RequestGuiCursorRefresh(refreshHwnd);
        }
        return cancelled;
    }

    // Start hands-free cruising or roll back cleanly if worker thread creation
    // fails
    static void StartCruiseOrAbort(ScrollTypes::CruiseAnchor anchor,
                                   ScrollTypes::TriggerButton activeBtn,
                                   const ScrollTypes::SettingsSnapshot& cfg,
                                   HWND refreshHwnd) {
        if (CruiseController::Start(anchor, activeBtn, cfg)) {
            CursorManager::ApplyScrollCursor(
                ScrollTypes::ScrollState::Cruising,
                RuntimeState::activeAxis.load(std::memory_order_relaxed));
            return;
        }

        HWND hFailDisc = nullptr;
        bool failIsDisc = false;
        {
            ScopedCriticalSection lock(&RuntimeState::stateCs);
            RuntimeState::lastScrollEndTime.store(GetTickCount64(),
                                                  std::memory_order_relaxed);
            RuntimeState::ctrlHeldFromDrag.store(false,
                                                 std::memory_order_release);
            RuntimeState::state.store(ScrollTypes::ScrollState::Idle,
                                      std::memory_order_release);
            hFailDisc = RuntimeState::scrollTargetHwnd;
            failIsDisc = RuntimeState::scrollTargetIsDiscrete;
            RuntimeState::scrollTargetHwnd = nullptr;
            RuntimeState::scrollTargetIsDiscrete = false;
        }
        ScrollDispatcher::EndDiscreteScroll(hFailDisc, failIsDisc);
        CursorManager::RestoreArrowCursor();
        ScrollDispatcher::RequestGuiCursorRefresh(refreshHwnd);
    }

    // Cancel an active inertial coast cleanly from the GUI thread
    static void CancelCoasting(DWORD currentTid, bool clearGracePeriod) {
        HWND hRelCap = nullptr;
        HWND hDisc = nullptr;
        bool isDisc = false;
        {
            ScopedCriticalSection lock(&RuntimeState::stateCs);
            if (RuntimeState::state.load(std::memory_order_relaxed) ==
                ScrollTypes::ScrollState::Coasting) {
                RuntimeState::cruiseGen.fetch_add(1, std::memory_order_acq_rel);
                RuntimeState::ctrlHeldFromDrag.store(false,
                                                     std::memory_order_release);
                if (clearGracePeriod) {
                    RuntimeState::lastScrollEndTime.store(
                        0, std::memory_order_relaxed);
                }
                RuntimeState::state.store(ScrollTypes::ScrollState::Idle,
                                          std::memory_order_release);
                hDisc = RuntimeState::coastCtx.targetHwnd;
                isDisc = RuntimeState::coastCtx.isDiscrete;
                if (RuntimeState::scrollTargetHwnd == hDisc) {
                    RuntimeState::scrollTargetHwnd = nullptr;
                    RuntimeState::scrollTargetIsDiscrete = false;
                }
                if (!RuntimeState::swallowTriggerButtonUp.load(
                        std::memory_order_relaxed)) {
                    HWND unusedDisc = nullptr;
                    bool unusedIsDisc = false;
                    DetachCaptureLocked(currentTid, false, hRelCap, unusedDisc,
                                        unusedIsDisc);
                }
            }
        }
        PerformPostLockCleanup(hRelCap, hDisc, isDisc);
    }

    // Replay a suppressed Right-Click or Middle-Click tap when released within
    // the deadzone (SM_SWAPBUTTON applies only to Right-Click, never MMB)
    static void ReplayTriggerClickTap(ScrollTypes::TriggerButton btn) {
        INPUT inputs[2] = {};
        inputs[0].type = INPUT_MOUSE;
        inputs[1].type = INPUT_MOUSE;

        if (btn == ScrollTypes::TriggerButton::Middle) {
            inputs[0].mi.dwFlags = MOUSEEVENTF_MIDDLEDOWN;
            inputs[1].mi.dwFlags = MOUSEEVENTF_MIDDLEUP;
        } else {
            const bool swapped = ScrollDispatcher::AreButtonsSwapped();
            inputs[0].mi.dwFlags =
                swapped ? MOUSEEVENTF_LEFTDOWN : MOUSEEVENTF_RIGHTDOWN;
            inputs[1].mi.dwFlags =
                swapped ? MOUSEEVENTF_LEFTUP : MOUSEEVENTF_RIGHTUP;
        }

        inputs[0].mi.dwExtraInfo = ScrollTypes::kReplayExtraInfo;
        inputs[1].mi.dwExtraInfo = ScrollTypes::kReplayExtraInfo;
        SendInput(2, inputs, sizeof(INPUT));
    }

    // Evaluate and mutate/consume a dispatched Win32 message
    static bool ProcessMessage(MSG* pMsg) {
        if (!pMsg || !pMsg->hwnd) {
            return false;
        }

        // Fast-reject unrelated Win32 messages while keeping client/non-client
        // mouse messages, keyboard messages, and posted WM_SETCURSOR
        const UINT m = pMsg->message;
        const bool isMouseMsg = (m >= WM_MOUSEFIRST && m <= WM_MOUSELAST);
        const bool isNcMouseBtnMsg =
            (m >= WM_NCLBUTTONDOWN && m <= WM_NCXBUTTONDBLCLK);
        const bool isKeyMsg = (m >= WM_KEYFIRST && m <= WM_KEYLAST);
        if (!isMouseMsg && !isNcMouseBtnMsg && !isKeyMsg && m != WM_SETCURSOR) {
            return false;
        }

        // Let replayed click events pass straight through untouched
        const ULONG_PTR extra = GetMessageExtraInfo();
        if (extra == ScrollTypes::kReplayExtraInfo) {
            return false;
        }

        const DWORD currentTid = GetCurrentThreadId();
        SharedCruiseManager::TagWindowRootIfNeeded(pMsg->hwnd,
                                                   m == WM_MOUSEMOVE);

        // Clean up any leftover capture on its owning thread once trigger
        // button-up swallowing is finished
        if (RuntimeState::state.load(std::memory_order_acquire) ==
                ScrollTypes::ScrollState::Idle &&
            !RuntimeState::swallowTriggerButtonUp.load(
                std::memory_order_acquire)) {
            HWND hRelCap = nullptr;
            HWND hDisc = nullptr;
            bool isDisc = false;
            {
                ScopedCriticalSection lock(&RuntimeState::stateCs);
                if (RuntimeState::state.load(std::memory_order_relaxed) ==
                        ScrollTypes::ScrollState::Idle &&
                    !RuntimeState::swallowTriggerButtonUp.load(
                        std::memory_order_relaxed) &&
                    (RuntimeState::captureHwnd ||
                     RuntimeState::scrollTargetIsDiscrete)) {
                    DetachCaptureLocked(currentTid, true, hRelCap, hDisc,
                                        isDisc);
                }
            }
            PerformPostLockCleanup(hRelCap, hDisc, isDisc);
        }

        const UINT upToSwallow = MapButtonDownToClientUp(m);

        // Reset cruise-cancel button-up swallow tracker on any fresh client or
        // non-client button-down
        if (upToSwallow != 0) {
            RuntimeState::swallowButtonUp.store(0, std::memory_order_relaxed);
        }

        // Swallow the matching client or non-client button-up from a click that
        // cancelled cruising
        UINT expectedUp =
            RuntimeState::swallowButtonUp.load(std::memory_order_relaxed);
        if (expectedUp != 0 && IsMatchingButtonUp(m, expectedUp)) {
            RuntimeState::swallowButtonUp.store(0, std::memory_order_relaxed);
            return true;
        }

        // Recover cleanly if the active trigger button-up was missed while app
        // was unfocused
        const ScrollTypes::TriggerButton activeBtn =
            RuntimeState::activeTriggerButton.load(std::memory_order_acquire);
        if (m == WM_MOUSEMOVE &&
            !(pMsg->wParam & GetTriggerButtonWParamFlag(activeBtn)) &&
            !ScrollDispatcher::IsTriggerButtonPhysicallyDown(activeBtn) &&
            RuntimeState::swallowTriggerButtonUp.load(
                std::memory_order_acquire)) {
            HWND hRelCap = nullptr;
            HWND hDisc = nullptr;
            bool isDisc = false;
            bool keepCoasting = false;
            bool recovered = false;
            {
                ScopedCriticalSection lock(&RuntimeState::stateCs);
                const bool canRecoverOnThread =
                    (!RuntimeState::captureHwnd ||
                     RuntimeState::captureThreadId == currentTid ||
                     !ScrollDispatcher::IsSameProcessWindow(
                         RuntimeState::captureHwnd));
                if (canRecoverOnThread &&
                    RuntimeState::swallowTriggerButtonUp.exchange(
                        false, std::memory_order_acq_rel)) {
                    recovered = true;
                    ScrollTypes::ScrollState cur =
                        RuntimeState::state.load(std::memory_order_relaxed);
                    if (cur == ScrollTypes::ScrollState::Coasting) {
                        // Ctrl lifted before trigger button, starting Coasting;
                        // just drop capture and let the coast finish
                        keepCoasting = true;
                        DetachCaptureLocked(currentTid, false, hRelCap, hDisc,
                                            isDisc);
                    } else {
                        const bool didScroll =
                            (cur == ScrollTypes::ScrollState::Scrolling ||
                             cur == ScrollTypes::ScrollState::Cruising);
                        if (didScroll) {
                            RuntimeState::lastScrollEndTime.store(
                                GetTickCount64(), std::memory_order_relaxed);
                        }
                        RuntimeState::cruiseGen.fetch_add(
                            1, std::memory_order_acq_rel);
                        RuntimeState::ctrlHeldFromDrag.store(
                            false, std::memory_order_release);
                        RuntimeState::replayTapOnTriggerButtonUp = false;
                        RuntimeState::state.store(
                            ScrollTypes::ScrollState::Idle,
                            std::memory_order_release);
                        SharedCruiseManager::ClearSelf();
                        DetachCaptureLocked(currentTid, didScroll, hRelCap,
                                            hDisc, isDisc);
                        if (!didScroll) {
                            RuntimeState::scrollTargetHwnd = nullptr;
                            RuntimeState::scrollTargetIsDiscrete = false;
                        }
                    }
                }
            }
            if (recovered) {
                PerformPostLockCleanup(hRelCap, hDisc, isDisc);
                if (!keepCoasting) {
                    CursorManager::RestoreArrowCursor();
                    ScrollDispatcher::RequestGuiCursorRefresh(pMsg->hwnd);
                }
            }
        }

        // Distinguish our injected/posted wheel events from physical mouse
        // wheel input (including intentional Ctrl+Wheel zoom and stray MMB
        // wheel ticks)
        if (m == WM_MOUSEWHEEL || m == WM_MOUSEHWHEEL) {
            if (extra == ScrollTypes::kMaskExtraInfo) {
                pMsg->wParam &= ~static_cast<WPARAM>(MK_CONTROL | MK_SHIFT |
                                                     MK_RBUTTON | MK_MBUTTON);
                return false;
            }

            // Preserve coasting and grace period for our own PostMessageW wheel
            // events
            if (SynthWheelTracker::TryConsume(m, pMsg->wParam, pMsg->lParam)) {
                return false;
            }

            const ScrollTypes::ScrollState cur =
                RuntimeState::state.load(std::memory_order_acquire);

            // Filter stray physical scroll-wheel ticks emitted while pressing,
            // dragging, holding, or just releasing the Middle Mouse Button.
            // Checking MK_MBUTTON and physical state catches queued wheel
            // bounce without eating real scrolling if WM_MBUTTONUP was missed
            // while unfocused; the brief post-release window absorbs mechanical
            // wheel rebound so it never cancels cruising/inertia or zooms.
            if (activeBtn == ScrollTypes::TriggerButton::Middle) {
                const bool mmbHeld = RuntimeState::swallowTriggerButtonUp.load(
                                         std::memory_order_acquire) &&
                                     ((pMsg->wParam & MK_MBUTTON) != 0 ||
                                      ScrollDispatcher::IsMmbPhysicallyDown());
                const ULONGLONG mmbUpTick =
                    RuntimeState::lastMmbUpTime.load(std::memory_order_relaxed);
                const ULONGLONG nowTick = GetTickCount64();
                const bool inMmbReleaseBounce =
                    mmbUpTick != 0 && ((nowTick < mmbUpTick) ||
                                       ((nowTick - mmbUpTick) <
                                        ScrollTypes::kMmbReleaseBounceMs));
                if (mmbHeld || inMmbReleaseBounce) {
                    return true;
                }
            }

            // Real hardware wheel input cancels coasting, cruising, and grace
            // period immediately so native scrolling and Ctrl+Zoom work on
            // notch 1
            if (cur == ScrollTypes::ScrollState::Coasting) {
                CancelCoasting(currentTid, true);
            } else if (cur == ScrollTypes::ScrollState::Cruising) {
                CancelCruising(currentTid, pMsg->hwnd, true);
            } else {
                RuntimeState::ctrlHeldFromDrag.store(false,
                                                     std::memory_order_release);
                RuntimeState::lastScrollEndTime.store(
                    0, std::memory_order_relaxed);
            }
            return false;
        }

        // Handle posted WM_SETCURSOR from RequestGuiCursorRefresh when cruise
        // ends while trigger button capture is still held
        if (m == WM_SETCURSOR) {
            const ScrollTypes::ScrollState cur =
                RuntimeState::state.load(std::memory_order_acquire);
            if ((cur == ScrollTypes::ScrollState::Idle ||
                 cur == ScrollTypes::ScrollState::Coasting) &&
                RuntimeState::swallowTriggerButtonUp.load(
                    std::memory_order_acquire)) {
                CursorManager::RestoreArrowCursor();
                return true;
            }
            return false;
        }

        const ScrollTypes::SettingsSnapshot cfg = SettingsManager::Snapshot();

        // Cancel cruising or coasting and recover from stolen capture on
        // keyboard input
        if (m == WM_KEYDOWN || m == WM_SYSKEYDOWN) {
            const ScrollTypes::ScrollState cur =
                RuntimeState::state.load(std::memory_order_acquire);
            if (cur == ScrollTypes::ScrollState::Cruising) {
                // Ignore Ctrl key-repeat while Ctrl is the active cruising
                // anchor, but allow Ctrl key-down to stop Mouse-Button cruising
                const CruiseCancelFilter filter =
                    IsCtrlVk(pMsg->wParam)
                        ? CruiseCancelFilter::OnlyMouseButtonAnchor
                        : CruiseCancelFilter::Any;
                CancelCruising(currentTid, pMsg->hwnd, false, filter);
            } else if (cur == ScrollTypes::ScrollState::Coasting) {
                if (IsCtrlVk(pMsg->wParam)) {
                    // Ignore key-repeat while Ctrl stays held from the drag,
                    // but cancel immediately on a fresh Ctrl press
                    if (!RuntimeState::ctrlHeldFromDrag.load(
                            std::memory_order_acquire)) {
                        CancelCoasting(currentTid, true);
                    }
                } else {
                    // Any non-Ctrl key cancels coasting, unmasks Ctrl, and
                    // passes through to the app on the very first press
                    CancelCoasting(currentTid, true);
                }
            } else if (cur == ScrollTypes::ScrollState::Pending ||
                       cur == ScrollTypes::ScrollState::Scrolling) {
                // Recover immediately if Alt+Tab or a popup stole mouse capture
                // so Ctrl is not left masked on the first keypress
                HWND hDisc = nullptr;
                bool isDisc = false;
                bool lostCapture = false;
                {
                    ScopedCriticalSection lock(&RuntimeState::stateCs);
                    const ScrollTypes::ScrollState live =
                        RuntimeState::state.load(std::memory_order_relaxed);
                    if ((live == ScrollTypes::ScrollState::Pending ||
                         live == ScrollTypes::ScrollState::Scrolling) &&
                        RuntimeState::captureHwnd &&
                        RuntimeState::captureThreadId == currentTid &&
                        GetCapture() != RuntimeState::captureHwnd) {
                        RuntimeState::captureHwnd = nullptr;
                        RuntimeState::captureThreadId = 0;
                        RuntimeState::lastScrollEndTime.store(
                            0, std::memory_order_relaxed);
                        RuntimeState::ctrlHeldFromDrag.store(
                            false, std::memory_order_release);
                        RuntimeState::state.store(
                            ScrollTypes::ScrollState::Idle,
                            std::memory_order_release);
                        RuntimeState::swallowTriggerButtonUp.store(
                            false, std::memory_order_release);
                        if (live == ScrollTypes::ScrollState::Scrolling) {
                            hDisc = RuntimeState::scrollTargetHwnd;
                            isDisc = RuntimeState::scrollTargetIsDiscrete;
                        }
                        RuntimeState::scrollTargetHwnd = nullptr;
                        RuntimeState::scrollTargetIsDiscrete = false;
                        lostCapture = true;
                    }
                }
                if (lostCapture) {
                    ScrollDispatcher::EndDiscreteScroll(hDisc, isDisc);
                    CursorManager::RestoreArrowCursor();
                    ScrollDispatcher::RequestGuiCursorRefresh(pMsg->hwnd);
                }
            }
        }

        // Handle Ctrl release for coasting unmasking, Mouse-Button-anchored
        // cruising, cruise-to-coast handoff, drag-to-coast handoff, or early
        // Pending exit
        if ((m == WM_KEYUP || m == WM_SYSKEYUP) &&
            extra != ScrollTypes::kMaskExtraInfo) {
            if (IsCtrlVk(pMsg->wParam)) {
                if (!ScrollDispatcher::IsCtrlPhysicallyDown() &&
                    cfg.UsesCtrl()) {
                    const ScrollTypes::ScrollState cur =
                        RuntimeState::state.load(std::memory_order_acquire);

                    // During coasting, lifting Ctrl drops the zoom shield
                    // without interrupting the glide
                    if (cur == ScrollTypes::ScrollState::Coasting) {
                        if (RuntimeState::ctrlHeldFromDrag.exchange(
                                false, std::memory_order_acq_rel)) {
                            RuntimeState::lastScrollEndTime.store(
                                GetTickCount64(), std::memory_order_relaxed);
                        }
                        return false;
                    }

                    const bool triggerBtnDown =
                        ScrollDispatcher::IsTriggerButtonPhysicallyDown(
                            activeBtn);
                    const bool enteringCruise =
                        (cur == ScrollTypes::ScrollState::Scrolling &&
                         cfg.enable_cruising && triggerBtnDown &&
                         (cfg.cruise_anchor == 1 || cfg.cruise_anchor == 2));

                    if (enteringCruise) {
                        StartCruiseOrAbort(
                            ScrollTypes::CruiseAnchor::MouseButton, activeBtn,
                            cfg, pMsg->hwnd);
                    } else if (cur == ScrollTypes::ScrollState::Cruising) {
                        // Ctrl-anchored cruising released naturally: hand off
                        // into inertia when eligible
                        if (CruiseController::
                                TryStartCoastFromCruiseAnchorRelease(
                                    ScrollTypes::CruiseAnchor::Ctrl)) {
                            CursorManager::RestoreArrowCursor();
                            ScrollDispatcher::RequestGuiCursorRefresh(
                                pMsg->hwnd);
                        } else {
                            CancelCruising(currentTid, pMsg->hwnd, false,
                                           CruiseCancelFilter::OnlyCtrlAnchor,
                                           0, activeBtn, !triggerBtnDown);
                        }
                    } else if (cur == ScrollTypes::ScrollState::Scrolling) {
                        // User lifted Ctrl slightly before the trigger button:
                        // launch inertia while preserving capture and
                        // button-up swallowing until release
                        const bool startedCoast =
                            CruiseController::TryStartCoastFromDrag(cfg, false,
                                                                    true);

                        HWND hRelCap = nullptr;
                        HWND hDisc = nullptr;
                        bool isDisc = false;
                        {
                            ScopedCriticalSection lock(&RuntimeState::stateCs);
                            if (!startedCoast) {
                                RuntimeState::lastScrollEndTime.store(
                                    GetTickCount64(),
                                    std::memory_order_relaxed);
                                RuntimeState::cruiseGen.fetch_add(
                                    1, std::memory_order_acq_rel);
                                RuntimeState::ctrlHeldFromDrag.store(
                                    false, std::memory_order_release);
                                RuntimeState::state.store(
                                    ScrollTypes::ScrollState::Idle,
                                    std::memory_order_release);
                                SharedCruiseManager::ClearSelf();
                            }

                            const bool captureLost =
                                (RuntimeState::captureHwnd &&
                                 ((RuntimeState::captureThreadId ==
                                       currentTid &&
                                   GetCapture() != RuntimeState::captureHwnd) ||
                                  !ScrollDispatcher::IsSameProcessWindow(
                                      RuntimeState::captureHwnd)));
                            if (captureLost ||
                                !RuntimeState::swallowTriggerButtonUp.load(
                                    std::memory_order_relaxed)) {
                                RuntimeState::swallowTriggerButtonUp.store(
                                    false, std::memory_order_relaxed);
                                DetachCaptureLocked(currentTid, !startedCoast,
                                                    hRelCap, hDisc, isDisc);
                            } else if (!startedCoast) {
                                hDisc = RuntimeState::scrollTargetHwnd;
                                isDisc = RuntimeState::scrollTargetIsDiscrete;
                                RuntimeState::scrollTargetHwnd = nullptr;
                                RuntimeState::scrollTargetIsDiscrete = false;
                            }
                        }
                        PerformPostLockCleanup(hRelCap, hDisc, isDisc);
                        CursorManager::RestoreArrowCursor();
                    } else if (cur == ScrollTypes::ScrollState::Pending) {
                        // User released Ctrl before leaving the deadzone:
                        // return to Idle so dragging the mouse button alone
                        // won't scroll, and replay a normal click on button-up
                        // if released in place
                        HWND hRelCap = nullptr;
                        HWND hDisc = nullptr;
                        bool isDisc = false;
                        {
                            ScopedCriticalSection lock(&RuntimeState::stateCs);
                            if (RuntimeState::state.load(
                                    std::memory_order_relaxed) ==
                                ScrollTypes::ScrollState::Pending) {
                                RuntimeState::lastScrollEndTime.store(
                                    0, std::memory_order_relaxed);
                                RuntimeState::ctrlHeldFromDrag.store(
                                    false, std::memory_order_release);
                                RuntimeState::state.store(
                                    ScrollTypes::ScrollState::Idle,
                                    std::memory_order_release);
                                const bool captureLost =
                                    (RuntimeState::captureHwnd &&
                                     ((RuntimeState::captureThreadId ==
                                           currentTid &&
                                       GetCapture() !=
                                           RuntimeState::captureHwnd) ||
                                      !ScrollDispatcher::IsSameProcessWindow(
                                          RuntimeState::captureHwnd)));
                                if (captureLost ||
                                    !RuntimeState::swallowTriggerButtonUp.load(
                                        std::memory_order_relaxed)) {
                                    RuntimeState::replayTapOnTriggerButtonUp =
                                        false;
                                    RuntimeState::swallowTriggerButtonUp.store(
                                        false, std::memory_order_relaxed);
                                    DetachCaptureLocked(currentTid, false,
                                                        hRelCap, hDisc, isDisc);
                                } else {
                                    RuntimeState::replayTapOnTriggerButtonUp =
                                        true;
                                }
                                RuntimeState::scrollTargetHwnd = nullptr;
                                RuntimeState::scrollTargetIsDiscrete = false;
                            }
                        }
                        PerformPostLockCleanup(hRelCap, hDisc, isDisc);
                        CursorManager::RestoreArrowCursor();
                    }
                }
                return false;
            }
        }

        const bool isCtrlDown = (pMsg->wParam & MK_CONTROL) != 0;
        const bool triggerActivated = cfg.UsesCtrl() ? isCtrlDown : !isCtrlDown;
        const ScrollTypes::TriggerButton configuredBtn = cfg.Button();

        // Handle clicks during Cruising, Coasting, or remote Ctrl-cruising
        if (upToSwallow != 0) {
            ScrollTypes::ScrollState cur =
                RuntimeState::state.load(std::memory_order_acquire);

            if (cur == ScrollTypes::ScrollState::Cruising) {
                if (CancelCruising(currentTid, pMsg->hwnd, false,
                                   CruiseCancelFilter::Any, upToSwallow,
                                   activeBtn)) {
                    return true;
                }
                cur = RuntimeState::state.load(std::memory_order_acquire);
            }
            if (cur == ScrollTypes::ScrollState::Coasting) {
                // Trigger button-down in a scrollable client area cancels
                // coasting and seamlessly starts a new Pending drag/tap session
                if (IsTriggerButtonDownMsg(m, configuredBtn) &&
                    triggerActivated &&
                    !ScrollDispatcher::ShouldBypassControl(pMsg->hwnd)) {
                    CancelCoasting(currentTid, false);
                } else {
                    // Any other client or non-client click stops coasting
                    // immediately and passes straight through to the app
                    CancelCoasting(currentTid, true);
                    return false;
                }
            } else if (cur == ScrollTypes::ScrollState::Idle &&
                       SharedCruiseManager::TryCancelRemoteCruiseOnClick()) {
                RuntimeState::swallowButtonUp.store(upToSwallow,
                                                    std::memory_order_relaxed);
                return true;
            }
        }

        // Begin a Pending drag-to-scroll session based on the chosen trigger
        if (IsTriggerButtonDownMsg(m, configuredBtn) && triggerActivated) {
            // Bypass non-scrollable Win32 inputs, popup menus, and Taskbar
            // surfaces so native context menus and clicks pass straight through
            if (ScrollDispatcher::ShouldBypassControl(pMsg->hwnd)) {
                return false;
            }

            POINT startPt = {};
            GetCursorPos(&startPt);

            HWND resolvedTarget = nullptr;
            bool isDiscrete = ScrollDispatcher::ResolveScrollTarget(
                startPt, pMsg->hwnd, resolvedTarget);

            HWND hRootWnd = ScrollDispatcher::GetWindowRoot(pMsg->hwnd);
            RECT bounds = {};
            GetWindowRect(hRootWnd, &bounds);

            HWND hPrevCap = nullptr;
            HWND hPrevDisc = nullptr;
            bool prevIsDisc = false;
            {
                ScopedCriticalSection lock(&RuntimeState::stateCs);
                const ScrollTypes::ScrollState prevState =
                    RuntimeState::state.load(std::memory_order_relaxed);
                const bool prevDidScroll =
                    (prevState == ScrollTypes::ScrollState::Scrolling ||
                     prevState == ScrollTypes::ScrollState::Cruising ||
                     prevState == ScrollTypes::ScrollState::Coasting);
                DetachCaptureLocked(currentTid, prevDidScroll, hPrevCap,
                                    hPrevDisc, prevIsDisc);

                RuntimeState::anchorPt = startPt;
                RuntimeState::lastPt = startPt;
                RuntimeState::scrollTargetHwnd = resolvedTarget;
                RuntimeState::scrollTargetIsDiscrete = isDiscrete;
                RuntimeState::replayTapOnTriggerButtonUp = false;
                RuntimeState::accumY = 0.0;
                RuntimeState::accumX = 0.0;
                RuntimeState::dynamicIntentX = 0.0;
                RuntimeState::dynamicIntentY = 0.0;
                RuntimeState::velocityTracker.Reset(VelocityTracker::NowQpc());
                RuntimeState::windowBounds = bounds;
                RuntimeState::captureHwnd = pMsg->hwnd;
                RuntimeState::captureThreadId = currentTid;
                RuntimeState::activeAxis.store(
                    ScrollTypes::DragAxis::VerticalOnly,
                    std::memory_order_relaxed);
                RuntimeState::activeTriggerButton.store(
                    configuredBtn, std::memory_order_release);
                RuntimeState::cruiseGen.fetch_add(1, std::memory_order_acq_rel);
                RuntimeState::ctrlHeldFromDrag.store(false,
                                                     std::memory_order_release);
                RuntimeState::swallowTriggerButtonUp.store(
                    true, std::memory_order_release);
                RuntimeState::state.store(ScrollTypes::ScrollState::Pending,
                                          std::memory_order_release);
            }

            PerformPostLockCleanup(hPrevCap, hPrevDisc, prevIsDisc);
            SetCapture(pMsg->hwnd);

            // Only apply the pending cursor immediately if using a Ctrl mode
            if (cfg.UsesCtrl()) {
                CursorManager::ApplyScrollCursor(
                    ScrollTypes::ScrollState::Pending,
                    ScrollTypes::DragAxis::VerticalOnly);
            }
            return true;
        }

        // Process mouse movement for deadzone locking, dynamic axis switching,
        // time-normalized velocity scaling, and scroll emission
        if (m == WM_MOUSEMOVE) {
            ScrollTypes::ScrollState cur =
                RuntimeState::state.load(std::memory_order_acquire);
            if (cur == ScrollTypes::ScrollState::Cruising) {
                POINT curPt = {};
                if (GetCursorPos(&curPt) && !cfg.allow_out_of_bounds &&
                    !PtInRect(&RuntimeState::windowBounds, curPt)) {
                    CancelCruising(currentTid, pMsg->hwnd, false);
                    return RuntimeState::swallowTriggerButtonUp.load(
                        std::memory_order_acquire);
                }

                CursorManager::ApplyScrollCursor(
                    ScrollTypes::ScrollState::Cruising,
                    RuntimeState::activeAxis.load(std::memory_order_relaxed));
                return false;
            }

            // During Coasting, cursor movement inside or outside the window
            // passes through freely unless waiting on a trailing trigger
            // button release
            if (cur == ScrollTypes::ScrollState::Coasting) {
                if (RuntimeState::swallowTriggerButtonUp.load(
                        std::memory_order_acquire)) {
                    CursorManager::RestoreArrowCursor();
                    return true;
                }
                return false;
            }

            if (cur == ScrollTypes::ScrollState::Pending ||
                cur == ScrollTypes::ScrollState::Scrolling) {
                POINT curPt = {};
                if (!GetCursorPos(&curPt)) {
                    return true;
                }

                int stepsToDispatchY = 0;
                int stepsToDispatchX = 0;
                HWND hTarget = nullptr;
                bool isDiscrete = false;
                POINT dispatchPt = {};
                ScrollTypes::ScrollState resultingState = cur;
                ScrollTypes::DragAxis resultingAxis =
                    ScrollTypes::DragAxis::VerticalOnly;
                bool abortedOutOfBounds = false;
                bool lostCapture = false;
                HWND hDiscLost = nullptr;
                bool isDiscLost = false;
                HWND hActivateRoot = nullptr;

                {
                    ScopedCriticalSection lock(&RuntimeState::stateCs);
                    if (RuntimeState::captureHwnd &&
                        RuntimeState::captureThreadId != currentTid) {
                        return false;
                    }

                    cur = RuntimeState::state.load(std::memory_order_relaxed);
                    if (cur != ScrollTypes::ScrollState::Pending &&
                        cur != ScrollTypes::ScrollState::Scrolling) {
                        return false;
                    }

                    // Abort cleanly if external event (Alt+Tab, modal dialog)
                    // stole Win32 mouse capture from our window
                    if (RuntimeState::captureHwnd &&
                        GetCapture() != RuntimeState::captureHwnd) {
                        if (cur == ScrollTypes::ScrollState::Scrolling) {
                            RuntimeState::lastScrollEndTime.store(
                                GetTickCount64(), std::memory_order_relaxed);
                            hDiscLost = RuntimeState::scrollTargetHwnd;
                            isDiscLost = RuntimeState::scrollTargetIsDiscrete;
                        }
                        RuntimeState::captureHwnd = nullptr;
                        RuntimeState::captureThreadId = 0;
                        RuntimeState::state.store(
                            ScrollTypes::ScrollState::Idle,
                            std::memory_order_release);
                        RuntimeState::swallowTriggerButtonUp.store(
                            false, std::memory_order_release);
                        RuntimeState::scrollTargetHwnd = nullptr;
                        RuntimeState::scrollTargetIsDiscrete = false;
                        lostCapture = true;
                    } else if (!cfg.allow_out_of_bounds &&
                               !PtInRect(&RuntimeState::windowBounds, curPt)) {
                        if (cur == ScrollTypes::ScrollState::Scrolling) {
                            RuntimeState::lastScrollEndTime.store(
                                GetTickCount64(), std::memory_order_relaxed);
                            hDiscLost = RuntimeState::scrollTargetHwnd;
                            isDiscLost = RuntimeState::scrollTargetIsDiscrete;
                        }
                        RuntimeState::state.store(
                            ScrollTypes::ScrollState::Idle,
                            std::memory_order_release);
                        RuntimeState::scrollTargetHwnd = nullptr;
                        RuntimeState::scrollTargetIsDiscrete = false;
                        abortedOutOfBounds = true;
                    } else {
                        const int64_t totalDx =
                            static_cast<int64_t>(curPt.x) -
                            static_cast<int64_t>(RuntimeState::anchorPt.x);
                        const int64_t totalDy =
                            static_cast<int64_t>(curPt.y) -
                            static_cast<int64_t>(RuntimeState::anchorPt.y);
                        const int64_t dz = static_cast<int64_t>(cfg.deadzone);

                        bool deadzoneExceeded = false;
                        if (cfg.enable_horizontal) {
                            deadzoneExceeded = (totalDx * totalDx +
                                                totalDy * totalDy) >= (dz * dz);
                        } else {
                            deadzoneExceeded = std::abs(totalDy) >= dz;
                        }

                        // Lock primary scroll axis once movement crosses the
                        // deadzone
                        if (cur == ScrollTypes::ScrollState::Pending &&
                            deadzoneExceeded) {
                            cur = ScrollTypes::ScrollState::Scrolling;
                            RuntimeState::state.store(
                                cur, std::memory_order_release);
                            RuntimeState::lastPt = curPt;
                            RuntimeState::dynamicIntentX = 0.0;
                            RuntimeState::dynamicIntentY = 0.0;
                            RuntimeState::velocityTracker.Reset(
                                VelocityTracker::NowQpc());
                            if (RuntimeState::captureHwnd) {
                                hActivateRoot = ScrollDispatcher::GetWindowRoot(
                                    RuntimeState::captureHwnd);
                            }

                            ScrollTypes::DragAxis lockedAxis =
                                ScrollTypes::DragAxis::VerticalOnly;
                            if (cfg.enable_horizontal &&
                                std::abs(totalDx) > std::abs(totalDy)) {
                                lockedAxis =
                                    ScrollTypes::DragAxis::HorizontalOnly;
                            }
                            RuntimeState::activeAxis.store(
                                lockedAxis, std::memory_order_relaxed);
                        }

                        resultingState = cur;
                        resultingAxis = RuntimeState::activeAxis.load(
                            std::memory_order_relaxed);

                        // Compute time-normalized velocity, evaluate dynamic
                        // axis switching, and accumulate scroll steps
                        if (cur == ScrollTypes::ScrollState::Scrolling) {
                            const int rawDx = curPt.x - RuntimeState::lastPt.x;
                            const int rawDy = curPt.y - RuntimeState::lastPt.y;
                            RuntimeState::lastPt = curPt;

                            if (rawDx != 0 || rawDy != 0) {
                                const int64_t nowQpc =
                                    VelocityTracker::NowQpc();

                                // Update distance-decayed intent vector for
                                // Dynamic Axis Switch (V <-> H mid-drag)
                                if (cfg.axis_mode ==
                                        ScrollTypes::AxisMode::Dynamic &&
                                    cfg.enable_horizontal) {
                                    const double moveDist =
                                        std::hypot(static_cast<double>(rawDx),
                                                   static_cast<double>(rawDy));
                                    const double decay = std::exp(
                                        -moveDist /
                                        ScrollTypes::kDynamicDecayDistPx);
                                    RuntimeState::dynamicIntentX =
                                        RuntimeState::dynamicIntentX * decay +
                                        static_cast<double>(rawDx);
                                    RuntimeState::dynamicIntentY =
                                        RuntimeState::dynamicIntentY * decay +
                                        static_cast<double>(rawDy);

                                    const double absIx =
                                        std::abs(RuntimeState::dynamicIntentX);
                                    const double absIy =
                                        std::abs(RuntimeState::dynamicIntentY);

                                    if (resultingAxis == ScrollTypes::DragAxis::
                                                             VerticalOnly &&
                                        absIx >=
                                            ScrollTypes::kDynamicMinDistPx &&
                                        absIx >= absIy *
                                                     ScrollTypes::
                                                         kDynamicSwitchRatio) {
                                        resultingAxis = ScrollTypes::DragAxis::
                                            HorizontalOnly;
                                        RuntimeState::activeAxis.store(
                                            resultingAxis,
                                            std::memory_order_relaxed);
                                        RuntimeState::accumY = 0.0;
                                        RuntimeState::dynamicIntentX = 0.0;
                                        RuntimeState::dynamicIntentY = 0.0;
                                        const int64_t prevQpc =
                                            RuntimeState::velocityTracker
                                                .lastQpc;
                                        RuntimeState::velocityTracker.Reset(
                                            prevQpc);
                                    } else if (
                                        resultingAxis == ScrollTypes::DragAxis::
                                                             HorizontalOnly &&
                                        absIy >=
                                            ScrollTypes::kDynamicMinDistPx &&
                                        absIy >= absIx *
                                                     ScrollTypes::
                                                         kDynamicSwitchRatio) {
                                        resultingAxis =
                                            ScrollTypes::DragAxis::VerticalOnly;
                                        RuntimeState::activeAxis.store(
                                            resultingAxis,
                                            std::memory_order_relaxed);
                                        RuntimeState::accumX = 0.0;
                                        RuntimeState::dynamicIntentX = 0.0;
                                        RuntimeState::dynamicIntentY = 0.0;
                                        const int64_t prevQpc =
                                            RuntimeState::velocityTracker
                                                .lastQpc;
                                        RuntimeState::velocityTracker.Reset(
                                            prevQpc);
                                    }
                                }

                                double velocityFactor = 1.0;
                                RuntimeState::velocityTracker.RecordMove(
                                    rawDx, rawDy, nowQpc, cfg.velocity_mode,
                                    velocityFactor);

                                const double dx =
                                    (resultingAxis ==
                                     ScrollTypes::DragAxis::HorizontalOnly)
                                        ? static_cast<double>(rawDx)
                                        : 0.0;
                                const double dy =
                                    (resultingAxis ==
                                     ScrollTypes::DragAxis::VerticalOnly)
                                        ? static_cast<double>(rawDy)
                                        : 0.0;

                                hTarget = RuntimeState::scrollTargetHwnd;
                                isDiscrete =
                                    RuntimeState::scrollTargetIsDiscrete;
                                dispatchPt = RuntimeState::anchorPt;

                                if (isDiscrete && hTarget) {
                                    const int notchStep =
                                        static_cast<int>(cfg.pixels_per_notch);
                                    if (resultingAxis == ScrollTypes::DragAxis::
                                                             VerticalOnly &&
                                        dy != 0.0) {
                                        const double dirY =
                                            cfg.touch_style ? 1.0 : -1.0;
                                        RuntimeState::accumY +=
                                            (dy * dirY * velocityFactor);
                                        stepsToDispatchY =
                                            ScrollDispatcher::TakeWholeSteps(
                                                RuntimeState::accumY,
                                                notchStep);
                                    } else if (resultingAxis ==
                                                   ScrollTypes::DragAxis::
                                                       HorizontalOnly &&
                                               dx != 0.0 &&
                                               cfg.enable_horizontal) {
                                        const double dirX =
                                            cfg.touch_style ? -1.0 : 1.0;
                                        RuntimeState::accumX +=
                                            (dx * dirX * velocityFactor);
                                        stepsToDispatchX =
                                            ScrollDispatcher::TakeWholeSteps(
                                                RuntimeState::accumX,
                                                notchStep);
                                    }
                                } else {
                                    const double wheelPerPixel =
                                        static_cast<double>(WHEEL_DELTA) /
                                        cfg.pixels_per_notch;
                                    const int stepUnits =
                                        cfg.smooth_wheel
                                            ? ScrollTypes::kSmoothScrollChunk
                                            : WHEEL_DELTA;

                                    if (resultingAxis == ScrollTypes::DragAxis::
                                                             VerticalOnly &&
                                        dy != 0.0) {
                                        const double dirY =
                                            cfg.touch_style ? 1.0 : -1.0;
                                        RuntimeState::accumY +=
                                            (dy * dirY * wheelPerPixel *
                                             velocityFactor);
                                        stepsToDispatchY =
                                            ScrollDispatcher::TakeWholeSteps(
                                                RuntimeState::accumY,
                                                stepUnits);
                                    } else if (resultingAxis ==
                                                   ScrollTypes::DragAxis::
                                                       HorizontalOnly &&
                                               dx != 0.0 &&
                                               cfg.enable_horizontal) {
                                        const double dirX =
                                            cfg.touch_style ? -1.0 : 1.0;
                                        RuntimeState::accumX +=
                                            (dx * dirX * wheelPerPixel *
                                             velocityFactor);
                                        stepsToDispatchX =
                                            ScrollDispatcher::TakeWholeSteps(
                                                RuntimeState::accumX,
                                                stepUnits);
                                    }
                                }
                            }
                        }
                    }
                }

                // Perform cursor updates, focus activation, and scroll dispatch
                // outside stateCs
                if (lostCapture) {
                    ScrollDispatcher::EndDiscreteScroll(hDiscLost, isDiscLost);
                    CursorManager::RestoreArrowCursor();
                    ScrollDispatcher::RequestGuiCursorRefresh(pMsg->hwnd);
                    return false;
                }

                if (abortedOutOfBounds) {
                    ScrollDispatcher::EndDiscreteScroll(hDiscLost, isDiscLost);
                    CursorManager::RestoreArrowCursor();
                    return true;
                }

                if (hActivateRoot) {
                    LONG_PTR exStyle =
                        GetWindowLongPtrW(hActivateRoot, GWL_EXSTYLE);
                    if (!(exStyle & WS_EX_NOACTIVATE) &&
                        GetForegroundWindow() != hActivateRoot) {
                        SetForegroundWindow(hActivateRoot);
                    }
                }

                if (!(!cfg.UsesCtrl() &&
                      resultingState == ScrollTypes::ScrollState::Pending)) {
                    CursorManager::ApplyScrollCursor(resultingState,
                                                     resultingAxis);
                }

                if (stepsToDispatchY != 0) {
                    ScrollDispatcher::DispatchVertical(
                        stepsToDispatchY, hTarget, isDiscrete, cfg.smooth_wheel,
                        dispatchPt);
                }
                if (stepsToDispatchX != 0) {
                    ScrollDispatcher::DispatchHorizontal(
                        stepsToDispatchX, hTarget, isDiscrete, cfg.smooth_wheel,
                        dispatchPt);
                }

                return resultingState == ScrollTypes::ScrollState::Scrolling;
            }

            // Swallow trailing mouse-moves while waiting for trigger button
            // release after an early stop/cancel, and ensure the arrow cursor
            // is restored
            if (RuntimeState::swallowTriggerButtonUp.load(
                    std::memory_order_acquire)) {
                CursorManager::RestoreArrowCursor();
                return true;
            }
        }

        // Complete gesture, replay tap, enter Ctrl-anchored cruising, or launch
        // inertial coasting on trigger Button Up (WM_RBUTTONUP or WM_MBUTTONUP)
        if (IsTriggerButtonUpMsg(m, activeBtn) &&
            RuntimeState::swallowTriggerButtonUp.exchange(
                false, std::memory_order_acq_rel)) {
            if (activeBtn == ScrollTypes::TriggerButton::Middle) {
                RuntimeState::lastMmbUpTime.store(GetTickCount64(),
                                                  std::memory_order_relaxed);
            }

            const ScrollTypes::ScrollState cur =
                RuntimeState::state.load(std::memory_order_acquire);

            // Trailing button release after Ctrl already handed off into
            // Coasting: release capture and swallow without interrupting glide
            if (cur == ScrollTypes::ScrollState::Coasting) {
                HWND hRelCap = nullptr;
                HWND hDisc = nullptr;
                bool isDisc = false;
                {
                    ScopedCriticalSection lock(&RuntimeState::stateCs);
                    DetachCaptureLocked(currentTid, false, hRelCap, hDisc,
                                        isDisc);
                }
                PerformPostLockCleanup(hRelCap, hDisc, isDisc);
                CursorManager::RestoreArrowCursor();
                ScrollDispatcher::RequestGuiCursorRefresh(pMsg->hwnd);
                return true;
            }

            const bool ctrlDownNow = ScrollDispatcher::IsCtrlPhysicallyDown();
            const bool enteringCruise =
                (cur == ScrollTypes::ScrollState::Scrolling &&
                 cfg.enable_cruising && ctrlDownNow &&
                 (cfg.cruise_anchor == 0 || cfg.cruise_anchor == 2));

            bool keepTargetForTransition = enteringCruise;
            bool startedCoast = false;

            if (cur == ScrollTypes::ScrollState::Scrolling && !enteringCruise) {
                const bool ctrlStillHeld = cfg.UsesCtrl() && ctrlDownNow;
                const bool setDrainGrace = cfg.UsesCtrl() && !ctrlStillHeld;
                startedCoast = CruiseController::TryStartCoastFromDrag(
                    cfg, ctrlStillHeld, setDrainGrace);
                keepTargetForTransition = startedCoast;
            } else if (cur == ScrollTypes::ScrollState::Cruising) {
                startedCoast =
                    CruiseController::TryStartCoastFromCruiseAnchorRelease(
                        ScrollTypes::CruiseAnchor::MouseButton);
                keepTargetForTransition = startedCoast;
            }

            POINT upPt = {};
            const bool haveUpPt = GetCursorPos(&upPt) != FALSE;

            HWND hRelCap = nullptr;
            HWND hDisc = nullptr;
            bool isDisc = false;
            bool wasCancelledPendingTap = false;
            POINT savedAnchor = {0, 0};
            {
                ScopedCriticalSection lock(&RuntimeState::stateCs);
                wasCancelledPendingTap =
                    RuntimeState::replayTapOnTriggerButtonUp;
                savedAnchor = RuntimeState::anchorPt;
                RuntimeState::replayTapOnTriggerButtonUp = false;

                const bool didScroll =
                    (cur == ScrollTypes::ScrollState::Scrolling ||
                     cur == ScrollTypes::ScrollState::Cruising);

                if (!keepTargetForTransition) {
                    if (cur == ScrollTypes::ScrollState::Pending) {
                        RuntimeState::lastScrollEndTime.store(
                            0, std::memory_order_relaxed);
                    } else {
                        if (didScroll) {
                            RuntimeState::lastScrollEndTime.store(
                                GetTickCount64(), std::memory_order_relaxed);
                        }
                        RuntimeState::cruiseGen.fetch_add(
                            1, std::memory_order_acq_rel);
                        SharedCruiseManager::ClearSelf();
                    }
                    RuntimeState::ctrlHeldFromDrag.store(
                        false, std::memory_order_release);
                    RuntimeState::state.store(ScrollTypes::ScrollState::Idle,
                                              std::memory_order_release);
                }

                // Always release mouse capture when no physical mouse button
                // remains pressed; only emit discrete SB_ENDSCROLL if scrolling
                // or cruising actually occurred
                const bool shouldEndDiscrete =
                    !keepTargetForTransition && didScroll;
                DetachCaptureLocked(currentTid, shouldEndDiscrete, hRelCap,
                                    hDisc, isDisc);
                if (!keepTargetForTransition && !shouldEndDiscrete) {
                    RuntimeState::scrollTargetHwnd = nullptr;
                    RuntimeState::scrollTargetIsDiscrete = false;
                }
            }
            PerformPostLockCleanup(hRelCap, hDisc, isDisc);

            if (enteringCruise) {
                StartCruiseOrAbort(ScrollTypes::CruiseAnchor::Ctrl, activeBtn,
                                   cfg, pMsg->hwnd);
            } else {
                if (cur != ScrollTypes::ScrollState::Pending ||
                    cfg.UsesCtrl()) {
                    CursorManager::RestoreArrowCursor();
                    ScrollDispatcher::RequestGuiCursorRefresh(pMsg->hwnd);
                }
                // Replay a normal click tap when released within the deadzone
                if (cur == ScrollTypes::ScrollState::Pending) {
                    ReplayTriggerClickTap(activeBtn);
                } else if (wasCancelledPendingTap) {
                    bool withinDeadzone = true;
                    if (haveUpPt) {
                        const int64_t dx = static_cast<int64_t>(upPt.x) -
                                           static_cast<int64_t>(savedAnchor.x);
                        const int64_t dy = static_cast<int64_t>(upPt.y) -
                                           static_cast<int64_t>(savedAnchor.y);
                        const int64_t dz = static_cast<int64_t>(cfg.deadzone);
                        withinDeadzone = (dx * dx + dy * dy) < (dz * dz);
                    }
                    if (withinDeadzone) {
                        ReplayTriggerClickTap(activeBtn);
                    }
                }
            }
            return true;
        }

        return false;
    }
};

// Define Win32 API hook callbacks for message dispatch, modifier masking, and
// cursors
struct HookCallbacks {
    // Intercept Unicode message dispatch to process drag-to-scroll input
    static LRESULT WINAPI DispatchMessageW(const MSG* lpMsg) {
        if (!lpMsg) {
            return OriginalApis::DispatchMessageW(lpMsg);
        }
        MSG msg = *lpMsg;
        if (InputEngine::ProcessMessage(&msg)) {
            return 0;
        }
        return OriginalApis::DispatchMessageW(&msg);
    }

    // Intercept ANSI message dispatch to process drag-to-scroll input
    static LRESULT WINAPI DispatchMessageA(const MSG* lpMsg) {
        if (!lpMsg) {
            return OriginalApis::DispatchMessageA(lpMsg);
        }
        MSG msg = *lpMsg;
        if (InputEngine::ProcessMessage(&msg)) {
            return 0;
        }
        return OriginalApis::DispatchMessageA(&msg);
    }

    // Mask synchronous Ctrl key state during active scrolling and compositor
    // drain
    static SHORT WINAPI GetKeyState(int nVirtKey) {
        if ((nVirtKey == VK_CONTROL || nVirtKey == VK_LCONTROL ||
             nVirtKey == VK_RCONTROL) &&
            RuntimeState::IsInScrollOrGracePeriod()) {
            return 0;
        }
        return OriginalApis::GetKeyState(nVirtKey);
    }

    // Mask asynchronous Ctrl key state during active scrolling and compositor
    // drain
    static SHORT WINAPI GetAsyncKeyState(int vKey) {
        if ((vKey == VK_CONTROL || vKey == VK_LCONTROL ||
             vKey == VK_RCONTROL) &&
            RuntimeState::IsInScrollOrGracePeriod()) {
            return 0;
        }
        return OriginalApis::GetAsyncKeyState(vKey);
    }

    // Strip high-order Ctrl key bits from bulk keyboard state queries during
    // scroll/drain
    static BOOL WINAPI GetKeyboardState(PBYTE lpKeyState) {
        BOOL ret = OriginalApis::GetKeyboardState(lpKeyState);
        if (ret && lpKeyState && RuntimeState::IsInScrollOrGracePeriod()) {
            lpKeyState[VK_CONTROL] &= 0x7F;
            lpKeyState[VK_LCONTROL] &= 0x7F;
            lpKeyState[VK_RCONTROL] &= 0x7F;
        }
        return ret;
    }

    // Override application cursor changes while a drag or cruise gesture is
    // active (normal cursor applies immediately during inertial coasting)
    static HCURSOR WINAPI SetCursor(HCURSOR hCursor) {
        ScrollTypes::ScrollState st =
            RuntimeState::state.load(std::memory_order_acquire);
        if (st != ScrollTypes::ScrollState::Idle &&
            st != ScrollTypes::ScrollState::Coasting) {
            // Do not override the cursor in the deadzone for single-button
            // modes (RMBOnly / MMBOnly)
            const auto mode = static_cast<ScrollTypes::TriggerMode>(
                SettingsManager::trigger_mode.load(std::memory_order_relaxed));
            if (!ScrollTypes::TriggerModeUsesCtrl(mode) &&
                st == ScrollTypes::ScrollState::Pending) {
                return OriginalApis::SetCursor(hCursor);
            }
            HCURSOR hTarget = CursorManager::GetCursorForState(
                st, RuntimeState::activeAxis.load(std::memory_order_relaxed));
            if (hTarget) {
                return OriginalApis::SetCursor(hTarget);
            }
        }
        return OriginalApis::SetCursor(hCursor);
    }
};

// Encapsulate process eligibility checks and resource lifecycle helpers
struct ModLifecycle {
    // Skip non-interactive services, Chromium subprocesses, and background COM
    // servers
    static bool IsProcessEligible() {
        HWINSTA hWinSta = GetProcessWindowStation();
        if (hWinSta) {
            USEROBJECTFLAGS uof = {};
            if (GetUserObjectInformationW(hWinSta, UOI_FLAGS, &uof, sizeof(uof),
                                          nullptr)) {
                if (!(uof.dwFlags & WSF_VISIBLE)) {
                    return false;
                }
            }
        }

        LPCWSTR cmdLine = GetCommandLineW();
        if (cmdLine) {
            if (wcsstr(cmdLine, L" --type=") != nullptr) {
                return false;
            }

            if (wcsstr(cmdLine, L" -Embedding") != nullptr ||
                wcsstr(cmdLine, L" /Embedding") != nullptr) {
                WCHAR modulePath[MAX_PATH] = {};
                if (GetModuleFileNameW(nullptr, modulePath,
                                       ARRAYSIZE(modulePath)) == 0) {
                    return false;
                }
                PCWSTR exeName = wcsrchr(modulePath, L'\\');
                exeName = exeName ? (exeName + 1) : modulePath;
                if (_wcsicmp(exeName, L"explorer.exe") != 0) {
                    return false;
                }
            }
        }
        return true;
    }

    // Stop and join the background worker thread safely before hooks are
    // removed
    static void StopWorkerThread() {
        RuntimeState::cruiseGen.fetch_add(1, std::memory_order_acq_rel);
        RuntimeState::ctrlHeldFromDrag.store(false, std::memory_order_release);
        const ScrollTypes::ScrollState prevState = RuntimeState::state.exchange(
            ScrollTypes::ScrollState::Idle, std::memory_order_acq_rel);
        SharedCruiseManager::ClearSelf();
        RuntimeState::lastMmbUpTime.store(0, std::memory_order_relaxed);
        RuntimeState::swallowTriggerButtonUp.store(false,
                                                   std::memory_order_release);
        RuntimeState::swallowButtonUp.store(0, std::memory_order_relaxed);

        if (!RuntimeState::csInitialized) {
            return;
        }

        const bool prevDidScroll =
            (prevState == ScrollTypes::ScrollState::Scrolling ||
             prevState == ScrollTypes::ScrollState::Cruising ||
             prevState == ScrollTypes::ScrollState::Coasting);

        HANDLE hThread = nullptr;
        HWND hCapToRelease = nullptr;
        HWND hDiscToEnd = nullptr;
        bool discIsDiscrete = false;
        {
            ScopedCriticalSection lock(&RuntimeState::stateCs);
            RuntimeState::shuttingDown = true;
            hThread = RuntimeState::hCruiseThread;
            RuntimeState::hCruiseThread = nullptr;
            hCapToRelease = RuntimeState::captureHwnd;
            RuntimeState::captureHwnd = nullptr;
            RuntimeState::captureThreadId = 0;
            if (prevDidScroll) {
                hDiscToEnd = RuntimeState::scrollTargetHwnd;
                discIsDiscrete = RuntimeState::scrollTargetIsDiscrete;
            }
            RuntimeState::scrollTargetHwnd = nullptr;
            RuntimeState::scrollTargetIsDiscrete = false;
            RuntimeState::replayTapOnTriggerButtonUp = false;
        }

        if (RuntimeState::stopEvent) {
            SetEvent(RuntimeState::stopEvent);
        }
        if (RuntimeState::cruiseEvent) {
            SetEvent(RuntimeState::cruiseEvent);
        }

        if (hThread) {
            WaitForSingleObject(hThread, INFINITE);
            CloseHandle(hThread);
        }

        if (hCapToRelease &&
            ScrollDispatcher::IsSameProcessWindow(hCapToRelease)) {
            PostMessageW(hCapToRelease, WM_CANCELMODE, 0, 0);
            ScrollDispatcher::RequestGuiCursorRefresh(hCapToRelease);
        }
        ScrollDispatcher::EndDiscreteScroll(hDiscToEnd, discIsDiscrete);
    }

    // Release kernel event handles, critical section, and cached cursors
    static void CleanupResources() {
        StopWorkerThread();

        if (RuntimeState::stopEvent) {
            CloseHandle(RuntimeState::stopEvent);
            RuntimeState::stopEvent = nullptr;
        }
        if (RuntimeState::cruiseEvent) {
            CloseHandle(RuntimeState::cruiseEvent);
            RuntimeState::cruiseEvent = nullptr;
        }
        if (RuntimeState::csInitialized) {
            DeleteCriticalSection(&RuntimeState::stateCs);
            RuntimeState::csInitialized = false;
        }

        SynthWheelTracker::Clear();
        SharedCruiseManager::RemoveProcessWindowTags();
        SharedCruiseManager::Uninit();
        CursorManager::DestroyAll();
    }
};

// Reload atomic configuration when the user saves settings in Windhawk
void Wh_ModSettingsChanged() {
    SettingsManager::Load();
}

// Initialize process filtering, OS synchronization objects, and Win32 API hooks
BOOL Wh_ModInit() {
    if (!ModLifecycle::IsProcessEligible()) {
        return FALSE;
    }

    Wh_Log(L"Initializing Drag to Scroll v1.4.0");
    SettingsManager::Load();

    InitializeCriticalSection(&RuntimeState::stateCs);
    RuntimeState::csInitialized = true;
    RuntimeState::shuttingDown = false;
    SharedCruiseManager::Init();

    RuntimeState::stopEvent = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    RuntimeState::cruiseEvent = CreateEventW(nullptr, FALSE, FALSE, nullptr);
    if (!RuntimeState::stopEvent || !RuntimeState::cruiseEvent) {
        Wh_Log(L"Failed to create synchronization events");
        ModLifecycle::CleanupResources();
        return FALSE;
    }

    // Register all Win32 hooks and abort cleanly if any hook fails
    if (!WindhawkUtils::SetFunctionHook(::DispatchMessageW,
                                        HookCallbacks::DispatchMessageW,
                                        &OriginalApis::DispatchMessageW) ||
        !WindhawkUtils::SetFunctionHook(::DispatchMessageA,
                                        HookCallbacks::DispatchMessageA,
                                        &OriginalApis::DispatchMessageA) ||
        !WindhawkUtils::SetFunctionHook(::GetKeyState,
                                        HookCallbacks::GetKeyState,
                                        &OriginalApis::GetKeyState) ||
        !WindhawkUtils::SetFunctionHook(::GetAsyncKeyState,
                                        HookCallbacks::GetAsyncKeyState,
                                        &OriginalApis::GetAsyncKeyState) ||
        !WindhawkUtils::SetFunctionHook(::GetKeyboardState,
                                        HookCallbacks::GetKeyboardState,
                                        &OriginalApis::GetKeyboardState) ||
        !WindhawkUtils::SetFunctionHook(::SetCursor, HookCallbacks::SetCursor,
                                        &OriginalApis::SetCursor)) {
        Wh_Log(L"Failed to register one or more Win32 API hooks");
        ModLifecycle::CleanupResources();
        return FALSE;
    }

    return TRUE;
}

// Halt background worker activity before Windhawk removes active API hooks
void Wh_ModBeforeUninit() {
    ModLifecycle::StopWorkerThread();
}

// Finalize mod unload by releasing OS synchronization primitives and GDI
// cursors
void Wh_ModUninit() {
    Wh_Log(L"Unloading Drag to Scroll mod");
    ModLifecycle::CleanupResources();
}

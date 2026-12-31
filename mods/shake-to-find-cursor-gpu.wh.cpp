// ==WindhawkMod==
// @id              shake-to-find-cursor-gpu
// @name            Shake to Find Cursor (GPU Overlay)
// @description     Detects rapid mouse shaking using Raw Input and renders a crisp GPU-accelerated enlarged pointer overlay (D3D11 + Direct2D + DirectComposition)
// @version         0.2.0
// @author          Akilesh
// @github          https://github.com/thisisakilesh
// @homepage        https://github.com/thisisakilesh/Shake-to-Find-Cursor
// @include         windhawk.exe
// @compilerOptions -ld3d11 -ldxgi -ld2d1 -ldcomp -luser32 -lgdi32 -lshell32 -lshcore -lole32 -luuid
// @license         MIT
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Shake to Find Cursor (GPU Overlay)

A Windhawk tool mod port of [Shake-to-Find-Cursor](https://github.com/thisisakilesh/Shake-to-Find-Cursor).
Shake your mouse (or swipe back and forth on a touchpad) and a crisp, GPU-rendered vector pointer smoothly enlarges right at your cursor hotspot so you can locate it instantly.

## How it works

* **Tool mod (`windhawk.exe`):** Runs on its own dedicated background thread inside Windhawk without injecting into Explorer or any other app.
* **Raw Input (`RIDEV_INPUTSINK` + `GetRawInputData`):** Zero polling while idle and no low-level mouse hook lag.
* **Rotation-invariant shake detector:** Aggregates relative motion into ~4 ms micro-bins, estimates the principal movement axis via a 2×2 displacement covariance matrix, segments strokes with dead-zone hysteresis, and scores reversals, velocity, amplitude, axis consistency, path efficiency, and temporal compactness.
* **GPU overlay renderer:** Direct3D 11 + DXGI Composition Swap Chain + Direct2D 1.1 + DirectComposition draws a crisp vector pointer with a soft drop shadow, per-pixel premultiplied alpha, and automatic WARP fallback & device-lost recovery.
* **Crash-safe cursor visibility:** Optionally hides the real system cursor using the Windows Magnification API (`MagShowSystemCursor`) while the enlarged overlay is visible. It **never** calls `SetSystemCursor` or modifies `HKCU\Control Panel\Cursors`.

## Note on other Shake-to-Find mods

Do **not** enable this mod at the same time as another shake-to-find or magnifying-cursor mod (such as `shake-to-find-cursor` or `mac-magnifying-cursor`), as they will conflict over cursor visibility.

## Known Limitations

* Under Windows UIPI, a standard-user overlay sits behind elevated windows (Task Manager, Admin terminals). Your real cursor remains safe and recoverable.
* UAC / Secure Desktop prompts are isolated by Windows.
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- enabled: true
  $name: Enabled
  $description: Enable or temporarily pause shake detection (default = on)
- enlargedScalePercent: 320
  $name: Enlarged size (%)
  $description: Target cursor scale relative to normal size (320 = 3.2x larger, range 120–800)
- baseCursorHeightDip: 28
  $name: Base pointer height (DIP)
  $description: Logical height of the vector pointer at 1.0x scale and 96 DPI (range 12–96)
- appearDurationMs: 150
  $name: Grow animation (ms)
  $description: Duration of the grow animation (0 = instant, range 0–2000)
- holdDurationMs: 900
  $name: Stay enlarged for (ms)
  $description: How long the overlay stays enlarged after the last shake (range 0–10000)
- disappearDurationMs: 200
  $name: Shrink animation (ms)
  $description: Duration of the shrink animation (0 = instant, range 0–2000)
- activationThresholdPercent: 72
  $name: Sensitivity / activation threshold (%)
  $description: Composite confidence required to trigger (lower = easier to trigger, default = 72, range 40–95)
- cooldownMs: 350
  $name: Cooldown (ms)
  $description: Minimum delay before triggering again after a detection (range 100–3000)
- microBinMs: 4
  $name: Micro-bin duration (ms)
  $description: Temporal aggregation bin width for raw mouse input (default = 4, range 1–16)
- ignoreWhileMouseButtonDown: true
  $name: Ignore while mouse button is held
  $description: Prevents accidental triggers while dragging, painting, or selecting text (default = on)
- shadowEnabled: true
  $name: Drop shadow
  $description: Draw a subtle soft shadow behind the enlarged vector pointer (default = on)
- hideRealCursor: true
  $name: Hide real cursor while enlarged
  $description: Uses MagShowSystemCursor (never modifies SetSystemCursor or registry cursor schemes) (default = on)
- disableInFullscreen: true
  $name: Disable in fullscreen apps and games
  $description: Skip triggering when a fullscreen app, game, or presentation is in the foreground (default = on)
- pointerStyle: white
  $name: Pointer color style
  $description: Visual appearance of the enlarged vector pointer
  $options:
    - white: Classic White (Dark Outline)
    - dark: Dark (White Outline)
    - yellow: High-Contrast Yellow (Dark Outline)
*/
// ==/WindhawkModSettings==

#include <windows.h>
#include <d2d1_1.h>
#include <d3d11.h>
#include <dcomp.h>
#include <dxgi1_2.h>
#include <shellapi.h>
#include <shellscalingapi.h>
#include <wrl/client.h>

#include <algorithm>
#include <array>
#include <atomic>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <numbers>
#include <string>

namespace {

using Microsoft::WRL::ComPtr;

constexpr UINT WM_APP_RELOAD_SETTINGS = WM_APP + 1;
constexpr UINT_PTR kAnimationTimerId = 1;
constexpr wchar_t kInputWindowClass[] = L"ShakeCursorWH_InputWindow";
constexpr wchar_t kOverlayWindowClass[] = L"ShakeCursorWH_OverlayWindow";
constexpr double kMsToNs = 1'000'000.0;
constexpr double kNanosecondsToSeconds = 1.0e-9;
constexpr std::uint64_t kDefaultFrameIntervalNs = 16'666'667ULL;  // 60 Hz

constexpr double clamp01(double value) noexcept {
    return std::clamp(value, 0.0, 1.0);
}

////////////////////////////////////////////////////////////////////////////////
// Settings

enum class PointerStyle : int {
    White = 0,
    Dark = 1,
    Yellow = 2,
};

struct ModSettings {
    bool enabled = true;
    double enlargedScale = 3.2;
    double baseCursorHeightDip = 28.0;
    double appearDurationMs = 150.0;
    double holdDurationMs = 900.0;
    double disappearDurationMs = 200.0;
    double activationThreshold = 0.72;
    double deactivationThreshold = 0.40;
    double cooldownMs = 350.0;
    double microBinMs = 4.0;
    bool ignoreWhileMouseButtonDown = true;
    bool shadowEnabled = true;
    bool hideRealCursor = true;
    bool disableInFullscreen = true;
    PointerStyle pointerStyle = PointerStyle::White;
};

int ClampIntSetting(PCWSTR name, int fallback, int minValue, int maxValue) {
    int value = Wh_GetIntSetting(name);
    if (value == 0 && fallback != 0 && minValue > 0) {
        value = fallback;
    }
    return std::clamp(value, minValue, maxValue);
}

ModSettings LoadModSettings() {
    ModSettings s;
    s.enabled = Wh_GetIntSetting(L"enabled") != 0;
    s.enlargedScale =
        static_cast<double>(ClampIntSetting(L"enlargedScalePercent", 320, 120, 800)) / 100.0;
    s.baseCursorHeightDip =
        static_cast<double>(ClampIntSetting(L"baseCursorHeightDip", 28, 12, 96));
    s.appearDurationMs =
        static_cast<double>(std::clamp(Wh_GetIntSetting(L"appearDurationMs"), 0, 2000));
    s.holdDurationMs =
        static_cast<double>(std::clamp(Wh_GetIntSetting(L"holdDurationMs"), 0, 10000));
    s.disappearDurationMs =
        static_cast<double>(std::clamp(Wh_GetIntSetting(L"disappearDurationMs"), 0, 2000));
    s.activationThreshold =
        static_cast<double>(ClampIntSetting(L"activationThresholdPercent", 72, 40, 95)) / 100.0;
    s.deactivationThreshold = std::max(0.20, s.activationThreshold - 0.32);
    s.cooldownMs =
        static_cast<double>(ClampIntSetting(L"cooldownMs", 350, 100, 3000));
    s.microBinMs =
        static_cast<double>(ClampIntSetting(L"microBinMs", 4, 1, 16));
    s.ignoreWhileMouseButtonDown = Wh_GetIntSetting(L"ignoreWhileMouseButtonDown") != 0;
    s.shadowEnabled = Wh_GetIntSetting(L"shadowEnabled") != 0;
    s.hideRealCursor = Wh_GetIntSetting(L"hideRealCursor") != 0;
    s.disableInFullscreen = Wh_GetIntSetting(L"disableInFullscreen") != 0;

    PCWSTR style = Wh_GetStringSetting(L"pointerStyle");
    if (style != nullptr) {
        if (lstrcmpiW(style, L"dark") == 0) {
            s.pointerStyle = PointerStyle::Dark;
        } else if (lstrcmpiW(style, L"yellow") == 0) {
            s.pointerStyle = PointerStyle::Yellow;
        } else {
            s.pointerStyle = PointerStyle::White;
        }
        Wh_FreeStringSetting(style);
    }

    return s;
}

////////////////////////////////////////////////////////////////////////////////
// Monotonic clock (QPC nanoseconds)

class MonotonicClock {
public:
    MonotonicClock() noexcept {
        LARGE_INTEGER freq{};
        QueryPerformanceFrequency(&freq);
        m_frequency = freq.QuadPart > 0 ? static_cast<double>(freq.QuadPart) : 1.0;
    }

    std::uint64_t nowNs() const noexcept {
        LARGE_INTEGER counter{};
        QueryPerformanceCounter(&counter);
        return static_cast<std::uint64_t>(
            (static_cast<double>(counter.QuadPart) / m_frequency) * 1.0e9);
    }

private:
    double m_frequency = 1.0;
};

////////////////////////////////////////////////////////////////////////////////
// Fullscreen check

bool IsFullscreenAppActive() noexcept {
    QUERY_USER_NOTIFICATION_STATE state = QUNS_ACCEPTS_NOTIFICATIONS;
    if (SUCCEEDED(SHQueryUserNotificationState(&state))) {
        return state == QUNS_BUSY ||
               state == QUNS_RUNNING_D3D_FULL_SCREEN ||
               state == QUNS_PRESENTATION_MODE;
    }
    return false;
}

////////////////////////////////////////////////////////////////////////////////
// Shake detection engine (ported from ShakeToFindCursor src/detection/*)

enum class DetectorState : std::uint8_t {
    Idle = 0,
    Tracking = 1,
    Triggered = 2,
    Cooldown = 3,
};

struct Vec2 {
    double x = 0.0;
    double y = 0.0;
};

struct MicroBin {
    std::uint64_t startTimestampNs = 0;
    std::uint64_t endTimestampNs = 0;
    double sumDx = 0.0;
    double sumDy = 0.0;
    double sumDistance = 0.0;
    std::uint32_t eventCount = 0;
};

struct StrokeSummary {
    std::uint64_t startTimestampNs = 0;
    std::uint64_t endTimestampNs = 0;
    double projectedDisplacement = 0.0;
    double absAmplitude = 0.0;
    double durationSec = 0.0;
    double meanVelocity = 0.0;
    int sign = 0;
};

struct PrincipalAxisResult {
    Vec2 axis{1.0, 0.0};
    double angleDeg = 0.0;
    double consistency = 0.0;
    double totalEnergy = 0.0;
};

struct MouseMovementEvent {
    std::uint64_t timestampNs = 0;
    std::int32_t deltaX = 0;
    std::int32_t deltaY = 0;
    bool absolute = false;
    bool buttonDown = false;
};

struct ShakeDetectorConfig {
    std::uint64_t microBinDurationNs = 4'000'000ULL;
    std::uint64_t analysisWindowDurationNs = 650'000'000ULL;
    std::uint64_t maxInterStrokeGapNs = 240'000'000ULL;
    std::uint64_t cooldownDurationNs = 350'000'000ULL;
    double deadZoneCounts = 8.0;
    double minimumStrokeAmplitude = 45.0;
    double referenceAmplitude = 180.0;
    double minimumVelocity = 550.0;
    double referenceVelocity = 1800.0;
    double minimumReversalStrength = 0.35;
    std::uint32_t minimumStrokeCount = 3;
    std::uint32_t minimumReversalCount = 2;
    std::uint32_t targetReversalCount = 3;
    double activationThreshold = 0.72;
    double deactivationThreshold = 0.40;
    std::uint64_t minDtNs = 250'000ULL;
    std::uint64_t maxIdleGapNs = 2'000'000'000ULL;
    bool ignoreWhileMouseButtonDown = true;

    static ShakeDetectorConfig fromModSettings(const ModSettings& s) noexcept {
        ShakeDetectorConfig cfg;
        cfg.microBinDurationNs =
            static_cast<std::uint64_t>(std::llround(s.microBinMs * kMsToNs));
        cfg.cooldownDurationNs =
            static_cast<std::uint64_t>(std::llround(s.cooldownMs * kMsToNs));
        cfg.activationThreshold = s.activationThreshold;
        cfg.deactivationThreshold = s.deactivationThreshold;
        cfg.ignoreWhileMouseButtonDown = s.ignoreWhileMouseButtonDown;
        return cfg;
    }
};

class MicroBinBuffer {
public:
    static constexpr std::size_t kCapacity = 256;

    void push(std::uint64_t timestampNs, double dx, double dy,
              double distance, std::uint64_t binDurationNs) noexcept {
        const std::uint64_t effectiveBinNs = binDurationNs > 0 ? binDurationNs : 1ULL;

        if (m_count > 0) {
            MicroBin& newest = m_bins[physicalIndex(m_count - 1)];
            const std::uint64_t elapsedFromBinStart =
                timestampNs >= newest.startTimestampNs
                    ? (timestampNs - newest.startTimestampNs)
                    : 0ULL;

            if (elapsedFromBinStart < effectiveBinNs) {
                newest.sumDx += dx;
                newest.sumDy += dy;
                newest.sumDistance += distance;
                newest.endTimestampNs = timestampNs;
                ++newest.eventCount;
                return;
            }
        }

        MicroBin next{};
        next.startTimestampNs = timestampNs;
        next.endTimestampNs = timestampNs;
        next.sumDx = dx;
        next.sumDy = dy;
        next.sumDistance = distance;
        next.eventCount = 1;

        if (m_count < kCapacity) {
            m_bins[physicalIndex(m_count)] = next;
            ++m_count;
        } else {
            m_bins[m_head] = next;
            m_head = (m_head + 1) % kCapacity;
        }
    }

    void evictOlderThan(std::uint64_t cutoffTimestampNs) noexcept {
        while (m_count > 0) {
            if (m_bins[m_head].endTimestampNs < cutoffTimestampNs) {
                m_head = (m_head + 1) % kCapacity;
                --m_count;
            } else {
                break;
            }
        }
    }

    void clear() noexcept {
        m_head = 0;
        m_count = 0;
    }

    std::size_t size() const noexcept { return m_count; }
    bool empty() const noexcept { return m_count == 0; }

    const MicroBin& at(std::size_t index) const noexcept {
        return m_bins[physicalIndex(index)];
    }

    double totalPathDistance() const noexcept {
        double total = 0.0;
        for (std::size_t i = 0; i < m_count; ++i) {
            total += at(i).sumDistance;
        }
        return total;
    }

    double netDisplacement() const noexcept {
        double sumX = 0.0;
        double sumY = 0.0;
        for (std::size_t i = 0; i < m_count; ++i) {
            const MicroBin& b = at(i);
            sumX += b.sumDx;
            sumY += b.sumDy;
        }
        return std::hypot(sumX, sumY);
    }

    PrincipalAxisResult computePrincipalAxis() const noexcept {
        PrincipalAxisResult result{};
        if (m_count == 0) {
            return result;
        }

        double sxx = 0.0;
        double syy = 0.0;
        double sxy = 0.0;
        for (std::size_t i = 0; i < m_count; ++i) {
            const MicroBin& b = at(i);
            sxx += b.sumDx * b.sumDx;
            syy += b.sumDy * b.sumDy;
            sxy += b.sumDx * b.sumDy;
        }

        const double trace = sxx + syy;
        result.totalEnergy = trace;
        if (trace <= 1e-12) {
            return result;
        }

        const double diff = sxx - syy;
        const double rad = std::hypot(diff, 2.0 * sxy);
        const double lambda1 = 0.5 * (trace + rad);
        const double lambda2 = std::max(0.0, 0.5 * (trace - rad));

        double theta = 0.5 * std::atan2(2.0 * sxy, diff);
        if (theta < 0.0) {
            theta += std::numbers::pi;
        }

        result.axis.x = std::cos(theta);
        result.axis.y = std::sin(theta);
        result.angleDeg = theta * (180.0 / std::numbers::pi);
        result.consistency = std::clamp((lambda1 - lambda2) / (lambda1 + lambda2), 0.0, 1.0);
        return result;
    }

private:
    std::size_t physicalIndex(std::size_t logicalIndex) const noexcept {
        return (m_head + logicalIndex) % kCapacity;
    }

    std::array<MicroBin, kCapacity> m_bins{};
    std::size_t m_head = 0;
    std::size_t m_count = 0;
};

class ShakeDetector {
public:
    static constexpr std::size_t kMaxStrokes = 64;

    explicit ShakeDetector(ShakeDetectorConfig config = {}) noexcept
        : m_config(config) {}

    void updateConfig(const ShakeDetectorConfig& config) noexcept {
        m_config = config;
        reset();
    }

    void reset() noexcept {
        m_bins.clear();
        m_hasLastTimestamp = false;
        m_lastTimestampNs = 0;
        m_cooldownStartNs = 0;
        m_lastConfidence = 0.0;
        m_state = DetectorState::Idle;
    }

    bool processEvent(const MouseMovementEvent& event) noexcept {
        if (event.absolute) {
            return false;
        }

        if (m_hasLastTimestamp && event.timestampNs < m_lastTimestampNs) {
            return false;
        }

        const std::uint64_t dtNs =
            m_hasLastTimestamp ? (event.timestampNs - m_lastTimestampNs) : 0ULL;
        m_lastTimestampNs = event.timestampNs;
        m_hasLastTimestamp = true;

        if (dtNs > m_config.maxIdleGapNs) {
            m_bins.clear();
            m_lastConfidence = 0.0;
            if (m_state != DetectorState::Cooldown ||
                (event.timestampNs - m_cooldownStartNs) >= m_config.cooldownDurationNs) {
                m_state = DetectorState::Idle;
            }
        }

        if (m_config.ignoreWhileMouseButtonDown && event.buttonDown) {
            m_bins.clear();
            m_lastConfidence = 0.0;
            if (m_state == DetectorState::Tracking) {
                m_state = DetectorState::Idle;
            }
            return false;
        }

        if (m_state == DetectorState::Triggered) {
            m_state = DetectorState::Cooldown;
        }

        const double dx = static_cast<double>(event.deltaX);
        const double dy = static_cast<double>(event.deltaY);
        const double distance = std::hypot(dx, dy);

        if (distance > 0.0) {
            m_bins.push(event.timestampNs, dx, dy, distance, m_config.microBinDurationNs);
        }

        if (event.timestampNs > m_config.analysisWindowDurationNs) {
            m_bins.evictOlderThan(event.timestampNs - m_config.analysisWindowDurationNs);
        }

        if (m_state == DetectorState::Cooldown) {
            const std::uint64_t cooldownElapsed =
                event.timestampNs >= m_cooldownStartNs
                    ? (event.timestampNs - m_cooldownStartNs)
                    : 0ULL;
            if (cooldownElapsed >= m_config.cooldownDurationNs) {
                m_state = DetectorState::Idle;
            }
        }

        if (m_bins.empty()) {
            m_lastConfidence = 0.0;
            if (m_state == DetectorState::Tracking) {
                m_state = DetectorState::Idle;
            }
            return false;
        }

        if (m_state == DetectorState::Idle) {
            m_state = DetectorState::Tracking;
        }

        const PrincipalAxisResult axisResult = m_bins.computePrincipalAxis();
        const double minDtSec =
            static_cast<double>(std::max<std::uint64_t>(1ULL, m_config.minDtNs)) *
            kNanosecondsToSeconds;

        std::array<StrokeSummary, kMaxStrokes> qualifiedStrokes{};
        std::size_t qualifiedCount = 0;

        auto qualifiesStroke = [&](const StrokeSummary& s) noexcept {
            return s.sign != 0 &&
                   s.absAmplitude >= m_config.minimumStrokeAmplitude &&
                   s.meanVelocity >= m_config.minimumVelocity;
        };

        auto commitStroke = [&](const StrokeSummary& s) noexcept {
            if (!qualifiesStroke(s) || qualifiedCount >= kMaxStrokes) {
                return;
            }
            if (qualifiedCount > 0) {
                const StrokeSummary& prev = qualifiedStrokes[qualifiedCount - 1];
                const std::uint64_t gapNs =
                    s.startTimestampNs > prev.endTimestampNs
                        ? (s.startTimestampNs - prev.endTimestampNs)
                        : 0ULL;
                if (gapNs > m_config.maxInterStrokeGapNs) {
                    qualifiedCount = 0;
                }
            }
            qualifiedStrokes[qualifiedCount++] = s;
        };

        StrokeSummary current{};
        double oppositeAccum = 0.0;
        std::uint64_t oppositeStartNs = 0;

        const std::size_t binCount = m_bins.size();
        for (std::size_t i = 0; i < binCount; ++i) {
            const MicroBin& bin = m_bins.at(i);
            const double proj = bin.sumDx * axisResult.axis.x + bin.sumDy * axisResult.axis.y;
            if (proj == 0.0) {
                continue;
            }
            const int sign = proj > 0.0 ? 1 : -1;

            if (current.sign == 0) {
                current.startTimestampNs = bin.startTimestampNs;
                current.endTimestampNs = bin.endTimestampNs;
                current.projectedDisplacement += proj;
                if (std::abs(current.projectedDisplacement) >= m_config.deadZoneCounts) {
                    current.sign = current.projectedDisplacement > 0.0 ? 1 : -1;
                }
                continue;
            }

            if (sign == current.sign) {
                current.projectedDisplacement += proj;
                current.endTimestampNs = bin.endTimestampNs;
                oppositeAccum = 0.0;
                oppositeStartNs = 0;
            } else {
                if (oppositeAccum == 0.0) {
                    oppositeStartNs = bin.startTimestampNs;
                }
                oppositeAccum += proj;
                if (std::abs(oppositeAccum) >= m_config.deadZoneCounts) {
                    current.absAmplitude = std::abs(current.projectedDisplacement);
                    const std::uint64_t durNs =
                        current.endTimestampNs >= current.startTimestampNs
                            ? (current.endTimestampNs - current.startTimestampNs)
                            : 0ULL;
                    current.durationSec =
                        std::max(minDtSec, static_cast<double>(durNs) * kNanosecondsToSeconds);
                    current.meanVelocity = current.absAmplitude / current.durationSec;
                    commitStroke(current);

                    current = StrokeSummary{};
                    current.sign = sign;
                    current.startTimestampNs = oppositeStartNs;
                    current.endTimestampNs = bin.endTimestampNs;
                    current.projectedDisplacement = oppositeAccum;
                    oppositeAccum = 0.0;
                    oppositeStartNs = 0;
                }
            }
        }

        if (current.sign != 0) {
            current.absAmplitude = std::abs(current.projectedDisplacement);
            const std::uint64_t durNs =
                current.endTimestampNs >= current.startTimestampNs
                    ? (current.endTimestampNs - current.startTimestampNs)
                    : 0ULL;
            current.durationSec =
                std::max(minDtSec, static_cast<double>(durNs) * kNanosecondsToSeconds);
            current.meanVelocity = current.absAmplitude / current.durationSec;
            commitStroke(current);
        }

        std::uint32_t reversalCount = 0;
        double sumVelocity = 0.0;
        double sumAmplitude = 0.0;

        for (std::size_t i = 0; i < qualifiedCount; ++i) {
            const StrokeSummary& s = qualifiedStrokes[i];
            sumVelocity += s.meanVelocity;
            sumAmplitude += s.absAmplitude;

            if (i > 0) {
                const StrokeSummary& prev = qualifiedStrokes[i - 1];
                if (s.sign != prev.sign) {
                    const double smaller = std::min(prev.absAmplitude, s.absAmplitude);
                    const double larger = std::max(prev.absAmplitude, s.absAmplitude);
                    const double balance = larger > 1e-6 ? (smaller / larger) : 0.0;
                    if (balance >= m_config.minimumReversalStrength) {
                        ++reversalCount;
                    }
                }
            }
        }

        const double meanVelocity =
            qualifiedCount > 0 ? (sumVelocity / static_cast<double>(qualifiedCount)) : 0.0;
        const double meanAmplitude =
            qualifiedCount > 0 ? (sumAmplitude / static_cast<double>(qualifiedCount)) : 0.0;
        const double totalPath = m_bins.totalPathDistance();
        const double netDisp = m_bins.netDisplacement();
        const double pathEfficiency = totalPath > 1e-6 ? clamp01(netDisp / totalPath) : 1.0;

        double activeSpanSec = 0.0;
        if (qualifiedCount >= 2) {
            const std::uint64_t spanNs =
                qualifiedStrokes[qualifiedCount - 1].endTimestampNs >=
                        qualifiedStrokes[0].startTimestampNs
                    ? (qualifiedStrokes[qualifiedCount - 1].endTimestampNs -
                       qualifiedStrokes[0].startTimestampNs)
                    : 0ULL;
            activeSpanSec = static_cast<double>(spanNs) * kNanosecondsToSeconds;
        }

        const double targetRev =
            static_cast<double>(std::max<std::uint32_t>(1, m_config.targetReversalCount));
        const double reversalScore = clamp01(static_cast<double>(reversalCount) / targetRev);
        const double velSpan =
            std::max(1.0, m_config.referenceVelocity - m_config.minimumVelocity * 0.5);
        const double velocityScore =
            clamp01((meanVelocity - m_config.minimumVelocity * 0.5) / velSpan);
        const double ampSpan =
            std::max(1.0, m_config.referenceAmplitude - m_config.minimumStrokeAmplitude * 0.5);
        const double amplitudeScore =
            clamp01((meanAmplitude - m_config.minimumStrokeAmplitude * 0.5) / ampSpan);
        const double axisConsistencyScore = clamp01(axisResult.consistency);
        const double pathEfficiencyScore = clamp01(1.0 - pathEfficiency);
        const double windowSec = std::max(
            1.0e-3, static_cast<double>(m_config.analysisWindowDurationNs) * kNanosecondsToSeconds);
        const double temporalScore = clamp01(1.15 - (activeSpanSec / windowSec) * 0.75);

        const double totalConfidence = clamp01(
            0.30 * reversalScore +
            0.20 * velocityScore +
            0.15 * amplitudeScore +
            0.15 * axisConsistencyScore +
            0.10 * pathEfficiencyScore +
            0.10 * temporalScore);

        m_lastConfidence = totalConfidence;

        const bool meetsHardMinimums =
            qualifiedCount >= m_config.minimumStrokeCount &&
            reversalCount >= m_config.minimumReversalCount;

        if (m_state == DetectorState::Tracking &&
            meetsHardMinimums &&
            totalConfidence >= m_config.activationThreshold) {
            m_cooldownStartNs = event.timestampNs;
            m_state = DetectorState::Cooldown;
            return true;
        }

        if (m_state == DetectorState::Cooldown &&
            totalConfidence < m_config.deactivationThreshold &&
            event.timestampNs >= m_cooldownStartNs &&
            (event.timestampNs - m_cooldownStartNs) >= m_config.cooldownDurationNs) {
            m_state = DetectorState::Idle;
        }

        return false;
    }

private:
    ShakeDetectorConfig m_config;
    MicroBinBuffer m_bins;
    DetectorState m_state = DetectorState::Idle;
    std::uint64_t m_lastTimestampNs = 0;
    bool m_hasLastTimestamp = false;
    std::uint64_t m_cooldownStartNs = 0;
    double m_lastConfidence = 0.0;
};

////////////////////////////////////////////////////////////////////////////////
// Overlay animation state machine (ported from src/rendering/OverlayAnimation.cpp)

enum class OverlayAnimationState : std::uint8_t {
    Hidden = 0,
    Appearing = 1,
    Visible = 2,
    Disappearing = 3,
};

struct OverlayConfig {
    double normalScale = 1.0;
    double enlargedScale = 3.2;
    double baseCursorHeightDip = 28.0;
    double appearDurationMs = 150.0;
    double holdTimeoutMs = 900.0;
    double disappearDurationMs = 200.0;
    bool shadowEnabled = true;
    PointerStyle pointerStyle = PointerStyle::White;

    static OverlayConfig fromModSettings(const ModSettings& s) noexcept {
        OverlayConfig cfg;
        cfg.normalScale = 1.0;
        cfg.enlargedScale = std::clamp(s.enlargedScale, 1.1, 8.0);
        cfg.baseCursorHeightDip = std::clamp(s.baseCursorHeightDip, 12.0, 96.0);
        cfg.appearDurationMs = std::clamp(s.appearDurationMs, 0.0, 2000.0);
        cfg.holdTimeoutMs = std::clamp(s.holdDurationMs, 0.0, 10000.0);
        cfg.disappearDurationMs = std::clamp(s.disappearDurationMs, 0.0, 2000.0);
        cfg.shadowEnabled = s.shadowEnabled;
        cfg.pointerStyle = s.pointerStyle;
        return cfg;
    }
};

struct AnimationSample {
    OverlayAnimationState state = OverlayAnimationState::Hidden;
    double scale = 1.0;
    double opacity = 0.0;
    bool visible = false;
    bool needsMoreFrames = false;
};

class OverlayAnimation {
public:
    explicit OverlayAnimation(OverlayConfig config = {}) noexcept
        : m_config(config),
          m_currentScale(config.normalScale),
          m_fromScale(config.normalScale),
          m_toScale(config.normalScale) {}

    void updateConfig(const OverlayConfig& config) noexcept {
        m_config = config;
        if (m_state == OverlayAnimationState::Hidden) {
            m_currentScale = m_config.normalScale;
            m_currentOpacity = 0.0;
        }
    }

    void reset() noexcept {
        m_state = OverlayAnimationState::Hidden;
        m_currentScale = m_config.normalScale;
        m_currentOpacity = 0.0;
        m_fromScale = m_config.normalScale;
        m_toScale = m_config.normalScale;
        m_fromOpacity = 0.0;
        m_toOpacity = 0.0;
        m_transitionStartNs = 0;
        m_transitionDurationNs = 0;
        m_lastTriggerNs = 0;
    }

    AnimationSample trigger(std::uint64_t timestampNs) noexcept {
        m_lastTriggerNs = timestampNs;

        switch (m_state) {
            case OverlayAnimationState::Hidden:
                m_currentScale = m_config.normalScale;
                m_currentOpacity = 0.0;
                startTransition(OverlayAnimationState::Appearing,
                                m_config.enlargedScale,
                                1.0,
                                m_config.appearDurationMs,
                                timestampNs);
                if (m_transitionDurationNs == 0) {
                    m_currentScale = m_config.enlargedScale;
                    m_currentOpacity = 1.0;
                    m_state = OverlayAnimationState::Visible;
                }
                break;

            case OverlayAnimationState::Appearing:
            case OverlayAnimationState::Visible:
                break;

            case OverlayAnimationState::Disappearing:
                startTransition(OverlayAnimationState::Appearing,
                                m_config.enlargedScale,
                                1.0,
                                m_config.appearDurationMs,
                                timestampNs);
                if (m_transitionDurationNs == 0) {
                    m_currentScale = m_config.enlargedScale;
                    m_currentOpacity = 1.0;
                    m_state = OverlayAnimationState::Visible;
                }
                break;
        }

        return currentSample();
    }

    AnimationSample tick(std::uint64_t timestampNs) noexcept {
        switch (m_state) {
            case OverlayAnimationState::Hidden:
                return currentSample();

            case OverlayAnimationState::Appearing: {
                const std::uint64_t elapsed =
                    timestampNs >= m_transitionStartNs
                        ? (timestampNs - m_transitionStartNs)
                        : 0ULL;
                const double t = m_transitionDurationNs == 0
                                     ? 1.0
                                     : clamp01(static_cast<double>(elapsed) /
                                               static_cast<double>(m_transitionDurationNs));
                const double e = easeOutCubic(t);
                m_currentScale = m_fromScale + (m_toScale - m_fromScale) * e;
                m_currentOpacity = m_fromOpacity + (m_toOpacity - m_fromOpacity) * e;

                if (t >= 1.0) {
                    m_currentScale = m_config.enlargedScale;
                    m_currentOpacity = 1.0;
                    m_state = OverlayAnimationState::Visible;
                }
                break;
            }

            case OverlayAnimationState::Visible: {
                const std::uint64_t holdNs =
                    static_cast<std::uint64_t>(std::llround(m_config.holdTimeoutMs * kMsToNs));
                const std::uint64_t elapsed =
                    timestampNs >= m_lastTriggerNs ? (timestampNs - m_lastTriggerNs) : 0ULL;
                if (elapsed >= holdNs) {
                    startTransition(OverlayAnimationState::Disappearing,
                                    m_config.normalScale,
                                    0.0,
                                    m_config.disappearDurationMs,
                                    timestampNs);
                    if (m_transitionDurationNs == 0) {
                        reset();
                    }
                }
                break;
            }

            case OverlayAnimationState::Disappearing: {
                const std::uint64_t elapsed =
                    timestampNs >= m_transitionStartNs
                        ? (timestampNs - m_transitionStartNs)
                        : 0ULL;
                const double t = m_transitionDurationNs == 0
                                     ? 1.0
                                     : clamp01(static_cast<double>(elapsed) /
                                               static_cast<double>(m_transitionDurationNs));
                const double e = easeInOutCubic(t);
                m_currentScale = m_fromScale + (m_toScale - m_fromScale) * e;
                m_currentOpacity = m_fromOpacity + (m_toOpacity - m_fromOpacity) * e;

                if (t >= 1.0) {
                    reset();
                }
                break;
            }
        }

        return currentSample();
    }

    bool isVisible() const noexcept { return m_state != OverlayAnimationState::Hidden; }

private:
    static double easeOutCubic(double t) noexcept {
        const double u = 1.0 - clamp01(t);
        return 1.0 - u * u * u;
    }

    static double easeInOutCubic(double t) noexcept {
        const double x = clamp01(t);
        if (x < 0.5) {
            return 4.0 * x * x * x;
        }
        const double u = -2.0 * x + 2.0;
        return 1.0 - (u * u * u) * 0.5;
    }

    AnimationSample currentSample() const noexcept {
        AnimationSample sample{};
        sample.state = m_state;
        sample.scale = std::clamp(m_currentScale, m_config.normalScale, m_config.enlargedScale);
        sample.opacity = clamp01(m_currentOpacity);
        sample.visible = (m_state != OverlayAnimationState::Hidden);
        sample.needsMoreFrames = (m_state != OverlayAnimationState::Hidden);
        return sample;
    }

    void startTransition(OverlayAnimationState nextState,
                         double targetScale,
                         double targetOpacity,
                         double fullDurationMs,
                         std::uint64_t timestampNs) noexcept {
        m_state = nextState;
        m_fromScale = m_currentScale;
        m_toScale = targetScale;
        m_fromOpacity = m_currentOpacity;
        m_toOpacity = targetOpacity;
        m_transitionStartNs = timestampNs;

        const double span = std::max(0.01, m_config.enlargedScale - m_config.normalScale);
        const double fraction = clamp01(std::abs(targetScale - m_currentScale) / span);
        const double durationMs = std::max(0.0, fullDurationMs * fraction);
        m_transitionDurationNs = static_cast<std::uint64_t>(std::llround(durationMs * kMsToNs));
    }

    OverlayConfig m_config;
    OverlayAnimationState m_state = OverlayAnimationState::Hidden;
    double m_currentScale = 1.0;
    double m_currentOpacity = 0.0;
    double m_fromScale = 1.0;
    double m_toScale = 1.0;
    double m_fromOpacity = 0.0;
    double m_toOpacity = 0.0;
    std::uint64_t m_transitionStartNs = 0;
    std::uint64_t m_transitionDurationNs = 0;
    std::uint64_t m_lastTriggerNs = 0;
};

////////////////////////////////////////////////////////////////////////////////
// Crash-safe cursor visibility via Windows Magnification API

class MagnificationCursorVisibility {
public:
    ~MagnificationCursorVisibility() { shutdown(); }

    bool initialize() noexcept {
        if (m_initialized) {
            return true;
        }
        HMODULE mod = LoadLibraryExW(
            L"Magnification.dll", nullptr, LOAD_LIBRARY_SEARCH_SYSTEM32);
        if (!mod) {
            return false;
        }

        auto pInit = reinterpret_cast<MagInitializeFn>(GetProcAddress(mod, "MagInitialize"));
        auto pUninit = reinterpret_cast<MagUninitializeFn>(GetProcAddress(mod, "MagUninitialize"));
        auto pShow = reinterpret_cast<MagShowSystemCursorFn>(GetProcAddress(mod, "MagShowSystemCursor"));

        if (!pInit || !pUninit || !pShow || !pInit()) {
            FreeLibrary(mod);
            return false;
        }

        m_module = mod;
        m_magInitialize = pInit;
        m_magUninitialize = pUninit;
        m_magShowSystemCursor = pShow;
        m_initialized = true;
        return true;
    }

    void suppress() noexcept {
        if (!m_initialized || m_suppressed) {
            return;
        }
        if (m_magShowSystemCursor(FALSE)) {
            m_suppressed = true;
        }
    }

    void restore() noexcept {
        if (!m_initialized || !m_suppressed) {
            return;
        }
        m_magShowSystemCursor(TRUE);
        m_suppressed = false;
    }

    void shutdown() noexcept {
        if (m_initialized) {
            restore();
            if (m_magUninitialize) {
                m_magUninitialize();
            }
            m_initialized = false;
        }
        m_magInitialize = nullptr;
        m_magUninitialize = nullptr;
        m_magShowSystemCursor = nullptr;
        if (m_module) {
            FreeLibrary(m_module);
            m_module = nullptr;
        }
    }

private:
    using MagInitializeFn = BOOL(WINAPI*)();
    using MagUninitializeFn = BOOL(WINAPI*)();
    using MagShowSystemCursorFn = BOOL(WINAPI*)(BOOL fShowCursor);

    HMODULE m_module = nullptr;
    MagInitializeFn m_magInitialize = nullptr;
    MagUninitializeFn m_magUninitialize = nullptr;
    MagShowSystemCursorFn m_magShowSystemCursor = nullptr;
    bool m_initialized = false;
    bool m_suppressed = false;
};

////////////////////////////////////////////////////////////////////////////////
// GPU Overlay Renderer (D3D11 + DXGI Composition Swap Chain + Direct2D 1.1 + DirectComposition)

struct MonitorQuery {
    double dpiScale = 1.0;
    int refreshRateHz = 60;
};

MonitorQuery QueryMonitorAtPoint(POINT pt) noexcept {
    MonitorQuery info{};
    HMONITOR hMon = MonitorFromPoint(pt, MONITOR_DEFAULTTONEAREST);
    if (!hMon) {
        return info;
    }

    UINT dpiX = 96;
    UINT dpiY = 96;
    if (SUCCEEDED(GetDpiForMonitor(hMon, MDT_EFFECTIVE_DPI, &dpiX, &dpiY)) && dpiX > 0) {
        info.dpiScale = static_cast<double>(dpiX) / 96.0;
    }

    MONITORINFOEXW mi{};
    mi.cbSize = sizeof(mi);
    if (GetMonitorInfoW(hMon, &mi)) {
        DEVMODEW dm{};
        dm.dmSize = sizeof(dm);
        if (EnumDisplaySettingsW(mi.szDevice, ENUM_CURRENT_SETTINGS, &dm) &&
            dm.dmDisplayFrequency > 1) {
            info.refreshRateHz = std::clamp(static_cast<int>(dm.dmDisplayFrequency), 30, 360);
        }
    }

    return info;
}

LRESULT CALLBACK OverlayWndProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam) noexcept {
    switch (msg) {
        case WM_NCHITTEST:
            return HTTRANSPARENT;
        case WM_MOUSEACTIVATE:
            return MA_NOACTIVATE;
        case WM_ERASEBKGND:
            return 1;
        case WM_DISPLAYCHANGE:
            return 0;
        default:
            break;
    }
    return DefWindowProcW(hwnd, msg, wParam, lParam);
}

class CursorOverlayRenderer {
public:
    explicit CursorOverlayRenderer(OverlayConfig config = {}) noexcept
        : m_config(config),
          m_animation(config),
          m_instance(GetModuleHandleW(nullptr)) {}

    ~CursorOverlayRenderer() { shutdown(); }

    bool initialize() noexcept {
        if (m_initialized) {
            return true;
        }

        POINT pt{};
        if (GetCursorPos(&pt)) {
            const MonitorQuery mq = QueryMonitorAtPoint(pt);
            m_currentRefreshRateHz = mq.refreshRateHz;
            computeSurfaceMetrics(mq.dpiScale);
        } else {
            computeSurfaceMetrics(1.0);
        }

        if (!createOverlayWindow() || !createGraphicsResources()) {
            shutdown();
            return false;
        }

        m_initialized = true;
        return true;
    }

    void updateConfig(const OverlayConfig& config) noexcept {
        m_config = config;
        m_animation.updateConfig(config);
        applyPointerStyleColors();
        if (m_initialized) {
            resizeSwapChainIfNeeded(m_currentDpiScale, true);
        }
    }

    void showOrRefresh(std::uint64_t timestampNs) noexcept {
        if (!m_initialized) {
            return;
        }
        const AnimationSample sample = m_animation.trigger(timestampNs);
        POINT pt{};
        if (GetCursorPos(&pt)) {
            const MonitorQuery mq = QueryMonitorAtPoint(pt);
            m_currentRefreshRateHz = mq.refreshRateHz;
            renderFrame(pt, sample.scale, sample.opacity, mq.dpiScale);
        }
    }

    bool update(std::uint64_t timestampNs) noexcept {
        if (!m_initialized) {
            return false;
        }
        const AnimationSample sample = m_animation.tick(timestampNs);
        if (!sample.visible) {
            setWindowHidden();
            return false;
        }
        POINT pt{};
        if (GetCursorPos(&pt)) {
            const MonitorQuery mq = QueryMonitorAtPoint(pt);
            m_currentRefreshRateHz = mq.refreshRateHz;
            renderFrame(pt, sample.scale, sample.opacity, mq.dpiScale);
        }
        return sample.needsMoreFrames;
    }

    void hide() noexcept {
        m_animation.reset();
        setWindowHidden();
    }

    bool isVisible() const noexcept { return m_animation.isVisible(); }

    UINT recommendedTimerIntervalMs() const noexcept {
        const int hz = std::clamp(m_currentRefreshRateHz, 30, 360);
        const double ms = hz > 0 ? (1000.0 / static_cast<double>(hz)) : (kDefaultFrameIntervalNs / kMsToNs);
        return static_cast<UINT>(std::max(1.0, std::floor(ms)));
    }

    void shutdown() noexcept {
        releaseGraphicsResources();
        if (m_hwnd) {
            DestroyWindow(m_hwnd);
            m_hwnd = nullptr;
        }
        if (m_classRegistered) {
            UnregisterClassW(kOverlayWindowClass, m_instance);
            m_classRegistered = false;
        }
        m_windowVisible = false;
        m_initialized = false;
    }

private:
    void computeSurfaceMetrics(double dpiScale) noexcept {
        m_currentDpiScale = std::max(1.0, dpiScale);
        const double maxCursorHeightPx =
            m_config.baseCursorHeightDip * m_config.enlargedScale * m_currentDpiScale;
        m_padPx = std::ceil(24.0 * m_currentDpiScale);
        const double dim = std::ceil(maxCursorHeightPx * 1.35 + m_padPx * 2.0);
        const UINT clampedDim = static_cast<UINT>(std::clamp(dim, 128.0, 1024.0));
        m_surfaceWidth = clampedDim;
        m_surfaceHeight = clampedDim;
    }

    void applyPointerStyleColors() noexcept {
        if (!m_fillBrush || !m_outlineBrush) {
            return;
        }
        switch (m_config.pointerStyle) {
            case PointerStyle::Dark:
                m_fillBrush->SetColor(D2D1::ColorF(0.08f, 0.08f, 0.10f, 1.0f));
                m_outlineBrush->SetColor(D2D1::ColorF(0.98f, 0.98f, 1.0f, 1.0f));
                break;
            case PointerStyle::Yellow:
                m_fillBrush->SetColor(D2D1::ColorF(1.0f, 0.88f, 0.12f, 1.0f));
                m_outlineBrush->SetColor(D2D1::ColorF(0.06f, 0.06f, 0.08f, 1.0f));
                break;
            case PointerStyle::White:
            default:
                m_fillBrush->SetColor(D2D1::ColorF(1.0f, 1.0f, 1.0f, 1.0f));
                m_outlineBrush->SetColor(D2D1::ColorF(0.07f, 0.07f, 0.09f, 1.0f));
                break;
        }
    }

    bool createOverlayWindow() noexcept {
        WNDCLASSEXW wc{};
        wc.cbSize = sizeof(wc);
        wc.lpfnWndProc = &OverlayWndProc;
        wc.hInstance = m_instance;
        wc.lpszClassName = kOverlayWindowClass;

        if (!RegisterClassExW(&wc)) {
            if (GetLastError() != ERROR_CLASS_ALREADY_EXISTS) {
                return false;
            }
        } else {
            m_classRegistered = true;
        }

        const DWORD exStyle = WS_EX_LAYERED | WS_EX_TRANSPARENT | WS_EX_TOPMOST |
                              WS_EX_NOACTIVATE | WS_EX_TOOLWINDOW | WS_EX_NOREDIRECTIONBITMAP;
        m_hwnd = CreateWindowExW(
            exStyle,
            kOverlayWindowClass,
            L"",
            WS_POPUP,
            0, 0,
            static_cast<int>(m_surfaceWidth),
            static_cast<int>(m_surfaceHeight),
            nullptr,
            nullptr,
            m_instance,
            nullptr);

        if (!m_hwnd) {
            return false;
        }

        ShowWindow(m_hwnd, SW_HIDE);
        m_windowVisible = false;
        return true;
    }

    bool createCursorGeometry() noexcept {
        ComPtr<ID2D1PathGeometry> geo;
        HRESULT hr = m_d2dFactory->CreatePathGeometry(&geo);
        if (FAILED(hr)) {
            return false;
        }

        ComPtr<ID2D1GeometrySink> sink;
        hr = geo->Open(&sink);
        if (FAILED(hr)) {
            return false;
        }

        sink->BeginFigure(D2D1::Point2F(0.0f, 0.0f), D2D1_FIGURE_BEGIN_FILLED);
        const D2D1_POINT_2F pts[] = {
            D2D1::Point2F(0.0f, 1.0f),
            D2D1::Point2F(0.24f, 0.77f),
            D2D1::Point2F(0.39f, 1.05f),
            D2D1::Point2F(0.52f, 0.99f),
            D2D1::Point2F(0.37f, 0.71f),
            D2D1::Point2F(0.68f, 0.69f),
        };
        sink->AddLines(pts, static_cast<UINT32>(std::size(pts)));
        sink->EndFigure(D2D1_FIGURE_END_CLOSED);
        hr = sink->Close();
        if (FAILED(hr)) {
            return false;
        }

        m_cursorGeometry = std::move(geo);

        D2D1_STROKE_STYLE_PROPERTIES strokeProps{};
        strokeProps.lineJoin = D2D1_LINE_JOIN_ROUND;
        strokeProps.startCap = D2D1_CAP_STYLE_ROUND;
        strokeProps.endCap = D2D1_CAP_STYLE_ROUND;
        hr = m_d2dFactory->CreateStrokeStyle(strokeProps, nullptr, 0, &m_outlineStrokeStyle);
        return SUCCEEDED(hr);
    }

    bool createRenderTargetBitmap() noexcept {
        if (!m_swapChain || !m_d2dContext) {
            return false;
        }

        ComPtr<IDXGISurface> surface;
        HRESULT hr = m_swapChain->GetBuffer(0, IID_PPV_ARGS(&surface));
        if (FAILED(hr)) {
            return false;
        }

        const D2D1_BITMAP_PROPERTIES1 bitmapProps = D2D1::BitmapProperties1(
            D2D1_BITMAP_OPTIONS_TARGET | D2D1_BITMAP_OPTIONS_CANNOT_DRAW,
            D2D1::PixelFormat(DXGI_FORMAT_B8G8R8A8_UNORM, D2D1_ALPHA_MODE_PREMULTIPLIED));

        m_targetBitmap.Reset();
        hr = m_d2dContext->CreateBitmapFromDxgiSurface(
            surface.Get(), &bitmapProps, &m_targetBitmap);
        if (FAILED(hr)) {
            return false;
        }

        m_d2dContext->SetTarget(m_targetBitmap.Get());
        return true;
    }

    bool createGraphicsResources() noexcept {
        const UINT deviceFlags = D3D11_CREATE_DEVICE_BGRA_SUPPORT;
        const D3D_FEATURE_LEVEL levels[] = {
            D3D_FEATURE_LEVEL_11_1,
            D3D_FEATURE_LEVEL_11_0,
            D3D_FEATURE_LEVEL_10_1,
            D3D_FEATURE_LEVEL_10_0,
        };
        D3D_FEATURE_LEVEL achieved{};

        HRESULT hr = D3D11CreateDevice(
            nullptr,
            D3D_DRIVER_TYPE_HARDWARE,
            nullptr,
            deviceFlags,
            levels,
            static_cast<UINT>(std::size(levels)),
            D3D11_SDK_VERSION,
            &m_d3dDevice,
            &achieved,
            &m_d3dContext);

        if (FAILED(hr)) {
            hr = D3D11CreateDevice(
                nullptr,
                D3D_DRIVER_TYPE_WARP,
                nullptr,
                deviceFlags,
                levels,
                static_cast<UINT>(std::size(levels)),
                D3D11_SDK_VERSION,
                &m_d3dDevice,
                &achieved,
                &m_d3dContext);
            if (FAILED(hr)) {
                return false;
            }
        }

        hr = m_d3dDevice.As(&m_dxgiDevice);
        if (FAILED(hr)) {
            return false;
        }

        ComPtr<IDXGIAdapter> adapter;
        hr = m_dxgiDevice->GetAdapter(&adapter);
        if (FAILED(hr)) {
            return false;
        }

        ComPtr<IDXGIFactory2> dxgiFactory;
        hr = adapter->GetParent(IID_PPV_ARGS(&dxgiFactory));
        if (FAILED(hr)) {
            return false;
        }

        DXGI_SWAP_CHAIN_DESC1 scDesc{};
        scDesc.Width = m_surfaceWidth;
        scDesc.Height = m_surfaceHeight;
        scDesc.Format = DXGI_FORMAT_B8G8R8A8_UNORM;
        scDesc.SampleDesc.Count = 1;
        scDesc.BufferUsage = DXGI_USAGE_RENDER_TARGET_OUTPUT;
        scDesc.BufferCount = 2;
        scDesc.SwapEffect = DXGI_SWAP_EFFECT_FLIP_SEQUENTIAL;
        scDesc.AlphaMode = DXGI_ALPHA_MODE_PREMULTIPLIED;
        scDesc.Scaling = DXGI_SCALING_STRETCH;

        hr = dxgiFactory->CreateSwapChainForComposition(
            m_dxgiDevice.Get(), &scDesc, nullptr, &m_swapChain);
        if (FAILED(hr)) {
            return false;
        }

        D2D1_FACTORY_OPTIONS factoryOpts{};
        hr = D2D1CreateFactory(
            D2D1_FACTORY_TYPE_SINGLE_THREADED,
            __uuidof(ID2D1Factory1),
            &factoryOpts,
            reinterpret_cast<void**>(m_d2dFactory.ReleaseAndGetAddressOf()));
        if (FAILED(hr)) {
            return false;
        }

        hr = m_d2dFactory->CreateDevice(m_dxgiDevice.Get(), &m_d2dDevice);
        if (FAILED(hr)) {
            return false;
        }

        hr = m_d2dDevice->CreateDeviceContext(D2D1_DEVICE_CONTEXT_OPTIONS_NONE, &m_d2dContext);
        if (FAILED(hr)) {
            return false;
        }
        m_d2dContext->SetDpi(96.0f, 96.0f);
        m_d2dContext->SetAntialiasMode(D2D1_ANTIALIAS_MODE_PER_PRIMITIVE);

        if (!createRenderTargetBitmap() || !createCursorGeometry()) {
            return false;
        }

        hr = m_d2dContext->CreateSolidColorBrush(
            D2D1::ColorF(1.0f, 1.0f, 1.0f, 1.0f), &m_fillBrush);
        if (FAILED(hr)) {
            return false;
        }
        hr = m_d2dContext->CreateSolidColorBrush(
            D2D1::ColorF(0.07f, 0.07f, 0.09f, 1.0f), &m_outlineBrush);
        if (FAILED(hr)) {
            return false;
        }
        hr = m_d2dContext->CreateSolidColorBrush(
            D2D1::ColorF(0.0f, 0.0f, 0.0f, 0.30f), &m_shadowBrush);
        if (FAILED(hr)) {
            return false;
        }
        applyPointerStyleColors();

        hr = DCompositionCreateDevice(m_dxgiDevice.Get(), IID_PPV_ARGS(&m_dcompDevice));
        if (FAILED(hr)) {
            return false;
        }
        hr = m_dcompDevice->CreateTargetForHwnd(m_hwnd, TRUE, &m_dcompTarget);
        if (FAILED(hr)) {
            return false;
        }
        hr = m_dcompDevice->CreateVisual(&m_dcompVisual);
        if (FAILED(hr)) {
            return false;
        }
        hr = m_dcompVisual->SetContent(m_swapChain.Get());
        if (FAILED(hr)) {
            return false;
        }
        hr = m_dcompTarget->SetRoot(m_dcompVisual.Get());
        if (FAILED(hr)) {
            return false;
        }
        hr = m_dcompDevice->Commit();
        return SUCCEEDED(hr);
    }

    void releaseGraphicsResources() noexcept {
        if (m_d2dContext) {
            m_d2dContext->SetTarget(nullptr);
        }
        m_dcompVisual.Reset();
        m_dcompTarget.Reset();
        m_dcompDevice.Reset();
        m_outlineStrokeStyle.Reset();
        m_shadowBrush.Reset();
        m_outlineBrush.Reset();
        m_fillBrush.Reset();
        m_cursorGeometry.Reset();
        m_targetBitmap.Reset();
        m_d2dContext.Reset();
        m_d2dDevice.Reset();
        m_d2dFactory.Reset();
        m_swapChain.Reset();
        m_dxgiDevice.Reset();
        m_d3dContext.Reset();
        m_d3dDevice.Reset();
    }

    bool resizeSwapChainIfNeeded(double dpiScale, bool force = false) noexcept {
        const UINT prevW = m_surfaceWidth;
        const UINT prevH = m_surfaceHeight;
        if (!force && std::abs(dpiScale - m_currentDpiScale) < 0.05) {
            return true;
        }
        computeSurfaceMetrics(dpiScale);
        if (force && m_surfaceWidth == prevW && m_surfaceHeight == prevH) {
            return true;
        }
        if (!m_swapChain || !m_d2dContext) {
            return false;
        }

        m_d2dContext->SetTarget(nullptr);
        m_targetBitmap.Reset();

        const HRESULT hr = m_swapChain->ResizeBuffers(
            2, m_surfaceWidth, m_surfaceHeight, DXGI_FORMAT_B8G8R8A8_UNORM, 0);
        if (FAILED(hr)) {
            return false;
        }
        return createRenderTargetBitmap();
    }

    void setWindowHidden() noexcept {
        if (m_hwnd && m_windowVisible) {
            ShowWindow(m_hwnd, SW_HIDE);
            m_windowVisible = false;
        }
    }

    bool handleDeviceLost() noexcept {
        releaseGraphicsResources();
        if (createGraphicsResources()) {
            return true;
        }
        m_initialized = false;
        return false;
    }

    bool renderFrame(POINT cursorPos, double scale, double opacity, double dpiScale) noexcept {
        if (!m_initialized || !m_d2dContext || !m_swapChain || !m_dcompDevice) {
            return false;
        }

        if (!resizeSwapChainIfNeeded(dpiScale)) {
            return false;
        }

        const int winX = static_cast<int>(std::llround(static_cast<double>(cursorPos.x) - m_padPx));
        const int winY = static_cast<int>(std::llround(static_cast<double>(cursorPos.y) - m_padPx));

        SetWindowPos(
            m_hwnd,
            HWND_TOPMOST,
            winX,
            winY,
            static_cast<int>(m_surfaceWidth),
            static_cast<int>(m_surfaceHeight),
            SWP_NOACTIVATE | (m_windowVisible ? 0u : SWP_SHOWWINDOW));
        m_windowVisible = true;

        const float pixelHeight =
            static_cast<float>(m_config.baseCursorHeightDip * scale * m_currentDpiScale);
        const float originX = static_cast<float>(m_padPx);
        const float originY = static_cast<float>(m_padPx);
        const float alpha = static_cast<float>(std::clamp(opacity, 0.0, 1.0));
        const float outlineWidth = std::max(1.5f, static_cast<float>(1.6 * m_currentDpiScale));

        m_d2dContext->BeginDraw();
        m_d2dContext->Clear(D2D1::ColorF(0.0f, 0.0f, 0.0f, 0.0f));

        if (m_config.shadowEnabled) {
            const float shadowOffset =
                static_cast<float>(2.5 * m_currentDpiScale * std::min(scale, 2.0));
            const D2D1::Matrix3x2F shadowXf =
                D2D1::Matrix3x2F::Scale(pixelHeight, pixelHeight) *
                D2D1::Matrix3x2F::Translation(originX + shadowOffset, originY + shadowOffset);
            m_d2dContext->SetTransform(shadowXf);
            m_shadowBrush->SetOpacity(0.28f * alpha);
            m_d2dContext->FillGeometry(m_cursorGeometry.Get(), m_shadowBrush.Get());
        }

        const D2D1::Matrix3x2F cursorXf =
            D2D1::Matrix3x2F::Scale(pixelHeight, pixelHeight) *
            D2D1::Matrix3x2F::Translation(originX, originY);
        m_d2dContext->SetTransform(cursorXf);

        m_fillBrush->SetOpacity(alpha);
        m_outlineBrush->SetOpacity(alpha);
        m_d2dContext->FillGeometry(m_cursorGeometry.Get(), m_fillBrush.Get());
        m_d2dContext->DrawGeometry(
            m_cursorGeometry.Get(),
            m_outlineBrush.Get(),
            outlineWidth / std::max(1.0f, pixelHeight),
            m_outlineStrokeStyle.Get());

        m_d2dContext->SetTransform(D2D1::Matrix3x2F::Identity());
        HRESULT hr = m_d2dContext->EndDraw();
        if (hr == D2DERR_RECREATE_TARGET) {
            return handleDeviceLost();
        }
        if (FAILED(hr)) {
            return false;
        }

        hr = m_swapChain->Present(0, 0);
        if (hr == DXGI_ERROR_DEVICE_REMOVED || hr == DXGI_ERROR_DEVICE_RESET) {
            return handleDeviceLost();
        }
        if (FAILED(hr)) {
            return false;
        }

        hr = m_dcompDevice->Commit();
        return SUCCEEDED(hr);
    }

    OverlayConfig m_config;
    OverlayAnimation m_animation;
    HINSTANCE m_instance = nullptr;
    HWND m_hwnd = nullptr;
    bool m_classRegistered = false;
    bool m_windowVisible = false;
    bool m_initialized = false;

    UINT m_surfaceWidth = 320;
    UINT m_surfaceHeight = 320;
    double m_padPx = 48.0;
    double m_currentDpiScale = 1.0;
    int m_currentRefreshRateHz = 60;

    ComPtr<ID3D11Device> m_d3dDevice;
    ComPtr<ID3D11DeviceContext> m_d3dContext;
    ComPtr<IDXGIDevice> m_dxgiDevice;
    ComPtr<IDXGISwapChain1> m_swapChain;

    ComPtr<ID2D1Factory1> m_d2dFactory;
    ComPtr<ID2D1Device> m_d2dDevice;
    ComPtr<ID2D1DeviceContext> m_d2dContext;
    ComPtr<ID2D1Bitmap1> m_targetBitmap;

    ComPtr<ID2D1PathGeometry> m_cursorGeometry;
    ComPtr<ID2D1SolidColorBrush> m_fillBrush;
    ComPtr<ID2D1SolidColorBrush> m_outlineBrush;
    ComPtr<ID2D1SolidColorBrush> m_shadowBrush;
    ComPtr<ID2D1StrokeStyle> m_outlineStrokeStyle;

    ComPtr<IDCompositionDevice> m_dcompDevice;
    ComPtr<IDCompositionTarget> m_dcompTarget;
    ComPtr<IDCompositionVisual> m_dcompVisual;
};

////////////////////////////////////////////////////////////////////////////////
// Worker thread state

struct WorkerContext {
    ModSettings settings;
    MonotonicClock clock;
    ShakeDetector detector;
    CursorOverlayRenderer renderer;
    MagnificationCursorVisibility cursorVisibility;
    bool buttonDown = false;
    bool timerActive = false;
    HWND inputHwnd = nullptr;
};

HANDLE g_workerThread = nullptr;
DWORD g_workerThreadId = 0;
std::atomic<bool> g_stopRequested{false};
std::atomic<bool> g_settingsDirty{false};
WorkerContext* g_ctx = nullptr;

bool IsAnyMouseButtonDownNow() noexcept {
    return (GetAsyncKeyState(VK_LBUTTON) & 0x8000) != 0 ||
           (GetAsyncKeyState(VK_RBUTTON) & 0x8000) != 0 ||
           (GetAsyncKeyState(VK_MBUTTON) & 0x8000) != 0 ||
           (GetAsyncKeyState(VK_XBUTTON1) & 0x8000) != 0 ||
           (GetAsyncKeyState(VK_XBUTTON2) & 0x8000) != 0;
}

void StopOverlayAndRestoreCursor(WorkerContext& ctx) noexcept {
    if (ctx.timerActive && ctx.inputHwnd) {
        KillTimer(ctx.inputHwnd, kAnimationTimerId);
        ctx.timerActive = false;
    }
    ctx.renderer.hide();
    ctx.cursorVisibility.restore();
}

void ApplyLatestSettings(WorkerContext& ctx) noexcept {
    ctx.settings = LoadModSettings();
    ctx.detector.updateConfig(ShakeDetectorConfig::fromModSettings(ctx.settings));
    ctx.renderer.updateConfig(OverlayConfig::fromModSettings(ctx.settings));

    if (!ctx.settings.enabled) {
        StopOverlayAndRestoreCursor(ctx);
    } else if (!ctx.settings.hideRealCursor) {
        ctx.cursorVisibility.restore();
    }
}

void HandleRawMouseInput(WorkerContext& ctx, HRAWINPUT hRawInput) noexcept {
    if (!ctx.settings.enabled) {
        return;
    }

    UINT size = 0;
    if (GetRawInputData(hRawInput, RID_INPUT, nullptr, &size, sizeof(RAWINPUTHEADER)) != 0 ||
        size == 0) {
        return;
    }

    // Stack buffer for standard RAWINPUT mouse packets (avoids heap allocations).
    BYTE stackBuf[128];
    if (size > sizeof(stackBuf)) {
        return;
    }

    if (GetRawInputData(hRawInput, RID_INPUT, stackBuf, &size, sizeof(RAWINPUTHEADER)) != size) {
        return;
    }

    const RAWINPUT* raw = reinterpret_cast<const RAWINPUT*>(stackBuf);
    if (raw->header.dwType != RIM_TYPEMOUSE) {
        return;
    }

    const RAWMOUSE& mouse = raw->data.mouse;

    // Update tracked button state from Raw Input flags, fallback-synced with key state.
    if (mouse.usButtonFlags & (RI_MOUSE_LEFT_BUTTON_DOWN | RI_MOUSE_RIGHT_BUTTON_DOWN |
                               RI_MOUSE_MIDDLE_BUTTON_DOWN | RI_MOUSE_BUTTON_4_DOWN |
                               RI_MOUSE_BUTTON_5_DOWN)) {
        ctx.buttonDown = true;
    } else if (mouse.usButtonFlags & (RI_MOUSE_LEFT_BUTTON_UP | RI_MOUSE_RIGHT_BUTTON_UP |
                                      RI_MOUSE_MIDDLE_BUTTON_UP | RI_MOUSE_BUTTON_4_UP |
                                      RI_MOUSE_BUTTON_5_UP)) {
        ctx.buttonDown = IsAnyMouseButtonDownNow();
    }

    if (mouse.lLastX == 0 && mouse.lLastY == 0) {
        return;
    }

    MouseMovementEvent event{};
    event.timestampNs = ctx.clock.nowNs();
    event.deltaX = mouse.lLastX;
    event.deltaY = mouse.lLastY;
    event.absolute = (mouse.usFlags & MOUSE_MOVE_ABSOLUTE) != 0;
    event.buttonDown = ctx.buttonDown;

    if (!ctx.detector.processEvent(event)) {
        return;
    }

    if (ctx.settings.disableInFullscreen && IsFullscreenAppActive()) {
        return;
    }

    if (ctx.settings.hideRealCursor) {
        ctx.cursorVisibility.suppress();
    }

    ctx.renderer.showOrRefresh(event.timestampNs);

    if (!ctx.timerActive && ctx.inputHwnd) {
        const UINT intervalMs = ctx.renderer.recommendedTimerIntervalMs();
        if (SetTimer(ctx.inputHwnd, kAnimationTimerId, intervalMs, nullptr) != 0) {
            ctx.timerActive = true;
        }
    }
}

LRESULT CALLBACK InputWndProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam) noexcept {
    if (g_ctx) {
        switch (msg) {
            case WM_INPUT:
                HandleRawMouseInput(*g_ctx, reinterpret_cast<HRAWINPUT>(lParam));
                return 0;

            case WM_TIMER:
                if (wParam == kAnimationTimerId) {
                    const std::uint64_t nowNs = g_ctx->clock.nowNs();
                    const bool needsMore = g_ctx->renderer.update(nowNs);
                    if (!needsMore) {
                        KillTimer(hwnd, kAnimationTimerId);
                        g_ctx->timerActive = false;
                        g_ctx->cursorVisibility.restore();
                    }
                    return 0;
                }
                break;

            default:
                break;
        }
    }
    return DefWindowProcW(hwnd, msg, wParam, lParam);
}

DWORD WINAPI WorkerThreadProc(LPVOID) {
    // Make this thread Per-Monitor v2 DPI aware if supported.
    if (auto setCtx = reinterpret_cast<BOOL(WINAPI*)(DPI_AWARENESS_CONTEXT)>(
            GetProcAddress(GetModuleHandleW(L"user32.dll"), "SetThreadDpiAwarenessContext"))) {
        setCtx(DPI_AWARENESS_CONTEXT_PER_MONITOR_AWARE_V2);
    }

    WorkerContext ctx;
    ctx.settings = LoadModSettings();
    ctx.detector.updateConfig(ShakeDetectorConfig::fromModSettings(ctx.settings));
    ctx.renderer.updateConfig(OverlayConfig::fromModSettings(ctx.settings));

    g_ctx = &ctx;

    WNDCLASSEXW wc{};
    wc.cbSize = sizeof(wc);
    wc.lpfnWndProc = &InputWndProc;
    wc.hInstance = GetModuleHandleW(nullptr);
    wc.lpszClassName = kInputWindowClass;

    bool classRegistered = false;
    if (RegisterClassExW(&wc)) {
        classRegistered = true;
    } else if (GetLastError() != ERROR_CLASS_ALREADY_EXISTS) {
        g_ctx = nullptr;
        return 1;
    }

    HWND inputHwnd = CreateWindowExW(
        0,
        kInputWindowClass,
        L"",
        0,
        0, 0, 0, 0,
        HWND_MESSAGE,
        nullptr,
        wc.hInstance,
        nullptr);

    if (!inputHwnd) {
        if (classRegistered) {
            UnregisterClassW(kInputWindowClass, wc.hInstance);
        }
        g_ctx = nullptr;
        return 1;
    }
    ctx.inputHwnd = inputHwnd;

    if (!ctx.renderer.initialize()) {
        DestroyWindow(inputHwnd);
        if (classRegistered) {
            UnregisterClassW(kInputWindowClass, wc.hInstance);
        }
        g_ctx = nullptr;
        Wh_Log(L"Failed to initialize GPU overlay renderer (D3D11 + DXGI + D2D1 + DComp)");
        return 1;
    }

    if (!ctx.cursorVisibility.initialize()) {
        Wh_Log(L"Magnification API unavailable; enlarged overlay will run with real cursor visible");
    }

    RAWINPUTDEVICE rid{};
    rid.usUsagePage = 0x01;  // HID_USAGE_PAGE_GENERIC
    rid.usUsage = 0x02;      // HID_USAGE_GENERIC_MOUSE
    rid.dwFlags = RIDEV_INPUTSINK;
    rid.hwndTarget = inputHwnd;

    if (!RegisterRawInputDevices(&rid, 1, sizeof(rid))) {
        Wh_Log(L"RegisterRawInputDevices failed: %lu", GetLastError());
        ctx.cursorVisibility.shutdown();
        ctx.renderer.shutdown();
        DestroyWindow(inputHwnd);
        if (classRegistered) {
            UnregisterClassW(kInputWindowClass, wc.hInstance);
        }
        g_ctx = nullptr;
        return 1;
    }

    Wh_Log(L"Shake to Find Cursor (GPU Overlay) started");

    MSG msg{};
    while (!g_stopRequested.load(std::memory_order_acquire)) {
        const BOOL ret = GetMessageW(&msg, nullptr, 0, 0);
        if (ret <= 0) {
            break;
        }
        if (msg.message == WM_APP_RELOAD_SETTINGS ||
            g_settingsDirty.exchange(false, std::memory_order_acq_rel)) {
            ApplyLatestSettings(ctx);
        }
        TranslateMessage(&msg);
        DispatchMessageW(&msg);
    }

    // Unregister Raw Input cleanly.
    RAWINPUTDEVICE removeRid{};
    removeRid.usUsagePage = 0x01;
    removeRid.usUsage = 0x02;
    removeRid.dwFlags = RIDEV_REMOVE;
    removeRid.hwndTarget = nullptr;
    RegisterRawInputDevices(&removeRid, 1, sizeof(removeRid));

    StopOverlayAndRestoreCursor(ctx);
    ctx.cursorVisibility.shutdown();
    ctx.renderer.shutdown();

    DestroyWindow(inputHwnd);
    if (classRegistered) {
        UnregisterClassW(kInputWindowClass, wc.hInstance);
    }
    g_ctx = nullptr;

    Wh_Log(L"Shake to Find Cursor (GPU Overlay) stopped");
    return 0;
}

}  // namespace

////////////////////////////////////////////////////////////////////////////////
// Windhawk mod lifecycle

BOOL Wh_ModInit() {
    g_stopRequested.store(false, std::memory_order_release);
    g_settingsDirty.store(false, std::memory_order_release);

    g_workerThread = CreateThread(
        nullptr, 0, &WorkerThreadProc, nullptr, 0, &g_workerThreadId);
    if (!g_workerThread) {
        Wh_Log(L"Failed to create worker thread: %lu", GetLastError());
        return FALSE;
    }

    return TRUE;
}

void Wh_ModUninit() {
    g_stopRequested.store(true, std::memory_order_release);
    if (g_workerThreadId != 0) {
        PostThreadMessageW(g_workerThreadId, WM_QUIT, 0, 0);
    }
    if (g_workerThread) {
        WaitForSingleObject(g_workerThread, 5000);
        CloseHandle(g_workerThread);
        g_workerThread = nullptr;
    }
    g_workerThreadId = 0;
}

void Wh_ModSettingsChanged() {
    g_settingsDirty.store(true, std::memory_order_release);
    if (g_workerThreadId != 0) {
        PostThreadMessageW(g_workerThreadId, WM_APP_RELOAD_SETTINGS, 0, 0);
    }
}

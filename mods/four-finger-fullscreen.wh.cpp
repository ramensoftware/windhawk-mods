// ==WindhawkMod==
// @id              four-finger-fullscreen
// @name            Four-Finger Fullscreen
// @name:zh-TW      四指開合切換全螢幕
// @description     Spread or pinch three fingers above one to slide the taskbar and toggle F11 fullscreen.
// @description:zh-TW 上三指、下一指開合，工作列跟隨指距滑動，達門檻時切換 F11 全螢幕。
// @version         1.1.1
// @author          Huanz
// @github          https://github.com/ziHuanTzeng
// @include         explorer.exe
// @compilerOptions -lhid -ldwmapi -lshell32
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Four-Finger Fullscreen

Use a Windows Precision Touchpad that reports four simultaneous contacts. Open an app that supports F11 fullscreen. Place your index, middle, and ring fingers side by side above your thumb. Keep that layout as you move your thumb toward or away from the upper three fingers.

- **Spread** in a windowed app to slide the taskbar off the screen and enter fullscreen.
- **Pinch** in a fullscreen app to slide the taskbar back in and exit fullscreen.
- The taskbar follows the gesture when Windows allows it to be moved. F11 is sent once the gesture crosses the threshold. Release early to return the taskbar to its starting position. Lift all four fingers before starting another gesture.

Use the **Gesture threshold** setting to adjust sensitivity. **Full taskbar slide duration** sets the time for a full-length slide. Shorter finishing and return movements take proportionally less time.

The foreground app decides how F11 behaves. Elevated apps may ignore the simulated key. If Windows fully hides the taskbar in fullscreen, the mod can try to slide it in after exit. Taskbar auto-hide, display arrangements, and Explorer behavior can affect whether the slide is visible. The fullscreen toggle is still attempted when the taskbar cannot be moved. The Windows 11 animation is awaiting verification on a physical touchpad.

## 繁體中文

在支援 F11 全螢幕的視窗中，將食指、中指、無名指並排放在上方，拇指放在下方。保持這個排列，拉開或縮短拇指與上方三指的距離。

- **外展**時，工作列隨著手勢滑出螢幕。開合幅度達門檻時送出 F11。前景視窗已全螢幕時忽略。
- **內縮**時，工作列隨著手勢滑入螢幕。開合幅度達門檻時送出 F11。一般視窗中忽略。
- 手勢未達門檻就放開時，工作列會滑回原位。每次切換後，請抬起全部手指再開始下一次。

模組以視窗在目前螢幕上的範圍判斷全螢幕。F11 的作用由前景程式決定，高權限視窗可能收不到模擬按鍵。
如果工作列在全螢幕期間被 Windows 隱藏，模組會在退出全螢幕後嘗試滑入。啟用自動隱藏時，動畫能否顯示取決於 Windows 當下是否呈現工作列。若沒有可移動的工作列，或滑動會跨到另一個螢幕，手勢仍可送出 F11。

適用於能回報四指位置的 Windows 精確式觸控板。Windows 的四指滑動和點按手勢照常運作。Windows 11 的工作列動畫仍待實體觸控板驗證。
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- slideDuration: 420
  $name: Full taskbar slide duration (ms)
  $name:zh-TW: 工作列完整滑動時間（毫秒）
  $description: Time for a full-length slide. Shorter finishing and return movements take proportionally less time. Range 120–1500 ms.
  $description:zh-TW: 手勢完成後的收尾及取消後的回彈，依剩餘距離換算時間。可設定 120–1500 毫秒。
- gestureThreshold: 18
  $name: Gesture threshold (%)
  $name:zh-TW: 開合幅度（%）
  $description: How much the distance between the lower finger and the upper three must change. Lower values are more sensitive. Range 10–45%.
  $description:zh-TW: 下方手指和上方三指須改變的相對指距。數值愈低愈靈敏，可設定 10–45。
*/
// ==/WindhawkModSettings==

#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#include <dwmapi.h>
#include <hidsdi.h>
#include <shellapi.h>

#include <algorithm>
#include <array>
#include <atomic>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <cwchar>
#include <map>
#include <optional>
#include <vector>

namespace {

enum class Gesture { Spread, Pinch };
enum class GestureStage { Began, Tracking, Triggered, Cancelled };

struct GestureEvent {
    Gesture gesture;
    GestureStage stage;
    double progress;
    HANDLE device = nullptr;
};

class TouchpadInput {
    static constexpr USAGE kDigitizer = 0x0D;
    static constexpr USAGE kDesktop = 0x01;
    static constexpr USAGE kTip = 0x42;
    static constexpr USAGE kConfidence = 0x47;
    static constexpr USAGE kContactId = 0x51;
    static constexpr USAGE kContactCount = 0x54;
    static constexpr USAGE kScanTime = 0x56;
    static constexpr USAGE kX = 0x30;
    static constexpr USAGE kY = 0x31;
    static constexpr size_t kFingerCount = 4;
    static constexpr size_t kUpperCount = kFingerCount - 1;

    struct Point {
        ULONG id = 0;
        double x = 0;
        double y = 0;
    };

    struct Frame {
        ULONG expected = 0;
        ULONG received = 0;
        ULONG tips = 0;
        ULONG fingers = 0;
        UCHAR reportId = 0;
        ULONGLONG started = 0;
        std::optional<ULONG> scan;
        std::array<Point, kFingerCount> points{};
    };

    class Recognizer {
        static constexpr ULONGLONG kFrameGapMs = 400;
        static constexpr ULONGLONG kWarmupMs = 45;

        struct Pose {
            size_t lower;
            std::array<double, kUpperCount> distances;
        };

        bool latched_ = false;
        std::optional<Pose> baseline_;
        std::optional<Gesture> tracking_;
        std::optional<ULONG> baselineScan_;
        ULONGLONG baselineTime_ = 0;
        ULONGLONG lastFrame_ = 0;
        std::array<ULONG, kFingerCount> ids_{};

        static double Median(std::array<double, kUpperCount> values) {
            std::sort(values.begin(), values.end());
            return values[1];
        }

        static std::optional<Pose> Measure(
            const std::array<Point, kFingerCount>& points, bool starting) {
            // Precision Touchpad coordinates start at the upper left.
            const auto lower = std::max_element(
                points.begin(), points.end(),
                [](const Point& a, const Point& b) { return a.y < b.y; });

            std::array<double, kUpperCount> upperX{};
            double top = lower->y;
            double bottom = 0;
            Pose pose{static_cast<size_t>(lower - points.begin()), {}};
            size_t index = 0;
            for (const Point& upper : points) {
                if (&upper != &*lower) {
                    upperX[index] = upper.x;
                    top = std::min(top, upper.y);
                    bottom = std::max(bottom, upper.y);
                    pose.distances[index] =
                        std::hypot(upper.x - lower->x, upper.y - lower->y);
                    ++index;
                }
            }
            std::sort(upperX.begin(), upperX.end());
            const double width = upperX.back() - upperX.front();
            const double height = bottom - top;
            const double gap = lower->y - bottom;

            // Permit a tilted row and relax the separation as the hand closes.
            const double minimumGap = starting ? std::max(0.022, 0.65 * height)
                                               : std::max(0.008, 0.20 * height);
            if (width < 0.068 || upperX[1] - upperX[0] < 0.012 ||
                upperX[2] - upperX[1] < 0.012 ||
                height > width * (starting ? 0.68 : 0.82) || gap < minimumGap) {
                return {};
            }
            return pose;
        }

        std::optional<GestureEvent> CancelPreview() {
            if (!tracking_) {
                return {};
            }
            const Gesture previous = *tracking_;
            tracking_.reset();
            return GestureEvent{previous, GestureStage::Cancelled, 0.0};
        }

    public:
        std::optional<GestureEvent> InvalidateBaseline() {
            baseline_.reset();
            latched_ |= tracking_.has_value();
            return CancelPreview();
        }

        std::optional<GestureEvent> Expire(ULONGLONG now) {
            if (baseline_ && now - lastFrame_ > kFrameGapMs) {
                return InvalidateBaseline();
            }
            return {};
        }

        std::optional<GestureEvent> Update(Frame& frame, ULONGLONG now,
                                           int sensitivityPercent) {
            if (frame.tips == 0) {
                baseline_.reset();
                latched_ = false;
                return CancelPreview();
            }
            if (frame.tips > kFingerCount) {
                latched_ = true;
            }
            if (latched_ || frame.tips != kFingerCount ||
                frame.fingers != kFingerCount) {
                return InvalidateBaseline();
            }
            if (auto expired = Expire(now)) {
                return expired;
            }

            std::sort(frame.points.begin(), frame.points.end(),
                      [](const Point& a, const Point& b) { return a.id < b.id; });
            std::array<ULONG, kFingerCount> ids;
            for (size_t i = 0; i < kFingerCount; ++i) {
                ids[i] = frame.points[i].id;
                if (i > 0 && ids[i] == ids[i - 1]) {
                    return InvalidateBaseline();
                }
            }

            if (baseline_ && ids != ids_) {
                if (auto cancelled = InvalidateBaseline()) {
                    return cancelled;
                }
            }
            auto current = Measure(frame.points, !baseline_);
            if (!current) {
                return InvalidateBaseline();
            }
            if (!baseline_) {
                baseline_ = *current;
                baselineScan_ = frame.scan;
                ids_ = ids;
                baselineTime_ = lastFrame_ = now;
                return std::nullopt;
            }
            if (current->lower != baseline_->lower) {
                return InvalidateBaseline();
            }
            lastFrame_ = now;
            if (now - baselineTime_ < kWarmupMs) {
                // One Raw Input message can contain several reports. Use the
                // device's wrapping 100 us scan clock for close batches.
                const ULONG scanElapsed = frame.scan && baselineScan_
                                              ? (*frame.scan - *baselineScan_) & 0xffff
                                              : 0;
                if (scanElapsed < kWarmupMs * 10 || scanElapsed > 2000) {
                    return {};
                }
            }

            // Matching by ID keeps each distance attached to the same pair.
            // The median removes movement from just one of the upper fingers.
            std::array<double, kUpperCount> changes{};
            for (size_t i = 0; i < changes.size(); ++i) {
                changes[i] = current->distances[i] - baseline_->distances[i];
            }
            const double change = Median(changes);
            const double threshold = std::max(
                0.032, Median(baseline_->distances) * sensitivityPercent / 100.0);
            const double deadzone = threshold * 0.15;
            const Gesture direction = change > 0 ? Gesture::Spread : Gesture::Pinch;
            if (std::abs(change) <= deadzone || (tracking_ && *tracking_ != direction)) {
                return CancelPreview();
            }
            if (std::abs(change) < threshold) {
                tracking_ = direction;
                const double progress =
                    (std::abs(change) - deadzone) / (threshold - deadzone);
                return GestureEvent{direction, GestureStage::Tracking, progress};
            }
            latched_ = true;
            tracking_.reset();
            return GestureEvent{direction, GestureStage::Triggered, 1.0};
        }
    };

    struct Axis {
        LONG minimum = 0;
        LONG maximum = 0;
        USHORT bits = 0;
        double physicalSpan = 0;
        ULONG units = 0;
        ULONG exponent = 0;
        double scale = 1;

        void Set(const HIDP_VALUE_CAPS& cap) {
            minimum = cap.LogicalMin;
            maximum = cap.LogicalMax;
            bits = cap.BitSize;
            physicalSpan = static_cast<double>(cap.PhysicalMax) - cap.PhysicalMin;
            units = cap.Units;
            exponent = cap.UnitsExp;
        }

        bool Valid() const {
            return maximum > minimum && bits > 0 && bits <= 32;
        }

        bool Normalize(ULONG value, double& result) const {
            int64_t signedValue = value;
            if (minimum < 0) {
                const uint64_t signBit = uint64_t{1} << (bits - 1);
                if (value & signBit) {
                    signedValue -= static_cast<int64_t>(signBit << 1);
                }
            }
            if (signedValue < minimum || signedValue > maximum) {
                return false;
            }
            result = (static_cast<double>(signedValue) - minimum) /
                     (static_cast<double>(maximum) - minimum) * scale;
            return true;
        }
    };

    struct Slot {
        bool hasId = false;
        Axis x;
        Axis y;
    };

    struct Layout {
        bool hasCount = false;
        bool hasScan = false;
        std::map<USHORT, Slot> slots;
    };

    struct Device {
        std::vector<BYTE> preparsed;
        std::vector<USAGE> usages;
        std::map<UCHAR, Layout> layouts;
        ULONG reportSize = 0;
        Frame pending;
        Recognizer recognizer;

        PHIDP_PREPARSED_DATA Descriptor() {
            return reinterpret_cast<PHIDP_PREPARSED_DATA>(preparsed.data());
        }

        static bool HasUsage(const HIDP_VALUE_CAPS& cap, USAGE usage) {
            if (cap.IsRange) {
                return cap.Range.UsageMin <= usage && usage <= cap.Range.UsageMax;
            }
            return cap.NotRange.Usage == usage;
        }

        bool Initialize(HANDLE handle) {
            UINT size = 0;
            if (GetRawInputDeviceInfoW(handle, RIDI_PREPARSEDDATA, nullptr, &size) == UINT(-1) ||
                size == 0 || size > 65536) {
                return false;
            }
            preparsed.resize(size);
            if (GetRawInputDeviceInfoW(handle, RIDI_PREPARSEDDATA, preparsed.data(),
                                       &size) != size) {
                return false;
            }

            HIDP_CAPS caps{};
            if (HidP_GetCaps(Descriptor(), &caps) != HIDP_STATUS_SUCCESS ||
                caps.UsagePage != kDigitizer || caps.Usage != 0x05 ||
                caps.NumberInputValueCaps == 0) {
                return false;
            }
            USHORT length = caps.NumberInputValueCaps;
            std::vector<HIDP_VALUE_CAPS> values(length);
            if (HidP_GetValueCaps(HidP_Input, values.data(), &length, Descriptor()) !=
                HIDP_STATUS_SUCCESS) {
                return false;
            }
            for (size_t i = 0; i < length; ++i) {
                const HIDP_VALUE_CAPS& cap = values[i];
                if (cap.IsAlias) {
                    continue;
                }
                Layout& layout = layouts[cap.ReportID];
                if (cap.LinkCollection == 0 && cap.UsagePage == kDigitizer) {
                    layout.hasCount |= HasUsage(cap, kContactCount);
                    layout.hasScan |= HasUsage(cap, kScanTime);
                } else if (cap.LinkCollection != 0) {
                    Slot& slot = layout.slots[cap.LinkCollection];
                    if (cap.UsagePage == kDigitizer && HasUsage(cap, kContactId)) {
                        slot.hasId = true;
                    }
                    if (cap.UsagePage == kDesktop && HasUsage(cap, kX)) {
                        slot.x.Set(cap);
                    }
                    if (cap.UsagePage == kDesktop && HasUsage(cap, kY)) {
                        slot.y.Set(cap);
                    }
                }
            }
            for (auto it = layouts.begin(); it != layouts.end();) {
                Layout& layout = it->second;
                for (auto slotIt = layout.slots.begin(); slotIt != layout.slots.end();) {
                    Slot& slot = slotIt->second;
                    if (!slot.hasId || !slot.x.Valid() || !slot.y.Valid()) {
                        slotIt = layout.slots.erase(slotIt);
                        continue;
                    }
                    if (slot.x.units != 0 && slot.x.units == slot.y.units &&
                        slot.x.exponent == slot.y.exponent && slot.x.physicalSpan > 0 &&
                        slot.y.physicalSpan > 0) {
                        const double span = std::max(slot.x.physicalSpan, slot.y.physicalSpan);
                        if (std::min(slot.x.physicalSpan, slot.y.physicalSpan) >= span / 5) {
                            slot.x.scale = slot.x.physicalSpan / span;
                            slot.y.scale = slot.y.physicalSpan / span;
                        }
                    }
                    ++slotIt;
                }
                if (!layout.hasCount || layout.slots.empty()) {
                    it = layouts.erase(it);
                    continue;
                }
                ++it;
            }
            if (layouts.empty() || caps.InputReportByteLength == 0) {
                return false;
            }
            usages.resize(std::max(2UL, HidP_MaxUsageListLength(HidP_Input, kDigitizer,
                                                              Descriptor())));
            reportSize = caps.InputReportByteLength;
            return true;
        }

        bool Value(PCHAR report, USAGE page, USHORT link, USAGE usage, ULONG& out) {
            return HidP_GetUsageValue(HidP_Input, page, link, usage, &out, Descriptor(),
                                      report, reportSize) == HIDP_STATUS_SUCCESS;
        }

        bool ReadSlot(PCHAR report, USHORT link, const Slot& slot) {
            ULONG length = static_cast<ULONG>(usages.size());
            NTSTATUS status = HidP_GetUsages(HidP_Input, kDigitizer, link, usages.data(),
                                             &length, Descriptor(), report, reportSize);
            if (status != HIDP_STATUS_SUCCESS && status != HIDP_STATUS_USAGE_NOT_FOUND) {
                return false;
            }
            if (status == HIDP_STATUS_USAGE_NOT_FOUND) {
                length = 0;
            }
            const auto end = usages.begin() + length;
            ULONG tipValue = 0;
            if (std::find(usages.begin(), end, kTip) == end &&
                !(Value(report, kDigitizer, link, kTip, tipValue) && tipValue != 0)) {
                return true;
            }
            ++pending.tips;
            ULONG confidenceValue = 0;
            if (std::find(usages.begin(), end, kConfidence) == end &&
                !(Value(report, kDigitizer, link, kConfidence, confidenceValue) &&
                  confidenceValue != 0)) {
                return true;
            }
            if (pending.fingers >= kFingerCount) {
                return true;
            }
            ULONG x = 0;
            ULONG y = 0;
            Point& point = pending.points[pending.fingers];
            if (!Value(report, kDigitizer, link, kContactId, point.id) ||
                !Value(report, kDesktop, link, kX, x) ||
                !Value(report, kDesktop, link, kY, y) ||
                !slot.x.Normalize(x, point.x) || !slot.y.Normalize(y, point.y)) {
                return false;
            }
            ++pending.fingers;
            return true;
        }

        std::optional<GestureEvent> InvalidateFrame() {
            pending = {};
            return recognizer.InvalidateBaseline();
        }

        std::optional<GestureEvent> Parse(PCHAR report, ULONG size, int sensitivityPercent) {
            if (size != reportSize) {
                return InvalidateFrame();
            }
            const UCHAR id = static_cast<UCHAR>(report[0]);
            auto it = layouts.find(id);
            if (it == layouts.end()) {
                return {};
            }
            const Layout& layout = it->second;
            ULONG count = 0;
            ULONG scanValue = 0;
            if (!Value(report, kDigitizer, 0, kContactCount, count) || count > 16 ||
                (layout.hasScan && !Value(report, kDigitizer, 0, kScanTime, scanValue))) {
                return InvalidateFrame();
            }
            const ULONGLONG now = GetTickCount64();
            const auto scan = layout.hasScan ? std::optional<ULONG>{scanValue} : std::nullopt;
            std::optional<GestureEvent> interrupted;
            if (count > 0) {
                if (pending.expected != 0) {
                    interrupted = InvalidateFrame();
                }
                pending.expected = count;
                pending.reportId = id;
                pending.started = now;
                pending.scan = scan;
            } else if (pending.expected == 0) {
                return recognizer.Update(pending, now, sensitivityPercent);
            } else if (now - pending.started > 100 || scan != pending.scan ||
                       (!scan && id != pending.reportId)) {
                return InvalidateFrame();
            }

            // Hybrid frames carry the total count in the first report. Each
            // subsequent report has the same scan time and a count of zero.
            for (const auto& [link, slot] : layout.slots) {
                if (!ReadSlot(report, link, slot)) {
                    auto invalid = InvalidateFrame();
                    return invalid ? invalid : interrupted;
                }
                if (++pending.received == pending.expected) {
                    auto gesture = recognizer.Update(pending, now, sensitivityPercent);
                    pending = {};
                    return gesture ? gesture : interrupted;
                }
            }
            return interrupted;
        }
    };

    std::map<HANDLE, Device> devices_;
    std::vector<BYTE> rawInput_;
    HANDLE trackingDevice_ = nullptr;

    template <typename Callback>
    void Emit(HANDLE device, const std::optional<GestureEvent>& event,
              const Callback& callback) {
        if (!event || (trackingDevice_ && trackingDevice_ != device) ||
            (!trackingDevice_ && event->stage == GestureStage::Cancelled)) {
            return;
        }
        const bool first = !trackingDevice_;
        GestureEvent report = *event;
        report.device = device;
        trackingDevice_ = report.stage == GestureStage::Tracking ? device : nullptr;
        if (first) {
            callback(GestureEvent{
                report.gesture, GestureStage::Began,
                report.stage == GestureStage::Tracking ? report.progress : 0.0, device});
        }
        if (!first || report.stage != GestureStage::Tracking) {
            callback(report);
        }
    }

public:
    template <typename Callback>
    void Read(HRAWINPUT input, int sensitivityPercent, const Callback& callback) {
        constexpr UINT kPrefixSize =
            offsetof(RAWINPUT, data) + offsetof(RAWHID, bRawData);
        UINT size = 0;
        if (GetRawInputData(input, RID_INPUT, nullptr, &size, sizeof(RAWINPUTHEADER)) != 0 ||
            size < kPrefixSize || size > 65536) {
            return;
        }
        rawInput_.resize(size);
        if (GetRawInputData(input, RID_INPUT, rawInput_.data(), &size, sizeof(RAWINPUTHEADER)) !=
            size || size < kPrefixSize) {
            return;
        }

        RAWINPUT raw{};
        std::memcpy(&raw, rawInput_.data(), kPrefixSize);
        if (raw.header.dwType != RIM_TYPEHID || !raw.header.hDevice) {
            return;
        }
        const DWORD reportSize = raw.data.hid.dwSizeHid;
        const DWORD reportCount = raw.data.hid.dwCount;
        if (!reportSize || !reportCount || reportCount > (size - kPrefixSize) / reportSize) {
            return;
        }

        auto [it, inserted] = devices_.try_emplace(raw.header.hDevice);
        Device& device = it->second;
        if (inserted) {
            if (device.Initialize(raw.header.hDevice)) {
                Wh_Log(L"Precision Touchpad HID report ready");
            } else {
                Wh_Log(L"Could not read a Precision Touchpad HID descriptor");
            }
        }
        if (!device.reportSize) {
            return;
        }
        PCHAR report = reinterpret_cast<PCHAR>(rawInput_.data() + kPrefixSize);
        for (DWORD i = 0; i < reportCount; ++i, report += reportSize) {
            Emit(raw.header.hDevice, device.Parse(report, reportSize, sensitivityPercent),
                 callback);
        }
    }

    template <typename Callback>
    void CancelExpired(ULONGLONG now, const Callback& callback) {
        if (trackingDevice_) {
            auto it = devices_.find(trackingDevice_);
            if (it != devices_.end()) {
                Emit(it->first, it->second.recognizer.Expire(now), callback);
            }
        }
    }

    template <typename Callback>
    void Remove(HANDLE device, const Callback& callback) {
        auto it = devices_.find(device);
        if (it != devices_.end()) {
            auto cancelled = it->second.recognizer.InvalidateBaseline();
            devices_.erase(it);
            Emit(device, cancelled, callback);
        }
    }
};

// The gesture worker owns this snapshot and posts all moves in order.
class TaskbarSlide {
public:
    bool Capture(HMONITOR monitor, bool previewPinch = false) {
        Restore();
        MONITORINFO info{};
        info.cbSize = sizeof(info);
        if (!monitor || !GetMonitorInfoW(monitor, &info)) {
            return false;
        }

        CaptureSearch search{monitor, info.rcMonitor, previewPinch};
        EnumWindows(FindTaskbar, reinterpret_cast<LPARAM>(&search));
        if (!search.window) {
            Wh_Log(L"No visible or restorable taskbar was found on the foreground monitor");
            return false;
        }

        m_window = search.window;
        m_windowThread = search.thread;
        m_monitor = monitor;
        m_monitorRect = info.rcMonitor;
        m_original = search.original;
        m_anchor = search.anchor;
        m_hidden = search.hidden;
        m_last = {m_original.left, m_original.top};
        m_lastRequest = 0;
        m_attemptedMove = false;
        m_loggedDrift = false;
        m_raiseOnMove = previewPinch;
        m_previous = nullptr;
        m_wasTopmost = false;
        m_raised = false;
        m_restoreAutoHidden = false;

        if (previewPinch && !SamePoint(m_last, m_anchor)) {
            APPBARDATA appBar{};
            appBar.cbSize = sizeof(appBar);
            m_restoreAutoHidden =
                (SHAppBarMessage(ABM_GETSTATE, &appBar) & ABS_AUTOHIDE) != 0;
        }
        return true;
    }

    bool Move(double hiddenFraction) {
        if (!IsCaptured() || !std::isfinite(hiddenFraction) ||
            !IsSameWindow()) {
            return false;
        }

        hiddenFraction = std::clamp(hiddenFraction, 0.0, 1.0);
        POINT next{
            std::lround(m_anchor.x + (m_hidden.x - m_anchor.x) * hiddenFraction),
            std::lround(m_anchor.y + (m_hidden.y - m_anchor.y) * hiddenFraction),
        };
        const ULONGLONG now = GetTickCount64();
        const bool raising = m_raiseOnMove && !m_raised;
        if (!raising && SamePoint(next, m_last)) {
            // Explorer can re-dock a taskbar after a gesture frame, especially
            // when entering or leaving fullscreen. Check after the async move
            // has had a chance to run, including when the fraction is steady.
            if (m_attemptedMove && now - m_lastRequest < kVerifyDelayMs) {
                return true;
            }
            RECT actual{};
            if (!GetWindowRect(m_window, &actual)) {
                return false;
            }
            if (SamePoint(next, {actual.left, actual.top})) {
                return true;
            }
            if (!m_loggedDrift) {
                Wh_Log(L"Explorer repositioned the taskbar during the gesture");
                m_loggedDrift = true;
            }
        }

        if (raising) {
            // Read Z order just before posting the promotion. Calling with a
            // hidden fraction of 1 stages off-screen and raises atomically.
            m_previous = GetWindow(m_window, GW_HWNDPREV);
            m_wasTopmost = IsTopmost(m_window);
        }
        if (!QueuePosition(next, raising ? HWND_TOPMOST : nullptr, 0)) {
            return false;
        }
        m_raised |= raising;
        m_attemptedMove = true;
        m_last = next;
        m_lastRequest = now;
        return true;
    }

    void ReleasePreview() {
        m_raiseOnMove = false;
        if (m_raised && IsSameWindow()) {
            // Let Explorer choose the normal Z order on exit from fullscreen.
            // No position change here. The slide can finish after F11.
            if (QueueRestoreZOrder(m_last, SWP_NOMOVE)) {
                m_raised = false;
            } else {
                Wh_Log(L"Could not restore the taskbar Z order (%lu)", GetLastError());
            }
        }
    }

    void Restore(bool exitedFullscreen = false) {
        if (IsCaptured() && IsSameWindow() && (m_attemptedMove || m_raised)) {
            POINT position{m_original.left, m_original.top};
            if (exitedFullscreen && !m_restoreAutoHidden) {
                position = m_anchor;
            }
            UINT flags = 0;
            // Leave shell-driven geometry alone after a display or size change.
            if (!SameDisplayAndSize()) {
                flags |= SWP_NOMOVE;
            }
            bool restored = m_raised ? QueueRestoreZOrder(position, flags)
                                     : QueuePosition(position, nullptr, flags);
            if (!restored) {
                Wh_Log(L"Could not post the taskbar restore (%lu)", GetLastError());
            }
        }
        m_window = nullptr;
        m_windowThread = 0;
        m_raiseOnMove = false;
        m_raised = false;
    }

    bool IsCaptured() const {
        return m_window != nullptr;
    }

private:
    static constexpr ULONGLONG kVerifyDelayMs = 45;

    struct CaptureSearch {
        HMONITOR monitor;
        RECT monitorRect;
        bool previewPinch;
        HWND window = nullptr;
        DWORD thread = 0;
        RECT original{};
        POINT anchor{};
        POINT hidden{};
    };

    struct SlidePathSearch {
        HMONITOR ownMonitor;
        bool overlapsAnotherMonitor = false;
    };

    static BOOL CALLBACK FindTaskbar(HWND window, LPARAM context) {
        auto& search = *reinterpret_cast<CaptureSearch*>(context);
        WCHAR className[32];
        if (!GetClassNameW(window, className, ARRAYSIZE(className)) ||
            (lstrcmpW(className, L"Shell_TrayWnd") != 0 &&
             lstrcmpW(className, L"Shell_SecondaryTrayWnd") != 0)) {
            return TRUE;
        }

        DWORD process = 0;
        DWORD thread = GetWindowThreadProcessId(window, &process);
        if (!thread || process != GetCurrentProcessId() ||
            !IsWindowVisible(window) ||
            MonitorFromWindow(window, MONITOR_DEFAULTTONEAREST) != search.monitor) {
            return TRUE;
        }
        DWORD cloaked = 0;
        if (SUCCEEDED(DwmGetWindowAttribute(window, DWMWA_CLOAKED,
                                            &cloaked, sizeof(cloaked))) &&
            cloaked != 0) {
            return TRUE;
        }

        RECT rect{};
        if (!GetWindowRect(window, &rect)) {
            return TRUE;
        }
        RECT outside{};
        POINT anchor{};
        POINT hidden{};
        if (!GetSlidePath(rect, search.monitorRect, search.previewPinch,
                          anchor, hidden, outside)) {
            return TRUE;
        }

        SlidePathSearch path{search.monitor};
        if (!EnumDisplayMonitors(nullptr, &outside, CheckSlidePath,
                                 reinterpret_cast<LPARAM>(&path)) ||
            path.overlapsAnotherMonitor) {
            return TRUE;
        }

        search.window = window;
        search.thread = thread;
        search.original = rect;
        search.anchor = anchor;
        search.hidden = hidden;
        return FALSE;
    }

    static bool GetSlidePath(const RECT& bar, const RECT& monitor,
                             bool allowOffscreen, POINT& anchor, POINT& hidden,
                             RECT& outside) {
        LONG width = bar.right - bar.left;
        LONG height = bar.bottom - bar.top;
        if (width <= 0 || height <= 0) {
            return false;
        }

        bool horizontal = width >= height;
        LONG start = horizontal ? bar.top : bar.left;
        LONG end = horizontal ? bar.bottom : bar.right;
        LONG monitorStart = horizontal ? monitor.top : monitor.left;
        LONG monitorEnd = horizontal ? monitor.bottom : monitor.right;
        LONG longStart = horizontal ? bar.left : bar.top;
        LONG longEnd = horizontal ? bar.right : bar.bottom;
        if (longEnd <= (horizontal ? monitor.left : monitor.top) ||
            longStart >= (horizontal ? monitor.right : monitor.bottom)) {
            return false;
        }

        // A genuinely off-screen legacy/desktop tray can still be drawable.
        // A partly visible sliver is eligible only for a fullscreen exit.
        constexpr LONG kDockTolerance = 8;
        LONG thickness = end - start;
        LONG visible = std::min(end, monitorEnd) - std::max(start, monitorStart);
        bool docked = visible * 2 >= thickness;
        LONG nearStart = std::abs((docked ? start : end) - monitorStart);
        LONG nearEnd = std::abs((docked ? end : start) - monitorEnd);
        if ((!docked && !allowOffscreen) ||
            std::min(nearStart, nearEnd) > kDockTolerance) {
            return false;
        }

        bool startEdge = nearStart < nearEnd;
        LONG hiddenAxis = startEdge ? monitorStart - thickness : monitorEnd;
        LONG anchorAxis = docked ? start
                                 : startEdge ? monitorStart : monitorEnd - thickness;
        LONG outsideStart = std::min(hiddenAxis, start);
        LONG outsideEnd = std::max(hiddenAxis, start) + thickness;
        if (startEdge) {
            outsideEnd = monitorStart;
        } else {
            outsideStart = monitorEnd;
        }

        if (horizontal) {
            anchor = {bar.left, anchorAxis};
            hidden = {bar.left, hiddenAxis};
            outside = {longStart, outsideStart, longEnd, outsideEnd};
        } else {
            anchor = {anchorAxis, bar.top};
            hidden = {hiddenAxis, bar.top};
            outside = {outsideStart, longStart, outsideEnd, longEnd};
        }
        return true;
    }

    static BOOL CALLBACK CheckSlidePath(HMONITOR monitor, HDC, LPRECT, LPARAM context) {
        auto& path = *reinterpret_cast<SlidePathSearch*>(context);
        if (monitor != path.ownMonitor) {
            path.overlapsAnotherMonitor = true;
        }
        return TRUE;
    }

    static bool SamePoint(POINT first, POINT second) {
        return first.x == second.x && first.y == second.y;
    }

    static bool IsTopmost(HWND window) {
        return (GetWindowLongPtrW(window, GWL_EXSTYLE) & WS_EX_TOPMOST) != 0;
    }

    bool IsSameWindow() const {
        DWORD process = 0;
        return GetWindowThreadProcessId(m_window, &process) == m_windowThread &&
               process == GetCurrentProcessId();
    }

    bool SameDisplayAndSize() const {
        MONITORINFO info{};
        info.cbSize = sizeof(info);
        RECT rect{};
        return GetMonitorInfoW(m_monitor, &info) &&
               EqualRect(&info.rcMonitor, &m_monitorRect) &&
               GetWindowRect(m_window, &rect) &&
               rect.right - rect.left == m_original.right - m_original.left &&
               rect.bottom - rect.top == m_original.bottom - m_original.top;
    }

    bool QueueRestoreZOrder(POINT point, UINT flags) const {
        if (m_previous && IsWindow(m_previous) &&
            IsTopmost(m_previous) == m_wasTopmost &&
            QueuePosition(point, m_previous, flags)) {
            return true;
        }
        return QueuePosition(point, m_wasTopmost ? HWND_TOPMOST : HWND_NOTOPMOST, flags);
    }

    bool QueuePosition(POINT point, HWND insertAfter, UINT flags) const {
        if (!insertAfter) {
            flags |= SWP_NOZORDER;
        }
        return SetWindowPos(m_window, insertAfter, point.x, point.y, 0, 0,
                            flags | SWP_NOSIZE | SWP_NOACTIVATE |
                                SWP_NOOWNERZORDER | SWP_ASYNCWINDOWPOS |
                                SWP_NOSENDCHANGING);
    }

    HWND m_window = nullptr;
    DWORD m_windowThread = 0;
    HMONITOR m_monitor = nullptr;
    RECT m_monitorRect{};
    RECT m_original{};
    HWND m_previous = nullptr;
    POINT m_anchor{};
    POINT m_hidden{};
    POINT m_last{};
    ULONGLONG m_lastRequest = 0;
    bool m_attemptedMove = false;
    bool m_loggedDrift = false;
    bool m_raiseOnMove = false;
    bool m_wasTopmost = false;
    bool m_raised = false;
    bool m_restoreAutoHidden = false;
};


constexpr UINT_PTR kTransitionTimer = 1;
constexpr UINT kFrameIntervalMs = 15;
constexpr ULONGLONG kFullscreenTimeoutMs = 1600;
constexpr wchar_t kReceiverClass[] = L"Windhawk.FourFingerFullscreen.Input";

std::atomic<int> g_slideDuration{420};
std::atomic<int> g_gestureThreshold{18};
HANDLE g_stopEvent;
HANDLE g_workerThread;

struct Foreground {
    HWND window;
    HMONITOR monitor;
    bool fullscreen;
};

bool CoversMonitor(const RECT& rect, const RECT& monitor) {
    constexpr int tolerance = 1;
    return rect.left <= monitor.left + tolerance &&
           rect.top <= monitor.top + tolerance &&
           rect.right >= monitor.right - tolerance &&
           rect.bottom >= monitor.bottom - tolerance;
}

bool IsFullscreen(HWND window, const RECT& bounds, const RECT& monitor,
                  LONG_PTR style) {
    if (!CoversMonitor(bounds, monitor)) {
        return false;
    }
    const bool hasFrame = (style & WS_CAPTION) == WS_CAPTION ||
                          (style & WS_THICKFRAME) != 0;
    if (!hasFrame) {
        return true;
    }

    // With auto-hide enabled, a normal maximized window can reach every
    // monitor edge. A framed fullscreen window must cover it with its client.
    RECT client{};
    if (IsZoomed(window) || !GetClientRect(window, &client)) {
        return false;
    }
    POINT topLeft{client.left, client.top};
    POINT bottomRight{client.right, client.bottom};
    if (!ClientToScreen(window, &topLeft) ||
        !ClientToScreen(window, &bottomRight)) {
        return false;
    }
    return CoversMonitor(
        RECT{topLeft.x, topLeft.y, bottomRight.x, bottomRight.y}, monitor);
}

std::optional<Foreground> ReadForeground() {
    HWND window = GetForegroundWindow();
    if (!window || window == GetShellWindow() || window == GetDesktopWindow() ||
        !IsWindowVisible(window) || IsIconic(window)) {
        return std::nullopt;
    }

    wchar_t className[32]{};
    if (!GetClassNameW(window, className, ARRAYSIZE(className)) ||
        wcscmp(className, L"Shell_TrayWnd") == 0 ||
        wcscmp(className, L"Shell_SecondaryTrayWnd") == 0 ||
        wcscmp(className, L"Progman") == 0 ||
        wcscmp(className, L"WorkerW") == 0) {
        return std::nullopt;
    }

    DWORD cloaked = 0;
    if (SUCCEEDED(DwmGetWindowAttribute(window, DWMWA_CLOAKED, &cloaked,
                                       sizeof(cloaked))) &&
        cloaked != 0) {
        return std::nullopt;
    }

    LONG_PTR style = GetWindowLongPtrW(window, GWL_STYLE);
    if ((style & WS_CHILD) || (GetWindowLongPtrW(window, GWL_EXSTYLE) &
                              WS_EX_NOACTIVATE)) {
        return std::nullopt;
    }

    HMONITOR monitor = MonitorFromWindow(window, MONITOR_DEFAULTTONULL);
    MONITORINFO info{};
    info.cbSize = sizeof(info);
    RECT bounds{};
    if (!monitor || !GetMonitorInfoW(monitor, &info) ||
        (FAILED(DwmGetWindowAttribute(window, DWMWA_EXTENDED_FRAME_BOUNDS,
                                      &bounds, sizeof(bounds))) &&
         !GetWindowRect(window, &bounds))) {
        return std::nullopt;
    }

    return Foreground{
        window, monitor, IsFullscreen(window, bounds, info.rcMonitor, style)};
}

bool F11Available() {
    for (int key : {VK_SHIFT, VK_CONTROL, VK_MENU, VK_LWIN, VK_RWIN, VK_F11}) {
        if (GetAsyncKeyState(key) & 0x8000) {
            return false;
        }
    }
    return true;
}

bool PressF11() {
    INPUT keys[2]{};
    keys[0].type = keys[1].type = INPUT_KEYBOARD;
    keys[0].ki.wVk = keys[1].ki.wVk = VK_F11;
    keys[1].ki.dwFlags = KEYEVENTF_KEYUP;
    UINT sent = SendInput(ARRAYSIZE(keys), keys, sizeof(INPUT));
    if (sent == 1) {
        SendInput(1, &keys[1], sizeof(INPUT));
    }
    return sent == ARRAYSIZE(keys);
}

class FullscreenTransition {
public:
    void OnGesture(HWND receiver, const GestureEvent& event) {
        if (event.stage == GestureStage::Began) {
            BeginTracking(receiver, event);
            return;
        }
        if (phase_ != Phase::Tracking || event.device != device_ ||
            event.gesture != gesture_) {
            return;
        }

        switch (event.stage) {
            case GestureStage::Tracking:
                wantedFraction_ = FractionForProgress(event.progress);
                break;
            case GestureStage::Triggered:
                if (slide_.IsCaptured()) {
                    StartAnimation(Phase::CommitSlide, EndFraction());
                } else {
                    SendToggle(receiver);
                }
                break;
            case GestureStage::Cancelled:
                if (slide_.IsCaptured()) {
                    StartAnimation(Phase::ReturnSlide, StartFraction());
                } else {
                    Finish(receiver);
                }
                break;
            case GestureStage::Began:
                break;
        }
    }

    void Tick(HWND receiver) {
        if (phase_ == Phase::Idle) {
            return;
        }
        auto foreground = ReadForeground();
        if (!MatchesTarget(foreground)) {
            Finish(receiver);
            return;
        }
        if (phase_ != Phase::WaitForToggle &&
            foreground->fullscreen != (toggleConfirmed_ ? Entering() : !Entering())) {
            Finish(receiver);
            return;
        }

        const ULONGLONG now = GetTickCount64();
        const ULONGLONG elapsed = now - phaseStart_;
        switch (phase_) {
            case Phase::Tracking: {
                // Follow contact changes on the display timer and smooth small
                // jumps between HID reports without waiting out a full slide.
                const double advance =
                    std::min(1.0, static_cast<double>(now - lastTick_) / 28.0);
                ApplyFraction(fraction_ + (wantedFraction_ - fraction_) * advance);
                lastTick_ = now;
                break;
            }
            case Phase::CommitSlide:
            case Phase::ReturnSlide: {
                const double t = animationMs_ == 0 ? 1.0 : std::min(
                    1.0, static_cast<double>(elapsed) / animationMs_);
                const double eased = t * t * (3.0 - 2.0 * t);
                ApplyFraction(animationFrom_ +
                              (wantedFraction_ - animationFrom_) * eased);
                if (t == 1.0 || !slide_.IsCaptured()) {
                    if (phase_ == Phase::CommitSlide) {
                        SendToggle(receiver);
                    } else {
                        Finish(receiver);
                    }
                }
                break;
            }
            case Phase::WaitForToggle:
                if (foreground->fullscreen == Entering()) {
                    if (!Entering() && !slide_.IsCaptured()) {
                        toggleConfirmed_ = true;
                        phase_ = Phase::WaitForTaskbar;
                        phaseStart_ = now;
                    } else if (elapsed >= 80) {
                        toggleConfirmed_ = true;
                        Finish(receiver);
                    }
                } else if (elapsed >= kFullscreenTimeoutMs) {
                    Wh_Log(L"The foreground window did not change fullscreen state");
                    Finish(receiver);
                } else {
                    ApplyFraction(EndFraction());
                }
                break;
            case Phase::WaitForTaskbar:
                if (elapsed >= 30) {
                    slide_.Capture(target_.monitor);
                    if (slide_.IsCaptured()) {
                        ApplyFraction(1.0);
                        StartAnimation(Phase::ReturnSlide, 0.0);
                    } else {
                        Finish(receiver);
                    }
                }
                break;
            case Phase::Idle:
                break;
        }
    }

    void Finish(HWND receiver) {
        if (phase_ == Phase::Idle) {
            return;
        }
        KillTimer(receiver, kTransitionTimer);
        slide_.Restore(toggleConfirmed_ && !Entering());
        phase_ = Phase::Idle;
    }

private:
    enum class Phase {
        Idle,
        Tracking,
        CommitSlide,
        ReturnSlide,
        WaitForToggle,
        WaitForTaskbar,
    };

    void BeginTracking(HWND receiver, const GestureEvent& event) {
        if (phase_ != Phase::Idle) {
            return;
        }
        auto foreground = ReadForeground();
        const bool entering = event.gesture == Gesture::Spread;
        if (!foreground || foreground->fullscreen == entering ||
            !F11Available()) {
            Wh_Log(L"Ignored gesture in the current foreground or keyboard state");
            return;
        }
        if (!SetTimer(receiver, kTransitionTimer, kFrameIntervalMs, nullptr)) {
            Wh_Log(L"Failed to start the transition timer");
            return;
        }

        target_ = *foreground;
        gesture_ = event.gesture;
        device_ = event.device;
        toggleConfirmed_ = false;
        duration_ = g_slideDuration.load();
        phase_ = Phase::Tracking;
        lastTick_ = GetTickCount64();
        fraction_ = StartFraction();
        wantedFraction_ = FractionForProgress(event.progress);
        slide_.Capture(target_.monitor, !entering);
        if (!entering) {
            ApplyFraction(fraction_);
        }
    }

    bool Entering() const {
        return gesture_ == Gesture::Spread;
    }

    double StartFraction() const {
        return Entering() ? 0.0 : 1.0;
    }

    double EndFraction() const {
        return Entering() ? 1.0 : 0.0;
    }

    double FractionForProgress(double progress) const {
        return Entering() ? progress : 1.0 - progress;
    }

    bool MatchesTarget(const std::optional<Foreground>& foreground) const {
        return foreground && foreground->window == target_.window &&
               foreground->monitor == target_.monitor;
    }

    void ApplyFraction(double fraction) {
        fraction_ = std::clamp(fraction, 0.0, 1.0);
        if (slide_.IsCaptured() && !slide_.Move(fraction_)) {
            slide_.Restore();
        }
    }

    void StartAnimation(Phase phase, double to) {
        phase_ = phase;
        phaseStart_ = GetTickCount64();
        animationFrom_ = fraction_;
        wantedFraction_ = to;
        const double distance = std::abs(fraction_ - to);
        animationMs_ = distance < 0.005 ? 0 :
            std::max<ULONGLONG>(35, std::llround(distance * duration_));
    }

    void SendToggle(HWND receiver) {
        auto foreground = ReadForeground();
        if (!MatchesTarget(foreground) ||
            foreground->fullscreen == Entering() ||
            !F11Available() || GetForegroundWindow() != target_.window) {
            Finish(receiver);
            return;
        }
        if (!Entering()) {
            slide_.ReleasePreview();
        }
        if (!PressF11()) {
            Wh_Log(L"Could not send F11 to the foreground application");
            Finish(receiver);
            return;
        }
        Wh_Log(L"Sent F11 after the four-finger gesture");
        phase_ = Phase::WaitForToggle;
        phaseStart_ = GetTickCount64();
    }

    TaskbarSlide slide_;
    Foreground target_{};
    HANDLE device_ = nullptr;
    Gesture gesture_ = Gesture::Spread;
    Phase phase_ = Phase::Idle;
    bool toggleConfirmed_ = false;
    ULONGLONG phaseStart_ = 0;
    ULONGLONG lastTick_ = 0;
    ULONGLONG duration_ = 420;
    ULONGLONG animationMs_ = 0;
    double fraction_ = 0.0;
    double wantedFraction_ = 0.0;
    double animationFrom_ = 0.0;
};

struct InputContext {
    TouchpadInput touchpad;
    FullscreenTransition transition;
};

LRESULT CALLBACK InputWindowProc(HWND window, UINT message, WPARAM wParam,
                                 LPARAM lParam) {
    if (message == WM_NCCREATE) {
        auto* creation = reinterpret_cast<const CREATESTRUCTW*>(lParam);
        SetWindowLongPtrW(window, GWLP_USERDATA,
                          reinterpret_cast<LONG_PTR>(creation->lpCreateParams));
        return TRUE;
    }
    auto* state = reinterpret_cast<InputContext*>(
        GetWindowLongPtrW(window, GWLP_USERDATA));
    if (state) {
        const auto onGesture = [&](const GestureEvent& event) {
            state->transition.OnGesture(window, event);
        };
        try {
            switch (message) {
                case WM_INPUT:
                    state->touchpad.Read(
                        reinterpret_cast<HRAWINPUT>(lParam),
                        g_gestureThreshold.load(), onGesture);
                    // DefWindowProc also handles foreground raw input cleanup.
                    break;
                case WM_INPUT_DEVICE_CHANGE:
                    state->touchpad.Remove(reinterpret_cast<HANDLE>(lParam),
                                           onGesture);
                    return 0;
                case WM_TIMER:
                    if (wParam == kTransitionTimer) {
                        state->touchpad.CancelExpired(GetTickCount64(), onGesture);
                        state->transition.Tick(window);
                        return 0;
                    }
                    break;
            }
        } catch (...) {
            state->transition.Finish(window);
            Wh_Log(L"Failed to process a touchpad or transition message");
        }
    }
    return DefWindowProcW(window, message, wParam, lParam);
}

// A second registration of this HID collection in the same process replaces
// the current target. Leave existing Explorer/component registrations alone.
bool QueryTouchpadRegistration(HWND* target, bool* registered) {
    *target = nullptr;
    *registered = false;
    UINT count = 0;
    if (GetRegisteredRawInputDevices(nullptr, &count, sizeof(RAWINPUTDEVICE)) ==
        UINT(-1)) {
        return false;
    }
    if (count == 0) {
        return true;
    }
    std::vector<RAWINPUTDEVICE> devices(count);
    UINT copied = GetRegisteredRawInputDevices(devices.data(), &count,
                                               sizeof(RAWINPUTDEVICE));
    if (copied == UINT(-1) || copied > devices.size()) {
        return false;
    }
    for (UINT i = 0; i < copied; ++i) {
        if (devices[i].usUsagePage == 0x0D && devices[i].usUsage == 0x05) {
            *target = devices[i].hwndTarget;
            *registered = true;
            break;
        }
    }
    return true;
}

bool RegisterTouchpad(HWND receiver) {
    HWND target;
    bool registered;
    if (!QueryTouchpadRegistration(&target, &registered) || registered) {
        Wh_Log(L"Could not acquire the precision touchpad Raw Input registration");
        return false;
    }
    RAWINPUTDEVICE device{0x0D, 0x05, RIDEV_INPUTSINK | RIDEV_DEVNOTIFY, receiver};
    if (!RegisterRawInputDevices(&device, 1, sizeof(device))) {
        Wh_Log(L"RegisterRawInputDevices failed (%lu)", GetLastError());
        return false;
    }
    return true;
}

void UnregisterTouchpad(HWND receiver) {
    HWND target;
    bool registered;
    if (QueryTouchpadRegistration(&target, &registered) && registered &&
        target == receiver) {
        RAWINPUTDEVICE device{0x0D, 0x05, RIDEV_REMOVE, nullptr};
        RegisterRawInputDevices(&device, 1, sizeof(device));
    }
}

bool WaitForDesktopExplorer(HANDLE stop) {
    const ULONGLONG deadline = GetTickCount64() + 10000;
    do {
        HWND taskbar = FindWindowW(L"Shell_TrayWnd", nullptr);
        DWORD processId = 0;
        if (taskbar && GetWindowThreadProcessId(taskbar, &processId)) {
            return processId == GetCurrentProcessId();
        }
    } while (GetTickCount64() < deadline &&
             WaitForSingleObject(stop, 200) == WAIT_TIMEOUT);
    return false;
}

void RunInputLoop(HANDLE stop) {
    for (;;) {
        DWORD wait = MsgWaitForMultipleObjectsEx(
            1, &stop, INFINITE, QS_ALLINPUT, MWMO_INPUTAVAILABLE);
        if (wait != WAIT_OBJECT_0 + 1) {
            return;
        }
        MSG msg;
        while (WaitForSingleObject(stop, 0) == WAIT_TIMEOUT &&
               PeekMessageW(&msg, nullptr, 0, 0, PM_REMOVE)) {
            if (msg.message == WM_QUIT) {
                return;
            }
            DispatchMessageW(&msg);
        }
    }
}

DWORD WINAPI InputThread(void* parameter) {
    HANDLE stop = static_cast<HANDLE>(parameter);
    if (!WaitForDesktopExplorer(stop) ||
        WaitForSingleObject(stop, 0) != WAIT_TIMEOUT) {
        return 0;
    }

    SetThreadDpiAwarenessContext(DPI_AWARENESS_CONTEXT_PER_MONITOR_AWARE_V2);
    HINSTANCE instance = nullptr;
    if (!GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS |
                                GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
                            reinterpret_cast<LPCWSTR>(&InputWindowProc),
                            &instance)) {
        return 0;
    }

    InputContext state;
    WNDCLASSW windowClass{};
    windowClass.hInstance = instance;
    windowClass.lpfnWndProc = InputWindowProc;
    windowClass.lpszClassName = kReceiverClass;
    if (!RegisterClassW(&windowClass)) {
        Wh_Log(L"Could not register the hidden touchpad window class");
        return 0;
    }
    HWND receiver = CreateWindowExW(
        0, kReceiverClass, L"", 0, 0, 0, 0, 0, HWND_MESSAGE, nullptr, instance,
        &state);
    if (receiver) {
        try {
            if (RegisterTouchpad(receiver)) {
                Wh_Log(L"Listening for precision touchpad input");
                RunInputLoop(stop);
                state.transition.Finish(receiver);
                UnregisterTouchpad(receiver);
            }
        } catch (...) {
            state.transition.Finish(receiver);
            Wh_Log(L"The touchpad input thread could not finish normally");
        }
        DestroyWindow(receiver);
    } else {
        Wh_Log(L"Could not create the hidden touchpad window");
    }
    UnregisterClassW(kReceiverClass, instance);
    return 0;
}

void LoadSettings() {
    const int duration = Wh_GetIntSetting(L"slideDuration");
    const int threshold = Wh_GetIntSetting(L"gestureThreshold");
    g_slideDuration = duration == 0 ? 420 : std::clamp(duration, 120, 1500);
    g_gestureThreshold = threshold == 0 ? 18 : std::clamp(threshold, 10, 45);
}

}  // namespace

BOOL Wh_ModInit() {
    LoadSettings();
    g_stopEvent = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    return g_stopEvent != nullptr;
}

void Wh_ModAfterInit() {
    g_workerThread = CreateThread(nullptr, 0, InputThread, g_stopEvent, 0, nullptr);
    if (!g_workerThread) {
        Wh_Log(L"Could not start the touchpad input thread (%lu)", GetLastError());
    }
}

void Wh_ModSettingsChanged() {
    LoadSettings();
}

void Wh_ModUninit() {
    SetEvent(g_stopEvent);
    if (g_workerThread) {
        WaitForSingleObject(g_workerThread, INFINITE);
        CloseHandle(g_workerThread);
        g_workerThread = nullptr;
    }
    CloseHandle(g_stopEvent);
    g_stopEvent = nullptr;
}

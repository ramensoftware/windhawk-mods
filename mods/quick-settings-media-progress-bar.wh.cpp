// ==WindhawkMod==
// @id              quick-settings-media-progress-bar
// @name            Quick Settings Media Progress Bar
// @description     Adds a modern, interactive Fluent seek bar and live timestamps to the Windows 11 Quick Settings media player card.
// @version         1.3.0
// @author          Peter2oo1
// @github          https://github.com/Peter2oo1
// @include         ShellHost.exe
// @include         ShellExperienceHost.exe
// @architecture    x86-64
// @compilerOptions -DWIN32_LEAN_AND_MEAN -lole32 -loleaut32 -lruntimeobject -lshell32 -luuid
// @license         GPL-3.0-only
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Quick Settings Media Progress Bar for Windows 11

Adds a modern, interactive seek bar and live playback timestamps directly to the default Windows 11 Quick Settings (`Win + A`) media player widget.

| Before | After |
| :---: | :---: |
| ![Media card without the mod](https://i.imgur.com/SMFHAhP.png) | ![Media card with the progress bar](https://i.imgur.com/JyDBwUf.png) |

## Features
- **Interactive Seeking & Scrubbing:** Click anywhere on the progress bar or drag the thumb to seek within the playing track.
- **Mouse Wheel Scrubbing:** Hover anywhere over the progress bar and scroll the mouse wheel to skip 5 seconds, or 30 seconds while holding Shift. Both steps are configurable.
- **Accurate Timestamps:** Displays current playback time and total track duration. Click the right timestamp to switch between total duration and remaining time.
- **Excluded Apps:** Hide the progress bar for the media apps you choose.
- **Smooth Playback Sync:** Automatically syncs with Windows System Media Transport Controls (SMTC) in real time across Spotify, Microsoft Edge, Google Chrome, Apple Music, VLC, Windows Media Player, and more.
- **Accidental Click Protection:** Interacting with the progress bar or timestamps will not trigger the underlying card button that opens the media application.
- **Native Fluent Styling:** Seamlessly matches Windows 11 Fluent design, with optional system accent color tracking and zero clipping of the media card.
- **Multi-Session Support:** Seamlessly switches timeline and position when switching between active media apps using the Quick Settings arrows.
- **Zero XAML Diagnostics Conflicts:** Uses direct COM-interface symbol hooks in `ControlCenter.dll`, completely avoiding XAML Diagnostics. Fully compatible with Windows 11 Taskbar Styler, Notification Center Styler, and File Explorer Styler.
- **Auto-Restoring:** Cleanly restores the native media player card when the mod is disabled or unloaded.

## Compatibility
- Tested on Windows 11 26H2. Versions before 24H2 host Quick Settings in a different process (`ShellExperienceHost.exe`), where the mod is not tested.
- [Refined Quick Settings, Sound & Separate Tray Icons](https://windhawk.net/mods/refined-quick-settings-and-sound) hides the media card by default since version 1.0.0. Turn off its **Hide the media widget** setting to use both mods together.

## Credits
- ControlCenter discovery logic adapted with appreciation from [Refined Quick Settings and Sound](https://windhawk.net/mods/refined-quick-settings-and-sound) by [HeyOkay](https://github.com/HeyOkay).
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- position: aboveButtons
  $name: Progress Bar Position
  $description: Where to place the progress bar relative to the playback control buttons.
  $options:
    - aboveButtons: Above playback buttons (Recommended, full width, centered)
    - belowButtons: Below playback buttons (Compact bottom position)
- verticalOffsetAbove: 33
  $name: Vertical Offset - Above Buttons (DIPs)
  $description: Distance of the seek bar above the bottom of the card when positioned Above Buttons. Default is 33.
- verticalOffsetBelow: -12
  $name: Vertical Offset - Below Buttons (DIPs)
  $description: Distance of the seek bar above the bottom of the card when positioned Below Buttons. Default is -12.
- showTimestamps: true
  $name: Show Timestamps
  $description: Show current time and total duration next to the progress bar.
- remainingTime: false
  $name: Show Remaining Time
  $description: Display remaining time (e.g. -2:45) instead of total duration on the right side. You can also click the time itself to switch.
- accentColorTrack: true
  $name: Use System Accent Color
  $description: Color the played portion of the progress bar with your Windows accent color.
- seekStepSeconds: 5
  $name: Mouse Wheel Seek Step (seconds)
  $description: Number of seconds to jump per mouse wheel scroll notch.
- seekStepLargeSeconds: 30
  $name: Shift + Mouse Wheel Seek Step (seconds)
  $description: Number of seconds to jump per scroll notch while holding Shift.
- excludedApps: [""]
  $name: Excluded Apps
  $description: Media apps to hide the progress bar for, one per row. Part of the app's name is enough, e.g. Spotify.
*/
// ==/WindhawkModSettings==

#include <windows.h>
#ifdef GetCurrentTime
#undef GetCurrentTime
#endif

#include <shlobj.h>

#include <windhawk_api.h>
#include <windhawk_utils.h>
#include <algorithm>
#include <atomic>
#include <chrono>
#include <cmath>
#include <mutex>
#include <string>
#include <string_view>
#include <unordered_map>
#include <vector>

#include <winrt/Windows.Foundation.h>
#include <winrt/Windows.Foundation.Collections.h>
#include <winrt/Windows.Media.Control.h>
#include <winrt/Windows.System.h>
#include <winrt/Windows.UI.h>
#include <winrt/Windows.UI.Input.h>
#include <winrt/Windows.UI.ViewManagement.h>
#include <winrt/Windows.UI.Xaml.h>
#include <winrt/Windows.UI.Xaml.Controls.h>
#include <winrt/Windows.UI.Xaml.Controls.Primitives.h>
#include <winrt/Windows.UI.Xaml.Input.h>
#include <winrt/Windows.UI.Xaml.Documents.h>
#include <winrt/Windows.UI.Xaml.Media.h>

namespace wux = winrt::Windows::UI::Xaml;
namespace wmc = winrt::Windows::Media::Control;

// Forward declarations
void SetupProgressBarUI(wux::FrameworkElement const& mtc);
void RestoreUI();
void InitSessionManager();
void RefreshCurrentMediaSession();
void UpdateProgressFromMedia();
void StartTimer();
void SeekTo(double positionSeconds);
wux::FrameworkElement FindChildByName(wux::DependencyObject const& parent, std::wstring_view name);

enum class ProgressBarPosition {
    BelowButtons,
    AboveButtons,
};

struct Settings {
    ProgressBarPosition progressBarPosition{ProgressBarPosition::AboveButtons};
    int verticalOffsetAbove{33};
    int verticalOffsetBelow{-12};
    bool showTimestamps{true};
    bool remainingTime{false};         // What is shown now.
    bool remainingTimeSetting{false};  // What the Windhawk setting says.
    bool accentColorTrack{true};
    int seekStepSeconds{5};
    int seekStepLargeSeconds{30};
    std::vector<std::wstring> excludedApps;
} g_settings;

void LoadSettings() {
    auto position = WindhawkUtils::StringSetting::make(L"position");
    g_settings.progressBarPosition = wcscmp(position.get(), L"belowButtons") == 0
                                         ? ProgressBarPosition::BelowButtons
                                         : ProgressBarPosition::AboveButtons;

    g_settings.verticalOffsetAbove = Wh_GetIntSetting(L"verticalOffsetAbove");
    g_settings.verticalOffsetBelow = Wh_GetIntSetting(L"verticalOffsetBelow");
    g_settings.showTimestamps = Wh_GetIntSetting(L"showTimestamps") != 0;
    g_settings.remainingTimeSetting = Wh_GetIntSetting(L"remainingTime") != 0;
    g_settings.remainingTime = g_settings.remainingTimeSetting;
    // A choice made by clicking the time holds until the setting itself is changed.
    int clickedOverSetting = Wh_GetIntValue(L"clickedOverSetting", -1);
    if (clickedOverSetting == (int)g_settings.remainingTimeSetting) {
        g_settings.remainingTime = !g_settings.remainingTimeSetting;
    } else if (clickedOverSetting != -1) {
        Wh_DeleteValue(L"clickedOverSetting");
    }
    g_settings.accentColorTrack = Wh_GetIntSetting(L"accentColorTrack") != 0;
    g_settings.seekStepSeconds = Wh_GetIntSetting(L"seekStepSeconds");
    if (g_settings.seekStepSeconds <= 0) g_settings.seekStepSeconds = 5;
    g_settings.seekStepLargeSeconds = Wh_GetIntSetting(L"seekStepLargeSeconds");
    if (g_settings.seekStepLargeSeconds <= 0) g_settings.seekStepLargeSeconds = 30;

    g_settings.excludedApps.clear();
    for (int i = 0;; i++) {
        auto item = WindhawkUtils::StringSetting::make(L"excludedApps[%d]", i);
        std::wstring name = item.get();
        if (name.empty()) break;
        // Apps are matched by name, which has no extension.
        if (name.size() > 4 && _wcsicmp(name.c_str() + name.size() - 4, L".exe") == 0) {
            name.resize(name.size() - 4);
        }
        g_settings.excludedApps.push_back(std::move(name));
    }
}

// Media Session and UI State
std::atomic<bool> g_unloading{false};
[[clang::no_destroy]] wmc::GlobalSystemMediaTransportControlsSessionManager g_sessionManager{nullptr};
[[clang::no_destroy]] wmc::GlobalSystemMediaTransportControlsSession g_currentSession{nullptr};
winrt::event_token g_timelineToken{};
winrt::event_token g_playbackToken{};
winrt::event_token g_sessionToken{};

[[clang::no_destroy]] wux::DispatcherTimer g_updateTimer{nullptr};
bool g_isUserScrubbing = false;
bool g_isInternalValueUpdate = false;

// One reading of the session's timeline, in seconds.
struct PlaybackSample {
    double position = 0.0;
    double duration = 0.0;
    double age = 0.0;       // Time since the player published it, 0 if unknown.
    int64_t timestamp = 0;  // LastUpdatedTime, 0 if the player never sets it.
    double rate = 1.0;
    bool playing = false;
};

// Tracks the playhead between timeline updates.
//
// Players publish their position rarely (browsers often only on play, pause and
// seek), and not always correctly: after a seek some still publish the old
// position once, and Firefox-based browsers can briefly publish an empty
// timeline. So the clock runs on its own, and only a new and plausible sample
// moves it.
struct PlaybackClock {
    static constexpr double kTolerance = 2.0;
    static constexpr double kSeekSettleTime = 3.0;
    static constexpr double kEmptyTimelineGrace = 3.0;

    double duration = 0.0;
    double rate = 1.0;
    bool playing = false;

    double base = 0.0;  // Position at baseTime.
    double baseTime = 0.0;
    bool hasSample = false;
    int64_t lastTimestamp = 0;
    double lastPosition = 0.0;
    double lastValidTime = 0.0;

    bool seekPending = false;
    double seekTime = 0.0;
    double preSeekPosition = 0.0;
    bool seekArrived = false;  // The player has reported the target at least once.
    bool hasHeld = false;      // A sample is waiting for the seek to settle.
    double heldPosition = 0.0;

    double Position(double now) const {
        double position = base;
        if (playing) position += (now - baseTime) * rate;
        return std::clamp(position, 0.0, duration);
    }

    void Seek(double target, double now) {
        // In a burst of wheel steps, keep tracking where the player was before the first one.
        if (!seekPending || seekArrived) {
            preSeekPosition = Position(now);
        } else if (playing) {
            preSeekPosition += (now - seekTime) * rate;
        }
        seekPending = true;
        seekArrived = false;
        hasHeld = false;
        seekTime = now;
        base = std::clamp(target, 0.0, duration);
        baseTime = now;
    }

    // The player refused the seek: take whatever it reports next.
    void CancelSeek() {
        seekPending = false;
        hasHeld = false;
        hasSample = false;
    }

    void Update(PlaybackSample const& sample, double now) {
        // Settle the time that passed under the previous state before changing it.
        if (hasHeld && playing) heldPosition += (now - baseTime) * rate;
        base = Position(now);
        baseTime = now;
        playing = sample.playing;
        rate = sample.rate;

        if (sample.duration <= 0.0) {
            // Often just a gap while seeking or switching videos.
            if (hasSample && now - lastValidTime < kEmptyTimelineGrace) return;
            *this = {};
            playing = sample.playing;
            return;
        }
        lastValidTime = now;

        bool newTrack = !hasSample || std::abs(sample.duration - duration) > 1.0;
        bool newSample = sample.timestamp != 0 ? sample.timestamp != lastTimestamp
                                               : sample.position != lastPosition;
        duration = sample.duration;
        lastTimestamp = sample.timestamp;
        lastPosition = sample.position;
        hasSample = true;

        // Once a seek has settled, take the last position reported meanwhile.
        if (seekPending && now - seekTime >= kSeekSettleTime) {
            seekPending = false;
            if (hasHeld) base = std::clamp(heldPosition, 0.0, duration);
            hasHeld = false;
        }

        if (!newTrack && !newSample) return;

        double reported = sample.position;
        if (playing && sample.age > 0.0) {
            double aged = sample.position + sample.age * rate;
            // An age that leads past the end includes time spent paused. Clamping it
            // would park the bar at the end until the next update.
            if (aged <= duration + 1.0) reported = aged;
        }

        // While a seek settles, the bar stays on its target. Some players (Spotify)
        // report every step of a wheel burst late, or go back and forth, which would
        // make the thumb jump around.
        if (!newTrack && seekPending) {
            double withoutSeek = preSeekPosition + (playing ? (now - seekTime) * rate : 0.0);
            bool arrived = std::abs(reported - base) <= kTolerance;
            bool stale = std::abs(reported - withoutSeek) <= kTolerance;
            bool zeroed = sample.position < 0.5;
            if (arrived) seekArrived = true;
            // Before the target was reported, an old or empty position means nothing.
            hasHeld = seekArrived || (!stale && !zeroed);
            heldPosition = reported;
            Wh_Log(L"Timeline while seeking: reported %.2f, bar %.2f", reported, base);
            return;
        }

        hasHeld = false;
        seekPending = false;
        base = std::clamp(reported, 0.0, duration);
    }
};

PlaybackClock g_clock;

// Adds up wheel movement into whole notches. High-resolution wheels and touchpads
// report one notch as several small deltas.
struct WheelAccumulator {
    static constexpr double kMaxGap = 1.0;  // Older leftovers are dropped.

    int pending = 0;
    double lastTime = 0.0;

    // Returns the number of full notches reached, negative when scrolling down.
    int Add(int delta, double now) {
        if (now - lastTime > kMaxGap || (pending > 0) != (delta > 0)) pending = 0;
        lastTime = now;
        pending += delta;
        int notches = pending / WHEEL_DELTA;
        pending %= WHEEL_DELTA;
        return notches;
    }
};

WheelAccumulator g_wheel;
winrt::hstring g_sessionAppId;
bool g_sessionExcluded = false;

// The app's name as shown in the Start menu. Empty if it isn't listed there.
std::wstring GetAppDisplayName(winrt::hstring const& appId) {
    std::wstring name;
    winrt::com_ptr<IShellItem> item;
    if (SUCCEEDED(SHCreateItemInKnownFolder(FOLDERID_AppsFolder, KF_FLAG_DONT_VERIFY,
                                            appId.c_str(), IID_PPV_ARGS(item.put())))) {
        PWSTR buffer = nullptr;
        if (SUCCEEDED(item->GetDisplayName(SIGDN_NORMALDISPLAY, &buffer))) {
            name = buffer;
            CoTaskMemFree(buffer);
        }
    }
    return name;
}

// Display names already looked up, by app ID. Only used on the UI thread.
std::unordered_map<std::wstring, std::wstring> g_appDisplayNames;

bool MatchesExcludedApp(PCWSTR name) {
    for (auto const& excluded : g_settings.excludedApps) {
        if (FindStringOrdinal(FIND_FROMSTART, name, -1, excluded.c_str(), -1, TRUE) >= 0) return true;
    }
    return false;
}

// Some apps identify themselves with a hash (Firefox and Zen do), so the display
// name is checked as well. Looking it up can be slow, so the ID is checked first.
void UpdateSessionExcluded() {
    g_sessionExcluded = false;
    if (g_sessionAppId.empty() || g_settings.excludedApps.empty()) return;

    std::wstring displayName;
    g_sessionExcluded = MatchesExcludedApp(g_sessionAppId.c_str());
    if (!g_sessionExcluded) {
        std::wstring appId{g_sessionAppId};
        if (auto it = g_appDisplayNames.find(appId); it != g_appDisplayNames.end()) {
            displayName = it->second;
        } else {
            displayName = GetAppDisplayName(g_sessionAppId);
            if (!displayName.empty()) g_appDisplayNames[appId] = displayName;
        }
        g_sessionExcluded = MatchesExcludedApp(displayName.c_str());
    }
    Wh_Log(L"Media app %s (%s) excluded: %d", g_sessionAppId.c_str(), displayName.c_str(),
           g_sessionExcluded);
}
double g_timelineStartSeconds = 0.0;
[[clang::no_destroy]] winrt::Windows::Foundation::IAsyncOperation<bool> g_seekOp{nullptr};

// The timer survives this many ticks (250 ms each) of "hidden" or "not playing".
// The flyout reports itself hidden while it is still opening, which can take a
// while right after sign-in, and players stop for a moment between two videos.
constexpr int kMaxHiddenTicks = 20;
constexpr int kMaxIdleTicks = 40;
int g_hiddenTicks = 0;
int g_idleTicks = 0;

double SteadySeconds() {
    return std::chrono::duration<double>(std::chrono::steady_clock::now().time_since_epoch()).count();
}

winrt::weak_ref<wux::FrameworkElement> g_weakMtc{nullptr};
winrt::weak_ref<wux::Controls::Grid> g_attachedProgressGrid{nullptr};
winrt::weak_ref<wux::Controls::Slider> g_attachedSlider{nullptr};
winrt::weak_ref<wux::Controls::TextBlock> g_attachedElapsedText{nullptr};
winrt::weak_ref<wux::Controls::TextBlock> g_attachedTotalText{nullptr};
winrt::weak_ref<wux::FrameworkElement> g_weakRoot{nullptr};
winrt::Windows::System::DispatcherQueue g_uiDispatcherQueue{nullptr};

// Guards g_uiDispatcherQueue, and orders background callbacks against unloading:
// whatever is queued through RunOnUiThread is queued before the teardown.
std::mutex g_queueMutex;

bool RunOnUiThread(winrt::Windows::System::DispatcherQueueHandler const& handler,
                   winrt::Windows::System::DispatcherQueuePriority priority =
                       winrt::Windows::System::DispatcherQueuePriority::Normal) {
    std::lock_guard<std::mutex> lock(g_queueMutex);
    if (g_unloading || !g_uiDispatcherQueue) return false;
    return g_uiDispatcherQueue.TryEnqueue(priority, handler);
}

std::wstring FormatTime(double totalSeconds) {
    if (totalSeconds < 0.0) totalSeconds = 0.0;
    int secInt = static_cast<int>(std::round(totalSeconds));
    int hours = secInt / 3600;
    int mins = (secInt % 3600) / 60;
    int secs = secInt % 60;

    WCHAR buf[64];
    if (hours > 0) {
        wsprintfW(buf, L"%d:%02d:%02d", hours, mins, secs);
    } else {
        wsprintfW(buf, L"%d:%02d", mins, secs);
    }
    return std::wstring(buf);
}

// Looks the labels up again, starting from the bar. Their weak references can
// expire while the labels are still on screen, which used to freeze the time.
void FindTimestamps(wux::Controls::TextBlock& elapsed, wux::Controls::TextBlock& total) {
    try {
        auto slider = g_attachedSlider.get();
        if (!slider) return;
        auto grid = wux::Media::VisualTreeHelper::GetParent(slider);
        elapsed = FindChildByName(grid, L"WindhawkMediaElapsedText").try_as<wux::Controls::TextBlock>();
        total = FindChildByName(grid, L"WindhawkMediaTotalText").try_as<wux::Controls::TextBlock>();
        if (elapsed) g_attachedElapsedText = winrt::make_weak(elapsed);
        if (total) g_attachedTotalText = winrt::make_weak(total);

        // This may run on every tick, so log only some of the calls.
        static int count = 0;
        if (count++ % 100 == 0) {
            Wh_Log(L"Time labels lost, looked up again: elapsed %d, total %d (lookup %d)",
                   elapsed != nullptr, total != nullptr, count);
        }
    } catch (...) {
        Wh_Log(L"FindTimestamps exception");
    }
}

// Writes both labels for the given position. Used by playback, scrubbing and the wheel.
void UpdateTimestamps(double positionSeconds) {
    auto elapsed = g_attachedElapsedText.get();
    auto total = g_attachedTotalText.get();
    if (!elapsed || !total) FindTimestamps(elapsed, total);
    if (!elapsed || !total) return;

    if (g_clock.duration <= 0.0) {
        elapsed.Text(L"0:00");
        total.Text(L"0:00");
        return;
    }

    elapsed.Text(FormatTime(positionSeconds));
    if (g_settings.remainingTime) {
        double rem = (std::max)(0.0, g_clock.duration - positionSeconds);
        total.Text(L"-" + FormatTime(rem));
    } else {
        total.Text(FormatTime(g_clock.duration));
    }
}

void SeekTo(double positionSeconds) {
    if (g_unloading || !g_currentSession) {
        Wh_Log(L"SeekTo: session is null or mod unloading");
        return;
    }

    try {
        if (g_clock.duration <= 0.0) return;
        positionSeconds = std::clamp(positionSeconds, 0.0, g_clock.duration);
        int64_t ticks = static_cast<int64_t>((g_timelineStartSeconds + positionSeconds) * 10'000'000.0);
        g_clock.Seek(positionSeconds, SteadySeconds());

        Wh_Log(L"SeekTo: Requesting seek to %.2f seconds (%lld ticks)", positionSeconds, ticks);

        // No completion handler, which could outlive the mod: ReadPlayback polls the result.
        g_seekOp = g_currentSession.TryChangePlaybackPositionAsync(ticks);
    } catch (winrt::hresult_error const& ex) {
        Wh_Log(L"SeekTo: HRESULT error 0x%08X: %ls", (uint32_t)ex.code(), ex.message().c_str());
    } catch (...) {
        Wh_Log(L"SeekTo: TryChangePlaybackPositionAsync exception");
    }
}

// Feeds the session's current state into g_clock.
static void ReadPlayback() {
    if (!g_currentSession) {
        g_clock = {};
        return;
    }

    try {
        if (g_seekOp && g_seekOp.Status() != winrt::Windows::Foundation::AsyncStatus::Started) {
            bool accepted = g_seekOp.Status() == winrt::Windows::Foundation::AsyncStatus::Completed &&
                            g_seekOp.GetResults();
            g_seekOp = nullptr;
            if (!accepted) {
                Wh_Log(L"The media app refused the seek");
                g_clock.CancelSeek();
            }
        }
    } catch (...) {
        g_seekOp = nullptr;
        g_clock.CancelSeek();
    }

    try {
        PlaybackSample sample;
        if (auto info = g_currentSession.GetPlaybackInfo()) {
            sample.playing = info.PlaybackStatus() ==
                wmc::GlobalSystemMediaTransportControlsSessionPlaybackStatus::Playing;
            if (auto rate = info.PlaybackRate(); rate && rate.Value() > 0.0) {
                sample.rate = rate.Value();
            }
        }
        if (auto timeline = g_currentSession.GetTimelineProperties()) {
            using Seconds = std::chrono::duration<double>;
            double start = Seconds(timeline.StartTime()).count();
            sample.duration = Seconds(timeline.EndTime()).count() - start;
            sample.position = Seconds(timeline.Position()).count() - start;

            auto lastUpdated = timeline.LastUpdatedTime();
            sample.timestamp = lastUpdated.time_since_epoch().count();
            if (sample.timestamp > 0) {
                sample.age = Seconds(winrt::clock::now() - lastUpdated).count();
            } else {
                sample.timestamp = 0;
            }
            if (sample.duration > 0.0) g_timelineStartSeconds = start;
        }
        g_clock.Update(sample, SteadySeconds());
    } catch (...) {
        Wh_Log(L"ReadPlayback exception");
    }
}

void UpdateProgressFromMedia() {
    if (g_unloading) return;
    ReadPlayback();
    if (g_isUserScrubbing) return;

    auto slider = g_attachedSlider.get();
    if (!slider) return;

    try {
        if (auto grid = g_attachedProgressGrid.get()) {
            auto visibility = g_sessionExcluded ? wux::Visibility::Collapsed : wux::Visibility::Visible;
            if (grid.Visibility() != visibility) grid.Visibility(visibility);
        }
        if (g_sessionExcluded) return;

        double position = g_clock.Position(SteadySeconds());
        g_isInternalValueUpdate = true;
        if (g_clock.duration > 0.0) slider.Maximum(g_clock.duration);
        slider.Value(position);
        g_isInternalValueUpdate = false;
        UpdateTimestamps(position);
    } catch (...) {
        g_isInternalValueUpdate = false;
        Wh_Log(L"UpdateProgressFromMedia exception");
    }
}

// Switches the right label between total duration and remaining time, and remembers it.
void ToggleRemainingTime() {
    g_settings.remainingTime = !g_settings.remainingTime;
    if (g_settings.remainingTime != g_settings.remainingTimeSetting) {
        Wh_SetIntValue(L"clickedOverSetting", g_settings.remainingTimeSetting);
    } else {
        Wh_DeleteValue(L"clickedOverSetting");
    }
    if (!g_isUserScrubbing) UpdateTimestamps(g_clock.Position(SteadySeconds()));
}

// Ends a click or drag and sends the selected position to the player, once.
void CommitScrub(wux::Controls::Slider const& slider) {
    if (!slider || !g_isUserScrubbing) return;
    g_isUserScrubbing = false;
    double target = slider.Value();
    Wh_Log(L"CommitScrub: Committing seek to %.2f seconds", target);
    SeekTo(target);
}

// Whether the flyout is on screen. Assumes it is when XAML can't tell, but not when
// the bar itself is gone, as there is nothing to update then.
static bool IsFlyoutVisible() {
    try {
        auto slider = g_attachedSlider.get();
        if (!slider) return false;
        if (auto xamlRoot = slider.XamlRoot()) return xamlRoot.IsHostVisible();
    } catch (...) {}
    return true;
}

void StartTimer() {
    if (g_unloading) return;
    if (!g_sessionManager) InitSessionManager();
    g_hiddenTicks = 0;
    g_idleTicks = 0;

    if (!g_updateTimer) {
        try {
            g_updateTimer = wux::DispatcherTimer();
            g_updateTimer.Interval(winrt::Windows::Foundation::TimeSpan{std::chrono::milliseconds(250)});

            auto onTick = [](winrt::Windows::Foundation::IInspectable const&,
                             winrt::Windows::Foundation::IInspectable const&) {
                // Retries when the media service wasn't ready yet, e.g. right after sign-in.
                if (!g_sessionManager) InitSessionManager();
                UpdateProgressFromMedia();

                g_hiddenTicks = IsFlyoutVisible() ? 0 : g_hiddenTicks + 1;
                g_idleTicks = g_clock.playing && !g_sessionExcluded ? 0 : g_idleTicks + 1;

                // Nothing to animate while the flyout is hidden or playback is
                // stopped. Playback events and the next OnGotFocus restart it.
                bool hidden = g_hiddenTicks >= kMaxHiddenTicks;
                if ((hidden || g_idleTicks >= kMaxIdleTicks) && g_updateTimer) {
                    if (hidden) {
                        Wh_Log(L"Timer: flyout hidden, stopping");
                        // A drag cut short by the flyout closing never gets its release event.
                        g_isUserScrubbing = false;
                    }
                    try {
                        g_updateTimer.Stop();
                    } catch (...) {}
                }
            };
            g_updateTimer.Tick(onTick);
        } catch (...) {
            Wh_Log(L"Failed to create DispatcherTimer");
        }
    }

    if (g_updateTimer && !g_updateTimer.IsEnabled()) {
        g_updateTimer.Start();
    }
}

// Runs on the UI thread: refresh the display, and run the timer only while playing.
void OnMediaStateChanged() {
    if (g_unloading) return;
    UpdateProgressFromMedia();
    if (g_attachedSlider.get() && g_clock.playing && !g_sessionExcluded && IsFlyoutVisible()) {
        StartTimer();
    }
}

void PostMediaStateChanged() {
    RunOnUiThread([]() { OnMediaStateChanged(); });
}

void RefreshCurrentMediaSession() {
    if (g_unloading) return;
    if (!g_sessionManager) {
        InitSessionManager();
        return;
    }

    try {
        auto session = g_sessionManager.GetCurrentSession();
        if (session != g_currentSession) {
            if (g_currentSession) {
                try {
                    if (g_timelineToken.value) g_currentSession.TimelinePropertiesChanged(g_timelineToken);
                    if (g_playbackToken.value) g_currentSession.PlaybackInfoChanged(g_playbackToken);
                } catch (...) {}
                g_timelineToken = {};
                g_playbackToken = {};
            }

            // Windows may hand out a new object for the same app. Keep the clock then, as
            // this also runs on focus changes, including the one from clicking the slider.
            winrt::hstring appId = session ? session.SourceAppUserModelId() : winrt::hstring{};
            if (appId != g_sessionAppId) {
                Wh_Log(L"Media app: %s", appId.c_str());
                g_sessionAppId = appId;
                g_clock = {};
                g_seekOp = nullptr;
                UpdateSessionExcluded();
            }
            g_currentSession = session;

            if (g_currentSession) {
                auto onTimeline = [](wmc::GlobalSystemMediaTransportControlsSession const&,
                                     wmc::TimelinePropertiesChangedEventArgs const&) {
                    PostMediaStateChanged();
                };
                g_timelineToken = g_currentSession.TimelinePropertiesChanged(onTimeline);

                auto onPlayback = [](wmc::GlobalSystemMediaTransportControlsSession const&,
                                     wmc::PlaybackInfoChangedEventArgs const&) {
                    PostMediaStateChanged();
                };
                g_playbackToken = g_currentSession.PlaybackInfoChanged(onPlayback);
            }

            // Also runs when the session became null, so the bar resets to 0:00
            // (the always-on timer used to do this).
            PostMediaStateChanged();
        } else if (g_currentSession) {
            PostMediaStateChanged();
        }
    } catch (...) {
        Wh_Log(L"RefreshCurrentMediaSession exception");
    }
}

// Signaled when no RequestAsync is in flight. Manual-reset, starts signaled.
static HANDLE g_hSessionInitDone = nullptr;
[[clang::no_destroy]] static winrt::Windows::Foundation::IAsyncOperation<
    wmc::GlobalSystemMediaTransportControlsSessionManager> g_sessionManagerOp{nullptr};

static std::atomic<bool> g_sessionManagerInitializing{false};

void InitSessionManager() {
    if (g_unloading || g_sessionManager) return;

    bool expected = false;
    if (!g_sessionManagerInitializing.compare_exchange_strong(expected, true)) {
        return;
    }

    try {
        if (g_hSessionInitDone) ResetEvent(g_hSessionInitDone);

        auto asyncOp = wmc::GlobalSystemMediaTransportControlsSessionManager::RequestAsync();
        g_sessionManagerOp = asyncOp;

        auto onCompleted = [](auto const& asyncInfo, auto status) {
            // Runs on a thread-pool thread: touch no shared state here,
            // only hand the result to the UI thread.
            bool handedOff = false;

            if (!g_unloading && status == winrt::Windows::Foundation::AsyncStatus::Completed) {
                try {
                    auto manager = asyncInfo.GetResults();
                    if (manager) {
                        handedOff = RunOnUiThread([manager]() {
                            g_sessionManagerInitializing = false;
                            if (g_unloading || g_sessionManager) return;

                            g_sessionManager = manager;

                            auto onSessionChanged = [](auto const&, auto const&) {
                                // Also a background thread: just forward to the UI thread.
                                RunOnUiThread([]() { RefreshCurrentMediaSession(); });
                            };
                            g_sessionToken = g_sessionManager.CurrentSessionChanged(onSessionChanged);

                            Wh_Log(L"SMTC SessionManager successfully connected");
                            RefreshCurrentMediaSession();
                        });
                    }
                } catch (...) {
                    Wh_Log(L"GetResults exception in SessionManager");
                }
            } else if (!g_unloading) {
                Wh_Log(L"SMTC SessionManager RequestAsync status not completed, will retry on demand");
            }

            // If nothing was queued, nothing else will clear the flag.
            if (!handedOff) {
                g_sessionManagerInitializing = false;
            }

            // Must stay the last statement: teardown waits on this.
            if (g_hSessionInitDone) SetEvent(g_hSessionInitDone);
        };

        asyncOp.Completed(onCompleted);
    } catch (...) {
        g_sessionManagerInitializing = false;
        if (g_hSessionInitDone) SetEvent(g_hSessionInitDone);
        Wh_Log(L"InitSessionManager RequestAsync exception, will retry on demand");
    }
}

// Visual Tree Helpers
wux::FrameworkElement FindChildByName(wux::DependencyObject const& parent, std::wstring_view name) {
    if (!parent) return nullptr;

    int count = wux::Media::VisualTreeHelper::GetChildrenCount(parent);
    for (int i = 0; i < count; ++i) {
        auto child = wux::Media::VisualTreeHelper::GetChild(parent, i);
        if (auto fe = child.try_as<wux::FrameworkElement>()) {
            if (fe.Name() == name) return fe;
        }
        auto found = FindChildByName(child, name);
        if (found) return found;
    }
    return nullptr;
}

wux::FrameworkElement FindChildByType(wux::DependencyObject const& parent, std::wstring_view typeSubstr) {
    if (!parent) return nullptr;

    int count = wux::Media::VisualTreeHelper::GetChildrenCount(parent);
    for (int i = 0; i < count; ++i) {
        auto child = wux::Media::VisualTreeHelper::GetChild(parent, i);
        if (child) {
            std::wstring typeName{winrt::get_class_name(child)};
            if (typeName.find(typeSubstr) != std::wstring_view::npos) {
                if (auto fe = child.try_as<wux::FrameworkElement>()) return fe;
            }
        }
        auto found = FindChildByType(child, typeSubstr);
        if (found) return found;
    }
    return nullptr;
}

wux::Style FindStyleInResources(wux::FrameworkElement const& element, std::wstring_view key) {
    if (!element) return nullptr;
    auto boxedKey = winrt::box_value(key);

    // 1. Walk up the visual tree checking each ancestor's Resources()
    wux::FrameworkElement curr = element;
    while (curr) {
        try {
            if (auto res = curr.Resources()) {
                if (res.HasKey(boxedKey)) {
                    if (auto s = res.Lookup(boxedKey).try_as<wux::Style>()) {
                        return s;
                    }
                }
            }
        } catch (...) {}
        try {
            curr = wux::Media::VisualTreeHelper::GetParent(curr).try_as<wux::FrameworkElement>();
        } catch (...) {
            break;
        }
    }

    // 2. Check Application-level Resources()
    try {
        if (auto app = wux::Application::Current()) {
            if (auto res = app.Resources()) {
                if (res.HasKey(boxedKey)) {
                    if (auto s = res.Lookup(boxedKey).try_as<wux::Style>()) {
                        return s;
                    }
                }
            }
        }
    } catch (...) {}
    return nullptr;
}

wux::Controls::Slider FindNativeSlider(wux::DependencyObject const& parent) {
    if (!parent) return nullptr;
    int count = wux::Media::VisualTreeHelper::GetChildrenCount(parent);
    for (int i = 0; i < count; ++i) {
        auto child = wux::Media::VisualTreeHelper::GetChild(parent, i);
        if (auto s = child.try_as<wux::Controls::Slider>()) {
            if (s.Name() != L"WindhawkMediaProgressSlider") {
                return s;
            }
        }
        auto found = FindNativeSlider(child);
        if (found) return found;
    }
    return nullptr;
}

// Overlays added so far. The shell can keep more than one media card alive.
std::vector<winrt::weak_ref<wux::Controls::Grid>> g_overlays;

// Makes the given overlay the one that gets updated.
void BindOverlay(wux::Controls::Grid const& grid) {
    g_attachedProgressGrid = winrt::make_weak(grid);
    g_attachedSlider = nullptr;
    g_attachedElapsedText = nullptr;
    g_attachedTotalText = nullptr;
    if (auto slider = FindChildByName(grid, L"WindhawkMediaProgressSlider").try_as<wux::Controls::Slider>()) {
        g_attachedSlider = winrt::make_weak(slider);
    }
    if (auto text = FindChildByName(grid, L"WindhawkMediaElapsedText").try_as<wux::Controls::TextBlock>()) {
        g_attachedElapsedText = winrt::make_weak(text);
    }
    if (auto text = FindChildByName(grid, L"WindhawkMediaTotalText").try_as<wux::Controls::TextBlock>()) {
        g_attachedTotalText = winrt::make_weak(text);
    }
}

void SetupProgressBarUI(wux::FrameworkElement const& mtc) {
    if (g_unloading || !mtc) return;
    if (!g_sessionManager) InitSessionManager();

    try {
        auto existing = FindChildByName(mtc, L"WindhawkMediaProgressBarGrid");
        if (existing) {
            // Quick Settings may have gone back to a card it created earlier.
            if (existing != g_attachedProgressGrid.get()) {
                BindOverlay(existing.as<wux::Controls::Grid>());
            }
            RefreshCurrentMediaSession();
            StartTimer();
            return;
        }

        auto rootGrid = FindChildByName(mtc, L"MediaTransportControlsRoot").try_as<wux::Controls::Grid>();
        if (!rootGrid) {
            rootGrid = FindChildByType(mtc, L"MediaTransportControlsRoot").try_as<wux::Controls::Grid>();
        }
        if (!rootGrid) {
            rootGrid = mtc.try_as<wux::Controls::Grid>();
        }
        if (!rootGrid) {
            int childCount = wux::Media::VisualTreeHelper::GetChildrenCount(mtc);
            for (int i = 0; i < childCount; ++i) {
                if (auto g = wux::Media::VisualTreeHelper::GetChild(mtc, i).try_as<wux::Controls::Grid>()) {
                    rootGrid = g;
                    break;
                }
            }
        }

        if (!rootGrid) {
            // No self-requeue here: it spun the UI thread and could run after
            // teardown. OnControlCenterDiscovered already schedules one delayed
            // attach, and every OnGotFocus calls us again.
            Wh_Log(L"SetupProgressBarUI: root grid not found yet, will retry on next focus");
            return;
        }

        Wh_Log(L"SetupProgressBarUI creating controls in %s", rootGrid.Name().c_str());

        wux::Controls::Grid progressGrid;
        progressGrid.Name(L"WindhawkMediaProgressBarGrid");
        progressGrid.HorizontalAlignment(wux::HorizontalAlignment::Stretch);
        progressGrid.Height(32);
        progressGrid.Visibility(wux::Visibility::Visible);
        // Transparent background enables pointer hit-testing and prevents click-through to card button
        progressGrid.Background(wux::Media::SolidColorBrush{winrt::Windows::UI::Colors::Transparent()});

        // Make progressGrid span all rows and columns so it overlays the entire card rather than just Row 0
        wux::Controls::Grid::SetRow(progressGrid, 0);
        wux::Controls::Grid::SetRowSpan(progressGrid, 99);
        wux::Controls::Grid::SetColumn(progressGrid, 0);
        wux::Controls::Grid::SetColumnSpan(progressGrid, 99);
        wux::Controls::Canvas::SetZIndex(progressGrid, 99);

        progressGrid.VerticalAlignment(wux::VerticalAlignment::Bottom);
        // Above-buttons and below-buttons differ only in the bottom margin.
        progressGrid.Margin(wux::Thickness{
            0, 0, 0,
            static_cast<double>(
                g_settings.progressBarPosition == ProgressBarPosition::AboveButtons
                    ? g_settings.verticalOffsetAbove
                    : g_settings.verticalOffsetBelow)});

        // Intercept clicks on the container background to protect the underlying card button
        progressGrid.PointerPressed([](auto const&, wux::Input::PointerRoutedEventArgs const& e) {
            e.Handled(true);
        });
        progressGrid.PointerReleased([](auto const&, wux::Input::PointerRoutedEventArgs const& e) {
            e.Handled(true);
        });

        wux::Controls::ColumnDefinition col0;
        col0.Width(wux::GridLength{0, wux::GridUnitType::Auto});
        wux::Controls::ColumnDefinition col1;
        col1.Width(wux::GridLength{1, wux::GridUnitType::Star});
        wux::Controls::ColumnDefinition col2;
        col2.Width(wux::GridLength{0, wux::GridUnitType::Auto});

        progressGrid.ColumnDefinitions().Append(col0);
        progressGrid.ColumnDefinitions().Append(col1);
        progressGrid.ColumnDefinitions().Append(col2);

        wux::Controls::TextBlock elapsedText;
        elapsedText.Name(L"WindhawkMediaElapsedText");
        elapsedText.Text(L"0:00");
        elapsedText.FontSize(11);
        elapsedText.VerticalAlignment(wux::VerticalAlignment::Center);
        elapsedText.HorizontalAlignment(wux::HorizontalAlignment::Left);
        elapsedText.TextAlignment(wux::TextAlignment::Left);
        // Enable OpenType Tabular Numerals (tnum) so all digits (including '1') have identical fixed widths,
        // preventing the progress bar from shifting or jittering horizontally every second as numbers change
        wux::Documents::Typography::SetNumeralAlignment(elapsedText, wux::FontNumeralAlignment::Tabular);
        // Top margin of 3.3 DIPs (~4 pixels) perfectly lowers the text baseline
        // so the progress bar track cuts directly through the vertical center of the digits.
        elapsedText.Margin(wux::Thickness{0, 3.3, 4, 0});
        elapsedText.Opacity(0.75);
        if (!g_settings.showTimestamps) {
            elapsedText.Visibility(wux::Visibility::Collapsed);
        }
        wux::Controls::Grid::SetColumn(elapsedText, 0);
        progressGrid.Children().Append(elapsedText);

        wux::Controls::Slider progressSlider;
        progressSlider.Name(L"WindhawkMediaProgressSlider");
        progressSlider.Minimum(0);
        progressSlider.Maximum(100);
        progressSlider.Value(0);
        progressSlider.MinHeight(32);
        progressSlider.Height(32);
        progressSlider.IsThumbToolTipEnabled(false);
        progressSlider.VerticalAlignment(wux::VerticalAlignment::Center);
        progressSlider.HorizontalAlignment(wux::HorizontalAlignment::Stretch);
        progressSlider.Margin(wux::Thickness{0, 0, 0, 0});
        // 12 DIPs horizontal padding insets the track so the thumb (radius ~9-10 DIPs)
        // stays completely inside the slider's layout slot at 0:00 and at the end of the track,
        // eliminating edge clipping forever.
        progressSlider.Padding(wux::Thickness{12, 0, 12, 0});

        // Look up native Quick Settings volume slider style or MediaSliderStyle to ensure
        // compact thumb dimensions (~20 DIPs) and native track styling
        try {
            wux::Style resolvedStyle{nullptr};
            if (auto root = g_weakRoot.get()) {
                if (auto nativeSlider = FindNativeSlider(root)) {
                    if (auto style = nativeSlider.Style()) {
                        resolvedStyle = style;
                        Wh_Log(L"Found and applied native Quick Settings volume slider Style");
                    }
                }
            }
            if (!resolvedStyle) {
                resolvedStyle = FindStyleInResources(mtc, L"MediaSliderStyle");
                if (resolvedStyle) {
                    Wh_Log(L"Found and applied native MediaSliderStyle");
                }
            }
            if (resolvedStyle) {
                progressSlider.Style(resolvedStyle);
            } else {
                Wh_Log(L"Native slider style not found, using default style with custom sizing");
            }
        } catch (...) {
            Wh_Log(L"Exception resolving slider style");
        }

        // Re-apply padding and alignment to guarantee local property precedence
        progressSlider.Padding(wux::Thickness{12, 0, 12, 0});
        progressSlider.Height(32);
        progressSlider.MinHeight(32);
        progressSlider.VerticalAlignment(wux::VerticalAlignment::Center);

        // Hook Loaded to ensure template container clipping does not cut off thumb edges,
        // and match the thumb size to the native Quick Settings volume slider.
        progressSlider.Loaded([](winrt::Windows::Foundation::IInspectable const& sender, wux::RoutedEventArgs const&) {
            try {
                auto slider = sender.try_as<wux::Controls::Slider>();
                if (!slider) return;

                Wh_Log(L"progressSlider Loaded. Size: %.1fx%.1f", slider.ActualWidth(), slider.ActualHeight());

                // Find native Quick Settings slider thumb size if available
                double targetThumbWidth = 20.0;
                double targetThumbHeight = 20.0;
                if (auto root = g_weakRoot.get()) {
                    if (auto nativeSlider = FindNativeSlider(root)) {
                        if (auto nativeThumb = FindChildByName(nativeSlider, L"HorizontalThumb")) {
                            if (nativeThumb.ActualWidth() > 0 && nativeThumb.ActualHeight() > 0) {
                                targetThumbWidth = nativeThumb.ActualWidth();
                                targetThumbHeight = nativeThumb.ActualHeight();
                                Wh_Log(L"Found native slider thumb size: %.1fx%.1f", targetThumbWidth, targetThumbHeight);
                            }
                        }
                    }
                }

                // Adjust HorizontalThumb size so the outer halo perfectly matches Quick Settings,
                // and hook native Thumb DragStarted/DragCompleted for robust scrubbing
                if (auto thumb = FindChildByName(slider, L"HorizontalThumb").try_as<wux::Controls::Primitives::Thumb>()) {
                    thumb.Width(targetThumbWidth);
                    thumb.Height(targetThumbHeight);
                    thumb.VerticalAlignment(wux::VerticalAlignment::Center);
                    thumb.Margin(wux::Thickness{0, 0, 0, 0});
                    if (thumb.Clip()) {
                        thumb.Clip(nullptr);
                    }
                    Wh_Log(L"Applied thumb size %.1fx%.1f to HorizontalThumb", targetThumbWidth, targetThumbHeight);

                    thumb.DragStarted([](winrt::Windows::Foundation::IInspectable const&, wux::Controls::Primitives::DragStartedEventArgs const&) {
                        Wh_Log(L"HorizontalThumb: DragStarted (user scrubbing)");
                        g_isUserScrubbing = true;
                    });

                    // Weak: the slider owns the thumb, so a strong capture would be a cycle.
                    thumb.DragCompleted([weakSlider = winrt::make_weak(slider)](winrt::Windows::Foundation::IInspectable const&, wux::Controls::Primitives::DragCompletedEventArgs const&) {
                        Wh_Log(L"HorizontalThumb: DragCompleted");
                        CommitScrub(weakSlider.get());
                    });
                }

                // Collapse HeaderContentPresenter and tick bars so they don't offset the track downwards
                if (auto header = FindChildByName(slider, L"HeaderContentPresenter")) {
                    header.Visibility(wux::Visibility::Collapsed);
                    if (auto fe = header.try_as<wux::FrameworkElement>()) {
                        fe.Margin(wux::Thickness{0, 0, 0, 0});
                        fe.Height(0);
                        fe.MaxHeight(0);
                    }
                }
                if (auto topTick = FindChildByName(slider, L"TopTickBar")) {
                    topTick.Visibility(wux::Visibility::Collapsed);
                }
                if (auto bottomTick = FindChildByName(slider, L"BottomTickBar")) {
                    bottomTick.Visibility(wux::Visibility::Collapsed);
                }

                // Span HorizontalTemplate across all rows and center it symmetrically
                if (auto horiz = FindChildByName(slider, L"HorizontalTemplate")) {
                    wux::Controls::Grid::SetRow(horiz, 0);
                    wux::Controls::Grid::SetRowSpan(horiz, 99);
                    horiz.VerticalAlignment(wux::VerticalAlignment::Center);
                    horiz.Margin(wux::Thickness{0, 0, 0, 0});
                    if (horiz.Clip()) {
                        horiz.Clip(nullptr);
                        Wh_Log(L"Cleared Clip on HorizontalTemplate");
                    }
                }
                if (auto rootGrid = FindChildByName(slider, L"RootGrid")) {
                    rootGrid.VerticalAlignment(wux::VerticalAlignment::Center);
                    rootGrid.Margin(wux::Thickness{0, 0, 0, 0});
                    if (rootGrid.Clip()) {
                        rootGrid.Clip(nullptr);
                        Wh_Log(L"Cleared Clip on RootGrid");
                    }
                }
                if (slider.Clip()) {
                    slider.Clip(nullptr);
                    Wh_Log(L"Cleared Clip on progressSlider");
                }
            } catch (...) {}
        });

        if (g_settings.accentColorTrack) {
            try {
                winrt::Windows::UI::ViewManagement::UISettings uiSettings;
                winrt::Windows::UI::Color lightAccent;
                try {
                    // AccentLight2 is the vibrant lighter accent color used by native Windows 11 Quick Settings sliders
                    lightAccent = uiSettings.GetColorValue(winrt::Windows::UI::ViewManagement::UIColorType::AccentLight2);
                } catch (...) {
                    lightAccent = uiSettings.GetColorValue(winrt::Windows::UI::ViewManagement::UIColorType::Accent);
                }
                auto lightBrush = wux::Media::SolidColorBrush{lightAccent};
                progressSlider.Foreground(lightBrush);

                // Override Slider theme resources so the active track and thumb always use the vibrant
                // lighter accent color across all visual states (Normal, PointerOver, Pressed),
                // eliminating the darker unhovered state and perfectly matching Quick Settings sliders.
                auto res = progressSlider.Resources();
                res.Insert(winrt::box_value(L"SliderTrackValueFill"), lightBrush);
                res.Insert(winrt::box_value(L"SliderTrackValueFillPointerOver"), lightBrush);
                res.Insert(winrt::box_value(L"SliderTrackValueFillPressed"), lightBrush);
                res.Insert(winrt::box_value(L"SliderThumbBackground"), lightBrush);
                res.Insert(winrt::box_value(L"SliderThumbBackgroundPointerOver"), lightBrush);
                res.Insert(winrt::box_value(L"SliderThumbBackgroundPressed"), lightBrush);
            } catch (...) {}
        }

        wux::Controls::Grid::SetColumn(progressSlider, 1);
        progressGrid.Children().Append(progressSlider);

        wux::Controls::TextBlock totalText;
        totalText.Name(L"WindhawkMediaTotalText");
        totalText.Text(L"0:00");
        totalText.FontSize(11);
        totalText.VerticalAlignment(wux::VerticalAlignment::Center);
        totalText.HorizontalAlignment(wux::HorizontalAlignment::Right);
        totalText.TextAlignment(wux::TextAlignment::Right);
        // Enable OpenType Tabular Numerals (tnum) so all digits (including '1') have identical fixed widths,
        // preventing the progress bar from shifting or jittering horizontally every second as numbers change
        wux::Documents::Typography::SetNumeralAlignment(totalText, wux::FontNumeralAlignment::Tabular);
        // Top margin of 3.3 DIPs (~4 pixels) perfectly lowers the text baseline
        // so the progress bar track cuts directly through the vertical center of the digits.
        totalText.Margin(wux::Thickness{4, 3.3, 0, 0});
        totalText.Opacity(0.75);
        // A transparent, full-height border, so that the click target isn't just the digits
        wux::Controls::Border totalHost;
        totalHost.Background(wux::Media::SolidColorBrush{winrt::Windows::UI::Colors::Transparent()});
        totalHost.Child(totalText);
        if (!g_settings.showTimestamps) {
            totalHost.Visibility(wux::Visibility::Collapsed);
        }
        totalHost.PointerPressed([](auto const&, wux::Input::PointerRoutedEventArgs const& e) {
            e.Handled(true);
            if (e.GetCurrentPoint(nullptr).Properties().IsLeftButtonPressed()) {
                ToggleRemainingTime();
            }
        });
        wux::Controls::Grid::SetColumn(totalHost, 2);
        progressGrid.Children().Append(totalHost);

    // Listen to PointerPressed to detect scrubbing and track clicks.
    // CRITICAL: DO NOT mark e.Handled(true)! WinUI Slider and Thumb MUST receive PointerPressed
    // naturally to calculate click coordinates, update Value, and initiate dragging.
    auto pressedHandler = wux::Input::PointerEventHandler([](winrt::Windows::Foundation::IInspectable const&, wux::Input::PointerRoutedEventArgs const& e) {
        // Touch and pen contacts count as the left button too.
        if (!e.GetCurrentPoint(nullptr).Properties().IsLeftButtonPressed()) return;
        Wh_Log(L"progressSlider: PointerPressed (interaction started)");
        g_isUserScrubbing = true;
    });

    // Released, capture lost and canceled all end the gesture. Only the first one commits.
    auto endedHandler = wux::Input::PointerEventHandler([](winrt::Windows::Foundation::IInspectable const& sender, wux::Input::PointerRoutedEventArgs const&) {
        CommitScrub(sender.try_as<wux::Controls::Slider>());
    });

    // The Slider marks these events as handled, so handledEventsToo is needed to see them.
    // AddHandler takes a boxed delegate: a delegate itself is not an IInspectable, and
    // .as<IInspectable>() on it throws E_NOINTERFACE.
    auto boxedEndedHandler = winrt::box_value(endedHandler);
    progressSlider.AddHandler(wux::UIElement::PointerPressedEvent(), winrt::box_value(pressedHandler), true);
    progressSlider.AddHandler(wux::UIElement::PointerReleasedEvent(), boxedEndedHandler, true);
    progressSlider.AddHandler(wux::UIElement::PointerCaptureLostEvent(), boxedEndedHandler, true);
    progressSlider.AddHandler(wux::UIElement::PointerCanceledEvent(), boxedEndedHandler, true);

    progressSlider.ValueChanged([](winrt::Windows::Foundation::IInspectable const&, wux::Controls::Primitives::RangeBaseValueChangedEventArgs const& e) {
        if (g_isInternalValueUpdate) return;
        UpdateTimestamps(e.NewValue());
    });

    // Mouse wheel seek support across both progressSlider and progressGrid
    auto wheelHandler = wux::Input::PointerEventHandler([weakSlider = winrt::make_weak(progressSlider)](winrt::Windows::Foundation::IInspectable const&, wux::Input::PointerRoutedEventArgs const& e) {
        if (e.Handled() || g_isUserScrubbing) return;
        e.Handled(true);

        auto slider = weakSlider.get();
        if (!slider) return;

        int delta = e.GetCurrentPoint(slider).Properties().MouseWheelDelta();
        double total = g_clock.duration;
        if (delta == 0 || total <= 0.0) return;

        double now = SteadySeconds();
        int notches = g_wheel.Add(delta, now);
        Wh_Log(L"PointerWheelChanged: delta %d, full notches %d", delta, notches);
        if (notches == 0) return;

        bool shift = (e.KeyModifiers() & winrt::Windows::System::VirtualKeyModifiers::Shift) ==
                     winrt::Windows::System::VirtualKeyModifiers::Shift;
        double step = shift ? g_settings.seekStepLargeSeconds : g_settings.seekStepSeconds;
        step *= notches;
        double current = g_clock.Position(now);
        double target = std::clamp(current + step, 0.0, total);

        g_isInternalValueUpdate = true;
        slider.Value(target);
        g_isInternalValueUpdate = false;
        UpdateTimestamps(target);

        Wh_Log(L"PointerWheelChanged: seek to %.2f (step %+.1f)", target, step);
        SeekTo(target);
    });

    auto boxedWheelHandler = winrt::box_value(wheelHandler);
    progressSlider.AddHandler(wux::UIElement::PointerWheelChangedEvent(), boxedWheelHandler, true);
    progressGrid.AddHandler(wux::UIElement::PointerWheelChangedEvent(), boxedWheelHandler, true);

    rootGrid.Children().Append(progressGrid);

    g_attachedProgressGrid = winrt::make_weak(progressGrid);
    g_attachedSlider = winrt::make_weak(progressSlider);
    g_attachedElapsedText = winrt::make_weak(elapsedText);
    g_attachedTotalText = winrt::make_weak(totalText);
    std::erase_if(g_overlays, [](auto const& weak) { return !weak.get(); });
    g_overlays.push_back(winrt::make_weak(progressGrid));

    StartTimer();
    RefreshCurrentMediaSession();
    } catch (winrt::hresult_error const& ex) {
        Wh_Log(L"SetupProgressBarUI HRESULT error: 0x%08X: %ls", (uint32_t)ex.code(), ex.message().c_str());
    } catch (...) {
        Wh_Log(L"SetupProgressBarUI unknown exception");
    }
}

void RestoreUI() {
    for (auto const& weak : g_overlays) {
        auto grid = weak.get();
        if (!grid) continue;
        try {
            if (auto parent = wux::Media::VisualTreeHelper::GetParent(grid).try_as<wux::Controls::Panel>()) {
                uint32_t index = 0;
                if (parent.Children().IndexOf(grid, index)) {
                    parent.Children().RemoveAt(index);
                }
            }
        } catch (...) {}
    }
    g_overlays.clear();

    g_attachedProgressGrid = nullptr;
    g_attachedSlider = nullptr;
    g_attachedElapsedText = nullptr;
    g_attachedTotalText = nullptr;
    g_weakMtc = nullptr;
    g_weakRoot = nullptr;
}

// ControlCenter.dll Discovery Hooks (Zero XAML Diagnostics)
void OnControlCenterDiscovered(void* object) noexcept {
    if (!object || g_unloading) return;

    try {
        winrt::Windows::Foundation::IUnknown unk{nullptr};
        winrt::copy_from_abi(unk, object);
        if (!unk) return;

        auto element = unk.try_as<wux::FrameworkElement>();
        if (!element) return;

        {
            std::lock_guard<std::mutex> lock(g_queueMutex);
            if (!g_uiDispatcherQueue) {
                g_uiDispatcherQueue = winrt::Windows::System::DispatcherQueue::GetForCurrentThread();
            }
        }

        if (!g_sessionManager) {
            InitSessionManager();
        }

        auto attachMedia = [](wux::FrameworkElement const& container) {
            if (!container || g_unloading) return;
            auto mtc = FindChildByName(container, L"MediaTransportControls");
            if (!mtc) mtc = FindChildByType(container, L"MediaTransportControls");
            if (mtc) {
                g_weakMtc = winrt::make_weak(mtc);
                SetupProgressBarUI(mtc);
            }
        };

        // Walk to the top root of the visual tree
        wux::FrameworkElement root = element;
        if (auto xamlRoot = element.XamlRoot()) {
            if (auto content = xamlRoot.Content().try_as<wux::FrameworkElement>()) {
                root = content;
            }
        } else {
            for (int depth = 0; depth < 64; ++depth) {
                auto parent = wux::Media::VisualTreeHelper::GetParent(root).try_as<wux::FrameworkElement>();
                if (!parent) break;
                root = parent;
            }
        }

        g_weakRoot = winrt::make_weak(root);

        attachMedia(root);

        // Ensure attachment if MediaTransportControls is constructed with a brief delay
        RunOnUiThread([weakRoot = winrt::make_weak(root), attachMedia]() {
            if (auto r = weakRoot.get()) {
                attachMedia(r);
            }
        }, winrt::Windows::System::DispatcherQueuePriority::Low);
    } catch (...) {
        Wh_Log(L"OnControlCenterDiscovered exception");
    }
}

using Focus_t = int(WINAPI*)(void*, void*);
static Focus_t originalViewFocus = nullptr;
static Focus_t originalPageFocus = nullptr;

static int WINAPI ViewFocus_Hook(void* self, void* args) {
    int res = originalViewFocus ? originalViewFocus(self, args) : 0;
    OnControlCenterDiscovered(self);
    return res;
}

static int WINAPI PageFocus_Hook(void* self, void* args) {
    int res = originalPageFocus ? originalPageFocus(self, args) : 0;
    OnControlCenterDiscovered(self);
    return res;
}

static std::atomic<int> g_discoveryState{0}; // 0 = waiting, 1 = installing, 2 = ready, 3 = failed
static std::mutex g_discoveryInstallMutex;

static bool HookControlCenterInternal(HMODULE controlCenter, bool applyNow) {
    std::lock_guard installLock(g_discoveryInstallMutex);
    if (g_unloading) return false;

    WindhawkUtils::SYMBOL_HOOK controlCenterDllHooks[] = {
        {{LR"(public: virtual int __cdecl winrt::impl::produce<struct winrt::ControlCenter::implementation::ControlCenterView,struct winrt::Windows::UI::Xaml::Controls::IControlOverrides>::OnGotFocus(void *))"},
         &originalViewFocus,
         ViewFocus_Hook},
        {{LR"(public: virtual int __cdecl winrt::impl::produce<struct winrt::ControlCenter::implementation::FullScreenPage,struct winrt::Windows::UI::Xaml::Controls::IControlOverrides>::OnGotFocus(void *))"},
         &originalPageFocus,
         PageFocus_Hook,
         true},
    };

    bool ok = WindhawkUtils::HookSymbols(controlCenter, controlCenterDllHooks,
                                         ARRAYSIZE(controlCenterDllHooks));
    if (ok && applyNow) {
        ok = Wh_ApplyHookOperations();
    }
    // Hooks registered in Wh_ModInit are applied by Windhawk when it returns.
    g_discoveryState = ok ? 2 : 3;
    Wh_Log(L"ControlCenter.dll discovery hooks: %s", ok ? L"ready" : L"failed");
    return ok;
}

static bool HookControlCenter(HMODULE controlCenter, bool applyNow) {
    int expected = 0;
    if (!g_discoveryState.compare_exchange_strong(expected, 1)) {
        return expected != 3;
    }
    return HookControlCenterInternal(controlCenter, applyNow);
}

using LoadLibraryExW_t = HMODULE(WINAPI*)(LPCWSTR, HANDLE, DWORD);
static LoadLibraryExW_t LoadLibraryExW_Original = nullptr;

static HMODULE WINAPI LoadLibraryExW_Hook(LPCWSTR lpLibFileName, HANDLE hFile, DWORD dwFlags) {
    // Let the real load finish first. The loader lock is released by the
    // time we are back here, so doing the hooking now cannot deadlock on it.
    HMODULE module = LoadLibraryExW_Original(lpLibFileName, hFile, dwFlags);

    if (module && !g_unloading && g_discoveryState == 0 &&
        !(dwFlags & (LOAD_LIBRARY_AS_DATAFILE | LOAD_LIBRARY_AS_DATAFILE_EXCLUSIVE |
                     LOAD_LIBRARY_AS_IMAGE_RESOURCE)) &&
        module == GetModuleHandleW(L"ControlCenter.dll")) {
        int expected = 0;
        if (g_discoveryState.compare_exchange_strong(expected, 1)) {
            Wh_Log(L"ControlCenter.dll discovered by LoadLibraryExW hook");
            HookControlCenterInternal(module, true);
        }
    }

    return module;
}

// Mod Lifecycle
BOOL Wh_ModInit() {
    Wh_Log(L"Quick Settings Media Progress Bar: Wh_ModInit v" WH_MOD_VERSION);

    LoadSettings();

    g_hSessionInitDone = CreateEventW(nullptr, TRUE, TRUE, nullptr);

    if (auto controlCenter = GetModuleHandleW(L"ControlCenter.dll")) {
        HookControlCenter(controlCenter, false);
    } else {
        Wh_Log(L"Waiting for ControlCenter.dll to load...");

        // kernelbase, not kernel32: kernel32's export just forwards here.
        HMODULE kernelBase = GetModuleHandleW(L"kernelbase.dll");
        auto pLoadLibraryExW = kernelBase
            ? (LoadLibraryExW_t)GetProcAddress(kernelBase, "LoadLibraryExW")
            : nullptr;
        if (pLoadLibraryExW) {
            WindhawkUtils::SetFunctionHook(pLoadLibraryExW, LoadLibraryExW_Hook,
                                           &LoadLibraryExW_Original);
        } else {
            Wh_Log(L"kernelbase!LoadLibraryExW not found, ControlCenter.dll will not be discovered");
        }
    }

    return TRUE;
}

void Wh_ModAfterInit() {
    Wh_Log(L"Wh_ModAfterInit");
    if (g_unloading) return;

    if (g_discoveryState == 0) {
        // The DLL may have loaded after the check in Wh_ModInit but before
        // the LoadLibraryExW hook was armed.
        if (auto controlCenter = GetModuleHandleW(L"ControlCenter.dll")) {
            Wh_Log(L"ControlCenter.dll found in Wh_ModAfterInit");
            HookControlCenter(controlCenter, true);
        }
    }
}

void Wh_ModSettingsChanged() {
    Wh_Log(L"Settings changed");

    // Load on the UI thread, which is the one that reads g_settings.
    // The lock makes OnControlCenterDiscovered wait if Quick Settings opens right now.
    // RunOnUiThread takes the same lock, so it can't be used here.
    std::lock_guard<std::mutex> lock(g_queueMutex);
    if (g_unloading) return;
    bool queued = g_uiDispatcherQueue && g_uiDispatcherQueue.TryEnqueue([]() {
        if (g_unloading) return;
        LoadSettings();
        UpdateSessionExcluded();
        if (auto mtc = g_weakMtc.get()) {
            auto root = g_weakRoot.get();
            RestoreUI();
            // RestoreUI clears these; put them back so the rebuild can
            // find the native slider style/thumb size and so a later
            // settings change still works.
            g_weakMtc = winrt::make_weak(mtc);
            if (root) g_weakRoot = winrt::make_weak(root);
            SetupProgressBarUI(mtc);
        }
    });

    // Quick Settings wasn't opened yet, so nothing uses the settings.
    if (!queued) LoadSettings();
}

// Revokes the media handlers and releases the session objects.
static void ReleaseMediaState() {
    // Cancel an in-flight RequestAsync so its completion handler
    // fires now instead of after the DLL is unmapped.
    try {
        if (g_sessionManagerOp) g_sessionManagerOp.Cancel();
    } catch (...) {}
    g_sessionManagerOp = nullptr;
    g_seekOp = nullptr;

    try {
        if (g_currentSession) {
            if (g_timelineToken.value) g_currentSession.TimelinePropertiesChanged(g_timelineToken);
            if (g_playbackToken.value) g_currentSession.PlaybackInfoChanged(g_playbackToken);
        }
    } catch (...) {}
    g_timelineToken = {};
    g_playbackToken = {};
    g_currentSession = nullptr;

    try {
        if (g_sessionManager && g_sessionToken.value) {
            g_sessionManager.CurrentSessionChanged(g_sessionToken);
        }
    } catch (...) {}
    g_sessionToken = {};
    g_sessionManager = nullptr;
}

void Wh_ModBeforeUninit() {
    Wh_Log(L"BeforeUninit");

    winrt::Windows::System::DispatcherQueue uiQueue{nullptr};
    {
        std::lock_guard<std::mutex> lock(g_queueMutex);
        g_unloading = true;
        uiQueue = g_uiDispatcherQueue;
    }

    // Wait for a ControlCenter hook install running on another thread.
    // HookControlCenterInternal re-checks g_unloading under this lock.
    { std::lock_guard<std::mutex> lock(g_discoveryInstallMutex); }

    if (uiQueue) {
        HANDLE hDone = CreateEventW(nullptr, TRUE, FALSE, nullptr);

        auto teardown = [hDone]() {
            // Timer is thread-affine: stop and release it on the UI thread.
            try {
                if (g_updateTimer) g_updateTimer.Stop();
            } catch (...) {}
            g_updateTimer = nullptr;

            ReleaseMediaState();

            try {
                RestoreUI();
            } catch (...) {}

            if (hDone) SetEvent(hDone);
        };

        // Low priority: anything already queued at Low (setup retries,
        // delayed attach) runs before this, so nothing re-attaches after it.
        bool enqueued = uiQueue.TryEnqueue(
            winrt::Windows::System::DispatcherQueuePriority::Low, teardown);

        if (enqueued) {
            // No timeout: returning early would unmap code the lambda still runs.
            if (hDone) WaitForSingleObject(hDone, INFINITE);
        } else {
            // The UI thread is gone. The media objects aren't tied to it, so stop
            // their callbacks from here. XAML objects have to be left alone.
            ReleaseMediaState();
        }
        if (hDone) CloseHandle(hDone);
    }

    // The request was canceled above; wait for its completion handler to
    // finish before the mod can be unmapped.
    if (g_hSessionInitDone) {
        WaitForSingleObject(g_hSessionInitDone, INFINITE);
        CloseHandle(g_hSessionInitDone);
        g_hSessionInitDone = nullptr;
    }
}

void Wh_ModUninit() {
    Wh_Log(L"Uninit");
}

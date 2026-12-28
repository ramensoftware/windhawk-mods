// ==WindhawkMod==
// @id              universal-screen-edge-volume
// @name            Screen Edge Volume Scroll
// @description     Changes the Windows volume when the mouse wheel turns while the cursor touches a screen edge, or when the left Alt key is down. Raw Input identifies the wheel device: only a whitelisted mouse changes the volume, touchpad scroll never does
// @version         1.0.0
// @author          r4ndomico
// @github          https://github.com/r4ndomico
// @donateUrl       https://ko-fi.com/r4ndomico
// @include         windhawk.exe
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Screen Edge Volume Scroll

Changes the Windows volume with the mouse wheel when the cursor touches an outer edge of the screen, or anywhere while the left `Alt` key is down. A mouse with a free-spinning or vertical wheel becomes a volume knob, without AutoHotkey.

### Controls

| Cursor position | Modifier | Wheel direction | Action |
| :--- | :--- | :--- | :--- |
| Top, bottom, left or right screen edge | None | Up | Volume up |
| Top, bottom, left or right screen edge | None | Down | Volume down |
| Any position | Left `Alt` | Down (inverted by default) | Volume up |
| Any position | Left `Alt` | Up (inverted by default) | Volume down |

* With more than one monitor, only the outer edges count: an edge where the cursor can move to another monitor does not change the volume.
* At an edge, the wheel changes the volume instead of scrolling the window under the cursor (for example the scroll bar of a maximized window at the right edge, the tabs of a maximized browser at the top edge, the taskbar at the bottom edge). Turn off the edges that you do not want.
* `Alt` + wheel works at any position and takes the wheel from the application under the cursor while `Alt` is down. Turn off `Alt + Wheel: Volume` if an application of yours uses `Alt` + wheel.
* `Volume Rate Limit (ms)` is the minimum time between two volume steps, so a fast wheel does not send a long series of volume keys. Use 0 to disable the limit.
* One volume step for each wheel notch: a high-resolution wheel that sends several small steps per notch changes the volume once per notch.
* While an elevated window (Task Manager, an administrator terminal, Windhawk itself) is in front, Windows does not let the mod see or send input, so the edges do nothing there.

### Wheel device filter

* The mod uses Raw Input to find the device that sent each wheel event. Only a device in `Wheel Device Whitelist` changes the volume. The whitelist is a list of case-insensitive device path fragments separated by `;`. The default `*` accepts every mouse that is not a touchpad; `vid_32c2&pid_0066` accepts only that mouse.
* A touchpad (a device path with `touchpad`, `synaptics`, `elan`, `alps`, ...) and a device in `Wheel Device Blocklist` never change the volume. Their scroll goes to the application, as usual.
* `Wheel Device Blocklist` is empty by default. It is for a device whose scroll reaches the mod as a real wheel. Example: when a touchpad keyboard sends its scroll through a receiver that also serves a mouse (some Logitech Unifying setups without Logitech's software), `vid_046d&pid_c52b` blocks that receiver, and with it every device on it.
* A scroll that the mod cannot confirm within 25 ms goes to the application, so no scroll is lost. A confirmed scroll arrives a few milliseconds late, as injected input.
* Wheel events that software injects have no device (for example the touchpad scroll of a Logitech K400 Plus, the smooth scrolling of Logitech Options+, X-Mouse Button Control and similar tools). While the filter is on, the mod leaves them alone: they scroll at once and never change the volume.
* If Windows drops the Raw Input registration and the mod cannot register again, the wheel changes the volume without the filter; the mod tries again every 5 seconds while the wheel turns.
* The mod runs in its own Windhawk process, not in `explorer.exe`. Turn on the Windhawk mod log to see the device path of each wheel device and its verdict.

### Compared with Taskbar Volume Control

[Taskbar Volume Control](https://windhawk.net/mods/taskbar-volume-control) changes the volume when the wheel turns over the taskbar, or anywhere with a modifier key. This mod adds the top, left and right outer screen edges over any window, and a per-device filter: one mouse works as a volume knob while touchpads and other mice keep scrolling.

---

*Feito com carinho no Brasil/RJ* 🇧🇷

If this mod helps you, consider [buying me a coffee on Ko-fi](https://ko-fi.com/r4ndomico) ☕
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- edge_margin: 3
  $name: "Edge Margin (px)"
  $description: "Distance in pixels from the screen edge that counts as touching the edge (Default: 3)"
- enable_top: true
  $name: "Top Edge"
  $description: "Change the volume when the cursor touches the top edge"
- enable_bottom: true
  $name: "Bottom Edge"
  $description: "Change the volume when the cursor touches the bottom edge"
- enable_left: true
  $name: "Left Edge"
  $description: "Change the volume when the cursor touches the left edge"
- enable_right: true
  $name: "Right Edge"
  $description: "Change the volume when the cursor touches the right edge"
- steps_per_notch: 1
  $name: "Volume Steps per Wheel Notch"
  $description: "Number of volume keys sent for each wheel notch (Default: 1)"
- device_filter: true
  $name: "Wheel Device Filter (Raw Input)"
  $description: "Use Raw Input to identify the wheel device. Only a whitelisted device changes the volume; a touchpad or a blocklisted device never does, and its scroll goes to the application. Disable this option only if a real mouse is blocked by mistake"
- wheel_device_whitelist: "*"
  $name: "Wheel Device Whitelist (VID/PID)"
  $description: "Device path fragments separated by ; (case-insensitive) that may change the volume with the wheel. Default: * (every mouse that is not a touchpad). Example: vid_32c2&pid_0066"
- wheel_device_blocklist: ""
  $name: "Wheel Device Blocklist (VID/PID)"
  $description: "Device path fragments separated by ; (case-insensitive) that never change the volume, also when they match the whitelist. Default: empty. Example for the Logitech K400 Plus touchpad (and every device on its Unifying receiver): vid_046d&pid_c52b"
- alt_wheel_volume: true
  $name: "Alt + Wheel: Volume"
  $description: "Change the volume when the left Alt key is down and the mouse wheel turns, at any cursor position"
- alt_wheel_invert: true
  $name: "Invert Alt + Wheel Direction"
  $description: "Inverted (Default): the wheel down increases the volume and the wheel up decreases it. Disable this option to use the standard direction"
- volume_rate_limit_ms: 50
  $name: "Volume Rate Limit (ms)"
  $description: "Minimum time between two volume steps while the wheel turns fast (Default: 50). Use 0 to disable the limit"
*/
// ==/WindhawkModSettings==

#include <windhawk_utils.h>

#include <stdio.h>
#include <string.h>  // _wcsicmp
#include <wchar.h>   // wcsncpy, wcslen

#include <atomic>

static constexpr ULONG_PTR kReplayMarker = 0x5A4D4556;  // Marks our own re-injected wheel events.
static constexpr size_t kMaxPendingWheels = 16;
static constexpr ULONGLONG kPendingWheelTimeoutMs = 25;
static constexpr UINT_PTR kFlushTimerId = 1;
static constexpr UINT kFlushTimerIntervalMs = 10;
static constexpr int kMaxStepsPerNotch = 10;
static constexpr size_t kMaxDevicePathChars = 512;
static constexpr size_t kDeviceVerdictCacheSize = 8;
static constexpr int kRawBlindReplayLimit = 2;
static constexpr ULONGLONG kRawSilentMs = 1000;  // No WM_INPUT for this long: the registration is dead.
static constexpr UINT kMsgReloadSettings = WM_APP + 1;
static constexpr UINT kMsgRetryRawInput = WM_APP + 2;
static constexpr ULONGLONG kRawRetryIntervalMs = 5000;

static constexpr size_t kMaxPatternEntries = 8;
static constexpr size_t kMaxPatternChars = 96;

struct PatternList {
    bool acceptAll;  // '*' in the whitelist: every device that is not a touchpad.
    int count;
    WCHAR items[kMaxPatternEntries][kMaxPatternChars];
};

struct Settings {
    int edgeMargin = 3;
    bool enableTop = true;
    bool enableBottom = true;
    bool enableLeft = true;
    bool enableRight = true;
    int stepsPerNotch = 1;
    bool deviceFilter = true;
    bool altWheelVolume = true;
    bool altWheelInvert = true;
    DWORD volumeRateLimitMs = 50;
    PatternList whitelist = {};
    PatternList blocklist = {};
};

// Everything below runs on the worker thread: the settings load (a thread
// message), the low-level hook callback, the Raw Input window and its timer.
static Settings g_settings;

static HHOOK g_mouseHook = NULL;
static HANDLE g_hWorkerThread = NULL;
static DWORD g_workerThreadId = 0;
static HANDLE g_initEvent = NULL;
static std::atomic<bool> g_initOk{false};

static HWND g_rawHwnd = NULL;
static bool g_rawReady = false;
static bool g_rawClassRegistered = false;

struct PendingWheel {
    short hwDelta;
    short dir;        // Hardware direction. It matches the Raw Input message.
    short volumeDir;  // Volume direction after the Alt inversion rule.
    ULONGLONG tick;
};

struct DeviceVerdictCacheEntry {
    WCHAR path[kMaxDevicePathChars];
    int verdict;  // WheelDeviceVerdict of the device path.
};

static PendingWheel g_pendingWheels[kMaxPendingWheels] = {};
static size_t g_pendingHead = 0;
static size_t g_pendingCount = 0;

// The key is the device path, not the device handle: Windows reuses a Raw
// Input handle value for a different device after a re-enumeration.
static DeviceVerdictCacheEntry g_deviceVerdictCache[kDeviceVerdictCacheSize] = {};
static size_t g_deviceVerdictCacheCount = 0;

static ULONGLONG g_lastRawInputTick = 0;
static int g_rawBlindReplays = 0;  // Replays in a row with no WM_INPUT since the wheel was queued.
static ULONGLONG g_lastVolumeStepTick = 0;
static ULONGLONG g_lastRawRetryTick = 0;
static int g_wheelAccum = 0;      // wheel delta not yet turned into a volume step
static int g_wheelAccumDir = 0;   // volume direction of g_wheelAccum
static ULONGLONG g_wheelAccumTick = 0;   // when g_wheelAccum last grew
static const ULONGLONG kWheelAccumExpireMs = 400;

static int ClampInt(int v, int lo, int hi) {
    if (v < lo) return lo;
    if (v > hi) return hi;
    return v;
}

// ---------------------------------------------------------------------------
// Settings
// ---------------------------------------------------------------------------
// Splits a list of device path fragments separated by ';' into trimmed
// patterns. '*' sets acceptAll when allowStar is true and is ignored otherwise.
static void ParsePatternList(const WCHAR* text, bool allowStar, PatternList* out) {
    out->acceptAll = false;
    out->count = 0;
    if (!text) return;

    const WCHAR* p = text;
    while (*p && out->count < (int)kMaxPatternEntries) {
        const WCHAR* end = p;
        while (*end && *end != L';') ++end;

        size_t len = (size_t)(end - p);
        while (len > 0 && (*p == L' ' || *p == L'\t')) { ++p; --len; }
        while (len > 0 && (p[len - 1] == L' ' || p[len - 1] == L'\t')) --len;

        if (len == 1 && *p == L'*') {
            if (allowStar) out->acceptAll = true;
        } else if (len > 0) {
            if (len >= kMaxPatternChars) len = kMaxPatternChars - 1;
            wcsncpy(out->items[out->count], p, len);
            out->items[out->count][len] = L'\0';
            ++out->count;
        }
        p = *end ? end + 1 : end;
    }
}

static void LoadSettings() {
    Settings s;
    s.edgeMargin = ClampInt(Wh_GetIntSetting(L"edge_margin"), 0, 50);
    s.enableTop = Wh_GetIntSetting(L"enable_top") != 0;
    s.enableBottom = Wh_GetIntSetting(L"enable_bottom") != 0;
    s.enableLeft = Wh_GetIntSetting(L"enable_left") != 0;
    s.enableRight = Wh_GetIntSetting(L"enable_right") != 0;
    s.stepsPerNotch = ClampInt(Wh_GetIntSetting(L"steps_per_notch"), 1, kMaxStepsPerNotch);
    s.deviceFilter = Wh_GetIntSetting(L"device_filter") != 0;
    s.altWheelVolume = Wh_GetIntSetting(L"alt_wheel_volume") != 0;
    s.altWheelInvert = Wh_GetIntSetting(L"alt_wheel_invert") != 0;
    s.volumeRateLimitMs = (DWORD)ClampInt(Wh_GetIntSetting(L"volume_rate_limit_ms"), 0, 1000);

    auto whitelist = WindhawkUtils::StringSetting::make(L"wheel_device_whitelist");
    const WCHAR* whitelistText = whitelist.get();
    // An empty whitelist means the default, '*'.
    ParsePatternList(*whitelistText ? whitelistText : L"*", true, &s.whitelist);

    auto blocklist = WindhawkUtils::StringSetting::make(L"wheel_device_blocklist");
    ParsePatternList(blocklist.get(), false, &s.blocklist);

    g_settings = s;
    // A new whitelist or blocklist can change every verdict.
    g_deviceVerdictCacheCount = 0;

    Wh_Log(L"Settings loaded: margin=%d edges(t/b/l/r)=%d%d%d%d steps=%d deviceFilter=%d altWheel=%d invertAltWheel=%d rateLimit=%u whitelist=%d%s blocklist=%d",
           s.edgeMargin, (int)s.enableTop, (int)s.enableBottom,
           (int)s.enableLeft, (int)s.enableRight, s.stepsPerNotch,
           (int)s.deviceFilter, (int)s.altWheelVolume, (int)s.altWheelInvert,
           s.volumeRateLimitMs, s.whitelist.count, s.whitelist.acceptAll ? L"+*" : L"",
           s.blocklist.count);
}

// ---------------------------------------------------------------------------
// Screen edge detection
// ---------------------------------------------------------------------------
static bool NoMonitorAt(LONG x, LONG y) {
    POINT p = {x, y};
    return MonitorFromPoint(p, MONITOR_DEFAULTTONULL) == NULL;
}

// An edge counts only when no monitor continues past it, so the inner edges
// between monitors do not change the volume, and the outer edges of a smaller
// or offset monitor do.
static bool IsCursorAtEdge(POINT pt) {
    HMONITOR monitor = MonitorFromPoint(pt, MONITOR_DEFAULTTONEAREST);
    MONITORINFO mi = {};
    mi.cbSize = sizeof(mi);
    if (!monitor || !GetMonitorInfoW(monitor, &mi)) return false;

    const RECT& r = mi.rcMonitor;  // right and bottom are exclusive
    int margin = g_settings.edgeMargin;
    if (g_settings.enableRight && pt.x >= r.right - 1 - margin && NoMonitorAt(r.right, pt.y)) return true;
    if (g_settings.enableLeft && pt.x <= r.left + margin && NoMonitorAt(r.left - 1, pt.y)) return true;
    if (g_settings.enableTop && pt.y <= r.top + margin && NoMonitorAt(pt.x, r.top - 1)) return true;
    if (g_settings.enableBottom && pt.y >= r.bottom - 1 - margin && NoMonitorAt(pt.x, r.bottom)) return true;
    return false;
}

// ---------------------------------------------------------------------------
// Volume keys
// ---------------------------------------------------------------------------
static UINT SendVolumeStep(int dir) {
    WORD vk = dir > 0 ? VK_VOLUME_UP : VK_VOLUME_DOWN;
    int steps = ClampInt(g_settings.stepsPerNotch, 1, kMaxStepsPerNotch);
    UINT scanEx = MapVirtualKeyW(vk, MAPVK_VK_TO_VSC_EX);
    DWORD extended = (scanEx & 0xFF00) ? KEYEVENTF_EXTENDEDKEY : 0;

    INPUT inputs[kMaxStepsPerNotch * 2] = {};
    int count = 0;
    for (int i = 0; i < steps; ++i) {
        inputs[count].type = INPUT_KEYBOARD;
        inputs[count].ki.wVk = vk;
        inputs[count].ki.wScan = (WORD)(scanEx & 0xFF);
        inputs[count].ki.dwFlags = extended;
        ++count;

        inputs[count] = inputs[count - 1];
        inputs[count].ki.dwFlags = extended | KEYEVENTF_KEYUP;
        ++count;
    }
    return SendInput((UINT)count, inputs, sizeof(INPUT));
}

// The rate limit stops a fast wheel from moving the volume a long way at once.
static void VolumeStep(int dir) {
    ULONGLONG now = GetTickCount64();
    DWORD limit = g_settings.volumeRateLimitMs;
    if (limit > 0 && g_lastVolumeStepTick != 0 && now - g_lastVolumeStepTick < limit) {
        return;
    }
    g_lastVolumeStepTick = now;
    if (SendVolumeStep(dir) == 0) {
        Wh_Log(L"SendInput of the volume key failed (error=%lu)", GetLastError());
    }
}

// A high-resolution wheel or a touchpad sends several small deltas per notch:
// one volume step for each WHEEL_DELTA in the same direction. A part of a
// notch older than 400 ms is dropped, so each gesture counts on its own.
static void VolumeStepForDelta(short hwDelta, int volumeDir) {
    ULONGLONG now = GetTickCount64();
    if (volumeDir != g_wheelAccumDir || now - g_wheelAccumTick > kWheelAccumExpireMs) {
        g_wheelAccum = 0;
        g_wheelAccumDir = volumeDir;
    }
    g_wheelAccumTick = now;
    g_wheelAccum += hwDelta < 0 ? -(int)hwDelta : (int)hwDelta;
    while (g_wheelAccum >= WHEEL_DELTA) {
        g_wheelAccum -= WHEEL_DELTA;
        VolumeStep(volumeDir);
    }
}

// ---------------------------------------------------------------------------
// Wheel device filter (Raw Input)
// ---------------------------------------------------------------------------
static const WCHAR* const kTouchpadPatterns[] = {
    L"touchpad",
    L"touch pad",
    L"touch-pad",
    L"precision touch",
    L"synaptics",
    L"elan",
    L"alps",
    L"cirque",
    L"wacom",
    L"digitizer",
};

static bool ContainsCaseInsensitive(const WCHAR* haystack, const WCHAR* needle) {
    if (!haystack || !needle || !*needle) return false;

    size_t needleLen = wcslen(needle);
    size_t hayLen = wcslen(haystack);
    if (needleLen > hayLen) return false;

    for (size_t i = 0; i + needleLen <= hayLen; ++i) {
        size_t j = 0;
        for (; j < needleLen; ++j) {
            WCHAR a = haystack[i + j];
            WCHAR b = needle[j];
            if (a >= L'A' && a <= L'Z') a = (WCHAR)(a - L'A' + L'a');
            if (b >= L'A' && b <= L'Z') b = (WCHAR)(b - L'A' + L'a');
            if (a != b) break;
        }
        if (j == needleLen) return true;
    }
    return false;
}

static bool MatchesAny(const WCHAR* name, const PatternList& list) {
    for (int i = 0; i < list.count; ++i) {
        if (ContainsCaseInsensitive(name, list.items[i])) return true;
    }
    return false;
}

static bool GetRawDeviceName(HANDLE hDevice, WCHAR* outName, size_t outChars) {
    if (!hDevice || !outName || outChars == 0) return false;

    UINT chars = 0;
    if (GetRawInputDeviceInfoW(hDevice, RIDI_DEVICENAME, NULL, &chars) == (UINT)-1 || chars == 0) {
        return false;
    }
    if (chars > outChars) return false;
    if (GetRawInputDeviceInfoW(hDevice, RIDI_DEVICENAME, outName, &chars) == (UINT)-1) {
        return false;
    }
    outName[outChars - 1] = L'\0';
    return true;
}

enum class WheelDeviceVerdict {
    Allowed,         // In the whitelist: the wheel changes the volume.
    Touchpad,        // A touchpad pattern matched: the scroll is replayed.
    Blocked,         // In the blocklist: the scroll is replayed.
    NotWhitelisted,  // Not in the whitelist: the scroll is replayed.
};

static WheelDeviceVerdict ClassifyWheelDeviceName(const WCHAR* name) {
    if (!name || !*name) return WheelDeviceVerdict::NotWhitelisted;
    if (MatchesAny(name, g_settings.blocklist)) return WheelDeviceVerdict::Blocked;

    for (size_t i = 0; i < ARRAYSIZE(kTouchpadPatterns); ++i) {
        if (ContainsCaseInsensitive(name, kTouchpadPatterns[i])) {
            return WheelDeviceVerdict::Touchpad;
        }
    }

    if (g_settings.whitelist.acceptAll || MatchesAny(name, g_settings.whitelist)) {
        return WheelDeviceVerdict::Allowed;
    }
    return WheelDeviceVerdict::NotWhitelisted;
}

static const WCHAR* WheelDeviceVerdictText(WheelDeviceVerdict verdict) {
    switch (verdict) {
        case WheelDeviceVerdict::Allowed:
            return L"whitelisted (volume)";
        case WheelDeviceVerdict::Touchpad:
            return L"touchpad (scroll)";
        case WheelDeviceVerdict::Blocked:
            return L"blocklisted (scroll)";
        default:
            return L"not in the whitelist (scroll)";
    }
}

// A device path that cannot be read (the device is in a re-enumeration) gives
// no verdict to cache: that wheel is replayed and the device is classified
// again at its next wheel event.
static WheelDeviceVerdict ClassifyWheelDeviceHandle(HANDLE hDevice) {
    WCHAR name[kMaxDevicePathChars] = {};
    if (!GetRawDeviceName(hDevice, name, ARRAYSIZE(name))) {
        return WheelDeviceVerdict::NotWhitelisted;
    }

    for (size_t i = 0; i < g_deviceVerdictCacheCount; ++i) {
        if (_wcsicmp(g_deviceVerdictCache[i].path, name) == 0) {
            return (WheelDeviceVerdict)g_deviceVerdictCache[i].verdict;
        }
    }

    WheelDeviceVerdict verdict = ClassifyWheelDeviceName(name);
    if (g_deviceVerdictCacheCount < kDeviceVerdictCacheSize) {
        DeviceVerdictCacheEntry& entry = g_deviceVerdictCache[g_deviceVerdictCacheCount];
        wcsncpy(entry.path, name, kMaxDevicePathChars - 1);
        entry.path[kMaxDevicePathChars - 1] = L'\0';
        entry.verdict = (int)verdict;
        ++g_deviceVerdictCacheCount;
    }

    Wh_Log(L"Wheel device %s: %s", name, WheelDeviceVerdictText(verdict));
    return verdict;
}

// ---------------------------------------------------------------------------
// Pending wheel queue (the hook consumed the wheel, Raw Input confirms the source)
// ---------------------------------------------------------------------------
// The flush timer runs only while the queue holds a wheel.
static void StopFlushTimerIfIdle() {
    if (g_pendingCount == 0 && g_rawHwnd) KillTimer(g_rawHwnd, kFlushTimerId);
}

static bool QueuePendingWheel(short hwDelta, short dir, short volumeDir) {
    if (g_pendingCount >= kMaxPendingWheels) return false;
    if (g_pendingCount == 0 && !SetTimer(g_rawHwnd, kFlushTimerId, kFlushTimerIntervalMs, NULL)) {
        return false;  // Without the timer, a wheel with no confirmation would be lost.
    }
    PendingWheel& slot = g_pendingWheels[(g_pendingHead + g_pendingCount) % kMaxPendingWheels];
    slot.hwDelta = hwDelta;
    slot.dir = dir;
    slot.volumeDir = volumeDir;
    slot.tick = GetTickCount64();
    ++g_pendingCount;
    return true;
}

// Removes the oldest pending wheel with the same direction.
static bool PopPendingWheel(short dir, PendingWheel& out) {
    for (size_t offset = 0; offset < g_pendingCount; ++offset) {
        size_t index = (g_pendingHead + offset) % kMaxPendingWheels;
        if (g_pendingWheels[index].dir != dir) continue;

        out = g_pendingWheels[index];
        for (size_t k = offset; k + 1 < g_pendingCount; ++k) {
            size_t cur = (g_pendingHead + k) % kMaxPendingWheels;
            size_t next = (g_pendingHead + k + 1) % kMaxPendingWheels;
            g_pendingWheels[cur] = g_pendingWheels[next];
        }
        --g_pendingCount;
        StopFlushTimerIfIdle();
        return true;
    }
    return false;
}

static void ReplayWheelDelta(short delta) {
    if (delta == 0) return;
    INPUT input = {};
    input.type = INPUT_MOUSE;
    input.mi.dwFlags = MOUSEEVENTF_WHEEL;
    input.mi.mouseData = (DWORD)(int)delta;
    input.mi.dwExtraInfo = kReplayMarker;
    SendInput(1, &input, sizeof(input));
}

static void ReplayHeadWheel() {
    ReplayWheelDelta(g_pendingWheels[g_pendingHead].hwDelta);
    g_pendingHead = (g_pendingHead + 1) % kMaxPendingWheels;
    --g_pendingCount;
}

static bool RegisterRawInputTarget(const WCHAR* reason);

// A pending wheel that gets no Raw Input confirmation is sent to the
// application again, so no scroll is lost.
static void FlushStalePendingWheels() {
    ULONGLONG now = GetTickCount64();
    bool registerAgain = false;

    while (g_pendingCount > 0 && now - g_pendingWheels[g_pendingHead].tick >= kPendingWheelTimeoutMs) {
        // A registered window receives WM_INPUT for every mouse input, also
        // for each move. A window that was silent for kRawSilentMs lost its
        // registration (a desktop switch or a device re-enumeration can drop
        // it). After kRawBlindReplayLimit such replays in a row, the mod
        // registers the window again.
        if (g_lastRawInputTick == 0 || now - g_lastRawInputTick > kRawSilentMs) {
            if (++g_rawBlindReplays >= kRawBlindReplayLimit) {
                g_rawBlindReplays = 0;
                registerAgain = true;
            }
        } else {
            g_rawBlindReplays = 0;
        }
        ReplayHeadWheel();
    }

    if (registerAgain && !RegisterRawInputTarget(L"watchdog")) {
        // As at the start: without Raw Input, the wheel changes the volume
        // without the device filter. A settings change, or the wheel itself
        // (at most every 5 s, from ConsumeWheel), tries again.
        g_rawReady = false;
        while (g_pendingCount > 0) ReplayHeadWheel();
    }
    StopFlushTimerIfIdle();
}

static void HandleRawWheel(HANDLE hDevice, short dir) {
    // A synthetic wheel event (SendInput, including the replay of this mod)
    // has no device handle. It confirms no device, so the pending wheel stays
    // and the timer replays it after the timeout.
    if (!hDevice) return;

    PendingWheel pending = {};
    if (!PopPendingWheel(dir, pending)) return;  // A wheel event that the hook did not consume.

    if (ClassifyWheelDeviceHandle(hDevice) != WheelDeviceVerdict::Allowed) {
        ReplayWheelDelta(pending.hwDelta);
        return;
    }
    VolumeStepForDelta(pending.hwDelta, pending.volumeDir);
}

static void HandleRawInputMessage(HRAWINPUT hRaw) {
    if (!hRaw) return;

    UINT size = 0;
    if (GetRawInputData(hRaw, RID_INPUT, NULL, &size, sizeof(RAWINPUTHEADER)) != 0) return;
    if (size == 0 || size > 512) return;

    alignas(8) BYTE buffer[512] = {};
    UINT read = GetRawInputData(hRaw, RID_INPUT, buffer, &size, sizeof(RAWINPUTHEADER));
    if (read == 0 || read == (UINT)-1) return;

    RAWINPUT* raw = reinterpret_cast<RAWINPUT*>(buffer);
    if (raw->header.dwType != RIM_TYPEMOUSE) return;

    const RAWMOUSE& mouse = raw->data.mouse;
    if ((mouse.usButtonFlags & RI_MOUSE_WHEEL) == 0) return;

    short delta = (short)mouse.usButtonData;
    if (delta == 0) return;

    HandleRawWheel(raw->header.hDevice, delta > 0 ? (short)1 : (short)-1);
}

// ---------------------------------------------------------------------------
// Raw Input window
// ---------------------------------------------------------------------------
static LRESULT CALLBACK RawInputWndProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    if (msg == WM_INPUT) {
        g_lastRawInputTick = GetTickCount64();
        HandleRawInputMessage((HRAWINPUT)lParam);
        // DefWindowProc frees the raw input data.
        return DefWindowProcW(hwnd, msg, wParam, lParam);
    }
    if (msg == WM_TIMER && wParam == kFlushTimerId) {
        FlushStalePendingWheels();
        return 0;
    }
    return DefWindowProcW(hwnd, msg, wParam, lParam);
}

static const WCHAR* const kRawWindowClass = L"WindhawkScreenEdgeVolumeRaw";

// The class belongs to the mod image. Windows does not unregister the classes
// of a DLL when the DLL unloads, so the worker unregisters it at the end. A
// class that is already registered would point into an image that is gone,
// so a failed registration is an init failure.
extern "C" IMAGE_DOS_HEADER __ImageBase;

static bool RegisterRawWindowClass() {
    WNDCLASSEXW wc = {};
    wc.cbSize = sizeof(wc);
    wc.lpfnWndProc = RawInputWndProc;
    wc.hInstance = (HINSTANCE)&__ImageBase;
    wc.lpszClassName = kRawWindowClass;
    if (!RegisterClassExW(&wc)) {
        Wh_Log(L"RegisterClassEx failed (error=%lu)", GetLastError());
        return false;
    }
    g_rawClassRegistered = true;
    return true;
}

// Registers the message-only window for the mouse usage. The mod runs in its
// own process, so no other component shares this registration.
static bool RegisterRawInputTarget(const WCHAR* reason) {
    if (!g_rawHwnd) return false;

    RAWINPUTDEVICE rid = {};
    rid.usUsagePage = 0x01;  // Generic Desktop Controls
    rid.usUsage = 0x02;      // Mouse
    rid.dwFlags = RIDEV_INPUTSINK;
    rid.hwndTarget = g_rawHwnd;
    if (!RegisterRawInputDevices(&rid, 1, sizeof(rid))) {
        Wh_Log(L"RegisterRawInputDevices failed (%s, error=%lu)", reason, GetLastError());
        return false;
    }

    Wh_Log(L"Raw Input registration active (%s)", reason);
    g_lastRawInputTick = 0;
    g_rawBlindReplays = 0;
    g_rawReady = true;
    return true;
}

static void CreateRawInputWindow() {
    g_rawHwnd = CreateWindowExW(0, kRawWindowClass, L"", 0, 0, 0, 0, 0,
                                HWND_MESSAGE, NULL, (HINSTANCE)&__ImageBase, NULL);
    if (!g_rawHwnd) {
        Wh_Log(L"CreateWindowEx of the Raw Input window failed (error=%lu)", GetLastError());
        return;
    }
    RegisterRawInputTarget(L"init");
}

static void DestroyRawInputWindow() {
    g_rawReady = false;
    if (g_rawHwnd) {
        KillTimer(g_rawHwnd, kFlushTimerId);
        RAWINPUTDEVICE rid = {};
        rid.usUsagePage = 0x01;
        rid.usUsage = 0x02;
        rid.dwFlags = RIDEV_REMOVE;
        rid.hwndTarget = NULL;
        RegisterRawInputDevices(&rid, 1, sizeof(rid));
        DestroyWindow(g_rawHwnd);
        g_rawHwnd = NULL;
    }
    if (g_rawClassRegistered) {
        UnregisterClassW(kRawWindowClass, (HINSTANCE)&__ImageBase);
        g_rawClassRegistered = false;
    }
    g_pendingHead = 0;
    g_pendingCount = 0;
}

// ---------------------------------------------------------------------------
// Low-level mouse hook (WH_MOUSE_LL)
// ---------------------------------------------------------------------------
// The callback must stay short: Windows removes a low-level hook that takes
// longer than LowLevelHooksTimeout. With the device filter, the hook queues the
// wheel and the Raw Input confirmation sends the volume step or replays the
// scroll. Without the filter, the volume step runs at once.
static LRESULT ConsumeWheel(short hwDelta, short dir, short volumeDir) {
    if (g_settings.deviceFilter && g_rawReady && QueuePendingWheel(hwDelta, dir, volumeDir)) {
        return 1;
    }
    if (g_settings.deviceFilter && !g_rawReady && g_rawHwnd) {
        // The registration was lost: ask the worker loop to try again, at
        // most every kRawRetryIntervalMs (not from inside the hook).
        ULONGLONG now = GetTickCount64();
        if (now - g_lastRawRetryTick >= kRawRetryIntervalMs) {
            g_lastRawRetryTick = now;
            PostThreadMessageW(GetCurrentThreadId(), kMsgRetryRawInput, 0, 0);
        }
    }
    VolumeStepForDelta(hwDelta, volumeDir);
    return 1;
}

static LRESULT CALLBACK LowLevelMouseProc(int nCode, WPARAM wParam, LPARAM lParam) {
    if (nCode == HC_ACTION && wParam == WM_MOUSEWHEEL) {
        MSLLHOOKSTRUCT* pMouse = reinterpret_cast<MSLLHOOKSTRUCT*>(lParam);

        // Our own replayed scroll events go through without changes.
        if (pMouse->dwExtraInfo == kReplayMarker) {
            return CallNextHookEx(g_mouseHook, nCode, wParam, lParam);
        }

        // An injected wheel event has no device, so Raw Input can never confirm
        // it. With the filter on, it goes on at once: holding it would only
        // delay it, and another program that injects wheels again (a touchpad
        // driver, a smooth-scrolling tool) could answer every replay.
        bool injected = (pMouse->flags & LLMHF_INJECTED) != 0;
        if (injected && g_settings.deviceFilter && g_rawReady) {
            return CallNextHookEx(g_mouseHook, nCode, wParam, lParam);
        }

        short hwDelta = (short)GET_WHEEL_DELTA_WPARAM((WPARAM)pMouse->mouseData);
        if (hwDelta != 0) {
            short dir = hwDelta > 0 ? (short)1 : (short)-1;

            // Left Alt with the wheel: volume at any cursor position. Without
            // Alt + Wheel: Volume, Alt is ignored and the edge decides.
            if (g_settings.altWheelVolume && (GetAsyncKeyState(VK_LMENU) & 0x8000)) {
                short volumeDir = g_settings.altWheelInvert ? (short)-dir : dir;
                return ConsumeWheel(hwDelta, dir, volumeDir);
            }
            if (IsCursorAtEdge(pMouse->pt)) {
                return ConsumeWheel(hwDelta, dir, dir);
            }
        }
    }
    return CallNextHookEx(g_mouseHook, nCode, wParam, lParam);
}

// ---------------------------------------------------------------------------
// Worker thread
// ---------------------------------------------------------------------------
static DWORD WINAPI WorkerThreadProc(LPVOID lpParam) {
    (void)lpParam;

    // Create the message queue before the Windhawk thread can post to it.
    MSG msg;
    PeekMessageW(&msg, NULL, WM_USER, WM_USER, PM_NOREMOVE);

    LoadSettings();

    if (!RegisterRawWindowClass()) {
        SetEvent(g_initEvent);
        return 1;
    }
    CreateRawInputWindow();

    g_mouseHook = SetWindowsHookExW(WH_MOUSE_LL, LowLevelMouseProc, (HINSTANCE)&__ImageBase, 0);
    if (!g_mouseHook) {
        Wh_Log(L"SetWindowsHookEx(WH_MOUSE_LL) failed (error=%lu)", GetLastError());
        DestroyRawInputWindow();
        SetEvent(g_initEvent);
        return 1;
    }
    Wh_Log(L"Hook active, device filter %s", g_rawReady ? L"active" : L"unavailable");

    g_initOk.store(true);
    SetEvent(g_initEvent);

    while (GetMessageW(&msg, NULL, 0, 0) > 0) {
        if (msg.hwnd == NULL && msg.message == kMsgReloadSettings) {
            LoadSettings();
            if (!g_rawReady) RegisterRawInputTarget(L"settings");
            continue;
        }
        if (msg.hwnd == NULL && msg.message == kMsgRetryRawInput) {
            if (!g_rawReady) RegisterRawInputTarget(L"retry");
            continue;
        }
        TranslateMessage(&msg);
        DispatchMessageW(&msg);
    }

    UnhookWindowsHookEx(g_mouseHook);
    g_mouseHook = NULL;
    DestroyRawInputWindow();
    return 0;
}

// ---------------------------------------------------------------------------
// Tool mod callbacks (the mod runs in its own windhawk.exe process)
// ---------------------------------------------------------------------------
BOOL WhTool_ModInit() {
    g_initEvent = CreateEventW(NULL, TRUE, FALSE, NULL);
    if (!g_initEvent) {
        Wh_Log(L"CreateEvent failed (error=%lu)", GetLastError());
        return FALSE;
    }

    g_hWorkerThread = CreateThread(NULL, 0, WorkerThreadProc, NULL, 0, &g_workerThreadId);
    if (!g_hWorkerThread) {
        Wh_Log(L"CreateThread failed (error=%lu)", GetLastError());
        CloseHandle(g_initEvent);
        g_initEvent = NULL;
        return FALSE;
    }

    // Every path of the worker signals the event, and the worker never waits
    // on this thread.
    HANDLE waitHandles[] = {g_initEvent, g_hWorkerThread};
    WaitForMultipleObjects(2, waitHandles, FALSE, INFINITE);
    CloseHandle(g_initEvent);
    g_initEvent = NULL;

    if (!g_initOk.load()) {
        // The worker returns right after it signals; wait until it is gone.
        WaitForSingleObject(g_hWorkerThread, INFINITE);
        CloseHandle(g_hWorkerThread);
        g_hWorkerThread = NULL;
        g_workerThreadId = 0;
        return FALSE;
    }
    return TRUE;
}

void WhTool_ModSettingsChanged() {
    if (g_workerThreadId) PostThreadMessageW(g_workerThreadId, kMsgReloadSettings, 0, 0);
}

void WhTool_ModUninit() {
    if (g_hWorkerThread) {
        PostThreadMessageW(g_workerThreadId, WM_QUIT, 0, 0);
        WaitForSingleObject(g_hWorkerThread, INFINITE);
        CloseHandle(g_hWorkerThread);
        g_hWorkerThread = NULL;
        g_workerThreadId = 0;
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

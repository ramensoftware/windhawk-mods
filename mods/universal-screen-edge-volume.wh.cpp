// ==WindhawkMod==
// @id              universal-screen-edge-volume
// @name            Screen Edge Volume Scroll
// @description     Changes the Windows volume when the mouse wheel turns while the cursor touches a screen edge, or when the left Alt key is down. Raw Input identifies the wheel device: only a whitelisted mouse changes the volume, touchpad scroll never does
// @version         1.0.0
// @author          r4ndomico
// @github          https://github.com/r4ndomico
// @donateUrl       https://ko-fi.com/r4ndomico
// @include         explorer.exe
// @compilerOptions -luser32
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Screen Edge Volume Scroll

Changes the Windows volume when the mouse wheel turns while the cursor touches an edge of the screen. The mod runs in `explorer.exe`, without AutoHotkey.

### Controls

| Cursor position | Modifier | Wheel direction | Action |
| :--- | :--- | :--- | :--- |
| Top, bottom, left or right screen edge | None | Up | Volume up |
| Top, bottom, left or right screen edge | None | Down | Volume down |
| Any position | Left `Alt` | Down (inverted by default) | Volume up |
| Any position | Left `Alt` | Up (inverted by default) | Volume down |

* The `Alt + Wheel` direction is inverted by default (`Invert Alt + Wheel Direction`), so the wheel down increases the volume and the wheel up decreases it. Disable the setting to use the standard direction.
* The `Volume Rate Limit (ms)` setting is the minimum time between two volume steps (Default: 50 ms). It stops a fast wheel from sending a long series of volume keys. Use 0 to disable the limit.

### Wheel Device Filter (Raw Input)

* The mod identifies the device that sent each wheel event with Raw Input (`RIDEV_INPUTSINK`).
* The mod changes the volume only for a **whitelisted** device. The whitelist (`Wheel Device Whitelist`) is a list of case-insensitive device path fragments separated by `;`. The default is `*`: every mouse that is not a touchpad. A list such as `vid_32c2&pid_0066` limits the volume to that mouse.
* Any other wheel device does not change the volume: the mod sends the scroll to the foreground application again. This includes the touchpad of the Logitech K400 Plus (`vid_046d&pid_c52b`), so the touchpad keeps its normal scroll.
* A touchpad pattern (`touchpad`, `synaptics`, `elan`, ...) always blocks the volume, also when it matches the whitelist.
* The mod waits 25 ms for the Raw Input confirmation. If no confirmation arrives, the mod sends the scroll to the foreground application again, so no scroll is lost.

### Device Verdict Cache

* The mod caches the device verdict by the **device path**, not by the device handle. A Raw Input handle value can point to a different device after a re-enumeration, so a verdict that is stored for the handle can block the wrong device for the rest of the mod lifetime.
* A classification that cannot read the device path (the device is in a re-enumeration) is not cached: the mod blocks the wheel of that event only and classifies the device again at the next wheel event.
* A settings change drops the cache, so a new `Wheel Device Whitelist` applies at the next wheel event.
* A synthetic wheel event (issued by `SendInput`, with no device handle) is not a device confirmation. The mod ignores it; the pending wheel expires through the 25 ms timeout.

### Notes

* The window procedure of the Raw Input window passes `WM_INPUT` to `DefWindowProcW`, so Windows frees the raw input data.
* When the hook consumes two wheel events in a row and no `WM_INPUT` arrived since the mod queued them, the mod registers the Raw Input window again (`RegisterRawInputDevices`). The registration of a window can be lost after a desktop switch, a UAC prompt or a device re-enumeration.
* With `Log Debug Messages` on, the mod writes the settings, the Raw Input registration, the device verdict, the volume step and a heartbeat with the activity counters (hook wheels, `WM_INPUT` messages, Raw Input wheels, volume steps, replays) to `screen-edge-volume-trace.log` in the TEMP folder of the user. The heartbeat shows which part of the chain stopped when the volume stops.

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
- ignore_touchpad_wheel: true
  $name: "Wheel Device Filter (Raw Input)"
  $description: "Use Raw Input to identify the wheel device. Only a whitelisted device changes the volume and a touchpad never does; a blocked scroll goes to the application again. Disable this option only if a real mouse is blocked by mistake"
- wheel_device_whitelist: "*"
  $name: "Wheel Device Whitelist (VID/PID)"
  $description: "Device path fragments separated by ; (case-insensitive) that may change the volume with the wheel. Default: * (every mouse that is not a touchpad). Example: vid_32c2&pid_0066"
- alt_wheel_volume: true
  $name: "Alt + Wheel: Volume"
  $description: "Change the volume when the left Alt key is down and the mouse wheel turns, at any cursor position"
- alt_wheel_invert: true
  $name: "Invert Alt + Wheel Direction"
  $description: "Inverted (Default): the wheel down increases the volume and the wheel up decreases it. Disable this option to use the standard direction"
- volume_rate_limit_ms: 50
  $name: "Volume Rate Limit (ms)"
  $description: "Minimum time between two volume steps while the wheel turns fast (Default: 50). Use 0 to disable the limit"
- log_debug: false
  $name: "Log Debug Messages"
  $description: "Write each edge decision, device classification and a heartbeat with the activity counters to the Windhawk mod log and to screen-edge-volume-trace.log in the TEMP folder of the user"
*/
// ==/WindhawkModSettings==

#include <windows.h>
#include <atomic>
#include <cstdarg>   // va_list, va_start, va_end (Trace)
#include <string.h>  // _wcsicmp
#include <wchar.h>   // wcsncpy, wcscat, wcslen

static constexpr ULONG_PTR kReplayMarker = 0x5A4D4556;  // Marks our own re-injected wheel events.
static constexpr size_t kMaxPendingWheels = 16;
static constexpr ULONGLONG kPendingWheelTimeoutMs = 25;
static constexpr UINT kFlushTimerIntervalMs = 10;
static constexpr int kMaxStepsPerNotch = 10;
static constexpr size_t kMaxDevicePathChars = 512;
static constexpr size_t kDeviceVerdictCacheSize = 8;
static constexpr ULONGLONG kHeartbeatIntervalMs = 5000;
static constexpr int kRawBlindReplayLimit = 2;
static constexpr ULONGLONG kRawSilentMs = 1000;  // No WM_INPUT for this long: the registration is dead.

struct Settings {
    int edgeMargin = 3;
    bool enableTop = true;
    bool enableBottom = true;
    bool enableLeft = true;
    bool enableRight = true;
    int stepsPerNotch = 1;
    bool ignoreTouchpadWheel = true;
    bool altWheelVolume = true;
    bool altWheelInvert = true;
    DWORD volumeRateLimitMs = 50;
    bool logDebug = false;
};

// g_settings is the worker thread copy: only the worker thread reads and writes
// it. LoadSettings() runs on the Windhawk thread; it publishes
// g_publishedSettings under g_settingsLock and then increases
// g_settingsGeneration. The worker thread calls SyncSettings() and copies the
// new values. A new generation also drops the device verdict cache, because a
// new whitelist can change every verdict.
static Settings g_settings;
static Settings g_publishedSettings;
static SRWLOCK g_settingsLock = SRWLOCK_INIT;
static std::atomic<ULONG> g_settingsGeneration{0};
static ULONG g_workerSettingsGeneration = 0;

// ---------------------------------------------------------------------------
// Trace File
//
// The Windhawk mod log is visible only in the Windhawk user interface, and the
// mod log needs the Windhawk mod logging switch. The trace file is the second
// channel: when Log Debug Messages is on, the mod writes the settings, the hook
// and Raw Input decisions and a heartbeat with the activity counters to
// screen-edge-volume-trace.log in the TEMP folder of the user. The heartbeat
// shows which part of the chain stopped when the volume stops: the hook, the
// Raw Input message, the device verdict or the volume step.
// ---------------------------------------------------------------------------
static WCHAR g_tracePath[MAX_PATH] = {};
static std::atomic<bool> g_traceEnabled{false};

static void InitTracePath() {
    g_tracePath[0] = L'\0';
    WCHAR dir[MAX_PATH] = {};
    DWORD len = GetTempPathW(ARRAYSIZE(dir), dir);
    if (len == 0 || len >= ARRAYSIZE(dir)) return;
    wsprintfW(g_tracePath, L"%sscreen-edge-volume-trace.log", dir);
}

static void Trace(const WCHAR* format, ...) {
    if (!g_traceEnabled.load() || !g_tracePath[0]) return;

    WCHAR text[448] = {};
    va_list args;
    va_start(args, format);
    wvsprintfW(text, format, args);
    va_end(args);

    WCHAR line[512] = {};
    wsprintfW(line, L"[pid %lu t %lu] %s\r\n", GetCurrentProcessId(),
              (DWORD)GetTickCount64(), text);

    HANDLE hFile = CreateFileW(g_tracePath, FILE_APPEND_DATA,
                               FILE_SHARE_READ | FILE_SHARE_WRITE, NULL,
                               OPEN_ALWAYS, FILE_ATTRIBUTE_NORMAL, NULL);
    if (hFile == INVALID_HANDLE_VALUE) return;

    DWORD written = 0;
    WriteFile(hFile, line, (DWORD)(lstrlenW(line) * sizeof(WCHAR)), &written, NULL);
    CloseHandle(hFile);
}

// ---------------------------------------------------------------------------
// Wheel Device Whitelist
//
// Only a whitelisted wheel device changes the volume. The setting is a list of
// device path fragments separated by ';'. The setting is missing in an install
// that is older than version 1.2.0, so an empty value uses the compiled
// default. The value '*' accepts every mouse that is not a touchpad.
// ---------------------------------------------------------------------------
static const WCHAR* const kDefaultWheelWhitelist = L"*";  // every mouse that is not a touchpad
static const size_t kMaxWhitelistEntries = 8;
static const size_t kMaxWhitelistChars = 96;

struct WheelWhitelist {
    bool acceptAll;
    int count;
    WCHAR items[kMaxWhitelistEntries][kMaxWhitelistChars];
};

static SRWLOCK g_whitelistLock = SRWLOCK_INIT;
static WheelWhitelist g_whitelist = {};

// Splits the whitelist text into trimmed patterns. Runs on the thread that
// loads the settings; the result is published under g_whitelistLock.
static void ParseWheelWhitelist(const WCHAR* text, WheelWhitelist* out) {
    out->acceptAll = false;
    out->count = 0;
    if (!text || !*text) text = kDefaultWheelWhitelist;

    const WCHAR* p = text;
    while (*p && out->count < (int)kMaxWhitelistEntries) {
        const WCHAR* end = p;
        while (*end && *end != L';') ++end;

        size_t len = (size_t)(end - p);
        while (len > 0 && (*p == L' ' || *p == L'\t')) { ++p; --len; }
        while (len > 0 && (p[len - 1] == L' ' || p[len - 1] == L'\t')) --len;

        if (len > 0) {
            if (len == 1 && *p == L'*') {
                out->acceptAll = true;
            } else {
                if (len >= kMaxWhitelistChars) len = kMaxWhitelistChars - 1;
                wcsncpy(out->items[out->count], p, len);
                out->items[out->count][len] = L'\0';
                ++out->count;
            }
        }
        p = *end ? end + 1 : end;
    }
}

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

static HHOOK g_mouseHook = NULL;
static HANDLE g_hWorkerThread = NULL;
static DWORD g_workerThreadId = 0;
static HANDLE g_initEvent = NULL;
static std::atomic<bool> g_initOk{false};

static HWND g_rawHwnd = NULL;
static std::atomic<bool> g_rawReady{false};

// Worker thread state. Only the worker thread reads and writes these fields.
static PendingWheel g_pendingWheels[kMaxPendingWheels] = {};
static size_t g_pendingHead = 0;
static size_t g_pendingCount = 0;

// Verdict cache of the worker thread. The key is the device path, not the
// device handle: Windows reuses a Raw Input handle value for a different
// device after a re-enumeration.
static DeviceVerdictCacheEntry g_deviceVerdictCache[kDeviceVerdictCacheSize] = {};
static size_t g_deviceVerdictCacheCount = 0;

// Activity counters of the worker thread for the trace heartbeat. They show
// which part of the chain stopped when the volume stops: the hook consumes
// wheel events (g_hookWheels), the Raw Input window receives WM_INPUT
// (g_rawInputMessages, g_lastRawInputTick) and wheel messages (g_rawWheels),
// the mod sends volume steps (g_volumeSteps) and replays (g_replays).
static ULONG g_hookWheels = 0;
static ULONG g_rawInputMessages = 0;
static ULONG g_rawWheels = 0;
static ULONG g_volumeSteps = 0;
static ULONG g_replays = 0;
static ULONGLONG g_lastRawInputTick = 0;
static ULONGLONG g_lastHeartbeatTick = 0;
static int g_rawBlindReplays = 0;  // Replays in a row with no WM_INPUT since the wheel was queued.

static int ClampInt(int v, int lo, int hi) {
    if (v < lo) return lo;
    if (v > hi) return hi;
    return v;
}

static void LoadSettings() {
    Settings s;
    s.edgeMargin = ClampInt(Wh_GetIntSetting(L"edge_margin"), 0, 50);
    s.enableTop = Wh_GetIntSetting(L"enable_top") != 0;
    s.enableBottom = Wh_GetIntSetting(L"enable_bottom") != 0;
    s.enableLeft = Wh_GetIntSetting(L"enable_left") != 0;
    s.enableRight = Wh_GetIntSetting(L"enable_right") != 0;
    s.stepsPerNotch = ClampInt(Wh_GetIntSetting(L"steps_per_notch"), 1, kMaxStepsPerNotch);
    s.ignoreTouchpadWheel = Wh_GetIntSetting(L"ignore_touchpad_wheel") != 0;
    s.altWheelVolume = Wh_GetIntSetting(L"alt_wheel_volume") != 0;
    s.altWheelInvert = Wh_GetIntSetting(L"alt_wheel_invert") != 0;
    s.volumeRateLimitMs = (DWORD)ClampInt(Wh_GetIntSetting(L"volume_rate_limit_ms"), 0, 1000);
    s.logDebug = Wh_GetIntSetting(L"log_debug") != 0;

    // The whitelist is a string setting. An install that predates the setting
    // returns an empty string, and ParseWheelWhitelist() then uses the default.
    PCWSTR pWhitelist = Wh_GetStringSetting(L"wheel_device_whitelist");
    WheelWhitelist parsed = {};
    ParseWheelWhitelist(pWhitelist, &parsed);
    WCHAR whitelistLog[kMaxWhitelistEntries * (kMaxWhitelistChars + 2) + 4] = L"";
    for (int i = 0; i < parsed.count; ++i) {
        if (i > 0) wcscat(whitelistLog, L";");
        wcscat(whitelistLog, parsed.items[i]);
    }
    if (pWhitelist) Wh_FreeStringSetting(pWhitelist);

    AcquireSRWLockExclusive(&g_whitelistLock);
    g_whitelist = parsed;
    ReleaseSRWLockExclusive(&g_whitelistLock);

    AcquireSRWLockExclusive(&g_settingsLock);
    g_publishedSettings = s;
    ReleaseSRWLockExclusive(&g_settingsLock);
    // The worker thread copies the settings at its next event and drops the
    // device verdict cache, so a new whitelist applies at the next wheel event.
    g_settingsGeneration.fetch_add(1);

    // The trace file follows the debug switch. Trace() calls from any thread
    // (the worker thread, the hook and the Windhawk thread) read this flag.
    g_traceEnabled.store(s.logDebug);

    Wh_Log(L"Settings loaded: margin=%d edges(t/b/l/r)=%d%d%d%d steps=%d deviceFilter=%d altWheel=%d invertAltWheel=%d rateLimit=%u debug=%d whitelist=%s",
           s.edgeMargin, (int)s.enableTop, (int)s.enableBottom,
           (int)s.enableLeft, (int)s.enableRight, s.stepsPerNotch,
           (int)s.ignoreTouchpadWheel, (int)s.altWheelVolume, (int)s.altWheelInvert,
           s.volumeRateLimitMs, (int)s.logDebug,
           parsed.acceptAll ? L"*" : whitelistLog);
    Trace(L"settings: margin=%d edges(t/b/l/r)=%d%d%d%d steps=%d deviceFilter=%d altWheel=%d invertAltWheel=%d rateLimit=%u whitelist=%s",
          s.edgeMargin, (int)s.enableTop, (int)s.enableBottom,
          (int)s.enableLeft, (int)s.enableRight, s.stepsPerNotch,
          (int)s.ignoreTouchpadWheel, (int)s.altWheelVolume, (int)s.altWheelInvert,
          s.volumeRateLimitMs, parsed.acceptAll ? L"*" : whitelistLog);
}

// Runs on the worker thread only. Copies the settings that LoadSettings()
// published and drops the device verdict cache when the settings changed.
static void SyncSettings() {
    ULONG generation = g_settingsGeneration.load();
    if (generation == g_workerSettingsGeneration) return;

    AcquireSRWLockShared(&g_settingsLock);
    g_settings = g_publishedSettings;
    ReleaseSRWLockShared(&g_settingsLock);

    g_workerSettingsGeneration = generation;
    g_deviceVerdictCacheCount = 0;
    Wh_Log(L"Worker thread: settings updated, device verdict cache dropped");
}

// ---------------------------------------------------------------------------
// Screen Edge Detection
// ---------------------------------------------------------------------------
static bool IsCursorAtEdge(POINT pt) {
    int vx = GetSystemMetrics(SM_XVIRTUALSCREEN);
    int vy = GetSystemMetrics(SM_YVIRTUALSCREEN);
    int vw = GetSystemMetrics(SM_CXVIRTUALSCREEN);
    int vh = GetSystemMetrics(SM_CYVIRTUALSCREEN);
    if (vw <= 0 || vh <= 0) return false;

    int margin = g_settings.edgeMargin;
    if (g_settings.enableRight && pt.x >= vx + vw - 1 - margin) return true;
    if (g_settings.enableLeft && pt.x <= vx + margin) return true;
    if (g_settings.enableTop && pt.y <= vy + margin) return true;
    if (g_settings.enableBottom && pt.y >= vy + vh - 1 - margin) return true;
    return false;
}

// ---------------------------------------------------------------------------
// Volume Keys
// ---------------------------------------------------------------------------
static UINT SendVolumeStep(int dir) {
    WORD vk = dir > 0 ? VK_VOLUME_UP : VK_VOLUME_DOWN;
    int steps = ClampInt(g_settings.stepsPerNotch, 1, kMaxStepsPerNotch);
    WORD scan = (WORD)MapVirtualKeyW(vk, MAPVK_VK_TO_VSC);

    INPUT inputs[kMaxStepsPerNotch * 2] = {};
    int count = 0;
    for (int i = 0; i < steps; ++i) {
        inputs[count].type = INPUT_KEYBOARD;
        inputs[count].ki.wVk = vk;
        inputs[count].ki.wScan = scan;
        ++count;

        inputs[count] = inputs[count - 1];
        inputs[count].ki.dwFlags = KEYEVENTF_KEYUP;
        ++count;
    }
    return SendInput((UINT)count, inputs, sizeof(INPUT));
}

// Minimum time between two volume steps. A fast wheel can send many notches in
// a short time; the limit stops the volume from jumping at once.
static ULONGLONG g_lastVolumeStepTick = 0;

// Runs on the worker thread only.
static bool VolumeStep(int dir) {
    ULONGLONG now = GetTickCount64();
    DWORD limit = g_settings.volumeRateLimitMs;
    if (limit > 0 && g_lastVolumeStepTick != 0 && now - g_lastVolumeStepTick < limit) {
        if (g_settings.logDebug) {
            Wh_Log(L"Volume step blocked by the rate limit (dir=%d)", dir);
            Trace(L"volume: step blocked by the rate limit dir=%d limit=%lu", dir, limit);
        }
        return false;
    }
    g_lastVolumeStepTick = now;
    UINT sent = SendVolumeStep(dir);
    ++g_volumeSteps;
    // SendInput reports the number of events that it inserted. A zero with
    // Windows 11 can also be a UIPI block: the foreground window of a higher
    // integrity level receives no synthetic input and SendInput does not
    // report the error.
    if (g_settings.logDebug) {
        Wh_Log(L"Volume step sent (dir=%d keys=%u error=%lu)", dir, sent, GetLastError());
    }
    Trace(L"volume: step dir=%d keys=%u", dir, sent);
    return true;
}

// ---------------------------------------------------------------------------
// Wheel Device Filtering (Raw Input)
// ---------------------------------------------------------------------------
static const WCHAR* const kTouchpadPatterns[] = {
    L"vid_046d&pid_c52b",   // Logitech K400 Plus touchpad collection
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

// Result of the Raw Input device classification of a wheel event.
enum class WheelDeviceVerdict {
    Allowed,        // The device is whitelisted: the wheel changes the volume.
    Touchpad,       // A touchpad pattern matched: the volume is blocked, the scroll is replayed.
    NotWhitelisted, // The device is not in the whitelist: the volume is blocked, the scroll is replayed.
};

// Matches the device path of a wheel event against the touchpad patterns and
// the whitelist. Runs on the worker thread only.
static WheelDeviceVerdict ClassifyWheelDeviceName(const WCHAR* name) {
    if (!name || !*name) return WheelDeviceVerdict::NotWhitelisted;

    for (size_t i = 0; i < ARRAYSIZE(kTouchpadPatterns); ++i) {
        if (ContainsCaseInsensitive(name, kTouchpadPatterns[i])) {
            return WheelDeviceVerdict::Touchpad;
        }
    }

    WheelWhitelist whitelist = {};
    AcquireSRWLockShared(&g_whitelistLock);
    whitelist = g_whitelist;
    ReleaseSRWLockShared(&g_whitelistLock);

    if (whitelist.acceptAll) return WheelDeviceVerdict::Allowed;
    for (int i = 0; i < whitelist.count; ++i) {
        if (ContainsCaseInsensitive(name, whitelist.items[i])) {
            return WheelDeviceVerdict::Allowed;
        }
    }
    return WheelDeviceVerdict::NotWhitelisted;
}

static const WCHAR* WheelDeviceVerdictText(WheelDeviceVerdict verdict) {
    switch (verdict) {
        case WheelDeviceVerdict::Allowed:
            return L"WHITELISTED (volume accepted)";
        case WheelDeviceVerdict::Touchpad:
            return L"TOUCHPAD (volume blocked, scroll replayed)";
        default:
            return L"NOT IN WHITELIST (volume blocked, scroll replayed)";
    }
}

// Classifies the device of a Raw Input wheel message. Worker thread only.
// The verdict cache is keyed by the device path, not by the device handle: a
// handle value can point to a different device after a re-enumeration, so a
// verdict stored for the handle can block the wrong device for the rest of the
// mod lifetime. A classification that cannot read the device path (the device
// is in a re-enumeration) is not cached: the wheel of that event is blocked
// and the device is classified again at the next wheel event.
static WheelDeviceVerdict ClassifyWheelDeviceHandle(HANDLE hDevice) {
    if (!hDevice) return WheelDeviceVerdict::NotWhitelisted;

    WCHAR name[kMaxDevicePathChars] = {};
    if (!GetRawDeviceName(hDevice, name, ARRAYSIZE(name))) {
        if (g_settings.logDebug) {
            Wh_Log(L"Wheel device path not available: volume blocked, verdict not cached");
            Trace(L"device: path not available (hDevice=%x), volume blocked, not cached",
                  (unsigned)(ULONG_PTR)hDevice);
        }
        return WheelDeviceVerdict::NotWhitelisted;
    }

    for (size_t i = 0; i < g_deviceVerdictCacheCount; ++i) {
        if (_wcsicmp(g_deviceVerdictCache[i].path, name) == 0) {
            WheelDeviceVerdict cached = (WheelDeviceVerdict)g_deviceVerdictCache[i].verdict;
            Trace(L"device: cached %s -> %s", name, WheelDeviceVerdictText(cached));
            return cached;
        }
    }

    WheelDeviceVerdict verdict = ClassifyWheelDeviceName(name);

    if (g_deviceVerdictCacheCount < kDeviceVerdictCacheSize) {
        wcsncpy(g_deviceVerdictCache[g_deviceVerdictCacheCount].path, name, kMaxDevicePathChars - 1);
        g_deviceVerdictCache[g_deviceVerdictCacheCount].path[kMaxDevicePathChars - 1] = L'\0';
        g_deviceVerdictCache[g_deviceVerdictCacheCount].verdict = (int)verdict;
        ++g_deviceVerdictCacheCount;
    }

    if (g_settings.logDebug) {
        Wh_Log(L"Wheel device classified: %s -> %s", name, WheelDeviceVerdictText(verdict));
    }
    Trace(L"device: classified %s -> %s", name, WheelDeviceVerdictText(verdict));

    return verdict;
}

// ---------------------------------------------------------------------------
// Pending Wheel Queue (hook consumed the wheel, Raw Input confirms the source)
// ---------------------------------------------------------------------------
static bool QueuePendingWheel(short hwDelta, short dir, short volumeDir) {
    if (g_pendingCount >= kMaxPendingWheels) return false;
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
        return true;
    }
    return false;
}

// Defined with the Raw Input window below. The watchdog of the flush timer
// calls it again when the wheel events get no confirmation.
static bool InitRawInputFilter(const WCHAR* reason);

static void ReplayWheelDelta(short delta) {
    if (delta == 0) return;
    ++g_replays;
    INPUT input = {};
    input.type = INPUT_MOUSE;
    input.mi.dwFlags = MOUSEEVENTF_WHEEL;
    input.mi.mouseData = (DWORD)(int)delta;
    input.mi.dwExtraInfo = kReplayMarker;
    SendInput(1, &input, sizeof(input));
}

// A pending wheel that gets no Raw Input confirmation is sent to the
// foreground application again, so no scroll is lost.
static void FlushStalePendingWheels() {
    ULONGLONG now = GetTickCount64();
    while (g_pendingCount > 0) {
        const PendingWheel& head = g_pendingWheels[g_pendingHead];
        if (now - head.tick < kPendingWheelTimeoutMs) break;

        PendingWheel stale = head;
        g_pendingHead = (g_pendingHead + 1) % kMaxPendingWheels;
        --g_pendingCount;

        // The registration of the Raw Input window can be lost (a desktop
        // switch, a UAC prompt or a device re-enumeration). Then the window
        // gets no WM_INPUT at all, the hook keeps consuming the wheels and the
        // mod keeps replaying them: the scroll works and the volume does not.
        // A live window receives WM_INPUT for each mouse input, also for each
        // move, so a window that was silent for kRawSilentMs is not
        // registered. After kRawBlindReplayLimit such replays in a row, the
        // mod registers the window again and the next wheel has its
        // confirmation.
        if (g_lastRawInputTick == 0 || now - g_lastRawInputTick > kRawSilentMs) {
            ++g_rawBlindReplays;
            if (g_rawBlindReplays >= kRawBlindReplayLimit) {
                g_rawBlindReplays = 0;
                Wh_Log(L"Raw Input watchdog: %d wheel replays without WM_INPUT, registering again",
                       kRawBlindReplayLimit);
                Trace(L"watchdog: %d wheel replays without WM_INPUT, registering again",
                      kRawBlindReplayLimit);
                InitRawInputFilter(L"watchdog");
            }
        } else {
            g_rawBlindReplays = 0;
        }

        if (g_settings.logDebug) {
            Wh_Log(L"Edge wheel without Raw Input confirmation: replayed (delta=%d)", (int)stale.hwDelta);
        }
        Trace(L"replay: no confirmation delta=%d", (int)stale.hwDelta);
        ReplayWheelDelta(stale.hwDelta);
    }
}

static void HandleRawWheel(HANDLE hDevice, short dir) {
    SyncSettings();
    ++g_rawWheels;

    // A synthetic wheel event (SendInput, including the replay of this mod)
    // has no device handle. It is no confirmation of a real device, so it must
    // not remove a pending wheel from the queue: the pending wheel expires
    // through the 25 ms timeout and is replayed by the timer.
    if (!hDevice) {
        if (g_settings.logDebug) {
            Wh_Log(L"Raw Input wheel without a device handle (synthetic): ignored");
            Trace(L"raw wheel: no device handle (synthetic), ignored");
        }
        return;
    }

    PendingWheel pending = {};
    if (!PopPendingWheel(dir, pending)) {
        Trace(L"raw wheel: no pending wheel for dir=%d (hDevice=%x)", (int)dir,
              (unsigned)(ULONG_PTR)hDevice);
        return;  // A wheel event that the hook did not consume.
    }

    WheelDeviceVerdict verdict = ClassifyWheelDeviceHandle(hDevice);
    if (verdict != WheelDeviceVerdict::Allowed) {
        if (g_settings.logDebug) {
            Wh_Log(L"Wheel from %s: volume blocked, scroll replayed (delta=%d)",
                   verdict == WheelDeviceVerdict::Touchpad ? L"touchpad" : L"a device not in the whitelist",
                   (int)pending.hwDelta);
        }
        Trace(L"raw wheel: verdict %s, scroll replayed (delta=%d)",
              verdict == WheelDeviceVerdict::Touchpad ? L"touchpad" : L"not whitelisted",
              (int)pending.hwDelta);
        ReplayWheelDelta(pending.hwDelta);
        return;
    }

    if (g_settings.logDebug) {
        Wh_Log(L"Wheel from a whitelisted device: volume step (dir=%d)", (int)pending.volumeDir);
    }
    Trace(L"raw wheel: whitelisted device, volume step dir=%d", (int)pending.volumeDir);
    VolumeStep(pending.volumeDir);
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
// Raw Input Window
// ---------------------------------------------------------------------------
static LRESULT CALLBACK RawInputWndProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    if (msg == WM_INPUT) {
        ++g_rawInputMessages;
        g_lastRawInputTick = GetTickCount64();
        HandleRawInputMessage((HRAWINPUT)lParam);
        // Windows frees the raw input data in DefWindowProc (WM_INPUT
        // reference: "The application must call DefWindowProc so the system
        // can perform cleanup"). The window procedure must not discard the
        // message without this call.
        return DefWindowProcW(hwnd, msg, wParam, lParam);
    }
    return DefWindowProcW(hwnd, msg, wParam, lParam);
}

static const WCHAR* const kRawWindowClass = L"WindhawkScreenEdgeVolumeRaw";
static HINSTANCE g_rawClassModule = NULL;

// The window class must belong to the mod DLL, not to explorer.exe. Windows
// removes the classes of a DLL when the DLL unloads. A class of explorer.exe
// would keep the address of RawInputWndProc after the mod unloads, and a later
// window message would jump into freed memory.
static HINSTANCE GetModModule() {
    HINSTANCE hMod = NULL;
    if (GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS |
                               GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
                           (LPCWSTR)&RawInputWndProc, &hMod)) {
        return hMod;
    }
    return GetModuleHandleW(NULL);
}

// Registers the message-only window for the mouse usage. The registration is
// per process and per device class: a second registration for the same usage
// replaces the first one. InitRawInputFilter() and the watchdog call this
// function; it runs on the worker thread, which owns the window.
static bool RegisterRawInputTarget(const WCHAR* reason) {
    if (!g_rawHwnd) return false;

    RAWINPUTDEVICE rid = {};
    rid.usUsagePage = 0x01;  // Generic Desktop Controls
    rid.usUsage = 0x02;      // Mouse
    rid.dwFlags = RIDEV_INPUTSINK;
    rid.hwndTarget = g_rawHwnd;
    if (!RegisterRawInputDevices(&rid, 1, sizeof(rid))) {
        DWORD error = GetLastError();
        Wh_Log(L"Raw Input filter: RegisterRawInputDevices failed (%s, error=%lu)", reason, error);
        Trace(L"raw input: registration failed (%s, error=%lu)", reason, error);
        return false;
    }

    Wh_Log(L"Raw Input filter: registration active (%s)", reason);
    Trace(L"raw input: registration active (%s)", reason);
    return true;
}

// Builds the Raw Input window and registers it. The function is idempotent:
// the watchdog calls it again when the wheels get no confirmation, so it must
// reuse the existing window when it is still valid. reason goes to the log.
static bool InitRawInputFilter(const WCHAR* reason) {
    g_rawClassModule = GetModModule();

    WNDCLASSEXW wc = {};
    wc.cbSize = sizeof(wc);
    wc.lpfnWndProc = RawInputWndProc;
    wc.hInstance = g_rawClassModule;
    wc.lpszClassName = kRawWindowClass;
    RegisterClassExW(&wc);  // Fails when the class is already registered. That is safe.

    if (!g_rawHwnd || !IsWindow(g_rawHwnd)) {
        g_rawHwnd = CreateWindowExW(0, kRawWindowClass, L"", 0, 0, 0, 0, 0,
                                    HWND_MESSAGE, NULL, g_rawClassModule, NULL);
        if (!g_rawHwnd) {
            Wh_Log(L"Raw Input filter: message-only window creation failed");
            Trace(L"raw input: window creation failed error=%lu", GetLastError());
            return false;
        }
    }

    if (!RegisterRawInputTarget(reason)) {
        DestroyWindow(g_rawHwnd);
        g_rawHwnd = NULL;
        return false;
    }

    g_rawReady.store(true);
    return true;
}

static void UninitRawInputFilter() {
    g_rawReady.store(false);

    if (g_rawHwnd) {
        RAWINPUTDEVICE rid = {};
        rid.usUsagePage = 0x01;
        rid.usUsage = 0x02;
        rid.dwFlags = RIDEV_REMOVE;
        rid.hwndTarget = NULL;
        RegisterRawInputDevices(&rid, 1, sizeof(rid));
        DestroyWindow(g_rawHwnd);
        g_rawHwnd = NULL;
    }

    if (g_rawClassModule) {
        UnregisterClassW(kRawWindowClass, g_rawClassModule);
        g_rawClassModule = NULL;
    }

    g_pendingHead = 0;
    g_pendingCount = 0;
    g_deviceVerdictCacheCount = 0;
    g_lastVolumeStepTick = 0;
}

// ---------------------------------------------------------------------------
// Left Alt Modifier
// ---------------------------------------------------------------------------
static bool IsLeftAltDown() {
    return (GetAsyncKeyState(VK_LMENU) & 0x8000) != 0;
}

// ---------------------------------------------------------------------------
// Low-Level Mouse Hook Callback (WH_MOUSE_LL)
// ---------------------------------------------------------------------------
// Consumes the wheel event. With the Raw Input filter, the hook queues the
// event and the confirmation sends the volume step or replays the scroll.
// Without the filter the volume step runs at once.
static LRESULT ConsumeWheel(short hwDelta, short dir, short volumeDir) {
    if (g_settings.ignoreTouchpadWheel && g_rawReady.load()) {
        if (QueuePendingWheel(hwDelta, dir, volumeDir)) {
            return 1;  // Swallow now. The Raw Input confirmation decides.
        }
    }

    if (g_settings.logDebug) {
        Wh_Log(L"Wheel volume step without Raw Input filter (dir=%d)", (int)volumeDir);
    }
    VolumeStep(volumeDir);
    return 1;
}

static LRESULT CALLBACK LowLevelMouseProc(int nCode, WPARAM wParam, LPARAM lParam) {
    if (nCode == HC_ACTION && wParam == WM_MOUSEWHEEL) {
        MSLLHOOKSTRUCT* pMouse = reinterpret_cast<MSLLHOOKSTRUCT*>(lParam);

        // Our own replayed scroll events go through without changes.
        if (pMouse->dwExtraInfo == kReplayMarker) {
            return CallNextHookEx(g_mouseHook, nCode, wParam, lParam);
        }

        short hwDelta = (short)GET_WHEEL_DELTA_WPARAM((WPARAM)pMouse->mouseData);
        if (hwDelta == 0) {
            return CallNextHookEx(g_mouseHook, nCode, wParam, lParam);
        }
        ++g_hookWheels;

        SyncSettings();

        // The hook callback must stay short: Windows removes a low-level hook
        // that takes longer than LowLevelHooksTimeout. It only writes to the
        // Windhawk mod log (a memory buffer); the trace file is written by the
        // worker thread outside the callback (the heartbeat counts the hook
        // wheels as hookWheels).
        short dir = hwDelta > 0 ? (short)1 : (short)-1;

        // Left Alt with the wheel: volume at any cursor position. Without
        // Alt + Wheel: Volume, Alt is ignored and the edge decides.
        if (IsLeftAltDown() && g_settings.altWheelVolume) {
            short volumeDir = g_settings.altWheelInvert ? (short)-dir : dir;
            if (g_settings.logDebug) {
                Wh_Log(L"Alt wheel: volume step (dir=%d)", (int)volumeDir);
            }
            return ConsumeWheel(hwDelta, dir, volumeDir);
        }

        if (!IsCursorAtEdge(pMouse->pt)) {
            return CallNextHookEx(g_mouseHook, nCode, wParam, lParam);
        }

        return ConsumeWheel(hwDelta, dir, dir);
    }

    return CallNextHookEx(g_mouseHook, nCode, wParam, lParam);
}

// ---------------------------------------------------------------------------
// Pending Wheel Flush Timer (10 ms) and Trace Heartbeat
// ---------------------------------------------------------------------------
// With Log Debug Messages on, the timer writes a heartbeat every 5 seconds.
// It carries the activity counters. When the volume stops, the last heartbeats show
// which part of the chain stopped: the hook (hookWheels), the Raw Input window
// (rawMessages, rawAgeMs), the device (rawWheels) or the volume keys
// (volumeSteps, replays).
static void TraceHeartbeat() {
    if (!g_settings.logDebug) return;

    ULONGLONG now = GetTickCount64();
    if (g_lastHeartbeatTick != 0 && now - g_lastHeartbeatTick < kHeartbeatIntervalMs) return;
    g_lastHeartbeatTick = now;

    ULONGLONG rawAgeMs = g_lastRawInputTick ? now - g_lastRawInputTick : 0;
    Trace(L"heartbeat: hookWheels=%lu rawMessages=%lu rawWheels=%lu volumeSteps=%lu replays=%lu pending=%u blindReplays=%d rawAgeMs=%lu",
          g_hookWheels, g_rawInputMessages, g_rawWheels, g_volumeSteps, g_replays,
          (unsigned)g_pendingCount, g_rawBlindReplays, (unsigned long)rawAgeMs);
}

static VOID CALLBACK FlushTimerProc(HWND hwnd, UINT uMsg, UINT_PTR idEvent, DWORD dwTime) {
    SyncSettings();
    FlushStalePendingWheels();
    TraceHeartbeat();
}

// ---------------------------------------------------------------------------
// Worker Thread
// ---------------------------------------------------------------------------
static DWORD WINAPI WorkerThreadProc(LPVOID lpParam) {
    Wh_Log(L"Worker thread starting message pump");
    Trace(L"worker: start");

    g_mouseHook = SetWindowsHookExW(WH_MOUSE_LL, LowLevelMouseProc, GetModuleHandleW(NULL), 0);
    if (!g_mouseHook) {
        DWORD error = GetLastError();
        Wh_Log(L"Worker thread: WH_MOUSE_LL installation failed (error=%lu)", error);
        Trace(L"worker: hook installation failed error=%lu", error);
        SetEvent(g_initEvent);
        return 1;
    }
    Trace(L"worker: hook installed");

    UINT_PTR timerId = SetTimer(NULL, 1, kFlushTimerIntervalMs, (TIMERPROC)FlushTimerProc);

    bool rawOk = InitRawInputFilter(L"init");
    Wh_Log(L"Worker thread: hook active, Raw Input filter %s",
           rawOk ? L"active" : L"unavailable (touchpad filter disabled)");
    Trace(L"worker: hook active, raw input %s, timer %s",
          rawOk ? L"active" : L"unavailable", timerId ? L"on" : L"off");

    g_initOk.store(true);
    SetEvent(g_initEvent);

    MSG msg;
    while (GetMessageW(&msg, NULL, 0, 0)) {
        TranslateMessage(&msg);
        DispatchMessageW(&msg);
    }

    Wh_Log(L"Worker thread received WM_QUIT, cleaning up");
    Trace(L"worker: quit");

    if (timerId) KillTimer(NULL, timerId);
    UninitRawInputFilter();

    if (g_mouseHook) {
        UnhookWindowsHookEx(g_mouseHook);
        g_mouseHook = NULL;
    }

    return 0;
}

// ---------------------------------------------------------------------------
// Windhawk Lifecycle Hooks
// ---------------------------------------------------------------------------
// Another explorer.exe process (a folder window process, the /factory COM
// server, an "explorer.exe shell:..." launcher) can load the mod while the
// shell runs elsewhere. The mod runs only in the process that owns the shell.
static bool AnotherProcessOwnsTheShell() {
    HWND shell = GetShellWindow();
    DWORD pid = 0;
    if (shell) GetWindowThreadProcessId(shell, &pid);
    return pid != 0 && pid != GetCurrentProcessId();
}

BOOL Wh_ModInit() {
    if (AnotherProcessOwnsTheShell()) {
        Wh_Log(L"Screen Edge Volume Scroll: not the shell process (pid %u), the mod does not load", GetCurrentProcessId());
        return FALSE;
    }
    Wh_Log(L"Screen Edge Volume Scroll: Wh_ModInit");
    InitTracePath();  // Builds the path only. Trace() writes when log_debug is on.
    LoadSettings();
    Trace(L"init: start");

    g_initEvent = CreateEventW(NULL, TRUE, FALSE, NULL);

    g_hWorkerThread = CreateThread(NULL, 0, WorkerThreadProc, NULL, 0, &g_workerThreadId);
    if (!g_hWorkerThread) {
        Wh_Log(L"Failed to create worker thread");
        Trace(L"init: CreateThread failed error=%lu", GetLastError());
        CloseHandle(g_initEvent);
        g_initEvent = NULL;
        return FALSE;
    }

    WaitForSingleObject(g_initEvent, 3000);
    CloseHandle(g_initEvent);
    g_initEvent = NULL;

    if (!g_initOk.load()) {
        Wh_Log(L"Worker thread failed to complete initialization");
        Trace(L"init: worker thread failed");
        return FALSE;
    }

    Wh_Log(L"Screen Edge Volume Scroll initialized successfully");
    Trace(L"init: ready");
    return TRUE;
}

void Wh_ModUninit() {
    Wh_Log(L"Screen Edge Volume Scroll: Wh_ModUninit");
    Trace(L"uninit");

    if (g_hWorkerThread && g_workerThreadId != 0) {
        PostThreadMessageW(g_workerThreadId, WM_QUIT, 0, 0);
        WaitForSingleObject(g_hWorkerThread, 2000);
        CloseHandle(g_hWorkerThread);
        g_hWorkerThread = NULL;
        g_workerThreadId = 0;
    }
}

BOOL Wh_ModSettingsChanged(BOOL* bReload) {
    Trace(L"settings changed");
    LoadSettings();
    *bReload = FALSE;
    return TRUE;
}






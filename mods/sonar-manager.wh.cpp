// ==WindhawkMod==
// @id              sonar-manager
// @name            Sonar Manager
// @description     Automatic SteelSeries Sonar preset switching per game — spatial audio, volume boost, mic processing and Discord echo fix included
// @version         1.2
// @author          Axsayber
// @github          https://github.com/Axsayber/sonar-manager
// @include         windhawk.exe
// @compilerOptions   -liphlpapi -lwininet -lversion -lole32 -luuid
// ==/WindhawkMod==

// ==WindhawkModSettings==
/*
- generalSettings:
    - defaultPreset: ""
      $name: Default preset
      $description: >-
        Game-channel preset applied when no mapped game is running. Type the
        exact preset name (on Windhawk 2.0+ your current presets are also
        offered as a dropdown) or leave empty to leave Sonar untouched outside
        games.
      #! $dynamicSelect: true

    - checkIntervalSeconds: 60
      $name: Check interval (seconds)
      $description: >-
        The master lever for every periodic activity of the mod: how often
        running processes are scanned, Sonar is synced and microphone settings
        are applied — and how often Discord's echo fix refreshes its mutes.

    - autoMatch: true
      $name: Automatic game matching
      $description: >-
        When automatic matching is on, recognize running games by their executable
        name and the product/file description stored in the exe (e.g. a process
        named "FortniteClient-Win64-Shipping.exe" or any exe whose product is
        "Minecraft") and switch to the closest Sonar game preset. Fused names are
        understood too ("eldenring.exe" matches the "Elden Ring" preset), and
        presets whose name has no long words ("GTA V", "No Man's Sky") match when
        their full name appears in the exe or product info. Short names count as
        whole tokens too (cs2.exe -> "CS2 Pro Preset"); only genuinely ambiguous
        short names may still need a Process trigger in the Games list.

    - excludedProcesses: ""
      $name: Excluded programs
      $description: >-
        Comma-separated list of executable names that must never trigger a
        preset switch — neither through automatic matching nor through Games
        list process triggers. Names are case-insensitive and may be written
        with or without the .exe extension (e.g. "FortFirewall.exe, twilight").
        Excluded programs are completely ignored while scanning running
        processes, so utilities whose name collides with a game can never
        capture a preset.

    - writePresetAudioSettings: false
      $name: Write audio settings into presets
      $description: >-
        Off by default. When on, the mod stores this game's volume boost /
        smart volume and spatial audio values in its Sonar preset — but only
        at the moment it switches to that preset. Turn it on to keep your
        presets in sync with these settings; leave it off if you want your
        manual sound edits in Sonar to be left alone entirely, so only the
        preset switch happens and fields inside presets are never modified.

    - fixDiscordEcho: false
      $name: Fix Discord screen share echo
      $description: >-
        Off by default. While on and while Discord is running, mutes Discord's
        playback sessions only on Sonar's "SteelSeries Sonar - Microphone"
        output device; no other device is touched. This removes the doubled
        microphone audio viewers hear when you share your screen with sound.
        Only acts while your default output device is part of the SteelSeries
        stack. Your Discord voice input is never touched, so you stay audible
        in channels. Manual mutes are respected; turning this off restores
        everything the mod muted — even after a restart.
  $name: General

- games:
    - - preset: ""
        $name: Game (Sonar preset)
        #! $dynamicSelect: true
      - process: ""
        $name: Process trigger (.exe, optional)
      - spatial: ""
        $name: Spatial audio
        $description: "On or off for this game. Leave Default to follow the global setting."
        $options:
          - "": Default (follow global)
          - on: On
          - off: Off
      - volumeBoostDb: -1
        $name: Volume boost (dB)
        $description: >-
          Per-game override for Sonar's Volume Boost Gain, in dB (-1–12).
          Applied to this game's preset whenever the mod switches to it.
          Leave at -1 to follow the global Volume boost setting below; 0
          means no boost for this game.
        #! $format: slider
        #! $min: -1
        #! $max: 12
      - smartVolume: ""
        $name: Smart volume
        $description: "On or off for this game. Leave Default to follow the global setting."
        $options:
          - "": Default (follow global)
          - on: On
          - off: Off
  $name: Games list
  $description: >-
    Add one row per game. In "Game" type the name of a Sonar game preset — on
    Windhawk 2.0+ your current presets are also offered as a dropdown. Leave
    "Process trigger" empty to let automatic matching recognize this game by
    name (only listed games are then auto-matched). Fill in an exe name (e.g.
    cs2.exe) to switch to this preset exactly when that process runs,
    regardless of auto-matching. "Spatial audio" overrides the global
    spatial-audio setting for this game's preset: On turns virtual surround on,
    Off turns it off. The global Headphone/Speaker mode and the Immersion/
    Distance sliders apply to every game.

- spatialSettings:
    - enabled: false
      $name: Spatial audio for all presets
      $description: >-
        When on, every time the mod applies a preset to the game channel (mapped
        game, auto-matched game or default preset), it also turns Sonar's virtual
        surround (spatial audio) ON for that preset. Per-game rows in the Games
        list can override this individually.
    - formFactor: Headphone
      $name: Spatial mode
      $description: >-
        Written to Sonar as the Spatial audio Headphone/Speaker choice when the
        mod turns virtual surround on for a preset.
      $options:
        - Headphone: Headphone
        - Speaker: Speaker
    - immersionDb: -6
      $name: Immersion (dB)
      $description: >-
        Sonar's Performance/Immersion tuning slider, written as reverbGainDB:
        -12 is pure Performance, 0 is full Immersion. Applied when the mod turns
        spatial audio on.
      #! $format: slider
      #! $min: -12
      #! $max: 0
    - distancePercent: 100
      $name: Distance (%)
      $description: >-
        Sonar's Spatial audio Distance slider (inverted channel gain): 100 is the
        closest/default position, lower values push the sound further away.
        Applied when the mod turns spatial audio on.
      #! $format: slider
      #! $min: 0
      #! $max: 100
  $name: Spatial audio
  $description: >-
    Global virtual-surround settings applied to every preset the mod switches
    to, exactly like Sonar's own Spatial audio section. Per-game rows in the
    Games list can still override on/off individually.

- volumeSettings:
    - volumeBoostDb: 0
      $name: Volume boost (dB)
      $description: >-
        Written to Sonar as the preset's generalGain (Volume Boost Gain,
        0–12 dB). Applied to every preset the mod switches to.
      #! $format: slider
      #! $min: 0
      #! $max: 12
    - smartVolumeEnabled: false
      $name: Smart volume
      $description: >-
        Turns Sonar's Smart Volume on or off for the applied presets. When
        off, the level below is ignored by Sonar.
    - smartVolumeLevelPercent: 0
      $name: Smart volume level (%)
      $description: >-
        Smart Volume Level as a percentage (Sonar stores it as 0–1). Applied
        to every preset the mod switches to.
      #! $format: slider
      #! $min: 0
      #! $max: 100
  $name: Volume boost & Smart volume
  $description: >-
    Sonar's Volume Boost and Smart Volume controls, written into every preset
    the mod applies — like its own Sound settings section.
- micSettings:
    - enabled: false
      $name: Apply microphone settings
      $description: >-
        Writes the microphone processing settings below into the microphone
        preset currently selected in Sonar. Turn off to leave them alone.
    - noiseGateEnabled: true
      $name: Noise gate
      $description: >-
        Turns Sonar's Noise Gate on or off for the applied microphone preset.
        Hidden while the threshold is computed automatically below.
      #! $hideIf:
      #!   noiseGateAutoCompute: true
    - noiseGateThresholdDb: -60
      $name: Noise gate threshold (dB)
      $description: >-
        Level at which the Noise Gate opens, in dB (-100 to 0). Written as
        the microphone preset's noise gate threshold; Sonar's own default is
        -60. Hidden while the threshold is computed automatically below.
      #! $format: slider
      #! $min: -100
      #! $max: 0
      #! $hideIf:
      #!   noiseGateAutoCompute: true
    - noiseGateAutoCompute: false
      $name: Automatically compute the threshold for the noise gate effect
      $description: >-
        Lets Sonar compute the Noise Gate threshold automatically instead of
        using the manual value above. Only applied while Apply microphone
        settings is on. While this is on, the Noise gate and Noise gate
        threshold settings are unavailable.
    - clearcastAiEnabled: false
      $name: ClearCast AI noise cancellation
      $description: >-
        Turns Sonar's ClearCast AI noise cancellation on or off for the
        applied microphone preset.
    - clearcastAiIntensity: 90
      $name: ClearCast AI intensity (%)
      $description: >-
        Strength of Sonar's ClearCast AI noise cancellation, from Min (0) to
        Max (100). Mapped through Sonar's logarithmic slider scale, so the
        percentage matches what Sonar shows on the slider.
      #! $format: slider
      #! $min: 0
      #! $max: 100
    - compressorEnabled: false
      $name: Compressor
      $description: >-
        Turns Sonar's Compressor (its volume stabilizer) on or off for the
        applied microphone preset.
    - compressorLevel: 0
      $name: Compressor level (%)
      $description: >-
        Level of Sonar's Compressor, from 0 to 100 — like the Level slider in
        Sonar's microphone panel.
      #! $format: slider
      #! $min: 0
      #! $max: 100
  $name: Microphone processing
  $description: >-
    Noise Gate with its threshold, ClearCast AI noise cancellation with an
    intensity slider and the Compressor with its level — the three microphone
    effects from Sonar's own panel.
*/
// ==/WindhawkModSettings==

// ==WindhawkModReadme==
/*
# Sonar Manager

[![Source code on GitHub](https://img.shields.io/badge/source-GitHub-181717?logo=github&logoColor=white)](https://github.com/Axsayber/sonar-manager)
[![Report an issue](https://img.shields.io/badge/issues-welcome-d73a4a?logo=github&logoColor=white)](https://github.com/Axsayber/sonar-manager/issues)

Watches running processes and switches the **game channel** preset in
SteelSeries Sonar to match the game you are playing. When no mapped game is
running, it can restore a default preset (or leave Sonar alone).

![Sonar Manager — how it works](https://raw.githubusercontent.com/Axsayber/windhawk-mods/main/mods/images/sonar-manager-how-it-works.png)

## Highlights

- **Zero-config auto-matching** — games are recognized by exe name and
  version info, no setup needed.
- **Per-game presets** with a Games list, process triggers and spatial audio
  overrides.
- **Spatial audio, volume boost & smart volume** written into the Sonar
  presets you switch to.
- **Microphone processing** — noise gate, ClearCast AI and compressor.
- **Discord echo fix** for screen sharing, fully reversible.
- **Safe by design** — everything it writes is snapshotted and restored on
  disable; your manual edits in Sonar always win.

## How it works

- Runs as a Windhawk *tool mod* in its own `windhawk.exe` process — nothing is
  injected into games or Sonar.
- Finds the local Sonar API automatically (the port SteelSeries Sonar listens
  on, validated with `GET /configs`). All traffic stays on your PC
  (`127.0.0.1`) — the mod never connects to the internet.
- At the configured check interval it scans running processes against your
  Games list and applies the mapped preset via `PUT /configs/{id}/select`.

## Settings

- **Automatic game matching** (on by default) — recognizes running games
  without any configuration: the mod compares each process's executable name
  and its ProductName/FileDescription version info against your Sonar game
  presets. A built-in alias table maps popular games to their exe names, so
  even short names like `cs2.exe` are recognized automatically; longer names
  match on recognizable game words (e.g. "valorant", "minecraft") and on
  fuzzy name similarity with a minimum score. When two presets tie for the
  same running process, the first one in Sonar's list wins — use a Process
  trigger to pick a specific preset when that matters.
- **Games list (per-game setup)** — add one row per game with the **+** button:
  - The **Game** field takes the name of a Sonar game preset; matching ignores
    case. On Windhawk 2.0+ your current presets are also offered as a dropdown.
  - Leave **Process trigger** empty to let automatic matching recognize this
    game by name; when any rows are listed, only those games take part in
    auto-matching (whitelist).
  - Fill in **Process trigger** with an exe name (e.g. `cs2.exe`) to switch to
    exactly this preset whenever that process runs — it takes priority over
    automatic matching.
  - **Spatial audio** — per-game override: *On* turns Sonar's virtual surround
    on for this game's preset, *Off* turns it off. The global mode and slider
    settings below apply to every game.
- **Spatial audio for all presets** — when on, every preset the mod applies to
  the game channel also gets Sonar's spatial audio (virtual surround) turned
  on. Individual games in the Games list can override this with their own
  Spatial audio dropdown. All global spatial controls live together in the
  **Spatial audio** settings section:
- **Spatial mode** — Headphone or Speaker, written to Sonar exactly like the
  Headphone/Speaker choice in its Spatial audio section.
- **Immersion (dB)** and **Distance (%)** sliders mirror Sonar's own spatial
  tuning: Immersion writes `reverbGainDB` (-12 = Performance … 0 = Immersion),
  Distance writes the inverted channel gain (`virtualSurroundChannels.*.gain`,
  stored 12…0 for display 0…100). Both apply to all presets, including
  per-game overrides. Speaker angles are never modified — Sonar's own layout
  is kept as-is.
- **Volume boost & Smart volume** — a separate section with Sonar's Volume
  Boost Gain (0–12 dB, written to the preset's `generalGain`) and Smart
  Volume on/off + level (written into `smartVolume`). Applied when the mod
  switches to a preset; nothing is written when values already match. The
  **Write audio settings into presets** toggle (in *General*, off by default)
  turns these writes on or off entirely — with it off, only the preset switch
  happens and fields inside your Sonar presets are never modified. Values
  written this way live inside the Sonar preset itself; see *Restoring when
  disabled* for what happens to them when the mod is turned off.
- **Microphone processing** — a separate section that writes into the
  microphone preset currently selected in Sonar: Noise Gate (on/off, an
  "automatically compute the threshold" toggle and a manual threshold in dB,
  Sonar's own default is -60), ClearCast AI noise cancellation with an
  intensity slider and the Compressor with its level slider. Applied on every
  pass; nothing is written when values already match. Values written this way
  live inside the Sonar preset itself; see *Restoring when disabled* for what
  happens to them when the mod is turned off. Turn **Apply microphone settings**
  off to leave your microphone effects untouched.
- **Default preset** — applied to the game channel when no mapped game is
  running. Leave empty to never touch Sonar outside games.
- **Check interval (seconds)** — the master lever of every periodic activity:
  how often processes are scanned, Sonar is synced and microphone settings are
  applied, and how often Discord's echo fix refreshes its mutes (2–300).
- **Fix Discord screen share echo** — off by default. While on and while
  Discord is running, the mod mutes Discord's *playback* sessions only on the
  `SteelSeries Sonar - Microphone` output device; it only acts while your
  default output device is part of the SteelSeries stack. Viewers of a screen
  share then hear your voice once instead of twice. Your microphone input in
  Discord is never touched, so you stay audible in voice channels. Manual mutes
  are respected; turning the option off restores everything the mod muted —
  even after a restart. The muting is scoped strictly to the Sonar microphone
  device, so it stays opt-in and never affects other output devices.

## Restoring when disabled

- Before writing audio fields into a preset, the mod stores that preset's
  original values (and its own copy of what it wrote) in Windhawk settings.
- When the mod is disabled or uninstalled, those snapshots are restored: each
  field is reverted **only if you haven't changed it in Sonar afterwards** —
  your manual edits always win and are kept as-is.
- The preset that was selected before the mod's first switch is re-selected on
  disable, but only while Sonar still sits on the preset the mod last switched
  to; a manual selection change in Sonar is left untouched.
- If Sonar isn't running when the mod stops, field snapshots stay in Windhawk
  settings and are restored on the next clean disable. Uninstalling removes
  them together with the mod's storage, so written fields then remain as they
  are; disabling (not uninstalling) keeps them for a later restore.
- The earlier preset selection is remembered only for the running session — it
  is not stored. If Sonar can't be reached when the mod stops, that
  re-selection is skipped and the memory of it is lost.

## Notes

- SteelSeries Sonar must be running; the mod retries discovery automatically.
- Manual changes in Sonar are respected: if you switch to another preset by
  hand, the mod leaves it alone until its own target game changes; and it
  writes audio fields into a preset only at the moment of switching (see
  *Write audio settings into presets*).

## Links

- **Source code & issue tracker:** <https://github.com/Axsayber/sonar-manager>
*/
// ==/WindhawkModReadme==

#include <windows.h>
#include <wininet.h>
#include <tlhelp32.h>
#include <iphlpapi.h>
#include <audiopolicy.h>

#include <mmdeviceapi.h>
#include <functiondiscoverykeys_devpkey.h>
#include <wrl/client.h>

#include <atomic>
#include <cmath>
#include <cwctype>
#include <algorithm>
#include <map>
#include <unordered_map>
#include <set>
#include <string>
#include <unordered_set>
#include <utility>
#include <vector>

using Microsoft::WRL::ComPtr;

// Libraries are linked via @compilerOptions in the metadata above.

namespace {

constexpr DWORD kMinIntervalMs = 2000;
constexpr DWORD kMaxIntervalMs = 300 * 1000;
constexpr DWORD kHttpTimeoutMs = 5000;
// Process-scan pace while a target is active (~2-4s per the smart-check
// design); idle scans slow down to at least the (clamped) Check interval.
constexpr DWORD kActiveScanMs = 3000;
// Ceiling of the exponential retry ladder used when Sonar is unreachable.
constexpr ULONGLONG kMaxBackoffMs = 60 * 1000;

struct Preset {
    std::string id;
    std::wstring name;
    std::string device;
};

struct Mapping {
    std::wstring exe;      // e.g. L"cs2.exe"
    std::wstring preset;   // Sonar game-channel preset: its ID or name
    std::wstring spatial;  // per-game spatial audio override: "", "on", "off"
    int volBoost = -1;     // per-game Volume Boost Gain in dB (-1 = follow global)
    std::wstring smartVol;  // per-game smart volume override: "", "on", "off"
};

std::wstring FromUtf8(const std::string& bytes) {
    if (bytes.empty()) return {};
    int size = MultiByteToWideChar(CP_UTF8, 0, bytes.c_str(), (int)bytes.size(),
                                   nullptr, 0);
    std::wstring result(size, L'\0');
    MultiByteToWideChar(CP_UTF8, 0, bytes.c_str(), (int)bytes.size(),
                        result.data(), size);
    return result;
}

std::string ToUtf8(const std::wstring& text) {
    if (text.empty()) return {};
    int size = WideCharToMultiByte(CP_UTF8, 0, text.c_str(), (int)text.size(),
                                   nullptr, 0, nullptr, nullptr);
    std::string result(size, '\0');
    WideCharToMultiByte(CP_UTF8, 0, text.c_str(), (int)text.size(),
                        result.data(), size, nullptr, nullptr);
    return result;
}

std::wstring Trim(const std::wstring& text) {
    size_t b = 0, e = text.size();
    while (b < e && iswspace(text[b])) b++;
    while (e > b && iswspace(text[e - 1])) e--;
    return text.substr(b, e - b);
}

// ---- minimal JSON field scanning (the Sonar API responses are flat enough)

std::string FindFieldValue(const std::string& json, size_t from,
                           const std::string& field) {
    std::string key = "\"" + field + "\":\"";
    size_t pos = json.find(key, from);
    if (pos == std::string::npos) return {};
    pos += key.size();
    std::string value;
    while (pos < json.size()) {
        char c = json[pos];
        if (c == '\\' && pos + 1 < json.size()) {
            value.push_back(json[pos + 1]);
            pos += 2;
            continue;
        }
        if (c == '"') break;
        value.push_back(c);
        pos++;
    }
    return value;
}

// Position of the next top-level-ish "id" marker after `from`.
size_t NextIdPos(const std::string& json, size_t from) {
    return json.find("\"id\":\"", from);
}

std::vector<Preset> ParseConfigs(const std::string& json) {
    std::vector<Preset> result;
    size_t pos = 0;
    while (true) {
        size_t idPos = NextIdPos(json, pos);
        if (idPos == std::string::npos) break;
        Preset preset;
        preset.id = FindFieldValue(json, idPos, "id");
        preset.name = FromUtf8(FindFieldValue(json, idPos, "name"));
        preset.device = FindFieldValue(json, idPos, "virtualAudioDevice");
        if (!preset.id.empty() && !preset.name.empty()) {
            result.push_back(std::move(preset));
        }
        pos = idPos + 6;
    }
    return result;
}

// Current preset selected on a channel, by device name ("game").
std::string ParseSelectedFor(const std::string& json, const std::string& device) {
    size_t pos = 0;
    while (true) {
        size_t idPos = NextIdPos(json, pos);
        if (idPos == std::string::npos) break;
        if (FindFieldValue(json, idPos, "virtualAudioDevice") == device) {
            return FindFieldValue(json, idPos, "id");
        }
        pos = idPos + 6;
    }
    return {};
}

// Extracts the raw JSON text of the array element whose "id" equals `id`.
bool ExtractConfigObject(const std::string& json, const std::string& id,
                         std::string* out) {
    size_t pos = json.find('{');
    while (pos != std::string::npos) {
        int depth = 0;
        bool inStr = false, esc = false;
        size_t end = pos;
        for (size_t i = pos; i < json.size(); i++) {
            char c = json[i];
            if (esc) { esc = false; continue; }
            if (inStr && c == '\\') { esc = true; continue; }
            if (c == '"') { inStr = !inStr; continue; }
            if (inStr) continue;
            if (c == '{') depth++;
            else if (c == '}' && --depth == 0) { end = i; break; }
        }
        std::string obj = json.substr(pos, end - pos + 1);
        if (obj.find("\"id\":\"" + id + "\"") != std::string::npos) {
            *out = std::move(obj);
            return true;
        }
        pos = json.find('{', end + 1);
    }
    return false;
}

// Reads the boolean virtualSurroundState inside a config object. Returns false
// when the field is missing or not a plain true/false (e.g. null).
bool ReadSpatialState(const std::string& obj, bool* out) {
    static const char kKey[] = "\"virtualSurroundState\":";
    size_t pos = obj.find(kKey);
    if (pos == std::string::npos) return false;
    pos += sizeof(kKey) - 1;
    while (pos < obj.size() && isspace((unsigned char)obj[pos])) pos++;
    if (obj.compare(pos, 4, "true") == 0) { *out = true; return true; }
    if (obj.compare(pos, 5, "false") == 0) { *out = false; return true; }
    return false;
}

// Replaces the virtualSurroundState value in a config object string. Returns
// the modified text, or an empty string when the field cannot be edited.
std::string SetSpatialState(const std::string& obj, bool on) {
    static const char kKey[] = "\"virtualSurroundState\":";
    size_t pos = obj.find(kKey);
    if (pos == std::string::npos) return {};
    size_t valPos = pos + sizeof(kKey) - 1;
    while (valPos < obj.size() && isspace((unsigned char)obj[valPos])) valPos++;
    size_t tokenLen;
    if (obj.compare(valPos, 4, "true") == 0) tokenLen = 4;
    else if (obj.compare(valPos, 5, "false") == 0) tokenLen = 5;
    else return {};
    return obj.substr(0, valPos) + (on ? "true" : "false") +
           obj.substr(valPos + tokenLen);
}

// Finds a nested object `"key":{...}` at/after `from`, not past `limit`.
// Returns its span including the braces; false when absent or unbalanced.
bool FindNestedObject(const std::string& s, size_t from, size_t limit,
                      const std::string& key, size_t* start, size_t* end) {
    std::string needle = "\"" + key + "\":";
    size_t pos = s.find(needle, from);
    if (pos == std::string::npos || pos >= limit) return false;
    pos += needle.size();
    while (pos < limit && isspace((unsigned char)s[pos])) pos++;
    if (pos >= limit || s[pos] != '{') return false;
    int depth = 0;
    bool inStr = false, esc = false;
    size_t i = pos;
    for (; i < limit; i++) {
        char c = s[i];
        if (esc) { esc = false; continue; }
        if (inStr && c == '\\') { esc = true; continue; }
        if (c == '"') { inStr = !inStr; continue; }
        if (inStr) continue;
        if (c == '{') depth++;
        else if (c == '}' && --depth == 0) break;
    }
    if (i >= limit) return false;
    *start = pos;
    *end = i;
    return true;
}

// Reads a numeric field ("position"/"gain") inside [start, end).
bool ReadNumericField(const std::string& s, size_t start, size_t end,
                      const std::string& key, double* out) {
    std::string needle = "\"" + key + "\":";
    size_t pos = s.find(needle, start);
    if (pos == std::string::npos || pos >= end) return false;
    pos += needle.size();
    while (pos < end && isspace((unsigned char)s[pos])) pos++;
    char* parseEnd = nullptr;
    double value = strtod(s.c_str() + pos, &parseEnd);
    if (parseEnd == s.c_str() + pos) return false;
    *out = value;
    return true;
}

// Replaces a numeric field's value inside [start, end) with `value`.
std::string ReplaceNumericField(const std::string& s, size_t start,
                                size_t end, const std::string& key,
                                double value) {
    std::string needle = "\"" + key + "\":";
    size_t pos = s.find(needle, start);
    if (pos == std::string::npos || pos >= end) return s;
    pos += needle.size();
    while (pos < end && isspace((unsigned char)s[pos])) pos++;
    size_t tokenEnd = pos;
    while (tokenEnd < end && s[tokenEnd] != ',' && s[tokenEnd] != '}') {
        tokenEnd++;
    }
    char buf[32];
    snprintf(buf, sizeof(buf), "%g", value);
    return s.substr(0, pos) + buf + s.substr(tokenEnd);
}

// Reads a string field ("key": "value") inside [start, end).
bool ReadStringField(const std::string& s, size_t start, size_t end,
                     const std::string& key, std::string* out) {
    std::string needle = "\"" + key + "\":";
    size_t pos = s.find(needle, start);
    if (pos == std::string::npos || pos >= end) return false;
    pos += needle.size();
    while (pos < end && isspace((unsigned char)s[pos])) pos++;
    if (pos >= end || s[pos] != '"') return false;
    size_t close = s.find('"', pos + 1);
    if (close == std::string::npos || close >= end) return false;
    *out = s.substr(pos + 1, close - pos - 1);
    return true;
}

// Replaces a string field's value inside [start, end). Returns the modified
// text unchanged when the field is absent.
std::string ReplaceStringField(const std::string& s, size_t start, size_t end,
                               const std::string& key,
                               const std::string& value) {
    std::string needle = "\"" + key + "\":";
    size_t pos = s.find(needle, start);
    if (pos == std::string::npos || pos >= end) return s;
    pos += needle.size();
    while (pos < end && isspace((unsigned char)s[pos])) pos++;
    if (pos >= end || s[pos] != '"') return s;
    size_t close = s.find('"', pos + 1);
    if (close == std::string::npos || close >= end) return s;
    return s.substr(0, pos + 1) + value + s.substr(close);
}

// Sonar's virtual-surround speaker channels. Only their "gain" is written —
// it backs the UI's inverted Distance slider (display 0..100 => stored 12..0).
static const char* kSpatialChannelNames[] = {
    "frontLeft", "frontRight", "center",   "subWoofer",
    "rearLeft",  "rearRight",  "sideLeft", "sideRight",
};

// Writes Sonar's native spatial-audio tuning into the preset object, inside
// its "data" section: formFactor ("headphones"/"speakers"), reverbGainDB
// (-12 Performance .. 0 Immersion) and every channel's gain derived from
// distancePercent (gain = (100 - pct) * 12 / 100). Speaker angles are never
// touched. Returns the modified object text; *changed reports edits made.
std::string ApplySpatialTuning(const std::string& obj, bool headphones,
                               int immersionDb, int distancePercent,
                               bool* changed) {
    *changed = false;
    size_t dStart = 0, dEnd = 0;
    if (!FindNestedObject(obj, 0, obj.size(), "data", &dStart, &dEnd)) {
        return obj;  // no editable data section
    }
    std::string result = obj;

    // formFactor: Headphone/Speaker choice from the Spatial audio UI.
    const std::string wantForm = headphones ? "headphones" : "speakers";
    std::string curForm;
    if (ReadStringField(result, dStart, dEnd, "formFactor", &curForm)) {
        if (curForm != wantForm) {
            result = ReplaceStringField(result, dStart, dEnd, "formFactor",
                                        wantForm);
            *changed = true;
        }
    }

    // reverbGainDB: Performance/Immersion tuning slider.
    double curReverb = 0;
    if (ReadNumericField(result, dStart, dEnd, "reverbGainDB", &curReverb)) {
        if (fabs(curReverb - immersionDb) > 0.05) {
            result = ReplaceNumericField(result, dStart, dEnd, "reverbGainDB",
                                         immersionDb);
            *changed = true;
        }
    }

    // Channel gains: Sonar stores 12..0 while the UI shows Distance 0..100.
    const double wantGain = (100 - distancePercent) * 12.0 / 100.0;
    size_t chStart = 0, chEnd = 0;
    if (!FindNestedObject(result, dStart, dEnd, "virtualSurroundChannels",
                          &chStart, &chEnd)) {
        return result;  // no channel map to tune
    }
    for (const char* name : kSpatialChannelNames) {
        size_t s = 0, e = 0;
        if (!FindNestedObject(result, chStart, chEnd, name, &s, &e)) continue;
        double gain = 0;
        if (!ReadNumericField(result, s, e, "gain", &gain)) continue;
        if (fabs(gain - wantGain) > 0.05) {
            result = ReplaceNumericField(result, s, e, "gain", wantGain);
            *changed = true;
        }
    }
    return result;
}

// Replaces a boolean field ("key": true/false) inside [start, end). Returns
// the modified text and whether an edit was made; unchanged when absent.
std::string ReplaceBoolField(const std::string& s, size_t start, size_t end,
                             const std::string& key, bool on, bool* changed) {
    *changed = false;
    std::string needle = "\"" + key + "\":";
    size_t pos = s.find(needle, start);
    if (pos == std::string::npos || pos >= end) return s;
    pos += needle.size();
    while (pos < end && isspace((unsigned char)s[pos])) pos++;
    size_t tokenLen;
    if (s.compare(pos, 4, "true") == 0) tokenLen = 4;
    else if (s.compare(pos, 5, "false") == 0) tokenLen = 5;
    else return s;
    bool cur = (tokenLen == 4);
    if (cur == on) return s;
    *changed = true;
    return s.substr(0, pos) + (on ? "true" : "false") + s.substr(pos + tokenLen);
}

// ---- HTTP via WinINet

class Http {
  public:
    bool Init() {
        m_session = InternetOpenW(L"SonarManager/1.0", INTERNET_OPEN_TYPE_DIRECT,
                                  nullptr, nullptr, 0);
        return m_session != nullptr;
    }
    ~Http() {
        if (m_session) InternetCloseHandle(m_session);
    }

    bool Get(uint16_t port, const std::string& path, std::string& body) {
        return Request("GET", port, path, {}, &body);
    }
    bool Put(uint16_t port, const std::string& path) {
        std::string body;
        return Request("PUT", port, path, {}, &body);
    }
    bool PutJson(uint16_t port, const std::string& path,
                 const std::string& payload) {
        return Request("PUT", port, path, payload, nullptr);
    }

  private:
    bool Request(const char* method, uint16_t port, const std::string& path,
                 const std::string& payload, std::string* body) {
        HINTERNET conn = InternetConnectW(
            m_session, L"127.0.0.1", port, nullptr, nullptr,
            INTERNET_SERVICE_HTTP, 0, 0);
        if (!conn) return false;
        std::wstring wpath = FromUtf8(path);
        HINTERNET req = HttpOpenRequestW(conn, FromUtf8(method).c_str(),
                                         wpath.c_str(), nullptr, nullptr,
                                         nullptr,
                                         INTERNET_FLAG_RELOAD |
                                             INTERNET_FLAG_NO_CACHE_WRITE,
                                         0);
        bool ok = false;
        if (req) {
            DWORD timeout = kHttpTimeoutMs;
            InternetSetOptionW(req, INTERNET_OPTION_SEND_TIMEOUT, &timeout,
                               sizeof(timeout));
            InternetSetOptionW(req, INTERNET_OPTION_RECEIVE_TIMEOUT, &timeout,
                               sizeof(timeout));
            const wchar_t* headers = payload.empty()
                                         ? nullptr
                                         : L"Content-Type: application/json\r\n";
            BOOL sent = HttpSendRequestW(
                req, headers,
                headers ? (DWORD)-1 : 0,
                payload.empty() ? nullptr
                                : const_cast<char*>(payload.data()),
                payload.empty() ? 0 : (DWORD)payload.size());
            if (sent) {
                char buffer[4096];
                DWORD downloaded = 0;
                std::string accumulated;
                while (InternetReadFile(req, buffer, sizeof(buffer),
                                        &downloaded) &&
                       downloaded > 0) {
                    accumulated.append(buffer, downloaded);
                }
                if (body) *body = std::move(accumulated);
                ok = true;
            }
            InternetCloseHandle(req);
        }
        InternetCloseHandle(conn);
        return ok;
    }

    HINTERNET m_session = nullptr;
};

// ---- Sonar port discovery

std::vector<DWORD> SteelSeriesPids() {
    std::vector<DWORD> pids;
    HANDLE snapshot = CreateToolhelp32Snapshot(TH32CS_SNAPPROCESS, 0);
    if (snapshot == INVALID_HANDLE_VALUE) return pids;
    PROCESSENTRY32W entry{};
    entry.dwSize = sizeof(entry);
    for (BOOL more = Process32FirstW(snapshot, &entry); more;
         more = Process32NextW(snapshot, &entry)) {
        if (_wcsnicmp(entry.szExeFile, L"SteelSeriesSonar", 16) == 0) {
            pids.push_back(entry.th32ProcessID);
        }
    }
    CloseHandle(snapshot);
    return pids;
}

bool ValidatePort(Http& http, uint16_t port) {
    std::string body;
    if (!http.Get(port, "/configs", body)) return false;
    return body.size() > 2 && body[0] == '[' &&
           body.find("\"virtualAudioDevice\"") != std::string::npos;
}

// Listens on IPv4 TCP for the given PIDs; returns candidate ports.
std::vector<uint16_t> ListeningPorts(const std::vector<DWORD>& pids) {
    std::vector<uint16_t> ports;
    if (pids.empty()) return ports;
    ULONG size = 0;
    if (GetExtendedTcpTable(nullptr, &size, TRUE, AF_INET,
                            TCP_TABLE_OWNER_PID_LISTENER, 0) !=
        ERROR_INSUFFICIENT_BUFFER) {
        return ports;
    }
    std::vector<BYTE> buffer(size);
    auto table = (MIB_TCPTABLE_OWNER_PID*)buffer.data();
    if (GetExtendedTcpTable(table, &size, TRUE, AF_INET,
                            TCP_TABLE_OWNER_PID_LISTENER, 0) != NO_ERROR) {
        return ports;
    }
    const std::unordered_set<DWORD> pidSet(pids.begin(), pids.end());
    for (DWORD i = 0; i < table->dwNumEntries; i++) {
        auto& row = table->table[i];
        if (pidSet.count(row.dwOwningPid)) {
            uint16_t port = (uint16_t)((row.dwLocalPort >> 8) |
                                       (row.dwLocalPort << 8));
            ports.push_back(port);
        }
    }
    return ports;
}

bool DiscoverSonarPort(Http& http, uint16_t* port) {
    auto pids = SteelSeriesPids();
    if (pids.empty()) return false;
    for (uint16_t candidate : ListeningPorts(pids)) {
        if (ValidatePort(http, candidate)) {
            *port = candidate;
            return true;
        }
    }
    return false;
}

// ---- settings parsing

struct Settings {
    std::vector<Mapping> games;    // per-game rows from the Games list
                                   // (exe empty = auto-match whitelist entry)
    bool autoMatch = true;         // recognize games without explicit triggers
    bool spatialAudio = false;     // force virtual surround on for applied presets
    std::wstring spatialFormFactor = L"Headphone";  // Headphone/Speaker mode
    int spatialImmersionDb = -6;   // reverbGainDB: -12 Performance .. 0 Immersion
    int spatialDistancePercent = 100;  // inverted channel gain, Sonar UI style
    int volumeBoostDb = 0;       // generalGain written to applied presets (0-12)
    bool smartVolumeEnabled = false;   // smartVolume.enabled on applied presets
    int smartVolumeLevelPercent = 0;   // smartVolume.volumeLevel as percent
    bool micAudioEnabled = false;      // write microphone processing settings
    int noiseGateThresholdDb = -60;    // noiseGateState.value (dB)
    bool noiseGateEnabled = true;      // noiseGateState.enabled
    bool noiseGateAutoCompute = false; // automaticNoiseGateState.enabled
    bool clearcastAiEnabled = false;   // noiseCancelingState.enabled
    int clearcastAiIntensity = 90;     // noiseCancelingState.value as percent (0-100)
    bool compressorEnabled = false;    // volumeStabilizerState.enabled
    int compressorLevel = 0;           // volumeStabilizerState.value as percent (0-100)
    bool writePresetAudioSettings = false;  // store audio fields when switching presets
    std::wstring defaultPreset;    // applied when no game is running
    std::unordered_set<std::wstring> excludedProcesses;  // lowercased exe names, no extension
    DWORD intervalMs = 5000;
};

// Check interval (seconds) is the master lever of the mod: every periodic
// activity sleeps on this single value, so one setting governs all checks.
DWORD GetCurrentIntervalMs() {
    LONG interval = Wh_GetIntSetting(L"generalSettings.checkIntervalSeconds");
    // Widen before multiplying so an out-of-range value can't overflow int;
    // the clamp below then brings it back into kMin..kMaxIntervalMs.
    DWORD ms = (DWORD)((long long)interval * 1000);
    if (ms < kMinIntervalMs) ms = kMinIntervalMs;
    if (ms > kMaxIntervalMs) ms = kMaxIntervalMs;
    return ms;
}

Settings ReadSettings() {
    Settings settings{};
    for (int i = 0;; i++) {
        wchar_t* presetPtr = const_cast<wchar_t*>(
            Wh_GetStringSetting(L"games[%d].preset", i));
        std::wstring preset = presetPtr ? presetPtr : L"";
        if (presetPtr) Wh_FreeStringSetting(presetPtr);
        wchar_t* procPtr = const_cast<wchar_t*>(
            Wh_GetStringSetting(L"games[%d].process", i));
        std::wstring process = procPtr ? procPtr : L"";
        if (procPtr) Wh_FreeStringSetting(procPtr);
        wchar_t* spatialPtr = const_cast<wchar_t*>(
            Wh_GetStringSetting(L"games[%d].spatial", i));
        std::wstring spatial = spatialPtr ? spatialPtr : L"";
        if (spatialPtr) Wh_FreeStringSetting(spatialPtr);
        // volumeBoostDb is a number: read it as an int. The end-of-array check
        // below uses only the string fields, so an int read cannot break it.
        LONG volBoost = Wh_GetIntSetting(L"games[%d].volumeBoostDb", i);
        if (volBoost < -1 || volBoost > 12) {
            volBoost = -1;  // out of range means "follow the global value"
        }
        wchar_t* smartVolPtr = const_cast<wchar_t*>(
            Wh_GetStringSetting(L"games[%d].smartVolume", i));
        std::wstring smartVol = smartVolPtr ? smartVolPtr : L"";
        if (smartVolPtr) Wh_FreeStringSetting(smartVolPtr);
        preset = Trim(preset);
        process = Trim(process);
        spatial = Trim(spatial);
        smartVol = Trim(smartVol);
        if (_wcsicmp(spatial.c_str(), L"on") != 0 &&
            _wcsicmp(spatial.c_str(), L"off") != 0) {
            spatial.clear();  // anything else means "follow the global setting"
        }
        if (_wcsicmp(smartVol.c_str(), L"on") != 0 &&
            _wcsicmp(smartVol.c_str(), L"off") != 0) {
            smartVol.clear();  // anything else means "follow the global setting"
        }
        // End-of-array test uses only the string fields: the engine writes
        // schema defaults for every array slot, so an int-based existence
        // check can never tell a missing key from an explicit zero.
        if (preset.empty() && process.empty() && spatial.empty() &&
            smartVol.empty()) break;  // end of array
        if (!preset.empty()) {
            settings.games.push_back({std::move(process), std::move(preset),
                                      std::move(spatial), volBoost,
                                      std::move(smartVol)});
        } else {
            settings.games.push_back(
                {std::move(process), L"", std::move(spatial),
                 volBoost, std::move(smartVol)});
        }
    }
    settings.autoMatch = Wh_GetIntSetting(L"generalSettings.autoMatch") != 0;
    settings.spatialAudio = Wh_GetIntSetting(L"spatialSettings.enabled") != 0;
    PCWSTR formFactor = Wh_GetStringSetting(L"spatialSettings.formFactor");
    if (formFactor) {
        std::wstring mode(formFactor);
        Wh_FreeStringSetting(formFactor);
        settings.spatialFormFactor =
            _wcsicmp(mode.c_str(), L"Speaker") == 0 ? L"Speaker" : L"Headphone";
    }
    LONG immersionDb = Wh_GetIntSetting(L"spatialSettings.immersionDb");
    if (immersionDb < -12) immersionDb = -12;
    if (immersionDb > 0) immersionDb = 0;
    settings.spatialImmersionDb = immersionDb;
    LONG distancePct = Wh_GetIntSetting(L"spatialSettings.distancePercent");
    if (distancePct < 0) distancePct = 0;
    if (distancePct > 100) distancePct = 100;
    settings.spatialDistancePercent = distancePct;
    LONG boostDb = Wh_GetIntSetting(L"volumeSettings.volumeBoostDb");
    if (boostDb < 0) boostDb = 0;
    if (boostDb > 12) boostDb = 12;
    settings.volumeBoostDb = boostDb;
    settings.smartVolumeEnabled = Wh_GetIntSetting(L"volumeSettings.smartVolumeEnabled") != 0;
    LONG smartLevelPct = Wh_GetIntSetting(L"volumeSettings.smartVolumeLevelPercent");
    if (smartLevelPct < 0) smartLevelPct = 0;
    if (smartLevelPct > 100) smartLevelPct = 100;
    settings.smartVolumeLevelPercent = smartLevelPct;
    settings.micAudioEnabled = Wh_GetIntSetting(L"micSettings.enabled") != 0;
    LONG noiseGateDb = Wh_GetIntSetting(L"micSettings.noiseGateThresholdDb");
    if (noiseGateDb < -100 || noiseGateDb > 0) noiseGateDb = -60;
    settings.noiseGateThresholdDb = noiseGateDb;
    settings.noiseGateEnabled = Wh_GetIntSetting(L"micSettings.noiseGateEnabled") != 0;
    settings.noiseGateAutoCompute = Wh_GetIntSetting(L"micSettings.noiseGateAutoCompute") != 0;
    settings.clearcastAiEnabled = Wh_GetIntSetting(L"micSettings.clearcastAiEnabled") != 0;
    settings.clearcastAiIntensity = Wh_GetIntSetting(L"micSettings.clearcastAiIntensity");
    if (settings.clearcastAiIntensity < 0) settings.clearcastAiIntensity = 0;
    if (settings.clearcastAiIntensity > 100) settings.clearcastAiIntensity = 100;
    settings.compressorEnabled = Wh_GetIntSetting(L"micSettings.compressorEnabled") != 0;
    settings.compressorLevel = Wh_GetIntSetting(L"micSettings.compressorLevel");
    if (settings.compressorLevel < 0) settings.compressorLevel = 0;
    if (settings.compressorLevel > 100) settings.compressorLevel = 100;
    settings.writePresetAudioSettings =
        Wh_GetIntSetting(L"generalSettings.writePresetAudioSettings") != 0;
    PCWSTR def = Wh_GetStringSetting(L"generalSettings.defaultPreset");
    if (def) {
        settings.defaultPreset = Trim(std::wstring(def));
        Wh_FreeStringSetting(def);
    }
    // Excluded programs: comma/semicolon/newline separated exe names. Each
    // item is lowercased and accepted with or without the .exe extension, so
    // "FortFirewall.exe" and "fortfirewall" both work.
    PCWSTR excl = Wh_GetStringSetting(L"generalSettings.excludedProcesses");
    if (excl) {
        std::wstring list(excl);
        Wh_FreeStringSetting(excl);
        size_t pos = 0;
        while (pos <= list.size()) {
            size_t sep = list.find_first_of(L",;\r\n", pos);
            std::wstring item = Trim(sep == std::wstring::npos
                                        ? list.substr(pos)
                                        : list.substr(pos, sep - pos));
            if (!item.empty()) {
                for (wchar_t& ch : item) ch = (wchar_t)towlower(ch);
                size_t dot = item.rfind(L'.');
                if (dot != std::wstring::npos &&
                    _wcsicmp(item.c_str() + dot, L".exe") == 0) {
                    item.erase(dot);
                }
                if (!item.empty()) {
                    settings.excludedProcesses.insert(std::move(item));
                }
            }
            if (sep == std::wstring::npos) break;
            pos = sep + 1;
        }
    }
    settings.intervalMs = GetCurrentIntervalMs();
    return settings;
}

// ---- worker

HANDLE g_stopEvent;
HANDLE g_wakeEvent;       // auto-reset; signaled when settings change
HANDLE g_foregroundEvent;  // auto-reset; signaled by the foreground win-event hook
HANDLE g_echoWakeEvent;   // auto-reset; same, for the echo-fix thread only
std::atomic<bool> g_stopRequested{false};
HANDLE g_workerThread;
HANDLE g_echoFixThread;
HWINEVENTHOOK g_foregroundHook;

// Win-event callback for EVENT_SYSTEM_FOREGROUND. With WINEVENT_OUTOFCONTEXT
// it runs on the worker thread through its message pump, so it only pokes an
// event; the loop then does a local process scan right away (event-driven
// detection, no polling). Bursts of foreground changes coalesce on the
// auto-reset event.
void WINAPI ForegroundWinEventProc(HWINEVENTHOOK, DWORD, HWND, LONG, LONG,
                                   DWORD, DWORD) {
    SetEvent(g_foregroundEvent);
}

// ---- $dynamicSelect option helpers (pre-2.0 compatible)
// Windhawk 2.0 declares Wh_SetDynamicSelectOption & friends in a header that
// older compilers don't have, so the options are written directly to local
// storage under ::wh_select_option::<path>::<value> with Wh_SetStringValue /
// Wh_DeleteValue, which every version has. The list of values published per
// path is kept in local storage too — one key per item plus a count, the same
// way the echo-fix mute records are stored — so stale options are cleaned up
// on the next refresh even after a mod restart (the store itself can't be
// listed). One value per key also survives portable Windhawk intact, which
// collapses line breaks in strings stored as a single blob.

void PublishDynamicSelectOptions(
    PCWSTR settingPath,
    const std::vector<std::pair<std::wstring, std::wstring>>& options) {
    std::wstring path = settingPath ? settingPath : L"";
    wchar_t countKey[512];
    _snwprintf(countKey, ARRAYSIZE(countKey), L"::wh_select_option_count::%s",
               path.c_str());
    const int knownCount = Wh_GetIntValue(countKey, 0);

    // Remove the values published by the previous refresh.
    for (int i = 0; i < knownCount; i++) {
        wchar_t itemKey[512];
        _snwprintf(itemKey, ARRAYSIZE(itemKey),
                   L"::wh_select_option_list::%s::%d", path.c_str(), i);
        wchar_t value[256];
        if (Wh_GetStringValue(itemKey, value, ARRAYSIZE(value)) > 0) {
            std::wstring name =
                L"::wh_select_option::" + path + L"::" + value;
            Wh_DeleteValue(name.c_str());
        }
    }

    // Publish the new set and remember it for the next refresh. Option values
    // are Sonar preset IDs (or "" for "none"), never display names, so a name
    // containing "=" or a line break can't corrupt a stored key.
    int index = 0;
    for (const auto& option : options) {
        const std::wstring& value = option.first;
        std::wstring name = L"::wh_select_option::" + path + L"::" + value;
        Wh_SetStringValue(name.c_str(), option.second.c_str());
        wchar_t itemKey[512];
        _snwprintf(itemKey, ARRAYSIZE(itemKey),
                   L"::wh_select_option_list::%s::%d", path.c_str(), index);
        Wh_SetStringValue(itemKey, value.c_str());
        ++index;
    }
    Wh_SetIntValue(countKey, index);
}

// Fills the Games list and Default preset dropdowns with Sonar's current game
// presets, so the UI offers a real choice instead of free text. Option values
// are preset IDs (stable across renames), labels are the display names. Only
// rewritten when the preset set actually changes. On Windhawk 1.x these fields
// render as plain text boxes; the published options only become dropdowns on
// 2.0+.
void RefreshGamePresetOptions(const std::vector<Preset>& presets) {
    static std::vector<std::wstring> lastKeys;  // id + name per game preset
    std::vector<std::wstring> keys;
    for (const auto& preset : presets) {
        if (preset.device != "game") continue;
        std::wstring key = FromUtf8(preset.id);
        key.push_back(L'\x1');  // separator that can't appear in an ID/name
        key += preset.name;     // names included so a rename refreshes labels
        keys.push_back(std::move(key));
    }
    if (keys == lastKeys) return;  // unchanged since the previous refresh
    lastKeys = std::move(keys);

    std::vector<std::pair<std::wstring, std::wstring>> gameOptions;
    for (const auto& preset : presets) {
        if (preset.device != "game") continue;
        gameOptions.emplace_back(FromUtf8(preset.id), preset.name);
    }
    PublishDynamicSelectOptions(L"games.preset", gameOptions);

    // Default preset dropdown: same list plus an explicit "none" entry.
    std::vector<std::pair<std::wstring, std::wstring>> defaultOptions =
        gameOptions;
    defaultOptions.emplace_back(L"", L"(None - leave Sonar untouched)");
    PublishDynamicSelectOptions(L"generalSettings.defaultPreset",
                                defaultOptions);
}

// True when a configured preset reference — a dropdown value (Sonar preset ID)
// or a legacy free-text name — points at this preset.
bool SamePresetKey(const std::wstring& key, const Preset& preset) {
    return _wcsicmp(key.c_str(), FromUtf8(preset.id).c_str()) == 0 ||
           _wcsicmp(key.c_str(), preset.name.c_str()) == 0;
}

// Finds a game-channel preset by ID or (legacy) name.
bool FindGamePreset(const std::vector<Preset>& presets,
                    const std::wstring& key, Preset* out) {
    for (const auto& preset : presets) {
        if (preset.device == "game" && SamePresetKey(key, preset)) {
            *out = preset;
            return true;
        }
    }
    return false;
}

// First mapping whose exe is running wins.
bool MatchRunningGame(const std::vector<Mapping>& mappings,
                      const std::unordered_set<std::wstring>& excluded,
                      Mapping* out) {
    if (mappings.empty()) return false;

    auto lower = [](const std::wstring& text) {
        std::wstring result;
        for (wchar_t ch : text) result.push_back((wchar_t)towlower(ch));
        return result;
    };

    // Lowercased exe names of the mapped games, for O(1) membership tests.
    std::unordered_set<std::wstring> wanted;
    wanted.reserve(mappings.size());
    for (const auto& mapping : mappings) {
        std::wstring name = lower(mapping.exe);
        if (!name.empty()) wanted.insert(name);
    }

    HANDLE snapshot = CreateToolhelp32Snapshot(TH32CS_SNAPPROCESS, 0);
    if (snapshot == INVALID_HANDLE_VALUE) return false;
    std::unordered_set<std::wstring> running;
    PROCESSENTRY32W entry{};
    entry.dwSize = sizeof(entry);
    for (BOOL more = Process32FirstW(snapshot, &entry); more;
         more = Process32NextW(snapshot, &entry)) {
        std::wstring name = lower(entry.szExeFile);
        // User-excluded programs never trigger any mapping. Compare with and
        // without the .exe extension so both spellings work.
        size_t dot = name.rfind(L'.');
        if (dot != std::wstring::npos &&
            _wcsicmp(name.c_str() + dot, L".exe") == 0) {
            if (excluded.count(name.substr(0, dot))) continue;
        } else if (excluded.count(name)) {
            continue;
        }
        if (wanted.count(name)) running.insert(name);
    }
    CloseHandle(snapshot);

    // Preserve "first mapping in the list wins" ordering.
    for (const auto& mapping : mappings) {
        if (running.count(lower(mapping.exe))) {
            *out = mapping;
            return true;
        }
    }
    return false;
}

// ---- automatic game matching

std::wstring NormalizeForMatch(const std::wstring& text) {
    std::wstring result;
    for (wchar_t ch : text) {
        if (iswalnum(ch)) {
            result.push_back((wchar_t)towlower(ch));
        } else if (!result.empty() && result.back() != L' ') {
            result.push_back(L' ');
        }
    }
    while (!result.empty() && result.back() == L' ') result.pop_back();
    return result;
}

bool IsGenericMatchWord(const std::wstring& word) {
    static const std::unordered_set<std::wstring> kGeneric = {
        L"pro",   L"preset",  L"by",
        L"the",   L"of",      L"and",
        L"for",   L"with",    L"game",
        L"gaming", L"edition", L"custom",
        L"default", L"music", L"movie",
        L"audio", L"sound",   L"settings",
        L"microsoft", L"windows", L"operating",
        L"system", L"software", L"tools",
        // common tech/english words that show up in
        // process names and must not trigger matching
        L"shell",  L"host",   L"time",
        L"hallow", L"cross",  L"device",
        L"resume", L"share",  L"client",
        L"server", L"agent",  L"update",
        L"center", L"control", L"panel"};
    return kGeneric.count(word) != 0;
}

// Preset-name words that can identify a game (4+ chars, not generic).
std::vector<std::wstring> PresetMatchWords(const std::wstring& normalizedName) {
    std::vector<std::wstring> words;
    size_t pos = 0;
    while (pos < normalizedName.size()) {
        size_t space = normalizedName.find(L' ', pos);
        std::wstring word = normalizedName.substr(
            pos, space == std::wstring::npos ? std::wstring::npos : space - pos);
        if (space == std::wstring::npos) pos = normalizedName.size() + 1;
        else pos = space + 1;
        if (word.size() >= 4 && !IsGenericMatchWord(word)) words.push_back(word);
    }
    return words;
}

// Preset-name words of exactly 3 characters that can identify a game by an
// exact whole-token match ("CS2 Pro Preset" -> "cs2", "DayZ" -> "dayz").
// Shorter fragments are too noisy to trust on their own.
std::vector<std::wstring> PresetShortWords(const std::wstring& normalizedName) {
    std::vector<std::wstring> words;
    size_t pos = 0;
    while (pos < normalizedName.size()) {
        size_t space = normalizedName.find(L' ', pos);
        std::wstring word = normalizedName.substr(
            pos, space == std::wstring::npos ? std::wstring::npos : space - pos);
        if (space == std::wstring::npos) pos = normalizedName.size() + 1;
        else pos = space + 1;
        if (word.size() == 3 && !IsGenericMatchWord(word)) words.push_back(word);
    }
    return words;
}


// Curated preset -> executable alias table. Many games ship executables that
// share no words with their store name ("Baldur's Gate 3" -> bg3.exe,
// "War Thunder" -> aces.exe), so name matching alone can never detect them.
// These aliases let the auto-matcher recognize such games without any Games
// list entry. Keys are matched against the normalized preset name.
const std::vector<std::wstring>& PresetExeAliases(const std::wstring& normalizedName) {
    static const std::unordered_map<std::wstring, std::vector<std::wstring>>* table = [] {
                static const wchar_t kRawText[] =
            L"ARC Raiders\tpioneer\n"
            L"Alone in the Dark\taitd\n"
            L"Apex Legends\tr5apex|apexlegends\n"
            L"Ark survival evolved\tarkascended|shootergame\n"
            L"Baldur's Gate 3\tbg3\n"
            L"Battlefield 2042\tbf2042\n"
            L"Battlefield™ 6\tbf6\n"
            L"Clair Obscur: Expedition 33\tsandfall\n"
            L"Deep Rock Galactic: Rogue Core\tfsd|roguecore\n"
            L"Doki Doki Literature Club!\tddlc\n"
            L"Dragon's Dogma 2\tdd2|dragonsdogma\n"
            L"Dungeon Fighter Online\tdfo\n"
            L"EA Sports FC™ 24\teasfc24|fc24\n"
            L"EA Sports FC™ 25\teasfc25|fc25\n"
            L"EA SPORTS FC™ 26\teasfc26|fc26\n"
            L"EA Sports FC™ 27\teasfc27|fc27\n"
            L"Final Fantasy XIV Online\tffxiv\n"
            L"Final Fantasy XVI\tffxvi\n"
            L"Flat\thuman\n"
            L"GTA V\tgtav|gta5|playgtav|fivem\n"
            L"God of War Ragnarök\tragnarok|gowragnarok\n"
            L"Grounded\tmaine\n"
            L"Guild Wars 2\tgw2\n"
            L"Hell Let Loose\thll\n"
            L"Hell Let Loose: Vietnam\thllvietnam\n"
            L"Mortal Kombat 1\tmk1|mortalkombat\n"
            L"NBA 2K24\tnba2k\n"
            L"No Man's Sky\tnms\n"
            L"Persona 3 Reload\tp3r\n"
            L"Red Dead Redemption 2\trdr2\n"
            L"Resident Evil 2 Remake\tre2\n"
            L"Resident Evil 3 Remake\tre3\n"
            L"Resident Evil 7 Biohazard\tre7\n"
            L"Resident Evil Requiem\tre9\n"
            L"Resident Evil Village\tre8\n"
            L"S.T.A.L.K.E.R. 2: Heart of Chornobyl\tstalker\n"
            L"SILENT HILL f\tshf\n"
            L"Stellar Blade™\tsb|stellarblade\n"
            L"Team Fortress 2\thl2tf|hl2\n"
            L"The Elder Scrolls Online\teso64|eso\n"
            L"The First Berserker: Khazan\tkhazan|bbq\n"
            L"The Last of Us Part II Remastered\ttlou2\n"
            L"The last of us Part I\ttlou1|thelastofuspart1\n"
            L"The Outlast Trials\tolgame\n"
            L"The finals\tdiscovery\n"
            L"Throne and Liberty\ttnlpc\n"
            L"War Thunder\taces\n"
            L"World of Warcraft\twow64|wow\n"
            L"CS:GO Pro Preset\tcsgo\n"
            L"CS2 Pro Preset\tcs2\n"
            L"Bombanana!\tbanana\n"
            L"RV There Yet?\tride\n"
            L"Infinity Nikki\tinfinitynikki|x6game\n"
            L"Slay the Spire 2\tsts2\n"
            L"Splitgate\tportalwars\n"
            L"#Blud\tblud\n"
            L"007 First Light\tfirstlight\n"
            L"Ace Combat 8: Wings of theve\tacecombat8\n"
            L"Aion 2\taion2\n"
            L"Aniimo\taniimo\n"
            L"Atlas Fallen\tatlasfallen\n"
            L"Backrooms: Escape Together\tbetgame\n"
            L"DEAD OR ALIVE Xtreme\tdoax\n"
            L"Dragon Age™: The Veilguard\tveilguard|dragonagetheveilguard\n"
            L"Dragon Quest III HD-2D Remake\tdqiii\n"
            L"Dragon Quest VII Reimagined\tdq7r\n"
            L"Enotria: The last song\tenotria\n"
            L"FATAL FURY: City of the Wolves\tcotw\n"
            L"Far Far West\tfarfarwest\n"
            L"Forza Horizon 6\tforzahorizon6\n"
            L"Gears of War: E-Day\tgoweday\n"
            L"Gray Zone Warfare\tgzw|gzwclient\n"
            L"Gundam Breaker 4\tgb4\n"
            L"Kunitsu-Gami: Path of the Goddess\tkunitsugami\n"
            L"Last Epoch\tlastepoch\n"
            L"Like a Dragon: Infinite Wealth\tlikeadragon8\n"
            L"Like a Dragon: Pirate Yakuza in Hawaii\tlikeadragonpirates\n"
            L"MARVEL Tōkon: Fighting Souls\tmtfs\n"
            L"Madden NFL 25\tmadden25\n"
            L"Mortal Shell II\tmortalshell2\n"
            L"Nioh 3\tnioh3\n"
            L"PUBG: BATTLEGROUNDS\ttslgame|execpubg\n"
            L"Payday 3\tpayday3\n"
            L"Persona5: The Phantom X\tp5x\n"
            L"Phantom Blade Zero\tpbz\n"
            L"Prince of Persia The Lost Crown\tthelostcrown\n"
            L"Remnant II\tremnant2\n"
            L"STAR WARS Zero Company™\tswzerocompany\n"
            L"Sea of Thieves\tsotgame|sot\n"
            L"Shin Megami Tensei 5: Vengeance\tsmt5v\n"
            L"Silent Hill 2\tsh2\n"
            L"Skull and Bones\tskullandbones\n"
            L"Splitgate 2\tportalwars2\n"
            L"Suicide Squad: Kill the Justice League\tsuicidesquad|ktjl\n"
            L"Teenage Mutant Ninja Turtles: Splintered Fate\ttmntsf\n"
            L"The Sinking City 2\ttsc2|thesinkingcity2\n"
            L"Tony Hawk's™ Pro Skater™ 3 + 4\tthps\n"
            L"Tales of Kenzera: ZAU\tzau\n"
            L"Virtua Fighter 5 R.E.V.O World Stage\tvfrevo\n"
            L"WWE 2K25\twwe2k25|wwe2k\n"
            L"Meccha Chameleon\tpenguinhotel\n"
            L"LEGO® Horizon Adventures™\tglow\n"
            L"AION\taion\n"
            L"Assassin's Creed Origins\taco|acorigins\n"
            L"Commandos: Origins\tcommandosorigins|commandos\n";
        auto* built = new std::unordered_map<std::wstring, std::vector<std::wstring>>();
        size_t index = 0;
        std::wstring line;
        const wchar_t* p = kRawText;
        while (true) {
            wchar_t c = *p++;
            if (c == L'\n' || c == L'\0') {
                if (!line.empty()) {
                    size_t tab = line.find(L'\t');
                    std::wstring name = (tab == std::wstring::npos) ? line : line.substr(0, tab);
                    std::vector<std::wstring> aliases;
                    if (tab != std::wstring::npos && tab + 1 < line.size()) {
                        size_t start = tab + 1;
                        while (true) {
                            size_t bar = line.find(L'|', start);
                            if (bar == std::wstring::npos) { aliases.push_back(line.substr(start)); break; }
                            aliases.push_back(line.substr(start, bar - start));
                            start = bar + 1;
                        }
                    }
                    ++index;
                    (*built)[NormalizeForMatch(name)] = aliases;
                }
                line.clear();
                if (c == L'\0') break;
            } else {
                line.push_back(c);
            }
        }
        return built;
    }();
    static const std::vector<std::wstring> empty;
    auto it = table->find(normalizedName);
    return it != table->end() ? it->second : empty;
}

// Splits an identifier into lowercase word tokens: non-alphanumeric separators
// and camelCase boundaries. Prevents fused names like "windhawk" from matching
// the standalone word "hawk".
std::vector<std::wstring> TokenizeIdentifier(const std::wstring& text) {
    std::vector<std::wstring> tokens;
    std::wstring token;
    auto push = [&tokens, &token]() {
        if (!token.empty()) {
            std::wstring lower;
            for (wchar_t ch : token) lower.push_back((wchar_t)towlower(ch));
            tokens.push_back(lower);
            token.clear();
        }
    };
    for (wchar_t ch : text) {
        if (!iswalnum(ch)) { push(); continue; }
        // camelCase boundary: split before an uppercase char only when the
        // token so far contains a lowercase letter — keeps ALL-CAPS names like
        // "VALORANT" as one token instead of single letters.
        bool hasLower = false;
        for (wchar_t t : token) {
            if (iswlower(t)) { hasLower = true; break; }
        }
        if (iswupper(ch) && !token.empty() && hasLower) push();
        token.push_back(ch);
    }
    push();
    return tokens;
}

// ProductName / FileDescription stored inside an exe file.

void QueryVersionStrings(const std::wstring& exePath, std::wstring* product,
                         std::wstring* description) {
    DWORD dummy = 0;
    DWORD len = GetFileVersionInfoSizeW(exePath.c_str(), &dummy);
    if (len == 0) return;
    std::vector<BYTE> buffer(len);
    if (!GetFileVersionInfoW(exePath.c_str(), 0, len, buffer.data())) {
 return;
    }

    LPVOID translation = nullptr;
    UINT transLen = 0;
    if (!VerQueryValueW(buffer.data(), L"\\VarFileInfo\\Translation",
                        &translation, &transLen) ||
        transLen < sizeof(WORD) * 2) {
        return;
    }
    WORD lang = ((WORD*)translation)[0];
    WORD codepage = ((WORD*)translation)[1];

    auto query = [&](const wchar_t* field) -> std::wstring {
        wchar_t sub[128];
        swprintf_s(sub, L"\\StringFileInfo\\%04x%04x\\%s", lang, codepage, field);
        LPVOID value = nullptr;
        UINT vlen = 0;
        if (VerQueryValueW(buffer.data(), sub, &value, &vlen) && vlen > 0 &&
            value) {
            // VerQueryValue does NOT guarantee a terminating NUL inside the
            // resource block: bound the scan to vlen so malformed version info
            // can never make wcslen read past the buffer (host crash).
            const wchar_t* w = static_cast<const wchar_t*>(value);
            size_t maxChars = vlen / sizeof(wchar_t);
            size_t n = 0;
            while (n < maxChars && w[n] != L'\0') ++n;
            return std::wstring(w, n);
        }
        return {};
    };
    *product = query(L"ProductName");
    *description = query(L"FileDescription");
}

// Removes spaces from an already-normalized string for containment tests.
std::wstring SquashSpaces(const std::wstring& text) {
    std::wstring out;
    out.reserve(text.size());
    for (wchar_t ch : text) {
        if (ch != L' ') out.push_back(ch);
    }
    return out;
}

// Bounded Levenshtein check: true when a and b differ by at most maxDist edits.
bool WithinEditDistance(const std::wstring& a, const std::wstring& b, int maxDist) {
    const size_t n = a.size(), m = b.size();
    if ((int)(m > n ? m - n : n - m) > maxDist) return false;
    std::vector<int> prev(m + 1), cur(m + 1);
    for (size_t j = 0; j <= m; j++) prev[j] = (int)j;
    for (size_t i = 1; i <= n; i++) {
        cur[0] = (int)i;
        int rowMin = cur[0];
        for (size_t j = 1; j <= m; j++) {
            int cost = (a[i - 1] == b[j - 1]) ? 0 : 1;
            int best = std::min(prev[j] + 1, cur[j - 1] + 1);
            cur[j] = std::min(best, prev[j - 1] + cost);
            rowMin = std::min(rowMin, cur[j]);
        }
        if (rowMin > maxDist) return false;  // row can only grow: bail out
        prev.swap(cur);
    }
    return prev[m] <= maxDist;
}

// Collects PIDs owning a visible top-level window: WS_VISIBLE and not a tool
// window (a real app frame, possibly minimized — that still counts). Processes
// without such windows are background utilities/services/consoles and never
// take part in auto-matching.
static BOOL CALLBACK VisibleWindowEnumProc(HWND hwnd, LPARAM lParam) {
    if (IsWindowVisible(hwnd)) {
        LONG exStyle = GetWindowLongPtrW(hwnd, GWL_EXSTYLE);
        if (!(exStyle & WS_EX_TOOLWINDOW)) {
            DWORD pid = 0;
            GetWindowThreadProcessId(hwnd, &pid);
            if (pid != 0) reinterpret_cast<std::unordered_set<DWORD>*>(lParam)->insert(pid);
        }
    }
    return TRUE;
}

std::unordered_set<DWORD> CollectVisibleWindowPids() {
    std::unordered_set<DWORD> pids;
    EnumWindows(VisibleWindowEnumProc, reinterpret_cast<LPARAM>(&pids));
    return pids;
}

// Recognizes running games without explicit mappings: compares each process's
// exe name and version-info product/description against Sonar game preset
// names. When `presetWhitelist` is non-null, only those presets (by name) are
// considered; programs in `excluded` take no part in matching at all. Ties are
// resolved first-wins in Sonar's list order; when nothing matches strictly, a
// relaxed pass (prefixes, single-edit typos, product-name containment) lets old
// editions and alternate builds still match. Returns false when nothing
// matches at all.
bool AutoMatchGame(const std::vector<Preset>& presets,
                   std::map<std::wstring, std::wstring>& identityCache,
                   const std::vector<std::wstring>* presetWhitelist,
                   const std::unordered_set<std::wstring>& excluded,
                   Preset* out) {
    wchar_t windowsDir[MAX_PATH];
    UINT dirLen = GetWindowsDirectoryW(windowsDir, MAX_PATH);

    std::unordered_set<std::wstring> candidateTokens; // exe name tokens (word matching)
    std::vector<std::wstring> baseNames;        // full normalized exe names (exact)
    std::vector<std::wstring> productCandidates;  // version info (exact match only)
    const std::unordered_set<DWORD> visiblePids = CollectVisibleWindowPids();
    HANDLE snapshot = CreateToolhelp32Snapshot(TH32CS_SNAPPROCESS, 0);
    if (snapshot != INVALID_HANDLE_VALUE) {
        PROCESSENTRY32W entry{};
        entry.dwSize = sizeof(entry);
        for (BOOL more = Process32FirstW(snapshot, &entry); more;
             more = Process32NextW(snapshot, &entry)) {
            // Skip processes without a visible window first: background
            // utilities and services must not capture a game preset through
            // name matching, and testing this before OpenProcess avoids
            // querying the image path of every invisible process — the vast
            // majority on a busy system.
            if (!visiblePids.count(entry.th32ProcessID)) {
                continue;
            }
            std::wstring exePath(entry.szExeFile);
            HANDLE process = OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION,
                                         FALSE, entry.th32ProcessID);
            if (process) {
                wchar_t buffer[MAX_PATH];
                DWORD size = MAX_PATH;
                if (QueryFullProcessImageNameW(process, 0, buffer, &size)) {
                    exePath = buffer;
                }
                CloseHandle(process);
            }
            // Skip system binaries: they never carry game presets.
            if (dirLen > 0 && _wcsnicmp(exePath.c_str(), windowsDir, dirLen) == 0) {
                continue;
            }
            size_t slash = exePath.find_last_of(L"\\/");
            std::wstring base =
                slash == std::wstring::npos ? exePath : exePath.substr(slash + 1);
            size_t dot = base.rfind(L'.');
            if (dot != std::wstring::npos) base = base.substr(0, dot);

            // User-excluded programs are skipped entirely: their exe name and
            // product info must not contribute to any match.
            if (!excluded.empty()) {
                std::wstring lowerBase;
                for (wchar_t ch : base) lowerBase.push_back((wchar_t)towlower(ch));
                if (excluded.count(lowerBase)) continue;
            }

            std::wstring normalizedBase = NormalizeForMatch(base);
            if (!normalizedBase.empty()) baseNames.push_back(normalizedBase);
            for (const auto& token : TokenizeIdentifier(base)) {
                candidateTokens.insert(token);
            }

            auto cached = identityCache.find(exePath);
            if (cached == identityCache.end()) {
                std::wstring product, description;
                QueryVersionStrings(exePath, &product, &description);
                cached = identityCache
                             .emplace(exePath, Trim(product + L" " + description))
                             .first;
            }
            if (!cached->second.empty()) {
                std::wstring normalizedProduct = NormalizeForMatch(cached->second);
                if (!normalizedProduct.empty() &&
                    normalizedProduct != normalizedBase) {
                    productCandidates.push_back(normalizedProduct);
                }
            }
        }
        CloseHandle(snapshot);
    }
    if (candidateTokens.empty() && productCandidates.empty()) return false;

    // Tokens usable by the relaxed pass: generic utility words ("host",
    // "cross", "shell"...) are excluded so system and security processes
    // never capture a game preset through a loose fragment match.
    std::vector<std::wstring> relaxedTokens;
    for (const auto& token : candidateTokens) {
        if (!IsGenericMatchWord(token)) relaxedTokens.push_back(token);
    }

    // Lowercased whitelist entries (preset IDs or legacy names) for O(1)
    // case-insensitive membership tests.
    std::unordered_set<std::wstring> whitelistSet;
    if (presetWhitelist) {
        for (const auto& name : *presetWhitelist) {
            std::wstring lower;
            for (wchar_t ch : name) lower.push_back((wchar_t)towlower(ch));
            whitelistSet.insert(std::move(lower));
        }
    }

    int bestScore = 0;
    std::string bestId;
    for (const auto& preset : presets) {
        if (preset.device != "game") continue;
        if (presetWhitelist) {
            // The whitelist may name the preset by its ID (dropdown value) or
            // by a legacy free-text name — either one admits it.
            std::wstring lowerId = FromUtf8(preset.id);
            for (wchar_t& ch : lowerId) ch = (wchar_t)towlower(ch);
            std::wstring lowerName;
            for (wchar_t ch : preset.name) lowerName.push_back((wchar_t)towlower(ch));
            if (!whitelistSet.count(lowerId) && !whitelistSet.count(lowerName)) {
                continue;  // game not chosen in the per-game list
            }
        }
        std::wstring normalizedPreset = NormalizeForMatch(preset.name);
        std::vector<std::wstring> words = PresetMatchWords(normalizedPreset);
        std::vector<std::wstring> shortWords = PresetShortWords(normalizedPreset);

        int score = 0;
        // Full-name exact match (exe name or product name).
        for (const auto& base : baseNames) {
            if (!normalizedPreset.empty() && base == normalizedPreset) {
                score = std::max(score, 10000 + (int)base.size());
            }
        }
        for (const auto& product : productCandidates) {
            if (!normalizedPreset.empty() && product == normalizedPreset) {
                score = std::max(score, 10000 + (int)product.size());
            }
        }
        // Whole-token match: a preset word must equal a token of the exe name.
        for (const auto& word : words) {
            if ((int)word.size() < 4) continue;
            if (candidateTokens.count(word)) {
                score = std::max(score, (int)word.size() * 10);
            }
        }
        // Short-name exact match: a 3-char preset word equal to a whole token
        // of an exe name ("cs2.exe" -> "CS2 Pro Preset"). Same weight as any
        // other exact token hit, so short-named games work without a Games
        // list entry.
        for (const auto& shortWord : shortWords) {
            if (candidateTokens.count(shortWord)) {
                score = std::max(score, (int)shortWord.size() * 10);
            }
        }
        // Curated aliases: executables that share no words with the preset
        // name ("Baldur's Gate 3" -> bg3.exe, "War Thunder" -> aces.exe).
        // Exact token hit or fused-name containment; scored just below a
        // full-name match so explicit names still win.
        for (const auto& alias : PresetExeAliases(normalizedPreset)) {
            bool hit = false;
            for (const auto& token : candidateTokens) {
                if (token == alias) { hit = true; break; }
            }
            if (!hit && (int)alias.size() >= 4) {
                for (const auto& base : baseNames) {
                    if (SquashSpaces(base).find(alias) != std::wstring::npos) {
                        hit = true; break;
                    }
                }
            }
            if (!hit && (int)alias.size() >= 2 && (int)alias.size() <= 3) {
                for (const auto& base : baseNames) {
                    std::wstring sq = SquashSpaces(base);
                    if ((int)sq.size() >= (int)alias.size() &&
                        sq.compare(0, alias.size(), alias) == 0) {
                        hit = true; break;
                    }
                }
            }
            if (hit) score = std::max(score, 9000 + (int)alias.size());
        }
        // Substring match: fused exe names ("eldenring.exe") hide whole preset
        // words inside a single token; scored below an exact token hit.
        if (!words.empty()) {
            for (const auto& word : words) {
                if ((int)word.size() < 4) continue;
                for (const auto& token : candidateTokens) {
                    if (token.find(word) != std::wstring::npos) {
                        score = std::max(score, (int)word.size() * 6);
                        break;
                    }
                }
            }
        } else {
            // Presets with no match words ("GTA V", "No Man's Sky"): contain the
            // whole squashed name in an exe base or product/description string.
            std::wstring squashedPreset = SquashSpaces(normalizedPreset);
            if ((int)squashedPreset.size() >= 3) {
                for (const auto& base : baseNames) {
                    if (SquashSpaces(base).find(squashedPreset) !=
                        std::wstring::npos) {
                        score = std::max(score, 5000 + (int)squashedPreset.size());
                        break;
                    }
                }
                for (const auto& product : productCandidates) {
                    if (SquashSpaces(product).find(squashedPreset) !=
                        std::wstring::npos) {
                        score = std::max(score, 5000 + (int)squashedPreset.size());
                        break;
                    }
                }
            }
        }

        // Relaxed pass: only when nothing matched strictly, allow prefix
        // overlaps ("war3.exe" vs "Warcraft III"), single-edit typos and
        // product-name containment so old editions and alternate builds of a
        // game still capture its preset. Only non-generic tokens count and a
        // prefix overlap needs at least 5 shared characters, so utility
        // processes ("FortFirewall.exe" -> "fort", "CrossDeviceResume.exe"
        // -> "cross") never capture a game preset. Scored below every strict
        // path; ties stay first-wins in Sonar's list order.
        if (score <= 0 && !words.empty()) {
            for (const auto& word : words) {
                if ((int)word.size() < 3) continue;
                for (const auto& token : relaxedTokens) {
                    size_t shared = std::min(word.size(), token.size());
                    if (shared >= 5 && word.compare(0, shared, token, 0, shared) == 0) {
                        score = std::max(score, (int)shared * 4);
                    } else if ((int)word.size() >= 5 && (int)token.size() >= 4 &&
                               WithinEditDistance(word, token, 1)) {
                        score = std::max(score, (int)word.size() * 3);
                    }
                }
            }
            for (const auto& word : words) {
                if ((int)word.size() < 5) continue;
                for (const auto& product : productCandidates) {
                    // Whole-word containment only: a product named "Twilight"
                    // must not match the preset word "light". Products are
                    // normalized (lowercase, space-separated), so compare
                    // individual words instead of substrings.
                    bool found = false;
                    size_t pos = 0;
                    while (!found && pos <= product.size()) {
                        size_t sp = product.find(L' ', pos);
                        std::wstring pw = (sp == std::wstring::npos)
                                              ? product.substr(pos)
                                              : product.substr(pos, sp - pos);
                        found = (pw == word);
                        if (sp == std::wstring::npos) break;
                        pos = sp + 1;
                    }
                    if (found) {
                        score = std::max(score, (int)word.size() * 3);
                        break;
                    }
                }
            }
        }

        if (score <= 0) continue;
        // Ties keep the first preset in Sonar's list order (first-wins), so
        // variant families (e.g. several Fortnite presets on one exe) still
        // switch instead of being skipped as ambiguous.
        if (score > bestScore) {
            bestScore = score;
            bestId = preset.id;
        }
    }

    // Minimum confidence to treat a fuzzy auto-match as "a game is
    // running". Weak relaxed-tier matches (shared prefixes / one-edit
    // typos) score at most ~24 and used to hijack the target when no
    // game ran, blocking defaultPreset. Confident tiers (exact name/alias
    // 9000+, whole-word matches len*10 >= 30, squashed containment 5000+)
    // stay above the threshold.
    const int kMinAutoMatchScore = 30;
    if (bestScore < kMinAutoMatchScore) {
        return false;
    }
    for (const auto& preset : presets) {
        if (preset.id == bestId) {
            *out = preset;
            return true;
        }
    }
    return false;
}

// Reads a boolean field value from the span [start, end). Returns false when
// absent or not true/false. Modeled on ReplaceBoolField (line ~697) but read-only.
bool ReadBoolValue(const std::string& s, size_t start, size_t end,
                   const std::string& key, bool* out) {
    if (!out) return false;
    std::string needle = "\"" + key + "\":";
    size_t pos = s.find(needle, start);
    if (pos == std::string::npos || pos >= end) return false;
    pos += needle.size();
    while (pos < end && isspace((unsigned char)s[pos])) pos++;
    if (pos + 4 <= end && s.compare(pos, 4, "true") == 0) {
        *out = true;
        return true;
    }
    if (pos + 5 <= end && s.compare(pos, 5, "false") == 0) {
        *out = false;
        return true;
    }
    return false;
}

// Snapshot storage: one key pair per snapshotted config plus a count. Keys are
// sonarSnap%d (string JSON of the pristine preset object), sonarMod%d (the
// object as this mod last wrote it — restore only reverts fields whose live
// value still equals this copy, so user edits in Sonar survive), their length
// sidecars sonarSnapLen%d / sonarModLen%d (so "empty" is distinguishable from
// "too big to read") and sonarSnapCount (int). Cap at kMaxSnapshotSlots=64 to
// avoid unbounded growth. Slots left over from prior crashes are kept as-is
// (checklist item 6); new snapshots only fill empty slots. Returns true when a
// snapshot was stored or already existed for this config id; false on failure
// (e.g., all slots full, or the object is too large to store).
const int kMaxSnapshotSlots = 64;

// Largest object size that fits the storage read buffer (16384 wchar_t incl.
// the terminating null). Objects larger than this are never stored — a
// truncated snapshot would restore wrong values, so they are skipped with a log.
const size_t kMaxSnapshotChars = 16383;

enum SnapSlotState { kSnapEmpty, kSnapOk, kSnapTooBig };

// Reads the value stored under `name` (with its length sidecar `lenName`) into
// out. Wh_GetStringValue returns 0 both for a missing value and for a too-small
// buffer, so each slot also stores its character count. That lets us tell
// "empty" apart from "exists but unreadable" — the latter must never be treated
// as empty, or the stored snapshot would be silently deleted instead of restored.
static SnapSlotState ReadSlotValue(const wchar_t* name, const wchar_t* lenName,
                                   std::wstring& out) {
    int stored = Wh_GetIntValue(lenName, 0);
    wchar_t valueBuf[16384];
    size_t got = Wh_GetStringValue(name, valueBuf, ARRAYSIZE(valueBuf));
    if (got > 0) {
        out.assign(valueBuf, got);
        return kSnapOk;
    }
    return stored > 0 ? kSnapTooBig : kSnapEmpty;
}

SnapSlotState ReadSnapshotSlot(int i, std::wstring& out) {
    wchar_t keyBuf[64], lenKeyBuf[64];
    _snwprintf(keyBuf, 64, L"sonarSnap%d", i);
    _snwprintf(lenKeyBuf, 64, L"sonarSnapLen%d", i);
    return ReadSlotValue(keyBuf, lenKeyBuf, out);
}

// Reads the mod-written companion of slot i (sonarMod%d + sonarModLen%d).
SnapSlotState ReadModSlot(int i, std::wstring& out) {
    wchar_t keyBuf[64], lenKeyBuf[64];
    _snwprintf(keyBuf, 64, L"sonarMod%d", i);
    _snwprintf(lenKeyBuf, 64, L"sonarModLen%d", i);
    return ReadSlotValue(keyBuf, lenKeyBuf, out);
}

// Merges `written` into the stored "as written" record field by field: only
// fields whose value differs between `pristine` (before this write) and
// `written` — i.e., fields this mod actually changed in this write — are
// updated. Every other field keeps its previously recorded value, so edits
// the user made in Sonar between writes are never recorded as mod writes.
// The field list mirrors RestoreConfigSnapshots exactly; spans are re-located
// per field because earlier replacements can shift positions.
std::string MergeModWritten(std::string stored,
                            const std::string& pristine,
                            const std::string& written) {
    // Locates the span of the innermost object named by `path` (each level is
    // a nested-object key). Returns false when any level is missing.
    auto locateSpan = [](const std::string& s, const char* const* path,
                         size_t depth, size_t* st, size_t* en) {
        *st = 0;
        *en = s.size();
        for (size_t d = 0; d < depth; d++) {
            if (!FindNestedObject(s, *st, *en, path[d], st, en)) return false;
        }
        return true;
    };

    // Numeric field: merged only when both copies carry a value and they
    // differ — that means this write changed the field. A field missing from
    // either copy (or from the stored record) is left alone.
    auto mergeNumeric = [&](const char* const* path, size_t depth,
                            const std::string& key) {
        size_t pS = 0, pE = 0, wS = 0, wE = 0;
        if (!locateSpan(pristine, path, depth, &pS, &pE)) return;
        if (!locateSpan(written, path, depth, &wS, &wE)) return;
        double pVal = 0, wVal = 0;
        if (!ReadNumericField(pristine, pS, pE, key, &pVal)) return;
        if (!ReadNumericField(written, wS, wE, key, &wVal)) return;
        if (fabs(pVal - wVal) <= 0.0001) return;  // unchanged by this write
        size_t mS = 0, mE = 0;
        if (!locateSpan(stored, path, depth, &mS, &mE)) return;
        stored = ReplaceNumericField(stored, mS, mE, key, wVal);
    };

    auto mergeBool = [&](const char* const* path, size_t depth,
                         const std::string& key) {
        size_t pS = 0, pE = 0, wS = 0, wE = 0;
        if (!locateSpan(pristine, path, depth, &pS, &pE)) return;
        if (!locateSpan(written, path, depth, &wS, &wE)) return;
        bool pVal = false, wVal = false;
        if (!ReadBoolValue(pristine, pS, pE, key, &pVal)) return;
        if (!ReadBoolValue(written, wS, wE, key, &wVal)) return;
        if (pVal == wVal) return;  // unchanged by this write
        size_t mS = 0, mE = 0;
        if (!locateSpan(stored, path, depth, &mS, &mE)) return;
        bool changed = false;
        stored = ReplaceBoolField(stored, mS, mE, key, wVal, &changed);
    };

    auto mergeString = [&](const char* const* path, size_t depth,
                           const std::string& key) {
        size_t pS = 0, pE = 0, wS = 0, wE = 0;
        if (!locateSpan(pristine, path, depth, &pS, &pE)) return;
        if (!locateSpan(written, path, depth, &wS, &wE)) return;
        std::string pVal, wVal;
        if (!ReadStringField(pristine, pS, pE, key, &pVal)) return;
        if (!ReadStringField(written, wS, wE, key, &wVal)) return;
        if (pVal == wVal) return;  // unchanged by this write
        size_t mS = 0, mE = 0;
        if (!locateSpan(stored, path, depth, &mS, &mE)) return;
        stored = ReplaceStringField(stored, mS, mE, key, wVal);
    };

    // Volume boost / smart volume (inside "data").
    {
        const char* dataPath[] = {"data"};
        mergeNumeric(dataPath, 1, "generalGain");
        const char* svPath[] = {"data", "smartVolume"};
        mergeBool(svPath, 2, "enabled");
        mergeNumeric(svPath, 2, "volumeLevel");
    }

    // Spatial audio: top-level state plus tuning inside "data". The state is
    // merged only when both copies carry a readable value and they differ.
    {
        bool pState = false, wState = false;
        if (ReadSpatialState(pristine, &pState) &&
            ReadSpatialState(written, &wState) && pState != wState) {
            std::string updated = SetSpatialState(stored, wState);
            if (!updated.empty()) stored = std::move(updated);
        }
        const char* dataPath[] = {"data"};
        mergeString(dataPath, 1, "formFactor");
        mergeNumeric(dataPath, 1, "reverbGainDB");
        for (const char* ch : kSpatialChannelNames) {
            const char* chPath[] = {"data", "virtualSurroundChannels", ch};
            mergeNumeric(chPath, 3, "gain");
        }
    }

    // Microphone processing state objects at the config root.
    {
        const char* ngPath[] = {"noiseGateState"};
        mergeNumeric(ngPath, 1, "value");
        mergeBool(ngPath, 1, "enabled");
        const char* angPath[] = {"automaticNoiseGateState"};
        mergeBool(angPath, 1, "enabled");
        const char* ncPath[] = {"noiseCancelingState"};
        mergeNumeric(ncPath, 1, "value");
        mergeBool(ncPath, 1, "enabled");
        const char* vsPath[] = {"volumeStabilizerState"};
        mergeNumeric(vsPath, 1, "value");
        mergeBool(vsPath, 1, "enabled");
    }

    return stored;
}

// Stores a snapshot pair for the config inside `pristine`: the pristine object
// (before this mod touched it) and `written` — the object as this mod wrote it.
// Both are stored together so restore can revert only fields whose live value
// still equals what the mod wrote. Must be called AFTER a successful PUT: if
// nothing was written there is nothing to restore. On later writes to an
// already-snapshotted config the pristine copy from the first write is kept,
// and the "as written" companion is merged field by field: only fields whose
// value differs between the pristine copy and this write — i.e., fields this
// mod actually changed now — are updated. Fields left alone keep their
// previously recorded values, so edits the user made in Sonar between writes
// still look like user edits at restore time instead of being recorded as mod
// writes. Returns true when stored or already existed for this config id;
// false on failure (too large, all slots full, storage error).
bool TakeConfigSnapshot(const std::string& pristine, const std::string& written,
                        const char* scope) {
    // Extract the preset id from the object.
    size_t idPos = pristine.find("\"id\":");
    if (idPos == std::string::npos) return false;
    std::string configId = FindFieldValue(pristine, idPos, "id");
    if (configId.empty()) return false;

    // Size guard at write time: refuse objects that would not fit the read
    // buffer instead of storing a truncated copy.
    std::wstring pristineWide = FromUtf8(pristine);
    std::wstring writtenWide = FromUtf8(written);
    if (pristineWide.size() > kMaxSnapshotChars ||
        writtenWide.size() > kMaxSnapshotChars) {
        Wh_Log(L"Snapshot for config \"%s\" too large to store (%zu / %zu "
               L"chars, max %d) — skipping",
               FromUtf8(configId).c_str(), pristineWide.size(),
               writtenWide.size(), (int)kMaxSnapshotChars);
        return false;
    }

    // Check existing slots for this config id. If found, keep the pristine
    // copy from the first write — it records the state before any mod edit —
    // and merge this write into the "as written" companion field by field, so
    // only fields this write actually changed are re-recorded.
    int count = Wh_GetIntValue(L"sonarSnapCount", -1);
    if (count < 0) count = 0;
    wchar_t keyBuf[64];
    for (int i = 0; i < count && i < kMaxSnapshotSlots; i++) {
        std::wstring existingWide;
        if (ReadSnapshotSlot(i, existingWide) == kSnapOk) {
            std::string existing = ToUtf8(existingWide);
            size_t eidPos = existing.find("\"id\":");
            if (eidPos != std::string::npos) {
                std::string eid = FindFieldValue(existing, eidPos, "id");
                if (eid == configId) {
                    // Without a readable mod-written record there is nothing
                    // to merge into; leave the slot as-is (restore already
                    // skips such slots instead of guessing).
                    std::wstring modWide;
                    if (ReadModSlot(i, modWide) != kSnapOk) {
                        Wh_Log(L"Snapshot slot %d for config \"%s\" has no "
                               L"readable mod-written record — keeping it "
                               L"as-is", i, FromUtf8(configId).c_str());
                        return true;
                    }
                    std::string merged = MergeModWritten(ToUtf8(modWide),
                                                         pristine, written);
                    std::wstring mergedWide = FromUtf8(merged);
                    if (mergedWide.size() > kMaxSnapshotChars) {
                        Wh_Log(L"Merged mod-written record for config \"%s\" "
                               L"too large to store (%zu chars, max %d) — "
                               L"keeping the previous record",
                               FromUtf8(configId).c_str(), mergedWide.size(),
                               (int)kMaxSnapshotChars);
                        return true;
                    }
                    _snwprintf(keyBuf, 64, L"sonarMod%d", i);
                    Wh_SetStringValue(keyBuf, mergedWide.c_str());
                    _snwprintf(keyBuf, 64, L"sonarModLen%d", i);
                    Wh_SetIntValue(keyBuf, (int)mergedWide.size());
                    return true;  // pristine kept, record merged per field
                }
            }
        }
    }

    // Find an empty slot. Slots that exist but are unreadable are not empty
    // and get skipped, so their data is never overwritten or lost.
    for (int i = 0; i < kMaxSnapshotSlots; i++) {
        _snwprintf(keyBuf, 64, L"sonarSnap%d", i);
        std::wstring probe;
        if (ReadSnapshotSlot(i, probe) != kSnapEmpty) continue;
        // Empty slot — store the pristine snapshot plus its length sidecar.
        // Only bump the count once the value is actually stored.
        if (!Wh_SetStringValue(keyBuf, pristineWide.c_str())) {
            Wh_Log(L"Failed to store %s snapshot for config \"%s\"", scope,
                   FromUtf8(configId).c_str());
            return false;
        }
        // Companion: what this mod wrote, used by restore for the conditional
        // per-field revert. Same slot index, so the pair is always found.
        _snwprintf(keyBuf, 64, L"sonarMod%d", i);
        Wh_SetStringValue(keyBuf, writtenWide.c_str());
        _snwprintf(keyBuf, 64, L"sonarSnapLen%d", i);
        Wh_SetIntValue(keyBuf, (int)pristineWide.size());
        _snwprintf(keyBuf, 64, L"sonarModLen%d", i);
        Wh_SetIntValue(keyBuf, (int)writtenWide.size());
        Wh_SetIntValue(L"sonarSnapCount", count + 1);
        return true;
    }

    // All slots full — cannot store more snapshots. Log so the loss is at
    // least diagnosable instead of silent.
    Wh_Log(L"Snapshot storage full (%d slots) — %s snapshot for config \"%s\" "
           L"dropped", kMaxSnapshotSlots, scope, FromUtf8(configId).c_str());
    return false;
}

// Restores all snapshotted presets field-by-field into their live configs and
// PUTs each config once (checklist item 4). Fields that no longer exist in the
// live config are skipped with a log line; a deleted preset skips its whole
// entry (item 8). Returns true when every snapshot was restored or skipped,
// false on any HTTP failure — keys are kept for retry in that case (item 7).
bool RestoreConfigSnapshots(Http& http, uint16_t port) {
    int count = Wh_GetIntValue(L"sonarSnapCount", -1);
    if (count <= 0) return true;  // nothing to restore

    // One GET for the whole restore pass; without it nothing can be restored.
    std::string configsJson;
    if (!http.Get(port, "/configs", configsJson)) {
        Wh_Log(L"Restore: failed to fetch /configs — keeping snapshot keys "
               L"for retry");
        return false;
    }

    wchar_t keyBuf[64];
    bool allOk = true;
    for (int i = 0; i < count && i < kMaxSnapshotSlots; i++) {
        std::wstring slotWide;
        SnapSlotState state = ReadSnapshotSlot(i, slotWide);
        if (state == kSnapEmpty) continue;
        if (state == kSnapTooBig) {
            // Value exists but does not fit the read buffer — treat as an
            // error so its keys are kept for retry instead of deleted.
            Wh_Log(L"Restore: snapshot slot %d exists but is unreadable — "
                   L"keeping keys for retry", i);
            allOk = false;
            continue;
        }
        std::string snapshot = ToUtf8(slotWide);

        // Companion record of what this mod wrote for the same slot. Without
        // it there is no way to tell a field the user changed in Sonar from
        // one still holding the mod's value, so the config is left untouched
        // (its keys are cleaned up at the end like any completed entry).
        std::wstring modWide;
        SnapSlotState modState = ReadModSlot(i, modWide);
        if (modState != kSnapOk) {
            Wh_Log(L"Restore slot %d: no readable record of what the mod wrote "
                   L"— leaving config untouched", i);
            continue;
        }
        std::string modWritten = ToUtf8(modWide);

        // Extract the preset id from the snapshot.
        size_t idPos = snapshot.find("\"id\":");
        if (idPos == std::string::npos) {
            Wh_Log(L"Snapshot slot %d has no id field — skipping", i);
            continue;
        }
        std::string configId = FindFieldValue(snapshot, idPos, "id");
        if (configId.empty()) {
            Wh_Log(L"Snapshot slot %d has empty id — skipping", i);
            continue;
        }

        // A deleted preset skips its whole restore entry (checklist item 8).
        std::string live;
        if (!ExtractConfigObject(configsJson, configId, &live)) {
            Wh_Log(L"Snapshot slot %d: config \"%s\" no longer exists — "
                   L"skipping", i, FromUtf8(configId).c_str());
            continue;
        }

        // Field-level restore into the live object. Spans are re-located for
        // every field because earlier edits can shift positions. A field is
        // only reverted when its live value still equals what this mod wrote;
        // anything the user changed in Sonar afterwards is kept as-is.
        std::string restored = live;
        bool touched = false;  // any field actually reverted

        auto skipLog = [&](const std::string& label) {
            Wh_Log(L"Restore slot %d: field \"%s\" missing in config \"%s\" "
                   L"— skipped", i, FromUtf8(label).c_str(),
                   FromUtf8(configId).c_str());
        };
        auto userEditLog = [&](const std::string& label) {
            Wh_Log(L"Restore slot %d: field \"%s\" in config \"%s\" was "
                   L"changed in Sonar after the mod wrote it — kept as-is",
                   i, FromUtf8(label).c_str(), FromUtf8(configId).c_str());
        };
        auto fieldLabel = [](const char* const* path, size_t depth,
                             const std::string& key) {
            std::string label;
            for (size_t d = 0; d < depth; d++) {
                if (!label.empty()) label += ".";
                label += path[d];
            }
            if (!label.empty()) label += ".";
            label += key;
            return label;
        };
        // Locates the span of the innermost object named by `path` (each level
        // is a nested-object key). Returns false when any level is missing.
        auto locateSpan = [](const std::string& s, const char* const* path,
                             size_t depth, size_t* st, size_t* en) {
            *st = 0;
            *en = s.size();
            for (size_t d = 0; d < depth; d++) {
                if (!FindNestedObject(s, *st, *en, path[d], st, en)) return false;
            }
            return true;
        };
        auto restoreNumeric = [&](const char* const* path, size_t depth,
                                  const std::string& key) {
            // Original value from the pristine snapshot.
            size_t sS = 0, sE = 0;
            if (!locateSpan(snapshot, path, depth, &sS, &sE)) return;
            double want = 0;
            if (!ReadNumericField(snapshot, sS, sE, key, &want)) return;
            // Value this mod wrote — the revert target for untouched fields.
            size_t mS = 0, mE = 0;
            if (!locateSpan(modWritten, path, depth, &mS, &mE)) return;
            double wrote = 0;
            if (!ReadNumericField(modWritten, mS, mE, key, &wrote)) return;
            // Live value — only revert when it still equals what the mod wrote.
            size_t lS = 0, lE = 0;
            double cur = 0;
            if (!locateSpan(restored, path, depth, &lS, &lE) ||
                !ReadNumericField(restored, lS, lE, key, &cur)) {
                skipLog(fieldLabel(path, depth, key));
                return;
            }
            if (fabs(cur - wrote) > 0.0001) {
                userEditLog(fieldLabel(path, depth, key));
                return;
            }
            restored = ReplaceNumericField(restored, lS, lE, key, want);
            touched = true;
        };
        auto restoreBool = [&](const char* const* path, size_t depth,
                               const std::string& key) {
            size_t sS = 0, sE = 0;
            if (!locateSpan(snapshot, path, depth, &sS, &sE)) return;
            bool want = false;
            if (!ReadBoolValue(snapshot, sS, sE, key, &want)) return;
            size_t mS = 0, mE = 0;
            if (!locateSpan(modWritten, path, depth, &mS, &mE)) return;
            bool wrote = false;
            if (!ReadBoolValue(modWritten, mS, mE, key, &wrote)) return;
            size_t lS = 0, lE = 0;
            bool cur = false;
            if (!locateSpan(restored, path, depth, &lS, &lE) ||
                !ReadBoolValue(restored, lS, lE, key, &cur)) {
                skipLog(fieldLabel(path, depth, key));
                return;
            }
            if (cur != wrote) {
                userEditLog(fieldLabel(path, depth, key));
                return;
            }
            bool changed = false;
            restored = ReplaceBoolField(restored, lS, lE, key, want, &changed);
            touched = touched || changed;
        };
        auto restoreString = [&](const char* const* path, size_t depth,
                                 const std::string& key) {
            size_t sS = 0, sE = 0;
            if (!locateSpan(snapshot, path, depth, &sS, &sE)) return;
            std::string want;
            if (!ReadStringField(snapshot, sS, sE, key, &want)) return;
            size_t mS = 0, mE = 0;
            if (!locateSpan(modWritten, path, depth, &mS, &mE)) return;
            std::string wrote;
            if (!ReadStringField(modWritten, mS, mE, key, &wrote)) return;
            size_t lS = 0, lE = 0;
            std::string cur;
            if (!locateSpan(restored, path, depth, &lS, &lE) ||
                !ReadStringField(restored, lS, lE, key, &cur)) {
                skipLog(fieldLabel(path, depth, key));
                return;
            }
            if (cur != wrote) {
                userEditLog(fieldLabel(path, depth, key));
                return;
            }
            restored = ReplaceStringField(restored, lS, lE, key, want);
            touched = true;
        };

        // Volume boost / smart volume (inside "data").
        {
            const char* dataPath[] = {"data"};
            restoreNumeric(dataPath, 1, "generalGain");
            const char* svPath[] = {"data", "smartVolume"};
            restoreBool(svPath, 2, "enabled");
            restoreNumeric(svPath, 2, "volumeLevel");
        }

        // Spatial audio: top-level state plus tuning inside "data". The state
        // itself is only reverted when the live value still equals what this
        // mod wrote; a user toggle in Sonar survives.
        {
            bool snapState = false;
            if (ReadSpatialState(snapshot, &snapState)) {
                bool wroteState = false, curState = false;
                if (!ReadSpatialState(modWritten, &wroteState) ||
                    !ReadSpatialState(restored, &curState)) {
                    skipLog("virtualSurroundState");
                } else if (curState != wroteState) {
                    userEditLog("virtualSurroundState");
                } else {
                    std::string updated = SetSpatialState(restored, snapState);
                    if (updated.empty()) skipLog("virtualSurroundState");
                    else { restored = std::move(updated); touched = true; }
                }
            }
            const char* dataPath[] = {"data"};
            restoreString(dataPath, 1, "formFactor");
            restoreNumeric(dataPath, 1, "reverbGainDB");
            for (const char* ch : kSpatialChannelNames) {
                const char* chPath[] = {"data", "virtualSurroundChannels", ch};
                restoreNumeric(chPath, 3, "gain");
            }
        }

        // Microphone processing state objects at the config root.
        {
            const char* ngPath[] = {"noiseGateState"};
            restoreNumeric(ngPath, 1, "value");
            restoreBool(ngPath, 1, "enabled");
            const char* angPath[] = {"automaticNoiseGateState"};
            restoreBool(angPath, 1, "enabled");
            const char* ncPath[] = {"noiseCancelingState"};
            restoreNumeric(ncPath, 1, "value");
            restoreBool(ncPath, 1, "enabled");
            const char* vsPath[] = {"volumeStabilizerState"};
            restoreNumeric(vsPath, 1, "value");
            restoreBool(vsPath, 1, "enabled");
        }

        // One PUT /configs per snapshotted config (checklist item 4). When no
        // field needed reverting (everything was user-edited or absent), the
        // live object is already correct — skip the write entirely.
        if (!touched) {
            Wh_Log(L"Restore slot %d: nothing to revert for config \"%s\" "
                   L"(all fields kept as-is)", i, FromUtf8(configId).c_str());
        } else if (!http.PutJson(port, "/configs", restored)) {
            Wh_Log(L"Failed to restore snapshot for config \"%s\" (slot %d)",
                   FromUtf8(configId).c_str(), i);
            allOk = false;
        } else {
            Wh_Log(L"Restored snapshot for config \"%s\" (slot %d)",
                   FromUtf8(configId).c_str(), i);
        }
    }

    // Delete keys on clean restore.
    if (allOk) {
        for (int i = 0; i < count && i < kMaxSnapshotSlots; i++) {
            _snwprintf(keyBuf, 64, L"sonarSnap%d", i);
            Wh_DeleteValue(keyBuf);
            _snwprintf(keyBuf, 64, L"sonarSnapLen%d", i);
            Wh_DeleteValue(keyBuf);
            _snwprintf(keyBuf, 64, L"sonarMod%d", i);
            Wh_DeleteValue(keyBuf);
            _snwprintf(keyBuf, 64, L"sonarModLen%d", i);
            Wh_DeleteValue(keyBuf);
        }
        Wh_SetIntValue(L"sonarSnapCount", 0);
    }

    return allOk;
}

// Writes Volume boost / Smart volume values into a preset object:
// data.generalGain and data.smartVolume.enabled/.volumeLevel (stored 0-1).
// `boostDb`/`smartEnabled` are the effective per-game or global values.
// Returns true when written or nothing needed changing; false on failure.
bool ApplyVolumeSettings(Http& http, uint16_t port,
                         const std::string& configsJson,
                         const Preset& target, const Settings& settings,
                         int boostDb, bool smartEnabled) {
    std::string obj;
    if (!ExtractConfigObject(configsJson, target.id, &obj)) return false;
    // Pristine copy taken before any in-place mutation below — the snapshot
    // must store the values as they were before this mod touched them.
    std::string pristine = obj;
    size_t dStart = 0, dEnd = 0;
    if (!FindNestedObject(obj, 0, obj.size(), "data", &dStart, &dEnd)) {
        return true;  // no editable data section — nothing to do
    }

    bool changed = false;

    // Volume Boost Gain slider (Sonar: generalGain, 0-12 dB).
    double curBoost = 0;
    if (ReadNumericField(obj, dStart, dEnd, "generalGain", &curBoost)) {
        if (fabs(curBoost - boostDb) > 0.05) {
            obj = ReplaceNumericField(obj, dStart, dEnd, "generalGain",
                                      boostDb);
            changed = true;
        }
    }

    // Smart volume on/off + level (Sonar stores the level as 0-1).
    size_t sStart = 0, sEnd = 0;
    if (FindNestedObject(obj, dStart, dEnd, "smartVolume", &sStart, &sEnd)) {
        bool svChanged = false;
        obj = ReplaceBoolField(obj, sStart, sEnd, "enabled",
                               smartEnabled, &svChanged);
        changed = changed || svChanged;
        double wantLevel = settings.smartVolumeLevelPercent / 100.0;
        double curLevel = 0;
        if (ReadNumericField(obj, sStart, sEnd, "volumeLevel", &curLevel)) {
            if (fabs(curLevel - wantLevel) > 0.005) {
                obj = ReplaceNumericField(obj, sStart, sEnd, "volumeLevel",
                                          wantLevel);
                changed = true;
            }
        }
    }

    if (!changed) return true;

    if (!http.PutJson(port, "/configs", obj)) {
        Wh_Log(L"Failed to write volume settings for preset \"%s\"",
               target.name.c_str());
        return false;
    }
    // Snapshot only after the write succeeded: pristine (before this mod) and
    // obj (as written) are stored as a pair for conditional restore.
    TakeConfigSnapshot(pristine, obj, "volume");
    Wh_Log(L"Volume settings applied to preset \"%s\" (boost %d dB, smart %s @ %d%%)",
           target.name.c_str(), boostDb,
           smartEnabled ? L"on" : L"off",
           settings.smartVolumeLevelPercent);
    return true;
}

// Ensures virtualSurroundState on a preset matches `on`, writing via
// PUT /configs only when it or the spatial tuning differs. When turning on,
// the global Headphone/Speaker mode and Immersion/Distance sliders are also
// written into the preset (reverbGainDB + channel gains), exactly like
// Sonar's own Spatial audio section does.
// Returns true when applied or already OK.
bool ApplySpatialAudio(Http& http, uint16_t port,
                       const std::string& configsJson, const Preset& target,
                       bool on, const Settings& settings) {
    std::string obj;
    if (!ExtractConfigObject(configsJson, target.id, &obj)) return false;
    bool current = false;
    if (!ReadSpatialState(obj, &current)) return false;  // no editable field

    std::string updated = SetSpatialState(obj, on);
    if (updated.empty()) return false;

    bool needed = (current != on);
    if (on) {
        bool tuningChanged = false;
        updated = ApplySpatialTuning(updated,
                                     _wcsicmp(settings.spatialFormFactor.c_str(),
                                              L"Speaker") != 0,
                                     settings.spatialImmersionDb,
                                     settings.spatialDistancePercent,
                                     &tuningChanged);
        needed = needed || tuningChanged;
    }
    if (!needed) return true;

    if (!http.PutJson(port, "/configs", updated)) {
        Wh_Log(L"Failed to write spatial audio (%s) for preset \"%s\"",
               on ? L"on" : L"off", target.name.c_str());
        return false;
    }
    // Snapshot only after the write succeeded: obj (pristine) and updated
    // (as written) are stored as a pair for conditional restore.
    TakeConfigSnapshot(obj, updated, "spatial");
    Wh_Log(L"Spatial audio turned %s for preset \"%s\" (mode %s, immersion %d dB, distance %d%%)",
           on ? L"ON" : L"OFF", target.name.c_str(),
           settings.spatialFormFactor.c_str(),
           settings.spatialImmersionDb, settings.spatialDistancePercent);
    return true;
}

// Writes microphone processing settings into the preset currently selected on
// Sonar's chat capture channel — Noise Gate threshold, ClearCast AI intensity
// and the Compressor level, each with its own on/off toggle. PUTs only when
// something actually differs, so it is safe to call on every pass of the
// worker loop.
bool ApplyMicSettings(Http& http, uint16_t port,
                      const std::string& configsJson,
                      const std::string& selectedJson,
                      const Settings& settings) {
    if (!settings.micAudioEnabled) return true;
    std::string micId = ParseSelectedFor(selectedJson, "chatCapture");
    if (micId.empty()) return true;  // no microphone preset selected — skip
    std::string obj;
    if (!ExtractConfigObject(configsJson, micId, &obj)) return false;
    // Pristine copy taken before any in-place mutation below — the snapshot
    // must store the values as they were before this mod touched them.
    std::string pristine = obj;

    bool changed = false;
    size_t s = 0, e = 0;

    // Noise Gate: threshold in dB plus its on/off toggle. Numeric edit first,
    // then re-locate the object before toggling (true/false differ in length).
    // Skipped while Sonar computes the threshold automatically — those manual
    // settings are hidden in that case and must not be written back.
    if (!settings.noiseGateAutoCompute) {
        if (FindNestedObject(obj, 0, obj.size(), "noiseGateState", &s, &e)) {
            double cur = 0;
            if (ReadNumericField(obj, s, e, "value", &cur) &&
                fabs(cur - settings.noiseGateThresholdDb) > 0.05) {
                obj = ReplaceNumericField(obj, s, e, "value",
                                          (double)settings.noiseGateThresholdDb);
                changed = true;
            }
        }
        if (FindNestedObject(obj, 0, obj.size(), "noiseGateState", &s, &e)) {
            bool c = false;
            obj = ReplaceBoolField(obj, s, e, "enabled", settings.noiseGateEnabled,
                                   &c);
            changed = changed || c;
        }
    }

    // Automatic noise-gate threshold: Sonar stores it in its own state object.
    if (FindNestedObject(obj, 0, obj.size(), "automaticNoiseGateState", &s, &e)) {
        bool c = false;
        obj = ReplaceBoolField(obj, s, e, "enabled", settings.noiseGateAutoCompute,
                               &c);
        changed = changed || c;
    }

    // ClearCast AI noise cancellation: intensity plus on/off. Numeric edit
    // first, then re-locate the object before toggling (true/false differ in
    // length).
    if (FindNestedObject(obj, 0, obj.size(), "noiseCancelingState", &s, &e)) {
        double cur = 0;
        // Sonar renders this slider on a logarithmic (dB) scale: a position p%
        // corresponds to value = (60 + clamp(20*log10(p/100), -60, 0)) / 60.
        // Map the mod's percentage through that inverse curve so the number
        // shown in Sonar (handle position and hover tooltip) matches it.
        double p = static_cast<double>(settings.clearcastAiIntensity);
        double want;
        if (p <= 0.0) {
            want = 0.0;
        } else {
            double db = 20.0 * std::log10(p / 100.0);
            if (db < -60.0) db = -60.0;
            if (db > 0.0)   db = 0.0;
            want = (60.0 + db) / 60.0;
        }
        if (ReadNumericField(obj, s, e, "value", &cur) &&
            fabs(cur - want) > 0.005) {
            obj = ReplaceNumericField(obj, s, e, "value", want);
            changed = true;
        }
    }
    if (FindNestedObject(obj, 0, obj.size(), "noiseCancelingState", &s, &e)) {
        bool c = false;
        obj = ReplaceBoolField(obj, s, e, "enabled", settings.clearcastAiEnabled,
                               &c);
        changed = changed || c;
    }

    // Compressor (Sonar's volume stabilizer): level plus on/off.
    if (FindNestedObject(obj, 0, obj.size(), "volumeStabilizerState", &s, &e)) {
        double cur = 0;
        double want = settings.compressorLevel / 100.0;
        if (ReadNumericField(obj, s, e, "value", &cur) &&
            fabs(cur - want) > 0.005) {
            obj = ReplaceNumericField(obj, s, e, "value", want);
            changed = true;
        }
    }
    if (FindNestedObject(obj, 0, obj.size(), "volumeStabilizerState", &s, &e)) {
        bool c = false;
        obj = ReplaceBoolField(obj, s, e, "enabled", settings.compressorEnabled,
                               &c);
        changed = changed || c;
    }

    if (!changed) return true;

    if (!http.PutJson(port, "/configs", obj)) {
        Wh_Log(L"Failed to write microphone settings");
        return false;
    }
    // Snapshot only after the write succeeded: pristine (before this mod) and
    // obj (as written) are stored as a pair for conditional restore.
    TakeConfigSnapshot(pristine, obj, "mic");
    Wh_Log(L"Microphone settings applied (noise gate %s @ %d dB, ClearCast AI %s @ %d%%, "
           L"compressor %s @ %d%%)",
           settings.noiseGateEnabled ? L"on" : L"off",
           settings.noiseGateThresholdDb,
           settings.clearcastAiEnabled ? L"on" : L"off",
           settings.clearcastAiIntensity,
           settings.compressorEnabled ? L"on" : L"off",
           settings.compressorLevel);
    return true;
}

DWORD WINAPI WorkerThread(LPVOID) {
    Http http;
    if (!http.Init()) {
        Wh_Log(L"InternetOpen failed");
        return 1;
    }
    uint16_t port = 0;
    bool portValid = false;
    std::wstring lastTargetName;    // target applied on the previous pass
    std::wstring lastAutoMatchLogged;  // auto-match log fires only on change
    std::wstring lastProblem;       // avoid repeating the same error log
    std::map<std::wstring, std::wstring> identityCache;  // exe path -> version info
    std::string sonarPrevSel;           // game preset id active before first switch (UTF-8)
    bool sonarPrevSelRecorded = false;  // set once the first PUT /select succeeds
    std::string sonarLastSwitchId;      // game preset id of the LAST successful switch (UTF-8);
                                        // on stop, prev selection is re-selected only while
                                        // Sonar still sits on this very preset — a manual
                                        // change in Sonar afterwards means "leave it alone"

    auto logProblem = [&](const std::wstring& problem) {
        if (problem != lastProblem) {
            Wh_Log(L"%s", problem.c_str());
            lastProblem = problem;
        }
    };

    // ---- adaptive timing state (smart check interval) -------------------
    // The clamped Check interval is the baseline for everything: heartbeat
    // period, idle scan pace and the retry ladder. Nothing polls on a fixed
    // tick anymore — the loop sleeps until the nearest deadline or an event.
    DWORD baseMs = GetCurrentIntervalMs();
    DWORD heartbeatPeriodMs = baseMs;  // stretches up to 4x while idle
    int unchangedBeats = 0;            // consecutive no-change heartbeats
    int backoffN = 0;                  // consecutive Sonar failures
    ULONGLONG nextHeartbeatTick = 0;   // first sync due immediately at start
    ULONGLONG nextScanTick = 0;        // first scan due immediately at start
    bool settingsChanged = true;       // first pass reads settings anyway
    std::wstring lastLocalTarget;      // conclusion of the previous local scan
    std::wstring lastBeatSig;          // state signature of the last heartbeat
    std::vector<Preset> cachedPresets;  // presets from the last successful sync

    // Exponential retry ladder for Sonar unavailability: base x 2^n capped at
    // 60s (n = consecutive failures). Success resets backoffN to zero. The
    // problem message itself is logged once per state change by logProblem,
    // so backoff transitions never spam the log.
    auto scheduleBackoff = [&]() {
        backoffN++;
        ULONGLONG delay = baseMs;
        for (int i = 0; i < backoffN && delay < kMaxBackoffMs; i++) delay *= 2;
        if (delay > kMaxBackoffMs && baseMs <= kMaxBackoffMs)
            delay = kMaxBackoffMs;
        nextHeartbeatTick = GetTickCount64() + (DWORD)delay;
    };

    // Event-driven foreground detection: an out-of-context win-event hook
    // delivers its callback as a message on the installing thread, so install
    // it here — this worker thread pumps messages in the wait loop below. If
    // installation fails the mod still works via adaptive scans alone.
    g_foregroundHook = SetWinEventHook(EVENT_SYSTEM_FOREGROUND,
                                       EVENT_SYSTEM_FOREGROUND, nullptr,
                                       ForegroundWinEventProc, 0, 0,
                                       WINEVENT_OUTOFCONTEXT);
    if (!g_foregroundHook) {
        Wh_Log(L"SetWinEventHook failed; relying on adaptive scans only");
    }

    while (true) {
        // ---- wait for the nearest trigger ------------------------------
        // Sleep until the next scan/heartbeat deadline, a settings change or
        // a foreground-window event — whichever comes first. Win-event hook
        // callbacks are delivered as thread messages, so the wait also wakes
        // on QS_ALLINPUT and the pump below dispatches them.
        ULONGLONG now = GetTickCount64();
        DWORD waitMs = 60000;  // safety cap; deadlines are usually sooner
        if (nextScanTick <= now) {
            waitMs = 0;  // scan already due: do not sleep at all
        } else if (nextScanTick - now < waitMs) {
            waitMs = (DWORD)(nextScanTick - now);
        }
        if (nextHeartbeatTick <= now) {
            waitMs = 0;  // heartbeat already due: do not sleep at all
        } else if (nextHeartbeatTick - now < waitMs) {
            waitMs = (DWORD)(nextHeartbeatTick - now);
        }

        HANDLE handles[2] = { g_wakeEvent, g_foregroundEvent };
        DWORD wr = MsgWaitForMultipleObjects(2, handles, FALSE, waitMs,
                                             QS_ALLINPUT);
        if (wr == WAIT_OBJECT_0) {
            settingsChanged = true;  // settings edit — or the stop request
        } else if (wr == WAIT_OBJECT_0 + 1) {
            nextScanTick = 0;        // foreground changed: scan right now
        }
        // Drain any pending window messages so the win-event hook keeps firing.
        MSG msg;
        while (PeekMessage(&msg, nullptr, 0, 0, PM_REMOVE)) {
            TranslateMessage(&msg);
            DispatchMessage(&msg);
        }
        // The hook callback may have fired during the pump above; pick up any
        // event that became signaled while messages were being dispatched.
        DWORD wr2 = MsgWaitForMultipleObjects(2, handles, FALSE, 0,
                                              QS_ALLINPUT);
        if (wr2 == WAIT_OBJECT_0 + 1) {
            nextScanTick = 0;
        } else if (wr2 == WAIT_OBJECT_0) {
            settingsChanged = true;
        }
        if (g_stopRequested) break;

        // ---- settings: reset adaptive timers to base -------------------
        Settings settings = ReadSettings();
        if (settingsChanged) {
            baseMs = settings.intervalMs;
            heartbeatPeriodMs = baseMs;
            unchangedBeats = 0;
            // Act within ~1-2s even from a long sleep.
            nextHeartbeatTick = GetTickCount64();
            settingsChanged = false;
        }

        // ---- local detection: process snapshot only, zero HTTP ---------
        // Runs on foreground events and at the adaptive scan pace (fast while
        // a target is active, >= Check interval when idle). Its only job is
        // to notice target changes early and trigger a full sync then.
        now = GetTickCount64();
        if (nextScanTick <= now) {
            bool haveLocalTarget = false;
            std::wstring localTarget;

            std::vector<Mapping> scanMappings;
            for (const auto& entry : settings.games) {
                if (!entry.exe.empty()) scanMappings.push_back(entry);
            }
            std::vector<std::wstring> scanWhitelist;
            for (const auto& entry : settings.games) {
                if (entry.exe.empty() && !entry.preset.empty())
                    scanWhitelist.push_back(entry.preset);
            }

            Mapping match{};
            Preset autoMatched{};
            if (MatchRunningGame(scanMappings, settings.excludedProcesses,
                                 &match)) {
                haveLocalTarget = true;
                localTarget = match.preset;
            } else if (settings.autoMatch && !cachedPresets.empty() &&
                       AutoMatchGame(cachedPresets, identityCache,
                                     scanWhitelist.empty() ? nullptr
                                                           : &scanWhitelist,
                                     settings.excludedProcesses,
                                     &autoMatched)) {
                haveLocalTarget = true;
                localTarget = autoMatched.name;
            }

            nextScanTick = now + (haveLocalTarget ? kActiveScanMs : baseMs);
            if (localTarget != lastLocalTarget) {
                // Target appeared, disappeared or changed: sync with Sonar now.
                lastLocalTarget = localTarget;
                nextHeartbeatTick = 0;
            }
        }

        // ---- full HTTP pass only when due ------------------------------
        // Heartbeat deadline, a target change detected locally, or a settings
        // edit — never on every scan/event (checklist item 4).
        now = GetTickCount64();
        if (nextHeartbeatTick > now) continue;

        if (!portValid) {
            uint16_t found = 0;
            if (DiscoverSonarPort(http, &found)) {
                port = found;
                portValid = true;
                Wh_Log(L"Sonar API discovered on port %u", port);
            } else {
                logProblem(L"SteelSeries Sonar is not running or its API "
                           L"could not be reached; will retry.");
                scheduleBackoff();
                continue;
            }
        }

        std::string configsJson, selectedJson;
        if (!http.Get(port, "/configs", configsJson) ||
            !http.Get(port, "/configs/selected", selectedJson)) {
            portValid = false;  // rediscover after the backoff pause
            logProblem(L"Sonar API request failed; will rediscover.");
            scheduleBackoff();
            continue;
        }
        lastProblem.clear();
        backoffN = 0;  // success resets the retry ladder to the base period

        // Microphone processing lives on the chat capture channel, not in game
        // presets: keep it synced with its own config section every pass.
        if (!ApplyMicSettings(http, port, configsJson, selectedJson, settings)) {
            logProblem(L"Failed to apply microphone settings; will retry "
                       L"next pass.");
        }

        auto presets = ParseConfigs(configsJson);
        RefreshGamePresetOptions(presets);  // keep the Games dropdown current
        cachedPresets = presets;  // cache for zero-HTTP local detection
        std::string currentGameId = ParseSelectedFor(selectedJson, "game");

        // What should the game channel be right now? The block below exits via
        // `break` instead of `continue` so the heartbeat bookkeeping at the end
        // of every pass always runs.
        std::wstring resolvedTarget;  // desired preset name ("" = none)
        do {
            Mapping match;
            bool haveTarget = false;
            std::wstring targetName;
            Preset autoMatched{};

            // Effective process mappings: Games list rows that name an explicit
            // process trigger.
            std::vector<Mapping> effectiveMappings;
            for (const auto& entry : settings.games) {
                if (!entry.exe.empty()) effectiveMappings.push_back(entry);
            }

            // Auto-match whitelist from Games list rows without a process trigger.
            std::vector<std::wstring> whitelist;
            for (const auto& entry : settings.games) {
                if (entry.exe.empty() && !entry.preset.empty())
                    whitelist.push_back(entry.preset);
            }

            if (MatchRunningGame(effectiveMappings, settings.excludedProcesses, &match)) {
                lastAutoMatchLogged.clear();
                haveTarget = true;
                targetName = match.preset;
            } else if (settings.autoMatch &&
                       AutoMatchGame(presets, identityCache,
                                     whitelist.empty() ? nullptr : &whitelist,
                                     settings.excludedProcesses, &autoMatched)) {
                haveTarget = true;
                // Log only when the match changes, not on every pass while the
                // game keeps running.
                if (autoMatched.name != lastAutoMatchLogged) {
                    Wh_Log(L"Auto-matched a running game to preset \"%s\"",
                           autoMatched.name.c_str());
                    lastAutoMatchLogged = autoMatched.name;
                }
            } else {
                lastAutoMatchLogged.clear();
                if (!settings.defaultPreset.empty()) {
                    haveTarget = true;
                    targetName = settings.defaultPreset;
                }
            }

            if (haveTarget)
                resolvedTarget =
                    targetName.empty() ? autoMatched.name : targetName;

            if (!haveTarget) {
                // No game running and no default: forget the previous target so a
                // future target always switches, even after manual changes.
                lastTargetName.clear();
                break;
            }

            Preset target{};
            bool targetFound = false;
            if (!targetName.empty()) {
                targetFound = FindGamePreset(presets, targetName, &target);
            } else {
                target = autoMatched;
                targetFound = true;
            }
            if (!targetFound) {
                lastTargetName.clear();  // retry once the preset exists again
                logProblem(L"No game-channel preset \"" + targetName +
                           L"\" found in Sonar.");
                break;
            }

            std::wstring currentName;
            for (const auto& preset : presets) {
                if (preset.id == currentGameId) {
                    currentName = preset.name;
                    break;
                }
            }
            if (_wcsicmp(currentName.c_str(), target.name.c_str()) == 0) {
                // Already on the right preset. Record it anyway, so a later manual
                // change in Sonar is respected instead of reverted on the next pass.
                lastTargetName = target.name;
                break;
            }
            if (_wcsicmp(lastTargetName.c_str(), target.name.c_str()) == 0) {
                // This target was applied by an earlier pass and Sonar now sits on
                // something else: the user switched by hand — respect that choice.
                break;
            }

            // Preset fields are only written at the moment of switching to a
            // preset, so manual edits made in Sonar while staying on one are
            // respected. The toggle can turn these writes off entirely.
            if (settings.writePresetAudioSettings) {
                // Spatial audio: a per-game override wins over the global setting.
                bool haveSpatialOverride = false;
                bool spatialOn = settings.spatialAudio;
                for (const auto& entry : settings.games) {
                    if (!entry.spatial.empty() && SamePresetKey(entry.preset, target)) {
                        spatialOn = (_wcsicmp(entry.spatial.c_str(), L"on") == 0);
                        haveSpatialOverride = true;
                        break;
                    }
                }
                if (haveSpatialOverride || spatialOn) {
                    ApplySpatialAudio(http, port, configsJson, target, spatialOn,
                                      settings);
                }

                // Volume boost / smart volume apply to every preset we switch to;
                // a per-game override in the Games list wins over the global value.
                int effBoostDb = settings.volumeBoostDb;
                bool effSmartOn = settings.smartVolumeEnabled;
                for (const auto& entry : settings.games) {
                    if (!SamePresetKey(entry.preset, target)) continue;
                    if (entry.volBoost >= 0) effBoostDb = entry.volBoost;
                    if (!entry.smartVol.empty()) {
                        effSmartOn = (_wcsicmp(entry.smartVol.c_str(), L"on") == 0);
                    }
                }
                ApplyVolumeSettings(http, port, configsJson, target, settings,
                                    effBoostDb, effSmartOn);
            }

            char path[128];
            snprintf(path, sizeof(path), "/configs/%s/select", target.id.c_str());
            if (http.Put(port, path)) {
                Wh_Log(L"Switched game channel to \"%s\" (%s)", target.name.c_str(),
                       target.id.c_str());
                // Record the target only after a successful switch: a failed PUT
                // must be retried on the next pass.
                lastTargetName = target.name;
                sonarLastSwitchId = target.id;
                // Remember what was selected before this first switch so it can be
                // restored when the mod stops (checklist item 3). Record at the
                // FIRST successful switch even when nothing was selected then — an
                // empty marker means "no re-select on stop". Deferring would let a
                // later switch capture the mod's own choice as pre-mod state.
                if (!sonarPrevSelRecorded) {
                    sonarPrevSel = currentGameId;  // may be empty
                    sonarPrevSelRecorded = true;
                }
            } else {
                logProblem(L"Failed to switch Sonar preset to \"" + targetName +
                           L"\"; will retry.");
            }
        } while (false);

        // ---- end of pass: adaptive heartbeat bookkeeping -------------------
        // Signature = what Sonar is on + desired target + preset list identity.
        // K=3 unchanged beats in a row double the period, capped at 4x base;
        // any change resets it to base (checklist item 5).
        std::wstring beatSig = FromUtf8(currentGameId);
        beatSig += L"\x1f";
        beatSig += resolvedTarget;
        beatSig += L"\x1e";
        for (const auto& p : presets) {
            beatSig += p.name;
            beatSig += L",";
        }
        if (beatSig == lastBeatSig) {
            unchangedBeats++;
            if (unchangedBeats >= 3 && heartbeatPeriodMs < baseMs * 4) {
                ULONGLONG doubled = (ULONGLONG)heartbeatPeriodMs * 2;
                DWORD cap = baseMs * 4;
                heartbeatPeriodMs = doubled > cap ? cap : (DWORD)doubled;
            }
        } else {
            unchangedBeats = 0;
            heartbeatPeriodMs = baseMs;
        }
        lastBeatSig.swap(beatSig);
        nextHeartbeatTick = GetTickCount64() + heartbeatPeriodMs;
    }

    if (g_foregroundHook) {
        UnhookWinEvent(g_foregroundHook);
        g_foregroundHook = nullptr;
    }
    // ---- Restore on disable (checklist items 3-9) -------------------------
    // Field snapshots are restored unconditionally when any exist (item 4);
    // the previous selection is re-selected only when one was recorded at the
    // first successful switch, is non-empty, AND Sonar still sits on the preset
    // this mod last switched to — if the user changed the selection manually in
    // Sonar afterwards, it is left alone. Re-select happens first, then fields;
    // snapshot keys are deleted only after both succeed, so any failure keeps
    // them for retry.
    int snapCount = Wh_GetIntValue(L"sonarSnapCount", -1);
    bool havePrevSel = sonarPrevSelRecorded && !sonarPrevSel.empty();
    if (snapCount > 0 || havePrevSel) {
        std::string selectedJson;
        if (!http.Get(port, "/configs/selected", selectedJson)) {
            Wh_Log(L"Restore: Sonar unavailable at stop — keeping snapshot "
                   L"keys for retry");
        } else {
            std::string curSel = ParseSelectedFor(selectedJson, "game");
            bool selOk = true;
            if (havePrevSel && !sonarLastSwitchId.empty() &&
                curSel != sonarLastSwitchId) {
                Wh_Log(L"Restore: Sonar selection changed to \"%s\" after the "
                       L"mod's last switch — leaving it as-is",
                       FromUtf8(curSel).c_str());
            } else if (havePrevSel && curSel != sonarPrevSel) {
                char selPath[128];
                snprintf(selPath, sizeof(selPath), "/configs/%s/select",
                         sonarPrevSel.c_str());
                if (!http.Put(port, selPath)) {
                    Wh_Log(L"Restore: failed to re-select previous preset "
                           L"\"%s\" — keeping snapshot keys for retry",
                           FromUtf8(sonarPrevSel).c_str());
                    selOk = false;
                } else {
                    Wh_Log(L"Restore: re-selected previous preset \"%s\"",
                           FromUtf8(sonarPrevSel).c_str());
                }
            }
            if (selOk && snapCount > 0 && !RestoreConfigSnapshots(http, port)) {
                Wh_Log(L"Restore: field restore incomplete — snapshot keys "
                       L"kept for retry");
            }
        }
    }
    Wh_Log(L"Stopped");
    return 0;
}

// ---- Discord screen share echo fix
//
// When you share your screen with sound, viewers can hear your microphone a
// second time through Discord's own playback sessions on Sonar's virtual
// outputs. While Discord is running this mutes those sessions — but only the
// ones on the target "SteelSeries Sonar - Microphone" output device below; no
// other device is touched. The recording side (your actual microphone input)
// is never touched, so you stay audible in voice channels.

constexpr wchar_t kSonarDeviceMarker[] = L"SteelSeries";
constexpr wchar_t kEchoTargetDevice[] = L"SteelSeries Sonar - Microphone";

std::vector<DWORD> DiscordPids() {
    std::vector<DWORD> pids;
    HANDLE snapshot = CreateToolhelp32Snapshot(TH32CS_SNAPPROCESS, 0);
    if (snapshot == INVALID_HANDLE_VALUE) return pids;
    PROCESSENTRY32W entry{};
    entry.dwSize = sizeof(entry);
    for (BOOL more = Process32FirstW(snapshot, &entry); more;
         more = Process32NextW(snapshot, &entry)) {
        if (_wcsnicmp(entry.szExeFile, L"Discord", 7) == 0) {
            pids.push_back(entry.th32ProcessID);
        }
    }
    CloseHandle(snapshot);
    return pids;
}

std::wstring AudioDeviceId(IMMDevice* device) {
    LPWSTR id = nullptr;
    std::wstring result;
    if (SUCCEEDED(device->GetId(&id)) && id) {
        result = id;
        CoTaskMemFree(id);
    }
    return result;
}

std::wstring AudioDeviceName(IMMDevice* device) {
    ComPtr<IPropertyStore> store;
    if (FAILED(device->OpenPropertyStore(STGM_READ, &store))) return {};
    PROPVARIANT value;
    PropVariantInit(&value);
    std::wstring name;
    if (SUCCEEDED(store->GetValue(PKEY_Device_FriendlyName, &value)) &&
        value.vt == VT_LPWSTR && value.pwszVal) {
        name = value.pwszVal;
    }
    PropVariantClear(&value);
    return name;
}

bool ContainsCi(const std::wstring& text, const wchar_t* needle) {
    if (!needle || !*needle) return true;
    std::wstring hay = text, nee = needle;
    for (auto& ch : hay) ch = (wchar_t)towlower(ch);
    for (auto& ch : nee) ch = (wchar_t)towlower(ch);
    return hay.find(nee) != std::wstring::npos;
}

struct EchoFixState {
    // "deviceId|sessionIdentifier" keys of sessions this mod muted, so they
    // can be restored when the option is turned off or the mod stops.
    std::set<std::wstring> mutedSessions;
    // The set as last written to local storage; storage is only rewritten
    // when it actually changes (the poll runs every few seconds).
    std::set<std::wstring> persistedMutes;
};

// The set of muted sessions is also kept in local storage, so the mutes can
// be undone even after Windhawk or the mod restarts mid-screen-share.
const int kMaxEchoMuteSlots = 64;

void PersistEchoMutes(const std::set<std::wstring>& sessions) {
    int oldCount = Wh_GetIntValue(L"echoFixMutedCount", 0);
    for (int i = 0; i < oldCount; i++) {
        wchar_t key[32];
        _snwprintf(key, ARRAYSIZE(key), L"echoFixMuted%d", i);
        Wh_DeleteValue(key);
    }
    int index = 0;
    for (const std::wstring& session : sessions) {
        if (index >= kMaxEchoMuteSlots) break;
        wchar_t key[32];
        _snwprintf(key, ARRAYSIZE(key), L"echoFixMuted%d", index);
        Wh_SetStringValue(key, session.c_str());
        index++;
    }
    Wh_SetIntValue(L"echoFixMutedCount", index);
}

void LoadEchoMutes(std::set<std::wstring>* sessions) {
    int count = Wh_GetIntValue(L"echoFixMutedCount", 0);
    for (int i = 0; i < count && i < kMaxEchoMuteSlots; i++) {
        wchar_t key[32];
        _snwprintf(key, ARRAYSIZE(key), L"echoFixMuted%d", i);
        wchar_t value[512];
        if (Wh_GetStringValue(key, value, ARRAYSIZE(value)) > 0) {
            sessions->insert(std::wstring(value));
        }
    }
}

// Mutes every Discord playback session on one output device. Sessions that
// are already muted (by you or by us) are left alone.
void MuteDiscordSessionsOn(IMMDevice* device,
                           const std::vector<DWORD>& discordPids,
                           EchoFixState& state,
                           std::set<std::wstring>& seenKeys) {
    std::wstring deviceId = AudioDeviceId(device);
    std::wstring deviceName = AudioDeviceName(device);

    ComPtr<IAudioSessionManager2> manager;
    if (FAILED(device->Activate(__uuidof(IAudioSessionManager2), CLSCTX_ALL,
                                nullptr,
                                (void**)manager.GetAddressOf()))) {
        return;
    }
    ComPtr<IAudioSessionEnumerator> sessions;
    if (FAILED(manager->GetSessionEnumerator(&sessions))) return;

    int count = 0;
    sessions->GetCount(&count);
    for (int i = 0; i < count; i++) {
        ComPtr<IAudioSessionControl> control;
        if (FAILED(sessions->GetSession(i, &control))) continue;
        ComPtr<IAudioSessionControl2> control2;
        if (FAILED(control.As(&control2))) continue;

        DWORD pid = 0;
        if (FAILED(control2->GetProcessId(&pid)) || pid == 0) continue;
        bool isDiscord = false;
        for (DWORD knownPid : discordPids) {
            if (knownPid == pid) { isDiscord = true; break; }
        }
        if (!isDiscord) continue;

        std::wstring key;
        LPWSTR sessionId = nullptr;
        if (SUCCEEDED(control2->GetSessionIdentifier(&sessionId)) &&
            sessionId) {
            key = deviceId + L"|" + sessionId;
            CoTaskMemFree(sessionId);
        } else {
            wchar_t buf[16];
            _snwprintf(buf, 16, L"%lu", pid);
            key = deviceId + L"|pid:" + buf;
        }
        seenKeys.insert(key);

        ComPtr<ISimpleAudioVolume> volume;
        if (FAILED(control.As(&volume))) continue;

        BOOL muted = FALSE;
        if (FAILED(volume->GetMute(&muted)) || muted) continue;
        if (FAILED(volume->SetMute(TRUE, nullptr))) {
            Wh_Log(L"Echo fix: failed to mute a Discord session on \"%s\"",
                   deviceName.c_str());
            continue;
        }
        state.mutedSessions.insert(key);
        Wh_Log(L"Echo fix: muted a Discord session on \"%s\"",
               deviceName.c_str());
    }
}

void ApplyEchoFix(EchoFixState& state) {
    auto discordPids = DiscordPids();
    if (discordPids.empty()) return;  // Discord is closed — nothing to do.

    ComPtr<IMMDeviceEnumerator> enumerator;
    if (FAILED(CoCreateInstance(__uuidof(MMDeviceEnumerator), nullptr,
                                CLSCTX_ALL, IID_PPV_ARGS(&enumerator)))) {
        return;
    }
    ComPtr<IMMDeviceCollection> devices;
    if (FAILED(enumerator->EnumAudioEndpoints(eRender, DEVICE_STATE_ACTIVE,
                                              &devices))) {
        return;
    }

    UINT count = 0;
    devices->GetCount(&count);
    bool haveSonarDevice = false;
    IMMDevice* target = nullptr;
    for (UINT i = 0; i < count; i++) {
        ComPtr<IMMDevice> device;
        if (FAILED(devices->Item(i, &device))) continue;
        std::wstring name = AudioDeviceName(device.Get());
        if (!ContainsCi(name, kSonarDeviceMarker)) continue;
        haveSonarDevice = true;
        // Real names carry a manufacturer suffix, e.g. "SteelSeries Sonar -
        // Microphone (SteelSeries Sonar Virtual Audio Device)".
        if (ContainsCi(name, kEchoTargetDevice)) {
            target = device.Get();
        }
    }
    // The doubled audio only reaches viewers when their default output device
    // is part of the SteelSeries stack; otherwise there is nothing to fix.
    ComPtr<IMMDevice> defaultDevice;
    if (SUCCEEDED(enumerator->GetDefaultAudioEndpoint(eRender, eMultimedia,
                                                      &defaultDevice)) &&
        !ContainsCi(AudioDeviceName(defaultDevice.Get()), kSonarDeviceMarker)) {
        return;
    }
    // Without Sonar in the picture there is no echo to fix — stay idle.
    if (!haveSonarDevice || !target) return;

    std::set<std::wstring> seenKeys;
    MuteDiscordSessionsOn(target, discordPids, state, seenKeys);
    // Keys whose sessions are gone (e.g. Discord was closed) stay recorded:
    // Windows remembers the mute and can restore it when an app reopens this
    // device, so a record is only dropped once its session could actually be
    // unmuted (see RestoreEchoFix).
    // Remember our mutes in local storage so they can be undone even after a
    // Windhawk or mod restart — but only when the set actually changed.
    if (state.mutedSessions != state.persistedMutes) {
        PersistEchoMutes(state.mutedSessions);
        state.persistedMutes = state.mutedSessions;
    }
}

// Unmutes exactly the sessions this mod muted, leaving yours untouched.
void RestoreEchoFix(EchoFixState& state) {
    // One enumerator for the whole pass instead of one per stored key.
    ComPtr<IMMDeviceEnumerator> enumerator;
    const bool haveEnumerator = SUCCEEDED(CoCreateInstance(
        __uuidof(MMDeviceEnumerator), nullptr, CLSCTX_ALL,
        IID_PPV_ARGS(&enumerator)));
    std::set<std::wstring> resolvedKeys;  // keys whose session was handled
    for (const std::wstring& key : state.mutedSessions) {
        if (!haveEnumerator) break;
        size_t sep = key.find(L'|');
        if (sep == std::wstring::npos) continue;
        std::wstring deviceId = key.substr(0, sep);
        std::wstring sessionId = key.substr(sep + 1);

        ComPtr<IMMDevice> device;
        if (FAILED(enumerator->GetDevice(deviceId.c_str(), &device))) {
            continue;
        }
        ComPtr<IAudioSessionManager2> manager;
        if (FAILED(device->Activate(__uuidof(IAudioSessionManager2),
                                    CLSCTX_ALL, nullptr,
                                    (void**)manager.GetAddressOf()))) {
            continue;
        }
        ComPtr<IAudioSessionEnumerator> sessions;
        if (FAILED(manager->GetSessionEnumerator(&sessions))) continue;

        int count = 0;
        sessions->GetCount(&count);
        for (int i = 0; i < count; i++) {
            ComPtr<IAudioSessionControl> control;
            if (FAILED(sessions->GetSession(i, &control))) continue;
            ComPtr<IAudioSessionControl2> control2;
            if (FAILED(control.As(&control2))) continue;

            LPWSTR currentId = nullptr;
            if (FAILED(control2->GetSessionIdentifier(&currentId)) ||
                !currentId) {
                continue;
            }
            bool match = sessionId == currentId;
            CoTaskMemFree(currentId);
            if (!match) continue;

            ComPtr<ISimpleAudioVolume> volume;
            if (FAILED(control.As(&volume))) continue;

            BOOL muted = FALSE;
            if (SUCCEEDED(volume->GetMute(&muted)) && muted) {
                volume->SetMute(FALSE, nullptr);
                Wh_Log(L"Echo fix: unmuted a Discord session on \"%s\"",
                       AudioDeviceName(device.Get()).c_str());
            }
            resolvedKeys.insert(key);  // session found and handled
            break;
        }
    }
    // Records whose device or session could not be found stay in storage:
    // Windows may still remember the mute and restore it when an app reopens
    // this device, so they are retried on a later pass instead of dropped.
    for (const std::wstring& key : resolvedKeys) {
        state.mutedSessions.erase(key);
    }
    if (state.mutedSessions != state.persistedMutes) {
        PersistEchoMutes(state.mutedSessions);
        state.persistedMutes = state.mutedSessions;
    }
}

DWORD WINAPI EchoFixThread(LPVOID) {
    if (FAILED(CoInitializeEx(nullptr, COINIT_MULTITHREADED))) {
        Wh_Log(L"Echo fix: COM init failed");
        return 1;
    }
    EchoFixState state;
    LoadEchoMutes(&state.mutedSessions);  // undo mutes from a previous run too
    DWORD waitMs = GetCurrentIntervalMs();
    while (true) {
        if (Wh_GetIntSetting(L"generalSettings.fixDiscordEcho")) {
            ApplyEchoFix(state);
        } else if (!state.mutedSessions.empty()) {
            RestoreEchoFix(state);  // option turned off — undo our mutes.
        }
        // The master lever governs this loop too: sleep on Check interval,
        // but wake immediately when settings change (g_echoWakeEvent) or the
        // mod unloads (g_stopEvent).
        HANDLE handles[2] = { g_stopEvent, g_echoWakeEvent };
        DWORD waitResult = WaitForMultipleObjects(2, handles, FALSE, waitMs);
        if (waitResult == WAIT_OBJECT_0) break;  // stop event
        waitMs = GetCurrentIntervalMs();         // re-read the master lever
    }
    RestoreEchoFix(state);
    CoUninitialize();
    Wh_Log(L"Echo fix stopped");
    return 0;
}

}  // namespace

BOOL WhTool_ModInit() {
    Wh_Log(L">");
    g_stopEvent = CreateEvent(nullptr, TRUE, FALSE, nullptr);
    if (!g_stopEvent) {
        Wh_Log(L"CreateEvent failed");
        return FALSE;
    }
    g_wakeEvent = CreateEvent(nullptr, FALSE, FALSE, nullptr);
    if (!g_wakeEvent) {
        Wh_Log(L"CreateEvent failed");
        return FALSE;
    }
    g_foregroundEvent = CreateEvent(nullptr, FALSE, FALSE, nullptr);
    if (!g_foregroundEvent) {
        Wh_Log(L"CreateEvent failed");
        return FALSE;
    }
    g_echoWakeEvent = CreateEvent(nullptr, FALSE, FALSE, nullptr);
    if (!g_echoWakeEvent) {
        Wh_Log(L"CreateEvent failed");
        return FALSE;
    }
    g_workerThread = CreateThread(nullptr, 0, WorkerThread, nullptr, 0, nullptr);
    if (!g_workerThread) {
        Wh_Log(L"CreateThread failed");
        return FALSE;
    }
    g_echoFixThread = CreateThread(nullptr, 0, EchoFixThread, nullptr, 0,
                                   nullptr);
    if (!g_echoFixThread) {
        Wh_Log(L"Echo fix thread creation failed");
        return FALSE;
    }
    return TRUE;
}

void WhTool_ModSettingsChanged() {
    SetEvent(g_wakeEvent);
    SetEvent(g_echoWakeEvent);
}

void WhTool_ModUninit() {
    Wh_Log(L">");
    g_stopRequested = true;
    SetEvent(g_wakeEvent);
    SetEvent(g_echoWakeEvent);
    SetEvent(g_stopEvent);
    WaitForSingleObject(g_workerThread, 10 * 1000);
    CloseHandle(g_workerThread);
    // The echo fix thread restores its mutes before exiting.
    WaitForSingleObject(g_echoFixThread, 5 * 1000);
    CloseHandle(g_echoFixThread);
    CloseHandle(g_wakeEvent);
    CloseHandle(g_foregroundEvent);
    CloseHandle(g_echoWakeEvent);
    CloseHandle(g_stopEvent);
}

////////////////////////////////////////////////////////////////////////////////
// Windhawk tool mod launcher boilerplate (dedicated process).
// https://github.com/ramensoftware/windhawk/wiki/Mods-as-tools:-Running-mods-in-a-dedicated-process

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

    WCHAR commandLine[MAX_PATH + 2 +
                       (sizeof(L" -tool-mod \"" WH_MOD_ID "\"") /
                        sizeof(WCHAR)) -
                   1];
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
        LPSTARTUPINFOW lpStartupInfo, LPPROCESS_INFORMATION lpProcessInformation,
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
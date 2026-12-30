// ==WindhawkMod==
// @id              taskbar-per-monitor-alignment
// @name            Per-monitor taskbar icon alignment
// @description     Choose icon alignment (Left, Center, Right) on Windows 10 and 11, and Start button placement (Left, Right) on Windows 11, separately for each monitor.
// @version         1.1.0
// @author          vmTools
// @github          https://github.com/VitalyTz
// @homepage        https://github.com/VitalyTz/windhawk-taskbar-per-monitor-alignment
// @donateUrl       https://ko-fi.com/vtools
// @license         MIT
// @include         explorer.exe
// @architecture    x86-64
// @compilerOptions -lole32 -loleaut32 -lruntimeobject -luuid -lcomctl32 -loleacc
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Per-monitor taskbar icon alignment

Choose how the taskbar looks on **each monitor separately**: its icons **Left**,
**Center**, **Right** or Windows' default, and the **Start button** at the left edge,
the right edge, or with the icons. Windows only offers one alignment for every
taskbar, and only Left or Center. On Windows 10 only the icons can be moved, because
its Start button is fixed.

[![Support on Ko-fi](https://raw.githubusercontent.com/VitalyTz/windhawk-taskbar-per-monitor-alignment/main/docs/support_me_on_kofi_150.png)](https://ko-fi.com/vtools)

Like this mod? You can [support its development on Ko-fi](https://ko-fi.com/vtools).

![Two monitors with different alignments: centered icons on one, left on the other](https://raw.githubusercontent.com/VitalyTz/windhawk-taskbar-per-monitor-alignment/main/docs/two-monitors.png)

On Windows 11 the Start button can be placed separately too:

![A monitor with centered icons and the Start button at the left edge](https://raw.githubusercontent.com/VitalyTz/windhawk-taskbar-per-monitor-alignment/main/docs/monitor2-overview.jpg)

| Icons | Start button | Result |
| --- | --- | --- |
| Left | with the icons | ![](https://raw.githubusercontent.com/VitalyTz/windhawk-taskbar-per-monitor-alignment/main/docs/icons-left.jpg) |
| Center | with the icons | ![](https://raw.githubusercontent.com/VitalyTz/windhawk-taskbar-per-monitor-alignment/main/docs/icons-center.jpg) |
| Right | with the icons | ![](https://raw.githubusercontent.com/VitalyTz/windhawk-taskbar-per-monitor-alignment/main/docs/icons-right.jpg) |
| Center | left edge | ![](https://raw.githubusercontent.com/VitalyTz/windhawk-taskbar-per-monitor-alignment/main/docs/icons-center-start-left.jpg) |
| Left | right edge | ![](https://raw.githubusercontent.com/VitalyTz/windhawk-taskbar-per-monitor-alignment/main/docs/icons-left-start-right.jpg) |

## Settings

![Mod settings](https://raw.githubusercontent.com/VitalyTz/windhawk-taskbar-per-monitor-alignment/main/docs/settings-v2.jpg)

* **Primary monitor / Other monitors** set the icon alignment and the Start button
  placement for every monitor of that kind. *Windows default* keeps whatever Windows
  is set to. Out of the box the primary monitor keeps Windows' own alignment and the
  other monitors are Left.
* **Per-monitor overrides** handle individual displays: add one row per monitor and
  pick it from the **Monitor** dropdown, *1st* to *6th from the left* or *Rightmost*.
  Positions follow the arrangement in Windows display settings, so they keep working
  when displays are renumbered or reconnected. Choose *Custom* to type a display
  device name (`DISPLAY1`), a monitor name (`DELL U2719D`) or part of a device path
  (`DISPLAY#DELA0C1`) instead. The first matching row wins.
* **Start button:** *Follow the icons* leaves it in the icon group, as Windows does.
  *Left edge* and *Right edge (next to the tray)* place it independently, and the
  icons close the gap. Choosing the edge the icons already gather at changes nothing.

Right is this mod's own option: Windows' alignment setting has no Right, so a Right
taskbar is told Left and its icons are aligned right in the taskbar's layout, stopping
at the system tray. The tray itself never moves.

## Installation

Install the mod. It takes over the running taskbars straight away, and also after an
update or when you disable and enable it, and changing settings applies immediately.
If a taskbar doesn't change, for instance after a Windows update has changed the
taskbar's internals, restart Windows Explorer once (Task Manager > Windows Explorer >
Restart). Enable **Show my taskbar on all displays** in Windows settings to get a
taskbar on every monitor.

Disabling the mod puts every taskbar back to Windows' own layout.

## Compatibility

Windows 11 and Windows 10, 64-bit, native taskbar only. Tested on Windows 11 26H2
(build 26300) with Windhawk 1.7.3, on three displays with different resolutions and
scales. Tested on Windows 10 22H2 (build 19045) with Windhawk 2.0 beta 1, on two displays.

**Windows 10:** icons can be Left, Center or Right per monitor, horizontal taskbars
only. The mod moves the window that holds the task buttons and checks the buttons'
extent a few times a second while Center or Right is in use. Windows 10's Start button
is a fixed window, so the Start button settings have no effect there.

![Centered icons on a Windows 10 taskbar](https://raw.githubusercontent.com/VitalyTz/windhawk-taskbar-per-monitor-alignment/main/docs/windows10-center.png)

On Windows 11 the mod relies on Windows' private taskbar internals. A Windows update
can change them: if the core hooks can't be found the mod refuses to start, and the
XAML-based features (Right icons, Start button placement) simply stay off. Start menu and search flyouts keep using Windows' own placement. No
registry values are changed. See below for tools that change the taskbar themselves.

Known limit: the Widgets button isn't taken into account, so with Widgets shown the
Start button's *Left edge* may overlap it, and so may *Right* icons or the *Right edge*
on a taskbar where Windows moves it.

## Other taskbar tools can interfere

Apps and mods that add their own taskbar features, such as Start11, StartAllBack,
ExplorerPatcher or other Windhawk taskbar mods, can take over how the taskbar buttons
are drawn and laid out. Center, Right and the Start button placement can then look
wrong or not apply, whatever this mod does.

A known case is **Start11's "Let Start11 enhance the taskbar"**. It draws the taskbar
buttons itself, in its own window laid over the taskbar, so the buttons this mod
positions are not the ones you see. With Right, for example, only some of the buttons
may show up, cut off on the left:

![Right alignment with Start11's taskbar enhancement on: only some buttons are visible](https://raw.githubusercontent.com/VitalyTz/windhawk-taskbar-per-monitor-alignment/main/docs/start11-symptom-right.png)

If you see this, open Start11, go to **Taskbar** and turn **Let Start11 enhance the
taskbar** off (or use the option below it, *Disable all taskbar features for
compatibility with other taskbar mods*), then restart Explorer. The page should look
like this:

![Start11's Taskbar page with Let Start11 enhance the taskbar switched off](https://raw.githubusercontent.com/VitalyTz/windhawk-taskbar-per-monitor-alignment/main/docs/start11-setting-v2.png)

For any other tool, switch its taskbar features off for a moment to check whether they
are the cause.

Source, build instructions and tests:
https://github.com/VitalyTz/windhawk-taskbar-per-monitor-alignment
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- primaryAlignment: default
  $name: Primary monitor alignment
  $options:
  - default: Windows default
  - left: Left
  - center: Center
  - right: Right
- secondaryAlignment: left
  $name: Other monitors alignment
  $options:
  - default: Windows default
  - left: Left
  - center: Center
  - right: Right
- primaryStartAlignment: follow
  $name: Primary monitor Start button
  $description: >-
    Where the Start button sits. Follow the icons keeps it in the icon group, where
    Windows puts it. Left and Right place it independently of the icons.
  $options:
  - follow: Follow the icons
  - left: Left edge
  - right: Right edge (next to the tray)
- secondaryStartAlignment: follow
  $name: Other monitors Start button
  $options:
  - follow: Follow the icons
  - left: Left edge
  - right: Right edge (next to the tray)
- monitors:
  - - monitor: custom
      $name: Monitor
      $description: >-
        Pick a monitor by where it sits from left to right, or choose Custom to
        type an identifier below. Positions follow the displays' arrangement in
        Windows display settings, so they keep working if the displays are renumbered.
      $options:
      - custom: Custom (use the identifier below)
      - pos1: 1st from the left
      - pos2: 2nd from the left
      - pos3: 3rd from the left
      - pos4: 4th from the left
      - pos5: 5th from the left
      - pos6: 6th from the left
      - last: Rightmost
    - device: ""
      $name: Custom monitor identifier
      $description: >-
        Used when Monitor is Custom. A display device name (DISPLAY1), a monitor
        friendly name (DELL U2719D), or part of a monitor device path
        (DISPLAY#DELA0C1, matched as a substring of the full path). Blank entries
        are ignored. First matching entry wins.
    - alignment: default
      $name: Icon alignment
      $options:
      - default: Windows default
      - left: Left
      - center: Center
      - right: Right
    - startAlignment: follow
      $name: Start button
      $options:
      - follow: Follow the icons
      - left: Left edge
      - right: Right edge (next to the tray)
  $name: Per-monitor overrides
*/
// ==/WindhawkModSettings==

#include <windhawk_utils.h>
#include <oleacc.h>
#include <oleidl.h>
#include <uiautomation.h>
#include <algorithm>
#include <cmath>
#include <atomic>
#include <mutex>
#include <optional>
#include <string>
#include <unordered_map>
#include <unordered_set>
#include <vector>

// Windows' GetCurrentTime macro collides with a XAML interface method.
#undef GetCurrentTime

#include <winrt/Windows.Foundation.h>
#include <winrt/Windows.UI.Xaml.Automation.h>
#include <winrt/Windows.UI.Xaml.Media.h>
#include <winrt/Windows.UI.Xaml.h>
#include <winrt/base.h>

// Windows' own TaskbarAlignment has only Left and Center; Right is this mod's
// own value, applied to the taskbar's XAML layout rather than to the setting.
constexpr int kWindowsDefault = -1;
constexpr int kLeft = 0;
constexpr int kCenter = 1;
constexpr int kRight = 2;
// The Start button's own choice. Left and Right share the icons' values; this one
// means it stays in the icon group, where Windows puts it.
constexpr int kFollowIcons = -1;

// A taskbar's wanted layout, packed into one int to travel in a window message:
// bit 0 is right-aligned icons, the next two bits are the Start button's mode + 1.
int PackLayout(bool right, int startMode) { return (right ? 1 : 0) | ((startMode + 1) << 1); }
bool LayoutWantsRight(int packed) { return (packed & 1) != 0; }
int LayoutStartMode(int packed) { return ((packed >> 1) & 3) - 1; }

// A rule can name its monitor by an identifier, or by where the monitor sits from
// left to right, which survives display renumbering and needs no typing.
constexpr int kPositionNone = -1;
constexpr int kPositionLast = -2;
constexpr int kMaxPositions = 6;

struct MonitorRule {
    std::wstring identifier;
    int alignment;
    int start = kFollowIcons;
    int position = kPositionNone;  // 0 is the leftmost monitor
};
struct Settings {
    int primary = -1;
    int secondary = -1;
    std::vector<MonitorRule> monitors;
    // True when some rule can only be matched through the display configuration,
    // so that lookup is skipped entirely for plain device-name rules.
    bool extendedIdentifiers = false;
    int primaryStart = kFollowIcons;
    int secondaryStart = kFollowIcons;
    bool usesPosition = false;
};
Settings g_settings;
std::mutex g_mutex;

// One entry per live TaskbarSettings. The site is kept only as an identity to compare
// against, never dereferenced and never AddRef'd: a reference held here could keep
// a taskbar band alive that is waiting for its settings to be destroyed. The HWND is
// looked up again whenever the cached one is gone, so moving a taskbar or changing
// the primary display is handled.
struct TaskbarEntry {
    void* site = nullptr;
    HWND hwnd = nullptr;
    // Windows' own alignment, as last read while no override applied to this taskbar.
    int windowsAlignment = 1;
};
std::unordered_map<void*, TaskbarEntry> g_taskbars;
std::unordered_map<void*, void*> g_interfaces;
// Settings objects whose taskbar couldn't be found, so the search isn't repeated on
// every read.
std::unordered_set<void*> g_adoptTried;
void* g_settingsInterfaceVtable;
// The ITaskListWndSite vtables of the primary and secondary taskbar band classes.
void* g_taskBandSiteVtable;
void* g_secondaryTaskBandSiteVtable;
std::atomic<bool> g_unloading = false;

// Reads a pointer from memory that may not be mapped, as when looking through an
// object of unknown size. ReadProcessMemory fails cleanly instead of faulting.
bool ReadPointerAt(const void* address, void** out) {
    SIZE_T read = 0;
    return ReadProcessMemory(GetCurrentProcess(), address, out, sizeof(*out), &read) &&
           read == sizeof(*out);
}

// C++/WinRT stores interface subobjects inside the implementation. Locate the
// exact symbol-resolved vtable instead of assuming a fixed interface offset,
// which was object + 0x10 in the build checked against Microsoft's symbols.
void* FindSettingsInterface(void* object) {
    // Without the vtable symbol, every empty slot would compare equal to null.
    if (!g_settingsInterfaceVtable) return nullptr;
    for (size_t offset = 0; offset < 32 * sizeof(void*); offset += sizeof(void*)) {
        void* candidate = nullptr;
        auto address = reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(object) + offset);
        if (!ReadPointerAt(address, &candidate)) break;
        if (candidate == g_settingsInterfaceVtable) return address;
    }
    return nullptr;
}

std::wstring NormalizeIdentifier(std::wstring value) {
    const auto first = value.find_first_not_of(L" \t");
    if (first == std::wstring::npos) return {};
    value = value.substr(first, value.find_last_not_of(L" \t") - first + 1);
    // Device names are interchangeable with their short form. Device paths start
    // with \\?\ and are left intact.
    if (value.starts_with(L"\\\\.\\")) value.erase(0, 4);
    for (auto& c : value) if (c >= L'a' && c <= L'z') c -= L'a' - L'A';
    return value;
}

// Identifiers of the monitor a taskbar currently sits on. Friendly name and path
// stay empty unless a configured rule needs them.
struct MonitorIdentity {
    std::wstring device;
    std::wstring friendly;
    std::wstring path;
    int position = -1;  // Index from the left among all active monitors, if known.
    int count = 0;
};

bool IdentifierMatches(const std::wstring& rule, const MonitorIdentity& monitor) {
    const auto wanted = NormalizeIdentifier(rule);
    if (wanted.empty()) return false;
    if (wanted == monitor.device) return true;
    if (!monitor.friendly.empty() && wanted == monitor.friendly) return true;
    // Only a rule that looks like part of a device path is matched loosely, so a
    // short friendly name can never match a path by accident.
    return wanted.find(L'#') != std::wstring::npos && !monitor.path.empty() &&
           monitor.path.find(wanted) != std::wstring::npos;
}

bool RuleMatches(const MonitorRule& rule, const MonitorIdentity& monitor) {
    if (rule.position == kPositionNone) return IdentifierMatches(rule.identifier, monitor);
    if (monitor.position < 0) return false;
    return rule.position == kPositionLast ? monitor.position == monitor.count - 1
                                          : monitor.position == rule.position;
}

// DISPLAY followed by digits is resolvable from the monitor info alone.
bool LooksLikeDeviceName(const std::wstring& rule) {
    const auto value = NormalizeIdentifier(rule);
    if (!value.starts_with(L"DISPLAY") || value.size() == 7) return false;
    for (size_t i = 7; i < value.size(); ++i)
        if (value[i] < L'0' || value[i] > L'9') return false;
    return true;
}

struct Placement { int icons = kWindowsDefault; int start = kFollowIcons; };

Placement SelectPlacement(const Settings& settings, const MonitorIdentity& monitor, bool primary) {
    for (const auto& rule : settings.monitors)
        if (RuleMatches(rule, monitor)) return {rule.alignment, rule.start};
    return primary ? Placement{settings.primary, settings.primaryStart}
                   : Placement{settings.secondary, settings.secondaryStart};
}

// A Start button wanted where the icons already gather is simply left in the group.
int ResolveStartMode(int start, int effectiveIcons) {
    return start < 0 || start == effectiveIcons ? kFollowIcons : start;
}

int ReadAlignment(const wchar_t* key) {
    const auto value = WindhawkUtils::StringSetting::make(key);
    return wcscmp(value, L"left") == 0   ? kLeft :
           wcscmp(value, L"center") == 0 ? kCenter :
           wcscmp(value, L"right") == 0  ? kRight :
                                           kWindowsDefault;
}

// Device name -> friendly name and device path, from the active display paths.
struct DisplayNames { std::wstring friendly; std::wstring path; };
std::unordered_map<std::wstring, DisplayNames> g_displayNames;
ULONGLONG g_displayNamesTick = 0;
bool g_displayNamesValid = false;
constexpr ULONGLONG kDisplayNamesLifetimeMs = 5000;

std::wstring Bounded(const wchar_t* value, size_t capacity) {
    return std::wstring(value, wcsnlen(value, capacity));
}

void RebuildDisplayNames() {
    g_displayNames.clear();
    g_displayNamesTick = GetTickCount64();
    g_displayNamesValid = true;
    UINT32 pathCount = 0, modeCount = 0;
    if (GetDisplayConfigBufferSizes(QDC_ONLY_ACTIVE_PATHS, &pathCount, &modeCount) != ERROR_SUCCESS)
        return;
    std::vector<DISPLAYCONFIG_PATH_INFO> paths(pathCount);
    std::vector<DISPLAYCONFIG_MODE_INFO> modes(modeCount);
    if (QueryDisplayConfig(QDC_ONLY_ACTIVE_PATHS, &pathCount, paths.data(), &modeCount,
                           modes.data(), nullptr) != ERROR_SUCCESS)
        return;
    paths.resize(pathCount);
    for (const auto& path : paths) {
        DISPLAYCONFIG_SOURCE_DEVICE_NAME source{};
        source.header.type = DISPLAYCONFIG_DEVICE_INFO_GET_SOURCE_NAME;
        source.header.size = sizeof(source);
        source.header.adapterId = path.sourceInfo.adapterId;
        source.header.id = path.sourceInfo.id;
        if (DisplayConfigGetDeviceInfo(&source.header) != ERROR_SUCCESS) continue;
        const auto device = NormalizeIdentifier(
            Bounded(source.viewGdiDeviceName, ARRAYSIZE(source.viewGdiDeviceName)));
        // Cloned displays share a source; the first active path wins.
        if (device.empty() || g_displayNames.contains(device)) continue;
        DISPLAYCONFIG_TARGET_DEVICE_NAME target{};
        target.header.type = DISPLAYCONFIG_DEVICE_INFO_GET_TARGET_NAME;
        target.header.size = sizeof(target);
        target.header.adapterId = path.targetInfo.adapterId;
        target.header.id = path.targetInfo.id;
        if (DisplayConfigGetDeviceInfo(&target.header) != ERROR_SUCCESS) continue;
        g_displayNames[device] = {
            NormalizeIdentifier(Bounded(target.monitorFriendlyDeviceName,
                                        ARRAYSIZE(target.monitorFriendlyDeviceName))),
            NormalizeIdentifier(Bounded(target.monitorDevicePath,
                                        ARRAYSIZE(target.monitorDevicePath)))};
    }
}

// Called with g_mutex held. Rebuilds on an unknown device so a newly attached
// monitor is picked up at once, and expires so a swapped monitor isn't stale.
void FillExtendedIdentity(MonitorIdentity& monitor) {
    const bool expired = !g_displayNamesValid ||
                         GetTickCount64() - g_displayNamesTick > kDisplayNamesLifetimeMs;
    if (expired || !g_displayNames.contains(monitor.device)) RebuildDisplayNames();
    const auto names = g_displayNames.find(monitor.device);
    if (names == g_displayNames.end()) return;
    monitor.friendly = names->second.friendly;
    monitor.path = names->second.path;
}

// The Start button can only go to an edge. Anything else leaves it in the icon group.
int ReadStartAlignment(const wchar_t* key) {
    const int alignment = ReadAlignment(key);
    return alignment == kLeft || alignment == kRight ? alignment : kFollowIcons;
}

// Left-to-right order of the active monitors, ties broken top to bottom.
struct MonitorSpot { HMONITOR monitor; LONG left; LONG top; };
void FillPosition(MonitorIdentity& identity, HMONITOR monitor) {
    std::vector<MonitorSpot> spots;
    EnumDisplayMonitors(nullptr, nullptr,
        [](HMONITOR handle, HDC, LPRECT, LPARAM data) -> BOOL {
            MONITORINFO info{};
            info.cbSize = sizeof(info);
            if (GetMonitorInfoW(handle, &info))
                reinterpret_cast<std::vector<MonitorSpot>*>(data)->push_back(
                    {handle, info.rcMonitor.left, info.rcMonitor.top});
            return TRUE;
        }, reinterpret_cast<LPARAM>(&spots));
    std::sort(spots.begin(), spots.end(), [](const MonitorSpot& a, const MonitorSpot& b) {
        return a.left != b.left ? a.left < b.left : a.top < b.top;
    });
    identity.count = static_cast<int>(spots.size());
    for (size_t i = 0; i < spots.size(); ++i)
        if (spots[i].monitor == monitor) identity.position = static_cast<int>(i);
}

int ReadPosition(const wchar_t* key) {
    const auto value = WindhawkUtils::StringSetting::make(key);
    if (wcscmp(value, L"last") == 0) return kPositionLast;
    if (wcsncmp(value, L"pos", 3) == 0 && value.get()[3] >= L'1' &&
        value.get()[3] <= L'0' + kMaxPositions && !value.get()[4])
        return value.get()[3] - L'1';
    return kPositionNone;
}

void LoadSettings() {
    Settings next;
    next.primary = ReadAlignment(L"primaryAlignment");
    next.secondary = ReadAlignment(L"secondaryAlignment");
    next.primaryStart = ReadStartAlignment(L"primaryStartAlignment");
    next.secondaryStart = ReadStartAlignment(L"secondaryStartAlignment");
    // Windhawk arrays are contiguous. Missing entries return an empty string.
    // Read the array length via a sentinel: blank device entries are allowed,
    // so inspect alignment as well (every real row has a non-empty selection).
    for (int i = 0; i < 256; ++i) {
        wchar_t deviceKey[64], alignmentKey[64], startKey[64], monitorKey[64];
        swprintf_s(deviceKey, L"monitors[%d].device", i);
        swprintf_s(alignmentKey, L"monitors[%d].alignment", i);
        swprintf_s(startKey, L"monitors[%d].startAlignment", i);
        swprintf_s(monitorKey, L"monitors[%d].monitor", i);
        if (!*WindhawkUtils::StringSetting::make(alignmentKey).get()) break;
        const auto device = WindhawkUtils::StringSetting::make(deviceKey);
        const int position = ReadPosition(monitorKey);
        // A row names its monitor by position, or else by a typed identifier.
        if (position != kPositionNone || *device.get())
            next.monitors.push_back({position != kPositionNone ? L"" : device.get(),
                                     ReadAlignment(alignmentKey), ReadStartAlignment(startKey),
                                     position});
    }
    for (const auto& rule : next.monitors) {
        if (rule.position != kPositionNone) next.usesPosition = true;
        else if (!LooksLikeDeviceName(rule.identifier)) next.extendedIdentifiers = true;
    }
    std::lock_guard lock(g_mutex);
    g_settings = std::move(next);
    // Display identifiers are only consulted through the new rules.
    g_displayNamesValid = false;
}

HWND WindowFromSite(IUnknown* site) {
    if (!site) return nullptr;
    IOleWindow* window = nullptr;
    if (FAILED(site->QueryInterface(IID_IOleWindow, reinterpret_cast<void**>(&window))))
        return nullptr;
    HWND hwnd = nullptr;
    HRESULT hr = window->GetWindow(&hwnd);
    window->Release();
    return SUCCEEDED(hr) && hwnd ? GetAncestor(hwnd, GA_ROOT) : nullptr;
}

bool OwnWindow(HWND hwnd) {
    if (!IsWindow(hwnd)) return false;
    DWORD process = 0;
    GetWindowThreadProcessId(hwnd, &process);
    return process == GetCurrentProcessId();
}

// The taskbar windows of this process: the primary one, and one per other monitor.
std::vector<HWND> TaskbarWindows() {
    std::vector<HWND> windows;
    EnumWindows([](HWND hwnd, LPARAM data) -> BOOL {
        DWORD process = 0;
        GetWindowThreadProcessId(hwnd, &process);
        wchar_t name[64]{};
        if (process == GetCurrentProcessId() && GetClassNameW(hwnd, name, ARRAYSIZE(name)) &&
            (wcscmp(name, L"Shell_TrayWnd") == 0 || wcscmp(name, L"Shell_SecondaryTrayWnd") == 0))
            reinterpret_cast<std::vector<HWND>*>(data)->push_back(hwnd);
        return TRUE;
    }, reinterpret_cast<LPARAM>(&windows));
    return windows;
}

struct TaskbarBand { void* object = nullptr; void* site = nullptr; };

// The band object behind a taskbar window and its ITaskListWndSite subobject, found
// the way the taskbar lays them out: the band is stored in the extra window memory
// of a child window, and the site is the subobject whose vtable is the site vtable.
// Works for taskbars that already exist, whatever created them.
TaskbarBand FindTaskbarBand(HWND taskbar) {
    wchar_t name[64]{};
    GetClassNameW(taskbar, name, ARRAYSIZE(name));
    HWND child;
    void* siteVtable;
    if (wcscmp(name, L"Shell_TrayWnd") == 0) {
        child = static_cast<HWND>(GetPropW(taskbar, L"TaskbandHWND"));
        siteVtable = g_taskBandSiteVtable;
    } else {
        child = FindWindowExW(taskbar, nullptr, L"WorkerW", nullptr);
        siteVtable = g_secondaryTaskBandSiteVtable;
    }
    if (!child || !siteVtable) return {};
    void* band = reinterpret_cast<void*>(GetWindowLongPtrW(child, 0));
    if (!band) return {};
    for (int slot = 0; slot < 20; ++slot) {
        void* candidate = static_cast<void**>(band) + slot;
        void* vtable = nullptr;
        if (!ReadPointerAt(candidate, &vtable)) break;
        if (vtable == siteVtable) return {band, candidate};
    }
    return {};
}

// Returns the taskbar window for a settings object, or null when the object is
// untracked or no window can be resolved.
HWND ResolveWindow(void* self) {
    void* site = nullptr;
    HWND cached = nullptr;
    {
        std::lock_guard lock(g_mutex);
        auto entry = g_taskbars.find(self);
        if (entry == g_taskbars.end()) return nullptr;
        cached = entry->second.hwnd;
        site = entry->second.site;
    }
    if (OwnWindow(cached)) return cached;
    // No window yet, or it was replaced: find the taskbar whose band owns this site.
    HWND found = nullptr;
    for (HWND taskbar : TaskbarWindows()) {
        if (site && FindTaskbarBand(taskbar).site == site) {
            found = taskbar;
            break;
        }
    }
    std::lock_guard lock(g_mutex);
    auto entry = g_taskbars.find(self);
    if (entry != g_taskbars.end()) entry->second.hwnd = found;
    return found;
}

// A TaskbarSettings that existed before the mod loaded was never seen by the
// constructor hook. It keeps the site it was constructed with, so look through it
// for the site or band of one of the taskbars that exist now.
constexpr size_t kAdoptScanBytes = 0x400;
bool AdoptTaskbarSettings(void* self) {
    // Taskbars another settings object has already claimed are not candidates, so an
    // object that doesn't hold its site in the scanned range is left alone rather than
    // given a taskbar that belongs to a neighbor.
    std::unordered_set<void*> claimed;
    {
        std::lock_guard lock(g_mutex);
        for (const auto& entry : g_taskbars) claimed.insert(entry.second.site);
    }
    std::vector<std::pair<HWND, TaskbarBand>> candidates;
    for (HWND taskbar : TaskbarWindows()) {
        const TaskbarBand band = FindTaskbarBand(taskbar);
        if (band.site && !claimed.contains(band.site)) candidates.push_back({taskbar, band});
    }
    // Offsets outermost: a member of this object comes before anything that lies
    // past its end, such as a neighboring TaskbarSettings on the heap, which holds
    // another taskbar's site.
    for (size_t offset = 0; offset < kAdoptScanBytes; offset += sizeof(void*)) {
        void* value = nullptr;
        if (!ReadPointerAt(static_cast<BYTE*>(self) + offset, &value)) break;
        for (const auto& [taskbar, band] : candidates) {
            if (value != band.site && value != band.object) continue;
            void* iface = FindSettingsInterface(self);
            {
                std::lock_guard lock(g_mutex);
                g_taskbars[self] = {band.site, taskbar};
                if (iface) g_interfaces[iface] = self;
            }
            Wh_Log(L"Adopted existing taskbar settings %p -> window %p", self, taskbar);
            return true;
        }
    }
    return false;
}

using SettingsCtor = void* (WINAPI*)(void*, void*, IUnknown*);
SettingsCtor g_ctor;
void* WINAPI SettingsCtorHook(void* self, void* host, IUnknown* site) {
    // Identity only: the site isn't AddRef'd or kept alive, see TaskbarEntry.
    const HWND early = WindowFromSite(site);
    {
        std::lock_guard lock(g_mutex);
        // Register before construction: Alignment can be read by the ctor.
        g_taskbars[self] = {site, early};
        g_adoptTried.erase(self);
    }
    void* result = g_ctor(self, host, site);
    void* iface = FindSettingsInterface(self);
    {
        std::lock_guard lock(g_mutex);
        if (iface) g_interfaces[iface] = self;
    }
    Wh_Log(L"Taskbar settings %p -> site %p, window %p, alignment interface %p",
           self, site, early, iface);
    if (!iface)
        Wh_Log(L"Interface layout not recognized; only direct alignment reads can be customized.");
    return result;
}

using SettingsDtor = void (WINAPI*)(void*);
SettingsDtor g_dtor;
void WINAPI SettingsDtorHook(void* self) {
    {
        std::lock_guard lock(g_mutex);
        g_taskbars.erase(self);
        g_adoptTried.erase(self);
        for (auto i = g_interfaces.begin(); i != g_interfaces.end();) {
            if (i->second == self) i = g_interfaces.erase(i);
            else ++i;
        }
    }
    g_dtor(self);
}

// Defined with the rest of the layout code below.
void RequestLayout(HWND hwnd, bool wantRight, int startMode);

// The placement configured for whichever monitor this taskbar is on now.
Placement PlacementForWindow(HWND hwnd) {
    auto monitor = MonitorFromWindow(hwnd, MONITOR_DEFAULTTONULL);
    MONITORINFOEXW info{};
    info.cbSize = sizeof(info);
    if (!monitor || !GetMonitorInfoW(monitor, &info)) return {};
    MonitorIdentity identity;
    identity.device = NormalizeIdentifier(Bounded(info.szDevice, ARRAYSIZE(info.szDevice)));
    bool usesPosition;
    {
        std::lock_guard lock(g_mutex);
        usesPosition = g_settings.usesPosition;
    }
    if (usesPosition) FillPosition(identity, monitor);
    std::lock_guard lock(g_mutex);
    if (g_settings.extendedIdentifiers) FillExtendedIdentity(identity);
    return SelectPlacement(g_settings, identity, (info.dwFlags & MONITORINFOF_PRIMARY) != 0);
}

// Asks for the taskbar's layout to match its placement. Right icons and a Start
// button away from the icon group are applied to the taskbar's XAML.
void ApplyPlacement(HWND hwnd, const Placement& placement) {
    int windowsAlignment = kCenter;
    {
        std::lock_guard lock(g_mutex);
        for (const auto& entry : g_taskbars)
            if (entry.second.hwnd == hwnd) { windowsAlignment = entry.second.windowsAlignment; break; }
    }
    const int effectiveIcons = placement.icons >= 0 ? placement.icons : windowsAlignment;
    RequestLayout(hwnd, placement.icons == kRight, ResolveStartMode(placement.start, effectiveIcons));
}

using AlignmentGetter = int (WINAPI*)(void*);
AlignmentGetter g_alignment;
int OverrideAlignment(void* self, int original) {
    if (g_unloading) return original;
    HWND hwnd = ResolveWindow(self);
    if (!hwnd) {
        // Not seen by the constructor hook: it may predate the mod. Look once.
        bool first;
        {
            std::lock_guard lock(g_mutex);
            first = !g_taskbars.contains(self) && g_adoptTried.insert(self).second;
        }
        if (first && AdoptTaskbarSettings(self)) hwnd = ResolveWindow(self);
        if (!hwnd) return original;
    }
    const Placement placement = PlacementForWindow(hwnd);
    const int selected = placement.icons;
    if (selected == kWindowsDefault) {
        // No override: this is Windows' own answer, which the Start button's
        // placement may depend on.
        std::lock_guard lock(g_mutex);
        auto entry = g_taskbars.find(self);
        if (entry != g_taskbars.end()) entry->second.windowsAlignment = original;
    }
    ApplyPlacement(hwnd, placement);
    // Right is this mod's own: Windows is told Left, and the icons are moved to
    // the right in the taskbar's layout instead.
    if (selected == kRight) return kLeft;
    return selected == kWindowsDefault ? original : selected;
}

int WINAPI AlignmentHook(void* self) {
    return OverrideAlignment(self, g_alignment(self));
}

using AbiAlignmentGetter = HRESULT (WINAPI*)(void*, int*);
AbiAlignmentGetter g_abiAlignment;
HRESULT WINAPI AbiAlignmentHook(void* iface, int* value) {
    // A safety net, and optional: the original normally reaches the direct getter
    // internally, so a COM read passes through both hooks and overriding twice is
    // harmless, because the answer comes from the monitor, not from the value being
    // overridden. This hook covers a build where the COM getter reads the setting
    // itself.
    HRESULT result = g_abiAlignment(iface, value);
    if (FAILED(result) || !value || g_unloading) return result;
    void* self = nullptr;
    {
        std::lock_guard lock(g_mutex);
        auto entry = g_interfaces.find(iface);
        if (entry != g_interfaces.end()) self = entry->second;
    }
    if (self) *value = OverrideAlignment(self, *value);
    return result;
}

// ---------------------------------------------------------------------------
// Right alignment
//
// Windows has no Right alignment to ask for, so the icons are moved by setting
// HorizontalAlignment on the taskbar's own item repeater. Reaching it needs the
// taskbar host belonging to this taskbar: ITaskListWndSite, the site the settings
// object was constructed with, exposes GetTaskbarHost as a virtual, and the host
// holds the XAML element. Every XAML touch happens on the taskbar's own thread,
// through a subclass on the taskbar window.
// ---------------------------------------------------------------------------

using namespace winrt::Windows::UI::Xaml;

constexpr PCWSTR kRepeaterName = L"TaskbarFrameRepeater";

using GetTaskbarHostProc = void*(WINAPI*)(void* self, void** result);
using DecrefProc = void(WINAPI*)(void* self);
// Primary and secondary taskbars use different band and tray classes, each with
// its own GetTaskbarHost; the one to call is whichever the site's vtable holds.
void* g_taskbarHostGetters[4];
void* g_frameHeight;
DecrefProc g_decref;
bool g_rightSupported;

// TaskbarHost::FrameHeight begins by advancing this to the XAML element the host
// holds, which is where that element's offset is read from rather than assumed.
size_t TaskbarElementOffset() {
    if (!g_frameHeight) return 0;
#if defined(_M_X64)
    auto* code = static_cast<const BYTE*>(g_frameHeight);
    //  48 83 EC xx    sub rsp, xx
    //  48 83 C1 xx    add rcx, xx
    if (code[0] == 0x48 && code[1] == 0x83 && code[2] == 0xEC && code[4] == 0x48 &&
        code[5] == 0x83 && code[6] == 0xC1 && code[7] <= 0x7f)
        return code[7];
#elif defined(_M_ARM64)
    // Same decoder as taskbar-multirow. Not run on ARM64 hardware by this mod's author.
    //  7f2303d5  pacibsp
    //  fd7bbfa9  stp   fp, lr, [sp, #-0x10]!
    //  fd030091  mov   fp, sp
    //  080c41f8  ldr   x8, [x0, #0x10]!
    auto* p = static_cast<const DWORD*>(g_frameHeight);
    if (p[0] == 0xD503237F && (p[1] & 0xFFC07FFF) == 0xA9807BFD && p[2] == 0x910003FD &&
        (p[3] & 0xFFF00FE0) == 0xF8400C00)
        return (p[3] >> 12) & 0xFF;
#endif
    return 0;
}

FrameworkElement TaskbarElementFromSite(void* site) {
    const size_t offset = TaskbarElementOffset();
    void* vtable = nullptr;
    if (!site || !offset || !g_decref || !ReadPointerAt(site, &vtable) || !vtable)
        return nullptr;
    GetTaskbarHostProc getTaskbarHost = nullptr;
    for (size_t slot = 0; slot < 64 && !getTaskbarHost; ++slot) {
        void* entry = nullptr;
        if (!ReadPointerAt(static_cast<void**>(vtable) + slot, &entry)) break;
        for (void* candidate : g_taskbarHostGetters)
            if (candidate && entry == candidate)
                getTaskbarHost = reinterpret_cast<GetTaskbarHostProc>(entry);
    }
    if (!getTaskbarHost) return nullptr;
    // A shared_ptr comes back by value: the object, then its control block.
    void* host[2]{};
    getTaskbarHost(site, host);
    FrameworkElement element{nullptr};
    void* unknown = nullptr;
    if (host[0] && ReadPointerAt(static_cast<BYTE*>(host[0]) + offset, &unknown) && unknown)
        static_cast<IUnknown*>(unknown)->QueryInterface(winrt::guid_of<FrameworkElement>(),
                                                        winrt::put_abi(element));
    if (host[1]) g_decref(host[1]);
    return element;
}

FrameworkElement FindDescendantByClass(const FrameworkElement& element, PCWSTR className,
                                       int depth) {
    if (!element || depth <= 0) return nullptr;
    const int count = Media::VisualTreeHelper::GetChildrenCount(element);
    for (int i = 0; i < count; ++i) {
        auto child = Media::VisualTreeHelper::GetChild(element, i).try_as<FrameworkElement>();
        if (!child) continue;
        if (std::wstring_view(winrt::get_class_name(child)) == className) return child;
        if (auto found = FindDescendantByClass(child, className, depth - 1)) return found;
    }
    return nullptr;
}

FrameworkElement FindDescendantByName(const FrameworkElement& element, PCWSTR name, int depth) {
    if (!element || depth <= 0) return nullptr;
    const int count = Media::VisualTreeHelper::GetChildrenCount(element);
    for (int i = 0; i < count; ++i) {
        auto child = Media::VisualTreeHelper::GetChild(element, i).try_as<FrameworkElement>();
        if (!child) continue;
        if (std::wstring_view(child.Name()) == name) return child;
        if (auto found = FindDescendantByName(child, name, depth - 1)) return found;
    }
    return nullptr;
}

constexpr PCWSTR kTrayClassName = L"SystemTray.SystemTrayFrame";
constexpr PCWSTR kStartButtonClassName = L"Taskbar.ExperienceToggleButton";
constexpr PCWSTR kStartButtonAutomationId = L"StartButton";

FrameworkElement FindStartButton(const FrameworkElement& element, int depth) {
    if (!element || depth <= 0) return nullptr;
    const int count = Media::VisualTreeHelper::GetChildrenCount(element);
    for (int i = 0; i < count; ++i) {
        auto child = Media::VisualTreeHelper::GetChild(element, i).try_as<FrameworkElement>();
        if (!child) continue;
        if (std::wstring_view(winrt::get_class_name(child)) == kStartButtonClassName &&
            std::wstring_view(Automation::AutomationProperties::GetAutomationId(child)) ==
                kStartButtonAutomationId)
            return child;
        if (auto found = FindStartButton(child, depth - 1)) return found;
    }
    return nullptr;
}

// A margin this mod adjusts on the right. Windows may change the rest of it later, for
// instance when the alignment flips, so the base is read again whenever the margin
// isn't what was last written, instead of writing back a stale copy of an original.
struct MarginTrack {
    Thickness base{};
    Thickness written{};
    bool active = false;
};

bool SameThickness(const Thickness& a, const Thickness& b);

void SetTrackedMargin(const FrameworkElement& element, MarginTrack& track, double rightAdjustment) {
    const Thickness current = element.Margin();
    if (!track.active || !SameThickness(current, track.written)) {
        track.base = current;
        track.active = true;
    }
    Thickness desired = track.base;
    desired.Right += rightAdjustment;
    track.written = desired;
    if (!SameThickness(current, desired)) element.Margin(desired);
}

void RestoreTrackedMargin(const FrameworkElement& element, MarginTrack& track) {
    // Leave a margin Windows set itself in the meantime alone.
    if (track.active && SameThickness(element.Margin(), track.written)) element.Margin(track.base);
    track.active = false;
}

// What one taskbar has been changed to, so it can be put back exactly.
struct LayoutState {
    winrt::weak_ref<FrameworkElement> top;
    winrt::weak_ref<FrameworkElement> repeater;
    winrt::weak_ref<FrameworkElement> tray;
    winrt::weak_ref<FrameworkElement> start;
    HorizontalAlignment originalAlignment = HorizontalAlignment::Stretch;
    MarginTrack repeaterMargin;
    MarginTrack startMargin;
    Media::Transform startOriginalTransform{nullptr};
    Media::TranslateTransform startTransform{nullptr};
    int64_t alignmentCallback = 0;
    winrt::event_token trayResized{};
    winrt::event_token layoutUpdated{};
    bool wantRight = false;
    int wantStart = kFollowIcons;
    bool rightApplied = false;
    bool startApplied = false;
};
// Touched only from a taskbar's own thread. Recursive because writing a property
// calls back into the handlers below on the same thread.
std::recursive_mutex g_xamlMutex;
// Holds strong XAML references, which must only be released on the taskbar's thread
// and not during process exit or unload, so its destructor is suppressed and it is
// reset explicitly, on that thread, when the mod is unloaded.
[[clang::no_destroy]] std::optional<std::unordered_map<HWND, LayoutState>> g_layouts{std::in_place};

LayoutState* FindLayout(HWND hwnd) {
    if (!g_layouts) return nullptr;
    auto found = g_layouts->find(hwnd);
    return found == g_layouts->end() ? nullptr : &found->second;
}

bool SameThickness(const Thickness& a, const Thickness& b) {
    return a.Left == b.Left && a.Top == b.Top && a.Right == b.Right && a.Bottom == b.Bottom;
}

// Brings the taskbar's XAML in line with what is wanted. Safe to call repeatedly:
// it only writes a property whose value would change, so it can run on every
// layout pass without feeding back into layout.
void ReapplyLayout(LayoutState& state) {
    auto repeater = state.repeater.get();
    auto top = state.top.get();
    if (!repeater || !top) return;
    auto tray = state.tray.get();
    const double trayWidth = tray ? tray.ActualWidth() : 0;

    // Icons. The item area spans the whole taskbar, tray included, so right-aligned
    // icons reserve the tray's width as margin.
    if (state.wantRight) {
        if (repeater.HorizontalAlignment() != HorizontalAlignment::Right)
            repeater.HorizontalAlignment(HorizontalAlignment::Right);
        SetTrackedMargin(repeater, state.repeaterMargin, trayWidth);
        state.rightApplied = true;
    } else if (state.rightApplied) {
        repeater.HorizontalAlignment(state.originalAlignment);
        RestoreTrackedMargin(repeater, state.repeaterMargin);
        state.rightApplied = false;
    }

    // Start button. Its slot is taken out of the icon group with a negative margin,
    // so the icons close the gap, and the button is moved to its edge with a render
    // transform, which doesn't affect layout.
    auto start = state.start.get();
    if (!start) return;
    if (state.wantStart != kFollowIcons) {
        if (!state.startApplied) {
            state.startOriginalTransform = start.RenderTransform();
            state.startTransform = Media::TranslateTransform();
            start.RenderTransform(state.startTransform);
            state.startApplied = true;
        }
        // ActualWidth excludes margins, so it doesn't change with the one set below.
        const double width = start.ActualWidth();
        SetTrackedMargin(start, state.startMargin, -width);

        const double slot = start.TransformToVisual(top).TransformPoint({0, 0}).X -
                            state.startTransform.X();
        const double available = top.ActualWidth();
        const double target = state.wantStart == kLeft ? 0 : available - trayWidth - width;
        const double offset = target - slot;
        if (std::abs(offset - state.startTransform.X()) > 0.5) state.startTransform.X(offset);
    } else if (state.startApplied) {
        RestoreTrackedMargin(start, state.startMargin);
        start.RenderTransform(state.startOriginalTransform);
        state.startApplied = false;
    }
}

// Windows reassigns the alignment whenever its own setting is applied; put it back.
void OnAlignmentPropertyChanged(DependencyObject sender, DependencyProperty) {
    if (g_unloading) return;
    auto element = sender.try_as<FrameworkElement>();
    if (!element) return;
    std::lock_guard lock(g_xamlMutex);
    if (!g_layouts) return;
    for (auto& entry : *g_layouts) {
        if (entry.second.wantRight && entry.second.repeater.get() == element) {
            ReapplyLayout(entry.second);
            return;
        }
    }
}

void ReleaseLayoutHandlers(LayoutState& state) {
    auto repeater = state.repeater.get();
    if (repeater && state.alignmentCallback)
        repeater.UnregisterPropertyChangedCallback(
            FrameworkElement::HorizontalAlignmentProperty(), state.alignmentCallback);
    if (repeater && state.layoutUpdated.value) repeater.LayoutUpdated(state.layoutUpdated);
    if (auto tray = state.tray.get())
        if (state.trayResized.value) tray.SizeChanged(state.trayResized);
}

// Runs on the taskbar's own thread. Returns false when the taskbar's XAML isn't
// built yet and the call should be repeated shortly; the tree is empty while a
// taskbar is still being created.
bool ApplyLayout(HWND hwnd, bool wantRight, int wantStart) {
    std::lock_guard lock(g_xamlMutex);
    if (!g_layouts) return true;
    LayoutState* existing = FindLayout(hwnd);
    if (!existing) {
        if (!wantRight && wantStart == kFollowIcons) return true;  // Nothing to undo.
        auto root = TaskbarElementFromSite(FindTaskbarBand(hwnd).site);
        if (!root) return false;
        // The host's element may sit anywhere in the tree; search from the top.
        FrameworkElement top = root;
        if (auto content = root.XamlRoot() ? root.XamlRoot().Content().try_as<FrameworkElement>()
                                           : nullptr)
            top = content;
        auto repeater = FindDescendantByName(top, kRepeaterName, 64);
        if (!repeater) return false;
        LayoutState state;
        state.top = winrt::make_weak(top);
        state.repeater = winrt::make_weak(repeater);
        state.originalAlignment = repeater.HorizontalAlignment();
        if (auto tray = FindDescendantByClass(top, kTrayClassName, 64)) {
            state.tray = winrt::make_weak(tray);
            state.trayResized = tray.SizeChanged([hwnd](auto const&, auto const&) {
                std::lock_guard lock(g_xamlMutex);
                if (auto* found = FindLayout(hwnd)) ReapplyLayout(*found);
            });
        }
        if (auto start = FindStartButton(top, 64)) state.start = winrt::make_weak(start);
        state.layoutUpdated = repeater.LayoutUpdated([hwnd](auto const&, auto const&) {
            std::lock_guard lock(g_xamlMutex);
            if (auto* found = FindLayout(hwnd)) ReapplyLayout(*found);
        });
        state.alignmentCallback = repeater.RegisterPropertyChangedCallback(
            FrameworkElement::HorizontalAlignmentProperty(), OnAlignmentPropertyChanged);
        existing = &g_layouts->emplace(hwnd, std::move(state)).first->second;
        Wh_Log(L"Taskbar layout ready for window %p (start button %s)", hwnd,
               existing->start.get() ? L"found" : L"missing");
    }
    LayoutState& state = *existing;
    if (!state.repeater.get() || !state.top.get()) {  // The taskbar's XAML tree is gone.
        ReleaseLayoutHandlers(state);
        g_layouts->erase(hwnd);
        return !wantRight && wantStart == kFollowIcons;
    }
    // The Start button may not exist yet when the repeater already does.
    if (!state.start.get() && wantStart != kFollowIcons) {
        if (auto start = FindStartButton(state.top.get(), 64))
            state.start = winrt::make_weak(start);
        else
            return false;
    }
    state.wantRight = wantRight;
    state.wantStart = wantStart;
    ReapplyLayout(state);
    if (!wantRight && wantStart == kFollowIcons) {
        ReleaseLayoutHandlers(state);
        g_layouts->erase(hwnd);
    }
    return true;
}

UINT g_applyMessage;
// Taskbar windows this mod has subclassed, with the last request posted to each.
// The value packs the wanted layout, see PackLayout.
struct ApplyRequest { bool pending = false; int value = -1; int attempts = 0; };
constexpr UINT_PTR kRetryTimerId = 0x7B41;
constexpr UINT kRetryIntervalMs = 400;
constexpr int kMaxAttempts = 50;
// wParam of the apply message: 0 applies a layout, this releases the XAML state.
constexpr WPARAM kTeardown = 1;
std::unordered_map<HWND, ApplyRequest> g_applyRequests;

LRESULT CALLBACK TaskbarSubclassProc(HWND hwnd, UINT message, WPARAM wParam,
                                     LPARAM lParam, DWORD_PTR) {
    if (message == WM_NCDESTROY) {
        // The taskbar is going away, for instance its monitor was unplugged: drop
        // everything that refers to it, on this thread.
        KillTimer(hwnd, kRetryTimerId);
        {
            std::lock_guard lock(g_xamlMutex);
            if (auto* found = FindLayout(hwnd)) {
                ReleaseLayoutHandlers(*found);
                g_layouts->erase(hwnd);
            }
        }
        std::lock_guard lock(g_mutex);
        g_applyRequests.erase(hwnd);
        return DefSubclassProc(hwnd, message, wParam, lParam);
    }
    const bool isApply = g_applyMessage && message == g_applyMessage;
    const bool isRetry = message == WM_TIMER && wParam == kRetryTimerId;
    if (isApply && wParam == kTeardown) {
        std::lock_guard lock(g_xamlMutex);
        // Normally empty by now, each window having had its restore. A read that raced
        // with unloading can leave a fresh entry behind: restore and release it too.
        if (g_layouts) {
            for (auto& entry : *g_layouts) {
                entry.second.wantRight = false;
                entry.second.wantStart = kFollowIcons;
                ReapplyLayout(entry.second);
                ReleaseLayoutHandlers(entry.second);
            }
        }
        g_layouts.reset();
        return 0;
    }
    if (isApply || isRetry) {
        if (isRetry) KillTimer(hwnd, kRetryTimerId);
        int packed = static_cast<int>(lParam);
        int attempt = 0;
        {
            std::lock_guard lock(g_mutex);
            auto entry = g_applyRequests.find(hwnd);
            if (entry != g_applyRequests.end()) {
                if (isApply) {
                    entry->second.pending = false;
                    entry->second.attempts = 0;
                    entry->second.value = packed;
                }
                packed = entry->second.value;
                attempt = entry->second.attempts++;
            } else if (isRetry) {
                return 0;
            }
        }
        // Nothing left to apply: a retry still pending from an earlier request is moot.
        if (packed == 0) KillTimer(hwnd, kRetryTimerId);
        const bool wantRight = LayoutWantsRight(packed);
        const int wantStart = LayoutStartMode(packed);
        if (!ApplyLayout(hwnd, wantRight, wantStart) && packed != 0 &&
            attempt < kMaxAttempts && !g_unloading)
            SetTimer(hwnd, kRetryTimerId, kRetryIntervalMs, nullptr);
        return 0;
    }
    if (message == WM_TIMER && wParam == kRetryTimerId) return 0;
    return DefSubclassProc(hwnd, message, wParam, lParam);
}

// Callable from any thread, including from inside an alignment read: the work
// itself is posted, so no XAML is touched here.
void RequestLayout(HWND hwnd, bool wantRight, int startMode) {
    const int packed = PackLayout(wantRight, startMode);
    if (!g_applyMessage || (packed != 0 && !g_rightSupported)) return;
    bool needSubclass;
    {
        std::lock_guard lock(g_mutex);
        needSubclass = !g_applyRequests.contains(hwnd);
        // Nothing to restore for a taskbar that was never changed.
        if (needSubclass && packed == 0) return;
    }
    // This sends a message to the taskbar's thread, which may itself be waiting for
    // g_mutex in an alignment read, so it must never run with g_mutex held. Two
    // threads racing here both subclass, which only updates the same subclass.
    if (needSubclass &&
        !WindhawkUtils::SetWindowSubclassFromAnyThread(hwnd, TaskbarSubclassProc, 0)) {
        Wh_Log(L"Subclassing taskbar window %p failed", hwnd);
        return;
    }
    {
        std::lock_guard lock(g_mutex);
        if (!g_unloading) {
            auto& entry = g_applyRequests[hwnd];
            if (entry.pending && entry.value == packed) return;
            entry.pending = true;
            entry.value = packed;
            PostMessageW(hwnd, g_applyMessage, 0, packed);
            return;
        }
    }
    // Wh_ModBeforeUninit has already collected the windows to restore and won't see
    // this one, so undo the subclass added above.
    if (needSubclass)
        WindhawkUtils::RemoveWindowSubclassFromAnyThread(hwnd, TaskbarSubclassProc);
}

// Asks every taskbar to read its settings again. With wait set the delivery is
// synchronous and unbounded, which unloading needs: a message that times out is not
// withdrawn, and would be read after this module is gone.
void RefreshTaskbars(bool wait = false) {
    for (HWND hwnd : TaskbarWindows()) {
        const LPARAM section = reinterpret_cast<LPARAM>(L"TraySettings");
        if (wait) {
            SendMessageW(hwnd, WM_SETTINGCHANGE, 0, section);
        } else {
            DWORD_PTR result;
            SendMessageTimeoutW(hwnd, WM_SETTINGCHANGE, 0, section,
                                SMTO_ABORTIFHUNG | SMTO_BLOCK, 2000, &result);
        }
    }
}

// Alignment isn't necessarily read again after a settings change, so the taskbars
// whose layout is handled in XAML are updated directly as well.
void RefreshLayouts() {
    std::vector<HWND> windows = TaskbarWindows();
    {
        std::lock_guard lock(g_mutex);
        for (const auto& entry : g_applyRequests) windows.push_back(entry.first);
    }
    std::sort(windows.begin(), windows.end());
    windows.erase(std::unique(windows.begin(), windows.end()), windows.end());
    for (HWND hwnd : windows)
        if (IsWindow(hwnd)) ApplyPlacement(hwnd, PlacementForWindow(hwnd));
}

// ---------------------------------------------------------------------------
// Windows 10
//
// The Windows 10 taskbar is a classic window tree with no XAML and no taskbar.dll
// settings object: the buttons live in an MSTaskListWClass window, always laid out from
// its left edge. Center and Right are done by moving the window that holds them to the
// right without resizing it; its parent clips it where the tray begins. Left and Windows
// default leave the taskbar as it is, and the Start button placement has no equivalent
// here, Windows 10's Start button being a fixed window.
//
// Which window is moved matters. Every window the taskbar lays out itself puts itself
// straight back, so the one to move is a level below that: the task band inside the
// rebar on the primary taskbar, and the task list inside the WorkerW on the others. The
// move is applied in that window's WM_WINDOWPOSCHANGING, after its original window
// procedure has run, because that procedure overwrites a position set before it.
//
// The buttons' extent is measured through MSAA, with UI Automation as a fallback, on a
// helper thread, since neither can be asked about a window from that window's own thread.
// ---------------------------------------------------------------------------

bool g_win10;
constexpr UINT_PTR kWin10MeasureTimer = 0x7B51;
constexpr UINT kWin10MeasureMs = 250;
constexpr UINT_PTR kWin10RescanTimerA = 0x7B61;
constexpr UINT_PTR kWin10RescanTimerB = 0x7B62;

// Keyed by the container window, which is the one subclassed.
struct Win10List {
    HWND taskbar = nullptr;
    HWND parent = nullptr;  // The container's parent, whose client coordinates it uses.
    HWND list = nullptr;
    int mode = kWindowsDefault;
    int content = 0;  // Container's left edge to the last button's right edge.
    int pad = 0;      // Container's left edge to the first button's left edge.
    // Where the taskbar itself puts the container's left edge, in its parent's client
    // coordinates. The right edge is read from the siblings instead, see Win10NaturalRight.
    bool haveNatural = false;
    int naturalX = 0;
    // Set while this mod is the one calling SetWindowPos on the container.
    bool applying = false;
};
std::unordered_map<HWND, Win10List> g_win10Lists;
std::unordered_set<HWND> g_win10Watchers;

bool RunningOnWindows10() {
    using RtlGetVersionProc = LONG (WINAPI*)(OSVERSIONINFOW*);
    HMODULE ntdll = GetModuleHandleW(L"ntdll.dll");
    auto proc = ntdll ? reinterpret_cast<RtlGetVersionProc>(
                            reinterpret_cast<void*>(GetProcAddress(ntdll, "RtlGetVersion")))
                      : nullptr;
    OSVERSIONINFOW info{};
    info.dwOSVersionInfoSize = sizeof(info);
    return proc && proc(&info) == 0 && info.dwMajorVersion == 10 && info.dwBuildNumber < 22000;
}

// How far right the container moves from its natural place. Center centers the
// buttons on the whole taskbar, as far as the container's width allows.
int Win10Offset(int mode, int parentWidth, int content, int pad, int parentLeft,
                int taskbarLeft, int taskbarRight) {
    if (content <= 0 || content >= parentWidth) return 0;
    const int room = parentWidth - content;
    int offset = 0;
    if (mode == kRight) {
        offset = room;
    } else if (mode == kCenter) {
        const int taskbarCenter = (taskbarLeft + taskbarRight) / 2;
        offset = taskbarCenter - (content + pad) / 2 - parentLeft;
    }
    return std::clamp(offset, 0, room);
}

HWND FindTaskList(HWND taskbar) {
    struct Search { HWND found = nullptr; } search;
    EnumChildWindows(taskbar, [](HWND hwnd, LPARAM data) -> BOOL {
        wchar_t name[32]{};
        if (GetClassNameW(hwnd, name, ARRAYSIZE(name)) && wcscmp(name, L"MSTaskListWClass") == 0) {
            reinterpret_cast<Search*>(data)->found = hwnd;
            return FALSE;
        }
        return TRUE;
    }, reinterpret_cast<LPARAM>(&search));
    return search.found;
}

// The window the icons are moved by. A window the taskbar itself lays out keeps putting
// itself back, so the one to move is a level below that: on the primary taskbar the task
// band inside the rebar, and on the others the task list inside the WorkerW.
HWND FindContainer(HWND taskbar, HWND list) {
    HWND parent = list ? GetParent(list) : nullptr;
    if (!parent || parent == taskbar) return nullptr;
    return GetParent(parent) == taskbar ? list : parent;
}

// The extent of the task list's buttons, from the list's left edge, read through MSAA,
// which the taskbar itself implements. Neither MSAA nor UI Automation can be used on a
// window from its own thread, so this runs on the helper thread.
bool MeasureTaskListMsaa(HWND list, int* content, int* pad) {
    RECT listRect{};
    if (!GetWindowRect(list, &listRect)) return false;
    IAccessible* acc = nullptr;
    if (FAILED(AccessibleObjectFromWindow(list, OBJID_CLIENT, IID_IAccessible,
                                          reinterpret_cast<void**>(&acc))) ||
        !acc)
        return false;
    long count = 0;
    LONG minLeft = LONG_MAX, maxRight = LONG_MIN;
    if (SUCCEEDED(acc->get_accChildCount(&count))) {
        // The buttons are simple elements of the list, numbered from one.
        for (long i = 1; i <= count; ++i) {
            VARIANT child{};
            child.vt = VT_I4;
            child.lVal = i;
            long left = 0, top = 0, width = 0, height = 0;
            if (SUCCEEDED(acc->accLocation(&left, &top, &width, &height, child)) && width > 0 &&
                height > 0) {
                minLeft = std::min<LONG>(minLeft, left);
                maxRight = std::max<LONG>(maxRight, left + width);
            }
        }
    }
    acc->Release();
    if (minLeft == LONG_MAX || maxRight <= minLeft) return false;
    *pad = std::max<int>(0, minLeft - listRect.left);
    *content = std::max<int>(0, maxRight - listRect.left);
    return true;
}

// The same extent through UI Automation, kept as a fallback for a taskbar whose MSAA
// server answers with nothing. MSAA comes first because it is the taskbar's own
// accessibility server and reports every button: measured against a Windows 10 task
// list, UI Automation gave an extent 49 pixels short of where the buttons really end,
// and out of this process it returned no children at all.
bool MeasureTaskListUia(IUIAutomation* automation, HWND list, int* content, int* pad) {
    RECT listRect{};
    if (!GetWindowRect(list, &listRect)) return false;
    IUIAutomationElement* root = nullptr;
    if (FAILED(automation->ElementFromHandle(list, &root)) || !root) return false;
    IUIAutomationCondition* all = nullptr;
    IUIAutomationElementArray* buttons = nullptr;
    int count = 0;
    LONG minLeft = LONG_MAX, maxRight = LONG_MIN;
    if (SUCCEEDED(automation->CreateTrueCondition(&all)) && all &&
        SUCCEEDED(root->FindAll(TreeScope_Descendants, all, &buttons)) && buttons &&
        SUCCEEDED(buttons->get_Length(&count))) {
        for (int i = 0; i < count; ++i) {
            IUIAutomationElement* button = nullptr;
            RECT bounds{};
            if (SUCCEEDED(buttons->GetElement(i, &button)) && button) {
                if (SUCCEEDED(button->get_CurrentBoundingRectangle(&bounds)) &&
                    bounds.right > bounds.left && bounds.bottom > bounds.top) {
                    minLeft = std::min(minLeft, bounds.left);
                    maxRight = std::max(maxRight, bounds.right);
                }
                button->Release();
            }
        }
    }
    if (buttons) buttons->Release();
    if (all) all->Release();
    root->Release();
    if (minLeft == LONG_MAX || maxRight <= minLeft) return false;
    *pad = std::max<int>(0, minLeft - listRect.left);
    *content = std::max<int>(0, maxRight - listRect.left);
    return true;
}

// MSAA first, UI Automation only where it says nothing, so a taskbar is measured
// whichever of the two this machine answers on.
bool MeasureTaskList(IUIAutomation* automation, HWND list, int* content, int* pad) {
    if (MeasureTaskListMsaa(list, content, pad)) return true;
    return automation && MeasureTaskListUia(automation, list, content, pad);
}

// The container's current position in its parent's client coordinates, which is what a
// WINDOWPOS for it holds.
bool ContainerRect(HWND container, HWND parent, RECT* rect) {
    if (!GetWindowRect(container, rect)) return false;
    MapWindowPoints(nullptr, parent, reinterpret_cast<POINT*>(rect), 2);
    return true;
}

bool Win10Wanted(HWND container, const Win10List& entry, int* x, int* width);
int Win10NaturalRight(HWND container, HWND parent, int naturalX);

// Puts the container where this mod wants it, which is also what the subclass keeps
// it at when the taskbar lays it out itself.
void Win10Relayout(HWND container) {
    Win10List entry;
    {
        std::lock_guard lock(g_mutex);
        auto found = g_win10Lists.find(container);
        if (found == g_win10Lists.end() || !found->second.haveNatural) return;
        entry = found->second;
    }
    RECT current{};
    if (!ContainerRect(container, entry.parent, &current)) return;
    {
        std::lock_guard lock(g_mutex);
        auto found = g_win10Lists.find(container);
        if (found != g_win10Lists.end()) found->second.applying = true;
    }
    // Asks for the natural geometry, which the container's own window proc agrees with
    // and so leaves alone; the subclass turns it into the offset position afterwards.
    const int naturalWidth =
        Win10NaturalRight(container, entry.parent, entry.naturalX) - entry.naturalX;
    if (naturalWidth > 0)
        SetWindowPos(container, nullptr, entry.naturalX, current.top, naturalWidth,
                     current.bottom - current.top, SWP_NOZORDER | SWP_NOACTIVATE);
    {
        std::lock_guard lock(g_mutex);
        auto found = g_win10Lists.find(container);
        if (found != g_win10Lists.end()) found->second.applying = false;
    }
}

// Where the container's room ends: the nearest sibling to its right, which is the tray
// on a secondary taskbar, or the end of its parent, which is where the rebar already
// stops on the primary one. Read from the windows themselves rather than remembered, so
// a tray that changes width is followed and nothing this mod does can feed back into it.
int Win10NaturalRight(HWND container, HWND parent, int naturalX) {
    RECT client{};
    if (!GetClientRect(parent, &client)) return 0;
    struct Scan { HWND container; HWND parent; int from; int right; } scan{container, parent,
                                                                           naturalX, client.right};
    EnumChildWindows(parent, [](HWND hwnd, LPARAM data) -> BOOL {
        auto* state = reinterpret_cast<Scan*>(data);
        if (hwnd == state->container || GetParent(hwnd) != state->parent ||
            !IsWindowVisible(hwnd))
            return TRUE;
        RECT rect{};
        if (!GetWindowRect(hwnd, &rect)) return TRUE;
        MapWindowPoints(nullptr, state->parent, reinterpret_cast<POINT*>(&rect), 2);
        // Only a sibling that starts past this container's own left edge is to its right.
        if (rect.left > state->from && rect.left < state->right) state->right = rect.left;
        return TRUE;
    }, reinterpret_cast<LPARAM>(&scan));
    return scan.right;
}

// Where the container belongs: its natural place, shifted right by the offset. False
// when this taskbar is left as Windows lays it out.
bool Win10Wanted(HWND container, const Win10List& entry, int* x, int* width) {
    if (!entry.haveNatural || (entry.mode != kCenter && entry.mode != kRight)) return false;
    RECT taskbar{};
    if (!GetWindowRect(entry.taskbar, &taskbar)) return false;
    // Vertical taskbars are left alone.
    if (taskbar.bottom - taskbar.top > taskbar.right - taskbar.left) return false;
    const int naturalWidth =
        Win10NaturalRight(container, entry.parent, entry.naturalX) - entry.naturalX;
    if (naturalWidth <= 0) return false;
    POINT origin{0, 0};
    ClientToScreen(entry.parent, &origin);
    const int offset = Win10Offset(entry.mode, naturalWidth, entry.content, entry.pad,
                                   origin.x + entry.naturalX, taskbar.left, taskbar.right);
    // The container is moved but never narrowed. Narrowing it makes Windows squeeze the
    // buttons to fit, and since their extent is measured where they are, the squeezed
    // width would be taken for their real one and they would never get their size back.
    // What hangs over the right edge is clipped by the parent, which ends exactly where
    // the tray begins, so the icons still stop at the tray.
    *x = entry.naturalX + offset;
    *width = naturalWidth;
    return true;
}

// Puts the offset into the position the container has settled on, which is the
// natural one the taskbar lays out.
void Win10AdjustPosition(HWND container, WINDOWPOS* position) {
    Win10List entry;
    {
        std::lock_guard lock(g_mutex);
        auto found = g_win10Lists.find(container);
        if (found == g_win10Lists.end()) return;
        entry = found->second;
    }
    int x = 0, width = 0;
    const bool wanted = Win10Wanted(container, entry, &x, &width);
    if (!wanted) return;
    RECT current{};
    if (!ContainerRect(container, entry.parent, &current)) return;
    if (position->flags & SWP_NOMOVE) position->y = current.top;
    if (position->flags & SWP_NOSIZE) position->cy = current.bottom - current.top;
    position->flags &= ~(SWP_NOMOVE | SWP_NOSIZE);
    position->x = x;
    position->cx = width;
}

// True when the container no longer sits where this mod wants it, for instance because
// the taskbar laid it out again through a path that never reached the subclass.
bool Win10Drifted(HWND container) {
    Win10List entry;
    {
        std::lock_guard lock(g_mutex);
        auto found = g_win10Lists.find(container);
        if (found == g_win10Lists.end()) return false;
        entry = found->second;
    }
    int x = 0, width = 0;
    RECT current{};
    if (!Win10Wanted(container, entry, &x, &width) ||
        !ContainerRect(container, entry.parent, &current))
        return false;
    return current.left != x || current.right - current.left != width;
}

// MSAA and UI Automation can't be used on a window from its own thread, so the
// measuring runs on a helper thread and the result is posted back to the container.
constexpr WPARAM kMeasured = 2;
HANDLE g_measureThread;
HANDLE g_measureEvent;
std::unordered_set<HWND> g_measureQueue;  // Containers. Guarded by g_mutex.

void Win10Refresh();
// Explorer loads the mod before it creates the taskbars, so the first search for them
// is retried for a while. Counted down on the helper thread, a second apart.
constexpr int kWin10RefreshAttempts = 60;
std::atomic<int> g_win10RefreshLeft = 0;

DWORD WINAPI MeasureThreadProc(void*) {
    const bool comReady = SUCCEEDED(CoInitializeEx(nullptr, COINIT_MULTITHREADED));
    IUIAutomation* automation = nullptr;
    if (comReady)
        CoCreateInstance(__uuidof(CUIAutomation), nullptr, CLSCTX_INPROC_SERVER,
                         __uuidof(IUIAutomation), reinterpret_cast<void**>(&automation));
    while (!g_unloading) {
        const DWORD timeout = g_win10RefreshLeft > 0 ? 1000 : INFINITE;
        const DWORD wait = WaitForSingleObject(g_measureEvent, timeout);
        if (g_unloading) break;
        if (wait == WAIT_TIMEOUT) {
            if (g_win10RefreshLeft > 0) {
                --g_win10RefreshLeft;
                Win10Refresh();
                std::lock_guard lock(g_mutex);
                if (!g_win10Lists.empty()) g_win10RefreshLeft = 0;
            }
            continue;
        }
        if (wait != WAIT_OBJECT_0) break;
        std::vector<std::pair<HWND, HWND>> requests;  // Container, list.
        {
            std::lock_guard lock(g_mutex);
            for (HWND container : g_measureQueue) {
                auto found = g_win10Lists.find(container);
                if (found != g_win10Lists.end()) requests.push_back({container, found->second.list});
            }
            g_measureQueue.clear();
        }
        for (const auto& [container, list] : requests) {
            int content = 0, pad = 0;
            if (g_unloading || !IsWindow(list) ||
                !MeasureTaskList(automation, list, &content, &pad))
                continue;
            // From the list's left edge to from the container's.
            RECT listRect{}, containerRect{};
            if (!GetWindowRect(list, &listRect) || !GetWindowRect(container, &containerRect)) continue;
            const int lead = std::max<int>(0, listRect.left - containerRect.left);
            PostMessageW(container, g_applyMessage, kMeasured,
                         static_cast<LPARAM>(content + lead) |
                             (static_cast<LPARAM>(pad + lead) << 32));
        }
    }
    if (automation) automation->Release();
    if (comReady) CoUninitialize();
    return 0;
}

void RequestMeasure(HWND container) {
    if (!g_measureEvent) return;
    {
        std::lock_guard lock(g_mutex);
        g_measureQueue.insert(container);
    }
    SetEvent(g_measureEvent);
}

void Win10Apply(HWND container) {
    HWND taskbar;
    {
        std::lock_guard lock(g_mutex);
        auto found = g_win10Lists.find(container);
        if (found == g_win10Lists.end()) return;
        taskbar = found->second.taskbar;
    }
    const int mode = PlacementForWindow(taskbar).icons;
    const bool shifted = mode == kCenter || mode == kRight;
    {
        std::lock_guard lock(g_mutex);
        auto found = g_win10Lists.find(container);
        if (found == g_win10Lists.end()) return;
        found->second.mode = mode;
        if (!shifted) found->second.content = 0;
    }
    // Buttons come and go without a window message, so while an offset is wanted the
    // extent is checked on a short timer.
    if (shifted) {
        SetTimer(container, kWin10MeasureTimer, kWin10MeasureMs, nullptr);
        RequestMeasure(container);
    } else {
        KillTimer(container, kWin10MeasureTimer);
    }
    Win10Relayout(container);
}

// A measurement from the helper thread: lay out again if the extent changed.
void Win10Measured(HWND container, LPARAM packed) {
    const int content = static_cast<int>(packed & 0xFFFFFFFF);
    const int pad = static_cast<int>(packed >> 32);
    bool changed;
    {
        std::lock_guard lock(g_mutex);
        auto found = g_win10Lists.find(container);
        if (found == g_win10Lists.end()) return;
        auto& entry = found->second;
        if (entry.mode != kCenter && entry.mode != kRight) return;
        changed = entry.content != content || entry.pad != pad;
        entry.content = content;
        entry.pad = pad;
    }
    // Also when nothing changed: the taskbar may have put the container back itself.
    if (changed || Win10Drifted(container)) Win10Relayout(container);
}

LRESULT CALLBACK Win10ListProc(HWND hwnd, UINT message, WPARAM wParam, LPARAM lParam,
                               DWORD_PTR) {
    if (message == WM_NCDESTROY) {
        KillTimer(hwnd, kWin10MeasureTimer);
        std::lock_guard lock(g_mutex);
        g_win10Lists.erase(hwnd);
    } else if (message == WM_WINDOWPOSCHANGING) {
        // The container's own window proc rewrites the position, so the offset is
        // applied to whatever it settles on, not to what the caller asked for.
        auto* position = reinterpret_cast<WINDOWPOS*>(lParam);
        // Only a request that states both a position and a size is a layout of its own;
        // the rest keep what the container has, which is this mod's own offset.
        LRESULT result = DefSubclassProc(hwnd, message, wParam, lParam);
        if (!g_unloading) Win10AdjustPosition(hwnd, position);
        return result;
    } else if (g_applyMessage && message == g_applyMessage) {
        if (wParam == kTeardown) {
            KillTimer(hwnd, kWin10MeasureTimer);
            Win10Relayout(hwnd);
        } else if (wParam == kMeasured) {
            if (!g_unloading) Win10Measured(hwnd, lParam);
        } else if (!g_unloading) {
            Win10Apply(hwnd);
        }
        return 0;
    } else if (message == WM_TIMER && wParam == kWin10MeasureTimer) {
        if (!g_unloading) RequestMeasure(hwnd);
        return 0;
    }
    return DefSubclassProc(hwnd, message, wParam, lParam);
}

// Watches the primary taskbar for display changes, which add and remove the other
// taskbars and move the existing ones between monitors.
LRESULT CALLBACK Win10WatchProc(HWND hwnd, UINT message, WPARAM wParam, LPARAM lParam,
                                DWORD_PTR) {
    if (message == WM_NCDESTROY) {
        KillTimer(hwnd, kWin10RescanTimerA);
        KillTimer(hwnd, kWin10RescanTimerB);
        std::lock_guard lock(g_mutex);
        g_win10Watchers.erase(hwnd);
    } else if (message == WM_DISPLAYCHANGE || message == WM_DPICHANGED ||
               (message == WM_SETTINGCHANGE && wParam == SPI_SETWORKAREA)) {
        if (!g_unloading) {
            SetTimer(hwnd, kWin10RescanTimerA, 1000, nullptr);
            SetTimer(hwnd, kWin10RescanTimerB, 4000, nullptr);
        }
    } else if (message == WM_TIMER &&
               (wParam == kWin10RescanTimerA || wParam == kWin10RescanTimerB)) {
        KillTimer(hwnd, wParam);
        if (!g_unloading) Win10Refresh();
        return 0;
    } else if (g_applyMessage && message == g_applyMessage && wParam == kTeardown) {
        KillTimer(hwnd, kWin10RescanTimerA);
        KillTimer(hwnd, kWin10RescanTimerB);
        return 0;
    }
    return DefSubclassProc(hwnd, message, wParam, lParam);
}

// Makes sure every taskbar's container is subclassed, and has it read its placement again.
void Win10Refresh() {
    for (HWND taskbar : TaskbarWindows()) {
        wchar_t name[32]{};
        GetClassNameW(taskbar, name, ARRAYSIZE(name));
        if (wcscmp(name, L"Shell_TrayWnd") == 0) {
            bool watch;
            {
                std::lock_guard lock(g_mutex);
                watch = g_win10Watchers.insert(taskbar).second;
            }
            if (watch && !WindhawkUtils::SetWindowSubclassFromAnyThread(taskbar, Win10WatchProc, 0)) {
                std::lock_guard lock(g_mutex);
                g_win10Watchers.erase(taskbar);
            }
        }
        HWND list = FindTaskList(taskbar);
        HWND container = list ? FindContainer(taskbar, list) : nullptr;
        if (!container) continue;
        bool subclass;
        {
            std::lock_guard lock(g_mutex);
            subclass = !g_win10Lists.contains(container);
            auto& entry = g_win10Lists[container];
            entry.taskbar = taskbar;
            entry.parent = GetParent(container);
            entry.list = list;
            RECT rect{};
            if (subclass && entry.parent && ContainerRect(container, entry.parent, &rect)) {
                entry.naturalX = rect.left;
                entry.haveNatural = true;
            }
        }
        if (subclass && !WindhawkUtils::SetWindowSubclassFromAnyThread(container, Win10ListProc, 0)) {
            Wh_Log(L"Subclassing task list container %p failed", container);
            std::lock_guard lock(g_mutex);
            g_win10Lists.erase(container);
            continue;
        }
        PostMessageW(container, g_applyMessage, 0, 0);
    }
}

void Win10Uninit() {
    g_unloading = true;
    // The helper thread runs this module's code and can subclass windows, so it has to
    // be gone before the windows are collected.
    if (g_measureThread) {
        SetEvent(g_measureEvent);
        WaitForSingleObject(g_measureThread, INFINITE);
        CloseHandle(g_measureThread);
        g_measureThread = nullptr;
    }
    std::vector<HWND> containers, watchers;
    {
        std::lock_guard lock(g_mutex);
        watchers.assign(g_win10Watchers.begin(), g_win10Watchers.end());
    }
    // Also waits out a rescan running on the taskbar's thread, the only other place
    // that subclasses windows.
    for (HWND watcher : watchers) SendMessageW(watcher, g_applyMessage, kTeardown, 0);
    {
        std::lock_guard lock(g_mutex);
        for (const auto& entry : g_win10Lists) containers.push_back(entry.first);
    }
    // Plain blocking sends: each window restores its own layout on its own thread
    // before the subclass and this module go away. The entries stay until then, as the
    // restore needs where the taskbar naturally puts each container.
    for (HWND container : containers) SendMessageW(container, g_applyMessage, kTeardown, 0);
    for (HWND container : containers)
        WindhawkUtils::RemoveWindowSubclassFromAnyThread(container, Win10ListProc);
    for (HWND watcher : watchers)
        WindhawkUtils::RemoveWindowSubclassFromAnyThread(watcher, Win10WatchProc);
    {
        std::lock_guard lock(g_mutex);
        g_win10Lists.clear();
        g_win10Watchers.clear();
    }
    if (g_measureEvent) CloseHandle(g_measureEvent);
    g_measureEvent = nullptr;
}

BOOL Wh_ModInit() {
    LoadSettings();
    if (RunningOnWindows10()) {
        g_win10 = true;
        g_applyMessage = RegisterWindowMessageW(L"Windhawk_TaskbarPerMonitorAlignment_Apply");
        Wh_Log(L"Windows 10: icons Left/Center/Right per monitor; Start button placement is not available.");
        g_measureEvent = CreateEventW(nullptr, FALSE, FALSE, nullptr);
        if (g_measureEvent) g_measureThread = CreateThread(nullptr, 0, MeasureThreadProc, nullptr, 0, nullptr);
        return g_applyMessage != 0 && g_measureThread != nullptr;
    }
    HMODULE module = LoadLibraryExW(L"taskbar.dll", nullptr, LOAD_LIBRARY_SEARCH_SYSTEM32);
    if (!module) return FALSE;
    // Symbols verified in Microsoft's public Taskbar PDB, given in the undecorated form
    // Windhawk resolves and caches online.
    // Hook the implementation getter, whose this pointer matches the ctor/dtor;
    // the COM ABI getter uses a different interface pointer and cannot be keyed
    // by the implementation pointer without an adjustment. Both COM entries are
    // optional: without them the direct getter still drives the layout.
    WindhawkUtils::SYMBOL_HOOK taskbarDllHooks[] = {
        {{LR"(const winrt::impl::produce<struct winrt::WindowsUdk::UI::Shell::implementation::TaskbarSettings,struct winrt::WindowsUdk::UI::Shell::ITaskbarSettings>::`vftable')"}, &g_settingsInterfaceVtable, nullptr, true},
        {{LR"(public: virtual int __cdecl winrt::impl::produce<struct winrt::WindowsUdk::UI::Shell::implementation::TaskbarSettings,struct winrt::WindowsUdk::UI::Shell::ITaskbarSettings>::get_Alignment(int *))"}, &g_abiAlignment, AbiAlignmentHook, true},
        {{LR"(public: __cdecl winrt::WindowsUdk::UI::Shell::implementation::TaskbarSettings::TaskbarSettings(struct ITrayComponentHost *,struct ITaskListWndSite *))"}, &g_ctor, SettingsCtorHook},
        {{LR"(public: virtual __cdecl winrt::WindowsUdk::UI::Shell::implementation::TaskbarSettings::~TaskbarSettings(void))"}, &g_dtor, SettingsDtorHook},
        {{LR"(public: enum winrt::WindowsUdk::UI::Shell::TaskbarAlignment __cdecl winrt::WindowsUdk::UI::Shell::implementation::TaskbarSettings::Alignment(void))"}, &g_alignment, AlignmentHook},
        // Right alignment only. Each is optional: without them Left and Center
        // still work and a Right selection falls back to Windows' Left.
        {{LR"(public: virtual class std::shared_ptr<class TaskbarHost> __cdecl CTaskBand::GetTaskbarHost(void)const )"}, &g_taskbarHostGetters[0], nullptr, true},
        {{LR"(public: virtual class std::shared_ptr<class TaskbarHost> __cdecl CSecondaryTaskBand::GetTaskbarHost(void)const )"}, &g_taskbarHostGetters[1], nullptr, true},
        {{LR"(public: virtual class std::shared_ptr<class TaskbarHost> __cdecl CSecondaryTray::GetTaskbarHost(void)const )"}, &g_taskbarHostGetters[2], nullptr, true},
        {{LR"(public: virtual class std::shared_ptr<class TaskbarHost> __cdecl TrayUI::GetTaskbarHost(void)const )"}, &g_taskbarHostGetters[3], nullptr, true},
        {{LR"(const CTaskBand::`vftable'{for `ITaskListWndSite'})"}, &g_taskBandSiteVtable, nullptr, true},
        {{LR"(const CSecondaryTaskBand::`vftable'{for `ITaskListWndSite'})"}, &g_secondaryTaskBandSiteVtable, nullptr, true},
        {{LR"(public: int __cdecl TaskbarHost::FrameHeight(void)const )"}, &g_frameHeight, nullptr, true},
        {{LR"(public: void __cdecl std::_Ref_count_base::_Decref(void))"}, &g_decref, nullptr, true},
    };
    bool ok = WindhawkUtils::HookSymbols(module, taskbarDllHooks, ARRAYSIZE(taskbarDllHooks));
    // Keep taskbar.dll loaded for the hook lifetime, even during early injection.
    if (!ok) {
        FreeLibrary(module);
        Wh_Log(L"Unsupported taskbar.dll: required symbols could not be resolved.");
        return FALSE;
    }
    if (!g_settingsInterfaceVtable || !g_abiAlignment)
        Wh_Log(L"COM alignment getter unavailable on this build; using the direct getter only.");
    g_applyMessage = RegisterWindowMessageW(L"Windhawk_TaskbarPerMonitorAlignment_Apply");
    bool anyHostGetter = false;
    for (void* getter : g_taskbarHostGetters) anyHostGetter = anyHostGetter || getter;
    g_rightSupported = g_applyMessage && anyHostGetter && g_decref && TaskbarElementOffset() &&
                       (g_taskBandSiteVtable || g_secondaryTaskBandSiteVtable);
    if (!g_rightSupported)
        Wh_Log(L"Right alignment unavailable on this build; Right behaves as Left.");
    if (!g_taskBandSiteVtable && !g_secondaryTaskBandSiteVtable)
        Wh_Log(L"Taskbar band symbols unavailable: taskbars that existed before the mod "
               L"loaded can't be found, so restart Explorer after enabling it.");
    Wh_Log(L"Enabled.");
    return TRUE;
}

void Wh_ModAfterInit() {
    if (g_win10) {
        Win10Refresh();
        // Explorer loads the mod before it creates its taskbars; keep looking for a while.
        {
            std::lock_guard lock(g_mutex);
            if (g_win10Lists.empty()) g_win10RefreshLeft = kWin10RefreshAttempts;
        }
        if (g_win10RefreshLeft > 0) SetEvent(g_measureEvent);
        return;
    }
    // Taskbars that exist already were never seen by the constructor hook. Have
    // them read their alignment again, which adopts their settings objects, and
    // lay out the XAML-based features for them directly.
    RefreshTaskbars();
    RefreshLayouts();
}

void Wh_ModSettingsChanged() {
    LoadSettings();
    if (g_win10) {
        Win10Refresh();
        return;
    }
    RefreshTaskbars();
    RefreshLayouts();
}

void Wh_ModBeforeUninit() {
    if (g_win10) {
        Win10Uninit();
        return;
    }
    g_unloading = true;
    // Put each changed taskbar back and release the XAML state on the taskbar's own
    // thread, before the subclass and this module go away. The sends are plain and
    // blocking on purpose: skipping the restore of a busy taskbar would leave
    // handlers registered that point into this module once it is unloaded. The
    // windows are collected first so no lock is held while waiting on another thread.
    std::vector<HWND> subclassed;
    {
        std::lock_guard lock(g_mutex);
        for (const auto& entry : g_applyRequests) subclassed.push_back(entry.first);
        g_applyRequests.clear();
    }
    for (HWND hwnd : subclassed) SendMessageW(hwnd, g_applyMessage, 0, 0);
    if (!subclassed.empty()) SendMessageW(subclassed.front(), g_applyMessage, kTeardown, 0);
    for (HWND hwnd : subclassed)
        WindhawkUtils::RemoveWindowSubclassFromAnyThread(hwnd, TaskbarSubclassProc);
    {
        std::lock_guard lock(g_mutex);
        g_taskbars.clear();
        g_interfaces.clear();
    }
    RefreshTaskbars(true);
}

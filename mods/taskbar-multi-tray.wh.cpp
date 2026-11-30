// ==WindhawkMod==
// @id              taskbar-multi-tray
// @name            Taskbar multi-tray
// @description     Windows 11 taskbar tray/control-center visibility controls for all or selected monitors
// @version         1.4.0
// @author          EDM115
// @github          https://github.com/EDM115
// @twitter         https://twitter.com/_edm115
// @homepage        https://edm115.dev/
// @donateUrl       https://paypal.me/8EDM115
// @include         explorer.exe
// @include         ShellHost.exe
// @architecture    x86-64
// @compilerOptions -lole32 -loleaut32 -lruntimeobject -lcomctl32
// @license         MIT
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Taskbar multi-tray
Windows 11 Windhawk mod for controlling taskbar tray and control-center visibility across multi-monitor setups.  
The mod hooks Explorer's taskbar XAML host, selected taskbar.dll taskbar/tray entry points, the SystemTray.dll coordinate conversions behind tray icon clicks and drag/drop, ShellHost flyout monitor helpers and a small set of monitor/window-placement APIs. It can apply tray/control-center visibility rules to every taskbar or only to selected monitor numbers and the component filter can target every taskbar or only copied/non-primary taskbars.

## What it controls
**Tray** means the Windows 11 taskbar notification area : promoted tray icons, the hidden-icons entry point, the system icons Windows shows next to them (language/IME, touch keyboard, pen, touchpad, emoji & the microphone/camera/location privacy indicators) and the XAML containers Windows creates for them.  
**Control center** means the Windows 11 control-center button (connection status, volume, battery level, ...) *without* the notification/date-time button which Windows can already hide and display on all monitors (we don't handle that one). Together they form what Windows calls the "Action center" surface. We also don't target (yet) the aero peek button.  
The `components` setting chooses which surfaces the mod keeps visible :
- `all` : tray icons, hidden icons, system icons and control center
- `tray` : tray icons, hidden icons and system icons, the notification/date-time button stays visible because Windows treats it as part of the date/time surface, while the control-center button is hidden
- `controlCenter` : control center and notification/date-time only, promoted tray icons, copied system icons and the hidden-icons entry point are hidden

`componentsScope` controls whether that choice affects every taskbar or only copied/non-primary taskbars. In copied-taskbars-only mode, the primary taskbar keeps the native tray and control center visible.

## Settings
- `monitorMode` : `all` or `selected`
- `selectedMonitors` : comma-separated one-based monitor numbers, used only with `monitorMode=selected`
- `components` : `all`, `tray` or `controlCenter`
- `componentsScope` : `allTaskbars` or `copiedTaskbars`
- `enableTreeDump` : adds bounded XAML child-tree dumps when Windhawk logging is enabled

Monitor numbering follows `EnumDisplayMonitors` order for the current session. The numbers can change after hot-plug, docking, display sleep or reboot.

## Demo screenshots
![enable-everywhere-tray-apps](https://i.imgur.com/C0VTSGB.jpeg)
![enable-everywhere-control-center](https://i.imgur.com/UVH38vQ.jpeg)
![tray-select](https://i.imgur.com/3yDk1vi.jpeg)
![control-select](https://i.imgur.com/s9l2chj.jpeg)

## Compatibility and safety
This mod targets **only** Windows 11 and **only** the newer versions.  
It cannot be applied to the Windows 10 taskbar as-is. Windows 10 exposes the notification area through the older Explorer/Win32 taskbar window hierarchy, with classes such as `Shell_TrayWnd`, `TrayNotifyWnd`, pager/toolbar controls and the classic notification-area icon model. This mod instead targets the Windows 11 taskbar implementation : XAML/WinUI-hosted taskbar surfaces and Windows 11-specific elements such as `SystemTrayFrame`, `NotifyIconStack`, `NotificationAreaIcons`, `ControlCenterButton` and ShellHost-hosted flyouts. Those objects, bindings and flyout paths simply do not exist in the same form on Windows 10.  
The old "Windows 10 taskbar on Windows 11" approach worked differently : tools such as [ExplorerPatcher](https://github.com/valinet/ExplorerPatcher/wiki/ExplorerPatcher%27s-taskbar-implementation) could rely on Microsoft still shipping enough of the legacy Windows 10 taskbar code inside earlier Windows 11 builds, then switch Explorer back to that legacy path. For reference, Windows 11 version 22H2 is OS build `22621`, which users can check with `winver`. Starting with the newer Windows 11 24H2 line (OS build `26100`), that stock legacy taskbar path is no longer available in the same way, so ExplorerPatcher moved to a custom reimplemented Windows 10-style taskbar based mostly on the code present in Windows 11 22H2. This mod does not reimplement a taskbar, it modifies the native Windows 11 XAML taskbar that is already running.  
Compatibility with other mods that touch the taskbar isn't guaranteed. Feel free to report an issue in case of incompatibility, crash or any other bug. In that case, enable Windhawk logging for the mod and provide the relevant log entries.  
Windhawk controls whether log entries are emitted. The mod logs settings, taskbar selection, XAML element state, binding reuse, proxy/native flyout contexts, monitor redirection, placement translation, hook availability, startup retries and cleanup when that toggle is enabled. `enableTreeDump` only adds bounded XAML child-tree dumps for layout investigation.

### Known issues
*Those are problems that are identified and will be fixed in future updates*
- [ ] Items that other mods inject into the tray strip aren't duplicated

---

## How it works
This section is the technical map of the mod, following the architecture from injection to pixels.

### Process and hook layout
Explorer owns the taskbars. Its required `taskbar.dll` hooks locate each XAML island and handle tray creation. Optional hooks in `SystemTray.dll` (`Taskbar.View.dll` on older builds) map icon and drag coordinates, identify system-icon clicks and supply the anchor to `TryShowAsync`. `InputSwitch.dll` anchors the language picker. Explorer checks for both modules at startup and when loading other DLLs.  
Explorer and `ShellHost.exe` both install the `twinui.pcshell.dll` hooks for `ImmersiveMonitorHelper` and `KeyboardHosting`. Both also intercept monitor queries, display enumeration, input dispatch, `ShowWindow` and window placement. ShellHost alone intercepts `GetMonitorInfoW` for Quick Settings layout.  
The two processes coordinate through a `.shared` PE section (`SharedProxyState`) guarded by a seqlock : writers flip a generation counter odd before touching the data and even after, readers retry until a stable even generation brackets their copy. The hooks are hot (every monitor query and window placement in two processes), so the no-context case is settled by a cheap shared-monitor read before any seqlock snapshot is taken and each active-context hook works from one coherent stack copy instead of a mutable process-local mirror. Settings are immutable snapshots swapped atomically (`GetSettings`/`PublishSettings`), so hooks on any thread read coherent values without locks. Monitor numbers are one-based `EnumDisplayMonitors` positions for the current session, cached behind a short-TTL reader/writer snapshot that display changes invalidate eagerly.

### Reaching the taskbar XAML
Each taskbar window (`Shell_TrayWnd`, `Shell_SecondaryTrayWnd`) hosts a XAML island and no public API maps an HWND to its `XamlRoot`. The mod follows Explorer's own objects instead : the window's `CTaskBand`/`CSecondaryTaskBand` is located by matching the `ITaskListWndSite` vtable pointer across the window-long slots, its `GetTaskbarHost()` returns a `std::shared_ptr<TaskbarHost>` by value, the offset of the hosted XAML element inside `TaskbarHost` is read out of the compiled prologue of `TaskbarHost::FrameHeight` (x64 `add rcx, imm8`/ARM64 `ldr x8, [x0, #imm]` encodings, so no hardcoded struct layout can silently rot) and the temporary `shared_ptr` is released through `std::_Ref_count_base::_Decref`. The resolver looks for `SystemTray.SystemTrayFrame` at the root, as a direct child or in a `TaskbarFrameRepeater` content slot, then searches the visual tree to a bounded depth. Its `SystemTrayFrameGrid` contains the tray surfaces. Its children are, in template order, `NotifyIconStack` (chevron), `NotificationAreaIcons`, `MainStack` and `NonActivatableStack` (system icons and input indicators), `SecondaryClockStack`, `ControlCenterButton`, `NotificationCenterButton` and `ShowDesktopStack`, in a `Grid` with one `Auto` column each on the classic template and a horizontal `StackPanel` on the newer one.

### The apply pass
`ApplyStyle` runs per taskbar, always on the taskbar thread : at startup from the `TrayUI::StartTaskbar` hook, on demand through `RunFromWindowThread` (a `WH_CALLWNDPROC` hook plus synchronous `SendMessage`, so the caller waits until the callback has finished), for hot-plugged taskbars from `CSecondaryTray::InitModelAndHost` and through a bounded retry schedule on a mod-unique timer id for Explorer startups or secondary-taskbar creation where the XAML tree appears late. The secondary init hook installs the taskbar subclass immediately, then schedules that full retry pass if the XAML root or `SystemTrayFrameGrid` is not ready yet. The pass collects every tray element in a single child walk (`CollectTrayElements`), forces the configured surfaces (`NotifyIconStack`, `NotificationAreaIcons`, `ControlCenterButton`) visible and hit-testable, shares the system icon stacks, resets non-selected taskbars to the default secondary look, lets every surface keep its natural content width and then measures the live rectangle of every tray surface for click hit-testing and the menu-ownership pre-arm. `NotificationCenterButton` and the frame width stay native : up to 1.2.2 the mod forced them, which produced an empty 78 px button and an empty strip at the right edge on builds whose secondary taskbars draw their clock through `SecondaryClockStack` and the pins older versions left behind are released on the next pass. Every property write is read-compare-write and one batched layout update runs per taskbar only when something actually changed, so a steady-state pass dirties nothing and the measurements happen after that layout so the hit-test always sees this pass's geometry. The whole pass sits inside an exception boundary : XAML structure drift degrades to a logged skip instead of letting an exception escape into Explorer's window procedure. The real-tray owner is processed first so its bindings are cached before any copy consumes them.

### Content : sharing the singleton bindings
Windows keeps exactly one real notification-area model and the mod never duplicates the native icon manager or its `std::shared_ptr` ownership. Instead, the real-tray owner's elements act as a binding source : their `DataContext`/`ItemsSource`/(non-UIElement) `Content` are cached in heap-backed holders and applied to the matching elements of every other taskbar, which then render the singleton content through ordinary XAML data binding. `UIElement` content is never shared, a XAML element cannot live in two trees. The system icon stacks share the stack model, matching template child and inner list source and each copy's stack `Visibility` is bound one-way to the owner's element, so an indicator appearing on the primary appears everywhere without an apply pass. On builds that show the secondary-taskbar clock through `SecondaryClockStack`, that stack sits right before `ControlCenterButton` in the template, so copies swap the two (Grid columns or panel order, only from the exact template order) to read like the primary. In selected-monitor mode, the first configured monitor additionally becomes the preferred owner of the real tray surface : the `TrayUI::_SetStuckMonitor` hook retargets Explorer's own primary-taskbar placement logic there, re-triggered through Explorer's display-change message (`0x5B8`).

### Coordinates : mapping copies to their own island
`SystemTray.dll` converts island coordinates to screen coordinates through one fixed window, the host of the primary taskbar model (or the overflow popup), scaled by the single per-thread display scale, so every copy maps to the same relative spot on the primary monitor. The `DispatchMessageW` hook publishes which taskbar island is dispatching the current input message (XAML raises clicks, drags and hovers synchronously inside that dispatch) and the SystemTray hooks redo the conversions with the right island :
- `GetInvocationPointRelativeToScreen`/`GetIconBoundsRelativeToScreen` : the anchor and icon rectangle sent to a tray icon's app (`NOTIFYICON_VERSION_4` callbacks), so app menus and popups open next to the clicked copy
- `GetScreenRectFromXamlElement` : the answer to `Shell_NotifyIconGetRect`, now the icon (or chevron) on the taskbar under the cursor or last clicked, found by `DataContext` among that island's elements
- `DragDropManager::ScreenRectForElement`/`ElementPointToScreenPoint` : tray icons are dragged through a pointer-based manager (not OLE or XAML drag/drop) whose drop targets are every loaded icon view, copies included. Measuring each one on its own island, with that island's scale, makes drops over a copied tray land there, hidden-to-visible moves included
- `DragDropManager::HitTestChevron` : only the chevron constructed last is registered as the chevron drop target, so any styled taskbar's chevron counts too

### Left clicks on copied surfaces : clicked-monitor contexts
A window subclass on every managed taskbar hit-tests left clicks against the live element rectangles measured above (the exact element wins, then a small DPI-scaled slop). A click on a copied control-center, system-icon or hidden-icons surface arms a short-lived **flyout context** : monitor, flyout kind, tick deadline, chevron anchor point, taskbar rectangle and target DPI, published through the shared seqlock so ShellHost redirects too. While a context is armed :
- `MonitorFrom*` queries resolve to the clicked monitor, gated by target-side filters so only ambiguous geometry, the clicked taskbar itself and known flyout popups (`ControlCenterWindow`, `TopLevelWindowForOverflowXamlIsland`, the control-center windowed popup) are redirected
- `EnumDisplayDevicesW` reports the clicked display as the primary device
- `ImmersiveMonitorHelper` is connected to the clicked monitor's center
- placement calls for the known popups are rewritten : DPI-rescaled between source and target monitors, anchored to the captured chevron point for the overflow flyout, pinned to the armed taskbar's edge with a small gap and clamped into the target work area

Contexts expire lazily through their tick deadline (no timers ever run on Explorer's taskbar windows for this), are shortened right after popup placement so they cannot linger and are dropped by right-click input or left clicks outside the copied surfaces. Every context read validates the armed monitor handle against the live topology first, so a hot-plugged display drops the context instead of redirecting to a dead handle.  
The overflow popup keeps a **sticky placement** : once an anchored open was translated, every later re-position while the popup stays visible replays the same translation. Windows re-runs its placement from the anchor it stored for the primary taskbar whenever the popup content resizes, for example when an icon leaves and the row count changes, which used to teleport the popup back to the primary monitor once the context had expired. Hiding or reopening the popup drops the sticky placement. While Quick Settings is open, its own monitor, DPI and work-area calculations use the clicked display. Its full-height XAML host extends exactly to the opening taskbar edge, including after auto-hide. The language picker receives a native anchor in InputSwitch.dll. Windows chooses the keyboard display when a text field has focus. For a copied-tray launch without edit focus, the keyboard host calculates its size options with the clicked monitor's bounds and DPI. An emoji page inside the keyboard keeps that keyboard's placement, including a hide and re-show of the same view during the switch.  
When an open arrives with **no armed context** at all (pen/touch input bypasses the subclass left-click path or the layout changed between measurement and click), the placement hooks arm a last-chance cursor-derived context : a known flyout popup placed while not yet visible, with the cursor on a managed taskbar whose monitor differs from the requested placement, is treated as a click on that taskbar (cursor point as the overflow anchor) and translated through the same path. The rescue never touches re-placements of an already-visible flyout, so a delayed popup cannot chase the cursor across monitors.

### Right clicks on shared icons : the three-layer fix
The per-glyph network/volume/battery menus were the 1.0.7 crash saga and each of the three layers below is load-bearing. Since 1.3.0 they also cover the copied system icon stacks (`MainStack`, `NonActivatableStack`), whose per-item menus follow the same model :
1. **Menu ownership follows the pointer**. The per-item context-menu state binds to whichever copy of a shared surface attached its `ItemsSource` most recently and a right press over any other island kills Explorer inside the island's input processing, before the taskbar window receives a single message. The mod therefore re-attaches the hovered surface's items source while no button is down (mouse-move/pointer-update seen in the `DispatchMessageW` hook, `WM_SETCURSOR` forwarded to the subclassed taskbar), with the right-press dispatch itself as a last resort. Mid-press input never re-attaches, that would eat the active click.
2. **`ShowAt` is intercepted through regular function hooks**. The menus are flyouts created lazily on first open and cached inside Windows' view-model, reachable through no tree walk and no public API (`Popup.AssociatedFlyout` is WinUI-only, system XAML tops out at `IPopup4`). Throwaway `MenuFlyout`/`Flyout` instances expose the class vtables shared by every instance and their `IFlyoutBase::ShowAt` (slot 14) and `IFlyoutBase5::ShowAt` (slot 12) entries are read to find the concrete implementation functions. Windhawk regular function hooks are installed on those functions, the ABI vtables are never patched. The hook is a pure pass-through unless the placement target sits inside a `ControlCenterButton`, `MainStack` or `NonActivatableStack` subtree.
3. **Per-island proxies beat the XamlRoot lock**. A flyout's `XamlRoot` is settable only before its first show, afterwards it is locked to its first island forever and showing it anchored to another island is the exact crashing call. The mod keeps one proxy `MenuFlyout` per island, created with its `XamlRoot` set before first use. When a locked cached menu is asked to open on a foreign island, its items, which carry the native command handlers, are moved into that island's proxy, the proxy is shown at the original target and the crashy native `ShowAt` is suppressed (`S_OK` without showing). Borrowed items are handed back to their home menu at the start of the next shared-menu interaction and on unload, with a guard against duplicating a menu Windows rebuilt in the meantime.

### Integration with other mods
Send the registered message `Windhawk.TaskbarMultiTray.HitTest.v1` to a managed `Shell_SecondaryTrayWnd`. Pass signed screen coordinates (X in `wParam`, Y in `lParam`). The reply is `0` when unavailable (including the primary taskbar), `1` outside the measured tray, `2` inside the tray or `3` over the volume glyph.

### What stays native
The notification/date-time button and the secondary-taskbar clock are untouched, apart from placing the control center before that clock : Windows gives every taskbar its own items for them and already opens that flyout on the clicked monitor. Tray icon right clicks travel the notify-icon message pipeline to the owning apps, which is island-safe, with the anchor mapped from the clicked island. ShellHost surfaces outside an armed flyout context, including Windows Search, keep their native placement.

### Lifecycle and safety
Unload first stops redirection, then waits synchronously for the taskbar thread to cancel retries, return borrowed proxy items, remove subclasses, restore the properties and bindings changed by the mod, restore child order and native menu ownership and finally release cached XAML references. Properties whose current value or binding differs from the mod's last write are left alone, originally unset properties are cleared instead of pinned to guessed defaults. Ordinary bindings are restored as bindings, internal template expressions that cannot be reapplied through SetValue are restored as their resolved base values, without animation overrides. Explorer's own monitor choice passes through during the final display refresh. Cleanup has no timeout, so a busy or hung taskbar can delay disable/update. If the taskbar thread is unavailable, taskbar windows in this process are enumerated and their subclasses are removed through Windhawk's synchronous per-window helper, available in 1.6.1 and 1.7.3. Heap-backed XAML references are retained instead of released on the wrong thread. No low timer ids are used on Explorer's windows. Startup retries only reapply XAML state, they do not send display-change notifications that can dismiss an app menu. WinRT references are never released during process detach. The SystemTray hooks replace an answer only when they can compute it from a known taskbar island and otherwise use the native computation. The free-function rectangle hook returns RECT by value so the compiler selects the correct x64 or ARM64 ABI.

---

## Attribution
- Author : [`@EDM115`](https://github.com/EDM115) with great help from AI Agents
  - `GPT 5.5 (Extra High)` in Codex for the groundwork
  - `GPT 5.5 (Pro)` in ChatGPT for code review and bug fixes
  - `Fable 5 (Max)` in Zed for fixing hard bugs and refactoring
  - `GPT 6.2 Astra (Extra High)` in Codex for further hard bug fixes
- Contributions from [`@LiteWindchester`](https://gist.github.com/LiteWindchester/9b8d40053dd8f32476ee3f0febe75498) (tray frame resolver), [`@wallbangz`](https://github.com/ramensoftware/windhawk-mods/issues/7452) (Quick Settings placement) and [`@saratna`](https://github.com/saratna/taskbar-multi-tray-ime) (IME presenter sharing)
- Idea : [`@rutaaa`](https://github.com/rutaaa) (no he didn't bully me into doing this 😭)
- License : MIT
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- monitorMode: all
  $name: Monitors
  $options:
  - all: All monitors
  - selected: Selected monitors
- selectedMonitors: "1"
  $name: Selected monitors
  $description: >-
    Comma-separated monitor numbers (ex : 1,3), used only when Monitors is set to Selected monitors
- components: all
  $name: Components
  $options:
  - all: Tray and control center
  - tray: Tray icons and hidden icons
  - controlCenter: Control center only
- componentsScope: allTaskbars
  $name: Components apply to
  $options:
  - allTaskbars: All taskbars
  - copiedTaskbars: Copied taskbars only
- enableTreeDump: false
  $name: Dump XAML tree
  $description: >-
    [DEV] Very noisy, used only when investigating missing XAML elements
*/
// ==/WindhawkModSettings==

#include <windhawk_utils.h>
#include <inspectable.h>

#include <windows.h>
#include <windowsx.h>
#include <commctrl.h>
#include <shellscalingapi.h>

#undef GetCurrentTime

#include <winrt/Windows.UI.Input.h>
#include <winrt/Windows.UI.ViewManagement.Core.h>
#include <winrt/Windows.UI.Xaml.Controls.h>
#include <winrt/Windows.UI.Xaml.Controls.Primitives.h>
#include <winrt/Windows.UI.Xaml.Data.h>
#include <winrt/Windows.UI.Xaml.Input.h>
#include <winrt/Windows.UI.Xaml.Media.h>
#include <winrt/Windows.UI.Xaml.h>
#include <winrt/Windows.Foundation.h>
#include <winrt/Windows.Foundation.Collections.h>
#include <winrt/base.h>

#include <algorithm>
#include <atomic>
#include <cmath>
#include <cstring>
#include <cwctype>
#include <functional>
#include <limits>
#include <set>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

#ifndef WM_POINTERUPDATE
#define WM_POINTERUPDATE 0x0245
#endif
#ifndef WM_POINTERDOWN
#define WM_POINTERDOWN 0x0246
#endif
#ifndef WM_POINTERUP
#define WM_POINTERUP 0x0247
#endif
#ifndef POINTER_MESSAGE_FLAG_FIRSTBUTTON
#define POINTER_MESSAGE_FLAG_FIRSTBUTTON 0x00000010
#endif
#ifndef POINTER_MESSAGE_FLAG_SECONDBUTTON
#define POINTER_MESSAGE_FLAG_SECONDBUTTON 0x00000020
#endif
#ifndef IS_POINTER_FLAG_SET_WPARAM
#define IS_POINTER_FLAG_SET_WPARAM(wParam, flag) ((((DWORD)HIWORD(wParam)) & (flag)) == (flag))
#endif
#ifndef IS_POINTER_SECONDBUTTON_WPARAM
#define IS_POINTER_SECONDBUTTON_WPARAM(wParam) IS_POINTER_FLAG_SET_WPARAM(wParam, POINTER_MESSAGE_FLAG_SECONDBUTTON)
#endif

using namespace winrt::Windows::UI::Xaml;

enum class MonitorMode {
    All,
    Selected,
};

enum class Components {
    All,
    Tray,
    ControlCenter,
};

enum class ComponentsScope {
    AllTaskbars,
    CopiedTaskbars,
};

struct Settings {
    MonitorMode monitorMode = MonitorMode::All;
    std::set<int> selectedMonitors;
    std::vector<int> selectedMonitorOrder;
    Components components = Components::All;
    ComponentsScope componentsScope = ComponentsScope::AllTaskbars;
    bool enableTreeDump = false;
};

Settings g_defaultSettings;
std::atomic<const Settings*> g_settingsSnapshot{&g_defaultSettings};

/// Returns the current immutable settings snapshot. Lock-free : a single atomic read of the published pointer gives hooks on any thread a coherent view. Falls back to defaults before the first publish.
const Settings& GetSettings() {
    const Settings* snapshot = g_settingsSnapshot.load(std::memory_order_acquire);

    return *(snapshot ? snapshot : &g_defaultSettings);
}

/// Atomically publishes a new immutable settings snapshot. The previous snapshot is intentionally leaked : a hook on another thread may still be reading it and settings changes are rare enough that the bytes do not matter.
void PublishSettings(Settings settings) {
    // Keep old snapshots alive. Hooks can be running concurrently on Explorer or taskbar threads, so freeing a replaced std::set/std::vector would reintroduce the race this snapshot pattern is meant to remove.
    Settings* publishedSettings = new Settings(std::move(settings));
    g_settingsSnapshot.store(publishedSettings, std::memory_order_release);
}

enum class TargetProcess {
    Explorer,
    ShellHost,
    Other,
};

TargetProcess g_targetProcess = TargetProcess::Other;

constexpr WPARAM kNativeControlCenter = 3;
constexpr WPARAM kNativeHiddenTray = 4;
constexpr WPARAM kNativeSystemPanel = 5;

constexpr DWORD kNativeFlyoutMonitorContextMs = 5000;
constexpr DWORD kNativeControlCenterMonitorContextMs = 1800;
constexpr DWORD kNativeFlyoutMonitorContextAfterPlacementMs = 650;
constexpr DWORD kDeferredApplyRetryDelaysMs[] = {750, 1500, 3000, 6000, 12000, 24000};
// Live tray layout freshness : clicks re-measure almost always, hover pre-arm (every cursor move) at most a few times per second
constexpr DWORD kTrayLayoutClickMaxAgeMs = 150;
constexpr DWORD kTrayLayoutHoverMaxAgeMs = 400;
// How long a tray icon interaction on one taskbar keeps winning Shell_NotifyIconGetRect answers once the cursor left the taskbars
constexpr DWORD kTrayInteractionPreferenceMs = 10000;
// Apps query an icon rectangle dozens of times within a few hundred milliseconds of a click : one answer serves the burst and an unchanged answer is logged again only after a quiet second
constexpr DWORD kTrayElementRectReuseMs = 100;
constexpr DWORD kTrayElementRectLogRepeatMs = 1000;

asm(".section .shared,\"dws\"\n");
#define SHARED_SECTION __attribute__((section(".shared")))

struct SharedProxyState {
    std::atomic<HMONITOR> proxyFlyoutMonitor;
    int proxyFlyoutMonitorIndex;
    DWORD proxyFlyoutUntilTick;
    std::atomic<LONG> proxyFlyoutGeneration;
    int proxyFlyoutKind;
    LONG_PTR proxyFlyoutTaskbarWnd;
    int proxyFlyoutAnchorValid;
    LONG proxyFlyoutAnchorX;
    LONG proxyFlyoutAnchorY;
    int proxyFlyoutTaskbarRectValid;
    LONG proxyFlyoutTaskbarLeft;
    LONG proxyFlyoutTaskbarTop;
    LONG proxyFlyoutTaskbarRight;
    LONG proxyFlyoutTaskbarBottom;
    UINT proxyFlyoutTargetDpi;
};

SharedProxyState g_sharedProxyState SHARED_SECTION = {};
// Match KeyboardHosting's asynchronous approval to the system-icon request Explorer actually launched
enum class InputPanelKind : UINT32 { Other, Keyboard, Language, Emoji };

UINT64 InputPanelLaunch(LONG generation, InputPanelKind kind) {
    return (static_cast<UINT64>(static_cast<UINT32>(generation)) << 32) | static_cast<UINT32>(kind);
}

std::atomic<UINT64> g_inputPanelLaunch SHARED_SECTION{0};

struct SharedProxyStateSnapshot {
    HMONITOR proxyFlyoutMonitor;
    int proxyFlyoutMonitorIndex;
    DWORD proxyFlyoutUntilTick;
    LONG proxyFlyoutGeneration;
    int proxyFlyoutKind;
    LONG_PTR proxyFlyoutTaskbarWnd;
    int proxyFlyoutAnchorValid;
    LONG proxyFlyoutAnchorX;
    LONG proxyFlyoutAnchorY;
    int proxyFlyoutTaskbarRectValid;
    LONG proxyFlyoutTaskbarLeft;
    LONG proxyFlyoutTaskbarTop;
    LONG proxyFlyoutTaskbarRight;
    LONG proxyFlyoutTaskbarBottom;
    UINT proxyFlyoutTargetDpi;
};

/// Starts a seqlock write of the cross-process shared state : bumps the generation to an odd value so concurrent readers know the data is mid-write
LONG BeginSharedProxyStateWrite() {
    LONG generation = g_sharedProxyState.proxyFlyoutGeneration.fetch_add(1, std::memory_order_acq_rel) + 1;

    if ((generation & 1) == 0) {
        generation = g_sharedProxyState.proxyFlyoutGeneration.fetch_add(1, std::memory_order_acq_rel) + 1;
    }

    std::atomic_thread_fence(std::memory_order_release);

    return generation;
}

/// Completes a seqlock write : bumps the generation back to an even value and returns it (the value a reader must observe unchanged for a consistent snapshot)
LONG EndSharedProxyStateWrite() {
    std::atomic_thread_fence(std::memory_order_release);

    LONG generation = g_sharedProxyState.proxyFlyoutGeneration.fetch_add(1, std::memory_order_acq_rel) + 1;

    if (generation & 1) {
        generation = g_sharedProxyState.proxyFlyoutGeneration.fetch_add(1, std::memory_order_acq_rel) + 1;
    }

    return generation;
}

/// Seqlock read of the cross-process shared state into a local snapshot, retrying when a writer is active (odd generation) or the generation moved mid-copy
/// @return false when no consistent snapshot could be taken
bool ReadSharedProxyState(SharedProxyStateSnapshot* snapshot) {
    if (!snapshot) {
        return false;
    }

    for (int attempt = 0; attempt < 8; attempt++) {
        LONG generationBefore = g_sharedProxyState.proxyFlyoutGeneration.load(std::memory_order_acquire);

        if (generationBefore & 1) {
            YieldProcessor();

            continue;
        }

        std::atomic_thread_fence(std::memory_order_acquire);
        snapshot -> proxyFlyoutMonitor = g_sharedProxyState.proxyFlyoutMonitor.load(std::memory_order_acquire);
        snapshot -> proxyFlyoutMonitorIndex = g_sharedProxyState.proxyFlyoutMonitorIndex;
        snapshot -> proxyFlyoutUntilTick = g_sharedProxyState.proxyFlyoutUntilTick;
        snapshot -> proxyFlyoutKind = g_sharedProxyState.proxyFlyoutKind;
        snapshot -> proxyFlyoutTaskbarWnd = g_sharedProxyState.proxyFlyoutTaskbarWnd;
        snapshot -> proxyFlyoutAnchorValid = g_sharedProxyState.proxyFlyoutAnchorValid;
        snapshot -> proxyFlyoutAnchorX = g_sharedProxyState.proxyFlyoutAnchorX;
        snapshot -> proxyFlyoutAnchorY = g_sharedProxyState.proxyFlyoutAnchorY;
        snapshot -> proxyFlyoutTaskbarRectValid = g_sharedProxyState.proxyFlyoutTaskbarRectValid;
        snapshot -> proxyFlyoutTaskbarLeft = g_sharedProxyState.proxyFlyoutTaskbarLeft;
        snapshot -> proxyFlyoutTaskbarTop = g_sharedProxyState.proxyFlyoutTaskbarTop;
        snapshot -> proxyFlyoutTaskbarRight = g_sharedProxyState.proxyFlyoutTaskbarRight;
        snapshot -> proxyFlyoutTaskbarBottom = g_sharedProxyState.proxyFlyoutTaskbarBottom;
        snapshot -> proxyFlyoutTargetDpi = g_sharedProxyState.proxyFlyoutTargetDpi;
        std::atomic_thread_fence(std::memory_order_acquire);

        LONG generationAfter = g_sharedProxyState.proxyFlyoutGeneration.load(std::memory_order_acquire);

        if (generationBefore == generationAfter && !(generationAfter & 1)) {
            snapshot -> proxyFlyoutGeneration = generationAfter;

            return true;
        }

        YieldProcessor();
    }

    return false;
}

void* CTaskBand_ITaskListWndSite_vftable;
void* CSecondaryTaskBand_ITaskListWndSite_vftable;

using CTaskBand_GetTaskbarHost_t = void*(WINAPI*)(void* pThis, void** result);
CTaskBand_GetTaskbarHost_t CTaskBand_GetTaskbarHost_Original;

using CSecondaryTaskBand_GetTaskbarHost_t = void*(WINAPI*)(void* pThis, void** result);
CSecondaryTaskBand_GetTaskbarHost_t CSecondaryTaskBand_GetTaskbarHost_Original;

void* TaskbarHost_FrameHeight_Original;

using std__Ref_count_base__Decref_t = void(WINAPI*)(void* pThis);
std__Ref_count_base__Decref_t std__Ref_count_base__Decref_Original;

using TrayUI__SetStuckMonitor_t = HRESULT(WINAPI*)(void* pThis, HMONITOR monitor);
TrayUI__SetStuckMonitor_t TrayUI__SetStuckMonitor_Original;

using MonitorFromPoint_t = decltype(&MonitorFromPoint);
MonitorFromPoint_t MonitorFromPoint_Original;

using MonitorFromRect_t = decltype(&MonitorFromRect);
MonitorFromRect_t MonitorFromRect_Original;

using MonitorFromWindow_t = decltype(&MonitorFromWindow);
MonitorFromWindow_t MonitorFromWindow_Original;

using SetWindowPos_t = decltype(&SetWindowPos);
SetWindowPos_t SetWindowPos_Original;

using MoveWindow_t = decltype(&MoveWindow);
MoveWindow_t MoveWindow_Original;

using SetWindowPlacement_t = decltype(&SetWindowPlacement);
SetWindowPlacement_t SetWindowPlacement_Original;

using DeferWindowPos_t = decltype(&DeferWindowPos);
DeferWindowPos_t DeferWindowPos_Original;

using EnumDisplayDevicesW_t = decltype(&EnumDisplayDevicesW);
EnumDisplayDevicesW_t EnumDisplayDevicesW_Original;

using DispatchMessageW_t = decltype(&DispatchMessageW);
DispatchMessageW_t DispatchMessageW_Original;

std::atomic<LONG> g_deferredApplyGeneration{0};
std::atomic<LONG> g_modUnloading{0};
std::atomic<LONG> g_activeFlyoutRedirectionSuppressionDepth{0};
HWND g_deferredApplyTimerWnd = nullptr;
LONG g_deferredApplyTimerGeneration = 0;
size_t g_deferredApplyRetryIndex = 0;

struct ProxyFlyoutContext {
    HMONITOR monitor = nullptr;
    int monitorIndex = 0;
    DWORD untilTick = 0;
    LONG generation = 0;
    int kind = 0;
    HWND taskbarWnd = nullptr;
    bool anchorValid = false;
    POINT anchorPoint = {};
    bool taskbarRectValid = false;
    RECT taskbarRect = {};
    UINT targetDpi = 0;
};

/// Copies a seqlock-protected shared snapshot into a stack context. Hot read paths use this instead of mutating the process-local mirror, so concurrent MonitorFrom*/placement hooks cannot observe half-updated POINT/RECT fields.
bool ProxyFlyoutContextFromSharedSnapshot(const SharedProxyStateSnapshot& snapshot, ProxyFlyoutContext* context) {
    if (!context || !snapshot.proxyFlyoutMonitor || !snapshot.proxyFlyoutUntilTick) {
        return false;
    }

    context -> monitor = snapshot.proxyFlyoutMonitor;
    context -> monitorIndex = snapshot.proxyFlyoutMonitorIndex;
    context -> untilTick = snapshot.proxyFlyoutUntilTick;
    context -> generation = snapshot.proxyFlyoutGeneration;
    context -> kind = snapshot.proxyFlyoutKind;
    context -> taskbarWnd = reinterpret_cast<HWND>(snapshot.proxyFlyoutTaskbarWnd);
    context -> anchorValid = snapshot.proxyFlyoutAnchorValid != 0;
    context -> anchorPoint = {snapshot.proxyFlyoutAnchorX, snapshot.proxyFlyoutAnchorY};
    context -> taskbarRectValid = snapshot.proxyFlyoutTaskbarRectValid != 0;
    context -> taskbarRect = {
        snapshot.proxyFlyoutTaskbarLeft,
        snapshot.proxyFlyoutTaskbarTop,
        snapshot.proxyFlyoutTaskbarRight,
        snapshot.proxyFlyoutTaskbarBottom,
    };
    context -> targetDpi = snapshot.proxyFlyoutTargetDpi;

    return true;
}

struct CachedXamlBinding {
    winrt::Windows::Foundation::IInspectable dataContext = nullptr;
    winrt::Windows::Foundation::IInspectable itemsSource = nullptr;
    winrt::Windows::Foundation::IInspectable content = nullptr;
};

CachedXamlBinding& g_primaryNotificationAreaIconsBinding = *new CachedXamlBinding();
CachedXamlBinding& g_primaryNotifyIconStackBinding = *new CachedXamlBinding();
CachedXamlBinding& g_primaryNotifyIconStackChildBinding = *new CachedXamlBinding();
CachedXamlBinding& g_primaryNotifyIconStackListViewBinding = *new CachedXamlBinding();
CachedXamlBinding& g_primaryControlCenterButtonBinding = *new CachedXamlBinding();
CachedXamlBinding& g_primaryMainStackBinding = *new CachedXamlBinding();
CachedXamlBinding& g_primaryMainStackListViewBinding = *new CachedXamlBinding();
CachedXamlBinding& g_primaryNonActivatableStackBinding = *new CachedXamlBinding();
CachedXamlBinding& g_primaryNonActivatableStackListViewBinding = *new CachedXamlBinding();

/// The real tray owner's system icon stacks. Copies bind their Visibility to these elements, so an indicator appearing or disappearing on the primary (language, microphone in use, ...) follows on every copy without an apply pass.
struct PrimarySystemIconStacks {
    FrameworkElement mainStack{nullptr};
    FrameworkElement nonActivatableStack{nullptr};
};

PrimarySystemIconStacks& g_primarySystemIconStacks = *new PrimarySystemIconStacks();

/// Shared surfaces whose items carry per-item context-menu state : the control-center glyphs, plus the system icon stacks (language/IME, touch keyboard, pen, privacy indicators) copied since 1.3.0. That state follows the island that attached the shared ItemsSource most recently, so only that island can open the native menus safely.
enum class SharedMenuSurface {
    ControlCenter,
    MainStack,
    NonActivatableStack,
    Count,
};

constexpr size_t kSharedMenuSurfaceCount = static_cast<size_t>(SharedMenuSurface::Count);

/// Taskbar window whose copy of each shared menu surface attached its ItemsSource last
HWND g_sharedMenuSurfaceOwners[kSharedMenuSurfaceCount] = {};

HWND& SharedMenuSurfaceOwner(SharedMenuSurface surface) {
    return g_sharedMenuSurfaceOwners[static_cast<size_t>(surface)];
}

/// Log-formatting helper for SharedMenuSurface
PCWSTR SharedMenuSurfaceToString(SharedMenuSurface surface) {
    switch (surface) {
        case SharedMenuSurface::MainStack:
            return L"MainStack";
        case SharedMenuSurface::NonActivatableStack:
            return L"NonActivatableStack";
        case SharedMenuSurface::ControlCenter:
        default:
            return L"ControlCenterButton";
    }
}

/// Drops every ownership record pointing at a taskbar window or all of them when hWnd is null
void ClearSharedMenuSurfaceOwners(HWND hWnd) {
    for (HWND& owner : g_sharedMenuSurfaceOwners) {
        if (!hWnd || owner == hWnd) {
            owner = nullptr;
        }
    }
}

/// Set once the FlyoutBase ShowAt implementation functions have been hooked on the taskbar thread (see EnsureFlyoutShowAtFunctionHooks)
std::atomic<bool> g_flyoutShowAtHooksInstalled{false};

/// A flyout's XamlRoot locks permanently to the island of its first show (confirmed by logs : re-rooted on first show, locked=3 ever after). The cached per-glyph menus can therefore never be shown on another island. Instead, one proxy MenuFlyout is created per island, rooted there before its first show and the cached menu's items are moved into the island's proxy for the duration of the interaction. The items keep their original handlers and they are lazily returned to the cached flyout at the start of the next control-center menu interaction, so no Closed event subscription (and no unload hazard from mod-owned handlers) is needed.
struct ControlCenterProxyFlyoutEntry {
    winrt::Windows::UI::Xaml::Controls::MenuFlyout proxy{nullptr};
    winrt::Windows::UI::Xaml::XamlRoot proxyRoot{nullptr};
    winrt::Windows::UI::Xaml::Controls::MenuFlyout itemsSource{nullptr};
};

struct ControlCenterProxyFlyouts {
    std::vector<ControlCenterProxyFlyoutEntry> entries;
};

ControlCenterProxyFlyouts& g_controlCenterProxyFlyouts = *new ControlCenterProxyFlyouts();

/// Client-space rectangles (physical pixels) of the tray surfaces of one taskbar, measured from the live XAML tree. An empty rectangle means the surface is collapsed or missing. Click hit-testing, the menu-ownership hover pre-arm and the hidden-tray anchor all read these instead of assuming a fixed right-edge layout, which differs between builds (secondary clock stack, notification bell, show desktop button) and themes.
struct TrayLayoutRects {
    RECT frame = {};
    RECT chevron = {};
    RECT promotedIcons = {};
    RECT mainStack = {};
    RECT nonActivatableStack = {};
    RECT secondaryClock = {};
    RECT controlCenter = {};
    RECT notificationCenter = {};
};

struct TaskbarTrayLayout {
    HWND hWnd = nullptr;
    DWORD measuredTick = 0;
    bool valid = false;
    TrayLayoutRects rects;
};

std::vector<TaskbarTrayLayout> g_taskbarTrayLayouts;
SRWLOCK g_taskbarTrayLayoutsLock = SRWLOCK_INIT;

/// The XamlRoot of every taskbar island seen by an apply or layout pass, so SystemTray.dll hooks can map an element back to the taskbar window that hosts it without re-walking Explorer's objects on every call. Only touched on the taskbar thread, heap-backed and cleared there like the binding caches.
struct TaskbarIslandEntry {
    HWND hWnd = nullptr;
    XamlRoot xamlRoot{nullptr};
};

struct TaskbarIslands {
    std::vector<TaskbarIslandEntry> entries;
    /// Islands already confirmed not to belong to a taskbar (the overflow popup, drag visuals), so drag hit-tests over their icons skip the taskbar re-scan
    std::vector<XamlRoot> otherRoots;
};

TaskbarIslands& g_taskbarIslands = *new TaskbarIslands();

/// Taskbar whose island is dispatching the current input message on this thread. XAML raises tray clicks, drags and hover callbacks synchronously inside that dispatch, which lets the SystemTray.dll coordinate hooks know which copy the user is interacting with.
thread_local HWND g_inputDispatchTaskbarWnd = nullptr;

/// Last taskbar whose tray icons converted a click or hover to screen coordinates, used to answer Shell_NotifyIconGetRect for the copy the user interacted with
struct TrayIconInteraction {
    HWND taskbarWnd = nullptr;
    DWORD tick = 0;
};

TrayIconInteraction g_lastTrayIconInteraction;

/// Last Shell_NotifyIconGetRect answer on this thread. The element pointer only identifies the query and is never dereferenced.
struct TrayElementRectAnswer {
    const void* element = nullptr;
    HWND nativeHwnd = nullptr;
    HWND preferredTaskbarWnd = nullptr;
    DWORD tick = 0;
    bool corrected = false;
    RECT rect = {};
};

thread_local TrayElementRectAnswer g_lastTrayElementRectAnswer;

/// Keep the overflow, Quick Settings and its windowed popup independent when more than one window is visible
enum class StickyPopup { Overflow, ControlCenter, WindowedPopup, Count };
struct StickyFlyoutPlacement {
    HWND popupWnd = nullptr;
    ProxyFlyoutContext context;
};

StickyFlyoutPlacement g_stickyPlacements[static_cast<size_t>(StickyPopup::Count)];
SRWLOCK g_stickyPlacementLock = SRWLOCK_INIT;

/// True once Wh_ModBeforeUninit has started. Every hook checks it to fall back to fully native behavior during teardown.
bool IsModUnloading() {
    return g_modUnloading.load(std::memory_order_acquire) != 0;
}

/// True while monitor-query redirection must stay off : during unload and while the mod itself applies/restores taskbar XAML (see ActiveFlyoutRedirectionSuppressor)
bool IsActiveFlyoutRedirectionSuppressed() {
    return IsModUnloading() || g_activeFlyoutRedirectionSuppressionDepth.load(std::memory_order_acquire) > 0;
}

struct ActiveFlyoutRedirectionSuppressor {
    ActiveFlyoutRedirectionSuppressor() {
        g_activeFlyoutRedirectionSuppressionDepth.fetch_add(1, std::memory_order_acq_rel);
    }

    ~ActiveFlyoutRedirectionSuppressor() {
        g_activeFlyoutRedirectionSuppressionDepth.fetch_sub(1, std::memory_order_acq_rel);
    }
};

void RemoveCachedTaskbarTrayLayout(HWND hWnd);
void ClearKeyboardPlacement(void* policy = nullptr, UINT viewId = 0, LONG generation = 0);
bool CaptureKeyboardForEmoji(LONG generation);
bool IsSecondaryTaskbarWindow(HWND hWnd);
bool IsPrimaryTaskbarWindow(HWND hWnd);
bool IsRightClickOrContextMenuMessage(UINT uMsg, WPARAM wParam);
std::wstring GetWindowClassName(HWND hWnd);

using ImmersiveMonitorHelper_ConnectToMonitor_t = bool(WINAPI*)(void* pThis, HWND hWnd, POINT point);
ImmersiveMonitorHelper_ConnectToMonitor_t ImmersiveMonitorHelper_ConnectToMonitor_Original;

using ImmersiveMonitorHelper_AdjustMonitorConnectedIfNeeded_t = HRESULT(WINAPI*)(void* pThis);
ImmersiveMonitorHelper_AdjustMonitorConnectedIfNeeded_t ImmersiveMonitorHelper_AdjustMonitorConnectedIfNeeded_Original;

/// Log-formatting helper for MonitorMode
PCWSTR MonitorModeToString(MonitorMode mode) {
    return mode == MonitorMode::Selected ? L"selected" : L"all";
}

/// Log-formatting helper for Components
PCWSTR ComponentsToString(Components components) {
    switch (components) {
        case Components::Tray:
            return L"tray";
        case Components::ControlCenter:
            return L"controlCenter";
        case Components::All:
        default:
            return L"all";
    }
}

/// Log-formatting helper for ComponentsScope
PCWSTR ComponentsScopeToString(ComponentsScope scope) {
    return scope == ComponentsScope::CopiedTaskbars ? L"copiedTaskbars" : L"allTaskbars";
}

/// Log-formatting helper for XAML Visibility
PCWSTR VisibilityToString(Visibility visibility) {
    switch (visibility) {
        case Visibility::Visible:
            return L"Visible";
        case Visibility::Collapsed:
            return L"Collapsed";
        default:
            return L"Unknown";
    }
}

/// Identifies the injected host process (explorer.exe, ShellHost.exe or other) from the process image name
TargetProcess GetTargetProcess() {
    wchar_t modulePath[MAX_PATH] = {};

    if (!GetModuleFileNameW(nullptr, modulePath, ARRAYSIZE(modulePath))) {
        return TargetProcess::Other;
    }

    PCWSTR fileName = wcsrchr(modulePath, L'\\');
    fileName = fileName ? fileName + 1 : modulePath;

    if (_wcsicmp(fileName, L"explorer.exe") == 0) {
        return TargetProcess::Explorer;
    }

    if (_wcsicmp(fileName, L"ShellHost.exe") == 0) {
        return TargetProcess::ShellHost;
    }

    return TargetProcess::Other;
}

/// Log-formatting helper for TargetProcess
PCWSTR TargetProcessToString(TargetProcess targetProcess) {
    switch (targetProcess) {
        case TargetProcess::Explorer:
            return L"explorer";
        case TargetProcess::ShellHost:
            return L"ShellHost";
        default:
            return L"other";
    }
}

/// True when running inside explorer.exe, the process that owns the taskbar windows and their XAML islands
bool IsExplorerTarget() {
    return g_targetProcess == TargetProcess::Explorer;
}

/// Finds this process's primary taskbar window (Shell_TrayWnd), validating both the class name and the owning process id
HWND FindCurrentProcessTaskbarWnd() {
    HWND taskbarWnd = nullptr;

    EnumWindows(
        [](HWND hWnd, LPARAM lParam) -> BOOL {
            DWORD processId = 0;
            wchar_t className[32] = {};

            if (GetWindowThreadProcessId(hWnd, &processId) &&
                processId == GetCurrentProcessId() &&
                GetClassNameW(hWnd, className, ARRAYSIZE(className)) &&
                _wcsicmp(className, L"Shell_TrayWnd") == 0) {
                *reinterpret_cast<HWND*>(lParam) = hWnd;

                return FALSE;
            }

            return TRUE;
        },
        reinterpret_cast<LPARAM>(&taskbarWnd)
    );

    return taskbarWnd;
}

/// Returns the input without leading/trailing whitespace
std::wstring Trim(std::wstring_view value) {
    size_t start = 0;

    while (start < value.size() && iswspace(value[start])) {
        start++;
    }

    size_t end = value.size();

    while (end > start && iswspace(value[end - 1])) {
        end--;
    }

    return std::wstring(value.substr(start, end - start));
}

/// Parses a comma-separated list of one-based monitor numbers, preserving the configured order and dropping duplicates and invalid tokens
std::vector<int> ParseMonitorListInOrder(std::wstring_view value) {
    std::vector<int> result;
    std::set<int> seen;

    auto flushToken = [&result, &seen](std::wstring_view tokenView) {
        std::wstring token = Trim(tokenView);

        if (token.empty()) {
            return;
        }

        int monitorNumber = _wtoi(token.c_str());

        if (monitorNumber > 0 && seen.insert(monitorNumber).second) {
            result.push_back(monitorNumber);
        }
    };

    size_t tokenStart = 0;

    while (tokenStart <= value.size()) {
        size_t commaPos = value.find(L',', tokenStart);

        if (commaPos == std::wstring_view::npos) {
            flushToken(value.substr(tokenStart));

            break;
        }

        flushToken(value.substr(tokenStart, commaPos - tokenStart));
        tokenStart = commaPos + 1;
    }

    return result;
}

/// Loads every mod setting and publishes them as a fresh immutable snapshot
void LoadSettings() {
    Settings settings;
    std::wstring monitorMode = WindhawkUtils::StringSetting::make(L"monitorMode").get();
    settings.monitorMode = _wcsicmp(monitorMode.c_str(), L"selected") == 0 ? MonitorMode::Selected : MonitorMode::All;

    std::wstring selectedMonitors = WindhawkUtils::StringSetting::make(L"selectedMonitors").get();
    settings.selectedMonitorOrder = ParseMonitorListInOrder(selectedMonitors);
    settings.selectedMonitors = std::set<int>(
        settings.selectedMonitorOrder.begin(),
        settings.selectedMonitorOrder.end()
    );

    std::wstring components = WindhawkUtils::StringSetting::make(L"components").get();

    if (_wcsicmp(components.c_str(), L"tray") == 0) {
        settings.components = Components::Tray;
    } else if (_wcsicmp(components.c_str(), L"controlCenter") == 0) {
        settings.components = Components::ControlCenter;
    } else {
        settings.components = Components::All;
    }

    std::wstring componentsScope = WindhawkUtils::StringSetting::make(L"componentsScope").get();
    settings.componentsScope = _wcsicmp(componentsScope.c_str(), L"copiedTaskbars") == 0 ? ComponentsScope::CopiedTaskbars : ComponentsScope::AllTaskbars;

    settings.enableTreeDump = Wh_GetIntSetting(L"enableTreeDump") != 0;
    PublishSettings(settings);
    Wh_Log(
        L"settings monitorMode=%s selectedMonitors=%s "
        L"components=%s componentsScope=%s treeDump=%d",
        MonitorModeToString(settings.monitorMode),
        selectedMonitors.c_str(), ComponentsToString(settings.components),
        ComponentsScopeToString(settings.componentsScope),
        settings.enableTreeDump
    );
}

constexpr int kMaxCachedMonitors = 16;
constexpr DWORD kMonitorCacheTtlMs = 1000;

// Monitor numbering cache. GetMonitorIndex/GetMonitorByIndex used to run a full EnumDisplayMonitors pass per query and they sit behind settings targeting, context arming, hit-test logging and the cursor rescue. The cache keeps the EnumDisplayMonitors order behind a slim reader/writer lock and expires by TTL (covers ShellHost, which has no taskbar window to receive display-change messages), with eager invalidation on WM_DISPLAYCHANGE and when an armed context's monitor handle dies.
SRWLOCK g_monitorCacheLock = SRWLOCK_INIT;
HMONITOR g_monitorCacheEntries[kMaxCachedMonitors];
int g_monitorCacheCount = 0;
DWORD g_monitorCacheTick = 0;
bool g_monitorCacheValid = false;

/// Drops the cached monitor list so the next query re-enumerates against the live topology
void InvalidateMonitorCache() {
    AcquireSRWLockExclusive(&g_monitorCacheLock);
    g_monitorCacheValid = false;
    ReleaseSRWLockExclusive(&g_monitorCacheLock);
}

/// Uncached EnumDisplayMonitors pass into a fixed buffer, in the session-stable order the one-based settings numbers refer to
int EnumerateMonitorsUncached(HMONITOR* entries, int capacity) {
    struct EnumContext {
        HMONITOR* entries;
        int capacity;
        int count;
    } context{entries, capacity, 0};

    EnumDisplayMonitors(
        nullptr, nullptr,
        [](HMONITOR monitor, HDC, LPRECT, LPARAM lParam) -> BOOL {
            auto* context = reinterpret_cast<EnumContext*>(lParam);

            if (context -> count >= context -> capacity) {
                return FALSE;
            }

            context -> entries[context -> count] = monitor;
            context -> count++;

            return TRUE;
        },
        reinterpret_cast<LPARAM>(&context)
    );

    return context.count;
}

/// Copies the cached monitor list into the caller's buffer (capacity kMaxCachedMonitors), rebuilding the cache outside the lock when it is stale
int SnapshotMonitors(HMONITOR* entries) {
    DWORD now = GetTickCount();

    AcquireSRWLockShared(&g_monitorCacheLock);

    if (g_monitorCacheValid && now - g_monitorCacheTick < kMonitorCacheTtlMs) {
        int count = g_monitorCacheCount;

        for (int i = 0; i < count; i++) {
            entries[i] = g_monitorCacheEntries[i];
        }

        ReleaseSRWLockShared(&g_monitorCacheLock);

        return count;
    }

    ReleaseSRWLockShared(&g_monitorCacheLock);
    int count = EnumerateMonitorsUncached(entries, kMaxCachedMonitors);
    AcquireSRWLockExclusive(&g_monitorCacheLock);

    for (int i = 0; i < count; i++) {
        g_monitorCacheEntries[i] = entries[i];
    }

    g_monitorCacheCount = count;
    g_monitorCacheTick = now;
    g_monitorCacheValid = true;
    ReleaseSRWLockExclusive(&g_monitorCacheLock);

    return count;
}

/// Resolves a one-based monitor number to its HMONITOR or nullptr when out of range
HMONITOR GetMonitorByIndex(int monitorIndex) {
    if (monitorIndex <= 0 || monitorIndex > kMaxCachedMonitors) {
        return nullptr;
    }

    HMONITOR entries[kMaxCachedMonitors];
    int count = SnapshotMonitors(entries);

    return monitorIndex <= count ? entries[monitorIndex - 1] : nullptr;
}

/// Resolves an HMONITOR to its one-based monitor number or 0 when unknown
int GetMonitorIndex(HMONITOR monitor) {
    if (!monitor) {
        return 0;
    }

    HMONITOR entries[kMaxCachedMonitors];
    int count = SnapshotMonitors(entries);

    for (int i = 0; i < count; i++) {
        if (entries[i] == monitor) {
            return i + 1;
        }
    }

    return 0;
}

/// Calls the original (unhooked) MonitorFromWindow so internal logic never sees the mod's own redirections
HMONITOR GetActualMonitorFromWindow(HWND hWnd, DWORD flags) {
    if (MonitorFromWindow_Original) {
        return MonitorFromWindow_Original(hWnd, flags);
    }

    return MonitorFromWindow(hWnd, flags);
}

/// Calls the original (unhooked) MonitorFromPoint
HMONITOR GetActualMonitorFromPoint(POINT point, DWORD flags) {
    if (MonitorFromPoint_Original) {
        return MonitorFromPoint_Original(point, flags);
    }

    return MonitorFromPoint(point, flags);
}

/// Calls the original (unhooked) MonitorFromRect
HMONITOR GetActualMonitorFromRect(LPCRECT rect, DWORD flags) {
    if (MonitorFromRect_Original) {
        return MonitorFromRect_Original(rect, flags);
    }

    return MonitorFromRect(rect, flags);
}

/// One-based monitor number of the monitor a window is on, 0 when unknown
int GetMonitorIndexForWindow(HWND hWnd) {
    HMONITOR windowMonitor = GetActualMonitorFromWindow(hWnd, MONITOR_DEFAULTTONEAREST);

    return GetMonitorIndex(windowMonitor);
}

/// Whether the mod's styling applies to this taskbar window under the current monitor-mode settings
bool ShouldApplyToTaskbar(HWND hWnd) {
    if (GetSettings().monitorMode == MonitorMode::All) {
        return true;
    }

    int monitorIndex = GetMonitorIndexForWindow(hWnd);

    return monitorIndex > 0 && GetSettings().selectedMonitors.count(monitorIndex) != 0;
}

/// True when the Components choice should affect this taskbar. In copied-taskbars-only mode the native primary taskbar keeps both surfaces visible.
bool ComponentsSettingAppliesToTaskbar(HWND hWnd) {
    return GetSettings().componentsScope == ComponentsScope::AllTaskbars || !IsPrimaryTaskbarWindow(hWnd);
}

/// True when the components setting includes the tray surfaces (promoted icons + hidden-icons chevron), independent of taskbar scope
bool WantsTray() {
    return GetSettings().components == Components::All || GetSettings().components == Components::Tray;
}

/// True when this taskbar should expose the tray surfaces
bool WantsTray(HWND hWnd) {
    return !ComponentsSettingAppliesToTaskbar(hWnd) || WantsTray();
}

/// True when the components setting includes the control-center button, independent of taskbar scope
bool WantsControlCenter() {
    return GetSettings().components == Components::All || GetSettings().components == Components::ControlCenter;
}

/// True when this taskbar should expose the control-center button
bool WantsControlCenter(HWND hWnd) {
    return !ComponentsSettingAppliesToTaskbar(hWnd) || WantsControlCenter();
}

/// In selected mode, the first configured monitor number : the preferred owner of Windows' singleton real tray surface. Null in all-monitors mode.
HMONITOR GetSingleSelectedMonitorForPrimaryTray() {
    if (GetSettings().monitorMode != MonitorMode::Selected || GetSettings().selectedMonitorOrder.empty()) {
        return nullptr;
    }

    int monitorIndex = GetSettings().selectedMonitorOrder.front();
    HMONITOR monitor = GetMonitorByIndex(monitorIndex);

    if (!monitor) {
        Wh_Log(L"selected monitor %d not found", monitorIndex);
    }

    return monitor;
}

/// Monitor the real (singleton) tray surface should live on while the mod is active (null in all-monitors mode, where the surface is never moved)
HMONITOR GetRealPrimaryTrayTargetMonitor() {
    return GetSingleSelectedMonitorForPrimaryTray();
}

HMONITOR GetActiveProxyFlyoutMonitor(bool includeSystemPanel = false);
LONG ClearSharedProxyFlyoutMonitorState();
bool TryGetActiveProxyFlyoutContext(ProxyFlyoutContext* context, bool includeSystemPanel = false);

/// Returns a coherent stack copy of the currently armed flyout context or false when none. The read path derives all fields from one shared seqlock snapshot and never writes the process-local mirror.
bool TryGetActiveProxyFlyoutContext(ProxyFlyoutContext* context, bool includeSystemPanel) {
    // Fast path for the hot hooks : every MonitorFrom*/placement/dispatch call in two processes funnels through here and with no shared context one plain read settles it without the full seqlock snapshot. Arming publishes the monitor through the seqlock with barriers, so a racy null read here can only delay redirection by one query.
    if (!g_sharedProxyState.proxyFlyoutMonitor.load(std::memory_order_acquire)) {
        return false;
    }

    SharedProxyStateSnapshot snapshot = {};
    bool hasSharedSnapshot = ReadSharedProxyState(&snapshot);

    if (!hasSharedSnapshot || !ProxyFlyoutContextFromSharedSnapshot(snapshot, context)) {
        return false;
    }

    if (static_cast<LONG>(context -> untilTick - GetTickCount()) <= 0) {
        // Clear the shared context only when it is still the generation this read observed. An expiry racing a concurrent click on another monitor (or in the other process) must never wipe the freshly armed context and a failed snapshot read means a writer is mid-arm right now, so leave the shared state to the next successful read.
        if (hasSharedSnapshot && g_sharedProxyState.proxyFlyoutGeneration.load(std::memory_order_acquire) == snapshot.proxyFlyoutGeneration) {
            ClearSharedProxyFlyoutMonitorState();
        }

        return false;
    }

    if (context -> kind == kNativeSystemPanel && !includeSystemPanel) {
        return false;
    }

    // Hot-plug protection (the PowerToys Command Palette pattern) : a context armed before a display change can hold a dead HMONITOR and forcing monitor queries to a dead handle breaks the shell's placement math. Validate against the live topology and drop the context, the cursor rescue re-resolves a following open.
    MONITORINFO liveMonitorInfo = {};
    liveMonitorInfo.cbSize = sizeof(liveMonitorInfo);

    if (!GetMonitorInfoW(context -> monitor, &liveMonitorInfo)) {
        Wh_Log(
            L"dropping flyout monitor context, "
            L"monitor handle 0x%p died after a display change",
            context -> monitor
        );

        InvalidateMonitorCache();

        // Same generation guard as the expiry path : never wipe a context another click armed concurrently
        if (hasSharedSnapshot && g_sharedProxyState.proxyFlyoutGeneration.load(std::memory_order_acquire) == snapshot.proxyFlyoutGeneration) {
            ClearSharedProxyFlyoutMonitorState();
        }

        return false;
    }

    return true;
}

/// Returns the monitor of the currently armed flyout context or null when none.
HMONITOR GetActiveProxyFlyoutMonitor(bool includeSystemPanel) {
    ProxyFlyoutContext context;

    return TryGetActiveProxyFlyoutContext(&context, includeSystemPanel) ? context.monitor : nullptr;
}

/// True for a flyout opened through a copied taskbar surface
bool IsKnownFlyoutKind(int kind) {
    return kind == kNativeControlCenter || kind == kNativeHiddenTray || kind == kNativeSystemPanel;
}

/// Rewrites the active context's expiry deadline to at most durationMs from now (never extends it) and republishes through the seqlock, so a placed popup stops influencing monitor queries quickly
void ShortenActiveFlyoutMonitorContext(DWORD durationMs, PCWSTR reason) {
    ProxyFlyoutContext context;

    if (!TryGetActiveProxyFlyoutContext(&context)) {
        return;
    }

    DWORD newUntilTick = GetTickCount() + durationMs;
    SharedProxyStateSnapshot snapshot = {};

    if (!ReadSharedProxyState(&snapshot)) {
        return;
    }

    // The rewrite below republishes the coherent stack context read above, which is only valid while the shared generation still matches it. A mismatch means another click already armed a newer context and shortening must never stomp it with stale data or cut its fresh deadline.
    if (snapshot.proxyFlyoutGeneration != context.generation) {
        return;
    }

    DWORD oldUntilTick = snapshot.proxyFlyoutUntilTick;

    if (oldUntilTick && static_cast<LONG>(oldUntilTick - newUntilTick) <= 0) {
        return;
    }

    BeginSharedProxyStateWrite();
    g_sharedProxyState.proxyFlyoutMonitor.store(context.monitor, std::memory_order_release);
    g_sharedProxyState.proxyFlyoutMonitorIndex = context.monitorIndex;
    g_sharedProxyState.proxyFlyoutUntilTick = newUntilTick;
    g_sharedProxyState.proxyFlyoutKind = context.kind;
    g_sharedProxyState.proxyFlyoutTaskbarWnd = reinterpret_cast<LONG_PTR>(context.taskbarWnd);
    g_sharedProxyState.proxyFlyoutAnchorValid = context.anchorValid ? 1 : 0;
    g_sharedProxyState.proxyFlyoutAnchorX = context.anchorPoint.x;
    g_sharedProxyState.proxyFlyoutAnchorY = context.anchorPoint.y;
    g_sharedProxyState.proxyFlyoutTaskbarRectValid = context.taskbarRectValid ? 1 : 0;
    g_sharedProxyState.proxyFlyoutTaskbarLeft = context.taskbarRect.left;
    g_sharedProxyState.proxyFlyoutTaskbarTop = context.taskbarRect.top;
    g_sharedProxyState.proxyFlyoutTaskbarRight = context.taskbarRect.right;
    g_sharedProxyState.proxyFlyoutTaskbarBottom = context.taskbarRect.bottom;
    g_sharedProxyState.proxyFlyoutTargetDpi = context.targetDpi;
    LONG generation = EndSharedProxyStateWrite();

    // No taskbar-window timer here. Context expiry is tick-based and enforced lazily by GetActiveProxyFlyoutMonitor, so no timers have to run on Explorer's taskbar windows from arbitrary calling threads.
    Wh_Log(
        L"shortening active flyout monitor "
        L"context after %s until tick=%lu generation=%ld",
        reason, newUntilTick, generation
    );
}

/// Per-window DPI with a 96 fallback, resolved dynamically so older systems without GetDpiForWindow keep working
UINT GetWindowDpiOrDefault(HWND hWnd) {
    using GetDpiForWindow_t = UINT(WINAPI*)(HWND);
    static GetDpiForWindow_t getDpiForWindow = reinterpret_cast<GetDpiForWindow_t>(GetProcAddress(GetModuleHandleW(L"user32.dll"), "GetDpiForWindow"));

    UINT dpi = hWnd && getDpiForWindow ? getDpiForWindow(hWnd) : 0;

    return dpi ? dpi : USER_DEFAULT_SCREEN_DPI;
}

/// Per-monitor effective DPI via shcore's GetDpiForMonitor, 0 when unavailable
UINT GetMonitorDpiOrDefault(HMONITOR monitor) {
    using GetDpiForMonitor_t = HRESULT(WINAPI*)(HMONITOR, int, UINT*, UINT*);
    static HMODULE shcoreModule = LoadLibraryEx(L"shcore.dll", nullptr, LOAD_LIBRARY_SEARCH_SYSTEM32);
    static GetDpiForMonitor_t getDpiForMonitor = shcoreModule
        ? reinterpret_cast<GetDpiForMonitor_t>(GetProcAddress(shcoreModule, "GetDpiForMonitor"))
        : nullptr;

    UINT dpiX = 0;
    UINT dpiY = 0;

    if (monitor && getDpiForMonitor && SUCCEEDED(getDpiForMonitor(monitor, 0, &dpiX, &dpiY)) && dpiX) {
        return dpiX;
    }

    return USER_DEFAULT_SCREEN_DPI;
}

/// Target-side filter for MonitorFromPoint forcing : only ambiguous near-origin points or points already on the clicked monitor are redirected, so unrelated windows keep their real monitor
bool ShouldForceActiveFlyoutForPoint(POINT point, HMONITOR targetMonitor) {
    if (!targetMonitor) {
        return false;
    }

    // The shell sometimes asks for the monitor of the foreground window or previous cursor interaction after the taskbar click. Only force ambiguous origin queries and geometry that is already on the clicked monitor, forcing every point during a rapid mixed-DPI monitor switch can leak into the previous taskbar/flyout teardown path.
    if (point.x == 0 && point.y == 0) {
        return true;
    }

    HMONITOR actualMonitor = GetActualMonitorFromPoint(point, MONITOR_DEFAULTTONULL);

    if (!actualMonitor) {
        return true;
    }

    return actualMonitor == targetMonitor;
}

/// Target-side filter for MonitorFromRect forcing : only ambiguous (empty/origin) rectangles or geometry already on the clicked monitor are redirected.
bool ShouldForceActiveFlyoutForRect(LPCRECT rect, HMONITOR targetMonitor) {
    if (!targetMonitor) {
        return false;
    }

    if (!rect || (rect -> left == 0 && rect -> top == 0 && rect -> right == 0 && rect -> bottom == 0)) {
        return true;
    }

    HMONITOR actualMonitor = GetActualMonitorFromRect(rect, MONITOR_DEFAULTTONULL);

    if (!actualMonitor) {
        return true;
    }

    // Force only ambiguous rectangles or rectangles already on the clicked monitor
    return actualMonitor == targetMonitor;
}

/// Center of a monitor's work area in screen coordinates
bool GetMonitorCenterPoint(HMONITOR monitor, POINT* point) {
    MONITORINFO monitorInfo = {};
    monitorInfo.cbSize = sizeof(monitorInfo);

    if (!GetMonitorInfoW(monitor, &monitorInfo)) {
        return false;
    }

    RECT rect = monitorInfo.rcMonitor;
    point -> x = rect.left + (rect.right - rect.left) / 2;
    point -> y = rect.top + (rect.bottom - rect.top) / 2;

    return true;
}

bool TryGetStickyPlacement(StickyPopup kind, HWND popupWnd, ProxyFlyoutContext* context, HWND* matchedWindow = nullptr);

/// Only the immersive helper used to open Quick Settings may reconnect it after the click expires
std::atomic<void*> g_controlCenterMonitorHelper{nullptr};
std::atomic<bool> g_hasStickyControlCenter{false};

HMONITOR GetImmersiveFlyoutMonitor(void* helper) {
    if (IsActiveFlyoutRedirectionSuppressed()) {
        return nullptr;
    }

    ProxyFlyoutContext context;

    if (TryGetActiveProxyFlyoutContext(&context)) {
        if (g_targetProcess == TargetProcess::ShellHost && context.kind == kNativeControlCenter) {
            g_controlCenterMonitorHelper = helper;
        }

        return context.monitor;
    }

    HWND popup = nullptr;

    if (g_targetProcess == TargetProcess::ShellHost &&
        (TryGetStickyPlacement(StickyPopup::ControlCenter, nullptr, &context, &popup) || TryGetStickyPlacement(StickyPopup::WindowedPopup, nullptr, &context, &popup))) {
        void* previous = g_controlCenterMonitorHelper.load();

        if (helper == previous || (!previous && GetWindowThreadProcessId(popup, nullptr) == GetCurrentThreadId())) {
            g_controlCenterMonitorHelper = helper;

            return context.monitor;
        }
    }

    return nullptr;
}

/// twinui.pcshell hook : while a flyout context is active, connects the immersive flyout helper to the clicked monitor's center instead of the original point, steering ShellHost-hosted flyout placement
bool WINAPI ImmersiveMonitorHelper_ConnectToMonitor_Hook(void* pThis, HWND hWnd, POINT point) {
    HMONITOR monitor = GetImmersiveFlyoutMonitor(pThis);

    if (!monitor) {
        return ImmersiveMonitorHelper_ConnectToMonitor_Original(pThis, hWnd, point);
    }

    POINT targetPoint = {};

    if (!GetMonitorCenterPoint(monitor, &targetPoint)) {
        return ImmersiveMonitorHelper_ConnectToMonitor_Original(pThis, hWnd, point);
    }

    Wh_Log(
        L"redirecting ConnectToMonitor from "
        L"(%ld,%ld) to monitor %d at (%ld,%ld)",
        point.x, point.y, GetMonitorIndex(monitor), targetPoint.x,
        targetPoint.y
    );

    return ImmersiveMonitorHelper_ConnectToMonitor_Original(pThis, hWnd, targetPoint);
}

/// twinui.pcshell hook : while a flyout context is active, the periodic monitor-connection adjustment is redirected to the clicked monitor's center instead of whatever monitor ShellHost last used, falling back to the original behavior when the connect fails
HRESULT WINAPI
ImmersiveMonitorHelper_AdjustMonitorConnectedIfNeeded_Hook(void* pThis) {
    auto original = [=]() {
        return ImmersiveMonitorHelper_AdjustMonitorConnectedIfNeeded_Original(pThis);
    };

    if (!ImmersiveMonitorHelper_ConnectToMonitor_Original) {
        return original();
    }

    HMONITOR monitor = GetImmersiveFlyoutMonitor(pThis);

    if (!monitor) {
        return original();
    }

    POINT point = {};

    if (!GetMonitorCenterPoint(monitor, &point)) {
        return original();
    }

    Wh_Log(
        L"forcing immersive flyout to monitor %d "
        L"at (%ld,%ld)",
        GetMonitorIndex(monitor), point.x, point.y
    );

    if (!ImmersiveMonitorHelper_ConnectToMonitor_Original(pThis, nullptr, point)) {
        Wh_Log(L"ConnectToMonitor failed for proxy flyout");

        return original();
    }

    return S_OK;
}

bool TryGetControlCenterLayoutContext(void* caller, ProxyFlyoutContext* context) {
    if (g_targetProcess != TargetProcess::ShellHost || IsActiveFlyoutRedirectionSuppressed()) {
        return false;
    }

    // TryGetStickyPlacement validates the monitor through GetMonitorInfoW, so keep the caller check ahead of that lookup
    if (!g_sharedProxyState.proxyFlyoutMonitor.load(std::memory_order_acquire) && !g_hasStickyControlCenter.load()) {
        return false;
    }

    HMODULE controlCenter = GetModuleHandleW(L"ControlCenter.dll");
    MEMORY_BASIC_INFORMATION mbi{};

    if (!controlCenter || !VirtualQuery(caller, &mbi, sizeof(mbi)) || mbi.AllocationBase != controlCenter) {
        return false;
    }

    if (TryGetActiveProxyFlyoutContext(context)) {
        return context->kind == kNativeControlCenter;
    }

    return TryGetStickyPlacement(StickyPopup::ControlCenter, nullptr, context) || TryGetStickyPlacement(StickyPopup::WindowedPopup, nullptr, context);
}

/// user32 hook : while a flyout context is active, point-to-monitor queries that pass the target-side filter resolve to the clicked monitor
HMONITOR WINAPI MonitorFromPoint_Hook(POINT pt, DWORD flags) {
    // ControlCenter.dll re-queries the origin to measure its XAML content after taskbar auto-hide
    ProxyFlyoutContext layout;

    if (pt.x == 0 && pt.y == 0 && TryGetControlCenterLayoutContext(__builtin_return_address(0), &layout)) {
        Wh_Log(L"ControlCenter.dll measuring layout on monitor %d", layout.monitorIndex);

        return layout.monitor;
    }

    // Explorer and Taskbar auto-hide per monitor use this exact query to identify the real primary taskbar
    if (IsExplorerTarget() && flags == MONITOR_DEFAULTTOPRIMARY && pt.x == 0 && pt.y == 0) {
        return MonitorFromPoint_Original(pt, flags);
    }

    if (!IsActiveFlyoutRedirectionSuppressed()) {
        if (HMONITOR monitor = GetActiveProxyFlyoutMonitor()) {
            if (!ShouldForceActiveFlyoutForPoint(pt, monitor)) {
                HMONITOR actualMonitor = GetActualMonitorFromPoint(pt, flags);

                Wh_Log(
                    L"%s not forcing "
                    L"MonitorFromPoint (%ld,%ld) because actual "
                    L"monitor is %d and active flyout monitor is %d",
                    TargetProcessToString(g_targetProcess), pt.x, pt.y,
                    GetMonitorIndex(actualMonitor),
                    GetMonitorIndex(monitor)
                );

                return actualMonitor;
            }

            Wh_Log(
                L"%s forcing MonitorFromPoint "
                L"(%ld,%ld) to active flyout monitor %d",
                TargetProcessToString(g_targetProcess), pt.x, pt.y,
                GetMonitorIndex(monitor)
            );

            return monitor;
        }
    }

    return MonitorFromPoint_Original(pt, flags);
}

/// user32 hook : while a flyout context is active, rect-to-monitor queries that pass the target-side filter resolve to the clicked monitor
HMONITOR WINAPI MonitorFromRect_Hook(LPCRECT rect, DWORD flags) {
    if (!IsActiveFlyoutRedirectionSuppressed()) {
        if (HMONITOR monitor = GetActiveProxyFlyoutMonitor()) {
            if (!ShouldForceActiveFlyoutForRect(rect, monitor)) {
                HMONITOR actualMonitor = GetActualMonitorFromRect(rect, flags);
                RECT loggedRect = rect ? *rect : RECT{};

                Wh_Log(
                    L"%s not forcing "
                    L"MonitorFromRect (%ld,%ld,%ld,%ld) because "
                    L"actual monitor is %d and active flyout monitor "
                    L"is %d",
                    TargetProcessToString(g_targetProcess),
                    loggedRect.left, loggedRect.top, loggedRect.right,
                    loggedRect.bottom, GetMonitorIndex(actualMonitor),
                    GetMonitorIndex(monitor)
                );

                return actualMonitor;
            }

            RECT loggedRect = rect ? *rect : RECT{};
            Wh_Log(
                L"%s forcing MonitorFromRect "
                L"(%ld,%ld,%ld,%ld) to active flyout monitor %d",
                TargetProcessToString(g_targetProcess), loggedRect.left,
                loggedRect.top, loggedRect.right, loggedRect.bottom,
                GetMonitorIndex(monitor)
            );

            return monitor;
        }
    }

    return MonitorFromRect_Original(rect, flags);
}

/// user32 hook : while a flyout context is active, window-to-monitor queries resolve to the clicked monitor, but only for the clicked taskbar itself and known flyout popup windows. Control-center popup placement also shortens the context so it cannot linger.
HMONITOR WINAPI MonitorFromWindow_Hook(HWND hWnd, DWORD flags) {
    if (!IsActiveFlyoutRedirectionSuppressed()) {
        ProxyFlyoutContext context;

        if (TryGetActiveProxyFlyoutContext(&context)) {
            HMONITOR monitor = context.monitor;
            wchar_t className[64] = {};

            if (hWnd) {
                GetClassNameW(hWnd, className, ARRAYSIZE(className));
            }

            bool nativeControlCenterOrContextMenu = context.kind == kNativeControlCenter;
            bool isNativeFlyoutPopup = wcscmp(className, L"TopLevelWindowForOverflowXamlIsland") == 0
                || wcscmp(className, L"ControlCenterWindow") == 0
                || (wcscmp(className, L"Xaml_WindowedPopupClass") == 0 && nativeControlCenterOrContextMenu);
            HWND activeTaskbarWnd = context.taskbarWnd;
            bool isClickedTaskbar = activeTaskbarWnd && hWnd == activeTaskbarWnd;

            if (!isNativeFlyoutPopup && !isClickedTaskbar) {
                HMONITOR actualMonitor = MonitorFromWindow_Original(hWnd, flags);
                Wh_Log(
                    L"%s not forcing "
                    L"MonitorFromWindow hwnd=0x%p class=%s because it "
                    L"is not the clicked taskbar or a known flyout popup "
                    L"actual=%d active=%d clicked=0x%p",
                    TargetProcessToString(g_targetProcess), hWnd,
                    className[0] ? className : L"<null>",
                    GetMonitorIndex(actualMonitor),
                    GetMonitorIndex(monitor), activeTaskbarWnd
                );

                return actualMonitor;
            }

            Wh_Log(
                L"%s forcing MonitorFromWindow "
                L"hwnd=0x%p class=%s to active flyout monitor %d "
                L"clicked=0x%p",
                TargetProcessToString(g_targetProcess), hWnd,
                className[0] ? className : L"<null>",
                GetMonitorIndex(monitor), activeTaskbarWnd
            );

            if (wcscmp(className, L"ControlCenterWindow") == 0) {
                ShortenActiveFlyoutMonitorContext(kNativeFlyoutMonitorContextAfterPlacementMs, L"ControlCenterWindow placement");
            } else if (wcscmp(className, L"Xaml_WindowedPopupClass") == 0 && nativeControlCenterOrContextMenu) {
                ShortenActiveFlyoutMonitorContext(kNativeFlyoutMonitorContextAfterPlacementMs, L"control center context popup placement");
            }

            return monitor;
        }
    }

    return MonitorFromWindow_Original(hWnd, flags);
}

/// True for the popup window classes whose placement the mod translates (overflow island, control-center window and the control-center windowed popup while that kind is active). The optional classNameResult receives the window class for further branching/logging without a heap allocation.
bool IsNativeFlyoutPopupWindow(HWND hWnd, int activeFlyoutKind, wchar_t* classNameResult, int classNameResultCount) {
    wchar_t className[64] = {};

    if (hWnd) {
        GetClassNameW(hWnd, className, ARRAYSIZE(className));
    }

    if (classNameResult && classNameResultCount > 0) {
        lstrcpynW(classNameResult, className, classNameResultCount);
    }

    bool nativeControlCenterOrContextMenu = activeFlyoutKind == kNativeControlCenter;

    return wcscmp(className, L"TopLevelWindowForOverflowXamlIsland") == 0
        || wcscmp(className, L"ControlCenterWindow") == 0
        || (wcscmp(className, L"Xaml_WindowedPopupClass") == 0 && nativeControlCenterOrContextMenu);
}

/// Work-area rectangle of a monitor
bool GetMonitorWorkRect(HMONITOR monitor, RECT* workRect) {
    MONITORINFO monitorInfo = {};
    monitorInfo.cbSize = sizeof(monitorInfo);

    if (!GetMonitorInfoW(monitor, &monitorInfo)) {
        return false;
    }

    *workRect = monitorInfo.rcWork;

    return true;
}

/// Clamps value into [minValue, maxValue]
LONG ClampLong(LONG value, LONG minValue, LONG maxValue) {
    if (maxValue < minValue) {
        return minValue;
    }

    if (value < minValue) {
        return minValue;
    }

    if (value > maxValue) {
        return maxValue;
    }

    return value;
}

bool IsTaskbarWindow(HWND hWnd);
bool SetFlyoutMonitorContext(HWND taskbarWnd, DWORD durationMs, PCWSTR reason, WPARAM flyoutKind, const POINT* anchorPoint);

/// Cheap pre-filter for the cursor-located rescue path : only a known flyout popup that is not visible yet (a fresh open, never a re-placement of an already-shown flyout) and whose surface the mod manages can be rescued
bool IsCursorRescueCandidateWindow(HWND hWnd, WPARAM* flyoutKind) {
    if (!hWnd || IsWindowVisible(hWnd)) {
        return false;
    }

    wchar_t className[64] = {};

    if (!GetClassNameW(hWnd, className, ARRAYSIZE(className))) {
        return false;
    }

    if (wcscmp(className, L"TopLevelWindowForOverflowXamlIsland") == 0) {
        if (!WantsTray()) {
            return false;
        }

        if (flyoutKind) {
            *flyoutKind = kNativeHiddenTray;
        }

        return true;
    }

    if (wcscmp(className, L"ControlCenterWindow") == 0) {
        if (!WantsControlCenter()) {
            return false;
        }

        if (flyoutKind) {
            *flyoutKind = kNativeControlCenter;
        }

        return true;
    }

    return false;
}

/// Last-chance monitor fix for flyout opens that arrive with no armed context : the click hit-test depends on the promoted-icon width measured during the last apply pass (tray-icon changes shift the chevron region) and pen/touch input bypasses the subclass left-click path entirely. The destination is resolved from the live cursor, like the start-menu-open-location mod, but scoped to fresh (not yet visible) overflow/control-center popups while the cursor sits on a managed taskbar whose monitor differs from the requested placement, so delayed re-placements can never chase the cursor and keyboard opens away from the taskbars stay native.
/// @return true when a short cursor-derived context was armed and the placement should be translated
bool TryArmCursorRescueFlyoutContext(HWND hWnd, const RECT& requestedRect) {
    WPARAM flyoutKind = 0;

    if (!IsCursorRescueCandidateWindow(hWnd, &flyoutKind)) {
        return false;
    }

    POINT cursorPoint = {};

    if (!GetCursorPos(&cursorPoint)) {
        return false;
    }

    HWND cursorWnd = WindowFromPoint(cursorPoint);
    HWND cursorTaskbarWnd = cursorWnd ? GetAncestor(cursorWnd, GA_ROOT) : nullptr;

    if (!cursorTaskbarWnd || !IsTaskbarWindow(cursorTaskbarWnd) || !ShouldApplyToTaskbar(cursorTaskbarWnd)) {
        return false;
    }

    HMONITOR cursorMonitor = GetActualMonitorFromPoint(cursorPoint, MONITOR_DEFAULTTONEAREST);
    HMONITOR requestedMonitor = GetActualMonitorFromRect(&requestedRect, MONITOR_DEFAULTTONEAREST);

    if (!cursorMonitor || cursorMonitor == requestedMonitor) {
        return false;
    }

    Wh_Log(
        L"cursor rescue for unredirected flyout "
        L"open kind=%d cursor monitor=%d requested monitor=%d "
        L"taskbar=0x%p",
        static_cast<int>(flyoutKind), GetMonitorIndex(cursorMonitor),
        GetMonitorIndex(requestedMonitor), cursorTaskbarWnd
    );

    return SetFlyoutMonitorContext(
        cursorTaskbarWnd, kNativeFlyoutMonitorContextAfterPlacementMs,
        L"cursor rescue", flyoutKind,
        flyoutKind == kNativeHiddenTray ? &cursorPoint : nullptr
    );
}

StickyPopup GetStickyPopupKind(PCWSTR className) {
    if (wcscmp(className, L"TopLevelWindowForOverflowXamlIsland") == 0) {
        return StickyPopup::Overflow;
    }

    if (wcscmp(className, L"ControlCenterWindow") == 0) {
        return StickyPopup::ControlCenter;
    }

    // Explorer uses this generic class for unrelated XAML menus too
    if (g_targetProcess == TargetProcess::ShellHost && wcscmp(className, L"Xaml_WindowedPopupClass") == 0) {
        return StickyPopup::WindowedPopup;
    }

    return StickyPopup::Count;
}

void StoreStickyPlacement(StickyPopup kind, HWND popupWnd, const ProxyFlyoutContext& context) {
    AcquireSRWLockExclusive(&g_stickyPlacementLock);
    g_stickyPlacements[static_cast<size_t>(kind)] = {popupWnd, context};
    if (kind == StickyPopup::ControlCenter || kind == StickyPopup::WindowedPopup) {
        g_hasStickyControlCenter.store(true);
    }

    ReleaseSRWLockExclusive(&g_stickyPlacementLock);
}

void ClearStickyPlacement(HWND popupWnd) {
    AcquireSRWLockExclusive(&g_stickyPlacementLock);
    bool clearedControlCenter = false;

    for (auto& placement : g_stickyPlacements) {
        if (!popupWnd || placement.popupWnd == popupWnd) {
            clearedControlCenter |= placement.context.kind == kNativeControlCenter;
            placement = {};
        }
    }

    if ((!popupWnd || clearedControlCenter) && !g_stickyPlacements[static_cast<size_t>(StickyPopup::ControlCenter)].popupWnd &&
        !g_stickyPlacements[static_cast<size_t>(StickyPopup::WindowedPopup)].popupWnd) {
        g_controlCenterMonitorHelper = nullptr;
        g_hasStickyControlCenter.store(false);
    }

    ReleaseSRWLockExclusive(&g_stickyPlacementLock);
}

bool HasStickyPlacement(HWND popupWnd) {
    AcquireSRWLockShared(&g_stickyPlacementLock);
    bool found = false;

    for (const auto& placement : g_stickyPlacements) {
        if (popupWnd && placement.popupWnd == popupWnd) {
            found = true;

            break;
        }
    }

    ReleaseSRWLockShared(&g_stickyPlacementLock);

    return found;
}

/// A null window requests the current popup for that slot (the immersive adjustment has no HWND parameter)
bool TryGetStickyPlacement(StickyPopup kind, HWND popupWnd, ProxyFlyoutContext* context, HWND* matchedWindow) {
    AcquireSRWLockShared(&g_stickyPlacementLock);
    auto placement = g_stickyPlacements[static_cast<size_t>(kind)];
    ReleaseSRWLockShared(&g_stickyPlacementLock);

    if (!placement.popupWnd || (popupWnd && popupWnd != placement.popupWnd) || !IsWindowVisible(placement.popupWnd)) {
        return false;
    }

    wchar_t className[64] = {};
    MONITORINFO info{sizeof(info)};

    if (!GetClassNameW(placement.popupWnd, className, ARRAYSIZE(className)) || GetStickyPopupKind(className) != kind ||
        !GetMonitorInfoW(placement.context.monitor, &info) || !IsWindow(placement.context.taskbarWnd)) {

            return false;
    }

    if (matchedWindow) {
        *matchedWindow = placement.popupWnd;
    }

    *context = placement.context;

    return true;
}

/// Keep the native distance from the nearer work-area edge when the destination has a different resolution
LONG MapPanelAxis(LONG start, LONG size, LONG srcStart, LONG srcEnd, LONG dstStart, LONG dstEnd, LONG dstSize, UINT srcDpi, UINT dstDpi) {
    LONG nearGap = start - srcStart;
    LONG farGap = srcEnd - (start + size);

    return nearGap <= farGap ? dstStart + MulDiv(nearGap, dstDpi, srcDpi) : dstEnd - dstSize - MulDiv(farGap, dstDpi, srcDpi);
}

/// Fit an on-screen panel in physical pixels. A move-only request already carries the window's current pixel size
RECT FitPanelRect(const RECT& requested, const RECT& source, const RECT& target, UINT srcDpi, UINT dstDpi, bool keepSize, bool fullWidth) {
    LONG width = requested.right - requested.left;
    LONG height = requested.bottom - requested.top;
    LONG dstWidth = keepSize ? width : MulDiv(width, dstDpi, srcDpi);

    if (fullWidth) {
        dstWidth = target.right - target.left;
    }

    LONG dstHeight = keepSize ? height : MulDiv(height, dstDpi, srcDpi);
    dstWidth = ClampLong(dstWidth, 1, target.right - target.left);
    dstHeight = ClampLong(dstHeight, 1, target.bottom - target.top);
    LONG left = MapPanelAxis(requested.left, width, source.left, source.right, target.left, target.right, dstWidth, srcDpi, dstDpi);
    LONG top = MapPanelAxis(requested.top, height, source.top, source.bottom, target.top, target.bottom, dstHeight, srcDpi, dstDpi);
    left = ClampLong(left, target.left, target.right - dstWidth);
    top = ClampLong(top, target.top, target.bottom - dstHeight);

    return {left, top, left + dstWidth, top + dstHeight};
}

/// Intersect the live work area with the space available on the opening side of the taskbar
bool ReserveOpeningTaskbar(const MONITORINFO& info, const ProxyFlyoutContext& context, LONG gap, RECT* area, bool* horizontal, bool* farEdge) {
    *area = info.rcWork;
    RECT bar{};

    if (!context.taskbarRectValid || !IntersectRect(&bar, &info.rcMonitor, &context.taskbarRect)) {
        return false;
    }

    *horizontal = bar.right - bar.left >= bar.bottom - bar.top;
    *farEdge = *horizontal ? bar.top - info.rcMonitor.top >= info.rcMonitor.bottom - bar.bottom
                           : bar.left - info.rcMonitor.left >= info.rcMonitor.right - bar.right;

    if (*horizontal && *farEdge) {
        area->bottom = std::min(area->bottom, bar.top - gap);
    } else if (*horizontal) {
        area->top = std::max(area->top, bar.bottom + gap);
    } else if (*farEdge) {
        area->right = std::min(area->right, bar.left - gap);
    } else {
        area->left = std::max(area->left, bar.right + gap);
    }

    if (IsRectEmpty(area)) {
        *area = info.rcWork;

        return false;
    }

    return true;
}

decltype(&GetMonitorInfoW) GetMonitorInfoW_Original;

BOOL WINAPI GetMonitorInfoW_Hook(HMONITOR monitor, LPMONITORINFO info) {
    BOOL result = GetMonitorInfoW_Original(monitor, info);
    ProxyFlyoutContext layout;

    if (result && TryGetControlCenterLayoutContext(__builtin_return_address(0), &layout) && monitor == layout.monitor) {
        bool horizontal{}, farEdge{};
        RECT area{};

        if (ReserveOpeningTaskbar(*info, layout, 0, &area, &horizontal, &farEdge) && !EqualRect(&area, &info->rcWork)) {
            Wh_Log(L"ControlCenter.dll work area monitor=%d (%ld,%ld,%ld,%ld) to (%ld,%ld,%ld,%ld)", layout.monitorIndex, info->rcWork.left, info->rcWork.top, info->rcWork.right, info->rcWork.bottom, area.left, area.top, area.right, area.bottom);
            info->rcWork = area;
        }
    }

    return result;
}

RECT FitQuickSettingsRect(const RECT& requested, const MONITORINFO& source, const MONITORINFO& target, const ProxyFlyoutContext& context, UINT srcDpi, UINT dstDpi, bool keepSize) {
    RECT area{};
    bool horizontal{}, farEdge{};
    bool reserve = ReserveOpeningTaskbar(target, context, 0, &area, &horizontal, &farEdge);
    // ControlCenterWindow can be an edge-to-edge vertical XAML host. The card and its margins live inside it
    LONG srcBarHeight = reserve && horizontal ? MulDiv(context.taskbarRect.bottom - context.taskbarRect.top, srcDpi, dstDpi) : 0;
    bool fullHeight = (requested.top == source.rcWork.top || (srcBarHeight && !farEdge && requested.top == source.rcMonitor.top + srcBarHeight)) &&
                      (requested.bottom == source.rcWork.bottom || requested.bottom == source.rcMonitor.bottom ||
                       (srcBarHeight && farEdge && requested.bottom == source.rcMonitor.bottom - srcBarHeight));

    if (fullHeight) {
        RECT fitted = FitPanelRect(requested, source.rcWork, area, srcDpi, dstDpi, keepSize, false);
        fitted.top = area.top;
        fitted.bottom = area.bottom;

        return fitted;
    }

    if (reserve) {
        reserve = ReserveOpeningTaskbar(target, context, MulDiv(8, dstDpi, USER_DEFAULT_SCREEN_DPI), &area, &horizontal, &farEdge);
    }

    RECT fitted = FitPanelRect(requested, source.rcWork, area, srcDpi, dstDpi, keepSize, false);

    if (reserve) {
        if (horizontal) {
            OffsetRect(&fitted, 0, farEdge ? area.bottom - fitted.bottom : area.top - fitted.top);
        } else {
            OffsetRect(&fitted, farEdge ? area.right - fitted.right : area.left - fitted.left, 0);
        }
    }

    return fitted;
}

/// Translates a flyout popup rectangle onto the active context's monitor : rescales for source/target DPI, anchors hidden-tray popups to the captured chevron point, pins popups to the armed taskbar's edge with a small gap, preserves relative offsets otherwise and clamps into the target work area. A visible overflow popup with a sticky placement keeps that placement instead of the active context.
/// @return true when translatedRect differs from the request and should be applied instead
bool TranslateNativeFlyoutRectToActiveMonitor(HWND hWnd, const RECT& requestedRect, RECT* translatedRect, PCWSTR apiName, bool keepWindowSize = false) {
    if (IsActiveFlyoutRedirectionSuppressed()) {
        return false;
    }

    ProxyFlyoutContext context;
    wchar_t popupClassName[64] = {};

    if (hWnd) {
        GetClassNameW(hWnd, popupClassName, ARRAYSIZE(popupClassName));
    }

    StickyPopup popupKind = GetStickyPopupKind(popupClassName);
    bool isOverflowPopup = popupKind == StickyPopup::Overflow;
    bool usedStickyPlacement = false;

    if (popupKind != StickyPopup::Count) {
        // Content resizing and taskbar auto-hide can both trigger placement after the click context expires
        if (IsWindowVisible(hWnd)) {
            usedStickyPlacement = TryGetStickyPlacement(popupKind, hWnd, &context);
            // A new click on another copy takes precedence over the previous Quick Settings session
            ProxyFlyoutContext clicked;

            if (usedStickyPlacement && !isOverflowPopup && TryGetActiveProxyFlyoutContext(&clicked) &&
                clicked.kind == kNativeControlCenter && clicked.taskbarWnd != context.taskbarWnd) {
                usedStickyPlacement = false;
            }
        } else if (HasStickyPlacement(hWnd)) {
            ClearStickyPlacement(hWnd);
        }
    }

    if (!usedStickyPlacement && !TryGetActiveProxyFlyoutContext(&context)) {
        // No armed context : a click the hit-test missed, pen/touch input or a context dropped after a display change. Try the cursor rescue before letting the open land on the wrong monitor.
        if (!TryArmCursorRescueFlyoutContext(hWnd, requestedRect)) {
            return false;
        }

        if (!TryGetActiveProxyFlyoutContext(&context)) {
            return false;
        }
    }

    HMONITOR targetMonitor = context.monitor;
    wchar_t className[64] = {};

    if (!IsNativeFlyoutPopupWindow(hWnd, context.kind, className, ARRAYSIZE(className))) {
        return false;
    }

    MONITORINFO targetInfo{sizeof(targetInfo)};

    if (!GetMonitorInfoW(targetMonitor, &targetInfo) || IsRectEmpty(&targetInfo.rcWork)) {
        return false;
    }

    const RECT& targetWork = targetInfo.rcWork;

    LONG width = requestedRect.right - requestedRect.left;
    LONG height = requestedRect.bottom - requestedRect.top;

    if (width <= 0 || height <= 0) {
        return false;
    }

    // The initial placement may already be on target, but ShellHost still needs its monitor after the taskbar hides
    if (!usedStickyPlacement && context.kind == kNativeControlCenter &&
        (popupKind == StickyPopup::ControlCenter || popupKind == StickyPopup::WindowedPopup)) {
        StoreStickyPlacement(popupKind, hWnd, context);
    }

    HMONITOR requestedMonitor = MonitorFromRect_Original
        ? MonitorFromRect_Original(&requestedRect, MONITOR_DEFAULTTONEAREST)
        : nullptr;
    UINT sourceDpi = requestedMonitor
        ? GetMonitorDpiOrDefault(requestedMonitor)
        : GetWindowDpiOrDefault(hWnd);
    // Derive target DPI from the active monitor and only fall back to the snapshot value captured at click time
    UINT targetDpi = GetMonitorDpiOrDefault(targetMonitor);

    if (!targetDpi) {
        targetDpi = context.targetDpi;
    }

    if (!targetDpi) {
        targetDpi = sourceDpi;
    }

    ProxyFlyoutContext contextForMainPanel;

    if (context.kind == kNativeControlCenter && requestedMonitor && (popupKind == StickyPopup::ControlCenter ||
        (popupKind == StickyPopup::WindowedPopup && !TryGetStickyPlacement(StickyPopup::ControlCenter, nullptr, &contextForMainPanel)))) {
        MONITORINFO source = targetInfo;

        if (requestedMonitor != targetMonitor && !GetMonitorInfoW(requestedMonitor, &source)) {
            return false;
        }

        *translatedRect = FitQuickSettingsRect(requestedRect, source, targetInfo, context, sourceDpi, targetDpi, keepWindowSize);

        if (!usedStickyPlacement) {
            ShortenActiveFlyoutMonitorContext(kNativeFlyoutMonitorContextAfterPlacementMs, apiName);
        }

        if (EqualRect(translatedRect, &requestedRect)) {
            return false;
        }

        Wh_Log(L"Quick Settings %s monitor=%d dpi=%u->%u keepSize=%d (%ld,%ld,%ld,%ld) to (%ld,%ld,%ld,%ld)", apiName, context.monitorIndex, sourceDpi, targetDpi, keepWindowSize,
               requestedRect.left, requestedRect.top, requestedRect.right, requestedRect.bottom, translatedRect->left, translatedRect->top, translatedRect->right, translatedRect->bottom);

        return true;
    }

    LONG translatedWidth = width;
    LONG translatedHeight = height;

    if (!keepWindowSize && targetDpi && sourceDpi && targetDpi != sourceDpi) {
        translatedWidth = MulDiv(width, targetDpi, sourceDpi);
        translatedHeight = MulDiv(height, targetDpi, sourceDpi);
    }

    LONG translatedLeft = 0;
    LONG translatedTop = 0;
    POINT anchorPoint = {};
    RECT taskbarRect = {};
    LONG flyoutTaskbarGap = MulDiv(8, targetDpi, USER_DEFAULT_SCREEN_DPI);
    int activeFlyoutKind = context.kind;
    bool usedAnchor = ((wcscmp(className, L"TopLevelWindowForOverflowXamlIsland") == 0 && activeFlyoutKind == kNativeHiddenTray) || (wcscmp(className, L"Xaml_WindowedPopupClass") == 0 && activeFlyoutKind == kNativeControlCenter))
        && context.anchorValid;

    if (usedAnchor) {
        anchorPoint = context.anchorPoint;
        translatedLeft = anchorPoint.x - translatedWidth / 2;
        translatedTop = targetWork.bottom - translatedHeight - flyoutTaskbarGap;

        if (context.taskbarRectValid) {
            taskbarRect = context.taskbarRect;
        }

        if (context.taskbarRectValid &&
            taskbarRect.bottom > taskbarRect.top &&
            taskbarRect.right > taskbarRect.left) {
            bool horizontalTaskbar = (taskbarRect.right - taskbarRect.left) >= (taskbarRect.bottom - taskbarRect.top);

            if (horizontalTaskbar) {
                bool bottomTaskbar = taskbarRect.top >= targetWork.top + (targetWork.bottom - targetWork.top) / 2;
                translatedTop = bottomTaskbar
                    ? taskbarRect.top - translatedHeight - flyoutTaskbarGap
                    : taskbarRect.bottom + flyoutTaskbarGap;
            } else {
                bool rightTaskbar = taskbarRect.left >= targetWork.left + (targetWork.right - targetWork.left) / 2;
                translatedLeft = rightTaskbar
                    ? taskbarRect.left - translatedWidth - flyoutTaskbarGap
                    : taskbarRect.right + flyoutTaskbarGap;
                translatedTop = anchorPoint.y - translatedHeight / 2;
            }
        }
    } else {
        HMONITOR sourceMonitor = requestedMonitor;

        if (!sourceMonitor || sourceMonitor == targetMonitor) {
            return false;
        }

        RECT sourceWork = {};

        if (!GetMonitorWorkRect(sourceMonitor, &sourceWork)) {
            return false;
        }

        LONG sourceOffsetLeft = requestedRect.left - sourceWork.left;
        LONG sourceOffsetTop = requestedRect.top - sourceWork.top;

        if (targetDpi && sourceDpi && targetDpi != sourceDpi) {
            sourceOffsetLeft = MulDiv(sourceOffsetLeft, targetDpi, sourceDpi);
            sourceOffsetTop = MulDiv(sourceOffsetTop, targetDpi, sourceDpi);
        }

        translatedLeft = targetWork.left + sourceOffsetLeft;
        translatedTop = targetWork.top + sourceOffsetTop;
    }

    translatedLeft = ClampLong(translatedLeft, targetWork.left, targetWork.right - translatedWidth);
    translatedTop = ClampLong(translatedTop, targetWork.top, targetWork.bottom - translatedHeight);

    *translatedRect = {
        translatedLeft,
        translatedTop,
        translatedLeft + translatedWidth,
        translatedTop + translatedHeight,
    };

    Wh_Log(
        L"moving %s via %s from "
        L"(%ld,%ld,%ld,%ld) to (%ld,%ld,%ld,%ld) on monitor %d "
        L"kind=%d anchor=%d (%ld,%ld) taskbar=(%ld,%ld,%ld,%ld) "
        L"dpi=%u -> %u sticky=%d",
        className, apiName, requestedRect.left,
        requestedRect.top, requestedRect.right, requestedRect.bottom,
        translatedRect -> left, translatedRect -> top,
        translatedRect -> right, translatedRect -> bottom,
        GetMonitorIndex(targetMonitor), activeFlyoutKind,
        usedAnchor, anchorPoint.x, anchorPoint.y, taskbarRect.left,
        taskbarRect.top, taskbarRect.right, taskbarRect.bottom,
        sourceDpi, targetDpi, usedStickyPlacement
    );

    if (usedStickyPlacement) {
        return true;
    }

    // Only anchored placements are replayed : an anchor-less translation preserves work-area offsets, which is fine for one open but drifts once the popup starts resizing
    if (isOverflowPopup && activeFlyoutKind == kNativeHiddenTray && usedAnchor) {
        StoreStickyPlacement(StickyPopup::Overflow, hWnd, context);
    }

    ShortenActiveFlyoutMonitorContext(kNativeFlyoutMonitorContextAfterPlacementMs, apiName);

    return true;
}

/// Cheap pre-filter for the placement hooks : only window-position changes that actually move or size are worth translating (pure z-order/activation changes are not)
bool ShouldTranslateNativeFlyoutWindowPosition(UINT uFlags) {
    if (uFlags & SWP_HIDEWINDOW) {
        return false;
    }

    if ((uFlags & SWP_NOMOVE) && (uFlags & SWP_NOSIZE)) {
        return false;
    }

    return true;
}

decltype(&ShowWindow) ShowWindow_Original;

BOOL WINAPI ShowWindow_Hook(HWND hWnd, int command) {
    if (command == SW_HIDE && HasStickyPlacement(hWnd)) {
        ClearStickyPlacement(hWnd);
    }

    return ShowWindow_Original(hWnd, command);
}

/// user32 hook : rewrites known flyout popup placement onto the active context's monitor
BOOL WINAPI SetWindowPos_Hook(HWND hWnd, HWND hWndInsertAfter, int X, int Y, int cx, int cy, UINT uFlags) {
    if (IsModUnloading()) {
        return SetWindowPos_Original(hWnd, hWndInsertAfter, X, Y, cx, cy, uFlags);
    }

    if ((uFlags & SWP_HIDEWINDOW) && HasStickyPlacement(hWnd)) {
        ClearStickyPlacement(hWnd);
    }

    if (!ShouldTranslateNativeFlyoutWindowPosition(uFlags) ||
        IsActiveFlyoutRedirectionSuppressed()) {

        return SetWindowPos_Original(hWnd, hWndInsertAfter, X, Y, cx, cy, uFlags);
    }

    // With an armed context every known popup placement is translated. With none, only a cursor-rescue candidate (a fresh, not yet visible open) or a popup with a sticky placement is worth the GetWindowRect below : the translation then arms the rescue context, replays the sticky placement or bails.
    ProxyFlyoutContext context;
    bool hasActiveContext = TryGetActiveProxyFlyoutContext(&context);

    if (
        (hasActiveContext
            ? !IsNativeFlyoutPopupWindow(hWnd, context.kind, nullptr, 0)
            : !IsCursorRescueCandidateWindow(hWnd, nullptr))
        && !HasStickyPlacement(hWnd)
    ) {
        return SetWindowPos_Original(hWnd, hWndInsertAfter, X, Y, cx, cy, uFlags);
    }

    RECT currentRect = {};
    GetWindowRect(hWnd, &currentRect);

    LONG width = (uFlags & SWP_NOSIZE) ? currentRect.right - currentRect.left : cx;
    LONG height = (uFlags & SWP_NOSIZE) ? currentRect.bottom - currentRect.top : cy;
    RECT requestedRect = {
        (uFlags & SWP_NOMOVE) ? currentRect.left : X,
        (uFlags & SWP_NOMOVE) ? currentRect.top : Y,
        ((uFlags & SWP_NOMOVE) ? currentRect.left : X) + width,
        ((uFlags & SWP_NOMOVE) ? currentRect.top : Y) + height,
    };
    RECT translatedRect = {};

    if (TranslateNativeFlyoutRectToActiveMonitor(hWnd, requestedRect, &translatedRect, L"SetWindowPos", (uFlags & SWP_NOSIZE) != 0)) {
        uFlags &= ~SWP_NOMOVE;

        if (translatedRect.right - translatedRect.left != width || translatedRect.bottom - translatedRect.top != height) {
            uFlags &= ~SWP_NOSIZE;
        }

        X = translatedRect.left;
        Y = translatedRect.top;
        cx = translatedRect.right - translatedRect.left;
        cy = translatedRect.bottom - translatedRect.top;
    }

    return SetWindowPos_Original(hWnd, hWndInsertAfter, X, Y, cx, cy, uFlags);
}

/// user32 hook : rewrites known flyout popup placement onto the active context's monitor
BOOL WINAPI MoveWindow_Hook(HWND hWnd, int X, int Y, int nWidth, int nHeight, BOOL bRepaint) {
    if (IsModUnloading()) {
        return MoveWindow_Original(hWnd, X, Y, nWidth, nHeight, bRepaint);
    }

    RECT requestedRect = {X, Y, X + nWidth, Y + nHeight};
    RECT translatedRect = {};

    if (TranslateNativeFlyoutRectToActiveMonitor(hWnd, requestedRect, &translatedRect, L"MoveWindow")) {
        X = translatedRect.left;
        Y = translatedRect.top;
        nWidth = translatedRect.right - translatedRect.left;
        nHeight = translatedRect.bottom - translatedRect.top;
    }

    return MoveWindow_Original(hWnd, X, Y, nWidth, nHeight, bRepaint);
}

/// user32 hook : rewrites known flyout popup placement onto the active context's monitor
BOOL WINAPI SetWindowPlacement_Hook(HWND hWnd, const WINDOWPLACEMENT* lpwndpl) {
    if (IsModUnloading()) {
        return SetWindowPlacement_Original(hWnd, lpwndpl);
    }

    if (!lpwndpl) {
        return SetWindowPlacement_Original(hWnd, lpwndpl);
    }

    if (lpwndpl -> showCmd == SW_HIDE) {
        ClearStickyPlacement(hWnd);
        return SetWindowPlacement_Original(hWnd, lpwndpl);
    }

    if (!IsNativeFlyoutPopupWindow(hWnd, kNativeControlCenter, nullptr, 0)) {
        return SetWindowPlacement_Original(hWnd, lpwndpl);
    }

    WINDOWPLACEMENT placement = *lpwndpl;
    RECT translatedRect = {};

    RECT requested = placement.rcNormalPosition;
    bool workspaceCoordinates = !(GetWindowLongPtrW(hWnd, GWL_EXSTYLE) & WS_EX_TOOLWINDOW) && !(GetWindowLongPtrW(hWnd, GWL_STYLE) & WS_CHILD);

    if (workspaceCoordinates) {
        MONITORINFO source{sizeof(source)};

        if (!GetMonitorInfoW(GetActualMonitorFromRect(&requested, MONITOR_DEFAULTTONEAREST), &source)) {
            return SetWindowPlacement_Original(hWnd, lpwndpl);
        }

        OffsetRect(&requested, source.rcWork.left - source.rcMonitor.left, source.rcWork.top - source.rcMonitor.top);
    }

    if (TranslateNativeFlyoutRectToActiveMonitor(hWnd, requested, &translatedRect, L"SetWindowPlacement")) {
        if (workspaceCoordinates) {
            MONITORINFO target{sizeof(target)};

            if (!GetMonitorInfoW(GetActualMonitorFromRect(&translatedRect, MONITOR_DEFAULTTONEAREST), &target)) {
                return SetWindowPlacement_Original(hWnd, lpwndpl);
            }

            OffsetRect(&translatedRect, target.rcMonitor.left - target.rcWork.left, target.rcMonitor.top - target.rcWork.top);
        }

        placement.rcNormalPosition = translatedRect;

        return SetWindowPlacement_Original(hWnd, &placement);
    }

    return SetWindowPlacement_Original(hWnd, lpwndpl);
}

/// user32 hook : rewrites known flyout popup placement onto the active context's monitor
HDWP WINAPI DeferWindowPos_Hook(HDWP hWinPosInfo, HWND hWnd, HWND hWndInsertAfter, int x, int y, int cx, int cy, UINT uFlags) {
    if (IsModUnloading()) {
        return DeferWindowPos_Original(hWinPosInfo, hWnd, hWndInsertAfter, x, y, cx, cy, uFlags);
    }

    if ((uFlags & SWP_HIDEWINDOW) && HasStickyPlacement(hWnd)) {
        ClearStickyPlacement(hWnd);
    }

    if (!ShouldTranslateNativeFlyoutWindowPosition(uFlags) ||
        IsActiveFlyoutRedirectionSuppressed()) {

        return DeferWindowPos_Original(hWinPosInfo, hWnd, hWndInsertAfter, x, y, cx, cy, uFlags);
    }

    // Same gate as SetWindowPos : armed contexts translate known popups, unarmed placements only proceed for cursor-rescue candidates and visible sticky placements
    ProxyFlyoutContext context;
    bool hasActiveContext = TryGetActiveProxyFlyoutContext(&context);

    if (
        (hasActiveContext
            ? !IsNativeFlyoutPopupWindow(hWnd, context.kind, nullptr, 0)
            : !IsCursorRescueCandidateWindow(hWnd, nullptr))
        && !HasStickyPlacement(hWnd)
    ) {
        return DeferWindowPos_Original(hWinPosInfo, hWnd, hWndInsertAfter, x, y, cx, cy, uFlags);
    }

    RECT currentRect = {};
    GetWindowRect(hWnd, &currentRect);

    LONG width = (uFlags & SWP_NOSIZE) ? currentRect.right - currentRect.left : cx;
    LONG height = (uFlags & SWP_NOSIZE) ? currentRect.bottom - currentRect.top : cy;
    RECT requestedRect = {
        (uFlags & SWP_NOMOVE) ? currentRect.left : x,
        (uFlags & SWP_NOMOVE) ? currentRect.top : y,
        ((uFlags & SWP_NOMOVE) ? currentRect.left : x) + width,
        ((uFlags & SWP_NOMOVE) ? currentRect.top : y) + height,
    };
    RECT translatedRect = {};

    if (TranslateNativeFlyoutRectToActiveMonitor(hWnd, requestedRect, &translatedRect, L"DeferWindowPos", (uFlags & SWP_NOSIZE) != 0)) {
        uFlags &= ~SWP_NOMOVE;

        if (translatedRect.right - translatedRect.left != width || translatedRect.bottom - translatedRect.top != height) {
            uFlags &= ~SWP_NOSIZE;
        }

        x = translatedRect.left;
        y = translatedRect.top;
        cx = translatedRect.right - translatedRect.left;
        cy = translatedRect.bottom - translatedRect.top;
    }

    return DeferWindowPos_Original(hWinPosInfo, hWnd, hWndInsertAfter, x, y, cx, cy, uFlags);
}

/// user32 hook : while a known flyout context is active, reports the context's display as the primary device, so display-enumeration-based placement (ShellHost flyouts) follows the clicked monitor
BOOL WINAPI EnumDisplayDevicesW_Hook(LPCWSTR deviceName, DWORD deviceIndex, PDISPLAY_DEVICEW displayDevice, DWORD flags) {
    BOOL result = EnumDisplayDevicesW_Original(deviceName, deviceIndex, displayDevice, flags);

    if (!result || !displayDevice || deviceName || IsModUnloading()) {
        return result;
    }

    // Only spoof the primary display while a known tray/control-center flyout is being opened. Earlier versions also spoofed it during secondary tray initialization, which fed the primary-like host hijack removed in 1.0.7.
    ProxyFlyoutContext context;

    if (!TryGetActiveProxyFlyoutContext(&context) || !IsKnownFlyoutKind(context.kind)) {
        return result;
    }

    // While redirection is suppressed (the mod is applying/restoring taskbar XAML), spoofed queries fall back to the real-tray target monitor instead of the armed flyout monitor
    HMONITOR monitor = IsActiveFlyoutRedirectionSuppressed()
        ? GetRealPrimaryTrayTargetMonitor()
        : context.monitor;

    if (!monitor) {
        return result;
    }

    MONITORINFOEX monitorInfo = {};
    monitorInfo.cbSize = sizeof(monitorInfo);

    if (!GetMonitorInfoW(monitor, &monitorInfo)) {
        return result;
    }

    if (wcscmp(displayDevice -> DeviceName, monitorInfo.szDevice) == 0) {
        Wh_Log(
            L"%s marking %s as primary display",
            TargetProcessToString(g_targetProcess),
            displayDevice -> DeviceName
        );

        displayDevice -> StateFlags |= DISPLAY_DEVICE_PRIMARY_DEVICE;
    } else {
        displayDevice -> StateFlags &= ~DISPLAY_DEVICE_PRIMARY_DEVICE;
    }

    return result;
}

/// Sends Explorer's internal display-change message (0x5B8, handled by CTray::_HandleDisplayChange) so TrayUI::_SetStuckMonitor re-runs after a settings change or restore
void NotifyTaskbarDisplayChange(HWND taskbarWnd) {
    if (!taskbarWnd) {
        return;
    }

    Wh_Log(L"notifying taskbar display change");

    // Handled by CTray::_HandleDisplayChange, this makes Explorer re-run TrayUI::_SetStuckMonitor after settings change
    SendMessageTimeout(taskbarWnd, 0x5B8, 0, 0, SMTO_ABORTIFHUNG, 2000, nullptr);
}

/// Window class name, empty on failure
std::wstring GetWindowClassName(HWND hWnd) {
    wchar_t className[64] = {};

    if (!GetClassNameW(hWnd, className, ARRAYSIZE(className))) {
        return L"<unknown>";
    }

    return className;
}

/// Display device name (\\.\DISPLAYn) of the monitor hosting a window, for logs
std::wstring GetMonitorDeviceName(HWND hWnd) {
    HMONITOR monitor = MonitorFromWindow(hWnd, MONITOR_DEFAULTTONEAREST);

    if (!monitor) {
        return L"<none>";
    }

    MONITORINFOEX monitorInfo = {};
    monitorInfo.cbSize = sizeof(monitorInfo);

    if (!GetMonitorInfoW(monitor, &monitorInfo)) {
        return L"<unknown>";
    }

    return monitorInfo.szDevice;
}

/// Visual-tree child count, 0 on failure
int GetVisualChildCount(FrameworkElement element) {
    try {
        return Media::VisualTreeHelper::GetChildrenCount(element);
    } catch (...) {
        return -1;
    }
}

/// UpdateLayout that swallows XAML exceptions (layout can fail transiently during startup)
void UpdateLayoutBestEffort(FrameworkElement element, PCWSTR debugName) {
    try {
        element.UpdateLayout();
    } catch (...) {
            Wh_Log(L"failed to update layout for %s", debugName);
    }
}

/// Verbose log line describing a taskbar window : class, monitor number, display device and rectangle
void LogTaskbarWindow(HWND hWnd, PCWSTR stage) {
    RECT rect = {};
    GetWindowRect(hWnd, &rect);

    Wh_Log(
        L"%s hwnd=0x%p class=%s monitor=%d device=%s "
        L"rect=(%ld,%ld)-(%ld,%ld)",
        stage, hWnd, GetWindowClassName(hWnd).c_str(),
        GetMonitorIndexForWindow(hWnd), GetMonitorDeviceName(hWnd).c_str(),
        rect.left, rect.top, rect.right, rect.bottom
    );
}

/// Verbose log line describing a XAML element : class, name, visibility, opacity, hit-testability, size and child count
void LogElementState(FrameworkElement element, PCWSTR label) {
    if (!element) {
        Wh_Log(L"element %s missing", label);

        return;
    }

    try {
        auto name = element.Name();
        auto className = winrt::get_class_name(element);
        Wh_Log(
            L"element %s class=%s name=%s "
            L"visibility=%s opacity=%.2f hitTest=%d actual=%.1fx%.1f "
            L"children=%d",
            label, className.c_str(), name.c_str(),
            VisibilityToString(element.Visibility()), element.Opacity(),
            element.IsHitTestVisible(), element.ActualWidth(),
            element.ActualHeight(), GetVisualChildCount(element)
        );
    } catch (...) {
        Wh_Log(L"failed to inspect element %s", label);
    }
}

/// Raw ABI pointer of a WinRT object (nullptr-safe), used for identity comparison and logging
void* InspectableAbi(winrt::Windows::Foundation::IInspectable object) {
    return object ? winrt::get_abi(object) : nullptr;
}

/// True when the object is a XAML UIElement (UI content must not be shared between islands, unlike plain view-model objects)
bool IsXamlUiElement(winrt::Windows::Foundation::IInspectable object) {
    if (!object) {
        return false;
    }

    return static_cast<bool>(object.try_as<UIElement>());
}

/// True when the cache holds anything worth sharing
bool HasAnyBinding(const CachedXamlBinding& binding) {
    return binding.dataContext || binding.itemsSource || binding.content;
}

/// Remember only properties this mod actually writes. Weak element references let rebuilt templates go away, the saved local values/bindings are released on the taskbar thread.
struct TrayPropertyChange {
    winrt::weak_ref<DependencyObject> element;
    DependencyProperty property{nullptr};
    winrt::Windows::Foundation::IInspectable originalValue{nullptr};
    Data::Binding originalBinding{nullptr};
    winrt::Windows::Foundation::IInspectable appliedValue{nullptr};
    Data::Binding appliedBinding{nullptr};
};

std::vector<TrayPropertyChange>& g_trayPropertyChanges = *new std::vector<TrayPropertyChange>();

Data::Binding GetTrayPropertyBinding(DependencyObject const& element, DependencyProperty const& property) {
    auto frameworkElement = element.try_as<FrameworkElement>();
    auto expression = frameworkElement ? frameworkElement.GetBindingExpression(property) : nullptr;

    return expression ? expression.ParentBinding() : nullptr;
}

/// Captures the value before its first write, retaining the latest write for an ownership check at restore time
template <typename Writer>
void WriteTrayProperty(DependencyObject const& element, DependencyProperty const& property, Writer writer) {
    auto& changes = g_trayPropertyChanges;
    std::erase_if(changes, [](TrayPropertyChange const& change) {
        return !change.element.get();
    });

    auto findChange = [&] {
        return std::find_if(changes.begin(), changes.end(), [&](TrayPropertyChange const& change) {
            return change.element.get() == element && change.property == property;
        });
    };

    if (findChange() == changes.end()) {
        auto originalValue = element.ReadLocalValue(property);

        // ReadLocalValue can return an internal TemplateBinding expression that SetValue cannot accept as a property value. Keep the unset marker, otherwise save the resolved value without animation overrides, ordinary bindings are restored separately.
        if (originalValue != DependencyProperty::UnsetValue()) {
            originalValue = element.GetAnimationBaseValue(property);
        }

        changes.push_back({winrt::make_weak(element), property, originalValue, GetTrayPropertyBinding(element, property)});
    }

    writer();
    auto appliedValue = element.ReadLocalValue(property);
    auto appliedBinding = GetTrayPropertyBinding(element, property);

    // XAML callbacks can append or prune records during the write. Re-find this entry instead of retaining an index or iterator across it.
    if (auto it = findChange(); it != changes.end()) {
        it->appliedValue = std::move(appliedValue);
        it->appliedBinding = std::move(appliedBinding);
    }
}

template <typename Value>
void SetTrayProperty(DependencyObject const& element, DependencyProperty const& property, Value const& value) {
    WriteTrayProperty(element, property, [&] {
        element.SetValue(property, winrt::box_value(value));
    });
}

/// XAML can box a scalar afresh on each read. Compare values for the scalar properties we write and identity for bindings and shared objects.
bool SameTrayPropertyValue(winrt::Windows::Foundation::IInspectable const& left, winrt::Windows::Foundation::IInspectable const& right) {
    if (left == right) {
        return true;
    }

    if (!left || !right) {
        return false;
    }

    auto leftVisibility = left.try_as<winrt::Windows::Foundation::IReference<Visibility>>();
    auto rightVisibility = right.try_as<winrt::Windows::Foundation::IReference<Visibility>>();

    if (leftVisibility && rightVisibility) {
        return leftVisibility.Value() == rightVisibility.Value();
    }

    auto leftValue = left.try_as<winrt::Windows::Foundation::IPropertyValue>();
    auto rightValue = right.try_as<winrt::Windows::Foundation::IPropertyValue>();

    if (!leftValue || !rightValue || leftValue.Type() != rightValue.Type()) {
        return false;
    }

    using winrt::Windows::Foundation::PropertyType;
    switch (leftValue.Type()) {
        case PropertyType::Boolean:
            return leftValue.GetBoolean() == rightValue.GetBoolean();
        case PropertyType::Int32:
            return leftValue.GetInt32() == rightValue.GetInt32();
        case PropertyType::Double: {
            double a = leftValue.GetDouble();
            double b = rightValue.GetDouble();
            return a == b || (std::isnan(a) && std::isnan(b));
        }
        default:
            return false;
    }
}

/// Restores bindings/local values instead of pinning guessed native defaults. A property changed subsequently by Windows or another mod is left alone.
void RestoreTrayProperties() {
    auto changes = std::move(g_trayPropertyChanges);
    g_trayPropertyChanges.clear();

    for (auto it = changes.rbegin(); it != changes.rend(); ++it) {
        try {
            auto element = it->element.get();

            if (!element) {
                continue;
            }

            auto binding = GetTrayPropertyBinding(element, it->property);

            if (binding != it->appliedBinding || (!binding && !SameTrayPropertyValue(element.ReadLocalValue(it->property), it->appliedValue))) {
                continue;
            }

            if (it->originalBinding) {
                element.as<FrameworkElement>().SetBinding(it->property, it->originalBinding);
            } else if (it->originalValue == DependencyProperty::UnsetValue()) {
                element.ClearValue(it->property);
            } else {
                element.SetValue(it->property, it->originalValue);
            }
        } catch (...) {
            Wh_Log(L"failed to restore a modified tray property");
        }
    }
}

/// Caches the element's DataContext/ItemsSource/Content when present and different from what is already cached
/// @return true when the cache changed
bool CaptureBindingIfPresent(FrameworkElement element, CachedXamlBinding& binding, bool includeItemsSource, bool includeContent) {
    bool changed = false;

    auto dataContext = element.DataContext();

    if (dataContext && InspectableAbi(dataContext) != InspectableAbi(binding.dataContext)) {
        binding.dataContext = dataContext;
        changed = true;
    }

    if (includeItemsSource) {
        auto itemsControl = element.try_as<Controls::ItemsControl>();
        winrt::Windows::Foundation::IInspectable itemsSource = itemsControl ? itemsControl.ItemsSource() : nullptr;

        if (itemsSource && InspectableAbi(itemsSource) != InspectableAbi(binding.itemsSource)) {
            binding.itemsSource = itemsSource;
            changed = true;
        }
    }

    if (includeContent) {
        auto contentControl = element.try_as<Controls::ContentControl>();
        winrt::Windows::Foundation::IInspectable content = contentControl ? contentControl.Content() : nullptr;

        if (content && !IsXamlUiElement(content) && InspectableAbi(content) != InspectableAbi(binding.content)) {
            binding.content = content;
            changed = true;
        }
    }

    return changed;
}

/// The binding bridge that populates copied tray surfaces. The real tray owner's element acts as the source and only gets its bindings cached, every other taskbar's matching element receives the cached DataContext/ItemsSource/Content so it renders the singleton content. UI-element content is never shared (a UIElement cannot live in two trees). The caller batches the layout update.
/// @return true when a binding was actually applied to this element
bool SharePrimaryElementBindingIfUseful(FrameworkElement element, HWND taskbarWnd, PCWSTR debugName, CachedXamlBinding& binding, bool useThisElementAsSource, bool includeItemsSource, bool includeContent) {
    if (!element) {
        return false;
    }

    try {
        auto dataContext = element.DataContext();
        auto itemsControl = element.try_as<Controls::ItemsControl>();
        winrt::Windows::Foundation::IInspectable itemsSource = itemsControl ? itemsControl.ItemsSource() : nullptr;
        auto contentControl = element.try_as<Controls::ContentControl>();
        winrt::Windows::Foundation::IInspectable content = contentControl ? contentControl.Content() : nullptr;

        Wh_Log(
            L"%s binding monitor=%d width=%.1f "
            L"source=%d dataContext=0x%p itemsControl=%d "
            L"itemsSource=0x%p contentControl=%d content=0x%p "
            L"contentIsUiElement=%d savedDataContext=0x%p "
            L"savedItemsSource=0x%p savedContent=0x%p",
            debugName, GetMonitorIndexForWindow(taskbarWnd),
            element.ActualWidth(),
            useThisElementAsSource,
            InspectableAbi(dataContext), !!itemsControl,
            InspectableAbi(itemsSource), !!contentControl,
            InspectableAbi(content), IsXamlUiElement(content),
            InspectableAbi(binding.dataContext),
            InspectableAbi(binding.itemsSource),
            InspectableAbi(binding.content)
        );

        if (useThisElementAsSource) {
            if (CaptureBindingIfPresent(element, binding, includeItemsSource, includeContent)) {
                Wh_Log(L"cached primary %s binding", debugName);
            }

            return false;
        }

        if (!HasAnyBinding(binding)) {
            return false;
        }

        bool changed = false;

        if (binding.dataContext && InspectableAbi(dataContext) != InspectableAbi(binding.dataContext)) {
            SetTrayProperty(element, FrameworkElement::DataContextProperty(), binding.dataContext);
            changed = true;
        }

        if (includeItemsSource && itemsControl && binding.itemsSource && InspectableAbi(itemsSource) != InspectableAbi(binding.itemsSource)) {
            SetTrayProperty(itemsControl, Controls::ItemsControl::ItemsSourceProperty(), binding.itemsSource);
            changed = true;
        }

        if (includeContent && contentControl && binding.content && !IsXamlUiElement(binding.content) && InspectableAbi(content) != InspectableAbi(binding.content)) {
            SetTrayProperty(contentControl, Controls::ContentControl::ContentProperty(), binding.content);
            changed = true;
        }

        if (changed) {
            Wh_Log(L"applied primary %s binding to monitor %d", debugName, GetMonitorIndexForWindow(taskbarWnd));
            LogElementState(element, debugName);
        }

        return changed;
    } catch (...) {
        Wh_Log(L"failed to share %s binding", debugName);

        return false;
    }
}

/// Bounded recursive XAML tree dump, emitted only with the treeDump setting. Windhawk's per-mod log toggle still controls whether Wh_Log emits anything.
void DumpElementTree(FrameworkElement element, const std::wstring& label, int depth, int maxDepth) {
    if (!GetSettings().enableTreeDump || !element) {
        return;
    }

    int childCount = GetVisualChildCount(element);
    Wh_Log(L"tree %s depth=%d children=%d", label.c_str(), depth, childCount);

    if (childCount <= 0) {
        return;
    }

    constexpr int kMaxChildrenToDump = 32;
    int childrenToDump = childCount < kMaxChildrenToDump ? childCount : kMaxChildrenToDump;

    for (int i = 0; i < childrenToDump; i++) {
        try {
            auto child = Media::VisualTreeHelper::GetChild(element, i).try_as<FrameworkElement>();

            if (!child) {
                Wh_Log(L"tree %s[%d] is not a FrameworkElement", label.c_str(), i);

                continue;
            }

            auto name = child.Name();
            auto className = winrt::get_class_name(child);
            Wh_Log(
                L"tree %s[%d] class=%s name=%s "
                L"visibility=%s opacity=%.2f hitTest=%d actual=%.1fx%.1f "
                L"children=%d",
                label.c_str(), i, className.c_str(), name.c_str(),
                VisibilityToString(child.Visibility()), child.Opacity(),
                child.IsHitTestVisible(), child.ActualWidth(),
                child.ActualHeight(), GetVisualChildCount(child)
            );

            if (depth < maxDepth) {
                DumpElementTree(child, label + L"/" + std::to_wstring(i), depth + 1, maxDepth);
            }
        } catch (...) {
            Wh_Log(L"failed to inspect tree %s[%d]", label.c_str(), i);
        }
    }

    if (childCount > kMaxChildrenToDump) {
        Wh_Log(L"tree %s truncated after %d of %d children", label.c_str(), kMaxChildrenToDump, childCount);
    }
}

/// Tree-dump entry point for one element's children
void DumpElementChildren(FrameworkElement element, PCWSTR label) {
    DumpElementTree(element, label, 0, 2);
}

/// Forces Visible on every descendant down to maxDepth (read-compare-write so steady-state passes dirty nothing) and logs each one under verbose logging. Used on the hidden-icons stack, whose inner chevron content Windows collapses on secondary taskbars.
/// @return true when any descendant property actually changed
bool ForceVisibleDescendants(FrameworkElement element, const std::wstring& label, int depth, int maxDepth) {
    if (!element || depth > maxDepth) {
        return false;
    }

    int childCount = GetVisualChildCount(element);

    if (childCount <= 0) {
        return false;
    }

    constexpr int kMaxChildrenToVisit = 16;

    int childrenToVisit = childCount < kMaxChildrenToVisit ? childCount : kMaxChildrenToVisit;
    bool changed = false;

    for (int i = 0; i < childrenToVisit; i++) {
        try {
            auto child = Media::VisualTreeHelper::GetChild(element, i) .try_as<FrameworkElement>();

            if (!child) {
                continue;
            }

            std::wstring childLabel = label + L"/" + std::to_wstring(i);
            auto name = child.Name();
            auto className = winrt::get_class_name(child);

            Wh_Log(
                L"hidden-stack child %s "
                L"class=%s name=%s visibility=%s opacity=%.2f "
                L"hitTest=%d actual=%.1fx%.1f children=%d",
                childLabel.c_str(), className.c_str(), name.c_str(),
                VisibilityToString(child.Visibility()), child.Opacity(),
                child.IsHitTestVisible(), child.ActualWidth(),
                child.ActualHeight(), GetVisualChildCount(child)
            );

            if (child.Visibility() != Visibility::Visible) {
                SetTrayProperty(child, UIElement::VisibilityProperty(), Visibility::Visible);
                changed = true;
            }

            if (child.Opacity() != 1.0) {
                SetTrayProperty(child, UIElement::OpacityProperty(), 1.0);
                changed = true;
            }

            if (!child.IsHitTestVisible()) {
                SetTrayProperty(child, UIElement::IsHitTestVisibleProperty(), true);
                changed = true;
            }

            changed |= ForceVisibleDescendants(child, childLabel, depth + 1, maxDepth);
        } catch (...) {
            Wh_Log(L"failed to force hidden-stack child %s/%d", label.c_str(), i);
        }
    }

    return changed;
}

/// Visits the direct FrameworkElement children until the callback returns true
/// @return the matched child or nullptr
FrameworkElement EnumChildElements(FrameworkElement element, const std::function<bool(FrameworkElement)>& enumCallback) {
    int childCount = Media::VisualTreeHelper::GetChildrenCount(element);

    for (int i = 0; i < childCount; i++) {
        auto child = Media::VisualTreeHelper::GetChild(element, i).try_as<FrameworkElement>();

        if (!child) {
            continue;
        }

        if (enumCallback(child)) {
            return child;
        }
    }

    return nullptr;
}

/// First FrameworkElement child or nullptr
FrameworkElement FirstChildElement(FrameworkElement element) {
    if (!element) {
        return nullptr;
    }

    try {
        int childCount = Media::VisualTreeHelper::GetChildrenCount(element);

        if (childCount <= 0) {
            return nullptr;
        }

        return Media::VisualTreeHelper::GetChild(element, 0).try_as<FrameworkElement>();
    } catch (...) {
        return nullptr;
    }
}

/// Direct child lookup by x:Name
FrameworkElement FindChildByName(FrameworkElement element, PCWSTR name) {
    return EnumChildElements(element, [name](FrameworkElement child) {
        return child.Name() == name;
    });
}

/// Direct child lookup by runtime class name
FrameworkElement FindChildByClassName(FrameworkElement element, PCWSTR className) {
    return EnumChildElements(element, [className](FrameworkElement child) {
        return winrt::get_class_name(child) == className;
    });
}

/// Depth-first descendant lookup by runtime class name, bounded by maxDepth
FrameworkElement FindDescendantByClassName(FrameworkElement element, PCWSTR className, int maxDepth = 6) {
    if (!element || maxDepth < 0) {
        return nullptr;
    }

    try {
        int childCount = Media::VisualTreeHelper::GetChildrenCount(element);

        for (int i = 0; i < childCount; i++) {
            auto child = Media::VisualTreeHelper::GetChild(element, i).try_as<FrameworkElement>();

            if (!child) {
                continue;
            }

            if (winrt::get_class_name(child) == className) {
                return child;
            }

            if (FrameworkElement descendant = FindDescendantByClassName(child, className, maxDepth - 1)) {
                return descendant;
            }
        }
    } catch (...) {
        Wh_Log(L"failed to find descendant class %s", className);
    }

    return nullptr;
}

/// Resolves the tray in legacy islands, repeater content slots and visually wrapped layouts
FrameworkElement ResolveSystemTrayFrame(FrameworkElement root) {
    constexpr auto trayClass = L"SystemTray.SystemTrayFrame";

    if (!root || winrt::get_class_name(root) == trayClass) {
        return root;
    }

    if (auto direct = FindChildByClassName(root, trayClass)) {
        return direct;
    }

    auto grid = FindChildByName(root, L"RootGrid");
    auto repeater = grid ? FindChildByName(grid, L"TaskbarFrameRepeater") : nullptr;

    if (repeater) {
        FrameworkElement tray = nullptr;
        EnumChildElements(repeater, [&](FrameworkElement item) {
            auto slot = item.try_as<Controls::ContentControl>();
            auto content = slot ? slot.Content().try_as<FrameworkElement>() : nullptr;

            if (content && winrt::get_class_name(content) == trayClass) {
                tray = content;

                return true;
            }

            return false;
        });

        if (tray) {
            return tray;
        }
    }

    return FindDescendantByClassName(root, trayClass, 12);
}

/// The SystemTrayFrameGrid children, in template order : NotifyIconStack, NotificationAreaIcons, MainStack, NonActivatableStack, SecondaryClockStack, ControlCenterButton, NotificationCenterButton, ShowDesktopStack. The container is a Grid with one Auto column per child in the classic template and a horizontal StackPanel in the newer one.
struct TrayElementsView {
    FrameworkElement systemTrayFrame = nullptr;
    FrameworkElement systemTrayFrameGrid = nullptr;
    FrameworkElement notifyIconStack = nullptr;
    FrameworkElement notificationAreaIcons = nullptr;
    FrameworkElement mainStack = nullptr;
    FrameworkElement nonActivatableStack = nullptr;
    FrameworkElement secondaryClockStack = nullptr;
    FrameworkElement controlCenterButton = nullptr;
    FrameworkElement notificationCenterButton = nullptr;
};

/// Single-pass lookup of every tray element the apply/restore passes touch : XamlRoot content -> SystemTrayFrame -> SystemTrayFrameGrid, then one walk over the grid children instead of one full child walk per element name
bool CollectTrayElements(XamlRoot xamlRoot, HWND taskbarWnd, TrayElementsView* view, PCWSTR context) {
    FrameworkElement content = xamlRoot.Content().try_as<FrameworkElement>();

    if (!content) {
        Wh_Log(L"XamlRoot content is not FrameworkElement (%s)", context);

        return false;
    }

    view -> systemTrayFrame = ResolveSystemTrayFrame(content);

    if (!view -> systemTrayFrame) {
        Wh_Log(L"SystemTrayFrame not found for monitor %d (%s), root class=%s name=%s", GetMonitorIndexForWindow(taskbarWnd), context, winrt::get_class_name(content).c_str(), content.Name().c_str());

        if (GetSettings().enableTreeDump && wcscmp(context, L"layout refresh") != 0) {
            DumpElementTree(content, L"XamlRoot", 0, 6);
        }

        return false;
    }

    view -> systemTrayFrameGrid = FindChildByName(view -> systemTrayFrame, L"SystemTrayFrameGrid");

    if (!view -> systemTrayFrameGrid) {
        Wh_Log(L"SystemTrayFrameGrid not found (%s)", context);

        if (GetSettings().enableTreeDump && wcscmp(context, L"layout refresh") != 0) {
            DumpElementChildren(view -> systemTrayFrame, L"SystemTrayFrame");
        }

        return false;
    }

    EnumChildElements(view -> systemTrayFrameGrid, [view](FrameworkElement child) {
        auto name = child.Name();

        if (name == L"NotifyIconStack") {
            view -> notifyIconStack = child;
        } else if (name == L"NotificationAreaIcons") {
            view -> notificationAreaIcons = child;
        } else if (name == L"MainStack") {
            view -> mainStack = child;
        } else if (name == L"NonActivatableStack") {
            view -> nonActivatableStack = child;
        } else if (name == L"SecondaryClockStack") {
            view -> secondaryClockStack = child;
        } else if (name == L"ControlCenterButton") {
            view -> controlCenterButton = child;
        } else if (name == L"NotificationCenterButton") {
            view -> notificationCenterButton = child;
        }

        return false;
    });

    return true;
}

/// Clears an explicit Width back to NaN (auto-size) only when one is set. Unconditionally writing NaN over NaN looks like a change to the property system (NaN != NaN) and dirtied layout on every pass.
/// @return true when an explicit width was actually cleared
bool ResetExplicitWidth(FrameworkElement element) {
    double width = element.Width();

    if (width == width) {
        SetTrayProperty(element, FrameworkElement::WidthProperty(), std::numeric_limits<double>::quiet_NaN());

        return true;
    }

    return false;
}

/// Makes an element Visible, fully opaque and hit-testable. Every property is read-compare-write so a steady-state apply pass dirties nothing and the caller can batch a single layout update.
/// @return true when any property actually changed (false for missing elements and errors too, callers accumulate this for the batched layout decision)
bool ForceVisible(FrameworkElement element, PCWSTR debugName, bool resetExplicitWidth = true) {
    if (!element) {
        Wh_Log(L"%s missing, can't force visible", debugName);

        return false;
    }

    LogElementState(element, debugName);

    try {
        bool changed = false;

        if (element.Visibility() != Visibility::Visible) {
            SetTrayProperty(element, UIElement::VisibilityProperty(), Visibility::Visible);
            changed = true;
        }

        if (element.Opacity() != 1.0) {
            SetTrayProperty(element, UIElement::OpacityProperty(), 1.0);
            changed = true;
        }

        if (!element.IsHitTestVisible()) {
            SetTrayProperty(element, UIElement::IsHitTestVisibleProperty(), true);
            changed = true;
        }

        if (resetExplicitWidth) {
            changed |= ResetExplicitWidth(element);
        }

        if (changed) {
            Wh_Log(L"made %s visible", debugName);
            LogElementState(element, debugName);
        }

        return changed;
    } catch (...) {
        Wh_Log(L"failed to update %s", debugName);

        return false;
    }
}

/// Shows or collapses an element (collapsing also disables hit-testing so the dead surface cannot swallow clicks). Read-compare-write like ForceVisible, the caller batches the layout update.
/// @return true when any property actually changed
bool SetElementVisibility(FrameworkElement element, PCWSTR debugName, bool visible) {
    if (!element) {
        Wh_Log(L"%s missing, can't set visibility", debugName);

        return false;
    }

    LogElementState(element, debugName);

    try {
        bool changed = false;
        Visibility targetVisibility = visible ? Visibility::Visible : Visibility::Collapsed;

        if (element.Visibility() != targetVisibility) {
            SetTrayProperty(element, UIElement::VisibilityProperty(), targetVisibility);
            changed = true;
        }

        if (element.Opacity() != 1.0) {
            SetTrayProperty(element, UIElement::OpacityProperty(), 1.0);
            changed = true;
        }

        if (element.IsHitTestVisible() != visible) {
            SetTrayProperty(element, UIElement::IsHitTestVisibleProperty(), visible);
            changed = true;
        }

        if (visible) {
            changed |= ResetExplicitWidth(element);
        } else {
            if (element.MinWidth() != 0.0) {
                SetTrayProperty(element, FrameworkElement::MinWidthProperty(), 0.0);
                changed = true;
            }

            double width = element.Width();

            if (!(width == 0.0)) {
                SetTrayProperty(element, FrameworkElement::WidthProperty(), 0.0);
                changed = true;
            }
        }

        if (changed) {
            Wh_Log(L"made %s %s", debugName, visible ? L"visible" : L"collapsed");
            LogElementState(element, debugName);
        }

        return changed;
    } catch (...) {
        Wh_Log(L"failed to set visibility for %s", debugName);
        return false;
    }
}

/// ForceVisible plus a minimum width, releasing any explicit width so the element auto-sizes to its content. Read-compare-write like ForceVisible, so steady-state passes dirty nothing.
/// @return true when any property actually changed
bool ForceVisibleWithMinWidth(FrameworkElement element, PCWSTR debugName, double minWidth) {
    if (!element) {
        return ForceVisible(element, debugName, false);
    }

    bool changed = ForceVisible(element, debugName, false);

    try {
        if (element.MinWidth() != minWidth) {
            SetTrayProperty(element, FrameworkElement::MinWidthProperty(), minWidth);
            changed = true;
        }

        changed |= ResetExplicitWidth(element);

        if (changed) {
            Wh_Log(L"forced %s minWidth=%.1f", debugName, minWidth);
            LogElementState(element, debugName);
        }

        if (element.ActualWidth() < 4.0) {
            Wh_Log(
                L"%s is still width-collapsed, the "
                L"XAML element exists but Windows didn't populate/layout "
                L"usable content here",
                debugName
            );
        }

        return changed;
    } catch (...) {
        Wh_Log(L"failed to size %s", debugName);

        return changed;
    }
}

/// True when the element carries a local value for the property equal to one of the given numbers. Recognizes the exact pins older versions of the mod wrote, so the cleanup never clears a value Windows or another mod set.
bool HasLocalDoubleValue(FrameworkElement const& element, DependencyProperty const& property, std::initializer_list<double> values) {
    winrt::Windows::Foundation::IInspectable localValue = element.ReadLocalValue(property);

    if (!localValue || localValue == DependencyProperty::UnsetValue()) {
        return false;
    }

    auto boxedValue = localValue.try_as<winrt::Windows::Foundation::IReference<double>>();

    if (!boxedValue) {
        return false;
    }

    double value = boxedValue.Value();

    for (double candidate : values) {
        if (value == candidate) {
            return true;
        }
    }

    return false;
}

constexpr double kLegacyNotificationCenterPinWidth = 78.0;

/// Clears the frame minimum widths versions up to 1.2.2 pinned on SystemTrayFrame/SystemTrayFrameGrid (78 on skipped taskbars, 32 per tray + 96 per control center + 78 on styled ones). The frame auto-sizes to its surfaces and a minimum wider than the content left an empty strip at the right edge, since the right-aligned panel keeps the extra width after its last child.
/// @return true when a pin was released
bool ReleaseLegacyFrameMinWidth(FrameworkElement element, PCWSTR debugName) {
    if (!element) {
        return false;
    }

    try {
        if (!HasLocalDoubleValue(element, FrameworkElement::MinWidthProperty(), {78.0, 110.0, 174.0, 206.0})) {
            return false;
        }

        element.ClearValue(FrameworkElement::MinWidthProperty());
        Wh_Log(L"released legacy %s minWidth pin", debugName);

        return true;
    } catch (...) {
        Wh_Log(L"failed to release legacy %s minWidth pin", debugName);

        return false;
    }
}

/// Releases what versions up to 1.2.2 forced on NotificationCenterButton. The mod no longer touches that button : Windows shows it natively wherever it has content and some builds render the secondary-taskbar clock through SecondaryClockStack instead, leaving this button empty there, so forcing it visible with a 78 px pin produced an empty hoverable box at the right edge.
/// @return true when a pin was released
bool ReleaseLegacyNotificationCenterPins(FrameworkElement element) {
    if (!element) {
        return false;
    }

    try {
        bool pinned = false;

        if (HasLocalDoubleValue(element, FrameworkElement::MinWidthProperty(), {kLegacyNotificationCenterPinWidth})) {
            element.ClearValue(FrameworkElement::MinWidthProperty());
            pinned = true;
        }

        if (HasLocalDoubleValue(element, FrameworkElement::WidthProperty(), {kLegacyNotificationCenterPinWidth})) {
            element.ClearValue(FrameworkElement::WidthProperty());
            pinned = true;
        }

        if (!pinned) {
            return false;
        }

        // An empty button was only on screen because an older version forced it visible
        auto itemsControl = element.try_as<Controls::ItemsControl>();
        uint32_t itemCount = itemsControl ? itemsControl.Items().Size() : 1;

        if (itemCount == 0 && element.Visibility() == Visibility::Visible) {
            element.Visibility(Visibility::Collapsed);
        }

        Wh_Log(L"released legacy NotificationCenterButton pins items=%u", itemCount);

        return true;
    } catch (...) {
        Wh_Log(L"failed to release legacy NotificationCenterButton pins");

        return false;
    }
}

/// Taskbars whose SecondaryClockStack and ControlCenterButton order the mod swapped, so restore passes only undo their own swap. Taskbar thread only.
std::vector<HWND> g_secondaryClockSwappedTaskbars;

/// On builds that draw the secondary-taskbar clock through SecondaryClockStack, that stack sits right before ControlCenterButton in the template, so a copied control center landed on the right of the clock. Swaps the two so copies read like the primary (control center, then clock) and swaps back when the control center stops being managed or the mod unloads. Only the exact template order is touched, so themes that rearrange the tray keep their layout.
/// @return true when the order changed
bool UpdateSecondaryClockOrder(HWND taskbarWnd, TrayElementsView const& view, bool controlCenterFirst) {
    if (!view.systemTrayFrameGrid || !view.secondaryClockStack || !view.controlCenterButton) {
        return false;
    }

    auto swapped = std::find(g_secondaryClockSwappedTaskbars.begin(), g_secondaryClockSwappedTaskbars.end(), taskbarWnd);
    bool swappedByMod = swapped != g_secondaryClockSwappedTaskbars.end();

    if (controlCenterFirst == swappedByMod) {
        return false;
    }

    try {
        // Only reorder around a clock that is actually on screen : a collapsed SecondaryClockStack occupies no room, so there is nothing to fix
        if (controlCenterFirst && (view.secondaryClockStack.Visibility() != Visibility::Visible || view.secondaryClockStack.ActualWidth() < 1.0)) {
            return false;
        }

        bool changed = false;

        if (auto grid = view.systemTrayFrameGrid.try_as<Controls::Grid>()) {
            int clockColumn = Controls::Grid::GetColumn(view.secondaryClockStack);
            int controlCenterColumn = Controls::Grid::GetColumn(view.controlCenterButton);

            if (controlCenterFirst ? clockColumn + 1 == controlCenterColumn : controlCenterColumn + 1 == clockColumn) {
                Controls::Grid::SetColumn(view.controlCenterButton, clockColumn);
                Controls::Grid::SetColumn(view.secondaryClockStack, controlCenterColumn);
                changed = true;
            }
        } else if (auto panel = view.systemTrayFrameGrid.try_as<Controls::Panel>()) {
            auto children = panel.Children();
            uint32_t clockIndex = 0;
            uint32_t controlCenterIndex = 0;

            if (children.IndexOf(view.secondaryClockStack, clockIndex) && children.IndexOf(view.controlCenterButton, controlCenterIndex)) {
                if (controlCenterFirst && clockIndex + 1 == controlCenterIndex) {
                    children.Move(clockIndex, controlCenterIndex);
                    changed = true;
                } else if (!controlCenterFirst && controlCenterIndex + 1 == clockIndex) {
                    children.Move(controlCenterIndex, clockIndex);
                    changed = true;
                }
            }
        }

        if (controlCenterFirst && changed) {
            g_secondaryClockSwappedTaskbars.push_back(taskbarWnd);
        } else if (!controlCenterFirst) {
            g_secondaryClockSwappedTaskbars.erase(swapped);
        }

        if (changed) {
            Wh_Log(
                L"%s control center and secondary clock monitor=%d",
                controlCenterFirst ? L"placed control center before" : L"restored order of",
                GetMonitorIndexForWindow(taskbarWnd)
            );
        }

        return changed;
    } catch (...) {
        Wh_Log(L"failed to reorder the secondary clock");

        return false;
    }
}

/// True for the primary taskbar window class (Shell_TrayWnd)
bool IsPrimaryTaskbarWindow(HWND hWnd) {
    wchar_t className[32] = {};

    return GetClassNameW(hWnd, className, ARRAYSIZE(className)) && _wcsicmp(className, L"Shell_TrayWnd") == 0;
}

/// True for either taskbar window class (Shell_TrayWnd/Shell_SecondaryTrayWnd)
bool IsTaskbarWindow(HWND hWnd) {
    wchar_t className[32] = {};

    return GetClassNameW(hWnd, className, ARRAYSIZE(className)) && (_wcsicmp(className, L"Shell_TrayWnd") == 0 || _wcsicmp(className, L"Shell_SecondaryTrayWnd") == 0);
}

/// Returns the taskbar root window currently under a screen point, if any. During tray icon drags the message target can stay captured by the overflow popup while the pointer is already over a taskbar drop target, so dispatch-time ownership follows the screen point rather than only the message hwnd.
HWND FindTaskbarWindowFromScreenPoint(POINT screenPoint) {
    HWND pointWnd = WindowFromPoint(screenPoint);
    HWND rootWnd = pointWnd ? GetAncestor(pointWnd, GA_ROOT) : nullptr;

    return IsTaskbarWindow(rootWnd) ? rootWnd : nullptr;
}

/// True when this taskbar lives on the monitor that should own the real tray surface. In all-monitors mode that is simply the primary taskbar.
bool IsRealPrimaryTrayTargetWindow(HWND hWnd) {
    HMONITOR targetMonitor = GetRealPrimaryTrayTargetMonitor();

    if (targetMonitor) {
        return GetActualMonitorFromWindow(hWnd, MONITOR_DEFAULTTONEAREST) == targetMonitor;
    }

    return IsPrimaryTaskbarWindow(hWnd);
}

/// True when this taskbar should act as the binding source : it is the real-tray owner and at least one tray reference element exists. Do not gate this on the promoted icon strip's visible width or binding data : when every app icon is hidden in overflow, that element can legitimately be empty while NotifyIconStack still carries the hidden-tray model. Each element still captures only real binding data if present.
bool IsCurrentPrimaryTrayBindingSource(HWND taskbarWnd, FrameworkElement trayReferenceElement) {
    return trayReferenceElement && IsRealPrimaryTrayTargetWindow(taskbarWnd);
}

void UpdateSharedSurfaceContextGestures(FrameworkElement element, HWND taskbarWnd, PCWSTR debugName);

/// Re-attaches an ItemsControl's current ItemsSource in place. Several taskbar XAML interaction states follow the island that most recently attached the singleton source.
bool ReattachItemsControlItemsSource(FrameworkElement element, PCWSTR debugName, PCWSTR reason) {
    try {
        auto itemsControl = element ? element.try_as<Controls::ItemsControl>() : nullptr;
        winrt::Windows::Foundation::IInspectable itemsSource = itemsControl ? itemsControl.ItemsSource() : nullptr;

        if (!itemsSource) {
            return false;
        }

        auto property = Controls::ItemsControl::ItemsSourceProperty();
        auto binding = GetTrayPropertyBinding(itemsControl, property);
        auto localValue = itemsControl.ReadLocalValue(property);
        itemsControl.ItemsSource(nullptr);

        // Preserve ordinary bindings and style values when possible. A TemplateBinding can expose an internal expression through ReadLocalValue, so use the resolved collection for the remaining local-value case.
        if (binding) {
            itemsControl.SetBinding(property, binding);
        } else if (localValue == DependencyProperty::UnsetValue()) {
            itemsControl.ClearValue(property);
        } else {
            itemsControl.ItemsSource(itemsSource);
        }

        // Keep the previous collection if restoring an unbound native value left this previously populated control empty. Ordinary bindings may resolve to null legitimately and are left intact.
        if (!binding && !itemsControl.ItemsSource()) {
            itemsControl.ItemsSource(itemsSource);
            Wh_Log(L"restored %s items source after native value reattachment left it empty (%s)", debugName, reason);
        }

        return true;
    } catch (...) {
        Wh_Log(L"failed to re-attach %s items source (%s)", debugName, reason);

        return false;
    }
}

/// Raw ABI pointer of an ItemsControl's current ItemsSource, nullptr for anything else
void* ItemsSourceAbi(FrameworkElement const& element) {
    try {
        auto itemsControl = element ? element.try_as<Controls::ItemsControl>() : nullptr;

        return itemsControl ? InspectableAbi(itemsControl.ItemsSource()) : nullptr;
    } catch (...) {
        return nullptr;
    }
}

/// The element whose ItemsSource carries a shared menu surface's items : the ControlCenterButton itself or the IconStack list view inside a system icon stack
FrameworkElement GetSharedMenuSurfaceItemsHost(TrayElementsView const& view, SharedMenuSurface surface) {
    switch (surface) {
        case SharedMenuSurface::MainStack:
            return FindDescendantByClassName(view.mainStack, L"SystemTray.StackListView");
        case SharedMenuSurface::NonActivatableStack:
            return FindDescendantByClassName(view.nonActivatableStack, L"SystemTray.StackListView");
        case SharedMenuSurface::ControlCenter:
        default:
            return view.controlCenterButton;
    }
}

/// Re-attaches a shared menu surface's current ItemsSource in place. The per-item context-menu state follows the most recent attach, so this moves the single menu ownership to this island without changing the rendered content.
bool ReattachSharedMenuSurfaceItems(TrayElementsView const& view, SharedMenuSurface surface, PCWSTR reason) {
    FrameworkElement itemsHost = GetSharedMenuSurfaceItemsHost(view, surface);

    if (ReattachItemsControlItemsSource(itemsHost, SharedMenuSurfaceToString(surface), reason)) {
        UpdateLayoutBestEffort(itemsHost, reason);

        return true;
    }

    return false;
}

/// True when two WinRT references point at the same object (IUnknown identity)
bool IsSameObject(winrt::Windows::Foundation::IInspectable const& left, winrt::Windows::Foundation::IInspectable const& right) {
    if (!left || !right) {
        return !left && !right;
    }

    return winrt::get_abi(left.as<winrt::Windows::Foundation::IUnknown>()) == winrt::get_abi(right.as<winrt::Windows::Foundation::IUnknown>());
}

/// Binds a copied surface's Visibility one-way to the real tray owner's element, so it appears and disappears with the native one
/// @return true when the binding was (re)created
bool MirrorSourceVisibility(FrameworkElement element, FrameworkElement source, PCWSTR debugName) {
    if (!element || !source) {
        return false;
    }

    try {
        if (auto expression = element.GetBindingExpression(UIElement::VisibilityProperty())) {
            auto currentBinding = expression.ParentBinding();

            if (currentBinding && IsSameObject(currentBinding.Source(), source)) {
                return false;
            }
        }

        Data::Binding binding;
        binding.Source(source);
        binding.Path(PropertyPath(L"Visibility"));
        binding.Mode(Data::BindingMode::OneWay);
        WriteTrayProperty(element, UIElement::VisibilityProperty(), [&] {
            element.SetBinding(UIElement::VisibilityProperty(), binding);
        });
        Wh_Log(L"mirrored %s visibility from the real tray owner", debugName);

        return true;
    } catch (...) {
        Wh_Log(L"failed to mirror %s visibility", debugName);

        return false;
    }
}

/// True when the element's Visibility is bound by MirrorSourceVisibility : a binding whose source is a same-named element of another island
bool HasMirroredVisibility(FrameworkElement const& element) {
    try {
        auto expression = element ? element.GetBindingExpression(UIElement::VisibilityProperty()) : nullptr;
        auto binding = expression ? expression.ParentBinding() : nullptr;
        auto source = binding ? binding.Source().try_as<FrameworkElement>() : nullptr;

        return source && !IsSameObject(source, element) && source.Name() == element.Name();
    } catch (...) {
        return false;
    }
}

/// Copy only the template presenters, leaving individual icon visibility under the native model's control
bool MirrorStackPresenter(FrameworkElement const& target, FrameworkElement const& source, PCWSTR label) {
    if (!target || !source || winrt::get_class_name(target) != winrt::get_class_name(source)) {
        return false;
    }

    bool changed = MirrorSourceVisibility(target, source, label);

    if (target.Opacity() != source.Opacity()) {
        SetTrayProperty(target, UIElement::OpacityProperty(), source.Opacity());
        changed = true;
    }

    if (target.IsHitTestVisible() != source.IsHitTestVisible()) {
        SetTrayProperty(target, UIElement::IsHitTestVisibleProperty(), source.IsHitTestVisible());
        changed = true;
    }

    if (target.Width() == 0.0 && source.Width() != 0.0) {
        changed |= ResetExplicitWidth(target);
    }

    return changed;
}

/// Shares one system icon stack from the real tray owner into a copied taskbar, the same way the hidden-icons stack is shared : Stack DataContext plus the IconStack list view ItemsSource. The two stacks include the language/IME controls and privacy indicators. The owner supplies the stack, template presenter and icon list for each copy.
/// @return true when a property actually changed on a copy
bool ApplySharedSystemIconStack(FrameworkElement stack, HWND taskbarWnd, PCWSTR debugName, CachedXamlBinding& stackBinding, CachedXamlBinding& listViewBinding, FrameworkElement& primaryStack, bool isBindingSource, SharedMenuSurface surface) {
    if (!stack) {
        return false;
    }

    FrameworkElement listView = FindDescendantByClassName(stack, L"SystemTray.StackListView");
    std::wstring listViewName = std::wstring(debugName) + L"ListView";

    if (isBindingSource) {
        SharePrimaryElementBindingIfUseful(stack, taskbarWnd, debugName, stackBinding, true, true, true);
        SharePrimaryElementBindingIfUseful(listView, taskbarWnd, listViewName.c_str(), listViewBinding, true, true, false);
        primaryStack = stack;

        return false;
    }

    bool changed = false;
    changed |= SharePrimaryElementBindingIfUseful(stack, taskbarWnd, debugName, stackBinding, false, true, true);
    changed |= MirrorStackPresenter(stack, primaryStack, debugName);

    // Collapsed copies can still have an unrealized template on the first apply pass
    if (!listView && stack.Visibility() == Visibility::Visible) {
        UpdateLayoutBestEffort(stack, debugName);
        listView = FindDescendantByClassName(stack, L"SystemTray.StackListView");
    }

    auto child = FirstChildElement(stack);
    auto sourceChild = FirstChildElement(primaryStack);

    if (child && sourceChild && child != listView && winrt::get_class_name(child) == winrt::get_class_name(sourceChild)) {
        CachedXamlBinding binding;
        CaptureBindingIfPresent(sourceChild, binding, true, true);
        changed |= SharePrimaryElementBindingIfUseful(child, taskbarWnd, L"System icon presenter", binding, false, true, true);
        changed |= MirrorStackPresenter(child, sourceChild, L"System icon presenter");
        // Sharing Content can replace the subtree that owned the previous list view
        listView = FindDescendantByClassName(stack, L"SystemTray.StackListView");
    }

    void* itemsSourceBefore = ItemsSourceAbi(listView);
    changed |= SharePrimaryElementBindingIfUseful(listView, taskbarWnd, listViewName.c_str(), listViewBinding, false, true, false);
    changed |= MirrorStackPresenter(listView, FindDescendantByClassName(primaryStack, L"SystemTray.StackListView"), listViewName.c_str());

    void* itemsSourceAfter = ItemsSourceAbi(listView);

    // Same ownership rule as the control center : attaching the shared items moves their context-menu state to this island
    if (itemsSourceAfter && itemsSourceAfter != itemsSourceBefore) {
        SharedMenuSurfaceOwner(surface) = taskbarWnd;
    }

    UpdateSharedSurfaceContextGestures(stack, taskbarWnd, debugName);

    return changed;
}

/// Hides a copied system icon stack again (skipped monitor, components change, unload). Stacks the mod never mirrored are left native.
bool CollapseMirroredSystemIconStack(FrameworkElement stack, PCWSTR debugName) {
    if (!stack || !HasMirroredVisibility(stack)) {
        return false;
    }

    return SetElementVisibility(stack, debugName, false);
}

/// Resets a non-selected taskbar to the default secondary look : tray and control-center surfaces hidden, the clock kept, context gestures re-enabled. Property writes are batched into a single layout update.
/// @return true when the tray structure was found and processed (regardless of whether anything had to change)
bool ApplyNonTargetStyle(XamlRoot xamlRoot, HWND taskbarWnd) {
    Wh_Log(
        L"resetting skipped monitor %d to "
        L"default secondary tray state",
        GetMonitorIndexForWindow(taskbarWnd)
    );

    try {
        TrayElementsView view;

        if (!CollectTrayElements(xamlRoot, taskbarWnd, &view, L"non-target reset")) {
            return false;
        }

        bool changed = false;

        changed |= ReleaseLegacyFrameMinWidth(view.systemTrayFrame, L"SystemTrayFrame");
        changed |= ReleaseLegacyFrameMinWidth(view.systemTrayFrameGrid, L"SystemTrayFrameGrid");

        UpdateSharedSurfaceContextGestures(view.notifyIconStack, taskbarWnd, L"NotifyIconStack");
        UpdateSharedSurfaceContextGestures(view.notificationAreaIcons, taskbarWnd, L"NotificationAreaIcons");
        UpdateSharedSurfaceContextGestures(view.controlCenterButton, taskbarWnd, L"ControlCenterButton");

        changed |= SetElementVisibility(view.notifyIconStack, L"NotifyIconStack", false);
        changed |= SetElementVisibility(view.notificationAreaIcons, L"NotificationAreaIcons", false);
        changed |= CollapseMirroredSystemIconStack(view.mainStack, L"MainStack");
        changed |= CollapseMirroredSystemIconStack(view.nonActivatableStack, L"NonActivatableStack");
        changed |= UpdateSecondaryClockOrder(taskbarWnd, view, false);
        changed |= SetElementVisibility(view.controlCenterButton, L"ControlCenterButton", false);
        changed |= ReleaseLegacyNotificationCenterPins(view.notificationCenterButton);

        if (changed) {
            UpdateLayoutBestEffort(view.systemTrayFrameGrid, L"SystemTrayFrameGrid");
        }

        return true;
    } catch (const winrt::hresult_error& e) {
        Wh_Log(L"non-target reset failed with XAML error 0x%08X", static_cast<unsigned int>(e.code().value));

        return false;
    } catch (...) {
        Wh_Log(L"non-target reset failed with unexpected exception");

        return false;
    }
}

/// Finishes primary-taskbar restoration after the tracked properties are restored : releases legacy pins, restores child order and hands tray/menu ownership back to the native island
/// @return true when the tray structure was found and processed
bool ApplyNativePrimaryStyle(XamlRoot xamlRoot, HWND taskbarWnd) {
    Wh_Log(
        L"restoring native primary tray state on "
        L"monitor %d",
        GetMonitorIndexForWindow(taskbarWnd)
    );

    try {
        TrayElementsView view;

        if (!CollectTrayElements(xamlRoot, taskbarWnd, &view, L"native primary restore")) {
            return false;
        }

        bool changed = false;

        changed |= ReleaseLegacyFrameMinWidth(view.systemTrayFrame, L"SystemTrayFrame");
        changed |= ReleaseLegacyFrameMinWidth(view.systemTrayFrameGrid, L"SystemTrayFrameGrid");

        // RestoreTrayProperties already returned the native values/bindings. Do not write new Visibility/Width/MinWidth pins during unload.
        changed |= UpdateSecondaryClockOrder(taskbarWnd, view, false);
        changed |= ReleaseLegacyNotificationCenterPins(view.notificationCenterButton);

        if (changed) {
            UpdateLayoutBestEffort(view.systemTrayFrameGrid, L"SystemTrayFrameGrid");
        }

        // Recreating the native containers last also makes this island's chevron the tray drag/drop manager's registered drop target again
        bool trayReattached = false;
        trayReattached |= ReattachItemsControlItemsSource(view.notificationAreaIcons, L"NotificationAreaIcons", L"restore native tray ownership");
        trayReattached |= ReattachItemsControlItemsSource(view.notifyIconStack, L"NotifyIconStack", L"restore native tray ownership");
        trayReattached |= ReattachItemsControlItemsSource(FirstChildElement(view.notifyIconStack), L"NotifyIconStackChild", L"restore native tray ownership");
        trayReattached |= ReattachItemsControlItemsSource(FindDescendantByClassName(view.notifyIconStack, L"SystemTray.StackListView"), L"NotifyIconStackListView", L"restore native tray ownership");

        if (trayReattached) {
            UpdateLayoutBestEffort(view.systemTrayFrameGrid, L"restore native tray ownership");
        }

        // Hand the context-menu ownership of every shared menu surface back to the native primary, otherwise a copy bound later would keep it after the mod unloads and native right-clicks would keep crashing
        for (size_t i = 0; i < kSharedMenuSurfaceCount; i++) {
            SharedMenuSurface surface = static_cast<SharedMenuSurface>(i);

            if (ReattachSharedMenuSurfaceItems(view, surface, L"restore native menu ownership")) {
                SharedMenuSurfaceOwner(surface) = taskbarWnd;
            }
        }

        return true;
    } catch (const winrt::hresult_error& e) {
        Wh_Log(L"native primary restore failed with XAML error 0x%08X", static_cast<unsigned int>(e.code().value));

        return false;
    } catch (...) {
        Wh_Log(L"native primary restore failed with unexpected exception");

        return false;
    }
}

struct ContextGestureCounts {
    int elements = 0;
};

/// Sets IsRightTapEnabled/IsHoldingEnabled across a bounded subtree, preserving existing ContextFlyout objects because nulling them is not reliably reversible across Windows builds.
ContextGestureCounts SetContextGesturesRecursive(DependencyObject element, bool enable, int depth, int maxDepth) {
    ContextGestureCounts counts = {};

    if (!element || depth > maxDepth) {
        return counts;
    }

    try {
        if (UIElement uiElement = element.try_as<UIElement>()) {
            if (uiElement.IsRightTapEnabled() != enable) {
                SetTrayProperty(uiElement, UIElement::IsRightTapEnabledProperty(), enable);
            }

            if (uiElement.IsHoldingEnabled() != enable) {
                SetTrayProperty(uiElement, UIElement::IsHoldingEnabledProperty(), enable);
            }

            counts.elements++;
        }

        int childCount = Media::VisualTreeHelper::GetChildrenCount(element);

        for (int i = 0; i < childCount; i++) {
            ContextGestureCounts childCounts = SetContextGesturesRecursive(
                Media::VisualTreeHelper::GetChild(element, i),
                enable,
                depth + 1,
                maxDepth
            );
            counts.elements += childCounts.elements;
        }
    } catch (...) { }

    return counts;
}

/// Applies SetContextGesturesRecursive to one tray surface, with verbose logging of the touched element count
void UpdateContextGesturesForElement(FrameworkElement element, HWND taskbarWnd, PCWSTR debugName, bool enable) {
    if (!element || !IsTaskbarWindow(taskbarWnd)) {
        return;
    }

    try {
        ContextGestureCounts counts = SetContextGesturesRecursive(element, enable, 0, 8);

        Wh_Log(
            L"%s taskbar %s context gestures "
            L"monitor=%d elements=%d",
            enable ? L"enabled" : L"disabled",
            debugName ? debugName : L"surface",
            GetMonitorIndexForWindow(taskbarWnd),
            counts.elements
        );
    } catch (...) {
        Wh_Log(
            L"failed to update %s context gestures",
            debugName ? debugName : L"surface"
        );
    }
}

/// Keeps context gestures fully native (enabled) on a shared tray surface during apply and restore. Tray icon right-clicks are forwarded to the owning apps through the notify-icon pipeline, so they are island-safe, unlike the control-center menus.
void UpdateSharedSurfaceContextGestures(FrameworkElement element, HWND taskbarWnd, PCWSTR debugName) {
    // Keep local native context gestures enabled on shared tray surfaces (promoted icons, hidden-icons chevron). Their right-clicks are forwarded to the owning apps through the notify-icon pipeline instead of the singleton control-center menu pipeline and the mod never forwards, synthesizes, re-owns or suppresses them.
    UpdateContextGesturesForElement(element, taskbarWnd, debugName, true);
}

XamlRoot GetTaskbarXamlRoot(HWND taskbarWnd);
XamlRoot GetSecondaryTaskbarXamlRoot(HWND secondaryTaskbarWnd);

/// XamlRoot of any taskbar window, primary or secondary
XamlRoot GetAnyTaskbarXamlRoot(HWND taskbarWnd) {
    return IsSecondaryTaskbarWindow(taskbarWnd) ? GetSecondaryTaskbarXamlRoot(taskbarWnd) : GetTaskbarXamlRoot(taskbarWnd);
}

/// Records which taskbar window hosts an island (taskbar thread only)
void RememberTaskbarIsland(HWND taskbarWnd, XamlRoot const& xamlRoot) {
    if (!taskbarWnd || !xamlRoot) {
        return;
    }

    for (auto& entry : g_taskbarIslands.entries) {
        if (entry.hWnd == taskbarWnd) {
            entry.xamlRoot = xamlRoot;

            return;
        }
    }

    g_taskbarIslands.entries.push_back({taskbarWnd, xamlRoot});
}

/// Drops the island record of a destroyed taskbar window (taskbar thread only)
void ForgetTaskbarIsland(HWND taskbarWnd) {
    auto& entries = g_taskbarIslands.entries;

    entries.erase(
        std::remove_if(entries.begin(), entries.end(), [taskbarWnd](TaskbarIslandEntry const& entry) {
            return entry.hWnd == taskbarWnd;
        }),
        entries.end()
    );
}

/// Taskbar window hosting an island, nullptr for every other island (the overflow popup, flyouts, drag visuals). A miss re-reads this thread's taskbars once, since islands are recreated together with their taskbar windows.
HWND FindTaskbarWindowForXamlRoot(XamlRoot const& xamlRoot) {
    if (!xamlRoot) {
        return nullptr;
    }

    for (auto const& entry : g_taskbarIslands.entries) {
        if (entry.xamlRoot == xamlRoot) {
            return entry.hWnd;
        }
    }

    for (auto const& otherRoot : g_taskbarIslands.otherRoots) {
        if (otherRoot == xamlRoot) {
            return nullptr;
        }
    }

    // Unknown island : re-read this thread's taskbars (an island can be recreated under a live taskbar window), then remember a genuine miss
    struct RefreshContext {
        XamlRoot const* xamlRoot;
        HWND found;
    } context{&xamlRoot, nullptr};

    EnumThreadWindows(
        GetCurrentThreadId(),
        [](HWND hWnd, LPARAM lParam) -> BOOL {
            auto* context = reinterpret_cast<RefreshContext*>(lParam);

            if (!IsTaskbarWindow(hWnd)) {
                return TRUE;
            }

            XamlRoot root = GetAnyTaskbarXamlRoot(hWnd);
            RememberTaskbarIsland(hWnd, root);

            if (root && root == *context -> xamlRoot) {
                context -> found = hWnd;
            }

            return TRUE;
        },
        reinterpret_cast<LPARAM>(&context)
    );

    if (!context.found) {
        auto& otherRoots = g_taskbarIslands.otherRoots;

        if (otherRoots.size() >= 16) {
            otherRoots.erase(otherRoots.begin());
        }

        otherRoots.push_back(xamlRoot);
    }

    return context.found;
}

/// Client-space rectangle (physical pixels) of a visible, laid-out element of a taskbar island, empty otherwise
RECT MeasureTrayElementClientRect(FrameworkElement const& element, double scale) {
    RECT rect = {};

    if (!element) {
        return rect;
    }

    try {
        double width = element.ActualWidth();
        double height = element.ActualHeight();

        if (element.Visibility() != Visibility::Visible || !(width >= 1.0) || !(height >= 1.0)) {
            return rect;
        }

        auto bounds = element.TransformToVisual(nullptr).TransformBounds({0.0f, 0.0f, static_cast<float>(width), static_cast<float>(height)});
        rect.left = std::lround(bounds.X * scale);
        rect.top = std::lround(bounds.Y * scale);
        rect.right = std::lround((bounds.X + bounds.Width) * scale);
        rect.bottom = std::lround((bounds.Y + bounds.Height) * scale);
    } catch (...) {
        rect = {};
    }

    return rect;
}

/// Stores the measured rectangles of a taskbar
void StoreTaskbarTrayLayout(HWND taskbarWnd, TrayLayoutRects const& rects) {
    AcquireSRWLockExclusive(&g_taskbarTrayLayoutsLock);

    TaskbarTrayLayout* layout = nullptr;

    for (auto& entry : g_taskbarTrayLayouts) {
        if (entry.hWnd == taskbarWnd) {
            layout = &entry;

            break;
        }
    }

    if (!layout) {
        g_taskbarTrayLayouts.push_back({});
        layout = &g_taskbarTrayLayouts.back();
        layout -> hWnd = taskbarWnd;
    }

    layout -> rects = rects;
    layout -> measuredTick = GetTickCount();
    layout -> valid = true;
    ReleaseSRWLockExclusive(&g_taskbarTrayLayoutsLock);
}

/// Copies the cached layout of a taskbar
bool TryGetTaskbarTrayLayout(HWND taskbarWnd, TaskbarTrayLayout* layout) {
    AcquireSRWLockShared(&g_taskbarTrayLayoutsLock);

    for (const auto& entry : g_taskbarTrayLayouts) {
        if (entry.hWnd == taskbarWnd) {
            *layout = entry;
            ReleaseSRWLockShared(&g_taskbarTrayLayoutsLock);

            return layout -> valid;
        }
    }

    ReleaseSRWLockShared(&g_taskbarTrayLayoutsLock);

    return false;
}

/// Marks a taskbar's layout stale (moved, resized, DPI or display change) so the next hit-test re-measures it
void InvalidateTaskbarTrayLayout(HWND taskbarWnd) {
    AcquireSRWLockExclusive(&g_taskbarTrayLayoutsLock);

    for (auto& entry : g_taskbarTrayLayouts) {
        if (entry.hWnd == taskbarWnd) {
            entry.measuredTick = 0;
        }
    }

    ReleaseSRWLockExclusive(&g_taskbarTrayLayoutsLock);
}

/// Drops the cached layout of a destroyed taskbar window
void RemoveCachedTaskbarTrayLayout(HWND taskbarWnd) {
    AcquireSRWLockExclusive(&g_taskbarTrayLayoutsLock);

    for (auto it = g_taskbarTrayLayouts.begin(); it != g_taskbarTrayLayouts.end(); ++it) {
        if (it -> hWnd == taskbarWnd) {
            g_taskbarTrayLayouts.erase(it);

            break;
        }
    }

    ReleaseSRWLockExclusive(&g_taskbarTrayLayoutsLock);
}

/// Measures every tray surface of a taskbar after layout and caches the rectangles for hit-testing
void MeasureTaskbarTrayLayout(HWND taskbarWnd, XamlRoot const& xamlRoot, TrayElementsView const& view) {
    double scale = 0.0;

    try {
        scale = xamlRoot ? xamlRoot.RasterizationScale() : 0.0;
    } catch (...) {
        scale = 0.0;
    }

    if (!(scale > 0.0)) {
        scale = GetWindowDpiOrDefault(taskbarWnd) / static_cast<double>(USER_DEFAULT_SCREEN_DPI);
    }

    TrayLayoutRects rects;
    rects.frame = MeasureTrayElementClientRect(view.systemTrayFrameGrid, scale);
    rects.chevron = MeasureTrayElementClientRect(view.notifyIconStack, scale);
    rects.promotedIcons = MeasureTrayElementClientRect(view.notificationAreaIcons, scale);
    rects.mainStack = MeasureTrayElementClientRect(view.mainStack, scale);
    rects.nonActivatableStack = MeasureTrayElementClientRect(view.nonActivatableStack, scale);
    rects.secondaryClock = MeasureTrayElementClientRect(view.secondaryClockStack, scale);
    rects.controlCenter = MeasureTrayElementClientRect(view.controlCenterButton, scale);
    rects.notificationCenter = MeasureTrayElementClientRect(view.notificationCenterButton, scale);
    StoreTaskbarTrayLayout(taskbarWnd, rects);
}

/// Verbose log line with the measured tray layout of a taskbar
void LogTaskbarTrayLayout(HWND taskbarWnd) {
    TaskbarTrayLayout layout;

    if (!TryGetTaskbarTrayLayout(taskbarWnd, &layout)) {
        return;
    }

    auto const& r = layout.rects;

    Wh_Log(
        L"tray layout monitor=%d chevron=%ld-%ld icons=%ld-%ld system=%ld-%ld indicators=%ld-%ld "
        L"clock=%ld-%ld controlCenter=%ld-%ld notificationCenter=%ld-%ld",
        GetMonitorIndexForWindow(taskbarWnd),
        r.chevron.left, r.chevron.right, r.promotedIcons.left, r.promotedIcons.right,
        r.mainStack.left, r.mainStack.right, r.nonActivatableStack.left, r.nonActivatableStack.right,
        r.secondaryClock.left, r.secondaryClock.right, r.controlCenter.left, r.controlCenter.right,
        r.notificationCenter.left, r.notificationCenter.right
    );
}

/// Re-measures a taskbar's tray layout from its live XAML tree. XAML can only be touched from the island's own thread, so other threads keep the cached layout.
bool RefreshTaskbarTrayLayout(HWND taskbarWnd) {
    if (!taskbarWnd || GetWindowThreadProcessId(taskbarWnd, nullptr) != GetCurrentThreadId()) {
        return false;
    }

    try {
        XamlRoot xamlRoot = GetAnyTaskbarXamlRoot(taskbarWnd);

        if (!xamlRoot) {
            return false;
        }

        RememberTaskbarIsland(taskbarWnd, xamlRoot);

        TrayElementsView view;

        if (!CollectTrayElements(xamlRoot, taskbarWnd, &view, L"layout refresh")) {
            return false;
        }

        MeasureTaskbarTrayLayout(taskbarWnd, xamlRoot, view);

        return true;
    } catch (...) {
        Wh_Log(L"failed to refresh tray layout");

        return false;
    }
}

/// Cached layout of a taskbar, re-measured first when older than maxAgeMs
bool GetFreshTaskbarTrayLayout(HWND taskbarWnd, DWORD maxAgeMs, TaskbarTrayLayout* layout) {
    bool hasLayout = TryGetTaskbarTrayLayout(taskbarWnd, layout);

    if (!hasLayout || GetTickCount() - layout -> measuredTick > maxAgeMs) {
        if (RefreshTaskbarTrayLayout(taskbarWnd)) {
            hasLayout = TryGetTaskbarTrayLayout(taskbarWnd, layout);
        }
    }

    return hasLayout;
}

constexpr double kControlCenterMinWidth = 48.0;
constexpr int kNativeFlyoutHitSlop = 8;
// Use a mod-unique timer id. Small ids like 2-5 can collide with Explorer's own Shell_TrayWnd/Shell_SecondaryTrayWnd timers : SetTimer would silently replace the native timer and the subclass would swallow and kill it.
constexpr UINT_PTR kDeferredApplySettingsTimerId = 0x54424D54; // "TBMT"

/// The per-taskbar apply pass. Forces the configured tray/control-center surfaces visible with usable widths, shares the real tray owner's bindings into copies, tracks shared menu ownership, keeps gestures native and measures the live tray layout used by click hit-testing. Skipped taskbars are reset to the default secondary look instead. All element lookups happen in one child walk (CollectTrayElements), every property write is read-compare-write and a single layout update runs at the end only when something actually changed, so steady-state passes are no-ops.
/// @return true when the tray structure was found and processed
bool ApplyStyle(XamlRoot xamlRoot, HWND taskbarWnd) {
    LogTaskbarWindow(taskbarWnd, L"ApplyStyle");
    RememberTaskbarIsland(taskbarWnd, xamlRoot);

    if (!ShouldApplyToTaskbar(taskbarWnd)) {
        return ApplyNonTargetStyle(xamlRoot, taskbarWnd);
    }

    try {
        TrayElementsView view;

        if (!CollectTrayElements(xamlRoot, taskbarWnd, &view, L"apply")) {
            return false;
        }

        if (GetSettings().enableTreeDump) {
            DumpElementChildren(view.systemTrayFrameGrid, L"SystemTrayFrameGrid");
        }

        bool changed = false;

        changed |= ForceVisible(view.systemTrayFrame, L"SystemTrayFrame");
        changed |= ForceVisible(view.systemTrayFrameGrid, L"SystemTrayFrameGrid");
        changed |= ReleaseLegacyFrameMinWidth(view.systemTrayFrame, L"SystemTrayFrame");
        changed |= ReleaseLegacyFrameMinWidth(view.systemTrayFrameGrid, L"SystemTrayFrameGrid");

        bool useThisTaskbarAsPrimaryTrayBindingSource = IsRealPrimaryTrayTargetWindow(taskbarWnd);

        if (WantsTray(taskbarWnd)) {
            changed |= ForceVisibleWithMinWidth(view.notifyIconStack, L"NotifyIconStack", 32.0);
            FrameworkElement notifyIconStackChild = FirstChildElement(view.notifyIconStack);
            changed |= ForceVisibleWithMinWidth(notifyIconStackChild, L"NotifyIconStackChild", 32.0);
            FrameworkElement notifyIconStackListView = FindDescendantByClassName(view.notifyIconStack, L"SystemTray.StackListView");
            changed |= ForceVisibleWithMinWidth(notifyIconStackListView, L"NotifyIconStackListView", 32.0);
            changed |= ForceVisibleDescendants(view.notifyIconStack, L"NotifyIconStack", 0, 6);

            // Flush layout after uncollapsing the source surfaces so binding capture sees the current XAML tree on this pass.
            if (changed) {
                UpdateLayoutBestEffort(view.systemTrayFrameGrid, L"SystemTrayFrameGrid");
            }

            FrameworkElement trayBindingReference = view.notificationAreaIcons ? view.notificationAreaIcons : view.notifyIconStack;
            useThisTaskbarAsPrimaryTrayBindingSource = IsCurrentPrimaryTrayBindingSource(taskbarWnd, trayBindingReference);
            changed |= ForceVisible(view.notificationAreaIcons, L"NotificationAreaIcons");
            changed |= SharePrimaryElementBindingIfUseful(view.notificationAreaIcons, taskbarWnd, L"NotificationAreaIcons", g_primaryNotificationAreaIconsBinding, useThisTaskbarAsPrimaryTrayBindingSource, true, false);
            changed |= SharePrimaryElementBindingIfUseful(view.notifyIconStack, taskbarWnd, L"NotifyIconStack", g_primaryNotifyIconStackBinding, useThisTaskbarAsPrimaryTrayBindingSource, true, true);
            changed |= SharePrimaryElementBindingIfUseful(notifyIconStackChild, taskbarWnd, L"NotifyIconStackChild", g_primaryNotifyIconStackChildBinding, useThisTaskbarAsPrimaryTrayBindingSource, true, true);
            changed |= SharePrimaryElementBindingIfUseful(notifyIconStackListView, taskbarWnd, L"NotifyIconStackListView", g_primaryNotifyIconStackListViewBinding, useThisTaskbarAsPrimaryTrayBindingSource, true, false);

            changed |= ApplySharedSystemIconStack(view.mainStack, taskbarWnd, L"MainStack", g_primaryMainStackBinding, g_primaryMainStackListViewBinding, g_primarySystemIconStacks.mainStack, useThisTaskbarAsPrimaryTrayBindingSource, SharedMenuSurface::MainStack);
            changed |= ApplySharedSystemIconStack(view.nonActivatableStack, taskbarWnd, L"NonActivatableStack", g_primaryNonActivatableStackBinding, g_primaryNonActivatableStackListViewBinding, g_primarySystemIconStacks.nonActivatableStack, useThisTaskbarAsPrimaryTrayBindingSource, SharedMenuSurface::NonActivatableStack);

            UpdateSharedSurfaceContextGestures(view.notificationAreaIcons, taskbarWnd, L"NotificationAreaIcons");
            UpdateSharedSurfaceContextGestures(view.notifyIconStack, taskbarWnd, L"NotifyIconStack");
        } else {
            changed |= SetElementVisibility(view.notifyIconStack, L"NotifyIconStack", false);
            changed |= SetElementVisibility(view.notificationAreaIcons, L"NotificationAreaIcons", false);
            changed |= CollapseMirroredSystemIconStack(view.mainStack, L"MainStack");
            changed |= CollapseMirroredSystemIconStack(view.nonActivatableStack, L"NonActivatableStack");
        }

        if (WantsControlCenter(taskbarWnd)) {
            changed |= ForceVisibleWithMinWidth(view.controlCenterButton, L"ControlCenterButton", kControlCenterMinWidth);

            void* ccItemsSourceBefore = ItemsSourceAbi(view.controlCenterButton);
            changed |= SharePrimaryElementBindingIfUseful(view.controlCenterButton, taskbarWnd, L"ControlCenterButton", g_primaryControlCenterButtonBinding, useThisTaskbarAsPrimaryTrayBindingSource, true, true);
            void* ccItemsSourceAfter = ItemsSourceAbi(view.controlCenterButton);

            // Attaching the shared ItemsSource moves the single per-glyph context-menu ownership to this island, so track who attached last. Right-clicks re-attach on the clicked taskbar just in time (PrepareSharedMenuSurfaceOwnership) and the tracking keeps that re-attach skippable when the clicked taskbar already owns the menus.
            if (ccItemsSourceAfter && ccItemsSourceAfter != ccItemsSourceBefore) {
                SharedMenuSurfaceOwner(SharedMenuSurface::ControlCenter) = taskbarWnd;
            }

            // Context gestures stay fully native everywhere. The per-glyph menus open through a context-request path that ignores IsRightTapEnabled (proven by 1.0.7 logs : menus kept opening on the owner island with right-tap disabled), so toggling gestures neither blocks the menus nor prevents the cross-island crash. The crash is prevented by moving the menu ownership to the clicked island instead.
            UpdateSharedSurfaceContextGestures(view.controlCenterButton, taskbarWnd, L"ControlCenterButton");
        } else {
            changed |= SetElementVisibility(view.controlCenterButton, L"ControlCenterButton", false);
        }

        // NotificationCenterButton stays native : Windows shows it wherever it has content (see ReleaseLegacyNotificationCenterPins)
        changed |= ReleaseLegacyNotificationCenterPins(view.notificationCenterButton);

        if (changed) {
            UpdateLayoutBestEffort(view.systemTrayFrameGrid, L"SystemTrayFrameGrid");
        }

        // After layout, so the secondary clock is judged by its real width
        if (UpdateSecondaryClockOrder(taskbarWnd, view, IsSecondaryTaskbarWindow(taskbarWnd) && WantsControlCenter(taskbarWnd))) {
            UpdateLayoutBestEffort(view.systemTrayFrameGrid, L"SystemTrayFrameGrid");
        }

        // Measure after the batched layout so the hit-test sees this pass's geometry, not the previous one (stale geometry was the main wrong-monitor flyout cause fixed in 1.0.9)
        MeasureTaskbarTrayLayout(taskbarWnd, xamlRoot, view);
        LogTaskbarTrayLayout(taskbarWnd);

        return true;
    } catch (const winrt::hresult_error& e) {
        Wh_Log(L"ApplyStyle failed with XAML error 0x%08X (taskbar structure drift?)", static_cast<unsigned int>(e.code().value));

        return false;
    } catch (...) {
        Wh_Log(L"ApplyStyle failed with unexpected exception");

        return false;
    }
}

void ApplySettingsFromTaskbarThread(void*);
void BeginNativeFlyoutMonitorContext(HWND taskbarWnd, PCWSTR reason, WPARAM flyoutKind, const POINT* anchorPoint);

/// Scales a 96-DPI design metric to the given DPI
int ScaleTaskbarMetricForDpi(UINT dpi, int value) {
    return MulDiv(value, static_cast<int>(dpi), USER_DEFAULT_SCREEN_DPI);
}

/// True for the secondary taskbar window class (Shell_SecondaryTrayWnd)
bool IsSecondaryTaskbarWindow(HWND hWnd) {
    wchar_t className[32] = {};

    return GetClassNameW(hWnd, className, ARRAYSIZE(className)) && _wcsicmp(className, L"Shell_SecondaryTrayWnd") == 0;
}

/// True when a point lies in a non-empty rectangle grown by a slop on every side
bool IsPointInTrayRect(RECT const& rect, POINT point, int slop) {
    if (IsRectEmpty(&rect)) {
        return false;
    }

    RECT grownRect = rect;
    InflateRect(&grownRect, slop, slop);

    return PtInRect(&grownRect, point) != FALSE;
}

/// Maps a click on a copied secondary-taskbar surface to what was hit, from the live tray layout. The control center and the hidden-icons chevron arm a clicked-monitor context and so do the system icon stacks, with their own click context for input-panel placement. The clock/notification surfaces and the app icons stay native. Exact element rectangles win over the neighbouring hit slop.
WPARAM HitTestProxyFlyout(HWND hWnd, POINT point) {
    if (!IsSecondaryTaskbarWindow(hWnd) || !ShouldApplyToTaskbar(hWnd)) {
        return 0;
    }

    TaskbarTrayLayout layout;

    if (!GetFreshTaskbarTrayLayout(hWnd, kTrayLayoutClickMaxAgeMs, &layout)) {
        return 0;
    }

    int hitSlop = ScaleTaskbarMetricForDpi(GetWindowDpiOrDefault(hWnd), kNativeFlyoutHitSlop);
    auto const& rects = layout.rects;
    bool wantsControlCenter = WantsControlCenter(hWnd);
    bool wantsTray = WantsTray(hWnd);
    WPARAM result = 0;
    PCWSTR hit = nullptr;

    if (IsPointInTrayRect(rects.notificationCenter, point, 0) || IsPointInTrayRect(rects.secondaryClock, point, 0)) {
        // Leave the notification/date-time surface fully native. Windows already opens this flyout on the clicked monitor and the removed Win+N proxy used to move the real tray around, refreshing every taskbar (most visibly on mixed-DPI monitors).
        hit = L"notification center native";
    } else if (wantsControlCenter && IsPointInTrayRect(rects.controlCenter, point, 0)) {
        result = kNativeControlCenter;
        hit = L"control center native";
    } else if (wantsTray && IsPointInTrayRect(rects.chevron, point, 0)) {
        result = kNativeHiddenTray;
        hit = L"hidden tray native";
    } else if (wantsTray && (IsPointInTrayRect(rects.mainStack, point, 0) || IsPointInTrayRect(rects.nonActivatableStack, point, 0))) {
        result = kNativeSystemPanel;
        hit = L"system icons native";
    } else if (IsPointInTrayRect(rects.promotedIcons, point, 0)) {
        hit = L"tray icon native";
    } else if (wantsControlCenter && IsPointInTrayRect(rects.controlCenter, point, hitSlop)) {
        result = kNativeControlCenter;
        hit = L"control center native (slop)";
    } else if (wantsTray && IsPointInTrayRect(rects.chevron, point, hitSlop)) {
        result = kNativeHiddenTray;
        hit = L"hidden tray native (slop)";
    }

    if (hit) {
        Wh_Log(
            L"secondary click monitor=%d x=%ld y=%ld hit=%s",
            GetMonitorIndexForWindow(hWnd), point.x, point.y, hit
        );
    }

    return result;
}

/// Which shared menu surface (control center, system icon stacks) contains a taskbar client point, from the live layout. Valid for any styled taskbar including the primary. The hover pre-arm calls this on cursor movement, so the layout is only re-measured when stale.
bool HitTestSharedMenuSurface(HWND hWnd, POINT point, SharedMenuSurface* surface) {
    if (!IsTaskbarWindow(hWnd) || !ShouldApplyToTaskbar(hWnd)) {
        return false;
    }

    bool wantsControlCenter = WantsControlCenter(hWnd);
    bool wantsTray = WantsTray(hWnd);

    if (!wantsControlCenter && !wantsTray) {
        return false;
    }

    TaskbarTrayLayout layout;

    if (!GetFreshTaskbarTrayLayout(hWnd, kTrayLayoutHoverMaxAgeMs, &layout)) {
        return false;
    }

    int hitSlop = ScaleTaskbarMetricForDpi(GetWindowDpiOrDefault(hWnd), kNativeFlyoutHitSlop);
    auto const& rects = layout.rects;

    if (wantsControlCenter && IsPointInTrayRect(rects.controlCenter, point, hitSlop)) {
        *surface = SharedMenuSurface::ControlCenter;

        return true;
    }

    if (wantsTray && IsPointInTrayRect(rects.mainStack, point, hitSlop)) {
        *surface = SharedMenuSurface::MainStack;

        return true;
    }

    if (wantsTray && IsPointInTrayRect(rects.nonActivatableStack, point, hitSlop)) {
        *surface = SharedMenuSurface::NonActivatableStack;

        return true;
    }

    return false;
}

/// Extracts a taskbar-client-space point from a right-click/context message. Screen-coordinate messages (WM_CONTEXTMENU, non-client) are converted, keyboard-sourced WM_CONTEXTMENU (lParam -1) yields false.
bool TryGetTaskbarContextClientPoint(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam, POINT* point) {
    if (!point) {
        return false;
    }

    if (uMsg == WM_CONTEXTMENU || uMsg == WM_NCRBUTTONDOWN || uMsg == WM_NCRBUTTONUP) {
        if (uMsg == WM_CONTEXTMENU && lParam == -1) {
            return false;
        }

        POINT screenPoint = {GET_X_LPARAM(lParam), GET_Y_LPARAM(lParam)};

        if (!ScreenToClient(hWnd, &screenPoint)) {
            return false;
        }

        *point = screenPoint;
        return true;
    }

    *point = {GET_X_LPARAM(lParam), GET_Y_LPARAM(lParam)};

    return true;
}

FrameworkElement FindSystemTrayFrameGridForTaskbar(HWND taskbarWnd);

/// Walks up the visual tree (bounded) looking for an ancestor that is a shared menu surface (ControlCenterButton, MainStack, NonActivatableStack). Used to scope the ShowAt hook to the cached menus of the surfaces shared between islands.
bool IsElementInsideSharedMenuSurface(DependencyObject element) {
    for (int i = 0; element && i < 16; i++) {
        try {
            if (FrameworkElement frameworkElement = element.try_as<FrameworkElement>()) {
                auto name = frameworkElement.Name();

                if (name == L"ControlCenterButton" || name == L"MainStack" || name == L"NonActivatableStack") {
                    return true;
                }
            }

            element = Media::VisualTreeHelper::GetParent(element);
        } catch (...) {
            return false;
        }
    }

    return false;
}

/// FlyoutBase::ShowAt is the exact call that kills Explorer when the cached per-glyph menu is anchored to a foreign island and the cached instance is reachable nowhere else (not on any visual tree and Windows.UI.Xaml exposes no Popup.AssociatedFlyout, that API is WinUI-only). The mod reads ABI vtable slots only to discover concrete implementation pointers, then installs regular Windhawk function hooks on those functions without patching the vtables.
struct FlyoutShowAtFunctionHook {
    void* target = nullptr;
    void* original = nullptr;
    void* hook = nullptr;
    PCWSTR label = nullptr;
    size_t slotIndex = 0;
    bool withOptions = false;
    bool requested = false;
};

FlyoutShowAtFunctionHook g_menuFlyoutShowAtSlot;
FlyoutShowAtFunctionHook g_menuFlyoutShowAtWithOptionsSlot;
FlyoutShowAtFunctionHook g_plainFlyoutShowAtSlot;
FlyoutShowAtFunctionHook g_plainFlyoutShowAtWithOptionsSlot;

/// IInspectable occupies the first 6 vtable slots. IFlyoutBase : get/put_Placement, add/remove_Opened, add/remove_Closed, add/remove_Opening, then ShowAt. IFlyoutBase5 : get/put_ShowMode, get_InputDevicePrefersPrimaryCommands, get/put_AreOpenCloseAnimationsEnabled, get_IsOpen, then ShowAt.
constexpr size_t kFlyoutBaseShowAtSlot = 14;
constexpr size_t kFlyoutBase5ShowAtSlot = 12;

using FlyoutBase_ShowAt_t = int32_t(__stdcall*)(void* pThis, void* placementTarget);
using FlyoutBase_ShowAtWithOptions_t = int32_t(__stdcall*)(void* pThis, void* placementTarget, void* showOptions);

enum class FlyoutReRootResult {
    AlreadyMatching,
    ReRooted,
    StillMismatched,
    Error,
};

/// Attempts to assign a flyout to the target XamlRoot before native ShowAt runs. The full Hide -> clear to null -> set sequence is attempted because clearing the association first is the only possible unlock path, thrown steps are swallowed and the final root decides the result.
FlyoutReRootResult TryReRootFlyout(Controls::Primitives::FlyoutBase const& flyout, XamlRoot const& targetRoot) {
    if (!flyout || !targetRoot) {
        return FlyoutReRootResult::Error;
    }

    try {
        XamlRoot currentRoot = nullptr;

        try {
            currentRoot = flyout.XamlRoot();
        } catch (...) { }

        if (currentRoot == targetRoot) {
            return FlyoutReRootResult::AlreadyMatching;
        }

        try {
            flyout.Hide();
        } catch (...) { }

        try {
            flyout.XamlRoot(XamlRoot{nullptr});
        } catch (...) { }

        try {
            flyout.XamlRoot(targetRoot);
        } catch (...) {  }

        XamlRoot afterRoot = nullptr;

        try {
            afterRoot = flyout.XamlRoot();
        } catch (...) {  }

        return afterRoot == targetRoot ? FlyoutReRootResult::ReRooted : FlyoutReRootResult::StillMismatched;
    } catch (...) {
        return FlyoutReRootResult::Error;
    }
}

/// Identity check against the per-island proxies, so the ShowAt hook lets the mod's own proxy shows pass straight through to the native implementation
bool IsOwnControlCenterProxyFlyout(Controls::Primitives::FlyoutBase const& flyout) {
    if (!flyout) {
        return false;
    }

    for (const auto& entry : g_controlCenterProxyFlyouts.entries) {
        try {
            if (entry.proxy && flyout == entry.proxy.try_as<Controls::Primitives::FlyoutBase>()) {
                return true;
            }
        } catch (...) { }
    }

    return false;
}

/// Returns the island's proxy entry, creating the proxy MenuFlyout on first use. The proxy's XamlRoot is set before its first show, which is the only moment the property is settable and locks it to exactly the island it must serve.
ControlCenterProxyFlyoutEntry* GetOrCreateControlCenterProxy(XamlRoot const& root) {
    if (!root) {
        return nullptr;
    }

    for (auto& entry : g_controlCenterProxyFlyouts.entries) {
        if (entry.proxyRoot == root) {
            return &entry;
        }
    }

    try {
        Controls::MenuFlyout proxy;
        proxy.XamlRoot(root);

        ControlCenterProxyFlyoutEntry entry;
        entry.proxy = proxy;
        entry.proxyRoot = root;
        g_controlCenterProxyFlyouts.entries.push_back(entry);

        return &g_controlCenterProxyFlyouts.entries.back();
    } catch (...) {
        return nullptr;
    }
}

/// Returns any menu items borrowed into per-island proxy flyouts back to their original cached MenuFlyout owners before any other control-center menu opens.
void ReturnAllControlCenterProxyItems() {
    for (auto& entry : g_controlCenterProxyFlyouts.entries) {
        if (!entry.itemsSource || !entry.proxy) {
            entry.itemsSource = nullptr;

            continue;
        }

        try {
            auto proxyItems = entry.proxy.Items();
            auto sourceItems = entry.itemsSource.Items();
            std::vector<Controls::MenuFlyoutItemBase> moved;

            uint32_t count = proxyItems.Size();

            for (uint32_t i = 0; i < count; i++) {
                moved.push_back(proxyItems.GetAt(i));
            }

            proxyItems.Clear();

            // Only hand the items back when the home menu is still empty. If Windows rebuilt its own items in the meantime, keep ours out to avoid duplicating the whole menu.
            if (sourceItems.Size() == 0) {
                for (const auto& item : moved) {
                    sourceItems.Append(item);
                }
            }
        } catch (...) {  }

        entry.itemsSource = nullptr;
    }
}

/// Shows a locked cached control-center menu through the target island's proxy MenuFlyout, moving native menu items temporarily so command handlers remain intact.
bool ShowControlCenterMenuViaProxy(Controls::Primitives::FlyoutBase const& cachedFlyout, FrameworkElement const& targetElement, XamlRoot const& targetRoot) {
    auto cachedMenu = cachedFlyout.try_as<Controls::MenuFlyout>();

    if (!cachedMenu || !targetElement) {
        return false;
    }

    ControlCenterProxyFlyoutEntry* entry = GetOrCreateControlCenterProxy(targetRoot);

    if (!entry || !entry -> proxy) {
        return false;
    }

    try {
        auto proxyItems = entry -> proxy.Items();

        if (proxyItems.Size() != 0) {
            // ReturnAllControlCenterProxyItems should have emptied it. If not, refuse rather than mix two menus.
            return false;
        }

        auto sourceItems = cachedMenu.Items();
        std::vector<Controls::MenuFlyoutItemBase> moved;
        uint32_t count = sourceItems.Size();

        for (uint32_t i = 0; i < count; i++) {
            moved.push_back(sourceItems.GetAt(i));
        }

        if (moved.empty()) {
            return false;
        }

        sourceItems.Clear();

        for (const auto& item : moved) {
            proxyItems.Append(item);
        }

        entry -> itemsSource = cachedMenu;
        // Re-enters the ShowAt hook, where IsOwnControlCenterProxyFlyout short-circuits to the native show on the correct island
        entry -> proxy.ShowAt(targetElement);

        return true;
    } catch (...) {
        return false;
    }
}

/// Shared ShowAt-hook implementation for control-center flyouts. Returns true when native ShowAt must be suppressed because the menu was handled through the proxy path or cannot be shown safely.
bool PrepareControlCenterFlyoutShowAt(void* flyoutAbi, void* targetAbi, PCWSTR source) {
    if (IsModUnloading() || !flyoutAbi || !targetAbi) {
        return false;
    }

    try {
        winrt::Windows::Foundation::IInspectable targetInspectable{nullptr};
        winrt::copy_from_abi(targetInspectable, targetAbi);
        DependencyObject targetElement = targetInspectable.try_as<DependencyObject>();

        if (!targetElement || !IsElementInsideSharedMenuSurface(targetElement)) {
            return false;
        }

        winrt::Windows::Foundation::IInspectable flyoutInspectable{nullptr};
        winrt::copy_from_abi(flyoutInspectable, flyoutAbi);
        auto flyout = flyoutInspectable.try_as<Controls::Primitives::FlyoutBase>();

        if (!flyout) {
            return false;
        }

        // Our own proxy showing itself on its island : let the native ShowAt run and never touch its borrowed items
        if (IsOwnControlCenterProxyFlyout(flyout)) {
            return false;
        }

        // Any non-proxy control-center menu is about to open : first hand every borrowed item set back to its home flyout so a home-island menu is never empty
        ReturnAllControlCenterProxyItems();

        XamlRoot targetRoot = nullptr;

        if (UIElement targetUiElement = targetElement.try_as<UIElement>()) {
            targetRoot = targetUiElement.XamlRoot();
        }

        FlyoutReRootResult result = TryReRootFlyout(flyout, targetRoot);

        // AlreadyMatching/ReRooted : the flyout can show natively on the target island
        if (result == FlyoutReRootResult::AlreadyMatching || result == FlyoutReRootResult::ReRooted) {
            Wh_Log(
                L"control center flyout %s "
                L"result=%s suppress=0",
                source,
                result == FlyoutReRootResult::AlreadyMatching ? L"already-matching" : L"re-rooted"
            );

            return false;
        }

        // Locked to another island : show the menu through this island's proxy instead. The native ShowAt is suppressed either way so it can never crash.
        FrameworkElement targetElementFe = targetElement.try_as<FrameworkElement>();
        bool shownViaProxy = ShowControlCenterMenuViaProxy(flyout, targetElementFe, targetRoot);

        if (!shownViaProxy) {
            Wh_Log(L"suppressed cross-island flyout class=%s target=%s: no compatible MenuFlyout proxy, native ShowAt would be unsafe", winrt::get_class_name(flyout).c_str(), targetElementFe ? targetElementFe.Name().c_str() : L"<unknown>");
        }

        Wh_Log(
            L"control center flyout %s "
            L"result=locked viaProxy=%d suppress=1",
            source, shownViaProxy
        );

        return true;
    } catch (...) {
        Wh_Log(L"failed to prepare control center flyout %s", source);
    }

    return false;
}

/// Reads a function pointer from a WinRT ABI interface vtable slot, optionally returning the vtable address for diagnostics.
void* GetAbiVtableSlotFunction(void* interfaceAbi, size_t slotIndex, void*** vtableOut = nullptr) {
    if (!interfaceAbi) {
        return nullptr;
    }

    void** vtable = *reinterpret_cast<void***>(interfaceAbi);

    if (vtableOut) {
        *vtableOut = vtable;
    }

    return vtable ? vtable[slotIndex] : nullptr;
}

/// Finds an already requested ShowAt hook for a concrete implementation target, used to deduplicate interfaces that share the same function.
FlyoutShowAtFunctionHook* FindShowAtHookByTarget(void* target) {
    FlyoutShowAtFunctionHook* hooks[] = {
        &g_menuFlyoutShowAtSlot,
        &g_menuFlyoutShowAtWithOptionsSlot,
        &g_plainFlyoutShowAtSlot,
        &g_plainFlyoutShowAtWithOptionsSlot,
    };

    for (FlyoutShowAtFunctionHook* hook : hooks) {
        if (hook -> target == target && hook -> requested) {
            return hook;
        }
    }

    return nullptr;
}

/// Resolves a ShowAt implementation function from a throwaway flyout interface and queues a regular Windhawk function hook for it.
bool RequestFlyoutShowAtFunctionHook(void* interfaceAbi, size_t slotIndex, void* hookFunction, FlyoutShowAtFunctionHook* state, PCWSTR label, bool withOptions) {
    if (!interfaceAbi || state -> target) {
        return false;
    }

    void* targetFunction = GetAbiVtableSlotFunction(interfaceAbi, slotIndex);

    if (!targetFunction) {
        Wh_Log(L"showat function hook skipped label=%s reason=no-target", label);

        return false;
    }

    if (FlyoutShowAtFunctionHook* existing = FindShowAtHookByTarget(targetFunction)) {
        state -> target = targetFunction;
        state -> original = existing -> original;
        state -> hook = hookFunction;
        state -> label = label;
        state -> slotIndex = slotIndex;
        state -> withOptions = withOptions;

        if (existing -> withOptions != withOptions) {
            Wh_Log(
                L"showat function hook duplicate incompatible label=%s "
                L"existing=%s fn=0x%p existingWithOptions=%d withOptions=%d",
                label,
                existing -> label,
                targetFunction,
                existing -> withOptions,
                withOptions
            );
        } else {
            Wh_Log(
                L"showat function hook duplicate label=%s existing=%s "
                L"fn=0x%p original=0x%p",
                label,
                existing -> label,
                targetFunction,
                existing -> original
            );
        }

        return false;
    }

    state -> target = targetFunction;
    state -> hook = hookFunction;
    state -> label = label;
    state -> slotIndex = slotIndex;
    state -> withOptions = withOptions;

    Wh_SetFunctionHook(targetFunction, hookFunction, &state -> original);
    state -> requested = true;

    return true;
}

/// Regular function hook for IFlyoutBase::ShowAt target used by MenuFlyout. Returns S_OK without showing when the control-center preparation decided to suppress.
int32_t __stdcall MenuFlyout_ShowAt_FunctionHook(void* pThis, void* placementTarget) {
    if (PrepareControlCenterFlyoutShowAt(pThis, placementTarget, L"ShowAt")) {
        return 0;
    }

    if (!g_menuFlyoutShowAtSlot.original) {
        Wh_Log(L"showat original missing label=MenuFlyout.IFlyoutBase.ShowAt");

        return 0;
    }

    return reinterpret_cast<FlyoutBase_ShowAt_t>(g_menuFlyoutShowAtSlot.original)(pThis, placementTarget);
}

/// Regular function hook for IFlyoutBase5::ShowAt(options) target used by MenuFlyout
int32_t __stdcall MenuFlyout_ShowAtWithOptions_FunctionHook(void* pThis, void* placementTarget, void* showOptions) {
    if (PrepareControlCenterFlyoutShowAt(pThis, placementTarget, L"ShowAt(options)")) {
        return 0;
    }

    if (!g_menuFlyoutShowAtWithOptionsSlot.original) {
        Wh_Log(L"showat original missing label=MenuFlyout.IFlyoutBase5.ShowAt(options)");

        return 0;
    }

    return reinterpret_cast<FlyoutBase_ShowAtWithOptions_t>(g_menuFlyoutShowAtWithOptionsSlot.original)(pThis, placementTarget, showOptions);
}

/// Regular function hook for IFlyoutBase::ShowAt target used by Flyout
int32_t __stdcall Flyout_ShowAt_FunctionHook(void* pThis, void* placementTarget) {
    if (PrepareControlCenterFlyoutShowAt(pThis, placementTarget, L"ShowAt")) {
        return 0;
    }

    if (!g_plainFlyoutShowAtSlot.original) {
        Wh_Log(L"showat original missing label=Flyout.IFlyoutBase.ShowAt");

        return 0;
    }

    return reinterpret_cast<FlyoutBase_ShowAt_t>(g_plainFlyoutShowAtSlot.original)(pThis, placementTarget);
}

/// Regular function hook for IFlyoutBase5::ShowAt(options) target used by Flyout
int32_t __stdcall Flyout_ShowAtWithOptions_FunctionHook(void* pThis, void* placementTarget, void* showOptions) {
    if (PrepareControlCenterFlyoutShowAt(pThis, placementTarget, L"ShowAt(options)")) {
        return 0;
    }

    if (!g_plainFlyoutShowAtWithOptionsSlot.original) {
        Wh_Log(L"showat original missing label=Flyout.IFlyoutBase5.ShowAt(options)");

        return 0;
    }

    return reinterpret_cast<FlyoutBase_ShowAtWithOptions_t>(g_plainFlyoutShowAtWithOptionsSlot.original)(pThis, placementTarget, showOptions);
}

/// Must run on the taskbar thread because XAML objects can only be created where a XAML core is initialized. Throwaway MenuFlyout/Flyout instances expose the class vtables shared by every instance of those classes, including the SystemTray-cached menus.
void EnsureFlyoutShowAtFunctionHooks() {
    if (g_flyoutShowAtHooksInstalled.load(std::memory_order_acquire) || IsModUnloading()) {
        return;
    }

    try {
        Controls::MenuFlyout menuFlyout;
        Controls::Flyout plainFlyout;
        auto menuFlyoutBase = menuFlyout.as<Controls::Primitives::FlyoutBase>();
        auto plainFlyoutBase = plainFlyout.as<Controls::Primitives::FlyoutBase>();
        auto menuFlyoutBase5 = menuFlyout.try_as<Controls::Primitives::IFlyoutBase5>();
        auto plainFlyoutBase5 = plainFlyout.try_as<Controls::Primitives::IFlyoutBase5>();

        void* menuFlyoutShowAtTarget = GetAbiVtableSlotFunction(winrt::get_abi(menuFlyoutBase), kFlyoutBaseShowAtSlot);
        void* menuFlyoutShowAtWithOptionsTarget = GetAbiVtableSlotFunction(winrt::get_abi(menuFlyoutBase5), kFlyoutBase5ShowAtSlot);
        void* plainFlyoutShowAtTarget = GetAbiVtableSlotFunction(winrt::get_abi(plainFlyoutBase), kFlyoutBaseShowAtSlot);
        void* plainFlyoutShowAtWithOptionsTarget = GetAbiVtableSlotFunction(winrt::get_abi(plainFlyoutBase5), kFlyoutBase5ShowAtSlot);

        if (
            (menuFlyoutShowAtTarget && menuFlyoutShowAtTarget == menuFlyoutShowAtWithOptionsTarget)
            || (menuFlyoutShowAtTarget && menuFlyoutShowAtTarget == plainFlyoutShowAtWithOptionsTarget)
            || (plainFlyoutShowAtTarget && plainFlyoutShowAtTarget == menuFlyoutShowAtWithOptionsTarget)
            || (plainFlyoutShowAtTarget && plainFlyoutShowAtTarget == plainFlyoutShowAtWithOptionsTarget)
        ) {
            Wh_Log(
                L"showat function hook skipped reason=incompatible-shared-target "
                L"menuShowAt=0x%p menuOptions=0x%p flyoutShowAt=0x%p flyoutOptions=0x%p",
                menuFlyoutShowAtTarget,
                menuFlyoutShowAtWithOptionsTarget,
                plainFlyoutShowAtTarget,
                plainFlyoutShowAtWithOptionsTarget
            );

            return;
        }

        int requested = 0;

        requested += RequestFlyoutShowAtFunctionHook(winrt::get_abi(menuFlyoutBase), kFlyoutBaseShowAtSlot, reinterpret_cast<void*>(MenuFlyout_ShowAt_FunctionHook), &g_menuFlyoutShowAtSlot, L"MenuFlyout.IFlyoutBase.ShowAt", false);
        requested += RequestFlyoutShowAtFunctionHook(winrt::get_abi(menuFlyoutBase5), kFlyoutBase5ShowAtSlot, reinterpret_cast<void*>(MenuFlyout_ShowAtWithOptions_FunctionHook), &g_menuFlyoutShowAtWithOptionsSlot, L"MenuFlyout.IFlyoutBase5.ShowAt(options)", true);
        requested += RequestFlyoutShowAtFunctionHook(winrt::get_abi(plainFlyoutBase), kFlyoutBaseShowAtSlot, reinterpret_cast<void*>(Flyout_ShowAt_FunctionHook), &g_plainFlyoutShowAtSlot, L"Flyout.IFlyoutBase.ShowAt", false);
        requested += RequestFlyoutShowAtFunctionHook(winrt::get_abi(plainFlyoutBase5), kFlyoutBase5ShowAtSlot, reinterpret_cast<void*>(Flyout_ShowAtWithOptions_FunctionHook), &g_plainFlyoutShowAtWithOptionsSlot, L"Flyout.IFlyoutBase5.ShowAt(options)", true);

        if (requested > 0) {
            Wh_ApplyHookOperations();
        }

        g_flyoutShowAtHooksInstalled.store(true, std::memory_order_release);

        Wh_Log(L"hooked FlyoutBase ShowAt function targets requested=%d applied=%d", requested, requested > 0);
    } catch (...) {
        Wh_Log(L"failed to hook FlyoutBase ShowAt function targets");
    }
}

/// Unload counterpart of EnsureFlyoutShowAtFunctionHooks, run on the taskbar thread : returns borrowed proxy items and drops the proxies. Function hooks are pass-through once unloading starts and Windhawk removes them with the mod.
void RemoveFlyoutShowAtFunctionHooks() {
    // Return any items currently borrowed into proxies so the native cached menus are whole again, then drop the proxies.
    ReturnAllControlCenterProxyItems();
    g_controlCenterProxyFlyouts.entries.clear();

    g_flyoutShowAtHooksInstalled.store(false, std::memory_order_release);
}

// The per-glyph control-center context menus (network, volume, battery) and the system icon menus (language, IME, pen) resolve their target through per-item state that follows the most recent ItemsSource attach. One shared items source feeds every taskbar's copy of the surface, so only the island bound last can open those menus safely : pressing the right button on any other taskbar touches that per-item state from a foreign island and Explorer dies inside native XAML, before the taskbar window receives any parent-level message. Re-attaching the items source moves the ownership to a taskbar's island, the same way the per-taskbar notification/date-time button works natively because Windows gives each island its own items.
/// Moves one shared menu surface's ownership to a taskbar island by re-attaching its shared ItemsSource
void MoveSharedMenuSurfaceOwnershipToTaskbar(HWND taskbarWnd, SharedMenuSurface surface, PCWSTR source) {
    if (SharedMenuSurfaceOwner(surface) == taskbarWnd) {
        return;
    }

    try {
        XamlRoot xamlRoot = GetAnyTaskbarXamlRoot(taskbarWnd);
        TrayElementsView view;

        if (!xamlRoot || !CollectTrayElements(xamlRoot, taskbarWnd, &view, L"menu ownership")) {
            return;
        }

        if (!ReattachSharedMenuSurfaceItems(view, surface, L"context ownership")) {
            return;
        }

        SharedMenuSurfaceOwner(surface) = taskbarWnd;

        Wh_Log(
            L"moved %s context ownership to monitor %d via %s",
            SharedMenuSurfaceToString(surface), GetMonitorIndexForWindow(taskbarWnd), source
        );
    } catch (...) {
        Wh_Log(L"failed to move %s context ownership via %s", SharedMenuSurfaceToString(surface), source);
    }
}

// Pre-arms the menu ownership as soon as the pointer reaches a non-owner shared surface. Click-time transfer is too late : crash logs showed the lethal press dying inside the island's input processing before the taskbar window received any message, so the transfer must already be done when the hover or press input reaches the island.
/// Pre-arms menu ownership for a taskbar when the pointer is inside one of its shared menu surfaces and no mouse button is currently held
void PreArmSharedMenuSurfaceOwnershipForTaskbar(HWND taskbarRootWnd, POINT screenPoint, PCWSTR source) {
    if (!taskbarRootWnd || !IsTaskbarWindow(taskbarRootWnd)) {
        return;
    }

    bool ownsEverySurface = true;

    for (HWND owner : g_sharedMenuSurfaceOwners) {
        ownsEverySurface &= owner == taskbarRootWnd;
    }

    if (ownsEverySurface) {
        return;
    }

    // XAML islands must only be touched from their owning thread. Input for the taskbar islands is dispatched on the taskbar thread, so this only filters pathological senders.
    if (GetWindowThreadProcessId(taskbarRootWnd, nullptr) != GetCurrentThreadId()) {
        return;
    }

    POINT clientPoint = screenPoint;
    SharedMenuSurface surface = SharedMenuSurface::ControlCenter;

    if (!ScreenToClient(taskbarRootWnd, &clientPoint) || !HitTestSharedMenuSurface(taskbarRootWnd, clientPoint, &surface)) {
        return;
    }

    MoveSharedMenuSurfaceOwnershipToTaskbar(taskbarRootWnd, surface, source);
}

/// Right-click/context handler on the taskbar window itself : logs the click breadcrumb and performs the last-resort ownership transfer when the hover/dispatch pre-arm did not already run
void PrepareSharedMenuSurfaceOwnership(HWND taskbarWnd, UINT uMsg, WPARAM wParam, LPARAM lParam) {
    POINT clientPoint = {};
    SharedMenuSurface surface = SharedMenuSurface::ControlCenter;

    if (!TryGetTaskbarContextClientPoint(taskbarWnd, uMsg, wParam, lParam, &clientPoint) || !HitTestSharedMenuSurface(taskbarWnd, clientPoint, &surface)) {
        return;
    }

    Wh_Log(
        L"%s right-click/context "
        L"fall-through monitor=%d contextOwner=%d message=0x%04X "
        L"point=(%ld,%ld)",
        SharedMenuSurfaceToString(surface),
        GetMonitorIndexForWindow(taskbarWnd),
        SharedMenuSurfaceOwner(surface) == taskbarWnd,
        uMsg, clientPoint.x, clientPoint.y
    );

    MoveSharedMenuSurfaceOwnershipToTaskbar(taskbarWnd, surface, L"right-click notification");
}

/// Every window message treated as right-click/context input, including the parent-level notification generated when a child (XAML island input window) receives the press
bool IsRightClickOrContextMenuMessage(UINT uMsg, WPARAM wParam) {
    return uMsg == WM_RBUTTONDOWN
        || uMsg == WM_RBUTTONUP
        || uMsg == WM_NCRBUTTONDOWN
        || uMsg == WM_NCRBUTTONUP
        || uMsg == WM_CONTEXTMENU
        || (uMsg == WM_PARENTNOTIFY && (LOWORD(wParam) == WM_RBUTTONDOWN || LOWORD(wParam) == WM_RBUTTONUP));
}

/// WM_POINTER messages that carry screen coordinates in lParam
bool IsPointerCoordinateMessage(UINT uMsg) {
    return uMsg == WM_POINTERDOWN
        || uMsg == WM_POINTERUP
        || uMsg == WM_POINTERUPDATE;
}

/// True for pointer messages with the second (right) button engaged
bool IsSecondButtonPointerMessage(UINT uMsg, WPARAM wParam) {
    return IsPointerCoordinateMessage(uMsg) && IS_POINTER_SECONDBUTTON_WPARAM(wParam);
}

/// Computes the screen anchor stored in a flyout context : the click point or for hidden-tray clicks the center of the measured chevron, so the overflow flyout opens at the chevron even when the click landed in the hit slop
bool GetNativeFlyoutAnchorPoint(HWND hWnd, LPARAM lParam, WPARAM flyoutKind, POINT* anchorPoint) {
    POINT point = {GET_X_LPARAM(lParam), GET_Y_LPARAM(lParam)};
    TaskbarTrayLayout layout;

    if (flyoutKind == kNativeHiddenTray && TryGetTaskbarTrayLayout(hWnd, &layout) && !IsRectEmpty(&layout.rects.chevron)) {
        point.x = layout.rects.chevron.left + (layout.rects.chevron.right - layout.rects.chevron.left) / 2;
        point.y = layout.rects.chevron.top + (layout.rects.chevron.bottom - layout.rects.chevron.top) / 2;
    }

    if (!ClientToScreen(hWnd, &point)) {
        return false;
    }

    *anchorPoint = point;

    if (flyoutKind == kNativeHiddenTray) {
        Wh_Log(
            L"anchored hidden tray flyout at "
            L"(%ld,%ld) for monitor %d",
            point.x, point.y, GetMonitorIndexForWindow(hWnd)
        );
    }

    return true;
}

/// Clears only the cross-process seqlock state. Hot read paths use this on expiry/dead-monitor cleanup so they don't mutate the process-local mirror.
LONG ClearSharedProxyFlyoutMonitorState() {
    BeginSharedProxyStateWrite();
    g_sharedProxyState.proxyFlyoutMonitor.store(nullptr, std::memory_order_release);
    g_sharedProxyState.proxyFlyoutUntilTick = 0;
    g_sharedProxyState.proxyFlyoutMonitorIndex = 0;
    g_sharedProxyState.proxyFlyoutKind = 0;
    g_sharedProxyState.proxyFlyoutTaskbarWnd = 0;
    g_sharedProxyState.proxyFlyoutAnchorValid = 0;
    g_sharedProxyState.proxyFlyoutAnchorX = 0;
    g_sharedProxyState.proxyFlyoutAnchorY = 0;
    g_sharedProxyState.proxyFlyoutTaskbarRectValid = 0;
    g_sharedProxyState.proxyFlyoutTaskbarLeft = 0;
    g_sharedProxyState.proxyFlyoutTaskbarTop = 0;
    g_sharedProxyState.proxyFlyoutTaskbarRight = 0;
    g_sharedProxyState.proxyFlyoutTaskbarBottom = 0;
    g_sharedProxyState.proxyFlyoutTargetDpi = 0;
    return EndSharedProxyStateWrite();
}

/// Drops an armed context when the user left-clicks outside the copied surfaces, so a stale monitor cannot drag the next flyout to the wrong screen
void ClearStaleFlyoutContextBeforeTaskbarClick(HWND taskbarWnd) {
    HMONITOR activeMonitor = GetActiveProxyFlyoutMonitor(true);

    if (!activeMonitor) {
        return;
    }

    HMONITOR taskbarMonitor = GetActualMonitorFromWindow(taskbarWnd, MONITOR_DEFAULTTONEAREST);

    if (!taskbarMonitor) {
        return;
    }

    Wh_Log(
        L"clearing stale flyout monitor context "
        L"before non-target taskbar click monitor=%d active=%d",
        GetMonitorIndex(taskbarMonitor), GetMonitorIndex(activeMonitor)
    );

    ClearSharedProxyFlyoutMonitorState();
}

/// Drops an armed context when right-click/context input arrives : context menus must stay fully native and never inherit a left-click flyout's monitor redirection
void ClearFlyoutMonitorContextForContextMenu(UINT uMsg, WPARAM wParam, PCWSTR reason) {
    bool contextInput = IsRightClickOrContextMenuMessage(uMsg, wParam) || IsSecondButtonPointerMessage(uMsg, wParam);

    if (!contextInput || !GetActiveProxyFlyoutMonitor(true)) {
        return;
    }

    Wh_Log(
        L"clearing flyout monitor context "
        L"before native right-click/context menu fall-through from %s "
        L"message=0x%04X",
        reason,
        uMsg
    );

    ClearSharedProxyFlyoutMonitorState();
}

/// Dispatch-loop guard : clears flyout contexts for right-click messages that travel through child/bridge HWNDs and would bypass the taskbar subclass
void InspectRetrievedMessageForFlyoutCancel(const MSG* msg, PCWSTR source) {
    if (!msg) {
        return;
    }

    ClearFlyoutMonitorContextForContextMenu(msg -> message, msg -> wParam, source);
}

/// Runs in the dispatch path before the target window procedure sees the message. This is the last safe moment to move the shared menu ownership for hover and right-press input headed into a taskbar island.
void PreArmSharedMenuSurfaceOwnershipForMessage(const MSG* msg) {
    // The ownership transfer only matters for the shared menu surfaces, skip the per-mouse-message work entirely when none is managed
    if (!msg -> hwnd || !IsExplorerTarget() || (!WantsControlCenter() && !WantsTray())) {
        return;
    }

    bool clientCoordinates;

    switch (msg -> message) {
        case WM_MOUSEMOVE:
            if (msg -> wParam & (MK_LBUTTON | MK_RBUTTON)) {
                return;
            }
 
            clientCoordinates = true;
 
            break;
        case WM_RBUTTONDOWN:
            clientCoordinates = true;
 
            break;
        case WM_POINTERUPDATE:
            if (IS_POINTER_FLAG_SET_WPARAM(msg -> wParam, POINTER_MESSAGE_FLAG_FIRSTBUTTON) || IS_POINTER_SECONDBUTTON_WPARAM(msg -> wParam)) {
                return;
            }
 
            clientCoordinates = false;
 
            break;
        case WM_POINTERDOWN:
            if (!IS_POINTER_SECONDBUTTON_WPARAM(msg -> wParam)) {
                return;
            }
 
            clientCoordinates = false;
 
            break;
        default:
            return;
    }

    HWND rootWnd = GetAncestor(msg -> hwnd, GA_ROOT);

    if (!rootWnd) {
        return;
    }

    POINT screenPoint = {GET_X_LPARAM(msg -> lParam), GET_Y_LPARAM(msg -> lParam)};

    if (clientCoordinates && !ClientToScreen(msg -> hwnd, &screenPoint)) {
        return;
    }

    PreArmSharedMenuSurfaceOwnershipForTaskbar(rootWnd, screenPoint, L"input dispatch");
}

/// Input messages whose dispatch can make XAML raise tray clicks, drags, hover or keyboard invocations : keyboard, mouse, pointer/touch and the timers XAML uses for press-and-hold
bool IsTrayInputMessage(UINT message) {
    return (message >= WM_KEYFIRST && message <= WM_KEYLAST)
        || (message >= WM_MOUSEFIRST && message <= WM_MOUSELAST)
        || (message >= 0x0238 && message <= 0x0257)
        || message == WM_TIMER
        || message == WM_CONTEXTMENU;
}

/// Publishes the taskbar whose island is dispatching the current input message for the duration of the dispatch (see g_inputDispatchTaskbarWnd). Nested dispatches restore the outer value.
struct InputDispatchTaskbarScope {
    HWND previousTaskbarWnd;

    explicit InputDispatchTaskbarScope(HWND taskbarWnd) : previousTaskbarWnd(g_inputDispatchTaskbarWnd) {
        g_inputDispatchTaskbarWnd = taskbarWnd;
    }

    ~InputDispatchTaskbarScope() {
        g_inputDispatchTaskbarWnd = previousTaskbarWnd;
    }
};

/// user32 hook on the message dispatch loop : clears flyout contexts on right-click input, pre-arms shared-surface ownership before the target window procedure runs and publishes which taskbar island the input belongs to
LRESULT WINAPI DispatchMessageW_Hook(const MSG* lpMsg) {
    if (IsModUnloading() || !lpMsg) {
        return DispatchMessageW_Original(lpMsg);
    }

    if (IsExplorerTarget() && (lpMsg -> message == WM_KEYDOWN || lpMsg -> message == WM_SYSKEYDOWN)) {
        ProxyFlyoutContext previous;

        if (TryGetActiveProxyFlyoutContext(&previous, true) && previous.kind == kNativeSystemPanel) {
            ClearSharedProxyFlyoutMonitorState();
        }
    }

    InspectRetrievedMessageForFlyoutCancel(lpMsg, L"DispatchMessageW");
    PreArmSharedMenuSurfaceOwnershipForMessage(lpMsg);

    HWND dispatchTaskbarWnd = nullptr;

    if (lpMsg -> hwnd && IsExplorerTarget() && IsTrayInputMessage(lpMsg -> message)) {
        HWND rootWnd = GetAncestor(lpMsg -> hwnd, GA_ROOT);

        if (IsTaskbarWindow(rootWnd)) {
            dispatchTaskbarWnd = rootWnd;
        }
    }

    // An island can handle the pointer before the parent taskbar receives WM_PARENTNOTIFY
    if (dispatchTaskbarWnd) {
        bool pressed = lpMsg -> message == WM_LBUTTONDOWN ||
            (lpMsg -> message == WM_POINTERDOWN && IS_POINTER_FLAG_SET_WPARAM(lpMsg -> wParam, POINTER_MESSAGE_FLAG_FIRSTBUTTON));
        bool released = lpMsg -> message == WM_LBUTTONUP;

        if (lpMsg -> message == WM_POINTERUP) {
            POINTER_INFO info{};
            released = GetPointerInfo(GET_POINTERID_WPARAM(lpMsg -> wParam), &info) && info.ButtonChangeType == POINTER_CHANGE_FIRSTBUTTON_UP;
        }

        if (pressed || released) {
            POINT client = lpMsg -> pt;
            ProxyFlyoutContext previous;
            bool hadSystemPress = TryGetActiveProxyFlyoutContext(&previous, true) && previous.kind == kNativeSystemPanel;

            if (ScreenToClient(dispatchTaskbarWnd, &client) && HitTestProxyFlyout(dispatchTaskbarWnd, client) == kNativeSystemPanel) {
                if (pressed || !hadSystemPress || previous.taskbarWnd != dispatchTaskbarWnd) {
                    BeginNativeFlyoutMonitorContext(dispatchTaskbarWnd, L"system icon dispatch", kNativeSystemPanel, &lpMsg -> pt);
                }
            } else if (hadSystemPress) {
                ClearSharedProxyFlyoutMonitorState();
            }
        }
    }

    InputDispatchTaskbarScope dispatchScope(dispatchTaskbarWnd);

    return DispatchMessageW_Original(lpMsg);
}

/// Resets per-session interaction state : the armed flyout context, sticky popup placements, the last tray icon interaction and shared-surface ownership tracking
void ClearProxyRuntimeState() {
    ClearSharedProxyFlyoutMonitorState();
    ClearStickyPlacement(nullptr);
    g_lastTrayIconInteraction = {};
    ClearSharedMenuSurfaceOwners(nullptr);
}

/// Empties the heap-backed primary binding caches and island records. Called on reload/settings paths only, never during process detach, so COM releases cannot run at an unsafe time.
void ClearCachedXamlBindings() {
    g_primaryNotificationAreaIconsBinding = {};
    g_primaryNotifyIconStackBinding = {};
    g_primaryNotifyIconStackChildBinding = {};
    g_primaryNotifyIconStackListViewBinding = {};
    g_primaryControlCenterButtonBinding = {};
    g_primaryMainStackBinding = {};
    g_primaryMainStackListViewBinding = {};
    g_primaryNonActivatableStackBinding = {};
    g_primaryNonActivatableStackListViewBinding = {};
    g_primarySystemIconStacks = {};
    g_taskbarIslands.entries.clear();
    g_taskbarIslands.otherRoots.clear();
    ClearSharedMenuSurfaceOwners(nullptr);
}

/// Invalidates all pending deferred-apply retries by bumping the generation and kills the active retry timer if any
void CancelDeferredApplySettings() {
    g_deferredApplyGeneration.fetch_add(1, std::memory_order_acq_rel);

    if (g_deferredApplyTimerWnd) {
        KillTimer(g_deferredApplyTimerWnd, kDeferredApplySettingsTimerId);
    }

    g_deferredApplyTimerWnd = nullptr;
    g_deferredApplyTimerGeneration = 0;
    g_deferredApplyRetryIndex = 0;
}

/// Kills the deferred-apply retry timer when this taskbar window owns it
void CancelTaskbarTimers(HWND hWnd) {
    if (!hWnd) {
        return;
    }

    if (g_deferredApplyTimerWnd == hWnd) {
        KillTimer(hWnd, kDeferredApplySettingsTimerId);
        g_deferredApplyTimerWnd = nullptr;
        g_deferredApplyTimerGeneration = 0;
        g_deferredApplyRetryIndex = 0;
    }
}

/// Arms the next bounded startup retry on the taskbar window, using the mod-unique timer id (small ids can collide with Explorer's own taskbar timers and must never be used)
/// @return false once the retry schedule is exhausted
bool ScheduleNextDeferredApplySettingsTimer(HWND taskbarWnd) {
    if (!taskbarWnd || IsModUnloading() || g_deferredApplyRetryIndex >= ARRAYSIZE(kDeferredApplyRetryDelaysMs)) {
        g_deferredApplyTimerWnd = nullptr;
        g_deferredApplyTimerGeneration = 0;
        g_deferredApplyRetryIndex = 0;

        return false;
    }

    DWORD delayMs = kDeferredApplyRetryDelaysMs[g_deferredApplyRetryIndex];

    if (!SetTimer(taskbarWnd, kDeferredApplySettingsTimerId, delayMs, nullptr)) {
        Wh_Log(
            L"failed to schedule deferred apply "
            L"timer error=%lu",
            GetLastError()
        );
        g_deferredApplyTimerWnd = nullptr;
        g_deferredApplyTimerGeneration = 0;
        g_deferredApplyRetryIndex = 0;

        return false;
    }

    Wh_Log(
        L"scheduled deferred apply retry %u "
        L"after %lu ms generation=%ld hwnd=0x%p",
        static_cast<unsigned>(g_deferredApplyRetryIndex + 1),
        delayMs, g_deferredApplyTimerGeneration, taskbarWnd
    );

    return true;
}

/// Retry-timer callback : re-applies settings (the taskbar/XAML tree may have appeared late during startup) and schedules the next retry while the generation is still current
void HandleDeferredApplySettingsTimer(HWND taskbarWnd) {
    KillTimer(taskbarWnd, kDeferredApplySettingsTimerId);

    if (IsModUnloading() || taskbarWnd != g_deferredApplyTimerWnd || !g_deferredApplyTimerGeneration || g_deferredApplyTimerGeneration != g_deferredApplyGeneration.load(std::memory_order_acquire)) {
        return;
    }

    if (g_deferredApplyRetryIndex >= ARRAYSIZE(kDeferredApplyRetryDelaysMs)) {
        g_deferredApplyTimerWnd = nullptr;
        g_deferredApplyTimerGeneration = 0;
        g_deferredApplyRetryIndex = 0;

        return;
    }

    DWORD delayMs = kDeferredApplyRetryDelaysMs[g_deferredApplyRetryIndex];

    Wh_Log(
        L"deferred apply retry from taskbar "
        L"timer %u after %lu ms generation=%ld hwnd=0x%p",
        static_cast<unsigned>(g_deferredApplyRetryIndex + 1),
        delayMs, g_deferredApplyTimerGeneration, taskbarWnd
    );

    // Startup retries wait for XAML content, a synthetic display change on every retry can dismiss an app's open menu even when the layout already matches
    ApplySettingsFromTaskbarThread(nullptr);

    g_deferredApplyRetryIndex++;
    ScheduleNextDeferredApplySettingsTimer(taskbarWnd);
}

/// Arms the clicked-monitor flyout context : monitor, kind, tick deadline, optional anchor, taskbar rectangle and target DPI, stored locally and published through the shared seqlock so ShellHost redirects too
bool SetFlyoutMonitorContext(HWND taskbarWnd, DWORD durationMs, PCWSTR reason, WPARAM flyoutKind = 0, const POINT* anchorPoint = nullptr) {
    HMONITOR monitor = GetActualMonitorFromWindow(taskbarWnd, MONITOR_DEFAULTTONEAREST);

    if (!monitor) {
        return false;
    }

    int monitorIndex = GetMonitorIndex(monitor);
    DWORD untilTick = GetTickCount() + durationMs;
    UINT targetDpi = GetMonitorDpiOrDefault(monitor);

    if (!targetDpi) {
        targetDpi = GetWindowDpiOrDefault(taskbarWnd);
    }

    RECT taskbarRect = {};
    bool taskbarRectValid = GetWindowRect(taskbarWnd, &taskbarRect) != FALSE;

    int proxyFlyoutKind = static_cast<int>(flyoutKind);
    RECT proxyFlyoutTaskbarRect = {};

    BeginSharedProxyStateWrite();
    g_sharedProxyState.proxyFlyoutMonitor.store(monitor, std::memory_order_release);
    g_sharedProxyState.proxyFlyoutMonitorIndex = monitorIndex;
    g_sharedProxyState.proxyFlyoutUntilTick = untilTick;
    g_sharedProxyState.proxyFlyoutKind = proxyFlyoutKind;
    g_sharedProxyState.proxyFlyoutTaskbarWnd = reinterpret_cast<LONG_PTR>(taskbarWnd);
    g_sharedProxyState.proxyFlyoutTargetDpi = targetDpi;

    if (taskbarRectValid) {
        proxyFlyoutTaskbarRect = taskbarRect;
        g_sharedProxyState.proxyFlyoutTaskbarRectValid = 1;
        g_sharedProxyState.proxyFlyoutTaskbarLeft = taskbarRect.left;
        g_sharedProxyState.proxyFlyoutTaskbarTop = taskbarRect.top;
        g_sharedProxyState.proxyFlyoutTaskbarRight = taskbarRect.right;
        g_sharedProxyState.proxyFlyoutTaskbarBottom = taskbarRect.bottom;
    } else {
        g_sharedProxyState.proxyFlyoutTaskbarRectValid = 0;
        g_sharedProxyState.proxyFlyoutTaskbarLeft = 0;
        g_sharedProxyState.proxyFlyoutTaskbarTop = 0;
        g_sharedProxyState.proxyFlyoutTaskbarRight = 0;
        g_sharedProxyState.proxyFlyoutTaskbarBottom = 0;
    }

    if (anchorPoint) {
        g_sharedProxyState.proxyFlyoutAnchorValid = 1;
        g_sharedProxyState.proxyFlyoutAnchorX = anchorPoint -> x;
        g_sharedProxyState.proxyFlyoutAnchorY = anchorPoint -> y;
    } else {
        g_sharedProxyState.proxyFlyoutAnchorValid = 0;
        g_sharedProxyState.proxyFlyoutAnchorX = 0;
        g_sharedProxyState.proxyFlyoutAnchorY = 0;
    }

    LONG generation = EndSharedProxyStateWrite();

    Wh_Log(
        L"%s flyout monitor context monitor=%d "
        L"until tick=%lu generation=%ld kind=%d anchor=%d (%ld,%ld) "
        L"taskbar=(%ld,%ld,%ld,%ld) dpi=%u clicked=0x%p",
        reason, monitorIndex, untilTick,
        generation, static_cast<int>(flyoutKind),
        anchorPoint != nullptr,
        anchorPoint ? anchorPoint -> x : 0,
        anchorPoint ? anchorPoint -> y : 0,
        proxyFlyoutTaskbarRect.left, proxyFlyoutTaskbarRect.top,
        proxyFlyoutTaskbarRect.right,
        proxyFlyoutTaskbarRect.bottom, targetDpi,
        taskbarWnd
    );

    return true;
}

/// Arms a flyout context for a native control-center or hidden-tray click, with the kind-specific duration
void BeginNativeFlyoutMonitorContext(HWND taskbarWnd, PCWSTR reason, WPARAM flyoutKind, const POINT* anchorPoint) {
    if (flyoutKind == kNativeSystemPanel && anchorPoint) {
        // A child dispatch and its synchronous WM_PARENTNOTIFY describe the same mouse press
        static thread_local HWND lastTaskbar = nullptr;
        static thread_local LONG lastMessageTime = -1;
        LONG messageTime = GetMessageTime();
        ProxyFlyoutContext previous;

        if (taskbarWnd == lastTaskbar && lastMessageTime == messageTime && TryGetActiveProxyFlyoutContext(&previous, true) &&
            previous.kind == kNativeSystemPanel && previous.taskbarWnd == taskbarWnd && previous.anchorValid && previous.anchorPoint.x == anchorPoint->x && previous.anchorPoint.y == anchorPoint->y) {

            return;
        }

        lastTaskbar = taskbarWnd;
        lastMessageTime = messageTime;
    }

    DWORD durationMs = (flyoutKind == kNativeControlCenter)
        ? kNativeControlCenterMonitorContextMs
        : kNativeFlyoutMonitorContextMs;

    // No eager-clear timer on the taskbar window. The context expires lazily through proxyFlyoutUntilTick (checked by GetActiveProxyFlyoutMonitor) and SetTimer with a small id on Explorer's own taskbar windows could stomp a native Explorer timer, which the subclass would then swallow and kill : the prime suspect for the delayed right-click crashes on monitors 2/3.
    SetFlyoutMonitorContext(taskbarWnd, durationMs, reason, flyoutKind, anchorPoint);
}

LRESULT CALLBACK TaskbarSubclassProc(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam, DWORD_PTR);

/// Drops every per-taskbar record when a taskbar window is destroyed (hot-unplug, Explorer taskbar recreation) and removes the subclass
void ForgetDestroyedTaskbar(HWND hWnd) {
    ClearSharedMenuSurfaceOwners(hWnd);
    RemoveCachedTaskbarTrayLayout(hWnd);
    ForgetTaskbarIsland(hWnd);
    g_secondaryClockSwappedTaskbars.erase(
        std::remove(g_secondaryClockSwappedTaskbars.begin(), g_secondaryClockSwappedTaskbars.end(), hWnd),
        g_secondaryClockSwappedTaskbars.end()
    );

    if (g_lastTrayIconInteraction.taskbarWnd == hWnd) {
        g_lastTrayIconInteraction = {};
    }

    CancelTaskbarTimers(hWnd);
    WindhawkUtils::RemoveWindowSubclassFromAnyThread(hWnd, TaskbarSubclassProc);
}

// Optional inter-mod query, with screen X/Y in wParam/lParam. Replies: 0 = unavailable, 1 = outside, 2 = tray, 3 = volume glyph
UINT g_copiedTrayHitTestMessage = 0;

bool IsVolumeIconAtPoint(HWND taskbar, POINT clientPoint) {
    auto root = GetAnyTaskbarXamlRoot(taskbar);
    TrayElementsView view;

    if (!root || !CollectTrayElements(root, taskbar, &view, L"layout refresh") || !view.controlCenterButton) {
        return false;
    }

    double scale = root.RasterizationScale();

    if (!(scale > 0)) {
        return false;
    }

    winrt::Windows::Foundation::Point point{static_cast<float>(clientPoint.x / scale), static_cast<float>(clientPoint.y / scale)};

    for (const auto& hit : Media::VisualTreeHelper::FindElementsInHostCoordinates(point, view.controlCenterButton)) {
        auto icon = hit.try_as<FrameworkElement>();

        if (!icon || icon.Name() != L"SystemTrayIcon") {
            continue;
        }

        auto content = FindDescendantByClassName(icon, L"SystemTray.TextIconContent");
        auto grid = content ? FindChildByName(content, L"ContainerGrid") : nullptr;
        auto base = grid ? FindChildByName(grid, L"Base") : nullptr;
        auto inner = base ? FindChildByName(base, L"InnerTextBlock") : nullptr;
        auto text = inner ? inner.try_as<Controls::TextBlock>() : nullptr;

        if (text) {
            auto glyph = text.Text();

            // Segoe Fluent volume and mute glyphs, also used by Taskbar tray system icon tweaks
            return glyph.size() == 1 && std::wstring_view(L"\uE74F\uE992\uE993\uE994\uE995\uEA85\uEBC5").find(glyph[0]) != std::wstring_view::npos;
        }
    }

    return false;
}

LRESULT HitTestCopiedTray(HWND taskbar, POINT point) {
    if (!IsSecondaryTaskbarWindow(taskbar) || !ShouldApplyToTaskbar(taskbar) || !ScreenToClient(taskbar, &point)) {
        return 0;
    }

    TaskbarTrayLayout layout;

    if (!GetFreshTaskbarTrayLayout(taskbar, kTrayLayoutClickMaxAgeMs, &layout) || IsRectEmpty(&layout.rects.frame)) {
        return 0;
    }

    if (!PtInRect(&layout.rects.frame, point)) {
        return 1;
    }

    if (WantsControlCenter(taskbar) && PtInRect(&layout.rects.controlCenter, point)) {
        try {
            if (IsVolumeIconAtPoint(taskbar, point)) {
                return 3;
            }
        } catch (...) {
            Wh_Log(L"could not identify the copied volume icon");
        }
    }

    return 2;
}

/// Subclass installed on every managed taskbar window. Handles the deferred-apply timer, layout invalidation, the WM_SETCURSOR hover pre-arm, right-click breadcrumbs plus last-resort ownership transfer, left-click flyout-context arming on the copied surfaces, stale-context clearing and cleanup on WM_NCDESTROY. During unload everything passes through except timer/cleanup handling.
LRESULT CALLBACK TaskbarSubclassProc(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam, DWORD_PTR) {
    if (IsModUnloading()) {
        if (uMsg == WM_TIMER && wParam == kDeferredApplySettingsTimerId) {
            CancelTaskbarTimers(hWnd);

            return 0;
        }

        if (uMsg == WM_NCDESTROY) {
            ForgetDestroyedTaskbar(hWnd);
        }

        return DefSubclassProc(hWnd, uMsg, wParam, lParam);
    }

    if (g_copiedTrayHitTestMessage && uMsg == g_copiedTrayHitTestMessage) {
        return HitTestCopiedTray(hWnd, {static_cast<LONG>(wParam), static_cast<LONG>(lParam)});
    }

    if (uMsg == WM_TIMER && wParam == kDeferredApplySettingsTimerId) {
        HandleDeferredApplySettingsTimer(hWnd);

        return 0;
    }

    if (uMsg == WM_DISPLAYCHANGE) {
        // Monitor topology changed : drop the cached monitor list so settings targeting and flyout contexts resolve against the new layout immediately instead of after the TTL
        InvalidateMonitorCache();
        ClearKeyboardPlacement();
        InvalidateTaskbarTrayLayout(hWnd);

        return DefSubclassProc(hWnd, uMsg, wParam, lParam);
    }

    if (uMsg == WM_DPICHANGED || uMsg == WM_WINDOWPOSCHANGED) {
        InvalidateTaskbarTrayLayout(hWnd);

        return DefSubclassProc(hWnd, uMsg, wParam, lParam);
    }

    // Hover pre-arm : the island child forwards WM_SETCURSOR up the parent chain on every cursor move, which is the earliest taskbar-window signal that the pointer is approaching a shared surface. Menu ownership is refreshed only while no button is down, before the later right press reaches the island.
    if (uMsg == WM_SETCURSOR) {
        POINT screenPoint = {};

        if (GetKeyState(VK_LBUTTON) >= 0 && GetKeyState(VK_RBUTTON) >= 0 && GetCursorPos(&screenPoint)) {
            PreArmSharedMenuSurfaceOwnershipForTaskbar(hWnd, screenPoint, L"hover");
        }

        return DefSubclassProc(hWnd, uMsg, wParam, lParam);
    }

    if (IsRightClickOrContextMenuMessage(uMsg, wParam)) {
        // Last-resort transfer plus breadcrumb logging. When the hover/dispatch pre-arm worked, the clicked taskbar already owns the menus and this only logs contextOwner=1.
        PrepareSharedMenuSurfaceOwnership(hWnd, uMsg, wParam, lParam);
        ClearFlyoutMonitorContextForContextMenu(uMsg, wParam, L"taskbar");

        return DefSubclassProc(hWnd, uMsg, wParam, lParam);
    }

    bool leftButtonDown = uMsg == WM_LBUTTONDOWN || (uMsg == WM_PARENTNOTIFY && LOWORD(wParam) == WM_LBUTTONDOWN);
    bool leftButtonUp = uMsg == WM_LBUTTONUP || (uMsg == WM_PARENTNOTIFY && LOWORD(wParam) == WM_LBUTTONUP);

    if (leftButtonDown || leftButtonUp) {
        WPARAM proxyFlyout = HitTestProxyFlyout(hWnd, {GET_X_LPARAM(lParam), GET_Y_LPARAM(lParam)});

        if (proxyFlyout) {
            if (proxyFlyout == kNativeSystemPanel && leftButtonDown) {
                POINT anchor{};

                if (GetNativeFlyoutAnchorPoint(hWnd, lParam, proxyFlyout, &anchor)) {
                    BeginNativeFlyoutMonitorContext(hWnd, L"copied system icon", proxyFlyout, &anchor);
                }
            } else if (proxyFlyout == kNativeControlCenter) {
                if (leftButtonDown) {
                    BeginNativeFlyoutMonitorContext(hWnd, L"native control center", proxyFlyout, nullptr);
                }

                return DefSubclassProc(hWnd, uMsg, wParam, lParam);
            }

            if (proxyFlyout == kNativeHiddenTray) {
                if (leftButtonDown) {
                    POINT anchorPoint = {};
                    POINT* anchorPointPtr = GetNativeFlyoutAnchorPoint(hWnd, lParam, proxyFlyout, &anchorPoint)
                        ? &anchorPoint
                        : nullptr;
                    BeginNativeFlyoutMonitorContext(hWnd, L"native hidden tray", proxyFlyout, anchorPointPtr);
                }

                return DefSubclassProc(hWnd, uMsg, wParam, lParam);
            }
        } else if (leftButtonDown) {
            ClearStaleFlyoutContextBeforeTaskbarClick(hWnd);
        }
    } else if (uMsg == WM_NCDESTROY) {
        ForgetDestroyedTaskbar(hWnd);
    }

    return DefSubclassProc(hWnd, uMsg, wParam, lParam);
}

/// Installs TaskbarSubclassProc on a taskbar window (logged on failure)
void InstallTaskbarSubclass(HWND hWnd) {
    if (!WindhawkUtils::SetWindowSubclassFromAnyThread(hWnd, TaskbarSubclassProc, 0)) {
        Wh_Log(
            L"SetWindowSubclassFromAnyThread failed for hwnd=0x%p "
            L"error=%lu",
            hWnd, GetLastError()
        );
    }
}

/// Cancels this taskbar's timers and removes the subclass
void RemoveTaskbarSubclass(HWND hWnd) {
    CancelTaskbarTimers(hWnd);
    WindhawkUtils::RemoveWindowSubclassFromAnyThread(hWnd, TaskbarSubclassProc);
}

/// Extracts the XamlRoot from a TaskbarHost std::shared_ptr without knowing the class layout : the offset of the hosted XAML element is read out of TaskbarHost::FrameHeight's prologue bytes (x64 and ARM64 encodings below), then the shared_ptr's control block is released via std::_Ref_count_base::_Decref
XamlRoot XamlRootFromTaskbarHostSharedPtr(void* taskbarHostSharedPtr[2]) {
    if (!taskbarHostSharedPtr[0] && !taskbarHostSharedPtr[1]) {
        return nullptr;
    }

    size_t taskbarElementIUnknownOffset = 0x10;

// https://github.com/m417z/my-windhawk-mods/blob/544ca828ae800f84183df7439194d2abb5ef7f03/mods/taskbar-notification-icon-spacing.wh.cpp#L801-L871
#if defined(_M_X64)
{
    // 48:83EC 28 | sub rsp,28
    // 48:83C1 48 | add rcx,48
    const BYTE* b = static_cast<const BYTE*>(TaskbarHost_FrameHeight_Original);

    if (b[0] == 0x48 && b[1] == 0x83 && b[2] == 0xEC && b[4] == 0x48 &&  b[5] == 0x83 && b[6] == 0xC1 && b[7] <= 0x7F) {
        taskbarElementIUnknownOffset = b[7];
    } else {
        Wh_Log(L"unsupported TaskbarHost::FrameHeight");
    }
}
#elif defined(_M_ARM64)
{
    // 7f2303d5 pacibsp
    // fd7bbfa9 stp     fp, lr, [sp, #-0x10]!
    // fd030091 mov     fp, sp
    // 080c41f8 ldr     x8, [x0, #0x10]!
    const DWORD* p = static_cast<const DWORD*>(TaskbarHost_FrameHeight_Original);

    if (p[0] == 0xD503237F && (p[1] & 0xFFC07FFF) == 0xA9807BFD && p[2] == 0x910003FD && (p[3] & 0xFFF00FE0) == 0xF8400C00) {
        taskbarElementIUnknownOffset = (p[3] >> 12) & 0xFF;
    } else {
        Wh_Log(L"unsupported TaskbarHost::FrameHeight");
    }
}
#else
#error "Unsupported architecture"
#endif

    auto* taskbarElementIUnknown = *reinterpret_cast<IUnknown**>(static_cast<BYTE*>(taskbarHostSharedPtr[0]) + taskbarElementIUnknownOffset);

    FrameworkElement taskbarElement = nullptr;
    taskbarElementIUnknown -> QueryInterface(winrt::guid_of<FrameworkElement>(), winrt::put_abi(taskbarElement));

    auto result = taskbarElement ? taskbarElement.XamlRoot() : nullptr;

    std__Ref_count_base__Decref_Original(taskbarHostSharedPtr[1]);

    return result;
}

/// XamlRoot of the primary taskbar : finds CTaskBand through the window's ITaskListWndSite vtable slots, then asks it for its TaskbarHost
XamlRoot GetTaskbarXamlRoot(HWND taskbarWnd) {
    HWND taskSwWnd = reinterpret_cast<HWND>(GetProp(taskbarWnd, L"TaskbandHWND"));

    if (!taskSwWnd) {
        return nullptr;
    }

    void* taskBand = reinterpret_cast<void*>(GetWindowLongPtr(taskSwWnd, 0));
    void* taskBandForTaskListWndSite = taskBand;

    for (int i = 0; *reinterpret_cast<void**>(taskBandForTaskListWndSite) != CTaskBand_ITaskListWndSite_vftable; i++) {
        if (i == 20) {
            return nullptr;
        }

        taskBandForTaskListWndSite = reinterpret_cast<void**>(taskBandForTaskListWndSite) + 1;
    }

    void* taskbarHostSharedPtr[2]{};
    CTaskBand_GetTaskbarHost_Original(taskBandForTaskListWndSite, taskbarHostSharedPtr);

    return XamlRootFromTaskbarHostSharedPtr(taskbarHostSharedPtr);
}

/// TaskbarHost shared_ptr of a secondary taskbar via CSecondaryTaskBand, same vtable-walk approach as the primary
bool GetSecondaryTaskbarHostSharedPtr(HWND secondaryTaskbarWnd, void* taskbarHostSharedPtr[2]) {
    HWND taskSwWnd = FindWindowEx(secondaryTaskbarWnd, nullptr, L"WorkerW", nullptr);

    if (!taskSwWnd) {
        return false;
    }

    void* taskBand = reinterpret_cast<void*>(GetWindowLongPtr(taskSwWnd, 0));
    void* taskBandForTaskListWndSite = taskBand;

    for (int i = 0; *reinterpret_cast<void**>(taskBandForTaskListWndSite) != CSecondaryTaskBand_ITaskListWndSite_vftable; i++) {
        if (i == 20) {
            return false;
        }

        taskBandForTaskListWndSite = reinterpret_cast<void**>(taskBandForTaskListWndSite) + 1;
    }

    CSecondaryTaskBand_GetTaskbarHost_Original(taskBandForTaskListWndSite, taskbarHostSharedPtr);

    return taskbarHostSharedPtr[0] != nullptr;
}

/// XamlRoot of a secondary taskbar
XamlRoot GetSecondaryTaskbarXamlRoot(HWND secondaryTaskbarWnd) {
    void* taskbarHostSharedPtr[2]{};

    if (!GetSecondaryTaskbarHostSharedPtr(secondaryTaskbarWnd, taskbarHostSharedPtr)) {
        return nullptr;
    }

    return XamlRootFromTaskbarHostSharedPtr(taskbarHostSharedPtr);
}

/// SystemTrayFrameGrid element of any taskbar window, primary or secondary : the root of every tray surface the mod touches
FrameworkElement FindSystemTrayFrameGridForTaskbar(HWND taskbarWnd) {
    XamlRoot xamlRoot = IsSecondaryTaskbarWindow(taskbarWnd)
        ? GetSecondaryTaskbarXamlRoot(taskbarWnd)
        : GetTaskbarXamlRoot(taskbarWnd);

    if (!xamlRoot) {
        return nullptr;
    }

    FrameworkElement child = xamlRoot.Content().try_as<FrameworkElement>();

    if (!child) {
        return nullptr;
    }

    child = ResolveSystemTrayFrame(child);

    if (!child) {
        return nullptr;
    }

    return FindChildByName(child, L"SystemTrayFrameGrid");
}

// SystemTray.dll (Taskbar.View.dll before the SystemTray types moved out of it) converts island coordinates to screen coordinates through one fixed window : the host of the primary taskbar model (or the overflow popup), scaled by the single per-thread display scale. Copied surfaces live on other islands, so every such conversion lands at the same relative spot on the primary monitor. The hooks below redo the conversions with the island that actually hosts the element or dispatches the input, for the anchor passed to a tray icon's app, the icon rectangle returned by Shell_NotifyIconGetRect and the tray icon drag/drop hit-tests.
using NotificationAreaIconsDataModel_GetInvocationPointRelativeToScreen_t = winrt::Windows::Foundation::Point*(WINAPI*)(void* pThis, winrt::Windows::Foundation::Point* result, const winrt::Windows::Foundation::Point* point);
NotificationAreaIconsDataModel_GetInvocationPointRelativeToScreen_t NotificationAreaIconsDataModel_GetInvocationPointRelativeToScreen_Original;

using NotificationAreaIconsDataModel_GetIconBoundsRelativeToScreen_t = winrt::Windows::Foundation::Rect*(WINAPI*)(void* pThis, winrt::Windows::Foundation::Rect* result, const winrt::Windows::Foundation::Rect* rect);
NotificationAreaIconsDataModel_GetIconBoundsRelativeToScreen_t NotificationAreaIconsDataModel_GetIconBoundsRelativeToScreen_Original;

// The FrameworkElement is passed by value : a pointer to a caller temporary that the callee destroys. A free function returns RECT through a hidden first parameter on x64, but in x0:x1 on ARM64. Let the compiler choose the return ABI.
using GetScreenRectFromXamlElement_t = RECT(WINAPI*)(void** element, HWND hWnd);
GetScreenRectFromXamlElement_t GetScreenRectFromXamlElement_Original;

using DragDropManager_ScreenRectForElement_t = RECT*(WINAPI*)(void* pThis, RECT* result, void* const* element, HWND hWnd);
DragDropManager_ScreenRectForElement_t DragDropManager_ScreenRectForElement_Original;

using DragDropManager_ElementPointToScreenPoint_t = POINT*(WINAPI*)(void* pThis, POINT* result, void* notifyIconView, HWND hWnd, void* const* args);
DragDropManager_ElementPointToScreenPoint_t DragDropManager_ElementPointToScreenPoint_Original;

using DragDropManager_HitTestChevron_t = bool(WINAPI*)(void* pThis, POINT point);
DragDropManager_HitTestChevron_t DragDropManager_HitTestChevron_Original;

/// Copied taskbar whose island is dispatching the current tray input, recording the interaction for Shell_NotifyIconGetRect. Null for the real tray owner (Shell_TrayWnd, the host the native conversion already uses) and for input not dispatched through a taskbar island, such as the overflow popup's own icons.
HWND GetCopiedTaskbarForCurrentTrayInput() {
    HWND taskbarWnd = g_inputDispatchTaskbarWnd;

    if (!taskbarWnd || IsModUnloading()) {
        return nullptr;
    }

    g_lastTrayIconInteraction = {taskbarWnd, GetTickCount()};

    return IsSecondaryTaskbarWindow(taskbarWnd) ? taskbarWnd : nullptr;
}

/// Island scale (DIPs to physical pixels) of a taskbar window
double GetTaskbarIslandScale(HWND taskbarWnd) {
    return GetWindowDpiOrDefault(taskbarWnd) / static_cast<double>(USER_DEFAULT_SCREEN_DPI);
}

/// Screen point of an island-relative position on a taskbar island
POINT TaskbarIslandPointToScreen(HWND taskbarWnd, double x, double y) {
    double scale = GetTaskbarIslandScale(taskbarWnd);
    POINT point = {std::lround(x * scale), std::lround(y * scale)};
    MapWindowPoints(taskbarWnd, nullptr, &point, 1);

    return point;
}

/// Rate limit for the hover-driven conversion logs, which would otherwise print on every pointer move over a copied icon
bool ShouldLogTrayCoordinateMapping() {
    static DWORD lastLogTick = 0;
    DWORD now = GetTickCount();

    if (now - lastLogTick < 250) {
        return false;
    }

    lastLogTick = now;

    return true;
}

/// SystemTray.dll hook : the anchor point sent to a tray icon's app with its click (NOTIFYICON_VERSION_4) and pointer callbacks, mapped from the island that dispatched the input instead of the primary taskbar
winrt::Windows::Foundation::Point* WINAPI NotificationAreaIconsDataModel_GetInvocationPointRelativeToScreen_Hook(void* pThis, winrt::Windows::Foundation::Point* result, const winrt::Windows::Foundation::Point* point) {
    winrt::Windows::Foundation::Point* returned = NotificationAreaIconsDataModel_GetInvocationPointRelativeToScreen_Original(pThis, result, point);
    HWND taskbarWnd = point && returned ? GetCopiedTaskbarForCurrentTrayInput() : nullptr;

    if (!taskbarWnd) {
        return returned;
    }

    POINT screenPoint = TaskbarIslandPointToScreen(taskbarWnd, point -> X, point -> Y);

    if (ShouldLogTrayCoordinateMapping()) {
        Wh_Log(
            L"mapped tray icon invocation point from monitor %d to (%ld,%ld) instead of (%.0f,%.0f)",
            GetMonitorIndexForWindow(taskbarWnd), screenPoint.x, screenPoint.y, returned -> X, returned -> Y
        );
    }

    returned -> X = static_cast<float>(screenPoint.x);
    returned -> Y = static_cast<float>(screenPoint.y);

    return returned;
}

/// SystemTray.dll hook : the icon rectangle stored with a click (keyboard anchors, later rectangle queries), mapped from the island that dispatched the input
winrt::Windows::Foundation::Rect* WINAPI NotificationAreaIconsDataModel_GetIconBoundsRelativeToScreen_Hook(void* pThis, winrt::Windows::Foundation::Rect* result, const winrt::Windows::Foundation::Rect* rect) {
    winrt::Windows::Foundation::Rect* returned = NotificationAreaIconsDataModel_GetIconBoundsRelativeToScreen_Original(pThis, result, rect);
    HWND taskbarWnd = rect && returned ? GetCopiedTaskbarForCurrentTrayInput() : nullptr;

    if (!taskbarWnd) {
        return returned;
    }

    POINT topLeft = TaskbarIslandPointToScreen(taskbarWnd, rect -> X, rect -> Y);
    POINT bottomRight = TaskbarIslandPointToScreen(taskbarWnd, rect -> X + rect -> Width, rect -> Y + rect -> Height);

    returned -> X = static_cast<float>(topLeft.x);
    returned -> Y = static_cast<float>(topLeft.y);
    returned -> Width = static_cast<float>(bottomRight.x - topLeft.x);
    returned -> Height = static_cast<float>(bottomRight.y - topLeft.y);

    return returned;
}

/// Styled taskbar window whose rectangle contains a screen point. Geometry only, unlike WindowFromPoint, so the tray drag visual that follows the pointer never hides the taskbar below it.
HWND FindStyledTaskbarWindowContainingScreenPoint(POINT screenPoint) {
    std::vector<HWND> taskbarWindows;

    AcquireSRWLockShared(&g_taskbarTrayLayoutsLock);

    for (const auto& entry : g_taskbarTrayLayouts) {
        taskbarWindows.push_back(entry.hWnd);
    }

    ReleaseSRWLockShared(&g_taskbarTrayLayoutsLock);

    for (HWND taskbarWnd : taskbarWindows) {
        RECT windowRect = {};

        if (IsWindowVisible(taskbarWnd) && GetWindowRect(taskbarWnd, &windowRect) && PtInRect(&windowRect, screenPoint)) {
            return taskbarWnd;
        }
    }

    return nullptr;
}

/// Taskbar whose tray the user is interacting with : the one under the cursor, else the one whose tray icons converted a click or hover recently
HWND GetPreferredTrayInteractionTaskbar() {
    POINT cursorPoint = {};

    if (GetCursorPos(&cursorPoint)) {
        if (HWND cursorTaskbarWnd = FindStyledTaskbarWindowContainingScreenPoint(cursorPoint)) {
            return cursorTaskbarWnd;
        }
    }

    TrayIconInteraction interaction = g_lastTrayIconInteraction;

    if (interaction.taskbarWnd && GetTickCount() - interaction.tick < kTrayInteractionPreferenceMs && IsWindow(interaction.taskbarWnd)) {
        return interaction.taskbarWnd;
    }

    return nullptr;
}

/// Depth-first search for an element of the given runtime class bound to the given DataContext
FrameworkElement FindDescendantWithDataContext(DependencyObject const& parent, winrt::hstring const& className, winrt::Windows::Foundation::IInspectable const& dataContext, int maxDepth) {
    if (!parent || maxDepth < 0) {
        return nullptr;
    }

    int childCount = Media::VisualTreeHelper::GetChildrenCount(parent);

    for (int i = 0; i < childCount; i++) {
        DependencyObject child = Media::VisualTreeHelper::GetChild(parent, i);

        if (auto childElement = child.try_as<FrameworkElement>()) {
            if (winrt::get_class_name(childElement) == className && IsSameObject(childElement.DataContext(), dataContext)) {
                return childElement;
            }
        }

        if (FrameworkElement descendant = FindDescendantWithDataContext(child, className, dataContext, maxDepth - 1)) {
            return descendant;
        }
    }

    return nullptr;
}

/// The element of another taskbar island that shows the same shared item (same runtime class and DataContext) : the copy of a tray icon or of the chevron
FrameworkElement FindTrayElementTwin(HWND taskbarWnd, FrameworkElement const& element) {
    auto dataContext = element.DataContext();

    if (!dataContext) {
        return nullptr;
    }

    FrameworkElement systemTrayFrameGrid = FindSystemTrayFrameGridForTaskbar(taskbarWnd);

    return systemTrayFrameGrid ? FindDescendantWithDataContext(systemTrayFrameGrid, winrt::get_class_name(element), dataContext, 12) : nullptr;
}

/// Screen rectangle for a Shell_NotifyIconGetRect answer : the icon (or chevron) as shown on the taskbar the user is interacting with, mapped from that island. False when the native answer is already right or the element lives outside the taskbar islands (the overflow popup, mapped natively from its relocated window).
bool TryGetPreferredTrayElementScreenRect(FrameworkElement const& element, HWND nativeHwnd, HWND preferredTaskbarWnd, RECT* rect) {
    try {
        HWND ownTaskbarWnd = FindTaskbarWindowForXamlRoot(element.XamlRoot());

        if (!ownTaskbarWnd) {
            return false;
        }

        FrameworkElement target = element;
        HWND targetTaskbarWnd = ownTaskbarWnd;

        if (preferredTaskbarWnd && preferredTaskbarWnd != ownTaskbarWnd) {
            if (FrameworkElement twin = FindTrayElementTwin(preferredTaskbarWnd, element)) {
                target = twin;
                targetTaskbarWnd = preferredTaskbarWnd;
            }
        }

        if (targetTaskbarWnd == nativeHwnd && IsSameObject(target, element)) {
            return false;
        }

        RECT screenRect = MeasureTrayElementClientRect(target, GetTaskbarIslandScale(targetTaskbarWnd));

        if (IsRectEmpty(&screenRect)) {
            return false;
        }

        MapWindowPoints(targetTaskbarWnd, nullptr, reinterpret_cast<POINT*>(&screenRect), 2);
        *rect = screenRect;

        return true;
    } catch (...) {
        return false;
    }
}

/// SystemTray.dll hook behind Shell_NotifyIconGetRect (and the chevron fallback for icons hidden in overflow) : returns the rectangle of the icon on the taskbar the user is interacting with instead of mapping whichever copy registered last through the primary taskbar
RECT WINAPI GetScreenRectFromXamlElement_Hook(void** element, HWND hWnd) {
    FrameworkElement frameworkElement{nullptr};

    if (!IsModUnloading() && element && *element) {
        winrt::copy_from_abi(frameworkElement, *element);
    }

    // The original destroys its by-value element argument, so it always runs and the answer is corrected afterwards
    RECT rect = GetScreenRectFromXamlElement_Original(element, hWnd);

    if (!frameworkElement) {
        return rect;
    }

    const void* elementIdentity = winrt::get_abi(frameworkElement);
    HWND preferredTaskbarWnd = GetPreferredTrayInteractionTaskbar();
    DWORD now = GetTickCount();
    TrayElementRectAnswer& answer = g_lastTrayElementRectAnswer;

    if (
        answer.element != elementIdentity || answer.nativeHwnd != hWnd ||
        answer.preferredTaskbarWnd != preferredTaskbarWnd || now - answer.tick >= kTrayElementRectReuseMs
    ) {
        TrayElementRectAnswer previous = answer;
        RECT correctedRect = {};
        bool corrected = TryGetPreferredTrayElementScreenRect(frameworkElement, hWnd, preferredTaskbarWnd, &correctedRect);

        answer = {elementIdentity, hWnd, preferredTaskbarWnd, now, corrected, correctedRect};

        if (
            corrected &&
            !(previous.corrected && EqualRect(&previous.rect, &correctedRect) && now - previous.tick < kTrayElementRectLogRepeatMs)
        ) {
            Wh_Log(
                L"answered tray icon rectangle (%ld,%ld,%ld,%ld) instead of (%ld,%ld,%ld,%ld) on monitor %d",
                correctedRect.left, correctedRect.top, correctedRect.right, correctedRect.bottom,
                rect.left, rect.top, rect.right, rect.bottom,
                GetMonitorIndexForWindow(preferredTaskbarWnd)
            );
        }
    }

    if (answer.corrected) {
        rect = answer.rect;
    }

    return rect;
}

/// Screen rectangle of an element from its own island : the taskbar window hosting it (the native window for other islands, the overflow popup), scaled by that island's rasterization scale instead of the single per-thread display scale
bool TryGetIslandScreenRect(FrameworkElement const& element, HWND nativeHwnd, RECT* rect) {
    XamlRoot xamlRoot = element.XamlRoot();

    if (!xamlRoot) {
        return false;
    }

    HWND hostWnd = FindTaskbarWindowForXamlRoot(xamlRoot);

    if (!hostWnd) {
        hostWnd = nativeHwnd;
    }

    double scale = xamlRoot.RasterizationScale();

    if (!hostWnd || !(scale > 0.0)) {
        return false;
    }

    auto bounds = element.TransformToVisual(xamlRoot.Content()).TransformBounds({
        0.0f,
        0.0f,
        static_cast<float>(element.ActualWidth()),
        static_cast<float>(element.ActualHeight()),
    });
    RECT screenRect = {
        std::lround(bounds.X * scale),
        std::lround(bounds.Y * scale),
        std::lround((bounds.X + bounds.Width) * scale),
        std::lround((bounds.Y + bounds.Height) * scale),
    };

    MapWindowPoints(hostWnd, nullptr, reinterpret_cast<POINT*>(&screenRect), 2);
    *rect = screenRect;

    return true;
}

/// Screen position of a pointer event from the island that received it, with that island's scale
bool TryGetIslandPointerScreenPoint(Input::PointerRoutedEventArgs const& args, HWND nativeHwnd, POINT* point) {
    auto source = args.OriginalSource().try_as<UIElement>();
    XamlRoot xamlRoot = source ? source.XamlRoot() : nullptr;

    if (!xamlRoot) {
        return false;
    }

    HWND hostWnd = FindTaskbarWindowForXamlRoot(xamlRoot);

    if (!hostWnd) {
        hostWnd = nativeHwnd;
    }

    double scale = xamlRoot.RasterizationScale();

    if (!hostWnd || !(scale > 0.0)) {
        return false;
    }

    auto position = args.GetCurrentPoint(xamlRoot.Content()).Position();
    POINT screenPoint = {std::lround(position.X * scale), std::lround(position.Y * scale)};
    MapWindowPoints(hostWnd, nullptr, &screenPoint, 1);
    *point = screenPoint;

    return true;
}

/// SystemTray.dll hook for the tray icon drag/drop manager : every registered drop target (the icons of every island, copies included) is measured on its own island, so a drop over a copied tray hits the copy instead of an offset ghost of it on the primary monitor
RECT* WINAPI DragDropManager_ScreenRectForElement_Hook(void* pThis, RECT* result, void* const* element, HWND hWnd) {
    if (!IsModUnloading() && element && *element && result) {
        try {
            FrameworkElement frameworkElement{nullptr};
            winrt::copy_from_abi(frameworkElement, *element);

            if (TryGetIslandScreenRect(frameworkElement, hWnd, result)) {
                return result;
            }
        } catch (...) { }
    }

    return DragDropManager_ScreenRectForElement_Original(pThis, result, element, hWnd);
}

/// SystemTray.dll hook for the tray icon drag/drop manager : the pointer of a drag started on a copied tray is mapped from that copy's island
POINT* WINAPI DragDropManager_ElementPointToScreenPoint_Hook(void* pThis, POINT* result, void* notifyIconView, HWND hWnd, void* const* args) {
    if (!IsModUnloading() && args && *args && result) {
        try {
            Input::PointerRoutedEventArgs pointerArgs{nullptr};
            winrt::copy_from_abi(pointerArgs, *args);

            if (TryGetIslandPointerScreenPoint(pointerArgs, hWnd, result)) {
                return result;
            }
        } catch (...) { }
    }

    return DragDropManager_ElementPointToScreenPoint_Original(pThis, result, notifyIconView, hWnd, args);
}

/// SystemTray.dll hook for the tray icon drag/drop manager : only the chevron constructed last is registered as the chevron drop target, so dropping on any other styled taskbar's chevron counts too
bool WINAPI DragDropManager_HitTestChevron_Hook(void* pThis, POINT point) {
    bool hit = DragDropManager_HitTestChevron_Original(pThis, point);

    if (hit || IsModUnloading()) {
        return hit;
    }

    HWND taskbarWnd = FindStyledTaskbarWindowContainingScreenPoint(point);

    if (!taskbarWnd || !ShouldApplyToTaskbar(taskbarWnd) || !WantsTray(taskbarWnd)) {
        return false;
    }

    TaskbarTrayLayout layout;
    POINT clientPoint = point;

    return GetFreshTaskbarTrayLayout(taskbarWnd, kTrayLayoutHoverMaxAgeMs, &layout)
        && ScreenToClient(taskbarWnd, &clientPoint)
        && IsPointInTrayRect(layout.rects.chevron, clientPoint, 0);
}

/// The full apply pass, always on the taskbar thread : installs the flyout ShowAt function hooks, enumerates this thread's taskbar windows, styles the real-tray owner first (so its bindings are cached before any copy consumes them), then styles the rest and installs subclasses
void ApplySettingsFromTaskbarThread(void*) {
    if (IsModUnloading()) {
        return;
    }

    ActiveFlyoutRedirectionSuppressor suppressActiveFlyoutRedirection;

    Wh_Log(L"applying from thread %lu", GetCurrentThreadId());

    // The taskbar thread owns the XAML core, the only place the flyout throwaway instances can be created for ShowAt function-hook discovery
    EnsureFlyoutShowAtFunctionHooks();

    std::vector<HWND> taskbarWindows;
    EnumThreadWindows(
        GetCurrentThreadId(),
        [](HWND hWnd, LPARAM lParam) -> BOOL {
            wchar_t className[32] = {};

            if (!GetClassNameW(hWnd, className, ARRAYSIZE(className))) {
                return TRUE;
            }

            if (_wcsicmp(className, L"Shell_TrayWnd") == 0 ||
                _wcsicmp(className, L"Shell_SecondaryTrayWnd") == 0) {
                auto* windows = reinterpret_cast<std::vector<HWND>*>(lParam);
                windows -> push_back(hWnd);
            }

            return TRUE;
        },
        reinterpret_cast<LPARAM>(&taskbarWindows)
    );

    for (size_t i = 0; i < taskbarWindows.size(); i++) {
        if (IsRealPrimaryTrayTargetWindow(taskbarWindows[i])) {
            HWND preferred = taskbarWindows[i];
            taskbarWindows.erase(taskbarWindows.begin() + i);
            taskbarWindows.insert(taskbarWindows.begin(), preferred);

            break;
        }
    }

    for (HWND hWnd : taskbarWindows) {
        wchar_t className[32] = {};

        if (!GetClassNameW(hWnd, className, ARRAYSIZE(className))) {
            continue;
        }

        XamlRoot xamlRoot = nullptr;

        if (_wcsicmp(className, L"Shell_TrayWnd") == 0) {
            xamlRoot = GetTaskbarXamlRoot(hWnd);
        } else if (_wcsicmp(className, L"Shell_SecondaryTrayWnd") == 0) {
            xamlRoot = GetSecondaryTaskbarXamlRoot(hWnd);
        } else {
            continue;
        }

        InstallTaskbarSubclass(hWnd);

        if (!xamlRoot) {
            int monitorIndex = GetMonitorIndexForWindow(hWnd);
            Wh_Log(L"XamlRoot not found for monitor %d", monitorIndex);

            continue;
        }

        if (!ApplyStyle(xamlRoot, hWnd)) {
            int monitorIndex = GetMonitorIndexForWindow(hWnd);
            Wh_Log(L"apply failed for monitor %d", monitorIndex);
        }
    }
}

/// Unload helper on the taskbar thread : clears flyout proxy state and removes every taskbar subclass and timer
void RemoveTaskbarSubclassesFromTaskbarThread(void*) {
    RemoveFlyoutShowAtFunctionHooks();

    EnumThreadWindows(
        GetCurrentThreadId(),
        [](HWND hWnd, LPARAM) -> BOOL {
            wchar_t className[32] = {};

            if (GetClassNameW(hWnd, className, ARRAYSIZE(className)) && (_wcsicmp(className, L"Shell_TrayWnd") == 0 || _wcsicmp(className, L"Shell_SecondaryTrayWnd") == 0)) {
                RemoveTaskbarSubclass(hWnd);
                Wh_Log(L"removed subclass/timers from taskbar hwnd=0x%p monitor=%d", hWnd, GetMonitorIndexForWindow(hWnd));
            }

            return TRUE;
        },
        0
    );
}

/// Unload helper on the taskbar thread : restores the primary taskbar to native primary state and every secondary to the default secondary state
void RestoreNativeTaskbarsFromTaskbarThread(void*) {
    ActiveFlyoutRedirectionSuppressor suppressActiveFlyoutRedirection;

    Wh_Log(L"restoring native taskbar XAML state from " L"thread %lu", GetCurrentThreadId());
    RestoreTrayProperties();

    EnumThreadWindows(
        GetCurrentThreadId(),
        [](HWND hWnd, LPARAM) -> BOOL {
            wchar_t className[32] = {};

            if (!GetClassNameW(hWnd, className, ARRAYSIZE(className))) {
                return TRUE;
            }

            XamlRoot xamlRoot = nullptr;
            bool primaryTaskbar = _wcsicmp(className, L"Shell_TrayWnd") == 0;

            if (primaryTaskbar) {
                xamlRoot = GetTaskbarXamlRoot(hWnd);
            } else if (_wcsicmp(className, L"Shell_SecondaryTrayWnd") == 0) {
                xamlRoot = GetSecondaryTaskbarXamlRoot(hWnd);
            } else {
                return TRUE;
            }

            if (!xamlRoot) {
                Wh_Log(
                    L"XamlRoot not found while "
                    L"restoring native state for monitor %d",
                    GetMonitorIndexForWindow(hWnd)
                );

                return TRUE;
            }

            if (primaryTaskbar) {
                ApplyNativePrimaryStyle(xamlRoot, hWnd);
            } else {
                try {
                    TrayElementsView view;
                    if (CollectTrayElements(xamlRoot, hWnd, &view, L"native secondary restore") && UpdateSecondaryClockOrder(hWnd, view, false)) {
                        UpdateLayoutBestEffort(view.systemTrayFrameGrid, L"native secondary restore");
                    }
                } catch (...) {
                    Wh_Log(L"native secondary restore failed with a XAML exception");
                }
            }

            return TRUE;
        },
        0
    );
}

using RunFromWindowThreadProc_t = void(WINAPI*)(void* parameter);

/// Runs a callback synchronously on a window's owning thread. The sender must wait until the callback finishes : a timeout can outlive the stack parameter and, on unload, leave callbacks pointing into the unloaded DLL. Runs inline when already on the right thread.
bool RunFromWindowThread(HWND hWnd, RunFromWindowThreadProc_t proc, void* procParam) {
    static const UINT runFromWindowThreadRegisteredMsg = RegisterWindowMessage(L"Windhawk_RunFromWindowThread_" WH_MOD_ID);

    struct RunFromWindowThreadParam {
        RunFromWindowThreadProc_t proc;
        void* procParam;
        bool started = false;
        bool completed = false;
    };

    DWORD threadId = GetWindowThreadProcessId(hWnd, nullptr);

    if (!threadId) {
        Wh_Log(L"failed to get window thread for hwnd=0x%p", hWnd);

        return false;
    }

    if (threadId == GetCurrentThreadId()) {
        Wh_Log(L"already on taskbar thread %lu", threadId);
        proc(procParam);

        return true;
    }

    HHOOK hook = SetWindowsHookEx(
        WH_CALLWNDPROC,
        [](int nCode, WPARAM wParam, LPARAM lParam) -> LRESULT {
            if (nCode == HC_ACTION) {
                const CWPSTRUCT* cwp = reinterpret_cast<const CWPSTRUCT*>(lParam);

                if (cwp->message == runFromWindowThreadRegisteredMsg) {
                    auto* param = reinterpret_cast<RunFromWindowThreadParam*>(cwp->lParam);
                    // Concurrent callers can install the same hook more than once. Only one callback may consume this request, including during reentrant sends.
                    if (!param->started) {
                        param->started = true;
                        param->proc(param->procParam);
                        param->completed = true;
                    }
                }
            }

            return CallNextHookEx(nullptr, nCode, wParam, lParam);
        },
        nullptr,
        threadId
    );

    if (!hook) {
        Wh_Log(
            L"SetWindowsHookEx failed for thread %lu, error=%lu",
            threadId,
            GetLastError()
        );

        return false;
    }

    Wh_Log(L"dispatching to taskbar thread %lu", threadId);

    RunFromWindowThreadParam param{proc, procParam};
    SendMessageW(
        hWnd,
        runFromWindowThreadRegisteredMsg,
        0,
        reinterpret_cast<LPARAM>(&param)
    );

    UnhookWindowsHookEx(hook);

    if (!param.completed) {
        Wh_Log(
            L"taskbar callback did not complete for thread %lu hwnd=0x%p error=%lu",
            threadId,
            hWnd,
            GetLastError()
        );

        return false;
    }

    return true;
}

/// Cancels retries and clears interaction/binding state on the taskbar thread before a settings reapply
void ClearCachedXamlBindingsFromTaskbarThread(void*) {
    CancelDeferredApplySettings();
    ClearProxyRuntimeState();
    ClearCachedXamlBindings();
}

/// Releases cached XAML/view-model references on the taskbar thread when Explorer is active, so UI-thread-affine COM objects are not released from Windhawk's arbitrary settings/unload callback thread.
void ClearCachedXamlBindingsSafely() {
    if (!IsExplorerTarget()) {
        return;
    }

    HWND taskbarWnd = FindCurrentProcessTaskbarWnd();

    if (!taskbarWnd || !RunFromWindowThread(taskbarWnd, ClearCachedXamlBindingsFromTaskbarThread, nullptr)) {
        Wh_Log(L"keeping XAML references because the taskbar thread is unavailable");
    }
}

/// Synchronous apply entry point : finds the taskbar and dispatches the apply pass to its thread
void ApplySettings() {
    HWND taskbarWnd = FindCurrentProcessTaskbarWnd();

    if (!taskbarWnd) {
        Wh_Log(L"no taskbar found");

        return;
    }

    NotifyTaskbarDisplayChange(taskbarWnd);
    LogTaskbarWindow(taskbarWnd, L"ApplySettings primary");

    if (!RunFromWindowThread(taskbarWnd, ApplySettingsFromTaskbarThread, nullptr)) {
        Wh_Log(L"failed to run on taskbar thread");
    }
}

/// Starts the bounded deferred retry schedule, covering Explorer startups where the taskbar/XAML tree is created after the mod loads
void QueueDeferredApplySettings() {
    if (!IsExplorerTarget() || IsModUnloading()) {
        return;
    }

    HWND taskbarWnd = FindCurrentProcessTaskbarWnd();

    if (!taskbarWnd) {
        Wh_Log(L"no taskbar found for deferred apply");

        return;
    }

    if (!RunFromWindowThread(taskbarWnd, [](void* parameter) {
        if (IsModUnloading()) {
            return;
        }

        HWND taskbarWnd = static_cast<HWND>(parameter);
        CancelDeferredApplySettings();
        g_deferredApplyTimerWnd = taskbarWnd;
        g_deferredApplyTimerGeneration = g_deferredApplyGeneration.fetch_add(1, std::memory_order_acq_rel) + 1;
        g_deferredApplyRetryIndex = 0;
        ScheduleNextDeferredApplySettingsTimer(taskbarWnd);
    }, taskbarWnd)) {
        Wh_Log(L"failed to queue deferred apply on the taskbar thread");
    }
}

using TrayUI_StartTaskbar_t = void(WINAPI*)(void* pThis);
TrayUI_StartTaskbar_t TrayUI_StartTaskbar_Original;
/// taskbar.dll hook : TrayUI::StartTaskbar is the first reliable moment the taskbar exists, so settings are applied and the startup retries armed right after it
void WINAPI TrayUI_StartTaskbar_Hook(void* pThis) {
    Wh_Log(L"TrayUI::StartTaskbar hook");

    TrayUI_StartTaskbar_Original(pThis);

    if (IsModUnloading()) {
        return;
    }

    ApplySettingsFromTaskbarThread(nullptr);
    QueueDeferredApplySettings();
}

using CSecondaryTray_GetTrayWindow_t = HWND(WINAPI*)(void* pThis);
CSecondaryTray_GetTrayWindow_t CSecondaryTray_GetTrayWindow_Original;

using CSecondaryTray_InitModelAndHost_t = void(WINAPI*)(void* pThis, void* taskbarModel);
CSecondaryTray_InitModelAndHost_t CSecondaryTray_InitModelAndHost_Original;
/// taskbar.dll hook : styles a secondary taskbar right after Windows creates it (hot-plug or late creation). The initialization itself is left fully native.
void WINAPI CSecondaryTray_InitModelAndHost_Hook(void* pThis, void* taskbarModel) {
    if (IsModUnloading()) {
        CSecondaryTray_InitModelAndHost_Original(pThis, taskbarModel);

        return;
    }

    Wh_Log(L"CSecondaryTray::InitModelAndHost hook");

    HWND taskbarWnd = CSecondaryTray_GetTrayWindow_Original(pThis);

    // Let the secondary tray initialize fully natively. Earlier versions spoofed monitor/primary-display queries here and forced a primary-like TaskbarHost flag, which attached extra primary-like hosts to Windows' process-wide singleton tray model. The singleton's control-center context-menu wiring follows exactly one host, so the last spoofed host to attach (the laptop taskbar in the captured logs) hijacked it away from the real primary taskbar : right-clicking control-center icons then crashed Explorer on every other monitor, including the otherwise untouched native primary.
    CSecondaryTray_InitModelAndHost_Original(pThis, taskbarModel);

    if (!taskbarWnd) {
        taskbarWnd = CSecondaryTray_GetTrayWindow_Original(pThis);
    }

    if (!taskbarWnd) {
        return;
    }

    InstallTaskbarSubclass(taskbarWnd);

    XamlRoot xamlRoot = GetSecondaryTaskbarXamlRoot(taskbarWnd);

    if (!xamlRoot) {
        Wh_Log(L"secondary XamlRoot not found");
        QueueDeferredApplySettings();

        return;
    }

    if (!ApplyStyle(xamlRoot, taskbarWnd)) {
        Wh_Log(L"secondary apply failed, scheduling deferred full apply");
        QueueDeferredApplySettings();
    }
}

/// taskbar.dll hook : whenever Explorer re-evaluates where the primary taskbar lives, selected mode retargets the singleton real-tray surface to the preferred monitor (and the restore path sends it back)
HRESULT WINAPI TrayUI__SetStuckMonitor_Hook(void* pThis, HMONITOR monitor) {
    if (IsModUnloading()) {
        return TrayUI__SetStuckMonitor_Original(pThis, monitor);
    }

    HMONITOR targetMonitor = GetRealPrimaryTrayTargetMonitor();

    if (targetMonitor) {
        Wh_Log(
            L"moving real primary tray to monitor %d",
            GetMonitorIndex(targetMonitor)
        );

        monitor = targetMonitor;
    } else if (GetSettings().monitorMode == MonitorMode::All) {
        Wh_Log(L"monitorMode=all can't duplicate the real primary tray model, applying XAML visibility/layout only");
    }

    return TrayUI__SetStuckMonitor_Original(pThis, monitor);
}

/// Major file version of a loaded module (the first FileVersion number), 0 when unknown
WORD GetModuleFileMajorVersion(HMODULE module) {
    HRSRC resource = FindResourceW(module, MAKEINTRESOURCEW(VS_VERSION_INFO), RT_VERSION);
    HGLOBAL resourceData = resource ? LoadResource(module, resource) : nullptr;
    const BYTE* bytes = resourceData ? static_cast<const BYTE*>(LockResource(resourceData)) : nullptr;
    DWORD size = resource ? SizeofResource(module, resource) : 0;

    if (!bytes) {
        return 0;
    }

    // VS_FIXEDFILEINFO follows the variable-length VS_VERSIONINFO header on a 32-bit boundary
    for (DWORD offset = 0; offset + sizeof(VS_FIXEDFILEINFO) <= size; offset += sizeof(DWORD)) {
        auto* fixedInfo = reinterpret_cast<const VS_FIXEDFILEINFO*>(bytes + offset);

        if (fixedInfo -> dwSignature == 0xFEEF04BD) {
            return HIWORD(fixedInfo -> dwFileVersionMS);
        }
    }

    return 0;
}

/// Module holding the SystemTray XAML implementation : SystemTray.dll on current builds, Taskbar.View.dll before 2604.x moved the SystemTray types out of it. Null until the right one is loaded.
HMODULE GetSystemTrayViewModule() {
    if (HMODULE module = GetModuleHandleW(L"SystemTray.dll")) {
        return module;
    }

    HMODULE taskbarViewModule = GetModuleHandleW(L"Taskbar.View.dll");
    WORD majorVersion = taskbarViewModule ? GetModuleFileMajorVersion(taskbarViewModule) : 0;

    return majorVersion && majorVersion < 2604 ? taskbarViewModule : nullptr;
}

// First properties of WindowsUdk.UI.Shell.IShowShellViewOptions (the default interface of ShowShellViewOptions)
struct InputPanelShowOptions : ::IInspectable {
    virtual HRESULT STDMETHODCALLTYPE get_InvokerWindowId(UINT64*) = 0;
    virtual HRESULT STDMETHODCALLTYPE put_InvokerWindowId(UINT64) = 0;
    virtual HRESULT STDMETHODCALLTYPE get_InvocationPoint(winrt::Windows::Foundation::Point*) = 0;
    virtual HRESULT STDMETHODCALLTYPE put_InvocationPoint(winrt::Windows::Foundation::Point) = 0;
};

constexpr GUID kInputPanelShowOptionsId{0x8f3c6994, 0xb3e4, 0x52a3, {0x97, 0x5c, 0xaf, 0x26, 0x6b, 0x6c, 0x6d, 0x8a}};

bool TryGetSystemPanelContext(ProxyFlyoutContext* context) {
    return !IsActiveFlyoutRedirectionSuppressed() && TryGetActiveProxyFlyoutContext(context, true) &&
        context -> kind == kNativeSystemPanel && context -> anchorValid && IsWindow(context -> taskbarWnd);
}

// The WinRT click callbacks construct the shell-view request. Remember its origin even if the request is dispatched later
std::atomic<UINT64> g_inputPanelClick{0};

template<InputPanelKind Kind>
struct SystemPanelClick {
    static inline HRESULT (WINAPI* original)(void*, void*);
    static HRESULT WINAPI Hook(void* model, void* args) {
        if constexpr (Kind == InputPanelKind::Keyboard) {
            ClearKeyboardPlacement();
        }

        ProxyFlyoutContext context;

        if (TryGetSystemPanelContext(&context)) {
            g_inputPanelClick.store(InputPanelLaunch(context.generation, Kind));
        }

        return original(model, args);
    }
};

using ShellViewTryShowAsync_t = void*(WINAPI*)(void* coordinator, void* operation, winrt::Windows::Foundation::IInspectable const& options);
ShellViewTryShowAsync_t ShellViewTryShowAsync_Original;

void* WINAPI ShellViewTryShowAsync_Hook(void* coordinator, void* operation, winrt::Windows::Foundation::IInspectable const& options) {
    ProxyFlyoutContext context;
    winrt::com_ptr<InputPanelShowOptions> placement;

    if (options && TryGetSystemPanelContext(&context) &&
        SUCCEEDED(winrt::get_unknown(options)->QueryInterface(kInputPanelShowOptionsId, placement.put_void()))) {
        UINT64 launch = g_inputPanelClick.load();

        if (static_cast<UINT32>(launch >> 32) != static_cast<UINT32>(context.generation)) {
            launch = InputPanelLaunch(context.generation, InputPanelKind::Other);
        }

        auto kind = static_cast<InputPanelKind>(launch);
        bool keyboardPage = kind == InputPanelKind::Emoji && CaptureKeyboardForEmoji(context.generation);
        g_inputPanelLaunch.store(launch, std::memory_order_release);

        // KeyboardHosting knows the focused edit control and its display. It also owns navigation within an open keyboard
        if (kind == InputPanelKind::Keyboard || keyboardPage) {
            Wh_Log(L"system panel launch kind=%s monitor=%d using keyboard host placement", keyboardPage ? L"emoji in keyboard" : L"keyboard", context.monitorIndex);

            return ShellViewTryShowAsync_Original(coordinator, operation, options);
        }

        using GetWindowId_t = HRESULT(WINAPI*)(HWND, winrt::Windows::UI::WindowId*);
        static const auto getWindowId = reinterpret_cast<GetWindowId_t>(GetProcAddress(GetModuleHandleW(L"Windows.UI.dll"), "GetWindowIdFromWindow"));
        winrt::Windows::UI::WindowId id{};
        HRESULT windowResult = getWindowId ? getWindowId(context.taskbarWnd, &id) : E_NOTIMPL;

        if (SUCCEEDED(windowResult)) {
            windowResult = placement->put_InvokerWindowId(id.Value);
        }

        HRESULT pointResult = placement->put_InvocationPoint({static_cast<float>(context.anchorPoint.x), static_cast<float>(context.anchorPoint.y)});
        PCWSTR name = L"other";

        if (kind == InputPanelKind::Emoji) {
            name = L"emoji";
        } else if (kind == InputPanelKind::Language) {
            name = L"language";
        }

        Wh_Log(L"system panel launch kind=%s monitor=%d point=(%ld,%ld) windowHr=%08X pointHr=%08X", name, context.monitorIndex, context.anchorPoint.x, context.anchorPoint.y, windowResult, pointResult);
    }

    return ShellViewTryShowAsync_Original(coordinator, operation, options);
}

std::atomic<bool> g_systemTrayViewSymbolsHooked{false};

/// Hooks the SystemTray coordinate conversions, once. Every symbol is optional : where one drifted in a Windows update, that part keeps the native behavior and the rest of the mod works as before.
/// @return true when the hook requests were queued (Wh_ApplyHookOperations is needed after Wh_ModInit)
bool HookSystemTrayViewSymbols(HMODULE module) {
    bool expected = false;

    if (!module || !g_systemTrayViewSymbolsHooked.compare_exchange_strong(expected, true)) {
        return false;
    }

    // SystemTray.dll, Taskbar.View.dll
    WindhawkUtils::SYMBOL_HOOK systemTrayHooks[] = {
        {
            {LR"(private: struct winrt::Windows::Foundation::Point __cdecl winrt::SystemTray::implementation::NotificationAreaIconsDataModel::GetInvocationPointRelativeToScreen(struct winrt::Windows::Foundation::Point const &))"},
            &NotificationAreaIconsDataModel_GetInvocationPointRelativeToScreen_Original,
            NotificationAreaIconsDataModel_GetInvocationPointRelativeToScreen_Hook,
            true,
        },
        {
            {LR"(private: struct winrt::Windows::Foundation::Rect __cdecl winrt::SystemTray::implementation::NotificationAreaIconsDataModel::GetIconBoundsRelativeToScreen(struct winrt::Windows::Foundation::Rect const &))"},
            &NotificationAreaIconsDataModel_GetIconBoundsRelativeToScreen_Original,
            NotificationAreaIconsDataModel_GetIconBoundsRelativeToScreen_Hook,
            true,
        },
        {
            {LR"(struct tagRECT __cdecl GetScreenRectFromXamlElement(struct winrt::Windows::UI::Xaml::FrameworkElement,struct HWND__ *))"},
            &GetScreenRectFromXamlElement_Original,
            GetScreenRectFromXamlElement_Hook,
            true,
        },
        {
            {LR"(private: struct tagRECT __cdecl winrt::SystemTray::implementation::DragDropManager::ScreenRectForElement(struct winrt::Windows::UI::Xaml::FrameworkElement const &,struct HWND__ *))"},
            &DragDropManager_ScreenRectForElement_Original,
            DragDropManager_ScreenRectForElement_Hook,
            true,
        },
        {
            {LR"(private: struct tagPOINT __cdecl winrt::SystemTray::implementation::DragDropManager::ElementPointToScreenPoint(struct winrt::SystemTray::implementation::NotifyIconView const &,struct HWND__ *,struct winrt::Windows::UI::Xaml::Input::PointerRoutedEventArgs const &))"},
            &DragDropManager_ElementPointToScreenPoint_Original,
            DragDropManager_ElementPointToScreenPoint_Hook,
            true,
        },
        {
            {LR"(private: bool __cdecl winrt::SystemTray::implementation::DragDropManager::HitTestChevron(struct tagPOINT))"},
            &DragDropManager_HitTestChevron_Original,
            DragDropManager_HitTestChevron_Hook,
            true,
        },
        {{LR"(public: virtual int __cdecl winrt::impl::produce<struct winrt::SystemTray::implementation::EmojiAndMoreSystemTrayIconDataModel,struct winrt::SystemTray::IIconDataModel>::OnIconClicked(void *))"}, &SystemPanelClick<InputPanelKind::Emoji>::original, SystemPanelClick<InputPanelKind::Emoji>::Hook, true},
        {{LR"(public: virtual int __cdecl winrt::impl::produce<struct winrt::SystemTray::implementation::TouchKeyboardSystemTrayIconDataModel,struct winrt::SystemTray::IIconDataModel>::OnIconClicked(void *))"}, &SystemPanelClick<InputPanelKind::Keyboard>::original, SystemPanelClick<InputPanelKind::Keyboard>::Hook, true},
        {{LR"(public: virtual int __cdecl winrt::impl::produce<struct winrt::SystemTray::implementation::LanguageSystemTrayIconDataModel,struct winrt::SystemTray::IIconDataModel>::OnIconClicked(void *))"}, &SystemPanelClick<InputPanelKind::Language>::original, SystemPanelClick<InputPanelKind::Language>::Hook, true},
        {{LR"(public: __cdecl winrt::impl::consume_WindowsUdk_UI_Shell_IShellViewCoordinator<struct winrt::WindowsUdk::UI::Shell::IShellViewCoordinator>::TryShowAsync(struct winrt::WindowsUdk::UI::Shell::ShowShellViewOptions const &)const )"}, &ShellViewTryShowAsync_Original, ShellViewTryShowAsync_Hook, true},
    };

    if (!HookSymbols(module, systemTrayHooks, ARRAYSIZE(systemTrayHooks))) {
        Wh_Log(L"failed to hook SystemTray symbols");

        return false;
    }

    Wh_Log(L"system panel hooks launch=%d keyboard=%d language=%d emoji=%d", !!ShellViewTryShowAsync_Original, !!SystemPanelClick<InputPanelKind::Keyboard>::original, !!SystemPanelClick<InputPanelKind::Language>::original, !!SystemPanelClick<InputPanelKind::Emoji>::original);

    Wh_Log(
        L"hooked SystemTray symbols invocationPoint=%d iconBounds=%d iconRect=%d "
        L"dragRect=%d dragPoint=%d dragChevron=%d",
        NotificationAreaIconsDataModel_GetInvocationPointRelativeToScreen_Original != nullptr,
        NotificationAreaIconsDataModel_GetIconBoundsRelativeToScreen_Original != nullptr,
        GetScreenRectFromXamlElement_Original != nullptr,
        DragDropManager_ScreenRectForElement_Original != nullptr,
        DragDropManager_ElementPointToScreenPoint_Original != nullptr,
        DragDropManager_HitTestChevron_Original != nullptr
    );

    return true;
}

using ShowLanguagePicker_t = HRESULT(WINAPI*)(void*, const void*, const RECT*, int, bool, DWORD, int);
ShowLanguagePicker_t ShowLanguagePicker_Original;

HRESULT WINAPI ShowLanguagePicker_Hook(void* handler, const void* hotkey, const RECT* anchor, int placement, bool shellShow, DWORD flags, int mode) {
    ProxyFlyoutContext context;
    RECT icon{};

    if (shellShow && !hotkey && !anchor && TryGetSystemPanelContext(&context)) {
        UINT64 launch = g_inputPanelLaunch.load();
        bool language = launch == InputPanelLaunch(context.generation, InputPanelKind::Language);
        // On builds without a language-model symbol, the null-anchor shell request identifies this native receiver
        bool nativeShellRequest = mode == 1 && placement == 0 && launch == InputPanelLaunch(context.generation, InputPanelKind::Other);

        if ((language || nativeShellRequest) && g_inputPanelLaunch.compare_exchange_strong(launch, 0)) {
            POINT click = context.anchorPoint;
            icon = {click.x, click.y, click.x + 1, click.y + 1};

            if (context.taskbarRectValid && PtInRect(&context.taskbarRect, click)) {
                const RECT& bar = context.taskbarRect;

                if (bar.right - bar.left >= bar.bottom - bar.top) {
                    icon.top = bar.top;
                    icon.bottom = bar.bottom;
                } else {
                    icon.left = bar.left;
                    icon.right = bar.right;
                }
            }

            anchor = &icon;
            Wh_Log(L"InputSwitch native anchor monitor=%d rect=(%ld,%ld,%ld,%ld)", context.monitorIndex, icon.left, icon.top, icon.right, icon.bottom);
        }
    }

    return ShowLanguagePicker_Original(handler, hotkey, anchor, placement, shellShow, flags, mode);
}

std::atomic<bool> g_inputSwitchSymbolsHooked{false};

bool HookInputSwitchSymbols(HMODULE module) {
    if (!module || g_inputSwitchSymbolsHooked.exchange(true)) {
        return false;
    }

    WindhawkUtils::SYMBOL_HOOK inputSwitchDllHooks[] = {
        {{LR"(public: long __cdecl CTsfHandler::HookupModalAndShow(struct HOTKEY_INFO const *,struct tagRECT const *,enum __MIDL___MIDL_itf_inputswitchserver_0000_0000_0006,bool,unsigned long,enum __MIDL___MIDL_itf_inputswitchserver_0000_0000_0005))"}, &ShowLanguagePicker_Original, ShowLanguagePicker_Hook, true},
    };
    bool ok = HookSymbols(module, inputSwitchDllHooks, ARRAYSIZE(inputSwitchDllHooks));
    Wh_Log(L"InputSwitch language picker anchor hook available=%d", !!ShowLanguagePicker_Original);

    return ok && ShowLanguagePicker_Original;
}

using LoadLibraryExW_t = decltype(&LoadLibraryExW);
LoadLibraryExW_t LoadLibraryExW_Original;

/// Resolve optional tray and language-picker symbols when Explorer loads their modules after startup
HMODULE WINAPI LoadLibraryExW_Hook(LPCWSTR libFileName, HANDLE file, DWORD flags) {
    HMODULE module = LoadLibraryExW_Original(libFileName, file, flags);

    if (module && !IsModUnloading() && !(flags & (LOAD_LIBRARY_AS_DATAFILE | LOAD_LIBRARY_AS_DATAFILE_EXCLUSIVE | LOAD_LIBRARY_AS_IMAGE_RESOURCE | DONT_RESOLVE_DLL_REFERENCES))) {
        // Either component can arrive as a dependency of the requested DLL
        bool queued = !g_systemTrayViewSymbolsHooked.load() && HookSystemTrayViewSymbols(GetSystemTrayViewModule());

        if (!g_inputSwitchSymbolsHooked.load() && HookInputSwitchSymbols(GetModuleHandleW(L"InputSwitch.dll"))) {
            queued = true;
        }

        if (queued) {
            Wh_ApplyHookOperations();
        }
    }

    return module;
}

/// Resolves and hooks every required taskbar.dll symbol in a single HookSymbols pass : if any symbol drifted in a Windows update the mod refuses to load instead of half-loading
bool HookTaskbarDllSymbols() {
    HMODULE module = LoadLibraryEx(L"taskbar.dll", nullptr, LOAD_LIBRARY_SEARCH_SYSTEM32);

    if (!module) {
        Wh_Log(L"failed to load taskbar.dll");

        return false;
    }

    WindhawkUtils::SYMBOL_HOOK taskbarDllHooks[] = {
        {
            {LR"(const CTaskBand::`vftable'{for `ITaskListWndSite'})"},
            &CTaskBand_ITaskListWndSite_vftable,
        },
        {
            {LR"(const CSecondaryTaskBand::`vftable'{for `ITaskListWndSite'})"},
            &CSecondaryTaskBand_ITaskListWndSite_vftable,
        },
        {
            {LR"(public: virtual class std::shared_ptr<class TaskbarHost> __cdecl CTaskBand::GetTaskbarHost(void)const )"},
            &CTaskBand_GetTaskbarHost_Original,
        },
        {
            {LR"(public: virtual class std::shared_ptr<class TaskbarHost> __cdecl CSecondaryTaskBand::GetTaskbarHost(void)const )"},
            &CSecondaryTaskBand_GetTaskbarHost_Original,
        },
        {
            {LR"(public: int __cdecl TaskbarHost::FrameHeight(void)const )"},
            &TaskbarHost_FrameHeight_Original,
        },
        {
            {LR"(public: void __cdecl std::_Ref_count_base::_Decref(void))"},
            &std__Ref_count_base__Decref_Original,
        },
        {
            {LR"(public: virtual void __cdecl TrayUI::StartTaskbar(void))"},
            &TrayUI_StartTaskbar_Original,
            TrayUI_StartTaskbar_Hook,
        },
        {
            {LR"(public: long __cdecl TrayUI::_SetStuckMonitor(struct HMONITOR__ *))"},
            &TrayUI__SetStuckMonitor_Original,
            TrayUI__SetStuckMonitor_Hook,
        },
        {
            {LR"(public: virtual struct HWND__ * __cdecl CSecondaryTray::GetTrayWindow(void))"},
            &CSecondaryTray_GetTrayWindow_Original,
        },
        {
            {LR"(public: virtual void __cdecl CSecondaryTray::InitModelAndHost(struct winrt::WindowsUdk::UI::Shell::TaskbarModel))"},
            &CSecondaryTray_InitModelAndHost_Original,
            CSecondaryTray_InitModelAndHost_Hook,
        },
    };

    if (!HookSymbols(module, taskbarDllHooks, ARRAYSIZE(taskbarDllHooks))) {
        Wh_Log(L"failed to hook taskbar.dll symbols");

        return false;
    }

    Wh_Log(L"hooked taskbar.dll symbols");

    return true;
}

using PanelRect = winrt::Windows::Foundation::Rect;

struct KeyboardPlacement {
    void* policy = nullptr;
    UINT viewId = 0;
    ProxyFlyoutContext context;
    bool nativePlacement = false;

    bool Matches(void* owner, UINT view) const {
        return owner && policy == owner && viewId == view;
    }
};
KeyboardPlacement g_openKeyboard;
// The native primary keyboard can already be open through focus, accessibility or the primary taskbar
void* g_primaryKeyboardPolicy = nullptr;
UINT g_primaryKeyboardViewId = 0;
// An emoji transition can hide and re-show the same keyboard view in one launch
KeyboardPlacement g_keyboardBeforeEmoji;
LONG g_emojiGeneration = 0;
SRWLOCK g_keyboardLock = SRWLOCK_INIT;

struct KeyboardEditFocus {
    void* policy = nullptr;
    bool focused = false;
    UINT64 revision = 0;
};
KeyboardEditFocus g_keyboardEditFocus;

void ClearKeyboardPlacement(void* policy, UINT viewId, LONG generation) {
    AcquireSRWLockExclusive(&g_keyboardLock);

    if (!policy || (g_openKeyboard.Matches(policy, viewId) && (!generation || g_openKeyboard.context.generation == generation))) {
        g_openKeyboard = {};
    }

    if (!policy || (g_keyboardBeforeEmoji.Matches(policy, viewId) && (!generation || g_keyboardBeforeEmoji.context.generation == generation))) {
        g_keyboardBeforeEmoji = {};
        g_emojiGeneration = 0;
    }

    ReleaseSRWLockExclusive(&g_keyboardLock);
}

bool CaptureKeyboardForEmoji(LONG generation) {
    AcquireSRWLockExclusive(&g_keyboardLock);

    if (g_openKeyboard.policy || generation != g_emojiGeneration) {
        g_keyboardBeforeEmoji = g_openKeyboard;
        g_emojiGeneration = generation;
    }

    bool open = g_keyboardBeforeEmoji.policy != nullptr;
    ReleaseSRWLockExclusive(&g_keyboardLock);

    return open;
}

bool TryGetKeyboardPlacement(void* policy, UINT viewId, ProxyFlyoutContext* context) {
    AcquireSRWLockShared(&g_keyboardLock);
    bool matched = g_openKeyboard.Matches(policy, viewId) && !g_openKeyboard.nativePlacement;

    if (matched) {
        *context = g_openKeyboard.context;
    }

    ReleaseSRWLockShared(&g_keyboardLock);

    if (!matched || IsActiveFlyoutRedirectionSuppressed()) {
        return false;
    }

    MONITORINFO info{sizeof(info)};

    if (!IsWindow(context->taskbarWnd) || !GetMonitorInfoW(context->monitor, &info)) {
        ClearKeyboardPlacement(policy, viewId, context->generation);

        return false;
    }

    return true;
}

void ObserveKeyboardEditFocus(void* policy, bool focused, const UINT64* expectedRevision = nullptr) {
    AcquireSRWLockExclusive(&g_keyboardLock);

    if (!expectedRevision || g_keyboardEditFocus.revision == *expectedRevision) {
        g_keyboardEditFocus = {policy, focused, g_keyboardEditFocus.revision + 1};

        if (focused && g_openKeyboard.policy == policy) {
            g_openKeyboard.nativePlacement = true;
        }

        if (focused && g_keyboardBeforeEmoji.policy == policy) {
            g_keyboardBeforeEmoji.nativePlacement = true;
        }
    }

    ReleaseSRWLockExclusive(&g_keyboardLock);
}

using SetPrimaryKeyboardView_t = HRESULT(WINAPI*)(void*, UINT);
SetPrimaryKeyboardView_t SetPrimaryKeyboardView_Original;
HRESULT WINAPI SetPrimaryKeyboardView_Hook(void* policy, UINT viewId) {
    HRESULT hr = SetPrimaryKeyboardView_Original(policy, viewId);

    if (SUCCEEDED(hr)) {
        AcquireSRWLockExclusive(&g_keyboardLock);
        g_primaryKeyboardPolicy = policy;
        g_primaryKeyboardViewId = viewId;
        ReleaseSRWLockExclusive(&g_keyboardLock);
    }

    return hr;
}

using KeyboardEditFocus_t = HRESULT(WINAPI*)(void*, BYTE, int*);
KeyboardEditFocus_t KeyboardEditFocus_Original;
HRESULT WINAPI KeyboardEditFocus_Hook(void* policy, BYTE focused, int* request) {
    HRESULT hr = KeyboardEditFocus_Original(policy, focused, request);

    if (SUCCEEDED(hr)) {
        ObserveKeyboardEditFocus(policy, focused != 0);
    }

    return hr;
}

// GetShellState supplies native edit focus before building the primary keyboard's size options
using KeyboardShellState_t = HRESULT(WINAPI*)(void*, int, BYTE*, BYTE*, int*, void**);
KeyboardShellState_t KeyboardShellState_Original;
using PublishKeyboardScale_t = HRESULT(WINAPI*)(void*);
PublishKeyboardScale_t PublishKeyboardScale;

// Both show paths publish the previous scale before GetShellState rebuilds the size options
struct KeyboardShowAdapterScope {
    static inline thread_local KeyboardShowAdapterScope* current = nullptr;
    void* adapter;
    void* storedOptions;
    KeyboardShowAdapterScope* previous;

    explicit KeyboardShowAdapterScope(void* owner, void* options = nullptr) : adapter(owner), storedOptions(options), previous(std::exchange(current, this)) {}
    ~KeyboardShowAdapterScope() {
        current = previous;
    }

    // The stored-data method sends its by-value WRL ComPtr even after GetShellState builds a fresh vector. Its native destructor releases the reference in this slot
    void UseFreshOptions(::IUnknown* fresh) const {
        if (!storedOptions || !fresh) {
            return;
        }

        ::IUnknown* old;
        std::memcpy(&old, storedOptions, sizeof(old));

        if (old != fresh) {
            fresh->AddRef();
            std::memcpy(storedOptions, &fresh, sizeof(fresh));

            if (old) {
                old->Release();
            }
        }
    }
};

using ProcessKeyboardShow_t = HRESULT(WINAPI*)(void*, int, bool*);
ProcessKeyboardShow_t ProcessKeyboardShow_Original;
HRESULT WINAPI ProcessKeyboardShow_Hook(void* adapter, int viewType, bool* result) {
    KeyboardShowAdapterScope scope(viewType == 0 ? adapter : nullptr);

    return ProcessKeyboardShow_Original(adapter, viewType, result);
}

// Forward the native ComPtr argument as its ABI word, leaving its ownership with the original method
using ProcessStoredKeyboardShow_t = HRESULT(WINAPI*)(void*, void*, int, int);
ProcessStoredKeyboardShow_t ProcessStoredKeyboardShow_Original;
HRESULT WINAPI ProcessStoredKeyboardShow_Hook(void* adapter, void* options, int viewType, int modality) {
    KeyboardShowAdapterScope scope(viewType == 0 ? adapter : nullptr, options);

    return ProcessStoredKeyboardShow_Original(adapter, options, viewType, modality);
}
using KeyboardSizeOptions_t = HRESULT(WINAPI*)(void*, void**);
KeyboardSizeOptions_t KeyboardSizeOptions;
using CopyKeyboardMonitor_t = void*(WINAPI*)(void*, const void*);
CopyKeyboardMonitor_t CopyKeyboardMonitor_Original;
using SetKeyboardMonitor_t = void(WINAPI*)(void*, HMONITOR);
SetKeyboardMonitor_t SetKeyboardMonitor;

struct KeyboardSizeScope;
thread_local KeyboardSizeScope* g_keyboardSizeScope = nullptr;

struct KeyboardSizeScope {
    HMONITOR target;
    BYTE focused = TRUE;
    bool sized = false;
    KeyboardSizeScope* previous;

    explicit KeyboardSizeScope(HMONITOR monitor) : target(monitor), previous(g_keyboardSizeScope) {
        g_keyboardSizeScope = this;
    }
    ~KeyboardSizeScope() {
        g_keyboardSizeScope = previous;
    }
};

HMONITOR GetKeyboardSizeMonitor(void* policy) {
    if (IsActiveFlyoutRedirectionSuppressed()) {
        return nullptr;
    }

    ProxyFlyoutContext clicked;
    bool hasClick = TryGetSystemPanelContext(&clicked);
    UINT64 launch = g_inputPanelLaunch.load();

    if (hasClick && launch == InputPanelLaunch(clicked.generation, InputPanelKind::Keyboard)) {
        return clicked.monitor;
    }

    AcquireSRWLockShared(&g_keyboardLock);
    KeyboardPlacement keyboard = g_openKeyboard;

    if (!keyboard.policy && hasClick && launch == InputPanelLaunch(clicked.generation, InputPanelKind::Emoji) && g_emojiGeneration == clicked.generation) {
        keyboard = g_keyboardBeforeEmoji;
    }

    ReleaseSRWLockShared(&g_keyboardLock);
    MONITORINFO info{sizeof(info)};

    return policy && keyboard.policy == policy && !keyboard.nativePlacement && IsWindow(keyboard.context.taskbarWnd) &&
           GetMonitorInfoW(keyboard.context.monitor, &info) ? keyboard.context.monitor : nullptr;
}

HRESULT WINAPI KeyboardShellState_Hook(void* policy, int viewType, BYTE* focused, BYTE* secondFlag, int* modality, void** options) {
    // CoreKeyboardViewType 0 is the primary touch keyboard. A nested query for another view masks the outer scope
    bool primary = viewType == 0 && focused;
    KeyboardSizeScope scope(primary ? GetKeyboardSizeMonitor(policy) : nullptr);
    auto* show = KeyboardShowAdapterScope::current;
    KeyboardShowAdapterScope nestedQuery(nullptr);
    AcquireSRWLockShared(&g_keyboardLock);
    UINT64 revision = g_keyboardEditFocus.revision;
    ReleaseSRWLockShared(&g_keyboardLock);
    HRESULT hr = KeyboardShellState_Original(policy, viewType, primary ? &scope.focused : focused, secondFlag, modality, options);

    if (primary) {
        *focused = scope.focused;

        if (SUCCEEDED(hr)) {
            ObserveKeyboardEditFocus(policy, scope.focused != 0, &revision);

            if (show && show->adapter && scope.sized && options) {
                show->UseFreshOptions(static_cast<::IUnknown*>(*options));
            }

            if (show && show->adapter && PublishKeyboardScale) {
                // The adapter compares against its last published value. This also restores native sizing on a later focused show
                HRESULT scaleHr = PublishKeyboardScale(show->adapter);

                if (scope.sized || FAILED(scaleHr)) {
                    Wh_Log(L"keyboard scale refresh monitor=%d hr=%08X", scope.target ? GetMonitorIndex(scope.target) : 0, scaleHr);
                }
            } else if (scope.sized) {
                Wh_Log(L"native keyboard options sized on monitor %d at %u DPI", GetMonitorIndex(scope.target), GetMonitorDpiOrDefault(scope.target));
            }
        }
    }

    return hr;
}

DWORD64 KeyboardCallerFunction(void* returnAddress) {
    DWORD64 imageBase = 0;
    auto entry = RtlLookupFunctionEntry(reinterpret_cast<DWORD64>(returnAddress), &imageBase, nullptr);

    return entry ? imageBase + entry->BeginAddress : 0;
}

// Only the options provider's copies are retargeted. Windows supplies monitor bounds, scale and work area together through SetMonitor
void* WINAPI CopyKeyboardMonitor_Hook(void* destination, const void* source) {
    void* result = CopyKeyboardMonitor_Original(destination, source);
    auto scope = g_keyboardSizeScope;

    if (scope && scope->target && !scope->focused && destination != source && KeyboardSizeOptions && SetKeyboardMonitor) {
        if (KeyboardCallerFunction(__builtin_return_address(0)) == reinterpret_cast<DWORD64>(KeyboardSizeOptions)) {
            SetKeyboardMonitor(destination, scope->target);
            scope->sized = true;
        }
    }

    return result;
}


using VerifyKeyboardResize_t = HRESULT(WINAPI*)(void*, UINT, winrt::Windows::Foundation::Size, PanelRect, BYTE, PanelRect*, BYTE*);
VerifyKeyboardResize_t VerifyKeyboardResize_Original;
using VerifyKeyboardHide_t = HRESULT(WINAPI*)(void*, UINT, UINT*, BYTE*);
VerifyKeyboardHide_t VerifyKeyboardHide_Original;
using KeyboardViewDestroyed_t = HRESULT(WINAPI*)(void*, UINT);
KeyboardViewDestroyed_t KeyboardViewDestroyed_Original;
using KeyboardDragEnded_t = HRESULT(WINAPI*)(void*, UINT, PanelRect, int*, UINT*, PanelRect*, int*);
KeyboardDragEnded_t KeyboardDragEnded_Original;

// The native 72-byte position request is passed indirectly on both x64 and ARM64
using VerifyInputPanelShow_t = HRESULT(WINAPI*)(void*, void*, UINT, BYTE, UINT*, PanelRect*, BYTE*);
VerifyInputPanelShow_t VerifyInputPanelShow_Original;

using OcclusionKind = winrt::Windows::UI::ViewManagement::Core::CoreInputViewOcclusionKind;
constexpr GUID kDesktopKeyboardHostingPolicyId{0x18e242ef, 0x28c4, 0x5127, {0x97, 0xa6, 0x40, 0xb9, 0x49, 0x15, 0xe4, 0x60}};
constexpr GUID kShellKeyboardHostingPolicyId{0x538fe260, 0xef5c, 0x5d04, {0x98, 0x90, 0x78, 0x5e, 0xd8, 0x7a, 0xcf, 0xa5}};
using KeyboardOcclusionKind_t = HRESULT(WINAPI*)(void*, UINT, OcclusionKind*);
KeyboardOcclusionKind_t KeyboardOcclusionKind;

void* PrimaryKeyboardShowingResponse;
// Windows converts the visible-view rectangles to physical pixels in the same callback that requested show or resize approval
struct KeyboardRegionRequest {
    static inline thread_local KeyboardRegionRequest* current = nullptr;
    KeyboardRegionRequest* previous = std::exchange(current, this);
    DWORD64 caller = 0;
    void* policy = nullptr;
    UINT viewId = 0;
    LONG generation = 0;

    ~KeyboardRegionRequest() {
        current = previous;
    }

    static void ClearPlacement() {
        if (current) {
            current->caller = 0;
        }
    }

    static void RecordPlacement(void* owner, UINT view, LONG placementGeneration, void* returnAddress) {
        if (auto* request = current) {
            request->caller = KeyboardCallerFunction(returnAddress);
            request->policy = owner;
            request->viewId = view;
            request->generation = placementGeneration;
        }
    }
};

using InputAppRequestedShow_t = HRESULT(WINAPI*)(void*, void*, void*);
InputAppRequestedShow_t InputAppRequestedShow_Original;
HRESULT WINAPI InputAppRequestedShow_Hook(void* adapter, void* manager, void* args) {
    KeyboardRegionRequest request;

    return InputAppRequestedShow_Original(adapter, manager, args);
}

using KeyboardCurrentScale_t = HRESULT(WINAPI*)(::IUnknown*, UINT*);
KeyboardCurrentScale_t KeyboardCurrentScale_Original;
HRESULT WINAPI KeyboardCurrentScale_Hook(::IUnknown* desktopPolicy, UINT* scale) {
    HRESULT hr = KeyboardCurrentScale_Original(desktopPolicy, scale);

    if (FAILED(hr) || !scale) {
        return hr;
    }

    auto caller = KeyboardCallerFunction(__builtin_return_address(0));
    auto* request = KeyboardRegionRequest::current;
    bool visibleRegions = request && caller && caller == request->caller;

    if (!caller || (!visibleRegions && caller != reinterpret_cast<DWORD64>(PrimaryKeyboardShowingResponse))) {
        return hr;
    }

    // The later primary-view response uses the same scale for its view options
    AcquireSRWLockShared(&g_keyboardLock);
    KeyboardPlacement keyboard = g_openKeyboard;
    ReleaseSRWLockShared(&g_keyboardLock);

    if (visibleRegions && (!keyboard.Matches(request->policy, request->viewId) || keyboard.context.generation != request->generation)) {
        return hr;
    }

    winrt::com_ptr<::IUnknown> shellPolicy;
    ProxyFlyoutContext context;

    if (keyboard.policy && !keyboard.nativePlacement &&
        SUCCEEDED(desktopPolicy->QueryInterface(kShellKeyboardHostingPolicyId, shellPolicy.put_void())) &&
        TryGetKeyboardPlacement(shellPolicy.get(), keyboard.viewId, &context) && context.generation == keyboard.context.generation) {
        static const auto getScale = reinterpret_cast<decltype(&GetScaleFactorForMonitor)>(GetProcAddress(GetModuleHandleW(L"shcore.dll"), "GetScaleFactorForMonitor"));
        DEVICE_SCALE_FACTOR target{};

        if (getScale && SUCCEEDED(getScale(context.monitor, &target)) && target > 0 && *scale != static_cast<UINT>(target)) {
            Wh_Log(L"keyboard %s scale monitor=%d from %u to %u percent", visibleRegions ? L"visible region" : L"view", context.monitorIndex, *scale, static_cast<UINT>(target));
            *scale = static_cast<UINT>(target);
        }
    }

    return hr;
}

void PlaceApprovedInputPanel(PanelRect* panel, const ProxyFlyoutContext& context, bool keyboard = false, void* policy = nullptr, UINT viewId = 0) {
    if (!panel || !(panel->Width > 0 && panel->Height > 0)) {
        return;
    }

    double right = static_cast<double>(panel->X) + panel->Width;
    double bottom = static_cast<double>(panel->Y) + panel->Height;

    if (!(panel->X >= static_cast<double>(LONG_MIN) && panel->Y >= static_cast<double>(LONG_MIN) && right <= LONG_MAX && bottom <= LONG_MAX)) {
        return;
    }

    RECT requested{std::lround(panel->X), std::lround(panel->Y), std::lround(right), std::lround(bottom)};
    HMONITOR from = GetActualMonitorFromRect(&requested, MONITOR_DEFAULTTONEAREST);
    MONITORINFO source{sizeof(source)}, target{sizeof(target)};

    if (!from || (!keyboard && from == context.monitor) || !GetMonitorInfoW(from, &source) || !GetMonitorInfoW(context.monitor, &target) ||
        IsRectEmpty(&requested) || IsRectEmpty(&target.rcWork)) {

            return;
    }

    // Docked keyboards span the monitor even when the shell has reserved part of its work area
    bool docked = requested.left <= source.rcMonitor.left + 1 && requested.right >= source.rcMonitor.right - 1;

    if (keyboard && policy && KeyboardOcclusionKind) {
        // Show and resize receive IShellKeyboardHostingPolicy. GetOcclusionKind belongs to IDesktopKeyboardHostingPolicy on the same object
        winrt::com_ptr<::IUnknown> desktopPolicy;
        OcclusionKind nativeKind{};

        if (SUCCEEDED(static_cast<::IUnknown*>(policy)->QueryInterface(kDesktopKeyboardHostingPolicyId, desktopPolicy.put_void())) &&
            SUCCEEDED(KeyboardOcclusionKind(desktopPolicy.get(), viewId, &nativeKind))) {
            docked = nativeKind == OcclusionKind::Docked;
        }
    }

    RECT fitted = FitPanelRect(requested, docked ? source.rcMonitor : source.rcWork, docked ? target.rcMonitor : target.rcWork,
                               GetMonitorDpiOrDefault(from), GetMonitorDpiOrDefault(context.monitor), false, docked);
    if (EqualRect(&requested, &fitted)) {
        return;
    }

    *panel = {static_cast<float>(fitted.left), static_cast<float>(fitted.top), static_cast<float>(fitted.right - fitted.left), static_cast<float>(fitted.bottom - fitted.top)};
    Wh_Log(L"%s placement monitor=%d (%ld,%ld,%ld,%ld) to (%ld,%ld,%ld,%ld)", keyboard ? L"touch keyboard" : L"input panel", context.monitorIndex, requested.left, requested.top, requested.right, requested.bottom, fitted.left, fitted.top, fitted.right, fitted.bottom);
}

HRESULT WINAPI VerifyInputPanelShow_Hook(void* policy, void* request, UINT viewId, BYTE flag, UINT* result, PanelRect* rect, BYTE* approved) {
    KeyboardRegionRequest::ClearPlacement();
    HRESULT hr = VerifyInputPanelShow_Original(policy, request, viewId, flag, result, rect, approved);
    ProxyFlyoutContext context;

    if (FAILED(hr) || !approved || !*approved || !rect) {
        return hr;
    }

    UINT64 launch = g_inputPanelLaunch.load();

    if (TryGetSystemPanelContext(&context) && static_cast<UINT32>(launch >> 32) == static_cast<UINT32>(context.generation) &&
        static_cast<InputPanelKind>(launch) != InputPanelKind::Language && g_inputPanelLaunch.compare_exchange_strong(launch, 0)) {
        bool keyboard = static_cast<InputPanelKind>(launch) == InputPanelKind::Keyboard;
        bool nativeFocus = false;
        AcquireSRWLockExclusive(&g_keyboardLock);

        if (keyboard) {
            // A mod attached mid-session can see a show before the first focus report. Let Windows choose in that case
            nativeFocus = g_keyboardEditFocus.policy != policy || g_keyboardEditFocus.focused;

            if (VerifyKeyboardHide_Original && KeyboardViewDestroyed_Original) {
                g_openKeyboard = {policy, viewId, context, nativeFocus};
            }
        } else if (static_cast<InputPanelKind>(launch) == InputPanelKind::Emoji || static_cast<InputPanelKind>(launch) == InputPanelKind::Other) {
            if (g_emojiGeneration == context.generation && g_keyboardBeforeEmoji.Matches(policy, viewId)) {
                g_openKeyboard = g_keyboardBeforeEmoji;
            }

            if (g_openKeyboard.Matches(policy, viewId)) {
                keyboard = true;
                // A hide that finishes after this show must not clear the reopened keyboard session
                g_openKeyboard.context.generation = context.generation;
                context = g_openKeyboard.context;
                nativeFocus = g_openKeyboard.nativePlacement;
            }
        }

        g_keyboardBeforeEmoji = {};
        g_emojiGeneration = 0;
        ReleaseSRWLockExclusive(&g_keyboardLock);

        if (!nativeFocus) {
            PlaceApprovedInputPanel(rect, context, keyboard, policy, viewId);

            if (keyboard) {
                KeyboardRegionRequest::RecordPlacement(policy, viewId, context.generation, __builtin_return_address(0));
            }
        }

        if (keyboard) {
            Wh_Log(L"touch keyboard show view=%u placement=%s clickedMonitor=%d rect=(%.0f,%.0f %.0fx%.0f)", viewId, nativeFocus ? L"native focus" : L"tray", context.monitorIndex, rect->X, rect->Y, rect->Width, rect->Height);
        }
    } else if (TryGetKeyboardPlacement(policy, viewId, &context)) {
        PlaceApprovedInputPanel(rect, context, true, policy, viewId);
        KeyboardRegionRequest::RecordPlacement(policy, viewId, context.generation, __builtin_return_address(0));
    } else if (VerifyKeyboardHide_Original && KeyboardViewDestroyed_Original) {
        AcquireSRWLockExclusive(&g_keyboardLock);

        if (policy && policy == g_primaryKeyboardPolicy && viewId == g_primaryKeyboardViewId && !g_openKeyboard.Matches(policy, viewId)) {
            g_openKeyboard = {policy, viewId, {}, true};
        }

        ReleaseSRWLockExclusive(&g_keyboardLock);
    }

    return hr;
}

// Windows selects the resize DPI and monitor from the current rectangle before it calculates the new one
HRESULT WINAPI VerifyKeyboardResize_Hook(void* policy, UINT viewId, winrt::Windows::Foundation::Size size, PanelRect current, BYTE flag, PanelRect* rect, BYTE* approved) {
    KeyboardRegionRequest::ClearPlacement();
    ProxyFlyoutContext context;

    if (!TryGetKeyboardPlacement(policy, viewId, &context)) {
        return VerifyKeyboardResize_Original(policy, viewId, size, current, flag, rect, approved);
    }

    PlaceApprovedInputPanel(&current, context, true, policy, viewId);
    HRESULT hr = VerifyKeyboardResize_Original(policy, viewId, size, current, flag, rect, approved);
    Wh_Log(L"touch keyboard resize view=%u monitor=%d current=(%.0f,%.0f %.0fx%.0f) requested=%.0fx%.0f hr=%08X approved=%d",
           viewId, context.monitorIndex, current.X, current.Y, current.Width, current.Height, size.Width, size.Height, hr, SUCCEEDED(hr) && approved && *approved);
    ProxyFlyoutContext latest;

    if (SUCCEEDED(hr) && approved && *approved && TryGetKeyboardPlacement(policy, viewId, &latest) && latest.generation == context.generation) {
        PlaceApprovedInputPanel(rect, context, true, policy, viewId);
        KeyboardRegionRequest::RecordPlacement(policy, viewId, context.generation, __builtin_return_address(0));
    }

    return hr;
}

HRESULT WINAPI VerifyKeyboardHide_Hook(void* policy, UINT viewId, UINT* result, BYTE* approved) {
    ProxyFlyoutContext context;
    AcquireSRWLockShared(&g_keyboardLock);
    bool tracked = g_openKeyboard.Matches(policy, viewId);
    context = g_openKeyboard.context;
    ReleaseSRWLockShared(&g_keyboardLock);
    HRESULT hr = VerifyKeyboardHide_Original(policy, viewId, result, approved);

    if (tracked && SUCCEEDED(hr) && approved && *approved) {
        // The show request and its approval can be handled in different processes. Save the transition in the policy's process too
        ProxyFlyoutContext click;
        bool switchingToEmoji = TryGetSystemPanelContext(&click) && g_inputPanelLaunch.load() == InputPanelLaunch(click.generation, InputPanelKind::Emoji);
        AcquireSRWLockExclusive(&g_keyboardLock);

        if (g_openKeyboard.Matches(policy, viewId) && g_openKeyboard.context.generation == context.generation) {
            if (switchingToEmoji) {
                g_keyboardBeforeEmoji = g_openKeyboard;
                g_emojiGeneration = click.generation;
            }

            g_openKeyboard = {};
        }

        ReleaseSRWLockExclusive(&g_keyboardLock);
    }

    return hr;
}

HRESULT WINAPI KeyboardViewDestroyed_Hook(void* policy, UINT viewId) {
    ClearKeyboardPlacement(policy, viewId);
    AcquireSRWLockExclusive(&g_keyboardLock);

    if (policy == g_primaryKeyboardPolicy && viewId == g_primaryKeyboardViewId) {
        g_primaryKeyboardPolicy = nullptr;
    }

    ReleaseSRWLockExclusive(&g_keyboardLock);

    return KeyboardViewDestroyed_Original(policy, viewId);
}

HRESULT WINAPI KeyboardDragEnded_Hook(void* policy, UINT viewId, PanelRect rect, int* animation, UINT* id, PanelRect* result, int* request) {
    ClearKeyboardPlacement(policy, viewId);

    return KeyboardDragEnded_Original(policy, viewId, rect, animation, id, result, request);
}

/// Hooks the immersive monitor helper in twinui.pcshell.dll. Optional : flyout placement still mostly works through the user32 hooks when these symbols are unavailable.
bool HookTwinuiPcshellSymbols() {
    HMODULE module = LoadLibraryEx(L"twinui.pcshell.dll", nullptr, LOAD_LIBRARY_SEARCH_SYSTEM32);

    if (!module) {
        Wh_Log(L"failed to load twinui.pcshell.dll");

        return false;
    }

    WH_HOOK_SYMBOLS_OPTIONS lookup{sizeof(lookup)};
#ifdef _M_ARM64
    // Shared code ranges need architecture-qualified names that the catalog symbol extractor cannot parse
    // Decorated lookup selects the native entries in a single pass on hybrid and native modules
    lookup.noUndecoratedSymbols = TRUE;
    // twinui.pcshell.dll
    WindhawkUtils::SYMBOL_HOOK twinuiPcshellHooks[] = {
        {
            {L"??4MonitorInformation@KeyboardHosting@@QEAAAEAU01@AEBU01@@Z"},
            &CopyKeyboardMonitor_Original,
            CopyKeyboardMonitor_Hook,
            true,
        },
        {
            {L"?GetCurrentScaleFactor@TabTipAdapterPolicy@KeyboardHosting@@UEAAJPEAI@Z"},
            &KeyboardCurrentScale_Original,
            KeyboardCurrentScale_Hook,
            true,
        },
        {
            {L"?SetPrimaryViewId@TabTipAdapterPolicy@KeyboardHosting@@UEAAJI@Z"},
            &SetPrimaryKeyboardView_Original,
            SetPrimaryKeyboardView_Hook,
            true,
        },
        {{L"?OnInputAppRequestedShow@TabTipAdapter@KeyboardHosting@@AEAAJPEAUICoreKeyboardManager@Core@Text@Internal@UI@Windows@@PEAUICoreKeyboardManagerInputAppRequestedShowEventArgs@45678@@Z"}, &InputAppRequestedShow_Original, InputAppRequestedShow_Hook, true},
        {{L"?ProcessShowRequest@TabTipAdapter@KeyboardHosting@@AEAAJW4CoreKeyboardViewType@Core@Text@Internal@UI@Windows@@PEA_N@Z"}, &ProcessKeyboardShow_Original, ProcessKeyboardShow_Hook, true},
        {{L"?ProcessShowRequestWithStoredData@TabTipAdapter@KeyboardHosting@@AEAAJV?$ComPtr@U?$IVectorView@UCoreKeyboardPositionAndSizeOption@Core@Text@Internal@UI@Windows@@@Collections@Foundation@Windows@@@WRL@Microsoft@@W4CoreKeyboardViewType@Core@Text@Internal@UI@Windows@@W4CoreKeyboardModality@789UI@Windows@@@Z"}, &ProcessStoredKeyboardShow_Original, ProcessStoredKeyboardShow_Hook, true},
        {{L"?SetOverrideMonitorSizeForSIP@TabTipAdapter@KeyboardHosting@@QEAAJXZ"}, &PublishKeyboardScale, nullptr, true},
        {{L"?OnPrimaryViewShowingResponse@TabTipAdapter@KeyboardHosting@@AEAAJPEAUICoreKeyboardManager@Core@Text@Internal@UI@Windows@@PEAUICoreKeyboardManagerPrimaryViewShowingResponseEventArgs@45678@@Z"}, &PrimaryKeyboardShowingResponse, nullptr, true},
        {{L"?GetOcclusionKind@TabTipAdapterPolicy@KeyboardHosting@@UEAAJIPEAW4CoreInputViewOcclusionKind@Core@ViewManagement@UI@Windows@@@Z"}, &KeyboardOcclusionKind, nullptr, true},
        {{L"?HandleEditControlFocusChanged@TabTipAdapterPolicy@KeyboardHosting@@UEAAJEPEAW4ShellRequestType@2Shell@Internal@Windows@@@Z"}, &KeyboardEditFocus_Original, KeyboardEditFocus_Hook, true},
        {{L"?GetShellState@TabTipAdapterPolicy@KeyboardHosting@@UEAAJW4CoreKeyboardViewType@Core@Text@Internal@UI@Windows@@PEAE1PEAW4CoreKeyboardModality@45678@PEAPEAU?$IVectorView@UCoreKeyboardPositionAndSizeOption@Core@Text@Internal@UI@Windows@@@Collections@Foundation@8@@Z"}, &KeyboardShellState_Original, KeyboardShellState_Hook, true},
        {{L"?GetPositionAndSizeOptions@TabTipAdapterPolicy@KeyboardHosting@@AEAAJPEAPEAU?$IVectorView@UCoreKeyboardPositionAndSizeOption@Core@Text@Internal@UI@Windows@@@Collections@Foundation@Windows@@@Z"}, &KeyboardSizeOptions, nullptr, true},
        {{L"?SetMonitor@MonitorInformation@KeyboardHosting@@QEAAXPEAUHMONITOR__@@@Z"}, &SetKeyboardMonitor, nullptr, true},
        {{L"?VerifyInputAppRequestedResize@TabTipAdapterPolicy@KeyboardHosting@@UEAAJIUSize@Foundation@Windows@@URect@45@EPEAU645@PEAE@Z"}, &VerifyKeyboardResize_Original, VerifyKeyboardResize_Hook, true},
        {{L"?VerifyInputAppRequestedHide@TabTipAdapterPolicy@KeyboardHosting@@UEAAJIPEAIPEAE@Z"}, &VerifyKeyboardHide_Original, VerifyKeyboardHide_Hook, true},
        {{L"?OnViewDestroyed@TabTipAdapterPolicy@KeyboardHosting@@UEAAJI@Z"}, &KeyboardViewDestroyed_Original, KeyboardViewDestroyed_Hook, true},
        {{L"?HandleDragEnded@TabTipAdapterPolicy@KeyboardHosting@@UEAAJIURect@Foundation@Windows@@PEAW4MoveAnimationType@2Shell@Internal@5@PEAIPEAU345@PEAW4ShellRequestType@2785@@Z"}, &KeyboardDragEnded_Original, KeyboardDragEnded_Hook, true},
        {{L"?VerifyInputAppRequestedShow@TabTipAdapterPolicy@KeyboardHosting@@UEAAJUCoreKeyboardPositionAndSizeRequest@Core@Text@Internal@UI@Windows@@IEPEAIPEAURect@Foundation@8@PEAE@Z"}, &VerifyInputPanelShow_Original, VerifyInputPanelShow_Hook, true},
        {
            {L"?ConnectToMonitor@ImmersiveMonitorHelper@@QEAA_NPEAUHWND__@@UtagPOINT@@@Z"},
            &ImmersiveMonitorHelper_ConnectToMonitor_Original,
            ImmersiveMonitorHelper_ConnectToMonitor_Hook,
            true,
        },
        {
            {L"?AdjustMonitorConnectedIfNeeded@ImmersiveMonitorHelper@@QEAAJXZ"},
            &ImmersiveMonitorHelper_AdjustMonitorConnectedIfNeeded_Original,
            ImmersiveMonitorHelper_AdjustMonitorConnectedIfNeeded_Hook,
            true,
        },
    };
#else
    // twinui.pcshell.dll
    WindhawkUtils::SYMBOL_HOOK twinuiPcshellHooks[] = {
        {
            {LR"(public: struct KeyboardHosting::MonitorInformation & __cdecl KeyboardHosting::MonitorInformation::operator=(struct KeyboardHosting::MonitorInformation const &))"},
            &CopyKeyboardMonitor_Original,
            CopyKeyboardMonitor_Hook,
            true,
        },
        {
            {LR"(public: virtual long __cdecl KeyboardHosting::TabTipAdapterPolicy::GetCurrentScaleFactor(unsigned int *))"},
            &KeyboardCurrentScale_Original,
            KeyboardCurrentScale_Hook,
            true,
        },
        {
            {LR"(public: virtual long __cdecl KeyboardHosting::TabTipAdapterPolicy::SetPrimaryViewId(unsigned int))"},
            &SetPrimaryKeyboardView_Original,
            SetPrimaryKeyboardView_Hook,
            true,
        },
        {{LR"(private: long __cdecl KeyboardHosting::TabTipAdapter::OnInputAppRequestedShow(struct Windows::UI::Internal::Text::Core::ICoreKeyboardManager *,struct Windows::UI::Internal::Text::Core::ICoreKeyboardManagerInputAppRequestedShowEventArgs *))"}, &InputAppRequestedShow_Original, InputAppRequestedShow_Hook, true},
        {{LR"(private: long __cdecl KeyboardHosting::TabTipAdapter::ProcessShowRequest(enum Windows::UI::Internal::Text::Core::CoreKeyboardViewType,bool *))"}, &ProcessKeyboardShow_Original, ProcessKeyboardShow_Hook, true},
        {{LR"(private: long __cdecl KeyboardHosting::TabTipAdapter::ProcessShowRequestWithStoredData(class Microsoft::WRL::ComPtr<struct Windows::Foundation::Collections::IVectorView<struct Windows::UI::Internal::Text::Core::CoreKeyboardPositionAndSizeOption> >,enum Windows::UI::Internal::Text::Core::CoreKeyboardViewType,enum Windows::UI::Internal::Text::Core::CoreKeyboardModality))"}, &ProcessStoredKeyboardShow_Original, ProcessStoredKeyboardShow_Hook, true},
        {{LR"(public: long __cdecl KeyboardHosting::TabTipAdapter::SetOverrideMonitorSizeForSIP(void))"}, &PublishKeyboardScale, nullptr, true},
        {{LR"(private: long __cdecl KeyboardHosting::TabTipAdapter::OnPrimaryViewShowingResponse(struct Windows::UI::Internal::Text::Core::ICoreKeyboardManager *,struct Windows::UI::Internal::Text::Core::ICoreKeyboardManagerPrimaryViewShowingResponseEventArgs *))"}, &PrimaryKeyboardShowingResponse, nullptr, true},
        {{LR"(public: virtual long __cdecl KeyboardHosting::TabTipAdapterPolicy::GetOcclusionKind(unsigned int,enum Windows::UI::ViewManagement::Core::CoreInputViewOcclusionKind *))"}, &KeyboardOcclusionKind, nullptr, true},
        {{LR"(public: virtual long __cdecl KeyboardHosting::TabTipAdapterPolicy::HandleEditControlFocusChanged(unsigned char,enum Windows::Internal::Shell::KeyboardHosting::ShellRequestType *))"}, &KeyboardEditFocus_Original, KeyboardEditFocus_Hook, true},
        {{LR"(public: virtual long __cdecl KeyboardHosting::TabTipAdapterPolicy::GetShellState(enum Windows::UI::Internal::Text::Core::CoreKeyboardViewType,unsigned char *,unsigned char *,enum Windows::UI::Internal::Text::Core::CoreKeyboardModality *,struct Windows::Foundation::Collections::IVectorView<struct Windows::UI::Internal::Text::Core::CoreKeyboardPositionAndSizeOption> * *))"}, &KeyboardShellState_Original, KeyboardShellState_Hook, true},
        {{LR"(private: long __cdecl KeyboardHosting::TabTipAdapterPolicy::GetPositionAndSizeOptions(struct Windows::Foundation::Collections::IVectorView<struct Windows::UI::Internal::Text::Core::CoreKeyboardPositionAndSizeOption> * *))"}, &KeyboardSizeOptions, nullptr, true},
        {{LR"(public: void __cdecl KeyboardHosting::MonitorInformation::SetMonitor(struct HMONITOR__ *))"}, &SetKeyboardMonitor, nullptr, true},
        {{LR"(public: virtual long __cdecl KeyboardHosting::TabTipAdapterPolicy::VerifyInputAppRequestedResize(unsigned int,struct Windows::Foundation::Size,struct Windows::Foundation::Rect,unsigned char,struct Windows::Foundation::Rect *,unsigned char *))"}, &VerifyKeyboardResize_Original, VerifyKeyboardResize_Hook, true},
        {{LR"(public: virtual long __cdecl KeyboardHosting::TabTipAdapterPolicy::VerifyInputAppRequestedHide(unsigned int,unsigned int *,unsigned char *))"}, &VerifyKeyboardHide_Original, VerifyKeyboardHide_Hook, true},
        {{LR"(public: virtual long __cdecl KeyboardHosting::TabTipAdapterPolicy::OnViewDestroyed(unsigned int))"}, &KeyboardViewDestroyed_Original, KeyboardViewDestroyed_Hook, true},
        {{LR"(public: virtual long __cdecl KeyboardHosting::TabTipAdapterPolicy::HandleDragEnded(unsigned int,struct Windows::Foundation::Rect,enum Windows::Internal::Shell::KeyboardHosting::MoveAnimationType *,unsigned int *,struct Windows::Foundation::Rect *,enum Windows::Internal::Shell::KeyboardHosting::ShellRequestType *))"}, &KeyboardDragEnded_Original, KeyboardDragEnded_Hook, true},
        {{LR"(public: virtual long __cdecl KeyboardHosting::TabTipAdapterPolicy::VerifyInputAppRequestedShow(struct Windows::UI::Internal::Text::Core::CoreKeyboardPositionAndSizeRequest,unsigned int,unsigned char,unsigned int *,struct Windows::Foundation::Rect *,unsigned char *))"}, &VerifyInputPanelShow_Original, VerifyInputPanelShow_Hook, true},
        {
            {LR"(public: bool __cdecl ImmersiveMonitorHelper::ConnectToMonitor(struct HWND__ *,struct tagPOINT))"},
            &ImmersiveMonitorHelper_ConnectToMonitor_Original,
            ImmersiveMonitorHelper_ConnectToMonitor_Hook,
            true,
        },
        {
            {LR"(public: long __cdecl ImmersiveMonitorHelper::AdjustMonitorConnectedIfNeeded(void))"},
            &ImmersiveMonitorHelper_AdjustMonitorConnectedIfNeeded_Original,
            ImmersiveMonitorHelper_AdjustMonitorConnectedIfNeeded_Hook,
            true,
        },
    };
#endif

    if (!HookSymbols(module, twinuiPcshellHooks, ARRAYSIZE(twinuiPcshellHooks), &lookup)) {
        Wh_Log(L"failed to hook twinui.pcshell.dll symbols");

        return false;
    }

    Wh_Log(L"keyboard mode=%d sizing=%d focus=%d input panel placement show=%d resize=%d hide=%d destroy=%d drag=%d", !!KeyboardOcclusionKind, !!(KeyboardShellState_Original && KeyboardSizeOptions && CopyKeyboardMonitor_Original && SetKeyboardMonitor), !!KeyboardEditFocus_Original, !!VerifyInputPanelShow_Original, !!VerifyKeyboardResize_Original, !!VerifyKeyboardHide_Original, !!KeyboardViewDestroyed_Original, !!KeyboardDragEnded_Original);

    if (!ImmersiveMonitorHelper_ConnectToMonitor_Original || !ImmersiveMonitorHelper_AdjustMonitorConnectedIfNeeded_Original) {
        return false;
    }

    Wh_Log(L"hooked twinui.pcshell.dll symbols");

    return true;
}

/// Mod entry point : detects the host process, loads settings, installs symbol hooks (Explorer only) and the shared user32 hooks
BOOL Wh_ModInit() {
    g_modUnloading.store(0, std::memory_order_release);
    g_activeFlyoutRedirectionSuppressionDepth.store(0, std::memory_order_release);
    g_targetProcess = GetTargetProcess();
    LoadSettings();
    Wh_Log(L"init target=%s", TargetProcessToString(g_targetProcess));

    if (IsExplorerTarget()) {
        g_copiedTrayHitTestMessage = RegisterWindowMessageW(L"Windhawk.TaskbarMultiTray.HitTest.v1");
    }

    if (IsExplorerTarget() && !HookTaskbarDllSymbols()) {
        return FALSE;
    }

    if (!HookTwinuiPcshellSymbols()) {
        Wh_Log(L"immersive flyout monitor hook not installed");
    }

    if (IsExplorerTarget()) {
        HMODULE systemTrayModule = GetSystemTrayViewModule();
        HMODULE inputSwitch = GetModuleHandleW(L"InputSwitch.dll");
        HookSystemTrayViewSymbols(systemTrayModule);
        HookInputSwitchSymbols(inputSwitch);

        if (!systemTrayModule || !inputSwitch) {
            // Explorer can load either tray component after mod initialization
            auto loadLibraryExW = reinterpret_cast<LoadLibraryExW_t>(GetProcAddress(GetModuleHandleW(L"kernelbase.dll"), "LoadLibraryExW"));

            if (loadLibraryExW) {
                WindhawkUtils::SetFunctionHook(loadLibraryExW, LoadLibraryExW_Hook, &LoadLibraryExW_Original);
            }
        }
    }

    if (g_targetProcess == TargetProcess::ShellHost) {
        WindhawkUtils::SetFunctionHook(GetMonitorInfoW, GetMonitorInfoW_Hook, &GetMonitorInfoW_Original);
    }

    WindhawkUtils::SetFunctionHook(MonitorFromPoint, MonitorFromPoint_Hook, &MonitorFromPoint_Original);
    WindhawkUtils::SetFunctionHook(MonitorFromRect, MonitorFromRect_Hook, &MonitorFromRect_Original);
    WindhawkUtils::SetFunctionHook(MonitorFromWindow, MonitorFromWindow_Hook, &MonitorFromWindow_Original);
    WindhawkUtils::SetFunctionHook(ShowWindow, ShowWindow_Hook, &ShowWindow_Original);
    WindhawkUtils::SetFunctionHook(SetWindowPos, SetWindowPos_Hook, &SetWindowPos_Original);
    WindhawkUtils::SetFunctionHook(MoveWindow, MoveWindow_Hook, &MoveWindow_Original);
    WindhawkUtils::SetFunctionHook(SetWindowPlacement, SetWindowPlacement_Hook, &SetWindowPlacement_Original);
    WindhawkUtils::SetFunctionHook(DeferWindowPos, DeferWindowPos_Hook, &DeferWindowPos_Original);
    WindhawkUtils::SetFunctionHook(EnumDisplayDevicesW, EnumDisplayDevicesW_Hook, &EnumDisplayDevicesW_Original);
    WindhawkUtils::SetFunctionHook(DispatchMessageW, DispatchMessageW_Hook, &DispatchMessageW_Original);

    return TRUE;
}

/// Post-hook initialization : applies settings and arms the startup retries (Explorer only)
void Wh_ModAfterInit() {
    Wh_Log(L"after init");

    if (IsExplorerTarget()) {
        if (HookInputSwitchSymbols(GetModuleHandleW(L"InputSwitch.dll"))) {
            Wh_ApplyHookOperations();
        }

        // The SystemTray module can load between the init check and the LoadLibraryExW hook going live
        if (!g_systemTrayViewSymbolsHooked.load(std::memory_order_acquire)) {
            if (HMODULE systemTrayModule = GetSystemTrayViewModule(); systemTrayModule && HookSystemTrayViewSymbols(systemTrayModule)) {
                Wh_ApplyHookOperations();
            }
        }

        ApplySettings();
        QueueDeferredApplySettings();
    }
}

/// Complete UI cleanup as one synchronous operation, before clearing the caches it needs. No taskbar-affine state is released by the Windhawk thread.
void UninitFromTaskbarThread(void* parameter) {
    HWND taskbarWnd = static_cast<HWND>(parameter);
    CancelDeferredApplySettings();
    ClearProxyRuntimeState();
    RemoveTaskbarSubclassesFromTaskbarThread(nullptr);
    RestoreNativeTaskbarsFromTaskbarThread(nullptr);
    // The unloading hook passes Explorer's chosen monitor through, undoing selected-monitor retargeting.
    SendMessageW(taskbarWnd, 0x5B8, 0, 0);
    RemoveTaskbarSubclassesFromTaskbarThread(nullptr);
    ClearCachedXamlBindings();
}

/// Fallback when the taskbar thread couldn't run UninitFromTaskbarThread. Only use the per-window helper available in Windhawk 1.6.1 and 1.7.3 and leave XAML state on its owning thread.
void RemoveTaskbarSubclassesFromAnyThread() {
    EnumWindows(
        [](HWND hWnd, LPARAM) -> BOOL {
            DWORD processId = 0;

            if (GetWindowThreadProcessId(hWnd, &processId) && processId == GetCurrentProcessId() && IsTaskbarWindow(hWnd)) {
                KillTimer(hWnd, kDeferredApplySettingsTimerId);
                WindhawkUtils::RemoveWindowSubclassFromAnyThread(hWnd, TaskbarSubclassProc);
            }

            return TRUE;
        },
        0
    );
}

/// Ordered teardown : stop redirection, then wait for all taskbar-thread cleanup before the DLL can unload
void Wh_ModBeforeUninit() {
    Wh_Log(L"before uninit");
    g_modUnloading.store(1, std::memory_order_release);
    ClearKeyboardPlacement();
    ClearSharedProxyFlyoutMonitorState();

    if (!IsExplorerTarget()) {
        return;
    }

    HWND taskbarWnd = FindCurrentProcessTaskbarWnd();

    if (!taskbarWnd) {
        // No taskbar thread is available to release UI objects. Keep the heap-backed references alive rather than releasing them from this thread.
        RemoveTaskbarSubclassesFromAnyThread();

        return;
    }

    if (!RunFromWindowThread(taskbarWnd, UninitFromTaskbarThread, taskbarWnd)) {
        Wh_Log(L"taskbar cleanup could not run, removing subclasses synchronously and retaining XAML references");
        RemoveTaskbarSubclassesFromAnyThread();
    }
}

/// Settings change : reload, reset caches and interaction state, then re-apply
void Wh_ModSettingsChanged() {
    Wh_Log(L"settings changed");
    LoadSettings();
    ClearStickyPlacement(nullptr);
    ClearKeyboardPlacement();
    ClearSharedProxyFlyoutMonitorState();
    ClearCachedXamlBindingsSafely();

    if (IsExplorerTarget()) {
        ApplySettings();
        QueueDeferredApplySettings();
    }
}

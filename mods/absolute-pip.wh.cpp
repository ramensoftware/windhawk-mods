// ==WindhawkMod==
// @id              absolute-pip
// @name            Absolute PiP
// @description     Automatically pin browser Picture-in-Picture video windows across all Windows 11 virtual desktops (Chromium browsers, Firefox, and Mullvad)
// @version         1.1.0
// @author          domainmaster909-coder
// @github          https://github.com/domainmaster909-coder
// @include         windhawk.exe
// @compilerOptions -lole32 -luuid -ldwmapi -lshell32
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Absolute PiP

Automatically pins browser **Picture-in-Picture** video windows on **all virtual
desktops**. When a video is popped out with the browser's native
Picture-in-Picture feature, the floating window immediately becomes visible on
every virtual desktop and keeps playing while you switch desktops with
`Win+Ctrl+Left/Right`, `Win+Ctrl+D`, Task View, or any other method.

## How it works

* The mod runs as a **Windhawk tool mod** in a dedicated `windhawk.exe` process
  (the official *Mods as tools* pattern). It does not inject into your browser,
  into explorer.exe, or into any other program, and it does not modify any
  browser files or use browser extensions.
* Window detection is **event-driven** via WinEvent hooks
  (`EVENT_OBJECT_CREATE`, `EVENT_OBJECT_SHOW`, `EVENT_OBJECT_NAMECHANGE`,
  `EVENT_OBJECT_UNCLOAKED`, `EVENT_OBJECT_DESTROY`). There is no continuous
  polling: the retry timer runs only while a pin attempt is pending.
* Pinning reuses the exact virtual desktop pinning implementation used by the
  [Virtual Desktop Helper](https://windhawk.net/mods/virtual-desktop-helper)
  mod: the shell service `IVirtualDesktopPinnedApps` is reached through
  `IServiceProvider` (`CLSID_ImmersiveShell`), the application view of the
  window is resolved with `IApplicationViewCollection::GetViewForHwnd`,
  `IsViewPinned` is checked first, and only windows that `IsViewPinned`
  confirms are not yet pinned are pinned with `PinView`. The COM objects are
  cached and transparently re-created if explorer.exe restarts.
* When the mod is disabled or unloaded, it unpins the windows it pinned
  itself. Windows that were already pinned are left as they are.
* The worker thread owns a message queue, the WinEvent hooks, the retry timer,
  and the COM interfaces. Startup is **verified**: the worker reports its
  initialization result (COM initialization, window class registration,
  message window creation, and WinEvent hook installation) through a
  startup-ready event, so a broken startup fails the mod instead of reporting
  success. Shutdown is signaled through a dedicated manual-reset event that
  is created **before** the worker thread starts; the worker removes its
  hooks, stops its timer, releases its COM interfaces on the thread that
  initialized them, and exits before the mod cleanup completes. Event and
  thread handles are only closed after the thread has verifiably exited; if
  the worker cannot exit within the shutdown timeout, the dedicated tool-mod
  process is terminated instead of unloading mod code that may still be
  running.

## Window detection (why it does not touch ordinary windows)

Chromium builds the Picture-in-Picture window with a very specific native
signature (verified against the Chromium sources `video_overlay_window_views.cc`
and `widget_hwnd_utils.cc`):

* Window class: `Chrome_WidgetWin_1`
* Styles: `WS_CAPTION | WS_THICKFRAME | WS_SYSMENU` (custom resizable frame)
  and **no** `WS_MAXIMIZEBOX` (the PiP window cannot be maximized)
* Extended style: `WS_EX_TOPMOST` (PiP windows are always-on-top by default)
  and no `WS_EX_APPWINDOW` (no taskbar button)
* Size between 284x160 and 80% of the work area
* Native window title: "Picture in Picture" (localized by the browser)

The mod requires the class, the process, and the style signature, and then
scores the remaining signals (topmost, size, no owner window, no taskbar
button, title). The window title and the
owner window are only **weighted** signals - neither is required, so localized
browsers and PiP windows with unusual ownership still reach the pin threshold
through the style-based detection. Ordinary browser windows, popups, DevTools,
menus, and tooltips never reach the pin threshold.

Windows that pass detection are pinned with a short retry cycle (up to 3
seconds) which absorbs PiP initialization delays and re-validates the window
and its process before every attempt, so stale or reused HWND values are never
pinned blindly. Pre-existing PiP windows are detected
with an `EnumWindows` scan when the mod loads and whenever the browser process
filter changes.

## Browser support

* Chromium: Brave, Helium, Thorium, Chrome and Edge are always watched.
* Firefox and Mullvad Browser are always watched. Their window is detected by
  class, always-on-top state and the English "Picture-in-Picture" title.
* Add any other browser executable in the settings.

## Settings

* **Extra browser process names** - additional browser executables to watch.
  Changing the list rescans all open windows under the new filters.

## Compatibility

* Windows 11 (21H2 through 24H2/25H2). The pinning interfaces
  (`IVirtualDesktopPinnedApps`, `IApplicationViewCollection`) use the Windows 11
  identifiers (checked against Virtual Desktop Helper and MScholtes' VirtualDesktop11).
* Works with both the 32-bit and 64-bit Windhawk tool-mod host process.

## Known limitations

* Within one mod session, a window that was pinned by the mod is not pinned
  again if you unpin it manually; the mod respects that choice. It pins the
  window again on the next scan after a mod reload or Windows relogin.
* If the always-on-top flag of the PiP window is removed within the first
  moments after the window is created (before the mod evaluates it) and the
  browser language is not English, the window may not be detected until its
  title or visibility changes again.
* Firefox-based detection needs an English browser UI.
* Chromium's Document Picture-in-Picture (the `documentPictureInPicture` web
  API popup) uses a frameless `TYPE_POPUP` window and is not pinned.
* Chromium's `visible_on_all_workspaces` flag (which the browser already sets
  for PiP windows) is a documented no-op on Windows; this mod provides the
  missing shell integration. If a future Chromium version pins PiP windows
  natively, the mod detects that via `IsViewPinned` and stays passive.
* Avoid running it together with another mod that pins windows, such as
  Secondary Monitor Pin. When that mod unpins a PiP window, this mod does not
  pin it again.

## Troubleshooting

Turn on logging for the mod in Windhawk (Advanced > Show mod logs). Detected
windows and every pin attempt are logged.

## Credits

* Pinning implementation and tool-mod pattern based on the
  [Virtual Desktop Helper](https://github.com/ramensoftware/windhawk-mods/blob/main/mods/virtual-desktop-helper.wh.cpp)
  mod (u2x1, based on VD.ahk by FuPeiJiang). Windows 11 interface identifiers
  cross-verified against MScholtes' VirtualDesktop11.cs.
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- ProcessNames: [""]
  $name: Extra browser process names
  $description: >-
    Executable names of additional browsers whose Picture-in-Picture windows
    should be pinned, one entry per line. Matching is case-insensitive. A full
    image path (C:\Path\To\browser.exe) can also be used to restrict pinning
    to a specific installation. Examples: vivaldi.exe, opera.exe,
    librewolf.exe. Brave, Helium, Thorium, Chrome, Edge, Firefox and Mullvad
    are always on.
*/
// ==/WindhawkModSettings==

#include <windows.h>
#include <dwmapi.h>
#include <objbase.h>
#include <shellapi.h>
#include <shobjidl.h>
#include <windhawk_utils.h>

#include <atomic>
#include <cwctype>
#include <string>
#include <unordered_map>
#include <unordered_set>
#include <utility>
#include <vector>

#ifndef DWMWA_CLOAKED
#define DWMWA_CLOAKED 14
#endif

// EVENT_OBJECT_UNCLOAKED is 0x8018 (Windows 8+). Note that 0x8024 is
// EVENT_OBJECT_DRAGENTER - using that value here would silently break
// uncloak detection, so the correct value is defined explicitly.
#ifndef EVENT_OBJECT_UNCLOAKED
#define EVENT_OBJECT_UNCLOAKED 0x8018
#endif

#ifndef MIDL_INTERFACE
#define MIDL_INTERFACE(x) struct __declspec(uuid(x))
#endif

#define SAFE_RELEASE(p)   \
  do {                    \
    if (p) {              \
      (p)->Release();     \
      (p) = nullptr;      \
    }                     \
  } while (0)

//=============================================================================
// COM CLSIDs and IIDs for the (undocumented) virtual desktop pinning API.
//
// Verified against two independent, working implementations:
//   * The Virtual Desktop Helper Windhawk mod
//     (ramensoftware/windhawk-mods, mods/virtual-desktop-helper.wh.cpp),
//     which uses the same identifiers for every supported Windows build
//     (Win10 < 20348 through Win11 26100+).
//   * MScholtes' VirtualDesktop11.cs
//     (https://github.com/MScholtes/VirtualDesktop/blob/master/VirtualDesktop11.cs).
// The IIDs below are the Windows 11 set. Windows 10 is not supported.
//=============================================================================

// CLSID_ImmersiveShell: {C2F03A33-21F5-47FA-B4BB-156362A2F239}
// The main shell service provider used to reach the virtual desktop services.
static const CLSID CLSID_ImmersiveShell = {
    0xC2F03A33, 0x21F5, 0x47FA, {0xB4, 0xBB, 0x15, 0x63, 0x62, 0xA2, 0xF2, 0x39}};

// CLSID_VirtualDesktopPinnedApps: {B5A399E7-1C87-46B8-88E9-FC5747B171BD}
// Service for pinning windows/apps to all virtual desktops.
static const CLSID CLSID_VirtualDesktopPinnedApps = {
    0xB5A399E7, 0x1C87, 0x46B8, {0x88, 0xE9, 0xFC, 0x57, 0x47, 0xB1, 0x71, 0xBD}};

// IID_IApplicationViewCollection: {1841C6D7-4F9D-42C0-AF41-8747538F10E5}
// Service and interface identifier for resolving HWNDs to application views.
// The service GUID equals the interface GUID (queried via QueryService), as in
// Virtual Desktop Helper and VirtualDesktop11.cs.
static const IID IID_IApplicationViewCollection = {
    0x1841C6D7, 0x4F9D, 0x42C0, {0xAF, 0x41, 0x87, 0x47, 0x53, 0x8F, 0x10, 0xE5}};

// IID_IVirtualDesktopPinnedApps: {4CE81583-1E4C-4632-A621-07A53543148F}
static const IID IID_IVirtualDesktopPinnedApps = {
    0x4CE81583, 0x1E4C, 0x4632, {0xA6, 0x21, 0x07, 0xA5, 0x35, 0x43, 0x14, 0x8F}};

//=============================================================================
// COM interface definitions.
//
// Vtable layouts verified against Virtual Desktop Helper and VirtualDesktop11.cs
// (method order matters: IsAppIdPinned/PinAppID/UnpinAppID come first, then
// IsViewPinned/PinView/UnpinView). IApplicationView is opaque: the view is
// obtained from IApplicationViewCollection::GetViewForHwnd (overall vtable
// slot 6 - the 4th method, after slots 0-2 of QueryInterface/AddRef/Release -
// declaring a vtable prefix is valid for calling early methods) and only
// passed to IsViewPinned (slot 6) / PinView (slot 7) of
// IVirtualDesktopPinnedApps; no methods are invoked on the view itself.
//=============================================================================

struct IApplicationView : public IUnknown {};

MIDL_INTERFACE("1841C6D7-4F9D-42C0-AF41-8747538F10E5")
IApplicationViewCollection : public IUnknown {
  virtual HRESULT STDMETHODCALLTYPE GetViews(IObjectArray**) = 0;
  virtual HRESULT STDMETHODCALLTYPE GetViewsByZOrder(IObjectArray**) = 0;
  virtual HRESULT STDMETHODCALLTYPE GetViewsByAppUserModelId(LPCWSTR, IObjectArray**) = 0;
  virtual HRESULT STDMETHODCALLTYPE GetViewForHwnd(HWND, IApplicationView**) = 0;
};

MIDL_INTERFACE("4CE81583-1E4C-4632-A621-07A53543148F")
IVirtualDesktopPinnedApps : public IUnknown {
  virtual HRESULT STDMETHODCALLTYPE IsAppIdPinned(LPCWSTR, BOOL*) = 0;
  virtual HRESULT STDMETHODCALLTYPE PinAppID(LPCWSTR) = 0;
  virtual HRESULT STDMETHODCALLTYPE UnpinAppID(LPCWSTR) = 0;
  virtual HRESULT STDMETHODCALLTYPE IsViewPinned(IApplicationView*, BOOL*) = 0;
  virtual HRESULT STDMETHODCALLTYPE PinView(IApplicationView*) = 0;
  virtual HRESULT STDMETHODCALLTYPE UnpinView(IApplicationView*) = 0;
};

//=============================================================================
// Constants
//=============================================================================

// Detection score threshold for windows that pass the hard checks in
// EvaluateWindow.
static constexpr int kPipScoreThreshold = 4;

// Window signals.
static constexpr int kScoreTopmost = 3;        // WS_EX_TOPMOST (PiP default)
static constexpr int kScoreSizeInRange = 1;    // within PiP size envelope
static constexpr int kScoreTitleMatch = 4;     // "picture in picture" title
static constexpr int kScoreNoOwner = 1;        // no owner window (weighted, not required)
static constexpr int kScoreNoAppWindow = 1;    // no WS_EX_APPWINDOW (no taskbar button)

// Chromium PiP size envelope (video_overlay_window_views.cc):
// kMinWindowSize = 284x160, max = 80% of the monitor work area
// (UpdateMaxSize). The minimum here is slightly below Chromium's true minimum
// to absorb DPI rounding; the maximum has a small margin for the invisible
// resize borders included in GetWindowRect.
static constexpr int kMinPipWidth = 280;
static constexpr int kMinPipHeight = 150;
static constexpr int kMaxWorkAreaPercent = 85;

// Retry policy: a pin is retried until it succeeds or the attempt budget is
// exhausted. 12 attempts x 250 ms covers Chromium PiP initialization delays.
static constexpr int kMaxPinAttempts = 12;
static constexpr UINT kPinRetryTimerMs = 250;

static constexpr UINT_PTR kPinTimerId = 1;
static constexpr UINT_PTR kShellTimerId = 2;
static constexpr UINT kShellSettleMs = 5000;
static constexpr UINT kWMAppSettingsChanged = WM_APP + 1;
static constexpr wchar_t kWorkerWindowClassName[] = L"AbsolutePipWorkerWindow";

// Startup verification: how long WhTool_ModInit waits for the worker to
// report its initialization result (COM initialization, window class
// registration, message window creation, WinEvent hook installation), and
// how long shutdown waits for the worker to finish its cleanup before the
// dedicated tool-mod process is terminated.
static constexpr DWORD kWorkerStartupTimeoutMs = 15000;
static constexpr DWORD kWorkerShutdownTimeoutMs = 10000;

// Browsers that are always watched, in addition to the configured ones.
static constexpr PCWSTR kDefaultProcessNames[] = {
    L"brave.exe",  L"helium.exe", L"thorium.exe", L"chrome.exe",
    L"msedge.exe", L"firefox.exe", L"mullvadbrowser.exe"};

//=============================================================================
// Settings (read on the worker thread, and once on the init thread before the
// worker starts; there is no concurrent access)
//=============================================================================

static std::vector<std::wstring> g_processNames;  // lowercase entries

//=============================================================================
// COM state (worker thread only)
//=============================================================================

static IServiceProvider* g_pServiceProvider = nullptr;
static IApplicationViewCollection* g_pViewCollection = nullptr;
static IVirtualDesktopPinnedApps* g_pPinnedApps = nullptr;
static bool g_comInitialized = false;

//=============================================================================
// Worker thread state (worker thread only, no locking required)
//=============================================================================

static HWINEVENTHOOK g_hCreateShowHook = nullptr;   // CREATE/DESTROY/SHOW
static HWINEVENTHOOK g_hNameChangeHook = nullptr;   // NAMECHANGE
static HWINEVENTHOOK g_hUncloakHook = nullptr;      // UNCLOAKED
static bool g_pinTimerRunning = false;

// HWND -> pin attempts used so far. Entries are added by WinEvent callbacks,
// removed on success, on window destruction, or when the attempt budget is
// exhausted.
static std::unordered_map<HWND, int> g_pendingPins;

// Windows that were successfully pinned (by this mod or detected as already
// pinned). Prevents duplicate pin attempts when events fire again for a
// pinned window, and makes the mod respect a manual unpin within a session.
static std::unordered_set<HWND> g_pinnedViews;

// Windows this mod pinned itself. They are unpinned when the mod unloads.
// Kept across Explorer restarts.
static std::unordered_set<HWND> g_pinnedByMod;

// Windows whose pin attempt budget was exhausted (e.g. the shell service was
// temporarily unavailable). Cleared on window destruction and on rescans so
// windows get fresh chances after settings or service changes.
static std::unordered_set<HWND> g_abandoned;

// Per-process image path cache (PID -> lowercase image path + creation time).
// The creation time makes PID reuse detectable: if the process was restarted,
// the cache entry is discarded and re-queried.
struct ProcessInfoCacheEntry {
  std::wstring imagePath;
  ULONGLONG creationTime;
};
static std::unordered_map<DWORD, ProcessInfoCacheEntry> g_processInfoCache;

//=============================================================================
// Thread / lifecycle state (shared with Windhawk callback threads)
//=============================================================================

static HANDLE g_hWorkerThread = nullptr;
static std::atomic<HWND> g_hMsgWnd = nullptr;
static std::atomic_bool g_workerThreadRunning = false;
// Manual-reset event created BEFORE the worker thread starts. Shutdown
// requests are therefore deliverable at any moment, independently of the
// worker's message queue state (no PostMessage(WM_QUIT) race).
static HANDLE g_workerShutdownEvent = nullptr;

// Startup verification: the worker reports its initialization result through
// a manual-reset event that is created before the thread starts, so the init
// thread reliably detects failures in COM initialization, window class
// registration, message window creation, and WinEvent hook installation.
enum WorkerStartupStatus {
  kWorkerStartupPending = 0,
  kWorkerStartupSuccess,
  kWorkerStartupComInitFailed,
  kWorkerStartupWindowClassFailed,
  kWorkerStartupWindowCreationFailed,
  kWorkerStartupHookInstallFailed,
};

static HANDLE g_workerReadyEvent = nullptr;
static std::atomic<int> g_workerStartupStatus{kWorkerStartupPending};

static void SignalWorkerStartupResult() {
  // g_workerReadyEvent is manual-reset and created before this thread starts,
  // so the init thread is guaranteed to observe this signal.
  if (g_workerReadyEvent) {
    SetEvent(g_workerReadyEvent);
  }
}

//=============================================================================
// String helpers
//=============================================================================

static void ToLowerInPlace(std::wstring& s) {
  for (wchar_t& c : s) {
    c = static_cast<wchar_t>(std::towlower(static_cast<wint_t>(c)));
  }
}

static std::wstring ToLower(std::wstring s) {
  ToLowerInPlace(s);
  return s;
}

static std::wstring TrimString(std::wstring s) {
  size_t first = 0;
  while (first < s.size() && std::iswspace(static_cast<wint_t>(s[first]))) {
    ++first;
  }
  size_t last = s.size();
  while (last > first && std::iswspace(static_cast<wint_t>(s[last - 1]))) {
    --last;
  }
  return s.substr(first, last - first);
}

//=============================================================================
// Settings
//=============================================================================

static void LoadSettings() {
  g_processNames.clear();
  for (int i = 0;; i++) {
    std::wstring entry =
        WindhawkUtils::StringSetting::make(L"ProcessNames[%d]", i).get();

    entry = TrimString(std::move(entry));
    if (entry.empty()) {
      break;  // An empty string terminates the list.
    }

    ToLowerInPlace(entry);

    bool duplicate = false;
    for (const std::wstring& existing : g_processNames) {
      if (existing == entry) {
        duplicate = true;
        break;
      }
    }
    if (!duplicate) {
      g_processNames.push_back(std::move(entry));
    }
  }

  for (PCWSTR defaultName : kDefaultProcessNames) {
    g_processNames.emplace_back(defaultName);
  }

  Wh_Log(L"LoadSettings: processNames=%u",
         static_cast<unsigned>(g_processNames.size()));
}

//=============================================================================
// Virtual desktop pinning API (pattern from Virtual Desktop Helper)
//=============================================================================

// The COM proxies point at the old explorer.exe after it restarts.
static bool IsServerGone(HRESULT hr) {
  return hr == RPC_E_DISCONNECTED || hr == HRESULT_FROM_WIN32(RPC_S_SERVER_UNAVAILABLE) ||
         hr == HRESULT_FROM_WIN32(RPC_S_CALL_FAILED);
}

static void CleanupVirtualDesktopAPI() {
  // Check if Explorer is still running - if not, skip Release calls to avoid
  // hangs (pattern from Virtual Desktop Helper).
  HWND hShell = GetShellWindow();
  if (!hShell || !IsWindow(hShell)) {
    Wh_Log(L"Explorer not available, skipping COM cleanup to avoid hang");
    g_pPinnedApps = nullptr;
    g_pViewCollection = nullptr;
    g_pServiceProvider = nullptr;
    g_comInitialized = false;
    return;
  }

  SAFE_RELEASE(g_pPinnedApps);
  SAFE_RELEASE(g_pViewCollection);
  SAFE_RELEASE(g_pServiceProvider);
  g_comInitialized = false;
}

static bool InitializeVirtualDesktopAPI() {
  if (g_comInitialized) {
    return true;
  }

  HRESULT hr = CoCreateInstance(CLSID_ImmersiveShell, nullptr, CLSCTX_LOCAL_SERVER,
                                IID_IServiceProvider, (void**)&g_pServiceProvider);
  if (FAILED(hr) || !g_pServiceProvider) {
    Wh_Log(L"Failed to create ImmersiveShell: 0x%08X", hr);
    return false;
  }

  hr = g_pServiceProvider->QueryService(IID_IApplicationViewCollection,
                                       IID_IApplicationViewCollection,
                                       (void**)&g_pViewCollection);
  if (FAILED(hr) || !g_pViewCollection) {
    Wh_Log(L"Failed to get ApplicationViewCollection: 0x%08X", hr);
    SAFE_RELEASE(g_pServiceProvider);
    return false;
  }

  hr = g_pServiceProvider->QueryService(CLSID_VirtualDesktopPinnedApps,
                                       IID_IVirtualDesktopPinnedApps,
                                       (void**)&g_pPinnedApps);
  if (FAILED(hr) || !g_pPinnedApps) {
    Wh_Log(L"Failed to get VirtualDesktopPinnedApps: 0x%08X", hr);
    SAFE_RELEASE(g_pViewCollection);
    SAFE_RELEASE(g_pServiceProvider);
    return false;
  }

  g_comInitialized = true;
  Wh_Log(L"Virtual desktop pinning API initialized");
  return true;
}

static bool ReinitializeVirtualDesktopAPI() {
  CleanupVirtualDesktopAPI();
  return InitializeVirtualDesktopAPI();
}

// Resolves the window to its shell application view and pins it on all
// virtual desktops if it is not pinned yet. Returns kPinned when the window
// is (or already was) pinned, and kRetry when the attempt failed and can be
// retried later (initialization delay, explorer restart, transient error).
//
// PinView is only called when IsViewPinned succeeds and reports that the
// window is not pinned yet - a failed IsViewPinned never proceeds to PinView.
enum class PinResult {
  kPinned,
  kRetry,
};

static PinResult PinWindow(HWND hwnd, bool* outAlreadyPinned, HRESULT* outHr) {
  *outAlreadyPinned = false;
  *outHr = E_FAIL;

  if (!InitializeVirtualDesktopAPI() || !g_pViewCollection || !g_pPinnedApps) {
    return PinResult::kRetry;
  }

  IApplicationView* view = nullptr;
  HRESULT hr = g_pViewCollection->GetViewForHwnd(hwnd, &view);
  if (FAILED(hr) || !view) {
    *outHr = hr;
    Wh_Log(L"GetViewForHwnd failed (hwnd=%p): 0x%08X", (void*)hwnd, hr);
    if (IsServerGone(hr)) {
      ReinitializeVirtualDesktopAPI();
    }
    return PinResult::kRetry;
  }

  BOOL isPinned = FALSE;
  hr = g_pPinnedApps->IsViewPinned(view, &isPinned);
  if (SUCCEEDED(hr)) {
    if (isPinned) {
      *outAlreadyPinned = true;
      view->Release();
      *outHr = hr;
      return PinResult::kPinned;
    }
    // IsViewPinned succeeded and reported "not pinned" - safe to pin.
    hr = g_pPinnedApps->PinView(view);
  }
  view->Release();

  *outHr = hr;
  if (SUCCEEDED(hr)) {
    return PinResult::kPinned;
  }

  Wh_Log(L"IsViewPinned/PinView failed (hwnd=%p): 0x%08X", (void*)hwnd, hr);
  if (IsServerGone(hr)) {
    ReinitializeVirtualDesktopAPI();
  }
  return PinResult::kRetry;
}

// Unpins the windows this mod pinned, so that disabling the mod undoes its
// effect. Windows that were already pinned are not in the set.
static void UnpinWindowsPinnedByMod() {
  if (!g_pinnedByMod.empty() && GetShellWindow() &&
      InitializeVirtualDesktopAPI()) {
    for (HWND hwnd : g_pinnedByMod) {
      if (!g_comInitialized) {
        break;  // Reconnecting failed; the objects are gone.
      }
      if (!IsWindow(hwnd)) {
        continue;
      }

      IApplicationView* view = nullptr;
      HRESULT hr = g_pViewCollection->GetViewForHwnd(hwnd, &view);
      if (IsServerGone(hr) && ReinitializeVirtualDesktopAPI()) {
        hr = g_pViewCollection->GetViewForHwnd(hwnd, &view);
      }
      if (SUCCEEDED(hr) && view) {
        hr = g_pPinnedApps->UnpinView(view);
        view->Release();
      }
      Wh_Log(L"Unpin (hwnd=%p): 0x%08X", (void*)hwnd, hr);
    }
  }
  g_pinnedByMod.clear();
}

//=============================================================================
// PiP window detection
//=============================================================================

struct PipEvaluation {
  bool isPip = false;
  int score = 0;
  bool topmost = false;
  bool sizeOk = false;
  bool titleOk = false;
  bool noOwner = false;
  bool noAppWindow = false;
  DWORD pid = 0;
  std::wstring processImagePath;  // lowercase
  std::wstring title;
  RECT rect = {};
};

// Chromium PiP native window titles: "Picture in Picture" (Chromium, from
// IDS_PICTURE_IN_PICTURE_TITLE_TEXT, localized per browser language) and the
// hyphenated spelling used by some forks/extensions. The title is only one
// weighted signal and is never required.
static constexpr PCWSTR kPipTitlePatterns[] = {
    L"picture in picture",
    L"picture-in-picture",
};

static bool TitleIndicatesPip(const std::wstring& title) {
  std::wstring titleLower = ToLower(title);
  for (PCWSTR pattern : kPipTitlePatterns) {
    if (titleLower.find(pattern) != std::wstring::npos) {
      return true;
    }
  }
  return false;
}

static bool GetProcessCreationTimeValue(HANDLE process, ULONGLONG* outTime) {
  FILETIME createFileTime{};
  FILETIME exitFileTime{};
  FILETIME kernelFileTime{};
  FILETIME userFileTime{};
  if (!GetProcessTimes(process, &createFileTime, &exitFileTime, &kernelFileTime,
                       &userFileTime)) {
    return false;
  }
  *outTime = (static_cast<ULONGLONG>(createFileTime.dwHighDateTime) << 32) |
             createFileTime.dwLowDateTime;
  return true;
}

// Resolves the window's process image path (lowercase, cached per PID with
// creation-time validation so a reused PID cannot produce a stale match).
static bool GetWindowProcessImagePath(HWND hwnd, DWORD* outPid,
                                      std::wstring* outImagePathLower) {
  DWORD pid = 0;
  GetWindowThreadProcessId(hwnd, &pid);
  if (!pid) {
    return false;
  }
  *outPid = pid;

  auto it = g_processInfoCache.find(pid);
  if (it != g_processInfoCache.end()) {
    HANDLE process = OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION, FALSE, pid);
    if (process) {
      ULONGLONG creationTime = 0;
      bool sameProcess = GetProcessCreationTimeValue(process, &creationTime) &&
                         creationTime == it->second.creationTime;
      CloseHandle(process);
      if (sameProcess) {
        *outImagePathLower = it->second.imagePath;
        return true;
      }
    }
    // The process is gone or the PID was reused - drop the stale entry.
    g_processInfoCache.erase(it);
  }

  HANDLE process = OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION, FALSE, pid);
  if (!process) {
    // Missing or inaccessible process (e.g. elevated browser while the tool
    // process is not). The window is not a candidate.
    Wh_Log(L"OpenProcess failed for PID %lu (hwnd=%p): %lu", pid,
           (void*)hwnd, GetLastError());
    return false;
  }

  WCHAR imagePath[1024];
  DWORD imagePathLength = ARRAYSIZE(imagePath);
  bool haveImage =
      QueryFullProcessImageNameW(process, 0, imagePath, &imagePathLength) &&
      imagePathLength > 0;
  ULONGLONG creationTime = 0;
  bool haveCreationTime = GetProcessCreationTimeValue(process, &creationTime);
  CloseHandle(process);

  if (!haveImage || !haveCreationTime) {
    return false;
  }

  ProcessInfoCacheEntry entry;
  entry.imagePath = ToLower(std::wstring(imagePath, imagePathLength));
  entry.creationTime = creationTime;
  if (g_processInfoCache.size() >= 512) {
    g_processInfoCache.clear();  // bounded cache; rebuilt on demand
  }
  g_processInfoCache[pid] = std::move(entry);
  *outImagePathLower = g_processInfoCache[pid].imagePath;
  return true;
}

static bool IsConfiguredBrowserProcess(const std::wstring& imagePathLower) {
  if (g_processNames.empty()) {
    return false;
  }

  for (const std::wstring& configuredName : g_processNames) {
    if (configuredName.find(L'\\') != std::wstring::npos) {
      // Full image path configured: compare with the complete image path.
      if (imagePathLower == configuredName) {
        return true;
      }
    } else {
      // Executable name configured: compare with the file name part.
      size_t lastSeparator = imagePathLower.find_last_of(L"\\/");
      std::wstring fileName = lastSeparator == std::wstring::npos
                                  ? imagePathLower
                                  : imagePathLower.substr(lastSeparator + 1);
      if (fileName == configuredName) {
        return true;
      }
    }
  }
  return false;
}

// Full detection pipeline. Cheap and selective checks run first (the window
// class alone filters out almost all system window events).
//
// Hard gates (verified against the Chromium sources - see the mod readme):
//   * top-level, visible, not iconic, not maximized
//   * class Chrome_WidgetWin_1
//   * WS_CAPTION | WS_THICKFRAME present (PiP has a custom resizable frame;
//     menus, tooltips, and frameless popups fail this gate)
//   * not cloaked
//   * no WS_MAXIMIZEBOX (Firefox instead: topmost and PiP title)
//   * process image matches the configured browser list
// The remaining signals are weighted; owner window state and the taskbar
// button are weighted instead of required, so unusual ownership does not
// prevent pinning while ordinary windows still stay far below the threshold.
static PipEvaluation EvaluateWindow(HWND hwnd) {
  PipEvaluation evaluation;

  if (!hwnd || !IsWindow(hwnd)) {
    return evaluation;
  }

  // Fast path: the window class filters nearly every unrelated event.
  WCHAR className[64] = {};
  if (!GetClassNameW(hwnd, className, ARRAYSIZE(className))) {
    return evaluation;
  }
  const bool mozilla = wcscmp(className, L"MozillaDialogClass") == 0;
  if (!mozilla && wcscmp(className, L"Chrome_WidgetWin_1") != 0) {
    return evaluation;
  }

  if (!IsWindowVisible(hwnd) || IsIconic(hwnd) || IsZoomed(hwnd)) {
    return evaluation;
  }

  // Top-level windows only.
  if (GetAncestor(hwnd, GA_ROOT) != hwnd) {
    return evaluation;
  }

  const LONG_PTR style = GetWindowLongPtrW(hwnd, GWL_STYLE);
  const LONG_PTR exStyle = GetWindowLongPtrW(hwnd, GWL_EXSTYLE);

  // Chromium PiP frame: WS_CAPTION | WS_THICKFRAME (custom resizable frame).
  // This excludes menus, tooltips, frameless popups, and Chromium's
  // TYPE_POPUP/TYPE_BUBBLE windows before any process lookup happens.
  if (!mozilla && (!(style & WS_CAPTION) || !(style & WS_THICKFRAME))) {
    return evaluation;
  }

  // Cloaked windows live on other virtual desktops or are hosted/shell-
  // cloaked; pinning decisions are made for windows that are actually shown.
  // The EVENT_OBJECT_UNCLOAKED hook re-evaluates them when they are shown.
  BOOL cloaked = FALSE;
  if (SUCCEEDED(DwmGetWindowAttribute(hwnd, DWMWA_CLOAKED, &cloaked, sizeof(cloaked))) &&
      cloaked) {
    return evaluation;
  }

  // Cheap checks before opening the process. PiP can't be maximized; without
  // this gate, a normal browser window whose tab title says "picture in
  // picture" would reach the pin threshold.
  if (!mozilla && (style & WS_MAXIMIZEBOX)) {
    return evaluation;
  }

  WCHAR title[256] = {};
  GetWindowTextW(hwnd, title, ARRAYSIZE(title));
  if (mozilla &&
      (!(exStyle & WS_EX_TOPMOST) || !TitleIndicatesPip(title))) {
    return evaluation;
  }

  // Process filter.
  DWORD pid = 0;
  std::wstring imagePathLower;
  if (!GetWindowProcessImagePath(hwnd, &pid, &imagePathLower) ||
      !IsConfiguredBrowserProcess(imagePathLower)) {
    return evaluation;
  }

  evaluation.pid = pid;
  evaluation.processImagePath = std::move(imagePathLower);

  // Score the remaining PiP signals.
  evaluation.topmost = (exStyle & WS_EX_TOPMOST) != 0;
  if (evaluation.topmost) {
    evaluation.score += kScoreTopmost;
  }

  evaluation.noOwner = GetWindow(hwnd, GW_OWNER) == nullptr;
  if (evaluation.noOwner) {
    evaluation.score += kScoreNoOwner;
  }

  evaluation.noAppWindow = (exStyle & WS_EX_APPWINDOW) == 0;
  if (evaluation.noAppWindow) {
    evaluation.score += kScoreNoAppWindow;
  }

  RECT rect = {};
  if (GetWindowRect(hwnd, &rect)) {
    evaluation.rect = rect;
    const int width = rect.right - rect.left;
    const int height = rect.bottom - rect.top;
    if (width >= kMinPipWidth && height >= kMinPipHeight) {
      MONITORINFO monitorInfo = {};
      monitorInfo.cbSize = sizeof(monitorInfo);
      HMONITOR monitor = MonitorFromWindow(hwnd, MONITOR_DEFAULTTONEAREST);
      if (monitor && GetMonitorInfoW(monitor, &monitorInfo)) {
        const int workWidth = monitorInfo.rcWork.right - monitorInfo.rcWork.left;
        const int workHeight = monitorInfo.rcWork.bottom - monitorInfo.rcWork.top;
        // Chromium caps the PiP window at 80% of the work area (plus a small
        // margin for the invisible resize borders included in GetWindowRect).
        const int maxWidth = workWidth * kMaxWorkAreaPercent / 100;
        const int maxHeight = workHeight * kMaxWorkAreaPercent / 100;
        if (maxWidth > 0 && maxHeight > 0 && width <= maxWidth && height <= maxHeight) {
          evaluation.sizeOk = true;
          evaluation.score += kScoreSizeInRange;
        }
      }
    }
  }

  evaluation.title = title;
  evaluation.titleOk = TitleIndicatesPip(evaluation.title);
  if (evaluation.titleOk) {
    evaluation.score += kScoreTitleMatch;
  }

  // Firefox windows already passed the topmost and title checks above.
  evaluation.isPip = mozilla || evaluation.score >= kPipScoreThreshold;
  return evaluation;
}

//=============================================================================
// Pending pin queue and timer
//=============================================================================

static void StopPinTimer() {
  HWND msgWnd = g_hMsgWnd.load();
  if (msgWnd && g_pinTimerRunning) {
    KillTimer(msgWnd, kPinTimerId);
  }
  g_pinTimerRunning = false;
}

static void EnsurePinTimer() {
  HWND msgWnd = g_hMsgWnd.load();
  if (!msgWnd || g_pinTimerRunning) {
    return;
  }
  if (SetTimer(msgWnd, kPinTimerId, kPinRetryTimerMs, nullptr)) {
    g_pinTimerRunning = true;
  }
}

static void TryEnqueueCandidate(HWND hwnd) {
  // Already handled windows are never re-queued: pinned windows stay pinned
  // (a manual unpin is respected within the session), and abandoned windows
  // only get new chances after a rescan or destruction.
  if (g_pinnedViews.count(hwnd) || g_abandoned.count(hwnd)) {
    return;
  }

  if (g_pendingPins.find(hwnd) != g_pendingPins.end()) {
    return;
  }

  PipEvaluation evaluation = EvaluateWindow(hwnd);
  if (!evaluation.isPip) {
    return;
  }

  g_pendingPins[hwnd] = 0;
  Wh_Log(L"PiP window detected (hwnd=%p, pid=%lu, title=\"%s\", score=%d) - queued for pinning",
         (void*)hwnd, evaluation.pid, evaluation.title.c_str(), evaluation.score);
  EnsurePinTimer();
}

// Runs on the worker thread (WM_TIMER). The MTA COM apartment keeps outgoing
// calls from pumping messages, so WinEvent callbacks and timer ticks are
// strictly serialized; the snapshot additionally keeps iteration safe.
static void ProcessPendingPins() {
  if (g_pendingPins.empty()) {
    // Nothing left to retry (e.g. the queue was emptied by a stale-entry
    // cleanup); stop the timer so nothing runs while idle.
    StopPinTimer();
    return;
  }

  std::vector<HWND> batch;
  batch.reserve(g_pendingPins.size());
  for (const auto& entry : g_pendingPins) {
    batch.push_back(entry.first);
  }

  for (HWND hwnd : batch) {
    auto it = g_pendingPins.find(hwnd);
    if (it == g_pendingPins.end()) {
      continue;  // Removed by a concurrent event meanwhile.
    }

    // Re-validate before every attempt: handles initialization delays and
    // makes stale HWND tracking / HWND reuse harmless, because a reused HWND
    // must pass the full detection pipeline (class, styles, process) again.
    PipEvaluation evaluation = EvaluateWindow(hwnd);
    if (!evaluation.isPip) {
      Wh_Log(L"Dropped candidate (hwnd=%p): no longer matches the PiP signature",
             (void*)hwnd);
      g_pendingPins.erase(it);
      continue;
    }

    bool alreadyPinned = false;
    HRESULT hr = E_FAIL;
    PinResult result = PinWindow(hwnd, &alreadyPinned, &hr);
    if (result == PinResult::kPinned) {
      g_pinnedViews.insert(hwnd);
      if (alreadyPinned) {
        Wh_Log(L"PiP window is already pinned (hwnd=%p, pid=%lu)", (void*)hwnd,
               evaluation.pid);
      } else {
        g_pinnedByMod.insert(hwnd);
        Wh_Log(L"PiP window pinned on all desktops (hwnd=%p, pid=%lu, process=%s)",
               (void*)hwnd, evaluation.pid, evaluation.processImagePath.c_str());
      }
      g_pendingPins.erase(it);
      continue;
    }

    ++it->second;
    if (it->second >= kMaxPinAttempts) {
      Wh_Log(L"Giving up pinning (hwnd=%p, pid=%lu) after %d attempts (last hr=0x%08X)",
             (void*)hwnd, evaluation.pid, it->second, hr);
      g_abandoned.insert(hwnd);
      g_pendingPins.erase(it);
    } else {
      Wh_Log(L"Pin attempt %d/%d failed (hwnd=%p): 0x%08X - retrying",
             it->second, kMaxPinAttempts, (void*)hwnd, hr);
    }
  }

  if (g_pendingPins.empty()) {
    StopPinTimer();
  }
}

//=============================================================================
// WinEvent hook
//=============================================================================

static void CALLBACK WinEventProc(HWINEVENTHOOK hWinEventHook,
                                  DWORD event,
                                  HWND hwnd,
                                  LONG idObject,
                                  LONG idChild,
                                  DWORD dwEventThread,
                                  DWORD dwmsEventTime) {
  // OBJID_WINDOW (0) with child id 0 selects the top-level window itself;
  // the literal is used instead of CHILDID_SELF (oleacc.h), which is not part
  // of this mod's include chain.
  if (!hwnd || idObject != OBJID_WINDOW || idChild != 0) {
    return;
  }

  if (event == EVENT_OBJECT_CREATE) {
    WCHAR cls[32] = {};
    if (GetClassNameW(hwnd, cls, ARRAYSIZE(cls)) &&
        wcscmp(cls, L"Shell_TrayWnd") == 0) {
      // Explorer restarted. Wait for the shell to settle, then pin again.
      SetTimer(g_hMsgWnd.load(), kShellTimerId, kShellSettleMs, nullptr);
      return;
    }
  }

  switch (event) {
    case EVENT_OBJECT_CREATE:
    case EVENT_OBJECT_SHOW:
    case EVENT_OBJECT_NAMECHANGE:
    case EVENT_OBJECT_UNCLOAKED:
      // Creation, showing, title updates (late/localized titles), and
      // uncloaking when the user switches to the window's desktop.
      TryEnqueueCandidate(hwnd);
      break;

    case EVENT_OBJECT_DESTROY:
      // The HWND is being destroyed - only touch the tracking maps, never the
      // window itself. Prevents stale HWND tracking and HWND reuse issues.
      g_pendingPins.erase(hwnd);
      g_pinnedViews.erase(hwnd);
      g_abandoned.erase(hwnd);
      g_pinnedByMod.erase(hwnd);
      if (g_pendingPins.empty()) {
        StopPinTimer();
      }
      break;
  }
}

//=============================================================================
// Window rescan (initial scan, re-enable, browser filter changes)
//=============================================================================

struct RescanContext {
  int classMatches = 0;
};

static BOOL CALLBACK RescanEnumWindowsProc(HWND hwnd, LPARAM lParam) {
  DWORD pid = 0;
  GetWindowThreadProcessId(hwnd, &pid);
  if (!pid || pid == GetCurrentProcessId()) {
    return TRUE;
  }

  // Cheap pre-filter so only Chromium top-level windows reach the detector.
  WCHAR className[64] = {};
  if (!GetClassNameW(hwnd, className, ARRAYSIZE(className)) ||
      (wcscmp(className, L"Chrome_WidgetWin_1") != 0 &&
       wcscmp(className, L"MozillaDialogClass") != 0)) {
    return TRUE;
  }

  RescanContext* context = reinterpret_cast<RescanContext*>(lParam);
  ++context->classMatches;
  TryEnqueueCandidate(hwnd);
  return TRUE;
}

static void RescanExistingWindows(PCWSTR reason) {
  Wh_Log(L"Rescanning existing windows (%s)", reason);

  RescanContext context;
  EnumWindows(RescanEnumWindowsProc, reinterpret_cast<LPARAM>(&context));

  Wh_Log(L"Rescan complete: %d Chromium top-level window(s) examined",
         context.classMatches);
}

//=============================================================================
// Settings changes (worker thread)
//=============================================================================

// Runs on the worker thread (kWMAppSettingsChanged). A rescan happens only
// when the browser list changed.
static void HandleSettingsChanged() {
  const std::vector<std::wstring> previousProcessNames = g_processNames;

  LoadSettings();

  if (previousProcessNames != g_processNames) {
    // Give every open window a fresh chance under the new list. Already
    // pinned windows are skipped through g_pinnedViews.
    g_abandoned.clear();
    RescanExistingWindows(L"browser process filters changed");
  }
}

//=============================================================================
// Worker thread
//=============================================================================

static LRESULT CALLBACK WorkerWindowProc(HWND hwnd, UINT message, WPARAM wParam,
                                         LPARAM lParam) {
  switch (message) {
    case WM_TIMER:
      if (wParam == kPinTimerId) {
        ProcessPendingPins();
      } else if (wParam == kShellTimerId) {
        KillTimer(hwnd, kShellTimerId);
        CleanupVirtualDesktopAPI();
        g_pinnedViews.clear();
        g_abandoned.clear();
        RescanExistingWindows(L"Explorer restarted");
      }
      return 0;

    case kWMAppSettingsChanged:
      HandleSettingsChanged();
      return 0;
  }

  return DefWindowProc(hwnd, message, wParam, lParam);
}

static DWORD WINAPI WorkerThreadProc(LPVOID) {
  Wh_Log(L"Worker thread started (thread id=%lu)", GetCurrentThreadId());

  // COINIT_MULTITHREADED: outgoing COM calls do not pump messages on an MTA
  // thread, so WinEvent callbacks and WM_TIMER processing can never re-enter
  // each other while a COM call is in flight. All work is serialized through
  // this thread's message queue.
  HRESULT coInitHr = CoInitializeEx(nullptr, COINIT_MULTITHREADED);
  if (FAILED(coInitHr)) {
    Wh_Log(L"COM initialization failed: 0x%08X", coInitHr);
    g_workerStartupStatus = kWorkerStartupComInitFailed;
    SignalWorkerStartupResult();
    g_workerThreadRunning = false;
    return 1;
  }

  HINSTANCE module = GetModuleHandle(nullptr);
  WNDCLASSEXW windowClass = {};
  windowClass.cbSize = sizeof(windowClass);
  windowClass.lpfnWndProc = WorkerWindowProc;
  windowClass.hInstance = module;
  windowClass.lpszClassName = kWorkerWindowClassName;
  if (!RegisterClassExW(&windowClass)) {
    Wh_Log(L"RegisterClassExW failed: %lu", GetLastError());
    g_workerStartupStatus = kWorkerStartupWindowClassFailed;
    SignalWorkerStartupResult();
    CoUninitialize();
    g_workerThreadRunning = false;
    return 1;
  }

  // Message-only window: hosts the retry timer and receives settings-change
  // notifications. Creating it also establishes this thread's message queue
  // before the WinEvent hooks are installed and before any settings-change
  // notification can be posted. Shutdown requests do not depend on the queue:
  // they use g_workerShutdownEvent, which was created before this thread
  // started.
  HWND msgWnd = CreateWindowExW(0, kWorkerWindowClassName, nullptr, 0, 0, 0, 0, 0,
                                HWND_MESSAGE, nullptr, module, nullptr);
  if (!msgWnd) {
    Wh_Log(L"CreateWindowExW failed: %lu", GetLastError());
    g_workerStartupStatus = kWorkerStartupWindowCreationFailed;
    SignalWorkerStartupResult();
    UnregisterClassW(kWorkerWindowClassName, module);
    CoUninitialize();
    g_workerThreadRunning = false;
    return 1;
  }
  g_hMsgWnd = msgWnd;

  // Event-driven detection. WINEVENT_OUTOFCONTEXT delivers the events to this
  // thread while it pumps messages; WINEVENT_SKIPOWNPROCESS excludes our own
  // process.
  g_hCreateShowHook = SetWinEventHook(EVENT_OBJECT_CREATE, EVENT_OBJECT_SHOW,
                                      nullptr, WinEventProc, 0, 0,
                                      WINEVENT_OUTOFCONTEXT | WINEVENT_SKIPOWNPROCESS);
  if (!g_hCreateShowHook) {
    Wh_Log(L"SetWinEventHook failed for EVENT_OBJECT_CREATE/DESTROY/SHOW: %lu",
           GetLastError());
  }
  g_hNameChangeHook = SetWinEventHook(EVENT_OBJECT_NAMECHANGE, EVENT_OBJECT_NAMECHANGE,
                                      nullptr, WinEventProc, 0, 0,
                                      WINEVENT_OUTOFCONTEXT | WINEVENT_SKIPOWNPROCESS);
  if (!g_hNameChangeHook) {
    Wh_Log(L"SetWinEventHook failed for EVENT_OBJECT_NAMECHANGE: %lu",
           GetLastError());
  }
  g_hUncloakHook = SetWinEventHook(EVENT_OBJECT_UNCLOAKED, EVENT_OBJECT_UNCLOAKED,
                                   nullptr, WinEventProc, 0, 0,
                                   WINEVENT_OUTOFCONTEXT | WINEVENT_SKIPOWNPROCESS);
  if (!g_hUncloakHook) {
    Wh_Log(L"SetWinEventHook failed for EVENT_OBJECT_UNCLOAKED: %lu",
           GetLastError());
  }

  if (!g_hCreateShowHook || !g_hNameChangeHook || !g_hUncloakHook) {
    // Without the full hook set, automatic detection would silently miss
    // windows (creation/showing, uncloaking, or destruction cleanup). Fail
    // the startup instead of silently running with broken detection.
    Wh_Log(L"Essential WinEvent hooks unavailable; aborting mod startup");
    g_workerStartupStatus = kWorkerStartupHookInstallFailed;
    SignalWorkerStartupResult();
    if (g_hCreateShowHook) {
      UnhookWinEvent(g_hCreateShowHook);
      g_hCreateShowHook = nullptr;
    }
    if (g_hNameChangeHook) {
      UnhookWinEvent(g_hNameChangeHook);
      g_hNameChangeHook = nullptr;
    }
    if (g_hUncloakHook) {
      UnhookWinEvent(g_hUncloakHook);
      g_hUncloakHook = nullptr;
    }
    g_hMsgWnd = nullptr;
    DestroyWindow(msgWnd);
    UnregisterClassW(kWorkerWindowClassName, module);
    CoUninitialize();
    g_workerThreadRunning = false;
    return 1;
  }

  // All essential initialization succeeded (COM apartment, window class,
  // message window, WinEvent hooks) - report readiness to the init thread.
  // Everything below is non-essential: the pinning API retries on demand and
  // the initial scan repeats on settings changes.
  g_workerStartupStatus = kWorkerStartupSuccess;
  SignalWorkerStartupResult();

  // Initialize the pinning API early so failures are visible in the log. A
  // failure is not fatal: pinning retries lazily on demand.
  if (!InitializeVirtualDesktopAPI()) {
    Wh_Log(L"Virtual desktop API not available yet; will retry on demand");
  }

  // Authoritative settings load: captures any change made while the thread
  // was starting. Then pin PiP windows that already exist.
  LoadSettings();
  RescanExistingWindows(L"initial scan");

  Wh_Log(L"Absolute PiP worker ready");

  // Main loop: the shutdown event is the only way out.
  while (MsgWaitForMultipleObjects(1, &g_workerShutdownEvent, FALSE, INFINITE,
                                   QS_ALLINPUT) == WAIT_OBJECT_0 + 1) {
    MSG msg;
    while (WaitForSingleObject(g_workerShutdownEvent, 0) != WAIT_OBJECT_0 &&
           PeekMessageW(&msg, nullptr, 0, 0, PM_REMOVE)) {
      TranslateMessage(&msg);
      DispatchMessageW(&msg);
    }
  }

  // Full cleanup, on the same thread that acquired everything: hooks, timer,
  // tracking maps, COM objects, window, COM apartment. The mod's Uninit waits
  // for this thread to finish, so no code is unloaded while it runs.
  if (g_hCreateShowHook) {
    UnhookWinEvent(g_hCreateShowHook);
    g_hCreateShowHook = nullptr;
  }
  if (g_hNameChangeHook) {
    UnhookWinEvent(g_hNameChangeHook);
    g_hNameChangeHook = nullptr;
  }
  if (g_hUncloakHook) {
    UnhookWinEvent(g_hUncloakHook);
    g_hUncloakHook = nullptr;
  }

  StopPinTimer();

  UnpinWindowsPinnedByMod();

  g_pendingPins.clear();
  g_pinnedViews.clear();
  g_abandoned.clear();
  g_processInfoCache.clear();

  CleanupVirtualDesktopAPI();

  g_hMsgWnd = nullptr;
  DestroyWindow(msgWnd);
  UnregisterClassW(kWorkerWindowClassName, module);

  CoUninitialize();

  g_workerThreadRunning = false;
  Wh_Log(L"Worker thread stopped");
  return 0;
}

//=============================================================================
// Windhawk tool mod entry points
//=============================================================================

// Waits for the worker thread to exit and closes its handle only after the
// exit has been verified. If the worker cannot be stopped within the shutdown
// timeout (e.g. a hung COM call), the dedicated tool-mod process is
// terminated instead of unloading mod code that may still be running - that
// process hosts only this mod and no cleanup can run safely while the worker
// is stuck. Never returns on the termination path.
static void JoinWorkerThreadOrTerminateProcess() {
  if (!g_hWorkerThread) {
    return;
  }

  DWORD waitResult =
      WaitForSingleObject(g_hWorkerThread, kWorkerShutdownTimeoutMs);
  if (waitResult == WAIT_OBJECT_0) {
    CloseHandle(g_hWorkerThread);
    g_hWorkerThread = nullptr;
    return;
  }

  Wh_Log(L"Worker thread did not exit within %u ms (wait result %lu); "
         L"terminating the dedicated tool-mod process",
         kWorkerShutdownTimeoutMs, waitResult);
  TerminateProcess(GetCurrentProcess(), 1);
  // Never returns; the handles are not closed on this path, and the process
  // teardown releases all kernel objects safely.
}

BOOL WhTool_ModInit() {
  Wh_Log(L"Absolute PiP mod initializing...");
  LoadSettings();

  // The shutdown event is created before the worker thread starts, so
  // shutdown requests are deliverable from the very first moment - before
  // the worker has a message queue, a window, or hooks.
  g_workerShutdownEvent = CreateEventW(nullptr, TRUE, FALSE, nullptr);
  if (!g_workerShutdownEvent) {
    Wh_Log(L"CreateEventW failed: %lu", GetLastError());
    return FALSE;
  }

  // Startup-ready event: the worker signals it with g_workerStartupStatus
  // once COM initialization, window class registration, message window
  // creation, and WinEvent hook installation have all succeeded or once one
  // of them failed, so a broken startup is detected here instead of
  // silently reporting successful initialization.
  g_workerReadyEvent = CreateEventW(nullptr, TRUE, FALSE, nullptr);
  if (!g_workerReadyEvent) {
    Wh_Log(L"CreateEventW failed: %lu", GetLastError());
    CloseHandle(g_workerShutdownEvent);
    g_workerShutdownEvent = nullptr;
    return FALSE;
  }

  g_workerStartupStatus = kWorkerStartupPending;
  g_workerThreadRunning = true;
  g_hWorkerThread = CreateThread(nullptr, 0, WorkerThreadProc, nullptr, 0, nullptr);
  if (!g_hWorkerThread) {
    g_workerThreadRunning = false;
    Wh_Log(L"Failed to create worker thread: %lu", GetLastError());
    CloseHandle(g_workerReadyEvent);
    g_workerReadyEvent = nullptr;
    CloseHandle(g_workerShutdownEvent);
    g_workerShutdownEvent = nullptr;
    return FALSE;
  }

  // Wait for the worker's startup result. Waiting on both the ready event
  // and the thread handle also catches a worker that exits without ever
  // signaling (e.g. an unexpected crash during startup).
  const HANDLE waits[] = {g_workerReadyEvent, g_hWorkerThread};
  DWORD waitResult = WaitForMultipleObjects(ARRAYSIZE(waits), waits, FALSE,
                                            kWorkerStartupTimeoutMs);
  if (waitResult == WAIT_OBJECT_0) {
    const int status = g_workerStartupStatus.load(std::memory_order_acquire);
    if (status == kWorkerStartupSuccess) {
      Wh_Log(L"Absolute PiP mod initialized");
      return TRUE;
    }
    Wh_Log(L"Worker startup failed with status %d", status);
  } else if (waitResult == WAIT_OBJECT_0 + 1) {
    Wh_Log(L"Worker thread exited without reporting startup readiness");
  } else if (waitResult == WAIT_TIMEOUT) {
    Wh_Log(L"Worker startup timed out after %u ms", kWorkerStartupTimeoutMs);
  } else {
    Wh_Log(L"Worker startup wait failed (result=%lu)", waitResult);
  }

  // Startup failed. The worker may still be alive (timeout case): request
  // shutdown and join it, or terminate this dedicated process. Handles are
  // closed only after the thread has verifiably exited.
  g_workerThreadRunning = false;
  if (g_workerShutdownEvent) {
    SetEvent(g_workerShutdownEvent);
  }
  JoinWorkerThreadOrTerminateProcess();
  CloseHandle(g_workerReadyEvent);
  g_workerReadyEvent = nullptr;
  if (g_workerShutdownEvent) {
    CloseHandle(g_workerShutdownEvent);
    g_workerShutdownEvent = nullptr;
  }
  return FALSE;
}

void WhTool_ModUninit() {
  Wh_Log(L"Absolute PiP mod uninitializing...");

  // Signal the worker through the manual-reset shutdown event. The event
  // exists since before the thread started, so this is reliable regardless of
  // the thread's message queue state. WM_QUIT is never posted.
  if (g_workerShutdownEvent) {
    SetEvent(g_workerShutdownEvent);
  }

  // Join the worker: it removes its WinEvent hooks, stops and destroys its
  // timer, and releases its COM interfaces on the thread that initialized
  // them before returning. The mod is not unloaded while the worker may
  // still execute its code. Handle closing below is reachable only after the
  // thread has verifiably exited (or never ran), so no handle is ever closed
  // while the worker may still be waiting on it.
  JoinWorkerThreadOrTerminateProcess();

  if (g_workerShutdownEvent) {
    CloseHandle(g_workerShutdownEvent);
    g_workerShutdownEvent = nullptr;
  }
  if (g_workerReadyEvent) {
    CloseHandle(g_workerReadyEvent);
    g_workerReadyEvent = nullptr;
  }
  Wh_Log(L"Absolute PiP mod uninitialized");
}

void WhTool_ModSettingsChanged() {
  Wh_Log(L"Settings changed, notifying worker thread...");
  if (HWND hwnd = g_hMsgWnd.load()) {
    PostMessageW(hwnd, kWMAppSettingsChanged, 0, 0);
    return;
  }

  // The worker window does not exist yet (the worker thread is still
  // starting). The worker performs its own authoritative LoadSettings() right
  // after creating the window and before its initial scan, so changes made
  // during startup are picked up without a notification.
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
    g_toolModProcessMutex = CreateMutex(nullptr, TRUE, L"windhawk-tool-mod_" WH_MOD_ID);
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

    IMAGE_DOS_HEADER* dosHeader = (IMAGE_DOS_HEADER*)GetModuleHandle(nullptr);
    IMAGE_NT_HEADERS* ntHeaders = (IMAGE_NT_HEADERS*)((BYTE*)dosHeader + dosHeader->e_lfanew);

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
  switch (GetModuleFileName(nullptr, currentProcessPath, ARRAYSIZE(currentProcessPath))) {
    case 0:
    case ARRAYSIZE(currentProcessPath):
      Wh_Log(L"GetModuleFileName failed");
      return;
  }

  WCHAR
  commandLine[MAX_PATH + 2 + (sizeof(L" -tool-mod \"" WH_MOD_ID "\"") / sizeof(WCHAR)) - 1];
  swprintf_s(commandLine, L"\"%s\" -tool-mod \"%s\"", currentProcessPath, WH_MOD_ID);

  HMODULE kernelModule = GetModuleHandle(L"kernelbase.dll");
  if (!kernelModule) {
    kernelModule = GetModuleHandle(L"kernel32.dll");
    if (!kernelModule) {
      Wh_Log(L"No kernelbase.dll/kernel32.dll");
      return;
    }
  }

  using CreateProcessInternalW_t = BOOL(WINAPI*)(
      HANDLE hUserToken, LPCWSTR lpApplicationName, LPWSTR lpCommandLine, LPSECURITY_ATTRIBUTES lpProcessAttributes,
      LPSECURITY_ATTRIBUTES lpThreadAttributes, WINBOOL bInheritHandles, DWORD dwCreationFlags, LPVOID lpEnvironment,
      LPCWSTR lpCurrentDirectory, LPSTARTUPINFOW lpStartupInfo, LPPROCESS_INFORMATION lpProcessInformation,
      PHANDLE hRestrictedUserToken);
  CreateProcessInternalW_t pCreateProcessInternalW =
      (CreateProcessInternalW_t)GetProcAddress(kernelModule, "CreateProcessInternalW");
  if (!pCreateProcessInternalW) {
    Wh_Log(L"No CreateProcessInternalW");
    return;
  }

  STARTUPINFO si{
      .cb = sizeof(STARTUPINFO),
      .dwFlags = STARTF_FORCEOFFFEEDBACK,
  };
  PROCESS_INFORMATION pi;
  if (!pCreateProcessInternalW(nullptr, currentProcessPath, commandLine, nullptr, nullptr, FALSE, NORMAL_PRIORITY_CLASS,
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

// ==WindhawkMod==
// @id              taskbar-thumbnail-stats-debug
// @name            Taskbar Thumbnail Stats (DEBUG)
// @description     Shows RAM, CPU and version of the program on the Windows 11 taskbar thumbnails
// @version         1.9.4-debug
// @author          HaVeN80
// @github          https://github.com/haven80
// @license         GPL-3.0
// @include         explorer.exe
// @architecture    x86-64
// @compilerOptions -lole32 -loleaut32 -lruntimeobject -lversion -lshlwapi -lshell32 -lpdh
// ==/WindhawkMod==

// Source code is published under The GNU General Public License v3.0.
//
// Parts of this mod (the taskbar thumbnail hooks) are based on the following
// mods by m417z, published under the GNU General Public License v3.0:
// - Taskbar Thumbnail Reorder
// - Taskbar Thumbnail Size
// - Taskbar Button Scroll
// https://github.com/ramensoftware/windhawk-mods

// ==WindhawkModReadme==
/*
# Taskbar Thumbnail Stats

Adds a line with live process information to the Windows 11 taskbar
thumbnails (the previews shown when hovering an open app), inside the
thumbnail, over the bottom of the preview image or below it:

- **CPU** usage in percent, updated every second
- **RAM** in use: private working set, like Task Manager, or private bytes,
  like System Informer; as a size, a percentage of the total RAM, or both
- **GPU** usage in percent (optional), computed like Task Manager
- **version** of the executable

Example: `CPU: 3.4% · RAM: 412 MB · v131.0.2`

![Screenshot](https://i.imgur.com/qxWa9bC.png)

For multi-process programs (Firefox, Chrome, Edge, Teams…) the values can
include the child processes too, to get closer to what Task Manager shows.

The line can use the Windows accent color, a custom color or no background
at all, and the font size and text color can be customized.

Optional layout tweaks: the window name and the close button can be moved to
the bottom of the thumbnail, closer to the mouse pointer (with an optional
separator line), the close button can be always shown, and thumbnails of
small windows can be widened to fit the whole line.

![Layout options](https://i.imgur.com/s1RDMVX.png)

Works with the new XAML thumbnails of Windows 11 (tested on 25H2). It does
not work with taskbar replacements such as StartAllBack or ExplorerPatcher.

If enabled in the settings, clicking the line opens a process manager on the
program: Process Explorer (Sysinternals) with the process already selected, if
it's installed, or Task Manager otherwise. Task Manager has no way to be
opened on a specific process, so there you have to find it yourself.

The statistics are collected on a background thread, so the taskbar is never
slowed down, and only while a thumbnail is actually visible.
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- showCpu: true
  $name: Show CPU
- showRam: true
  $name: Show RAM
- ramFormat: size
  $name: RAM format
  $options:
  - size: "Size, e.g. 412 MB"
  - percent: "Percentage of the total RAM, e.g. 3%"
  - both: "Both, e.g. 412 MB (3%)"
- showGpu: false
  $name: Show GPU
  $description: >-
    GPU usage in percent, computed like Task Manager (the busiest GPU engine
    of the program)
- memoryType: privateWorkingSet
  $name: RAM measurement
  $options:
  - privateWorkingSet: Private working set (like Task Manager)
  - privateBytes: Private bytes (like System Informer)
- order: cpuFirst
  $name: Order
  $options:
  - cpuFirst: "CPU, then RAM (like Task Manager → Performance)"
  - ramFirst: RAM, then CPU
- showVersion: true
  $name: Show version
- includeChildren: true
  $name: Include child processes
  $description: >-
    Sum RAM and CPU of all the processes started by the program (useful for
    browsers, which use one process per tab)
- showProcessCount: true
  $name: Show process count
  $description: >-
    Show how many processes are included, when there's more than one
- position: overlay
  $name: Position
  $options:
  - overlay: Over the preview image, at its bottom
  - below: Below the preview image
- closeButton: hover
  $name: Close button
  $options:
  - hover: Shown when the mouse is over the thumbnail (Windows default)
  - always: Always shown
- widenToFit: false
  $name: Widen small thumbnails to fit the line
  $description: >-
    Thumbnails of small windows are narrow, so the line gets shortened with
    "…". With this option the thumbnail is made wide enough to show the whole
    line
- titleAtBottom: false
  $name: Title at the bottom
  $description: >-
    Move the window name and the close button to a row at the bottom of the
    thumbnail, below the statistics, so they're closer to the mouse pointer
- titleSeparator: false
  $name: Separator above the title
  $description: >-
    With the title at the bottom, draw a thin line between the statistics and
    the title row, in the color of the line background (or of the text, when
    the line has no background)
- topSpacing: 8
  $name: Top spacing with the title at the bottom
  $description: >-
    Space in pixels above the preview image when the title is at the bottom,
    so the image doesn't touch the top edge of the thumbnail (0 to disable)
- singleLine: true
  $name: Single line
  $description: >-
    Keep the line on one row, shortening it with "…" if it doesn't fit. When
    disabled, a long line wraps to a second row, which can make the line
    change height as the values change
- fontSize: 10
  $name: Font size
  $description: In pixels (the thumbnail title is about 12)
- background: accent
  $name: Line background
  $options:
  - none: None (thumbnail background)
  - accent: Windows accent color
  - custom: Custom color
- backgroundColor: "#3A6EA5"
  $name: Custom background color
  $description: Format #RRGGBB, used with "Custom color"
- backgroundOpacity: 100
  $name: Background opacity (%)
- textColor: auto
  $name: Text color
  $options:
  - auto: Automatic
  - white: White
  - black: Black
  - custom: Custom
- textCustomColor: "#FFFFFF"
  $name: Custom text color
  $description: Format #RRGGBB, used with "Custom"
- clickAction: none
  $name: Click on the line
  $description: >-
    Off by default: clicks on the line switch to the window, like the rest of
    the thumbnail
  $options:
  - none: Nothing (clicks go to the thumbnail)
  - auto: Process Explorer if installed, otherwise Task Manager
  - processExplorer: Process Explorer (process selected)
  - taskManager: Task Manager
- processExplorerPath: ""
  $name: Process Explorer path
  $description: >-
    Optional, e.g. C:\Tools\procexp64.exe. If empty, it's searched in the
    PATH and in the registered applications
- updateInterval: 1000
  $name: Update interval (ms)
  $description: Minimum 250
*/
// ==/WindhawkModSettings==

#include <windhawk_utils.h>

#include <pdh.h>
#include <pdhmsg.h>
#include <psapi.h>
#include <shellapi.h>
#include <shlwapi.h>
#include <tlhelp32.h>
#include <winver.h>

#include <algorithm>
#include <atomic>
#include <chrono>
#include <condition_variable>
#include <functional>
#include <limits>
#include <memory>
#include <mutex>
#include <optional>
#include <string>
#include <thread>
#include <unordered_map>
#include <unordered_set>
#include <vector>

#undef GetCurrentTime

#include <winrt/Windows.Foundation.Collections.h>
#include <winrt/Windows.Foundation.h>
#include <winrt/Windows.UI.Core.h>
#include <winrt/Windows.UI.Xaml.Controls.h>
#include <winrt/Windows.UI.Xaml.Input.h>
#include <winrt/Windows.UI.Xaml.Media.Animation.h>
#include <winrt/Windows.UI.Xaml.Media.h>
#include <winrt/Windows.UI.Xaml.h>
#include <winrt/Windows.UI.h>

using namespace winrt::Windows::UI::Xaml;
using winrt::Windows::UI::Color;
using winrt::Windows::UI::ColorHelper;

// ===========================================================================
// Settings
// ===========================================================================

enum class Position { overlay, below };
enum class ClickAction { automatic, processExplorer, taskManager, none };
enum class BackgroundMode { none, accent, custom };
enum class TextColorMode { automatic, white, black, custom };

struct Settings {
    bool showRam = true;
    bool privateBytes = false;  // Else private working set.
    int ramFormat = 0;          // 0 size, 1 percent, 2 both.
    bool showGpu = false;
    bool ramFirst = false;
    bool showCpu = true;
    bool showVersion = true;
    bool showProcessCount = true;
    bool includeChildren = true;
    Position position = Position::overlay;
    bool titleAtBottom = false;
    int topSpacing = 8;
    bool titleSeparator = false;
    bool widenToFit = false;
    bool closeButtonAlways = false;
    bool singleLine = true;
    double fontSize = 10;
    BackgroundMode background = BackgroundMode::accent;
    Color backgroundColor{255, 58, 110, 165};
    int backgroundOpacity = 100;
    TextColorMode textColor = TextColorMode::automatic;
    Color textCustomColor{255, 255, 255, 255};
    int updateInterval = 1000;
    ClickAction clickAction = ClickAction::none;
    std::wstring processExplorerPath;
};

// Settings are replaced as a whole (never modified in place), so readers on
// other threads always see a consistent snapshot.
std::mutex g_settingsMutex;
std::shared_ptr<const Settings> g_settings = std::make_shared<Settings>();

std::shared_ptr<const Settings> GetSettings() {
    std::lock_guard<std::mutex> lock(g_settingsMutex);
    return g_settings;
}

// Incremented when the style of the injected line must be applied again
// (settings or Windows accent color changed).
std::atomic<int> g_styleGeneration{1};

std::atomic<bool> g_unloading;
std::atomic<bool> g_taskbarViewDllLoaded;

// ===========================================================================
// DEBUG BUILD: timing diagnostics
// ===========================================================================
// Every "[DBG]" line is diagnostics only. Durations use the unbiased
// interrupt time, which doesn't advance while the system sleeps.

ULONGLONG DbgNowMs() {
    ULONGLONG t = 0;
    QueryUnbiasedInterruptTime(&t);
    return t / 10000;
}

std::atomic<DWORD> g_dbgStatsThreadId{0};
// Mod code currently running on a UI thread (the innermost scope).
std::atomic<const wchar_t*> g_dbgUiScope{nullptr};
std::atomic<DWORD> g_dbgUiScopeThread{0};
// Power events.
std::atomic<LONG> g_dbgPowerEvents{0};
std::atomic<ULONGLONG> g_dbgLastWakeTick{0};  // GetTickCount64, 0 = none.

// " (N ms after wake)" for the first 2 minutes after a wake.
std::wstring DbgSinceWake() {
    ULONGLONG wake = g_dbgLastWakeTick;
    if (!wake) {
        return L"";
    }
    ULONGLONG now = GetTickCount64();
    if (now < wake || now - wake > 120000) {
        return L"";
    }
    WCHAR buffer[64];
    swprintf_s(buffer, L" (%llu ms after wake)", now - wake);
    return buffer;
}

// Logs the scope if it takes at least thresholdMs. On UI threads, also
// publishes its name for the taskbar watchdog.
class DbgScope {
   public:
    explicit DbgScope(const wchar_t* name, ULONGLONG thresholdMs = 25)
        : m_name(name), m_thresholdMs(thresholdMs) {
        DWORD tid = GetCurrentThreadId();
        m_ui = tid != g_dbgStatsThreadId;
        if (m_ui) {
            m_prevScope = g_dbgUiScope.exchange(name);
            m_prevThread = g_dbgUiScopeThread.exchange(tid);
        }
        m_start = DbgNowMs();
    }
    ~DbgScope() {
        ULONGLONG elapsed = DbgNowMs() - m_start;
        if (m_ui) {
            g_dbgUiScope = m_prevScope;
            g_dbgUiScopeThread = m_prevThread;
        }
        if (elapsed >= m_thresholdMs) {
            Wh_Log(L"[DBG][SLOW] %s took %llu ms on thread %u%s", m_name,
                   elapsed, GetCurrentThreadId(), DbgSinceWake().c_str());
        }
    }
    DbgScope(const DbgScope&) = delete;
    DbgScope& operator=(const DbgScope&) = delete;

   private:
    const wchar_t* m_name;
    ULONGLONG m_thresholdMs;
    ULONGLONG m_start = 0;
    bool m_ui = false;
    const wchar_t* m_prevScope = nullptr;
    DWORD m_prevThread = 0;
};

// --- Power notifications (loaded dynamically, toolchain-independent).

struct DbgNotifyParams {
    PVOID callback;
    PVOID context;
};
struct DbgPowerSetting {
    GUID powerSetting;
    DWORD dataLength;
    UCHAR data[1];
};
constexpr DWORD kDbgDeviceNotifyCallback = 2;
constexpr ULONG kDbgPbtPowerSettingChange = 0x8013;
constexpr GUID kDbgConsoleDisplayState = {
    0x6fe69556, 0x704a, 0x47a0, {0x8f, 0x24, 0xc2, 0x8d, 0x93, 0x6f, 0xda, 0x47}};

PVOID g_dbgSuspendNotify;
PVOID g_dbgDisplayNotify;

ULONG CALLBACK DbgPowerCallback(PVOID, ULONG type, PVOID setting) {
    switch (type) {
        case PBT_APMSUSPEND:
            g_dbgPowerEvents++;
            Wh_Log(L"[DBG][POWER] System suspending");
            break;
        case PBT_APMRESUMEAUTOMATIC:
            g_dbgPowerEvents++;
            g_dbgLastWakeTick = GetTickCount64();
            Wh_Log(L"[DBG][POWER] System resumed (automatic)");
            break;
        case PBT_APMRESUMESUSPEND:
            g_dbgPowerEvents++;
            g_dbgLastWakeTick = GetTickCount64();
            Wh_Log(L"[DBG][POWER] System resumed (user input)");
            break;
        case kDbgPbtPowerSettingChange: {
            auto* ps = (DbgPowerSetting*)setting;
            if (ps && IsEqualGUID(ps->powerSetting, kDbgConsoleDisplayState) &&
                ps->dataLength >= sizeof(DWORD)) {
                DWORD state = *(DWORD*)ps->data;
                g_dbgPowerEvents++;
                if (state == 1) {
                    g_dbgLastWakeTick = GetTickCount64();
                }
                Wh_Log(L"[DBG][POWER] Display %s",
                       state == 0   ? L"off"
                       : state == 1 ? L"on"
                                    : L"dimmed");
            }
            break;
        }
    }
    return 0;
}

DbgNotifyParams g_dbgNotifyParams{(PVOID)DbgPowerCallback, nullptr};

void DbgRegisterPowerNotifications() {
    HMODULE module = LoadLibraryW(L"powrprof.dll");
    if (!module) {
        Wh_Log(L"[DBG] powrprof.dll not loaded: %u", GetLastError());
        return;
    }
    using SuspendRegister_t = DWORD(WINAPI*)(DWORD, HANDLE, PVOID*);
    using SettingRegister_t =
        DWORD(WINAPI*)(const GUID*, DWORD, HANDLE, PVOID*);
    auto suspendRegister = (SuspendRegister_t)GetProcAddress(
        module, "PowerRegisterSuspendResumeNotification");
    auto settingRegister = (SettingRegister_t)GetProcAddress(
        module, "PowerSettingRegisterNotification");
    if (suspendRegister) {
        DWORD r = suspendRegister(kDbgDeviceNotifyCallback,
                                  (HANDLE)&g_dbgNotifyParams,
                                  &g_dbgSuspendNotify);
        Wh_Log(L"[DBG] Suspend/resume notifications: %u", r);
    }
    if (settingRegister) {
        DWORD r = settingRegister(&kDbgConsoleDisplayState,
                                  kDbgDeviceNotifyCallback,
                                  (HANDLE)&g_dbgNotifyParams,
                                  &g_dbgDisplayNotify);
        Wh_Log(L"[DBG] Display state notifications: %u", r);
    }
}

void DbgUnregisterPowerNotifications() {
    HMODULE module = GetModuleHandleW(L"powrprof.dll");
    if (!module) {
        return;
    }
    using Unregister_t = DWORD(WINAPI*)(PVOID);
    auto suspendUnregister = (Unregister_t)GetProcAddress(
        module, "PowerUnregisterSuspendResumeNotification");
    auto settingUnregister = (Unregister_t)GetProcAddress(
        module, "PowerSettingUnregisterNotification");
    if (g_dbgSuspendNotify && suspendUnregister) {
        suspendUnregister(g_dbgSuspendNotify);
        g_dbgSuspendNotify = nullptr;
    }
    if (g_dbgDisplayNotify && settingUnregister) {
        settingUnregister(g_dbgDisplayNotify);
        g_dbgDisplayNotify = nullptr;
    }
}

constexpr WCHAR kStatsBorderName[] = L"WhThumbnailStatsBorder";

// ===========================================================================
// taskbar.dll: map WindowsUdk TaskItemThumbnail -> ITaskItem -> HWND
// ===========================================================================

using CWindowTaskItem_GetWindow_t = HWND(WINAPI*)(void* pThis);
CWindowTaskItem_GetWindow_t CWindowTaskItem_GetWindow_Original;

using CImmersiveTaskItem_GetWindow_t = HWND(WINAPI*)(void* pThis);
CImmersiveTaskItem_GetWindow_t CImmersiveTaskItem_GetWindow_Original;

void* CImmersiveTaskItem_vftable;

struct ThumbnailMapping {
    winrt::weak_ref<winrt::Windows::Foundation::IInspectable> thumbnail;
    void* identity;  // IUnknown* of the thumbnail, for comparisons only.
    void* taskItem;
};

std::mutex g_mappingMutex;
// Only weak references and raw pointers: safe to destroy at process exit.
std::vector<ThumbnailMapping> g_thumbnailMapping;

void* GetIdentity(IUnknown* object) {
    if (!object) {
        return nullptr;
    }

    IUnknown* identity = nullptr;
    if (FAILED(object->QueryInterface(__uuidof(IUnknown),
                                      (void**)&identity)) ||
        !identity) {
        return nullptr;
    }

    identity->Release();  // Only the address is used.
    return identity;
}

void AddThumbnailMapping(void* ctorResult, void* taskItem) {
    if (!ctorResult || !taskItem) {
        return;
    }

    // Same technique used by the "Taskbar Thumbnail Reorder" mod.
    winrt::Windows::Foundation::IInspectable obj = nullptr;
    ((IUnknown*)ctorResult + 2)
        ->QueryInterface(
            winrt::guid_of<winrt::Windows::Foundation::IInspectable>(),
            winrt::put_abi(obj));
    if (!obj) {
        return;
    }

    void* identity = GetIdentity((IUnknown*)winrt::get_abi(obj));

    std::lock_guard<std::mutex> lock(g_mappingMutex);

    std::erase_if(g_thumbnailMapping, [&](const ThumbnailMapping& item) {
        return !item.thumbnail.get() || item.identity == identity;
    });

    g_thumbnailMapping.push_back({winrt::make_weak(obj), identity, taskItem});
}

using TaskItemThumbnail_ctor_t = void*(WINAPI*)(void* param1,
                                                void* param2,
                                                void* taskGroup,
                                                void* taskItem,
                                                void* taskListUi,
                                                void* param6,
                                                void* param7,
                                                bool param8);
TaskItemThumbnail_ctor_t TaskItemThumbnail_ctor_Original;
void* WINAPI TaskItemThumbnail_ctor_Hook(void* param1,
                                         void* param2,
                                         void* taskGroup,
                                         void* taskItem,
                                         void* taskListUi,
                                         void* param6,
                                         void* param7,
                                         bool param8) {
    void* result = TaskItemThumbnail_ctor_Original(
        param1, param2, taskGroup, taskItem, taskListUi, param6, param7,
        param8);

    try {
        DbgScope dbgScope(L"TaskItemThumbnail ctor hook");
        AddThumbnailMapping(result, taskItem);
    } catch (...) {
    }

    return result;
}

using TaskItemThumbnail_ctor2_t = void*(WINAPI*)(void* param1,
                                                 void* param2,
                                                 void* taskGroup,
                                                 void* taskItem,
                                                 void* taskListUi,
                                                 void* param6,
                                                 bool param7);
TaskItemThumbnail_ctor2_t TaskItemThumbnail_ctor2_Original;
void* WINAPI TaskItemThumbnail_ctor2_Hook(void* param1,
                                          void* param2,
                                          void* taskGroup,
                                          void* taskItem,
                                          void* taskListUi,
                                          void* param6,
                                          bool param7) {
    void* result = TaskItemThumbnail_ctor2_Original(
        param1, param2, taskGroup, taskItem, taskListUi, param6, param7);

    try {
        DbgScope dbgScope(L"TaskItemThumbnail ctor hook");
        AddThumbnailMapping(result, taskItem);
    } catch (...) {
    }

    return result;
}

HWND GetWindowFromTaskItem(void* taskItem) {
    if (!taskItem) {
        return nullptr;
    }

    if (CImmersiveTaskItem_vftable &&
        *(void**)taskItem == CImmersiveTaskItem_vftable) {
        return CImmersiveTaskItem_GetWindow_Original
                   ? CImmersiveTaskItem_GetWindow_Original(taskItem)
                   : nullptr;
    }

    return CWindowTaskItem_GetWindow_Original
               ? CWindowTaskItem_GetWindow_Original(taskItem)
               : nullptr;
}

HWND GetWindowFromThumbnail(IUnknown* thumbnail) {
    void* identity = GetIdentity(thumbnail);
    if (!identity) {
        return nullptr;
    }

    std::lock_guard<std::mutex> lock(g_mappingMutex);
    for (const auto& item : g_thumbnailMapping) {
        if (item.identity != identity) {
            continue;
        }

        // The task item is only used while the thumbnail is kept alive.
        auto alive = item.thumbnail.get();
        if (!alive) {
            return nullptr;
        }

        return GetWindowFromTaskItem(item.taskItem);
    }

    return nullptr;
}

// ===========================================================================
// Taskbar.View.dll: thumbnail view -> view model -> WindowsUdk thumbnail
// ===========================================================================

using TaskItemThumbnailViewModel_get_TaskItemThumbnail_t =
    int(WINAPI*)(void* pThis, void** taskItemThumbnail);
TaskItemThumbnailViewModel_get_TaskItemThumbnail_t
    TaskItemThumbnailViewModel_get_TaskItemThumbnail_Original;

// The view model of a thumbnail view is never looked up through the list of
// thumbnails (TryGetItemFromContainer): while windows close, the list can be
// out of sync with its views, and querying it throws an MSVC exception inside
// Taskbar.View.dll that the mod can't catch. Instead, the view model is read
// from the view itself, with ABI calls only (errors are HRESULTs):
//
//   view --ITaskItemThumbnailView::get_ThumbnailSource--> view model
//        --ITaskItemThumbnailViewModel::get_TaskItemThumbnail--> thumbnail
//
// The IIDs and the vtables of the implementations come from the symbols of
// Taskbar.View.dll. An interface is used only if its vtable is exactly the
// implementation's one, so each getter is always called with the right
// "this".

using TaskItemThumbnailView_get_ThumbnailSource_t =
    int(WINAPI*)(void* pThis, void** thumbnailSource);
TaskItemThumbnailView_get_ThumbnailSource_t
    TaskItemThumbnailView_get_ThumbnailSource_Original;

GUID* g_viewIid;
void* g_viewVftable;
GUID* g_viewModelIid;
void* g_viewModelVftable;

// Fallback when the guid_v symbol isn't in the symbols (the constant can be
// inlined): the same IID, as used by "Taskbar Active Window Highlight". It's
// safe to use because of the exact vtable check.
constexpr GUID kViewModelIidFallback = {
    0xA5D30F97, 0x5BC4, 0x58AE, {0xB4, 0x48, 0xB1, 0x54, 0x8A, 0x1A, 0x92, 0x9D}};

// The interface of the object, only if it's backed by the expected vtable.
winrt::com_ptr<IUnknown> QueryExactInterface(IUnknown* object,
                                             const GUID& iid,
                                             void* vftable) {
    winrt::com_ptr<IUnknown> result;
    if (!object || !vftable) {
        return result;
    }
    object->QueryInterface(iid, result.put_void());
    if (result && *(void**)result.get() != vftable) {
        result = nullptr;
    }
    return result;
}

// The view model of a thumbnail view (as IUnknown), or nullptr.
winrt::com_ptr<IUnknown> GetThumbnailViewModel(FrameworkElement const& element) {
    // Preferred: the view's ThumbnailSource property.
    if (TaskItemThumbnailView_get_ThumbnailSource_Original && g_viewIid &&
        g_viewVftable) {
        auto view = QueryExactInterface((IUnknown*)winrt::get_abi(element),
                                        *g_viewIid, g_viewVftable);
        if (!view) {
            return nullptr;
        }
        winrt::com_ptr<IUnknown> source;
        TaskItemThumbnailView_get_ThumbnailSource_Original(view.get(),
                                                           source.put_void());
        return source;
    }

    // Fallback (builds without that property): the DataContext.
    auto dataContext = element.DataContext();
    winrt::com_ptr<IUnknown> result;
    if (dataContext) {
        result.copy_from((IUnknown*)winrt::get_abi(dataContext));
    }
    return result;
}

HWND GetWindowFromThumbnailView(FrameworkElement const& element) {
    if (!TaskItemThumbnailViewModel_get_TaskItemThumbnail_Original ||
        !g_viewModelVftable) {
        return nullptr;
    }

    auto source = GetThumbnailViewModel(element);
    auto viewModel = QueryExactInterface(
        source.get(), g_viewModelIid ? *g_viewModelIid : kViewModelIidFallback,
        g_viewModelVftable);

    // Diagnostics, once.
    static std::atomic<bool> logged;
    if (!logged.exchange(true)) {
        Wh_Log(L"Thumbnail view model: source=%d, interface=%d (via %s)",
               !!source, !!viewModel,
               TaskItemThumbnailView_get_ThumbnailSource_Original &&
                       g_viewIid && g_viewVftable
                   ? L"ThumbnailSource"
                   : L"DataContext");
    }

    if (!viewModel) {
        return nullptr;
    }

    // An ABI call: errors come back as an HRESULT, never as an exception.
    winrt::com_ptr<IUnknown> thumbnail;
    TaskItemThumbnailViewModel_get_TaskItemThumbnail_Original(
        viewModel.get(), thumbnail.put_void());
    if (!thumbnail) {
        return nullptr;
    }

    return GetWindowFromThumbnail(thumbnail.get());
}

// ===========================================================================
// Process statistics (background thread only)
// ===========================================================================

// PROCESS_MEMORY_COUNTERS_EX2 (Windows 11 SDK), defined here to not depend on
// the SDK version.
struct ProcessMemoryCountersEx2 {
    DWORD cb;
    DWORD PageFaultCount;
    SIZE_T PeakWorkingSetSize;
    SIZE_T WorkingSetSize;
    SIZE_T QuotaPeakPagedPoolUsage;
    SIZE_T QuotaPagedPoolUsage;
    SIZE_T QuotaPeakNonPagedPoolUsage;
    SIZE_T QuotaNonPagedPoolUsage;
    SIZE_T PagefileUsage;
    SIZE_T PeakPagefileUsage;
    SIZE_T PrivateUsage;
    SIZE_T PrivateWorkingSetSize;
    ULONG64 SharedCommitUsage;
};

struct CpuSample {
    ULONGLONG creationTime;  // Tells apart processes with a reused PID.
    ULONGLONG cpuTime;       // 100ns units (kernel + user).
    ULONGLONG wallTime;      // 100ns units.
    double lastPercent;      // Usage over the last measured interval.
    bool hasPercent;
};

// Shortest interval to measure the CPU usage over. Several windows of the same
// process are computed one after the other in the same pass: they must reuse
// the last measurement instead of measuring over a near-zero interval.
constexpr ULONGLONG kMinCpuIntervalWallTime = 200ULL * 10000ULL;  // 200 ms



// Only accessed by the worker thread.
std::unordered_map<DWORD, CpuSample> g_cpuSamples;
std::unordered_map<std::wstring, std::wstring> g_versionCache;

ULONGLONG FileTimeToULL(const FILETIME& ft) {
    return ((ULONGLONG)ft.dwHighDateTime << 32) | ft.dwLowDateTime;
}

ULONGLONG GetWallTime() {
    FILETIME ft;
    GetSystemTimeAsFileTime(&ft);
    return FileTimeToULL(ft);
}

DWORD GetProcessorCount() {
    static DWORD count = [] {
        DWORD n = GetActiveProcessorCount(ALL_PROCESSOR_GROUPS);
        return n ? n : 1;
    }();
    return count;
}

std::wstring GetProcessImagePath(DWORD pid) {
    std::wstring result;
    HANDLE process =
        OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION, FALSE, pid);
    if (!process) {
        return result;
    }

    WCHAR path[MAX_PATH * 2];
    DWORD size = ARRAYSIZE(path);
    if (QueryFullProcessImageNameW(process, 0, path, &size)) {
        result = path;
    }

    CloseHandle(process);
    return result;
}

// UWP apps: the taskbar window belongs to ApplicationFrameHost.exe, the real
// app lives in a child CoreWindow owned by another process.
DWORD GetRealProcessId(HWND hWnd) {
    DWORD pid = 0;
    GetWindowThreadProcessId(hWnd, &pid);
    if (!pid) {
        return 0;
    }

    std::wstring path = GetProcessImagePath(pid);
    if (_wcsicmp(PathFindFileNameW(path.c_str()),
                 L"ApplicationFrameHost.exe") != 0) {
        return pid;
    }

    struct Param {
        DWORD framePid;
        DWORD childPid;
    } param{pid, 0};

    EnumChildWindows(
        hWnd,
        [](HWND child, LPARAM lParam) -> BOOL {
            auto* p = (Param*)lParam;
            DWORD childPid = 0;
            GetWindowThreadProcessId(child, &childPid);
            if (childPid && childPid != p->framePid) {
                p->childPid = childPid;
                return FALSE;
            }
            return TRUE;
        },
        (LPARAM)&param);

    return param.childPid ? param.childPid : pid;
}

ULONGLONG GetProcessCreationTime(DWORD pid) {
    HANDLE process =
        OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION, FALSE, pid);
    if (!process) {
        return 0;
    }

    FILETIME creation, exit, kernel, user;
    ULONGLONG result = 0;
    if (GetProcessTimes(process, &creation, &exit, &kernel, &user)) {
        result = FileTimeToULL(creation);
    }

    CloseHandle(process);
    return result;
}

std::vector<DWORD> GetProcessTree(DWORD rootPid, bool includeChildren) {
    std::vector<DWORD> result{rootPid};
    if (!includeChildren) {
        return result;
    }

    HANDLE snapshot = CreateToolhelp32Snapshot(TH32CS_SNAPPROCESS, 0);
    if (snapshot == INVALID_HANDLE_VALUE) {
        return result;
    }

    std::unordered_multimap<DWORD, DWORD> children;
    PROCESSENTRY32W entry{sizeof(entry)};
    if (Process32FirstW(snapshot, &entry)) {
        do {
            if (entry.th32ProcessID != entry.th32ParentProcessID) {
                children.emplace(entry.th32ParentProcessID,
                                 entry.th32ProcessID);
            }
        } while (Process32NextW(snapshot, &entry));
    }
    CloseHandle(snapshot);

    // Guard against PID reuse: a child must be newer than its parent.
    std::unordered_set<DWORD> seen{rootPid};
    for (size_t i = 0; i < result.size() && result.size() < 512; i++) {
        DWORD parent = result[i];
        ULONGLONG parentCreation = GetProcessCreationTime(parent);
        auto range = children.equal_range(parent);
        for (auto it = range.first; it != range.second; ++it) {
            DWORD child = it->second;
            if (seen.count(child)) {
                continue;
            }
            ULONGLONG childCreation = GetProcessCreationTime(child);
            if (parentCreation && childCreation &&
                childCreation < parentCreation) {
                continue;
            }
            seen.insert(child);
            result.push_back(child);
        }
    }

    return result;
}

std::wstring GetFileVersionString(const std::wstring& path) {
    auto it = g_versionCache.find(path);
    if (it != g_versionCache.end()) {
        return it->second;
    }

    std::wstring version;
    DWORD handle = 0;
    DWORD size = GetFileVersionInfoSizeW(path.c_str(), &handle);
    if (size) {
        std::string data(size, '\0');
        if (GetFileVersionInfoW(path.c_str(), 0, size, data.data())) {
            struct LANGANDCODEPAGE {
                WORD language;
                WORD codePage;
            }* translations = nullptr;
            UINT translationsSize = 0;
            if (VerQueryValueW(data.data(), L"\\VarFileInfo\\Translation",
                               (void**)&translations, &translationsSize) &&
                translationsSize >= sizeof(LANGANDCODEPAGE)) {
                WCHAR subBlock[128];
                swprintf_s(subBlock,
                           L"\\StringFileInfo\\%04x%04x\\ProductVersion",
                           translations[0].language, translations[0].codePage);
                PWSTR value = nullptr;
                UINT valueLen = 0;
                if (VerQueryValueW(data.data(), subBlock, (void**)&value,
                                   &valueLen) &&
                    value && valueLen > 1) {
                    version = value;
                }
            }

            if (version.empty()) {
                VS_FIXEDFILEINFO* fixed = nullptr;
                UINT fixedLen = 0;
                if (VerQueryValueW(data.data(), L"\\", (void**)&fixed,
                                   &fixedLen) &&
                    fixed && fixedLen) {
                    WCHAR buf[64];
                    swprintf_s(buf, L"%u.%u.%u.%u",
                               HIWORD(fixed->dwFileVersionMS),
                               LOWORD(fixed->dwFileVersionMS),
                               HIWORD(fixed->dwFileVersionLS),
                               LOWORD(fixed->dwFileVersionLS));
                    version = buf;
                }
            }
        }
    }

    while (!version.empty() && iswspace(version.back())) {
        version.pop_back();
    }

    if (g_versionCache.size() > 256) {
        g_versionCache.clear();
    }
    g_versionCache[path] = version;
    return version;
}

std::wstring FormatPercent(double value) {
    WCHAR decimal[8] = L".";
    GetLocaleInfoEx(LOCALE_NAME_USER_DEFAULT, LOCALE_SDECIMAL, decimal,
                    ARRAYSIZE(decimal));

    WCHAR buf[32];
    if (value >= 10) {
        swprintf_s(buf, L"%.0f", value);
    } else {
        swprintf_s(buf, L"%.1f", value);
    }

    std::wstring result = buf;
    size_t dot = result.find(L'.');
    if (dot != std::wstring::npos) {
        result.replace(dot, 1, decimal);
    }

    return result + L"%";
}

// Returns the CPU usage of the process in percent, if known yet.
std::optional<double> SampleCpuUsage(DWORD pid,
                                     ULONGLONG creationTime,
                                     ULONGLONG cpuTime,
                                     ULONGLONG now) {
    auto it = g_cpuSamples.find(pid);
    if (it == g_cpuSamples.end() || it->second.creationTime != creationTime ||
        cpuTime < it->second.cpuTime || now < it->second.wallTime) {
        // New process (or reused PID): first sample.
        g_cpuSamples[pid] = {creationTime, cpuTime, now, 0, false};
        return std::nullopt;
    }

    CpuSample& sample = it->second;
    if (now - sample.wallTime < kMinCpuIntervalWallTime) {
        // Measured very recently (e.g. for another window of the same
        // process): reuse that value.
        if (sample.hasPercent) {
            return sample.lastPercent;
        }
        return std::nullopt;
    }

    double wallDelta = (double)(now - sample.wallTime);
    double cpuDelta = (double)(cpuTime - sample.cpuTime);
    sample.lastPercent = cpuDelta * 100.0 / (wallDelta * GetProcessorCount());
    sample.hasPercent = true;
    sample.cpuTime = cpuTime;
    sample.wallTime = now;
    return sample.lastPercent;
}

// ===========================================================================
// GPU usage (worker thread only), from the "GPU Engine" performance counters,
// the same data Task Manager uses.
// ===========================================================================

struct GpuSampler {
    PDH_HQUERY query = nullptr;
    PDH_HCOUNTER counter = nullptr;
    bool failed = false;
    int collectCount = 0;
    // Utilization per process and per GPU engine, from the last collection.
    std::unordered_map<DWORD, std::unordered_map<std::wstring, double>> usage;
};

GpuSampler g_gpu;

void CloseGpuSampler() {
    if (g_gpu.query) {
        PdhCloseQuery(g_gpu.query);
    }
    g_gpu.query = nullptr;
    g_gpu.counter = nullptr;
    g_gpu.collectCount = 0;
    g_gpu.usage.clear();
}

void SampleGpu() {
    if (g_gpu.failed) {
        return;
    }

    if (!g_gpu.query) {
        if (PdhOpenQueryW(nullptr, 0, &g_gpu.query) != ERROR_SUCCESS) {
            g_gpu.query = nullptr;
            g_gpu.failed = true;
            Wh_Log(L"GPU: PdhOpenQuery failed");
            return;
        }
        // English counter name: works on every system language.
        if (PdhAddEnglishCounterW(g_gpu.query,
                                  L"\\GPU Engine(*)\\Utilization Percentage",
                                  0, &g_gpu.counter) != ERROR_SUCCESS) {
            Wh_Log(L"GPU: counters not available");
            CloseGpuSampler();
            g_gpu.failed = true;
            return;
        }
    }

    if (PdhCollectQueryData(g_gpu.query) != ERROR_SUCCESS) {
        return;
    }
    g_gpu.collectCount++;
    g_gpu.usage.clear();

    // A rate counter needs two collections.
    if (g_gpu.collectCount < 2) {
        return;
    }

    DWORD bufferSize = 0;
    DWORD itemCount = 0;
    PDH_STATUS status = PdhGetFormattedCounterArrayW(
        g_gpu.counter, PDH_FMT_DOUBLE, &bufferSize, &itemCount, nullptr);
    if (status != (PDH_STATUS)PDH_MORE_DATA || !bufferSize) {
        return;
    }

    std::vector<BYTE> buffer(bufferSize);
    auto* items = (PDH_FMT_COUNTERVALUE_ITEM_W*)buffer.data();
    if (PdhGetFormattedCounterArrayW(g_gpu.counter, PDH_FMT_DOUBLE,
                                     &bufferSize, &itemCount,
                                     items) != ERROR_SUCCESS) {
        return;
    }

    for (DWORD i = 0; i < itemCount; i++) {
        const auto& item = items[i];
        if (item.FmtValue.CStatus != PDH_CSTATUS_VALID_DATA &&
            item.FmtValue.CStatus != PDH_CSTATUS_NEW_DATA) {
            continue;
        }

        // e.g. "pid_1234_luid_0x00000000_0x0000D1A5_phys_0_eng_0_engtype_3D"
        PCWSTR name = item.szName;
        if (!name || wcsncmp(name, L"pid_", 4) != 0) {
            continue;
        }
        DWORD pid = wcstoul(name + 4, nullptr, 10);
        PCWSTR engine = wcsstr(name, L"_luid_");
        if (!pid || !engine) {
            continue;
        }

        g_gpu.usage[pid][engine] += item.FmtValue.doubleValue;
    }
}

// GPU usage of a group of processes like Task Manager: the busiest engine.
// Empty while not measured yet.
std::optional<double> GetGpuUsage(const std::vector<DWORD>& pids) {
    if (g_gpu.failed || g_gpu.collectCount < 2) {
        return std::nullopt;
    }

    std::unordered_map<std::wstring, double> perEngine;
    for (DWORD pid : pids) {
        auto it = g_gpu.usage.find(pid);
        if (it == g_gpu.usage.end()) {
            continue;
        }
        for (const auto& [engine, value] : it->second) {
            perEngine[engine] += value;
        }
    }

    double result = 0;
    for (const auto& [engine, value] : perEngine) {
        result = std::max(result, value);
    }
    return std::min(result, 100.0);
}

std::wstring BuildStatsText(HWND hWnd, const Settings& settings) {
    if (!hWnd || !IsWindow(hWnd)) {
        return {};
    }

    DWORD rootPid = GetRealProcessId(hWnd);
    if (!rootPid) {
        return {};
    }

    std::wstring rootPath = GetProcessImagePath(rootPid);

    // Explorer is the parent of almost everything started from the desktop:
    // never add its children.
    bool isExplorer =
        _wcsicmp(PathFindFileNameW(rootPath.c_str()), L"explorer.exe") == 0;
    std::vector<DWORD> pids =
        GetProcessTree(rootPid, settings.includeChildren && !isExplorer);

    ULONGLONG memory = 0;
    double cpuPercent = 0;
    bool cpuReady = false;
    int openedCount = 0;
    ULONGLONG now = GetWallTime();

    for (DWORD pid : pids) {
        HANDLE process =
            OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION, FALSE, pid);
        if (!process) {
            continue;
        }
        openedCount++;

        if (settings.showRam) {
            ProcessMemoryCountersEx2 counters{};
            counters.cb = sizeof(counters);
            PROCESS_MEMORY_COUNTERS_EX countersEx{};
            countersEx.cb = sizeof(countersEx);
            if (settings.privateBytes) {
                // Private bytes (commit charge), like System Informer.
                if (GetProcessMemoryInfo(process,
                                         (PROCESS_MEMORY_COUNTERS*)&countersEx,
                                         sizeof(countersEx))) {
                    memory += countersEx.PrivateUsage;
                }
            } else if (GetProcessMemoryInfo(
                           process, (PROCESS_MEMORY_COUNTERS*)&counters,
                           sizeof(counters)) &&
                       counters.PrivateWorkingSetSize) {
                // Private working set, like Task Manager.
                memory += counters.PrivateWorkingSetSize;
            } else {
                PROCESS_MEMORY_COUNTERS basic{};
                basic.cb = sizeof(basic);
                if (GetProcessMemoryInfo(process, &basic, sizeof(basic))) {
                    memory += basic.WorkingSetSize;
                }
            }
        }

        if (settings.showCpu) {
            FILETIME creation, exit, kernel, user;
            if (GetProcessTimes(process, &creation, &exit, &kernel, &user)) {
                ULONGLONG creationTime = FileTimeToULL(creation);
                ULONGLONG cpuTime =
                    FileTimeToULL(kernel) + FileTimeToULL(user);

                if (auto percent =
                        SampleCpuUsage(pid, creationTime, cpuTime, now)) {
                    cpuPercent += *percent;
                    cpuReady = true;
                }
            }
        }

        CloseHandle(process);
    }

    // Drop stale samples (closed processes).
    std::erase_if(g_cpuSamples, [now](const auto& item) {
        return now - item.second.wallTime > 60ULL * 10000000ULL;
    });

    std::wstring result;
    auto append = [&](const std::wstring& part) {
        if (part.empty()) {
            return;
        }
        if (!result.empty()) {
            result += L" · ";
        }
        result += part;
    };

    // Processes that can't be opened (e.g. protected ones): show nothing
    // rather than misleading values.
    if (openedCount > 0) {
        std::wstring ramPart;
        if (settings.showRam && memory) {
            std::wstring sizePart;
            WCHAR sizeText[64];
            if (StrFormatByteSizeW((LONGLONG)memory, sizeText,
                                   ARRAYSIZE(sizeText))) {
                sizePart = sizeText;
            }

            // Share of the RAM installed in the system.
            std::wstring percentPart;
            MEMORYSTATUSEX memoryStatus{sizeof(memoryStatus)};
            if (settings.ramFormat != 0 && GlobalMemoryStatusEx(&memoryStatus) &&
                memoryStatus.ullTotalPhys) {
                percentPart = FormatPercent((double)memory * 100.0 /
                                            (double)memoryStatus.ullTotalPhys);
            }

            std::wstring value;
            if (settings.ramFormat == 1 && !percentPart.empty()) {
                value = percentPart;
            } else if (settings.ramFormat == 2 && !percentPart.empty()) {
                value = sizePart + L" (" + percentPart + L")";
            } else {
                value = sizePart;
            }
            if (!value.empty()) {
                ramPart = L"RAM: " + value;
            }
        }

        std::wstring gpuPart;
        if (settings.showGpu) {
            auto gpu = GetGpuUsage(pids);
            gpuPart = L"GPU: " + (gpu ? FormatPercent(*gpu) : std::wstring(L"N/A"));
        }

        std::wstring cpuPart;
        if (settings.showCpu) {
            // "N/A" until two samples are available: wider than an ellipsis,
            // so the line moves less when the value appears.
            cpuPart = L"CPU: " + (cpuReady ? FormatPercent(cpuPercent)
                                           : std::wstring(L"N/A"));
        }

        if (settings.ramFirst) {
            append(ramPart);
            append(cpuPart);
        } else {
            append(cpuPart);
            append(ramPart);
        }
        append(gpuPart);
    }

    if (settings.showVersion && !rootPath.empty()) {
        std::wstring version = GetFileVersionString(rootPath);
        if (!version.empty()) {
            append(L"v" + version);
        }
    }

    if (settings.showProcessCount && openedCount > 1 &&
        (settings.showRam || settings.showCpu || settings.showGpu)) {
        append(std::to_wstring(openedCount) + L" processes");
    }

    return result;
}

// ===========================================================================
// Worker thread: computes the statistics for the windows whose thumbnails are
// visible. The UI thread only posts requests and reads the results.
// ===========================================================================

struct StatsEntry {
    ULONGLONG lastRequestTick = 0;
    bool ready = false;
    int computeCount = 0;
    std::wstring text;
};

std::mutex g_statsMutex;
std::condition_variable g_statsCondition;
std::unordered_map<HWND, StatsEntry> g_statsEntries;
bool g_statsStop = false;
bool g_statsNewRequest = false;
std::vector<HWND> g_launchRequests;  // Windows whose line was clicked.
[[clang::no_destroy]] std::optional<std::thread> g_statsThread;

// Number of thumbnail timers currently running (diagnostics).
std::atomic<int> g_activeTimers;

constexpr ULONGLONG kRequestTimeoutMs = 3000;
constexpr ULONGLONG kEntryLifetimeMs = 5 * 60 * 1000;

// Called from the UI thread. Returns the latest text, if any.
std::optional<std::wstring> RequestStats(HWND hWnd) {
    std::optional<std::wstring> result;
    bool notify = false;
    {
        std::lock_guard<std::mutex> lock(g_statsMutex);
        auto& entry = g_statsEntries[hWnd];
        ULONGLONG now = GetTickCount64();
        // New, or the thumbnail was closed for a while: compute at once. The
        // last known text is still returned meanwhile.
        notify = entry.lastRequestTick == 0 ||
                 now - entry.lastRequestTick > kRequestTimeoutMs;
        if (notify) {
            entry.computeCount = 0;
        }
        entry.lastRequestTick = now;
        if (entry.ready) {
            result = entry.text;
        }
        if (notify) {
            g_statsNewRequest = true;
        }
    }

    if (notify) {
        g_statsCondition.notify_one();
    }

    return result;
}

// ===========================================================================
// Click on the line: open a process manager (worker thread)
// ===========================================================================

std::wstring FindProcessExplorer(const Settings& settings) {
    if (!settings.processExplorerPath.empty()) {
        WCHAR expanded[MAX_PATH * 2];
        if (ExpandEnvironmentStringsW(settings.processExplorerPath.c_str(),
                                      expanded, ARRAYSIZE(expanded)) &&
            GetFileAttributesW(expanded) != INVALID_FILE_ATTRIBUTES) {
            return expanded;
        }
        Wh_Log(L"Process Explorer not found at the configured path");
    }

    for (PCWSTR fileName : {L"procexp64.exe", L"procexp.exe"}) {
        // PATH (includes the WindowsApps alias of the Microsoft Store
        // version).
        WCHAR path[MAX_PATH * 2];
        if (SearchPathW(nullptr, fileName, nullptr, ARRAYSIZE(path), path,
                        nullptr)) {
            return path;
        }

        // Registered applications.
        std::wstring key =
            std::wstring(L"Software\\Microsoft\\Windows\\CurrentVersion\\App "
                         L"Paths\\") +
            fileName;
        for (HKEY root : {HKEY_CURRENT_USER, HKEY_LOCAL_MACHINE}) {
            DWORD size = sizeof(path);
            if (RegGetValueW(root, key.c_str(), nullptr, RRF_RT_REG_SZ,
                             nullptr, path, &size) == ERROR_SUCCESS &&
                GetFileAttributesW(path) != INVALID_FILE_ATTRIBUTES) {
                return path;
            }
        }
    }

    return {};
}

bool LaunchProgram(const std::wstring& file, const std::wstring& parameters) {
    SHELLEXECUTEINFOW info{sizeof(info)};
    info.fMask = SEE_MASK_NOASYNC | SEE_MASK_FLAG_NO_UI;
    info.lpFile = file.c_str();
    info.lpParameters = parameters.empty() ? nullptr : parameters.c_str();
    info.nShow = SW_SHOWNORMAL;

    // ShellExecuteEx needs COM, only initialized around the call.
    HRESULT hrCoInit = CoInitializeEx(
        nullptr, COINIT_APARTMENTTHREADED | COINIT_DISABLE_OLE1DDE);

    bool succeeded = ShellExecuteExW(&info);
    DWORD error = succeeded ? 0 : GetLastError();

    if (SUCCEEDED(hrCoInit)) {
        CoUninitialize();
    }

    if (!succeeded) {
        Wh_Log(L"Couldn't start %s: %u", file.c_str(), error);
        return false;
    }
    return true;
}

void OpenProcessManager(HWND hWnd, const Settings& settings) {
    if (settings.clickAction == ClickAction::none || !IsWindow(hWnd)) {
        return;
    }

    DWORD pid = GetRealProcessId(hWnd);

    if (settings.clickAction != ClickAction::taskManager && pid) {
        std::wstring processExplorer = FindProcessExplorer(settings);
        if (!processExplorer.empty()) {
            if (LaunchProgram(processExplorer,
                              L"/s:" + std::to_wstring(pid))) {
                return;
            }
        } else if (settings.clickAction == ClickAction::processExplorer) {
            Wh_Log(L"Process Explorer not found, opening Task Manager");
        }
    }

    LaunchProgram(L"taskmgr.exe", L"");
}

void RefreshAccentColor();

void StatsThreadProc() {

    ULONGLONG lastDiagnosticsTick = 0;
    ULONGLONG lastAccentTick = GetTickCount64();
    g_dbgStatsThreadId = GetCurrentThreadId();
    Wh_Log(L"[DBG] Stats thread %u started", GetCurrentThreadId());

    std::unique_lock<std::mutex> lock(g_statsMutex);
    while (!g_statsStop) {
        ULONGLONG now = GetTickCount64();
        ULONGLONG dbgPassStart = DbgNowMs();

        std::vector<HWND> windows;
        std::erase_if(g_statsEntries, [now](const auto& item) {
            // Kept for a while after the thumbnail closes, so that it shows
            // the last values at once when it opens again.
            return now - item.second.lastRequestTick > kEntryLifetimeMs;
        });
        for (const auto& [hWnd, entry] : g_statsEntries) {
            if (now - entry.lastRequestTick <= kRequestTimeoutMs) {
                windows.push_back(hWnd);
            }
        }
        g_statsNewRequest = false;

        std::vector<HWND> launchRequests;
        launchRequests.swap(g_launchRequests);

        auto settings = GetSettings();

        lock.unlock();

        for (HWND hWnd : launchRequests) {
            try {
                OpenProcessManager(hWnd, *settings);
            } catch (...) {
            }
        }

        // GPU usage: collected once per pass, shared by all the windows.
        if (settings->showGpu && !windows.empty()) {
            DbgScope dbgScope(L"Stats thread: SampleGpu", 200);
            SampleGpu();
        } else if (!settings->showGpu && g_gpu.query) {
            CloseGpuSampler();
        }

        std::vector<std::pair<HWND, std::wstring>> results;
        for (HWND hWnd : windows) {
            try {
                ULONGLONG dbgStart = DbgNowMs();
                results.push_back({hWnd, BuildStatsText(hWnd, *settings)});
                ULONGLONG dbgElapsed = DbgNowMs() - dbgStart;
                if (dbgElapsed >= 200) {
                    DWORD pid = 0;
                    GetWindowThreadProcessId(hWnd, &pid);
                    Wh_Log(L"[DBG][SLOW] Stats thread: BuildStatsText for "
                           L"window %p (pid %u) took %llu ms%s",
                           hWnd, pid, dbgElapsed, DbgSinceWake().c_str());
                }
            } catch (...) {
                results.push_back({hWnd, std::wstring()});
            }
        }

        if (now - lastAccentTick >= 2000) {
            DbgScope dbgScope(L"Stats thread: RefreshAccentColor", 100);
            RefreshAccentColor();
            lastAccentTick = now;
        }

        if (now - lastDiagnosticsTick >= 60000) {
            Wh_Log(L"Active thumbnail timers: %d, tracked windows: %d",
                   g_activeTimers.load(), (int)windows.size());
            lastDiagnosticsTick = now;
        }

        {
            ULONGLONG dbgElapsed = DbgNowMs() - dbgPassStart;
            if (dbgElapsed >= 500) {
                Wh_Log(L"[DBG][SLOW] Stats thread: pass with %d windows "
                       L"took %llu ms%s",
                       (int)windows.size(), dbgElapsed,
                       DbgSinceWake().c_str());
            }
        }

        ULONGLONG dbgLockStart = DbgNowMs();
        lock.lock();
        if (DbgNowMs() - dbgLockStart >= 100) {
            Wh_Log(L"[DBG][SLOW] Stats thread: waited %llu ms for the lock",
                   DbgNowMs() - dbgLockStart);
        }

        bool quickSecondPass = false;
        for (auto& [hWnd, text] : results) {
            auto it = g_statsEntries.find(hWnd);
            if (it != g_statsEntries.end()) {
                it->second.text = std::move(text);
                it->second.ready = true;
                // The first pass can't know the CPU usage yet (it needs two
                // samples): take the second one soon.
                if (++it->second.computeCount == 1) {
                    quickSecondPass = true;
                }
            }
        }

        int interval = quickSecondPass ? 250 : settings->updateInterval;
        g_statsCondition.wait_for(lock, std::chrono::milliseconds(interval),
                                  [] { return g_statsStop || g_statsNewRequest; });
    }

    lock.unlock();
    CloseGpuSampler();
}

// Called from the UI thread.
void RequestLaunch(HWND hWnd) {
    DbgScope dbgScope(L"RequestLaunch");
    {
        std::lock_guard<std::mutex> lock(g_statsMutex);
        g_launchRequests.push_back(hWnd);
        g_statsNewRequest = true;
    }
    g_statsCondition.notify_one();
}

void StartStatsThread() {
    {
        std::lock_guard<std::mutex> lock(g_statsMutex);
        g_statsStop = false;
    }
    g_statsThread.emplace(StatsThreadProc);
}

void StopStatsThread() {
    {
        std::lock_guard<std::mutex> lock(g_statsMutex);
        g_statsStop = true;
    }
    g_statsCondition.notify_all();
    if (g_statsThread) {
        g_statsThread->join();
        g_statsThread.reset();
    }
}

// ===========================================================================
// Windows accent color
// ===========================================================================

// Read from the registry on the stats thread, never on a taskbar UI thread:
// UISettings can block for seconds (e.g. while the system resumes from
// sleep), and a blocked taskbar thread freezes File Explorer and the desktop.
// Packed as 0xAARRGGBB; 0 means not read yet.
std::atomic<uint32_t> g_accentColor{0};

uint32_t ReadAccentColorFromRegistry() {
    // AccentPalette: 8 RGBA entries, the 4th is the accent color itself.
    BYTE palette[32];
    DWORD size = sizeof(palette);
    if (RegGetValueW(HKEY_CURRENT_USER,
                     L"Software\\Microsoft\\Windows\\CurrentVersion\\"
                     L"Explorer\\Accent",
                     L"AccentPalette", RRF_RT_REG_BINARY, nullptr, palette,
                     &size) == ERROR_SUCCESS &&
        size >= 16) {
        return 0xFF000000 | (palette[12] << 16) | (palette[13] << 8) |
               palette[14];
    }

    // Fallback: DWM's accent color, 0xAABBGGRR.
    DWORD value = 0;
    size = sizeof(value);
    if (RegGetValueW(HKEY_CURRENT_USER, L"Software\\Microsoft\\Windows\\DWM",
                     L"AccentColor", RRF_RT_REG_DWORD, nullptr, &value,
                     &size) == ERROR_SUCCESS) {
        return 0xFF000000 | ((value & 0xFF) << 16) | (value & 0xFF00) |
               ((value >> 16) & 0xFF);
    }

    return 0xFF0078D4;  // Windows' default blue.
}

// Stats thread (and Wh_ModInit). Restyles the views only if it changed.
void RefreshAccentColor() {
    uint32_t color = ReadAccentColorFromRegistry();
    uint32_t previous = g_accentColor.exchange(color);
    if (previous != color) {
        Wh_Log(L"[DBG] Accent color %08X -> %08X: restyling all views%s",
               previous, color, DbgSinceWake().c_str());
        g_styleGeneration++;
    }
}

// UI threads: only the cached value, no system call.
std::optional<Color> GetAccentColor() {
    uint32_t color = g_accentColor;
    if (!color) {
        return std::nullopt;
    }
    return Color{0xFF, (uint8_t)(color >> 16), (uint8_t)(color >> 8),
                 (uint8_t)color};
}

// ===========================================================================
// XAML injection (UI threads)
// ===========================================================================

struct ViewState {
    winrt::weak_ref<FrameworkElement> element;
    DWORD threadId = 0;  // The UI thread owning the view.

    // Injected elements.
    winrt::weak_ref<Controls::Grid> grid;
    Controls::Border border{nullptr};
    Controls::TextBlock textBlock{nullptr};
    std::vector<Controls::RowDefinition> addedRows;
    Position injectedPosition = Position::overlay;

    // Title moved to the bottom: what's needed to restore the original layout.
    bool titleMoved = false;
    bool injectedTitleAtBottom = false;

    // Close button always visible: the visual state setters/animations that
    // hide it, removed from their collections (restored on cleanup).
    bool injectedCloseButtonAlways = false;
    Controls::Button closeButton{nullptr};
    std::vector<std::pair<SetterBaseCollection, SetterBase>> removedSetters;
    std::vector<std::pair<Media::Animation::TimelineCollection,
                          Media::Animation::Timeline>>
        removedTimelines;
    std::vector<Controls::RowDefinition> originalRowOrder;
    struct MovedChild {
        FrameworkElement element{nullptr};
        int32_t row;
        int32_t rowSpan;
    };
    std::vector<MovedChild> movedChildren;
    int injectedTopSpacing = 0;
    bool injectedTitleSeparator = false;
    Controls::Border separator{nullptr};
    std::vector<std::pair<FrameworkElement, Thickness>> adjustedMargins;

    DispatcherTimer timer{nullptr};
    bool timerRunning = false;
    int timerInterval = 0;
    int styleGeneration = 0;
    bool fastPolling = false;  // Waiting for the first result.
    // The view can be reused for another window (e.g. with the thumbnail
    // animations of newer Windows builds): watch for a while after a change.
    HWND lastWindow = nullptr;
    ULONGLONG watchUntilTick = 0;
    bool wasShown = false;
    double widenedMinWidth = 0;  // MinWidth set on the thumbnail, if any.

    winrt::event_token loadedToken{};
    winrt::event_token unloadedToken{};
    winrt::event_token dataContextChangedToken{};
    winrt::event_token layoutUpdatedToken{};
    winrt::event_token tickToken{};
    winrt::event_token tappedToken{};
    winrt::event_token pointerPressedToken{};
    winrt::event_token pointerReleasedToken{};
};

std::mutex g_viewStatesMutex;
// Holds strong XAML references: not destroyed at process exit, released on
// the owning UI threads in Wh_ModUninit.
[[clang::no_destroy]] std::optional<std::vector<std::shared_ptr<ViewState>>>
    g_viewStates{std::in_place};

// Breadth-first search in the visual tree, limited depth.
DependencyObject FindDescendant(
    DependencyObject root,
    int maxDepth,
    const std::function<bool(DependencyObject const&)>& predicate) {
    std::vector<std::pair<DependencyObject, int>> queue{{root, 0}};
    for (size_t i = 0; i < queue.size(); i++) {
        auto [node, depth] = queue[i];
        if (i > 0 && predicate(node)) {
            return node;
        }
        if (depth >= maxDepth) {
            continue;
        }
        int count = Media::VisualTreeHelper::GetChildrenCount(node);
        for (int c = 0; c < count; c++) {
            queue.push_back(
                {Media::VisualTreeHelper::GetChild(node, c), depth + 1});
        }
    }
    return nullptr;
}

Controls::Grid FindRootGrid(FrameworkElement element) {
    auto found = FindDescendant(element, 3, [](DependencyObject const& o) {
        return (bool)o.try_as<Controls::Grid>();
    });
    return found ? found.as<Controls::Grid>() : nullptr;
}

// True if the element is actually on screen (not collapsed, not in a hidden
// flyout).
// Never throws: the view may be in the middle of being torn down (e.g. when
// windows close), and some XAML calls then fail.
bool IsElementShown(FrameworkElement const& element) {
    try {
        if (!element.IsLoaded() || element.ActualWidth() <= 0 ||
            element.ActualHeight() <= 0) {
            return false;
        }

        DependencyObject current = element;
        for (int i = 0; i < 64 && current; i++) {
            if (auto uiElement = current.try_as<UIElement>()) {
                if (uiElement.Visibility() == Visibility::Collapsed ||
                    uiElement.Opacity() <= 0) {
                    return false;
                }
            }
            current = Media::VisualTreeHelper::GetParent(current);
        }

        return true;
    } catch (...) {
        return false;
    }
}

void ApplyStyle(ViewState& state, const Settings& settings) {
    auto& border = state.border;
    auto& textBlock = state.textBlock;
    if (!border || !textBlock) {
        return;
    }

    textBlock.FontSize(settings.fontSize);

    // A line that barely fits would otherwise wrap and unwrap as the values
    // change, making the line jump between one and two rows.
    if (settings.singleLine) {
        textBlock.TextWrapping(TextWrapping::NoWrap);
        textBlock.TextTrimming(TextTrimming::CharacterEllipsis);
    } else {
        textBlock.TextWrapping(TextWrapping::Wrap);
        textBlock.TextTrimming(TextTrimming::None);
    }

    // Reset what a previous style may have set.
    border.ClearValue(Controls::Border::BackgroundProperty());
    textBlock.ClearValue(Controls::TextBlock::ForegroundProperty());
    textBlock.Opacity(1.0);

    // Background.
    std::optional<Color> background;
    if (settings.background == BackgroundMode::accent) {
        background = GetAccentColor();
    } else if (settings.background == BackgroundMode::custom) {
        background = settings.backgroundColor;
    }
    bool clickable = settings.clickAction != ClickAction::none;
    border.IsHitTestVisible(clickable);

    if (background) {
        background->A = (uint8_t)(255 * settings.backgroundOpacity / 100);
        border.Background(Media::SolidColorBrush(*background));
    } else if (clickable) {
        // Without a background only the text would receive clicks.
        border.Background(
            Media::SolidColorBrush(ColorHelper::FromArgb(0, 0, 0, 0)));
    }

    // Text color.
    switch (settings.textColor) {
        case TextColorMode::white:
            textBlock.Foreground(
                Media::SolidColorBrush(ColorHelper::FromArgb(255, 255, 255, 255)));
            break;
        case TextColorMode::black:
            textBlock.Foreground(
                Media::SolidColorBrush(ColorHelper::FromArgb(255, 0, 0, 0)));
            break;
        case TextColorMode::custom:
            textBlock.Foreground(
                Media::SolidColorBrush(settings.textCustomColor));
            break;
        case TextColorMode::automatic:
            if (background && background->A >= 128) {
                // Readable on the chosen background.
                double luminance = 0.299 * background->R +
                                   0.587 * background->G +
                                   0.114 * background->B;
                uint8_t c = luminance > 150 ? 0 : 255;
                textBlock.Foreground(
                    Media::SolidColorBrush(ColorHelper::FromArgb(255, c, c, c)));
            } else {
                // Same color as the thumbnail title, which follows the theme.
                textBlock.Opacity(0.85);
            }
            break;
    }

    // Separator above the title: the color of the line background, or of the
    // text when the line has no background.
    if (state.separator) {
        std::optional<Color> separatorColor = background;
        if (!separatorColor || separatorColor->A == 0) {
            switch (settings.textColor) {
                case TextColorMode::white:
                    separatorColor = ColorHelper::FromArgb(255, 255, 255, 255);
                    break;
                case TextColorMode::black:
                    separatorColor = ColorHelper::FromArgb(255, 0, 0, 0);
                    break;
                case TextColorMode::custom:
                    separatorColor = settings.textCustomColor;
                    break;
                case TextColorMode::automatic:
                    // Neutral gray, visible on light and dark themes.
                    separatorColor = ColorHelper::FromArgb(255, 128, 128, 128);
                    break;
            }
            separatorColor->A = 0x99;
        }
        state.separator.Background(Media::SolidColorBrush(*separatorColor));
    }
}

// Logs the structure of the thumbnail grid once (diagnostics for the
// "title at the bottom" option).
void LogGridStructure(Controls::Grid const& grid) {
    static std::atomic<bool> logged;
    if (logged.exchange(true)) {
        return;
    }

    auto rows = grid.RowDefinitions();
    std::wstring text = L"Thumbnail grid rows:";
    for (uint32_t i = 0; i < rows.Size(); i++) {
        auto height = rows.GetAt(i).Height();
        WCHAR buf[64];
        swprintf_s(buf, L" [%u: %s %.0f]", i,
                   height.GridUnitType == GridUnitType::Auto   ? L"auto"
                   : height.GridUnitType == GridUnitType::Star ? L"star"
                                                               : L"px",
                   height.Value);
        text += buf;
    }
    Wh_Log(L"%s", text.c_str());

    for (const auto& child : grid.Children()) {
        auto fe = child.try_as<FrameworkElement>();
        if (!fe) {
            continue;
        }
        Wh_Log(L"  child %s #%s row=%d span=%d",
               winrt::get_class_name(fe).c_str(), fe.Name().c_str(),
               Controls::Grid::GetRow(fe), Controls::Grid::GetRowSpan(fe));
    }
}

// Moves the row with the window name and the close button to the bottom of
// the grid, after the image (and after the statistics row, if any).
bool MoveTitleToBottom(ViewState& state, Controls::Grid const& grid) {
    auto rows = grid.RowDefinitions();
    int32_t rowCount = (int32_t)rows.Size();
    if (rowCount < 2) {
        Wh_Log(L"Title at the bottom: the grid has %d rows, not supported",
               rowCount);
        return false;
    }

    // The direct child of the grid that contains the window name.
    auto title = FindDescendant(grid, 4, [](DependencyObject const& o) {
        auto tb = o.try_as<Controls::TextBlock>();
        return tb && tb.Name() == L"DisplayNameTextBlock";
    });
    DependencyObject titleChild = title;
    while (titleChild) {
        auto parent = Media::VisualTreeHelper::GetParent(titleChild);
        if (!parent || parent == grid) {
            break;
        }
        titleChild = parent;
    }
    auto titleElement =
        titleChild ? titleChild.try_as<FrameworkElement>() : nullptr;
    if (!titleElement ||
        Media::VisualTreeHelper::GetParent(titleElement) != grid) {
        Wh_Log(L"Title at the bottom: window name not found");
        return false;
    }

    int32_t titleRow = Controls::Grid::GetRow(titleElement);
    if (titleRow < 0 || titleRow >= rowCount) {
        return false;
    }

    // New order: the other rows (image, statistics) keep their order, the
    // title row goes last.
    std::vector<Controls::RowDefinition> originalOrder;
    std::vector<int32_t> newIndexOf(rowCount);
    int32_t next = 0;
    for (int32_t i = 0; i < rowCount; i++) {
        originalOrder.push_back(rows.GetAt(i));
        if (i != titleRow) {
            newIndexOf[i] = next++;
        }
    }
    newIndexOf[titleRow] = rowCount - 1;

    // Move the children first (their rows refer to the original order).
    std::vector<ViewState::MovedChild> movedChildren;
    for (const auto& child : grid.Children()) {
        auto fe = child.try_as<FrameworkElement>();
        if (!fe) {
            continue;
        }

        int32_t row = std::clamp(Controls::Grid::GetRow(fe), 0, rowCount - 1);
        int32_t span = std::max(Controls::Grid::GetRowSpan(fe), 1);
        int32_t last = std::min(row + span, rowCount) - 1;

        int32_t newRow;
        int32_t newSpan;
        if (fe == state.border && state.injectedPosition == Position::overlay) {
            // Over the image: all the rows except the title.
            newRow = 0;
            newSpan = std::max(rowCount - 1, 1);
        } else if (row == 0 && last == rowCount - 1) {
            // Spans everything (e.g. a background): unchanged.
            continue;
        } else {
            int32_t first = rowCount;
            int32_t end = -1;
            for (int32_t i = row; i <= last; i++) {
                first = std::min(first, newIndexOf[i]);
                end = std::max(end, newIndexOf[i]);
            }
            newRow = first;
            newSpan = end - first + 1;
        }

        if (newRow == row && newSpan == Controls::Grid::GetRowSpan(fe)) {
            continue;
        }

        movedChildren.push_back(
            {fe, Controls::Grid::GetRow(fe), Controls::Grid::GetRowSpan(fe)});
        Controls::Grid::SetRow(fe, newRow);
        Controls::Grid::SetRowSpan(fe, newSpan);
    }

    // Then reorder the row definitions.
    rows.Clear();
    for (int32_t i = 0; i < rowCount; i++) {
        if (i != titleRow) {
            rows.Append(originalOrder[i]);
        }
    }
    rows.Append(originalOrder[titleRow]);

    // The title row used to give some room at the top: without it the image
    // would touch the top edge of the thumbnail.
    int topSpacing = GetSettings()->topSpacing;
    std::vector<std::pair<FrameworkElement, Thickness>> adjustedMargins;
    if (topSpacing > 0) {
        for (const auto& child : grid.Children()) {
            auto fe = child.try_as<FrameworkElement>();
            if (!fe || fe == state.border ||
                Controls::Grid::GetRow(fe) != 0 ||
                Controls::Grid::GetRowSpan(fe) >= rowCount) {
                continue;  // Not in the first row, or a full-size background.
            }
            Thickness margin = fe.Margin();
            adjustedMargins.push_back({fe, margin});
            margin.Top += topSpacing;
            fe.Margin(margin);
        }
    }

    state.titleMoved = true;
    state.adjustedMargins = std::move(adjustedMargins);

    // Optional thin line at the top of the title row. Its color is set by
    // ApplyStyle.
    if (GetSettings()->titleSeparator) {
        Controls::Border separator;
        separator.Height(1);
        separator.VerticalAlignment(VerticalAlignment::Top);
        separator.HorizontalAlignment(HorizontalAlignment::Stretch);
        separator.Margin(ThicknessHelper::FromLengths(8, 0, 8, 0));
        separator.IsHitTestVisible(false);
        Controls::Grid::SetRow(separator, rowCount - 1);
        Controls::Grid::SetColumnSpan(separator, 100);
        grid.Children().Append(separator);
        state.separator = separator;
    }
    state.originalRowOrder = std::move(originalOrder);
    state.movedChildren = std::move(movedChildren);
    return true;
}

void RestoreTitle(ViewState& state, Controls::Grid const& grid) {
    if (!state.titleMoved) {
        return;
    }

    for (const auto& [fe, margin] : state.adjustedMargins) {
        fe.Margin(margin);
    }
    state.adjustedMargins.clear();

    if (state.separator) {
        uint32_t index;
        if (grid.Children().IndexOf(state.separator, index)) {
            grid.Children().RemoveAt(index);
        }
        state.separator = nullptr;
    }

    for (const auto& moved : state.movedChildren) {
        Controls::Grid::SetRow(moved.element, moved.row);
        Controls::Grid::SetRowSpan(moved.element, moved.rowSpan);
    }

    // Only if the rows are still the ones we reordered.
    auto rows = grid.RowDefinitions();
    if (grid && rows.Size() == state.originalRowOrder.size()) {
        rows.Clear();
        for (const auto& row : state.originalRowOrder) {
            rows.Append(row);
        }
    }

    state.titleMoved = false;
    state.originalRowOrder.clear();
    state.movedChildren.clear();
}

bool IsCloseButtonTarget(DependencyObject const& closeButton,
                         winrt::Windows::Foundation::IInspectable const& target) {
    if (!target) {
        return false;
    }
    if (auto obj = target.try_as<DependencyObject>()) {
        return obj == closeButton;
    }
    return winrt::unbox_value_or<winrt::hstring>(target, L"") ==
           L"CloseButton";
}

// Keeps the close button always visible, by removing from the visual states
// of the thumbnail what hides it (they are per-thumbnail instances).
void ForceCloseButtonVisible(ViewState& state, Controls::Grid const& grid) {
    auto found = FindDescendant(grid, 3, [](DependencyObject const& o) {
        auto button = o.try_as<Controls::Button>();
        return button && button.Name() == L"CloseButton";
    });
    auto closeButton = found ? found.try_as<Controls::Button>() : nullptr;
    if (!closeButton) {
        Wh_Log(L"Close button not found");
        return;
    }

    int removedSetters = 0, removedTimelines = 0, failed = 0;
    for (FrameworkElement owner : {grid.as<FrameworkElement>(),
                                   state.element.get()}) {
        if (!owner) {
            continue;
        }
        for (const auto& group : VisualStateManager::GetVisualStateGroups(owner)) {
            for (const auto& visualState : group.States()) {
                auto setters = visualState.Setters();
                for (int32_t i = (int32_t)setters.Size() - 1; i >= 0; i--) {
                    auto setter = setters.GetAt(i).try_as<Setter>();
                    if (!setter || !setter.Target() ||
                        !IsCloseButtonTarget(closeButton,
                                             setter.Target().Target())) {
                        continue;
                    }
                    try {
                        state.removedSetters.push_back({setters, setter});
                        setters.RemoveAt(i);
                        removedSetters++;
                    } catch (...) {
                        state.removedSetters.pop_back();
                        failed++;
                    }
                }

                auto storyboard = visualState.Storyboard();
                if (!storyboard) {
                    continue;
                }
                auto timelines = storyboard.Children();
                for (int32_t i = (int32_t)timelines.Size() - 1; i >= 0; i--) {
                    auto timeline = timelines.GetAt(i);
                    if (Media::Animation::Storyboard::GetTargetName(timeline) !=
                        L"CloseButton") {
                        continue;
                    }
                    try {
                        state.removedTimelines.push_back({timelines, timeline});
                        timelines.RemoveAt(i);
                        removedTimelines++;
                    } catch (...) {
                        state.removedTimelines.pop_back();
                        failed++;
                    }
                }
            }
        }
    }

    closeButton.Visibility(Visibility::Visible);
    closeButton.Opacity(1.0);
    state.closeButton = closeButton;

    static std::atomic<bool> logged;
    if (!logged.exchange(true)) {
        Wh_Log(L"Close button always visible: removed %d setters, %d "
               L"animations, %d failed",
               removedSetters, removedTimelines, failed);
    }
}

void RestoreCloseButton(ViewState& state) {
    for (auto it = state.removedSetters.rbegin();
         it != state.removedSetters.rend(); ++it) {
        try {
            it->first.Append(it->second);
        } catch (...) {
        }
    }
    for (auto it = state.removedTimelines.rbegin();
         it != state.removedTimelines.rend(); ++it) {
        try {
            it->first.Append(it->second);
        } catch (...) {
        }
    }
    if (state.closeButton) {
        try {
            state.closeButton.ClearValue(UIElement::VisibilityProperty());
            state.closeButton.ClearValue(UIElement::OpacityProperty());
        } catch (...) {
        }
    }
    state.removedSetters.clear();
    state.removedTimelines.clear();
    state.closeButton = nullptr;
}

// Removes exactly what was injected (the line and our own row definitions).
void RemoveInjected(ViewState& state) {
    if (state.border) {
        try {
            if (state.tappedToken) {
                state.border.Tapped(state.tappedToken);
            }
            if (state.pointerPressedToken) {
                state.border.PointerPressed(state.pointerPressedToken);
            }
            if (state.pointerReleasedToken) {
                state.border.PointerReleased(state.pointerReleasedToken);
            }
        } catch (...) {
        }
    }
    state.tappedToken = {};
    state.pointerPressedToken = {};
    state.pointerReleasedToken = {};

    if (auto grid = state.grid.get()) {
        try {
            RestoreTitle(state, grid);
            RestoreCloseButton(state);

            if (state.border) {
                uint32_t index;
                if (grid.Children().IndexOf(state.border, index)) {
                    grid.Children().RemoveAt(index);
                }
            }

            auto rows = grid.RowDefinitions();
            for (auto it = state.addedRows.rbegin();
                 it != state.addedRows.rend(); ++it) {
                uint32_t index;
                if (rows.IndexOf(*it, index)) {
                    rows.RemoveAt(index);
                }
            }
        } catch (...) {
            HRESULT hr = winrt::to_hresult();
            Wh_Log(L"RemoveInjected error %08X", hr);
        }
    }

    state.grid = nullptr;
    state.border = nullptr;
    state.textBlock = nullptr;
    state.addedRows.clear();
    state.titleMoved = false;
    state.originalRowOrder.clear();
    state.movedChildren.clear();
    state.removedSetters.clear();
    state.removedTimelines.clear();
    state.closeButton = nullptr;
    state.adjustedMargins.clear();
    state.separator = nullptr;
}

bool InjectStats(ViewState& state) {
    auto element = state.element.get();
    if (!element) {
        return false;
    }

    Controls::Grid grid = FindRootGrid(element);
    if (!grid) {
        return false;
    }

    Position position = GetSettings()->position;
    bool titleAtBottom = GetSettings()->titleAtBottom;
    int topSpacing = GetSettings()->topSpacing;
    bool titleSeparator = GetSettings()->titleSeparator;
    bool closeButtonAlways = GetSettings()->closeButtonAlways;

    if (state.border) {
        // Still in place? The template may have been applied again, with a
        // new grid, or the position setting may have changed.
        uint32_t index;
        if (state.grid.get() == grid && state.injectedPosition == position &&
            state.injectedTitleAtBottom == titleAtBottom &&
            state.injectedTopSpacing == topSpacing &&
            state.injectedTitleSeparator == titleSeparator &&
            state.injectedCloseButtonAlways == closeButtonAlways &&
            grid.Children().IndexOf(state.border, index)) {
            return true;
        }
        RemoveInjected(state);
    }

    // Leftover from a previous instance of the mod.
    auto children = grid.Children();
    for (uint32_t i = 0; i < children.Size(); i++) {
        auto fe = children.GetAt(i).try_as<FrameworkElement>();
        if (fe && fe.Name() == kStatsBorderName) {
            children.RemoveAt(i);
            break;
        }
    }

    Controls::TextBlock textBlock;
    textBlock.TextAlignment(TextAlignment::Center);

    Controls::Border border;
    border.Name(kStatsBorderName);
    border.Child(textBlock);
    border.IsHitTestVisible(false);  // Set by ApplyStyle.

    border.Padding(ThicknessHelper::FromLengths(6, 2, 6, 3));
    border.CornerRadius(CornerRadiusHelper::FromUniformRadius(4));
    border.HorizontalAlignment(HorizontalAlignment::Stretch);
    border.Visibility(Visibility::Collapsed);

    std::vector<Controls::RowDefinition> addedRows;
    auto rows = grid.RowDefinitions();
    if (position == Position::below) {
        // A new row under the image, inside the thumbnail.
        if (rows.Size() == 0) {
            // Without row definitions all the content is in an implicit
            // single row: make it explicit so that ours goes below it.
            Controls::RowDefinition starRow;
            starRow.Height(
                GridLengthHelper::FromValueAndType(1, GridUnitType::Star));
            rows.Append(starRow);
            addedRows.push_back(starRow);
        }
        Controls::RowDefinition autoRow;
        autoRow.Height(GridLengthHelper::Auto());
        rows.Append(autoRow);
        addedRows.push_back(autoRow);

        Controls::Grid::SetRow(border, (int32_t)rows.Size() - 1);
        border.Margin(ThicknessHelper::FromLengths(4, 2, 4, 4));
    } else {
        // Over the bottom of the image: span all the rows, aligned to the
        // bottom. The layout of the thumbnail is not changed.
        Controls::Grid::SetRow(border, 0);
        Controls::Grid::SetRowSpan(border,
                                   std::max<int32_t>(1, (int32_t)rows.Size()));
        border.VerticalAlignment(VerticalAlignment::Bottom);
        border.Margin(ThicknessHelper::FromLengths(6, 0, 6, 6));
    }
    Controls::Grid::SetColumnSpan(border, 100);

    grid.Children().Append(border);

    state.grid = winrt::make_weak(grid);
    state.border = border;
    state.textBlock = textBlock;
    state.addedRows = std::move(addedRows);
    state.injectedPosition = position;
    state.injectedTitleAtBottom = titleAtBottom;
    state.injectedTopSpacing = topSpacing;
    state.injectedTitleSeparator = titleSeparator;

    if (titleAtBottom) {
        LogGridStructure(grid);
        MoveTitleToBottom(state, grid);
    }

    state.injectedCloseButtonAlways = closeButtonAlways;
    if (closeButtonAlways) {
        ForceCloseButtonVisible(state, grid);
    }

    // Clicks on the line open a process manager instead of switching to the
    // window: the pointer events are marked as handled so that the thumbnail
    // ignores them. The work is done on the worker thread.
    winrt::weak_ref<FrameworkElement> weakElement = winrt::make_weak(element);
    state.pointerPressedToken =
        border.PointerPressed([](auto&&, Input::PointerRoutedEventArgs const& args) {
            args.Handled(true);
        });
    state.pointerReleasedToken =
        border.PointerReleased([](auto&&, Input::PointerRoutedEventArgs const& args) {
            args.Handled(true);
        });
    state.tappedToken = border.Tapped(
        [weakElement](auto&&, Input::TappedRoutedEventArgs const& args) {
            try {
                args.Handled(true);
                if (g_unloading) {
                    return;
                }
                if (auto element = weakElement.get()) {
                    if (HWND hWnd = GetWindowFromThumbnailView(element)) {
                        RequestLaunch(hWnd);
                    }
                }
            } catch (...) {
                HRESULT hr = winrt::to_hresult();
                Wh_Log(L"Click error %08X", hr);
            }
        });

    ApplyStyle(state, *GetSettings());
    state.styleGeneration = g_styleGeneration;

    return true;
}

void StopTimer(ViewState& state) {
    if (state.timer && state.timerRunning) {
        state.timer.Stop();
        state.timerRunning = false;
        g_activeTimers--;
    }
}

void ReleaseTimer(ViewState& state) {
    StopTimer(state);
    if (state.timer) {
        state.timer.Tick(state.tickToken);
        state.timer = nullptr;
    }
}

// Makes the thumbnail wide enough for the whole line ("Widen small
// thumbnails to fit the line"), or restores its original width.
void UpdateThumbnailWidth(ViewState& state,
                          FrameworkElement const& element,
                          const Settings& settings) {
    if (!settings.widenToFit || !state.textBlock) {
        if (state.widenedMinWidth > 0) {
            element.ClearValue(FrameworkElement::MinWidthProperty());
            state.widenedMinWidth = 0;
        }
        return;
    }

    auto text = state.textBlock.Text();
    if (text.empty()) {
        return;
    }

    // Measure the full line with a detached copy of the text block, so the
    // layout of the thumbnail isn't disturbed.
    Controls::TextBlock measure;
    measure.FontSize(state.textBlock.FontSize());
    measure.FontFamily(state.textBlock.FontFamily());
    measure.TextWrapping(TextWrapping::NoWrap);
    measure.Text(text);
    measure.Measure(winrt::Windows::Foundation::Size{
        std::numeric_limits<float>::infinity(),
        std::numeric_limits<float>::infinity()});

    // Text + padding of the line + its margins + some room for the
    // thumbnail's own padding.
    double required = measure.DesiredSize().Width + 12 + 12 + 16;

    // Only grow while the thumbnail is shown: shrinking at every value change
    // would make it jump.
    if (required > state.widenedMinWidth + 0.5) {
        element.MinWidth(required);
        state.widenedMinWidth = required;
    }
}

void UpdateView(const std::shared_ptr<ViewState>& state) {
    if (g_unloading) {
        return;
    }

    auto element = state->element.get();
    if (!element) {
        return;
    }

    auto settings = GetSettings();

    // The template may have been re-applied, or never injected yet.
    bool injected;
    {
        DbgScope dbgScope(L"UpdateView: InjectStats");
        injected = InjectStats(*state);
    }
    if (!injected) {
        return;
    }

    if (state->styleGeneration != g_styleGeneration) {
        state->styleGeneration = g_styleGeneration;
        DbgScope dbgScope(L"UpdateView: restyle");
        ApplyStyle(*state, *settings);
        // New font size or option turned off: measure again from scratch.
        if (state->widenedMinWidth > 0) {
            element.ClearValue(FrameworkElement::MinWidthProperty());
            state->widenedMinWidth = 0;
        }
        UpdateThumbnailWidth(*state, element, *settings);
    }

    // Until the first result arrives, poll quickly so that the line shows up
    // together with the thumbnail. Right after the thumbnail changed (shown,
    // or reused for another window), check often too.
    ULONGLONG nowTick = GetTickCount64();
    bool watching = nowTick < state->watchUntilTick;
    int interval = state->fastPolling ? 30
                   : watching         ? 50
                                      : std::max(settings->updateInterval, 250);
    if (state->timer && state->timerInterval != interval) {
        state->timer.Interval(std::chrono::milliseconds(interval));
        state->timerInterval = interval;
    }

    // Hidden thumbnail: nothing to compute.
    bool shown;
    {
        DbgScope dbgScope(L"UpdateView: IsElementShown");
        shown = IsElementShown(element);
    }
    if (!shown) {
        // Shown again later (possibly for another window): react at once.
        state->lastWindow = nullptr;
        state->wasShown = false;
        // Waiting for a result only matters while shown: the LayoutUpdated
        // handler reacts when the view becomes visible again.
        state->fastPolling = false;
        return;
    }
    state->wasShown = true;

    HWND hWnd;
    {
        DbgScope dbgScope(L"UpdateView: GetWindowFromThumbnailView");
        hWnd = GetWindowFromThumbnailView(element);
    }
    if (hWnd != state->lastWindow) {
        // New window for this view: don't keep showing the previous app's
        // values, and watch closely until the new ones arrive.
        state->lastWindow = hWnd;
        state->watchUntilTick = nowTick + 2000;
        if (state->timer && state->timerInterval != 30) {
            state->timer.Interval(std::chrono::milliseconds(30));
            state->timerInterval = 30;
        }
    }

    std::optional<std::wstring> text;
    if (hWnd) {
        DbgScope dbgScope(L"UpdateView: RequestStats");
        text = RequestStats(hWnd);
    } else {
        text = std::wstring();
    }

    bool waiting = !text.has_value();
    if (waiting != state->fastPolling) {
        state->fastPolling = waiting;
        int newInterval =
            waiting ? 30 : std::max(settings->updateInterval, 250);
        if (state->timer && state->timerInterval != newInterval) {
            state->timer.Interval(std::chrono::milliseconds(newInterval));
            state->timerInterval = newInterval;
        }
    }

    if (!text) {
        // Not computed yet. Hide the line if it still shows another window.
        if (nowTick < state->watchUntilTick) {
            state->border.Visibility(Visibility::Collapsed);
        }
        return;
    }

    DbgScope dbgScope(L"UpdateView: set text and width");
    state->textBlock.Text(*text);
    state->border.Visibility(text->empty() ? Visibility::Collapsed
                                           : Visibility::Visible);

    UpdateThumbnailWidth(*state, element, *settings);
}

// Makes the next tick come almost at once (it's the timer that updates the
// view, outside of any XAML event in progress).
void ScheduleQuickUpdate(ViewState& state) {
    if (state.timer && state.timerInterval != 30) {
        state.timer.Interval(std::chrono::milliseconds(30));
        state.timerInterval = 30;
    }
}

void StartTimer(const std::shared_ptr<ViewState>& state) {
    if (!state->timer) {
        DispatcherTimer timer;
        int interval = std::max(GetSettings()->updateInterval, 250);
        timer.Interval(std::chrono::milliseconds(interval));
        state->timerInterval = interval;

        std::weak_ptr<ViewState> weakState = state;
        state->tickToken =
            timer.Tick([weakState](auto const& sender, auto&&) {
                // Errors of the mod's own XAML calls are logged, not propagated.
                try {
                    auto s = weakState.lock();
                    if (!s || !s->element.get() || g_unloading) {
                        // The view is gone: a running timer would keep
                        // calling into this mod forever, stop it.
                        if (s) {
                            ReleaseTimer(*s);
                        } else if (auto timer = sender.template try_as<
                                                DispatcherTimer>()) {
                            timer.Stop();
                        }
                        return;
                    }

                    DbgScope dbgScope(L"Timer tick (UpdateView total)");
                    UpdateView(s);
                } catch (...) {
                    HRESULT hr = winrt::to_hresult();
                    Wh_Log(L"Tick error %08X", hr);
                }
            });
        state->timer = timer;
    }

    // The first update is done by the timer, right after the XAML event in
    // progress (Loaded, template applied): Taskbar.View.dll is only queried
    // from the timer, never in the middle of a XAML change.
    ScheduleQuickUpdate(*state);

    if (!state->timerRunning) {
        state->timer.Start();
        state->timerRunning = true;
        g_activeTimers++;
    }
}

// ===========================================================================
// Running code on a given UI thread (synchronously)
// ===========================================================================

HWND FindCurrentProcessTaskbarWnd() {
    HWND result = nullptr;
    EnumWindows(
        [](HWND hWnd, LPARAM lParam) -> BOOL {
            DWORD pid = 0;
            WCHAR className[32];
            if (GetWindowThreadProcessId(hWnd, &pid) &&
                pid == GetCurrentProcessId() &&
                GetClassNameW(hWnd, className, ARRAYSIZE(className)) &&
                _wcsicmp(className, L"Shell_TrayWnd") == 0) {
                *reinterpret_cast<HWND*>(lParam) = hWnd;
                return FALSE;
            }
            return TRUE;
        },
        reinterpret_cast<LPARAM>(&result));
    return result;
}

HWND GetTaskbarUiWnd() {
    HWND taskbarWnd = FindCurrentProcessTaskbarWnd();
    if (!taskbarWnd) {
        return nullptr;
    }

    return FindWindowExW(taskbarWnd, nullptr,
                         L"Windows.UI.Composition.DesktopWindowContentBridge",
                         nullptr);
}

// Any window of the given thread, to send it a message.
HWND FindThreadWindow(DWORD threadId) {
    if (GetWindowThreadProcessId(GetTaskbarUiWnd(), nullptr) == threadId) {
        return GetTaskbarUiWnd();
    }

    HWND result = nullptr;
    EnumThreadWindows(
        threadId,
        [](HWND hWnd, LPARAM lParam) -> BOOL {
            *reinterpret_cast<HWND*>(lParam) = hWnd;
            return FALSE;
        },
        reinterpret_cast<LPARAM>(&result));
    return result;
}

using RunFromWindowThreadProc_t = void (*)(void* param);

// Runs proc on the thread of hWnd and returns only after it has finished.
bool RunFromWindowThread(HWND hWnd,
                         RunFromWindowThreadProc_t proc,
                         void* procParam) {
    static const UINT runFromWindowThreadRegisteredMsg =
        RegisterWindowMessageW(L"Windhawk_RunFromWindowThread_" WH_MOD_ID);

    struct RUN_FROM_WINDOW_THREAD_PARAM {
        RunFromWindowThreadProc_t proc;
        void* procParam;
    };

    DWORD threadId = GetWindowThreadProcessId(hWnd, nullptr);
    if (threadId == 0) {
        return false;
    }

    if (threadId == GetCurrentThreadId()) {
        proc(procParam);
        return true;
    }

    HHOOK hook = SetWindowsHookExW(
        WH_CALLWNDPROC,
        [](int nCode, WPARAM wParam, LPARAM lParam) -> LRESULT {
            if (nCode == HC_ACTION) {
                const CWPSTRUCT* cwp = (const CWPSTRUCT*)lParam;
                if (cwp->message == runFromWindowThreadRegisteredMsg) {
                    auto* param = (RUN_FROM_WINDOW_THREAD_PARAM*)cwp->lParam;
                    param->proc(param->procParam);
                }
            }

            return CallNextHookEx(nullptr, nCode, wParam, lParam);
        },
        nullptr, threadId);
    if (!hook) {
        return false;
    }

    RUN_FROM_WINDOW_THREAD_PARAM param;
    param.proc = proc;
    param.procParam = procParam;
    SendMessageW(hWnd, runFromWindowThreadRegisteredMsg, 0, (LPARAM)&param);

    UnhookWindowsHookEx(hook);

    return true;
}

void SetupThumbnailView(FrameworkElement element) {
    std::shared_ptr<ViewState> state;

    {
        std::lock_guard<std::mutex> lock(g_viewStatesMutex);

        if (!g_viewStates) {
            return;
        }

        // Drop the states of destroyed views. Only the ones of this thread:
        // their XAML references must be released on their own thread. States
        // with a timer are kept until the timer is released (see the Tick
        // and Unloaded handlers).
        DWORD currentThreadId = GetCurrentThreadId();
        std::erase_if(*g_viewStates, [currentThreadId](const auto& s) {
            return s->threadId == currentThreadId && !s->element.get() &&
                   !s->timer;
        });

        for (const auto& s : *g_viewStates) {
            if (s->element.get() == element) {
                state = s;
                break;
            }
        }

        if (!state) {
            state = std::make_shared<ViewState>();
            state->element = winrt::make_weak(element);
            state->threadId = currentThreadId;
            g_viewStates->push_back(state);
        }
    }

    static std::atomic<bool> loggedThread;
    if (!loggedThread.exchange(true)) {
        Wh_Log(L"Thumbnail view thread: %u, taskbar UI thread: %u",
               GetCurrentThreadId(),
               GetWindowThreadProcessId(GetTaskbarUiWnd(), nullptr));
    }

    InjectStats(*state);

    if (!state->loadedToken) {
        std::weak_ptr<ViewState> weakState = state;
        state->loadedToken = element.Loaded([weakState](auto&&, auto&&) {
            auto s = weakState.lock();
            if (!s || g_unloading) {
                return;
            }
            try {
                DbgScope dbgScope(L"Loaded handler");
                StartTimer(s);
            } catch (...) {
                HRESULT hr = winrt::to_hresult();
                Wh_Log(L"Loaded error %08X", hr);
            }
        });
        // The view gets another window to show: update right away instead of
        // at the next tick.
        state->dataContextChangedToken =
            element.DataContextChanged([weakState](auto&&, auto&&) {
                try {
                    auto s = weakState.lock();
                    if (!s || g_unloading) {
                        return;
                    }
                    DbgScope dbgScope(L"DataContextChanged handler");
                    s->lastWindow = nullptr;
                    s->watchUntilTick = GetTickCount64() + 2000;
                    // Update at the next tick, after XAML has finished the
                    // change: Taskbar.View.dll can throw (an MSVC exception
                    // the mod can't catch) if queried in the middle of it.
                    ScheduleQuickUpdate(*s);
                } catch (...) {
                    HRESULT hr = winrt::to_hresult();
                    Wh_Log(L"DataContextChanged error %08X", hr);
                }
            });
        // A hidden view becoming visible (e.g. at the end of a thumbnail
        // animation) causes a layout pass: update right away instead of at
        // the next tick. Cheap while shown: only checked while hidden.
        state->layoutUpdatedToken =
            element.LayoutUpdated([weakState](auto&&, auto&&) {
                // Errors of the mod's own XAML calls are logged, not propagated.
                try {
                    auto s = weakState.lock();
                    if (!s || g_unloading || s->wasShown || !s->timerRunning) {
                        return;
                    }
                    DbgScope dbgScope(L"LayoutUpdated handler");
                    auto element = s->element.get();
                    if (!element || !IsElementShown(element)) {
                        return;
                    }
                    // Not synchronously, for the same reason as in
                    // DataContextChanged: let the layout pass finish first.
                    ScheduleQuickUpdate(*s);
                } catch (...) {
                    HRESULT hr = winrt::to_hresult();
                    Wh_Log(L"LayoutUpdated error %08X", hr);
                }
            });
        state->unloadedToken = element.Unloaded([weakState](auto&&, auto&&) {
            // Release (not just stop) the timer: a stopped timer never ticks,
            // so it could never notice that the view was destroyed. It's
            // created again on the next Loaded event.
            try {
                if (auto s = weakState.lock()) {
                    DbgScope dbgScope(L"Unloaded handler");
                    ReleaseTimer(*s);
                }
            } catch (...) {
                HRESULT hr = winrt::to_hresult();
                Wh_Log(L"Unloaded error %08X", hr);
            }
        });
    }

    if (element.IsLoaded()) {
        StartTimer(state);
    }
}

void CleanupViewState(const std::shared_ptr<ViewState>& state) {
    ReleaseTimer(*state);

    if (auto element = state->element.get()) {
        if (state->widenedMinWidth > 0) {
            element.ClearValue(FrameworkElement::MinWidthProperty());
            state->widenedMinWidth = 0;
        }
        if (state->loadedToken) {
            element.Loaded(state->loadedToken);
        }
        if (state->unloadedToken) {
            element.Unloaded(state->unloadedToken);
        }
        if (state->dataContextChangedToken) {
            element.DataContextChanged(state->dataContextChangedToken);
        }
        if (state->layoutUpdatedToken) {
            element.LayoutUpdated(state->layoutUpdatedToken);
        }
    }
    state->loadedToken = {};
    state->unloadedToken = {};
    state->dataContextChangedToken = {};
    state->layoutUpdatedToken = {};

    RemoveInjected(*state);
}

using TaskItemThumbnailView_OnApplyTemplate_t = void(WINAPI*)(void* pThis);
TaskItemThumbnailView_OnApplyTemplate_t
    TaskItemThumbnailView_OnApplyTemplate_Original;
void WINAPI TaskItemThumbnailView_OnApplyTemplate_Hook(void* pThis) {
    TaskItemThumbnailView_OnApplyTemplate_Original(pThis);

    if (g_unloading) {
        return;
    }

    // Same technique used by the "Taskbar Thumbnail Size" mod.
    IUnknown* unknownPtr = *((IUnknown**)pThis + 1);
    if (!unknownPtr) {
        return;
    }

    FrameworkElement element = nullptr;
    unknownPtr->QueryInterface(winrt::guid_of<FrameworkElement>(),
                               winrt::put_abi(element));
    if (!element) {
        return;
    }

    try {
        DbgScope dbgScope(L"OnApplyTemplate hook (SetupThumbnailView)");
        SetupThumbnailView(element);
    } catch (...) {
        HRESULT hr = winrt::to_hresult();
        Wh_Log(L"SetupThumbnailView error %08X", hr);
    }
}

// ===========================================================================
// Hooking
// ===========================================================================

bool HookTaskbarDllSymbols() {
    HMODULE module =
        LoadLibraryExW(L"taskbar.dll", nullptr, LOAD_LIBRARY_SEARCH_SYSTEM32);
    if (!module) {
        Wh_Log(L"Couldn't load taskbar.dll");
        return false;
    }

    WindhawkUtils::SYMBOL_HOOK taskbarDllHooks[] = {
        {
            {LR"(public: virtual struct HWND__ * __cdecl CWindowTaskItem::GetWindow(void))"},
            &CWindowTaskItem_GetWindow_Original,
        },
        {
            {LR"(public: virtual struct HWND__ * __cdecl CImmersiveTaskItem::GetWindow(void))"},
            &CImmersiveTaskItem_GetWindow_Original,
            nullptr,
            true,
        },
        {
            {LR"(const CImmersiveTaskItem::`vftable'{for `ITaskItem'})"},
            &CImmersiveTaskItem_vftable,
            nullptr,
            true,
        },
        {
            // Older variant.
            {LR"(public: __cdecl winrt::WindowsUdk::UI::Shell::implementation::TaskItemThumbnail::TaskItemThumbnail(struct winrt::WindowsUdk::UI::Shell::TaskItem const &,struct ITaskGroup *,struct ITaskItem *,struct ITaskListUI *,struct IWICImagingFactory *,struct ITaskListAcc *,bool))"},
            &TaskItemThumbnail_ctor_Original,
            TaskItemThumbnail_ctor_Hook,
            true,
        },
        {
            // Newer variant (10.0.26100.8328 and later).
            {LR"(public: __cdecl winrt::WindowsUdk::UI::Shell::implementation::TaskItemThumbnail::TaskItemThumbnail(struct winrt::WindowsUdk::UI::Shell::TaskItem const &,struct ITaskGroup *,struct ITaskItem *,struct ITaskListUI *,struct IWICImagingFactory *,bool))"},
            &TaskItemThumbnail_ctor2_Original,
            TaskItemThumbnail_ctor2_Hook,
            true,
        },
    };

    if (!WindhawkUtils::HookSymbols(module, taskbarDllHooks,
                                    ARRAYSIZE(taskbarDllHooks))) {
        Wh_Log(L"HookSymbols (taskbar.dll) failed");
        return false;
    }

    if (!TaskItemThumbnail_ctor_Original && !TaskItemThumbnail_ctor2_Original) {
        Wh_Log(L"No TaskItemThumbnail constructor found");
        return false;
    }

    return true;
}

bool HookTaskbarViewDllSymbols(HMODULE module) {
    // Taskbar.View.dll, ExplorerExtensions.dll
    WindhawkUtils::SYMBOL_HOOK symbolHooks[] = {
        {
            {LR"(public: void __cdecl winrt::Taskbar::implementation::TaskItemThumbnailView::OnApplyTemplate(void))"},
            &TaskItemThumbnailView_OnApplyTemplate_Original,
            TaskItemThumbnailView_OnApplyTemplate_Hook,
        },
        {
            {LR"(public: virtual int __cdecl winrt::impl::produce<struct winrt::Taskbar::implementation::TaskItemThumbnailViewModel,struct winrt::Taskbar::ITaskItemThumbnailViewModel>::get_TaskItemThumbnail(void * *))"},
            &TaskItemThumbnailViewModel_get_TaskItemThumbnail_Original,
        },
        {
            {LR"(public: virtual int __cdecl winrt::impl::produce<struct winrt::Taskbar::implementation::TaskItemThumbnailView,struct winrt::Taskbar::ITaskItemThumbnailView>::get_ThumbnailSource(void * *))"},
            &TaskItemThumbnailView_get_ThumbnailSource_Original,
            nullptr,
            true,
        },
        {
            {LR"(struct guid::guid const winrt::impl::guid_v<struct winrt::Taskbar::ITaskItemThumbnailView>)"},
            &g_viewIid,
            nullptr,
            true,
        },
        {
            {LR"(const winrt::impl::produce<struct winrt::Taskbar::implementation::TaskItemThumbnailView,struct winrt::Taskbar::ITaskItemThumbnailView>::`vftable')"},
            &g_viewVftable,
            nullptr,
            true,
        },
        {
            {LR"(struct guid::guid const winrt::impl::guid_v<struct winrt::Taskbar::ITaskItemThumbnailViewModel>)"},
            &g_viewModelIid,
            nullptr,
            true,
        },
        {
            {LR"(const winrt::impl::produce<struct winrt::Taskbar::implementation::TaskItemThumbnailViewModel,struct winrt::Taskbar::ITaskItemThumbnailViewModel>::`vftable')"},
            &g_viewModelVftable,
            nullptr,
            true,
        },
    };

    if (!WindhawkUtils::HookSymbols(module, symbolHooks,
                                    ARRAYSIZE(symbolHooks))) {
        Wh_Log(L"HookSymbols (Taskbar.View.dll) failed");
        return false;
    }

    if (!g_viewModelIid || !g_viewModelVftable) {
        // Without the vtable the window of a thumbnail can't be found safely:
        // the line is not shown. A missing IID uses the fallback.
        Wh_Log(L"Thumbnail view model symbols: IID=%d, vtable=%d",
               !!g_viewModelIid, !!g_viewModelVftable);
    }
    if (!TaskItemThumbnailView_get_ThumbnailSource_Original || !g_viewIid ||
        !g_viewVftable) {
        Wh_Log(L"Thumbnail view symbols: get_ThumbnailSource=%d, IID=%d, "
               L"vtable=%d (using the DataContext instead)",
               !!TaskItemThumbnailView_get_ThumbnailSource_Original,
               !!g_viewIid, !!g_viewVftable);
    }

    return true;
}

HMODULE GetTaskbarViewModuleHandle() {
    HMODULE module = GetModuleHandleW(L"Taskbar.View.dll");
    if (!module) {
        module = GetModuleHandleW(L"ExplorerExtensions.dll");
    }

    return module;
}

void HandleLoadedModuleIfTaskbarView(HMODULE module, LPCWSTR lpLibFileName) {
    if (!g_taskbarViewDllLoaded && GetTaskbarViewModuleHandle() == module &&
        !g_taskbarViewDllLoaded.exchange(true)) {
        Wh_Log(L"Loaded %s", lpLibFileName);

        if (HookTaskbarViewDllSymbols(module)) {
            Wh_ApplyHookOperations();
        }
    }
}

using LoadLibraryExW_t = decltype(&LoadLibraryExW);
LoadLibraryExW_t LoadLibraryExW_Original;
HMODULE WINAPI LoadLibraryExW_Hook(LPCWSTR lpLibFileName,
                                   HANDLE hFile,
                                   DWORD dwFlags) {
    HMODULE module = LoadLibraryExW_Original(lpLibFileName, hFile, dwFlags);
    if (module) {
        HandleLoadedModuleIfTaskbarView(module, lpLibFileName);
    }

    return module;
}

// ===========================================================================
// DEBUG BUILD: taskbar thread watchdog
// ===========================================================================
// Once a second, checks that the taskbar thread answers a message. If it
// doesn't within 200 ms, logs how long it was blocked and which code of this
// mod (if any) was running on a UI thread meanwhile. "none" means the block
// was outside this mod's code.

std::mutex g_dbgWatchdogMutex;
std::condition_variable g_dbgWatchdogCondition;
bool g_dbgWatchdogStop = false;
std::atomic<bool> g_dbgWatchdogStopFlag{false};
[[clang::no_destroy]] std::optional<std::thread> g_dbgWatchdogThread;

void DbgWatchdogThreadProc() {
    HWND taskbarWnd = nullptr;
    DWORD taskbarThreadId = 0;
    ULONGLONG lastSummary = DbgNowMs();
    ULONGLONG maxResponse = 0;
    int checks = 0;

    std::unique_lock<std::mutex> lock(g_dbgWatchdogMutex);
    while (!g_dbgWatchdogStop) {
        lock.unlock();

        if (!taskbarWnd || !IsWindow(taskbarWnd)) {
            taskbarWnd = FindCurrentProcessTaskbarWnd();
            taskbarThreadId =
                taskbarWnd ? GetWindowThreadProcessId(taskbarWnd, nullptr)
                           : 0;
            if (taskbarWnd) {
                Wh_Log(L"[DBG] Watchdog: taskbar window %p, thread %u",
                       taskbarWnd, taskbarThreadId);
            }
        }

        if (taskbarWnd) {
            LONG powerEventsBefore = g_dbgPowerEvents;
            ULONGLONG start = DbgNowMs();
            std::wstring scopesSeen;
            bool sawNone = false;
            for (;;) {
                DWORD_PTR result;
                if (SendMessageTimeoutW(taskbarWnd, WM_NULL, 0, 0,
                                        SMTO_NORMAL, 100, &result)) {
                    break;
                }
                if (GetLastError() != ERROR_TIMEOUT) {
                    taskbarWnd = nullptr;
                    break;
                }
                const wchar_t* scope = g_dbgUiScope;
                DWORD scopeThread = g_dbgUiScopeThread;
                if (scope && scopeThread == taskbarThreadId) {
                    if (scopesSeen.find(scope) == std::wstring::npos) {
                        if (!scopesSeen.empty()) {
                            scopesSeen += L" | ";
                        }
                        scopesSeen += scope;
                    }
                } else {
                    sawNone = true;
                }
                if (g_dbgWatchdogStopFlag || DbgNowMs() - start > 60000) {
                    break;
                }
            }
            ULONGLONG elapsed = DbgNowMs() - start;
            checks++;
            if (elapsed > maxResponse) {
                maxResponse = elapsed;
            }
            if (elapsed >= 200) {
                if (sawNone) {
                    if (!scopesSeen.empty()) {
                        scopesSeen += L" | ";
                    }
                    scopesSeen += L"none (not in this mod's code)";
                }
                Wh_Log(L"[DBG][HANG] Taskbar thread %u didn't respond for "
                       L"%llu ms%s%s. Mod code running meanwhile: %s",
                       taskbarThreadId, elapsed,
                       g_dbgPowerEvents != powerEventsBefore
                           ? L" (a power event happened meanwhile)"
                           : L"",
                       DbgSinceWake().c_str(), scopesSeen.c_str());
            }
        }

        ULONGLONG now = DbgNowMs();
        if (now - lastSummary >= 60000) {
            Wh_Log(L"[DBG] Watchdog: %d checks, slowest taskbar response "
                   L"%llu ms, active timers %d",
                   checks, maxResponse, g_activeTimers.load());
            lastSummary = now;
            maxResponse = 0;
            checks = 0;
        }

        lock.lock();
        g_dbgWatchdogCondition.wait_for(lock, std::chrono::seconds(1),
                                        [] { return g_dbgWatchdogStop; });
    }
}

void DbgStartWatchdog() {
    {
        std::lock_guard<std::mutex> lock(g_dbgWatchdogMutex);
        g_dbgWatchdogStop = false;
    }
    g_dbgWatchdogStopFlag = false;
    g_dbgWatchdogThread.emplace(DbgWatchdogThreadProc);
}

void DbgStopWatchdog() {
    {
        std::lock_guard<std::mutex> lock(g_dbgWatchdogMutex);
        g_dbgWatchdogStop = true;
    }
    g_dbgWatchdogStopFlag = true;
    g_dbgWatchdogCondition.notify_all();
    if (g_dbgWatchdogThread) {
        g_dbgWatchdogThread->join();
        g_dbgWatchdogThread.reset();
    }
}

// ===========================================================================
// Mod lifecycle
// ===========================================================================

// "#RRGGBB" or "RRGGBB", spaces allowed around.
std::optional<Color> ParseColor(PCWSTR text) {
    if (!text) {
        return std::nullopt;
    }

    std::wstring value = text;
    while (!value.empty() && iswspace(value.back())) {
        value.pop_back();
    }
    size_t start = 0;
    while (start < value.size() && iswspace(value[start])) {
        start++;
    }
    if (start < value.size() && value[start] == L'#') {
        start++;
    }
    value = value.substr(start);

    if (value.size() != 6 ||
        value.find_first_not_of(L"0123456789abcdefABCDEF") !=
            std::wstring::npos) {
        return std::nullopt;
    }

    unsigned long rgb = wcstoul(value.c_str(), nullptr, 16);
    return ColorHelper::FromArgb(255, (uint8_t)(rgb >> 16),
                                 (uint8_t)(rgb >> 8), (uint8_t)rgb);
}

void LoadSettings() {
    auto settings = std::make_shared<Settings>();

    settings->showRam = Wh_GetIntSetting(L"showRam");

    auto memoryType = WindhawkUtils::StringSetting::make(L"memoryType");
    settings->privateBytes = wcscmp(memoryType.get(), L"privateBytes") == 0;

    auto ramFormat = WindhawkUtils::StringSetting::make(L"ramFormat");
    settings->ramFormat = wcscmp(ramFormat.get(), L"percent") == 0 ? 1
                          : wcscmp(ramFormat.get(), L"both") == 0  ? 2
                                                                    : 0;
    settings->showGpu = Wh_GetIntSetting(L"showGpu");

    auto order = WindhawkUtils::StringSetting::make(L"order");
    settings->ramFirst = wcscmp(order.get(), L"ramFirst") == 0;
    settings->showCpu = Wh_GetIntSetting(L"showCpu");
    settings->showVersion = Wh_GetIntSetting(L"showVersion");
    settings->showProcessCount = Wh_GetIntSetting(L"showProcessCount");
    settings->includeChildren = Wh_GetIntSetting(L"includeChildren");

    auto position = WindhawkUtils::StringSetting::make(L"position");
    settings->titleAtBottom = Wh_GetIntSetting(L"titleAtBottom");
    int topSpacing = Wh_GetIntSetting(L"topSpacing");
    settings->topSpacing = (topSpacing >= 0 && topSpacing <= 40) ? topSpacing : 8;
    settings->titleSeparator = Wh_GetIntSetting(L"titleSeparator");
    settings->widenToFit = Wh_GetIntSetting(L"widenToFit");
    settings->closeButtonAlways =
        wcscmp(WindhawkUtils::StringSetting::make(L"closeButton").get(),
               L"always") == 0;

    settings->position = wcscmp(position.get(), L"below") == 0 ? Position::below
                                                         : Position::overlay;

    settings->singleLine = Wh_GetIntSetting(L"singleLine");

    int fontSize = Wh_GetIntSetting(L"fontSize");
    settings->fontSize = (fontSize >= 6 && fontSize <= 40) ? fontSize : 10;

    auto background = WindhawkUtils::StringSetting::make(L"background");
    settings->background = wcscmp(background.get(), L"none") == 0
                               ? BackgroundMode::none
                           : wcscmp(background.get(), L"custom") == 0
                               ? BackgroundMode::custom
                               : BackgroundMode::accent;

    auto backgroundColor = WindhawkUtils::StringSetting::make(L"backgroundColor");
    if (auto color = ParseColor(backgroundColor.get())) {
        settings->backgroundColor = *color;
    } else if (settings->background == BackgroundMode::custom) {
        Wh_Log(L"Invalid background color \"%s\", using the default",
               backgroundColor.get());
    }

    int opacity = Wh_GetIntSetting(L"backgroundOpacity");
    settings->backgroundOpacity = (opacity >= 0 && opacity <= 100) ? opacity
                                                                  : 100;

    auto textColor = WindhawkUtils::StringSetting::make(L"textColor");
    settings->textColor = wcscmp(textColor.get(), L"white") == 0
                              ? TextColorMode::white
                          : wcscmp(textColor.get(), L"black") == 0
                              ? TextColorMode::black
                          : wcscmp(textColor.get(), L"custom") == 0
                              ? TextColorMode::custom
                              : TextColorMode::automatic;

    auto textCustomColor = WindhawkUtils::StringSetting::make(L"textCustomColor");
    if (auto color = ParseColor(textCustomColor.get())) {
        settings->textCustomColor = *color;
    } else if (settings->textColor == TextColorMode::custom) {
        Wh_Log(L"Invalid text color \"%s\", using the default",
               textCustomColor.get());
    }

    auto clickAction = WindhawkUtils::StringSetting::make(L"clickAction");
    settings->clickAction =
        wcscmp(clickAction.get(), L"auto") == 0              ? ClickAction::automatic
        : wcscmp(clickAction.get(), L"processExplorer") == 0 ? ClickAction::processExplorer
        : wcscmp(clickAction.get(), L"taskManager") == 0     ? ClickAction::taskManager
                                                       : ClickAction::none;

    auto processExplorerPath = WindhawkUtils::StringSetting::make(L"processExplorerPath");
    settings->processExplorerPath = processExplorerPath.get();

    int interval = Wh_GetIntSetting(L"updateInterval");
    settings->updateInterval = std::max(interval > 0 ? interval : 1000, 250);

    {
        std::lock_guard<std::mutex> lock(g_settingsMutex);
        g_settings = std::move(settings);
    }
    g_styleGeneration++;
}

BOOL Wh_ModInit() {
    Wh_Log(L">");

    LoadSettings();
    RefreshAccentColor();

    if (!HookTaskbarDllSymbols()) {
        return FALSE;
    }

    if (HMODULE taskbarViewModule = GetTaskbarViewModuleHandle()) {
        g_taskbarViewDllLoaded = true;
        if (!HookTaskbarViewDllSymbols(taskbarViewModule)) {
            return FALSE;
        }
    } else {
        Wh_Log(L"Taskbar view module not loaded yet");

        HMODULE kernelBaseModule = GetModuleHandleW(L"kernelbase.dll");
        auto pKernelBaseLoadLibraryExW =
            (decltype(&LoadLibraryExW))GetProcAddress(kernelBaseModule,
                                                      "LoadLibraryExW");
        WindhawkUtils::SetFunctionHook(pKernelBaseLoadLibraryExW,
                                       LoadLibraryExW_Hook,
                                       &LoadLibraryExW_Original);
    }

    StartStatsThread();

    Wh_Log(L"[DBG] Debug build 1.9.4-debug started");
    DbgRegisterPowerNotifications();
    DbgStartWatchdog();

    return TRUE;
}

void Wh_ModAfterInit() {
    Wh_Log(L">");

    if (!g_taskbarViewDllLoaded) {
        if (HMODULE taskbarViewModule = GetTaskbarViewModuleHandle()) {
            if (!g_taskbarViewDllLoaded.exchange(true)) {
                if (HookTaskbarViewDllSymbols(taskbarViewModule)) {
                    Wh_ApplyHookOperations();
                }
            }
        }
    }
}

void Wh_ModBeforeUninit() {
    Wh_Log(L">");
    g_unloading = true;
}

void Wh_ModUninit() {
    Wh_Log(L">");
    g_unloading = true;

    DbgStopWatchdog();
    DbgUnregisterPowerNotifications();
    StopStatsThread();

    {
        std::lock_guard<std::mutex> lock(g_mappingMutex);
        g_thumbnailMapping.clear();
    }

    // Group the views by their UI thread.
    std::unordered_map<DWORD, std::vector<std::shared_ptr<ViewState>>>
        statesByThread;
    {
        std::lock_guard<std::mutex> lock(g_viewStatesMutex);
        if (g_viewStates) {
            for (auto& state : *g_viewStates) {
                statesByThread[state->threadId].push_back(std::move(state));
            }
            g_viewStates.reset();
        }
    }

    // Remove the injected elements, release the timers and all the XAML
    // references on the owning thread, synchronously: when RunFromWindowThread
    // returns, no mod code runs on that thread anymore.
    int cleaned = 0;
    for (auto& [threadId, states] : statesByThread) {
        HWND hWnd = FindThreadWindow(threadId);
        if (!hWnd) {
            // The thread has no window (it's probably gone): retain the
            // states rather than releasing XAML references from this thread.
            Wh_Log(L"No window for thread %u, retaining %d views", threadId,
                   (int)states.size());
            new std::vector<std::shared_ptr<ViewState>>(std::move(states));
            continue;
        }

        bool ran = RunFromWindowThread(
            hWnd,
            [](void* param) {
                auto& states =
                    *(std::vector<std::shared_ptr<ViewState>>*)param;
                for (const auto& state : states) {
                    try {
                        CleanupViewState(state);
                    } catch (...) {
                        HRESULT hr = winrt::to_hresult();
                        Wh_Log(L"Cleanup error %08X", hr);
                    }
                }
                // Last references: the states are destroyed on this thread.
                states.clear();
            },
            &states);
        if (!ran) {
            Wh_Log(L"Couldn't run on thread %u, retaining %d views", threadId,
                   (int)states.size());
            new std::vector<std::shared_ptr<ViewState>>(std::move(states));
            continue;
        }
        cleaned++;
    }

    Wh_Log(L"Cleaned up the views of %d UI threads", cleaned);
}

void Wh_ModSettingsChanged() {
    Wh_Log(L">");

    // Apply the new settings in place, without unloading the mod: the views
    // pick up the new style and interval on their next update.
    LoadSettings();
}

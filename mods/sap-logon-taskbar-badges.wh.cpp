// ==WindhawkMod==
// @id              sap-logon-taskbar-badges
// @name            SAP Logon Taskbar Badges
// @description     Show SAP Logon system ID, client and window count on taskbar icons
// @version         0.4.2
// @author          Tomson
// @github          https://github.com/tborovsky
// @license         GPL-3.0-only
// @include         explorer.exe
// @architecture    x86-64
// @compilerOptions -lole32 -loleaut32 -lruntimeobject -lcomctl32
// ==/WindhawkMod==

// SPDX-License-Identifier: GPL-3.0-only
// Derived from Taskbar Labels for Windows 11 v1.5.1, by m417z.
// Original: https://github.com/ramensoftware/windhawk-mods/blob/main/mods/taskbar-labels.wh.cpp
// Modified for the Tomson project on 2026-11-24.
// Attribution applies to the adapted taskbar helpers, interfaces and hook patterns.

// ==WindhawkModReadme==
/*
# SAP Logon Taskbar Badges

![SAP Logon Taskbar Badges](https://raw.githubusercontent.com/tborovsky/sap-logon-taskbar-badges/main/images/taskbar-badges.png)

When several SAP systems are open, their SAP GUI windows share the same taskbar
icon. This mod shows a compact badge with the system ID below the icon, for
example `SID` or `SID.100`, optionally with the window count.

## How it works

- The badge is read from the SAP GUI window title, for example
  `SID(1)/100 SAP Easy Access` or `CE1 (1) 100 ABAP Editor`.
- A button gets a badge only if all of its windows are recognized. A single
  other window in the group, for example SAP Logon with its connection list,
  hides the badge for the whole button.
- A group with windows from several systems shows `SAP`. In client mode,
  several clients of one system show `SID.*`.
- The icon stays in its native position and the button and taskbar are never
  widened. Titles, thumbnails, grouping, mouse actions and accessibility names
  are left to Windows.
- Window titles are checked once per second.

## Settings

- Badge text: system ID only, or system ID and client, with an optional window
  count.
- Text, background and border colors (`#RRGGBB` or `#AARRGGBB`), font size,
  maximum width, border width, corner radius and offsets.
- Allowed process names, allowed system IDs and a custom title regex for
  non-standard window titles.

## Requirements

- Windows 11 x64, version 23H2 or newer.
- Icon-only taskbar buttons (always combine).
- Other mods that widen taskbar buttons may conflict.
- Not tested on ARM64.
- Windows 10 and replacement taskbars are not supported.

## Credits

Based on [Taskbar Labels for Windows 11](https://windhawk.net/mods/taskbar-labels)
by m417z. Licensed under GPL-3.0.
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- sapShowCount: false
  $name: SAP Logon — append window count
- sapLabelFormat: sid
  $name: SAP Logon — badge text
  $options:
  - sid: System ID (SID)
  - sidClient: System ID.client (SID.100)
- sapTextColor: "#00FF00"
  $name: Badge — text color
  $description: "#RRGGBB or #AARRGGBB"
- sapBackgroundColor: "#101010"
  $name: Badge — background color
  $description: "#RRGGBB or #AARRGGBB; #00000000 is transparent"
- sapBorderColor: "#00FF00"
  $name: Badge — border color
- sapFontSize: 10
  $name: Badge — font size (8–24)
- sapMaxWidth: 40
  $name: Badge — maximum width
  $description: Clamped inside the existing button; the button never gets wider.
- sapBorderWidth: 1
  $name: Badge — border width (0–3)
- sapCornerRadius: 0
  $name: Badge — corner radius (0–12)
- sapOffsetX: 0
  $name: Badge — horizontal offset
  $description: Negative = left, positive = right; clamped inside the button.
- sapOffsetY: 0
  $name: Badge — vertical offset
  $description: Negative = up, positive = down; clamped inside the button.
- sapProcesses: ["saplogon.exe", "saplgpad.exe", "sapgui.exe"]
  $name: SAP Logon — allowed process names
- sapAllowedSids: [""]
  $name: SAP Logon — allowed system IDs (empty = any valid SID)
- sapTitlePattern: ""
  $name: SAP Logon — custom title pattern (empty = automatic)
  $description: >-
    Short ECMAScript regex. Capture group 1 = SID, optional group 2 = client.
    Invalid patterns disable badges until corrected.
*/
// ==/WindhawkModSettings==

#include <windhawk_utils.h>
#include <inspectable.h>
#include <commctrl.h>
#undef GetCurrentTime
#include <winrt/Windows.Foundation.Collections.h>
#include <winrt/Windows.UI.Text.h>
#include <winrt/Windows.UI.Xaml.Controls.h>
#include <winrt/Windows.UI.Xaml.Automation.h>
#include <winrt/Windows.UI.Xaml.Automation.Peers.h>
#include <winrt/Windows.UI.Xaml.Media.h>
#define WH_WINRT_WINUI2
#include <winrt/Microsoft.UI.Xaml.Controls.h>
#include <atomic>
#include <limits>
#include <memory>
#include <unordered_map>

using namespace winrt::Windows::UI::Xaml;
std::atomic<bool> g_unloading;
std::atomic<bool> g_taskbarViewDllLoaded;

// SAP_CORE_BEGIN -- portable logic, tested directly from this file.
#include <optional>
#include <algorithm>
#include <cmath>
#include <cstdint>
#include <regex>
#include <set>
#include <string>
#include <string_view>
#include <vector>

namespace SapLabels {
constexpr wchar_t kDefaultPattern[] =
    LR"(^\s*\[?([A-Za-z][A-Za-z0-9]{2})\s*(?:\(\s*[0-9]{1,3}\s*\)\s*[/:\-]?\s*|[/:\-]\s*)([0-9]{3})(?:$|[\s\]\):\-]))";

struct Identity {
    std::wstring sid;
    std::wstring client;
};

std::wstring UpperAscii(std::wstring value) {
    for (auto& ch : value) {
        if (ch >= L'a' && ch <= L'z') ch -= L'a' - L'A';
    }
    return value;
}

bool IsSid(std::wstring_view sid) {
    if (sid.size() != 3 || sid[0] < L'A' || sid[0] > L'Z') return false;
    for (auto ch : sid) {
        if (!((ch >= L'A' && ch <= L'Z') || (ch >= L'0' && ch <= L'9')))
            return false;
    }
    return true;
}

bool IsClient(std::wstring_view client) {
    if (client.size() != 3) return false;
    for (auto ch : client) if (ch < L'0' || ch > L'9') return false;
    return true;
}

std::optional<Identity> Parse(const std::wstring& title,
                              const std::wregex& pattern,
                              const std::set<std::wstring>& allowedSids) {
    // Bound work and reject truncated/abnormally long titles.
    if (title.empty() || title.size() > 4096) return std::nullopt;
    std::wsmatch match;
    if (!std::regex_search(title, match, pattern) || match.size() < 2)
        return std::nullopt;
    Identity result{UpperAscii(match[1].str()), L""};
    if (!IsSid(result.sid)) return std::nullopt;
    if (match.size() > 2 && match[2].matched) result.client = match[2].str();
    if (!result.client.empty() && !IsClient(result.client)) return std::nullopt;
    if (!allowedSids.empty() && !allowedSids.contains(result.sid))
        return std::nullopt;
    return result;
}

// Never label an entire group after just one recognized window.
bool AllRecognized(const std::vector<std::optional<Identity>>& windows,
                   bool requireClient) {
    if (windows.empty()) return false;
    for (const auto& window : windows) {
        if (!window || !IsSid(window->sid)) return false;
        if (window->client.empty() ? requireClient : !IsClient(window->client))
            return false;
    }
    return true;
}
// Compact badges must never suggest that a mixed group belongs to one system.
std::wstring FormatBadge(const std::vector<std::optional<Identity>>& windows,
                         bool showClient, bool showCount) {
    if (!AllRecognized(windows, showClient)) return L"";
    std::set<std::wstring> sids, clients;
    for (const auto& window : windows) {
        sids.insert(window->sid);
        clients.insert(window->client);
    }
    std::wstring text = sids.size() == 1 ? *sids.begin() : L"SAP";
    if (showClient && sids.size() == 1)
        text += L"." + (clients.size() == 1 ? *clients.begin() : L"*");
    if (showCount && windows.size() > 1)
        text += L"(" + std::to_wstring(windows.size()) + L")";
    return text;
}

struct Rgba { uint8_t a, r, g, b; };
std::optional<Rgba> ParseColor(std::wstring_view value) {
    if (value.size() != 7 && value.size() != 9) return std::nullopt;
    if (value.front() != L'#') return std::nullopt;
    uint32_t n = 0;
    for (size_t i = 1; i < value.size(); i++) {
        wchar_t ch = value[i];
        unsigned digit;
        if (ch >= L'0' && ch <= L'9') digit = ch - L'0';
        else if (ch >= L'A' && ch <= L'F') digit = ch - L'A' + 10;
        else if (ch >= L'a' && ch <= L'f') digit = ch - L'a' + 10;
        else return std::nullopt;
        n = (n << 4) | digit;
    }
    return Rgba{value.size() == 9 ? static_cast<uint8_t>(n >> 24) : uint8_t{255},
                static_cast<uint8_t>(n >> 16), static_cast<uint8_t>(n >> 8),
                static_cast<uint8_t>(n)};
}

struct Rect { double x, y, width, height; };
struct BadgeLayout {
    bool visible = false;
    double x = 0, y = 0, width = 0, height = 0;
};

BadgeLayout PlaceBadge(double hostWidth, double hostHeight, Rect icon,
                        double badgeWidth, double badgeHeight,
                        double offsetX, double offsetY) {
    for (double v : {hostWidth, hostHeight, icon.x, icon.y, icon.width,
                     icon.height, badgeWidth, badgeHeight, offsetX, offsetY})
        if (!std::isfinite(v)) return {};
    if (hostWidth < 8 || hostHeight < 8 || icon.width <= 0 || icon.height <= 0 ||
        badgeWidth <= 0 || badgeHeight <= 0 || badgeHeight > hostHeight - 2)
        return {};
    BadgeLayout result;
    result.width = std::min(badgeWidth, hostWidth - 4);
    result.height = badgeHeight;
    result.x = std::clamp(icon.x + icon.width / 2 - result.width / 2 + offsetX,
                          2.0, hostWidth - result.width - 2);
    result.y = std::clamp(icon.y + icon.height + 1 + offsetY,
                          1.0, hostHeight - badgeHeight - 1);
    // Apply the alignment correction after clamping so it also moves badges
    // already at the bottom edge. Existing insets keep the badge in bounds.
    result.x -= 1.0;
    result.y -= 1.0;
    // Keep-visible behavior is permanent: fit inside the existing button and
    // allow lower-edge overlap without changing the icon's native position.
    result.visible = true;
    return result;
}
}  // namespace SapLabels
// SAP_CORE_END

// Helpers adapted from Taskbar Labels 1.5.1 by m417z; HWND normalized to root.
FrameworkElement FindChildByName(FrameworkElement element, PCWSTR name) {
    int childrenCount = Media::VisualTreeHelper::GetChildrenCount(element);

    for (int i = 0; i < childrenCount; i++) {
        auto child = Media::VisualTreeHelper::GetChild(element, i)
                         .try_as<FrameworkElement>();
        if (!child) {
            Wh_Log(L"Failed to get child %d of %d", i + 1, childrenCount);
            continue;
        }

        if (child.Name() == name) {
            return child;
        }
    }

    return nullptr;
}


HWND FindCurrentProcessTaskbarWnd() {
    HWND hTaskbarWnd = nullptr;

    EnumWindows(
        [](HWND hWnd, LPARAM lParam) -> BOOL {
            DWORD dwProcessId;
            WCHAR className[32];
            if (GetWindowThreadProcessId(hWnd, &dwProcessId) &&
                dwProcessId == GetCurrentProcessId() &&
                GetClassName(hWnd, className, ARRAYSIZE(className)) &&
                _wcsicmp(className, L"Shell_TrayWnd") == 0) {
                *reinterpret_cast<HWND*>(lParam) = hWnd;
                return FALSE;
            }
            return TRUE;
        },
        reinterpret_cast<LPARAM>(&hTaskbarWnd));

    return hTaskbarWnd;
}

using RunFromWindowThreadProc_t = void(WINAPI*)(PVOID parameter);

bool RunFromWindowThread(HWND hWnd,
                         RunFromWindowThreadProc_t proc,
                         PVOID procParam) {
    static const UINT runFromWindowThreadRegisteredMsg =
        RegisterWindowMessage(L"Windhawk_RunFromWindowThread_" WH_MOD_ID);

    struct RUN_FROM_WINDOW_THREAD_PARAM {
        RunFromWindowThreadProc_t proc;
        PVOID procParam;
    };

    DWORD dwThreadId = GetWindowThreadProcessId(hWnd, nullptr);
    if (dwThreadId == 0) {
        return false;
    }

    if (dwThreadId == GetCurrentThreadId()) {
        proc(procParam);
        return true;
    }

    HHOOK hook = SetWindowsHookEx(
        WH_CALLWNDPROC,
        [](int nCode, WPARAM wParam, LPARAM lParam) -> LRESULT {
            if (nCode == HC_ACTION) {
                const CWPSTRUCT* cwp = (const CWPSTRUCT*)lParam;
                if (cwp->message == runFromWindowThreadRegisteredMsg) {
                    RUN_FROM_WINDOW_THREAD_PARAM* param =
                        (RUN_FROM_WINDOW_THREAD_PARAM*)cwp->lParam;
                    param->proc(param->procParam);
                }
            }

            return CallNextHookEx(nullptr, nCode, wParam, lParam);
        },
        nullptr, dwThreadId);
    if (!hook) {
        return false;
    }

    RUN_FROM_WINDOW_THREAD_PARAM param;
    param.proc = proc;
    param.procParam = procParam;
    SendMessage(hWnd, runFromWindowThreadRegisteredMsg, 0, (LPARAM)&param);

    UnhookWindowsHookEx(hook);

    return true;
}


// WindowsUdk.UI.Shell interfaces, declared up to the last used method. A WinRT
// interface doesn't change once published, so a successful query by IID
// guarantees the layout.

// {b081d9d6-9b45-5363-8a4d-854add6abe7e}
constexpr winrt::guid IID_ITaskItem{
    0xb081d9d6,
    0x9b45,
    0x5363,
    {0x8a, 0x4d, 0x85, 0x4a, 0xdd, 0x6a, 0xbe, 0x7e}};

struct ITaskItem : public IInspectable {
    virtual HRESULT STDMETHODCALLTYPE get_AppId(void** value) = 0;
    virtual HRESULT STDMETHODCALLTYPE get_UniqueId() = 0;
    virtual HRESULT STDMETHODCALLTYPE get_WindowId(HWND* value) = 0;
};

// {a152e779-93df-5be2-af2c-d342452b0ce0}
constexpr winrt::guid IID_ITaskGroup{
    0xa152e779,
    0x93df,
    0x5be2,
    {0xaf, 0x2c, 0xd3, 0x42, 0x45, 0x2b, 0x0c, 0xe0}};

struct ITaskGroup : public IInspectable {
    virtual HRESULT STDMETHODCALLTYPE get_AppId(void** value) = 0;
    virtual HRESULT STDMETHODCALLTYPE get_UniqueId() = 0;
    virtual HRESULT STDMETHODCALLTYPE get_DisplayName() = 0;
    virtual HRESULT STDMETHODCALLTYPE get_AccessibleName() = 0;
    virtual HRESULT STDMETHODCALLTYPE get_Icon() = 0;
    virtual HRESULT STDMETHODCALLTYPE get_OverlayIcon() = 0;
    virtual HRESULT STDMETHODCALLTYPE get_OverlayIconDescription() = 0;
    virtual HRESULT STDMETHODCALLTYPE get_Badge() = 0;
    virtual HRESULT STDMETHODCALLTYPE get_IsRequestingAttention() = 0;
    virtual HRESULT STDMETHODCALLTYPE get_Progress() = 0;
    virtual HRESULT STDMETHODCALLTYPE get_VisualState() = 0;
    virtual HRESULT STDMETHODCALLTYPE put_VisualState() = 0;
    virtual HRESULT STDMETHODCALLTYPE get_Bounds() = 0;
    virtual HRESULT STDMETHODCALLTYPE put_Bounds() = 0;
    virtual HRESULT STDMETHODCALLTYPE get_Items(void** value) = 0;
};

HWND GetTaskItemWindow(IUnknown* taskItemUnknown) {
    winrt::com_ptr<ITaskItem> taskItem;
    HRESULT hr =
        taskItemUnknown->QueryInterface(IID_ITaskItem, taskItem.put_void());
    if (FAILED(hr)) {
        return nullptr;
    }

    HWND hWnd = nullptr;
    if (FAILED(taskItem->get_WindowId(&hWnd))) {
        return nullptr;
    }

    if (HWND root = GetAncestor(hWnd, GA_ROOT)) return root;
    return hWnd;
}


void* ITaskListWindowViewModel_vftable;
using ITaskListWindowViewModel_get_TaskItem_t = HRESULT(WINAPI*)(void*, void**);
ITaskListWindowViewModel_get_TaskItem_t ITaskListWindowViewModel_get_TaskItem;
void* TaskListGroupViewModel_ITaskbarAppItemViewModel_vftable;
using TaskListGroupViewModel_ITaskbarAppItemViewModel_get_TaskGroup_t = HRESULT(WINAPI*)(void*, void**);
TaskListGroupViewModel_ITaskbarAppItemViewModel_get_TaskGroup_t
    TaskListGroupViewModel_ITaskbarAppItemViewModel_get_TaskGroup;

// XAML state belongs to the actual thread on which buttons were observed.
// A message-only owner window marshals timer, settings and cleanup to that thread.
struct SapSettings {
    uint64_t revision = 0;
    bool showClient = false;
    bool showCount = false;
    double fontSize = 10;
    double maxWidth = 40;
    double borderWidth = 1;
    double cornerRadius = 0;
    double offsetX = 0, offsetY = 0;
    winrt::Windows::UI::Color textColor{255, 0, 255, 0};
    winrt::Windows::UI::Color backgroundColor{255, 16, 16, 16};
    winrt::Windows::UI::Color borderColor{255, 0, 255, 0};
    std::optional<std::wregex> pattern;
    std::set<std::wstring> processes;
    std::set<std::wstring> allowedSids;
} g_sapSettings;

struct SapLabelEntry {
    winrt::weak_ref<FrameworkElement> button;
    winrt::weak_ref<winrt::Microsoft::UI::Xaml::Controls::ItemsRepeater> repeater;
    winrt::weak_ref<UIElement> container;
    winrt::weak_ref<Controls::Grid> panel;
    winrt::weak_ref<FrameworkElement> icon;
    winrt::weak_ref<Controls::Canvas> canvas;
    winrt::weak_ref<Controls::Border> badge;
    winrt::weak_ref<Controls::TextBlock> customLabel;
    // Everything the drawn badge depends on. Unchanged input means no XAML
    // writes, so an idle badge never invalidates the taskbar layout.
    struct RenderKey {
        std::wstring text;
        float button[4]{};
        float icon[4]{};
        double scale = 0;
        uint64_t settings = 0;
        bool operator==(RenderKey const&) const = default;
    } renderKey;
    bool rendered = false;
    // All windows belong to other applications; skipped by most timer ticks.
    bool otherApp = false;
    bool recycling = false;
    bool resetPending = false;
    uint64_t revision = 0;
    std::wstring lastStatus;
};

std::vector<SapLabelEntry> g_sapEntries;
std::atomic<HWND> g_sapTaskbarWindow;
std::atomic<DWORD> g_sapOwnerThread;
UINT_PTR g_sapTimerId;
unsigned g_sapTimerTicks = 0;
// Check all buttons on every Nth tick; between those only the ones which can
// have a badge. Hooks and repeater events request a full pass immediately.
constexpr unsigned kSapFullPassTicks = 10;
// Redraw unconditionally once a minute, e.g. after a text scaling change.
constexpr unsigned kSapRedrawTicks = 60;

// Keyed by window and process ID, so that a reused ID can't keep a stale result.
struct SapWindowProcess {
    DWORD pid;
    bool isSap;
};
std::unordered_map<HWND, SapWindowProcess> g_sapWindowProcesses;
std::atomic<bool> g_sapUpdating;
constexpr UINT kSapRefreshMessage = WM_APP + 0x4A1;
constexpr UINT kSapStopMessage = WM_APP + 0x4A2;
bool g_sapRefreshQueued = false;

// A native hook can be reached inside XAML Measure/Arrange. Even if Windows
// pumps a nested message loop there, the owner window must not mutate XAML.
thread_local unsigned g_sapNativeCallbackDepth = 0;
struct SapNativeCallbackScope {
    SapNativeCallbackScope() { ++g_sapNativeCallbackDepth; }
    ~SapNativeCallbackScope() { --g_sapNativeCallbackDepth; }
    SapNativeCallbackScope(SapNativeCallbackScope const&) = delete;
    SapNativeCallbackScope& operator=(SapNativeCallbackScope const&) = delete;
};

bool SapCanRefreshOnCurrentThread() {
    return !g_unloading && g_sapOwnerThread == GetCurrentThreadId() &&
           !g_sapUpdating && g_sapNativeCallbackDepth == 0;
}

using SapItemsRepeater = winrt::Microsoft::UI::Xaml::Controls::ItemsRepeater;
struct SapRepeaterSubscription {
    winrt::weak_ref<SapItemsRepeater> repeater;
    SapItemsRepeater::ElementClearing_revoker clearing;
    SapItemsRepeater::ElementPrepared_revoker prepared;
    SapItemsRepeater::ElementIndexChanged_revoker indexChanged;
};
// The revokers call into the ItemsRepeater when destroyed, so they must not be
// destroyed automatically at process shutdown. Released with
// `g_sapRepeaters.reset();` on the UI thread in StopSapLabels.
[[clang::no_destroy]] std::optional<
    std::vector<std::unique_ptr<SapRepeaterSubscription>>>
    g_sapRepeaters{std::in_place};

FrameworkElement SapFindDescendant(FrameworkElement const&, PCWSTR, int&, int depth = 0);
Controls::Grid SapFindOverlayHost(FrameworkElement const&);
void StopSapLabels();

void SapQueueRefresh() {
    if (g_unloading || g_sapRefreshQueued) return;
    if (HWND owner = g_sapTaskbarWindow)
        g_sapRefreshQueued = !!PostMessageW(owner, kSapRefreshMessage, 0, 0);
}

bool SapSameObject(winrt::Windows::Foundation::IInspectable const& a,
                   winrt::Windows::Foundation::IInspectable const& b) {
    return a && b && a.as<winrt::Windows::Foundation::IUnknown>() ==
                       b.as<winrt::Windows::Foundation::IUnknown>();
}

bool SapIsDescendantOrSelf(DependencyObject child, DependencyObject const& parent) {
    for (int depth = 0; child && depth < 64; depth++) {
        if (SapSameObject(child, parent)) return true;
        child = Media::VisualTreeHelper::GetParent(child);
    }
    return false;
}

bool SapFindButtonRepeater(FrameworkElement const& button,
                          SapItemsRepeater& repeater, UIElement& container) {
    DependencyObject child = button;
    for (int depth = 0; child && depth < 24; depth++) {
        auto parent = Media::VisualTreeHelper::GetParent(child);
        if (!parent) return false;
        repeater = parent.try_as<SapItemsRepeater>();
        if (repeater) {
            container = child.try_as<UIElement>();
            return !!container;
        }
        child = parent;
    }
    return false;
}

// A pooled element can remain Loaded and retain its former DataContext/index.
// Accept it only when the current index maps BACK to this exact visual object.
int SapCurrentItemIndex(SapItemsRepeater const& repeater, UIElement const& container) {
    auto source = repeater.ItemsSourceView();
    int count = source ? source.Count() : 0;
    int index = container ? repeater.GetElementIndex(container) : -1;
    if (index < 0 || index >= count ||
        !SapSameObject(repeater.TryGetElement(index), container)) return -1;
    return index;
}

bool SapVisibleWithin(FrameworkElement const& button, Controls::Grid const& host) {
    if (!button || !host || !button.IsLoaded() || !host.IsLoaded()) return false;
    DependencyObject current = button;
    for (int depth = 0; current && depth < 64; depth++) {
        if (auto element = current.try_as<UIElement>()) {
            if (element.Visibility() != Visibility::Visible || element.Opacity() <= 0)
                return false;
        }
        if (SapSameObject(current, host)) return true;
        current = Media::VisualTreeHelper::GetParent(current);
    }
    return false;
}

// Locate a known interface through QueryInterface, never by scanning arbitrary
// object memory. The vtable addresses and getters are resolved by upstream.
winrt::com_ptr<IUnknown> SapFindInterface(
    winrt::Windows::Foundation::IInspectable const& context, void* vtable) {
    if (!context || !vtable) return {};
    // First accept the interface actually returned by the ItemsSourceView.
    auto direct = static_cast<IUnknown*>(winrt::get_abi(context));
    if (*reinterpret_cast<void**>(direct) == vtable) {
        winrt::com_ptr<IUnknown> result;
        result.copy_from(direct);
        return result;
    }
    auto inspectable = context.as<::IInspectable>();
    ULONG count = 0;
    IID* ids = nullptr;
    if (FAILED(inspectable->GetIids(&count, &ids))) return {};
    auto freeIds = std::unique_ptr<IID, decltype(&CoTaskMemFree)>(ids, CoTaskMemFree);
    if (count > 256 || (!ids && count)) return {};
    for (ULONG i = 0; i < count; i++) {
        winrt::com_ptr<IUnknown> candidate;
        if (SUCCEEDED(inspectable->QueryInterface(ids[i], candidate.put_void())) &&
            candidate && *reinterpret_cast<void**>(candidate.get()) == vtable) {
            return candidate;
        }
    }
    return {};
}

std::vector<HWND> SapResolveContext(
    winrt::Windows::Foundation::IInspectable const& context, std::wstring& reason) {
    if (!context) { reason = L"no-view-model"; return {}; }
    if (!ITaskListWindowViewModel_get_TaskItem ||
        !TaskListGroupViewModel_ITaskbarAppItemViewModel_get_TaskGroup) {
        reason = L"model-symbols-unavailable"; return {};
    }
    reason = L"model-interface-unavailable";
    auto windowModel = SapFindInterface(context, ITaskListWindowViewModel_vftable);
    if (windowModel) {
        reason = L"single-window-read-failed";
        winrt::com_ptr<IUnknown> item;
        if (SUCCEEDED(ITaskListWindowViewModel_get_TaskItem(
                windowModel.get(), item.put_void())) && item) {
            if (auto hwnd = GetTaskItemWindow(item.get())) { reason = L"resolved-single"; return {hwnd}; }
        }
        return {};
    }

    auto groupModel = SapFindInterface(
        context, TaskListGroupViewModel_ITaskbarAppItemViewModel_vftable);
    if (!groupModel) return {};
    reason = L"group-read-failed";
    winrt::com_ptr<IUnknown> groupUnknown;
    if (FAILED(TaskListGroupViewModel_ITaskbarAppItemViewModel_get_TaskGroup(
            groupModel.get(), groupUnknown.put_void())) || !groupUnknown) return {};
    winrt::com_ptr<ITaskGroup> group;
    if (FAILED(groupUnknown->QueryInterface(IID_ITaskGroup, group.put_void())))
        return {};
    winrt::Windows::Foundation::Collections::IVectorView<
        winrt::Windows::Foundation::IInspectable> items;
    if (FAILED(group->get_Items(winrt::put_abi(items))) || !items) return {};
    auto count = items.Size();
    if (!count) { reason = L"resolved-pinned-or-empty"; return {}; }
    if (count > 512) return {};
    std::vector<HWND> result;
    result.reserve(count);
    for (uint32_t i = 0; i < count; i++) {
        auto item = items.GetAt(i);
        HWND hwnd = GetTaskItemWindow(static_cast<IUnknown*>(winrt::get_abi(item)));
        if (!hwnd) return {};  // Incomplete group: retain the original title.
        if (std::find(result.begin(), result.end(), hwnd) == result.end())
            result.push_back(hwnd);
    }
    reason = L"resolved-group";
    return result;
}

// A TaskListButton's DataContext is not necessarily its item. Resolve the
// currently realized item from the owning ItemsRepeater. Detached/recycled
// buttons must NEVER fall back to their old DataContext.
std::vector<HWND> SapGetButtonWindows(FrameworkElement const& button,
                                     std::wstring& reason) {
    SapItemsRepeater repeater{nullptr};
    UIElement container{nullptr};
    if (!SapFindButtonRepeater(button, repeater, container)) {
        reason = L"detached-button";
        return {};
    }
    int index = SapCurrentItemIndex(repeater, container);
    if (index < 0) {
        reason = L"recycled-or-unrealized-button";
        return {};
    }
    return SapResolveContext(repeater.ItemsSourceView().GetAt(index), reason);
}

void SapSetStatus(SapLabelEntry& entry, std::wstring status) {
    if (entry.lastStatus == status) return;
    entry.lastStatus = std::move(status);
    Wh_Log(L"button=%p state=%s", winrt::get_abi(entry.button.get()), entry.lastStatus.c_str());
}

bool SapIsSapWindow(HWND hwnd) {
    DWORD pid = 0;
    if (!GetWindowThreadProcessId(hwnd, &pid) || !pid) return false;
    auto found = g_sapWindowProcesses.find(hwnd);
    if (found != g_sapWindowProcesses.end() && found->second.pid == pid)
        return found->second.isSap;
    HANDLE process = OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION, FALSE, pid);
    if (!process) return false;  // Not cached; retried on the next check.
    std::wstring path(MAX_PATH, L'\0');
    DWORD length = static_cast<DWORD>(path.size());
    BOOL succeeded = QueryFullProcessImageNameW(process, 0, path.data(), &length);
    if (!succeeded && GetLastError() == ERROR_INSUFFICIENT_BUFFER) {
        path.resize(32768);
        length = static_cast<DWORD>(path.size());
        succeeded = QueryFullProcessImageNameW(process, 0, path.data(), &length);
    }
    CloseHandle(process);
    if (!succeeded) return false;
    path.resize(length);
    // Without a separator, npos + 1 is 0 and the whole string is used.
    bool isSap = g_sapSettings.processes.contains(
        SapLabels::UpperAscii(path.substr(path.rfind(L'\\') + 1)));
    g_sapWindowProcesses.insert_or_assign(hwnd, SapWindowProcess{pid, isSap});
    return isSap;
}

std::optional<SapLabels::Identity> SapGetWindowIdentity(HWND hwnd) {
    // GetWindowText reads another process's cached caption; no SAP Logon scripting,
    // injection into SAP Logon, server connection, or synchronous WM_GETTEXT needed.
    wchar_t title[4098];
    int length = GetWindowTextW(hwnd, title, ARRAYSIZE(title));
    if (length <= 0 || length > 4096) return std::nullopt;
    return SapLabels::Parse(std::wstring(title, length), *g_sapSettings.pattern,
                            g_sapSettings.allowedSids);
}

void SapRestoreLabel(SapLabelEntry& entry) {
    auto canvas = entry.canvas.get();
    if (canvas) {
        // Hide first even if the old host was destroyed or removal fails.
        canvas.Visibility(Visibility::Collapsed);
        auto parent = Media::VisualTreeHelper::GetParent(canvas);
        auto panel = parent ? parent.try_as<Controls::Panel>() : nullptr;
        if (panel) {
            uint32_t index;
            if (panel.Children().IndexOf(canvas, index)) panel.Children().RemoveAt(index);
        }
    }
    entry.canvas = {};
    entry.badge = {};
    entry.customLabel = {};
    entry.rendered = false;
}

void SapInvalidateRepeaterElement(SapItemsRepeater const& repeater,
                                  UIElement const& element, bool recycling) {
    if (g_unloading || g_sapOwnerThread != GetCurrentThreadId()) return;
    struct UpdateScope {
        bool previous = g_sapUpdating.exchange(true);
        ~UpdateScope() { g_sapUpdating = previous; }
    } updateScope;
    // Record invalidation only. This event can run inside native Measure while
    // an ancestor Grid is enumerating its children. Removing our sibling Canvas
    // here can invalidate that enumeration. Do not change XAML properties either.
    for (auto& entry : g_sapEntries) {
        if ((SapSameObject(entry.repeater.get(), repeater) &&
             SapSameObject(entry.container.get(), element)) ||
            SapIsDescendantOrSelf(entry.button.get(), element)) {
            entry.recycling = recycling;
            entry.resetPending = true;
            ++entry.revision;
        }
    }
    SapQueueRefresh();
}

void SapApplyPendingReset(SapLabelEntry& entry) {
    if (!entry.resetPending) return;
    entry.resetPending = false;
    try {
        SapRestoreLabel(entry);
    } catch (...) {
        entry.resetPending = true;
        throw;
    }
}

void SapWatchRepeater(SapItemsRepeater const& repeater) {
    if (!g_sapRepeaters) return;
    for (auto it = g_sapRepeaters->begin(); it != g_sapRepeaters->end();) {
        auto current = (*it)->repeater.get();
        if (!current) it = g_sapRepeaters->erase(it);
        else {
            if (SapSameObject(current, repeater)) return;
            ++it;
        }
    }
    auto subscription = std::make_unique<SapRepeaterSubscription>();
    subscription->repeater = winrt::make_weak(repeater);
    subscription->clearing = repeater.ElementClearing(winrt::auto_revoke,
        [](auto const& sender, auto const& args) {
            try { SapInvalidateRepeaterElement(sender, args.Element(), true); } catch (...) {}
        });
    subscription->prepared = repeater.ElementPrepared(winrt::auto_revoke,
        [](auto const& sender, auto const& args) {
            try { SapInvalidateRepeaterElement(sender, args.Element(), false); } catch (...) {}
        });
    subscription->indexChanged = repeater.ElementIndexChanged(winrt::auto_revoke,
        [](auto const& sender, auto const& args) {
            try { SapInvalidateRepeaterElement(sender, args.Element(), false); } catch (...) {}
        });
    g_sapRepeaters->push_back(std::move(subscription));
}

void SapUpdateLabel(SapLabelEntry& entry) {
    // Called only from the owner window's deferred refresh/timer. Clear a prior
    // binding even if clearing and preparation both happened before this tick.
    SapApplyPendingReset(entry);
    auto button = entry.button.get();
    // Templates and ancestors can change when moving to another monitor.
    auto panel = button ? SapFindOverlayHost(button) : nullptr;
    int budget = 128;
    auto icon = button ? SapFindDescendant(button, L"Icon", budget) : nullptr;
    if (!SapSameObject(entry.panel.get(), panel) || !SapSameObject(entry.icon.get(), icon)) {
        SapRestoreLabel(entry);
        entry.panel = panel ? winrt::make_weak(panel) : winrt::weak_ref<Controls::Grid>{};
        entry.icon = icon ? winrt::make_weak(icon) : winrt::weak_ref<FrameworkElement>{};
    }
    SapItemsRepeater repeater{nullptr};
    UIElement container{nullptr};
    bool attached = button && SapFindButtonRepeater(button, repeater, container);
    if (attached) {
        SapWatchRepeater(repeater);
        entry.repeater = winrt::make_weak(repeater);
        entry.container = winrt::make_weak(container);
    }
    auto revision = entry.revision;
    entry.otherApp = false;
    std::wstring text;
    std::wstring reason = L"disabled-or-unavailable";
    if (attached && !entry.recycling && SapVisibleWithin(button, panel) && icon &&
        g_sapSettings.pattern && !g_unloading) {
        auto windows = SapGetButtonWindows(button, reason);
        std::vector<std::optional<SapLabels::Identity>> identities;
        bool anySap = false;
        for (HWND hwnd : windows) {
            bool isSap = SapIsSapWindow(hwnd);
            anySap |= isSap;
            identities.push_back(isSap ? SapGetWindowIdentity(hwnd) : std::nullopt);
        }
        // A pinned button without windows stays checked: SAP Logon may start there.
        entry.otherApp = !windows.empty() && !anySap;
        text = SapLabels::FormatBadge(identities, g_sapSettings.showClient,
                                      g_sapSettings.showCount);
        if (!windows.empty() && text.empty()) reason = L"unrecognized-title-or-process";
    }
    if (text.empty()) {
        SapRestoreLabel(entry);
        SapSetStatus(entry, reason);
        return;
    }

    auto label = entry.customLabel.get();
    auto canvas = entry.canvas.get();
    auto badge = entry.badge.get();
    if (!label || !canvas || !badge) {
        SapRestoreLabel(entry);
        canvas = Controls::Canvas();
        canvas.Name(L"SapTaskbarBadgeLayer");
        canvas.IsHitTestVisible(false);
        Controls::Canvas::SetZIndex(canvas, 1000);
        // A zero-sized Canvas still renders its children (UWP Canvas contract).
        // Anchor its origin without contributing any requested layout size.
        // Do not wait for a positive ActualWidth/Height before adding content.
        canvas.Width(0);
        canvas.Height(0);
        canvas.HorizontalAlignment(HorizontalAlignment::Left);
        canvas.VerticalAlignment(VerticalAlignment::Top);
        badge = Controls::Border();
        badge.Name(L"SapTaskbarBadge");
        badge.IsHitTestVisible(false);
        label = Controls::TextBlock();
        label.Name(L"SapTaskbarLabel");
        label.IsHitTestVisible(false);
        label.TextWrapping(TextWrapping::NoWrap);
        label.TextTrimming(TextTrimming::CharacterEllipsis);
        label.TextAlignment(TextAlignment::Center);
        label.FontFamily(Media::FontFamily(L"Segoe UI"));
        label.FontWeight(winrt::Windows::UI::Text::FontWeights::Bold());
        label.LineStackingStrategy(LineStackingStrategy::BlockLineHeight);
        label.VerticalAlignment(VerticalAlignment::Center);
        Automation::AutomationProperties::SetAccessibilityView(
            canvas, Automation::Peers::AccessibilityView::Raw);
        badge.Child(label);
        canvas.Children().Append(badge);
        entry.canvas = winrt::make_weak(canvas);
        entry.badge = winrt::make_weak(badge);
        entry.customLabel = winrt::make_weak(label);
        panel.Children().Append(canvas);
    }
    // The layer is deliberately 0 x 0; only the button/icon need valid bounds.
    // TransformToVisual still accounts for its origin and the host Grid padding.
    auto buttonBounds = button.TransformToVisual(canvas).TransformBounds(
        {0, 0, static_cast<float>(button.ActualWidth()), static_cast<float>(button.ActualHeight())});
    // The layer lives in an ancestor Grid. Fit against the whole BUTTON, not
    // IconPanel (which can be only as tall as the icon on icon-only taskbars).
    double hostWidth = buttonBounds.Width, hostHeight = buttonBounds.Height;
    if (icon.Visibility() != Visibility::Visible || icon.ActualWidth() <= 0 ||
        icon.ActualHeight() <= 0 || hostWidth <= 0 || hostHeight <= 0) {
        badge.Visibility(Visibility::Collapsed);
        entry.rendered = false;
        SapSetStatus(entry, L"waiting-for-layout");
        return;
    }
    auto bounds = icon.TransformToVisual(canvas).TransformBounds(
        {0, 0, static_cast<float>(icon.ActualWidth()), static_cast<float>(icon.ActualHeight())});
    auto xamlRoot = button.XamlRoot();
    SapLabelEntry::RenderKey key{
        text,
        {buttonBounds.X, buttonBounds.Y, buttonBounds.Width, buttonBounds.Height},
        {bounds.X, bounds.Y, bounds.Width, bounds.Height},
        xamlRoot ? xamlRoot.RasterizationScale() : 1.0,
        g_sapSettings.revision};
    if (entry.rendered && entry.renderKey == key) return;
    entry.rendered = false;
    Controls::Grid::SetColumnSpan(canvas, std::max(1u, panel.ColumnDefinitions().Size()));
    Controls::Grid::SetRowSpan(canvas, std::max(1u, panel.RowDefinitions().Size()));
    double widthLimit = std::max(1.0, std::min(g_sapSettings.maxWidth, hostWidth - 4));
    label.Foreground(Media::SolidColorBrush(g_sapSettings.textColor));
    badge.Background(Media::SolidColorBrush(g_sapSettings.backgroundColor));
    badge.BorderBrush(Media::SolidColorBrush(g_sapSettings.borderColor));
    double border = g_sapSettings.borderWidth;
    badge.BorderThickness({border, border, border, border});
    badge.Padding({1, 0, 1, 0});
    double radius = g_sapSettings.cornerRadius;
    badge.CornerRadius({radius, radius, radius, radius});
    if (label.Text() != text) label.Text(text);
    label.FontSize(g_sapSettings.fontSize);
    label.LineHeight(g_sapSettings.fontSize + 1);
    label.Measure({10000, 1000});
    double contentWidth = std::max(1.0, widthLimit - border * 2 - 2);
    double desiredWidth = label.DesiredSize().Width;
    if (desiredWidth > contentWidth) {
        double fontSize = std::max(8.0, std::floor(g_sapSettings.fontSize * contentWidth / desiredWidth));
        label.FontSize(fontSize);
        label.LineHeight(fontSize + 1);
    }
    badge.MaxWidth(widthLimit);
    badge.Visibility(Visibility::Visible);
    // Clear dimensions from the preceding refresh before measuring new text.
    badge.Width(std::numeric_limits<double>::quiet_NaN());
    badge.Height(std::numeric_limits<double>::quiet_NaN());
    badge.Measure({static_cast<float>(widthLimit), 1000});
    auto desired = badge.DesiredSize();
    // Position only the badge. The icon keeps its native Windows position.
    auto layout = SapLabels::PlaceBadge(hostWidth, hostHeight,
        {bounds.X - buttonBounds.X, bounds.Y - buttonBounds.Y, bounds.Width, bounds.Height},
        desired.Width, desired.Height, g_sapSettings.offsetX, g_sapSettings.offsetY);
    if (entry.recycling || entry.revision != revision) {
        SapRestoreLabel(entry);
        return;
    }
    badge.Visibility(layout.visible ? Visibility::Visible : Visibility::Collapsed);
    if (layout.visible) {
        badge.Width(layout.width);
        badge.Height(layout.height);
        Controls::Canvas::SetLeft(badge, buttonBounds.X + layout.x);
        Controls::Canvas::SetTop(badge, buttonBounds.Y + layout.y);
    }
    auto state = layout.visible ? L"sap-visible"
                                 : L"insufficient-layout-space";
    if (entry.lastStatus != state) {
        Wh_Log(L"layout button=%.1fx%.1f icon=%.1fx%.1f badge=%.1fx%.1f layer=%.1fx%.1f",
            hostWidth, hostHeight, bounds.Width, bounds.Height, desired.Width, desired.Height,
            canvas.ActualWidth(), canvas.ActualHeight());
    }
    SapSetStatus(entry, state);
    entry.renderKey = std::move(key);
    // A new badge has no size until its first layout pass; draw it once more then.
    entry.rendered = badge.ActualWidth() > 0;
}

void SapRefreshLabels(bool fullPass) {
    // A skipped nested message is retried by the periodic timer.
    if (!SapCanRefreshOnCurrentThread()) return;
    g_sapUpdating = true;
    // Exceptions must never escape an Explorer callback or leave recursion locked.
    try {
        if (fullPass)
            std::erase_if(g_sapWindowProcesses,
                          [](auto const& item) { return !IsWindow(item.first); });
        for (auto it = g_sapEntries.begin(); it != g_sapEntries.end();) {
            try {
                if (fullPass || !it->otherApp || it->resetPending) SapUpdateLabel(*it);
            } catch (const winrt::hresult_error& error) {
                SapSetStatus(*it, L"HRESULT-" + std::to_wstring(static_cast<uint32_t>(error.code())));
                try { SapRestoreLabel(*it); } catch (...) {}
            } catch (...) {
                SapSetStatus(*it, L"unexpected-exception");
                try { SapRestoreLabel(*it); } catch (...) {}
            }
            if (!it->button.get() || !it->icon.get() || !it->panel.get())
                it = g_sapEntries.erase(it);
            else
                ++it;
        }
    } catch (...) {
        Wh_Log(L"SAP Logon label refresh failed; will retry");
    }
    g_sapUpdating = false;
}

LRESULT CALLBACK SapTaskbarSubclassProc(HWND hwnd, UINT msg, WPARAM wp, LPARAM lp,
                                       DWORD_PTR) {
    if (msg == kSapStopMessage) {
        StopSapLabels();
        return 1;
    }
    if (msg == kSapRefreshMessage) {
        g_sapRefreshQueued = false;
        if (!g_unloading) SapRefreshLabels(true);
        return 0;
    }
    if (msg == WM_TIMER && wp == g_sapTimerId) {
        ++g_sapTimerTicks;
        if (g_sapTimerTicks % kSapRedrawTicks == 0)
            for (auto& entry : g_sapEntries) entry.rendered = false;
        if (!g_unloading) SapRefreshLabels(g_sapTimerTicks % kSapFullPassTicks == 0);
        return 0;
    }
    if (msg == WM_NCDESTROY) {
        KillTimer(hwnd, g_sapTimerId);
        g_sapTimerId = 0;
        g_sapTaskbarWindow = nullptr;
        g_sapRefreshQueued = false;
        if (g_sapRepeaters) g_sapRepeaters->clear();
        for (auto& entry : g_sapEntries) {
            try { SapRestoreLabel(entry); } catch (...) {}
        }
        g_sapEntries.clear();
        WindhawkUtils::RemoveWindowSubclassFromAnyThread(hwnd, SapTaskbarSubclassProc);
    }
    return DefSubclassProc(hwnd, msg, wp, lp);
}

void TrackSapLabel(FrameworkElement button, Controls::Grid panel,
                   FrameworkElement icon) {
    if (g_unloading || g_sapUpdating || !icon) return;
    DWORD currentThread = GetCurrentThreadId();
    DWORD expected = 0;
    if (!g_sapOwnerThread.compare_exchange_strong(expected, currentThread) && expected != currentThread) {
        static std::atomic<bool> logged;
        if (!logged.exchange(true)) Wh_Log(L"Additional XAML thread not tracked: owner=%lu current=%lu", expected, currentThread);
        return;
    }
    try {
        if (!g_sapTimerId) {
            // STATIC belongs to Windows, so no class/window procedure remains
            // pointing into the mod DLL after the subclass is removed.
            HWND taskbar = CreateWindowExW(0, L"STATIC", L"SAP Logon badge owner", 0,
                0, 0, 0, 0, HWND_MESSAGE, nullptr, GetModuleHandleW(nullptr), nullptr);
            if (!taskbar) { g_sapOwnerThread = 0; Wh_Log(L"Owner window creation failed: %lu", GetLastError()); return; }
            if (!WindhawkUtils::SetWindowSubclassFromAnyThread(taskbar, SapTaskbarSubclassProc, 0)) {
                DestroyWindow(taskbar); g_sapOwnerThread = 0;
                Wh_Log(L"Owner window subclass failed"); return;
            }
            g_sapTaskbarWindow = taskbar;
            // No TIMERPROC: a queued WM_TIMER is harmless after removing subclass.
            g_sapTimerId = SetTimer(taskbar,
                reinterpret_cast<UINT_PTR>(&SapTaskbarSubclassProc), 1000, nullptr);
            if (!g_sapTimerId) {
                WindhawkUtils::RemoveWindowSubclassFromAnyThread(taskbar, SapTaskbarSubclassProc);
                g_sapTaskbarWindow = nullptr;
                DestroyWindow(taskbar);
                g_sapOwnerThread = 0;
                Wh_Log(L"Refresh timer creation failed");
                return;
            }
            Wh_Log(L"Watching XAML buttons on thread %lu; timer ready", currentThread);
        }
        for (auto& entry : g_sapEntries) {
            if (SapSameObject(entry.button.get(), button)) {
                // Keep one entry per BUTTON, not per cached icon/ancestor pair.
                SapQueueRefresh();
                return;
            }
        }
        SapLabelEntry entry;
        entry.button = winrt::make_weak(button);
        entry.panel = winrt::make_weak(panel);
        entry.icon = winrt::make_weak(icon);
        g_sapEntries.push_back(std::move(entry));
        // Discovery runs in native taskbar hooks, possibly during layout.
        SapQueueRefresh();
    } catch (...) {
        Wh_Log(L"Cannot track SAP Logon taskbar label");
    }
}

void StopSapLabels() {
    // Called on the observed XAML thread, after setting g_unloading.
    g_sapUpdating = true;
    g_sapRepeaters.reset();  // Revoke all callbacks before the mod DLL unloads.
    g_sapRefreshQueued = false;
    HWND owner = g_sapTaskbarWindow.exchange(nullptr);
    if (owner) {
        KillTimer(owner, g_sapTimerId);
        WindhawkUtils::RemoveWindowSubclassFromAnyThread(owner, SapTaskbarSubclassProc);
    }
    for (auto& entry : g_sapEntries) {
        try { SapRestoreLabel(entry); } catch (...) {}
    }
    g_sapEntries.clear();
    g_sapTimerId = 0;
    if (owner) DestroyWindow(owner);
    g_sapOwnerThread = 0;
    g_sapUpdating = false;
    Wh_Log(L"Badges removed; cleanup complete");
}

void LoadSapSettings() {
    // Runs in Wh_ModInit before any refresh, later only on the taskbar UI thread.
    ++g_sapSettings.revision;
    g_sapWindowProcesses.clear();
    auto format = WindhawkUtils::StringSetting::make(L"sapLabelFormat");
    g_sapSettings.showClient = wcscmp(format.get(), L"sidClient") == 0;
    g_sapSettings.showCount = Wh_GetIntSetting(L"sapShowCount") != 0;
    g_sapSettings.fontSize = std::clamp(Wh_GetIntSetting(L"sapFontSize"), 8, 24);
    g_sapSettings.maxWidth = std::clamp(Wh_GetIntSetting(L"sapMaxWidth"), 16, 160);
    g_sapSettings.borderWidth = std::clamp(Wh_GetIntSetting(L"sapBorderWidth"), 0, 3);
    g_sapSettings.cornerRadius = std::clamp(Wh_GetIntSetting(L"sapCornerRadius"), 0, 12);
    g_sapSettings.offsetX = std::clamp(Wh_GetIntSetting(L"sapOffsetX"), -40, 40);
    g_sapSettings.offsetY = std::clamp(Wh_GetIntSetting(L"sapOffsetY"), -40, 40);
    auto readColor = [](PCWSTR name, SapLabels::Rgba fallback) {
        auto value = WindhawkUtils::StringSetting::make(name);
        auto color = SapLabels::ParseColor(value.get());
        if (!color) Wh_Log(L"Invalid color in %s; using default", name);
        auto c = color.value_or(fallback);
        return winrt::Windows::UI::Color{c.a, c.r, c.g, c.b};
    };
    g_sapSettings.textColor = readColor(L"sapTextColor", {255, 0, 255, 0});
    g_sapSettings.backgroundColor = readColor(L"sapBackgroundColor", {255, 16, 16, 16});
    g_sapSettings.borderColor = readColor(L"sapBorderColor", {255, 0, 255, 0});
    g_sapSettings.pattern.reset();
    auto pattern = WindhawkUtils::StringSetting::make(L"sapTitlePattern");
    try {
        g_sapSettings.pattern.emplace(*pattern.get() ? pattern.get() : SapLabels::kDefaultPattern,
            std::regex_constants::ECMAScript | std::regex_constants::optimize);
        if (g_sapSettings.pattern->mark_count() < 1) {
            g_sapSettings.pattern.reset();
            Wh_Log(L"SAP Logon title pattern needs capture group 1 = SID, optional group 2 = client");
        }
    } catch (const std::regex_error&) {
        Wh_Log(L"Invalid SAP Logon title pattern; retaining native labels");
    }
    auto loadList = [](PCWSTR setting, std::set<std::wstring>& target) {
        target.clear();
        for (int i = 0; i < 256; i++) {
            auto value = WindhawkUtils::StringSetting::make(setting, i);
            if (!*value.get()) break;
            target.insert(SapLabels::UpperAscii(value.get()));
        }
    };
    loadList(L"sapProcesses[%d]", g_sapSettings.processes);
    loadList(L"sapAllowedSids[%d]", g_sapSettings.allowedSids);
}

// Discovery patterns from m417z's Taskbar Labels 1.5.1. No layout or grouping hooks.
FrameworkElement SapFindDescendant(FrameworkElement const& parent, PCWSTR name,
                                   int& budget, int depth) {
    if (!parent || depth > 12 || budget <= 0) return nullptr;
    int count = Media::VisualTreeHelper::GetChildrenCount(parent);
    for (int i = 0; i < count && budget-- > 0; i++) {
        auto child = Media::VisualTreeHelper::GetChild(parent, i).try_as<FrameworkElement>();
        if (!child) continue;
        if (child.Name() == name) return child;
        if (child.Name() == L"SapTaskbarBadgeLayer") continue;
        if (auto match = SapFindDescendant(child, name, budget, depth + 1)) return match;
    }
    return nullptr;
}

Controls::Grid SapFindOverlayHost(FrameworkElement const& button) {
    DependencyObject current = Media::VisualTreeHelper::GetParent(button);
    for (int i = 0; current && i < 24; i++) {
        if (auto grid = current.try_as<Controls::Grid>()) return grid;
        current = Media::VisualTreeHelper::GetParent(current);
    }
    return nullptr;
}

void SapTrackButton(FrameworkElement const& button) {
    if (g_unloading || g_sapUpdating || !button) return;
    static std::atomic<bool> observed;
    if (!observed.exchange(true)) Wh_Log(L"XAML button hook reached: %s", winrt::get_class_name(button).c_str());
    int budget = 128;
    auto icon = SapFindDescendant(button, L"Icon", budget);
    auto host = SapFindOverlayHost(button);
    if (!icon || !host) {
        static std::atomic<bool> logged;
        if (!logged.exchange(true)) Wh_Log(L"Button tree incomplete: icon=%d ancestorGrid=%d", !!icon, !!host);
        return;
    }
    TrackSapLabel(button, host, icon);
}

FrameworkElement SapGetFrameworkElement(void* implementation) {
    // Same TaskListButton/TaskbarFrame ABI offset as upstream 1.5.1.
    winrt::Windows::Foundation::IUnknown unknown;
    winrt::copy_from_abi(unknown, static_cast<void**>(implementation) + 3);
    return unknown.as<FrameworkElement>();
}

using ButtonUpdate_t = void(WINAPI*)(void*);
ButtonUpdate_t TaskListButton_UpdateVisualStates_Original;
void WINAPI TaskListButton_UpdateVisualStates_Hook(void* self) {
    SapNativeCallbackScope callbackScope;
    TaskListButton_UpdateVisualStates_Original(self);
    try { SapTrackButton(SapGetFrameworkElement(self)); }
    catch (const winrt::hresult_error& error) {
        static std::atomic<bool> logged;
        if (!logged.exchange(true)) Wh_Log(L"Button hook HRESULT=0x%08X", static_cast<unsigned>(error.code()));
    } catch (...) { Wh_Log(L"Button hook unexpected exception"); }
}

ButtonUpdate_t TaskListButton_UpdateButtonPadding_Original;
void WINAPI TaskListButton_UpdateButtonPadding_Hook(void* self) {
    SapNativeCallbackScope callbackScope;
    TaskListButton_UpdateButtonPadding_Original(self);
    try { SapTrackButton(SapGetFrameworkElement(self)); } catch (...) {}
}

ButtonUpdate_t TaskListButton_UpdateBadgeSize_Original;
void WINAPI TaskListButton_UpdateBadgeSize_Hook(void* self) {
    SapNativeCallbackScope callbackScope;
    TaskListButton_UpdateBadgeSize_Original(self);
    try { SapTrackButton(SapGetFrameworkElement(self)); } catch (...) {}
}

ButtonUpdate_t TaskbarFrame_OnTaskbarLayoutChildBoundsChanged_Original;
void WINAPI TaskbarFrame_OnTaskbarLayoutChildBoundsChanged_Hook(void* self) {
    SapNativeCallbackScope callbackScope;
    TaskbarFrame_OnTaskbarLayoutChildBoundsChanged_Original(self);
    if (g_unloading || g_sapUpdating) return;
    try {
        auto frame = SapGetFrameworkElement(self);
        auto root = FindChildByName(frame, L"RootGrid");
        if (!root) root = FindChildByName(frame, L"TaskbarFrameBorder");
        if (!root) return;
        auto element = FindChildByName(root, L"TaskbarFrameRepeater");
        auto repeater = element.try_as<winrt::Microsoft::UI::Xaml::Controls::ItemsRepeater>();
        if (!repeater) return;
        auto source = repeater.ItemsSourceView();
        if (!source) return;
        for (int i = 0; i < source.Count(); i++) {
            auto child = repeater.TryGetElement(i).try_as<FrameworkElement>();
            if (child && child.Name() == L"TaskListButton") SapTrackButton(child);
        }
    } catch (...) {}
}

bool InitSapTaskbarHooks(HMODULE module) {
    // Taskbar.View.dll, ExplorerExtensions.dll
    WindhawkUtils::SYMBOL_HOOK taskbarViewHooks[] = {
        {
            {LR"(private: void __cdecl winrt::Taskbar::implementation::TaskListButton::UpdateVisualStates(void))"},
            &TaskListButton_UpdateVisualStates_Original, TaskListButton_UpdateVisualStates_Hook,
        },
        {
            {LR"(private: void __cdecl winrt::Taskbar::implementation::TaskListButton::UpdateButtonPadding(void))"},
            &TaskListButton_UpdateButtonPadding_Original, TaskListButton_UpdateButtonPadding_Hook, true,
        },
        {
            {LR"(private: void __cdecl winrt::Taskbar::implementation::TaskListButton::UpdateBadgeSize(void))"},
            &TaskListButton_UpdateBadgeSize_Original, TaskListButton_UpdateBadgeSize_Hook, true,
        },
        {
            {LR"(private: void __cdecl winrt::Taskbar::implementation::TaskbarFrame::OnTaskbarLayoutChildBoundsChanged(void))"},
            &TaskbarFrame_OnTaskbarLayoutChildBoundsChanged_Original,
            TaskbarFrame_OnTaskbarLayoutChildBoundsChanged_Hook, true,
        },
        {
            {LR"(const winrt::impl::produce<struct winrt::Taskbar::implementation::TaskListWindowViewModel,struct winrt::Taskbar::ITaskListWindowViewModel>::`vftable')"},
            &ITaskListWindowViewModel_vftable, nullptr, true,
        },
        {
            {LR"(public: virtual int __cdecl winrt::impl::produce<struct winrt::Taskbar::implementation::TaskListWindowViewModel,struct winrt::Taskbar::ITaskListWindowViewModel>::get_TaskItem(void * *))"},
            &ITaskListWindowViewModel_get_TaskItem, nullptr, true,
        },
        {
            {LR"(const winrt::impl::produce<struct winrt::Taskbar::implementation::TaskListGroupViewModel,struct winrt::Taskbar::ITaskbarAppItemViewModel>::`vftable')"},
            &TaskListGroupViewModel_ITaskbarAppItemViewModel_vftable, nullptr, true,
        },
        {
            {LR"(public: virtual int __cdecl winrt::impl::produce<struct winrt::Taskbar::implementation::TaskListGroupViewModel,struct winrt::Taskbar::ITaskbarAppItemViewModel>::get_TaskGroup(void * *))"},
            &TaskListGroupViewModel_ITaskbarAppItemViewModel_get_TaskGroup, nullptr, true,
        },
    };
    if (!WindhawkUtils::HookSymbols(module, taskbarViewHooks, ARRAYSIZE(taskbarViewHooks))) {
        Wh_Log(L"Required UI hook symbols could not be resolved");
        return false;
    }
    Wh_Log(L"UI hooks ready; windowModel=%d windowGetter=%d groupModel=%d groupGetter=%d",
        !!ITaskListWindowViewModel_vftable, !!ITaskListWindowViewModel_get_TaskItem,
        !!TaskListGroupViewModel_ITaskbarAppItemViewModel_vftable,
        !!TaskListGroupViewModel_ITaskbarAppItemViewModel_get_TaskGroup);
    return true;
}

HMODULE GetTaskbarViewModuleHandle() {
    HMODULE module = GetModuleHandleW(L"Taskbar.View.dll");
    return module ? module : GetModuleHandleW(L"ExplorerExtensions.dll");
}

using LoadLibraryExW_t = decltype(&LoadLibraryExW);
LoadLibraryExW_t LoadLibraryExW_Original;
HMODULE WINAPI LoadLibraryExW_Hook(LPCWSTR name, HANDLE file, DWORD flags) {
    HMODULE result = LoadLibraryExW_Original(name, file, flags);
    if (result && !g_unloading && !g_taskbarViewDllLoaded &&
        result == GetTaskbarViewModuleHandle() && !g_taskbarViewDllLoaded.exchange(true)) {
        if (InitSapTaskbarHooks(result)) Wh_ApplyHookOperations();
    }
    return result;
}

BOOL Wh_ModInit() {
    LoadSapSettings();
    if (HMODULE module = GetTaskbarViewModuleHandle()) {
        g_taskbarViewDllLoaded = true;
        return InitSapTaskbarHooks(module);
    }
    Wh_Log(L"Waiting for Taskbar.View.dll or ExplorerExtensions.dll");
    auto function = reinterpret_cast<LoadLibraryExW_t>(GetProcAddress(
        GetModuleHandleW(L"kernelbase.dll"), "LoadLibraryExW"));
    return function && WindhawkUtils::SetFunctionHook(
        function, LoadLibraryExW_Hook, &LoadLibraryExW_Original);
}

void Wh_ModAfterInit() {
    if (!g_taskbarViewDllLoaded) {
        if (auto module = GetTaskbarViewModuleHandle()) {
            if (!g_taskbarViewDllLoaded.exchange(true) && InitSapTaskbarHooks(module))
                Wh_ApplyHookOperations();
        }
    }
    // Refresh existing buttons without overriding any Windows settings.
    if (auto hwnd = FindCurrentProcessTaskbarWnd())
        SendMessageW(hwnd, WM_SETTINGCHANGE, 0, 0);
}

void Wh_ModBeforeUninit() {
    g_unloading = true;
    HWND hwnd = g_sapTaskbarWindow;
    // The existing owner subclass already runs on the correct XAML thread.
    // Revoke lifecycle callbacks synchronously before unloading this DLL.
    if (hwnd && SendMessageW(hwnd, kSapStopMessage, 0, 0) == 1)
        return;
    if (g_sapTaskbarWindow) {
        KillTimer(g_sapTaskbarWindow, g_sapTimerId);
        WindhawkUtils::RemoveWindowSubclassFromAnyThread(
            g_sapTaskbarWindow, SapTaskbarSubclassProc);
        Wh_Log(L"Restart Explorer if badge cleanup could not run");
    }
}

void Wh_ModUninit() {}

void Wh_ModSettingsChanged() {
    HWND hwnd = g_sapTaskbarWindow;
    if (!hwnd) hwnd = FindCurrentProcessTaskbarWnd();
    if (!hwnd || !RunFromWindowThread(hwnd, [](PVOID) {
            LoadSapSettings();
            SapQueueRefresh();
        }, nullptr)) {
        Wh_Log(L"Settings could not be applied; reload the mod");
    }
}

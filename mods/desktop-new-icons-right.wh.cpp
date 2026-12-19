// ==WindhawkMod==
// @id              desktop-new-icons-right
// @name            New Desktop Icons on Right
// @description     Places newly created desktop icons from the top-right downward
// @version         1.1.0
// @author          Nicholas
// @github          https://github.com/Nicholas-Yoon
// @include         explorer.exe
// @architecture    x86-64
// @compilerOptions -lcomctl32 -lshell32 -lole32 -loleaut32 -luuid
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# New Desktop Icons on Right

New files and folders created or moved into the user or public Desktop folder
are placed in the first available slot starting at the upper-right edge of the
primary monitor's work area. Slots are filled top to bottom, then right to left.
Existing icons are not rearranged on enable, refresh, or rename.

Explorer initially places a new icon normally. This mod moves it approximately
two seconds after the creation notification, once the desktop is ready. Files
dropped at a chosen position are also moved. Movement waits for mouse dragging
and label editing to finish. Retries are limited; a full desktop, unavailable
view, or missing shell notification may leave an item where Explorer placed it.

**Turn off View > Auto arrange icons** on the desktop for this mod to work.
The mod never changes that setting. Align icons to grid is supported on a
best-effort basis. Only the primary monitor is used for new positions.

## Relation to Desktop Icon Arrangement

[Desktop Icon Arrangement](https://windhawk.net/mods/desktop-icon-arrangement)
places new icons in columns relative to existing icons or a configured starting
column. This mod instead prioritizes the right edge of the primary screen and
fills toward the left, regardless of where existing icons are placed. Both
provide related functionality; avoid enabling both at the same time. Whether
this right-edge mode belongs in the existing mod is up to its author and the
Windhawk maintainer.
*/
// ==/WindhawkModReadme==

#include <windows.h>
#include <commctrl.h>
#include <shlobj.h>
#include <shobjidl.h>
#include <shlguid.h>
#include <exdisp.h>
#include <servprov.h>
#include <oleauto.h>
#include <windhawk_utils.h>

#include <algorithm>
#include <atomic>
#include <cstdlib>
#include <cwchar>
#include <deque>
#include <memory>
#include <mutex>
#include <string>
#include <type_traits>
#include <utility>
#include <vector>

namespace {

constexpr UINT kTimerInterval = 250;
constexpr ULONGLONG kStableDelay = 2000;
constexpr ULONGLONG kRetryDelay = 1000;
constexpr ULONGLONG kMaxPendingAge = 60000;
constexpr unsigned kMaxAttempts = 5;
constexpr unsigned kMaxRegistrationAttempts = 5;
constexpr ULONGLONG kDuplicateWindow = 15000;
constexpr size_t kMaxRecent = 512;

std::atomic<bool> g_stopping{false};
UINT g_controlMessage = 0;
UINT g_shellMessage = 0;

struct TaskMemDeleter {
    template <typename T>
    void operator()(T* p) const noexcept { CoTaskMemFree(p); }
};

using AbsolutePidl =
    std::unique_ptr<std::remove_pointer_t<PIDLIST_ABSOLUTE>, TaskMemDeleter>;
using ChildPidl =
    std::unique_ptr<std::remove_pointer_t<PITEMID_CHILD>, TaskMemDeleter>;

template <typename T>
class ComPtr {
public:
    ComPtr() = default;
    ~ComPtr() { if (ptr_) ptr_->Release(); }
    ComPtr(const ComPtr&) = delete;
    ComPtr& operator=(const ComPtr&) = delete;
    T* operator->() const { return ptr_; }
    T* Get() const { return ptr_; }
    explicit operator bool() const { return ptr_ != nullptr; }
    T** Put() { if (ptr_) ptr_->Release(); ptr_ = nullptr; return &ptr_; }
private:
    T* ptr_ = nullptr;
};

struct Identity {
    AbsolutePidl pidl;
    std::wstring path;
};

struct Notification {
    LONG event = 0;
    Identity first;
    Identity second;
    ULONGLONG received = 0;
};

struct PendingItem {
    Identity identity;
    ULONGLONG created = 0;
    ULONGLONG due = 0;
    unsigned attempts = 0;
    bool checkRetryAnchor = false;
    POINT retryAnchor{};
};

struct RecentItem {
    Identity identity;
    ULONGLONG until = 0;
};

struct DesktopState {
    explicit DesktopState(HWND hwnd) : window(hwnd) {}
    HWND window;
    // All mutable state below belongs exclusively to the desktop UI thread.
    bool active = false;
    bool timerRunning = false;
    bool processing = false;
    ULONG registrations[2] = {};
    bool registrationReady[2] = {};
    unsigned registrationAttempts = 0;
    ULONGLONG registrationDue = 0;
    std::wstring roots[2];
    std::deque<Notification> notifications;
    std::deque<PendingItem> pending;
    std::deque<RecentItem> recent;
    UINT_PTR TimerId() const { return reinterpret_cast<UINT_PTR>(this); }
};

// Only protect the publication of the current state, never Shell/Win32 calls.
std::mutex g_stateMutex;
std::shared_ptr<DesktopState> g_state;

std::shared_ptr<DesktopState> GetState(HWND hwnd = nullptr) {
    std::lock_guard<std::mutex> lock(g_stateMutex);
    if (g_state && (!hwnd || g_state->window == hwnd)) return g_state;
    return {};
}

void ForgetState(const std::shared_ptr<DesktopState>& state) {
    std::lock_guard<std::mutex> lock(g_stateMutex);
    if (g_state == state) g_state.reset();
}

bool ClassIs(HWND hwnd, PCWSTR expected) {
    wchar_t name[128] = {};
    return hwnd && GetClassNameW(hwnd, name, ARRAYSIZE(name)) &&
           wcscmp(name, expected) == 0;
}

bool IsDesktopFolderView(HWND hwnd) {
    if (!ClassIs(hwnd, L"SysListView32")) return false;
    HWND parent = GetParent(hwnd);
    HWND host = parent ? GetParent(parent) : nullptr;
    if (!ClassIs(parent, L"SHELLDLL_DefView") ||
        (!ClassIs(host, L"Progman") && !ClassIs(host, L"WorkerW"))) return false;
    wchar_t title[64] = {};
    GetWindowTextW(hwnd, title, ARRAYSIZE(title));
    DWORD pid = 0;
    GetWindowThreadProcessId(hwnd, &pid);
    return wcscmp(title, L"FolderView") == 0 && pid == GetCurrentProcessId();
}

HWND FindDesktopListView() {
    auto findUnder = [](HWND host) -> HWND {
        HWND view = FindWindowExW(host, nullptr, L"SHELLDLL_DefView", nullptr);
        HWND list = view ? FindWindowExW(view, nullptr, L"SysListView32",
                                         L"FolderView") : nullptr;
        return IsDesktopFolderView(list) ? list : nullptr;
    };
    if (HWND progman = FindWindowW(L"Progman", nullptr)) {
        if (HWND list = findUnder(progman)) return list;
    }
    for (HWND worker = nullptr;
         (worker = FindWindowExW(nullptr, worker, L"WorkerW", nullptr));) {
        if (HWND list = findUnder(worker)) return list;
    }
    return nullptr;
}

bool SamePath(const std::wstring& a, const std::wstring& b) {
    return !a.empty() && !b.empty() &&
           CompareStringOrdinal(a.c_str(), -1, b.c_str(), -1, TRUE) ==
               CSTR_EQUAL;
}

std::wstring NormalizePath(std::wstring path) {
    for (auto& c : path) if (c == L'/') c = L'\\';
    while (path.size() > 3 && path.back() == L'\\') path.pop_back();
    return path;
}

std::wstring PidlPath(PCIDLIST_ABSOLUTE pidl) {
    if (!pidl) return {};
    PWSTR raw = nullptr;
    HRESULT hr = SHGetNameFromIDList(pidl, SIGDN_FILESYSPATH, &raw);
    std::unique_ptr<wchar_t, TaskMemDeleter> path(raw);
    return SUCCEEDED(hr) && path ? NormalizePath(path.get()) : std::wstring{};
}

bool SameIdentity(const Identity& a, const Identity& b) {
    // The physical-folder and merged Desktop namespace PIDLs may differ.
    return (a.pidl && b.pidl && ILIsEqual(a.pidl.get(), b.pidl.get())) ||
           SamePath(a.path, b.path);
}

bool IsDesktopChild(const DesktopState& state, const Identity& identity) {
    const auto slash = identity.path.find_last_of(L'\\');
    if (slash == std::wstring::npos) return false;
    std::wstring parent = NormalizePath(identity.path.substr(0, slash + 1));
    return SamePath(parent, state.roots[0]) || SamePath(parent, state.roots[1]);
}

bool MouseBusy() {
    return (GetAsyncKeyState(VK_LBUTTON) & 0x8000) ||
           (GetAsyncKeyState(VK_RBUTTON) & 0x8000) ||
           (GetAsyncKeyState(VK_MBUTTON) & 0x8000);
}

bool InteractionBusy(HWND hwnd) {
    return MouseBusy() || ListView_GetEditControl(hwnd) != nullptr;
}

bool Alive(const DesktopState& state) {
    return state.active && !g_stopping && IsWindow(state.window);
}

void StopTimer(DesktopState& state) {
    if (state.timerRunning) {
        KillTimer(state.window, state.TimerId());
        state.timerRunning = false;
    }
}

void StartTimer(DesktopState& state) {
    if (!Alive(state) || state.timerRunning) return;
    if (SetTimer(state.window, state.TimerId(), kTimerInterval, nullptr)) {
        state.timerRunning = true;
    } else {
        Wh_Log(L"Pending timer failed: %lu", GetLastError());
        state.notifications.clear();
        state.pending.clear();
    }
}

bool RegisterFolder(DesktopState& state, unsigned index,
                    REFKNOWNFOLDERID folderId) {
    // Resolve the physical directory, not the virtual merged Desktop root.
    PWSTR rawPath = nullptr;
    HRESULT hr = SHGetKnownFolderPath(folderId, 0, nullptr, &rawPath);
    std::unique_ptr<wchar_t, TaskMemDeleter> knownPath(rawPath);
    if (FAILED(hr) || !knownPath) return false;
    auto root = NormalizePath(knownPath.get());
    if (root.empty() || !Alive(state)) return false;

    PIDLIST_ABSOLUTE raw = nullptr;
    hr = SHParseDisplayName(root.c_str(), nullptr, &raw, 0, nullptr);
    AbsolutePidl folder(raw);
    if (FAILED(hr) || !folder || !Alive(state)) return false;

    // If the two desktop locations resolve to the same folder, watch it once.
    if (index == 1 && SamePath(root, state.roots[0]) &&
        state.registrations[0]) return true;

    SHChangeNotifyEntry entry{folder.get(), FALSE};
    constexpr LONG events = SHCNE_CREATE | SHCNE_MKDIR | SHCNE_DELETE |
                            SHCNE_RMDIR | SHCNE_RENAMEITEM | SHCNE_RENAMEFOLDER;
    ULONG id = SHChangeNotifyRegister(
        state.window, SHCNRF_ShellLevel | SHCNRF_InterruptLevel |
                      SHCNRF_NewDelivery,
        events, g_shellMessage, 1, &entry);
    if (!id) return false;
    if (!Alive(state)) {
        SHChangeNotifyDeregister(id);
        return false;
    }
    state.roots[index] = std::move(root);
    state.registrations[index] = id;
    Wh_Log(L"Watching desktop folder: %ls", state.roots[index].c_str());
    return true;
}

bool RegistrationPending(const DesktopState& state) {
    return (!state.registrationReady[0] || !state.registrationReady[1]) &&
           state.registrationAttempts < kMaxRegistrationAttempts;
}

void TryRegisterFolders(DesktopState& state) {
    if (!Alive(state) || !RegistrationPending(state)) return;
    ++state.registrationAttempts;
    if (!state.registrationReady[0]) {
        state.registrationReady[0] = RegisterFolder(state, 0, FOLDERID_Desktop);
        if (!state.registrationReady[0])
            Wh_Log(L"Failed to register user Desktop notifications (attempt %u)",
                   state.registrationAttempts);
    }
    if (Alive(state) && !state.registrationReady[1]) {
        state.registrationReady[1] = RegisterFolder(state, 1, FOLDERID_PublicDesktop);
        if (!state.registrationReady[1])
            Wh_Log(L"Failed to register public Desktop notifications (attempt %u)",
                   state.registrationAttempts);
    }
    state.registrationDue = GetTickCount64() + kStableDelay;
}

void StartNotifications(DesktopState& state) {
    if (state.active || g_stopping) return;
    state.active = true;
    TryRegisterFolders(state);
    // Explorer may not have finished initializing at sign-in. Retry briefly,
    // then go idle; never run a perpetual discovery/registration timer.
    if (RegistrationPending(state)) StartTimer(state);
}

void StopNotifications(DesktopState& state) {
    state.active = false;
    StopTimer(state);
    for (ULONG& id : state.registrations) {
        if (id) {
            SHChangeNotifyDeregister(id);
            id = 0;
        }
    }
    state.notifications.clear();
    state.pending.clear();
    state.recent.clear();
}

// Copy PIDLs before unlocking Shell-owned notification memory. No view scan
// or positioning is performed in the notification callback.
void ReceiveNotification(DesktopState& state, WPARAM wParam, LPARAM lParam) {
    PIDLIST_ABSOLUTE* pidls = nullptr;
    LONG event = 0;
    HANDLE lock = SHChangeNotification_Lock(reinterpret_cast<HANDLE>(wParam),
        static_cast<DWORD>(lParam), &pidls, &event);
    if (!lock) return;
    Notification notification;
    notification.event = event & ~static_cast<LONG>(SHCNE_INTERRUPT);
    notification.received = GetTickCount64();
    if (pidls && pidls[0]) notification.first.pidl.reset(ILCloneFull(pidls[0]));
    if (pidls && pidls[1]) notification.second.pidl.reset(ILCloneFull(pidls[1]));
    SHChangeNotification_Unlock(lock);

    if (!Alive(state) || !notification.first.pidl) return;
    state.notifications.push_back(std::move(notification));
    StartTimer(state);
}

template <typename Container, typename Predicate>
void EraseIf(Container& container, Predicate pred) {
    container.erase(std::remove_if(container.begin(), container.end(), pred),
                    container.end());
}

void PruneRecent(DesktopState& state, ULONGLONG now) {
    EraseIf(state.recent, [now](const RecentItem& item) {
        return item.until <= now;
    });
}

void Remember(DesktopState& state, Identity identity, ULONGLONG now) {
    EraseIf(state.recent, [&](const RecentItem& item) {
        return SameIdentity(item.identity, identity);
    });
    while (state.recent.size() >= kMaxRecent) state.recent.pop_front();
    state.recent.push_back({std::move(identity), now + kDuplicateWindow});
}

void QueueNew(DesktopState& state, Identity identity, ULONGLONG received) {
    if (!IsDesktopChild(state, identity)) return;
    auto same = [&](const auto& item) {
        return SameIdentity(item.identity, identity);
    };
    if (std::any_of(state.pending.begin(), state.pending.end(), same) ||
        std::any_of(state.recent.begin(), state.recent.end(), same)) return;
    Wh_Log(L"New desktop item: %ls", identity.path.c_str());
    state.pending.push_back({std::move(identity), received,
                             received + kStableDelay, 0});
}

void Cancel(DesktopState& state, const Identity& identity) {
    EraseIf(state.pending, [&](const PendingItem& item) {
        return SameIdentity(item.identity, identity);
    });
    EraseIf(state.recent, [&](const RecentItem& item) {
        return SameIdentity(item.identity, identity);
    });
}

void ApplyNotification(DesktopState& state, Notification notification) {
    notification.first.path = PidlPath(notification.first.pidl.get());
    notification.second.path = PidlPath(notification.second.pidl.get());
    if (!Alive(state)) return;
    const LONG event = notification.event;
    const bool fromDesktop = IsDesktopChild(state, notification.first);
    const bool toDesktop = IsDesktopChild(state, notification.second);

    if (event & (SHCNE_RENAMEITEM | SHCNE_RENAMEFOLDER)) {
        if (!notification.second.pidl) return;
        // A rename within Desktop does not make an existing item new.
        // Only carry an already pending (newly created) item to its new PIDL.
        if (toDesktop) {
            auto pending = std::find_if(state.pending.begin(), state.pending.end(),
                [&](const PendingItem& item) {
                    return SameIdentity(item.identity, notification.first);
                });
            if (pending != state.pending.end()) {
                PendingItem item = std::move(*pending);
                state.pending.erase(pending);
                Cancel(state, notification.second);
                item.identity = std::move(notification.second);
                item.due = GetTickCount64() + kStableDelay;
                item.checkRetryAnchor = false;
                state.pending.push_back(std::move(item));
                return;
            }
            auto recent = std::find_if(state.recent.begin(), state.recent.end(),
                [&](const RecentItem& item) {
                    return SameIdentity(item.identity, notification.first);
                });
            if (recent != state.recent.end()) {
                RecentItem item = std::move(*recent);
                state.recent.erase(recent);
                Cancel(state, notification.second);
                item.identity = std::move(notification.second);
                state.recent.push_back(std::move(item));
                return;
            }
            // A file moved from another folder is new to this Desktop.
            // Do not infer a creation when the old path is unknown.
            if (!fromDesktop && !notification.first.path.empty()) {
                QueueNew(state, std::move(notification.second), notification.received);
            } else if (fromDesktop) {
                // A duplicate CREATE for this rename may arrive from another
                // notification source. Do not reposition that existing icon.
                Cancel(state, notification.second);
                Remember(state, std::move(notification.second), GetTickCount64());
            }
        } else {
            Cancel(state, notification.first);
        }
    } else if (event & (SHCNE_DELETE | SHCNE_RMDIR)) {
        Cancel(state, notification.first);
    } else if (event & (SHCNE_CREATE | SHCNE_MKDIR)) {
        QueueNew(state, std::move(notification.first), notification.received);
    }
}

// Obtain the documented Shell folder-view interface for the desktop. This
// executes on Explorer's desktop UI thread, which already owns a COM apartment.
bool GetDesktopFolderView(HWND listView, ComPtr<IFolderView2>& result) {
    ComPtr<IShellWindows> windows;
    if (FAILED(CoCreateInstance(CLSID_ShellWindows, nullptr, CLSCTX_LOCAL_SERVER,
                               IID_PPV_ARGS(windows.Put()))) || !windows)
        return false;

    VARIANT location = {}, empty = {};
    location.vt = VT_I4;
    location.lVal = CSIDL_DESKTOP;
    long desktopWindow = 0;
    ComPtr<IDispatch> dispatch;
    if (FAILED(windows->FindWindowSW(&location, &empty, SWC_DESKTOP,
                                    &desktopWindow, SWFO_NEEDDISPATCH,
                                    dispatch.Put())) || !dispatch) return false;
    ComPtr<IServiceProvider> provider;
    if (FAILED(dispatch->QueryInterface(IID_PPV_ARGS(provider.Put()))) ||
        !provider) return false;
    ComPtr<IShellBrowser> browser;
    if (FAILED(provider->QueryService(SID_STopLevelBrowser,
                                     IID_PPV_ARGS(browser.Put()))) ||
        !browser) return false;
    ComPtr<IShellView> view;
    if (FAILED(browser->QueryActiveShellView(view.Put())) || !view) return false;
    HWND viewWindow = nullptr;
    if (FAILED(view->GetWindow(&viewWindow)) || !viewWindow ||
        (viewWindow != listView && !IsChild(viewWindow, listView))) return false;
    return SUCCEEDED(view->QueryInterface(IID_PPV_ARGS(result.Put()))) &&
           static_cast<bool>(result);
}

struct ViewItem {
    ChildPidl pidl;
    POINT position{};
};

struct ViewSnapshot {
    std::vector<ViewItem> items;
    size_t newIndex = 0;
    bool found = false;
};

bool ReadView(IFolderView2* view, const Identity& identity,
              ViewSnapshot& snapshot) {
    ComPtr<IPersistFolder2> folder;
    if (FAILED(view->GetFolder(IID_PPV_ARGS(folder.Put()))) || !folder)
        return false;
    PIDLIST_ABSOLUTE rawRoot = nullptr;
    HRESULT rootResult = folder->GetCurFolder(&rawRoot);
    AbsolutePidl root(rawRoot);
    if (FAILED(rootResult) || !root) return false;

    int count = 0;
    if (FAILED(view->ItemCount(SVGIO_ALLVIEW, &count)) || count <= 0)
        return false;
    snapshot.items.reserve(static_cast<size_t>(count));
    for (int i = 0; i < count; ++i) {
        PITEMID_CHILD rawChild = nullptr;
        HRESULT hr = view->Item(i, &rawChild);
        ChildPidl child(rawChild);
        if (FAILED(hr) || !child) return false;

        POINT position = {};
        if (FAILED(view->GetItemPosition(child.get(), &position))) return false;
        AbsolutePidl absolute(ILCombine(root.get(), child.get()));
        if (!absolute) return false;
        bool same = identity.pidl && ILIsEqual(identity.pidl.get(), absolute.get());
        if (!same) same = SamePath(identity.path, PidlPath(absolute.get()));
        if (same) {
            // Never guess if a namespace maps more than one icon to one path.
            if (snapshot.found) return false;
            snapshot.newIndex = snapshot.items.size();
            snapshot.found = true;
        }
        snapshot.items.push_back({std::move(child), position});
    }
    int currentCount = 0;
    return snapshot.found && SUCCEEDED(view->ItemCount(SVGIO_ALLVIEW, &currentCount))
           && currentCount == count;
}

LONG PositiveMod(LONG a, LONG b) {
    const LONG r = a % b;
    return r < 0 ? r + b : r;
}

bool GetTargetPosition(HWND hwnd, const ViewSnapshot& snapshot, POINT spacing,
                       bool snapToGrid, POINT& target) {
    if (spacing.x <= 0 || spacing.y <= 0) return false;
    MONITORINFO info = {};
    info.cbSize = sizeof(info);
    HMONITOR primary = MonitorFromPoint(POINT{0, 0}, MONITOR_DEFAULTTOPRIMARY);
    if (!primary || !GetMonitorInfoW(primary, &info)) return false;

    POINT tl{info.rcWork.left, info.rcWork.top};
    POINT br{info.rcWork.right, info.rcWork.bottom};
    if (!ScreenToClient(hwnd, &tl) || !ScreenToClient(hwnd, &br)) return false;
    // The origin is the client coordinate of view (0,0); subtract it to
    // convert a client-space work rectangle to item-position coordinates.
    POINT origin = {};
    if (!ListView_GetOrigin(hwnd, &origin)) return false;
    tl.x -= origin.x; tl.y -= origin.y;
    br.x -= origin.x; br.y -= origin.y;

    const LONG maxX = br.x - spacing.x;
    const LONG maxY = br.y - spacing.y;
    if (maxX < tl.x || maxY < tl.y) return false;
    LONG firstX = tl.x, firstY = tl.y;

    if (snapToGrid) {
        // Infer the grid phase from an icon already anchored on the primary
        // monitor instead of anchoring a new grid at the right edge.
        auto onPrimary = [&](POINT p) {
            return p.x >= tl.x && p.x < br.x && p.y >= tl.y && p.y < br.y;
        };
        const POINT* anchor = nullptr;
        for (size_t i = 0; i < snapshot.items.size(); ++i) {
            if (i != snapshot.newIndex && onPrimary(snapshot.items[i].position)) {
                anchor = &snapshot.items[i].position;
                break;
            }
        }
        if (!anchor && onPrimary(snapshot.items[snapshot.newIndex].position))
            anchor = &snapshot.items[snapshot.newIndex].position;
        if (anchor) {
            firstX += PositiveMod(anchor->x - tl.x, spacing.x);
            firstY += PositiveMod(anchor->y - tl.y, spacing.y);
        }
    }

    if (firstX > maxX || firstY > maxY) return false;
    const LONG rightmost = snapToGrid
        ? firstX + ((maxX - firstX) / spacing.x) * spacing.x
        : maxX;
    for (LONG x = rightmost; x >= firstX; x -= spacing.x) {
        for (LONG y = firstY; y <= maxY; y += spacing.y) {
            bool occupied = false;
            for (size_t i = 0; i < snapshot.items.size(); ++i) {
                if (i == snapshot.newIndex) continue;
                POINT p = snapshot.items[i].position;
                // Compare complete spacing cells, not just display labels.
                if (std::abs(p.x - x) < spacing.x &&
                    std::abs(p.y - y) < spacing.y) {
                    occupied = true;
                    break;
                }
            }
            if (!occupied) {
                target = POINT{x, y};
                return true;
            }
        }
    }
    return false;
}

enum class MoveResult { Retry, Done, Skip };

MoveResult MoveItem(DesktopState& state, PendingItem& pending) {
    const Identity& identity = pending.identity;
    HWND hwnd = state.window;
    if (!Alive(state) || InteractionBusy(hwnd)) return MoveResult::Retry;
    if (GetWindowLongPtrW(hwnd, GWL_STYLE) & LVS_AUTOARRANGE)
        return MoveResult::Skip;

    ComPtr<IFolderView2> view;
    if (!GetDesktopFolderView(hwnd, view) || !Alive(state)) return MoveResult::Retry;
    DWORD flags = 0;
    if (FAILED(view->GetCurrentFolderFlags(&flags))) return MoveResult::Retry;
    if (flags & FWF_AUTOARRANGE) return MoveResult::Skip;

    ViewSnapshot snapshot;
    if (!ReadView(view.Get(), identity, snapshot) || !Alive(state))
        return MoveResult::Retry;
    POINT spacing = {};
    if (FAILED(view->GetSpacing(&spacing))) return MoveResult::Retry;
    POINT target = {};
    if (!GetTargetPosition(hwnd, snapshot, spacing, (flags & FWF_SNAPTOGRID) != 0,
                           target)) return MoveResult::Retry;

    const auto& item = snapshot.items[snapshot.newIndex];
    POINT current = {};
    if (!Alive(state) || InteractionBusy(hwnd) ||
        FAILED(view->GetItemPosition(item.pidl.get(), &current)) ||
        current.x != item.position.x || current.y != item.position.y)
        return MoveResult::Retry;

    if (FAILED(view->GetCurrentFolderFlags(&flags))) return MoveResult::Retry;
    if ((flags & FWF_AUTOARRANGE) ||
        (GetWindowLongPtrW(hwnd, GWL_STYLE) & LVS_AUTOARRANGE)) return MoveResult::Skip;
    if (!Alive(state) || InteractionBusy(hwnd)) return MoveResult::Retry;
    if (pending.checkRetryAnchor &&
        (current.x != pending.retryAnchor.x || current.y != pending.retryAnchor.y)) {
        // The icon moved since a verified failed command. Do not override it.
        return MoveResult::Skip;
    }
    if (current.x == target.x && current.y == target.y) return MoveResult::Done;

    PCUITEMID_CHILD child = item.pidl.get();
    // Unlike LVM_SETITEMPOSITION32, this lets Explorer maintain its layout.
    HRESULT hr = view->SelectAndPositionItems(1, &child, &target, SVSI_POSITIONITEM);
    if (!Alive(state)) return MoveResult::Skip;
    POINT actual = {};
    const bool readBack = SUCCEEDED(view->GetItemPosition(child, &actual));
    Wh_Log(L"Position '%ls': hr=0x%08lX target=(%ld,%ld) actual=(%ld,%ld) read=%d",
           identity.path.c_str(), static_cast<unsigned long>(hr),
           target.x, target.y, actual.x, actual.y, readBack ? 1 : 0);
    if (readBack && actual.x == current.x && actual.y == current.y) {
        // A successful call can still leave an icon in its original slot.
        // Retry only while it remains there; don't fight a later user drag.
        pending.checkRetryAnchor = true;
        pending.retryAnchor = current;
        return MoveResult::Retry;
    }
    if (SUCCEEDED(hr)) {
        // Accept grid snapping or an asynchronous Shell layout update.
        // Do not repeatedly override grid snapping or a user's later drag.
        return MoveResult::Done;
    }
    // The API may have changed the icon despite reporting an error. Avoid
    // moving it again unless we positively observed it stayed where it was.
    return MoveResult::Skip;
}

void ProcessPending(DesktopState& state) {
    if (!Alive(state) || state.processing) return;
    state.processing = true;
    struct Guard { bool& flag; ~Guard() { flag = false; } } guard{state.processing};

    ULONGLONG now = GetTickCount64();
    PruneRecent(state, now);
    if (RegistrationPending(state) && now >= state.registrationDue)
        TryRegisterFolders(state);
    // Consume notifications in delivery order; no enumeration when idle.
    unsigned notificationBudget = 128;
    while (Alive(state) && !state.notifications.empty() && notificationBudget--) {
        Notification n = std::move(state.notifications.front());
        state.notifications.pop_front();
        ApplyNotification(state, std::move(n));
    }
    if (!Alive(state) || !state.notifications.empty()) return;
    now = GetTickCount64();
    EraseIf(state.pending, [&](const PendingItem& item) {
        if (now - item.created < kMaxPendingAge) return false;
        Wh_Log(L"Pending item expired: %ls", item.identity.path.c_str());
        return true;
    });

    if (!InteractionBusy(state.window)) {
        auto it = std::find_if(state.pending.begin(), state.pending.end(),
            [now](const PendingItem& item) { return item.due <= now; });
        if (it != state.pending.end()) {
            // Don't keep a queue iterator alive across COM calls, which can
            // pump window messages (including WM_NCDESTROY).
            PendingItem item = std::move(*it);
            state.pending.erase(it);
            ++item.attempts;
            MoveResult result = MoveItem(state, item);
            if (!Alive(state)) return;
            now = GetTickCount64();
            if (result == MoveResult::Retry && item.attempts < kMaxAttempts &&
                now - item.created < kMaxPendingAge) {
                item.due = now + kRetryDelay * item.attempts;
                state.pending.push_back(std::move(item));
            } else {
                Wh_Log(L"Finished '%ls': %ls (attempts=%u)",
                       item.identity.path.c_str(),
                       result == MoveResult::Done ? L"positioned" :
                       result == MoveResult::Skip ? L"skipped" : L"retry limit",
                       item.attempts);
                Remember(state, std::move(item.identity), now);
            }
        }
    }
    if (state.pending.empty() && state.notifications.empty() &&
        !RegistrationPending(state)) StopTimer(state);
}

LRESULT CALLBACK DesktopSubclassProc(HWND hwnd, UINT msg, WPARAM wParam,
                                     LPARAM lParam, DWORD_PTR) {
    auto state = GetState(hwnd);
    if (state) {
        if (msg == g_controlMessage) {
            if (wParam) StartNotifications(*state);
            else StopNotifications(*state);
            return 0;
        }
        if (msg == g_shellMessage) {
            // Even if stopping, release the notification's shared memory.
            ReceiveNotification(*state, wParam, lParam);
            return 0;
        }
        if (msg == WM_TIMER && wParam == state->TimerId()) {
            if (state->timerRunning) ProcessPending(*state);
            return 0;
        }
        if (msg == WM_NCDESTROY) {
            StopNotifications(*state);
            ForgetState(state);
            Wh_Log(L"Desktop view destroyed; waiting for recreation");
        }
    }
    // Windhawk's wrapper removes the subclass on WM_NCDESTROY.
    return DefSubclassProc(hwnd, msg, wParam, lParam);
}

void AttachDesktop(HWND hwnd) {
    if (g_stopping || !IsDesktopFolderView(hwnd)) return;
    auto state = std::make_shared<DesktopState>(hwnd);
    {
        std::lock_guard<std::mutex> lock(g_stateMutex);
        if (g_stopping || g_state) return;
        g_state = state;
    }
    if (!WindhawkUtils::SetWindowSubclassFromAnyThread(hwnd, DesktopSubclassProc, 0)) {
        Wh_Log(L"Desktop subclass installation failed");
        ForgetState(state);
        return;
    }
    if (g_stopping) {
        WindhawkUtils::RemoveWindowSubclassFromAnyThread(hwnd, DesktopSubclassProc);
        ForgetState(state);
        return;
    }
    // Execute registration on the desktop UI thread.
    SendMessageW(hwnd, g_controlMessage, TRUE, 0);
    Wh_Log(L"Desktop view attached: %p", hwnd);
}

using CreateWindowExW_t = decltype(&CreateWindowExW);
CreateWindowExW_t CreateWindowExW_Original = nullptr;

HWND WINAPI CreateWindowExW_Hook(DWORD exStyle, LPCWSTR className,
    LPCWSTR windowName, DWORD style, int x, int y, int width, int height,
    HWND parent, HMENU menu, HINSTANCE instance, LPVOID param) {
    HWND hwnd = CreateWindowExW_Original(exStyle, className, windowName, style,
        x, y, width, height, parent, menu, instance, param);
    // The hook also covers creation after sign-in or Explorer restart.
    if (hwnd && !g_stopping) {
        if (IsDesktopFolderView(hwnd)) {
            AttachDesktop(hwnd);
        } else if (ClassIs(hwnd, L"SHELLDLL_DefView") ||
                   ClassIs(hwnd, L"Progman") || ClassIs(hwnd, L"WorkerW")) {
            // Also check when the containing view finishes construction.
            if (!GetState()) {
                if (HWND list = FindDesktopListView()) AttachDesktop(list);
            }
        }
    }
    return hwnd;
}

} // namespace

BOOL Wh_ModInit() {
    g_stopping = false;
    g_controlMessage = RegisterWindowMessageW(L"Windhawk_" WH_MOD_ID L"_control");
    g_shellMessage = RegisterWindowMessageW(L"Windhawk_" WH_MOD_ID L"_shell");
    if (!g_controlMessage || !g_shellMessage) return FALSE;
    if (!WindhawkUtils::Wh_SetFunctionHookT(CreateWindowExW, CreateWindowExW_Hook,
                                           &CreateWindowExW_Original)) return FALSE;
    Wh_Log(L"Initialized");
    return TRUE;
}

void Wh_ModAfterInit() {
    if (HWND hwnd = FindDesktopListView()) AttachDesktop(hwnd);
    else Wh_Log(L"Desktop view not created yet; waiting for CreateWindowExW");
}

void Wh_ModUninit() {
    g_stopping = true;
    if (auto state = GetState()) {
        // Synchronous teardown on the owner thread before mod code is unloaded.
        if (IsWindow(state->window)) {
            SendMessageW(state->window, g_controlMessage, FALSE, 0);
            WindhawkUtils::RemoveWindowSubclassFromAnyThread(state->window,
                                                             DesktopSubclassProc);
        }
        ForgetState(state);
    }
    Wh_Log(L"Uninitialized");
}

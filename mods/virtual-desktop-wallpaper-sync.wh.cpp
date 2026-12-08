// ==WindhawkMod==
// @id              virtual-desktop-wallpaper-sync
// @name            Virtual Desktop Wallpaper Sync
// @description     Synchronize wallpaper changes from any virtual desktop across all desktops.
// @version         1.0.0
// @author          Asteski
// @github          https://github.com/Asteski
// @include         windhawk.exe
// @architecture    x86-64
// @compilerOptions -lole32 -lruntimeobject -lshell32
// @license         MIT
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Virtual Desktop Wallpaper Sync

Synchronize wallpaper changes, including those applied by themes, across all virtual desktops. 
By default, Windows assigns wallpaper only to currently focused virtual desktop, even with theme change. 
This mod enforces wallpaper change across every existing virtual desktop. 
Newly created desktops inherit the shared wallpaper.

**Always use Desktop 1's wallpaper:** off by default, so changes on any desktop
apply to all desktops. Turn it on to prioritise wallpaper from Desktop 1 instead.

Derived from **Virtual Desktop Wallpaper Switch** by
[Dev-StudioCode](https://github.com/Dev-StudioCode/FluxDesk).

Disable other wallpaper-assignment mods, including **Virtual Desktop Wallpaper
Switch** and **Wallpaper on All Virtual Desktops**, to avoid conflicts.
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- useDesktop1: false
  $name: Always use Desktop 1's wallpaper
  $description: 'Off (default): share picture changes from any desktop. On: keep every desktop synchronized to Desktop 1, overriding changes made elsewhere. Saving this setting resets the source selection.'
*/
// ==/WindhawkModSettings==

#include <windhawk_utils.h>
#include <windows.h>
#include <servprov.h>
#include <objectarray.h>
#include <winstring.h>

#include <algorithm>
#include <atomic>
#include <string>
#include <vector>

// ---------------------------------------------------------------------------
// Shell COM Interface Declarations (Windows 11 24H2+ / Build 26100+)
// ---------------------------------------------------------------------------

EXTERN_C IMAGE_DOS_HEADER __ImageBase;

namespace {

constexpr CLSID CLSID_ImmersiveShell = {
    0xC2F03A33, 0x21F5, 0x47FA, {0xB4, 0xBB, 0x15, 0x63, 0x62, 0xA2, 0xF2, 0x39}};
constexpr GUID SID_VirtualDesktopManagerInternal = {
    0xC5E0CDCA, 0x7B6E, 0x41B2, {0x9F, 0xC4, 0xD9, 0x39, 0x75, 0xCC, 0x46, 0x7B}};
constexpr GUID SID_VirtualDesktopNotificationService = {
    0xA501FDEC, 0x4A09, 0x464C, {0xAE, 0x4E, 0x1B, 0x9C, 0x21, 0xB8, 0x49, 0x18}};

constexpr IID IID_IVirtualDesktop = {
    0x3F07F4BE, 0xB107, 0x441A, {0xAF, 0x0F, 0x39, 0xD8, 0x25, 0x29, 0x07, 0x2C}};
constexpr IID IID_IVirtualDesktopManagerInternal = {
    0x53F5CA0B, 0x158F, 0x4124, {0x90, 0x0C, 0x05, 0x71, 0x58, 0x06, 0x0B, 0x27}};
constexpr IID IID_IVirtualDesktopNotification = {
    0xB9E5E94D, 0x233E, 0x49AB, {0xAF, 0x5C, 0x2B, 0x45, 0x41, 0xC3, 0xAA, 0xDE}};
constexpr IID IID_IVirtualDesktopNotificationService = {
    0x0CD45E71, 0xD927, 0x4F15, {0x8B, 0x0A, 0x8F, 0xEF, 0x52, 0x53, 0x37, 0xBF}};

constexpr UINT WM_APP_RELOAD_SETTINGS = WM_APP + 101;
constexpr UINT WM_APP_DESKTOPS_CHANGED = WM_APP + 102;

constexpr UINT_PTR TIMER_CONNECT = 1001;
constexpr UINT_PTR TIMER_SYNC = 1002;
constexpr UINT_PTR TIMER_POLL = 1003;



struct IApplicationView : IUnknown {};

struct IVirtualDesktop : IUnknown {
    virtual HRESULT STDMETHODCALLTYPE IsViewVisible(IApplicationView*, BOOL*) = 0;
    virtual HRESULT STDMETHODCALLTYPE GetId(GUID*) = 0;
    virtual HRESULT STDMETHODCALLTYPE GetName(HSTRING*) = 0;
    virtual HRESULT STDMETHODCALLTYPE GetWallpaperPath(HSTRING*) = 0;
    virtual HRESULT STDMETHODCALLTYPE IsRemote(BOOL*) = 0;
};

struct IVirtualDesktopManagerInternal : IUnknown {
    virtual HRESULT STDMETHODCALLTYPE GetCount(UINT*) = 0;
    virtual HRESULT STDMETHODCALLTYPE MoveViewToDesktop(IApplicationView*, IVirtualDesktop*) = 0;
    virtual HRESULT STDMETHODCALLTYPE CanViewMoveDesktops(IApplicationView*, BOOL*) = 0;
    virtual HRESULT STDMETHODCALLTYPE GetCurrentDesktop(IVirtualDesktop**) = 0;
    virtual HRESULT STDMETHODCALLTYPE GetDesktops(IObjectArray**) = 0;
    virtual HRESULT STDMETHODCALLTYPE GetAdjacentDesktop(IVirtualDesktop*, UINT, IVirtualDesktop**) = 0;
    virtual HRESULT STDMETHODCALLTYPE SwitchDesktop(IVirtualDesktop*) = 0;
    virtual HRESULT STDMETHODCALLTYPE SwitchDesktopAndMoveForegroundView(IVirtualDesktop*) = 0;
    virtual HRESULT STDMETHODCALLTYPE CreateDesktop(IVirtualDesktop**) = 0;
    virtual HRESULT STDMETHODCALLTYPE MoveDesktop(IVirtualDesktop*, UINT) = 0;
    virtual HRESULT STDMETHODCALLTYPE RemoveDesktop(IVirtualDesktop*, IVirtualDesktop*) = 0;
    virtual HRESULT STDMETHODCALLTYPE FindDesktop(const GUID*, IVirtualDesktop**) = 0;
    virtual HRESULT STDMETHODCALLTYPE GetDesktopSwitchIncludeExcludeViews(IVirtualDesktop*, IObjectArray**, IObjectArray**) = 0;
    virtual HRESULT STDMETHODCALLTYPE SetDesktopName(IVirtualDesktop*, HSTRING) = 0;
    virtual HRESULT STDMETHODCALLTYPE SetDesktopWallpaper(IVirtualDesktop*, HSTRING) = 0;
    virtual HRESULT STDMETHODCALLTYPE UpdateWallpaperPathForAllDesktops(HSTRING) = 0;
    virtual HRESULT STDMETHODCALLTYPE CopyDesktopState(IApplicationView*, IApplicationView*) = 0;
    virtual HRESULT STDMETHODCALLTYPE CreateRemoteDesktop(HSTRING, IVirtualDesktop**) = 0;
    virtual HRESULT STDMETHODCALLTYPE SwitchRemoteDesktop(IVirtualDesktop*, void*) = 0;
    virtual HRESULT STDMETHODCALLTYPE SwitchDesktopWithAnimation(IVirtualDesktop*) = 0;
    virtual HRESULT STDMETHODCALLTYPE GetLastActiveDesktop(IVirtualDesktop**) = 0;
    virtual HRESULT STDMETHODCALLTYPE WaitForAnimationToComplete() = 0;
};

struct IVirtualDesktopNotification : IUnknown {
    virtual HRESULT STDMETHODCALLTYPE VirtualDesktopCreated(IVirtualDesktop*) = 0;
    virtual HRESULT STDMETHODCALLTYPE VirtualDesktopDestroyBegin(IVirtualDesktop*, IVirtualDesktop*) = 0;
    virtual HRESULT STDMETHODCALLTYPE VirtualDesktopDestroyFailed(IVirtualDesktop*, IVirtualDesktop*) = 0;
    virtual HRESULT STDMETHODCALLTYPE VirtualDesktopDestroyed(IVirtualDesktop*, IVirtualDesktop*) = 0;
    virtual HRESULT STDMETHODCALLTYPE VirtualDesktopMoved(IVirtualDesktop*, INT64, INT64) = 0;
    virtual HRESULT STDMETHODCALLTYPE VirtualDesktopNameChanged(IVirtualDesktop*, HSTRING) = 0;
    virtual HRESULT STDMETHODCALLTYPE ViewVirtualDesktopChanged(IApplicationView*) = 0;
    virtual HRESULT STDMETHODCALLTYPE CurrentVirtualDesktopChanged(IVirtualDesktop*, IVirtualDesktop*) = 0;
    virtual HRESULT STDMETHODCALLTYPE VirtualDesktopWallpaperChanged(IVirtualDesktop*, HSTRING) = 0;
    virtual HRESULT STDMETHODCALLTYPE VirtualDesktopSwitched(IVirtualDesktop*) = 0;
    virtual HRESULT STDMETHODCALLTYPE RemoteVirtualDesktopConnected(IVirtualDesktop*) = 0;
};

struct IVirtualDesktopNotificationService : IUnknown {
    virtual HRESULT STDMETHODCALLTYPE Register(IVirtualDesktopNotification*, DWORD*) = 0;
    virtual HRESULT STDMETHODCALLTYPE Unregister(DWORD) = 0;
};

// All COM objects and scheduling state belong to the worker STA.
HANDLE g_hWorkerThread = nullptr;
HANDLE g_hWndReadyEvent = nullptr;
bool g_wndInitSuccess = false;
HWND g_hWndMsg = nullptr;  // Published by ready event; cleared only after join.
UINT g_msgTaskbarCreated = 0;
IServiceProvider* g_pServiceProvider = nullptr;
IVirtualDesktopManagerInternal* g_pDesktopManager = nullptr;
IVirtualDesktopNotificationService* g_pNotificationService = nullptr;
class NotificationSink* g_pSink = nullptr;
DWORD g_dwCookie = 0;
bool g_registered = false;
bool g_busy = false;
bool g_useDesktop1 = false;
bool g_reloadSettings = false;
bool g_stopping = false;
bool g_reconnect = false;
bool g_unsupported = false;
unsigned g_connectAttempts = 0;
std::atomic<bool> g_notificationPosted{false};
std::wstring g_candidatePath;
ULONGLONG g_candidateSince = 0;
ULONGLONG g_nextWriteAttempt = 0;
struct ObservedDesktop {
    GUID id;
    std::wstring path;
    std::wstring expected; // Our last successful write, awaiting readback.
    ULONGLONG expectedUntil = 0;
};
std::vector<ObservedDesktop> g_observed;
// Notification payloads only provide ordering hints; a fresh changed path must
// corroborate them. A delayed notification alone can never become the source.
std::vector<std::wstring> g_wallpaperHints;

void RememberWallpaperNotification(HSTRING value) {
    UINT32 length = 0;
    PCWSTR raw = WindowsGetStringRawBuffer(value, &length);
    if (!length) return;
    if (g_wallpaperHints.size() == 64) g_wallpaperHints.erase(g_wallpaperHints.begin());
    g_wallpaperHints.emplace_back(raw, length);
}


void SetSyncMode(bool useDesktop1) {
    g_useDesktop1 = useDesktop1;
    g_candidatePath.clear();
    g_candidateSince = 0;
    g_nextWriteAttempt = 0;
    g_observed.clear();
    g_wallpaperHints.clear();
}

void LoadSettings() {
    SetSyncMode(Wh_GetIntSetting(L"useDesktop1") != 0);
    Wh_Log(L"Wallpaper sync 1.0.0 mode: %s",
           g_useDesktop1 ? L"Desktop 1" : L"changes from any desktop");
}

void QueueChange(HWND hwnd) {
    if (!g_notificationPosted.exchange(true) &&
        !PostMessageW(hwnd, WM_APP_DESKTOPS_CHANGED, 0, 0)) {
        g_notificationPosted = false;
    }
}

bool IsDisconnectedHr(HRESULT hr) {
    return hr == RPC_E_DISCONNECTED || hr == CO_E_OBJNOTCONNECTED ||
        hr == HRESULT_FROM_WIN32(RPC_S_SERVER_UNAVAILABLE) ||
        hr == HRESULT_FROM_WIN32(RPC_S_CALL_FAILED);
}

void CheckResult(HRESULT hr) {
    if (IsDisconnectedHr(hr)) g_reconnect = true;
}

template<typename T> struct ComPtr {
    T* p = nullptr;
    ~ComPtr() { if (p) p->Release(); }
    T* operator->() const { return p; }
    ComPtr() = default;
    ComPtr(const ComPtr&) = delete;
    ComPtr& operator=(const ComPtr&) = delete;
};

HRESULT ReadWallpaper(IVirtualDesktop* desktop, std::wstring& path) {
    HSTRING value = nullptr;
    HRESULT hr = desktop->GetWallpaperPath(&value);
    if (SUCCEEDED(hr)) {
        UINT32 length = 0;
        PCWSTR raw = WindowsGetStringRawBuffer(value, &length);
        path.assign(raw, length);
    }
    WindowsDeleteString(value);
    CheckResult(hr);
    return hr;
}

// Never called from a notification or broadcast handler. COM may pump messages;
// g_busy prevents nested timer processing from entering another COM operation.
void ApplyAllWallpapers(IVirtualDesktopManagerInternal* manager) {
    ComPtr<IObjectArray> desktops;
    HRESULT hr = manager->GetDesktops(&desktops.p);
    CheckResult(hr);
    if (FAILED(hr) || !desktops.p) return;
    UINT count = 0;
    hr = desktops->GetCount(&count);
    CheckResult(hr);
    if (FAILED(hr) || !count) return;

    struct Sample { GUID id; std::wstring path; UINT index; bool pending; };
    std::vector<Sample> samples;
    std::vector<size_t> changed;
    bool initial = g_candidatePath.empty();
    const ULONGLONG now = GetTickCount64();
    for (UINT i = 0; i < count; ++i) {
        ComPtr<IVirtualDesktop> desktop;
        hr = desktops->GetAt(i, IID_IVirtualDesktop, (void**)&desktop.p);
        CheckResult(hr);
        if (FAILED(hr) || !desktop.p) continue;
        GUID id{};
        hr = desktop->GetId(&id);
        CheckResult(hr);
        if (FAILED(hr)) continue;
        std::wstring path;
        if (FAILED(ReadWallpaper(desktop.p, path))) continue;
        auto old = std::find_if(g_observed.begin(), g_observed.end(),
                               [&](const auto& item) { return item.id == id; });
        bool external = false, pending = false;
        if (old == g_observed.end()) {
            g_observed.push_back({id, path, {}, 0});
        } else {
            if (!old->expected.empty() && path == old->expected) {
                // Synchronous or delayed acknowledgement of our own write.
                old->path = path;
                old->expected.clear();
            } else if (!old->expected.empty() && path == old->path && now < old->expectedUntil) {
                pending = true; // Shell still exposes the pre-write value.
            } else {
                external = path != old->path;
                old->path = path;
                old->expected.clear();
            }
        }
        if (external && !path.empty()) changed.push_back(samples.size());
        samples.push_back({id, std::move(path), i, pending});
    }
    if (g_reconnect || samples.empty()) return;
    if (samples.size() == count) {
        // Prune removed desktops only after a complete, readable enumeration.
        std::erase_if(g_observed, [&](const auto& old) {
            return std::none_of(samples.begin(), samples.end(),
                                [&](const auto& sample) { return sample.id == old.id; });
        });
    }

    // Only bootstrap from the active desktop. Later switches are not changes.
    std::vector<size_t> choices = changed;
    if (g_useDesktop1) {
        choices.clear();
        for (size_t i = 0; i < samples.size(); ++i)
            if (samples[i].index == 0 && !samples[i].path.empty()) choices.push_back(i);
        if (choices.empty()) {
            g_candidatePath.clear();
            g_wallpaperHints.clear();
            return;
        }
    } else if (initial) {
        choices.clear();
        for (size_t i = 0; i < samples.size(); ++i)
            if (!samples[i].path.empty()) choices.push_back(i);
    }
    if (!choices.empty()) {
        size_t selected = choices.front();
        bool hinted = false;
        if (!g_useDesktop1 && !initial) {
            for (auto hint = g_wallpaperHints.rbegin(); hint != g_wallpaperHints.rend(); ++hint) {
                auto match = std::find_if(choices.begin(), choices.end(),
                    [&](size_t i) { return samples[i].path == *hint; });
                if (match != choices.end()) { selected = *match; hinted = true; break; }
            }
        }
        if (!g_useDesktop1 && !hinted && (initial || choices.size() > 1)) {
            ComPtr<IVirtualDesktop> active;
            GUID activeId{};
            hr = manager->GetCurrentDesktop(&active.p);
            CheckResult(hr);
            if (SUCCEEDED(hr) && active.p) {
                hr = active->GetId(&activeId);
                CheckResult(hr);
                if (SUCCEEDED(hr)) {
                    for (size_t i : choices) if (samples[i].id == activeId) selected = i;
                }
            }
        }
        const auto& source = samples[selected];
        if (g_candidatePath != source.path) {
            g_candidatePath = source.path;
            g_candidateSince = now;
        }
    }
    g_wallpaperHints.clear();
    if (g_candidatePath.empty() || g_reconnect) return;
    if (now - g_candidateSince < 750) {
        SetTimer(g_hWndMsg, TIMER_SYNC, 750, nullptr);
        return;
    }
    if (now < g_nextWriteAttempt) return;

    const std::wstring path = g_candidatePath;
    HSTRING target = nullptr;
    if (FAILED(WindowsCreateString(path.c_str(), static_cast<UINT32>(path.size()), &target))) return;
    for (const auto& sample : samples) {
        if (g_reconnect) break;
        if ((g_useDesktop1 && sample.index == 0) || sample.pending || sample.path == path) continue;
        // Re-read every readable desktop before writing. A concurrent external
        // change invalidates this batch; leave it for the next scan to select.
        bool stale = false;
        for (const auto& check : samples) {
            ComPtr<IVirtualDesktop> desktop;
            hr = desktops->GetAt(check.index, IID_IVirtualDesktop, (void**)&desktop.p);
            CheckResult(hr);
            if (FAILED(hr) || !desktop.p) { stale = true; break; }
            std::wstring latest;
            if (FAILED(ReadWallpaper(desktop.p, latest))) { stale = true; break; }
            auto old = std::find_if(g_observed.begin(), g_observed.end(),
                                   [&](const auto& item) { return item.id == check.id; });
            if (old == g_observed.end() ||
                (latest != old->path && (old->expected.empty() || latest != old->expected))) {
                stale = true;
                break;
            }
        }
        if (stale || g_reconnect) {
            SetTimer(g_hWndMsg, TIMER_SYNC, 750, nullptr);
            break;
        }
        ComPtr<IVirtualDesktop> desktop;
        hr = desktops->GetAt(sample.index, IID_IVirtualDesktop, (void**)&desktop.p);
        CheckResult(hr);
        if (FAILED(hr) || !desktop.p) continue;
        GUID id{};
        hr = desktop->GetId(&id);
        CheckResult(hr);
        if (FAILED(hr) || id != sample.id) break;
        hr = manager->SetDesktopWallpaper(desktop.p, target);
        CheckResult(hr);
        if (FAILED(hr)) {
            Wh_Log(L"Desktop %u wallpaper write failed: 0x%08X", sample.index + 1, hr);
            g_nextWriteAttempt = GetTickCount64() + 10000;
            break;
        }
        auto old = std::find_if(g_observed.begin(), g_observed.end(),
                               [&](const auto& item) { return item.id == sample.id; });
        old->expected = path;
        old->expectedUntil = GetTickCount64() + 5000;
        // Usually the setter is synchronous. Acknowledge now so an immediate
        // user revert to the pre-write picture is recognized as a new change.
        std::wstring confirmed;
        if (SUCCEEDED(ReadWallpaper(desktop.p, confirmed)) && confirmed == path) {
            old->path = path;
            old->expected.clear();
        }
    }
    WindowsDeleteString(target);
}

class NotificationSink final : public IVirtualDesktopNotification {
private:
    std::atomic<ULONG> m_refCount{1};
    HWND m_hWndTarget = nullptr;

public:
    NotificationSink(HWND hWndTarget) : m_hWndTarget(hWndTarget) {}

    HRESULT STDMETHODCALLTYPE QueryInterface(REFIID riid, void** ppvObject) override {
        if (!ppvObject) return E_POINTER;
        if (riid == __uuidof(IUnknown) || riid == IID_IVirtualDesktopNotification) {
            *ppvObject = static_cast<IVirtualDesktopNotification*>(this);
            AddRef();
            return S_OK;
        }
        *ppvObject = nullptr;
        return E_NOINTERFACE;
    }

    ULONG STDMETHODCALLTYPE AddRef() override {
        return ++m_refCount;
    }

    ULONG STDMETHODCALLTYPE Release() override {
        ULONG r = --m_refCount;
        if (!r) delete this;
        return r;
    }

    HRESULT STDMETHODCALLTYPE VirtualDesktopCreated(IVirtualDesktop*) override {
        if (m_hWndTarget) QueueChange(m_hWndTarget);
        return S_OK;
    }
    HRESULT STDMETHODCALLTYPE VirtualDesktopDestroyBegin(IVirtualDesktop*, IVirtualDesktop*) override {
        return S_OK;
    }
    HRESULT STDMETHODCALLTYPE VirtualDesktopDestroyFailed(IVirtualDesktop*, IVirtualDesktop*) override {
        return S_OK;
    }
    HRESULT STDMETHODCALLTYPE VirtualDesktopDestroyed(IVirtualDesktop*, IVirtualDesktop*) override {
        if (m_hWndTarget) QueueChange(m_hWndTarget);
        return S_OK;
    }
    HRESULT STDMETHODCALLTYPE VirtualDesktopMoved(IVirtualDesktop*, INT64, INT64) override {
        if (m_hWndTarget) QueueChange(m_hWndTarget);
        return S_OK;
    }
    HRESULT STDMETHODCALLTYPE VirtualDesktopNameChanged(IVirtualDesktop*, HSTRING) override {
        return S_OK;
    }
    HRESULT STDMETHODCALLTYPE ViewVirtualDesktopChanged(IApplicationView*) override {
        return S_OK;
    }
    HRESULT STDMETHODCALLTYPE CurrentVirtualDesktopChanged(IVirtualDesktop*, IVirtualDesktop*) override {
        return S_OK;
    }
    HRESULT STDMETHODCALLTYPE VirtualDesktopWallpaperChanged(IVirtualDesktop*, HSTRING path) override {
        RememberWallpaperNotification(path);
        if (m_hWndTarget) QueueChange(m_hWndTarget);
        return S_OK;
    }
    HRESULT STDMETHODCALLTYPE VirtualDesktopSwitched(IVirtualDesktop*) override {
        return S_OK;
    }
    HRESULT STDMETHODCALLTYPE RemoteVirtualDesktopConnected(IVirtualDesktop*) override {
        return S_OK;
    }
};

void DisconnectShell() {
    if (g_pNotificationService && g_registered) {
        g_pNotificationService->Unregister(g_dwCookie);
        g_dwCookie = 0;
        g_registered = false;
    }

    if (g_pSink) {
        CoDisconnectObject(static_cast<IUnknown*>(g_pSink), 0);
        g_pSink->Release();
        g_pSink = nullptr;
    }

    if (g_pDesktopManager) {
        g_pDesktopManager->Release();
        g_pDesktopManager = nullptr;
    }

    if (g_pNotificationService) {
        g_pNotificationService->Release();
        g_pNotificationService = nullptr;
    }

    if (g_pServiceProvider) {
        g_pServiceProvider->Release();
        g_pServiceProvider = nullptr;
    }
}

HRESULT ConnectShell() {
    DisconnectShell();
    if (!GetShellWindow()) return HRESULT_FROM_WIN32(ERROR_NOT_READY);

    HRESULT hr = CoCreateInstance(
        CLSID_ImmersiveShell, nullptr, CLSCTX_LOCAL_SERVER,
        IID_PPV_ARGS(&g_pServiceProvider));

    if (FAILED(hr) || !g_pServiceProvider) {
        return hr;
    }

    hr = g_pServiceProvider->QueryService(
        SID_VirtualDesktopManagerInternal,
        IID_IVirtualDesktopManagerInternal,
        (void**)&g_pDesktopManager);
    if (FAILED(hr) || !g_pDesktopManager) {
        DisconnectShell();
        return hr;
    }

    hr = g_pServiceProvider->QueryService(
        SID_VirtualDesktopNotificationService,
        IID_IVirtualDesktopNotificationService,
        (void**)&g_pNotificationService);
    if (FAILED(hr) || !g_pNotificationService) {
        DisconnectShell();
        return hr;
    }

    g_pSink = new NotificationSink(g_hWndMsg);
    HRESULT hrReg = g_pNotificationService->Register(g_pSink, &g_dwCookie);
    if (FAILED(hrReg)) {
        Wh_Log(L"Notification register failed: 0x%08X", hrReg);
        DisconnectShell();
        return hrReg;
    }

    g_registered = true;
    return S_OK;
}

// Broadcasts/callbacks only schedule work. No COM calls on the sender's stack.
LRESULT CALLBACK MessageWindowProc(HWND hwnd, UINT msg, WPARAM wp, LPARAM lp) {
    if (g_stopping) return DefWindowProcW(hwnd, msg, wp, lp);
    if (msg == g_msgTaskbarCreated && g_msgTaskbarCreated) {
        g_reconnect = true;
        if (!g_unsupported && g_connectAttempts < 6) SetTimer(hwnd, TIMER_CONNECT, 5000, nullptr);
        return 0;
    }
    switch (msg) {
        case WM_APP_DESKTOPS_CHANGED:
            g_notificationPosted = false;
            [[fallthrough]];
        case WM_THEMECHANGED:
        case WM_SETTINGCHANGE:
            SetTimer(hwnd, TIMER_SYNC, 750, nullptr);
            return 0;
        case WM_APP_RELOAD_SETTINGS:
            // COM can pump this message mid-batch. Defer state mutation until
            // the next timer entry, after the outer COM operation has returned.
            g_reloadSettings = true;
            SetTimer(hwnd, TIMER_SYNC, 750, nullptr);
            return 0;
        case WM_TIMER:
            if (g_busy) return 0; // Keep timer armed for later, after COM returns.
            g_busy = true;
            if (g_reloadSettings) {
                g_reloadSettings = false;
                LoadSettings();
            }
            if (wp == TIMER_CONNECT) {
                KillTimer(hwnd, TIMER_CONNECT);
                g_reconnect = false;
                g_candidatePath.clear();
                g_observed.clear();
                g_wallpaperHints.clear();
                if (g_unsupported || g_connectAttempts >= 6) { g_busy = false; return 0; }
                ++g_connectAttempts;
                HRESULT hr = ConnectShell();
                if (SUCCEEDED(hr)) {
                    SetTimer(hwnd, TIMER_SYNC, 750, nullptr);
                } else {
                    DisconnectShell();
                    Wh_Log(L"Shell connect attempt %u failed: 0x%08X", g_connectAttempts, hr);
                    g_unsupported = hr == E_NOINTERFACE;
                    if (hr != E_NOINTERFACE && g_connectAttempts < 6)
                        SetTimer(hwnd, TIMER_CONNECT, 5000, nullptr);
                }
            } else if (wp == TIMER_SYNC || wp == TIMER_POLL) {
                if (wp == TIMER_SYNC) KillTimer(hwnd, TIMER_SYNC);
                if (g_pDesktopManager && !g_reconnect) ApplyAllWallpapers(g_pDesktopManager);
            }
            if (g_reconnect) {
                // Release proxies only after the outer COM operation has returned.
                DisconnectShell();
                g_reconnect = false;
                if (!g_unsupported && g_connectAttempts < 6) SetTimer(hwnd, TIMER_CONNECT, 5000, nullptr);
            }
            g_busy = false;
            return 0;
        case WM_CLOSE:
            return 0;
    }
    return DefWindowProcW(hwnd, msg, wp, lp);
}

DWORD WINAPI WorkerThreadProc(LPVOID) {
    HRESULT hrCo = CoInitializeEx(nullptr, COINIT_APARTMENTTHREADED);
    if (FAILED(hrCo)) {
        SetEvent(g_hWndReadyEvent);
        return 1;
    }
    HINSTANCE hModInst = reinterpret_cast<HINSTANCE>(&__ImageBase);

    WNDCLASSW wc = {0};
    wc.lpfnWndProc = MessageWindowProc;
    wc.hInstance = hModInst;
    wc.lpszClassName = L"Windhawk_VDWallpaperSync_MsgWnd";

    if (!RegisterClassW(&wc)) {
        Wh_Log(L"RegisterClassW failed: %lu", GetLastError());
        if (g_hWndReadyEvent) SetEvent(g_hWndReadyEvent);
        if (SUCCEEDED(hrCo)) CoUninitialize();
        return 1;
    }

    g_hWndMsg = CreateWindowExW(
        WS_EX_TOOLWINDOW, wc.lpszClassName, L"", WS_POPUP,
        0, 0, 0, 0, nullptr, nullptr, hModInst, nullptr);

    if (!g_hWndMsg) {
        Wh_Log(L"CreateWindowExW failed: %lu", GetLastError());
        UnregisterClassW(wc.lpszClassName, hModInst);
        if (g_hWndReadyEvent) SetEvent(g_hWndReadyEvent);
        if (SUCCEEDED(hrCo)) CoUninitialize();
        return 1;
    }

    g_msgTaskbarCreated = RegisterWindowMessageW(L"TaskbarCreated");
    g_wndInitSuccess = true;
    if (g_hWndReadyEvent) {
        SetEvent(g_hWndReadyEvent);
    }

    LoadSettings();
    SetTimer(g_hWndMsg, TIMER_POLL, 10000, nullptr);

    // Start event-driven connection attempt without blocking message processing
    SetTimer(g_hWndMsg, TIMER_CONNECT, 50, nullptr);

    MSG msg;
    while (GetMessageW(&msg, nullptr, 0, 0) > 0) {
        TranslateMessage(&msg);
        DispatchMessageW(&msg);
    }

    g_stopping = true;
    // Unregister callbacks and release proxies on their owning apartment.
    if (g_hWndMsg) {
        KillTimer(g_hWndMsg, TIMER_CONNECT);
        KillTimer(g_hWndMsg, TIMER_SYNC);
        KillTimer(g_hWndMsg, TIMER_POLL);
    }
    DisconnectShell();

    if (g_hWndMsg) {
        DestroyWindow(g_hWndMsg);
    }
    UnregisterClassW(wc.lpszClassName, hModInst);

    if (SUCCEEDED(hrCo)) {
        CoUninitialize();
    }
    return 0;
}

}  // namespace

// ---------------------------------------------------------------------------
// Tool Mod Dedicated Process Callbacks
// ---------------------------------------------------------------------------

BOOL WhTool_ModInit() {
    Wh_Log(L"Initializing Virtual Desktop Wallpaper Sync (Dedicated Tool Mod)");

    // RtlGetVersion is not affected by application compatibility manifests.
    using RtlGetVersion_t = LONG(WINAPI*)(OSVERSIONINFOW*);
    auto getVersion = reinterpret_cast<RtlGetVersion_t>(
        GetProcAddress(GetModuleHandleW(L"ntdll.dll"), "RtlGetVersion"));
    OSVERSIONINFOW version{sizeof(version)};
    if (!getVersion || getVersion(&version) < 0 || version.dwMajorVersion != 10 ||
        version.dwBuildNumber < 26100) {
        Wh_Log(L"Requires Windows 11 build 26100+ and compatible private COM interfaces");
        return FALSE;
    }
    g_wndInitSuccess = false;
    g_hWndReadyEvent = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    if (!g_hWndReadyEvent) {
        Wh_Log(L"Failed to create ready event: %lu", GetLastError());
        return FALSE;
    }

    g_hWorkerThread = CreateThread(nullptr, 0, WorkerThreadProc, nullptr, 0, nullptr);
    if (!g_hWorkerThread) {
        Wh_Log(L"Failed to create worker thread: %lu", GetLastError());
        CloseHandle(g_hWndReadyEvent);
        g_hWndReadyEvent = nullptr;
        return FALSE;
    }

    WaitForSingleObject(g_hWndReadyEvent, INFINITE);
    CloseHandle(g_hWndReadyEvent);
    g_hWndReadyEvent = nullptr;

    if (!g_wndInitSuccess) {
        WaitForSingleObject(g_hWorkerThread, INFINITE);
        CloseHandle(g_hWorkerThread);
        g_hWorkerThread = nullptr;
        return FALSE;
    }

    return TRUE;
}

void WhTool_ModSettingsChanged() {
    if (g_hWndMsg) {
        PostMessageW(g_hWndMsg, WM_APP_RELOAD_SETTINGS, 0, 0);
    }
}

void WhTool_ModUninit() {
    Wh_Log(L"Uninitializing Virtual Desktop Wallpaper Sync");

    if (g_hWorkerThread) {
        if (g_hWndMsg) {
            PostMessageW(g_hWndMsg, WM_QUIT, 0, 0);
        }
        WaitForSingleObject(g_hWorkerThread, INFINITE);
        CloseHandle(g_hWorkerThread);
        g_hWorkerThread = nullptr;
        g_hWndMsg = nullptr;
    }
}

// ---------------------------------------------------------------------------
// Canonical Windhawk Tool Mod Launcher Boilerplate (Verbatim from Wiki)
// ---------------------------------------------------------------------------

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

// ==WindhawkMod==
// @id              virtual-desktop-hotkeys
// @name            Virtual Desktop Hotkeys (Hyprland Style)
// @description     Switch and move windows between Windows 11 virtual desktops using Win+[1-9] and Win+Shift+[1-9] without restarting Explorer.
// @version         1.0.1
// @author          angelgcastillocode
// @github          https://github.com/angelgcastillocode
// @include         explorer.exe
// @architecture    x86-64
// @compilerOptions -lole32 -luser32 -ladvapi32
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Virtual Desktop Hotkeys (Hyprland Style)

Switch directly between Windows 11 virtual desktops and move the active window across desktops using `Win + [1-9]` and `Win + Shift + [1-9]`, replacing the taskbar's default pinned-app shortcuts immediately on load (no Explorer restart required).

## Hotkeys

| Shortcut | Action |
| :--- | :--- |
| `Win + [1-9]` | Switch directly to virtual desktop `1..9` (auto-creates missing desktops if enabled). |
| `Win + Shift + [1-9]` | Move the active foreground window to virtual desktop `1..9`. |

Other native shortcuts such as `Win + Ctrl + [1-9]`, `Win + Alt + [1-9]`, `Win + E`, `Win + D`, and `Win + Tab` remain untouched.

## Settings

- **Auto-create missing virtual desktops** (`autoCreateDesktops`, default: `true`): Automatically creates virtual desktops up to target `N` if fewer than `N` desktops currently exist.
- **Follow window after moving** (`switchFollowsWindow`, default: `true`): Switches to the target virtual desktop immediately after moving the active window with `Win + Shift + [1-9]`.
- **Enable diagnostic logging** (`debugLogging`, default: `false`): Logs hotkey interception and virtual desktop resolution details to Windhawk's log output.

## How This Differs from Existing Mods

- **Compared to `Virtual Desktop Helper` + `Disable Windows Shortcuts`:** `Virtual Desktop Helper` runs as an external tool mod using `RegisterHotKey`, which conflicts with the taskbar's `Win + [1-9]` shortcuts unless paired with `Disable Windows Shortcuts` and an Explorer restart. This mod intercepts Explorer's own `Win + [1-9]` and `Win + Shift + [1-9]` directly in a single mod with instant hot-reload (no Explorer restart) and automatically creates missing virtual desktops on demand.

## Supported Windows 11 Builds

- Windows 11 **22H2** (`22621` UBR `>= 2215`) & **23H2** (`22631`)
- Windows 11 **24H2 / 25H2 / 26H2** (`26100+` / `26300+`)
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- autoCreateDesktops: true
  $name: Auto-create missing virtual desktops
  $description: Automatically create virtual desktops up to target number N if fewer than N desktops exist.
- switchFollowsWindow: true
  $name: Follow window after moving (Win+Shift+1..9)
  $description: Automatically switch to the target virtual desktop after moving the active window to it.
- debugLogging: false
  $name: Enable diagnostic logging
  $description: Log WM_HOTKEY interception details and COM virtual desktop resolution steps to Windhawk log output.
*/
// ==/WindhawkModSettings==

#include <windows.h>
#include <objbase.h>
#include <objectarray.h>
#include <servprov.h>

#include <atomic>
#include <cstdint>
#include <cstdlib>
#include <cwchar>
#include <mutex>

namespace {

// -----------------------------------------------------------------------------
// Minimal self-contained RAII COM helpers (no Windows SDK <wrl/client.h> needed)
// -----------------------------------------------------------------------------

template <typename T>
class ComPtr {
   public:
    ComPtr() noexcept = default;
    ~ComPtr() noexcept { Reset(); }

    ComPtr(const ComPtr&) = delete;
    ComPtr& operator=(const ComPtr&) = delete;

    ComPtr(ComPtr&& other) noexcept : ptr_(other.ptr_) {
        other.ptr_ = nullptr;
    }

    ComPtr& operator=(ComPtr&& other) noexcept {
        if (this != &other) {
            Reset();
            ptr_ = other.ptr_;
            other.ptr_ = nullptr;
        }
        return *this;
    }

    void Reset() noexcept {
        if (ptr_) {
            ptr_->Release();
            ptr_ = nullptr;
        }
    }

    T* Get() const noexcept { return ptr_; }
    T* operator->() const noexcept { return ptr_; }
    explicit operator bool() const noexcept { return ptr_ != nullptr; }

    T** Put() noexcept {
        Reset();
        return &ptr_;
    }

    void** PutVoid() noexcept {
        Reset();
        return reinterpret_cast<void**>(&ptr_);
    }

   private:
    T* ptr_ = nullptr;
};

class ScopedComInit {
   public:
    ScopedComInit() noexcept {
        hr_ = CoInitializeEx(nullptr, COINIT_APARTMENTTHREADED);
        shouldUninit_ = (hr_ == S_OK || hr_ == S_FALSE);
    }

    ~ScopedComInit() noexcept {
        if (shouldUninit_) {
            CoUninitialize();
        }
    }

    ScopedComInit(const ScopedComInit&) = delete;
    ScopedComInit& operator=(const ScopedComInit&) = delete;

    bool IsReady() const noexcept {
        return hr_ == S_OK || hr_ == S_FALSE || hr_ == RPC_E_CHANGED_MODE;
    }

    HRESULT Result() const noexcept { return hr_; }

   private:
    HRESULT hr_ = E_FAIL;
    bool shouldUninit_ = false;
};

// -----------------------------------------------------------------------------
// COM CLSIDs / IIDs (explicitly defined to avoid -luuid / __uuidof dependency)
// -----------------------------------------------------------------------------

constexpr GUID kIID_IServiceProvider = {
    0x6D5140C1, 0x7436, 0x11CE, {0x80, 0x34, 0x00, 0xAA, 0x00, 0x60, 0x09, 0xFA}
};

constexpr GUID kCLSID_ImmersiveShell = {
    0xC2F03A33, 0x21F5, 0x47FA, {0xB4, 0xBB, 0x15, 0x63, 0x62, 0xA2, 0xF2, 0x39}
};

constexpr GUID kCLSID_VirtualDesktopManagerInternal = {
    0xC5E0CDCA, 0x7B6E, 0x41B2, {0x9F, 0xC4, 0xD9, 0x39, 0x75, 0xCC, 0x46, 0x7B}
};

constexpr GUID kIID_IApplicationViewCollection = {
    0x1841C6D7, 0x4F9D, 0x42C0, {0xAF, 0x41, 0x87, 0x47, 0x53, 0x8F, 0x10, 0xE5}
};

// IVirtualDesktopManagerInternal IIDs (each IID uniquely determines its vtable layout)
// 53F5CA0B: Win11 22H2/23H2 (.3085+) and 24H2/25H2/26H2 (26100+ / 26300+)
constexpr GUID kIID_VDMI_53F5CA0B = {
    0x53F5CA0B, 0x158F, 0x4124, {0x90, 0x0C, 0x05, 0x71, 0x58, 0x06, 0x0B, 0x27}
};

// A3175F2D: Win11 22H2 (.2215+) and early 23H2 (before .3085)
constexpr GUID kIID_VDMI_A3175F2D = {
    0xA3175F2D, 0x239C, 0x4BD2, {0x8A, 0xA0, 0xEE, 0xBA, 0x8B, 0x0B, 0x13, 0x8E}
};

// IVirtualDesktop IID paired with 53F5CA0B and A3175F2D
constexpr GUID kIID_IVirtualDesktop_3F07F4BE = {
    0x3F07F4BE, 0xB107, 0x441A, {0xAF, 0x0F, 0x39, 0xD8, 0x25, 0x29, 0x07, 0x2C}
};

// -----------------------------------------------------------------------------
// Undocumented Shell COM Interfaces (exact vtable slot layouts per IID)
// -----------------------------------------------------------------------------

struct IApplicationView : public IUnknown {};

struct IApplicationViewCollection : public IUnknown {
    virtual HRESULT STDMETHODCALLTYPE GetViews(IObjectArray** array) = 0;
    virtual HRESULT STDMETHODCALLTYPE GetViewsByZOrder(IObjectArray** array) = 0;
    virtual HRESULT STDMETHODCALLTYPE GetViewsByAppUserModelId(PCWSTR id, IObjectArray** array) = 0;
    virtual HRESULT STDMETHODCALLTYPE GetViewForHwnd(HWND hwnd, IApplicationView** view) = 0;
    virtual HRESULT STDMETHODCALLTYPE GetViewForApplication(void* application, IApplicationView** view) = 0;
    virtual HRESULT STDMETHODCALLTYPE GetViewForAppUserModelId(PCWSTR id, IApplicationView** view) = 0;
    virtual HRESULT STDMETHODCALLTYPE GetViewInFocus(IApplicationView** view) = 0;
    virtual HRESULT STDMETHODCALLTYPE Unknown1(IApplicationView** view) = 0;
    virtual HRESULT STDMETHODCALLTYPE RefreshCollection() = 0;
    virtual HRESULT STDMETHODCALLTYPE RegisterForApplicationViewChanges(void* listener, DWORD* cookie) = 0;
    virtual HRESULT STDMETHODCALLTYPE UnregisterForApplicationViewChanges(DWORD cookie) = 0;
};

struct IVirtualDesktop : public IUnknown {};

// Vtable layout for IID A3175F2D (Win11 22H2 .2215+ / early 23H2 before .3085):
// CreateVirtualDesktop is at slot 10.
struct IVirtualDesktopManagerInternal_A3175F2D : public IUnknown {
    virtual HRESULT STDMETHODCALLTYPE GetCount(UINT* pCount) = 0;
    virtual HRESULT STDMETHODCALLTYPE MoveViewToDesktop(IApplicationView* pView, IVirtualDesktop* pDesktop) = 0;
    virtual HRESULT STDMETHODCALLTYPE CanViewMoveDesktops(IApplicationView* pView, BOOL* pfCanViewMoveDesktops) = 0;
    virtual HRESULT STDMETHODCALLTYPE GetCurrentDesktop(IVirtualDesktop** ppDesktop) = 0;
    virtual HRESULT STDMETHODCALLTYPE GetDesktops(IObjectArray** ppDesktops) = 0;
    virtual HRESULT STDMETHODCALLTYPE GetAdjacentDesktop(IVirtualDesktop* pDesktopReference,
                                                         int uDirection,
                                                         IVirtualDesktop** ppAdjacentDesktop) = 0;
    virtual HRESULT STDMETHODCALLTYPE SwitchDesktop(IVirtualDesktop* pDesktop) = 0;
    virtual HRESULT STDMETHODCALLTYPE CreateVirtualDesktop(IVirtualDesktop** ppNewDesktop) = 0;
    virtual HRESULT STDMETHODCALLTYPE MoveDesktop(IVirtualDesktop* pDesktop, int nIndex) = 0;
    virtual HRESULT STDMETHODCALLTYPE RemoveDesktop(IVirtualDesktop* pRemove, IVirtualDesktop* pFallbackDesktop) = 0;
    virtual HRESULT STDMETHODCALLTYPE FindDesktop(GUID* desktopId, IVirtualDesktop** ppDesktop) = 0;
};

// Vtable layout for IID 53F5CA0B (Win11 22H2/23H2 .3085+ and 24H2/25H2/26H2):
// SwitchDesktopAndMoveForegroundView is at slot 10; CreateVirtualDesktop is at slot 11.
struct IVirtualDesktopManagerInternal_53F5CA0B : public IUnknown {
    virtual HRESULT STDMETHODCALLTYPE GetCount(UINT* pCount) = 0;
    virtual HRESULT STDMETHODCALLTYPE MoveViewToDesktop(IApplicationView* pView, IVirtualDesktop* pDesktop) = 0;
    virtual HRESULT STDMETHODCALLTYPE CanViewMoveDesktops(IApplicationView* pView, BOOL* pfCanViewMoveDesktops) = 0;
    virtual HRESULT STDMETHODCALLTYPE GetCurrentDesktop(IVirtualDesktop** ppDesktop) = 0;
    virtual HRESULT STDMETHODCALLTYPE GetDesktops(IObjectArray** ppDesktops) = 0;
    virtual HRESULT STDMETHODCALLTYPE GetAdjacentDesktop(IVirtualDesktop* pDesktopReference,
                                                         int uDirection,
                                                         IVirtualDesktop** ppAdjacentDesktop) = 0;
    virtual HRESULT STDMETHODCALLTYPE SwitchDesktop(IVirtualDesktop* pDesktop) = 0;
    virtual HRESULT STDMETHODCALLTYPE SwitchDesktopAndMoveForegroundView(IVirtualDesktop* pDesktop) = 0;
    virtual HRESULT STDMETHODCALLTYPE CreateVirtualDesktop(IVirtualDesktop** ppNewDesktop) = 0;
    virtual HRESULT STDMETHODCALLTYPE MoveDesktop(IVirtualDesktop* pDesktop, int nIndex) = 0;
    virtual HRESULT STDMETHODCALLTYPE RemoveDesktop(IVirtualDesktop* pRemove, IVirtualDesktop* pFallbackDesktop) = 0;
    virtual HRESULT STDMETHODCALLTYPE FindDesktop(GUID* desktopId, IVirtualDesktop** ppDesktop) = 0;
};

// -----------------------------------------------------------------------------
// COM Profile State (layout selected strictly by accepted IID)
// -----------------------------------------------------------------------------

enum class VtableLayout {
    Unsupported,
    Layout_A3175F2D,
    Layout_53F5CA0B,
};

struct ComProfile {
    VtableLayout layout = VtableLayout::Unsupported;
    GUID iidManagerInternal{};
    GUID iidDesktop{};
    const wchar_t* name = L"Unsupported";
};

struct CandidateEntry {
    VtableLayout layout;
    GUID iidManagerInternal;
    GUID iidDesktop;
    const wchar_t* name;
};

constexpr uint32_t kMaxAutoCreateDesktops = 9;
constexpr ULONGLONG kReprobeCooldownMs = 2000ULL;

// Thread-safe runtime settings (lock-free relaxed atomics for DispatchMessageW fast-path)
std::atomic<bool> g_autoCreateDesktops{true};
std::atomic<bool> g_switchFollowsWindow{true};
std::atomic<bool> g_debugLogging{false};

// Active COM profile with lazy re-probing (protected only when matching target WM_HOTKEY)
std::mutex g_profileMutex;
ComProfile g_activeProfile{};
ULONGLONG g_lastProbeTick = 0;

using DispatchMessageW_t = LRESULT(WINAPI*)(const MSG* lpMsg);
DispatchMessageW_t DispatchMessageW_Original = nullptr;

void LoadSettings() {
    g_autoCreateDesktops.store(Wh_GetIntSetting(L"autoCreateDesktops") != 0, std::memory_order_relaxed);
    g_switchFollowsWindow.store(Wh_GetIntSetting(L"switchFollowsWindow") != 0, std::memory_order_relaxed);
    g_debugLogging.store(Wh_GetIntSetting(L"debugLogging") != 0, std::memory_order_relaxed);
}

void ReadWindowsBuildAndUbrForLog(uint32_t* outBuild, uint32_t* outUbr) {
    *outBuild = 0;
    *outUbr = 0;

    constexpr wchar_t kSubKey[] = L"SOFTWARE\\Microsoft\\Windows NT\\CurrentVersion";

    wchar_t buildBuf[32] = {};
    DWORD buildSize = sizeof(buildBuf);
    if (RegGetValueW(HKEY_LOCAL_MACHINE, kSubKey, L"CurrentBuildNumber",
                     RRF_RT_REG_SZ, nullptr, buildBuf, &buildSize) == ERROR_SUCCESS) {
        *outBuild = static_cast<uint32_t>(std::wcstoul(buildBuf, nullptr, 10));
    }

    DWORD ubrVal = 0;
    DWORD ubrSize = sizeof(ubrVal);
    if (RegGetValueW(HKEY_LOCAL_MACHINE, kSubKey, L"UBR",
                     RRF_RT_REG_DWORD, nullptr, &ubrVal, &ubrSize) == ERROR_SUCCESS) {
        *outUbr = static_cast<uint32_t>(ubrVal);
    }
}

// -----------------------------------------------------------------------------
// Uniform wrapper over IID-specific COM layouts
// -----------------------------------------------------------------------------

class VirtualDesktopSession {
   public:
    bool Connect(const ComProfile& profile) {
        if (profile.layout == VtableLayout::Unsupported) {
            return false;
        }

        profile_ = profile;

        HRESULT hr = CoCreateInstance(
            kCLSID_ImmersiveShell,
            nullptr,
            CLSCTX_LOCAL_SERVER,
            kIID_IServiceProvider,
            spServiceProvider_.PutVoid()
        );
        if (FAILED(hr) || !spServiceProvider_) {
            if (g_debugLogging.load(std::memory_order_relaxed)) {
                Wh_Log(L"CoCreateInstance(CLSID_ImmersiveShell) failed: hr=0x%08X", hr);
            }
            return false;
        }

        if (profile_.layout == VtableLayout::Layout_53F5CA0B) {
            hr = spServiceProvider_->QueryService(
                kCLSID_VirtualDesktopManagerInternal,
                profile_.iidManagerInternal,
                spMgr53F5_.PutVoid()
            );
            if (FAILED(hr) || !spMgr53F5_) {
                if (g_debugLogging.load(std::memory_order_relaxed)) {
                    Wh_Log(L"QueryService(VDMI 53F5CA0B) failed: hr=0x%08X", hr);
                }
                return false;
            }
        } else if (profile_.layout == VtableLayout::Layout_A3175F2D) {
            hr = spServiceProvider_->QueryService(
                kCLSID_VirtualDesktopManagerInternal,
                profile_.iidManagerInternal,
                spMgrA317_.PutVoid()
            );
            if (FAILED(hr) || !spMgrA317_) {
                if (g_debugLogging.load(std::memory_order_relaxed)) {
                    Wh_Log(L"QueryService(VDMI A3175F2D) failed: hr=0x%08X", hr);
                }
                return false;
            }
        } else {
            return false;
        }

        return true;
    }

    HRESULT GetCount(UINT* pCount) const {
        if (profile_.layout == VtableLayout::Layout_53F5CA0B) {
            return spMgr53F5_->GetCount(pCount);
        }
        return spMgrA317_->GetCount(pCount);
    }

    HRESULT GetDesktops(IObjectArray** ppDesktops) const {
        if (profile_.layout == VtableLayout::Layout_53F5CA0B) {
            return spMgr53F5_->GetDesktops(ppDesktops);
        }
        return spMgrA317_->GetDesktops(ppDesktops);
    }

    HRESULT CreateVirtualDesktop(IVirtualDesktop** ppNewDesktop) const {
        if (profile_.layout == VtableLayout::Layout_53F5CA0B) {
            return spMgr53F5_->CreateVirtualDesktop(ppNewDesktop);
        }
        return spMgrA317_->CreateVirtualDesktop(ppNewDesktop);
    }

    HRESULT SwitchDesktop(IVirtualDesktop* pDesktop) const {
        if (profile_.layout == VtableLayout::Layout_53F5CA0B) {
            return spMgr53F5_->SwitchDesktop(pDesktop);
        }
        return spMgrA317_->SwitchDesktop(pDesktop);
    }

    HRESULT MoveViewToDesktop(IApplicationView* pView, IVirtualDesktop* pDesktop) const {
        if (profile_.layout == VtableLayout::Layout_53F5CA0B) {
            return spMgr53F5_->MoveViewToDesktop(pView, pDesktop);
        }
        return spMgrA317_->MoveViewToDesktop(pView, pDesktop);
    }

    HRESULT GetApplicationViewCollection(IApplicationViewCollection** ppCollection) const {
        return spServiceProvider_->QueryService(
            kIID_IApplicationViewCollection,
            kIID_IApplicationViewCollection,
            reinterpret_cast<void**>(ppCollection)
        );
    }

    const GUID& DesktopIid() const noexcept { return profile_.iidDesktop; }

   private:
    ComProfile profile_{};
    ComPtr<IServiceProvider> spServiceProvider_;
    ComPtr<IVirtualDesktopManagerInternal_53F5CA0B> spMgr53F5_;
    ComPtr<IVirtualDesktopManagerInternal_A3175F2D> spMgrA317_;
};

bool TryProbeCandidate(const CandidateEntry& entry,
                       ComProfile* outProfile,
                       UINT* outDesktopCount) {
    ComProfile trial{};
    trial.layout = entry.layout;
    trial.iidManagerInternal = entry.iidManagerInternal;
    trial.iidDesktop = entry.iidDesktop;
    trial.name = entry.name;

    VirtualDesktopSession session;
    if (!session.Connect(trial)) {
        return false;
    }

    UINT count = 0;
    HRESULT hr = session.GetCount(&count);
    if (FAILED(hr) || count < 1 || count > 256) {
        Wh_Log(L"Probe %s: GetCount failed or out of range (hr=0x%08X, count=%u)",
               entry.name, hr, count);
        return false;
    }

    ComPtr<IObjectArray> spDesktops;
    hr = session.GetDesktops(spDesktops.Put());
    if (FAILED(hr) || !spDesktops) {
        Wh_Log(L"Probe %s: GetDesktops failed (hr=0x%08X)", entry.name, hr);
        return false;
    }

    ComPtr<IVirtualDesktop> spFirstDesktop;
    hr = spDesktops->GetAt(0, entry.iidDesktop, spFirstDesktop.PutVoid());
    if (SUCCEEDED(hr) && spFirstDesktop) {
        *outProfile = trial;
        *outDesktopCount = count;
        return true;
    }

    Wh_Log(L"Probe %s: GetDesktops succeeded (count=%u) but IVirtualDesktop IID mismatch (hr=0x%08X)",
           entry.name, count, hr);
    return false;
}

ComProfile DetectAndProbeComProfile(uint32_t* outBuild, uint32_t* outUbr, UINT* outInitialCount) {
    ComProfile result{};
    *outInitialCount = 0;

    ReadWindowsBuildAndUbrForLog(outBuild, outUbr);

    ScopedComInit comInit;
    if (!comInit.IsReady()) {
        Wh_Log(L"CoInitializeEx failed during probe: hr=0x%08X", comInit.Result());
        return result;
    }

    // Select vtable layout strictly by which IID QueryService accepts.
    constexpr CandidateEntry kCandidates[] = {
        {VtableLayout::Layout_53F5CA0B, kIID_VDMI_53F5CA0B, kIID_IVirtualDesktop_3F07F4BE,
         L"53F5CA0B (Win11 22H2/23H2 .3085+, 24H2/25H2/26H2)"},
        {VtableLayout::Layout_A3175F2D, kIID_VDMI_A3175F2D, kIID_IVirtualDesktop_3F07F4BE,
         L"A3175F2D (Win11 22H2 .2215+ / early 23H2)"},
    };

    for (const auto& candidate : kCandidates) {
        if (TryProbeCandidate(candidate, &result, outInitialCount)) {
            return result;
        }
    }

    return result;
}

// -----------------------------------------------------------------------------
// Desktop Switching & Foreground Window Moving Logic
// -----------------------------------------------------------------------------

bool IsShellProtectedWindow(HWND hwnd) {
    if (!hwnd || !IsWindow(hwnd)) {
        return true;
    }

    wchar_t className[128] = {};
    if (GetClassNameW(hwnd, className, static_cast<int>(sizeof(className) / sizeof(className[0]))) == 0) {
        return true;
    }

    if (std::wcscmp(className, L"Progman") == 0 ||
        std::wcscmp(className, L"WorkerW") == 0 ||
        std::wcscmp(className, L"Shell_TrayWnd") == 0 ||
        std::wcscmp(className, L"Shell_SecondaryTrayWnd") == 0) {
        return true;
    }

    if (std::wcscmp(className, L"Windows.UI.Core.CoreWindow") == 0) {
        DWORD pid = 0;
        GetWindowThreadProcessId(hwnd, &pid);
        if (pid == GetCurrentProcessId()) {
            return true;
        }
    }

    return false;
}

bool EnsureTargetDesktop(const VirtualDesktopSession& session,
                         uint32_t targetIndex,
                         ComPtr<IVirtualDesktop>* outTargetDesktop) {
    UINT count = 0;
    HRESULT hr = session.GetCount(&count);
    if (FAILED(hr) || count < 1 || count > 256) {
        Wh_Log(L"GetCount failed: hr=0x%08X, count=%u", hr, count);
        return false;
    }

    if (targetIndex >= count) {
        if (!g_autoCreateDesktops.load(std::memory_order_relaxed)) {
            if (g_debugLogging.load(std::memory_order_relaxed)) {
                Wh_Log(L"Target desktop %u exceeds count %u (autoCreate=false), ignoring",
                       targetIndex + 1, count);
            }
            return false;
        }

        const uint32_t desiredCount = targetIndex + 1;
        const uint32_t cappedDesired = desiredCount > kMaxAutoCreateDesktops ? kMaxAutoCreateDesktops : desiredCount;

        for (uint32_t iter = 0; count < cappedDesired && iter < kMaxAutoCreateDesktops; ++iter) {
            ComPtr<IVirtualDesktop> spNewDesktop;
            hr = session.CreateVirtualDesktop(spNewDesktop.Put());
            if (FAILED(hr)) {
                Wh_Log(L"CreateVirtualDesktop failed: hr=0x%08X", hr);
                return false;
            }

            UINT updatedCount = 0;
            hr = session.GetCount(&updatedCount);
            if (FAILED(hr) || updatedCount <= count) {
                Wh_Log(L"Desktop count did not advance after creation (prev=%u, curr=%u, hr=0x%08X)",
                       count, updatedCount, hr);
                return false;
            }
            count = updatedCount;
        }

        if (targetIndex >= count) {
            return false;
        }
    }

    ComPtr<IObjectArray> spDesktops;
    hr = session.GetDesktops(spDesktops.Put());
    if (FAILED(hr) || !spDesktops) {
        Wh_Log(L"GetDesktops failed: hr=0x%08X", hr);
        return false;
    }

    UINT arrayCount = 0;
    hr = spDesktops->GetCount(&arrayCount);
    if (FAILED(hr) || targetIndex >= arrayCount) {
        Wh_Log(L"Target index %u out of IObjectArray bounds (%u, hr=0x%08X)",
               targetIndex, arrayCount, hr);
        return false;
    }

    hr = spDesktops->GetAt(targetIndex, session.DesktopIid(), outTargetDesktop->PutVoid());
    if (FAILED(hr) || !(*outTargetDesktop)) {
        Wh_Log(L"IObjectArray::GetAt(%u) failed: hr=0x%08X", targetIndex, hr);
        return false;
    }

    return true;
}

ComProfile GetOrProbeActiveProfile(bool forceReprobe, const wchar_t* triggerLabel) {
    std::lock_guard<std::mutex> lock(g_profileMutex);

    if (!forceReprobe && g_activeProfile.layout != VtableLayout::Unsupported) {
        return g_activeProfile;
    }

    const ULONGLONG now = GetTickCount64();
    if (!forceReprobe && g_lastProbeTick != 0 && (now - g_lastProbeTick) < kReprobeCooldownMs) {
        return g_activeProfile;
    }

    uint32_t build = 0;
    uint32_t ubr = 0;
    UINT desktopCount = 0;
    g_activeProfile = DetectAndProbeComProfile(&build, &ubr, &desktopCount);

    // Only apply retry cooldown for lazy runtime probes, not early Wh_ModInit boot
    g_lastProbeTick = forceReprobe ? 0ULL : now;

    if (g_activeProfile.layout == VtableLayout::Unsupported) {
        Wh_Log(
            L"[%s] Windows 11 Build %u.%u -> COM service not ready or unsupported (will retry lazily on hotkey)",
            triggerLabel,
            build,
            ubr
        );
    } else {
        Wh_Log(
            L"[%s] Detected Windows 11 Build %u.%u -> Active COM Profile: %s (current desktops: %u)",
            triggerLabel,
            build,
            ubr,
            g_activeProfile.name,
            desktopCount
        );
    }

    return g_activeProfile;
}

bool HandleVirtualDesktopAction(uint32_t targetIndex, bool moveWindow) {
    ScopedComInit comInit;
    if (!comInit.IsReady()) {
        Wh_Log(L"COM not ready in DispatchMessageW thread: hr=0x%08X", comInit.Result());
        return false;
    }

    ComProfile profile = GetOrProbeActiveProfile(false, L"LazyProbe");
    if (profile.layout == VtableLayout::Unsupported) {
        return false;
    }

    VirtualDesktopSession session;
    if (!session.Connect(profile)) {
        Wh_Log(L"ImmersiveShell COM connection failed; attempting automatic re-probe");
        profile = GetOrProbeActiveProfile(true, L"AutoRecover");
        if (profile.layout == VtableLayout::Unsupported || !session.Connect(profile)) {
            Wh_Log(L"Failed to reconnect to ImmersiveShell COM session");
            return false;
        }
    }

    if (!moveWindow) {
        ComPtr<IVirtualDesktop> spTargetDesktop;
        if (!EnsureTargetDesktop(session, targetIndex, &spTargetDesktop)) {
            return true;
        }

        const HRESULT hr = session.SwitchDesktop(spTargetDesktop.Get());
        if (FAILED(hr)) {
            Wh_Log(L"SwitchDesktop(%u) failed: hr=0x%08X", targetIndex + 1, hr);
        } else if (g_debugLogging.load(std::memory_order_relaxed)) {
            Wh_Log(L"Switched to desktop %u", targetIndex + 1);
        }
        return true;
    }

    // Move foreground window (Win + Shift + [1-9])
    HWND fgHwnd = GetForegroundWindow();
    if (IsShellProtectedWindow(fgHwnd)) {
        Wh_Log(L"Foreground HWND (%p) is shell/invalid window, skipping move",
               static_cast<const void*>(fgHwnd));
        return true;
    }

    ComPtr<IVirtualDesktop> spTargetDesktop;
    if (!EnsureTargetDesktop(session, targetIndex, &spTargetDesktop)) {
        return true;
    }

    ComPtr<IApplicationViewCollection> spViewCollection;
    HRESULT hr = session.GetApplicationViewCollection(spViewCollection.Put());
    if (FAILED(hr) || !spViewCollection) {
        Wh_Log(L"QueryService(IApplicationViewCollection) failed: hr=0x%08X", hr);
        return true;
    }

    ComPtr<IApplicationView> spAppView;
    hr = spViewCollection->GetViewForHwnd(fgHwnd, spAppView.Put());
    if (FAILED(hr) || !spAppView) {
        Wh_Log(L"GetViewForHwnd(%p) failed: hr=0x%08X",
               static_cast<const void*>(fgHwnd), hr);
        return true;
    }

    hr = session.MoveViewToDesktop(spAppView.Get(), spTargetDesktop.Get());
    if (FAILED(hr)) {
        Wh_Log(L"MoveViewToDesktop(%p -> desktop %u) failed: hr=0x%08X",
               static_cast<const void*>(fgHwnd), targetIndex + 1, hr);
        return true;
    }

    if (g_debugLogging.load(std::memory_order_relaxed)) {
        Wh_Log(L"Moved HWND %p to desktop %u",
               static_cast<const void*>(fgHwnd), targetIndex + 1);
    }

    if (g_switchFollowsWindow.load(std::memory_order_relaxed)) {
        hr = session.SwitchDesktop(spTargetDesktop.Get());
        if (FAILED(hr)) {
            Wh_Log(L"Follow SwitchDesktop(%u) failed: hr=0x%08X", targetIndex + 1, hr);
        }
    }
    return true;
}

// -----------------------------------------------------------------------------
// DispatchMessageW Hook
// -----------------------------------------------------------------------------

LRESULT WINAPI DispatchMessageW_Hook(const MSG* lpMsg) {
    if (!lpMsg || lpMsg->message != WM_HOTKEY) {
        return DispatchMessageW_Original(lpMsg);
    }

    const UINT modifiers = LOWORD(lpMsg->lParam) & ~MOD_NOREPEAT;
    const UINT vk = HIWORD(lpMsg->lParam);

    if (g_debugLogging.load(std::memory_order_relaxed)) {
        Wh_Log(
            L"WM_HOTKEY observed: hwnd=%p, wParam=%llu, modifiers=0x%X, vk=0x%X",
            static_cast<const void*>(lpMsg->hwnd),
            static_cast<unsigned long long>(lpMsg->wParam),
            modifiers,
            vk
        );
    }

    const bool isTargetKey = (vk >= '1' && vk <= '9');
    const bool isTargetMod = (modifiers == MOD_WIN || modifiers == (MOD_WIN | MOD_SHIFT));

    if (isTargetKey && isTargetMod) {
        const uint32_t targetIndex = static_cast<uint32_t>(vk - '1');
        const bool moveWindow = (modifiers & MOD_SHIFT) != 0;

        if (g_debugLogging.load(std::memory_order_relaxed)) {
            Wh_Log(
                L"Intercepted WM_HOTKEY: vk='%c' (desktop %u), moveWindow=%d",
                static_cast<wchar_t>(vk),
                targetIndex + 1,
                moveWindow ? 1 : 0
            );
        }

        if (!HandleVirtualDesktopAction(targetIndex, moveWindow)) {
            return DispatchMessageW_Original(lpMsg);
        }

        return 0;
    }

    return DispatchMessageW_Original(lpMsg);
}

}  // namespace

BOOL Wh_ModInit() {
    Wh_Log(L"Initializing (v1.0.1)");
    LoadSettings();

    GetOrProbeActiveProfile(true, L"ModInit");

    if (!Wh_SetFunctionHook(
            reinterpret_cast<void*>(DispatchMessageW),
            reinterpret_cast<void*>(DispatchMessageW_Hook),
            reinterpret_cast<void**>(&DispatchMessageW_Original))) {
        Wh_Log(L"Failed to hook user32.dll!DispatchMessageW");
        return FALSE;
    }

    Wh_Log(L"Hooked user32.dll!DispatchMessageW successfully");
    return TRUE;
}

void Wh_ModUninit() {
    Wh_Log(L"Uninitializing");
}

void Wh_ModSettingsChanged() {
    Wh_Log(L"Settings changed, reloading");
    LoadSettings();
}

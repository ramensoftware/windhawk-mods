// ==WindhawkMod==
// @id              drag-window-across-desktops
// @name            Drag Window Across Virtual Desktops
// @description     Switch virtual desktops with the wheel while dragging a title bar
// @version         0.1.0
// @author          Satyamkush901
// @github          https://github.com/Satyamkush901
// @include         windhawk.exe
// @compilerOptions -lole32 -luuid -lshell32
// @license         MIT
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Drag Window Across Virtual Desktops

Move a window between neighboring virtual desktops by dragging its title bar
and scrolling the mouse wheel. Default gesture: hold the left mouse button on
the title bar, move the window, then hold Ctrl and scroll. Scroll up selects
the previous desktop; scroll down selects the next. The window follows the
pointer if Windows ends the native move loop during a switch.

Left-button mode tracks the system move-size loop and accepts drags begun in
the title-bar area. The event also covers resize loops, so the mod filters
window edges and checks that the window size remains unchanged. Right- and
middle-button modes use a separate caption hit-test and may suppress the
matching title-bar click.

Settings let you choose Ctrl, Shift, Alt, or no modifier; left, right, or
middle drag button; vertical, horizontal, or either wheel; reverse direction;
and switch cooldown.

Virtual Desktop Helper offers hotkeys for moving windows between desktops,
while WinPager offers hotkeys and a desktop pager. This mod adds a distinct
mouse-wheel gesture during a title-bar drag, so users can choose the next
desktop without first releasing and refocusing the window. That interaction
would need extra drag-state and wheel-hook behavior in those existing mods.

**Experimental:** moving and switching windows uses undocumented Windows
virtual-desktop COM interfaces. It runs as a Windhawk tool process to keep the
mouse hook code outside Explorer. Desktop switching is enabled only on builds
26100 through 26999; this is not a guarantee of compatibility across that range.
It has been exercised on build 26300.10248. An earlier test coincided with an
Explorer crash in the Windows desktop switcher module; the exact cause was not
established. Keep work saved and disable the mod if Explorer becomes unstable.
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- Modifier: ctrl
  $name: Trigger modifier
  $options:
    - ctrl: Ctrl
    - shift: Shift
    - alt: Alt
    - none: None
- DragButton: left
  $name: Drag button
  $options:
    - left: Left mouse button
    - right: Right mouse button
    - middle: Middle mouse button
- WheelAxis: both
  $name: Wheel axis
  $options:
    - vertical: Vertical
    - horizontal: Horizontal
    - both: Vertical or horizontal
- ReverseDirection: false
  $name: Reverse wheel direction
- ThrottleMs: 750
  $name: Desktop switch cooldown (ms)
  $description: Values are clamped to 750-2500 ms.
*/
// ==/WindhawkModSettings==

#include <windows.h>
#include <objbase.h>
#include <servprov.h>
#include <objectarray.h>

#include <algorithm>
#include <atomic>
#include <cstdlib>

namespace {

constexpr UINT WM_APP_SWITCH_DESKTOP = WM_APP + 0x51;
constexpr int kMoveViewToDesktopIndex = 4;
constexpr int kGetCurrentDesktopIndex = 6;
constexpr int kGetDesktopsIndex = 7;
constexpr int kSwitchDesktopIndex = 9;
constexpr int kSwitchDesktopWithAnimationIndex = 22;
constexpr UINT kWheelDelta = WHEEL_DELTA;

const CLSID kClsidImmersiveShell =
    {0xC2F03A33, 0x21F5, 0x47FA, {0xB4, 0xBB, 0x15, 0x63, 0x62, 0xA2, 0xF2, 0x39}};
const CLSID kClsidVirtualDesktopManagerInternal =
    {0xC5E0CDCA, 0x7B6E, 0x41B2, {0x9F, 0xC4, 0xD9, 0x39, 0x75, 0xCC, 0x46, 0x7B}};
const IID kIidVirtualDesktopManagerInternal =
    {0x53F5CA0B, 0x158F, 0x4124, {0x90, 0x0C, 0x05, 0x71, 0x58, 0x06, 0x0B, 0x27}};
const IID kIidVirtualDesktop =
    {0x3F07F4BE, 0xB107, 0x441A, {0xAF, 0x0F, 0x39, 0xD8, 0x25, 0x29, 0x07, 0x2C}};
const IID kIidApplicationViewCollection =
    {0x1841C6D7, 0x4F9D, 0x42C0, {0xAF, 0x41, 0x87, 0x47, 0x53, 0x8F, 0x10, 0xE5}};

struct IApplicationView : IUnknown {};

struct IVirtualDesktop : IUnknown {
    virtual HRESULT STDMETHODCALLTYPE IsViewVisible(IUnknown*, BOOL*) = 0;
    virtual HRESULT STDMETHODCALLTYPE GetId(GUID*) = 0;
};

struct IApplicationViewCollection : IUnknown {
    virtual HRESULT STDMETHODCALLTYPE GetViews(IObjectArray**) = 0;
    virtual HRESULT STDMETHODCALLTYPE GetViewsByZOrder(IObjectArray**) = 0;
    virtual HRESULT STDMETHODCALLTYPE GetViewsByAppUserModelId(LPCWSTR, IObjectArray**) = 0;
    virtual HRESULT STDMETHODCALLTYPE GetViewForHwnd(HWND, IApplicationView**) = 0;
};

struct IVirtualDesktopManagerInternal : IUnknown {};

template <typename T>
T GetVTableFunction(void* object, int index) {
    return reinterpret_cast<T>((*reinterpret_cast<void***>(object))[index]);
}

enum class Modifier { Ctrl, Shift, Alt, None };
enum class DragButton { Left, Right, Middle };
enum class WheelAxis { Vertical, Horizontal, Both };

Modifier g_modifier = Modifier::Ctrl;
DragButton g_dragButton = DragButton::Left;
WheelAxis g_wheelAxis = WheelAxis::Both;
bool g_reverseDirection = false;
UINT g_throttleMs = 750;

HANDLE g_actionThread = nullptr;
HANDLE g_hookThread = nullptr;
HANDLE g_actionReadyEvent = nullptr;
HANDLE g_hookReadyEvent = nullptr;
DWORD g_actionThreadId = 0;
DWORD g_hookThreadId = 0;
bool g_actionComInitialized = false;
bool g_hookInstalled = false;
HHOOK g_mouseHook = nullptr;
HWINEVENTHOOK g_moveSizeHook = nullptr;
std::atomic<HWND> g_nativeMoveWindow{nullptr};
LONG g_nativeMoveStartWidth = 0;
LONG g_nativeMoveStartHeight = 0;

// COM pointers are created and used only on the action thread.
IServiceProvider* g_serviceProvider = nullptr;
IVirtualDesktopManagerInternal* g_desktopManager = nullptr;
IApplicationViewCollection* g_viewCollection = nullptr;

// Drag state is owned by the low-level-hook thread.
bool g_dragCandidate = false;
bool g_dragActive = false;
bool g_customDrag = false;
bool g_fallbackActive = false;
HWND g_dragWindow = nullptr;
POINT g_dragStartPoint{};
POINT g_windowOffset{};
int g_wheelAccumulator = 0;
ULONGLONG g_lastQueuedSwitch = 0;
std::atomic<HWND> g_fallbackRequestedWindow{nullptr};

DWORD GetWindowsBuild() {
    HMODULE ntdll = GetModuleHandleW(L"ntdll.dll");
    using RtlGetVersionFn = LONG(WINAPI*)(PRTL_OSVERSIONINFOW);
    auto rtlGetVersion = ntdll ? reinterpret_cast<RtlGetVersionFn>(
                                     GetProcAddress(ntdll, "RtlGetVersion"))
                               : nullptr;
    RTL_OSVERSIONINFOW version{};
    version.dwOSVersionInfoSize = sizeof(version);
    return rtlGetVersion && rtlGetVersion(&version) == 0 ? version.dwBuildNumber : 0;
}

void LoadSettings() {
    PCWSTR value = Wh_GetStringSetting(L"Modifier");
    if (value) {
        if (_wcsicmp(value, L"shift") == 0) g_modifier = Modifier::Shift;
        else if (_wcsicmp(value, L"alt") == 0) g_modifier = Modifier::Alt;
        else if (_wcsicmp(value, L"none") == 0) g_modifier = Modifier::None;
        else g_modifier = Modifier::Ctrl;
        Wh_FreeStringSetting(value);
    }

    value = Wh_GetStringSetting(L"DragButton");
    if (value) {
        if (_wcsicmp(value, L"right") == 0) g_dragButton = DragButton::Right;
        else if (_wcsicmp(value, L"middle") == 0) g_dragButton = DragButton::Middle;
        else g_dragButton = DragButton::Left;
        Wh_FreeStringSetting(value);
    }

    value = Wh_GetStringSetting(L"WheelAxis");
    if (value) {
        if (_wcsicmp(value, L"vertical") == 0) g_wheelAxis = WheelAxis::Vertical;
        else if (_wcsicmp(value, L"horizontal") == 0) g_wheelAxis = WheelAxis::Horizontal;
        else g_wheelAxis = WheelAxis::Both;
        Wh_FreeStringSetting(value);
    }

    g_reverseDirection = Wh_GetIntSetting(L"ReverseDirection") != 0;
    int throttle = Wh_GetIntSetting(L"ThrottleMs");
    // Avoid issuing desktop transitions while the shell switcher is animating.
    g_throttleMs = static_cast<UINT>(std::clamp(throttle, 750, 2500));
}

bool InitializeDesktopApi() {
    DWORD build = GetWindowsBuild();
    if (build < 26100 || build >= 27000) {
        Wh_Log(L"Unsupported Windows build %lu; this draft supports 26100-26999 only", build);
        return false;
    }

    HRESULT hr = CoCreateInstance(kClsidImmersiveShell, nullptr, CLSCTX_LOCAL_SERVER,
                                  IID_IServiceProvider,
                                  reinterpret_cast<void**>(&g_serviceProvider));
    if (FAILED(hr) || !g_serviceProvider) {
        Wh_Log(L"Could not connect to ImmersiveShell: 0x%08X", hr);
        return false;
    }

    hr = g_serviceProvider->QueryService(kClsidVirtualDesktopManagerInternal,
                                         kIidVirtualDesktopManagerInternal,
                                         reinterpret_cast<void**>(&g_desktopManager));
    if (FAILED(hr) || !g_desktopManager) {
        Wh_Log(L"Could not get the internal desktop manager: 0x%08X", hr);
        return false;
    }

    hr = g_serviceProvider->QueryService(kIidApplicationViewCollection,
                                         kIidApplicationViewCollection,
                                         reinterpret_cast<void**>(&g_viewCollection));
    if (FAILED(hr) || !g_viewCollection) {
        Wh_Log(L"Could not get the application-view collection: 0x%08X", hr);
        return false;
    }

    Wh_Log(L"Virtual desktop API ready on Windows build %lu", build);
    return true;
}

void ReleaseDesktopApi() {
    if (g_viewCollection) {
        g_viewCollection->Release();
        g_viewCollection = nullptr;
    }
    if (g_desktopManager) {
        g_desktopManager->Release();
        g_desktopManager = nullptr;
    }
    if (g_serviceProvider) {
        g_serviceProvider->Release();
        g_serviceProvider = nullptr;
    }
}

IVirtualDesktop* GetDesktopAt(UINT index, IObjectArray* desktops) {
    IVirtualDesktop* desktop = nullptr;
    if (desktops) {
        desktops->GetAt(index, kIidVirtualDesktop,
                        reinterpret_cast<void**>(&desktop));
    }
    return desktop;
}

bool GetAdjacentDesktop(int direction, IVirtualDesktop** targetDesktop) {
    *targetDesktop = nullptr;
    IVirtualDesktop* current = nullptr;
    IObjectArray* desktops = nullptr;

    auto getCurrent = GetVTableFunction<HRESULT(STDMETHODCALLTYPE*)(
        void*, IVirtualDesktop**)>(g_desktopManager, kGetCurrentDesktopIndex);
    HRESULT hr = getCurrent(g_desktopManager, &current);
    if (FAILED(hr) || !current) {
        Wh_Log(L"GetCurrentDesktop failed: 0x%08X", hr);
        return false;
    }

    auto getDesktops = GetVTableFunction<HRESULT(STDMETHODCALLTYPE*)(
        void*, IObjectArray**)>(g_desktopManager, kGetDesktopsIndex);
    hr = getDesktops(g_desktopManager, &desktops);
    if (FAILED(hr) || !desktops) {
        Wh_Log(L"GetDesktops failed: 0x%08X", hr);
        current->Release();
        return false;
    }

    GUID currentId{};
    hr = current->GetId(&currentId);
    current->Release();
    if (FAILED(hr)) {
        desktops->Release();
        return false;
    }

    UINT count = 0;
    desktops->GetCount(&count);
    int currentIndex = -1;
    for (UINT i = 0; i < count; ++i) {
        IVirtualDesktop* item = GetDesktopAt(i, desktops);
        if (!item) continue;
        GUID id{};
        bool match = SUCCEEDED(item->GetId(&id)) && IsEqualGUID(id, currentId);
        item->Release();
        if (match) {
            currentIndex = static_cast<int>(i);
            break;
        }
    }

    int targetIndex = currentIndex + direction;
    if (currentIndex < 0 || targetIndex < 0 || targetIndex >= static_cast<int>(count)) {
        Wh_Log(L"No adjacent desktop in direction %d", direction);
        desktops->Release();
        return false;
    }

    *targetDesktop = GetDesktopAt(static_cast<UINT>(targetIndex), desktops);
    desktops->Release();
    return *targetDesktop != nullptr;
}

bool SwitchToDesktop(IVirtualDesktop* target) {
    auto animatedSwitch = GetVTableFunction<HRESULT(STDMETHODCALLTYPE*)(
        void*, IVirtualDesktop*)>(g_desktopManager,
                                 kSwitchDesktopWithAnimationIndex);
    HRESULT hr = animatedSwitch(g_desktopManager, target);
    if (SUCCEEDED(hr)) return true;

    Wh_Log(L"SwitchDesktopWithAnimation failed: 0x%08X; trying direct switch", hr);
    auto directSwitch = GetVTableFunction<HRESULT(STDMETHODCALLTYPE*)(
        void*, IVirtualDesktop*)>(g_desktopManager, kSwitchDesktopIndex);
    hr = directSwitch(g_desktopManager, target);
    if (FAILED(hr)) Wh_Log(L"Direct SwitchDesktop failed: 0x%08X", hr);
    return SUCCEEDED(hr);
}

bool MoveAndSwitch(HWND hwnd, int direction) {
    Wh_Log(L"Attempting drag switch for hwnd=%p direction=%d", hwnd, direction);
    IVirtualDesktop* target = nullptr;
    if (!GetAdjacentDesktop(direction, &target)) return false;

    IApplicationView* view = nullptr;
    HRESULT hr = g_viewCollection->GetViewForHwnd(hwnd, &view);
    if (FAILED(hr) || !view) {
        Wh_Log(L"GetViewForHwnd failed: 0x%08X", hr);
        target->Release();
        return false;
    }

    auto moveFn = GetVTableFunction<HRESULT(STDMETHODCALLTYPE*)(
        void*, IApplicationView*, IVirtualDesktop*)>(g_desktopManager,
                                                     kMoveViewToDesktopIndex);
    hr = moveFn(g_desktopManager, view, target);
    view->Release();
    if (FAILED(hr)) {
        Wh_Log(L"MoveViewToDesktop failed: 0x%08X", hr);
        target->Release();
        return false;
    }

    bool switched = SwitchToDesktop(target);
    target->Release();
    if (switched) {
        Wh_Log(L"Moved drag window and switched desktop, direction=%d", direction);
        return true;
    }
    return false;
}

DWORD WINAPI ActionThreadProc(void*) {
    g_actionThreadId = GetCurrentThreadId();
    g_actionComInitialized = false;
    MSG queueMessage{};
    PeekMessageW(&queueMessage, nullptr, 0, 0, PM_NOREMOVE);
    HRESULT comResult = CoInitializeEx(nullptr, COINIT_APARTMENTTHREADED);
    if (FAILED(comResult)) {
        Wh_Log(L"COM initialization failed: 0x%08X", comResult);
        SetEvent(g_actionReadyEvent);
        return 0;
    }

    g_actionComInitialized = true;
    SetEvent(g_actionReadyEvent);

    MSG message{};
    while (GetMessageW(&message, nullptr, 0, 0) > 0) {
        if (message.message == WM_APP_SWITCH_DESKTOP) {
            HWND hwnd = reinterpret_cast<HWND>(message.wParam);
            int direction = static_cast<int>(message.lParam);
            // Reconnect for each action so startup delays or Explorer restarts
            // don't permanently disable desktop switching.
            g_fallbackRequestedWindow.store(hwnd, std::memory_order_release);
            if (!InitializeDesktopApi() || !MoveAndSwitch(hwnd, direction)) {
                g_fallbackRequestedWindow.store(nullptr, std::memory_order_release);
            }
            ReleaseDesktopApi();
        }
    }

    ReleaseDesktopApi();
    CoUninitialize();
    return 0;
}

bool IsModifierDown() {
    switch (g_modifier) {
        case Modifier::Ctrl: return (GetAsyncKeyState(VK_CONTROL) & 0x8000) != 0;
        case Modifier::Shift: return (GetAsyncKeyState(VK_SHIFT) & 0x8000) != 0;
        case Modifier::Alt: return (GetAsyncKeyState(VK_MENU) & 0x8000) != 0;
        case Modifier::None: return true;
    }
    return false;
}

bool IsConfiguredButtonDown() {
    int key = g_dragButton == DragButton::Left ? VK_LBUTTON
            : g_dragButton == DragButton::Right ? VK_RBUTTON
                                                : VK_MBUTTON;
    if (g_dragButton == DragButton::Left && GetSystemMetrics(SM_SWAPBUTTON)) {
        key = VK_RBUTTON;
    }
    return (GetAsyncKeyState(key) & 0x8000) != 0;
}

bool IsPrimaryMouseButtonDown() {
    int key = GetSystemMetrics(SM_SWAPBUTTON) ? VK_RBUTTON : VK_LBUTTON;
    return (GetAsyncKeyState(key) & 0x8000) != 0;
}

bool IsCaptionPoint(POINT point, HWND* resultWindow) {
    HWND hit = WindowFromPoint(point);
    if (!hit) return false;
    HWND root = GetAncestor(hit, GA_ROOTOWNER);
    if (!root || !IsWindowVisible(root)) return false;
    LONG_PTR style = GetWindowLongPtrW(root, GWL_STYLE);
    LONG_PTR exStyle = GetWindowLongPtrW(root, GWL_EXSTYLE);
    if ((style & WS_CHILD) || (exStyle & WS_EX_TOOLWINDOW)) return false;

    DWORD_PTR hitTestResult = HTNOWHERE;
    LPARAM packedPoint = MAKELPARAM(static_cast<SHORT>(point.x),
                                    static_cast<SHORT>(point.y));
    LRESULT sent = SendMessageTimeoutW(root, WM_NCHITTEST, 0, packedPoint,
                                       SMTO_ABORTIFHUNG | SMTO_BLOCK, 80,
                                       &hitTestResult);
    if (!sent || static_cast<LRESULT>(hitTestResult) != HTCAPTION) return false;
    *resultWindow = root;
    return true;
}

bool IsCustomCaptionBandPoint(HWND hwnd, POINT point) {
    LONG_PTR style = GetWindowLongPtrW(hwnd, GWL_STYLE);
    if ((style & WS_CAPTION) == 0 || (style & WS_CHILD) != 0) return false;

    RECT rect{};
    if (!GetWindowRect(hwnd, &rect)) return false;
    int bandHeight = GetSystemMetrics(SM_CYCAPTION) +
                     2 * GetSystemMetrics(SM_CYSIZEFRAME);
    bandHeight = std::max(bandHeight, 1);
    return point.y >= rect.top && point.y < rect.top + bandHeight &&
           point.x >= rect.left && point.x < rect.right;
}

void ResetDrag() {
    if (g_dragActive) Wh_Log(L"Title-bar drag ended");
    HWND oldWindow = g_dragWindow;
    g_dragCandidate = false;
    g_dragActive = false;
    g_customDrag = false;
    g_fallbackActive = false;
    g_dragWindow = nullptr;
    g_wheelAccumulator = 0;
    if (g_fallbackRequestedWindow.load(std::memory_order_acquire) == oldWindow) {
        g_fallbackRequestedWindow.store(nullptr, std::memory_order_release);
    }
}

void BeginDragCandidate(HWND hwnd, POINT point, bool custom) {
    RECT rect{};
    if (!GetWindowRect(hwnd, &rect)) return;
    g_dragCandidate = true;
    g_dragActive = false;
    g_customDrag = custom;
    g_fallbackActive = false;
    g_dragWindow = hwnd;
    g_dragStartPoint = point;
    g_windowOffset.x = point.x - rect.left;
    g_windowOffset.y = point.y - rect.top;
    g_wheelAccumulator = 0;
}

void FollowCursor(POINT cursor) {
    if (!g_dragWindow || !IsWindow(g_dragWindow)) return;
    int x = cursor.x - g_windowOffset.x;
    int y = cursor.y - g_windowOffset.y;
    SetWindowPos(g_dragWindow, nullptr, x, y, 0, 0,
                 SWP_NOSIZE | SWP_NOZORDER | SWP_NOACTIVATE | SWP_ASYNCWINDOWPOS);
}

bool IsSelectedWheelAxis(bool vertical) {
    if (g_wheelAxis == WheelAxis::Both) return true;
    return vertical ? g_wheelAxis == WheelAxis::Vertical
                    : g_wheelAxis == WheelAxis::Horizontal;
}

bool QueueDesktopSwitch(int direction) {
    ULONGLONG now = GetTickCount64();
    if (now - g_lastQueuedSwitch < g_throttleMs) {
        Wh_Log(L"Wheel trigger throttled (%u ms)", g_throttleMs);
        return false;
    }

    if (!g_actionThreadId || !PostThreadMessageW(
            g_actionThreadId, WM_APP_SWITCH_DESKTOP,
            reinterpret_cast<WPARAM>(g_dragWindow),
            static_cast<LPARAM>(direction))) {
        Wh_Log(L"Could not queue desktop switch");
        return false;
    }

    g_lastQueuedSwitch = now;
    Wh_Log(L"Desktop switch queued; direction=%d", direction);
    return true;
}

LRESULT CALLBACK LowLevelMouseProc(int code, WPARAM wParam, LPARAM lParam) {
    if (code < 0 || !lParam) return CallNextHookEx(g_mouseHook, code, wParam, lParam);
    const auto* mouse = reinterpret_cast<const MSLLHOOKSTRUCT*>(lParam);
    if (mouse->flags & LLMHF_INJECTED) {
        return CallNextHookEx(g_mouseHook, code, wParam, lParam);
    }

    POINT point = mouse->pt;
    const bool leftSelected = g_dragButton == DragButton::Left;
    const bool rightSelected = g_dragButton == DragButton::Right;
    const bool middleSelected = g_dragButton == DragButton::Middle;
    bool swallowCustomButton = false;

    if (!leftSelected && IsModifierDown() &&
        ((wParam == WM_RBUTTONDOWN && rightSelected) ||
         (wParam == WM_MBUTTONDOWN && middleSelected))) {
        HWND captionWindow = nullptr;
        bool captionHit = IsCaptionPoint(point, &captionWindow);
        if (!captionHit) {
            HWND hit = WindowFromPoint(point);
            HWND root = hit ? GetAncestor(hit, GA_ROOTOWNER) : nullptr;
            if (root && IsWindowVisible(root) && IsCustomCaptionBandPoint(root, point)) {
                captionWindow = root;
            }
        }
        Wh_Log(L"Drag-button down; captionHit=%d", captionHit);
        if (captionWindow) {
            const bool custom = true;
            if (IsZoomed(captionWindow)) {
                Wh_Log(L"Custom right/middle drag ignored for maximized window");
            } else {
                BeginDragCandidate(captionWindow, point, custom);
                swallowCustomButton = custom;
            }
        }
    }

    if (g_dragCandidate && g_customDrag &&
        ((wParam == WM_RBUTTONUP && rightSelected) ||
         (wParam == WM_MBUTTONUP && middleSelected))) {
        ResetDrag();
        return 1;
    }

    if (g_dragCandidate && !g_customDrag && wParam == WM_LBUTTONUP && leftSelected) {
        ResetDrag();
    }

    if (wParam == WM_MOUSEMOVE && leftSelected && IsConfiguredButtonDown()) {
        HWND nativeWindow = g_nativeMoveWindow.load(std::memory_order_acquire);
        if (nativeWindow && IsWindow(nativeWindow) && !g_dragActive) {
            RECT rect{};
            if (GetWindowRect(nativeWindow, &rect) &&
                rect.right - rect.left == g_nativeMoveStartWidth &&
                rect.bottom - rect.top == g_nativeMoveStartHeight) {
                g_dragWindow = nativeWindow;
                g_windowOffset = {point.x - rect.left, point.y - rect.top};
                g_dragActive = true;
                g_dragCandidate = true;
                Wh_Log(L"Native move started for hwnd=%p", nativeWindow);
            }
        }
    }

    if (wParam == WM_MOUSEMOVE && g_dragCandidate && IsConfiguredButtonDown()) {
        int dx = std::abs(point.x - g_dragStartPoint.x);
        int dy = std::abs(point.y - g_dragStartPoint.y);
        int thresholdX = std::max(1, GetSystemMetrics(SM_CXDRAG));
        int thresholdY = std::max(1, GetSystemMetrics(SM_CYDRAG));
        if (!g_dragActive && (dx >= thresholdX || dy >= thresholdY)) {
            g_dragActive = true;
            Wh_Log(L"Custom title-bar drag started for hwnd=%p", g_dragWindow);
            if (g_customDrag) {
                g_fallbackActive = true;
                Wh_Log(L"Custom drag-follow fallback activated");
            }
        }

        if (g_dragActive && g_fallbackActive) FollowCursor(point);
    }

    bool verticalWheel = wParam == WM_MOUSEWHEEL;
    bool horizontalWheel = wParam == WM_MOUSEHWHEEL;
    if ((verticalWheel || horizontalWheel) && g_dragActive &&
        IsSelectedWheelAxis(verticalWheel)) {
        SHORT delta = static_cast<SHORT>(HIWORD(mouse->mouseData));
        bool modifierDown = IsModifierDown();
        Wh_Log(L"Wheel check; axis=%s delta=%d modifier=%d drag=%d",
                     verticalWheel ? L"vertical" : L"horizontal",
                     delta, modifierDown, g_dragActive);
        if (delta != 0 && modifierDown && g_dragWindow && IsWindow(g_dragWindow)) {
            int direction = verticalWheel ? (delta > 0 ? -1 : 1)
                                          : (delta > 0 ? 1 : -1);
            if (g_reverseDirection) direction = -direction;
            g_wheelAccumulator += direction * static_cast<int>(std::abs(delta));
            g_wheelAccumulator = std::clamp(g_wheelAccumulator,
                                            -static_cast<int>(kWheelDelta * 8),
                                            static_cast<int>(kWheelDelta * 8));
            if (std::abs(g_wheelAccumulator) >= static_cast<int>(kWheelDelta)) {
                int step = g_wheelAccumulator > 0 ? 1 : -1;
                if (QueueDesktopSwitch(step)) {
                    g_wheelAccumulator -= step * static_cast<int>(kWheelDelta);
                }
            }
            return 1;
        }
    }

    if (swallowCustomButton) return 1;
    return CallNextHookEx(g_mouseHook, code, wParam, lParam);
}

void CALLBACK MoveSizeEventProc(HWINEVENTHOOK, DWORD event, HWND hwnd, LONG idObject,
                                 LONG idChild, DWORD, DWORD) {
    if (idObject != OBJID_WINDOW || idChild != CHILDID_SELF || !hwnd) return;
    if (event == EVENT_SYSTEM_MOVESIZESTART) {
        // The system also reports resize loops. Ignore window-edge drags so a
        // Ctrl+wheel resize doesn't qualify as a title-bar drag.
        RECT rect{};
        POINT cursor{};
        if (!GetWindowRect(hwnd, &rect) || !GetCursorPos(&cursor)) return;
        const int edgeX = std::max(GetSystemMetrics(SM_CXSIZEFRAME) +
                                   GetSystemMetrics(SM_CXPADDEDBORDER), 1);
        const int edgeY = std::max(GetSystemMetrics(SM_CYSIZEFRAME) +
                                   GetSystemMetrics(SM_CXPADDEDBORDER), 1);
        const int captionHeight = GetSystemMetrics(SM_CYCAPTION) + edgeY;
        if (!IsPrimaryMouseButtonDown() ||
            cursor.x < rect.left + edgeX || cursor.x >= rect.right - edgeX ||
            cursor.y < rect.top + edgeY || cursor.y >= rect.top + captionHeight ||
            cursor.y >= rect.bottom - edgeY) return;
        g_nativeMoveStartWidth = rect.right - rect.left;
        g_nativeMoveStartHeight = rect.bottom - rect.top;
        g_nativeMoveWindow.store(hwnd, std::memory_order_release);
    } else if (event == EVENT_SYSTEM_MOVESIZEEND) {
        HWND expected = hwnd;
        g_nativeMoveWindow.compare_exchange_strong(expected, nullptr,
                                                    std::memory_order_acq_rel);
        if (g_dragWindow == hwnd &&
            g_fallbackRequestedWindow.load(std::memory_order_acquire) == hwnd) {
            g_fallbackActive = true;
            Wh_Log(L"Native move loop ended; cursor-follow fallback activated");
        } else if (g_dragWindow == hwnd) {
            g_dragActive = false;
            g_dragCandidate = false;
            g_dragWindow = nullptr;
            g_wheelAccumulator = 0;
        }
    }
}

DWORD WINAPI HookThreadProc(void*) {
    g_hookThreadId = GetCurrentThreadId();
    MSG queueMessage{};
    PeekMessageW(&queueMessage, nullptr, 0, 0, PM_NOREMOVE);
    g_moveSizeHook = SetWinEventHook(EVENT_SYSTEM_MOVESIZESTART,
                                    EVENT_SYSTEM_MOVESIZEEND, nullptr,
                                    MoveSizeEventProc, 0, 0,
                                    WINEVENT_OUTOFCONTEXT | WINEVENT_SKIPOWNPROCESS);
    if (!g_moveSizeHook) {
        Wh_Log(L"Could not install move-size event hook (error %lu)", GetLastError());
    }
    HMODULE module = nullptr;
    BOOL gotModule = GetModuleHandleExW(
        GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS | GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
        reinterpret_cast<LPCWSTR>(&LowLevelMouseProc), &module);
    if (gotModule) {
        g_mouseHook = SetWindowsHookExW(WH_MOUSE_LL, LowLevelMouseProc, module, 0);
    }
    g_hookInstalled = g_mouseHook != nullptr && g_moveSizeHook != nullptr;
    if (!g_mouseHook) {
        Wh_Log(L"Could not install low-level mouse hook (error %lu)", GetLastError());
    } else if (g_hookInstalled) {
        Wh_Log(L"Low-level mouse and move-size event hooks installed");
    }
    SetEvent(g_hookReadyEvent);

    if (g_hookInstalled) {
        MSG message{};
        while (GetMessageW(&message, nullptr, 0, 0) > 0) {
            TranslateMessage(&message);
            DispatchMessageW(&message);
        }
    }
    if (g_mouseHook) {
        UnhookWindowsHookEx(g_mouseHook);
        g_mouseHook = nullptr;
    }
    if (g_moveSizeHook) {
        UnhookWinEvent(g_moveSizeHook);
        g_moveSizeHook = nullptr;
    }
    return 0;
}

void StopThread(HANDLE* thread, DWORD threadId) {
    if (!*thread) return;
    if (threadId) PostThreadMessageW(threadId, WM_QUIT, 0, 0);
    WaitForSingleObject(*thread, INFINITE);
    CloseHandle(*thread);
    *thread = nullptr;
}

}  // namespace

BOOL WhTool_ModInit() {
    LoadSettings();

    DWORD build = GetWindowsBuild();
    if (build < 26100 || build >= 27000) {
        Wh_Log(L"Unsupported Windows build %lu; supported range is 26100-26999", build);
        return FALSE;
    }

    g_actionReadyEvent = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    g_hookReadyEvent = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    if (!g_actionReadyEvent || !g_hookReadyEvent) {
        Wh_Log(L"Could not create worker startup events");
        if (g_actionReadyEvent) CloseHandle(g_actionReadyEvent);
        if (g_hookReadyEvent) CloseHandle(g_hookReadyEvent);
        g_actionReadyEvent = g_hookReadyEvent = nullptr;
        return FALSE;
    }

    g_actionThread = CreateThread(nullptr, 0, ActionThreadProc, nullptr, 0, nullptr);
    if (!g_actionThread || WaitForSingleObject(g_actionReadyEvent, 10000) != WAIT_OBJECT_0 ||
        !g_actionComInitialized) {
        Wh_Log(L"Action worker failed to initialize");
        StopThread(&g_actionThread, g_actionThreadId);
        CloseHandle(g_actionReadyEvent);
        CloseHandle(g_hookReadyEvent);
        g_actionReadyEvent = g_hookReadyEvent = nullptr;
        return FALSE;
    }

    g_hookThread = CreateThread(nullptr, 0, HookThreadProc, nullptr, 0, nullptr);
    if (!g_hookThread || WaitForSingleObject(g_hookReadyEvent, 10000) != WAIT_OBJECT_0 ||
        !g_hookInstalled) {
        Wh_Log(L"Hook worker failed to initialize");
        StopThread(&g_hookThread, g_hookThreadId);
        StopThread(&g_actionThread, g_actionThreadId);
        CloseHandle(g_actionReadyEvent);
        CloseHandle(g_hookReadyEvent);
        g_actionReadyEvent = g_hookReadyEvent = nullptr;
        return FALSE;
    }

    return TRUE;
}

void WhTool_ModUninit() {
    StopThread(&g_hookThread, g_hookThreadId);
    StopThread(&g_actionThread, g_actionThreadId);
    if (g_actionReadyEvent) CloseHandle(g_actionReadyEvent);
    if (g_hookReadyEvent) CloseHandle(g_hookReadyEvent);
    g_actionReadyEvent = g_hookReadyEvent = nullptr;
}

void WhTool_ModSettingsChanged() {
    WhTool_ModUninit();
    if (!WhTool_ModInit()) Wh_Log(L"Worker restart failed after settings change");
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

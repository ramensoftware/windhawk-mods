// ==WindhawkMod==
// @id              explorer-touchpad-back-forward
// @name            Explorer Touchpad Back/Forward
// @name:zh-CN      资源管理器触摸板前进后退
// @description     Swipe left or right with two fingers on a touchpad to go Back and Forward in File Explorer, with native visual feedback.
// @description:zh-CN 在文件资源管理器中用触摸板双指左右滑动前进/后退，带原生风格箭头动画。
// @version         1.0.0
// @author          yzqb
// @github          https://github.com/yzqb
// @include         explorer.exe
// @architecture    x86-64
// @compilerOptions -lhid -lgdiplus -ldwmapi -lole32 -loleaut32 -luuid -luser32 -lgdi32 -ladvapi32
// @license         MIT
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Explorer Touchpad Back/Forward

Use two-finger horizontal swipes on a **Windows Precision Touchpad** to navigate **Back** and **Forward** in File Explorer, just like in modern web browsers.

![Back navigation demo](https://raw.githubusercontent.com/yzqb/explorer-touchpad-back-forward/main/assets/demo.gif)

## Usage

Hover over (or focus) a File Explorer window and swipe horizontally with two fingers:

- Swipe **right** → **Back**
- Swipe **left** → **Forward**

## Key Features

- **Browser-like feel**: Swipe distance and directional sensitivity match modern desktop browsers.
- **Horizontal scroll protection**: If the folder has a horizontal scrollbar that isn't at the edge yet, swiping scrolls normally; release and swipe again at the edge to navigate.
- **History-aware**: Works with Windows 11 tabs; when there is no Back or Forward history for the active tab, no indicator is shown.
- **Native Windows 11 look**: Smooth floating circular arrow indicator that automatically matches Light/Dark mode and your Windows accent color.
- **Non-blocking**: Runs gesture handling and animations on a background thread without blocking File Explorer.

## Requirements

- Windows 10 or Windows 11
- A **Windows Precision Touchpad**

---

# 资源管理器触摸板前进后退

使用 **Windows 精确式触摸板** 进行双指横向滑动，在文件资源管理器中实现类似现代浏览器的**前进**与**后退**导航体验。

## 使用方法

将鼠标悬停在（或聚焦于）文件资源管理器窗口上，用双指横向滑动：

- **向右滑** → **后退**
- **向左滑** → **前进**

## 主要特性

- **贴近浏览器手感**：触发距离与方向判定手感与主流桌面浏览器保持一致。
- **横向滚动防误触**：当文件夹存在横向滚动条且滑块未在尽头时，滑动会先正常滚动列表；松手后在边缘再次滑动才会触发前进/后退。
- **自动判断历史记录**：兼容 Windows 11 多标签页；当当前标签页无法前进或后退时，不会弹出无效动画。
- **原生视觉风格**：顺滑的圆形箭头动画，自动跟随系统浅色/深色模式与 Windows 主题色。
- **不阻塞界面**：手势处理与动画均在后台独立线程运行，不影响文件资源管理器响应。

## 系统要求

- Windows 10 或 Windows 11
- **Windows 精确式触摸板**
*/
// ==/WindhawkModReadme==

#ifndef NOMINMAX
#define NOMINMAX
#endif

#include <windows.h>
#include <dwmapi.h>
#include <hidsdi.h>
#include <hidpi.h>
#include <objbase.h>
#include <oleauto.h>
#include <exdisp.h>
#include <shlobj.h>
#include <shlguid.h>
#include <tlogstg.h>

#ifdef min
#undef min
#endif
#ifdef max
#undef max
#endif

#include <algorithm>
#include <atomic>
#include <cmath>
#include <cstdint>
#include <cstring>
#include <cwchar>
#include <string>
#include <thread>
#include <unordered_map>
#include <vector>

// Bridge std::min/std::max into Gdiplus namespace for MinGW-w64 <gdiplus.h> when NOMINMAX is active.
namespace Gdiplus {
using std::max;
using std::min;
}  // namespace Gdiplus
#include <gdiplus.h>

// Defensive Win32 constant definitions for MinGW-w64 compatibility across _WIN32_WINNT levels.
#ifndef WM_INPUT_DEVICE_CHANGE
#define WM_INPUT_DEVICE_CHANGE 0x00FE
#endif
#ifndef RIDEV_DEVNOTIFY
#define RIDEV_DEVNOTIFY 0x00002000
#endif
#ifndef GIDC_REMOVAL
#define GIDC_REMOVAL 2
#endif
#ifndef WM_APPCOMMAND
#define WM_APPCOMMAND 0x0319
#endif
#ifndef APPCOMMAND_BROWSER_BACKWARD
#define APPCOMMAND_BROWSER_BACKWARD 1
#endif
#ifndef APPCOMMAND_BROWSER_FORWARD
#define APPCOMMAND_BROWSER_FORWARD 2
#endif
#ifndef FAPPCOMMAND_MOUSE
#define FAPPCOMMAND_MOUSE 0x8000
#endif
#ifndef DWMWA_EXTENDED_FRAME_BOUNDS
#define DWMWA_EXTENDED_FRAME_BOUNDS 9
#endif
#ifndef SPI_GETMOUSEWHEELROUTING
#define SPI_GETMOUSEWHEELROUTING 0x201C
#endif
#ifndef MOUSEWHEEL_ROUTING_FOCUS
#define MOUSEWHEEL_ROUTING_FOCUS 0
#endif

namespace {

// ============================================================================
// Constants & Settings
// ============================================================================

constexpr USAGE kUsagePageGeneric = 0x01;
constexpr USAGE kUsageGenericX = 0x30;
constexpr USAGE kUsageGenericY = 0x31;

constexpr USAGE kUsagePageDigitizer = 0x0D;
constexpr USAGE kUsageDigitizerTouchPad = 0x05;
constexpr USAGE kUsageDigitizerTipSwitch = 0x42;
constexpr USAGE kUsageDigitizerContactId = 0x51;
constexpr USAGE kUsageDigitizerContactCount = 0x54;
constexpr USAGE kUsageDigitizerScanTime = 0x56;

constexpr double kDetectDeadzone = 0.03;         // 3.0% of touchpad width before locking direction (closer to Chromium 60 DIP start threshold)
constexpr double kDirectionLockRatio = 2.5;      // Matches Edge/Chromium OverscrollController kMinRatio = 2.5
constexpr double kTriggerThreshold = 0.20;       // 20% of touchpad width (~275-300 DIPs, matching Firefox & Edge/Chromium)
constexpr double kMaxProgress = 1.2;             // Elastic overshoot cap
constexpr ULONGLONG kSingleFingerGraceMs = 260;  // Grace period for staggered two-finger lift-off
constexpr double kSingleFingerCancelMove = 0.05; // Cancel if remaining single finger drags > 5%
constexpr ULONGLONG kCancelAnimDurationMs = 180;
constexpr ULONGLONG kConfirmAnimDurationMs = 220;
constexpr UINT_PTR kAnimTimerId = 1;
constexpr UINT kAnimTimerIntervalMs = 16;  // ~60 FPS

constexpr UINT kWmAppShutdown = WM_APP + 101;
constexpr PCWSTR kMsgWndClassName = L"WhExplorerTouchpadBackForwardMsgClass";
constexpr PCWSTR kOverlayWndClassName = L"WhExplorerTouchpadBackForwardOverlayClass";

template <typename T>
class ComPtr {
public:
    ComPtr() = default;
    ~ComPtr() { Reset(); }
    ComPtr(const ComPtr&) = delete;
    ComPtr& operator=(const ComPtr&) = delete;
    ComPtr(ComPtr&& other) noexcept : m_ptr(other.m_ptr) { other.m_ptr = nullptr; }
    ComPtr& operator=(ComPtr&& other) noexcept {
        if (this != &other) {
            Reset();
            m_ptr = other.m_ptr;
            other.m_ptr = nullptr;
        }
        return *this;
    }
    T* Get() const { return m_ptr; }
    T* operator->() const { return m_ptr; }
    explicit operator bool() const { return m_ptr != nullptr; }
    T** Put() {
        Reset();
        return &m_ptr;
    }
    void** PutVoid() {
        Reset();
        return reinterpret_cast<void**>(&m_ptr);
    }
    void Reset() {
        if (m_ptr) {
            m_ptr->Release();
            m_ptr = nullptr;
        }
    }

private:
    T* m_ptr = nullptr;
};

HMODULE GetSelfModuleHandle() {
    HMODULE hMod = nullptr;
    GetModuleHandleExW(
        GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS | GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
        reinterpret_cast<PCWSTR>(&GetSelfModuleHandle), &hMod);
    return hMod;
}

UINT GetWindowDpiSafe(HWND hwnd) {
    using GetDpiForWindowFn = UINT(WINAPI*)(HWND);
    static GetDpiForWindowFn pGetDpiForWindow = []() -> GetDpiForWindowFn {
        HMODULE hUser32 = GetModuleHandleW(L"user32.dll");
        if (!hUser32) return nullptr;
        return reinterpret_cast<GetDpiForWindowFn>(GetProcAddress(hUser32, "GetDpiForWindow"));
    }();
    if (pGetDpiForWindow && hwnd) {
        UINT dpi = pGetDpiForWindow(hwnd);
        if (dpi >= 48) return dpi;
    }
    return 96;
}

bool GetWindowClassNameEquals(HWND hwnd, PCWSTR expected) {
    if (!hwnd) return false;
    wchar_t cls[128] = {};
    int len = GetClassNameW(hwnd, cls, static_cast<int>(std::size(cls)));
    return len > 0 && wcscmp(cls, expected) == 0;
}

// ============================================================================
// HID Precision Touchpad Parsing (with Hybrid Mode Multi-Packet Support)
// ============================================================================

struct ContactSlotCaps {
    USHORT linkCollection = 0;
    bool hasTipSwitch = false;
    bool hasContactId = false;
    bool hasX = false;
    bool hasY = false;
    LONG xMin = 0;
    LONG xMax = 0;
    LONG yMin = 0;
    LONG yMax = 0;
};

struct TouchContact {
    ULONG id = 0;
    double x = 0.0;  // Normalized [0.0, 1.0]
    double y = 0.0;  // Normalized [0.0, 1.0]
};

struct TouchpadDeviceInfo {
    bool valid = false;
    std::vector<BYTE> preparsedData;
    HIDP_CAPS caps{};

    bool hasContactCount = false;
    USHORT contactCountLinkCollection = 0;
    bool hasScanTime = false;
    USHORT scanTimeLinkCollection = 0;

    std::vector<ContactSlotCaps> slots;

    // Hybrid Mode frame assembly state
    ULONG expectedContacts = 0;
    ULONG collectedContacts = 0;
    ULONG frameScanTime = 0;
    ULONGLONG frameStartTick = 0;
    std::vector<TouchContact> pendingActiveContacts;

    PHIDP_PREPARSED_DATA PreparsedPtr() {
        return reinterpret_cast<PHIDP_PREPARSED_DATA>(preparsedData.data());
    }
};

static bool CapsMatchesUsage(const HIDP_VALUE_CAPS& vc, USAGE usage) {
    if (vc.IsRange) {
        return usage >= vc.Range.UsageMin && usage <= vc.Range.UsageMax;
    }
    return vc.NotRange.Usage == usage;
}

static bool CapsMatchesUsage(const HIDP_BUTTON_CAPS& bc, USAGE usage) {
    if (bc.IsRange) {
        return usage >= bc.Range.UsageMin && usage <= bc.Range.UsageMax;
    }
    return bc.NotRange.Usage == usage;
}

bool InitializeTouchpadDevice(HANDLE hDevice, TouchpadDeviceInfo& outInfo) {
    outInfo = TouchpadDeviceInfo{};

    UINT ppdSize = 0;
    if (GetRawInputDeviceInfoW(hDevice, RIDI_PREPARSEDDATA, nullptr, &ppdSize) != 0 || ppdSize == 0) {
        Wh_Log(L"[SwipeNav] Failed to query preparsed data size for hDevice=0x%p", hDevice);
        return false;
    }

    outInfo.preparsedData.resize(ppdSize);
    if (GetRawInputDeviceInfoW(hDevice, RIDI_PREPARSEDDATA, outInfo.preparsedData.data(), &ppdSize) ==
        static_cast<UINT>(-1)) {
        Wh_Log(L"[SwipeNav] Failed to read preparsed data for hDevice=0x%p", hDevice);
        return false;
    }

    PHIDP_PREPARSED_DATA ppd = outInfo.PreparsedPtr();
    if (HidP_GetCaps(ppd, &outInfo.caps) != HIDP_STATUS_SUCCESS) {
        Wh_Log(L"[SwipeNav] HidP_GetCaps failed for hDevice=0x%p", hDevice);
        return false;
    }

    if (outInfo.caps.UsagePage != kUsagePageDigitizer ||
        outInfo.caps.Usage != kUsageDigitizerTouchPad) {
        return false;
    }

    std::unordered_map<USHORT, ContactSlotCaps> slotMap;

    // 1. Parse button caps (Tip Switch 0x42)
    if (outInfo.caps.NumberInputButtonCaps > 0) {
        USHORT btnCapsLen = outInfo.caps.NumberInputButtonCaps;
        std::vector<HIDP_BUTTON_CAPS> btnCaps(btnCapsLen);
        if (HidP_GetButtonCaps(HidP_Input, btnCaps.data(), &btnCapsLen, ppd) == HIDP_STATUS_SUCCESS) {
            for (USHORT i = 0; i < btnCapsLen; ++i) {
                const auto& bc = btnCaps[i];
                if (bc.UsagePage == kUsagePageDigitizer &&
                    CapsMatchesUsage(bc, kUsageDigitizerTipSwitch)) {
                    auto& slot = slotMap[bc.LinkCollection];
                    slot.linkCollection = bc.LinkCollection;
                    slot.hasTipSwitch = true;
                }
            }
        }
    }

    // 2. Parse value caps (Contact Count 0x54, Scan Time 0x56, Contact ID 0x51, X 0x30, Y 0x31)
    if (outInfo.caps.NumberInputValueCaps > 0) {
        USHORT valCapsLen = outInfo.caps.NumberInputValueCaps;
        std::vector<HIDP_VALUE_CAPS> valCaps(valCapsLen);
        if (HidP_GetValueCaps(HidP_Input, valCaps.data(), &valCapsLen, ppd) == HIDP_STATUS_SUCCESS) {
            for (USHORT i = 0; i < valCapsLen; ++i) {
                const auto& vc = valCaps[i];
                if (vc.UsagePage == kUsagePageDigitizer) {
                    if (CapsMatchesUsage(vc, kUsageDigitizerContactCount)) {
                        outInfo.hasContactCount = true;
                        outInfo.contactCountLinkCollection = vc.LinkCollection;
                    }
                    if (CapsMatchesUsage(vc, kUsageDigitizerScanTime)) {
                        outInfo.hasScanTime = true;
                        outInfo.scanTimeLinkCollection = vc.LinkCollection;
                    }
                    if (CapsMatchesUsage(vc, kUsageDigitizerContactId)) {
                        auto& slot = slotMap[vc.LinkCollection];
                        slot.linkCollection = vc.LinkCollection;
                        slot.hasContactId = true;
                    }
                } else if (vc.UsagePage == kUsagePageGeneric) {
                    if (CapsMatchesUsage(vc, kUsageGenericX)) {
                        auto& slot = slotMap[vc.LinkCollection];
                        slot.linkCollection = vc.LinkCollection;
                        slot.hasX = true;
                        slot.xMin = vc.LogicalMin;
                        slot.xMax = vc.LogicalMax;
                    }
                    if (CapsMatchesUsage(vc, kUsageGenericY)) {
                        auto& slot = slotMap[vc.LinkCollection];
                        slot.linkCollection = vc.LinkCollection;
                        slot.hasY = true;
                        slot.yMin = vc.LogicalMin;
                        slot.yMax = vc.LogicalMax;
                    }
                }
            }
        }
    }

    for (const auto& kv : slotMap) {
        const auto& s = kv.second;
        if (s.hasTipSwitch && s.hasX && s.hasY && s.xMax > s.xMin && s.yMax > s.yMin) {
            outInfo.slots.push_back(s);
        }
    }

    std::sort(outInfo.slots.begin(), outInfo.slots.end(),
              [](const ContactSlotCaps& a, const ContactSlotCaps& b) {
                  return a.linkCollection < b.linkCollection;
              });

    outInfo.valid = !outInfo.slots.empty();
    if (outInfo.valid) {
        const auto& s0 = outInfo.slots[0];
        Wh_Log(L"[SwipeNav] Touchpad discovered hDevice=0x%p: slotsPerPacket=%zu, X=[%ld..%ld], Y=[%ld..%ld], hasContactCount=%d, hasScanTime=%d",
               hDevice, outInfo.slots.size(), s0.xMin, s0.xMax, s0.yMin, s0.yMax,
               outInfo.hasContactCount ? 1 : 0, outInfo.hasScanTime ? 1 : 0);
    } else {
        Wh_Log(L"[SwipeNav] Touchpad hDevice=0x%p ignored (no valid contact slots)", hDevice);
    }
    return outInfo.valid;
}

bool ReadNormalizedAxis(PHIDP_PREPARSED_DATA ppd,
                        PCHAR report,
                        ULONG reportLen,
                        USHORT linkCollection,
                        USAGE usage,
                        LONG logicalMin,
                        LONG logicalMax,
                        double& outNorm) {
    if (logicalMax <= logicalMin) return false;
    double value = 0.0;
    if (logicalMin < 0) {
        LONG scaledVal = 0;
        if (HidP_GetScaledUsageValue(HidP_Input, kUsagePageGeneric, linkCollection, usage,
                                     &scaledVal, ppd, report, reportLen) != HIDP_STATUS_SUCCESS) {
            return false;
        }
        value = static_cast<double>(scaledVal);
    } else {
        ULONG rawVal = 0;
        if (HidP_GetUsageValue(HidP_Input, kUsagePageGeneric, linkCollection, usage,
                               &rawVal, ppd, report, reportLen) != HIDP_STATUS_SUCCESS) {
            return false;
        }
        value = static_cast<double>(rawVal);
    }
    double norm = (value - static_cast<double>(logicalMin)) /
                  static_cast<double>(logicalMax - logicalMin);
    outNorm = std::clamp(norm, 0.0, 1.0);
    return true;
}

// ============================================================================
// Explorer Scope, Active Tab History & Horizontal Scrollbar Edge Detection
// ============================================================================

struct EdgeState {
    bool atLeftEdge = true;
    bool atRightEdge = true;
    bool hasScrollbar = false;
    int nMin = 0;
    int nMax = 0;
    UINT nPage = 0;
    int nPos = 0;
    PCWSTR source = L"None";
    HWND scrollHwnd = nullptr;
};

bool IsExcludedShellWindow(HWND hwnd) {
    if (!hwnd) return false;
    wchar_t cls[128] = {};
    if (GetClassNameW(hwnd, cls, static_cast<int>(std::size(cls))) <= 0) return false;
    return wcscmp(cls, L"Progman") == 0 ||
           wcscmp(cls, L"WorkerW") == 0 ||
           wcscmp(cls, L"Shell_TrayWnd") == 0 ||
           wcscmp(cls, L"Shell_SecondaryTrayWnd") == 0;
}

bool IsOwnedByCurrentProcess(HWND hwnd) {
    if (!hwnd) return false;
    DWORD pid = 0;
    GetWindowThreadProcessId(hwnd, &pid);
    return pid == GetCurrentProcessId();
}

HWND FindTargetExplorerWindow() {
    POINT pt{};
    bool hasCursor = GetCursorPos(&pt) != FALSE;

    if (hasCursor) {
        HWND hUnder = WindowFromPoint(pt);
        HWND hRoot = hUnder ? GetAncestor(hUnder, GA_ROOT) : nullptr;
        if (hRoot) {
            if (IsExcludedShellWindow(hRoot)) {
                return nullptr;
            }
            if (GetWindowClassNameEquals(hRoot, L"CabinetWClass") &&
                IsWindowVisible(hRoot) && !IsIconic(hRoot) &&
                IsOwnedByCurrentProcess(hRoot)) {
                return hRoot;
            }
            // Also check root owner (e.g., cursor over a tooltip owned by CabinetWClass)
            HWND hOwner = GetAncestor(hUnder, GA_ROOTOWNER);
            if (hOwner && hOwner != hRoot &&
                GetWindowClassNameEquals(hOwner, L"CabinetWClass") &&
                IsWindowVisible(hOwner) && !IsIconic(hOwner) &&
                IsOwnedByCurrentProcess(hOwner)) {
                return hOwner;
            }
        }
    }

    // Fallback to foreground CabinetWClass when mouse-wheel routing targets focus
    // or cursor is within the foreground Explorer frame.
    HWND hFg = GetForegroundWindow();
    if (hFg) {
        HWND hFgRoot = GetAncestor(hFg, GA_ROOT);
        if (hFgRoot && !IsExcludedShellWindow(hFgRoot) &&
            GetWindowClassNameEquals(hFgRoot, L"CabinetWClass") &&
            IsWindowVisible(hFgRoot) && !IsIconic(hFgRoot) &&
            IsOwnedByCurrentProcess(hFgRoot)) {
            DWORD routing = 1;  // Default: hover routing enabled
            SystemParametersInfoW(SPI_GETMOUSEWHEELROUTING, 0, &routing, 0);
            if (routing == MOUSEWHEEL_ROUTING_FOCUS) {
                return hFgRoot;
            }
            if (hasCursor) {
                RECT fgRect{};
                if (GetWindowRect(hFgRoot, &fgRect) && PtInRect(&fgRect, pt)) {
                    return hFgRoot;
                }
            }
        }
    }

    return nullptr;
}

void EvaluateScrollInfo(const SCROLLINFO& si, PCWSTR source, HWND hCtrl, EdgeState& out) {
    out.hasScrollbar = true;
    out.nMin = si.nMin;
    out.nMax = si.nMax;
    out.nPage = si.nPage;
    out.nPos = si.nPos;
    out.source = source;
    out.scrollHwnd = hCtrl;

    long long totalRange = static_cast<long long>(si.nMax) - static_cast<long long>(si.nMin) + 1LL;
    if (totalRange <= 0 || static_cast<long long>(si.nPage) >= totalRange) {
        out.atLeftEdge = true;
        out.atRightEdge = true;
    } else {
        out.atLeftEdge = (si.nPos <= si.nMin);
        out.atRightEdge = (static_cast<long long>(si.nPos) + static_cast<long long>(si.nPage) >=
                           static_cast<long long>(si.nMax) - 1LL);
    }
}

struct FindVisibleChildCtx {
    PCWSTR targetClass = nullptr;
    HWND found = nullptr;
};

BOOL CALLBACK EnumFindVisibleByClassProc(HWND hwnd, LPARAM lParam) {
    auto* ctx = reinterpret_cast<FindVisibleChildCtx*>(lParam);
    if (!IsWindowVisible(hwnd)) return TRUE;
    if (GetWindowClassNameEquals(hwnd, ctx->targetClass)) {
        ctx->found = hwnd;
        return FALSE;
    }
    return TRUE;
}

HWND FindActiveVisibleTabWindow(HWND explorerHwnd) {
    FindVisibleChildCtx tabCtx{L"ShellTabWindowClass", nullptr};
    EnumChildWindows(explorerHwnd, EnumFindVisibleByClassProc, reinterpret_cast<LPARAM>(&tabCtx));
    return tabCtx.found;
}

HWND FindActiveVisibleDefView(HWND explorerHwnd) {
    // Win11 multi-tab: locate the currently visible ShellTabWindowClass first.
    HWND tabHwnd = FindActiveVisibleTabWindow(explorerHwnd);

    HWND searchRoot = tabHwnd ? tabHwnd : explorerHwnd;
    FindVisibleChildCtx defViewCtx{L"SHELLDLL_DefView", nullptr};
    EnumChildWindows(searchRoot, EnumFindVisibleByClassProc, reinterpret_cast<LPARAM>(&defViewCtx));
    if (defViewCtx.found) {
        return defViewCtx.found;
    }

    if (searchRoot != explorerHwnd) {
        defViewCtx.found = nullptr;
        EnumChildWindows(explorerHwnd, EnumFindVisibleByClassProc,
                         reinterpret_cast<LPARAM>(&defViewCtx));
        return defViewCtx.found;
    }
    return nullptr;
}

bool QueryNavigationAvailability(HWND explorerHwnd, bool& outCanGoBack, bool& outCanGoForward) {
    outCanGoBack = true;
    outCanGoForward = true;
    if (!explorerHwnd || !IsWindow(explorerHwnd)) {
        return false;
    }

    ComPtr<IShellWindows> shellWindows;
    HRESULT hr = CoCreateInstance(CLSID_ShellWindows, nullptr, CLSCTX_ALL,
                                  IID_PPV_ARGS(shellWindows.Put()));
    if (FAILED(hr) || !shellWindows) {
        Wh_Log(L"[SwipeNav] CoCreateInstance(CLSID_ShellWindows) failed: 0x%08lX", hr);
        return false;
    }

    long count = 0;
    if (FAILED(shellWindows->get_Count(&count)) || count <= 0) {
        return false;
    }

    HWND activeTabHwnd = FindActiveVisibleTabWindow(explorerHwnd);

    for (long i = 0; i < count; ++i) {
        VARIANT vIdx;
        VariantInit(&vIdx);
        V_VT(&vIdx) = VT_I4;
        V_I4(&vIdx) = i;

        ComPtr<IDispatch> disp;
        if (FAILED(shellWindows->Item(vIdx, disp.Put())) || !disp) {
            continue;
        }

        ComPtr<IWebBrowser2> webBrowser;
        if (FAILED(disp->QueryInterface(IID_PPV_ARGS(webBrowser.Put()))) || !webBrowser) {
            continue;
        }

        SHANDLE_PTR shwnd = 0;
        if (FAILED(webBrowser->get_HWND(&shwnd)) ||
            reinterpret_cast<HWND>(shwnd) != explorerHwnd) {
            continue;
        }

        ComPtr<IServiceProvider> sp;
        if (FAILED(disp->QueryInterface(IID_PPV_ARGS(sp.Put()))) || !sp) {
            continue;
        }

        ComPtr<IShellBrowser> shellBrowser;
        if (FAILED(sp->QueryService(SID_STopLevelBrowser, IID_IShellBrowser,
                                    shellBrowser.PutVoid())) ||
            !shellBrowser) {
            continue;
        }

        HWND tabHwnd = nullptr;
        if (FAILED(shellBrowser->GetWindow(&tabHwnd))) {
            continue;
        }

        if (activeTabHwnd != nullptr && tabHwnd != activeTabHwnd) {
            continue;
        }

        ComPtr<IServiceProvider> spBrowser;
        if (FAILED(shellBrowser->QueryInterface(IID_PPV_ARGS(spBrowser.Put()))) || !spBrowser) {
            continue;
        }

        ComPtr<ITravelLogStg> travelLog;
        if (FAILED(spBrowser->QueryService(__uuidof(ITravelLogStg), __uuidof(ITravelLogStg),
                                           travelLog.PutVoid())) ||
            !travelLog) {
            continue;
        }

        DWORD backCount = 0;
        DWORD fwdCount = 0;
        HRESULT hrBack = travelLog->GetCount(TLEF_RELATIVE_BACK, &backCount);
        HRESULT hrFwd = travelLog->GetCount(TLEF_RELATIVE_FORE, &fwdCount);
        if (SUCCEEDED(hrBack) && SUCCEEDED(hrFwd)) {
            outCanGoBack = (backCount > 0);
            outCanGoForward = (fwdCount > 0);
            Wh_Log(L"[SwipeNav] History[hwnd=0x%p tab=0x%p]: back=%lu fwd=%lu", explorerHwnd,
                   tabHwnd, backCount, fwdCount);
            return true;
        }
    }

    Wh_Log(L"[SwipeNav] History query unmatched for hwnd=0x%p activeTab=0x%p", explorerHwnd,
           activeTabHwnd);
    return false;
}

struct FindHorzScrollBarCtx {
    HWND bestScrollBar = nullptr;
    int bestWidth = 0;
};

BOOL CALLBACK EnumFindHorzScrollBarProc(HWND hwnd, LPARAM lParam) {
    auto* ctx = reinterpret_cast<FindHorzScrollBarCtx*>(lParam);
    if (!IsWindowVisible(hwnd)) return TRUE;
    if (!GetWindowClassNameEquals(hwnd, L"ScrollBar")) return TRUE;

    LONG_PTR style = GetWindowLongPtrW(hwnd, GWL_STYLE);
    if ((style & SBS_VERT) != 0 || (style & SBS_SIZEBOX) != 0 || (style & SBS_SIZEGRIP) != 0) {
        return TRUE;
    }

    RECT rc{};
    if (!GetWindowRect(hwnd, &rc)) return TRUE;
    int width = rc.right - rc.left;
    int height = rc.bottom - rc.top;
    if (width > height && width > ctx->bestWidth) {
        ctx->bestWidth = width;
        ctx->bestScrollBar = hwnd;
    }
    return TRUE;
}

EdgeState CheckHorizontalEdge(HWND explorerHwnd) {
    EdgeState result{};
    if (!explorerHwnd || !IsWindow(explorerHwnd)) {
        return result;
    }

    // Priority 1: Check hovered control (e.g. SysTreeView32 / classic SysListView32 / Edit) with WS_HSCROLL.
    POINT pt{};
    if (GetCursorPos(&pt)) {
        HWND hHover = WindowFromPoint(pt);
        if (hHover && GetAncestor(hHover, GA_ROOT) == explorerHwnd) {
            // Walk up at most 3 levels in case cursor is over a child header/item inside the scrollable control.
            HWND hCur = hHover;
            for (int depth = 0; depth < 3 && hCur && hCur != explorerHwnd; ++depth) {
                if (GetWindowClassNameEquals(hCur, L"SHELLDLL_DefView") ||
                    GetWindowClassNameEquals(hCur, L"ShellTabWindowClass")) {
                    break;
                }

                if (IsWindowVisible(hCur)) {
                    if (GetWindowClassNameEquals(hCur, L"ScrollBar")) {
                        LONG_PTR style = GetWindowLongPtrW(hCur, GWL_STYLE);
                        RECT rc{};
                        if ((style & SBS_VERT) == 0 && GetWindowRect(hCur, &rc) &&
                            (rc.right - rc.left) > (rc.bottom - rc.top)) {
                            SCROLLINFO si{};
                            si.cbSize = sizeof(si);
                            si.fMask = SIF_RANGE | SIF_PAGE | SIF_POS;
                            if (GetScrollInfo(hCur, SB_CTL, &si)) {
                                EvaluateScrollInfo(si, L"HoveredScrollBar", hCur, result);
                                return result;
                            }
                        }
                    } else {
                        LONG_PTR style = GetWindowLongPtrW(hCur, GWL_STYLE);
                        if ((style & WS_HSCROLL) != 0) {
                            SCROLLINFO si{};
                            si.cbSize = sizeof(si);
                            si.fMask = SIF_RANGE | SIF_PAGE | SIF_POS;
                            if (GetScrollInfo(hCur, SB_HORZ, &si)) {
                                EvaluateScrollInfo(si, L"HoveredWS_HSCROLL", hCur, result);
                                return result;
                            }
                        }
                        // If hovering over Navigation Pane SysTreeView32 with NO WS_HSCROLL,
                        // swiping over the tree pane cannot scroll horizontally.
                        if (GetWindowClassNameEquals(hCur, L"SysTreeView32")) {
                            result.source = L"SysTreeView32(NoHScroll)";
                            result.atLeftEdge = true;
                            result.atRightEdge = true;
                            return result;
                        }
                    }
                }
                hCur = GetParent(hCur);
            }
        }
    }

    // Priority 2: Visible horizontal ScrollBar inside the active visible SHELLDLL_DefView (DirectUIHWND).
    HWND hDefView = FindActiveVisibleDefView(explorerHwnd);
    if (!hDefView) {
        result.source = L"NoVisibleDefView";
        result.atLeftEdge = true;
        result.atRightEdge = true;
        return result;
    }

    // Check classic SysListView32 child with WS_HSCROLL if present.
    FindVisibleChildCtx lvCtx{L"SysListView32", nullptr};
    EnumChildWindows(hDefView, EnumFindVisibleByClassProc, reinterpret_cast<LPARAM>(&lvCtx));
    if (lvCtx.found && (GetWindowLongPtrW(lvCtx.found, GWL_STYLE) & WS_HSCROLL) != 0) {
        SCROLLINFO si{};
        si.cbSize = sizeof(si);
        si.fMask = SIF_RANGE | SIF_PAGE | SIF_POS;
        if (GetScrollInfo(lvCtx.found, SB_HORZ, &si)) {
            EvaluateScrollInfo(si, L"DefViewSysListView32", lvCtx.found, result);
            return result;
        }
    }

    FindHorzScrollBarCtx sbCtx{};
    EnumChildWindows(hDefView, EnumFindHorzScrollBarProc, reinterpret_cast<LPARAM>(&sbCtx));
    if (sbCtx.bestScrollBar) {
        SCROLLINFO si{};
        si.cbSize = sizeof(si);
        si.fMask = SIF_RANGE | SIF_PAGE | SIF_POS;
        if (GetScrollInfo(sbCtx.bestScrollBar, SB_CTL, &si)) {
            EvaluateScrollInfo(si, L"DefViewScrollBar", sbCtx.bestScrollBar, result);
            return result;
        }
    }

    result.source = L"NoVisibleHScrollBar";
    result.atLeftEdge = true;
    result.atRightEdge = true;
    return result;
}

// ============================================================================
// Theme & Accent Color Helpers
// ============================================================================

struct OverlayTheme {
    bool isLight = true;
    Gdiplus::Color accentColor{255, 0, 120, 212};       // Fallback #0078D4
    Gdiplus::Color armedArrowColor{255, 255, 255, 255};
};

OverlayTheme QueryOverlayTheme() {
    OverlayTheme theme{};

    // Read AppsUseLightTheme from Personalize registry key.
    DWORD lightVal = 1;
    DWORD dataSize = sizeof(lightVal);
    if (RegGetValueW(HKEY_CURRENT_USER,
                     L"Software\\Microsoft\\Windows\\CurrentVersion\\Themes\\Personalize",
                     L"AppsUseLightTheme", RRF_RT_REG_DWORD, nullptr, &lightVal,
                     &dataSize) == ERROR_SUCCESS) {
        theme.isLight = (lightVal != 0);
    }

    // Official WinUI 3 AccentFillColorDefaultBrush mapping (Common_themeresources_any.xaml):
    // - Light Mode: SystemAccentColorDark1  -> AccentPalette entry [4] (bytes 16, 17, 18)
    // - Dark Mode:  SystemAccentColorLight2 -> AccentPalette entry [1] (bytes 4, 5, 6)
    bool gotAccent = false;
    BYTE palette[32]{};
    DWORD palSize = sizeof(palette);
    if (RegGetValueW(HKEY_CURRENT_USER,
                     L"Software\\Microsoft\\Windows\\CurrentVersion\\Explorer\\Accent",
                     L"AccentPalette", RRF_RT_REG_BINARY, nullptr, palette,
                     &palSize) == ERROR_SUCCESS &&
        palSize >= 20) {
        const size_t idx = theme.isLight ? 16 : 4;  // Dark1 (Light theme) / Light2 (Dark theme)
        theme.accentColor = Gdiplus::Color(255, palette[idx], palette[idx + 1], palette[idx + 2]);
        gotAccent = true;
    }

    // Fallbacks if AccentPalette is unavailable
    if (!gotAccent) {
        DWORD abgr = 0;
        DWORD abgrSize = sizeof(abgr);
        if (RegGetValueW(HKEY_CURRENT_USER, L"Software\\Microsoft\\Windows\\DWM", L"AccentColor",
                         RRF_RT_REG_DWORD, nullptr, &abgr, &abgrSize) == ERROR_SUCCESS) {
            BYTE r = static_cast<BYTE>(abgr & 0xFF);
            BYTE g = static_cast<BYTE>((abgr >> 8) & 0xFF);
            BYTE b = static_cast<BYTE>((abgr >> 16) & 0xFF);
            theme.accentColor = Gdiplus::Color(255, r, g, b);
            gotAccent = true;
        }
    }

    if (!gotAccent) {
        DWORD abgr = 0;
        DWORD abgrSize = sizeof(abgr);
        if (RegGetValueW(HKEY_CURRENT_USER,
                         L"Software\\Microsoft\\Windows\\CurrentVersion\\Explorer\\Accent",
                         L"AccentColorMenu", RRF_RT_REG_DWORD, nullptr, &abgr,
                         &abgrSize) == ERROR_SUCCESS) {
            BYTE r = static_cast<BYTE>(abgr & 0xFF);
            BYTE g = static_cast<BYTE>((abgr >> 8) & 0xFF);
            BYTE b = static_cast<BYTE>((abgr >> 16) & 0xFF);
            theme.accentColor = Gdiplus::Color(255, r, g, b);
            gotAccent = true;
        }
    }

    if (!gotAccent) {
        theme.accentColor = theme.isLight ? Gdiplus::Color(255, 0, 95, 184)    // WinUI 3 default Light (#005FB8)
                                          : Gdiplus::Color(255, 96, 205, 255); // WinUI 3 default Dark (#60CDFF)
    }

    // Official WinUI 3 TextOnAccentFillColorPrimary: #FFFFFF (Light) / #000000 (Dark),
    // verified by perceived luminance for contrast on custom palettes.
    double luma = 0.299 * theme.accentColor.GetR() + 0.587 * theme.accentColor.GetG() +
                  0.114 * theme.accentColor.GetB();
    theme.armedArrowColor = (luma >= 150.0) ? Gdiplus::Color(255, 0, 0, 0)
                                            : Gdiplus::Color(255, 255, 255, 255);
    return theme;
}

Gdiplus::Color LerpColor(const Gdiplus::Color& a, const Gdiplus::Color& b, float t) {
    t = std::clamp(t, 0.0f, 1.0f);
    auto lerpByte = [t](BYTE c1, BYTE c2) -> BYTE {
        return static_cast<BYTE>(std::round(c1 + (c2 - c1) * t));
    };
    return Gdiplus::Color(lerpByte(a.GetA(), b.GetA()),
                          lerpByte(a.GetR(), b.GetR()),
                          lerpByte(a.GetG(), b.GetG()),
                          lerpByte(a.GetB(), b.GetB()));
}

// ============================================================================
// State Machine & Animated Layered Overlay Engine (Worker Thread Only)
// ============================================================================

enum class GestureState {
    Idle,
    Detecting,
    Tracking,
    AnimatingOut,
    Abandoned
};

enum class NavDirection {
    Back,
    Forward
};

enum class AnimOutMode {
    None,
    Cancel,
    Confirm
};

PCWSTR StateName(GestureState st) {
    switch (st) {
        case GestureState::Idle: return L"Idle";
        case GestureState::Detecting: return L"Detecting";
        case GestureState::Tracking: return L"Tracking";
        case GestureState::AnimatingOut: return L"AnimatingOut";
        case GestureState::Abandoned: return L"Abandoned";
    }
    return L"Unknown";
}

class SwipeNavEngine {
public:
    bool Init() {
        HINSTANCE hInst = GetSelfModuleHandle();

        // Register message-only window class for Raw Input.
        WNDCLASSEXW msgWc{};
        msgWc.cbSize = sizeof(msgWc);
        msgWc.lpfnWndProc = &SwipeNavEngine::MsgWndProc;
        msgWc.hInstance = hInst;
        msgWc.lpszClassName = kMsgWndClassName;
        if (!RegisterClassExW(&msgWc) && GetLastError() != ERROR_CLASS_ALREADY_EXISTS) {
            Wh_Log(L"[SwipeNav] RegisterClassExW(msg) failed: %lu", GetLastError());
            return false;
        }

        // Register layered overlay window class.
        WNDCLASSEXW ovWc{};
        ovWc.cbSize = sizeof(ovWc);
        ovWc.lpfnWndProc = &SwipeNavEngine::OverlayWndProc;
        ovWc.hInstance = hInst;
        ovWc.lpszClassName = kOverlayWndClassName;
        if (!RegisterClassExW(&ovWc) && GetLastError() != ERROR_CLASS_ALREADY_EXISTS) {
            Wh_Log(L"[SwipeNav] RegisterClassExW(overlay) failed: %lu", GetLastError());
            return false;
        }

        m_msgHwnd = CreateWindowExW(0, kMsgWndClassName, L"", 0, 0, 0, 0, 0,
                                    HWND_MESSAGE, nullptr, hInst, this);
        if (!m_msgHwnd) {
            Wh_Log(L"[SwipeNav] CreateWindowExW(msg) failed: %lu", GetLastError());
            return false;
        }

        m_overlayHwnd = CreateWindowExW(
            WS_EX_LAYERED | WS_EX_TRANSPARENT | WS_EX_NOACTIVATE | WS_EX_TOOLWINDOW | WS_EX_TOPMOST,
            kOverlayWndClassName, L"", WS_POPUP, 0, 0, 1, 1,
            nullptr, nullptr, hInst, this);
        if (!m_overlayHwnd) {
            Wh_Log(L"[SwipeNav] CreateWindowExW(overlay) failed: %lu", GetLastError());
            DestroyWindow(m_msgHwnd);
            m_msgHwnd = nullptr;
            return false;
        }

        // Register Precision Touchpad Raw Input (UsagePage=0x0D, Usage=0x05).
        RAWINPUTDEVICE rid{};
        rid.usUsagePage = kUsagePageDigitizer;
        rid.usUsage = kUsageDigitizerTouchPad;
        rid.dwFlags = RIDEV_INPUTSINK | RIDEV_DEVNOTIFY;
        rid.hwndTarget = m_msgHwnd;
        if (!RegisterRawInputDevices(&rid, 1, sizeof(rid))) {
            Wh_Log(L"[SwipeNav] RegisterRawInputDevices failed: %lu", GetLastError());
            DestroyWindow(m_overlayHwnd);
            DestroyWindow(m_msgHwnd);
            m_overlayHwnd = nullptr;
            m_msgHwnd = nullptr;
            return false;
        }
        m_rawInputRegistered = true;

        m_rawInputBuf.reserve(256);
        m_frameContacts.reserve(8);
        Wh_Log(L"[SwipeNav] Engine initialized (msgHwnd=0x%p, overlayHwnd=0x%p)",
               m_msgHwnd, m_overlayHwnd);
        return true;
    }

    void Shutdown() {
        HideOverlay();
        ReleaseBackbuffer();

        if (m_rawInputRegistered) {
            RAWINPUTDEVICE rid{};
            rid.usUsagePage = kUsagePageDigitizer;
            rid.usUsage = kUsageDigitizerTouchPad;
            rid.dwFlags = RIDEV_REMOVE;
            rid.hwndTarget = nullptr;  // Required by Win32 when using RIDEV_REMOVE
            RegisterRawInputDevices(&rid, 1, sizeof(rid));
            m_rawInputRegistered = false;
        }

        if (m_overlayHwnd) {
            DestroyWindow(m_overlayHwnd);
            m_overlayHwnd = nullptr;
        }
        if (m_msgHwnd) {
            DestroyWindow(m_msgHwnd);
            m_msgHwnd = nullptr;
        }

        HINSTANCE hInst = GetSelfModuleHandle();
        UnregisterClassW(kOverlayWndClassName, hInst);
        UnregisterClassW(kMsgWndClassName, hInst);
        m_devices.clear();
        Wh_Log(L"[SwipeNav] Engine shutdown complete");
    }

    HWND GetMessageHwnd() const { return m_msgHwnd; }

private:
    static LRESULT CALLBACK MsgWndProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam) {
        SwipeNavEngine* self = nullptr;
        if (msg == WM_NCCREATE) {
            auto* cs = reinterpret_cast<CREATESTRUCTW*>(lParam);
            self = static_cast<SwipeNavEngine*>(cs->lpCreateParams);
            SetWindowLongPtrW(hwnd, GWLP_USERDATA, reinterpret_cast<LONG_PTR>(self));
        } else {
            self = reinterpret_cast<SwipeNavEngine*>(GetWindowLongPtrW(hwnd, GWLP_USERDATA));
        }

        if (self) {
            switch (msg) {
                case WM_INPUT:
                    self->HandleRawInput(reinterpret_cast<HRAWINPUT>(lParam));
                    return 0;
                case WM_INPUT_DEVICE_CHANGE:
                    if (wParam == GIDC_REMOVAL) {
                        HANDLE hDev = reinterpret_cast<HANDLE>(lParam);
                        if (self->m_devices.erase(hDev) > 0) {
                            Wh_Log(L"[SwipeNav] Touchpad device removed: hDevice=0x%p", hDev);
                        }
                    }
                    return 0;
                case kWmAppShutdown:
                    self->Shutdown();
                    PostQuitMessage(0);
                    return 0;
            }
        }
        return DefWindowProcW(hwnd, msg, wParam, lParam);
    }

    static LRESULT CALLBACK OverlayWndProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam) {
        SwipeNavEngine* self = nullptr;
        if (msg == WM_NCCREATE) {
            auto* cs = reinterpret_cast<CREATESTRUCTW*>(lParam);
            self = static_cast<SwipeNavEngine*>(cs->lpCreateParams);
            SetWindowLongPtrW(hwnd, GWLP_USERDATA, reinterpret_cast<LONG_PTR>(self));
        } else {
            self = reinterpret_cast<SwipeNavEngine*>(GetWindowLongPtrW(hwnd, GWLP_USERDATA));
        }

        if (self && msg == WM_TIMER && wParam == kAnimTimerId) {
            self->OnAnimationTick();
            return 0;
        }
        return DefWindowProcW(hwnd, msg, wParam, lParam);
    }

    // ------------------------------------------------------------------------
    // Raw Input HID Decoding
    // ------------------------------------------------------------------------

    void HandleRawInput(HRAWINPUT hRawInput) {
        UINT size = 0;
        if (GetRawInputData(hRawInput, RID_INPUT, nullptr, &size, sizeof(RAWINPUTHEADER)) != 0 ||
            size == 0) {
            return;
        }
        if (m_rawInputBuf.size() < size) {
            m_rawInputBuf.resize(size);
        }
        if (GetRawInputData(hRawInput, RID_INPUT, m_rawInputBuf.data(), &size,
                            sizeof(RAWINPUTHEADER)) != size) {
            return;
        }

        const auto* raw = reinterpret_cast<const RAWINPUT*>(m_rawInputBuf.data());
        if (raw->header.dwType != RIM_TYPEHID || raw->data.hid.dwCount == 0 ||
            raw->data.hid.dwSizeHid == 0) {
            return;
        }

        HANDLE hDev = raw->header.hDevice;
        auto it = m_devices.find(hDev);
        if (it == m_devices.end()) {
            TouchpadDeviceInfo info{};
            InitializeTouchpadDevice(hDev, info);
            it = m_devices.emplace(hDev, std::move(info)).first;
        }
        TouchpadDeviceInfo& dev = it->second;
        if (!dev.valid) return;

        PHIDP_PREPARSED_DATA ppd = dev.PreparsedPtr();
        const DWORD reportCount = raw->data.hid.dwCount;
        const ULONG reportLen = raw->data.hid.dwSizeHid;
        const BYTE* basePtr = raw->data.hid.bRawData;

        for (DWORD r = 0; r < reportCount; ++r) {
            PCHAR report = reinterpret_cast<PCHAR>(const_cast<BYTE*>(basePtr + r * reportLen));
            ProcessHidReport(dev, ppd, report, reportLen);
        }
    }

    void ProcessHidReport(TouchpadDeviceInfo& dev,
                          PHIDP_PREPARSED_DATA ppd,
                          PCHAR report,
                          ULONG reportLen) {
        const ULONGLONG now = GetTickCount64();

        ULONG contactCount = 0;
        bool gotContactCount = false;
        if (dev.hasContactCount) {
            gotContactCount =
                (HidP_GetUsageValue(HidP_Input, kUsagePageDigitizer,
                                    dev.contactCountLinkCollection, kUsageDigitizerContactCount,
                                    &contactCount, ppd, report, reportLen) == HIDP_STATUS_SUCCESS);
        }

        ULONG scanTime = 0;
        bool gotScanTime = false;
        if (dev.hasScanTime) {
            gotScanTime =
                (HidP_GetUsageValue(HidP_Input, kUsagePageDigitizer,
                                    dev.scanTimeLinkCollection, kUsageDigitizerScanTime,
                                    &scanTime, ppd, report, reportLen) == HIDP_STATUS_SUCCESS);
        }

        // Hybrid Mode packet framing:
        // - Packet with contactCount > 0 starts a new scan frame expecting `contactCount` contacts.
        // - Subsequent packet(s) with contactCount == 0 (same scanTime, within 40ms) continue the frame.
        // - Packet with contactCount == 0 when no frame is pending means 0 contacts on pad.
        if (gotContactCount) {
            if (contactCount > 0) {
                dev.expectedContacts = contactCount;
                dev.collectedContacts = 0;
                dev.frameScanTime = scanTime;
                dev.frameStartTick = now;
                dev.pendingActiveContacts.clear();
            } else {
                bool isContinuation =
                    (dev.expectedContacts > 0 && dev.collectedContacts < dev.expectedContacts &&
                     (now - dev.frameStartTick) <= 40 &&
                     (!gotScanTime || scanTime == dev.frameScanTime));
                if (!isContinuation) {
                    dev.expectedContacts = 0;
                    dev.collectedContacts = 0;
                    dev.pendingActiveContacts.clear();
                    m_frameContacts.clear();
                    OnTouchFrame(m_frameContacts);
                    return;
                }
            }
        } else {
            dev.expectedContacts = static_cast<ULONG>(dev.slots.size());
            dev.collectedContacts = 0;
            dev.pendingActiveContacts.clear();
        }

        ULONG remaining = (dev.expectedContacts > dev.collectedContacts)
                              ? (dev.expectedContacts - dev.collectedContacts)
                              : 0;
        ULONG slotsToRead = std::min<ULONG>(static_cast<ULONG>(dev.slots.size()), remaining);

        for (ULONG i = 0; i < slotsToRead; ++i) {
            const auto& slot = dev.slots[i];

            USAGE usages[16]{};
            ULONG usageLen = static_cast<ULONG>(std::size(usages));
            bool tipDown = false;
            if (HidP_GetUsages(HidP_Input, kUsagePageDigitizer, slot.linkCollection,
                               usages, &usageLen, ppd, report, reportLen) == HIDP_STATUS_SUCCESS) {
                for (ULONG u = 0; u < usageLen; ++u) {
                    if (usages[u] == kUsageDigitizerTipSwitch) {
                        tipDown = true;
                        break;
                    }
                }
            }

            if (tipDown) {
                double normX = 0.0;
                double normY = 0.0;
                if (ReadNormalizedAxis(ppd, report, reportLen, slot.linkCollection,
                                       kUsageGenericX, slot.xMin, slot.xMax, normX) &&
                    ReadNormalizedAxis(ppd, report, reportLen, slot.linkCollection,
                                       kUsageGenericY, slot.yMin, slot.yMax, normY)) {
                    ULONG cid = i;
                    if (slot.hasContactId) {
                        HidP_GetUsageValue(HidP_Input, kUsagePageDigitizer, slot.linkCollection,
                                           kUsageDigitizerContactId, &cid, ppd, report, reportLen);
                    }

                    // Deduplicate contact ID within the same assembled frame.
                    bool duplicate = false;
                    if (slot.hasContactId) {
                        for (auto& existing : dev.pendingActiveContacts) {
                            if (existing.id == cid) {
                                existing.x = normX;
                                existing.y = normY;
                                duplicate = true;
                                break;
                            }
                        }
                    }
                    if (!duplicate) {
                        dev.pendingActiveContacts.push_back(TouchContact{cid, normX, normY});
                    }
                }
            }
            ++dev.collectedContacts;
        }

        if (dev.collectedContacts >= dev.expectedContacts) {
            m_frameContacts = dev.pendingActiveContacts;
            dev.expectedContacts = 0;
            dev.collectedContacts = 0;
            dev.pendingActiveContacts.clear();
            OnTouchFrame(m_frameContacts);
        }
    }

    // ------------------------------------------------------------------------
    // Core Gesture State Machine
    // ------------------------------------------------------------------------

    void SetState(GestureState next, PCWSTR reason = nullptr) {
        if (m_state != next) {
            if (reason) {
                Wh_Log(L"[SwipeNav] State: %s -> %s (%s)", StateName(m_state), StateName(next),
                       reason);
            } else {
                Wh_Log(L"[SwipeNav] State: %s -> %s", StateName(m_state), StateName(next));
            }
            m_state = next;
        }
    }

    void LogEdgeState(const EdgeState& edge, PCWSTR tag) {
        Wh_Log(L"[SwipeNav] Edge[%s]: src=%s hwnd=0x%p range=[%d..%d] page=%u pos=%d -> left=%d right=%d",
               tag, edge.source, edge.scrollHwnd, edge.nMin, edge.nMax, edge.nPage, edge.nPos,
               edge.atLeftEdge ? 1 : 0, edge.atRightEdge ? 1 : 0);
    }

    void OnTouchFrame(const std::vector<TouchContact>& active) {
        const int count = static_cast<int>(active.size());
        const ULONGLONG now = GetTickCount64();

        if (count != m_lastLoggedContactCount) {
            Wh_Log(L"[SwipeNav] ActiveContacts=%d (state=%s)", count, StateName(m_state));
            m_lastLoggedContactCount = count;
        }

        // All fingers lifted
        if (count == 0) {
            m_singleFingerActive = false;
            switch (m_state) {
                case GestureState::Tracking:
                    SettleOnRelease();
                    break;
                case GestureState::Detecting:
                case GestureState::Abandoned:
                    SetState(GestureState::Idle, L"fingers lifted");
                    break;
                case GestureState::Idle:
                case GestureState::AnimatingOut:
                    break;
            }
            return;
        }

        // 3 or more fingers: immediately abandon until all fingers lift
        if (count >= 3) {
            m_singleFingerActive = false;
            if (m_state == GestureState::Tracking) {
                BeginCancelAnimation();
                m_pendingAbandonAfterCancel = true;
            } else if (m_state != GestureState::Abandoned) {
                if (m_state == GestureState::AnimatingOut) {
                    HideOverlay();
                }
                SetState(GestureState::Abandoned, L"3+ fingers detected");
            }
            return;
        }

        // Exactly 1 finger
        if (count == 1) {
            if (m_state == GestureState::Tracking) {
                // Freeze progress during staggered 2->1->0 finger lift-off so centroid doesn't jump.
                if (!m_singleFingerActive) {
                    m_singleFingerActive = true;
                    m_singleFingerStartTick = now;
                    m_singleFingerStartX = active[0].x;
                    m_singleFingerStartY = active[0].y;
                } else {
                    double moved = std::hypot(active[0].x - m_singleFingerStartX,
                                              active[0].y - m_singleFingerStartY);
                    if ((now - m_singleFingerStartTick) > kSingleFingerGraceMs ||
                        moved > kSingleFingerCancelMove) {
                        Wh_Log(L"[SwipeNav] Sustained single-finger input during Tracking -> cancelling");
                        m_singleFingerActive = false;
                        BeginCancelAnimation();
                        m_pendingAbandonAfterCancel = true;
                    }
                }
            }
            return;
        }

        // Exactly 2 fingers
        m_singleFingerActive = false;
        const double cx = 0.5 * (active[0].x + active[1].x);
        const double cy = 0.5 * (active[0].y + active[1].y);

        if (m_state == GestureState::Idle || m_state == GestureState::AnimatingOut) {
            if (m_state == GestureState::AnimatingOut) {
                HideOverlay();
                m_pendingAbandonAfterCancel = false;
            }
            HWND target = FindTargetExplorerWindow();
            if (!target) {
                SetState(GestureState::Abandoned, L"target not CabinetWClass");
                return;
            }
            m_targetExplorer = target;
            m_detectStartX = cx;
            m_detectStartY = cy;
            m_progress = 0.0;
            m_displayProgress = 0.0;
            m_armedBlend = 0.0f;
            SetState(GestureState::Detecting, L"2 fingers down in Explorer");
            return;
        }

        if (m_state == GestureState::Abandoned) {
            return;
        }

        // Validate target window is still alive and visible
        if (!IsWindow(m_targetExplorer) || IsIconic(m_targetExplorer) ||
            !IsWindowVisible(m_targetExplorer)) {
            HideOverlay();
            SetState(GestureState::Abandoned, L"target window invalid");
            return;
        }

        if (m_state == GestureState::Detecting) {
            HandleDetecting(cx, cy);
        } else if (m_state == GestureState::Tracking) {
            HandleTracking(cx);
        }
    }

    void HandleDetecting(double cx, double cy) {
        const double dx = cx - m_detectStartX;
        const double dy = cy - m_detectStartY;
        if (std::hypot(dx, dy) < kDetectDeadzone) {
            return;
        }

        const double absDx = std::abs(dx);
        const double absDy = std::abs(dy);
        if (absDx <= absDy * kDirectionLockRatio) {
            Wh_Log(L"[SwipeNav] Direction rejected: dx=%.4f dy=%.4f ratio=%.1f", dx, dy,
                   kDirectionLockRatio);
            SetState(GestureState::Abandoned, L"vertical/diagonal scroll");
            return;
        }

        const bool swipingRight = (dx > 0.0);
        m_swipeSign = swipingRight ? 1.0 : -1.0;
        // Swipe right -> Back (atLeftEdge), swipe left -> Forward (atRightEdge).
        m_navDir = swipingRight ? NavDirection::Back : NavDirection::Forward;

        bool canGoBack = true;
        bool canGoForward = true;
        QueryNavigationAvailability(m_targetExplorer, canGoBack, canGoForward);
        if ((m_navDir == NavDirection::Back && !canGoBack) ||
            (m_navDir == NavDirection::Forward && !canGoForward)) {
            Wh_Log(L"[SwipeNav] Gesture suppressed: no %s history available",
                   m_navDir == NavDirection::Back ? L"Back" : L"Forward");
            SetState(GestureState::Abandoned, L"no navigation history");
            return;
        }

        EdgeState edge = CheckHorizontalEdge(m_targetExplorer);
        LogEdgeState(edge, L"Detecting");

        // Match Firefox & Edge behavior: only trigger if the list is already at the target edge when swiping starts.
        const bool atTargetEdge = (m_navDir == NavDirection::Back) ? edge.atLeftEdge : edge.atRightEdge;
        if (atTargetEdge) {
            EnterTracking(cx, L"already at target edge");
        } else {
            SetState(GestureState::Abandoned, L"not at edge on gesture start");
        }
    }

    void EnterTracking(double anchorX, PCWSTR reason) {
        m_anchorX = anchorX;
        m_progress = 0.0;
        m_displayProgress = 0.0;
        m_armedBlend = 0.0f;
        m_theme = QueryOverlayTheme();
        SetState(GestureState::Tracking, reason);
    }

    void HandleTracking(double cx) {
        const double signedDelta = (cx - m_anchorX) * m_swipeSign;
        const double rawProgress = signedDelta / kTriggerThreshold;

        if (rawProgress <= 0.0) {
            m_progress = 0.0;
            m_displayProgress = 0.0;
            m_armedBlend = 0.0f;
            HideOverlay();

            // Check if the view scrolled away from the edge when pushing back.
            EdgeState edge = CheckHorizontalEdge(m_targetExplorer);
            const bool atTargetEdge =
                (m_navDir == NavDirection::Back) ? edge.atLeftEdge : edge.atRightEdge;
            if (!atTargetEdge) {
                LogEdgeState(edge, L"TrackingLeftEdge");
                SetState(GestureState::Abandoned, L"left scroll edge");
            } else {
                // Keep anchor tight against reverse overshoot so re-pushing feels immediate.
                m_anchorX = cx;
            }
            return;
        }

        m_progress = std::clamp(rawProgress, 0.0, kMaxProgress);
        if (!m_overlayVisible) {
            m_displayProgress = m_progress;
            ShowOverlayAndStartTimer(true);
        }
    }

    void SettleOnRelease() {
        if (m_progress >= 1.0) {
            const WORD cmd = (m_navDir == NavDirection::Back) ? APPCOMMAND_BROWSER_BACKWARD
                                                              : APPCOMMAND_BROWSER_FORWARD;
            const LPARAM lParam = MAKELPARAM(0, cmd | FAPPCOMMAND_MOUSE);
            PostMessageW(m_targetExplorer, WM_APPCOMMAND,
                         reinterpret_cast<WPARAM>(m_targetExplorer), lParam);
            Wh_Log(L"[SwipeNav] TRIGGERED %s (progress=%.3f, hwnd=0x%p)",
                   m_navDir == NavDirection::Back ? L"BACK" : L"FORWARD", m_progress,
                   m_targetExplorer);

            m_animOutMode = AnimOutMode::Confirm;
            m_animStartProgress = m_displayProgress > 0.0 ? m_displayProgress : m_progress;
            m_animStartAlpha = std::clamp(static_cast<float>(m_animStartProgress / 0.45), 0.0f, 1.0f);
            m_displayProgress = m_animStartProgress;
            m_armedBlend = 1.0f;
            m_animStartTick = GetTickCount64();
            m_pendingAbandonAfterCancel = false;
            SetState(GestureState::AnimatingOut, L"confirm fade-out");
            if (!m_overlayVisible) {
                ShowOverlayAndStartTimer(false);
            } else {
                RenderOverlayFrame(m_animStartAlpha, 1.0f, false);
            }
        } else {
            Wh_Log(L"[SwipeNav] Released below threshold (progress=%.3f < 1.0)", m_progress);
            m_pendingAbandonAfterCancel = false;
            BeginCancelAnimation();
        }
    }

    void BeginCancelAnimation() {
        if (m_overlayVisible && m_displayProgress > 0.01) {
            m_animOutMode = AnimOutMode::Cancel;
            m_animStartProgress = m_displayProgress;
            m_animStartArmedBlend = m_armedBlend;
            m_animStartAlpha = std::clamp(static_cast<float>(m_displayProgress / 0.45), 0.0f, 1.0f);
            m_animStartTick = GetTickCount64();
            SetState(GestureState::AnimatingOut, L"cancel retract");
            EnsureTimerRunning();
        } else {
            HideOverlay();
            SetState(m_pendingAbandonAfterCancel ? GestureState::Abandoned : GestureState::Idle,
                     L"cancel immediate");
            m_pendingAbandonAfterCancel = false;
        }
    }

    // ------------------------------------------------------------------------
    // Overlay Animation & GDI+ Premultiplied ARGB Rendering
    // ------------------------------------------------------------------------

    void EnsureTimerRunning() {
        if (!m_timerActive && m_overlayHwnd) {
            SetTimer(m_overlayHwnd, kAnimTimerId, kAnimTimerIntervalMs, nullptr);
            m_timerActive = true;
        }
    }

    void ShowOverlayAndStartTimer(bool useProgressAlpha = true) {
        if (!m_overlayHwnd) return;
        // Render fresh frame BEFORE showing the window so the first visible frame is never stale.
        RenderOverlayFrame(1.0f, 1.0f, useProgressAlpha);
        m_overlayVisible = true;
        EnsureTimerRunning();
        ShowWindow(m_overlayHwnd, SW_SHOWNOACTIVATE);
    }

    void HideOverlay() {
        if (m_timerActive && m_overlayHwnd) {
            KillTimer(m_overlayHwnd, kAnimTimerId);
            m_timerActive = false;
        }
        if (m_overlayVisible && m_overlayHwnd) {
            ShowWindow(m_overlayHwnd, SW_HIDE);
            m_overlayVisible = false;
        }
    }

    void OnAnimationTick() {
        if (m_state == GestureState::Tracking) {
            // Smooth visual tracking + armed color/scale transition
            m_displayProgress += (m_progress - m_displayProgress) * 0.45;
            const float targetArmed = (m_progress >= 1.0) ? 1.0f : 0.0f;
            m_armedBlend += (targetArmed - m_armedBlend) * 0.30f;
            RenderOverlayFrame();
            return;
        }

        if (m_state == GestureState::AnimatingOut) {
            const ULONGLONG elapsed = GetTickCount64() - m_animStartTick;
            const ULONGLONG duration =
                (m_animOutMode == AnimOutMode::Confirm) ? kConfirmAnimDurationMs
                                                        : kCancelAnimDurationMs;
            const double t = std::clamp(static_cast<double>(elapsed) / static_cast<double>(duration),
                                        0.0, 1.0);
            const double easeOut = 1.0 - std::pow(1.0 - t, 3.0);

            if (m_animOutMode == AnimOutMode::Cancel) {
                m_displayProgress = m_animStartProgress * (1.0 - easeOut);
                m_armedBlend = m_animStartArmedBlend * static_cast<float>(1.0 - easeOut);
                const float alpha = m_animStartAlpha * static_cast<float>(1.0 - easeOut);
                RenderOverlayFrame(alpha, 1.0f, false);
            } else {
                // Confirm pulse: gentle scale-up + fade-out
                m_displayProgress = m_animStartProgress;
                m_armedBlend = 1.0f;
                const float alpha = m_animStartAlpha * static_cast<float>(1.0 - easeOut);
                const float extraScale = 1.0f + static_cast<float>(0.15 * easeOut);
                RenderOverlayFrame(alpha, extraScale, false);
            }

            if (t >= 1.0) {
                HideOverlay();
                m_animOutMode = AnimOutMode::None;
                GestureState next =
                    m_pendingAbandonAfterCancel ? GestureState::Abandoned : GestureState::Idle;
                m_pendingAbandonAfterCancel = false;
                SetState(next, L"animation finished");
            }
            return;
        }

        // Safety stop if timer fired in unexpected state
        HideOverlay();
    }

    bool EnsureBackbuffer(int size) {
        if (m_dibSize == size && m_memDc && m_dibBitmap && m_dibBits) {
            return true;
        }
        ReleaseBackbuffer();

        HDC screenDc = GetDC(nullptr);
        if (!screenDc) return false;
        m_memDc = CreateCompatibleDC(screenDc);
        ReleaseDC(nullptr, screenDc);
        if (!m_memDc) return false;

        BITMAPINFO bmi{};
        bmi.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
        bmi.bmiHeader.biWidth = size;
        bmi.bmiHeader.biHeight = -size;  // Top-down 32-bit DIB
        bmi.bmiHeader.biPlanes = 1;
        bmi.bmiHeader.biBitCount = 32;
        bmi.bmiHeader.biCompression = BI_RGB;

        m_dibBitmap = CreateDIBSection(m_memDc, &bmi, DIB_RGB_COLORS, &m_dibBits, nullptr, 0);
        if (!m_dibBitmap || !m_dibBits) {
            ReleaseBackbuffer();
            return false;
        }
        m_oldBitmap = SelectObject(m_memDc, m_dibBitmap);
        m_dibSize = size;
        return true;
    }

    void ReleaseBackbuffer() {
        if (m_memDc && m_oldBitmap) {
            SelectObject(m_memDc, m_oldBitmap);
            m_oldBitmap = nullptr;
        }
        if (m_dibBitmap) {
            DeleteObject(m_dibBitmap);
            m_dibBitmap = nullptr;
        }
        if (m_memDc) {
            DeleteDC(m_memDc);
            m_memDc = nullptr;
        }
        m_dibBits = nullptr;
        m_dibSize = 0;
    }

    void RenderOverlayFrame(float animAlphaMultiplier = 1.0f,
                            float confirmScale = 1.0f,
                            bool useProgressAlpha = true) {
        if (!m_overlayHwnd || !IsWindow(m_targetExplorer)) {
            return;
        }

        RECT winRect{};
        if (FAILED(DwmGetWindowAttribute(m_targetExplorer, DWMWA_EXTENDED_FRAME_BOUNDS,
                                         &winRect, sizeof(winRect)))) {
            if (!GetWindowRect(m_targetExplorer, &winRect)) {
                return;
            }
        }

        const UINT dpi = GetWindowDpiSafe(m_targetExplorer);
        const float dpiScale = static_cast<float>(dpi) / 96.0f;

        const int bmpSize = (static_cast<int>(std::ceil(112.0f * dpiScale)) + 1) & ~1;
        if (!EnsureBackbuffer(bmpSize)) {
            return;
        }

        std::memset(m_dibBits, 0, static_cast<size_t>(bmpSize) * static_cast<size_t>(bmpSize) * 4);

        // Compute damped travel progress for smooth elastic feel beyond 1.0
        const double p = std::max(0.0, m_displayProgress);
        const double visualTravel = (p <= 1.0) ? p : (1.0 + 0.18 * ((p - 1.0) / 0.2));

        // Circle diameter scales slightly when armed (progress >= 1.0)
        const float baseDiameter = 44.0f * dpiScale;
        const float scale = (1.0f + 0.09f * m_armedBlend) * confirmScale;
        const float diameter = baseDiameter * scale;
        const float radius = diameter * 0.5f;
        const float cx = bmpSize * 0.5f;
        const float cy = bmpSize * 0.5f;

        // 1-3. Unified analytical SDF pass using official WinUI 3 & Fluent 2 tokens:
        //      - Surface: SolidBackgroundFillColorQuarternary (#FFFFFF Light / #2C2C2C Dark)
        //        -> AccentFillColorDefaultBrush (SystemAccentColorDark1 / Light2)
        //      - Border:  CircleElevationBorderBrush (stops 0.50 -> 0.70) for unarmed circle
        //        -> uniform ControlStrokeColorOnAccentDefault (#14FFFFFF) for armed circle
        //        (AccentControlElevationBorderBrush uses MappingMode="Absolute" EndPoint="0,3" for
        //        flat rectangular buttons and must NOT be stretched over a circular lower hemisphere.)
        //      - Shadow:  Fluent 2 shadow8 exact Gaussian convolution (erfc):
        //        Light: 0 0 2px rgba(0,0,0,0.12), 0 4px 8px rgba(0,0,0,0.14)
        //        Dark:  0 0 2px rgba(0,0,0,0.24), 0 4px 8px rgba(0,0,0,0.28)
        {
            const Gdiplus::Color unarmedFill = m_theme.isLight
                                                   ? Gdiplus::Color(255, 255, 255, 255)  // #FFFFFF
                                                   : Gdiplus::Color(255, 44, 44, 44);    // #2C2C2C
            const Gdiplus::Color fillColor = LerpColor(unarmedFill, m_theme.accentColor, m_armedBlend);

            const Gdiplus::Color unarmedTop = m_theme.isLight
                                                  ? Gdiplus::Color(15, 0, 0, 0)       // #0F000000 ControlStrokeColorDefault
                                                  : Gdiplus::Color(18, 255, 255, 255); // #12FFFFFF ControlStrokeColorDefault
            const Gdiplus::Color unarmedBottom = m_theme.isLight
                                                     ? Gdiplus::Color(41, 0, 0, 0)       // #29000000 ControlStrokeColorSecondary
                                                     : Gdiplus::Color(24, 255, 255, 255); // #18FFFFFF ControlStrokeColorSecondary

            const Gdiplus::Color armedStroke(20, 255, 255, 255);  // #14FFFFFF ControlStrokeColorOnAccentDefault

            const float fR = static_cast<float>(fillColor.GetR()) / 255.0f;
            const float fG = static_cast<float>(fillColor.GetG()) / 255.0f;
            const float fB = static_cast<float>(fillColor.GetB()) / 255.0f;

            const float strokePx = std::max(1.0f, std::floor(dpiScale + 0.25f));
            const float innerBorderR = radius - strokePx;
            const float topY = cy - radius;

            // Fluent 2 shadow8 parameters (sigma = blur / 2)
            constexpr float kSqrt2 = 1.41421356f;
            const float sigmaAmb = 1.0f * dpiScale;   // 2px blur
            const float alphaAmb = m_theme.isLight ? 0.12f : 0.24f;
            const float invSqrt2SigAmb = 1.0f / (kSqrt2 * sigmaAmb);
            const float maxDAmb = 3.5f * sigmaAmb;

            const float keyY = cy + 4.0f * dpiScale;  // 4px vertical offset
            const float sigmaKey = 4.0f * dpiScale;   // 8px blur
            const float alphaKey = m_theme.isLight ? 0.14f : 0.28f;
            const float invSqrt2SigKey = 1.0f / (kSqrt2 * sigmaKey);
            const float maxDKey = 3.5f * sigmaKey;

            uint32_t* pixels = static_cast<uint32_t*>(m_dibBits);
            for (int py = 0; py < bmpSize; ++py) {
                const float y = static_cast<float>(py) + 0.5f;
                const float dy = y - cy;
                const float dyK = y - keyY;

                const float yNorm = std::clamp((y - topY) / diameter, 0.0f, 1.0f);
                const float gradT = std::clamp((yNorm - 0.50f) / 0.20f, 0.0f, 1.0f);
                const Gdiplus::Color unarmedStroke = LerpColor(unarmedTop, unarmedBottom, gradT);
                const Gdiplus::Color borderColor = LerpColor(unarmedStroke, armedStroke, m_armedBlend);

                const float bA = static_cast<float>(borderColor.GetA()) / 255.0f;
                const float bR = static_cast<float>(borderColor.GetR()) / 255.0f;
                const float bG = static_cast<float>(borderColor.GetG()) / 255.0f;
                const float bB = static_cast<float>(borderColor.GetB()) / 255.0f;

                uint32_t* row = pixels + static_cast<size_t>(py) * static_cast<size_t>(bmpSize);

                for (int px = 0; px < bmpSize; ++px) {
                    const float x = static_cast<float>(px) + 0.5f;
                    const float dx = x - cx;
                    const float dist = std::hypot(dx, dy);
                    const float outerCov = std::clamp(radius + 0.5f - dist, 0.0f, 1.0f);

                    float shadowA = 0.0f;
                    if (outerCov < 1.0f) {
                        const float dAmb = dist - radius;
                        const float aAmb =
                            (dAmb <= maxDAmb) ? (0.5f * alphaAmb * std::erfc(dAmb * invSqrt2SigAmb)) : 0.0f;
                        const float dKey = std::hypot(dx, dyK) - radius;
                        const float aKey =
                            (dKey <= maxDKey) ? (0.5f * alphaKey * std::erfc(dKey * invSqrt2SigKey)) : 0.0f;
                        shadowA = 1.0f - (1.0f - aAmb) * (1.0f - aKey);
                    }

                    if (outerCov > 0.0f) {
                        const float borderCov = std::clamp(dist - innerBorderR + 0.5f, 0.0f, 1.0f);
                        const float ba = bA * borderCov;
                        const float sR = bR * ba + fR * (1.0f - ba);
                        const float sG = bG * ba + fG * (1.0f - ba);
                        const float sB = bB * ba + fB * (1.0f - ba);

                        const float outA = outerCov + shadowA * (1.0f - outerCov);
                        const BYTE aByte =
                            static_cast<BYTE>(std::round(std::clamp(outA, 0.0f, 1.0f) * 255.0f));
                        const BYTE rByte = std::min<BYTE>(
                            aByte, static_cast<BYTE>(std::round(std::clamp(sR * outerCov, 0.0f, 1.0f) * 255.0f)));
                        const BYTE gByte = std::min<BYTE>(
                            aByte, static_cast<BYTE>(std::round(std::clamp(sG * outerCov, 0.0f, 1.0f) * 255.0f)));
                        const BYTE bByte = std::min<BYTE>(
                            aByte, static_cast<BYTE>(std::round(std::clamp(sB * outerCov, 0.0f, 1.0f) * 255.0f)));
                        row[px] = (static_cast<uint32_t>(aByte) << 24) |
                                  (static_cast<uint32_t>(rByte) << 16) |
                                  (static_cast<uint32_t>(gByte) << 8) |
                                  static_cast<uint32_t>(bByte);
                    } else if (shadowA > 0.0f) {
                        const BYTE aByte =
                            static_cast<BYTE>(std::round(std::clamp(shadowA, 0.0f, 1.0f) * 255.0f));
                        row[px] = static_cast<uint32_t>(aByte) << 24;
                    }
                }
            }
        }

        {
            Gdiplus::Bitmap bmp(bmpSize, bmpSize, bmpSize * 4, PixelFormat32bppPARGB,
                                static_cast<BYTE*>(m_dibBits));
            Gdiplus::Graphics g(&bmp);
            g.SetSmoothingMode(Gdiplus::SmoothingModeAntiAlias);
            g.SetPixelOffsetMode(Gdiplus::PixelOffsetModeHighQuality);

            // 4. Centered vector arrow (TextFillColorPrimary -> TextOnAccentFillColorPrimary)
            const Gdiplus::Color unarmedArrow = m_theme.isLight
                                                    ? Gdiplus::Color(228, 0, 0, 0)       // #E4000000
                                                    : Gdiplus::Color(255, 255, 255, 255); // #FFFFFFFF
            const Gdiplus::Color arrowColor =
                LerpColor(unarmedArrow, m_theme.armedArrowColor, m_armedBlend);

            Gdiplus::Pen arrowPen(arrowColor, 2.35f * dpiScale * scale);
            arrowPen.SetStartCap(Gdiplus::LineCapRound);
            arrowPen.SetEndCap(Gdiplus::LineCapRound);
            arrowPen.SetLineJoin(Gdiplus::LineJoinRound);

            const float dir = (m_navDir == NavDirection::Back) ? -1.0f : 1.0f;
            const float halfShaft = 6.8f * dpiScale * scale;
            const float headLen = 5.4f * dpiScale * scale;

            // Horizontal shaft
            g.DrawLine(&arrowPen, cx - halfShaft * dir, cy, cx + halfShaft * dir, cy);

            // Chevron arrow head
            Gdiplus::GraphicsPath headPath;
            Gdiplus::PointF pts[3] = {
                {cx + (halfShaft - headLen) * dir, cy - headLen},
                {cx + halfShaft * dir, cy},
                {cx + (halfShaft - headLen) * dir, cy + headLen},
            };
            headPath.AddLines(pts, 3);
            g.DrawPath(&arrowPen, &headPath);
        }

        // Compute overlay screen coordinates anchored to Explorer's left or right vertical center.
        const float startOffset = -8.0f * dpiScale;
        const float fullOffset = 38.0f * dpiScale;
        const float slideOffset =
            startOffset + static_cast<float>(visualTravel) * (fullOffset - startOffset);

        const int centerY = (winRect.top + winRect.bottom) / 2;
        const int centerX = (m_navDir == NavDirection::Back)
                                ? (winRect.left + static_cast<int>(std::round(slideOffset)))
                                : (winRect.right - static_cast<int>(std::round(slideOffset)));

        POINT ptDst{centerX - bmpSize / 2, centerY - bmpSize / 2};
        SIZE szWnd{bmpSize, bmpSize};
        POINT ptSrc{0, 0};

        // Smooth fade-in from 0 -> 1 over the first 45% of progress during tracking.
        // Exit animations pass useProgressAlpha=false to avoid double-fading.
        const float baseAlpha =
            useProgressAlpha ? std::clamp(static_cast<float>(p / 0.45), 0.0f, 1.0f) : 1.0f;
        const float finalAlpha = std::clamp(baseAlpha * animAlphaMultiplier, 0.0f, 1.0f);

        BLENDFUNCTION blend{};
        blend.BlendOp = AC_SRC_OVER;
        blend.BlendFlags = 0;
        blend.SourceConstantAlpha = static_cast<BYTE>(std::round(finalAlpha * 255.0f));
        blend.AlphaFormat = AC_SRC_ALPHA;

        UpdateLayeredWindow(m_overlayHwnd, nullptr, &ptDst, &szWnd, m_memDc, &ptSrc, 0, &blend,
                            ULW_ALPHA);
    }

    HWND m_msgHwnd = nullptr;
    HWND m_overlayHwnd = nullptr;
    bool m_rawInputRegistered = false;

    std::unordered_map<HANDLE, TouchpadDeviceInfo> m_devices;
    std::vector<BYTE> m_rawInputBuf;
    std::vector<TouchContact> m_frameContacts;

    // Gesture state
    GestureState m_state = GestureState::Idle;
    HWND m_targetExplorer = nullptr;
    NavDirection m_navDir = NavDirection::Back;
    double m_swipeSign = 1.0;

    double m_detectStartX = 0.0;
    double m_detectStartY = 0.0;

    double m_anchorX = 0.0;

    double m_progress = 0.0;
    double m_displayProgress = 0.0;
    float m_armedBlend = 0.0f;

    bool m_singleFingerActive = false;
    ULONGLONG m_singleFingerStartTick = 0;
    double m_singleFingerStartX = 0.0;
    double m_singleFingerStartY = 0.0;

    AnimOutMode m_animOutMode = AnimOutMode::None;
    double m_animStartProgress = 0.0;
    float m_animStartArmedBlend = 0.0f;
    float m_animStartAlpha = 1.0f;
    ULONGLONG m_animStartTick = 0;
    bool m_pendingAbandonAfterCancel = false;

    // Logging deduplication
    int m_lastLoggedContactCount = -1;

    // Overlay rendering state
    OverlayTheme m_theme{};
    bool m_overlayVisible = false;
    bool m_timerActive = false;
    HDC m_memDc = nullptr;
    HBITMAP m_dibBitmap = nullptr;
    HGDIOBJ m_oldBitmap = nullptr;
    void* m_dibBits = nullptr;
    int m_dibSize = 0;
};

// ============================================================================
// Worker Thread Lifecycle
// ============================================================================

std::thread g_workerThread;
HANDLE g_initReadyEvent = nullptr;
std::atomic<bool> g_workerInitOk{false};
std::atomic<HWND> g_workerMsgHwnd{nullptr};
std::atomic<DWORD> g_workerThreadId{0};

void WorkerThreadMain() {
    g_workerThreadId.store(GetCurrentThreadId(), std::memory_order_release);

    HRESULT hrCo = CoInitializeEx(nullptr, COINIT_APARTMENTTHREADED);

    ULONG_PTR gdiplusToken = 0;
    Gdiplus::GdiplusStartupInput gdiplusInput{};
    bool gdiplusOk =
        (Gdiplus::GdiplusStartup(&gdiplusToken, &gdiplusInput, nullptr) == Gdiplus::Ok);

    SwipeNavEngine engine;
    bool initOk = gdiplusOk && engine.Init();
    if (initOk) {
        g_workerMsgHwnd.store(engine.GetMessageHwnd(), std::memory_order_release);
    }
    g_workerInitOk.store(initOk, std::memory_order_release);

    if (g_initReadyEvent) {
        SetEvent(g_initReadyEvent);
    }

    if (initOk) {
        MSG msg{};
        while (GetMessageW(&msg, nullptr, 0, 0) > 0) {
            TranslateMessage(&msg);
            DispatchMessageW(&msg);
        }
        // Ensure cleanup even if loop exited via external WM_QUIT.
        engine.Shutdown();
    }

    g_workerMsgHwnd.store(nullptr, std::memory_order_release);
    if (gdiplusOk) {
        Gdiplus::GdiplusShutdown(gdiplusToken);
    }
    if (SUCCEEDED(hrCo)) {
        CoUninitialize();
    }
}

}  // namespace

// ============================================================================
// Windhawk Mod Entry Points
// ============================================================================

BOOL Wh_ModInit() {
    Wh_Log(L"[SwipeNav] Wh_ModInit (pid=%lu, threshold=%.0f%%, lockRatio=%.1f, startAtEdgeOnly=true)",
           GetCurrentProcessId(), kTriggerThreshold * 100.0, kDirectionLockRatio);

    g_workerInitOk.store(false, std::memory_order_relaxed);
    g_workerMsgHwnd.store(nullptr, std::memory_order_relaxed);
    g_workerThreadId.store(0, std::memory_order_relaxed);

    g_initReadyEvent = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    if (!g_initReadyEvent) {
        Wh_Log(L"[SwipeNav] CreateEventW failed: %lu", GetLastError());
        return FALSE;
    }

    try {
        g_workerThread = std::thread(&WorkerThreadMain);
    } catch (...) {
        CloseHandle(g_initReadyEvent);
        g_initReadyEvent = nullptr;
        Wh_Log(L"[SwipeNav] Failed to spawn worker thread");
        return FALSE;
    }

    WaitForSingleObject(g_initReadyEvent, 5000);
    CloseHandle(g_initReadyEvent);
    g_initReadyEvent = nullptr;

    if (!g_workerInitOk.load(std::memory_order_acquire)) {
        if (g_workerThread.joinable()) {
            g_workerThread.join();
        }
        Wh_Log(L"[SwipeNav] Worker initialization failed");
        return FALSE;
    }

    return TRUE;
}

void Wh_ModUninit() {
    Wh_Log(L"[SwipeNav] Wh_ModUninit starting");

    HWND msgHwnd = g_workerMsgHwnd.load(std::memory_order_acquire);
    if (msgHwnd && IsWindow(msgHwnd)) {
        PostMessageW(msgHwnd, kWmAppShutdown, 0, 0);
    } else {
        DWORD tid = g_workerThreadId.load(std::memory_order_acquire);
        if (tid != 0) {
            PostThreadMessageW(tid, WM_QUIT, 0, 0);
        }
    }

    if (g_workerThread.joinable()) {
        g_workerThread.join();
    }

    Wh_Log(L"[SwipeNav] Wh_ModUninit complete");
}

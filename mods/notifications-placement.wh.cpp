// ==WindhawkMod==
// @id              notifications-placement
// @name            Customize Windows notifications placement
// @description     Move notifications to another monitor or another corner of the screen
// @version         1.3
// @author          m417z
// @github          https://github.com/m417z
// @twitter         https://twitter.com/m417z
// @homepage        https://m417z.com/
// @include         explorer.exe
// @include         ShellExperienceHost.exe
// @architecture    x86-64
// @compilerOptions -lole32 -loleaut32 -lruntimeobject -lshcore
// ==/WindhawkMod==

// Source code is published under The GNU General Public License v3.0.
//
// For bug reports and feature requests, please open an issue here:
// https://github.com/ramensoftware/windhawk-mods/issues
//
// For pull requests, development takes place here:
// https://github.com/m417z/my-windhawk-mods

// ==WindhawkModReadme==
/*
# Customize Windows notifications placement

Move notifications to another monitor or another corner of the screen.

Only Windows 10 64-bit and Windows 11 are supported.

![Screenshot](https://i.imgur.com/4PxMvLg.png)

## Selecting a monitor

You can select a monitor by its number or by its interface name in the mod
settings.

### By monitor number

Set the **Monitor** setting to the desired monitor number (1, 2, 3, etc.). Note
that this number may differ from the monitor number shown in Windows Display
Settings.

Set the **Monitor** setting to 0 to use the monitor where the mouse cursor is
currently located.

Set the **Monitor** setting to -1 to use the primary monitor (the one with the
main taskbar).

### By interface name

If monitor numbers change frequently (e.g., after locking your PC or
restarting), you can use the monitor's interface name instead. To find the
interface name:

1. Go to the mod's **Advanced** tab.
2. Set **Debug logging** to **Mod logs**.
3. Click on **Show log output**.
4. In the mod settings, enter any text (e.g., `TEST`) in the **Monitor interface
   name** field.
5. Trigger a notification to appear.
6. In the log output, look for lines containing `Found display device`. You will
   see one line per monitor, for example:
   ```
   Found display device \\.\DISPLAY1, interface name: \\?\DISPLAY#DELA1D2#5&abc123#0#{e6f07b5f-ee97-4a90-b076-33f57bf4eaa7}
   Found display device \\.\DISPLAY2, interface name: \\?\DISPLAY#GSM5B09#4&def456#0#{e6f07b5f-ee97-4a90-b076-33f57bf4eaa7}
   ```
   Use the interface name that follows the "interface name:" text. You may need
   to experiment to determine which interface name corresponds to which physical
   monitor.
7. Copy the relevant interface name (or a unique substring of it) into the
   **Monitor interface name** setting.
8. Set **Debug logging** back to **None** when done.

The **Monitor interface name** setting takes priority over the **Monitor**
number when both are configured.
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- monitor: 1
  $name: Monitor
  $description: >-
    The monitor number that notifications will appear on, set to zero to use the
    monitor where the mouse cursor is located, or to -1 to use the primary
    monitor.
- monitorInterfaceName: ""
  $name: Monitor interface name
  $description: >-
    If not empty, the given monitor interface name (can also be an interface
    name substring) will be used instead of the monitor number. Can be useful if
    the monitor numbers change often. To see all available interface names, set
    any interface name, enable mod logs, trigger a notification and look for
    "Found display device" messages.
- horizontalPlacement: right
  $name: Horizontal placement on the screen
  $options:
  - right: Right
  - left: Left
  - center: Center
- horizontalDistanceFromScreenEdge: 0
  $name: Distance from the right/left side of the screen
- verticalPlacement: bottom
  $name: Vertical placement on the screen
  $options:
  - bottom: Bottom
  - top: Top
  - center: Center
- verticalDistanceFromScreenEdge: 0
  $name: Distance from the bottom/top side of the screen
- animationDirection: automatic
  $name: Notification appearance animation direction
  $options:
  - automatic: Automatic
  - fromLeft: From left
  - fromRight: From right
  - fromTop: From top
  - fromBottom: From bottom
*/
// ==/WindhawkModSettings==

#include <windhawk_utils.h>

#undef GetCurrentTime

#include <winrt/Windows.Foundation.Collections.h>
#include <winrt/Windows.UI.Input.h>
#include <winrt/Windows.UI.Xaml.Input.h>
#include <winrt/Windows.UI.Xaml.Media.Animation.h>
#include <winrt/Windows.UI.Xaml.Media.h>
#include <winrt/Windows.UI.Xaml.h>
#include <winrt/base.h>

#include <atomic>
#include <cmath>
#include <functional>
#include <optional>
#include <string>
#include <unordered_set>
#include <vector>

using namespace winrt::Windows::UI::Xaml;

std::atomic<bool> g_unloading;

enum class HorizontalPlacement {
    right,
    left,
    center,
};

enum class VerticalPlacement {
    bottom,
    top,
    center,
};

enum class AnimationDirection {
    automatic,
    fromLeft,
    fromRight,
    fromTop,
    fromBottom,
};

struct {
    int monitor;
    WindhawkUtils::StringSetting monitorInterfaceName;
    HorizontalPlacement horizontalPlacement;
    int horizontalDistanceFromScreenEdge;
    VerticalPlacement verticalPlacement;
    int verticalDistanceFromScreenEdge;
    AnimationDirection animationDirection;
} g_settings;

enum class Target {
    Explorer,
    ShellExperienceHost,
};

Target g_target;

thread_local bool g_inCToastCenterExperienceManager_PositionView;

// Only accessed on the thread of the notification window.
std::optional<VerticalAlignment> g_originalToastCenterViewAlignment;

WINUSERAPI UINT WINAPI GetDpiForWindow(HWND hwnd);
typedef enum MONITOR_DPI_TYPE {
    MDT_EFFECTIVE_DPI = 0,
    MDT_ANGULAR_DPI = 1,
    MDT_RAW_DPI = 2,
    MDT_DEFAULT = MDT_EFFECTIVE_DPI
} MONITOR_DPI_TYPE;
STDAPI GetDpiForMonitor(HMONITOR hmonitor,
                        MONITOR_DPI_TYPE dpiType,
                        UINT* dpiX,
                        UINT* dpiY);

HMONITOR GetMonitorById(int monitorId) {
    HMONITOR monitorResult = nullptr;
    int currentMonitorId = 0;

    auto monitorEnumProc = [&](HMONITOR hMonitor) -> BOOL {
        if (currentMonitorId == monitorId) {
            monitorResult = hMonitor;
            return FALSE;
        }
        currentMonitorId++;
        return TRUE;
    };

    EnumDisplayMonitors(
        nullptr, nullptr,
        [](HMONITOR hMonitor, HDC hdc, LPRECT lprcMonitor,
           LPARAM dwData) -> BOOL {
            auto& proc = *reinterpret_cast<decltype(monitorEnumProc)*>(dwData);
            return proc(hMonitor);
        },
        reinterpret_cast<LPARAM>(&monitorEnumProc));

    return monitorResult;
}

HMONITOR GetMonitorByInterfaceNameSubstr(PCWSTR interfaceNameSubstr) {
    HMONITOR monitorResult = nullptr;

    auto monitorEnumProc = [&](HMONITOR hMonitor) -> BOOL {
        MONITORINFOEX monitorInfo = {};
        monitorInfo.cbSize = sizeof(monitorInfo);

        if (GetMonitorInfo(hMonitor, &monitorInfo)) {
            DISPLAY_DEVICE displayDevice = {
                .cb = sizeof(displayDevice),
            };

            if (EnumDisplayDevices(monitorInfo.szDevice, 0, &displayDevice,
                                   EDD_GET_DEVICE_INTERFACE_NAME)) {
                Wh_Log(L"Found display device %s, interface name: %s",
                       monitorInfo.szDevice, displayDevice.DeviceID);

                if (wcsstr(displayDevice.DeviceID, interfaceNameSubstr)) {
                    Wh_Log(L"Matched display device");
                    monitorResult = hMonitor;
                    return FALSE;
                }
            }
        }
        return TRUE;
    };

    EnumDisplayMonitors(
        nullptr, nullptr,
        [](HMONITOR hMonitor, HDC hdc, LPRECT lprcMonitor,
           LPARAM dwData) -> BOOL {
            auto& proc = *reinterpret_cast<decltype(monitorEnumProc)*>(dwData);
            return proc(hMonitor);
        },
        reinterpret_cast<LPARAM>(&monitorEnumProc));

    return monitorResult;
}

bool GetMonitorWorkArea(HMONITOR monitor, RECT* rc) {
    MONITORINFO monitorInfo{
        .cbSize = sizeof(MONITORINFO),
    };
    return GetMonitorInfo(monitor, &monitorInfo) &&
           CopyRect(rc, &monitorInfo.rcWork);
}

std::wstring GetProcessFileName(DWORD dwProcessId) {
    HANDLE hProcess =
        OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION, FALSE, dwProcessId);
    if (!hProcess) {
        return std::wstring{};
    }

    WCHAR processPath[MAX_PATH];

    DWORD dwSize = ARRAYSIZE(processPath);
    if (!QueryFullProcessImageName(hProcess, 0, processPath, &dwSize)) {
        CloseHandle(hProcess);
        return std::wstring{};
    }

    CloseHandle(hProcess);

    PCWSTR processFileName = wcsrchr(processPath, L'\\');
    if (!processFileName) {
        return std::wstring{};
    }

    processFileName++;
    return processFileName;
}

FrameworkElement EnumChildElements(
    FrameworkElement element,
    std::function<bool(FrameworkElement)> enumCallback) {
    int childrenCount = Media::VisualTreeHelper::GetChildrenCount(element);

    for (int i = 0; i < childrenCount; i++) {
        auto child = Media::VisualTreeHelper::GetChild(element, i)
                         .try_as<FrameworkElement>();
        if (!child) {
            Wh_Log(L"Failed to get child %d of %d", i + 1, childrenCount);
            continue;
        }

        if (enumCallback(child)) {
            return child;
        }
    }

    return nullptr;
}

FrameworkElement FindChildByName(FrameworkElement element, PCWSTR name) {
    return EnumChildElements(element, [name](FrameworkElement child) {
        return child.Name() == name;
    });
}

FrameworkElement FindChildByClassName(FrameworkElement element,
                                      PCWSTR className) {
    return EnumChildElements(element, [className](FrameworkElement child) {
        return winrt::get_class_name(child) == className;
    });
}

bool IsTargetCoreWindow(HWND hWnd) {
    WCHAR szClassName[32];
    if (!hWnd || GetClassName(hWnd, szClassName, ARRAYSIZE(szClassName)) == 0 ||
        _wcsicmp(szClassName, L"Windows.UI.Core.CoreWindow") != 0) {
        return false;
    }

    DWORD processId = 0;
    if (!GetWindowThreadProcessId(hWnd, &processId) ||
        _wcsicmp(GetProcessFileName(processId).c_str(),
                 L"ShellExperienceHost.exe") != 0) {
        return false;
    }

    // The window title is locale-dependent, and unfortunately I didn't find a
    // simpler way to identify the target window.
    // String source: Windows.UI.ShellCommon.<locale>.pri
    // String resource: \ActionCenter\AC_ToastCenter_Title
    // The strings were collected from here:
    // https://github.com/m417z/windows-language-files

    // clang-format off
    static const std::unordered_set<std::wstring> newNotificationStrings = {
        L"Nuwe kennisgewing", // AF-ZA
        L"አዲስ ማሳወቂያ", // AM-ET
        L"নতুন জাননী", // AS-IN
        L"Yeni bildiriş", // AZ-LATN-AZ
        L"Новае апавяшчэнне", // BE-BY
        L"নতুন বিজ্ঞপ্তি", // BN-IN
        L"Novo obavještenje", // BS-LATN-BA
        L"Notificació nova", // CA-ES-VALENCIA
        L"ᎢᏤᎢ ᎧᏃᎮᏓ", // CHR-CHER-US
        L"Hysbysiad newydd", // CY-GB
        L"اعلان جدید", // FA-IR
        L"Bagong notification", // FIL-PH
        L"Fógra nua", // GA-IE
        L"Brath ùr", // GD-GB
        L"નવી સૂચના", // GU-IN
        L"नई अधिसूचना", // HI-IN
        L"Նոր ծանուցում", // HY-AM
        L"Ný tilkynning", // IS-IS
        L"ახალი შეტყობინება", // KA-GE
        L"Жаңа хабарландыру", // KK-KZ
        L"ការ\u200bជូន\u200bដំណឹង\u200bថ្មី", // KM-KH
        L"ಹೊಸ ಪ್ರಕಟಣೆ", // KN-IN
        L"नवी अधिसुचोवणी", // KOK-IN
        L"Nei Notifikatioun", // LB-LU
        L"ການແຈ້ງເຕືອນໃໝ່", // LO-LA
        L"Whakamōhiotanga hōu", // MI-NZ
        L"Ново известување", // MK-MK
        L"പുതിയ അറിയിപ്പ്", // ML-IN
        L"नवीन सूचना", // MR-IN
        L"Pemberitahuan baharu", // MS-MY
        L"Notifika ġdida", // MT-MT
        L"नयाँ सूचना", // NE-NP
        L"Nytt varsel", // NN-NO
        L"ନୂତନ ବିଜ୍ଞପ୍ତି", // OR-IN
        L"ਨਵੀਂ ਸੂਚਨਾ", // PA-IN
        L"Musuq willana", // QUZ-PE
        L"Njoftim i ri", // SQ-AL
        L"Ново обавјештење", // SR-CYRL-BA
        L"Ново обавештење", // SR-CYRL-RS
        L"புதிய அறிவிப்பு", // TA-IN
        L"కొత్త నోటిఫికేషన్", // TE-IN
        L"Яңа белдерү", // TT-RU
        L"يېڭى ئۇقتۇرۇش", // UG-CN
        L"نئی اطلاع", // UR-PK
        L"Yangi xabarnoma", // UZ-LATN-UZ
        L"\u200f\u200fإعلام جديد", // AR-SA
        L"Ново известие", // BG-BG
        L"Notificació nova", // CA-ES
        L"Nové oznámení", // CS-CZ
        L"Ny meddelelse", // DA-DK
        L"Neue Benachrichtigung", // DE-DE
        L"Νέα ειδοποίηση", // EL-GR
        L"New notification", // EN-GB
        L"New notification", // EN-US
        L"Notificación nueva", // ES-ES
        L"Nueva notificación", // ES-MX
        L"Uus teatis", // ET-EE
        L"Jakinarazpen berria", // EU-ES
        L"Uusi ilmoitus", // FI-FI
        L"Nouvelle notification", // FR-CA
        L"Nouvelle notification", // FR-FR
        L"Nova notificación", // GL-ES
        L"הודעה חדשה", // HE-IL
        L"Nova obavijesti", // HR-HR
        L"Új értesítés", // HU-HU
        L"Pemberitahuan baru", // ID-ID
        L"Nuova notifica", // IT-IT
        L"新しい通知", // JA-JP
        L"새 알림", // KO-KR
        L"Naujas pranešimas", // LT-LT
        L"Jauns paziņojums", // LV-LV
        L"Ny varsling", // NB-NO
        L"Nieuwe melding", // NL-NL
        L"Nowe powiadomienie", // PL-PL
        L"Nova notificação", // PT-BR
        L"Nova notificação", // PT-PT
        L"Notificare nouă", // RO-RO
        L"Новое уведомление", // RU-RU
        L"Nové oznámenie", // SK-SK
        L"Novo obvestilo", // SL-SI
        L"Novo obaveštenje", // SR-LATN-RS
        L"Nytt meddelande", // SV-SE
        L"การแจ้งให้ทราบใหม่", // TH-TH
        L"Yeni bildirim", // TR-TR
        L"Нове сповіщення", // UK-UA
        L"Thông báo mới", // VI-VN
        L"新通知", // ZH-CN
        L"新通知", // ZH-TW
    };
    // clang-format on

    WCHAR szWindowText[256]{};
    if (GetWindowText(hWnd, szWindowText, ARRAYSIZE(szWindowText)) == 0 ||
        !newNotificationStrings.contains(szWindowText)) {
        Wh_Log(L"Not targeting CoreWindow, window text: %s", szWindowText);
        return false;
    }

    return true;
}

std::vector<HWND> GetCoreWindows() {
    struct ENUM_WINDOWS_PARAM {
        std::vector<HWND>* hWnds;
    };

    std::vector<HWND> hWnds;
    ENUM_WINDOWS_PARAM param = {&hWnds};
    EnumWindows(
        [](HWND hWnd, LPARAM lParam) -> BOOL {
            ENUM_WINDOWS_PARAM& param = *(ENUM_WINDOWS_PARAM*)lParam;

            DWORD processId = 0;
            if (GetWindowThreadProcessId(hWnd, &processId) &&
                processId == GetCurrentProcessId() &&
                IsTargetCoreWindow(hWnd)) {
                param.hWnds->push_back(hWnd);
            }

            return TRUE;
        },
        (LPARAM)&param);

    return hWnds;
}

void AdjustCoreWindowPos(int* x, int* y, int* cx, int* cy) {
    Wh_Log(L"Before: %dx%d %dx%d", *x, *y, *cx, *cy);

    RECT rc{
        .left = *x,
        .top = *y,
        .right = *x + *cx,
        .bottom = *y + *cy,
    };
    HMONITOR srcMonitor = MonitorFromRect(&rc, MONITOR_DEFAULTTONEAREST);

    UINT srcMonitorDpiX = 96;
    UINT srcMonitorDpiY = 96;
    GetDpiForMonitor(srcMonitor, MDT_DEFAULT, &srcMonitorDpiX, &srcMonitorDpiY);

    RECT srcMonitorWorkArea;
    if (!GetMonitorWorkArea(srcMonitor, &srcMonitorWorkArea)) {
        return;
    }

    HMONITOR destMonitor = nullptr;

    if (!g_unloading) {
        if (*g_settings.monitorInterfaceName.get()) {
            destMonitor = GetMonitorByInterfaceNameSubstr(
                g_settings.monitorInterfaceName.get());
        } else if (g_settings.monitor == 0) {
            POINT pt;
            GetCursorPos(&pt);
            destMonitor = MonitorFromPoint(pt, MONITOR_DEFAULTTONEAREST);
        } else if (g_settings.monitor >= 1) {
            destMonitor = GetMonitorById(g_settings.monitor - 1);
        }
    }

    if (!destMonitor) {
        HMONITOR primaryMonitor =
            MonitorFromPoint({0, 0}, MONITOR_DEFAULTTONEAREST);

        destMonitor = primaryMonitor;
    }

    RECT destMonitorWorkArea;
    int horizontalDistanceFromScreenEdge = 0;
    int verticalDistanceFromScreenEdge = 0;

    Wh_Log(L"Monitor %p->%p", srcMonitor, destMonitor);

    if (destMonitor != srcMonitor) {
        UINT destMonitorDpiX = 96;
        UINT destMonitorDpiY = 96;
        GetDpiForMonitor(destMonitor, MDT_DEFAULT, &destMonitorDpiX,
                         &destMonitorDpiY);

        if (!GetMonitorWorkArea(destMonitor, &destMonitorWorkArea)) {
            return;
        }

        *cx = MulDiv(*cx, destMonitorDpiX, srcMonitorDpiX);
        if (*y + *cy == srcMonitorWorkArea.bottom) {
            *y = destMonitorWorkArea.bottom -
                 MulDiv(*cy, destMonitorDpiY, srcMonitorDpiY);
            *cy = MulDiv(*cy, destMonitorDpiY, srcMonitorDpiY);
        } else {
            *cy = MulDiv(*cy, destMonitorDpiY, srcMonitorDpiY);
        }

        if (*y == destMonitorWorkArea.top &&
            *y + *cy > destMonitorWorkArea.bottom) {
            *cy = destMonitorWorkArea.bottom - destMonitorWorkArea.top;
        }

        if (!g_unloading) {
            horizontalDistanceFromScreenEdge =
                MulDiv(g_settings.horizontalDistanceFromScreenEdge,
                       destMonitorDpiX, 96);
            verticalDistanceFromScreenEdge = MulDiv(
                g_settings.verticalDistanceFromScreenEdge, destMonitorDpiY, 96);
        }
    } else {
        CopyRect(&destMonitorWorkArea, &srcMonitorWorkArea);

        if (!g_unloading) {
            horizontalDistanceFromScreenEdge =
                MulDiv(g_settings.horizontalDistanceFromScreenEdge,
                       srcMonitorDpiX, 96);
            verticalDistanceFromScreenEdge = MulDiv(
                g_settings.verticalDistanceFromScreenEdge, srcMonitorDpiY, 96);
        }
    }

    switch (g_unloading ? HorizontalPlacement::right
                        : g_settings.horizontalPlacement) {
        case HorizontalPlacement::right:
            *x = destMonitorWorkArea.right - *cx -
                 horizontalDistanceFromScreenEdge;
            break;

        case HorizontalPlacement::left:
            *x = destMonitorWorkArea.left + horizontalDistanceFromScreenEdge;
            break;

        case HorizontalPlacement::center:
            *x = destMonitorWorkArea.left +
                 (destMonitorWorkArea.right - destMonitorWorkArea.left - *cx) /
                     2 +
                 horizontalDistanceFromScreenEdge;
            break;
    }

    switch (g_unloading ? VerticalPlacement::bottom
                        : g_settings.verticalPlacement) {
        case VerticalPlacement::bottom:
            *y = destMonitorWorkArea.bottom - *cy -
                 verticalDistanceFromScreenEdge;
            break;

        case VerticalPlacement::top:
            *y = destMonitorWorkArea.top + verticalDistanceFromScreenEdge;
            break;

        case VerticalPlacement::center:
            *y = destMonitorWorkArea.top +
                 (destMonitorWorkArea.bottom - destMonitorWorkArea.top - *cy) /
                     2 +
                 verticalDistanceFromScreenEdge;
            break;
    }

    Wh_Log(L"After: %dx%d %dx%d", *x, *y, *cx, *cy);
}

using CToastCenterExperienceManager_PositionView_t =
    HRESULT(WINAPI*)(void* pThis);
CToastCenterExperienceManager_PositionView_t
    CToastCenterExperienceManager_PositionView_Original;
HRESULT WINAPI CToastCenterExperienceManager_PositionView_Hook(void* pThis) {
    Wh_Log(L">");

    g_inCToastCenterExperienceManager_PositionView = true;
    HRESULT ret = CToastCenterExperienceManager_PositionView_Original(pThis);
    g_inCToastCenterExperienceManager_PositionView = false;

    return ret;
}

using MonitorFromPoint_t = decltype(&MonitorFromPoint);
MonitorFromPoint_t MonitorFromPoint_Original;
HMONITOR WINAPI MonitorFromPoint_Hook(POINT pt, DWORD dwFlags) {
    Wh_Log(L">");

    if (g_inCToastCenterExperienceManager_PositionView && !g_unloading &&
        pt.x == 0 && pt.y == 0) {
        HMONITOR monitor = nullptr;

        if (*g_settings.monitorInterfaceName.get()) {
            monitor = GetMonitorByInterfaceNameSubstr(
                g_settings.monitorInterfaceName.get());
        } else if (g_settings.monitor == 0) {
            POINT cursorPt;
            GetCursorPos(&cursorPt);
            monitor =
                MonitorFromPoint_Original(cursorPt, MONITOR_DEFAULTTONEAREST);
        } else if (g_settings.monitor >= 1) {
            monitor = GetMonitorById(g_settings.monitor - 1);
        }

        if (monitor) {
            return monitor;
        }
    }

    return MonitorFromPoint_Original(pt, dwFlags);
}

// Returns the toast animation direction, or nullopt for the Windows default.
std::optional<AnimationDirection> GetAnimationDirection() {
    if (g_unloading) {
        return std::nullopt;
    }

    if (g_settings.animationDirection != AnimationDirection::automatic) {
        return g_settings.animationDirection;
    }

    switch (g_settings.horizontalPlacement) {
        case HorizontalPlacement::right:
            return AnimationDirection::fromRight;

        case HorizontalPlacement::left:
            return AnimationDirection::fromLeft;

        case HorizontalPlacement::center:
            break;
    }

    return g_settings.verticalPlacement == VerticalPlacement::bottom
               ? AnimationDirection::fromBottom
               : AnimationDirection::fromTop;
}

// The axis of the toast slide animations, and the sign of their values.
void GetSlideAxis(bool* vertical, double* sign) {
    std::optional<AnimationDirection> direction = GetAnimationDirection();
    *vertical = direction == AnimationDirection::fromTop ||
                direction == AnimationDirection::fromBottom;
    *sign = direction == AnimationDirection::fromTop ? -1 : 1;
}

bool FindToastCenterElements(FrameworkElement* toastCenterView,
                             FrameworkElement* toastCenterGrid) {
    auto window = Window::Current();
    if (!window) {
        Wh_Log(L"Failed to get current window");
        return false;
    }

    FrameworkElement child = window.Content().try_as<FrameworkElement>();
    if (!child) {
        Wh_Log(L"Failed to get window content");
        return false;
    }

    if (!(child = FindChildByClassName(
              child, L"Windows.UI.Xaml.Controls.ContentPresenter")) ||
        !(child =
              FindChildByClassName(child, L"ActionCenter.ToastCenterPage")) ||
        !(child = FindChildByName(child, L"ToastCenterMainGrid")) ||
        !(child = FindChildByName(child, L"ToastCenterView"))) {
        return false;
    }

    *toastCenterView = child;

    if (!(child = FindChildByName(child, L"ToastCenterScrollViewer")) ||
        !(child = FindChildByName(child, L"Root")) ||
        !(child =
              FindChildByClassName(child, L"Windows.UI.Xaml.Controls.Grid")) ||
        !(child = FindChildByName(child, L"ScrollContentPresenter")) ||
        !(child = FindChildByName(child, L"ToastCenterGrid"))) {
        return false;
    }

    *toastCenterGrid = child;
    return true;
}

bool IsToastViewName(std::wstring_view name) {
    return name.starts_with(L"FlexibleNormalToastView") ||
           name.starts_with(L"FlexiblePriorityToastView");
}

// The states whose transitions slide the toast in (Appearing) or out (timeout,
// close button, click).
bool IsSlideState(std::wstring_view state) {
    return state == L"Appearing" || state == L"Dismissed" ||
           state == L"Decayed" || state.starts_with(L"Activated");
}

// Native slide values are non-negative, so a value's magnitude is its native
// value. This makes the change repeatable and lets the native axis restore it.
void RetargetSlideAnimations(Media::Animation::Storyboard storyboard,
                             bool vertical,
                             double sign) {
    constexpr WCHAR kTranslateX[] =
        L"(UIElement.RenderTransform).(CompositeTransform.TranslateX)";
    constexpr WCHAR kTranslateY[] =
        L"(UIElement.RenderTransform).(CompositeTransform.TranslateY)";

    PCWSTR targetProperty = vertical ? kTranslateY : kTranslateX;

    auto retargetValue = [sign](double value) { return std::abs(value) * sign; };

    for (auto timeline : storyboard.Children()) {
        auto property =
            Media::Animation::Storyboard::GetTargetProperty(timeline);
        if (property != kTranslateX && property != kTranslateY) {
            continue;
        }

        auto animation = timeline.try_as<Media::Animation::DoubleAnimation>();
        auto keyFrameAnimation =
            timeline.try_as<Media::Animation::DoubleAnimationUsingKeyFrames>();
        if (!animation && !keyFrameAnimation) {
            continue;
        }

        if (property != targetProperty) {
            Media::Animation::Storyboard::SetTargetProperty(timeline,
                                                            targetProperty);
        }

        if (animation) {
            if (auto from = animation.From();
                from && from.Value() != retargetValue(from.Value())) {
                animation.From(retargetValue(from.Value()));
            }
            if (auto to = animation.To();
                to && to.Value() != retargetValue(to.Value())) {
                animation.To(retargetValue(to.Value()));
            }
            if (auto by = animation.By();
                by && by.Value() != retargetValue(by.Value())) {
                animation.By(retargetValue(by.Value()));
            }
        } else {
            for (auto keyFrame : keyFrameAnimation.KeyFrames()) {
                if (keyFrame.Value() != retargetValue(keyFrame.Value())) {
                    keyFrame.Value(retargetValue(keyFrame.Value()));
                }
            }
        }
    }
}

// The slide animations are the storyboards of the transitions of the
// StateMachine visual state group, which animate MainGrid.
void ApplySlideAxis(FrameworkElement mainGrid, bool vertical, double sign) {
    for (auto group : VisualStateManager::GetVisualStateGroups(mainGrid)) {
        if (group.Name() != L"StateMachine") {
            continue;
        }

        for (auto transition : group.Transitions()) {
            if (!transition.From().empty() || !IsSlideState(transition.To())) {
                continue;
            }

            auto storyboard = transition.Storyboard();
            if (!storyboard) {
                continue;
            }

            // Fails while the storyboard runs, the next call retries.
            try {
                RetargetSlideAnimations(storyboard, vertical, sign);
            } catch (winrt::hresult_error const& e) {
                Wh_Log(L"Retargeting %s failed: %08X",
                       transition.To().c_str(), e.code().value);
            }
        }
    }
}

// Windows bottom-aligns the toasts in a window that's taller than them, with a
// larger gap above them. Aligning them to the placement keeps the native
// distance from the screen edge.
void ApplyVerticalAlignment(FrameworkElement toastCenterView) {
    if (!g_originalToastCenterViewAlignment) {
        g_originalToastCenterViewAlignment = toastCenterView.VerticalAlignment();
    }

    VerticalAlignment alignment = *g_originalToastCenterViewAlignment;
    if (!g_unloading) {
        switch (g_settings.verticalPlacement) {
            case VerticalPlacement::bottom:
                break;

            case VerticalPlacement::top:
                alignment = VerticalAlignment::Top;
                break;

            case VerticalPlacement::center:
                alignment = VerticalAlignment::Center;
                break;
        }
    }

    if (toastCenterView.VerticalAlignment() != alignment) {
        toastCenterView.VerticalAlignment(alignment);
    }
}

// Versions up to 1.2.4 rotated these elements to change the animation
// direction and didn't undo it on unload.
void RemoveLegacyRotation(FrameworkElement element) {
    if (element.RenderTransform().try_as<Media::RotateTransform>()) {
        element.RenderTransform(nullptr);
    }
}

void SetFlowDirection(FrameworkElement element,
                      std::optional<FlowDirection> flowDirection) {
    if (flowDirection) {
        element.FlowDirection(*flowDirection);
    } else {
        element.ClearValue(FrameworkElement::FlowDirectionProperty());
    }
}

// A toast's drag track is about its width, and a drag past half of it
// dismisses the toast. A vertical drag is scaled to fit the toast's height, and
// its storyboard is scaled back, so that the toast follows the pointer.
constexpr float kVerticalDragScale = 2;

std::atomic<DWORD> g_toastThreadId;
std::atomic<bool> g_toastDragHooked;

bool IsVerticalDragOnToastThread(bool* fromTop) {
    DWORD toastThreadId = g_toastThreadId;
    if (!toastThreadId || toastThreadId != GetCurrentThreadId()) {
        return false;
    }

    std::optional<AnimationDirection> direction = GetAnimationDirection();
    *fromTop = direction == AnimationDirection::fromTop;
    return direction == AnimationDirection::fromTop ||
           direction == AnimationDirection::fromBottom;
}

using ManipulationDeltaRoutedEventArgs_get_Cumulative_t =
    int32_t(WINAPI*)(void* pThis,
                     winrt::Windows::UI::Input::ManipulationDelta* value);
ManipulationDeltaRoutedEventArgs_get_Cumulative_t
    ManipulationDeltaRoutedEventArgs_get_Cumulative_Original;
int32_t WINAPI ManipulationDeltaRoutedEventArgs_get_Cumulative_Hook(
    void* pThis,
    winrt::Windows::UI::Input::ManipulationDelta* value) {
    int32_t ret =
        ManipulationDeltaRoutedEventArgs_get_Cumulative_Original(pThis, value);

    // The toast only handles a rightward drag, so a drag toward the slide edge
    // is reported as one.
    bool fromTop;
    if (ret >= 0 && value && IsVerticalDragOnToastThread(&fromTop)) {
        auto translation = value->Translation;
        float towardEdge = fromTop ? -translation.Y : translation.Y;
        value->Translation = {towardEdge * kVerticalDragScale, translation.X};
    }

    return ret;
}

using Storyboard_Begin_t = int32_t(WINAPI*)(void* pThis);
Storyboard_Begin_t Storyboard_Begin_Original;
int32_t WINAPI Storyboard_Begin_Hook(void* pThis) {
    // The toast builds its drag storyboard in code, with this property path.
    constexpr std::wstring_view kDragTranslateX = L"CompositeTransform.TranslateX";
    constexpr WCHAR kDragTranslateY[] = L"CompositeTransform.TranslateY";

    bool fromTop;
    if (IsVerticalDragOnToastThread(&fromTop)) {
        try {
            Media::Animation::Storyboard storyboard{nullptr};
            winrt::copy_from_abi(storyboard, pThis);

            double factor = (fromTop ? -1 : 1) / kVerticalDragScale;

            for (auto timeline : storyboard.Children()) {
                if (Media::Animation::Storyboard::GetTargetProperty(
                        timeline) != kDragTranslateX) {
                    continue;
                }

                Media::Animation::Storyboard::SetTargetProperty(
                    timeline, kDragTranslateY);

                if (auto animation =
                        timeline.try_as<Media::Animation::DoubleAnimation>()) {
                    if (auto from = animation.From()) {
                        animation.From(from.Value() * factor);
                    }
                    if (auto to = animation.To()) {
                        animation.To(to.Value() * factor);
                    }
                } else if (auto keyFrameAnimation = timeline.try_as<
                               Media::Animation::
                                   DoubleAnimationUsingKeyFrames>()) {
                    for (auto keyFrame : keyFrameAnimation.KeyFrames()) {
                        keyFrame.Value(keyFrame.Value() * factor);
                    }
                }
            }
        } catch (...) {
            HRESULT hr = winrt::to_hresult();
            Wh_Log(L"Error %08X", hr);
        }
    }

    return Storyboard_Begin_Original(pThis);
}

// The methods are found in the vtables of objects that can only be created on
// a XAML thread. The slots follow the 6 slots of IInspectable, see
// winrt/impl/Windows.UI.Xaml.Media.Animation.0.h and
// winrt/impl/Windows.UI.Xaml.Input.0.h.
void HookToastDrag() {
    constexpr int kStoryboardBeginSlot = 9;
    constexpr int kManipulationDeltaArgsCumulativeSlot = 10;

    if (g_unloading || g_toastDragHooked.exchange(true)) {
        return;
    }

    Media::Animation::Storyboard storyboard;
    Input::ManipulationDeltaRoutedEventArgs deltaArgs;

    void** storyboardVtable =
        *reinterpret_cast<void***>(winrt::get_abi(storyboard));
    void** deltaArgsVtable =
        *reinterpret_cast<void***>(winrt::get_abi(deltaArgs));

    WindhawkUtils::SetFunctionHook(
        reinterpret_cast<Storyboard_Begin_t>(
            storyboardVtable[kStoryboardBeginSlot]),
        Storyboard_Begin_Hook, &Storyboard_Begin_Original);
    WindhawkUtils::SetFunctionHook(
        reinterpret_cast<ManipulationDeltaRoutedEventArgs_get_Cumulative_t>(
            deltaArgsVtable[kManipulationDeltaArgsCumulativeSlot]),
        ManipulationDeltaRoutedEventArgs_get_Cumulative_Hook,
        &ManipulationDeltaRoutedEventArgs_get_Cumulative_Original);

    Wh_ApplyHookOperations();
}

// Toasts slide in and are dragged out along the X axis of their toast view,
// which is mirrored when the view is right-to-left. To slide in from the left,
// the toast view is made right-to-left, and its content keeps the system flow
// direction. To slide in from the top or bottom, the slide animations are moved
// to the Y axis.
void ApplyToastViewStyle(FrameworkElement toastView,
                         FlowDirection systemFlowDirection) {
    FrameworkElement mainGrid = FindChildByName(toastView, L"MainGrid");
    if (!mainGrid) {
        return;
    }

    bool verticalSlide;
    double slideSign;
    GetSlideAxis(&verticalSlide, &slideSign);
    ApplySlideAxis(mainGrid, verticalSlide, slideSign);

    // Older Windows 11 versions have both RevealGrid and RevealGrid2
    // (before ~Jul 2026). Newer builds only have RevealGrid.
    std::vector<FrameworkElement> contentGrids;
    for (PCWSTR contentGridName : {L"RevealGrid", L"RevealGrid2"}) {
        if (FrameworkElement contentGrid =
                FindChildByName(mainGrid, contentGridName)) {
            RemoveLegacyRotation(contentGrid);
            contentGrids.push_back(contentGrid);
        }
    }

    if (contentGrids.empty()) {
        Wh_Log(L"Failed to find content of toast view %s",
               toastView.Name().c_str());
        return;
    }

    std::optional<AnimationDirection> direction = GetAnimationDirection();

    std::optional<FlowDirection> toastViewFlowDirection;
    if (direction == AnimationDirection::fromLeft) {
        toastViewFlowDirection = FlowDirection::RightToLeft;
    } else if (direction == AnimationDirection::fromRight) {
        toastViewFlowDirection = FlowDirection::LeftToRight;
    }

    if (toastViewFlowDirection == systemFlowDirection) {
        toastViewFlowDirection.reset();
    }

    std::optional<FlowDirection> contentFlowDirection;
    if (toastViewFlowDirection) {
        contentFlowDirection = systemFlowDirection;
    }

    SetFlowDirection(toastView, toastViewFlowDirection);
    for (auto& contentGrid : contentGrids) {
        SetFlowDirection(contentGrid, contentFlowDirection);
    }
}

void UpdateToastStyle() {
    FrameworkElement toastCenterView = nullptr;
    FrameworkElement toastCenterGrid = nullptr;
    if (!FindToastCenterElements(&toastCenterView, &toastCenterGrid)) {
        Wh_Log(L"Failed to find toast center elements");
        return;
    }

    g_toastThreadId = GetCurrentThreadId();

    ApplyVerticalAlignment(toastCenterView);
    RemoveLegacyRotation(toastCenterGrid);

    bool verticalSlide;
    double slideSign;
    GetSlideAxis(&verticalSlide, &slideSign);

    if (verticalSlide) {
        HookToastDrag();
    }

    FlowDirection systemFlowDirection = toastCenterGrid.FlowDirection();

    EnumChildElements(toastCenterGrid, [&](FrameworkElement toastView) {
        if (IsToastViewName(toastView.Name())) {
            ApplyToastViewStyle(toastView, systemFlowDirection);
        }

        return false;  // continue enumeration to find all toast views
    });
}

void UpdateToastStyleSafe() {
    try {
        UpdateToastStyle();
    } catch (...) {
        HRESULT hr = winrt::to_hresult();
        Wh_Log(L"Error %08X", hr);
    }
}

using VisualStateManager_GoToState_t = int32_t(WINAPI*)(void* pThis,
                                                        void* control,
                                                        void* stateName,
                                                        bool useTransitions,
                                                        bool* succeeded);
VisualStateManager_GoToState_t VisualStateManager_GoToState_Original;
int32_t WINAPI VisualStateManager_GoToState_Hook(void* pThis,
                                                 void* control,
                                                 void* stateName,
                                                 bool useTransitions,
                                                 bool* succeeded) {
    // A toast's transitions are created when it's first shown, right before
    // they start, so the toast's style is also applied here.
    const auto& state = *reinterpret_cast<const winrt::hstring*>(&stateName);
    if (useTransitions && control && IsSlideState(state)) {
        try {
            winrt::Windows::Foundation::IInspectable object{nullptr};
            winrt::copy_from_abi(object, control);
            auto toastView = object.try_as<FrameworkElement>();
            if (toastView && IsToastViewName(toastView.Name())) {
                auto toastCenterGrid =
                    Media::VisualTreeHelper::GetParent(toastView)
                        .try_as<FrameworkElement>();
                if (toastCenterGrid &&
                    toastCenterGrid.Name() == L"ToastCenterGrid") {
                    ApplyToastViewStyle(toastView,
                                        toastCenterGrid.FlowDirection());
                }
            }
        } catch (...) {
            HRESULT hr = winrt::to_hresult();
            Wh_Log(L"Error %08X", hr);
        }
    }

    return VisualStateManager_GoToState_Original(pThis, control, stateName,
                                                 useTransitions, succeeded);
}

// GoToState is a static method, hooked through the VisualStateManager
// activation factory. Its slot follows the 6 slots of IInspectable, see
// winrt/impl/Windows.UI.Xaml.0.h.
bool HookVisualStateManagerGoToState() {
    constexpr int kGoToStateSlot = 10;

    HMODULE module = LoadLibraryEx(L"Windows.UI.Xaml.dll", nullptr,
                                   LOAD_LIBRARY_SEARCH_SYSTEM32);
    if (!module) {
        Wh_Log(L"Loading Windows.UI.Xaml.dll failed");
        return false;
    }

    using DllGetActivationFactory_t =
        HRESULT(WINAPI*)(void* activatableClassId, void** factory);
    auto pDllGetActivationFactory = (DllGetActivationFactory_t)GetProcAddress(
        module, "DllGetActivationFactory");
    if (!pDllGetActivationFactory) {
        Wh_Log(L"DllGetActivationFactory not found");
        return false;
    }

    winrt::hstring className{winrt::name_of<VisualStateManager>()};
    winrt::Windows::Foundation::IActivationFactory factory{nullptr};
    HRESULT hr = pDllGetActivationFactory(winrt::get_abi(className),
                                          winrt::put_abi(factory));
    if (FAILED(hr) || !factory) {
        Wh_Log(L"DllGetActivationFactory failed: %08X", hr);
        return false;
    }

    auto statics = factory.try_as<IVisualStateManagerStatics>();
    if (!statics) {
        Wh_Log(L"IVisualStateManagerStatics not supported");
        return false;
    }

    void** vtable = *reinterpret_cast<void***>(winrt::get_abi(statics));
    WindhawkUtils::SetFunctionHook(
        reinterpret_cast<VisualStateManager_GoToState_t>(
            vtable[kGoToStateSlot]),
        VisualStateManager_GoToState_Hook,
        &VisualStateManager_GoToState_Original);

    return true;
}

using SetWindowPos_t = decltype(&SetWindowPos);
SetWindowPos_t SetWindowPos_Original;
BOOL WINAPI SetWindowPos_Hook(HWND hWnd,
                              HWND hWndInsertAfter,
                              int X,
                              int Y,
                              int cx,
                              int cy,
                              UINT uFlags) {
    auto original = [=]() {
        return SetWindowPos_Original(hWnd, hWndInsertAfter, X, Y, cx, cy,
                                     uFlags);
    };

    if (!IsTargetCoreWindow(hWnd)) {
        return original();
    }

    Wh_Log(L"%08X %08X", (DWORD)(ULONG_PTR)hWnd, uFlags);

    RECT rc{};
    GetWindowRect(hWnd, &rc);

    // Skip if no size.
    if (uFlags & SWP_NOSIZE) {
        Wh_Log(L"Skipping");
        return SetWindowPos_Original(hWnd, hWndInsertAfter, X, Y, cx, cy,
                                     uFlags | SWP_NOMOVE);
    }

    if (uFlags & SWP_NOMOVE) {
        uFlags &= ~SWP_NOMOVE;
        X = rc.left;
        Y = rc.top;
    }

    AdjustCoreWindowPos(&X, &Y, &cx, &cy);

    BOOL ret =
        SetWindowPos_Original(hWnd, hWndInsertAfter, X, Y, cx, cy, uFlags);

    if (g_target == Target::ShellExperienceHost &&
        GetWindowThreadProcessId(hWnd, nullptr) == GetCurrentThreadId()) {
        UpdateToastStyleSafe();
    }

    return ret;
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

namespace ShellExperienceHost {

void ApplySettings() {
    for (HWND hCoreWnd : GetCoreWindows()) {
        Wh_Log(L"Adjusting core window %08X", (DWORD)(ULONG_PTR)hCoreWnd);

        RECT rc;
        if (!GetWindowRect(hCoreWnd, &rc)) {
            continue;
        }

        int x = rc.left;
        int y = rc.top;
        int cx = rc.right - rc.left;
        int cy = rc.bottom - rc.top;

        AdjustCoreWindowPos(&x, &y, &cx, &cy);

        SetWindowPos_Original(hCoreWnd, nullptr, x, y, cx, cy,
                              SWP_NOZORDER | SWP_NOACTIVATE);

        RunFromWindowThread(
            hCoreWnd, [](PVOID) { UpdateToastStyleSafe(); }, nullptr);
    }
}

}  // namespace ShellExperienceHost

bool HookTwinuiPcshellSymbols() {
    HMODULE module = LoadLibraryEx(L"twinui.pcshell.dll", nullptr,
                                   LOAD_LIBRARY_SEARCH_SYSTEM32);
    if (!module) {
        Wh_Log(L"Loading twinui.pcshell.dll failed");
        return false;
    }

    // twinui.pcshell.dll
    WindhawkUtils::SYMBOL_HOOK symbolHooks[] = {
        {
            {LR"(private: long __cdecl CToastCenterExperienceManager::PositionView(void))"},
            &CToastCenterExperienceManager_PositionView_Original,
            CToastCenterExperienceManager_PositionView_Hook,
        },
    };

    if (!HookSymbols(module, symbolHooks, ARRAYSIZE(symbolHooks))) {
        Wh_Log(L"HookSymbols failed");
        return false;
    }

    return true;
}

void LoadSettings() {
    g_settings.monitor = Wh_GetIntSetting(L"monitor");
    g_settings.monitorInterfaceName =
        WindhawkUtils::StringSetting::make(L"monitorInterfaceName");

    PCWSTR horizontalPlacement = Wh_GetStringSetting(L"horizontalPlacement");
    g_settings.horizontalPlacement = HorizontalPlacement::right;
    if (wcscmp(horizontalPlacement, L"left") == 0) {
        g_settings.horizontalPlacement = HorizontalPlacement::left;
    } else if (wcscmp(horizontalPlacement, L"center") == 0) {
        g_settings.horizontalPlacement = HorizontalPlacement::center;
    }
    Wh_FreeStringSetting(horizontalPlacement);

    g_settings.horizontalDistanceFromScreenEdge =
        Wh_GetIntSetting(L"horizontalDistanceFromScreenEdge");

    PCWSTR verticalPlacement = Wh_GetStringSetting(L"verticalPlacement");
    g_settings.verticalPlacement = VerticalPlacement::bottom;
    if (wcscmp(verticalPlacement, L"top") == 0) {
        g_settings.verticalPlacement = VerticalPlacement::top;
    } else if (wcscmp(verticalPlacement, L"center") == 0) {
        g_settings.verticalPlacement = VerticalPlacement::center;
    }
    Wh_FreeStringSetting(verticalPlacement);

    g_settings.verticalDistanceFromScreenEdge =
        Wh_GetIntSetting(L"verticalDistanceFromScreenEdge");

    PCWSTR animationDirection = Wh_GetStringSetting(L"animationDirection");
    g_settings.animationDirection = AnimationDirection::automatic;
    if (wcscmp(animationDirection, L"fromLeft") == 0) {
        g_settings.animationDirection = AnimationDirection::fromLeft;
    } else if (wcscmp(animationDirection, L"fromRight") == 0) {
        g_settings.animationDirection = AnimationDirection::fromRight;
    } else if (wcscmp(animationDirection, L"fromTop") == 0) {
        g_settings.animationDirection = AnimationDirection::fromTop;
    } else if (wcscmp(animationDirection, L"fromBottom") == 0) {
        g_settings.animationDirection = AnimationDirection::fromBottom;
    }
    Wh_FreeStringSetting(animationDirection);
}

BOOL Wh_ModInit() {
    Wh_Log(L">");

    LoadSettings();

    g_target = Target::Explorer;

    WCHAR moduleFilePath[MAX_PATH];
    switch (
        GetModuleFileName(nullptr, moduleFilePath, ARRAYSIZE(moduleFilePath))) {
        case 0:
        case ARRAYSIZE(moduleFilePath):
            Wh_Log(L"GetModuleFileName failed");
            return FALSE;

        default:
            if (PCWSTR moduleFileName = wcsrchr(moduleFilePath, L'\\')) {
                moduleFileName++;
                if (_wcsicmp(moduleFileName, L"ShellExperienceHost.exe") == 0) {
                    g_target = Target::ShellExperienceHost;
                }
            } else {
                Wh_Log(L"GetModuleFileName returned an unsupported path");
                return FALSE;
            }
            break;
    }

    WindhawkUtils::SetFunctionHook(SetWindowPos, SetWindowPos_Hook,
                                   &SetWindowPos_Original);

    if (g_target == Target::ShellExperienceHost) {
        HookVisualStateManagerGoToState();
    }

    if (g_target == Target::Explorer) {
        if (!HookTwinuiPcshellSymbols()) {
            return FALSE;
        }

        WindhawkUtils::SetFunctionHook(MonitorFromPoint, MonitorFromPoint_Hook,
                                       &MonitorFromPoint_Original);
    }

    return TRUE;
}

void Wh_ModAfterInit() {
    Wh_Log(L">");

    if (g_target == Target::ShellExperienceHost) {
        ShellExperienceHost::ApplySettings();
    }
}

void Wh_ModBeforeUninit() {
    Wh_Log(L">");

    g_unloading = true;

    if (g_target == Target::ShellExperienceHost) {
        ShellExperienceHost::ApplySettings();
    }
}

void Wh_ModUninit() {
    Wh_Log(L">");
}

void Wh_ModSettingsChanged() {
    Wh_Log(L">");

    LoadSettings();

    if (g_target == Target::ShellExperienceHost) {
        ShellExperienceHost::ApplySettings();
    }
}

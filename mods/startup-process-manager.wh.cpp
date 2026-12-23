// ==WindhawkMod==
// @id              startup-process-manager
// @name            Startup Process Manager (WinUI 3 Style)
// @description     Trình quản lý tiến trình và chuỗi lệnh tự khởi động cùng Windows, giao diện WinUI 3 Mica Sáng/Tối chuẩn Windows 11 (Direct2D + DirectWrite), xem log trực tiếp, tối ưu RAM và hiển thị badge tiến trình + RAM trên Taskbar.
// @version         1.6.3
// @author          caotu2005
// @github          https://github.com/caotu2005
// @include         windhawk.exe
// @include         explorer.exe
// @architecture    x86-64
// @compilerOptions -ladvapi32 -ld2d1 -ldwrite -ldwmapi -lgdi32 -lgdiplus -lcomctl32 -lshell32 -lpsapi -lshlwapi -lole32 -loleaut32 -lruntimeobject -luuid
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Startup Process Manager (WinUI 3 Style)

Tác giả: **caotu2005** ([GitHub](https://github.com/caotu2005))

Mod Windhawk nhẹ, tối ưu RAM giúp quản lý và tự động khởi chạy các tiến trình, dịch vụ nền hoặc chuỗi lệnh dòng lệnh (CMD / PowerShell) cùng Windows.

## Điểm nổi bật
- **Hiệu ứng Mica gốc Windows 11**: Mở rộng khung DWM (`DwmExtendFrameIntoClientArea`) kết hợp bề mặt trong suốt Direct2D premultiplied alpha, giúp nền Mica mờ theo hình nền desktop và các thẻ bán trong suốt giống hệt Windows 11 Settings.
- **Phông chữ DirectWrite `Segoe UI Variable` + `Segoe Fluent Icons` chuẩn WinUI 3**: Kết xuất bằng DirectWrite gốc (không còn vỡ nét, sai dấu tiếng Việt hay lệch cỡ chữ như GDI), đúng thang cỡ chữ WinUI 3 (`28 DIP SemiBold`, `14 DIP SemiBold/Regular`, `12 DIP Regular`) tự động chuẩn hóa theo mọi mức DPI.
- **Chế độ giao diện Sáng / Tối / Theo hệ thống**: Tự động đồng bộ theo Windows 11 hoặc chuyển nhanh ngay trên thanh bên trái / Cài đặt hệ thống.
- **Ô nhập liệu WinUI 3 bo góc có thanh nhấn dưới**: Toàn bộ ô nhập trong hộp thoại Thêm/Sửa dùng kiểu bo góc hiện đại có thanh nhấn 2px phía dưới khi focus.
- **Tách tiến trình quản lý sang `windhawk.exe` & Badge Taskbar Windows 11**: Khởi động lại Explorer không làm gián đoạn các tiến trình đang chạy; badge XAML trên taskbar hiển thị số tiến trình cùng tổng dung lượng RAM và **tự động ẩn khi bằng 0**.

## Cách mở giao diện quản lý
- Nhấp vào **badge trên thanh Taskbar** (khi đang có tiến trình chạy).
- Nhấp vào **biểu tượng khay hệ thống (System Tray)** hoặc nhấn **`Alt + M`** (có thể đổi sang `Alt + \``, `Ctrl + Alt + M` hoặc `F9` trong Cài đặt hệ thống).
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- demoModeDefault: false
  $name: Tự động chạy các kịch bản khi mở máy
  $description: Giá trị khởi tạo ban đầu nếu chưa có tệp cấu hình riêng trong %APPDATA%. Bạn có thể bật/tắt trực tiếp trên giao diện WinUI 3.
- themeMode: system
  $name: Chế độ giao diện (Sáng / Tối)
  $description: Chọn giao diện Sáng, Tối hoặc tự động theo chế độ màu của Windows 11.
  $options:
  - system: Theo hệ thống (Windows)
  - dark: Chế độ tối (Dark)
  - light: Chế độ sáng (Light)
- hotkeyPreset: alt_m
  $name: Phím tắt mở nhanh giao diện
  $description: Tổ hợp phím bật/tắt nhanh cửa sổ Startup Process Manager từ bất kỳ đâu.
  $options:
  - alt_m: Alt + M (Nhanh, mặc định)
  - alt_tilde: Alt + ` (Một tay)
  - ctrl_alt_m: Ctrl + Alt + M
  - f9: F9 (1 phím)
- bootDelaySeconds: 5
  $name: Độ trễ khi khởi động Windows (giây)
  $description: Chờ Windows tải xong trước khi khởi chạy các tiến trình để tránh nghẽn đĩa/RAM.
- autoTrimRam: true
  $name: Tự động tối ưu RAM (Trim Working Set)
  $description: Định kỳ thu hồi các trang bộ nhớ nhàn rỗi của các tiến trình đang quản lý.
- trimIntervalSeconds: 60
  $name: Chu kỳ tối ưu RAM (giây)
  $description: Khoảng thời gian giữa các lần thu hồi RAM (tối thiểu 15 giây).
- autoOpenBrowser: true
  $name: Tự mở trình duyệt khi Localhost sẵn sàng
  $description: Tự động mở http://localhost:<port> khi tiến trình lắng nghe thành công.
- stopProcessesOnUnload: true
  $name: Dừng toàn bộ tiến trình khi tắt Mod
  $description: Tự động đóng sạch các tiến trình con khi bạn vô hiệu hóa mod trong Windhawk.
- taskbarBadge:
  - enabled: true
    $name: Hiện số tiến trình đang chạy trên Taskbar
    $description: Tự động ẩn hoàn toàn khi có 0 tiến trình đang chạy.
  - position: tray_before_clock
    $name: Vị trí trên Taskbar
    $options:
    - tray_left: Khay hệ thống · Bên trái
    - tray_before_clock: Khay hệ thống · Trước đồng hồ
    - tray_after_clock: Khay hệ thống · Sau đồng hồ
    - tray_right: Khay hệ thống · Bên phải
    - root_left: Góc trái Taskbar (root_left)
  - leftOffset: 12
    $name: Lề trái khi chọn root_left (DIP)
  $name: Badge trên Taskbar (Windows 11)
*/
// ==/WindhawkModSettings==

#include <windhawk_utils.h>

#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#include <windows.h>
#include <dwmapi.h>
#include <d2d1.h>
#include <dwrite.h>
#include <objidl.h>
#include <shellapi.h>
#include <shlobj.h>
#include <shlwapi.h>
#include <psapi.h>
#include <commctrl.h>

#include <algorithm>
#include <atomic>
#include <chrono>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <mutex>
#include <sstream>
#include <string>
#include <string_view>
#include <thread>
#include <unordered_map>
#include <utility>
#include <vector>

using std::max;
using std::min;
#include <gdiplus.h>

#undef GetCurrentTime

#include <winrt/base.h>
#include <winrt/Windows.Foundation.h>
#include <winrt/Windows.Foundation.Collections.h>
#include <winrt/Windows.UI.Text.h>
#include <winrt/Windows.UI.Xaml.h>
#include <winrt/Windows.UI.Xaml.Controls.h>
#include <winrt/Windows.UI.Xaml.Controls.Primitives.h>
#include <winrt/Windows.UI.Xaml.Input.h>
#include <winrt/Windows.UI.Xaml.Media.h>
#include <winrt/Windows.UI.Xaml.Automation.h>

namespace wf   = winrt::Windows::Foundation;
namespace wux  = winrt::Windows::UI::Xaml;
namespace wuxc  = winrt::Windows::UI::Xaml::Controls;
namespace wuxcp = winrt::Windows::UI::Xaml::Controls::Primitives;
namespace wuxi = winrt::Windows::UI::Xaml::Input;
namespace wuxm = winrt::Windows::UI::Xaml::Media;

// ============================================================================
// Constants & Shared IPC Between windhawk.exe (Manager) and explorer.exe (Badge)
// ============================================================================
namespace {

constexpr DWORD kDwmwaUseImmersiveDarkMode    = 20;
constexpr DWORD kDwmwaWindowCornerPreference  = 33;
constexpr DWORD kDwmwaSystemBackdropType      = 38;
constexpr DWORD kDwmwcpRound                  = 2;
constexpr DWORD kDwmsbtMainWindow             = 2; // Windows 11 Mica

constexpr UINT WM_APP_TRAY_ICON               = WM_APP + 101;
constexpr UINT WM_APP_OPEN_UI                 = WM_APP + 102;
constexpr UINT WM_APP_QUIT_THREAD             = WM_APP + 104;
constexpr UINT WM_APP_TOGGLE_UI               = WM_APP + 105;
constexpr UINT WM_APP_RELOAD_HOTKEY           = WM_APP + 106;
constexpr UINT WM_APP_RESTART_MANAGER         = WM_APP + 107;

HINSTANCE GetModHInstance() {
    HMODULE hMod = nullptr;
    GetModuleHandleExW(
        GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS | GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
        reinterpret_cast<LPCWSTR>(&GetModHInstance),
        &hMod);
    return hMod ? static_cast<HINSTANCE>(hMod) : GetModuleHandleW(nullptr);
}

UINT               g_wmTaskbarCreated         = 0;
std::atomic<DWORD> g_workerThreadId{0};
std::atomic<HWND>  g_activeEditDlgHwnd{nullptr};
std::atomic<bool>  g_workerStopRequested{false};

enum class HotkeyPreset {
    AltM      = 0,
    AltTilde  = 1,
    CtrlAltM  = 2,
    F9        = 3
};

struct HotkeySpec {
    UINT           mods;
    UINT           vk;
    const wchar_t* label;
    const wchar_t* id;
};

HotkeySpec GetHotkeySpec(HotkeyPreset preset) {
    switch (preset) {
        case HotkeyPreset::AltTilde:
            return { MOD_ALT, VK_OEM_3, L"Alt + `", L"alt_tilde" };
        case HotkeyPreset::CtrlAltM:
            return { MOD_CONTROL | MOD_ALT, 'M', L"Ctrl + Alt + M", L"ctrl_alt_m" };
        case HotkeyPreset::F9:
            return { 0, VK_F9, L"F9", L"f9" };
        case HotkeyPreset::AltM:
        default:
            return { MOD_ALT, 'M', L"Alt + M", L"alt_m" };
    }
}

HotkeyPreset ParseHotkeyPreset(const std::wstring& s) {
    if (s == L"alt_tilde")  return HotkeyPreset::AltTilde;
    if (s == L"ctrl_alt_m") return HotkeyPreset::CtrlAltM;
    if (s == L"f9")         return HotkeyPreset::F9;
    return HotkeyPreset::AltM;
}

ATOM               g_hotkeyAtom               = 0;
bool               g_hotkeyRegistered         = false;
HHOOK              g_llKeyboardHook           = nullptr;
std::atomic<UINT>  g_activeHotkeyMods{MOD_ALT};
std::atomic<UINT>  g_activeHotkeyVk{'M'};
std::atomic<bool>  g_llHotkeyConsumed{false};
std::atomic<int>   g_hotkeyBackendMode{0}; // 0 = chưa sẵn sàng, 1 = RegisterHotKey, 2 = Low-Level Hook
constexpr UINT_PTR kTimerRefreshId            = 1;
constexpr UINT_PTR kTimerTrimId               = 2;
constexpr UINT_PTR kTimerBootId               = 3;
constexpr UINT_PTR kTimerIpcRefreshId         = 4;
constexpr UINT_PTR kTaskbarEnsureTimerId      = 0x202699;

constexpr UINT IDM_TRAY_OPEN                  = 4001;
constexpr UINT IDM_TRAY_TOGGLE_DEMO           = 4002;
constexpr UINT IDM_TRAY_START_ALL             = 4003;
constexpr UINT IDM_TRAY_STOP_ALL              = 4004;
constexpr UINT IDM_TRAY_TRIM_RAM              = 4005;
constexpr UINT IDM_TRAY_RESTART_ALL           = 4006;
constexpr UINT IDM_TRAY_RESTART_MGR           = 4007;

constexpr int IDC_EDIT_NAME                   = 5001;
constexpr int IDC_EDIT_WORKDIR                = 5002;
constexpr int IDC_EDIT_PORT                   = 5005;
constexpr int IDC_EDIT_RAMLIMIT               = 5006;
constexpr int IDC_CHK_AUTOSTART               = 5007;
constexpr int IDC_CHK_ECOQOS                  = 5008;
constexpr int IDC_CHK_OPENBROWSER             = 5009;
constexpr int IDC_BTN_SAVE                    = 5010;
constexpr int IDC_BTN_CANCEL                  = 5011;
constexpr int IDC_BTN_ADD_CMD                 = 5012;
constexpr int kMaxProfileCommands             = 8;
constexpr int IDC_EDIT_CMD_BASE               = 5100;
constexpr int IDC_BTN_DEL_CMD_BASE            = 5200;
constexpr int IDC_LOG_EDIT                    = 5020;
constexpr int IDC_LOG_BTN_COPY                = 5021;
constexpr int IDC_LOG_BTN_CLEAR               = 5022;
constexpr int IDC_LOG_BTN_CLOSE               = 5023;
constexpr UINT_PTR kTimerLogRefreshId         = 11;

constexpr PCWSTR kIpcMappingName              = L"Local\\WindhawkStartupManager_IPC_v2";
constexpr PCWSTR kManagerOwnerMutexName       = L"Local\\WindhawkStartupManager_Owner_v1";
constexpr PCWSTR kTaskbarBadgeElementName     = L"WindhawkStartupManagerTaskbarBadge";

enum class ThemeMode {
    System = 0,
    Dark   = 1,
    Light  = 2
};

constexpr int kMaxSharedRunningItems = 16;

struct SharedRunningItem {
    wchar_t name[96];
    double  ramMb;
    int     port;
};

struct SharedManagerState {
    DWORD             version;
    DWORD             managerPid;
    UINT64            managerMsgHwnd;
    LONG              runningCount;
    LONG              totalCount;
    double            totalRamMb;
    LONG              demoModeEnabled;
    LONG              itemCount;
    SharedRunningItem items[kMaxSharedRunningItems];
};

struct LocalProcessPowerThrottlingState {
    ULONG Version;
    ULONG ControlMask;
    ULONG StateMask;
};

constexpr ULONG kLocalPowerThrottlingCurrentVersion = 1;
constexpr ULONG kLocalPowerThrottlingExecutionSpeed = 0x1;
constexpr int   kLocalProcessPowerThrottling        = 4;

using SetProcessInformationFn = BOOL(WINAPI*)(HANDLE, int, LPVOID, DWORD);
using GetDpiForWindowFn       = UINT(WINAPI*)(HWND);

UINT GetWindowDpiSafe(HWND hwnd) {
    static GetDpiForWindowFn fn = reinterpret_cast<GetDpiForWindowFn>(
        GetProcAddress(GetModuleHandleW(L"user32.dll"), "GetDpiForWindow"));
    if (fn && hwnd) {
        UINT dpi = fn(hwnd);
        if (dpi > 0) return dpi;
    }
    return 96;
}

int ScaleDpi(int val, UINT dpi) {
    return MulDiv(val, static_cast<int>(dpi), 96);
}

bool IsCurrentProcessName(PCWSTR targetExe) {
    wchar_t path[MAX_PATH] = {};
    if (!GetModuleFileNameW(nullptr, path, MAX_PATH)) return false;
    PCWSTR fileName = PathFindFileNameW(path);
    return fileName && _wcsicmp(fileName, targetExe) == 0;
}

template <typename T>
void SafeRelease(T*& ptr) {
    if (ptr) {
        ptr->Release();
        ptr = nullptr;
    }
}

// ============================================================================
// Windows 11 Mica Theme Palette (Authentic Translucent WinUI 3 Tokens)
// ============================================================================
bool IsWindowsAppsLightTheme() {
    DWORD val  = 0;
    DWORD size = sizeof(val);
    if (RegGetValueW(
            HKEY_CURRENT_USER,
            L"Software\\Microsoft\\Windows\\CurrentVersion\\Themes\\Personalize",
            L"AppsUseLightTheme",
            RRF_RT_REG_DWORD, nullptr, &val, &size) == ERROR_SUCCESS) {
        return val != 0;
    }
    return false;
}

bool ResolveIsDarkMode(ThemeMode mode) {
    if (mode == ThemeMode::Dark)  return true;
    if (mode == ThemeMode::Light) return false;
    return !IsWindowsAppsLightTheme();
}

D2D1_COLOR_F Rgba(int r, int g, int b, float a = 1.0f) {
    return D2D1_COLOR_F{r / 255.0f, g / 255.0f, b / 255.0f, a};
}

struct ThemePalette {
    bool         isDark;
    // Translucent WinUI 3 surfaces over real Windows 11 Mica backdrop
    D2D1_COLOR_F cardBg;
    D2D1_COLOR_F cardHover;
    D2D1_COLOR_F cardBorder;
    D2D1_COLOR_F navSelected;
    D2D1_COLOR_F navHover;
    D2D1_COLOR_F accent;
    D2D1_COLOR_F accentHover;
    D2D1_COLOR_F accentText;
    D2D1_COLOR_F avatarBg;
    D2D1_COLOR_F textPrimary;
    D2D1_COLOR_F textSecondary;
    D2D1_COLOR_F btnBg;
    D2D1_COLOR_F btnHover;
    D2D1_COLOR_F btnBorder;
    D2D1_COLOR_F toggleOffBg;
    D2D1_COLOR_F toggleOffHover;
    D2D1_COLOR_F toggleOffBorder;
    D2D1_COLOR_F toggleOffKnob;
    D2D1_COLOR_F toggleOnKnob;
    D2D1_COLOR_F greenStatus;

    // Modal ContentDialog & WinUI 3 TextBox tokens
    COLORREF       dlgBgRef;
    COLORREF       textPrimaryRef;
    COLORREF       accentRef;
    COLORREF       accentHoverRef;
    COLORREF       accentPressedRef;
    COLORREF       accentTextRef;
    COLORREF       btnBgRef;
    COLORREF       btnPressedRef;
    COLORREF       btnBorderRef;
    COLORREF       inputBgRef;
    COLORREF       inputFocusBgRef;
    Gdiplus::Color inputBg;
    Gdiplus::Color inputFocusBg;
    Gdiplus::Color inputBorder;
    Gdiplus::Color inputFocusBorder;
    Gdiplus::Color inputBottomIdle;
    Gdiplus::Color inputBottomFocus;
    COLORREF       chkBgRef;
    COLORREF       chkBorderRef;
};

ThemePalette GetThemePalette(bool isDark) {
    ThemePalette p{};
    p.isDark = isDark;
    if (isDark) {
        // Exact WinUI 3 Dark Mode tokens over Mica
        p.cardBg          = Rgba(255, 255, 255, 0.051f);
        p.cardHover       = Rgba(255, 255, 255, 0.082f);
        p.cardBorder      = Rgba(0, 0, 0, 0.22f);
        p.navSelected     = Rgba(255, 255, 255, 0.060f);
        p.navHover        = Rgba(255, 255, 255, 0.042f);
        p.accent          = Rgba(182, 157, 248, 1.0f);
        p.accentHover     = Rgba(196, 175, 252, 1.0f);
        p.accentText      = Rgba(18, 18, 22, 1.0f);
        p.avatarBg        = Rgba(182, 157, 248, 0.16f);
        p.textPrimary     = Rgba(255, 255, 255, 1.0f);
        p.textSecondary   = Rgba(255, 255, 255, 0.72f);
        p.btnBg           = Rgba(255, 255, 255, 0.065f);
        p.btnHover        = Rgba(255, 255, 255, 0.105f);
        p.btnBorder       = Rgba(255, 255, 255, 0.09f);
        p.toggleOffBg     = Rgba(0, 0, 0, 0.12f);
        p.toggleOffHover  = Rgba(255, 255, 255, 0.06f);
        p.toggleOffBorder = Rgba(255, 255, 255, 0.56f);
        p.toggleOffKnob   = Rgba(255, 255, 255, 0.78f);
        p.toggleOnKnob    = Rgba(18, 18, 22, 1.0f);
        p.greenStatus     = Rgba(108, 203, 95, 1.0f);

        p.dlgBgRef         = RGB(32, 32, 32);
        p.textPrimaryRef   = RGB(255, 255, 255);
        p.accentRef        = RGB(182, 157, 248);
        p.accentHoverRef   = RGB(196, 175, 252);
        p.accentPressedRef = RGB(158, 132, 232);
        p.accentTextRef    = RGB(18, 18, 22);
        p.btnBgRef         = RGB(53, 53, 53);
        p.btnPressedRef    = RGB(45, 45, 45);
        p.btnBorderRef     = RGB(68, 68, 68);
        p.inputBgRef       = RGB(45, 45, 45);
        p.inputFocusBgRef  = RGB(31, 31, 31);
        p.inputBg          = Gdiplus::Color(255, 45, 45, 45);
        p.inputFocusBg     = Gdiplus::Color(255, 31, 31, 31);
        p.inputBorder      = Gdiplus::Color(255, 64, 64, 64);
        p.inputFocusBorder = Gdiplus::Color(255, 64, 64, 68);
        p.inputBottomIdle  = Gdiplus::Color(255, 154, 154, 158);
        p.inputBottomFocus = Gdiplus::Color(255, 186, 164, 250);
        p.chkBgRef         = RGB(43, 43, 43);
        p.chkBorderRef     = RGB(154, 154, 160);
    } else {
        // Exact WinUI 3 Light Mode tokens over Mica
        p.cardBg          = Rgba(255, 255, 255, 0.70f);
        p.cardHover       = Rgba(255, 255, 255, 0.52f);
        p.cardBorder      = Rgba(0, 0, 0, 0.065f);
        p.navSelected     = Rgba(0, 0, 0, 0.045f);
        p.navHover        = Rgba(0, 0, 0, 0.032f);
        p.accent          = Rgba(107, 78, 255, 1.0f);
        p.accentHover     = Rgba(92, 63, 238, 1.0f);
        p.accentText      = Rgba(255, 255, 255, 1.0f);
        p.avatarBg        = Rgba(107, 78, 255, 0.12f);
        p.textPrimary     = Rgba(0, 0, 0, 0.90f);
        p.textSecondary   = Rgba(0, 0, 0, 0.61f);
        p.btnBg           = Rgba(255, 255, 255, 0.75f);
        p.btnHover        = Rgba(249, 249, 249, 0.55f);
        p.btnBorder       = Rgba(0, 0, 0, 0.09f);
        p.toggleOffBg     = Rgba(0, 0, 0, 0.025f);
        p.toggleOffHover  = Rgba(0, 0, 0, 0.055f);
        p.toggleOffBorder = Rgba(0, 0, 0, 0.45f);
        p.toggleOffKnob   = Rgba(0, 0, 0, 0.62f);
        p.toggleOnKnob    = Rgba(255, 255, 255, 1.0f);
        p.greenStatus     = Rgba(15, 123, 15, 1.0f);

        p.dlgBgRef         = RGB(243, 243, 243);
        p.textPrimaryRef   = RGB(26, 26, 26);
        p.accentRef        = RGB(107, 78, 255);
        p.accentHoverRef   = RGB(92, 63, 238);
        p.accentPressedRef = RGB(79, 52, 214);
        p.accentTextRef    = RGB(255, 255, 255);
        p.btnBgRef         = RGB(251, 251, 251);
        p.btnPressedRef    = RGB(238, 238, 238);
        p.btnBorderRef     = RGB(214, 214, 214);
        p.inputBgRef       = RGB(255, 255, 255);
        p.inputFocusBgRef  = RGB(255, 255, 255);
        p.inputBg          = Gdiplus::Color(255, 255, 255, 255);
        p.inputFocusBg     = Gdiplus::Color(255, 255, 255, 255);
        p.inputBorder      = Gdiplus::Color(255, 224, 224, 224);
        p.inputFocusBorder = Gdiplus::Color(255, 216, 216, 216);
        p.inputBottomIdle  = Gdiplus::Color(255, 134, 134, 134);
        p.inputBottomFocus = Gdiplus::Color(255, 107, 78, 255);
        p.chkBgRef         = RGB(255, 255, 255);
        p.chkBorderRef     = RGB(134, 134, 134);
    }
    return p;
}

void ApplyWindowMicaAndTheme(HWND hwnd, bool isDark, bool extendMicaToClient) {
    if (!hwnd) return;
    BOOL darkVal = isDark ? TRUE : FALSE;
    DwmSetWindowAttribute(hwnd, kDwmwaUseImmersiveDarkMode, &darkVal, sizeof(darkVal));
    DWORD corner = kDwmwcpRound;
    DwmSetWindowAttribute(hwnd, kDwmwaWindowCornerPreference, &corner, sizeof(corner));
    if (extendMicaToClient) {
        MARGINS margins{-1, -1, -1, -1};
        DwmExtendFrameIntoClientArea(hwnd, &margins);
        DWORD backdrop = kDwmsbtMainWindow;
        DwmSetWindowAttribute(hwnd, kDwmwaSystemBackdropType, &backdrop, sizeof(backdrop));
    }
}

// ============================================================================
// IPC Helpers
// ============================================================================
HANDLE              g_ipcMapHandle = nullptr;
SharedManagerState* g_ipcView      = nullptr;

bool EnsureIpcMapping() {
    if (g_ipcView) return true;
    g_ipcMapHandle = CreateFileMappingW(
        INVALID_HANDLE_VALUE, nullptr, PAGE_READWRITE, 0,
        sizeof(SharedManagerState), kIpcMappingName);
    if (!g_ipcMapHandle) return false;
    g_ipcView = static_cast<SharedManagerState*>(
        MapViewOfFile(g_ipcMapHandle, FILE_MAP_ALL_ACCESS, 0, 0, sizeof(SharedManagerState)));
    if (!g_ipcView) {
        CloseHandle(g_ipcMapHandle);
        g_ipcMapHandle = nullptr;
        return false;
    }
    return true;
}

void CloseIpcMapping() {
    if (g_ipcView) {
        UnmapViewOfFile(g_ipcView);
        g_ipcView = nullptr;
    }
    if (g_ipcMapHandle) {
        CloseHandle(g_ipcMapHandle);
        g_ipcMapHandle = nullptr;
    }
}

SharedManagerState ReadSharedState() {
    SharedManagerState st{};
    if (EnsureIpcMapping() && g_ipcView) {
        st = *g_ipcView;
    }
    return st;
}

// ============================================================================
// Data Models & Global Manager State
// ============================================================================
struct ProcessProfile {
    std::wstring              id;
    std::wstring              name;
    std::wstring              workingDir;
    std::vector<std::wstring> commands;
    int                       localhostPort   = 8501;
    int          ramLimitMb      = 0;
    bool         autoStart       = true;
    bool         ecoMode         = false;
    bool         openBrowser     = true;

    HANDLE       hJob            = nullptr;
    DWORD        rootPid         = 0;
    bool         running         = false;
    bool         browserOpened   = false;
    double       ramMb           = 0.0;
    int          processCount    = 0;
    std::wstring statusText      = L"Đã dừng";
};

struct AppConfig {
    bool         demoModeEnabled       = false;
    ThemeMode    themeMode             = ThemeMode::System;
    HotkeyPreset hotkeyPreset          = HotkeyPreset::AltM;
    int          bootDelaySeconds      = 5;
    bool         autoTrimRam           = true;
    int          trimIntervalSeconds   = 60;
    bool         autoOpenBrowser       = true;
    bool         stopProcessesOnUnload = true;
    bool         taskbarBadgeEnabled   = true;
    std::wstring taskbarBadgePosition  = L"tray_before_clock";
    int          taskbarLeftOffset     = 12;
};

std::mutex                  g_stateMutex;
AppConfig                   g_config;
std::vector<ProcessProfile> g_profiles;

bool                        g_isExplorerProcess   = false;
bool                        g_isManagerOwner      = false;
HANDLE                      g_managerOwnerMutex   = nullptr;
std::thread                 g_workerThread;
std::thread                 g_fallbackWatcher;
std::atomic<bool>           g_shuttingDown{false};
std::atomic<HWND>           g_msgHwnd{nullptr};
std::atomic<HWND>           g_uiHwnd{nullptr};
std::atomic<HWND>           g_logHwnd{nullptr};
std::atomic<bool>           g_bootAutoStartDone{false};

NOTIFYICONDATAW             g_nid{};
bool                        g_trayAdded    = false;
ULONG_PTR                   g_gdiplusToken = 0;

ThemeMode ParseThemeMode(const std::wstring& s) {
    if (s == L"dark")  return ThemeMode::Dark;
    if (s == L"light") return ThemeMode::Light;
    return ThemeMode::System;
}

std::wstring ThemeModeToString(ThemeMode m) {
    if (m == ThemeMode::Dark)  return L"dark";
    if (m == ThemeMode::Light) return L"light";
    return L"system";
}

void PublishSharedStateLocked() {
    if (!EnsureIpcMapping() || !g_ipcView) return;
    LONG running = 0;
    LONG itemIdx = 0;
    double totalRam = 0.0;
    for (const auto& p : g_profiles) {
        if (p.running) {
            running++;
            totalRam += p.ramMb;
            if (itemIdx < kMaxSharedRunningItems) {
                auto& dst = g_ipcView->items[itemIdx];
                wcsncpy(dst.name, p.name.c_str(), 95);
                dst.name[95] = L'\0';
                dst.ramMb    = p.ramMb;
                dst.port     = p.localhostPort;
                itemIdx++;
            }
        }
    }
    g_ipcView->version         = 2;
    g_ipcView->managerPid      = GetCurrentProcessId();
    g_ipcView->managerMsgHwnd  = reinterpret_cast<UINT64>(g_msgHwnd.load());
    g_ipcView->runningCount    = running;
    g_ipcView->totalCount      = static_cast<LONG>(g_profiles.size());
    g_ipcView->totalRamMb      = totalRam;
    g_ipcView->demoModeEnabled = g_config.demoModeEnabled ? 1 : 0;
    g_ipcView->itemCount       = itemIdx;
}

// ============================================================================
// Config Persistence (%APPDATA%\WindhawkStartupManager\config.ini)
// ============================================================================
std::wstring GetConfigFilePath() {
    wchar_t appData[MAX_PATH] = {};
    if (SUCCEEDED(SHGetFolderPathW(nullptr, CSIDL_APPDATA, nullptr, 0, appData))) {
        std::wstring dir = std::wstring(appData) + L"\\WindhawkStartupManager";
        CreateDirectoryW(dir.c_str(), nullptr);
        return dir + L"\\config.ini";
    }
    return L"C:\\WindhawkStartupManager.ini";
}

std::wstring ReadIniStr(const std::wstring& path, const wchar_t* sec, const wchar_t* key, const wchar_t* def) {
    wchar_t buf[2048] = {};
    GetPrivateProfileStringW(sec, key, def, buf, 2048, path.c_str());
    return buf;
}

int ReadIniInt(const std::wstring& path, const wchar_t* sec, const wchar_t* key, int def) {
    return static_cast<int>(GetPrivateProfileIntW(sec, key, def, path.c_str()));
}

void WriteIniStr(const std::wstring& path, const wchar_t* sec, const wchar_t* key, const std::wstring& val) {
    WritePrivateProfileStringW(sec, key, val.c_str(), path.c_str());
}

void WriteIniInt(const std::wstring& path, const wchar_t* sec, const wchar_t* key, int val) {
    WritePrivateProfileStringW(sec, key, std::to_wstring(val).c_str(), path.c_str());
}

void SaveConfigLocked() {
    std::wstring path = GetConfigFilePath();
    WriteIniInt(path, L"General", L"DemoModeEnabled", g_config.demoModeEnabled ? 1 : 0);
    WriteIniStr(path, L"General", L"ThemeMode", ThemeModeToString(g_config.themeMode));
    WriteIniStr(path, L"General", L"HotkeyPreset", GetHotkeySpec(g_config.hotkeyPreset).id);
    WriteIniInt(path, L"General", L"BootDelaySeconds", g_config.bootDelaySeconds);
    WriteIniInt(path, L"General", L"AutoTrimRam", g_config.autoTrimRam ? 1 : 0);
    WriteIniInt(path, L"General", L"TrimIntervalSeconds", g_config.trimIntervalSeconds);
    WriteIniInt(path, L"General", L"AutoOpenBrowser", g_config.autoOpenBrowser ? 1 : 0);
    WriteIniInt(path, L"General", L"StopProcessesOnUnload", g_config.stopProcessesOnUnload ? 1 : 0);
    WriteIniInt(path, L"General", L"ProfileCount", static_cast<int>(g_profiles.size()));

    for (size_t i = 0; i < g_profiles.size(); ++i) {
        std::wstring sec = L"Profile_" + std::to_wstring(i);
        const auto& p = g_profiles[i];
        WriteIniStr(path, sec.c_str(), L"Id", p.id);
        WriteIniStr(path, sec.c_str(), L"Name", p.name);
        WriteIniStr(path, sec.c_str(), L"WorkingDir", p.workingDir);
        WriteIniInt(path, sec.c_str(), L"CommandCount", static_cast<int>(p.commands.size()));
        for (size_t c = 0; c < p.commands.size(); ++c) {
            std::wstring key = L"Command_" + std::to_wstring(c);
            WriteIniStr(path, sec.c_str(), key.c_str(), p.commands[c]);
        }
        WriteIniInt(path, sec.c_str(), L"LocalhostPort", p.localhostPort);
        WriteIniInt(path, sec.c_str(), L"RamLimitMb", p.ramLimitMb);
        WriteIniInt(path, sec.c_str(), L"AutoStart", p.autoStart ? 1 : 0);
        WriteIniInt(path, sec.c_str(), L"EcoMode", p.ecoMode ? 1 : 0);
        WriteIniInt(path, sec.c_str(), L"OpenBrowser", p.openBrowser ? 1 : 0);
    }
    PublishSharedStateLocked();
}

void LoadWindhawkSettingsOnly(AppConfig& cfg) {
    cfg.demoModeEnabled       = Wh_GetIntSetting(L"demoModeDefault") != 0;
    cfg.themeMode             = ParseThemeMode(WindhawkUtils::StringSetting::make(L"themeMode").get());
    cfg.hotkeyPreset          = ParseHotkeyPreset(WindhawkUtils::StringSetting::make(L"hotkeyPreset").get());
    cfg.bootDelaySeconds      = max(0, Wh_GetIntSetting(L"bootDelaySeconds"));
    cfg.autoTrimRam           = Wh_GetIntSetting(L"autoTrimRam") != 0;
    cfg.trimIntervalSeconds   = max(15, Wh_GetIntSetting(L"trimIntervalSeconds"));
    cfg.autoOpenBrowser       = Wh_GetIntSetting(L"autoOpenBrowser") != 0;
    cfg.stopProcessesOnUnload = Wh_GetIntSetting(L"stopProcessesOnUnload") != 0;
    cfg.taskbarBadgeEnabled   = Wh_GetIntSetting(L"taskbarBadge.enabled") != 0;
    cfg.taskbarBadgePosition  = WindhawkUtils::StringSetting::make(L"taskbarBadge.position").get();
    if (cfg.taskbarBadgePosition != L"tray_left" &&
        cfg.taskbarBadgePosition != L"tray_before_clock" &&
        cfg.taskbarBadgePosition != L"tray_after_clock" &&
        cfg.taskbarBadgePosition != L"tray_right" &&
        cfg.taskbarBadgePosition != L"root_left") {
        cfg.taskbarBadgePosition = L"tray_before_clock";
    }
    cfg.taskbarLeftOffset = max(0, min(2500, Wh_GetIntSetting(L"taskbarBadge.leftOffset")));
}

void LoadConfigLocked() {
    LoadWindhawkSettingsOnly(g_config);
    std::wstring path = GetConfigFilePath();
    DWORD attrs = GetFileAttributesW(path.c_str());

    if (attrs == INVALID_FILE_ATTRIBUTES) {
        g_profiles.clear();
        ProcessProfile sample;
        sample.id            = L"sample-service";
        sample.name          = L"Dịch vụ nền mẫu (Local Server)";
        sample.workingDir    = L"";
        sample.commands      = { L"" };
        sample.localhostPort = 0;
        sample.ramLimitMb    = 0;
        sample.autoStart     = false;
        sample.ecoMode       = false;
        sample.openBrowser   = false;
        g_profiles.push_back(sample);
        SaveConfigLocked();
        return;
    }

    g_config.demoModeEnabled       = ReadIniInt(path, L"General", L"DemoModeEnabled", g_config.demoModeEnabled ? 1 : 0) != 0;
    g_config.themeMode             = ParseThemeMode(ReadIniStr(path, L"General", L"ThemeMode", ThemeModeToString(g_config.themeMode).c_str()));
    g_config.hotkeyPreset          = ParseHotkeyPreset(ReadIniStr(path, L"General", L"HotkeyPreset", GetHotkeySpec(g_config.hotkeyPreset).id));
    g_config.bootDelaySeconds      = max(0, ReadIniInt(path, L"General", L"BootDelaySeconds", g_config.bootDelaySeconds));
    g_config.autoTrimRam           = ReadIniInt(path, L"General", L"AutoTrimRam", g_config.autoTrimRam ? 1 : 0) != 0;
    g_config.trimIntervalSeconds   = max(15, ReadIniInt(path, L"General", L"TrimIntervalSeconds", g_config.trimIntervalSeconds));
    g_config.autoOpenBrowser       = ReadIniInt(path, L"General", L"AutoOpenBrowser", g_config.autoOpenBrowser ? 1 : 0) != 0;
    g_config.stopProcessesOnUnload = ReadIniInt(path, L"General", L"StopProcessesOnUnload", g_config.stopProcessesOnUnload ? 1 : 0) != 0;

    int count = ReadIniInt(path, L"General", L"ProfileCount", 0);
    g_profiles.clear();
    for (int i = 0; i < count; ++i) {
        std::wstring sec = L"Profile_" + std::to_wstring(i);
        ProcessProfile p;
        p.id            = ReadIniStr(path, sec.c_str(), L"Id", (L"prof-" + std::to_wstring(i)).c_str());
        p.name          = ReadIniStr(path, sec.c_str(), L"Name", L"Tiến trình mới");
        p.workingDir    = ReadIniStr(path, sec.c_str(), L"WorkingDir", L"");
        int cmdCount    = ReadIniInt(path, sec.c_str(), L"CommandCount", 0);
        p.commands.clear();
        if (cmdCount > 0) {
            int clamped = min(cmdCount, kMaxProfileCommands);
            for (int c = 0; c < clamped; ++c) {
                std::wstring key = L"Command_" + std::to_wstring(c);
                std::wstring val = ReadIniStr(path, sec.c_str(), key.c_str(), L"");
                if (!val.empty()) p.commands.push_back(val);
            }
        } else {
            // Tương thích ngược từ cấu hình cũ (Executable + Arguments)
            std::wstring oldExe  = ReadIniStr(path, sec.c_str(), L"Executable", L"");
            std::wstring oldArgs = ReadIniStr(path, sec.c_str(), L"Arguments", L"");
            if (!oldExe.empty() || !oldArgs.empty()) {
                std::wstring merged = oldExe;
                if (!oldArgs.empty()) {
                    if (!merged.empty()) merged += L" ";
                    merged += oldArgs;
                }
                p.commands.push_back(merged);
            }
        }
        if (p.commands.empty()) p.commands.push_back(L"");
        p.localhostPort = ReadIniInt(path, sec.c_str(), L"LocalhostPort", 0);
        p.ramLimitMb    = ReadIniInt(path, sec.c_str(), L"RamLimitMb", 0);
        p.autoStart     = ReadIniInt(path, sec.c_str(), L"AutoStart", 1) != 0;
        p.ecoMode       = ReadIniInt(path, sec.c_str(), L"EcoMode", 0) != 0;
        p.openBrowser   = ReadIniInt(path, sec.c_str(), L"OpenBrowser", 1) != 0;
        g_profiles.push_back(std::move(p));
    }
    PublishSharedStateLocked();
}

// ============================================================================
// Process & RAM Optimization Engine (Job Objects + Working Set Trim + EcoQoS)
// ============================================================================
void ApplyEcoModeToProcess(HANDLE hProcess, bool enableEco) {
    static SetProcessInformationFn fn = reinterpret_cast<SetProcessInformationFn>(
        GetProcAddress(GetModuleHandleW(L"kernel32.dll"), "SetProcessInformation"));

    if (enableEco) {
        SetPriorityClass(hProcess, BELOW_NORMAL_PRIORITY_CLASS);
        if (fn) {
            LocalProcessPowerThrottlingState state{};
            state.Version     = kLocalPowerThrottlingCurrentVersion;
            state.ControlMask = kLocalPowerThrottlingExecutionSpeed;
            state.StateMask   = kLocalPowerThrottlingExecutionSpeed;
            fn(hProcess, kLocalProcessPowerThrottling, &state, sizeof(state));
        }
    } else {
        SetPriorityClass(hProcess, NORMAL_PRIORITY_CLASS);
        if (fn) {
            LocalProcessPowerThrottlingState state{};
            state.Version     = kLocalPowerThrottlingCurrentVersion;
            state.ControlMask = kLocalPowerThrottlingExecutionSpeed;
            state.StateMask   = 0;
            fn(hProcess, kLocalProcessPowerThrottling, &state, sizeof(state));
        }
    }
}

std::vector<DWORD> GetJobProcessIds(HANDLE hJob) {
    std::vector<DWORD> pids;
    if (!hJob) return pids;

    constexpr size_t kBufSize = sizeof(JOBOBJECT_BASIC_PROCESS_ID_LIST) + sizeof(ULONG_PTR) * 64;
    std::vector<BYTE> buffer(kBufSize, 0);
    DWORD retLen = 0;
    if (QueryInformationJobObject(hJob, JobObjectBasicProcessIdList, buffer.data(), static_cast<DWORD>(buffer.size()), &retLen)) {
        auto* list = reinterpret_cast<JOBOBJECT_BASIC_PROCESS_ID_LIST*>(buffer.data());
        for (DWORD i = 0; i < list->NumberOfProcessIdsInList; ++i) {
            pids.push_back(static_cast<DWORD>(list->ProcessIdList[i]));
        }
    }
    return pids;
}

void TrimProfileRam(ProcessProfile& p) {
    if (!p.hJob || !p.running) return;
    auto pids = GetJobProcessIds(p.hJob);
    for (DWORD pid : pids) {
        HANDLE hProc = OpenProcess(PROCESS_SET_QUOTA | PROCESS_QUERY_LIMITED_INFORMATION, FALSE, pid);
        if (hProc) {
            SetProcessWorkingSetSizeEx(hProc, static_cast<SIZE_T>(-1), static_cast<SIZE_T>(-1), 0);
            CloseHandle(hProc);
        }
    }
}

struct LocalMibTcpRow {
    DWORD dwState;
    DWORD dwLocalAddr;
    DWORD dwLocalPort;
    DWORD dwRemoteAddr;
    DWORD dwRemotePort;
};

struct LocalMibTcpTable {
    DWORD          dwNumEntries;
    LocalMibTcpRow table[1];
};

using GetTcpTableFn = ULONG(WINAPI*)(LocalMibTcpTable*, PULONG, BOOL);

bool CheckLocalhostPortOpen(int port) {
    if (port <= 0 || port > 65535) return false;
    static HMODULE hIphlpapi = LoadLibraryW(L"iphlpapi.dll");
    static GetTcpTableFn fnGetTcpTable = hIphlpapi
        ? reinterpret_cast<GetTcpTableFn>(GetProcAddress(hIphlpapi, "GetTcpTable"))
        : nullptr;
    if (!fnGetTcpTable) return false;

    ULONG size = 0;
    if (fnGetTcpTable(nullptr, &size, FALSE) != ERROR_INSUFFICIENT_BUFFER || size == 0) {
        return false;
    }

    std::vector<BYTE> buf(size, 0);
    auto* table = reinterpret_cast<LocalMibTcpTable*>(buf.data());
    if (fnGetTcpTable(table, &size, FALSE) != NO_ERROR) {
        return false;
    }

    constexpr DWORD kMibTcpStateListen = 2;
    for (DWORD i = 0; i < table->dwNumEntries; ++i) {
        const auto& row = table->table[i];
        if (row.dwState == kMibTcpStateListen) {
            DWORD localPort = ((row.dwLocalPort & 0xFFu) << 8) | ((row.dwLocalPort >> 8) & 0xFFu);
            if (localPort == static_cast<DWORD>(port)) {
                return true;
            }
        }
    }
    return false;
}

void OpenLocalhostUrl(int port) {
    if (port <= 0) return;
    std::wstring url = L"http://localhost:" + std::to_wstring(port);
    ShellExecuteW(nullptr, L"open", url.c_str(), nullptr, nullptr, SW_SHOWNORMAL);
}

std::wstring ResolveExecutablePath(const std::wstring& workDir, const std::wstring& exe) {
    if (exe.empty()) return L"";
    if (!PathIsRelativeW(exe.c_str())) return exe;
    if (!workDir.empty()) {
        std::wstring combined = workDir;
        if (combined.back() != L'\\' && combined.back() != L'/') combined += L'\\';
        combined += exe;
        if (GetFileAttributesW(combined.c_str()) != INVALID_FILE_ATTRIBUTES) {
            return combined;
        }
    }
    return exe;
}

struct ProfileLogEntry {
    std::wstring text;
    uint64_t     version = 0;
};

constexpr size_t kMaxProfileLogChars = 48000;
std::mutex g_logMutex;
std::unordered_map<std::wstring, ProfileLogEntry> g_profileLogs;

std::wstring NormalizeLogNewlines(const std::wstring& in) {
    std::wstring out;
    out.reserve(in.size() + 32);
    for (size_t i = 0; i < in.size(); ++i) {
        if (in[i] == L'\n' && (i == 0 || in[i - 1] != L'\r')) {
            out += L"\r\n";
        } else {
            out.push_back(in[i]);
        }
    }
    return out;
}

void AppendProfileLogText(const std::wstring& profileId, const std::wstring& chunk) {
    if (chunk.empty()) return;
    std::wstring normalized = NormalizeLogNewlines(chunk);
    std::lock_guard<std::mutex> lock(g_logMutex);
    auto& entry = g_profileLogs[profileId];
    entry.text += normalized;
    if (entry.text.size() > kMaxProfileLogChars) {
        size_t cut = entry.text.size() - kMaxProfileLogChars;
        size_t nl  = entry.text.find(L'\n', cut);
        if (nl != std::wstring::npos && nl + 1 < entry.text.size()) cut = nl + 1;
        entry.text.erase(0, cut);
    }
    entry.version++;
}

void ResetProfileLog(const std::wstring& profileId, const std::wstring& header) {
    std::lock_guard<std::mutex> lock(g_logMutex);
    auto& entry   = g_profileLogs[profileId];
    entry.text    = NormalizeLogNewlines(header);
    entry.version++;
}

void ClearProfileLog(const std::wstring& profileId) {
    std::lock_guard<std::mutex> lock(g_logMutex);
    auto& entry = g_profileLogs[profileId];
    entry.text.clear();
    entry.version++;
}

std::pair<std::wstring, uint64_t> GetProfileLogSnapshot(const std::wstring& profileId) {
    std::lock_guard<std::mutex> lock(g_logMutex);
    auto it = g_profileLogs.find(profileId);
    if (it == g_profileLogs.end()) return {L"", 0};
    return {it->second.text, it->second.version};
}

std::wstring BytesToWideLog(const char* data, int len) {
    if (!data || len <= 0) return L"";
    int wlen = MultiByteToWideChar(CP_UTF8, MB_ERR_INVALID_CHARS, data, len, nullptr, 0);
    UINT cp  = CP_UTF8;
    if (wlen <= 0) {
        cp   = CP_ACP;
        wlen = MultiByteToWideChar(CP_ACP, 0, data, len, nullptr, 0);
    }
    if (wlen <= 0) return L"";
    std::wstring out(static_cast<size_t>(wlen), L'\0');
    MultiByteToWideChar(cp, 0, data, len, out.data(), wlen);
    return out;
}

// Giữ nguyên môi trường hệ thống tự nhiên (không tự động chèn venv vào PATH);
// chỉ đặt PYTHONUNBUFFERED / PYTHONIOENCODING để log xuất ra tức thì và không lỗi dấu UTF-8.
std::vector<wchar_t> BuildProcessEnvironmentBlock() {
    std::vector<wchar_t> result;

    LPWCH envStrings = GetEnvironmentStringsW();
    if (!envStrings) return result;

    const wchar_t* cur = envStrings;
    bool hasUnbuf      = false;
    bool hasIoEnc      = false;
    while (*cur) {
        std::wstring entry(cur);
        size_t len = entry.size() + 1;
        if (_wcsnicmp(entry.c_str(), L"PYTHONUNBUFFERED=", 17) == 0) hasUnbuf = true;
        if (_wcsnicmp(entry.c_str(), L"PYTHONIOENCODING=", 17) == 0) hasIoEnc = true;
        result.insert(result.end(), entry.begin(), entry.end());
        result.push_back(L'\0');
        cur += len;
    }
    FreeEnvironmentStringsW(envStrings);

    if (!hasUnbuf) {
        std::wstring s = L"PYTHONUNBUFFERED=1";
        result.insert(result.end(), s.begin(), s.end());
        result.push_back(L'\0');
    }
    if (!hasIoEnc) {
        std::wstring s = L"PYTHONIOENCODING=utf-8";
        result.insert(result.end(), s.begin(), s.end());
        result.push_back(L'\0');
    }
    result.push_back(L'\0');
    return result;
}

std::wstring TrimWhitespace(const std::wstring& s) {
    size_t b = 0;
    while (b < s.size() && (s[b] == L' ' || s[b] == L'\t' || s[b] == L'\r' || s[b] == L'\n')) ++b;
    size_t e = s.size();
    while (e > b && (s[e - 1] == L' ' || s[e - 1] == L'\t' || s[e - 1] == L'\r' || s[e - 1] == L'\n')) --e;
    return s.substr(b, e - b);
}

std::string WideToUtf8(const std::wstring& w) {
    if (w.empty()) return {};
    int len = WideCharToMultiByte(CP_UTF8, 0, w.c_str(), static_cast<int>(w.size()), nullptr, 0, nullptr, nullptr);
    if (len <= 0) return {};
    std::string out(static_cast<size_t>(len), '\0');
    WideCharToMultiByte(CP_UTF8, 0, w.c_str(), static_cast<int>(w.size()), out.data(), len, nullptr, nullptr);
    return out;
}

std::wstring EscapeBatchEchoText(const std::wstring& s) {
    std::wstring out;
    out.reserve(s.size() + 16);
    for (wchar_t ch : s) {
        if (ch == L'^' || ch == L'&' || ch == L'|' || ch == L'<' || ch == L'>') {
            out.push_back(L'^');
            out.push_back(ch);
        } else if (ch == L'%') {
            out += L"%%";
        } else {
            out.push_back(ch);
        }
    }
    return out;
}

bool EndsWithNoCase(const std::wstring& s, const wchar_t* suffix) {
    size_t slen = wcslen(suffix);
    if (s.size() < slen) return false;
    return _wcsicmp(s.c_str() + (s.size() - slen), suffix) == 0;
}

std::wstring FormatBatchCommandLine(const std::wstring& rawCmd, const std::wstring& workDir) {
    std::wstring cmd = TrimWhitespace(rawCmd);
    if (cmd.empty()) return cmd;

    // Nếu lệnh đã có toán tử shell hoặc lệnh nội bộ cmd thì giữ nguyên
    if (cmd.find(L"&&") != std::wstring::npos ||
        cmd.find(L"||") != std::wstring::npos ||
        cmd.find(L'|')  != std::wstring::npos ||
        cmd.find(L'>')  != std::wstring::npos ||
        cmd.find(L'<')  != std::wstring::npos ||
        cmd[0] == L'@') {
        return cmd;
    }

    // Lấy token đầu tiên (hỗ trợ cả dấu ngoặc kép)
    std::wstring firstTok;
    if (cmd[0] == L'\"') {
        size_t q = cmd.find(L'\"', 1);
        firstTok = (q != std::wstring::npos) ? cmd.substr(1, q - 1) : cmd.substr(1);
    } else {
        size_t sp = cmd.find_first_of(L" \t");
        firstTok = (sp != std::wstring::npos) ? cmd.substr(0, sp) : cmd;
    }

    const wchar_t* builtins[] = {
        L"call", L"start", L"set", L"cd", L"chdir", L"if", L"for",
        L"echo", L"rem", L"pushd", L"popd", L"title", L"chcp", L"cls"
    };
    for (const wchar_t* b : builtins) {
        if (_wcsicmp(firstTok.c_str(), b) == 0) return cmd;
    }

    bool needCall = EndsWithNoCase(firstTok, L".bat") ||
                    EndsWithNoCase(firstTok, L".cmd") ||
                    _wcsicmp(firstTok.c_str(), L"conda") == 0 ||
                    _wcsicmp(firstTok.c_str(), L"npm") == 0 ||
                    _wcsicmp(firstTok.c_str(), L"npx") == 0 ||
                    _wcsicmp(firstTok.c_str(), L"yarn") == 0 ||
                    _wcsicmp(firstTok.c_str(), L"pnpm") == 0;

    if (!needCall && !workDir.empty()) {
        std::wstring base = workDir;
        if (base.back() != L'\\' && base.back() != L'/') base += L'\\';
        std::wstring candBat = base + firstTok + L".bat";
        std::wstring candCmd = base + firstTok + L".cmd";
        if (GetFileAttributesW(candBat.c_str()) != INVALID_FILE_ATTRIBUTES ||
            GetFileAttributesW(candCmd.c_str()) != INVALID_FILE_ATTRIBUTES) {
            needCall = true;
        }
    }

    return needCall ? (L"call " + cmd) : cmd;
}

bool ContainsNoCase(const std::wstring& haystack, const wchar_t* needle) {
    std::wstring h = haystack;
    std::wstring n = needle;
    std::transform(h.begin(), h.end(), h.begin(), ::towlower);
    std::transform(n.begin(), n.end(), n.begin(), ::towlower);
    return h.find(n) != std::wstring::npos;
}

bool ShouldUsePowerShellRunner(const std::vector<std::wstring>& activeCmds) {
    for (const auto& c : activeCmds) {
        if (ContainsNoCase(c, L".ps1") ||
            ContainsNoCase(c, L"$env:") ||
            ContainsNoCase(c, L"Set-Location") ||
            ContainsNoCase(c, L"Import-Module")) {
            return true;
        }
    }
    return false;
}

std::wstring EscapePowerShellSingleQuoted(const std::wstring& s) {
    std::wstring out;
    out.reserve(s.size() + 8);
    for (wchar_t ch : s) {
        if (ch == L'\'') out += L"''";
        else out.push_back(ch);
    }
    return out;
}

std::wstring FormatPowerShellCommandLine(const std::wstring& rawCmd) {
    std::wstring cmd = TrimWhitespace(rawCmd);
    if (cmd.empty()) return cmd;

    // Nếu người dùng đã tự viết dot-source (. ...) hoặc call operator (& ...) thì giữ nguyên
    if ((cmd.size() >= 2 && cmd[0] == L'.' && (cmd[1] == L' ' || cmd[1] == L'\t')) ||
        (cmd.size() >= 2 && cmd[0] == L'&' && (cmd[1] == L' ' || cmd[1] == L'\t'))) {
        return cmd;
    }

    // Lấy token đầu tiên để kiểm tra có phải tệp .ps1 không (dot-source để giữ môi trường cho lệnh tiếp theo)
    std::wstring firstTok;
    if (cmd[0] == L'\"' || cmd[0] == L'\'') {
        wchar_t qChar = cmd[0];
        size_t q = cmd.find(qChar, 1);
        firstTok = (q != std::wstring::npos) ? cmd.substr(1, q - 1) : cmd.substr(1);
    } else {
        size_t sp = cmd.find_first_of(L" \t");
        firstTok = (sp != std::wstring::npos) ? cmd.substr(0, sp) : cmd;
    }

    if (EndsWithNoCase(firstTok, L".ps1")) {
        bool hasPrefix = (cmd[0] == L'\"' || cmd[0] == L'\'' ||
                          (cmd.size() >= 2 && cmd[1] == L':') ||
                          cmd.rfind(L".\\", 0) == 0 ||
                          cmd.rfind(L"./", 0) == 0 ||
                          cmd[0] == L'\\' || cmd[0] == L'/');
        return hasPrefix ? (L". " + cmd) : (L". .\\" + cmd);
    }
    return cmd;
}

std::wstring SanitizeProfileTempId(const std::wstring& id) {
    std::wstring safeId;
    for (wchar_t ch : id) {
        if ((ch >= L'a' && ch <= L'z') || (ch >= L'A' && ch <= L'Z') || (ch >= L'0' && ch <= L'9') || ch == L'_' || ch == L'-') {
            safeId.push_back(ch);
        } else {
            safeId.push_back(L'_');
        }
    }
    return safeId.empty() ? L"proc" : safeId;
}

bool WriteSequentialRunnerScript(const ProcessProfile& p, const std::vector<std::wstring>& activeCmds,
                                 bool usePowerShell, std::wstring& outScriptPath) {
    wchar_t tempDir[MAX_PATH] = {};
    DWORD n = GetTempPathW(MAX_PATH, tempDir);
    if (n == 0 || n >= MAX_PATH) return false;

    std::wstring safeId = SanitizeProfileTempId(p.id);
    std::string payload;

    if (usePowerShell) {
        outScriptPath = std::wstring(tempDir) + L"wh_spm_" + safeId + L".ps1";
        std::wstring script =
            L"[Console]::OutputEncoding = [System.Text.Encoding]::UTF8\r\n"
            L"$OutputEncoding = [System.Text.Encoding]::UTF8\r\n";
        for (size_t i = 0; i < activeCmds.size(); ++i) {
            if (activeCmds.size() > 1) {
                wchar_t stepPrefix[96];
                swprintf(stepPrefix, 96, L"Write-Output '[Startup Manager] Buoc %zu/%zu: ", i + 1, activeCmds.size());
                script += stepPrefix + EscapePowerShellSingleQuoted(activeCmds[i]) + L"'\r\n";
            }
            script += FormatPowerShellCommandLine(activeCmds[i]) + L"\r\n";
        }
        // UTF-8 BOM để Windows PowerShell 5.1 đọc đúng đường dẫn/tiếng Việt
        payload = "\xEF\xBB\xBF" + WideToUtf8(script);
    } else {
        outScriptPath = std::wstring(tempDir) + L"wh_spm_" + safeId + L".cmd";
        std::wstring script = L"@echo off\r\nchcp 65001 >nul\r\n";
        for (size_t i = 0; i < activeCmds.size(); ++i) {
            if (activeCmds.size() > 1) {
                wchar_t stepPrefix[96];
                swprintf(stepPrefix, 96, L"echo [Startup Manager] Buoc %zu/%zu: ", i + 1, activeCmds.size());
                script += stepPrefix + EscapeBatchEchoText(activeCmds[i]) + L"\r\n";
            }
            script += FormatBatchCommandLine(activeCmds[i], p.workingDir) + L"\r\n";
        }
        payload = WideToUtf8(script);
    }

    HANDLE hFile = CreateFileW(outScriptPath.c_str(), GENERIC_WRITE, FILE_SHARE_READ, nullptr,
                               CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, nullptr);
    if (hFile == INVALID_HANDLE_VALUE) return false;

    DWORD written = 0;
    BOOL ok = WriteFile(hFile, payload.data(), static_cast<DWORD>(payload.size()), &written, nullptr);
    CloseHandle(hFile);
    return ok != FALSE;
}

bool StartProfileLocked(ProcessProfile& p) {
    if (p.running && p.hJob) return true;

    std::vector<std::wstring> activeCmds;
    for (const auto& c : p.commands) {
        std::wstring trimmed = TrimWhitespace(c);
        if (!trimmed.empty()) activeCmds.push_back(trimmed);
    }

    if (activeCmds.empty()) {
        p.statusText = L"Lỗi: Chưa nhập lệnh thực thi";
        ResetProfileLog(p.id, L"[Startup Manager] Lỗi: Chưa nhập lệnh thực thi nào.\n");
        return false;
    }

    bool usePowerShell = ShouldUsePowerShellRunner(activeCmds);
    std::wstring scriptPath;
    if (!WriteSequentialRunnerScript(p, activeCmds, usePowerShell, scriptPath)) {
        p.statusText = L"Lỗi: Không tạo được kịch bản tạm";
        ResetProfileLog(p.id, L"[Startup Manager] Lỗi: Không thể ghi tệp kịch bản tạm trong thư mục TEMP.\n");
        return false;
    }

    HANDLE hJob = CreateJobObjectW(nullptr, nullptr);
    if (!hJob) {
        p.statusText = L"Lỗi: Không tạo được Job Object";
        ResetProfileLog(p.id, L"[Startup Manager] Lỗi: Không tạo được Job Object.\n");
        return false;
    }

    JOBOBJECT_EXTENDED_LIMIT_INFORMATION jeli{};
    jeli.BasicLimitInformation.LimitFlags = JOB_OBJECT_LIMIT_KILL_ON_JOB_CLOSE;
    if (p.ramLimitMb > 0) {
        jeli.BasicLimitInformation.LimitFlags |= JOB_OBJECT_LIMIT_JOB_MEMORY;
        jeli.JobMemoryLimit = static_cast<SIZE_T>(p.ramLimitMb) * 1024ULL * 1024ULL;
    }
    SetInformationJobObject(hJob, JobObjectExtendedLimitInformation, &jeli, sizeof(jeli));

    std::wstring cmdLine;
    if (usePowerShell) {
        cmdLine = L"powershell.exe -NoLogo -NoProfile -ExecutionPolicy Bypass -File \"" + scriptPath + L"\"";
    } else {
        wchar_t comSpec[MAX_PATH] = {};
        if (GetEnvironmentVariableW(L"ComSpec", comSpec, MAX_PATH) == 0) {
            wcscpy(comSpec, L"C:\\Windows\\System32\\cmd.exe");
        }
        cmdLine = L"\"" + std::wstring(comSpec) + L"\" /d /c \"\"" + scriptPath + L"\"\"";
    }

    SYSTEMTIME st{};
    GetLocalTime(&st);
    wchar_t hdrBuf[256];
    swprintf(hdrBuf, 256, L"[%02d:%02d:%02d] Khởi chạy kịch bản: %s (%zu lệnh)\n",
             st.wHour, st.wMinute, st.wSecond, p.name.c_str(), activeCmds.size());
    std::wstring logHeader = hdrBuf;
    logHeader += L"Thư mục: " + (p.workingDir.empty() ? L"(mặc định)" : p.workingDir) + L"\n";
    for (size_t i = 0; i < activeCmds.size(); ++i) {
        logHeader += L"Lệnh " + std::to_wstring(i + 1) + L":  " + activeCmds[i] + L"\n";
    }
    logHeader += L"------------------------------------------------------------\n";
    ResetProfileLog(p.id, logHeader);

    // Create anonymous pipe to capture stdout + stderr in real time
    SECURITY_ATTRIBUTES sa{};
    sa.nLength              = sizeof(sa);
    sa.bInheritHandle       = TRUE;
    sa.lpSecurityDescriptor = nullptr;

    HANDLE hReadPipe  = nullptr;
    HANDLE hWritePipe = nullptr;
    bool hasPipe = CreatePipe(&hReadPipe, &hWritePipe, &sa, 0) != FALSE;
    if (hasPipe) {
        SetHandleInformation(hReadPipe, HANDLE_FLAG_INHERIT, 0);
    }

    std::vector<wchar_t> cmdBuf(cmdLine.begin(), cmdLine.end());
    cmdBuf.push_back(L'\0');

    std::vector<wchar_t> envBlock = BuildProcessEnvironmentBlock();
    LPVOID envPtr = envBlock.empty() ? nullptr : envBlock.data();

    STARTUPINFOW si{};
    si.cb          = sizeof(si);
    si.dwFlags     = STARTF_USESHOWWINDOW;
    si.wShowWindow = SW_HIDE;
    if (hasPipe) {
        si.dwFlags   |= STARTF_USESTDHANDLES;
        si.hStdOutput = hWritePipe;
        si.hStdError  = hWritePipe;
        si.hStdInput  = nullptr;
    }

    PROCESS_INFORMATION pi{};
    DWORD flags = CREATE_NO_WINDOW | CREATE_SUSPENDED | CREATE_UNICODE_ENVIRONMENT;
    const wchar_t* cwdPtr = p.workingDir.empty() ? nullptr : p.workingDir.c_str();

    BOOL ok = CreateProcessW(
        nullptr, cmdBuf.data(), nullptr, nullptr, hasPipe ? TRUE : FALSE,
        flags, envPtr, cwdPtr, &si, &pi);

    if (hWritePipe) CloseHandle(hWritePipe);

    if (!ok) {
        DWORD err = GetLastError();
        if (hReadPipe) CloseHandle(hReadPipe);
        CloseHandle(hJob);
        p.statusText = L"Lỗi khởi chạy (Mã " + std::to_wstring(err) + L")";
        AppendProfileLogText(p.id, L"[Startup Manager] CreateProcessW thất bại (Mã lỗi Win32: " + std::to_wstring(err) + L")\n");
        return false;
    }

    AssignProcessToJobObject(hJob, pi.hProcess);
    ApplyEcoModeToProcess(pi.hProcess, p.ecoMode);
    ResumeThread(pi.hThread);
    CloseHandle(pi.hThread);

    if (hasPipe && hReadPipe) {
        std::wstring profId = p.id;
        HANDLE hProcForReader = pi.hProcess;
        std::thread([profId, hReadPipe, hProcForReader]() {
            char buf[4096];
            DWORD bytesRead = 0;
            while (ReadFile(hReadPipe, buf, sizeof(buf), &bytesRead, nullptr) && bytesRead > 0) {
                AppendProfileLogText(profId, BytesToWideLog(buf, static_cast<int>(bytesRead)));
            }
            CloseHandle(hReadPipe);

            if (hProcForReader) {
                WaitForSingleObject(hProcForReader, 1500);
                DWORD exitCode = 0;
                if (GetExitCodeProcess(hProcForReader, &exitCode) && exitCode != STILL_ACTIVE) {
                    AppendProfileLogText(
                        profId,
                        L"\n[Startup Manager] Tiến trình đã kết thúc (Exit code: " + std::to_wstring(exitCode) + L")\n");
                }
                CloseHandle(hProcForReader);
            }
        }).detach();
    } else {
        CloseHandle(pi.hProcess);
    }

    p.hJob          = hJob;
    p.rootPid       = pi.dwProcessId;
    p.running       = true;
    p.browserOpened = false;
    p.ramMb         = 0.0;
    p.processCount  = 1;
    p.statusText    = L"Đang khởi động...";
    PublishSharedStateLocked();
    return true;
}

void StopProfileLocked(ProcessProfile& p) {
    if (p.hJob) {
        TerminateJobObject(p.hJob, 0);
        CloseHandle(p.hJob);
        p.hJob = nullptr;
    }
    p.rootPid       = 0;
    p.running       = false;
    p.browserOpened = false;
    p.ramMb         = 0.0;
    p.processCount  = 0;
    p.statusText    = L"Đã dừng";
    PublishSharedStateLocked();
}

void RefreshMetricsLocked() {
    for (auto& p : g_profiles) {
        if (!p.running || !p.hJob) {
            p.ramMb        = 0.0;
            p.processCount = 0;
            continue;
        }

        auto pids = GetJobProcessIds(p.hJob);
        if (pids.empty()) {
            CloseHandle(p.hJob);
            p.hJob         = nullptr;
            p.running      = false;
            p.rootPid      = 0;
            p.ramMb        = 0.0;
            p.processCount = 0;
            p.statusText   = L"Đã thoát";
            continue;
        }

        SIZE_T totalWorkingSet = 0;
        for (DWORD pid : pids) {
            HANDLE hProc = OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION | PROCESS_VM_READ, FALSE, pid);
            if (hProc) {
                PROCESS_MEMORY_COUNTERS_EX pmc{};
                if (GetProcessMemoryInfo(hProc, reinterpret_cast<PROCESS_MEMORY_COUNTERS*>(&pmc), sizeof(pmc))) {
                    totalWorkingSet += pmc.WorkingSetSize;
                }
                CloseHandle(hProc);
            }
        }

        p.processCount = static_cast<int>(pids.size());
        p.ramMb        = static_cast<double>(totalWorkingSet) / (1024.0 * 1024.0);

        wchar_t buf[128];
        if (p.localhostPort > 0) {
            swprintf(buf, 128, L"Đang chạy • %.1f MB • :%d", p.ramMb, p.localhostPort);
        } else {
            swprintf(buf, 128, L"Đang chạy • %.1f MB", p.ramMb);
        }
        p.statusText = buf;
    }
    PublishSharedStateLocked();
}

void CheckAndOpenBrowsersAsync() {
    struct PortCheckItem {
        std::wstring id;
        int port;
    };
    std::vector<PortCheckItem> items;
    {
        std::lock_guard<std::mutex> lock(g_stateMutex);
        if (!g_config.autoOpenBrowser) return;
        for (const auto& p : g_profiles) {
            if (p.running && p.openBrowser && !p.browserOpened && p.localhostPort > 0) {
                items.push_back({p.id, p.localhostPort});
            }
        }
    }

    for (const auto& item : items) {
        if (CheckLocalhostPortOpen(item.port)) {
            std::lock_guard<std::mutex> lock(g_stateMutex);
            for (auto& p : g_profiles) {
                if (p.id == item.id && p.running && !p.browserOpened) {
                    p.browserOpened = true;
                    OpenLocalhostUrl(item.port);
                    break;
                }
            }
        }
    }
}

void TrimAllRunningRam() {
    std::lock_guard<std::mutex> lock(g_stateMutex);
    for (auto& p : g_profiles) {
        if (p.running) TrimProfileRam(p);
    }
    RefreshMetricsLocked();
}

void StartAllEnabledProfiles() {
    std::lock_guard<std::mutex> lock(g_stateMutex);
    for (auto& p : g_profiles) {
        if (p.autoStart && !p.running) {
            StartProfileLocked(p);
        }
    }
    RefreshMetricsLocked();
}

void StopAllProfiles() {
    std::lock_guard<std::mutex> lock(g_stateMutex);
    for (auto& p : g_profiles) {
        if (p.running) StopProfileLocked(p);
    }
}

// ============================================================================
// GDI+ Rounded Input Box Chrome for Edit Dialog
// ============================================================================
void AddRoundedRectPath(Gdiplus::GraphicsPath& path, float x, float y, float w, float h, float r) {
    float d = r * 2.0f;
    if (d > w) d = w;
    if (d > h) d = h;
    path.AddArc(x, y, d, d, 180.0f, 90.0f);
    path.AddArc(x + w - d, y, d, d, 270.0f, 90.0f);
    path.AddArc(x + w - d, y + h - d, d, d, 0.0f, 90.0f);
    path.AddArc(x, y + h - d, d, d, 90.0f, 90.0f);
    path.CloseFigure();
}

void DrawWinUI3TextBoxChrome(Gdiplus::Graphics& g, const RECT& boxRc,
                             const ThemePalette& pal, bool focused, float scale) {
    float x = static_cast<float>(boxRc.left);
    float y = static_cast<float>(boxRc.top);
    float w = static_cast<float>(boxRc.right - boxRc.left) - 1.0f;
    float h = static_cast<float>(boxRc.bottom - boxRc.top) - 1.0f;
    float r = 5.0f * scale;

    Gdiplus::GraphicsPath path;
    AddRoundedRectPath(path, x, y, w, h, r);

    Gdiplus::SolidBrush fillBr(focused ? pal.inputFocusBg : pal.inputBg);
    g.FillPath(&fillBr, &path);

    Gdiplus::Pen borderPen(focused ? pal.inputFocusBorder : pal.inputBorder, 1.0f);
    g.DrawPath(&borderPen, &path);

    Gdiplus::GraphicsState st = g.Save();
    g.SetClip(&path, Gdiplus::CombineModeIntersect);
    float barH = focused ? max(2.0f, 2.0f * scale) : max(1.0f, 1.0f * scale);
    Gdiplus::SolidBrush barBr(focused ? pal.inputBottomFocus : pal.inputBottomIdle);
    g.FillRectangle(&barBr, x, y + h - barH + 0.5f, w + 1.0f, barH + 1.0f);
    g.Restore(st);
}

// ============================================================================
// Profile Add/Edit Modal Dialog (WinUI 3 Rounded TextBoxes + Light/Dark Theme)
// ============================================================================
struct EditFieldBox {
    int  id;
    RECT boxRc;
};

struct EditDialogData {
    ProcessProfile            profile;
    ThemePalette              pal;
    bool                      isNew         = false;
    bool                      saved         = false;
    bool                      chkAuto       = true;
    bool                      chkEco        = false;
    bool                      chkBrowser    = true;
    int                       focusedEditId = 0;
    HWND                      parent        = nullptr;
    HFONT                     hFontBody     = nullptr;
    HFONT                     hFontStrong   = nullptr;
    HBRUSH                    hBgBrush      = nullptr;
    HBRUSH                    hEditBg       = nullptr;
    HBRUSH                    hEditFocusBg  = nullptr;
    std::wstring              draftName;
    std::wstring              draftWorkDir;
    std::wstring              draftPort;
    std::wstring              draftRamLimit;
    std::vector<std::wstring> draftCommands;
    std::vector<EditFieldBox> editFields;
};

void DrawThemedOwnerCheckbox(DRAWITEMSTRUCT* dis, const ThemePalette& pal, bool checked, HFONT hFont, UINT dpi) {
    HDC hdc = dis->hDC;
    RECT rc = dis->rcItem;

    HBRUSH bgBr = CreateSolidBrush(pal.dlgBgRef);
    FillRect(hdc, &rc, bgBr);
    DeleteObject(bgBr);

    int boxSize = ScaleDpi(18, dpi);
    int boxY    = rc.top + (rc.bottom - rc.top - boxSize) / 2;
    RECT boxRc  = { rc.left, boxY, rc.left + boxSize, boxY + boxSize };

    HBRUSH fillBr = CreateSolidBrush(checked ? pal.accentRef : pal.chkBgRef);
    HPEN   pen    = CreatePen(PS_SOLID, 1, checked ? pal.accentRef : pal.chkBorderRef);
    HGDIOBJ oldBr = SelectObject(hdc, fillBr);
    HGDIOBJ oldPn = SelectObject(hdc, pen);
    int r = ScaleDpi(4, dpi);
    RoundRect(hdc, boxRc.left, boxRc.top, boxRc.right, boxRc.bottom, r, r);
    SelectObject(hdc, oldBr);
    SelectObject(hdc, oldPn);
    DeleteObject(fillBr);
    DeleteObject(pen);

    if (checked) {
        HPEN chkPen = CreatePen(PS_SOLID, max(2, ScaleDpi(2, dpi)), pal.accentTextRef);
        HGDIOBJ oldChk = SelectObject(hdc, chkPen);
        int x1 = boxRc.left + ScaleDpi(4, dpi);
        int y1 = boxRc.top  + ScaleDpi(9, dpi);
        int x2 = boxRc.left + ScaleDpi(7, dpi);
        int y2 = boxRc.top  + ScaleDpi(13, dpi);
        int x3 = boxRc.left + ScaleDpi(14, dpi);
        int y3 = boxRc.top  + ScaleDpi(5, dpi);
        MoveToEx(hdc, x1, y1, nullptr);
        LineTo(hdc, x2, y2);
        LineTo(hdc, x3, y3);
        SelectObject(hdc, oldChk);
        DeleteObject(chkPen);
    }

    wchar_t text[256] = {};
    GetWindowTextW(dis->hwndItem, text, 256);
    RECT txtRc = rc;
    txtRc.left = boxRc.right + ScaleDpi(10, dpi);
    SetBkMode(hdc, TRANSPARENT);
    SetTextColor(hdc, pal.textPrimaryRef);
    HGDIOBJ oldF = SelectObject(hdc, hFont);
    DrawTextW(hdc, text, -1, &txtRc, DT_LEFT | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS | DT_NOPREFIX);
    SelectObject(hdc, oldF);
}

void DrawThemedOwnerButton(DRAWITEMSTRUCT* dis, const ThemePalette& pal, bool accent, HFONT hFont, UINT dpi) {
    HDC hdc = dis->hDC;
    RECT rc = dis->rcItem;
    bool pressed = (dis->itemState & ODS_SELECTED) != 0;

    HBRUSH clearBr = CreateSolidBrush(pal.dlgBgRef);
    FillRect(hdc, &rc, clearBr);
    DeleteObject(clearBr);

    COLORREF fillCol   = accent
        ? (pressed ? pal.accentPressedRef : pal.accentRef)
        : (pressed ? pal.btnPressedRef    : pal.btnBgRef);
    COLORREF borderCol = accent ? fillCol : pal.btnBorderRef;
    COLORREF textCol   = accent ? pal.accentTextRef : pal.textPrimaryRef;

    float scale = static_cast<float>(dpi) / 96.0f;
    {
        Gdiplus::Graphics g(hdc);
        g.SetSmoothingMode(Gdiplus::SmoothingModeAntiAlias);
        Gdiplus::GraphicsPath path;
        AddRoundedRectPath(
            path,
            static_cast<float>(rc.left),
            static_cast<float>(rc.top),
            static_cast<float>(rc.right - rc.left) - 1.0f,
            static_cast<float>(rc.bottom - rc.top) - 1.0f,
            4.5f * scale);
        Gdiplus::SolidBrush fillBr(Gdiplus::Color(255, GetRValue(fillCol), GetGValue(fillCol), GetBValue(fillCol)));
        g.FillPath(&fillBr, &path);
        Gdiplus::Pen borderPen(Gdiplus::Color(255, GetRValue(borderCol), GetGValue(borderCol), GetBValue(borderCol)), 1.0f);
        g.DrawPath(&borderPen, &path);
    }

    wchar_t text[128] = {};
    GetWindowTextW(dis->hwndItem, text, 128);
    SetBkMode(hdc, TRANSPARENT);
    SetBkColor(hdc, fillCol);
    SetTextColor(hdc, textCol);
    HGDIOBJ oldF = SelectObject(hdc, hFont);
    DrawTextW(hdc, text, -1, &rc, DT_CENTER | DT_VCENTER | DT_SINGLELINE | DT_NOPREFIX);
    SelectObject(hdc, oldF);
}

void SyncEditDialogDrafts(HWND hwnd, EditDialogData* data) {
    if (!hwnd || !data) return;
    auto readCtrl = [&](int ctrlId, std::wstring& dst) {
        HWND h = GetDlgItem(hwnd, ctrlId);
        if (!h) return;
        wchar_t buf[2048] = {};
        GetWindowTextW(h, buf, 2048);
        dst = buf;
    };
    readCtrl(IDC_EDIT_NAME, data->draftName);
    readCtrl(IDC_EDIT_WORKDIR, data->draftWorkDir);
    readCtrl(IDC_EDIT_PORT, data->draftPort);
    readCtrl(IDC_EDIT_RAMLIMIT, data->draftRamLimit);
    for (size_t i = 0; i < data->draftCommands.size(); ++i) {
        readCtrl(IDC_EDIT_CMD_BASE + static_cast<int>(i), data->draftCommands[i]);
    }
}

int CalcEditDialogClientHeightDip(size_t cmdCount) {
    int count = max(1, static_cast<int>(cmdCount));
    int baseY = 176 + count * 42 + 8;
    return baseY + 230;
}

void RebuildEditDialogControls(HWND hwnd, EditDialogData* data, int focusCtrlId = 0) {
    if (!hwnd || !data) return;

    // Xóa toàn bộ control con cũ để dựng lại bố cục sạch theo số lượng lệnh
    std::vector<HWND> children;
    EnumChildWindows(hwnd, [](HWND hChild, LPARAM lp) -> BOOL {
        auto* vec = reinterpret_cast<std::vector<HWND>*>(lp);
        vec->push_back(hChild);
        return TRUE;
    }, reinterpret_cast<LPARAM>(&children));
    for (HWND hChild : children) {
        DestroyWindow(hChild);
    }
    data->editFields.clear();
    data->focusedEditId = 0;

    if (data->draftCommands.empty()) {
        data->draftCommands.push_back(L"");
    }

    UINT dpi = GetWindowDpiSafe(hwnd);
    constexpr int kLeft  = 24;
    constexpr int kFullW = 532;
    constexpr int kBoxH  = 34;

    auto makeLabel = [&](const wchar_t* text, int x, int y, int w, int h) {
        HWND hCtrl = CreateWindowW(L"STATIC", text, WS_CHILD | WS_VISIBLE | SS_ENDELLIPSIS,
                                   ScaleDpi(x, dpi), ScaleDpi(y, dpi), ScaleDpi(w, dpi), ScaleDpi(h, dpi),
                                   hwnd, nullptr, nullptr, nullptr);
        SendMessageW(hCtrl, WM_SETFONT, reinterpret_cast<WPARAM>(data->hFontBody), TRUE);
    };
    auto makeWinUI3Edit = [&](int id, const std::wstring& val, int x, int y, int w, DWORD extra = 0) {
        RECT boxRc{
            ScaleDpi(x, dpi),
            ScaleDpi(y, dpi),
            ScaleDpi(x + w, dpi),
            ScaleDpi(y + kBoxH, dpi)
        };
        data->editFields.push_back({id, boxRc});

        int padX  = ScaleDpi(10, dpi);
        int editH = ScaleDpi(18, dpi);
        int editY = boxRc.top + ((boxRc.bottom - boxRc.top) - editH) / 2;

        HWND hCtrl = CreateWindowExW(
            0, L"EDIT", val.c_str(),
            WS_CHILD | WS_VISIBLE | WS_TABSTOP | ES_AUTOHSCROLL | extra,
            boxRc.left + padX, editY,
            (boxRc.right - boxRc.left) - padX * 2, editH,
            hwnd, reinterpret_cast<HMENU>(static_cast<INT_PTR>(id)), nullptr, nullptr);
        SendMessageW(hCtrl, WM_SETFONT, reinterpret_cast<WPARAM>(data->hFontBody), TRUE);
    };
    auto makeOwnerCheck = [&](int id, const wchar_t* text, int x, int y, int w, int h) {
        CreateWindowW(L"BUTTON", text, WS_CHILD | WS_VISIBLE | WS_TABSTOP | BS_OWNERDRAW,
                      ScaleDpi(x, dpi), ScaleDpi(y, dpi), ScaleDpi(w, dpi), ScaleDpi(h, dpi),
                      hwnd, reinterpret_cast<HMENU>(static_cast<INT_PTR>(id)), nullptr, nullptr);
    };

    makeLabel(L"Tên kịch bản:", kLeft, 16, kFullW, 20);
    makeWinUI3Edit(IDC_EDIT_NAME, data->draftName, kLeft, 38, kFullW);

    makeLabel(L"Thư mục làm việc (Working Directory):", kLeft, 82, kFullW, 20);
    makeWinUI3Edit(IDC_EDIT_WORKDIR, data->draftWorkDir, kLeft, 104, kFullW);

    makeLabel(L"Lệnh thực thi (chạy tuần tự, xong lệnh trên mới chạy lệnh tiếp):", kLeft, 148, kFullW - 104, 20);
    if (static_cast<int>(data->draftCommands.size()) < kMaxProfileCommands) {
        CreateWindowW(L"BUTTON", L"+ Thêm lệnh", WS_CHILD | WS_VISIBLE | WS_TABSTOP | BS_OWNERDRAW,
                      ScaleDpi(kLeft + kFullW - 96, dpi), ScaleDpi(143, dpi), ScaleDpi(96, dpi), ScaleDpi(26, dpi),
                      hwnd, reinterpret_cast<HMENU>(static_cast<INT_PTR>(IDC_BTN_ADD_CMD)), nullptr, nullptr);
    }

    int count = static_cast<int>(data->draftCommands.size());
    bool showDel = (count > 1);
    for (int i = 0; i < count; ++i) {
        int rowY = 176 + i * 42;
        wchar_t numBuf[16];
        swprintf(numBuf, 16, L"%d.", i + 1);
        makeLabel(numBuf, kLeft, rowY + 8, 22, 20);

        int editX = kLeft + 24;
        int editW = showDel ? (kFullW - 24 - 40) : (kFullW - 24);
        makeWinUI3Edit(IDC_EDIT_CMD_BASE + i, data->draftCommands[static_cast<size_t>(i)], editX, rowY, editW);

        if (showDel) {
            CreateWindowW(L"BUTTON", L"×", WS_CHILD | WS_VISIBLE | WS_TABSTOP | BS_OWNERDRAW,
                          ScaleDpi(kLeft + kFullW - 34, dpi), ScaleDpi(rowY, dpi), ScaleDpi(34, dpi), ScaleDpi(kBoxH, dpi),
                          hwnd, reinterpret_cast<HMENU>(static_cast<INT_PTR>(IDC_BTN_DEL_CMD_BASE + i)), nullptr, nullptr);
        }
    }

    int baseY = 176 + count * 42 + 8;
    makeLabel(L"Cổng Localhost (0 = bỏ qua):", kLeft, baseY, 240, 20);
    makeWinUI3Edit(IDC_EDIT_PORT, data->draftPort, kLeft, baseY + 22, 240, ES_NUMBER);

    makeLabel(L"Giới hạn RAM (MB, 0 = không giới hạn):", kLeft + 260, baseY, 272, 20);
    makeWinUI3Edit(IDC_EDIT_RAMLIMIT, data->draftRamLimit, kLeft + 260, baseY + 22, 272, ES_NUMBER);

    makeOwnerCheck(IDC_CHK_AUTOSTART, L"Tự động chạy khi khởi động máy (theo công tắc Tự khởi động)", kLeft, baseY + 70, kFullW, 26);
    makeOwnerCheck(IDC_CHK_ECOQOS, L"Chế độ tiết kiệm tài nguyên (EcoQoS / Ưu tiên thấp)", kLeft, baseY + 102, kFullW, 26);
    makeOwnerCheck(IDC_CHK_OPENBROWSER, L"Tự mở http://localhost:<port> khi sẵn sàng", kLeft, baseY + 134, kFullW, 26);

    CreateWindowW(L"BUTTON", L"Lưu cấu hình", WS_CHILD | WS_VISIBLE | WS_TABSTOP | BS_OWNERDRAW,
                  ScaleDpi(kLeft + kFullW - 234, dpi), ScaleDpi(baseY + 178, dpi), ScaleDpi(124, dpi), ScaleDpi(34, dpi),
                  hwnd, reinterpret_cast<HMENU>(static_cast<INT_PTR>(IDC_BTN_SAVE)), nullptr, nullptr);

    CreateWindowW(L"BUTTON", L"Hủy", WS_CHILD | WS_VISIBLE | WS_TABSTOP | BS_OWNERDRAW,
                  ScaleDpi(kLeft + kFullW - 100, dpi), ScaleDpi(baseY + 178, dpi), ScaleDpi(100, dpi), ScaleDpi(34, dpi),
                  hwnd, reinterpret_cast<HMENU>(static_cast<INT_PTR>(IDC_BTN_CANCEL)), nullptr, nullptr);

    // Tự động điều chỉnh chiều cao cửa sổ theo số lượng lệnh
    RECT wr{ 0, 0, ScaleDpi(580, dpi), ScaleDpi(CalcEditDialogClientHeightDip(data->draftCommands.size()), dpi) };
    AdjustWindowRectEx(&wr, static_cast<DWORD>(GetWindowLongPtrW(hwnd, GWL_STYLE)), FALSE,
                       static_cast<DWORD>(GetWindowLongPtrW(hwnd, GWL_EXSTYLE)));
    int newW = wr.right - wr.left;
    int newH = wr.bottom - wr.top;

    RECT curRc{};
    GetWindowRect(hwnd, &curRc);
    RECT workArea{};
    SystemParametersInfoW(SPI_GETWORKAREA, 0, &workArea, 0);
    int newX = curRc.left;
    int newY = curRc.top;
    if (newY + newH > workArea.bottom - 12) {
        newY = max(static_cast<int>(workArea.top) + 12, static_cast<int>(workArea.bottom) - newH - 12);
    }
    SetWindowPos(hwnd, nullptr, newX, newY, newW, newH, SWP_NOZORDER | SWP_NOACTIVATE);
    RedrawWindow(hwnd, nullptr, nullptr, RDW_INVALIDATE | RDW_ERASE | RDW_ALLCHILDREN | RDW_UPDATENOW);

    if (focusCtrlId != 0) {
        HWND hFoc = GetDlgItem(hwnd, focusCtrlId);
        if (hFoc) SetFocus(hFoc);
    }
}

LRESULT CALLBACK EditDialogProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    auto* data = reinterpret_cast<EditDialogData*>(GetWindowLongPtrW(hwnd, GWLP_USERDATA));

    switch (msg) {
        case WM_CREATE: {
            auto* cs = reinterpret_cast<CREATESTRUCTW*>(lParam);
            data = reinterpret_cast<EditDialogData*>(cs->lpCreateParams);
            SetWindowLongPtrW(hwnd, GWLP_USERDATA, reinterpret_cast<LONG_PTR>(data));

            ApplyWindowMicaAndTheme(hwnd, data->pal.isDark, false);

            UINT dpi = GetWindowDpiSafe(hwnd);
            // Match WinUI 3 14 DIP body scale in Win32 GDI without synthetic bolding artifacts
            data->hFontBody = CreateFontW(
                -ScaleDpi(13, dpi), 0, 0, 0, FW_NORMAL, FALSE, FALSE, FALSE,
                DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
                CLEARTYPE_QUALITY, DEFAULT_PITCH | FF_DONTCARE, L"Segoe UI");
            data->hFontStrong = CreateFontW(
                -ScaleDpi(13, dpi), 0, 0, 0, FW_NORMAL, FALSE, FALSE, FALSE,
                DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
                CLEARTYPE_QUALITY, DEFAULT_PITCH | FF_DONTCARE, L"Segoe UI");
            data->hBgBrush     = CreateSolidBrush(data->pal.dlgBgRef);
            data->hEditBg      = CreateSolidBrush(data->pal.inputBgRef);
            data->hEditFocusBg = CreateSolidBrush(data->pal.inputFocusBgRef);

            RebuildEditDialogControls(hwnd, data);
            return 0;
        }

        case WM_PAINT: {
            PAINTSTRUCT ps{};
            HDC hdc = BeginPaint(hwnd, &ps);
            if (data) {
                RECT rc{};
                GetClientRect(hwnd, &rc);
                FillRect(hdc, &rc, data->hBgBrush);

                UINT dpi    = GetWindowDpiSafe(hwnd);
                float scale = static_cast<float>(dpi) / 96.0f;

                Gdiplus::Graphics g(hdc);
                g.SetSmoothingMode(Gdiplus::SmoothingModeAntiAlias);
                for (const auto& f : data->editFields) {
                    bool focused = (data->focusedEditId == f.id);
                    DrawWinUI3TextBoxChrome(g, f.boxRc, data->pal, focused, scale);
                }
            }
            EndPaint(hwnd, &ps);
            return 0;
        }

        case WM_DRAWITEM: {
            if (!data) break;
            auto* dis = reinterpret_cast<DRAWITEMSTRUCT*>(lParam);
            UINT dpi  = GetWindowDpiSafe(hwnd);
            if (dis->CtlID == IDC_CHK_AUTOSTART) {
                DrawThemedOwnerCheckbox(dis, data->pal, data->chkAuto, data->hFontBody, dpi);
                return TRUE;
            }
            if (dis->CtlID == IDC_CHK_ECOQOS) {
                DrawThemedOwnerCheckbox(dis, data->pal, data->chkEco, data->hFontBody, dpi);
                return TRUE;
            }
            if (dis->CtlID == IDC_CHK_OPENBROWSER) {
                DrawThemedOwnerCheckbox(dis, data->pal, data->chkBrowser, data->hFontBody, dpi);
                return TRUE;
            }
            if (dis->CtlID == IDC_BTN_SAVE) {
                DrawThemedOwnerButton(dis, data->pal, true, data->hFontStrong, dpi);
                return TRUE;
            }
            if (dis->CtlID == IDC_BTN_CANCEL ||
                dis->CtlID == IDC_BTN_ADD_CMD ||
                (dis->CtlID >= IDC_BTN_DEL_CMD_BASE && dis->CtlID < IDC_BTN_DEL_CMD_BASE + kMaxProfileCommands)) {
                DrawThemedOwnerButton(dis, data->pal, false, data->hFontBody, dpi);
                return TRUE;
            }
            break;
        }

        case WM_CTLCOLORSTATIC:
        case WM_CTLCOLORBTN: {
            if (!data) break;
            HDC hdc = reinterpret_cast<HDC>(wParam);
            SetTextColor(hdc, data->pal.textPrimaryRef);
            SetBkColor(hdc, data->pal.dlgBgRef);
            return reinterpret_cast<LRESULT>(data->hBgBrush);
        }

        case WM_CTLCOLOREDIT: {
            if (!data) break;
            HDC hdc      = reinterpret_cast<HDC>(wParam);
            HWND hEdit   = reinterpret_cast<HWND>(lParam);
            bool focused = (GetDlgCtrlID(hEdit) == data->focusedEditId);
            SetTextColor(hdc, data->pal.textPrimaryRef);
            SetBkColor(hdc, focused ? data->pal.inputFocusBgRef : data->pal.inputBgRef);
            return reinterpret_cast<LRESULT>(focused ? data->hEditFocusBg : data->hEditBg);
        }

        case WM_ERASEBKGND:
            return 1;

        case WM_LBUTTONDOWN: {
            if (data) {
                POINT pt{static_cast<short>(LOWORD(lParam)), static_cast<short>(HIWORD(lParam))};
                for (const auto& f : data->editFields) {
                    if (PtInRect(&f.boxRc, pt)) {
                        SetFocus(GetDlgItem(hwnd, f.id));
                        return 0;
                    }
                }
            }
            break;
        }

        case WM_COMMAND: {
            if (!data) break;
            int id   = LOWORD(wParam);
            int code = HIWORD(wParam);

            if (code == EN_SETFOCUS || code == EN_KILLFOCUS) {
                if (code == EN_SETFOCUS) {
                    data->focusedEditId = id;
                } else if (data->focusedEditId == id) {
                    data->focusedEditId = 0;
                }
                for (const auto& f : data->editFields) {
                    if (f.id == id) {
                        InvalidateRect(hwnd, &f.boxRc, FALSE);
                        HWND hEd = GetDlgItem(hwnd, id);
                        if (hEd) InvalidateRect(hEd, nullptr, TRUE);
                        break;
                    }
                }
                return 0;
            }

            if (id == IDC_CHK_AUTOSTART) {
                data->chkAuto = !data->chkAuto;
                InvalidateRect(GetDlgItem(hwnd, id), nullptr, FALSE);
                return 0;
            }
            if (id == IDC_CHK_ECOQOS) {
                data->chkEco = !data->chkEco;
                InvalidateRect(GetDlgItem(hwnd, id), nullptr, FALSE);
                return 0;
            }
            if (id == IDC_CHK_OPENBROWSER) {
                data->chkBrowser = !data->chkBrowser;
                InvalidateRect(GetDlgItem(hwnd, id), nullptr, FALSE);
                return 0;
            }
            if (id == IDC_BTN_ADD_CMD) {
                if (static_cast<int>(data->draftCommands.size()) < kMaxProfileCommands) {
                    SyncEditDialogDrafts(hwnd, data);
                    data->draftCommands.push_back(L"");
                    int newIdx = static_cast<int>(data->draftCommands.size()) - 1;
                    RebuildEditDialogControls(hwnd, data, IDC_EDIT_CMD_BASE + newIdx);
                }
                return 0;
            }
            if (id >= IDC_BTN_DEL_CMD_BASE && id < IDC_BTN_DEL_CMD_BASE + kMaxProfileCommands) {
                int idx = id - IDC_BTN_DEL_CMD_BASE;
                if (data->draftCommands.size() > 1 && idx >= 0 && idx < static_cast<int>(data->draftCommands.size())) {
                    SyncEditDialogDrafts(hwnd, data);
                    data->draftCommands.erase(data->draftCommands.begin() + idx);
                    int focusIdx = min(idx, static_cast<int>(data->draftCommands.size()) - 1);
                    RebuildEditDialogControls(hwnd, data, IDC_EDIT_CMD_BASE + focusIdx);
                }
                return 0;
            }
            if (id == IDC_BTN_SAVE) {
                SyncEditDialogDrafts(hwnd, data);
                data->profile.name          = data->draftName;
                data->profile.workingDir    = data->draftWorkDir;
                data->profile.commands.clear();
                for (const auto& c : data->draftCommands) {
                    std::wstring trimmed = TrimWhitespace(c);
                    if (!trimmed.empty()) data->profile.commands.push_back(trimmed);
                }
                if (data->profile.commands.empty()) {
                    data->profile.commands.push_back(L"");
                }
                data->profile.localhostPort = _wtoi(data->draftPort.c_str());
                data->profile.ramLimitMb    = _wtoi(data->draftRamLimit.c_str());
                data->profile.autoStart     = data->chkAuto;
                data->profile.ecoMode       = data->chkEco;
                data->profile.openBrowser   = data->chkBrowser;
                if (data->profile.name.empty()) data->profile.name = L"Tiến trình chưa đặt tên";
                data->saved = true;
                DestroyWindow(hwnd);
                return 0;
            }
            if (id == IDC_BTN_CANCEL || id == IDCANCEL) {
                DestroyWindow(hwnd);
                return 0;
            }
            break;
        }

        case WM_CLOSE:
            DestroyWindow(hwnd);
            return 0;

        case WM_DESTROY:
            if (data) {
                if (data->hFontBody) DeleteObject(data->hFontBody);
                if (data->hFontStrong) DeleteObject(data->hFontStrong);
                if (data->hBgBrush) DeleteObject(data->hBgBrush);
                if (data->hEditBg) DeleteObject(data->hEditBg);
                if (data->hEditFocusBg) DeleteObject(data->hEditFocusBg);
            }
            return 0;
    }
    return DefWindowProcW(hwnd, msg, wParam, lParam);
}

bool ShowEditProfileDialog(HWND parent, ProcessProfile& profile, bool isNew, const ThemePalette& pal) {
    const wchar_t* clsName = L"WhStartupEditDialogCls_v5";
    HINSTANCE hInst = GetModHInstance();
    WNDCLASSEXW wc{};
    wc.cbSize        = sizeof(wc);
    wc.lpfnWndProc   = EditDialogProc;
    wc.hInstance     = hInst;
    wc.hCursor       = LoadCursorW(nullptr, IDC_ARROW);
    wc.lpszClassName = clsName;
    RegisterClassExW(&wc);

    EditDialogData data;
    data.profile       = profile;
    data.pal           = pal;
    data.isNew         = isNew;
    data.chkAuto       = profile.autoStart;
    data.chkEco        = profile.ecoMode;
    data.chkBrowser    = profile.openBrowser;
    data.parent        = parent;
    data.draftName     = profile.name;
    data.draftWorkDir  = profile.workingDir;
    data.draftPort     = std::to_wstring(profile.localhostPort);
    data.draftRamLimit = std::to_wstring(profile.ramLimitMb);
    data.draftCommands = profile.commands;
    if (data.draftCommands.empty()) data.draftCommands.push_back(L"");

    UINT dpi = GetWindowDpiSafe(parent);
    int w = ScaleDpi(596, dpi);
    int h = ScaleDpi(CalcEditDialogClientHeightDip(data.draftCommands.size()) + 38, dpi);

    RECT prc{};
    GetWindowRect(parent, &prc);
    int x = prc.left + (prc.right - prc.left - w) / 2;
    int y = prc.top + (prc.bottom - prc.top - h) / 2;

    EnableWindow(parent, FALSE);
    HWND hDlg = CreateWindowExW(
        WS_EX_DLGMODALFRAME,
        clsName,
        isNew ? L"Thêm kịch bản khởi động mới" : L"Chỉnh sửa kịch bản khởi động",
        WS_POPUP | WS_CAPTION | WS_SYSMENU | WS_VISIBLE | WS_CLIPCHILDREN,
        x, y, w, h,
        parent, nullptr, hInst, &data);
    g_activeEditDlgHwnd.store(hDlg);

    MSG msg{};
    while (IsWindow(hDlg) && !g_workerStopRequested.load() && GetMessageW(&msg, nullptr, 0, 0) > 0) {
        if (!IsDialogMessageW(hDlg, &msg)) {
            TranslateMessage(&msg);
            DispatchMessageW(&msg);
        }
    }
    if (IsWindow(hDlg)) DestroyWindow(hDlg);
    g_activeEditDlgHwnd.store(nullptr);

    EnableWindow(parent, TRUE);
    SetForegroundWindow(parent);

    if (data.saved) {
        profile = data.profile;
        return true;
    }
    return false;
}

// ============================================================================
// Live Process Log Viewer Window (WinUI 3 Themed + Auto-Refresh Stream)
// ============================================================================
struct LogWindowData {
    std::wstring profileId;
    std::wstring profileName;
    ThemePalette pal;
    uint64_t     lastVersion = 0;
    HFONT        hFontMono   = nullptr;
    HFONT        hFontUi     = nullptr;
    HBRUSH       hBgBrush    = nullptr;
    HBRUSH       hLogBgBrush = nullptr;
};

void LayoutLogWindowControls(HWND hwnd) {
    RECT rc{};
    GetClientRect(hwnd, &rc);
    int w   = rc.right - rc.left;
    int h   = rc.bottom - rc.top;
    UINT dpi = GetWindowDpiSafe(hwnd);
    int pad  = ScaleDpi(16, dpi);
    int btnH = ScaleDpi(32, dpi);
    int btnY = h - pad - btnH;
    int editH = max(ScaleDpi(100, dpi), btnY - pad * 2);

    if (HWND hEd = GetDlgItem(hwnd, IDC_LOG_EDIT)) {
        MoveWindow(hEd, pad, pad, max(100, w - pad * 2), editH, TRUE);
    }
    int wClose = ScaleDpi(88, dpi);
    int wClear = ScaleDpi(94, dpi);
    int wCopy  = ScaleDpi(118, dpi);
    int gap    = ScaleDpi(8, dpi);
    int rx     = w - pad;

    if (HWND hClose = GetDlgItem(hwnd, IDC_LOG_BTN_CLOSE)) {
        rx -= wClose;
        MoveWindow(hClose, rx, btnY, wClose, btnH, TRUE);
    }
    if (HWND hClear = GetDlgItem(hwnd, IDC_LOG_BTN_CLEAR)) {
        rx -= (gap + wClear);
        MoveWindow(hClear, rx, btnY, wClear, btnH, TRUE);
    }
    if (HWND hCopy = GetDlgItem(hwnd, IDC_LOG_BTN_COPY)) {
        rx -= (gap + wCopy);
        MoveWindow(hCopy, rx, btnY, wCopy, btnH, TRUE);
    }
}

void SyncLogWindowText(HWND hwnd, LogWindowData* data, bool force) {
    if (!data) return;
    auto [txt, ver] = GetProfileLogSnapshot(data->profileId);
    if (!force && ver == data->lastVersion) return;
    data->lastVersion = ver;

    HWND hEd = GetDlgItem(hwnd, IDC_LOG_EDIT);
    if (!hEd) return;
    const wchar_t* display = txt.empty()
        ? L"(Chưa có log nào. Hãy nhấn \"Chạy\" trên tiến trình để xem đầu ra stdout/stderr tại đây.)"
        : txt.c_str();
    SetWindowTextW(hEd, display);
    int len = GetWindowTextLengthW(hEd);
    SendMessageW(hEd, EM_SETSEL, static_cast<WPARAM>(len), static_cast<LPARAM>(len));
    SendMessageW(hEd, EM_SCROLLCARET, 0, 0);
}

LRESULT CALLBACK LogViewerWndProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    auto* data = reinterpret_cast<LogWindowData*>(GetWindowLongPtrW(hwnd, GWLP_USERDATA));

    switch (msg) {
        case WM_CREATE: {
            auto* cs = reinterpret_cast<CREATESTRUCTW*>(lParam);
            data = reinterpret_cast<LogWindowData*>(cs->lpCreateParams);
            SetWindowLongPtrW(hwnd, GWLP_USERDATA, reinterpret_cast<LONG_PTR>(data));

            ApplyWindowMicaAndTheme(hwnd, data->pal.isDark, false);

            UINT dpi = GetWindowDpiSafe(hwnd);
            data->hFontMono = CreateFontW(
                -ScaleDpi(13, dpi), 0, 0, 0, FW_NORMAL, FALSE, FALSE, FALSE,
                DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
                CLEARTYPE_QUALITY, FIXED_PITCH | FF_MODERN, L"Consolas");
            data->hFontUi = CreateFontW(
                -ScaleDpi(13, dpi), 0, 0, 0, FW_NORMAL, FALSE, FALSE, FALSE,
                DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
                CLEARTYPE_QUALITY, DEFAULT_PITCH | FF_DONTCARE, L"Segoe UI");
            data->hBgBrush    = CreateSolidBrush(data->pal.dlgBgRef);
            data->hLogBgBrush = CreateSolidBrush(data->pal.isDark ? RGB(24, 24, 24) : RGB(255, 255, 255));

            HWND hEd = CreateWindowExW(
                0, L"EDIT", L"",
                WS_CHILD | WS_VISIBLE | WS_VSCROLL | WS_HSCROLL |
                ES_MULTILINE | ES_READONLY | ES_AUTOVSCROLL | ES_AUTOHSCROLL,
                0, 0, 100, 100,
                hwnd, reinterpret_cast<HMENU>(static_cast<INT_PTR>(IDC_LOG_EDIT)), nullptr, nullptr);
            SendMessageW(hEd, WM_SETFONT, reinterpret_cast<WPARAM>(data->hFontMono), TRUE);
            SendMessageW(hEd, EM_SETLIMITTEXT, 0, 0);
            SendMessageW(hEd, EM_SETMARGINS, EC_LEFTMARGIN | EC_RIGHTMARGIN,
                         MAKELPARAM(ScaleDpi(8, dpi), ScaleDpi(8, dpi)));

            CreateWindowW(L"BUTTON", L"Sao chép log", WS_CHILD | WS_VISIBLE | WS_TABSTOP | BS_OWNERDRAW,
                          0, 0, 100, 32, hwnd, reinterpret_cast<HMENU>(static_cast<INT_PTR>(IDC_LOG_BTN_COPY)), nullptr, nullptr);
            CreateWindowW(L"BUTTON", L"Xóa log", WS_CHILD | WS_VISIBLE | WS_TABSTOP | BS_OWNERDRAW,
                          0, 0, 90, 32, hwnd, reinterpret_cast<HMENU>(static_cast<INT_PTR>(IDC_LOG_BTN_CLEAR)), nullptr, nullptr);
            CreateWindowW(L"BUTTON", L"Đóng", WS_CHILD | WS_VISIBLE | WS_TABSTOP | BS_OWNERDRAW,
                          0, 0, 88, 32, hwnd, reinterpret_cast<HMENU>(static_cast<INT_PTR>(IDC_LOG_BTN_CLOSE)), nullptr, nullptr);

            LayoutLogWindowControls(hwnd);
            SyncLogWindowText(hwnd, data, true);
            SetTimer(hwnd, kTimerLogRefreshId, 700, nullptr);
            return 0;
        }

        case WM_SIZE:
            LayoutLogWindowControls(hwnd);
            return 0;

        case WM_TIMER:
            if (wParam == kTimerLogRefreshId) {
                SyncLogWindowText(hwnd, data, false);
            }
            return 0;

        case WM_DRAWITEM: {
            if (!data) break;
            auto* dis = reinterpret_cast<DRAWITEMSTRUCT*>(lParam);
            UINT dpi  = GetWindowDpiSafe(hwnd);
            if (dis->CtlID == IDC_LOG_BTN_COPY) {
                DrawThemedOwnerButton(dis, data->pal, true, data->hFontUi, dpi);
                return TRUE;
            }
            if (dis->CtlID == IDC_LOG_BTN_CLEAR || dis->CtlID == IDC_LOG_BTN_CLOSE) {
                DrawThemedOwnerButton(dis, data->pal, false, data->hFontUi, dpi);
                return TRUE;
            }
            break;
        }

        case WM_CTLCOLORSTATIC:
        case WM_CTLCOLOREDIT: {
            if (!data) break;
            HDC hdc = reinterpret_cast<HDC>(wParam);
            HWND hCtrl = reinterpret_cast<HWND>(lParam);
            if (GetDlgCtrlID(hCtrl) == IDC_LOG_EDIT) {
                SetTextColor(hdc, data->pal.isDark ? RGB(230, 232, 238) : RGB(28, 28, 32));
                SetBkColor(hdc, data->pal.isDark ? RGB(24, 24, 24) : RGB(255, 255, 255));
                return reinterpret_cast<LRESULT>(data->hLogBgBrush);
            }
            SetTextColor(hdc, data->pal.textPrimaryRef);
            SetBkColor(hdc, data->pal.dlgBgRef);
            return reinterpret_cast<LRESULT>(data->hBgBrush);
        }

        case WM_ERASEBKGND: {
            if (data && data->hBgBrush) {
                RECT rc{};
                GetClientRect(hwnd, &rc);
                FillRect(reinterpret_cast<HDC>(wParam), &rc, data->hBgBrush);
                return 1;
            }
            break;
        }

        case WM_COMMAND: {
            if (!data) break;
            int id = LOWORD(wParam);
            if (id == IDC_LOG_BTN_COPY) {
                auto [txt, ver] = GetProfileLogSnapshot(data->profileId);
                if (OpenClipboard(hwnd)) {
                    EmptyClipboard();
                    size_t bytes = (txt.size() + 1) * sizeof(wchar_t);
                    HGLOBAL hMem = GlobalAlloc(GMEM_MOVEABLE, bytes);
                    if (hMem) {
                        void* ptr = GlobalLock(hMem);
                        if (ptr) {
                            memcpy(ptr, txt.c_str(), bytes);
                            GlobalUnlock(hMem);
                            SetClipboardData(CF_UNICODETEXT, hMem);
                        } else {
                            GlobalFree(hMem);
                        }
                    }
                    CloseClipboard();
                }
                return 0;
            }
            if (id == IDC_LOG_BTN_CLEAR) {
                ClearProfileLog(data->profileId);
                SyncLogWindowText(hwnd, data, true);
                return 0;
            }
            if (id == IDC_LOG_BTN_CLOSE || id == IDCANCEL) {
                DestroyWindow(hwnd);
                return 0;
            }
            break;
        }

        case WM_CLOSE:
            DestroyWindow(hwnd);
            return 0;

        case WM_DESTROY:
            KillTimer(hwnd, kTimerLogRefreshId);
            if (g_logHwnd.load() == hwnd) g_logHwnd.store(nullptr);
            if (data) {
                if (data->hFontMono) DeleteObject(data->hFontMono);
                if (data->hFontUi) DeleteObject(data->hFontUi);
                if (data->hBgBrush) DeleteObject(data->hBgBrush);
                if (data->hLogBgBrush) DeleteObject(data->hLogBgBrush);
                delete data;
                SetWindowLongPtrW(hwnd, GWLP_USERDATA, 0);
            }
            return 0;
    }
    return DefWindowProcW(hwnd, msg, wParam, lParam);
}

void OpenProcessLogWindow(HWND parent, const std::wstring& profileId, const std::wstring& profileName, const ThemePalette& pal) {
    HWND existing = g_logHwnd.load();
    if (existing && IsWindow(existing)) {
        DestroyWindow(existing);
    }

    const wchar_t* clsName = L"WhStartupLogViewerCls_v5";
    HINSTANCE hInst = GetModHInstance();
    WNDCLASSEXW wc{};
    wc.cbSize        = sizeof(wc);
    wc.lpfnWndProc   = LogViewerWndProc;
    wc.hInstance     = hInst;
    wc.hCursor       = LoadCursorW(nullptr, IDC_ARROW);
    wc.hIcon         = LoadIconW(nullptr, IDI_APPLICATION);
    wc.lpszClassName = clsName;
    RegisterClassExW(&wc);

    auto* data        = new LogWindowData();
    data->profileId   = profileId;
    data->profileName = profileName;
    data->pal         = pal;

    UINT dpi = GetWindowDpiSafe(parent);
    int w = ScaleDpi(760, dpi);
    int h = ScaleDpi(480, dpi);

    RECT prc{};
    GetWindowRect(parent, &prc);
    int x = prc.left + (prc.right - prc.left - w) / 2;
    int y = prc.top + (prc.bottom - prc.top - h) / 2;

    std::wstring title = L"Log tiến trình — " + profileName;
    HWND hLog = CreateWindowExW(
        0, clsName, title.c_str(),
        WS_OVERLAPPEDWINDOW | WS_VISIBLE | WS_CLIPCHILDREN,
        x, y, w, h,
        parent, nullptr, hInst, data);
    g_logHwnd.store(hLog);
    if (hLog) {
        SetForegroundWindow(hLog);
    } else {
        delete data;
    }
}

// ============================================================================
// Direct2D + DirectWrite Native WinUI 3 Mica Renderer (Exact Windows 11 Look)
// ============================================================================
struct D2DResources {
    ID2D1Factory*          d2dFactory    = nullptr;
    IDWriteFactory*        dwriteFactory = nullptr;
    ID2D1DCRenderTarget*   rt            = nullptr;
    ID2D1SolidColorBrush*  brush         = nullptr;

    IDWriteTextFormat*     fmtTitle      = nullptr;
    IDWriteTextFormat*     fmtSection    = nullptr;
    IDWriteTextFormat*     fmtBody       = nullptr;
    IDWriteTextFormat*     fmtBodyCenter = nullptr;
    IDWriteTextFormat*     fmtBodyRight  = nullptr;
    IDWriteTextFormat*     fmtBtnStrong  = nullptr;
    IDWriteTextFormat*     fmtCaption    = nullptr;
    IDWriteTextFormat*     fmtIconCard   = nullptr;
    IDWriteTextFormat*     fmtIconNav    = nullptr;
    IDWriteTextFormat*     fmtIconCenter = nullptr;

    bool EnsureInitialized() {
        if (rt && brush && fmtBody) return true;

        if (!d2dFactory) {
            if (FAILED(D2D1CreateFactory(D2D1_FACTORY_TYPE_SINGLE_THREADED, &d2dFactory))) {
                return false;
            }
        }
        if (!dwriteFactory) {
            if (FAILED(DWriteCreateFactory(
                    DWRITE_FACTORY_TYPE_SHARED,
                    __uuidof(IDWriteFactory),
                    reinterpret_cast<IUnknown**>(&dwriteFactory)))) {
                return false;
            }
        }
        if (!rt) {
            D2D1_RENDER_TARGET_PROPERTIES props{};
            props.type        = D2D1_RENDER_TARGET_TYPE_DEFAULT;
            props.pixelFormat = D2D1_PIXEL_FORMAT{DXGI_FORMAT_B8G8R8A8_UNORM, D2D1_ALPHA_MODE_PREMULTIPLIED};
            props.dpiX        = 96.0f;
            props.dpiY        = 96.0f;
            props.usage       = D2D1_RENDER_TARGET_USAGE_NONE;
            props.minLevel    = D2D1_FEATURE_LEVEL_DEFAULT;
            if (FAILED(d2dFactory->CreateDCRenderTarget(&props, &rt))) {
                return false;
            }
            rt->SetAntialiasMode(D2D1_ANTIALIAS_MODE_PER_PRIMITIVE);
            // Grayscale antialiasing is required for crisp WinUI 3 text on transparent Mica surfaces
            rt->SetTextAntialiasMode(D2D1_TEXT_ANTIALIAS_MODE_GRAYSCALE);
        }
        if (!brush) {
            if (FAILED(rt->CreateSolidColorBrush(D2D1_COLOR_F{1.0f, 1.0f, 1.0f, 1.0f}, &brush))) {
                return false;
            }
        }

        // Resolve authentic Windows 11 DirectWrite families
        auto pickFamily = [&](std::initializer_list<const wchar_t*> candidates) -> const wchar_t* {
            IDWriteFontCollection* col = nullptr;
            if (SUCCEEDED(dwriteFactory->GetSystemFontCollection(&col, FALSE)) && col) {
                for (const wchar_t* name : candidates) {
                    UINT32 idx = 0;
                    BOOL exists = FALSE;
                    if (SUCCEEDED(col->FindFamilyName(name, &idx, &exists)) && exists) {
                        col->Release();
                        return name;
                    }
                }
                col->Release();
            }
            return L"Segoe UI";
        };

        const wchar_t* displayFont = pickFamily({L"Segoe UI Variable Display", L"Segoe UI Variable", L"Segoe UI"});
        const wchar_t* textFont    = pickFamily({L"Segoe UI Variable Text", L"Segoe UI Variable", L"Segoe UI"});
        const wchar_t* smallFont   = pickFamily({L"Segoe UI Variable Small", L"Segoe UI Variable Text", L"Segoe UI Variable", L"Segoe UI"});
        const wchar_t* iconFont    = pickFamily({L"Segoe Fluent Icons", L"Segoe MDL2 Assets"});

        auto makeFmt = [&](const wchar_t* family, float dipSize, DWRITE_FONT_WEIGHT weight,
                           DWRITE_TEXT_ALIGNMENT align, bool ellipsis) -> IDWriteTextFormat* {
            IDWriteTextFormat* fmt = nullptr;
            if (FAILED(dwriteFactory->CreateTextFormat(
                    family, nullptr, weight, DWRITE_FONT_STYLE_NORMAL, DWRITE_FONT_STRETCH_NORMAL,
                    dipSize, L"vi-VN", &fmt))) {
                return nullptr;
            }
            fmt->SetTextAlignment(align);
            fmt->SetParagraphAlignment(DWRITE_PARAGRAPH_ALIGNMENT_CENTER);
            fmt->SetWordWrapping(DWRITE_WORD_WRAPPING_NO_WRAP);
            if (ellipsis) {
                DWRITE_TRIMMING trim{DWRITE_TRIMMING_GRANULARITY_CHARACTER, 0, 0};
                IDWriteInlineObject* sign = nullptr;
                if (SUCCEEDED(dwriteFactory->CreateEllipsisTrimmingSign(fmt, &sign)) && sign) {
                    fmt->SetTrimming(&trim, sign);
                    sign->Release();
                } else {
                    fmt->SetTrimming(&trim, nullptr);
                }
            }
            return fmt;
        };

        // Exact Windows 11 Settings WinUI 3 Type Ramp (in DIPs)
        if (!fmtTitle)      fmtTitle      = makeFmt(displayFont, 28.0f, DWRITE_FONT_WEIGHT_SEMI_BOLD, DWRITE_TEXT_ALIGNMENT_LEADING,  true);
        if (!fmtSection)    fmtSection    = makeFmt(textFont,    14.0f, DWRITE_FONT_WEIGHT_SEMI_BOLD, DWRITE_TEXT_ALIGNMENT_LEADING,  true);
        if (!fmtBody)       fmtBody       = makeFmt(textFont,    14.0f, DWRITE_FONT_WEIGHT_NORMAL,    DWRITE_TEXT_ALIGNMENT_LEADING,  true);
        if (!fmtBodyCenter) fmtBodyCenter = makeFmt(textFont,    14.0f, DWRITE_FONT_WEIGHT_NORMAL,    DWRITE_TEXT_ALIGNMENT_CENTER,   true);
        if (!fmtBodyRight)  fmtBodyRight  = makeFmt(textFont,    14.0f, DWRITE_FONT_WEIGHT_NORMAL,    DWRITE_TEXT_ALIGNMENT_TRAILING, false);
        if (!fmtBtnStrong)  fmtBtnStrong  = makeFmt(textFont,    14.0f, DWRITE_FONT_WEIGHT_SEMI_BOLD, DWRITE_TEXT_ALIGNMENT_CENTER,   true);
        if (!fmtCaption)    fmtCaption    = makeFmt(smallFont,   12.0f, DWRITE_FONT_WEIGHT_NORMAL,    DWRITE_TEXT_ALIGNMENT_LEADING,  true);
        if (!fmtIconCard)   fmtIconCard   = makeFmt(iconFont,    18.0f, DWRITE_FONT_WEIGHT_NORMAL,    DWRITE_TEXT_ALIGNMENT_LEADING,  false);
        if (!fmtIconNav)    fmtIconNav    = makeFmt(iconFont,    16.0f, DWRITE_FONT_WEIGHT_NORMAL,    DWRITE_TEXT_ALIGNMENT_LEADING,  false);
        if (!fmtIconCenter) fmtIconCenter = makeFmt(iconFont,    18.0f, DWRITE_FONT_WEIGHT_NORMAL,    DWRITE_TEXT_ALIGNMENT_CENTER,   false);

        return fmtTitle && fmtSection && fmtBody && fmtCaption && fmtIconCard;
    }

    void ReleaseAll() {
        SafeRelease(fmtTitle);
        SafeRelease(fmtSection);
        SafeRelease(fmtBody);
        SafeRelease(fmtBodyCenter);
        SafeRelease(fmtBodyRight);
        SafeRelease(fmtBtnStrong);
        SafeRelease(fmtCaption);
        SafeRelease(fmtIconCard);
        SafeRelease(fmtIconNav);
        SafeRelease(fmtIconCenter);
        SafeRelease(brush);
        SafeRelease(rt);
        SafeRelease(dwriteFactory);
        SafeRelease(d2dFactory);
    }
};

D2DResources g_d2d;

enum class NavTab {
    Overview     = 0,
    Processes    = 1,
    RamOptimizer = 2,
    Settings     = 3
};

enum class HitActionType {
    None,
    NavSelect,
    ToggleDemoMode,
    ToggleAutoTrim,
    ToggleAutoBrowser,
    ToggleStopOnUnload,
    SetThemeMode,
    CycleThemeQuick,
    SetHotkeyPreset,
    StartAll,
    StopAll,
    TrimAllRam,
    AddProfile,
    OpenConfigFile,
    ProfileToggleAutoStart,
    ProfileStartStop,
    ProfileOpenWeb,
    ProfileViewLog,
    ProfileEdit,
    ProfileDelete,
    CycleBootDelay,
    CycleTrimInterval,
    RestartManager
};

struct HitRegion {
    D2D1_RECT_F   rect;
    HitActionType type  = HitActionType::None;
    int           index = -1;
};

struct UiState {
    NavTab                 activeTab  = NavTab::Overview;
    float                  scrollY    = 0.0f;
    float                  maxScrollY = 0.0f;
    D2D1_POINT_2F          mouseDip{-1.0f, -1.0f};
    std::vector<HitRegion> hitRegions;
};

UiState g_ui;

D2D1_RECT_F MakeRect(float x, float y, float w, float h) {
    return D2D1_RECT_F{x, y, x + w, y + h};
}

bool PointInD2DRect(const D2D1_RECT_F& rc, D2D1_POINT_2F pt) {
    return pt.x >= rc.left && pt.x <= rc.right && pt.y >= rc.top && pt.y <= rc.bottom;
}

void D2DFillRoundRect(const D2D1_RECT_F& rc, float r, const D2D1_COLOR_F& fill, const D2D1_COLOR_F* border = nullptr) {
    D2D1_ROUNDED_RECT rr{rc, r, r};
    g_d2d.brush->SetColor(fill);
    g_d2d.rt->FillRoundedRectangle(&rr, g_d2d.brush);
    if (border) {
        g_d2d.brush->SetColor(*border);
        g_d2d.rt->DrawRoundedRectangle(&rr, g_d2d.brush, 1.0f);
    }
}

void D2DDrawText(const wchar_t* text, IDWriteTextFormat* fmt, const D2D1_RECT_F& rc, const D2D1_COLOR_F& color) {
    if (!text || !fmt) return;
    g_d2d.brush->SetColor(color);
    g_d2d.rt->DrawText(
        text, static_cast<UINT32>(wcslen(text)),
        fmt, &rc, g_d2d.brush,
        D2D1_DRAW_TEXT_OPTIONS_CLIP, DWRITE_MEASURING_MODE_NATURAL);
}

void D2DDrawToggleSwitch(const ThemePalette& pal, const D2D1_RECT_F& rc, bool isOn, bool hovered) {
    float h = rc.bottom - rc.top;
    float r = h * 0.5f;

    D2D1_RECT_F lblRc{rc.left - 48.0f, rc.top, rc.left - 12.0f, rc.bottom};
    D2DDrawText(isOn ? L"Bật" : L"Tắt", g_d2d.fmtBodyRight, lblRc, pal.textPrimary);

    if (isOn) {
        D2DFillRoundRect(rc, r, hovered ? pal.accentHover : pal.accent);
        float knobR = (h - 8.0f) * 0.5f;
        D2D1_ELLIPSE ell{{rc.right - knobR - 4.0f, rc.top + h * 0.5f}, knobR, knobR};
        g_d2d.brush->SetColor(pal.toggleOnKnob);
        g_d2d.rt->FillEllipse(&ell, g_d2d.brush);
    } else {
        D2DFillRoundRect(rc, r, hovered ? pal.toggleOffHover : pal.toggleOffBg, &pal.toggleOffBorder);
        float knobR = (h - 8.0f) * 0.5f;
        D2D1_ELLIPSE ell{{rc.left + knobR + 4.0f, rc.top + h * 0.5f}, knobR, knobR};
        g_d2d.brush->SetColor(pal.toggleOffKnob);
        g_d2d.rt->FillEllipse(&ell, g_d2d.brush);
    }
}

void D2DDrawButton(const ThemePalette& pal, const D2D1_RECT_F& rc, const wchar_t* text, bool accent, bool hovered) {
    D2D1_COLOR_F bg = accent ? (hovered ? pal.accentHover : pal.accent) : (hovered ? pal.btnHover : pal.btnBg);
    D2D1_COLOR_F bd = accent ? bg : pal.btnBorder;
    D2DFillRoundRect(rc, 4.0f, bg, &bd);
    D2DDrawText(text, accent ? g_d2d.fmtBtnStrong : g_d2d.fmtBodyCenter, rc, accent ? pal.accentText : pal.textPrimary);
}

void DrawWinUI3Window(HWND hwnd, HDC hdc) {
    RECT clientRc{};
    GetClientRect(hwnd, &clientRc);
    int width  = clientRc.right - clientRc.left;
    int height = clientRc.bottom - clientRc.top;
    if (width <= 0 || height <= 0) return;

    if (!g_d2d.EnsureInitialized()) return;

    AppConfig cfg;
    std::vector<ProcessProfile> profiles;
    {
        std::lock_guard<std::mutex> lock(g_stateMutex);
        cfg      = g_config;
        profiles = g_profiles;
    }

    ThemePalette pal = GetThemePalette(ResolveIsDarkMode(cfg.themeMode));

    UINT dpi    = GetWindowDpiSafe(hwnd);
    float scale = static_cast<float>(dpi) / 96.0f;
    float dipW  = static_cast<float>(width) / scale;
    float dipH  = static_cast<float>(height) / scale;

    // 32-bit premultiplied-alpha DIBSection preserves per-pixel alpha for real Windows 11 Mica blur
    BITMAPINFO bmi{};
    bmi.bmiHeader.biSize        = sizeof(BITMAPINFOHEADER);
    bmi.bmiHeader.biWidth       = width;
    bmi.bmiHeader.biHeight      = -height; // top-down
    bmi.bmiHeader.biPlanes      = 1;
    bmi.bmiHeader.biBitCount    = 32;
    bmi.bmiHeader.biCompression = BI_RGB;

    void* dibBits = nullptr;
    HDC memDC     = CreateCompatibleDC(hdc);
    HBITMAP dib   = CreateDIBSection(memDC, &bmi, DIB_RGB_COLORS, &dibBits, nullptr, 0);
    if (!dib) {
        DeleteDC(memDC);
        return;
    }
    HGDIOBJ oldBmp = SelectObject(memDC, dib);

    g_d2d.rt->SetDpi(static_cast<float>(dpi), static_cast<float>(dpi));
    if (SUCCEEDED(g_d2d.rt->BindDC(memDC, &clientRc))) {
        g_d2d.rt->BeginDraw();
        // Fully transparent clear so real Windows 11 DWM Mica wallpaper blur shines through seamlessly
        g_d2d.rt->Clear(D2D1_COLOR_F{0.0f, 0.0f, 0.0f, 0.0f});

        g_ui.hitRegions.clear();

        double totalRamMb = 0.0;
        int runningCount  = 0;
        for (const auto& p : profiles) {
            if (p.running) {
                runningCount++;
                totalRamMb += p.ramMb;
            }
        }

        const float sidebarW = 280.0f;

        // Left Sidebar (Seamless over Mica — no hard vertical divider, matching Windows 11 Settings)
        {
            D2D1_RECT_F avatarRc = MakeRect(16.0f, 18.0f, 44.0f, 44.0f);
            D2DFillRoundRect(avatarRc, 22.0f, pal.avatarBg, &pal.accent);
            D2DDrawText(L"\xE7F4", g_d2d.fmtIconCenter, avatarRc, pal.accent);

            D2DDrawText(L"Startup Manager", g_d2d.fmtSection, MakeRect(72.0f, 20.0f, sidebarW - 84.0f, 20.0f), pal.textPrimary);
            D2DDrawText(g_isExplorerProcess ? L"caotu2005 • Explorer" : L"caotu2005 • Windhawk",
                        g_d2d.fmtCaption, MakeRect(72.0f, 40.0f, sidebarW - 84.0f, 18.0f), pal.textSecondary);

            struct NavDef {
                NavTab         tab;
                const wchar_t* glyph;
                const wchar_t* label;
            };
            NavDef navItems[] = {
                { NavTab::Overview,     L"\xE80F", L"Tổng quan" },
                { NavTab::Processes,    L"\xE756", L"Tiến trình khởi động" },
                { NavTab::RamOptimizer, L"\xE9D9", L"Tối ưu hóa RAM" },
                { NavTab::Settings,     L"\xE713", L"Cài đặt hệ thống" }
            };

            float ny = 84.0f;
            for (int i = 0; i < 4; ++i) {
                D2D1_RECT_F itemRc = MakeRect(12.0f, ny, sidebarW - 24.0f, 36.0f);
                bool selected = (g_ui.activeTab == navItems[i].tab);
                bool hovered  = PointInD2DRect(itemRc, g_ui.mouseDip);

                if (selected) {
                    D2DFillRoundRect(itemRc, 4.0f, pal.navSelected);
                    D2DFillRoundRect(MakeRect(itemRc.left + 1.0f, itemRc.top + 10.0f, 3.0f, 16.0f), 1.5f, pal.accent);
                } else if (hovered) {
                    D2DFillRoundRect(itemRc, 4.0f, pal.navHover);
                }

                D2DDrawText(navItems[i].glyph, g_d2d.fmtIconNav,
                            MakeRect(itemRc.left + 14.0f, itemRc.top, 22.0f, 36.0f),
                            selected ? pal.accent : pal.textSecondary);
                D2DDrawText(navItems[i].label, g_d2d.fmtBody,
                            MakeRect(itemRc.left + 44.0f, itemRc.top, (itemRc.right - itemRc.left) - 52.0f, 36.0f),
                            pal.textPrimary);

                g_ui.hitRegions.push_back({itemRc, HitActionType::NavSelect, i});
                ny += 40.0f;
            }

            // Quick Light/Dark/System Theme Pill
            D2D1_RECT_F themeBtnRc = MakeRect(12.0f, dipH - 116.0f, sidebarW - 24.0f, 34.0f);
            bool themeHover = PointInD2DRect(themeBtnRc, g_ui.mouseDip);
            D2DFillRoundRect(themeBtnRc, 4.0f, themeHover ? pal.cardHover : pal.cardBg, &pal.cardBorder);

            const wchar_t* themeIcon  = pal.isDark ? L"\xE708" : L"\xE706";
            const wchar_t* themeLabel = (cfg.themeMode == ThemeMode::System)
                ? (pal.isDark ? L"Giao diện: Hệ thống (Tối)" : L"Giao diện: Hệ thống (Sáng)")
                : (cfg.themeMode == ThemeMode::Dark ? L"Giao diện: Tối" : L"Giao diện: Sáng");
            D2DDrawText(themeIcon, g_d2d.fmtIconNav, MakeRect(themeBtnRc.left + 12.0f, themeBtnRc.top, 20.0f, 34.0f), pal.accent);
            D2DDrawText(themeLabel, g_d2d.fmtCaption, MakeRect(themeBtnRc.left + 38.0f, themeBtnRc.top, (themeBtnRc.right - themeBtnRc.left) - 46.0f, 34.0f), pal.textPrimary);
            g_ui.hitRegions.push_back({themeBtnRc, HitActionType::CycleThemeQuick, -1});

            // Status Footer Card
            D2D1_RECT_F footRc = MakeRect(12.0f, dipH - 74.0f, sidebarW - 24.0f, 58.0f);
            D2DFillRoundRect(footRc, 5.0f, pal.cardBg, &pal.cardBorder);

            wchar_t statLine1[64], statLine2[64];
            swprintf(statLine1, 64, L"Đang chạy: %d / %d", runningCount, static_cast<int>(profiles.size()));
            swprintf(statLine2, 64, L"Tổng RAM: %.1f MB", totalRamMb);
            D2DDrawText(statLine1, g_d2d.fmtCaption, MakeRect(footRc.left + 12.0f, footRc.top + 9.0f, (footRc.right - footRc.left) - 24.0f, 18.0f), pal.textPrimary);
            D2DDrawText(statLine2, g_d2d.fmtCaption, MakeRect(footRc.left + 12.0f, footRc.top + 29.0f, (footRc.right - footRc.left) - 24.0f, 18.0f),
                        runningCount > 0 ? pal.greenStatus : pal.textSecondary);
        }

        // Right Content Area (Matching Windows 11 Settings Layout & Card Rhythm)
        float contentX = sidebarW + 28.0f;
        float contentW = min(980.0f, max(320.0f, dipW - contentX - 36.0f));
        float y        = 20.0f - g_ui.scrollY;

        const wchar_t* pageTitle = L"Hệ thống  >  Tổng quan khởi động";
        if (g_ui.activeTab == NavTab::Processes)    pageTitle = L"Hệ thống  >  Tiến trình khởi động";
        if (g_ui.activeTab == NavTab::RamOptimizer) pageTitle = L"Hệ thống  >  Tối ưu hóa RAM";
        if (g_ui.activeTab == NavTab::Settings)     pageTitle = L"Hệ thống  >  Cài đặt hệ thống";

        D2DDrawText(pageTitle, g_d2d.fmtTitle, MakeRect(contentX, y, contentW, 40.0f), pal.textPrimary);
        y += 54.0f;

        auto drawSectionTitle = [&](const wchar_t* title) {
            D2DDrawText(title, g_d2d.fmtSection, MakeRect(contentX, y, contentW, 22.0f), pal.textPrimary);
            y += 28.0f;
        };

        auto drawToggleCard = [&](const wchar_t* glyph, const wchar_t* title, const wchar_t* subtitle,
                                  bool isOn, HitActionType action) {
            float cardH = 66.0f;
            D2D1_RECT_F cardRc = MakeRect(contentX, y, contentW, cardH);
            bool cardHover = PointInD2DRect(cardRc, g_ui.mouseDip);
            D2DFillRoundRect(cardRc, 4.5f, cardHover ? pal.cardHover : pal.cardBg, &pal.cardBorder);

            D2DDrawText(glyph, g_d2d.fmtIconCard, MakeRect(cardRc.left + 18.0f, cardRc.top, 24.0f, cardH), pal.textPrimary);

            D2D1_RECT_F swRc = MakeRect(cardRc.right - 58.0f, cardRc.top + (cardH - 20.0f) * 0.5f, 40.0f, 20.0f);
            float textX = cardRc.left + 56.0f;
            float textW = max(80.0f, (swRc.left - 56.0f) - textX);

            D2DDrawText(title,    g_d2d.fmtBody,    MakeRect(textX, cardRc.top + 13.0f, textW, 20.0f), pal.textPrimary);
            D2DDrawText(subtitle, g_d2d.fmtCaption, MakeRect(textX, cardRc.top + 35.0f, textW, 18.0f), pal.textSecondary);

            D2DDrawToggleSwitch(pal, swRc, isOn, PointInD2DRect(swRc, g_ui.mouseDip));
            g_ui.hitRegions.push_back({swRc, action, -1});

            y += cardH + 4.0f;
        };

        auto drawActionCard = [&](const wchar_t* glyph, const wchar_t* title, const wchar_t* subtitle,
                                  const wchar_t* btnText, bool accentBtn, HitActionType action) {
            float cardH = 66.0f;
            D2D1_RECT_F cardRc = MakeRect(contentX, y, contentW, cardH);
            bool cardHover = PointInD2DRect(cardRc, g_ui.mouseDip);
            D2DFillRoundRect(cardRc, 4.5f, cardHover ? pal.cardHover : pal.cardBg, &pal.cardBorder);

            D2DDrawText(glyph, g_d2d.fmtIconCard, MakeRect(cardRc.left + 18.0f, cardRc.top, 24.0f, cardH), pal.textPrimary);

            float btnW = 120.0f;
            float btnH = 32.0f;
            D2D1_RECT_F btnRc = MakeRect(cardRc.right - btnW - 18.0f, cardRc.top + (cardH - btnH) * 0.5f, btnW, btnH);

            float textX = cardRc.left + 56.0f;
            float textW = max(80.0f, (btnRc.left - 16.0f) - textX);

            D2DDrawText(title,    g_d2d.fmtBody,    MakeRect(textX, cardRc.top + 13.0f, textW, 20.0f), pal.textPrimary);
            D2DDrawText(subtitle, g_d2d.fmtCaption, MakeRect(textX, cardRc.top + 35.0f, textW, 18.0f), pal.textSecondary);

            D2DDrawButton(pal, btnRc, btnText, accentBtn, PointInD2DRect(btnRc, g_ui.mouseDip));
            g_ui.hitRegions.push_back({btnRc, action, -1});

            y += cardH + 4.0f;
        };

        if (g_ui.activeTab == NavTab::Overview) {
            drawSectionTitle(L"Khởi động cùng Windows");
            drawToggleCard(
                L"\xE7E8",
                L"Tự động khởi chạy khi mở máy",
                L"Bật để tự chạy toàn bộ kịch bản đã kích hoạt khi đăng nhập Windows; tắt khi không cần chạy nền",
                cfg.demoModeEnabled,
                HitActionType::ToggleDemoMode);

            drawActionCard(
                L"\xE768",
                L"Khởi chạy nhanh tất cả kịch bản đã bật",
                L"Chạy ngay các tiến trình tự khởi động mà không cần khởi động lại máy",
                L"Chạy ngay",
                true,
                HitActionType::StartAll);

            drawActionCard(
                L"\xE71A",
                L"Dừng toàn bộ tiến trình đang chạy",
                L"Đóng sạch cây tiến trình con qua Job Object, giải phóng hoàn toàn RAM",
                L"Dừng tất cả",
                false,
                HitActionType::StopAll);

            y += 18.0f;
            drawSectionTitle(L"Tối ưu hóa bộ nhớ nhanh");
            drawToggleCard(
                L"\xE9D9",
                L"Tự động giải phóng RAM nhàn rỗi (Working Set Trim)",
                L"Thu hồi bộ nhớ vật lý không sử dụng định kỳ cho các tiến trình đang quản lý",
                cfg.autoTrimRam,
                HitActionType::ToggleAutoTrim);

            drawActionCard(
                L"\xE74D",
                L"Giải phóng RAM ngay lập tức",
                L"Thực hiện Trim Working Set tức thì cho toàn bộ tiến trình đang quản lý",
                L"Tối ưu RAM",
                false,
                HitActionType::TrimAllRam);
        } else if (g_ui.activeTab == NavTab::Processes) {
            drawSectionTitle(L"Danh sách kịch bản tiến trình");
            drawActionCard(
                L"\xE710",
                L"Thêm kịch bản tiến trình mới",
                L"Thiết lập thư mục làm việc, chuỗi lệnh thực thi tuần tự (CMD / PowerShell) và cổng dịch vụ",
                L"+ Thêm mới",
                true,
                HitActionType::AddProfile);

            y += 6.0f;
            for (int i = 0; i < static_cast<int>(profiles.size()); ++i) {
                const auto& p = profiles[i];

                struct CardBtnSpec {
                    const wchar_t* label;
                    float          w;
                    bool           accent;
                    HitActionType  action;
                };
                std::vector<CardBtnSpec> btns;
                btns.push_back({ p.running ? L"Dừng" : L"Chạy", 72.0f, !p.running, HitActionType::ProfileStartStop });
                if (p.localhostPort > 0) {
                    btns.push_back({ L"Mở Localhost", 104.0f, false, HitActionType::ProfileOpenWeb });
                }
                btns.push_back({ L"Xem log", 74.0f, false, HitActionType::ProfileViewLog });
                btns.push_back({ L"Sửa",     60.0f, false, HitActionType::ProfileEdit });
                btns.push_back({ L"Xóa",     60.0f, false, HitActionType::ProfileDelete });

                // Tính trước vị trí các nút và tự động xuống dòng khi cửa sổ thu hẹp
                float btnStartX = contentX + 56.0f;
                float btnMaxR   = contentX + contentW - 18.0f;
                float btnGapX   = 8.0f;
                float btnGapY   = 6.0f;
                float bh        = 28.0f;

                std::vector<D2D1_RECT_F> btnRects;
                btnRects.reserve(btns.size());
                float cx  = btnStartX;
                float cy  = y + 76.0f;
                int rows  = 1;
                for (const auto& b : btns) {
                    float bw = min(b.w, max(48.0f, btnMaxR - btnStartX));
                    if (cx > btnStartX && cx + bw > btnMaxR) {
                        cx = btnStartX;
                        cy += bh + btnGapY;
                        ++rows;
                    }
                    btnRects.push_back(MakeRect(cx, cy, bw, bh));
                    cx += bw + btnGapX;
                }

                float cardH = 114.0f + static_cast<float>(rows - 1) * (bh + btnGapY);
                D2D1_RECT_F cardRc = MakeRect(contentX, y, contentW, cardH);
                D2DFillRoundRect(cardRc, 4.5f, pal.cardBg, &pal.cardBorder);

                D2DDrawText(L"\xE756", g_d2d.fmtIconCard, MakeRect(cardRc.left + 18.0f, cardRc.top + 12.0f, 24.0f, 24.0f),
                            p.running ? pal.greenStatus : pal.accent);

                D2D1_RECT_F swRc = MakeRect(cardRc.right - 58.0f, cardRc.top + 15.0f, 40.0f, 20.0f);
                float textX    = cardRc.left + 56.0f;
                float titleW   = max(80.0f, (swRc.left - 56.0f) - textX);
                float fullTxtW = max(80.0f, contentW - 74.0f);

                D2DDrawText(p.name.c_str(), g_d2d.fmtBody, MakeRect(textX, cardRc.top + 12.0f, titleW, 20.0f), pal.textPrimary);

                std::wstring cmdPreview;
                if (p.commands.empty() || TrimWhitespace(p.commands[0]).empty()) {
                    cmdPreview = L"(Chưa nhập lệnh thực thi)";
                } else if (p.commands.size() == 1) {
                    cmdPreview = p.commands[0];
                } else {
                    cmdPreview = p.commands[0] + L"   →   (+" + std::to_wstring(p.commands.size() - 1) + L" lệnh tiếp)";
                }
                D2DDrawText(cmdPreview.c_str(), g_d2d.fmtCaption, MakeRect(textX, cardRc.top + 34.0f, fullTxtW, 18.0f), pal.textSecondary);
                D2DDrawText(p.statusText.c_str(), g_d2d.fmtCaption, MakeRect(textX, cardRc.top + 52.0f, fullTxtW, 18.0f),
                            p.running ? pal.greenStatus : pal.textSecondary);

                D2DDrawToggleSwitch(pal, swRc, p.autoStart, PointInD2DRect(swRc, g_ui.mouseDip));
                g_ui.hitRegions.push_back({swRc, HitActionType::ProfileToggleAutoStart, i});

                for (size_t bi = 0; bi < btns.size(); ++bi) {
                    D2DDrawButton(pal, btnRects[bi], btns[bi].label, btns[bi].accent, PointInD2DRect(btnRects[bi], g_ui.mouseDip));
                    g_ui.hitRegions.push_back({btnRects[bi], btns[bi].action, i});
                }

                y += cardH + 6.0f;
            }
        } else if (g_ui.activeTab == NavTab::RamOptimizer) {
            drawSectionTitle(L"Cơ chế tiết kiệm RAM chủ động");
            drawToggleCard(
                L"\xE9D9",
                L"Tự động Trim Working Set định kỳ",
                L"Giảm lượng RAM vật lý mà các tiến trình nền chiếm giữ khi nhàn rỗi",
                cfg.autoTrimRam,
                HitActionType::ToggleAutoTrim);

            wchar_t intBuf[64];
            swprintf(intBuf, 64, L"%d giây", cfg.trimIntervalSeconds);
            drawActionCard(
                L"\xE823",
                L"Chu kỳ thu hồi RAM tự động",
                L"Nhấp để xoay vòng chu kỳ (30s / 60s / 120s / 300s)",
                intBuf,
                false,
                HitActionType::CycleTrimInterval);

            drawActionCard(
                L"\xE74D",
                L"Giải phóng RAM ngay bây giờ",
                L"Thu hồi các trang nhớ nhàn rỗi của mọi tiến trình con đang chạy",
                L"Trim ngay",
                true,
                HitActionType::TrimAllRam);

            y += 18.0f;
            drawSectionTitle(L"Mức tiêu thụ RAM hiện tại");
            if (profiles.empty()) {
                D2DDrawText(L"Chưa có tiến trình nào được cấu hình.", g_d2d.fmtCaption, MakeRect(contentX, y, contentW, 20.0f), pal.textSecondary);
                y += 26.0f;
            } else {
                for (const auto& p : profiles) {
                    float cardH = 60.0f;
                    D2D1_RECT_F cardRc = MakeRect(contentX, y, contentW, cardH);
                    D2DFillRoundRect(cardRc, 4.5f, pal.cardBg, &pal.cardBorder);

                    float tx = cardRc.left + 18.0f;
                    float tw = contentW - 36.0f;
                    D2DDrawText(p.name.c_str(), g_d2d.fmtBody, MakeRect(tx, cardRc.top + 10.0f, tw, 20.0f), pal.textPrimary);

                    wchar_t detail[180];
                    if (p.ramLimitMb > 0) {
                        swprintf(detail, 180, L"Trạng thái: %s  •  Trần RAM: %d MB  •  EcoQoS: %s",
                                 p.statusText.c_str(), p.ramLimitMb, p.ecoMode ? L"Bật" : L"Tắt");
                    } else {
                        swprintf(detail, 180, L"Trạng thái: %s  •  Trần RAM: Không giới hạn  •  EcoQoS: %s",
                                 p.statusText.c_str(), p.ecoMode ? L"Bật" : L"Tắt");
                    }
                    D2DDrawText(detail, g_d2d.fmtCaption, MakeRect(tx, cardRc.top + 32.0f, tw, 18.0f), pal.textSecondary);
                    y += cardH + 4.0f;
                }
            }
        } else if (g_ui.activeTab == NavTab::Settings) {
            drawSectionTitle(L"Giao diện & Cá nhân hóa");
            {
                float cardH = 68.0f;
                D2D1_RECT_F cardRc = MakeRect(contentX, y, contentW, cardH);
                D2DFillRoundRect(cardRc, 4.5f, pal.cardBg, &pal.cardBorder);

                D2DDrawText(L"\xE790", g_d2d.fmtIconCard, MakeRect(cardRc.left + 18.0f, cardRc.top, 24.0f, cardH), pal.textPrimary);

                float btnH      = 30.0f;
                float btnY      = cardRc.top + (cardH - btnH) * 0.5f;
                float wSys      = 88.0f;
                float wDark     = 58.0f;
                float wLit      = 62.0f;
                float gap       = 6.0f;
                float rightEdge = cardRc.right - 18.0f;

                D2D1_RECT_F rcLight = MakeRect(rightEdge - wLit, btnY, wLit, btnH);
                D2D1_RECT_F rcDark  = MakeRect(rcLight.left - gap - wDark, btnY, wDark, btnH);
                D2D1_RECT_F rcSys   = MakeRect(rcDark.left - gap - wSys, btnY, wSys, btnH);

                D2DDrawButton(pal, rcSys,   L"Hệ thống", cfg.themeMode == ThemeMode::System, PointInD2DRect(rcSys, g_ui.mouseDip));
                D2DDrawButton(pal, rcDark,  L"Tối",      cfg.themeMode == ThemeMode::Dark,   PointInD2DRect(rcDark, g_ui.mouseDip));
                D2DDrawButton(pal, rcLight, L"Sáng",     cfg.themeMode == ThemeMode::Light,  PointInD2DRect(rcLight, g_ui.mouseDip));

                float textX = cardRc.left + 56.0f;
                float textW = max(80.0f, (rcSys.left - 16.0f) - textX);
                D2DDrawText(L"Chế độ màu giao diện", g_d2d.fmtBody, MakeRect(textX, cardRc.top + 14.0f, textW, 20.0f), pal.textPrimary);
                D2DDrawText(L"Chuyển đổi giữa chế độ Sáng, Tối hoặc tự động theo Windows 11", g_d2d.fmtCaption, MakeRect(textX, cardRc.top + 36.0f, textW, 18.0f), pal.textSecondary);

                g_ui.hitRegions.push_back({rcSys,   HitActionType::SetThemeMode, static_cast<int>(ThemeMode::System)});
                g_ui.hitRegions.push_back({rcDark,  HitActionType::SetThemeMode, static_cast<int>(ThemeMode::Dark)});
                g_ui.hitRegions.push_back({rcLight, HitActionType::SetThemeMode, static_cast<int>(ThemeMode::Light)});
                y += cardH + 8.0f;
            }

            {
                bool stackButtons = (contentW < 620.0f);
                float cardH = stackButtons ? 104.0f : 68.0f;
                D2D1_RECT_F cardRc = MakeRect(contentX, y, contentW, cardH);
                D2DFillRoundRect(cardRc, 4.5f, pal.cardBg, &pal.cardBorder);

                D2DDrawText(L"\xE765", g_d2d.fmtIconCard, MakeRect(cardRc.left + 18.0f, cardRc.top + (stackButtons ? 14.0f : 0.0f), 24.0f, stackButtons ? 24.0f : cardH), pal.textPrimary);

                float btnH      = 28.0f;
                float wAltM     = 64.0f;
                float wAltTilde = 60.0f;
                float wCtrlAltM = 94.0f;
                float wF9       = 44.0f;
                float gap       = 6.0f;

                D2D1_RECT_F rcAltM{}, rcAltTilde{}, rcCtrlAltM{}, rcF9{};
                float textX = cardRc.left + 56.0f;
                float textW = 0.0f;

                if (stackButtons) {
                    float btnY = cardRc.top + 62.0f;
                    float bx   = textX;
                    rcAltM     = MakeRect(bx, btnY, wAltM, btnH);     bx += wAltM + gap;
                    rcAltTilde = MakeRect(bx, btnY, wAltTilde, btnH); bx += wAltTilde + gap;
                    rcCtrlAltM = MakeRect(bx, btnY, wCtrlAltM, btnH); bx += wCtrlAltM + gap;
                    rcF9       = MakeRect(bx, btnY, wF9, btnH);
                    textW      = max(80.0f, (cardRc.right - 18.0f) - textX);
                } else {
                    float btnY      = cardRc.top + (cardH - btnH) * 0.5f;
                    float rightEdge = cardRc.right - 18.0f;
                    rcF9       = MakeRect(rightEdge - wF9, btnY, wF9, btnH);
                    rcCtrlAltM = MakeRect(rcF9.left - gap - wCtrlAltM, btnY, wCtrlAltM, btnH);
                    rcAltTilde = MakeRect(rcCtrlAltM.left - gap - wAltTilde, btnY, wAltTilde, btnH);
                    rcAltM     = MakeRect(rcAltTilde.left - gap - wAltM, btnY, wAltM, btnH);
                    textW      = max(80.0f, (rcAltM.left - 16.0f) - textX);
                }

                D2DDrawButton(pal, rcAltM,     L"Alt + M",       cfg.hotkeyPreset == HotkeyPreset::AltM,     PointInD2DRect(rcAltM, g_ui.mouseDip));
                D2DDrawButton(pal, rcAltTilde, L"Alt + `",       cfg.hotkeyPreset == HotkeyPreset::AltTilde, PointInD2DRect(rcAltTilde, g_ui.mouseDip));
                D2DDrawButton(pal, rcCtrlAltM, L"Ctrl + Alt + M",cfg.hotkeyPreset == HotkeyPreset::CtrlAltM, PointInD2DRect(rcCtrlAltM, g_ui.mouseDip));
                D2DDrawButton(pal, rcF9,       L"F9",            cfg.hotkeyPreset == HotkeyPreset::F9,       PointInD2DRect(rcF9, g_ui.mouseDip));

                HotkeySpec hkSpec = GetHotkeySpec(cfg.hotkeyPreset);
                int hkMode = g_hotkeyBackendMode.load();
                wchar_t hkSub[160];
                if (hkMode == 1) {
                    swprintf(hkSub, 160, L"Đang bật: %s • Nhấn ở bất kỳ đâu để mở/đóng nhanh cửa sổ", hkSpec.label);
                } else if (hkMode == 2) {
                    swprintf(hkSub, 160, L"Đang bật: %s (Hook dự phòng) • Mở/đóng nhanh từ mọi cửa sổ", hkSpec.label);
                } else {
                    swprintf(hkSub, 160, L"Phím tắt %s đang được kích hoạt lại...", hkSpec.label);
                }

                D2DDrawText(L"Phím tắt mở nhanh giao diện", g_d2d.fmtBody, MakeRect(textX, cardRc.top + 14.0f, textW, 20.0f), pal.textPrimary);
                D2DDrawText(hkSub, g_d2d.fmtCaption, MakeRect(textX, cardRc.top + 36.0f, textW, 18.0f), pal.textSecondary);

                g_ui.hitRegions.push_back({rcAltM,     HitActionType::SetHotkeyPreset, static_cast<int>(HotkeyPreset::AltM)});
                g_ui.hitRegions.push_back({rcAltTilde, HitActionType::SetHotkeyPreset, static_cast<int>(HotkeyPreset::AltTilde)});
                g_ui.hitRegions.push_back({rcCtrlAltM, HitActionType::SetHotkeyPreset, static_cast<int>(HotkeyPreset::CtrlAltM)});
                g_ui.hitRegions.push_back({rcF9,       HitActionType::SetHotkeyPreset, static_cast<int>(HotkeyPreset::F9)});
                y += cardH + 18.0f;
            }

            drawSectionTitle(L"Hành vi khởi động & trình duyệt");

            wchar_t delayBuf[64];
            swprintf(delayBuf, 64, L"%d giây", cfg.bootDelaySeconds);
            drawActionCard(
                L"\xE916",
                L"Độ trễ khi bật máy (Boot Delay)",
                L"Chờ Windows ổn định trước khi khởi chạy kịch bản (0s / 5s / 10s / 20s)",
                delayBuf,
                false,
                HitActionType::CycleBootDelay);

            drawToggleCard(
                L"\xE774",
                L"Tự động mở trình duyệt khi Localhost sẵn sàng",
                L"Kiểm tra cổng localhost (VD: :8501) và tự mở trang web khi sẵn sàng",
                cfg.autoOpenBrowser,
                HitActionType::ToggleAutoBrowser);

            drawToggleCard(
                L"\xE7E8",
                L"Tự động dừng tiến trình khi tắt Mod Windhawk",
                L"Đảm bảo đóng sạch mọi tiến trình con đang chạy ngầm khi bạn vô hiệu hóa Mod",
                cfg.stopProcessesOnUnload,
                HitActionType::ToggleStopOnUnload);

            drawActionCard(
                L"\xE72C",
                L"Khởi động lại trình quản lý (Restart Manager)",
                L"Tải lại cấu hình, làm mới biểu tượng khay hệ thống, phím tắt và giao diện WinUI 3",
                L"Khởi động lại",
                false,
                HitActionType::RestartManager);

            drawActionCard(
                L"\xE8E5",
                L"Mở tệp cấu hình (config.ini)",
                L"Chỉnh sửa thủ công hoặc sao lưu danh sách kịch bản trong %APPDATA%",
                L"Mở tệp INI",
                false,
                HitActionType::OpenConfigFile);
        }

        float totalContentHeight = y + g_ui.scrollY + 24.0f;
        g_ui.maxScrollY = max(0.0f, totalContentHeight - dipH);
        if (g_ui.scrollY > g_ui.maxScrollY) g_ui.scrollY = g_ui.maxScrollY;

        HRESULT hr = g_d2d.rt->EndDraw();
        if (hr == D2DERR_RECREATE_TARGET) {
            g_d2d.ReleaseAll();
        }
    }

    BitBlt(hdc, 0, 0, width, height, memDC, 0, 0, SRCCOPY);
    SelectObject(memDC, oldBmp);
    DeleteObject(dib);
    DeleteDC(memDC);
}

void HandleUiClick(HWND hwnd, D2D1_POINT_2F ptDip) {
    for (const auto& hr : g_ui.hitRegions) {
        if (!PointInD2DRect(hr.rect, ptDip)) continue;

        switch (hr.type) {
            case HitActionType::NavSelect:
                g_ui.activeTab = static_cast<NavTab>(hr.index);
                g_ui.scrollY   = 0.0f;
                break;

            case HitActionType::ToggleDemoMode: {
                std::lock_guard<std::mutex> lock(g_stateMutex);
                g_config.demoModeEnabled = !g_config.demoModeEnabled;
                SaveConfigLocked();
                break;
            }

            case HitActionType::ToggleAutoTrim: {
                std::lock_guard<std::mutex> lock(g_stateMutex);
                g_config.autoTrimRam = !g_config.autoTrimRam;
                SaveConfigLocked();
                break;
            }

            case HitActionType::ToggleAutoBrowser: {
                std::lock_guard<std::mutex> lock(g_stateMutex);
                g_config.autoOpenBrowser = !g_config.autoOpenBrowser;
                SaveConfigLocked();
                break;
            }

            case HitActionType::ToggleStopOnUnload: {
                std::lock_guard<std::mutex> lock(g_stateMutex);
                g_config.stopProcessesOnUnload = !g_config.stopProcessesOnUnload;
                SaveConfigLocked();
                break;
            }

            case HitActionType::SetThemeMode: {
                bool isDark = true;
                {
                    std::lock_guard<std::mutex> lock(g_stateMutex);
                    g_config.themeMode = static_cast<ThemeMode>(hr.index);
                    isDark = ResolveIsDarkMode(g_config.themeMode);
                    SaveConfigLocked();
                }
                ApplyWindowMicaAndTheme(hwnd, isDark, true);
                break;
            }

            case HitActionType::CycleThemeQuick: {
                bool isDark = true;
                {
                    std::lock_guard<std::mutex> lock(g_stateMutex);
                    if (g_config.themeMode == ThemeMode::System) g_config.themeMode = ThemeMode::Dark;
                    else if (g_config.themeMode == ThemeMode::Dark) g_config.themeMode = ThemeMode::Light;
                    else g_config.themeMode = ThemeMode::System;
                    isDark = ResolveIsDarkMode(g_config.themeMode);
                    SaveConfigLocked();
                }
                ApplyWindowMicaAndTheme(hwnd, isDark, true);
                break;
            }

            case HitActionType::SetHotkeyPreset: {
                {
                    std::lock_guard<std::mutex> lock(g_stateMutex);
                    g_config.hotkeyPreset = static_cast<HotkeyPreset>(hr.index);
                    SaveConfigLocked();
                }
                HWND hMsg = g_msgHwnd.load();
                if (hMsg && IsWindow(hMsg)) {
                    PostMessageW(hMsg, WM_APP_RELOAD_HOTKEY, 0, 0);
                }
                break;
            }

            case HitActionType::StartAll:
                StartAllEnabledProfiles();
                break;

            case HitActionType::StopAll:
                StopAllProfiles();
                break;

            case HitActionType::TrimAllRam:
                TrimAllRunningRam();
                break;

            case HitActionType::AddProfile: {
                ThemeMode tm = ThemeMode::System;
                {
                    std::lock_guard<std::mutex> lock(g_stateMutex);
                    tm = g_config.themeMode;
                }
                ProcessProfile np;
                np.id            = L"prof-" + std::to_wstring(GetTickCount64());
                np.name          = L"Kịch bản mới";
                np.workingDir    = L"";
                np.commands      = { L"" };
                np.localhostPort = 0;
                np.autoStart     = true;
                np.openBrowser   = false;
                if (ShowEditProfileDialog(hwnd, np, true, GetThemePalette(ResolveIsDarkMode(tm)))) {
                    std::lock_guard<std::mutex> lock(g_stateMutex);
                    g_profiles.push_back(std::move(np));
                    SaveConfigLocked();
                }
                break;
            }

            case HitActionType::RestartManager: {
                HWND hMsg = g_msgHwnd.load();
                if (hMsg && IsWindow(hMsg)) {
                    PostMessageW(hMsg, WM_APP_RESTART_MANAGER, 0, 0);
                }
                break;
            }

            case HitActionType::OpenConfigFile: {
                std::wstring path = GetConfigFilePath();
                ShellExecuteW(nullptr, L"open", path.c_str(), nullptr, nullptr, SW_SHOWNORMAL);
                break;
            }

            case HitActionType::ProfileToggleAutoStart: {
                std::lock_guard<std::mutex> lock(g_stateMutex);
                if (hr.index >= 0 && hr.index < static_cast<int>(g_profiles.size())) {
                    g_profiles[hr.index].autoStart = !g_profiles[hr.index].autoStart;
                    SaveConfigLocked();
                }
                break;
            }

            case HitActionType::ProfileStartStop: {
                std::lock_guard<std::mutex> lock(g_stateMutex);
                if (hr.index >= 0 && hr.index < static_cast<int>(g_profiles.size())) {
                    auto& p = g_profiles[hr.index];
                    if (p.running) StopProfileLocked(p);
                    else StartProfileLocked(p);
                    RefreshMetricsLocked();
                }
                break;
            }

            case HitActionType::ProfileOpenWeb: {
                int port = 0;
                {
                    std::lock_guard<std::mutex> lock(g_stateMutex);
                    if (hr.index >= 0 && hr.index < static_cast<int>(g_profiles.size())) {
                        port = g_profiles[hr.index].localhostPort;
                    }
                }
                if (port > 0) OpenLocalhostUrl(port);
                break;
            }

            case HitActionType::ProfileViewLog: {
                std::wstring profId, profName;
                ThemeMode tm = ThemeMode::System;
                {
                    std::lock_guard<std::mutex> lock(g_stateMutex);
                    tm = g_config.themeMode;
                    if (hr.index >= 0 && hr.index < static_cast<int>(g_profiles.size())) {
                        profId   = g_profiles[hr.index].id;
                        profName = g_profiles[hr.index].name;
                    }
                }
                if (!profId.empty()) {
                    OpenProcessLogWindow(hwnd, profId, profName, GetThemePalette(ResolveIsDarkMode(tm)));
                }
                break;
            }

            case HitActionType::ProfileEdit: {
                ProcessProfile copy;
                ThemeMode tm = ThemeMode::System;
                bool valid = false;
                {
                    std::lock_guard<std::mutex> lock(g_stateMutex);
                    tm = g_config.themeMode;
                    if (hr.index >= 0 && hr.index < static_cast<int>(g_profiles.size())) {
                        copy  = g_profiles[hr.index];
                        valid = true;
                    }
                }
                if (valid && ShowEditProfileDialog(hwnd, copy, false, GetThemePalette(ResolveIsDarkMode(tm)))) {
                    std::lock_guard<std::mutex> lock(g_stateMutex);
                    if (hr.index >= 0 && hr.index < static_cast<int>(g_profiles.size())) {
                        auto& dst = g_profiles[hr.index];
                        dst.name          = copy.name;
                        dst.workingDir    = copy.workingDir;
                        dst.commands      = copy.commands;
                        dst.localhostPort = copy.localhostPort;
                        dst.ramLimitMb    = copy.ramLimitMb;
                        dst.autoStart     = copy.autoStart;
                        dst.ecoMode       = copy.ecoMode;
                        dst.openBrowser   = copy.openBrowser;
                        SaveConfigLocked();
                    }
                }
                break;
            }

            case HitActionType::ProfileDelete: {
                std::lock_guard<std::mutex> lock(g_stateMutex);
                if (hr.index >= 0 && hr.index < static_cast<int>(g_profiles.size())) {
                    StopProfileLocked(g_profiles[hr.index]);
                    g_profiles.erase(g_profiles.begin() + hr.index);
                    SaveConfigLocked();
                }
                break;
            }

            case HitActionType::CycleBootDelay: {
                std::lock_guard<std::mutex> lock(g_stateMutex);
                if (g_config.bootDelaySeconds == 0) g_config.bootDelaySeconds = 5;
                else if (g_config.bootDelaySeconds == 5) g_config.bootDelaySeconds = 10;
                else if (g_config.bootDelaySeconds == 10) g_config.bootDelaySeconds = 20;
                else g_config.bootDelaySeconds = 0;
                SaveConfigLocked();
                break;
            }

            case HitActionType::CycleTrimInterval: {
                std::lock_guard<std::mutex> lock(g_stateMutex);
                if (g_config.trimIntervalSeconds <= 30) g_config.trimIntervalSeconds = 60;
                else if (g_config.trimIntervalSeconds <= 60) g_config.trimIntervalSeconds = 120;
                else if (g_config.trimIntervalSeconds <= 120) g_config.trimIntervalSeconds = 300;
                else g_config.trimIntervalSeconds = 30;
                SaveConfigLocked();
                HWND hMsg = g_msgHwnd.load();
                if (hMsg) {
                    SetTimer(hMsg, kTimerTrimId, static_cast<UINT>(g_config.trimIntervalSeconds * 1000), nullptr);
                }
                break;
            }

            default:
                break;
        }

        InvalidateRect(hwnd, nullptr, FALSE);
        break;
    }
}

LRESULT CALLBACK MainUiWndProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    switch (msg) {
        case WM_CREATE: {
            bool isDark = true;
            {
                std::lock_guard<std::mutex> lock(g_stateMutex);
                isDark = ResolveIsDarkMode(g_config.themeMode);
            }
            ApplyWindowMicaAndTheme(hwnd, isDark, true);
            SetTimer(hwnd, kTimerRefreshId, 1500, nullptr);
            return 0;
        }

        case WM_SETTINGCHANGE: {
            if (lParam && _wcsicmp(reinterpret_cast<LPCWSTR>(lParam), L"ImmersiveColorSet") == 0) {
                bool isDark = true;
                {
                    std::lock_guard<std::mutex> lock(g_stateMutex);
                    isDark = ResolveIsDarkMode(g_config.themeMode);
                }
                ApplyWindowMicaAndTheme(hwnd, isDark, true);
                InvalidateRect(hwnd, nullptr, FALSE);
            }
            return 0;
        }

        case WM_TIMER:
            if (wParam == kTimerRefreshId) {
                {
                    std::lock_guard<std::mutex> lock(g_stateMutex);
                    RefreshMetricsLocked();
                }
                InvalidateRect(hwnd, nullptr, FALSE);
            }
            return 0;

        case WM_MOUSEMOVE: {
            float scale = static_cast<float>(GetWindowDpiSafe(hwnd)) / 96.0f;
            g_ui.mouseDip.x = static_cast<float>(static_cast<short>(LOWORD(lParam))) / scale;
            g_ui.mouseDip.y = static_cast<float>(static_cast<short>(HIWORD(lParam))) / scale;
            InvalidateRect(hwnd, nullptr, FALSE);
            return 0;
        }

        case WM_LBUTTONUP: {
            float scale = static_cast<float>(GetWindowDpiSafe(hwnd)) / 96.0f;
            D2D1_POINT_2F pt{
                static_cast<float>(static_cast<short>(LOWORD(lParam))) / scale,
                static_cast<float>(static_cast<short>(HIWORD(lParam))) / scale
            };
            HandleUiClick(hwnd, pt);
            return 0;
        }

        case WM_MOUSEWHEEL: {
            int delta = GET_WHEEL_DELTA_WPARAM(wParam);
            g_ui.scrollY -= static_cast<float>(delta) / 3.0f;
            if (g_ui.scrollY < 0.0f) g_ui.scrollY = 0.0f;
            if (g_ui.scrollY > g_ui.maxScrollY) g_ui.scrollY = g_ui.maxScrollY;
            InvalidateRect(hwnd, nullptr, FALSE);
            return 0;
        }

        case WM_ERASEBKGND:
            return 1;

        case WM_PAINT: {
            PAINTSTRUCT ps{};
            HDC hdc = BeginPaint(hwnd, &ps);
            DrawWinUI3Window(hwnd, hdc);
            EndPaint(hwnd, &ps);
            return 0;
        }

        case WM_GETMINMAXINFO: {
            auto* mmi = reinterpret_cast<MINMAXINFO*>(lParam);
            UINT dpi = GetWindowDpiSafe(hwnd);
            mmi->ptMinTrackSize.x = ScaleDpi(720, dpi);
            mmi->ptMinTrackSize.y = ScaleDpi(460, dpi);
            return 0;
        }

        case WM_CLOSE:
            DestroyWindow(hwnd);
            return 0;

        case WM_DESTROY: {
            HWND hLog = g_logHwnd.exchange(nullptr);
            if (hLog && IsWindow(hLog)) DestroyWindow(hLog);
            KillTimer(hwnd, kTimerRefreshId);
            g_uiHwnd.store(nullptr);
            g_d2d.ReleaseAll();
            if (g_gdiplusToken != 0) {
                Gdiplus::GdiplusShutdown(g_gdiplusToken);
                g_gdiplusToken = 0;
            }
            return 0;
        }
    }
    return DefWindowProcW(hwnd, msg, wParam, lParam);
}

void ForceForegroundWindow(HWND hwnd) {
    if (!hwnd || !IsWindow(hwnd)) return;
    if (IsIconic(hwnd)) {
        ShowWindow(hwnd, SW_RESTORE);
    } else {
        ShowWindow(hwnd, SW_SHOW);
    }

    HWND hFore = GetForegroundWindow();
    if (hFore == hwnd) return;

    DWORD foreTid = hFore ? GetWindowThreadProcessId(hFore, nullptr) : 0;
    DWORD curTid  = GetCurrentThreadId();
    bool attached = false;
    if (foreTid && foreTid != curTid) {
        attached = AttachThreadInput(foreTid, curTid, TRUE) != FALSE;
    }

    AllowSetForegroundWindow(ASFW_ANY);
    BringWindowToTop(hwnd);
    SetWindowPos(hwnd, HWND_TOPMOST, 0, 0, 0, 0, SWP_NOMOVE | SWP_NOSIZE | SWP_SHOWWINDOW);
    SetWindowPos(hwnd, HWND_NOTOPMOST, 0, 0, 0, 0, SWP_NOMOVE | SWP_NOSIZE | SWP_SHOWWINDOW);
    SetForegroundWindow(hwnd);
    SetActiveWindow(hwnd);

    if (attached) {
        AttachThreadInput(foreTid, curTid, FALSE);
    }
}

void OpenOrFocusMainUi(bool allowToggleHide = false) {
    HWND existing = g_uiHwnd.load();
    if (existing && IsWindow(existing)) {
        if (allowToggleHide && IsWindowVisible(existing) && !IsIconic(existing) && GetForegroundWindow() == existing) {
            DestroyWindow(existing);
            return;
        }
        ForceForegroundWindow(existing);
        return;
    }

    if (g_gdiplusToken == 0) {
        Gdiplus::GdiplusStartupInput input;
        Gdiplus::GdiplusStartup(&g_gdiplusToken, &input, nullptr);
    }

    const wchar_t* clsName = L"WhStartupWinUI3WindowCls_v5";
    HINSTANCE hInst = GetModHInstance();
    WNDCLASSEXW wc{};
    wc.cbSize        = sizeof(wc);
    wc.style         = CS_HREDRAW | CS_VREDRAW;
    wc.lpfnWndProc   = MainUiWndProc;
    wc.hInstance     = hInst;
    wc.hCursor       = LoadCursorW(nullptr, IDC_ARROW);
    wc.hIcon         = LoadIconW(nullptr, IDI_APPLICATION);
    wc.hbrBackground = static_cast<HBRUSH>(GetStockObject(BLACK_BRUSH));
    wc.lpszClassName = clsName;
    RegisterClassExW(&wc);

    int w  = 1040;
    int h  = 660;
    int sx = GetSystemMetrics(SM_CXSCREEN);
    int sy = GetSystemMetrics(SM_CYSCREEN);

    HWND hwnd = CreateWindowExW(
        0, clsName, L"Startup Process Manager",
        WS_OVERLAPPEDWINDOW | WS_VISIBLE,
        (sx - w) / 2, (sy - h) / 2, w, h,
        nullptr, nullptr, hInst, nullptr);

    g_uiHwnd.store(hwnd);
    if (hwnd) {
        {
            std::lock_guard<std::mutex> lock(g_stateMutex);
            RefreshMetricsLocked();
        }
        InvalidateRect(hwnd, nullptr, FALSE);
        ForceForegroundWindow(hwnd);
    }
}

LRESULT CALLBACK LowLevelKeyboardProc(int nCode, WPARAM wParam, LPARAM lParam) {
    if (nCode == HC_ACTION && lParam) {
        const auto* kb = reinterpret_cast<const KBDLLHOOKSTRUCT*>(lParam);
        const UINT targetVk   = g_activeHotkeyVk.load();
        const UINT targetMods = g_activeHotkeyMods.load();

        if (wParam == WM_KEYUP || wParam == WM_SYSKEYUP) {
            if (kb->vkCode == targetVk) {
                g_llHotkeyConsumed.store(false);
            }
        } else if (wParam == WM_KEYDOWN || wParam == WM_SYSKEYDOWN) {
            if (kb->vkCode == targetVk) {
                bool altDown   = (GetAsyncKeyState(VK_MENU) & 0x8000) != 0 || ((kb->flags & LLKHF_ALTDOWN) != 0);
                bool ctrlDown  = (GetAsyncKeyState(VK_CONTROL) & 0x8000) != 0;
                bool shiftDown = (GetAsyncKeyState(VK_SHIFT) & 0x8000) != 0;
                bool winDown   = ((GetAsyncKeyState(VK_LWIN) | GetAsyncKeyState(VK_RWIN)) & 0x8000) != 0;

                bool reqAlt   = (targetMods & MOD_ALT) != 0;
                bool reqCtrl  = (targetMods & MOD_CONTROL) != 0;
                bool reqShift = (targetMods & MOD_SHIFT) != 0;
                bool reqWin   = (targetMods & MOD_WIN) != 0;

                if (altDown == reqAlt && ctrlDown == reqCtrl && shiftDown == reqShift && winDown == reqWin) {
                    if (!g_llHotkeyConsumed.exchange(true)) {
                        HWND hMsg = g_msgHwnd.load();
                        if (hMsg && IsWindow(hMsg)) {
                            PostMessageW(hMsg, WM_APP_TOGGLE_UI, 0, 0);
                        }
                    }
                    return 1;
                }
            }
        }
    }
    return CallNextHookEx(g_llKeyboardHook, nCode, wParam, lParam);
}

void UnregisterGlobalHotkeyOnWorker(HWND hwnd) {
    if (g_hotkeyRegistered && hwnd && g_hotkeyAtom) {
        UnregisterHotKey(hwnd, g_hotkeyAtom);
        g_hotkeyRegistered = false;
    }
    if (g_llKeyboardHook) {
        UnhookWindowsHookEx(g_llKeyboardHook);
        g_llKeyboardHook = nullptr;
    }
    g_llHotkeyConsumed.store(false);
    g_hotkeyBackendMode.store(0);
}

void RegisterGlobalHotkeyOnWorker(HWND hwnd) {
    if (!hwnd) return;
    UnregisterGlobalHotkeyOnWorker(hwnd);

    HotkeyPreset preset = HotkeyPreset::AltM;
    {
        std::lock_guard<std::mutex> lock(g_stateMutex);
        preset = g_config.hotkeyPreset;
    }
    HotkeySpec spec = GetHotkeySpec(preset);
    g_activeHotkeyMods.store(spec.mods);
    g_activeHotkeyVk.store(spec.vk);

    if (!g_hotkeyAtom) {
        g_hotkeyAtom = GlobalAddAtomW(L"WhStartupProcessManager_ToggleUiHotkey_v1");
    }

    if (g_hotkeyAtom && RegisterHotKey(hwnd, g_hotkeyAtom, spec.mods | MOD_NOREPEAT, spec.vk)) {
        g_hotkeyRegistered = true;
        g_hotkeyBackendMode.store(1);
    } else {
        // Fallback sang Low-Level Keyboard Hook nếu ứng dụng khác đã chiếm phím tắt
        g_llKeyboardHook = SetWindowsHookExW(WH_KEYBOARD_LL, LowLevelKeyboardProc, nullptr, 0);
        if (g_llKeyboardHook) {
            g_hotkeyBackendMode.store(2);
        }
    }

    if (g_trayAdded) {
        swprintf(g_nid.szTip, 128, L"Startup Process Manager (%s)", spec.label);
        Shell_NotifyIconW(NIM_MODIFY, &g_nid);
    }

    HWND hUi = g_uiHwnd.load();
    if (hUi && IsWindow(hUi)) {
        InvalidateRect(hUi, nullptr, FALSE);
    }
}

void ShowTrayContextMenu(HWND hwnd) {
    HMENU hMenu = CreatePopupMenu();
    if (!hMenu) return;

    bool demoOn = false;
    {
        std::lock_guard<std::mutex> lock(g_stateMutex);
        demoOn = g_config.demoModeEnabled;
    }

    AppendMenuW(hMenu, MF_STRING, IDM_TRAY_OPEN, L"Mở giao diện quản lý (WinUI 3)");
    AppendMenuW(hMenu, MF_SEPARATOR, 0, nullptr);
    AppendMenuW(hMenu, MF_STRING | (demoOn ? MF_CHECKED : MF_UNCHECKED),
                IDM_TRAY_TOGGLE_DEMO, L"Tự động khởi chạy khi mở máy");
    AppendMenuW(hMenu, MF_SEPARATOR, 0, nullptr);
    AppendMenuW(hMenu, MF_STRING, IDM_TRAY_START_ALL, L"Chạy tất cả kịch bản đã bật");
    AppendMenuW(hMenu, MF_STRING, IDM_TRAY_RESTART_ALL, L"Khởi động lại tất cả tiến trình");
    AppendMenuW(hMenu, MF_STRING, IDM_TRAY_STOP_ALL, L"Dừng toàn bộ tiến trình");
    AppendMenuW(hMenu, MF_STRING, IDM_TRAY_TRIM_RAM, L"Giải phóng RAM ngay (Trim)");
    AppendMenuW(hMenu, MF_SEPARATOR, 0, nullptr);
    AppendMenuW(hMenu, MF_STRING, IDM_TRAY_RESTART_MGR, L"Khởi động lại trình quản lý (Restart)");

    SetMenuDefaultItem(hMenu, IDM_TRAY_OPEN, FALSE);

    POINT pt{};
    GetCursorPos(&pt);
    SetForegroundWindow(hwnd);
    TrackPopupMenu(hMenu, TPM_RIGHTBUTTON | TPM_BOTTOMALIGN, pt.x, pt.y, 0, hwnd, nullptr);
    DestroyMenu(hMenu);
}

void RestartManagerOnWorker(HWND hwnd) {
    if (!hwnd) return;
    bool wasUiOpen = false;
    HWND hUi = g_uiHwnd.load();
    if (hUi && IsWindow(hUi)) {
        wasUiOpen = true;
        DestroyWindow(hUi);
    }

    int trimMs = 60000;
    {
        std::lock_guard<std::mutex> lock(g_stateMutex);
        LoadConfigLocked();
        RefreshMetricsLocked();
        PublishSharedStateLocked();
        trimMs = max(15000, g_config.trimIntervalSeconds * 1000);
    }

    SetTimer(hwnd, kTimerTrimId, static_cast<UINT>(trimMs), nullptr);

    if (g_trayAdded) {
        Shell_NotifyIconW(NIM_DELETE, &g_nid);
        g_trayAdded = false;
    }
    ZeroMemory(&g_nid, sizeof(g_nid));
    g_nid.cbSize           = sizeof(g_nid);
    g_nid.hWnd             = hwnd;
    g_nid.uID              = 1;
    g_nid.uFlags           = NIF_MESSAGE | NIF_ICON | NIF_TIP;
    g_nid.uCallbackMessage = WM_APP_TRAY_ICON;
    g_nid.hIcon            = LoadIconW(nullptr, IDI_APPLICATION);
    wcsncpy(g_nid.szTip, L"Startup Process Manager", 127);
    g_trayAdded = Shell_NotifyIconW(NIM_ADD, &g_nid) != FALSE;

    RegisterGlobalHotkeyOnWorker(hwnd);

    if (wasUiOpen) {
        OpenOrFocusMainUi(false);
    }
}

LRESULT CALLBACK MsgHostWndProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    if (g_wmTaskbarCreated != 0 && msg == g_wmTaskbarCreated) {
        if (!g_workerStopRequested.load()) {
            g_trayAdded = Shell_NotifyIconW(NIM_ADD, &g_nid) != FALSE;
        }
        return 0;
    }

    switch (msg) {
        case WM_HOTKEY:
            if (g_hotkeyAtom && wParam == static_cast<WPARAM>(g_hotkeyAtom)) {
                OpenOrFocusMainUi(true);
            }
            return 0;

        case WM_APP_TOGGLE_UI:
            OpenOrFocusMainUi(true);
            return 0;

        case WM_APP_RELOAD_HOTKEY:
            RegisterGlobalHotkeyOnWorker(hwnd);
            return 0;

        case WM_APP_RESTART_MANAGER:
            RestartManagerOnWorker(hwnd);
            return 0;

        case WM_APP_OPEN_UI:
            OpenOrFocusMainUi(false);
            return 0;

        case WM_APP_TRAY_ICON:
            if (lParam == WM_LBUTTONUP || lParam == WM_LBUTTONDBLCLK) OpenOrFocusMainUi();
            else if (lParam == WM_RBUTTONUP || lParam == WM_CONTEXTMENU) ShowTrayContextMenu(hwnd);
            return 0;

        case WM_COMMAND: {
            UINT cmd = LOWORD(wParam);
            if (cmd == IDM_TRAY_OPEN) {
                OpenOrFocusMainUi();
            } else if (cmd == IDM_TRAY_TOGGLE_DEMO) {
                std::lock_guard<std::mutex> lock(g_stateMutex);
                g_config.demoModeEnabled = !g_config.demoModeEnabled;
                SaveConfigLocked();
            } else if (cmd == IDM_TRAY_START_ALL) {
                StartAllEnabledProfiles();
            } else if (cmd == IDM_TRAY_RESTART_ALL) {
                StopAllProfiles();
                Sleep(200);
                StartAllEnabledProfiles();
            } else if (cmd == IDM_TRAY_STOP_ALL) {
                StopAllProfiles();
            } else if (cmd == IDM_TRAY_TRIM_RAM) {
                TrimAllRunningRam();
            } else if (cmd == IDM_TRAY_RESTART_MGR) {
                RestartManagerOnWorker(hwnd);
            }
            HWND hUi = g_uiHwnd.load();
            if (hUi && IsWindow(hUi)) InvalidateRect(hUi, nullptr, FALSE);
            return 0;
        }

        case WM_TIMER:
            if (wParam == kTimerBootId) {
                KillTimer(hwnd, kTimerBootId);
                if (!g_bootAutoStartDone.exchange(true)) {
                    bool shouldStart = false;
                    {
                        std::lock_guard<std::mutex> lock(g_stateMutex);
                        shouldStart = g_config.demoModeEnabled;
                    }
                    if (shouldStart) StartAllEnabledProfiles();
                }
            } else if (wParam == kTimerIpcRefreshId) {
                std::lock_guard<std::mutex> lock(g_stateMutex);
                bool anyRunning = false;
                for (const auto& p : g_profiles) {
                    if (p.running) { anyRunning = true; break; }
                }
                if (anyRunning) {
                    RefreshMetricsLocked();
                }
            } else if (wParam == kTimerTrimId) {
                bool shouldTrim = false;
                {
                    std::lock_guard<std::mutex> lock(g_stateMutex);
                    shouldTrim = g_config.autoTrimRam;
                    RefreshMetricsLocked();
                }
                if (shouldTrim) TrimAllRunningRam();
                CheckAndOpenBrowsersAsync();
            }
            return 0;

        case WM_APP_QUIT_THREAD:
            PostQuitMessage(0);
            return 0;
    }
    return DefWindowProcW(hwnd, msg, wParam, lParam);
}

void WorkerThreadMain() {
    g_workerThreadId.store(GetCurrentThreadId());
    CoInitializeEx(nullptr, COINIT_APARTMENTTHREADED);

    g_wmTaskbarCreated = RegisterWindowMessageW(L"TaskbarCreated");

    HINSTANCE hInst = GetModHInstance();
    const wchar_t* clsName = L"WhStartupMsgHostCls_v5";
    WNDCLASSEXW wc{};
    wc.cbSize        = sizeof(wc);
    wc.lpfnWndProc   = MsgHostWndProc;
    wc.hInstance     = hInst;
    wc.lpszClassName = clsName;
    RegisterClassExW(&wc);

    HWND hwnd = CreateWindowExW(0, clsName, L"WhStartupHost", 0, 0, 0, 0, 0,
                                nullptr, nullptr, hInst, nullptr);
    g_msgHwnd.store(hwnd);
    {
        std::lock_guard<std::mutex> lock(g_stateMutex);
        PublishSharedStateLocked();
    }

    if (hwnd) {
        ZeroMemory(&g_nid, sizeof(g_nid));
        g_nid.cbSize           = sizeof(g_nid);
        g_nid.hWnd             = hwnd;
        g_nid.uID              = 1;
        g_nid.uFlags           = NIF_MESSAGE | NIF_ICON | NIF_TIP;
        g_nid.uCallbackMessage = WM_APP_TRAY_ICON;
        g_nid.hIcon            = LoadIconW(nullptr, IDI_APPLICATION);
        wcsncpy(g_nid.szTip, L"Startup Process Manager (Alt + M)", 127);
        g_trayAdded = Shell_NotifyIconW(NIM_ADD, &g_nid) != FALSE;

        RegisterGlobalHotkeyOnWorker(hwnd);

        int bootDelayMs = 5000;
        int trimMs      = 60000;
        {
            std::lock_guard<std::mutex> lock(g_stateMutex);
            bootDelayMs = max(500, g_config.bootDelaySeconds * 1000);
            trimMs      = max(15000, g_config.trimIntervalSeconds * 1000);
        }

        SetTimer(hwnd, kTimerBootId, static_cast<UINT>(bootDelayMs), nullptr);
        SetTimer(hwnd, kTimerTrimId, static_cast<UINT>(trimMs), nullptr);
        SetTimer(hwnd, kTimerIpcRefreshId, 2500, nullptr);
    }

    MSG msg{};
    while (!g_workerStopRequested.load() && GetMessageW(&msg, nullptr, 0, 0) > 0) {
        TranslateMessage(&msg);
        DispatchMessageW(&msg);
    }

    HWND hDlg = g_activeEditDlgHwnd.exchange(nullptr);
    if (hDlg && IsWindow(hDlg)) DestroyWindow(hDlg);

    HWND hLog = g_logHwnd.exchange(nullptr);
    if (hLog && IsWindow(hLog)) DestroyWindow(hLog);

    HWND hUi = g_uiHwnd.exchange(nullptr);
    if (hUi && IsWindow(hUi)) DestroyWindow(hUi);

    if (hwnd) {
        KillTimer(hwnd, kTimerBootId);
        KillTimer(hwnd, kTimerTrimId);
        KillTimer(hwnd, kTimerIpcRefreshId);
        UnregisterGlobalHotkeyOnWorker(hwnd);
        if (g_hotkeyAtom) {
            GlobalDeleteAtom(g_hotkeyAtom);
            g_hotkeyAtom = 0;
        }
        if (g_trayAdded) {
            Shell_NotifyIconW(NIM_DELETE, &g_nid);
            g_trayAdded = false;
        }
        DestroyWindow(hwnd);
        g_msgHwnd.store(nullptr);
    }

    UnregisterClassW(L"WhStartupEditDialogCls_v5", hInst);
    UnregisterClassW(L"WhStartupLogViewerCls_v5", hInst);
    UnregisterClassW(L"WhStartupWinUI3WindowCls_v5", hInst);
    UnregisterClassW(clsName, hInst);

    CoUninitialize();
    g_workerThreadId.store(0);
}

bool TryBecomeManagerOwner() {
    HANDLE hMutex = CreateMutexW(nullptr, TRUE, kManagerOwnerMutexName);
    if (!hMutex || GetLastError() == ERROR_ALREADY_EXISTS) {
        if (hMutex) CloseHandle(hMutex);
        return false;
    }
    g_managerOwnerMutex = hMutex;
    g_isManagerOwner    = true;
    g_workerStopRequested.store(false);
    {
        std::lock_guard<std::mutex> lock(g_stateMutex);
        LoadConfigLocked();
    }
    g_workerThread = std::thread(WorkerThreadMain);
    return true;
}

void StopManagerOwner() {
    if (!g_isManagerOwner) return;

    g_workerStopRequested.store(true);

    // Chờ ngắn nếu luồng nền vừa khởi tạo và chưa tạo xong cửa sổ ẩn
    for (int i = 0; i < 20 && !g_msgHwnd.load() && g_workerThreadId.load() == 0; ++i) {
        Sleep(10);
    }

    HWND hDlg = g_activeEditDlgHwnd.load();
    if (hDlg && IsWindow(hDlg)) PostMessageW(hDlg, WM_CLOSE, 0, 0);

    HWND hLog = g_logHwnd.load();
    if (hLog && IsWindow(hLog)) PostMessageW(hLog, WM_CLOSE, 0, 0);

    HWND hUi = g_uiHwnd.load();
    if (hUi && IsWindow(hUi)) PostMessageW(hUi, WM_CLOSE, 0, 0);

    HWND hMsg = g_msgHwnd.load();
    if (hMsg && IsWindow(hMsg)) {
        PostMessageW(hMsg, WM_CANCELMODE, 0, 0);
        PostMessageW(hMsg, WM_APP_QUIT_THREAD, 0, 0);
    }

    DWORD tid = g_workerThreadId.load();
    if (tid != 0) {
        PostThreadMessageW(tid, WM_QUIT, 0, 0);
    }

    if (g_workerThread.joinable()) {
        g_workerThread.join();
    }

    if (g_trayAdded) {
        Shell_NotifyIconW(NIM_DELETE, &g_nid);
        g_trayAdded = false;
    }

    bool stopAll = true;
    {
        std::lock_guard<std::mutex> lock(g_stateMutex);
        stopAll = g_config.stopProcessesOnUnload;
    }
    if (stopAll) StopAllProfiles();

    if (g_ipcView) {
        g_ipcView->runningCount   = 0;
        g_ipcView->managerMsgHwnd = 0;
    }

    if (g_managerOwnerMutex) {
        ReleaseMutex(g_managerOwnerMutex);
        CloseHandle(g_managerOwnerMutex);
        g_managerOwnerMutex = nullptr;
    }
    g_isManagerOwner = false;
}

// ============================================================================
// Windows 11 Native XAML Taskbar Badge (explorer.exe, Live Update architecture)
// ============================================================================
void* CTaskBand_ITaskListWndSite_vftable = nullptr;

using CTaskBand_GetTaskbarHost_t = void**(WINAPI*)(void* pThis, void** result);
CTaskBand_GetTaskbarHost_t CTaskBand_GetTaskbarHost_Original = nullptr;

using TaskbarHost_FrameHeight_t = int(WINAPI*)(void* pThis);
TaskbarHost_FrameHeight_t TaskbarHost_FrameHeight_Original = nullptr;

using Std_Ref_Decref_t = void(WINAPI*)(void* pThis);
Std_Ref_Decref_t Std_Ref_Decref_Original = nullptr;

using TrayUI_StartTaskbar_t = void(WINAPI*)(void* pThis);
TrayUI_StartTaskbar_t TrayUI_StartTaskbar_Original = nullptr;

std::atomic<bool> g_taskbarDllHookAttempted{false};
std::atomic<bool> g_taskbarDllHooked{false};

void RequestTaskbarBadgeInjection();

void WINAPI TrayUI_StartTaskbar_Hook(void* pThis) {
    TrayUI_StartTaskbar_Original(pThis);
    if (!g_shuttingDown) RequestTaskbarBadgeInjection();
}

bool HookTaskbarDllSymbols(HMODULE module) {
    if (!module) return false;

    WindhawkUtils::SYMBOL_HOOK taskbarDllHooks[] = {
        {
            { LR"(const CTaskBand::`vftable'{for `ITaskListWndSite'})" },
            &CTaskBand_ITaskListWndSite_vftable,
        },
        {
            {
                LR"(public: virtual class std::shared_ptr<class TaskbarHost> __cdecl CTaskBand::GetTaskbarHost(void)const )",
                LR"(public: virtual class std::shared_ptr<class TaskbarHost> __cdecl CTaskBand::GetTaskbarHost(void)const)",
                LR"(public: virtual class std::shared_ptr<class TaskbarHost> __cdecl CTaskBand::GetTaskbarHost(void) const)",
                LR"(protected: class std::shared_ptr<class TaskbarHost> __cdecl CTaskBand::GetTaskbarHost(void)const)",
                LR"(protected: class std::shared_ptr<class TaskbarHost> __cdecl CTaskBand::GetTaskbarHost(void) const)",
                LR"(protected: class std::shared_ptr<class TaskbarHost> __cdecl CTaskBand::GetTaskbarHost(void)const )",
            },
            &CTaskBand_GetTaskbarHost_Original,
        },
        {
            {
                LR"(public: int __cdecl TaskbarHost::FrameHeight(void)const)",
                LR"(public: int __cdecl TaskbarHost::FrameHeight(void) const)",
                LR"(public: int __cdecl TaskbarHost::FrameHeight(void)const )",
            },
            &TaskbarHost_FrameHeight_Original,
        },
        {
            { LR"(public: void __cdecl std::_Ref_count_base::_Decref(void))" },
            &Std_Ref_Decref_Original,
        },
        {
            { LR"(public: virtual void __cdecl TrayUI::StartTaskbar(void))" },
            &TrayUI_StartTaskbar_Original,
            TrayUI_StartTaskbar_Hook,
            true,
        },
    };

    if (!HookSymbols(module, taskbarDllHooks, ARRAYSIZE(taskbarDllHooks))) {
        Wh_Log(L"Taskbar.dll symbol resolution failed.");
        return false;
    }
    return true;
}

void TryHookTaskbarDllSymbols(HMODULE module, bool applyHooks) {
    if (!module || g_shuttingDown || g_taskbarDllHookAttempted.exchange(true)) return;
    if (HookTaskbarDllSymbols(module)) {
        g_taskbarDllHooked = true;
        if (applyHooks) Wh_ApplyHookOperations();
    }
}

HWND FindCurrentProcessTaskbarWnd() {
    HWND result = nullptr;
    EnumWindows([](HWND hwnd, LPARAM param) -> BOOL {
        DWORD pid = 0;
        wchar_t className[64]{};
        if (GetWindowThreadProcessId(hwnd, &pid) &&
            pid == GetCurrentProcessId() &&
            GetClassNameW(hwnd, className, ARRAYSIZE(className)) &&
            _wcsicmp(className, L"Shell_TrayWnd") == 0) {
            *reinterpret_cast<HWND*>(param) = hwnd;
            return FALSE;
        }
        return TRUE;
    }, reinterpret_cast<LPARAM>(&result));
    return result;
}

wux::XamlRoot GetTaskbarXamlRoot(HWND taskbarWnd) {
    if (!taskbarWnd || !g_taskbarDllHooked || !CTaskBand_ITaskListWndSite_vftable ||
        !CTaskBand_GetTaskbarHost_Original || !TaskbarHost_FrameHeight_Original ||
        !Std_Ref_Decref_Original) {
        return nullptr;
    }

    HWND taskSwWnd = reinterpret_cast<HWND>(GetPropW(taskbarWnd, L"TaskbandHWND"));
    if (!taskSwWnd) return nullptr;

    void* taskBand = reinterpret_cast<void*>(GetWindowLongPtrW(taskSwWnd, 0));
    if (!taskBand) return nullptr;

    void* taskBandForSite = taskBand;
    for (int i = 0; i < 20; ++i) {
        if (*reinterpret_cast<void**>(taskBandForSite) == CTaskBand_ITaskListWndSite_vftable) break;
        taskBandForSite = reinterpret_cast<void**>(taskBandForSite) + 1;
        if (i == 19) return nullptr;
    }

    void* taskbarHostSharedPtr[2]{};
    CTaskBand_GetTaskbarHost_Original(taskBandForSite, taskbarHostSharedPtr);
    struct HostRefGuard {
        void* cb;
        ~HostRefGuard() { if (cb) Std_Ref_Decref_Original(cb); }
    } guard{taskbarHostSharedPtr[1]};
    if (!taskbarHostSharedPtr[0]) return nullptr;

    size_t elementOffset = 0;
    const BYTE* bytes = reinterpret_cast<const BYTE*>(TaskbarHost_FrameHeight_Original);
    if (bytes[0] == 0x48 && bytes[1] == 0x83 && bytes[2] == 0xEC &&
        bytes[4] == 0x48 && bytes[5] == 0x83 && bytes[6] == 0xC1 &&
        bytes[7] <= 0x7F) {
        elementOffset = bytes[7];
    } else {
        return nullptr;
    }

    auto elementUnknown = *reinterpret_cast<IUnknown**>(
        reinterpret_cast<BYTE*>(taskbarHostSharedPtr[0]) + elementOffset);
    wux::FrameworkElement taskbarElement{nullptr};
    if (!elementUnknown || FAILED(elementUnknown->QueryInterface(
            winrt::guid_of<wux::FrameworkElement>(), winrt::put_abi(taskbarElement)))) {
        return nullptr;
    }
    return taskbarElement ? taskbarElement.XamlRoot() : nullptr;
}

wux::FrameworkElement FindVisualElement(wux::DependencyObject const& root,
                                        std::wstring_view value, bool byClass, int depth = 48) {
    if (!root || depth <= 0) return nullptr;
    try {
        if (auto el = root.try_as<wux::FrameworkElement>()) {
            if (byClass ? winrt::get_class_name(el) == value : el.Name() == value) return el;
        }
    } catch (...) {}

    int count = 0;
    try { count = wuxm::VisualTreeHelper::GetChildrenCount(root); } catch (...) { return nullptr; }
    for (int i = 0; i < count; ++i) {
        wux::DependencyObject child{nullptr};
        try { child = wuxm::VisualTreeHelper::GetChild(root, i); } catch (...) { continue; }
        if (child) {
            if (auto found = FindVisualElement(child, value, byClass, depth - 1)) return found;
        }
    }
    return nullptr;
}

wux::FrameworkElement FindChildByName(wux::FrameworkElement const& root, std::wstring_view name, int depth = 48) {
    return FindVisualElement(root, name, false, depth);
}

wux::FrameworkElement GetDirectPanelChild(wuxc::Panel const& panel, wux::FrameworkElement element) {
    wux::DependencyObject cur = element;
    for (int i = 0; cur && i < 32; ++i) {
        auto parent = wuxm::VisualTreeHelper::GetParent(cur);
        if (parent == panel) return cur.try_as<wux::FrameworkElement>();
        cur = parent;
    }
    return nullptr;
}

int GetPanelChildIndex(wuxc::Panel const& panel, wux::FrameworkElement const& element) {
    auto child = GetDirectPanelChild(panel, element);
    uint32_t idx = 0;
    if (child && panel.Children().IndexOf(child, idx)) return static_cast<int>(idx);
    return -1;
}

wux::FrameworkElement FindTrayClock(wuxc::Panel const& panel) {
    for (PCWSTR name : {L"NotificationCenterButton", L"ClockButton", L"ClockStack", L"SecondaryClockStack", L"Clock"}) {
        auto anchor = FindChildByName(panel, name);
        auto child  = GetDirectPanelChild(panel, anchor);
        if (child && child.Visibility() == wux::Visibility::Visible) return child;
    }
    return nullptr;
}

wuxc::Panel FindSystemTrayPanel(wux::FrameworkElement const& root) {
    if (auto named = FindChildByName(root, L"SystemTrayFrameGrid")) {
        if (auto p = named.try_as<wuxc::Panel>()) return p;
    }
    auto frame = FindVisualElement(root, L"SystemTray.SystemTrayFrame", true);
    if (!frame) frame = FindChildByName(root, L"SystemTrayFrame");
    if (frame) {
        if (auto ctrl = frame.try_as<wuxc::Control>()) ctrl.ApplyTemplate();
        if (auto named = FindChildByName(frame, L"SystemTrayFrameGrid")) {
            if (auto p = named.try_as<wuxc::Panel>()) return p;
        }
    }
    return nullptr;
}

wuxc::Grid FindTaskbarRootGrid(wux::FrameworkElement const& root) {
    auto frame = FindVisualElement(root, L"Taskbar.TaskbarFrame", true, 8);
    if (!frame) frame = FindChildByName(root, L"TaskbarFrame", 8);
    if (!frame) return nullptr;
    if (auto ctrl = frame.try_as<wuxc::Control>()) ctrl.ApplyTemplate();

    int count = wuxm::VisualTreeHelper::GetChildrenCount(frame);
    for (int i = 0; i < count; ++i) {
        auto grid = wuxm::VisualTreeHelper::GetChild(frame, i).try_as<wuxc::Grid>();
        if (grid && grid.Name() == L"RootGrid") return grid;
    }
    return nullptr;
}

struct BadgeInjectionTarget {
    wuxc::Panel panel{nullptr};
    int         column     = -1;
    int         childIndex = -1;
    bool        overlay    = false;
};

BadgeInjectionTarget ResolveBadgeTarget(wux::FrameworkElement const& root, const std::wstring& pos) {
    if (pos != L"root_left") {
        auto panel = FindSystemTrayPanel(root);
        if (!panel) return {};

        if (auto stack = panel.try_as<wuxc::StackPanel>()) {
            int idx = -1;
            if (pos == L"tray_left") idx = 0;
            else if (pos == L"tray_right") idx = static_cast<int>(stack.Children().Size());
            else if (pos == L"tray_before_clock" || pos == L"tray_after_clock") {
                idx = GetPanelChildIndex(panel, FindTrayClock(panel));
                if (idx >= 0 && pos == L"tray_after_clock") ++idx;
            }
            if (idx >= 0) return {panel, -1, idx, false};
            return {};
        }

        if (auto grid = panel.try_as<wuxc::Grid>()) {
            int col = -1;
            if (pos == L"tray_left") col = 0;
            else if (pos == L"tray_right") col = max(1, static_cast<int>(grid.ColumnDefinitions().Size()));
            else if (pos == L"tray_before_clock" || pos == L"tray_after_clock") {
                if (auto clock = FindTrayClock(panel)) {
                    col = wuxc::Grid::GetColumn(clock);
                    if (pos == L"tray_after_clock") col += max(1, wuxc::Grid::GetColumnSpan(clock));
                }
            }
            if (col >= 0) return {panel, col, -1, false};
        }
        return {};
    }

    if (auto rootGrid = FindTaskbarRootGrid(root)) {
        return {rootGrid, 0, -1, true};
    }
    return {};
}

// Taskbar UI Thread State
HWND g_taskbarWnd          = nullptr;
bool g_taskbarTimerStarted = false;
bool g_ensuringBadge       = false;
bool g_badgeHovered        = false;
std::wstring g_injectedBadgePos;

struct ShiftedChild {
    winrt::weak_ref<wux::FrameworkElement> element;
    int  column  = 0;
    int  span    = 1;
    bool moved   = false;
    bool widened = false;
};

[[clang::no_destroy]] wuxc::Panel            g_badgeParent{nullptr};
[[clang::no_destroy]] wuxc::ColumnDefinition g_badgeColDef{nullptr};
[[clang::no_destroy]] wuxc::ColumnDefinition g_badgeImplicitColDef{nullptr};
std::vector<ShiftedChild>                    g_badgeShifted;
[[clang::no_destroy]] wuxc::Border           g_badgeRoot{nullptr};
[[clang::no_destroy]] wuxc::TextBlock        g_badgeText{nullptr};

void OpenManagerFromTaskbarClick() {
    if (g_isManagerOwner) {
        HWND hMsg = g_msgHwnd.load();
        if (hMsg && IsWindow(hMsg)) PostMessageW(hMsg, WM_APP_OPEN_UI, 0, 0);
        return;
    }
    auto st = ReadSharedState();
    HWND remoteHost = reinterpret_cast<HWND>(st.managerMsgHwnd);
    if (remoteHost && IsWindow(remoteHost)) {
        AllowSetForegroundWindow(st.managerPid);
        PostMessageW(remoteHost, WM_APP_OPEN_UI, 0, 0);
    }
}

void UpdateBadgeVisuals() {
    if (!g_badgeRoot || !g_badgeText) return;
    try {
        bool enabled = true;
        {
            std::lock_guard<std::mutex> lock(g_stateMutex);
            enabled = g_config.taskbarBadgeEnabled;
        }
        auto st = ReadSharedState();
        bool show = enabled && (st.runningCount > 0);
        g_badgeRoot.Visibility(show ? wux::Visibility::Visible : wux::Visibility::Collapsed);
        if (!show) return;

        bool light = g_badgeRoot.ActualTheme() == wux::ElementTheme::Light;
        winrt::Windows::UI::Color bg = g_badgeHovered
            ? (light ? winrt::Windows::UI::Color{38, 107, 78, 255} : winrt::Windows::UI::Color{70, 182, 157, 248})
            : (light ? winrt::Windows::UI::Color{20, 0, 0, 0}      : winrt::Windows::UI::Color{32, 255, 255, 255});
        winrt::Windows::UI::Color bd = light
            ? winrt::Windows::UI::Color{38, 0, 0, 0}
            : winrt::Windows::UI::Color{55, 182, 157, 248};
        winrt::Windows::UI::Color fg = light
            ? winrt::Windows::UI::Color{255, 26, 26, 26}
            : winrt::Windows::UI::Color{255, 255, 255, 255};

        g_badgeRoot.Background(wuxm::SolidColorBrush(bg));
        g_badgeRoot.BorderBrush(wuxm::SolidColorBrush(bd));
        g_badgeText.Foreground(wuxm::SolidColorBrush(fg));

        wchar_t ramBuf[32] = {};
        if (st.totalRamMb >= 1024.0) {
            swprintf(ramBuf, 32, L"%.2f GB", st.totalRamMb / 1024.0);
        } else if (st.totalRamMb >= 100.0) {
            swprintf(ramBuf, 32, L"%.0f MB", st.totalRamMb);
        } else {
            swprintf(ramBuf, 32, L"%.1f MB", st.totalRamMb);
        }

        wchar_t label[96] = {};
        swprintf(label, 96, L"%ld đang chạy • %s", st.runningCount, ramBuf);
        g_badgeText.Text(label);

        wchar_t tip[160] = {};
        swprintf(tip, 160, L"Startup Manager: %ld / %ld tiến trình • %.1f MB RAM\nNhấp trái để mở quản lý • Nhấp phải để xem chi tiết tiến trình",
                 st.runningCount, st.totalCount, st.totalRamMb);
        wuxc::ToolTipService::SetToolTip(g_badgeRoot, winrt::box_value(tip));
    } catch (...) {}
}

void RemoveInjectedTaskbarBadge() {
    if (g_badgeParent) {
        try {
            uint32_t idx = 0;
            if (g_badgeRoot && g_badgeParent.Children().IndexOf(g_badgeRoot, idx)) {
                g_badgeParent.Children().RemoveAt(idx);
            }
            if (auto grid = g_badgeParent.try_as<wuxc::Grid>()) {
                if (g_badgeColDef) {
                    uint32_t colIdx = 0;
                    if (grid.ColumnDefinitions().IndexOf(g_badgeColDef, colIdx)) {
                        for (auto const& saved : g_badgeShifted) {
                            if (auto el = saved.element.get()) {
                                if (saved.moved && wuxc::Grid::GetColumn(el) == saved.column + 1)
                                    wuxc::Grid::SetColumn(el, saved.column);
                                if (saved.widened && wuxc::Grid::GetColumnSpan(el) == saved.span + 1)
                                    wuxc::Grid::SetColumnSpan(el, saved.span);
                            }
                        }
                        grid.ColumnDefinitions().RemoveAt(colIdx);
                    }
                }
                if (g_badgeImplicitColDef) {
                    uint32_t colIdx = 0;
                    if (grid.ColumnDefinitions().IndexOf(g_badgeImplicitColDef, colIdx)) {
                        grid.ColumnDefinitions().RemoveAt(colIdx);
                    }
                }
            }
        } catch (...) {}
    }

    g_badgeRoot           = nullptr;
    g_badgeText           = nullptr;
    g_badgeParent         = nullptr;
    g_badgeColDef         = nullptr;
    g_badgeImplicitColDef = nullptr;
    g_badgeShifted.clear();
    g_badgeHovered        = false;
    g_injectedBadgePos.clear();
}

wuxc::Border BuildTaskbarBadgeElement() {
    wuxc::Border pill;
    pill.Name(kTaskbarBadgeElementName);
    pill.Height(28.0);
    pill.CornerRadius({6, 6, 6, 6});
    pill.BorderThickness({1, 1, 1, 1});
    pill.Padding({10, 0, 10, 0});
    pill.VerticalAlignment(wux::VerticalAlignment::Center);
    pill.Visibility(wux::Visibility::Collapsed);

    wuxc::StackPanel row;
    row.Orientation(wuxc::Orientation::Horizontal);
    row.Spacing(6.0);
    row.VerticalAlignment(wux::VerticalAlignment::Center);

    wuxc::Border dot;
    dot.Width(8.0);
    dot.Height(8.0);
    dot.CornerRadius({4, 4, 4, 4});
    dot.VerticalAlignment(wux::VerticalAlignment::Center);
    dot.Background(wuxm::SolidColorBrush(winrt::Windows::UI::Color{255, 108, 203, 95}));
    row.Children().Append(dot);

    wuxc::TextBlock tb;
    tb.FontSize(12.0);
    tb.FontFamily(wuxm::FontFamily(L"Segoe UI Variable Text"));
    tb.FontWeight(winrt::Windows::UI::Text::FontWeights::SemiBold());
    tb.VerticalAlignment(wux::VerticalAlignment::Center);
    row.Children().Append(tb);

    pill.Child(row);

    pill.PointerEntered([](auto const&, auto const&) {
        g_badgeHovered = true;
        UpdateBadgeVisuals();
    });
    pill.PointerExited([](auto const&, auto const&) {
        g_badgeHovered = false;
        UpdateBadgeVisuals();
    });
    pill.Tapped([](auto const&, wuxi::TappedRoutedEventArgs const& args) {
        args.Handled(true);
        if (!g_shuttingDown) OpenManagerFromTaskbarClick();
    });

    pill.RightTapped([](auto const&, wuxi::RightTappedRoutedEventArgs const& args) {
        args.Handled(true);
        if (g_shuttingDown || !g_badgeRoot) return;
        try {
            auto st = ReadSharedState();
            wuxc::MenuFlyout flyout;
            flyout.Placement(wuxcp::FlyoutPlacementMode::Top);

            LONG count = min(st.itemCount, static_cast<LONG>(kMaxSharedRunningItems));
            for (LONG i = 0; i < count; ++i) {
                const auto& it = st.items[i];
                wchar_t rBuf[32] = {};
                if (it.ramMb >= 1024.0) {
                    swprintf(rBuf, 32, L"%.2f GB", it.ramMb / 1024.0);
                } else {
                    swprintf(rBuf, 32, L"%.1f MB", it.ramMb);
                }
                wchar_t rowText[180] = {};
                if (it.port > 0) {
                    swprintf(rowText, 180, L"%s  •  %s  (:%d)", it.name, rBuf, it.port);
                } else {
                    swprintf(rowText, 180, L"%s  •  %s", it.name, rBuf);
                }

                wuxc::MenuFlyoutItem item;
                item.Text(rowText);

                wuxc::FontIcon ic;
                ic.FontFamily(wuxm::FontFamily(L"Segoe Fluent Icons"));
                ic.Glyph(L"\xE756");
                ic.Foreground(wuxm::SolidColorBrush(winrt::Windows::UI::Color{255, 108, 203, 95}));
                item.Icon(ic);

                item.Click([](auto const&, auto const&) {
                    if (!g_shuttingDown) OpenManagerFromTaskbarClick();
                });
                flyout.Items().Append(item);
            }

            if (count == 0) {
                wuxc::MenuFlyoutItem emptyItem;
                emptyItem.Text(L"Không có tiến trình nào đang chạy");
                emptyItem.IsEnabled(false);
                flyout.Items().Append(emptyItem);
            }

            wuxc::MenuFlyoutSeparator sep;
            flyout.Items().Append(sep);

            wuxc::MenuFlyoutItem openItem;
            openItem.Text(L"Mở cửa sổ quản lý");
            wuxc::FontIcon openIc;
            openIc.FontFamily(wuxm::FontFamily(L"Segoe Fluent Icons"));
            openIc.Glyph(L"\xE7F4");
            openItem.Icon(openIc);
            openItem.Click([](auto const&, auto const&) {
                if (!g_shuttingDown) OpenManagerFromTaskbarClick();
            });
            flyout.Items().Append(openItem);

            wuxcp::FlyoutShowOptions opts;
            bool alignLeft = (g_injectedBadgePos == L"root_left");
            opts.Placement(alignLeft
                ? wuxcp::FlyoutPlacementMode::TopEdgeAlignedLeft
                : wuxcp::FlyoutPlacementMode::TopEdgeAlignedRight);
            // Căn thẳng mép theo đúng vị trí badge và nổi ngay phía trên mép Taskbar chuẩn Windows 11
            opts.Position(winrt::Windows::Foundation::Point{
                alignLeft ? 0.0f : static_cast<float>(g_badgeRoot.ActualWidth()),
                -14.0f
            });
            flyout.ShowAt(g_badgeRoot, opts);
        } catch (...) {
            OpenManagerFromTaskbarClick();
        }
    });

    g_badgeText = tb;
    return pill;
}

void EnsureTaskbarBadgeInjectedOnThread() {
    if (g_shuttingDown || g_ensuringBadge) return;
    struct Guard {
        Guard() { g_ensuringBadge = true; }
        ~Guard() { g_ensuringBadge = false; }
    } guard;

    std::wstring desiredPos;
    int leftOffset = 12;
    {
        std::lock_guard<std::mutex> lock(g_stateMutex);
        desiredPos = g_config.taskbarBadgePosition;
        leftOffset = g_config.taskbarLeftOffset;
    }

    if (!g_taskbarWnd || !IsWindow(g_taskbarWnd)) {
        g_taskbarTimerStarted = false;
        g_taskbarWnd = FindCurrentProcessTaskbarWnd();
        if (!g_taskbarWnd) return;
    }
    if (GetWindowThreadProcessId(g_taskbarWnd, nullptr) != GetCurrentThreadId()) return;

    if (!g_taskbarTimerStarted) {
        g_taskbarTimerStarted = SetTimer(
            g_taskbarWnd, kTaskbarEnsureTimerId, 1000,
            [](HWND, UINT, UINT_PTR, DWORD) {
                try { EnsureTaskbarBadgeInjectedOnThread(); } catch (...) {}
            }) != 0;
    }

    if (g_badgeRoot && g_badgeParent) {
        try {
            uint32_t idx = 0;
            if (g_injectedBadgePos == desiredPos &&
                g_badgeParent.Children().IndexOf(g_badgeRoot, idx) &&
                g_badgeRoot.XamlRoot() != nullptr) {
                UpdateBadgeVisuals();
                return;
            }
            RemoveInjectedTaskbarBadge();
        } catch (...) {
            RemoveInjectedTaskbarBadge();
        }
    }

    try {
        auto xamlRoot = GetTaskbarXamlRoot(g_taskbarWnd);
        if (!xamlRoot) return;
        auto rootEl = xamlRoot.Content().try_as<wux::FrameworkElement>();
        if (!rootEl) return;

        if (auto old = FindChildByName(rootEl, kTaskbarBadgeElementName)) {
            if (auto oldParent = wuxm::VisualTreeHelper::GetParent(old).try_as<wuxc::Panel>()) {
                uint32_t idx = 0;
                if (oldParent.Children().IndexOf(old, idx)) oldParent.Children().RemoveAt(idx);
            }
        }

        auto target = ResolveBadgeTarget(rootEl, desiredPos);
        if (!target.panel) return;

        auto badge = BuildTaskbarBadgeElement();
        g_badgeRoot   = badge;
        g_badgeParent = target.panel;

        auto targetGrid = target.panel.try_as<wuxc::Grid>();
        if (target.overlay && targetGrid) {
            badge.HorizontalAlignment(wux::HorizontalAlignment::Left);
            badge.Margin({static_cast<double>(leftOffset), 0.0, 0.0, 0.0});
            wuxc::Grid::SetColumn(badge, 0);
            wuxc::Grid::SetColumnSpan(badge, max(1, static_cast<int>(targetGrid.ColumnDefinitions().Size())));
            wuxc::Grid::SetRow(badge, 0);
            wuxc::Grid::SetRowSpan(badge, max(1, static_cast<int>(targetGrid.RowDefinitions().Size())));
            wuxc::Canvas::SetZIndex(badge, 1000);
            target.panel.Children().Append(badge);
        } else if (target.childIndex >= 0) {
            badge.Margin({4.0, 0.0, 4.0, 0.0});
            int idx = max(0, min(target.childIndex, static_cast<int>(target.panel.Children().Size())));
            target.panel.Children().InsertAt(idx, badge);
        } else if (targetGrid) {
            wuxc::ColumnDefinition colDef;
            colDef.Width(wux::GridLengthHelper::Auto());
            auto cols = targetGrid.ColumnDefinitions();
            if (cols.Size() == 0) {
                wuxc::ColumnDefinition implCol;
                implCol.Width(wux::GridLengthHelper::Auto());
                cols.Append(implCol);
                g_badgeImplicitColDef = implCol;
            }
            int insertCol = max(0, min(target.column, static_cast<int>(cols.Size())));
            cols.InsertAt(insertCol, colDef);
            g_badgeColDef = colDef;

            for (auto child : target.panel.Children()) {
                auto el = child.try_as<wux::FrameworkElement>();
                if (!el) continue;
                int c    = wuxc::Grid::GetColumn(el);
                int span = wuxc::Grid::GetColumnSpan(el);
                if (c >= insertCol || c + span > insertCol) {
                    g_badgeShifted.push_back({winrt::make_weak(el), c, span, false, false});
                    auto& saved = g_badgeShifted.back();
                    if (c >= insertCol) {
                        wuxc::Grid::SetColumn(el, c + 1);
                        saved.moved = true;
                    } else {
                        wuxc::Grid::SetColumnSpan(el, span + 1);
                        saved.widened = true;
                    }
                }
            }
            badge.Margin({4.0, 0.0, 4.0, 0.0});
            wuxc::Grid::SetColumn(badge, insertCol);
            wuxc::Canvas::SetZIndex(badge, 1000);
            target.panel.Children().Append(badge);
        }

        g_injectedBadgePos = desiredPos;
        UpdateBadgeVisuals();
    } catch (...) {
        RemoveInjectedTaskbarBadge();
    }
}

std::atomic<UINT> g_postMsgId{0};
std::mutex        g_postHookMutex;
HHOOK             g_postHook = nullptr;
HWND              g_postHwnd = nullptr;

UINT GetPostMsgId() {
    UINT m = g_postMsgId.load();
    if (!m) {
        m = RegisterWindowMessageW(L"Windhawk_StartupBadgePost_" WH_MOD_ID);
        g_postMsgId.store(m);
    }
    return m;
}

void UnhookPendingPost(bool discard = true) {
    HHOOK hook = nullptr;
    HWND  hwnd = nullptr;
    {
        std::lock_guard<std::mutex> lock(g_postHookMutex);
        hook = std::exchange(g_postHook, nullptr);
        hwnd = std::exchange(g_postHwnd, nullptr);
    }
    if (hook) UnhookWindowsHookEx(hook);
    if (hwnd && discard) {
        MSG msg{};
        UINT m = g_postMsgId.load();
        while (PeekMessageW(&msg, hwnd, m, m, PM_REMOVE)) {}
    }
}

using RunOnThreadProc = void(WINAPI*)(PVOID);
bool RunFromWindowThread(HWND hwnd, RunOnThreadProc proc, PVOID param) {
    static const UINT regMsg = RegisterWindowMessageW(L"Windhawk_StartupBadgeSync_" WH_MOD_ID);
    struct CallParam { RunOnThreadProc proc; PVOID param; };
    DWORD tid = GetWindowThreadProcessId(hwnd, nullptr);
    if (!tid) return false;
    if (tid == GetCurrentThreadId()) {
        proc(param);
        return true;
    }
    HHOOK hook = SetWindowsHookExW(
        WH_CALLWNDPROC,
        [](int code, WPARAM wParam, LPARAM lParam) -> LRESULT {
            if (code == HC_ACTION) {
                auto* cwp = reinterpret_cast<const CWPSTRUCT*>(lParam);
                if (cwp->message == regMsg) {
                    auto* p = reinterpret_cast<CallParam*>(cwp->lParam);
                    p->proc(p->param);
                }
            }
            return CallNextHookEx(nullptr, code, wParam, lParam);
        },
        nullptr, tid);
    if (!hook) return false;
    CallParam cp{proc, param};
    SendMessageW(hwnd, regMsg, 0, reinterpret_cast<LPARAM>(&cp));
    UnhookWindowsHookEx(hook);
    return true;
}

void RequestTaskbarBadgeInjection() {
    if (g_shuttingDown) return;
    HWND hwnd = FindCurrentProcessTaskbarWnd();
    if (!hwnd) return;
    UINT m   = GetPostMsgId();
    DWORD tid = GetWindowThreadProcessId(hwnd, nullptr);
    if (!tid || !m) return;

    std::lock_guard<std::mutex> lock(g_postHookMutex);
    if (g_shuttingDown || g_postHook) return;
    HHOOK hook = SetWindowsHookExW(
        WH_GETMESSAGE,
        [](int code, WPARAM wParam, LPARAM lParam) -> LRESULT {
            if (code == HC_ACTION && wParam == PM_REMOVE) {
                auto* msg = reinterpret_cast<MSG*>(lParam);
                if (msg->message == g_postMsgId.load()) {
                    UnhookPendingPost(false);
                    msg->message = WM_NULL;
                    if (!g_shuttingDown) {
                        try { EnsureTaskbarBadgeInjectedOnThread(); } catch (...) {}
                    }
                }
            }
            return CallNextHookEx(nullptr, code, wParam, lParam);
        },
        nullptr, tid);
    if (!hook) return;
    g_postHook = hook;
    g_postHwnd = hwnd;
    if (!PostMessageW(hwnd, m, 0, 0)) {
        UnhookWindowsHookEx(hook);
        g_postHook = nullptr;
        g_postHwnd = nullptr;
    }
}

using LoadLibraryExW_t = decltype(&LoadLibraryExW);
LoadLibraryExW_t LoadLibraryExW_Original = nullptr;
HMODULE WINAPI LoadLibraryExW_Hook(LPCWSTR name, HANDLE file, DWORD flags) {
    HMODULE mod = LoadLibraryExW_Original(name, file, flags);
    if (mod && !g_shuttingDown && GetModuleHandleW(L"Taskbar.dll") == mod) {
        TryHookTaskbarDllSymbols(mod, true);
    }
    return mod;
}

} // namespace

// ============================================================================
// Windhawk Entry Points (Dual-Role: windhawk.exe Manager + explorer.exe Badge)
// ============================================================================
BOOL Wh_ModInit() {
    g_shuttingDown.store(false);

    DWORD sessionId = 0;
    if (!ProcessIdToSessionId(GetCurrentProcessId(), &sessionId) || sessionId == 0) {
        return FALSE;
    }

    if (IsCurrentProcessName(L"windhawk.exe")) {
        g_isExplorerProcess = false;
        return TryBecomeManagerOwner() ? TRUE : FALSE;
    }

    if (IsCurrentProcessName(L"explorer.exe")) {
        g_isExplorerProcess = true;
        {
            std::lock_guard<std::mutex> lock(g_stateMutex);
            LoadWindhawkSettingsOnly(g_config);
        }
        GetPostMsgId();
        TryHookTaskbarDllSymbols(GetModuleHandleW(L"Taskbar.dll"), false);

        if (HMODULE kb = GetModuleHandleW(L"kernelbase.dll")) {
            auto target = reinterpret_cast<LoadLibraryExW_t>(GetProcAddress(kb, "LoadLibraryExW"));
            if (target) {
                WindhawkUtils::SetFunctionHook(target, LoadLibraryExW_Hook, &LoadLibraryExW_Original);
            }
        }

        // Nếu người dùng tắt icon khay windhawk.exe, tự động dự phòng sau 2 giây
        g_fallbackWatcher = std::thread([]() {
            for (int i = 0; i < 20 && !g_shuttingDown.load(); ++i) {
                Sleep(100);
            }
            if (!g_shuttingDown.load()) {
                TryBecomeManagerOwner();
            }
        });
        return TRUE;
    }

    return FALSE;
}

void Wh_ModAfterInit() {
    if (!g_isExplorerProcess) return;
    TryHookTaskbarDllSymbols(GetModuleHandleW(L"Taskbar.dll"), true);
    if (HWND hTray = FindCurrentProcessTaskbarWnd()) {
        RunFromWindowThread(hTray, [](PVOID) { EnsureTaskbarBadgeInjectedOnThread(); }, nullptr);
    }
}

void Wh_ModBeforeUninit() {
    g_shuttingDown.store(true);

    if (g_fallbackWatcher.joinable()) {
        g_fallbackWatcher.join();
    }

    if (g_isExplorerProcess) {
        if (HWND hTray = FindCurrentProcessTaskbarWnd()) {
            RunFromWindowThread(hTray, [](PVOID) {
                UnhookPendingPost();
                if (g_taskbarWnd) KillTimer(g_taskbarWnd, kTaskbarEnsureTimerId);
                g_taskbarTimerStarted = false;
                RemoveInjectedTaskbarBadge();
                g_taskbarWnd = nullptr;
            }, nullptr);
        }
    }

    StopManagerOwner();
    CloseIpcMapping();
}

void Wh_ModUninit() {
    g_shuttingDown.store(true);
    StopManagerOwner();
    CloseIpcMapping();
}

void Wh_ModSettingsChanged() {
    bool isDark = true;
    {
        std::lock_guard<std::mutex> lock(g_stateMutex);
        LoadWindhawkSettingsOnly(g_config);
        isDark = ResolveIsDarkMode(g_config.themeMode);
        if (g_isManagerOwner) {
            SaveConfigLocked();
            HWND hMsg = g_msgHwnd.load();
            if (hMsg && IsWindow(hMsg)) {
                SetTimer(hMsg, kTimerTrimId, static_cast<UINT>(g_config.trimIntervalSeconds * 1000), nullptr);
                PostMessageW(hMsg, WM_APP_RELOAD_HOTKEY, 0, 0);
            }
        }
    }

    HWND hUi = g_uiHwnd.load();
    if (hUi && IsWindow(hUi)) {
        ApplyWindowMicaAndTheme(hUi, isDark, true);
        InvalidateRect(hUi, nullptr, FALSE);
    }

    if (g_isExplorerProcess) {
        if (HWND hTray = FindCurrentProcessTaskbarWnd()) {
            RunFromWindowThread(hTray, [](PVOID) { EnsureTaskbarBadgeInjectedOnThread(); }, nullptr);
        }
    }
}
// ==WindhawkMod==
// @id              startup-process-manager
// @name            Startup Process Manager (WinUI 3 Style)
// @description     Manage and auto-start background processes and sequential CMD/PowerShell command chains with a Windows 11 WinUI 3 Mica UI, live log viewer, RAM trimming, and EcoQoS.
// @description:vi-VN Trình quản lý tiến trình và chuỗi lệnh tự khởi động cùng Windows với giao diện WinUI 3 Mica chuẩn Windows 11, xem log trực tiếp, tối ưu RAM và EcoQoS.
// @version         2.0.1
// @author          caotu2005
// @github          https://github.com/caotu2005
// @include         windhawk.exe
// @compilerOptions -ladvapi32 -lcrypt32 -ld2d1 -ldwrite -ldwmapi -lgdi32 -lgdiplus -liphlpapi -lshell32 -lpsapi -lshlwapi -lole32 -luuid
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Startup Process Manager (WinUI 3 Style)

![Startup Process Manager](https://raw.githubusercontent.com/caotu2k5/windhawk-mods-resources/main/quanlytientrinhcanhan/quanlytientrinhcanhan.png)

A lightweight Windhawk tool mod for managing and auto-starting background processes, local servers, or sequential CMD / PowerShell command chains on Windows.

## Features
- **Dedicated tool process**: Runs in its own `windhawk.exe` process rather than inside `explorer.exe`, so restarting Explorer never interrupts managed processes.
- **Optional native Taskbar Badge**: Publishes live running status and RAM to shared memory (`Local\WindhawkStartupManager_IPC_v2`) for the companion `startup-process-manager-taskbar-badge` Explorer mod.
- **Native Windows 11 WinUI 3 Mica UI**: Rendered with Direct2D and DirectWrite (`Segoe UI Variable` + `Segoe Fluent Icons`) with automatic Light / Dark / System theme support.
- **Sequential multi-command runner**: Define one or more commands per profile (e.g., activate a virtual environment, then launch a server) executed sequentially in native 64-bit CMD or PowerShell.
- **Live log viewer**: Stream real-time `stdout` and `stderr` output for each profile with copy and clear actions.
- **Memory & power management**: Process-tree cleanup via Windows Job Objects, optional per-profile RAM limits, periodic Working Set trimming, and EcoQoS low-priority mode.
- **Localhost auto-open**: Optionally watches a configured TCP port and opens `http://localhost:<port>` once listening.

## How to open
- Click the **System Tray icon**, or
- Press the configured global hotkey (default: **`Alt + M`**, customizable in the app's Settings tab).
*/
// ==/WindhawkModReadme==

#include <windhawk_utils.h>

#include <windows.h>
#include <dwmapi.h>
#include <d2d1.h>
#include <dwrite.h>
#include <iphlpapi.h>
#include <objidl.h>
#include <shellapi.h>
#include <shlwapi.h>
#include <shobjidl.h>
#include <psapi.h>
#include <sddl.h>
#include <wincrypt.h>

#include <algorithm>
#include <atomic>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <limits>
#include <mutex>
#include <optional>
#include <string>
#include <string_view>
#include <thread>
#include <unordered_map>
#include <utility>
#include <vector>

using std::max;
using std::min;
#include <gdiplus.h>

// ============================================================================
// Constants & Localization Helpers
// ============================================================================
namespace {

constexpr DWORD kDwmwaUseImmersiveDarkMode   = 20;
constexpr DWORD kDwmwaWindowCornerPreference = 33;
constexpr DWORD kDwmwaSystemBackdropType     = 38;
constexpr DWORD kDwmwcpRound                 = 2;
constexpr DWORD kDwmsbtMainWindow            = 2; // Windows 11 Mica

constexpr UINT WM_APP_TRAY_ICON              = WM_APP + 101;
constexpr UINT WM_APP_OPEN_UI                = WM_APP + 102;
constexpr UINT WM_APP_QUIT_THREAD            = WM_APP + 104;
constexpr UINT WM_APP_TOGGLE_UI              = WM_APP + 105;
constexpr UINT WM_APP_RELOAD_HOTKEY          = WM_APP + 106;
constexpr UINT WM_APP_RESTART_MANAGER        = WM_APP + 107;

bool IsVietnameseUi() {
    static const bool isVi = (PRIMARYLANGID(GetUserDefaultUILanguage()) == LANG_VIETNAMESE);
    return isVi;
}

const wchar_t* Loc(const wchar_t* en, const wchar_t* vi) {
    return IsVietnameseUi() ? vi : en;
}

HINSTANCE GetModHInstance() {
    HMODULE hMod = nullptr;
    GetModuleHandleExW(
        GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS | GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
        reinterpret_cast<LPCWSTR>(&GetModHInstance),
        &hMod);
    return hMod ? static_cast<HINSTANCE>(hMod) : GetModuleHandleW(nullptr);
}

UINT               g_wmTaskbarCreated = 0;
std::atomic<DWORD> g_workerThreadId{0};
std::atomic<HWND>  g_activeEditDlgHwnd{nullptr};
std::atomic<bool>  g_workerStopRequested{false};

enum class HotkeyPreset {
    AltM     = 0,
    AltTilde = 1,
    CtrlAltM = 2,
    F9       = 3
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

ATOM             g_hotkeyAtom       = 0;
bool             g_hotkeyRegistered = false;
std::atomic<int> g_hotkeyStatus{0}; // 0 = pending, 1 = active, 2 = conflict/in use

constexpr UINT_PTR kTimerRefreshId    = 1;
constexpr UINT_PTR kTimerTrimId       = 2;
constexpr UINT_PTR kTimerBootId       = 3;
constexpr UINT_PTR kTimerPollId       = 4;

constexpr UINT IDM_TRAY_OPEN          = 4001;
constexpr UINT IDM_TRAY_TOGGLE_AUTO   = 4002;
constexpr UINT IDM_TRAY_START_ALL     = 4003;
constexpr UINT IDM_TRAY_STOP_ALL      = 4004;
constexpr UINT IDM_TRAY_TRIM_RAM      = 4005;
constexpr UINT IDM_TRAY_RESTART_ALL   = 4006;
constexpr UINT IDM_TRAY_RESTART_MGR   = 4007;

constexpr int IDC_EDIT_NAME           = 5001;
constexpr int IDC_EDIT_WORKDIR        = 5002;
constexpr int IDC_EDIT_PORT           = 5005;
constexpr int IDC_EDIT_RAMLIMIT       = 5006;
constexpr int IDC_CHK_AUTOSTART       = 5007;
constexpr int IDC_CHK_ECOQOS          = 5008;
constexpr int IDC_CHK_OPENBROWSER     = 5009;
constexpr int IDC_BTN_SAVE            = 5010;
constexpr int IDC_BTN_CANCEL          = 5011;
constexpr int IDC_BTN_ADD_CMD         = 5012;
constexpr int IDC_BTN_BROWSE_WORKDIR  = 5013;
constexpr int kMaxProfileCommands     = 8;
constexpr int IDC_EDIT_CMD_BASE       = 5100;
constexpr int IDC_BTN_DEL_CMD_BASE    = 5200;
constexpr int IDC_BTN_BROWSE_CMD_BASE = 5300;
constexpr int IDC_LOG_EDIT            = 5020;
constexpr int IDC_LOG_BTN_COPY        = 5021;
constexpr int IDC_LOG_BTN_CLEAR       = 5022;
constexpr int IDC_LOG_BTN_CLOSE       = 5023;
constexpr UINT_PTR kTimerLogRefreshId = 11;

enum class ThemeMode {
    System = 0,
    Dark   = 1,
    Light  = 2
};

UINT GetWindowDpiSafe(HWND hwnd) {
    if (hwnd) {
        UINT dpi = GetDpiForWindow(hwnd);
        if (dpi > 0) return dpi;
    }
    return 96;
}

int ScaleDpi(int val, UINT dpi) {
    return MulDiv(val, static_cast<int>(dpi), 96);
}

bool IsRunningUnderWow64() {
    BOOL isWow64 = FALSE;
    return IsWow64Process(GetCurrentProcess(), &isWow64) && isWow64;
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
    D2D1_COLOR_F warnStatus;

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
        p.warnStatus      = Rgba(252, 225, 0, 1.0f);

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
        p.warnStatus      = Rgba(157, 93, 0, 1.0f);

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
// Data Models & Global Manager State
// ============================================================================
struct ProcessProfile {
    std::wstring              id;
    std::wstring              name;
    std::wstring              workingDir;
    std::vector<std::wstring> commands;
    int                       localhostPort = 0;
    int                       ramLimitMb    = 0;
    bool                      autoStart     = true;
    bool                      ecoMode       = false;
    bool                      openBrowser   = true;

    HANDLE                    hJob             = nullptr;
    DWORD                     rootPid          = 0;
    bool                      running          = false;
    bool                      browserOpened    = false;
    double                    ramMb            = 0.0;
    int                       processCount     = 0;
    std::wstring              activeScriptPath;
    std::wstring              statusText;
};

struct AppConfig {
    bool         autoStartAtLogin      = false;
    ThemeMode    themeMode             = ThemeMode::System;
    HotkeyPreset hotkeyPreset          = HotkeyPreset::AltM;
    int          bootDelaySeconds      = 5;
    bool         autoTrimRam           = true;
    int          trimIntervalSeconds   = 60;
    bool         autoOpenBrowser       = true;
    bool         stopProcessesOnUnload = true;
};

std::mutex                  g_stateMutex;
AppConfig                   g_config;
std::vector<ProcessProfile> g_profiles;

[[clang::no_destroy]] std::optional<std::thread> g_workerThread;
std::atomic<HWND>           g_msgHwnd{nullptr};
std::atomic<HWND>           g_uiHwnd{nullptr};
std::atomic<HWND>           g_logHwnd{nullptr};
std::atomic<bool>           g_bootAutoStartDone{false};

NOTIFYICONDATAW             g_nid{};
bool                        g_trayAdded    = false;
ULONG_PTR                   g_gdiplusToken = 0;

// ============================================================================
// Shared Memory IPC v2 (32-bit Tool Mod <-> 64-bit Explorer Taskbar Badge Mod)
// ============================================================================
constexpr PCWSTR kIpcMappingName        = L"Local\\WindhawkStartupManager_IPC_v2";
constexpr int    kMaxSharedRunningItems = 16;

#pragma pack(push, 8)
struct SharedRunningItem {
    wchar_t name[96];
    double  ramMb;
    int32_t port;
    int32_t reserved;
};

struct SharedManagerState {
    uint32_t          version;
    uint32_t          managerPid;
    uint64_t          managerMsgHwnd;
    int32_t           runningCount;
    int32_t           totalCount;
    double            totalRamMb;
    int32_t           autoStartOn;
    int32_t           itemCount;
    SharedRunningItem items[kMaxSharedRunningItems];
};
#pragma pack(pop)

HANDLE              g_ipcMap  = nullptr;
SharedManagerState* g_ipcView = nullptr;

bool EnsureIpcMapping() {
    if (g_ipcView) return true;
    if (!g_ipcMap) {
        SECURITY_ATTRIBUTES sa{};
        sa.nLength = sizeof(sa);
        sa.bInheritHandle = FALSE;
        PSECURITY_DESCRIPTOR pSd = nullptr;
        LPSECURITY_ATTRIBUTES pSa = nullptr;
        if (ConvertStringSecurityDescriptorToSecurityDescriptorW(
                L"D:(A;;GRGW;;;WD)S:(ML;;NW;;;LW)", SDDL_REVISION_1, &pSd, nullptr)) {
            sa.lpSecurityDescriptor = pSd;
            pSa = &sa;
        }
        g_ipcMap = CreateFileMappingW(
            INVALID_HANDLE_VALUE, pSa, PAGE_READWRITE,
            0, sizeof(SharedManagerState), kIpcMappingName);
        if (pSd) LocalFree(pSd);
    }
    if (!g_ipcMap) return false;
    g_ipcView = static_cast<SharedManagerState*>(
        MapViewOfFile(g_ipcMap, FILE_MAP_ALL_ACCESS, 0, 0, sizeof(SharedManagerState)));
    if (g_ipcView) {
        ZeroMemory(g_ipcView, sizeof(SharedManagerState));
    }
    return g_ipcView != nullptr;
}

void PublishSharedStateLocked() {
    if (!EnsureIpcMapping() || !g_ipcView) return;
    int32_t running  = 0;
    int32_t itemIdx  = 0;
    double  totalRam = 0.0;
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
                dst.reserved = 0;
                itemIdx++;
            }
        }
    }
    g_ipcView->version        = 2;
    g_ipcView->managerPid     = GetCurrentProcessId();
    g_ipcView->managerMsgHwnd = static_cast<uint64_t>(reinterpret_cast<uintptr_t>(g_msgHwnd.load()));
    g_ipcView->runningCount   = running;
    g_ipcView->totalCount     = static_cast<int32_t>(g_profiles.size());
    g_ipcView->totalRamMb     = totalRam;
    g_ipcView->autoStartOn    = g_config.autoStartAtLogin ? 1 : 0;
    g_ipcView->itemCount      = itemIdx;
}

void CloseIpcMapping() {
    if (g_ipcView) {
        ZeroMemory(g_ipcView, sizeof(SharedManagerState));
        UnmapViewOfFile(g_ipcView);
        g_ipcView = nullptr;
    }
    if (g_ipcMap) {
        CloseHandle(g_ipcMap);
        g_ipcMap = nullptr;
    }
}



ThemeMode ParseThemeMode(const std::wstring& s) {
    if (s == L"dark")  return ThemeMode::Dark;
    if (s == L"light") return ThemeMode::Light;
    return ThemeMode::System;
}

const wchar_t* ThemeModeToString(ThemeMode m) {
    if (m == ThemeMode::Dark)  return L"dark";
    if (m == ThemeMode::Light) return L"light";
    return L"system";
}

const wchar_t* ThemeModeDisplayName(ThemeMode m, bool resolvedDark) {
    if (m == ThemeMode::Dark)  return Loc(L"Dark", L"Tối");
    if (m == ThemeMode::Light) return Loc(L"Light", L"Sáng");
    return resolvedDark
        ? Loc(L"System (Dark)", L"Hệ thống (Tối)")
        : Loc(L"System (Light)", L"Hệ thống (Sáng)");
}

// ============================================================================
// Windhawk Storage & Settings (Per-User SID Isolation + DPAPI Profile Blob)
// ============================================================================
std::wstring GetCurrentUserSid() {
    static const std::wstring sid = []() -> std::wstring {
        HANDLE hToken = nullptr;
        if (!OpenProcessToken(GetCurrentProcess(), TOKEN_QUERY, &hToken)) {
            return L"";
        }
        DWORD len = 0;
        GetTokenInformation(hToken, TokenUser, nullptr, 0, &len);
        std::wstring result;
        if (len > 0) {
            std::vector<BYTE> buf(len, 0);
            if (GetTokenInformation(hToken, TokenUser, buf.data(), len, &len)) {
                auto* tu = reinterpret_cast<TOKEN_USER*>(buf.data());
                LPWSTR sidStr = nullptr;
                if (ConvertSidToStringSidW(tu->User.Sid, &sidStr) && sidStr) {
                    result = sidStr;
                    LocalFree(sidStr);
                }
            }
        }
        CloseHandle(hToken);
        return result;
    }();
    return sid;
}

std::wstring UserStorageKey(const wchar_t* name) {
    const std::wstring& sid = GetCurrentUserSid();
    if (sid.empty() || !name) return L"";
    return L"User_" + sid + L"_" + name;
}

std::wstring GetModStorageDir() {
    wchar_t path[MAX_PATH] = {};
    size_t len = Wh_GetModStoragePath(path, ARRAYSIZE(path));
    if (len == 0 || len >= ARRAYSIZE(path)) {
        return L"";
    }
    CreateDirectoryW(path, nullptr);
    return std::wstring(path);
}

std::wstring GetUserProfilesBlobPath() {
    std::wstring sid = GetCurrentUserSid();
    std::wstring dir = GetModStorageDir();
    if (sid.empty() || dir.empty()) return L"";
    if (dir.back() != L'\\') dir.push_back(L'\\');
    return dir + L"profiles_" + sid + L".dpapi";
}

std::wstring GetUserRunnerTempDir() {
    wchar_t tempPath[MAX_PATH] = {};
    DWORD len = GetTempPathW(ARRAYSIZE(tempPath), tempPath);
    if (len == 0 || len >= ARRAYSIZE(tempPath)) {
        return L"";
    }
    std::wstring dir(tempPath, len);
    if (!dir.empty() && dir.back() != L'\\') dir.push_back(L'\\');
    dir += L"WindhawkStartupManager";
    CreateDirectoryW(dir.c_str(), nullptr);
    return dir;
}

std::wstring ReadStorageStr(const std::wstring& key, const wchar_t* defVal) {
    if (key.empty()) return defVal ? std::wstring(defVal) : L"";
    wchar_t buf[4096] = {};
    size_t len = Wh_GetStringValue(key.c_str(), buf, ARRAYSIZE(buf));
    if (len == 0) {
        return defVal ? std::wstring(defVal) : L"";
    }
    return std::wstring(buf);
}

int ReadStorageInt(const std::wstring& key, int defVal) {
    if (key.empty()) return defVal;
    return Wh_GetIntValue(key.c_str(), defVal);
}

constexpr uint32_t kProfilesBlobMagic   = 0x5753504D; // 'WSPM'
constexpr uint32_t kProfilesBlobVersion = 1;

void AppendU32(std::vector<BYTE>& out, uint32_t v) {
    out.push_back(static_cast<BYTE>(v & 0xFF));
    out.push_back(static_cast<BYTE>((v >> 8) & 0xFF));
    out.push_back(static_cast<BYTE>((v >> 16) & 0xFF));
    out.push_back(static_cast<BYTE>((v >> 24) & 0xFF));
}

void AppendI32(std::vector<BYTE>& out, int32_t v) {
    AppendU32(out, static_cast<uint32_t>(v));
}

void AppendWString(std::vector<BYTE>& out, const std::wstring& s) {
    uint32_t chars = static_cast<uint32_t>(s.size());
    AppendU32(out, chars);
    if (chars > 0) {
        const BYTE* p = reinterpret_cast<const BYTE*>(s.data());
        out.insert(out.end(), p, p + chars * sizeof(wchar_t));
    }
}

bool ReadU32(const BYTE* data, size_t size, size_t& off, uint32_t& out) {
    if (off + 4 > size) return false;
    out = static_cast<uint32_t>(data[off]) |
          (static_cast<uint32_t>(data[off + 1]) << 8) |
          (static_cast<uint32_t>(data[off + 2]) << 16) |
          (static_cast<uint32_t>(data[off + 3]) << 24);
    off += 4;
    return true;
}

bool ReadI32(const BYTE* data, size_t size, size_t& off, int32_t& out) {
    uint32_t u = 0;
    if (!ReadU32(data, size, off, u)) return false;
    out = static_cast<int32_t>(u);
    return true;
}

bool ReadWString(const BYTE* data, size_t size, size_t& off, std::wstring& out) {
    uint32_t chars = 0;
    if (!ReadU32(data, size, off, chars)) return false;
    if (chars > 65536) return false;
    size_t bytes = static_cast<size_t>(chars) * sizeof(wchar_t);
    if (off + bytes > size) return false;
    out.assign(reinterpret_cast<const wchar_t*>(data + off), chars);
    off += bytes;
    return true;
}

std::vector<BYTE> SerializeProfilesBlobLocked() {
    std::vector<BYTE> buf;
    buf.reserve(512);
    AppendU32(buf, kProfilesBlobMagic);
    AppendU32(buf, kProfilesBlobVersion);
    AppendU32(buf, static_cast<uint32_t>(g_profiles.size()));
    for (const auto& p : g_profiles) {
        AppendWString(buf, p.id);
        AppendWString(buf, p.name);
        AppendWString(buf, p.workingDir);
        uint32_t cmdCount = static_cast<uint32_t>(min<size_t>(p.commands.size(), kMaxProfileCommands));
        AppendU32(buf, cmdCount);
        for (uint32_t c = 0; c < cmdCount; ++c) {
            AppendWString(buf, p.commands[c]);
        }
        AppendI32(buf, p.localhostPort);
        AppendI32(buf, p.ramLimitMb);
        BYTE flags = (p.autoStart ? 1 : 0) | (p.ecoMode ? 2 : 0) | (p.openBrowser ? 4 : 0);
        buf.push_back(flags);
    }
    return buf;
}

bool DeserializeProfilesBlob(const BYTE* data, size_t size, std::vector<ProcessProfile>& outProfiles) {
    size_t off = 0;
    uint32_t magic = 0, version = 0, count = 0;
    if (!ReadU32(data, size, off, magic) || magic != kProfilesBlobMagic) return false;
    if (!ReadU32(data, size, off, version) || version != kProfilesBlobVersion) return false;
    if (!ReadU32(data, size, off, count) || count > 256) return false;

    std::vector<ProcessProfile> parsed;
    parsed.reserve(count);
    for (uint32_t i = 0; i < count; ++i) {
        ProcessProfile p;
        if (!ReadWString(data, size, off, p.id)) return false;
        if (!ReadWString(data, size, off, p.name)) return false;
        if (!ReadWString(data, size, off, p.workingDir)) return false;

        uint32_t cmdCount = 0;
        if (!ReadU32(data, size, off, cmdCount) || cmdCount > static_cast<uint32_t>(kMaxProfileCommands)) {
            return false;
        }
        p.commands.clear();
        for (uint32_t c = 0; c < cmdCount; ++c) {
            std::wstring cmd;
            if (!ReadWString(data, size, off, cmd)) return false;
            if (!cmd.empty()) p.commands.push_back(std::move(cmd));
        }
        if (p.commands.empty()) p.commands.push_back(L"");

        int32_t port = 0, ram = 0;
        if (!ReadI32(data, size, off, port) || !ReadI32(data, size, off, ram)) return false;
        if (off + 1 > size) return false;
        BYTE flags = data[off++];

        p.localhostPort = port;
        p.ramLimitMb    = ram;
        p.autoStart     = (flags & 1) != 0;
        p.ecoMode       = (flags & 2) != 0;
        p.openBrowser   = (flags & 4) != 0;
        p.statusText    = Loc(L"Stopped", L"Đã dừng");
        parsed.push_back(std::move(p));
    }
    if (off != size) return false;
    outProfiles = std::move(parsed);
    return true;
}

void SaveProfilesLocked() {
    std::wstring blobPath = GetUserProfilesBlobPath();
    const std::wstring& sid = GetCurrentUserSid();
    if (blobPath.empty() || sid.empty()) return;

    std::vector<BYTE> plain = SerializeProfilesBlobLocked();
    DATA_BLOB inBlob{};
    inBlob.pbData = plain.data();
    inBlob.cbData = static_cast<DWORD>(plain.size());

    DATA_BLOB entropy{};
    entropy.pbData = reinterpret_cast<BYTE*>(const_cast<wchar_t*>(sid.data()));
    entropy.cbData = static_cast<DWORD>(sid.size() * sizeof(wchar_t));

    DATA_BLOB outBlob{};
    if (!CryptProtectData(
            &inBlob, L"WindhawkStartupProcessManager_Profiles_v1",
            &entropy, nullptr, nullptr, CRYPTPROTECT_UI_FORBIDDEN, &outBlob)) {
        Wh_Log(L"CryptProtectData failed: %lu", GetLastError());
        return;
    }

    std::wstring tmpPath = blobPath + L".tmp";
    HANDLE hFile = CreateFileW(tmpPath.c_str(), GENERIC_WRITE, 0, nullptr,
                               CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, nullptr);
    bool wrote = false;
    if (hFile != INVALID_HANDLE_VALUE) {
        DWORD written = 0;
        wrote = WriteFile(hFile, outBlob.pbData, outBlob.cbData, &written, nullptr) != FALSE &&
                written == outBlob.cbData;
        CloseHandle(hFile);
    }
    LocalFree(outBlob.pbData);

    if (wrote) {
        if (!MoveFileExW(tmpPath.c_str(), blobPath.c_str(), MOVEFILE_REPLACE_EXISTING)) {
            DeleteFileW(tmpPath.c_str());
        }
    } else {
        DeleteFileW(tmpPath.c_str());
    }
}

void SaveGlobalConfigLocked() {
    if (GetCurrentUserSid().empty()) return;
    Wh_SetIntValue(UserStorageKey(L"Cfg_AutoStartAtLogin").c_str(),      g_config.autoStartAtLogin ? 1 : 0);
    Wh_SetStringValue(UserStorageKey(L"Cfg_ThemeMode").c_str(),          ThemeModeToString(g_config.themeMode));
    Wh_SetStringValue(UserStorageKey(L"Cfg_HotkeyPreset").c_str(),       GetHotkeySpec(g_config.hotkeyPreset).id);
    Wh_SetIntValue(UserStorageKey(L"Cfg_BootDelaySeconds").c_str(),      g_config.bootDelaySeconds);
    Wh_SetIntValue(UserStorageKey(L"Cfg_AutoTrimRam").c_str(),           g_config.autoTrimRam ? 1 : 0);
    Wh_SetIntValue(UserStorageKey(L"Cfg_TrimIntervalSeconds").c_str(),   g_config.trimIntervalSeconds);
    Wh_SetIntValue(UserStorageKey(L"Cfg_AutoOpenBrowser").c_str(),       g_config.autoOpenBrowser ? 1 : 0);
    Wh_SetIntValue(UserStorageKey(L"Cfg_StopProcessesOnUnload").c_str(), g_config.stopProcessesOnUnload ? 1 : 0);
}

void LoadGlobalConfigLocked(AppConfig& cfg) {
    cfg.autoStartAtLogin      = ReadStorageInt(UserStorageKey(L"Cfg_AutoStartAtLogin"), 0) != 0;
    cfg.themeMode             = ParseThemeMode(ReadStorageStr(UserStorageKey(L"Cfg_ThemeMode"), L"system"));
    cfg.hotkeyPreset          = ParseHotkeyPreset(ReadStorageStr(UserStorageKey(L"Cfg_HotkeyPreset"), L"alt_m"));
    cfg.bootDelaySeconds      = max(0, ReadStorageInt(UserStorageKey(L"Cfg_BootDelaySeconds"), 5));
    cfg.autoTrimRam           = ReadStorageInt(UserStorageKey(L"Cfg_AutoTrimRam"), 1) != 0;
    cfg.trimIntervalSeconds   = max(15, ReadStorageInt(UserStorageKey(L"Cfg_TrimIntervalSeconds"), 60));
    cfg.autoOpenBrowser       = ReadStorageInt(UserStorageKey(L"Cfg_AutoOpenBrowser"), 1) != 0;
    cfg.stopProcessesOnUnload = ReadStorageInt(UserStorageKey(L"Cfg_StopProcessesOnUnload"), 1) != 0;
}

void LoadProfilesLocked() {
    g_profiles.clear();
    std::wstring blobPath = GetUserProfilesBlobPath();
    const std::wstring& sid = GetCurrentUserSid();
    if (blobPath.empty() || sid.empty()) return;

    HANDLE hFile = CreateFileW(blobPath.c_str(), GENERIC_READ, FILE_SHARE_READ, nullptr,
                               OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, nullptr);
    if (hFile == INVALID_HANDLE_VALUE) {
        if (GetLastError() == ERROR_FILE_NOT_FOUND) {
            ProcessProfile sample;
            sample.id            = L"sample-service";
            sample.name          = Loc(L"Sample Process", L"Tiến trình mẫu");
            sample.workingDir    = L"";
            sample.commands      = { L"" };
            sample.localhostPort = 0;
            sample.ramLimitMb    = 0;
            sample.autoStart     = false;
            sample.ecoMode       = false;
            sample.openBrowser   = false;
            sample.statusText    = Loc(L"Stopped", L"Đã dừng");
            g_profiles.push_back(std::move(sample));
            SaveProfilesLocked();
        }
        return;
    }

    LARGE_INTEGER fileSize{};
    std::vector<BYTE> cipher;
    if (GetFileSizeEx(hFile, &fileSize) && fileSize.QuadPart > 0 && fileSize.QuadPart <= 4 * 1024 * 1024) {
        cipher.resize(static_cast<size_t>(fileSize.QuadPart));
        DWORD bytesRead = 0;
        if (!ReadFile(hFile, cipher.data(), static_cast<DWORD>(cipher.size()), &bytesRead, nullptr) ||
            bytesRead != cipher.size()) {
            cipher.clear();
        }
    }
    CloseHandle(hFile);

    if (cipher.empty()) {
        Wh_Log(L"Failed to read profiles blob");
        return;
    }

    DATA_BLOB inBlob{};
    inBlob.pbData = cipher.data();
    inBlob.cbData = static_cast<DWORD>(cipher.size());

    DATA_BLOB entropy{};
    entropy.pbData = reinterpret_cast<BYTE*>(const_cast<wchar_t*>(sid.data()));
    entropy.cbData = static_cast<DWORD>(sid.size() * sizeof(wchar_t));

    DATA_BLOB plainBlob{};
    if (!CryptUnprotectData(&inBlob, nullptr, &entropy, nullptr, nullptr, CRYPTPROTECT_UI_FORBIDDEN, &plainBlob)) {
        Wh_Log(L"CryptUnprotectData rejected profiles blob (error %lu); refusing to load untrusted profiles", GetLastError());
        return;
    }

    std::vector<ProcessProfile> loaded;
    if (DeserializeProfilesBlob(plainBlob.pbData, plainBlob.cbData, loaded)) {
        g_profiles = std::move(loaded);
    } else {
        Wh_Log(L"Profiles blob failed validation");
    }

    SecureZeroMemory(plainBlob.pbData, plainBlob.cbData);
    LocalFree(plainBlob.pbData);
}

void LoadAllStateLocked() {
    LoadGlobalConfigLocked(g_config);
    LoadProfilesLocked();
}

// ============================================================================
// Process & RAM Optimization Engine (Job Objects + Working Set Trim + EcoQoS)
// ============================================================================
void ApplyEcoModeToProcess(HANDLE hProcess, bool enableEco) {
    PROCESS_POWER_THROTTLING_STATE state{};
    state.Version     = PROCESS_POWER_THROTTLING_CURRENT_VERSION;
    state.ControlMask = PROCESS_POWER_THROTTLING_EXECUTION_SPEED;
    state.StateMask   = enableEco ? PROCESS_POWER_THROTTLING_EXECUTION_SPEED : 0;

    SetPriorityClass(hProcess, enableEco ? BELOW_NORMAL_PRIORITY_CLASS : NORMAL_PRIORITY_CLASS);
    SetProcessInformation(hProcess, ProcessPowerThrottling, &state, sizeof(state));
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

bool CheckLocalhostPortOpen(int port) {
    if (port <= 0 || port > 65535) return false;

    ULONG size = 0;
    if (GetTcpTable(nullptr, &size, FALSE) != ERROR_INSUFFICIENT_BUFFER || size == 0) {
        return false;
    }

    std::vector<BYTE> buf(size, 0);
    auto* table = reinterpret_cast<PMIB_TCPTABLE>(buf.data());
    if (GetTcpTable(table, &size, FALSE) != NO_ERROR) {
        return false;
    }

    for (DWORD i = 0; i < table->dwNumEntries; ++i) {
        const auto& row = table->table[i];
        if (row.dwState == MIB_TCP_STATE_LISTEN) {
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
    auto& entry = g_profileLogs[profileId];
    entry.text  = NormalizeLogNewlines(header);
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

    if (cmd.find(L"&&") != std::wstring::npos ||
        cmd.find(L"||") != std::wstring::npos ||
        cmd.find(L'|')  != std::wstring::npos ||
        cmd.find(L'>')  != std::wstring::npos ||
        cmd.find(L'<')  != std::wstring::npos ||
        cmd[0] == L'@') {
        return cmd;
    }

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

    if ((cmd.size() >= 2 && cmd[0] == L'.' && (cmd[1] == L' ' || cmd[1] == L'\t')) ||
        (cmd.size() >= 2 && cmd[0] == L'&' && (cmd[1] == L' ' || cmd[1] == L'\t'))) {
        return cmd;
    }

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

std::wstring ResolveNativeShellExecutable(bool usePowerShell) {
    wchar_t winDir[MAX_PATH] = {};
    UINT n = GetWindowsDirectoryW(winDir, ARRAYSIZE(winDir));
    std::wstring baseWin = (n > 0 && n < ARRAYSIZE(winDir)) ? std::wstring(winDir) : L"C:\\Windows";
    if (!baseWin.empty() && baseWin.back() == L'\\') baseWin.pop_back();

    bool wow64 = IsRunningUnderWow64();
    if (usePowerShell) {
        if (wow64) {
            std::wstring nativePs = baseWin + L"\\Sysnative\\WindowsPowerShell\\v1.0\\powershell.exe";
            if (GetFileAttributesW(nativePs.c_str()) != INVALID_FILE_ATTRIBUTES) {
                return nativePs;
            }
        }
        return baseWin + L"\\System32\\WindowsPowerShell\\v1.0\\powershell.exe";
    } else {
        if (wow64) {
            std::wstring nativeCmd = baseWin + L"\\Sysnative\\cmd.exe";
            if (GetFileAttributesW(nativeCmd.c_str()) != INVALID_FILE_ATTRIBUTES) {
                return nativeCmd;
            }
        }
        wchar_t comSpec[MAX_PATH] = {};
        if (GetEnvironmentVariableW(L"ComSpec", comSpec, ARRAYSIZE(comSpec)) > 0) {
            return std::wstring(comSpec);
        }
        return baseWin + L"\\System32\\cmd.exe";
    }
}

bool WriteSequentialRunnerScript(const ProcessProfile& p, const std::vector<std::wstring>& activeCmds,
                                 bool usePowerShell, std::wstring& outScriptPath) {
    // Runner scripts are executed by cmd.exe / powershell.exe, so they must live in a
    // user-private folder (%TEMP%) rather than machine-wide Windhawk mod storage.
    std::wstring scriptDir = GetUserRunnerTempDir();
    if (scriptDir.empty()) return false;
    if (scriptDir.back() != L'\\') scriptDir.push_back(L'\\');

    std::wstring safeId = SanitizeProfileTempId(p.id);
    std::wstring stamp  = std::to_wstring(GetTickCount64());
    std::string payload;

    if (usePowerShell) {
        outScriptPath = scriptDir + L"run_" + safeId + L"_" + stamp + L".ps1";
        std::wstring script =
            L"[Console]::OutputEncoding = [System.Text.Encoding]::UTF8\r\n"
            L"$OutputEncoding = [System.Text.Encoding]::UTF8\r\n";
        for (size_t i = 0; i < activeCmds.size(); ++i) {
            if (activeCmds.size() > 1) {
                wchar_t stepPrefix[96];
                swprintf(stepPrefix, 96, L"Write-Output '[Startup Manager] Step %zu/%zu: ", i + 1, activeCmds.size());
                script += stepPrefix + EscapePowerShellSingleQuoted(activeCmds[i]) + L"'\r\n";
            }
            script += FormatPowerShellCommandLine(activeCmds[i]) + L"\r\n";
        }
        payload = "\xEF\xBB\xBF" + WideToUtf8(script);
    } else {
        outScriptPath = scriptDir + L"run_" + safeId + L"_" + stamp + L".cmd";
        std::wstring script = L"@echo off\r\nchcp 65001 >nul\r\n";
        for (size_t i = 0; i < activeCmds.size(); ++i) {
            if (activeCmds.size() > 1) {
                wchar_t stepPrefix[96];
                swprintf(stepPrefix, 96, L"echo [Startup Manager] Step %zu/%zu: ", i + 1, activeCmds.size());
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

// ============================================================================
// Joinable Pipe Reader Threads (Safe Unload with CancelSynchronousIo)
// ============================================================================
struct PipeReaderEntry {
    HANDLE            hThread   = nullptr;
    HANDLE            hReadPipe = nullptr;
    HANDLE            hProcess  = nullptr;
    std::wstring      profileId;
    std::wstring      scriptPath;
    std::atomic<bool> cancelRequested{false};
    std::atomic<bool> finished{false};
};

std::mutex                    g_readersMutex;
std::vector<PipeReaderEntry*> g_pipeReaders;

DWORD WINAPI PipeReaderThreadProc(LPVOID param) {
    auto* entry = static_cast<PipeReaderEntry*>(param);
    char buf[4096];
    DWORD bytesRead = 0;

    while (!entry->cancelRequested.load() &&
           ReadFile(entry->hReadPipe, buf, sizeof(buf), &bytesRead, nullptr) &&
           bytesRead > 0) {
        AppendProfileLogText(entry->profileId, BytesToWideLog(buf, static_cast<int>(bytesRead)));
    }

    if (entry->hReadPipe) {
        CloseHandle(entry->hReadPipe);
        entry->hReadPipe = nullptr;
    }

    if (entry->hProcess) {
        if (!entry->cancelRequested.load()) {
            WaitForSingleObject(entry->hProcess, 1500);
            DWORD exitCode = 0;
            if (GetExitCodeProcess(entry->hProcess, &exitCode) && exitCode != STILL_ACTIVE) {
                AppendProfileLogText(
                    entry->profileId,
                    std::wstring(L"\n[Startup Manager] ") +
                    Loc(L"Process exited (Exit code: ", L"Tiến trình đã kết thúc (Exit code: ") +
                    std::to_wstring(exitCode) + L")\n");
            }
            if (!entry->scriptPath.empty()) {
                DeleteFileW(entry->scriptPath.c_str());
            }
        }
        CloseHandle(entry->hProcess);
        entry->hProcess = nullptr;
    }

    entry->finished.store(true);
    return 0;
}

void ReapFinishedPipeReaders() {
    std::vector<PipeReaderEntry*> toDelete;
    {
        std::lock_guard<std::mutex> lock(g_readersMutex);
        auto it = g_pipeReaders.begin();
        while (it != g_pipeReaders.end()) {
            PipeReaderEntry* e = *it;
            if (e->finished.load() && e->hThread && WaitForSingleObject(e->hThread, 0) == WAIT_OBJECT_0) {
                toDelete.push_back(e);
                it = g_pipeReaders.erase(it);
            } else {
                ++it;
            }
        }
    }
    for (PipeReaderEntry* e : toDelete) {
        if (e->hThread) CloseHandle(e->hThread);
        delete e;
    }
}

void ShutdownAllPipeReaders() {
    std::vector<PipeReaderEntry*> readers;
    {
        std::lock_guard<std::mutex> lock(g_readersMutex);
        readers.swap(g_pipeReaders);
    }
    for (PipeReaderEntry* e : readers) {
        e->cancelRequested.store(true);
        if (e->hThread) {
            while (WaitForSingleObject(e->hThread, 100) == WAIT_TIMEOUT) {
                CancelSynchronousIo(e->hThread);
            }
            CloseHandle(e->hThread);
        }
        delete e;
    }
}

bool StartProfileLocked(ProcessProfile& p) {
    if (p.running && p.hJob) return true;

    ReapFinishedPipeReaders();

    std::vector<std::wstring> activeCmds;
    for (const auto& c : p.commands) {
        std::wstring trimmed = TrimWhitespace(c);
        if (!trimmed.empty()) activeCmds.push_back(trimmed);
    }

    if (activeCmds.empty()) {
        p.statusText = Loc(L"Error: No command configured", L"Lỗi: Chưa nhập lệnh thực thi");
        ResetProfileLog(p.id, Loc(
            L"[Startup Manager] Error: No command configured.\n",
            L"[Startup Manager] Lỗi: Chưa nhập lệnh thực thi nào.\n"));
        return false;
    }

    bool usePowerShell = ShouldUsePowerShellRunner(activeCmds);
    std::wstring scriptPath;
    if (!WriteSequentialRunnerScript(p, activeCmds, usePowerShell, scriptPath)) {
        p.statusText = Loc(L"Error: Could not write runner script", L"Lỗi: Không tạo được kịch bản tạm");
        ResetProfileLog(p.id, Loc(
            L"[Startup Manager] Error: Could not write temporary runner script in user temp directory.\n",
            L"[Startup Manager] Lỗi: Không thể ghi tệp kịch bản tạm trong thư mục %TEMP% của người dùng.\n"));
        return false;
    }

    HANDLE hJob = CreateJobObjectW(nullptr, nullptr);
    if (!hJob) {
        DeleteFileW(scriptPath.c_str());
        p.statusText = Loc(L"Error: CreateJobObject failed", L"Lỗi: Không tạo được Job Object");
        ResetProfileLog(p.id, Loc(
            L"[Startup Manager] Error: CreateJobObjectW failed.\n",
            L"[Startup Manager] Lỗi: Không tạo được Job Object.\n"));
        return false;
    }

    JOBOBJECT_EXTENDED_LIMIT_INFORMATION jeli{};
    jeli.BasicLimitInformation.LimitFlags = JOB_OBJECT_LIMIT_KILL_ON_JOB_CLOSE;
    bool ramLimitClamped = false;
    if (p.ramLimitMb > 0) {
        uint64_t limitBytes = static_cast<uint64_t>(p.ramLimitMb) * 1024ULL * 1024ULL;
        constexpr uint64_t kMaxSizeT = static_cast<uint64_t>((std::numeric_limits<SIZE_T>::max)());
        if (limitBytes > kMaxSizeT) {
            // Guard against 32-bit SIZE_T wrap-around under WOW64
            limitBytes = static_cast<uint64_t>(0xFFF00000ULL);
            ramLimitClamped = true;
        }
        jeli.BasicLimitInformation.LimitFlags |= JOB_OBJECT_LIMIT_JOB_MEMORY;
        jeli.JobMemoryLimit = static_cast<SIZE_T>(limitBytes);
    }
    SetInformationJobObject(hJob, JobObjectExtendedLimitInformation, &jeli, sizeof(jeli));

    std::wstring shellExe = ResolveNativeShellExecutable(usePowerShell);
    std::wstring cmdLine;
    if (usePowerShell) {
        cmdLine = L"\"" + shellExe + L"\" -NoLogo -NoProfile -ExecutionPolicy Bypass -File \"" + scriptPath + L"\"";
    } else {
        cmdLine = L"\"" + shellExe + L"\" /d /c \"\"" + scriptPath + L"\"\"";
    }

    SYSTEMTIME st{};
    GetLocalTime(&st);
    wchar_t hdrBuf[256];
    swprintf(hdrBuf, 256,
             Loc(L"[%02d:%02d:%02d] Starting profile: %s (%zu command(s))\n",
                 L"[%02d:%02d:%02d] Khởi chạy kịch bản: %s (%zu lệnh)\n"),
             st.wHour, st.wMinute, st.wSecond, p.name.c_str(), activeCmds.size());
    std::wstring logHeader = hdrBuf;
    logHeader += std::wstring(Loc(L"Working Dir: ", L"Thư mục: ")) +
                 (p.workingDir.empty() ? Loc(L"(default)", L"(mặc định)") : p.workingDir) + L"\n";
    for (size_t i = 0; i < activeCmds.size(); ++i) {
        logHeader += std::wstring(Loc(L"Command ", L"Lệnh ")) + std::to_wstring(i + 1) + L":  " + activeCmds[i] + L"\n";
    }
    if (ramLimitClamped) {
        logHeader += Loc(
            L"[Note] RAM limit clamped to 4095 MB because the tool host is 32-bit (WOW64).\n",
            L"[Lưu ý] Giới hạn RAM được giới hạn ở 4095 MB do tiến trình host là 32-bit (WOW64).\n");
    }
    logHeader += L"------------------------------------------------------------\n";
    ResetProfileLog(p.id, logHeader);

    // Create anonymous pipe and restrict handle inheritance strictly to hWritePipe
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

    STARTUPINFOEXW siEx{};
    siEx.StartupInfo.cb          = sizeof(siEx);
    siEx.StartupInfo.dwFlags     = STARTF_USESHOWWINDOW;
    siEx.StartupInfo.wShowWindow = SW_HIDE;

    std::vector<BYTE> attrListBuf;
    bool hasAttrList = false;
    if (hasPipe) {
        siEx.StartupInfo.dwFlags   |= STARTF_USESTDHANDLES;
        siEx.StartupInfo.hStdOutput = hWritePipe;
        siEx.StartupInfo.hStdError  = hWritePipe;
        siEx.StartupInfo.hStdInput  = nullptr;

        SIZE_T attrSize = 0;
        InitializeProcThreadAttributeList(nullptr, 1, 0, &attrSize);
        if (attrSize > 0) {
            attrListBuf.resize(attrSize);
            siEx.lpAttributeList = reinterpret_cast<LPPROC_THREAD_ATTRIBUTE_LIST>(attrListBuf.data());
            if (InitializeProcThreadAttributeList(siEx.lpAttributeList, 1, 0, &attrSize)) {
                HANDLE inheritList[1] = { hWritePipe };
                if (UpdateProcThreadAttribute(
                        siEx.lpAttributeList, 0, PROC_THREAD_ATTRIBUTE_HANDLE_LIST,
                        inheritList, sizeof(inheritList), nullptr, nullptr)) {
                    hasAttrList = true;
                } else {
                    DeleteProcThreadAttributeList(siEx.lpAttributeList);
                    siEx.lpAttributeList = nullptr;
                }
            } else {
                siEx.lpAttributeList = nullptr;
            }
        }
    }

    PROCESS_INFORMATION pi{};
    DWORD flags = CREATE_NO_WINDOW | CREATE_SUSPENDED | CREATE_UNICODE_ENVIRONMENT;
    if (hasAttrList) {
        flags |= EXTENDED_STARTUPINFO_PRESENT;
    } else {
        siEx.StartupInfo.cb = sizeof(STARTUPINFOW);
    }
    const wchar_t* cwdPtr = p.workingDir.empty() ? nullptr : p.workingDir.c_str();

    BOOL ok = CreateProcessW(
        nullptr, cmdBuf.data(), nullptr, nullptr, hasPipe ? TRUE : FALSE,
        flags, envPtr, cwdPtr, &siEx.StartupInfo, &pi);

    if (hasAttrList && siEx.lpAttributeList) {
        DeleteProcThreadAttributeList(siEx.lpAttributeList);
    }
    if (hWritePipe) CloseHandle(hWritePipe);

    if (!ok) {
        DWORD err = GetLastError();
        if (hReadPipe) CloseHandle(hReadPipe);
        CloseHandle(hJob);
        DeleteFileW(scriptPath.c_str());
        p.statusText = std::wstring(Loc(L"Launch error (Code ", L"Lỗi khởi chạy (Mã ")) + std::to_wstring(err) + L")";
        AppendProfileLogText(p.id,
            std::wstring(Loc(L"[Startup Manager] CreateProcessW failed (Win32 error: ",
                             L"[Startup Manager] CreateProcessW thất bại (Mã lỗi Win32: ")) +
            std::to_wstring(err) + L")\n");
        return false;
    }

    if (!AssignProcessToJobObject(hJob, pi.hProcess)) {
        DWORD err = GetLastError();
        TerminateProcess(pi.hProcess, 1);
        CloseHandle(pi.hThread);
        CloseHandle(pi.hProcess);
        if (hReadPipe) CloseHandle(hReadPipe);
        CloseHandle(hJob);
        DeleteFileW(scriptPath.c_str());
        p.statusText = std::wstring(Loc(L"Job assignment error (Code ", L"Lỗi gắn Job Object (Mã ")) + std::to_wstring(err) + L")";
        AppendProfileLogText(p.id,
            std::wstring(Loc(L"[Startup Manager] AssignProcessToJobObject failed (Win32 error: ",
                             L"[Startup Manager] AssignProcessToJobObject thất bại (Mã lỗi Win32: ")) +
            std::to_wstring(err) + L")\n");
        return false;
    }
    ApplyEcoModeToProcess(pi.hProcess, p.ecoMode);
    ResumeThread(pi.hThread);
    CloseHandle(pi.hThread);

    if (hasPipe && hReadPipe) {
        auto* entry       = new PipeReaderEntry();
        entry->hReadPipe  = hReadPipe;
        entry->hProcess   = pi.hProcess;
        entry->profileId  = p.id;
        entry->scriptPath = scriptPath;
        entry->hThread    = CreateThread(nullptr, 0, PipeReaderThreadProc, entry, 0, nullptr);
        if (entry->hThread) {
            std::lock_guard<std::mutex> rlock(g_readersMutex);
            g_pipeReaders.push_back(entry);
        } else {
            CloseHandle(hReadPipe);
            CloseHandle(pi.hProcess);
            delete entry;
        }
    } else {
        CloseHandle(pi.hProcess);
    }

    p.hJob             = hJob;
    p.rootPid          = pi.dwProcessId;
    p.running          = true;
    p.browserOpened    = false;
    p.ramMb            = 0.0;
    p.processCount     = 1;
    p.activeScriptPath = scriptPath;
    p.statusText       = Loc(L"Starting...", L"Đang khởi động...");
    return true;
}

void StopProfileLocked(ProcessProfile& p) {
    if (p.hJob) {
        TerminateJobObject(p.hJob, 0);
        CloseHandle(p.hJob);
        p.hJob = nullptr;
    }
    if (!p.activeScriptPath.empty()) {
        DeleteFileW(p.activeScriptPath.c_str());
        p.activeScriptPath.clear();
    }
    p.rootPid       = 0;
    p.running       = false;
    p.browserOpened = false;
    p.ramMb         = 0.0;
    p.processCount  = 0;
    p.statusText    = Loc(L"Stopped", L"Đã dừng");
}

void DetachAllJobsKeepRunningLocked() {
    for (auto& p : g_profiles) {
        if (p.hJob) {
            // Clear KILL_ON_JOB_CLOSE so children survive after the tool process exits
            JOBOBJECT_EXTENDED_LIMIT_INFORMATION jeli{};
            DWORD retLen = 0;
            if (QueryInformationJobObject(p.hJob, JobObjectExtendedLimitInformation, &jeli, sizeof(jeli), &retLen)) {
                jeli.BasicLimitInformation.LimitFlags &= ~JOB_OBJECT_LIMIT_KILL_ON_JOB_CLOSE;
                SetInformationJobObject(p.hJob, JobObjectExtendedLimitInformation, &jeli, sizeof(jeli));
            }
            CloseHandle(p.hJob);
            p.hJob = nullptr;
        }
    }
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
            if (!p.activeScriptPath.empty()) {
                DeleteFileW(p.activeScriptPath.c_str());
                p.activeScriptPath.clear();
            }
            p.statusText   = Loc(L"Exited", L"Đã thoát");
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
            swprintf(buf, 128, Loc(L"Running • %.1f MB • :%d", L"Đang chạy • %.1f MB • :%d"), p.ramMb, p.localhostPort);
        } else {
            swprintf(buf, 128, Loc(L"Running • %.1f MB", L"Đang chạy • %.1f MB"), p.ramMb);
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

    std::vector<int> portsToOpen;
    for (const auto& item : items) {
        if (CheckLocalhostPortOpen(item.port)) {
            std::lock_guard<std::mutex> lock(g_stateMutex);
            for (auto& p : g_profiles) {
                if (p.id == item.id && p.running && !p.browserOpened) {
                    p.browserOpened = true;
                    portsToOpen.push_back(item.port);
                    break;
                }
            }
        }
    }

    for (int port : portsToOpen) {
        OpenLocalhostUrl(port);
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
    bool                      saved         = false;
    bool                      chkAuto       = true;
    bool                      chkEco        = false;
    bool                      chkBrowser    = true;
    int                       focusedEditId = 0;
    HFONT                     hFontBody     = nullptr;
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

bool BrowseForFolderModern(HWND owner, const std::wstring& initialDir, std::wstring& outPath) {
    IFileOpenDialog* pDlg = nullptr;
    HRESULT hr = CoCreateInstance(
        CLSID_FileOpenDialog, nullptr, CLSCTX_INPROC_SERVER,
        IID_PPV_ARGS(&pDlg));
    if (FAILED(hr) || !pDlg) return false;

    DWORD opts = 0;
    if (SUCCEEDED(pDlg->GetOptions(&opts))) {
        pDlg->SetOptions(opts | FOS_PICKFOLDERS | FOS_FORCEFILESYSTEM | FOS_PATHMUSTEXIST);
    }
    pDlg->SetTitle(Loc(L"Select Working Directory", L"Chọn thư mục làm việc"));

    std::wstring trimmedInit = TrimWhitespace(initialDir);
    if (!trimmedInit.empty() && GetFileAttributesW(trimmedInit.c_str()) != INVALID_FILE_ATTRIBUTES) {
        IShellItem* pInitItem = nullptr;
        if (SUCCEEDED(SHCreateItemFromParsingName(trimmedInit.c_str(), nullptr, IID_PPV_ARGS(&pInitItem))) && pInitItem) {
            pDlg->SetFolder(pInitItem);
            pInitItem->Release();
        }
    }

    bool picked = false;
    if (SUCCEEDED(pDlg->Show(owner))) {
        IShellItem* pResult = nullptr;
        if (SUCCEEDED(pDlg->GetResult(&pResult)) && pResult) {
            PWSTR pszPath = nullptr;
            if (SUCCEEDED(pResult->GetDisplayName(SIGDN_FILESYSPATH, &pszPath)) && pszPath) {
                outPath = pszPath;
                CoTaskMemFree(pszPath);
                picked = true;
            }
            pResult->Release();
        }
    }
    pDlg->Release();
    return picked;
}

bool BrowseForCommandFileModern(HWND owner, const std::wstring& workDir,
                                std::wstring& outCmd, std::wstring& outParentDir) {
    IFileOpenDialog* pDlg = nullptr;
    HRESULT hr = CoCreateInstance(
        CLSID_FileOpenDialog, nullptr, CLSCTX_INPROC_SERVER,
        IID_PPV_ARGS(&pDlg));
    if (FAILED(hr) || !pDlg) return false;

    DWORD opts = 0;
    if (SUCCEEDED(pDlg->GetOptions(&opts))) {
        pDlg->SetOptions(opts | FOS_FORCEFILESYSTEM | FOS_FILEMUSTEXIST);
    }
    pDlg->SetTitle(Loc(L"Select Executable or Script", L"Chọn tệp chương trình hoặc kịch bản"));

    COMDLG_FILTERSPEC filters[] = {
        { Loc(L"Programs & Scripts (*.exe;*.bat;*.cmd;*.ps1;*.py;*.js)",
              L"Chương trình & Kịch bản (*.exe;*.bat;*.cmd;*.ps1;*.py;*.js)"),
          L"*.exe;*.bat;*.cmd;*.ps1;*.py;*.js;*.mjs;*.vbs;*.com" },
        { Loc(L"All Files (*.*)", L"Tất cả tệp (*.*)"), L"*.*" },
    };
    pDlg->SetFileTypes(ARRAYSIZE(filters), filters);
    pDlg->SetFileTypeIndex(1);

    std::wstring trimmedDir = TrimWhitespace(workDir);
    if (!trimmedDir.empty() && GetFileAttributesW(trimmedDir.c_str()) != INVALID_FILE_ATTRIBUTES) {
        IShellItem* pInitItem = nullptr;
        if (SUCCEEDED(SHCreateItemFromParsingName(trimmedDir.c_str(), nullptr, IID_PPV_ARGS(&pInitItem))) && pInitItem) {
            pDlg->SetFolder(pInitItem);
            pInitItem->Release();
        }
    }

    bool picked = false;
    if (SUCCEEDED(pDlg->Show(owner))) {
        IShellItem* pResult = nullptr;
        if (SUCCEEDED(pDlg->GetResult(&pResult)) && pResult) {
            PWSTR pszPath = nullptr;
            if (SUCCEEDED(pResult->GetDisplayName(SIGDN_FILESYSPATH, &pszPath)) && pszPath) {
                std::wstring fullPath = pszPath;
                CoTaskMemFree(pszPath);

                size_t slashPos = fullPath.find_last_of(L"\\/");
                if (slashPos != std::wstring::npos) {
                    outParentDir = fullPath.substr(0, slashPos);
                }

                // Use a clean relative path if the file is inside the configured Working Directory
                std::wstring displayPath = fullPath;
                if (!trimmedDir.empty()) {
                    std::wstring base = trimmedDir;
                    while (!base.empty() && (base.back() == L'\\' || base.back() == L'/')) base.pop_back();
                    if (fullPath.size() > base.size() + 1 &&
                        _wcsnicmp(fullPath.c_str(), base.c_str(), base.size()) == 0 &&
                        (fullPath[base.size()] == L'\\' || fullPath[base.size()] == L'/')) {
                        displayPath = fullPath.substr(base.size() + 1);
                    }
                }

                bool hasSpace = (displayPath.find(L' ') != std::wstring::npos);
                std::wstring quoted = hasSpace ? (L"\"" + displayPath + L"\"") : displayPath;

                if (EndsWithNoCase(fullPath, L".py")) {
                    outCmd = L"python " + quoted;
                } else if (EndsWithNoCase(fullPath, L".js") || EndsWithNoCase(fullPath, L".mjs")) {
                    outCmd = L"node " + quoted;
                } else {
                    outCmd = quoted;
                }
                picked = true;
            }
            pResult->Release();
        }
    }
    pDlg->Release();
    return picked;
}

void RebuildEditDialogControls(HWND hwnd, EditDialogData* data, int focusCtrlId = 0) {
    if (!hwnd || !data) return;

    struct ChildCollector {
        static BOOL CALLBACK EnumProc(HWND hChild, LPARAM lp) {
            auto* vec = reinterpret_cast<std::vector<HWND>*>(lp);
            vec->push_back(hChild);
            return TRUE;
        }
    };
    std::vector<HWND> children;
    EnumChildWindows(hwnd, ChildCollector::EnumProc, reinterpret_cast<LPARAM>(&children));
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

    makeLabel(Loc(L"Profile name:", L"Tên kịch bản:"), kLeft, 16, kFullW, 20);
    makeWinUI3Edit(IDC_EDIT_NAME, data->draftName, kLeft, 38, kFullW);

    makeLabel(Loc(L"Working Directory:", L"Thư mục làm việc (Working Directory):"), kLeft, 82, kFullW, 20);
    makeWinUI3Edit(IDC_EDIT_WORKDIR, data->draftWorkDir, kLeft, 104, kFullW - 96);
    CreateWindowW(L"BUTTON", Loc(L"Browse...", L"Chọn..."),
                  WS_CHILD | WS_VISIBLE | WS_TABSTOP | BS_OWNERDRAW,
                  ScaleDpi(kLeft + kFullW - 88, dpi), ScaleDpi(104, dpi), ScaleDpi(88, dpi), ScaleDpi(kBoxH, dpi),
                  hwnd, reinterpret_cast<HMENU>(static_cast<INT_PTR>(IDC_BTN_BROWSE_WORKDIR)), nullptr, nullptr);

    makeLabel(Loc(L"Commands (run sequentially, next starts after previous exits):",
                  L"Lệnh thực thi (chạy tuần tự, xong lệnh trên mới chạy lệnh tiếp):"),
              kLeft, 148, kFullW - 114, 20);
    if (static_cast<int>(data->draftCommands.size()) < kMaxProfileCommands) {
        CreateWindowW(L"BUTTON", Loc(L"+ Add command", L"+ Thêm lệnh"),
                      WS_CHILD | WS_VISIBLE | WS_TABSTOP | BS_OWNERDRAW,
                      ScaleDpi(kLeft + kFullW - 106, dpi), ScaleDpi(143, dpi), ScaleDpi(106, dpi), ScaleDpi(26, dpi),
                      hwnd, reinterpret_cast<HMENU>(static_cast<INT_PTR>(IDC_BTN_ADD_CMD)), nullptr, nullptr);
    }

    int count = static_cast<int>(data->draftCommands.size());
    bool showDel = (count > 1);
    for (int i = 0; i < count; ++i) {
        int rowY = 176 + i * 42;
        wchar_t numBuf[16];
        swprintf(numBuf, 16, L"%d.", i + 1);
        makeLabel(numBuf, kLeft, rowY + 8, 22, 20);

        int editX   = kLeft + 24;
        int browseW = showDel ? 72 : 88;
        int delGap  = showDel ? 40 : 0;
        int browseX = kLeft + kFullW - delGap - browseW;
        int editW   = browseX - editX - 8;
        makeWinUI3Edit(IDC_EDIT_CMD_BASE + i, data->draftCommands[static_cast<size_t>(i)], editX, rowY, editW);

        CreateWindowW(L"BUTTON", Loc(L"Browse...", L"Chọn..."),
                      WS_CHILD | WS_VISIBLE | WS_TABSTOP | BS_OWNERDRAW,
                      ScaleDpi(browseX, dpi), ScaleDpi(rowY, dpi), ScaleDpi(browseW, dpi), ScaleDpi(kBoxH, dpi),
                      hwnd, reinterpret_cast<HMENU>(static_cast<INT_PTR>(IDC_BTN_BROWSE_CMD_BASE + i)), nullptr, nullptr);

        if (showDel) {
            CreateWindowW(L"BUTTON", L"×", WS_CHILD | WS_VISIBLE | WS_TABSTOP | BS_OWNERDRAW,
                          ScaleDpi(kLeft + kFullW - 34, dpi), ScaleDpi(rowY, dpi), ScaleDpi(34, dpi), ScaleDpi(kBoxH, dpi),
                          hwnd, reinterpret_cast<HMENU>(static_cast<INT_PTR>(IDC_BTN_DEL_CMD_BASE + i)), nullptr, nullptr);
        }
    }

    int baseY = 176 + count * 42 + 8;
    makeLabel(Loc(L"Localhost Port (0 = none):", L"Cổng Localhost (0 = bỏ qua):"), kLeft, baseY, 240, 20);
    makeWinUI3Edit(IDC_EDIT_PORT, data->draftPort, kLeft, baseY + 22, 240, ES_NUMBER);

    makeLabel(Loc(L"RAM Limit (MB, 0 = unlimited):", L"Giới hạn RAM (MB, 0 = không giới hạn):"), kLeft + 260, baseY, 272, 20);
    makeWinUI3Edit(IDC_EDIT_RAMLIMIT, data->draftRamLimit, kLeft + 260, baseY + 22, 272, ES_NUMBER);

    makeOwnerCheck(IDC_CHK_AUTOSTART,
                   Loc(L"Auto-start at login (when Auto-start is enabled in Overview)",
                       L"Tự chạy khi mở máy (nếu bật Tự chạy trong mục Tổng quan)"),
                   kLeft, baseY + 70, kFullW, 26);
    makeOwnerCheck(IDC_CHK_ECOQOS,
                   Loc(L"Resource-saving mode (EcoQoS / Below-normal priority)",
                       L"Chế độ tiết kiệm tài nguyên (ưu tiên thấp)"),
                   kLeft, baseY + 102, kFullW, 26);
    makeOwnerCheck(IDC_CHK_OPENBROWSER,
                   Loc(L"Auto-open http://localhost:<port> when ready",
                       L"Tự mở http://localhost:<port> khi sẵn sàng"),
                   kLeft, baseY + 134, kFullW, 26);

    CreateWindowW(L"BUTTON", Loc(L"Save", L"Lưu cấu hình"),
                  WS_CHILD | WS_VISIBLE | WS_TABSTOP | BS_OWNERDRAW,
                  ScaleDpi(kLeft + kFullW - 234, dpi), ScaleDpi(baseY + 178, dpi), ScaleDpi(124, dpi), ScaleDpi(34, dpi),
                  hwnd, reinterpret_cast<HMENU>(static_cast<INT_PTR>(IDC_BTN_SAVE)), nullptr, nullptr);

    CreateWindowW(L"BUTTON", Loc(L"Cancel", L"Hủy"),
                  WS_CHILD | WS_VISIBLE | WS_TABSTOP | BS_OWNERDRAW,
                  ScaleDpi(kLeft + kFullW - 100, dpi), ScaleDpi(baseY + 178, dpi), ScaleDpi(100, dpi), ScaleDpi(34, dpi),
                  hwnd, reinterpret_cast<HMENU>(static_cast<INT_PTR>(IDC_BTN_CANCEL)), nullptr, nullptr);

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
            data->hFontBody = CreateFontW(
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
                DrawThemedOwnerButton(dis, data->pal, true, data->hFontBody, dpi);
                return TRUE;
            }
            if (dis->CtlID == IDC_BTN_CANCEL ||
                dis->CtlID == IDC_BTN_ADD_CMD ||
                dis->CtlID == IDC_BTN_BROWSE_WORKDIR ||
                (dis->CtlID >= IDC_BTN_BROWSE_CMD_BASE && dis->CtlID < IDC_BTN_BROWSE_CMD_BASE + kMaxProfileCommands) ||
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
            if (id == IDC_BTN_BROWSE_WORKDIR) {
                SyncEditDialogDrafts(hwnd, data);
                std::wstring picked;
                if (BrowseForFolderModern(hwnd, data->draftWorkDir, picked)) {
                    data->draftWorkDir = picked;
                    if (HWND hEd = GetDlgItem(hwnd, IDC_EDIT_WORKDIR)) {
                        SetWindowTextW(hEd, picked.c_str());
                    }
                }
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
            if (id >= IDC_BTN_BROWSE_CMD_BASE && id < IDC_BTN_BROWSE_CMD_BASE + kMaxProfileCommands) {
                int idx = id - IDC_BTN_BROWSE_CMD_BASE;
                if (idx >= 0 && idx < static_cast<int>(data->draftCommands.size())) {
                    SyncEditDialogDrafts(hwnd, data);
                    std::wstring pickedCmd;
                    std::wstring pickedParentDir;
                    if (BrowseForCommandFileModern(hwnd, data->draftWorkDir, pickedCmd, pickedParentDir)) {
                        data->draftCommands[static_cast<size_t>(idx)] = pickedCmd;
                        if (HWND hEd = GetDlgItem(hwnd, IDC_EDIT_CMD_BASE + idx)) {
                            SetWindowTextW(hEd, pickedCmd.c_str());
                        }
                        if (TrimWhitespace(data->draftWorkDir).empty() && !pickedParentDir.empty()) {
                            data->draftWorkDir = pickedParentDir;
                            if (HWND hWd = GetDlgItem(hwnd, IDC_EDIT_WORKDIR)) {
                                SetWindowTextW(hWd, pickedParentDir.c_str());
                            }
                        }
                    }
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
                if (data->profile.name.empty()) {
                    data->profile.name = Loc(L"Untitled Process", L"Tiến trình chưa đặt tên");
                }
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
                if (data->hBgBrush) DeleteObject(data->hBgBrush);
                if (data->hEditBg) DeleteObject(data->hEditBg);
                if (data->hEditFocusBg) DeleteObject(data->hEditFocusBg);
            }
            return 0;
    }
    return DefWindowProcW(hwnd, msg, wParam, lParam);
}

bool ShowEditProfileDialog(HWND parent, ProcessProfile& profile, bool isNew, const ThemePalette& pal) {
    const wchar_t* clsName = L"WhStartupEditDialogCls_v6";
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
    data.chkAuto       = profile.autoStart;
    data.chkEco        = profile.ecoMode;
    data.chkBrowser    = profile.openBrowser;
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
    const wchar_t* dlgTitle = isNew
        ? Loc(L"Add Startup Profile", L"Thêm kịch bản khởi động mới")
        : Loc(L"Edit Startup Profile", L"Chỉnh sửa kịch bản khởi động");
    HWND hDlg = CreateWindowExW(
        WS_EX_DLGMODALFRAME,
        clsName,
        dlgTitle,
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
        ? Loc(L"(No log output yet. Click \"Start\" on the profile to stream stdout/stderr here.)",
              L"(Chưa có log nào. Hãy nhấn \"Chạy\" trên tiến trình để xem đầu ra stdout/stderr tại đây.)")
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

            CreateWindowW(L"BUTTON", Loc(L"Copy log", L"Sao chép log"),
                          WS_CHILD | WS_VISIBLE | WS_TABSTOP | BS_OWNERDRAW,
                          0, 0, 100, 32, hwnd, reinterpret_cast<HMENU>(static_cast<INT_PTR>(IDC_LOG_BTN_COPY)), nullptr, nullptr);
            CreateWindowW(L"BUTTON", Loc(L"Clear log", L"Xóa log"),
                          WS_CHILD | WS_VISIBLE | WS_TABSTOP | BS_OWNERDRAW,
                          0, 0, 90, 32, hwnd, reinterpret_cast<HMENU>(static_cast<INT_PTR>(IDC_LOG_BTN_CLEAR)), nullptr, nullptr);
            CreateWindowW(L"BUTTON", Loc(L"Close", L"Đóng"),
                          WS_CHILD | WS_VISIBLE | WS_TABSTOP | BS_OWNERDRAW,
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

    const wchar_t* clsName = L"WhStartupLogViewerCls_v6";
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

    std::wstring title = std::wstring(Loc(L"Process Log — ", L"Log tiến trình — ")) + profileName;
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
// Direct2D + DirectWrite Native WinUI 3 Mica Renderer
// ============================================================================
struct D2DResources {
    ID2D1Factory*         d2dFactory    = nullptr;
    IDWriteFactory*       dwriteFactory = nullptr;
    ID2D1DCRenderTarget*  rt            = nullptr;
    ID2D1SolidColorBrush* brush         = nullptr;

    IDWriteTextFormat*    fmtTitle      = nullptr;
    IDWriteTextFormat*    fmtSection    = nullptr;
    IDWriteTextFormat*    fmtBody       = nullptr;
    IDWriteTextFormat*    fmtBodyCenter = nullptr;
    IDWriteTextFormat*    fmtBodyRight  = nullptr;
    IDWriteTextFormat*    fmtBtnStrong  = nullptr;
    IDWriteTextFormat*    fmtCaption    = nullptr;
    IDWriteTextFormat*    fmtIconCard   = nullptr;
    IDWriteTextFormat*    fmtIconNav    = nullptr;
    IDWriteTextFormat*    fmtIconCenter = nullptr;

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
            rt->SetTextAntialiasMode(D2D1_TEXT_ANTIALIAS_MODE_GRAYSCALE);
        }
        if (!brush) {
            if (FAILED(rt->CreateSolidColorBrush(D2D1_COLOR_F{1.0f, 1.0f, 1.0f, 1.0f}, &brush))) {
                return false;
            }
        }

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
        const wchar_t* dwriteLoc   = IsVietnameseUi() ? L"vi-VN" : L"en-US";

        auto makeFmt = [&](const wchar_t* family, float dipSize, DWRITE_FONT_WEIGHT weight,
                           DWRITE_TEXT_ALIGNMENT align, bool ellipsis) -> IDWriteTextFormat* {
            IDWriteTextFormat* fmt = nullptr;
            if (FAILED(dwriteFactory->CreateTextFormat(
                    family, nullptr, weight, DWRITE_FONT_STYLE_NORMAL, DWRITE_FONT_STRETCH_NORMAL,
                    dipSize, dwriteLoc, &fmt))) {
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
    ToggleAutoStartAtLogin,
    ToggleAutoTrim,
    ToggleAutoBrowser,
    ToggleStopOnUnload,
    SetThemeMode,
    CycleThemeQuick,
    SetHotkeyPreset,
    CycleBootDelay,
    CycleTrimInterval,
    StartAll,
    StopAll,
    TrimAllRam,
    AddProfile,
    OpenStorageFolder,
    ProfileToggleAutoStart,
    ProfileStartStop,
    ProfileOpenWeb,
    ProfileViewLog,
    ProfileEdit,
    ProfileDelete,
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
    D2DDrawText(isOn ? Loc(L"On", L"Bật") : Loc(L"Off", L"Tắt"), g_d2d.fmtBodyRight, lblRc, pal.textPrimary);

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

    BITMAPINFO bmi{};
    bmi.bmiHeader.biSize        = sizeof(BITMAPINFOHEADER);
    bmi.bmiHeader.biWidth       = width;
    bmi.bmiHeader.biHeight      = -height;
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

        // Left Sidebar
        {
            D2D1_RECT_F avatarRc = MakeRect(16.0f, 18.0f, 44.0f, 44.0f);
            D2DFillRoundRect(avatarRc, 22.0f, pal.avatarBg, &pal.accent);
            D2DDrawText(L"\xE7F4", g_d2d.fmtIconCenter, avatarRc, pal.accent);

            D2DDrawText(L"Startup Manager", g_d2d.fmtSection, MakeRect(72.0f, 20.0f, sidebarW - 84.0f, 20.0f), pal.textPrimary);
            D2DDrawText(L"caotu2005 • Windhawk Tool",
                        g_d2d.fmtCaption, MakeRect(72.0f, 40.0f, sidebarW - 84.0f, 18.0f), pal.textSecondary);

            struct NavDef {
                NavTab         tab;
                const wchar_t* glyph;
                const wchar_t* label;
            };
            NavDef navItems[] = {
                { NavTab::Overview,     L"\xE80F", Loc(L"Overview", L"Tổng quan") },
                { NavTab::Processes,    L"\xE756", Loc(L"Startup Processes", L"Tiến trình khởi động") },
                { NavTab::RamOptimizer, L"\xE9D9", Loc(L"RAM Optimizer", L"Tối ưu hóa RAM") },
                { NavTab::Settings,     L"\xE713", Loc(L"Settings", L"Cài đặt") }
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

            const wchar_t* themeIcon = pal.isDark ? L"\xE708" : L"\xE706";
            std::wstring themeLabel  = std::wstring(Loc(L"Theme: ", L"Giao diện: ")) + ThemeModeDisplayName(cfg.themeMode, pal.isDark);
            D2DDrawText(themeIcon, g_d2d.fmtIconNav, MakeRect(themeBtnRc.left + 12.0f, themeBtnRc.top, 20.0f, 34.0f), pal.accent);
            D2DDrawText(themeLabel.c_str(), g_d2d.fmtCaption,
                        MakeRect(themeBtnRc.left + 38.0f, themeBtnRc.top, (themeBtnRc.right - themeBtnRc.left) - 46.0f, 34.0f),
                        pal.textPrimary);
            g_ui.hitRegions.push_back({themeBtnRc, HitActionType::CycleThemeQuick, -1});

            // Status Footer Card
            D2D1_RECT_F footRc = MakeRect(12.0f, dipH - 74.0f, sidebarW - 24.0f, 58.0f);
            D2DFillRoundRect(footRc, 5.0f, pal.cardBg, &pal.cardBorder);

            wchar_t statLine1[64], statLine2[64];
            swprintf(statLine1, 64, Loc(L"Running: %d / %d", L"Đang chạy: %d / %d"), runningCount, static_cast<int>(profiles.size()));
            swprintf(statLine2, 64, Loc(L"Total RAM: %.1f MB", L"Tổng RAM: %.1f MB"), totalRamMb);
            D2DDrawText(statLine1, g_d2d.fmtCaption, MakeRect(footRc.left + 12.0f, footRc.top + 9.0f, (footRc.right - footRc.left) - 24.0f, 18.0f), pal.textPrimary);
            D2DDrawText(statLine2, g_d2d.fmtCaption, MakeRect(footRc.left + 12.0f, footRc.top + 29.0f, (footRc.right - footRc.left) - 24.0f, 18.0f),
                        runningCount > 0 ? pal.greenStatus : pal.textSecondary);
        }

        // Right Content Area
        float contentX = sidebarW + 28.0f;
        float contentW = min(980.0f, max(320.0f, dipW - contentX - 36.0f));
        float y        = 20.0f - g_ui.scrollY;

        const wchar_t* pageTitle = Loc(L"Overview", L"Tổng quan");
        if (g_ui.activeTab == NavTab::Processes)    pageTitle = Loc(L"Startup Processes", L"Tiến trình khởi động");
        if (g_ui.activeTab == NavTab::RamOptimizer) pageTitle = Loc(L"RAM Optimizer", L"Tối ưu hóa RAM");
        if (g_ui.activeTab == NavTab::Settings)     pageTitle = Loc(L"Settings", L"Cài đặt");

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

            float btnW = 132.0f;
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
            drawSectionTitle(Loc(L"Startup & Process Control", L"Điều khiển tiến trình"));
            drawToggleCard(
                L"\xE7E8",
                Loc(L"Auto-start enabled profiles at login", L"Tự chạy khi mở máy"),
                Loc(L"Automatically launch all enabled profiles when signing in to Windows",
                    L"Tự động khởi chạy các tiến trình đã bật mỗi khi đăng nhập Windows"),
                cfg.autoStartAtLogin,
                HitActionType::ToggleAutoStartAtLogin);

            drawActionCard(
                L"\xE768",
                Loc(L"Start all enabled profiles", L"Chạy tất cả tiến trình đã bật"),
                Loc(L"Launch all profiles marked for auto-start immediately",
                    L"Khởi chạy ngay các tiến trình đã bật tự khởi động mà không cần khởi động lại máy"),
                Loc(L"Start all", L"Chạy ngay"),
                true,
                HitActionType::StartAll);

            drawActionCard(
                L"\xE71A",
                Loc(L"Stop all running processes", L"Dừng tất cả tiến trình đang chạy"),
                Loc(L"Terminate every managed process tree via Job Objects and free RAM",
                    L"Đóng sạch toàn bộ tiến trình con và giải phóng bộ nhớ đang chiếm dụng"),
                Loc(L"Stop all", L"Dừng tất cả"),
                false,
                HitActionType::StopAll);

            y += 18.0f;
            drawSectionTitle(Loc(L"Memory Optimization", L"Tối ưu bộ nhớ RAM"));
            drawToggleCard(
                L"\xE9D9",
                Loc(L"Auto-trim idle RAM", L"Tự động giải phóng RAM nhàn rỗi"),
                Loc(L"Periodically reclaim unused physical memory from running processes",
                    L"Định kỳ dọn bộ nhớ RAM nhàn rỗi của các tiến trình đang chạy"),
                cfg.autoTrimRam,
                HitActionType::ToggleAutoTrim);

            drawActionCard(
                L"\xE74D",
                Loc(L"Free idle RAM now", L"Giải phóng RAM ngay"),
                Loc(L"Reclaim unused physical memory pages from all managed processes",
                    L"Dọn bộ nhớ RAM nhàn rỗi ngay cho tất cả tiến trình đang chạy"),
                Loc(L"Free RAM", L"Giải phóng ngay"),
                false,
                HitActionType::TrimAllRam);
        } else if (g_ui.activeTab == NavTab::Processes) {
            drawSectionTitle(Loc(L"Process Profiles", L"Danh sách kịch bản tiến trình"));
            drawActionCard(
                L"\xE710",
                Loc(L"Add new process profile", L"Thêm kịch bản tiến trình mới"),
                Loc(L"Configure working directory, sequential CMD / PowerShell commands, and localhost port",
                    L"Thiết lập thư mục làm việc, chuỗi lệnh thực thi tuần tự (CMD / PowerShell) và cổng dịch vụ"),
                Loc(L"+ Add new", L"+ Thêm mới"),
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
                btns.push_back({
                    p.running ? Loc(L"Stop", L"Dừng") : Loc(L"Start", L"Chạy"),
                    72.0f, !p.running, HitActionType::ProfileStartStop
                });
                if (p.localhostPort > 0) {
                    btns.push_back({ Loc(L"Open Localhost", L"Mở Localhost"), 110.0f, false, HitActionType::ProfileOpenWeb });
                }
                btns.push_back({ Loc(L"View log", L"Xem log"), 78.0f, false, HitActionType::ProfileViewLog });
                btns.push_back({ Loc(L"Edit", L"Sửa"),         60.0f, false, HitActionType::ProfileEdit });
                btns.push_back({ Loc(L"Delete", L"Xóa"),       64.0f, false, HitActionType::ProfileDelete });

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
                    cmdPreview = Loc(L"(No command configured)", L"(Chưa nhập lệnh thực thi)");
                } else if (p.commands.size() == 1) {
                    cmdPreview = p.commands[0];
                } else {
                    cmdPreview = p.commands[0] + L"   →   (+" + std::to_wstring(p.commands.size() - 1) +
                                 Loc(L" more)", L" lệnh tiếp)");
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
            drawSectionTitle(Loc(L"Active RAM Management", L"Tối ưu bộ nhớ RAM"));
            drawToggleCard(
                L"\xE9D9",
                Loc(L"Auto-trim idle RAM periodically", L"Tự động giải phóng RAM định kỳ"),
                Loc(L"Reduce physical memory held by idle background processes",
                    L"Giảm lượng RAM vật lý mà các tiến trình nền chiếm giữ khi nhàn rỗi"),
                cfg.autoTrimRam,
                HitActionType::ToggleAutoTrim);

            wchar_t intBuf[64];
            swprintf(intBuf, 64, Loc(L"%d sec", L"%d giây"), cfg.trimIntervalSeconds);
            drawActionCard(
                L"\xE823",
                Loc(L"Automatic RAM cleanup interval", L"Chu kỳ dọn RAM tự động"),
                Loc(L"Click to cycle interval (30s / 60s / 120s / 300s)",
                    L"Nhấn để đổi chu kỳ (30 giây / 60 giây / 120 giây / 300 giây)"),
                intBuf,
                false,
                HitActionType::CycleTrimInterval);

            drawActionCard(
                L"\xE74D",
                Loc(L"Free idle RAM now", L"Giải phóng RAM ngay"),
                Loc(L"Reclaim unused physical memory from all running child processes",
                    L"Dọn bộ nhớ RAM nhàn rỗi ngay cho mọi tiến trình đang chạy"),
                Loc(L"Free RAM", L"Giải phóng ngay"),
                true,
                HitActionType::TrimAllRam);

            y += 18.0f;
            drawSectionTitle(Loc(L"Current RAM Usage", L"RAM đang sử dụng"));
            if (profiles.empty()) {
                D2DDrawText(Loc(L"No profiles configured yet.", L"Chưa có tiến trình nào được cấu hình."),
                            g_d2d.fmtCaption, MakeRect(contentX, y, contentW, 20.0f), pal.textSecondary);
                y += 26.0f;
            } else {
                for (const auto& p : profiles) {
                    float cardH = 60.0f;
                    D2D1_RECT_F cardRc = MakeRect(contentX, y, contentW, cardH);
                    D2DFillRoundRect(cardRc, 4.5f, pal.cardBg, &pal.cardBorder);

                    float tx = cardRc.left + 18.0f;
                    float tw = contentW - 36.0f;
                    D2DDrawText(p.name.c_str(), g_d2d.fmtBody, MakeRect(tx, cardRc.top + 10.0f, tw, 20.0f), pal.textPrimary);

                    wchar_t detail[200];
                    if (p.ramLimitMb > 0) {
                        swprintf(detail, 200,
                                 Loc(L"Status: %s  •  RAM Limit: %d MB  •  EcoQoS: %s",
                                     L"Trạng thái: %s  •  Giới hạn RAM: %d MB  •  Tiết kiệm tài nguyên: %s"),
                                 p.statusText.c_str(), p.ramLimitMb,
                                 p.ecoMode ? Loc(L"On", L"Bật") : Loc(L"Off", L"Tắt"));
                    } else {
                        swprintf(detail, 200,
                                 Loc(L"Status: %s  •  RAM Limit: Unlimited  •  EcoQoS: %s",
                                     L"Trạng thái: %s  •  Giới hạn RAM: Không giới hạn  •  Tiết kiệm tài nguyên: %s"),
                                 p.statusText.c_str(),
                                 p.ecoMode ? Loc(L"On", L"Bật") : Loc(L"Off", L"Tắt"));
                    }
                    D2DDrawText(detail, g_d2d.fmtCaption, MakeRect(tx, cardRc.top + 32.0f, tw, 18.0f), pal.textSecondary);
                    y += cardH + 4.0f;
                }
            }
        } else if (g_ui.activeTab == NavTab::Settings) {
            drawSectionTitle(Loc(L"Appearance & Hotkey", L"Giao diện & Phím tắt"));
            {
                float cardH = 68.0f;
                D2D1_RECT_F cardRc = MakeRect(contentX, y, contentW, cardH);
                D2DFillRoundRect(cardRc, 4.5f, pal.cardBg, &pal.cardBorder);

                D2DDrawText(L"\xE790", g_d2d.fmtIconCard, MakeRect(cardRc.left + 18.0f, cardRc.top, 24.0f, cardH), pal.textPrimary);

                float btnH      = 30.0f;
                float btnY      = cardRc.top + (cardH - btnH) * 0.5f;
                float wSys      = 88.0f;
                float wDark     = 60.0f;
                float wLit      = 64.0f;
                float gap       = 6.0f;
                float rightEdge = cardRc.right - 18.0f;

                D2D1_RECT_F rcLight = MakeRect(rightEdge - wLit, btnY, wLit, btnH);
                D2D1_RECT_F rcDark  = MakeRect(rcLight.left - gap - wDark, btnY, wDark, btnH);
                D2D1_RECT_F rcSys   = MakeRect(rcDark.left - gap - wSys, btnY, wSys, btnH);

                D2DDrawButton(pal, rcSys,   Loc(L"System", L"Hệ thống"), cfg.themeMode == ThemeMode::System, PointInD2DRect(rcSys, g_ui.mouseDip));
                D2DDrawButton(pal, rcDark,  Loc(L"Dark",   L"Tối"),      cfg.themeMode == ThemeMode::Dark,   PointInD2DRect(rcDark, g_ui.mouseDip));
                D2DDrawButton(pal, rcLight, Loc(L"Light",  L"Sáng"),     cfg.themeMode == ThemeMode::Light,  PointInD2DRect(rcLight, g_ui.mouseDip));

                float textX = cardRc.left + 56.0f;
                float textW = max(80.0f, (rcSys.left - 16.0f) - textX);
                D2DDrawText(Loc(L"Theme mode", L"Giao diện Sáng / Tối"), g_d2d.fmtBody, MakeRect(textX, cardRc.top + 14.0f, textW, 20.0f), pal.textPrimary);
                D2DDrawText(Loc(L"Switch between Light, Dark, or follow Windows 11",
                                L"Chuyển đổi giữa chế độ Sáng, Tối hoặc tự động theo Windows 11"),
                            g_d2d.fmtCaption, MakeRect(textX, cardRc.top + 36.0f, textW, 18.0f), pal.textSecondary);

                g_ui.hitRegions.push_back({rcSys,   HitActionType::SetThemeMode, static_cast<int>(ThemeMode::System)});
                g_ui.hitRegions.push_back({rcDark,  HitActionType::SetThemeMode, static_cast<int>(ThemeMode::Dark)});
                g_ui.hitRegions.push_back({rcLight, HitActionType::SetThemeMode, static_cast<int>(ThemeMode::Light)});
                y += cardH + 6.0f;
            }

            {
                bool stackButtons = (contentW < 620.0f);
                float cardH = stackButtons ? 104.0f : 68.0f;
                D2D1_RECT_F cardRc = MakeRect(contentX, y, contentW, cardH);
                D2DFillRoundRect(cardRc, 4.5f, pal.cardBg, &pal.cardBorder);

                HotkeySpec hkSpec = GetHotkeySpec(cfg.hotkeyPreset);
                int hkState = g_hotkeyStatus.load();
                bool hkWarn = (hkState == 2);

                D2DDrawText(L"\xE765", g_d2d.fmtIconCard,
                            MakeRect(cardRc.left + 18.0f, cardRc.top + (stackButtons ? 14.0f : 0.0f), 24.0f, stackButtons ? 24.0f : cardH),
                            hkWarn ? pal.warnStatus : pal.textPrimary);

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

                D2DDrawButton(pal, rcAltM,     L"Alt + M",        cfg.hotkeyPreset == HotkeyPreset::AltM,     PointInD2DRect(rcAltM, g_ui.mouseDip));
                D2DDrawButton(pal, rcAltTilde, L"Alt + `",        cfg.hotkeyPreset == HotkeyPreset::AltTilde, PointInD2DRect(rcAltTilde, g_ui.mouseDip));
                D2DDrawButton(pal, rcCtrlAltM, L"Ctrl + Alt + M", cfg.hotkeyPreset == HotkeyPreset::CtrlAltM, PointInD2DRect(rcCtrlAltM, g_ui.mouseDip));
                D2DDrawButton(pal, rcF9,       L"F9",             cfg.hotkeyPreset == HotkeyPreset::F9,       PointInD2DRect(rcF9, g_ui.mouseDip));

                wchar_t hkSub[180];
                if (hkState == 1) {
                    swprintf(hkSub, 180,
                             Loc(L"Active: %s • Press anywhere to toggle this window",
                                 L"Đang bật: %s • Nhấn ở bất kỳ đâu để mở/đóng nhanh cửa sổ"),
                             hkSpec.label);
                } else if (hkWarn) {
                    swprintf(hkSub, 180,
                             Loc(L"Hotkey %s is in use by another app — choose another shortcut",
                                 L"Phím tắt %s đang bị ứng dụng khác dùng — hãy chọn phím khác"),
                             hkSpec.label);
                } else {
                    swprintf(hkSub, 180,
                             Loc(L"Registering hotkey %s...", L"Đang đăng ký phím tắt %s..."),
                             hkSpec.label);
                }

                D2DDrawText(Loc(L"Quick-open global hotkey", L"Phím tắt mở nhanh"), g_d2d.fmtBody, MakeRect(textX, cardRc.top + 14.0f, textW, 20.0f), pal.textPrimary);
                D2DDrawText(hkSub, g_d2d.fmtCaption, MakeRect(textX, cardRc.top + 36.0f, textW, 18.0f), hkWarn ? pal.warnStatus : pal.textSecondary);

                g_ui.hitRegions.push_back({rcAltM,     HitActionType::SetHotkeyPreset, static_cast<int>(HotkeyPreset::AltM)});
                g_ui.hitRegions.push_back({rcAltTilde, HitActionType::SetHotkeyPreset, static_cast<int>(HotkeyPreset::AltTilde)});
                g_ui.hitRegions.push_back({rcCtrlAltM, HitActionType::SetHotkeyPreset, static_cast<int>(HotkeyPreset::CtrlAltM)});
                g_ui.hitRegions.push_back({rcF9,       HitActionType::SetHotkeyPreset, static_cast<int>(HotkeyPreset::F9)});
                y += cardH + 16.0f;
            }

            drawSectionTitle(Loc(L"Startup & Behavior", L"Khởi động & Hành vi"));

            wchar_t delayBuf[64];
            swprintf(delayBuf, 64, Loc(L"%d sec", L"%d giây"), cfg.bootDelaySeconds);
            drawActionCard(
                L"\xE916",
                Loc(L"Startup delay", L"Thời gian chờ sau khi mở máy"),
                Loc(L"Wait for Windows to settle before launching (0s / 5s / 10s / 20s)",
                    L"Đợi Windows khởi động ổn định rồi mới chạy (0 / 5 / 10 / 20 giây)"),
                delayBuf,
                false,
                HitActionType::CycleBootDelay);

            drawToggleCard(
                L"\xE774",
                Loc(L"Auto-open browser when Localhost is ready", L"Tự mở trình duyệt khi Localhost sẵn sàng"),
                Loc(L"Check configured localhost port and open browser once listening",
                    L"Kiểm tra cổng localhost và tự mở trang web khi chạy xong"),
                cfg.autoOpenBrowser,
                HitActionType::ToggleAutoBrowser);

            drawToggleCard(
                L"\xE7E8",
                Loc(L"Stop managed processes on mod unload", L"Dừng tiến trình khi tắt mod"),
                Loc(L"Cleanly terminate child process trees when disabling or unloading the mod",
                    L"Tự động đóng sạch mọi tiến trình con khi tắt hoặc gỡ mod trong Windhawk"),
                cfg.stopProcessesOnUnload,
                HitActionType::ToggleStopOnUnload);

            y += 14.0f;
            drawSectionTitle(Loc(L"Tools & Storage", L"Công cụ & Dữ liệu"));

            drawActionCard(
                L"\xE72C",
                Loc(L"Restart Manager UI & Tray", L"Khởi động lại trình quản lý"),
                Loc(L"Reload settings, refresh system tray icon, global hotkey, and UI window",
                    L"Tải lại cấu hình, làm mới biểu tượng khay hệ thống và phím tắt"),
                Loc(L"Restart", L"Khởi động lại"),
                false,
                HitActionType::RestartManager);

            drawActionCard(
                L"\xE8E5",
                Loc(L"Open mod storage folder", L"Mở thư mục dữ liệu"),
                Loc(L"View Windhawk mod storage directory for encrypted per-user profiles",
                    L"Xem thư mục lưu trữ hồ sơ đã mã hóa của mod trên máy"),
                Loc(L"Open folder", L"Mở thư mục"),
                false,
                HitActionType::OpenStorageFolder);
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
    HitRegion matched{};
    bool found = false;
    for (const auto& r : g_ui.hitRegions) {
        if (PointInD2DRect(r.rect, ptDip)) {
            matched = r; // Copy by value so timer repaints during modal dialogs cannot dangle
            found = true;
            break;
        }
    }
    if (!found) return;

    switch (matched.type) {
        case HitActionType::NavSelect:
            g_ui.activeTab = static_cast<NavTab>(matched.index);
            g_ui.scrollY   = 0.0f;
            break;

        case HitActionType::ToggleAutoStartAtLogin: {
            std::lock_guard<std::mutex> lock(g_stateMutex);
            g_config.autoStartAtLogin = !g_config.autoStartAtLogin;
            SaveGlobalConfigLocked();
            break;
        }

        case HitActionType::ToggleAutoTrim: {
            std::lock_guard<std::mutex> lock(g_stateMutex);
            g_config.autoTrimRam = !g_config.autoTrimRam;
            SaveGlobalConfigLocked();
            break;
        }

        case HitActionType::ToggleAutoBrowser: {
            std::lock_guard<std::mutex> lock(g_stateMutex);
            g_config.autoOpenBrowser = !g_config.autoOpenBrowser;
            SaveGlobalConfigLocked();
            break;
        }

        case HitActionType::ToggleStopOnUnload: {
            std::lock_guard<std::mutex> lock(g_stateMutex);
            g_config.stopProcessesOnUnload = !g_config.stopProcessesOnUnload;
            SaveGlobalConfigLocked();
            break;
        }

        case HitActionType::SetThemeMode: {
            bool isDark = true;
            {
                std::lock_guard<std::mutex> lock(g_stateMutex);
                g_config.themeMode = static_cast<ThemeMode>(matched.index);
                isDark = ResolveIsDarkMode(g_config.themeMode);
                SaveGlobalConfigLocked();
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
                SaveGlobalConfigLocked();
            }
            ApplyWindowMicaAndTheme(hwnd, isDark, true);
            break;
        }

        case HitActionType::SetHotkeyPreset: {
            {
                std::lock_guard<std::mutex> lock(g_stateMutex);
                g_config.hotkeyPreset = static_cast<HotkeyPreset>(matched.index);
                SaveGlobalConfigLocked();
            }
            HWND hMsg = g_msgHwnd.load();
            if (hMsg && IsWindow(hMsg)) {
                PostMessageW(hMsg, WM_APP_RELOAD_HOTKEY, 0, 0);
            }
            break;
        }

        case HitActionType::CycleBootDelay: {
            std::lock_guard<std::mutex> lock(g_stateMutex);
            if (g_config.bootDelaySeconds == 0) g_config.bootDelaySeconds = 5;
            else if (g_config.bootDelaySeconds == 5) g_config.bootDelaySeconds = 10;
            else if (g_config.bootDelaySeconds == 10) g_config.bootDelaySeconds = 20;
            else g_config.bootDelaySeconds = 0;
            SaveGlobalConfigLocked();
            break;
        }

        case HitActionType::CycleTrimInterval: {
            int trimMs = 60000;
            {
                std::lock_guard<std::mutex> lock(g_stateMutex);
                if (g_config.trimIntervalSeconds <= 30) g_config.trimIntervalSeconds = 60;
                else if (g_config.trimIntervalSeconds <= 60) g_config.trimIntervalSeconds = 120;
                else if (g_config.trimIntervalSeconds <= 120) g_config.trimIntervalSeconds = 300;
                else g_config.trimIntervalSeconds = 30;
                SaveGlobalConfigLocked();
                trimMs = g_config.trimIntervalSeconds * 1000;
            }
            HWND hMsg = g_msgHwnd.load();
            if (hMsg && IsWindow(hMsg)) {
                SetTimer(hMsg, kTimerTrimId, static_cast<UINT>(trimMs), nullptr);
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
            np.name          = Loc(L"New Profile", L"Kịch bản mới");
            np.workingDir    = L"";
            np.commands      = { L"" };
            np.localhostPort = 0;
            np.autoStart     = true;
            np.openBrowser   = false;
            np.statusText    = Loc(L"Stopped", L"Đã dừng");
            if (ShowEditProfileDialog(hwnd, np, true, GetThemePalette(ResolveIsDarkMode(tm)))) {
                std::lock_guard<std::mutex> lock(g_stateMutex);
                g_profiles.push_back(std::move(np));
                SaveProfilesLocked();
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

        case HitActionType::OpenStorageFolder: {
            std::wstring dir = GetModStorageDir();
            if (!dir.empty()) {
                ShellExecuteW(nullptr, L"open", dir.c_str(), nullptr, nullptr, SW_SHOWNORMAL);
            }
            break;
        }

        case HitActionType::ProfileToggleAutoStart: {
            std::lock_guard<std::mutex> lock(g_stateMutex);
            if (matched.index >= 0 && matched.index < static_cast<int>(g_profiles.size())) {
                g_profiles[matched.index].autoStart = !g_profiles[matched.index].autoStart;
                SaveProfilesLocked();
            }
            break;
        }

        case HitActionType::ProfileStartStop: {
            std::lock_guard<std::mutex> lock(g_stateMutex);
            if (matched.index >= 0 && matched.index < static_cast<int>(g_profiles.size())) {
                auto& p = g_profiles[matched.index];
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
                if (matched.index >= 0 && matched.index < static_cast<int>(g_profiles.size())) {
                    port = g_profiles[matched.index].localhostPort;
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
                if (matched.index >= 0 && matched.index < static_cast<int>(g_profiles.size())) {
                    profId   = g_profiles[matched.index].id;
                    profName = g_profiles[matched.index].name;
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
                if (matched.index >= 0 && matched.index < static_cast<int>(g_profiles.size())) {
                    copy  = g_profiles[matched.index];
                    valid = true;
                }
            }
            if (valid && ShowEditProfileDialog(hwnd, copy, false, GetThemePalette(ResolveIsDarkMode(tm)))) {
                std::lock_guard<std::mutex> lock(g_stateMutex);
                if (matched.index >= 0 && matched.index < static_cast<int>(g_profiles.size())) {
                    auto& dst = g_profiles[matched.index];
                    dst.name          = copy.name;
                    dst.workingDir    = copy.workingDir;
                    dst.commands      = copy.commands;
                    dst.localhostPort = copy.localhostPort;
                    dst.ramLimitMb    = copy.ramLimitMb;
                    dst.autoStart     = copy.autoStart;
                    dst.ecoMode       = copy.ecoMode;
                    dst.openBrowser   = copy.openBrowser;
                    SaveProfilesLocked();
                }
            }
            break;
        }

        case HitActionType::ProfileDelete: {
            std::lock_guard<std::mutex> lock(g_stateMutex);
            if (matched.index >= 0 && matched.index < static_cast<int>(g_profiles.size())) {
                StopProfileLocked(g_profiles[matched.index]);
                g_profiles.erase(g_profiles.begin() + matched.index);
                SaveProfilesLocked();
            }
            break;
        }

        default:
            break;
    }

    InvalidateRect(hwnd, nullptr, FALSE);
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
            // GDI+ lifetime is managed by WorkerThreadMain so the taskbar pill stays active.
            return 0;
        }
    }
    return DefWindowProcW(hwnd, msg, wParam, lParam);
}

void BringMainUiToFront(HWND hwnd) {
    if (!hwnd || !IsWindow(hwnd)) return;
    if (IsIconic(hwnd)) {
        ShowWindow(hwnd, SW_RESTORE);
    } else {
        ShowWindow(hwnd, SW_SHOW);
    }
    if (GetForegroundWindow() != hwnd) {
        INPUT input{};
        SendInput(1, &input, sizeof(INPUT));
        SetForegroundWindow(hwnd);
    }
}

void OpenOrFocusMainUi(bool allowToggleHide = false) {
    HWND existing = g_uiHwnd.load();
    if (existing && IsWindow(existing)) {
        if (allowToggleHide && IsWindowVisible(existing) && !IsIconic(existing) && GetForegroundWindow() == existing) {
            DestroyWindow(existing);
            return;
        }
        BringMainUiToFront(existing);
        return;
    }

    if (g_gdiplusToken == 0) {
        Gdiplus::GdiplusStartupInput input;
        Gdiplus::GdiplusStartup(&g_gdiplusToken, &input, nullptr);
    }

    const wchar_t* clsName = L"WhStartupWinUI3WindowCls_v6";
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
        BringMainUiToFront(hwnd);
    }
}

void UnregisterGlobalHotkeyOnWorker(HWND hwnd) {
    if (g_hotkeyRegistered && hwnd && g_hotkeyAtom) {
        UnregisterHotKey(hwnd, g_hotkeyAtom);
        g_hotkeyRegistered = false;
    }
    g_hotkeyStatus.store(0);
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

    if (!g_hotkeyAtom) {
        g_hotkeyAtom = GlobalAddAtomW(L"WhStartupProcessManager_ToggleUiHotkey_v2");
    }

    if (g_hotkeyAtom && RegisterHotKey(hwnd, g_hotkeyAtom, spec.mods | MOD_NOREPEAT, spec.vk)) {
        g_hotkeyRegistered = true;
        g_hotkeyStatus.store(1);
    } else {
        g_hotkeyRegistered = false;
        g_hotkeyStatus.store(2);
    }

    if (g_trayAdded) {
        if (g_hotkeyRegistered) {
            swprintf(g_nid.szTip, 128, L"Startup Process Manager (%s)", spec.label);
        } else {
            swprintf(g_nid.szTip, 128,
                     Loc(L"Startup Process Manager — %s in use",
                         L"Startup Process Manager — %s bị trùng"),
                     spec.label);
        }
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

    bool autoOn = false;
    {
        std::lock_guard<std::mutex> lock(g_stateMutex);
        autoOn = g_config.autoStartAtLogin;
    }

    AppendMenuW(hMenu, MF_STRING, IDM_TRAY_OPEN, Loc(L"Open Manager", L"Mở trình quản lý"));
    AppendMenuW(hMenu, MF_SEPARATOR, 0, nullptr);
    AppendMenuW(hMenu, MF_STRING | (autoOn ? MF_CHECKED : MF_UNCHECKED),
                IDM_TRAY_TOGGLE_AUTO, Loc(L"Auto-start at login", L"Tự chạy khi mở máy"));
    AppendMenuW(hMenu, MF_SEPARATOR, 0, nullptr);
    AppendMenuW(hMenu, MF_STRING, IDM_TRAY_START_ALL, Loc(L"Start all enabled profiles", L"Chạy tất cả tiến trình đã bật"));
    AppendMenuW(hMenu, MF_STRING, IDM_TRAY_RESTART_ALL, Loc(L"Restart all profiles", L"Khởi động lại tất cả tiến trình"));
    AppendMenuW(hMenu, MF_STRING, IDM_TRAY_STOP_ALL, Loc(L"Stop all processes", L"Dừng tất cả tiến trình"));
    AppendMenuW(hMenu, MF_STRING, IDM_TRAY_TRIM_RAM, Loc(L"Free idle RAM now", L"Giải phóng RAM ngay"));
    AppendMenuW(hMenu, MF_SEPARATOR, 0, nullptr);
    AppendMenuW(hMenu, MF_STRING, IDM_TRAY_RESTART_MGR, Loc(L"Restart Manager", L"Khởi động lại trình quản lý"));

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
        LoadGlobalConfigLocked(g_config);
        RefreshMetricsLocked();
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
    { std::lock_guard<std::mutex> lock(g_stateMutex); PublishSharedStateLocked(); }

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
            } else if (cmd == IDM_TRAY_TOGGLE_AUTO) {
                std::lock_guard<std::mutex> lock(g_stateMutex);
                g_config.autoStartAtLogin = !g_config.autoStartAtLogin;
                SaveGlobalConfigLocked();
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
                        shouldStart = g_config.autoStartAtLogin;
                    }
                    if (shouldStart) StartAllEnabledProfiles();
                }
            } else if (wParam == kTimerPollId) {
                ReapFinishedPipeReaders();
                bool anyRunning = false;
                {
                    std::lock_guard<std::mutex> lock(g_stateMutex);
                    for (const auto& p : g_profiles) {
                        if (p.running) { anyRunning = true; break; }
                    }
                    if (anyRunning) {
                        RefreshMetricsLocked();
                    }
                }
                if (anyRunning) {
                    CheckAndOpenBrowsersAsync();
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

    if (g_gdiplusToken == 0) {
        Gdiplus::GdiplusStartupInput input;
        Gdiplus::GdiplusStartup(&g_gdiplusToken, &input, nullptr);
    }

    g_wmTaskbarCreated = RegisterWindowMessageW(L"TaskbarCreated");

    HINSTANCE hInst = GetModHInstance();
    const wchar_t* clsName = L"WhStartupMsgHostCls_v6";
    WNDCLASSEXW wc{};
    wc.cbSize        = sizeof(wc);
    wc.lpfnWndProc   = MsgHostWndProc;
    wc.hInstance     = hInst;
    wc.lpszClassName = clsName;
    RegisterClassExW(&wc);

    HWND hwnd = CreateWindowExW(0, clsName, L"WhStartupHost", 0, 0, 0, 0, 0,
                                nullptr, nullptr, hInst, nullptr);
    g_msgHwnd.store(hwnd);

    if (hwnd) {
        ChangeWindowMessageFilterEx(hwnd, WM_APP_OPEN_UI, MSGFLT_ALLOW, nullptr);
        ChangeWindowMessageFilterEx(hwnd, WM_APP_TOGGLE_UI, MSGFLT_ALLOW, nullptr);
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

        int bootDelayMs = 5000;
        int trimMs      = 60000;
        {
            std::lock_guard<std::mutex> lock(g_stateMutex);
            bootDelayMs = max(500, g_config.bootDelaySeconds * 1000);
            trimMs      = max(15000, g_config.trimIntervalSeconds * 1000);
        }

        SetTimer(hwnd, kTimerBootId, static_cast<UINT>(bootDelayMs), nullptr);
        SetTimer(hwnd, kTimerTrimId, static_cast<UINT>(trimMs), nullptr);
        SetTimer(hwnd, kTimerPollId, 2500, nullptr);

        {
            std::lock_guard<std::mutex> lock(g_stateMutex);
            PublishSharedStateLocked();
        }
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
        KillTimer(hwnd, kTimerPollId);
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

    UnregisterClassW(L"WhStartupEditDialogCls_v6", hInst);
    UnregisterClassW(L"WhStartupLogViewerCls_v6", hInst);
    UnregisterClassW(L"WhStartupWinUI3WindowCls_v6", hInst);
    UnregisterClassW(clsName, hInst);

    CloseIpcMapping();

    if (g_gdiplusToken != 0) {
        Gdiplus::GdiplusShutdown(g_gdiplusToken);
        g_gdiplusToken = 0;
    }

    CoUninitialize();
    g_workerThreadId.store(0);
}

} // namespace

// ============================================================================
// Windhawk Tool Mod Callbacks
// ============================================================================
BOOL WhTool_ModInit() {
    g_workerStopRequested.store(false);
    {
        std::lock_guard<std::mutex> lock(g_stateMutex);
        LoadAllStateLocked();
    }
    g_workerThread.emplace(WorkerThreadMain);
    return TRUE;
}

void WhTool_ModSettingsChanged() {
    // All settings are stored in Windhawk mod storage and managed in the app UI.
}

void WhTool_ModUninit() {
    g_workerStopRequested.store(true);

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

    if (g_workerThread && g_workerThread->joinable()) {
        g_workerThread->join();
    }
    g_workerThread.reset();

    if (g_trayAdded) {
        Shell_NotifyIconW(NIM_DELETE, &g_nid);
        g_trayAdded = false;
    }

    bool stopAll = true;
    {
        std::lock_guard<std::mutex> lock(g_stateMutex);
        stopAll = g_config.stopProcessesOnUnload;
    }

    if (stopAll) {
        StopAllProfiles();
    } else {
        std::lock_guard<std::mutex> lock(g_stateMutex);
        DetachAllJobsKeepRunningLocked();
    }
    ShutdownAllPipeReaders();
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
    if (ProcessIdToSessionId(GetCurrentProcessId(), &sessionId) && sessionId == 0) {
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

    WCHAR commandLine[MAX_PATH + 2 + (sizeof(L" -tool-mod \"" WH_MOD_ID "\"") / sizeof(WCHAR)) - 1];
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
        HANDLE hUserToken, LPCWSTR lpApplicationName, LPWSTR lpCommandLine,
        LPSECURITY_ATTRIBUTES lpProcessAttributes, LPSECURITY_ATTRIBUTES lpThreadAttributes,
        WINBOOL bInheritHandles, DWORD dwCreationFlags, LPVOID lpEnvironment,
        LPCWSTR lpCurrentDirectory, LPSTARTUPINFOW lpStartupInfo,
        LPPROCESS_INFORMATION lpProcessInformation, PHANDLE hRestrictedUserToken);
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
    if (!pCreateProcessInternalW(nullptr, currentProcessPath, commandLine, nullptr, nullptr, FALSE,
                                 NORMAL_PRIORITY_CLASS, nullptr, nullptr, &si, &pi, nullptr)) {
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

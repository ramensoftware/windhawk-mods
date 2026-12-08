// ==WindhawkMod==
// @id              enhanced-alt-f4
// @name            Enhanced Alt+F4
// @description     Hold Alt+F4 (or optionally multi-tap) to safely close all open apps and open the Shut Down Windows dialog.
// @author          Ashix
// @version         1.2026.0812
// @github          https://github.com/k-ashix
// @twitter         https://x.com/k_ashix
// @donateUrl       https://ko-fi.com/kashix
// @include         windhawk.exe
// @include         windhawk-mod.exe
// @compilerOptions -lole32 -luuid -lshell32 -ldwmapi -ladvapi32 -lgdi32
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Enhanced Alt+F4

Keep single `Alt+F4` taps native; hold or multi-tap `Alt+F4` to close open user apps and open **Shut Down Windows**—never auto-shutting down.

## Triggers

| Trigger | Default | Action |
|---|---|---|
| **Hold `Alt+F4`** | ON (`1500 ms`) | Close all open user apps; release early or press any key to cancel. |
| **Multi-Tap `Alt+F4`** | OFF (`3` taps / `1500 ms`) | Close all open user apps; ignores key repeat and resets on any other key. |

## Safety & Options

| Feature | Default | Behaviour |
|---|---|---|
| **Respect Updates & Installers** | ON | Skips `msiexec.exe` windows and blocks force-termination during Windows Update (`TiWorker`, `dismhost`, `pkgmgr`, `RebootInProgress`). |
| **Remote Desktop / VM Guard** | ON | Pauses triggers when Remote Desktop (`mstsc.exe`), VMware, VirtualBox, or Hyper-V is focused. |
| **Warning & Error Toasts** | ON | Shows a non-intrusive Fluent Depth toast on pauses, Admin blocks, or dialog errors. |
| **Screen Capture Pause** | Ignore | Optionally pause during active capture overlays (`Snipping Tool` / `Game Bar`) or whenever capture apps run. |
| **Protect Unsaved Work** | OFF | Spares windows with `*`, `●`, `[Modified]`, open "Save?" popups, or Windows shutdown blockers. |
| **Wait & Finish When Busy** | OFF | Watches active updates, installs, or spared saves and opens **Shut Down Windows** once done; press `Alt+F4` to cancel. |
| **Safe Force-Kill** | OFF | Force-kills hung apps after the grace timeout (`250–15000 ms`) while still respecting unsaved work, protected lists, installers, and Windows Update. |
| **Force Close Everything** | OFF | Overrides unsaved work, protected lists, and installers to force-close every user app; only respects active Windows Update and core OS processes. |

## Architecture & Guarantees

- **Native `Alt+F4`**: Single taps always pass through; only `F4` auto-repeat is suppressed while a hold is armed.
- **Shell & System Safe**: Gracefully closes Explorer folders and Photo Viewer (`dllhost.exe`), never terminates `explorer.exe`, `dllhost.exe`, or core OS/AV/Windhawk processes.
- **Isolated Tool Mod**: Runs in `windhawk.exe` / `windhawk-mod.exe` (Windhawk 1.7.3 & 2.0); enable **Advanced → Debug logging** for full diagnostics.
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- holdTrigger:
  - enabled: true
    $name: Enable Hold Alt+F4
    $description: Trigger panic close when Alt+F4 is held continuously.
  - durationMs: 1500
    $name: Hold duration (ms)
    $description: Continuous hold time required to trigger (500 to 5000 ms).
  $name: Hold Trigger (Primary)
- multiTapTrigger:
  - enabled: false
    $name: Enable Multi-Tap Alt+F4
    $description: Also trigger when Alt+F4 is pressed multiple times quickly (auto-repeat ignored).
  - presses: 3
    $name: Required presses
    $description: Fresh Alt+F4 presses needed inside the window (2 to 6).
  - windowMs: 1500
    $name: Time window (ms)
    $description: Rolling window for counting multi-tap presses (500 to 3000 ms).
  $name: Multi-Tap Trigger (Optional)
- closingBehavior:
  - graceTimeoutMs: 1500
    $name: Grace timeout (ms)
    $description: Wait time after SC_CLOSE before optional force termination (250 to 15000 ms).
  - forceTerminate: false
    $name: Safe force-kill hung apps
    $description: After the grace timeout, force-kills unresponsive apps while still respecting Protect unsaved work, Protected processes, installers, and Windows Update. Unlike Force close everything, all safety guards stay active.
  - forceCloseAll: false
    $name: Force close everything (override safety guards)
    $description: Overrides Protect unsaved work, Protected processes, and installer checks to force-close every user app after the grace timeout. Only active Windows Updates and critical OS processes are respected.
  - protectUnsavedWork: false
    $name: Protect unsaved work
    $description: Generically skip apps with unsaved title markers (*, ●, [Modified]) or active "Save?" modal dialogs.
  - respectUpdatesAndInstallers: true
    $name: Respect Windows Updates & installers
    $description: Skip installer windows and disable force termination whenever Windows Update servicing or an installer is active.
  - showShutdownDialog: true
    $name: Show Shut Down Windows dialog
    $description: Open the native Shut Down Windows dialog after closing apps.
  - showWarningToasts: true
    $name: Show warning & error toasts
    $description: Display a non-intrusive Fluent Depth toast when a trigger is paused, an elevated app blocks closing, or an error occurs.
  - waitAndFinishWhenBusy: false
    $name: Wait for active install/save, then continue
    $description: If an active update, installer, or unsaved save is still running, keep watching in the background and open Shut Down Windows once it finishes.
  - pauseInRemoteOrVm: true
    $name: Pause in Remote Desktop / VM windows
    $description: Skip triggers when Remote Desktop (mstsc.exe), VMware, VirtualBox, or Hyper-V is focused.
  - captureBehavior: ignore
    $name: Screen capture & recording
    $options:
    - ignore: Ignore (always active)
    - pauseOverlay: Pause while a capture overlay is active (smart)
    - pauseApp: Pause whenever a capture app is running
    $description: Control whether panic close triggers while a screenshot tool or screen recorder is active.
  - protectedProcesses: ""
    $name: Protected processes
    $description: Comma-separated process names to never close (e.g. obs64.exe, blender.exe).
  $name: Closing & Safety
*/
// ==/WindhawkModSettings==

#include <windows.h>
#include <dwmapi.h>
#include <shellapi.h>
#include <shldisp.h>
#include <tlhelp32.h>
#include <windhawk_utils.h>

#include <algorithm>
#include <atomic>
#include <cwctype>
#include <mutex>
#include <string>
#include <unordered_set>
#include <vector>

#ifndef DWMWA_CLOAKED
#define DWMWA_CLOAKED 14
#endif
#ifndef DWMWA_WINDOW_CORNER_PREFERENCE
#define DWMWA_WINDOW_CORNER_PREFERENCE 33
#endif
#ifndef DWMWCP_ROUND
#define DWMWCP_ROUND 2
#endif
#ifndef WDA_EXCLUDEFROMCAPTURE
#define WDA_EXCLUDEFROMCAPTURE 0x00000011
#endif

namespace {

constexpr ULONG_PTR kMagicExtraInfo = 0x45414634ULL; // 'EAF4'
constexpr ULONGLONG kCooldownMs = 2000ULL;

enum class CaptureBehavior {
    Ignore,
    PauseOverlay,
    PauseApp
};

struct ModSettings {
    bool holdEnabled = true;
    int holdDurationMs = 1500;

    bool multiTapEnabled = false;
    int multiTapPresses = 3;
    int multiTapWindowMs = 1500;

    int graceTimeoutMs = 1500;
    bool forceTerminate = false;
    bool forceCloseAll = false;
    bool protectUnsavedWork = false;
    bool respectUpdatesAndInstallers = true;
    bool showShutdownDialog = true;
    bool showWarningToasts = true;
    bool waitAndFinishWhenBusy = false;
    bool pauseInRemoteOrVm = true;
    CaptureBehavior captureBehavior = CaptureBehavior::Ignore;
    std::unordered_set<std::wstring> protectedSet;
};

std::mutex g_settingsMutex;
ModSettings g_settings;

std::mutex g_triggerMutex;
bool g_f4Down = false;
bool g_holdArmed = false;
bool g_suppressRepeatF4WhileHeld = false;
std::vector<ULONGLONG> g_tapTimestamps;
ULONGLONG g_cooldownUntilTick = 0;

std::atomic<bool> g_stopping{false};
std::atomic<bool> g_panicInProgress{false};
std::atomic<bool> g_deferredWaitActive{false};
HANDLE g_stopEvent = nullptr;
HANDLE g_holdTimer = nullptr;
HANDLE g_panicEvent = nullptr;
HANDLE g_cancelWaitEvent = nullptr;
HANDLE g_hookInitEvent = nullptr;
std::atomic<bool> g_hookInitOk{false};
HANDLE g_hookThread = nullptr;
DWORD g_hookThreadId = 0;
HANDLE g_workerThread = nullptr;
HANDLE g_toastThread = nullptr;
DWORD g_toastThreadId = 0;
HHOOK g_keyboardHook = nullptr;
DWORD g_currentSessionId = 0;
DWORD g_selfPid = 0;

std::wstring ToLowerTrim(std::wstring s) {
    auto isSpace = [](wchar_t ch) { return std::iswspace(ch) != 0; };
    while (!s.empty() && isSpace(s.front())) {
        s.erase(s.begin());
    }
    while (!s.empty() && isSpace(s.back())) {
        s.pop_back();
    }
    for (wchar_t& ch : s) {
        ch = static_cast<wchar_t>(std::towlower(ch));
    }
    return s;
}

void ParseProcessList(const wchar_t* raw, std::unordered_set<std::wstring>& out) {
    out.clear();
    if (!*raw) {
        return;
    }
    std::wstring input(raw);
    size_t start = 0;
    while (start <= input.size()) {
        size_t comma = input.find(L',', start);
        std::wstring token = (comma == std::wstring::npos)
                                 ? input.substr(start)
                                 : input.substr(start, comma - start);
        token = ToLowerTrim(std::move(token));
        if (!token.empty()) {
            out.insert(token);
        }
        if (comma == std::wstring::npos) {
            break;
        }
        start = comma + 1;
    }
}

void CancelHoldLocked() {
    if (g_holdArmed && g_holdTimer) {
        CancelWaitableTimer(g_holdTimer);
    }
    g_holdArmed = false;
}

void LoadSettings() {
    ModSettings next{};

    next.holdEnabled = Wh_GetIntSetting(L"holdTrigger.enabled") != 0;
    next.holdDurationMs = std::clamp(Wh_GetIntSetting(L"holdTrigger.durationMs"), 500, 5000);

    next.multiTapEnabled = Wh_GetIntSetting(L"multiTapTrigger.enabled") != 0;
    next.multiTapPresses = std::clamp(Wh_GetIntSetting(L"multiTapTrigger.presses"), 2, 6);
    next.multiTapWindowMs = std::clamp(Wh_GetIntSetting(L"multiTapTrigger.windowMs"), 500, 3000);

    next.graceTimeoutMs = std::clamp(Wh_GetIntSetting(L"closingBehavior.graceTimeoutMs"), 250, 15000);
    next.forceTerminate = Wh_GetIntSetting(L"closingBehavior.forceTerminate") != 0;
    next.forceCloseAll = Wh_GetIntSetting(L"closingBehavior.forceCloseAll") != 0;
    next.protectUnsavedWork = Wh_GetIntSetting(L"closingBehavior.protectUnsavedWork") != 0;
    next.respectUpdatesAndInstallers = Wh_GetIntSetting(L"closingBehavior.respectUpdatesAndInstallers") != 0;
    next.showShutdownDialog = Wh_GetIntSetting(L"closingBehavior.showShutdownDialog") != 0;
    next.showWarningToasts = Wh_GetIntSetting(L"closingBehavior.showWarningToasts") != 0;
    next.waitAndFinishWhenBusy = Wh_GetIntSetting(L"closingBehavior.waitAndFinishWhenBusy") != 0;
    next.pauseInRemoteOrVm = Wh_GetIntSetting(L"closingBehavior.pauseInRemoteOrVm") != 0;

    auto capStr = WindhawkUtils::StringSetting::make(L"closingBehavior.captureBehavior");
    if (wcscmp(capStr.get(), L"pauseOverlay") == 0 || wcscmp(capStr.get(), L"pause") == 0) {
        next.captureBehavior = CaptureBehavior::PauseOverlay;
    } else if (wcscmp(capStr.get(), L"pauseApp") == 0) {
        next.captureBehavior = CaptureBehavior::PauseApp;
    } else {
        next.captureBehavior = CaptureBehavior::Ignore;
    }

    auto protStr = WindhawkUtils::StringSetting::make(L"closingBehavior.protectedProcesses");
    ParseProcessList(protStr.get(), next.protectedSet);

    const wchar_t* capLabel = L"ignore";
    if (next.captureBehavior == CaptureBehavior::PauseOverlay) {
        capLabel = L"pauseOverlay";
    } else if (next.captureBehavior == CaptureBehavior::PauseApp) {
        capLabel = L"pauseApp";
    }

    Wh_Log(L"[Settings] hold=%d (%dms), multiTap=%d (%d taps/%dms), grace=%dms, "
           L"forceTerminate=%d, forceCloseAll=%d, protectUnsaved=%d, respectUpdates=%d, "
           L"showShutdownDialog=%d, pauseInRemoteOrVm=%d, capture=%s, customProtected=%zu",
           next.holdEnabled ? 1 : 0, next.holdDurationMs,
           next.multiTapEnabled ? 1 : 0, next.multiTapPresses, next.multiTapWindowMs,
           next.graceTimeoutMs, next.forceTerminate ? 1 : 0, next.forceCloseAll ? 1 : 0,
           next.protectUnsavedWork ? 1 : 0, next.respectUpdatesAndInstallers ? 1 : 0,
           next.showShutdownDialog ? 1 : 0, next.pauseInRemoteOrVm ? 1 : 0,
           capLabel, next.protectedSet.size());

    {
        std::lock_guard<std::mutex> lock(g_settingsMutex);
        g_settings = std::move(next);
    }
    {
        std::lock_guard<std::mutex> lock(g_triggerMutex);
        CancelHoldLocked();
        g_tapTimestamps.clear();
        g_f4Down = false;
    }
}

enum class ToastLevel {
    Warning,
    Error
};

struct ToastRequest {
    ToastLevel level = ToastLevel::Warning;
    std::wstring title;
    std::wstring message;
};

constexpr UINT WM_APP_SHOW_TOAST = WM_APP + 42;
constexpr UINT_PTR kToastTimerId = 1;
constexpr UINT_PTR kToastHoldTimerId = 2;
constexpr DWORD kToastInMs = 220;
constexpr DWORD kToastHoldMs = 3500;
constexpr DWORD kToastOutMs = 240;

std::atomic<HWND> g_toastHwnd{nullptr};

struct ToastUiState {
    HWND hwnd = nullptr;
    HBITMAP dib = nullptr;
    void* bits = nullptr;
    int width = 0;
    int height = 0;
    int baseX = 0;
    int baseY = 0;
    int slideOffsetPx = 16;
    LARGE_INTEGER qpcFreq{};
    LARGE_INTEGER animStart{};
    enum class Phase { Hidden, Entering, Holding, Exiting } phase = Phase::Hidden;
};

ToastUiState g_toastUi;

bool IsLightThemeActive() {
    HKEY hKey = nullptr;
    DWORD value = 0;
    DWORD size = sizeof(value);
    if (RegOpenKeyExW(HKEY_CURRENT_USER,
                      L"Software\\Microsoft\\Windows\\CurrentVersion\\Themes\\Personalize",
                      0, KEY_READ, &hKey) == ERROR_SUCCESS) {
        RegQueryValueExW(hKey, L"AppsUseLightTheme", nullptr, nullptr,
                         reinterpret_cast<LPBYTE>(&value), &size);
        RegCloseKey(hKey);
    }
    return value != 0;
}

UINT GetWindowDpiSafe(HWND hwnd) {
    using GetDpiForWindow_t = UINT(WINAPI*)(HWND);
    static auto pGetDpiForWindow = reinterpret_cast<GetDpiForWindow_t>(
        GetProcAddress(GetModuleHandleW(L"user32.dll"), "GetDpiForWindow"));
    if (pGetDpiForWindow && hwnd) {
        UINT dpi = pGetDpiForWindow(hwnd);
        if (dpi > 0) {
            return dpi;
        }
    }
    return 96;
}

double EaseInOutCubic(double t) {
    t = std::clamp(t, 0.0, 1.0);
    if (t < 0.5) {
        return 4.0 * t * t * t;
    }
    double f = -2.0 * t + 2.0;
    return 1.0 - (f * f * f) / 2.0;
}

void ReleaseToastDib() {
    if (g_toastUi.dib) {
        DeleteObject(g_toastUi.dib);
        g_toastUi.dib = nullptr;
        g_toastUi.bits = nullptr;
    }
}

bool RenderToastBitmap(const ToastRequest& req) {
    if (!g_toastUi.hwnd) {
        return false;
    }
    UINT dpi = GetWindowDpiSafe(g_toastUi.hwnd);
    auto scale = [dpi](int px) { return MulDiv(px, static_cast<int>(dpi), 96); };

    int w = scale(360);
    int h = scale(76);
    int radius = scale(10);
    int padX = scale(16);
    int accentW = scale(4);
    int margin = scale(16);

    ReleaseToastDib();

    BITMAPINFO bmi{};
    bmi.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
    bmi.bmiHeader.biWidth = w;
    bmi.bmiHeader.biHeight = -h; // top-down DIB
    bmi.bmiHeader.biPlanes = 1;
    bmi.bmiHeader.biBitCount = 32;
    bmi.bmiHeader.biCompression = BI_RGB;

    HDC screenDc = GetDC(nullptr);
    HDC memDc = CreateCompatibleDC(screenDc);
    g_toastUi.dib = CreateDIBSection(memDc, &bmi, DIB_RGB_COLORS, &g_toastUi.bits, nullptr, 0);
    if (!g_toastUi.dib || !g_toastUi.bits) {
        DeleteDC(memDc);
        ReleaseDC(nullptr, screenDc);
        return false;
    }

    g_toastUi.width = w;
    g_toastUi.height = h;
    g_toastUi.slideOffsetPx = scale(18);

    RECT workArea{};
    SystemParametersInfoW(SPI_GETWORKAREA, 0, &workArea, 0);
    g_toastUi.baseX = workArea.right - w - margin;
    g_toastUi.baseY = workArea.bottom - h - margin;

    bool light = IsLightThemeActive();
    DWORD bgRgb = light ? 0x00F9F9F9 : 0x00000000; // OLED Black in dark mode
    COLORREF titleColor = light ? RGB(20, 20, 20) : RGB(245, 245, 245);
    COLORREF msgColor = light ? RGB(78, 78, 78) : RGB(185, 185, 185);
    DWORD accentRgb = (req.level == ToastLevel::Error)
                          ? (light ? 0x00B84532 : 0x00D96B52)  // muted terracotta
                          : (light ? 0x00B86E28 : 0x00E09F5A); // warm tan/amber

    auto* pixels = static_cast<DWORD*>(g_toastUi.bits);
    for (int i = 0; i < w * h; ++i) {
        pixels[i] = 0xFF000000 | bgRgb;
    }

    HBITMAP oldBmp = static_cast<HBITMAP>(SelectObject(memDc, g_toastUi.dib));
    SetBkMode(memDc, TRANSPARENT);

    HFONT titleFont = CreateFontW(-scale(13), 0, 0, 0, FW_SEMIBOLD, FALSE, FALSE, FALSE,
                                  DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
                                  CLEARTYPE_QUALITY, DEFAULT_PITCH | FF_SWISS, L"Segoe UI");
    HFONT msgFont = CreateFontW(-scale(12), 0, 0, 0, FW_NORMAL, FALSE, FALSE, FALSE,
                                DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
                                CLEARTYPE_QUALITY, DEFAULT_PITCH | FF_SWISS, L"Segoe UI");

    int textLeft = padX + accentW + scale(10);
    RECT titleRc{textLeft, scale(12), w - padX, scale(32)};
    RECT msgRc{textLeft, scale(33), w - padX, h - scale(10)};

    HFONT oldFont = static_cast<HFONT>(SelectObject(memDc, titleFont));
    SetTextColor(memDc, titleColor);
    DrawTextW(memDc, req.title.c_str(), -1, &titleRc, DT_LEFT | DT_SINGLELINE | DT_END_ELLIPSIS | DT_NOPREFIX);

    SelectObject(memDc, msgFont);
    SetTextColor(memDc, msgColor);
    DrawTextW(memDc, req.message.c_str(), -1, &msgRc, DT_LEFT | DT_WORDBREAK | DT_END_ELLIPSIS | DT_NOPREFIX);

    SelectObject(memDc, oldFont);
    DeleteObject(titleFont);
    DeleteObject(msgFont);
    SelectObject(memDc, oldBmp);
    DeleteDC(memDc);
    ReleaseDC(nullptr, screenDc);

    // Restore opaque alpha on pixels touched by GDI DrawTextW, apply rounded mask,
    // left accent bar, 1px top-edge highlight, and subtle 1px border.
    for (int y = 0; y < h; ++y) {
        for (int x = 0; x < w; ++x) {
            DWORD& px = pixels[y * w + x];
            if ((px >> 24) == 0) {
                px |= 0xFF000000;
            }
            // Left accent bar
            if (x >= scale(10) && x < scale(10) + accentW && y >= scale(14) && y < h - scale(14)) {
                px = 0xFF000000 | accentRgb;
            }
            // 1px top-edge Fluent Depth highlight
            if (y == 0 && x >= radius && x < w - radius) {
                px = light ? 0xFFFDFDFD : 0xFF2D2D2D;
            } else if (x == 0 || x == w - 1 || y == h - 1) {
                px = light ? 0xFFDCDCDC : 0xFF242424;
            }
        }
    }
    return true;
}

void ApplyToastFrame(double progressAlpha, int offsetY) {
    if (!g_toastUi.hwnd || !g_toastUi.dib) {
        return;
    }
    BYTE alpha = static_cast<BYTE>(std::clamp(progressAlpha * 245.0, 0.0, 245.0));
    HDC screenDc = GetDC(nullptr);
    HDC memDc = CreateCompatibleDC(screenDc);
    HBITMAP oldBmp = static_cast<HBITMAP>(SelectObject(memDc, g_toastUi.dib));

    POINT dstPt{g_toastUi.baseX, g_toastUi.baseY + offsetY};
    SIZE dstSz{g_toastUi.width, g_toastUi.height};
    POINT srcPt{0, 0};
    BLENDFUNCTION bf{AC_SRC_OVER, 0, alpha, AC_SRC_ALPHA};

    UpdateLayeredWindow(g_toastUi.hwnd, screenDc, &dstPt, &dstSz,
                        memDc, &srcPt, 0, &bf, ULW_ALPHA);

    SelectObject(memDc, oldBmp);
    DeleteDC(memDc);
    ReleaseDC(nullptr, screenDc);
}

LRESULT CALLBACK ToastWndProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    switch (msg) {
        case WM_ERASEBKGND:
            return 1;
        case WM_TIMER: {
            if (wParam == kToastHoldTimerId) {
                KillTimer(hwnd, kToastHoldTimerId);
                if (g_toastUi.phase == ToastUiState::Phase::Holding) {
                    QueryPerformanceCounter(&g_toastUi.animStart);
                    g_toastUi.phase = ToastUiState::Phase::Exiting;
                    SetTimer(hwnd, kToastTimerId, 16, nullptr);
                }
                return 0;
            }
            if (wParam != kToastTimerId) {
                break;
            }
            LARGE_INTEGER now{};
            QueryPerformanceCounter(&now);
            double elapsedMs = static_cast<double>(now.QuadPart - g_toastUi.animStart.QuadPart) *
                               1000.0 / static_cast<double>(g_toastUi.qpcFreq.QuadPart);

            if (g_toastUi.phase == ToastUiState::Phase::Entering) {
                double t = elapsedMs / static_cast<double>(kToastInMs);
                double eased = EaseInOutCubic(t);
                int dy = static_cast<int>((1.0 - eased) * g_toastUi.slideOffsetPx + 0.5);
                ApplyToastFrame(eased, dy);
                if (t >= 1.0) {
                    KillTimer(hwnd, kToastTimerId);
                    g_toastUi.phase = ToastUiState::Phase::Holding;
                    SetTimer(hwnd, kToastHoldTimerId, kToastHoldMs, nullptr);
                }
            } else if (g_toastUi.phase == ToastUiState::Phase::Exiting) {
                double t = elapsedMs / static_cast<double>(kToastOutMs);
                double eased = EaseInOutCubic(t);
                int dy = static_cast<int>(eased * g_toastUi.slideOffsetPx + 0.5);
                ApplyToastFrame(1.0 - eased, dy);
                if (t >= 1.0) {
                    KillTimer(hwnd, kToastTimerId);
                    g_toastUi.phase = ToastUiState::Phase::Hidden;
                    ShowWindow(hwnd, SW_HIDE);
                    ReleaseToastDib();
                }
            }
            return 0;
        }
        case WM_APP_SHOW_TOAST: {
            auto* req = reinterpret_cast<ToastRequest*>(lParam);
            if (!req) {
                return 0;
            }
            KillTimer(hwnd, kToastTimerId);
            KillTimer(hwnd, kToastHoldTimerId);
            if (RenderToastBitmap(*req)) {
                QueryPerformanceCounter(&g_toastUi.animStart);
                g_toastUi.phase = ToastUiState::Phase::Entering;
                ApplyToastFrame(0.0, g_toastUi.slideOffsetPx);
                ShowWindow(hwnd, SW_SHOWNOACTIVATE);
                SetTimer(hwnd, kToastTimerId, 16, nullptr);
            }
            delete req;
            return 0;
        }
        case WM_DESTROY:
            KillTimer(hwnd, kToastTimerId);
            KillTimer(hwnd, kToastHoldTimerId);
            ReleaseToastDib();
            PostQuitMessage(0);
            return 0;
    }
    return DefWindowProcW(hwnd, msg, wParam, lParam);
}

DWORD WINAPI ToastThreadProc(LPVOID) {
    QueryPerformanceFrequency(&g_toastUi.qpcFreq);
    if (g_toastUi.qpcFreq.QuadPart == 0) {
        g_toastUi.qpcFreq.QuadPart = 1;
    }

    WNDCLASSEXW wc{};
    wc.cbSize = sizeof(wc);
    wc.lpfnWndProc = ToastWndProc;
    wc.hInstance = GetModuleHandleW(nullptr);
    wc.lpszClassName = L"EnhancedAltF4_ToastWnd";
    RegisterClassExW(&wc);

    g_toastUi.hwnd = CreateWindowExW(
        WS_EX_LAYERED | WS_EX_TOPMOST | WS_EX_TOOLWINDOW | WS_EX_NOACTIVATE,
        wc.lpszClassName, L"", WS_POPUP,
        0, 0, 1, 1, nullptr, nullptr, wc.hInstance, nullptr);

    if (g_toastUi.hwnd) {
        DWORD pref = DWMWCP_ROUND;
        DwmSetWindowAttribute(g_toastUi.hwnd, DWMWA_WINDOW_CORNER_PREFERENCE, &pref, sizeof(pref));
        SetWindowDisplayAffinity(g_toastUi.hwnd, WDA_EXCLUDEFROMCAPTURE);
        g_toastHwnd.store(g_toastUi.hwnd, std::memory_order_release);
    }

    MSG msg;
    while (GetMessageW(&msg, nullptr, 0, 0) > 0) {
        TranslateMessage(&msg);
        DispatchMessageW(&msg);
    }

    g_toastHwnd.store(nullptr, std::memory_order_release);
    if (g_toastUi.hwnd) {
        DestroyWindow(g_toastUi.hwnd);
        g_toastUi.hwnd = nullptr;
    }
    UnregisterClassW(wc.lpszClassName, wc.hInstance);
    return 0;
}

void ShowToastNotification(ToastLevel level, const std::wstring& title, const std::wstring& message) {
    HWND toastHwnd = g_toastHwnd.load(std::memory_order_acquire);
    if (g_stopping.load() || !toastHwnd) {
        return;
    }
    {
        std::lock_guard<std::mutex> lock(g_settingsMutex);
        if (!g_settings.showWarningToasts) {
            return;
        }
    }
    QUERY_USER_NOTIFICATION_STATE quns = QUNS_ACCEPTS_NOTIFICATIONS;
    if (SUCCEEDED(SHQueryUserNotificationState(&quns))) {
        if (quns == QUNS_BUSY || quns == QUNS_RUNNING_D3D_FULL_SCREEN || quns == QUNS_PRESENTATION_MODE) {
            return;
        }
    }
    auto* req = new ToastRequest{level, title, message};
    if (!PostMessageW(toastHwnd, WM_APP_SHOW_TOAST, 0, reinterpret_cast<LPARAM>(req))) {
        delete req;
    }
}

bool IsAltVk(DWORD vk) {
    return vk == VK_MENU || vk == VK_LMENU || vk == VK_RMENU;
}

bool IsNonAltModifierVk(DWORD vk) {
    switch (vk) {
        case VK_CONTROL:
        case VK_LCONTROL:
        case VK_RCONTROL:
        case VK_SHIFT:
        case VK_LSHIFT:
        case VK_RSHIFT:
        case VK_LWIN:
        case VK_RWIN:
            return true;
        default:
            return false;
    }
}

bool IsAltOnlyPressed(const KBDLLHOOKSTRUCT* kb = nullptr) {
    bool altDown = ((GetAsyncKeyState(VK_MENU) & 0x8000) != 0) ||
                   ((GetAsyncKeyState(VK_LMENU) & 0x8000) != 0) ||
                   ((GetAsyncKeyState(VK_RMENU) & 0x8000) != 0) ||
                   (kb != nullptr && (kb->flags & LLKHF_ALTDOWN) != 0);
    bool ctrlDown = ((GetAsyncKeyState(VK_CONTROL) & 0x8000) != 0) ||
                    ((GetAsyncKeyState(VK_LCONTROL) & 0x8000) != 0) ||
                    ((GetAsyncKeyState(VK_RCONTROL) & 0x8000) != 0);
    bool shiftDown = ((GetAsyncKeyState(VK_SHIFT) & 0x8000) != 0) ||
                     ((GetAsyncKeyState(VK_LSHIFT) & 0x8000) != 0) ||
                     ((GetAsyncKeyState(VK_RSHIFT) & 0x8000) != 0);
    bool winDown = ((GetAsyncKeyState(VK_LWIN) & 0x8000) != 0) ||
                   ((GetAsyncKeyState(VK_RWIN) & 0x8000) != 0);
    return altDown && !ctrlDown && !shiftDown && !winDown;
}

std::wstring GetProcessBaseNameLower(DWORD pid);

bool IsRemoteOrVmProcessName(const std::wstring& exe) {
    static const std::unordered_set<std::wstring> kRemoteVmProcs = {
        L"mstsc.exe",
        L"msrdc.exe",
        L"msrdcw.exe",
        L"vmware.exe",
        L"vmware-vmx.exe",
        L"vmware-remotemks.exe",
        L"virtualbox.exe",
        L"virtualboxvm.exe",
        L"vmconnect.exe",
        L"qemu-system-x86_64.exe",
        L"rustdesk.exe",
        L"anydesk.exe",
        L"teamviewer.exe",
        L"parsec.exe"
    };
    return kRemoteVmProcs.find(exe) != kRemoteVmProcs.end();
}

bool IsRemoteOrVmForeground() {
    HWND fg = GetForegroundWindow();
    if (!fg) {
        return false;
    }
    DWORD pid = 0;
    GetWindowThreadProcessId(fg, &pid);
    if (pid == 0) {
        return false;
    }
    return IsRemoteOrVmProcessName(GetProcessBaseNameLower(pid));
}

LRESULT CALLBACK LowLevelKeyboardProc(int nCode, WPARAM wParam, LPARAM lParam) {
    if (nCode == HC_ACTION && lParam != 0) {
        const auto* kb = reinterpret_cast<const KBDLLHOOKSTRUCT*>(lParam);
        if (kb->dwExtraInfo != kMagicExtraInfo) {
            bool isKeyDown = (wParam == WM_KEYDOWN || wParam == WM_SYSKEYDOWN);
            bool isKeyUp = (wParam == WM_KEYUP || wParam == WM_SYSKEYUP);

            bool holdEnabled = true;
            int holdMs = 1500;
            bool multiEnabled = false;
            int multiPresses = 3;
            int multiWindowMs = 1500;
            bool pauseRemoteVm = true;
            {
                std::lock_guard<std::mutex> lock(g_settingsMutex);
                holdEnabled = g_settings.holdEnabled;
                holdMs = g_settings.holdDurationMs;
                multiEnabled = g_settings.multiTapEnabled;
                multiPresses = g_settings.multiTapPresses;
                multiWindowMs = g_settings.multiTapWindowMs;
                pauseRemoteVm = g_settings.pauseInRemoteOrVm;
            }

            if (kb->vkCode == VK_F4) {
                bool fireMultiTap = false;
                bool swallowRepeatF4 = false;
                bool logHoldArmed = false;
                int tapCountNow = 0;
                {
                    std::lock_guard<std::mutex> lock(g_triggerMutex);
                    if (isKeyUp) {
                        g_f4Down = false;
                        g_suppressRepeatF4WhileHeld = false;
                        CancelHoldLocked();
                    } else if (isKeyDown) {
                        bool altOnly = IsAltOnlyPressed(kb);
                        if (!g_f4Down) {
                            g_f4Down = true;
                            g_suppressRepeatF4WhileHeld = false;
                            ULONGLONG now = GetTickCount64();
                            if (g_deferredWaitActive.load() && altOnly) {
                                g_tapTimestamps.clear();
                                CancelHoldLocked();
                                g_cooldownUntilTick = now + kCooldownMs;
                                if (g_cancelWaitEvent) {
                                    SetEvent(g_cancelWaitEvent);
                                }
                            } else {
                            bool busy = g_panicInProgress.load();
                            bool remoteBlocked = pauseRemoteVm && altOnly && IsRemoteOrVmForeground();
                            if (!busy && !remoteBlocked && now >= g_cooldownUntilTick && altOnly) {
                                if (holdEnabled && g_holdTimer) {
                                    LARGE_INTEGER due{};
                                    due.QuadPart = -static_cast<LONGLONG>(holdMs) * 10000LL;
                                    if (SetWaitableTimer(g_holdTimer, &due, 0, nullptr, nullptr, FALSE)) {
                                        g_holdArmed = true;
                                        g_suppressRepeatF4WhileHeld = true;
                                        logHoldArmed = true;
                                    }
                                }
                                if (multiEnabled) {
                                    ULONGLONG cutoff = (now > static_cast<ULONGLONG>(multiWindowMs))
                                                           ? (now - static_cast<ULONGLONG>(multiWindowMs))
                                                           : 0;
                                    g_tapTimestamps.erase(
                                        std::remove_if(g_tapTimestamps.begin(), g_tapTimestamps.end(),
                                                       [cutoff](ULONGLONG t) { return t < cutoff; }),
                                        g_tapTimestamps.end());
                                    g_tapTimestamps.push_back(now);
                                    tapCountNow = static_cast<int>(g_tapTimestamps.size());

                                    if (tapCountNow >= multiPresses) {
                                        g_tapTimestamps.clear();
                                        CancelHoldLocked();
                                        g_suppressRepeatF4WhileHeld = true;
                                        fireMultiTap = true;
                                    }
                                }
                            } else {
                                g_tapTimestamps.clear();
                                CancelHoldLocked();
                            }
                            }
                        } else {
                            // Auto-repeat VK_F4 while holding F4 down:
                            if (!altOnly) {
                                CancelHoldLocked();
                                g_suppressRepeatF4WhileHeld = false;
                            } else if (g_suppressRepeatF4WhileHeld) {
                                // Swallow OS hardware key-repeat of Alt+F4 while Hold is armed/firing
                                // so Windows does not spam Alt+F4 to the Desktop before all apps close.
                                swallowRepeatF4 = true;
                            }
                        }
                    }
                }
                if (logHoldArmed) {
                    Wh_Log(L"[Trigger] Alt+F4 hold armed (%d ms threshold)", holdMs);
                }
                if (tapCountNow > 0 && !fireMultiTap) {
                    Wh_Log(L"[Trigger] Alt+F4 multi-tap progress: %d/%d", tapCountNow, multiPresses);
                }
                if (fireMultiTap && g_panicEvent) {
                    Wh_Log(L"[Trigger] Multi-Tap threshold reached (%d presses); signaling panic close", multiPresses);
                    SetEvent(g_panicEvent);
                }
                if (swallowRepeatF4) {
                    return 1;
                }
            } else if (IsAltVk(kb->vkCode)) {
                if (isKeyUp) {
                    std::lock_guard<std::mutex> lock(g_triggerMutex);
                    g_suppressRepeatF4WhileHeld = false;
                    if (g_holdArmed) {
                        CancelHoldLocked();
                        Wh_Log(L"[Trigger] Hold cancelled (Alt released early)");
                    }
                }
            } else if (IsNonAltModifierVk(kb->vkCode)) {
                if (isKeyDown || isKeyUp) {
                    std::lock_guard<std::mutex> lock(g_triggerMutex);
                    g_suppressRepeatF4WhileHeld = false;
                    CancelHoldLocked();
                    if (isKeyDown) {
                        g_tapTimestamps.clear();
                    }
                }
            } else if (isKeyDown) {
                // Gesture Guard: Space, Enter, Tab, Backspace, Esc, or any other key resets state.
                std::lock_guard<std::mutex> lock(g_triggerMutex);
                g_suppressRepeatF4WhileHeld = false;
                CancelHoldLocked();
                g_tapTimestamps.clear();
            }
        }
    }
    return CallNextHookEx(nullptr, nCode, wParam, lParam);
}

std::wstring GetProcessBaseNameLower(DWORD pid) {
    if (pid == 0) {
        return L"";
    }
    HANDLE hProc = OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION, FALSE, pid);
    if (!hProc) {
        return L"";
    }
    wchar_t path[MAX_PATH * 2]{};
    DWORD size = _countof(path);
    std::wstring name;
    if (QueryFullProcessImageNameW(hProc, 0, path, &size)) {
        std::wstring full(path, size);
        size_t slash = full.find_last_of(L"\\/");
        name = ToLowerTrim((slash == std::wstring::npos) ? full : full.substr(slash + 1));
    }
    CloseHandle(hProc);
    return name;
}

bool IsSystemCriticalProcess(const std::wstring& exe) {
    static const std::unordered_set<std::wstring> kCritical = {
        L"dwm.exe",
        L"csrss.exe",
        L"winlogon.exe",
        L"wininit.exe",
        L"services.exe",
        L"lsass.exe",
        L"svchost.exe",
        L"sihost.exe",
        L"searchhost.exe",
        L"searchapp.exe",
        L"startmenuexperiencehost.exe",
        L"shellexperiencehost.exe",
        L"textinputhost.exe",
        L"lockapp.exe",
        L"logonui.exe",
        L"windhawk.exe",
        L"windhawk-mod.exe",
        L"windhawk-mod-uiaccess.exe",
        L"windhawk-mod-elevated.exe",
        L"windhawk-ui.exe",
        L"msmpeng.exe",
        L"sechealthui.exe",
        L"securityhealthsystray.exe",
        L"smartscreen.exe",
        L"audiodg.exe",
        L"fontdrvhost.exe",
        L"ctfmon.exe",
        L"runtimebroker.exe",
        L"wlanext.exe",
        L"spoolsv.exe"
    };
    return kCritical.find(exe) != kCritical.end();
}

// Processes that must NEVER be passed to TerminateProcess (shell & system hosts),
// even when their user-facing windows (e.g., Explorer folders or Photo Viewer in dllhost.exe) are closed via SC_CLOSE.
bool IsNeverTerminateProcess(const std::wstring& exe) {
    static const std::unordered_set<std::wstring> kNeverKill = {
        L"explorer.exe",
        L"dllhost.exe",
        L"applicationframehost.exe",
        L"systemsettings.exe"
    };
    return kNeverKill.find(exe) != kNeverKill.end() || IsSystemCriticalProcess(exe);
}

bool IsWindowsUpdateProcessName(const std::wstring& exe) {
    static const std::unordered_set<std::wstring> kUpdateProcs = {
        L"tiworker.exe",
        L"dismhost.exe",
        L"pkgmgr.exe"
    };
    return kUpdateProcs.find(exe) != kUpdateProcs.end();
}

bool IsUpdateOrInstallerProcessName(const std::wstring& exe) {
    return IsWindowsUpdateProcessName(exe) || exe == L"msiexec.exe";
}

bool IsCaptureProcessName(const std::wstring& exe) {
    static const std::unordered_set<std::wstring> kCaptureProcs = {
        L"screenclippinghost.exe",
        L"snippingtool.exe",
        L"gamebar.exe",
        L"obs64.exe",
        L"obs32.exe",
        L"sharex.exe"
    };
    return kCaptureProcs.find(exe) != kCaptureProcs.end();
}

bool IsCaptureOverlayProcessName(const std::wstring& exe) {
    return exe == L"screenclippinghost.exe" ||
           exe == L"snippingtool.exe" ||
           exe == L"gamebar.exe";
}

BOOL CALLBACK CheckCaptureOverlayProc(HWND hwnd, LPARAM lParam) {
    if (!IsWindowVisible(hwnd)) {
        return TRUE;
    }
    DWORD cloaked = 0;
    if (SUCCEEDED(DwmGetWindowAttribute(hwnd, DWMWA_CLOAKED, &cloaked, sizeof(cloaked))) && cloaked != 0) {
        return TRUE;
    }
    RECT rc{};
    if (!GetWindowRect(hwnd, &rc) || (rc.right - rc.left) <= 0 || (rc.bottom - rc.top) <= 0) {
        return TRUE;
    }
    DWORD pid = 0;
    GetWindowThreadProcessId(hwnd, &pid);
    if (pid == 0 || pid == g_selfPid) {
        return TRUE;
    }
    std::wstring exe = GetProcessBaseNameLower(pid);
    if (IsCaptureOverlayProcessName(exe)) {
        *reinterpret_cast<bool*>(lParam) = true;
        return FALSE;
    }
    return TRUE;
}

bool IsScreenCaptureActive(CaptureBehavior mode) {
    if (mode == CaptureBehavior::Ignore) {
        return false;
    }
    if (mode == CaptureBehavior::PauseOverlay) {
        bool overlayActive = false;
        EnumWindows(CheckCaptureOverlayProc, reinterpret_cast<LPARAM>(&overlayActive));
        return overlayActive;
    }
    HANDLE snap = CreateToolhelp32Snapshot(TH32CS_SNAPPROCESS, 0);
    if (snap == INVALID_HANDLE_VALUE) {
        return false;
    }
    PROCESSENTRY32W pe{};
    pe.dwSize = sizeof(pe);
    bool found = false;
    if (Process32FirstW(snap, &pe)) {
        do {
            if (IsCaptureProcessName(ToLowerTrim(pe.szExeFile))) {
                found = true;
                break;
            }
        } while (Process32NextW(snap, &pe));
    }
    CloseHandle(snap);
    return found;
}

bool RegKeyExists(HKEY root, const wchar_t* subKey) {
    HKEY hKey = nullptr;
    // KEY_WOW64_64KEY ensures 32-bit Windhawk 1.7.3 reads the native 64-bit CBS key instead of WOW6432Node.
    if (RegOpenKeyExW(root, subKey, 0, KEY_READ | KEY_WOW64_64KEY, &hKey) == ERROR_SUCCESS) {
        RegCloseKey(hKey);
        return true;
    }
    return false;
}

bool IsMsiInstallActivelyRunning() {
    // Windows Installer holds Global\_MSIExecute only while an install transaction is actively running,
    // avoiding false positives from the lingering msiexec.exe /V service process.
    SetLastError(0);
    HANDLE hMutex = OpenMutexW(SYNCHRONIZE, FALSE, L"Global\\_MSIExecute");
    if (hMutex) {
        CloseHandle(hMutex);
        return true;
    }
    return GetLastError() == ERROR_ACCESS_DENIED;
}

bool IsUpdateOrInstallInProgress(bool includeInstallers = true) {
    if (RegKeyExists(HKEY_LOCAL_MACHINE,
                     L"SOFTWARE\\Microsoft\\Windows\\CurrentVersion\\Component Based Servicing\\RebootInProgress")) {
        return true;
    }
    if (includeInstallers && IsMsiInstallActivelyRunning()) {
        return true;
    }

    HANDLE snap = CreateToolhelp32Snapshot(TH32CS_SNAPPROCESS, 0);
    if (snap == INVALID_HANDLE_VALUE) {
        return false;
    }
    PROCESSENTRY32W pe{};
    pe.dwSize = sizeof(pe);
    bool found = false;
    if (Process32FirstW(snap, &pe)) {
        do {
            if (IsWindowsUpdateProcessName(ToLowerTrim(pe.szExeFile))) {
                found = true;
                break;
            }
        } while (Process32NextW(snap, &pe));
    }
    CloseHandle(snap);
    return found;
}

bool IsProtectedShellWindowClass(const std::wstring& cls) {
    return cls == L"progman" ||
           cls == L"workerw" ||
           cls == L"shell_traywnd" ||
           cls == L"shell_secondarytraywnd" ||
           cls == L"operationstatuswindow" ||
           cls == L"msidialogcloseclass" ||
           cls == L"tasklistthumbnailwnd" ||
           cls == L"thumbnaildevicehelperwnd" ||
           cls == L"xamlexplorerhostislandwindow" ||
           cls == L"toplevelwindowforoverflowxamlisland" ||
           cls == L"windows.ui.core.corewindow";
}

bool IsExplorerFolderWindowClass(const std::wstring& cls) {
    return cls == L"cabinetwclass" || cls == L"explorewclass";
}

std::wstring GetWindowTitleSafe(HWND hwnd) {
    wchar_t titleBuf[256]{};
    DWORD_PTR result = 0;
    if (SendMessageTimeoutW(hwnd, WM_GETTEXT, _countof(titleBuf),
                            reinterpret_cast<LPARAM>(titleBuf),
                            SMTO_ABORTIFHUNG | SMTO_BLOCK, 80, &result) &&
        result > 0) {
        return std::wstring(titleBuf, static_cast<size_t>(result));
    }
    int len = GetWindowTextW(hwnd, titleBuf, _countof(titleBuf));
    return (len > 0) ? std::wstring(titleBuf, static_cast<size_t>(len)) : L"";
}

std::wstring QueryWindowShutdownBlockReason(HWND hwnd) {
    DWORD cch = 0;
    if (!ShutdownBlockReasonQuery(hwnd, nullptr, &cch) || cch == 0 || cch > 1024) {
        return L"";
    }
    std::wstring buf(cch, L'\0');
    if (!ShutdownBlockReasonQuery(hwnd, buf.data(), &cch)) {
        return L"";
    }
    while (!buf.empty() && buf.back() == L'\0') {
        buf.pop_back();
    }
    return buf;
}

struct UwpChildQuery {
    DWORD hostPid = 0;
    DWORD realPid = 0;
};

BOOL CALLBACK FindUwpChildCoreWindowProc(HWND child, LPARAM lParam) {
    auto* q = reinterpret_cast<UwpChildQuery*>(lParam);
    wchar_t classBuf[128]{};
    int len = GetClassNameW(child, classBuf, _countof(classBuf));
    if (len <= 0) {
        return TRUE;
    }
    std::wstring cls = ToLowerTrim(std::wstring(classBuf, len));
    DWORD childPid = 0;
    GetWindowThreadProcessId(child, &childPid);
    if (childPid != 0 && childPid != q->hostPid &&
        (cls == L"windows.ui.core.corewindow" || IsWindowVisible(child))) {
        q->realPid = childPid;
        return FALSE;
    }
    return TRUE;
}

bool HasUnsavedOrBlockingWork(HWND hwnd) {
    HWND enabledPopup = GetWindow(hwnd, GW_ENABLEDPOPUP);
    if (enabledPopup && enabledPopup != hwnd && IsWindowVisible(enabledPopup)) {
        return true;
    }
    if (!IsWindowEnabled(hwnd)) {
        return true;
    }

    std::wstring title = GetWindowTitleSafe(hwnd);
    if (!title.empty()) {
        // Keep U+25CF (solid black circle, used by VS Code and similar editors for unsaved tabs)
        // and drop U+2022 (small bullet, widely used as a separator in Chrome, YouTube, and media player titles).
        if (title.front() == L'*' || title.back() == L'*' ||
            title.find(L"* ") == 0 || title.find(L" *") != std::wstring::npos ||
            title.find(L'\u25CF') != std::wstring::npos) {
            return true;
        }
        std::wstring lower = ToLowerTrim(std::move(title));
        if (lower.find(L"[modified]") != std::wstring::npos ||
            lower.find(L"(modified)") != std::wstring::npos ||
            lower.find(L"[unsaved]") != std::wstring::npos ||
            lower.find(L"(unsaved)") != std::wstring::npos ||
            lower.find(L"unsaved changes") != std::wstring::npos) {
            return true;
        }
    }
    return false;
}

struct TargetWindow {
    HWND hwnd = nullptr;
    DWORD pid = 0;           // Effective process ID (resolved to inner CoreWindow PID for UWP)
    std::wstring exe;        // Effective process executable name (lowercase)
    std::wstring cls;        // Window class name (lowercase)
    std::wstring title;      // Window title for diagnostics
    std::wstring blockReason;// OS ShutdownBlockReasonQuery string if registered
    bool neverTerminate = false;
};

struct EnumContext {
    ModSettings settings;
    std::vector<TargetWindow> targets;
    std::unordered_set<DWORD> sparedPids;
    std::vector<HWND> sparedHwnds;
};

BOOL CALLBACK EnumWindowsProc(HWND hwnd, LPARAM lParam) {
    auto* ctx = reinterpret_cast<EnumContext*>(lParam);
    if (!IsWindowVisible(hwnd)) {
        return TRUE;
    }

    LONG_PTR style = GetWindowLongPtrW(hwnd, GWL_STYLE);
    if ((style & WS_CHILD) != 0) {
        return TRUE;
    }

    LONG_PTR exStyle = GetWindowLongPtrW(hwnd, GWL_EXSTYLE);
    bool hasAppWindow = (exStyle & WS_EX_APPWINDOW) != 0;
    bool hasToolWindow = (exStyle & WS_EX_TOOLWINDOW) != 0;
    bool hasNoActivate = (exStyle & WS_EX_NOACTIVATE) != 0;
    HWND owner = GetWindow(hwnd, GW_OWNER);

    // Per Microsoft Learn Taskbar specification:
    // A window appears on the taskbar if it has WS_EX_APPWINDOW (even when owned),
    // OR if it is unowned and does not have WS_EX_TOOLWINDOW / WS_EX_NOACTIVATE.
    if (!hasAppWindow) {
        if (owner != nullptr || hasToolWindow || hasNoActivate) {
            return TRUE;
        }
    }

    wchar_t classBuf[256]{};
    int classLen = GetClassNameW(hwnd, classBuf, _countof(classBuf));
    std::wstring cls = ToLowerTrim(std::wstring(classBuf, classLen));
    if (IsProtectedShellWindowClass(cls)) {
        return TRUE;
    }

    DWORD cloaked = 0;
    if (SUCCEEDED(DwmGetWindowAttribute(hwnd, DWMWA_CLOAKED, &cloaked, sizeof(cloaked))) && cloaked != 0) {
        // DWM_CLOAKED_APP (0x1) and DWM_CLOAKED_INHERITED (0x4) are hidden background frames.
        // DWM_CLOAKED_SHELL (0x2) indicates another Virtual Desktop for standard Win32 apps,
        // or a suspended UWP ApplicationFrameWindow.
        if ((cloaked & 0x5) != 0 || cls == L"applicationframewindow") {
            return TRUE;
        }
    }

    DWORD windowPid = 0;
    GetWindowThreadProcessId(hwnd, &windowPid);
    if (windowPid == 0 || windowPid == g_selfPid) {
        return TRUE;
    }

    DWORD sessionId = 0;
    if (!ProcessIdToSessionId(windowPid, &sessionId) || sessionId != g_currentSessionId) {
        return TRUE;
    }

    std::wstring windowExe = GetProcessBaseNameLower(windowPid);
    if (windowExe.empty()) {
        return TRUE;
    }

    DWORD effectivePid = windowPid;
    std::wstring effectiveExe = windowExe;

    // Resolve UWP / WinUI ApplicationFrameWindow to its hosted CoreWindow process
    if (cls == L"applicationframewindow" || windowExe == L"applicationframehost.exe") {
        UwpChildQuery uwp{windowPid, 0};
        EnumChildWindows(hwnd, FindUwpChildCoreWindowProc, reinterpret_cast<LPARAM>(&uwp));
        if (uwp.realPid == 0) {
            // Empty/suspended UWP frame with no hosted CoreWindow process
            return TRUE;
        }
        effectivePid = uwp.realPid;
        std::wstring innerExe = GetProcessBaseNameLower(effectivePid);
        if (!innerExe.empty()) {
            effectiveExe = std::move(innerExe);
        }
    }

    // Special handling for explorer.exe:
    // Close open File Explorer folder windows (CabinetWClass / ExploreWClass) via WM_CLOSE,
    // but skip all other Explorer shell windows and NEVER force-terminate explorer.exe.
    if (effectiveExe == L"explorer.exe") {
        if (!IsExplorerFolderWindowClass(cls)) {
            return TRUE;
        }
    } else if (IsSystemCriticalProcess(effectiveExe)) {
        return TRUE;
    } else if (ctx->settings.forceCloseAll) {
        if (IsWindowsUpdateProcessName(effectiveExe)) {
            return TRUE;
        }
    } else if (ctx->settings.respectUpdatesAndInstallers && IsUpdateOrInstallerProcessName(effectiveExe)) {
        return TRUE;
    }

    if (!ctx->settings.forceCloseAll &&
        (ctx->settings.protectedSet.find(effectiveExe) != ctx->settings.protectedSet.end() ||
         ctx->settings.protectedSet.find(windowExe) != ctx->settings.protectedSet.end())) {
        Wh_Log(L"[Enum] Skipping user-protected app '%s' (hwnd=0x%p, pid=%lu)",
               effectiveExe.c_str(), hwnd, effectivePid);
        return TRUE;
    }

    std::wstring title = GetWindowTitleSafe(hwnd);
    std::wstring blockReason = QueryWindowShutdownBlockReason(hwnd);

    if (!ctx->settings.forceCloseAll && ctx->settings.protectUnsavedWork &&
        (HasUnsavedOrBlockingWork(hwnd) || !blockReason.empty())) {
        Wh_Log(L"[Enum] Skipping '%s' (hwnd=0x%p, pid=%lu, title=\"%s\", blockReason=\"%s\") due to unsaved/blocking work",
               effectiveExe.c_str(), hwnd, effectivePid, title.c_str(), blockReason.c_str());
        ctx->sparedPids.insert(effectivePid);
        ctx->sparedHwnds.push_back(hwnd);
        return TRUE;
    }

    bool neverKill = IsNeverTerminateProcess(effectiveExe) || IsNeverTerminateProcess(windowExe);
    ctx->targets.push_back(TargetWindow{
        hwnd,
        effectivePid,
        std::move(effectiveExe),
        std::move(cls),
        std::move(title),
        std::move(blockReason),
        neverKill
    });
    return TRUE;
}

bool IsTargetWindowStillOpen(HWND hwnd) {
    if (!IsWindow(hwnd) || !IsWindowVisible(hwnd)) {
        return false;
    }
    DWORD cloaked = 0;
    if (SUCCEEDED(DwmGetWindowAttribute(hwnd, DWMWA_CLOAKED, &cloaked, sizeof(cloaked))) &&
        (cloaked & 0x5) != 0) {
        return false;
    }
    return true;
}

bool RequestGracefulWindowClose(const TargetWindow& t, bool& outAccessDenied) {
    if (!IsWindow(t.hwnd)) {
        return true;
    }

    // Send one standard SC_CLOSE request per window (matching taskbar "Close window")
    // and leave any app-opened "Save changes?" modal popups untouched.
    SetLastError(0);
    BOOL ok = PostMessageW(t.hwnd, WM_SYSCOMMAND, SC_CLOSE, 0);
    DWORD err = GetLastError();

    if (!ok) {
        if (err == ERROR_ACCESS_DENIED) {
            outAccessDenied = true;
            Wh_Log(L"[Close] UIPI ACCESS_DENIED closing elevated window '%s' (hwnd=0x%p, pid=%lu, title=\"%s\")",
                   t.exe.c_str(), t.hwnd, t.pid, t.title.c_str());
        } else {
            Wh_Log(L"[Close] PostMessage(WM_SYSCOMMAND, SC_CLOSE) failed for '%s' (hwnd=0x%p, pid=%lu, err=%lu)",
                   t.exe.c_str(), t.hwnd, t.pid, err);
        }
        return false;
    }
    return true;
}

void WaitBrieflyForF4ReleaseBeforeDialog() {
    // If the user is still holding F4 when all apps finish closing, wait up to 600ms
    // for key release (while LowLevelKeyboardProc suppresses auto-repeat F4) so the
    // newly opened Shut Down Windows dialog is not immediately dismissed by key repeat.
    constexpr DWORD kMaxReleaseWaitMs = 600;
    constexpr DWORD kStepMs = 25;
    DWORD waited = 0;
    while (waited < kMaxReleaseWaitMs && !g_stopping.load()) {
        bool f4StillDown = false;
        {
            std::lock_guard<std::mutex> lock(g_triggerMutex);
            f4StillDown = g_f4Down;
        }
        if (!f4StillDown && (GetAsyncKeyState(VK_F4) & 0x8000) == 0) {
            break;
        }
        if (WaitForSingleObject(g_stopEvent, kStepMs) == WAIT_OBJECT_0) {
            return;
        }
        waited += kStepMs;
    }
}

void ShowNativeShutdownDialog() {
    WaitBrieflyForF4ReleaseBeforeDialog();
    if (g_stopping.load()) {
        return;
    }

    HRESULT hrResult = E_FAIL;
    HRESULT hrInit = CoInitializeEx(nullptr, COINIT_APARTMENTTHREADED);
    if (SUCCEEDED(hrInit) || hrInit == RPC_E_CHANGED_MODE) {
        IShellDispatch* pShell = nullptr;
        hrResult = CoCreateInstance(CLSID_Shell, nullptr, CLSCTX_INPROC_SERVER,
                                    IID_IShellDispatch, reinterpret_cast<void**>(&pShell));
        if (SUCCEEDED(hrResult) && pShell) {
            hrResult = pShell->ShutdownWindows();
            pShell->Release();
        }
        if (SUCCEEDED(hrInit)) {
            CoUninitialize();
        }
    } else {
        hrResult = hrInit;
    }

    if (SUCCEEDED(hrResult)) {
        Wh_Log(L"[ShutdownDialog] IShellDispatch::ShutdownWindows dispatched");
    } else {
        Wh_Log(L"[ShutdownDialog] IShellDispatch::ShutdownWindows failed (hr=0x%08lX)",
               static_cast<unsigned long>(hrResult));
        ShowToastNotification(
            ToastLevel::Error,
            L"Enhanced Alt+F4: Shutdown Dialog Failed",
            L"Windows refused to open the Shut Down Windows dialog.");
    }
}

void PollTargetsAndProcessesUntilSettled(const std::vector<TargetWindow>& targets,
                                         int timeoutMs) {
    if (targets.empty() || timeoutMs <= 0) {
        return;
    }

    // Open SYNCHRONIZE handles to non-shell user processes so we can verify both
    // window destruction AND process exit/flush completion (preventing Windows'
    // "Apps are preventing shutdown" screen when apps hide HWND before flushing disk state).
    std::vector<HANDLE> procHandles;
    std::unordered_set<DWORD> trackedPids;
    for (const auto& t : targets) {
        if (!t.neverTerminate && trackedPids.insert(t.pid).second) {
            HANDLE hProc = OpenProcess(SYNCHRONIZE, FALSE, t.pid);
            if (hProc) {
                procHandles.push_back(hProc);
            }
        }
    }

    ULONGLONG startTick = GetTickCount64();
    ULONGLONG deadlineTick = startTick + static_cast<ULONGLONG>(timeoutMs);

    while (!g_stopping.load()) {
        size_t openCount = 0;
        for (const auto& t : targets) {
            if (IsTargetWindowStillOpen(t.hwnd)) {
                ++openCount;
            }
        }

        size_t runningProcs = 0;
        for (HANDLE hProc : procHandles) {
            if (WaitForSingleObject(hProc, 0) == WAIT_TIMEOUT) {
                ++runningProcs;
            }
        }

        if (openCount == 0) {
            // Once all taskbar windows are gone, wait up to 400ms (within deadline)
            // for background process exit flush so Windows Shutdown sees zero active blockers.
            ULONGLONG now = GetTickCount64();
            if (runningProcs == 0 || now >= deadlineTick || (now - startTick) >= 400ULL) {
                break;
            }
        }

        if (GetTickCount64() >= deadlineTick) {
            break;
        }

        if (WaitForSingleObject(g_stopEvent, 50) == WAIT_OBJECT_0) {
            break;
        }
    }

    for (HANDLE hProc : procHandles) {
        CloseHandle(hProc);
    }
}

void WaitForBusyInstallOrSaveAndFinish(const std::vector<HWND>& watchedHwnds,
                                       bool watchUpdates,
                                       bool includeInstallers,
                                       bool showShutdownDialog) {
    constexpr ULONGLONG kMaxWaitMs = 10ULL * 60ULL * 1000ULL; // 10-minute safety cap
    ULONGLONG startTick = GetTickCount64();

    if (g_cancelWaitEvent) {
        ResetEvent(g_cancelWaitEvent);
    }
    g_deferredWaitActive.store(true);

    Wh_Log(L"[Deferred] Watching %zu spared window(s) (watchUpdates=%d, includeInstallers=%d) before shutdown",
           watchedHwnds.size(), watchUpdates ? 1 : 0, includeInstallers ? 1 : 0);
    ShowToastNotification(
        ToastLevel::Warning,
        L"Enhanced Alt+F4: Waiting to Finish",
        L"Waiting for install or unsaved work to finish. Press Alt+F4 to cancel.");

    HANDLE waitHandles[2] = {g_stopEvent, g_cancelWaitEvent};
    while (!g_stopping.load()) {
        DWORD waitRes = WaitForMultipleObjects(2, waitHandles, FALSE, 1000);
        if (waitRes == WAIT_OBJECT_0 || g_stopping.load()) {
            break;
        }
        if (waitRes == WAIT_OBJECT_0 + 1) {
            Wh_Log(L"[Deferred] Pending wait cancelled by user Alt+F4");
            ShowToastNotification(
                ToastLevel::Warning,
                L"Enhanced Alt+F4: Wait Cancelled",
                L"Deferred shutdown wait was cancelled.");
            break;
        }
        if ((GetTickCount64() - startTick) >= kMaxWaitMs) {
            Wh_Log(L"[Deferred] Watch timed out after 10 minutes");
            ShowToastNotification(
                ToastLevel::Warning,
                L"Enhanced Alt+F4: Wait Timed Out",
                L"Update, install, or save did not finish within 10 minutes.");
            break;
        }

        bool stillWaiting = false;
        if (watchUpdates && IsUpdateOrInstallInProgress(includeInstallers)) {
            stillWaiting = true;
        }
        for (HWND hwnd : watchedHwnds) {
            if (IsTargetWindowStillOpen(hwnd)) {
                stillWaiting = true;
                break;
            }
        }
        if (!stillWaiting) {
            Wh_Log(L"[Deferred] Active install/save finished; proceeding to Shut Down Windows");
            g_deferredWaitActive.store(false);
            if (showShutdownDialog && !g_stopping.load()) {
                ShowNativeShutdownDialog();
            }
            return;
        }
    }
    g_deferredWaitActive.store(false);
}

void ExecutePanicClose(const wchar_t* sourceLabel) {
    ULONGLONG panicStartTick = GetTickCount64();
    ModSettings cfg{};
    {
        std::lock_guard<std::mutex> lock(g_settingsMutex);
        cfg = g_settings;
    }

    if (IsScreenCaptureActive(cfg.captureBehavior)) {
        Wh_Log(L"[Panic] Trigger (%s) paused: screen capture/recording active", sourceLabel);
        ShowToastNotification(
            ToastLevel::Warning,
            L"Enhanced Alt+F4: Paused",
            L"Paused while screen capture or recording is active.");
        return;
    }

    EnumContext wave1{};
    wave1.settings = cfg;
    EnumWindows(EnumWindowsProc, reinterpret_cast<LPARAM>(&wave1));

    Wh_Log(L"[Panic] Triggered via %s: discovered %zu open taskbar window(s) in Wave 1",
           sourceLabel, wave1.targets.size());

    bool anyAccessDenied = false;
    for (size_t i = 0; i < wave1.targets.size(); ++i) {
        if (g_stopping.load()) {
            return;
        }
        const auto& t = wave1.targets[i];
        Wh_Log(L"[Wave1 %zu/%zu] Closing '%s' (hwnd=0x%p, pid=%lu, class='%s', title=\"%s\"%s%s)",
               i + 1, wave1.targets.size(), t.exe.c_str(), t.hwnd, t.pid, t.cls.c_str(),
               t.title.c_str(),
               t.blockReason.empty() ? L"" : L", shutdownBlocker=",
               t.blockReason.empty() ? L"" : t.blockReason.c_str());
        RequestGracefulWindowClose(t, anyAccessDenied);
    }

    if (!wave1.targets.empty()) {
        PollTargetsAndProcessesUntilSettled(wave1.targets, cfg.graceTimeoutMs);
    }
    if (g_stopping.load()) {
        return;
    }

    // Wave 2: Re-enumerate to catch only newly-surfaced taskbar windows not seen in Wave 1
    EnumContext wave2{};
    wave2.settings = cfg;
    EnumWindows(EnumWindowsProc, reinterpret_cast<LPARAM>(&wave2));

    std::vector<TargetWindow> wave2New;
    for (auto& w2 : wave2.targets) {
        bool seenInWave1 = std::any_of(wave1.targets.begin(), wave1.targets.end(),
                                       [&](const TargetWindow& e) { return e.hwnd == w2.hwnd; });
        if (!seenInWave1) {
            wave2New.push_back(std::move(w2));
        }
    }

    if (!wave2New.empty()) {
        Wh_Log(L"[Panic] Wave 2 discovered %zu newly-surfaced taskbar window(s)",
               wave2New.size());
        for (const auto& t : wave2New) {
            if (g_stopping.load()) {
                return;
            }
            if (!cfg.forceCloseAll && cfg.protectUnsavedWork &&
                (HasUnsavedOrBlockingWork(t.hwnd) || !t.blockReason.empty())) {
                Wh_Log(L"[Wave2] Sparing '%s' (pid=%lu, title=\"%s\") due to unsaved/modal prompt",
                       t.exe.c_str(), t.pid, t.title.c_str());
                wave2.sparedPids.insert(t.pid);
                continue;
            }
            RequestGracefulWindowClose(t, anyAccessDenied);
        }
        int wave2WaitMs = std::clamp(cfg.graceTimeoutMs / 2, 250, 1500);
        PollTargetsAndProcessesUntilSettled(wave2New, wave2WaitMs);
    }

    // Combine Wave 1 and newly-surfaced Wave 2 targets
    std::vector<TargetWindow> combined = std::move(wave1.targets);
    for (auto& w2 : wave2New) {
        combined.push_back(std::move(w2));
    }

    // Collect PIDs of all spared windows before any TerminateProcess so a second
    // non-spared window in the same process never kills a spared window's PID.
    std::unordered_set<DWORD> sparedPids = std::move(wave1.sparedPids);
    sparedPids.insert(wave2.sparedPids.begin(), wave2.sparedPids.end());

    std::vector<HWND> sparedHwnds;
    auto addSparedHwnd = [&](HWND h) {
        if (h && std::find(sparedHwnds.begin(), sparedHwnds.end(), h) == sparedHwnds.end()) {
            sparedHwnds.push_back(h);
        }
    };
    if (!cfg.forceCloseAll && cfg.protectUnsavedWork) {
        for (HWND h : wave1.sparedHwnds) {
            addSparedHwnd(h);
        }
        for (HWND h : wave2.sparedHwnds) {
            addSparedHwnd(h);
        }
        for (const auto& t : combined) {
            if (!IsTargetWindowStillOpen(t.hwnd)) {
                continue;
            }
            std::wstring postReason = QueryWindowShutdownBlockReason(t.hwnd);
            if (HasUnsavedOrBlockingWork(t.hwnd) || !postReason.empty()) {
                sparedPids.insert(t.pid);
                addSparedHwnd(t.hwnd);
            }
        }
    }

    size_t closedGracefully = 0;
    size_t forceTerminated = 0;
    size_t stillOpenCount = 0;

    bool effectiveForceTerminate = cfg.forceTerminate || cfg.forceCloseAll;
    bool includeInstallers = !cfg.forceCloseAll;
    bool updateActive = cfg.forceCloseAll
                            ? IsUpdateOrInstallInProgress(false)
                            : (cfg.respectUpdatesAndInstallers && IsUpdateOrInstallInProgress(true));
    if (effectiveForceTerminate && updateActive) {
        if (cfg.forceCloseAll) {
            Wh_Log(L"[Panic] Active Windows Update detected; skipping forceCloseAll termination");
            ShowToastNotification(
                ToastLevel::Warning,
                L"Enhanced Alt+F4: Windows Update Active",
                L"Force close was skipped while Windows Update servicing is running.");
        } else {
            Wh_Log(L"[Panic] Active Windows Update or installer detected; skipping forceTerminate");
            ShowToastNotification(
                ToastLevel::Warning,
                L"Enhanced Alt+F4: Update/Installer Active",
                L"Force terminate was skipped while a Windows Update or installer is running.");
        }
    }

    std::unordered_set<DWORD> terminatedPids;
    for (const auto& t : combined) {
        if (g_stopping.load()) {
            return;
        }
        if (!IsTargetWindowStillOpen(t.hwnd)) {
            ++closedGracefully;
            continue;
        }

        if (!cfg.forceCloseAll && sparedPids.find(t.pid) != sparedPids.end()) {
            Wh_Log(L"[Panic] Sparing '%s' (hwnd=0x%p, pid=%lu) due to unsaved-work PID protection",
                   t.exe.c_str(), t.hwnd, t.pid);
            ++stillOpenCount;
            continue;
        }

        if (effectiveForceTerminate && !updateActive && !t.neverTerminate) {
            if (terminatedPids.find(t.pid) == terminatedPids.end()) {
                HANDLE hProc = OpenProcess(PROCESS_TERMINATE | SYNCHRONIZE, FALSE, t.pid);
                if (hProc) {
                    if (WaitForSingleObject(hProc, 0) == WAIT_TIMEOUT && TerminateProcess(hProc, 1)) {
                        WaitForSingleObject(hProc, 300);
                        Wh_Log(L"[Panic] Force-terminated '%s' (pid=%lu, title=\"%s\")",
                               t.exe.c_str(), t.pid, t.title.c_str());
                        terminatedPids.insert(t.pid);
                        ++forceTerminated;
                        CloseHandle(hProc);
                        continue;
                    }
                    CloseHandle(hProc);
                } else {
                    DWORD err = GetLastError();
                    if (err == ERROR_ACCESS_DENIED) {
                        anyAccessDenied = true;
                    }
                    Wh_Log(L"[Panic] OpenProcess(PROCESS_TERMINATE) failed for '%s' (pid=%lu, err=%lu)",
                           t.exe.c_str(), t.pid, err);
                }
            } else {
                ++forceTerminated;
                continue;
            }
        }

        ++stillOpenCount;
        Wh_Log(L"[Panic] Window still open after grace period: '%s' (hwnd=0x%p, pid=%lu, title=\"%s\")",
               t.exe.c_str(), t.hwnd, t.pid, t.title.c_str());
    }

    if (anyAccessDenied) {
        ShowToastNotification(
            ToastLevel::Warning,
            L"Enhanced Alt+F4: Elevated App Skipped",
            L"One or more elevated (Admin) windows could not be closed.");
    }

    ULONGLONG elapsedMs = GetTickCount64() - panicStartTick;
    Wh_Log(L"[Panic] Summary (%s, %llums): total=%zu, closedGracefully=%zu, forceTerminated=%zu, remainingOpen=%zu",
           sourceLabel, elapsedMs, combined.size(), closedGracefully, forceTerminated, stillOpenCount);

    if (cfg.waitAndFinishWhenBusy && (updateActive || !sparedHwnds.empty())) {
        WaitForBusyInstallOrSaveAndFinish(sparedHwnds, updateActive, includeInstallers, cfg.showShutdownDialog);
        return;
    }

    if (cfg.showShutdownDialog && !g_stopping.load()) {
        ShowNativeShutdownDialog();
    }
}

DWORD WINAPI WorkerThreadProc(LPVOID) {
    HANDLE waitHandles[3] = {g_stopEvent, g_holdTimer, g_panicEvent};
    while (!g_stopping.load()) {
        DWORD res = WaitForMultipleObjects(3, waitHandles, FALSE, INFINITE);
        if (res == WAIT_OBJECT_0 || g_stopping.load()) {
            break;
        }
        if (res == WAIT_OBJECT_0 + 1) {
            bool shouldFire = false;
            {
                std::lock_guard<std::mutex> lock(g_triggerMutex);
                ULONGLONG now = GetTickCount64();
                if (g_holdArmed && g_f4Down && !g_panicInProgress.load() &&
                    now >= g_cooldownUntilTick && IsAltOnlyPressed()) {
                    g_holdArmed = false;
                    g_tapTimestamps.clear();
                    shouldFire = true;
                } else {
                    g_holdArmed = false;
                }
            }
            if (shouldFire) {
                g_panicInProgress.store(true);
                try {
                    ExecutePanicClose(L"Hold");
                } catch (...) {
                    Wh_Log(L"Unhandled exception in ExecutePanicClose (Hold)");
                }
                {
                    std::lock_guard<std::mutex> lock(g_triggerMutex);
                    g_cooldownUntilTick = GetTickCount64() + kCooldownMs;
                }
                g_panicInProgress.store(false);
            }
        } else if (res == WAIT_OBJECT_0 + 2) {
            bool shouldFire = !g_panicInProgress.load();
            if (shouldFire) {
                g_panicInProgress.store(true);
                try {
                    ExecutePanicClose(L"Multi-Tap");
                } catch (...) {
                    Wh_Log(L"Unhandled exception in ExecutePanicClose (Multi-Tap)");
                }
                {
                    std::lock_guard<std::mutex> lock(g_triggerMutex);
                    g_cooldownUntilTick = GetTickCount64() + kCooldownMs;
                }
                g_panicInProgress.store(false);
            }
        }
    }
    return 0;
}

DWORD WINAPI HookThreadProc(LPVOID) {
    g_keyboardHook = SetWindowsHookExW(WH_KEYBOARD_LL, LowLevelKeyboardProc, nullptr, 0);
    if (!g_keyboardHook) {
        Wh_Log(L"SetWindowsHookExW(WH_KEYBOARD_LL) failed: %lu", GetLastError());
        g_hookInitOk.store(false);
        if (g_hookInitEvent) {
            SetEvent(g_hookInitEvent);
        }
        return 1;
    }

    g_hookInitOk.store(true);
    if (g_hookInitEvent) {
        SetEvent(g_hookInitEvent);
    }

    MSG msg;
    while (GetMessageW(&msg, nullptr, 0, 0) > 0) {
        TranslateMessage(&msg);
        DispatchMessageW(&msg);
    }

    if (g_keyboardHook) {
        UnhookWindowsHookEx(g_keyboardHook);
        g_keyboardHook = nullptr;
    }
    return 0;
}

} // namespace

void WhTool_ModUninit();

BOOL WhTool_ModInit() {
    g_selfPid = GetCurrentProcessId();
    ProcessIdToSessionId(g_selfPid, &g_currentSessionId);
    g_stopping.store(false);
    g_panicInProgress.store(false);
    g_deferredWaitActive.store(false);
    g_hookInitOk.store(false);

    LoadSettings();

    g_stopEvent = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    g_holdTimer = CreateWaitableTimerW(nullptr, FALSE, nullptr);
    g_panicEvent = CreateEventW(nullptr, FALSE, FALSE, nullptr);
    g_cancelWaitEvent = CreateEventW(nullptr, FALSE, FALSE, nullptr);
    g_hookInitEvent = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    if (!g_stopEvent || !g_holdTimer || !g_panicEvent || !g_cancelWaitEvent || !g_hookInitEvent) {
        Wh_Log(L"Event/Timer creation failed");
        WhTool_ModUninit();
        return FALSE;
    }

    g_toastThread = CreateThread(nullptr, 0, ToastThreadProc, nullptr, 0, &g_toastThreadId);
    g_workerThread = CreateThread(nullptr, 0, WorkerThreadProc, nullptr, 0, nullptr);
    g_hookThread = CreateThread(nullptr, 0, HookThreadProc, nullptr, 0, &g_hookThreadId);
    if (!g_workerThread || !g_hookThread) {
        Wh_Log(L"CreateThread failed (err=%lu)", GetLastError());
        WhTool_ModUninit();
        return FALSE;
    }

    if (WaitForSingleObject(g_hookInitEvent, 3000) != WAIT_OBJECT_0 || !g_hookInitOk.load()) {
        Wh_Log(L"Keyboard hook initialization failed; aborting mod startup");
        WhTool_ModUninit();
        return FALSE;
    }

    Wh_Log(L"[Init] Enhanced Alt+F4 v1.2026.0812 active (pid=%lu, session=%lu, hookTid=%lu)",
           g_selfPid, g_currentSessionId, g_hookThreadId);
    return TRUE;
}

void WhTool_ModSettingsChanged() {
    LoadSettings();
}

void WhTool_ModUninit() {
    g_stopping.store(true);
    {
        std::lock_guard<std::mutex> lock(g_triggerMutex);
        CancelHoldLocked();
        g_tapTimestamps.clear();
    }
    if (g_stopEvent) {
        SetEvent(g_stopEvent);
    }
    if (g_hookThreadId != 0) {
        PostThreadMessageW(g_hookThreadId, WM_QUIT, 0, 0);
    }
    if (g_toastThreadId != 0) {
        PostThreadMessageW(g_toastThreadId, WM_QUIT, 0, 0);
    }
    if (g_hookThread) {
        WaitForSingleObject(g_hookThread, 3000);
        CloseHandle(g_hookThread);
        g_hookThread = nullptr;
    }
    if (g_workerThread) {
        WaitForSingleObject(g_workerThread, 3000);
        CloseHandle(g_workerThread);
        g_workerThread = nullptr;
    }
    if (g_toastThread) {
        WaitForSingleObject(g_toastThread, 1500);
        CloseHandle(g_toastThread);
        g_toastThread = nullptr;
    }
    if (g_hookInitEvent) {
        CloseHandle(g_hookInitEvent);
        g_hookInitEvent = nullptr;
    }
    if (g_stopEvent) {
        CloseHandle(g_stopEvent);
        g_stopEvent = nullptr;
    }
    if (g_holdTimer) {
        CloseHandle(g_holdTimer);
        g_holdTimer = nullptr;
    }
    if (g_panicEvent) {
        CloseHandle(g_panicEvent);
        g_panicEvent = nullptr;
    }
    if (g_cancelWaitEvent) {
        CloseHandle(g_cancelWaitEvent);
        g_cancelWaitEvent = nullptr;
    }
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

    WCHAR commandLine[MAX_PATH + 2 +
                      (sizeof(L" -tool-mod \"" WH_MOD_ID "\"") / sizeof(WCHAR)) -
                      1];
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
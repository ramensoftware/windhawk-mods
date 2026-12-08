// ==WindhawkMod==
// @id              modern-copy-dialog
// @name            MCD | Modern Copy Dialog for Windows 11
// @description     Replaces the stock Windows 11 File Copy Dialog UI at 90 FPS with Liquid Glass themes, Monitor Edge RGB Glow, a unified multi-job Queue, full Replace/Skip/Conflict modal UI, 11 animated progress bars, and completion notifications.
// @version         1.1.0
// @author          darkostepbro
// @github          https://github.com/darkostepbro
// @license         GPL-3.0
// @architecture    x86-64
// @include         explorer.exe
// @compilerOptions -lgdi32 -luser32 -lgdiplus -ld2d1 -ldwrite -lole32 -loleaut32 -lshell32
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# MCD | Modern Copy Dialog for Windows 11

Modernizes the Windows 11 File Explorer transfer dialog (`OperationStatusWindow`) with
a **90 FPS** rendering pipeline (`GDI+` + `Direct2D` + `DirectWrite`) and calibrated
frosted glass optics while preserving **100% of Windows' native file operation functionality** underneath.

## Themes & Visual Updates

### 1. Windows Glass (Dark)
Liquid Glass translucent dark frost with sharp background texture, curved edge refraction and RGB dispersion, diagonal reflection sheen, Fresnel rim bevel, custom `0-100%` transparency, and live backdrop blur sync.

![Windows Glass Dark](https://raw.githubusercontent.com/darkostepbro/Windhawk-mods/main/MCD/assets/smooth-glass-dark.png)

### 2. Windows Glass (Light)
Liquid Glass translucent light frost with curved perimeter lens refraction, Fresnel highlights, adaptive contrast over dark backgrounds, custom `0-100%` transparency, and live backdrop blur sync.

![Windows Glass Light](https://raw.githubusercontent.com/darkostepbro/Windhawk-mods/main/MCD/assets/smooth-glass-light.png)

### 3. Legacy
Deep obsidian matte window (`#14161B`) with crisp Fluent hierarchy and high-contrast ink.

![Legacy](https://raw.githubusercontent.com/darkostepbro/Windhawk-mods/main/MCD/assets/legacy.png)

### 4. Bright
Clean light Acrylic window with bright daytime legibility and sharp contrast.

![Bright](https://raw.githubusercontent.com/darkostepbro/Windhawk-mods/main/MCD/assets/bright.png)

### 5. Liquid bar Smooth RGB
Prismatic RGB border progress wrapping counter-clockwise from top-center with a 10% soft outer glow and a smooth looping aurora center pill.

![Liquid bar Smooth RGB](https://raw.githubusercontent.com/darkostepbro/Windhawk-mods/main/MCD/assets/liquid-bar-rgb.png)

## 11 Continuous Loading Bars (`0% -> 100%`)
1. **Classic bar**: Smooth horizontal gradient with soft head glow.
2. **Shiny**: Ultra-slim recessed capsule with luminous fill and 4-point tip flare.
3. **Liquid bar Smooth RGB**: Prismatic RGB outer window border progress (`0% -> 100%`) with 10% soft outer glow and a looping aurora center pill.
4. **Green Flash**: Pitch-black pill track with neon emerald fill, inline `%` lightning badge, and `~ETA`.
5. **Fun - Galaxy**: Cosmic matrix with twinkling stars and drifting motes.
6. **Fun - Singularity**: Gravitational distortion field and bright horizon core.
7. **Fun - Aurora**: Sweeping cyan-emerald aurora curtains across dot columns.
8. **Fun - Starfall**: Violet cosmic gradient with diagonally falling meteors.
9. **Fun - Pixel Comet**: Blue-teal icy streak trails with glinting pixels.
10. **Fun - Supernova**: Vibrant magenta shockwave rings and radial starburst flare.
11. **Fun - Eureka**: Deep electric ocean matrix with rising bubbles and effervescent crest.

## Key Features & Native Preservations
- **Instant Suppression (0ms Intercept):** Hooks `ShowWindow` and `SetWindowPos` with off-screen parking so stock Windows copy and conflict dialogs do not flash on screen (including Windows 11 Build `26300`), while keeping DirectUI + UI Automation live.
- **Unified Multi-Job Queue UI:** Automatically combines 2 or more concurrent copy/move jobs into a single **Queue** window with per-row route labels, selected progress bar themes, Pause/Resume (`||`), Cancel (`x`), and clickable per-job conflict switching.
- **Full Conflict, Delete & Modal Resolution UI:** Handles single and multi-job `Replace` / `Skip` / `Retry` / `Let me decide` prompts inline AND intercepts the owned `#32770` `"Which files do you want to keep?"` dialog into the MCD UI (global checkboxes, scrollable file rows, skip same date and size, `Continue` / `Cancel`), identified strictly by window owner and UIA AutomationIds (language-independent) with safe native fallback for unmapped or elevated prompts.
- **Monitor Edge RGB Glow:** Optional soft 30% transparent flowing RGB ambient glow along monitor edges while transfers are active (independent of transfer progress, toggleable in Settings).
- **Live Backdrop Blur Sync:** Automatically refreshes Liquid Glass backdrops when switching applications or showing the Desktop using scoped single-event WinEvent hooks and throttled recapture.
- **Desktop & Windows Completion Notifications:** Optional minimalist **MCD Notification** desktop pill (`Operation is complete!`) with configurable screen position (6 slots) and hover-slide `x` close button, plus optional mutually-exclusive **Windows Default Notification** system alerts (uses a single fixed tray icon `uID 5001`) triggered per completed job.
- **Minimize vs Cancel Separation:** Top-right **Minimize (`-`)** minimizes the dialog to the Windows Taskbar while copying continues with live `ITaskbarList3` progress and the custom MCD taskbar icon. **Cancel** opens an `"Are you sure you want to cancel?"` overlay (`Yes` / `No`, defaulting safely to `No`) and displays `"Canceling..."` until Windows stops the job cleanly.
- **Safe Completion & Auto-Close:** Waits until Windows finishes the operation, transitions cleanly to `Process Complete!`, drops `Always on Top`, and closes automatically after your configured delay (or waits for Exit `x` when Auto-Close is disabled).

## Comparison With Similar Mods
- **file-operation-styler** restyles the stock `OperationStatusWindow` in place (circular progress indicator, glass/acrylic effects, and speed graph) while leaving prompts to the native dialog.
- **copy-progress-styles** focuses on styling the stock progress bar itself.
- **MCD** uses a standalone layered-overlay architecture (`GDI+` + `Direct2D` + `DirectWrite` via `UpdateLayeredWindow`) to provide a unified custom card, Queue manager for multiple active transfers, full conflict/modal UI replacement, Liquid Glass optics with live backdrop sync, Monitor Edge RGB Glow, inline cancel confirmation, and custom desktop notifications.

## Credits
Created & maintained by **[darkostepbro](https://github.com/darkostepbro)** (`github.com/darkostepbro`).
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- theme: "windowsGlassDark"
  $name: "Dialog Theme"
  $description: "Choose the visual theme for MCD | Modern Copy Dialog."
  $options:
    - "windowsGlassLight": "1. Windows Glass (Light)"
    - "windowsGlassDark": "2. Windows Glass (Dark)"
    - "legacy": "3. Legacy"
    - "bright": "4. Bright"
- progressBarTheme: "greenFlash"
  $name: "Loading Bar Theme (1-11)"
  $description: "Select the continuous 0% to 100% progress bar animation style."
  $options:
    - "classic": "1. Classic bar"
    - "shiny": "2. Shiny"
    - "liquid RGB": "3. Liquid bar Smooth RGB"
    - "greenFlash": "4. Green Flash"
    - "galaxy": "5. Fun - Galaxy"
    - "singularity": "6. Fun - Singularity"
    - "aurora": "7. Fun - Aurora"
    - "starfall": "8. Fun - Starfall"
    - "pixelComet": "9. Fun - Pixel Comet"
    - "supernova": "10. Fun - Supernova"
    - "eureka": "11. Fun - Eureka"
- transparentBackground: 40
  $name: "Glass Transparency (%)"
  $description: "Custom backdrop transparency percentage (0 to 100, default 40) for Windows Glass and Bright themes."
- customFont: "Google Sans"
  $name: "Custom Font Family"
  $description: "Preferred installed UI font (falls back cleanly to Segoe UI Variable / Segoe UI)."
- defaultExpanded: false
  $name: 'Expand "More Details" Automatically'
  $description: "Automatically expand throughput speed history and volume details when a copy starts."
- allowDragMove: true
  $name: "Allow Drag Move"
  $description: "Allow smoothly dragging the dialog header across the desktop."
- enableAnimations: true
  $name: "Enable 90 FPS Polish Animations"
  $description: "Smooth spring open/restore, 90 FPS progress interpolation, and particle effects."
- monitorEdgeGlow: true
  $name: "Monitor Edge RGB Glow"
  $description: "Display a soft 30% transparent flowing RGB ambient glow along monitor edges while transfers are active (independent of transfer progress)."
- autoCloseOnComplete: true
  $name: "Auto-Close When Complete"
  $description: "Automatically close the overlay after showing 'Process Complete!' (disable to keep it open until you click Close)."
- autoCloseDelaySec: 2
  $name: "Auto-Close Delay (seconds)"
  $description: "Seconds to display 'Process Complete!' before closing automatically (1 to 10)."
- mcdNotification: true
  $name: "MCD Notification"
  $description: "Show a minimalist 'Operation is complete!' pill on the desktop when each job finishes."
- mcdNotificationPos: "middleTop"
  $name: "MCD Notification Position"
  $description: "Choose where the MCD completion pill appears on screen."
  $options:
    - "leftTop": "Left Top"
    - "middleTop": "Middle Top"
    - "rightTop": "Right Top"
    - "leftBottom": "Left Bottom"
    - "middleBottom": "Middle Bottom"
    - "rightBottom": "Right Bottom"
- windowsNotification: false
  $name: "Windows Default Notification"
  $description: "Send a native Windows system notification when each operation completes. Enabling this automatically disables MCD Notification to avoid duplicate alerts."
*/
// ==/WindhawkModSettings==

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
#include <cwctype>
#include <map>
#include <memory>
#include <mutex>
#include <set>
#include <string>
#include <vector>

using std::max;
using std::min;

#include <windows.h>
#include <windowsx.h>
#include <shellapi.h>
#include <d2d1.h>
#include <dwrite.h>
#include <gdiplus.h>
#include <shobjidl.h>
#include <uiautomation.h>
#include <windhawk_utils.h>

#ifndef CREATE_WAITABLE_TIMER_HIGH_RESOLUTION
#define CREATE_WAITABLE_TIMER_HIGH_RESOLUTION 0x00000002
#endif

namespace {

static constexpr float kPi = 3.14159265358979323846f;

float EaseOutCubic(float t) {
    if (t <= 0.0f) return 0.0f;
    if (t >= 1.0f) return 1.0f;
    float inv = 1.0f - t;
    return 1.0f - inv * inv * inv;
}

static constexpr UINT kMsgForceExit = WM_APP + 101;
static constexpr UINT kMsgSettingsReload = WM_APP + 102;
static constexpr UINT kMsgNativeDestroyed = WM_APP + 103;
static constexpr UINT kMsgTelemetryReady = WM_APP + 104;
static constexpr UINT kMsgAttachNow = WM_APP + 105;
static constexpr UINT kMsgBackdropDirty = WM_APP + 106;
static constexpr PROPERTYID kUiaClassNamePropId = 30012;
static constexpr PROPERTYID kUiaHelpTextPropId = 30013;
static constexpr PROPERTYID kUiaValueValuePropId = 30045;

// Explicit GUIDs prevent MinGW-w64 -luuid link mismatches across SDK revisions.
static const GUID kCLSID_CUIAutomation = {
    0xff48dba4, 0x60ef, 0x4201, {0xaa, 0x87, 0x54, 0x10, 0x3e, 0xef, 0x59, 0x4e}};
static const GUID kIID_IUIAutomation = {
    0x30cbe57d, 0xd9d0, 0x452a, {0xab, 0x13, 0x7a, 0xc5, 0xac, 0x48, 0x25, 0xee}};
static const GUID kIID_IUIAutomationInvokePattern = {
    0xfb377fbe, 0x8ea6, 0x46d5, {0x9c, 0x73, 0x64, 0x99, 0x64, 0x2d, 0x30, 0x59}};
static const GUID kIID_IUIAutomationRangeValuePattern = {
    0x59213f4f, 0x7346, 0x49e5, {0xb1, 0x20, 0x80, 0x55, 0x59, 0x87, 0xa1, 0x48}};
static const GUID kIID_IUIAutomationTogglePattern = {
    0x94cf8058, 0x9b8d, 0x4ab9, {0x8b, 0xfd, 0x4c, 0xd0, 0xa3, 0x3c, 0x8c, 0x70}};
static const GUID kIID_IUIAutomationLegacyIAccessiblePattern = {
    0x828055ad, 0x355b, 0x4435, {0x86, 0xd5, 0x3b, 0x51, 0xc1, 0x4a, 0x9b, 0x1b}};
static const GUID kCLSID_TaskbarList = {
    0x56fdf344, 0xfd6d, 0x11d0, {0x95, 0x8a, 0x00, 0x60, 0x97, 0xc9, 0xa0, 0x90}};
static const GUID kIID_ITaskbarList3 = {
    0xea1afb91, 0x9e28, 0x4b86, {0x90, 0xe9, 0x9e, 0x9f, 0x8a, 0x5e, 0xef, 0xaf}};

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

    void Reset() {
        if (m_ptr) {
            m_ptr->Release();
            m_ptr = nullptr;
        }
    }

    T** Put() {
        Reset();
        return &m_ptr;
    }

    T* Get() const { return m_ptr; }
    T* operator->() const { return m_ptr; }
    explicit operator bool() const { return m_ptr != nullptr; }

private:
    T* m_ptr = nullptr;
};

enum class DialogTheme {
    WindowsGlassLight = 0,
    WindowsGlassDark = 1,
    Legacy = 2,
    Bright = 3,
};

enum class NotificationPos {
    LeftTop = 0,
    MiddleTop = 1,
    RightTop = 2,
    LeftBottom = 3,
    MiddleBottom = 4,
    RightBottom = 5,
};

enum class BarTheme {
    Classic = 0,
    Shiny = 1,
    Liquid = 2,
    GreenFlash = 3,
    Galaxy = 4,
    Singularity = 5,
    Aurora = 6,
    Starfall = 7,
    PixelComet = 8,
    Supernova = 9,
    Eureka = 10,
};

struct ModSettings {
    DialogTheme theme = DialogTheme::WindowsGlassDark;
    BarTheme barTheme = BarTheme::GreenFlash;
    int transparentPercent = 40;
    std::wstring customFont = L"Google Sans";
    bool defaultExpanded = false;
    bool allowDragMove = true;
    bool enableAnimations = true;
    bool monitorEdgeGlow = true;
    bool autoCloseOnComplete = true;
    int autoCloseDelaySec = 2;
    bool mcdNotification = true;
    NotificationPos mcdNotificationPos = NotificationPos::MiddleTop;
    bool windowsNotification = false;
};

enum class ConflictKind {
    None = 0,
    ReplaceOrSkip,
    FileInUseOrError,
    NativeComplexFallback,
};

struct JobTelemetry {
    uint64_t jobId = 0;
    uint64_t rawJobId = 0;
    bool isPaused = false;
    bool isCalculating = false;
    bool isInterrupted = false;
    ConflictKind conflictKind = ConflictKind::None;

    float progress = 0.0f;
    float speedMBs = 0.0f;
    std::wstring titleText = L"Copying items";
    std::wstring srcFolder = L"Source";
    std::wstring dstFolder = L"Destination";
    std::wstring srcDrive;
    std::wstring dstDrive;
    int totalItems = 0;
    std::wstring currentFile = L"Preparing files...";
    std::wstring etaText = L"Calculating...";
    std::wstring itemsSummary = L"Checking items...";
    std::wstring conflictDesc;
    std::wstring conflictBtnPrimary;
    std::wstring conflictBtnSecondary;
    bool hasPrimaryBtn = false;
    bool hasSecondaryBtn = false;
    bool hasRetryBtn = false;
    bool hasDecideBtn = false;
};

struct ConflictFileRow {
    int index = 0;
    std::wstring fileName;
    std::wstring srcMeta;
    std::wstring dstMeta;
    bool srcChecked = false;
    bool dstChecked = false;
};

struct ConflictModalTelemetry {
    bool active = false;
    HWND modalHwnd = nullptr;
    std::wstring windowTitle;
    std::wstring headerTitle = L"Which files do you want to keep?";
    std::wstring headerSubtitle;
    std::wstring srcLabel = L"Files from Source";
    std::wstring dstLabel = L"Files already in Destination";
    bool globalSrcChecked = false;
    bool globalDstChecked = false;
    std::wstring skipSameLabel;
    bool skipSameChecked = false;
    bool hasSkipSame = false;
    bool continueEnabled = false;
    std::vector<ConflictFileRow> rows;
};

struct NativeTelemetry {
    bool nativeAlive = true;
    bool isPaused = false;
    bool isCalculating = false;
    bool isInterrupted = false;
    ConflictKind conflictKind = ConflictKind::None;

    float progress = 0.0f;
    float speedMBs = 0.0f;
    std::wstring titleText = L"Copying items";
    std::wstring srcFolder = L"Source";
    std::wstring dstFolder = L"Destination";
    std::wstring srcDrive;
    std::wstring dstDrive;
    int totalItems = 0;
    std::wstring currentFile = L"Preparing files...";
    std::wstring etaText = L"Calculating...";
    std::wstring itemsSummary = L"Checking items...";
    std::wstring conflictDesc;
    std::wstring conflictBtnPrimary;
    std::wstring conflictBtnSecondary;
    bool hasPrimaryBtn = false;
    bool hasSecondaryBtn = false;
    bool hasRetryBtn = false;
    bool hasDecideBtn = false;
    std::vector<JobTelemetry> jobs;
    ConflictModalTelemetry modal;
};

float ClampF(float v, float lo, float hi) {
    return v < lo ? lo : (v > hi ? hi : v);
}

std::wstring TrimW(const std::wstring& s) {
    size_t a = s.find_first_not_of(L" \t\r\n");
    if (a == std::wstring::npos) return L"";
    size_t b = s.find_last_not_of(L" \t\r\n");
    return s.substr(a, b - a + 1);
}

std::wstring ToLowerW(const std::wstring& s) {
    std::wstring r = s;
    for (wchar_t& c : r) {
        c = static_cast<wchar_t>(towlower(c));
    }
    return r;
}

std::wstring ResolveDriveDisplayName(const std::wstring& pathOrName) {
    wchar_t drv = L'\0';
    for (size_t i = 0; i + 1 < pathOrName.size(); ++i) {
        wchar_t c = pathOrName[i];
        if (((c >= L'A' && c <= L'Z') || (c >= L'a' && c <= L'z')) && pathOrName[i + 1] == L':') {
            bool okStart = (i == 0 || !iswalnum(pathOrName[i - 1]));
            bool okEnd = (i + 2 >= pathOrName.size() || pathOrName[i + 2] == L'\\' ||
                          pathOrName[i + 2] == L'/' || pathOrName[i + 2] == L')' || iswspace(pathOrName[i + 2]));
            if (okStart && okEnd) {
                drv = static_cast<wchar_t>(towupper(c));
                break;
            }
        }
    }
    if (drv == L'\0') return pathOrName;

    static std::mutex s_driveCacheMu;
    static std::map<wchar_t, std::wstring> s_driveCache;
    {
        std::lock_guard<std::mutex> lk(s_driveCacheMu);
        auto it = s_driveCache.find(drv);
        if (it != s_driveCache.end()) return it->second;
    }

    wchar_t root[4] = {drv, L':', L'\\', L'\0'};
    wchar_t vol[128] = {};
    std::wstring label = (GetVolumeInformationW(root, vol, 128, nullptr, nullptr, nullptr, nullptr, 0) && vol[0] != L'\0')
        ? (std::wstring(vol) + L" (" + std::wstring(1, drv) + L":)")
        : (std::wstring(L"Local Disk (") + std::wstring(1, drv) + L":)");

    std::lock_guard<std::mutex> lk(s_driveCacheMu);
    s_driveCache[drv] = label;
    return label;
}

int ParseLeadingItemCount(const std::wstring& s) {
    size_t i = 0;
    while (i < s.size() && !iswdigit(s[i])) ++i;
    if (i >= s.size()) return 0;
    int val = 0;
    while (i < s.size()) {
        wchar_t c = s[i];
        if (iswdigit(c)) {
            val = val * 10 + (c - L'0');
        } else if ((c == L'.' || c == L',') && i + 3 < s.size() &&
                   iswdigit(s[i + 1]) && iswdigit(s[i + 2]) && iswdigit(s[i + 3])) {
            // Skip thousands separator (e.g. 1.208 -> 1208)
        } else {
            break;
        }
        ++i;
    }
    return val;
}

ModSettings g_settings;
std::mutex g_settingsMutex;
std::atomic<bool> g_unloading{false};

class DialogOverlay;

struct SharedNativeBridge;

struct SessionRecord {
    HWND nativeHwnd = nullptr;
    std::atomic<HWND> overlayHwnd{nullptr};
    std::atomic<LONG_PTR> origExStyle{0};
    std::atomic<bool> exStyleSaved{false};
    std::atomic<bool> revealedForConflict{false};
    int slotIndex = 0;
};

struct ActiveNativeSource {
    std::shared_ptr<SessionRecord> rec;
    std::shared_ptr<SharedNativeBridge> bridge;
    HANDLE workerThread = nullptr;
    std::vector<JobTelemetry> jobs;
    NativeTelemetry latestSnap;
    bool alive = true;

    ~ActiveNativeSource() {
        if (workerThread) {
            CloseHandle(workerThread);
            workerThread = nullptr;
        }
    }
};

std::mutex g_sessionsMutex;
std::map<HWND, std::shared_ptr<SessionRecord>> g_sessions;
std::map<HWND, std::shared_ptr<SessionRecord>> g_activeOverlays;
std::vector<HWND> g_activeToasts;
std::map<HWND, LONG_PTR> g_preSavedExStyles;
std::map<HWND, POINT> g_preSavedPositions;
std::set<HWND> g_ignoredModalHwnds;
std::mutex g_balloonMutex;
std::vector<HANDLE> g_overlayThreads;
std::vector<HANDLE> g_workerThreads;
std::map<HWND, std::shared_ptr<ActiveNativeSource>> g_nativeSources;
std::vector<HWND> g_pendingAttachQueue;
HWND g_masterOverlayHwnd = nullptr;
bool g_masterAcceptingJobs = false;
bool g_masterSpawning = false;
std::atomic<int> g_globalCompletedNotifs{0};
std::atomic<int> g_nextToastSlot{0};

using ShowWindow_t = decltype(&ShowWindow);
using SetWindowPos_t = decltype(&SetWindowPos);
using RegQueryValueExW_t = decltype(&RegQueryValueExW);
using RegGetValueW_t = decltype(&RegGetValueW);
ShowWindow_t g_origShowWindow = nullptr;
SetWindowPos_t g_origSetWindowPos = nullptr;
RegQueryValueExW_t g_origRegQueryValueExW = nullptr;
RegGetValueW_t g_origRegGetValueW = nullptr;
thread_local bool t_inOurSwp = false;

HANDLE g_watcherThread = nullptr;
HANDLE g_stopEvent = nullptr;
DWORD g_watcherTid = 0;
ATOM g_overlayClassAtom = 0;
ATOM g_toastClassAtom = 0;
ATOM g_edgeGlowClassAtom = 0;
HICON g_hIconBig = nullptr;
HICON g_hIconSmall = nullptr;
static const wchar_t kOverlayClassName[] = L"MCD_SmoothCopyDialog_Class";
static const wchar_t kToastClassName[] = L"MCD_CompletionToast_Class";
static const wchar_t kEdgeGlowClassName[] = L"MCD_EdgeGlowStrip_Class";

ModSettings GetSettingsSnapshot() {
    std::lock_guard<std::mutex> lock(g_settingsMutex);
    return g_settings;
}

void LoadSettings() {
    ModSettings next;

    PCWSTR themeStr = Wh_GetStringSetting(L"theme");
    if (themeStr) {
        if (wcscmp(themeStr, L"windowsGlassLight") == 0 || wcscmp(themeStr, L"smoothGlassLight") == 0) {
            next.theme = DialogTheme::WindowsGlassLight;
        } else if (wcscmp(themeStr, L"legacy") == 0) {
            next.theme = DialogTheme::Legacy;
        } else if (wcscmp(themeStr, L"bright") == 0) {
            next.theme = DialogTheme::Bright;
        } else {
            next.theme = DialogTheme::WindowsGlassDark;
        }
        Wh_FreeStringSetting(themeStr);
    }

    PCWSTR barStr = Wh_GetStringSetting(L"progressBarTheme");
    if (barStr) {
        if (wcscmp(barStr, L"classic") == 0) next.barTheme = BarTheme::Classic;
        else if (wcscmp(barStr, L"shiny") == 0) next.barTheme = BarTheme::Shiny;
        else if (wcscmp(barStr, L"liquid") == 0 || wcscmp(barStr, L"liquid RGB") == 0) next.barTheme = BarTheme::Liquid;
        else if (wcscmp(barStr, L"galaxy") == 0) next.barTheme = BarTheme::Galaxy;
        else if (wcscmp(barStr, L"singularity") == 0) next.barTheme = BarTheme::Singularity;
        else if (wcscmp(barStr, L"aurora") == 0) next.barTheme = BarTheme::Aurora;
        else if (wcscmp(barStr, L"starfall") == 0) next.barTheme = BarTheme::Starfall;
        else if (wcscmp(barStr, L"pixelComet") == 0) next.barTheme = BarTheme::PixelComet;
        else if (wcscmp(barStr, L"supernova") == 0) next.barTheme = BarTheme::Supernova;
        else if (wcscmp(barStr, L"eureka") == 0) next.barTheme = BarTheme::Eureka;
        else next.barTheme = BarTheme::GreenFlash;
        Wh_FreeStringSetting(barStr);
    }

    next.transparentPercent = (max)(0, (min)(100, Wh_GetIntSetting(L"transparentBackground")));

    PCWSTR fontStr = Wh_GetStringSetting(L"customFont");
    if (fontStr) {
        std::wstring clean = TrimW(fontStr);
        if (!clean.empty()) next.customFont = clean;
        Wh_FreeStringSetting(fontStr);
    }

    next.defaultExpanded = Wh_GetIntSetting(L"defaultExpanded") != 0;
    next.allowDragMove = Wh_GetIntSetting(L"allowDragMove") != 0;
    next.enableAnimations = Wh_GetIntSetting(L"enableAnimations") != 0;
    next.monitorEdgeGlow = Wh_GetIntSetting(L"monitorEdgeGlow") != 0;
    next.autoCloseOnComplete = Wh_GetIntSetting(L"autoCloseOnComplete") != 0;
    int acDelay = Wh_GetIntSetting(L"autoCloseDelaySec");
    if (acDelay < 1) acDelay = 1;
    if (acDelay > 10) acDelay = 10;
    next.autoCloseDelaySec = acDelay;

    next.windowsNotification = Wh_GetIntSetting(L"windowsNotification") != 0;
    next.mcdNotification = Wh_GetIntSetting(L"mcdNotification") != 0;
    if (next.windowsNotification) {
        next.mcdNotification = false;
    }
    PCWSTR posStr = Wh_GetStringSetting(L"mcdNotificationPos");
    if (posStr) {
        if (wcscmp(posStr, L"leftTop") == 0) next.mcdNotificationPos = NotificationPos::LeftTop;
        else if (wcscmp(posStr, L"rightTop") == 0) next.mcdNotificationPos = NotificationPos::RightTop;
        else if (wcscmp(posStr, L"leftBottom") == 0) next.mcdNotificationPos = NotificationPos::LeftBottom;
        else if (wcscmp(posStr, L"middleBottom") == 0) next.mcdNotificationPos = NotificationPos::MiddleBottom;
        else if (wcscmp(posStr, L"rightBottom") == 0) next.mcdNotificationPos = NotificationPos::RightBottom;
        else next.mcdNotificationPos = NotificationPos::MiddleTop;
        Wh_FreeStringSetting(posStr);
    }

    std::lock_guard<std::mutex> lock(g_settingsMutex);
    g_settings = std::move(next);
}

using PfnDwmSetWindowAttribute = HRESULT(WINAPI*)(HWND, DWORD, LPCVOID, DWORD);
using PfnDwmFlush = HRESULT(WINAPI*)();
using PfnSetWindowDisplayAffinity = BOOL(WINAPI*)(HWND, DWORD);

PfnDwmSetWindowAttribute ResolveDwmSetWindowAttribute() {
    HMODULE hDwm = GetModuleHandleW(L"dwmapi.dll");
    if (!hDwm) hDwm = LoadLibraryExW(L"dwmapi.dll", nullptr, LOAD_LIBRARY_SEARCH_SYSTEM32);
    if (!hDwm) return nullptr;
    return reinterpret_cast<PfnDwmSetWindowAttribute>(
        GetProcAddress(hDwm, "DwmSetWindowAttribute"));
}

PfnDwmFlush ResolveDwmFlush() {
    HMODULE hDwm = GetModuleHandleW(L"dwmapi.dll");
    if (!hDwm) hDwm = LoadLibraryExW(L"dwmapi.dll", nullptr, LOAD_LIBRARY_SEARCH_SYSTEM32);
    if (!hDwm) return nullptr;
    return reinterpret_cast<PfnDwmFlush>(GetProcAddress(hDwm, "DwmFlush"));
}

BOOL ApplyDisplayCaptureAffinity(HWND hwnd, bool excludeFromCapture) {
    if (!hwnd || !IsWindow(hwnd)) return FALSE;
    static PfnSetWindowDisplayAffinity s_fn = reinterpret_cast<PfnSetWindowDisplayAffinity>(
        GetProcAddress(GetModuleHandleW(L"user32.dll"), "SetWindowDisplayAffinity"));
    if (!s_fn) return FALSE;
    // WDA_EXCLUDEFROMCAPTURE = 0x11, WDA_NONE = 0x00
    return s_fn(hwnd, excludeFromCapture ? 0x00000011u : 0x00000000u);
}

BOOL CallOrigSetWindowPos(HWND hWnd, HWND hWndInsertAfter, int X, int Y, int cx, int cy, UINT uFlags) {
    struct SwpScope {
        bool prev;
        SwpScope() : prev(t_inOurSwp) { t_inOurSwp = true; }
        ~SwpScope() { t_inOurSwp = prev; }
    } scope;
    return g_origSetWindowPos
        ? g_origSetWindowPos(hWnd, hWndInsertAfter, X, Y, cx, cy, uFlags)
        : SetWindowPos(hWnd, hWndInsertAfter, X, Y, cx, cy, uFlags);
}

void ApplyNativeVisualSuppression(HWND hwnd) {
    if (!hwnd || !IsWindow(hwnd)) return;
    const bool sameThread = (GetWindowThreadProcessId(hwnd, nullptr) == GetCurrentThreadId());
    RECT curRc = {};
    bool haveRc = (GetWindowRect(hwnd, &curRc) != FALSE);
    if (haveRc && curRc.left > -20000 && curRc.top > -20000) {
        std::lock_guard<std::mutex> lk(g_sessionsMutex);
        if (g_preSavedPositions.find(hwnd) == g_preSavedPositions.end()) {
            g_preSavedPositions[hwnd] = POINT{curRc.left, curRc.top};
        }
    }

    LONG_PTR ex = GetWindowLongPtrW(hwnd, GWL_EXSTYLE);
    LONG_PTR masked = (ex & ~WS_EX_APPWINDOW) | WS_EX_LAYERED | WS_EX_TRANSPARENT | WS_EX_TOOLWINDOW;
    const bool styleChanged = (masked != ex);
    if (styleChanged) {
        SetWindowLongPtrW(hwnd, GWL_EXSTYLE, masked);
    }
    const bool needPark = !haveRc || (curRc.left > -20000 || curRc.top > -20000);
    if (styleChanged || needPark) {
        UINT swpFlags = SWP_NOSIZE | SWP_NOZORDER | SWP_NOACTIVATE |
                        (styleChanged ? SWP_FRAMECHANGED : 0u) |
                        (sameThread ? 0u : SWP_ASYNCWINDOWPOS);
        if (needPark) {
            CallOrigSetWindowPos(hwnd, nullptr, -32000, -32000, 0, 0, swpFlags);
        } else {
            CallOrigSetWindowPos(hwnd, nullptr, 0, 0, 0, 0, SWP_NOMOVE | swpFlags);
        }
    }
    SetLayeredWindowAttributes(hwnd, 0, 0, LWA_ALPHA);

    // Disable DWM backdrop/frame without cloaking (`DWMWA_CLOAK`), so DirectUI + UIA stay live
    // while off-screen parking prevents Win11 26300 DWM blank-box composition.
    if (auto pDwmSet = ResolveDwmSetWindowAttribute()) {
        DWORD noBackdrop = 1u; /* DWMSBT_NONE */
        pDwmSet(hwnd, 38 /* DWMWA_SYSTEMBACKDROP_TYPE */, &noBackdrop, sizeof(noBackdrop));
        DWORD ncrpDisabled = 1u; /* DWMNCRP_DISABLED */
        pDwmSet(hwnd, 2 /* DWMWA_NCRENDERING_POLICY */, &ncrpDisabled, sizeof(ncrpDisabled));
        BOOL disableTrans = TRUE;
        pDwmSet(hwnd, 3 /* DWMWA_TRANSITIONS_FORCEDISABLED */, &disableTrans, sizeof(disableTrans));
        DWORD noRound = 1u; /* DWMWCP_DONOTROUND */
        pDwmSet(hwnd, 33 /* DWMWA_WINDOW_CORNER_PREFERENCE */, &noRound, sizeof(noRound));
        DWORD noBorder = 0xFFFFFFFEu; /* DWMWA_COLOR_NONE */
        pDwmSet(hwnd, 34 /* DWMWA_BORDER_COLOR */, &noBorder, sizeof(noBorder));
    }
}

void RemoveNativeVisualSuppression(HWND hwnd, LONG_PTR origExStyle, bool hasOrigEx) {
    if (!hwnd || !IsWindow(hwnd)) return;
    const bool sameThread = (GetWindowThreadProcessId(hwnd, nullptr) == GetCurrentThreadId());
    if (sameThread) {
        SetWindowRgn(hwnd, nullptr, TRUE);
    }

    POINT origPos = {};
    bool hasOrigPos = false;
    {
        std::lock_guard<std::mutex> lk(g_sessionsMutex);
        auto itPos = g_preSavedPositions.find(hwnd);
        if (itPos != g_preSavedPositions.end()) {
            origPos = itPos->second;
            hasOrigPos = true;
            g_preSavedPositions.erase(itPos);
        }
    }

    if (auto pDwmSet = ResolveDwmSetWindowAttribute()) {
        DWORD autoBackdrop = 0u; /* DWMSBT_AUTO */
        pDwmSet(hwnd, 38 /* DWMWA_SYSTEMBACKDROP_TYPE */, &autoBackdrop, sizeof(autoBackdrop));
        DWORD ncrpDefault = 0u; /* DWMNCRP_USEWINDOWSTYLE */
        pDwmSet(hwnd, 2 /* DWMWA_NCRENDERING_POLICY */, &ncrpDefault, sizeof(ncrpDefault));
        DWORD defRound = 0u; /* DWMWCP_DEFAULT */
        pDwmSet(hwnd, 33 /* DWMWA_WINDOW_CORNER_PREFERENCE */, &defRound, sizeof(defRound));
        DWORD defBorder = 0xFFFFFFFFu; /* DWMWA_COLOR_DEFAULT */
        pDwmSet(hwnd, 34 /* DWMWA_BORDER_COLOR */, &defBorder, sizeof(defBorder));
        BOOL enableTrans = FALSE;
        pDwmSet(hwnd, 3 /* DWMWA_TRANSITIONS_FORCEDISABLED */, &enableTrans, sizeof(enableTrans));
    }

    if (hasOrigEx) {
        SetWindowLongPtrW(hwnd, GWL_EXSTYLE, origExStyle);
    } else {
        LONG_PTR cur = GetWindowLongPtrW(hwnd, GWL_EXSTYLE);
        SetWindowLongPtrW(hwnd, GWL_EXSTYLE, cur & ~(WS_EX_LAYERED | WS_EX_TRANSPARENT | WS_EX_TOOLWINDOW));
    }
    SetLayeredWindowAttributes(hwnd, 0, 255, LWA_ALPHA);

    RECT curRc = {};
    bool offScreen = (GetWindowRect(hwnd, &curRc) && (curRc.left <= -20000 || curRc.top <= -20000));
    if (offScreen) {
        int restoreX = origPos.x;
        int restoreY = origPos.y;
        if (!hasOrigPos) {
            HMONITOR hMon = MonitorFromPoint(POINT{0, 0}, MONITOR_DEFAULTTOPRIMARY);
            MONITORINFO mi = {};
            mi.cbSize = sizeof(mi);
            int w = (max)(0L, curRc.right - curRc.left);
            int h = (max)(0L, curRc.bottom - curRc.top);
            if (GetMonitorInfoW(hMon, &mi)) {
                restoreX = mi.rcWork.left + (mi.rcWork.right - mi.rcWork.left - w) / 2;
                restoreY = mi.rcWork.top + (mi.rcWork.bottom - mi.rcWork.top - h) / 2;
            } else {
                restoreX = 120;
                restoreY = 120;
            }
        }
        CallOrigSetWindowPos(hwnd, nullptr, restoreX, restoreY, 0, 0,
                             SWP_NOSIZE | SWP_NOZORDER | SWP_NOACTIVATE | SWP_FRAMECHANGED |
                                 (sameThread ? 0u : SWP_ASYNCWINDOWPOS));
    } else {
        CallOrigSetWindowPos(hwnd, nullptr, 0, 0, 0, 0,
                             SWP_NOMOVE | SWP_NOSIZE | SWP_NOZORDER | SWP_NOACTIVATE | SWP_FRAMECHANGED |
                                 (sameThread ? 0u : SWP_ASYNCWINDOWPOS));
    }
}

void RestoreNativeWindowState(const std::shared_ptr<SessionRecord>& rec) {
    if (!rec || !rec->nativeHwnd || !IsWindow(rec->nativeHwnd)) return;
    RemoveNativeVisualSuppression(rec->nativeHwnd, rec->origExStyle.load(), rec->exStyleSaved.load());
}

void WaitThreadPumpSentMessages(HANDLE hThread) {
    if (!hThread) return;
    for (;;) {
        DWORD wr = MsgWaitForMultipleObjects(1, &hThread, FALSE, 25, QS_SENDMESSAGE);
        if (wr == WAIT_OBJECT_0 || wr == WAIT_FAILED) break;
        MSG msg;
        PeekMessageW(&msg, nullptr, 0, 0, PM_NOREMOVE);
    }
}

// Releases a finished/hidden pooled OperationStatusWindow so Explorer can reuse it cleanly.
void DetachNativeSession(const std::shared_ptr<SessionRecord>& rec) {
    if (!rec) return;
    RestoreNativeWindowState(rec);
    std::lock_guard<std::mutex> lk(g_sessionsMutex);
    g_preSavedExStyles.erase(rec->nativeHwnd);
    g_preSavedPositions.erase(rec->nativeHwnd);
    auto it = g_sessions.find(rec->nativeHwnd);
    if (it != g_sessions.end() && it->second == rec) {
        g_sessions.erase(it);
    }
}

void SuppressNativeWindowVisual(const std::shared_ptr<SessionRecord>& rec) {
    if (!rec || !rec->nativeHwnd || !IsWindow(rec->nativeHwnd)) return;
    LONG_PTR ex = GetWindowLongPtrW(rec->nativeHwnd, GWL_EXSTYLE);
    if (!rec->exStyleSaved.load()) {
        LONG_PTR savedEx = ex;
        {
            std::lock_guard<std::mutex> lk(g_sessionsMutex);
            auto it = g_preSavedExStyles.find(rec->nativeHwnd);
            if (it != g_preSavedExStyles.end()) {
                savedEx = it->second;
            }
        }
        rec->origExStyle.store(savedEx);
        rec->exStyleSaved.store(true);
    }
    // Keep native HWND visible (`IsWindowVisible`) so Explorer DirectUI + UIA keep updating,
    // while hiding its pixels, DWM border/cloak, and taskbar button cleanly across Windows 11 builds.
    ApplyNativeVisualSuppression(rec->nativeHwnd);
}

// Fast 3-pass separable Box Blur + Smooth Glass shader (derived cleanly from MPRD / Satchel)
void BoxBlurHorizontal(const uint32_t* src, uint32_t* dst, int w, int h, int r) {
    if (r <= 0 || w <= 0 || h <= 0) {
        memcpy(dst, src, static_cast<size_t>(w) * h * sizeof(uint32_t));
        return;
    }
    const int div = r * 2 + 1;
    for (int y = 0; y < h; ++y) {
        const uint32_t* row = src + y * w;
        uint32_t* outRow = dst + y * w;
        uint32_t sumB = 0, sumG = 0, sumR = 0;

        for (int i = -r; i <= r; ++i) {
            int cx = (max)(0, (min)(w - 1, i));
            uint32_t px = row[cx];
            sumB += px & 0xFF;
            sumG += (px >> 8) & 0xFF;
            sumR += (px >> 16) & 0xFF;
        }

        for (int x = 0; x < w; ++x) {
            outRow[x] = 0xFF000000u | ((sumR / div) << 16) | ((sumG / div) << 8) | (sumB / div);
            int addX = (min)(w - 1, x + r + 1);
            int remX = (max)(0, x - r);
            uint32_t addPx = row[addX];
            uint32_t remPx = row[remX];
            sumB += (addPx & 0xFF) - (remPx & 0xFF);
            sumG += ((addPx >> 8) & 0xFF) - ((remPx >> 8) & 0xFF);
            sumR += ((addPx >> 16) & 0xFF) - ((remPx >> 16) & 0xFF);
        }
    }
}

void BoxBlurVertical(const uint32_t* src, uint32_t* dst, int w, int h, int r) {
    if (r <= 0 || w <= 0 || h <= 0) {
        memcpy(dst, src, static_cast<size_t>(w) * h * sizeof(uint32_t));
        return;
    }
    const int div = r * 2 + 1;
    for (int x = 0; x < w; ++x) {
        uint32_t sumB = 0, sumG = 0, sumR = 0;

        for (int i = -r; i <= r; ++i) {
            int cy = (max)(0, (min)(h - 1, i));
            uint32_t px = src[cy * w + x];
            sumB += px & 0xFF;
            sumG += (px >> 8) & 0xFF;
            sumR += (px >> 16) & 0xFF;
        }

        for (int y = 0; y < h; ++y) {
            dst[y * w + x] = 0xFF000000u | ((sumR / div) << 16) | ((sumG / div) << 8) | (sumB / div);
            int addY = (min)(h - 1, y + r + 1);
            int remY = (max)(0, y - r);
            uint32_t addPx = src[addY * w + x];
            uint32_t remPx = src[remY * w + x];
            sumB += (addPx & 0xFF) - (remPx & 0xFF);
            sumG += ((addPx >> 8) & 0xFF) - ((remPx >> 8) & 0xFF);
            sumR += ((addPx >> 16) & 0xFF) - ((remPx >> 16) & 0xFF);
        }
    }
}

void ApplyFrostBlurOnly(std::vector<uint32_t>& pixels, int w, int h, int radius, bool brightMode) {
    if (w <= 0 || h <= 0 || pixels.size() < static_cast<size_t>(w) * h) return;

    std::vector<uint32_t> temp(static_cast<size_t>(w) * h);
    int r = (max)(3, radius);
    for (int pass = 0; pass < 3; ++pass) {
        BoxBlurHorizontal(pixels.data(), temp.data(), w, h, r);
        BoxBlurVertical(temp.data(), pixels.data(), w, h, r);
    }

    if (brightMode) {
        for (size_t i = 0; i < static_cast<size_t>(w) * h; ++i) {
            uint32_t px = pixels[i];
            float rC = static_cast<float>((px >> 16) & 0xFF);
            float gC = static_cast<float>((px >> 8) & 0xFF);
            float bC = static_cast<float>(px & 0xFF);
            float lum = 0.299f * rC + 0.587f * gC + 0.114f * bC;
            rC = ClampF((lum + (rC - lum) * 1.25f) * 0.30f + 246.0f * 0.70f, 0.0f, 255.0f);
            gC = ClampF((lum + (gC - lum) * 1.25f) * 0.30f + 248.0f * 0.70f, 0.0f, 255.0f);
            bC = ClampF((lum + (bC - lum) * 1.25f) * 0.30f + 250.0f * 0.70f, 0.0f, 255.0f);
            pixels[i] = 0xFF000000u | (static_cast<uint32_t>(rC) << 16) |
                        (static_cast<uint32_t>(gC) << 8) | static_cast<uint32_t>(bC);
        }
    }
}

void SampleBilinearMon(const std::vector<uint32_t>& mon, int monW, int monH, float fx, float fy,
                       float& outR, float& outG, float& outB) {
    float cx = ClampF(fx, 0.0f, static_cast<float>((max)(0, monW - 1)));
    float cy = ClampF(fy, 0.0f, static_cast<float>((max)(0, monH - 1)));
    int x0 = static_cast<int>(cx);
    int y0 = static_cast<int>(cy);
    int x1 = (min)(monW - 1, x0 + 1);
    int y1 = (min)(monH - 1, y0 + 1);
    float tx = cx - static_cast<float>(x0);
    float ty = cy - static_cast<float>(y0);

    uint32_t p00 = mon[static_cast<size_t>(y0) * monW + x0];
    uint32_t p10 = mon[static_cast<size_t>(y0) * monW + x1];
    uint32_t p01 = mon[static_cast<size_t>(y1) * monW + x0];
    uint32_t p11 = mon[static_cast<size_t>(y1) * monW + x1];

    auto lerpCh = [&](int shift) -> float {
        float c00 = static_cast<float>((p00 >> shift) & 0xFF);
        float c10 = static_cast<float>((p10 >> shift) & 0xFF);
        float c01 = static_cast<float>((p01 >> shift) & 0xFF);
        float c11 = static_cast<float>((p11 >> shift) & 0xFF);
        float top = c00 + (c10 - c00) * tx;
        float bot = c01 + (c11 - c01) * tx;
        return top + (bot - top) * ty;
    };
    outR = lerpCh(16);
    outG = lerpCh(8);
    outB = lerpCh(0);
}

// Synthesizes Liquid Glass optics (medium frost + raw-pixel rim refraction + chromatic dispersion + specular sheen).
void BuildFigmaGlassBuffer(std::vector<uint32_t>& outPixels, int bw, int bh,
                           float cornerR, float scale, float cardScreenX, float cardScreenY,
                           const RECT& monRect, const std::vector<uint32_t>& rawMon,
                           const std::vector<uint32_t>& blurredMon, int monW, int monH,
                           DialogTheme theme, int transparentPercent) {
    if (bw <= 0 || bh <= 0 || blurredMon.empty() || monW <= 0 || monH <= 0) {
        outPixels.clear();
        return;
    }
    outPixels.resize(static_cast<size_t>(bw) * bh);

    const bool hasRaw = (rawMon.size() == blurredMon.size());
    const float hw = static_cast<float>(bw) * 0.5f;
    const float hh = static_cast<float>(bh) * 0.5f;
    const float r = (max)(1.0f, (min)(cornerR, (min)(hw, hh)));
    const float depthPx = 26.0f * scale;
    const float splayPx = 18.0f * scale;
    const float monOriginX = static_cast<float>(monRect.left);
    const float monOriginY = static_cast<float>(monRect.top);
    const bool isDarkGlass = (theme == DialogTheme::WindowsGlassDark);

    const float tp = ClampF(static_cast<float>(transparentPercent), 0.0f, 100.0f);
    const float darkTintBase = ClampF(0.62f - (tp / 100.0f) * 0.48f, 0.12f, 0.62f);
    const float lightTintBase = ClampF(0.68f - (tp / 100.0f) * 0.54f, 0.10f, 0.68f);

    for (int y = 0; y < bh; ++y) {
        float py = (static_cast<float>(y) + 0.5f) - hh;
        float scrY = cardScreenY + static_cast<float>(y) + 0.5f;
        uint32_t* dstRow = outPixels.data() + static_cast<size_t>(y) * bw;

        for (int x = 0; x < bw; ++x) {
            float px = (static_cast<float>(x) + 0.5f) - hw;
            float scrX = cardScreenX + static_cast<float>(x) + 0.5f;

            float qx = std::fabs(px) - (hw - r);
            float qy = std::fabs(py) - (hh - r);
            float qxm = (max)(qx, 0.0f);
            float qym = (max)(qy, 0.0f);
            float sd = (min)((max)(qx, qy), 0.0f) + std::sqrt(qxm * qxm + qym * qym) - r;
            float distIn = (max)(0.0f, -sd);

            float nx = 0.0f;
            float ny = 0.0f;
            if (qx > 0.0f && qy > 0.0f) {
                float len = std::sqrt(qx * qx + qy * qy);
                if (len > 1e-4f) {
                    nx = (qx / len) * (px >= 0.0f ? 1.0f : -1.0f);
                    ny = (qy / len) * (py >= 0.0f ? 1.0f : -1.0f);
                }
            } else if (qx >= qy) {
                nx = (px >= 0.0f ? 1.0f : -1.0f);
            } else {
                ny = (py >= 0.0f ? 1.0f : -1.0f);
            }

            float baseMonX = (scrX - monOriginX) * 0.5f;
            float baseMonY = (scrY - monOriginY) * 0.5f;
            float rC = 0.0f, gC = 0.0f, bC = 0.0f;

            if (distIn < depthPx) {
                float t = 1.0f - (distIn / depthPx);
                float lens = t * t * (3.0f - 2.0f * t);
                float dispPx = (lens * 16.0f + t * 4.5f) * scale;
                float dispHalf = dispPx * 0.5f;
                float dummy1, dummy2, dummy3, dummy4, dummy5, dummy6;
                float rx = baseMonX + nx * dispHalf * (1.0f + 0.30f * t);
                float ry = baseMonY + ny * dispHalf * (1.0f + 0.30f * t);
                float gx = baseMonX + nx * dispHalf;
                float gy = baseMonY + ny * dispHalf;
                float bx = baseMonX + nx * dispHalf * (1.0f - 0.30f * t);
                float by = baseMonY + ny * dispHalf * (1.0f - 0.30f * t);

                SampleBilinearMon(blurredMon, monW, monH, rx, ry, rC, dummy1, dummy2);
                SampleBilinearMon(blurredMon, monW, monH, gx, gy, dummy3, gC, dummy4);
                SampleBilinearMon(blurredMon, monW, monH, bx, by, dummy5, dummy6, bC);

                if (hasRaw) {
                    float rrC = 0.0f, rgC = 0.0f, rbC = 0.0f;
                    SampleBilinearMon(rawMon, monW, monH, rx, ry, rrC, dummy1, dummy2);
                    SampleBilinearMon(rawMon, monW, monH, gx, gy, dummy3, rgC, dummy4);
                    SampleBilinearMon(rawMon, monW, monH, bx, by, dummy5, dummy6, rbC);
                    float sharpMix = lens * 0.56f;
                    rC = rC * (1.0f - sharpMix) + rrC * sharpMix;
                    gC = gC * (1.0f - sharpMix) + rgC * sharpMix;
                    bC = bC * (1.0f - sharpMix) + rbC * sharpMix;
                }
            } else {
                SampleBilinearMon(blurredMon, monW, monH, baseMonX, baseMonY, rC, gC, bC);
                if (hasRaw && tp > 65.0f) {
                    float rrC = 0.0f, rgC = 0.0f, rbC = 0.0f;
                    SampleBilinearMon(rawMon, monW, monH, baseMonX, baseMonY, rrC, rgC, rbC);
                    float centerClear = ClampF((tp - 65.0f) / 35.0f * 0.24f, 0.0f, 0.24f);
                    rC = rC * (1.0f - centerClear) + rrC * centerClear;
                    gC = gC * (1.0f - centerClear) + rgC * centerClear;
                    bC = bC * (1.0f - centerClear) + rbC * centerClear;
                }
            }

            float lum = 0.299f * rC + 0.587f * gC + 0.114f * bC;
            float satBoost = isDarkGlass ? 1.38f : 1.44f;
            rC = ClampF(lum + (rC - lum) * satBoost, 0.0f, 255.0f);
            gC = ClampF(lum + (gC - lum) * satBoost, 0.0f, 255.0f);
            bC = ClampF(lum + (bC - lum) * satBoost, 0.0f, 255.0f);

            float diag = ClampF(-px / (max)(1.0f, hw) * 0.42f - py / (max)(1.0f, hh) * 0.62f + 0.32f, 0.0f, 1.0f);
            float diagWash = diag * diag;

            if (isDarkGlass) {
                float adaptAlpha = darkTintBase + (lum > 165.0f ? ((lum - 165.0f) / 90.0f) * 0.18f : 0.0f);
                adaptAlpha = ClampF(adaptAlpha, 0.10f, 0.78f);
                rC = rC * (1.0f - adaptAlpha) + 10.0f * adaptAlpha;
                gC = gC * (1.0f - adaptAlpha) + 14.0f * adaptAlpha;
                bC = bC * (1.0f - adaptAlpha) + 22.0f * adaptAlpha;

                float washAmt = diagWash * 0.095f;
                rC = rC * (1.0f - washAmt) + 245.0f * washAmt;
                gC = gC * (1.0f - washAmt) + 250.0f * washAmt;
                bC = bC * (1.0f - washAmt) + 255.0f * washAmt;
            } else {
                float darkBgLift = (lum < 95.0f) ? ((95.0f - lum) / 95.0f) * 0.20f : 0.0f;
                float adaptLift = ClampF(lightTintBase + darkBgLift, 0.10f, 0.78f);
                rC = rC * (1.0f - adaptLift) + 246.0f * adaptLift;
                gC = gC * (1.0f - adaptLift) + 250.0f * adaptLift;
                bC = bC * (1.0f - adaptLift) + 255.0f * adaptLift;

                float washAmt = diagWash * 0.15f;
                rC = rC * (1.0f - washAmt) + 255.0f * washAmt;
                gC = gC * (1.0f - washAmt) + 255.0f * washAmt;
                bC = bC * (1.0f - washAmt) + 255.0f * washAmt;
            }

            if (distIn < splayPx) {
                float uSplay = 1.0f - (distIn / splayPx);
                float uSoft = uSplay * uSplay;
                float dir = (-nx * 0.7071f - ny * 0.7071f);
                float angleGain = dir >= 0.0f ? (0.40f + 0.60f * dir) : (0.18f + 0.42f * (-dir));
                float specAmt = uSoft * angleGain * (isDarkGlass ? 0.22f : 0.30f);
                rC = rC * (1.0f - specAmt) + 255.0f * specAmt;
                gC = gC * (1.0f - specAmt) + 255.0f * specAmt;
                bC = bC * (1.0f - specAmt) + 255.0f * specAmt;
            }

            // Fresnel outer bevel meniscus + inner dark/crystal depth ring for 3D curved lens look.
            if (distIn < 2.8f * scale) {
                float fU = 1.0f - distIn / (2.8f * scale);
                float dir = (-nx * 0.7071f - ny * 0.7071f);
                float fresGain = (0.35f + 0.65f * std::fabs(dir)) * fU * fU * (isDarkGlass ? 0.46f : 0.56f);
                rC = rC * (1.0f - fresGain) + 255.0f * fresGain;
                gC = gC * (1.0f - fresGain) + 255.0f * fresGain;
                bC = bC * (1.0f - fresGain) + 255.0f * fresGain;
            } else if (distIn >= 3.2f * scale && distIn <= 8.5f * scale) {
                float ringU = std::sin(((distIn - 3.2f * scale) / (5.3f * scale)) * kPi);
                float shade = ringU * (isDarkGlass ? 0.11f : 0.085f);
                rC *= (1.0f - shade);
                gC *= (1.0f - shade);
                bC *= (1.0f - shade);
            }

            uint32_t hash = static_cast<uint32_t>(x * 374761393u + y * 668265263u);
            hash = (hash ^ (hash >> 13)) * 1274126177u;
            float grain = (static_cast<float>((hash >> 24) & 0xFF) / 127.5f - 1.0f) * (isDarkGlass ? 0.85f : 0.55f);

            uint8_t outR = static_cast<uint8_t>(ClampF(rC + grain, 0.0f, 255.0f));
            uint8_t outG = static_cast<uint8_t>(ClampF(gC + grain, 0.0f, 255.0f));
            uint8_t outB = static_cast<uint8_t>(ClampF(bC + grain, 0.0f, 255.0f));
            dstRow[x] = 0xFF000000u | (static_cast<uint32_t>(outR) << 16) |
                        (static_cast<uint32_t>(outG) << 8) | static_cast<uint32_t>(outB);
        }
    }
}

void AddRoundRectPath(Gdiplus::GraphicsPath& path, float x, float y, float w, float h, float r) {
    float rr = (max)(0.5f, (min)(r, (min)(w, h) * 0.5f));
    float d = rr * 2.0f;
    path.Reset();
    path.AddArc(x, y, d, d, 180.0f, 90.0f);
    path.AddArc(x + w - d, y, d, d, 270.0f, 90.0f);
    path.AddArc(x + w - d, y + h - d, d, d, 0.0f, 90.0f);
    path.AddArc(x, y + h - d, d, d, 90.0f, 90.0f);
    path.CloseFigure();
}

void DrawGlassCardRim(Gdiplus::Graphics& g, const Gdiplus::GraphicsPath& outerPath,
                      const Gdiplus::RectF& rect, DialogTheme theme, float alphaMul = 1.0f) {
    auto scA = [&](float base) -> BYTE {
        return static_cast<BYTE>(ClampF(base * alphaMul, 0.0f, 255.0f));
    };
    if (theme == DialogTheme::WindowsGlassDark) {
        Gdiplus::LinearGradientBrush specGrad(
            Gdiplus::PointF(rect.X, rect.Y),
            Gdiplus::PointF(rect.GetRight(), rect.GetBottom()),
            Gdiplus::Color(scA(196.0f), 255, 255, 255), Gdiplus::Color(scA(138.0f), 255, 255, 255));
        Gdiplus::Color specCols[4] = {
            Gdiplus::Color(scA(196.0f), 255, 255, 255),
            Gdiplus::Color(scA(52.0f), 255, 255, 255),
            Gdiplus::Color(scA(42.0f), 255, 255, 255),
            Gdiplus::Color(scA(138.0f), 255, 255, 255)
        };
        float specPos[4] = {0.0f, 0.28f, 0.68f, 1.0f};
        specGrad.SetInterpolationColors(specCols, specPos, 4);
        Gdiplus::Pen rim(&specGrad, 1.25f);
        g.DrawPath(&rim, &outerPath);
    } else if (theme == DialogTheme::WindowsGlassLight) {
        Gdiplus::LinearGradientBrush lightRimGrad(
            Gdiplus::PointF(rect.X, rect.Y),
            Gdiplus::PointF(rect.GetRight(), rect.GetBottom()),
            Gdiplus::Color(scA(225.0f), 255, 255, 255), Gdiplus::Color(scA(162.0f), 255, 255, 255));
        Gdiplus::Color lCols[3] = {
            Gdiplus::Color(scA(225.0f), 255, 255, 255),
            Gdiplus::Color(scA(115.0f), 255, 255, 255),
            Gdiplus::Color(scA(162.0f), 255, 255, 255)
        };
        float lPos[3] = {0.0f, 0.50f, 1.0f};
        lightRimGrad.SetInterpolationColors(lCols, lPos, 3);
        Gdiplus::Pen rim(&lightRimGrad, 1.25f);
        g.DrawPath(&rim, &outerPath);
    } else if (theme == DialogTheme::Legacy) {
        Gdiplus::Pen rim(Gdiplus::Color(scA(38.0f), 255, 255, 255), 1.0f);
        g.DrawPath(&rim, &outerPath);
    } else {
        Gdiplus::Pen rim(Gdiplus::Color(scA(54.0f), 18, 21, 24), 1.0f);
        g.DrawPath(&rim, &outerPath);
    }
}

HICON CreateMcdTaskbarIcon(int sizePx) {
    int S = (max)(16, sizePx);
    HDC sdc = GetDC(nullptr);
    BITMAPINFO bmi = {};
    bmi.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
    bmi.bmiHeader.biWidth = S;
    bmi.bmiHeader.biHeight = -S;
    bmi.bmiHeader.biPlanes = 1;
    bmi.bmiHeader.biBitCount = 32;
    bmi.bmiHeader.biCompression = BI_RGB;
    void* bits = nullptr;
    HBITMAP hColor = CreateDIBSection(sdc, &bmi, DIB_RGB_COLORS, &bits, nullptr, 0);
    ReleaseDC(nullptr, sdc);
    if (!hColor || !bits) {
        if (hColor) DeleteObject(hColor);
        return nullptr;
    }
    memset(bits, 0, static_cast<size_t>(S) * S * 4);

    {
        Gdiplus::Bitmap bmp(S, S, S * 4, PixelFormat32bppPARGB, static_cast<BYTE*>(bits));
        Gdiplus::Graphics g(&bmp);
        g.SetSmoothingMode(Gdiplus::SmoothingModeHighQuality);
        g.SetPixelOffsetMode(Gdiplus::PixelOffsetModeHighQuality);

        float sf = static_cast<float>(S);
        float margin = (max)(0.5f, sf * 0.02f);
        float sqSize = sf - margin * 2.0f;
        Gdiplus::GraphicsPath sqPath;
        AddRoundRectPath(sqPath, margin, margin, sqSize, sqSize, sqSize * 0.24f);
        Gdiplus::LinearGradientBrush bgGrad(
            Gdiplus::PointF(0.0f, 0.0f),
            Gdiplus::PointF(sf, sf),
            Gdiplus::Color(255, 0, 186, 99),
            Gdiplus::Color(255, 0, 104, 53));
        bgGrad.SetWrapMode(Gdiplus::WrapModeTileFlipXY);
        g.FillPath(&bgGrad, &sqPath);

        float strokeW = (max)(1.3f, sf * 0.068f);
        Gdiplus::Pen wPen(Gdiplus::Color(255, 255, 255, 255), strokeW);
        wPen.SetStartCap(Gdiplus::LineCapRound);
        wPen.SetEndCap(Gdiplus::LineCapRound);
        wPen.SetLineJoin(Gdiplus::LineJoinRound);

        // Open-bottom-right rounded document outline matching Icons.png.
        float docL = sf * 0.21f;
        float docT = sf * 0.19f;
        float docR = sf * 0.71f;
        float docB = sf * 0.81f;
        float docRad = sf * 0.095f;
        float d2 = docRad * 2.0f;
        Gdiplus::GraphicsPath docPath;
        docPath.AddLine(sf * 0.475f, docB, docL + docRad, docB);
        docPath.AddArc(docL, docB - d2, d2, d2, 90.0f, 90.0f);
        docPath.AddLine(docL, docB - docRad, docL, docT + docRad);
        docPath.AddArc(docL, docT, d2, d2, 180.0f, 90.0f);
        docPath.AddLine(docL + docRad, docT, docR - docRad, docT);
        docPath.AddArc(docR - d2, docT, d2, d2, 270.0f, 90.0f);
        docPath.AddLine(docR, docT + docRad, docR, sf * 0.42f);
        g.DrawPath(&wPen, &docPath);

        g.DrawLine(&wPen, sf * 0.345f, sf * 0.345f, sf * 0.575f, sf * 0.345f);
        g.DrawLine(&wPen, sf * 0.345f, sf * 0.465f, sf * 0.575f, sf * 0.465f);
        g.DrawLine(&wPen, sf * 0.345f, sf * 0.585f, sf * 0.455f, sf * 0.585f);

        float magCx = sf * 0.675f;
        float magCy = sf * 0.675f;
        float magR = sf * 0.102f;
        Gdiplus::Pen mPen(Gdiplus::Color(255, 255, 255, 255), (max)(1.2f, sf * 0.064f));
        mPen.SetStartCap(Gdiplus::LineCapRound);
        mPen.SetEndCap(Gdiplus::LineCapRound);
        g.DrawEllipse(&mPen, magCx - magR, magCy - magR, magR * 2.0f, magR * 2.0f);
        g.DrawLine(&mPen, magCx + magR * 0.72f, magCy + magR * 0.72f, sf * 0.815f, sf * 0.815f);
        g.Flush(Gdiplus::FlushIntentionSync);
    }

    const int maskStride = ((S + 15) / 16) * 2;
    std::vector<uint8_t> maskBytes(static_cast<size_t>(maskStride) * S, 0);
    const uint32_t* px = static_cast<const uint32_t*>(bits);
    for (int y = 0; y < S; ++y) {
        for (int x = 0; x < S; ++x) {
            if ((px[static_cast<size_t>(y) * S + x] >> 24) == 0u) {
                maskBytes[static_cast<size_t>(y) * maskStride + (x >> 3)] |= static_cast<uint8_t>(0x80u >> (x & 7));
            }
        }
    }
    HBITMAP hMask = CreateBitmap(S, S, 1, 1, maskBytes.data());
    ICONINFO ii = {};
    ii.fIcon = TRUE;
    ii.hbmMask = hMask;
    ii.hbmColor = hColor;
    HICON hIcon = hMask ? CreateIconIndirect(&ii) : nullptr;
    if (hMask) DeleteObject(hMask);
    DeleteObject(hColor);
    return hIcon;
}

UINT QueryWindowDpi(HWND hwnd) {
    using GetDpiForWindow_t = UINT(WINAPI*)(HWND);
    static auto fn = reinterpret_cast<GetDpiForWindow_t>(
        GetProcAddress(GetModuleHandleW(L"user32.dll"), "GetDpiForWindow"));
    if (fn && hwnd) {
        UINT d = fn(hwnd);
        if (d >= 96) return d;
    }
    HDC sdc = GetDC(nullptr);
    UINT d = sdc ? static_cast<UINT>(GetDeviceCaps(sdc, LOGPIXELSX)) : 96u;
    if (sdc) ReleaseDC(nullptr, sdc);
    return d >= 96 ? d : 96u;
}

void DrawRadialBloom(Gdiplus::Graphics& g, float cx, float cy, float radius,
                     uint8_t r, uint8_t gr, uint8_t b, float alpha) {
    if (radius < 1.0f || alpha <= 0.01f) return;
    Gdiplus::GraphicsPath gp;
    gp.AddEllipse(cx - radius, cy - radius, radius * 2.0f, radius * 2.0f);
    Gdiplus::PathGradientBrush pgb(&gp);
    BYTE ca = static_cast<BYTE>(ClampF(alpha, 0.0f, 1.0f) * 255.0f);
    pgb.SetCenterColor(Gdiplus::Color(ca, r, gr, b));
    Gdiplus::Color edgeCol(0, r, gr, b);
    int cnt = 1;
    pgb.SetSurroundColors(&edgeCol, &cnt);
    g.FillEllipse(&pgb, cx - radius, cy - radius, radius * 2.0f, radius * 2.0f);
}

void DrawStarSpike(Gdiplus::Graphics& g, float cx, float cy, float radius, float rotDeg,
                   uint8_t r, uint8_t gr, uint8_t b, float alpha) {
    if (radius < 2.0f || alpha <= 0.01f) return;
    auto st = g.Save();
    g.TranslateTransform(cx, cy);
    g.RotateTransform(rotDeg);
    Gdiplus::LinearGradientBrush hGrad(
        Gdiplus::PointF(-radius, 0), Gdiplus::PointF(radius, 0),
        Gdiplus::Color(0, r, gr, b), Gdiplus::Color(0, r, gr, b));
    BYTE ca = static_cast<BYTE>(ClampF(alpha, 0.0f, 1.0f) * 255.0f);
    Gdiplus::Color cols[3] = {Gdiplus::Color(0, r, gr, b), Gdiplus::Color(ca, r, gr, b), Gdiplus::Color(0, r, gr, b)};
    float pos[3] = {0.0f, 0.5f, 1.0f};
    hGrad.SetInterpolationColors(cols, pos, 3);
    Gdiplus::Pen hp(&hGrad, 1.4f);
    g.DrawLine(&hp, -radius, 0.0f, radius, 0.0f);
    g.DrawLine(&hp, 0.0f, -radius * 0.7f, 0.0f, radius * 0.7f);
    g.Restore(st);
}

void DrawSoftDropShadow(Gdiplus::Graphics& g, float x, float y, float w, float h, float r, float strength) {
    const int layers = 6;
    for (int i = layers; i >= 1; --i) {
        float expand = static_cast<float>(i) * 3.0f;
        float dy = static_cast<float>(i) * 2.2f;
        BYTE alpha = static_cast<BYTE>((36.0f / (static_cast<float>(i) * 1.15f)) * strength);
        Gdiplus::GraphicsPath p;
        AddRoundRectPath(p, x - expand * 0.5f, y + dy - expand * 0.15f, w + expand, h + expand, r + expand * 0.5f);
        Gdiplus::SolidBrush br(Gdiplus::Color(alpha, 5, 8, 12));
        g.FillPath(&br, &p);
    }
}

struct SharedNativeBridge {
    std::mutex mu;
    NativeTelemetry snap;
    HANDLE wakeEvent = nullptr;
    std::atomic<bool> reqPauseToggle{false};
    std::atomic<uint64_t> reqPauseJobId{0};
    std::atomic<bool> reqCancel{false};
    std::atomic<uint64_t> reqCancelJobId{0};
    std::atomic<int> reqConflictAction{0}; // 1=Primary, 2=Skip/Secondary, 3=Retry, 4=DecideEach
    std::atomic<uint64_t> reqConflictJobId{0};
    std::atomic<uint64_t> reqModalCmd{0}; // low 16=action (1..9), next 16=rowIndex
    std::atomic<bool> stopWorker{false};
    std::atomic<bool> revealNativeForComplexConflict{false};
    std::atomic<int> completedJobsPending{0};

    ~SharedNativeBridge() {
        if (wakeEvent) {
            CloseHandle(wakeEvent);
            wakeEvent = nullptr;
        }
    }

    void SignalWake() const {
        if (wakeEvent) SetEvent(wakeEvent);
    }
};

// Reads cached string property with live UIA fallback when batch caching returns empty.
std::wstring GetElementStringProp(IUIAutomationElement* el, PROPERTYID prop, bool tryCached) {
    if (!el) return L"";
    std::wstring out;
    VARIANT v;
    if (tryCached) {
        VariantInit(&v);
        if (SUCCEEDED(el->GetCachedPropertyValue(prop, &v)) && v.vt == VT_BSTR && v.bstrVal) {
            out.assign(v.bstrVal, SysStringLen(v.bstrVal));
        }
        VariantClear(&v);
        if (!out.empty()) return out;
    }
    VariantInit(&v);
    if (SUCCEEDED(el->GetCurrentPropertyValue(prop, &v)) && v.vt == VT_BSTR && v.bstrVal) {
        out.assign(v.bstrVal, SysStringLen(v.bstrVal));
    }
    VariantClear(&v);
    return out;
}

std::wstring ExtractLeafFolderName(const std::wstring& path) {
    std::wstring s = TrimW(path);
    while (s.size() > 3 && (s.back() == L'\\' || s.back() == L'/')) s.pop_back();
    size_t sep = s.find_last_of(L"\\/");
    if (sep != std::wstring::npos && sep + 1 < s.size()) return s.substr(sep + 1);
    return s;
}

float ParseRemainingSizeMB(const std::wstring& s, bool& found) {
    found = false;
    std::wstring low = ToLowerW(s);
    size_t lp = low.find(L'(');
    size_t rp = (lp != std::wstring::npos) ? low.find(L')', lp) : std::wstring::npos;
    std::wstring slice = (lp != std::wstring::npos && rp != std::wstring::npos && rp > lp + 1)
        ? low.substr(lp + 1, rp - lp - 1)
        : low;

    struct UnitSpec { const wchar_t* tag; float mult; };
    static const UnitSpec units[] = {
        {L"tb", 1024.0f * 1024.0f},
        {L"gb", 1024.0f},
        {L"mb", 1.0f},
        {L"kb", 1.0f / 1024.0f},
        {L"bytes", 1.0f / (1024.0f * 1024.0f)}
    };
    size_t pos = std::wstring::npos;
    float mult = 1.0f;
    for (const auto& u : units) {
        size_t p = slice.find(u.tag);
        if (p != std::wstring::npos) {
            pos = p;
            mult = u.mult;
            break;
        }
    }
    if (pos == std::wstring::npos || pos == 0) return 0.0f;

    size_t numEnd = pos;
    while (numEnd > 0 && !iswdigit(slice[numEnd - 1])) --numEnd;
    size_t numStart = numEnd;
    while (numStart > 0 && (iswdigit(slice[numStart - 1]) || slice[numStart - 1] == L'.' || slice[numStart - 1] == L',')) {
        --numStart;
    }
    if (numStart >= numEnd) return 0.0f;

    std::wstring numStr = slice.substr(numStart, numEnd - numStart);
    for (wchar_t& c : numStr) if (c == L',') c = L'.';
    found = true;
    return (max)(0.0f, static_cast<float>(_wtof(numStr.c_str())) * mult);
}

uint64_t ComputeElementRuntimeIdHash(IUIAutomationElement* el, uint64_t fallbackId) {
    if (!el) return fallbackId;
    SAFEARRAY* psa = nullptr;
    if (FAILED(el->GetRuntimeId(&psa)) || !psa) return fallbackId;
    uint64_t hash = 14695981039346656037ULL;
    LONG lb = 0, ub = -1;
    if (SUCCEEDED(SafeArrayGetLBound(psa, 1, &lb)) && SUCCEEDED(SafeArrayGetUBound(psa, 1, &ub)) && ub >= lb) {
        int* data = nullptr;
        if (SUCCEEDED(SafeArrayAccessData(psa, reinterpret_cast<void**>(&data))) && data) {
            LONG count = ub - lb + 1;
            for (LONG i = 0; i < count; ++i) {
                uint32_t v = static_cast<uint32_t>(data[i]);
                hash ^= v;
                hash *= 1099511628211ULL;
            }
            SafeArrayUnaccessData(psa);
        }
    }
    SafeArrayDestroy(psa);
    return hash != 0 ? hash : fallbackId;
}

bool TryInvokeElem(IUIAutomationElement* el, bool preferToggle = false) {
    if (!el) return false;
    auto tryToggle = [&]() -> bool {
        ComPtr<IUIAutomationTogglePattern> tpat;
        if (SUCCEEDED(el->GetCurrentPatternAs(UIA_TogglePatternId, kIID_IUIAutomationTogglePattern,
                                              reinterpret_cast<void**>(tpat.Put()))) &&
            tpat) {
            return SUCCEEDED(tpat->Toggle());
        }
        return false;
    };
    auto tryInvoke = [&]() -> bool {
        ComPtr<IUIAutomationInvokePattern> pat;
        if (SUCCEEDED(el->GetCurrentPatternAs(UIA_InvokePatternId, kIID_IUIAutomationInvokePattern,
                                              reinterpret_cast<void**>(pat.Put()))) &&
            pat) {
            return SUCCEEDED(pat->Invoke());
        }
        return false;
    };
    auto tryLegacy = [&]() -> bool {
        ComPtr<IUIAutomationLegacyIAccessiblePattern> lpat;
        if (SUCCEEDED(el->GetCurrentPatternAs(UIA_LegacyIAccessiblePatternId, kIID_IUIAutomationLegacyIAccessiblePattern,
                                              reinterpret_cast<void**>(lpat.Put()))) &&
            lpat) {
            return SUCCEEDED(lpat->DoDefaultAction());
        }
        return false;
    };

    if (preferToggle) {
        return tryToggle() || tryInvoke() || tryLegacy();
    }
    return tryInvoke() || tryToggle() || tryLegacy();
}

bool TryClickElemCenter(HWND nativeHwnd, IUIAutomationElement* el) {
    if (!nativeHwnd || !IsWindow(nativeHwnd) || !el) return false;
    RECT rc = {};
    if (FAILED(el->get_CurrentBoundingRectangle(&rc))) return false;
    if (rc.right <= rc.left || rc.bottom <= rc.top) return false;
    POINT pt = {(rc.left + rc.right) / 2, (rc.top + rc.bottom) / 2};
    HWND targetWnd = FindWindowExW(nativeHwnd, nullptr, L"DirectUIHWND", nullptr);
    if (!targetWnd || !IsWindow(targetWnd)) targetWnd = nativeHwnd;
    if (!ScreenToClient(targetWnd, &pt)) return false;
    LPARAM lp = MAKELPARAM(pt.x, pt.y);
    PostMessageW(targetWnd, WM_LBUTTONDOWN, MK_LBUTTON, lp);
    PostMessageW(targetWnd, WM_LBUTTONUP, 0, lp);
    return true;
}

float ParseFirstPercent(const std::wstring& txt, bool& found) {
    found = false;
    size_t pct = txt.find(L'%');
    if (pct == std::wstring::npos || pct == 0) return 0.0f;
    size_t start = pct;
    while (start > 0 && (iswdigit(txt[start - 1]) || txt[start - 1] == L'.')) {
        --start;
    }
    if (start < pct) {
        found = true;
        return ClampF(static_cast<float>(_wtof(txt.substr(start, pct - start).c_str())) / 100.0f, 0.0f, 1.0f);
    }
    return 0.0f;
}

void ParseOperationTileSummary(const std::wstring& tileName, JobTelemetry& job) {
    std::wstring clean = TrimW(tileName);
    if (clean.empty()) return;

    bool pctOk = false;
    float pct = ParseFirstPercent(clean, pctOk);
    if (pctOk && job.progress <= 0.001f) {
        job.progress = pct;
    }

    size_t dashPos = clean.rfind(L" - ");
    std::wstring head = (dashPos != std::wstring::npos) ? TrimW(clean.substr(0, dashPos)) : clean;
    std::wstring lowHead = ToLowerW(head);

    size_t fromIdx = lowHead.find(L" from ");
    size_t toIdx = std::wstring::npos;
    size_t toLen = 4;
    if (fromIdx != std::wstring::npos) {
        toIdx = lowHead.rfind(L" to ");
        if (toIdx != std::wstring::npos && toIdx <= fromIdx + 6) toIdx = std::wstring::npos;
    } else {
        fromIdx = lowHead.find(L" dari ");
        if (fromIdx != std::wstring::npos) {
            toIdx = lowHead.rfind(L" ke ");
            toLen = 4;
            if (toIdx != std::wstring::npos && toIdx <= fromIdx + 6) toIdx = std::wstring::npos;
        }
    }

    if (fromIdx != std::wstring::npos) {
        std::wstring parsedTitle = TrimW(head.substr(0, fromIdx));
        if (!parsedTitle.empty() && job.titleText == L"Copying items") {
            job.titleText = parsedTitle;
            job.totalItems = (max)(job.totalItems, ParseLeadingItemCount(parsedTitle));
        }
        if (toIdx != std::wstring::npos) {
            std::wstring sFolder = TrimW(head.substr(fromIdx + 6, toIdx - (fromIdx + 6)));
            std::wstring dFolder = TrimW(head.substr(toIdx + toLen));
            if (!sFolder.empty() && job.srcFolder == L"Source") job.srcFolder = sFolder;
            if (!dFolder.empty() && job.dstFolder == L"Destination") job.dstFolder = dFolder;
        } else {
            std::wstring sFolder = TrimW(head.substr(fromIdx + 6));
            if (!sFolder.empty() && job.srcFolder == L"Source") job.srcFolder = sFolder;
        }
    } else if (!head.empty() && job.titleText == L"Copying items") {
        job.titleText = head;
        job.totalItems = (max)(job.totalItems, ParseLeadingItemCount(head));
    }
}

float ParseSpeedMBs(const std::wstring& txt, bool& found) {
    found = false;
    std::wstring low = ToLowerW(txt);
    size_t pos = low.find(L"/s");
    if (pos == std::wstring::npos) return 0.0f;
    float mult = 1.0f;
    if (pos >= 2 && low.compare(pos - 2, 2, L"gb") == 0) mult = 1024.0f;
    else if (pos >= 2 && low.compare(pos - 2, 2, L"kb") == 0) mult = 1.0f / 1024.0f;
    else if (pos >= 1 && low.compare(pos - 1, 1, L"b") == 0 &&
             (pos < 2 || (low[pos - 2] != L'm' && low[pos - 2] != L'k' && low[pos - 2] != L'g'))) {
        mult = 1.0f / (1024.0f * 1024.0f);
    }
    size_t numEnd = pos;
    while (numEnd > 0 && !iswdigit(low[numEnd - 1])) --numEnd;
    size_t numStart = numEnd;
    while (numStart > 0 && (iswdigit(low[numStart - 1]) || low[numStart - 1] == L'.' || low[numStart - 1] == L',')) {
        --numStart;
    }
    if (numStart < numEnd) {
        std::wstring numStr = low.substr(numStart, numEnd - numStart);
        for (wchar_t& c : numStr) if (c == L',') c = L'.';
        found = true;
        return (max)(0.0f, static_cast<float>(_wtof(numStr.c_str())) * mult);
    }
    return 0.0f;
}

std::wstring FormatShortEtaBadge(const std::wstring& etaText, bool isComplete, bool isPaused) {
    if (isComplete) return L"Done";
    if (isPaused) return L"Paused";
    std::wstring low = ToLowerW(etaText);
    for (size_t i = 0; i < low.size(); ++i) {
        if (iswdigit(low[i])) {
            size_t j = i;
            while (j < low.size() && iswdigit(low[j])) ++j;
            std::wstring num = low.substr(i, j - i);
            while (j < low.size() && low[j] == L' ') ++j;
            wchar_t unit = (j < low.size()) ? low[j] : L's';
            if (unit == L'h' || unit == L'j') return L"~" + num + L"h";
            if (unit == L'm') return L"~" + num + L"m";
            return L"~" + num + L"s";
        }
    }
    return L"--";
}

bool TitleIndicatesInterrupt(const std::wstring& low) {
    return low.find(L"interrupt") != std::wstring::npos ||
           low.find(L"replace or skip") != std::wstring::npos ||
           low.find(L"access denied") != std::wstring::npos ||
           low.find(L"in use") != std::wstring::npos ||
           low.find(L"delete file") != std::wstring::npos ||
           low.find(L"delete folder") != std::wstring::npos ||
           low.find(L"delete multiple") != std::wstring::npos ||
           low.find(L"confirm") != std::wstring::npos;
}

struct ParsedTileControls {
    JobTelemetry job;
    bool hasAnyContent = false;
    ComPtr<IUIAutomationElement> pauseBtn;
    ComPtr<IUIAutomationElement> cancelBtn;
    ComPtr<IUIAutomationElement> btnPrimary;
    ComPtr<IUIAutomationElement> btnSecondary;
    ComPtr<IUIAutomationElement> btnRetry;
    ComPtr<IUIAutomationElement> btnDecide;
    ComPtr<IUIAutomationElement> btnIntCancel;
};

bool IsElementVisibleOnScreen(IUIAutomationElement* el) {
    if (!el) return false;
    RECT rc = {};
    if (SUCCEEDED(el->get_CurrentBoundingRectangle(&rc))) {
        if ((rc.right - rc.left) > 1 && (rc.bottom - rc.top) > 1) {
            return true;
        }
    }
    return false;
}

std::wstring NormalizeConflictBtnLabel(const std::wstring& raw, const wchar_t* fallback) {
    std::wstring cleaned;
    cleaned.reserve(raw.size());
    for (wchar_t ch : raw) {
        if (ch != L'&') cleaned.push_back(ch);
    }
    cleaned = TrimW(cleaned);
    if (cleaned.empty()) return fallback ? fallback : L"";
    std::wstring low = ToLowerW(cleaned);
    if (low.find(L"replace") != std::wstring::npos || low.find(L"overwrite") != std::wstring::npos ||
        low.find(L"ganti") != std::wstring::npos || low.find(L"timpa") != std::wstring::npos) {
        return L"Replace";
    }
    if (low.find(L"skip") != std::wstring::npos || low.find(L"lewati") != std::wstring::npos ||
        low.find(L"ignore") != std::wstring::npos || low.find(L"abaikan") != std::wstring::npos) {
        return L"Skip";
    }
    if (low.find(L"try again") != std::wstring::npos || low.find(L"retry") != std::wstring::npos ||
        low.find(L"coba lagi") != std::wstring::npos) {
        return L"Try Again";
    }
    if (low.find(L"delete") != std::wstring::npos || low.find(L"hapus") != std::wstring::npos) {
        return L"Delete";
    }
    if (low.find(L"continue") != std::wstring::npos || low.find(L"lanjut") != std::wstring::npos) {
        return L"Continue";
    }
    if (low.find(L"decide") != std::wstring::npos || low.find(L"putuskan") != std::wstring::npos ||
        low.find(L"compare") != std::wstring::npos || low.find(L"bandingkan") != std::wstring::npos) {
        return L"Decide each";
    }
    return cleaned;
}

std::wstring ResolveConflictButtonText(IUIAutomationElement* el, const std::wstring& directName,
                                       IUIAutomationCondition* trueCond) {
    if (!TrimW(directName).empty()) return directName;
    if (!el) return L"";
    ComPtr<IUIAutomationLegacyIAccessiblePattern> lpat;
    if (SUCCEEDED(el->GetCurrentPatternAs(UIA_LegacyIAccessiblePatternId, kIID_IUIAutomationLegacyIAccessiblePattern,
                                          reinterpret_cast<void**>(lpat.Put()))) && lpat) {
        BSTR bName = nullptr;
        if (SUCCEEDED(lpat->get_CurrentName(&bName)) && bName) {
            std::wstring nm(bName, SysStringLen(bName));
            SysFreeString(bName);
            if (!TrimW(nm).empty()) return nm;
        }
    }
    if (trueCond) {
        ComPtr<IUIAutomationElementArray> children;
        if (SUCCEEDED(el->FindAll(TreeScope_Descendants, trueCond, children.Put())) && children) {
            int cLen = 0;
            children->get_Length(&cLen);
            for (int ci = 0; ci < cLen && ci < 16; ++ci) {
                ComPtr<IUIAutomationElement> cel;
                if (FAILED(children->GetElement(ci, cel.Put())) || !cel) continue;
                std::wstring cname = GetElementStringProp(cel.Get(), UIA_NamePropertyId, false);
                if (!TrimW(cname).empty()) return cname;
            }
        }
    }
    return L"";
}

ParsedTileControls ParseTileSubtree(IUIAutomationElement* scopeEl, IUIAutomationCondition* trueCond,
                                    IUIAutomationCacheRequest* cacheReq, uint64_t fallbackId,
                                    bool windowTitleInterrupt = false) {
    ParsedTileControls out;
    out.job.jobId = ComputeElementRuntimeIdHash(scopeEl, fallbackId);
    if (!scopeEl || !trueCond) return out;

    std::wstring scopeName = GetElementStringProp(scopeEl, UIA_NamePropertyId, false);
    if (!scopeName.empty()) {
        ParseOperationTileSummary(scopeName, out.job);
        if (out.job.srcFolder != L"Source" || out.job.titleText != L"Copying items") {
            out.hasAnyContent = true;
        }
    }

    ComPtr<IUIAutomationElementArray> arr;
    bool usedCache = false;
    int len = 0;
    if (cacheReq) {
        if (SUCCEEDED(scopeEl->FindAllBuildCache(TreeScope_Descendants, trueCond, cacheReq, arr.Put())) && arr) {
            arr->get_Length(&len);
            if (len > 0) usedCache = true;
        }
    }
    if (len == 0) {
        arr.Reset();
        if (FAILED(scopeEl->FindAll(TreeScope_Descendants, trueCond, arr.Put())) || !arr) return out;
        arr->get_Length(&len);
        usedCache = false;
    }

    std::wstring cancelBtnName;
    bool hasComplexInterrupt = false;
    bool sawConflictContainer = false;
    std::vector<ComPtr<IUIAutomationElement>> tileCmdBtns;
    std::vector<std::wstring> tileCmdNames;
    std::wstring fallbackConflictText;

    for (int i = 0; i < len && i < 1024; ++i) {
        ComPtr<IUIAutomationElement> el;
        if (FAILED(arr->GetElement(i, el.Put())) || !el) continue;

        std::wstring aid = GetElementStringProp(el.Get(), UIA_AutomationIdPropertyId, usedCache);
        std::wstring name = GetElementStringProp(el.Get(), UIA_NamePropertyId, usedCache);
        CONTROLTYPEID ctype = 0;
        if (usedCache) el->get_CachedControlType(&ctype);
        else el->get_CurrentControlType(&ctype);

        if (ctype == UIA_ProgressBarControlTypeId || aid == L"eltProgressBar") {
            out.hasAnyContent = true;
            ComPtr<IUIAutomationRangeValuePattern> rvp;
            if (SUCCEEDED(el->GetCurrentPatternAs(UIA_RangeValuePatternId, kIID_IUIAutomationRangeValuePattern,
                                                  reinterpret_cast<void**>(rvp.Put()))) && rvp) {
                double val = 0.0, mn = 0.0, mx = 100.0;
                rvp->get_CurrentValue(&val);
                rvp->get_CurrentMinimum(&mn);
                rvp->get_CurrentMaximum(&mx);
                if (mx > mn) {
                    out.job.progress = ClampF(static_cast<float>((val - mn) / (mx - mn)), 0.0f, 1.0f);
                }
            }
        } else if (aid == L"eltSummary" && !name.empty()) {
            out.hasAnyContent = true;
            out.job.titleText = name;
            out.job.totalItems = (max)(out.job.totalItems, ParseLeadingItemCount(name));
            bool pctOk = false;
            float sumPct = ParseFirstPercent(name, pctOk);
            if (pctOk && out.job.progress <= 0.001f) {
                out.job.progress = sumPct;
            }
        } else if (aid == L"eltFirstLocation") {
            std::wstring help = GetElementStringProp(el.Get(), kUiaHelpTextPropId, usedCache);
            std::wstring folder = !name.empty() ? name : ExtractLeafFolderName(help);
            if (!folder.empty()) {
                out.hasAnyContent = true;
                out.job.srcFolder = folder;
                out.job.srcDrive = ResolveDriveDisplayName(!help.empty() ? help : folder);
            }
        } else if (aid == L"eltSecondLocation") {
            std::wstring help = GetElementStringProp(el.Get(), kUiaHelpTextPropId, usedCache);
            std::wstring folder = !name.empty() ? name : ExtractLeafFolderName(help);
            if (!folder.empty()) {
                out.hasAnyContent = true;
                out.job.dstFolder = folder;
                out.job.dstDrive = ResolveDriveDisplayName(!help.empty() ? help : folder);
            }
        } else if (aid == L"eltItemName" && !name.empty()) {
            out.hasAnyContent = true;
            out.job.currentFile = name;
        } else if (aid == L"eltTimeRemaining" && !name.empty()) {
            out.hasAnyContent = true;
            out.job.etaText = name;
        } else if (aid == L"eltItemsRemaining" && !name.empty()) {
            out.hasAnyContent = true;
            out.job.itemsSummary = name;
            out.job.totalItems = (max)(out.job.totalItems, ParseLeadingItemCount(name));
        } else if (aid == L"eltRateChart") {
            out.hasAnyContent = true;
            bool spdOk = false;
            float sp = !name.empty() ? ParseSpeedMBs(name, spdOk) : 0.0f;
            if (!spdOk) {
                std::wstring valStr = GetElementStringProp(el.Get(), kUiaValueValuePropId, false);
                if (!valStr.empty()) sp = ParseSpeedMBs(valStr, spdOk);
            }
            if (!spdOk) {
                ComPtr<IUIAutomationLegacyIAccessiblePattern> lpat;
                if (SUCCEEDED(el->GetCurrentPatternAs(UIA_LegacyIAccessiblePatternId, kIID_IUIAutomationLegacyIAccessiblePattern,
                                                      reinterpret_cast<void**>(lpat.Put()))) && lpat) {
                    BSTR bVal = nullptr;
                    if (SUCCEEDED(lpat->get_CurrentValue(&bVal)) && bVal) {
                        sp = ParseSpeedMBs(std::wstring(bVal, SysStringLen(bVal)), spdOk);
                        SysFreeString(bVal);
                    }
                    if (!spdOk) {
                        BSTR bDesc = nullptr;
                        if (SUCCEEDED(lpat->get_CurrentDescription(&bDesc)) && bDesc) {
                            sp = ParseSpeedMBs(std::wstring(bDesc, SysStringLen(bDesc)), spdOk);
                            SysFreeString(bDesc);
                        }
                    }
                }
            }
            if (spdOk) out.job.speedMBs = sp;
        } else if (aid == L"eltPauseButton") {
            out.hasAnyContent = true;
            out.pauseBtn = std::move(el);
            ComPtr<IUIAutomationTogglePattern> tpat;
            ToggleState ts = ToggleState_Off;
            if (SUCCEEDED(out.pauseBtn->GetCurrentPatternAs(UIA_TogglePatternId, kIID_IUIAutomationTogglePattern,
                                                            reinterpret_cast<void**>(tpat.Put()))) &&
                tpat && SUCCEEDED(tpat->get_CurrentToggleState(&ts)) && ts == ToggleState_On) {
                out.job.isPaused = true;
            }
        } else if (aid == L"eltCancelButton") {
            out.hasAnyContent = true;
            out.cancelBtn = std::move(el);
        } else if (aid == L"eltInterruptDescription" || aid == L"eltConflictInterruptDescription") {
            if (name.empty() && !IsElementVisibleOnScreen(el.Get())) continue;
            out.hasAnyContent = true;
            if (!name.empty()) out.job.conflictDesc = name;
            out.job.isInterrupted = true;
        } else if (aid == L"eltInterruptYesBtn" || aid == L"eltInterruptOKBtn" || aid == L"eltInterruptDeleteBtn") {
            std::wstring rawTxt = ResolveConflictButtonText(el.Get(), name, trueCond);
            if (TrimW(rawTxt).empty() && !IsElementVisibleOnScreen(el.Get())) continue;
            out.hasAnyContent = true;
            out.job.isInterrupted = true;
            out.job.conflictBtnPrimary = NormalizeConflictBtnLabel(rawTxt, aid == L"eltInterruptDeleteBtn" ? L"Delete" : L"Replace");
            out.job.hasPrimaryBtn = true;
            out.btnPrimary = std::move(el);
        } else if (aid == L"eltInterruptSkipBtn" || aid == L"eltInterruptNoBtn") {
            std::wstring rawTxt = ResolveConflictButtonText(el.Get(), name, trueCond);
            if (TrimW(rawTxt).empty() && !IsElementVisibleOnScreen(el.Get())) continue;
            out.hasAnyContent = true;
            out.job.isInterrupted = true;
            out.job.conflictBtnSecondary = NormalizeConflictBtnLabel(rawTxt, aid == L"eltInterruptNoBtn" ? L"No" : L"Skip");
            out.job.hasSecondaryBtn = true;
            out.btnSecondary = std::move(el);
        } else if (aid == L"eltInterruptRetryBtn") {
            std::wstring rawTxt = ResolveConflictButtonText(el.Get(), name, trueCond);
            if (TrimW(rawTxt).empty() && !IsElementVisibleOnScreen(el.Get())) continue;
            out.hasAnyContent = true;
            out.job.isInterrupted = true;
            out.job.conflictBtnPrimary = NormalizeConflictBtnLabel(rawTxt, L"Try Again");
            out.job.hasRetryBtn = true;
            out.btnRetry = std::move(el);
        } else if (aid == L"eltInterruptCancelBtn") {
            std::wstring rawTxt = ResolveConflictButtonText(el.Get(), name, trueCond);
            if (TrimW(rawTxt).empty() && !IsElementVisibleOnScreen(el.Get())) continue;
            out.hasAnyContent = true;
            out.job.isInterrupted = true;
            if (!rawTxt.empty()) cancelBtnName = NormalizeConflictBtnLabel(rawTxt, L"Cancel");
            out.btnIntCancel = std::move(el);
        } else if (aid == L"eltConflictInterrupt" || aid == L"eltItemTileContainer") {
            if (!IsElementVisibleOnScreen(el.Get())) continue;
            out.hasAnyContent = true;
            out.job.isInterrupted = true;
            sawConflictContainer = true;
        } else if (aid == L"IdTileKeepSource") {
            std::wstring rawTxt = ResolveConflictButtonText(el.Get(), name, trueCond);
            if (TrimW(rawTxt).empty() && !IsElementVisibleOnScreen(el.Get())) continue;
            out.hasAnyContent = true;
            out.job.isInterrupted = true;
            out.job.conflictBtnPrimary = NormalizeConflictBtnLabel(rawTxt, L"Replace");
            out.job.hasPrimaryBtn = true;
            out.btnPrimary = std::move(el);
        } else if (aid == L"IdTileIgnore" || aid == L"IdTileKeepDest") {
            std::wstring rawTxt = ResolveConflictButtonText(el.Get(), name, trueCond);
            if (TrimW(rawTxt).empty() && !IsElementVisibleOnScreen(el.Get())) continue;
            out.hasAnyContent = true;
            out.job.isInterrupted = true;
            out.job.conflictBtnSecondary = NormalizeConflictBtnLabel(rawTxt, L"Skip");
            out.job.hasSecondaryBtn = true;
            out.btnSecondary = std::move(el);
        } else if (aid == L"IdTileDecideForEach" || aid == L"IdTileDefault" || aid == L"DecideForEach") {
            std::wstring rawTxt = ResolveConflictButtonText(el.Get(), name, trueCond);
            if (TrimW(rawTxt).empty() && !IsElementVisibleOnScreen(el.Get())) continue;
            out.hasAnyContent = true;
            out.job.isInterrupted = true;
            out.job.hasDecideBtn = true;
            out.btnDecide = std::move(el);
        } else if (aid == L"eltInterruptElevateBtn" || aid == L"commandTurnOff") {
            if (!IsElementVisibleOnScreen(el.Get())) continue;
            out.hasAnyContent = true;
            hasComplexInterrupt = true;
            out.job.isInterrupted = true;
        } else if (aid == L"eltInterruptPane" || aid == L"eltConfirmationInterrupt") {
            if (!IsElementVisibleOnScreen(el.Get())) continue;
            out.hasAnyContent = true;
            out.job.isInterrupted = true;
        } else {
            bool isButtonOrTile = (aid == L"idItemTile") ||
                (ctype == UIA_ButtonControlTypeId) ||
                (ctype == UIA_HyperlinkControlTypeId) ||
                ((sawConflictContainer || windowTitleInterrupt) &&
                 (ctype == UIA_ListItemControlTypeId || ctype == UIA_CustomControlTypeId || ctype == UIA_MenuItemControlTypeId));
            if (isButtonOrTile && aid != L"eltDisplayModeBtn" && aid != L"eltDisplayModeBtnFocusHolder" &&
                aid != L"eltFirstLocation" && aid != L"eltSecondLocation" &&
                aid != L"eltSummary" && aid != L"eltInterruptDescription" &&
                aid != L"eltConflictInterruptDescription") {
                std::wstring cls = GetElementStringProp(el.Get(), kUiaClassNamePropId, false);
                bool isConflictTileBtn = (aid == L"idItemTile") || (cls == L"ConflictItemTile");
                if (isConflictTileBtn || sawConflictContainer || windowTitleInterrupt) {
                    std::wstring rawTxt = ResolveConflictButtonText(el.Get(), name, trueCond);
                    std::wstring trimmedTxt = TrimW(rawTxt);
                    if (trimmedTxt.empty() && !IsElementVisibleOnScreen(el.Get())) continue;
                    if (trimmedTxt.size() > 96) continue;
                    std::wstring lowTxt = ToLowerW(rawTxt);
                    if (lowTxt.find(L"replace") != std::wstring::npos || lowTxt.find(L"overwrite") != std::wstring::npos ||
                        lowTxt.find(L"ganti") != std::wstring::npos || lowTxt.find(L"timpa") != std::wstring::npos) {
                        if (!out.btnPrimary) {
                            out.hasAnyContent = true;
                            out.job.isInterrupted = true;
                            out.job.conflictBtnPrimary = NormalizeConflictBtnLabel(rawTxt, L"Replace");
                            out.job.hasPrimaryBtn = true;
                            out.btnPrimary = std::move(el);
                        }
                    } else if (lowTxt.find(L"skip") != std::wstring::npos || lowTxt.find(L"lewati") != std::wstring::npos ||
                               lowTxt.find(L"ignore") != std::wstring::npos || lowTxt.find(L"abaikan") != std::wstring::npos) {
                        if (!out.btnSecondary) {
                            out.hasAnyContent = true;
                            out.job.isInterrupted = true;
                            out.job.conflictBtnSecondary = NormalizeConflictBtnLabel(rawTxt, L"Skip");
                            out.job.hasSecondaryBtn = true;
                            out.btnSecondary = std::move(el);
                        }
                    } else if (lowTxt.find(L"decide") != std::wstring::npos || lowTxt.find(L"putuskan") != std::wstring::npos ||
                               lowTxt.find(L"compare") != std::wstring::npos || lowTxt.find(L"bandingkan") != std::wstring::npos) {
                        if (!out.btnDecide) {
                            out.hasAnyContent = true;
                            out.job.isInterrupted = true;
                            out.job.hasDecideBtn = true;
                            out.btnDecide = std::move(el);
                        }
                    } else if (isConflictTileBtn) {
                        out.hasAnyContent = true;
                        out.job.isInterrupted = true;
                        tileCmdNames.push_back(rawTxt);
                        tileCmdBtns.push_back(std::move(el));
                    }
                }
            } else if (ctype == UIA_TextControlTypeId && !name.empty() && fallbackConflictText.empty()) {
                std::wstring lowN = ToLowerW(name);
                if (lowN.find(L"same name") != std::wstring::npos ||
                    lowN.find(L"already exists") != std::wstring::npos ||
                    lowN.find(L"destination has") != std::wstring::npos ||
                    lowN.find(L"replace") != std::wstring::npos ||
                    lowN.find(L"sama") != std::wstring::npos ||
                    lowN.find(L"konflik") != std::wstring::npos) {
                    if (IsElementVisibleOnScreen(el.Get())) {
                        fallbackConflictText = name;
                    }
                }
            }
        }
    }

    if (out.job.isInterrupted && out.job.conflictDesc.empty() && !fallbackConflictText.empty()) {
        out.job.conflictDesc = fallbackConflictText;
    }

    if ((sawConflictContainer || out.job.isInterrupted) && !tileCmdBtns.empty()) {
        size_t idx = 0;
        if (!out.btnPrimary && idx < tileCmdBtns.size()) {
            out.job.conflictBtnPrimary = NormalizeConflictBtnLabel(tileCmdNames[idx], L"Replace");
            out.job.hasPrimaryBtn = true;
            out.btnPrimary = std::move(tileCmdBtns[idx]);
            ++idx;
        }
        if (!out.btnSecondary && idx < tileCmdBtns.size()) {
            out.job.conflictBtnSecondary = NormalizeConflictBtnLabel(tileCmdNames[idx], L"Skip");
            out.job.hasSecondaryBtn = true;
            out.btnSecondary = std::move(tileCmdBtns[idx]);
            ++idx;
        }
        if (!out.btnDecide && idx < tileCmdBtns.size()) {
            out.job.hasDecideBtn = true;
            out.btnDecide = std::move(tileCmdBtns[idx]);
        }
    }

    // Delete and Recycle operations have only a single location in DirectUI; label the destination clearly.
    if (out.job.dstFolder == L"Destination") {
        std::wstring sumLow = ToLowerW(out.job.titleText);
        if (sumLow.find(L"recycl") != std::wstring::npos || sumLow.find(L"sampah") != std::wstring::npos) {
            out.job.dstFolder = L"Recycle Bin";
            out.job.dstDrive = L"Recycle Bin";
        } else if (sumLow.find(L"delet") != std::wstring::npos || sumLow.find(L"hapus") != std::wstring::npos) {
            out.job.dstFolder = L"Deleted";
            out.job.dstDrive = L"Deleted";
        }
    }

    if (out.job.isInterrupted) {
        bool hasSecOrCancel = (out.job.hasSecondaryBtn && out.btnSecondary) || static_cast<bool>(out.btnIntCancel);
        bool mappedSimple = !hasComplexInterrupt &&
            ((out.job.hasPrimaryBtn && out.btnPrimary && hasSecOrCancel) ||
             (out.job.hasRetryBtn && out.btnRetry && hasSecOrCancel));
        if (mappedSimple) {
            out.job.conflictKind = out.job.hasRetryBtn ? ConflictKind::FileInUseOrError : ConflictKind::ReplaceOrSkip;
            if (!out.job.hasSecondaryBtn && out.btnIntCancel) {
                out.job.conflictBtnSecondary = !cancelBtnName.empty() ? cancelBtnName : L"Cancel";
                out.job.hasSecondaryBtn = true;
            }
        } else {
            out.job.conflictKind = ConflictKind::NativeComplexFallback;
        }
    }
    return out;
}

struct UiaWorkerCtx {
    HWND nativeHwnd;
    HWND overlayHwnd;
    std::shared_ptr<SessionRecord> rec;
    std::shared_ptr<SharedNativeBridge> bridge;
    std::shared_ptr<ActiveNativeSource> source;
};

struct ModalRowControls {
    ComPtr<IUIAutomationElement> srcCheckEl;
    ComPtr<IUIAutomationElement> dstCheckEl;
};

struct ParsedModalControls {
    ConflictModalTelemetry data;
    int parsedElementCount = 0;
    ComPtr<IUIAutomationElement> globalSrcEl;
    ComPtr<IUIAutomationElement> globalDstEl;
    ComPtr<IUIAutomationElement> skipSameEl;
    ComPtr<IUIAutomationElement> continueEl;
    ComPtr<IUIAutomationElement> cancelEl;
    std::vector<ModalRowControls> rowEls;
};

bool IsOwnedByTrackedOperationWindow(HWND hwnd, bool* outOwnerRevealed = nullptr) {
    if (!hwnd || !IsWindow(hwnd)) return false;
    wchar_t cls[64] = {};
    if (GetClassNameW(hwnd, cls, 64) == 0 || wcscmp(cls, L"#32770") != 0) return false;

    HWND owner = GetWindow(hwnd, GW_OWNER);
    if (!owner || !IsWindow(owner)) return false;
    wchar_t oCls[64] = {};
    if (GetClassNameW(owner, oCls, 64) == 0 || wcscmp(oCls, L"OperationStatusWindow") != 0) return false;

    std::lock_guard<std::mutex> lk(g_sessionsMutex);
    if (g_ignoredModalHwnds.find(hwnd) != g_ignoredModalHwnds.end()) return false;
    auto it = g_sessions.find(owner);
    if (it == g_sessions.end() || !it->second) return false;
    if (outOwnerRevealed) *outOwnerRevealed = it->second->revealedForConflict.load();
    return true;
}

bool IsConflictModalCandidate(HWND hwnd, bool requireVisible = true) {
    if (!hwnd || !IsWindow(hwnd)) return false;
    if (requireVisible && !IsWindowVisible(hwnd)) return false;
    bool ownerRevealed = false;
    if (!IsOwnedByTrackedOperationWindow(hwnd, &ownerRevealed) || ownerRevealed) return false;
    return FindWindowExW(hwnd, nullptr, L"DirectUIHWND", nullptr) != nullptr;
}

HWND FindOwnedConflictModal(HWND nativeHwnd) {
    if (!nativeHwnd || !IsWindow(nativeHwnd)) return nullptr;
    HWND pop = GetWindow(nativeHwnd, GW_ENABLEDPOPUP);
    if (pop && GetWindow(pop, GW_OWNER) == nativeHwnd && IsConflictModalCandidate(pop, true)) {
        return pop;
    }

    struct SearchState {
        HWND owner;
        HWND found;
    } st{nativeHwnd, nullptr};
    DWORD tid = GetWindowThreadProcessId(nativeHwnd, nullptr);
    EnumThreadWindows(
        tid,
        [](HWND w, LPARAM lp) -> BOOL {
            auto* s = reinterpret_cast<SearchState*>(lp);
            if (GetWindow(w, GW_OWNER) != s->owner) return TRUE;
            if (!IsConflictModalCandidate(w, true)) return TRUE;
            s->found = w;
            return FALSE;
        },
        reinterpret_cast<LPARAM>(&st));
    return st.found;
}

bool ReadElementToggleChecked(IUIAutomationElement* el) {
    if (!el) return false;
    ComPtr<IUIAutomationTogglePattern> tpat;
    ToggleState ts = ToggleState_Off;
    if (SUCCEEDED(el->GetCurrentPatternAs(UIA_TogglePatternId, kIID_IUIAutomationTogglePattern,
                                          reinterpret_cast<void**>(tpat.Put()))) &&
        tpat && SUCCEEDED(tpat->get_CurrentToggleState(&ts))) {
        return ts == ToggleState_On || ts == ToggleState_Indeterminate;
    }
    return false;
}

void ParseOwnedConflictModal(IUIAutomation* uia, HWND modalHwnd, IUIAutomationCondition* trueCond,
                             ParsedModalControls& out) {
    out.data = ConflictModalTelemetry{};
    out.parsedElementCount = 0;
    if (!uia || !modalHwnd || !IsWindow(modalHwnd) || !trueCond) return;

    ComPtr<IUIAutomationElement> root;
    if (FAILED(uia->ElementFromHandle(modalHwnd, root.Put())) || !root) return;

    wchar_t titleBuf[256] = {};
    InternalGetWindowText(modalHwnd, titleBuf, 256);
    out.data.windowTitle = titleBuf;
    out.data.modalHwnd = modalHwnd;

    ComPtr<IUIAutomationElementArray> arr;
    if (FAILED(root->FindAll(TreeScope_Descendants, trueCond, arr.Put())) || !arr) return;
    int len = 0;
    arr->get_Length(&len);
    out.parsedElementCount = len;

    std::wstring srcLinkName, dstLinkName;
    int curRowIdx = -1;
    std::wstring pendingMeta;
    bool curRowSawDstCheck = false;

    for (int i = 0; i < len && i < 1024; ++i) {
        ComPtr<IUIAutomationElement> el;
        if (FAILED(arr->GetElement(i, el.Put())) || !el) continue;

        std::wstring aid = GetElementStringProp(el.Get(), UIA_AutomationIdPropertyId, false);
        std::wstring name = GetElementStringProp(el.Get(), UIA_NamePropertyId, false);
        std::wstring cls = GetElementStringProp(el.Get(), kUiaClassNamePropId, false);

        if (aid == L"eltHeader" && !name.empty()) {
            out.data.headerTitle = name;
        } else if (aid == L"eltHeaderDetails" && !name.empty()) {
            out.data.headerSubtitle = name;
        } else if (aid == L"eltGlobalSourceCheckbox") {
            out.data.globalSrcChecked = ReadElementToggleChecked(el.Get());
            out.globalSrcEl = std::move(el);
        } else if (aid == L"eltSourceLink" && !name.empty()) {
            srcLinkName = name;
        } else if (aid == L"eltGlobalDestinationCheckbox") {
            out.data.globalDstChecked = ReadElementToggleChecked(el.Get());
            out.globalDstEl = std::move(el);
        } else if (aid == L"eltDestinationLink" && !name.empty()) {
            dstLinkName = name;
        } else if (aid == L"eltSkipCheckbox") {
            out.data.skipSameLabel = !name.empty() ? name : L"Skip files with the same date and size";
            out.data.skipSameChecked = ReadElementToggleChecked(el.Get());
            out.data.hasSkipSame = true;
            out.skipSameEl = std::move(el);
        } else if (aid == L"Continue") {
            BOOL en = FALSE;
            el->get_CurrentIsEnabled(&en);
            out.data.continueEnabled = (en != FALSE);
            out.continueEl = std::move(el);
        } else if (aid == L"Cancel") {
            out.cancelEl = std::move(el);
        } else if (cls == L"IndividualConflictTileElement" ||
                   (aid.rfind(L"eltConflict", 0) == 0 && aid.size() > 11 && iswdigit(aid[11]))) {
            if (out.data.rows.size() >= 16) {
                curRowIdx = -1;
                continue;
            }
            curRowIdx = static_cast<int>(out.data.rows.size());
            ConflictFileRow r;
            r.index = curRowIdx;
            out.data.rows.push_back(std::move(r));
            out.rowEls.emplace_back();
            pendingMeta.clear();
            curRowSawDstCheck = false;
        } else if (curRowIdx >= 0 && curRowIdx < static_cast<int>(out.data.rows.size())) {
            ConflictFileRow& cr = out.data.rows[static_cast<size_t>(curRowIdx)];
            ModalRowControls& cre = out.rowEls[static_cast<size_t>(curRowIdx)];
            if (aid == L"eltTileFileName" && !name.empty()) {
                cr.fileName = name;
            } else if (aid == L"eltTileSourceCheckbox") {
                cr.srcChecked = ReadElementToggleChecked(el.Get());
                cre.srcCheckEl = std::move(el);
                curRowSawDstCheck = false;
                pendingMeta.clear();
            } else if (aid == L"eltTileDestinationCheckbox") {
                cr.dstChecked = ReadElementToggleChecked(el.Get());
                cre.dstCheckEl = std::move(el);
                curRowSawDstCheck = true;
                pendingMeta.clear();
            } else if (aid == L"eltItemDate" && !name.empty()) {
                pendingMeta = name;
            } else if (aid == L"eltItemSize" && !name.empty()) {
                std::wstring full = pendingMeta.empty() ? name : (pendingMeta + L"  |  " + name);
                if (!curRowSawDstCheck) {
                    if (cr.srcMeta.empty()) cr.srcMeta = full;
                } else {
                    if (cr.dstMeta.empty()) cr.dstMeta = full;
                }
                pendingMeta.clear();
            }
        }
    }

    if (!srcLinkName.empty()) out.data.srcLabel = L"From " + srcLinkName;
    if (!dstLinkName.empty()) out.data.dstLabel = L"In " + dstLinkName;
    out.data.active = static_cast<bool>(out.globalSrcEl || out.globalDstEl || out.skipSameEl || !out.rowEls.empty());
}

bool InvokeModalButtonEl(HWND modalHwnd, IUIAutomationElement* el) {
    if (!el) return false;
    UIA_HWND uiaHwnd = nullptr;
    if (SUCCEEDED(el->get_CurrentNativeWindowHandle(&uiaHwnd)) && uiaHwnd) {
        HWND btnHwnd = reinterpret_cast<HWND>(uiaHwnd);
        if (IsWindow(btnHwnd) && btnHwnd != modalHwnd) {
            SendMessageTimeoutW(btnHwnd, BM_CLICK, 0, 0, SMTO_ABORTIFHUNG, 120, nullptr);
            return true;
        }
    }
    if (TryInvokeElem(el, false)) return true;
    return TryClickElemCenter(modalHwnd, el);
}

DWORD WINAPI UiaWorkerThreadProc(LPVOID param) {
    std::unique_ptr<UiaWorkerCtx> ctx(reinterpret_cast<UiaWorkerCtx*>(param));

    HRESULT hrCo = CoInitializeEx(nullptr, COINIT_MULTITHREADED);
    ComPtr<IUIAutomation> uia;
    if (FAILED(CoCreateInstance(kCLSID_CUIAutomation, nullptr, CLSCTX_INPROC_SERVER,
                                kIID_IUIAutomation, reinterpret_cast<void**>(uia.Put())))) {
        uia.Reset();
    }

    struct JobHistory {
        std::wstring title;
        std::wstring src;
        std::wstring dst;
        std::wstring srcDrive;
        std::wstring dstDrive;
        std::wstring file;
        std::wstring items;
        int maxTotalItems = 0;
        float maxProgress = 0.0f;
        double lastRemMB = -1.0;
        ULONGLONG lastRemTick = 0;
        float estSpeedMBs = 0.0f;
        bool canceledByUser = false;
        bool notifiedComplete = false;
        uint64_t lastPollSeq = 0;
    };

    std::map<uint64_t, JobHistory> history;
    uint64_t pollSeq = 0;
    float maxSeenProgress = 0.0f;
    int hiddenPolls = 0;
    int unmappedConflictPolls = 0;
    int modalMismatchPolls = 0;
    bool lastWasInterrupted = false;
    HWND suppressedModalHwnd = nullptr;
    LONG_PTR origModalEx = 0;
    bool hasOrigModalEx = false;

    ComPtr<IUIAutomationCondition> trueCond;
    ComPtr<IUIAutomationCondition> tileCond;
    ComPtr<IUIAutomationCacheRequest> cacheReq;
    if (uia) {
        uia->CreateTrueCondition(trueCond.Put());
        VARIANT varTile;
        VariantInit(&varTile);
        varTile.vt = VT_BSTR;
        varTile.bstrVal = SysAllocString(L"OperationTileDialog");
        uia->CreatePropertyCondition(kUiaClassNamePropId, varTile, tileCond.Put());
        VariantClear(&varTile);

        if (SUCCEEDED(uia->CreateCacheRequest(cacheReq.Put())) && cacheReq) {
            cacheReq->AddProperty(UIA_AutomationIdPropertyId);
            cacheReq->AddProperty(UIA_NamePropertyId);
            cacheReq->AddProperty(UIA_ControlTypePropertyId);
            cacheReq->AddProperty(kUiaHelpTextPropId);
        }
    }

    while (!g_unloading.load() && !ctx->bridge->stopWorker.load()) {
        ++pollSeq;
        bool nativeExists = IsWindow(ctx->nativeHwnd) != FALSE;
        bool nativeHidden = nativeExists && !IsWindowVisible(ctx->nativeHwnd) && !IsIconic(ctx->nativeHwnd);
        if (nativeHidden) {
            ++hiddenPolls;
        } else {
            hiddenPolls = 0;
        }

        // Explorer hides and pools OperationStatusWindow instead of destroying it immediately.
        if (!nativeExists || (nativeHidden && (hiddenPolls >= 2 || maxSeenProgress >= 0.90f))) {
            int remainingDone = 0;
            bool anyHistory = !history.empty();
            for (auto& kv : history) {
                if (!kv.second.notifiedComplete && !kv.second.canceledByUser && !lastWasInterrupted) {
                    kv.second.notifiedComplete = true;
                    ++remainingDone;
                }
            }
            if (!anyHistory && !lastWasInterrupted && (maxSeenProgress > 0.0f || pollSeq >= 2)) {
                remainingDone = 1;
            }
            if (remainingDone > 0) {
                g_globalCompletedNotifs.fetch_add(remainingDone);
            }
            {
                std::lock_guard<std::mutex> lk(ctx->bridge->mu);
                ctx->bridge->snap.nativeAlive = false;
            }

            bool othersAlive = false;
            {
                std::lock_guard<std::mutex> lk(g_sessionsMutex);
                if (ctx->source) {
                    ctx->source->alive = false;
                    ctx->source->jobs.clear();
                }
                g_nativeSources.erase(ctx->nativeHwnd);
                for (const auto& kv : g_nativeSources) {
                    if (kv.second && kv.second->alive && kv.second->rec && IsWindow(kv.second->rec->nativeHwnd)) {
                        othersAlive = true;
                        break;
                    }
                }
            }
            if (ctx->rec) {
                DetachNativeSession(ctx->rec);
            }

            if (ctx->overlayHwnd && IsWindow(ctx->overlayHwnd)) {
                if (othersAlive) {
                    PostMessageW(ctx->overlayHwnd, kMsgTelemetryReady, 0, 0);
                } else {
                    WPARAM doneHint = (remainingDone > 0 || (!lastWasInterrupted && maxSeenProgress > 0.0f)) ? 1 : 0;
                    PostMessageW(ctx->overlayHwnd, kMsgNativeDestroyed, doneHint, 0);
                }
            }
            break;
        }

        if (ctx->rec && !ctx->rec->revealedForConflict.load()) {
            ApplyNativeVisualSuppression(ctx->nativeHwnd);
        }

        NativeTelemetry nt;
        nt.nativeAlive = true;

        wchar_t winTitle[256] = {};
        DWORD_PTR titleLen = 0;
        if (!SendMessageTimeoutW(ctx->nativeHwnd, WM_GETTEXT, 256, reinterpret_cast<LPARAM>(winTitle),
                                 SMTO_ABORTIFHUNG | SMTO_BLOCK, 100, &titleLen) ||
            winTitle[0] == L'\0') {
            InternalGetWindowText(ctx->nativeHwnd, winTitle, 256);
        }
        winTitle[255] = L'\0';
        std::wstring titleStr(winTitle);
        std::wstring titleLow = ToLowerW(titleStr);

        bool pctFound = false;
        float parsedPct = ParseFirstPercent(titleStr, pctFound);
        if (pctFound) nt.progress = parsedPct;
        if (titleLow.find(L"paused") != std::wstring::npos || titleLow.find(L"jeda") != std::wstring::npos) {
            nt.isPaused = true;
        }
        if (titleLow.find(L"calculat") != std::wstring::npos || titleLow.find(L"discover") != std::wstring::npos) {
            nt.isCalculating = true;
        }
        bool titleInterrupt = TitleIndicatesInterrupt(titleLow);

        std::vector<ParsedTileControls> tiles;
        ComPtr<IUIAutomationElement> root;
        auto scanContainer = [&](IUIAutomationElement* container) {
            if (!container) return;
            std::vector<uint64_t> seenRids;
            if (tileCond) {
                ComPtr<IUIAutomationElementArray> tileArr;
                if (SUCCEEDED(container->FindAll(TreeScope_Descendants, tileCond.Get(), tileArr.Put())) && tileArr) {
                    int tLen = 0;
                    tileArr->get_Length(&tLen);
                    for (int ti = 0; ti < tLen && ti < 16; ++ti) {
                        ComPtr<IUIAutomationElement> tEl;
                        if (FAILED(tileArr->GetElement(ti, tEl.Put())) || !tEl) continue;
                        ParsedTileControls pt = ParseTileSubtree(tEl.Get(), trueCond.Get(), cacheReq.Get(),
                                                                 static_cast<uint64_t>(ti) + 1ULL, titleInterrupt);
                        if (pt.hasAnyContent) {
                            seenRids.push_back(pt.job.jobId);
                            tiles.push_back(std::move(pt));
                        }
                    }
                }
            }
            if (tiles.size() < 2) {
                ComPtr<IUIAutomationElementArray> descArr;
                if (SUCCEEDED(container->FindAll(TreeScope_Descendants, trueCond.Get(), descArr.Put())) && descArr) {
                    int dLen = 0;
                    descArr->get_Length(&dLen);
                    for (int di = 0; di < dLen && di < 512 && tiles.size() < 16; ++di) {
                        ComPtr<IUIAutomationElement> dEl;
                        if (FAILED(descArr->GetElement(di, dEl.Put())) || !dEl) continue;
                        std::wstring dAid = GetElementStringProp(dEl.Get(), UIA_AutomationIdPropertyId, false);
                        bool isTileAid = (dAid == L"eltRegularTile") ||
                            (dAid.rfind(L"eltTile", 0) == 0 && dAid.size() > 7 && iswdigit(dAid[7]));
                        if (!isTileAid) continue;
                        uint64_t rid = ComputeElementRuntimeIdHash(dEl.Get(), static_cast<uint64_t>(di) + 100ULL);
                        if (std::find(seenRids.begin(), seenRids.end(), rid) != seenRids.end()) continue;
                        ParsedTileControls pt = ParseTileSubtree(dEl.Get(), trueCond.Get(), cacheReq.Get(),
                                                                 static_cast<uint64_t>(tiles.size()) + 1ULL, titleInterrupt);
                        if (pt.hasAnyContent) {
                            seenRids.push_back(pt.job.jobId);
                            tiles.push_back(std::move(pt));
                        }
                    }
                }
            }
            if (tiles.empty()) {
                ParsedTileControls single = ParseTileSubtree(container, trueCond.Get(), cacheReq.Get(), 1ULL, titleInterrupt);
                if (single.hasAnyContent) {
                    tiles.push_back(std::move(single));
                }
            }
        };
        if (uia && trueCond) {
            if (SUCCEEDED(uia->ElementFromHandle(ctx->nativeHwnd, root.Put())) && root) {
                scanContainer(root.Get());
            }
            if (tiles.empty()) {
                HWND dui = FindWindowExW(ctx->nativeHwnd, nullptr, L"DirectUIHWND", nullptr);
                ComPtr<IUIAutomationElement> duiRoot;
                if (dui && SUCCEEDED(uia->ElementFromHandle(dui, duiRoot.Put())) && duiRoot) {
                    scanContainer(duiRoot.Get());
                }
            }

            // Dispatch queued UI commands to either the targeted queue row or primary tile.
            if (ctx->bridge->reqPauseToggle.exchange(false)) {
                uint64_t targetId = ctx->bridge->reqPauseJobId.exchange(0);
                for (auto& pt : tiles) {
                    if (targetId == 0 || pt.job.jobId == targetId) {
                        if (pt.pauseBtn) {
                            if (!TryInvokeElem(pt.pauseBtn.Get(), true)) {
                                TryClickElemCenter(ctx->nativeHwnd, pt.pauseBtn.Get());
                            }
                        }
                        if (targetId != 0) break;
                    }
                }
            }
            if (ctx->bridge->reqCancel.exchange(false)) {
                uint64_t targetId = ctx->bridge->reqCancelJobId.exchange(0);
                bool invoked = false;
                for (auto& pt : tiles) {
                    if (targetId == 0 || pt.job.jobId == targetId) {
                        history[pt.job.jobId].canceledByUser = true;
                        if (pt.btnIntCancel && TryInvokeElem(pt.btnIntCancel.Get())) invoked = true;
                        else if (pt.cancelBtn && TryInvokeElem(pt.cancelBtn.Get())) invoked = true;
                        if (targetId != 0) break;
                    }
                }
                if (!invoked && (targetId == 0 || tiles.size() <= 1)) {
                    PostMessageW(ctx->nativeHwnd, WM_CLOSE, 0, 0);
                }
            }
            int act = ctx->bridge->reqConflictAction.exchange(0);
            if (act != 0) {
                uint64_t targetId = ctx->bridge->reqConflictJobId.exchange(0);
                auto invokeOrClick = [&](IUIAutomationElement* target) -> bool {
                    if (!target) return false;
                    if (TryInvokeElem(target, true)) return true;
                    return TryClickElemCenter(ctx->nativeHwnd, target);
                };
                for (auto& pt : tiles) {
                    if (targetId == 0 || pt.job.jobId == targetId) {
                        if (act == 1 && pt.btnPrimary) {
                            invokeOrClick(pt.btnPrimary.Get());
                        } else if (act == 2) {
                            invokeOrClick(pt.btnSecondary ? pt.btnSecondary.Get() : pt.btnIntCancel.Get());
                        } else if (act == 3 && pt.btnRetry) {
                            invokeOrClick(pt.btnRetry.Get());
                        } else if (act == 4 && pt.btnDecide) {
                            invokeOrClick(pt.btnDecide.Get());
                        }
                        if (targetId != 0 || pt.job.isInterrupted) break;
                    }
                }
            }

            // Capture any owned #32770 conflict modal ("Which files do you want to keep?") into MCD UI,
            // leaving unrelated owned dialogs and revealed-native modals completely visible.
            bool ownerRevealed = (ctx->rec && ctx->rec->revealedForConflict.load());
            if (ownerRevealed) {
                ctx->bridge->reqModalCmd.exchange(0);
                if (suppressedModalHwnd) {
                    if (IsWindow(suppressedModalHwnd)) {
                        RemoveNativeVisualSuppression(suppressedModalHwnd, origModalEx, hasOrigModalEx);
                    }
                    {
                        std::lock_guard<std::mutex> lk(g_sessionsMutex);
                        g_preSavedExStyles.erase(suppressedModalHwnd);
                    }
                    suppressedModalHwnd = nullptr;
                    origModalEx = 0;
                    hasOrigModalEx = false;
                    modalMismatchPolls = 0;
                }
            } else {
                HWND modalHwnd = FindOwnedConflictModal(ctx->nativeHwnd);
                if (modalHwnd != suppressedModalHwnd) {
                    if (suppressedModalHwnd && IsWindow(suppressedModalHwnd) && g_unloading.load()) {
                        RemoveNativeVisualSuppression(suppressedModalHwnd, origModalEx, hasOrigModalEx);
                        std::lock_guard<std::mutex> lk(g_sessionsMutex);
                        g_preSavedExStyles.erase(suppressedModalHwnd);
                    }
                    suppressedModalHwnd = modalHwnd;
                    hasOrigModalEx = false;
                    origModalEx = 0;
                    modalMismatchPolls = 0;
                }
                if (!modalHwnd) {
                    ctx->bridge->reqModalCmd.exchange(0);
                } else {
                    if (!hasOrigModalEx) {
                        std::lock_guard<std::mutex> lk(g_sessionsMutex);
                        auto itEx = g_preSavedExStyles.find(modalHwnd);
                        if (itEx != g_preSavedExStyles.end()) {
                            origModalEx = itEx->second;
                        } else {
                            origModalEx = GetWindowLongPtrW(modalHwnd, GWL_EXSTYLE);
                            g_preSavedExStyles[modalHwnd] = origModalEx;
                        }
                        hasOrigModalEx = true;
                    }
                    ParsedModalControls pmc;
                    ParseOwnedConflictModal(uia.Get(), modalHwnd, trueCond.Get(), pmc);
                    if (!pmc.data.active) {
                        ctx->bridge->reqModalCmd.exchange(0);
                        if (pmc.parsedElementCount > 0 || ++modalMismatchPolls >= 2) {
                            {
                                std::lock_guard<std::mutex> lk(g_sessionsMutex);
                                for (auto itIg = g_ignoredModalHwnds.begin(); itIg != g_ignoredModalHwnds.end();) {
                                    if (!IsWindow(*itIg)) itIg = g_ignoredModalHwnds.erase(itIg);
                                    else ++itIg;
                                }
                                g_ignoredModalHwnds.insert(modalHwnd);
                                g_preSavedExStyles.erase(modalHwnd);
                            }
                            RemoveNativeVisualSuppression(modalHwnd, origModalEx, hasOrigModalEx);
                            suppressedModalHwnd = nullptr;
                            origModalEx = 0;
                            hasOrigModalEx = false;
                            modalMismatchPolls = 0;
                        }
                    } else {
                        modalMismatchPolls = 0;
                        ApplyNativeVisualSuppression(modalHwnd);
                        uint64_t packedCmd = ctx->bridge->reqModalCmd.exchange(0);
                        int mAct = static_cast<int>(packedCmd & 0xFFFFULL);
                        int mRow = static_cast<int>((packedCmd >> 16) & 0xFFFFULL);
                        if (mAct != 0) {
                            if (mAct == 1 && pmc.globalSrcEl) TryInvokeElem(pmc.globalSrcEl.Get(), true);
                            else if (mAct == 2 && pmc.globalDstEl) TryInvokeElem(pmc.globalDstEl.Get(), true);
                            else if (mAct == 3 && pmc.skipSameEl) TryInvokeElem(pmc.skipSameEl.Get(), true);
                            else if (mAct == 4 && pmc.continueEl) InvokeModalButtonEl(modalHwnd, pmc.continueEl.Get());
                            else if (mAct == 5) {
                                if (!InvokeModalButtonEl(modalHwnd, pmc.cancelEl.Get())) {
                                    PostMessageW(modalHwnd, WM_CLOSE, 0, 0);
                                }
                            } else if (mAct == 6 && mRow >= 0 && mRow < static_cast<int>(pmc.rowEls.size()) && pmc.rowEls[static_cast<size_t>(mRow)].srcCheckEl) {
                                TryInvokeElem(pmc.rowEls[static_cast<size_t>(mRow)].srcCheckEl.Get(), true);
                            } else if (mAct == 7 && mRow >= 0 && mRow < static_cast<int>(pmc.rowEls.size()) && pmc.rowEls[static_cast<size_t>(mRow)].dstCheckEl) {
                                TryInvokeElem(pmc.rowEls[static_cast<size_t>(mRow)].dstCheckEl.Get(), true);
                            } else if (mAct == 8 || mAct == 9) {
                                HWND duiChild = FindWindowExW(modalHwnd, nullptr, L"DirectUIHWND", nullptr);
                                HWND scrollTarget = duiChild ? duiChild : modalHwnd;
                                RECT mrc = {};
                                GetWindowRect(scrollTarget, &mrc);
                                LPARAM lp = MAKELPARAM((mrc.left + mrc.right) / 2, (mrc.top + mrc.bottom) / 2);
                                short zDelta = (mAct == 9) ? (WHEEL_DELTA * 2) : -(WHEEL_DELTA * 2);
                                PostMessageW(scrollTarget, WM_MOUSEWHEEL, MAKEWPARAM(0, zDelta), lp);
                            }
                            ParseOwnedConflictModal(uia.Get(), modalHwnd, trueCond.Get(), pmc);
                        }
                        nt.modal = std::move(pmc.data);
                    }
                }
            }
        }

        // Preserve per-job cached metadata and emit per-job 100% completion signals.
        bool anyTileInterrupted = nt.modal.active;
        if (nt.modal.active) nt.isInterrupted = true;
        bool anyComplexTile = false;
        const uint64_t hwndMix = reinterpret_cast<uintptr_t>(ctx->nativeHwnd) * 11400714819323198485ULL;
        nt.jobs.reserve(tiles.size());
        for (size_t idx = 0; idx < tiles.size(); ++idx) {
            JobTelemetry& j = tiles[idx].job;
            const uint64_t rawId = j.jobId;
            j.rawJobId = rawId;
            if (tiles.size() == 1 && pctFound && j.progress <= 0.001f) {
                j.progress = parsedPct;
            }
            if (tiles.size() == 1 && nt.isCalculating) {
                j.isCalculating = true;
            }
            if (j.dstFolder == L"Destination" && titleLow.find(L"recycl") != std::wstring::npos) {
                j.dstFolder = L"Recycle Bin";
                j.dstDrive = L"Recycle Bin";
            } else if (j.dstFolder == L"Destination" &&
                       (titleLow.find(L"delet") != std::wstring::npos || titleLow.find(L"hapus") != std::wstring::npos)) {
                j.dstFolder = L"Deleted";
                j.dstDrive = L"Deleted";
            }

            JobHistory& h = history[rawId];
            h.lastPollSeq = pollSeq;
            if (!j.titleText.empty() && j.titleText != L"Copying items") h.title = j.titleText;
            else if (!h.title.empty()) j.titleText = h.title;
            if (!j.srcFolder.empty() && j.srcFolder != L"Source") h.src = j.srcFolder;
            else if (!h.src.empty()) j.srcFolder = h.src;
            if (!j.dstFolder.empty() && j.dstFolder != L"Destination") h.dst = j.dstFolder;
            else if (!h.dst.empty()) j.dstFolder = h.dst;
            if (!j.srcDrive.empty()) h.srcDrive = j.srcDrive;
            else if (!h.srcDrive.empty()) j.srcDrive = h.srcDrive;
            if (!j.dstDrive.empty()) h.dstDrive = j.dstDrive;
            else if (!h.dstDrive.empty()) j.dstDrive = h.dstDrive;
            if (!j.currentFile.empty() && j.currentFile != L"Preparing files...") h.file = j.currentFile;
            else if (!h.file.empty()) j.currentFile = h.file;
            if (!j.itemsSummary.empty() && j.itemsSummary != L"Checking items...") h.items = j.itemsSummary;
            else if (!h.items.empty()) j.itemsSummary = h.items;
            h.maxTotalItems = (max)(h.maxTotalItems, j.totalItems);
            j.totalItems = h.maxTotalItems;
            if (j.progress > h.maxProgress) h.maxProgress = j.progress;
            if (j.progress > maxSeenProgress) maxSeenProgress = j.progress;

            if (j.speedMBs <= 0.01f && !j.isPaused && !j.isInterrupted) {
                bool remOk = false;
                double remMB = static_cast<double>(ParseRemainingSizeMB(j.itemsSummary, remOk));
                ULONGLONG nowTick = GetTickCount64();
                if (remOk) {
                    if (h.lastRemMB >= 0.0 && nowTick > h.lastRemTick) {
                        double dtSec = static_cast<double>(nowTick - h.lastRemTick) / 1000.0;
                        double deltaMB = h.lastRemMB - remMB;
                        if (deltaMB > 0.0 && dtSec >= 0.15) {
                            float inst = static_cast<float>(deltaMB / dtSec);
                            h.estSpeedMBs = (h.estSpeedMBs > 0.01f) ? (h.estSpeedMBs * 0.55f + inst * 0.45f) : inst;
                            h.lastRemMB = remMB;
                            h.lastRemTick = nowTick;
                        } else if (deltaMB < 0.0 || dtSec >= 2.5) {
                            h.lastRemMB = remMB;
                            h.lastRemTick = nowTick;
                        }
                    } else {
                        h.lastRemMB = remMB;
                        h.lastRemTick = nowTick;
                    }
                }
                if (h.estSpeedMBs > 0.01f) j.speedMBs = h.estSpeedMBs;
            } else if (j.speedMBs > 0.01f) {
                h.estSpeedMBs = j.speedMBs;
            }

            if (j.progress >= 0.999f && !j.isInterrupted) {
                j.etaText = L"Complete";
                if (j.currentFile == L"Preparing files...") j.currentFile = L"Finalizing transfer";
                if (j.itemsSummary == L"Checking items...") j.itemsSummary = L"Completed";
                if (!h.canceledByUser && !h.notifiedComplete) {
                    h.notifiedComplete = true;
                    g_globalCompletedNotifs.fetch_add(1);
                }
            } else if (j.isPaused && j.etaText == L"Calculating...") {
                j.etaText = L"Paused";
            }

            if (j.isInterrupted) {
                anyTileInterrupted = true;
                if (j.conflictKind == ConflictKind::NativeComplexFallback) {
                    anyComplexTile = true;
                }
            }
            j.jobId = rawId ^ hwndMix;
            nt.jobs.push_back(j);
        }

        // In multi-job queues, notify immediately when any active job finishes and leaves the queue.
        if (tiles.size() >= 1) {
            for (auto& kv : history) {
                JobHistory& h = kv.second;
                if (h.lastPollSeq == pollSeq - 1 && !h.notifiedComplete && !h.canceledByUser && !lastWasInterrupted) {
                    h.notifiedComplete = true;
                    g_globalCompletedNotifs.fetch_add(1);
                }
            }
        }

        // Debounce unmapped/complex interrupts (~450ms) so DirectUI conflict buttons finish populating before revealing native UI.
        bool needNativeReveal = false;
        if ((anyComplexTile || (titleInterrupt && !anyTileInterrupted)) && !nt.modal.active) {
            ++unmappedConflictPolls;
            if (unmappedConflictPolls >= 6) {
                anyTileInterrupted = true;
                needNativeReveal = true;
                nt.isInterrupted = true;
                nt.conflictKind = ConflictKind::NativeComplexFallback;
                if (!nt.jobs.empty() && !anyComplexTile) {
                    nt.jobs[0].isInterrupted = true;
                    nt.jobs[0].conflictKind = ConflictKind::NativeComplexFallback;
                }
            }
        } else {
            unmappedConflictPolls = 0;
        }
        lastWasInterrupted = nt.isInterrupted || anyTileInterrupted;

        if (needNativeReveal) {
            ctx->bridge->revealNativeForComplexConflict.store(true);
        }

        if (!nt.jobs.empty()) {
            const JobTelemetry* lead = &nt.jobs[0];
            for (const auto& j : nt.jobs) {
                if (j.isInterrupted) {
                    lead = &j;
                    break;
                }
            }
            float sumProg = 0.0f;
            float sumSpd = 0.0f;
            int sumItems = 0;
            bool allPaused = true;
            for (const auto& j : nt.jobs) {
                sumProg += j.progress;
                sumSpd += j.speedMBs;
                sumItems += j.totalItems;
                if (!j.isPaused) allPaused = false;
            }
            nt.progress = ClampF(sumProg / static_cast<float>(nt.jobs.size()), 0.0f, 1.0f);
            nt.speedMBs = sumSpd;
            nt.totalItems = sumItems;
            nt.isPaused = (nt.jobs.size() > 1) ? (allPaused || nt.isPaused) : (lead->isPaused || nt.isPaused);
            nt.isCalculating = nt.isCalculating || lead->isCalculating;
            nt.isInterrupted = nt.isInterrupted || anyTileInterrupted;
            nt.conflictKind = lead->conflictKind != ConflictKind::None ? lead->conflictKind : nt.conflictKind;
            nt.titleText = (lead->titleText != L"Copying items" || titleStr.empty()) ? lead->titleText : titleStr;
            nt.srcFolder = lead->srcFolder;
            nt.dstFolder = lead->dstFolder;
            nt.srcDrive = lead->srcDrive;
            nt.dstDrive = lead->dstDrive;
            nt.currentFile = lead->currentFile;
            nt.etaText = lead->etaText;
            nt.itemsSummary = lead->itemsSummary;
            nt.conflictDesc = lead->conflictDesc;
            nt.conflictBtnPrimary = lead->conflictBtnPrimary;
            nt.conflictBtnSecondary = lead->conflictBtnSecondary;
            nt.hasPrimaryBtn = lead->hasPrimaryBtn;
            nt.hasSecondaryBtn = lead->hasSecondaryBtn;
            nt.hasRetryBtn = lead->hasRetryBtn;
            nt.hasDecideBtn = lead->hasDecideBtn;
        } else {
            if (!titleStr.empty()) nt.titleText = titleStr;
            if (nt.progress > maxSeenProgress) maxSeenProgress = nt.progress;
            if (titleLow.find(L"recycl") != std::wstring::npos) {
                nt.dstFolder = L"Recycle Bin";
                nt.dstDrive = L"Recycle Bin";
            } else if (titleLow.find(L"delet") != std::wstring::npos || titleLow.find(L"hapus") != std::wstring::npos) {
                nt.dstFolder = L"Deleted";
                nt.dstDrive = L"Deleted";
            }
            if (nt.progress >= 0.999f && !nt.isInterrupted) {
                nt.etaText = L"Complete";
                nt.currentFile = L"Finalizing transfer";
                nt.itemsSummary = L"Completed";
            } else if (nt.isPaused && nt.etaText == L"Calculating...") {
                nt.etaText = L"Paused";
            }
        }

        if (nt.jobs.empty()) {
            // Ensure an OperationStatusWindow without matched child tiles still registers as a queueable job.
            JobTelemetry synth;
            synth.jobId = 1ULL ^ hwndMix;
            synth.rawJobId = 1ULL;
            synth.progress = nt.progress;
            synth.speedMBs = nt.speedMBs;
            synth.titleText = nt.titleText;
            synth.srcFolder = nt.srcFolder;
            synth.dstFolder = nt.dstFolder;
            synth.srcDrive = nt.srcDrive;
            synth.dstDrive = nt.dstDrive;
            synth.currentFile = nt.currentFile;
            synth.etaText = nt.etaText;
            synth.itemsSummary = nt.itemsSummary;
            synth.isPaused = nt.isPaused;
            synth.isCalculating = nt.isCalculating;
            synth.isInterrupted = nt.isInterrupted;
            synth.conflictKind = nt.conflictKind;
            nt.jobs.push_back(synth);
        }

        std::vector<JobTelemetry> srcJobs = nt.jobs;
        NativeTelemetry srcSnap = nt;
        {
            std::lock_guard<std::mutex> lk(ctx->bridge->mu);
            ctx->bridge->snap = std::move(nt);
        }
        if (ctx->source) {
            std::lock_guard<std::mutex> lk(g_sessionsMutex);
            if (ctx->source->alive) {
                ctx->source->jobs = std::move(srcJobs);
                ctx->source->latestSnap = std::move(srcSnap);
            }
        }
        if (ctx->overlayHwnd && IsWindow(ctx->overlayHwnd)) {
            PostMessageW(ctx->overlayHwnd, kMsgTelemetryReady, 0, 0);
        }

        if (ctx->bridge->wakeEvent) {
            WaitForSingleObject(ctx->bridge->wakeEvent, 120);
        } else {
            Sleep(120);
        }
    }

    if (suppressedModalHwnd && IsWindow(suppressedModalHwnd)) {
        {
            std::lock_guard<std::mutex> lk(g_sessionsMutex);
            auto itEx = g_preSavedExStyles.find(suppressedModalHwnd);
            if (itEx != g_preSavedExStyles.end()) {
                origModalEx = itEx->second;
                hasOrigModalEx = true;
                g_preSavedExStyles.erase(itEx);
            }
        }
        RemoveNativeVisualSuppression(suppressedModalHwnd, origModalEx, hasOrigModalEx);
    }
    uia.Reset();
    if (SUCCEEDED(hrCo)) {
        CoUninitialize();
    }
    return 0;
}

void CaptureDesktopRegionBlurred(const RECT& monRect, float scale, DialogTheme theme,
                                 int& outMonW, int& outMonH,
                                 std::vector<uint32_t>& outRaw, std::vector<uint32_t>& outBlurred) {
    outRaw.clear();
    outBlurred.clear();
    outMonW = 0;
    outMonH = 0;
    if (theme == DialogTheme::Legacy) return;

    int mw = monRect.right - monRect.left;
    int mh = monRect.bottom - monRect.top;
    if (mw <= 0 || mh <= 0) return;

    HDC sdc = GetDC(nullptr);
    if (!sdc) return;
    HDC capDC = CreateCompatibleDC(sdc);
    BITMAPINFO bmi = {};
    bmi.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
    bmi.bmiHeader.biWidth = mw;
    bmi.bmiHeader.biHeight = -mh;
    bmi.bmiHeader.biPlanes = 1;
    bmi.bmiHeader.biBitCount = 32;
    bmi.bmiHeader.biCompression = BI_RGB;
    void* bits = nullptr;
    HBITMAP capBmp = CreateDIBSection(sdc, &bmi, DIB_RGB_COLORS, &bits, nullptr, 0);
    if (capBmp && bits) {
        HGDIOBJ old = SelectObject(capDC, capBmp);
        BitBlt(capDC, 0, 0, mw, mh, sdc, monRect.left, monRect.top, SRCCOPY);
        const uint32_t* raw = static_cast<const uint32_t*>(bits);

        int bw = (max)(1, mw / 2);
        int bh = (max)(1, mh / 2);
        outRaw.resize(static_cast<size_t>(bw) * bh);
        for (int y = 0; y < bh; ++y) {
            const uint32_t* row = raw + (y * 2) * mw;
            uint32_t* dst = outRaw.data() + static_cast<size_t>(y) * bw;
            for (int x = 0; x < bw; ++x) {
                dst[x] = row[x * 2];
            }
        }
        outMonW = bw;
        outMonH = bh;
        outBlurred = outRaw;
        int blurR = (theme == DialogTheme::Bright)
            ? (max)(6, static_cast<int>(std::round(8.0f * scale)))
            : (max)(4, static_cast<int>(std::round(6.0f * scale)));
        ApplyFrostBlurOnly(outBlurred, bw, bh, blurR, theme == DialogTheme::Bright);

        SelectObject(capDC, old);
        DeleteObject(capBmp);
    }
    DeleteDC(capDC);
    ReleaseDC(nullptr, sdc);
}

class NotificationToastOverlay {
public:
    NotificationToastOverlay(const ModSettings& settings, RECT monRect, float scale, int slotIdx)
        : m_settings(settings), m_monRect(monRect), m_scale(scale), m_slotIdx(slotIdx) {}

    ~NotificationToastOverlay() {
        CleanupD2D();
        CleanupDib();
    }

    void RunLoop() {
        HRESULT hrCo = CoInitializeEx(nullptr, COINIT_APARTMENTTHREADED);
        Gdiplus::GdiplusStartupInput gdiIn;
        ULONG_PTR gdiToken = 0;
        if (Gdiplus::GdiplusStartup(&gdiToken, &gdiIn, nullptr) != Gdiplus::Ok) {
            if (SUCCEEDED(hrCo)) CoUninitialize();
            return;
        }

        InitD2DAndFonts();
        ComputeGeometry();
        if (m_settings.theme != DialogTheme::Legacy) {
            CaptureDesktopRegionBlurred(m_monRect, m_scale, m_settings.theme,
                                        m_monW, m_monH, m_rawMonPixels, m_monPixels);
        }

        HMODULE hMod = nullptr;
        GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS | GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
                           reinterpret_cast<LPCWSTR>(&NotificationToastOverlay::WndProc), &hMod);
        m_hwnd = CreateWindowExW(
            WS_EX_LAYERED | WS_EX_TOPMOST | WS_EX_TOOLWINDOW | WS_EX_NOACTIVATE,
            kToastClassName, L"MCD Notification", WS_POPUP,
            m_winX, m_winY, m_canvasW, m_canvasH,
            nullptr, nullptr, hMod, this);
        if (!m_hwnd) {
            CleanupD2D();
            CleanupDib();
            Gdiplus::GdiplusShutdown(gdiToken);
            if (SUCCEEDED(hrCo)) CoUninitialize();
            return;
        }

        {
            std::lock_guard<std::mutex> lk(g_sessionsMutex);
            g_activeToasts.push_back(m_hwnd);
        }

        if (auto pDwmSet = ResolveDwmSetWindowAttribute()) {
            BOOL disableTrans = TRUE;
            pDwmSet(m_hwnd, 3 /* DWMWA_TRANSITIONS_FORCEDISABLED */, &disableTrans, sizeof(disableTrans));
        }

        m_openAnim = m_settings.enableAnimations ? 0.02f : 1.0f;
        m_bornAt = GetTickCount64();
        m_lastTick = m_bornAt;
        RenderAndPresent();
        SetWindowPos(m_hwnd, HWND_TOPMOST, m_winX, m_winY, m_canvasW, m_canvasH,
                     SWP_NOACTIVATE | SWP_SHOWWINDOW);

        HANDLE hiResTimer = CreateWaitableTimerExW(nullptr, nullptr, CREATE_WAITABLE_TIMER_HIGH_RESOLUTION, TIMER_ALL_ACCESS);
        if (hiResTimer) {
            LARGE_INTEGER due;
            due.QuadPart = -111111LL;
            SetWaitableTimer(hiResTimer, &due, 11, nullptr, nullptr, FALSE);
        } else {
            SetTimer(m_hwnd, 1, 11, nullptr);
        }

        bool running = true;
        while (running && !g_unloading.load()) {
            MSG msg;
            while (PeekMessageW(&msg, nullptr, 0, 0, PM_REMOVE)) {
                if (msg.message == WM_QUIT) {
                    running = false;
                    break;
                }
                TranslateMessage(&msg);
                DispatchMessageW(&msg);
            }
            if (!running || g_unloading.load()) break;

            OnFrame();
            if (hiResTimer) {
                MsgWaitForMultipleObjectsEx(1, &hiResTimer, 20, QS_ALLINPUT, MWMO_INPUTAVAILABLE);
            } else {
                WaitMessage();
            }
        }

        if (hiResTimer) CloseHandle(hiResTimer);
        {
            std::lock_guard<std::mutex> lk(g_sessionsMutex);
            auto it = std::find(g_activeToasts.begin(), g_activeToasts.end(), m_hwnd);
            if (it != g_activeToasts.end()) g_activeToasts.erase(it);
        }
        if (m_hwnd && IsWindow(m_hwnd)) {
            DestroyWindow(m_hwnd);
        }
        m_hwnd = nullptr;

        CleanupD2D();
        CleanupDib();
        Gdiplus::GdiplusShutdown(gdiToken);
        if (SUCCEEDED(hrCo)) CoUninitialize();
    }

    static LRESULT CALLBACK WndProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam) {
        NotificationToastOverlay* self = nullptr;
        if (msg == WM_NCCREATE) {
            auto* cs = reinterpret_cast<CREATESTRUCTW*>(lParam);
            self = reinterpret_cast<NotificationToastOverlay*>(cs->lpCreateParams);
            SetWindowLongPtrW(hwnd, GWLP_USERDATA, reinterpret_cast<LONG_PTR>(self));
        } else {
            self = reinterpret_cast<NotificationToastOverlay*>(GetWindowLongPtrW(hwnd, GWLP_USERDATA));
        }
        if (self) return self->HandleMsg(hwnd, msg, wParam, lParam);
        return DefWindowProcW(hwnd, msg, wParam, lParam);
    }

private:
    ModSettings m_settings;
    RECT m_monRect = {0, 0, 1920, 1080};
    float m_scale = 1.0f;
    int m_slotIdx = 0;

    HWND m_hwnd = nullptr;
    ID2D1Factory* m_d2dFactory = nullptr;
    IDWriteFactory* m_dwriteFactory = nullptr;
    ID2D1DCRenderTarget* m_d2dTarget = nullptr;
    IDWriteTextFormat* m_fmtText = nullptr;

    HDC m_memDC = nullptr;
    HBITMAP m_dibBmp = nullptr;
    HGDIOBJ m_oldBmp = nullptr;
    void* m_dibBits = nullptr;

    std::vector<uint32_t> m_rawMonPixels;
    std::vector<uint32_t> m_monPixels;
    int m_monW = 0;
    int m_monH = 0;

    int m_shadowPad = 14;
    float m_baseW = 240.0f;
    float m_maxW = 266.0f;
    float m_pillH = 42.0f;
    int m_canvasW = 300;
    int m_canvasH = 72;
    int m_winX = 0;
    int m_winY = 0;

    Gdiplus::RectF m_pillRect;
    Gdiplus::RectF m_closeHitRect;
    bool m_hovered = false;
    bool m_hoverClose = false;
    bool m_trackingLeave = false;
    bool m_closing = false;
    float m_hoverAnim = 0.0f;
    float m_openAnim = 0.0f;
    ULONGLONG m_bornAt = 0;
    ULONGLONG m_hoverHoldMs = 0;
    ULONGLONG m_lastTick = 0;

    void InitD2DAndFonts() {
        CleanupD2D();
        if (FAILED(D2D1CreateFactory(D2D1_FACTORY_TYPE_SINGLE_THREADED, &m_d2dFactory))) return;
        DWriteCreateFactory(DWRITE_FACTORY_TYPE_SHARED, __uuidof(IDWriteFactory),
                            reinterpret_cast<IUnknown**>(&m_dwriteFactory));
        D2D1_RENDER_TARGET_PROPERTIES props = D2D1::RenderTargetProperties(
            D2D1_RENDER_TARGET_TYPE_DEFAULT,
            D2D1::PixelFormat(DXGI_FORMAT_B8G8R8A8_UNORM, D2D1_ALPHA_MODE_PREMULTIPLIED));
        m_d2dFactory->CreateDCRenderTarget(&props, &m_d2dTarget);
        if (m_d2dTarget) m_d2dTarget->SetDpi(96.0f, 96.0f);

        if (m_dwriteFactory) {
            std::wstring fontName = L"Segoe UI";
            ComPtr<IDWriteFontCollection> sysFonts;
            if (SUCCEEDED(m_dwriteFactory->GetSystemFontCollection(sysFonts.Put(), FALSE)) && sysFonts) {
                auto hasFont = [&](const wchar_t* name) -> bool {
                    if (!name || !name[0]) return false;
                    UINT32 idx = 0;
                    BOOL exists = FALSE;
                    return SUCCEEDED(sysFonts->FindFamilyName(name, &idx, &exists)) && exists;
                };
                if (!m_settings.customFont.empty() && hasFont(m_settings.customFont.c_str())) {
                    fontName = m_settings.customFont;
                } else if (hasFont(L"Segoe UI Variable Text")) {
                    fontName = L"Segoe UI Variable Text";
                }
            }
            if (FAILED(m_dwriteFactory->CreateTextFormat(
                    fontName.c_str(), nullptr, DWRITE_FONT_WEIGHT_SEMI_BOLD,
                    DWRITE_FONT_STYLE_NORMAL, DWRITE_FONT_STRETCH_NORMAL,
                    14.5f * m_scale, L"en-us", &m_fmtText))) {
                m_dwriteFactory->CreateTextFormat(
                    L"Segoe UI", nullptr, DWRITE_FONT_WEIGHT_SEMI_BOLD,
                    DWRITE_FONT_STYLE_NORMAL, DWRITE_FONT_STRETCH_NORMAL,
                    14.5f * m_scale, L"en-us", &m_fmtText);
            }
            if (m_fmtText) {
                m_fmtText->SetTextAlignment(DWRITE_TEXT_ALIGNMENT_LEADING);
                m_fmtText->SetParagraphAlignment(DWRITE_PARAGRAPH_ALIGNMENT_CENTER);
                m_fmtText->SetWordWrapping(DWRITE_WORD_WRAPPING_NO_WRAP);
            }
        }
    }

    void CleanupD2D() {
        if (m_fmtText) { m_fmtText->Release(); m_fmtText = nullptr; }
        if (m_d2dTarget) { m_d2dTarget->Release(); m_d2dTarget = nullptr; }
        if (m_dwriteFactory) { m_dwriteFactory->Release(); m_dwriteFactory = nullptr; }
        if (m_d2dFactory) { m_d2dFactory->Release(); m_d2dFactory = nullptr; }
    }

    void CleanupDib() {
        if (m_memDC) {
            if (m_oldBmp) SelectObject(m_memDC, m_oldBmp);
            if (m_dibBmp) DeleteObject(m_dibBmp);
            DeleteDC(m_memDC);
            m_memDC = nullptr;
            m_dibBmp = nullptr;
            m_oldBmp = nullptr;
            m_dibBits = nullptr;
        }
    }

    float MeasureTextW(const std::wstring& txt) const {
        if (!m_dwriteFactory || !m_fmtText || txt.empty()) return 155.0f * m_scale;
        ComPtr<IDWriteTextLayout> layout;
        if (SUCCEEDED(m_dwriteFactory->CreateTextLayout(
                txt.c_str(), static_cast<UINT32>(txt.size()), m_fmtText, 1000.0f, 80.0f, layout.Put())) && layout) {
            DWRITE_TEXT_METRICS tm = {};
            if (SUCCEEDED(layout->GetMetrics(&tm))) return tm.widthIncludingTrailingWhitespace;
        }
        return 155.0f * m_scale;
    }

    void ComputeGeometry() {
        m_shadowPad = static_cast<int>(std::round(14.0f * m_scale));
        float textW = MeasureTextW(L"Operation is complete!");
        m_pillH = 42.0f * m_scale;
        m_baseW = std::ceil(14.0f * m_scale + 20.0f * m_scale + 10.0f * m_scale + textW + 18.0f * m_scale);
        m_maxW = m_baseW + 24.0f * m_scale;
        m_canvasW = static_cast<int>(std::ceil(m_maxW)) + m_shadowPad * 2;
        m_canvasH = static_cast<int>(std::ceil(m_pillH)) + m_shadowPad * 2;

        CleanupDib();
        HDC sdc = GetDC(nullptr);
        m_memDC = CreateCompatibleDC(sdc);
        BITMAPINFO bmi = {};
        bmi.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
        bmi.bmiHeader.biWidth = m_canvasW;
        bmi.bmiHeader.biHeight = -m_canvasH;
        bmi.bmiHeader.biPlanes = 1;
        bmi.bmiHeader.biBitCount = 32;
        bmi.bmiHeader.biCompression = BI_RGB;
        m_dibBmp = CreateDIBSection(sdc, &bmi, DIB_RGB_COLORS, &m_dibBits, nullptr, 0);
        if (m_dibBmp) m_oldBmp = SelectObject(m_memDC, m_dibBmp);
        ReleaseDC(nullptr, sdc);

        MONITORINFO mi = {};
        mi.cbSize = sizeof(mi);
        HMONITOR hMon = MonitorFromRect(&m_monRect, MONITOR_DEFAULTTONEAREST);
        RECT work = m_monRect;
        if (GetMonitorInfoW(hMon, &mi)) work = mi.rcWork;

        int margin = static_cast<int>(std::round(18.0f * m_scale));
        int slotOffset = m_slotIdx * static_cast<int>(std::round(50.0f * m_scale));
        int baseSpanW = static_cast<int>(std::round(m_baseW));

        switch (m_settings.mcdNotificationPos) {
            case NotificationPos::LeftTop:
            case NotificationPos::LeftBottom:
                m_winX = work.left + margin - m_shadowPad;
                break;
            case NotificationPos::RightTop:
            case NotificationPos::RightBottom:
                m_winX = work.right - margin - static_cast<int>(std::ceil(m_maxW)) - m_shadowPad;
                break;
            case NotificationPos::MiddleTop:
            case NotificationPos::MiddleBottom:
            default:
                m_winX = work.left + (work.right - work.left - m_canvasW) / 2;
                (void)baseSpanW;
                break;
        }
        bool isBottom = (m_settings.mcdNotificationPos == NotificationPos::LeftBottom ||
                         m_settings.mcdNotificationPos == NotificationPos::MiddleBottom ||
                         m_settings.mcdNotificationPos == NotificationPos::RightBottom);
        if (isBottom) {
            m_winY = work.bottom - margin - static_cast<int>(std::ceil(m_pillH)) - m_shadowPad - slotOffset;
        } else {
            // Leave headroom when a custom desktop top bar leaves work.top at monitor top.
            int topMargin = (work.top == m_monRect.top) ? static_cast<int>(std::round(48.0f * m_scale)) : margin;
            m_winY = work.top + topMargin - m_shadowPad + slotOffset;
        }
    }

    void OnFrame() {
        ULONGLONG now = GetTickCount64();
        float dt = ClampF(static_cast<float>(now - m_lastTick) / 1000.0f, 0.001f, 0.05f);
        m_lastTick = now;

        if (m_hovered && !m_closing) {
            m_hoverHoldMs += static_cast<ULONGLONG>(dt * 1000.0f);
        }
        if (!m_closing && !m_hovered && (now - m_bornAt - (min)(now - m_bornAt, m_hoverHoldMs)) >= 4000ULL) {
            m_closing = true;
        }

        float targetHover = m_hovered ? 1.0f : 0.0f;
        float kHover = m_settings.enableAnimations ? (1.0f - std::exp(-dt * 20.0f)) : 1.0f;
        m_hoverAnim += (targetHover - m_hoverAnim) * kHover;
        if (std::fabs(m_hoverAnim - targetHover) < 0.004f) m_hoverAnim = targetHover;

        float targetOpen = m_closing ? 0.0f : 1.0f;
        float kOpen = m_settings.enableAnimations ? (1.0f - std::exp(-dt * 18.0f)) : 1.0f;
        m_openAnim += (targetOpen - m_openAnim) * kOpen;

        if (m_closing && m_openAnim < 0.02f) {
            PostQuitMessage(0);
            return;
        }
        RenderAndPresent();
    }

    void RenderAndPresent() {
        if (!m_hwnd || !m_dibBits) return;
        memset(m_dibBits, 0, static_cast<size_t>(m_canvasW) * m_canvasH * 4);
        Gdiplus::Bitmap canvas(m_canvasW, m_canvasH, m_canvasW * 4, PixelFormat32bppPARGB, static_cast<BYTE*>(m_dibBits));
        Gdiplus::Graphics g(&canvas);
        g.SetSmoothingMode(Gdiplus::SmoothingModeHighQuality);
        g.SetPixelOffsetMode(Gdiplus::PixelOffsetModeHighQuality);

        float hEase = EaseOutCubic(m_hoverAnim);
        float extraW = (m_maxW - m_baseW) * hEase;
        float curW = m_baseW + extraW;

        float px = static_cast<float>(m_shadowPad);
        if (m_settings.mcdNotificationPos == NotificationPos::MiddleTop ||
            m_settings.mcdNotificationPos == NotificationPos::MiddleBottom) {
            px = static_cast<float>(m_shadowPad) + (m_maxW - curW) * 0.5f;
        } else if (m_settings.mcdNotificationPos == NotificationPos::RightTop ||
                   m_settings.mcdNotificationPos == NotificationPos::RightBottom) {
            px = static_cast<float>(m_shadowPad) + (m_maxW - curW);
        }
        float py = static_cast<float>(m_shadowPad);
        m_pillRect = Gdiplus::RectF(px, py, curW, m_pillH);

        float r = m_pillH * 0.5f;
        bool light = (m_settings.theme == DialogTheme::WindowsGlassLight || m_settings.theme == DialogTheme::Bright);
        bool glass = (m_settings.theme == DialogTheme::WindowsGlassDark || m_settings.theme == DialogTheme::WindowsGlassLight);

        DrawSoftDropShadow(g, m_pillRect.X, m_pillRect.Y, m_pillRect.Width, m_pillRect.Height, r, light ? 0.50f : 0.85f);

        Gdiplus::GraphicsPath pillPath;
        AddRoundRectPath(pillPath, m_pillRect.X, m_pillRect.Y, m_pillRect.Width, m_pillRect.Height, r);

        if (glass && !m_monPixels.empty()) {
            int bw = (max)(1, static_cast<int>(std::ceil(m_pillRect.Width)));
            int bh = (max)(1, static_cast<int>(std::ceil(m_pillRect.Height)));
            std::vector<uint32_t> glassPx;
            BuildFigmaGlassBuffer(glassPx, bw, bh, r, m_scale,
                                  static_cast<float>(m_winX) + m_pillRect.X,
                                  static_cast<float>(m_winY) + m_pillRect.Y,
                                  m_monRect, m_rawMonPixels, m_monPixels, m_monW, m_monH,
                                  m_settings.theme, m_settings.transparentPercent);
            if (!glassPx.empty()) {
                Gdiplus::Bitmap gBmp(bw, bh, bw * 4, PixelFormat32bppPARGB, reinterpret_cast<BYTE*>(glassPx.data()));
                auto st = g.Save();
                g.SetClip(&pillPath);
                g.DrawImage(&gBmp, m_pillRect.X, m_pillRect.Y, static_cast<float>(bw), static_cast<float>(bh));
                g.Restore(st);
            }
        } else if (m_settings.theme == DialogTheme::Legacy) {
            Gdiplus::SolidBrush fill(Gdiplus::Color(246, 17, 18, 20));
            g.FillPath(&fill, &pillPath);
        } else if (m_settings.theme == DialogTheme::Bright) {
            Gdiplus::SolidBrush fill(Gdiplus::Color(242, 246, 248, 250));
            g.FillPath(&fill, &pillPath);
        } else {
            Gdiplus::SolidBrush fill(light ? Gdiplus::Color(218, 240, 245, 250) : Gdiplus::Color(224, 18, 20, 26));
            g.FillPath(&fill, &pillPath);
        }
        DrawGlassCardRim(g, pillPath, m_pillRect, m_settings.theme, 1.0f);

        // Minimalist circle checkmark badge (white on Glass themes, emerald green on Solid themes).
        float iconSz = 19.0f * m_scale;
        float iconX = m_pillRect.X + 13.0f * m_scale;
        float iconY = m_pillRect.Y + (m_pillRect.Height - iconSz) * 0.5f;
        Gdiplus::Color iconCol = glass
            ? (light ? Gdiplus::Color(255, 18, 21, 24) : Gdiplus::Color(255, 248, 250, 252))
            : (light ? Gdiplus::Color(255, 4, 120, 87) : Gdiplus::Color(255, 16, 217, 106));
        Gdiplus::Pen chkPen(iconCol, 1.65f * m_scale);
        chkPen.SetStartCap(Gdiplus::LineCapRound);
        chkPen.SetEndCap(Gdiplus::LineCapRound);
        chkPen.SetLineJoin(Gdiplus::LineJoinRound);
        g.DrawEllipse(&chkPen, iconX, iconY, iconSz, iconSz);
        Gdiplus::PointF chkPts[3] = {
            Gdiplus::PointF(iconX + iconSz * 0.29f, iconY + iconSz * 0.52f),
            Gdiplus::PointF(iconX + iconSz * 0.45f, iconY + iconSz * 0.68f),
            Gdiplus::PointF(iconX + iconSz * 0.72f, iconY + iconSz * 0.35f)
        };
        g.DrawLines(&chkPen, chkPts, 3);

        // Hover-only X close button sliding smoothly from right to left inside the pill.
        m_closeHitRect = Gdiplus::RectF(0, 0, 0, 0);
        if (hEase > 0.01f) {
            auto stX = g.Save();
            g.SetClip(&pillPath);
            float xc = m_pillRect.GetRight() - 18.0f * m_scale + (1.0f - hEase) * 14.0f * m_scale;
            float yc = m_pillRect.Y + m_pillRect.Height * 0.5f;
            m_closeHitRect = Gdiplus::RectF(xc - 13.0f * m_scale, yc - 13.0f * m_scale, 26.0f * m_scale, 26.0f * m_scale);

            BYTE xa = static_cast<BYTE>(ClampF(hEase * (m_hoverClose ? 255.0f : 195.0f), 0.0f, 255.0f));
            if (m_hoverClose) {
                Gdiplus::SolidBrush xHoverBg(light ? Gdiplus::Color(static_cast<BYTE>(34 * hEase), 18, 21, 24)
                                                   : Gdiplus::Color(static_cast<BYTE>(40 * hEase), 255, 255, 255));
                g.FillEllipse(&xHoverBg, xc - 10.0f * m_scale, yc - 10.0f * m_scale, 20.0f * m_scale, 20.0f * m_scale);
            }
            Gdiplus::Pen xPen(light ? Gdiplus::Color(xa, 18, 21, 24) : Gdiplus::Color(xa, 245, 247, 250), 1.65f * m_scale);
            xPen.SetStartCap(Gdiplus::LineCapRound);
            xPen.SetEndCap(Gdiplus::LineCapRound);
            float d = 4.2f * m_scale;
            g.DrawLine(&xPen, xc - d, yc - d, xc + d, yc + d);
            g.DrawLine(&xPen, xc + d, yc - d, xc - d, yc + d);
            g.Restore(stX);
        }

        g.Flush(Gdiplus::FlushIntentionSync);

        if (m_d2dTarget && m_fmtText) {
            RECT brc = {0, 0, m_canvasW, m_canvasH};
            if (SUCCEEDED(m_d2dTarget->BindDC(m_memDC, &brc))) {
                m_d2dTarget->BeginDraw();
                m_d2dTarget->SetTextAntialiasMode(D2D1_TEXT_ANTIALIAS_MODE_GRAYSCALE);
                ComPtr<ID2D1SolidColorBrush> br;
                D2D1_COLOR_F tc = light ? D2D1::ColorF(0.07f, 0.08f, 0.095f, 1.0f) : D2D1::ColorF(1.0f, 1.0f, 1.0f, 1.0f);
                if (SUCCEEDED(m_d2dTarget->CreateSolidColorBrush(tc, br.Put())) && br) {
                    float tx = iconX + iconSz + 10.0f * m_scale;
                    float tw = (max)(20.0f * m_scale, m_baseW - (tx - m_pillRect.X) - 10.0f * m_scale);
                    D2D1_RECT_F dr = D2D1::RectF(tx, m_pillRect.Y, tx + tw, m_pillRect.GetBottom());
                    static const wchar_t kMsg[] = L"Operation is complete!";
                    m_d2dTarget->DrawTextW(kMsg, static_cast<UINT32>(wcslen(kMsg)), m_fmtText, dr, br.Get(),
                                           D2D1_DRAW_TEXT_OPTIONS_CLIP);
                }
                if (m_d2dTarget->EndDraw() == D2DERR_RECREATE_TARGET) {
                    InitD2DAndFonts();
                }
            }
        }

        float ease = m_settings.enableAnimations ? EaseOutCubic(ClampF(m_openAnim, 0.0f, 1.0f)) : 1.0f;
        float slideY = m_settings.enableAnimations ? ((1.0f - ease) * 10.0f * m_scale) : 0.0f;
        BYTE alpha = static_cast<BYTE>(ease * 255.0f);
        POINT ptSrc = {0, 0};
        POINT ptDst = {m_winX, m_winY - static_cast<int>(std::round(slideY))};
        SIZE szWnd = {m_canvasW, m_canvasH};
        BLENDFUNCTION blend = {AC_SRC_OVER, 0, alpha, AC_SRC_ALPHA};
        HDC sdc = GetDC(nullptr);
        UpdateLayeredWindow(m_hwnd, sdc, &ptDst, &szWnd, m_memDC, &ptSrc, 0, &blend, ULW_ALPHA);
        ReleaseDC(nullptr, sdc);
    }

    LRESULT HandleMsg(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam) {
        switch (msg) {
            case kMsgForceExit:
                PostQuitMessage(0);
                return 0;
            case WM_MOUSEMOVE: {
                float mx = static_cast<float>(GET_X_LPARAM(lParam));
                float my = static_cast<float>(GET_Y_LPARAM(lParam));
                if (!m_trackingLeave) {
                    TRACKMOUSEEVENT tme = {sizeof(tme), TME_LEAVE, hwnd, 0};
                    TrackMouseEvent(&tme);
                    m_trackingLeave = true;
                }
                bool overPill = m_pillRect.Contains(mx, my) == TRUE;
                m_hovered = overPill;
                m_hoverClose = m_closeHitRect.Width > 1.0f && m_closeHitRect.Contains(mx, my);
                SetCursor(LoadCursorW(nullptr, reinterpret_cast<LPCWSTR>(m_hoverClose ? IDC_HAND : IDC_ARROW)));
                return 0;
            }
            case WM_MOUSELEAVE:
                m_trackingLeave = false;
                m_hovered = false;
                m_hoverClose = false;
                return 0;
            case WM_LBUTTONDOWN: {
                float mx = static_cast<float>(GET_X_LPARAM(lParam));
                float my = static_cast<float>(GET_Y_LPARAM(lParam));
                if (m_closeHitRect.Width > 1.0f && m_closeHitRect.Contains(mx, my)) {
                    m_closing = true;
                }
                return 0;
            }
        }
        return DefWindowProcW(hwnd, msg, wParam, lParam);
    }
};

DWORD WINAPI ToastThreadProc(LPVOID param) {
    struct Arg {
        ModSettings settings;
        RECT monRect;
        float scale;
        int slotIdx;
    };
    std::unique_ptr<Arg> arg(reinterpret_cast<Arg*>(param));
    NotificationToastOverlay toast(arg->settings, arg->monRect, arg->scale, arg->slotIdx);
    toast.RunLoop();
    g_nextToastSlot.fetch_sub(1);
    return 0;
}

DWORD WINAPI WindowsBalloonThreadProc(LPVOID) {
    std::lock_guard<std::mutex> balloonLk(g_balloonMutex);
    if (g_unloading.load()) return 0;

    HMODULE hMod = nullptr;
    GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS | GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
                       reinterpret_cast<LPCWSTR>(&WindowsBalloonThreadProc), &hMod);
    HWND hMsg = CreateWindowExW(WS_EX_TOOLWINDOW, L"STATIC", L"MCD_NotifHost", WS_POPUP,
                                0, 0, 0, 0, nullptr, nullptr, hMod, nullptr);
    if (!hMsg) return 0;

    static constexpr UINT kFixedNotifUid = 5001u;

    NOTIFYICONDATAW nid = {};
    nid.cbSize = sizeof(nid);
    nid.hWnd = hMsg;
    nid.uID = kFixedNotifUid;
    nid.uFlags = NIF_ICON | NIF_TIP;
    nid.hIcon = g_hIconSmall ? g_hIconSmall : LoadIconW(nullptr, reinterpret_cast<LPCWSTR>(IDI_INFORMATION));
    wcsncpy_s(nid.szTip, L"MCD | Modern Copy Dialog", _TRUNCATE);

    if (Shell_NotifyIconW(NIM_ADD, &nid)) {
        nid.uVersion = NOTIFYICON_VERSION_4;
        Shell_NotifyIconW(NIM_SETVERSION, &nid);

        NOTIFYICONDATAW mod = {};
        mod.cbSize = sizeof(mod);
        mod.hWnd = hMsg;
        mod.uID = kFixedNotifUid;
        mod.uFlags = NIF_INFO;
        mod.dwInfoFlags = NIIF_INFO;
        wcsncpy_s(mod.szInfoTitle, L"MCD", _TRUNCATE);
        wcsncpy_s(mod.szInfo, L"Operation is complete!", _TRUNCATE);
        Shell_NotifyIconW(NIM_MODIFY, &mod);

        ULONGLONG startTick = GetTickCount64();
        while (!g_unloading.load()) {
            ULONGLONG elapsed = GetTickCount64() - startTick;
            if (elapsed >= 6000ULL) break;
            DWORD rem = static_cast<DWORD>(6000ULL - elapsed);
            DWORD wr = g_stopEvent
                ? MsgWaitForMultipleObjects(1, &g_stopEvent, FALSE, rem, QS_ALLINPUT)
                : MsgWaitForMultipleObjects(0, nullptr, FALSE, rem, QS_ALLINPUT);
            if (g_stopEvent && wr == WAIT_OBJECT_0) break;
            MSG m;
            while (PeekMessageW(&m, nullptr, 0, 0, PM_REMOVE)) {
                TranslateMessage(&m);
                DispatchMessageW(&m);
            }
        }
        Shell_NotifyIconW(NIM_DELETE, &nid);
    }
    DestroyWindow(hMsg);
    return 0;
}

void RegisterTrackedThread(HANDLE th) {
    if (!th) return;
    std::lock_guard<std::mutex> lk(g_sessionsMutex);
    for (auto it = g_overlayThreads.begin(); it != g_overlayThreads.end();) {
        if (WaitForSingleObject(*it, 0) == WAIT_OBJECT_0) {
            CloseHandle(*it);
            it = g_overlayThreads.erase(it);
        } else {
            ++it;
        }
    }
    g_overlayThreads.push_back(th);
}

void DispatchJobCompletionNotification(const ModSettings& settings, const RECT& monRect, float scale) {
    if (g_unloading.load()) return;

    // Windows Default Notification suppresses MCD Notification when both are enabled.
    if (settings.windowsNotification) {
        HANDLE wth = CreateThread(nullptr, 0, WindowsBalloonThreadProc, nullptr, 0, nullptr);
        if (wth) {
            RegisterTrackedThread(wth);
        }
        return;
    }

    if (settings.mcdNotification) {
        int slot = g_nextToastSlot.fetch_add(1);
        if (slot < 0) {
            g_nextToastSlot.store(1);
            slot = 0;
        }
        struct Arg {
            ModSettings settings;
            RECT monRect;
            float scale;
            int slotIdx;
        };
        auto* arg = new Arg{settings, monRect, scale, slot % 5};
        HANDLE th = CreateThread(nullptr, 0, ToastThreadProc, arg, 0, nullptr);
        if (th) {
            RegisterTrackedThread(th);
        } else {
            delete arg;
            g_nextToastSlot.fetch_sub(1);
        }
    }
}

bool AttachSecondaryNativeSource(HWND hwnd, HWND masterHwnd, const std::shared_ptr<SessionRecord>& rec) {
    if (g_unloading.load() || !hwnd || !IsWindow(hwnd) || !masterHwnd || !IsWindow(masterHwnd) || !rec) return false;
    rec->overlayHwnd.store(masterHwnd);
    SuppressNativeWindowVisual(rec);

    auto src = std::make_shared<ActiveNativeSource>();
    src->rec = rec;
    src->bridge = std::make_shared<SharedNativeBridge>();
    src->bridge->wakeEvent = CreateEventW(nullptr, FALSE, FALSE, nullptr);
    src->alive = true;

    std::lock_guard<std::mutex> lk(g_sessionsMutex);
    if (g_unloading.load()) return false;
    g_nativeSources[hwnd] = src;

    auto* wctx = new UiaWorkerCtx{hwnd, masterHwnd, rec, src->bridge, src};
    HANDLE wth = CreateThread(nullptr, 0, UiaWorkerThreadProc, wctx, 0, nullptr);
    if (!wth) {
        delete wctx;
        g_nativeSources.erase(hwnd);
        return false;
    }
    HANDLE dupWorker = nullptr;
    DuplicateHandle(GetCurrentProcess(), wth, GetCurrentProcess(), &dupWorker, 0, FALSE, DUPLICATE_SAME_ACCESS);
    src->workerThread = dupWorker;
    for (auto it = g_workerThreads.begin(); it != g_workerThreads.end();) {
        if (WaitForSingleObject(*it, 0) == WAIT_OBJECT_0) {
            CloseHandle(*it);
            it = g_workerThreads.erase(it);
        } else {
            ++it;
        }
    }
    g_workerThreads.push_back(wth);
    return true;
}

Gdiplus::Color SamplePrismColor(float phase, BYTE alpha) {
    static constexpr uint8_t pal[8][3] = {
        {255, 255, 255}, // specular white
        {56, 232, 255},  // cyan
        {59, 130, 246},  // electric blue
        {139, 92, 246},  // violet
        {236, 72, 153},  // magenta
        {255, 94, 58},   // vibrant orange
        {255, 209, 102}, // solar gold
        {255, 255, 255}, // wrap white
    };
    float u = std::fmod(phase, 1.0f);
    if (u < 0.0f) u += 1.0f;
    float scaled = u * 7.0f;
    int idx = static_cast<int>(scaled);
    float t = scaled - static_cast<float>(idx);
    const int idx2 = (idx + 1) % 8;
    uint8_t r = static_cast<uint8_t>(pal[idx % 8][0] + (pal[idx2][0] - pal[idx % 8][0]) * t);
    uint8_t gr = static_cast<uint8_t>(pal[idx % 8][1] + (pal[idx2][1] - pal[idx % 8][1]) * t);
    uint8_t b = static_cast<uint8_t>(pal[idx % 8][2] + (pal[idx2][2] - pal[idx % 8][2]) * t);
    return Gdiplus::Color(alpha, r, gr, b);
}

class MonitorEdgeGlowOverlay {
public:
    ~MonitorEdgeGlowOverlay() {
        Destroy();
    }

    bool IsCreated() const {
        return m_created;
    }

    void EnsureCreated(const RECT& monRect, float scale) {
        int mw = monRect.right - monRect.left;
        int mh = monRect.bottom - monRect.top;
        if (mw <= 64 || mh <= 64) return;
        int t = (max)(16, static_cast<int>(std::round(28.0f * scale)));
        if (m_created && EqualRect(&m_monRect, &monRect) && m_thick == t) return;

        Destroy();
        m_monRect = monRect;
        m_thick = t;
        int midH = (max)(1, mh - t * 2);

        HMODULE hMod = nullptr;
        GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS | GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
                           reinterpret_cast<LPCWSTR>(&SamplePrismColor), &hMod);

        struct StripSpec {
            int x;
            int y;
            int w;
            int h;
        };
        StripSpec specs[4] = {
            {monRect.left, monRect.top, mw, t},                  // Top
            {monRect.left, monRect.bottom - t, mw, t},           // Bottom
            {monRect.left, monRect.top + t, t, midH},            // Left
            {monRect.right - t, monRect.top + t, t, midH},       // Right
        };

        HDC sdc = GetDC(nullptr);
        bool allOk = true;
        for (int i = 0; i < 4; ++i) {
            Strip& st = m_strips[i];
            st.x = specs[i].x;
            st.y = specs[i].y;
            st.w = specs[i].w;
            st.h = specs[i].h;
            st.hwnd = CreateWindowExW(
                WS_EX_LAYERED | WS_EX_TRANSPARENT | WS_EX_TOOLWINDOW | WS_EX_NOACTIVATE | WS_EX_TOPMOST,
                kEdgeGlowClassName, L"", WS_POPUP,
                st.x, st.y, st.w, st.h,
                nullptr, nullptr, hMod, nullptr);
            if (!st.hwnd) {
                allOk = false;
                break;
            }
            st.memDC = CreateCompatibleDC(sdc);
            BITMAPINFO bmi = {};
            bmi.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
            bmi.bmiHeader.biWidth = st.w;
            bmi.bmiHeader.biHeight = -st.h;
            bmi.bmiHeader.biPlanes = 1;
            bmi.bmiHeader.biBitCount = 32;
            bmi.bmiHeader.biCompression = BI_RGB;
            st.bmp = CreateDIBSection(sdc, &bmi, DIB_RGB_COLORS, &st.bits, nullptr, 0);
            if (!st.memDC || !st.bmp || !st.bits) {
                allOk = false;
                break;
            }
            st.oldBmp = SelectObject(st.memDC, st.bmp);
            ShowWindow(st.hwnd, SW_SHOWNOACTIVATE);
            SetWindowPos(st.hwnd, HWND_TOPMOST, st.x, st.y, st.w, st.h,
                         SWP_NOACTIVATE | SWP_SHOWWINDOW);
        }
        ReleaseDC(nullptr, sdc);

        if (!allOk) {
            Destroy();
            return;
        }
        m_created = true;
        m_lastPaintTick = 0;
    }

    void Destroy() {
        for (int i = 0; i < 4; ++i) {
            Strip& st = m_strips[i];
            if (st.hwnd && IsWindow(st.hwnd)) {
                DestroyWindow(st.hwnd);
            }
            if (st.memDC) {
                if (st.oldBmp) SelectObject(st.memDC, st.oldBmp);
                if (st.bmp) DeleteObject(st.bmp);
                DeleteDC(st.memDC);
            }
            st = Strip{};
        }
        m_created = false;
        m_lastPaintTick = 0;
    }

    bool SetCaptureExcluded(bool excluded) const {
        if (!m_created) return true;
        bool ok = true;
        for (int i = 0; i < 4; ++i) {
            if (m_strips[i].hwnd && IsWindow(m_strips[i].hwnd)) {
                if (!ApplyDisplayCaptureAffinity(m_strips[i].hwnd, excluded)) {
                    ok = false;
                }
            }
        }
        return ok;
    }

    void UpdateAndPresent(float clockSec, float masterFade, bool forceRedraw = false) {
        if (!m_created || m_thick <= 0) return;
        ULONGLONG now = GetTickCount64();
        if (!forceRedraw && m_lastPaintTick != 0 && (now - m_lastPaintTick) < 33ULL) return;
        m_lastPaintTick = now;

        const int mw = m_monRect.right - m_monRect.left;
        const int mh = m_monRect.bottom - m_monRect.top;
        const float fw = static_cast<float>(mw);
        const float fh = static_cast<float>(mh);
        const float fT = static_cast<float>(m_thick);
        const float perimLen = 2.0f * (fw + fh);
        const float shift = std::fmod(clockSec * 0.14f, 1.0f);
        const BYTE masterA = static_cast<BYTE>(ClampF(masterFade, 0.0f, 1.0f) * 255.0f);

        auto writeStripPx = [&](uint32_t& outPx, float distEdge, float perimPos) {
            float u = ClampF(distEdge / fT, 0.0f, 1.0f);
            // Smooth 30% overall transparency inward glow without any hard cutoff or dark drop shadow.
            float u1 = 1.0f - u;
            float fall = u1 * u1 * (0.35f + 0.65f * u1);
            float coreRim = (u < 0.12f) ? ((1.0f - u / 0.12f) * 0.06f) : 0.0f;
            float aNorm = ClampF(fall * 0.24f + coreRim, 0.0f, 0.30f);
            if (aNorm <= 0.002f) {
                outPx = 0u;
                return;
            }
            Gdiplus::Color col = SamplePrismColor((perimPos / perimLen) * 1.65f + shift, 255);
            uint32_t a = static_cast<uint32_t>(ClampF(aNorm * 255.0f + 0.5f, 0.0f, 77.0f));
            uint32_t r = (static_cast<uint32_t>(col.GetR()) * a + 127u) / 255u;
            uint32_t g = (static_cast<uint32_t>(col.GetG()) * a + 127u) / 255u;
            uint32_t b = (static_cast<uint32_t>(col.GetB()) * a + 127u) / 255u;
            outPx = (a << 24) | (r << 16) | (g << 8) | b;
        };

        HDC sdc = GetDC(nullptr);
        for (int i = 0; i < 4; ++i) {
            Strip& st = m_strips[i];
            if (!st.hwnd || !st.bits) continue;
            uint32_t* px = static_cast<uint32_t*>(st.bits);

            for (int y = 0; y < st.h; ++y) {
                uint32_t* row = px + static_cast<size_t>(y) * st.w;
                float py = static_cast<float>(y) + 0.5f;
                for (int x = 0; x < st.w; ++x) {
                    float pxF = static_cast<float>(x) + 0.5f;
                    float distEdge = fT;
                    float perimPos = 0.0f;
                    if (i == 0) {
                        float dL = pxF;
                        float dR = fw - pxF;
                        distEdge = (min)(py, (min)(dL, dR));
                        perimPos = pxF;
                    } else if (i == 1) {
                        float dB = fT - py;
                        float dL = pxF;
                        float dR = fw - pxF;
                        distEdge = (min)(dB, (min)(dL, dR));
                        perimPos = fw + fh + (fw - pxF);
                    } else if (i == 2) {
                        distEdge = pxF;
                        perimPos = fw + fh + fw + (fh - (fT + py));
                    } else {
                        distEdge = fT - pxF;
                        perimPos = fw + (fT + py);
                    }
                    writeStripPx(row[x], distEdge, perimPos);
                }
            }

            POINT ptSrc = {0, 0};
            POINT ptDst = {st.x, st.y};
            SIZE sz = {st.w, st.h};
            BLENDFUNCTION bl = {};
            bl.BlendOp = AC_SRC_OVER;
            bl.SourceConstantAlpha = masterA;
            bl.AlphaFormat = AC_SRC_ALPHA;
            UpdateLayeredWindow(st.hwnd, sdc, &ptDst, &sz, st.memDC, &ptSrc, 0, &bl, ULW_ALPHA);
        }
        ReleaseDC(nullptr, sdc);
    }

private:
    struct Strip {
        HWND hwnd = nullptr;
        HDC memDC = nullptr;
        HBITMAP bmp = nullptr;
        HGDIOBJ oldBmp = nullptr;
        void* bits = nullptr;
        int x = 0;
        int y = 0;
        int w = 0;
        int h = 0;
    };

    Strip m_strips[4];
    RECT m_monRect = {};
    int m_thick = 0;
    bool m_created = false;
    ULONGLONG m_lastPaintTick = 0;
};

class DialogOverlay {
public:
    DialogOverlay(std::shared_ptr<SessionRecord> rec, const ModSettings& settings)
        : m_rec(std::move(rec)), m_settings(settings) {
        m_detailsOpen = m_settings.defaultExpanded;
        m_speedHistory.assign(16, 0.0f);
    }

    ~DialogOverlay() {
        CleanupD2DResources();
        CleanupDib();
    }

    void RunLoop() {
        HRESULT hrCo = CoInitializeEx(nullptr, COINIT_APARTMENTTHREADED);
        Gdiplus::GdiplusStartupInput gdiIn;
        ULONG_PTR gdiToken = 0;
        if (Gdiplus::GdiplusStartup(&gdiToken, &gdiIn, nullptr) != Gdiplus::Ok) {
            if (SUCCEEDED(hrCo)) CoUninitialize();
            return;
        }

        SuppressNativeWindowVisual(m_rec);

        ComputeMonitorAndScale();
        InitDirect2DAndFonts();
        ComputeMetrics();
        CaptureMonitorSnapshotIfNeeded();

        HMODULE hMod = nullptr;
        GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS | GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
                           reinterpret_cast<LPCWSTR>(&DialogOverlay::WndProc), &hMod);

        DWORD style = WS_POPUP | WS_MINIMIZEBOX | WS_SYSMENU;
        DWORD exStyle = WS_EX_LAYERED | WS_EX_APPWINDOW | WS_EX_TOPMOST;
        std::wstring cap = L"Copying items - MCD";

        m_hwnd = CreateWindowExW(
            exStyle, kOverlayClassName, cap.c_str(), style,
            m_winX, m_winY, m_canvasW, m_canvasH,
            nullptr, nullptr, hMod, this);

        if (!m_hwnd) {
            {
                std::lock_guard<std::mutex> lk(g_sessionsMutex);
                g_masterSpawning = false;
                g_pendingAttachQueue.clear();
            }
            RestoreNativeWindowState(m_rec);
            CleanupD2DResources();
            CleanupDib();
            Gdiplus::GdiplusShutdown(gdiToken);
            if (SUCCEEDED(hrCo)) CoUninitialize();
            return;
        }

        if (g_hIconBig) SendMessageW(m_hwnd, WM_SETICON, ICON_BIG, reinterpret_cast<LPARAM>(g_hIconBig));
        if (g_hIconSmall) SendMessageW(m_hwnd, WM_SETICON, ICON_SMALL, reinterpret_cast<LPARAM>(g_hIconSmall));

        m_bridge = std::make_shared<SharedNativeBridge>();
        m_bridge->wakeEvent = CreateEventW(nullptr, FALSE, FALSE, nullptr);
        auto primarySrc = std::make_shared<ActiveNativeSource>();
        primarySrc->rec = m_rec;
        primarySrc->bridge = m_bridge;
        primarySrc->alive = true;

        std::vector<std::pair<HWND, std::shared_ptr<SessionRecord>>> pendingSources;
        m_rec->overlayHwnd.store(m_hwnd);
        {
            std::lock_guard<std::mutex> lk(g_sessionsMutex);
            g_activeOverlays[m_hwnd] = m_rec;
            g_nativeSources[m_rec->nativeHwnd] = primarySrc;
            g_masterOverlayHwnd = m_hwnd;
            g_masterAcceptingJobs = true;
            g_masterSpawning = false;
            for (HWND pHwnd : g_pendingAttachQueue) {
                if (pHwnd && pHwnd != m_rec->nativeHwnd && IsWindow(pHwnd)) {
                    auto itS = g_sessions.find(pHwnd);
                    if (itS != g_sessions.end() && itS->second) {
                        pendingSources.emplace_back(pHwnd, itS->second);
                    }
                }
            }
            g_pendingAttachQueue.clear();
        }
        CoCreateInstance(kCLSID_TaskbarList, nullptr, CLSCTX_INPROC_SERVER,
                         kIID_ITaskbarList3, reinterpret_cast<void**>(m_taskbar.Put()));
        if (m_taskbar) {
            m_taskbar->HrInit();
        }

        auto* wctx = new UiaWorkerCtx{m_rec->nativeHwnd, m_hwnd, m_rec, m_bridge, primarySrc};
        m_uiaThread = CreateThread(nullptr, 0, UiaWorkerThreadProc, wctx, 0, nullptr);
        if (!m_uiaThread) {
            delete wctx;
        }
        for (const auto& ps : pendingSources) {
            AttachSecondaryNativeSource(ps.first, m_hwnd, ps.second);
        }

        if (auto pDwmSet = ResolveDwmSetWindowAttribute()) {
            BOOL disableTrans = TRUE;
            pDwmSet(m_hwnd, 3 /* DWMWA_TRANSITIONS_FORCEDISABLED */, &disableTrans, sizeof(disableTrans));
        }

        m_openProgress = m_settings.enableAnimations ? 0.01f : 1.0f;

        if (m_settings.monitorEdgeGlow) {
            m_edgeGlow.EnsureCreated(m_monRect, m_scale);
            m_edgeGlow.UpdateAndPresent(0.0f, m_openProgress, true);
        }
        RenderAndPresent();
        SetWindowPos(m_hwnd, HWND_TOPMOST, m_winX, m_winY, m_canvasW, m_canvasH,
                     SWP_NOACTIVATE | SWP_SHOWWINDOW);
        m_lastTickNs = GetTickCount64();
        m_lastBgSig = ComputeBackgroundSignature();
        m_lastBgCheckAt = m_lastTickNs;
        m_lastBackdropCaptureAt = m_lastTickNs;
        SyncBackdropWinEventHooks(UsesBlurBackdrop());
        SetForegroundWindow(m_hwnd);

        HANDLE hiResTimer = CreateWaitableTimerExW(nullptr, nullptr, CREATE_WAITABLE_TIMER_HIGH_RESOLUTION, TIMER_ALL_ACCESS);
        if (hiResTimer) {
            LARGE_INTEGER due;
            due.QuadPart = -111111LL; // ~11.11ms -> 90 FPS steady animation pump
            SetWaitableTimer(hiResTimer, &due, 11, nullptr, nullptr, FALSE);
        } else {
            SetTimer(m_hwnd, 1, 11, nullptr);
        }

        bool running = true;
        while (running && !g_unloading.load()) {
            MSG msg;
            while (PeekMessageW(&msg, nullptr, 0, 0, PM_REMOVE)) {
                if (msg.message == WM_QUIT) {
                    running = false;
                    break;
                }
                TranslateMessage(&msg);
                DispatchMessageW(&msg);
            }
            if (!running || g_unloading.load()) break;

            OnAnimationFrame();

            if (hiResTimer) {
                DWORD waitRes = MsgWaitForMultipleObjectsEx(1, &hiResTimer, 20, QS_ALLINPUT, MWMO_INPUTAVAILABLE);
                (void)waitRes;
            } else {
                WaitMessage();
            }
        }

        if (hiResTimer) CloseHandle(hiResTimer);

        std::vector<std::shared_ptr<ActiveNativeSource>> ownedSources;
        m_taskbar.Reset();
        m_rec->overlayHwnd.store(nullptr);
        {
            std::lock_guard<std::mutex> lk(g_sessionsMutex);
            g_activeOverlays.erase(m_hwnd);
            if (g_masterOverlayHwnd == m_hwnd) {
                g_masterOverlayHwnd = nullptr;
                g_masterAcceptingJobs = false;
                g_masterSpawning = false;
            }
            for (auto it = g_nativeSources.begin(); it != g_nativeSources.end();) {
                if (it->second && it->second->rec &&
                    (it->second->rec->overlayHwnd.load() == m_hwnd || it->second->rec == m_rec)) {
                    it->second->alive = false;
                    if (it->second->bridge) {
                        it->second->bridge->stopWorker.store(true);
                        it->second->bridge->SignalWake();
                    }
                    ownedSources.push_back(it->second);
                    it = g_nativeSources.erase(it);
                } else {
                    ++it;
                }
            }
        }
        if (m_bridge) {
            m_bridge->stopWorker.store(true);
            m_bridge->SignalWake();
        }
        if (m_uiaThread) {
            WaitThreadPumpSentMessages(m_uiaThread);
            CloseHandle(m_uiaThread);
            m_uiaThread = nullptr;
        }
        for (const auto& s : ownedSources) {
            if (s && s->workerThread) {
                WaitThreadPumpSentMessages(s->workerThread);
            }
        }
        if (!g_unloading.load() && !m_nativeEnded) {
            DetachNativeSession(m_rec);
            for (const auto& s : ownedSources) {
                if (s && s->rec && s->rec != m_rec) {
                    DetachNativeSession(s->rec);
                }
            }
        }

        SyncBackdropWinEventHooks(false);
        m_edgeGlow.Destroy();
        if (m_hwnd && IsWindow(m_hwnd)) {
            DestroyWindow(m_hwnd);
        }
        m_hwnd = nullptr;

        CleanupD2DResources();
        CleanupDib();
        Gdiplus::GdiplusShutdown(gdiToken);
        if (SUCCEEDED(hrCo)) CoUninitialize();
    }

private:
    enum class HitZone {
        None,
        HeaderDrag,
        PauseBtn,
        MinimizeBtn,
        MoreDetailsBtn,
        CancelBtn,
        ConfirmCancelYes,
        ConfirmCancelNo,
        ConflictPrimaryBtn,
        ConflictSkipBtn,
        ConflictRetryBtn,
        ConflictDecideBtn,
        QueueRowPause,
        QueueRowCancel,
        QueueRowSelect,
        ModalGlobalSrc,
        ModalGlobalDst,
        ModalSkipSame,
        ModalContinue,
        ModalCancel,
        ModalRowSrc,
        ModalRowDst,
    };

    struct ModalRowLayout {
        int rowIndex = 0;
        Gdiplus::RectF rowRect;
        Gdiplus::RectF srcCheckRect;
        Gdiplus::RectF dstCheckRect;
    };

    struct QueueRowLayout {
        uint64_t jobId = 0;
        size_t jobIndex = 0;
        Gdiplus::RectF rowRect;
        Gdiplus::RectF iconRect;
        Gdiplus::RectF barRect;
        Gdiplus::RectF pctRect;
        Gdiplus::RectF pauseBtnRect;
        Gdiplus::RectF cancelBtnRect;
        float routeY = 0.0f;
        float routeLeft = 0.0f;
        float routeRight = 0.0f;
        float fileY = 0.0f;
        float dividerX = 0.0f;
        bool hasInlineConflict = false;
    };

    std::shared_ptr<SessionRecord> m_rec;
    std::shared_ptr<SharedNativeBridge> m_bridge;
    std::map<uint64_t, std::shared_ptr<ActiveNativeSource>> m_jobSources;
    ModSettings m_settings;
    NativeTelemetry m_telem;

    HWND m_hwnd = nullptr;
    HANDLE m_uiaThread = nullptr;
    ComPtr<ITaskbarList3> m_taskbar;
    MonitorEdgeGlowOverlay m_edgeGlow;
    uint64_t m_lastBgSig = 0;
    ULONGLONG m_lastBgCheckAt = 0;
    ULONGLONG m_lastBackdropCaptureAt = 0;
    ULONGLONG m_pendingSettleCaptureAt = 0;
    bool m_backdropRecapturePending = false;
    bool m_forceEdgeGlowRedraw = false;
    HWINEVENTHOOK m_bgHooks[4] = {};
    uint64_t m_selectedConflictJobId = 0;
    int m_interruptedJobCount = 0;
    Gdiplus::RectF m_modalGlobalSrcRect;
    Gdiplus::RectF m_modalGlobalDstRect;
    Gdiplus::RectF m_modalSkipSameRect;
    Gdiplus::RectF m_modalContinueRect;
    Gdiplus::RectF m_modalCancelRect;
    std::vector<ModalRowLayout> m_modalRows;
    int m_modalScrollOffset = 0;

    ID2D1Factory* m_d2dFactory = nullptr;
    IDWriteFactory* m_dwriteFactory = nullptr;
    ID2D1DCRenderTarget* m_d2dTarget = nullptr;
    IDWriteTextFormat* m_fmtTitle = nullptr;
    IDWriteTextFormat* m_fmtSub = nullptr;
    IDWriteTextFormat* m_fmtMono = nullptr;
    IDWriteTextFormat* m_fmtBtn = nullptr;
    IDWriteTextFormat* m_fmtSmall = nullptr;
    IDWriteTextFormat* m_fmtModalTitle = nullptr;
    IDWriteTextFormat* m_fmtPct = nullptr;
    IDWriteTextFormat* m_fmtMonoReg = nullptr;
    IDWriteTextFormat* m_fmtStatVal = nullptr;
    IDWriteTextFormat* m_fmtQueueTitle = nullptr;
    IDWriteTextFormat* m_fmtQueueRoute = nullptr;
    IDWriteTextFormat* m_fmtQueueFile = nullptr;
    IDWriteTextFormat* m_fmtQueuePct = nullptr;
    IDWriteTextFormat* m_fmtCancelAsk = nullptr;

    HDC m_memDC = nullptr;
    HBITMAP m_dibBmp = nullptr;
    HGDIOBJ m_oldBmp = nullptr;
    void* m_dibBits = nullptr;

    RECT m_monRect = {0, 0, 1920, 1080};
    float m_scale = 1.0f;
    int m_shadowPad = 24;
    int m_cardW = 492;
    float m_cardH = 278.0f;
    int m_canvasW = 540;
    int m_canvasH = 326;
    int m_winX = 200;
    int m_winY = 200;

    std::vector<uint32_t> m_rawMonPixels;
    std::vector<uint32_t> m_monPixels;
    int m_monW = 0;
    int m_monH = 0;

    std::vector<uint32_t> m_cachedGlassCard;
    int m_glassCacheX = INT_MIN;
    int m_glassCacheY = INT_MIN;
    int m_glassCacheW = 0;
    int m_glassCacheH = 0;
    DialogTheme m_glassCacheTheme = DialogTheme::WindowsGlassDark;
    int m_glassCacheTr = -1;

    Gdiplus::RectF m_cardRect;
    Gdiplus::RectF m_coreRect;
    Gdiplus::RectF m_headerDragRect;
    Gdiplus::RectF m_pauseRect;
    Gdiplus::RectF m_minimizeRect;
    Gdiplus::RectF m_routeSrcRect;
    Gdiplus::RectF m_routeDstRect;
    Gdiplus::RectF m_speedChipRect;
    Gdiplus::RectF m_barRect;
    Gdiplus::RectF m_greenPillRect;
    Gdiplus::RectF m_moreDetailsRect;
    Gdiplus::RectF m_cancelRect;
    Gdiplus::RectF m_graphBoxRect;
    Gdiplus::RectF m_statLeftRect;
    Gdiplus::RectF m_statRightRect;
    Gdiplus::RectF m_conflictBoxRect;
    Gdiplus::RectF m_confBtn1Rect;
    Gdiplus::RectF m_confBtn2Rect;
    Gdiplus::RectF m_confBtn3Rect;
    Gdiplus::RectF m_confirmYesRect;
    Gdiplus::RectF m_confirmNoRect;
    std::vector<QueueRowLayout> m_queueRows;
    float m_hairlineY1 = 0.0f;
    float m_hairlineY2 = 0.0f;
    float m_queueConflictHairlineY = 0.0f;
    float m_metricsY = 0.0f;
    float m_routeArrowX = 0.0f;

    bool m_detailsOpen = false;
    float m_detailsAnim = 0.0f;
    float m_conflictAnim = 0.0f;
    uint64_t m_queueConflictJobId = 0;
    std::wstring m_cachedConfRoute;
    std::wstring m_cachedConfDesc;
    std::wstring m_cachedConfPri;
    std::wstring m_cachedConfSec;
    bool m_cachedConfHasRetry = false;
    bool m_cachedConfHasDecide = false;

    float m_openProgress = 0.0f;
    float m_visualProgress = 0.0f;
    float m_visualSpeed = 0.0f;
    float m_peakSpeed = 0.0f;
    float m_clock = 0.0f;
    float m_simClock = 0.0f;
    float m_histTimer = 0.0f;
    std::vector<float> m_speedHistory;
    std::map<uint64_t, float> m_jobVisualProg;
    int m_queueScrollOffset = 0;
    int m_lastCaptionCount = -1;

    // Cancel confirmation & processing overlay state
    bool m_cancelConfirmOpen = false;
    float m_cancelConfirmAlpha = 0.0f;
    uint64_t m_pendingCancelJobId = 0;
    int m_cancelFocusIdx = 1;
    bool m_cancelKeyFocus = false;
    bool m_canceling = false;
    bool m_cancelFixed = false;
    float m_cancelOverlayAlpha = 0.0f;
    float m_cancelProgress = 0.0f;
    float m_cancelSpinnerAngle = 0.0f;
    ULONGLONG m_cancelFixedAt = 0;

    // Completion (after native dialog ends) -> grace hold -> Process Complete! -> optional auto-close
    bool m_nativeEnded = false;
    bool m_saw100 = false;
    bool m_reached100 = false;
    ULONGLONG m_reached100At = 0;
    bool m_processComplete = false;
    ULONGLONG m_processCompleteAt = 0;
    float m_completeAnim = 0.0f;
    bool m_isMinimizing = false;
    float m_minAnim = 0.0f;

    bool m_isClosing = false;
    bool m_isMinimized = false;
    bool m_revealedNativeConflict = false;

    bool m_dragging = false;
    POINT m_dragStartMouse = {};
    int m_dragOrigWinX = 0;
    int m_dragOrigWinY = 0;

    HitZone m_hoverZone = HitZone::None;
    int m_hoverRowIdx = -1;
    ULONGLONG m_lastTickNs = 0;

    bool IsGlassTheme() const {
        return m_settings.theme == DialogTheme::WindowsGlassDark ||
               m_settings.theme == DialogTheme::WindowsGlassLight;
    }

    bool UsesBlurBackdrop() const {
        return m_settings.theme != DialogTheme::Legacy;
    }

    bool IsLightTheme() const {
        return m_settings.theme == DialogTheme::WindowsGlassLight || m_settings.theme == DialogTheme::Bright;
    }

    bool IsQueueMode() const {
        return !m_telem.modal.active && m_telem.jobs.size() >= 2;
    }

    bool IsModalActive() const {
        return m_telem.modal.active;
    }

    bool SetCaptureExcluded(bool excluded) const {
        bool ok = true;
        if (m_hwnd && IsWindow(m_hwnd)) {
            if (!ApplyDisplayCaptureAffinity(m_hwnd, excluded)) ok = false;
        }
        if (!m_edgeGlow.SetCaptureExcluded(excluded)) ok = false;
        return ok;
    }

    static void CALLBACK BackdropWinEventProc(HWINEVENTHOOK, DWORD, HWND hwnd, LONG, LONG, DWORD, DWORD) {
        if (g_unloading.load()) return;
        if (hwnd && IsWindow(hwnd)) {
            wchar_t cls[64] = {};
            if (GetClassNameW(hwnd, cls, 64) > 0 &&
                (wcsncmp(cls, L"MCD_", 4) == 0 || wcscmp(cls, L"OperationStatusWindow") == 0)) {
                return;
            }
        }
        std::vector<HWND> overlays;
        {
            std::lock_guard<std::mutex> lk(g_sessionsMutex);
            for (const auto& kv : g_activeOverlays) {
                if (kv.first && IsWindow(kv.first)) overlays.push_back(kv.first);
            }
        }
        for (HWND ov : overlays) {
            PostMessageW(ov, kMsgBackdropDirty, 0, 0);
        }
    }

    void SyncBackdropWinEventHooks(bool wantActive) {
        static constexpr DWORD kBgEvents[4] = {
            EVENT_SYSTEM_FOREGROUND,
            EVENT_SYSTEM_MINIMIZESTART,
            EVENT_SYSTEM_MINIMIZEEND,
            EVENT_SYSTEM_MOVESIZEEND,
        };
        if (wantActive) {
            for (int i = 0; i < 4; ++i) {
                if (!m_bgHooks[i]) {
                    m_bgHooks[i] = SetWinEventHook(
                        kBgEvents[i], kBgEvents[i], nullptr,
                        &DialogOverlay::BackdropWinEventProc,
                        0, 0, WINEVENT_OUTOFCONTEXT);
                }
            }
        } else {
            for (int i = 0; i < 4; ++i) {
                if (m_bgHooks[i]) {
                    UnhookWinEvent(m_bgHooks[i]);
                    m_bgHooks[i] = nullptr;
                }
            }
        }
    }

    uint64_t ComputeBackgroundSignature() const {
        uint64_t h = 14695981039346656037ULL;
        auto mix64 = [&](uint64_t v) {
            h ^= v;
            h *= 1099511628211ULL;
        };

        HWND fg = GetForegroundWindow();
        mix64(reinterpret_cast<uintptr_t>(fg));
        if (fg && IsWindow(fg)) {
            mix64(IsIconic(fg) ? 1ULL : 0ULL);
            mix64(IsZoomed(fg) ? 1ULL : 0ULL);
        }

        RECT cardScreen = {m_winX, m_winY, m_winX + m_canvasW, m_winY + m_canvasH};
        int count = 0;
        for (HWND w = GetTopWindow(nullptr); w && count < 14; w = GetWindow(w, GW_HWNDNEXT)) {
            if (w == m_hwnd || !IsWindowVisible(w) || IsIconic(w)) continue;
            wchar_t cls[64] = {};
            if (GetClassNameW(w, cls, 64) > 0) {
                if (wcsncmp(cls, L"MCD_", 4) == 0 || wcscmp(cls, L"OperationStatusWindow") == 0) continue;
            }
            RECT rc = {};
            if (!GetWindowRect(w, &rc)) continue;
            if ((rc.right - rc.left) < 40 || (rc.bottom - rc.top) < 40) continue;
            RECT inter = {};
            if (!IntersectRect(&inter, &rc, &cardScreen) && !IntersectRect(&inter, &rc, &m_monRect)) continue;
            mix64(reinterpret_cast<uintptr_t>(w));
            mix64(static_cast<uint64_t>(rc.left));
            mix64(static_cast<uint64_t>(rc.top));
            mix64(static_cast<uint64_t>(rc.right));
            mix64(static_cast<uint64_t>(rc.bottom));
            ++count;
        }
        return h;
    }

    void CaptureMonitorSnapshotLive() {
        InvalidateGlassCache();
        if (!UsesBlurBackdrop()) {
            m_rawMonPixels.clear();
            m_monPixels.clear();
            m_monW = 0;
            m_monH = 0;
            return;
        }
        bool wasVisible = (m_hwnd && IsWindowVisible(m_hwnd) != FALSE);
        bool excluded = false;
        if (wasVisible) {
            excluded = SetCaptureExcluded(true);
            if (!excluded) {
                ShowWindow(m_hwnd, SW_HIDE);
            }
            if (auto pFlush = ResolveDwmFlush()) {
                pFlush();
            }
        }
        CaptureDesktopRegionBlurred(m_monRect, m_scale, m_settings.theme,
                                    m_monW, m_monH, m_rawMonPixels, m_monPixels);
        if (wasVisible) {
            if (excluded) {
                SetCaptureExcluded(false);
            } else if (!m_isMinimized && !m_revealedNativeConflict) {
                ShowWindow(m_hwnd, SW_SHOWNA);
            }
        }
        m_lastBgSig = ComputeBackgroundSignature();
    }

    void InvalidateGlassCache() {
        m_glassCacheW = 0;
        m_glassCacheH = 0;
    }

    void ComputeMonitorAndScale() {
        POINT pt = {0, 0};
        bool havePt = false;
        if (m_rec->nativeHwnd && IsWindow(m_rec->nativeHwnd)) {
            {
                std::lock_guard<std::mutex> lk(g_sessionsMutex);
                auto it = g_preSavedPositions.find(m_rec->nativeHwnd);
                if (it != g_preSavedPositions.end()) {
                    pt = it->second;
                    havePt = true;
                }
            }
            if (!havePt) {
                RECT nr = {};
                if (GetWindowRect(m_rec->nativeHwnd, &nr) && nr.left > -20000 && nr.top > -20000) {
                    pt.x = (nr.left + nr.right) / 2;
                    pt.y = (nr.top + nr.bottom) / 2;
                    havePt = true;
                }
            }
        }
        if (!havePt) {
            GetCursorPos(&pt);
        }
        HMONITOR hMon = MonitorFromPoint(pt, MONITOR_DEFAULTTOPRIMARY);
        MONITORINFO mi = {};
        mi.cbSize = sizeof(mi);
        if (GetMonitorInfoW(hMon, &mi)) {
            m_monRect = mi.rcMonitor;
        }
        UINT dpi = QueryWindowDpi(m_rec->nativeHwnd ? m_rec->nativeHwnd : GetDesktopWindow());
        m_scale = static_cast<float>(dpi) / 96.0f;
    }

    void ComputeMetrics() {
        m_shadowPad = static_cast<int>(std::round(24.0f * m_scale));
        m_queueRows.clear();
        m_modalRows.clear();

        float confEase = EaseOutCubic(m_conflictAnim);
        float baseQueueH = 0.0f;
        if (IsModalActive()) {
            m_cardW = static_cast<int>(std::round(556.0f * m_scale));
            int totalRows = static_cast<int>(m_telem.modal.rows.size());
            int maxOff = (max)(0, totalRows - 4);
            if (m_modalScrollOffset > maxOff) m_modalScrollOffset = maxOff;
            if (m_modalScrollOffset < 0) m_modalScrollOffset = 0;
            int visRows = totalRows > 0 ? (min)(4, totalRows - m_modalScrollOffset) : 1;

            float topPad = 18.0f * m_scale;
            float headH = 48.0f * m_scale;
            float globalH = 34.0f * m_scale;
            float rowH = 58.0f * m_scale;
            float rowGap = 8.0f * m_scale;
            float rowsH = (totalRows > 0) ? (visRows * rowH + (visRows - 1) * rowGap) : (56.0f * m_scale);
            float skipH = m_telem.modal.hasSkipSame ? (28.0f * m_scale + 10.0f * m_scale) : 0.0f;
            float footH = 36.0f * m_scale;
            float botPad = 18.0f * m_scale;
            m_cardH = topPad + headH + 10.0f * m_scale + globalH + 10.0f * m_scale + rowsH + 12.0f * m_scale + skipH + footH + botPad;
        } else if (IsQueueMode()) {
            m_cardW = static_cast<int>(std::round(556.0f * m_scale));
            int totalJobs = static_cast<int>(m_telem.jobs.size());
            int maxOffset = (max)(0, totalJobs - 4);
            if (m_queueScrollOffset > maxOffset) m_queueScrollOffset = maxOffset;
            if (m_queueScrollOffset < 0) m_queueScrollOffset = 0;
            int visCount = (min)(4, totalJobs - m_queueScrollOffset);

            float topPad = 18.0f * m_scale;
            float headerH = 30.0f * m_scale;
            float gapAfterHeader = 12.0f * m_scale;
            float rowH = 62.0f * m_scale;
            float rowGap = 10.0f * m_scale;
            float botPad = 18.0f * m_scale;

            float totalRowsH = visCount > 0 ? (visCount * rowH + (visCount - 1) * rowGap) : 0.0f;
            baseQueueH = topPad + headerH + gapAfterHeader + totalRowsH + botPad;
            float conflictExtra = confEase * (124.0f * m_scale);
            m_cardH = baseQueueH + conflictExtra;
        } else {
            m_cardW = static_cast<int>(std::round(492.0f * m_scale));
            float barH = (m_settings.barTheme == BarTheme::Shiny || m_settings.barTheme == BarTheme::Classic)
                ? (28.0f * m_scale) : (44.0f * m_scale);
            float baseCoreH = (18.0f + 42.0f + 26.0f + 28.0f + 14.0f + 14.0f + 20.0f + 14.0f + 36.0f + 20.0f) * m_scale + barH;
            float detEase = EaseOutCubic(m_detailsAnim);
            float detailsExtra = detEase * (204.0f * m_scale);
            float conflictExtra = confEase * (120.0f * m_scale);
            m_cardH = baseCoreH + detailsExtra + conflictExtra;
        }

        int newCW = m_cardW + m_shadowPad * 2;
        int newCH = static_cast<int>(std::ceil(m_cardH)) + m_shadowPad * 2;

        if (m_winX == 200 && m_winY == 200) {
            int workW = m_monRect.right - m_monRect.left;
            int workH = m_monRect.bottom - m_monRect.top;
            int stagger = (m_rec->slotIndex % 4) * static_cast<int>(std::round(36.0f * m_scale));
            m_winX = m_monRect.left + (workW - newCW) / 2 + stagger;
            m_winY = m_monRect.top + (workH - newCH) / 3 + stagger;
        } else if (m_canvasW > 0 && newCW != m_canvasW) {
            m_winX -= (newCW - m_canvasW) / 2;
        }

        if (newCW != m_canvasW || newCH != m_canvasH || !m_dibBmp) {
            m_canvasW = newCW;
            m_canvasH = newCH;
            InvalidateGlassCache();
            RecreateDib();
        }

        float cx = static_cast<float>(m_shadowPad);
        float cy = static_cast<float>(m_shadowPad);
        float cw = static_cast<float>(m_cardW);
        float ch = m_cardH;

        m_cardRect = Gdiplus::RectF(cx, cy, cw, ch);
        m_coreRect = m_cardRect;

        float inX = m_coreRect.X + 20.0f * m_scale;
        float inW = m_coreRect.Width - 40.0f * m_scale;
        float y = m_coreRect.Y + 18.0f * m_scale;

        auto layoutConflictButtons = [&]() {
            float bH = 32.0f * m_scale;
            float bY = m_conflictBoxRect.GetBottom() - bH - 10.0f * m_scale;
            float bGap = 8.0f * m_scale;
            float availW = m_conflictBoxRect.Width - 24.0f * m_scale;
            if (m_cachedConfHasDecide) {
                float b3W = 104.0f * m_scale;
                float priSecW = (max)(40.0f * m_scale, (availW - b3W - bGap * 2.0f) * 0.5f);
                m_confBtn1Rect = Gdiplus::RectF(m_conflictBoxRect.X + 12.0f * m_scale, bY, priSecW, bH);
                m_confBtn2Rect = Gdiplus::RectF(m_confBtn1Rect.GetRight() + bGap, bY, priSecW, bH);
                m_confBtn3Rect = Gdiplus::RectF(m_confBtn2Rect.GetRight() + bGap, bY, b3W, bH);
            } else {
                float bW = (max)(40.0f * m_scale, (availW - bGap) * 0.5f);
                m_confBtn1Rect = Gdiplus::RectF(m_conflictBoxRect.X + 12.0f * m_scale, bY, bW, bH);
                m_confBtn2Rect = Gdiplus::RectF(m_confBtn1Rect.GetRight() + bGap, bY, bW, bH);
                m_confBtn3Rect = Gdiplus::RectF(0, 0, 0, 0);
            }
        };

        m_conflictBoxRect = Gdiplus::RectF(0, 0, 0, 0);
        m_confBtn1Rect = Gdiplus::RectF(0, 0, 0, 0);
        m_confBtn2Rect = Gdiplus::RectF(0, 0, 0, 0);
        m_confBtn3Rect = Gdiplus::RectF(0, 0, 0, 0);

        if (IsModalActive()) {
            m_pauseRect = Gdiplus::RectF(0, 0, 0, 0);
            m_minimizeRect = Gdiplus::RectF(0, 0, 0, 0);
            m_headerDragRect = Gdiplus::RectF(inX, y, inW, 44.0f * m_scale);
            y += 48.0f * m_scale + 10.0f * m_scale;

            float gW = (inW - 10.0f * m_scale) * 0.5f;
            m_modalGlobalSrcRect = Gdiplus::RectF(inX, y, gW, 34.0f * m_scale);
            m_modalGlobalDstRect = Gdiplus::RectF(inX + gW + 10.0f * m_scale, y, gW, 34.0f * m_scale);
            y += 34.0f * m_scale + 10.0f * m_scale;

            int totalRows = static_cast<int>(m_telem.modal.rows.size());
            int visRows = totalRows > 0 ? (min)(4, totalRows - m_modalScrollOffset) : 0;
            float rowH = 58.0f * m_scale;
            float rowGap = 8.0f * m_scale;
            for (int r = 0; r < visRows; ++r) {
                int rIdx = m_modalScrollOffset + r;
                ModalRowLayout mr;
                mr.rowIndex = rIdx;
                mr.rowRect = Gdiplus::RectF(inX, y, inW, rowH);
                float halfW = (inW - 28.0f * m_scale) * 0.5f;
                mr.srcCheckRect = Gdiplus::RectF(inX + 10.0f * m_scale, y + 27.0f * m_scale, halfW, 24.0f * m_scale);
                mr.dstCheckRect = Gdiplus::RectF(mr.srcCheckRect.GetRight() + 8.0f * m_scale, y + 27.0f * m_scale, halfW, 24.0f * m_scale);
                m_modalRows.push_back(mr);
                y += rowH + rowGap;
            }
            if (visRows > 0) y += (12.0f * m_scale - rowGap);
            else y += 56.0f * m_scale + 12.0f * m_scale;

            if (m_telem.modal.hasSkipSame) {
                m_modalSkipSameRect = Gdiplus::RectF(inX, y, inW, 28.0f * m_scale);
                y += 38.0f * m_scale;
            } else {
                m_modalSkipSameRect = Gdiplus::RectF(0, 0, 0, 0);
            }

            float cancelW = 100.0f * m_scale;
            float contW = 116.0f * m_scale;
            m_modalCancelRect = Gdiplus::RectF(inX + inW - cancelW, y, cancelW, 36.0f * m_scale);
            m_modalContinueRect = Gdiplus::RectF(m_modalCancelRect.X - 10.0f * m_scale - contW, y, contW, 36.0f * m_scale);
        } else if (IsQueueMode()) {
            m_pauseRect = Gdiplus::RectF(0, 0, 0, 0);
            m_minimizeRect = m_processComplete
                ? Gdiplus::RectF(inX + inW - 26.0f * m_scale, y + 2.0f * m_scale, 26.0f * m_scale, 26.0f * m_scale)
                : Gdiplus::RectF(0, 0, 0, 0);
            m_headerDragRect = Gdiplus::RectF(inX, y, inW - (m_processComplete ? 34.0f * m_scale : 110.0f * m_scale), 30.0f * m_scale);

            float rowY = y + 30.0f * m_scale + 12.0f * m_scale;
            float rowH = 62.0f * m_scale;
            int totalJobs = static_cast<int>(m_telem.jobs.size());
            int visCount = (min)(4, totalJobs - m_queueScrollOffset);
            for (int r = 0; r < visCount; ++r) {
                size_t jobIdx = static_cast<size_t>(m_queueScrollOffset + r);
                const JobTelemetry& j = m_telem.jobs[jobIdx];
                bool hasConf = j.isInterrupted && j.conflictKind != ConflictKind::NativeComplexFallback;

                QueueRowLayout rl;
                rl.jobId = j.jobId;
                rl.jobIndex = jobIdx;
                rl.hasInlineConflict = hasConf;
                rl.rowRect = Gdiplus::RectF(inX, rowY, inW, rowH);
                rl.iconRect = Gdiplus::RectF(rl.rowRect.X + 12.0f * m_scale, rowY + 12.0f * m_scale, 38.0f * m_scale, 38.0f * m_scale);
                rl.cancelBtnRect = Gdiplus::RectF(rl.rowRect.GetRight() - 12.0f * m_scale - 26.0f * m_scale,
                                                  rowY + 18.0f * m_scale, 26.0f * m_scale, 26.0f * m_scale);
                rl.pauseBtnRect = Gdiplus::RectF(rl.cancelBtnRect.X - 6.0f * m_scale - 26.0f * m_scale,
                                                 rowY + 18.0f * m_scale, 26.0f * m_scale, 26.0f * m_scale);
                rl.dividerX = rl.pauseBtnRect.X - 11.0f * m_scale;
                rl.pctRect = Gdiplus::RectF(rl.dividerX - 48.0f * m_scale, rowY + 12.0f * m_scale, 40.0f * m_scale, 38.0f * m_scale);

                rl.routeLeft = rl.iconRect.GetRight() + 12.0f * m_scale;
                rl.routeRight = rl.pctRect.X - 8.0f * m_scale;
                float cW = (max)(40.0f * m_scale, rl.routeRight - rl.routeLeft);
                rl.routeY = rowY + 9.0f * m_scale;
                rl.barRect = Gdiplus::RectF(rl.routeLeft, rowY + 26.0f * m_scale, cW, 11.0f * m_scale);
                rl.fileY = rowY + 39.0f * m_scale;

                m_queueRows.push_back(rl);
                rowY += rowH + 10.0f * m_scale;
            }

            m_queueConflictHairlineY = m_coreRect.Y + baseQueueH - 18.0f * m_scale + 10.0f * m_scale;
            if (confEase > 0.02f) {
                float slideY = -(1.0f - confEase) * 14.0f * m_scale;
                m_conflictBoxRect = Gdiplus::RectF(inX, m_queueConflictHairlineY + 12.0f * m_scale + slideY, inW, 102.0f * m_scale);
                layoutConflictButtons();
            }
        } else {
            float barH = (m_settings.barTheme == BarTheme::Shiny || m_settings.barTheme == BarTheme::Classic)
                ? (28.0f * m_scale) : (44.0f * m_scale);
            float detEase = EaseOutCubic(m_detailsAnim);
            float detailsExtra = detEase * (204.0f * m_scale);

            m_minimizeRect = Gdiplus::RectF(inX + inW - 34.0f * m_scale, y + 4.0f * m_scale, 34.0f * m_scale, 34.0f * m_scale);
            m_pauseRect = Gdiplus::RectF(m_minimizeRect.X - 42.0f * m_scale, y + 4.0f * m_scale, 34.0f * m_scale, 34.0f * m_scale);
            m_headerDragRect = Gdiplus::RectF(inX, y, m_pauseRect.X - inX - 10.0f * m_scale, 42.0f * m_scale);

            y += 42.0f * m_scale + 13.0f * m_scale;
            m_hairlineY1 = y;
            y += 13.0f * m_scale;

            wchar_t spdBuf[64] = {};
            if (m_telem.isPaused) swprintf(spdBuf, 64, L"Paused");
            else if (m_telem.isCalculating) swprintf(spdBuf, 64, L"Scanning");
            else swprintf(spdBuf, 64, L"%.0f MB/s", m_visualSpeed);
            float spdW = ClampF(MeasureD2DTextWidth(spdBuf, m_fmtMono) + 22.0f * m_scale, 76.0f * m_scale, 120.0f * m_scale);
            m_speedChipRect = Gdiplus::RectF(inX + inW - spdW, y, spdW, 28.0f * m_scale);

            float arrowSlotW = 28.0f * m_scale;
            float availRouteW = (max)(120.0f * m_scale, (m_speedChipRect.X - 12.0f * m_scale) - inX - arrowSlotW);
            float srcW = ClampF(MeasureD2DTextWidth(m_telem.srcFolder, m_fmtBtn) + 20.0f * m_scale, 46.0f * m_scale, 148.0f * m_scale);
            float dstW = ClampF(MeasureD2DTextWidth(m_telem.dstFolder, m_fmtBtn) + 20.0f * m_scale, 46.0f * m_scale, 148.0f * m_scale);
            if (srcW + dstW > availRouteW) {
                float fit = availRouteW / (srcW + dstW);
                srcW *= fit;
                dstW *= fit;
            }
            m_routeSrcRect = Gdiplus::RectF(inX, y, srcW, 28.0f * m_scale);
            m_routeArrowX = m_routeSrcRect.GetRight() + arrowSlotW * 0.5f;
            m_routeDstRect = Gdiplus::RectF(m_routeSrcRect.GetRight() + arrowSlotW, y, dstW, 28.0f * m_scale);

            y += 28.0f * m_scale + 14.0f * m_scale;
            m_barRect = Gdiplus::RectF(inX, y, inW, barH);

            y += barH + 14.0f * m_scale;
            m_metricsY = y;

            y += 20.0f * m_scale + 14.0f * m_scale;
            std::wstring detLabel = m_detailsOpen ? L"Fewer details" : L"More details";
            float detW = ClampF(MeasureD2DTextWidth(detLabel, m_fmtBtn) + (12.0f + 13.0f + 7.0f + 12.0f) * m_scale,
                                118.0f * m_scale, 152.0f * m_scale);
            m_moreDetailsRect = Gdiplus::RectF(inX, y, detW, 36.0f * m_scale);
            float cancelW = ClampF(MeasureD2DTextWidth(L"Cancel", m_fmtBtn) + (12.0f + 12.0f + 7.0f + 12.0f) * m_scale,
                                   84.0f * m_scale, 108.0f * m_scale);
            m_cancelRect = Gdiplus::RectF(m_moreDetailsRect.GetRight() + 8.0f * m_scale, y, cancelW, 36.0f * m_scale);

            y += 36.0f * m_scale + 14.0f * m_scale;
            m_hairlineY2 = y;
            if (detEase > 0.02f) {
                float slideY = -(1.0f - detEase) * 14.0f * m_scale;
                float dy = y + 14.0f * m_scale + slideY;
                m_graphBoxRect = Gdiplus::RectF(inX, dy, inW, 108.0f * m_scale);
                float tileW = (inW - 10.0f * m_scale) * 0.5f;
                m_statLeftRect = Gdiplus::RectF(inX, m_graphBoxRect.GetBottom() + 10.0f * m_scale, tileW, 58.0f * m_scale);
                m_statRightRect = Gdiplus::RectF(inX + tileW + 10.0f * m_scale, m_graphBoxRect.GetBottom() + 10.0f * m_scale, tileW, 58.0f * m_scale);
                y += detailsExtra;
            }

            if (confEase > 0.02f) {
                float confSlideY = -(1.0f - confEase) * 14.0f * m_scale;
                m_conflictBoxRect = Gdiplus::RectF(inX, y + 6.0f * m_scale + confSlideY, inW, 102.0f * m_scale);
                layoutConflictButtons();
            }
        }

        // Shared Cancel Confirmation geometry matching Cancel Process - 4.png ("Yes" / "No").
        float cbGap = 14.0f * m_scale;
        float cbW = (min)(182.0f * m_scale, (m_cardRect.Width - 68.0f * m_scale - cbGap) * 0.5f);
        float cbH = 38.0f * m_scale;
        float cbStartX = m_cardRect.X + (m_cardRect.Width - (cbW * 2.0f + cbGap)) * 0.5f;
        float askBlockH = 26.0f * m_scale + 22.0f * m_scale + cbH;
        float askTopY = m_cardRect.Y + (m_cardRect.Height - askBlockH) * 0.5f;
        float cbY = askTopY + 26.0f * m_scale + 22.0f * m_scale;
        m_confirmYesRect = Gdiplus::RectF(cbStartX, cbY, cbW, cbH);
        m_confirmNoRect = Gdiplus::RectF(cbStartX + cbW + cbGap, cbY, cbW, cbH);
    }

    void RecreateDib() {
        if (m_memDC) {
            if (m_oldBmp) SelectObject(m_memDC, m_oldBmp);
            if (m_dibBmp) DeleteObject(m_dibBmp);
            DeleteDC(m_memDC);
        }
        m_memDC = nullptr;
        m_dibBmp = nullptr;
        m_oldBmp = nullptr;
        m_dibBits = nullptr;

        HDC sdc = GetDC(nullptr);
        m_memDC = CreateCompatibleDC(sdc);
        BITMAPINFO bmi = {};
        bmi.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
        bmi.bmiHeader.biWidth = m_canvasW;
        bmi.bmiHeader.biHeight = -m_canvasH;
        bmi.bmiHeader.biPlanes = 1;
        bmi.bmiHeader.biBitCount = 32;
        bmi.bmiHeader.biCompression = BI_RGB;
        m_dibBmp = CreateDIBSection(sdc, &bmi, DIB_RGB_COLORS, &m_dibBits, nullptr, 0);
        if (m_dibBmp) {
            m_oldBmp = SelectObject(m_memDC, m_dibBmp);
        }
        ReleaseDC(nullptr, sdc);
    }

    void InitDirect2DAndFonts() {
        CleanupD2DResources();
        if (FAILED(D2D1CreateFactory(D2D1_FACTORY_TYPE_SINGLE_THREADED, &m_d2dFactory))) return;
        DWriteCreateFactory(DWRITE_FACTORY_TYPE_SHARED, __uuidof(IDWriteFactory),
                            reinterpret_cast<IUnknown**>(&m_dwriteFactory));

        D2D1_RENDER_TARGET_PROPERTIES props = D2D1::RenderTargetProperties(
            D2D1_RENDER_TARGET_TYPE_DEFAULT,
            D2D1::PixelFormat(DXGI_FORMAT_B8G8R8A8_UNORM, D2D1_ALPHA_MODE_PREMULTIPLIED));
        m_d2dFactory->CreateDCRenderTarget(&props, &m_d2dTarget);
        if (m_d2dTarget) {
            m_d2dTarget->SetDpi(96.0f, 96.0f);
        }

        if (m_dwriteFactory) {
            const wchar_t* monoFont = L"Consolas";
            std::wstring resolvedUiFont = L"Segoe UI";
            ComPtr<IDWriteFontCollection> sysFonts;
            if (SUCCEEDED(m_dwriteFactory->GetSystemFontCollection(sysFonts.Put(), FALSE)) && sysFonts) {
                auto hasFont = [&](const wchar_t* name) -> bool {
                    if (!name || name[0] == L'\0') return false;
                    UINT32 idx = 0;
                    BOOL exists = FALSE;
                    return SUCCEEDED(sysFonts->FindFamilyName(name, &idx, &exists)) && exists;
                };
                if (!m_settings.customFont.empty() && hasFont(m_settings.customFont.c_str())) {
                    resolvedUiFont = m_settings.customFont;
                } else if (hasFont(L"Segoe UI Variable Text")) {
                    resolvedUiFont = L"Segoe UI Variable Text";
                }
                if (hasFont(L"Cascadia Mono")) {
                    monoFont = L"Cascadia Mono";
                }
            }
            const wchar_t* fontName = resolvedUiFont.c_str();
            auto mkFmt = [&](float pt, DWRITE_FONT_WEIGHT w, DWRITE_TEXT_ALIGNMENT al, IDWriteTextFormat** out,
                             const wchar_t* overrideName = nullptr) {
                if (!SUCCEEDED(m_dwriteFactory->CreateTextFormat(
                        overrideName ? overrideName : fontName, nullptr, w,
                        DWRITE_FONT_STYLE_NORMAL, DWRITE_FONT_STRETCH_NORMAL,
                        pt * m_scale, L"en-us", out))) {
                    m_dwriteFactory->CreateTextFormat(
                        L"Segoe UI", nullptr, w, DWRITE_FONT_STYLE_NORMAL, DWRITE_FONT_STRETCH_NORMAL,
                        pt * m_scale, L"en-us", out);
                }
                if (*out) {
                    (*out)->SetTextAlignment(al);
                    (*out)->SetParagraphAlignment(DWRITE_PARAGRAPH_ALIGNMENT_CENTER);
                    (*out)->SetWordWrapping(DWRITE_WORD_WRAPPING_NO_WRAP);
                    DWRITE_TRIMMING tr = {DWRITE_TRIMMING_GRANULARITY_CHARACTER, 0, 0};
                    ComPtr<IDWriteInlineObject> ellip;
                    m_dwriteFactory->CreateEllipsisTrimmingSign(*out, ellip.Put());
                    (*out)->SetTrimming(&tr, ellip.Get());
                }
            };
            mkFmt(16.0f, DWRITE_FONT_WEIGHT_SEMI_BOLD, DWRITE_TEXT_ALIGNMENT_LEADING, &m_fmtTitle);
            mkFmt(12.5f, DWRITE_FONT_WEIGHT_REGULAR, DWRITE_TEXT_ALIGNMENT_LEADING, &m_fmtSub);
            mkFmt(12.5f, DWRITE_FONT_WEIGHT_SEMI_BOLD, DWRITE_TEXT_ALIGNMENT_LEADING, &m_fmtMono, monoFont);
            mkFmt(12.5f, DWRITE_FONT_WEIGHT_MEDIUM, DWRITE_TEXT_ALIGNMENT_CENTER, &m_fmtBtn);
            mkFmt(12.5f, DWRITE_FONT_WEIGHT_REGULAR, DWRITE_TEXT_ALIGNMENT_LEADING, &m_fmtSmall);
            mkFmt(16.0f, DWRITE_FONT_WEIGHT_SEMI_BOLD, DWRITE_TEXT_ALIGNMENT_CENTER, &m_fmtModalTitle);
            mkFmt(13.5f, DWRITE_FONT_WEIGHT_SEMI_BOLD, DWRITE_TEXT_ALIGNMENT_LEADING, &m_fmtPct, monoFont);
            mkFmt(12.0f, DWRITE_FONT_WEIGHT_REGULAR, DWRITE_TEXT_ALIGNMENT_LEADING, &m_fmtMonoReg, monoFont);
            mkFmt(13.0f, DWRITE_FONT_WEIGHT_SEMI_BOLD, DWRITE_TEXT_ALIGNMENT_LEADING, &m_fmtStatVal, monoFont);
            mkFmt(19.0f, DWRITE_FONT_WEIGHT_SEMI_BOLD, DWRITE_TEXT_ALIGNMENT_LEADING, &m_fmtQueueTitle);
            mkFmt(12.0f, DWRITE_FONT_WEIGHT_MEDIUM, DWRITE_TEXT_ALIGNMENT_LEADING, &m_fmtQueueRoute);
            mkFmt(11.0f, DWRITE_FONT_WEIGHT_REGULAR, DWRITE_TEXT_ALIGNMENT_LEADING, &m_fmtQueueFile);
            mkFmt(12.0f, DWRITE_FONT_WEIGHT_SEMI_BOLD, DWRITE_TEXT_ALIGNMENT_TRAILING, &m_fmtQueuePct);
            mkFmt(17.5f, DWRITE_FONT_WEIGHT_MEDIUM, DWRITE_TEXT_ALIGNMENT_CENTER, &m_fmtCancelAsk);
        }
    }

    void CleanupD2DResources() {
        auto rel = [](auto*& p) {
            if (p) {
                p->Release();
                p = nullptr;
            }
        };
        rel(m_fmtTitle);
        rel(m_fmtSub);
        rel(m_fmtMono);
        rel(m_fmtBtn);
        rel(m_fmtSmall);
        rel(m_fmtModalTitle);
        rel(m_fmtPct);
        rel(m_fmtMonoReg);
        rel(m_fmtStatVal);
        rel(m_fmtQueueTitle);
        rel(m_fmtQueueRoute);
        rel(m_fmtQueueFile);
        rel(m_fmtQueuePct);
        rel(m_fmtCancelAsk);
        rel(m_d2dTarget);
        rel(m_dwriteFactory);
        rel(m_d2dFactory);
    }

    void CleanupDib() {
        if (m_memDC) {
            if (m_oldBmp) SelectObject(m_memDC, m_oldBmp);
            if (m_dibBmp) DeleteObject(m_dibBmp);
            DeleteDC(m_memDC);
            m_memDC = nullptr;
            m_dibBmp = nullptr;
            m_oldBmp = nullptr;
            m_dibBits = nullptr;
        }
    }

    void CaptureMonitorSnapshotIfNeeded() {
        InvalidateGlassCache();
        if (!UsesBlurBackdrop()) {
            m_rawMonPixels.clear();
            m_monPixels.clear();
            m_monW = 0;
            m_monH = 0;
            return;
        }
        CaptureDesktopRegionBlurred(m_monRect, m_scale, m_settings.theme,
                                    m_monW, m_monH, m_rawMonPixels, m_monPixels);
    }

    void RebuildBlurredMonitorFromRaw() {
        InvalidateGlassCache();
        if (!UsesBlurBackdrop() || m_rawMonPixels.empty() || m_monW <= 0 || m_monH <= 0) {
            m_monPixels.clear();
            return;
        }
        m_monPixels = m_rawMonPixels;
        int blurR = (m_settings.theme == DialogTheme::Bright)
            ? (max)(6, static_cast<int>(std::round(8.0f * m_scale)))
            : (max)(4, static_cast<int>(std::round(6.0f * m_scale)));
        ApplyFrostBlurOnly(m_monPixels, m_monW, m_monH, blurR, m_settings.theme == DialogTheme::Bright);
    }

    float MeasureD2DTextWidth(const std::wstring& txt, IDWriteTextFormat* fmt) const {
        if (txt.empty()) return 0.0f;
        if (m_dwriteFactory && fmt) {
            ComPtr<IDWriteTextLayout> layout;
            if (SUCCEEDED(m_dwriteFactory->CreateTextLayout(
                    txt.c_str(), static_cast<UINT32>(txt.size()), fmt,
                    2000.0f, 100.0f, layout.Put())) && layout) {
                DWRITE_TEXT_METRICS tm = {};
                if (SUCCEEDED(layout->GetMetrics(&tm))) {
                    return tm.widthIncludingTrailingWhitespace;
                }
            }
        }
        return static_cast<float>(txt.size()) * 7.0f * m_scale;
    }

    void DrawD2DText(const std::wstring& txt, IDWriteTextFormat* fmt, const Gdiplus::RectF& rc,
                     D2D1_COLOR_F col, DWRITE_TEXT_ALIGNMENT align = DWRITE_TEXT_ALIGNMENT_LEADING) {
        if (!m_d2dTarget || !fmt || txt.empty()) return;
        fmt->SetTextAlignment(align);
        ComPtr<ID2D1SolidColorBrush> br;
        if (SUCCEEDED(m_d2dTarget->CreateSolidColorBrush(col, br.Put())) && br) {
            D2D1_RECT_F dr = D2D1::RectF(rc.X, rc.Y, rc.GetRight(), rc.GetBottom());
            m_d2dTarget->DrawTextW(txt.c_str(), static_cast<UINT32>(txt.size()), fmt, dr, br.Get(),
                                   D2D1_DRAW_TEXT_OPTIONS_CLIP);
        }
    }

    void OnAnimationFrame() {
        ULONGLONG now = GetTickCount64();
        float dt = ClampF(static_cast<float>(now - m_lastTickNs) / 1000.0f, 0.001f, 0.05f);
        m_lastTickNs = now;

        m_clock += dt;
        bool anyJobRunning = !m_telem.jobs.empty()
            ? std::any_of(m_telem.jobs.begin(), m_telem.jobs.end(),
                          [](const JobTelemetry& j) { return !j.isPaused && !j.isInterrupted; })
            : (!m_telem.isPaused && !m_telem.isInterrupted);
        bool blocked = !anyJobRunning || m_canceling || m_processComplete;
        bool keepPolishLoop = (m_settings.barTheme == BarTheme::Liquid) && anyJobRunning && !m_canceling;
        if ((!blocked || keepPolishLoop) && m_settings.enableAnimations) {
            m_simClock += dt * (m_processComplete ? 0.45f : 1.0f);
        }

        if (m_nativeEnded && m_reached100 && !m_processComplete && !m_canceling && !m_telem.isInterrupted) {
            if (now - m_reached100At >= 2000) {
                m_processComplete = true;
                m_processCompleteAt = now;
                if (m_hwnd && IsWindow(m_hwnd)) {
                    SetWindowPos(m_hwnd, HWND_NOTOPMOST, 0, 0, 0, 0,
                                 SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE);
                }
                SyncTaskbarProgress();
            }
        }
        if (m_processComplete && !m_isClosing && m_settings.autoCloseOnComplete) {
            ULONGLONG delayMs = static_cast<ULONGLONG>((max)(1, (min)(10, m_settings.autoCloseDelaySec))) * 1000ULL;
            if (now - m_processCompleteAt >= delayMs) {
                m_isClosing = true;
            }
        }

        float targetOpen = m_isClosing ? 0.0f : 1.0f;
        float k = m_settings.enableAnimations ? (1.0f - std::exp(-dt * 18.0f)) : 1.0f;
        m_openProgress += (targetOpen - m_openProgress) * k;

        if (m_isClosing && m_openProgress < 0.02f) {
            m_edgeGlow.Destroy();
            PostQuitMessage(0);
            return;
        }

        if (m_isMinimizing) {
            float step = m_settings.enableAnimations ? (dt * 6.2f) : 1.0f;
            m_minAnim = (min)(1.0f, m_minAnim + step);
            if (m_minAnim >= 0.995f) {
                m_isMinimizing = false;
                m_minAnim = 0.0f;
                m_edgeGlow.Destroy();
                ShowWindow(m_hwnd, SW_MINIMIZE);
                return;
            }
        }

        bool wantGlow = m_settings.monitorEdgeGlow && !m_isMinimized && !m_isClosing && !m_canceling && !m_revealedNativeConflict;
        if (!wantGlow) {
            if (m_edgeGlow.IsCreated()) m_edgeGlow.Destroy();
        } else {
            bool wasGlowCreated = m_edgeGlow.IsCreated();
            m_edgeGlow.EnsureCreated(m_monRect, m_scale);
            if (!wasGlowCreated && m_edgeGlow.IsCreated() && m_hwnd && IsWindow(m_hwnd)) {
                SetWindowPos(m_hwnd, HWND_TOPMOST, 0, 0, 0, 0, SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE);
            }
            float visFade = ClampF(m_openProgress, 0.0f, 1.0f) * (1.0f - EaseOutCubic(m_minAnim));
            float glowEase = m_settings.enableAnimations ? EaseOutCubic(visFade) : visFade;
            m_edgeGlow.UpdateAndPresent(m_clock, glowEase, m_forceEdgeGlowRedraw);
            m_forceEdgeGlowRedraw = false;
        }

        bool wantBgHooks = UsesBlurBackdrop() && !m_isMinimized && !m_isClosing && !m_revealedNativeConflict;
        SyncBackdropWinEventHooks(wantBgHooks);

        if (wantBgHooks && !m_canceling && !m_dragging) {
            if (m_backdropRecapturePending && now >= m_pendingSettleCaptureAt &&
                (m_lastBackdropCaptureAt == 0 || now - m_lastBackdropCaptureAt >= 1000ULL)) {
                m_backdropRecapturePending = false;
                m_pendingSettleCaptureAt = 0;
                CaptureMonitorSnapshotLive();
                m_lastBackdropCaptureAt = GetTickCount64();
                m_lastBgCheckAt = m_lastBackdropCaptureAt;
            } else if (now - m_lastBgCheckAt >= 350ULL) {
                m_lastBgCheckAt = now;
                uint64_t curSig = ComputeBackgroundSignature();
                if (curSig != m_lastBgSig) {
                    m_lastBgSig = curSig;
                    m_backdropRecapturePending = true;
                    m_pendingSettleCaptureAt = (max)(m_lastBackdropCaptureAt + 1000ULL, now + 250ULL);
                }
            }
        }

        // Smooth visual progress & speed interpolation at 90 FPS (single + per-row queue)
        float progK = 1.0f - std::exp(-dt * 14.0f);
        m_visualProgress += (m_telem.progress - m_visualProgress) * progK;
        for (const auto& j : m_telem.jobs) {
            float& vp = m_jobVisualProg[j.jobId];
            vp += (j.progress - vp) * progK;
        }
        for (auto it = m_jobVisualProg.begin(); it != m_jobVisualProg.end();) {
            bool alive = false;
            for (const auto& j : m_telem.jobs) {
                if (j.jobId == it->first) {
                    alive = true;
                    break;
                }
            }
            if (!alive) it = m_jobVisualProg.erase(it);
            else ++it;
        }
        m_visualSpeed += (m_telem.speedMBs - m_visualSpeed) * (1.0f - std::exp(-dt * 6.0f));
        if (m_visualSpeed > m_peakSpeed) m_peakSpeed = m_visualSpeed;

        m_histTimer += dt;
        if (m_histTimer >= 0.16f && !blocked) {
            m_histTimer = 0.0f;
            m_speedHistory.push_back(m_telem.isCalculating ? 0.0f : m_visualSpeed);
            if (m_speedHistory.size() > 48) m_speedHistory.erase(m_speedHistory.begin());
        }

        int confCount = 0;
        const JobTelemetry* firstConfJob = nullptr;
        const JobTelemetry* selectedConfJob = nullptr;
        for (const auto& j : m_telem.jobs) {
            if (j.isInterrupted && j.conflictKind != ConflictKind::NativeComplexFallback) {
                ++confCount;
                if (!firstConfJob) firstConfJob = &j;
                if (m_selectedConflictJobId != 0 && j.jobId == m_selectedConflictJobId) {
                    selectedConfJob = &j;
                }
            }
        }
        m_interruptedJobCount = confCount;
        const JobTelemetry* activeConfJob = selectedConfJob ? selectedConfJob : firstConfJob;
        if (activeConfJob) m_selectedConflictJobId = activeConfJob->jobId;
        else m_selectedConflictJobId = 0;

        bool hasSingleConf = !IsModalActive() && !IsQueueMode() && m_telem.isInterrupted && m_telem.conflictKind != ConflictKind::NativeComplexFallback;
        bool hasInlineConf = !IsModalActive() && ((activeConfJob != nullptr) || hasSingleConf);
        if (activeConfJob) {
            m_queueConflictJobId = activeConfJob->jobId;
            m_cachedConfRoute = activeConfJob->srcFolder + L" \x2192 " + activeConfJob->dstFolder;
            m_cachedConfDesc = !activeConfJob->conflictDesc.empty() ? activeConfJob->conflictDesc : L"Action needed on destination item";
            m_cachedConfPri = !activeConfJob->conflictBtnPrimary.empty() ? activeConfJob->conflictBtnPrimary
                                                                         : (activeConfJob->hasRetryBtn ? L"Try Again" : L"Replace");
            m_cachedConfSec = !activeConfJob->conflictBtnSecondary.empty() ? activeConfJob->conflictBtnSecondary : L"Skip";
            m_cachedConfHasRetry = activeConfJob->hasRetryBtn;
            m_cachedConfHasDecide = activeConfJob->hasDecideBtn;
        } else if (hasSingleConf) {
            m_queueConflictJobId = !m_telem.jobs.empty() ? m_telem.jobs[0].jobId : 0;
            m_cachedConfRoute = m_telem.srcFolder + L" \x2192 " + m_telem.dstFolder;
            m_cachedConfDesc = !m_telem.conflictDesc.empty() ? m_telem.conflictDesc : L"Action needed on destination item";
            m_cachedConfPri = !m_telem.conflictBtnPrimary.empty() ? m_telem.conflictBtnPrimary
                                                                  : (m_telem.hasRetryBtn ? L"Try Again" : L"Replace");
            m_cachedConfSec = !m_telem.conflictBtnSecondary.empty() ? m_telem.conflictBtnSecondary : L"Skip";
            m_cachedConfHasRetry = m_telem.hasRetryBtn;
            m_cachedConfHasDecide = m_telem.hasDecideBtn;
        }

        float targetDet = m_detailsOpen ? 1.0f : 0.0f;
        float targetConf = hasInlineConf ? 1.0f : 0.0f;
        float targetComp = m_processComplete ? 1.0f : 0.0f;
        float targetConfDlg = m_cancelConfirmOpen ? 1.0f : 0.0f;
        float drawerK = m_settings.enableAnimations ? (1.0f - std::exp(-dt * 16.0f)) : 1.0f;
        m_detailsAnim += (targetDet - m_detailsAnim) * drawerK;
        m_conflictAnim += (targetConf - m_conflictAnim) * drawerK;
        m_completeAnim += (targetComp - m_completeAnim) * (1.0f - std::exp(-dt * 14.0f));
        m_cancelConfirmAlpha += (targetConfDlg - m_cancelConfirmAlpha) * (1.0f - std::exp(-dt * 16.0f));
        if (std::fabs(m_detailsAnim - targetDet) < 0.004f) m_detailsAnim = targetDet;
        if (std::fabs(m_conflictAnim - targetConf) < 0.004f) m_conflictAnim = targetConf;
        if (std::fabs(m_completeAnim - targetComp) < 0.004f) m_completeAnim = targetComp;
        if (std::fabs(m_cancelConfirmAlpha - targetConfDlg) < 0.004f) m_cancelConfirmAlpha = targetConfDlg;

        // Cancel overlay animation
        if (m_canceling) {
            m_cancelOverlayAlpha += (1.0f - m_cancelOverlayAlpha) * (1.0f - std::exp(-dt * 14.0f));
            m_cancelSpinnerAngle = std::fmod(m_cancelSpinnerAngle + dt * 360.0f, 360.0f);
            if (!m_cancelFixed) {
                m_cancelProgress = std::fmod(m_cancelProgress + dt * 0.85f, 1.0f);
            } else {
                m_cancelProgress = 1.0f;
                if (now - m_cancelFixedAt > 650) {
                    m_isClosing = true;
                }
            }
        }

        if (!m_isMinimized && !m_revealedNativeConflict) {
            ComputeMetrics();
            RenderAndPresent();
        }
    }

    void RenderBarInRect(Gdiplus::Graphics& g, const Gdiplus::RectF& rect, float rawProg,
                         bool paused, bool calculating, bool compactQueue,
                         Gdiplus::RectF* outGreenPill = nullptr) {
        const float x = rect.X;
        const float y = rect.Y;
        const float w = rect.Width;
        const float h = rect.Height;
        const float prog = calculating
            ? (0.38f + 0.24f * std::sin(m_clock * 2.2f))
            : ClampF(rawProg, 0.0f, 1.0f);
        const bool light = IsLightTheme();

        if (m_settings.barTheme == BarTheme::Classic) {
            float bh = compactQueue ? (5.5f * m_scale) : (10.0f * m_scale);
            float by = y + (h - bh) * 0.5f;
            float fillW = prog > 0.002f ? (max)(bh, w * prog) : 0.0f;
            Gdiplus::GraphicsPath tp, fp;
            AddRoundRectPath(tp, x, by, w, bh, bh * 0.5f);
            Gdiplus::SolidBrush trBr(light ? Gdiplus::Color(40, 18, 21, 24) : Gdiplus::Color(44, 255, 255, 255));
            g.FillPath(&trBr, &tp);

            if (fillW > 0.5f) {
                AddRoundRectPath(fp, x, by, fillW, bh, bh * 0.5f);
                Gdiplus::LinearGradientBrush grad(Gdiplus::PointF(x, 0), Gdiplus::PointF(x + fillW, 0),
                                                  compactQueue
                                                      ? (light ? Gdiplus::Color(225, 30, 36, 44) : Gdiplus::Color(235, 238, 242, 248))
                                                      : (light ? Gdiplus::Color(255, 154, 165, 181) : Gdiplus::Color(255, 30, 34, 43)),
                                                  Gdiplus::Color(255, 255, 255, 255));
                g.FillPath(&grad, &fp);
                if (!paused && prog > 0.01f && !compactQueue) {
                    DrawRadialBloom(g, x + w * prog, y + h * 0.5f, 13.0f * m_scale, 255, 255, 255, 0.72f);
                }
            }
            return;
        }

        if (m_settings.barTheme == BarTheme::Shiny) {
            float sh = compactQueue ? (5.0f * m_scale) : (6.0f * m_scale);
            float sy = y + (h - sh) * 0.5f;
            float fillW = (max)(sh, w * prog);
            float tipX = x + w * prog;
            Gdiplus::GraphicsPath tp, fp;
            AddRoundRectPath(tp, x, sy, w, sh, sh * 0.5f);
            Gdiplus::SolidBrush trBr(light ? Gdiplus::Color(38, 18, 21, 24) : Gdiplus::Color(46, 255, 255, 255));
            g.FillPath(&trBr, &tp);

            AddRoundRectPath(fp, x, sy, fillW, sh, sh * 0.5f);
            Gdiplus::LinearGradientBrush sg(Gdiplus::PointF(x, 0), Gdiplus::PointF(x + fillW, 0),
                                            light ? Gdiplus::Color(150, 30, 41, 59) : Gdiplus::Color(100, 255, 255, 255),
                                            Gdiplus::Color(255, 255, 255, 255));
            g.FillPath(&sg, &fp);

            if (prog > 0.01f) {
                float pulse = paused ? 0.45f : (0.85f + 0.15f * std::sin(m_clock * 3.8f));
                DrawRadialBloom(g, tipX, y + h * 0.5f, (compactQueue ? 8.0f : 14.0f) * m_scale, 255, 255, 255, 0.88f * pulse);
                if (!compactQueue) {
                    DrawStarSpike(g, tipX, y + h * 0.5f, 13.0f * m_scale * pulse, 0.0f,
                                  light ? 30 : 255, light ? 41 : 255, light ? 59 : 255, 0.85f * pulse);
                }
            }
            return;
        }

        if (m_settings.barTheme == BarTheme::Liquid) {
            float lh = compactQueue ? (9.0f * m_scale) : (30.0f * m_scale);
            float ly = y + (h - lh) * 0.5f;
            float rad = lh * 0.5f;
            Gdiplus::GraphicsPath tp;
            AddRoundRectPath(tp, x, ly, w, lh, rad);

            Gdiplus::LinearGradientBrush obsBg(
                Gdiplus::PointF(x, ly),
                Gdiplus::PointF(x, ly + lh),
                Gdiplus::Color(246, 7, 5, 20), Gdiplus::Color(250, 17, 13, 38));
            obsBg.SetWrapMode(Gdiplus::WrapModeTileFlipXY);
            g.FillPath(&obsBg, &tp);

            auto stLiq = g.Save();
            g.SetClip(&tp);

            float loopT = paused ? 0.25f : std::fmod(m_simClock * 0.44f, 1.0f);
            struct WaveStop {
                float offset;
                uint8_t r;
                uint8_t g;
                uint8_t b;
                float a;
                float rxFrac;
                float yFrac;
            };
            const WaveStop waves[4] = {
                {0.00f, 255, 162, 34, 0.90f, 0.28f, 0.72f},
                {0.25f, 118, 240, 162, 0.85f, 0.30f, 0.68f},
                {0.52f, 56, 189, 248, 0.88f, 0.31f, 0.64f},
                {0.78f, 224, 64, 251, 0.92f, 0.29f, 0.68f},
            };

            auto drawWrapCloud = [&](float cx, float cy, float rx, float ry, uint8_t cr, uint8_t cg, uint8_t cb, float alpha) {
                if (rx < 2.0f || ry < 2.0f || alpha <= 0.01f) return;
                Gdiplus::GraphicsPath ep;
                ep.AddEllipse(cx - rx, cy - ry, rx * 2.0f, ry * 2.0f);
                Gdiplus::PathGradientBrush pgb(&ep);
                BYTE ca = static_cast<BYTE>(ClampF(alpha, 0.0f, 1.0f) * 255.0f);
                pgb.SetCenterColor(Gdiplus::Color(ca, cr, cg, cb));
                Gdiplus::Color sur(0, cr, cg, cb);
                int cnt = 1;
                pgb.SetSurroundColors(&sur, &cnt);
                g.FillEllipse(&pgb, cx - rx, cy - ry, rx * 2.0f, ry * 2.0f);
            };

            float fillClipW = compactQueue ? (max)(rad * 2.0f, w * prog) : w;
            if (compactQueue) {
                Gdiplus::GraphicsPath progMask;
                AddRoundRectPath(progMask, x, ly, fillClipW, lh, rad);
                g.SetClip(&progMask, Gdiplus::CombineModeIntersect);
            }

            for (const auto& ws : waves) {
                float u = std::fmod(loopT + ws.offset, 1.0f);
                float rx = w * ws.rxFrac;
                float ry = lh * 0.78f;
                float cy = ly + lh * ws.yFrac;
                float cxMain = x + u * w;
                float waveMul = paused ? 0.50f : 1.0f;
                drawWrapCloud(cxMain, cy, rx, ry, ws.r, ws.g, ws.b, ws.a * waveMul);
                drawWrapCloud(cxMain - w, cy, rx, ry, ws.r, ws.g, ws.b, ws.a * waveMul);
                drawWrapCloud(cxMain + w, cy, rx, ry, ws.r, ws.g, ws.b, ws.a * waveMul);
            }

            if (!compactQueue) {
                float lipH = lh * 0.42f;
                Gdiplus::RectF lipRc(x, ly + lh - lipH, w, lipH);
                Gdiplus::LinearGradientBrush lipBr(
                    Gdiplus::PointF(lipRc.X, lipRc.Y),
                    Gdiplus::PointF(lipRc.X, lipRc.GetBottom()),
                    Gdiplus::Color(0, 255, 255, 255), Gdiplus::Color(156, 255, 255, 255));
                lipBr.SetWrapMode(Gdiplus::WrapModeTileFlipXY);
                g.FillRectangle(&lipBr, lipRc);

                if (!paused) {
                    float sheenX = x + loopT * (w + w * 0.36f) - w * 0.18f;
                    drawWrapCloud(sheenX, ly + lh * 0.46f, w * 0.16f, lh * 0.65f, 255, 255, 255, 0.30f);
                }

                Gdiplus::LinearGradientBrush topGlint(
                    Gdiplus::PointF(x, ly),
                    Gdiplus::PointF(x, ly + lh * 0.34f),
                    Gdiplus::Color(72, 255, 255, 255), Gdiplus::Color(0, 255, 255, 255));
                topGlint.SetWrapMode(Gdiplus::WrapModeTileFlipXY);
                g.FillRectangle(&topGlint, Gdiplus::RectF(x, ly, w, lh * 0.34f));
            }

            g.Restore(stLiq);

            Gdiplus::Pen liqRim(light ? Gdiplus::Color(110, 255, 255, 255) : Gdiplus::Color(135, 255, 255, 255),
                                (compactQueue ? 0.9f : 1.15f) * m_scale);
            g.DrawPath(&liqRim, &tp);
            return;
        }

        if (m_settings.barTheme == BarTheme::GreenFlash) {
            if (compactQueue) {
                float trH = 6.5f * m_scale;
                float trY = y + (h - trH) * 0.5f;
                Gdiplus::GraphicsPath tk, fl;
                AddRoundRectPath(tk, x, trY, w, trH, trH * 0.5f);
                Gdiplus::SolidBrush tkBr(Gdiplus::Color(255, 20, 24, 26));
                g.FillPath(&tkBr, &tk);
                float fillW = (max)(trH, w * prog);
                float actX = x + fillW;
                DrawRadialBloom(g, actX, y + h * 0.5f, 11.0f * m_scale, 44, 242, 114, paused ? 0.30f : 0.65f);
                AddRoundRectPath(fl, x, trY, fillW, trH, trH * 0.5f);
                Gdiplus::LinearGradientBrush gf(Gdiplus::PointF(x, 0), Gdiplus::PointF(actX + 1.0f, 0),
                                                Gdiplus::Color(255, 27, 212, 94), Gdiplus::Color(255, 94, 255, 150));
                g.FillPath(&gf, &fl);
                return;
            }

            float gh = (min)(40.0f * m_scale, h);
            float gy = y + (h - gh) * 0.5f;
            Gdiplus::GraphicsPath bg;
            AddRoundRectPath(bg, x, gy, w, gh, gh * 0.5f);
            Gdiplus::SolidBrush blk(Gdiplus::Color(255, 0, 0, 0));
            g.FillPath(&blk, &bg);
            Gdiplus::Pen rim(Gdiplus::Color(40, 255, 255, 255), 1.0f);
            g.DrawPath(&rim, &bg);

            float padIn = 18.0f * m_scale;
            float etaReserve = 52.0f * m_scale;
            float barX = x + padIn;
            float barW = w - padIn - etaReserve;
            float trH = 7.0f * m_scale;
            float trY = gy + (gh - trH) * 0.5f;

            Gdiplus::GraphicsPath tk, fl;
            AddRoundRectPath(tk, barX, trY, barW, trH, trH * 0.5f);
            Gdiplus::SolidBrush tkBr(Gdiplus::Color(255, 38, 41, 43));
            g.FillPath(&tkBr, &tk);

            float actX = barX + barW * prog;
            DrawRadialBloom(g, actX, gy + gh * 0.5f, 26.0f * m_scale, 44, 242, 114, paused ? 0.35f : 0.72f);
            AddRoundRectPath(fl, barX, trY, (max)(trH, actX - barX), trH, trH * 0.5f);
            Gdiplus::LinearGradientBrush gf(Gdiplus::PointF(barX, 0), Gdiplus::PointF(actX + 1.0f, 0),
                                            Gdiplus::Color(255, 27, 212, 94), Gdiplus::Color(255, 94, 255, 150));
            g.FillPath(&gf, &fl);

            float pillW = 46.0f * m_scale;
            float pillH = 20.0f * m_scale;
            float pillX = ClampF(actX - pillW * 0.6f, barX, barX + barW - pillW);
            float pillY = gy + (gh - pillH) * 0.5f;
            Gdiplus::RectF gRc(pillX, pillY, pillW, pillH);
            if (outGreenPill) *outGreenPill = gRc;
            Gdiplus::GraphicsPath pl;
            AddRoundRectPath(pl, pillX, pillY, pillW, pillH, pillH * 0.5f);
            Gdiplus::SolidBrush plBr(paused ? Gdiplus::Color(255, 56, 158, 96) : Gdiplus::Color(255, 38, 232, 107));
            g.FillPath(&plBr, &pl);

            Gdiplus::SolidBrush wBr(Gdiplus::Color(255, 255, 255, 255));
            float bx = pillX + 9.0f * m_scale;
            float by2 = pillY + 4.0f * m_scale;
            Gdiplus::PointF bolt[6] = {
                {bx + 3.5f * m_scale, by2},
                {bx - 0.8f * m_scale, by2 + 6.5f * m_scale},
                {bx + 2.2f * m_scale, by2 + 6.5f * m_scale},
                {bx + 1.0f * m_scale, by2 + 12.0f * m_scale},
                {bx + 6.0f * m_scale, by2 + 5.0f * m_scale},
                {bx + 2.8f * m_scale, by2 + 5.0f * m_scale}
            };
            g.FillPolygon(&wBr, bolt, 6);
            return;
        }

        // 5-11: Continuous 0% -> 100% Dot-Matrix Particle Bars
        float fh = compactQueue ? (9.5f * m_scale) : (32.0f * m_scale);
        float fy = y + (h - fh) * 0.5f;
        Gdiplus::Color bgCol(255, 9, 6, 20);
        if (m_settings.barTheme == BarTheme::Singularity) bgCol = Gdiplus::Color(255, 6, 5, 7);
        else if (m_settings.barTheme == BarTheme::Aurora) bgCol = Gdiplus::Color(255, 3, 9, 15);
        else if (m_settings.barTheme == BarTheme::Starfall) bgCol = Gdiplus::Color(255, 14, 7, 33);
        else if (m_settings.barTheme == BarTheme::PixelComet) bgCol = Gdiplus::Color(255, 7, 12, 34);
        else if (m_settings.barTheme == BarTheme::Supernova) bgCol = Gdiplus::Color(255, 18, 7, 27);
        else if (m_settings.barTheme == BarTheme::Eureka) bgCol = Gdiplus::Color(255, 6, 12, 53);

        Gdiplus::GraphicsPath cap;
        AddRoundRectPath(cap, x, fy, w, fh, (compactQueue ? 4.5f : 10.0f) * m_scale);
        Gdiplus::SolidBrush capBr(bgCol);
        g.FillPath(&capBr, &cap);

        auto st = g.Save();
        g.SetClip(&cap);

        float pitch = (compactQueue ? 3.8f : 6.2f) * m_scale;
        float dot = (compactQueue ? 2.3f : 3.7f) * m_scale;
        int cols = (max)(12, static_cast<int>(std::floor((w - 10.0f * m_scale) / pitch)));
        int rows = compactQueue ? 2 : 4;
        float ox = x + (w - cols * pitch + (pitch - dot)) * 0.5f;
        float oy = fy + (fh - rows * pitch + (pitch - dot)) * 0.5f;
        float litCols = ClampF(prog * static_cast<float>(cols), 0.5f, static_cast<float>(cols));
        float headPx = ox + litCols * pitch;
        float tSim = m_simClock;

        for (int c = 0; c < cols; ++c) {
            float u = static_cast<float>(c) / static_cast<float>((max)(1, cols - 1));
            float filledAmt = ClampF(litCols - static_cast<float>(c), 0.0f, 1.0f);
            for (int r = 0; r < rows; ++r) {
                float dx = ox + static_cast<float>(c) * pitch;
                float dy = oy + static_cast<float>(r) * pitch;
                uint8_t cr = 255, cg = 255, cb = 255;
                float a = 0.06f;

                if (m_settings.barTheme == BarTheme::Galaxy) {
                    if (filledAmt > 0.0f) {
                        float sp = 0.5f + 0.5f * std::sin(tSim * 4.5f + c * 1.4f + r * 2.1f);
                        cr = static_cast<uint8_t>(110 + u * 130);
                        cg = static_cast<uint8_t>(75 + sp * 110);
                        cb = 255;
                        a = (0.38f + 0.62f * sp) * filledAmt;
                    } else {
                        cr = 70; cg = 55; cb = 120; a = 0.14f;
                    }
                } else if (m_settings.barTheme == BarTheme::Singularity) {
                    float distHead = std::fabs(static_cast<float>(c) - litCols);
                    if (distHead < 3.5f) {
                        float rim = 1.0f - distHead / 3.5f;
                        cr = static_cast<uint8_t>(110 + rim * 145);
                        cg = static_cast<uint8_t>(170 + rim * 85);
                        cb = 255;
                        a = 0.35f + 0.65f * rim;
                    } else if (filledAmt > 0.0f) {
                        float wv = 0.5f + 0.5f * std::sin(tSim * 3.8f + c * 0.4f + r);
                        cr = 75; cg = static_cast<uint8_t>(120 + 70 * wv); cb = 255;
                        a = (0.28f + 0.45f * wv) * filledAmt;
                    } else {
                        cr = 25; cg = 32; cb = 52; a = 0.12f;
                    }
                } else if (m_settings.barTheme == BarTheme::Aurora) {
                    float band = 0.5f + 0.5f * std::sin(u * 6.5f - tSim * 2.2f + r * 0.8f);
                    if (filledAmt > 0.0f) {
                        cr = static_cast<uint8_t>(40 + band * 70);
                        cg = static_cast<uint8_t>(200 + band * 55);
                        cb = static_cast<uint8_t>(210 - band * 55);
                        a = (0.35f + 0.65f * band) * filledAmt;
                    } else {
                        cr = 24; cg = 88; cb = 100; a = 0.16f + 0.08f * band;
                    }
                } else if (m_settings.barTheme == BarTheme::Starfall) {
                    if (filledAmt > 0.0f) {
                        float pulse = 0.5f + 0.5f * std::sin(tSim * 5.0f + c * 0.7f - r * 0.9f);
                        cr = static_cast<uint8_t>(160 + u * 90);
                        cg = static_cast<uint8_t>(110 + pulse * 100);
                        cb = 255;
                        a = (0.42f + 0.58f * pulse) * filledAmt;
                    } else {
                        cr = 90; cg = 65; cb = 155; a = 0.14f;
                    }
                } else if (m_settings.barTheme == BarTheme::PixelComet) {
                    float distHead = litCols - static_cast<float>(c);
                    if (distHead >= 0.0f && distHead < 6.0f) {
                        float tail = 1.0f - distHead / 6.0f;
                        cr = static_cast<uint8_t>(135 + tail * 120);
                        cg = static_cast<uint8_t>(215 + tail * 40);
                        cb = 255;
                        a = 0.45f + 0.55f * tail;
                    } else if (filledAmt > 0.0f) {
                        cr = 45; cg = 148; cb = 245; a = 0.44f * filledAmt;
                    } else {
                        cr = 32; cg = 68; cb = 128; a = 0.14f;
                    }
                } else if (m_settings.barTheme == BarTheme::Supernova) {
                    float ring = std::fmod(tSim * 14.0f, 18.0f);
                    float dRing = std::fabs((litCols - static_cast<float>(c)) - ring);
                    if (filledAmt > 0.0f) {
                        float flare = dRing < 1.5f ? 1.0f : (0.5f + 0.5f * std::sin(tSim * 4.2f + c + r));
                        cr = 255; cg = static_cast<uint8_t>(95 + flare * 135); cb = static_cast<uint8_t>(185 + flare * 70);
                        a = (0.40f + 0.60f * flare) * filledAmt;
                    } else {
                        cr = 120; cg = 42; cb = 110; a = 0.14f;
                    }
                } else { // Eureka
                    if (filledAmt > 0.0f) {
                        float bub = 0.5f + 0.5f * std::sin(tSim * 4.6f + c * 1.1f + (rows - 1 - r) * 1.4f);
                        cr = static_cast<uint8_t>(55 + bub * 140);
                        cg = static_cast<uint8_t>(185 + bub * 65);
                        cb = 255;
                        a = (0.42f + 0.58f * bub) * filledAmt;
                    } else {
                        cr = 38; cg = 75; cb = 165; a = 0.15f;
                    }
                }

                BYTE ca = static_cast<BYTE>(ClampF(a, 0.0f, 1.0f) * 255.0f);
                Gdiplus::SolidBrush dotBr(Gdiplus::Color(ca, cr, cg, cb));
                g.FillRectangle(&dotBr, dx, dy, dot, dot);
            }
        }

        if (m_settings.barTheme == BarTheme::Supernova && prog > 0.01f && !compactQueue) {
            DrawRadialBloom(g, headPx, y + h * 0.5f, 16.0f * m_scale, 255, 130, 220, 0.78f);
            DrawStarSpike(g, headPx, y + h * 0.5f, 13.0f * m_scale, tSim * 28.0f, 255, 220, 255, 0.86f);
        } else if (prog > 0.01f) {
            DrawRadialBloom(g, headPx, y + h * 0.5f, (compactQueue ? 7.0f : 12.0f) * m_scale, 210, 240, 255, 0.55f);
        }

        g.Restore(st);
        Gdiplus::Pen rim(light ? Gdiplus::Color(40, 18, 21, 24) : Gdiplus::Color(30, 255, 255, 255), 1.0f);
        g.DrawPath(&rim, &cap);
    }

    void RenderThroughputGraph(Gdiplus::Graphics& g, bool light, float alphaMul = 1.0f) {
        if (m_speedHistory.size() < 2 || alphaMul <= 0.01f) return;
        float gx = m_graphBoxRect.X + 10.0f * m_scale;
        float gy = m_graphBoxRect.Y + 30.0f * m_scale;
        float gw = m_graphBoxRect.Width - 20.0f * m_scale;
        float gh = m_graphBoxRect.Height - 40.0f * m_scale;
        float maxV = (max)(15.0f, m_peakSpeed * 1.25f);

        auto scA = [&](BYTE base) -> BYTE {
            return static_cast<BYTE>(ClampF(static_cast<float>(base) * alphaMul, 0.0f, 255.0f));
        };
        Gdiplus::Pen gridPen(light ? Gdiplus::Color(scA(20), 18, 21, 24) : Gdiplus::Color(scA(22), 255, 255, 255), 1.0f);
        g.DrawLine(&gridPen, gx, gy + gh * 0.5f, gx + gw, gy + gh * 0.5f);

        std::vector<Gdiplus::PointF> pts;
        pts.reserve(m_speedHistory.size());
        for (size_t i = 0; i < m_speedHistory.size(); ++i) {
            float u = static_cast<float>(i) / static_cast<float>(m_speedHistory.size() - 1);
            float vNorm = ClampF(m_speedHistory[i] / maxV, 0.0f, 1.0f);
            pts.emplace_back(gx + u * gw, gy + gh - vNorm * (gh - 4.0f * m_scale));
        }

        Gdiplus::GraphicsPath fillPath;
        fillPath.AddLine(gx, gy + gh, pts[0].X, pts[0].Y);
        fillPath.AddLines(pts.data(), static_cast<INT>(pts.size()));
        fillPath.AddLine(pts.back().X, pts.back().Y, gx + gw, gy + gh);
        fillPath.CloseFigure();

        bool isLegacy = (m_settings.theme == DialogTheme::Legacy);
        Gdiplus::Color topCol = isLegacy ? Gdiplus::Color(scA(71), 96, 165, 250) : (light ? Gdiplus::Color(scA(55), 31, 41, 51) : Gdiplus::Color(scA(65), 226, 235, 228));
        Gdiplus::Color botCol = isLegacy ? Gdiplus::Color(scA(5), 96, 165, 250) : (light ? Gdiplus::Color(scA(4), 31, 41, 51) : Gdiplus::Color(scA(4), 226, 235, 228));
        Gdiplus::LinearGradientBrush areaBr(Gdiplus::PointF(0, gy), Gdiplus::PointF(0, gy + gh), topCol, botCol);
        g.FillPath(&areaBr, &fillPath);

        Gdiplus::Pen linePen(isLegacy ? Gdiplus::Color(scA(235), 96, 165, 250) : (light ? Gdiplus::Color(scA(215), 31, 41, 51) : Gdiplus::Color(scA(235), 226, 235, 228)), 1.8f * m_scale);
        g.DrawLines(&linePen, pts.data(), static_cast<INT>(pts.size()));
    }

    // Analytic per-pixel SDF rounded-rectangle RGB border shader (zero corner polygon aliasing).
    void RenderLiquidBorderProgress(Gdiplus::Graphics& g, float outerR, float cardScale, float cardOffY) const {
        if (m_settings.barTheme != BarTheme::Liquid || !m_dibBits || m_canvasW <= 0 || m_canvasH <= 0) return;
        const float prog = m_telem.isCalculating
            ? ClampF(0.30f + 0.18f * std::sin(m_clock * 2.2f), 0.02f, 1.0f)
            : ClampF(m_visualProgress, 0.0f, 1.0f);
        if (prog <= 0.004f) return;

        g.Flush(Gdiplus::FlushIntentionSync);

        const float sc = m_scale * cardScale;
        const float W = m_cardRect.Width * cardScale;
        const float H = m_cardRect.Height * cardScale;
        const float hw = W * 0.5f;
        const float hh = H * 0.5f;
        const float R = (max)(1.0f, (min)(outerR * cardScale, (min)(hw, hh)));
        const float hx = (max)(0.0f, hw - R);
        const float hy = (max)(0.0f, hh - R);
        const float sx = hx * 2.0f;
        const float sy = hy * 2.0f;
        const float arcLen = 0.5f * kPi * R;
        const float totalLen = 2.0f * (sx + sy) + 4.0f * arcLen;
        if (totalLen < 4.0f) return;

        const float midX = m_cardRect.X + m_cardRect.Width * 0.5f;
        const float midY = m_cardRect.Y + m_cardRect.Height * 0.5f + cardOffY;
        const float activeLen = totalLen * prog;
        const bool fullLoop = (prog >= 0.999f);
        const float phaseShift = (m_telem.isPaused || m_telem.isInterrupted) ? 0.0f : std::fmod(m_simClock * 0.16f, 1.0f);

        auto evalLocalAt = [&](float dist, float& outX, float& outY) {
            float rem = ClampF(dist, 0.0f, totalLen);
            float lens[9] = {hx, arcLen, sy, arcLen, sx, arcLen, sy, arcLen, hx};
            for (int seg = 0; seg < 9; ++seg) {
                if (lens[seg] <= 0.001f && seg < 8) continue;
                if (rem <= lens[seg] || seg == 8) {
                    float t = lens[seg] > 0.001f ? ClampF(rem / lens[seg], 0.0f, 1.0f) : 0.0f;
                    switch (seg) {
                        case 0: outX = -hx * t; outY = -hh; return;
                        case 1: { float a = -kPi * 0.5f - t * kPi * 0.5f; outX = -hx + R * std::cos(a); outY = -hy + R * std::sin(a); return; }
                        case 2: outX = -hw; outY = -hy + sy * t; return;
                        case 3: { float a = kPi - t * kPi * 0.5f; outX = -hx + R * std::cos(a); outY = hy + R * std::sin(a); return; }
                        case 4: outX = -hx + sx * t; outY = hh; return;
                        case 5: { float a = kPi * 0.5f - t * kPi * 0.5f; outX = hx + R * std::cos(a); outY = hy + R * std::sin(a); return; }
                        case 6: outX = hw; outY = hy - sy * t; return;
                        case 7: { float a = -t * kPi * 0.5f; outX = hx + R * std::cos(a); outY = -hy + R * std::sin(a); return; }
                        default: outX = hx * (1.0f - t); outY = -hh; return;
                    }
                }
                rem -= lens[seg];
            }
            outX = 0.0f;
            outY = -hh;
        };

        float headX = 0.0f, headY = -hh;
        evalLocalAt(activeLen, headX, headY);

        const float glowPad = 14.0f * sc;
        const float innerMargin = 3.2f * sc;
        const int xStart = (max)(0, static_cast<int>(std::floor(midX - hw - glowPad)));
        const int xEnd = (min)(m_canvasW - 1, static_cast<int>(std::ceil(midX + hw + glowPad)));
        const int yStart = (max)(0, static_cast<int>(std::floor(midY - hh - glowPad)));
        const int yEnd = (min)(m_canvasH - 1, static_cast<int>(std::ceil(midY + hh + glowPad)));

        const float holeL = midX - (max)(0.0f, hx - 1.0f * sc);
        const float holeR = midX + (max)(0.0f, hx - 1.0f * sc);
        const float holeT = midY - (max)(0.0f, hy - 1.0f * sc);
        const float holeB = midY + (max)(0.0f, hy - 1.0f * sc);
        const int skipX0 = static_cast<int>(std::ceil(holeL));
        const int skipX1 = static_cast<int>(std::floor(holeR));

        uint32_t* pixels = static_cast<uint32_t*>(m_dibBits);
        const float glowSigma2 = 2.0f * (4.4f * sc) * (4.4f * sc);

        auto overBlend = [](float& dA, float& dR, float& dG, float& dB, float sA, float sR, float sG, float sB) {
            if (sA <= 0.0005f) return;
            float inv = 1.0f - sA;
            dR = sR + dR * inv;
            dG = sG + dG * inv;
            dB = sB + dB * inv;
            dA = sA + dA * inv;
        };

        for (int yi = yStart; yi <= yEnd; ++yi) {
            float fy = static_cast<float>(yi) + 0.5f;
            float py = fy - midY;
            bool inHoleY = (fy > holeT && fy < holeB && skipX1 > skipX0);
            uint32_t* row = pixels + static_cast<size_t>(yi) * m_canvasW;

            for (int xi = xStart; xi <= xEnd; ++xi) {
                if (inHoleY && xi >= skipX0 && xi <= skipX1) {
                    xi = skipX1;
                    continue;
                }
                float px = (static_cast<float>(xi) + 0.5f) - midX;
                float ax = std::fabs(px) - hx;
                float ay = std::fabs(py) - hy;
                float axm = (max)(ax, 0.0f);
                float aym = (max)(ay, 0.0f);
                float sd = (min)((max)(ax, ay), 0.0f) + std::sqrt(axm * axm + aym * aym) - R;
                if (sd < -innerMargin || sd > glowPad) continue;

                float s = 0.0f;
                if (ax > 0.0f && ay > 0.0f) {
                    float ang = std::atan2(std::fabs(py) - hy, std::fabs(px) - hx);
                    if (px < 0.0f && py < 0.0f) {
                        s = hx + (kPi * 0.5f - ang) * R;
                    } else if (px < 0.0f) {
                        s = hx + arcLen + sy + ang * R;
                    } else if (py >= 0.0f) {
                        s = hx + 2.0f * arcLen + sy + sx + (kPi * 0.5f - ang) * R;
                    } else {
                        s = hx + 3.0f * arcLen + 2.0f * sy + sx + ang * R;
                    }
                } else if (ay >= ax) {
                    if (py < 0.0f) {
                        s = (px <= 0.0f) ? ClampF(-px, 0.0f, hx) : (totalLen - ClampF(px, 0.0f, hx));
                    } else {
                        s = hx + 2.0f * arcLen + sy + ClampF(px + hx, 0.0f, sx);
                    }
                } else {
                    if (px < 0.0f) {
                        s = hx + arcLen + ClampF(py + hy, 0.0f, sy);
                    } else {
                        s = hx + 3.0f * arcLen + sy + sx + ClampF(hy - py, 0.0f, sy);
                    }
                }

                float rimDist = std::fabs(sd);
                float glowDist = (sd > 0.0f) ? sd : 0.0f;
                bool useCapDist = false;
                if (!fullLoop && s > activeLen) {
                    useCapDist = true;
                    float dStart = std::hypot(px, py + hh);
                    float dHead = std::hypot(px - headX, py - headY);
                    float dCap = (min)(dStart, dHead);
                    rimDist = dCap;
                    glowDist = dCap;
                }

                float rimCov = ClampF(1.0f - (rimDist - 0.85f * sc) / (1.15f * sc), 0.0f, 1.0f);
                float coreCov = ClampF(1.0f - (rimDist - 0.15f * sc) / (0.80f * sc), 0.0f, 1.0f);
                float glowCov = ((sd > 0.0f) || useCapDist)
                    ? (0.28f * std::exp(-(glowDist * glowDist) / glowSigma2) *
                       ClampF(1.0f - glowDist / glowPad, 0.0f, 1.0f) *
                       (sd > 0.0f ? ClampF(sd / (0.9f * sc), 0.0f, 1.0f) : 0.0f))
                    : 0.0f;
                if (rimCov <= 0.001f && coreCov <= 0.001f && glowCov <= 0.001f) continue;

                float colDist = useCapDist ? ((std::hypot(px, py + hh) < std::hypot(px - headX, py - headY)) ? 0.0f : activeLen) : s;
                Gdiplus::Color pc = SamplePrismColor((colDist / totalLen) * 1.45f + phaseShift, 255);
                float pr = static_cast<float>(pc.GetR()) / 255.0f;
                float pg = static_cast<float>(pc.GetG()) / 255.0f;
                float pb = static_cast<float>(pc.GetB()) / 255.0f;

                uint32_t dst = row[xi];
                float dA = static_cast<float>((dst >> 24) & 0xFF) / 255.0f;
                float dR = static_cast<float>((dst >> 16) & 0xFF) / 255.0f;
                float dG = static_cast<float>((dst >> 8) & 0xFF) / 255.0f;
                float dB = static_cast<float>(dst & 0xFF) / 255.0f;

                if (glowCov > 0.001f) {
                    overBlend(dA, dR, dG, dB, glowCov, glowCov * pr, glowCov * pg, glowCov * pb);
                }
                if (rimCov > 0.001f) {
                    float rA = rimCov * 0.92f;
                    overBlend(dA, dR, dG, dB, rA, rA * pr, rA * pg, rA * pb);
                }
                if (coreCov > 0.001f) {
                    float cA = coreCov * 0.72f;
                    overBlend(dA, dR, dG, dB, cA, cA, cA, cA);
                }

                uint32_t outA = static_cast<uint32_t>(ClampF(dA * 255.0f + 0.5f, 0.0f, 255.0f));
                uint32_t outR = static_cast<uint32_t>(ClampF(dR * 255.0f + 0.5f, 0.0f, static_cast<float>(outA)));
                uint32_t outG = static_cast<uint32_t>(ClampF(dG * 255.0f + 0.5f, 0.0f, static_cast<float>(outA)));
                uint32_t outB = static_cast<uint32_t>(ClampF(dB * 255.0f + 0.5f, 0.0f, static_cast<float>(outA)));
                row[xi] = (outA << 24) | (outR << 16) | (outG << 8) | outB;
            }
        }

        if (prog > 0.01f && prog < 0.999f) {
            Gdiplus::Color hc = SamplePrismColor((activeLen / totalLen) * 1.45f + phaseShift, 255);
            float hxWorld = m_cardRect.X + m_cardRect.Width * 0.5f + headX / cardScale;
            float hyWorld = m_cardRect.Y + m_cardRect.Height * 0.5f + headY / cardScale;
            DrawRadialBloom(g, hxWorld, hyWorld, 10.0f * m_scale, hc.GetR(), hc.GetG(), hc.GetB(), 0.72f);
            DrawRadialBloom(g, hxWorld, hyWorld, 5.0f * m_scale, 255, 255, 255, 0.85f);
        }
    }

    void DrawCardOuterRim(Gdiplus::Graphics& g, const Gdiplus::GraphicsPath& outerPath,
                          const Gdiplus::RectF& rect, float alphaMul = 1.0f) const {
        DrawGlassCardRim(g, outerPath, rect, m_settings.theme, alphaMul);
    }

    void RenderAndPresent() {
        if (!m_hwnd || !m_dibBits || m_canvasW <= 0 || m_canvasH <= 0) return;

        int presentX = m_winX;
        int presentY = m_winY;
        const bool modalMode = IsModalActive();
        const bool queueMode = IsQueueMode();

        int capCount = modalMode ? 0 : (queueMode ? static_cast<int>(m_telem.jobs.size()) : 1);
        if (capCount != m_lastCaptionCount) {
            m_lastCaptionCount = capCount;
            std::wstring cap = modalMode
                ? L"Resolve File Conflicts - MCD"
                : (queueMode ? (L"Queue (" + std::to_wstring(capCount) + L" jobs) - MCD") : L"Copying items - MCD");
            SetWindowTextW(m_hwnd, cap.c_str());
        }

        memset(m_dibBits, 0, static_cast<size_t>(m_canvasW) * m_canvasH * 4);
        Gdiplus::Bitmap canvas(m_canvasW, m_canvasH, m_canvasW * 4, PixelFormat32bppPARGB, static_cast<BYTE*>(m_dibBits));
        Gdiplus::Graphics g(&canvas);
        g.SetSmoothingMode(Gdiplus::SmoothingModeHighQuality);
        g.SetPixelOffsetMode(Gdiplus::PixelOffsetModeHighQuality);

        std::unique_ptr<Gdiplus::Bitmap> blurredBmp;
        if (UsesBlurBackdrop() && !m_monPixels.empty() && m_monW > 0 && m_monH > 0) {
            blurredBmp = std::make_unique<Gdiplus::Bitmap>(
                m_monW, m_monH, m_monW * 4, PixelFormat32bppPARGB,
                reinterpret_cast<BYTE*>(m_monPixels.data()));
        }

        auto drawBlurredBackdrop = [&]() {
            if (!blurredBmp) return;
            float sx = ClampF(static_cast<float>(presentX - m_monRect.left) * 0.5f, 0.0f, static_cast<float>(m_monW - 1));
            float sy = ClampF(static_cast<float>(presentY - m_monRect.top) * 0.5f, 0.0f, static_cast<float>(m_monH - 1));
            float sw = ClampF(static_cast<float>(m_canvasW) * 0.5f, 1.0f, static_cast<float>(m_monW) - sx);
            float sh = ClampF(static_cast<float>(m_canvasH) * 0.5f, 1.0f, static_cast<float>(m_monH) - sy);
            auto prevMode = g.GetInterpolationMode();
            g.SetInterpolationMode(Gdiplus::InterpolationModeBilinear);
            g.DrawImage(blurredBmp.get(),
                        Gdiplus::RectF(0.0f, 0.0f, static_cast<float>(m_canvasW), static_cast<float>(m_canvasH)),
                        sx, sy, sw, sh, Gdiplus::UnitPixel);
            g.SetInterpolationMode(prevMode);
        };

        const bool light = IsLightTheme();
        const bool isGlass = IsGlassTheme();
        const float outerR = (modalMode || queueMode ? 24.0f : 28.0f) * m_scale;

        float visFactor = ClampF(m_openProgress, 0.0f, 1.0f) * (1.0f - EaseOutCubic(m_minAnim));
        float ease = m_settings.enableAnimations ? EaseOutCubic(visFactor) : (m_isMinimizing ? 0.0f : visFactor);
        float cardScale = m_settings.enableAnimations ? (0.93f + 0.07f * ease) : 1.0f;
        float cardOffY = m_settings.enableAnimations ? ((1.0f - ease) * (m_isMinimizing ? 22.0f : 12.0f) * m_scale) : 0.0f;
        float cxMid = m_cardRect.X + m_cardRect.Width * 0.5f;
        float cyMid = m_cardRect.Y + m_cardRect.Height * 0.5f;
        if (cardScale < 0.9999f || std::fabs(cardOffY) > 0.01f) {
            g.TranslateTransform(cxMid, cyMid + cardOffY);
            g.ScaleTransform(cardScale, cardScale);
            g.TranslateTransform(-cxMid, -cyMid);
        }

        DrawSoftDropShadow(g, m_cardRect.X, m_cardRect.Y, m_cardRect.Width, m_cardRect.Height, outerR, light ? 0.72f : 0.96f);

        Gdiplus::GraphicsPath outerPath;
        AddRoundRectPath(outerPath, m_cardRect.X, m_cardRect.Y, m_cardRect.Width, m_cardRect.Height, outerR);

        if (isGlass) {
            if (!m_monPixels.empty() && m_monW > 0 && m_monH > 0) {
                int bw = (max)(1, static_cast<int>(std::ceil(m_cardRect.Width)));
                int bh = (max)(1, static_cast<int>(std::ceil(m_cardRect.Height)));
                if (m_glassCacheW != bw || m_glassCacheH != bh ||
                    m_glassCacheX != presentX || m_glassCacheY != presentY ||
                    m_glassCacheTheme != m_settings.theme || m_glassCacheTr != m_settings.transparentPercent ||
                    m_cachedGlassCard.empty()) {
                    BuildFigmaGlassBuffer(
                        m_cachedGlassCard, bw, bh, outerR, m_scale,
                        static_cast<float>(presentX) + m_cardRect.X,
                        static_cast<float>(presentY) + m_cardRect.Y,
                        m_monRect, m_rawMonPixels, m_monPixels, m_monW, m_monH,
                        m_settings.theme, m_settings.transparentPercent);
                    m_glassCacheW = bw;
                    m_glassCacheH = bh;
                    m_glassCacheX = presentX;
                    m_glassCacheY = presentY;
                    m_glassCacheTheme = m_settings.theme;
                    m_glassCacheTr = m_settings.transparentPercent;
                }
                if (!m_cachedGlassCard.empty()) {
                    Gdiplus::Bitmap glassBmp(bw, bh, bw * 4, PixelFormat32bppPARGB,
                                             reinterpret_cast<BYTE*>(m_cachedGlassCard.data()));
                    auto stG = g.Save();
                    g.SetClip(&outerPath);
                    g.DrawImage(&glassBmp, m_cardRect.X, m_cardRect.Y, static_cast<float>(bw), static_cast<float>(bh));
                    g.Restore(stG);
                }
            } else {
                Gdiplus::SolidBrush fallBr(light ? Gdiplus::Color(218, 240, 246, 252) : Gdiplus::Color(220, 18, 20, 26));
                g.FillPath(&fallBr, &outerPath);
            }
            DrawCardOuterRim(g, outerPath, m_cardRect, 1.0f);
        } else if (m_settings.theme == DialogTheme::Legacy) {
            Gdiplus::SolidBrush matBr(Gdiplus::Color(248, 20, 21, 24));
            g.FillPath(&matBr, &outerPath);
            DrawCardOuterRim(g, outerPath, m_cardRect, 1.0f);
        } else { // Bright
            if (blurredBmp) {
                auto st = g.Save();
                g.SetClip(&outerPath);
                drawBlurredBackdrop();
                Gdiplus::LinearGradientBrush topGlow(
                    Gdiplus::PointF(m_cardRect.X, m_cardRect.Y),
                    Gdiplus::PointF(m_cardRect.X, m_cardRect.Y + 34.0f * m_scale),
                    Gdiplus::Color(70, 255, 255, 255), Gdiplus::Color(0, 255, 255, 255));
                topGlow.SetWrapMode(Gdiplus::WrapModeTileFlipXY);
                g.FillRectangle(&topGlow, Gdiplus::RectF(m_cardRect.X, m_cardRect.Y, m_cardRect.Width, 34.0f * m_scale));
                g.Restore(st);
            }
            Gdiplus::SolidBrush brFill(Gdiplus::Color(214, 246, 248, 250));
            g.FillPath(&brFill, &outerPath);
            DrawCardOuterRim(g, outerPath, m_cardRect, 1.0f);
        }

        RenderLiquidBorderProgress(g, outerR, cardScale, cardOffY);

        const bool isGlassTheme = isGlass || (m_settings.theme == DialogTheme::Bright);
        const bool isLightGlass = (m_settings.theme == DialogTheme::WindowsGlassLight);
        Gdiplus::Color wellBg = isLightGlass
            ? Gdiplus::Color(152, 255, 255, 255)
            : (light ? Gdiplus::Color(22, 22, 26, 30)
                     : (m_settings.theme == DialogTheme::Legacy ? Gdiplus::Color(255, 48, 50, 56) : Gdiplus::Color(42, 12, 16, 22)));
        Gdiplus::Color wellBd = isLightGlass
            ? Gdiplus::Color(72, 15, 23, 42)
            : (light ? Gdiplus::Color(36, 22, 26, 30) : Gdiplus::Color(52, 255, 255, 255));
        Gdiplus::Color subCardBg = isLightGlass
            ? Gdiplus::Color(172, 255, 255, 255)
            : (light ? Gdiplus::Color(220, 226, 231, 238)
                     : (m_settings.theme == DialogTheme::Legacy ? Gdiplus::Color(255, 53, 55, 60) : Gdiplus::Color(42, 255, 255, 255)));
        Gdiplus::Color btnBg = isLightGlass
            ? Gdiplus::Color(168, 255, 255, 255)
            : (light ? Gdiplus::Color(196, 255, 255, 255)
                     : (m_settings.theme == DialogTheme::Legacy ? Gdiplus::Color(255, 34, 38, 48) : Gdiplus::Color(44, 255, 255, 255)));
        Gdiplus::Color btnHover = isLightGlass
            ? Gdiplus::Color(226, 255, 255, 255)
            : (light ? Gdiplus::Color(246, 255, 255, 255)
                     : (m_settings.theme == DialogTheme::Legacy ? Gdiplus::Color(255, 66, 70, 82) : Gdiplus::Color(76, 255, 255, 255)));

        auto drawPillBox = [&](const Gdiplus::RectF& r, const Gdiplus::Color& bg, float rad = 9.0f, float borderMul = 1.0f, bool glassDepth = true) {
            Gdiplus::GraphicsPath gp;
            AddRoundRectPath(gp, r.X, r.Y, r.Width, r.Height, rad * m_scale);
            Gdiplus::SolidBrush sb(bg);
            g.FillPath(&sb, &gp);
            if (isGlassTheme && glassDepth) {
                auto stP = g.Save();
                g.SetClip(&gp);
                Gdiplus::LinearGradientBrush pSheen(
                    Gdiplus::PointF(r.X, r.Y),
                    Gdiplus::PointF(r.X, r.Y + r.Height * 0.54f),
                    Gdiplus::Color(static_cast<BYTE>((light ? 64.0f : 26.0f) * borderMul), 255, 255, 255),
                    Gdiplus::Color(0, 255, 255, 255));
                pSheen.SetWrapMode(Gdiplus::WrapModeTileFlipXY);
                g.FillRectangle(&pSheen, Gdiplus::RectF(r.X, r.Y, r.Width, r.Height * 0.54f));
                g.Restore(stP);
            }
            if (isGlassTheme && !light) {
                Gdiplus::LinearGradientBrush bGrad(
                    Gdiplus::PointF(r.X, r.Y),
                    Gdiplus::PointF(r.GetRight(), r.GetBottom()),
                    Gdiplus::Color(static_cast<BYTE>(88.0f * borderMul), 255, 255, 255),
                    Gdiplus::Color(static_cast<BYTE>(48.0f * borderMul), 255, 255, 255));
                Gdiplus::Color bCols[3] = {
                    Gdiplus::Color(static_cast<BYTE>(92.0f * borderMul), 255, 255, 255),
                    Gdiplus::Color(static_cast<BYTE>(28.0f * borderMul), 255, 255, 255),
                    Gdiplus::Color(static_cast<BYTE>(56.0f * borderMul), 255, 255, 255)
                };
                float bPos[3] = {0.0f, 0.5f, 1.0f};
                bGrad.SetInterpolationColors(bCols, bPos, 3);
                Gdiplus::Pen bd(&bGrad, 1.0f);
                g.DrawPath(&bd, &gp);
            } else {
                Gdiplus::Pen bd(Gdiplus::Color(static_cast<BYTE>(ClampF(static_cast<float>(wellBd.GetA()) * borderMul, 0.0f, 255.0f)),
                                               wellBd.GetR(), wellBd.GetG(), wellBd.GetB()), 1.0f);
                g.DrawPath(&bd, &gp);
            }
        };

        auto drawArrow = [&](float cx, float cy, float halfW, float headSpan, Gdiplus::Color col) {
            Gdiplus::Pen aPen(col, 1.55f * m_scale);
            aPen.SetStartCap(Gdiplus::LineCapRound);
            aPen.SetEndCap(Gdiplus::LineCapRound);
            aPen.SetLineJoin(Gdiplus::LineJoinRound);
            g.DrawLine(&aPen, cx - halfW, cy, cx + halfW, cy);
            Gdiplus::PointF pts[3] = {
                Gdiplus::PointF(cx + halfW - headSpan, cy - headSpan * 0.85f),
                Gdiplus::PointF(cx + halfW, cy),
                Gdiplus::PointF(cx + halfW - headSpan, cy + headSpan * 0.85f)
            };
            g.DrawLines(&aPen, pts, 3);
        };

        const float confEase = EaseOutCubic(m_conflictAnim);
        auto drawConflictDrawerGdi = [&](bool showTopDivider, float topClipY) {
            if (confEase <= 0.02f || m_conflictBoxRect.Height <= 1.0f) return;
            auto stConf = g.Save();
            Gdiplus::RectF drawerClip(m_coreRect.X, topClipY - 1.0f, m_coreRect.Width,
                                      (max)(2.0f, m_coreRect.GetBottom() - topClipY + 1.0f));
            g.SetClip(drawerClip);

            if (showTopDivider) {
                Gdiplus::Color divBase = light ? Gdiplus::Color(24, 22, 26, 30) : Gdiplus::Color(28, 255, 255, 255);
                Gdiplus::Pen divPenC(Gdiplus::Color(static_cast<BYTE>(static_cast<float>(divBase.GetA()) * confEase),
                                                    divBase.GetR(), divBase.GetG(), divBase.GetB()), 1.0f);
                g.DrawLine(&divPenC, m_coreRect.X + 20.0f * m_scale, topClipY,
                           m_coreRect.GetRight() - 20.0f * m_scale, topClipY);
            }

            Gdiplus::Color wellFade(static_cast<BYTE>(static_cast<float>(wellBg.GetA()) * confEase),
                                    wellBg.GetR(), wellBg.GetG(), wellBg.GetB());
            drawPillBox(m_conflictBoxRect, wellFade, 14.0f, confEase, false);

            Gdiplus::GraphicsPath wPath;
            AddRoundRectPath(wPath, m_conflictBoxRect.X, m_conflictBoxRect.Y,
                             m_conflictBoxRect.Width, m_conflictBoxRect.Height, 14.0f * m_scale);
            Gdiplus::Pen warnRim(Gdiplus::Color(static_cast<BYTE>(84.0f * confEase), 245, 158, 11), 1.0f);
            g.DrawPath(&warnRim, &wPath);

            float dotR = 7.5f * m_scale;
            Gdiplus::SolidBrush dotBr(Gdiplus::Color(static_cast<BYTE>(235.0f * confEase), 245, 158, 11));
            g.FillEllipse(&dotBr, m_conflictBoxRect.X + 12.0f * m_scale, m_conflictBoxRect.Y + 13.5f * m_scale, dotR, dotR);

            Gdiplus::Color priBase = (m_hoverZone == HitZone::ConflictPrimaryBtn || m_hoverZone == HitZone::ConflictRetryBtn)
                ? (m_settings.theme == DialogTheme::Legacy ? Gdiplus::Color(255, 76, 144, 250) : (light ? Gdiplus::Color(255, 42, 50, 60) : Gdiplus::Color(255, 255, 255, 255)))
                : (m_settings.theme == DialogTheme::Legacy ? Gdiplus::Color(255, 59, 130, 246) : (light ? Gdiplus::Color(255, 28, 34, 40) : Gdiplus::Color(242, 255, 255, 255)));
            Gdiplus::Color priFade(static_cast<BYTE>(static_cast<float>(priBase.GetA()) * confEase),
                                   priBase.GetR(), priBase.GetG(), priBase.GetB());
            drawPillBox(m_confBtn1Rect, priFade, 10.0f, confEase, false);

            Gdiplus::Color secBase = (m_hoverZone == HitZone::ConflictSkipBtn) ? btnHover : btnBg;
            Gdiplus::Color secFade(static_cast<BYTE>(static_cast<float>(secBase.GetA()) * confEase),
                                   secBase.GetR(), secBase.GetG(), secBase.GetB());
            drawPillBox(m_confBtn2Rect, secFade, 10.0f, confEase);

            if (m_confBtn3Rect.Width > 1.0f) {
                Gdiplus::Color decBase = (m_hoverZone == HitZone::ConflictDecideBtn) ? btnHover : subCardBg;
                Gdiplus::Color decFade(static_cast<BYTE>(static_cast<float>(decBase.GetA()) * confEase),
                                       decBase.GetR(), decBase.GetG(), decBase.GetB());
                drawPillBox(m_confBtn3Rect, decFade, 10.0f, confEase, false);
            }
            g.Restore(stConf);
        };

        auto drawCheckGlyph = [&](const Gdiplus::RectF& box, bool checked, bool hovered) {
            float sz = 16.0f * m_scale;
            Gdiplus::RectF cb(box.X + 8.0f * m_scale, box.Y + (box.Height - sz) * 0.5f, sz, sz);
            Gdiplus::GraphicsPath cp;
            AddRoundRectPath(cp, cb.X, cb.Y, cb.Width, cb.Height, 4.5f * m_scale);
            Gdiplus::Color fill = checked
                ? Gdiplus::Color(255, 59, 130, 246)
                : (hovered ? btnHover : wellBg);
            Gdiplus::SolidBrush sb(fill);
            g.FillPath(&sb, &cp);
            Gdiplus::Pen bp(checked ? Gdiplus::Color(255, 96, 165, 250) : wellBd, 1.0f);
            g.DrawPath(&bp, &cp);
            if (checked) {
                Gdiplus::Pen chk(Gdiplus::Color(255, 255, 255, 255), 1.85f * m_scale);
                chk.SetStartCap(Gdiplus::LineCapRound);
                chk.SetEndCap(Gdiplus::LineCapRound);
                chk.SetLineJoin(Gdiplus::LineJoinRound);
                Gdiplus::PointF pts[3] = {
                    Gdiplus::PointF(cb.X + sz * 0.24f, cb.Y + sz * 0.52f),
                    Gdiplus::PointF(cb.X + sz * 0.44f, cb.Y + sz * 0.72f),
                    Gdiplus::PointF(cb.X + sz * 0.78f, cb.Y + sz * 0.30f),
                };
                g.DrawLines(&chk, pts, 3);
            }
        };

        if (modalMode) {
            bool hGS = (m_hoverZone == HitZone::ModalGlobalSrc);
            bool hGD = (m_hoverZone == HitZone::ModalGlobalDst);
            drawPillBox(m_modalGlobalSrcRect, hGS ? btnHover : subCardBg, 10.0f, 1.0f, true);
            drawPillBox(m_modalGlobalDstRect, hGD ? btnHover : subCardBg, 10.0f, 1.0f, true);
            drawCheckGlyph(m_modalGlobalSrcRect, m_telem.modal.globalSrcChecked, hGS);
            drawCheckGlyph(m_modalGlobalDstRect, m_telem.modal.globalDstChecked, hGD);

            for (size_t ri = 0; ri < m_modalRows.size(); ++ri) {
                const ModalRowLayout& mr = m_modalRows[ri];
                if (mr.rowIndex < 0 || mr.rowIndex >= static_cast<int>(m_telem.modal.rows.size())) continue;
                const ConflictFileRow& fr = m_telem.modal.rows[static_cast<size_t>(mr.rowIndex)];
                drawPillBox(mr.rowRect, subCardBg, 12.0f, 1.0f, false);

                bool hRS = (m_hoverRowIdx == mr.rowIndex && m_hoverZone == HitZone::ModalRowSrc);
                bool hRD = (m_hoverRowIdx == mr.rowIndex && m_hoverZone == HitZone::ModalRowDst);
                drawPillBox(mr.srcCheckRect, hRS ? btnHover : wellBg, 7.0f, 0.7f, false);
                drawPillBox(mr.dstCheckRect, hRD ? btnHover : wellBg, 7.0f, 0.7f, false);
                drawCheckGlyph(mr.srcCheckRect, fr.srcChecked, hRS);
                drawCheckGlyph(mr.dstCheckRect, fr.dstChecked, hRD);
            }

            if (m_modalSkipSameRect.Height > 1.0f) {
                bool hSk = (m_hoverZone == HitZone::ModalSkipSame);
                drawPillBox(m_modalSkipSameRect, hSk ? btnHover : wellBg, 8.0f, 0.8f, false);
                drawCheckGlyph(m_modalSkipSameRect, m_telem.modal.skipSameChecked, hSk);
            }

            bool enCont = m_telem.modal.continueEnabled;
            bool hCont = enCont && (m_hoverZone == HitZone::ModalContinue);
            Gdiplus::Color contFill = enCont
                ? (hCont ? (m_settings.theme == DialogTheme::Legacy ? Gdiplus::Color(255, 76, 144, 250)
                                                                   : (light ? Gdiplus::Color(255, 42, 50, 60) : Gdiplus::Color(255, 255, 255, 255)))
                         : (m_settings.theme == DialogTheme::Legacy ? Gdiplus::Color(255, 59, 130, 246)
                                                                   : (light ? Gdiplus::Color(255, 28, 34, 40) : Gdiplus::Color(242, 255, 255, 255))))
                : Gdiplus::Color(static_cast<BYTE>(btnBg.GetA() * 0.45f), btnBg.GetR(), btnBg.GetG(), btnBg.GetB());
            drawPillBox(m_modalContinueRect, contFill, 10.0f, enCont ? 1.0f : 0.45f, false);
            drawPillBox(m_modalCancelRect, m_hoverZone == HitZone::ModalCancel ? btnHover : btnBg, 10.0f);
        } else if (queueMode) {
            if (m_processComplete && m_minimizeRect.Width > 1.0f) {
                Gdiplus::Color cBg = (m_hoverZone == HitZone::MinimizeBtn) ? Gdiplus::Color(225, 220, 56, 56) : btnBg;
                Gdiplus::SolidBrush cBr(cBg);
                g.FillEllipse(&cBr, m_minimizeRect);
                Gdiplus::Pen cPen(light && m_hoverZone != HitZone::MinimizeBtn ? Gdiplus::Color(220, 22, 26, 30) : Gdiplus::Color(245, 255, 255, 255), 1.65f * m_scale);
                cPen.SetStartCap(Gdiplus::LineCapRound);
                cPen.SetEndCap(Gdiplus::LineCapRound);
                float xc = m_minimizeRect.X + m_minimizeRect.Width * 0.5f;
                float yc = m_minimizeRect.Y + m_minimizeRect.Height * 0.5f;
                float d = 4.0f * m_scale;
                g.DrawLine(&cPen, xc - d, yc - d, xc + d, yc + d);
                g.DrawLine(&cPen, xc + d, yc - d, xc - d, yc + d);
            }

            for (size_t ri = 0; ri < m_queueRows.size(); ++ri) {
                const QueueRowLayout& rl = m_queueRows[ri];
                if (rl.jobIndex >= m_telem.jobs.size()) continue;
                const JobTelemetry& job = m_telem.jobs[rl.jobIndex];
                float vProg = m_jobVisualProg.count(job.jobId) ? m_jobVisualProg[job.jobId] : job.progress;

                drawPillBox(rl.rowRect, subCardBg, 12.0f, 1.0f, false);
                if (rl.hasInlineConflict) {
                    bool isSel = (job.jobId == m_selectedConflictJobId);
                    Gdiplus::GraphicsPath rp;
                    AddRoundRectPath(rp, rl.rowRect.X, rl.rowRect.Y, rl.rowRect.Width, rl.rowRect.Height, 12.0f * m_scale);
                    Gdiplus::Pen rowConfPen(Gdiplus::Color(isSel ? 195 : 105, 245, 158, 11), isSel ? 1.45f : 1.0f);
                    g.DrawPath(&rowConfPen, &rp);
                }

                Gdiplus::Color rowIconBoxCol = light ? Gdiplus::Color(168, 255, 255, 255)
                                                     : (m_settings.theme == DialogTheme::Legacy ? Gdiplus::Color(255, 68, 70, 76) : Gdiplus::Color(42, 255, 255, 255));
                drawPillBox(rl.iconRect, rowIconBoxCol, 9.0f, 0.8f, false);

                // Vector rounded document with 3 text lines matching Multiple File - 2.png.
                Gdiplus::Pen qDocPen(light ? Gdiplus::Color(235, 18, 21, 24) : Gdiplus::Color(245, 255, 255, 255), 1.55f * m_scale);
                qDocPen.SetStartCap(Gdiplus::LineCapRound);
                qDocPen.SetEndCap(Gdiplus::LineCapRound);
                qDocPen.SetLineJoin(Gdiplus::LineJoinRound);
                float dl = rl.iconRect.X + 10.5f * m_scale;
                float dt2 = rl.iconRect.Y + 8.5f * m_scale;
                float dw = 17.0f * m_scale;
                float dh = 21.0f * m_scale;
                Gdiplus::GraphicsPath dPath;
                AddRoundRectPath(dPath, dl, dt2, dw, dh, 3.0f * m_scale);
                g.DrawPath(&qDocPen, &dPath);
                g.DrawLine(&qDocPen, dl + 4.0f * m_scale, dt2 + 6.0f * m_scale, dl + 13.0f * m_scale, dt2 + 6.0f * m_scale);
                g.DrawLine(&qDocPen, dl + 4.0f * m_scale, dt2 + 10.5f * m_scale, dl + 13.0f * m_scale, dt2 + 10.5f * m_scale);
                g.DrawLine(&qDocPen, dl + 4.0f * m_scale, dt2 + 15.0f * m_scale, dl + 9.5f * m_scale, dt2 + 15.0f * m_scale);

                float srcFit = (min)(MeasureD2DTextWidth(job.srcFolder, m_fmtQueueRoute) + 2.0f * m_scale,
                                     (rl.routeRight - rl.routeLeft) * 0.42f);
                drawArrow(rl.routeLeft + srcFit + 9.0f * m_scale, rl.routeY + 8.0f * m_scale,
                          4.2f * m_scale, 3.0f * m_scale,
                          light ? Gdiplus::Color(210, 18, 21, 24) : Gdiplus::Color(225, 245, 247, 250));

                bool rowPaused = job.isPaused || job.isInterrupted || m_canceling;
                RenderBarInRect(g, rl.barRect, vProg, rowPaused, job.isCalculating, true, nullptr);

                // Vertical divider before Pause & Cancel square buttons.
                Gdiplus::Pen rowDiv(light ? Gdiplus::Color(40, 18, 21, 24) : Gdiplus::Color(36, 255, 255, 255), 1.0f);
                g.DrawLine(&rowDiv, rl.dividerX, rl.rowRect.Y + 14.0f * m_scale, rl.dividerX, rl.rowRect.Y + 48.0f * m_scale);

                bool hovP = (m_hoverRowIdx == static_cast<int>(ri) && m_hoverZone == HitZone::QueueRowPause);
                bool hovC = (m_hoverRowIdx == static_cast<int>(ri) && m_hoverZone == HitZone::QueueRowCancel);
                Gdiplus::Color qBtnBase = light ? Gdiplus::Color(150, 255, 255, 255)
                                                : (m_settings.theme == DialogTheme::Legacy ? Gdiplus::Color(255, 76, 78, 84) : Gdiplus::Color(48, 255, 255, 255));
                Gdiplus::Color qBtnHovP = light ? Gdiplus::Color(225, 255, 255, 255) : Gdiplus::Color(96, 255, 255, 255);
                Gdiplus::Color qBtnHovC = Gdiplus::Color(86, 239, 68, 68);
                drawPillBox(rl.pauseBtnRect, hovP ? qBtnHovP : qBtnBase, 6.0f, 0.7f, false);
                drawPillBox(rl.cancelBtnRect, hovC ? qBtnHovC : qBtnBase, 6.0f, 0.7f, false);

                Gdiplus::Color icoFg = light ? Gdiplus::Color(235, 18, 21, 24) : Gdiplus::Color(245, 255, 255, 255);
                Gdiplus::SolidBrush pBr(icoFg);
                if (job.isPaused) {
                    float px = rl.pauseBtnRect.X + rl.pauseBtnRect.Width * 0.36f;
                    float py = rl.pauseBtnRect.Y + rl.pauseBtnRect.Height * 0.28f;
                    float ps = rl.pauseBtnRect.Height * 0.44f;
                    Gdiplus::PointF tri[3] = {{px, py}, {px + ps * 0.86f, py + ps * 0.5f}, {px, py + ps}};
                    g.FillPolygon(&pBr, tri, 3);
                } else {
                    float bw = 2.6f * m_scale;
                    float bh = 10.0f * m_scale;
                    float bx = rl.pauseBtnRect.X + (rl.pauseBtnRect.Width - bw * 2.0f - 2.8f * m_scale) * 0.5f;
                    float by = rl.pauseBtnRect.Y + (rl.pauseBtnRect.Height - bh) * 0.5f;
                    g.FillRectangle(&pBr, bx, by, bw, bh);
                    g.FillRectangle(&pBr, bx + bw + 2.8f * m_scale, by, bw, bh);
                }

                Gdiplus::Pen cxPen(hovC ? Gdiplus::Color(255, 254, 202, 202) : icoFg, 1.55f * m_scale);
                cxPen.SetStartCap(Gdiplus::LineCapRound);
                cxPen.SetEndCap(Gdiplus::LineCapRound);
                float cxc = rl.cancelBtnRect.X + rl.cancelBtnRect.Width * 0.5f;
                float cyc = rl.cancelBtnRect.Y + rl.cancelBtnRect.Height * 0.5f;
                float xd = 3.8f * m_scale;
                g.DrawLine(&cxPen, cxc - xd, cyc - xd, cxc + xd, cyc + xd);
                g.DrawLine(&cxPen, cxc + xd, cyc - xd, cxc - xd, cyc + xd);
            }

            drawConflictDrawerGdi(true, m_queueConflictHairlineY);
        } else {
            // Single-job header icon tile & controls
            Gdiplus::RectF icTile(m_headerDragRect.X, m_headerDragRect.Y + 2.0f * m_scale, 38.0f * m_scale, 38.0f * m_scale);
            Gdiplus::GraphicsPath icP;
            AddRoundRectPath(icP, icTile.X, icTile.Y, icTile.Width, icTile.Height, 12.0f * m_scale);
            Gdiplus::SolidBrush icBr(subCardBg);
            g.FillPath(&icBr, &icP);
            Gdiplus::Pen icPen(wellBd, 1.0f);
            g.DrawPath(&icPen, &icP);

            Gdiplus::Pen glyphPen(light ? Gdiplus::Color(255, 22, 26, 30) : Gdiplus::Color(255, 255, 255, 255), 1.65f * m_scale);
            glyphPen.SetStartCap(Gdiplus::LineCapRound);
            glyphPen.SetEndCap(Gdiplus::LineCapRound);
            glyphPen.SetLineJoin(Gdiplus::LineJoinRound);
            float icS = 20.0f * m_scale / 24.0f;
            float icOx = icTile.X + (icTile.Width - 20.0f * m_scale) * 0.5f;
            float icOy = icTile.Y + (icTile.Height - 20.0f * m_scale) * 0.5f;
            auto ix = [&](float vx) { return icOx + vx * icS; };
            auto iy = [&](float vy) { return icOy + vy * icS; };
            Gdiplus::PointF docPts[6] = {
                Gdiplus::PointF(ix(14.0f), iy(2.0f)), Gdiplus::PointF(ix(5.5f), iy(2.0f)),
                Gdiplus::PointF(ix(5.5f), iy(21.5f)), Gdiplus::PointF(ix(18.5f), iy(21.5f)),
                Gdiplus::PointF(ix(18.5f), iy(7.0f)), Gdiplus::PointF(ix(14.0f), iy(2.0f))
            };
            g.DrawPolygon(&glyphPen, docPts, 6);
            Gdiplus::PointF foldPts[3] = {
                Gdiplus::PointF(ix(14.0f), iy(2.0f)), Gdiplus::PointF(ix(14.0f), iy(7.0f)), Gdiplus::PointF(ix(18.5f), iy(7.0f))
            };
            g.DrawLines(&glyphPen, foldPts, 3);
            g.DrawLine(&glyphPen, ix(9.0f), iy(15.0f), ix(15.0f), iy(15.0f));
            Gdiplus::PointF dArrPts[3] = {
                Gdiplus::PointF(ix(12.2f), iy(12.2f)), Gdiplus::PointF(ix(15.0f), iy(15.0f)), Gdiplus::PointF(ix(12.2f), iy(17.8f))
            };
            g.DrawLines(&glyphPen, dArrPts, 3);

            auto drawCircleBtn = [&](const Gdiplus::RectF& r, bool isMinBtn, bool hovered) {
                Gdiplus::Color bg = hovered ? btnHover : btnBg;
                Gdiplus::Color rimCol = wellBd;
                if (isMinBtn) {
                    if (m_processComplete && hovered) {
                        bg = Gdiplus::Color(232, 220, 56, 56);
                        rimCol = Gdiplus::Color(180, 255, 190, 190);
                    } else if (m_settings.theme == DialogTheme::WindowsGlassDark) {
                        bg = hovered ? Gdiplus::Color(220, 48, 52, 62) : Gdiplus::Color(204, 34, 37, 44);
                        rimCol = Gdiplus::Color(72, 255, 255, 255);
                    } else if (light) {
                        bg = hovered ? Gdiplus::Color(255, 42, 50, 58) : Gdiplus::Color(255, 28, 34, 40);
                    } else {
                        bg = hovered ? Gdiplus::Color(255, 52, 58, 72) : Gdiplus::Color(255, 38, 42, 52);
                    }
                } else if (m_processComplete) {
                    bg = Gdiplus::Color(static_cast<BYTE>(bg.GetA() * 0.45f), bg.GetR(), bg.GetG(), bg.GetB());
                    rimCol = Gdiplus::Color(static_cast<BYTE>(rimCol.GetA() * 0.45f), rimCol.GetR(), rimCol.GetG(), rimCol.GetB());
                }
                Gdiplus::SolidBrush br(bg);
                g.FillEllipse(&br, r);
                if (isGlassTheme) {
                    auto stC = g.Save();
                    Gdiplus::GraphicsPath cp;
                    cp.AddEllipse(r);
                    g.SetClip(&cp);
                    Gdiplus::LinearGradientBrush topGl(
                        Gdiplus::PointF(r.X, r.Y),
                        Gdiplus::PointF(r.X, r.Y + r.Height * 0.55f),
                        Gdiplus::Color(light && !isMinBtn ? 72 : 30, 255, 255, 255),
                        Gdiplus::Color(0, 255, 255, 255));
                    topGl.SetWrapMode(Gdiplus::WrapModeTileFlipXY);
                    g.FillRectangle(&topGl, Gdiplus::RectF(r.X, r.Y, r.Width, r.Height * 0.55f));
                    g.Restore(stC);
                }
                Gdiplus::Pen rim(rimCol, 1.0f);
                g.DrawEllipse(&rim, r);
            };

            drawCircleBtn(m_pauseRect, false, !m_processComplete && m_hoverZone == HitZone::PauseBtn);
            drawCircleBtn(m_minimizeRect, true, m_hoverZone == HitZone::MinimizeBtn);

            BYTE pauseA = m_processComplete ? 110 : 255;
            Gdiplus::Color pauseFg = light ? Gdiplus::Color(pauseA, 22, 26, 30) : Gdiplus::Color(pauseA, 255, 255, 255);
            Gdiplus::SolidBrush pGlyph(pauseFg);
            if (m_telem.isPaused) {
                float px = m_pauseRect.X + m_pauseRect.Width * 0.38f;
                float py = m_pauseRect.Y + m_pauseRect.Height * 0.28f;
                float ps = m_pauseRect.Height * 0.44f;
                Gdiplus::PointF tri[3] = {{px, py}, {px + ps * 0.88f, py + ps * 0.5f}, {px, py + ps}};
                g.FillPolygon(&pGlyph, tri, 3);
            } else {
                float pw = 3.2f * m_scale;
                float ph = 12.0f * m_scale;
                float px = m_pauseRect.X + (m_pauseRect.Width - pw * 2.0f - 3.5f * m_scale) * 0.5f;
                float py = m_pauseRect.Y + (m_pauseRect.Height - ph) * 0.5f;
                Gdiplus::GraphicsPath p1, p2;
                AddRoundRectPath(p1, px, py, pw, ph, 1.2f * m_scale);
                AddRoundRectPath(p2, px + pw + 3.5f * m_scale, py, pw, ph, 1.2f * m_scale);
                g.FillPath(&pGlyph, &p1);
                g.FillPath(&pGlyph, &p2);
            }

            Gdiplus::Pen minPen(Gdiplus::Color(255, 245, 247, 250), 2.0f * m_scale);
            minPen.SetStartCap(Gdiplus::LineCapRound);
            minPen.SetEndCap(Gdiplus::LineCapRound);
            float minCx = m_minimizeRect.X + m_minimizeRect.Width * 0.5f;
            float minCy = m_minimizeRect.Y + m_minimizeRect.Height * 0.5f;
            float halfBar = (6.5f - 1.9f * m_completeAnim) * m_scale;
            float ang1 = (kPi * 0.25f) * m_completeAnim;
            float dx1 = halfBar * std::cos(ang1);
            float dy1 = halfBar * std::sin(ang1);
            g.DrawLine(&minPen, minCx - dx1, minCy - dy1, minCx + dx1, minCy + dy1);
            if (m_completeAnim > 0.02f) {
                BYTE x2A = static_cast<BYTE>(ClampF(m_completeAnim * 1.4f, 0.0f, 1.0f) * 255.0f);
                Gdiplus::Pen minPen2(Gdiplus::Color(x2A, 245, 247, 250), 2.0f * m_scale);
                minPen2.SetStartCap(Gdiplus::LineCapRound);
                minPen2.SetEndCap(Gdiplus::LineCapRound);
                g.DrawLine(&minPen2, minCx - dx1, minCy + dy1, minCx + dx1, minCy - dy1);
            }

            Gdiplus::Pen divPen(light ? Gdiplus::Color(24, 22, 26, 30) : Gdiplus::Color(28, 255, 255, 255), 1.0f);
            g.DrawLine(&divPen, m_headerDragRect.X, m_hairlineY1, m_minimizeRect.GetRight(), m_hairlineY1);

            float txtX = m_headerDragRect.X + 50.0f * m_scale;
            float txtW = m_headerDragRect.Width - 50.0f * m_scale;
            std::wstring srcDrv = !m_telem.srcDrive.empty() ? m_telem.srcDrive : m_telem.srcFolder;
            std::wstring subPrefix = L"Drive: " + srcDrv;
            float subArrGap = 18.0f * m_scale;
            float maxPreW = (max)(40.0f * m_scale, txtW * 0.54f);
            float preW = (min)(maxPreW, MeasureD2DTextWidth(subPrefix, m_fmtSub));
            if (!m_processComplete) {
                drawArrow(txtX + preW + subArrGap * 0.5f, m_headerDragRect.Y + 31.0f * m_scale,
                          4.2f * m_scale, 3.2f * m_scale,
                          light ? Gdiplus::Color(200, 45, 53, 60) : Gdiplus::Color(220, 238, 242, 246));
            }

            drawPillBox(m_routeSrcRect, wellBg);
            drawPillBox(m_routeDstRect, wellBg);
            drawPillBox(m_speedChipRect, subCardBg);
            drawArrow(m_routeArrowX, m_routeSrcRect.Y + m_routeSrcRect.Height * 0.5f,
                      5.2f * m_scale, 4.2f * m_scale,
                      light ? Gdiplus::Color(210, 45, 53, 60) : Gdiplus::Color(225, 238, 242, 246));

            RenderBarInRect(g, m_barRect, m_visualProgress,
                            m_telem.isPaused || m_telem.isInterrupted || m_canceling,
                            m_telem.isCalculating, false, &m_greenPillRect);

            std::wstring detLabel = m_detailsOpen ? L"Fewer details" : L"More details";
            float detTextW = MeasureD2DTextWidth(detLabel, m_fmtBtn);
            float detIconW = 10.0f * m_scale;
            float btnGap = 7.0f * m_scale;
            float detGroupW = detIconW + btnGap + detTextW;
            float detGroupX = m_moreDetailsRect.X + (max)(8.0f * m_scale, (m_moreDetailsRect.Width - detGroupW) * 0.5f);

            float canTextW = MeasureD2DTextWidth(L"Cancel", m_fmtBtn);
            float canIconW = 9.0f * m_scale;
            float canGroupW = canIconW + btnGap + canTextW;
            float canGroupX = m_cancelRect.X + (max)(8.0f * m_scale, (m_cancelRect.Width - canGroupW) * 0.5f);

            float detEase = EaseOutCubic(m_detailsAnim);
            drawPillBox(m_moreDetailsRect, m_hoverZone == HitZone::MoreDetailsBtn ? btnHover : btnBg, 12.0f);
            {
                Gdiplus::Pen chevPen(light ? Gdiplus::Color(220, 22, 26, 30) : Gdiplus::Color(235, 240, 244, 248), 1.65f * m_scale);
                chevPen.SetStartCap(Gdiplus::LineCapRound);
                chevPen.SetEndCap(Gdiplus::LineCapRound);
                chevPen.SetLineJoin(Gdiplus::LineJoinRound);
                float cx = detGroupX + detIconW * 0.5f;
                float cy = m_moreDetailsRect.Y + m_moreDetailsRect.Height * 0.5f;
                float detRot = detEase * kPi;
                float cR = std::cos(detRot);
                float sR = std::sin(detRot);
                auto rotPt = [&](float lx, float ly) {
                    return Gdiplus::PointF(cx + (lx * cR - ly * sR) * m_scale,
                                           cy + (lx * sR + ly * cR) * m_scale);
                };
                Gdiplus::PointF cPts[3] = {rotPt(-4.0f, -2.0f), rotPt(0.0f, 2.0f), rotPt(4.0f, -2.0f)};
                g.DrawLines(&chevPen, cPts, 3);
            }

            Gdiplus::Color cancelBg = (!m_processComplete && m_hoverZone == HitZone::CancelBtn)
                ? Gdiplus::Color(46, 239, 68, 68)
                : (m_processComplete
                       ? Gdiplus::Color(static_cast<BYTE>(btnBg.GetA() * 0.45f), btnBg.GetR(), btnBg.GetG(), btnBg.GetB())
                       : btnBg);
            drawPillBox(m_cancelRect, cancelBg, 12.0f, m_processComplete ? 0.45f : 1.0f);
            if (!m_processComplete && m_hoverZone == HitZone::CancelBtn) {
                Gdiplus::GraphicsPath cp;
                AddRoundRectPath(cp, m_cancelRect.X, m_cancelRect.Y, m_cancelRect.Width, m_cancelRect.Height, 12.0f * m_scale);
                Gdiplus::Pen redRim(Gdiplus::Color(150, 239, 68, 68), 1.0f);
                g.DrawPath(&redRim, &cp);
            }
            {
                Gdiplus::Color xCol = (!m_processComplete && m_hoverZone == HitZone::CancelBtn)
                    ? Gdiplus::Color(255, 252, 165, 165)
                    : (light ? Gdiplus::Color(m_processComplete ? 95 : 215, 22, 26, 30)
                             : Gdiplus::Color(m_processComplete ? 100 : 230, 240, 244, 248));
                Gdiplus::Pen xPen(xCol, 1.65f * m_scale);
                xPen.SetStartCap(Gdiplus::LineCapRound);
                xPen.SetEndCap(Gdiplus::LineCapRound);
                float cx = canGroupX + canIconW * 0.5f;
                float cy = m_cancelRect.Y + m_cancelRect.Height * 0.5f;
                float d = 3.5f * m_scale;
                g.DrawLine(&xPen, cx - d, cy - d, cx + d, cy + d);
                g.DrawLine(&xPen, cx + d, cy - d, cx - d, cy + d);
            }

            if (detEase > 0.02f) {
                auto stDet = g.Save();
                Gdiplus::RectF drawerClip(m_coreRect.X, m_hairlineY2 - 1.0f, m_coreRect.Width,
                                          (max)(2.0f, m_coreRect.GetBottom() - m_hairlineY2 + 1.0f));
                g.SetClip(drawerClip);
                Gdiplus::Color divBase = light ? Gdiplus::Color(24, 22, 26, 30) : Gdiplus::Color(28, 255, 255, 255);
                Gdiplus::Pen div2Pen(Gdiplus::Color(static_cast<BYTE>(static_cast<float>(divBase.GetA()) * detEase),
                                                    divBase.GetR(), divBase.GetG(), divBase.GetB()), 1.0f);
                g.DrawLine(&div2Pen, m_headerDragRect.X, m_hairlineY2, m_minimizeRect.GetRight(), m_hairlineY2);
                Gdiplus::Color subFade(static_cast<BYTE>(static_cast<float>(subCardBg.GetA()) * detEase),
                                       subCardBg.GetR(), subCardBg.GetG(), subCardBg.GetB());
                drawPillBox(m_graphBoxRect, subFade, 16.0f, detEase);
                RenderThroughputGraph(g, light, detEase);
                drawPillBox(m_statLeftRect, subFade, 16.0f, detEase);
                drawPillBox(m_statRightRect, subFade, 16.0f, detEase);
                g.Restore(stDet);
            }

            float singleConfTop = m_hairlineY2 + detEase * (204.0f * m_scale);
            drawConflictDrawerGdi(false, singleConfTop);
        }

        g.Flush(Gdiplus::FlushIntentionSync);

        // DirectWrite Text Pass
        if (m_d2dTarget) {
            RECT brc = {0, 0, m_canvasW, m_canvasH};
            if (SUCCEEDED(m_d2dTarget->BindDC(m_memDC, &brc))) {
                m_d2dTarget->BeginDraw();
                m_d2dTarget->SetTextAntialiasMode(D2D1_TEXT_ANTIALIAS_MODE_GRAYSCALE);
                if (cardScale < 0.9999f || std::fabs(cardOffY) > 0.01f) {
                    D2D1::Matrix3x2F d2dMat =
                        D2D1::Matrix3x2F::Scale(cardScale, cardScale, D2D1::Point2F(cxMid, cyMid)) *
                        D2D1::Matrix3x2F::Translation(0.0f, cardOffY);
                    m_d2dTarget->SetTransform(d2dMat);
                } else {
                    m_d2dTarget->SetTransform(D2D1::Matrix3x2F::Identity());
                }

                D2D1_COLOR_F fg = light ? D2D1::ColorF(0.07f, 0.082f, 0.095f, 1.0f) : D2D1::ColorF(1.0f, 1.0f, 1.0f, 1.0f);
                D2D1_COLOR_F fgMuted = light ? D2D1::ColorF(0.18f, 0.21f, 0.24f, 0.96f) : D2D1::ColorF(0.92f, 0.94f, 0.97f, 0.94f);
                D2D1_COLOR_F fgDim = light ? D2D1::ColorF(0.24f, 0.27f, 0.30f, 0.94f) : D2D1::ColorF(0.84f, 0.86f, 0.90f, 0.90f);

                auto drawConflictDrawerD2D = [&](bool showRouteTag, float topClipY) {
                    if (confEase <= 0.02f || m_conflictBoxRect.Height <= 1.0f) return;
                    D2D1_RECT_F cClip = D2D1::RectF(m_coreRect.X, topClipY, m_coreRect.GetRight(),
                                                    (max)(topClipY + 2.0f, m_coreRect.GetBottom()));
                    m_d2dTarget->PushAxisAlignedClip(cClip, D2D1_ANTIALIAS_MODE_PER_PRIMITIVE);

                    D2D1_COLOR_F cfg(fg.r, fg.g, fg.b, fg.a * confEase);
                    D2D1_COLOR_F cfgMuted(fgMuted.r, fgMuted.g, fgMuted.b, fgMuted.a * confEase);
                    D2D1_COLOR_F cfgDim(fgDim.r, fgDim.g, fgDim.b, fgDim.a * confEase);
                    D2D1_COLOR_F priFg = (m_settings.theme == DialogTheme::Legacy || light)
                        ? D2D1::ColorF(1.0f, 1.0f, 1.0f, confEase)
                        : D2D1::ColorF(0.06f, 0.07f, 0.1f, confEase);

                    std::wstring headTxt = m_cachedConfHasRetry
                        ? L"Interrupted Action"
                        : ((m_cachedConfPri == L"Delete" || m_cachedConfPri == L"Continue") ? L"Confirm Action" : L"Replace or Skip Files");
                    float titleX = m_conflictBoxRect.X + 25.0f * m_scale;
                    float routeW = (showRouteTag && !m_cachedConfRoute.empty()) ? 190.0f * m_scale : 0.0f;
                    float titleW = (max)(40.0f * m_scale, m_conflictBoxRect.GetRight() - titleX - 12.0f * m_scale - routeW);
                    DrawD2DText(headTxt, m_fmtQueueRoute,
                                Gdiplus::RectF(titleX, m_conflictBoxRect.Y + 8.0f * m_scale, titleW, 18.0f * m_scale), cfg);

                    if (showRouteTag && !m_cachedConfRoute.empty()) {
                        DrawD2DText(m_cachedConfRoute, m_fmtQueueFile,
                                    Gdiplus::RectF(m_conflictBoxRect.GetRight() - 12.0f * m_scale - routeW,
                                                   m_conflictBoxRect.Y + 8.0f * m_scale, routeW, 18.0f * m_scale),
                                    cfgDim, DWRITE_TEXT_ALIGNMENT_TRAILING);
                    }

                    DrawD2DText(m_cachedConfDesc.empty() ? L"Action needed on destination item" : m_cachedConfDesc,
                                m_fmtSmall,
                                Gdiplus::RectF(m_conflictBoxRect.X + 12.0f * m_scale, m_conflictBoxRect.Y + 28.0f * m_scale,
                                               m_conflictBoxRect.Width - 24.0f * m_scale, 22.0f * m_scale), cfgMuted);

                    DrawD2DText(m_cachedConfPri.empty() ? (m_cachedConfHasRetry ? L"Try Again" : L"Replace") : m_cachedConfPri,
                                m_fmtBtn, m_confBtn1Rect, priFg, DWRITE_TEXT_ALIGNMENT_CENTER);
                    DrawD2DText(m_cachedConfSec.empty() ? L"Skip" : m_cachedConfSec,
                                m_fmtBtn, m_confBtn2Rect, cfg, DWRITE_TEXT_ALIGNMENT_CENTER);
                    if (m_confBtn3Rect.Width > 1.0f) {
                        DrawD2DText(L"Decide each", m_fmtBtn, m_confBtn3Rect, cfg, DWRITE_TEXT_ALIGNMENT_CENTER);
                    }
                    m_d2dTarget->PopAxisAlignedClip();
                };

                if (modalMode) {
                    float inX = m_cardRect.X + 20.0f * m_scale;
                    float inW = m_cardRect.Width - 40.0f * m_scale;
                    float topY = m_cardRect.Y + 18.0f * m_scale;
                    float titleW = (max)(120.0f * m_scale, inW - 150.0f * m_scale);
                    DrawD2DText(m_telem.modal.headerTitle, m_fmtTitle,
                                Gdiplus::RectF(inX, topY, titleW, 24.0f * m_scale), fg);
                    if (!m_telem.modal.windowTitle.empty()) {
                        DrawD2DText(m_telem.modal.windowTitle, m_fmtQueueFile,
                                    Gdiplus::RectF(inX + titleW, topY, inW - titleW, 24.0f * m_scale),
                                    fgMuted, DWRITE_TEXT_ALIGNMENT_TRAILING);
                    }
                    if (!m_telem.modal.headerSubtitle.empty()) {
                        DrawD2DText(m_telem.modal.headerSubtitle, m_fmtQueueFile,
                                    Gdiplus::RectF(inX, topY + 25.0f * m_scale, inW, 18.0f * m_scale), fgDim);
                    }

                    float chkOff = 30.0f * m_scale;
                    DrawD2DText(m_telem.modal.srcLabel, m_fmtQueueRoute,
                                Gdiplus::RectF(m_modalGlobalSrcRect.X + chkOff, m_modalGlobalSrcRect.Y,
                                               (max)(30.0f * m_scale, m_modalGlobalSrcRect.Width - chkOff - 8.0f * m_scale),
                                               m_modalGlobalSrcRect.Height), fg);
                    DrawD2DText(m_telem.modal.dstLabel, m_fmtQueueRoute,
                                Gdiplus::RectF(m_modalGlobalDstRect.X + chkOff, m_modalGlobalDstRect.Y,
                                               (max)(30.0f * m_scale, m_modalGlobalDstRect.Width - chkOff - 8.0f * m_scale),
                                               m_modalGlobalDstRect.Height), fg);

                    for (size_t ri = 0; ri < m_modalRows.size(); ++ri) {
                        const ModalRowLayout& mr = m_modalRows[ri];
                        if (mr.rowIndex < 0 || mr.rowIndex >= static_cast<int>(m_telem.modal.rows.size())) continue;
                        const ConflictFileRow& fr = m_telem.modal.rows[static_cast<size_t>(mr.rowIndex)];
                        DrawD2DText(fr.fileName.empty() ? L"File conflict" : fr.fileName, m_fmtQueueRoute,
                                    Gdiplus::RectF(mr.rowRect.X + 12.0f * m_scale, mr.rowRect.Y + 6.0f * m_scale,
                                                   mr.rowRect.Width - 24.0f * m_scale, 18.0f * m_scale), fg);
                        std::wstring sTxt = L"New: " + (fr.srcMeta.empty() ? L"Replace" : fr.srcMeta);
                        std::wstring dTxt = L"Existing: " + (fr.dstMeta.empty() ? L"Keep" : fr.dstMeta);
                        DrawD2DText(sTxt, m_fmtQueueFile,
                                    Gdiplus::RectF(mr.srcCheckRect.X + chkOff, mr.srcCheckRect.Y,
                                                   (max)(20.0f * m_scale, mr.srcCheckRect.Width - chkOff - 6.0f * m_scale),
                                                   mr.srcCheckRect.Height), fgMuted);
                        DrawD2DText(dTxt, m_fmtQueueFile,
                                    Gdiplus::RectF(mr.dstCheckRect.X + chkOff, mr.dstCheckRect.Y,
                                                   (max)(20.0f * m_scale, mr.dstCheckRect.Width - chkOff - 6.0f * m_scale),
                                                   mr.dstCheckRect.Height), fgMuted);
                    }
                    if (m_modalRows.empty()) {
                        DrawD2DText(L"Reading conflicting items from Windows...", m_fmtSmall,
                                    Gdiplus::RectF(inX, topY + 114.0f * m_scale, inW, 24.0f * m_scale), fgDim, DWRITE_TEXT_ALIGNMENT_CENTER);
                    }

                    if (m_modalSkipSameRect.Height > 1.0f) {
                        DrawD2DText(m_telem.modal.skipSameLabel, m_fmtQueueFile,
                                    Gdiplus::RectF(m_modalSkipSameRect.X + chkOff, m_modalSkipSameRect.Y,
                                                   (max)(40.0f * m_scale, m_modalSkipSameRect.Width - chkOff - 8.0f * m_scale),
                                                   m_modalSkipSameRect.Height), fg);
                    }
                    if (m_telem.modal.rows.size() > 4) {
                        std::wstring rangeLbl = std::to_wstring(m_modalScrollOffset + 1) + L"-" +
                            std::to_wstring((min)(static_cast<int>(m_telem.modal.rows.size()), m_modalScrollOffset + 4)) +
                            L" (scroll)";
                        DrawD2DText(rangeLbl, m_fmtQueueFile,
                                    Gdiplus::RectF(inX, m_modalContinueRect.Y, (max)(40.0f * m_scale, m_modalContinueRect.X - inX - 8.0f * m_scale),
                                                   m_modalContinueRect.Height), fgDim);
                    }

                    D2D1_COLOR_F contFg = m_telem.modal.continueEnabled
                        ? ((m_settings.theme == DialogTheme::Legacy || light) ? D2D1::ColorF(1.0f, 1.0f, 1.0f, 1.0f)
                                                                            : D2D1::ColorF(0.06f, 0.07f, 0.1f, 1.0f))
                        : D2D1::ColorF(fg.r, fg.g, fg.b, 0.45f);
                    DrawD2DText(L"Continue", m_fmtBtn, m_modalContinueRect, contFg, DWRITE_TEXT_ALIGNMENT_CENTER);
                    DrawD2DText(L"Cancel", m_fmtBtn, m_modalCancelRect, fg, DWRITE_TEXT_ALIGNMENT_CENTER);
                } else if (queueMode) {
                    float inX = m_cardRect.X + 20.0f * m_scale;
                    float inW = m_cardRect.Width - 40.0f * m_scale;
                    float topY = m_cardRect.Y + 18.0f * m_scale;
                    std::wstring qTitle = m_processComplete ? L"Process Complete!" : L"Queue";
                    DrawD2DText(qTitle, m_fmtQueueTitle, Gdiplus::RectF(inX, topY, 220.0f * m_scale, 30.0f * m_scale), fg);

                    std::wstring actTxt = (m_interruptedJobCount > 1)
                        ? (std::to_wstring(m_interruptedJobCount) + L" Actions needed")
                        : L"Action needed";
                    std::wstring qStatus = m_processComplete
                        ? L"Complete"
                        : ((m_conflictAnim > 0.25f) ? actTxt : (m_telem.isPaused ? L"Paused" : L"Processing..."));
                    if (m_telem.jobs.size() > 4) {
                        qStatus = std::to_wstring(m_queueScrollOffset + 1) + L"-" +
                                  std::to_wstring((min)(static_cast<int>(m_telem.jobs.size()), m_queueScrollOffset + 4)) +
                                  L"/" + std::to_wstring(m_telem.jobs.size()) + L" " + qStatus;
                    }
                    D2D1_COLOR_F qStatusCol = (m_conflictAnim > 0.25f && !m_processComplete)
                        ? (light ? D2D1::ColorF(0.74f, 0.42f, 0.04f, 0.98f) : D2D1::ColorF(0.98f, 0.72f, 0.22f, 0.98f))
                        : fgMuted;
                    float stRightPad = (m_processComplete && m_minimizeRect.Width > 1.0f) ? 34.0f * m_scale : 0.0f;
                    DrawD2DText(qStatus, m_fmtSub,
                                Gdiplus::RectF(inX + 220.0f * m_scale, topY, inW - 220.0f * m_scale - stRightPad, 30.0f * m_scale),
                                qStatusCol, DWRITE_TEXT_ALIGNMENT_TRAILING);

                    for (size_t ri = 0; ri < m_queueRows.size(); ++ri) {
                        const QueueRowLayout& rl = m_queueRows[ri];
                        if (rl.jobIndex >= m_telem.jobs.size()) continue;
                        const JobTelemetry& job = m_telem.jobs[rl.jobIndex];
                        float vProg = m_jobVisualProg.count(job.jobId) ? m_jobVisualProg[job.jobId] : job.progress;

                        float maxRouteSrc = (rl.routeRight - rl.routeLeft) * 0.42f;
                        float srcW = (min)(MeasureD2DTextWidth(job.srcFolder, m_fmtQueueRoute) + 2.0f * m_scale, maxRouteSrc);
                        DrawD2DText(job.srcFolder, m_fmtQueueRoute,
                                    Gdiplus::RectF(rl.routeLeft, rl.routeY, srcW, 16.0f * m_scale), fg);
                        float dstX = rl.routeLeft + srcW + 18.0f * m_scale;
                        DrawD2DText(job.dstFolder, m_fmtQueueRoute,
                                    Gdiplus::RectF(dstX, rl.routeY, (max)(24.0f * m_scale, rl.routeRight - dstX), 16.0f * m_scale), fg);
                        std::wstring rowSub = (rl.hasInlineConflict && (job.currentFile == L"Preparing files..." || job.currentFile.empty()))
                            ? L"Replace or skip required"
                            : job.currentFile;
                        DrawD2DText(rowSub, m_fmtQueueFile,
                                    Gdiplus::RectF(rl.routeLeft, rl.fileY, (max)(40.0f * m_scale, rl.routeRight - rl.routeLeft), 15.0f * m_scale),
                                    rl.hasInlineConflict ? fgMuted : fgDim);

                        wchar_t pctBuf[16] = {};
                        swprintf(pctBuf, 16, L"%d%%", static_cast<int>(std::round(ClampF(vProg, 0.0f, 1.0f) * 100.0f)));
                        DrawD2DText(pctBuf, m_fmtQueuePct, rl.pctRect, fg, DWRITE_TEXT_ALIGNMENT_TRAILING);
                    }

                    drawConflictDrawerD2D(true, m_queueConflictHairlineY);
                } else {
                    D2D1_COLOR_F fgCancel = m_processComplete ? D2D1::ColorF(fg.r, fg.g, fg.b, 0.45f) : fg;
                    float txtX = m_headerDragRect.X + 50.0f * m_scale;
                    float txtW = m_headerDragRect.Width - 50.0f * m_scale;
                    std::wstring srcDrv = !m_telem.srcDrive.empty() ? m_telem.srcDrive : m_telem.srcFolder;
                    std::wstring dstDrv = !m_telem.dstDrive.empty() ? m_telem.dstDrive : m_telem.dstFolder;
                    std::wstring subPrefix = L"Drive: " + srcDrv;
                    float subArrGap = 18.0f * m_scale;
                    float maxPreW = (max)(40.0f * m_scale, txtW * 0.54f);
                    float preW = (min)(maxPreW, MeasureD2DTextWidth(subPrefix, m_fmtSub));

                    std::wstring headerTitle = m_processComplete ? L"Process Complete!" : m_telem.titleText;
                    DrawD2DText(headerTitle, m_fmtTitle, Gdiplus::RectF(txtX, m_headerDragRect.Y, txtW, 22.0f * m_scale), fg);

                    if (m_processComplete) {
                        std::wstring totLine = L"Total: " + std::to_wstring((max)(1, m_telem.totalItems));
                        DrawD2DText(totLine, m_fmtSub, Gdiplus::RectF(txtX, m_headerDragRect.Y + 22.0f * m_scale, txtW, 18.0f * m_scale), fgMuted);
                    } else {
                        DrawD2DText(subPrefix, m_fmtSub, Gdiplus::RectF(txtX, m_headerDragRect.Y + 22.0f * m_scale, preW + 2.0f * m_scale, 18.0f * m_scale), fgMuted);
                        DrawD2DText(dstDrv, m_fmtSub,
                                    Gdiplus::RectF(txtX + preW + subArrGap, m_headerDragRect.Y + 22.0f * m_scale,
                                                   (max)(20.0f * m_scale, txtW - preW - subArrGap), 18.0f * m_scale), fgMuted);
                    }

                    Gdiplus::RectF srcTxtRc(m_routeSrcRect.X + 7.0f * m_scale, m_routeSrcRect.Y,
                                            m_routeSrcRect.Width - 14.0f * m_scale, m_routeSrcRect.Height);
                    Gdiplus::RectF dstTxtRc(m_routeDstRect.X + 7.0f * m_scale, m_routeDstRect.Y,
                                            m_routeDstRect.Width - 14.0f * m_scale, m_routeDstRect.Height);
                    DrawD2DText(m_telem.srcFolder, m_fmtBtn, srcTxtRc, fg, DWRITE_TEXT_ALIGNMENT_CENTER);
                    DrawD2DText(m_telem.dstFolder, m_fmtBtn, dstTxtRc, fg, DWRITE_TEXT_ALIGNMENT_CENTER);

                    wchar_t spdBuf[64] = {};
                    if (m_telem.isPaused) swprintf(spdBuf, 64, L"Paused");
                    else if (m_telem.isCalculating) swprintf(spdBuf, 64, L"Scanning");
                    else if (m_visualSpeed > 0.05f) swprintf(spdBuf, 64, L"%.0f MB/s", m_visualSpeed);
                    else swprintf(spdBuf, 64, L"--");
                    DrawD2DText(spdBuf, m_fmtMono, m_speedChipRect, fg, DWRITE_TEXT_ALIGNMENT_CENTER);

                    if (m_settings.barTheme == BarTheme::GreenFlash) {
                        wchar_t pctNum[16] = {};
                        swprintf(pctNum, 16, L"%d", static_cast<int>(std::round(m_visualProgress * 100.0f)));
                        Gdiplus::RectF numRc(m_greenPillRect.X + 16.0f * m_scale, m_greenPillRect.Y,
                                             m_greenPillRect.Width - 18.0f * m_scale, m_greenPillRect.Height);
                        DrawD2DText(pctNum, m_fmtSmall, numRc, D2D1::ColorF(1, 1, 1, 1), DWRITE_TEXT_ALIGNMENT_CENTER);

                        std::wstring etaShort = FormatShortEtaBadge(m_telem.etaText, m_processComplete, m_telem.isPaused);
                        DrawD2DText(etaShort, m_fmtSmall,
                                    Gdiplus::RectF(m_barRect.GetRight() - 56.0f * m_scale, m_barRect.Y, 44.0f * m_scale, m_barRect.Height),
                                    D2D1::ColorF(0.22f, 0.78f, 0.43f, 1.0f), DWRITE_TEXT_ALIGNMENT_TRAILING);
                    }

                    float metY = m_metricsY;
                    float etaW = (max)(48.0f * m_scale, MeasureD2DTextWidth(m_telem.etaText, m_fmtMonoReg) + 4.0f * m_scale);
                    if (m_processComplete) {
                        float msgW = (max)(60.0f * m_scale, m_barRect.Width - etaW - 12.0f * m_scale);
                        DrawD2DText(L"You can close this dialog", m_fmtSmall,
                                    Gdiplus::RectF(m_barRect.X, metY, msgW, 20.0f * m_scale), fgMuted);
                    } else {
                        wchar_t pctText[32] = {};
                        swprintf(pctText, 32, L"%d%%", static_cast<int>(std::round(m_visualProgress * 100.0f)));
                        float pctW = MeasureD2DTextWidth(pctText, m_fmtPct) + 4.0f * m_scale;
                        float fileX = m_barRect.X + pctW + 8.0f * m_scale;
                        float fileW = (max)(40.0f * m_scale, m_barRect.Width - pctW - etaW - 22.0f * m_scale);
                        DrawD2DText(pctText, m_fmtPct, Gdiplus::RectF(m_barRect.X, metY, pctW, 20.0f * m_scale), fg);
                        DrawD2DText(m_telem.currentFile, m_fmtSmall, Gdiplus::RectF(fileX, metY, fileW, 20.0f * m_scale), fgDim);
                    }
                    DrawD2DText(m_telem.etaText, m_fmtMonoReg,
                                Gdiplus::RectF(m_barRect.GetRight() - etaW, metY, etaW, 20.0f * m_scale),
                                fgMuted, DWRITE_TEXT_ALIGNMENT_TRAILING);

                    std::wstring detLabel = m_detailsOpen ? L"Fewer details" : L"More details";
                    float detTextW = MeasureD2DTextWidth(detLabel, m_fmtBtn);
                    float detIconW = 10.0f * m_scale;
                    float btnGap = 7.0f * m_scale;
                    float detGroupW = detIconW + btnGap + detTextW;
                    float detGroupX = m_moreDetailsRect.X + (max)(8.0f * m_scale, (m_moreDetailsRect.Width - detGroupW) * 0.5f);
                    float canTextW = MeasureD2DTextWidth(L"Cancel", m_fmtBtn);
                    float canIconW = 9.0f * m_scale;
                    float canGroupW = canIconW + btnGap + canTextW;
                    float canGroupX = m_cancelRect.X + (max)(8.0f * m_scale, (m_cancelRect.Width - canGroupW) * 0.5f);

                    Gdiplus::RectF detTxtRc(detGroupX + detIconW + btnGap, m_moreDetailsRect.Y,
                                            (max)(20.0f * m_scale, m_moreDetailsRect.GetRight() - (detGroupX + detIconW + btnGap) - 8.0f * m_scale),
                                            m_moreDetailsRect.Height);
                    Gdiplus::RectF cancelTxtRc(canGroupX + canIconW + btnGap, m_cancelRect.Y,
                                               (max)(20.0f * m_scale, m_cancelRect.GetRight() - (canGroupX + canIconW + btnGap) - 8.0f * m_scale),
                                               m_cancelRect.Height);
                    DrawD2DText(detLabel, m_fmtBtn, detTxtRc, fg, DWRITE_TEXT_ALIGNMENT_LEADING);
                    DrawD2DText(L"Cancel", m_fmtBtn, cancelTxtRc, fgCancel, DWRITE_TEXT_ALIGNMENT_LEADING);
                    DrawD2DText(m_telem.itemsSummary, m_fmtMonoReg,
                                Gdiplus::RectF(m_cancelRect.GetRight() + 10.0f * m_scale, m_cancelRect.Y,
                                               (max)(20.0f * m_scale, m_barRect.GetRight() - m_cancelRect.GetRight() - 10.0f * m_scale),
                                               m_cancelRect.Height),
                                fgDim, DWRITE_TEXT_ALIGNMENT_TRAILING);

                    float detEase = EaseOutCubic(m_detailsAnim);
                    if (detEase > 0.02f) {
                        D2D1_RECT_F dClip = D2D1::RectF(m_coreRect.X, m_hairlineY2,
                                                        m_coreRect.GetRight(), (max)(m_hairlineY2 + 2.0f, m_coreRect.GetBottom()));
                        m_d2dTarget->PushAxisAlignedClip(dClip, D2D1_ANTIALIAS_MODE_PER_PRIMITIVE);
                        D2D1_COLOR_F dfg(fg.r, fg.g, fg.b, fg.a * detEase);
                        D2D1_COLOR_F dfgDim(fgDim.r, fgDim.g, fgDim.b, fgDim.a * detEase);

                        DrawD2DText(L"Transfer Throughput History", m_fmtMonoReg,
                                    Gdiplus::RectF(m_graphBoxRect.X + 12.0f * m_scale, m_graphBoxRect.Y + 6.0f * m_scale, 200.0f * m_scale, 18.0f * m_scale), dfgDim);
                        wchar_t pkBuf[48] = {};
                        swprintf(pkBuf, 48, L"Peak: %.0f MB/s", m_peakSpeed);
                        DrawD2DText(pkBuf, m_fmtMonoReg,
                                    Gdiplus::RectF(m_graphBoxRect.GetRight() - 130.0f * m_scale, m_graphBoxRect.Y + 6.0f * m_scale, 118.0f * m_scale, 18.0f * m_scale),
                                    dfgDim, DWRITE_TEXT_ALIGNMENT_TRAILING);

                        DrawD2DText(L"Items remaining", m_fmtSmall,
                                    Gdiplus::RectF(m_statLeftRect.X + 12.0f * m_scale, m_statLeftRect.Y + 8.0f * m_scale, m_statLeftRect.Width - 24.0f * m_scale, 16.0f * m_scale), dfgDim);
                        DrawD2DText(m_telem.itemsSummary, m_fmtStatVal,
                                    Gdiplus::RectF(m_statLeftRect.X + 12.0f * m_scale, m_statLeftRect.Y + 27.0f * m_scale, m_statLeftRect.Width - 24.0f * m_scale, 20.0f * m_scale), dfg);

                        DrawD2DText(L"Route", m_fmtSmall,
                                    Gdiplus::RectF(m_statRightRect.X + 12.0f * m_scale, m_statRightRect.Y + 8.0f * m_scale, m_statRightRect.Width - 24.0f * m_scale, 16.0f * m_scale), dfgDim);
                        DrawD2DText(m_telem.srcFolder + L" \x2192 " + m_telem.dstFolder, m_fmtStatVal,
                                    Gdiplus::RectF(m_statRightRect.X + 12.0f * m_scale, m_statRightRect.Y + 27.0f * m_scale, m_statRightRect.Width - 24.0f * m_scale, 20.0f * m_scale), dfg);
                        m_d2dTarget->PopAxisAlignedClip();
                    }

                    float singleConfTop = m_hairlineY2 + detEase * (204.0f * m_scale);
                    drawConflictDrawerD2D(false, singleConfTop);
                }

                m_d2dTarget->SetTransform(D2D1::Matrix3x2F::Identity());
                HRESULT hrEnd = m_d2dTarget->EndDraw();
                if (hrEnd == D2DERR_RECREATE_TARGET) {
                    InitDirect2DAndFonts();
                }
            }
        }

        g.ResetTransform();

        if (m_cancelConfirmAlpha > 0.01f && !m_canceling) {
            RenderCancelConfirmOverlay(outerPath, outerR);
        }
        if (m_cancelOverlayAlpha > 0.01f) {
            RenderCancelDarkBlurOverlay(outerPath, outerR);
        }

        BYTE masterAlpha = static_cast<BYTE>(ease * 255.0f);
        POINT ptSrc = {0, 0};
        POINT ptDst = {presentX, presentY};
        SIZE szWnd = {m_canvasW, m_canvasH};
        BLENDFUNCTION blend = {};
        blend.BlendOp = AC_SRC_OVER;
        blend.SourceConstantAlpha = masterAlpha;
        blend.AlphaFormat = AC_SRC_ALPHA;
        HDC sdc = GetDC(nullptr);
        UpdateLayeredWindow(m_hwnd, sdc, &ptDst, &szWnd, m_memDC, &ptSrc, 0, &blend, ULW_ALPHA);
        ReleaseDC(nullptr, sdc);
    }

    void RenderCancelConfirmOverlay(const Gdiplus::GraphicsPath& cardClipPath, float outerR) {
        if (!m_dibBits) return;
        float cEase = EaseOutCubic(m_cancelConfirmAlpha);
        const bool light = IsLightTheme();
        const bool isGlass = IsGlassTheme();

        Gdiplus::Bitmap canvas(m_canvasW, m_canvasH, m_canvasW * 4, PixelFormat32bppPARGB, static_cast<BYTE*>(m_dibBits));
        if (isGlass) {
            std::vector<uint32_t> tmp(static_cast<size_t>(m_canvasW) * m_canvasH);
            std::vector<uint32_t> copyPx(static_cast<size_t>(m_canvasW) * m_canvasH);
            memcpy(copyPx.data(), m_dibBits, static_cast<size_t>(m_canvasW) * m_canvasH * 4);
            int br = (max)(6, static_cast<int>(std::round(13.0f * m_scale * cEase)));
            for (int p = 0; p < 2; ++p) {
                BoxBlurHorizontal(copyPx.data(), tmp.data(), m_canvasW, m_canvasH, br);
                BoxBlurVertical(tmp.data(), copyPx.data(), m_canvasW, m_canvasH, br);
            }
            Gdiplus::Bitmap blurred(m_canvasW, m_canvasH, m_canvasW * 4, PixelFormat32bppPARGB, reinterpret_cast<BYTE*>(copyPx.data()));
            Gdiplus::Graphics g(&canvas);
            g.SetSmoothingMode(Gdiplus::SmoothingModeHighQuality);
            auto st = g.Save();
            g.SetClip(&cardClipPath);
            g.DrawImage(&blurred, 0, 0);
            Gdiplus::SolidBrush scrim(light ? Gdiplus::Color(static_cast<BYTE>(192.0f * cEase), 244, 247, 252)
                                            : Gdiplus::Color(static_cast<BYTE>(178.0f * cEase), 7, 10, 15));
            g.FillPath(&scrim, &cardClipPath);
            g.Restore(st);
        } else {
            Gdiplus::Graphics g(&canvas);
            g.SetSmoothingMode(Gdiplus::SmoothingModeHighQuality);
            auto st = g.Save();
            g.SetClip(&cardClipPath);
            const BYTE solidAlpha = static_cast<BYTE>(ClampF(std::round(255.0f * cEase), 0.0f, 255.0f));
            Gdiplus::SolidBrush solidBg(light ? Gdiplus::Color(solidAlpha, 245, 247, 250)
                                              : Gdiplus::Color(solidAlpha, 20, 21, 24));
            g.FillPath(&solidBg, &cardClipPath);
            g.Restore(st);
        }

        Gdiplus::Graphics g(&canvas);
        g.SetSmoothingMode(Gdiplus::SmoothingModeHighQuality);

        auto drawBtn = [&](const Gdiplus::RectF& rc, const Gdiplus::Color& fill, const Gdiplus::Color& rimC, bool focused) {
            Gdiplus::GraphicsPath gp;
            AddRoundRectPath(gp, rc.X, rc.Y, rc.Width, rc.Height, 9.0f * m_scale);
            Gdiplus::SolidBrush sb(fill);
            g.FillPath(&sb, &gp);
            Gdiplus::Pen rp(rimC, 1.0f);
            g.DrawPath(&rp, &gp);
            if (focused) {
                Gdiplus::Pen fPen(light ? Gdiplus::Color(static_cast<BYTE>(230.0f * cEase), 20, 24, 30)
                                        : Gdiplus::Color(static_cast<BYTE>(245.0f * cEase), 255, 255, 255), 1.8f * m_scale);
                Gdiplus::RectF fr = rc;
                fr.Inflate(2.5f * m_scale, 2.5f * m_scale);
                Gdiplus::GraphicsPath fp;
                AddRoundRectPath(fp, fr.X, fr.Y, fr.Width, fr.Height, 10.5f * m_scale);
                g.DrawPath(&fPen, &fp);
            }
        };

        bool yesHov = (m_hoverZone == HitZone::ConfirmCancelYes);
        bool noHov = (m_hoverZone == HitZone::ConfirmCancelNo);
        Gdiplus::Color yesFill, yesRim, noFill, noRim;
        D2D1_COLOR_F yesFg, noFg;

        if (isGlass) {
            if (light) {
                yesFill = yesHov ? Gdiplus::Color(static_cast<BYTE>(215.0f * cEase), 255, 255, 255)
                                 : Gdiplus::Color(static_cast<BYTE>(165.0f * cEase), 255, 255, 255);
                yesRim = Gdiplus::Color(static_cast<BYTE>(58.0f * cEase), 18, 21, 24);
                noFill = noHov ? Gdiplus::Color(static_cast<BYTE>(238.0f * cEase), 255, 255, 255)
                               : Gdiplus::Color(static_cast<BYTE>(192.0f * cEase), 255, 255, 255);
                noRim = Gdiplus::Color(static_cast<BYTE>(70.0f * cEase), 18, 21, 24);
                yesFg = D2D1::ColorF(0.07f, 0.08f, 0.095f, cEase);
                noFg = D2D1::ColorF(0.07f, 0.08f, 0.095f, cEase);
            } else {
                yesFill = yesHov ? Gdiplus::Color(static_cast<BYTE>(78.0f * cEase), 239, 68, 68)
                                 : Gdiplus::Color(static_cast<BYTE>(138.0f * cEase), 14, 18, 24);
                yesRim = Gdiplus::Color(static_cast<BYTE>(70.0f * cEase), 255, 255, 255);
                noFill = noHov ? Gdiplus::Color(static_cast<BYTE>(56.0f * cEase), 255, 255, 255)
                               : Gdiplus::Color(static_cast<BYTE>(138.0f * cEase), 14, 18, 24);
                noRim = Gdiplus::Color(static_cast<BYTE>(70.0f * cEase), 255, 255, 255);
                yesFg = D2D1::ColorF(1.0f, 1.0f, 1.0f, cEase);
                noFg = D2D1::ColorF(1.0f, 1.0f, 1.0f, cEase);
            }
        } else {
            if (light) {
                yesFill = yesHov ? Gdiplus::Color(static_cast<BYTE>(255.0f * cEase), 213, 218, 226)
                                 : Gdiplus::Color(static_cast<BYTE>(255.0f * cEase), 228, 231, 236);
                yesRim = Gdiplus::Color(static_cast<BYTE>(34.0f * cEase), 18, 21, 24);
                noFill = noHov ? Gdiplus::Color(static_cast<BYTE>(255.0f * cEase), 38, 44, 54)
                               : Gdiplus::Color(static_cast<BYTE>(255.0f * cEase), 24, 27, 32);
                noRim = Gdiplus::Color(static_cast<BYTE>(40.0f * cEase), 18, 21, 24);
                yesFg = D2D1::ColorF(0.07f, 0.08f, 0.095f, cEase);
                noFg = D2D1::ColorF(1.0f, 1.0f, 1.0f, cEase);
            } else {
                yesFill = yesHov ? Gdiplus::Color(static_cast<BYTE>(255.0f * cEase), 56, 58, 63)
                                 : Gdiplus::Color(static_cast<BYTE>(255.0f * cEase), 43, 44, 47);
                yesRim = Gdiplus::Color(static_cast<BYTE>(24.0f * cEase), 255, 255, 255);
                noFill = noHov ? Gdiplus::Color(static_cast<BYTE>(255.0f * cEase), 250, 251, 252)
                               : Gdiplus::Color(static_cast<BYTE>(255.0f * cEase), 222, 223, 227);
                noRim = Gdiplus::Color(static_cast<BYTE>(52.0f * cEase), 255, 255, 255);
                yesFg = D2D1::ColorF(1.0f, 1.0f, 1.0f, cEase);
                noFg = D2D1::ColorF(0.067f, 0.075f, 0.082f, cEase);
            }
        }

        drawBtn(m_confirmYesRect, yesFill, yesRim, m_cancelKeyFocus && m_cancelFocusIdx == 0);
        drawBtn(m_confirmNoRect, noFill, noRim, m_cancelKeyFocus && m_cancelFocusIdx == 1);

        DrawCardOuterRim(g, cardClipPath, m_cardRect, cEase);
        (void)outerR;
        g.Flush(Gdiplus::FlushIntentionSync);

        if (m_d2dTarget) {
            RECT brc = {0, 0, m_canvasW, m_canvasH};
            if (SUCCEEDED(m_d2dTarget->BindDC(m_memDC, &brc))) {
                m_d2dTarget->BeginDraw();
                m_d2dTarget->SetTextAntialiasMode(D2D1_TEXT_ANTIALIAS_MODE_GRAYSCALE);
                D2D1_COLOR_F titleFg = light ? D2D1::ColorF(0.07f, 0.08f, 0.095f, cEase) : D2D1::ColorF(1.0f, 1.0f, 1.0f, cEase);
                float askY = m_confirmYesRect.Y - 22.0f * m_scale - 26.0f * m_scale;
                DrawD2DText(L"Are you sure you want to cancel?", m_fmtCancelAsk ? m_fmtCancelAsk : m_fmtModalTitle,
                            Gdiplus::RectF(m_cardRect.X + 18.0f * m_scale, askY, m_cardRect.Width - 36.0f * m_scale, 26.0f * m_scale),
                            titleFg, DWRITE_TEXT_ALIGNMENT_CENTER);
                DrawD2DText(L"Yes", m_fmtBtn, m_confirmYesRect, yesFg, DWRITE_TEXT_ALIGNMENT_CENTER);
                DrawD2DText(L"No", m_fmtBtn, m_confirmNoRect, noFg, DWRITE_TEXT_ALIGNMENT_CENTER);
                HRESULT hrEnd = m_d2dTarget->EndDraw();
                if (hrEnd == D2DERR_RECREATE_TARGET) {
                    InitDirect2DAndFonts();
                }
            }
        }
    }

    void RenderCancelDarkBlurOverlay(const Gdiplus::GraphicsPath& cardClipPath, float) {
        if (!m_dibBits) return;
        // Blur the rendered copy dialog pixels inside m_dibBits across the card bounds without an inner box border
        std::vector<uint32_t> tmp(static_cast<size_t>(m_canvasW) * m_canvasH);
        std::vector<uint32_t> copyPx(static_cast<size_t>(m_canvasW) * m_canvasH);
        memcpy(copyPx.data(), m_dibBits, static_cast<size_t>(m_canvasW) * m_canvasH * 4);
        int br = (max)(6, static_cast<int>(std::round(14.0f * m_scale * m_cancelOverlayAlpha)));
        for (int p = 0; p < 2; ++p) {
            BoxBlurHorizontal(copyPx.data(), tmp.data(), m_canvasW, m_canvasH, br);
            BoxBlurVertical(tmp.data(), copyPx.data(), m_canvasW, m_canvasH, br);
        }

        Gdiplus::Bitmap canvas(m_canvasW, m_canvasH, m_canvasW * 4, PixelFormat32bppPARGB, static_cast<BYTE*>(m_dibBits));
        Gdiplus::Bitmap darkBlurred(m_canvasW, m_canvasH, m_canvasW * 4, PixelFormat32bppPARGB, reinterpret_cast<BYTE*>(copyPx.data()));
        Gdiplus::Graphics g(&canvas);
        g.SetSmoothingMode(Gdiplus::SmoothingModeHighQuality);

        auto st = g.Save();
        g.SetClip(&cardClipPath);
        g.DrawImage(&darkBlurred, 0, 0);
        BYTE scrimA = static_cast<BYTE>(208.0f * m_cancelOverlayAlpha);
        Gdiplus::SolidBrush darkScrim(Gdiplus::Color(scrimA, 5, 7, 11));
        g.FillPath(&darkScrim, &cardClipPath);

        float mw = (min)(m_cardRect.Width - 36.0f * m_scale, 360.0f * m_scale);
        float mh = 166.0f * m_scale;
        Gdiplus::RectF mr(m_cardRect.X + (m_cardRect.Width - mw) * 0.5f,
                          m_cardRect.Y + (m_cardRect.Height - mh) * 0.5f, mw, mh);

        // Animated status orb (amber spinner while waiting -> emerald check when fixed)
        float orbSz = 40.0f * m_scale;
        Gdiplus::RectF orbRc(mr.X + (mr.Width - orbSz) * 0.5f, mr.Y + 18.0f * m_scale, orbSz, orbSz);
        Gdiplus::SolidBrush orbBg(m_cancelFixed ? Gdiplus::Color(44, 52, 211, 153) : Gdiplus::Color(40, 251, 191, 36));
        g.FillEllipse(&orbBg, orbRc);
        if (!m_cancelFixed) {
            Gdiplus::Pen spinPen(Gdiplus::Color(255, 251, 191, 36), 2.2f * m_scale);
            spinPen.SetStartCap(Gdiplus::LineCapRound);
            spinPen.SetEndCap(Gdiplus::LineCapRound);
            Gdiplus::RectF arcRc = orbRc;
            arcRc.Inflate(-9.0f * m_scale, -9.0f * m_scale);
            g.DrawArc(&spinPen, arcRc, m_cancelSpinnerAngle, 250.0f);
        } else {
            Gdiplus::Pen chkPen(Gdiplus::Color(255, 52, 211, 153), 2.4f * m_scale);
            float cx = orbRc.X + orbSz * 0.5f;
            float cy = orbRc.Y + orbSz * 0.5f;
            g.DrawLine(&chkPen, cx - 7.0f * m_scale, cy + 1.0f * m_scale, cx - 2.0f * m_scale, cy + 6.0f * m_scale);
            g.DrawLine(&chkPen, cx - 2.0f * m_scale, cy + 6.0f * m_scale, cx + 8.0f * m_scale, cy - 5.0f * m_scale);
        }

        // Indeterminate pulse track while waiting for native cancellation -> full emerald track when stopped
        float btW = mr.Width - 48.0f * m_scale;
        float btH = 5.0f * m_scale;
        Gdiplus::RectF tr(mr.X + 24.0f * m_scale, mr.GetBottom() - 24.0f * m_scale, btW, btH);
        Gdiplus::GraphicsPath tp, fp;
        AddRoundRectPath(tp, tr.X, tr.Y, tr.Width, tr.Height, btH * 0.5f);
        Gdiplus::SolidBrush trBr(Gdiplus::Color(30, 255, 255, 255));
        g.FillPath(&trBr, &tp);

        if (m_cancelFixed) {
            AddRoundRectPath(fp, tr.X, tr.Y, tr.Width, tr.Height, btH * 0.5f);
            Gdiplus::SolidBrush flBr(Gdiplus::Color(255, 52, 211, 153));
            g.FillPath(&flBr, &fp);
        } else {
            auto stPulse = g.Save();
            g.SetClip(&tp);
            float segW = tr.Width * 0.34f;
            float segX = tr.X - segW + m_cancelProgress * (tr.Width + segW);
            AddRoundRectPath(fp, segX, tr.Y, segW, tr.Height, btH * 0.5f);
            Gdiplus::SolidBrush flBr(Gdiplus::Color(255, 251, 191, 36));
            g.FillPath(&flBr, &fp);
            g.Restore(stPulse);
        }

        g.Restore(st);
        DrawCardOuterRim(g, cardClipPath, m_cardRect, m_cancelOverlayAlpha);
        g.Flush(Gdiplus::FlushIntentionSync);

        if (m_d2dTarget) {
            RECT brc = {0, 0, m_canvasW, m_canvasH};
            if (SUCCEEDED(m_d2dTarget->BindDC(m_memDC, &brc))) {
                m_d2dTarget->BeginDraw();
                m_d2dTarget->SetTextAntialiasMode(D2D1_TEXT_ANTIALIAS_MODE_GRAYSCALE);
                std::wstring title = m_cancelFixed ? L"Canceled" : L"Canceling...";
                std::wstring sub = m_cancelFixed
                    ? L"Operation stopped cleanly."
                    : L"Waiting for Windows to stop the operation...";
                DrawD2DText(title, m_fmtModalTitle,
                            Gdiplus::RectF(mr.X + 16.0f * m_scale, orbRc.GetBottom() + 12.0f * m_scale, mr.Width - 32.0f * m_scale, 24.0f * m_scale),
                            D2D1::ColorF(1.0f, 1.0f, 1.0f, m_cancelOverlayAlpha), DWRITE_TEXT_ALIGNMENT_CENTER);
                DrawD2DText(sub, m_fmtSmall,
                            Gdiplus::RectF(mr.X + 16.0f * m_scale, orbRc.GetBottom() + 38.0f * m_scale, mr.Width - 32.0f * m_scale, 20.0f * m_scale),
                            D2D1::ColorF(0.80f, 0.84f, 0.88f, m_cancelOverlayAlpha), DWRITE_TEXT_ALIGNMENT_CENTER);
                HRESULT hrEnd = m_d2dTarget->EndDraw();
                if (hrEnd == D2DERR_RECREATE_TARGET) {
                    InitDirect2DAndFonts();
                }
            }
        }
    }

    HitZone HitTest(float x, float y, int& outRowIdx) const {
        outRowIdx = -1;
        if (m_canceling || m_isMinimizing) return HitZone::None;
        if (m_cancelConfirmOpen || m_cancelConfirmAlpha > 0.35f) {
            if (m_confirmYesRect.Contains(x, y)) return HitZone::ConfirmCancelYes;
            if (m_confirmNoRect.Contains(x, y)) return HitZone::ConfirmCancelNo;
            return HitZone::None;
        }
        if (IsModalActive()) {
            if (m_modalGlobalSrcRect.Contains(x, y)) return HitZone::ModalGlobalSrc;
            if (m_modalGlobalDstRect.Contains(x, y)) return HitZone::ModalGlobalDst;
            for (size_t i = 0; i < m_modalRows.size(); ++i) {
                const auto& mr = m_modalRows[i];
                if (mr.srcCheckRect.Contains(x, y)) { outRowIdx = mr.rowIndex; return HitZone::ModalRowSrc; }
                if (mr.dstCheckRect.Contains(x, y)) { outRowIdx = mr.rowIndex; return HitZone::ModalRowDst; }
            }
            if (m_modalSkipSameRect.Height > 1.0f && m_modalSkipSameRect.Contains(x, y)) return HitZone::ModalSkipSame;
            if (m_telem.modal.continueEnabled && m_modalContinueRect.Contains(x, y)) return HitZone::ModalContinue;
            if (m_modalCancelRect.Contains(x, y)) return HitZone::ModalCancel;
            if (m_headerDragRect.Contains(x, y)) return HitZone::HeaderDrag;
            return HitZone::None;
        }
        if (m_conflictAnim > 0.4f && m_conflictBoxRect.Height > 1.0f) {
            if (m_confBtn1Rect.Contains(x, y)) return m_cachedConfHasRetry ? HitZone::ConflictRetryBtn : HitZone::ConflictPrimaryBtn;
            if (m_confBtn2Rect.Contains(x, y)) return HitZone::ConflictSkipBtn;
            if (m_confBtn3Rect.Width > 1.0f && m_confBtn3Rect.Contains(x, y)) return HitZone::ConflictDecideBtn;
        }
        if (IsQueueMode()) {
            if (m_processComplete && m_minimizeRect.Width > 1.0f && m_minimizeRect.Contains(x, y)) {
                return HitZone::MinimizeBtn;
            }
            for (size_t i = 0; i < m_queueRows.size(); ++i) {
                const auto& rl = m_queueRows[i];
                if (rl.pauseBtnRect.Contains(x, y)) { outRowIdx = static_cast<int>(i); return HitZone::QueueRowPause; }
                if (rl.cancelBtnRect.Contains(x, y)) { outRowIdx = static_cast<int>(i); return HitZone::QueueRowCancel; }
                if (rl.hasInlineConflict && rl.rowRect.Contains(x, y)) { outRowIdx = static_cast<int>(i); return HitZone::QueueRowSelect; }
            }
            if (m_headerDragRect.Contains(x, y)) return HitZone::HeaderDrag;
            return HitZone::None;
        }
        if (!m_processComplete && m_pauseRect.Contains(x, y)) return HitZone::PauseBtn;
        if (m_minimizeRect.Contains(x, y)) return HitZone::MinimizeBtn;
        if (m_moreDetailsRect.Contains(x, y)) return HitZone::MoreDetailsBtn;
        if (!m_processComplete && m_cancelRect.Contains(x, y)) return HitZone::CancelBtn;
        if (m_headerDragRect.Contains(x, y)) return HitZone::HeaderDrag;
        return HitZone::None;
    }

    uint64_t LookupRawJobId(uint64_t globalJobId) const {
        for (const auto& j : m_telem.jobs) {
            if (j.jobId == globalJobId) {
                return j.rawJobId != 0 ? j.rawJobId : globalJobId;
            }
        }
        return globalJobId;
    }

    std::shared_ptr<ActiveNativeSource> LookupJobSource(uint64_t globalJobId) const {
        auto it = m_jobSources.find(globalJobId);
        if (it != m_jobSources.end() && it->second) return it->second;
        if (!m_telem.jobs.empty()) {
            auto itFirst = m_jobSources.find(m_telem.jobs[0].jobId);
            if (itFirst != m_jobSources.end() && itFirst->second) return itFirst->second;
        }
        return nullptr;
    }

    std::shared_ptr<SharedNativeBridge> ResolveBridgeForJob(uint64_t globalJobId) const {
        if (auto src = LookupJobSource(globalJobId)) {
            if (src->bridge) return src->bridge;
        }
        return m_bridge;
    }

    std::shared_ptr<SharedNativeBridge> ResolveBridgeForModal() const {
        if (m_telem.modal.modalHwnd) {
            std::lock_guard<std::mutex> lk(g_sessionsMutex);
            for (const auto& kv : g_nativeSources) {
                if (kv.second && kv.second->alive && kv.second->bridge &&
                    kv.second->latestSnap.modal.modalHwnd == m_telem.modal.modalHwnd) {
                    return kv.second->bridge;
                }
            }
        }
        return m_bridge;
    }

    void FlushPendingNotifications() {
        if (m_canceling || g_unloading.load()) return;
        int n = g_globalCompletedNotifs.exchange(0);
        if (m_bridge) n += m_bridge->completedJobsPending.exchange(0);
        for (int i = 0; i < n && i < 12; ++i) {
            DispatchJobCompletionNotification(m_settings, m_monRect, m_scale);
        }
    }

    void ExecuteConfirmedCancel() {
        uint64_t targetJob = m_pendingCancelJobId;
        m_pendingCancelJobId = 0;
        m_cancelConfirmOpen = false;
        m_cancelKeyFocus = false;

        if (IsQueueMode() && targetJob != 0) {
            if (auto br = ResolveBridgeForJob(targetJob)) {
                br->reqCancelJobId.store(LookupRawJobId(targetJob));
                br->reqCancel.store(true);
                br->SignalWake();
            }
            return;
        }

        m_canceling = true;
        m_cancelFixed = false;
        m_cancelProgress = 0.0f;
        {
            std::lock_guard<std::mutex> lk(g_sessionsMutex);
            if (g_masterOverlayHwnd == m_hwnd) {
                g_masterAcceptingJobs = false;
            }
        }

        std::vector<std::shared_ptr<SharedNativeBridge>> bridges;
        {
            std::lock_guard<std::mutex> lk(g_sessionsMutex);
            for (const auto& kv : g_nativeSources) {
                if (kv.second && kv.second->alive && kv.second->bridge) {
                    bridges.push_back(kv.second->bridge);
                }
            }
        }
        if (bridges.empty() && m_bridge && !m_nativeEnded && m_rec && IsWindow(m_rec->nativeHwnd)) {
            bridges.push_back(m_bridge);
        }
        if (m_nativeEnded || bridges.empty()) {
            m_cancelFixed = true;
            m_cancelFixedAt = GetTickCount64();
        } else {
            for (const auto& br : bridges) {
                br->reqCancelJobId.store(0);
                br->reqCancel.store(true);
                br->SignalWake();
            }
        }
    }

    void SyncTaskbarProgress() {
        if (!m_taskbar || !m_hwnd) return;
        if (m_processComplete) {
            m_taskbar->SetProgressState(m_hwnd, TBPF_NOPROGRESS);
        } else if (m_canceling) {
            m_taskbar->SetProgressState(m_hwnd, TBPF_ERROR);
        } else if (m_telem.isPaused || m_telem.isInterrupted) {
            m_taskbar->SetProgressState(m_hwnd, TBPF_PAUSED);
        } else if (m_telem.isCalculating) {
            m_taskbar->SetProgressState(m_hwnd, TBPF_INDETERMINATE);
        } else {
            m_taskbar->SetProgressState(m_hwnd, TBPF_NORMAL);
            ULONGLONG done = static_cast<ULONGLONG>(ClampF(m_telem.progress, 0.0f, 1.0f) * 1000.0f);
            m_taskbar->SetProgressValue(m_hwnd, done, 1000);
        }
    }

    LRESULT HandleMsg(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam) {
        switch (msg) {
            case kMsgSettingsReload: {
                MSG peek;
                while (PeekMessageW(&peek, hwnd, kMsgSettingsReload, kMsgSettingsReload, PM_REMOVE)) {}
                bool hadRaw = !m_rawMonPixels.empty();
                m_settings = GetSettingsSnapshot();
                InitDirect2DAndFonts();
                ComputeMetrics();
                if (!m_settings.monitorEdgeGlow) {
                    m_edgeGlow.Destroy();
                } else {
                    m_forceEdgeGlowRedraw = true;
                }
                if (hadRaw) RebuildBlurredMonitorFromRaw();
                else if (UsesBlurBackdrop()) CaptureMonitorSnapshotLive();
                RenderAndPresent();
                return 0;
            }
            case kMsgBackdropDirty: {
                MSG peek;
                while (PeekMessageW(&peek, hwnd, kMsgBackdropDirty, kMsgBackdropDirty, PM_REMOVE)) {}
                if (UsesBlurBackdrop() && !m_isMinimized && !m_isClosing && !m_revealedNativeConflict && !m_dragging) {
                    ULONGLONG now = GetTickCount64();
                    if (m_lastBackdropCaptureAt == 0 || now - m_lastBackdropCaptureAt >= 1000ULL) {
                        CaptureMonitorSnapshotLive();
                        m_lastBackdropCaptureAt = GetTickCount64();
                        m_lastBgCheckAt = m_lastBackdropCaptureAt;
                        m_backdropRecapturePending = false;
                        m_pendingSettleCaptureAt = 0;
                        RenderAndPresent();
                    } else {
                        m_backdropRecapturePending = true;
                        m_pendingSettleCaptureAt = (max)(m_lastBackdropCaptureAt + 1000ULL, now + 250ULL);
                    }
                }
                return 0;
            }
            case kMsgTelemetryReady: {
                std::vector<std::shared_ptr<ActiveNativeSource>> sources;
                {
                    std::lock_guard<std::mutex> lk(g_sessionsMutex);
                    if (auto itP = g_nativeSources.find(m_rec->nativeHwnd); itP != g_nativeSources.end() && itP->second && itP->second->alive) {
                        sources.push_back(itP->second);
                    }
                    for (const auto& kv : g_nativeSources) {
                        if (kv.first != m_rec->nativeHwnd && kv.second && kv.second->alive) {
                            sources.push_back(kv.second);
                        }
                    }
                }

                if (!sources.empty()) {
                    NativeTelemetry agg;
                    agg.nativeAlive = true;
                    m_jobSources.clear();

                    const NativeTelemetry* leadSnap = &sources[0]->latestSnap;
                    bool leadHasInt = leadSnap->isInterrupted;
                    float sumProg = 0.0f;
                    float sumSpd = 0.0f;
                    int sumItems = 0;
                    bool allPaused = true;
                    bool anyCalc = false;
                    bool anyInt = false;

                    for (const auto& src : sources) {
                        const NativeTelemetry& sn = src->latestSnap;
                        if (sn.isInterrupted && !leadHasInt) {
                            leadSnap = &sn;
                            leadHasInt = true;
                        }
                        if (sn.isCalculating) anyCalc = true;
                        if (sn.isInterrupted) anyInt = true;
                        if (!agg.modal.active && sn.modal.active) {
                            agg.modal = sn.modal;
                        }
                        for (const auto& jb : src->jobs) {
                            agg.jobs.push_back(jb);
                            m_jobSources[jb.jobId] = src;
                            sumProg += jb.progress;
                            sumSpd += jb.speedMBs;
                            sumItems += jb.totalItems;
                            if (!jb.isPaused) allPaused = false;
                        }
                    }
                    if (!agg.jobs.empty()) {
                        agg.progress = ClampF(sumProg / static_cast<float>(agg.jobs.size()), 0.0f, 1.0f);
                        agg.speedMBs = sumSpd;
                        agg.totalItems = sumItems;
                        agg.isPaused = (agg.jobs.size() > 1) ? allPaused : (leadSnap->isPaused || agg.jobs[0].isPaused);
                    } else {
                        agg.progress = leadSnap->progress;
                        agg.speedMBs = leadSnap->speedMBs;
                        agg.totalItems = leadSnap->totalItems;
                        agg.isPaused = leadSnap->isPaused;
                    }
                    agg.isCalculating = anyCalc || leadSnap->isCalculating;
                    agg.isInterrupted = anyInt;
                    agg.conflictKind = leadSnap->conflictKind;
                    agg.titleText = leadSnap->titleText;
                    agg.srcFolder = leadSnap->srcFolder;
                    agg.dstFolder = leadSnap->dstFolder;
                    agg.srcDrive = leadSnap->srcDrive;
                    agg.dstDrive = leadSnap->dstDrive;
                    agg.currentFile = leadSnap->currentFile;
                    agg.etaText = leadSnap->etaText;
                    agg.itemsSummary = leadSnap->itemsSummary;
                    agg.conflictDesc = leadSnap->conflictDesc;
                    agg.conflictBtnPrimary = leadSnap->conflictBtnPrimary;
                    agg.conflictBtnSecondary = leadSnap->conflictBtnSecondary;
                    agg.hasPrimaryBtn = leadSnap->hasPrimaryBtn;
                    agg.hasSecondaryBtn = leadSnap->hasSecondaryBtn;
                    agg.hasRetryBtn = leadSnap->hasRetryBtn;
                    agg.hasDecideBtn = leadSnap->hasDecideBtn;
                    m_telem = std::move(agg);
                } else if (m_bridge) {
                    std::lock_guard<std::mutex> lk(m_bridge->mu);
                    m_telem = m_bridge->snap;
                }

                if (m_telem.progress >= 0.999f && !m_telem.isInterrupted && !m_canceling) {
                    m_saw100 = true;
                }
                FlushPendingNotifications();

                HWND revealTarget = nullptr;
                for (const auto& src : sources) {
                    if (src->bridge && src->bridge->revealNativeForComplexConflict.exchange(false)) {
                        if (src->rec) {
                            src->rec->revealedForConflict.store(true);
                            RestoreNativeWindowState(src->rec);
                            revealTarget = src->rec->nativeHwnd;
                        }
                    }
                }
                if (revealTarget == nullptr && m_bridge && m_bridge->revealNativeForComplexConflict.exchange(false) && m_rec) {
                    m_rec->revealedForConflict.store(true);
                    RestoreNativeWindowState(m_rec);
                    revealTarget = m_rec->nativeHwnd;
                }

                bool anyComplexFallback = false;
                for (const auto& j : m_telem.jobs) {
                    if (j.isInterrupted && j.conflictKind == ConflictKind::NativeComplexFallback) {
                        anyComplexFallback = true;
                        break;
                    }
                }
                if (!anyComplexFallback && m_telem.isInterrupted && m_telem.conflictKind == ConflictKind::NativeComplexFallback) {
                    anyComplexFallback = true;
                }
                if (revealTarget && !m_revealedNativeConflict) {
                    m_revealedNativeConflict = true;
                    m_edgeGlow.Destroy();
                    ShowWindow(m_hwnd, SW_HIDE);
                    SetForegroundWindow(revealTarget);
                } else if (m_revealedNativeConflict && !anyComplexFallback) {
                    m_revealedNativeConflict = false;
                    if (!sources.empty()) {
                        for (const auto& src : sources) {
                            if (src->rec) {
                                src->rec->revealedForConflict.store(false);
                                SuppressNativeWindowVisual(src->rec);
                            }
                        }
                    } else if (m_rec) {
                        m_rec->revealedForConflict.store(false);
                        SuppressNativeWindowVisual(m_rec);
                    }
                    CaptureMonitorSnapshotLive();
                    m_forceEdgeGlowRedraw = true;
                    ShowWindow(m_hwnd, SW_SHOW);
                }
                SyncTaskbarProgress();
                return 0;
            }
            case kMsgNativeDestroyed: {
                m_nativeEnded = true;
                m_telem.isInterrupted = false;
                m_telem.conflictKind = ConflictKind::None;
                m_telem.isPaused = false;
                {
                    std::lock_guard<std::mutex> lk(g_sessionsMutex);
                    if (g_masterOverlayHwnd == m_hwnd) {
                        g_masterAcceptingJobs = false;
                    }
                }
                if (m_bridge) {
                    m_bridge->stopWorker.store(true);
                    m_bridge->SignalWake();
                }
                FlushPendingNotifications();
                DetachNativeSession(m_rec);
                if (m_revealedNativeConflict) {
                    m_revealedNativeConflict = false;
                    if (m_rec) m_rec->revealedForConflict.store(false);
                    if (!m_canceling && (m_saw100 || m_visualProgress >= 0.95f || wParam == 1)) {
                        ShowWindow(m_hwnd, SW_SHOW);
                    }
                }
                if (m_canceling) {
                    m_cancelFixed = true;
                    m_cancelFixedAt = GetTickCount64();
                } else if (m_saw100 || m_visualProgress >= 0.95f || wParam == 1) {
                    m_telem.progress = 1.0f;
                    m_visualProgress = 1.0f;
                    m_telem.speedMBs = 0.0f;
                    m_visualSpeed = 0.0f;
                    m_telem.etaText = L"Complete";
                    if (!m_reached100) {
                        m_reached100 = true;
                        m_reached100At = GetTickCount64();
                    }
                } else {
                    m_isClosing = true;
                }
                return 0;
            }
            case kMsgForceExit: {
                PostQuitMessage(0);
                return 0;
            }
            case WM_SIZE: {
                if (wParam == SIZE_MINIMIZED) {
                    m_isMinimized = true;
                } else if (m_isMinimized && (wParam == SIZE_RESTORED || wParam == SIZE_MAXIMIZED)) {
                    m_isMinimized = false;
                    m_isMinimizing = false;
                    m_minAnim = 0.0f;
                    m_openProgress = m_settings.enableAnimations ? 0.0f : 1.0f;
                    m_forceEdgeGlowRedraw = true;
                    CaptureMonitorSnapshotLive();
                    RenderAndPresent();
                }
                return 0;
            }
            case WM_MOUSEWHEEL: {
                int delta = GET_WHEEL_DELTA_WPARAM(wParam);
                if (IsModalActive()) {
                    if (delta < 0) {
                        if (m_modalScrollOffset + 4 < static_cast<int>(m_telem.modal.rows.size())) {
                            ++m_modalScrollOffset;
                        } else if (auto br = ResolveBridgeForModal()) {
                            br->reqModalCmd.store(8ULL);
                            br->SignalWake();
                        }
                    } else if (delta > 0) {
                        if (m_modalScrollOffset > 0) {
                            --m_modalScrollOffset;
                        } else if (auto br = ResolveBridgeForModal()) {
                            br->reqModalCmd.store(9ULL);
                            br->SignalWake();
                        }
                    }
                } else if (IsQueueMode() && m_telem.jobs.size() > 4) {
                    if (delta < 0 && m_queueScrollOffset + 4 < static_cast<int>(m_telem.jobs.size())) {
                        ++m_queueScrollOffset;
                    } else if (delta > 0 && m_queueScrollOffset > 0) {
                        --m_queueScrollOffset;
                    }
                }
                return 0;
            }
            case WM_MOUSEMOVE: {
                float mx = static_cast<float>(GET_X_LPARAM(lParam));
                float my = static_cast<float>(GET_Y_LPARAM(lParam));
                if (m_dragging) {
                    POINT cur;
                    GetCursorPos(&cur);
                    int nx = m_dragOrigWinX + (cur.x - m_dragStartMouse.x);
                    int ny = m_dragOrigWinY + (cur.y - m_dragStartMouse.y);
                    int minX = m_monRect.left - m_cardW / 2;
                    int maxX = m_monRect.right - m_cardW / 2;
                    int minY = m_monRect.top - m_shadowPad;
                    int maxY = m_monRect.bottom - 80;
                    m_winX = (max)(minX, (min)(maxX, nx));
                    m_winY = (max)(minY, (min)(maxY, ny));
                    SetWindowPos(hwnd, nullptr, m_winX, m_winY, 0, 0, SWP_NOSIZE | SWP_NOZORDER | SWP_NOACTIVATE);
                } else {
                    int rIdx = -1;
                    HitZone hz = HitTest(mx, my, rIdx);
                    m_hoverZone = hz;
                    m_hoverRowIdx = rIdx;
                    SetCursor(LoadCursorW(nullptr, reinterpret_cast<LPCWSTR>(
                                                       hz == HitZone::None ? IDC_ARROW : (hz == HitZone::HeaderDrag ? IDC_SIZEALL : IDC_HAND))));
                }
                return 0;
            }
            case WM_LBUTTONDOWN: {
                float mx = static_cast<float>(GET_X_LPARAM(lParam));
                float my = static_cast<float>(GET_Y_LPARAM(lParam));
                int rIdx = -1;
                HitZone hz = HitTest(mx, my, rIdx);
                if (hz == HitZone::HeaderDrag && m_settings.allowDragMove) {
                    m_dragging = true;
                    GetCursorPos(&m_dragStartMouse);
                    m_dragOrigWinX = m_winX;
                    m_dragOrigWinY = m_winY;
                    SetCapture(hwnd);
                } else if (hz == HitZone::QueueRowPause && rIdx >= 0 && rIdx < static_cast<int>(m_queueRows.size())) {
                    const auto& rl = m_queueRows[static_cast<size_t>(rIdx)];
                    if (auto br = ResolveBridgeForJob(rl.jobId)) {
                        br->reqPauseJobId.store(LookupRawJobId(rl.jobId));
                        br->reqPauseToggle.store(true);
                        br->SignalWake();
                    }
                    if (rl.jobIndex < m_telem.jobs.size()) {
                        m_telem.jobs[rl.jobIndex].isPaused = !m_telem.jobs[rl.jobIndex].isPaused;
                    }
                    SyncTaskbarProgress();
                    RenderAndPresent();
                } else if (hz == HitZone::QueueRowCancel && rIdx >= 0 && rIdx < static_cast<int>(m_queueRows.size()) && !m_canceling && !m_processComplete) {
                    m_pendingCancelJobId = m_queueRows[static_cast<size_t>(rIdx)].jobId;
                    m_cancelFocusIdx = 1;
                    m_cancelKeyFocus = false;
                    m_cancelConfirmOpen = true;
                } else if (hz == HitZone::QueueRowSelect && rIdx >= 0 && rIdx < static_cast<int>(m_queueRows.size())) {
                    m_selectedConflictJobId = m_queueRows[static_cast<size_t>(rIdx)].jobId;
                } else if (hz == HitZone::ModalGlobalSrc || hz == HitZone::ModalGlobalDst ||
                           hz == HitZone::ModalSkipSame || hz == HitZone::ModalContinue ||
                           hz == HitZone::ModalCancel || hz == HitZone::ModalRowSrc ||
                           hz == HitZone::ModalRowDst) {
                    int actCode = 0;
                    if (hz == HitZone::ModalGlobalSrc) actCode = 1;
                    else if (hz == HitZone::ModalGlobalDst) actCode = 2;
                    else if (hz == HitZone::ModalSkipSame) actCode = 3;
                    else if (hz == HitZone::ModalContinue) actCode = 4;
                    else if (hz == HitZone::ModalCancel) actCode = 5;
                    else if (hz == HitZone::ModalRowSrc) actCode = 6;
                    else if (hz == HitZone::ModalRowDst) actCode = 7;
                    if (actCode != 0) {
                        if (auto br = ResolveBridgeForModal()) {
                            uint64_t rVal = static_cast<uint64_t>(rIdx >= 0 ? rIdx : 0) & 0xFFFFULL;
                            uint64_t cmd = (static_cast<uint64_t>(actCode) & 0xFFFFULL) | (rVal << 16);
                            br->reqModalCmd.store(cmd);
                            br->SignalWake();
                        }
                    }
                } else if (hz == HitZone::PauseBtn && !m_processComplete) {
                    uint64_t leadId = !m_telem.jobs.empty() ? m_telem.jobs[0].jobId : 0;
                    if (auto br = ResolveBridgeForJob(leadId)) {
                        br->reqPauseJobId.store(0);
                        br->reqPauseToggle.store(true);
                        br->SignalWake();
                    }
                    m_telem.isPaused = !m_telem.isPaused;
                    SyncTaskbarProgress();
                    RenderAndPresent();
                } else if (hz == HitZone::MinimizeBtn) {
                    if (m_processComplete) {
                        m_isClosing = true;
                        m_cancelConfirmOpen = false;
                        if (!m_nativeEnded) {
                            DetachNativeSession(m_rec);
                        }
                    } else if (!m_isMinimizing) {
                        m_isMinimizing = true;
                    }
                } else if (hz == HitZone::MoreDetailsBtn) {
                    m_detailsOpen = !m_detailsOpen;
                } else if (hz == HitZone::CancelBtn && !m_canceling && !m_processComplete) {
                    m_pendingCancelJobId = 0;
                    m_cancelFocusIdx = 1;
                    m_cancelKeyFocus = false;
                    m_cancelConfirmOpen = true;
                } else if (hz == HitZone::ConfirmCancelNo) {
                    m_pendingCancelJobId = 0;
                    m_cancelConfirmOpen = false;
                    m_cancelKeyFocus = false;
                } else if (hz == HitZone::ConfirmCancelYes && !m_canceling) {
                    ExecuteConfirmedCancel();
                } else if (hz == HitZone::ConflictPrimaryBtn || hz == HitZone::ConflictSkipBtn ||
                           hz == HitZone::ConflictRetryBtn || hz == HitZone::ConflictDecideBtn) {
                    int actCode = 2;
                    if (hz == HitZone::ConflictPrimaryBtn) actCode = 1;
                    else if (hz == HitZone::ConflictRetryBtn) actCode = 3;
                    else if (hz == HitZone::ConflictDecideBtn) actCode = 4;
                    uint64_t targetId = (IsQueueMode() && m_queueConflictJobId != 0)
                        ? m_queueConflictJobId
                        : (!m_telem.jobs.empty() ? m_telem.jobs[0].jobId : 0);
                    if (auto br = ResolveBridgeForJob(targetId)) {
                        br->reqConflictJobId.store(IsQueueMode() ? LookupRawJobId(targetId) : 0);
                        br->reqConflictAction.store(actCode);
                        br->SignalWake();
                    }
                }
                return 0;
            }
            case WM_KEYDOWN: {
                if (m_cancelConfirmOpen) {
                    if (wParam == VK_ESCAPE) {
                        m_pendingCancelJobId = 0;
                        m_cancelConfirmOpen = false;
                        m_cancelKeyFocus = false;
                    } else if (wParam == VK_TAB || wParam == VK_LEFT || wParam == VK_RIGHT) {
                        m_cancelKeyFocus = true;
                        m_cancelFocusIdx = (m_cancelFocusIdx == 0) ? 1 : 0;
                    } else if ((wParam == VK_RETURN || wParam == VK_SPACE) && !m_canceling) {
                        if (m_cancelFocusIdx == 1) {
                            m_pendingCancelJobId = 0;
                            m_cancelConfirmOpen = false;
                            m_cancelKeyFocus = false;
                        } else {
                            ExecuteConfirmedCancel();
                        }
                    }
                    return 0;
                }
                break;
            }
            case WM_LBUTTONUP: {
                if (m_dragging) {
                    m_dragging = false;
                    ReleaseCapture();
                }
                return 0;
            }
            case WM_CLOSE: {
                if (m_processComplete) {
                    m_isClosing = true;
                    DetachNativeSession(m_rec);
                } else if (!m_canceling) {
                    m_pendingCancelJobId = 0;
                    m_cancelFocusIdx = 1;
                    m_cancelKeyFocus = false;
                    m_cancelConfirmOpen = true;
                }
                return 0;
            }
        }
        return DefWindowProcW(hwnd, msg, wParam, lParam);
    }

public:
    static LRESULT CALLBACK WndProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam) {
        DialogOverlay* self = nullptr;
        if (msg == WM_NCCREATE) {
            auto* cs = reinterpret_cast<CREATESTRUCTW*>(lParam);
            self = reinterpret_cast<DialogOverlay*>(cs->lpCreateParams);
            SetWindowLongPtrW(hwnd, GWLP_USERDATA, reinterpret_cast<LONG_PTR>(self));
        } else {
            self = reinterpret_cast<DialogOverlay*>(GetWindowLongPtrW(hwnd, GWLP_USERDATA));
        }
        if (self) {
            return self->HandleMsg(hwnd, msg, wParam, lParam);
        }
        return DefWindowProcW(hwnd, msg, wParam, lParam);
    }
};

DWORD WINAPI OverlaySessionThreadProc(LPVOID param) {
    struct StartArg {
        std::shared_ptr<SessionRecord> rec;
    };
    std::unique_ptr<StartArg> arg(reinterpret_cast<StartArg*>(param));
    ModSettings snap = GetSettingsSnapshot();
    DialogOverlay overlay(arg->rec, snap);
    overlay.RunLoop();

    {
        std::lock_guard<std::mutex> lk(g_sessionsMutex);
        auto it = g_sessions.find(arg->rec->nativeHwnd);
        if (it != g_sessions.end() && it->second == arg->rec) {
            g_sessions.erase(it);
        }
    }
    return 0;
}

bool IsTargetOperationStatusWindow(HWND hwnd) {
    if (!hwnd || !IsWindow(hwnd) || !IsWindowVisible(hwnd)) return false;
    if (GetWindowLongPtrW(hwnd, GWL_STYLE) & WS_CHILD) return false;

    DWORD pid = 0;
    GetWindowThreadProcessId(hwnd, &pid);
    if (pid != GetCurrentProcessId()) return false;

    wchar_t cls[64] = {};
    if (GetClassNameW(hwnd, cls, 64) == 0) return false;
    if (wcscmp(cls, L"OperationStatusWindow") != 0) return false;

    RECT rc = {};
    if (!GetWindowRect(hwnd, &rc)) return false;
    return (rc.right - rc.left) >= 120 && (rc.bottom - rc.top) >= 80;
}

void TryAttachOperationWindow(HWND hwnd) {
    if (g_unloading.load() || !IsTargetOperationStatusWindow(hwnd)) return;

    std::shared_ptr<SessionRecord> secondaryRec;
    HWND masterTarget = nullptr;
    std::shared_ptr<SessionRecord> pendingSuppressRec;
    {
        std::lock_guard<std::mutex> lk(g_sessionsMutex);
        for (auto it = g_overlayThreads.begin(); it != g_overlayThreads.end();) {
            if (WaitForSingleObject(*it, 0) == WAIT_OBJECT_0) {
                CloseHandle(*it);
                it = g_overlayThreads.erase(it);
            } else {
                ++it;
            }
        }
        for (auto it = g_workerThreads.begin(); it != g_workerThreads.end();) {
            if (WaitForSingleObject(*it, 0) == WAIT_OBJECT_0) {
                CloseHandle(*it);
                it = g_workerThreads.erase(it);
            } else {
                ++it;
            }
        }
        if (g_sessions.find(hwnd) != g_sessions.end()) return;

        if (g_masterOverlayHwnd && IsWindow(g_masterOverlayHwnd) && g_masterAcceptingJobs) {
            masterTarget = g_masterOverlayHwnd;
            secondaryRec = std::make_shared<SessionRecord>();
            secondaryRec->nativeHwnd = hwnd;
            secondaryRec->overlayHwnd.store(masterTarget);
            g_sessions.emplace(hwnd, secondaryRec);
        } else if (g_masterSpawning) {
            pendingSuppressRec = std::make_shared<SessionRecord>();
            pendingSuppressRec->nativeHwnd = hwnd;
            g_sessions.emplace(hwnd, pendingSuppressRec);
            g_pendingAttachQueue.push_back(hwnd);
        } else {
            auto rec = std::make_shared<SessionRecord>();
            rec->nativeHwnd = hwnd;
            rec->slotIndex = 0;

            struct StartArg {
                std::shared_ptr<SessionRecord> rec;
            };
            auto* arg = new StartArg{rec};
            g_masterSpawning = true;
            HANDLE th = CreateThread(nullptr, 0, OverlaySessionThreadProc, arg, 0, nullptr);
            if (!th) {
                g_masterSpawning = false;
                delete arg;
                return;
            }
            g_overlayThreads.push_back(th);
            g_sessions.emplace(hwnd, std::move(rec));
        }
    }

    if (secondaryRec && masterTarget) {
        AttachSecondaryNativeSource(hwnd, masterTarget, secondaryRec);
    } else if (pendingSuppressRec) {
        SuppressNativeWindowVisual(pendingSuppressRec);
    }
}

void SuppressConflictModalImmediately(HWND hwnd, bool requireVisible) {
    if (!IsConflictModalCandidate(hwnd, requireVisible)) return;
    std::vector<std::shared_ptr<SharedNativeBridge>> bridges;
    {
        std::lock_guard<std::mutex> lk(g_sessionsMutex);
        if (!g_masterOverlayHwnd || !IsWindow(g_masterOverlayHwnd)) return;
        if (g_preSavedExStyles.find(hwnd) == g_preSavedExStyles.end()) {
            g_preSavedExStyles[hwnd] = GetWindowLongPtrW(hwnd, GWL_EXSTYLE);
        }
        for (const auto& kv : g_nativeSources) {
            if (kv.second && kv.second->alive && kv.second->bridge) {
                bridges.push_back(kv.second->bridge);
            }
        }
    }
    ApplyNativeVisualSuppression(hwnd);
    for (const auto& b : bridges) {
        b->SignalWake();
    }
}

void CALLBACK WinEventCallback(HWINEVENTHOOK, DWORD event, HWND hwnd, LONG idObject, LONG idChild, DWORD, DWORD) {
    if (g_unloading.load()) return;
    if (idObject == OBJID_WINDOW && idChild == CHILDID_SELF && event == EVENT_OBJECT_SHOW) {
        TryAttachOperationWindow(hwnd);
        SuppressConflictModalImmediately(hwnd, true);
    }
}

BOOL CALLBACK EnumScanProc(HWND hwnd, LPARAM) {
    TryAttachOperationWindow(hwnd);
    return !g_unloading.load();
}

DWORD WINAPI WatcherThreadProc(LPVOID) {
    g_watcherTid = GetCurrentThreadId();
    HWINEVENTHOOK hookShow = SetWinEventHook(
        EVENT_OBJECT_SHOW, EVENT_OBJECT_SHOW, nullptr,
        WinEventCallback, GetCurrentProcessId(), 0, WINEVENT_OUTOFCONTEXT);

    EnumWindows(EnumScanProc, 0);

    MSG msg;
    while (!g_unloading.load()) {
        while (PeekMessageW(&msg, nullptr, 0, 0, PM_REMOVE)) {
            if (msg.message == WM_QUIT) {
                if (hookShow) UnhookWinEvent(hookShow);
                return 0;
            }
            if (msg.message == kMsgAttachNow) {
                TryAttachOperationWindow(reinterpret_cast<HWND>(msg.wParam));
                continue;
            }
            TranslateMessage(&msg);
            DispatchMessageW(&msg);
        }
        if (g_unloading.load()) break;

        if (!g_stopEvent) break;
        DWORD waitRes = MsgWaitForMultipleObjects(1, &g_stopEvent, FALSE, INFINITE, QS_ALLINPUT);
        if (waitRes == WAIT_OBJECT_0 || waitRes == WAIT_FAILED || g_unloading.load()) break;
    }

    if (hookShow) UnhookWinEvent(hookShow);
    return 0;
}

BOOL WINAPI Hook_ShowWindow(HWND hwnd, int nCmdShow) {
    bool reassertOpSuppress = false;
    bool isConflictModal = false;
    if (!g_unloading.load() && nCmdShow != SW_HIDE && hwnd && IsWindow(hwnd)) {
        wchar_t cls[64] = {};
        if (GetClassNameW(hwnd, cls, 64) > 0) {
            if (wcscmp(cls, L"OperationStatusWindow") == 0) {
                bool revealed = false;
                {
                    std::lock_guard<std::mutex> lk(g_sessionsMutex);
                    auto it = g_sessions.find(hwnd);
                    if (it != g_sessions.end() && it->second && it->second->revealedForConflict.load()) {
                        revealed = true;
                    }
                }
                if (!revealed) {
                    reassertOpSuppress = true;
                    LONG_PTR ex = GetWindowLongPtrW(hwnd, GWL_EXSTYLE);
                    {
                        std::lock_guard<std::mutex> lk(g_sessionsMutex);
                        if (g_preSavedExStyles.find(hwnd) == g_preSavedExStyles.end()) {
                            g_preSavedExStyles[hwnd] = ex;
                        }
                    }
                    ApplyNativeVisualSuppression(hwnd);
                }
            } else if (wcscmp(cls, L"#32770") == 0) {
                isConflictModal = true;
                SuppressConflictModalImmediately(hwnd, false);
            }
        }
    }
    BOOL ok = g_origShowWindow(hwnd, nCmdShow);
    if (reassertOpSuppress && !g_unloading.load() && IsWindow(hwnd)) {
        ApplyNativeVisualSuppression(hwnd);
        if (g_watcherTid != 0) {
            PostThreadMessageW(g_watcherTid, kMsgAttachNow, reinterpret_cast<WPARAM>(hwnd), 0);
        }
    } else if (isConflictModal && !g_unloading.load() && IsWindow(hwnd)) {
        SuppressConflictModalImmediately(hwnd, false);
    }
    return ok;
}

BOOL WINAPI Hook_SetWindowPos(HWND hWnd, HWND hWndInsertAfter, int X, int Y, int cx, int cy, UINT uFlags) {
    if (t_inOurSwp || g_unloading.load() || !hWnd || !IsWindow(hWnd) || (uFlags & SWP_HIDEWINDOW)) {
        return g_origSetWindowPos(hWnd, hWndInsertAfter, X, Y, cx, cy, uFlags);
    }

    auto savePosIfOnScreen = [&](HWND target) {
        POINT orig = {};
        bool haveOrig = false;
        if (!(uFlags & SWP_NOMOVE) && X > -20000 && Y > -20000) {
            orig = POINT{X, Y};
            haveOrig = true;
        } else {
            RECT curRc = {};
            if (GetWindowRect(target, &curRc) && curRc.left > -20000 && curRc.top > -20000) {
                orig = POINT{curRc.left, curRc.top};
                haveOrig = true;
            }
        }
        if (haveOrig) {
            std::lock_guard<std::mutex> lk(g_sessionsMutex);
            if (g_preSavedPositions.find(target) == g_preSavedPositions.end()) {
                g_preSavedPositions[target] = orig;
            }
        }
    };

    wchar_t cls[64] = {};
    if (GetClassNameW(hWnd, cls, 64) > 0) {
        const bool showing = ((uFlags & SWP_SHOWWINDOW) != 0);
        if (wcscmp(cls, L"OperationStatusWindow") == 0) {
            bool tracked = false;
            bool revealed = false;
            bool preSuppressed = false;
            {
                std::lock_guard<std::mutex> lk(g_sessionsMutex);
                auto it = g_sessions.find(hWnd);
                if (it != g_sessions.end() && it->second) {
                    tracked = true;
                    revealed = it->second->revealedForConflict.load();
                }
                preSuppressed = (g_preSavedExStyles.find(hWnd) != g_preSavedExStyles.end());
            }
            if (!revealed && (tracked || preSuppressed || showing)) {
                savePosIfOnScreen(hWnd);
                if (!preSuppressed) {
                    LONG_PTR ex = GetWindowLongPtrW(hWnd, GWL_EXSTYLE);
                    std::lock_guard<std::mutex> lk(g_sessionsMutex);
                    if (g_preSavedExStyles.find(hWnd) == g_preSavedExStyles.end()) {
                        g_preSavedExStyles[hWnd] = ex;
                    }
                }
                X = -32000;
                Y = -32000;
                uFlags &= ~SWP_NOMOVE;

                ApplyNativeVisualSuppression(hWnd);
                BOOL ok = CallOrigSetWindowPos(hWnd, hWndInsertAfter, X, Y, cx, cy, uFlags);
                if (!g_unloading.load() && IsWindow(hWnd)) {
                    ApplyNativeVisualSuppression(hWnd);
                    if (showing && g_watcherTid != 0) {
                        PostThreadMessageW(g_watcherTid, kMsgAttachNow, reinterpret_cast<WPARAM>(hWnd), 0);
                    }
                }
                return ok;
            }
        } else if (wcscmp(cls, L"#32770") == 0 && IsConflictModalCandidate(hWnd, false)) {
            bool preSuppressed = false;
            {
                std::lock_guard<std::mutex> lk(g_sessionsMutex);
                preSuppressed = (g_preSavedExStyles.find(hWnd) != g_preSavedExStyles.end());
            }
            const bool isVis = (IsWindowVisible(hWnd) != FALSE);
            if (showing || isVis || preSuppressed) {
                savePosIfOnScreen(hWnd);
                if (!preSuppressed) {
                    LONG_PTR ex = GetWindowLongPtrW(hWnd, GWL_EXSTYLE);
                    std::lock_guard<std::mutex> lk(g_sessionsMutex);
                    if (g_preSavedExStyles.find(hWnd) == g_preSavedExStyles.end()) {
                        g_preSavedExStyles[hWnd] = ex;
                    }
                }
                X = -32000;
                Y = -32000;
                uFlags &= ~SWP_NOMOVE;

                if (showing || isVis) {
                    SuppressConflictModalImmediately(hWnd, false);
                }
                BOOL ok = CallOrigSetWindowPos(hWnd, hWndInsertAfter, X, Y, cx, cy, uFlags);
                if ((showing || isVis) && !g_unloading.load() && IsWindow(hWnd)) {
                    SuppressConflictModalImmediately(hWnd, false);
                }
                return ok;
            }
        }
    }
    return g_origSetWindowPos(hWnd, hWndInsertAfter, X, Y, cx, cy, uFlags);
}

bool HandleEnthusiastModeRead(LPCWSTR lpValueName, LPDWORD lpType, PVOID pvData, LPDWORD pcbData, LSTATUS& outStatus) {
    if (g_unloading.load() || !lpValueName || _wcsicmp(lpValueName, L"EnthusiastMode") != 0) {
        return false;
    }
    if (lpType) *lpType = REG_DWORD;
    if (!pvData) {
        if (pcbData) *pcbData = sizeof(DWORD);
        outStatus = ERROR_SUCCESS;
        return true;
    }
    if (!pcbData || *pcbData < sizeof(DWORD)) {
        if (pcbData) *pcbData = sizeof(DWORD);
        outStatus = ERROR_MORE_DATA;
        return true;
    }
    *reinterpret_cast<DWORD*>(pvData) = 1u;
    *pcbData = sizeof(DWORD);
    outStatus = ERROR_SUCCESS;
    return true;
}

LSTATUS WINAPI Hook_RegQueryValueExW(HKEY hKey, LPCWSTR lpValueName, LPDWORD lpReserved,
                                     LPDWORD lpType, LPBYTE lpData, LPDWORD lpcbData) {
    LSTATUS st = ERROR_SUCCESS;
    if (HandleEnthusiastModeRead(lpValueName, lpType, lpData, lpcbData, st)) {
        return st;
    }
    return g_origRegQueryValueExW(hKey, lpValueName, lpReserved, lpType, lpData, lpcbData);
}

LONG WINAPI Hook_RegGetValueW(HKEY hKey, LPCWSTR lpSubKey, LPCWSTR lpValue,
                              DWORD dwFlags, LPDWORD pdwType, PVOID pvData, LPDWORD pcbData) {
    LSTATUS st = ERROR_SUCCESS;
    if (HandleEnthusiastModeRead(lpValue, pdwType, pvData, pcbData, st)) {
        return st;
    }
    return g_origRegGetValueW(hKey, lpSubKey, lpValue, dwFlags, pdwType, pvData, pcbData);
}

} // namespace

// Windhawk Lifecycle Entrypoints
BOOL Wh_ModInit() {
    LoadSettings();
    g_unloading.store(false);

    if (!WindhawkUtils::SetFunctionHook(ShowWindow, Hook_ShowWindow, &g_origShowWindow)) {
        return FALSE;
    }
    WindhawkUtils::SetFunctionHook(SetWindowPos, Hook_SetWindowPos, &g_origSetWindowPos);

    HMODULE hRegDll = GetModuleHandleW(L"kernelbase.dll");
    if (!hRegDll) hRegDll = GetModuleHandleW(L"advapi32.dll");
    if (hRegDll) {
        if (auto pQuery = reinterpret_cast<RegQueryValueExW_t>(GetProcAddress(hRegDll, "RegQueryValueExW"))) {
            WindhawkUtils::SetFunctionHook(pQuery, Hook_RegQueryValueExW, &g_origRegQueryValueExW);
        }
        if (auto pGet = reinterpret_cast<RegGetValueW_t>(GetProcAddress(hRegDll, "RegGetValueW"))) {
            WindhawkUtils::SetFunctionHook(pGet, Hook_RegGetValueW, &g_origRegGetValueW);
        }
    }

    HMODULE hMod = nullptr;
    GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS | GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
                       reinterpret_cast<LPCWSTR>(&DialogOverlay::WndProc), &hMod);

    {
        Gdiplus::GdiplusStartupInput gdiIn;
        ULONG_PTR gdiTok = 0;
        if (Gdiplus::GdiplusStartup(&gdiTok, &gdiIn, nullptr) == Gdiplus::Ok) {
            int cxBig = GetSystemMetrics(SM_CXICON);
            int cxSmall = GetSystemMetrics(SM_CXSMICON);
            g_hIconBig = CreateMcdTaskbarIcon(cxBig > 0 ? cxBig : 32);
            g_hIconSmall = CreateMcdTaskbarIcon(cxSmall > 0 ? cxSmall : 16);
            Gdiplus::GdiplusShutdown(gdiTok);
        }
    }

    WNDCLASSEXW wc = {};
    wc.cbSize = sizeof(wc);
    wc.lpfnWndProc = &DialogOverlay::WndProc;
    wc.hInstance = hMod;
    wc.hIcon = g_hIconBig;
    wc.hIconSm = g_hIconSmall;
    wc.hCursor = LoadCursorW(nullptr, reinterpret_cast<LPCWSTR>(IDC_ARROW));
    wc.lpszClassName = kOverlayClassName;
    g_overlayClassAtom = RegisterClassExW(&wc);

    WNDCLASSEXW wcToast = {};
    wcToast.cbSize = sizeof(wcToast);
    wcToast.lpfnWndProc = &NotificationToastOverlay::WndProc;
    wcToast.hInstance = hMod;
    wcToast.hCursor = LoadCursorW(nullptr, reinterpret_cast<LPCWSTR>(IDC_ARROW));
    wcToast.lpszClassName = kToastClassName;
    g_toastClassAtom = RegisterClassExW(&wcToast);

    WNDCLASSEXW wcGlow = {};
    wcGlow.cbSize = sizeof(wcGlow);
    wcGlow.lpfnWndProc = &DefWindowProcW;
    wcGlow.hInstance = hMod;
    wcGlow.hCursor = LoadCursorW(nullptr, reinterpret_cast<LPCWSTR>(IDC_ARROW));
    wcGlow.lpszClassName = kEdgeGlowClassName;
    g_edgeGlowClassAtom = RegisterClassExW(&wcGlow);

    g_stopEvent = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    g_watcherThread = CreateThread(nullptr, 0, WatcherThreadProc, nullptr, 0, &g_watcherTid);
    return g_watcherThread != nullptr ? TRUE : FALSE;
}

void Wh_ModBeforeUninit() {
    g_unloading.store(true);
    if (g_stopEvent) SetEvent(g_stopEvent);
    if (g_watcherTid != 0) PostThreadMessageW(g_watcherTid, WM_QUIT, 0, 0);
}

void Wh_ModUninit() {
    g_unloading.store(true);
    if (g_stopEvent) SetEvent(g_stopEvent);
    if (g_watcherTid != 0) PostThreadMessageW(g_watcherTid, WM_QUIT, 0, 0);

    if (g_watcherThread) {
        WaitThreadPumpSentMessages(g_watcherThread);
        CloseHandle(g_watcherThread);
        g_watcherThread = nullptr;
        g_watcherTid = 0;
    }

    std::vector<std::shared_ptr<SessionRecord>> active;
    std::vector<HWND> overlays;
    std::vector<HWND> toasts;
    std::vector<HANDLE> threadHandles;
    std::vector<HANDLE> workerHandles;
    std::map<HWND, LONG_PTR> leftoverPreStyles;
    {
        std::lock_guard<std::mutex> lk(g_sessionsMutex);
        g_masterOverlayHwnd = nullptr;
        g_masterAcceptingJobs = false;
        g_masterSpawning = false;
        g_pendingAttachQueue.clear();
        for (auto& kv : g_nativeSources) {
            if (kv.second) {
                kv.second->alive = false;
                if (kv.second->bridge) {
                    kv.second->bridge->stopWorker.store(true);
                    kv.second->bridge->SignalWake();
                }
            }
        }
        for (auto& kv : g_sessions) {
            active.push_back(kv.second);
        }
        for (auto& kv : g_activeOverlays) {
            overlays.push_back(kv.first);
        }
        toasts = g_activeToasts;
        threadHandles = std::move(g_overlayThreads);
        g_overlayThreads.clear();
        workerHandles = std::move(g_workerThreads);
        g_workerThreads.clear();
        leftoverPreStyles = std::move(g_preSavedExStyles);
        g_preSavedExStyles.clear();
    }

    for (auto& rec : active) {
        HWND ov = rec->overlayHwnd.load();
        if (ov && IsWindow(ov)) {
            PostMessageW(ov, kMsgForceExit, 0, 0);
        }
    }
    for (HWND ov : overlays) {
        if (ov && IsWindow(ov)) {
            PostMessageW(ov, kMsgForceExit, 0, 0);
        }
    }
    for (HWND th : toasts) {
        if (th && IsWindow(th)) {
            PostMessageW(th, kMsgForceExit, 0, 0);
        }
    }

    for (HANDLE h : workerHandles) {
        WaitThreadPumpSentMessages(h);
        CloseHandle(h);
    }
    for (HANDLE h : threadHandles) {
        WaitThreadPumpSentMessages(h);
        CloseHandle(h);
    }

    for (auto& rec : active) {
        RestoreNativeWindowState(rec);
        leftoverPreStyles.erase(rec->nativeHwnd);
    }
    for (const auto& kv : leftoverPreStyles) {
        HWND hwnd = kv.first;
        if (hwnd && IsWindow(hwnd)) {
            RemoveNativeVisualSuppression(hwnd, kv.second, true);
        }
    }
    std::map<HWND, POINT> leftoverPrePositions;
    {
        std::lock_guard<std::mutex> lk(g_sessionsMutex);
        leftoverPrePositions = std::move(g_preSavedPositions);
        g_preSavedPositions.clear();
    }
    for (const auto& kv : leftoverPrePositions) {
        HWND hwnd = kv.first;
        if (!hwnd || !IsWindow(hwnd)) continue;
        RECT curRc = {};
        if (GetWindowRect(hwnd, &curRc) && (curRc.left <= -20000 || curRc.top <= -20000)) {
            const bool sameThread = (GetWindowThreadProcessId(hwnd, nullptr) == GetCurrentThreadId());
            CallOrigSetWindowPos(hwnd, nullptr, kv.second.x, kv.second.y, 0, 0,
                                 SWP_NOSIZE | SWP_NOZORDER | SWP_NOACTIVATE |
                                     (sameThread ? 0u : SWP_ASYNCWINDOWPOS));
        }
    }

    if (g_stopEvent) {
        CloseHandle(g_stopEvent);
        g_stopEvent = nullptr;
    }

    {
        std::lock_guard<std::mutex> lk(g_sessionsMutex);
        g_nativeSources.clear();
        g_sessions.clear();
        g_activeOverlays.clear();
        g_activeToasts.clear();
        g_preSavedExStyles.clear();
        g_preSavedPositions.clear();
        g_ignoredModalHwnds.clear();
    }

    HMODULE hMod = nullptr;
    GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS | GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
                       reinterpret_cast<LPCWSTR>(&DialogOverlay::WndProc), &hMod);
    if (g_overlayClassAtom) {
        UnregisterClassW(kOverlayClassName, hMod);
        g_overlayClassAtom = 0;
    }
    if (g_toastClassAtom) {
        UnregisterClassW(kToastClassName, hMod);
        g_toastClassAtom = 0;
    }
    if (g_edgeGlowClassAtom) {
        UnregisterClassW(kEdgeGlowClassName, hMod);
        g_edgeGlowClassAtom = 0;
    }
    if (g_hIconBig) {
        DestroyIcon(g_hIconBig);
        g_hIconBig = nullptr;
    }
    if (g_hIconSmall) {
        DestroyIcon(g_hIconSmall);
        g_hIconSmall = nullptr;
    }
}

void Wh_ModSettingsChanged() {
    LoadSettings();
    std::lock_guard<std::mutex> lk(g_sessionsMutex);
    for (auto& kv : g_sessions) {
        HWND ov = kv.second->overlayHwnd.load();
        if (ov && IsWindow(ov)) {
            PostMessageW(ov, kMsgSettingsReload, 0, 0);
        }
    }
    for (auto& kv : g_activeOverlays) {
        if (kv.first && IsWindow(kv.first)) {
            PostMessageW(kv.first, kMsgSettingsReload, 0, 0);
        }
    }
}

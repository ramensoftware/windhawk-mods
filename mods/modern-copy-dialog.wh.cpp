// ==WindhawkMod==
// @id              modern-copy-dialog
// @name            MCD | Modern Copy Dialog for Windows 11
// @description     Replaces the stock Windows 11 File Copy Dialog UI at 90 FPS without cutting native copy, move, delete, pause, minimize, cancel, or conflict functions, with 4 themes (Smooth Glass Light/Dark, Legacy, Bright) and 11 continuous animated progress bars.
// @version         1.0.0
// @author          darkostepbro
// @github          https://github.com/darkostepbro
// @license         GPL-3.0
// @architecture    x86-64
// @include         explorer.exe
// @compilerOptions -lgdi32 -luser32 -lgdiplus -ld2d1 -ldwrite -lole32 -loleaut32
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# MCD | Modern Copy Dialog for Windows 11

Modernizes the Windows 11 File Explorer transfer dialog (`OperationStatusWindow`) with
a **90 FPS** rendering pipeline (`GDI+` + `Direct2D` + `DirectWrite`) and **frosted glass backdrop blur**
while preserving **100% of Windows' native file operation functionality** underneath.

## Themes & Preview

### 1. Smooth Glass (Dark)
Sleek macOS-style translucent dark glass with frosted glass backdrop blur, specular bevel rim, and glass pills.

![Smooth Glass Dark](https://raw.githubusercontent.com/darkostepbro/Windhawk-mods/main/MCD/assets/smooth-glass-dark.png)

### 2. Smooth Glass (Light)
True translucent macOS light frosted glass with live backdrop luminosity, top specular sheen, cool bottom bounce, and high-contrast ink.

![Smooth Glass Light](https://raw.githubusercontent.com/darkostepbro/Windhawk-mods/main/MCD/assets/smooth-glass-light.png)

### 3. Legacy
Deep obsidian matte window (`#14161B`) with subtle hairline edges and crisp Fluent blue accents.

![Legacy](https://raw.githubusercontent.com/darkostepbro/Windhawk-mods/main/MCD/assets/legacy.png)

### 4. Bright
Clean frosted light Acrylic window with bright daytime legibility and sharp visual hierarchy.

![Bright](https://raw.githubusercontent.com/darkostepbro/Windhawk-mods/main/MCD/assets/bright.png)

### 5. Liquid bar Smooth RGB
Prismatic RGB border progress wrapping counter-clockwise from top-center with a 10% soft outer glow and a smooth looping Siri aurora center pill.

![Liquid bar Smooth RGB](https://raw.githubusercontent.com/darkostepbro/Windhawk-mods/main/MCD/assets/liquid-bar-rgb.png)

## 11 Continuous Loading Bars (`0% -> 100%`)
1. **Classic bar**: Dark-to-white smooth horizontal gradient with soft head glow.
2. **Shiny**: Ultra-slim recessed capsule with luminous fill and 4-point tip flare.
3. **Liquid bar Smooth RGB**: Prismatic RGB outer window border progress (`0% -> 100%`) with 10% soft outer glow and a looping Siri aurora center pill.
4. **Green Flash**: Pitch-black pill track with neon emerald fill, inline `%` lightning badge, and `~ETA`.
5. **Fun - Galaxy**: Cosmic 4-row dot matrix with twinkling stars and drifting motes.
6. **Fun - Singularity**: Gravitational distortion field and bright horizon core.
7. **Fun - Aurora**: Sweeping cyan-emerald aurora curtains across dot columns.
8. **Fun - Starfall**: Violet cosmic gradient with diagonally falling meteors.
9. **Fun - Pixel Comet**: Blue-teal icy streak trails with glinting pixels.
10. **Fun - Supernova**: Vibrant magenta shockwave rings and radial starburst flare.
11. **Fun - Eureka**: Deep electric ocean matrix with rising bubbles and effervescent crest.

## Key Features & Native Preservations
- **Instant Suppression (0ms Intercept):** Hooks `ShowWindow` cleanly so stock Windows copy dialogs never flash before the modern overlay appears.
- **Minimize vs Cancel Separation:** Top-right **Minimize (`-`)** minimizes the dialog to the Windows Taskbar while copying continues with live `ITaskbarList3` taskbar progress. **Cancel** opens an `"Are you sure you want to cancel?"` confirmation popup (`Ok` / `No`) and triggers a full dark blur overlay displaying `"Canceling..."` until Windows stops the operation.
- **Safe Completion & Auto-Close:** Waits until Windows actually finishes the transfer (`OperationStatusWindow` closes/hides), holds cleanly for 2 seconds, then transitions to `Process Complete!`, `Total : [N]`, drops `Always on Top`, and closes automatically after your configured delay (1-10s, default 2s), or stays open until clicking Exit (`x`) if **Auto-Close When Complete** is disabled.
- **Native Pause / Resume & Preserved Explorer Preferences:** Synced with `OperationStatusWindow` via UI Automation (`IUIAutomationTogglePattern` / `IUIAutomationInvokePattern`). Virtualizes `EnthusiastMode` reads in memory so native transfer details stay accessible while MCD runs without modifying Explorer's saved registry preference.
- **Live Conflict & Locked-File Bridge:** Intercepts simple `"Replace or skip"` and `"Try Again / Cancel"` prompts inside the modern dialog using real native button labels, and automatically reveals the native Windows dialog once for multi-item decisions, UAC elevation, or any unmapped prompt.
- **Safe Unload & Pooling Stability:** Safely detaches pooled Explorer HWNDs across repeated transfers and restores active windows cleanly when disabling the mod.

## Comparison With Similar Mods
- **file-operation-styler** restyles the stock `OperationStatusWindow` in place (with its circular progress indicator, glass/acrylic effects, and speed graph) while leaving all prompts to the native dialog.
- **copy-progress-styles** focuses on styling the stock progress bar itself.
- **MCD** takes a standalone layered-overlay approach (`GDI+` + `Direct2D` + `DirectWrite` via `UpdateLayeredWindow`) to provide a unified custom card architecture with macOS-style Light/Dark frosted glass optics, inline cancel confirmation, inline conflict buttons, and a counter-clockwise prismatic border + aurora center pill (`Liquid bar Smooth RGB`).

## Credits
Created & maintained by **[darkostepbro](https://github.com/darkostepbro)** (`github.com/darkostepbro`).
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- theme: "smoothGlassDark"
  $name: "Dialog Theme"
  $description: "Choose the visual theme for MCD | Modern Copy Dialog."
  $options:
    - "smoothGlassLight": "1. Smooth Glass (Light)"
    - "smoothGlassDark": "2. Smooth Glass (Dark)"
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
- transparentBackground: "40"
  $name: "Glass Transparency (%)"
  $description: "Adjust backdrop transparency intensity for Smooth Glass and Bright themes."
  $options:
    - "20": "20% (Richer tint)"
    - "40": "40% (Balanced default)"
    - "60": "60% (Clearer blur)"
    - "80": "80% (Maximum clarity)"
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
- autoCloseOnComplete: true
  $name: "Auto-Close When Complete"
  $description: "Automatically close the overlay after showing 'Process Complete!' (disable to keep it open until you click Close)."
- autoCloseDelaySec: 2
  $name: "Auto-Close Delay (seconds)"
  $description: "Seconds to display 'Process Complete!' before closing automatically (1 to 10)."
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
#include <string>
#include <vector>

using std::max;
using std::min;

#include <windows.h>
#include <windowsx.h>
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
static constexpr PROPERTYID kUiaHelpTextPropId = 30013;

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
    SmoothGlassLight = 0,
    SmoothGlassDark = 1,
    Legacy = 2,
    Bright = 3,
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
    DialogTheme theme = DialogTheme::SmoothGlassDark;
    BarTheme barTheme = BarTheme::GreenFlash;
    int transparentPercent = 40;
    std::wstring customFont = L"Google Sans";
    bool defaultExpanded = false;
    bool allowDragMove = true;
    bool enableAnimations = true;
    bool autoCloseOnComplete = true;
    int autoCloseDelaySec = 2;
};

enum class ConflictKind {
    None = 0,
    ReplaceOrSkip,
    FileInUseOrError,
    NativeComplexFallback,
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

struct SessionRecord {
    HWND nativeHwnd = nullptr;
    std::atomic<HWND> overlayHwnd{nullptr};
    std::atomic<LONG_PTR> origExStyle{0};
    std::atomic<bool> exStyleSaved{false};
    std::atomic<bool> revealedForConflict{false};
    int slotIndex = 0;
};

std::mutex g_sessionsMutex;
std::map<HWND, std::shared_ptr<SessionRecord>> g_sessions;
std::map<HWND, std::shared_ptr<SessionRecord>> g_activeOverlays;
std::map<HWND, LONG_PTR> g_preSavedExStyles;
std::vector<HANDLE> g_overlayThreads;

using ShowWindow_t = decltype(&ShowWindow);
using RegQueryValueExW_t = decltype(&RegQueryValueExW);
using RegGetValueW_t = decltype(&RegGetValueW);
ShowWindow_t g_origShowWindow = nullptr;
RegQueryValueExW_t g_origRegQueryValueExW = nullptr;
RegGetValueW_t g_origRegGetValueW = nullptr;

HANDLE g_watcherThread = nullptr;
HANDLE g_stopEvent = nullptr;
DWORD g_watcherTid = 0;
ATOM g_overlayClassAtom = 0;
static const wchar_t kOverlayClassName[] = L"MCD_SmoothCopyDialog_Class";

ModSettings GetSettingsSnapshot() {
    std::lock_guard<std::mutex> lock(g_settingsMutex);
    return g_settings;
}

void LoadSettings() {
    ModSettings next;

    PCWSTR themeStr = Wh_GetStringSetting(L"theme");
    if (themeStr) {
        if (wcscmp(themeStr, L"smoothGlassLight") == 0) next.theme = DialogTheme::SmoothGlassLight;
        else if (wcscmp(themeStr, L"legacy") == 0) next.theme = DialogTheme::Legacy;
        else if (wcscmp(themeStr, L"bright") == 0) next.theme = DialogTheme::Bright;
        else next.theme = DialogTheme::SmoothGlassDark;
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

    PCWSTR trStr = Wh_GetStringSetting(L"transparentBackground");
    if (trStr) {
        int val = _wtoi(trStr);
        if (val >= 10 && val <= 90) next.transparentPercent = val;
        Wh_FreeStringSetting(trStr);
    }

    PCWSTR fontStr = Wh_GetStringSetting(L"customFont");
    if (fontStr) {
        std::wstring clean = TrimW(fontStr);
        if (!clean.empty()) next.customFont = clean;
        Wh_FreeStringSetting(fontStr);
    }

    next.defaultExpanded = Wh_GetIntSetting(L"defaultExpanded") != 0;
    next.allowDragMove = Wh_GetIntSetting(L"allowDragMove") != 0;
    next.enableAnimations = Wh_GetIntSetting(L"enableAnimations") != 0;
    next.autoCloseOnComplete = Wh_GetIntSetting(L"autoCloseOnComplete") != 0;
    int acDelay = Wh_GetIntSetting(L"autoCloseDelaySec");
    if (acDelay < 1) acDelay = 1;
    if (acDelay > 10) acDelay = 10;
    next.autoCloseDelaySec = acDelay;

    std::lock_guard<std::mutex> lock(g_settingsMutex);
    g_settings = std::move(next);
}

using PfnDwmSetWindowAttribute = HRESULT(WINAPI*)(HWND, DWORD, LPCVOID, DWORD);

PfnDwmSetWindowAttribute ResolveDwmSetWindowAttribute() {
    HMODULE hDwm = GetModuleHandleW(L"dwmapi.dll");
    if (!hDwm) hDwm = LoadLibraryExW(L"dwmapi.dll", nullptr, LOAD_LIBRARY_SEARCH_SYSTEM32);
    if (!hDwm) return nullptr;
    return reinterpret_cast<PfnDwmSetWindowAttribute>(
        GetProcAddress(hDwm, "DwmSetWindowAttribute"));
}

void ApplyNativeVisualSuppression(HWND hwnd) {
    if (!hwnd || !IsWindow(hwnd)) return;
    LONG_PTR ex = GetWindowLongPtrW(hwnd, GWL_EXSTYLE);
    LONG_PTR masked = (ex & ~WS_EX_APPWINDOW) | WS_EX_LAYERED | WS_EX_TRANSPARENT | WS_EX_TOOLWINDOW;
    if (masked != ex) {
        SetWindowLongPtrW(hwnd, GWL_EXSTYLE, masked);
    }
    SetLayeredWindowAttributes(hwnd, 0, 0, LWA_ALPHA);

    if (auto pDwmSet = ResolveDwmSetWindowAttribute()) {
        BOOL disableTrans = TRUE;
        pDwmSet(hwnd, 3 /* DWMWA_TRANSITIONS_FORCEDISABLED */, &disableTrans, sizeof(disableTrans));
        BOOL cloak = TRUE;
        pDwmSet(hwnd, 13 /* DWMWA_CLOAK */, &cloak, sizeof(cloak));
        DWORD noBorder = 0xFFFFFFFEu; /* DWMWA_COLOR_NONE */
        pDwmSet(hwnd, 34 /* DWMWA_BORDER_COLOR */, &noBorder, sizeof(noBorder));
    }

    HRGN emptyRgn = CreateRectRgn(0, 0, 0, 0);
    if (emptyRgn) {
        if (!SetWindowRgn(hwnd, emptyRgn, TRUE)) {
            DeleteObject(emptyRgn);
        }
    }
}

void RemoveNativeVisualSuppression(HWND hwnd, LONG_PTR origExStyle, bool hasOrigEx) {
    if (!hwnd || !IsWindow(hwnd)) return;
    SetWindowRgn(hwnd, nullptr, TRUE);

    if (auto pDwmSet = ResolveDwmSetWindowAttribute()) {
        BOOL uncloak = FALSE;
        pDwmSet(hwnd, 13 /* DWMWA_CLOAK */, &uncloak, sizeof(uncloak));
        DWORD defBorder = 0xFFFFFFFFu; /* DWMWA_COLOR_DEFAULT */
        pDwmSet(hwnd, 34 /* DWMWA_BORDER_COLOR */, &defBorder, sizeof(defBorder));
        BOOL enableTrans = FALSE;
        pDwmSet(hwnd, 3 /* DWMWA_TRANSITIONS_FORCEDISABLED */, &enableTrans, sizeof(enableTrans));
    }

    if (hasOrigEx) {
        SetWindowLongPtrW(hwnd, GWL_EXSTYLE, origExStyle);
    }
    SetLayeredWindowAttributes(hwnd, 0, 255, LWA_ALPHA);
    SetWindowPos(hwnd, nullptr, 0, 0, 0, 0,
                 SWP_NOMOVE | SWP_NOSIZE | SWP_NOZORDER | SWP_NOACTIVATE | SWP_FRAMECHANGED);
}

void RestoreNativeWindowState(const std::shared_ptr<SessionRecord>& rec) {
    if (!rec || !rec->nativeHwnd || !IsWindow(rec->nativeHwnd)) return;
    RemoveNativeVisualSuppression(rec->nativeHwnd, rec->origExStyle.load(), rec->exStyleSaved.load());
}

// Releases a finished/hidden pooled OperationStatusWindow so Explorer can reuse it cleanly.
void DetachNativeSession(const std::shared_ptr<SessionRecord>& rec) {
    if (!rec) return;
    RestoreNativeWindowState(rec);
    std::lock_guard<std::mutex> lk(g_sessionsMutex);
    g_preSavedExStyles.erase(rec->nativeHwnd);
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

void ApplySmoothGlassShader(std::vector<uint32_t>& pixels, int w, int h, int radius,
                            DialogTheme theme, int transparentPercent) {
    if (w <= 0 || h <= 0 || pixels.size() < static_cast<size_t>(w) * h) return;

    std::vector<uint32_t> temp(static_cast<size_t>(w) * h);
    int r = (max)(3, radius);
    for (int pass = 0; pass < 3; ++pass) {
        BoxBlurHorizontal(pixels.data(), temp.data(), w, h, r);
        BoxBlurVertical(temp.data(), pixels.data(), w, h, r);
    }

    const float clarity = static_cast<float>(transparentPercent) / 100.0f;
    const float tintStrength = 1.0f - clarity * 0.72f;

    float tintR = 240.0f, tintG = 246.0f, tintB = 244.0f;
    float tintOpacity = 0.24f;
    float satBoost = 1.45f;
    float lumLift = 0.0f;
    float noiseAmp = 1.3f;

    if (theme == DialogTheme::SmoothGlassDark) {
        tintR = 18.0f; tintG = 20.0f; tintB = 26.0f;
        tintOpacity = ClampF(0.08f + tintStrength * 0.14f, 0.06f, 0.22f);
        satBoost = 1.42f;
        lumLift = 0.0f;
        noiseAmp = 1.1f;
    } else if (theme == DialogTheme::SmoothGlassLight) {
        tintR = 248.0f; tintG = 251.0f; tintB = 255.0f;
        tintOpacity = ClampF(0.06f + tintStrength * 0.10f, 0.05f, 0.18f);
        satBoost = 1.60f;
        lumLift = 18.0f;
        noiseAmp = 0.7f;
    } else if (theme == DialogTheme::Bright) {
        tintR = 246.0f; tintG = 248.0f; tintB = 250.0f;
        tintOpacity = ClampF(0.68f + tintStrength * 0.20f, 0.62f, 0.88f);
        satBoost = 1.32f;
        lumLift = 16.0f;
        noiseAmp = 1.0f;
    }

    for (int y = 0; y < h; ++y) {
        uint32_t* row = pixels.data() + y * w;
        for (int x = 0; x < w; ++x) {
            uint32_t px = row[x];
            float rC = static_cast<float>((px >> 16) & 0xFF);
            float gC = static_cast<float>((px >> 8) & 0xFF);
            float bC = static_cast<float>(px & 0xFF);

            float lum = 0.299f * rC + 0.587f * gC + 0.114f * bC;
            rC = ClampF(lum + (rC - lum) * satBoost + lumLift, 0.0f, 255.0f);
            gC = ClampF(lum + (gC - lum) * satBoost + lumLift, 0.0f, 255.0f);
            bC = ClampF(lum + (bC - lum) * satBoost + lumLift, 0.0f, 255.0f);

            rC = rC * (1.0f - tintOpacity) + tintR * tintOpacity;
            gC = gC * (1.0f - tintOpacity) + tintG * tintOpacity;
            bC = bC * (1.0f - tintOpacity) + tintB * tintOpacity;

            uint32_t hash = static_cast<uint32_t>(x * 374761393u + y * 668265263u);
            hash = (hash ^ (hash >> 13)) * 1274126177u;
            float grain = (static_cast<float>((hash >> 24) & 0xFF) / 127.5f - 1.0f) * noiseAmp;

            uint8_t outR = static_cast<uint8_t>(ClampF(rC + grain, 0.0f, 255.0f));
            uint8_t outG = static_cast<uint8_t>(ClampF(gC + grain, 0.0f, 255.0f));
            uint8_t outB = static_cast<uint8_t>(ClampF(bC + grain, 0.0f, 255.0f));
            row[x] = 0xFF000000u | (static_cast<uint32_t>(outR) << 16) |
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
    std::atomic<bool> reqCancel{false};
    std::atomic<int> reqConflictAction{0}; // 1=Primary, 2=Skip/Secondary, 3=Retry
    std::atomic<bool> stopWorker{false};
    std::atomic<bool> revealNativeForComplexConflict{false};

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

// Reads cached string property fetched in a single batch by FindAllBuildCache.
std::wstring GetCachedStringProp(IUIAutomationElement* el, PROPERTYID prop) {
    if (!el) return L"";
    VARIANT v;
    VariantInit(&v);
    std::wstring out;
    if (SUCCEEDED(el->GetCachedPropertyValue(prop, &v))) {
        if (v.vt == VT_BSTR && v.bstrVal) {
            out.assign(v.bstrVal, SysStringLen(v.bstrVal));
        }
    }
    VariantClear(&v);
    return out;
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
    if (!ScreenToClient(nativeHwnd, &pt)) return false;
    LPARAM lp = MAKELPARAM(pt.x, pt.y);
    PostMessageW(nativeHwnd, WM_LBUTTONDOWN, MK_LBUTTON, lp);
    PostMessageW(nativeHwnd, WM_LBUTTONUP, 0, lp);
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

DWORD WINAPI UiaWorkerThreadProc(LPVOID param) {
    struct Ctx {
        HWND nativeHwnd;
        HWND overlayHwnd;
        std::shared_ptr<SharedNativeBridge> bridge;
    };
    std::unique_ptr<Ctx> ctx(reinterpret_cast<Ctx*>(param));

    HRESULT hrCo = CoInitializeEx(nullptr, COINIT_MULTITHREADED);
    ComPtr<IUIAutomation> uia;
    if (FAILED(CoCreateInstance(kCLSID_CUIAutomation, nullptr, CLSCTX_INPROC_SERVER,
                                kIID_IUIAutomation, reinterpret_cast<void**>(uia.Put())))) {
        uia.Reset();
    }

    float maxSeenProgress = 0.0f;
    int hiddenPolls = 0;
    std::wstring cachedSrc;
    std::wstring cachedDst;
    std::wstring cachedSrcDrive;
    std::wstring cachedDstDrive;
    std::wstring cachedFile;
    std::wstring cachedItems;
    int maxTotalItems = 0;

    ComPtr<IUIAutomationCondition> trueCond;
    ComPtr<IUIAutomationCacheRequest> cacheReq;
    if (uia) {
        uia->CreateTrueCondition(trueCond.Put());
        if (SUCCEEDED(uia->CreateCacheRequest(cacheReq.Put())) && cacheReq) {
            cacheReq->AddProperty(UIA_AutomationIdPropertyId);
            cacheReq->AddProperty(UIA_NamePropertyId);
            cacheReq->AddProperty(UIA_ControlTypePropertyId);
            cacheReq->AddProperty(kUiaHelpTextPropId);
        }
    }

    while (!g_unloading.load() && !ctx->bridge->stopWorker.load()) {
        bool nativeExists = IsWindow(ctx->nativeHwnd) != FALSE;
        bool nativeHidden = nativeExists && !IsWindowVisible(ctx->nativeHwnd) && !IsIconic(ctx->nativeHwnd);
        if (nativeHidden) {
            ++hiddenPolls;
        } else {
            hiddenPolls = 0;
        }
        // Explorer hides and pools OperationStatusWindow instead of destroying it immediately.
        if (!nativeExists || (nativeHidden && (hiddenPolls >= 2 || maxSeenProgress >= 0.95f))) {
            {
                std::lock_guard<std::mutex> lk(ctx->bridge->mu);
                ctx->bridge->snap.nativeAlive = false;
            }
            if (ctx->overlayHwnd && IsWindow(ctx->overlayHwnd)) {
                WPARAM doneHint = (maxSeenProgress >= 0.95f) ? 1 : 0;
                PostMessageW(ctx->overlayHwnd, kMsgNativeDestroyed, doneHint, 0);
            }
            break;
        }

        NativeTelemetry nt;
        nt.nativeAlive = true;

        wchar_t winTitle[256] = {};
        GetWindowTextW(ctx->nativeHwnd, winTitle, 256);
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

        ComPtr<IUIAutomationElement> root;
        if (uia && trueCond && SUCCEEDED(uia->ElementFromHandle(ctx->nativeHwnd, root.Put())) && root) {
            ComPtr<IUIAutomationElementArray> arr;
            HRESULT hrFind = cacheReq
                ? root->FindAllBuildCache(TreeScope_Descendants, trueCond.Get(), cacheReq.Get(), arr.Put())
                : root->FindAll(TreeScope_Descendants, trueCond.Get(), arr.Put());
            if (SUCCEEDED(hrFind) && arr) {
                int len = 0;
                arr->get_Length(&len);
                ComPtr<IUIAutomationElement> pauseBtn;
                ComPtr<IUIAutomationElement> cancelBtn;
                ComPtr<IUIAutomationElement> btnReplace;
                ComPtr<IUIAutomationElement> btnSkip;
                ComPtr<IUIAutomationElement> btnRetry;
                ComPtr<IUIAutomationElement> btnIntCancel;
                std::wstring cancelBtnName;
                bool hasTileChooser = false;

                for (int i = 0; i < len && i < 160; ++i) {
                    ComPtr<IUIAutomationElement> el;
                    if (FAILED(arr->GetElement(i, el.Put())) || !el) continue;

                    std::wstring aid = cacheReq
                        ? GetCachedStringProp(el.Get(), UIA_AutomationIdPropertyId)
                        : L"";
                    std::wstring name = cacheReq
                        ? GetCachedStringProp(el.Get(), UIA_NamePropertyId)
                        : L"";
                    CONTROLTYPEID ctype = 0;
                    if (cacheReq) {
                        el->get_CachedControlType(&ctype);
                    } else {
                        el->get_CurrentControlType(&ctype);
                    }

                    if (ctype == UIA_ProgressBarControlTypeId || aid == L"eltProgressBar") {
                        ComPtr<IUIAutomationRangeValuePattern> rvp;
                        if (SUCCEEDED(el->GetCurrentPatternAs(
                                UIA_RangeValuePatternId, kIID_IUIAutomationRangeValuePattern,
                                reinterpret_cast<void**>(rvp.Put()))) &&
                            rvp) {
                            double val = 0.0, mn = 0.0, mx = 100.0;
                            rvp->get_CurrentValue(&val);
                            rvp->get_CurrentMinimum(&mn);
                            rvp->get_CurrentMaximum(&mx);
                            if (mx > mn) {
                                nt.progress = ClampF(static_cast<float>((val - mn) / (mx - mn)), 0.0f, 1.0f);
                            }
                        }
                    } else if (aid == L"eltSummary" && !name.empty()) {
                        nt.titleText = name;
                        int cnt = ParseLeadingItemCount(name);
                        if (cnt > maxTotalItems) maxTotalItems = cnt;
                    } else if (aid == L"eltFirstLocation" && !name.empty()) {
                        nt.srcFolder = name;
                        std::wstring help = cacheReq ? GetCachedStringProp(el.Get(), kUiaHelpTextPropId) : L"";
                        nt.srcDrive = ResolveDriveDisplayName(!help.empty() ? help : name);
                    } else if (aid == L"eltSecondLocation" && !name.empty()) {
                        nt.dstFolder = name;
                        std::wstring help = cacheReq ? GetCachedStringProp(el.Get(), kUiaHelpTextPropId) : L"";
                        nt.dstDrive = ResolveDriveDisplayName(!help.empty() ? help : name);
                    } else if (aid == L"eltItemName" && !name.empty()) {
                        nt.currentFile = name;
                    } else if (aid == L"eltTimeRemaining" && !name.empty()) {
                        nt.etaText = name;
                    } else if (aid == L"eltItemsRemaining" && !name.empty()) {
                        nt.itemsSummary = name;
                        int cnt = ParseLeadingItemCount(name);
                        if (cnt > maxTotalItems) maxTotalItems = cnt;
                    } else if (aid == L"eltRateChart" && !name.empty()) {
                        bool spdOk = false;
                        float sp = ParseSpeedMBs(name, spdOk);
                        if (spdOk) nt.speedMBs = sp;
                    } else if (aid == L"eltPauseButton") {
                        pauseBtn = std::move(el);
                        ComPtr<IUIAutomationTogglePattern> tpat;
                        ToggleState ts = ToggleState_Off;
                        if (SUCCEEDED(pauseBtn->GetCurrentPatternAs(
                                UIA_TogglePatternId, kIID_IUIAutomationTogglePattern,
                                reinterpret_cast<void**>(tpat.Put()))) &&
                            tpat && SUCCEEDED(tpat->get_CurrentToggleState(&ts))) {
                            if (ts == ToggleState_On) {
                                nt.isPaused = true;
                            }
                        }
                    } else if (aid == L"eltCancelButton") {
                        cancelBtn = std::move(el);
                    } else if (aid == L"eltInterruptDescription" || aid == L"eltConflictInterruptDescription") {
                        if (!name.empty()) nt.conflictDesc = name;
                        nt.isInterrupted = true;
                    } else if (aid == L"eltInterruptYesBtn" || aid == L"eltInterruptOKBtn") {
                        nt.isInterrupted = true;
                        nt.conflictBtnPrimary = name;
                        nt.hasPrimaryBtn = true;
                        btnReplace = std::move(el);
                    } else if (aid == L"eltInterruptSkipBtn") {
                        nt.isInterrupted = true;
                        nt.conflictBtnSecondary = name;
                        nt.hasSecondaryBtn = true;
                        btnSkip = std::move(el);
                    } else if (aid == L"eltInterruptRetryBtn") {
                        nt.isInterrupted = true;
                        nt.conflictBtnPrimary = name;
                        nt.hasRetryBtn = true;
                        btnRetry = std::move(el);
                    } else if (aid == L"eltInterruptCancelBtn") {
                        nt.isInterrupted = true;
                        if (!name.empty()) cancelBtnName = name;
                        btnIntCancel = std::move(el);
                    } else if (aid == L"eltItemTileContainer" || aid == L"eltInterruptPane") {
                        if (aid == L"eltItemTileContainer") {
                            hasTileChooser = true;
                        }
                        nt.isInterrupted = true;
                    }
                }

                // Reveal native dialog automatically for any unmapped, complex, or multi-choice interrupt
                if (nt.isInterrupted) {
                    bool mappedSimple = !hasTileChooser &&
                        ((nt.hasPrimaryBtn && btnReplace && nt.hasSecondaryBtn && btnSkip) ||
                         (nt.hasRetryBtn && btnRetry && (btnSkip || btnIntCancel)));
                    if (mappedSimple) {
                        nt.conflictKind = nt.hasRetryBtn ? ConflictKind::FileInUseOrError : ConflictKind::ReplaceOrSkip;
                        if (!nt.hasSecondaryBtn && btnIntCancel) {
                            nt.conflictBtnSecondary = !cancelBtnName.empty() ? cancelBtnName : L"Cancel";
                        }
                    } else {
                        nt.conflictKind = ConflictKind::NativeComplexFallback;
                        ctx->bridge->revealNativeForComplexConflict.store(true);
                    }
                }

                if (ctx->bridge->reqPauseToggle.exchange(false) && pauseBtn) {
                    if (!TryInvokeElem(pauseBtn.Get(), true)) {
                        TryClickElemCenter(ctx->nativeHwnd, pauseBtn.Get());
                    }
                }
                if (ctx->bridge->reqCancel.exchange(false)) {
                    if (btnIntCancel) TryInvokeElem(btnIntCancel.Get());
                    else if (cancelBtn) TryInvokeElem(cancelBtn.Get());
                    else PostMessageW(ctx->nativeHwnd, WM_CLOSE, 0, 0);
                }
                int act = ctx->bridge->reqConflictAction.exchange(0);
                if (act == 1 && btnReplace) TryInvokeElem(btnReplace.Get());
                else if (act == 2) {
                    if (btnSkip) TryInvokeElem(btnSkip.Get());
                    else if (btnIntCancel) TryInvokeElem(btnIntCancel.Get());
                } else if (act == 3 && btnRetry) {
                    TryInvokeElem(btnRetry.Get());
                }
            }
        }

        if (nt.progress > maxSeenProgress) maxSeenProgress = nt.progress;

        // Preserve last known route, item name, and summary if Explorer tears down children at 100%
        if (!nt.srcFolder.empty() && nt.srcFolder != L"Source") {
            cachedSrc = nt.srcFolder;
        } else if (!cachedSrc.empty()) {
            nt.srcFolder = cachedSrc;
        }
        if (!nt.dstFolder.empty() && nt.dstFolder != L"Destination") {
            cachedDst = nt.dstFolder;
        } else if (!cachedDst.empty()) {
            nt.dstFolder = cachedDst;
        }
        if (!nt.srcDrive.empty()) {
            cachedSrcDrive = nt.srcDrive;
        } else if (!cachedSrcDrive.empty()) {
            nt.srcDrive = cachedSrcDrive;
        }
        if (!nt.dstDrive.empty()) {
            cachedDstDrive = nt.dstDrive;
        } else if (!cachedDstDrive.empty()) {
            nt.dstDrive = cachedDstDrive;
        }
        if (maxTotalItems == 0) {
            int c = ParseLeadingItemCount(titleStr);
            if (c > 0) maxTotalItems = c;
        }
        nt.totalItems = maxTotalItems;
        if (!nt.currentFile.empty() && nt.currentFile != L"Preparing files...") {
            cachedFile = nt.currentFile;
        } else if (!cachedFile.empty()) {
            nt.currentFile = cachedFile;
        }
        if (!nt.itemsSummary.empty() && nt.itemsSummary != L"Checking items...") {
            cachedItems = nt.itemsSummary;
        } else if (!cachedItems.empty()) {
            nt.itemsSummary = cachedItems;
        }

        if (!titleStr.empty() && nt.titleText == L"Copying items") {
            nt.titleText = titleStr;
        }
        if (nt.progress >= 0.999f && !nt.isInterrupted) {
            nt.etaText = L"Complete";
            if (nt.currentFile == L"Preparing files...") {
                nt.currentFile = L"Finalizing transfer";
            }
            if (nt.itemsSummary == L"Checking items...") {
                nt.itemsSummary = L"Completed";
            }
        } else if (nt.isPaused && nt.etaText == L"Calculating...") {
            nt.etaText = L"Paused";
        }

        {
            std::lock_guard<std::mutex> lk(ctx->bridge->mu);
            ctx->bridge->snap = std::move(nt);
        }
        if (ctx->overlayHwnd && IsWindow(ctx->overlayHwnd)) {
            PostMessageW(ctx->overlayHwnd, kMsgTelemetryReady, 0, 0);
        }

        if (ctx->bridge->wakeEvent) {
            WaitForSingleObject(ctx->bridge->wakeEvent, 250);
        } else {
            Sleep(250);
        }
    }

    uia.Reset();
    if (SUCCEEDED(hrCo)) {
        CoUninitialize();
    }
    return 0;
}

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
            RestoreNativeWindowState(m_rec);
            CleanupD2DResources();
            CleanupDib();
            Gdiplus::GdiplusShutdown(gdiToken);
            if (SUCCEEDED(hrCo)) CoUninitialize();
            return;
        }

        m_rec->overlayHwnd.store(m_hwnd);
        {
            std::lock_guard<std::mutex> lk(g_sessionsMutex);
            g_activeOverlays[m_hwnd] = m_rec;
        }
        CoCreateInstance(kCLSID_TaskbarList, nullptr, CLSCTX_INPROC_SERVER,
                         kIID_ITaskbarList3, reinterpret_cast<void**>(m_taskbar.Put()));
        if (m_taskbar) {
            m_taskbar->HrInit();
        }

        m_bridge = std::make_shared<SharedNativeBridge>();
        m_bridge->wakeEvent = CreateEventW(nullptr, FALSE, FALSE, nullptr);
        struct WorkerCtx {
            HWND nativeHwnd;
            HWND overlayHwnd;
            std::shared_ptr<SharedNativeBridge> bridge;
        };
        auto* wctx = new WorkerCtx{m_rec->nativeHwnd, m_hwnd, m_bridge};
        m_uiaThread = CreateThread(nullptr, 0, UiaWorkerThreadProc, wctx, 0, nullptr);
        if (!m_uiaThread) {
            delete wctx;
        }

        if (auto pDwmSet = ResolveDwmSetWindowAttribute()) {
            BOOL disableTrans = TRUE;
            pDwmSet(m_hwnd, 3 /* DWMWA_TRANSITIONS_FORCEDISABLED */, &disableTrans, sizeof(disableTrans));
        }

        m_openProgress = m_settings.enableAnimations ? 0.01f : 1.0f;

        RenderAndPresent();
        ShowWindow(m_hwnd, SW_SHOWNOACTIVATE);
        m_lastTickNs = GetTickCount64();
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

        if (m_bridge) {
            m_bridge->stopWorker.store(true);
            m_bridge->SignalWake();
        }
        if (m_uiaThread) {
            WaitForSingleObject(m_uiaThread, INFINITE);
            CloseHandle(m_uiaThread);
            m_uiaThread = nullptr;
        }

        m_taskbar.Reset();
        m_rec->overlayHwnd.store(nullptr);
        {
            std::lock_guard<std::mutex> lk(g_sessionsMutex);
            g_activeOverlays.erase(m_hwnd);
        }
        if (g_unloading.load() || !m_nativeEnded) {
            DetachNativeSession(m_rec);
        }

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
        ConfirmCancelOk,
        ConfirmCancelNo,
        ConflictPrimaryBtn,
        ConflictSkipBtn,
        ConflictRetryBtn,
    };

    std::shared_ptr<SessionRecord> m_rec;
    std::shared_ptr<SharedNativeBridge> m_bridge;
    ModSettings m_settings;
    NativeTelemetry m_telem;

    HWND m_hwnd = nullptr;
    HANDLE m_uiaThread = nullptr;
    ComPtr<ITaskbarList3> m_taskbar;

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

    HDC m_memDC = nullptr;
    HBITMAP m_dibBmp = nullptr;
    HGDIOBJ m_oldBmp = nullptr;
    void* m_dibBits = nullptr;

    RECT m_monRect = {0, 0, 1920, 1080};
    float m_scale = 1.0f;
    int m_shadowPad = 24;
    int m_cardW = 480;
    float m_cardH = 278.0f;
    int m_canvasW = 528;
    int m_canvasH = 326;
    int m_winX = 200;
    int m_winY = 200;

    std::vector<uint32_t> m_rawMonPixels;
    std::vector<uint32_t> m_monPixels;
    int m_monW = 0;
    int m_monH = 0;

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
    Gdiplus::RectF m_confirmOkRect;
    Gdiplus::RectF m_confirmNoRect;
    float m_hairlineY1 = 0.0f;
    float m_hairlineY2 = 0.0f;
    float m_metricsY = 0.0f;
    float m_routeArrowX = 0.0f;

    bool m_detailsOpen = false;
    float m_detailsAnim = 0.0f;
    float m_conflictAnim = 0.0f;

    float m_openProgress = 0.0f;
    float m_visualProgress = 0.0f;
    float m_visualSpeed = 0.0f;
    float m_peakSpeed = 0.0f;
    float m_clock = 0.0f;
    float m_simClock = 0.0f;
    float m_histTimer = 0.0f;
    std::vector<float> m_speedHistory;

    // Cancel confirmation & processing overlay state
    bool m_cancelConfirmOpen = false;
    float m_cancelConfirmAlpha = 0.0f;
    bool m_canceling = false;
    bool m_cancelFixed = false;
    float m_cancelOverlayAlpha = 0.0f;
    float m_cancelProgress = 0.0f;
    float m_cancelSpinnerAngle = 0.0f;
    ULONGLONG m_cancelFixedAt = 0;

    // Completion (after native dialog ends) -> 2s grace hold -> Process Complete! -> optional auto-close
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
    ULONGLONG m_lastTickNs = 0;

    bool UsesBlurBackdrop() const {
        return m_settings.theme != DialogTheme::Legacy;
    }

    bool IsLightTheme() const {
        return m_settings.theme == DialogTheme::SmoothGlassLight || m_settings.theme == DialogTheme::Bright;
    }

    void ComputeMonitorAndScale() {
        POINT pt = {0, 0};
        if (m_rec->nativeHwnd && IsWindow(m_rec->nativeHwnd)) {
            RECT nr;
            GetWindowRect(m_rec->nativeHwnd, &nr);
            pt.x = (nr.left + nr.right) / 2;
            pt.y = (nr.top + nr.bottom) / 2;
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
        m_cardW = static_cast<int>(std::round(492.0f * m_scale));

        float barH = (m_settings.barTheme == BarTheme::Shiny || m_settings.barTheme == BarTheme::Classic) ? (28.0f * m_scale) : (44.0f * m_scale);
        float baseCoreH = (18.0f + 42.0f + 26.0f + 28.0f + 14.0f + 14.0f + 20.0f + 14.0f + 36.0f + 20.0f) * m_scale + barH;
        float detEase = EaseOutCubic(m_detailsAnim);
        float detailsExtra = detEase * (204.0f * m_scale);
        float conflictExtra = m_conflictAnim * (112.0f * m_scale);
        m_cardH = baseCoreH + detailsExtra + conflictExtra;

        int newCW = m_cardW + m_shadowPad * 2;
        int newCH = static_cast<int>(std::ceil(m_cardH)) + m_shadowPad * 2;

        if (m_winX == 200 && m_winY == 200) {
            int workW = m_monRect.right - m_monRect.left;
            int workH = m_monRect.bottom - m_monRect.top;
            int stagger = (m_rec->slotIndex % 4) * static_cast<int>(std::round(36.0f * m_scale));
            m_winX = m_monRect.left + (workW - newCW) / 2 + stagger;
            m_winY = m_monRect.top + (workH - newCH) / 3 + stagger;
        }

        if (newCW != m_canvasW || newCH != m_canvasH || !m_dibBmp) {
            m_canvasW = newCW;
            m_canvasH = newCH;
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

        if (m_conflictAnim > 0.05f) {
            m_conflictBoxRect = Gdiplus::RectF(inX, y, inW, 98.0f * m_scale);
            float bGap = 10.0f * m_scale;
            float bW = (inW - 24.0f * m_scale - bGap) * 0.5f;
            float bH = 34.0f * m_scale;
            float bY = m_conflictBoxRect.GetBottom() - bH - 12.0f * m_scale;
            m_confBtn1Rect = Gdiplus::RectF(inX + 12.0f * m_scale, bY, bW, bH);
            m_confBtn2Rect = Gdiplus::RectF(m_confBtn1Rect.GetRight() + bGap, bY, bW, bH);
        }

        float cmW = (min)(m_cardRect.Width - 36.0f * m_scale, 344.0f * m_scale);
        float cmH = 166.0f * m_scale;
        float cmX = m_cardRect.X + (m_cardRect.Width - cmW) * 0.5f;
        float cmY = m_cardRect.Y + (m_cardRect.Height - cmH) * 0.5f;
        float cbW = 104.0f * m_scale;
        float cbH = 34.0f * m_scale;
        float cbGap = 12.0f * m_scale;
        float cbStartX = cmX + (cmW - (cbW * 2.0f + cbGap)) * 0.5f;
        float cbY = cmY + cmH - cbH - 18.0f * m_scale;
        m_confirmOkRect = Gdiplus::RectF(cbStartX, cbY, cbW, cbH);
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
        m_rawMonPixels.clear();
        m_monPixels.clear();
        m_monW = 0;
        m_monH = 0;
        if (!UsesBlurBackdrop()) return;

        int mw = m_monRect.right - m_monRect.left;
        int mh = m_monRect.bottom - m_monRect.top;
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
            BitBlt(capDC, 0, 0, mw, mh, sdc, m_monRect.left, m_monRect.top, SRCCOPY);
            const uint32_t* raw = static_cast<const uint32_t*>(bits);

            // Half-res raw desktop snapshot kept clean so theme live-reloads never capture the overlay itself.
            int bw = (max)(1, mw / 2);
            int bh = (max)(1, mh / 2);
            m_rawMonPixels.resize(static_cast<size_t>(bw) * bh);
            for (int y = 0; y < bh; ++y) {
                const uint32_t* row = raw + (y * 2) * mw;
                uint32_t* dst = m_rawMonPixels.data() + y * bw;
                for (int x = 0; x < bw; ++x) {
                    dst[x] = row[x * 2];
                }
            }
            m_monW = bw;
            m_monH = bh;
            RebuildBlurredMonitorFromRaw();

            SelectObject(capDC, old);
            DeleteObject(capBmp);
        }
        DeleteDC(capDC);
        ReleaseDC(nullptr, sdc);
    }

    void RebuildBlurredMonitorFromRaw() {
        if (!UsesBlurBackdrop() || m_rawMonPixels.empty() || m_monW <= 0 || m_monH <= 0) {
            m_monPixels.clear();
            return;
        }
        m_monPixels = m_rawMonPixels;
        int blurR = (m_settings.theme == DialogTheme::SmoothGlassLight)
            ? (max)(6, static_cast<int>(std::round(11.0f * m_scale)))
            : (max)(7, static_cast<int>(std::round(13.0f * m_scale)));
        ApplySmoothGlassShader(m_monPixels, m_monW, m_monH, blurR, m_settings.theme, m_settings.transparentPercent);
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
        bool blocked = m_telem.isPaused || m_telem.isInterrupted || m_canceling || m_processComplete;
        bool keepPolishLoop = (m_settings.barTheme == BarTheme::Liquid) &&
                              !m_telem.isPaused && !m_telem.isInterrupted && !m_canceling;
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
            PostQuitMessage(0);
            return;
        }

        if (m_isMinimizing) {
            float step = m_settings.enableAnimations ? (dt * 6.2f) : 1.0f;
            m_minAnim = (min)(1.0f, m_minAnim + step);
            if (m_minAnim >= 0.995f) {
                m_isMinimizing = false;
                m_minAnim = 0.0f;
                ShowWindow(m_hwnd, SW_MINIMIZE);
                return;
            }
        }

        // Smooth visual progress & speed interpolation at 90 FPS
        m_visualProgress += (m_telem.progress - m_visualProgress) * (1.0f - std::exp(-dt * 14.0f));
        m_visualSpeed += (m_telem.speedMBs - m_visualSpeed) * (1.0f - std::exp(-dt * 6.0f));
        if (m_visualSpeed > m_peakSpeed) m_peakSpeed = m_visualSpeed;

        m_histTimer += dt;
        if (m_histTimer >= 0.16f && !blocked) {
            m_histTimer = 0.0f;
            m_speedHistory.push_back(m_telem.isCalculating ? 0.0f : m_visualSpeed);
            if (m_speedHistory.size() > 48) m_speedHistory.erase(m_speedHistory.begin());
        }

        float targetDet = m_detailsOpen ? 1.0f : 0.0f;
        float targetConf = (m_telem.isInterrupted && m_telem.conflictKind != ConflictKind::NativeComplexFallback) ? 1.0f : 0.0f;
        float targetComp = m_processComplete ? 1.0f : 0.0f;
        float targetConfDlg = m_cancelConfirmOpen ? 1.0f : 0.0f;
        m_detailsAnim += (targetDet - m_detailsAnim) * (1.0f - std::exp(-dt * 16.0f));
        m_conflictAnim += (targetConf - m_conflictAnim) * (1.0f - std::exp(-dt * 16.0f));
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

    void RenderProgressEffect(Gdiplus::Graphics& g) {
        const float x = m_barRect.X;
        const float y = m_barRect.Y;
        const float w = m_barRect.Width;
        const float h = m_barRect.Height;
        const float prog = m_telem.isCalculating
            ? (0.38f + 0.24f * std::sin(m_clock * 2.2f))
            : ClampF(m_visualProgress, 0.0f, 1.0f);
        const bool light = IsLightTheme();
        const bool paused = m_telem.isPaused || m_telem.isInterrupted || m_canceling;

        if (m_settings.barTheme == BarTheme::Classic) {
            float bh = 10.0f * m_scale;
            float by = y + (h - bh) * 0.5f;
            float fillW = (max)(bh, w * prog);
            Gdiplus::GraphicsPath tp, fp;
            AddRoundRectPath(tp, x, by, w, bh, bh * 0.5f);
            Gdiplus::SolidBrush trBr(light ? Gdiplus::Color(36, 18, 21, 24) : Gdiplus::Color(32, 255, 255, 255));
            g.FillPath(&trBr, &tp);

            AddRoundRectPath(fp, x, by, fillW, bh, bh * 0.5f);
            Gdiplus::LinearGradientBrush grad(Gdiplus::PointF(x, 0), Gdiplus::PointF(x + fillW, 0),
                                              light ? Gdiplus::Color(255, 154, 165, 181) : Gdiplus::Color(255, 30, 34, 43),
                                              Gdiplus::Color(255, 255, 255, 255));
            g.FillPath(&grad, &fp);
            if (!paused && prog > 0.01f) {
                DrawRadialBloom(g, x + w * prog, y + h * 0.5f, 13.0f * m_scale, 255, 255, 255, 0.72f);
            }
            return;
        }

        if (m_settings.barTheme == BarTheme::Shiny) {
            float sh = 6.0f * m_scale;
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
                DrawRadialBloom(g, tipX, y + h * 0.5f, 14.0f * m_scale, 255, 255, 255, 0.88f * pulse);
                DrawStarSpike(g, tipX, y + h * 0.5f, 13.0f * m_scale * pulse, 0.0f,
                              light ? 30 : 255, light ? 41 : 255, light ? 59 : 255, 0.85f * pulse);
            }
            return;
        }

        if (m_settings.barTheme == BarTheme::Liquid) {
            // Smooth left-to-right looping Apple-Intelligence/Siri polish pill (actual 0->100% wraps the window border).
            float lh = 30.0f * m_scale;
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

            float loopT = std::fmod(m_simClock * 0.44f, 1.0f);
            if (paused) {
                loopT = 0.25f;
            }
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

            // Soft pearlescent lower-lip glow & smooth left-to-right polish sheen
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

            g.Restore(stLiq);

            Gdiplus::Pen liqRim(light ? Gdiplus::Color(110, 255, 255, 255) : Gdiplus::Color(135, 255, 255, 255), 1.15f * m_scale);
            g.DrawPath(&liqRim, &tp);
            return;
        }

        if (m_settings.barTheme == BarTheme::GreenFlash) {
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
            m_greenPillRect = Gdiplus::RectF(pillX, pillY, pillW, pillH);
            Gdiplus::GraphicsPath pl;
            AddRoundRectPath(pl, pillX, pillY, pillW, pillH, pillH * 0.5f);
            Gdiplus::SolidBrush plBr(paused ? Gdiplus::Color(255, 56, 158, 96) : Gdiplus::Color(255, 38, 232, 107));
            g.FillPath(&plBr, &pl);

            // Crisp white lightning glyph inside the emerald pill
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

        // 5-11: Continuous 0% -> 100% Dot-Matrix Particle Bars (effort-slider-ui ports, zero low-max markers)
        float fh = 32.0f * m_scale;
        float fy = y + (h - fh) * 0.5f;
        Gdiplus::Color bgCol(255, 9, 6, 20);
        if (m_settings.barTheme == BarTheme::Singularity) bgCol = Gdiplus::Color(255, 6, 5, 7);
        else if (m_settings.barTheme == BarTheme::Aurora) bgCol = Gdiplus::Color(255, 3, 9, 15);
        else if (m_settings.barTheme == BarTheme::Starfall) bgCol = Gdiplus::Color(255, 14, 7, 33);
        else if (m_settings.barTheme == BarTheme::PixelComet) bgCol = Gdiplus::Color(255, 7, 12, 34);
        else if (m_settings.barTheme == BarTheme::Supernova) bgCol = Gdiplus::Color(255, 18, 7, 27);
        else if (m_settings.barTheme == BarTheme::Eureka) bgCol = Gdiplus::Color(255, 6, 12, 53);

        Gdiplus::GraphicsPath cap;
        AddRoundRectPath(cap, x, fy, w, fh, 10.0f * m_scale);
        Gdiplus::SolidBrush capBr(bgCol);
        g.FillPath(&capBr, &cap);

        auto st = g.Save();
        g.SetClip(&cap);

        float pitch = 6.2f * m_scale;
        float dot = 3.7f * m_scale;
        int cols = (max)(12, static_cast<int>(std::floor((w - 12.0f * m_scale) / pitch)));
        int rows = 4;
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
                        float bub = 0.5f + 0.5f * std::sin(tSim * 4.6f + c * 1.1f + (3 - r) * 1.4f);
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

        if (m_settings.barTheme == BarTheme::Supernova && prog > 0.01f) {
            DrawRadialBloom(g, headPx, y + h * 0.5f, 16.0f * m_scale, 255, 130, 220, 0.78f);
            DrawStarSpike(g, headPx, y + h * 0.5f, 13.0f * m_scale, tSim * 28.0f, 255, 220, 255, 0.86f);
        } else if (prog > 0.01f) {
            DrawRadialBloom(g, headPx, y + h * 0.5f, 12.0f * m_scale, 210, 240, 255, 0.55f);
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

    static Gdiplus::Color SamplePrismColor(float phase, BYTE alpha) {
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

    // Traces m_cardRect counter-clockwise starting from top-center and paints chromatic prism rim + 10% outer glow.
    void RenderLiquidBorderProgress(Gdiplus::Graphics& g, const Gdiplus::GraphicsPath& outerPath, float outerR) const {
        if (m_settings.barTheme != BarTheme::Liquid) return;
        const float prog = m_telem.isCalculating
            ? ClampF(0.30f + 0.18f * std::sin(m_clock * 2.2f), 0.02f, 1.0f)
            : ClampF(m_visualProgress, 0.0f, 1.0f);
        if (prog <= 0.004f) return;

        const float X = m_cardRect.X;
        const float Y = m_cardRect.Y;
        const float W = m_cardRect.Width;
        const float H = m_cardRect.Height;
        const float R = (max)(1.0f, (min)(outerR, (min)(W, H) * 0.5f));
        const float sx = (max)(0.0f, W - 2.0f * R);
        const float sy = (max)(0.0f, H - 2.0f * R);
        const float arcLen = 0.5f * kPi * R;
        const float totalLen = 2.0f * (sx + sy) + 4.0f * arcLen;
        if (totalLen < 4.0f) return;

        const float activeLen = totalLen * prog;
        struct Seg {
            int kind; // 0=line, 1=arc
            float len;
            float x0, y0, x1, y1;
            float cx, cy, a0, a1;
        };
        const Seg segs[9] = {
            {0, sx * 0.5f, X + W * 0.5f, Y, X + R, Y, 0, 0, 0, 0},
            {1, arcLen, 0, 0, 0, 0, X + R, Y + R, -kPi * 0.5f, -kPi},
            {0, sy, X, Y + R, X, Y + H - R, 0, 0, 0, 0},
            {1, arcLen, 0, 0, 0, 0, X + R, Y + H - R, kPi, kPi * 0.5f},
            {0, sx, X + R, Y + H, X + W - R, Y + H, 0, 0, 0, 0},
            {1, arcLen, 0, 0, 0, 0, X + W - R, Y + H - R, kPi * 0.5f, 0.0f},
            {0, sy, X + W, Y + H - R, X + W, Y + R, 0, 0, 0, 0},
            {1, arcLen, 0, 0, 0, 0, X + W - R, Y + R, 0.0f, -kPi * 0.5f},
            {0, sx * 0.5f, X + W - R, Y, X + W * 0.5f, Y, 0, 0, 0, 0},
        };

        auto evalAt = [&](float dist) -> Gdiplus::PointF {
            float rem = ClampF(dist, 0.0f, totalLen);
            for (const auto& s : segs) {
                if (s.len <= 0.001f) continue;
                if (rem <= s.len || &s == &segs[8]) {
                    float t = ClampF(rem / s.len, 0.0f, 1.0f);
                    if (s.kind == 0) {
                        return Gdiplus::PointF(s.x0 + (s.x1 - s.x0) * t, s.y0 + (s.y1 - s.y0) * t);
                    }
                    float ang = s.a0 + (s.a1 - s.a0) * t;
                    return Gdiplus::PointF(s.cx + R * std::cos(ang), s.cy + R * std::sin(ang));
                }
                rem -= s.len;
            }
            return Gdiplus::PointF(X + W * 0.5f, Y);
        };

        const int steps = ClampF(activeLen / (9.0f * m_scale), 20.0f, 84.0f) > 0
            ? static_cast<int>(ClampF(activeLen / (9.0f * m_scale), 20.0f, 84.0f))
            : 48;
        std::vector<Gdiplus::PointF> pts;
        pts.reserve(static_cast<size_t>(steps) + 1);
        for (int i = 0; i <= steps; ++i) {
            float d = (static_cast<float>(i) / static_cast<float>(steps)) * activeLen;
            pts.push_back(evalAt(d));
        }
        if (pts.size() < 2) return;

        const float phaseShift = (m_telem.isPaused || m_telem.isInterrupted) ? 0.0f : std::fmod(m_simClock * 0.16f, 1.0f);

        // 10% soft outer gradient glow strictly outside outerPath
        {
            auto stGlow = g.Save();
            g.SetClip(&outerPath, Gdiplus::CombineModeExclude);
            struct HaloPass {
                float width;
                BYTE alpha;
            };
            const HaloPass halos[3] = {
                {16.0f * m_scale, 16},
                {10.0f * m_scale, 28},
                {5.5f * m_scale, 46},
            };
            for (const auto& hp : halos) {
                Gdiplus::Pen glowPen(Gdiplus::Color(hp.alpha, 255, 255, 255), hp.width);
                glowPen.SetStartCap(Gdiplus::LineCapRound);
                glowPen.SetEndCap(Gdiplus::LineCapRound);
                glowPen.SetLineJoin(Gdiplus::LineJoinRound);
                for (size_t i = 0; i + 1 < pts.size(); ++i) {
                    float u = (static_cast<float>(i) / static_cast<float>(steps)) * 1.45f + phaseShift;
                    glowPen.SetColor(SamplePrismColor(u, hp.alpha));
                    g.DrawLine(&glowPen, pts[i], pts[i + 1]);
                }
            }
            g.Restore(stGlow);
        }

        // Crisp prismatic glass border + bright inner white core filament
        Gdiplus::Pen rimPen(Gdiplus::Color(235, 255, 255, 255), 3.1f * m_scale);
        rimPen.SetStartCap(Gdiplus::LineCapRound);
        rimPen.SetEndCap(Gdiplus::LineCapRound);
        rimPen.SetLineJoin(Gdiplus::LineJoinRound);
        for (size_t i = 0; i + 1 < pts.size(); ++i) {
            float u = (static_cast<float>(i) / static_cast<float>(steps)) * 1.45f + phaseShift;
            rimPen.SetColor(SamplePrismColor(u, 232));
            g.DrawLine(&rimPen, pts[i], pts[i + 1]);
        }

        Gdiplus::Pen coreFil(Gdiplus::Color(190, 255, 255, 255), 1.1f * m_scale);
        coreFil.SetStartCap(Gdiplus::LineCapRound);
        coreFil.SetEndCap(Gdiplus::LineCapRound);
        coreFil.SetLineJoin(Gdiplus::LineJoinRound);
        g.DrawLines(&coreFil, pts.data(), static_cast<INT>(pts.size()));

        if (prog > 0.01f && prog < 0.999f) {
            const Gdiplus::PointF& head = pts.back();
            Gdiplus::Color hc = SamplePrismColor(1.45f + phaseShift, 255);
            DrawRadialBloom(g, head.X, head.Y, 10.0f * m_scale, hc.GetR(), hc.GetG(), hc.GetB(), 0.72f);
            DrawRadialBloom(g, head.X, head.Y, 5.0f * m_scale, 255, 255, 255, 0.85f);
        }
    }

    void DrawCardOuterRim(Gdiplus::Graphics& g, const Gdiplus::GraphicsPath& outerPath,
                          const Gdiplus::RectF& rect, float alphaMul = 1.0f) const {
        auto scA = [&](float base) -> BYTE {
            return static_cast<BYTE>(ClampF(base * alphaMul, 0.0f, 255.0f));
        };
        if (m_settings.theme == DialogTheme::SmoothGlassDark) {
            Gdiplus::LinearGradientBrush specGrad(
                Gdiplus::PointF(rect.X, rect.Y),
                Gdiplus::PointF(rect.GetRight(), rect.GetBottom()),
                Gdiplus::Color(scA(158.0f), 255, 255, 255), Gdiplus::Color(scA(112.0f), 255, 255, 255));
            Gdiplus::Color specCols[4] = {
                Gdiplus::Color(scA(158.0f), 255, 255, 255),
                Gdiplus::Color(scA(46.0f), 255, 255, 255),
                Gdiplus::Color(scA(34.0f), 255, 255, 255),
                Gdiplus::Color(scA(112.0f), 255, 255, 255)
            };
            float specPos[4] = {0.0f, 0.28f, 0.68f, 1.0f};
            specGrad.SetInterpolationColors(specCols, specPos, 4);
            Gdiplus::Pen rim(&specGrad, 1.15f * m_scale);
            g.DrawPath(&rim, &outerPath);
        } else if (m_settings.theme == DialogTheme::SmoothGlassLight) {
            Gdiplus::Pen fineEdge(Gdiplus::Color(scA(68.0f), 115, 120, 132), 1.0f);
            g.DrawPath(&fineEdge, &outerPath);
            Gdiplus::Pen outerRim(Gdiplus::Color(scA(225.0f), 255, 255, 255), 1.0f);
            g.DrawPath(&outerRim, &outerPath);
        } else if (m_settings.theme == DialogTheme::Legacy) {
            Gdiplus::Pen rim(Gdiplus::Color(scA(38.0f), 255, 255, 255), 1.0f);
            g.DrawPath(&rim, &outerPath);
        } else {
            Gdiplus::Pen rim(Gdiplus::Color(scA(54.0f), 18, 21, 24), 1.0f);
            g.DrawPath(&rim, &outerPath);
        }
    }

    void RenderAndPresent() {
        if (!m_hwnd || !m_dibBits || m_canvasW <= 0 || m_canvasH <= 0) return;

        int presentX = m_winX;
        int presentY = m_winY;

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
        const float outerR = 28.0f * m_scale;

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

        // Soft drop shadow
        DrawSoftDropShadow(g, m_cardRect.X, m_cardRect.Y, m_cardRect.Width, m_cardRect.Height, outerR, light ? 0.72f : 0.96f);

        Gdiplus::GraphicsPath outerPath;
        AddRoundRectPath(outerPath, m_cardRect.X, m_cardRect.Y, m_cardRect.Width, m_cardRect.Height, outerR);

        if (m_settings.theme == DialogTheme::SmoothGlassLight) {
            // Siri-Plus-Launchpad / macOS light liquid glass optics: true translucent milky shell + blur + sheen + thickness rim
            float tr = ClampF(static_cast<float>(m_settings.transparentPercent) / 100.0f, 0.1f, 0.9f);
            float alphaScale = 1.0f - (tr - 0.4f) * 0.52f;
            auto lA = [&](float base) -> BYTE { return static_cast<BYTE>(ClampF(base * alphaScale, 88.0f, 195.0f)); };
            if (blurredBmp) {
                auto st = g.Save();
                g.SetClip(&outerPath);
                drawBlurredBackdrop();

                Gdiplus::LinearGradientBrush lightBody(
                    Gdiplus::PointF(m_cardRect.X, m_cardRect.Y),
                    Gdiplus::PointF(m_cardRect.X, m_cardRect.GetBottom()),
                    Gdiplus::Color(lA(152.0f), 255, 255, 255), Gdiplus::Color(lA(114.0f), 238, 244, 252));
                Gdiplus::Color lCols[3] = {
                    Gdiplus::Color(lA(152.0f), 255, 255, 255),
                    Gdiplus::Color(lA(126.0f), 246, 249, 254),
                    Gdiplus::Color(lA(114.0f), 238, 244, 252)
                };
                float lPos[3] = {0.0f, 0.5f, 1.0f};
                lightBody.SetInterpolationColors(lCols, lPos, 3);
                lightBody.SetWrapMode(Gdiplus::WrapModeTileFlipXY);
                g.FillPath(&lightBody, &outerPath);

                float sheenH = (min)(m_cardRect.Height * 0.30f, 34.0f * m_scale);
                Gdiplus::RectF sheenRc(m_cardRect.X, m_cardRect.Y, m_cardRect.Width, sheenH);
                Gdiplus::LinearGradientBrush topSheen(
                    Gdiplus::PointF(sheenRc.X, sheenRc.Y),
                    Gdiplus::PointF(sheenRc.X, sheenRc.GetBottom()),
                    Gdiplus::Color(102, 255, 255, 255), Gdiplus::Color(0, 255, 255, 255));
                Gdiplus::Color shCols[3] = {
                    Gdiplus::Color(102, 255, 255, 255),
                    Gdiplus::Color(28, 255, 255, 255),
                    Gdiplus::Color(0, 255, 255, 255)
                };
                float shPos[3] = {0.0f, 0.45f, 1.0f};
                topSheen.SetInterpolationColors(shCols, shPos, 3);
                topSheen.SetWrapMode(Gdiplus::WrapModeTileFlipXY);
                g.FillRectangle(&topSheen, sheenRc);

                float bounceH = (min)(m_cardRect.Height * 0.22f, 22.0f * m_scale);
                Gdiplus::RectF bounceRc(m_cardRect.X, m_cardRect.GetBottom() - bounceH, m_cardRect.Width, bounceH);
                Gdiplus::LinearGradientBrush botBounce(
                    Gdiplus::PointF(bounceRc.X, bounceRc.Y),
                    Gdiplus::PointF(bounceRc.X, bounceRc.GetBottom()),
                    Gdiplus::Color(0, 215, 228, 255), Gdiplus::Color(30, 215, 228, 255));
                botBounce.SetWrapMode(Gdiplus::WrapModeTileFlipXY);
                g.FillRectangle(&botBounce, bounceRc);

                float insetTh = 2.5f * m_scale;
                Gdiplus::GraphicsPath thPath;
                AddRoundRectPath(thPath, m_cardRect.X + insetTh, m_cardRect.Y + insetTh,
                                 m_cardRect.Width - insetTh * 2.0f, m_cardRect.Height - insetTh * 2.0f,
                                 (max)(1.0f, outerR - insetTh));
                Gdiplus::Pen thPen(Gdiplus::Color(68, 255, 255, 255), 3.0f * m_scale);
                g.DrawPath(&thPen, &thPath);
                g.Restore(st);
            } else {
                Gdiplus::SolidBrush fallBr(Gdiplus::Color(214, 240, 246, 252));
                g.FillPath(&fallBr, &outerPath);
            }
            DrawCardOuterRim(g, outerPath, m_cardRect, 1.0f);
        } else if (m_settings.theme == DialogTheme::SmoothGlassDark) {
            // Siri-Plus-Launchpad dark liquid glass optics: clean live blur + 3-stop graphite body + clipped sheen/bounce
            float tr = ClampF(static_cast<float>(m_settings.transparentPercent) / 100.0f, 0.1f, 0.9f);
            float alphaScale = 1.0f - (tr - 0.4f) * 0.42f;
            auto cA = [&](float base) -> BYTE { return static_cast<BYTE>(ClampF(base * alphaScale, 60.0f, 220.0f)); };
            if (blurredBmp) {
                auto st = g.Save();
                g.SetClip(&outerPath);
                drawBlurredBackdrop();

                Gdiplus::LinearGradientBrush darkBody(
                    Gdiplus::PointF(m_cardRect.X, m_cardRect.Y),
                    Gdiplus::PointF(m_cardRect.X, m_cardRect.GetBottom()),
                    Gdiplus::Color(cA(176.0f), 28, 30, 35), Gdiplus::Color(cA(174.0f), 22, 24, 30));
                Gdiplus::Color dCols[3] = {
                    Gdiplus::Color(cA(176.0f), 28, 30, 35),
                    Gdiplus::Color(cA(164.0f), 19, 21, 26),
                    Gdiplus::Color(cA(174.0f), 22, 24, 30)
                };
                float dPos[3] = {0.0f, 0.5f, 1.0f};
                darkBody.SetInterpolationColors(dCols, dPos, 3);
                darkBody.SetWrapMode(Gdiplus::WrapModeTileFlipXY);
                g.FillPath(&darkBody, &outerPath);

                float sheenH = (min)(m_cardRect.Height * 0.30f, 32.0f * m_scale);
                Gdiplus::RectF sheenRc(m_cardRect.X, m_cardRect.Y, m_cardRect.Width, sheenH);
                Gdiplus::LinearGradientBrush topSheen(
                    Gdiplus::PointF(sheenRc.X, sheenRc.Y),
                    Gdiplus::PointF(sheenRc.X, sheenRc.GetBottom()),
                    Gdiplus::Color(36, 255, 255, 255), Gdiplus::Color(0, 255, 255, 255));
                Gdiplus::Color shCols[3] = {
                    Gdiplus::Color(36, 255, 255, 255),
                    Gdiplus::Color(10, 255, 255, 255),
                    Gdiplus::Color(0, 255, 255, 255)
                };
                float shPos[3] = {0.0f, 0.45f, 1.0f};
                topSheen.SetInterpolationColors(shCols, shPos, 3);
                topSheen.SetWrapMode(Gdiplus::WrapModeTileFlipXY);
                g.FillRectangle(&topSheen, sheenRc);

                float bounceH = (min)(m_cardRect.Height * 0.22f, 22.0f * m_scale);
                Gdiplus::RectF bounceRc(m_cardRect.X, m_cardRect.GetBottom() - bounceH, m_cardRect.Width, bounceH);
                Gdiplus::LinearGradientBrush botBounce(
                    Gdiplus::PointF(bounceRc.X, bounceRc.Y),
                    Gdiplus::PointF(bounceRc.X, bounceRc.GetBottom()),
                    Gdiplus::Color(0, 216, 224, 255), Gdiplus::Color(18, 216, 224, 255));
                botBounce.SetWrapMode(Gdiplus::WrapModeTileFlipXY);
                g.FillRectangle(&botBounce, bounceRc);

                float insetTh = 2.5f * m_scale;
                Gdiplus::GraphicsPath thPath;
                AddRoundRectPath(thPath, m_cardRect.X + insetTh, m_cardRect.Y + insetTh,
                                 m_cardRect.Width - insetTh * 2.0f, m_cardRect.Height - insetTh * 2.0f,
                                 (max)(1.0f, outerR - insetTh));
                Gdiplus::Pen thPen(Gdiplus::Color(22, 255, 255, 255), 3.0f * m_scale);
                g.DrawPath(&thPen, &thPath);
                g.Restore(st);
            } else {
                Gdiplus::SolidBrush fallBr(Gdiplus::Color(215, 20, 22, 27));
                g.FillPath(&fallBr, &outerPath);
            }
            DrawCardOuterRim(g, outerPath, m_cardRect, 1.0f);
        } else if (m_settings.theme == DialogTheme::Legacy) {
            Gdiplus::SolidBrush matBr(Gdiplus::Color(246, 20, 22, 27));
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

        RenderLiquidBorderProgress(g, outerPath, outerR);

        // Theme color palette for controls & DirectWrite
        const bool isGlassTheme = (m_settings.theme != DialogTheme::Legacy);
        const bool isLightGlass = (m_settings.theme == DialogTheme::SmoothGlassLight);
        Gdiplus::Color wellBg = isLightGlass
            ? Gdiplus::Color(102, 255, 255, 255)
            : (light ? Gdiplus::Color(16, 22, 26, 30) : (m_settings.theme == DialogTheme::Legacy ? Gdiplus::Color(255, 27, 30, 37) : Gdiplus::Color(20, 255, 255, 255)));
        Gdiplus::Color wellBd = isLightGlass
            ? Gdiplus::Color(58, 22, 26, 30)
            : (light ? Gdiplus::Color(36, 22, 26, 30) : Gdiplus::Color(44, 255, 255, 255));
        Gdiplus::Color subCardBg = isLightGlass
            ? Gdiplus::Color(138, 255, 255, 255)
            : (light ? Gdiplus::Color(192, 255, 255, 255) : (m_settings.theme == DialogTheme::Legacy ? Gdiplus::Color(255, 27, 30, 37) : Gdiplus::Color(20, 255, 255, 255)));
        Gdiplus::Color btnBg = isLightGlass
            ? Gdiplus::Color(142, 255, 255, 255)
            : (light ? Gdiplus::Color(196, 255, 255, 255) : (m_settings.theme == DialogTheme::Legacy ? Gdiplus::Color(255, 34, 38, 48) : Gdiplus::Color(26, 255, 255, 255)));
        Gdiplus::Color btnHover = isLightGlass
            ? Gdiplus::Color(198, 255, 255, 255)
            : (light ? Gdiplus::Color(246, 255, 255, 255) : (m_settings.theme == DialogTheme::Legacy ? Gdiplus::Color(255, 45, 50, 63) : Gdiplus::Color(48, 255, 255, 255)));

        // Header icon tile
        Gdiplus::RectF icTile(m_headerDragRect.X, m_headerDragRect.Y + 2.0f * m_scale, 38.0f * m_scale, 38.0f * m_scale);
        Gdiplus::GraphicsPath icP;
        AddRoundRectPath(icP, icTile.X, icTile.Y, icTile.Width, icTile.Height, 12.0f * m_scale);
        Gdiplus::SolidBrush icBr(subCardBg);
        g.FillPath(&icBr, &icP);
        Gdiplus::Pen icPen(wellBd, 1.0f);
        g.DrawPath(&icPen, &icP);

        // Vector document-arrow icon inside header tile (matches preview SVG)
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
            Gdiplus::PointF(ix(14.0f), iy(2.0f)),
            Gdiplus::PointF(ix(5.5f), iy(2.0f)),
            Gdiplus::PointF(ix(5.5f), iy(21.5f)),
            Gdiplus::PointF(ix(18.5f), iy(21.5f)),
            Gdiplus::PointF(ix(18.5f), iy(7.0f)),
            Gdiplus::PointF(ix(14.0f), iy(2.0f))
        };
        g.DrawPolygon(&glyphPen, docPts, 6);
        Gdiplus::PointF foldPts[3] = {
            Gdiplus::PointF(ix(14.0f), iy(2.0f)),
            Gdiplus::PointF(ix(14.0f), iy(7.0f)),
            Gdiplus::PointF(ix(18.5f), iy(7.0f))
        };
        g.DrawLines(&glyphPen, foldPts, 3);
        g.DrawLine(&glyphPen, ix(9.0f), iy(15.0f), ix(15.0f), iy(15.0f));
        Gdiplus::PointF dArrPts[3] = {
            Gdiplus::PointF(ix(12.2f), iy(12.2f)),
            Gdiplus::PointF(ix(15.0f), iy(15.0f)),
            Gdiplus::PointF(ix(12.2f), iy(17.8f))
        };
        g.DrawLines(&glyphPen, dArrPts, 3);

        // Pause & Minimize/Exit circular buttons
        auto drawCircleBtn = [&](const Gdiplus::RectF& r, bool isMinBtn, bool hovered) {
            Gdiplus::Color bg = hovered ? btnHover : btnBg;
            Gdiplus::Color rimCol = wellBd;
            if (isMinBtn) {
                if (m_processComplete && hovered) {
                    bg = Gdiplus::Color(232, 220, 56, 56);
                    rimCol = Gdiplus::Color(180, 255, 190, 190);
                } else if (m_settings.theme == DialogTheme::SmoothGlassDark) {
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

        // Pause / Play icon vector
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

        // Minimize horizontal stroke ("-") smoothly morphing into Exit ("x") on Process Complete!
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

        // Hairline divider
        Gdiplus::Pen divPen(light ? Gdiplus::Color(24, 22, 26, 30) : Gdiplus::Color(28, 255, 255, 255), 1.0f);
        g.DrawLine(&divPen, m_headerDragRect.X, m_hairlineY1,
                   m_minimizeRect.GetRight(), m_hairlineY1);

        // Route badges, real vector arrow, & speed chip (plus Drive header subtitle vector arrow)
        float txtX = m_headerDragRect.X + 50.0f * m_scale;
        float txtW = m_headerDragRect.Width - 50.0f * m_scale;
        std::wstring srcDrv = !m_telem.srcDrive.empty() ? m_telem.srcDrive : m_telem.srcFolder;
        std::wstring dstDrv = !m_telem.dstDrive.empty() ? m_telem.dstDrive : m_telem.dstFolder;
        std::wstring subPrefix = L"Drive : " + srcDrv;
        float subArrGap = 18.0f * m_scale;
        float maxPreW = (max)(40.0f * m_scale, txtW * 0.54f);
        float preW = (min)(maxPreW, MeasureD2DTextWidth(subPrefix, m_fmtSub));
        if (!m_processComplete) {
            Gdiplus::Pen subArrPen(light ? Gdiplus::Color(200, 45, 53, 60) : Gdiplus::Color(220, 238, 242, 246), 1.45f * m_scale);
            subArrPen.SetStartCap(Gdiplus::LineCapRound);
            subArrPen.SetEndCap(Gdiplus::LineCapRound);
            subArrPen.SetLineJoin(Gdiplus::LineJoinRound);
            float sax = txtX + preW + subArrGap * 0.5f;
            float say = m_headerDragRect.Y + 31.0f * m_scale;
            g.DrawLine(&subArrPen, sax - 4.2f * m_scale, say, sax + 4.2f * m_scale, say);
            Gdiplus::PointF sahPts[3] = {
                Gdiplus::PointF(sax + 1.0f * m_scale, say - 3.1f * m_scale),
                Gdiplus::PointF(sax + 4.2f * m_scale, say),
                Gdiplus::PointF(sax + 1.0f * m_scale, say + 3.1f * m_scale)
            };
            g.DrawLines(&subArrPen, sahPts, 3);
        }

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
        drawPillBox(m_routeSrcRect, wellBg);
        drawPillBox(m_routeDstRect, wellBg);
        drawPillBox(m_speedChipRect, subCardBg);
        {
            Gdiplus::Pen arrowPen(light ? Gdiplus::Color(210, 45, 53, 60) : Gdiplus::Color(225, 238, 242, 246), 1.65f * m_scale);
            arrowPen.SetStartCap(Gdiplus::LineCapRound);
            arrowPen.SetEndCap(Gdiplus::LineCapRound);
            arrowPen.SetLineJoin(Gdiplus::LineJoinRound);
            float ax = m_routeArrowX;
            float ay = m_routeSrcRect.Y + m_routeSrcRect.Height * 0.5f;
            g.DrawLine(&arrowPen, ax - 5.2f * m_scale, ay, ax + 5.2f * m_scale, ay);
            Gdiplus::PointF ahPts[3] = {
                Gdiplus::PointF(ax + 1.0f * m_scale, ay - 4.0f * m_scale),
                Gdiplus::PointF(ax + 5.2f * m_scale, ay),
                Gdiplus::PointF(ax + 1.0f * m_scale, ay + 4.0f * m_scale)
            };
            g.DrawLines(&arrowPen, ahPts, 3);
        }

        // Progress bar effect
        RenderProgressEffect(g);

        // Shared centered icon+label geometry for More details and Cancel buttons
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

        // Smooth chevron rotation (0 -> 180 deg) inside More details button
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

        // Smooth clipped & faded Expandable Details drawer cards + Speed Graph
        if (detEase > 0.02f) {
            auto stDet = g.Save();
            Gdiplus::RectF drawerClip(m_coreRect.X, m_hairlineY2 - 1.0f, m_coreRect.Width,
                                      (max)(2.0f, m_coreRect.GetBottom() - m_hairlineY2 + 1.0f));
            g.SetClip(drawerClip);
            Gdiplus::Color divBase = light ? Gdiplus::Color(24, 22, 26, 30) : Gdiplus::Color(28, 255, 255, 255);
            Gdiplus::Pen div2Pen(Gdiplus::Color(static_cast<BYTE>(static_cast<float>(divBase.GetA()) * detEase),
                                                divBase.GetR(), divBase.GetG(), divBase.GetB()),
                                 1.0f);
            g.DrawLine(&div2Pen, m_headerDragRect.X, m_hairlineY2, m_minimizeRect.GetRight(), m_hairlineY2);
            Gdiplus::Color subFade(static_cast<BYTE>(static_cast<float>(subCardBg.GetA()) * detEase),
                                   subCardBg.GetR(), subCardBg.GetG(), subCardBg.GetB());
            drawPillBox(m_graphBoxRect, subFade, 16.0f, detEase);
            RenderThroughputGraph(g, light, detEase);
            drawPillBox(m_statLeftRect, subFade, 16.0f, detEase);
            drawPillBox(m_statRightRect, subFade, 16.0f, detEase);
            g.Restore(stDet);
        }

        // In-dialog Warning / Conflict card (2 clean buttons: Replace / Try Again + Skip; Native UI removed)
        if (m_conflictAnim > 0.05f) {
            drawPillBox(m_conflictBoxRect, wellBg, 16.0f, 1.0f, false);
            Gdiplus::Color priFill = (m_hoverZone == HitZone::ConflictPrimaryBtn || m_hoverZone == HitZone::ConflictRetryBtn)
                ? (m_settings.theme == DialogTheme::Legacy ? Gdiplus::Color(255, 76, 144, 250) : (light ? Gdiplus::Color(255, 42, 50, 60) : Gdiplus::Color(255, 255, 255, 255)))
                : (m_settings.theme == DialogTheme::Legacy ? Gdiplus::Color(255, 59, 130, 246) : (light ? Gdiplus::Color(255, 28, 34, 40) : Gdiplus::Color(242, 255, 255, 255)));
            drawPillBox(m_confBtn1Rect, priFill, 11.0f, 1.0f, false);
            drawPillBox(m_confBtn2Rect, m_hoverZone == HitZone::ConflictSkipBtn ? btnHover : btnBg, 11.0f);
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

                D2D1_COLOR_F fg = light ? D2D1::ColorF(0.086f, 0.102f, 0.118f, 1.0f) : D2D1::ColorF(1.0f, 1.0f, 1.0f, 1.0f);
                D2D1_COLOR_F fgMuted = light ? D2D1::ColorF(0.18f, 0.21f, 0.24f, 0.96f) : D2D1::ColorF(0.93f, 0.95f, 0.97f, 0.94f);
                D2D1_COLOR_F fgDim = light ? D2D1::ColorF(0.24f, 0.27f, 0.30f, 0.94f) : D2D1::ColorF(0.88f, 0.90f, 0.94f, 0.88f);
                D2D1_COLOR_F fgCancel = m_processComplete ? D2D1::ColorF(fg.r, fg.g, fg.b, 0.45f) : fg;

                std::wstring headerTitle = m_processComplete ? L"Process Complete!" : m_telem.titleText;
                DrawD2DText(headerTitle, m_fmtTitle,
                            Gdiplus::RectF(txtX, m_headerDragRect.Y, txtW, 22.0f * m_scale), fg);

                if (m_processComplete) {
                    std::wstring totLine = L"Total : " + std::to_wstring((max)(1, m_telem.totalItems));
                    DrawD2DText(totLine, m_fmtSub,
                                Gdiplus::RectF(txtX, m_headerDragRect.Y + 22.0f * m_scale, txtW, 18.0f * m_scale), fgMuted);
                } else {
                    DrawD2DText(subPrefix, m_fmtSub,
                                Gdiplus::RectF(txtX, m_headerDragRect.Y + 22.0f * m_scale, preW + 2.0f * m_scale, 18.0f * m_scale), fgMuted);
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

                // Green Flash bar inline pill numeric % + short native ETA token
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

                // Metrics row directly below bar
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
                    DrawD2DText(m_telem.currentFile, m_fmtSmall,
                                Gdiplus::RectF(fileX, metY, fileW, 20.0f * m_scale), fgDim);
                }
                DrawD2DText(m_telem.etaText, m_fmtMonoReg,
                            Gdiplus::RectF(m_barRect.GetRight() - etaW, metY, etaW, 20.0f * m_scale),
                            fgMuted, DWRITE_TEXT_ALIGNMENT_TRAILING);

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

                if (m_conflictAnim > 0.05f) {
                    D2D1_COLOR_F priFg = (m_settings.theme == DialogTheme::Legacy || light)
                        ? D2D1::ColorF(1.0f, 1.0f, 1.0f, 1.0f)
                        : D2D1::ColorF(0.06f, 0.07f, 0.1f, 1.0f);
                    DrawD2DText(m_telem.conflictDesc.empty() ? L"Action needed on destination item" : m_telem.conflictDesc,
                                m_fmtSmall,
                                Gdiplus::RectF(m_conflictBoxRect.X + 12.0f * m_scale, m_conflictBoxRect.Y + 10.0f * m_scale,
                                               m_conflictBoxRect.Width - 24.0f * m_scale, 34.0f * m_scale), fg);
                    std::wstring priLabel = !m_telem.conflictBtnPrimary.empty()
                        ? m_telem.conflictBtnPrimary
                        : (m_telem.hasRetryBtn ? L"Try Again" : L"Replace");
                    std::wstring secLabel = !m_telem.conflictBtnSecondary.empty()
                        ? m_telem.conflictBtnSecondary
                        : L"Skip";
                    DrawD2DText(priLabel, m_fmtBtn, m_confBtn1Rect, priFg, DWRITE_TEXT_ALIGNMENT_CENTER);
                    DrawD2DText(secLabel, m_fmtBtn, m_confBtn2Rect, fg, DWRITE_TEXT_ALIGNMENT_CENTER);
                }

                m_d2dTarget->SetTransform(D2D1::Matrix3x2F::Identity());
                HRESULT hrEnd = m_d2dTarget->EndDraw();
                if (hrEnd == D2DERR_RECREATE_TARGET) {
                    InitDirect2DAndFonts();
                }
            }
        }

        g.ResetTransform();

        // Cancel confirmation modal ("Are you sure want to cancel ?") before cleanup overlay
        if (m_cancelConfirmAlpha > 0.01f && !m_canceling) {
            RenderCancelConfirmOverlay(outerPath, outerR);
        }

        // Full Dark Blur Cancel Overlay Pass (Covers entire copy dialog card cleanly while canceling!)
        if (m_cancelOverlayAlpha > 0.01f) {
            RenderCancelDarkBlurOverlay(outerPath, outerR);
        }

        // Present via UpdateLayeredWindow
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

    void RenderCancelConfirmOverlay(const Gdiplus::GraphicsPath& cardClipPath, float) {
        if (!m_dibBits) return;
        float cEase = EaseOutCubic(m_cancelConfirmAlpha);
        std::vector<uint32_t> tmp(static_cast<size_t>(m_canvasW) * m_canvasH);
        std::vector<uint32_t> copyPx(static_cast<size_t>(m_canvasW) * m_canvasH);
        memcpy(copyPx.data(), m_dibBits, static_cast<size_t>(m_canvasW) * m_canvasH * 4);
        int br = (max)(5, static_cast<int>(std::round(12.0f * m_scale * cEase)));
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
        BYTE scrimA = static_cast<BYTE>(202.0f * cEase);
        Gdiplus::SolidBrush darkScrim(Gdiplus::Color(scrimA, 5, 7, 11));
        g.FillPath(&darkScrim, &cardClipPath);

        float mw = (min)(m_cardRect.Width - 36.0f * m_scale, 344.0f * m_scale);
        float mh = 166.0f * m_scale;
        Gdiplus::RectF mr(m_cardRect.X + (m_cardRect.Width - mw) * 0.5f,
                          m_cardRect.Y + (m_cardRect.Height - mh) * 0.5f, mw, mh);

        // Amber warning triangle orb directly on borderless dark-blurred surface
        float orbSz = 36.0f * m_scale;
        Gdiplus::RectF orbRc(mr.X + (mr.Width - orbSz) * 0.5f, mr.Y + 16.0f * m_scale, orbSz, orbSz);
        Gdiplus::SolidBrush orbBg(Gdiplus::Color(static_cast<BYTE>(44.0f * cEase), 251, 191, 36));
        g.FillEllipse(&orbBg, orbRc);
        {
            Gdiplus::Pen warnPen(Gdiplus::Color(static_cast<BYTE>(255.0f * cEase), 251, 191, 36), 1.8f * m_scale);
            warnPen.SetStartCap(Gdiplus::LineCapRound);
            warnPen.SetEndCap(Gdiplus::LineCapRound);
            warnPen.SetLineJoin(Gdiplus::LineJoinRound);
            float wcx = orbRc.X + orbSz * 0.5f;
            float wcy = orbRc.Y + orbSz * 0.5f;
            Gdiplus::PointF tri[3] = {
                Gdiplus::PointF(wcx, wcy - 7.5f * m_scale),
                Gdiplus::PointF(wcx + 8.0f * m_scale, wcy + 6.5f * m_scale),
                Gdiplus::PointF(wcx - 8.0f * m_scale, wcy + 6.5f * m_scale)
            };
            g.DrawPolygon(&warnPen, tri, 3);
            g.DrawLine(&warnPen, wcx, wcy - 2.2f * m_scale, wcx, wcy + 1.8f * m_scale);
            g.DrawLine(&warnPen, wcx, wcy + 4.0f * m_scale, wcx, wcy + 4.3f * m_scale);
        }

        // Ok (crimson) & No (neutral dark pill) action buttons
        auto drawConfirmBtn = [&](const Gdiplus::RectF& rc, const Gdiplus::Color& fill, const Gdiplus::Color& rimC) {
            Gdiplus::GraphicsPath gp;
            AddRoundRectPath(gp, rc.X, rc.Y, rc.Width, rc.Height, 11.0f * m_scale);
            Gdiplus::SolidBrush sb(fill);
            g.FillPath(&sb, &gp);
            Gdiplus::Pen rp(rimC, 1.0f);
            g.DrawPath(&rp, &gp);
        };
        bool okHov = (m_hoverZone == HitZone::ConfirmCancelOk);
        bool noHov = (m_hoverZone == HitZone::ConfirmCancelNo);
        BYTE bA = static_cast<BYTE>(255.0f * cEase);
        drawConfirmBtn(m_confirmOkRect,
                       okHov ? Gdiplus::Color(bA, 239, 68, 68) : Gdiplus::Color(bA, 200, 38, 38),
                       Gdiplus::Color(static_cast<BYTE>(165.0f * cEase), 255, 160, 160));
        drawConfirmBtn(m_confirmNoRect,
                       Gdiplus::Color(static_cast<BYTE>((noHov ? 76.0f : 42.0f) * cEase), 255, 255, 255),
                       Gdiplus::Color(static_cast<BYTE>((noHov ? 110.0f : 56.0f) * cEase), 255, 255, 255));

        g.Restore(st);
        DrawCardOuterRim(g, cardClipPath, m_cardRect, cEase);
        g.Flush(Gdiplus::FlushIntentionSync);

        if (m_d2dTarget) {
            RECT brc = {0, 0, m_canvasW, m_canvasH};
            if (SUCCEEDED(m_d2dTarget->BindDC(m_memDC, &brc))) {
                m_d2dTarget->BeginDraw();
                m_d2dTarget->SetTextAntialiasMode(D2D1_TEXT_ANTIALIAS_MODE_GRAYSCALE);
                DrawD2DText(L"Are you sure you want to cancel?", m_fmtModalTitle,
                            Gdiplus::RectF(mr.X + 14.0f * m_scale, orbRc.GetBottom() + 9.0f * m_scale, mr.Width - 28.0f * m_scale, 24.0f * m_scale),
                            D2D1::ColorF(1.0f, 1.0f, 1.0f, cEase), DWRITE_TEXT_ALIGNMENT_CENTER);
                DrawD2DText(L"Current file transfer will be stopped.", m_fmtSmall,
                            Gdiplus::RectF(mr.X + 14.0f * m_scale, orbRc.GetBottom() + 33.0f * m_scale, mr.Width - 28.0f * m_scale, 18.0f * m_scale),
                            D2D1::ColorF(0.80f, 0.84f, 0.88f, cEase), DWRITE_TEXT_ALIGNMENT_CENTER);
                DrawD2DText(L"Ok", m_fmtBtn, m_confirmOkRect,
                            D2D1::ColorF(1.0f, 1.0f, 1.0f, cEase), DWRITE_TEXT_ALIGNMENT_CENTER);
                DrawD2DText(L"No", m_fmtBtn, m_confirmNoRect,
                            D2D1::ColorF(1.0f, 1.0f, 1.0f, cEase), DWRITE_TEXT_ALIGNMENT_CENTER);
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

    HitZone HitTest(float x, float y) const {
        if (m_canceling || m_isMinimizing) return HitZone::None;
        if (m_cancelConfirmOpen || m_cancelConfirmAlpha > 0.35f) {
            if (m_confirmOkRect.Contains(x, y)) return HitZone::ConfirmCancelOk;
            if (m_confirmNoRect.Contains(x, y)) return HitZone::ConfirmCancelNo;
            return HitZone::None;
        }
        if (!m_processComplete && m_pauseRect.Contains(x, y)) return HitZone::PauseBtn;
        if (m_minimizeRect.Contains(x, y)) return HitZone::MinimizeBtn;
        if (m_moreDetailsRect.Contains(x, y)) return HitZone::MoreDetailsBtn;
        if (!m_processComplete && m_cancelRect.Contains(x, y)) return HitZone::CancelBtn;
        if (m_conflictAnim > 0.4f) {
            if (m_confBtn1Rect.Contains(x, y)) return m_telem.hasRetryBtn ? HitZone::ConflictRetryBtn : HitZone::ConflictPrimaryBtn;
            if (m_confBtn2Rect.Contains(x, y)) return HitZone::ConflictSkipBtn;
        }
        if (m_headerDragRect.Contains(x, y)) return HitZone::HeaderDrag;
        return HitZone::None;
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
                // Coalesce burst settings updates queued back-to-back
                MSG peek;
                while (PeekMessageW(&peek, hwnd, kMsgSettingsReload, kMsgSettingsReload, PM_REMOVE)) {}
                bool hadRaw = !m_rawMonPixels.empty();
                m_settings = GetSettingsSnapshot();
                InitDirect2DAndFonts();
                ComputeMetrics();
                if (hadRaw) RebuildBlurredMonitorFromRaw();
                else if (UsesBlurBackdrop()) {
                    ShowWindow(hwnd, SW_HIDE);
                    CaptureMonitorSnapshotIfNeeded();
                    ShowWindow(hwnd, SW_SHOWNA);
                }
                RenderAndPresent();
                return 0;
            }
            case kMsgTelemetryReady: {
                if (m_bridge) {
                    std::lock_guard<std::mutex> lk(m_bridge->mu);
                    m_telem = m_bridge->snap;
                }
                if (m_telem.progress >= 0.999f && !m_telem.isInterrupted && !m_canceling) {
                    m_saw100 = true;
                }
                bool wantReveal = m_bridge && m_bridge->revealNativeForComplexConflict.exchange(false);
                if (wantReveal && !m_revealedNativeConflict) {
                    m_revealedNativeConflict = true;
                    if (m_rec) m_rec->revealedForConflict.store(true);
                    RestoreNativeWindowState(m_rec);
                    ShowWindow(m_hwnd, SW_HIDE);
                    SetForegroundWindow(m_rec->nativeHwnd);
                } else if (m_revealedNativeConflict && !m_telem.isInterrupted) {
                    m_revealedNativeConflict = false;
                    if (m_rec) m_rec->revealedForConflict.store(false);
                    SuppressNativeWindowVisual(m_rec);
                    CaptureMonitorSnapshotIfNeeded();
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
                if (m_bridge) {
                    m_bridge->stopWorker.store(true);
                    m_bridge->SignalWake();
                }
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
                    // Explorer finished and closed/pooled OperationStatusWindow; lock final telemetry and run 2s grace delay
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
                    CaptureMonitorSnapshotIfNeeded();
                    RenderAndPresent();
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
                    HitZone hz = HitTest(mx, my);
                    if (hz != m_hoverZone) {
                        m_hoverZone = hz;
                    }
                    SetCursor(LoadCursorW(nullptr, reinterpret_cast<LPCWSTR>(
                                                       hz == HitZone::None ? IDC_ARROW : (hz == HitZone::HeaderDrag ? IDC_SIZEALL : IDC_HAND))));
                }
                return 0;
            }
            case WM_LBUTTONDOWN: {
                float mx = static_cast<float>(GET_X_LPARAM(lParam));
                float my = static_cast<float>(GET_Y_LPARAM(lParam));
                HitZone hz = HitTest(mx, my);
                if (hz == HitZone::HeaderDrag && m_settings.allowDragMove) {
                    m_dragging = true;
                    GetCursorPos(&m_dragStartMouse);
                    m_dragOrigWinX = m_winX;
                    m_dragOrigWinY = m_winY;
                    SetCapture(hwnd);
                } else if (hz == HitZone::PauseBtn && m_bridge && !m_processComplete) {
                    m_bridge->reqPauseToggle.store(true);
                    m_bridge->SignalWake();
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
                    m_cancelConfirmOpen = true;
                } else if (hz == HitZone::ConfirmCancelNo) {
                    m_cancelConfirmOpen = false;
                } else if (hz == HitZone::ConfirmCancelOk && !m_canceling) {
                    m_cancelConfirmOpen = false;
                    m_canceling = true;
                    m_cancelFixed = false;
                    m_cancelProgress = 0.0f;
                    if (m_nativeEnded || !m_rec || !IsWindow(m_rec->nativeHwnd)) {
                        m_cancelFixed = true;
                        m_cancelFixedAt = GetTickCount64();
                    } else if (m_bridge) {
                        m_bridge->reqCancel.store(true);
                        m_bridge->SignalWake();
                    }
                } else if (hz == HitZone::ConflictPrimaryBtn && m_bridge) {
                    m_bridge->reqConflictAction.store(1);
                    m_bridge->SignalWake();
                } else if (hz == HitZone::ConflictSkipBtn && m_bridge) {
                    m_bridge->reqConflictAction.store(2);
                    m_bridge->SignalWake();
                } else if (hz == HitZone::ConflictRetryBtn && m_bridge) {
                    m_bridge->reqConflictAction.store(3);
                    m_bridge->SignalWake();
                }
                return 0;
            }
            case WM_KEYDOWN: {
                if (m_cancelConfirmOpen) {
                    if (wParam == VK_ESCAPE) {
                        m_cancelConfirmOpen = false;
                    } else if (wParam == VK_RETURN && !m_canceling) {
                        m_cancelConfirmOpen = false;
                        m_canceling = true;
                        m_cancelFixed = false;
                        m_cancelProgress = 0.0f;
                        if (m_nativeEnded || !m_rec || !IsWindow(m_rec->nativeHwnd)) {
                            m_cancelFixed = true;
                            m_cancelFixedAt = GetTickCount64();
                        } else if (m_bridge) {
                            m_bridge->reqCancel.store(true);
                            m_bridge->SignalWake();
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

    std::lock_guard<std::mutex> lk(g_sessionsMutex);
    for (auto it = g_overlayThreads.begin(); it != g_overlayThreads.end();) {
        if (WaitForSingleObject(*it, 0) == WAIT_OBJECT_0) {
            CloseHandle(*it);
            it = g_overlayThreads.erase(it);
        } else {
            ++it;
        }
    }
    if (g_sessions.find(hwnd) != g_sessions.end()) return;

    auto rec = std::make_shared<SessionRecord>();
    rec->nativeHwnd = hwnd;
    rec->slotIndex = static_cast<int>(g_sessions.size());

    struct StartArg {
        std::shared_ptr<SessionRecord> rec;
    };
    auto* arg = new StartArg{rec};
    HANDLE th = CreateThread(nullptr, 0, OverlaySessionThreadProc, arg, 0, nullptr);
    if (!th) {
        delete arg;
        return;
    }
    g_overlayThreads.push_back(th);
    g_sessions.emplace(hwnd, std::move(rec));
}

void CALLBACK WinEventCallback(HWINEVENTHOOK, DWORD event, HWND hwnd, LONG idObject, LONG idChild, DWORD, DWORD) {
    if (g_unloading.load()) return;
    if (idObject == OBJID_WINDOW && idChild == CHILDID_SELF && event == EVENT_OBJECT_SHOW) {
        TryAttachOperationWindow(hwnd);
    }
}

BOOL CALLBACK EnumScanProc(HWND hwnd, LPARAM) {
    TryAttachOperationWindow(hwnd);
    return !g_unloading.load();
}

DWORD WINAPI WatcherThreadProc(LPVOID) {
    g_watcherTid = GetCurrentThreadId();
    HWINEVENTHOOK hook = SetWinEventHook(
        EVENT_OBJECT_SHOW, EVENT_OBJECT_SHOW, nullptr,
        WinEventCallback, GetCurrentProcessId(), 0, WINEVENT_OUTOFCONTEXT);

    EnumWindows(EnumScanProc, 0);

    MSG msg;
    while (!g_unloading.load()) {
        while (PeekMessageW(&msg, nullptr, 0, 0, PM_REMOVE)) {
            if (msg.message == WM_QUIT) {
                if (hook) UnhookWinEvent(hook);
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

    if (hook) UnhookWinEvent(hook);
    return 0;
}

BOOL WINAPI Hook_ShowWindow(HWND hwnd, int nCmdShow) {
    if (!g_unloading.load() && nCmdShow != SW_HIDE && hwnd && IsWindow(hwnd)) {
        wchar_t cls[64] = {};
        if (GetClassNameW(hwnd, cls, 64) > 0 && wcscmp(cls, L"OperationStatusWindow") == 0) {
            bool revealed = false;
            {
                std::lock_guard<std::mutex> lk(g_sessionsMutex);
                auto it = g_sessions.find(hwnd);
                if (it != g_sessions.end() && it->second && it->second->revealedForConflict.load()) {
                    revealed = true;
                }
            }
            if (!revealed) {
                LONG_PTR ex = GetWindowLongPtrW(hwnd, GWL_EXSTYLE);
                {
                    std::lock_guard<std::mutex> lk(g_sessionsMutex);
                    if (g_preSavedExStyles.find(hwnd) == g_preSavedExStyles.end()) {
                        g_preSavedExStyles[hwnd] = ex;
                    }
                }
                ApplyNativeVisualSuppression(hwnd);
                if (g_watcherTid != 0) {
                    PostThreadMessageW(g_watcherTid, kMsgAttachNow, reinterpret_cast<WPARAM>(hwnd), 0);
                }
            }
        }
    }
    return g_origShowWindow(hwnd, nCmdShow);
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
    WNDCLASSEXW wc = {};
    wc.cbSize = sizeof(wc);
    wc.lpfnWndProc = &DialogOverlay::WndProc;
    wc.hInstance = hMod;
    wc.hCursor = LoadCursorW(nullptr, reinterpret_cast<LPCWSTR>(IDC_ARROW));
    wc.lpszClassName = kOverlayClassName;
    g_overlayClassAtom = RegisterClassExW(&wc);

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
        WaitForSingleObject(g_watcherThread, INFINITE);
        CloseHandle(g_watcherThread);
        g_watcherThread = nullptr;
        g_watcherTid = 0;
    }
    if (g_stopEvent) {
        CloseHandle(g_stopEvent);
        g_stopEvent = nullptr;
    }

    std::vector<std::shared_ptr<SessionRecord>> active;
    std::vector<HWND> overlays;
    std::vector<HANDLE> threadHandles;
    std::map<HWND, LONG_PTR> leftoverPreStyles;
    {
        std::lock_guard<std::mutex> lk(g_sessionsMutex);
        for (auto& kv : g_sessions) {
            active.push_back(kv.second);
        }
        for (auto& kv : g_activeOverlays) {
            overlays.push_back(kv.first);
        }
        threadHandles = std::move(g_overlayThreads);
        g_overlayThreads.clear();
        leftoverPreStyles = std::move(g_preSavedExStyles);
        g_preSavedExStyles.clear();
    }

    for (auto& rec : active) {
        RestoreNativeWindowState(rec);
        leftoverPreStyles.erase(rec->nativeHwnd);
        HWND ov = rec->overlayHwnd.load();
        if (ov && IsWindow(ov)) {
            PostMessageW(ov, kMsgForceExit, 0, 0);
        }
    }
    for (const auto& kv : leftoverPreStyles) {
        HWND hwnd = kv.first;
        if (hwnd && IsWindow(hwnd)) {
            RemoveNativeVisualSuppression(hwnd, kv.second, true);
        }
    }
    for (HWND ov : overlays) {
        if (ov && IsWindow(ov)) {
            PostMessageW(ov, kMsgForceExit, 0, 0);
        }
    }

    for (HANDLE h : threadHandles) {
        WaitForSingleObject(h, INFINITE);
        CloseHandle(h);
    }

    {
        std::lock_guard<std::mutex> lk(g_sessionsMutex);
        g_sessions.clear();
        g_activeOverlays.clear();
        g_preSavedExStyles.clear();
    }

    if (g_overlayClassAtom) {
        HMODULE hMod = nullptr;
        GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS | GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
                           reinterpret_cast<LPCWSTR>(&DialogOverlay::WndProc), &hMod);
        UnregisterClassW(kOverlayClassName, hMod);
        g_overlayClassAtom = 0;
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

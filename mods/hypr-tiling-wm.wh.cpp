// ==WindhawkMod==
// @id              hypr-tiling-wm
// @name            Hyprland Tiling WM
// @description     Dynamic Master-Stack and Monocle window tiling with configurable gaps, window controls, mouse drag-to-swap/resize, and per-desktop Alt+Tab isolation for Windows 11.
// @version         1.0.0
// @author          angelgcastillocode
// @github          https://github.com/angelgcastillocode
// @include         explorer.exe
// @architecture    x86-64
// @compilerOptions -lole32 -luser32 -ldwmapi -ladvapi32
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Hyprland Tiling WM

Dynamic **Master-Stack** and **Monocle** tiling window manager for Windows 11 (`explorer.exe`) with configurable inner/outer gaps, DWM invisible border compensation, reversible per-desktop `Alt + Tab` isolation, keyboard window controls, and mouse drag-to-swap/resize.

## Features

- **Multi-Monitor Master-Stack & Monocle Layouts:** Automatically tiles eligible windows per monitor on the active virtual desktop while preserving stable window ordering across focus changes.
- **Pixel-Accurate Gaps (`DWMWA_EXTENDED_FRAME_BOUNDS`):** Compensates Windows 11's invisible DWM resize borders so `innerGap` and `outerGap` align cleanly to monitor work areas.
- **Reversible `Alt + Tab` Virtual Desktop Isolation:** Sets `VirtualDesktopAltTabFilter = 1` while active so native `Alt + Tab` shows only windows on the current virtual desktop, restoring the prior Registry value on disable/unload.
- **Smart Mouse Interaction:**
  - **Drag-to-Swap:** Drag a tiled window onto another tiled window on the same monitor and release to swap their slots.
  - **Drag-to-Resize:** Drag the right edge of the Master window or the left edge of a Stack window to dynamically update that monitor's `masterRatio` (clamped `10%..90%`).
- **Native Title Bars Preserved (`WS_CAPTION`):** Deliberately retains `WS_CAPTION` so modern Windows 11 apps using Client-Side Decorations (Chrome/Edge, Windows Terminal, Electron/Antigravity, File Explorer tabs) keep working tabs, controls, and rounded corners.
- **Shell-Safe & Zero Global Keyboard Hooks:** Runs on a dedicated STA worker thread (`HWND_MESSAGE`) with `SWP_ASYNCWINDOWPOS`, 9-stage eligibility filtering (excluding cloaked, other-desktop, modal, blacklisted, UWP, and UIPI elevated windows), and no `WH_KEYBOARD_LL`.

## Hotkeys

| Shortcut | Action |
| :--- | :--- |
| `Win + Shift + Q` | Close active window (`WM_CLOSE`, protecting Shell windows and UIPI). Configurable via `closeWindowHotkey`. |
| `Win + Alt + M` | Toggle **Monocle** mode on the focused window (100% usable work area respecting `outerGap`). |
| `Win + Alt + N` | Minimize focused window and retile remaining windows immediately. |
| `Win + Alt + Enter` | Swap focused window with the Master window (or swap Master with first Stack window). |
| `Win + Alt + J` / `K` | Cycle focus to the next / previous tiled window on the current monitor (follows Monocle if active). |
| `Win + Alt + F` | Toggle manual floating state for the focused window. |
| `Win + Alt + H` / `L` | Decrease / increase Master area ratio by `ratioStep` on the current monitor. |
| `Win + Alt + T` | Pause / resume tiling globally. |
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- enabledByDefault: true
  $name: Enable tiling on startup
  $description: Automatically tile eligible windows as soon as the mod loads (toggle anytime with Win+Alt+T).
- isolateAltTabPerDesktop: true
  $name: Isolate Alt+Tab to current virtual desktop
  $description: Set VirtualDesktopAltTabFilter=1 while active so native Alt+Tab only shows windows on the current virtual desktop (restores previous setting on unload).
- closeWindowHotkey: "Win+Shift+Q"
  $name: Close active window hotkey
  $description: Shortcut to send WM_CLOSE to the focused non-shell window (uses RegisterHotKey with DispatchMessageW fallback if reserved by Explorer).
- innerGap: 8
  $name: Inner gap (px)
  $description: Space in pixels between adjacent tiled windows (0-64).
- outerGap: 12
  $name: Outer gap (px)
  $description: Space in pixels between tiled windows and monitor work area edges (0-64).
- masterRatio: 55
  $name: Default Master area ratio (%)
  $description: Initial percentage of monitor width occupied by the Master window (10-90).
- ratioStep: 5
  $name: Master ratio adjustment step (%)
  $description: Percentage step when resizing Master area with Win+Alt+H and Win+Alt+L (1-25).
- newWindowAsMaster: false
  $name: Open new windows as Master
  $description: Place newly opened eligible windows in the Master slot instead of appending them to the Stack.
- debounceMs: 40
  $name: Layout debounce delay (ms)
  $description: Consolidation delay in milliseconds before recalculating layout after window events (15-250).
- excludedProcesses: "Taskmgr.exe,calc.exe,ApplicationFrameHost.exe:CalculatorApp.exe,SnippingTool.exe,7zFM.exe,msiexec.exe"
  $name: Excluded processes (comma-separated)
  $description: Comma-separated list of executable names (.exe) that should always remain floating.
- debugLogging: false
  $name: Enable diagnostic logging
  $description: Log window eligibility decisions, layout geometry calculations, mouse swap/resize, and hotkey events to Windhawk log output.
*/
// ==/WindhawkModSettings==

#include <windows.h>
#include <dwmapi.h>
#include <objbase.h>

#include <algorithm>
#include <atomic>
#include <cmath>
#include <cstdint>
#include <cwchar>
#include <cwctype>
#include <mutex>
#include <string>
#include <unordered_map>
#include <unordered_set>
#include <vector>

#ifndef DWMWA_CLOAKED
#define DWMWA_CLOAKED 14
#endif

#ifndef DWMWA_EXTENDED_FRAME_BOUNDS
#define DWMWA_EXTENDED_FRAME_BOUNDS 9
#endif

#ifndef EVENT_OBJECT_CLOAKED
#define EVENT_OBJECT_CLOAKED 0x8017
#endif

#ifndef EVENT_OBJECT_UNCLOAKED
#define EVENT_OBJECT_UNCLOAKED 0x8018
#endif

#ifndef MOD_NOREPEAT
#define MOD_NOREPEAT 0x4000
#endif

namespace {

// -----------------------------------------------------------------------------
// Minimal self-contained RAII helpers (no <wrl/client.h> or -luuid required)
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

    void** PutVoid() noexcept {
        Reset();
        return reinterpret_cast<void**>(&ptr_);
    }

   private:
    T* ptr_ = nullptr;
};

class ScopedHandle {
   public:
    ScopedHandle() noexcept = default;
    explicit ScopedHandle(HANDLE handle) noexcept : handle_(handle) {}
    ~ScopedHandle() noexcept { Reset(); }

    ScopedHandle(const ScopedHandle&) = delete;
    ScopedHandle& operator=(const ScopedHandle&) = delete;

    ScopedHandle(ScopedHandle&& other) noexcept : handle_(other.handle_) {
        other.handle_ = nullptr;
    }

    ScopedHandle& operator=(ScopedHandle&& other) noexcept {
        if (this != &other) {
            Reset();
            handle_ = other.handle_;
            other.handle_ = nullptr;
        }
        return *this;
    }

    void Reset(HANDLE newHandle = nullptr) noexcept {
        if (handle_ && handle_ != INVALID_HANDLE_VALUE) {
            CloseHandle(handle_);
        }
        handle_ = newHandle;
    }

    HANDLE Get() const noexcept { return handle_; }
    explicit operator bool() const noexcept {
        return handle_ != nullptr && handle_ != INVALID_HANDLE_VALUE;
    }

   private:
    HANDLE handle_ = nullptr;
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
// Inline COM GUIDs & IVirtualDesktopManager (public Windows 10/11 interface)
// -----------------------------------------------------------------------------

constexpr GUID kCLSID_VirtualDesktopManager = {
    0xAA509086, 0x5CA9, 0x4C25, {0x8F, 0x95, 0x58, 0x9D, 0x3C, 0x07, 0xB4, 0x8A}
};

constexpr GUID kIID_IVirtualDesktopManager = {
    0xA5CD92FF, 0x29BE, 0x454C, {0x8D, 0x04, 0xD8, 0x28, 0x79, 0xFB, 0x3F, 0x1B}
};

struct IVirtualDesktopManager : public IUnknown {
    virtual HRESULT STDMETHODCALLTYPE IsWindowOnCurrentVirtualDesktop(
        HWND topLevelWindow,
        BOOL* onCurrentDesktop) = 0;
    virtual HRESULT STDMETHODCALLTYPE GetWindowDesktopId(
        HWND topLevelWindow,
        GUID* desktopId) = 0;
    virtual HRESULT STDMETHODCALLTYPE MoveWindowToDesktop(
        HWND topLevelWindow,
        REFGUID desktopId) = 0;
};

// -----------------------------------------------------------------------------
// Constants, Message IDs, Timer IDs, and Hotkey IDs
// -----------------------------------------------------------------------------

constexpr wchar_t kExplorerAdvancedSubKey[] =
    L"Software\\Microsoft\\Windows\\CurrentVersion\\Explorer\\Advanced";
constexpr wchar_t kAltTabFilterValueName[] = L"VirtualDesktopAltTabFilter";
constexpr wchar_t kMsgWindowClassName[] = L"Windhawk_HyprTilingWM_MsgWnd";

constexpr UINT WM_APP_RELOAD_SETTINGS = WM_APP + 1;
constexpr UINT WM_APP_CLOSE_ACTIVE = WM_APP + 2;
constexpr UINT WM_APP_SHUTDOWN = WM_APP + 3;

constexpr UINT_PTR kTimerRetile = 1;
constexpr UINT_PTR kTimerCooldown = 2;
constexpr UINT kCooldownMs = 30;
constexpr UINT kPostRestoreRetileMs = 90;

enum HotkeyId : int {
    kHotkeySwapMaster = 101,
    kHotkeyToggleMonocle = 102,
    kHotkeyMinimize = 103,
    kHotkeyFocusNext = 104,
    kHotkeyFocusPrev = 105,
    kHotkeyToggleFloat = 106,
    kHotkeyRatioDec = 107,
    kHotkeyRatioInc = 108,
    kHotkeyToggleTiling = 109,
    kHotkeyCloseWindow = 110,
};

struct BaseHotkeySpec {
    int id;
    UINT modifiers;
    UINT vk;
    const wchar_t* label;
};

constexpr BaseHotkeySpec kBaseHotkeys[] = {
    {kHotkeySwapMaster, MOD_WIN | MOD_ALT, VK_RETURN, L"Win+Alt+Enter (Swap Master)"},
    {kHotkeyToggleMonocle, MOD_WIN | MOD_ALT, 'M', L"Win+Alt+M (Toggle Monocle)"},
    {kHotkeyMinimize, MOD_WIN | MOD_ALT, 'N', L"Win+Alt+N (Minimize Window)"},
    {kHotkeyFocusNext, MOD_WIN | MOD_ALT, 'J', L"Win+Alt+J (Focus Next)"},
    {kHotkeyFocusPrev, MOD_WIN | MOD_ALT, 'K', L"Win+Alt+K (Focus Prev)"},
    {kHotkeyToggleFloat, MOD_WIN | MOD_ALT, 'F', L"Win+Alt+F (Toggle Floating)"},
    {kHotkeyRatioDec, MOD_WIN | MOD_ALT, 'H', L"Win+Alt+H (Decrease Master Ratio)"},
    {kHotkeyRatioInc, MOD_WIN | MOD_ALT, 'L', L"Win+Alt+L (Increase Master Ratio)"},
    {kHotkeyToggleTiling, MOD_WIN | MOD_ALT, 'T', L"Win+Alt+T (Toggle Tiling)"},
};

// -----------------------------------------------------------------------------
// Settings & Shared Synchronization State
// -----------------------------------------------------------------------------

struct ModSettings {
    bool enabledByDefault = true;
    bool isolateAltTabPerDesktop = true;
    std::wstring closeWindowHotkey = L"Win+Shift+Q";
    int innerGap = 8;
    int outerGap = 12;
    int masterRatio = 55;
    int ratioStep = 5;
    bool newWindowAsMaster = false;
    int debounceMs = 40;
    std::unordered_set<std::wstring> excludedProcesses;
    bool debugLogging = false;
};

struct AltTabFilterBackup {
    bool captured = false;
    bool existed = false;
    DWORD originalValue = 0;
    bool modifiedByMod = false;
};

struct ParsedHotkey {
    UINT modifiers = 0;
    UINT vk = 0;
    bool valid = false;
};

// Settings bridge (only locked on Wh_ModInit / Wh_ModSettingsChanged / reload)
std::mutex g_settingsMutex;
ModSettings g_sharedSettings;

// Reversible Registry backup state for VirtualDesktopAltTabFilter
std::mutex g_altTabMutex;
AltTabFilterBackup g_altTabBackup;

// Lock-free atomics for DispatchMessageW_Hook fast-path and shutdown
std::atomic<bool> g_shuttingDown{false};
std::atomic<bool> g_debugLogging{false};
std::atomic<bool> g_interceptCloseInShell{false};
std::atomic<UINT> g_interceptCloseMods{0};
std::atomic<UINT> g_interceptCloseVk{0};
std::atomic<HWND> g_msgHwnd{nullptr};

// Worker thread lifecycle handles (managed on Windhawk init/uninit thread)
HANDLE g_workerThread = nullptr;
HANDLE g_workerReadyEvent = nullptr;
std::atomic<bool> g_workerInitOk{false};

using DispatchMessageW_t = LRESULT(WINAPI*)(const MSG* lpMsg);
DispatchMessageW_t DispatchMessageW_Original = nullptr;

// -----------------------------------------------------------------------------
// String & Parsing Utilities
// -----------------------------------------------------------------------------

std::wstring TrimWhitespace(std::wstring_view input) {
    size_t start = 0;
    while (start < input.size() && std::iswspace(input[start])) {
        ++start;
    }
    size_t end = input.size();
    while (end > start && std::iswspace(input[end - 1])) {
        --end;
    }
    return std::wstring(input.substr(start, end - start));
}

std::wstring ToLowerCopy(std::wstring_view input) {
    std::wstring out;
    out.reserve(input.size());
    for (wchar_t ch : input) {
        out.push_back(static_cast<wchar_t>(std::towlower(ch)));
    }
    return out;
}

std::unordered_set<std::wstring> ParseExcludedProcesses(const wchar_t* csv) {
    std::unordered_set<std::wstring> result;
    if (!csv || !*csv) {
        return result;
    }

    std::wstring_view view(csv);
    size_t pos = 0;
    while (pos <= view.size()) {
        size_t comma = view.find(L',', pos);
        std::wstring_view token = (comma == std::wstring_view::npos)
                                      ? view.substr(pos)
                                      : view.substr(pos, comma - pos);
        std::wstring cleaned = ToLowerCopy(TrimWhitespace(token));
        if (!cleaned.empty()) {
            result.insert(std::move(cleaned));
        }
        if (comma == std::wstring_view::npos) {
            break;
        }
        pos = comma + 1;
    }
    return result;
}

ParsedHotkey ParseHotkeyString(const std::wstring& spec) {
    ParsedHotkey parsed{};
    std::wstring trimmed = TrimWhitespace(spec);
    if (trimmed.empty()) {
        return parsed;
    }

    UINT mods = 0;
    UINT vk = 0;
    size_t keyTokenCount = 0;

    std::wstring_view view(trimmed);
    size_t pos = 0;
    while (pos <= view.size()) {
        size_t plus = view.find(L'+', pos);
        std::wstring_view rawTok = (plus == std::wstring_view::npos)
                                       ? view.substr(pos)
                                       : view.substr(pos, plus - pos);
        std::wstring tok = ToLowerCopy(TrimWhitespace(rawTok));
        if (!tok.empty()) {
            if (tok == L"win" || tok == L"super" || tok == L"meta") {
                mods |= MOD_WIN;
            } else if (tok == L"alt") {
                mods |= MOD_ALT;
            } else if (tok == L"ctrl" || tok == L"control") {
                mods |= MOD_CONTROL;
            } else if (tok == L"shift") {
                mods |= MOD_SHIFT;
            } else {
                ++keyTokenCount;
                if (tok.size() == 1) {
                    wchar_t c = tok[0];
                    if (c >= L'a' && c <= L'z') {
                        vk = static_cast<UINT>(L'A' + (c - L'a'));
                    } else if (c >= L'0' && c <= L'9') {
                        vk = static_cast<UINT>(c);
                    } else {
                        return ParsedHotkey{};
                    }
                } else if (tok[0] == L'f' && tok.size() <= 3) {
                    wchar_t* endPtr = nullptr;
                    unsigned long fNum = std::wcstoul(tok.c_str() + 1, &endPtr, 10);
                    if (endPtr && *endPtr == L'\0' && fNum >= 1 && fNum <= 24) {
                        vk = static_cast<UINT>(VK_F1 + (fNum - 1));
                    } else {
                        return ParsedHotkey{};
                    }
                } else if (tok == L"enter" || tok == L"return") {
                    vk = VK_RETURN;
                } else if (tok == L"esc" || tok == L"escape") {
                    vk = VK_ESCAPE;
                } else if (tok == L"space") {
                    vk = VK_SPACE;
                } else if (tok == L"tab") {
                    vk = VK_TAB;
                } else if (tok == L"backspace" || tok == L"back") {
                    vk = VK_BACK;
                } else if (tok == L"delete" || tok == L"del") {
                    vk = VK_DELETE;
                } else if (tok == L"up") {
                    vk = VK_UP;
                } else if (tok == L"down") {
                    vk = VK_DOWN;
                } else if (tok == L"left") {
                    vk = VK_LEFT;
                } else if (tok == L"right") {
                    vk = VK_RIGHT;
                } else {
                    return ParsedHotkey{};
                }
            }
        }

        if (plus == std::wstring_view::npos) {
            break;
        }
        pos = plus + 1;
    }

    if (mods == 0 || vk == 0 || keyTokenCount != 1) {
        return ParsedHotkey{};
    }

    parsed.modifiers = mods;
    parsed.vk = vk;
    parsed.valid = true;
    return parsed;
}

std::wstring GetSettingStringCopy(PCWSTR name, PCWSTR fallback) {
    PCWSTR raw = Wh_GetStringSetting(name);
    std::wstring result = (raw != nullptr) ? std::wstring(raw) : std::wstring(fallback);
    if (raw != nullptr) {
        Wh_FreeStringSetting(raw);
    }
    return result;
}

ModSettings LoadSettingsFromWindhawk() {
    ModSettings s;
    s.enabledByDefault = Wh_GetIntSetting(L"enabledByDefault") != 0;
    s.isolateAltTabPerDesktop = Wh_GetIntSetting(L"isolateAltTabPerDesktop") != 0;
    s.closeWindowHotkey = GetSettingStringCopy(L"closeWindowHotkey", L"Win+Shift+Q");
    s.innerGap = std::clamp(Wh_GetIntSetting(L"innerGap"), 0, 64);
    s.outerGap = std::clamp(Wh_GetIntSetting(L"outerGap"), 0, 64);
    s.masterRatio = std::clamp(Wh_GetIntSetting(L"masterRatio"), 10, 90);
    s.ratioStep = std::clamp(Wh_GetIntSetting(L"ratioStep"), 1, 25);
    s.newWindowAsMaster = Wh_GetIntSetting(L"newWindowAsMaster") != 0;
    s.debounceMs = std::clamp(Wh_GetIntSetting(L"debounceMs"), 15, 250);
    std::wstring excludedRaw = GetSettingStringCopy(L"excludedProcesses", L"");
    s.excludedProcesses = ParseExcludedProcesses(excludedRaw.c_str());
    s.debugLogging = Wh_GetIntSetting(L"debugLogging") != 0;

    g_debugLogging.store(s.debugLogging, std::memory_order_relaxed);
    {
        std::lock_guard<std::mutex> lock(g_settingsMutex);
        g_sharedSettings = s;
    }
    return s;
}

// -----------------------------------------------------------------------------
// Reversible Virtual Desktop Alt+Tab Isolation
// -----------------------------------------------------------------------------

void NotifyTraySettingsAsync() {
    SendNotifyMessageW(
        HWND_BROADCAST,
        WM_SETTINGCHANGE,
        0,
        reinterpret_cast<LPARAM>(L"TraySettings")
    );
}

void RestoreAltTabIsolationLocked() {
    if (!g_altTabBackup.captured || !g_altTabBackup.modifiedByMod) {
        return;
    }

    LSTATUS status = ERROR_SUCCESS;
    if (g_altTabBackup.existed) {
        DWORD origVal = g_altTabBackup.originalValue;
        status = RegSetKeyValueW(
            HKEY_CURRENT_USER,
            kExplorerAdvancedSubKey,
            kAltTabFilterValueName,
            REG_DWORD,
            &origVal,
            sizeof(origVal)
        );
        if (status == ERROR_SUCCESS) {
            Wh_Log(L"[hypr-tiling-wm] Restored VirtualDesktopAltTabFilter to original value %lu",
                   static_cast<unsigned long>(origVal));
        } else {
            Wh_Log(L"[hypr-tiling-wm] Failed to restore VirtualDesktopAltTabFilter (status=%ld)", status);
        }
    } else {
        status = RegDeleteKeyValueW(
            HKEY_CURRENT_USER,
            kExplorerAdvancedSubKey,
            kAltTabFilterValueName
        );
        if (status == ERROR_SUCCESS || status == ERROR_FILE_NOT_FOUND) {
            Wh_Log(L"[hypr-tiling-wm] Restored VirtualDesktopAltTabFilter by removing mod-created value");
        } else {
            Wh_Log(L"[hypr-tiling-wm] Failed to delete VirtualDesktopAltTabFilter (status=%ld)", status);
        }
    }

    g_altTabBackup.modifiedByMod = false;
    NotifyTraySettingsAsync();
}

void ApplyAltTabIsolation(bool enable) {
    std::lock_guard<std::mutex> lock(g_altTabMutex);

    if (!g_altTabBackup.captured) {
        DWORD currentVal = 0;
        DWORD currentSize = sizeof(currentVal);
        LSTATUS readStatus = RegGetValueW(
            HKEY_CURRENT_USER,
            kExplorerAdvancedSubKey,
            kAltTabFilterValueName,
            RRF_RT_REG_DWORD,
            nullptr,
            &currentVal,
            &currentSize
        );

        if (readStatus == ERROR_SUCCESS) {
            g_altTabBackup.existed = true;
            g_altTabBackup.originalValue = currentVal;
            g_altTabBackup.captured = true;
        } else if (readStatus == ERROR_FILE_NOT_FOUND) {
            g_altTabBackup.existed = false;
            g_altTabBackup.originalValue = 0;
            g_altTabBackup.captured = true;
        } else {
            Wh_Log(L"[hypr-tiling-wm] Failed to read VirtualDesktopAltTabFilter (status=%ld)", readStatus);
            return;
        }
    }

    if (!enable) {
        RestoreAltTabIsolationLocked();
        return;
    }

    DWORD currentVal = 0;
    DWORD currentSize = sizeof(currentVal);
    LSTATUS readStatus = RegGetValueW(
        HKEY_CURRENT_USER,
        kExplorerAdvancedSubKey,
        kAltTabFilterValueName,
        RRF_RT_REG_DWORD,
        nullptr,
        &currentVal,
        &currentSize
    );

    if (readStatus == ERROR_SUCCESS && currentVal == 1) {
        if (g_debugLogging.load(std::memory_order_relaxed)) {
            Wh_Log(L"[hypr-tiling-wm] VirtualDesktopAltTabFilter is already 1 (no Registry write needed)");
        }
        return;
    }

    DWORD desired = 1;
    LSTATUS writeStatus = RegSetKeyValueW(
        HKEY_CURRENT_USER,
        kExplorerAdvancedSubKey,
        kAltTabFilterValueName,
        REG_DWORD,
        &desired,
        sizeof(desired)
    );
    if (writeStatus == ERROR_SUCCESS) {
        g_altTabBackup.modifiedByMod = true;
        NotifyTraySettingsAsync();
        Wh_Log(L"[hypr-tiling-wm] Set VirtualDesktopAltTabFilter=1 and broadcasted WM_SETTINGCHANGE (TraySettings)");
    } else {
        Wh_Log(L"[hypr-tiling-wm] Failed to write VirtualDesktopAltTabFilter=1 (status=%ld)", writeStatus);
    }
}

void RestoreAltTabIsolation() {
    std::lock_guard<std::mutex> lock(g_altTabMutex);
    RestoreAltTabIsolationLocked();
}

// -----------------------------------------------------------------------------
// Window Introspection, Geometry, Shell Protection, UWP & UIPI Helpers
// -----------------------------------------------------------------------------

std::wstring GetWindowClassString(HWND hwnd) {
    wchar_t buf[256] = {};
    int len = GetClassNameW(hwnd, buf, static_cast<int>(std::size(buf)));
    return (len > 0) ? std::wstring(buf, static_cast<size_t>(len)) : std::wstring();
}

std::wstring GetWindowTitleString(HWND hwnd) {
    wchar_t buf[256] = {};
    int len = GetWindowTextW(hwnd, buf, static_cast<int>(std::size(buf)));
    return (len > 0) ? std::wstring(buf, static_cast<size_t>(len)) : std::wstring();
}

bool GetVisibleWindowFrame(HWND hwnd, RECT* outRect) {
    if (!hwnd || !outRect) {
        return false;
    }
    if (SUCCEEDED(DwmGetWindowAttribute(hwnd, DWMWA_EXTENDED_FRAME_BOUNDS, outRect, sizeof(*outRect)))) {
        return true;
    }
    return GetWindowRect(hwnd, outRect) != FALSE;
}

bool IsShellProtectedWindow(HWND hwnd) {
    if (!hwnd || !IsWindow(hwnd)) {
        return true;
    }

    const std::wstring className = GetWindowClassString(hwnd);
    if (className.empty()) {
        return true;
    }

    if (className == L"Progman" ||
        className == L"WorkerW" ||
        className == L"Shell_TrayWnd" ||
        className == L"Shell_SecondaryTrayWnd") {
        return true;
    }

    if (className == L"Windows.UI.Core.CoreWindow") {
        DWORD pid = 0;
        GetWindowThreadProcessId(hwnd, &pid);
        if (pid == GetCurrentProcessId()) {
            return true;
        }
    }

    return false;
}

bool IsStage3ExcludedClass(const std::wstring& className) {
    if (className == L"CabinetWClass") {
        return false;
    }

    return className == L"Progman" ||
           className == L"WorkerW" ||
           className == L"Shell_TrayWnd" ||
           className == L"Shell_SecondaryTrayWnd" ||
           className == L"Windows.UI.Core.CoreWindow" ||
           className == L"XamlExplorerHostIslandWindow" ||
           className == L"#32768";
}

enum class ProcessQueryStatus {
    Ok,
    AccessDeniedUipi,
    Failed,
};

ProcessQueryStatus QueryProcessExeBaseName(HANDLE hProc, std::wstring* outBaseName) {
    wchar_t pathBuf[1024] = {};
    DWORD pathLen = static_cast<DWORD>(std::size(pathBuf));
    if (!QueryFullProcessImageNameW(hProc, 0, pathBuf, &pathLen)) {
        DWORD err = GetLastError();
        return (err == ERROR_ACCESS_DENIED) ? ProcessQueryStatus::AccessDeniedUipi
                                            : ProcessQueryStatus::Failed;
    }

    std::wstring_view fullPath(pathBuf, pathLen);
    size_t slashPos = fullPath.find_last_of(L"\\/");
    std::wstring_view base = (slashPos == std::wstring_view::npos)
                                 ? fullPath
                                 : fullPath.substr(slashPos + 1);
    *outBaseName = std::wstring(base);
    return ProcessQueryStatus::Ok;
}

ProcessQueryStatus CheckProcessIntegrityUipi(HANDLE hProc, bool* outIsElevated) {
    *outIsElevated = false;

    HANDLE rawToken = nullptr;
    if (!OpenProcessToken(hProc, TOKEN_QUERY, &rawToken)) {
        DWORD err = GetLastError();
        if (err == ERROR_ACCESS_DENIED) {
            *outIsElevated = true;
            return ProcessQueryStatus::AccessDeniedUipi;
        }
        return ProcessQueryStatus::Failed;
    }
    ScopedHandle hToken(rawToken);

    DWORD needed = 0;
    GetTokenInformation(hToken.Get(), TokenIntegrityLevel, nullptr, 0, &needed);
    if (needed == 0 || GetLastError() != ERROR_INSUFFICIENT_BUFFER) {
        DWORD err = GetLastError();
        if (err == ERROR_ACCESS_DENIED) {
            *outIsElevated = true;
            return ProcessQueryStatus::AccessDeniedUipi;
        }
        return ProcessQueryStatus::Failed;
    }

    std::vector<BYTE> buffer(needed);
    if (!GetTokenInformation(hToken.Get(), TokenIntegrityLevel, buffer.data(), needed, &needed)) {
        DWORD err = GetLastError();
        if (err == ERROR_ACCESS_DENIED) {
            *outIsElevated = true;
            return ProcessQueryStatus::AccessDeniedUipi;
        }
        return ProcessQueryStatus::Failed;
    }

    const auto* til = reinterpret_cast<const TOKEN_MANDATORY_LABEL*>(buffer.data());
    if (!til->Label.Sid) {
        return ProcessQueryStatus::Failed;
    }

    const UCHAR subAuthCount = *GetSidSubAuthorityCount(til->Label.Sid);
    if (subAuthCount == 0) {
        return ProcessQueryStatus::Failed;
    }

    const DWORD integrityRid = *GetSidSubAuthority(til->Label.Sid, subAuthCount - 1);
    if (integrityRid >= SECURITY_MANDATORY_HIGH_RID) {
        *outIsElevated = true;
    }
    return ProcessQueryStatus::Ok;
}

struct UwpChildSearch {
    DWORD hostPid = 0;
    DWORD childPid = 0;
};

BOOL CALLBACK EnumUwpChildProc(HWND childHwnd, LPARAM lParam) {
    auto* search = reinterpret_cast<UwpChildSearch*>(lParam);
    wchar_t cls[64] = {};
    int len = GetClassNameW(childHwnd, cls, static_cast<int>(std::size(cls)));
    if (len > 0 && std::wcscmp(cls, L"Windows.UI.Core.CoreWindow") == 0) {
        DWORD pid = 0;
        GetWindowThreadProcessId(childHwnd, &pid);
        if (pid != 0 && pid != search->hostPid) {
            search->childPid = pid;
            return FALSE;
        }
    }
    return TRUE;
}

bool IsWindowElevatedUipi(HWND hwnd) {
    DWORD pid = 0;
    GetWindowThreadProcessId(hwnd, &pid);
    if (pid == 0) {
        return true;
    }

    ScopedHandle hProc(OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION, FALSE, pid));
    if (!hProc) {
        return GetLastError() == ERROR_ACCESS_DENIED;
    }

    bool elevated = false;
    ProcessQueryStatus tokStatus = CheckProcessIntegrityUipi(hProc.Get(), &elevated);
    if (tokStatus == ProcessQueryStatus::AccessDeniedUipi || elevated) {
        return true;
    }

    std::wstring baseExe;
    if (QueryProcessExeBaseName(hProc.Get(), &baseExe) == ProcessQueryStatus::Ok &&
        ToLowerCopy(baseExe) == L"applicationframehost.exe") {
        UwpChildSearch search{pid, 0};
        EnumChildWindows(hwnd, EnumUwpChildProc, reinterpret_cast<LPARAM>(&search));
        if (search.childPid != 0) {
            ScopedHandle hChild(OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION, FALSE, search.childPid));
            if (!hChild) {
                return GetLastError() == ERROR_ACCESS_DENIED;
            }
            bool childElevated = false;
            ProcessQueryStatus childTokStatus = CheckProcessIntegrityUipi(hChild.Get(), &childElevated);
            if (childTokStatus == ProcessQueryStatus::AccessDeniedUipi || childElevated) {
                return true;
            }
        }
    }

    return false;
}

// -----------------------------------------------------------------------------
// STA Worker State (exclusively owned and mutated on WorkerThreadProc)
// -----------------------------------------------------------------------------

struct MonitorState {
    std::vector<HWND> orderedWindows;
    int masterRatio = 55;
    HWND monocleHwnd = nullptr;
};

struct DragSession {
    bool active = false;
    HWND hwnd = nullptr;
    HMONITOR startMon = nullptr;
    size_t startIdx = 0;
    RECT startFrame{};
};

struct WorkerState {
    ModSettings settings;
    HWND hwndMsg = nullptr;
    ComPtr<IVirtualDesktopManager> spVirtualDesktopMgr;
    std::vector<HWINEVENTHOOK> winEventHooks;
    std::vector<int> registeredBaseHotkeys;
    bool closeHotkeyRegisteredOnMsgWnd = false;
    bool tilingEnabled = true;
    bool isUserMoveSizing = false;
    bool isApplyingLayout = false;
    HWND moveSizingHwnd = nullptr;
    DragSession dragSession;
    std::unordered_set<HWND> manualFloatingHwnds;
    std::unordered_map<HMONITOR, MonitorState> monitors;
};

// Accessed strictly from WorkerThreadProc / WinEventProc on the STA worker thread
WorkerState* g_workerState = nullptr;

// -----------------------------------------------------------------------------
// Monitor Lookup & Debounce Helpers
// -----------------------------------------------------------------------------

bool FindWindowInMonitors(const WorkerState* state,
                          HWND hwnd,
                          HMONITOR* outMon,
                          size_t* outIdx) {
    if (!state || !hwnd) {
        return false;
    }

    for (const auto& [hMon, monState] : state->monitors) {
        for (size_t i = 0; i < monState.orderedWindows.size(); ++i) {
            if (monState.orderedWindows[i] == hwnd) {
                if (outMon) {
                    *outMon = hMon;
                }
                if (outIdx) {
                    *outIdx = i;
                }
                return true;
            }
        }
    }
    return false;
}

void ScheduleRetileDebounce(WorkerState* state, UINT delayMs = 0) {
    if (!state || !state->hwndMsg || !state->tilingEnabled || state->isUserMoveSizing) {
        return;
    }
    const UINT ms = (delayMs > 0) ? delayMs : static_cast<UINT>(state->settings.debounceMs);
    SetTimer(state->hwndMsg, kTimerRetile, ms, nullptr);
}

// -----------------------------------------------------------------------------
// 9-Stage Eligibility Filtering Pipeline
// -----------------------------------------------------------------------------

struct EnumContext {
    WorkerState* state = nullptr;
    std::unordered_map<HMONITOR, std::vector<HWND>> eligibleByMonitor;
};

void LogStageRejection(const WorkerState& state,
                       HWND hwnd,
                       int stage,
                       const wchar_t* reason,
                       const std::wstring& detail) {
    if (!state.settings.debugLogging) {
        return;
    }
    Wh_Log(L"[hypr-tiling-wm] [Filter] Rejected HWND=%p (stage=%d, reason=%s, %s)",
           static_cast<const void*>(hwnd),
           stage,
           reason,
           detail.c_str());
}

BOOL CALLBACK EnumEligibleWindowsProc(HWND hwnd, LPARAM lParam) {
    auto* ctx = reinterpret_cast<EnumContext*>(lParam);
    WorkerState* state = ctx->state;
    if (!state) {
        return FALSE;
    }

    // Stage 1: Existence, visibility, and non-minimized state
    if (!IsWindow(hwnd) || !IsWindowVisible(hwnd) || hwnd == state->hwndMsg) {
        return TRUE;
    }
    if (IsIconic(hwnd)) {
        LogStageRejection(*state, hwnd, 1, L"minimized",
                          L"title=\"" + GetWindowTitleString(hwnd) + L"\"");
        return TRUE;
    }

    // Stage 2: Top-level root window without owner (excludes modals & child dialogs)
    if (GetAncestor(hwnd, GA_ROOT) != hwnd || GetWindow(hwnd, GW_OWNER) != nullptr) {
        LogStageRejection(*state, hwnd, 2, L"non-root-or-owned",
                          L"class=" + GetWindowClassString(hwnd) +
                              L", title=\"" + GetWindowTitleString(hwnd) + L"\"");
        return TRUE;
    }

    // Stage 3: Shell & system class exclusion (explicitly allowing CabinetWClass)
    const std::wstring className = GetWindowClassString(hwnd);
    if (className.empty() || IsStage3ExcludedClass(className)) {
        LogStageRejection(*state, hwnd, 3, L"shell-class",
                          L"class=" + className);
        return TRUE;
    }

    // Stage 4: Window styles (WS_CAPTION + WS_THICKFRAME, excluding overlays/toolwindows)
    const LONG_PTR style = GetWindowLongPtrW(hwnd, GWL_STYLE);
    const LONG_PTR exStyle = GetWindowLongPtrW(hwnd, GWL_EXSTYLE);
    const bool hasCaption = (style & WS_CAPTION) == WS_CAPTION;
    const bool hasThickFrame = (style & WS_THICKFRAME) != 0;
    const bool isChildOrDisabled = (style & (WS_CHILD | WS_DISABLED)) != 0;
    const bool isNonResizablePopup = ((style & WS_POPUP) != 0) && !hasThickFrame;
    const bool isExcludedExStyle = (exStyle & (WS_EX_TOOLWINDOW | WS_EX_NOACTIVATE)) != 0;
    const bool isClickThroughOverlay =
        (exStyle & (WS_EX_LAYERED | WS_EX_TRANSPARENT)) == (WS_EX_LAYERED | WS_EX_TRANSPARENT);

    if (!hasCaption || !hasThickFrame || isChildOrDisabled || isNonResizablePopup ||
        isExcludedExStyle || isClickThroughOverlay) {
        LogStageRejection(*state, hwnd, 4, L"window-style",
                          L"class=" + className +
                              L", title=\"" + GetWindowTitleString(hwnd) + L"\"");
        return TRUE;
    }

    // Stage 5: Not cloaked by DWM (excludes suspended UWP & off-desktop cloaked frames)
    DWORD cloaked = 0;
    const HRESULT hrCloak = DwmGetWindowAttribute(hwnd, DWMWA_CLOAKED, &cloaked, sizeof(cloaked));
    if (FAILED(hrCloak) || cloaked != 0) {
        LogStageRejection(*state, hwnd, 5, L"dwm-cloaked",
                          L"cloaked=" + std::to_wstring(cloaked) +
                              L", class=" + className +
                              L", title=\"" + GetWindowTitleString(hwnd) + L"\"");
        return TRUE;
    }

    // Stage 6: Current virtual desktop membership
    if (state->spVirtualDesktopMgr) {
        BOOL onCurrent = FALSE;
        const HRESULT hrVd =
            state->spVirtualDesktopMgr->IsWindowOnCurrentVirtualDesktop(hwnd, &onCurrent);
        if (FAILED(hrVd) || onCurrent != TRUE) {
            LogStageRejection(*state, hwnd, 6, L"other-virtual-desktop",
                              L"class=" + className +
                                  L", title=\"" + GetWindowTitleString(hwnd) + L"\"");
            return TRUE;
        }
    }

    // Stage 7: True fullscreen exclusion (covers full mi.rcMonitor)
    const HMONITOR hMon = MonitorFromWindow(hwnd, MONITOR_DEFAULTTONEAREST);
    MONITORINFO mi{};
    mi.cbSize = sizeof(mi);
    if (!hMon || !GetMonitorInfoW(hMon, &mi)) {
        return TRUE;
    }

    RECT rcFrame{};
    GetVisibleWindowFrame(hwnd, &rcFrame);

    const bool coversFullMonitor =
        rcFrame.left <= mi.rcMonitor.left &&
        rcFrame.top <= mi.rcMonitor.top &&
        rcFrame.right >= mi.rcMonitor.right &&
        rcFrame.bottom >= mi.rcMonitor.bottom;
    const bool workEqualsMonitor =
        mi.rcWork.left == mi.rcMonitor.left &&
        mi.rcWork.top == mi.rcMonitor.top &&
        mi.rcWork.right == mi.rcMonitor.right &&
        mi.rcWork.bottom == mi.rcMonitor.bottom;

    if (coversFullMonitor && (!workEqualsMonitor || !IsZoomed(hwnd))) {
        LogStageRejection(*state, hwnd, 7, L"fullscreen",
                          L"class=" + className +
                              L", title=\"" + GetWindowTitleString(hwnd) + L"\"");
        return TRUE;
    }

    // Stage 8a: Manual floating exclusion
    if (state->manualFloatingHwnds.contains(hwnd)) {
        LogStageRejection(*state, hwnd, 8, L"manual-floating",
                          L"class=" + className +
                              L", title=\"" + GetWindowTitleString(hwnd) + L"\"");
        return TRUE;
    }

    // Stage 8b & Stage 9: Process blacklist (including UWP child PID) + UIPI elevation filter
    DWORD pid = 0;
    GetWindowThreadProcessId(hwnd, &pid);
    if (pid == 0) {
        return TRUE;
    }

    ScopedHandle hProc(OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION, FALSE, pid));
    if (!hProc) {
        if (GetLastError() == ERROR_ACCESS_DENIED) {
            LogStageRejection(*state, hwnd, 9, L"uipi-openprocess-denied",
                              L"pid=" + std::to_wstring(pid) +
                                  L", title=\"" + GetWindowTitleString(hwnd) + L"\"");
        }
        return TRUE;
    }

    std::wstring exeName;
    const ProcessQueryStatus exeStatus = QueryProcessExeBaseName(hProc.Get(), &exeName);
    if (exeStatus == ProcessQueryStatus::AccessDeniedUipi) {
        LogStageRejection(*state, hwnd, 9, L"uipi-queryname-denied",
                          L"pid=" + std::to_wstring(pid));
        return TRUE;
    }
    if (exeStatus != ProcessQueryStatus::Ok || exeName.empty()) {
        return TRUE;
    }

    const std::wstring exeLower = ToLowerCopy(exeName);
    std::wstring exeDisplay = exeName;
    ScopedHandle hChildProc;
    HANDLE uipiCheckHandle = hProc.Get();

    if (exeLower == L"applicationframehost.exe") {
        UwpChildSearch uwpSearch{pid, 0};
        EnumChildWindows(hwnd, EnumUwpChildProc, reinterpret_cast<LPARAM>(&uwpSearch));

        if (state->settings.excludedProcesses.contains(exeLower)) {
            LogStageRejection(*state, hwnd, 8, L"excluded-process",
                              L"exe=" + exeName +
                                  L", title=\"" + GetWindowTitleString(hwnd) + L"\"");
            return TRUE;
        }

        if (uwpSearch.childPid != 0) {
            hChildProc.Reset(
                OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION, FALSE, uwpSearch.childPid)
            );
            if (!hChildProc) {
                if (GetLastError() == ERROR_ACCESS_DENIED) {
                    LogStageRejection(*state, hwnd, 9, L"uipi-uwp-child-denied",
                                      L"childPid=" + std::to_wstring(uwpSearch.childPid));
                }
                return TRUE;
            }

            std::wstring childExeName;
            const ProcessQueryStatus childExeStatus =
                QueryProcessExeBaseName(hChildProc.Get(), &childExeName);
            if (childExeStatus == ProcessQueryStatus::AccessDeniedUipi) {
                LogStageRejection(*state, hwnd, 9, L"uipi-uwp-child-name-denied",
                                  L"childPid=" + std::to_wstring(uwpSearch.childPid));
                return TRUE;
            }

            if (childExeStatus == ProcessQueryStatus::Ok && !childExeName.empty()) {
                const std::wstring childExeLower = ToLowerCopy(childExeName);
                const std::wstring compositeLower = L"applicationframehost.exe:" + childExeLower;
                exeDisplay = exeName + L":" + childExeName;

                if (state->settings.excludedProcesses.contains(compositeLower) ||
                    state->settings.excludedProcesses.contains(childExeLower)) {
                    LogStageRejection(*state, hwnd, 8, L"excluded-uwp-process",
                                      L"exe=" + exeDisplay +
                                          L", title=\"" + GetWindowTitleString(hwnd) + L"\"");
                    return TRUE;
                }
            }

            uipiCheckHandle = hChildProc.Get();
        }
    } else if (state->settings.excludedProcesses.contains(exeLower)) {
        LogStageRejection(*state, hwnd, 8, L"excluded-process",
                          L"exe=" + exeName +
                              L", title=\"" + GetWindowTitleString(hwnd) + L"\"");
        return TRUE;
    }

    // Stage 9: TokenIntegrityLevel check (>= SECURITY_MANDATORY_HIGH_RID)
    bool isElevated = false;
    const ProcessQueryStatus tokStatus = CheckProcessIntegrityUipi(uipiCheckHandle, &isElevated);
    if (tokStatus == ProcessQueryStatus::AccessDeniedUipi || isElevated) {
        LogStageRejection(*state, hwnd, 9, L"uipi-high-integrity",
                          L"exe=" + exeDisplay +
                              L", title=\"" + GetWindowTitleString(hwnd) + L"\"");
        return TRUE;
    }

    ctx->eligibleByMonitor[hMon].push_back(hwnd);
    return TRUE;
}

// -----------------------------------------------------------------------------
// Stable Monitor Reconciliation, DWM Geometry & Master-Stack / Monocle Engine
// -----------------------------------------------------------------------------

void ReconcileMonitorWindows(WorkerState* state) {
    if (!state) {
        return;
    }

    EnumContext ctx;
    ctx.state = state;
    EnumWindows(EnumEligibleWindowsProc, reinterpret_cast<LPARAM>(&ctx));

    // Ensure every monitor with eligible windows has a MonitorState entry
    for (const auto& [hMon, _] : ctx.eligibleByMonitor) {
        if (!state->monitors.contains(hMon)) {
            MonitorState newMon;
            newMon.masterRatio = state->settings.masterRatio;
            state->monitors.emplace(hMon, std::move(newMon));
        }
    }

    // Reconcile each known monitor preserving existing window order
    for (auto it = state->monitors.begin(); it != state->monitors.end();) {
        const HMONITOR hMon = it->first;
        MonitorState& monState = it->second;

        // Remove disconnected monitor handles no longer recognized by Windows
        MONITORINFO mi{};
        mi.cbSize = sizeof(mi);
        if (!GetMonitorInfoW(hMon, &mi)) {
            it = state->monitors.erase(it);
            continue;
        }

        auto eligibleIt = ctx.eligibleByMonitor.find(hMon);
        std::unordered_set<HWND> currentSet;
        const std::vector<HWND>* currentList = nullptr;
        if (eligibleIt != ctx.eligibleByMonitor.end()) {
            currentList = &eligibleIt->second;
            currentSet.reserve(currentList->size());
            for (HWND hwnd : *currentList) {
                currentSet.insert(hwnd);
            }
        }

        // 1. Purge windows no longer eligible on this monitor
        std::erase_if(monState.orderedWindows, [&](HWND hwnd) {
            return !currentSet.contains(hwnd);
        });

        // 2. Append or prepend newly eligible windows not yet tracked
        if (currentList) {
            std::unordered_set<HWND> existingSet(
                monState.orderedWindows.begin(),
                monState.orderedWindows.end()
            );
            for (HWND hwnd : *currentList) {
                if (!existingSet.contains(hwnd)) {
                    if (state->settings.newWindowAsMaster) {
                        monState.orderedWindows.insert(monState.orderedWindows.begin(), hwnd);
                    } else {
                        monState.orderedWindows.push_back(hwnd);
                    }
                    existingSet.insert(hwnd);
                }
            }
        }

        // 3. Reset monocleHwnd if it is no longer present in orderedWindows
        if (monState.monocleHwnd != nullptr &&
            std::find(monState.orderedWindows.begin(),
                      monState.orderedWindows.end(),
                      monState.monocleHwnd) == monState.orderedWindows.end()) {
            monState.monocleHwnd = nullptr;
        }

        ++it;
    }
}

enum class PositionResult {
    Applied,
    Skipped,
    InvalidHandle,
    Failed,
};

PositionResult ApplyCompensatedWindowRect(WorkerState* state,
                                          HWND hwnd,
                                          const RECT& targetVisible,
                                          bool bringToTop,
                                          bool* outRestoredZoomed) {
    if (!hwnd || !IsWindow(hwnd)) {
        return PositionResult::InvalidHandle;
    }

    if (IsZoomed(hwnd)) {
        ShowWindowAsync(hwnd, SW_RESTORE);
        if (outRestoredZoomed) {
            *outRestoredZoomed = true;
        }
    }

    RECT winRect{};
    if (!GetWindowRect(hwnd, &winRect)) {
        return (GetLastError() == ERROR_INVALID_WINDOW_HANDLE || !IsWindow(hwnd))
                   ? PositionResult::InvalidHandle
                   : PositionResult::Failed;
    }

    int padLeft = 0;
    int padTop = 0;
    int padRight = 0;
    int padBottom = 0;

    RECT frameRect{};
    if (SUCCEEDED(DwmGetWindowAttribute(hwnd, DWMWA_EXTENDED_FRAME_BOUNDS, &frameRect, sizeof(frameRect)))) {
        const int rawLeft = frameRect.left - winRect.left;
        const int rawTop = frameRect.top - winRect.top;
        const int rawRight = winRect.right - frameRect.right;
        const int rawBottom = winRect.bottom - frameRect.bottom;

        // Guard against anomalous transient DWM frames during restore/animation
        if (rawLeft >= -32 && rawLeft <= 32 &&
            rawTop >= -32 && rawTop <= 32 &&
            rawRight >= -32 && rawRight <= 32 &&
            rawBottom >= -32 && rawBottom <= 32) {
            padLeft = rawLeft;
            padTop = rawTop;
            padRight = rawRight;
            padBottom = rawBottom;
        }
    }

    const int targetW = targetVisible.right - targetVisible.left;
    const int targetH = targetVisible.bottom - targetVisible.top;
    if (targetW <= 0 || targetH <= 0) {
        return PositionResult::Skipped;
    }

    const int x = targetVisible.left - padLeft;
    const int y = targetVisible.top - padTop;
    const int cx = targetW + padLeft + padRight;
    const int cy = targetH + padTop + padBottom;

    const int curW = winRect.right - winRect.left;
    const int curH = winRect.bottom - winRect.top;
    const bool alreadyAligned =
        std::abs(winRect.left - x) <= 1 &&
        std::abs(winRect.top - y) <= 1 &&
        std::abs(curW - cx) <= 1 &&
        std::abs(curH - cy) <= 1;

    if (alreadyAligned && !bringToTop) {
        return PositionResult::Skipped;
    }

    UINT swpFlags = SWP_NOACTIVATE | SWP_NOCOPYBITS | SWP_ASYNCWINDOWPOS;
    HWND insertAfter = nullptr;
    if (bringToTop) {
        insertAfter = HWND_TOP;
    } else {
        swpFlags |= SWP_NOZORDER;
    }

    if (!SetWindowPos(hwnd, insertAfter, x, y, cx, cy, swpFlags)) {
        const DWORD err = GetLastError();
        if (err == ERROR_INVALID_WINDOW_HANDLE || !IsWindow(hwnd)) {
            return PositionResult::InvalidHandle;
        }
        if (state && state->settings.debugLogging) {
            Wh_Log(L"[hypr-tiling-wm] SetWindowPos failed for HWND=%p (err=%lu)",
                   static_cast<const void*>(hwnd), static_cast<unsigned long>(err));
        }
        return PositionResult::Failed;
    }

    if (state && state->settings.debugLogging) {
        Wh_Log(L"[hypr-tiling-wm] Positioned HWND=%p -> visible(%ld,%ld,%ld,%ld) win(%d,%d,%dx%d) pad(%d,%d,%d,%d)%s",
               static_cast<const void*>(hwnd),
               targetVisible.left, targetVisible.top, targetVisible.right, targetVisible.bottom,
               x, y, cx, cy,
               padLeft, padTop, padRight, padBottom,
               bringToTop ? L" [MONOCLE TOP]" : L"");
    }
    return PositionResult::Applied;
}

void ApplyLayout(WorkerState* state, bool forceRaiseMonocle = false) {
    if (!state || !state->tilingEnabled || state->isUserMoveSizing) {
        return;
    }

    const int go = std::clamp(state->settings.outerGap, 0, 64);
    const int gi = std::clamp(state->settings.innerGap, 0, 64);
    const HWND fgHwnd = GetForegroundWindow();

    bool appliedAny = false;
    bool restoredZoomedAny = false;
    bool hadInvalidHandle = false;

    state->isApplyingLayout = true;

    for (auto& [hMon, monState] : state->monitors) {
        if (state->isUserMoveSizing) {
            break;
        }
        if (monState.orderedWindows.empty()) {
            continue;
        }

        MONITORINFO mi{};
        mi.cbSize = sizeof(mi);
        if (!GetMonitorInfoW(hMon, &mi)) {
            continue;
        }

        const int usableLeft = mi.rcWork.left + go;
        const int usableTop = mi.rcWork.top + go;
        const int usableWidth = (mi.rcWork.right - mi.rcWork.left) - 2 * go;
        const int usableHeight = (mi.rcWork.bottom - mi.rcWork.top) - 2 * go;
        if (usableWidth <= 100 || usableHeight <= 100) {
            continue;
        }

        // Case A: Monocle mode active on this monitor
        if (monState.monocleHwnd != nullptr) {
            const RECT monocleRect = {
                usableLeft,
                usableTop,
                usableLeft + usableWidth,
                usableTop + usableHeight,
            };
            const bool bringToTop = forceRaiseMonocle || (fgHwnd == monState.monocleHwnd);
            const PositionResult res = ApplyCompensatedWindowRect(
                state,
                monState.monocleHwnd,
                monocleRect,
                bringToTop,
                &restoredZoomedAny
            );

            if (res == PositionResult::Applied) {
                appliedAny = true;
            } else if (res == PositionResult::InvalidHandle) {
                const HWND deadHwnd = monState.monocleHwnd;
                std::erase(monState.orderedWindows, deadHwnd);
                monState.monocleHwnd = nullptr;
                hadInvalidHandle = true;
            }
            continue;
        }

        // Case B: Master-Stack layout
        const size_t count = monState.orderedWindows.size();
        std::vector<HWND> deadHandles;

        if (count == 1) {
            const RECT fullRect = {
                usableLeft,
                usableTop,
                usableLeft + usableWidth,
                usableTop + usableHeight,
            };
            const PositionResult res = ApplyCompensatedWindowRect(
                state,
                monState.orderedWindows[0],
                fullRect,
                false,
                &restoredZoomedAny
            );
            if (res == PositionResult::Applied) {
                appliedAny = true;
            } else if (res == PositionResult::InvalidHandle) {
                deadHandles.push_back(monState.orderedWindows[0]);
            }
        } else {
            const double ratio = std::clamp(monState.masterRatio, 10, 90) / 100.0;
            const int masterWidth = std::max(1, static_cast<int>((usableWidth - gi) * ratio));
            const int stackLeft = usableLeft + masterWidth + gi;
            const int stackWidth = std::max(1, usableWidth - masterWidth - gi);

            // Master window [0]
            const RECT masterRect = {
                usableLeft,
                usableTop,
                usableLeft + masterWidth,
                usableTop + usableHeight,
            };
            {
                const PositionResult res = ApplyCompensatedWindowRect(
                    state,
                    monState.orderedWindows[0],
                    masterRect,
                    false,
                    &restoredZoomedAny
                );
                if (res == PositionResult::Applied) {
                    appliedAny = true;
                } else if (res == PositionResult::InvalidHandle) {
                    deadHandles.push_back(monState.orderedWindows[0]);
                }
            }

            // Stack windows [1..count-1]
            const size_t stackCount = count - 1;
            const int totalStackGaps = static_cast<int>(stackCount - 1) * gi;
            const int baseHeight = std::max(1, (usableHeight - totalStackGaps) / static_cast<int>(stackCount));

            for (size_t s = 0; s < stackCount; ++s) {
                if (state->isUserMoveSizing) {
                    break;
                }
                const int slotTop = usableTop + static_cast<int>(s) * (baseHeight + gi);
                const int slotHeight = (s == stackCount - 1)
                                           ? std::max(1, (usableTop + usableHeight) - slotTop)
                                           : baseHeight;
                const RECT stackRect = {
                    stackLeft,
                    slotTop,
                    stackLeft + stackWidth,
                    slotTop + slotHeight,
                };
                const HWND stackHwnd = monState.orderedWindows[s + 1];
                const PositionResult res = ApplyCompensatedWindowRect(
                    state,
                    stackHwnd,
                    stackRect,
                    false,
                    &restoredZoomedAny
                );
                if (res == PositionResult::Applied) {
                    appliedAny = true;
                } else if (res == PositionResult::InvalidHandle) {
                    deadHandles.push_back(stackHwnd);
                }
            }
        }

        if (!deadHandles.empty()) {
            for (HWND dead : deadHandles) {
                std::erase(monState.orderedWindows, dead);
            }
            hadInvalidHandle = true;
        }
    }

    if ((appliedAny || restoredZoomedAny) && state->hwndMsg) {
        SetTimer(state->hwndMsg, kTimerCooldown, kCooldownMs, nullptr);
    } else {
        state->isApplyingLayout = false;
    }

    if (hadInvalidHandle) {
        ScheduleRetileDebounce(state);
    } else if (restoredZoomedAny) {
        // Re-align after async SW_RESTORE completes so restored DWM borders match cleanly
        ScheduleRetileDebounce(state, kPostRestoreRetileMs);
    }
}

void ReconcileAndApplyLayout(WorkerState* state, bool forceRaiseMonocle = false) {
    if (!state || !state->tilingEnabled || state->isUserMoveSizing) {
        return;
    }
    ReconcileMonitorWindows(state);
    ApplyLayout(state, forceRaiseMonocle);
}

// -----------------------------------------------------------------------------
// Hotkey Registration (Two-Step Close Hotkey + Base Win+Alt Hotkeys)
// -----------------------------------------------------------------------------

void UnregisterCloseHotkey(WorkerState* state) {
    g_interceptCloseInShell.store(false, std::memory_order_release);
    if (state && state->closeHotkeyRegisteredOnMsgWnd && state->hwndMsg) {
        UnregisterHotKey(state->hwndMsg, kHotkeyCloseWindow);
        state->closeHotkeyRegisteredOnMsgWnd = false;
    }
}

void RegisterCloseHotkeyTwoStep(WorkerState* state) {
    UnregisterCloseHotkey(state);
    if (!state || !state->hwndMsg) {
        return;
    }

    const std::wstring trimmed = TrimWhitespace(state->settings.closeWindowHotkey);
    if (trimmed.empty()) {
        Wh_Log(L"[hypr-tiling-wm] closeWindowHotkey is empty; close shortcut disabled");
        return;
    }

    const ParsedHotkey parsed = ParseHotkeyString(trimmed);
    if (!parsed.valid) {
        Wh_Log(L"[hypr-tiling-wm] Invalid closeWindowHotkey format: \"%s\"", trimmed.c_str());
        return;
    }

    // Step 1: Try RegisterHotKey directly on the STA worker HWND_MESSAGE
    if (RegisterHotKey(state->hwndMsg, kHotkeyCloseWindow, parsed.modifiers | MOD_NOREPEAT, parsed.vk)) {
        state->closeHotkeyRegisteredOnMsgWnd = true;
        Wh_Log(L"[hypr-tiling-wm] Registered closeWindowHotkey \"%s\" via RegisterHotKey on HWND_MESSAGE",
               trimmed.c_str());
        return;
    }

    const DWORD err = GetLastError();
    // Step 2: If already registered by Explorer (ERROR_HOTKEY_ALREADY_REGISTERED), enable DispatchMessageW fallback
    if (err == ERROR_HOTKEY_ALREADY_REGISTERED) {
        g_interceptCloseMods.store(parsed.modifiers, std::memory_order_relaxed);
        g_interceptCloseVk.store(parsed.vk, std::memory_order_relaxed);
        g_interceptCloseInShell.store(true, std::memory_order_release);
        Wh_Log(L"[hypr-tiling-wm] closeWindowHotkey \"%s\" returned ERROR_HOTKEY_ALREADY_REGISTERED; enabled DispatchMessageW fallback",
               trimmed.c_str());
    } else {
        Wh_Log(L"[hypr-tiling-wm] Failed to register closeWindowHotkey \"%s\" (err=%lu)",
               trimmed.c_str(), static_cast<unsigned long>(err));
    }
}

void RegisterAllBaseHotkeys(WorkerState* state) {
    if (!state || !state->hwndMsg) {
        return;
    }

    for (const auto& spec : kBaseHotkeys) {
        if (RegisterHotKey(state->hwndMsg, spec.id, spec.modifiers | MOD_NOREPEAT, spec.vk)) {
            state->registeredBaseHotkeys.push_back(spec.id);
        } else {
            Wh_Log(L"[hypr-tiling-wm] Failed to register hotkey %s (err=%lu)",
                   spec.label, static_cast<unsigned long>(GetLastError()));
        }
    }

    Wh_Log(L"[hypr-tiling-wm] Registered %llu/%llu base Win+Alt hotkeys on HWND_MESSAGE",
           static_cast<unsigned long long>(state->registeredBaseHotkeys.size()),
           static_cast<unsigned long long>(std::size(kBaseHotkeys)));
}

void UnregisterAllHotkeys(WorkerState* state) {
    if (!state) {
        return;
    }

    UnregisterCloseHotkey(state);

    if (state->hwndMsg) {
        for (int id : state->registeredBaseHotkeys) {
            UnregisterHotKey(state->hwndMsg, id);
        }
    }
    state->registeredBaseHotkeys.clear();
}

// -----------------------------------------------------------------------------
// Hotkey Action Handlers (Phase 4 Production Implementation)
// -----------------------------------------------------------------------------

void FocusWindowReliable(HWND targetHwnd) {
    if (!targetHwnd || !IsWindow(targetHwnd)) {
        return;
    }
    AllowSetForegroundWindow(GetCurrentProcessId());
    if (!SetForegroundWindow(targetHwnd)) {
        SwitchToThisWindow(targetHwnd, TRUE);
    }
}

HMONITOR ResolveTargetMonitorForCommand(const WorkerState* state, HWND fgHwnd) {
    HMONITOR hMon = nullptr;
    if (FindWindowInMonitors(state, fgHwnd, &hMon, nullptr)) {
        return hMon;
    }

    POINT pt{};
    if (GetCursorPos(&pt)) {
        hMon = MonitorFromPoint(pt, MONITOR_DEFAULTTONEAREST);
        if (hMon && state && state->monitors.contains(hMon)) {
            return hMon;
        }
    }

    if (fgHwnd && IsWindow(fgHwnd)) {
        hMon = MonitorFromWindow(fgHwnd, MONITOR_DEFAULTTONEAREST);
        if (hMon && state && state->monitors.contains(hMon)) {
            return hMon;
        }
    }

    return nullptr;
}

void HandleCloseActiveWindow() {
    HWND fgHwnd = GetForegroundWindow();
    if (IsShellProtectedWindow(fgHwnd)) {
        if (g_debugLogging.load(std::memory_order_relaxed)) {
            Wh_Log(L"[hypr-tiling-wm] Close hotkey ignored: foreground HWND=%p is protected Shell/invalid window",
                   static_cast<const void*>(fgHwnd));
        }
        return;
    }

    if (IsWindowElevatedUipi(fgHwnd)) {
        if (g_debugLogging.load(std::memory_order_relaxed)) {
            Wh_Log(L"[hypr-tiling-wm] Close hotkey ignored: foreground HWND=%p is elevated (UIPI)",
                   static_cast<const void*>(fgHwnd));
        }
        return;
    }

    if (PostMessageW(fgHwnd, WM_CLOSE, 0, 0)) {
        if (g_debugLogging.load(std::memory_order_relaxed)) {
            Wh_Log(L"[hypr-tiling-wm] Sent WM_CLOSE to foreground HWND=%p (title=\"%s\")",
                   static_cast<const void*>(fgHwnd), GetWindowTitleString(fgHwnd).c_str());
        }
    } else {
        Wh_Log(L"[hypr-tiling-wm] PostMessageW(WM_CLOSE) failed for HWND=%p (err=%lu)",
               static_cast<const void*>(fgHwnd), static_cast<unsigned long>(GetLastError()));
    }
}

void HandleWorkerHotkey(WorkerState* state, int hotkeyId) {
    if (!state) {
        return;
    }

    switch (hotkeyId) {
        case kHotkeyCloseWindow:
            HandleCloseActiveWindow();
            break;

        case kHotkeyToggleTiling:
            state->tilingEnabled = !state->tilingEnabled;
            Wh_Log(L"[hypr-tiling-wm] Tiling %s",
                   state->tilingEnabled ? L"ENABLED" : L"PAUSED");
            if (state->tilingEnabled) {
                ReconcileAndApplyLayout(state, false);
            } else if (state->hwndMsg) {
                KillTimer(state->hwndMsg, kTimerRetile);
            }
            break;

        case kHotkeyToggleFloat: {
            HWND fgHwnd = GetForegroundWindow();
            if (IsShellProtectedWindow(fgHwnd)) {
                break;
            }
            if (state->manualFloatingHwnds.contains(fgHwnd)) {
                state->manualFloatingHwnds.erase(fgHwnd);
                if (state->settings.debugLogging) {
                    Wh_Log(L"[hypr-tiling-wm] Win+Alt+F: HWND=%p unfloated",
                           static_cast<const void*>(fgHwnd));
                }
            } else {
                state->manualFloatingHwnds.insert(fgHwnd);
                if (state->settings.debugLogging) {
                    Wh_Log(L"[hypr-tiling-wm] Win+Alt+F: HWND=%p set to floating",
                           static_cast<const void*>(fgHwnd));
                }
            }
            ReconcileAndApplyLayout(state, false);
            break;
        }

        case kHotkeyMinimize: {
            HWND fgHwnd = GetForegroundWindow();
            if (IsShellProtectedWindow(fgHwnd) || IsWindowElevatedUipi(fgHwnd)) {
                break;
            }
            ShowWindowAsync(fgHwnd, SW_MINIMIZE);
            ScheduleRetileDebounce(state, 10);
            if (state->settings.debugLogging) {
                Wh_Log(L"[hypr-tiling-wm] Win+Alt+N: minimized HWND=%p",
                       static_cast<const void*>(fgHwnd));
            }
            break;
        }

        case kHotkeyToggleMonocle: {
            if (!state->tilingEnabled) {
                break;
            }
            ReconcileMonitorWindows(state);
            HWND fgHwnd = GetForegroundWindow();
            HMONITOR hMon = nullptr;
            size_t idx = 0;
            if (!FindWindowInMonitors(state, fgHwnd, &hMon, &idx)) {
                break;
            }
            MonitorState& monState = state->monitors[hMon];
            if (monState.monocleHwnd == fgHwnd) {
                monState.monocleHwnd = nullptr;
                if (state->settings.debugLogging) {
                    Wh_Log(L"[hypr-tiling-wm] Win+Alt+M: Monocle OFF on monitor %p",
                           static_cast<const void*>(hMon));
                }
                ApplyLayout(state, false);
            } else {
                monState.monocleHwnd = fgHwnd;
                if (state->settings.debugLogging) {
                    Wh_Log(L"[hypr-tiling-wm] Win+Alt+M: Monocle ON for HWND=%p on monitor %p",
                           static_cast<const void*>(fgHwnd), static_cast<const void*>(hMon));
                }
                ApplyLayout(state, true);
            }
            break;
        }

        case kHotkeySwapMaster: {
            if (!state->tilingEnabled) {
                break;
            }
            ReconcileMonitorWindows(state);
            HWND fgHwnd = GetForegroundWindow();
            HMONITOR hMon = nullptr;
            size_t idx = 0;
            if (!FindWindowInMonitors(state, fgHwnd, &hMon, &idx)) {
                break;
            }
            MonitorState& monState = state->monitors[hMon];
            if (monState.orderedWindows.size() < 2) {
                break;
            }
            if (idx > 0) {
                std::swap(monState.orderedWindows[0], monState.orderedWindows[idx]);
            } else {
                std::swap(monState.orderedWindows[0], monState.orderedWindows[1]);
            }
            if (monState.monocleHwnd != nullptr) {
                monState.monocleHwnd = monState.orderedWindows[0];
            }
            if (state->settings.debugLogging) {
                Wh_Log(L"[hypr-tiling-wm] Win+Alt+Enter: swapped Master on monitor %p (new Master=%p)",
                       static_cast<const void*>(hMon),
                       static_cast<const void*>(monState.orderedWindows[0]));
            }
            ApplyLayout(state, monState.monocleHwnd != nullptr);
            break;
        }

        case kHotkeyFocusNext:
        case kHotkeyFocusPrev: {
            ReconcileMonitorWindows(state);
            HWND fgHwnd = GetForegroundWindow();
            HMONITOR hMon = nullptr;
            size_t idx = 0;

            if (FindWindowInMonitors(state, fgHwnd, &hMon, &idx)) {
                MonitorState& monState = state->monitors[hMon];
                const size_t n = monState.orderedWindows.size();
                if (n < 2) {
                    break;
                }
                const size_t targetIdx = (hotkeyId == kHotkeyFocusNext)
                                             ? ((idx + 1) % n)
                                             : ((idx + n - 1) % n);
                HWND targetHwnd = monState.orderedWindows[targetIdx];
                FocusWindowReliable(targetHwnd);
                if (monState.monocleHwnd != nullptr) {
                    monState.monocleHwnd = targetHwnd;
                    ApplyLayout(state, true);
                }
                if (state->settings.debugLogging) {
                    Wh_Log(L"[hypr-tiling-wm] Win+Alt+%c: focused [%llu] HWND=%p",
                           (hotkeyId == kHotkeyFocusNext) ? L'J' : L'K',
                           static_cast<unsigned long long>(targetIdx),
                           static_cast<const void*>(targetHwnd));
                }
            } else {
                // If focus is outside tiled windows, focus Master of monitor under cursor
                HMONITOR fallbackMon = ResolveTargetMonitorForCommand(state, fgHwnd);
                if (fallbackMon && !state->monitors[fallbackMon].orderedWindows.empty()) {
                    MonitorState& monState = state->monitors[fallbackMon];
                    HWND targetHwnd = monState.orderedWindows[0];
                    FocusWindowReliable(targetHwnd);
                    if (monState.monocleHwnd != nullptr) {
                        monState.monocleHwnd = targetHwnd;
                        ApplyLayout(state, true);
                    }
                }
            }
            break;
        }

        case kHotkeyRatioDec:
        case kHotkeyRatioInc: {
            if (!state->tilingEnabled) {
                break;
            }
            ReconcileMonitorWindows(state);
            HWND fgHwnd = GetForegroundWindow();
            HMONITOR hMon = ResolveTargetMonitorForCommand(state, fgHwnd);
            if (!hMon) {
                break;
            }
            MonitorState& monState = state->monitors[hMon];
            const int delta = (hotkeyId == kHotkeyRatioInc)
                                  ? state->settings.ratioStep
                                  : -state->settings.ratioStep;
            const int updated = std::clamp(monState.masterRatio + delta, 10, 90);
            if (updated != monState.masterRatio) {
                monState.masterRatio = updated;
                if (state->settings.debugLogging) {
                    Wh_Log(L"[hypr-tiling-wm] Win+Alt+%c: monitor %p masterRatio -> %d%%",
                           (hotkeyId == kHotkeyRatioInc) ? L'L' : L'H',
                           static_cast<const void*>(hMon),
                           monState.masterRatio);
                }
                ApplyLayout(state, false);
            }
            break;
        }

        default:
            break;
    }
}

// -----------------------------------------------------------------------------
// Mouse Drag-to-Swap & Drag-to-Resize Reconciliation (MOVESIZESTART/END)
// -----------------------------------------------------------------------------

void HandleMoveSizeStart(WorkerState* state, HWND hwnd) {
    if (!state) {
        return;
    }

    state->isUserMoveSizing = true;
    state->moveSizingHwnd = hwnd;
    KillTimer(state->hwndMsg, kTimerRetile);
    state->dragSession = {};

    HMONITOR startMon = nullptr;
    size_t startIdx = 0;
    if (state->tilingEnabled && FindWindowInMonitors(state, hwnd, &startMon, &startIdx)) {
        const MonitorState& monState = state->monitors[startMon];
        if (monState.monocleHwnd == nullptr) {
            RECT startFrame{};
            if (GetVisibleWindowFrame(hwnd, &startFrame)) {
                state->dragSession.active = true;
                state->dragSession.hwnd = hwnd;
                state->dragSession.startMon = startMon;
                state->dragSession.startIdx = startIdx;
                state->dragSession.startFrame = startFrame;
            }
        }
    }

    if (state->settings.debugLogging) {
        Wh_Log(L"[hypr-tiling-wm] [Mouse] MOVESIZESTART HWND=%p (tracked=%d, idx=%llu)",
               static_cast<const void*>(hwnd),
               state->dragSession.active ? 1 : 0,
               static_cast<unsigned long long>(state->dragSession.startIdx));
    }
}

void HandleMoveSizeEnd(WorkerState* state, HWND hwnd) {
    if (!state) {
        return;
    }

    state->isUserMoveSizing = false;
    state->moveSizingHwnd = nullptr;

    if (state->tilingEnabled && state->dragSession.active && state->dragSession.hwnd == hwnd) {
        const HMONITOR startMon = state->dragSession.startMon;
        const RECT startFrame = state->dragSession.startFrame;

        RECT endFrame{};
        const HMONITOR endMon = MonitorFromWindow(hwnd, MONITOR_DEFAULTTONEAREST);
        auto monIt = state->monitors.find(startMon);

        if (endMon == startMon && monIt != state->monitors.end() &&
            GetVisibleWindowFrame(hwnd, &endFrame)) {
            MonitorState& monState = monIt->second;

            // Locate current index of dragged window in case another window exited during drag
            size_t curIdx = monState.orderedWindows.size();
            for (size_t i = 0; i < monState.orderedWindows.size(); ++i) {
                if (monState.orderedWindows[i] == hwnd) {
                    curIdx = i;
                    break;
                }
            }

            if (curIdx < monState.orderedWindows.size()) {
                constexpr int kTol = 4;
                const int startW = startFrame.right - startFrame.left;
                const int endW = endFrame.right - endFrame.left;
                const int widthDelta = std::abs(endW - startW);

                if (widthDelta > kTol && monState.orderedWindows.size() >= 2 &&
                    monState.monocleHwnd == nullptr) {
                    // Branch A: Drag-to-Resize (Master right edge OR Stack left edge)
                    MONITORINFO mi{};
                    mi.cbSize = sizeof(mi);
                    if (GetMonitorInfoW(endMon, &mi)) {
                        const int go = std::clamp(state->settings.outerGap, 0, 64);
                        const int gi = std::clamp(state->settings.innerGap, 0, 64);
                        const int usableLeft = mi.rcWork.left + go;
                        const int usableWidth = (mi.rcWork.right - mi.rcWork.left) - 2 * go;
                        const int denom = std::max(1, usableWidth - gi);

                        if (curIdx == 0 &&
                            std::abs(endFrame.left - startFrame.left) <= kTol &&
                            std::abs(endFrame.right - startFrame.right) > kTol) {
                            const int newMasterW = endFrame.right - usableLeft;
                            const int newRatio = std::clamp(
                                static_cast<int>(std::lround(100.0 * newMasterW / denom)),
                                10,
                                90
                            );
                            monState.masterRatio = newRatio;
                            if (state->settings.debugLogging) {
                                Wh_Log(L"[hypr-tiling-wm] [Mouse] Drag-to-Resize (Master right edge): masterRatio -> %d%%",
                                       newRatio);
                            }
                        } else if (curIdx >= 1 &&
                                   std::abs(endFrame.right - startFrame.right) <= kTol &&
                                   std::abs(endFrame.left - startFrame.left) > kTol) {
                            const int newMasterW = (endFrame.left - gi) - usableLeft;
                            const int newRatio = std::clamp(
                                static_cast<int>(std::lround(100.0 * newMasterW / denom)),
                                10,
                                90
                            );
                            monState.masterRatio = newRatio;
                            if (state->settings.debugLogging) {
                                Wh_Log(L"[hypr-tiling-wm] [Mouse] Drag-to-Resize (Stack left edge): masterRatio -> %d%%",
                                       newRatio);
                            }
                        }
                    }
                } else if (widthDelta <= kTol && monState.orderedWindows.size() >= 2) {
                    // Branch B: Drag-to-Swap via cursor drop point (fallback: center of endFrame)
                    POINT ptDrop{};
                    if (!GetCursorPos(&ptDrop)) {
                        ptDrop.x = (endFrame.left + endFrame.right) / 2;
                        ptDrop.y = (endFrame.top + endFrame.bottom) / 2;
                    }

                    for (size_t dstIdx = 0; dstIdx < monState.orderedWindows.size(); ++dstIdx) {
                        if (dstIdx == curIdx) {
                            continue;
                        }
                        RECT targetFrame{};
                        if (GetVisibleWindowFrame(monState.orderedWindows[dstIdx], &targetFrame) &&
                            PtInRect(&targetFrame, ptDrop)) {
                            std::swap(monState.orderedWindows[curIdx], monState.orderedWindows[dstIdx]);
                            if (state->settings.debugLogging) {
                                Wh_Log(L"[hypr-tiling-wm] [Mouse] Drag-to-Swap: slot %llu <-> slot %llu",
                                       static_cast<unsigned long long>(curIdx),
                                       static_cast<unsigned long long>(dstIdx));
                            }
                            break;
                        }
                    }
                }
            }
        }
    }

    state->dragSession = {};
    ScheduleRetileDebounce(state);
}

// -----------------------------------------------------------------------------
// WinEvent Callback & HWND_MESSAGE Window Procedure (STA Worker Thread)
// -----------------------------------------------------------------------------

void CALLBACK WinEventProc(HWINEVENTHOOK /*hWinEventHook*/,
                           DWORD event,
                           HWND hwnd,
                           LONG idObject,
                           LONG idChild,
                           DWORD /*idEventThread*/,
                           DWORD /*dwmsEventTime*/) {
    if (g_shuttingDown.load(std::memory_order_acquire) || !g_workerState) {
        return;
    }

    if (idObject != OBJID_WINDOW || idChild != CHILDID_SELF || !hwnd ||
        hwnd == g_workerState->hwndMsg) {
        return;
    }

    WorkerState* state = g_workerState;

    if (event == EVENT_SYSTEM_MOVESIZESTART) {
        HandleMoveSizeStart(state, hwnd);
        return;
    }

    if (event == EVENT_SYSTEM_MOVESIZEEND) {
        HandleMoveSizeEnd(state, hwnd);
        return;
    }

    if (event == EVENT_OBJECT_DESTROY) {
        if (state->isUserMoveSizing && state->moveSizingHwnd == hwnd) {
            state->isUserMoveSizing = false;
            state->moveSizingHwnd = nullptr;
            state->dragSession = {};
        }
        state->manualFloatingHwnds.erase(hwnd);
        ScheduleRetileDebounce(state);
        return;
    }

    if (state->isApplyingLayout) {
        return;
    }

    // Avoid debounce starvation from internal child HWNDs
    if (event == EVENT_OBJECT_CREATE || event == EVENT_OBJECT_SHOW || event == EVENT_OBJECT_HIDE) {
        const LONG_PTR style = GetWindowLongPtrW(hwnd, GWL_STYLE);
        if ((style & WS_CHILD) != 0) {
            return;
        }
    }

    ScheduleRetileDebounce(state);
}

void InstallWinEventHooks(WorkerState* state) {
    struct EventRange {
        DWORD minEvent;
        DWORD maxEvent;
    };

    // WINEVENT_OUTOFCONTEXT ONLY (deliberately omitting WINEVENT_SKIPOWNPROCESS
    // so CabinetWClass File Explorer windows inside explorer.exe are observed).
    constexpr EventRange kRanges[] = {
        {EVENT_SYSTEM_FOREGROUND, EVENT_SYSTEM_FOREGROUND},
        {EVENT_SYSTEM_MOVESIZESTART, EVENT_SYSTEM_MOVESIZEEND},
        {EVENT_SYSTEM_MINIMIZESTART, EVENT_SYSTEM_MINIMIZEEND},
        {EVENT_OBJECT_CREATE, EVENT_OBJECT_HIDE},
        {EVENT_OBJECT_CLOAKED, EVENT_OBJECT_UNCLOAKED},
    };

    for (const auto& range : kRanges) {
        HWINEVENTHOOK hHook = SetWinEventHook(
            range.minEvent,
            range.maxEvent,
            nullptr,
            WinEventProc,
            0,
            0,
            WINEVENT_OUTOFCONTEXT
        );
        if (hHook) {
            state->winEventHooks.push_back(hHook);
        } else {
            Wh_Log(L"[hypr-tiling-wm] SetWinEventHook(0x%04lX..0x%04lX) failed",
                   static_cast<unsigned long>(range.minEvent),
                   static_cast<unsigned long>(range.maxEvent));
        }
    }
}

void UninstallWinEventHooks(WorkerState* state) {
    for (HWINEVENTHOOK hHook : state->winEventHooks) {
        if (hHook) {
            UnhookWinEvent(hHook);
        }
    }
    state->winEventHooks.clear();
}

LRESULT CALLBACK WorkerWndProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    WorkerState* state = g_workerState;

    switch (msg) {
        case WM_TIMER:
            if (wParam == kTimerRetile) {
                KillTimer(hwnd, kTimerRetile);
                ReconcileAndApplyLayout(state, false);
            } else if (wParam == kTimerCooldown) {
                KillTimer(hwnd, kTimerCooldown);
                if (state) {
                    state->isApplyingLayout = false;
                }
            }
            return 0;

        case WM_HOTKEY:
            HandleWorkerHotkey(state, static_cast<int>(wParam));
            return 0;

        case WM_APP_CLOSE_ACTIVE:
            HandleCloseActiveWindow();
            return 0;

        case WM_APP_RELOAD_SETTINGS:
            if (state) {
                const std::wstring prevCloseHotkey = state->settings.closeWindowHotkey;
                const int prevMasterRatio = state->settings.masterRatio;
                {
                    std::lock_guard<std::mutex> lock(g_settingsMutex);
                    state->settings = g_sharedSettings;
                }
                if (state->settings.closeWindowHotkey != prevCloseHotkey) {
                    RegisterCloseHotkeyTwoStep(state);
                }
                if (state->settings.masterRatio != prevMasterRatio) {
                    for (auto& [_, monState] : state->monitors) {
                        monState.masterRatio = state->settings.masterRatio;
                    }
                }
                Wh_Log(L"[hypr-tiling-wm] Settings reloaded (innerGap=%d, outerGap=%d, masterRatio=%d%%, debounceMs=%d)",
                       state->settings.innerGap,
                       state->settings.outerGap,
                       state->settings.masterRatio,
                       state->settings.debounceMs);
                ReconcileAndApplyLayout(state, false);
            }
            return 0;

        case WM_APP_SHUTDOWN:
            if (state) {
                KillTimer(hwnd, kTimerRetile);
                KillTimer(hwnd, kTimerCooldown);
                UninstallWinEventHooks(state);
                UnregisterAllHotkeys(state);
                state->spVirtualDesktopMgr.Reset();
                g_msgHwnd.store(nullptr, std::memory_order_release);
                state->hwndMsg = nullptr;
            }
            DestroyWindow(hwnd);
            PostQuitMessage(0);
            return 0;

        default:
            return DefWindowProcW(hwnd, msg, wParam, lParam);
    }
}

HMODULE GetSelfModuleHandle() {
    HMODULE hMod = nullptr;
    GetModuleHandleExW(
        GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS | GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
        reinterpret_cast<LPCWSTR>(&WorkerWndProc),
        &hMod
    );
    return hMod;
}

DWORD WINAPI WorkerThreadProc(LPVOID /*lpParam*/) {
    ScopedComInit comInit;
    if (!comInit.IsReady()) {
        Wh_Log(L"[hypr-tiling-wm] Worker STA CoInitializeEx failed: hr=0x%08X", comInit.Result());
        g_workerInitOk.store(false, std::memory_order_release);
        if (g_workerReadyEvent) {
            SetEvent(g_workerReadyEvent);
        }
        return 1;
    }

    WorkerState state;
    {
        std::lock_guard<std::mutex> lock(g_settingsMutex);
        state.settings = g_sharedSettings;
    }
    state.tilingEnabled = state.settings.enabledByDefault;
    g_workerState = &state;

    // Instantiate public IVirtualDesktopManager inside the dedicated STA thread
    HRESULT hrVd = CoCreateInstance(
        kCLSID_VirtualDesktopManager,
        nullptr,
        CLSCTX_INPROC_SERVER,
        kIID_IVirtualDesktopManager,
        state.spVirtualDesktopMgr.PutVoid()
    );
    if (FAILED(hrVd) || !state.spVirtualDesktopMgr) {
        Wh_Log(L"[hypr-tiling-wm] CoCreateInstance(CLSID_VirtualDesktopManager) failed: hr=0x%08X", hrVd);
    }

    HMODULE hSelfMod = GetSelfModuleHandle();
    const std::wstring className =
        std::wstring(kMsgWindowClassName) + L"_" + std::to_wstring(GetCurrentThreadId());

    WNDCLASSEXW wc{};
    wc.cbSize = sizeof(wc);
    wc.lpfnWndProc = WorkerWndProc;
    wc.hInstance = hSelfMod;
    wc.lpszClassName = className.c_str();

    if (!RegisterClassExW(&wc)) {
        Wh_Log(L"[hypr-tiling-wm] RegisterClassExW failed (err=%lu)",
               static_cast<unsigned long>(GetLastError()));
        g_workerState = nullptr;
        g_workerInitOk.store(false, std::memory_order_release);
        if (g_workerReadyEvent) {
            SetEvent(g_workerReadyEvent);
        }
        return 2;
    }

    HWND hwndMsg = CreateWindowExW(
        0,
        className.c_str(),
        L"",
        0,
        0, 0, 0, 0,
        HWND_MESSAGE,
        nullptr,
        hSelfMod,
        nullptr
    );
    if (!hwndMsg) {
        Wh_Log(L"[hypr-tiling-wm] CreateWindowExW(HWND_MESSAGE) failed (err=%lu)",
               static_cast<unsigned long>(GetLastError()));
        UnregisterClassW(className.c_str(), hSelfMod);
        g_workerState = nullptr;
        g_workerInitOk.store(false, std::memory_order_release);
        if (g_workerReadyEvent) {
            SetEvent(g_workerReadyEvent);
        }
        return 3;
    }

    state.hwndMsg = hwndMsg;
    g_msgHwnd.store(hwndMsg, std::memory_order_release);

    InstallWinEventHooks(&state);
    RegisterAllBaseHotkeys(&state);
    RegisterCloseHotkeyTwoStep(&state);

    Wh_Log(L"[hypr-tiling-wm] Worker STA thread started, HWND_MESSAGE=%p created, %llu WinEvent hooks & hotkeys registered",
           static_cast<const void*>(hwndMsg),
           static_cast<unsigned long long>(state.winEventHooks.size()));

    g_workerInitOk.store(true, std::memory_order_release);
    if (g_workerReadyEvent) {
        SetEvent(g_workerReadyEvent);
    }

    // Apply initial Master-Stack layout shortly after startup
    if (state.tilingEnabled) {
        ScheduleRetileDebounce(&state);
    }

    MSG msg{};
    while (GetMessageW(&msg, nullptr, 0, 0) > 0) {
        TranslateMessage(&msg);
        DispatchMessageW(&msg);
    }

    // Defensive cleanup in case WM_QUIT arrived without WM_APP_SHUTDOWN
    if (state.hwndMsg) {
        KillTimer(state.hwndMsg, kTimerRetile);
        KillTimer(state.hwndMsg, kTimerCooldown);
        UninstallWinEventHooks(&state);
        UnregisterAllHotkeys(&state);
        state.spVirtualDesktopMgr.Reset();
        g_msgHwnd.store(nullptr, std::memory_order_release);
        DestroyWindow(state.hwndMsg);
        state.hwndMsg = nullptr;
    } else {
        UninstallWinEventHooks(&state);
        UnregisterAllHotkeys(&state);
        state.spVirtualDesktopMgr.Reset();
    }

    UnregisterClassW(className.c_str(), hSelfMod);
    g_workerState = nullptr;
    return 0;
}

// -----------------------------------------------------------------------------
// DispatchMessageW Fallback Hook (Active ONLY if closeWindowHotkey is taken by Shell)
// -----------------------------------------------------------------------------

LRESULT WINAPI DispatchMessageW_Hook(const MSG* lpMsg) {
    if (!g_interceptCloseInShell.load(std::memory_order_acquire) || !lpMsg ||
        lpMsg->message != WM_HOTKEY) {
        return DispatchMessageW_Original(lpMsg);
    }

    const HWND workerHwnd = g_msgHwnd.load(std::memory_order_acquire);
    if (!workerHwnd || lpMsg->hwnd == workerHwnd ||
        g_shuttingDown.load(std::memory_order_acquire)) {
        return DispatchMessageW_Original(lpMsg);
    }

    const UINT modifiers = LOWORD(lpMsg->lParam) & ~MOD_NOREPEAT;
    const UINT vk = HIWORD(lpMsg->lParam);

    if (modifiers == g_interceptCloseMods.load(std::memory_order_relaxed) &&
        vk == g_interceptCloseVk.load(std::memory_order_relaxed)) {
        if (g_debugLogging.load(std::memory_order_relaxed)) {
            Wh_Log(L"[hypr-tiling-wm] Intercepted Shell WM_HOTKEY for closeWindowHotkey (mods=0x%X, vk=0x%X)",
                   modifiers, vk);
        }
        PostMessageW(workerHwnd, WM_APP_CLOSE_ACTIVE, 0, 0);
        return 0;
    }

    return DispatchMessageW_Original(lpMsg);
}

}  // namespace

// -----------------------------------------------------------------------------
// Windhawk Mod Lifecycle Entrypoints
// -----------------------------------------------------------------------------

BOOL Wh_ModInit() {
    Wh_Log(L"[hypr-tiling-wm] Initializing (v1.0.0)");

    g_shuttingDown.store(false, std::memory_order_release);
    g_interceptCloseInShell.store(false, std::memory_order_release);
    g_workerInitOk.store(false, std::memory_order_release);

    const ModSettings initialSettings = LoadSettingsFromWindhawk();

    // 1. Reversible per-desktop Alt+Tab isolation
    ApplyAltTabIsolation(initialSettings.isolateAltTabPerDesktop);

    // 2. Install DispatchMessageW fallback hook (zero-cost fast-path unless needed)
    if (!Wh_SetFunctionHook(
            reinterpret_cast<void*>(DispatchMessageW),
            reinterpret_cast<void*>(DispatchMessageW_Hook),
            reinterpret_cast<void**>(&DispatchMessageW_Original))) {
        Wh_Log(L"[hypr-tiling-wm] Failed to hook user32.dll!DispatchMessageW");
        RestoreAltTabIsolation();
        return FALSE;
    }

    // 3. Spawn dedicated STA worker thread and wait for HWND_MESSAGE initialization
    g_workerReadyEvent = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    if (!g_workerReadyEvent) {
        Wh_Log(L"[hypr-tiling-wm] CreateEventW failed (err=%lu)",
               static_cast<unsigned long>(GetLastError()));
        RestoreAltTabIsolation();
        return FALSE;
    }

    g_workerThread = CreateThread(nullptr, 0, WorkerThreadProc, nullptr, 0, nullptr);
    if (!g_workerThread) {
        Wh_Log(L"[hypr-tiling-wm] CreateThread failed (err=%lu)",
               static_cast<unsigned long>(GetLastError()));
        CloseHandle(g_workerReadyEvent);
        g_workerReadyEvent = nullptr;
        RestoreAltTabIsolation();
        return FALSE;
    }

    const DWORD readyWait = WaitForSingleObject(g_workerReadyEvent, 5000);
    if (readyWait != WAIT_OBJECT_0 || !g_workerInitOk.load(std::memory_order_acquire)) {
        Wh_Log(L"[hypr-tiling-wm] Worker thread failed to initialize (wait=%lu)",
               static_cast<unsigned long>(readyWait));
        g_shuttingDown.store(true, std::memory_order_release);
        HWND hwndMsg = g_msgHwnd.load(std::memory_order_acquire);
        if (hwndMsg) {
            PostMessageW(hwndMsg, WM_APP_SHUTDOWN, 0, 0);
        }
        WaitForSingleObject(g_workerThread, 3000);
        CloseHandle(g_workerThread);
        g_workerThread = nullptr;
        CloseHandle(g_workerReadyEvent);
        g_workerReadyEvent = nullptr;
        RestoreAltTabIsolation();
        return FALSE;
    }

    return TRUE;
}

void Wh_ModUninit() {
    Wh_Log(L"[hypr-tiling-wm] Uninitializing");

    g_shuttingDown.store(true, std::memory_order_release);
    g_interceptCloseInShell.store(false, std::memory_order_release);

    if (g_workerThread) {
        HWND hwndMsg = g_msgHwnd.load(std::memory_order_acquire);
        if (hwndMsg) {
            PostMessageW(hwndMsg, WM_APP_SHUTDOWN, 0, 0);
        } else {
            PostThreadMessageW(GetThreadId(g_workerThread), WM_QUIT, 0, 0);
        }

        const DWORD waitRes = WaitForSingleObject(g_workerThread, 3000);
        CloseHandle(g_workerThread);
        g_workerThread = nullptr;

        if (waitRes == WAIT_OBJECT_0) {
            Wh_Log(L"[hypr-tiling-wm] Worker thread exited cleanly (WAIT_OBJECT_0)");
        } else {
            Wh_Log(L"[hypr-tiling-wm] Worker thread shutdown returned wait code %lu",
                   static_cast<unsigned long>(waitRes));
        }
    }

    if (g_workerReadyEvent) {
        CloseHandle(g_workerReadyEvent);
        g_workerReadyEvent = nullptr;
    }

    RestoreAltTabIsolation();
}

void Wh_ModSettingsChanged() {
    Wh_Log(L"[hypr-tiling-wm] Settings changed, reloading");

    const ModSettings updatedSettings = LoadSettingsFromWindhawk();
    ApplyAltTabIsolation(updatedSettings.isolateAltTabPerDesktop);

    HWND hwndMsg = g_msgHwnd.load(std::memory_order_acquire);
    if (hwndMsg && !g_shuttingDown.load(std::memory_order_acquire)) {
        PostMessageW(hwndMsg, WM_APP_RELOAD_SETTINGS, 0, 0);
    }
}

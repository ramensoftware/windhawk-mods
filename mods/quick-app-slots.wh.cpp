// ==WindhawkMod==
// @id              quick-app-slots
// @name            Quick App Slots (Win + Alt + 1..9)
// @description     Global Win + Alt + [1..9] shortcuts (top row & Numpad with NumLock on/off) to launch, restore/focus, or cleanly close 9 favorite apps (Win32 & UWP/Store), with active-window capture.
// @version         1.0.0
// @author          DenDiagonal
// @github          https://github.com/DenDiagonal
// @license         MIT
// @include         explorer.exe
// @architecture    x86-64
// @compilerOptions -luser32 -lshell32 -lole32 -luuid -lshlwapi -ladvapi32 -ldwmapi -lgdi32
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Quick App Slots (`Win + Alt + 1..9`)

Assign up to 9 favorite applications (Win32, UWP / Microsoft Store, or shortcuts)
to global `Win + Alt + [1..9]` shortcuts for instant switching without touching
the mouse or disturbing 144/240 Hz full-screen games.

## Supported Keys

- **Numpad (`1`–`9`) with NumLock ON** (`VK_NUMPAD1`–`VK_NUMPAD9`).
- **Numpad (`1`–`9`) with NumLock OFF** (`VK_END`, `VK_DOWN`, `VK_NEXT`, `VK_LEFT`,
  `VK_CLEAR`, `VK_RIGHT`, `VK_HOME`, `VK_UP`, `VK_PRIOR` — filtered by
  `!LLKHF_EXTENDED` so dedicated arrow / Home / End / PageUp / PageDown keys are
  never hijacked).
- **Top number row (`1`–`9`)**, optional and toggleable via settings if you only
  want to use the Numpad.

All matched key presses are swallowed cleanly so the Start menu does not open
and Windows does not play an error beep.

## 3-State Smart Behavior per Slot

Pressing `Win + Alt + [1..9]` checks the target app's state:

1. **Not running (or hidden in system tray):** Launches or reactivates the app
   asynchronously via `CreateProcessW` (preserving single-instance tray
   behavior for apps like Telegram, etc.), `IApplicationActivationManager` (for
   UWP / Store `AUMID`s), or `ShellExecuteW`.
2. **Minimized or in background:** Restores (`SW_RESTORE` if minimized) and
   brings the window to the foreground.
3. **Already in foreground:** Cleanly closes or minimizes-to-tray the window via
   `WM_SYSCOMMAND` (`SC_CLOSE`), with a `WM_CLOSE` fallback — never force-killing
   the process.

## Easy Assignment (No Manual Paths Required)

- **Capture the active window (`Ctrl + Win + Alt + [1..9]`):** Focus any running
  app (including UWP / Store apps under `ApplicationFrameWindow` like WhatsApp)
  and press `Ctrl + Win + Alt + [1..9]`. The mod automatically detects its `.exe`
  path or UWP `AUMID`, binds it to that slot, plays a confirmation sound, and
  displays a brief non-intrusive toast.
- **Short app names:** Type simple names like `chrome`, `whatsapp`, `discord`,
  `spotify`, `code`, or `wt` in the slot target field — the mod resolves them via
  `App Paths`, `PATH`, Start Menu `.lnk` shortcuts, and `shell:AppsFolder`.
- **Explicit paths, URIs, or AUMIDs:** Also supports full `.exe` paths, URIs
  (e.g. `ms-settings:`), and Store `AUMID`s (e.g.
  `5319275A.WhatsAppDesktop_cv1g1gvanyjgm!App`).

## Performance & Notes

- Uses a dedicated low-level keyboard hook thread (`WH_KEYBOARD_LL`) that only
  posts messages to an executor thread; no mouse hooks (`WH_MOUSE_LL`) and no
  blocking calls on the input path.
- Note: Due to Windows UIPI restrictions, windows belonging to elevated
  (Administrator) processes may not be focusable or closable from an unelevated
  `explorer.exe`.
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- enableTopRow: true
  $name: Enable top number row (1..9)
  $description: When disabled, only Numpad keys (with NumLock ON or OFF) trigger or capture slots.

- slot1:
  - target: ""
    $name: Slot 1 - App path / short name / UWP AUMID
    $description: Short name (e.g. chrome, whatsapp), full .exe path, UWP AUMID, or URI. Or press Ctrl+Win+Alt+1 on an open window.
  - args: ""
    $name: Slot 1 - Arguments (optional)
  $name: Slot 1 (Win + Alt + 1 / Numpad 1 / End)

- slot2:
  - target: ""
    $name: Slot 2 - App path / short name / UWP AUMID
  - args: ""
    $name: Slot 2 - Arguments (optional)
  $name: Slot 2 (Win + Alt + 2 / Numpad 2 / Down)

- slot3:
  - target: ""
    $name: Slot 3 - App path / short name / UWP AUMID
  - args: ""
    $name: Slot 3 - Arguments (optional)
  $name: Slot 3 (Win + Alt + 3 / Numpad 3 / PgDn)

- slot4:
  - target: ""
    $name: Slot 4 - App path / short name / UWP AUMID
  - args: ""
    $name: Slot 4 - Arguments (optional)
  $name: Slot 4 (Win + Alt + 4 / Numpad 4 / Left)

- slot5:
  - target: ""
    $name: Slot 5 - App path / short name / UWP AUMID
  - args: ""
    $name: Slot 5 - Arguments (optional)
  $name: Slot 5 (Win + Alt + 5 / Numpad 5 / Clear)

- slot6:
  - target: ""
    $name: Slot 6 - App path / short name / UWP AUMID
  - args: ""
    $name: Slot 6 - Arguments (optional)
  $name: Slot 6 (Win + Alt + 6 / Numpad 6 / Right)

- slot7:
  - target: ""
    $name: Slot 7 - App path / short name / UWP AUMID
  - args: ""
    $name: Slot 7 - Arguments (optional)
  $name: Slot 7 (Win + Alt + 7 / Numpad 7 / Home)

- slot8:
  - target: ""
    $name: Slot 8 - App path / short name / UWP AUMID
  - args: ""
    $name: Slot 8 - Arguments (optional)
  $name: Slot 8 (Win + Alt + 8 / Numpad 8 / Up)

- slot9:
  - target: ""
    $name: Slot 9 - App path / short name / UWP AUMID
  - args: ""
    $name: Slot 9 - Arguments (optional)
  $name: Slot 9 (Win + Alt + 9 / Numpad 9 / PgUp)
*/
// ==/WindhawkModSettings==

#include <windows.h>
#include <dwmapi.h>
#include <knownfolders.h>
#include <propkey.h>
#include <shellapi.h>
#include <shlobj.h>
#include <shlwapi.h>
#include <shobjidl.h>

#include <atomic>
#include <mutex>
#include <string>
#include <unordered_map>

namespace {

constexpr int kSlotCount = 9;
constexpr UINT WM_APP_TRIGGER_SLOT = WM_APP + 101;
constexpr UINT WM_APP_CAPTURE_SLOT = WM_APP + 102;
constexpr UINT WM_APP_STOP_THREAD = WM_APP + 103;
constexpr UINT_PTR kToastTimerId = 1;

struct SlotConfig {
    std::wstring target;
    std::wstring args;
    std::wstring lowerTarget;
    std::wstring exeName;
    std::wstring shortName;
    std::wstring aumid;
    std::wstring packageFamilyName;
    bool isAumid = false;
    bool hasDirectory = false;
    bool isShortName = false;
};

std::mutex g_cfgMutex;
SlotConfig g_slots[kSlotCount];
std::atomic<bool> g_enableTopRow{true};

// Dedicated hook thread (never blocks) + dedicated executor thread.
HANDLE g_hookThread = nullptr;
DWORD g_hookThreadId = 0;
HHOOK g_kbHook = nullptr;
HANDLE g_hookReadyEvent = nullptr;

HANDLE g_execThread = nullptr;
DWORD g_execThreadId = 0;
HWND g_execHwnd = nullptr;
HWND g_toastHwnd = nullptr;
std::wstring g_toastText;
HANDLE g_execReadyEvent = nullptr;

// Anti-repeat state for keyboard hook (accessed only on hook thread).
bool g_keyActive[256] = {};

using GetPackageFamilyName_t = LONG(WINAPI*)(HANDLE, UINT32*, PWSTR);
using GetApplicationUserModelId_t = LONG(WINAPI*)(HANDLE, UINT32*, PWSTR);
GetPackageFamilyName_t g_pGetPackageFamilyName = nullptr;
GetApplicationUserModelId_t g_pGetApplicationUserModelId = nullptr;

std::wstring ToLower(std::wstring s) {
    if (!s.empty()) {
        CharLowerBuffW(&s[0], (DWORD)s.size());
    }
    return s;
}

std::wstring Trim(const std::wstring& s) {
    size_t start = 0;
    while (start < s.size() && (s[start] == L' ' || s[start] == L'\t')) {
        start++;
    }
    size_t end = s.size();
    while (end > start && (s[end - 1] == L' ' || s[end - 1] == L'\t')) {
        end--;
    }
    return s.substr(start, end - start);
}

std::wstring StripQuotes(std::wstring s) {
    s = Trim(s);
    if (s.size() >= 2 && s.front() == L'"' && s.back() == L'"') {
        s = s.substr(1, s.size() - 2);
    }
    return Trim(s);
}

std::wstring NormalizePath(std::wstring p) {
    for (auto& ch : p) {
        if (ch == L'/') {
            ch = L'\\';
        }
    }
    return ToLower(p);
}

std::wstring GetFileNameLower(const std::wstring& path) {
    size_t pos = path.find_last_of(L"\\/");
    std::wstring name = (pos == std::wstring::npos) ? path : path.substr(pos + 1);
    return ToLower(name);
}

std::wstring StripExeExt(std::wstring nameLower) {
    if (nameLower.size() > 4 &&
        nameLower.substr(nameLower.size() - 4) == L".exe") {
        nameLower.resize(nameLower.size() - 4);
    }
    return nameLower;
}

bool EndsWithInsensitive(const std::wstring& s,
                         const std::wstring& suffixLower) {
    if (s.size() < suffixLower.size()) {
        return false;
    }
    return ToLower(s.substr(s.size() - suffixLower.size())) == suffixLower;
}

SlotConfig ParseSlotTarget(const std::wstring& rawTarget,
                           const std::wstring& rawArgs) {
    SlotConfig cfg;
    cfg.target = StripQuotes(rawTarget);
    cfg.args = Trim(rawArgs);
    if (cfg.target.empty()) {
        return cfg;
    }

    std::wstring lower = ToLower(cfg.target);
    const std::wstring appsPrefix = L"shell:appsfolder\\";
    if (lower.rfind(appsPrefix, 0) == 0) {
        cfg.aumid = cfg.target.substr(appsPrefix.size());
        cfg.isAumid = true;
        size_t bang = cfg.aumid.find(L'!');
        if (bang != std::wstring::npos) {
            cfg.packageFamilyName = ToLower(cfg.aumid.substr(0, bang));
        }
    } else if (cfg.target.find(L'\\') == std::wstring::npos &&
               cfg.target.find(L'/') == std::wstring::npos &&
               cfg.target.find(L'!') != std::wstring::npos) {
        cfg.aumid = cfg.target;
        cfg.isAumid = true;
        size_t bang = cfg.aumid.find(L'!');
        cfg.packageFamilyName = ToLower(cfg.aumid.substr(0, bang));
    } else if (cfg.target.find(L'\\') == std::wstring::npos &&
               cfg.target.find(L'/') == std::wstring::npos &&
               cfg.target.find(L':') == std::wstring::npos) {
        cfg.isShortName = true;
        cfg.lowerTarget = lower;
        cfg.shortName = StripExeExt(lower);
        cfg.exeName = cfg.shortName + L".exe";
    } else {
        cfg.lowerTarget = NormalizePath(cfg.target);
        cfg.hasDirectory = (cfg.lowerTarget.find(L'\\') != std::wstring::npos);
        cfg.exeName = GetFileNameLower(cfg.lowerTarget);
        cfg.shortName = StripExeExt(cfg.exeName);
    }
    return cfg;
}

void LoadSettings(bool fromSettingsChanged) {
    bool topRow = Wh_GetIntSetting(L"enableTopRow") != 0;
    g_enableTopRow.store(topRow, std::memory_order_relaxed);

    SlotConfig parsed[kSlotCount];
    for (int i = 0; i < kSlotCount; i++) {
        wchar_t keyTarget[32];
        wchar_t keyArgs[32];
        wchar_t capKey[32];
        wsprintfW(keyTarget, L"slot%d.target", i + 1);
        wsprintfW(keyArgs, L"slot%d.args", i + 1);
        wsprintfW(capKey, L"captured_slot%d", i + 1);

        PCWSTR rawTarget = Wh_GetStringSetting(keyTarget);
        PCWSTR rawArgs = Wh_GetStringSetting(keyArgs);

        std::wstring targetStr = StripQuotes(rawTarget ? rawTarget : L"");
        std::wstring argsStr = Trim(rawArgs ? rawArgs : L"");

        Wh_FreeStringSetting(rawTarget);
        Wh_FreeStringSetting(rawArgs);

        if (fromSettingsChanged && !targetStr.empty()) {
            Wh_SetStringValue(capKey, L"");
        } else {
            wchar_t capBuf[1024] = {};
            if (Wh_GetStringValue(capKey, capBuf, ARRAYSIZE(capBuf)) > 0 &&
                capBuf[0] != 0) {
                targetStr = capBuf;
            }
        }

        parsed[i] = ParseSlotTarget(targetStr, argsStr);
    }

    std::lock_guard<std::mutex> lock(g_cfgMutex);
    for (int i = 0; i < kSlotCount; i++) {
        g_slots[i] = std::move(parsed[i]);
    }
}

int MapVkToSlot(DWORD vkCode, DWORD flags) {
    const bool isExtended = (flags & LLKHF_EXTENDED) != 0;

    if (vkCode >= VK_NUMPAD1 && vkCode <= VK_NUMPAD9) {
        return (int)(vkCode - VK_NUMPAD1);
    }

    if (!isExtended) {
        switch (vkCode) {
            case VK_END:
                return 0;  // 1
            case VK_DOWN:
                return 1;  // 2
            case VK_NEXT:
                return 2;  // 3
            case VK_LEFT:
                return 3;  // 4
            case VK_CLEAR:
                return 4;  // 5
            case VK_RIGHT:
                return 5;  // 6
            case VK_HOME:
                return 6;  // 7
            case VK_UP:
                return 7;  // 8
            case VK_PRIOR:
                return 8;  // 9
            default:
                break;
        }
    }

    if (g_enableTopRow.load(std::memory_order_relaxed)) {
        if (vkCode >= '1' && vkCode <= '9') {
            return (int)(vkCode - '1');
        }
    }

    return -1;
}

enum class ModState {
    None,
    Trigger,  // Win + Alt
    Capture   // Ctrl + Win + Alt
};

ModState GetModifierState() {
    bool winDown = ((GetAsyncKeyState(VK_LWIN) & 0x8000) != 0) ||
                   ((GetAsyncKeyState(VK_RWIN) & 0x8000) != 0);
    bool altDown = ((GetAsyncKeyState(VK_LMENU) & 0x8000) != 0) ||
                   ((GetAsyncKeyState(VK_RMENU) & 0x8000) != 0);
    bool ctrlDown = (GetAsyncKeyState(VK_CONTROL) & 0x8000) != 0;
    bool shiftDown = (GetAsyncKeyState(VK_SHIFT) & 0x8000) != 0;

    if (!winDown || !altDown || shiftDown) {
        return ModState::None;
    }
    return ctrlDown ? ModState::Capture : ModState::Trigger;
}

LRESULT CALLBACK LowLevelKeyboardProc(int nCode, WPARAM wParam, LPARAM lParam) {
    if (nCode == HC_ACTION && lParam) {
        const auto* kb = reinterpret_cast<const KBDLLHOOKSTRUCT*>(lParam);
        const DWORD vk = kb->vkCode;

        if (vk < 256) {
            if (wParam == WM_KEYUP || wParam == WM_SYSKEYUP) {
                if (g_keyActive[vk]) {
                    g_keyActive[vk] = false;
                    return 1;
                }
            } else if (wParam == WM_KEYDOWN || wParam == WM_SYSKEYDOWN) {
                int slot = MapVkToSlot(vk, kb->flags);
                if (slot >= 0) {
                    ModState mod = GetModifierState();
                    if (mod != ModState::None) {
                        bool physDown =
                            (GetAsyncKeyState((int)vk) & 0x8000) != 0;
                        if (!g_keyActive[vk] || !physDown) {
                            g_keyActive[vk] = true;
                            HWND targetWnd = g_execHwnd;
                            if (targetWnd) {
                                UINT msg = (mod == ModState::Capture)
                                               ? WM_APP_CAPTURE_SLOT
                                               : WM_APP_TRIGGER_SLOT;
                                PostMessageW(targetWnd, msg, (WPARAM)slot, 0);
                            }
                        }
                        return 1;
                    }
                }
            }
        }
    }
    return CallNextHookEx(g_kbHook, nCode, wParam, lParam);
}

struct CachedProcInfo {
    bool valid = false;
    std::wstring pathLower;
    std::wstring pkgFamilyLower;
};

using ProcCache = std::unordered_map<DWORD, CachedProcInfo>;

const CachedProcInfo& GetCachedProcInfo(DWORD pid,
                                        ProcCache& cache,
                                        bool needPkgFamily) {
    auto it = cache.find(pid);
    if (it != cache.end()) {
        return it->second;
    }

    CachedProcInfo info;
    if (pid != 0) {
        HANDLE hProc = OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION, FALSE, pid);
        if (hProc) {
            wchar_t pathBuf[MAX_PATH * 2];
            DWORD pathLen = ARRAYSIZE(pathBuf);
            if (QueryFullProcessImageNameW(hProc, 0, pathBuf, &pathLen)) {
                info.pathLower = NormalizePath(std::wstring(pathBuf, pathLen));
                info.valid = true;
            }
            if (needPkgFamily && g_pGetPackageFamilyName) {
                wchar_t pkgBuf[128];
                UINT32 pkgLen = ARRAYSIZE(pkgBuf);
                if (g_pGetPackageFamilyName(hProc, &pkgLen, pkgBuf) ==
                        ERROR_SUCCESS &&
                    pkgLen > 1) {
                    info.pkgFamilyLower =
                        ToLower(std::wstring(pkgBuf, pkgLen - 1));
                    info.valid = true;
                }
            }
            CloseHandle(hProc);
        }
    }

    return cache.emplace(pid, std::move(info)).first->second;
}

bool ProcessMatchesSlot(DWORD pid, const SlotConfig& slot, ProcCache& cache) {
    const CachedProcInfo& info =
        GetCachedProcInfo(pid, cache, slot.isAumid || slot.isShortName);
    if (!info.valid) {
        return false;
    }

    if (slot.isAumid) {
        return !slot.packageFamilyName.empty() &&
               info.pkgFamilyLower == slot.packageFamilyName;
    }

    if (slot.isShortName) {
        std::wstring exeBase = StripExeExt(GetFileNameLower(info.pathLower));
        if (exeBase == slot.shortName) {
            return true;
        }
        if (!info.pkgFamilyLower.empty() &&
            info.pkgFamilyLower.find(slot.shortName) != std::wstring::npos) {
            return true;
        }
        return false;
    }

    if (slot.hasDirectory) {
        if (info.pathLower == slot.lowerTarget) {
            return true;
        }
        if (info.pathLower.find(L"\\windowsapps\\") != std::wstring::npos &&
            GetFileNameLower(info.pathLower) == slot.exeName) {
            return true;
        }
        return false;
    }

    return GetFileNameLower(info.pathLower) == slot.exeName;
}

struct ChildMatchCtx {
    DWORD parentPid;
    const SlotConfig* slot;
    ProcCache* cache;
    bool matched;
    DWORD childPid;
};

BOOL CALLBACK EnumChildMatchProc(HWND hwndChild, LPARAM lParam) {
    auto* ctx = reinterpret_cast<ChildMatchCtx*>(lParam);
    DWORD childPid = 0;
    GetWindowThreadProcessId(hwndChild, &childPid);
    if (childPid != 0 && childPid != ctx->parentPid) {
        if (!ctx->slot ||
            ProcessMatchesSlot(childPid, *ctx->slot, *ctx->cache)) {
            ctx->matched = true;
            ctx->childPid = childPid;
            return FALSE;
        }
    }
    return TRUE;
}

bool IsCandidateVisibleWindow(HWND hwnd) {
    if (!IsWindowVisible(hwnd)) {
        return false;
    }

    LONG_PTR exStyle = GetWindowLongPtrW(hwnd, GWL_EXSTYLE);
    if ((exStyle & WS_EX_TOOLWINDOW) && !(exStyle & WS_EX_APPWINDOW)) {
        return false;
    }

    DWORD cloaked = 0;
    if (SUCCEEDED(DwmGetWindowAttribute(hwnd, DWMWA_CLOAKED, &cloaked,
                                        sizeof(cloaked)))) {
        if (cloaked != 0 && !IsIconic(hwnd)) {
            return false;
        }
    }

    return true;
}

struct FindWindowCtx {
    const SlotConfig* slot;
    HWND foregroundRoot;
    ProcCache cache;
    HWND bestHwnd = nullptr;
};

BOOL CALLBACK EnumTopWindowsProc(HWND hwnd, LPARAM lParam) {
    auto* ctx = reinterpret_cast<FindWindowCtx*>(lParam);
    if (!IsCandidateVisibleWindow(hwnd)) {
        return TRUE;
    }

    DWORD pid = 0;
    GetWindowThreadProcessId(hwnd, &pid);
    bool matched = ProcessMatchesSlot(pid, *ctx->slot, ctx->cache);

    if (!matched) {
        wchar_t cls[64] = {};
        if (GetClassNameW(hwnd, cls, ARRAYSIZE(cls)) > 0 &&
            wcscmp(cls, L"ApplicationFrameWindow") == 0) {
            ChildMatchCtx childCtx{pid, ctx->slot, &ctx->cache, false, 0};
            EnumChildWindows(hwnd, EnumChildMatchProc,
                             reinterpret_cast<LPARAM>(&childCtx));
            matched = childCtx.matched;
        }
    }

    if (matched) {
        if (hwnd == ctx->foregroundRoot) {
            ctx->bestHwnd = hwnd;
            return FALSE;
        }
        if (!ctx->bestHwnd) {
            ctx->bestHwnd = hwnd;
        }
    }

    return TRUE;
}

void ForceFocusWindow(HWND hwnd) {
    if (IsIconic(hwnd)) {
        ShowWindow(hwnd, SW_RESTORE);
    }

    if (GetForegroundWindow() == hwnd) {
        return;
    }

    AllowSetForegroundWindow(ASFW_ANY);
    if (SetForegroundWindow(hwnd) && GetForegroundWindow() == hwnd) {
        return;
    }

    HWND fg = GetForegroundWindow();
    DWORD fgThread = fg ? GetWindowThreadProcessId(fg, nullptr) : 0;
    DWORD curThread = GetCurrentThreadId();
    DWORD targetThread = GetWindowThreadProcessId(hwnd, nullptr);

    bool attachedFg = false;
    bool attachedTarget = false;
    if (fgThread && fgThread != curThread) {
        attachedFg = AttachThreadInput(curThread, fgThread, TRUE) != FALSE;
    }
    if (targetThread && targetThread != curThread && targetThread != fgThread) {
        attachedTarget =
            AttachThreadInput(curThread, targetThread, TRUE) != FALSE;
    }

    BringWindowToTop(hwnd);
    SetForegroundWindow(hwnd);

    if (attachedTarget) {
        AttachThreadInput(curThread, targetThread, FALSE);
    }
    if (attachedFg) {
        AttachThreadInput(curThread, fgThread, FALSE);
    }
}

void CloseWindowCleanly(HWND hwnd) {
    if (!PostMessageW(hwnd, WM_SYSCOMMAND, SC_CLOSE, 0)) {
        PostMessageW(hwnd, WM_CLOSE, 0, 0);
    }
}

bool TryResolveAppPaths(const std::wstring& exeName, std::wstring& outPath) {
    const HKEY roots[] = {HKEY_CURRENT_USER, HKEY_LOCAL_MACHINE};
    std::wstring subKey =
        L"SOFTWARE\\Microsoft\\Windows\\CurrentVersion\\App Paths\\" + exeName;
    for (HKEY root : roots) {
        wchar_t buf[MAX_PATH * 2] = {};
        DWORD size = sizeof(buf);
        if (RegGetValueW(root, subKey.c_str(), nullptr,
                         RRF_RT_REG_SZ | RRF_RT_REG_EXPAND_SZ, nullptr, buf,
                         &size) == ERROR_SUCCESS) {
            std::wstring candidate = StripQuotes(buf);
            if (!candidate.empty() &&
                GetFileAttributesW(candidate.c_str()) !=
                    INVALID_FILE_ATTRIBUTES) {
                outPath = candidate;
                return true;
            }
        }
    }
    return false;
}

bool FindShortcutInDir(const std::wstring& dir,
                       const std::wstring& shortLower,
                       std::wstring& outLnk) {
    WIN32_FIND_DATAW fd;
    HANDLE hFind = FindFirstFileW((dir + L"\\*").c_str(), &fd);
    if (hFind == INVALID_HANDLE_VALUE) {
        return false;
    }

    std::wstring partialMatch;
    do {
        if (wcscmp(fd.cFileName, L".") == 0 ||
            wcscmp(fd.cFileName, L"..") == 0) {
            continue;
        }
        std::wstring full = dir + L"\\" + fd.cFileName;
        if (fd.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) {
            if (FindShortcutInDir(full, shortLower, outLnk)) {
                FindClose(hFind);
                return true;
            }
        } else {
            std::wstring nameLower = ToLower(fd.cFileName);
            if (nameLower.size() > 4 &&
                nameLower.substr(nameLower.size() - 4) == L".lnk") {
                std::wstring stem = nameLower.substr(0, nameLower.size() - 4);
                if (stem == shortLower) {
                    outLnk = full;
                    FindClose(hFind);
                    return true;
                }
                if (partialMatch.empty() &&
                    stem.find(shortLower) != std::wstring::npos) {
                    partialMatch = full;
                }
            }
        }
    } while (FindNextFileW(hFind, &fd));

    FindClose(hFind);
    if (!partialMatch.empty()) {
        outLnk = partialMatch;
        return true;
    }
    return false;
}

bool TryResolveAppsFolder(const std::wstring& shortLower,
                          std::wstring& outAumid) {
    IShellItem* appsFolder = nullptr;
    if (FAILED(SHGetKnownFolderItem(FOLDERID_AppsFolder, KF_FLAG_DEFAULT,
                                    nullptr, IID_PPV_ARGS(&appsFolder)))) {
        return false;
    }

    IEnumShellItems* enumItems = nullptr;
    if (FAILED(appsFolder->BindToHandler(nullptr, BHID_EnumItems,
                                         IID_PPV_ARGS(&enumItems)))) {
        appsFolder->Release();
        return false;
    }

    std::wstring partialAumid;
    IShellItem* item = nullptr;
    ULONG fetched = 0;
    while (enumItems->Next(1, &item, &fetched) == S_OK && fetched == 1) {
        PWSTR dispName = nullptr;
        if (SUCCEEDED(item->GetDisplayName(SIGDN_NORMALDISPLAY, &dispName)) &&
            dispName) {
            std::wstring nameLower = ToLower(dispName);
            CoTaskMemFree(dispName);

            bool exact = (nameLower == shortLower);
            bool partial =
                (!exact && nameLower.find(shortLower) != std::wstring::npos);

            if (exact || (partial && partialAumid.empty())) {
                IShellItem2* item2 = nullptr;
                if (SUCCEEDED(item->QueryInterface(IID_PPV_ARGS(&item2))) &&
                    item2) {
                    PWSTR aumid = nullptr;
                    if (SUCCEEDED(item2->GetString(PKEY_AppUserModel_ID,
                                                   &aumid)) &&
                        aumid) {
                        std::wstring found(aumid);
                        CoTaskMemFree(aumid);
                        if (exact) {
                            outAumid = found;
                            item2->Release();
                            item->Release();
                            enumItems->Release();
                            appsFolder->Release();
                            return true;
                        }
                        partialAumid = found;
                    }
                    item2->Release();
                }
            }
        }
        item->Release();
    }

    enumItems->Release();
    appsFolder->Release();

    if (!partialAumid.empty()) {
        outAumid = partialAumid;
        return true;
    }
    return false;
}

bool ActivateByAumid(const std::wstring& aumid, const std::wstring& args) {
    IApplicationActivationManager* aam = nullptr;
    HRESULT hr = CoCreateInstance(
        CLSID_ApplicationActivationManager, nullptr, CLSCTX_INPROC_SERVER,
        IID_PPV_ARGS(&aam));
    if (FAILED(hr) || !aam) {
        return false;
    }

    AllowSetForegroundWindow(ASFW_ANY);
    CoAllowSetForegroundWindow(aam, nullptr);
    DWORD pid = 0;
    hr = aam->ActivateApplication(aumid.c_str(),
                                  args.empty() ? nullptr : args.c_str(),
                                  AO_NONE, &pid);
    aam->Release();
    return SUCCEEDED(hr);
}

bool TryLaunchExeDirect(const std::wstring& exePath,
                        const std::wstring& args,
                        const std::wstring& workDir) {
    if (!EndsWithInsensitive(exePath, L".exe")) {
        return false;
    }

    std::wstring cmdLine = L"\"" + exePath + L"\"";
    if (!args.empty()) {
        cmdLine += L" " + args;
    }

    STARTUPINFOW si{};
    si.cb = sizeof(si);
    si.dwFlags = STARTF_USESHOWWINDOW;
    si.wShowWindow = SW_SHOWNORMAL;

    PROCESS_INFORMATION pi{};
    AllowSetForegroundWindow(ASFW_ANY);
    if (CreateProcessW(exePath.c_str(), &cmdLine[0], nullptr, nullptr, FALSE,
                       0, nullptr, workDir.empty() ? nullptr : workDir.c_str(),
                       &si, &pi)) {
        CloseHandle(pi.hThread);
        CloseHandle(pi.hProcess);
        return true;
    }
    return false;
}

void LaunchSlotSync(const SlotConfig& slot) {
    if (slot.isAumid) {
        if (ActivateByAumid(slot.aumid, slot.args)) {
            return;
        }
        std::wstring fallback = L"shell:AppsFolder\\" + slot.aumid;
        AllowSetForegroundWindow(ASFW_ANY);
        ShellExecuteW(nullptr, L"open", fallback.c_str(),
                      slot.args.empty() ? nullptr : slot.args.c_str(), nullptr,
                      SW_SHOWNORMAL);
        return;
    }

    std::wstring execTarget = slot.target;
    std::wstring workDir;

    if (slot.isShortName) {
        std::wstring resolved;
        if (TryResolveAppPaths(slot.exeName, resolved)) {
            execTarget = resolved;
        } else {
            wchar_t pathBuf[MAX_PATH] = {};
            if (SearchPathW(nullptr, slot.shortName.c_str(), L".exe",
                            ARRAYSIZE(pathBuf), pathBuf, nullptr) > 0) {
                execTarget = pathBuf;
            } else {
                bool foundLnk = false;
                const KNOWNFOLDERID kFolders[] = {FOLDERID_Programs,
                                                  FOLDERID_CommonPrograms};
                for (const auto& fid : kFolders) {
                    PWSTR dir = nullptr;
                    if (SUCCEEDED(SHGetKnownFolderPath(fid, 0, nullptr, &dir)) &&
                        dir) {
                        foundLnk = FindShortcutInDir(dir, slot.shortName,
                                                     resolved);
                        CoTaskMemFree(dir);
                        if (foundLnk) {
                            execTarget = resolved;
                            break;
                        }
                    }
                }
                if (!foundLnk &&
                    TryResolveAppsFolder(slot.shortName, resolved)) {
                    if (resolved.find(L'!') != std::wstring::npos &&
                        ActivateByAumid(resolved, slot.args)) {
                        return;
                    }
                    execTarget = L"shell:AppsFolder\\" + resolved;
                }
            }
        }
    }

    size_t pos = execTarget.find_last_of(L"\\/");
    if (pos != std::wstring::npos) {
        workDir = execTarget.substr(0, pos);
    }

    if (TryLaunchExeDirect(execTarget, slot.args, workDir)) {
        return;
    }

    AllowSetForegroundWindow(ASFW_ANY);
    ShellExecuteW(nullptr, L"open", execTarget.c_str(),
                  slot.args.empty() ? nullptr : slot.args.c_str(),
                  workDir.empty() ? nullptr : workDir.c_str(), SW_SHOWNORMAL);
}

DWORD WINAPI LaunchThreadProc(LPVOID param) {
    auto* slot = reinterpret_cast<SlotConfig*>(param);
    CoInitializeEx(nullptr, COINIT_APARTMENTTHREADED);
    LaunchSlotSync(*slot);
    CoUninitialize();
    delete slot;
    return 0;
}

void LaunchSlotAsync(const SlotConfig& slot) {
    auto* copy = new SlotConfig(slot);
    HANDLE hThread =
        CreateThread(nullptr, 0, LaunchThreadProc, copy, 0, nullptr);
    if (hThread) {
        CloseHandle(hThread);
    } else {
        LaunchSlotSync(*copy);
        delete copy;
    }
}

void ShowToast(const std::wstring& text) {
    g_toastText = text;
    if (!g_toastHwnd) {
        return;
    }

    HDC hdc = GetDC(g_toastHwnd);
    HFONT hFont = CreateFontW(
        -18, 0, 0, 0, FW_SEMIBOLD, FALSE, FALSE, FALSE, DEFAULT_CHARSET,
        OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS, CLEARTYPE_QUALITY,
        DEFAULT_PITCH | FF_SWISS, L"Segoe UI");
    HFONT oldFont = (HFONT)SelectObject(hdc, hFont);
    RECT rcCalc{0, 0, 600, 40};
    DrawTextW(hdc, g_toastText.c_str(), -1, &rcCalc,
              DT_CALCRECT | DT_SINGLELINE);
    SelectObject(hdc, oldFont);
    DeleteObject(hFont);
    ReleaseDC(g_toastHwnd, hdc);

    int w = rcCalc.right + 36;
    int h = 42;
    int screenW = GetSystemMetrics(SM_CXSCREEN);
    int x = (screenW - w) / 2;
    int y = 36;

    HRGN rgn = CreateRoundRectRgn(0, 0, w + 1, h + 1, 14, 14);
    SetWindowRgn(g_toastHwnd, rgn, TRUE);
    SetWindowPos(g_toastHwnd, HWND_TOPMOST, x, y, w, h,
                 SWP_NOACTIVATE | SWP_SHOWWINDOW);
    InvalidateRect(g_toastHwnd, nullptr, TRUE);
    SetTimer(g_toastHwnd, kToastTimerId, 1600, nullptr);
}

void CaptureActiveWindowToSlot(int slotIndex) {
    if (slotIndex < 0 || slotIndex >= kSlotCount) {
        return;
    }

    HWND fg = GetForegroundWindow();
    if (!fg) {
        return;
    }

    HWND fgRoot = GetAncestor(fg, GA_ROOTOWNER);
    if (!fgRoot) {
        fgRoot = fg;
    }

    wchar_t cls[64] = {};
    if (GetClassNameW(fgRoot, cls, ARRAYSIZE(cls)) > 0) {
        if (wcscmp(cls, L"Progman") == 0 || wcscmp(cls, L"WorkerW") == 0 ||
            wcscmp(cls, L"Shell_TrayWnd") == 0) {
            return;
        }
    }

    DWORD pid = 0;
    GetWindowThreadProcessId(fgRoot, &pid);
    if (pid == 0) {
        return;
    }

    DWORD targetPid = pid;
    if (wcscmp(cls, L"ApplicationFrameWindow") == 0) {
        ProcCache tmpCache;
        ChildMatchCtx childCtx{pid, nullptr, &tmpCache, false, 0};
        EnumChildWindows(fgRoot, EnumChildMatchProc,
                         reinterpret_cast<LPARAM>(&childCtx));
        if (childCtx.matched && childCtx.childPid != 0) {
            targetPid = childCtx.childPid;
        }
    }

    HANDLE hProc =
        OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION, FALSE, targetPid);
    if (!hProc) {
        return;
    }

    std::wstring capturedTarget;
    std::wstring displayName;

    if (g_pGetApplicationUserModelId) {
        wchar_t aumidBuf[256];
        UINT32 aumidLen = ARRAYSIZE(aumidBuf);
        if (g_pGetApplicationUserModelId(hProc, &aumidLen, aumidBuf) ==
                ERROR_SUCCESS &&
            aumidLen > 1) {
            capturedTarget.assign(aumidBuf, aumidLen - 1);
        }
    }

    wchar_t pathBuf[MAX_PATH * 2];
    DWORD pathLen = ARRAYSIZE(pathBuf);
    if (QueryFullProcessImageNameW(hProc, 0, pathBuf, &pathLen)) {
        std::wstring fullPath(pathBuf, pathLen);
        size_t pos = fullPath.find_last_of(L'\\');
        displayName =
            (pos == std::wstring::npos) ? fullPath : fullPath.substr(pos + 1);
        if (capturedTarget.empty()) {
            capturedTarget = fullPath;
        }
    }

    CloseHandle(hProc);

    if (capturedTarget.empty()) {
        return;
    }

    wchar_t capKey[32];
    wsprintfW(capKey, L"captured_slot%d", slotIndex + 1);
    Wh_SetStringValue(capKey, capturedTarget.c_str());

    SlotConfig updated = ParseSlotTarget(capturedTarget, L"");
    {
        std::lock_guard<std::mutex> lock(g_cfgMutex);
        g_slots[slotIndex] = std::move(updated);
    }

    MessageBeep(MB_OK);

    const std::wstring& label =
        displayName.empty() ? capturedTarget : displayName;
    ShowToast(L"Slot " + std::to_wstring(slotIndex + 1) + L" bound: " + label);
}

void ExecuteSlot(int slotIndex) {
    if (slotIndex < 0 || slotIndex >= kSlotCount) {
        return;
    }

    SlotConfig slot;
    {
        std::lock_guard<std::mutex> lock(g_cfgMutex);
        slot = g_slots[slotIndex];
    }

    if (slot.target.empty()) {
        return;
    }

    HWND fg = GetForegroundWindow();
    HWND fgRoot = fg ? GetAncestor(fg, GA_ROOTOWNER) : nullptr;
    if (!fgRoot) {
        fgRoot = fg;
    }

    FindWindowCtx ctx{&slot, fgRoot, {}};
    EnumWindows(EnumTopWindowsProc, reinterpret_cast<LPARAM>(&ctx));

    if (ctx.bestHwnd) {
        if (ctx.bestHwnd == fgRoot || ctx.bestHwnd == fg) {
            CloseWindowCleanly(ctx.bestHwnd);
        } else {
            ForceFocusWindow(ctx.bestHwnd);
        }
        return;
    }

    // Either not running or hidden in system tray: activate cleanly via
    // single-instance IPC / AUMID.
    LaunchSlotAsync(slot);
}

LRESULT CALLBACK ToastWndProc(HWND hwnd,
                              UINT msg,
                              WPARAM wParam,
                              LPARAM lParam) {
    switch (msg) {
        case WM_PAINT: {
            PAINTSTRUCT ps;
            HDC hdc = BeginPaint(hwnd, &ps);
            RECT rc;
            GetClientRect(hwnd, &rc);
            HBRUSH bg = CreateSolidBrush(RGB(24, 24, 28));
            FillRect(hdc, &rc, bg);
            DeleteObject(bg);

            SetBkMode(hdc, TRANSPARENT);
            SetTextColor(hdc, RGB(240, 244, 248));
            HFONT hFont = CreateFontW(
                -18, 0, 0, 0, FW_SEMIBOLD, FALSE, FALSE, FALSE, DEFAULT_CHARSET,
                OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS, CLEARTYPE_QUALITY,
                DEFAULT_PITCH | FF_SWISS, L"Segoe UI");
            HFONT oldFont = (HFONT)SelectObject(hdc, hFont);
            DrawTextW(hdc, g_toastText.c_str(), -1, &rc,
                      DT_CENTER | DT_VCENTER | DT_SINGLELINE);
            SelectObject(hdc, oldFont);
            DeleteObject(hFont);
            EndPaint(hwnd, &ps);
            return 0;
        }
        case WM_TIMER:
            if (wParam == kToastTimerId) {
                KillTimer(hwnd, kToastTimerId);
                ShowWindow(hwnd, SW_HIDE);
            }
            return 0;
        default:
            return DefWindowProcW(hwnd, msg, wParam, lParam);
    }
}

LRESULT CALLBACK ExecWndProc(HWND hwnd,
                             UINT msg,
                             WPARAM wParam,
                             LPARAM lParam) {
    switch (msg) {
        case WM_APP_TRIGGER_SLOT:
            ExecuteSlot((int)wParam);
            return 0;
        case WM_APP_CAPTURE_SLOT:
            CaptureActiveWindowToSlot((int)wParam);
            return 0;
        case WM_APP_STOP_THREAD:
            PostQuitMessage(0);
            return 0;
        default:
            return DefWindowProcW(hwnd, msg, wParam, lParam);
    }
}

DWORD WINAPI ExecThreadProc(LPVOID) {
    CoInitializeEx(nullptr, COINIT_APARTMENTTHREADED);

    HINSTANCE hInst = GetModuleHandleW(nullptr);
    const wchar_t* clsExec = L"WindhawkQuickAppSlotsExecWnd";
    const wchar_t* clsToast = L"WindhawkQuickAppSlotsToastWnd";

    WNDCLASSEXW wc{};
    wc.cbSize = sizeof(wc);
    wc.lpfnWndProc = ExecWndProc;
    wc.hInstance = hInst;
    wc.lpszClassName = clsExec;
    RegisterClassExW(&wc);

    WNDCLASSEXW wct{};
    wct.cbSize = sizeof(wct);
    wct.lpfnWndProc = ToastWndProc;
    wct.hInstance = hInst;
    wct.lpszClassName = clsToast;
    RegisterClassExW(&wct);

    g_execHwnd = CreateWindowExW(0, clsExec, L"", 0, 0, 0, 0, 0, HWND_MESSAGE,
                                 nullptr, hInst, nullptr);

    g_toastHwnd = CreateWindowExW(
        WS_EX_TOPMOST | WS_EX_TOOLWINDOW | WS_EX_NOACTIVATE |
            WS_EX_TRANSPARENT | WS_EX_LAYERED,
        clsToast, L"", WS_POPUP, 0, 0, 100, 40, nullptr, nullptr, hInst,
        nullptr);
    if (g_toastHwnd) {
        SetLayeredWindowAttributes(g_toastHwnd, 0, 235, LWA_ALPHA);
    }

    if (g_execReadyEvent) {
        SetEvent(g_execReadyEvent);
    }

    MSG msg;
    while (GetMessageW(&msg, nullptr, 0, 0) > 0) {
        TranslateMessage(&msg);
        DispatchMessageW(&msg);
    }

    if (g_toastHwnd) {
        DestroyWindow(g_toastHwnd);
        g_toastHwnd = nullptr;
    }

    if (g_execHwnd) {
        DestroyWindow(g_execHwnd);
        g_execHwnd = nullptr;
    }

    UnregisterClassW(clsToast, hInst);
    UnregisterClassW(clsExec, hInst);
    CoUninitialize();
    return 0;
}

DWORD WINAPI HookThreadProc(LPVOID) {
    HINSTANCE hInst = GetModuleHandleW(nullptr);
    MSG msg;
    PeekMessageW(&msg, nullptr, WM_USER, WM_USER, PM_NOREMOVE);

    g_kbHook = SetWindowsHookExW(WH_KEYBOARD_LL, LowLevelKeyboardProc, hInst, 0);

    if (g_hookReadyEvent) {
        SetEvent(g_hookReadyEvent);
    }

    while (GetMessageW(&msg, nullptr, 0, 0) > 0) {
        if (msg.message == WM_APP_STOP_THREAD) {
            break;
        }
        TranslateMessage(&msg);
        DispatchMessageW(&msg);
    }

    if (g_kbHook) {
        UnhookWindowsHookEx(g_kbHook);
        g_kbHook = nullptr;
    }
    return 0;
}

}  // namespace

BOOL Wh_ModInit() {
    HMODULE hKernel = GetModuleHandleW(L"kernel32.dll");
    if (hKernel) {
        g_pGetPackageFamilyName = reinterpret_cast<GetPackageFamilyName_t>(
            GetProcAddress(hKernel, "GetPackageFamilyName"));
        g_pGetApplicationUserModelId =
            reinterpret_cast<GetApplicationUserModelId_t>(
                GetProcAddress(hKernel, "GetApplicationUserModelId"));
    }

    LoadSettings(false);

    g_execReadyEvent = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    g_execThread =
        CreateThread(nullptr, 0, ExecThreadProc, nullptr, 0, &g_execThreadId);
    if (!g_execThread) {
        if (g_execReadyEvent) {
            CloseHandle(g_execReadyEvent);
            g_execReadyEvent = nullptr;
        }
        return FALSE;
    }
    if (g_execReadyEvent) {
        WaitForSingleObject(g_execReadyEvent, 3000);
        CloseHandle(g_execReadyEvent);
        g_execReadyEvent = nullptr;
    }

    g_hookReadyEvent = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    g_hookThread =
        CreateThread(nullptr, 0, HookThreadProc, nullptr, 0, &g_hookThreadId);
    if (!g_hookThread) {
        if (g_hookReadyEvent) {
            CloseHandle(g_hookReadyEvent);
            g_hookReadyEvent = nullptr;
        }
        if (g_execHwnd) {
            PostMessageW(g_execHwnd, WM_APP_STOP_THREAD, 0, 0);
        }
        WaitForSingleObject(g_execThread, 3000);
        CloseHandle(g_execThread);
        g_execThread = nullptr;
        return FALSE;
    }
    if (g_hookReadyEvent) {
        WaitForSingleObject(g_hookReadyEvent, 3000);
        CloseHandle(g_hookReadyEvent);
        g_hookReadyEvent = nullptr;
    }

    return g_kbHook != nullptr && g_execHwnd != nullptr;
}

void Wh_ModUninit() {
    if (g_hookThreadId) {
        PostThreadMessageW(g_hookThreadId, WM_APP_STOP_THREAD, 0, 0);
    }
    if (g_hookThread) {
        WaitForSingleObject(g_hookThread, 3000);
        CloseHandle(g_hookThread);
        g_hookThread = nullptr;
        g_hookThreadId = 0;
    }

    if (g_execHwnd) {
        PostMessageW(g_execHwnd, WM_APP_STOP_THREAD, 0, 0);
    } else if (g_execThreadId) {
        PostThreadMessageW(g_execThreadId, WM_QUIT, 0, 0);
    }
    if (g_execThread) {
        WaitForSingleObject(g_execThread, 3000);
        CloseHandle(g_execThread);
        g_execThread = nullptr;
        g_execThreadId = 0;
    }
}

void Wh_ModSettingsChanged() {
    LoadSettings(true);
}

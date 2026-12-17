// ==WindhawkMod==
// @id              notification-center-to-left
// @name            Notification Center to Left
// @description     Slide the Windows 11 Notification Center and calendar in from the left
// @version         1.0.0
// @author          pleromyst
// @github          https://github.com/pleromyst
// @license         GPL-3.0
// @include         explorer.exe
// @include         ShellExperienceHost.exe
// @architecture    x86-64
// @compilerOptions -ldwmapi -ladvapi32
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Notification Center to Left

In Windows 11, click the taskbar clock or press `Win + N` to slide Notification Center and the calendar in from the left.

No setup or separate clock mod is required. Notification banners and Quick Settings (`Win + A`) stay in their usual positions.

To restore the default position, close Notification Center and disable this mod in Windhawk.

## First use

The first time you open Notification Center after enabling the mod, it may still slide in from the right. This is normal. It will slide in from the left the next time you open it.

![Notification Center sliding in from the left](https://i.imgur.com/v9XLPpf.gif)

Inspired by [**decipher3114**](https://github.com/decipher3114).
*/
// ==/WindhawkModReadme==

#include <windhawk_utils.h>
#include <dwmapi.h>
#include <securityappcontainer.h>
#include <atomic>
#include <cstdio>

namespace {

constexpr PCWSTR kModule = L"Windows.UI.ActionCenter.dll";
std::atomic<HWND> g_panel;
decltype(&DwmSetWindowAttribute) g_dwm;
decltype(&SetWindowPos) g_position;

// The shell owns this event only while the direction hook is active.
// Explorer signals it for a left-side opening, then releases its handle
// immediately so it cannot keep an unloaded shell's readiness alive.
SRWLOCK g_syncLock = SRWLOCK_INIT;
HANDLE g_directionEvent;
bool g_explorerReady;
HWND g_shown;
WCHAR g_openingName[512];

void EventName(WCHAR (&name)[80], DWORD pid) {
    swprintf(name, ARRAYSIZE(name), L"Windhawk.NotificationCenterLeft.v2.%lu", pid);
}

// An unqualified name in ShellExperienceHost can be relative to its AppContainer.
DWORD ResolveEventName(DWORD pid, WCHAR (&name)[512]) {
    HANDLE process = OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION, FALSE, pid);
    if (!process) return GetLastError();
    HANDLE token;
    BOOL ok = OpenProcessToken(process, TOKEN_QUERY, &token);
    DWORD error = ok ? ERROR_SUCCESS : GetLastError();
    CloseHandle(process);
    if (!ok) return error;

    WCHAR path[400];
    ULONG length;
    bool container = GetAppContainerNamedObjectPath(token, nullptr, ARRAYSIZE(path), path, &length);
    error = container ? ERROR_SUCCESS : GetLastError();
    CloseHandle(token);
    if (!container && error != ERROR_NOT_APPCONTAINER) return error;

    WCHAR leaf[80];
    EventName(leaf, pid);
    swprintf(name, ARRAYSIZE(name), L"%ls\\%ls", container ? path : L"Local", leaf);
    return ERROR_SUCCESS;
}

void PublishDirection() {
    WCHAR name[80];
    EventName(name, GetCurrentProcessId());
    AcquireSRWLockExclusive(&g_syncLock);
    SetLastError(ERROR_SUCCESS);
    HANDLE event = CreateEventW(nullptr, TRUE, FALSE, name);
    DWORD error = GetLastError();
    if (event && error == ERROR_ALREADY_EXISTS) {
        CloseHandle(event);
    } else if (event) {
        g_directionEvent = event;
        error = ERROR_SUCCESS;
    }
    ReleaseSRWLockExclusive(&g_syncLock);
    if (error) Wh_Log(L"[NCL] direction event failed error=%lu", error);
}

DWORD SignalOpening(PCWSTR name, bool left) {
    HANDLE event = OpenEventW(EVENT_MODIFY_STATE, FALSE, name);
    if (!event) return GetLastError();
    BOOL ok = left ? SetEvent(event) : ResetEvent(event);
    DWORD error = ok ? ERROR_SUCCESS : GetLastError();
    CloseHandle(event);
    return error;
}

// Called with g_syncLock held. Never move a window under this lock.
void ClearOpening() {
    g_panel = nullptr;
    g_shown = nullptr;
    if (g_openingName[0]) {
        SignalOpening(g_openingName, false);
        g_openingName[0] = 0;
    }
}

void EndOpening(HWND window) {
    AcquireSRWLockExclusive(&g_syncLock);
    if (g_shown == window) ClearOpening();
    ReleaseSRWLockExclusive(&g_syncLock);
}

bool BeginOpening(HWND window, DWORD pid) {
    AcquireSRWLockExclusive(&g_syncLock);
    if (g_shown == window) {
        bool left = g_panel.load() == window;
        ReleaseSRWLockExclusive(&g_syncLock);
        return left;
    }
    ClearOpening();
    g_shown = window;
    DWORD syncError = ERROR_SUCCESS;
    if (g_explorerReady) {
        syncError = ResolveEventName(pid, g_openingName);
        if (!syncError) syncError = SignalOpening(g_openingName, true);
        if (syncError) g_openingName[0] = 0;
    }
    bool left = g_explorerReady && !syncError;
    if (left) g_panel = window;
    ReleaseSRWLockExclusive(&g_syncLock);
    if (syncError) Wh_Log(L"[NCL] sync failed pid=%lu error=%lu", pid, syncError);
    return left;
}

bool IsPanel(HWND window, DWORD* owner = nullptr) {
    DWORD pid = 0;
    DWORD tid = GetWindowThreadProcessId(window, &pid);
    if (!tid || pid == GetCurrentProcessId()) return false;

    HANDLE process = OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION, FALSE, pid);
    if (!process) return false;
    WCHAR path[MAX_PATH];
    DWORD length = ARRAYSIZE(path);
    BOOL ok = QueryFullProcessImageNameW(process, 0, path, &length);
    CloseHandle(process);
    PCWSTR file = ok ? wcsrchr(path, L'\\') : nullptr;
    if (!file || _wcsicmp(file + 1, L"ShellExperienceHost.exe"))
        return false;

    HANDLE thread = OpenThread(THREAD_QUERY_LIMITED_INFORMATION, FALSE, tid);
    PWSTR name = nullptr;
    if (thread) {
        GetThreadDescription(thread, &name);
        CloseHandle(thread);
    }
    bool match = name && !wcscmp(name, L"ActionCenter");
    LocalFree(name);
    if (match && owner) *owner = pid;
    return match;
}

bool GetWorkArea(const RECT& r, RECT& work) {
    MONITORINFO mi{};
    mi.cbSize = sizeof(mi);
    if (!GetMonitorInfoW(MonitorFromRect(&r, MONITOR_DEFAULTTONEAREST), &mi))
        return false;
    work = mi.rcWork;
    return true;
}

struct Placement {
    HWND window;
    LONG original;
    LONG left;
    LONG right;
    LONG width;
    bool inferred;
};
SRWLOCK g_lock = SRWLOCK_INIT;
Placement g_restore{};
unsigned g_revision;
constexpr UINT kMove = SWP_NOSIZE | SWP_NOZORDER | SWP_NOACTIVATE;

void RestorePlacement(PCWSTR reason) {
    AcquireSRWLockShared(&g_lock);
    auto saved = g_restore;
    unsigned revision = g_revision;
    ReleaseSRWLockShared(&g_lock);
    if (!saved.window) return;

    RECT r{}, work{};
    if (!IsPanel(saved.window) || !GetWindowRect(saved.window, &r) ||
        !GetWorkArea(r, work) || r.right - r.left <= 1 || r.bottom - r.top <= 1) {
        Wh_Log(L"[NCL] restore reason=%s deferred=window", reason);
        return;
    }

    LONG width = r.right - r.left;
    if (r.left == work.left || r.left == saved.left) {
        bool edge = saved.inferred || saved.left != work.left ||
                    saved.right != work.right || saved.width != width;
        LONG target = edge ? work.right - width : saved.original;
        if (target <= work.left || target >= work.right) {
            Wh_Log(L"[NCL] restore reason=%s deferred=geometry target=%ld", reason, target);
            return;
        }
        BOOL moved = SetWindowPos(saved.window, nullptr, target, r.top, 0, 0, kMove);
        DWORD error = moved ? ERROR_SUCCESS : GetLastError();
        RECT after{};
        bool read = GetWindowRect(saved.window, &after);
        if (!read || after.left != target) {
            if (!read && moved) error = GetLastError();
            Wh_Log(L"[NCL] restore failed reason=%s target=%ld actual=%ld read=%d error=%lu",
                   reason, target, after.left, read, error);
            return;
        }
    }

    // A newer opening may have saved another placement during SetWindowPos.
    AcquireSRWLockExclusive(&g_lock);
    if (g_revision == revision) g_restore = {};
    ReleaseSRWLockExclusive(&g_lock);
}

void Remember(HWND window, LONG original, const RECT& work, LONG width) {
    if (original == work.left) return;
    AcquireSRWLockExclusive(&g_lock);
    g_restore = {window, original, work.left, work.right, width, false};
    ++g_revision;
    ReleaseSRWLockExclusive(&g_lock);
}

// A previous DLL can leave a cloaked panel behind without its saved X.
// Only infer a right edge at startup, never for subsequent native left opens.
void RecoverParkedPanel() {
    HWND window = nullptr;
    while ((window = FindWindowExW(nullptr, window, L"Windows.UI.Core.CoreWindow", nullptr))) {
        RECT r{}, work{};
        DWORD cloaked = 0;
        if (!GetWindowRect(window, &r) || r.right - r.left <= 1 || r.bottom - r.top <= 1 ||
            !GetWorkArea(r, work) || r.left != work.left || r.right >= work.right ||
            r.top != work.top || r.bottom != work.bottom ||
            (GetWindowLongW(window, GWL_EXSTYLE) & WS_EX_LAYOUTRTL) ||
            !IsPanel(window) || FAILED(DwmGetWindowAttribute(window, DWMWA_CLOAKED,
                                                           &cloaked, sizeof(cloaked))) ||
            !cloaked)
            continue;
        LONG width = r.right - r.left;
        AcquireSRWLockExclusive(&g_lock);
        if (!g_restore.window) {
            g_restore = {window, work.right - width, work.left, work.right, width, true};
            ++g_revision;
        }
        ReleaseSRWLockExclusive(&g_lock);
        break;
    }
}

void PlaceBeforeShow(HWND window) {
    RECT r{}, work{};
    if (!GetWindowRect(window, &r) || r.right - r.left <= 1 || r.bottom - r.top <= 1 ||
        !GetWorkArea(r, work) || r.left == work.left)
        return;
    if (!g_position(window, nullptr, work.left, r.top, 0, 0, kMove)) {
        Wh_Log(L"[NCL] move failed error=%lu", GetLastError());
        EndOpening(window);
        return;
    }
    Remember(window, r.left, work, r.right - r.left);
}

HRESULT WINAPI DwmSetWindowAttributeHook(HWND window, DWORD attribute,
                                         LPCVOID value, DWORD size) {
    if (attribute != DWMWA_CLOAK || size != sizeof(BOOL) || !value)
        return g_dwm(window, attribute, value, size);

    DWORD error = GetLastError();
    DWORD pid = 0;
    bool show = false;
    if (IsPanel(window, &pid)) {
        show = !*static_cast<const BOOL*>(value);
        if (!show) {
            EndOpening(window);
        } else {
            if (BeginOpening(window, pid)) {
                PlaceBeforeShow(window);
            } else {
                // A previous opening may have left the window parked on the left.
                RestorePlacement(L"show");
            }
        }
    }
    SetLastError(error);
    HRESULT result = g_dwm(window, attribute, value, size);
    if (show && FAILED(result)) {
        error = GetLastError();
        EndOpening(window);
        SetLastError(error);
    }
    return result;
}

BOOL WINAPI SetWindowPosHook(HWND window, HWND after, int x, int y, int cx, int cy,
                             UINT flags) {
    if (!window || window != g_panel.load() || (flags & SWP_NOMOVE))
        return g_position(window, after, x, y, cx, cy, flags);

    DWORD error = GetLastError();
    RECT r{}, work{};
    int width = cx, height = cy;
    if ((flags & SWP_NOSIZE) && GetWindowRect(window, &r) &&
        r.right - r.left > 1 && r.bottom - r.top > 1) {
        width = r.right - r.left;
        height = r.bottom - r.top;
    }
    // Explorer may supply the first usable dimensions even with SWP_NOSIZE.
    int original = x;
    if (width > 1 && height > 1 && IsPanel(window)) {
        RECT target{x, y, x + width, y + height};
        if (GetWorkArea(target, work)) x = work.left;
    }
    SetLastError(error);
    BOOL result = g_position(window, after, x, y, cx, cy, flags);
    if (result && original != x) {
        error = GetLastError();
        Remember(window, original, work, width);
        SetLastError(error);
    }
    return result;
}

bool LeftRequested() {
    AcquireSRWLockShared(&g_syncLock);
    bool left = g_directionEvent && WaitForSingleObject(g_directionEvent, 0) == WAIT_OBJECT_0;
    ReleaseSRWLockShared(&g_syncLock);
    return left;
}

bool (*g_fromLeft)(void*, bool);

bool AnimateFromLeft(void* page, bool input) {
    bool original = g_fromLeft(page, input);
    return LeftRequested() || original;
}

constexpr WCHAR kRightFormula[] = L"AnimationProps.Width * (1 - AnimationProps.VisibilityProgress)";
constexpr WCHAR kLeftFormula[] = L"-AnimationProps.Width * (1 - AnimationProps.VisibilityProgress)";

void (*g_initExpressions)(void*);
void* (*g_makeString)(void*, PCWSTR);

// Only inspect strings constructed synchronously by the notification center
// initializer. Restore the enclosing context on reentry or exception.
thread_local bool g_fixFormula;

void* MakeString(void* self, PCWSTR text) {
    if (g_fixFormula && text && !wcscmp(text, kRightFormula))
        text = kLeftFormula;
    return g_makeString(self, text);
}

void InitExpressions(void* page) {
    struct Scope {
        bool previous = g_fixFormula;
        ~Scope() { g_fixFormula = previous; }
    } scope;
    g_fixFormula = LeftRequested();
    g_initExpressions(page);
}

HMODULE g_module;
HANDLE g_stop;
HANDLE g_waiter;
bool g_shell;
bool g_registered;

// Keep the names visible to the catalog extractor and the final PDB retry.
#define NCL_DIRECTION_SYMBOL L"?ShouldAnimateFromLeft@NotificationCenterPage@ActionCenter@@AE$AAA_N_N@Z"
#define NCL_INIT_SYMBOL L"?InitializeInvokeDismissAnimationExpressions@NotificationCenterPage@ActionCenter@@AE$AAAXXZ"
#define NCL_STRING_SYMBOL L"??0hstring@param@winrt@@QEAA@QEB_W@Z"
constexpr DWORD kDelays[] = {0, 5000, 20000};

struct AnimationSymbols {
    decltype(g_fromLeft) direction = nullptr;
    decltype(g_initExpressions) init = nullptr;
    decltype(g_makeString) string = nullptr;

    bool Finish(bool install) const {
        if (!direction) return false;
        if (!install) return true;
        if (!WindhawkUtils::SetFunctionHook(direction, AnimateFromLeft, &g_fromLeft))
            return false;
        // Keep the native direction hook on builds without the formula pair.
        bool formulas = init && string &&
            WindhawkUtils::SetFunctionHook(init, InitExpressions, &g_initExpressions) &&
            WindhawkUtils::SetFunctionHook(string, MakeString, &g_makeString);
        if (!formulas)
            Wh_Log(L"[NCL] formula hooks unavailable initSymbol=%d stringSymbol=%d", !!init, !!string);
        return true;
    }
};

bool ResolveDirection(HMODULE module, bool install) {
    // Both hosts share one cache entry per PDB. Always resolve the same set.
    AnimationSymbols found;
    // Windows.UI.ActionCenter.dll
    WindhawkUtils::SYMBOL_HOOK symbols[] = {
        {{NCL_DIRECTION_SYMBOL}, &found.direction},
        {{NCL_INIT_SYMBOL}, &found.init, nullptr, true},
        {{NCL_STRING_SYMBOL}, &found.string, nullptr, true},
    };
    WH_HOOK_SYMBOLS_OPTIONS options{sizeof(options), nullptr, TRUE, nullptr};
    return WindhawkUtils::HookSymbols(module, symbols, ARRAYSIZE(symbols), &options) &&
           found.Finish(install);
}

// The final retry bypasses a cached failure without rewriting the cache.
bool FindDirection(HMODULE module, bool install) {
    WH_FIND_SYMBOL_OPTIONS options{sizeof(options), nullptr, TRUE};
    WH_FIND_SYMBOL data{};
    HANDLE search = Wh_FindFirstSymbol(module, &options, &data);
    if (!search) return false;
    AnimationSymbols found;
    do {
        PCWSTR name = data.symbolDecorated;
        if (!name) continue;
        if (!wcscmp(name, NCL_DIRECTION_SYMBOL))
            found.direction = reinterpret_cast<decltype(g_fromLeft)>(data.address);
        else if (!wcscmp(name, NCL_INIT_SYMBOL))
            found.init = reinterpret_cast<decltype(g_initExpressions)>(data.address);
        else if (!wcscmp(name, NCL_STRING_SYMBOL))
            found.string = reinterpret_cast<decltype(g_makeString)>(data.address);
        if (found.direction && found.init && found.string) break;
    } while (WaitForSingleObject(g_stop, 0) == WAIT_TIMEOUT &&
             Wh_FindNextSymbol(search, &data));
    Wh_FindCloseSymbol(search);
    return WaitForSingleObject(g_stop, 0) == WAIT_TIMEOUT && found.Finish(install);
}

#undef NCL_DIRECTION_SYMBOL
#undef NCL_INIT_SYMBOL
#undef NCL_STRING_SYMBOL

DWORD WINAPI PreloadDirection(void*) {
    WCHAR path[MAX_PATH];
    UINT n = GetWindowsDirectoryW(path, ARRAYSIZE(path));
    constexpr WCHAR suffix[] =
        L"\\SystemApps\\ShellExperienceHost_cw5n1h2txyewy\\Windows.UI.ActionCenter.dll";
    if (!n || n > ARRAYSIZE(path) - ARRAYSIZE(suffix)) {
        Wh_Log(L"[NCL] preload path unavailable");
        return 0;
    }
    wcscpy(path + n, suffix);
    for (size_t i = 0; i < ARRAYSIZE(kDelays); ++i) {
        if (WaitForSingleObject(g_stop, kDelays[i]) != WAIT_TIMEOUT) break;
        // Windhawk needs a module with a file name. Don't run the shell DLL's
        // initialization in Explorer or invoke anything from the mapped image.
        HMODULE image = LoadLibraryExW(path, nullptr, DONT_RESOLVE_DLL_REFERENCES);
        if (!image) {
            Wh_Log(L"[NCL] preload map failed error=%lu", GetLastError());
            break;
        }
        bool ok = i == ARRAYSIZE(kDelays) - 1 ? FindDirection(image, false)
                                              : ResolveDirection(image, false);
        FreeLibrary(image);
        if (ok) break;
        Wh_Log(L"[NCL] preload failed attempt=%u", static_cast<unsigned>(i + 1));
    }
    return 0;
}

DWORD WINAPI WaitForModule(void*) {
    // A module already present was tried once during Wh_ModInit.
    size_t first = g_module ? 1 : 0;
    while (!g_module) {
        if (WaitForSingleObject(g_stop, 500) != WAIT_TIMEOUT) return 0;
        GetModuleHandleExW(0, kModule, &g_module);
    }
    for (size_t i = first; i < ARRAYSIZE(kDelays); ++i) {
        if (WaitForSingleObject(g_stop, kDelays[i]) != WAIT_TIMEOUT) break;
        bool ok = i == ARRAYSIZE(kDelays) - 1 ? FindDirection(g_module, true)
                                              : ResolveDirection(g_module, true);
        if (!ok) {
            Wh_Log(L"[NCL] direction failed attempt=%u", static_cast<unsigned>(i + 1));
            continue;
        }
        if (WaitForSingleObject(g_stop, 0) != WAIT_TIMEOUT) break;
        if (Wh_ApplyHookOperations()) {
            if (WaitForSingleObject(g_stop, 0) == WAIT_TIMEOUT) PublishDirection();
        } else {
            Wh_Log(L"[NCL] direction apply failed");
        }
        break;
    }
    return 0;
}

}  // namespace

BOOL Wh_ModInit() {
    WCHAR path[MAX_PATH];
    DWORD length = GetModuleFileNameW(nullptr, path, ARRAYSIZE(path));
    if (!length || length >= ARRAYSIZE(path)) return FALSE;
    PCWSTR file = wcsrchr(path, L'\\');
    PCWSTR exe = file ? file + 1 : path;
    Wh_Log(L"[NCL] 1.0.0 host=%s pid=%lu", exe, GetCurrentProcessId());
    if (!_wcsicmp(exe, L"explorer.exe")) {
        bool dwm = WindhawkUtils::SetFunctionHook(
            DwmSetWindowAttribute, DwmSetWindowAttributeHook, &g_dwm);
        bool pos = WindhawkUtils::SetFunctionHook(
            SetWindowPos, SetWindowPosHook, &g_position);
        if (!dwm || !pos) Wh_Log(L"[NCL] placement failed dwm=%d pos=%d", dwm, pos);
        return dwm && pos;
    }
    if (_wcsicmp(exe, L"ShellExperienceHost.exe")) return FALSE;
    g_shell = true;
    if (GetModuleHandleExW(0, kModule, &g_module)) {
        g_registered = ResolveDirection(g_module, true);
        if (!g_registered) Wh_Log(L"[NCL] direction failed attempt=1");
    }
    return TRUE;
}

void Wh_ModAfterInit() {
    if (!g_shell) {
        AcquireSRWLockExclusive(&g_syncLock);
        g_explorerReady = true;
        ReleaseSRWLockExclusive(&g_syncLock);
        RecoverParkedPanel();
    } else if (g_registered) {
        PublishDirection();
        return;
    }
    g_stop = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    if (g_stop) {
        g_waiter = CreateThread(nullptr, 0, g_shell ? WaitForModule : PreloadDirection,
                                nullptr, 0, nullptr);
    }
    if (!g_waiter) Wh_Log(L"[NCL] worker failed error=%lu", GetLastError());
}

void Wh_ModBeforeUninit() {
    if (g_waiter) {
        SetEvent(g_stop);
        WaitForSingleObject(g_waiter, INFINITE);
        CloseHandle(g_waiter);
    }
    if (g_stop) CloseHandle(g_stop);

    AcquireSRWLockExclusive(&g_syncLock);
    if (g_shell) {
        if (g_directionEvent) CloseHandle(g_directionEvent);
        g_directionEvent = nullptr;
    } else {
        g_explorerReady = false;
        ClearOpening();
    }
    ReleaseSRWLockExclusive(&g_syncLock);
    if (!g_shell) RestorePlacement(L"before-unload");
}

void Wh_ModUninit() {
    if (!g_shell) RestorePlacement(L"unload");
    if (g_module) FreeLibrary(g_module);
}

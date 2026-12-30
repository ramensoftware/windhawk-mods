// ==WindhawkMod==
// @id              taskbar-suspend
// @name            Taskbar Suspend
// @description     Adds "Suspend process" and "Resume process" to the right-click menu of apps on the Windows 11 taskbar
// @version         1.0.1
// @author          DarkionAvey
// @github          https://github.com/DarkionAvey
// @include         explorer.exe
// @include         ShellExperienceHost.exe
// @architecture    x86-64
// @compilerOptions -lole32 -loleaut32 -lruntimeobject -luser32
// @license         GPL-3.0
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Suspend apps right from the Windows 11 taskbar

![screenshot](https://raw.githubusercontent.com/DarkionAvey/windhawk-taskbar-suspend/refs/heads/main/Screenshot.png)

Adds **Suspend process** to the menu you get when you right-click an app on the taskbar. A suspended app uses no processor time until you resume it: handy for a game you want to pause, or a program that keeps the fans running.

## Good to know

* A suspended app does not respond at all, and it keeps its memory. Save your work first. Online games and calls will disconnect.
* If several windows are combined in one button, the menu acts on all of them.
* There is no menu item for:
  * apps that run as administrator,
  * Microsoft Store apps, which Windows suspends by itself,
  * File Explorer and other programs that Windows needs.

## Credits and license

The suspend logic comes from [Nyrna](https://github.com/Merrit/nyrna) by Kristen McWilliam. Both are licensed under the GPL-3.0.

## Report bugs
Report bugs in the mod's main repository [Here](https://github.com/DarkionAvey/windhawk-taskbar-suspend/issues). Describe what you did and what you saw; a screenshot or a short video helps.
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- minimizeWindows: true
  $name: Minimize windows
  $description: Minimize an app's window before suspending it, and restore it after resuming. A suspended window left on the screen cannot redraw itself.
- resumeOnUnload: true
  $name: Automatically resume apps when turning off the mod
  $description: Resume the apps suspended by this mod when it is disabled, updated or uninstalled. For example, a game you paused starts running again when the mod updates. Turn this off to keep apps suspended through an update; you can then resume them from the taskbar menu as before. If you disable or uninstall the mod with this option off, you need Nyrna to resume them.
*/
// ==/WindhawkModSettings==

// Copyright (C) 2026 DarkionAvey
//
// The suspend and resume logic is ported from Nyrna, Copyright (C) Kristen
// McWilliam and contributors, https://github.com/Merrit/nyrna, GPL-3.0.
// Each ported function names its origin.
//
// This program is free software: you can redistribute it and/or modify it under
// the terms of the GNU General Public License as published by the Free Software
// Foundation, either version 3 of the License, or (at your option) any later
// version. It is distributed WITHOUT ANY WARRANTY. See the GNU General Public
// License for more details: https://www.gnu.org/licenses/.

#include <windhawk_utils.h>

#include <windows.h>
#include <tlhelp32.h>

#undef GetCurrentTime
#include <winrt/Windows.Foundation.h>
#include <winrt/Windows.Foundation.Collections.h>
#include <winrt/Windows.System.h>
#include <winrt/Windows.UI.h>
#include <winrt/Windows.UI.Core.h>
#include <winrt/Windows.UI.Xaml.h>
#include <winrt/Windows.UI.Xaml.Automation.h>
#include <winrt/Windows.UI.Xaml.Controls.h>
#include <winrt/Windows.UI.Xaml.Controls.Primitives.h>
#include <winrt/Windows.UI.Xaml.Input.h>
#include <winrt/Windows.UI.Xaml.Media.Animation.h>
#include <winrt/Windows.UI.Xaml.Media.h>

#include <algorithm>
#include <atomic>
#include <cmath>
#include <condition_variable>
#include <deque>
#include <functional>
#include <iterator>
#include <mutex>
#include <optional>
#include <string>
#include <string_view>
#include <thread>
#include <utility>
#include <vector>

// The taskbar's right-click menu is drawn by JumpViewUI.dll in
// ShellExperienceHost.exe, which runs in an AppContainer and cannot open other
// processes. The menu half of the mod therefore only shows the item. The
// Explorer half knows which button was clicked and does the work.

// ---------------------------------------------------------------------------
// Mod lifetime: calls that are inside a hook.
// ---------------------------------------------------------------------------
namespace lifetime {

std::atomic<unsigned> g_calls{0};

// Held by every hook. Windhawk removes the hooks before Wh_ModUninit, but a
// thread may still be inside one, waiting for the original function.
struct Call {
    Call() { g_calls.fetch_add(1); }
    ~Call() { g_calls.fetch_sub(1); }
    Call(const Call&) = delete;
    Call& operator=(const Call&) = delete;
};

// Held by every XAML handler. XAML keeps a handler while it runs, and releases it
// some time after it was taken off or its element is gone. That release is code
// of the mod too, and no Call covers it.
std::atomic<unsigned> g_handlers{0};

struct Handler {
    Handler() { g_handlers.fetch_add(1); }
    Handler(const Handler&) { g_handlers.fetch_add(1); }
    ~Handler() { g_handlers.fetch_sub(1); }
    Handler& operator=(const Handler&) = delete;
};

// Returns once no thread will return into the mod. It polls because a thread
// that has to signal would still be running mod code while it does.
void Await(const std::atomic<unsigned>& count) {
    while (count.load()) {
        Sleep(1);
    }
}

}  // namespace lifetime

// ---------------------------------------------------------------------------
// Process suspend and resume, ported from Nyrna.
// ---------------------------------------------------------------------------
namespace process {

// Identifies one process even when Windows reuses its ID.
struct Id {
    DWORD pid = 0;
    ULONGLONG created = 0;
};

class Handle {
public:
    explicit Handle(HANDLE handle) : m_handle(handle == INVALID_HANDLE_VALUE ? nullptr : handle) {}
    ~Handle() {
        if (m_handle) {
            CloseHandle(m_handle);
        }
    }
    Handle(const Handle&) = delete;
    Handle& operator=(const Handle&) = delete;
    HANDLE get() const { return m_handle; }
    explicit operator bool() const { return m_handle != nullptr; }

private:
    HANDLE m_handle;
};

std::optional<ULONGLONG> CreationTime(HANDLE process) {
    FILETIME created{}, exited{}, kernel{}, user{};
    if (!GetProcessTimes(process, &created, &exited, &kernel, &user)) {
        return std::nullopt;
    }
    return (ULONGLONG{created.dwHighDateTime} << 32) | created.dwLowDateTime;
}

std::optional<Id> Identify(DWORD pid) {
    Handle handle(OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION, FALSE, pid));
    if (!handle) {
        return std::nullopt;
    }
    const auto created = CreationTime(handle.get());
    if (!created) {
        return std::nullopt;
    }
    return Id{pid, *created};
}

// Nyrna: Win32ProcessRepository._getExecutableName.
std::wstring ExecutableName(HANDLE process) {
    std::wstring path(32768, L'\0');
    DWORD length = static_cast<DWORD>(path.size());
    if (!QueryFullProcessImageNameW(process, 0, path.data(), &length)) {
        return {};
    }
    path.resize(length);
    const size_t slash = path.find_last_of(L'\\');
    return slash == std::wstring::npos ? path : path.substr(slash + 1);
}

// Nyrna: _filteredWindows in lib/native_platform/src/win32/win32.dart, in the
// same order.
constexpr std::wstring_view kNyrnaFilteredWindows[] = {
    L"nyrna.exe",
    L"ApplicationFrameHost.exe",
    L"dwm.exe",
    L"explorer.exe",
    L"googledrivesync.exe",
    L"LogiOverlay.exe",
    L"PenTablet.exe",
    L"perfmon.exe",
    L"Rainmeter.exe",
    L"SystemSettings.exe",
    L"Taskmgr.exe",
    L"TextInputHost.exe",
    L"WinStore.App.exe",
};

// Not in Nyrna: processes the taskbar and its menu depend on.
constexpr std::wstring_view kShellProcesses[] = {
    L"SearchHost.exe",
    L"ShellExperienceHost.exe",
    L"ShellHost.exe",
    L"sihost.exe",
    L"StartMenuExperienceHost.exe",
    L"windhawk.exe",
};

bool IsProtectedName(std::wstring_view name) {
    const auto matches = [name](std::wstring_view other) {
        return CompareStringOrdinal(name.data(), static_cast<int>(name.size()), other.data(),
                                    static_cast<int>(other.size()), TRUE) == CSTR_EQUAL;
    };
    return std::ranges::any_of(kNyrnaFilteredWindows, matches) ||
           std::ranges::any_of(kShellProcesses, matches);
}

// A process that must keep running. One whose name cannot be read counts too.
bool IsProtected(DWORD pid) {
    if (pid == 0 || pid == GetCurrentProcessId()) {
        return true;
    }
    Handle handle(OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION, FALSE, pid));
    if (!handle) {
        return true;
    }
    BOOL critical = FALSE;
    if (IsProcessCritical(handle.get(), &critical) && critical) {
        return true;
    }
    const std::wstring name = ExecutableName(handle.get());
    return name.empty() || IsProtectedName(name);
}

// Nyrna: NtSuspendProcess and NtResumeProcess from win32_suspend_process.
using NtProcessCall = LONG(NTAPI*)(HANDLE process);

NtProcessCall NtdllProcessCall(const char* name) {
    return reinterpret_cast<NtProcessCall>(GetProcAddress(GetModuleHandleW(L"ntdll.dll"), name));
}

bool Call(const Id& id, const char* name) {
    const NtProcessCall call = NtdllProcessCall(name);
    Handle handle(OpenProcess(PROCESS_SUSPEND_RESUME | PROCESS_QUERY_LIMITED_INFORMATION, FALSE, id.pid));
    if (!call || !handle || CreationTime(handle.get()) != id.created) {
        return false;
    }
    const bool successful = call(handle.get()) >= 0;
    Wh_Log(L"%S %u: %s", name, id.pid, successful ? L"done" : L"failed");
    return successful;
}

// Nyrna: Win32ProcessRepository._getChildProcesses. Windows keeps the parent
// ID after the parent exits and may give that ID to a new process, so unlike
// Nyrna this only accepts children that are younger than the parent.
std::vector<Id> Children(const Id& parent) {
    std::vector<Id> children;
    Handle snapshot(CreateToolhelp32Snapshot(TH32CS_SNAPPROCESS, 0));
    if (!snapshot) {
        Wh_Log(L"Process snapshot failed: %u", GetLastError());
        return children;
    }
    PROCESSENTRY32W entry{};
    entry.dwSize = sizeof(entry);
    for (BOOL found = Process32FirstW(snapshot.get(), &entry); found;
         found = Process32NextW(snapshot.get(), &entry)) {
        if (entry.th32ParentProcessID != parent.pid || entry.th32ProcessID == parent.pid) {
            continue;
        }
        const auto child = Identify(entry.th32ProcessID);
        if (child && child->created >= parent.created) {
            children.push_back(*child);
        }
    }
    return children;
}

// Nyrna: Win32ProcessRepository.suspend and .resume. The process first, then
// its children, recursively. As in Nyrna the result is that of the process
// itself. Unlike Nyrna, protected children and what they started are left out.
bool ApplyToTree(const Id& id, const char* call, std::vector<DWORD>& visited) {
    if (std::ranges::find(visited, id.pid) != visited.end() || IsProtected(id.pid)) {
        return false;
    }
    visited.push_back(id.pid);
    if (!Call(id, call)) {
        return false;
    }
    for (const Id& child : Children(id)) {
        ApplyToTree(child, call, visited);
    }
    return true;
}

bool Suspend(const Id& id) {
    std::vector<DWORD> visited;
    return ApplyToTree(id, "NtSuspendProcess", visited);
}

bool Resume(const Id& id) {
    std::vector<DWORD> visited;
    return ApplyToTree(id, "NtResumeProcess", visited);
}

// The records of NtQuerySystemInformation(SystemProcessInformation).
struct ThreadRecord {
    LARGE_INTEGER kernelTime, userTime, createTime;
    ULONG waitTime;
    PVOID startAddress;
    HANDLE processId, threadId;
    LONG priority, basePriority;
    ULONG contextSwitches, state, waitReason;
};
struct ProcessRecord {
    ULONG nextEntryOffset;
    ULONG threadCount;
    LARGE_INTEGER reserved[3];
    LARGE_INTEGER createTime, userTime, kernelTime;
    USHORT nameLength, nameMaximumLength;
    PWSTR name;
    LONG basePriority;
    HANDLE processId;
    HANDLE parentProcessId;
    ULONG handleCount, sessionId;
    ULONG_PTR uniqueProcessKey;
    SIZE_T memoryCounters[12];
    LARGE_INTEGER ioCounters[6];
};
static_assert(sizeof(ThreadRecord) == 0x50 && sizeof(ProcessRecord) == 0x100);

std::optional<std::vector<BYTE>> SystemProcesses() {
    using Query = LONG(NTAPI*)(ULONG kind, PVOID buffer, ULONG size, PULONG needed);
    const auto query = reinterpret_cast<Query>(
        GetProcAddress(GetModuleHandleW(L"ntdll.dll"), "NtQuerySystemInformation"));
    if (!query) {
        return std::nullopt;
    }
    constexpr ULONG kSystemProcessInformation = 5;
    constexpr LONG kInfoLengthMismatch = static_cast<LONG>(0xC0000004);
    std::vector<BYTE> buffer(512 * 1024);
    for (;;) {
        ULONG needed = 0;
        const LONG status = query(kSystemProcessInformation, buffer.data(),
                                  static_cast<ULONG>(buffer.size()), &needed);
        if (status >= 0) {
            return buffer;
        }
        if (status != kInfoLengthMismatch) {
            return std::nullopt;
        }
        // Processes may start before the next call.
        buffer.resize(std::max<size_t>(needed, buffer.size()) + 64 * 1024);
    }
}

bool IsThreadSuspended(const std::vector<BYTE>& processes, DWORD pid, DWORD thread) {
    constexpr ULONG kWaiting = 5;
    // KWAIT_REASON Suspended and WrSuspended.
    constexpr ULONG kSuspended = 5, kWrSuspended = 12;
    const auto number = [](HANDLE id) { return static_cast<DWORD>(reinterpret_cast<ULONG_PTR>(id)); };
    for (size_t offset = 0;;) {
        const auto* record = reinterpret_cast<const ProcessRecord*>(processes.data() + offset);
        if (number(record->processId) == pid) {
            const auto* threads = reinterpret_cast<const ThreadRecord*>(record + 1);
            const auto* end = threads + record->threadCount;
            const auto* found = std::find_if(threads, end, [&](const ThreadRecord& entry) {
                return number(entry.threadId) == thread;
            });
            return found != end && found->state == kWaiting &&
                   (found->waitReason == kSuspended || found->waitReason == kWrSuspended);
        }
        if (!record->nextEntryOffset) {
            return false;
        }
        offset += record->nextEntryOffset;
    }
}

}  // namespace process

// ---------------------------------------------------------------------------
// Windows of a suspended app, ported from Nyrna.
// ---------------------------------------------------------------------------
namespace window {

// Nyrna waits a fixed 500 ms for a window to minimize. This waits for the
// minimize itself; the same 500 ms is only the limit for apps that ignore it.
constexpr DWORD kMinimizeLimit = 500;

thread_local HWND t_minimizing = nullptr;

void CALLBACK OnMinimize(HWINEVENTHOOK, DWORD, HWND hwnd, LONG object, LONG, DWORD, DWORD) {
    if (hwnd == t_minimizing && object == OBJID_WINDOW) {
        t_minimizing = nullptr;
    }
}

// Nyrna: Win32.minimizeWindow. False when there was nothing to minimize.
// Nyrna forces it with SW_FORCEMINIMIZE, which hides the window of an app that
// is not responding instead of minimizing it. Such a window is left as it is.
bool Minimize(HWND hwnd) {
    if (!IsWindowVisible(hwnd) || IsIconic(hwnd) || IsHungAppWindow(hwnd)) {
        return false;
    }
    DWORD pid = 0;
    const DWORD thread = GetWindowThreadProcessId(hwnd, &pid);
    t_minimizing = hwnd;
    const HWINEVENTHOOK hook = SetWinEventHook(EVENT_SYSTEM_MINIMIZESTART, EVENT_SYSTEM_MINIMIZESTART, nullptr,
                                               OnMinimize, pid, thread, WINEVENT_OUTOFCONTEXT);
    ShowWindowAsync(hwnd, SW_MINIMIZE);
    const ULONGLONG limit = GetTickCount64() + kMinimizeLimit;
    while (hook && t_minimizing) {
        const ULONGLONG now = GetTickCount64();
        if (now >= limit) {
            break;
        }
        MsgWaitForMultipleObjects(0, nullptr, FALSE, static_cast<DWORD>(limit - now), QS_ALLINPUT);
        MSG message;
        while (PeekMessageW(&message, nullptr, 0, 0, PM_REMOVE)) {
            DispatchMessageW(&message);
        }
    }
    t_minimizing = nullptr;
    if (hook) {
        UnhookWinEvent(hook);
    }
    // The event starts the minimize. The window's thread answers this once it
    // is back at its message loop, so it is not frozen halfway.
    DWORD_PTR ignored = 0;
    SendMessageTimeoutW(hwnd, WM_NULL, 0, 0, SMTO_ABORTIFHUNG, kMinimizeLimit, &ignored);
    return IsIconic(hwnd);
}

// Nyrna: Win32.restoreWindow. SW_RESTORE would take a maximized window that was
// not minimized out of that state. A window that looks open is included because
// a busy app may get to a minimize from before it was suspended only now.
void Restore(HWND hwnd) {
    if (IsWindowVisible(hwnd)) {
        ShowWindowAsync(hwnd, IsZoomed(hwnd) ? SW_SHOWMAXIMIZED : SW_RESTORE);
    }
}

WINDOWPLACEMENT Placement(HWND hwnd) {
    WINDOWPLACEMENT placement{};
    placement.length = sizeof(placement);
    GetWindowPlacement(hwnd, &placement);
    return placement;
}

bool OnScreen(const RECT& rect) {
    return MonitorFromRect(&rect, MONITOR_DEFAULTTONULL) != nullptr;
}

// The window's thread answers once it has handled what was asked of it before.
// Right after a resume Windows still takes the app for hung, so this must not
// give up on a hung window.
void AwaitAnswer(HWND hwnd) {
    DWORD_PTR ignored = 0;
    SendMessageTimeoutW(hwnd, WM_NULL, 0, 0, SMTO_NORMAL, kMinimizeLimit, &ignored);
}

// Restores a window of an app that was just resumed. It can end up where
// Windows keeps minimized windows, far outside every screen, and stay there.
// Then it goes back to where it was before.
void RestoreTo(HWND hwnd, WINDOWPLACEMENT before) {
    AwaitAnswer(hwnd);
    Restore(hwnd);
    AwaitAnswer(hwnd);
    const WINDOWPLACEMENT now = Placement(hwnd);
    if (IsIconic(hwnd) || OnScreen(now.rcNormalPosition) || !OnScreen(before.rcNormalPosition)) {
        return;
    }
    Wh_Log(L"The window came back outside the screen");
    before.showCmd = before.flags & WPF_RESTORETOMAXIMIZED ? SW_SHOWMAXIMIZED : now.showCmd;
    before.flags = WPF_ASYNCWINDOWPLACEMENT;
    SetWindowPlacement(hwnd, &before);
}

// Windows covers the window of an app that is not responding, which a suspended
// app becomes when it is used, with a stand-in titled "(Not Responding)". The
// stand-in belongs to dwm.exe and takes over the taskbar button. This user32
// export is undocumented; without it such a button gets no item.
using HungWindowFromGhostWindow_t = HWND(WINAPI*)(HWND);
HungWindowFromGhostWindow_t g_hungWindowFromGhostWindow = reinterpret_cast<HungWindowFromGhostWindow_t>(
    GetProcAddress(GetModuleHandleW(L"user32.dll"), "HungWindowFromGhostWindow"));

// The app's own window behind a stand-in, or the window itself.
HWND Real(HWND hwnd) {
    const HWND hung = g_hungWindowFromGhostWindow ? g_hungWindowFromGhostWindow(hwnd) : nullptr;
    return hung ? hung : hwnd;
}

}  // namespace window

// ---------------------------------------------------------------------------
// The app behind a taskbar button.
// ---------------------------------------------------------------------------
namespace app {

enum class Action : unsigned { None = 0, Suspend = 1, Resume = 2 };

struct Plan {
    Action action = Action::None;
    std::vector<process::Id> processes;
    std::vector<HWND> windows;
};

std::atomic<bool> g_minimizeWindows{true};
std::atomic<bool> g_resumeOnUnload{true};

// Nyrna: IsProcessSuspended in NativeLibrary.cpp, where any suspended thread
// counts. Some apps keep a suspended thread of their own, and other programs
// can start a thread in a suspended app, so this asks the threads that own the
// windows: an app is suspended when those are. Windows is asked every time and
// nothing is remembered, so it does not matter who suspended the app or
// whether the mod was running.
bool IsSuspended(const std::vector<BYTE>& processes, DWORD pid, const std::vector<HWND>& windows) {
    bool suspended = false;
    for (HWND hwnd : windows) {
        DWORD owner = 0;
        const DWORD thread = GetWindowThreadProcessId(hwnd, &owner);
        if (owner == pid) {
            if (!process::IsThreadSuspended(processes, pid, thread)) {
                return false;
            }
            suspended = true;
        }
    }
    return suspended;
}

DWORD WindowProcess(HWND hwnd) {
    DWORD pid = 0;
    GetWindowThreadProcessId(hwnd, &pid);
    return pid;
}

// What the menu item of a button with these windows does. With several
// processes Nyrna's toggleAll only acts on those in the same state, so
// "Suspend" leaves already suspended ones alone, and "Resume" needs all.
Plan MakePlan(std::vector<HWND> windows) {
    std::ranges::transform(windows, windows.begin(), window::Real);
    std::vector<process::Id> running, suspended;
    std::optional<std::vector<BYTE>> processes;
    for (HWND hwnd : windows) {
        const DWORD pid = WindowProcess(hwnd);
        const auto known = [pid](const process::Id& id) { return id.pid == pid; };
        if (std::ranges::any_of(running, known) || std::ranges::any_of(suspended, known) ||
            process::IsProtected(pid)) {
            continue;
        }
        const auto id = process::Identify(pid);
        // Fails for an app that runs as administrator: no item for it.
        if (!id || !process::Handle(OpenProcess(PROCESS_SUSPEND_RESUME, FALSE, pid))) {
            continue;
        }
        if (!processes && !(processes = process::SystemProcesses())) {
            return {};
        }
        const bool isSuspended = IsSuspended(*processes, pid, windows);
        (isSuspended ? suspended : running).push_back(*id);
    }
    Plan plan;
    if (!running.empty()) {
        plan.action = Action::Suspend;
        plan.processes = std::move(running);
    } else if (!suspended.empty()) {
        plan.action = Action::Resume;
        plan.processes = std::move(suspended);
    }
    for (HWND hwnd : windows) {
        if (std::ranges::find(plan.processes, WindowProcess(hwnd), &process::Id::pid) != plan.processes.end()) {
            plan.windows.push_back(hwnd);
        }
    }
    return plan;
}

std::vector<HWND> WindowsOf(const process::Id& id, const std::vector<HWND>& windows) {
    std::vector<HWND> result;
    std::ranges::copy_if(windows, std::back_inserter(result), [&](HWND hwnd) { return WindowProcess(hwnd) == id.pid; });
    return result;
}

// Put on the windows of an app that this mod suspends, so that turning the mod
// off resumes those apps and no others. Windows keeps it with the window: it
// outlasts Explorer and is gone with the app. It never decides what the menu
// says; that is always the app's real state.
constexpr wchar_t kSuspendedByMod[] = L"WindhawkTaskbarSuspend.Suspended";

// Nyrna: AppsListCubit._suspend. Minimize first or the window might not, and
// restore it if suspending failed, so that it does not look suspended.
bool Suspend(const process::Id& id, const std::vector<HWND>& windows) {
    std::vector<HWND> minimized;
    if (g_minimizeWindows) {
        std::ranges::copy_if(windows, std::back_inserter(minimized), window::Minimize);
    }
    const bool successful = process::Suspend(id);
    if (!successful) {
        std::ranges::for_each(minimized, window::Restore);
        return false;
    }
    for (HWND hwnd : windows) {
        if (!SetPropW(hwnd, kSuspendedByMod, reinterpret_cast<HANDLE>(1))) {
            Wh_Log(L"Marking the window failed: %u", GetLastError());
        }
    }
    return successful;
}

// Nyrna: AppsListCubit._resume. Restore after resuming or the window might
// not.
bool Resume(const process::Id& id, const std::vector<HWND>& windows) {
    std::vector<WINDOWPLACEMENT> placements;
    std::ranges::transform(windows, std::back_inserter(placements), window::Placement);
    const bool successful = process::Resume(id);
    if (successful) {
        for (HWND hwnd : windows) {
            RemovePropW(hwnd, kSuspendedByMod);
        }
    }
    if (successful && g_minimizeWindows) {
        for (size_t i = 0; i < windows.size(); i++) {
            window::RestoreTo(windows[i], placements[i]);
        }
    }
    return successful;
}

// Nyrna: AppsListCubit.toggle, which also reads the state again first. An app
// that changed since the menu opened is left alone: suspending it twice would
// take two resumes.
void Run(const Plan& plan) {
    const auto processes = process::SystemProcesses();
    if (!processes) {
        return;
    }
    for (const process::Id& id : plan.processes) {
        const auto windows = WindowsOf(id, plan.windows);
        const bool suspended = IsSuspended(*processes, id.pid, windows);
        if (plan.action == Action::Suspend && !suspended) {
            Suspend(id, windows);
        } else if (plan.action == Action::Resume && suspended) {
            Resume(id, windows);
        }
    }
}

BOOL CALLBACK AddMarkedWindow(HWND hwnd, LPARAM windows) {
    if (GetPropW(hwnd, kSuspendedByMod)) {
        reinterpret_cast<std::vector<HWND>*>(windows)->push_back(hwnd);
    }
    return TRUE;
}

// Explorer can run as several processes. Another program can have a window of this
// class too, so this looks at all of them.
bool OwnsTaskbar() {
    HWND hwnd = nullptr;
    while ((hwnd = FindWindowExW(nullptr, hwnd, L"Shell_TrayWnd", nullptr)) != nullptr) {
        if (WindowProcess(hwnd) == GetCurrentProcessId()) {
            return true;
        }
    }
    return false;
}

// The mod is unloading. Without it there is no menu to resume an app from, so
// its own apps are resumed unless the user chose otherwise. The marks go first,
// so that none is left behind whatever happens to the apps. Only an app that
// the user keeps suspended also keeps its mark, so that the mod still knows it
// as its own when it runs again. Only the process with the taskbar does this: two
// that resume the same app would also start threads that the app itself suspended.
void ReleaseOwn() {
    if (!OwnsTaskbar()) {
        return;
    }
    std::vector<HWND> marked;
    EnumWindows(AddMarkedWindow, reinterpret_cast<LPARAM>(&marked));
    const auto processes = marked.empty() ? std::nullopt : process::SystemProcesses();
    const bool resume = g_resumeOnUnload;
    for (HWND hwnd : marked) {
        if (resume || (processes && !IsSuspended(*processes, WindowProcess(hwnd), marked))) {
            RemovePropW(hwnd, kSuspendedByMod);
        }
    }
    if (!resume || !processes) {
        return;
    }
    std::vector<DWORD> done;
    for (HWND hwnd : marked) {
        const DWORD pid = WindowProcess(hwnd);
        if (std::ranges::find(done, pid) != done.end()) {
            continue;
        }
        done.push_back(pid);
        const auto id = process::Identify(pid);
        if (!id) {
            continue;
        }
        const auto windows = WindowsOf(*id, marked);
        // Another program may have resumed it.
        if (IsSuspended(*processes, pid, windows)) {
            Resume(*id, windows);
        }
    }
}

}  // namespace app

// ---------------------------------------------------------------------------
// The link between the menu and Explorer.
// ---------------------------------------------------------------------------
namespace link {

constexpr wchar_t kWindowClass[] = L"WindhawkTaskbarSuspend";

// What Explorer offers for the button whose menu is open. The token ties a
// click to that menu, so a click can never reach another app.
struct Offer {
    unsigned token = 0;
    app::Action action = app::Action::None;
    explicit operator bool() const { return token && action != app::Action::None; }
};

LRESULT Encode(const Offer& offer) {
    return offer ? static_cast<LRESULT>((offer.token << 2) | static_cast<unsigned>(offer.action)) : 0;
}

Offer Decode(ULONG_PTR value) {
    const auto action = static_cast<app::Action>(value & 3);
    if (action != app::Action::Suspend && action != app::Action::Resume) {
        return {};
    }
    return {static_cast<unsigned>(value >> 2), action};
}

UINT QueryMessage() {
    static const UINT message = RegisterWindowMessageW(L"WindhawkTaskbarSuspend.Query");
    return message;
}

UINT RunMessage() {
    static const UINT message = RegisterWindowMessageW(L"WindhawkTaskbarSuspend.Run");
    return message;
}

// Explorer's side. A window thread answers the menu at once; a second thread
// does the work, which may wait for the app's window.
class Server {
public:
    using Runner = std::function<void(const app::Plan&)>;

    bool Start(Runner runner) {
        m_runner = std::move(runner);
        m_stopping = false;
        HANDLE ready = CreateEventW(nullptr, TRUE, FALSE, nullptr);
        if (!ready) {
            return false;
        }
        m_windowThread = std::thread([this, ready] { WindowThread(ready); });
        WaitForSingleObject(ready, INFINITE);
        CloseHandle(ready);
        if (!m_window) {
            m_windowThread.join();
            return false;
        }
        m_workThread = std::thread([this] { WorkThread(); });
        return true;
    }

    // Takes no more clicks, finishes those already taken and joins both threads.
    void Stop() {
        if (m_windowThread.joinable()) {
            PostMessageW(m_window, WM_CLOSE, 0, 0);
            m_windowThread.join();
        }
        if (m_workThread.joinable()) {
            {
                std::lock_guard lock(m_mutex);
                m_stopping = true;
            }
            m_wake.notify_all();
            m_workThread.join();
        }
        m_window = nullptr;
    }

    // The menu of a button with these windows is about to open.
    void SetTarget(std::vector<HWND> windows) {
        std::lock_guard lock(m_mutex);
        Wh_Log(L"Right-click on a button with %zu windows", windows.size());
        m_target = std::move(windows);
        m_plan.reset();
        m_token = m_token >= kLastToken ? 1 : m_token + 1;
    }

private:
    static constexpr unsigned kLastToken = 0x1FFFFFFF;

    Offer Query() {
        std::vector<HWND> target;
        unsigned token;
        {
            std::lock_guard lock(m_mutex);
            if (m_plan) {
                return {m_token, m_plan->action};
            }
            target = m_target;
            token = m_token;
        }
        app::Plan plan = app::MakePlan(target);
        Wh_Log(L"The menu asked: %zu of its apps can be %s", plan.processes.size(),
               plan.action == app::Action::Resume ? L"resumed" : L"suspended");
        std::lock_guard lock(m_mutex);
        if (token != m_token) {
            return {};  // Another menu opened meanwhile; it asks for itself.
        }
        m_plan = std::move(plan);
        return {token, m_plan->action};
    }

    void Run(const Offer& offer) {
        std::lock_guard lock(m_mutex);
        if (!offer || offer.token != m_token || !m_plan || m_plan->action != offer.action) {
            Wh_Log(L"Ignored a click for another menu");
            return;
        }
        m_work.push_back(std::move(*m_plan));
        m_plan = app::Plan{};  // One menu, one click.
        m_wake.notify_one();
    }

    void WindowThread(HANDLE ready) {
        const HINSTANCE instance = ModuleInstance();
        WNDCLASSW windowClass{};
        windowClass.lpfnWndProc = WindowProc;
        windowClass.hInstance = instance;
        windowClass.lpszClassName = kWindowClass;
        RegisterClassW(&windowClass);
        const HWND hwnd = CreateWindowExW(0, kWindowClass, nullptr, 0, 0, 0, 0, 0, HWND_MESSAGE, nullptr, instance, this);
        if (hwnd) {
            // The menu's process runs in an AppContainer.
            ChangeWindowMessageFilterEx(hwnd, QueryMessage(), MSGFLT_ALLOW, nullptr);
            ChangeWindowMessageFilterEx(hwnd, RunMessage(), MSGFLT_ALLOW, nullptr);
        } else {
            Wh_Log(L"Message window failed: %u", GetLastError());
        }
        m_window = hwnd;
        SetEvent(ready);
        if (hwnd) {
            MSG message;
            while (GetMessageW(&message, nullptr, 0, 0) > 0) {
                DispatchMessageW(&message);
            }
        }
        UnregisterClassW(kWindowClass, instance);
    }

    static HINSTANCE ModuleInstance() {
        HMODULE module = nullptr;
        GetModuleHandleExW(
            GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS | GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
            reinterpret_cast<LPCWSTR>(&ModuleInstance), &module);
        return module;
    }

    static LRESULT CALLBACK WindowProc(HWND hwnd, UINT message, WPARAM wParam, LPARAM lParam) {
        if (message == WM_NCCREATE) {
            const auto* create = reinterpret_cast<const CREATESTRUCTW*>(lParam);
            SetWindowLongPtrW(hwnd, GWLP_USERDATA, reinterpret_cast<LONG_PTR>(create->lpCreateParams));
        }
        auto* server = reinterpret_cast<Server*>(GetWindowLongPtrW(hwnd, GWLP_USERDATA));
        if (server && message == QueryMessage() && message) {
            return Encode(server->Query());
        }
        if (server && message == RunMessage() && message) {
            server->Run(Decode(wParam));
            return 0;
        }
        if (message == WM_DESTROY) {
            PostQuitMessage(0);
            return 0;
        }
        return DefWindowProcW(hwnd, message, wParam, lParam);
    }

    void WorkThread() {
        for (;;) {
            app::Plan plan;
            {
                std::unique_lock lock(m_mutex);
                m_wake.wait(lock, [this] { return m_stopping || !m_work.empty(); });
                if (m_work.empty()) {
                    return;
                }
                plan = std::move(m_work.front());
                m_work.pop_front();
            }
            m_runner(plan);
        }
    }

    Runner m_runner;
    std::thread m_windowThread, m_workThread;
    HWND m_window = nullptr;
    std::mutex m_mutex;
    std::condition_variable m_wake;
    std::deque<app::Plan> m_work;
    bool m_stopping = false;
    std::vector<HWND> m_target;
    std::optional<app::Plan> m_plan;
    // Not from 1: a menu left from before the mod was reloaded has an old token.
    unsigned m_token = GetTickCount() & kLastToken;
};

// The menu's side: Explorer's message window. Explorer can run as several
// processes, and only the one with the taskbar knows the button.
HWND FindServer(DWORD explorerPid) {
    HWND hwnd = nullptr;
    while ((hwnd = FindWindowExW(HWND_MESSAGE, hwnd, kWindowClass, nullptr)) != nullptr) {
        if (app::WindowProcess(hwnd) == explorerPid) {
            break;
        }
    }
    return hwnd;
}

// The menu waits for the answer, so an Explorer that is stuck only costs the
// item, not the menu.
constexpr UINT kQueryLimit = 250;

Offer Query(HWND server) {
    if (!server || !QueryMessage()) {
        return {};
    }
    DWORD_PTR result = 0;
    const ULONGLONG start = GetTickCount64();
    const bool answered = SendMessageTimeoutW(server, QueryMessage(), 0, 0, SMTO_ABORTIFHUNG | SMTO_BLOCK, kQueryLimit, &result);
    const DWORD error = answered ? 0 : GetLastError();
    const Offer offer = Decode(answered ? result : 0);
    Wh_Log(L"Explorer %s after %llu ms (error %u): %s", answered ? L"answered" : L"did not answer", GetTickCount64() - start, error,
           offer ? offer.action == app::Action::Resume ? L"Resume" : L"Suspend" : L"no item");
    return offer;
}

bool Run(HWND server, const Offer& offer) {
    return server && offer && RunMessage() && PostMessageW(server, RunMessage(), Encode(offer), 0);
}

}  // namespace link

// ---------------------------------------------------------------------------
// The menu, in ShellExperienceHost.exe.
// ---------------------------------------------------------------------------
namespace menu {

namespace xaml = winrt::Windows::UI::Xaml;
namespace controls = winrt::Windows::UI::Xaml::Controls;
using winrt::Windows::Foundation::IInspectable;

// "Suspend process" and "Resume process" as Resource Monitor names them, in
// the user's language: strings of wdc.dll.
constexpr UINT kSuspendText = 32437;
constexpr UINT kResumeText = 32442;

std::wstring LoadText(app::Action action) {
    const HMODULE module = LoadLibraryExW(L"wdc.dll", nullptr,
                                          LOAD_LIBRARY_AS_DATAFILE | LOAD_LIBRARY_AS_IMAGE_RESOURCE |
                                              LOAD_LIBRARY_SEARCH_SYSTEM32);
    if (!module) {
        Wh_Log(L"wdc.dll failed to load: %u", GetLastError());
        return {};
    }
    wchar_t text[256]{};
    const int length = LoadStringW(module, action == app::Action::Resume ? kResumeText : kSuspendText, text, ARRAYSIZE(text));
    FreeLibrary(module);
    if (length <= 0) {
        Wh_Log(L"The text of the item is missing from wdc.dll");
    }
    return std::wstring(text, length > 0 ? length : 0);
}

// Pause and Play in Segoe MDL2 Assets and Segoe Fluent Icons, the fonts of the
// menu's own glyphs.
const wchar_t* GlyphOf(app::Action action) {
    return action == app::Action::Resume ? L"\uE768" : L"\uE769";
}

// JumpViewUI.dll is C++/CX: object parameters are borrowed interface pointers.
using OnContentsChanged_t = void (*)(void* frame, void* sender, void* args);
using DismissView_t = void (*)(void* frame, bool completed);
using UpdateWindowProperties_t = void (*)(void* frame);

OnContentsChanged_t OnContentsChanged_Original;
DismissView_t DismissView_Original;
UpdateWindowProperties_t UpdateWindowProperties;

// The interface that the page has at its start, so that a pointer to it is also
// the pointer that the functions above take.
// It is the same in every Windows version from 10 22H2 to 11 26H1. Not all of
// them have a symbol for it.
GUID g_frameInterface{0x3ADB4506, 0x3EB3, 0x3465, {0xBC, 0x6F, 0x63, 0x9A, 0x69, 0xA2, 0xAF, 0xBD}};

// Our item: a button of our own above "End task", or else above "Close window".
// The row below it gets a wider margin, and the button lies over that gap. It is
// a child of the list's footer, which takes no space itself. Windows' commands
// are not touched, and nothing of ours is inside a row that could run them.
struct Item {
    void* frame = nullptr;  // The menu's page. Alive while `page` is.
    winrt::weak_ref<xaml::FrameworkElement> page;
    winrt::weak_ref<controls::ListViewBase> list;
    winrt::weak_ref<controls::Canvas> layer;
    winrt::weak_ref<controls::Button> button;
    winrt::weak_ref<controls::ListViewItem> below;  // The row with the gap.
    std::optional<xaml::Thickness> margin;  // Its own margin before, if it had one.
    double gap = 0;  // What its top margin got more.
    winrt::event_token click{}, focus{}, layout{};
    winrt::event_token keys{};  // Of the list.
    link::Offer offer;
    HWND window = nullptr;  // Of its thread, for unloading.
    DWORD thread = 0;
    bool leaving = false;  // Being removed, or a part of that failed.
};

// The mod's unloading reads the threads; everything else is only used on the
// thread of the menu.
std::mutex g_itemsMutex;
std::vector<Item> g_items;
std::atomic<bool> g_stopping{false};

HWND Server() {
    const HWND taskbar = FindWindowW(L"Shell_TrayWnd", nullptr);
    const HWND server = taskbar ? link::FindServer(app::WindowProcess(taskbar)) : nullptr;
    if (!server) {
        Wh_Log(L"%s", taskbar ? L"The mod is not running in Explorer" : L"No taskbar");
    }
    return server;
}

// The item of this thread that matches. None while it is removed or the mod is
// unloading: the handlers then do nothing.
template <typename Match>
std::optional<Item> FindItem(const Match& match) {
    std::lock_guard lock(g_itemsMutex);
    if (g_stopping) {
        return std::nullopt;
    }
    const auto found = std::ranges::find_if(g_items, [&](const Item& item) { return item.thread == GetCurrentThreadId() && !item.leaving && match(item); });
    return found == g_items.end() ? std::nullopt : std::optional(*found);
}

std::optional<Item> FindItem(const controls::Button& button) {
    return FindItem([&](const Item& item) { return item.button.get() == button; });
}

// Gives the row below the item its own margin back.
void CloseGap(const Item& item) {
    const auto below = item.below.get();
    if (!below) {
        return;
    }
    if (item.margin) {
        below.Margin(*item.margin);
    } else {
        below.ClearValue(xaml::FrameworkElement::MarginProperty());
    }
}

// Takes an item out of its menu. The handlers go too: XAML can keep a removed
// element for a while, and they are code of the mod. A part that fails does not
// stop the others. The item then keeps what is left to do, and this is false.
bool Remove(Item& item) {
    bool complete = true;
    const auto part = [&](const auto& undo) {
        try {
            undo();
        } catch (const winrt::hresult_error& error) {
            Wh_Log(L"Removing a part of the item failed: %08X", static_cast<unsigned>(error.code().value));
            complete = false;
        }
    };
    const auto list = item.list.get();
    const auto button = item.button.get();
    const auto revoke = [&](const auto& element, winrt::event_token& token, const auto& undo) {
        if (element && token) {
            part([&] {
                undo(token);
                token = {};
            });
        }
    };
    revoke(list, item.keys, [&](const auto& token) { list.PreviewKeyDown(token); });
    revoke(button, item.click, [&](const auto& token) { button.Click(token); });
    revoke(button, item.focus, [&](const auto& token) { button.GettingFocus(token); });
    revoke(button, item.layout, [&](const auto& token) { button.LayoutUpdated(token); });
    part([&] {
        const auto layer = item.layer.get();
        if (!list || !layer) {
            return;
        }
        if (list.Footer() == layer) {
            list.Footer(nullptr);
        } else if (list.Header() == layer) {
            list.Header(nullptr);
        }
    });
    part([&] {
        CloseGap(item);
        item.below = nullptr;
    });
    return complete;
}

// Has Windows size the menu again, as soon as this thread is done with what it
// handles now. Unloading comes in a message that another thread sent, and COM
// refuses the calls that sizing makes while such a message is handled. Windows
// queues its own sizing too. Unloading waits for the handler.
void QueueResize(const Item& item) {
    const lifetime::Handler held;
    const auto resize = [held, weak = item.page, frame = item.frame] {
        const lifetime::Call call;
        try {
            const auto page = weak.get();
            const auto window = xaml::Window::Current();
            if (!page || (window && !window.Visible())) {  // The page outlives its menu.
                Wh_Log(L"The menu is closed and keeps its size");
                return;
            }
            page.UpdateLayout();
            UpdateWindowProperties(frame);
        } catch (const winrt::hresult_error& error) {
            Wh_Log(L"Resizing the menu failed: %08X", static_cast<unsigned>(error.code().value));
        }
    };
    try {
        if (const auto page = item.page.get()) {
            page.Dispatcher().RunAsync(winrt::Windows::UI::Core::CoreDispatcherPriority::Normal, resize);
        }
    } catch (const winrt::hresult_error& error) {
        Wh_Log(L"The menu cannot be resized: %08X", static_cast<unsigned>(error.code().value));
    }
}

// Removes this thread's items, or only the one of this page, and forgets the
// items of menus that are gone. A button that XAML still keeps has handlers of
// the mod, so it stays listed for unloading even without its list. So does an
// item that could not be removed completely, for the next try; the result is then
// false. A menu that is not about to be filled again has to be resized, or it
// keeps the space of the item.
bool RemoveItems(void* frame, bool resize) {
    const auto ofThisThread = [](const Item& item) { return item.thread == GetCurrentThreadId(); };
    std::vector<Item> items;
    {
        std::lock_guard lock(g_itemsMutex);
        std::erase_if(g_items, [&](const Item& item) { return ofThisThread(item) && !item.list.get() && !item.button.get(); });
        for (Item& item : g_items) {
            if (ofThisThread(item) && (!frame || item.frame == frame)) {
                item.leaving = true;
                items.push_back(item);
            }
        }
    }
    bool complete = true;
    for (Item& item : items) {
        const bool removed = Remove(item);
        complete = complete && removed;
        {
            // Listed until now, so that unloading waits for this thread. A page
            // has one item at most.
            std::lock_guard lock(g_itemsMutex);
            const auto listed = std::ranges::find_if(g_items, [&](const Item& other) { return ofThisThread(other) && other.frame == item.frame; });
            if (listed != g_items.end()) {
                if (removed) {
                    g_items.erase(listed);
                } else {
                    *listed = item;
                }
            }
        }
        if (resize) {
            QueueResize(item);
        }
    }
    return complete;
}

void OnClick(const IInspectable& sender, const xaml::RoutedEventArgs&) {
    const lifetime::Call call;
    try {
        const auto item = FindItem(sender.as<controls::Button>());
        const auto page = item ? item->page.get() : nullptr;
        if (!page) {
            return;
        }
        if (!link::Run(Server(), item->offer)) {
            Wh_Log(L"Explorer did not take the click: %u", GetLastError());
        }
        DismissView_Original(item->frame, true);  // As after "Close window".
    } catch (const winrt::hresult_error& error) {
        Wh_Log(L"Menu click failed: %08X", static_cast<unsigned>(error.code().value));
    }
}

// The next row that can have the focus, or nothing at the end of the list.
controls::ListViewItem NextRow(const controls::ListViewBase& list, int from, int step) {
    const int count = static_cast<int>(list.Items().Size());
    for (int i = from + step; i >= 0 && i < count; i += step) {
        const auto row = list.ContainerFromIndex(i).try_as<controls::ListViewItem>();
        if (row && row.IsEnabled() && row.Visibility() == xaml::Visibility::Visible) {
            return row;
        }
    }
    return nullptr;
}

// Windows focuses the list when the menu opens. That must not end up on our
// item, where the next Enter would suspend the app.
void OnGettingFocus(const xaml::UIElement& sender, const xaml::Input::GettingFocusEventArgs& args) {
    const lifetime::Call call;
    try {
        const auto item = args.FocusState() == xaml::FocusState::Programmatic ? FindItem(sender.as<controls::Button>()) : std::nullopt;
        const auto list = item ? item->list.get() : nullptr;
        if (!list) {
            return;
        }
        const auto first = NextRow(list, -1, 1);
        if (!first || !args.TrySetNewFocusedElement(first)) {
            args.TryCancel();
        }
    } catch (const winrt::hresult_error& error) {
        Wh_Log(L"Passing on the focus failed: %08X", static_cast<unsigned>(error.code().value));
    }
}

template <typename T, typename Visit>
void ForEachChild(const xaml::DependencyObject& parent, const Visit& visit) {
    const int count = xaml::Media::VisualTreeHelper::GetChildrenCount(parent);
    for (int i = 0; i < count; i++) {
        const auto child = xaml::Media::VisualTreeHelper::GetChild(parent, i);
        if (const auto match = child.try_as<T>()) {
            visit(match);
        }
        ForEachChild<T>(child, visit);
    }
}

// The icon and the name of an item. Icons are characters of the private use
// area.
struct Parts {
    controls::TextBlock glyph{nullptr}, name{nullptr};
    explicit Parts(const xaml::DependencyObject& item) {
        ForEachChild<controls::TextBlock>(item, [&](const controls::TextBlock& block) {
            const winrt::hstring text = block.Text();
            if (!text.empty()) {
                (text[0] >= 0xE000 && text[0] <= 0xF8FF ? glyph : name) = block;
            }
        });
    }
};

winrt::Windows::Foundation::Point PlaceIn(const xaml::UIElement& element, const xaml::UIElement& ancestor) {
    return element.TransformToVisual(ancestor).TransformPoint({0, 0});
}

void MoveBy(const xaml::FrameworkElement& element, double distance) {
    xaml::Thickness margin = element.Margin();
    margin.Left += distance;
    element.Margin(margin);
}

// The row that our item goes above, once it has its layout. Windows gives its
// commands these automation IDs in every language.
controls::ListViewItem RowBelow(const controls::ListViewBase& list) {
    controls::ListViewItem close{nullptr};
    for (uint32_t i = 0; i < list.Items().Size(); i++) {
        const auto row = list.ContainerFromIndex(i).try_as<controls::ListViewItem>();
        if (!row || row.ActualHeight() <= 0) {
            return nullptr;
        }
        const winrt::hstring id = xaml::Automation::AutomationProperties::GetAutomationId(row);
        if (id == L"EndTask") {
            return row;
        }
        if (id == L"Close") {
            close = row;
        }
    }
    return close;
}

// Gives the button the look of Windows' row: its height, colors, corners and
// text positions.
void MatchLook(const controls::Button& button, const controls::ListViewItem& row) {
    ForEachChild<controls::Primitives::ListViewItemPresenter>(row, [&](const auto& presenter) {
        button.CornerRadius(presenter.CornerRadius());
        const auto resources = button.Resources();
        const auto set = [&](const wchar_t* name, const xaml::Media::Brush& brush) {
            if (brush) {
                resources.Insert(winrt::box_value(name), brush);
            }
        };
        set(L"ButtonBackgroundPointerOver", presenter.PointerOverBackground());
        set(L"ButtonBackgroundPressed", presenter.PressedBackground());
    });
    button.Height(row.ActualHeight());
    button.FocusVisualMargin(row.FocusVisualMargin());
    button.FocusVisualPrimaryBrush(row.FocusVisualPrimaryBrush());
    button.FocusVisualPrimaryThickness(row.FocusVisualPrimaryThickness());
    button.FocusVisualSecondaryBrush(row.FocusVisualSecondaryBrush());
    button.FocusVisualSecondaryThickness(row.FocusVisualSecondaryThickness());
    const Parts ours(button), theirs(row);
    const auto content = button.Content().as<controls::Grid>().Children();
    const auto icon = content.GetAt(0).as<controls::FontIcon>();
    const auto name = content.GetAt(1).as<controls::TextBlock>();
    if (ours.glyph && theirs.glyph) {
        icon.FontSize(theirs.glyph.FontSize());
        MoveBy(icon, PlaceIn(theirs.glyph, row).X - PlaceIn(ours.glyph, button).X);
    }
    if (ours.name && theirs.name) {
        name.FontSize(theirs.name.FontSize());
        MoveBy(name, PlaceIn(theirs.name, row).X - PlaceIn(ours.name, button).X);
    }
    // The button reads its colors when it gets its template.
    const auto look = button.Template();
    button.Template(nullptr);
    button.Template(look);
}

// The list moves the focus between its own rows only. This makes the arrow keys
// stop at our item where it is shown. All other moves are left to Windows.
void OnPreviewKeyDown(const IInspectable& sender, const xaml::Input::KeyRoutedEventArgs& args) {
    const lifetime::Call call;
    using winrt::Windows::System::VirtualKey;
    const int step = args.Key() == VirtualKey::Down ? 1 : args.Key() == VirtualKey::Up ? -1 : 0;
    if (!step) {
        return;
    }
    try {
        const auto list = sender.as<controls::ListViewBase>();
        const auto item = FindItem([&](const Item& other) { return other.list.get() == list; });
        const auto button = item ? item->button.get() : nullptr;
        const auto below = item ? item->below.get() : nullptr;
        const int place = below ? list.IndexFromContainer(below) : -1;
        if (!button || place < 0) {
            return;
        }
        controls::Control next{nullptr};
        if (args.OriginalSource() == button) {
            next = NextRow(list, step > 0 ? place - 1 : place, step);
        } else if (const auto row = args.OriginalSource().try_as<controls::ListViewItem>()) {
            const int from = list.IndexFromContainer(row);
            const auto after = NextRow(list, from, step);
            const int to = after ? list.IndexFromContainer(after) : step > 0 ? place : -1;
            if (from >= 0 && (from < place) != (to < place)) {
                next = button;
            }
        }
        if (next && next.Focus(xaml::FocusState::Keyboard)) {
            args.Handled(true);
        }
    } catch (const winrt::hresult_error& error) {
        Wh_Log(L"Moving the focus failed: %08X", static_cast<unsigned>(error.code().value));
    }
}

void SetGap(void* frame, const controls::ListViewItem& below, const std::optional<xaml::Thickness>& margin, double gap) {
    std::lock_guard lock(g_itemsMutex);
    for (Item& item : g_items) {
        if (item.frame == frame) {
            item.below = below;
            item.margin = margin;
            item.gap = gap;
        }
    }
}

// Makes room for the item above this row and returns how much. Windows measures
// the menu once, when the list is filled, so it has to do that again.
double OpenGap(void* frame, const controls::ListViewItem& row, const xaml::FrameworkElement& page) {
    xaml::Thickness margin = row.Margin();
    const double gap = row.ActualHeight() + margin.Top + margin.Bottom;
    const bool own = row.ReadLocalValue(xaml::FrameworkElement::MarginProperty()) != xaml::DependencyProperty::UnsetValue();
    SetGap(frame, row, own ? std::optional(margin) : std::nullopt, gap);
    margin.Top += gap;
    row.Margin(margin);
    page.UpdateLayout();
    UpdateWindowProperties(frame);
    return gap;
}

// Keeps the button over the gap, whatever moves or resizes the row.
void FollowRow(const controls::Button& button, const controls::ListViewItem& row, double gap, const controls::Canvas& layer) {
    const auto place = PlaceIn(row, layer);
    const auto update = [](double current, double wanted, const auto& set) {
        if (!(std::abs(current - wanted) < 0.5)) {  // Also when it has no value yet.
            set(wanted);
        }
    };
    update(controls::Canvas::GetLeft(button), place.X, [&](double value) { controls::Canvas::SetLeft(button, value); });
    update(controls::Canvas::GetTop(button), place.Y - gap, [&](double value) { controls::Canvas::SetTop(button, value); });
    update(button.Width(), row.ActualWidth(), [&](double value) { button.Width(value); });
}

// Neither the mouse nor the keyboard may reach an item that cannot be seen.
void Show(const controls::Button& button, bool visible) {
    button.Opacity(visible ? 1 : 0);
    button.IsHitTestVisible(visible);
    button.IsTabStop(visible);
}

// Windows' rows get their size after the list was filled. Only then can ours
// take its place.
void OnLayout(const winrt::weak_ref<controls::Button>& weak) {
    const lifetime::Call call;
    const auto button = weak.get();
    const auto item = button ? FindItem(button) : std::nullopt;
    if (!item) {
        return;
    }
    try {
        const auto page = item->page.get();
        const auto list = item->list.get();
        const auto layer = item->layer.get();
        if (!page || !list || !layer) {
            return;
        }
        const auto row = button.ActualHeight() > 0 ? RowBelow(list) : nullptr;
        const auto below = item->below.get();
        if (row && row == below) {
            FollowRow(button, row, item->gap, layer);
            return;
        }
        if (below) {  // The list reuses its rows for other commands.
            CloseGap(*item);
            SetGap(item->frame, nullptr, std::nullopt, 0);
            Show(button, false);
        }
        if (!row) {
            return;
        }
        MatchLook(button, row);
        FollowRow(button, row, OpenGap(item->frame, row, page), layer);
        Show(button, true);
        const auto window = xaml::Window::Current();
        const auto transitions = list.ItemContainerTransitions();
        Wh_Log(L"Item in place: %.0f high; %u other rows, list %.0f, page %.0f, window %.0f high, %u row animations", row.ActualHeight(),
               list.Items().Size(), list.ActualHeight(), page.DesiredSize().Height, window ? window.Bounds().Height : 0.f,
               transitions ? transitions.Size() : 0);
    } catch (const winrt::hresult_error& error) {
        Wh_Log(L"Placing the item failed: %08X", static_cast<unsigned>(error.code().value));
        RemoveItems(item->frame, true);
    }
}

controls::Button MakeButton(const std::wstring& text, app::Action action) {
    controls::FontIcon icon;
    icon.Glyph(GlyphOf(action));
    icon.HorizontalAlignment(xaml::HorizontalAlignment::Left);
    controls::TextBlock name;
    name.Text(text);
    name.TextTrimming(xaml::TextTrimming::CharacterEllipsis);
    name.VerticalAlignment(xaml::VerticalAlignment::Center);
    controls::Grid content;
    content.Children().Append(icon);
    content.Children().Append(name);
    controls::Button button;
    button.Content(content);
    button.Padding({});
    button.BorderThickness({});
    button.Background(xaml::Media::SolidColorBrush(winrt::Windows::UI::Colors::Transparent()));
    button.HorizontalAlignment(xaml::HorizontalAlignment::Stretch);
    button.HorizontalContentAlignment(xaml::HorizontalAlignment::Stretch);
    Show(button, false);  // Until it has its place.
    xaml::Automation::AutomationProperties::SetName(button, text);
    return button;
}

// As in CoreWindow.h of the Windows SDK.
constexpr GUID kCoreWindowInterop{0x45D64A29, 0xA63E, 0x4CB6, {0xB4, 0x98, 0x57, 0x81, 0xD2, 0x98, 0xCB, 0x4F}};
struct ICoreWindowInterop : ::IUnknown {
    virtual HRESULT __stdcall get_WindowHandle(HWND* hwnd) = 0;
    virtual HRESULT __stdcall put_MessageHandled(unsigned char value) = 0;
};

HWND ThreadWindow() {
    HWND hwnd = nullptr;
    if (const auto window = winrt::Windows::UI::Core::CoreWindow::GetForCurrentThread()) {
        winrt::com_ptr<ICoreWindowInterop> interop;
        winrt::check_hresult(winrt::get_unknown(window)->QueryInterface(kCoreWindowInterop, interop.put_void()));
        winrt::check_hresult(interop->get_WindowHandle(&hwnd));
    }
    return hwnd;
}

// Puts our item into the menu of this page.
void Insert(void* frame, const link::Offer& offer, const std::wstring& text) {
    IInspectable object{nullptr};
    winrt::copy_from_abi(object, frame);
    const auto page = object.try_as<xaml::FrameworkElement>();
    const auto list = page ? page.FindName(L"SystemItemList").try_as<controls::ListViewBase>() : nullptr;
    if (!list) {
        Wh_Log(L"The menu has no list of commands");
        return;
    }
    // Without the window, unloading could not take the item out again.
    const HWND window = ThreadWindow();
    if (!window) {
        Wh_Log(L"The menu has no window");
        return;
    }
    // Another mod may use one of them. The item has the same place either way.
    const bool footer = !list.Footer();
    if (!footer && list.Header()) {
        Wh_Log(L"The header and footer of the menu are both taken");
        return;
    }
    const auto button = MakeButton(text, offer.action);
    const controls::Canvas layer;
    layer.Children().Append(button);
    Item item{.frame = frame, .page = page, .list = list, .layer = layer, .button = button, .offer = offer, .window = window, .thread = GetCurrentThreadId()};
    const lifetime::Handler held;
    item.click = button.Click([held](const auto& sender, const auto& args) { OnClick(sender, args); });
    item.focus = button.GettingFocus([held](const auto& sender, const auto& args) { OnGettingFocus(sender, args); });
    item.layout = button.LayoutUpdated([held, weak = winrt::make_weak(button)](const auto&, const auto&) { OnLayout(weak); });
    // Last, because the list outlives a button that could not be set up.
    item.keys = list.PreviewKeyDown([held](const auto& sender, const auto& args) { OnPreviewKeyDown(sender, args); });
    bool added = false;
    {
        std::lock_guard lock(g_itemsMutex);
        if (!g_stopping) {
            g_items.push_back(item);
            added = true;
        }
    }
    if (!added) {
        Remove(item);  // The list would keep a handler of the mod.
        return;
    }
    if (footer) {
        list.Footer(layer);
    } else {
        list.Header(layer);
    }
    Wh_Log(L"Item added");
}

// Asks Explorer and puts the item into the menu of this page.
void Offer(void* frame) {
    try {
        if (!RemoveItems(frame, false) || g_stopping) {
            return;
        }
        const link::Offer offer = link::Query(Server());
        const std::wstring text = offer ? LoadText(offer.action) : std::wstring();
        if (!text.empty()) {
            Insert(frame, offer, text);
        }
    } catch (const winrt::hresult_error& error) {
        Wh_Log(L"Adding the item failed: %08X", static_cast<unsigned>(error.code().value));
        RemoveItems(frame, false);
    }
}

// Windows fills the menu, possibly several times while it is open.
void OnContentsChanged_Hook(void* frame, void* sender, void* args) {
    const lifetime::Call call;
    Offer(frame);
    OnContentsChanged_Original(frame, sender, args);
}

// Windows freezes ShellExperienceHost.exe while none of its windows is open. A
// mod that is turned on then starts only when the next menu wakes the process,
// and that menu can be filled before the hooks are there. It gets its item here.
void OfferInOpenMenu(const xaml::DependencyObject& content) {
    if (!content) {
        return;
    }
    const auto offer = [](const xaml::FrameworkElement& element) {
        winrt::com_ptr<::IUnknown> frame;
        if (SUCCEEDED(winrt::get_unknown(element)->QueryInterface(g_frameInterface, frame.put_void()))) {
            Wh_Log(L"A menu was there before the mod");
            Offer(frame.get());
        }
    };
    if (const auto element = content.try_as<xaml::FrameworkElement>()) {
        offer(element);
    }
    ForEachChild<xaml::FrameworkElement>(content, offer);
}

// XAML may only be used on its own thread. This runs there, sent by the threads
// that load and unload the mod.
enum class Task : WPARAM { Offer, Remove };

UINT TaskMessage() {
    static const UINT message = RegisterWindowMessageW(L"WindhawkTaskbarSuspend.Task");
    return message;
}

LRESULT CALLBACK TaskHook(int code, WPARAM wParam, LPARAM lParam) {
    const lifetime::Call call;
    const auto* sent = reinterpret_cast<const CWPSTRUCT*>(lParam);
    if (code == HC_ACTION && sent->message == TaskMessage()) {
        if (static_cast<Task>(sent->wParam) == Task::Remove) {
            RemoveItems(nullptr, true);
        } else {
            try {
                const auto window = xaml::Window::Current();
                OfferInOpenMenu(window ? window.Content() : nullptr);
            } catch (const winrt::hresult_error& error) {
                Wh_Log(L"Looking for an open menu failed: %08X", static_cast<unsigned>(error.code().value));
            }
        }
    }
    return CallNextHookEx(nullptr, code, wParam, lParam);
}

// Each XAML thread has one such window. EnumWindows and EnumThreadWindows leave
// out the windows of ShellExperienceHost.exe.
std::vector<HWND> CoreWindows() {
    std::vector<HWND> windows;
    HWND hwnd = nullptr;
    while ((hwnd = FindWindowExW(nullptr, hwnd, L"Windows.UI.Core.CoreWindow", nullptr)) != nullptr) {
        if (app::WindowProcess(hwnd) == GetCurrentProcessId()) {
            windows.push_back(hwnd);
        }
    }
    return windows;
}

void RunInThreadOf(HWND hwnd, Task task) {
    const DWORD thread = GetWindowThreadProcessId(hwnd, nullptr);
    if (!thread) {
        return;  // The window is gone.
    }
    const HHOOK hook = SetWindowsHookExW(WH_CALLWNDPROC, TaskHook, nullptr, thread);
    if (!hook) {
        Wh_Log(L"The menu's thread cannot be reached: %u", GetLastError());
        return;
    }
    if (task == Task::Remove) {
        // No timeout: the mod must not go while the menu has its handlers. The
        // menu's thread never waits for this one.
        SendMessageW(hwnd, TaskMessage(), static_cast<WPARAM>(task), 0);
    } else {
        // A hung menu only goes without its item. The limit only sets how often
        // Windows checks for that.
        constexpr UINT kCheckInterval = 500;
        DWORD_PTR ignored = 0;
        if (!SendMessageTimeoutW(hwnd, TaskMessage(), static_cast<WPARAM>(task), 0, SMTO_ABORTIFHUNG | SMTO_NOTIMEOUTIFNOTHUNG, kCheckInterval, &ignored)) {
            Wh_Log(L"The menu's thread did not answer: %u", GetLastError());
        }
    }
    UnhookWindowsHookEx(hook);
}

void OfferInOpenMenus() {
    const auto windows = CoreWindows();
    Wh_Log(L"Looking for an open menu in %zu windows", windows.size());
    for (HWND hwnd : windows) {
        RunInThreadOf(hwnd, Task::Offer);
    }
}

void StopAndRemoveItems() {
    std::vector<HWND> windows;
    {
        std::lock_guard lock(g_itemsMutex);
        g_stopping = true;
        for (const Item& item : g_items) {
            if (std::ranges::find(windows, item.window) == windows.end()) {
                windows.push_back(item.window);
            }
        }
    }
    for (HWND hwnd : windows) {
        RunInThreadOf(hwnd, Task::Remove);
    }
    // Handlers go with their elements. An item that was not reached above goes when
    // Windows fills its menu again: the hooks still work here.
    lifetime::Await(lifetime::g_handlers);
}

bool HookModule(HMODULE module) {
    // JumpViewUI.dll
    WindhawkUtils::SYMBOL_HOOK hooks[] = {
        {{L"private: void __cdecl JumpViewUI::TaskbarJumpListFrame::OnJumpListContentsChanged(class Platform::Object ^,class JumpViewUI::JumpListContentsChangedEventArgs ^)"},
         &OnContentsChanged_Original,
         OnContentsChanged_Hook},
        {{L"private: void __cdecl JumpViewUI::TaskbarJumpListFrame::DismissView(bool)"},
         &DismissView_Original},
        {{L"private: void __cdecl JumpViewUI::TaskbarJumpListFrame::UpdateWindowProperties(void)"},
         &UpdateWindowProperties},
    };
    return WindhawkUtils::HookSymbols(module, hooks, ARRAYSIZE(hooks));
}

}  // namespace menu

// ---------------------------------------------------------------------------
// The taskbar, in explorer.exe.
// ---------------------------------------------------------------------------
namespace taskbar {

using GetJumpViewParams_t = HRESULT (*)(void* taskList, void* buttonGroup, void* taskItem, int index, bool flag, void** params);
using GetNumItems_t = int (*)(void* buttonGroup);
using GetTaskItem_t = void* (*)(void* buttonGroup, int index);
using GetWindow_t = HWND (*)(void* taskItem);

GetJumpViewParams_t GetJumpViewParams_Original;
GetNumItems_t GetNumItems;
GetTaskItem_t GetTaskItem;
GetWindow_t GetWindow;
void* g_windowTaskItemVtable;

// Process exit must not run the destructors of its threads.
[[clang::no_destroy]] std::optional<link::Server> g_server;

// Store apps have another item class. Their window belongs to
// ApplicationFrameHost.exe, which all of them share, and Windows already
// suspends them when they are minimized.
void AddWindow(void* taskItem, std::vector<HWND>& windows) {
    if (taskItem && *static_cast<void**>(taskItem) == g_windowTaskItemVtable) {
        if (HWND hwnd = GetWindow(taskItem)) {
            windows.push_back(hwnd);
        }
    }
}

// The window of the clicked button, or all windows of a combined one.
std::vector<HWND> ButtonWindows(void* buttonGroup, void* taskItem) {
    std::vector<HWND> windows;
    if (taskItem) {
        AddWindow(taskItem, windows);
    } else if (buttonGroup) {
        const int count = GetNumItems(buttonGroup);
        for (int i = 0; i < count; i++) {
            AddWindow(GetTaskItem(buttonGroup, i), windows);
        }
    }
    return windows;
}

// Called when a button's right-click menu is about to open.
HRESULT GetJumpViewParams_Hook(void* taskList, void* buttonGroup, void* taskItem, int index, bool flag, void** params) {
    const lifetime::Call call;
    g_server->SetTarget(ButtonWindows(buttonGroup, taskItem));
    return GetJumpViewParams_Original(taskList, buttonGroup, taskItem, index, flag, params);
}

bool HookModule(HMODULE module) {
    // taskbar.dll
    WindhawkUtils::SYMBOL_HOOK hooks[] = {
        {{L"protected: long __cdecl CTaskListWnd::_GetJumpViewParams(struct ITaskBtnGroup *,struct ITaskItem *,int,bool,struct Windows::Internal::Shell::JumpView::IJumpViewParams * *)const "},
         &GetJumpViewParams_Original,
         GetJumpViewParams_Hook},
        {{L"public: virtual int __cdecl CTaskBtnGroup::GetNumItems(void)"}, &GetNumItems},
        {{L"public: virtual struct ITaskItem * __cdecl CTaskBtnGroup::GetTaskItem(int)"}, &GetTaskItem},
        {{L"public: virtual struct HWND__ * __cdecl CWindowTaskItem::GetWindow(void)"}, &GetWindow},
        {{L"const CWindowTaskItem::`vftable'{for `ITaskItem'}"}, &g_windowTaskItemVtable},
    };
    return WindhawkUtils::HookSymbols(module, hooks, ARRAYSIZE(hooks));
}

}  // namespace taskbar

// ---------------------------------------------------------------------------
// Mod lifetime.
// ---------------------------------------------------------------------------
enum class Host { Other, Explorer, Menu };

Host HostOf(std::wstring_view path) {
    const size_t slash = path.find_last_of(L'\\');
    const std::wstring name(slash == path.npos ? path : path.substr(slash + 1));
    if (_wcsicmp(name.c_str(), L"explorer.exe") == 0) {
        return Host::Explorer;
    }
    return _wcsicmp(name.c_str(), L"ShellExperienceHost.exe") == 0 ? Host::Menu : Host::Other;
}

Host g_host = Host::Other;
// The hooked DLL. Holding it keeps the hooked code loaded.
HMODULE g_module = nullptr;

void LoadSettings() {
    app::g_minimizeWindows = Wh_GetIntSetting(L"minimizeWindows") != 0;
    app::g_resumeOnUnload = Wh_GetIntSetting(L"resumeOnUnload") != 0;
}

void ReleaseModule() {
    if (g_module) {
        FreeLibrary(std::exchange(g_module, nullptr));
    }
}

BOOL InitExplorer() {
    LoadSettings();
    g_module = LoadLibraryExW(L"taskbar.dll", nullptr, LOAD_LIBRARY_SEARCH_SYSTEM32);
    if (!g_module) {
        Wh_Log(L"taskbar.dll failed to load: %u", GetLastError());
        return FALSE;
    }
    if (!taskbar::HookModule(g_module)) {
        Wh_Log(L"This version of the taskbar is not supported");
        return FALSE;
    }
    taskbar::g_server.emplace();
    if (!taskbar::g_server->Start(app::Run)) {
        taskbar::g_server.reset();
        return FALSE;
    }
    return TRUE;
}

// Loaded here, where the menu would load it with the first right-click, so
// that finding the symbols does not delay that click.
BOOL InitMenu() {
    wchar_t path[MAX_PATH]{};
    const UINT length = GetWindowsDirectoryW(path, ARRAYSIZE(path));
    if (!length || length >= ARRAYSIZE(path)) {
        return FALSE;
    }
    g_module = LoadLibraryExW((std::wstring(path) + L"\\ShellExperiences\\JumpViewUI.dll").c_str(), nullptr,
                              LOAD_WITH_ALTERED_SEARCH_PATH);
    if (!g_module) {
        Wh_Log(L"JumpViewUI.dll failed to load: %u", GetLastError());
        return FALSE;
    }
    if (!menu::HookModule(g_module)) {
        Wh_Log(L"This version of the taskbar menu is not supported");
        return FALSE;
    }
    return TRUE;
}

BOOL Wh_ModInit() {
    wchar_t path[MAX_PATH]{};
    GetModuleFileNameW(nullptr, path, ARRAYSIZE(path));
    g_host = HostOf(path);
    const BOOL initialized = g_host == Host::Explorer ? InitExplorer()
                             : g_host == Host::Menu   ? InitMenu()
                                                      : FALSE;
    Wh_Log(L"%s in %s", initialized ? L"Started" : L"Did not start", path);
    if (!initialized) {
        ReleaseModule();  // Wh_ModUninit is not called after a failure.
    }
    return initialized;
}

void Wh_ModAfterInit() {
    if (g_host == Host::Menu) {
        // After the hooks are in place, so that no menu falls between the two.
        menu::OfferInOpenMenus();
    }
}

// The hooks still work here. New items stop first, then existing ones go.
void Wh_ModBeforeUninit() {
    if (g_host == Host::Menu) {
        menu::StopAndRemoveItems();
    } else if (g_host == Host::Explorer) {
        taskbar::g_server->Stop();  // Finishes the clicks already taken.
        app::ReleaseOwn();
    }
}

void Wh_ModUninit() {
    lifetime::Await(lifetime::g_calls);
    // A menu that was being filled can have made handlers since the last wait.
    lifetime::Await(lifetime::g_handlers);
    taskbar::g_server.reset();  // Until now a hook could still use it.
    ReleaseModule();
}

void Wh_ModSettingsChanged() {
    if (g_host == Host::Explorer) {
        LoadSettings();
    }
}

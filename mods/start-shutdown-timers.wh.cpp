// ==WindhawkMod==
// @id              start-shutdown-timers
// @name            Start Menu Shutdown Timers
// @description     Right-click the Windows 11 Start menu power button to schedule a shutdown.
// @author          DoubleCrunch
// @github          https://github.com/Double-Crunch
// @version         1.0
// @include         StartMenuExperienceHost.exe
// @include         windhawk.exe
// @compilerOptions -ladvapi32 -lcomctl32 -lole32 -loleaut32 -lruntimeobject -lshell32 -luserenv
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
Right-click the power button inside Start for the shutdown timers and Cancel
shutdown. Lock, Shut down, Restart, Restart into BIOS/UEFI, and Sign out
appear below the timers. Hide any of these power actions individually in
Settings, or hide them all with Hide original power options on right-click.

Configure the four timer slots independently in Settings, from 15 minutes to
8 hours in 15-minute steps. Selecting a timer, Shut down, or either restart
option replaces a pending shutdown. Shut down supports Fast Startup.
Restart into BIOS/UEFI asks for administrator approval through UAC, then
restarts into firmware settings on supported PCs.

The mod confirms the selected duration when it starts a countdown. It also
sends a reminder about 10 minutes before shutdown unless the reminder is
disabled in Settings. Cancel shutdown stops the countdown and confirms the
result. The countdown runs in a dedicated Windhawk process and continues
while Explorer restarts. A pending timer can resume if you re-enable the mod
during the same sign-in. If the timer is more than two minutes overdue,
the mod cancels it and shows a notification. Cancel the timer before disabling
the mod if you want to stop it immediately.

Windows may forcibly close apps when the timer expires, so save your work.

![Shutdown timer options in the Windows Start menu](https://i.imgur.com/Wp8wLDY.png)
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- Timer1Enabled: true
  $name: Enable timer 1
- Timer1Minutes: "15"
  $name: Timer 1 duration
  $options: &durations
    - "15": 15 mins
    - "30": 30 mins
    - "45": 45 mins
    - "60": 1H
    - "75": 1H 15 mins
    - "90": 1H 30 mins
    - "105": 1H 45 mins
    - "120": 2H
    - "135": 2H 15 mins
    - "150": 2H 30 mins
    - "165": 2H 45 mins
    - "180": 3H
    - "195": 3H 15 mins
    - "210": 3H 30 mins
    - "225": 3H 45 mins
    - "240": 4H
    - "255": 4H 15 mins
    - "270": 4H 30 mins
    - "285": 4H 45 mins
    - "300": 5H
    - "315": 5H 15 mins
    - "330": 5H 30 mins
    - "345": 5H 45 mins
    - "360": 6H
    - "375": 6H 15 mins
    - "390": 6H 30 mins
    - "405": 6H 45 mins
    - "420": 7H
    - "435": 7H 15 mins
    - "450": 7H 30 mins
    - "465": 7H 45 mins
    - "480": 8H
- Timer2Enabled: true
  $name: Enable timer 2
- Timer2Minutes: "30"
  $name: Timer 2 duration
  $options: *durations
- Timer3Enabled: true
  $name: Enable timer 3
- Timer3Minutes: "60"
  $name: Timer 3 duration
  $options: *durations
- Timer4Enabled: true
  $name: Enable timer 4
- Timer4Minutes: "120"
  $name: Timer 4 duration
  $options: *durations
- Disable10MinuteReminder: false
  $name: Disable 10-minute reminder notification
  $description: Turn off the reminder before shutdown. Timer confirmations still appear.
- HideOriginalPowerOptions: false
  $name: Hide original power options on right-click
  $description: Hide all five power actions below Cancel shutdown.
- HideLock: false
  $name: Hide Lock
- HideShutDown: false
  $name: Hide Shut down
- HideRestart: false
  $name: Hide Restart
- HideRestartIntoFirmware: false
  $name: Hide Restart into BIOS/UEFI
- HideSignOut: false
  $name: Hide Sign out
*/
// ==/WindhawkModSettings==

#include <sddl.h>
#include <shellapi.h>
#include <userenv.h>
#include <windhawk_utils.h>
#undef GetCurrentTime
#include <winrt/Windows.Foundation.Collections.h>
#include <winrt/Windows.UI.Input.h>
#include <winrt/Windows.UI.Xaml.Controls.h>
#include <winrt/Windows.UI.Xaml.Controls.Primitives.h>
#include <winrt/Windows.UI.Xaml.Input.h>
#include <winrt/Windows.UI.Xaml.Media.h>
#include <winrt/Windows.UI.Core.h>

#include <algorithm>
#include <array>
#include <atomic>
#include <cwchar>
#include <mutex>
#include <string>

namespace {
using namespace winrt::Windows::UI::Xaml;
using namespace winrt::Windows::UI::Xaml::Controls;

constexpr std::array kDefaultMinutes{15u, 30u, 60u, 120u};
constexpr unsigned kMinutesPerStep = 15;
constexpr unsigned kMaxTimerSteps = 32;
constexpr BYTE kCancelShutdown = 0;
constexpr BYTE kLock = kMaxTimerSteps + 1;
constexpr BYTE kShutDown = kLock + 1;
constexpr BYTE kRestart = kShutDown + 1;
constexpr BYTE kSignOut = kRestart + 1;
constexpr BYTE kRestartIntoFirmware = kSignOut + 1;

struct PowerMenuOption {
    PCWSTR label;
    BYTE command;
    PCWSTR hideSetting;
};

constexpr std::array kPowerMenuOptions{
    PowerMenuOption{L"Lock", kLock, L"HideLock"},
    PowerMenuOption{L"Shut down", kShutDown, L"HideShutDown"},
    PowerMenuOption{L"Restart", kRestart, L"HideRestart"},
    PowerMenuOption{L"Restart into BIOS/UEFI", kRestartIntoFirmware, L"HideRestartIntoFirmware"},
    PowerMenuOption{L"Sign out", kSignOut, L"HideSignOut"},
};

BYTE ReadTimerSteps(unsigned slot) {
    const auto value = WindhawkUtils::StringSetting::make(L"Timer%uMinutes", slot + 1);
    wchar_t* end = nullptr;
    const unsigned long minutes = std::wcstoul(value, &end, 10);
    const bool valid = end != value.get() && *end == L'\0' && minutes >= kMinutesPerStep &&
                       minutes <= kMaxTimerSteps * kMinutesPerStep &&
                       minutes % kMinutesPerStep == 0;
    return static_cast<BYTE>((valid ? minutes : kDefaultMinutes[slot]) / kMinutesPerStep);
}

std::wstring TimerLabel(BYTE steps) {
    const unsigned minutes = steps * kMinutesPerStep;
    const unsigned hours = minutes / 60;
    const unsigned remainder = minutes % 60;
    std::wstring label = L"Shutdown in ";
    if (hours) {
        label += std::to_wstring(hours) + L"H";
    }
    if (remainder) {
        if (hours) {
            label += L" ";
        }
        label += std::to_wstring(remainder) + L" mins";
    }
    return label;
}

constexpr wchar_t kStartPackage[] =
    L"Microsoft.Windows.StartMenuExperienceHost_cw5n1h2txyewy";

std::wstring PipeName() {
    DWORD session = 0;
    if (!ProcessIdToSessionId(GetCurrentProcessId(), &session)) {
        return {};
    }
    return L"\\\\.\\pipe\\Windhawk.StartShutdownTimers.v7." + std::to_wstring(session);
}

std::wstring SidString(PSID sid) {
    PWSTR value = nullptr;
    if (!ConvertSidToStringSidW(sid, &value)) {
        return {};
    }
    std::wstring result(value);
    LocalFree(value);
    return result;
}

winrt::handle CreateShutdownPipe() {
    const auto name = PipeName();
    if (name.empty()) {
        return {};
    }

    PSID packageSid = nullptr;
    if (FAILED(DeriveAppContainerSidFromAppContainerName(kStartPackage,
                                                         &packageSid))) {
        return {};
    }
    auto package = SidString(packageSid);
    FreeSid(packageSid);

    winrt::handle token;
    alignas(TOKEN_USER) BYTE tokenUser[sizeof(TOKEN_USER) + SECURITY_MAX_SID_SIZE];
    DWORD size;
    if (!OpenProcessToken(GetCurrentProcess(), TOKEN_QUERY, token.put()) ||
        !GetTokenInformation(token.get(), TokenUser, tokenUser,
                             sizeof(tokenUser), &size)) {
        return {};
    }
    auto user = SidString(reinterpret_cast<TOKEN_USER*>(tokenUser)->User.Sid);
    if (user.empty() || package.empty()) {
        return {};
    }

    // The Start package can send a choice and read its result.
    const std::wstring sddl = L"D:P(A;;GA;;;" + user + L")(A;;0x100003;;;" +
                              package + L")S:(ML;;NW;;;LW)";
    PSECURITY_DESCRIPTOR descriptor = nullptr;
    if (!ConvertStringSecurityDescriptorToSecurityDescriptorW(
            sddl.c_str(), SDDL_REVISION_1, &descriptor, nullptr)) {
        return {};
    }
    SECURITY_ATTRIBUTES attributes{sizeof(attributes), descriptor, FALSE};
    HANDLE pipe = CreateNamedPipeW(
        name.c_str(), PIPE_ACCESS_DUPLEX | FILE_FLAG_OVERLAPPED | FILE_FLAG_FIRST_PIPE_INSTANCE,
        PIPE_TYPE_MESSAGE | PIPE_READMODE_MESSAGE | PIPE_REJECT_REMOTE_CLIENTS,
        1, sizeof(DWORD), 32, 0, &attributes);
    LocalFree(descriptor);
    return winrt::handle{pipe == INVALID_HANDLE_VALUE ? nullptr : pipe};
}

bool IsStartMenuClient(HANDLE pipe) {
    ULONG pid = 0;
    if (!GetNamedPipeClientProcessId(pipe, &pid)) {
        return false;
    }
    winrt::handle process{OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION, FALSE, pid)};
    wchar_t image[MAX_PATH];
    DWORD size = ARRAYSIZE(image);
    wchar_t windows[MAX_PATH];
    const UINT length = GetWindowsDirectoryW(windows, ARRAYSIZE(windows));
    if (!process || !QueryFullProcessImageNameW(process.get(), 0, image, &size) ||
        !length || length >= ARRAYSIZE(windows)) {
        return false;
    }
    const auto expected = std::wstring(windows) + L"\\SystemApps\\" +
                          kStartPackage + L"\\StartMenuExperienceHost.exe";
    return _wcsicmp(image, expected.c_str()) == 0;
}

winrt::handle g_stop;
winrt::handle g_pipe;
winrt::handle g_worker;
winrt::handle g_firmwareWorker;
constexpr DWORD kCommandTimeout = 5000;
constexpr DWORD kTransferTimeout = 1500;
constexpr DWORD kReplyTimeout = 3 * kCommandTimeout + 2000;
constexpr DWORD kFirmwareReplyTimeout = 5 * 60 * 1000;

ULONGLONG SystemFileTime() {
    FILETIME time{};
    GetSystemTimeAsFileTime(&time);
    ULARGE_INTEGER value{};
    value.LowPart = time.dwLowDateTime;
    value.HighPart = time.dwHighDateTime;
    return value.QuadPart;
}

DWORD MillisecondsUntil(ULONGLONG deadline) {
    const ULONGLONG now = GetTickCount64();
    return deadline <= now ? 0 : static_cast<DWORD>(
        (std::min)(deadline - now, ULONGLONG{INFINITE - 1}));
}

DWORD WaitForWorkerEvent(HANDLE event, DWORD timeout, HANDLE timer = nullptr) {
    HANDLE events[]{g_stop.get(), event, timer};
    const DWORD count = timer ? ARRAYSIZE(events) : 2;
    const ULONGLONG deadline = GetTickCount64() + timeout;
    for (;;) {
        const DWORD remaining = timeout == INFINITE ? INFINITE : MillisecondsUntil(deadline);
        const DWORD wait = MsgWaitForMultipleObjectsEx(
            count, events, remaining, QS_ALLINPUT, MWMO_INPUTAVAILABLE);
        if (wait != WAIT_OBJECT_0 + count) {
            return wait;
        }

        MSG message{};
        for (unsigned i = 0; i < 32 && PeekMessageW(&message, nullptr, 0, 0, PM_REMOVE); ++i) {
            if (message.message == WM_QUIT) {
                SetEvent(g_stop.get());
                return WAIT_OBJECT_0;
            }
            TranslateMessage(&message);
            DispatchMessageW(&message);
        }
        if (timeout != INFINITE && MillisecondsUntil(deadline) == 0) {
            return WAIT_TIMEOUT;
        }
    }
}

DWORD RunShutdownCommand(const std::wstring& args, bool elevate = false) {
    wchar_t system[MAX_PATH];
    const UINT length = GetSystemDirectoryW(system, ARRAYSIZE(system));
    if (!length) {
        return GetLastError();
    }
    if (length >= ARRAYSIZE(system)) {
        return ERROR_INSUFFICIENT_BUFFER;
    }
    const std::wstring executable = std::wstring(system) + L"\\shutdown.exe";
    winrt::handle process;
    if (elevate) {
        SHELLEXECUTEINFOW info{sizeof(info)};
        info.fMask = SEE_MASK_NOCLOSEPROCESS | SEE_MASK_NOASYNC | SEE_MASK_FLAG_NO_UI;
        info.lpVerb = L"runas";
        info.lpFile = executable.c_str();
        info.lpParameters = args.c_str();
        info.nShow = SW_HIDE;
        if (!ShellExecuteExW(&info)) {
            return GetLastError();
        }
        process.attach(info.hProcess);
        if (!process) {
            return ERROR_INVALID_HANDLE;
        }
    } else {
        std::wstring command = L"shutdown.exe " + args;
        STARTUPINFOW startup{sizeof(startup)};
        PROCESS_INFORMATION info{};
        if (!CreateProcessW(executable.c_str(), command.data(), nullptr, nullptr,
                            FALSE, CREATE_NO_WINDOW, nullptr, nullptr, &startup, &info)) {
            return GetLastError();
        }
        CloseHandle(info.hThread);
        process.attach(info.hProcess);
    }

    switch (WaitForWorkerEvent(process.get(), kCommandTimeout)) {
        case WAIT_OBJECT_0:
            return ERROR_OPERATION_ABORTED;
        case WAIT_OBJECT_0 + 1: {
            DWORD exitCode = 0;
            return GetExitCodeProcess(process.get(), &exitCode) ? exitCode : GetLastError();
        }
        case WAIT_TIMEOUT:
            return ERROR_TIMEOUT;
        default:
            return GetLastError();
    }
}

DWORD RunReplacingPendingShutdown(const std::wstring& args, bool elevate = false) {
    const DWORD result = RunShutdownCommand(args, elevate);
    if (result != ERROR_SHUTDOWN_IS_SCHEDULED) {
        return result;
    }

    const DWORD cancelResult = RunShutdownCommand(L"/a");
    if (cancelResult == ERROR_SUCCESS || cancelResult == ERROR_NO_SHUTDOWN_IN_PROGRESS) {
        return RunShutdownCommand(args, elevate);
    }
    return cancelResult;
}

constexpr ULONGLONG kMinuteMs = 60000;
constexpr ULONGLONG kReminderMs = 10 * kMinuteMs;
constexpr ULONGLONG kReminderRetryMs = 5000;
constexpr ULONGLONG kReminderSent = 1;
constexpr ULONGLONG kOverdueGraceMs = 2 * kMinuteMs;
constexpr ULONGLONG kFileTimePerMs = 10000;
constexpr ULONGLONG kBootTolerance = 2 * kMinuteMs * kFileTimePerMs;
constexpr DWORD kIdleCountdownCheckMs = 60000;

struct Countdown {
    ULONGLONG deadline;
    // Zero before the first attempt, one after acceptance, or the next retry tick.
    ULONGLONG reminder;
};

struct CountdownContext {
    std::wstring valueName;
    LUID logon{};
};

const CountdownContext& GetCountdownContext() {
    static const auto context = [] {
        CountdownContext result;
        DWORD session = 0;
        winrt::handle token;
        TOKEN_STATISTICS statistics{};
        alignas(TOKEN_USER) BYTE user[sizeof(TOKEN_USER) + SECURITY_MAX_SID_SIZE];
        DWORD size = 0;
        if (!ProcessIdToSessionId(GetCurrentProcessId(), &session) ||
            !OpenProcessToken(GetCurrentProcess(), TOKEN_QUERY, token.put()) ||
            !GetTokenInformation(token.get(), TokenStatistics, &statistics,
                                 sizeof(statistics), &size) ||
            !GetTokenInformation(token.get(), TokenUser, user, sizeof(user), &size)) {
            return result;
        }

        const auto sid = SidString(reinterpret_cast<const TOKEN_USER*>(user)->User.Sid);
        if (!sid.empty()) {
            result.valueName = L"Countdown_" + sid + L"_" + std::to_wstring(session);
            result.logon = statistics.AuthenticationId;
        }
        return result;
    }();
    return context;
}

struct StoredCountdown {
    ULONGLONG bootTime;
    LUID logon;
    Countdown timer;
};

ULONGLONG EstimateBootTime() {
    const ULONGLONG uptime = GetTickCount64() * kFileTimePerMs;
    const ULONGLONG now = SystemFileTime();
    return now >= uptime ? now - uptime : 0;
}

bool MatchesCountdownContext(const StoredCountdown& saved, LUID logon, ULONGLONG bootTime) {
    const ULONGLONG difference = saved.bootTime > bootTime ? saved.bootTime - bootTime
                                                          : bootTime - saved.bootTime;
    return bootTime != 0 && saved.bootTime != 0 && difference <= kBootTolerance &&
           saved.logon.LowPart == logon.LowPart && saved.logon.HighPart == logon.HighPart;
}

DWORD ReadCountdown(Countdown& countdown) {
    countdown = {};
    const auto& context = GetCountdownContext();
    if (context.valueName.empty()) {
        return ERROR_INVALID_NAME;
    }

    StoredCountdown saved{};
    if (Wh_GetBinaryValue(context.valueName.c_str(), &saved, sizeof(saved)) == sizeof(saved) &&
        MatchesCountdownContext(saved, context.logon, EstimateBootTime())) {
        countdown = saved.timer;
    }
    return ERROR_SUCCESS;
}

DWORD WriteCountdown(const Countdown& countdown) {
    const auto& context = GetCountdownContext();
    if (context.valueName.empty()) {
        return ERROR_INVALID_NAME;
    }
    const ULONGLONG bootTime = EstimateBootTime();
    if (!bootTime) {
        return ERROR_INVALID_DATA;
    }
    const StoredCountdown saved{bootTime, context.logon, countdown};
    return Wh_SetBinaryValue(context.valueName.c_str(), &saved, sizeof(saved))
               ? ERROR_SUCCESS : ERROR_WRITE_FAULT;
}

DWORD CancelNativeShutdown(bool* cancelled = nullptr) {
    const DWORD result = RunShutdownCommand(L"/a");
    if (cancelled) {
        *cancelled = result == ERROR_SUCCESS;
    }
    return result == ERROR_NO_SHUTDOWN_IN_PROGRESS ? ERROR_SUCCESS : result;
}

DWORD RunImmediateShutdownOrRestart(PCWSTR args) {
    const DWORD result = RunReplacingPendingShutdown(args);
    if (result == ERROR_SUCCESS) {
        WriteCountdown({});
    }
    return result;
}

DWORD RunPowerAction(BYTE choice, ULONGLONG& scheduledDeadline, bool& cancelled) {
    switch (choice) {
        case kLock:
            return LockWorkStation() ? ERROR_SUCCESS : GetLastError();
        case kShutDown:
            return RunImmediateShutdownOrRestart(L"/s /hybrid /t 0");
        case kRestart:
            return RunImmediateShutdownOrRestart(L"/r /t 0");
        case kRestartIntoFirmware:
            // The listener waits for firmware approval while servicing the countdown.
            return ERROR_INVALID_PARAMETER;
        case kSignOut:
            return RunShutdownCommand(L"/l");
        case kCancelShutdown: {
            Countdown timer{};
            const bool hadTimer = ReadCountdown(timer) == ERROR_SUCCESS && timer.deadline != 0;
            const DWORD result = WriteCountdown({});
            if (result != ERROR_SUCCESS) {
                return result;
            }
            const DWORD status = CancelNativeShutdown(&cancelled);
            cancelled = cancelled || hadTimer;
            return status;
        }
        default: {
            const DWORD result = CancelNativeShutdown();
            if (result != ERROR_SUCCESS) {
                return result;
            }
            const ULONGLONG duration = choice * kMinutesPerStep * kMinuteMs;
            const ULONGLONG deadline = GetTickCount64() + duration;
            const DWORD saved = WriteCountdown({deadline, 0});
            if (saved == ERROR_SUCCESS) {
                scheduledDeadline = deadline;
            }
            return saved;
        }
    }
}

struct CountdownNotice {
    HWND window{};
    ULONGLONG deadline{};
    ULONGLONG removeAt{};

    void Close() {
        if (window) {
            NOTIFYICONDATAW icon{sizeof(icon)};
            icon.hWnd = window;
            icon.uID = 1;
            Shell_NotifyIconW(NIM_DELETE, &icon);
            DestroyWindow(window);
            window = nullptr;
        }
    }

    ~CountdownNotice() {
        Close();
    }

    bool Show(ULONGLONG timerDeadline, ULONGLONG minutes, PCWSTR title) {
        wchar_t text[128];
        std::swprintf(text, ARRAYSIZE(text),
                      L"Your computer will shut down in %llu minute%ls.",
                      static_cast<unsigned long long>(minutes), minutes == 1 ? L"" : L"s");
        return Show(timerDeadline, title, text);
    }

    bool Show(ULONGLONG timerDeadline, PCWSTR title, PCWSTR text) {
        Close();
        window = CreateWindowExW(0, L"STATIC", L"", 0, 0, 0, 0, 0, HWND_MESSAGE,
                                 nullptr, GetModuleHandleW(nullptr), nullptr);
        if (!window) {
            Wh_Log(L"Creating the shutdown notification window failed: %lu", GetLastError());
            return false;
        }
        NOTIFYICONDATAW icon{sizeof(icon)};
        icon.hWnd = window;
        icon.uID = 1;
        icon.uFlags = NIF_ICON | NIF_TIP;
        icon.hIcon = LoadIconW(nullptr, IDI_INFORMATION);
        wcscpy_s(icon.szTip, ARRAYSIZE(icon.szTip), L"Start Menu Shutdown Timers");
        if (!Shell_NotifyIconW(NIM_ADD, &icon)) {
            Wh_Log(L"Adding the shutdown notification icon failed");
            Close();
            return false;
        }
        icon.uFlags = NIF_INFO | NIF_REALTIME;
        icon.dwInfoFlags = NIIF_INFO;
        wcscpy_s(icon.szInfoTitle, ARRAYSIZE(icon.szInfoTitle), title);
        wcscpy_s(icon.szInfo, ARRAYSIZE(icon.szInfo), text);
        if (!Shell_NotifyIconW(NIM_MODIFY, &icon)) {
            Wh_Log(L"Showing the shutdown notification failed");
            Close();
            return false;
        }
        deadline = timerDeadline;
        removeAt = GetTickCount64() + 30000;
        return true;
    }
};

DWORD ProcessCountdown(CountdownNotice& notice, ULONGLONG& next) {
    Countdown timer{};
    const DWORD read = ReadCountdown(timer);
    const ULONGLONG now = GetTickCount64();
    if (notice.window && (now >= notice.removeAt || timer.deadline != notice.deadline)) {
        notice.Close();
    }
    if (read != ERROR_SUCCESS || timer.deadline == 0) {
        return read;
    }

    if (now >= timer.deadline) {
        const DWORD cleared = WriteCountdown({});
        if (cleared != ERROR_SUCCESS) {
            return cleared;
        }
        if (now - timer.deadline > kOverdueGraceMs) {
            notice.Show(0, L"Shutdown timer expired",
                        L"The shutdown deadline was missed, so the timer was cancelled.");
            return ERROR_SUCCESS;
        }

        const DWORD result = RunReplacingPendingShutdown(L"/s /f /t 0");
        if (result != ERROR_SUCCESS && result != ERROR_OPERATION_ABORTED) {
            Wh_Log(L"Scheduled shutdown failed. Windows error %lu", result);
        }
        return result;
    }

    next = (std::min)(next, timer.deadline);
    if (timer.reminder == kReminderSent || Wh_GetIntSetting(L"Disable10MinuteReminder")) {
        return ERROR_SUCCESS;
    }

    const ULONGLONG reminderAt = timer.deadline > kReminderMs
                                    ? timer.deadline - kReminderMs : 0;
    const ULONGLONG due = (std::max)(reminderAt, timer.reminder);
    if (now < due) {
        next = (std::min)(next, due);
        return ERROR_SUCCESS;
    }

    timer.reminder = now + kReminderRetryMs;
    const auto minutes = (timer.deadline - now + kMinuteMs - 1) / kMinuteMs;
    if (WriteCountdown(timer) == ERROR_SUCCESS &&
        notice.Show(timer.deadline, minutes, L"Scheduled shutdown")) {
        timer.reminder = kReminderSent;
        WriteCountdown(timer);
    } else {
        next = (std::min)(next, timer.reminder);
    }
    return ERROR_SUCCESS;
}

DWORD CheckCountdown(CountdownNotice& notice) {
    ULONGLONG next = GetTickCount64() + kIdleCountdownCheckMs;
    DWORD status = ERROR_GEN_FAILURE;
    try {
        status = ProcessCountdown(notice, next);
    } catch (...) {
        // Leave the stored timer available for the next check.
    }
    if (status != ERROR_SUCCESS && status != ERROR_OPERATION_ABORTED) {
        Wh_Log(L"Could not update the shutdown countdown. Windows error %lu", status);
    }
    if (notice.window) {
        next = (std::min)(next, notice.removeAt);
    }
    return MillisecondsUntil(next);
}

DWORD WaitForCountdownEvent(HANDLE event, CountdownNotice& notice, HANDLE wakeTimer) {
    for (;;) {
        if (WaitForSingleObject(g_stop.get(), 0) == WAIT_OBJECT_0) {
            return WAIT_OBJECT_0;
        }
        const DWORD eventStatus = WaitForSingleObject(event, 0);
        if (eventStatus == WAIT_OBJECT_0) {
            return WAIT_OBJECT_0 + 1;
        }
        if (eventStatus == WAIT_FAILED) {
            return WAIT_FAILED;
        }

        const DWORD delay = CheckCountdown(notice);
        // An absolute timer expires across sleep without waking the PC.
        LARGE_INTEGER due{};
        due.QuadPart = SystemFileTime() + ULONGLONG{delay} * kFileTimePerMs;
        const bool armed = wakeTimer && SetWaitableTimer(wakeTimer, &due, 0, nullptr, nullptr, FALSE);
        const DWORD wait = WaitForWorkerEvent(event, armed ? INFINITE : delay,
                                              armed ? wakeTimer : nullptr);
        const DWORD waitError = wait == WAIT_FAILED ? GetLastError() : ERROR_SUCCESS;
        if (armed) {
            CancelWaitableTimer(wakeTimer);
        }
        if (wait == WAIT_FAILED) {
            SetLastError(waitError);
        }
        if (wait != WAIT_TIMEOUT && wait != WAIT_OBJECT_0 + 2) {
            return wait;
        }
    }
}

DWORD WINAPI RunFirmwareRestart(void*) {
    const HRESULT initialized = CoInitializeEx(nullptr, COINIT_APARTMENTTHREADED |
                                                       COINIT_DISABLE_OLE1DDE);
    if (FAILED(initialized)) {
        return HRESULT_FACILITY(initialized) == FACILITY_WIN32
                   ? HRESULT_CODE(initialized) : ERROR_GEN_FAILURE;
    }

    DWORD result = ERROR_GEN_FAILURE;
    try {
        if (WaitForSingleObject(g_stop.get(), 0) == WAIT_TIMEOUT) {
            result = RunReplacingPendingShutdown(L"/r /fw /t 0", true);
        } else {
            result = ERROR_OPERATION_ABORTED;
        }
    } catch (...) {
        Wh_Log(L"Could not launch the firmware restart");
    }
    CoUninitialize();
    return result;
}

DWORD RequestFirmwareRestart(CountdownNotice& notice, HANDLE wakeTimer) {
    if (g_firmwareWorker) {
        if (WaitForSingleObject(g_firmwareWorker.get(), 0) != WAIT_OBJECT_0) {
            return ERROR_BUSY;
        }
        g_firmwareWorker.close();
    }

    g_firmwareWorker.attach(CreateThread(nullptr, 0, RunFirmwareRestart, nullptr, 0, nullptr));
    if (!g_firmwareWorker) {
        return GetLastError();
    }

    const DWORD wait = WaitForCountdownEvent(g_firmwareWorker.get(), notice, wakeTimer);
    if (wait != WAIT_OBJECT_0 + 1) {
        return wait == WAIT_FAILED ? GetLastError() : ERROR_OPERATION_ABORTED;
    }

    DWORD result = ERROR_GEN_FAILURE;
    if (!GetExitCodeThread(g_firmwareWorker.get(), &result)) {
        result = GetLastError();
    }
    g_firmwareWorker.close();
    if (result == ERROR_SUCCESS) {
        WriteCountdown({});
    }
    return result;
}

DWORD FinishPipeOperation(HANDLE pipe, OVERLAPPED& operation, DWORD& bytes, DWORD timeout,
                          CountdownNotice* notice = nullptr, HANDLE wakeTimer = nullptr) {
    const DWORD wait = notice ? WaitForCountdownEvent(operation.hEvent, *notice, wakeTimer)
                              : WaitForWorkerEvent(operation.hEvent, timeout);

    if (wait == WAIT_OBJECT_0 + 1) {
        return GetOverlappedResult(pipe, &operation, &bytes, FALSE) ? ERROR_SUCCESS : GetLastError();
    }

    const DWORD result = wait == WAIT_TIMEOUT ? ERROR_TIMEOUT :
                         wait == WAIT_FAILED ? GetLastError() : ERROR_OPERATION_ABORTED;
    // Drain canceled I/O before the OVERLAPPED structure goes out of scope.
    CancelIoEx(pipe, &operation);
    GetOverlappedResult(pipe, &operation, &bytes, TRUE);
    return result;
}

template <typename Transfer>
DWORD TransferPipeData(Transfer transfer, HANDLE pipe, HANDLE ready, void* buffer,
                       DWORD size, DWORD timeout) {
    ResetEvent(ready);
    OVERLAPPED operation{};
    operation.hEvent = ready;
    DWORD bytes = 0;

    if (!transfer(pipe, buffer, size, nullptr, &operation)) {
        const DWORD error = GetLastError();
        if (error != ERROR_IO_PENDING) {
            return error;
        }
        const DWORD result = FinishPipeOperation(pipe, operation, bytes, timeout);
        if (result != ERROR_SUCCESS) {
            return result;
        }
    } else if (!GetOverlappedResult(pipe, &operation, &bytes, FALSE)) {
        return GetLastError();
    }
    return bytes == size ? ERROR_SUCCESS : ERROR_BAD_LENGTH;
}

DWORD WINAPI ListenForShutdown(void*) {
    winrt::handle ready{CreateEventW(nullptr, TRUE, FALSE, nullptr)};
    if (!ready) {
        return 1;
    }

    CountdownNotice notice;
    winrt::handle wakeTimer{CreateWaitableTimerW(nullptr, FALSE, nullptr)};
    const HANDLE pipe = g_pipe.get();
    while (WaitForSingleObject(g_stop.get(), 0) == WAIT_TIMEOUT) {
        CheckCountdown(notice);
        ResetEvent(ready.get());
        OVERLAPPED connect{};
        connect.hEvent = ready.get();
        DWORD bytes = 0;

        if (!ConnectNamedPipe(pipe, &connect)) {
            const DWORD error = GetLastError();
            if (error != ERROR_PIPE_CONNECTED &&
                (error != ERROR_IO_PENDING ||
                 FinishPipeOperation(pipe, connect, bytes, INFINITE, &notice,
                                     wakeTimer.get()) != ERROR_SUCCESS)) {
                break;
            }
        }

        BYTE choice = 0;
        if (IsStartMenuClient(pipe) &&
            TransferPipeData(ReadFile, pipe, ready.get(), &choice, sizeof(choice),
                             kTransferTimeout) == ERROR_SUCCESS &&
            choice <= kRestartIntoFirmware) {
            DWORD result = ERROR_GEN_FAILURE;
            try {
                ULONGLONG scheduledDeadline = 0;
                bool cancelled = false;
                result = choice == kRestartIntoFirmware
                             ? RequestFirmwareRestart(notice, wakeTimer.get())
                             : RunPowerAction(choice, scheduledDeadline, cancelled);
                if (scheduledDeadline) {
                    notice.Show(scheduledDeadline, choice * kMinutesPerStep,
                                L"Shutdown timer set");
                } else if (choice == kCancelShutdown && result == ERROR_SUCCESS) {
                    if (cancelled) {
                        notice.Show(0, L"Shutdown cancelled", L"Your computer will stay on.");
                    } else {
                        notice.Show(0, L"Shutdown timers", L"No shutdown was scheduled.");
                    }
                }
            } catch (...) {
                Wh_Log(L"Could not handle the power request");
            }
            if (result != ERROR_SUCCESS && result != ERROR_OPERATION_ABORTED &&
                result != ERROR_CANCELLED) {
                Wh_Log(L"Power request failed. Windows error %lu", result);
            }
            if (TransferPipeData(WriteFile, pipe, ready.get(), &result, sizeof(result),
                                 kTransferTimeout) == ERROR_SUCCESS) {
                // DisconnectNamedPipe discards unread data. Give the client time to
                // read the reply and close its end before disconnecting.
                TransferPipeData(ReadFile, pipe, ready.get(), &choice, sizeof(choice),
                                 kTransferTimeout);
            }
        }
        DisconnectNamedPipe(pipe);
    }
    return 0;
}

DWORD RequestShutdown(BYTE choice) {
    const auto name = PipeName();
    if (name.empty()) {
        return ERROR_INVALID_NAME;
    }

    const auto openPipe = [&name] {
        return CreateFileW(name.c_str(), FILE_READ_DATA | FILE_WRITE_DATA | SYNCHRONIZE,
                           0, nullptr, OPEN_EXISTING,
                           FILE_FLAG_OVERLAPPED | SECURITY_SQOS_PRESENT |
                               SECURITY_IDENTIFICATION, nullptr);
    };

    HANDLE handle = openPipe();
    if (handle == INVALID_HANDLE_VALUE && GetLastError() == ERROR_PIPE_BUSY &&
        WaitNamedPipeW(name.c_str(), 150)) {
        handle = openPipe();
    }
    if (handle == INVALID_HANDLE_VALUE) {
        return GetLastError();
    }

    winrt::handle pipe{handle};
    winrt::handle ready{CreateEventW(nullptr, TRUE, FALSE, nullptr)};
    if (!ready) {
        return GetLastError();
    }

    const DWORD write = TransferPipeData(WriteFile, pipe.get(), ready.get(), &choice,
                                         sizeof(choice), kTransferTimeout);
    if (write != ERROR_SUCCESS) {
        return write;
    }

    DWORD result = ERROR_SUCCESS;
    const DWORD timeout = choice == kRestartIntoFirmware ? kFirmwareReplyTimeout : kReplyTimeout;
    const DWORD read = TransferPipeData(ReadFile, pipe.get(), ready.get(), &result,
                                        sizeof(result), timeout);
    return read == ERROR_SUCCESS ? result : read;
}

std::atomic<bool> g_unloading{false};
std::atomic<HWND> g_coreWindow;

using winrt::Windows::Foundation::IInspectable;
using winrt::Windows::Foundation::Collections::IVectorView;
using winrt::Windows::UI::Core::CoreWindow;
using winrt::Windows::UI::Core::CoreWindowActivationState;
using winrt::Windows::UI::Input::PointerUpdateKind;
constexpr UINT_PTR kRefreshTimer = 0x5A71;
constexpr UINT kRefreshInterval = 250;
constexpr unsigned kMaxRefreshAttempts = 12;
enum class StartWindowCommand : WPARAM { Refresh, StopRefresh, ShowTimers, ShowRequestError, Detach };
UINT g_startWindowMessage;
unsigned g_refreshAttempts;
bool g_refreshActive;

// Released on the Start UI thread during detach. Process exit can skip detach.
winrt::weak_ref<FrameworkElement> g_button;
[[clang::no_destroy]] MenuFlyout g_flyout{nullptr};
[[clang::no_destroy]] Flyout g_requestError{nullptr};
[[clang::no_destroy]] IInspectable g_previousContext{nullptr};
[[clang::no_destroy]] IInspectable g_previousRightTap{nullptr};
IInspectable g_pointerPressed{nullptr};
IInspectable g_pointerReleased{nullptr};
[[clang::no_destroy]] UIElement::ContextRequested_revoker g_contextRequested;
[[clang::no_destroy]] std::array<MenuFlyoutItem::Click_revoker,
                                 kDefaultMinutes.size() + 1 + kPowerMenuOptions.size()> g_clicks;
[[clang::no_destroy]] IVectorView<Primitives::Popup> g_popupsBeforeClick{nullptr};
[[clang::no_destroy]] CoreWindow g_observedWindow{nullptr};
winrt::event_token g_visibilityChanged;
winrt::event_token g_activated;
thread_local ULONGLONG g_replaceMenuUntil;
thread_local bool g_rightPressed;
bool g_showQueued;
bool g_flyoutHooksInstalled;

std::mutex g_requestMutex;

bool PostStartWindowCommand(HWND hwnd, StartWindowCommand command, LPARAM data = 0) {
    return PostMessageW(hwnd, g_startWindowMessage, static_cast<WPARAM>(command), data) != FALSE;
}

void ReportPowerRequestError(DWORD error) {
    if (g_unloading.load()) {
        return;
    }
    Wh_Log(L"Could not complete the power request. Windows error %lu", error);
    if (const HWND hwnd = g_coreWindow.load()) {
        PostStartWindowCommand(hwnd, StartWindowCommand::ShowRequestError, error);
    }
}

DWORD WINAPI RequestPowerOnWorker(void* argument) {
    const BYTE choice = static_cast<BYTE>(reinterpret_cast<UINT_PTR>(argument));
    DWORD result = ERROR_GEN_FAILURE;
    try {
        result = RequestShutdown(choice);
    } catch (...) {
        Wh_Log(L"Could not send the power request");
    }
    if (result != ERROR_SUCCESS &&
        !(choice == kRestartIntoFirmware && result == ERROR_CANCELLED)) {
        ReportPowerRequestError(result);
    }
    return 0;
}

DWORD QueuePowerRequest(BYTE choice) {
    const std::lock_guard guard(g_requestMutex);
    if (g_unloading.load()) {
        return ERROR_OPERATION_ABORTED;
    }
    if (g_worker && WaitForSingleObject(g_worker.get(), 0) != WAIT_OBJECT_0) {
        return ERROR_BUSY;
    }
    g_worker.close();
    g_worker.attach(CreateThread(nullptr, 0, RequestPowerOnWorker,
        reinterpret_cast<void*>(static_cast<UINT_PTR>(choice)), 0, nullptr));
    return g_worker ? ERROR_SUCCESS : GetLastError();
}

bool IsReplacingPowerMenu() {
    return g_replaceMenuUntil &&
           (GetTickCount64() <= g_replaceMenuUntil ||
            (g_rightPressed && GetKeyState(VK_RBUTTON) < 0));
}

DependencyObject PowerOptionsOwner(DependencyObject element) {
    for (; element; element = Media::VisualTreeHelper::GetParent(element)) {
        if (winrt::get_class_name(element) == L"StartDocked.PowerOptionsView") {
            return element;
        }
    }
    return nullptr;
}

bool SuppressNativePowerFlyout(void* flyoutAbi, void* targetAbi) {
    if (!IsReplacingPowerMenu() || g_unloading.load() || !targetAbi) {
        return false;
    }
    try {
        const auto button = g_button.get();
        if (!button || !g_flyout) {
            return false;
        }

        IInspectable flyout{nullptr};
        IInspectable target{nullptr};
        winrt::copy_from_abi(flyout, flyoutAbi);
        winrt::copy_from_abi(target, targetAbi);
        if (flyout.try_as<MenuFlyout>() == g_flyout ||
            (g_requestError && flyout.try_as<Flyout>() == g_requestError)) {
            return false;
        }
        const auto element = target.try_as<DependencyObject>();
        if (!element) {
            return false;
        }
        bool isPowerAnchor = false;
        for (DependencyObject ancestor = button; ancestor;
             ancestor = Media::VisualTreeHelper::GetParent(ancestor)) {
            if (element == ancestor) {
                isPowerAnchor = true;
                break;
            }
        }
        const auto owner = PowerOptionsOwner(button);
        if (isPowerAnchor || (owner && PowerOptionsOwner(element) == owner)) {
            Wh_Log(L"Suppressed the standard power menu for a right-click");
            return true;
        }
    } catch (...) {
        Wh_Log(L"Could not identify the native power flyout: 0x%08X",
               static_cast<unsigned>(winrt::to_hresult()));
    }
    return false;
}

template <typename... Options>
using FlyoutShowAt = HRESULT(WINAPI*)(void*, void*, Options...);

template <int Kind, typename... Options>
FlyoutShowAt<Options...> g_originalShowAt;

template <int Kind, typename... Options>
HRESULT WINAPI FlyoutShowAtHook(void* flyout, void* target, Options... options) {
    if (SuppressNativePowerFlyout(flyout, target)) {
        return S_OK;
    }
    return g_originalShowAt<Kind, Options...>(flyout, target, options...);
}

void InstallFlyoutHooks(const MenuFlyout& menu) {
    if (g_flyoutHooksInstalled) {
        return;
    }
    g_flyoutHooksInstalled = true;
    const Flyout panel;
    const auto showAddress = [](const auto& flyout) {
        const auto base = flyout.template as<Primitives::IFlyoutBase>();
        // ShowAt follows the eight members after the six IInspectable slots.
        return (*reinterpret_cast<void***>(winrt::get_abi(base)))[14];
    };
    const auto showWithOptionsAddress = [](const auto& flyout) {
        const auto base = flyout.template as<Primitives::IFlyoutBase5>();
        // ShowAt with options follows six other IFlyoutBase5 members.
        return (*reinterpret_cast<void***>(winrt::get_abi(base)))[12];
    };

    void* menuShow = showAddress(menu);
    void* menuOptions = showWithOptionsAddress(menu);
    void* panelShow = showAddress(panel);
    void* panelOptions = showWithOptionsAddress(panel);
    if (menuShow == menuOptions || menuShow == panelOptions ||
        panelShow == menuOptions || panelShow == panelOptions) {
        Wh_Log(L"Native flyout hooks skipped because the method addresses overlap");
        return;
    }

    bool hooked = WindhawkUtils::SetFunctionHook(
        reinterpret_cast<FlyoutShowAt<>>(menuShow),
        FlyoutShowAtHook<0>, &g_originalShowAt<0>);
    hooked |= WindhawkUtils::SetFunctionHook(
        reinterpret_cast<FlyoutShowAt<void*>>(menuOptions),
        FlyoutShowAtHook<0, void*>, &g_originalShowAt<0, void*>);
    if (panelShow != menuShow) {
        hooked |= WindhawkUtils::SetFunctionHook(
            reinterpret_cast<FlyoutShowAt<>>(panelShow),
            FlyoutShowAtHook<1>, &g_originalShowAt<1>);
    }
    if (panelOptions != menuOptions) {
        hooked |= WindhawkUtils::SetFunctionHook(
            reinterpret_cast<FlyoutShowAt<void*>>(panelOptions),
            FlyoutShowAtHook<1, void*>, &g_originalShowAt<1, void*>);
    }
    const bool applied = hooked && Wh_ApplyHookOperations();
    Wh_Log(L"Native power flyout hooks active: %d", applied);
}

bool IsUsablePowerButton(const FrameworkElement& element) {
    return element.IsLoaded() && element.IsHitTestVisible() &&
           element.Visibility() == Visibility::Visible &&
           element.ActualWidth() > 0 && element.ActualHeight() > 0;
}

FrameworkElement FindPowerButton(const DependencyObject& root) {
    const int count = Media::VisualTreeHelper::GetChildrenCount(root);
    for (int i = 0; i < count; ++i) {
        const auto child = Media::VisualTreeHelper::GetChild(root, i);
        const auto element = child.try_as<FrameworkElement>();
        if (element && element.Name() == L"PowerButton" && IsUsablePowerButton(element) &&
            (element.try_as<Primitives::ButtonBase>() ||
             winrt::get_class_name(element) == L"StartDocked.NavigationPaneButton")) {
            return element;
        }
        if (auto found = FindPowerButton(child)) {
            return found;
        }
    }
    return nullptr;
}

void RestoreLocalValue(const FrameworkElement& button, const DependencyProperty& property,
                       const IInspectable& value) {
    if (value == DependencyProperty::UnsetValue()) {
        button.ClearValue(property);
    } else {
        button.SetValue(property, value);
    }
}

void RemoveFlyout() {
    g_replaceMenuUntil = 0;
    g_rightPressed = false;
    g_showQueued = false;
    g_popupsBeforeClick = nullptr;
    g_contextRequested.revoke();
    for (auto& click : g_clicks) {
        click.revoke();
    }
    if (auto button = g_button.get()) {
        if (g_pointerPressed) {
            button.RemoveHandler(UIElement::PointerPressedEvent(), g_pointerPressed);
        }
        if (g_pointerReleased) {
            button.RemoveHandler(UIElement::PointerReleasedEvent(), g_pointerReleased);
        }
        RestoreLocalValue(button, UIElement::ContextFlyoutProperty(), g_previousContext);
        RestoreLocalValue(button, UIElement::IsRightTapEnabledProperty(), g_previousRightTap);
    }
    if (g_flyout) {
        g_flyout.Hide();
    }
    if (g_requestError) {
        g_requestError.Hide();
        g_requestError = nullptr;
    }
    g_button = nullptr;
    g_flyout = nullptr;
    g_previousContext = nullptr;
    g_previousRightTap = nullptr;
    g_pointerPressed = nullptr;
    g_pointerReleased = nullptr;
}

bool ContainsMenuPresenter(const DependencyObject& element) {
    if (!element) {
        return false;
    }
    if (element.try_as<MenuFlyoutPresenter>()) {
        return true;
    }
    const int count = Media::VisualTreeHelper::GetChildrenCount(element);
    for (int i = 0; i < count; ++i) {
        if (ContainsMenuPresenter(Media::VisualTreeHelper::GetChild(element, i))) {
            return true;
        }
    }
    return false;
}

void AppendShutdownAction(unsigned slot, const winrt::hstring& label, BYTE action) {
    MenuFlyoutItem item;
    item.Text(label);
    g_clicks[slot] = item.Click(winrt::auto_revoke, [action](
        const IInspectable&, const RoutedEventArgs&) {
        const DWORD result = QueuePowerRequest(action);
        if (result != ERROR_SUCCESS) {
            ReportPowerRequestError(result);
        }
    });
    g_flyout.Items().Append(item);
}

void PopulateShutdownMenu() {
    for (auto& click : g_clicks) {
        click.revoke();
    }
    g_flyout.Items().Clear();
    for (unsigned slot = 0; slot < kDefaultMinutes.size(); ++slot) {
        if (Wh_GetIntSetting(L"Timer%uEnabled", slot + 1)) {
            const BYTE steps = ReadTimerSteps(slot);
            AppendShutdownAction(slot, winrt::hstring(TimerLabel(steps)), steps);
        }
    }
    AppendShutdownAction(kDefaultMinutes.size(), L"Cancel shutdown", kCancelShutdown);
    if (Wh_GetIntSetting(L"HideOriginalPowerOptions")) {
        return;
    }

    const unsigned firstPowerSlot = kDefaultMinutes.size() + 1;
    unsigned slot = firstPowerSlot;
    for (const auto& option : kPowerMenuOptions) {
        if (Wh_GetIntSetting(option.hideSetting)) {
            continue;
        }
        if (slot == firstPowerSlot) {
            g_flyout.Items().Append(MenuFlyoutSeparator());
        }
        AppendShutdownAction(slot++, option.label, option.command);
    }
}

void ShowRequestError(DWORD error) {
    const auto button = g_button.get();
    if (!button || !IsUsablePowerButton(button)) {
        return;
    }
    if (g_flyout && g_flyout.IsOpen()) {
        g_flyout.Hide();
    }
    if (!g_requestError) {
        TextBlock text;
        text.TextWrapping(TextWrapping::Wrap);
        text.MaxWidth(240);

        Flyout notice;
        notice.Content(text);
        notice.Placement(Primitives::FlyoutPlacementMode::Top);
        g_requestError = notice;
    }

    std::wstring message;
    if (error == ERROR_TIMEOUT) {
        message = L"Windows did not confirm the power request. It may still complete.";
    } else if (error == ERROR_BUSY) {
        message = L"A power request is still running. Try again in a moment.";
    } else {
        message = L"Could not complete the power request. Windows error " +
                  std::to_wstring(error) + L".";
    }

    g_requestError.Content().as<TextBlock>().Text(winrt::hstring(message));
    if (!g_requestError.IsOpen()) {
        g_requestError.ShowAt(button);
    }
}

void ShowTimersAfterClick() {
    g_showQueued = false;
    const auto button = g_button.get();
    if (!IsReplacingPowerMenu() || !button || !g_flyout ||
        !IsUsablePowerButton(button) || g_flyout.IsOpen()) {
        g_popupsBeforeClick = nullptr;
        return;
    }

    // Some XAML paths open their popup internally without calling public ShowAt.
    if (g_popupsBeforeClick && button.XamlRoot()) {
        const auto open = Media::VisualTreeHelper::GetOpenPopupsForXamlRoot(button.XamlRoot());
        for (const auto& popup : open) {
            uint32_t priorIndex = 0;
            if (!g_popupsBeforeClick.IndexOf(popup, priorIndex) &&
                popup.IsOpen() && ContainsMenuPresenter(popup.Child())) {
                popup.IsOpen(false);
                Wh_Log(L"Closed a native menu opened by the same right-click");
            }
        }
    }
    g_popupsBeforeClick = nullptr;
    PopulateShutdownMenu();
    g_flyout.ShowAt(button);
    Wh_Log(L"Opened the shutdown timer menu after right-button release");
}

void PowerButtonPressed(const IInspectable& sender, const Input::PointerRoutedEventArgs& args) {
    const auto kind = args.GetCurrentPoint(nullptr).Properties().PointerUpdateKind();
    if (kind == PointerUpdateKind::LeftButtonPressed) {
        g_replaceMenuUntil = 0;
        g_rightPressed = false;
        g_popupsBeforeClick = nullptr;
    }
    if (kind != PointerUpdateKind::RightButtonPressed || g_unloading.load()) {
        return;
    }
    g_replaceMenuUntil = GetTickCount64() + 1000;
    g_rightPressed = true;
    args.Handled(true);
    if (const auto target = sender.try_as<FrameworkElement>(); target && target.XamlRoot()) {
        g_popupsBeforeClick = Media::VisualTreeHelper::GetOpenPopupsForXamlRoot(target.XamlRoot());
    }
}

void FinishRightClick() {
    if (!g_rightPressed || g_unloading.load()) {
        return;
    }
    g_rightPressed = false;
    g_replaceMenuUntil = GetTickCount64() + 500;
    if (const HWND hwnd = g_coreWindow.load(); hwnd && !g_showQueued) {
        g_showQueued = PostStartWindowCommand(hwnd, StartWindowCommand::ShowTimers);
    }
}

void PowerButtonReleased(const IInspectable&, const Input::PointerRoutedEventArgs& args) {
    const auto kind = args.GetCurrentPoint(nullptr).Properties().PointerUpdateKind();
    if (kind == PointerUpdateKind::RightButtonReleased &&
        (g_rightPressed || IsReplacingPowerMenu())) {
        args.Handled(true);
        FinishRightClick();
    }
}

bool AttachFlyout() {
    const auto window = Window::Current();
    const auto root = window ? window.Content() : nullptr;
    if (!root) {
        return false;
    }
    if (auto button = g_button.get();
        button && IsUsablePowerButton(button) && button.XamlRoot() == root.XamlRoot()) {
        return true;
    }
    auto button = FindPowerButton(root);
    if (!button) {
        return false;
    }
    RemoveFlyout();

    MenuFlyout flyout;
    try {
        InstallFlyoutHooks(flyout);
    } catch (...) {
        Wh_Log(L"Could not install native power flyout hooks: 0x%08X",
               static_cast<unsigned>(winrt::to_hresult()));
    }
    flyout.Placement(Primitives::FlyoutPlacementMode::Top);
    g_previousContext = button.ReadLocalValue(UIElement::ContextFlyoutProperty());
    g_previousRightTap = button.ReadLocalValue(UIElement::IsRightTapEnabledProperty());
    g_button = winrt::make_weak(button);
    g_flyout = flyout;

    try {
        const auto press = winrt::box_value(Input::PointerEventHandler{PowerButtonPressed});
        const auto release = winrt::box_value(Input::PointerEventHandler{PowerButtonReleased});
        button.AddHandler(UIElement::PointerPressedEvent(), press, true);
        g_pointerPressed = press;
        button.AddHandler(UIElement::PointerReleasedEvent(), release, true);
        g_pointerReleased = release;
        button.ContextFlyout(nullptr);
        button.IsRightTapEnabled(false);
        g_contextRequested = button.ContextRequested(winrt::auto_revoke,
            [](const UIElement&, const Input::ContextRequestedEventArgs& args) {
                if (IsReplacingPowerMenu()) {
                    args.Handled(true);
                    FinishRightClick();
                }
            });
    } catch (...) {
        RemoveFlyout();
        throw;
    }
    Wh_Log(L"Attached shutdown timer handlers to %s", winrt::get_class_name(button).c_str());
    return true;
}

void StopRefreshTimer(HWND hwnd) {
    if (g_refreshActive) {
        KillTimer(hwnd, kRefreshTimer);
        g_refreshActive = false;
    }
}

void ObserveStartWindow(HWND hwnd) try {
    if (g_visibilityChanged && g_activated) {
        return;
    }
    if (!g_observedWindow) {
        g_observedWindow = CoreWindow::GetForCurrentThread();
    }
    if (!g_observedWindow) {
        return;
    }
    if (!g_visibilityChanged) {
        g_visibilityChanged = g_observedWindow.VisibilityChanged([hwnd](auto&&, const auto& args) {
            PostStartWindowCommand(hwnd, args.Visible() ? StartWindowCommand::Refresh
                                                        : StartWindowCommand::StopRefresh);
        });
    }
    if (!g_activated) {
        g_activated = g_observedWindow.Activated([hwnd](auto&&, const auto& args) {
            if (args.WindowActivationState() != CoreWindowActivationState::Deactivated) {
                PostStartWindowCommand(hwnd, StartWindowCommand::Refresh);
            }
        });
    }
} catch (...) {
    Wh_Log(L"Could not observe Start window visibility: 0x%08X",
           static_cast<unsigned>(winrt::to_hresult()));
}

void StopObservingStartWindow() {
    if (g_visibilityChanged) {
        g_observedWindow.VisibilityChanged(g_visibilityChanged);
        g_visibilityChanged = {};
    }
    if (g_activated) {
        g_observedWindow.Activated(g_activated);
        g_activated = {};
    }
    g_observedWindow = nullptr;
}

bool TryAttachFlyout(HWND hwnd) try {
    ObserveStartWindow(hwnd);
    return AttachFlyout();
} catch (...) {
    Wh_Log(L"Could not attach the Start power menu: 0x%08X",
           static_cast<unsigned>(winrt::to_hresult()));
    return false;
}

void RefreshStartWindow(HWND hwnd) {
    if (TryAttachFlyout(hwnd)) {
        StopRefreshTimer(hwnd);
    } else if (!g_refreshActive) {
        g_refreshAttempts = 0;
        g_refreshActive = SetTimer(hwnd, kRefreshTimer, kRefreshInterval, nullptr) != 0;
        if (!g_refreshActive) {
            Wh_Log(L"Could not start the Start window refresh timer: %lu", GetLastError());
        }
    }
}

LRESULT CALLBACK CoreWindowSubclass(HWND hwnd, UINT message, WPARAM wParam,
                                     LPARAM lParam, DWORD_PTR) {
    try {
        const auto command = static_cast<StartWindowCommand>(wParam);
        if (message == WM_NCDESTROY ||
            (message == g_startWindowMessage && command == StartWindowCommand::Detach)) {
            StopRefreshTimer(hwnd);
            StopObservingStartWindow();
            g_coreWindow.store(nullptr);
            RemoveFlyout();
            if (message == g_startWindowMessage) {
                return 0;
            }
        } else if (!g_unloading.load()) {
            if (message == g_startWindowMessage) {
                switch (command) {
                    case StartWindowCommand::Refresh:
                        RefreshStartWindow(hwnd);
                        break;
                    case StartWindowCommand::StopRefresh:
                        StopRefreshTimer(hwnd);
                        break;
                    case StartWindowCommand::ShowTimers:
                        ShowTimersAfterClick();
                        break;
                    case StartWindowCommand::ShowRequestError:
                        ShowRequestError(static_cast<DWORD>(lParam));
                        break;
                    case StartWindowCommand::Detach:
                        break;
                }
                return 0;
            }
            if (message == WM_TIMER && wParam == kRefreshTimer) {
                if (g_refreshActive) {
                    // Count before touching XAML so repeated failures still stop the timer.
                    if (++g_refreshAttempts >= kMaxRefreshAttempts) {
                        StopRefreshTimer(hwnd);
                    }
                    if (TryAttachFlyout(hwnd)) {
                        StopRefreshTimer(hwnd);
                    }
                }
                return 0;
            }
            if (message == WM_WINDOWPOSCHANGED && lParam) {
                const auto* position = reinterpret_cast<const WINDOWPOS*>(lParam);
                if (position->flags & SWP_SHOWWINDOW) {
                    PostStartWindowCommand(hwnd, StartWindowCommand::Refresh);
                } else if (position->flags & SWP_HIDEWINDOW) {
                    StopRefreshTimer(hwnd);
                }
            }
        }
    } catch (...) {
        Wh_Log(L"Start power-menu update failed: 0x%08X",
               static_cast<unsigned>(winrt::to_hresult()));
    }
    return DefSubclassProc(hwnd, message, wParam, lParam);
}

void WatchCoreWindow(HWND hwnd) {
    wchar_t windowClass[64];
    if (g_unloading.load() ||
        !GetClassNameW(hwnd, windowClass, ARRAYSIZE(windowClass)) ||
        _wcsicmp(windowClass, L"Windows.UI.Core.CoreWindow") != 0) {
        return;
    }
    HWND expected = nullptr;
    if (!g_coreWindow.compare_exchange_strong(expected, hwnd)) {
        return;
    }
    if (g_unloading.load()) {
        g_coreWindow.store(nullptr);
        return;
    }
    if (!WindhawkUtils::SetWindowSubclassFromAnyThread(hwnd, CoreWindowSubclass, 0)) {
        g_coreWindow.store(nullptr);
        Wh_Log(L"Could not watch the Start window");
        return;
    }
    PostStartWindowCommand(hwnd, StartWindowCommand::Refresh);
}

template <typename... Extra>
using CreateWindowInBand = HWND(WINAPI*)(DWORD, PCWSTR, PCWSTR, DWORD, int, int,
                                       int, int, HWND, HMENU, HINSTANCE, void*,
                                       DWORD, Extra...);

template <typename... Extra>
CreateWindowInBand<Extra...> g_createWindow;

template <typename... Extra>
HWND WINAPI CreateWindowHook(DWORD exStyle, PCWSTR cls, PCWSTR name, DWORD style,
                              int x, int y, int w, int h, HWND parent, HMENU menu,
                              HINSTANCE instance, void* param, DWORD band, Extra... extra) {
    const HWND window = g_createWindow<Extra...>(exStyle, cls, name, style, x, y, w,
                                                h, parent, menu, instance, param,
                                                band, extra...);
    if (window) {
        WatchCoreWindow(window);
    }
    return window;
}

bool g_isStartMenu;

bool IsStartMenuProcess() {
    wchar_t image[MAX_PATH];
    const DWORD length = GetModuleFileNameW(nullptr, image, ARRAYSIZE(image));
    if (!length || length >= ARRAYSIZE(image)) {
        return false;
    }

    const auto file = wcsrchr(image, L'\\');
    return file && _wcsicmp(file + 1, L"StartMenuExperienceHost.exe") == 0;
}

BOOL StartMenuModInit() {
    g_startWindowMessage = RegisterWindowMessageW(L"Windhawk.StartShutdownTimers.WindowCommand");
    if (!g_startWindowMessage) {
        return FALSE;
    }
    const HMODULE user32 = GetModuleHandleW(L"user32.dll");
    bool hooked = false;
    if (auto address = GetProcAddress(user32, "CreateWindowInBand")) {
        hooked = WindhawkUtils::SetFunctionHook(
            reinterpret_cast<CreateWindowInBand<>>(address),
            CreateWindowHook<>, &g_createWindow<>);
    }
    if (auto address = GetProcAddress(user32, "CreateWindowInBandEx")) {
        hooked |= WindhawkUtils::SetFunctionHook(
            reinterpret_cast<CreateWindowInBand<DWORD>>(address),
            CreateWindowHook<DWORD>, &g_createWindow<DWORD>);
    }
    if (!hooked) {
        return FALSE;
    }
    g_stop.attach(CreateEventW(nullptr, TRUE, FALSE, nullptr));
    return !!g_stop;
}

BOOL CALLBACK FindExistingStartWindow(HWND hwnd, LPARAM) {
    DWORD pid = 0;
    GetWindowThreadProcessId(hwnd, &pid);
    if (pid == GetCurrentProcessId()) {
        WatchCoreWindow(hwnd);
    }
    return g_coreWindow.load() == nullptr;
}

void StartMenuModAfterInit() {
    EnumWindows(FindExistingStartWindow, 0);
}

void StartMenuModUninit() {
    if (g_worker) {
        SetEvent(g_stop.get());
        WaitForSingleObject(g_worker.get(), INFINITE);
        g_worker.close();
    }
    g_stop.close();

    if (const HWND hwnd = g_coreWindow.load()) {
        SendMessageW(hwnd, g_startWindowMessage,
                     static_cast<WPARAM>(StartWindowCommand::Detach), 0);
        WindhawkUtils::RemoveWindowSubclassFromAnyThread(hwnd, CoreWindowSubclass);
    }
}

}  // namespace

BOOL WhTool_ModInit() {
    g_stop.attach(CreateEventW(nullptr, TRUE, FALSE, nullptr));
    g_pipe = CreateShutdownPipe();
    if (g_stop && g_pipe) {
        g_worker.attach(CreateThread(nullptr, 0, ListenForShutdown, nullptr, 0, nullptr));
    }
    if (!g_worker) {
        Wh_Log(L"Could not start the shutdown command listener");
        g_pipe.close();
        g_stop.close();
    }
    return !!g_worker;
}

void WhTool_ModSettingsChanged() {
    // Settings are read when they're used.
}

void WhTool_ModUninit() {
    SetEvent(g_stop.get());
    WaitForSingleObject(g_worker.get(), INFINITE);
    g_worker.close();
    g_pipe.close();

    // ShellExecuteEx can still be waiting for a decision on the secure desktop.
    // The dedicated process exits next. Keep the stop event valid until then.
    if (g_firmwareWorker && WaitForSingleObject(g_firmwareWorker.get(), 0) != WAIT_OBJECT_0) {
        return;
    }
    g_firmwareWorker.close();
    g_stop.close();
}

void Wh_ModBeforeUninit() {
    if (g_isStartMenu) {
        const std::lock_guard guard(g_requestMutex);
        g_unloading.store(true);
    }
}

// Windhawk 1.7.3 tool-process launcher, adapted for the Start menu UI host.
// https://github.com/ramensoftware/windhawk/wiki/Mods-as-tools:-Running-mods-in-a-dedicated-process
bool g_isToolModProcessLauncher;
HANDLE g_toolModProcessMutex;

void WINAPI EntryPoint_Hook() {
    Wh_Log(L">");
    ExitThread(0);
}

BOOL Wh_ModInit() {
    g_isStartMenu = IsStartMenuProcess();
    if (g_isStartMenu) {
        return StartMenuModInit();
    }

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
    if (g_isStartMenu) {
        StartMenuModAfterInit();
        return;
    }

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

    WCHAR
    commandLine[MAX_PATH + 2 +
                (sizeof(L" -tool-mod \"" WH_MOD_ID "\"") / sizeof(WCHAR)) - 1];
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
    if (g_isStartMenu) {
        return;  // The menu reads its settings each time it opens.
    }

    if (g_isToolModProcessLauncher) {
        return;
    }

    WhTool_ModSettingsChanged();
}

void Wh_ModUninit() {
    if (g_isStartMenu) {
        StartMenuModUninit();
        return;
    }

    if (g_isToolModProcessLauncher) {
        return;
    }

    WhTool_ModUninit();
    ExitProcess(0);
}

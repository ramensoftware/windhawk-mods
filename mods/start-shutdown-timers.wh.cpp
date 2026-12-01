// ==WindhawkMod==
// @id              start-shutdown-timers
// @name            Start Menu Shutdown Timers
// @description     Right-click the Windows 11 Start menu power button to schedule a shutdown.
// @author          DoubleCrunch
// @github          https://github.com/Double-Crunch
// @version         1.4
// @include         StartMenuExperienceHost.exe
// @include         explorer.exe
// @architecture    x86-64
// @compilerOptions -ladvapi32 -lcomctl32 -lole32 -loleaut32 -lruntimeobject -luserenv
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
Right-click the power button inside Start to schedule or cancel a shutdown.
Configure the four timer slots in the mod's Settings tab. Each slot can be
enabled independently and set from 15 minutes to 8 hours in 15-minute steps.

Windows may forcibly close apps when a shutdown timer expires, so save your
work.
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
*/
// ==/WindhawkModSettings==

#include <sddl.h>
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

#include <array>
#include <atomic>
#include <cwchar>
#include <string>

namespace {
using namespace winrt::Windows::UI::Xaml;
using namespace winrt::Windows::UI::Xaml::Controls;

constexpr std::array kDefaultMinutes{15u, 30u, 60u, 120u};
constexpr unsigned kMinutesPerStep = 15;
constexpr unsigned kMaxTimerSteps = 32;
constexpr BYTE kCancelShutdown = 0;

BYTE ReadTimerSteps(unsigned slot) {
    const PCWSTR value = Wh_GetStringSetting(L"Timer%uMinutes", slot + 1);
    wchar_t* end = nullptr;
    const unsigned long minutes = std::wcstoul(value, &end, 10);
    const bool valid = end != value && *end == L'\0' && minutes >= kMinutesPerStep &&
                       minutes <= kMaxTimerSteps * kMinutesPerStep &&
                       minutes % kMinutesPerStep == 0;
    Wh_FreeStringSetting(value);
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
    return L"\\\\.\\pipe\\Windhawk.StartShutdownTimers.v3." + std::to_wstring(session);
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

    // The user runs the server. The Start package can only write a choice.
    const std::wstring sddl = L"D:P(A;;GA;;;" + user + L")(A;;0x100002;;;" +
                              package + L")S:(ML;;NW;;;LW)";
    PSECURITY_DESCRIPTOR descriptor = nullptr;
    if (!ConvertStringSecurityDescriptorToSecurityDescriptorW(
            sddl.c_str(), SDDL_REVISION_1, &descriptor, nullptr)) {
        return {};
    }
    SECURITY_ATTRIBUTES attributes{sizeof(attributes), descriptor, FALSE};
    HANDLE pipe = CreateNamedPipeW(
    name.c_str(), PIPE_ACCESS_INBOUND | FILE_FLAG_OVERLAPPED,
    PIPE_TYPE_MESSAGE | PIPE_READMODE_MESSAGE | PIPE_REJECT_REMOTE_CLIENTS,
    PIPE_UNLIMITED_INSTANCES, 0, 32, 0, &attributes);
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

void RunShutdown(unsigned seconds) {
    wchar_t system[MAX_PATH];
    const UINT length = GetSystemDirectoryW(system, ARRAYSIZE(system));
    if (!length || length >= ARRAYSIZE(system)) {
        Wh_Log(L"Could not locate the Windows system directory");
        return;
    }
    const std::wstring executable = std::wstring(system) + L"\\shutdown.exe";
    std::wstring command = seconds == 0
                               ? L"shutdown.exe /a"
                               : L"shutdown.exe /s /t " + std::to_wstring(seconds);
    STARTUPINFOW startup{sizeof(startup)};
    PROCESS_INFORMATION info{};
    if (!CreateProcessW(executable.c_str(), command.data(), nullptr, nullptr,
                        FALSE, CREATE_NO_WINDOW, nullptr, nullptr, &startup, &info)) {
        Wh_Log(L"Could not launch shutdown.exe. Windows error %lu", GetLastError());
        return;
    }
    CloseHandle(info.hThread);
    winrt::handle process{info.hProcess};
    if (WaitForSingleObject(process.get(), 5000) == WAIT_OBJECT_0) {
        DWORD exitCode = 0;
        if (GetExitCodeProcess(process.get(), &exitCode) && exitCode) {
            Wh_Log(L"shutdown.exe exited with code %lu", exitCode);
        }
    }
}

winrt::handle g_stop;
winrt::handle g_pipe;
winrt::handle g_worker;

bool FinishPipeOperation(OVERLAPPED& operation, DWORD& bytes, DWORD timeout) {
    HANDLE events[]{g_stop.get(), operation.hEvent};
    const bool finished = WaitForMultipleObjects(ARRAYSIZE(events), events,
                                                  FALSE, timeout) == WAIT_OBJECT_0 + 1;
    if (!finished) {
        CancelIoEx(g_pipe.get(), &operation);
    }
    // Drain canceled I/O before the OVERLAPPED structure goes out of scope.
    return GetOverlappedResult(g_pipe.get(), &operation, &bytes, TRUE) && finished;
}

DWORD WINAPI ListenForShutdown(void*) {
    winrt::handle ready{CreateEventW(nullptr, TRUE, FALSE, nullptr)};
    if (!ready) {
        return 1;
    }
    const HANDLE pipe = g_pipe.get();
    while (WaitForSingleObject(g_stop.get(), 0) == WAIT_TIMEOUT) {
        OVERLAPPED connect{};
        connect.hEvent = ready.get();
        DWORD bytes = 0;
        if (!ConnectNamedPipe(pipe, &connect)) {
            const DWORD error = GetLastError();
            if (error != ERROR_PIPE_CONNECTED &&
                (error != ERROR_IO_PENDING ||
                 !FinishPipeOperation(connect, bytes, INFINITE))) {
                break;
            }
        }

        BYTE choice = 0;
        bool received = false;
        if (IsStartMenuClient(pipe)) {
            OVERLAPPED read{};
            read.hEvent = ready.get();
            received = ReadFile(pipe, &choice, sizeof(choice), &bytes, &read) ||
                       (GetLastError() == ERROR_IO_PENDING &&
                        FinishPipeOperation(read, bytes, 1500));
        }
        DisconnectNamedPipe(pipe);
        if (received && bytes == sizeof(choice) && choice <= kMaxTimerSteps &&
            WaitForSingleObject(g_stop.get(), 0) == WAIT_TIMEOUT) {
            RunShutdown(choice * kMinutesPerStep * 60);
        }
    }
    return 0;
}

void RequestShutdown(BYTE choice) {
    const auto name = PipeName();
    if (name.empty()) {
        Wh_Log(L"Could not determine the shutdown pipe name");
        return;
    }
    const HANDLE handle = CreateFileW(name.c_str(), FILE_WRITE_DATA | SYNCHRONIZE,
                                     0, nullptr, OPEN_EXISTING,
                                     SECURITY_SQOS_PRESENT | SECURITY_IDENTIFICATION, nullptr);
    if (handle == INVALID_HANDLE_VALUE) {
        Wh_Log(L"Could not open the shutdown pipe. Windows error %lu", GetLastError());
        return;
    }
    winrt::handle pipe{handle};
    DWORD written = 0;
    if (!WriteFile(pipe.get(), &choice, sizeof(choice), &written, nullptr)) {
        Wh_Log(L"Could not write to the shutdown pipe. Windows error %lu", GetLastError());
    } else if (written != sizeof(choice)) {
        Wh_Log(L"The shutdown request was not written in full");
    }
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
enum class StartWindowCommand : WPARAM { Refresh, StopRefresh, ShowTimers, Detach };
UINT g_startWindowMessage;
unsigned g_refreshAttempts;
bool g_refreshActive;

// Released on the Start UI thread during detach. Process exit can skip detach.
[[clang::no_destroy]] winrt::weak_ref<FrameworkElement> g_button;
[[clang::no_destroy]] MenuFlyout g_flyout{nullptr};
[[clang::no_destroy]] IInspectable g_previousContext{nullptr};
[[clang::no_destroy]] IInspectable g_previousRightTap{nullptr};
[[clang::no_destroy]] IInspectable g_pointerPressed{nullptr};
[[clang::no_destroy]] IInspectable g_pointerReleased{nullptr};
[[clang::no_destroy]] UIElement::ContextRequested_revoker g_contextRequested;
[[clang::no_destroy]] std::array<MenuFlyoutItem::Click_revoker, kDefaultMinutes.size() + 1> g_clicks;
[[clang::no_destroy]] IVectorView<Primitives::Popup> g_popupsBeforeClick{nullptr};
[[clang::no_destroy]] CoreWindow g_observedWindow{nullptr};
winrt::event_token g_visibilityChanged;
winrt::event_token g_activated;
thread_local ULONGLONG g_replaceMenuUntil;
thread_local bool g_rightPressed;
bool g_showQueued;
bool g_flyoutHooksInstalled;

bool PostStartWindowCommand(HWND hwnd, StartWindowCommand command) {
    return PostMessageW(hwnd, g_startWindowMessage, static_cast<WPARAM>(command), 0) != FALSE;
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
        if (flyout.try_as<MenuFlyout>() == g_flyout) {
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
        if (!g_unloading.load()) {
            RequestShutdown(action);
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

bool g_isExplorer;

}  // namespace

BOOL Wh_ModInit() {
    wchar_t image[MAX_PATH];
    const DWORD imageLength = GetModuleFileNameW(nullptr, image, ARRAYSIZE(image));
    if (!imageLength || imageLength >= ARRAYSIZE(image)) {
        return FALSE;
    }
    auto file = wcsrchr(image, L'\\');
    g_isExplorer = file && _wcsicmp(file + 1, L"explorer.exe") == 0;
    if (g_isExplorer) {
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
    return hooked;
}

void Wh_ModAfterInit() {
    if (!g_isExplorer) {
        EnumWindows([](HWND hwnd, LPARAM) -> BOOL {
            DWORD pid = 0;
            GetWindowThreadProcessId(hwnd, &pid);
            if (pid == GetCurrentProcessId()) {
                WatchCoreWindow(hwnd);
            }
            return g_coreWindow.load() == nullptr;
        }, 0);
    }
}

void Wh_ModBeforeUninit() {
    g_unloading.store(true);
}

void Wh_ModUninit() {
    if (g_worker) {
        SetEvent(g_stop.get());
        WaitForSingleObject(g_worker.get(), INFINITE);
        g_worker.close();
        g_pipe.close();
        g_stop.close();
    }
    if (const HWND hwnd = g_coreWindow.load()) {
        SendMessageW(hwnd, g_startWindowMessage,
             static_cast<WPARAM>(StartWindowCommand::Detach), 0);
    }
}// ==WindhawkMod==
// @id              start-shutdown-timers
// @name            Start Menu Shutdown Timers
// @description     Right-click the Windows 11 Start menu power button to schedule a shutdown.
// @version         1.4
// @include         StartMenuExperienceHost.exe
// @include         explorer.exe
// @architecture    x86-64
// @compilerOptions -ladvapi32 -lcomctl32 -lole32 -loleaut32 -lruntimeobject -luserenv
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
Right-click the power button inside Start to schedule or cancel a shutdown.
Configure the four timer slots in the mod's Settings tab. Each slot can be
enabled independently and set from 15 minutes to 8 hours in 15-minute steps.

Windows may forcibly close apps when a shutdown timer expires, so save your
work.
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
*/
// ==/WindhawkModSettings==

#include <sddl.h>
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

#include <array>
#include <atomic>
#include <cwchar>
#include <string>

namespace {
using namespace winrt::Windows::UI::Xaml;
using namespace winrt::Windows::UI::Xaml::Controls;

constexpr std::array kDefaultMinutes{15u, 30u, 60u, 120u};
constexpr unsigned kMinutesPerStep = 15;
constexpr unsigned kMaxTimerSteps = 32;
constexpr BYTE kCancelShutdown = 0;

BYTE ReadTimerSteps(unsigned slot) {
    const PCWSTR value = Wh_GetStringSetting(L"Timer%uMinutes", slot + 1);
    wchar_t* end = nullptr;
    const unsigned long minutes = std::wcstoul(value, &end, 10);
    const bool valid = end != value && *end == L'\0' && minutes >= kMinutesPerStep &&
                       minutes <= kMaxTimerSteps * kMinutesPerStep &&
                       minutes % kMinutesPerStep == 0;
    Wh_FreeStringSetting(value);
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
    return L"\\\\.\\pipe\\Windhawk.StartShutdownTimers.v3." + std::to_wstring(session);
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

    // The user runs the server. The Start package can only write a choice.
    const std::wstring sddl = L"D:P(A;;GA;;;" + user + L")(A;;0x100002;;;" +
                              package + L")S:(ML;;NW;;;LW)";
    PSECURITY_DESCRIPTOR descriptor = nullptr;
    if (!ConvertStringSecurityDescriptorToSecurityDescriptorW(
            sddl.c_str(), SDDL_REVISION_1, &descriptor, nullptr)) {
        return {};
    }
    SECURITY_ATTRIBUTES attributes{sizeof(attributes), descriptor, FALSE};
    HANDLE pipe = CreateNamedPipeW(
    name.c_str(), PIPE_ACCESS_INBOUND | FILE_FLAG_OVERLAPPED,
    PIPE_TYPE_MESSAGE | PIPE_READMODE_MESSAGE | PIPE_REJECT_REMOTE_CLIENTS,
    PIPE_UNLIMITED_INSTANCES, 0, 32, 0, &attributes);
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

void RunShutdown(unsigned seconds) {
    wchar_t system[MAX_PATH];
    const UINT length = GetSystemDirectoryW(system, ARRAYSIZE(system));
    if (!length || length >= ARRAYSIZE(system)) {
        Wh_Log(L"Could not locate the Windows system directory");
        return;
    }
    const std::wstring executable = std::wstring(system) + L"\\shutdown.exe";
    std::wstring command = seconds == 0
                               ? L"shutdown.exe /a"
                               : L"shutdown.exe /s /t " + std::to_wstring(seconds);
    STARTUPINFOW startup{sizeof(startup)};
    PROCESS_INFORMATION info{};
    if (!CreateProcessW(executable.c_str(), command.data(), nullptr, nullptr,
                        FALSE, CREATE_NO_WINDOW, nullptr, nullptr, &startup, &info)) {
        Wh_Log(L"Could not launch shutdown.exe. Windows error %lu", GetLastError());
        return;
    }
    CloseHandle(info.hThread);
    winrt::handle process{info.hProcess};
    if (WaitForSingleObject(process.get(), 5000) == WAIT_OBJECT_0) {
        DWORD exitCode = 0;
        if (GetExitCodeProcess(process.get(), &exitCode) && exitCode) {
            Wh_Log(L"shutdown.exe exited with code %lu", exitCode);
        }
    }
}

winrt::handle g_stop;
winrt::handle g_pipe;
winrt::handle g_worker;

bool FinishPipeOperation(OVERLAPPED& operation, DWORD& bytes, DWORD timeout) {
    HANDLE events[]{g_stop.get(), operation.hEvent};
    const bool finished = WaitForMultipleObjects(ARRAYSIZE(events), events,
                                                  FALSE, timeout) == WAIT_OBJECT_0 + 1;
    if (!finished) {
        CancelIoEx(g_pipe.get(), &operation);
    }
    // Drain canceled I/O before the OVERLAPPED structure goes out of scope.
    return GetOverlappedResult(g_pipe.get(), &operation, &bytes, TRUE) && finished;
}

DWORD WINAPI ListenForShutdown(void*) {
    winrt::handle ready{CreateEventW(nullptr, TRUE, FALSE, nullptr)};
    if (!ready) {
        return 1;
    }
    const HANDLE pipe = g_pipe.get();
    while (WaitForSingleObject(g_stop.get(), 0) == WAIT_TIMEOUT) {
        OVERLAPPED connect{};
        connect.hEvent = ready.get();
        DWORD bytes = 0;
        if (!ConnectNamedPipe(pipe, &connect)) {
            const DWORD error = GetLastError();
            if (error != ERROR_PIPE_CONNECTED &&
                (error != ERROR_IO_PENDING ||
                 !FinishPipeOperation(connect, bytes, INFINITE))) {
                break;
            }
        }

        BYTE choice = 0;
        bool received = false;
        if (IsStartMenuClient(pipe)) {
            OVERLAPPED read{};
            read.hEvent = ready.get();
            received = ReadFile(pipe, &choice, sizeof(choice), &bytes, &read) ||
                       (GetLastError() == ERROR_IO_PENDING &&
                        FinishPipeOperation(read, bytes, 1500));
        }
        DisconnectNamedPipe(pipe);
        if (received && bytes == sizeof(choice) && choice <= kMaxTimerSteps &&
            WaitForSingleObject(g_stop.get(), 0) == WAIT_TIMEOUT) {
            RunShutdown(choice * kMinutesPerStep * 60);
        }
    }
    return 0;
}

void RequestShutdown(BYTE choice) {
    const auto name = PipeName();
    if (name.empty()) {
        Wh_Log(L"Could not determine the shutdown pipe name");
        return;
    }
    const HANDLE handle = CreateFileW(name.c_str(), FILE_WRITE_DATA | SYNCHRONIZE,
                                     0, nullptr, OPEN_EXISTING,
                                     SECURITY_SQOS_PRESENT | SECURITY_IDENTIFICATION, nullptr);
    if (handle == INVALID_HANDLE_VALUE) {
        Wh_Log(L"Could not open the shutdown pipe. Windows error %lu", GetLastError());
        return;
    }
    winrt::handle pipe{handle};
    DWORD written = 0;
    if (!WriteFile(pipe.get(), &choice, sizeof(choice), &written, nullptr)) {
        Wh_Log(L"Could not write to the shutdown pipe. Windows error %lu", GetLastError());
    } else if (written != sizeof(choice)) {
        Wh_Log(L"The shutdown request was not written in full");
    }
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
enum class StartWindowCommand : WPARAM { Refresh, StopRefresh, ShowTimers, Detach };
UINT g_startWindowMessage;
unsigned g_refreshAttempts;
bool g_refreshActive;

// Released on the Start UI thread during detach. Process exit can skip detach.
[[clang::no_destroy]] winrt::weak_ref<FrameworkElement> g_button;
[[clang::no_destroy]] MenuFlyout g_flyout{nullptr};
[[clang::no_destroy]] IInspectable g_previousContext{nullptr};
[[clang::no_destroy]] IInspectable g_previousRightTap{nullptr};
[[clang::no_destroy]] IInspectable g_pointerPressed{nullptr};
[[clang::no_destroy]] IInspectable g_pointerReleased{nullptr};
[[clang::no_destroy]] UIElement::ContextRequested_revoker g_contextRequested;
[[clang::no_destroy]] std::array<MenuFlyoutItem::Click_revoker, kDefaultMinutes.size() + 1> g_clicks;
[[clang::no_destroy]] IVectorView<Primitives::Popup> g_popupsBeforeClick{nullptr};
[[clang::no_destroy]] CoreWindow g_observedWindow{nullptr};
winrt::event_token g_visibilityChanged;
winrt::event_token g_activated;
thread_local ULONGLONG g_replaceMenuUntil;
thread_local bool g_rightPressed;
bool g_showQueued;
bool g_flyoutHooksInstalled;

bool PostStartWindowCommand(HWND hwnd, StartWindowCommand command) {
    return PostMessageW(hwnd, g_startWindowMessage, static_cast<WPARAM>(command), 0) != FALSE;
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
        if (flyout.try_as<MenuFlyout>() == g_flyout) {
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
        if (!g_unloading.load()) {
            RequestShutdown(action);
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

bool g_isExplorer;

}  // namespace

BOOL Wh_ModInit() {
    wchar_t image[MAX_PATH];
    const DWORD imageLength = GetModuleFileNameW(nullptr, image, ARRAYSIZE(image));
    if (!imageLength || imageLength >= ARRAYSIZE(image)) {
        return FALSE;
    }
    auto file = wcsrchr(image, L'\\');
    g_isExplorer = file && _wcsicmp(file + 1, L"explorer.exe") == 0;
    if (g_isExplorer) {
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
    return hooked;
}

void Wh_ModAfterInit() {
    if (!g_isExplorer) {
        EnumWindows([](HWND hwnd, LPARAM) -> BOOL {
            DWORD pid = 0;
            GetWindowThreadProcessId(hwnd, &pid);
            if (pid == GetCurrentProcessId()) {
                WatchCoreWindow(hwnd);
            }
            return g_coreWindow.load() == nullptr;
        }, 0);
    }
}

void Wh_ModBeforeUninit() {
    g_unloading.store(true);
}

void Wh_ModUninit() {
    if (g_worker) {
        SetEvent(g_stop.get());
        WaitForSingleObject(g_worker.get(), INFINITE);
        g_worker.close();
        g_pipe.close();
        g_stop.close();
    }
    if (const HWND hwnd = g_coreWindow.load()) {
        SendMessageW(hwnd, g_startWindowMessage,
             static_cast<WPARAM>(StartWindowCommand::Detach), 0);
    }
}

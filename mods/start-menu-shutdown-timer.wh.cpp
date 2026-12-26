// ==WindhawkMod==
// @id              start-menu-shutdown-timer
// @name            Start Menu Shutdown Timer
// @description     Schedule a shutdown from the native Power menu in the Windows 11 Start menu
// @description:zh-CN 在 Windows 11“开始”菜单的原生电源菜单中设置定时关机
// @description:es-ES Programa el apagado desde el menú de energía nativo del menú Inicio de Windows 11
// @description:ru-RU Планирование завершения работы из стандартного меню выключения в меню «Пуск» Windows 11
// @description:de-DE Plant das Herunterfahren über das native Ein/Aus-Menü im Startmenü von Windows 11
// @description:fr-FR Programme l’arrêt depuis le menu d’alimentation natif du menu Démarrer de Windows 11
// @description:pt-BR Agende o desligamento pelo menu de energia nativo do menu Iniciar do Windows 11
// @version         1.0
// @author          Reyzhehal
// @github          https://github.com/Reyzhehal
// @include         StartMenuExperienceHost.exe
// @architecture    x86-64
// @compilerOptions -lole32 -loleaut32 -lruntimeobject -luuid
// @license         MIT
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Start Menu Shutdown Timer

Adds shutdown scheduling to the Power menu of the Windows 11 Start menu, below the
native options.

![Scheduling a shutdown from the Power menu](https://raw.githubusercontent.com/Reyzhehal/start-menu-shutdown-timer/main/screenshots/demo.gif)

- **Shut down in:** 15 minutes, 30 minutes, 1 hour, 2 hours or a custom duration
  (up to 23:59). While a shutdown is scheduled, its local date and time are shown
  here.
- **Shut down at...** an exact date and time, up to the end of next year.
- **Cancel scheduled shutdown**, shown only while a shutdown is scheduled.

The added items use the Windows display language: English, Chinese (Simplified),
Spanish, Russian, German, French or Portuguese (Brazil). English is used for
other languages.

## Notes

- The mod uses the Windows `shutdown` command. When the time comes, **running
  apps are closed without asking to save**.
- Only one shutdown can be pending. Scheduling again replaces the previous one,
  including one created outside of this mod.
- Restarting or shutting down the PC manually discards the scheduled shutdown.
- Disabling the mod doesn't cancel a scheduled shutdown. Run `shutdown /a` to
  cancel it.
- Windows can't report a pending shutdown, so the menu doesn't reflect changes
  made outside of this mod. After a manual shutdown with Fast Startup, an
  outdated time may be shown until it passes or is canceled.

## Similar mods

[Crazy Time](https://windhawk.net/mods/crazy-time) schedules shutdown, sleep and
hibernate from a tray panel, with multiple and weekly schedules and warnings. This
mod only adds a single shutdown timer to the native Power menu. It has no tray
icon or background process.
*/
// ==/WindhawkModReadme==

#include <windhawk_utils.h>

#include <ctxtcall.h>

#include <algorithm>
#include <atomic>
#include <chrono>
#include <string>
#include <thread>
#include <utility>
#include <vector>

#undef GetCurrentTime

#include <winrt/Windows.Foundation.Collections.h>
#include <winrt/Windows.Foundation.h>
#include <winrt/Windows.Globalization.DateTimeFormatting.h>
#include <winrt/Windows.Globalization.h>
#include <winrt/Windows.UI.Xaml.Controls.Primitives.h>
#include <winrt/Windows.UI.Xaml.Controls.h>
#include <winrt/Windows.UI.Xaml.h>

using namespace std::chrono_literals;
using namespace winrt::Windows::UI::Xaml;
using namespace winrt::Windows::UI::Xaml::Controls;
using winrt::Windows::Foundation::DateTime;
using winrt::Windows::Foundation::TimeSpan;
using winrt::Windows::Globalization::Calendar;
using winrt::Windows::Globalization::DateTimeFormatting::DateTimeFormatter;

////////////////////////////////////////////////////////////////////////////////
// Localization

struct Strings {
    WORD language;
    PCWSTR shutDownIn;
    PCWSTR minutes15;
    PCWSTR minutes30;
    PCWSTR hour1;
    PCWSTR hours2;
    PCWSTR customDuration;
    PCWSTR shutDownAt;
    PCWSTR cancel;
    PCWSTR date;
    PCWSTR time;
    PCWSTR hoursAndMinutes;
    PCWSTR timeNotInFuture;
    PCWSTR schedule;
};

constexpr Strings kStrings[] = {
    {
        .language = LANG_ENGLISH,
        .shutDownIn = L"Shut down in:",
        .minutes15 = L"15 minutes",
        .minutes30 = L"30 minutes",
        .hour1 = L"1 hour",
        .hours2 = L"2 hours",
        .customDuration = L"Custom duration...",
        .shutDownAt = L"Shut down at...",
        .cancel = L"Cancel scheduled shutdown",
        .date = L"Date",
        .time = L"Time",
        .hoursAndMinutes = L"Hours and minutes",
        .timeNotInFuture = L"Choose a time in the future.",
        .schedule = L"Schedule shutdown",
    },
    {
        .language = LANG_CHINESE,
        .shutDownIn = L"定时关机:",
        .minutes15 = L"15 分钟",
        .minutes30 = L"30 分钟",
        .hour1 = L"1 小时",
        .hours2 = L"2 小时",
        .customDuration = L"自定义时长...",
        .shutDownAt = L"在指定时间关机...",
        .cancel = L"取消定时关机",
        .date = L"日期",
        .time = L"时间",
        .hoursAndMinutes = L"小时和分钟",
        .timeNotInFuture = L"请选择将来的时间。",
        .schedule = L"设置定时关机",
    },
    {
        .language = LANG_SPANISH,
        .shutDownIn = L"Apagar en:",
        .minutes15 = L"15 minutos",
        .minutes30 = L"30 minutos",
        .hour1 = L"1 hora",
        .hours2 = L"2 horas",
        .customDuration = L"Duración personalizada...",
        .shutDownAt = L"Apagar a las...",
        .cancel = L"Cancelar apagado programado",
        .date = L"Fecha",
        .time = L"Hora",
        .hoursAndMinutes = L"Horas y minutos",
        .timeNotInFuture = L"Elige una hora futura.",
        .schedule = L"Programar apagado",
    },
    {
        .language = LANG_RUSSIAN,
        .shutDownIn = L"Завершить работу через:",
        .minutes15 = L"15 минут",
        .minutes30 = L"30 минут",
        .hour1 = L"1 час",
        .hours2 = L"2 часа",
        .customDuration = L"Другой интервал...",
        .shutDownAt = L"Завершить работу в...",
        .cancel = L"Отменить завершение работы",
        .date = L"Дата",
        .time = L"Время",
        .hoursAndMinutes = L"Часы и минуты",
        .timeNotInFuture = L"Выберите время в будущем.",
        .schedule = L"Запланировать",
    },
    {
        .language = LANG_GERMAN,
        .shutDownIn = L"Herunterfahren in:",
        .minutes15 = L"15 Minuten",
        .minutes30 = L"30 Minuten",
        .hour1 = L"1 Stunde",
        .hours2 = L"2 Stunden",
        .customDuration = L"Benutzerdefinierte Dauer...",
        .shutDownAt = L"Herunterfahren um...",
        .cancel = L"Geplantes Herunterfahren abbrechen",
        .date = L"Datum",
        .time = L"Uhrzeit",
        .hoursAndMinutes = L"Stunden und Minuten",
        .timeNotInFuture = L"Wählen Sie einen Zeitpunkt in der Zukunft.",
        .schedule = L"Herunterfahren planen",
    },
    {
        .language = LANG_FRENCH,
        .shutDownIn = L"Arrêter dans\u00A0:",
        .minutes15 = L"15 minutes",
        .minutes30 = L"30 minutes",
        .hour1 = L"1 heure",
        .hours2 = L"2 heures",
        .customDuration = L"Durée personnalisée...",
        .shutDownAt = L"Arrêter à...",
        .cancel = L"Annuler l’arrêt programmé",
        .date = L"Date",
        .time = L"Heure",
        .hoursAndMinutes = L"Heures et minutes",
        .timeNotInFuture = L"Choisissez une heure future.",
        .schedule = L"Programmer l’arrêt",
    },
    {
        .language = LANG_PORTUGUESE,
        .shutDownIn = L"Desligar em:",
        .minutes15 = L"15 minutos",
        .minutes30 = L"30 minutos",
        .hour1 = L"1 hora",
        .hours2 = L"2 horas",
        .customDuration = L"Duração personalizada...",
        .shutDownAt = L"Desligar às...",
        .cancel = L"Cancelar desligamento agendado",
        .date = L"Data",
        .time = L"Hora",
        .hoursAndMinutes = L"Horas e minutos",
        .timeNotInFuture = L"Escolha um horário no futuro.",
        .schedule = L"Agendar desligamento",
    },
};

const Strings& GetStrings() {
    WORD language = PRIMARYLANGID(GetUserDefaultUILanguage());
    for (const Strings& strings : kStrings) {
        if (strings.language == language) {
            return strings;
        }
    }
    return kStrings[0];
}

////////////////////////////////////////////////////////////////////////////////
// Scheduling

constexpr WCHAR kScheduleValue[] = L"schedule";

struct Schedule {
    int64_t target;
    int64_t bootId;
};

// shutdown.exe takes about a second to run, so it's kept off the UI thread. Each
// worker waits for the previous one to keep the commands in order.
[[clang::no_destroy]] std::thread g_worker;

template <typename Task>
void RunInBackground(Task task) {
    g_worker = std::thread([previous = std::move(g_worker), task]() mutable {
        if (previous.joinable()) {
            previous.join();
        }
        task();
    });
}

int64_t GetBootId() {
    // KUSER_SHARED_DATA::BootId.
    return *reinterpret_cast<const volatile ULONG*>(0x7FFE02C4);
}

// Returns the zero time if no shutdown is scheduled.
DateTime GetScheduledTime() {
    Schedule schedule;
    if (Wh_GetBinaryValue(kScheduleValue, &schedule, sizeof(schedule)) !=
            sizeof(schedule) ||
        schedule.bootId != GetBootId()) {
        return {};
    }

    DateTime target{TimeSpan{schedule.target}};
    return target > winrt::clock::now() ? target : DateTime{};
}

DWORD RunShutdownCommand(const std::wstring& arguments) {
    WCHAR path[MAX_PATH];
    GetSystemDirectoryW(path, ARRAYSIZE(path));
    wcscat_s(path, L"\\shutdown.exe");

    std::wstring commandLine = L"shutdown.exe " + arguments;
    STARTUPINFOW startupInfo{.cb = sizeof(startupInfo)};
    PROCESS_INFORMATION process;
    if (!CreateProcessW(path, commandLine.data(), nullptr, nullptr, FALSE,
                        CREATE_NO_WINDOW, nullptr, nullptr, &startupInfo,
                        &process)) {
        return GetLastError();
    }
    winrt::handle processHandle{process.hProcess};
    winrt::handle threadHandle{process.hThread};

    DWORD result = ERROR_GEN_FAILURE;
    WaitForSingleObject(process.hProcess, INFINITE);
    GetExitCodeProcess(process.hProcess, &result);

    Wh_Log(L"%s: %u", commandLine.c_str(), result);
    return result;
}

bool CancelScheduledShutdown() {
    DWORD error = RunShutdownCommand(L"/a");
    if (error != ERROR_SUCCESS && error != ERROR_NO_SHUTDOWN_IN_PROGRESS) {
        return false;
    }

    Wh_DeleteValue(kScheduleValue);
    return true;
}

void ScheduleShutdown(DateTime target) {
    auto run = [target] {
        auto delay = std::chrono::ceil<std::chrono::seconds>(
            target - winrt::clock::now());
        return RunShutdownCommand(
            L"/s /t " + std::to_wstring(std::max<int64_t>(delay.count(), 1)));
    };

    DWORD error = run();
    if (error == ERROR_SHUTDOWN_IS_SCHEDULED && CancelScheduledShutdown()) {
        error = run();
    }

    if (error == ERROR_SUCCESS) {
        Schedule schedule{target.time_since_epoch().count(), GetBootId()};
        Wh_SetBinaryValue(kScheduleValue, &schedule, sizeof(schedule));
    }
}

////////////////////////////////////////////////////////////////////////////////
// Local time

TimeSpan GetLocalTimeOfDay(DateTime time) {
    Calendar calendar;
    calendar.ChangeClock(L"24HourClock");
    calendar.SetDateTime(time);
    return std::chrono::hours(calendar.Hour()) +
           std::chrono::minutes(calendar.Minute());
}

DateTime SetLocalTimeOfDay(DateTime date, TimeSpan timeOfDay) {
    auto minutes =
        std::chrono::duration_cast<std::chrono::minutes>(timeOfDay).count();
    Calendar calendar;
    calendar.ChangeClock(L"24HourClock");
    calendar.SetDateTime(date);
    calendar.Hour(minutes / 60);
    calendar.Minute(minutes % 60);
    calendar.Second(0);
    calendar.Nanosecond(0);
    return calendar.GetDateTime();
}

////////////////////////////////////////////////////////////////////////////////
// UI (accessed only from the Start menu UI thread)

[[clang::no_destroy]] winrt::com_ptr<IContextCallback> g_uiContext;

[[clang::no_destroy]] winrt::weak_ref<MenuFlyout> g_menu;
[[clang::no_destroy]] std::vector<MenuFlyoutItem::Click_revoker> g_menuClicks;

[[clang::no_destroy]] Flyout g_picker{nullptr};
[[clang::no_destroy]] Primitives::ButtonBase::Click_revoker g_pickerClick;

void ShowPicker(Button const& powerButton, bool pickDate) {
    const Strings& strings = GetStrings();
    DateTime defaultTarget = winrt::clock::now() + 1h;

    StackPanel panel;
    panel.Spacing(12);

    DatePicker datePicker{nullptr};
    TimePicker timePicker;
    timePicker.HorizontalAlignment(HorizontalAlignment::Stretch);
    if (pickDate) {
        datePicker = DatePicker();
        datePicker.Header(winrt::box_value(strings.date));
        datePicker.MinYear(winrt::clock::now());
        datePicker.MaxYear(winrt::clock::now() + 24h * 366);
        datePicker.Date(defaultTarget);
        panel.Children().Append(datePicker);

        timePicker.Header(winrt::box_value(strings.time));
        timePicker.Time(GetLocalTimeOfDay(defaultTarget));
    } else {
        timePicker.Header(winrt::box_value(strings.hoursAndMinutes));
        timePicker.ClockIdentifier(L"24HourClock");
        timePicker.Time(1h);
    }
    panel.Children().Append(timePicker);

    TextBlock error;
    error.Text(strings.timeNotInFuture);
    error.Visibility(Visibility::Collapsed);
    panel.Children().Append(error);

    Button confirm;
    confirm.Content(winrt::box_value(strings.schedule));
    confirm.HorizontalAlignment(HorizontalAlignment::Stretch);
    panel.Children().Append(confirm);

    g_pickerClick = confirm.Click(
        winrt::auto_revoke, [=](auto const&, auto const&) {
            DateTime target =
                datePicker
                    ? SetLocalTimeOfDay(datePicker.Date(), timePicker.Time())
                    : winrt::clock::now() + timePicker.Time();
            if (target <= winrt::clock::now()) {
                error.Visibility(Visibility::Visible);
                return;
            }

            RunInBackground([target] { ScheduleShutdown(target); });
            g_picker.Hide();
        });

    g_picker = Flyout();
    g_picker.Content(panel);
    g_picker.Placement(Primitives::FlyoutPlacementMode::Top);
    g_picker.ShowAt(powerButton);
}

void ApplyNativeStyle(FrameworkElement const& element, PCWSTR resourceKey) {
    auto resource = Application::Current().Resources().TryLookup(
        winrt::box_value(resourceKey));
    if (auto style = resource.try_as<Style>()) {
        element.Style(style);
    }
}

FontIcon MakeIcon(PCWSTR glyph) {
    FontIcon icon;
    ApplyNativeStyle(icon, L"ContextMenu_FontIconStyle");
    icon.Glyph(glyph);
    return icon;
}

template <typename Handler>
MenuFlyoutItem MakeItem(PCWSTR text, Handler handler) {
    MenuFlyoutItem item;
    ApplyNativeStyle(item, L"DefaultMenuFlyoutItemStyle");
    item.Text(text);
    g_menuClicks.push_back(
        item.Click(winrt::auto_revoke,
                   [handler](auto const&, auto const&) { handler(); }));
    return item;
}

void AddMenuItems(Button const& powerButton, MenuFlyout const& menu) {
    const Strings& strings = GetStrings();
    if (!g_uiContext) {
        winrt::check_hresult(
            CoGetObjectContext(IID_PPV_ARGS(g_uiContext.put())));
    }
    g_menuClicks.clear();
    g_menu = menu;

    auto showPicker = [weakButton =
                           winrt::make_weak(powerButton)](bool pickDate) {
        if (auto button = weakButton.get()) {
            ShowPicker(button, pickDate);
        }
    };

    DateTime scheduledTime = GetScheduledTime();
    bool isScheduled = scheduledTime != DateTime{};

    MenuFlyoutSubItem shutDownIn;
    ApplyNativeStyle(shutDownIn, L"ContextMenu_MenuFlyoutSubItem");
    shutDownIn.Icon(MakeIcon(L"\uE823"));
    winrt::hstring shutDownInText = strings.shutDownIn;
    if (isScheduled) {
        shutDownInText = shutDownInText + L" " +
                         DateTimeFormatter(L"shortdate shorttime")
                             .Format(scheduledTime);
    }
    shutDownIn.Text(shutDownInText);

    const struct {
        PCWSTR text;
        std::chrono::minutes delay;
    } kPresets[] = {
        {strings.minutes15, 15min},
        {strings.minutes30, 30min},
        {strings.hour1, 1h},
        {strings.hours2, 2h},
    };
    for (const auto& preset : kPresets) {
        shutDownIn.Items().Append(MakeItem(preset.text, [delay = preset.delay] {
            DateTime target = winrt::clock::now() + delay;
            RunInBackground([target] { ScheduleShutdown(target); });
        }));
    }
    shutDownIn.Items().Append(
        MakeItem(strings.customDuration, [showPicker] { showPicker(false); }));

    auto shutDownAt =
        MakeItem(strings.shutDownAt, [showPicker] { showPicker(true); });
    shutDownAt.Icon(MakeIcon(L"\uE787"));

    auto items = menu.Items();
    items.Append(MenuFlyoutSeparator());
    items.Append(shutDownIn);
    items.Append(shutDownAt);

    if (isScheduled) {
        auto cancel = MakeItem(strings.cancel,
                               [] { RunInBackground(CancelScheduledShutdown); });
        cancel.Icon(MakeIcon(L"\uE711"));
        items.Append(cancel);
    }
}

// Detaches everything that references the mod's code. The menu is only closed, as
// Start creates a new one each time.
void RemoveUI() {
    try {
        g_menuClicks.clear();
        g_pickerClick.revoke();

        if (g_picker) {
            g_picker.Hide();
            g_picker = nullptr;
        }
        if (auto menu = g_menu.get()) {
            menu.Hide();
        }
        g_menu = nullptr;
    } catch (...) {
        Wh_Log(L"Error %08X", winrt::to_hresult().value);
    }
}

// Runs synchronously, and fails only if the UI thread no longer exists.
void RemoveUIFromUIThread() {
    HRESULT initResult = CoInitializeEx(nullptr, COINIT_MULTITHREADED);

    // The method index (5) is the one C++/WinRT uses for this interface.
    ComCallData data{};
    HRESULT result = g_uiContext->ContextCallback(
        [](ComCallData*) -> HRESULT {
            RemoveUI();
            return S_OK;
        },
        &data, IID_ICallbackWithNoReentrancyToApplicationSTA, 5, nullptr);
    if (FAILED(result)) {
        Wh_Log(L"Error %08X", result);
    }
    g_uiContext = nullptr;

    if (SUCCEEDED(initResult)) {
        CoUninitialize();
    }
}

////////////////////////////////////////////////////////////////////////////////
// Hooks

// Start creates a new power flyout each time it's opened: it adds the native
// items, assigns the flyout to the power button and shows it, all within
// OnShutdownChoicesLoaded. The mod's items are added upon the assignment, so
// that the flyout is measured and positioned with them.
thread_local bool g_loadingShutdownChoices;

using OnShutdownChoicesLoaded_t = void(__cdecl*)(void* pThis);
OnShutdownChoicesLoaded_t OnShutdownChoicesLoaded_Original;
void __cdecl OnShutdownChoicesLoaded_Hook(void* pThis) {
    g_loadingShutdownChoices = true;
    OnShutdownChoicesLoaded_Original(pThis);
    g_loadingShutdownChoices = false;
}

using Button_SetFlyout_t = void(__cdecl*)(void* pThis, void* flyout);
Button_SetFlyout_t Button_SetFlyout_Original;
void __cdecl Button_SetFlyout_Hook(void* pThis, void* flyout) {
    Button_SetFlyout_Original(pThis, flyout);

    if (!g_loadingShutdownChoices) {
        return;
    }

    try {
        winrt::Windows::Foundation::IInspectable buttonObject, flyoutObject;
        winrt::copy_from_abi(buttonObject, pThis);
        winrt::copy_from_abi(flyoutObject, flyout);

        auto button = buttonObject.try_as<Button>();
        auto menu = flyoutObject.try_as<MenuFlyout>();
        if (button && menu) {
            g_loadingShutdownChoices = false;
            AddMenuItems(button, menu);
        }
    } catch (...) {
        Wh_Log(L"Error %08X", winrt::to_hresult().value);
    }
}

std::atomic<bool> g_startDockedHooked;

bool HookStartDocked(HMODULE module) {
    // StartDocked.dll
    WindhawkUtils::SYMBOL_HOOK hooks[] = {
        {
            {LR"(private: void __cdecl StartDocked::PowerOptionsView::OnShutdownChoicesLoaded(void))"},
            &OnShutdownChoicesLoaded_Original,
            OnShutdownChoicesLoaded_Hook,
        },
        {
            {LR"(public: virtual void __cdecl Windows::UI::Xaml::Controls::Button::Flyout::[Windows::UI::Xaml::Controls::IButtonWithFlyout]::set(class Windows::UI::Xaml::Controls::Primitives::FlyoutBase ^))"},
            &Button_SetFlyout_Original,
            Button_SetFlyout_Hook,
        },
    };

    if (!WindhawkUtils::HookSymbols(module, hooks, ARRAYSIZE(hooks))) {
        Wh_Log(L"Unsupported Start menu version");
        return false;
    }

    return true;
}

void HookStartDockedIfLoaded() {
    HMODULE module = GetModuleHandleW(L"StartDocked.dll");
    if (module && !g_startDockedHooked.exchange(true) &&
        HookStartDocked(module)) {
        Wh_ApplyHookOperations();
    }
}

using LoadLibraryExW_t = decltype(&LoadLibraryExW);
LoadLibraryExW_t LoadLibraryExW_Original;
HMODULE WINAPI LoadLibraryExW_Hook(LPCWSTR fileName,
                                   HANDLE file,
                                   DWORD flags) {
    HMODULE module = LoadLibraryExW_Original(fileName, file, flags);
    if (module) {
        HookStartDockedIfLoaded();
    }
    return module;
}

BOOL Wh_ModInit() {
    if (HMODULE module = GetModuleHandleW(L"StartDocked.dll")) {
        g_startDockedHooked = true;
        return HookStartDocked(module);
    }

    auto loadLibraryExW = reinterpret_cast<LoadLibraryExW_t>(GetProcAddress(
        GetModuleHandleW(L"kernelbase.dll"), "LoadLibraryExW"));
    return WindhawkUtils::SetFunctionHook(loadLibraryExW, LoadLibraryExW_Hook,
                                          &LoadLibraryExW_Original);
}

void Wh_ModAfterInit() {
    HookStartDockedIfLoaded();
}

void Wh_ModUninit() {
    if (g_uiContext) {
        RemoveUIFromUIThread();
    }

    if (g_worker.joinable()) {
        g_worker.join();
    }
}

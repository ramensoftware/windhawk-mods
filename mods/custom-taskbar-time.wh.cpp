// ==WindhawkMod==
// @id              custom-taskbar-time
// @name            Свое время на панели задач
// @name:en         Custom taskbar time
// @description     Отдельный часовой пояс и сдвиг времени для панели задач и календаря Windows 11.
// @description:en  A separate time zone and minute offset for the Windows 11 taskbar clock and notification center calendar.
// @version         1.1.0
// @author          Codex
// @github          https://github.com/Relaybench
// @include         explorer.exe
// @include         ShellExperienceHost.exe
// @include         ShellHost.exe
// @architecture    x86-64
// @license         GPL-3.0-only
// ==/WindhawkMod==

// SPDX-License-Identifier: GPL-3.0-only
// Clock refresh integration adapted from Taskbar Clock Customization by m417z.
// https://github.com/ramensoftware/windhawk-mods/blob/fbcec11c935aeb63203a1f4990a4d76c58525c4c/mods/taskbar-clock-customization.wh.cpp

// ==WindhawkModReadme==
/*
# Свое время на панели задач

Откройте настройки мода и укажите часовой пояс и сдвиг в минутах.
Пустой часовой пояс использует настройки Windows. Идентификаторы поясов
можно посмотреть командой `Get-TimeZone -ListAvailable` в PowerShell.

- `Russian Standard Time` — Москва.
- `Tokyo Standard Time` — Токио.
- `UTC+05:30` — фиксированный пояс UTC+5:30.
- Пустой часовой пояс и сдвиг `-20` — местное время на 20 минут назад.

Именованные пояса учитывают сезонный перевод часов. Дата на панели
меняется вместе со временем при переходе через полночь. При опечатке
в названии часового пояса используется местный пояс.

Мод меняет часы панели задач и основные часы календаря, который открывается по клику на панели.
Перевод системных часов для этого не требуется.
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- TimeZone: ""
  $name: Часовой пояс
  $name:en: Time zone
  $description: 'Пусто — системный пояс. Примеры: Russian Standard Time (Москва), Tokyo Standard Time (Токио), UTC+05:30.'
  $description:en: 'Leave blank for the Windows zone. Examples: Russian Standard Time, Tokyo Standard Time, UTC+05:30.'
- OffsetMinutes: 0
  $name: Сдвиг в минутах
  $name:en: Offset in minutes
  $description: 'Сдвиг поверх выбранного пояса. 90 — на 1 ч 30 мин вперёд, -20 — на 20 мин назад. Диапазон от -10080 до 10080.'
  $description:en: 'Offset from the selected zone. Use 90 for 1 h 30 min ahead or -20 for 20 min behind. Range: -10080 to 10080.'
*/
// ==/WindhawkModSettings==

#include <windows.h>
#include <windhawk_utils.h>
#include <algorithm>
#include <atomic>
#include <cstdint>
#include <mutex>
#include <optional>
#include <string>

namespace {

struct ClockSettings {
    std::optional<DYNAMIC_TIME_ZONE_INFORMATION> zone;
    std::optional<int> utcOffsetMinutes;
    int offsetMinutes = 0;
};

ClockSettings clockSettings;
std::mutex settingsMutex;
thread_local const SYSTEMTIME* displayTime = nullptr;
std::atomic_bool clockHooksStarted = false;
bool inExplorer = false;

using RefreshIcon = void(WINAPI*)(void*, void*);
RefreshIcon refreshIcon;
RefreshIcon refreshIcon2;
using GetTooltip = void*(WINAPI*)(void*, void*, void*, void*, void*);
GetTooltip tooltip, tooltipAlt, tooltip2, tooltip2Alt;
decltype(&GetTimeFormatEx) formatTime;
decltype(&GetDateFormatEx) formatDate;
decltype(&LoadLibraryExW) loadLibrary;
decltype(&GetLocalTime) localTime;

using UpdateCalendarClock = void(WINAPI*)(void*, const SYSTEMTIME&, const SYSTEMTIME&, bool);
UpdateCalendarClock updateCalendarClock;

std::optional<int> ParseUtcOffset(const std::wstring& zone) {
    if (_wcsicmp(zone.c_str(), L"UTC") == 0) {
        return 0;
    }
    if (zone.size() != 9 || _wcsnicmp(zone.c_str(), L"UTC", 3) != 0 ||
        (zone[3] != L'+' && zone[3] != L'-') || zone[6] != L':') {
        return std::nullopt;
    }
    for (size_t digit : {4, 5, 7, 8}) {
        if (zone[digit] < L'0' || zone[digit] > L'9') {
            return std::nullopt;
        }
    }
    int hours = (zone[4] - L'0') * 10 + (zone[5] - L'0');
    int minutes = (zone[7] - L'0') * 10 + (zone[8] - L'0');
    if (hours > 23 || minutes > 59) {
        return std::nullopt;
    }
    return (zone[3] == L'-' ? -1 : 1) * (hours * 60 + minutes);
}

std::optional<DYNAMIC_TIME_ZONE_INFORMATION> FindZone(const std::wstring& id) {
    DYNAMIC_TIME_ZONE_INFORMATION zone{};
    for (DWORD i = 0; EnumDynamicTimeZoneInformation(i, &zone) == ERROR_SUCCESS; ++i) {
        if (_wcsicmp(zone.TimeZoneKeyName, id.c_str()) == 0) {
            return zone;
        }
    }
    return std::nullopt;
}

void ReadSettings() {
    ClockSettings loaded;
    PCWSTR value = Wh_GetStringSetting(L"TimeZone");
    std::wstring id(value);
    Wh_FreeStringSetting(value);

    const auto first = id.find_first_not_of(L" \t\r\n");
    if (first != std::wstring::npos) {
        id = id.substr(first, id.find_last_not_of(L" \t\r\n") - first + 1);
        loaded.utcOffsetMinutes = ParseUtcOffset(id);
        if (!loaded.utcOffsetMinutes) {
            loaded.zone = FindZone(id);
        }
        if (!loaded.zone && !loaded.utcOffsetMinutes) {
            Wh_Log(L"Unknown time zone, using Windows local time: %s", id.c_str());
        }
    }
    loaded.offsetMinutes = std::clamp(Wh_GetIntSetting(L"OffsetMinutes"), -10080, 10080);

    std::scoped_lock lock(settingsMutex);
    clockSettings = loaded;
}

bool AddMinutes(SYSTEMTIME& time, int minutes) {
    if (!minutes) {
        return true;
    }
    FILETIME fileTime{};
    if (!SystemTimeToFileTime(&time, &fileTime)) {
        return false;
    }
    ULARGE_INTEGER ticks{};
    ticks.LowPart = fileTime.dwLowDateTime;
    ticks.HighPart = fileTime.dwHighDateTime;
    const auto shifted = static_cast<std::int64_t>(ticks.QuadPart) +
                         static_cast<std::int64_t>(minutes) * 600000000;
    if (shifted < 0) {
        return false;
    }
    ticks.QuadPart = static_cast<ULONGLONG>(shifted);
    fileTime = {ticks.LowPart, ticks.HighPart};
    return FileTimeToSystemTime(&fileTime, &time);
}

std::optional<SYSTEMTIME> GetDisplayTime() {
    ClockSettings settings;
    {
        std::scoped_lock lock(settingsMutex);
        settings = clockSettings;
    }
    if (!settings.zone && !settings.utcOffsetMinutes && !settings.offsetMinutes) {
        return std::nullopt;
    }

    SYSTEMTIME time{};
    int minutes = settings.offsetMinutes;
    if (settings.zone) {
        SYSTEMTIME utc{};
        GetSystemTime(&utc);
        if (!SystemTimeToTzSpecificLocalTimeEx(&*settings.zone, &utc, &time)) {
            return std::nullopt;
        }
    } else if (settings.utcOffsetMinutes) {
        GetSystemTime(&time);
        minutes += *settings.utcOffsetMinutes;
    } else {
        if (localTime) {
            localTime(&time);
        } else {
            GetLocalTime(&time);
        }
    }
    if (!AddMinutes(time, minutes)) {
        return std::nullopt;
    }
    return time;
}

class ScopedClockTime {
  public:
    explicit ScopedClockTime(const SYSTEMTIME* time) : previous_(displayTime) {
        displayTime = time;
    }
    ~ScopedClockTime() { displayTime = previous_; }
    ScopedClockTime(const ScopedClockTime&) = delete;
    ScopedClockTime& operator=(const ScopedClockTime&) = delete;

  private:
    const SYSTEMTIME* previous_;
};

template <RefreshIcon& original>
void WINAPI RefreshIconHook(void* self, void* telemetry) {
    const auto time = GetDisplayTime();
    const ScopedClockTime scope(time ? &*time : nullptr);
    original(self, telemetry);
}

template <GetTooltip& original>
void* WINAPI TooltipHook(void* self, void* result, void* first, void* second,
                         void* telemetry) {
    const ScopedClockTime scope(nullptr);
    return original(self, result, first, second, telemetry);
}

int WINAPI FormatTimeHook(LPCWSTR locale, DWORD flags, const SYSTEMTIME* time,
                          LPCWSTR pattern, LPWSTR output, int length) {
    return formatTime(locale, flags, displayTime ? displayTime : time, pattern,
                      output, length);
}

int WINAPI FormatDateHook(LPCWSTR locale, DWORD flags, const SYSTEMTIME* date,
                          LPCWSTR pattern, LPWSTR output, int length, LPCWSTR calendar) {
    return formatDate(locale, flags, displayTime ? displayTime : date, pattern,
                      output, length, calendar);
}

bool HookSystemTray(HMODULE module) {
    WindhawkUtils::SYMBOL_HOOK systemTrayDllHooks[] = {
        {{LR"(private: void __cdecl winrt::SystemTray::implementation::ClockSystemTrayIconDataModel::RefreshIcon(class SystemTrayTelemetry::ClockUpdate &))"},
         &refreshIcon, RefreshIconHook<refreshIcon>, true},
        {{LR"(private: void __cdecl winrt::SystemTray::implementation::ClockSystemTrayIconDataModel2::RefreshIcon(class SystemTrayTelemetry::ClockUpdate &))"},
         &refreshIcon2, RefreshIconHook<refreshIcon2>, true},
        {{LR"(private: struct winrt::hstring __cdecl winrt::SystemTray::implementation::ClockSystemTrayIconDataModel::GetTimeToolTipString(struct _SYSTEMTIME const &,struct _SYSTEMTIME const &,class SystemTrayTelemetry::ClockUpdate &))"},
         &tooltip, TooltipHook<tooltip>, true},
        {{LR"(private: struct winrt::hstring __cdecl winrt::SystemTray::implementation::ClockSystemTrayIconDataModel::GetTimeToolTipString2(struct _SYSTEMTIME const &,struct _SYSTEMTIME const &,class SystemTrayTelemetry::ClockUpdate &))"},
         &tooltipAlt, TooltipHook<tooltipAlt>, true},
        {{LR"(private: struct winrt::hstring __cdecl winrt::SystemTray::implementation::ClockSystemTrayIconDataModel2::GetTimeToolTipString(struct _SYSTEMTIME const &,struct _SYSTEMTIME const &,class SystemTrayTelemetry::ClockUpdate &))"},
         &tooltip2, TooltipHook<tooltip2>, true},
        {{LR"(private: struct winrt::hstring __cdecl winrt::SystemTray::implementation::ClockSystemTrayIconDataModel2::GetTimeToolTipString2(struct _SYSTEMTIME const &,struct _SYSTEMTIME const &,class SystemTrayTelemetry::ClockUpdate &))"},
         &tooltip2Alt, TooltipHook<tooltip2Alt>, true},
    };
    const WH_HOOK_SYMBOLS_OPTIONS options = {
        .optionsSize = sizeof(options),
        .onlineCacheUrl = L"https://ramensoftware.github.io/windhawk-mod-symbol-cache/taskbar-clock-customization/",
    };
    return WindhawkUtils::HookSymbols(module, systemTrayDllHooks, ARRAYSIZE(systemTrayDllHooks), &options) &&
           (refreshIcon || refreshIcon2);
}

void WINAPI CalendarClockUpdateHook(void* self, const SYSTEMTIME& comparison,
                                   const SYSTEMTIME& utc, bool use24HourTime) {
    const auto time = GetDisplayTime();
    const ScopedClockTime scope(time ? &*time : nullptr);
    updateCalendarClock(self, comparison, utc, use24HourTime);
}

void WINAPI CalendarLocalTimeHook(SYSTEMTIME* output) {
    if (displayTime) {
        *output = *displayTime;
    } else {
        localTime(output);
    }
}

bool HookCalendarClock(HMODULE module) {
    // Update uses GetLocalTime only for the primary clock. Additional clocks
    // use their own zone model and their input UTC time remains untouched.
    WindhawkUtils::SYMBOL_HOOK clockFlyoutExperienceDllHook{
        {L"?Update@ClockViewModel@ViewModels@ClockFlyout@@QE$AAAXAEBU_SYSTEMTIME@@0_N@Z"},
        &updateCalendarClock, CalendarClockUpdateHook,
    };
    const WH_HOOK_SYMBOLS_OPTIONS options = {
        .optionsSize = sizeof(options),
        .noUndecoratedSymbols = TRUE,
    };
    return WindhawkUtils::HookSymbols(module, &clockFlyoutExperienceDllHook, 1, &options);
}

void RefreshClocks() {
    const HWND taskbar = FindWindowW(L"Shell_TrayWnd", nullptr);
    DWORD pid = 0;
    if (!GetWindowThreadProcessId(taskbar, &pid) || pid != GetCurrentProcessId()) {
        return;
    }
    HKEY key{};
    if (RegOpenKeyExW(HKEY_CURRENT_USER, L"Control Panel\\TimeDate\\AdditionalClocks",
                      0, KEY_SET_VALUE, &key) != ERROR_SUCCESS) {
        return;
    }
    // The shell watches this existing key. Notify it without editing clock settings.
    constexpr wchar_t name[] = L"_windhawk-custom-taskbar-time-refresh";
    constexpr wchar_t value[] = L"";
    if (RegSetValueExW(key, name, 0, REG_SZ, reinterpret_cast<const BYTE*>(value),
                       sizeof(value)) == ERROR_SUCCESS) {
        RegDeleteValueW(key, name);
    }
    RegCloseKey(key);
}

HMODULE GetClockModule() {
    return GetModuleHandleW(inExplorer ? L"SystemTray.dll" : L"ClockFlyoutExperience.dll");
}

bool HookClockModule(HMODULE module) {
    return inExplorer ? HookSystemTray(module) : HookCalendarClock(module);
}

void HookClockWhenAvailable(HMODULE module) {
    if (module && module == GetClockModule() && !clockHooksStarted.exchange(true)) {
        if (HookClockModule(module)) {
            Wh_ApplyHookOperations();
        } else {
            Wh_Log(L"Clock symbols unavailable");
        }
    }
}

HMODULE WINAPI LoadLibraryHook(LPCWSTR name, HANDLE file, DWORD flags) {
    const HMODULE module = loadLibrary(name, file, flags);
    HookClockWhenAvailable(module);
    return module;
}

template <typename Api>
bool HookKernelBase(HMODULE module, const char* name, Api hook, Api* original) {
    const auto target = reinterpret_cast<Api>(GetProcAddress(module, name));
    return target && WindhawkUtils::SetFunctionHook(target, hook, original);
}

}  // namespace

BOOL Wh_ModInit() {
    ReadSettings();
    inExplorer = GetModuleHandleW(L"explorer.exe") != nullptr;
    const HMODULE kernelBase = GetModuleHandleW(L"kernelbase.dll");
    if (!kernelBase) {
        return FALSE;
    }
    if (inExplorer) {
        if (!HookKernelBase(kernelBase, "GetTimeFormatEx", FormatTimeHook, &formatTime) ||
            !HookKernelBase(kernelBase, "GetDateFormatEx", FormatDateHook, &formatDate)) {
            return FALSE;
        }
    } else if (!HookKernelBase(kernelBase, "GetLocalTime", CalendarLocalTimeHook, &localTime)) {
        return FALSE;
    }
    if (const HMODULE module = GetClockModule()) {
        clockHooksStarted = true;
        return HookClockModule(module);
    }
    return HookKernelBase(kernelBase, "LoadLibraryExW", LoadLibraryHook, &loadLibrary);
}

void Wh_ModAfterInit() {
    HookClockWhenAvailable(GetClockModule());
    RefreshClocks();
}

void Wh_ModSettingsChanged() {
    ReadSettings();
    RefreshClocks();
}

void Wh_ModUninit() {
    RefreshClocks();
}

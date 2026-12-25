// ==WindhawkMod==
// @id              winx-system-protection
// @name            Restore Points in the Win+X Menu
// @name:pl         Punkty przywracania w menu Win+X
// @description     Add shortcuts to create a restore point and open System Protection in the Windows 11 Win+X menu
// @description:pl  Dodaj do menu Win+X w Windows 11 polecenia tworzenia punktu przywracania i otwierania ustawień ochrony systemu
// @version         1.2.2
// @author          WilluxOne
// @github          https://github.com/WilluxOne
// @license         MIT
// @include         explorer.exe
// @architecture    x86-64
// @compilerOptions -DWIN32_LEAN_AND_MEAN -lcomctl32 -lruntimeobject -lole32 -loleaut32 -lshell32 -lshlwapi -lwtsapi32
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Restore Points in the Win+X Menu

Right-click Start or press **Win+X**. Choose **Create restore point now** to request a timestamped
restore point, or **System Protection settings** to configure your drives. Each command can be
hidden separately.

Creation uses the built-in Windows PowerShell and SystemRestore provider, asks for UAC consent and
checks for a new sequence number. Enable protection first. Windows may limit how often a point can
be created. The mod respects that limit. Disabling notifications hides success messages only.

For the standard Windows 11 x64 menu. The mod reads Windows menu captions from system resources.
Its two commands and messages are available in English and Polish. Automatic mode uses English
outside Polish Windows. If the stock menu cannot be identified, it is left unchanged.

This mod keeps the standard menu and adds a restore workflow with UAC, duplicate request prevention
and verification of the new point. It does not customize the rest of the menu. Avoid combining it
with [Quick Link Menu](https://windhawk.net/mods/quick-link-menu), which rebuilds the same menu
and may remove the two entries.

In Windhawk, open **Settings**, adjust the options and select **Save settings**. Disable the mod to restore the original Windows behavior.

### Preview

Menu excerpt in a standalone XAML test window. Explorer follows the Windows theme.

![Win+X – dark theme](https://raw.githubusercontent.com/WilluxOne/Windhawk-Extensions/3dc7d96c53a3cc98ccce05d48f1cc2f976d2fc51/images/1.2.0/en-dark-winx.png)

![Win+X – light theme](https://raw.githubusercontent.com/WilluxOne/Windhawk-Extensions/3dc7d96c53a3cc98ccce05d48f1cc2f976d2fc51/images/1.2.0/en-light-winx.png)

## Polski

Kliknij Start prawym przyciskiem lub naciśnij **Win+X**. Wybierz **Utwórz punkt przywracania teraz**
i zatwierdź UAC. W **Ustawieniach ochrony systemu** możesz włączyć ochronę dysków. Obie pozycje
można ukrywać niezależnie.

Moduł używa Windows PowerShell i sprawdza numer nowego punktu. Windows może ograniczać częstotliwość
tworzenia punktów. Wyłączenie potwierdzeń pozostawia komunikaty o błędach.

Moduł rozpoznaje standardowe menu Windows 11 x64 po nazwach z zasobów systemowych.
Dodane polecenia i komunikaty są dostępne po polsku i angielsku. Poza polskim systemem tryb
automatyczny wybiera angielski. Nierozpoznane menu pozostaje bez zmian.

Moduł zachowuje standardowe menu. Obsługuje zgodę UAC, zapobiega równoczesnemu tworzeniu punktów
i weryfikuje nowy punkt. Unikaj łączenia go z [Quick Link Menu](https://windhawk.net/mods/quick-link-menu),
który przebudowuje to samo menu i może usunąć dodane wpisy.

W Windhawk otwórz **Ustawienia**, wybierz opcje i kliknij **Zapisz ustawienia**. Wyłączenie modułu przywróci standardowe działanie Windows.

### Podgląd

Fragment menu w osobnym oknie testowym XAML. Kolory menu w Eksploratorze zależą od motywu Windows.

![Win+X – ciemny motyw](https://raw.githubusercontent.com/WilluxOne/Windhawk-Extensions/3dc7d96c53a3cc98ccce05d48f1cc2f976d2fc51/images/1.2.0/pl-dark-winx.png)

![Win+X – jasny motyw](https://raw.githubusercontent.com/WilluxOne/Windhawk-Extensions/3dc7d96c53a3cc98ccce05d48f1cc2f976d2fc51/images/1.2.0/pl-light-winx.png)

Tak wygląda moduł w Eksploratorze Windows 11 w ciemnym motywie.

![Win+X w Eksploratorze Windows](https://raw.githubusercontent.com/WilluxOne/Windhawk-Extensions/3dc7d96c53a3cc98ccce05d48f1cc2f976d2fc51/images/1.2.0/pl-dark-winx-explorer.png)
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- language: auto
  $name: "Language"
  $name:pl: "Język"
  $description: "Changes only the two added commands and their messages. Automatic mode uses Polish on Polish Windows and English elsewhere."
  $description:pl: "Zmienia tylko dwa dodane polecenia i ich komunikaty. Tryb automatyczny wybiera polski w polskim systemie Windows i angielski w pozostałych."
  $options:
  - auto: "Windows language"
  - en: "English"
  - pl: "Polish"
  $options:pl:
  - auto: "Język systemu Windows"
  - en: "Angielski"
  - pl: "Polski"
- create: true
  $name: "Show “Create restore point now”"
  $name:pl: "Pokaż „Utwórz punkt przywracania teraz”"
  $description: "Adds a command to Win+X. Selecting it requests administrator approval. Windows may limit how often you can create points."
  $description:pl: "Dodaje polecenie do Win+X. Po jego wybraniu Windows poprosi o zgodę administratora. System może ograniczyć częstotliwość tworzenia punktów."
- settings: true
  $name: "Show “System Protection settings”"
  $name:pl: "Pokaż „Ustawienia ochrony systemu”"
  $description: "Adds a shortcut to the Windows dialog for managing protection on each drive."
  $description:pl: "Dodaje skrót do okna Windows, w którym możesz włączyć lub skonfigurować ochronę poszczególnych dysków."
- prefix: Win+X
  $name: "Restore point name prefix"
  $name:pl: "Początek nazwy punktu"
  $description: "Enter up to 40 characters. Windows date and time follow the prefix. Leave it empty to use Win+X."
  $description:pl: "Wpisz do 40 znaków. Moduł dopisze datę i godzinę. Puste pole oznacza domyślny prefiks Win+X."
- notify: true
  $name: "Confirm successful creation"
  $name:pl: "Potwierdzaj utworzenie punktu"
  $description: "Show the new restore point number and name. Errors remain visible when this is off."
  $description:pl: "Wyświetla numer i nazwę nowego punktu. Po wyłączeniu nadal zobaczysz komunikaty o błędach."
*/
// ==/WindhawkModSettings==

// The two XAML ShowAt interface slots are documented in CTravkin's
// Quick Link Menu mod (MIT), github.com/ramensoftware/windhawk-mods.
#include <windhawk_utils.h>
#include <shellapi.h>
#include <shlwapi.h>
#include <wtsapi32.h>
#undef GetCurrentTime
#include <atomic>
#include <mutex>
#include <string>
#include <winrt/Windows.Foundation.Collections.h>
#include <winrt/Windows.UI.Xaml.Controls.h>
#include <winrt/Windows.UI.Xaml.Controls.Primitives.h>

namespace controls = winrt::Windows::UI::Xaml::Controls;
namespace primitive = controls::Primitives;
namespace {
HWND tray{};
UINT configure{};
std::atomic<DWORD> uiThread{};
PTP_TIMER startup{};
PTP_WORK pointWork{}, settingsWork{};
std::mutex lifecycleLock;
std::atomic<bool> launching{}, openingSettings{};
bool stopping = false;
unsigned retries{};
// ClearItem releases UI objects on the taskbar thread. Never release XAML from
// a CRT destructor after Explorer has torn down its UI apartment.
[[clang::no_destroy]] controls::MenuFlyout current{nullptr};
[[clang::no_destroy]] controls::MenuFlyoutItem item{nullptr};
[[clang::no_destroy]] controls::MenuFlyoutItem createItem{nullptr};
winrt::event_token click{}, createClick{};
using BasicShow = HRESULT(WINAPI*)(void*, void*);
using OptionsShow = HRESULT(WINAPI*)(void*, void*, void*);
BasicShow basicShow{};
OptionsShow optionsShow{};

void Detach(controls::MenuFlyoutItem& entry, winrt::event_token token) noexcept {
    try {
        if (entry)
            entry.Click(token);
        if (current && entry) {
            uint32_t index{};
            if (current.Items().IndexOf(entry, index))
                current.Items().RemoveAt(index);
        }
    } catch (...) {
        Wh_Log(L"Unable to detach menu item");
    }
    entry = nullptr;
}

void ClearItem() noexcept {
    Detach(createItem, createClick);
    Detach(item, click);
    current = nullptr;
}

bool Polish() {
    WindhawkUtils::StringSetting lang(Wh_GetStringSetting(L"language"));
    if (!*lang.get() || !wcscmp(lang.get(), L"auto"))
        return PRIMARYLANGID(GetUserDefaultUILanguage()) == LANG_POLISH;
    return !wcscmp(lang.get(), L"pl");
}

void LaunchError(bool pl, bool creating) noexcept {
    const wchar_t* text = creating
        ? (pl ? L"Nie udało się uruchomić tworzenia punktu."
              : L"Could not start restore point creation.")
        : (pl ? L"Nie udało się otworzyć ustawień ochrony systemu."
              : L"Could not open System Protection settings.");
    // A modal message loop could outlive the click handler during mod unload.
    wchar_t title[32]{}, message[128]{};
    wcscpy_s(title, pl ? L"Ochrona systemu" : L"System Protection");
    wcscpy_s(message, text);
    DWORD response{};
    if (!WTSSendMessageW(WTS_CURRENT_SERVER_HANDLE, WTS_CURRENT_SESSION, title,
                         static_cast<DWORD>(wcslen(title) * sizeof(wchar_t)), message,
                         static_cast<DWORD>(wcslen(message) * sizeof(wchar_t)),
                         MB_ICONERROR, 30, &response, FALSE))
        Wh_Log(L"%s (notification failed: %lu)", text, GetLastError());
}

void LaunchProtection() noexcept {
    wchar_t file[MAX_PATH]{};
    auto size = GetSystemDirectoryW(file, MAX_PATH);
    if (!size || size >= MAX_PATH || wcscat_s(file, L"\\SystemPropertiesProtection.exe")) {
        LaunchError(Polish(), false);
        return;
    }
    SetLastError(ERROR_SUCCESS);
    auto result = ShellExecuteW(nullptr, L"open", file, nullptr, nullptr, SW_SHOWNORMAL);
    if (reinterpret_cast<INT_PTR>(result) <= 32 && GetLastError() != ERROR_CANCELLED)
        LaunchError(Polish(), false);
}

const wchar_t* CreateLabel(bool pl) {
    return pl ? L"Utwórz punkt przywracania teraz" : L"Create restore point now";
}
const wchar_t* SettingsLabel(bool pl) {
    return pl ? L"Ustawienia ochrony systemu" : L"System Protection settings";
}

// Use only decimal UTF-16 values in the command, even for quoted names.
std::wstring PrefixExpression(const wchar_t* prefix) {
    std::wstring result;
    for (int i = 0; i < 40 && prefix[i]; ++i) {
        wchar_t ch = prefix[i];
        if (ch < 32 || IS_LOW_SURROGATE(ch))
            continue;
        if (IS_HIGH_SURROGATE(ch) && (i == 39 || !IS_LOW_SURROGATE(prefix[i + 1])))
            continue;
        if (!result.empty())
            result += L",";
        result += std::to_wstring(static_cast<unsigned>(ch));
        if (IS_HIGH_SURROGATE(ch)) {
            result += L",";
            result += std::to_wstring(static_cast<unsigned>(prefix[++i]));
        }
    }
    return result.empty() ? L"87,105,110,43,88" : result;
}

std::wstring MakeCommand(bool pl, bool notify, const wchar_t* prefix) {
    std::wstring command =
        LR"PS(-NoLogo -NoProfile -NonInteractive -Command "$prefix=-join [char[]]@()PS";
    command += PrefixExpression(prefix);
    command += pl ? L"); $pl=$true; " : L"); $pl=$false; ";
    command += notify ? L"$notify=$true; " : L"$notify=$false; ";
    command +=
        LR"PS($ErrorActionPreference='Stop'
$notice=New-Object -ComObject WScript.Shell
if ($pl) {
    $title='Ochrona systemu'
    $busy='Tworzenie punktu już trwa.'
    $limit='Sprawdź ochronę dysku i limit częstotliwości.'
    $success='Utworzono punkt przywracania nr '
    $failure='Nie udało się potwierdzić utworzenia punktu.'
} else {
    $title='System Protection'
    $busy='A restore point is already being created.'
    $limit='Check drive protection and the restore point frequency limit.'
    $success='Created restore point #'
    $failure='Could not confirm a new restore point.'
}

$gate=[Threading.Mutex]::new($false,'Local\WinX.CreateRestorePoint')
try { $locked=$gate.WaitOne(0) } catch [Threading.AbandonedMutexException] { $locked=$true }
if (!$locked) {
    $null=$notice.Popup($busy,5,$title,64)
    exit
}
try {
    $name=$prefix+' - '+(Get-Date -Format 'yyyy-MM-dd HH:mm:ss')
    $params=@{Namespace='root/default';ClassName='SystemRestore'}
    $before=@(Get-CimInstance @params | Select-Object -ExpandProperty SequenceNumber)
    $arguments=@{Description=$name;RestorePointType=[uint32]12;EventType=[uint32]100}
    $result=Invoke-CimMethod @params -MethodName CreateRestorePoint -Arguments $arguments
    if ($result.ReturnValue -ne 0) {throw ('Windows: '+$result.ReturnValue)}
    for ($i=0; $i -lt 10; $i++) {
        $point=Get-CimInstance @params | Where-Object { $_.Description -eq $name -and $_.SequenceNumber -notin $before } | Select-Object -First 1
        if ($point) {break}
        Start-Sleep -Seconds 1
    }
    if (!$point) {throw $limit}
    if ($notify) { $null=$notice.Popup(($success+$point.SequenceNumber+[Environment]::NewLine+$name),12,$title,64+65536) }
} catch {
    $null=$notice.Popup(($failure+[Environment]::NewLine+$_.Exception.Message),30,$title,16+65536)
} finally {
    $gate.ReleaseMutex()
    $gate.Dispose()
}")PS";
    return command;
}
void LaunchPoint() noexcept try {
    wchar_t file[MAX_PATH]{};
    auto size = GetSystemDirectoryW(file, MAX_PATH);
    if (!size || size >= MAX_PATH || wcscat_s(file, L"\\WindowsPowerShell\\v1.0\\powershell.exe")) {
        LaunchError(Polish(), true);
        return;
    }
    bool pl = Polish();
    WindhawkUtils::StringSetting prefix(Wh_GetStringSetting(L"prefix"));
    auto command = MakeCommand(pl, Wh_GetIntSetting(L"notify"), prefix.get());
    SetLastError(ERROR_SUCCESS);
    auto result = ShellExecuteW(nullptr, L"runas", file, command.c_str(), nullptr, SW_HIDE);
    if (reinterpret_cast<INT_PTR>(result) <= 32 && GetLastError() != ERROR_CANCELLED)
        LaunchError(pl, true);
} catch (...) {
    Wh_Log(L"Unable to prepare restore point request");
    LaunchError(Polish(), true);
}

void CALLBACK RunCommand(PTP_CALLBACK_INSTANCE, void*, PTP_WORK work) {
    const bool create = work == pointWork;
    // ShellExecute can wait for UAC. Keep it off the taskbar thread.
    HRESULT hr = CoInitializeEx(nullptr, COINIT_APARTMENTTHREADED);
    if (SUCCEEDED(hr) || hr == RPC_E_CHANGED_MODE) {
        if (create)
            LaunchPoint();
        else
            LaunchProtection();
    } else {
        LaunchError(Polish(), create);
    }
    if (SUCCEEDED(hr))
        CoUninitialize();
    (create ? launching : openingSettings) = false;
}

void OpenSettings() {
    std::lock_guard guard(lifecycleLock);
    if (!stopping && settingsWork && !openingSettings.exchange(true))
        SubmitThreadpoolWork(settingsWork);
}

void CreatePoint() {
    std::lock_guard guard(lifecycleLock);
    if (!stopping && pointWork && !launching.exchange(true))
        SubmitThreadpoolWork(pointWork);
}

std::wstring Caption(std::wstring text) {
    std::erase_if(text, [](wchar_t c) {
        return c == L'&' || c == L'_' || c == L'\u200e' || c == L'\u200f';
    });
    // Localized menu labels may append an access key, e.g. "(&S)".
    const size_t n = text.size();
    if (n >= 3 && text[n - 3] == L'(' && text.back() == L')' &&
        iswalpha(text[n - 2])) {
        text.resize(n - 3);
        while (!text.empty() && text.back() == L' ')
            text.pop_back();
    }
    return text;
}

std::wstring StockLabel(int id) {
    wchar_t source[128]{}, text[256]{};
    swprintf_s(source, L"@%%SystemRoot%%\\System32\\twinui.pcshell.dll,-%d", id);
    if (FAILED(SHLoadIndirectString(source, text, ARRAYSIZE(text), nullptr)))
        return {};
    return Caption(text);
}

struct MenuLabels {
    std::wstring system = StockLabel(10915);
    std::wstring disk = StockLabel(10917);
    std::wstring manager = StockLabel(10921);
};

const MenuLabels& StockLabels() {
    static const MenuLabels labels;
    return labels;
}

template <class Interface>
void AddProtection(void* object) noexcept {
    if (GetCurrentThreadId() != uiThread.load())
        return;
    try {
        Interface source{nullptr};
        winrt::copy_from_abi(source, object);
        auto menu = source.template try_as<controls::MenuFlyout>();
        if (!menu || menu.IsOpen())
            return;
        auto rows = menu.Items();
        if (rows.Size() < 12)
            return;
        const auto& labels = StockLabels();
        bool disk = false, manager = false;
        uint32_t position = 0;
        for (uint32_t i = 0; i < rows.Size(); ++i) {
            auto row = rows.GetAt(i).template try_as<controls::MenuFlyoutItem>();
            if (!row)
                continue;
            if (row == item || row == createItem)
                return;
            auto name = Caption(std::wstring(row.Text()));
            if (name.empty())
                continue;
            if (name == labels.system || name == L"System")
                position = i + 1;
            if (name == labels.disk || name == L"Zarządzanie dyskami" || name == L"Disk Management")
                disk = true;
            if (name == labels.manager || name == L"Menedżer zadań" || name == L"Task Manager")
                manager = true;
            if (name == CreateLabel(true) || name == CreateLabel(false) ||
                name == SettingsLabel(true) || name == SettingsLabel(false))
                return;
        }
        if (!position || !disk || !manager)
            return;
        ClearItem();
        const bool settings = Wh_GetIntSetting(L"settings");
        const bool create = Wh_GetIntSetting(L"create");
        if (!settings && !create)
            return;
        current = menu;
        const bool pl = Polish();
        if (settings) {
            item = controls::MenuFlyoutItem();
            item.Text(SettingsLabel(pl));
            click = item.Click([](auto const&, auto const&) { OpenSettings(); });
            rows.InsertAt(position, item);
        }
        if (create) {
            createItem = controls::MenuFlyoutItem();
            createItem.Text(CreateLabel(pl));
            createClick = createItem.Click([](auto const&, auto const&) { CreatePoint(); });
            rows.InsertAt(position, createItem);
        }
    } catch (...) {
        ClearItem();
        Wh_Log(L"Failed to add system protection");
    }
}
HRESULT WINAPI Show(void* object, void* anchor) {
    AddProtection<primitive::IFlyoutBase>(object);
    return basicShow(object, anchor);
}
HRESULT WINAPI ShowOptions(void* object, void* anchor, void* options) {
    AddProtection<primitive::IFlyoutBase5>(object);
    return optionsShow(object, anchor, options);
}
LRESULT CALLBACK TrayProc(HWND hwnd, UINT msg, WPARAM action, LPARAM data, DWORD_PTR) {
    if (msg != configure)
        return DefSubclassProc(hwnd, msg, action, data);
    if (!action) {
        uiThread.store(0);
        ClearItem();
        return 1;
    }
    if (uiThread.load())
        return 1;
    try {
        controls::MenuFlyout sample;
        auto base = sample.as<primitive::IFlyoutBase>();
        auto extra = sample.as<primitive::IFlyoutBase5>();
        auto first = (*reinterpret_cast<BasicShow**>(winrt::get_abi(base)))[14];
        auto second = (*reinterpret_cast<OptionsShow**>(winrt::get_abi(extra)))[12];
        if (!WindhawkUtils::SetFunctionHook(first, Show, &basicShow))
            return -1;
        if (!WindhawkUtils::SetFunctionHook(second, ShowOptions, &optionsShow)) {
            Wh_RemoveFunctionHook(reinterpret_cast<void*>(first));
            Wh_ApplyHookOperations();
            return -1;
        }
        if (!Wh_ApplyHookOperations()) {
            Wh_RemoveFunctionHook(reinterpret_cast<void*>(second));
            Wh_RemoveFunctionHook(reinterpret_cast<void*>(first));
            Wh_ApplyHookOperations();
            return -1;
        }
        uiThread.store(GetCurrentThreadId());
        return 1;
    } catch (...) {
        return 0;
    }
}
void CALLBACK Prepare(PTP_CALLBACK_INSTANCE, void*, PTP_TIMER timer) {
    HWND window = FindWindowW(L"Shell_TrayWnd", nullptr);
    DWORD pid{};
    if (window && GetWindowThreadProcessId(window, &pid) && pid != GetCurrentProcessId())
        return;
    if (window && GetModuleHandleW(L"Windows.UI.Xaml.dll") &&
        WindhawkUtils::SetWindowSubclassFromAnyThread(window, TrayProc, 0)) {
        auto result = SendMessageW(window, configure, 1, 0);
        if (result == 1) {
            tray = window;
            return;
        }
        WindhawkUtils::RemoveWindowSubclassFromAnyThread(window, TrayProc);
        if (result < 0) {
            Wh_Log(L"Win+X menu hook setup failed. The stock menu remains active.");
            return;
        }
    }
    std::lock_guard guard(lifecycleLock);
    if (stopping)
        return;
    if (retries >= 60) {
        Wh_Log(L"Win+X setup stopped after %u retries (taskbar=%p, XAML=%p)",
               retries, window, GetModuleHandleW(L"Windows.UI.Xaml.dll"));
        return;
    }
    LARGE_INTEGER delay{};
    delay.QuadPart = ++retries <= 10 ? -10000000LL : -50000000LL;
    FILETIME due{delay.LowPart, static_cast<DWORD>(delay.HighPart)};
    SetThreadpoolTimer(timer, &due, 0, 0);
}
}  // namespace
BOOL Wh_ModInit() {
    configure = RegisterWindowMessageW(L"Willux.WinX.SystemProtection.Setup");
    if (!configure)
        return FALSE;
    startup = CreateThreadpoolTimer(Prepare, nullptr, nullptr);
    if (!startup)
        return FALSE;
    pointWork = CreateThreadpoolWork(RunCommand, nullptr, nullptr);
    settingsWork = CreateThreadpoolWork(RunCommand, nullptr, nullptr);
    if (!pointWork || !settingsWork) {
        Wh_Log(L"Failed to allocate Win+X command workers");
        if (pointWork)
            CloseThreadpoolWork(pointWork);
        if (settingsWork)
            CloseThreadpoolWork(settingsWork);
        CloseThreadpoolTimer(startup);
        startup = nullptr;
        return FALSE;
    }
    return TRUE;
}
void Wh_ModAfterInit() {
    FILETIME now{};
    SetThreadpoolTimer(startup, &now, 0, 0);
}
void Wh_ModBeforeUninit() {
    {
        // Serialize cancellation with retry scheduling, then drain without the lock.
        std::lock_guard guard(lifecycleLock);
        stopping = true;
        SetThreadpoolTimer(startup, nullptr, 0, 0);
    }
    WaitForThreadpoolTimerCallbacks(startup, TRUE);
    CloseThreadpoolTimer(startup);
    if (tray && IsWindow(tray)) {
        SendMessageW(tray, configure, 0, 0);
        WindhawkUtils::RemoveWindowSubclassFromAnyThread(tray, TrayProc);
    }
}
BOOL Wh_ModSettingsChanged(BOOL* reload) {
    *reload = TRUE;
    return TRUE;
}
void Wh_ModUninit() {
    WaitForThreadpoolWorkCallbacks(pointWork, TRUE);
    WaitForThreadpoolWorkCallbacks(settingsWork, TRUE);
    CloseThreadpoolWork(pointWork);
    CloseThreadpoolWork(settingsWork);
}

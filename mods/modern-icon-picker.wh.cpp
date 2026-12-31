// ==WindhawkMod==
// @id              modern-icon-picker
// @name            Modern Icon Picker (.dll.mun)
// @description     Replaces the Change Icon dialog with a modern, resizable picker supporting .dll.mun files and browsing C:\Windows\SystemResources with descriptions and icon counts
// @version         0.1.6
// @author          Jäkubix
// @github          https://github.com/jakubix30
// @include         explorer.exe
// @include         rundll32.exe
// @compilerOptions -lcomctl32 -lcomdlg32 -ldwmapi -luxtheme -lshlwapi -lgdi32 -luser32 -lversion
// @license         MIT
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Modern Icon Picker (.dll.mun)

Replaces the classic Windows **Change Icon** dialog with a modern,
resizable, dark-mode-aware icon picker that natively supports `.dll.mun` resource
libraries located in `C:\Windows\SystemResources` as well as classic `System32`
icon libraries.

![Modern Icon Picker](https://raw.githubusercontent.com/jakubix30/mods-windhawk/main/icon-picker.jpg)

## Features
- **Full `.dll.mun` support** in both the library sidebar and the file picker
  (`.ico`, `.icl`, `.exe`, `.dll`, `.cpl`, `.dll.mun`, `.mun`).
- **Default location**: `C:\Windows\SystemResources` with background scanning,
  icon counts, and Polish/English descriptions of system icon libraries, plus
  extra `System32` icon files not stored in `.mun` (`setupapi.dll`,
  `inetcpl.cpl`, `taskmgr.exe`, `pifmgr.dll`, `explorer.exe`, `mstsc.exe`,
  `main.cpl`, `mmsys.cpl`, and more).
- **Direct path input**: paste any path (including quoted paths or environment
  variables like `%SystemRoot%`) and press **Enter**. Stub DLLs from `System32`
  (such as `ddores.dll`) are automatically redirected to their full `.dll.mun`
  counterpart when available.
- **Virtualized high-DPI icon grid** (crisp 48 px preview with PNG 256×256
  support) and a one-click **White/Dark grid background toggle** so dark icons
  stay clearly visible.
- **Library search & sorting** by icon count or alphabetically (`A–Z`).
- **Light, Pure White, and Dark themes** (or automatically follow Windows).
- **Automatic PL / EN interface** matching the Windows UI language.
- **Keyboard navigation**: arrows, Home/End, PageUp/PageDown, Enter (OK),
  Escape (Cancel).
- **Optional `.dll.mun` → `System32\*.dll` path mapping** on save for legacy
  compatibility.

## Scope
Injects into `explorer.exe` (file, shortcut, and folder properties) and
`rundll32.exe` (Desktop Icon Settings and Control Panel applets).

## Third-Party File Managers
By default, this mod targets `explorer.exe` and `rundll32.exe`. To use the new
picker in other file managers (such as **XYplorer**, **Directory Opus**, or
**Total Commander**), open the mod's **Advanced** tab in Windhawk and add the
executable name (e.g. `XYplorer.exe`, `dopus.exe`, `TOTALCMD64.EXE`) to
**Custom process inclusion list**.

## Difference from Dialog Modernizer
Unlike **Dialog Modernizer** (a broad WinUI 3 suite that replaces many Windows
dialogs), this mod is a standalone, lightweight native Win32 replacement
dedicated solely to the **Change Icon** (`PickIconDlg`) dialog. Its focus is
browsing and managing system icon libraries: a searchable/sortable sidebar of
`C:\Windows\SystemResources\*.dll.mun` with icon counts and PL/EN descriptions,
extra classic `System32` icon files not stored in `.mun`, automatic stub-DLL →
`.dll.mun` redirection, optional `.dll.mun` → `System32\*.dll` save mapping,
and a one-click white/dark grid background toggle.
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- defaultFolder: C:\Windows\SystemResources
  $name: Default folder
  $name:pl-PL: Domyślny folder
  $description: Default directory scanned for .dll.mun icon libraries
  $description:pl-PL: Domyślny katalog skanowany w poszukiwaniu bibliotek ikon .dll.mun

- pathSaveMode: mun
  $name: Saved path format
  $name:pl-PL: Format zapisywanej ścieżki
  $description: Choose whether to save the direct .dll.mun path or map it to %SystemRoot%\System32\*.dll when available
  $description:pl-PL: Wybierz czy zapisywać bezpośrednio ścieżkę .dll.mun, czy mapować ją na %SystemRoot%\System32\*.dll (gdy istnieje)
  $options:
    - mun: Direct .dll.mun path (C:\Windows\SystemResources\...)
    - dll: Map to %SystemRoot%\System32\*.dll when present

- language: auto
  $name: Language
  $name:pl-PL: Język
  $options:
    - auto: Auto (Windows UI language)
    - pl: Polski
    - en: English

- theme: auto
  $name: Theme
  $name:pl-PL: Motyw
  $options:
    - auto: Auto (follow Windows)
    - light: Light
    - white: Pure white (all white)
    - dark: Dark

- showEmptyLibraries: false
  $name: Show libraries with 0 icons
  $name:pl-PL: Pokazuj biblioteki bez ikon (0 ikon)
*/
// ==/WindhawkModSettings==

#include <windhawk_utils.h>

#include <windows.h>
#include <windowsx.h>
#include <commctrl.h>
#include <commdlg.h>
#include <dwmapi.h>
#include <shlwapi.h>
#include <uxtheme.h>

#include <algorithm>
#include <atomic>
#include <cwctype>
#include <map>
#include <mutex>
#include <string>
#include <vector>

extern "C" IMAGE_DOS_HEADER __ImageBase;

static constexpr const wchar_t* kDlgClass = L"ModernIconPickerDlgClass";
static constexpr const wchar_t* kGridClass = L"ModernIconPickerGridClass";

static std::atomic<int> g_activePickers{ 0 };
static std::mutex g_openPickersMutex;
static std::vector<HWND> g_openPickers;
static bool g_classesRegistered = false;

#ifndef DWMWA_USE_IMMERSIVE_DARK_MODE
#define DWMWA_USE_IMMERSIVE_DARK_MODE 20
#endif

#ifndef DWMWA_WINDOW_CORNER_PREFERENCE
#define DWMWA_WINDOW_CORNER_PREFERENCE 33
#endif

#ifndef DWMWCP_ROUND
#define DWMWCP_ROUND 2
#endif

// ---------------------------------------------------------------------------
// Settings
// ---------------------------------------------------------------------------

enum class LangMode { Auto, Pl, En };
enum class ThemeMode { Auto, Light, White, Dark };
enum class SaveMode { Mun, Dll };

struct ModSettings {
    std::wstring defaultFolder = L"C:\\Windows\\SystemResources";
    SaveMode pathSaveMode = SaveMode::Mun;
    LangMode language = LangMode::Auto;
    ThemeMode theme = ThemeMode::Auto;
    bool showEmptyLibraries = false;
};

static std::mutex g_settingsMutex;
static ModSettings g_settings;

static std::wstring ExpandEnvPath(const std::wstring& path);

static void LoadSettings() {
    std::lock_guard<std::mutex> lock(g_settingsMutex);

    auto folder = WindhawkUtils::StringSetting::make(L"defaultFolder");
    std::wstring rawFolder = folder.get();
    if (rawFolder.empty()) {
        rawFolder = L"%SystemRoot%\\SystemResources";
    }
    g_settings.defaultFolder = ExpandEnvPath(rawFolder);

    auto saveMode = WindhawkUtils::StringSetting::make(L"pathSaveMode");
    g_settings.pathSaveMode =
        (_wcsicmp(saveMode.get(), L"dll") == 0) ? SaveMode::Dll : SaveMode::Mun;

    auto lang = WindhawkUtils::StringSetting::make(L"language");
    if (_wcsicmp(lang.get(), L"pl") == 0) {
        g_settings.language = LangMode::Pl;
    } else if (_wcsicmp(lang.get(), L"en") == 0) {
        g_settings.language = LangMode::En;
    } else {
        g_settings.language = LangMode::Auto;
    }

    auto theme = WindhawkUtils::StringSetting::make(L"theme");
    if (_wcsicmp(theme.get(), L"dark") == 0) {
        g_settings.theme = ThemeMode::Dark;
    } else if (_wcsicmp(theme.get(), L"white") == 0) {
        g_settings.theme = ThemeMode::White;
    } else if (_wcsicmp(theme.get(), L"light") == 0) {
        g_settings.theme = ThemeMode::Light;
    } else {
        g_settings.theme = ThemeMode::Auto;
    }

    g_settings.showEmptyLibraries = Wh_GetIntSetting(L"showEmptyLibraries") != 0;
}

static ModSettings GetSettingsCopy() {
    std::lock_guard<std::mutex> lock(g_settingsMutex);
    return g_settings;
}

// ---------------------------------------------------------------------------
// Localization (PL / EN)
// ---------------------------------------------------------------------------

struct UiStrings {
    const wchar_t* windowTitle;
    const wchar_t* browseBtn;
    const wchar_t* filterLibsCue;
    const wchar_t* filterIconsCue;
    const wchar_t* sortCount;
    const wchar_t* sortAlpha;
    const wchar_t* bgToLightBtn;
    const wchar_t* bgToDarkBtn;
    const wchar_t* okBtn;
    const wchar_t* cancelBtn;
    const wchar_t* indexLabel;
    const wchar_t* resIdLabel;
    const wchar_t* noIcons;
    const wchar_t* scanning;
    const wchar_t* iconsWord;
    const wchar_t* openFilter;
    const wchar_t* loadError;
    const wchar_t* fallbackDesc;
};

static bool IsPolishUi(LangMode mode) {
    if (mode == LangMode::Pl) return true;
    if (mode == LangMode::En) return false;
    return PRIMARYLANGID(GetUserDefaultUILanguage()) == LANG_POLISH;
}

static const UiStrings& GetStrings(bool polish) {
    static const UiStrings kPl = {
        L"Zmienianie ikony",
        L"Przeglądaj…",
        L"Znajdź bibliotekę...",
        L"Filtruj indeks / ID...",
        L"Ilość ikon",
        L"Alfabetycznie",
        L"Tło: Białe",
        L"Tło: Ciemne",
        L"OK",
        L"Anuluj",
        L"Indeks",
        L"ID",
        L"Brak ikon w tym pliku.",
        L"Skanowanie bibliotek...",
        L"ikon",
        L"Wszystkie pliki ikon (*.dll.mun;*.mun;*.dll;*.exe;*.cpl;*.icl;*.ico)\0"
        L"*.dll.mun;*.mun;*.dll;*.exe;*.cpl;*.icl;*.ico\0"
        L"Biblioteki zasobów MUI (*.dll.mun;*.mun)\0*.dll.mun;*.mun\0"
        L"Biblioteki DLL, programy i aplety (*.dll;*.exe;*.cpl)\0*.dll;*.exe;*.cpl\0"
        L"Ikony i kolekcje (*.ico;*.icl)\0*.ico;*.icl\0"
        L"Wszystkie pliki (*.*)\0*.*\0\0",
        L"Nie udało się wczytać pliku.",
        L"Biblioteka zasobów systemowych"
    };
    static const UiStrings kEn = {
        L"Change Icon",
        L"Browse…",
        L"Find library...",
        L"Filter index / ID...",
        L"Icon count",
        L"Alphabetical",
        L"Bg: White",
        L"Bg: Dark",
        L"OK",
        L"Cancel",
        L"Index",
        L"ID",
        L"No icons found in this file.",
        L"Scanning libraries...",
        L"icons",
        L"All Icon Files (*.dll.mun;*.mun;*.dll;*.exe;*.cpl;*.icl;*.ico)\0"
        L"*.dll.mun;*.mun;*.dll;*.exe;*.cpl;*.icl;*.ico\0"
        L"MUI Resource Files (*.dll.mun;*.mun)\0*.dll.mun;*.mun\0"
        L"Libraries, Programs & CPL (*.dll;*.exe;*.cpl)\0*.dll;*.exe;*.cpl\0"
        L"Icons & Icon Libraries (*.ico;*.icl)\0*.ico;*.icl\0"
        L"All Files (*.*)\0*.*\0\0",
        L"Failed to load file.",
        L"System resource library"
    };
    return polish ? kPl : kEn;
}

// ---------------------------------------------------------------------------
// Theme palette
// ---------------------------------------------------------------------------

struct ThemeColors {
    bool isDark;
    COLORREF windowBg;
    COLORREF panelBg;
    COLORREF inputBg;
    COLORREF border;
    COLORREF text;
    COLORREF textMuted;
    COLORREF hoverBg;
    COLORREF selectBg;
    COLORREF selectBorder;
    COLORREF badgeBg;
    COLORREF badgeText;
    COLORREF accent;
};

static bool IsSystemDarkMode() {
    DWORD value = 1;
    DWORD size = sizeof(value);
    if (RegGetValueW(HKEY_CURRENT_USER,
                     L"Software\\Microsoft\\Windows\\CurrentVersion\\Themes\\Personalize",
                     L"AppsUseLightTheme",
                     RRF_RT_REG_DWORD,
                     nullptr,
                     &value,
                     &size) == ERROR_SUCCESS) {
        return value == 0;
    }
    return false;
}

static ThemeColors GetThemeColors(ThemeMode mode) {
    if (mode == ThemeMode::White) {
        return {
            false,
            RGB(255, 255, 255), // windowBg (pure white)
            RGB(255, 255, 255), // panelBg (pure white)
            RGB(255, 255, 255), // inputBg (pure white)
            RGB(224, 224, 224), // border
            RGB(26, 26, 26),    // text
            RGB(102, 102, 102), // textMuted
            RGB(242, 242, 242), // hoverBg
            RGB(224, 240, 255), // selectBg
            RGB(0, 103, 192),   // selectBorder
            RGB(238, 242, 246), // badgeBg
            RGB(55, 65, 81),    // badgeText
            RGB(0, 103, 192),   // accent
        };
    }

    bool dark = false;
    if (mode == ThemeMode::Dark) dark = true;
    else if (mode == ThemeMode::Light) dark = false;
    else dark = IsSystemDarkMode();

    if (dark) {
        return {
            true,
            RGB(32, 32, 32),    // windowBg
            RGB(43, 43, 43),    // panelBg
            RGB(51, 51, 51),    // inputBg
            RGB(68, 68, 68),    // border
            RGB(240, 240, 240), // text
            RGB(170, 170, 170), // textMuted
            RGB(60, 60, 60),    // hoverBg
            RGB(42, 74, 108),   // selectBg
            RGB(96, 205, 255),  // selectBorder
            RGB(62, 62, 62),    // badgeBg
            RGB(215, 215, 215), // badgeText
            RGB(96, 205, 255),  // accent
        };
    }
    return {
        false,
        RGB(243, 243, 243), // windowBg
        RGB(255, 255, 255), // panelBg
        RGB(255, 255, 255), // inputBg
        RGB(218, 218, 218), // border
        RGB(26, 26, 26),    // text
        RGB(102, 102, 102), // textMuted
        RGB(238, 238, 238), // hoverBg
        RGB(224, 240, 255), // selectBg
        RGB(0, 103, 192),   // selectBorder
        RGB(232, 236, 242), // badgeBg
        RGB(55, 65, 81),    // badgeText
        RGB(0, 103, 192),   // accent
    };
}

// ---------------------------------------------------------------------------
// Utility helpers
// ---------------------------------------------------------------------------

static std::wstring ToLower(std::wstring s) {
    std::transform(s.begin(), s.end(), s.begin(), [](wchar_t c) {
        return static_cast<wchar_t>(std::towlower(c));
    });
    return s;
}

static std::wstring ExpandEnvPath(const std::wstring& path) {
    if (path.empty()) return {};
    DWORD needed = ExpandEnvironmentStringsW(path.c_str(), nullptr, 0);
    if (needed == 0) return path;
    std::wstring result(needed, L'\0');
    ExpandEnvironmentStringsW(path.c_str(), &result[0], needed);
    if (!result.empty() && result.back() == L'\0') result.pop_back();
    return result;
}

static std::wstring GetFileNameOnly(const std::wstring& path) {
    const wchar_t* name = PathFindFileNameW(path.c_str());
    return name ? std::wstring(name) : path;
}

static std::wstring GetDirOnly(const std::wstring& path) {
    std::wstring dir = path;
    if (!dir.empty()) {
        size_t pos = dir.find_last_of(L"\\/");
        if (pos != std::wstring::npos) {
            dir.resize(pos);
        }
    }
    return dir;
}

static bool FileExists(const std::wstring& path) {
    DWORD attr = GetFileAttributesW(path.c_str());
    return attr != INVALID_FILE_ATTRIBUTES && !(attr & FILE_ATTRIBUTE_DIRECTORY);
}

static bool DirExists(const std::wstring& path) {
    DWORD attr = GetFileAttributesW(path.c_str());
    return attr != INVALID_FILE_ATTRIBUTES && (attr & FILE_ATTRIBUTE_DIRECTORY);
}

static bool EndsWithNoCase(const std::wstring& s, const std::wstring& suffix) {
    if (s.size() < suffix.size()) return false;
    return _wcsicmp(s.c_str() + s.size() - suffix.size(), suffix.c_str()) == 0;
}

static std::wstring GetCuratedDescription(const std::wstring& fileNameLower, bool polish) {
    struct Entry {
        const wchar_t* file;
        const wchar_t* pl;
        const wchar_t* en;
    };
    static const Entry kTable[] = {
        { L"imageres.dll.mun", L"System, foldery, dyski, typy plików", L"System, folders, drives, file types" },
        { L"shell32.dll.mun", L"Powłoka Windows, akcje, narzędzia", L"Windows Shell, actions, utilities" },
        { L"ddores.dll.mun", L"Urządzenia, sprzęt, peryferia", L"Devices, hardware, peripherals" },
        { L"mmres.dll.mun", L"Audio, głośniki, mikrofony", L"Audio, speakers, microphones" },
        { L"wmploc.dll.mun", L"Media Player, multimedia", L"Media Player, multimedia" },
        { L"wininet.dll.mun", L"Internet, sieć, przeglądarka", L"Internet, web, browser" },
        { L"netshell.dll.mun", L"Sieć, połączenia, Wi-Fi", L"Network, connections, Wi-Fi" },
        { L"networkexplorer.dll.mun", L"Eksplorator sieci, routery", L"Network Explorer, routers" },
        { L"explorerframe.dll.mun", L"Ramka Eksploratora, nawigacja", L"Explorer Frame, navigation" },
        { L"batmeter.dll.mun", L"Bateria, zasilanie", L"Battery, power status" },
        { L"accessibilitycpl.dll.mun", L"Ułatwienia dostępu", L"Ease of Access" },
        { L"synccenter.dll.mun", L"Centrum synchronizacji", L"Sync Center" },
        { L"moricons.dll.mun", L"Klasyczne ikony Windows/DOS", L"Classic legacy icons" },
        { L"compstui.dll.mun", L"Drukowanie, ustawienia urządzeń", L"Printing, device settings" },
        { L"printui.dll.mun", L"Drukarki i kolejki druku", L"Printers and print queues" },
        { L"prnfldr.dll.mun", L"Folder drukarek", L"Printers folder" },
        { L"fdprint.dll.mun", L"Wyszukiwanie drukarek", L"Printer discovery" },
        { L"usercpl.dll.mun", L"Konta użytkowników", L"User accounts" },
        { L"powercpl.dll.mun", L"Opcje zasilania", L"Power options" },
        { L"themecpl.dll.mun", L"Motywy i personalizacja", L"Themes and personalization" },
        { L"themeui.dll.mun", L"Kompozycje pulpitu", L"Desktop themes UI" },
        { L"sensorscpl.dll.mun", L"Czujniki i lokalizacja", L"Sensors and location" },
        { L"sndvolsso.dll.mun", L"Głośność i mikser audio", L"Volume and audio mixer" },
        { L"actioncentercpl.dll.mun", L"Centrum akcji, zabezpieczenia", L"Action Center, security" },
        { L"firewallcontrolpanel.dll.mun", L"Zapora Windows Defender", L"Windows Defender Firewall" },
        { L"mycomput.dll.mun", L"Ten komputer, dyski", L"This PC, drives" },
        { L"mydocs.dll.mun", L"Folder Dokumenty", L"Documents folder" },
        { L"zipfldr.dll.mun", L"Archiwa i foldery ZIP", L"Compressed ZIP folders" },
        { L"msphotography.dll.mun", L"Zdjęcia i obrazy", L"Photos and images" },
        { L"wiadefui.dll.mun", L"Skanery i aparaty (WIA)", L"Scanners and cameras (WIA)" },
        { L"wiashext.dll.mun", L"Urządzenia obrazowania", L"Imaging devices" },
        { L"wpdshext.dll.mun", L"Urządzenia przenośne, telefony", L"Portable devices, phones" },
        { L"portabledevicestatus.dll.mun", L"Stan urządzeń przenośnych", L"Portable device status" },
        { L"ieframe.dll.mun", L"Ramka przeglądarki IE", L"Browser frame UI" },
        { L"comres.dll.mun", L"Usługi komponentów COM+", L"COM+ component services" },
        { L"comdlg32.dll.mun", L"Standardowe okna dialogowe", L"Common dialogs" },
        { L"mmcndmgr.dll.mun", L"Konsola zarządzania (MMC)", L"Management Console (MMC)" },
        { L"mmcbase.dll.mun", L"Elementy bazowe MMC", L"MMC base elements" },
        { L"dmdskres.dll.mun", L"Zarządzanie dyskami", L"Disk Management" },
        { L"colorui.dll.mun", L"Zarządzanie kolorami", L"Color management" },
        { L"devicecenter.dll.mun", L"Centrum urządzeń", L"Device Center" },
        { L"devicepairing.dll.mun", L"Parowanie Bluetooth / urządzeń", L"Device pairing" },
        { L"devicepairingfolder.dll.mun", L"Folder urządzeń sparowanych", L"Paired devices folder" },
        { L"cryptui.dll.mun", L"Certyfikaty i podpisy", L"Certificates and signatures" },
        { L"crypt32.dll.mun", L"Kryptografia, certyfikaty", L"Cryptography, certificates" },
        { L"certcredprovider.dll.mun", L"Logowanie certyfikatem", L"Certificate sign-in" },
        { L"keymgr.dll.mun", L"Menedżer haseł i kluczy", L"Credential manager" },
        { L"vault.dll.mun", L"Skarbiec poświadczeń", L"Credential vault" },
        { L"connect.dll.mun", L"Łączenie z siecią", L"Network connect UI" },
        { L"onexui.dll.mun", L"Uwierzytelnianie sieciowe 802.1X", L"802.1X network auth" },
        { L"wcnwiz.dll.mun", L"Konfiguracja sieci bezprzewodowej", L"Wireless setup wizard" },
        { L"wlangpui.dll.mun", L"Zasady sieci Wi-Fi", L"Wi-Fi policies" },
        { L"filemgmt.dll.mun", L"Zarządzanie plikami i usługami", L"File and service management" },
        { L"ntshrui.dll.mun", L"Udostępnianie plików i folderów", L"File and folder sharing" },
        { L"srchadmin.dll.mun", L"Indeksowanie i wyszukiwanie", L"Indexing and search" },
        { L"gpedit.dll.mun", L"Edytor zasad grupy", L"Group Policy Editor" },
        { L"wsecedit.dll.mun", L"Zabezpieczenia lokalne", L"Local Security Policy" },
        { L"aclui.dll.mun", L"Uprawnienia i zabezpieczenia", L"Permissions and ACL UI" },
        { L"azroles.dll.mun", L"Role i autoryzacja", L"Authorization roles" },
        { L"rasdlg.dll.mun", L"Połączenia VPN / telefoniczne", L"VPN and dial-up dialogs" },
        { L"rasgcw.dll.mun", L"Kreator połączeń VPN", L"VPN connection wizard" },
        { L"windows.data.pdf.dll.mun", L"Dokumenty PDF", L"PDF documents" },
        { L"pifmgr.dll.mun", L"Klasyczne ikony retro", L"Retro classic icons" },
        { L"setupapi.dll.mun", L"Instalacja sterowników", L"Driver setup" },
        { L"newdev.dll.mun", L"Nowy sprzęt, sterowniki", L"New hardware, drivers" },
        { L"wdc.dll.mun", L"Monitor zasobów i wydajności", L"Resource & performance monitor" },
        { L"mstask.dll.mun", L"Harmonogram zadań", L"Task Scheduler" },
        { L"mstscax.dll.mun", L"Pulpit zdalny (RDP)", L"Remote Desktop (RDP)" },
        { L"remotepg.dll.mun", L"Zdalny dostęp do komputera", L"Remote system settings" },
        { L"imagesp1.dll.mun", L"Dodatkowe ikony systemowe", L"Additional system icons" },
        { L"stobject.dll.mun", L"Ikony zasobnika systemowego", L"Notification tray icons" },
        { L"dsuiext.dll.mun", L"Active Directory / katalogi", L"Active Directory / directory" },
        { L"dsquery.dll.mun", L"Wyszukiwanie w katalogu", L"Directory query" },
        { L"iscsicpl.dll.mun", L"Inicjator iSCSI", L"iSCSI Initiator" },
        { L"sud.dll.mun", L"Oprogramowanie i aktualizacje", L"Software and updates" },
        { L"twinui.dll.mun", L"Interfejs systemu Windows", L"Windows UI components" },
        // Extra classic System32 / Windows icon libraries (not in SystemResources .dll.mun)
        { L"setupapi.dll", L"Menedżer urządzeń, sprzęt, karty, dyski", L"Device Manager, hardware, drives" },
        { L"inetcpl.cpl", L"Opcje internetowe, sieć, zabezpieczenia", L"Internet Options, web, security" },
        { L"taskmgr.exe", L"Menedżer zadań, wydajność, procesy", L"Task Manager, performance, processes" },
        { L"pifmgr.dll", L"Klasyczne ikony retro (Win 95/98)", L"Classic retro icons (Win 95/98)" },
        { L"explorer.exe", L"Eksplorator Windows", L"Windows Explorer" },
        { L"mstsc.exe", L"Pulpit zdalny (RDP)", L"Remote Desktop (RDP)" },
        { L"main.cpl", L"Mysz, klawiatura, kursory", L"Mouse, keyboard, cursors" },
        { L"wmp.dll", L"Windows Media Player", L"Windows Media Player" },
        { L"quartz.dll", L"DirectShow / multimedia", L"DirectShow / multimedia" },
        { L"mmsys.cpl", L"Dźwięk i urządzenia audio", L"Sound and audio devices" },
        { L"devmgr.dll", L"Menedżer urządzeń (dodatkowe)", L"Device Manager (extra)" },
        { L"regedit.exe", L"Edytor rejestru", L"Registry Editor" },
        { L"user32.dll", L"Systemowe ikony ostrzeżeń/pytań", L"System warning/info icons" },
        { L"url.dll", L"Skróty internetowe", L"Internet shortcuts" },
        { L"appwiz.cpl", L"Programy i funkcje", L"Programs and Features" },
    };

    for (const auto& entry : kTable) {
        if (fileNameLower == entry.file) {
            return polish ? entry.pl : entry.en;
        }
    }
    return {};
}

static std::wstring GetFileDescriptionFromVersionInfo(const std::wstring& path) {
    DWORD handle = 0;
    DWORD verSize = GetFileVersionInfoSizeW(path.c_str(), &handle);
    if (verSize == 0) return {};

    std::vector<BYTE> data(verSize);
    if (!GetFileVersionInfoW(path.c_str(), 0, verSize, data.data())) return {};

    struct LANGANDCODEPAGE {
        WORD wLanguage;
        WORD wCodePage;
    };
    LANGANDCODEPAGE* lpTranslate = nullptr;
    UINT cbTranslate = 0;
    if (VerQueryValueW(data.data(), L"\\VarFileInfo\\Translation",
                       reinterpret_cast<LPVOID*>(&lpTranslate), &cbTranslate) &&
        cbTranslate >= sizeof(LANGANDCODEPAGE)) {
        wchar_t subBlock[64];
        wsprintfW(subBlock, L"\\StringFileInfo\\%04x%04x\\FileDescription",
                  lpTranslate[0].wLanguage, lpTranslate[0].wCodePage);
        wchar_t* desc = nullptr;
        UINT descLen = 0;
        if (VerQueryValueW(data.data(), subBlock,
                           reinterpret_cast<LPVOID*>(&desc), &descLen) &&
            desc && descLen > 1) {
            return std::wstring(desc);
        }
    }
    return {};
}

// ---------------------------------------------------------------------------
// PE / ICO resource structures
// ---------------------------------------------------------------------------

#pragma pack(push, 2)
struct GRPICONDIRENTRY {
    BYTE bWidth;
    BYTE bHeight;
    BYTE bColorCount;
    BYTE bReserved;
    WORD wPlanes;
    WORD wBitCount;
    DWORD dwBytesInRes;
    WORD nID;
};

struct GRPICONDIR {
    WORD idReserved;
    WORD idType;
    WORD idCount;
    GRPICONDIRENTRY idEntries[1];
};

struct ICONDIRENTRY_FILE {
    BYTE bWidth;
    BYTE bHeight;
    BYTE bColorCount;
    BYTE bReserved;
    WORD wPlanes;
    WORD wBitCount;
    DWORD dwBytesInRes;
    DWORD dwImageOffset;
};

struct ICONDIR_FILE {
    WORD idReserved;
    WORD idType;
    WORD idCount;
    ICONDIRENTRY_FILE idEntries[1];
};
#pragma pack(pop)

struct IconItem {
    int index = 0;            // 0-based ordinal
    bool isIntRes = false;
    UINT resId = 0;
    std::wstring resName;
    std::wstring sizesText;   // e.g. "16, 32, 48, 256"
    int maxSize = 0;
};

struct LibraryItem {
    std::wstring fullPath;
    std::wstring fileName;
    std::wstring fileNameLower;
    std::wstring description;
    std::wstring descLower;
    int iconCount = 0;
};

static BOOL CALLBACK CountIconResProc(HMODULE, LPCWSTR, LPWSTR, LONG_PTR lParam) {
    (*reinterpret_cast<int*>(lParam))++;
    return TRUE;
}

static int CountIconsInFile(const std::wstring& path) {
    if (EndsWithNoCase(path, L".ico")) {
        return FileExists(path) ? 1 : 0;
    }

    HMODULE hMod = LoadLibraryExW(
        path.c_str(), nullptr,
        LOAD_LIBRARY_AS_DATAFILE | LOAD_LIBRARY_AS_IMAGE_RESOURCE);
    if (!hMod) return 0;

    int count = 0;
    EnumResourceNamesW(hMod, RT_GROUP_ICON, CountIconResProc,
                       reinterpret_cast<LONG_PTR>(&count));

    FreeLibrary(hMod);
    return count;
}

static std::wstring FormatSizes(const std::vector<int>& rawSizes, int& maxOut) {
    std::vector<int> sizes = rawSizes;
    std::sort(sizes.begin(), sizes.end());
    sizes.erase(std::unique(sizes.begin(), sizes.end()), sizes.end());
    maxOut = sizes.empty() ? 0 : sizes.back();
    std::wstring out;
    for (size_t i = 0; i < sizes.size(); ++i) {
        if (i > 0) out += L", ";
        out += std::to_wstring(sizes[i]);
    }
    return out;
}

struct IconEnumCtx {
    HMODULE hMod;
    std::vector<IconItem>* items;
};

static BOOL CALLBACK EnumIconResProc(HMODULE mod, LPCWSTR, LPWSTR lpName, LONG_PTR lParam) {
    auto* c = reinterpret_cast<IconEnumCtx*>(lParam);
    IconItem item;
    item.index = static_cast<int>(c->items->size());
    if (IS_INTRESOURCE(lpName)) {
        item.isIntRes = true;
        item.resId = static_cast<UINT>(reinterpret_cast<ULONG_PTR>(lpName));
    } else {
        item.isIntRes = false;
        item.resName = lpName;
    }

    HRSRC hRes = FindResourceW(mod, lpName, RT_GROUP_ICON);
    if (hRes) {
        HGLOBAL hMem = LoadResource(mod, hRes);
        DWORD size = SizeofResource(mod, hRes);
        if (hMem && size >= sizeof(GRPICONDIR) - sizeof(GRPICONDIRENTRY)) {
            auto* dir = reinterpret_cast<GRPICONDIR*>(LockResource(hMem));
            if (dir && dir->idCount > 0) {
                size_t maxEntries = (size - 6) / sizeof(GRPICONDIRENTRY);
                size_t count = std::min<size_t>(dir->idCount, maxEntries);
                std::vector<int> sizes;
                sizes.reserve(count);
                for (size_t i = 0; i < count; ++i) {
                    int w = dir->idEntries[i].bWidth == 0 ? 256 : dir->idEntries[i].bWidth;
                    sizes.push_back(w);
                }
                item.sizesText = FormatSizes(sizes, item.maxSize);
            }
        }
    }

    c->items->push_back(std::move(item));
    return TRUE;
}

static bool EnumerateFileIcons(const std::wstring& path,
                               HMODULE& outMod,
                               bool& outIsIco,
                               std::vector<IconItem>& outItems) {
    outItems.clear();
    outMod = nullptr;
    outIsIco = false;

    if (!FileExists(path)) return false;

    if (EndsWithNoCase(path, L".ico")) {
        outIsIco = true;
        IconItem item;
        item.index = 0;
        std::vector<int> sizes;

        HANDLE hFile = CreateFileW(path.c_str(), GENERIC_READ, FILE_SHARE_READ,
                                   nullptr, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, nullptr);
        if (hFile != INVALID_HANDLE_VALUE) {
            DWORD fileSize = GetFileSize(hFile, nullptr);
            if (fileSize >= 6 && fileSize <= 16 * 1024 * 1024) {
                std::vector<BYTE> buf(std::min<DWORD>(fileSize, 4096));
                DWORD readBytes = 0;
                if (ReadFile(hFile, buf.data(), static_cast<DWORD>(buf.size()), &readBytes, nullptr) &&
                    readBytes >= 6) {
                    auto* dir = reinterpret_cast<ICONDIR_FILE*>(buf.data());
                    if (dir->idType == 1 && dir->idCount > 0) {
                        size_t avail = (readBytes - 6) / sizeof(ICONDIRENTRY_FILE);
                        size_t count = std::min<size_t>(dir->idCount, avail);
                        for (size_t i = 0; i < count; ++i) {
                            int w = dir->idEntries[i].bWidth == 0 ? 256 : dir->idEntries[i].bWidth;
                            sizes.push_back(w);
                        }
                    }
                }
            }
            CloseHandle(hFile);
        }
        item.sizesText = FormatSizes(sizes, item.maxSize);
        outItems.push_back(std::move(item));
        return true;
    }

    HMODULE hMod = LoadLibraryExW(
        path.c_str(), nullptr,
        LOAD_LIBRARY_AS_DATAFILE | LOAD_LIBRARY_AS_IMAGE_RESOURCE);
    if (!hMod) return false;

    IconEnumCtx ctx{ hMod, &outItems };
    EnumResourceNamesW(hMod, RT_GROUP_ICON, EnumIconResProc,
                       reinterpret_cast<LONG_PTR>(&ctx));

    outMod = hMod;
    return true;
}

static HICON ExtractBestIcon(HMODULE hMod,
                             bool isIco,
                             const std::wstring& filePath,
                             const IconItem& item,
                             int targetSize) {
    if (isIco) {
        return static_cast<HICON>(LoadImageW(
            nullptr, filePath.c_str(), IMAGE_ICON,
            targetSize, targetSize, LR_LOADFROMFILE));
    }

    if (!hMod) return nullptr;

    LPCWSTR resNamePtr = item.isIntRes
        ? MAKEINTRESOURCEW(item.resId)
        : item.resName.c_str();

    HRSRC hRes = FindResourceW(hMod, resNamePtr, RT_GROUP_ICON);
    if (hRes) {
        HGLOBAL hMem = LoadResource(hMod, hRes);
        if (hMem) {
            BYTE* dirBytes = static_cast<BYTE*>(LockResource(hMem));
            if (dirBytes) {
                int iconId = LookupIconIdFromDirectoryEx(
                    dirBytes, TRUE, targetSize, targetSize, LR_DEFAULTCOLOR);
                if (iconId != 0) {
                    HRSRC hIconRes = FindResourceW(hMod, MAKEINTRESOURCEW(iconId), RT_ICON);
                    if (hIconRes) {
                        HGLOBAL hIconMem = LoadResource(hMod, hIconRes);
                        DWORD iconSize = SizeofResource(hMod, hIconRes);
                        if (hIconMem && iconSize > 0) {
                            BYTE* iconBytes = static_cast<BYTE*>(LockResource(hIconMem));
                            if (iconBytes) {
                                HICON hIcon = CreateIconFromResourceEx(
                                    iconBytes, iconSize, TRUE, 0x00030000,
                                    targetSize, targetSize, LR_DEFAULTCOLOR);
                                if (hIcon) return hIcon;
                            }
                        }
                    }
                }
            }
        }
    }

    // Fallback via LoadImageW
    return static_cast<HICON>(LoadImageW(
        hMod, resNamePtr, IMAGE_ICON, targetSize, targetSize, LR_DEFAULTCOLOR));
}

// ---------------------------------------------------------------------------
// Custom Icon Picker Dialog
// ---------------------------------------------------------------------------

enum ControlId {
    IDC_PATH_EDIT = 1001,
    IDC_BROWSE_BTN,
    IDC_LIB_FILTER,
    IDC_LIB_SORT_COMBO,
    IDC_LIB_LIST,
    IDC_ICON_FILTER,
    IDC_BG_TOGGLE_BTN,
    IDC_ICON_GRID,
    IDC_OK_BTN,
    IDC_CANCEL_BTN,
};

enum class LibSortMode { Count, Alpha };

static constexpr UINT WM_APP_SCAN_DONE = WM_APP + 42;

struct ScanContext {
    HWND hDlg = nullptr;
    std::wstring folder;
    bool polish = false;
    bool showEmpty = false;
    std::atomic<bool> cancelled{ false };
    std::vector<LibraryItem> results;
};

struct PickerState {
    HWND hDlg = nullptr;
    HWND hPathEdit = nullptr;
    HWND hBrowseBtn = nullptr;
    HWND hLibFilter = nullptr;
    HWND hLibSortCombo = nullptr;
    HWND hLibList = nullptr;
    HWND hIconFilter = nullptr;
    HWND hBgToggleBtn = nullptr;
    HWND hIconGrid = nullptr;
    HWND hOkBtn = nullptr;
    HWND hCancelBtn = nullptr;

    HFONT hFont = nullptr;
    HFONT hFontBold = nullptr;
    HFONT hFontSmall = nullptr;
    HBRUSH hWindowBgBrush = nullptr;
    HBRUSH hPanelBgBrush = nullptr;
    HBRUSH hInputBgBrush = nullptr;

    ModSettings settings;
    bool polish = false;
    ThemeColors colors{};
    UINT dpi = 96;

    // Layout rects for custom painting (bottom bar / preview)
    RECT rcBottomBar{};
    RECT rcPreviewBox{};

    // Library list
    std::vector<LibraryItem> allLibs;
    std::vector<int> filteredLibs; // indices into allLibs
    LibSortMode libSortMode = LibSortMode::Count;
    bool isScanning = true;
    ScanContext* scanCtx = nullptr;
    HANDLE hScanThread = nullptr;

    // Currently loaded file
    std::wstring currentPath;
    HMODULE hLoadedMod = nullptr;
    bool isIcoFile = false;
    std::vector<IconItem> allIcons;
    std::vector<int> filteredIcons; // indices into allIcons
    bool loadFailed = false;

    // Icon cache for fixed 48 px preview
    int iconSizePx = 48; // fixed logical px before DPI
    int textScalePct = 100; // Windows Accessibility TextScaleFactor (100-225)
    bool lightIconBg = false;
    std::map<int, HICON> iconCache; // keyed by IconItem::index
    HICON hPreviewIcon = nullptr;
    int previewIconIdx = -1;

    // Grid state
    int selectedFilteredPos = 0;
    int hoverFilteredPos = -1;
    int scrollY = 0;
    int wheelRemainder = 0;
    int gridCols = 1;
    int cellW = 72;
    int cellH = 72;

    // Owner modality
    HWND hOwner = nullptr;
    bool ownerWasEnabled = false;
    bool ownerRestored = false;

    // Result
    bool accepted = false;
    std::wstring resultPath;
    int resultIndex = 0;

    void RestoreOwner() {
        if (!ownerRestored && hOwner && ownerWasEnabled && IsWindow(hOwner)) {
            EnableWindow(hOwner, TRUE);
        }
        ownerRestored = true;
    }

    int S(int px) const { return MulDiv(px, static_cast<int>(dpi), 96); }
    int TS(int px) const { return MulDiv(px, static_cast<int>(dpi) * textScalePct, 9600); }

    void ClearIconCache() {
        for (auto& kv : iconCache) {
            if (kv.second) DestroyIcon(kv.second);
        }
        iconCache.clear();
        if (hPreviewIcon) {
            DestroyIcon(hPreviewIcon);
            hPreviewIcon = nullptr;
        }
        previewIconIdx = -1;
    }

    void UnloadCurrentFile() {
        ClearIconCache();
        allIcons.clear();
        filteredIcons.clear();
        if (hLoadedMod) {
            FreeLibrary(hLoadedMod);
            hLoadedMod = nullptr;
        }
        isIcoFile = false;
        loadFailed = false;
        selectedFilteredPos = -1;
        hoverFilteredPos = -1;
        scrollY = 0;
    }

    HICON GetIconForItem(int itemIdx) {
        auto it = iconCache.find(itemIdx);
        if (it != iconCache.end()) return it->second;
        if (itemIdx < 0 || itemIdx >= static_cast<int>(allIcons.size())) return nullptr;
        HICON hIcon = ExtractBestIcon(
            hLoadedMod, isIcoFile, currentPath, allIcons[itemIdx], S(iconSizePx));
        iconCache[itemIdx] = hIcon;
        return hIcon;
    }

    void UpdatePreviewIcon() {
        int wantIdx = -1;
        if (selectedFilteredPos >= 0 &&
            selectedFilteredPos < static_cast<int>(filteredIcons.size())) {
            wantIdx = filteredIcons[selectedFilteredPos];
        }
        if (wantIdx == previewIconIdx) return;
        if (hPreviewIcon) {
            DestroyIcon(hPreviewIcon);
            hPreviewIcon = nullptr;
        }
        previewIconIdx = wantIdx;
        if (wantIdx >= 0 && wantIdx < static_cast<int>(allIcons.size())) {
            hPreviewIcon = ExtractBestIcon(
                hLoadedMod, isIcoFile, currentPath, allIcons[wantIdx], S(48));
        }
    }

    void ApplyIconFilter() {
        wchar_t buf[128] = {};
        if (hIconFilter) GetWindowTextW(hIconFilter, buf, 128);
        std::wstring q = ToLower(buf);

        int prevItemIdx = -1;
        if (selectedFilteredPos >= 0 &&
            selectedFilteredPos < static_cast<int>(filteredIcons.size())) {
            prevItemIdx = filteredIcons[selectedFilteredPos];
        }

        filteredIcons.clear();
        for (size_t i = 0; i < allIcons.size(); ++i) {
            if (q.empty()) {
                filteredIcons.push_back(static_cast<int>(i));
            } else {
                const auto& it = allIcons[i];
                std::wstring idxStr = std::to_wstring(it.index);
                std::wstring idStr = it.isIntRes
                    ? std::to_wstring(it.resId)
                    : ToLower(it.resName);
                if (idxStr.find(q) != std::wstring::npos ||
                    idStr.find(q) != std::wstring::npos) {
                    filteredIcons.push_back(static_cast<int>(i));
                }
            }
        }

        selectedFilteredPos = filteredIcons.empty() ? -1 : 0;
        if (prevItemIdx >= 0) {
            for (size_t i = 0; i < filteredIcons.size(); ++i) {
                if (filteredIcons[i] == prevItemIdx) {
                    selectedFilteredPos = static_cast<int>(i);
                    break;
                }
            }
        }

        hoverFilteredPos = -1;
        scrollY = 0;
        UpdatePreviewIcon();
        UpdateGridScrollbar();
        if (hIconGrid) InvalidateRect(hIconGrid, nullptr, FALSE);
        if (hDlg) InvalidateRect(hDlg, &rcBottomBar, FALSE);
    }

    void LoadIconFile(const std::wstring& rawPath, int selectIndex = 0) {
        std::wstring expanded = ExpandEnvPath(rawPath);
        UnloadCurrentFile();
        currentPath = expanded;

        if (hPathEdit) {
            SetWindowTextW(hPathEdit, currentPath.c_str());
        }

        if (!EnumerateFileIcons(currentPath, hLoadedMod, isIcoFile, allIcons)) {
            loadFailed = true;
        }

        if (hIconFilter) {
            SetWindowTextW(hIconFilter, L"");
        }
        ApplyIconFilter();

        if (!filteredIcons.empty()) {
            selectedFilteredPos = 0;
            for (size_t i = 0; i < filteredIcons.size(); ++i) {
                const auto& item = allIcons[filteredIcons[i]];
                if (selectIndex < 0) {
                    if (item.isIntRes && item.resId == static_cast<UINT>(-selectIndex)) {
                        selectedFilteredPos = static_cast<int>(i);
                        break;
                    }
                } else if (item.index == selectIndex) {
                    selectedFilteredPos = static_cast<int>(i);
                    break;
                }
            }
            UpdatePreviewIcon();
            EnsureSelectionVisible();
        }

        // Sync selection in library list
        if (hLibList) {
            std::wstring lower = ToLower(currentPath);
            int found = LB_ERR;
            for (size_t i = 0; i < filteredLibs.size(); ++i) {
                if (ToLower(allLibs[filteredLibs[i]].fullPath) == lower) {
                    found = static_cast<int>(i);
                    break;
                }
            }
            SendMessageW(hLibList, LB_SETCURSEL, found, 0);
        }

        if (hIconGrid) InvalidateRect(hIconGrid, nullptr, FALSE);
        if (hDlg) InvalidateRect(hDlg, &rcBottomBar, FALSE);
    }

    void SortLibraries() {
        if (libSortMode == LibSortMode::Count) {
            std::sort(allLibs.begin(), allLibs.end(),
                      [](const LibraryItem& a, const LibraryItem& b) {
                          if (a.iconCount != b.iconCount) return a.iconCount > b.iconCount;
                          return a.fileNameLower < b.fileNameLower;
                      });
        } else {
            std::sort(allLibs.begin(), allLibs.end(),
                      [](const LibraryItem& a, const LibraryItem& b) {
                          return a.fileNameLower < b.fileNameLower;
                      });
        }
    }

    void ApplyLibraryFilter() {
        if (!hLibList) return;
        wchar_t buf[128] = {};
        if (hLibFilter) GetWindowTextW(hLibFilter, buf, 128);
        std::wstring q = ToLower(buf);

        filteredLibs.clear();
        SendMessageW(hLibList, WM_SETREDRAW, FALSE, 0);
        SendMessageW(hLibList, LB_RESETCONTENT, 0, 0);

        std::wstring curLower = ToLower(currentPath);
        int selPos = -1;

        for (size_t i = 0; i < allLibs.size(); ++i) {
            const auto& lib = allLibs[i];
            if (q.empty() ||
                lib.fileNameLower.find(q) != std::wstring::npos ||
                lib.descLower.find(q) != std::wstring::npos) {
                filteredLibs.push_back(static_cast<int>(i));
                int lbIdx = static_cast<int>(
                    SendMessageW(hLibList, LB_ADDSTRING, 0, reinterpret_cast<LPARAM>(lib.fileName.c_str())));
                if (ToLower(lib.fullPath) == curLower) {
                    selPos = lbIdx;
                }
            }
        }

        if (selPos >= 0) {
            SendMessageW(hLibList, LB_SETCURSEL, selPos, 0);
        }
        SendMessageW(hLibList, WM_SETREDRAW, TRUE, 0);
        InvalidateRect(hLibList, nullptr, TRUE);
    }

    void RecalcGridMetrics() {
        if (!hIconGrid) return;
        RECT rc{};
        GetClientRect(hIconGrid, &rc);
        int w = rc.right - rc.left;
        int pad = S(10);
        cellW = S(iconSizePx) + S(26);
        cellH = S(iconSizePx) + TS(28);
        gridCols = std::max(1, (w - pad * 2) / cellW);
    }

    int GetGridTotalHeight() const {
        if (filteredIcons.empty()) return 0;
        int rows = (static_cast<int>(filteredIcons.size()) + gridCols - 1) / gridCols;
        return S(10) * 2 + rows * cellH;
    }

    void UpdateGridScrollbar() {
        if (!hIconGrid) return;
        RecalcGridMetrics();
        RECT rc{};
        GetClientRect(hIconGrid, &rc);
        int viewH = std::max(1, static_cast<int>(rc.bottom - rc.top));
        int totalH = GetGridTotalHeight();

        int maxScroll = std::max(0, totalH - viewH);
        scrollY = std::clamp(scrollY, 0, maxScroll);

        SCROLLINFO si{};
        si.cbSize = sizeof(si);
        si.fMask = SIF_RANGE | SIF_PAGE | SIF_POS;
        si.nMin = 0;
        si.nMax = std::max(0, totalH - 1);
        si.nPage = static_cast<UINT>(viewH);
        si.nPos = scrollY;
        SetScrollInfo(hIconGrid, SB_VERT, &si, TRUE);
    }

    void EnsureSelectionVisible() {
        if (!hIconGrid || selectedFilteredPos < 0) return;
        RecalcGridMetrics();
        RECT rc{};
        GetClientRect(hIconGrid, &rc);
        int viewH = rc.bottom - rc.top;
        int row = selectedFilteredPos / gridCols;
        int top = S(10) + row * cellH;
        int bottom = top + cellH;

        if (top < scrollY) {
            scrollY = top;
        } else if (bottom > scrollY + viewH) {
            scrollY = bottom - viewH;
        }
        UpdateGridScrollbar();
    }

    int HitTestGrid(int x, int y) {
        if (!hIconGrid || filteredIcons.empty()) return -1;
        RecalcGridMetrics();
        RECT rc{};
        GetClientRect(hIconGrid, &rc);
        int totalW = gridCols * cellW;
        int startX = std::max(S(10), (static_cast<int>(rc.right - rc.left) - totalW) / 2);
        int adjX = x - startX;
        int adjY = y + scrollY - S(10);
        if (adjX < 0 || adjY < 0) return -1;
        int col = adjX / cellW;
        int row = adjY / cellH;
        if (col < 0 || col >= gridCols) return -1;
        int pos = row * gridCols + col;
        if (pos < 0 || pos >= static_cast<int>(filteredIcons.size())) return -1;
        return pos;
    }

    std::wstring FormatPathForSave(const std::wstring& path) const {
        if (settings.pathSaveMode == SaveMode::Dll &&
            EndsWithNoCase(path, L".dll.mun")) {
            std::wstring name = GetFileNameOnly(path);
            // Strip trailing ".mun"
            if (name.size() > 4) {
                name.resize(name.size() - 4);
            }
            std::wstring winDir = ExpandEnvPath(L"%SystemRoot%");
            std::wstring candidate = winDir + L"\\System32\\" + name;
            if (FileExists(candidate)) {
                return L"%SystemRoot%\\System32\\" + name;
            }
        }
        return path;
    }

    void AcceptSelection() {
        if (selectedFilteredPos >= 0 &&
            selectedFilteredPos < static_cast<int>(filteredIcons.size())) {
            int itemIdx = filteredIcons[selectedFilteredPos];
            resultPath = FormatPathForSave(currentPath);
            resultIndex = allIcons[itemIdx].index;
            accepted = true;
            PostMessageW(hDlg, WM_CLOSE, 0, 0);
        }
    }
};

static std::mutex g_libCacheMutex;
static bool g_libCacheValid = false;
static std::wstring g_libCacheKey;
static std::vector<LibraryItem> g_libCache;

static void InvalidateLibraryCache() {
    std::lock_guard<std::mutex> lock(g_libCacheMutex);
    g_libCacheValid = false;
    g_libCache.clear();
    g_libCacheKey.clear();
}

static std::wstring MakeLibCacheKey(const ModSettings& s, bool polish) {
    return ToLower(s.defaultFolder) + L"|" + (polish ? L"pl" : L"en") +
           L"|" + (s.showEmptyLibraries ? L"1" : L"0");
}

static DWORD WINAPI ScanLibrariesThread(LPVOID lpParam) {
    auto* ctx = static_cast<ScanContext*>(lpParam);
    std::wstring pattern = ctx->folder;
    if (!pattern.empty() && pattern.back() != L'\\' && pattern.back() != L'/') {
        pattern += L'\\';
    }
    pattern += L"*.dll.mun";

    WIN32_FIND_DATAW fd{};
    HANDLE hFind = FindFirstFileW(pattern.c_str(), &fd);
    std::vector<std::wstring> seenBaseNames;
    if (hFind != INVALID_HANDLE_VALUE) {
        do {
            if (ctx->cancelled.load()) break;
            if (fd.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) continue;

            std::wstring fullPath = ctx->folder;
            if (!fullPath.empty() && fullPath.back() != L'\\' && fullPath.back() != L'/') {
                fullPath += L'\\';
            }
            fullPath += fd.cFileName;

            int count = CountIconsInFile(fullPath);
            if (count == 0 && !ctx->showEmpty) continue;

            LibraryItem item;
            item.fullPath = fullPath;
            item.fileName = fd.cFileName;
            item.fileNameLower = ToLower(item.fileName);
            item.iconCount = count;

            item.description = GetCuratedDescription(item.fileNameLower, ctx->polish);
            if (item.description.empty()) {
                item.description = GetFileDescriptionFromVersionInfo(fullPath);
            }
            if (item.description.empty()) {
                item.description = GetStrings(ctx->polish).fallbackDesc;
            }
            item.descLower = ToLower(item.description);

            // Track base name without ".mun" to avoid duplicates with System32 fallback list
            std::wstring base = item.fileNameLower;
            if (base.size() > 4 && base.compare(base.size() - 4, 4, L".mun") == 0) {
                base.resize(base.size() - 4);
            }
            seenBaseNames.push_back(std::move(base));

            ctx->results.push_back(std::move(item));
        } while (FindNextFileW(hFind, &fd));
        FindClose(hFind);
    }

    // Also include notable System32 / Windows icon libraries not present as .dll.mun
    if (!ctx->cancelled.load()) {
        static const wchar_t* kExtraLibs[] = {
            L"%SystemRoot%\\System32\\setupapi.dll",
            L"%SystemRoot%\\System32\\inetcpl.cpl",
            L"%SystemRoot%\\System32\\taskmgr.exe",
            L"%SystemRoot%\\System32\\pifmgr.dll",
            L"%SystemRoot%\\explorer.exe",
            L"%SystemRoot%\\System32\\mstsc.exe",
            L"%SystemRoot%\\System32\\main.cpl",
            L"%SystemRoot%\\System32\\wmp.dll",
            L"%SystemRoot%\\System32\\quartz.dll",
            L"%SystemRoot%\\System32\\mmsys.cpl",
            L"%SystemRoot%\\System32\\devmgr.dll",
            L"%SystemRoot%\\regedit.exe",
            L"%SystemRoot%\\System32\\user32.dll",
            L"%SystemRoot%\\System32\\url.dll",
            L"%SystemRoot%\\System32\\appwiz.cpl",
        };
        for (const wchar_t* raw : kExtraLibs) {
            if (ctx->cancelled.load()) break;
            std::wstring fullPath = ExpandEnvPath(raw);
            if (!FileExists(fullPath)) continue;

            std::wstring fileName = GetFileNameOnly(fullPath);
            std::wstring fileNameLower = ToLower(fileName);
            if (std::find(seenBaseNames.begin(), seenBaseNames.end(), fileNameLower) != seenBaseNames.end()) {
                continue;
            }

            int count = CountIconsInFile(fullPath);
            if (count == 0 && !ctx->showEmpty) continue;

            LibraryItem item;
            item.fullPath = fullPath;
            item.fileName = fileName;
            item.fileNameLower = fileNameLower;
            item.iconCount = count;
            item.description = GetCuratedDescription(fileNameLower, ctx->polish);
            if (item.description.empty()) {
                item.description = GetFileDescriptionFromVersionInfo(fullPath);
            }
            if (item.description.empty()) {
                item.description = GetStrings(ctx->polish).fallbackDesc;
            }
            item.descLower = ToLower(item.description);

            ctx->results.push_back(std::move(item));
        }
    }

    if (!ctx->cancelled.load()) {
        // Sort popular libraries with most icons first, then alphabetically
        std::sort(ctx->results.begin(), ctx->results.end(),
                  [](const LibraryItem& a, const LibraryItem& b) {
                      bool aTop = (a.fileNameLower == L"imageres.dll.mun" ||
                                   a.fileNameLower == L"shell32.dll.mun" ||
                                   a.fileNameLower == L"ddores.dll.mun");
                      bool bTop = (b.fileNameLower == L"imageres.dll.mun" ||
                                   b.fileNameLower == L"shell32.dll.mun" ||
                                   b.fileNameLower == L"ddores.dll.mun");
                      if (aTop != bTop) return aTop;
                      if (aTop && bTop) return a.iconCount > b.iconCount;
                      if ((a.iconCount >= 40) != (b.iconCount >= 40)) {
                          return a.iconCount >= 40;
                      }
                      return a.fileNameLower < b.fileNameLower;
                  });
        PostMessageW(ctx->hDlg, WM_APP_SCAN_DONE, 0, reinterpret_cast<LPARAM>(ctx));
    }
    return 0;
}

// ---------------------------------------------------------------------------
// Drawing helpers
// ---------------------------------------------------------------------------

static void DrawRoundRectFill(HDC hdc, const RECT& rc, int radius,
                              COLORREF fill, COLORREF border, int borderW = 1) {
    HBRUSH hBrush = CreateSolidBrush(fill);
    HPEN hPen = (borderW > 0)
        ? CreatePen(PS_SOLID, borderW, border)
        : static_cast<HPEN>(GetStockObject(NULL_PEN));
    HGDIOBJ oldB = SelectObject(hdc, hBrush);
    HGDIOBJ oldP = SelectObject(hdc, hPen);
    RoundRect(hdc, rc.left, rc.top, rc.right, rc.bottom, radius, radius);
    SelectObject(hdc, oldB);
    SelectObject(hdc, oldP);
    DeleteObject(hBrush);
    if (borderW > 0) DeleteObject(hPen);
}

// ---------------------------------------------------------------------------
// Icon Grid Child Window
// ---------------------------------------------------------------------------

static LRESULT CALLBACK IconGridWndProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    auto* state = reinterpret_cast<PickerState*>(GetWindowLongPtrW(hwnd, GWLP_USERDATA));

    switch (msg) {
        case WM_CREATE: {
            auto* cs = reinterpret_cast<CREATESTRUCTW*>(lParam);
            SetWindowLongPtrW(hwnd, GWLP_USERDATA, reinterpret_cast<LONG_PTR>(cs->lpCreateParams));
            return 0;
        }
        case WM_ERASEBKGND:
            return 1;

        case WM_SIZE:
            if (state) state->UpdateGridScrollbar();
            InvalidateRect(hwnd, nullptr, FALSE);
            return 0;

        case WM_VSCROLL: {
            if (!state) break;
            SCROLLINFO si{};
            si.cbSize = sizeof(si);
            si.fMask = SIF_ALL;
            GetScrollInfo(hwnd, SB_VERT, &si);
            int newPos = si.nPos;
            switch (LOWORD(wParam)) {
                case SB_LINEUP: newPos -= state->cellH / 2; break;
                case SB_LINEDOWN: newPos += state->cellH / 2; break;
                case SB_PAGEUP: newPos -= static_cast<int>(si.nPage); break;
                case SB_PAGEDOWN: newPos += static_cast<int>(si.nPage); break;
                case SB_THUMBTRACK: newPos = si.nTrackPos; break;
                case SB_TOP: newPos = si.nMin; break;
                case SB_BOTTOM: newPos = si.nMax; break;
            }
            int maxScroll = std::max(0, si.nMax - static_cast<int>(si.nPage) + 1);
            state->scrollY = std::clamp(newPos, 0, maxScroll);
            SetScrollPos(hwnd, SB_VERT, state->scrollY, TRUE);
            InvalidateRect(hwnd, nullptr, FALSE);
            return 0;
        }

        case WM_GETDLGCODE:
            return DLGC_WANTARROWS | (wParam == VK_RETURN ? DLGC_WANTMESSAGE : 0);

        case WM_MOUSEWHEEL: {
            if (!state) break;
            state->wheelRemainder += GET_WHEEL_DELTA_WPARAM(wParam);
            int step = state->cellH;
            int deltaScroll = MulDiv(state->wheelRemainder, step, WHEEL_DELTA);
            if (deltaScroll != 0) {
                state->scrollY -= deltaScroll;
                state->wheelRemainder -= MulDiv(deltaScroll, WHEEL_DELTA, step);
                state->UpdateGridScrollbar();
                InvalidateRect(hwnd, nullptr, FALSE);
            }
            return 0;
        }

        case WM_MOUSEMOVE: {
            if (!state) break;
            int pos = state->HitTestGrid(GET_X_LPARAM(lParam), GET_Y_LPARAM(lParam));
            if (pos != state->hoverFilteredPos) {
                state->hoverFilteredPos = pos;
                TRACKMOUSEEVENT tme{ sizeof(tme), TME_LEAVE, hwnd, 0 };
                TrackMouseEvent(&tme);
                InvalidateRect(hwnd, nullptr, FALSE);
            }
            return 0;
        }

        case WM_MOUSELEAVE:
            if (state && state->hoverFilteredPos != -1) {
                state->hoverFilteredPos = -1;
                InvalidateRect(hwnd, nullptr, FALSE);
            }
            return 0;

        case WM_LBUTTONDOWN: {
            if (!state) break;
            SetFocus(hwnd);
            int pos = state->HitTestGrid(GET_X_LPARAM(lParam), GET_Y_LPARAM(lParam));
            if (pos >= 0 && pos != state->selectedFilteredPos) {
                state->selectedFilteredPos = pos;
                state->UpdatePreviewIcon();
                InvalidateRect(hwnd, nullptr, FALSE);
                InvalidateRect(state->hDlg, &state->rcBottomBar, FALSE);
            }
            return 0;
        }

        case WM_LBUTTONDBLCLK: {
            if (!state) break;
            int pos = state->HitTestGrid(GET_X_LPARAM(lParam), GET_Y_LPARAM(lParam));
            if (pos >= 0) {
                state->selectedFilteredPos = pos;
                state->AcceptSelection();
            }
            return 0;
        }

        case WM_KEYDOWN: {
            if (!state || state->filteredIcons.empty()) break;
            int count = static_cast<int>(state->filteredIcons.size());
            int cur = std::max(0, state->selectedFilteredPos);
            int next = cur;
            switch (wParam) {
                case VK_LEFT: next = std::max(0, cur - 1); break;
                case VK_RIGHT: next = std::min(count - 1, cur + 1); break;
                case VK_UP: next = std::max(0, cur - state->gridCols); break;
                case VK_DOWN: next = std::min(count - 1, cur + state->gridCols); break;
                case VK_HOME: next = 0; break;
                case VK_END: next = count - 1; break;
                case VK_PRIOR: next = std::max(0, cur - state->gridCols * 4); break;
                case VK_NEXT: next = std::min(count - 1, cur + state->gridCols * 4); break;
                case VK_RETURN: state->AcceptSelection(); return 0;
                default: return DefWindowProcW(hwnd, msg, wParam, lParam);
            }
            if (next != state->selectedFilteredPos) {
                state->selectedFilteredPos = next;
                state->UpdatePreviewIcon();
                state->EnsureSelectionVisible();
                InvalidateRect(hwnd, nullptr, FALSE);
                InvalidateRect(state->hDlg, &state->rcBottomBar, FALSE);
            }
            return 0;
        }

        case WM_PAINT: {
            PAINTSTRUCT ps{};
            HDC hdc = BeginPaint(hwnd, &ps);
            if (state) {
                RECT rc{};
                GetClientRect(hwnd, &rc);
                int w = rc.right - rc.left;
                int h = rc.bottom - rc.top;

                HDC memDC = CreateCompatibleDC(hdc);
                HBITMAP memBmp = CreateCompatibleBitmap(hdc, w, h);
                HGDIOBJ oldBmp = SelectObject(memDC, memBmp);

                COLORREF gridBg = state->lightIconBg ? RGB(255, 255, 255) : RGB(43, 43, 43);
                COLORREF gridText = state->lightIconBg ? RGB(26, 26, 26) : RGB(240, 240, 240);
                COLORREF gridTextMuted = state->lightIconBg ? RGB(102, 102, 102) : RGB(170, 170, 170);
                COLORREF gridHoverBg = state->lightIconBg ? RGB(238, 238, 238) : RGB(60, 60, 60);
                COLORREF gridHoverBorder = state->lightIconBg ? RGB(210, 210, 210) : RGB(68, 68, 68);
                COLORREF gridSelBg = state->lightIconBg ? RGB(224, 240, 255) : RGB(42, 74, 108);
                COLORREF gridSelBorder = state->lightIconBg ? RGB(0, 103, 192) : RGB(96, 205, 255);

                HBRUSH bgBrush = CreateSolidBrush(gridBg);
                FillRect(memDC, &rc, bgBrush);
                DeleteObject(bgBrush);

                SetBkMode(memDC, TRANSPARENT);
                const auto& str = GetStrings(state->polish);

                if (state->loadFailed || state->filteredIcons.empty()) {
                    SelectObject(memDC, state->hFont);
                    SetTextColor(memDC, gridTextMuted);
                    const wchar_t* msgTxt = state->loadFailed ? str.loadError : str.noIcons;
                    DrawTextW(memDC, msgTxt, -1, &rc, DT_CENTER | DT_VCENTER | DT_SINGLELINE);
                } else {
                    state->RecalcGridMetrics();
                    int totalW = state->gridCols * state->cellW;
                    int startX = std::max(state->S(10), (w - totalW) / 2);
                    int iconDraw = state->S(state->iconSizePx);
                    int radius = state->S(8);
                    int margin = state->S(3);

                    int firstRow = std::max(0, (state->scrollY - state->S(10)) / state->cellH);
                    int lastRow = (state->scrollY + h - state->S(10)) / state->cellH + 1;
                    int totalRows = (static_cast<int>(state->filteredIcons.size()) + state->gridCols - 1) / state->gridCols;
                    lastRow = std::min(totalRows - 1, lastRow);

                    SelectObject(memDC, state->hFontSmall);

                    for (int row = firstRow; row <= lastRow; ++row) {
                        for (int col = 0; col < state->gridCols; ++col) {
                            int pos = row * state->gridCols + col;
                            if (pos >= static_cast<int>(state->filteredIcons.size())) break;

                            int x = startX + col * state->cellW;
                            int y = state->S(10) + row * state->cellH - state->scrollY;

                            RECT cellRc{ x + margin, y + margin,
                                         x + state->cellW - margin, y + state->cellH - margin };

                            bool isSel = (pos == state->selectedFilteredPos);
                            bool isHover = (pos == state->hoverFilteredPos);

                            if (isSel) {
                                DrawRoundRectFill(memDC, cellRc, radius,
                                                  gridSelBg,
                                                  gridSelBorder, 2);
                            } else if (isHover) {
                                DrawRoundRectFill(memDC, cellRc, radius,
                                                  gridHoverBg,
                                                  gridHoverBorder, 1);
                            }

                            int itemIdx = state->filteredIcons[pos];
                            HICON hIcon = state->GetIconForItem(itemIdx);
                            int ix = cellRc.left + ((cellRc.right - cellRc.left) - iconDraw) / 2;
                            int iy = cellRc.top + state->S(6);
                            if (hIcon) {
                                DrawIconEx(memDC, ix, iy, hIcon, iconDraw, iconDraw,
                                           0, nullptr, DI_NORMAL);
                            }

                            RECT txtRc{ cellRc.left + 2, iy + iconDraw + state->S(2),
                                        cellRc.right - 2, cellRc.bottom - 2 };
                            SetTextColor(memDC, isSel ? gridText : gridTextMuted);
                            std::wstring idxStr = std::to_wstring(state->allIcons[itemIdx].index);
                            DrawTextW(memDC, idxStr.c_str(), -1, &txtRc,
                                      DT_CENTER | DT_TOP | DT_SINGLELINE);
                        }
                    }
                }

                // Subtle border
                HPEN pen = CreatePen(PS_SOLID, 1, state->colors.border);
                HGDIOBJ oldP = SelectObject(memDC, pen);
                HGDIOBJ oldB = SelectObject(memDC, GetStockObject(NULL_BRUSH));
                Rectangle(memDC, 0, 0, w, h);
                SelectObject(memDC, oldP);
                SelectObject(memDC, oldB);
                DeleteObject(pen);

                BitBlt(hdc, 0, 0, w, h, memDC, 0, 0, SRCCOPY);
                SelectObject(memDC, oldBmp);
                DeleteObject(memBmp);
                DeleteDC(memDC);
            }
            EndPaint(hwnd, &ps);
            return 0;
        }
    }
    return DefWindowProcW(hwnd, msg, wParam, lParam);
}

// ---------------------------------------------------------------------------
// Main Dialog Window
// ---------------------------------------------------------------------------

static void LayoutControls(PickerState* st) {
    if (!st || !st->hDlg) return;
    RECT rc{};
    GetClientRect(st->hDlg, &rc);
    int w = rc.right - rc.left;
    int h = rc.bottom - rc.top;

    int pad = st->S(12);
    int gap = st->S(8);
    int topH = st->TS(30);
    int bottomH = std::max(st->S(68), st->TS(68));
    int leftW = std::clamp(w * 30 / 100, st->S(240), st->TS(360));
    int browseW = st->TS(110);
    int sortW = st->TS(112);
    int bgBtnW = st->TS(98);
    int filterH = st->TS(26);

    int y = pad;
    // Top bar
    int pathW = std::max(st->S(120), w - pad * 2 - browseW - gap);
    MoveWindow(st->hPathEdit, pad, y + st->S(1), pathW, topH - st->S(2), TRUE);
    MoveWindow(st->hBrowseBtn, pad + pathW + gap, y, browseW, topH, TRUE);

    y += topH + pad;
    int contentH = std::max(st->S(100), h - y - bottomH - pad);

    // Left panel (libraries)
    int libFilterW = std::max(st->S(100), leftW - sortW - gap);
    MoveWindow(st->hLibFilter, pad, y, libFilterW, filterH, TRUE);
    MoveWindow(st->hLibSortCombo, pad + libFilterW + gap, y, sortW, st->S(160), TRUE);
    MoveWindow(st->hLibList, pad, y + filterH + gap, leftW,
               std::max(st->S(50), contentH - filterH - gap), TRUE);

    // Right panel (icons)
    int rightX = pad + leftW + pad;
    int rightW = std::max(st->S(150), w - rightX - pad);
    int iconFilterW = std::max(st->S(80), rightW - bgBtnW - gap);
    MoveWindow(st->hIconFilter, rightX, y, iconFilterW, filterH, TRUE);
    MoveWindow(st->hBgToggleBtn, rightX + iconFilterW + gap, y, bgBtnW, filterH, TRUE);
    MoveWindow(st->hIconGrid, rightX, y + filterH + gap, rightW,
               std::max(st->S(50), contentH - filterH - gap), TRUE);

    // Bottom bar
    st->rcBottomBar = { 0, h - bottomH, w, h };
    int pvSize = st->S(48);
    st->rcPreviewBox = { pad, h - bottomH + (bottomH - pvSize) / 2,
                         pad + pvSize, h - bottomH + (bottomH + pvSize) / 2 };

    int btnW = st->TS(92);
    int btnH = st->TS(32);
    int btnY = h - bottomH + (bottomH - btnH) / 2;
    MoveWindow(st->hCancelBtn, w - pad - btnW, btnY, btnW, btnH, TRUE);
    MoveWindow(st->hOkBtn, w - pad - btnW - gap - btnW, btnY, btnW, btnH, TRUE);

    st->UpdateGridScrollbar();

    // Force clean repaints of owner-drawn / themed controls after resize (prevents smeared badges & buttons)
    if (st->hLibList) InvalidateRect(st->hLibList, nullptr, FALSE);
    if (st->hIconGrid) InvalidateRect(st->hIconGrid, nullptr, FALSE);
    HWND movedCtrls[] = {
        st->hBrowseBtn, st->hLibSortCombo, st->hBgToggleBtn,
        st->hOkBtn, st->hCancelBtn
    };
    for (HWND c : movedCtrls) {
        if (c) InvalidateRect(c, nullptr, TRUE);
    }
    InvalidateRect(st->hDlg, &st->rcBottomBar, FALSE);
    RedrawWindow(st->hDlg, nullptr, nullptr, RDW_INVALIDATE | RDW_ALLCHILDREN);
}

static void DrawLibListItem(PickerState* st, DRAWITEMSTRUCT* dis) {
    if (!st || dis->itemID == static_cast<UINT>(-1)) return;
    if (dis->itemID >= st->filteredLibs.size()) return;

    const auto& lib = st->allLibs[st->filteredLibs[dis->itemID]];
    HDC hdc = dis->hDC;
    RECT rc = dis->rcItem;
    bool isSel = (dis->itemState & ODS_SELECTED) != 0;

    // Double buffer row
    int rw = rc.right - rc.left;
    int rh = rc.bottom - rc.top;
    HDC memDC = CreateCompatibleDC(hdc);
    HBITMAP memBmp = CreateCompatibleBitmap(hdc, rw, rh);
    HGDIOBJ oldBmp = SelectObject(memDC, memBmp);

    RECT local{ 0, 0, rw, rh };
    HBRUSH bgB = CreateSolidBrush(st->colors.panelBg);
    FillRect(memDC, &local, bgB);
    DeleteObject(bgB);

    RECT card{ st->S(4), st->S(2), rw - st->S(4), rh - st->S(2) };
    if (isSel) {
        DrawRoundRectFill(memDC, card, st->S(6),
                          st->colors.selectBg, st->colors.selectBorder, 1);
    }

    SetBkMode(memDC, TRANSPARENT);

    // Count badge on the right
    std::wstring countStr = std::to_wstring(lib.iconCount);
    SelectObject(memDC, st->hFontSmall);
    SIZE sz{};
    GetTextExtentPoint32W(memDC, countStr.c_str(), static_cast<int>(countStr.size()), &sz);
    int badgeW = std::max(st->TS(30), static_cast<int>(sz.cx) + st->S(12));
    int badgeH = st->TS(18);
    RECT badgeRc{ card.right - st->S(8) - badgeW,
                  card.top + st->S(6),
                  card.right - st->S(8),
                  card.top + st->S(6) + badgeH };
    DrawRoundRectFill(memDC, badgeRc, st->S(9),
                      st->colors.badgeBg, 0, 0);
    SetTextColor(memDC, st->colors.badgeText);
    DrawTextW(memDC, countStr.c_str(), -1, &badgeRc,
              DT_CENTER | DT_VCENTER | DT_SINGLELINE);

    // File name
    SelectObject(memDC, st->hFontBold);
    SetTextColor(memDC, st->colors.text);
    RECT nameRc{ card.left + st->S(10), card.top + st->S(4),
                 badgeRc.left - st->S(6), card.top + st->TS(23) };
    DrawTextW(memDC, lib.fileName.c_str(), -1, &nameRc,
              DT_LEFT | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS);

    // Description
    SelectObject(memDC, st->hFontSmall);
    SetTextColor(memDC, st->colors.textMuted);
    RECT descRc{ card.left + st->S(10), card.top + st->TS(23),
                 card.right - st->S(10), card.bottom - st->S(4) };
    DrawTextW(memDC, lib.description.c_str(), -1, &descRc,
              DT_LEFT | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS);

    BitBlt(hdc, rc.left, rc.top, rw, rh, memDC, 0, 0, SRCCOPY);
    SelectObject(memDC, oldBmp);
    DeleteObject(memBmp);
    DeleteDC(memDC);
}

static void HandleBrowse(PickerState* st, const std::wstring& overrideDir = L"") {
    wchar_t fileBuf[MAX_PATH] = {};
    if (overrideDir.empty() && !st->currentPath.empty() && st->currentPath.size() < MAX_PATH) {
        wcscpy_s(fileBuf, st->currentPath.c_str());
    }

    std::wstring initDir = !overrideDir.empty() ? overrideDir : GetDirOnly(st->currentPath);
    if (!DirExists(initDir)) {
        initDir = st->settings.defaultFolder;
    }

    const auto& str = GetStrings(st->polish);
    OPENFILENAMEW ofn{};
    ofn.lStructSize = sizeof(ofn);
    ofn.hwndOwner = st->hDlg;
    ofn.lpstrFilter = str.openFilter;
    ofn.nFilterIndex = 1;
    ofn.lpstrFile = fileBuf;
    ofn.nMaxFile = MAX_PATH;
    ofn.lpstrInitialDir = initDir.c_str();
    ofn.Flags = OFN_FILEMUSTEXIST | OFN_PATHMUSTEXIST | OFN_HIDEREADONLY | OFN_NOCHANGEDIR;

    if (GetOpenFileNameW(&ofn)) {
        std::wstring chosen = fileBuf;
        if (EndsWithNoCase(chosen, L".dll")) {
            std::wstring munCandidate = st->settings.defaultFolder + L"\\" +
                                        GetFileNameOnly(chosen) + L".mun";
            if (FileExists(munCandidate)) {
                chosen = munCandidate;
            }
        }
        st->LoadIconFile(chosen, 0);
    }
}

static std::wstring CleanUserPath(std::wstring p) {
    // Trim leading/trailing whitespace
    while (!p.empty() && (p.front() == L' ' || p.front() == L'\t' || p.front() == L'\r' || p.front() == L'\n')) {
        p.erase(p.begin());
    }
    while (!p.empty() && (p.back() == L' ' || p.back() == L'\t' || p.back() == L'\r' || p.back() == L'\n')) {
        p.pop_back();
    }
    // Strip surrounding quotes (from Windows "Copy as path")
    if (p.size() >= 2 && p.front() == L'"' && p.back() == L'"') {
        p = p.substr(1, p.size() - 2);
    }
    return p;
}

static void OpenPathFromEdit(PickerState* st) {
    if (!st || !st->hPathEdit) return;
    wchar_t pathBuf[MAX_PATH * 2] = {};
    GetWindowTextW(st->hPathEdit, pathBuf, MAX_PATH * 2);
    std::wstring cleaned = CleanUserPath(pathBuf);
    if (cleaned.empty()) return;

    std::wstring expanded = ExpandEnvPath(cleaned);
    if (DirExists(expanded)) {
        HandleBrowse(st, expanded);
        return;
    }

    // Redirect System32 stub DLLs (e.g. ddores.dll with only 5 icons) to their .dll.mun counterpart (151 icons)
    if (EndsWithNoCase(expanded, L".dll")) {
        std::wstring munCandidate = st->settings.defaultFolder + L"\\" +
                                    GetFileNameOnly(expanded) + L".mun";
        if (FileExists(munCandidate)) {
            expanded = munCandidate;
        }
    }

    st->LoadIconFile(expanded, 0);
    if (st->hIconGrid && !st->loadFailed) {
        SetFocus(st->hIconGrid);
    }
}

static UINT SafeGetDpiForWindow(HWND hwnd) {
    using GetDpiForWindow_t = UINT(WINAPI*)(HWND);
    static auto pGetDpiForWindow = reinterpret_cast<GetDpiForWindow_t>(
        GetProcAddress(GetModuleHandleW(L"user32.dll"), "GetDpiForWindow"));
    if (pGetDpiForWindow && hwnd) {
        UINT dpi = pGetDpiForWindow(hwnd);
        if (dpi > 0) return dpi;
    }
    HDC screenDC = GetDC(hwnd);
    UINT dpi = screenDC ? static_cast<UINT>(GetDeviceCaps(screenDC, LOGPIXELSX)) : 96;
    if (screenDC) ReleaseDC(hwnd, screenDC);
    return dpi > 0 ? dpi : 96;
}

static int GetSystemTextScaleFactor() {
    DWORD value = 100;
    DWORD size = sizeof(value);
    if (RegGetValueW(HKEY_CURRENT_USER,
                     L"Software\\Microsoft\\Accessibility",
                     L"TextScaleFactor",
                     RRF_RT_REG_DWORD,
                     nullptr,
                     &value,
                     &size) == ERROR_SUCCESS) {
        return std::clamp(static_cast<int>(value), 100, 225);
    }
    return 100;
}

static void RecreateFonts(PickerState* st) {
    if (st->hFont) DeleteObject(st->hFont);
    if (st->hFontBold) DeleteObject(st->hFontBold);
    if (st->hFontSmall) DeleteObject(st->hFontSmall);

    int fontH = -MulDiv(9 * st->textScalePct, static_cast<int>(st->dpi), 7200);
    int smallH = -MulDiv(8 * st->textScalePct, static_cast<int>(st->dpi), 7200);
    st->hFont = CreateFontW(fontH, 0, 0, 0, FW_NORMAL, FALSE, FALSE, FALSE,
                            DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
                            CLEARTYPE_QUALITY, DEFAULT_PITCH | FF_SWISS, L"Segoe UI");
    st->hFontBold = CreateFontW(fontH, 0, 0, 0, FW_SEMIBOLD, FALSE, FALSE, FALSE,
                                DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
                                CLEARTYPE_QUALITY, DEFAULT_PITCH | FF_SWISS, L"Segoe UI");
    st->hFontSmall = CreateFontW(smallH, 0, 0, 0, FW_NORMAL, FALSE, FALSE, FALSE,
                                 DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
                                 CLEARTYPE_QUALITY, DEFAULT_PITCH | FF_SWISS, L"Segoe UI");
}

static LRESULT CALLBACK DialogWndProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    auto* st = reinterpret_cast<PickerState*>(GetWindowLongPtrW(hwnd, GWLP_USERDATA));

    switch (msg) {
        case WM_CREATE: {
            auto* cs = reinterpret_cast<CREATESTRUCTW*>(lParam);
            st = static_cast<PickerState*>(cs->lpCreateParams);
            SetWindowLongPtrW(hwnd, GWLP_USERDATA, reinterpret_cast<LONG_PTR>(st));
            st->hDlg = hwnd;

            // Per-monitor DPI for the window's actual monitor
            st->dpi = SafeGetDpiForWindow(hwnd);

            // Dark mode + rounded corners
            BOOL dark = st->colors.isDark ? TRUE : FALSE;
            DwmSetWindowAttribute(hwnd, DWMWA_USE_IMMERSIVE_DARK_MODE, &dark, sizeof(dark));
            int corner = DWMWCP_ROUND;
            DwmSetWindowAttribute(hwnd, DWMWA_WINDOW_CORNER_PREFERENCE, &corner, sizeof(corner));

            st->hWindowBgBrush = CreateSolidBrush(st->colors.windowBg);
            st->hPanelBgBrush = CreateSolidBrush(st->colors.panelBg);
            st->hInputBgBrush = CreateSolidBrush(st->colors.inputBg);

            RecreateFonts(st);

            const auto& str = GetStrings(st->polish);
            HINSTANCE hInst = cs->hInstance;

            st->hPathEdit = CreateWindowExW(
                WS_EX_CLIENTEDGE, L"EDIT", L"",
                WS_CHILD | WS_VISIBLE | WS_TABSTOP | ES_AUTOHSCROLL,
                0, 0, 0, 0, hwnd, reinterpret_cast<HMENU>(IDC_PATH_EDIT), hInst, nullptr);

            st->hBrowseBtn = CreateWindowExW(
                0, L"BUTTON", str.browseBtn,
                WS_CHILD | WS_VISIBLE | WS_TABSTOP | BS_PUSHBUTTON,
                0, 0, 0, 0, hwnd, reinterpret_cast<HMENU>(IDC_BROWSE_BTN), hInst, nullptr);

            st->hLibFilter = CreateWindowExW(
                WS_EX_CLIENTEDGE, L"EDIT", L"",
                WS_CHILD | WS_VISIBLE | WS_TABSTOP | ES_AUTOHSCROLL,
                0, 0, 0, 0, hwnd, reinterpret_cast<HMENU>(IDC_LIB_FILTER), hInst, nullptr);
            SendMessageW(st->hLibFilter, EM_SETCUEBANNER, TRUE,
                         reinterpret_cast<LPARAM>(str.filterLibsCue));

            st->hLibSortCombo = CreateWindowExW(
                0, L"COMBOBOX", L"",
                WS_CHILD | WS_VISIBLE | WS_TABSTOP | CBS_DROPDOWNLIST,
                0, 0, 0, 0, hwnd, reinterpret_cast<HMENU>(IDC_LIB_SORT_COMBO), hInst, nullptr);
            SendMessageW(st->hLibSortCombo, CB_ADDSTRING, 0, reinterpret_cast<LPARAM>(str.sortCount));
            SendMessageW(st->hLibSortCombo, CB_ADDSTRING, 0, reinterpret_cast<LPARAM>(str.sortAlpha));
            SendMessageW(st->hLibSortCombo, CB_SETCURSEL, 0, 0);

            st->hLibList = CreateWindowExW(
                WS_EX_CLIENTEDGE, L"LISTBOX", L"",
                WS_CHILD | WS_VISIBLE | WS_TABSTOP | WS_VSCROLL |
                LBS_OWNERDRAWFIXED | LBS_HASSTRINGS | LBS_NOTIFY | LBS_NOINTEGRALHEIGHT,
                0, 0, 0, 0, hwnd, reinterpret_cast<HMENU>(IDC_LIB_LIST), hInst, nullptr);
            SendMessageW(st->hLibList, LB_SETITEMHEIGHT, 0, st->TS(46));

            st->hIconFilter = CreateWindowExW(
                WS_EX_CLIENTEDGE, L"EDIT", L"",
                WS_CHILD | WS_VISIBLE | WS_TABSTOP | ES_AUTOHSCROLL,
                0, 0, 0, 0, hwnd, reinterpret_cast<HMENU>(IDC_ICON_FILTER), hInst, nullptr);
            SendMessageW(st->hIconFilter, EM_SETCUEBANNER, TRUE,
                         reinterpret_cast<LPARAM>(str.filterIconsCue));

            st->hBgToggleBtn = CreateWindowExW(
                0, L"BUTTON", st->lightIconBg ? str.bgToDarkBtn : str.bgToLightBtn,
                WS_CHILD | WS_VISIBLE | WS_TABSTOP | BS_PUSHBUTTON,
                0, 0, 0, 0, hwnd, reinterpret_cast<HMENU>(IDC_BG_TOGGLE_BTN), hInst, nullptr);

            st->hIconGrid = CreateWindowExW(
                0, L"ModernIconPickerGridClass", L"",
                WS_CHILD | WS_VISIBLE | WS_TABSTOP | WS_VSCROLL,
                0, 0, 0, 0, hwnd, reinterpret_cast<HMENU>(IDC_ICON_GRID), hInst, st);

            st->hOkBtn = CreateWindowExW(
                0, L"BUTTON", str.okBtn,
                WS_CHILD | WS_VISIBLE | WS_TABSTOP | BS_DEFPUSHBUTTON,
                0, 0, 0, 0, hwnd, reinterpret_cast<HMENU>(IDC_OK_BTN), hInst, nullptr);

            st->hCancelBtn = CreateWindowExW(
                0, L"BUTTON", str.cancelBtn,
                WS_CHILD | WS_VISIBLE | WS_TABSTOP | BS_PUSHBUTTON,
                0, 0, 0, 0, hwnd, reinterpret_cast<HMENU>(IDC_CANCEL_BTN), hInst, nullptr);

            // Apply fonts & dark explorer theme to native controls
            HWND ctrls[] = {
                st->hPathEdit, st->hBrowseBtn,
                st->hLibFilter, st->hLibSortCombo, st->hLibList,
                st->hIconFilter, st->hBgToggleBtn,
                st->hOkBtn, st->hCancelBtn
            };
            for (HWND c : ctrls) {
                SendMessageW(c, WM_SETFONT, reinterpret_cast<WPARAM>(st->hFont), TRUE);
                if (st->colors.isDark) {
                    SetWindowTheme(c, L"DarkMode_Explorer", nullptr);
                }
            }
            if (st->colors.isDark) {
                SetWindowTheme(st->hLibSortCombo, L"DarkMode_CFD", nullptr);
                SetWindowTheme(st->hIconGrid, L"DarkMode_Explorer", nullptr);
            }

            LayoutControls(st);

            // Populate sidebar from cache or start background scan
            std::wstring cacheKey = MakeLibCacheKey(st->settings, st->polish);
            bool usedCache = false;
            {
                std::lock_guard<std::mutex> lock(g_libCacheMutex);
                if (g_libCacheValid && g_libCacheKey == cacheKey) {
                    st->allLibs = g_libCache;
                    st->isScanning = false;
                    usedCache = true;
                }
            }
            if (usedCache) {
                st->SortLibraries();
                st->ApplyLibraryFilter();
            } else {
                st->scanCtx = new ScanContext();
                st->scanCtx->hDlg = hwnd;
                st->scanCtx->folder = st->settings.defaultFolder;
                st->scanCtx->polish = st->polish;
                st->scanCtx->showEmpty = st->settings.showEmptyLibraries;
                st->hScanThread = CreateThread(nullptr, 0, ScanLibrariesThread, st->scanCtx, 0, nullptr);
            }
            return 0;
        }

        case WM_APP_SCAN_DONE: {
            if (!st) break;
            auto* ctx = reinterpret_cast<ScanContext*>(lParam);
            if (ctx == st->scanCtx) {
                st->allLibs = std::move(ctx->results);
                st->isScanning = false;
                {
                    std::lock_guard<std::mutex> lock(g_libCacheMutex);
                    g_libCache = st->allLibs;
                    g_libCacheKey = MakeLibCacheKey(st->settings, st->polish);
                    g_libCacheValid = true;
                }
                st->SortLibraries();
                st->ApplyLibraryFilter();
                InvalidateRect(hwnd, &st->rcBottomBar, TRUE);
            }
            return 0;
        }

        case DM_GETDEFID:
            return MAKELRESULT(IDC_OK_BTN, DC_HASDEFID);

        case WM_DPICHANGED: {
            if (!st) break;
            UINT newDpi = HIWORD(wParam);
            if (newDpi > 0 && newDpi != st->dpi) {
                st->dpi = newDpi;
                RecreateFonts(st);
                HWND ctrls[] = {
                    st->hPathEdit, st->hBrowseBtn,
                    st->hLibFilter, st->hLibSortCombo, st->hLibList,
                    st->hIconFilter, st->hBgToggleBtn,
                    st->hOkBtn, st->hCancelBtn
                };
                for (HWND c : ctrls) {
                    if (c) SendMessageW(c, WM_SETFONT, reinterpret_cast<WPARAM>(st->hFont), TRUE);
                }
                if (st->hLibList) SendMessageW(st->hLibList, LB_SETITEMHEIGHT, 0, st->TS(46));
                st->ClearIconCache();
                st->UpdatePreviewIcon();
            }
            auto* suggested = reinterpret_cast<RECT*>(lParam);
            if (suggested) {
                SetWindowPos(hwnd, nullptr,
                             suggested->left, suggested->top,
                             suggested->right - suggested->left,
                             suggested->bottom - suggested->top,
                             SWP_NOZORDER | SWP_NOACTIVATE);
            }
            LayoutControls(st);
            if (st->hIconGrid) InvalidateRect(st->hIconGrid, nullptr, FALSE);
            InvalidateRect(hwnd, &st->rcBottomBar, TRUE);
            return 0;
        }

        case WM_GETMINMAXINFO: {
            auto* mmi = reinterpret_cast<MINMAXINFO*>(lParam);
            UINT dpi = st ? st->dpi : 96;
            mmi->ptMinTrackSize.x = MulDiv(680, static_cast<int>(dpi), 96);
            mmi->ptMinTrackSize.y = MulDiv(460, static_cast<int>(dpi), 96);
            return 0;
        }

        case WM_SIZE:
            if (st) LayoutControls(st);
            return 0;

        case WM_CTLCOLOREDIT:
        case WM_CTLCOLORLISTBOX: {
            if (!st) break;
            HDC hdc = reinterpret_cast<HDC>(wParam);
            SetTextColor(hdc, st->colors.text);
            SetBkColor(hdc, st->colors.inputBg);
            return reinterpret_cast<LRESULT>(st->hInputBgBrush);
        }

        case WM_CTLCOLORSTATIC:
        case WM_CTLCOLORBTN: {
            if (!st) break;
            HDC hdc = reinterpret_cast<HDC>(wParam);
            SetTextColor(hdc, st->colors.text);
            SetBkColor(hdc, st->colors.windowBg);
            return reinterpret_cast<LRESULT>(st->hWindowBgBrush);
        }

        case WM_ERASEBKGND: {
            if (!st) break;
            RECT rc{};
            GetClientRect(hwnd, &rc);
            FillRect(reinterpret_cast<HDC>(wParam), &rc, st->hWindowBgBrush);
            return 1;
        }

        case WM_DRAWITEM: {
            auto* dis = reinterpret_cast<DRAWITEMSTRUCT*>(lParam);
            if (st && dis->CtlID == IDC_LIB_LIST) {
                DrawLibListItem(st, dis);
                return TRUE;
            }
            break;
        }

        case WM_MEASUREITEM: {
            auto* mis = reinterpret_cast<MEASUREITEMSTRUCT*>(lParam);
            if (st && mis->CtlID == IDC_LIB_LIST) {
                mis->itemHeight = static_cast<UINT>(st->TS(46));
                return TRUE;
            }
            break;
        }

        case WM_COMMAND: {
            if (!st) break;
            int id = LOWORD(wParam);
            int code = HIWORD(wParam);

            if (id == IDC_BROWSE_BTN && code == BN_CLICKED) {
                HandleBrowse(st);
                return 0;
            }
            if (id == IDC_LIB_FILTER && code == EN_CHANGE) {
                st->ApplyLibraryFilter();
                return 0;
            }
            if (id == IDC_LIB_SORT_COMBO && code == CBN_SELCHANGE) {
                int sel = static_cast<int>(SendMessageW(st->hLibSortCombo, CB_GETCURSEL, 0, 0));
                LibSortMode next = (sel == 1) ? LibSortMode::Alpha : LibSortMode::Count;
                if (next != st->libSortMode) {
                    st->libSortMode = next;
                    st->SortLibraries();
                    st->ApplyLibraryFilter();
                }
                return 0;
            }
            if (id == IDC_ICON_FILTER && code == EN_CHANGE) {
                st->ApplyIconFilter();
                return 0;
            }
            if (id == IDC_LIB_LIST && code == LBN_SELCHANGE) {
                int sel = static_cast<int>(SendMessageW(st->hLibList, LB_GETCURSEL, 0, 0));
                if (sel >= 0 && sel < static_cast<int>(st->filteredLibs.size())) {
                    const auto& lib = st->allLibs[st->filteredLibs[sel]];
                    if (ToLower(lib.fullPath) != ToLower(st->currentPath)) {
                        st->LoadIconFile(lib.fullPath, 0);
                    }
                }
                return 0;
            }
            if (id == IDC_BG_TOGGLE_BTN && code == BN_CLICKED) {
                st->lightIconBg = !st->lightIconBg;
                const auto& str = GetStrings(st->polish);
                SetWindowTextW(st->hBgToggleBtn,
                               st->lightIconBg ? str.bgToDarkBtn : str.bgToLightBtn);
                InvalidateRect(st->hIconGrid, nullptr, FALSE);
                InvalidateRect(hwnd, &st->rcBottomBar, FALSE);
                return 0;
            }
            if (id == IDC_OK_BTN && code == BN_CLICKED) {
                if (GetFocus() == st->hPathEdit) {
                    OpenPathFromEdit(st);
                    return 0;
                }
                st->AcceptSelection();
                return 0;
            }
            if (id == IDC_CANCEL_BTN && code == BN_CLICKED) {
                PostMessageW(hwnd, WM_CLOSE, 0, 0);
                return 0;
            }
            break;
        }

        case WM_PAINT: {
            PAINTSTRUCT ps{};
            HDC hdc = BeginPaint(hwnd, &ps);
            if (st) {
                int bw = st->rcBottomBar.right - st->rcBottomBar.left;
                int bh = st->rcBottomBar.bottom - st->rcBottomBar.top;
                if (bw > 0 && bh > 0) {
                    HDC memDC = CreateCompatibleDC(hdc);
                    HBITMAP memBmp = CreateCompatibleBitmap(hdc, bw, bh);
                    HGDIOBJ oldBmp = SelectObject(memDC, memBmp);

                    RECT localBar{ 0, 0, bw, bh };
                    FillRect(memDC, &localBar, st->hWindowBgBrush);

                    // Bottom bar separator
                    HPEN sep = CreatePen(PS_SOLID, 1, st->colors.border);
                    HGDIOBJ oldP = SelectObject(memDC, sep);
                    MoveToEx(memDC, 0, 0, nullptr);
                    LineTo(memDC, bw, 0);
                    SelectObject(memDC, oldP);
                    DeleteObject(sep);

                    // Preview box (honors light/dark icon background toggle)
                    RECT localPreview{
                        st->rcPreviewBox.left,
                        st->rcPreviewBox.top - st->rcBottomBar.top,
                        st->rcPreviewBox.right,
                        st->rcPreviewBox.bottom - st->rcBottomBar.top
                    };
                    COLORREF previewBg = st->lightIconBg ? RGB(255, 255, 255) : RGB(43, 43, 43);
                    DrawRoundRectFill(memDC, localPreview, st->S(8),
                                      previewBg, st->colors.border, 1);
                    if (st->hPreviewIcon) {
                        int px = localPreview.left +
                                 ((localPreview.right - localPreview.left) - st->S(36)) / 2;
                        int py = localPreview.top +
                                 ((localPreview.bottom - localPreview.top) - st->S(36)) / 2;
                        DrawIconEx(memDC, px, py, st->hPreviewIcon,
                                   st->S(36), st->S(36), 0, nullptr, DI_NORMAL);
                    }

                    // Bottom bar info text
                    const auto& str = GetStrings(st->polish);
                    SetBkMode(memDC, TRANSPARENT);
                    int textX = localPreview.right + st->S(12);
                    int textRight = bw - st->TS(220);

                    RECT titleRc{ textX, st->TS(12), textRight, st->TS(34) };
                    SelectObject(memDC, st->hFontBold);
                    SetTextColor(memDC, st->colors.text);
                    std::wstring line1 = GetFileNameOnly(st->currentPath);
                    if (!st->allIcons.empty()) {
                        line1 += L"  (" + std::to_wstring(st->allIcons.size()) + L" " + str.iconsWord + L")";
                    }
                    DrawTextW(memDC, line1.c_str(), -1, &titleRc,
                              DT_LEFT | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS);

                    RECT subRc{ textX, st->TS(34), textRight, st->TS(56) };
                    SelectObject(memDC, st->hFontSmall);
                    SetTextColor(memDC, st->colors.textMuted);

                    std::wstring line2;
                    if (st->isScanning) {
                        line2 = str.scanning;
                    } else if (st->selectedFilteredPos >= 0 &&
                               st->selectedFilteredPos < static_cast<int>(st->filteredIcons.size())) {
                        const auto& it = st->allIcons[st->filteredIcons[st->selectedFilteredPos]];
                        line2 = std::wstring(str.indexLabel) + L": " + std::to_wstring(it.index);
                        if (it.isIntRes) {
                            line2 += std::wstring(L"  •  ") + str.resIdLabel + L": " + std::to_wstring(it.resId);
                        }
                        if (!it.sizesText.empty()) {
                            line2 += L"  •  " + it.sizesText + L" px";
                        }
                    }
                    DrawTextW(memDC, line2.c_str(), -1, &subRc,
                              DT_LEFT | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS);

                    BitBlt(hdc, st->rcBottomBar.left, st->rcBottomBar.top, bw, bh,
                           memDC, 0, 0, SRCCOPY);
                    SelectObject(memDC, oldBmp);
                    DeleteObject(memBmp);
                    DeleteDC(memDC);
                }
            }
            EndPaint(hwnd, &ps);
            return 0;
        }

        case WM_CLOSE:
            if (st) {
                st->RestoreOwner();
            }
            DestroyWindow(hwnd);
            return 0;

        case WM_DESTROY:
            if (st) {
                if (st->scanCtx) st->scanCtx->cancelled.store(true);
                if (st->hScanThread) {
                    WaitForSingleObject(st->hScanThread, INFINITE);
                    CloseHandle(st->hScanThread);
                    st->hScanThread = nullptr;
                }
                delete st->scanCtx;
                st->scanCtx = nullptr;
                st->RestoreOwner();
                st->UnloadCurrentFile();
                if (st->hFont) DeleteObject(st->hFont);
                if (st->hFontBold) DeleteObject(st->hFontBold);
                if (st->hFontSmall) DeleteObject(st->hFontSmall);
                if (st->hWindowBgBrush) DeleteObject(st->hWindowBgBrush);
                if (st->hPanelBgBrush) DeleteObject(st->hPanelBgBrush);
                if (st->hInputBgBrush) DeleteObject(st->hInputBgBrush);
            }
            return 0;
    }
    return DefWindowProcW(hwnd, msg, wParam, lParam);
}

static std::wstring ResolveInitialPath(const std::wstring& rawInput, const ModSettings& settings) {
    std::wstring expanded = ExpandEnvPath(rawInput);

    // If pointing at a System32 DLL and matching .dll.mun exists in defaultFolder, prefer .dll.mun
    if (!expanded.empty() && EndsWithNoCase(expanded, L".dll")) {
        std::wstring fileName = GetFileNameOnly(expanded);
        std::wstring munCandidate = settings.defaultFolder + L"\\" + fileName + L".mun";
        if (FileExists(munCandidate)) {
            return munCandidate;
        }
    }

    if (!expanded.empty() && FileExists(expanded)) {
        return expanded;
    }

    std::wstring imageres = settings.defaultFolder + L"\\imageres.dll.mun";
    if (FileExists(imageres)) return imageres;

    std::wstring shell32 = settings.defaultFolder + L"\\shell32.dll.mun";
    if (FileExists(shell32)) return shell32;

    return ExpandEnvPath(L"%SystemRoot%\\System32\\shell32.dll");
}

using PickIconDlg_t = int(WINAPI*)(HWND hwnd, PWSTR pszIconPath, UINT cchIconPath, int* piIconIndex);
static PickIconDlg_t PickIconDlg_Orig = nullptr;

static int ShowCustomIconPicker(HWND hwndOwner, PWSTR pszIconPath, UINT cchIconPath, int* piIconIndex) {
    if (!g_classesRegistered) {
        return PickIconDlg_Orig ? PickIconDlg_Orig(hwndOwner, pszIconPath, cchIconPath, piIconIndex) : 0;
    }

    INITCOMMONCONTROLSEX icc{ sizeof(icc), ICC_STANDARD_CLASSES };
    InitCommonControlsEx(&icc);

    HINSTANCE hInst = reinterpret_cast<HINSTANCE>(&__ImageBase);

    HWND topOwner = hwndOwner ? GetAncestor(hwndOwner, GA_ROOT) : nullptr;
    if (!topOwner) topOwner = hwndOwner;

    PickerState state;
    state.settings = GetSettingsCopy();
    state.polish = IsPolishUi(state.settings.language);
    state.colors = GetThemeColors(state.settings.theme);
    state.lightIconBg = !state.colors.isDark;
    state.hOwner = topOwner;

    // Initial DPI from owner window's monitor + Windows Accessibility text scale
    state.dpi = SafeGetDpiForWindow(topOwner);
    state.textScalePct = GetSystemTextScaleFactor();

    int dlgW = state.S(980);
    int dlgH = state.S(640);

    // Center on monitor work area of owner
    MONITORINFO mi{};
    mi.cbSize = sizeof(mi);
    HMONITOR hMon = MonitorFromWindow(topOwner ? topOwner : GetDesktopWindow(),
                                      MONITOR_DEFAULTTONEAREST);
    int posX = CW_USEDEFAULT;
    int posY = CW_USEDEFAULT;
    if (GetMonitorInfoW(hMon, &mi)) {
        int mw = mi.rcWork.right - mi.rcWork.left;
        int mh = mi.rcWork.bottom - mi.rcWork.top;
        dlgW = std::min(dlgW, mw - state.S(40));
        dlgH = std::min(dlgH, mh - state.S(40));
        posX = mi.rcWork.left + (mw - dlgW) / 2;
        posY = mi.rcWork.top + (mh - dlgH) / 2;
    }

    const auto& str = GetStrings(state.polish);

    state.ownerWasEnabled = topOwner && IsWindowEnabled(topOwner);
    if (state.ownerWasEnabled) {
        EnableWindow(topOwner, FALSE);
    }

    HWND hDlg = CreateWindowExW(
        WS_EX_DLGMODALFRAME,
        kDlgClass,
        str.windowTitle,
        WS_OVERLAPPEDWINDOW | WS_CLIPCHILDREN,
        posX, posY, dlgW, dlgH,
        topOwner,
        nullptr,
        hInst,
        &state);

    if (!hDlg) {
        state.RestoreOwner();
        return PickIconDlg_Orig ? PickIconDlg_Orig(hwndOwner, pszIconPath, cchIconPath, piIconIndex) : 0;
    }

    {
        std::lock_guard<std::mutex> lock(g_openPickersMutex);
        g_openPickers.push_back(hDlg);
    }

    std::wstring initialRaw = (pszIconPath && pszIconPath[0]) ? pszIconPath : L"";
    std::wstring initialResolved = ResolveInitialPath(initialRaw, state.settings);
    int initialIdx = piIconIndex ? *piIconIndex : 0;
    state.LoadIconFile(initialResolved, initialIdx);

    ShowWindow(hDlg, SW_SHOW);
    UpdateWindow(hDlg);

    MSG msg{};
    bool quitReceived = false;
    WPARAM quitCode = 0;
    while (IsWindow(hDlg)) {
        BOOL ret = GetMessageW(&msg, nullptr, 0, 0);
        if (ret <= 0) {
            quitReceived = (ret == 0);
            quitCode = msg.wParam;
            break;
        }
        if (msg.message == WM_KEYDOWN && msg.wParam == VK_ESCAPE) {
            PostMessageW(hDlg, WM_CLOSE, 0, 0);
            continue;
        }
        if (msg.message == WM_KEYDOWN && msg.wParam == VK_RETURN &&
            msg.hwnd == state.hPathEdit) {
            OpenPathFromEdit(&state);
            continue;
        }
        if (!IsDialogMessageW(hDlg, &msg)) {
            TranslateMessage(&msg);
            DispatchMessageW(&msg);
        }
    }

    if (IsWindow(hDlg)) {
        DestroyWindow(hDlg);
    }

    {
        std::lock_guard<std::mutex> lock(g_openPickersMutex);
        auto it = std::find(g_openPickers.begin(), g_openPickers.end(), hDlg);
        if (it != g_openPickers.end()) g_openPickers.erase(it);
    }

    state.RestoreOwner();

    if (quitReceived) {
        PostQuitMessage(static_cast<int>(quitCode));
    }

    if (state.accepted && pszIconPath && cchIconPath > 0 && piIconIndex) {
        if (state.resultPath.size() + 1 > cchIconPath) {
            Wh_Log(L"Result path exceeds caller buffer (%zu > %u)",
                   state.resultPath.size() + 1, cchIconPath);
            return 0;
        }
        wcscpy_s(pszIconPath, cchIconPath, state.resultPath.c_str());
        *piIconIndex = state.resultIndex;
        return 1;
    }
    return 0;
}

// ---------------------------------------------------------------------------
// Windhawk Hook: shell32.dll!PickIconDlg
// ---------------------------------------------------------------------------

static int WINAPI PickIconDlg_Hook(HWND hwnd, PWSTR pszIconPath, UINT cchIconPath, int* piIconIndex) {
    if (!pszIconPath || cchIconPath == 0 || !piIconIndex) {
        return PickIconDlg_Orig ? PickIconDlg_Orig(hwnd, pszIconPath, cchIconPath, piIconIndex) : 0;
    }
    g_activePickers.fetch_add(1);
    int result = ShowCustomIconPicker(hwnd, pszIconPath, cchIconPath, piIconIndex);
    g_activePickers.fetch_sub(1);
    return result;
}

BOOL Wh_ModInit() {
    LoadSettings();

    HINSTANCE hInst = reinterpret_cast<HINSTANCE>(&__ImageBase);

    WNDCLASSEXW wcGrid{};
    wcGrid.cbSize = sizeof(wcGrid);
    wcGrid.style = CS_DBLCLKS;
    wcGrid.lpfnWndProc = IconGridWndProc;
    wcGrid.hInstance = hInst;
    wcGrid.hCursor = LoadCursorW(nullptr, IDC_ARROW);
    wcGrid.lpszClassName = kGridClass;
    if (!RegisterClassExW(&wcGrid)) {
        Wh_Log(L"Failed to register grid window class (err=%lu)", GetLastError());
        return FALSE;
    }

    WNDCLASSEXW wcDlg{};
    wcDlg.cbSize = sizeof(wcDlg);
    wcDlg.lpfnWndProc = DialogWndProc;
    wcDlg.hInstance = hInst;
    wcDlg.hCursor = LoadCursorW(nullptr, IDC_ARROW);
    wcDlg.hIcon = LoadIconW(nullptr, IDI_APPLICATION);
    wcDlg.lpszClassName = kDlgClass;
    if (!RegisterClassExW(&wcDlg)) {
        Wh_Log(L"Failed to register dialog window class (err=%lu)", GetLastError());
        UnregisterClassW(kGridClass, hInst);
        return FALSE;
    }
    g_classesRegistered = true;

    HMODULE hShell32 = LoadLibraryExW(L"shell32.dll", nullptr, LOAD_LIBRARY_SEARCH_SYSTEM32);
    if (!hShell32) {
        Wh_Log(L"Failed to load shell32.dll");
        UnregisterClassW(kDlgClass, hInst);
        UnregisterClassW(kGridClass, hInst);
        g_classesRegistered = false;
        return FALSE;
    }

    auto pPickIconDlg = reinterpret_cast<PickIconDlg_t>(GetProcAddress(hShell32, "PickIconDlg"));
    if (!pPickIconDlg) {
        Wh_Log(L"Failed to locate PickIconDlg export in shell32.dll");
        UnregisterClassW(kDlgClass, hInst);
        UnregisterClassW(kGridClass, hInst);
        g_classesRegistered = false;
        return FALSE;
    }

    if (!WindhawkUtils::SetFunctionHook(pPickIconDlg, PickIconDlg_Hook, &PickIconDlg_Orig)) {
        Wh_Log(L"Failed to hook PickIconDlg");
        UnregisterClassW(kDlgClass, hInst);
        UnregisterClassW(kGridClass, hInst);
        g_classesRegistered = false;
        return FALSE;
    }

    Wh_Log(L"Modern Icon Picker " WH_MOD_VERSION L" initialized");
    return TRUE;
}

void Wh_ModUninit() {
    while (g_activePickers.load() > 0) {
        std::vector<HWND> toClose;
        {
            std::lock_guard<std::mutex> lock(g_openPickersMutex);
            toClose = g_openPickers;
        }
        for (HWND hwnd : toClose) {
            if (IsWindow(hwnd)) {
                PostMessageW(hwnd, WM_CLOSE, 0, 0);
            }
        }
        Sleep(25);
    }

    if (g_classesRegistered) {
        HINSTANCE hInst = reinterpret_cast<HINSTANCE>(&__ImageBase);
        UnregisterClassW(kDlgClass, hInst);
        UnregisterClassW(kGridClass, hInst);
        g_classesRegistered = false;
    }

    InvalidateLibraryCache();
    Wh_Log(L"Modern Icon Picker uninitialized");
}

void Wh_ModSettingsChanged() {
    LoadSettings();
    InvalidateLibraryCache();
}

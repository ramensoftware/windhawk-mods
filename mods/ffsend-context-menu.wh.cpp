// ==WindhawkMod==
// @id              ffsend-context-menu
// @name            Context Menu: Send (ffsend)
// @description     Adds "Send (ffsend)" to the Explorer "Send to" submenu with live GitHub ping/uptime server selection, .zip/.tar/.tar.gz/.7z archiving, dark mode, DPI scaling, and multi-language progress UI.
// @version         0.4.1
// @author          Jäkubix
// @github          https://github.com/jakubix30
// @homepage        https://github.com/jakubix30/ffsend-sendto
// @include         explorer.exe
// @architecture    x86-64
// @compilerOptions -lshlwapi -lole32 -loleaut32 -lshell32 -luser32 -lgdi32 -lwinhttp -lcomctl32 -luuid -ldwmapi -luxtheme
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Context Menu: Send (ffsend)

Integrates [ffsend](https://github.com/timvisee/ffsend) directly into the Windows Explorer **Send to** submenu — **no external `ffsend-gui.exe` or `instances.txt` required**.

### Features
- **Direct Context Menu Entry**: Right-click any file, multiple files, or folder → **Send to** → **Send (ffsend)**.
- **Dynamic GitHub Discovery & Live Uptime**:
  - Fetches community instances from [timvisee/send-instances](https://github.com/timvisee/send-instances) (with built-in European fallbacks when no manual instances are configured).
  - Checks live uptime from [tdulcet/send-instances-status](https://github.com/tdulcet/send-instances-status) and skips degraded servers.
- **Pre-Compression Connection, Size & Ping Check**:
  - Measures latency (ping in ms) concurrently across instances and picks the fastest server.
  - Calculates uncompressed size before creating any archive and ensures the chosen server accepts it.
- **Flexible Archive Formats**:
  - Multiple files or folders can be bundled into `.zip`, `.tar`, `.tar.gz`, or `.7z` with selectable compression levels (`store`, `fast`, `normal`, `ultra`).
  - Temporary archives are created in a unique subfolder under the mod's storage path and deleted automatically when finished or cancelled.
- **Real-Time Win32 Progress Dialog**:
  - Native Segoe UI dialog running on a dedicated thread (never freezes Explorer) with dark/light/system theme, DPI scaling, and 8-language auto-detection.
  - Shows transferred size, total size, percentage, speed, ETA, active server, and ping.
  - Automatic fallback to backup instances if the primary upload fails.
  - Copies the resulting download link straight to your clipboard and auto-closes on success.

### Network Access
All network requests happen **only** when you click the **Send (ffsend)** menu item (never in the background):
- **`GET <instance>/config`** is sent to each configured instance in `manualInstances` (or the built-in EU defaults if `manualInstances` is empty) on every upload to measure ping and fetch size/download/expiry limits. This probe runs on every upload (parallel when `checkPing` is enabled, sequential when disabled).
- **`GET https://raw.githubusercontent.com/tdulcet/send-instances-status/HEAD/api/<slug>/uptime.json`** is fetched per candidate server when `checkUptime` is enabled.
- **`GET https://raw.githubusercontent.com/timvisee/send-instances/master/README.md`** is fetched only when no configured server responds/fits and `useGitHubDiscovery` is enabled; uploads may then fall back to an instance listed there.
- Actual file uploads are performed by the separately installed `ffsend.exe`, which encrypts the file end-to-end before sending it to the chosen server (which still sees the encrypted file, its size, and your IP address).

### Default Instances
- `https://send.turingpoint.de` — Germany
- `https://send.codespace.cz` — Czechia
- `https://upload.nolog.cz` — Czechia
- `https://send.hostnetwork.xyz`
- `https://drop.chapril.org` — Germany
- `https://send.vis.ee` — Netherlands

### Prerequisites
- `ffsend.exe` available in your `PATH` environment variable (or set a custom path via `ffsendPath` in **Settings**).
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- ffsendPath: ffsend.exe
  $name: Path to ffsend.exe
  $description: Executable name (searched in PATH environment variable by default) or full path to ffsend.exe.
- menuText: "Send (ffsend)"
  $name: Context menu text
  $description: Label shown inside the "Send to" / "Wyślij do" submenu.
- customIconPath: ""
  $name: Custom icon path (optional)
  $description: Optional full path to an .ico or .exe file for the menu/dialog icon.
- archiveFormat: zip
  $name: Archive format (multiple files / folders)
  $description: Format used when bundling multiple selected files or folders (.tar, .tar.gz, .zip, or .7z).
  $options:
  - zip: .zip (universal - Windows, macOS, Android, iOS)
  - tar: .tar (uncompressed, minimal overhead)
  - tar.gz: .tar.gz (gzip compressed via built-in tar.exe)
  - 7z: .7z (best compression, requires 7-Zip)
- compressionLevel: store
  $name: Compression level
  $description: Applies to .zip, .tar.gz, and .7z (.tar is always uncompressed). Store = instant with zero CPU load.
  $options:
  - store: 0 - None / Store (instant, no compression)
  - fast: 1 - Fast
  - normal: 5 - Normal (balanced)
  - ultra: 9 - Ultra (smallest size, slowest)
- sevenZipPath: 7z.exe
  $name: Path to 7z.exe (for .7z and compressed .zip)
  $description: Executable name (searched in PATH by default, plus C:\Program Files\7-Zip\7z.exe) or full path.
- downloadLimit: 10
  $name: Default download limit
  $description: Requested download count limit (automatically clamped to each server's maximum).
- expiryDays: 2
  $name: Default expiry (days)
  $description: Requested link lifetime in days (automatically clamped to each server's maximum).
- checkPing: true
  $name: Check server ping (speed test)
  $description: Race candidate servers in parallel with early-exit (stops waiting ~180ms after the first fast server responds). Turn off to use the first working server in list order immediately.
- checkUptime: true
  $name: Check GitHub uptime status
  $description: Fetch live uptime percentages from GitHub (tdulcet/send-instances-status) and skip degraded servers. Turn off for faster startup.
- minUptimePercent: 80
  $name: Minimum server uptime (%)
  $description: Skip Send instances whose reported GitHub uptime is below this percentage.
- manualInstances:
  - "https://send.turingpoint.de"
  - "https://send.codespace.cz"
  - "https://upload.nolog.cz"
  - "https://send.hostnetwork.xyz"
  - "https://drop.chapril.org"
  - "https://send.vis.ee"
  $name: Manual Send instances (list)
  $description: List of Send instance URLs (one per row, like instances.txt). Tested concurrently for ping, uptime, and size limit.
- useGitHubDiscovery: true
  $name: Discover instances from GitHub
  $description: Dynamically fetch the latest instances list and live uptime stats from GitHub.
- autoCloseMs: 1500
  $name: Auto-close delay (ms)
  $description: Milliseconds before the dialog closes automatically after a successful upload (0 = keep open).
- language: auto
  $name: UI language
  $description: Language for the upload dialog and status messages. Auto follows your Windows display language.
  $options:
  - auto: Auto (Windows language)
  - en: English
  - pl: Polski (Polish)
  - de: Deutsch (German)
  - fr: Français (French)
  - es: Español (Spanish)
  - ru: Русский (Russian)
  - uk: Українська (Ukrainian)
  - zh: 中文 (Chinese)
- theme: system
  $name: Dialog theme
  $description: Choose light, dark, or follow Windows system theme for the upload progress dialog.
  $options:
  - system: System (follow Windows theme)
  - light: Light
  - dark: Dark
- dpiScalePercent: 0
  $name: Dialog DPI scale (%)
  $description: 0 = automatic system DPI. Or set manually (e.g. 100, 125, 150, 175, 200) to resize the dialog window and controls.
- fontSize: 9
  $name: Dialog font size (pt)
  $description: Base font size in points (7 - 24). Automatically scaled with the dialog DPI.
*/
// ==/WindhawkModSettings==

#include <windhawk_utils.h>

#include <windows.h>
#include <commctrl.h>
#include <dwmapi.h>
#include <exdisp.h>
#include <servprov.h>
#include <shellapi.h>
#include <shlobj.h>
#include <shlwapi.h>
#include <shobjidl.h>
#include <uxtheme.h>
#include <winhttp.h>

#include <algorithm>
#include <atomic>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <cwchar>
#include <functional>
#include <memory>
#include <mutex>
#include <string>
#include <thread>
#include <unordered_map>
#include <unordered_set>
#include <vector>

constexpr ULONG_PTR kWhSendMenuTag = 0x57484653; // "WHFS"
constexpr UINT WM_APP_UPDATE_STATUS = WM_APP + 1;
constexpr UINT WM_APP_UPDATE_PROGRESS = WM_APP + 2;
constexpr UINT WM_APP_UPDATE_TITLE = WM_APP + 3;
constexpr UINT WM_APP_UPLOAD_DONE = WM_APP + 4;
constexpr UINT_PTR kAutoCloseTimerId = 1001;

constexpr int kCtrlTitle = 201;
constexpr int kCtrlStatus = 202;
constexpr int kCtrlProgress = 203;
constexpr int kCtrlLink = 204;
constexpr int kCtrlCloseBtn = 205;
constexpr int kCtrlIcon = 206;

HMODULE GetCurrentModuleHandle() {
    HMODULE module = nullptr;
    GetModuleHandleExW(
        GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS | GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
        (LPCWSTR)GetCurrentModuleHandle,
        &module);
    return module;
}

std::mutex g_threadsMutex;
std::vector<HANDLE> g_threads;
std::vector<HWND> g_dialogWindows;
std::atomic<bool> g_unloading{false};

struct TrackedThreadPayload {
    std::function<void()> fn;
};

DWORD WINAPI TrackedThreadProc(LPVOID param) {
    auto* payload = (TrackedThreadPayload*)param;
    if (payload && payload->fn) {
        payload->fn();
    }
    delete payload;
    return 0;
}

void PruneFinishedThreadsLocked() {
    auto it = g_threads.begin();
    while (it != g_threads.end()) {
        if (WaitForSingleObject(*it, 0) == WAIT_OBJECT_0) {
            CloseHandle(*it);
            it = g_threads.erase(it);
        } else {
            ++it;
        }
    }
}

bool SpawnTrackedThread(std::function<void()> fn) {
    if (g_unloading.load()) return false;
    auto* payload = new TrackedThreadPayload{std::move(fn)};
    HANDLE hThread = CreateThread(nullptr, 0, TrackedThreadProc, payload, 0, nullptr);
    if (!hThread) {
        delete payload;
        return false;
    }
    std::lock_guard<std::mutex> lock(g_threadsMutex);
    if (g_unloading.load()) {
        // Still track so Wh_ModUninit joins it safely
        g_threads.push_back(hThread);
        return true;
    }
    PruneFinishedThreadsLocked();
    g_threads.push_back(hThread);
    return true;
}

// ============================================================================
// Settings
// ============================================================================

enum class ArchiveFormat {
    Zip,
    Tar,
    TarGz,
    SevenZip
};

enum class DialogTheme {
    System,
    Light,
    Dark
};

struct Settings {
    std::wstring ffsendPath = L"ffsend.exe";
    std::wstring menuText = L"Send (ffsend)";
    std::wstring customIconPath;
    ArchiveFormat archiveFormat = ArchiveFormat::Zip;
    int compressionLevel = 0; // 0 = store, 1 = fast, 5 = normal, 9 = ultra
    std::wstring sevenZipPath = L"7z.exe";
    int downloadLimit = 10;
    int expiryDays = 2;
    bool checkPing = true;
    bool checkUptime = true;
    int minUptimePercent = 80;
    std::vector<std::wstring> manualInstances;
    bool useGitHubDiscovery = true;
    int autoCloseMs = 1500;
    std::wstring language = L"auto";
    DialogTheme theme = DialogTheme::System;
    int dpiScalePercent = 0; // 0 = auto system DPI
    int fontSize = 9;
};

Settings g_settings;
std::mutex g_settingsMutex;

std::wstring GetStringSettingSafe(PCWSTR name) {
    PCWSTR raw = Wh_GetStringSetting(name);
    std::wstring val = raw ? raw : L"";
    if (raw) {
        Wh_FreeStringSetting(raw);
    }
    return val;
}

void LoadSettings() {
    Settings s;
    s.ffsendPath = GetStringSettingSafe(L"ffsendPath");
    if (s.ffsendPath.empty()) {
        s.ffsendPath = L"ffsend.exe";
    }
    s.menuText = GetStringSettingSafe(L"menuText");
    if (s.menuText.empty()) {
        s.menuText = L"Send (ffsend)";
    }
    s.customIconPath = GetStringSettingSafe(L"customIconPath");

    std::wstring fmt = GetStringSettingSafe(L"archiveFormat");
    if (_wcsicmp(fmt.c_str(), L"tar") == 0) {
        s.archiveFormat = ArchiveFormat::Tar;
    } else if (_wcsicmp(fmt.c_str(), L"tar.gz") == 0 || _wcsicmp(fmt.c_str(), L"targz") == 0 || _wcsicmp(fmt.c_str(), L"tgz") == 0) {
        s.archiveFormat = ArchiveFormat::TarGz;
    } else if (_wcsicmp(fmt.c_str(), L"7z") == 0) {
        s.archiveFormat = ArchiveFormat::SevenZip;
    } else {
        s.archiveFormat = ArchiveFormat::Zip;
    }

    std::wstring lvl = GetStringSettingSafe(L"compressionLevel");
    if (_wcsicmp(lvl.c_str(), L"fast") == 0) {
        s.compressionLevel = 1;
    } else if (_wcsicmp(lvl.c_str(), L"normal") == 0) {
        s.compressionLevel = 5;
    } else if (_wcsicmp(lvl.c_str(), L"ultra") == 0) {
        s.compressionLevel = 9;
    } else {
        s.compressionLevel = 0;
    }

    s.sevenZipPath = GetStringSettingSafe(L"sevenZipPath");
    if (s.sevenZipPath.empty()) {
        s.sevenZipPath = L"7z.exe";
    }

    s.downloadLimit = Wh_GetIntSetting(L"downloadLimit");
    if (s.downloadLimit < 1) s.downloadLimit = 1;
    if (s.downloadLimit > 1000) s.downloadLimit = 1000;

    s.expiryDays = Wh_GetIntSetting(L"expiryDays");
    if (s.expiryDays < 1) s.expiryDays = 1;
    if (s.expiryDays > 30) s.expiryDays = 30;

    s.checkPing = Wh_GetIntSetting(L"checkPing") != 0;
    s.checkUptime = Wh_GetIntSetting(L"checkUptime") != 0;

    s.minUptimePercent = Wh_GetIntSetting(L"minUptimePercent");
    if (s.minUptimePercent < 0) s.minUptimePercent = 0;
    if (s.minUptimePercent > 100) s.minUptimePercent = 100;

    for (int i = 0; i < 128; ++i) {
        PCWSTR raw = Wh_GetStringSetting(L"manualInstances[%d]", i);
        if (!raw) break;
        std::wstring entry(raw);
        Wh_FreeStringSetting(raw);
        if (entry.empty()) break;
        s.manualInstances.push_back(std::move(entry));
    }

    s.useGitHubDiscovery = Wh_GetIntSetting(L"useGitHubDiscovery") != 0;

    s.autoCloseMs = Wh_GetIntSetting(L"autoCloseMs");
    if (s.autoCloseMs < 0) s.autoCloseMs = 0;
    if (s.autoCloseMs > 60000) s.autoCloseMs = 60000;

    s.language = GetStringSettingSafe(L"language");
    if (s.language.empty()) {
        s.language = L"auto";
    }

    std::wstring themeStr = GetStringSettingSafe(L"theme");
    if (_wcsicmp(themeStr.c_str(), L"dark") == 0) {
        s.theme = DialogTheme::Dark;
    } else if (_wcsicmp(themeStr.c_str(), L"light") == 0) {
        s.theme = DialogTheme::Light;
    } else {
        s.theme = DialogTheme::System;
    }

    s.dpiScalePercent = Wh_GetIntSetting(L"dpiScalePercent");
    if (s.dpiScalePercent < 0) s.dpiScalePercent = 0;
    if (s.dpiScalePercent > 300) s.dpiScalePercent = 300;

    s.fontSize = Wh_GetIntSetting(L"fontSize");
    if (s.fontSize < 7) s.fontSize = 9;
    if (s.fontSize > 24) s.fontSize = 24;

    std::lock_guard<std::mutex> lock(g_settingsMutex);
    g_settings = std::move(s);
}

// ============================================================================
// Localization (8 languages + automatic Windows display language detection)
// ============================================================================

struct LocalizedStrings {
    const wchar_t* noFile;
    const wchar_t* cancel;
    const wchar_t* close;
    const wchar_t* searchingServers;
    const wchar_t* checkingPing;
    const wchar_t* checkingConn;
    const wchar_t* searchingBackupGitHub;
    const wchar_t* ffsendNotFound;
    const wchar_t* ffsendNotFoundHint;
    const wchar_t* fileTooLarge;
    const wchar_t* fileTooLargeFmt; // size, maxLimit
    const wchar_t* noConnection;
    const wchar_t* noConnectionHint;
    const wchar_t* packingFmt; // host, ping, uptime, action
    const wchar_t* packErrorZip;
    const wchar_t* packErrorTar;
    const wchar_t* packErrorTarGz;
    const wchar_t* packError7z;
    const wchar_t* sevenZipMissing;
    const wchar_t* sevenZipMissingHint;
    const wchar_t* sendingFmt; // host, ping
    const wchar_t* backupSendingFmt; // host, ping, uptime
    const wchar_t* switchingFmt; // oldHost, newHost, newPing
    const wchar_t* successFmt; // host
    const wchar_t* uploadErrorFmt; // exitCode
    const wchar_t* unexpectedError;
    const wchar_t* etaPrefix;
    const wchar_t* packSuffix; // e.g. "_bundle" / "_paczka"
};

const LocalizedStrings& GetLocalizedStrings(const std::wstring& langSetting) {
    std::wstring code = langSetting;
    if (code.empty() || _wcsicmp(code.c_str(), L"auto") == 0) {
        LANGID lid = GetUserDefaultUILanguage();
        WORD prim = PRIMARYLANGID(lid);
        switch (prim) {
            case LANG_POLISH:    code = L"pl"; break;
            case LANG_GERMAN:    code = L"de"; break;
            case LANG_FRENCH:    code = L"fr"; break;
            case LANG_SPANISH:   code = L"es"; break;
            case LANG_RUSSIAN:   code = L"ru"; break;
            case LANG_UKRAINIAN: code = L"uk"; break;
            case LANG_CHINESE:   code = L"zh"; break;
            default:             code = L"en"; break;
        }
    }

    static const LocalizedStrings kEN = {
        L"No file selected",
        L"Cancel",
        L"Close",
        L"Finding Send servers...",
        L"Testing Send servers (ping)...",
        L"Checking connection to Send servers...",
        L"Searching backup servers on GitHub...",
        L"ffsend.exe not found",
        L"Set the correct path to ffsend.exe in Windhawk mod settings.",
        L"File is too large",
        L"Size (%s) exceeds the largest server limit (%s).",
        L"No connection to Send servers",
        L"Check your internet connection or try again.",
        L"%s (ping: %llu ms \u2022 Uptime: %.1f%%) \u2022 %s",
        L"ZIP creation failed",
        L"TAR creation failed",
        L"TAR.GZ compression failed",
        L"7Z compression failed",
        L"7z.exe not found",
        L"Install 7-Zip or configure sevenZipPath in mod settings.",
        L"%s (%llu ms) \u2022 Encrypting and uploading...",
        L"Backup: %s (%llu ms \u2022 Uptime: %.1f%%) \u2022 Uploading...",
        L"Error on %s! Switching to: %s (%llu ms)...",
        L"\u2713 Uploaded to %s! Link copied to clipboard.",
        L"Upload failed (code %u)",
        L"Unexpected error occurred",
        L"eta ",
        L"_bundle"
    };

    static const LocalizedStrings kPL = {
        L"Nie wybrano pliku",
        L"Anuluj",
        L"Zamknij",
        L"Wyszukiwanie serwer\u00f3w Send...",
        L"Szybki test serwer\u00f3w Send (ping)...",
        L"Sprawdzanie po\u0142\u0105czenia z serwerami Send...",
        L"Szukanie zapasowych serwer\u00f3w na GitHub...",
        L"Nie znaleziono pliku ffsend.exe",
        L"Ustaw poprawn\u0105 \u015bcie\u017ck\u0119 do ffsend.exe w ustawieniach moda Windhawk.",
        L"Plik jest za du\u017cy",
        L"Rozmiar (%s) przekracza limit najwi\u0119kszego serwera (%s).",
        L"Brak po\u0142\u0105czenia z serwerami Send",
        L"Sprawd\u017a po\u0142\u0105czenie z internetem lub spr\u00f3buj ponownie.",
        L"%s (ping: %llu ms \u2022 Uptime: %.1f%%) \u2022 %s",
        L"B\u0142\u0105d pakowania ZIP",
        L"B\u0142\u0105d pakowania TAR",
        L"B\u0142\u0105d kompresji TAR.GZ",
        L"B\u0142\u0105d kompresji 7Z",
        L"Nie znaleziono 7z.exe",
        L"Zainstaluj 7-Zip lub ustaw poprawn\u0105 \u015bcie\u017ck\u0119 sevenZipPath w ustawieniach moda.",
        L"%s (%llu ms) \u2022 Szyfrowanie i wysy\u0142anie...",
        L"Zapasowy: %s (%llu ms \u2022 Uptime: %.1f%%) \u2022 Wysy\u0142anie...",
        L"B\u0142\u0105d na %s! Prze\u0142\u0105czanie na: %s (%llu ms)...",
        L"\u2713 Wys\u0142ano na %s! Link skopiowany do schowka.",
        L"B\u0142\u0105d wysy\u0142ania (kod %u)",
        L"Wyst\u0105pi\u0142 nieoczekiwany b\u0142\u0105d",
        L"ok. ",
        L"_paczka"
    };

    static const LocalizedStrings kDE = {
        L"Keine Datei ausgew\u00e4hlt",
        L"Abbrechen",
        L"Schlie\u00dfen",
        L"Suche Send-Server...",
        L"Teste Send-Server (Ping)...",
        L"Pr\u00fcfe Verbindung zu Send-Servern...",
        L"Suche Backup-Server auf GitHub...",
        L"ffsend.exe nicht gefunden",
        L"Bitte den korrekten Pfad zu ffsend.exe in den Einstellungen setzen.",
        L"Datei ist zu gro\u00df",
        L"Gr\u00f6\u00dfe (%s) \u00fcberschreitet das Limit (%s).",
        L"Keine Verbindung zu Send-Servern",
        L"Internetverbindung pr\u00fcfen oder erneut versuchen.",
        L"%s (Ping: %llu ms \u2022 Uptime: %.1f%%) \u2022 %s",
        L"ZIP-Erstellung fehlgeschlagen",
        L"TAR-Erstellung fehlgeschlagen",
        L"TAR.GZ-Komprimierung fehlgeschlagen",
        L"7Z-Komprimierung fehlgeschlagen",
        L"7z.exe nicht gefunden",
        L"Installiere 7-Zip oder setze sevenZipPath in den Einstellungen.",
        L"%s (%llu ms) \u2022 Verschl\u00fcssele und lade hoch...",
        L"Backup: %s (%llu ms \u2022 Uptime: %.1f%%) \u2022 Hochladen...",
        L"Fehler bei %s! Wechsle zu: %s (%llu ms)...",
        L"\u2713 Hochgeladen zu %s! Link in Zwischenablage kopiert.",
        L"Upload fehlgeschlagen (Code %u)",
        L"Unerwarteter Fehler",
        L"ca. ",
        L"_paket"
    };

    static const LocalizedStrings kFR = {
        L"Aucun fichier s\u00e9lectionn\u00e9",
        L"Annuler",
        L"Fermer",
        L"Recherche des serveurs Send...",
        L"Test des serveurs Send (ping)...",
        L"V\u00e9rification de la connexion...",
        L"Recherche de serveurs de secours sur GitHub...",
        L"ffsend.exe introuvable",
        L"D\u00e9finissez le chemin vers ffsend.exe dans les param\u00e8tres.",
        L"Fichier trop volumineux",
        L"La taille (%s) d\u00e9passe la limite (%s).",
        L"Aucune connexion aux serveurs Send",
        L"V\u00e9rifiez votre connexion Internet et r\u00e9essayez.",
        L"%s (ping: %llu ms \u2022 Uptime: %.1f%%) \u2022 %s",
        L"\u00c9chec de cr\u00e9ation du ZIP",
        L"\u00c9chec de cr\u00e9ation du TAR",
        L"\u00c9chec de compression TAR.GZ",
        L"\u00c9chec de compression 7Z",
        L"7z.exe introuvable",
        L"Installez 7-Zip ou configurez sevenZipPath.",
        L"%s (%llu ms) \u2022 Chiffrement et envoi...",
        L"Secours: %s (%llu ms \u2022 Uptime: %.1f%%) \u2022 Envoi...",
        L"Erreur sur %s ! Bascule vers : %s (%llu ms)...",
        L"\u2713 Envoy\u00e9 sur %s ! Lien copi\u00e9.",
        L"\u00c9chec de l'envoi (code %u)",
        L"Erreur inattendue",
        L"env. ",
        L"_archive"
    };

    static const LocalizedStrings kES = {
        L"Ning\u00fan archivo seleccionado",
        L"Cancelar",
        L"Cerrar",
        L"Buscando servidores Send...",
        L"Probando servidores Send (ping)...",
        L"Comprobando conexi\u00f3n...",
        L"Buscando servidores de respaldo en GitHub...",
        L"No se encontr\u00f3 ffsend.exe",
        L"Configura la ruta correcta a ffsend.exe en los ajustes.",
        L"Archivo demasiado grande",
        L"El tama\u00f1o (%s) supera el l\u00edmite (%s).",
        L"Sin conexi\u00f3n con servidores Send",
        L"Comprueba tu conexi\u00f3n a Internet o int\u00e9ntalo de nuevo.",
        L"%s (ping: %llu ms \u2022 Uptime: %.1f%%) \u2022 %s",
        L"Error al crear ZIP",
        L"Error al crear TAR",
        L"Error al comprimir TAR.GZ",
        L"Error al comprimir 7Z",
        L"No se encontr\u00f3 7z.exe",
        L"Instala 7-Zip o configura sevenZipPath.",
        L"%s (%llu ms) \u2022 Cifrando y subiendo...",
        L"Respaldo: %s (%llu ms \u2022 Uptime: %.1f%%) \u2022 Subiendo...",
        L"Error en %s! Cambiando a: %s (%llu ms)...",
        L"\u2713 Subido a %s! Enlace copiado al portapapeles.",
        L"Error al subir (c\u00f3digo %u)",
        L"Error inesperado",
        L"aprox. ",
        L"_paquete"
    };

    static const LocalizedStrings kRU = {
        L"\u0424\u0430\u0439\u043b \u043d\u0435 \u0432\u044b\u0431\u0440\u0430\u043d",
        L"\u041e\u0442\u043c\u0435\u043d\u0430",
        L"\u0417\u0430\u043a\u0440\u044b\u0442\u044c",
        L"\u041f\u043e\u0438\u0441\u043a \u0441\u0435\u0440\u0432\u0435\u0440\u043e\u0432 Send...",
        L"\u041f\u0440\u043e\u0432\u0435\u0440\u043a\u0430 \u0441\u0435\u0440\u0432\u0435\u0440\u043e\u0432 Send (ping)...",
        L"\u041f\u0440\u043e\u0432\u0435\u0440\u043a\u0430 \u0441\u043e\u0435\u0434\u0438\u043d\u0435\u043d\u0438\u044f...",
        L"\u041f\u043e\u0438\u0441\u043a \u0440\u0435\u0437\u0435\u0440\u0432\u043d\u044b\u0445 \u0441\u0435\u0440\u0432\u0435\u0440\u043e\u0432 \u043d\u0430 GitHub...",
        L"ffsend.exe \u043d\u0435 \u043d\u0430\u0439\u0434\u0435\u043d",
        L"\u0423\u043a\u0430\u0436\u0438\u0442\u0435 \u043f\u0443\u0442\u044c \u043a ffsend.exe \u0432 \u043d\u0430\u0441\u0442\u0440\u043e\u0439\u043a\u0430\u0445.",
        L"\u0424\u0430\u0439\u043b \u0441\u043b\u0438\u0448\u043a\u043e\u043c \u0431\u043e\u043b\u044c\u0448\u043e\u0439",
        L"\u0420\u0430\u0437\u043c\u0435\u0440 (%s) \u043f\u0440\u0435\u0432\u044b\u0448\u0430\u0435\u0442 \u043b\u0438\u043c\u0438\u0442 (%s).",
        L"\u041d\u0435\u0442 \u0441\u0432\u044f\u0437\u0438 \u0441 \u0441\u0435\u0440\u0432\u0435\u0440\u0430\u043c\u0438 Send",
        L"\u041f\u0440\u043e\u0432\u0435\u0440\u044c\u0442\u0435 \u0438\u043d\u0442\u0435\u0440\u043d\u0435\u0442 \u0438 \u043f\u043e\u043f\u0440\u043e\u0431\u0443\u0439\u0442\u0435 \u0441\u043d\u043e\u0432\u0430.",
        L"%s (ping: %llu ms \u2022 Uptime: %.1f%%) \u2022 %s",
        L"\u041e\u0448\u0438\u0431\u043a\u0430 \u0441\u043e\u0437\u0434\u0430\u043d\u0438\u044f ZIP",
        L"\u041e\u0448\u0438\u0431\u043a\u0430 \u0441\u043e\u0437\u0434\u0430\u043d\u0438\u044f TAR",
        L"\u041e\u0448\u0438\u0431\u043a\u0430 \u0441\u0436\u0430\u0442\u0438\u044f TAR.GZ",
        L"\u041e\u0448\u0438\u0431\u043a\u0430 \u0441\u0436\u0430\u0442\u0438\u044f 7Z",
        L"7z.exe \u043d\u0435 \u043d\u0430\u0439\u0434\u0435\u043d",
        L"\u0423\u0441\u0442\u0430\u043d\u043e\u0432\u0438\u0442\u0435 7-Zip \u0438\u043b\u0438 \u0443\u043a\u0430\u0436\u0438\u0442\u0435 sevenZipPath.",
        L"%s (%llu ms) \u2022 \u0428\u0438\u0444\u0440\u043e\u0432\u0430\u043d\u0438\u0435 \u0438 \u043e\u0442\u043f\u0440\u0430\u0432\u043a\u0430...",
        L"\u0420\u0435\u0437\u0435\u0440\u0432: %s (%llu ms \u2022 Uptime: %.1f%%) \u2022 \u041e\u0442\u043f\u0440\u0430\u0432\u043a\u0430...",
        L"\u041e\u0448\u0438\u0431\u043a\u0430 \u043d\u0430 %s! \u041f\u0435\u0440\u0435\u0445\u043e\u0434 \u043d\u0430: %s (%llu ms)...",
        L"\u2713 \u041e\u0442\u043f\u0440\u0430\u0432\u043b\u0435\u043d\u043e \u043d\u0430 %s! \u0421\u0441\u044b\u043b\u043a\u0430 \u0441\u043a\u043e\u043f\u0438\u0440\u043e\u0432\u0430\u043d\u0430.",
        L"\u041e\u0448\u0438\u0431\u043a\u0430 \u043e\u0442\u043f\u0440\u0430\u0432\u043a\u0438 (\u043a\u043e\u0434 %u)",
        L"\u041d\u0435\u043f\u0440\u0435\u0434\u0432\u0438\u0434\u0435\u043d\u043d\u0430\u044f \u043e\u0448\u0438\u0431\u043a\u0430",
        L"~",
        L"_bundle"
    };

    static const LocalizedStrings kUK = {
        L"\u0424\u0430\u0439\u043b \u043d\u0435 \u0432\u0438\u0431\u0440\u0430\u043d\u043e",
        L"\u0421\u043a\u0430\u0441\u0443\u0432\u0430\u0442\u0438",
        L"\u0417\u0430\u043a\u0440\u0438\u0442\u0438",
        L"\u041f\u043e\u0448\u0443\u043a \u0441\u0435\u0440\u0432\u0435\u0440\u0456\u0432 Send...",
        L"\u0422\u0435\u0441\u0442 \u0441\u0435\u0440\u0432\u0435\u0440\u0456\u0432 Send (ping)...",
        L"\u041f\u0435\u0440\u0435\u0432\u0456\u0440\u043a\u0430 \u0437'\u0454\u0434\u043d\u0430\u043d\u043d\u044f...",
        L"\u041f\u043e\u0448\u0443\u043a \u0440\u0435\u0437\u0435\u0440\u0432\u043d\u0438\u0445 \u0441\u0435\u0440\u0432\u0435\u0440\u0456\u0432 \u043d\u0430 GitHub...",
        L"ffsend.exe \u043d\u0435 \u0437\u043d\u0430\u0439\u0434\u0435\u043d\u043e",
        L"\u0412\u043a\u0430\u0436\u0456\u0442\u044c \u0448\u043b\u044f\u0445 \u0434\u043e ffsend.exe \u0443 \u043d\u0430\u043b\u0430\u0448\u0442\u0443\u0432\u0430\u043d\u043d\u044f\u0445.",
        L"\u0424\u0430\u0439\u043b \u0437\u0430\u043d\u0430\u0434\u0442\u043e \u0432\u0435\u043b\u0438\u043a\u0438\u0439",
        L"\u0420\u043e\u0437\u043c\u0456\u0440 (%s) \u043f\u0435\u0440\u0435\u0432\u0438\u0449\u0443\u0454 \u043b\u0456\u043c\u0456\u0442 (%s).",
        L"\u041d\u0435\u043c\u0430\u0454 \u0437\u0432'\u044f\u0437\u043a\u0443 \u0437 \u0441\u0435\u0440\u0432\u0435\u0440\u0430\u043c\u0438 Send",
        L"\u041f\u0435\u0440\u0435\u0432\u0456\u0440\u0442\u0435 \u0456\u043d\u0442\u0435\u0440\u043d\u0435\u0442 \u0456 \u0441\u043f\u0440\u043e\u0431\u0443\u0439\u0442\u0435 \u0449\u0435 \u0440\u0430\u0437.",
        L"%s (ping: %llu ms \u2022 Uptime: %.1f%%) \u2022 %s",
        L"\u041f\u043e\u043c\u0438\u043b\u043a\u0430 \u0441\u0442\u0432\u043e\u0440\u0435\u043d\u043d\u044f ZIP",
        L"\u041f\u043e\u043c\u0438\u043b\u043a\u0430 \u0441\u0442\u0432\u043e\u0440\u0435\u043d\u043d\u044f TAR",
        L"\u041f\u043e\u043c\u0438\u043b\u043a\u0430 \u0441\u0442\u0438\u0441\u043d\u0435\u043d\u043d\u044f TAR.GZ",
        L"\u041f\u043e\u043c\u0438\u043b\u043a\u0430 \u0441\u0442\u0438\u0441\u043d\u0435\u043d\u043d\u044f 7Z",
        L"7z.exe \u043d\u0435 \u0437\u043d\u0430\u0439\u0434\u0435\u043d\u043e",
        L"\u0412\u0441\u0442\u0430\u043d\u043e\u0432\u0456\u0442\u044c 7-Zip \u0430\u0431\u043e \u0432\u043a\u0430\u0436\u0456\u0442\u044c sevenZipPath.",
        L"%s (%llu ms) \u2022 \u0428\u0438\u0444\u0440\u0443\u0432\u0430\u043d\u043d\u044f \u0442\u0430 \u043d\u0430\u0434\u0441\u0438\u043b\u0430\u043d\u043d\u044f...",
        L"\u0420\u0435\u0437\u0435\u0440\u0432: %s (%llu ms \u2022 Uptime: %.1f%%) \u2022 \u041d\u0430\u0434\u0441\u0438\u043b\u0430\u043d\u043d\u044f...",
        L"\u041f\u043e\u043c\u0438\u043b\u043a\u0430 \u043d\u0430 %s! \u041f\u0435\u0440\u0435\u0445\u0456\u0434 \u043d\u0430: %s (%llu ms)...",
        L"\u2713 \u041d\u0430\u0434\u0456\u0441\u043b\u0430\u043d\u043e \u043d\u0430 %s! \u041f\u043e\u0441\u0438\u043b\u0430\u043d\u043d\u044f \u0441\u043a\u043e\u043f\u0456\u0439\u043e\u0432\u0430\u043d\u043e.",
        L"\u041f\u043e\u043c\u0438\u043b\u043a\u0430 \u043d\u0430\u0434\u0441\u0438\u043b\u0430\u043d\u043d\u044f (\u043a\u043e\u0434 %u)",
        L"\u041d\u0435\u043e\u0447\u0456\u043a\u0443\u0432\u0430\u043d\u0430 \u043f\u043e\u043c\u0438\u043b\u043a\u0430",
        L"~",
        L"_bundle"
    };

    static const LocalizedStrings kZH = {
        L"\u672a\u9009\u62e9\u6587\u4ef6",
        L"\u53d6\u6d88",
        L"\u5173\u95ed",
        L"\u6b63\u5728\u67e5\u627e Send \u670d\u52a1\u5668...",
        L"\u6b63\u5728\u6d4b\u8bd5 Send \u670d\u52a1\u5668 (ping)...",
        L"\u6b63\u5728\u68c0\u67e5\u670d\u52a1\u5668\u8fde\u63a5...",
        L"\u6b63\u5728\u4ece GitHub \u67e5\u627e\u5907\u7528\u670d\u52a1\u5668...",
        L"\u672a\u627e\u5230 ffsend.exe",
        L"\u8bf7\u5728\u8bbe\u7f6e\u4e2d\u914d\u7f6e\u6b63\u786e\u7684 ffsend.exe \u8def\u5f84\u3002",
        L"\u6587\u4ef6\u8fc7\u5927",
        L"\u5927\u5c0f (%s) \u8d85\u8fc7\u6700\u5927\u670d\u52a1\u5668\u9650\u5236 (%s)\u3002",
        L"\u65e0\u6cd5\u8fde\u63a5 Send \u670d\u52a1\u5668",
        L"\u8bf7\u68c0\u67e5\u7f51\u7edc\u8fde\u63a5\u6216\u91cd\u8bd5\u3002",
        L"%s (ping: %llu ms \u2022 \u53ef\u7528\u7387: %.1f%%) \u2022 %s",
        L"ZIP \u521b\u5efa\u5931\u8d25",
        L"TAR \u521b\u5efa\u5931\u8d25",
        L"TAR.GZ \u538b\u7f29\u5931\u8d25",
        L"7Z \u538b\u7f29\u5931\u8d25",
        L"\u672a\u627e\u5230 7z.exe",
        L"\u8bf7\u5b89\u88c5 7-Zip \u6216\u8bbe\u7f6e sevenZipPath\u3002",
        L"%s (%llu ms) \u2022 \u6b63\u5728\u52a0\u5bc6\u5e76\u4e0a\u4f20...",
        L"\u5907\u7528: %s (%llu ms \u2022 \u53ef\u7528\u7387: %.1f%%) \u2022 \u4e0a\u4f20\u4e2d...",
        L"%s \u51fa\u9519\uff01\u5207\u6362\u5230: %s (%llu ms)...",
        L"\u2713 \u5df2\u4e0a\u4f20\u81f3 %s\uff01\u94fe\u63a5\u5df2\u590d\u5236\u3002",
        L"\u4e0a\u4f20\u5931\u8d25 (\u4ee3\u7801 %u)",
        L"\u53d1\u751f\u672a\u77e5\u9519\u8bef",
        L"\u7ea6 ",
        L"_bundle"
    };

    if (_wcsicmp(code.c_str(), L"pl") == 0) return kPL;
    if (_wcsicmp(code.c_str(), L"de") == 0) return kDE;
    if (_wcsicmp(code.c_str(), L"fr") == 0) return kFR;
    if (_wcsicmp(code.c_str(), L"es") == 0) return kES;
    if (_wcsicmp(code.c_str(), L"ru") == 0) return kRU;
    if (_wcsicmp(code.c_str(), L"uk") == 0) return kUK;
    if (_wcsicmp(code.c_str(), L"zh") == 0) return kZH;
    return kEN;
}

Settings GetSettingsCopy() {
    std::lock_guard<std::mutex> lock(g_settingsMutex);
    return g_settings;
}

// ============================================================================
// String & File Helpers
// ============================================================================

std::string WideToUtf8(const std::wstring& w) {
    if (w.empty()) return {};
    int needed = WideCharToMultiByte(CP_UTF8, 0, w.data(), (int)w.size(), nullptr, 0, nullptr, nullptr);
    if (needed <= 0) return {};
    std::string out(needed, '\0');
    WideCharToMultiByte(CP_UTF8, 0, w.data(), (int)w.size(), out.data(), needed, nullptr, nullptr);
    return out;
}

std::wstring Utf8ToWide(const std::string& s) {
    if (s.empty()) return {};
    int needed = MultiByteToWideChar(CP_UTF8, 0, s.data(), (int)s.size(), nullptr, 0);
    if (needed <= 0) return {};
    std::wstring out(needed, L'\0');
    MultiByteToWideChar(CP_UTF8, 0, s.data(), (int)s.size(), out.data(), needed);
    return out;
}

std::string TrimA(const std::string& s) {
    size_t a = 0;
    while (a < s.size() && (unsigned char)s[a] <= 32) ++a;
    size_t b = s.size();
    while (b > a && (unsigned char)s[b - 1] <= 32) --b;
    return s.substr(a, b - a);
}

std::wstring TrimW(const std::wstring& s) {
    size_t a = 0;
    while (a < s.size() && iswspace(s[a])) ++a;
    size_t b = s.size();
    while (b > a && iswspace(s[b - 1])) --b;
    return s.substr(a, b - a);
}

std::wstring ToLowerW(std::wstring s) {
    std::transform(s.begin(), s.end(), s.begin(), [](wchar_t c) { return (wchar_t)towlower(c); });
    return s;
}

std::wstring GetFileNameW(const std::wstring& path) {
    std::wstring trimmed = path;
    while (trimmed.size() > 1 && (trimmed.back() == L'\\' || trimmed.back() == L'/')) {
        trimmed.pop_back();
    }
    size_t pos = trimmed.find_last_of(L"\\/");
    return (pos == std::wstring::npos) ? trimmed : trimmed.substr(pos + 1);
}

std::wstring GetFileNameWithoutExtW(const std::wstring& path) {
    std::wstring name = GetFileNameW(path);
    size_t dot = name.find_last_of(L'.');
    if (dot != std::wstring::npos && dot > 0) {
        return name.substr(0, dot);
    }
    return name;
}

bool IsDirectoryW(const std::wstring& path) {
    DWORD attr = GetFileAttributesW(path.c_str());
    return (attr != INVALID_FILE_ATTRIBUTES) && (attr & FILE_ATTRIBUTE_DIRECTORY);
}

bool IsFileW(const std::wstring& path) {
    DWORD attr = GetFileAttributesW(path.c_str());
    return (attr != INVALID_FILE_ATTRIBUTES) && !(attr & FILE_ATTRIBUTE_DIRECTORY);
}

std::wstring FormatBytesW(uint64_t bytes) {
    wchar_t buf[64];
    if (bytes >= (1024ULL * 1024ULL * 1024ULL)) {
        swprintf_s(buf, L"%.2f GB", (double)bytes / (1024.0 * 1024.0 * 1024.0));
    } else if (bytes >= (1024ULL * 1024ULL)) {
        swprintf_s(buf, L"%.2f MB", (double)bytes / (1024.0 * 1024.0));
    } else if (bytes >= 1024ULL) {
        swprintf_s(buf, L"%.2f KB", (double)bytes / 1024.0);
    } else {
        swprintf_s(buf, L"%llu B", (unsigned long long)bytes);
    }
    return buf;
}

uint64_t CalculateDirSize(const std::wstring& dirPath) {
    uint64_t total = 0;
    std::wstring pattern = dirPath;
    if (!pattern.empty() && pattern.back() != L'\\' && pattern.back() != L'/') {
        pattern += L'\\';
    }
    pattern += L'*';

    WIN32_FIND_DATAW fd;
    HANDLE hFind = FindFirstFileW(pattern.c_str(), &fd);
    if (hFind == INVALID_HANDLE_VALUE) {
        return 0;
    }

    do {
        if (wcscmp(fd.cFileName, L".") == 0 || wcscmp(fd.cFileName, L"..") == 0) {
            continue;
        }
        std::wstring full = dirPath;
        if (!full.empty() && full.back() != L'\\' && full.back() != L'/') {
            full += L'\\';
        }
        full += fd.cFileName;

        if (fd.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) {
            if (!(fd.dwFileAttributes & FILE_ATTRIBUTE_REPARSE_POINT)) {
                total += CalculateDirSize(full);
            }
        } else {
            ULARGE_INTEGER sz;
            sz.LowPart = fd.nFileSizeLow;
            sz.HighPart = fd.nFileSizeHigh;
            total += sz.QuadPart;
        }
    } while (FindNextFileW(hFind, &fd));

    FindClose(hFind);
    return total;
}

uint64_t CalculateTotalInputSize(const std::vector<std::wstring>& paths) {
    uint64_t total = 0;
    for (const auto& p : paths) {
        DWORD attr = GetFileAttributesW(p.c_str());
        if (attr == INVALID_FILE_ATTRIBUTES) continue;
        if (attr & FILE_ATTRIBUTE_DIRECTORY) {
            total += CalculateDirSize(p);
        } else {
            WIN32_FILE_ATTRIBUTE_DATA fad = {};
            if (GetFileAttributesExW(p.c_str(), GetFileExInfoStandard, &fad)) {
                ULARGE_INTEGER sz;
                sz.LowPart = fad.nFileSizeLow;
                sz.HighPart = fad.nFileSizeHigh;
                total += sz.QuadPart;
            }
        }
    }
    return total;
}

std::wstring ResolveFfsendPath(const Settings& settings) {
    if (IsFileW(settings.ffsendPath)) {
        return settings.ffsendPath;
    }
    wchar_t found[MAX_PATH] = {};
    DWORD len = SearchPathW(nullptr, settings.ffsendPath.c_str(), L".exe", MAX_PATH, found, nullptr);
    if (len > 0 && len < MAX_PATH) {
        return found;
    }
    len = SearchPathW(nullptr, L"ffsend.exe", nullptr, MAX_PATH, found, nullptr);
    if (len > 0 && len < MAX_PATH) {
        return found;
    }
    return settings.ffsendPath;
}

bool CopyTextToClipboardW(HWND hwnd, const std::wstring& text) {
    if (text.empty()) return false;
    size_t bytes = (text.size() + 1) * sizeof(wchar_t);
    for (int attempt = 0; attempt < 10; ++attempt) {
        if (OpenClipboard(hwnd)) {
            EmptyClipboard();
            HGLOBAL hMem = GlobalAlloc(GMEM_MOVEABLE, bytes);
            if (hMem) {
                void* ptr = GlobalLock(hMem);
                if (ptr) {
                    memcpy(ptr, text.c_str(), bytes);
                    GlobalUnlock(hMem);
                    SetClipboardData(CF_UNICODETEXT, hMem);
                    CloseClipboard();
                    return true;
                }
                GlobalFree(hMem);
            }
            CloseClipboard();
        }
        Sleep(50);
    }
    return false;
}

// ============================================================================
// Icon & Bitmap Helpers
// ============================================================================

std::mutex g_iconMutex;
HBITMAP g_hbmpMenuIcon = nullptr;
HICON g_hIconDialog = nullptr;
bool g_iconsLoaded = false;
std::wstring g_loadedIconSource;

HBITMAP IconToMenuBitmap(HICON hIcon) {
    if (!hIcon) return nullptr;
    int cx = GetSystemMetrics(SM_CXSMICON);
    int cy = GetSystemMetrics(SM_CYSMICON);
    if (cx <= 0) cx = 16;
    if (cy <= 0) cy = 16;

    BITMAPINFO bmi = {};
    bmi.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
    bmi.bmiHeader.biWidth = cx;
    bmi.bmiHeader.biHeight = -cy;
    bmi.bmiHeader.biPlanes = 1;
    bmi.bmiHeader.biBitCount = 32;
    bmi.bmiHeader.biCompression = BI_RGB;

    void* bits = nullptr;
    HDC hdcScreen = GetDC(nullptr);
    HBITMAP hbm = CreateDIBSection(hdcScreen, &bmi, DIB_RGB_COLORS, &bits, nullptr, 0);
    if (hbm) {
        HDC hdcMem = CreateCompatibleDC(hdcScreen);
        if (hdcMem) {
            HGDIOBJ old = SelectObject(hdcMem, hbm);
            DrawIconEx(hdcMem, 0, 0, hIcon, cx, cy, 0, nullptr, DI_NORMAL);
            SelectObject(hdcMem, old);
            DeleteDC(hdcMem);
        }
    }
    ReleaseDC(nullptr, hdcScreen);
    return hbm;
}

static const unsigned char kFfsendIconPng[] = {
    0x89, 0x50, 0x4E, 0x47, 0x0D, 0x0A, 0x1A, 0x0A, 0x00, 0x00, 0x00, 0x0D, 0x49, 0x48, 0x44, 0x52,
    0x00, 0x00, 0x00, 0x40, 0x00, 0x00, 0x00, 0x40, 0x08, 0x03, 0x00, 0x00, 0x00, 0x9D, 0xB7, 0x81,
    0xEC, 0x00, 0x00, 0x01, 0x84, 0x69, 0x43, 0x43, 0x50, 0x49, 0x43, 0x43, 0x20, 0x70, 0x72, 0x6F,
    0x66, 0x69, 0x6C, 0x65, 0x00, 0x00, 0x28, 0x91, 0x7D, 0x91, 0x3D, 0x48, 0xC3, 0x40, 0x1C, 0xC5,
    0x5F, 0x5B, 0xA5, 0xA2, 0x2D, 0x0E, 0x76, 0x28, 0xE2, 0x90, 0xA1, 0x3A, 0x59, 0x10, 0x15, 0x75,
    0xD4, 0x2A, 0x14, 0xA1, 0x42, 0xA8, 0x15, 0x5A, 0x75, 0x30, 0xB9, 0xF4, 0x0B, 0x9A, 0x34, 0x24,
    0x29, 0x2E, 0x8E, 0x82, 0x6B, 0xC1, 0xC1, 0x8F, 0xC5, 0xAA, 0x83, 0x8B, 0xB3, 0xAE, 0x0E, 0xAE,
    0x82, 0x20, 0xF8, 0x01, 0xE2, 0xE6, 0xE6, 0xA4, 0xE8, 0x22, 0x25, 0xFE, 0x2F, 0x29, 0xB4, 0x88,
    0xF1, 0xE0, 0xB8, 0x1F, 0xEF, 0xEE, 0x3D, 0xEE, 0xDE, 0x01, 0xFE, 0x46, 0x85, 0xA9, 0x66, 0xD7,
    0x18, 0xA0, 0x6A, 0x96, 0x91, 0x4E, 0x26, 0x84, 0x6C, 0x6E, 0x55, 0x08, 0xBE, 0xA2, 0x0F, 0x51,
    0x84, 0x11, 0xC3, 0xB4, 0xC4, 0x4C, 0x7D, 0x4E, 0x14, 0x53, 0xF0, 0x1C, 0x5F, 0xF7, 0xF0, 0xF1,
    0xF5, 0x2E, 0xCE, 0xB3, 0xBC, 0xCF, 0xFD, 0x39, 0xC2, 0x4A, 0xDE, 0x64, 0x80, 0x4F, 0x20, 0x9E,
    0x65, 0xBA, 0x61, 0x11, 0x6F, 0x10, 0x4F, 0x6D, 0x5A, 0x3A, 0xE7, 0x7D, 0xE2, 0x08, 0x2B, 0x49,
    0x0A, 0xF1, 0x39, 0xF1, 0xA8, 0x41, 0x17, 0x24, 0x7E, 0xE4, 0xBA, 0xEC, 0xF2, 0x1B, 0xE7, 0xA2,
    0xC3, 0x7E, 0x9E, 0x19, 0x31, 0x32, 0xE9, 0x79, 0xE2, 0x08, 0xB1, 0x50, 0xEC, 0x60, 0xB9, 0x83,
    0x59, 0xC9, 0x50, 0x89, 0x27, 0x89, 0x63, 0x8A, 0xAA, 0x51, 0xBE, 0x3F, 0xEB, 0xB2, 0xC2, 0x79,
    0x8B, 0xB3, 0x5A, 0xA9, 0xB1, 0xD6, 0x3D, 0xF9, 0x0B, 0x43, 0x79, 0x6D, 0x65, 0x99, 0xEB, 0x34,
    0x87, 0x90, 0xC4, 0x22, 0x96, 0x20, 0x42, 0x80, 0x8C, 0x1A, 0xCA, 0xA8, 0xC0, 0x42, 0x9C, 0x56,
    0x8D, 0x14, 0x13, 0x69, 0xDA, 0x4F, 0x78, 0xF8, 0x07, 0x1D, 0xBF, 0x48, 0x2E, 0x99, 0x5C, 0x65,
    0x30, 0x72, 0x2C, 0xA0, 0x0A, 0x15, 0x92, 0xE3, 0x07, 0xFF, 0x83, 0xDF, 0xDD, 0x9A, 0x85, 0x89,
    0x71, 0x37, 0x29, 0x94, 0x00, 0xBA, 0x5F, 0x6C, 0xFB, 0x63, 0x18, 0x08, 0xEE, 0x02, 0xCD, 0xBA,
    0x6D, 0x7F, 0x1F, 0xDB, 0x76, 0xF3, 0x04, 0x08, 0x3C, 0x03, 0x57, 0x5A, 0xDB, 0x5F, 0x6D, 0x00,
    0x33, 0x9F, 0xA4, 0xD7, 0xDB, 0x5A, 0xEC, 0x08, 0xE8, 0xDF, 0x06, 0x2E, 0xAE, 0xDB, 0x9A, 0xBC,
    0x07, 0x5C, 0xEE, 0x00, 0xD1, 0x27, 0x5D, 0x32, 0x24, 0x47, 0x0A, 0xD0, 0xF4, 0x17, 0x0A, 0xC0,
    0xFB, 0x19, 0x7D, 0x53, 0x0E, 0x18, 0xB8, 0x05, 0x7A, 0xD7, 0xDC, 0xDE, 0x5A, 0xFB, 0x38, 0x7D,
    0x00, 0x32, 0xD4, 0x55, 0xEA, 0x06, 0x38, 0x38, 0x04, 0x46, 0x8A, 0x94, 0xBD, 0xEE, 0xF1, 0xEE,
    0x9E, 0xCE, 0xDE, 0xFE, 0x3D, 0xD3, 0xEA, 0xEF, 0x07, 0xC7, 0xE9, 0x72, 0xC9, 0xCF, 0x8F, 0x50,
    0x19, 0x00, 0x00, 0x00, 0x09, 0x70, 0x48, 0x59, 0x73, 0x00, 0x00, 0x0D, 0xD7, 0x00, 0x00, 0x0D,
    0xD7, 0x01, 0x42, 0x28, 0x9B, 0x78, 0x00, 0x00, 0x00, 0x07, 0x74, 0x49, 0x4D, 0x45, 0x07, 0xE5,
    0x0B, 0x18, 0x0D, 0x25, 0x24, 0xB4, 0x08, 0xC9, 0x95, 0x00, 0x00, 0x02, 0x01, 0x50, 0x4C, 0x54,
    0x45, 0x00, 0x00, 0x00, 0x00, 0xFF, 0xFF, 0x80, 0x80, 0xFF, 0x55, 0xAA, 0xFF, 0x40, 0xBF, 0xFF,
    0x33, 0x99, 0xFF, 0x55, 0xAA, 0xFF, 0x49, 0x92, 0xFF, 0x40, 0x9F, 0xFF, 0x39, 0xAA, 0xFF, 0x4D,
    0x99, 0xFF, 0x46, 0xA2, 0xFF, 0x40, 0xAA, 0xFF, 0x49, 0xA4, 0xFF, 0x44, 0x99, 0xFF, 0x40, 0x9F,
    0xFF, 0x4B, 0xA5, 0xFF, 0x47, 0x9C, 0xFF, 0x43, 0xA1, 0xFF, 0x40, 0xA6, 0xFF, 0x46, 0xA2, 0xFF,
    0x43, 0xA6, 0xFF, 0x40, 0x9F, 0xFF, 0x45, 0x9D, 0xFF, 0x49, 0xA4, 0xFF, 0x46, 0x9E, 0xFF, 0x44,
    0xA2, 0xFF, 0x42, 0xA5, 0xFF, 0x48, 0x9F, 0xFF, 0x46, 0xA2, 0xFF, 0x44, 0x9E, 0xFF, 0x47, 0xA3,
    0xFF, 0x45, 0x9F, 0xFF, 0x43, 0xA1, 0xFF, 0x46, 0x9F, 0xFF, 0x44, 0xA2, 0xFF, 0x43, 0xA4, 0xFF,
    0x44, 0x9F, 0xFF, 0x43, 0xA1, 0xFF, 0x47, 0xA3, 0xFF, 0x45, 0x9F, 0xFF, 0x45, 0xA2, 0xFF, 0x43,
    0x9F, 0xFF, 0x47, 0xA1, 0xFF, 0x46, 0xA2, 0xFF, 0x43, 0xA1, 0xFF, 0x45, 0xA0, 0xFF, 0x44, 0xA2,
    0xFF, 0x47, 0xA3, 0xFF, 0x46, 0xA0, 0xFF, 0x47, 0xA1, 0xFF, 0x44, 0xA1, 0xFF, 0x46, 0xA3, 0xFF,
    0x43, 0x9F, 0xFF, 0x46, 0xA1, 0xFF, 0x44, 0xA0, 0xFF, 0x46, 0xA1, 0xFF, 0x44, 0xA1, 0xFF, 0x46,
    0xA3, 0xFF, 0x45, 0xA1, 0xFF, 0x46, 0xA1, 0xFF, 0x45, 0xA2, 0xFF, 0x44, 0xA0, 0xFF, 0x46, 0xA1,
    0xFF, 0x45, 0xA0, 0xFF, 0x44, 0xA2, 0xFF, 0x46, 0xA0, 0xFF, 0x45, 0xA1, 0xFF, 0x46, 0xA1, 0xFF,
    0x45, 0xA2, 0xFF, 0x46, 0xA2, 0xFF, 0x46, 0xA0, 0xFF, 0x46, 0xA1, 0xFF, 0x44, 0xA1, 0xFF, 0x46,
    0xA0, 0xFF, 0x45, 0xA1, 0xFF, 0x45, 0xA1, 0xFF, 0x45, 0xA2, 0xFF, 0x45, 0xA0, 0xFF, 0x45, 0xA1,
    0xFF, 0x46, 0xA0, 0xFF, 0x45, 0xA1, 0xFF, 0x44, 0xA2, 0xFF, 0x46, 0xA0, 0xFF, 0x45, 0xA2, 0xFF,
    0x44, 0xA1, 0xFF, 0x46, 0xA1, 0xFF, 0x45, 0xA1, 0xFF, 0x44, 0xA2, 0xFF, 0x45, 0xA0, 0xFF, 0x45,
    0xA1, 0xFF, 0x44, 0xA2, 0xFF, 0x46, 0xA0, 0xFF, 0x45, 0xA1, 0xFF, 0x45, 0xA2, 0xFF, 0x45, 0xA1,
    0xFF, 0x44, 0xA1, 0xFF, 0x46, 0xA2, 0xFF, 0x45, 0xA0, 0xFF, 0x44, 0xA2, 0xFF, 0x45, 0xA1, 0xFF,
    0x45, 0xA1, 0xFF, 0x44, 0xA2, 0xFF, 0x45, 0xA0, 0xFF, 0x44, 0xA1, 0xFF, 0x45, 0xA1, 0xFF, 0x45,
    0xA1, 0xFF, 0x46, 0xA2, 0xFF, 0x45, 0xA1, 0xFF, 0x44, 0xA1, 0xFF, 0x45, 0xA2, 0xFF, 0x45, 0xA1,
    0xFF, 0x46, 0xA2, 0xFF, 0x45, 0xA1, 0xFF, 0x45, 0xA0, 0xFF, 0x46, 0xA1, 0xFF, 0x45, 0xA1, 0xFF,
    0x45, 0xA1, 0xFF, 0x45, 0xA1, 0xFF, 0x45, 0xA1, 0xFF, 0x44, 0xA0, 0xFF, 0x45, 0xA1, 0xFF, 0x45,
    0xA1, 0xFF, 0x46, 0xA1, 0xFF, 0x45, 0xA1, 0xFF, 0x45, 0xA1, 0xFF, 0x45, 0xA2, 0xFF, 0x45, 0xA1,
    0xFF, 0x44, 0xA0, 0xFF, 0x45, 0xA1, 0xFF, 0x45, 0xA1, 0xFF, 0x46, 0xA1, 0xFF, 0x45, 0xA2, 0xFF,
    0x45, 0xA1, 0xFF, 0x45, 0xA0, 0xFF, 0x45, 0xA1, 0xFF, 0x44, 0xA1, 0xFF, 0x45, 0xA1, 0xFF, 0x46,
    0xA1, 0xFF, 0x45, 0xA2, 0xFF, 0x45, 0xA1, 0xFF, 0x45, 0xA1, 0xFF, 0x45, 0xA1, 0xFF, 0x45, 0xA1,
    0xFF, 0x45, 0xA1, 0xFF, 0x45, 0xA1, 0xFF, 0x45, 0xA1, 0xFF, 0x45, 0xA1, 0xFF, 0x45, 0xA1, 0xFF,
    0x46, 0xA1, 0xFF, 0x45, 0xA0, 0xFF, 0x45, 0xA1, 0xFF, 0x45, 0xA1, 0xFF, 0x45, 0xA1, 0xFF, 0x45,
    0xA1, 0xFF, 0x45, 0xA2, 0xFF, 0x45, 0xA1, 0xFF, 0x44, 0xA1, 0xFF, 0x45, 0xA1, 0xFF, 0x45, 0xA1,
    0xFF, 0x45, 0xA1, 0xFF, 0x45, 0xA1, 0xFF, 0x45, 0xA1, 0xFF, 0x45, 0xA1, 0xFF, 0x45, 0xA1, 0xFF,
    0x45, 0xA1, 0xFF, 0x45, 0xA1, 0xFF, 0x45, 0xA1, 0xFF, 0x45, 0xA1, 0xFF, 0x45, 0xA1, 0xFF, 0xFF,
    0xFF, 0xFF, 0x00, 0xC2, 0xB2, 0xDD, 0x00, 0x00, 0x00, 0xA9, 0x74, 0x52, 0x4E, 0x53, 0x00, 0x01,
    0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x08, 0x09, 0x0A, 0x0B, 0x0C, 0x0E, 0x0F, 0x10, 0x11, 0x12,
    0x13, 0x14, 0x16, 0x17, 0x18, 0x1A, 0x1C, 0x1D, 0x1E, 0x1F, 0x20, 0x21, 0x22, 0x24, 0x25, 0x26,
    0x28, 0x29, 0x2A, 0x2D, 0x2E, 0x2F, 0x30, 0x34, 0x35, 0x36, 0x37, 0x39, 0x3B, 0x3C, 0x3D, 0x3E,
    0x41, 0x44, 0x45, 0x48, 0x49, 0x4B, 0x4C, 0x4F, 0x50, 0x51, 0x54, 0x55, 0x56, 0x57, 0x59, 0x5A,
    0x5B, 0x5C, 0x5F, 0x60, 0x63, 0x66, 0x6A, 0x6C, 0x6E, 0x6F, 0x72, 0x73, 0x76, 0x77, 0x79, 0x7A,
    0x7B, 0x7C, 0x7E, 0x7F, 0x80, 0x82, 0x83, 0x8C, 0x8D, 0x8E, 0x8F, 0x90, 0x91, 0x93, 0x95, 0x96,
    0x97, 0x99, 0x9E, 0xA0, 0xA4, 0xA7, 0xA8, 0xA9, 0xAA, 0xAC, 0xAD, 0xB3, 0xB4, 0xB6, 0xB7, 0xB9,
    0xBA, 0xBB, 0xBC, 0xBD, 0xC0, 0xC1, 0xC2, 0xC3, 0xC4, 0xC6, 0xC7, 0xC9, 0xCA, 0xCB, 0xCD, 0xCE,
    0xD0, 0xD1, 0xD2, 0xD3, 0xD5, 0xD7, 0xD8, 0xD9, 0xDC, 0xDD, 0xDE, 0xDF, 0xE0, 0xE1, 0xE2, 0xE3,
    0xE4, 0xE5, 0xE6, 0xE7, 0xE8, 0xEA, 0xEC, 0xEE, 0xEF, 0xF0, 0xF1, 0xF2, 0xF4, 0xF5, 0xF6, 0xF7,
    0xF8, 0xF9, 0xFA, 0xFB, 0xFC, 0xFD, 0xFE, 0x70, 0x33, 0x30, 0x1B, 0x00, 0x00, 0x00, 0x01, 0x62,
    0x4B, 0x47, 0x44, 0xAA, 0xBE, 0x06, 0x57, 0xBE, 0x00, 0x00, 0x03, 0x0B, 0x49, 0x44, 0x41, 0x54,
    0x18, 0x19, 0xED, 0xC1, 0xED, 0x43, 0x53, 0x65, 0x1C, 0x06, 0xE0, 0xFB, 0xB0, 0x29, 0x38, 0xC9,
    0x7C, 0x4B, 0x01, 0x2D, 0x4E, 0x92, 0x12, 0x45, 0x29, 0x62, 0x91, 0x15, 0x6A, 0x65, 0x60, 0x4F,
    0x25, 0x91, 0x64, 0x59, 0x16, 0x15, 0x51, 0xC3, 0xC2, 0x42, 0x50, 0x92, 0x2C, 0x11, 0x5F, 0x32,
    0x33, 0x5B, 0x96, 0x35, 0x53, 0x47, 0x31, 0x72, 0xBB, 0xFF, 0xCB, 0xCE, 0x7E, 0xCF, 0xF6, 0x78,
    0xDE, 0x36, 0x8F, 0xE7, 0xB3, 0xD7, 0x85, 0xFB, 0xAA, 0x6A, 0xEC, 0x7C, 0xB1, 0x7F, 0x6F, 0xEF,
    0xF3, 0x8F, 0xD6, 0x21, 0x8E, 0xA7, 0x0E, 0x9D, 0x2B, 0x50, 0xBB, 0x35, 0xFD, 0x56, 0x13, 0xEE,
    0x8D, 0xB5, 0xEB, 0x02, 0x3D, 0x0A, 0x13, 0xCF, 0xE2, 0x1E, 0xEC, 0x98, 0x65, 0xD0, 0xD7, 0x9B,
    0x10, 0xD1, 0x92, 0xC3, 0x45, 0x86, 0x59, 0xDC, 0x8F, 0x48, 0x9A, 0xBE, 0x63, 0x35, 0x9F, 0x37,
    0xE0, 0xEE, 0xD6, 0xFF, 0xCC, 0xEA, 0x4E, 0x35, 0xE2, 0x6E, 0x56, 0x9D, 0xA7, 0x31, 0x7F, 0xFC,
    0xC3, 0x81, 0xD7, 0x07, 0x47, 0xCF, 0x15, 0x69, 0x1C, 0x4D, 0xA2, 0xB6, 0xC4, 0x0C, 0x2B, 0x66,
    0x76, 0xA5, 0xA0, 0x6D, 0x18, 0xFC, 0x93, 0x15, 0x9F, 0xA0, 0xB6, 0x01, 0x96, 0xFD, 0xD2, 0x03,
    0x97, 0xE5, 0xEF, 0x2C, 0xB2, 0xEC, 0x25, 0xD4, 0xF2, 0xD8, 0xBF, 0xD4, 0xC6, 0x1F, 0x84, 0xD7,
    0x13, 0xBF, 0x52, 0xCB, 0xAE, 0x46, 0x0D, 0xC7, 0xA8, 0x7D, 0x91, 0x80, 0x5F, 0xCB, 0x4F, 0xD4,
    0x3E, 0x42, 0x75, 0x5B, 0x8A, 0x14, 0xD3, 0x4B, 0x10, 0xB4, 0x31, 0x4B, 0x6D, 0xFE, 0xDA, 0xC9,
    0x4F, 0x77, 0xAF, 0x42, 0x98, 0x51, 0x8A, 0xEB, 0xEB, 0x10, 0xE6, 0x19, 0xBA, 0xE4, 0xBF, 0xDA,
    0x86, 0x80, 0x07, 0xF2, 0x14, 0xFB, 0x10, 0xEE, 0x08, 0x3D, 0xA6, 0xDA, 0xE0, 0xF3, 0x1C, 0xC5,
    0xEF, 0x4B, 0x11, 0xAE, 0xB5, 0x40, 0x8F, 0xFC, 0x9B, 0x16, 0x3C, 0x3E, 0xA0, 0x78, 0x0F, 0xD5,
    0x7C, 0x43, 0x9F, 0xB1, 0x7A, 0xB8, 0x9D, 0xA1, 0xE8, 0x40, 0x35, 0xBD, 0xF4, 0x9B, 0xA8, 0xC7,
    0x1D, 0xD6, 0x3C, 0x4B, 0xFE, 0x49, 0xA2, 0x9A, 0xD4, 0x55, 0x72, 0x31, 0x73, 0x9D, 0x2E, 0x63,
    0x16, 0x8C, 0xD5, 0x14, 0x73, 0xA8, 0x6E, 0xCD, 0x93, 0xEB, 0xEB, 0x80, 0x65, 0xDB, 0x0E, 0xFD,
    0xC1, 0x8A, 0x37, 0x60, 0xB4, 0x50, 0x1C, 0x47, 0x04, 0xA9, 0xB7, 0x73, 0xD4, 0xF2, 0x9B, 0x50,
    0xB1, 0x91, 0x62, 0x12, 0x91, 0xB4, 0x5F, 0xA1, 0x36, 0x81, 0x8A, 0x35, 0x14, 0xA7, 0x11, 0xCD,
    0xBA, 0x2B, 0xD4, 0x9E, 0x86, 0xF6, 0xC8, 0x14, 0xC5, 0x4D, 0x0B, 0xD1, 0xB4, 0xE7, 0x28, 0xBE,
    0x84, 0xE8, 0xBE, 0xC1, 0x32, 0x1B, 0x11, 0x1D, 0xA0, 0x58, 0x58, 0x09, 0x47, 0xCF, 0x22, 0x2B,
    0x5E, 0x45, 0x44, 0xCB, 0xAF, 0x51, 0xF4, 0x02, 0x68, 0xCF, 0xD1, 0x38, 0x8C, 0xA8, 0xDE, 0xA7,
    0xF8, 0x18, 0x58, 0x3A, 0x47, 0x63, 0xB6, 0x03, 0x3E, 0x5B, 0x36, 0x23, 0x5C, 0x17, 0xC5, 0x34,
    0xB0, 0x8F, 0x65, 0x3F, 0xAA, 0x66, 0xF8, 0x75, 0xE6, 0xF3, 0x9D, 0x08, 0x95, 0xA2, 0xB8, 0x8A,
    0xE4, 0x6F, 0x14, 0xC5, 0x83, 0x49, 0x04, 0xAC, 0xB8, 0x4C, 0x5E, 0x5E, 0x81, 0x50, 0x7F, 0xB3,
    0x24, 0x87, 0x1D, 0xD4, 0xF6, 0x23, 0x44, 0x9A, 0x8E, 0x34, 0x42, 0x65, 0x58, 0xB2, 0x80, 0x61,
    0x8A, 0x6F, 0x2D, 0x04, 0xF5, 0x51, 0xF4, 0x21, 0x84, 0xB5, 0xC0, 0x92, 0x0C, 0x4E, 0x51, 0xF4,
    0x20, 0xA8, 0x2D, 0x47, 0x91, 0x6B, 0x43, 0x50, 0x2B, 0xC5, 0x0F, 0xF8, 0x8B, 0x25, 0xF9, 0x06,
    0x04, 0x34, 0xCC, 0xB1, 0x6C, 0xAE, 0x01, 0x01, 0xAF, 0x51, 0x1C, 0x41, 0x9E, 0x25, 0x19, 0x04,
    0x0D, 0xD3, 0x18, 0x86, 0x9F, 0x75, 0x96, 0xA2, 0x1F, 0xB7, 0x58, 0x92, 0xB3, 0xE0, 0xB7, 0xB3,
    0x48, 0xA3, 0xB8, 0x13, 0x3E, 0xBB, 0xA9, 0xB5, 0xE0, 0x12, 0x45, 0x07, 0x7C, 0x9A, 0xB2, 0x74,
    0xC9, 0x36, 0xC1, 0xA3, 0x39, 0x4B, 0x71, 0x1A, 0x48, 0x53, 0x4C, 0x25, 0xE1, 0x91, 0x38, 0x41,
    0x8F, 0x13, 0x09, 0xB8, 0xB4, 0x5E, 0xA0, 0xF6, 0x02, 0xD0, 0x47, 0x6D, 0xB2, 0x15, 0x6E, 0x43,
    0xF4, 0x19, 0x82, 0xB1, 0x72, 0xF0, 0x26, 0xB5, 0xB3, 0x16, 0xD0, 0x78, 0x83, 0x5A, 0x61, 0xE6,
    0xB3, 0x91, 0x92, 0xB5, 0x70, 0x6C, 0xBD, 0x4D, 0x9F, 0xDB, 0x5B, 0xE1, 0x58, 0x3B, 0x32, 0x32,
    0x7A, 0xF2, 0x3F, 0x96, 0x15, 0xB6, 0xC3, 0x71, 0x80, 0x5E, 0x36, 0x1C, 0x63, 0x0C, 0x48, 0xC3,
    0x61, 0xD3, 0xED, 0x20, 0x4A, 0xEA, 0xCF, 0xD3, 0xC3, 0x86, 0xA3, 0x6B, 0x7C, 0xD2, 0x71, 0x91,
    0xE2, 0xE2, 0xA4, 0x63, 0xBC, 0x0B, 0x0E, 0x9B, 0x2E, 0xC7, 0x12, 0x10, 0x1B, 0x32, 0x74, 0xB3,
    0x61, 0x28, 0x0A, 0x05, 0xC3, 0xE6, 0x1D, 0x47, 0x53, 0x28, 0x6B, 0x3E, 0x43, 0x17, 0x1B, 0x86,
    0xA2, 0x50, 0x30, 0x6C, 0x56, 0x2C, 0x0C, 0xD5, 0xC1, 0xA8, 0x7F, 0x77, 0x9E, 0x86, 0x0D, 0x43,
    0x51, 0x28, 0x18, 0x36, 0xB5, 0x62, 0xFA, 0x61, 0x78, 0x3C, 0x34, 0x38, 0x5B, 0xA4, 0x66, 0xC3,
    0x50, 0x14, 0x0A, 0x86, 0x4D, 0x47, 0xE1, 0xFB, 0x01, 0x1B, 0x41, 0x8D, 0x8F, 0x77, 0x8B, 0x14,
    0x0C, 0x45, 0xA1, 0x60, 0xA4, 0xBA, 0xBB, 0xB7, 0x6F, 0x5E, 0x86, 0xA8, 0x14, 0x85, 0x42, 0x5C,
    0x8A, 0x42, 0x21, 0x2E, 0x45, 0xA1, 0x10, 0x97, 0xA2, 0x50, 0x88, 0x4B, 0x51, 0x28, 0xC4, 0xA5,
    0x28, 0x14, 0xE2, 0x52, 0x14, 0x0A, 0x71, 0xBD, 0x42, 0xF1, 0x32, 0xE2, 0x4A, 0xEE, 0xE9, 0x77,
    0xEC, 0x49, 0xE2, 0xBE, 0x9A, 0xFE, 0x07, 0x22, 0xBC, 0xF2, 0x43, 0x06, 0xEA, 0xBE, 0x58, 0x00,
    0x00, 0x00, 0x00, 0x49, 0x45, 0x4E, 0x44, 0xAE, 0x42, 0x60, 0x82
};

HICON LoadEmbeddedCloudIcon(int size) {
    return CreateIconFromResourceEx(
        (PBYTE)kFfsendIconPng,
        (DWORD)sizeof(kFfsendIconPng),
        TRUE,
        0x00030000,
        size,
        size,
        LR_DEFAULTCOLOR);
}

HICON LoadAppIcon(const Settings& settings, int size) {
    // 1. Optional custom icon path
    if (!settings.customIconPath.empty() && IsFileW(settings.customIconPath)) {
        HICON hIcon = (HICON)LoadImageW(nullptr, settings.customIconPath.c_str(), IMAGE_ICON, size, size, LR_LOADFROMFILE);
        if (hIcon) return hIcon;
        HICON extracted = nullptr;
        if (ExtractIconExW(settings.customIconPath.c_str(), 0, size >= 32 ? &extracted : nullptr, size < 32 ? &extracted : nullptr, 1) > 0 && extracted) {
            return extracted;
        }
    }

    // 2. Embedded blue cloud upload icon (from ffsend.ico)
    HICON embedded = LoadEmbeddedCloudIcon(size);
    if (embedded) return embedded;

    // 3. Fallback icon from ffsend.exe
    std::wstring ffsend = ResolveFfsendPath(settings);
    if (IsFileW(ffsend)) {
        HICON extracted = nullptr;
        if (ExtractIconExW(ffsend.c_str(), 0, size >= 32 ? &extracted : nullptr, size < 32 ? &extracted : nullptr, 1) > 0 && extracted) {
            return extracted;
        }
    }

    // 4. Fallback system shell icon
    HICON sysIcon = nullptr;
    if (ExtractIconExW(L"shell32.dll", 14, size >= 32 ? &sysIcon : nullptr, size < 32 ? &sysIcon : nullptr, 1) > 0 && sysIcon) {
        return sysIcon;
    }
    return nullptr;
}

HBITMAP GetMenuIconBitmap(const Settings& settings) {
    std::wstring key = settings.customIconPath + L"|" + settings.ffsendPath;
    std::lock_guard<std::mutex> lock(g_iconMutex);
    if (g_iconsLoaded && g_loadedIconSource == key) {
        return g_hbmpMenuIcon;
    }
    if (g_hbmpMenuIcon) {
        DeleteObject(g_hbmpMenuIcon);
        g_hbmpMenuIcon = nullptr;
    }
    int sm = GetSystemMetrics(SM_CXSMICON);
    HICON hIcon = LoadAppIcon(settings, sm > 0 ? sm : 16);
    if (hIcon) {
        g_hbmpMenuIcon = IconToMenuBitmap(hIcon);
        DestroyIcon(hIcon);
    }
    g_loadedIconSource = key;
    g_iconsLoaded = true;
    return g_hbmpMenuIcon;
}

// ============================================================================
// Pure C++ Store-mode ZIP Writer (UTF-8 filenames, zero compression, chunked)
// ============================================================================

uint32_t g_crcTable[256];
std::once_flag g_crcInitFlag;

void InitCrc32Table() {
    for (uint32_t i = 0; i < 256; ++i) {
        uint32_t c = i;
        for (int j = 0; j < 8; ++j) {
            c = (c & 1) ? (0xEDB88320u ^ (c >> 1)) : (c >> 1);
        }
        g_crcTable[i] = c;
    }
}

uint32_t UpdateCrc32(uint32_t crc, const uint8_t* data, size_t len) {
    uint32_t c = crc ^ 0xFFFFFFFFu;
    for (size_t i = 0; i < len; ++i) {
        c = g_crcTable[(c ^ data[i]) & 0xFF] ^ (c >> 8);
    }
    return c ^ 0xFFFFFFFFu;
}

class StoreZipWriter {
public:
    bool Open(const std::wstring& path) {
        std::call_once(g_crcInitFlag, InitCrc32Table);
        m_file = CreateFileW(path.c_str(), GENERIC_WRITE, 0, nullptr, CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, nullptr);
        m_offset = 0;
        m_entries.clear();
        return m_file != INVALID_HANDLE_VALUE;
    }

    bool AddFile(const std::wstring& diskPath, const std::string& zipEntryNameUtf8, const std::atomic<bool>& cancelled) {
        if (m_file == INVALID_HANDLE_VALUE) return false;
        HANDLE hIn = CreateFileW(diskPath.c_str(), GENERIC_READ, FILE_SHARE_READ | FILE_SHARE_WRITE | FILE_SHARE_DELETE, nullptr, OPEN_EXISTING, FILE_FLAG_SEQUENTIAL_SCAN, nullptr);
        if (hIn == INVALID_HANDLE_VALUE) return false;

        LARGE_INTEGER fileSizeLI = {};
        if (!GetFileSizeEx(hIn, &fileSizeLI)) {
            CloseHandle(hIn);
            return false;
        }
        uint64_t fileSize = (uint64_t)fileSizeLI.QuadPart;

        FILETIME ftWrite = {};
        GetFileTime(hIn, nullptr, nullptr, &ftWrite);
        WORD dosDate = 0, dosTime = 0;
        FileTimeToDosDateTime(&ftWrite, &dosDate, &dosTime);

        uint64_t localHeaderOffset = m_offset;
        uint32_t crc = 0;

        // Write placeholder Local File Header (30 bytes + name)
        uint8_t lfh[30] = {};
        WriteU32(lfh + 0, 0x04034B50u); // signature
        WriteU16(lfh + 4, 20);          // version needed (2.0)
        WriteU16(lfh + 6, 0x0800u);     // UTF-8 filename flag
        WriteU16(lfh + 8, 0);           // method: Store (no compression)
        WriteU16(lfh + 10, dosTime);
        WriteU16(lfh + 12, dosDate);
        WriteU32(lfh + 14, 0);          // CRC placeholder
        WriteU32(lfh + 18, (uint32_t)(fileSize & 0xFFFFFFFFu));
        WriteU32(lfh + 22, (uint32_t)(fileSize & 0xFFFFFFFFu));
        WriteU16(lfh + 26, (uint16_t)zipEntryNameUtf8.size());
        WriteU16(lfh + 28, 0);          // extra length

        if (!WriteAll(lfh, sizeof(lfh)) || !WriteAll(zipEntryNameUtf8.data(), zipEntryNameUtf8.size())) {
            CloseHandle(hIn);
            return false;
        }

        // Stream file contents & compute CRC32
        const size_t kBufSize = 1024 * 1024;
        std::vector<uint8_t> buf(kBufSize);
        uint64_t bytesWritten = 0;
        DWORD readBytes = 0;
        while (ReadFile(hIn, buf.data(), (DWORD)kBufSize, &readBytes, nullptr) && readBytes > 0) {
            if (cancelled.load()) {
                CloseHandle(hIn);
                return false;
            }
            crc = UpdateCrc32(crc, buf.data(), readBytes);
            if (!WriteAll(buf.data(), readBytes)) {
                CloseHandle(hIn);
                return false;
            }
            bytesWritten += readBytes;
        }
        CloseHandle(hIn);

        // Seek back to patch CRC32 and exact size
        uint64_t endOffset = m_offset;
        LARGE_INTEGER pos;
        pos.QuadPart = (LONGLONG)(localHeaderOffset + 14);
        if (SetFilePointerEx(m_file, pos, nullptr, FILE_BEGIN)) {
            uint8_t patch[12];
            WriteU32(patch + 0, crc);
            WriteU32(patch + 4, (uint32_t)(bytesWritten & 0xFFFFFFFFu));
            WriteU32(patch + 8, (uint32_t)(bytesWritten & 0xFFFFFFFFu));
            DWORD written = 0;
            WriteFile(m_file, patch, sizeof(patch), &written, nullptr);
        }
        pos.QuadPart = (LONGLONG)endOffset;
        SetFilePointerEx(m_file, pos, nullptr, FILE_BEGIN);

        Entry e;
        e.name = zipEntryNameUtf8;
        e.crc = crc;
        e.size = (uint32_t)(bytesWritten & 0xFFFFFFFFu);
        e.localOffset = (uint32_t)(localHeaderOffset & 0xFFFFFFFFu);
        e.dosTime = dosTime;
        e.dosDate = dosDate;
        m_entries.push_back(std::move(e));
        return true;
    }

    bool AddFolderRecursive(const std::wstring& folderPath, const std::string& relPrefix, const std::atomic<bool>& cancelled) {
        std::wstring pattern = folderPath;
        if (!pattern.empty() && pattern.back() != L'\\' && pattern.back() != L'/') {
            pattern += L'\\';
        }
        pattern += L'*';

        WIN32_FIND_DATAW fd;
        HANDLE hFind = FindFirstFileW(pattern.c_str(), &fd);
        if (hFind == INVALID_HANDLE_VALUE) return true;

        bool ok = true;
        do {
            if (cancelled.load()) {
                ok = false;
                break;
            }
            if (wcscmp(fd.cFileName, L".") == 0 || wcscmp(fd.cFileName, L"..") == 0) {
                continue;
            }
            std::wstring full = folderPath;
            if (!full.empty() && full.back() != L'\\' && full.back() != L'/') {
                full += L'\\';
            }
            full += fd.cFileName;

            std::string entryUtf8 = relPrefix.empty()
                ? WideToUtf8(fd.cFileName)
                : (relPrefix + "/" + WideToUtf8(fd.cFileName));

            if (fd.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) {
                if (!(fd.dwFileAttributes & FILE_ATTRIBUTE_REPARSE_POINT)) {
                    if (!AddFolderRecursive(full, entryUtf8, cancelled)) {
                        ok = false;
                        break;
                    }
                }
            } else {
                if (!AddFile(full, entryUtf8, cancelled)) {
                    ok = false;
                    break;
                }
            }
        } while (FindNextFileW(hFind, &fd));

        FindClose(hFind);
        return ok;
    }

    bool Finalize() {
        if (m_file == INVALID_HANDLE_VALUE) return false;
        uint64_t cdOffset = m_offset;
        uint64_t cdSize = 0;

        for (const auto& e : m_entries) {
            uint8_t cdh[46] = {};
            WriteU32(cdh + 0, 0x02014B50u); // signature
            WriteU16(cdh + 4, 20);          // version made by
            WriteU16(cdh + 6, 20);          // version needed
            WriteU16(cdh + 8, 0x0800u);     // UTF-8 flag
            WriteU16(cdh + 10, 0);          // method: Store
            WriteU16(cdh + 12, e.dosTime);
            WriteU16(cdh + 14, e.dosDate);
            WriteU32(cdh + 16, e.crc);
            WriteU32(cdh + 20, e.size);
            WriteU32(cdh + 24, e.size);
            WriteU16(cdh + 28, (uint16_t)e.name.size());
            WriteU32(cdh + 42, e.localOffset);

            if (!WriteAll(cdh, sizeof(cdh)) || !WriteAll(e.name.data(), e.name.size())) {
                Close();
                return false;
            }
            cdSize += sizeof(cdh) + e.name.size();
        }

        uint8_t eocd[22] = {};
        WriteU32(eocd + 0, 0x06054B50u);
        WriteU16(eocd + 8, (uint16_t)m_entries.size());
        WriteU16(eocd + 10, (uint16_t)m_entries.size());
        WriteU32(eocd + 12, (uint32_t)(cdSize & 0xFFFFFFFFu));
        WriteU32(eocd + 16, (uint32_t)(cdOffset & 0xFFFFFFFFu));

        bool ok = WriteAll(eocd, sizeof(eocd));
        Close();
        return ok;
    }

    void Close() {
        if (m_file != INVALID_HANDLE_VALUE) {
            CloseHandle(m_file);
            m_file = INVALID_HANDLE_VALUE;
        }
    }

    ~StoreZipWriter() { Close(); }

private:
    struct Entry {
        std::string name;
        uint32_t crc = 0;
        uint32_t size = 0;
        uint32_t localOffset = 0;
        WORD dosTime = 0;
        WORD dosDate = 0;
    };

    HANDLE m_file = INVALID_HANDLE_VALUE;
    uint64_t m_offset = 0;
    std::vector<Entry> m_entries;

    bool WriteAll(const void* data, size_t len) {
        DWORD written = 0;
        if (!WriteFile(m_file, data, (DWORD)len, &written, nullptr) || written != len) {
            return false;
        }
        m_offset += written;
        return true;
    }

    static void WriteU16(uint8_t* p, uint16_t v) {
        p[0] = (uint8_t)(v & 0xFF);
        p[1] = (uint8_t)((v >> 8) & 0xFF);
    }

    static void WriteU32(uint8_t* p, uint32_t v) {
        p[0] = (uint8_t)(v & 0xFF);
        p[1] = (uint8_t)((v >> 8) & 0xFF);
        p[2] = (uint8_t)((v >> 16) & 0xFF);
        p[3] = (uint8_t)((v >> 24) & 0xFF);
    }
};

// ============================================================================
// Pure C++ Uncompressed TAR Writer (USTAR + GNU LongLink, zero CRC32, chunked)
// ============================================================================

class UstarTarWriter {
public:
    bool Open(const std::wstring& path) {
        m_file = CreateFileW(path.c_str(), GENERIC_WRITE, 0, nullptr, CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, nullptr);
        return m_file != INVALID_HANDLE_VALUE;
    }

    bool AddFile(const std::wstring& diskPath, const std::string& entryNameUtf8, const std::atomic<bool>& cancelled) {
        if (m_file == INVALID_HANDLE_VALUE) return false;
        HANDLE hIn = CreateFileW(diskPath.c_str(), GENERIC_READ, FILE_SHARE_READ | FILE_SHARE_WRITE | FILE_SHARE_DELETE, nullptr, OPEN_EXISTING, FILE_FLAG_SEQUENTIAL_SCAN, nullptr);
        if (hIn == INVALID_HANDLE_VALUE) return false;

        LARGE_INTEGER fileSizeLI = {};
        if (!GetFileSizeEx(hIn, &fileSizeLI)) {
            CloseHandle(hIn);
            return false;
        }
        uint64_t fileSize = (uint64_t)fileSizeLI.QuadPart;

        FILETIME ftWrite = {};
        GetFileTime(hIn, nullptr, nullptr, &ftWrite);
        ULARGE_INTEGER uli;
        uli.LowPart = ftWrite.dwLowDateTime;
        uli.HighPart = ftWrite.dwHighDateTime;
        uint64_t unixTime = (uli.QuadPart > 116444736000000000ULL) ? ((uli.QuadPart - 116444736000000000ULL) / 10000000ULL) : 0;

        if (entryNameUtf8.size() > 100) {
            if (!WriteLongNameHeader(entryNameUtf8)) {
                CloseHandle(hIn);
                return false;
            }
        }

        uint8_t hdr[512] = {};
        size_t nameCopyLen = std::min<size_t>(entryNameUtf8.size(), 100);
        memcpy(hdr, entryNameUtf8.data(), nameCopyLen);
        WriteOctal(hdr + 100, 8, 0100644);
        WriteOctal(hdr + 108, 8, 0);
        WriteOctal(hdr + 116, 8, 0);
        WriteOctal(hdr + 124, 12, fileSize);
        WriteOctal(hdr + 136, 12, unixTime);
        hdr[156] = '0'; // regular file
        memcpy(hdr + 257, "ustar", 5);
        hdr[263] = '0';
        hdr[264] = '0';
        FinalizeChecksum(hdr);

        if (!WriteAll(hdr, 512)) {
            CloseHandle(hIn);
            return false;
        }

        const size_t kBufSize = 1024 * 1024;
        std::vector<uint8_t> buf(kBufSize);
        uint64_t bytesWritten = 0;
        DWORD readBytes = 0;
        while (ReadFile(hIn, buf.data(), (DWORD)kBufSize, &readBytes, nullptr) && readBytes > 0) {
            if (cancelled.load()) {
                CloseHandle(hIn);
                return false;
            }
            if (!WriteAll(buf.data(), readBytes)) {
                CloseHandle(hIn);
                return false;
            }
            bytesWritten += readBytes;
        }
        CloseHandle(hIn);

        size_t rem = (size_t)(bytesWritten % 512);
        if (rem != 0) {
            uint8_t pad[512] = {};
            if (!WriteAll(pad, 512 - rem)) return false;
        }
        return true;
    }

    bool AddFolderRecursive(const std::wstring& folderPath, const std::string& relPrefix, const std::atomic<bool>& cancelled) {
        std::wstring pattern = folderPath;
        if (!pattern.empty() && pattern.back() != L'\\' && pattern.back() != L'/') {
            pattern += L'\\';
        }
        pattern += L'*';

        WIN32_FIND_DATAW fd;
        HANDLE hFind = FindFirstFileW(pattern.c_str(), &fd);
        if (hFind == INVALID_HANDLE_VALUE) return true;

        bool ok = true;
        do {
            if (cancelled.load()) { ok = false; break; }
            if (wcscmp(fd.cFileName, L".") == 0 || wcscmp(fd.cFileName, L"..") == 0) continue;

            std::wstring full = folderPath;
            if (!full.empty() && full.back() != L'\\' && full.back() != L'/') full += L'\\';
            full += fd.cFileName;

            std::string entryUtf8 = relPrefix.empty()
                ? WideToUtf8(fd.cFileName)
                : (relPrefix + "/" + WideToUtf8(fd.cFileName));

            if (fd.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) {
                if (!(fd.dwFileAttributes & FILE_ATTRIBUTE_REPARSE_POINT)) {
                    if (!AddFolderRecursive(full, entryUtf8, cancelled)) { ok = false; break; }
                }
            } else {
                if (!AddFile(full, entryUtf8, cancelled)) { ok = false; break; }
            }
        } while (FindNextFileW(hFind, &fd));

        FindClose(hFind);
        return ok;
    }

    bool Finalize() {
        if (m_file == INVALID_HANDLE_VALUE) return false;
        uint8_t eof[1024] = {};
        bool ok = WriteAll(eof, sizeof(eof));
        Close();
        return ok;
    }

    void Close() {
        if (m_file != INVALID_HANDLE_VALUE) {
            CloseHandle(m_file);
            m_file = INVALID_HANDLE_VALUE;
        }
    }

    ~UstarTarWriter() { Close(); }

private:
    HANDLE m_file = INVALID_HANDLE_VALUE;

    bool WriteAll(const void* data, size_t len) {
        DWORD written = 0;
        return WriteFile(m_file, data, (DWORD)len, &written, nullptr) && written == len;
    }

    bool WriteLongNameHeader(const std::string& longName) {
        uint8_t hdr[512] = {};
        memcpy(hdr, "././@LongLink", 13);
        WriteOctal(hdr + 100, 8, 0100644);
        WriteOctal(hdr + 108, 8, 0);
        WriteOctal(hdr + 116, 8, 0);
        WriteOctal(hdr + 124, 12, longName.size() + 1);
        WriteOctal(hdr + 136, 12, 0);
        hdr[156] = 'L';
        memcpy(hdr + 257, "ustar  ", 7);
        FinalizeChecksum(hdr);
        if (!WriteAll(hdr, 512)) return false;

        std::vector<uint8_t> data(longName.begin(), longName.end());
        data.push_back(0);
        size_t rem = data.size() % 512;
        if (rem != 0) data.resize(data.size() + (512 - rem), 0);
        return WriteAll(data.data(), data.size());
    }

    static void WriteOctal(uint8_t* dst, size_t width, uint64_t val) {
        char buf[32] = {};
        snprintf(buf, sizeof(buf), "%0*llo", (int)(width - 1), (unsigned long long)val);
        memcpy(dst, buf, width - 1);
        dst[width - 1] = 0;
    }

    static void FinalizeChecksum(uint8_t* hdr) {
        memset(hdr + 148, ' ', 8);
        unsigned int sum = 0;
        for (int i = 0; i < 512; ++i) sum += hdr[i];
        char buf[16] = {};
        snprintf(buf, sizeof(buf), "%06o", sum);
        memcpy(hdr + 148, buf, 6);
        hdr[154] = 0;
        hdr[155] = ' ';
    }
};

std::wstring GetParentDirW(const std::wstring& path) {
    std::wstring trimmed = path;
    while (trimmed.size() > 1 && (trimmed.back() == L'\\' || trimmed.back() == L'/')) {
        trimmed.pop_back();
    }
    size_t pos = trimmed.find_last_of(L"\\/");
    if (pos == std::wstring::npos) return L".";
    if (pos == 2 && trimmed[1] == L':') return trimmed.substr(0, 3);
    return trimmed.substr(0, pos);
}

std::wstring Resolve7zPath(const Settings& settings) {
    if (!settings.sevenZipPath.empty() && IsFileW(settings.sevenZipPath)) {
        return settings.sevenZipPath;
    }
    wchar_t found[MAX_PATH] = {};
    if (!settings.sevenZipPath.empty()) {
        DWORD len = SearchPathW(nullptr, settings.sevenZipPath.c_str(), L".exe", MAX_PATH, found, nullptr);
        if (len > 0 && len < MAX_PATH) return found;
    }
    DWORD len = SearchPathW(nullptr, L"7z.exe", nullptr, MAX_PATH, found, nullptr);
    if (len > 0 && len < MAX_PATH) return found;

    const wchar_t* commonPaths[] = {
        L"C:\\Program Files\\7-Zip\\7z.exe",
        L"C:\\Program Files (x86)\\7-Zip\\7z.exe"
    };
    for (const wchar_t* p : commonPaths) {
        if (IsFileW(p)) return p;
    }
    return L"";
}

bool RunHiddenProcessWait(
    const std::wstring& cmdLine,
    const std::atomic<bool>& cancelled,
    std::mutex& procMutex,
    HANDLE& hProcOut,
    DWORD& outExitCode)
{
    outExitCode = (DWORD)-1;
    STARTUPINFOW si = {};
    si.cb = sizeof(si);
    si.dwFlags = STARTF_USESHOWWINDOW;
    si.wShowWindow = SW_HIDE;

    PROCESS_INFORMATION pi = {};
    std::vector<wchar_t> cmdBuf(cmdLine.begin(), cmdLine.end());
    cmdBuf.push_back(L'\0');

    if (!CreateProcessW(nullptr, cmdBuf.data(), nullptr, nullptr, FALSE, CREATE_NO_WINDOW, nullptr, nullptr, &si, &pi)) {
        return false;
    }

    {
        std::lock_guard<std::mutex> lock(procMutex);
        hProcOut = pi.hProcess;
    }

    while (WaitForSingleObject(pi.hProcess, 100) == WAIT_TIMEOUT) {
        if (cancelled.load()) {
            TerminateProcess(pi.hProcess, 1);
            break;
        }
    }

    GetExitCodeProcess(pi.hProcess, &outExitCode);

    {
        std::lock_guard<std::mutex> lock(procMutex);
        hProcOut = nullptr;
    }
    CloseHandle(pi.hThread);
    CloseHandle(pi.hProcess);
    return !cancelled.load() && outExitCode == 0;
}

bool CreateArchiveWithTarExe(
    const std::wstring& outPath,
    const std::vector<std::wstring>& items,
    bool gzipMode,
    int compressionLevel,
    const std::atomic<bool>& cancelled,
    std::mutex& procMutex,
    HANDLE& hProcOut)
{
    wchar_t sysTar[MAX_PATH] = {};
    DWORD len = SearchPathW(nullptr, L"tar.exe", nullptr, MAX_PATH, sysTar, nullptr);
    if (len == 0 || len >= MAX_PATH) {
        wcscpy_s(sysTar, L"C:\\Windows\\System32\\tar.exe");
        if (!IsFileW(sysTar)) return false;
    }

    std::wstring cmd = L"\"" + std::wstring(sysTar) + L"\"";
    if (gzipMode) {
        int gzLvl = (compressionLevel <= 0) ? 1 : compressionLevel;
        cmd += L" -czf \"" + outPath + L"\" --options gzip:compression-level=" + std::to_wstring(gzLvl);
    } else {
        cmd += L" -a -c -f \"" + outPath + L"\"";
    }

    for (const auto& item : items) {
        std::wstring parent = GetParentDirW(item);
        std::wstring name = GetFileNameW(item);
        if (parent.size() == 3 && parent[1] == L':' && parent[2] == L'\\') {
            // Avoid trailing \" being parsed as an escaped quote by tar.exe
            parent += L".";
        } else if (parent.size() >= 2 && parent.back() == L'\\') {
            parent.pop_back();
        }
        cmd += L" -C \"" + parent + L"\" \"" + name + L"\"";
    }

    DWORD exitCode = (DWORD)-1;
    return RunHiddenProcessWait(cmd, cancelled, procMutex, hProcOut, exitCode) && IsFileW(outPath);
}

bool CreateArchiveWith7z(
    const std::wstring& sevenZipExe,
    const std::wstring& outPath,
    const std::wstring& typeFlag, // L"7z" or L"zip"
    int compressionLevel,
    const std::vector<std::wstring>& items,
    const std::atomic<bool>& cancelled,
    std::mutex& procMutex,
    HANDLE& hProcOut)
{
    std::wstring cmd = L"\"" + sevenZipExe + L"\" a -t" + typeFlag
        + L" -mx=" + std::to_wstring(compressionLevel)
        + L" -y \"" + outPath + L"\"";

    for (const auto& item : items) {
        cmd += L" \"" + item + L"\"";
    }

    DWORD exitCode = (DWORD)-1;
    return RunHiddenProcessWait(cmd, cancelled, procMutex, hProcOut, exitCode) && IsFileW(outPath);
}

// ============================================================================
// HTTP Helpers (WinHTTP) & GitHub Instance Discovery
// ============================================================================

struct SendInstance {
    std::string url;
    std::string host;
    std::string country;
    std::string slug;
    double uptime = 99.0;
    uint64_t pingMs = 9999;
    bool isAlive = false;
    int maxDownloads = 10;
    int64_t maxExpireSec = 172800;
    uint64_t maxFileSize = 2684354560ULL;
};

bool HttpGetUtf8(const std::string& fullUrl, int timeoutMs, std::string& outBody, DWORD& outStatus, uint64_t& outElapsedMs) {
    outBody.clear();
    outStatus = 0;
    outElapsedMs = 9999;

    std::wstring wUrl = Utf8ToWide(fullUrl);
    URL_COMPONENTS uc = {};
    uc.dwStructSize = sizeof(uc);
    wchar_t hostBuf[256] = {};
    wchar_t pathBuf[2048] = {};
    uc.lpszHostName = hostBuf;
    uc.dwHostNameLength = ARRAYSIZE(hostBuf);
    uc.lpszUrlPath = pathBuf;
    uc.dwUrlPathLength = ARRAYSIZE(pathBuf);

    if (!WinHttpCrackUrl(wUrl.c_str(), (DWORD)wUrl.size(), 0, &uc)) {
        return false;
    }

    ULONGLONG tStart = GetTickCount64();

    HINTERNET hSession = WinHttpOpen(L"ffsend-wh-mod/0.1", WINHTTP_ACCESS_TYPE_DEFAULT_PROXY, WINHTTP_NO_PROXY_NAME, WINHTTP_NO_PROXY_BYPASS, 0);
    if (!hSession) return false;

    WinHttpSetTimeouts(hSession, timeoutMs, timeoutMs, timeoutMs, timeoutMs);

    HINTERNET hConnect = WinHttpConnect(hSession, hostBuf, uc.nPort, 0);
    if (!hConnect) {
        WinHttpCloseHandle(hSession);
        return false;
    }

    DWORD flags = (uc.nScheme == INTERNET_SCHEME_HTTPS) ? WINHTTP_FLAG_SECURE : 0;
    HINTERNET hRequest = WinHttpOpenRequest(hConnect, L"GET", pathBuf, nullptr, WINHTTP_NO_REFERER, WINHTTP_DEFAULT_ACCEPT_TYPES, flags);
    if (!hRequest) {
        WinHttpCloseHandle(hConnect);
        WinHttpCloseHandle(hSession);
        return false;
    }

    bool ok = false;
    if (WinHttpSendRequest(hRequest, WINHTTP_NO_ADDITIONAL_HEADERS, 0, WINHTTP_NO_REQUEST_DATA, 0, 0, 0) &&
        WinHttpReceiveResponse(hRequest, nullptr)) {

        outElapsedMs = GetTickCount64() - tStart;

        DWORD statusSize = sizeof(outStatus);
        WinHttpQueryHeaders(hRequest, WINHTTP_QUERY_STATUS_CODE | WINHTTP_QUERY_FLAG_NUMBER, WINHTTP_HEADER_NAME_BY_INDEX, &outStatus, &statusSize, WINHTTP_NO_HEADER_INDEX);

        if (outStatus == 200) {
            char buf[4096];
            DWORD read = 0;
            while (WinHttpReadData(hRequest, buf, sizeof(buf), &read) && read > 0) {
                if (outBody.size() + read > 256 * 1024) break;
                outBody.append(buf, read);
            }
            ok = true;
        }
    } else {
        outElapsedMs = GetTickCount64() - tStart;
    }

    WinHttpCloseHandle(hRequest);
    WinHttpCloseHandle(hConnect);
    WinHttpCloseHandle(hSession);
    return ok;
}

bool ExtractJsonUint64(const std::string& json, const char* key, uint64_t& outVal) {
    std::string needle = std::string("\"") + key + "\"";
    size_t pos = json.find(needle);
    if (pos == std::string::npos) return false;
    pos = json.find(':', pos + needle.size());
    if (pos == std::string::npos) return false;
    ++pos;
    while (pos < json.size() && (json[pos] == ' ' || json[pos] == '\t' || json[pos] == '\r' || json[pos] == '\n')) ++pos;
    if (pos >= json.size() || json[pos] < '0' || json[pos] > '9') return false;
    outVal = strtoull(json.c_str() + pos, nullptr, 10);
    return true;
}

bool ExtractJsonString(const std::string& json, const char* key, std::string& outVal) {
    std::string needle = std::string("\"") + key + "\"";
    size_t pos = json.find(needle);
    if (pos == std::string::npos) return false;
    pos = json.find(':', pos + needle.size());
    if (pos == std::string::npos) return false;
    pos = json.find('"', pos + 1);
    if (pos == std::string::npos) return false;
    size_t end = json.find('"', pos + 1);
    if (end == std::string::npos) return false;
    outVal = json.substr(pos + 1, end - pos - 1);
    return true;
}

std::string ExtractHostFromUrl(const std::string& url) {
    size_t p = url.find("://");
    size_t start = (p == std::string::npos) ? 0 : (p + 3);
    size_t end = url.find_first_of("/:?#", start);
    return (end == std::string::npos) ? url.substr(start) : url.substr(start, end - start);
}

std::vector<SendInstance> DiscoverInstances(const std::vector<std::wstring>& manualListW, bool useGitHub) {
    std::vector<SendInstance> list;
    std::unordered_set<std::string> seen;

    auto addInst = [&](const std::string& url, const std::string& country, const std::string& slug, double defaultUptime) {
        std::string clean = TrimA(url);
        while (!clean.empty() && clean.back() == '/') clean.pop_back();
        if (clean.empty()) return;
        if (clean.rfind("http://", 0) != 0 && clean.rfind("https://", 0) != 0) {
            clean = "https://" + clean;
        }
        if (seen.insert(clean).second) {
            SendInstance inst;
            inst.url = clean;
            inst.host = ExtractHostFromUrl(clean);
            inst.country = country;
            inst.slug = slug;
            inst.uptime = defaultUptime;
            list.push_back(std::move(inst));
        }
    };

    // 1. User-configured manual instances list (highest priority)
    size_t manualCount = 0;
    for (const auto& entryW : manualListW) {
        std::string entry = TrimA(WideToUtf8(entryW));
        if (!entry.empty() && entry[0] != '#') {
            std::string host = ExtractHostFromUrl(entry);
            std::string slug = host;
            for (char& ch : slug) {
                if (ch == '.') ch = '-';
            }
            addInst(entry, "Manual", slug, 99.0);
            manualCount++;
        }
    }

    // 2. Built-in EU defaults only when manualInstances is empty
    if (manualCount == 0) {
        addInst("https://send.turingpoint.de", "Germany", "send-turingpoint-de", 99.24);
        addInst("https://send.codespace.cz", "Czechia", "send-codespace-cz", 99.42);
        addInst("https://upload.nolog.cz", "Czechia", "upload-nolog-cz", 99.93);
        addInst("https://drop.chapril.org", "Germany", "drop-chapril-org", 99.49);
        addInst("https://send.vis.ee", "Netherlands", "send-vis-ee", 99.75);
    }

    if (useGitHub) {
        std::string md;
        DWORD status = 0;
        uint64_t elapsed = 0;
        if (HttpGetUtf8("https://raw.githubusercontent.com/timvisee/send-instances/master/README.md", 1500, md, status, elapsed)) {
            size_t pos = 0;
            while (pos < md.size()) {
                size_t lineEnd = md.find('\n', pos);
                std::string line = (lineEnd == std::string::npos) ? md.substr(pos) : md.substr(pos, lineEnd - pos);
                pos = (lineEnd == std::string::npos) ? md.size() : (lineEnd + 1);

                size_t imgEnd = line.find('>');
                if (imgEnd == std::string::npos || line.find("<img") == std::string::npos) continue;

                size_t httpPos = line.find("https://", imgEnd);
                if (httpPos == std::string::npos) continue;
                size_t urlEnd = line.find_first_of(" \t|", httpPos);
                if (urlEnd == std::string::npos) continue;
                std::string url = line.substr(httpPos, urlEnd - httpPos);

                // Parse pipe-separated columns: url | size | time | dl | notes | country | version | uptime
                std::vector<std::string> cols;
                size_t colStart = 0;
                while (colStart <= line.size()) {
                    size_t pipe = line.find('|', colStart);
                    cols.push_back(TrimA((pipe == std::string::npos) ? line.substr(colStart) : line.substr(colStart, pipe - colStart)));
                    if (pipe == std::string::npos) break;
                    colStart = pipe + 1;
                }
                std::string country;
                if (cols.size() >= 6) {
                    // Strip non-ASCII flag emoji bytes for clean GDI rendering
                    for (char ch : cols[5]) {
                        if ((unsigned char)ch < 128) country.push_back(ch);
                    }
                    country = TrimA(country);
                }

                std::string slug;
                size_t apiMarker = line.find("api%2F");
                if (apiMarker != std::string::npos) {
                    size_t slugStart = apiMarker + 6;
                    size_t slugEnd = line.find("%2Fuptime.json", slugStart);
                    if (slugEnd != std::string::npos) {
                        slug = line.substr(slugStart, slugEnd - slugStart);
                    }
                }

                if (!slug.empty()) {
                    addInst(url, country, slug, 99.0);
                }
            }
        }
    }

    return list;
}

struct ProbeBatch {
    std::mutex mtx;
    std::vector<SendInstance> items;
    std::atomic<int> remaining{0};
    std::atomic<int> aliveEligibleCount{0};
    std::atomic<bool> done{false};
};

std::vector<SendInstance> EvaluateInstances(
    std::vector<SendInstance> candidates,
    uint64_t totalInputSize,
    bool checkPing,
    bool checkUptime,
    int minUptimePercent,
    const std::atomic<bool>& cancelled)
{
    if (candidates.empty()) return {};

    // Fast path: if ping test is disabled, probe servers sequentially in list order and return the first working one immediately
    if (!checkPing) {
        std::vector<SendInstance> result;
        for (auto item : candidates) {
            if (cancelled.load()) break;
            std::string body;
            DWORD status = 0;
            uint64_t elapsed = 9999;
            if (HttpGetUtf8(item.url + "/config", 1500, body, status, elapsed) && status == 200) {
                item.pingMs = elapsed;
                uint64_t val = 0;
                if (ExtractJsonUint64(body, "MAX_DOWNLOADS", val) && val > 0) item.maxDownloads = (int)val;
                if (ExtractJsonUint64(body, "MAX_EXPIRE_SECONDS", val) && val > 0) item.maxExpireSec = (int64_t)val;
                if (ExtractJsonUint64(body, "MAX_FILE_SIZE", val) && val > 0) item.maxFileSize = val;
                item.isAlive = true;

                if (checkUptime && !item.slug.empty()) {
                    std::string upBody;
                    DWORD upStatus = 0;
                    uint64_t upElapsed = 0;
                    std::string uptimeUrl = "https://raw.githubusercontent.com/tdulcet/send-instances-status/HEAD/api/" + item.slug + "/uptime.json";
                    if (HttpGetUtf8(uptimeUrl, 1200, upBody, upStatus, upElapsed) && upStatus == 200) {
                        std::string msg;
                        if (ExtractJsonString(upBody, "message", msg)) {
                            double up = strtod(msg.c_str(), nullptr);
                            if (up > 0.0) item.uptime = up;
                        }
                        std::string color;
                        if (ExtractJsonString(upBody, "color", color) && color == "red") item.uptime = 30.0;
                    }
                }

                bool sizeOk = (totalInputSize == 0 || item.maxFileSize == 0 || item.maxFileSize >= totalInputSize);
                bool uptimeOk = (!checkUptime || item.uptime >= (double)minUptimePercent);
                if (sizeOk && uptimeOk) {
                    result.push_back(std::move(item));
                    break;
                }
            }
        }
        return result;
    }

    // Parallel racing with early exit using tracked threads so Wh_ModUninit waits for all probes.
    auto batch = std::make_shared<ProbeBatch>();
    batch->items = std::move(candidates);
    int totalTasks = (int)batch->items.size() * (checkUptime ? 2 : 1);
    batch->remaining.store(totalTasks);

    for (size_t i = 0; i < batch->items.size(); ++i) {
        // 1. Probe /config and measure ping
        bool spawnedConfig = SpawnTrackedThread([batch, i, totalInputSize, checkUptime, minUptimePercent]() {
            if (!g_unloading.load()) {
                SendInstance localCopy;
                {
                    std::lock_guard<std::mutex> lock(batch->mtx);
                    localCopy = batch->items[i];
                }
                std::string body;
                DWORD status = 0;
                uint64_t elapsed = 9999;
                if (HttpGetUtf8(localCopy.url + "/config", 1500, body, status, elapsed) && status == 200) {
                    uint64_t maxDl = localCopy.maxDownloads;
                    uint64_t maxExp = localCopy.maxExpireSec;
                    uint64_t maxSz = localCopy.maxFileSize;
                    uint64_t val = 0;
                    if (ExtractJsonUint64(body, "MAX_DOWNLOADS", val) && val > 0) maxDl = val;
                    if (ExtractJsonUint64(body, "MAX_EXPIRE_SECONDS", val) && val > 0) maxExp = val;
                    if (ExtractJsonUint64(body, "MAX_FILE_SIZE", val) && val > 0) maxSz = val;

                    bool sizeOk = (totalInputSize == 0 || maxSz == 0 || maxSz >= totalInputSize);
                    bool uptimeOk = true;
                    {
                        std::lock_guard<std::mutex> lock(batch->mtx);
                        batch->items[i].pingMs = elapsed;
                        batch->items[i].maxDownloads = (int)maxDl;
                        batch->items[i].maxExpireSec = (int64_t)maxExp;
                        batch->items[i].maxFileSize = maxSz;
                        batch->items[i].isAlive = true;
                        uptimeOk = (!checkUptime || batch->items[i].uptime >= (double)minUptimePercent);
                    }
                    if (sizeOk && uptimeOk) {
                        batch->aliveEligibleCount.fetch_add(1);
                    }
                } else {
                    std::lock_guard<std::mutex> lock(batch->mtx);
                    batch->items[i].pingMs = elapsed;
                }
            }
            batch->remaining.fetch_sub(1);
        });
        if (!spawnedConfig) {
            batch->remaining.fetch_sub(1);
        }

        // 2. Fetch live uptime from GitHub status API (optional)
        if (checkUptime) {
            bool spawnedUptime = SpawnTrackedThread([batch, i]() {
                if (!g_unloading.load()) {
                    std::string slug;
                    {
                        std::lock_guard<std::mutex> lock(batch->mtx);
                        slug = batch->items[i].slug;
                    }
                    if (!slug.empty()) {
                        std::string uptimeUrl = "https://raw.githubusercontent.com/tdulcet/send-instances-status/HEAD/api/" + slug + "/uptime.json";
                        std::string body;
                        DWORD status = 0;
                        uint64_t elapsed = 0;
                        if (HttpGetUtf8(uptimeUrl, 1200, body, status, elapsed) && status == 200) {
                            double upVal = -1.0;
                            std::string msg;
                            if (ExtractJsonString(body, "message", msg)) {
                                double parsed = strtod(msg.c_str(), nullptr);
                                if (parsed > 0.0) upVal = parsed;
                            }
                            std::string color;
                            if (ExtractJsonString(body, "color", color) && color == "red") {
                                upVal = 30.0;
                            }
                            if (upVal > 0.0) {
                                std::lock_guard<std::mutex> lock(batch->mtx);
                                batch->items[i].uptime = upVal;
                            }
                        }
                    }
                }
                batch->remaining.fetch_sub(1);
            });
            if (!spawnedUptime) {
                batch->remaining.fetch_sub(1);
            }
        }
    }

    // Wait smartly: up to 1800ms max, OR stop just 180ms after the first eligible server responds!
    ULONGLONG startWait = GetTickCount64();
    ULONGLONG firstAliveTime = 0;
    while (!cancelled.load() && !g_unloading.load()) {
        int rem = batch->remaining.load();
        if (rem <= 0) break;

        ULONGLONG now = GetTickCount64();
        if (batch->aliveEligibleCount.load() > 0) {
            if (firstAliveTime == 0) firstAliveTime = now;
            if (now - firstAliveTime >= 180) break; // Grace window for slightly faster neighbor
        }
        if (now - startWait >= 1800) break;
        Sleep(20);
    }

    std::vector<SendInstance> eligible;
    {
        std::lock_guard<std::mutex> lock(batch->mtx);
        for (const auto& c : batch->items) {
            if (c.isAlive && (!checkUptime || c.uptime >= (double)minUptimePercent)) {
                if (totalInputSize == 0 || c.maxFileSize == 0 || c.maxFileSize >= totalInputSize) {
                    eligible.push_back(c);
                }
            }
        }
    }

    std::sort(eligible.begin(), eligible.end(), [](const SendInstance& a, const SendInstance& b) {
        return a.pingMs < b.pingMs;
    });

    return eligible;
}

// ============================================================================
// Progress Parsing from ffsend stderr
// ============================================================================

bool ParseFfsendProgressLine(const std::string& line, const std::string& hostName, const wchar_t* etaPrefix, int& outPct, std::wstring& outStatus) {
    // Example: Encrypt & Upload 583.85 KB / 5.00 MB [==>----------------] 11.40 % 1.37 MB/s 3s
    size_t start = line.find("Encrypt & Upload");
    if (start == std::string::npos) return false;
    start += 16;

    size_t slash = line.find('/', start);
    if (slash == std::string::npos) return false;
    std::string up = TrimA(line.substr(start, slash - start));

    size_t lbrack = line.find('[', slash + 1);
    if (lbrack == std::string::npos) return false;
    std::string total = TrimA(line.substr(slash + 1, lbrack - slash - 1));

    size_t rbrack = line.find(']', lbrack + 1);
    if (rbrack == std::string::npos) return false;

    size_t pctPos = line.find('%', rbrack + 1);
    if (pctPos == std::string::npos) return false;
    std::string pctStr = TrimA(line.substr(rbrack + 1, pctPos - rbrack - 1));
    double pctVal = strtod(pctStr.c_str(), nullptr);
    outPct = (int)std::min(100.0, std::max(0.0, std::round(pctVal)));

    std::string rest = TrimA(line.substr(pctPos + 1));
    std::string speed;
    std::string eta;
    if (!rest.empty()) {
        // e.g. "1.37 MB/s 3s"
        size_t sPos = rest.find("/s");
        if (sPos != std::string::npos) {
            speed = TrimA(rest.substr(0, sPos + 2));
            eta = TrimA(rest.substr(sPos + 2));
        } else {
            speed = rest;
        }
    }

    std::wstring status = Utf8ToWide(hostName) + L" \u2022 " + Utf8ToWide(up) + L" / " + Utf8ToWide(total)
        + L" (" + std::to_wstring(outPct) + L"%)";
    if (!speed.empty()) {
        status += L" \u2022 " + Utf8ToWide(speed);
    }
    if (!eta.empty()) {
        status += L" \u2022 " + std::wstring(etaPrefix ? etaPrefix : L"eta ") + Utf8ToWide(eta);
    }
    outStatus = std::move(status);
    return true;
}

std::string ExtractShareUrlFromStdout(const std::string& stdoutText) {
    size_t pos = 0;
    while (pos < stdoutText.size()) {
        size_t end = stdoutText.find_first_of("\r\n", pos);
        std::string line = TrimA((end == std::string::npos) ? stdoutText.substr(pos) : stdoutText.substr(pos, end - pos));
        if (line.rfind("https://", 0) == 0 || line.rfind("http://", 0) == 0) {
            return line;
        }
        if (end == std::string::npos) break;
        pos = end + 1;
    }
    return {};
}

// ============================================================================
// Upload Dialog State & Win32 UI
// ============================================================================

struct UploadDialogState {
    std::vector<std::wstring> filePaths;
    Settings settings;
    HWND hwnd = nullptr;
    HWND hTitle = nullptr;
    HWND hStatus = nullptr;
    HWND hProgress = nullptr;
    HWND hLink = nullptr;
    HWND hCloseBtn = nullptr;
    HWND hIconCtrl = nullptr;
    HFONT hFontRegular = nullptr;
    HFONT hFontBold = nullptr;
    HBRUSH hBgBrush = nullptr;
    HBRUSH hEditBrush = nullptr;
    HICON hDialogIcon = nullptr;
    bool isDark = false;
    double dpiScale = 1.0;
    bool isMarquee = true;
    bool isError = false;
    bool isSuccess = false;
    std::atomic<bool> cancelled{false};
    std::mutex procMutex;
    HANDLE hUploadProc = nullptr;
    std::thread workerThread;
};

void PostStatus(HWND hwnd, const std::wstring& text, bool isError = false, bool isSuccess = false) {
    if (!hwnd || !IsWindow(hwnd)) return;
    auto* msg = new std::wstring(text);
    PostMessageW(hwnd, WM_APP_UPDATE_STATUS, (WPARAM)((isError ? 1 : 0) | (isSuccess ? 2 : 0)), (LPARAM)msg);
}

void PostTitle(HWND hwnd, const std::wstring& text) {
    if (!hwnd || !IsWindow(hwnd)) return;
    auto* msg = new std::wstring(text);
    PostMessageW(hwnd, WM_APP_UPDATE_TITLE, 0, (LPARAM)msg);
}

void PostProgress(HWND hwnd, int pct, bool marquee) {
    if (!hwnd || !IsWindow(hwnd)) return;
    PostMessageW(hwnd, WM_APP_UPDATE_PROGRESS, (WPARAM)pct, (LPARAM)(marquee ? 1 : 0));
}

struct DonePayload {
    bool success = false;
    std::wstring statusText;
    std::wstring linkOrError;
};

void PostDone(HWND hwnd, bool success, const std::wstring& statusText, const std::wstring& linkOrError) {
    if (!hwnd || !IsWindow(hwnd)) return;
    auto* p = new DonePayload{success, statusText, linkOrError};
    PostMessageW(hwnd, WM_APP_UPLOAD_DONE, 0, (LPARAM)p);
}

void RunUploadWorker(UploadDialogState* st) {
    std::wstring tempSubDir;
    std::wstring tempZipPath;
    HWND hwnd = st->hwnd;
    const LocalizedStrings& tr = GetLocalizedStrings(st->settings.language);

    auto cleanupTemp = [&]() {
        if (!tempZipPath.empty()) {
            DeleteFileW(tempZipPath.c_str());
            tempZipPath.clear();
        }
        if (!tempSubDir.empty()) {
            RemoveDirectoryW(tempSubDir.c_str());
            tempSubDir.clear();
        }
    };

    try {
        std::wstring ffsendExe = ResolveFfsendPath(st->settings);
        if (!IsFileW(ffsendExe)) {
            PostDone(hwnd, false, tr.ffsendNotFound, tr.ffsendNotFoundHint);
            return;
        }

        uint64_t totalInputSize = CalculateTotalInputSize(st->filePaths);

        // Fast path: probe manual/built-in instances first (zero GitHub README delay!)
        PostStatus(hwnd, st->settings.checkPing ? tr.checkingPing : tr.checkingConn);

        auto candidates = DiscoverInstances(st->settings.manualInstances, false);
        if (st->cancelled.load()) return;

        auto eligible = EvaluateInstances(candidates, totalInputSize, st->settings.checkPing, st->settings.checkUptime, st->settings.minUptimePercent, st->cancelled);
        if (st->cancelled.load()) return;

        // Only query GitHub send-instances directory if none of the manual/default servers responded/fit
        if (eligible.empty() && st->settings.useGitHubDiscovery) {
            PostStatus(hwnd, tr.searchingBackupGitHub);
            candidates = DiscoverInstances(st->settings.manualInstances, true);
            if (st->cancelled.load()) return;
            eligible = EvaluateInstances(candidates, totalInputSize, st->settings.checkPing, st->settings.checkUptime, st->settings.minUptimePercent, st->cancelled);
            if (st->cancelled.load()) return;
        }

        if (eligible.empty()) {
            uint64_t maxLimit = 0;
            bool anyAlive = false;
            for (const auto& c : candidates) {
                if (c.isAlive) {
                    anyAlive = true;
                    if (c.maxFileSize > maxLimit) maxLimit = c.maxFileSize;
                }
            }
            if (anyAlive && maxLimit > 0 && totalInputSize > maxLimit) {
                wchar_t errBuf[256];
                swprintf_s(errBuf, tr.fileTooLargeFmt, FormatBytesW(totalInputSize).c_str(), FormatBytesW(maxLimit).c_str());
                PostDone(hwnd, false, tr.fileTooLarge, errBuf);
            } else {
                PostDone(hwnd, false, tr.noConnection, tr.noConnectionHint);
            }
            return;
        }

        const SendInstance& best = eligible[0];
        std::wstring targetFileToUpload;
        bool needZip = (st->filePaths.size() > 1) || (st->filePaths.size() == 1 && IsDirectoryW(st->filePaths[0]));

        if (needZip) {
            ArchiveFormat fmt = st->settings.archiveFormat;
            int level = st->settings.compressionLevel;

            std::wstring ext = L".zip";
            std::wstring actionLabel = L"ZIP...";
            if (fmt == ArchiveFormat::Tar) {
                ext = L".tar";
                actionLabel = L"TAR...";
            } else if (fmt == ArchiveFormat::TarGz) {
                ext = L".tar.gz";
                actionLabel = L"TAR.GZ (" + std::to_wstring(level <= 0 ? 1 : level) + L")...";
            } else if (fmt == ArchiveFormat::SevenZip) {
                ext = L".7z";
                actionLabel = (level <= 0)
                    ? L"7Z (Store)..."
                    : (L"7Z (" + std::to_wstring(level) + L")...");
            } else if (level > 0) {
                actionLabel = L"ZIP (" + std::to_wstring(level) + L")...";
            }

            wchar_t statusBuf[256];
            swprintf_s(statusBuf, tr.packingFmt,
                Utf8ToWide(best.host).c_str(), (unsigned long long)best.pingMs, best.uptime, actionLabel.c_str());
            PostStatus(hwnd, statusBuf);

            std::wstring archiveName;
            if (st->filePaths.size() == 1) {
                archiveName = GetFileNameW(st->filePaths[0]) + ext;
            } else {
                archiveName = GetFileNameWithoutExtW(st->filePaths[0]) + tr.packSuffix + ext;
            }

            std::wstring baseStorageDir;
            wchar_t storageBuf[MAX_PATH] = {};
            if (Wh_GetModStoragePath(storageBuf, ARRAYSIZE(storageBuf)) && storageBuf[0] != L'\0') {
                baseStorageDir = storageBuf;
            } else {
                wchar_t tempDir[MAX_PATH] = {};
                GetTempPathW(MAX_PATH, tempDir);
                baseStorageDir = tempDir;
            }
            if (!baseStorageDir.empty() && baseStorageDir.back() != L'\\') {
                baseStorageDir.push_back(L'\\');
            }
            CreateDirectoryW(baseStorageDir.c_str(), nullptr);

            wchar_t uniqueDirName[96];
            swprintf_s(uniqueDirName, L"upload-%lu-%llu",
                (unsigned long)GetCurrentThreadId(), (unsigned long long)GetTickCount64());
            tempSubDir = baseStorageDir + uniqueDirName;
            if (!CreateDirectoryW(tempSubDir.c_str(), nullptr) && GetLastError() != ERROR_ALREADY_EXISTS) {
                tempSubDir.clear();
                PostDone(hwnd, false, tr.unexpectedError, L"Could not create temporary directory.");
                return;
            }
            tempZipPath = tempSubDir + L"\\" + archiveName;

            bool packOk = false;
            if (fmt == ArchiveFormat::Tar) {
                UstarTarWriter tar;
                if (!tar.Open(tempZipPath)) {
                    cleanupTemp();
                    PostDone(hwnd, false, tr.packErrorTar, tempZipPath);
                    return;
                }
                packOk = true;
                for (const auto& item : st->filePaths) {
                    if (st->cancelled.load()) { packOk = false; break; }
                    if (IsFileW(item)) {
                        if (!tar.AddFile(item, WideToUtf8(GetFileNameW(item)), st->cancelled)) { packOk = false; break; }
                    } else if (IsDirectoryW(item)) {
                        std::string rootName = WideToUtf8(GetFileNameW(item));
                        if (!tar.AddFolderRecursive(item, rootName, st->cancelled)) { packOk = false; break; }
                    }
                }
                if (!packOk || !tar.Finalize()) {
                    cleanupTemp();
                    if (!st->cancelled.load()) {
                        PostDone(hwnd, false, tr.packErrorTar, archiveName);
                    }
                    return;
                }
            } else if (fmt == ArchiveFormat::TarGz) {
                packOk = CreateArchiveWithTarExe(tempZipPath, st->filePaths, true, level, st->cancelled, st->procMutex, st->hUploadProc);
                if (!packOk) {
                    cleanupTemp();
                    if (!st->cancelled.load()) {
                        PostDone(hwnd, false, tr.packErrorTarGz, L"tar.exe");
                    }
                    return;
                }
            } else if (fmt == ArchiveFormat::SevenZip) {
                std::wstring sevenZipExe = Resolve7zPath(st->settings);
                if (sevenZipExe.empty()) {
                    cleanupTemp();
                    PostDone(hwnd, false, tr.sevenZipMissing, tr.sevenZipMissingHint);
                    return;
                }
                packOk = CreateArchiveWith7z(sevenZipExe, tempZipPath, L"7z", level, st->filePaths, st->cancelled, st->procMutex, st->hUploadProc);
                if (!packOk) {
                    cleanupTemp();
                    if (!st->cancelled.load()) {
                        PostDone(hwnd, false, tr.packError7z, L"7z.exe");
                    }
                    return;
                }
            } else if (level > 0) {
                // Compressed ZIP: prefer 7z.exe (honors compression level 1/5/9), fallback to built-in tar.exe
                std::wstring sevenZipExe = Resolve7zPath(st->settings);
                if (!sevenZipExe.empty()) {
                    packOk = CreateArchiveWith7z(sevenZipExe, tempZipPath, L"zip", level, st->filePaths, st->cancelled, st->procMutex, st->hUploadProc);
                } else {
                    packOk = CreateArchiveWithTarExe(tempZipPath, st->filePaths, false, level, st->cancelled, st->procMutex, st->hUploadProc);
                }
                if (!packOk) {
                    cleanupTemp();
                    if (!st->cancelled.load()) {
                        PostDone(hwnd, false, tr.packErrorZip, archiveName);
                    }
                    return;
                }
            } else {
                // ZIP Store (instant, zero CPU load, pure C++)
                StoreZipWriter zip;
                if (!zip.Open(tempZipPath)) {
                    cleanupTemp();
                    PostDone(hwnd, false, tr.packErrorZip, tempZipPath);
                    return;
                }
                packOk = true;
                for (const auto& item : st->filePaths) {
                    if (st->cancelled.load()) { packOk = false; break; }
                    if (IsFileW(item)) {
                        if (!zip.AddFile(item, WideToUtf8(GetFileNameW(item)), st->cancelled)) { packOk = false; break; }
                    } else if (IsDirectoryW(item)) {
                        std::string rootName = WideToUtf8(GetFileNameW(item));
                        if (!zip.AddFolderRecursive(item, rootName, st->cancelled)) { packOk = false; break; }
                    }
                }
                if (!packOk || !zip.Finalize()) {
                    cleanupTemp();
                    if (!st->cancelled.load()) {
                        PostDone(hwnd, false, tr.packErrorZip, archiveName);
                    }
                    return;
                }
            }

            targetFileToUpload = tempZipPath;
            PostTitle(hwnd, archiveName);
        } else {
            targetFileToUpload = st->filePaths[0];
        }

        if (st->cancelled.load()) {
            cleanupTemp();
            return;
        }

        // Upload with automatic fallback
        bool uploaded = false;
        std::wstring finalHostW;
        std::wstring shareUrlW;
        std::wstring lastErrorW;
        DWORD lastExitCode = (DWORD)-1;

        for (size_t i = 0; i < eligible.size(); ++i) {
            if (st->cancelled.load()) {
                cleanupTemp();
                return;
            }

            const SendInstance& cur = eligible[i];
            finalHostW = Utf8ToWide(cur.host);

            wchar_t statusBuf[256];
            if (i > 0) {
                swprintf_s(statusBuf, tr.backupSendingFmt,
                    finalHostW.c_str(), (unsigned long long)cur.pingMs, cur.uptime);
            } else {
                swprintf_s(statusBuf, tr.sendingFmt,
                    finalHostW.c_str(), (unsigned long long)cur.pingMs);
            }
            PostStatus(hwnd, statusBuf);
            PostProgress(hwnd, 0, true);

            int effectiveDownloads = std::min(st->settings.downloadLimit, cur.maxDownloads > 0 ? cur.maxDownloads : st->settings.downloadLimit);
            if (effectiveDownloads < 1) effectiveDownloads = 1;

            int64_t desiredExpireSec = (int64_t)st->settings.expiryDays * 86400LL;
            int64_t effectiveExpireSec = (cur.maxExpireSec > 0 && cur.maxExpireSec < desiredExpireSec)
                ? cur.maxExpireSec
                : desiredExpireSec;
            std::wstring expireParam = (effectiveExpireSec >= 86400)
                ? (std::to_wstring(effectiveExpireSec / 86400) + L"d")
                : (std::to_wstring(std::max<int64_t>(1, effectiveExpireSec / 3600)) + L"h");

            std::wstring cmdLine = L"\"" + ffsendExe + L"\" upload --host \"" + Utf8ToWide(cur.url)
                + L"\" -f -d " + std::to_wstring(effectiveDownloads)
                + L" -e " + expireParam
                + L" -c -y \"" + targetFileToUpload + L"\"";

            SECURITY_ATTRIBUTES sa = {};
            sa.nLength = sizeof(sa);
            sa.bInheritHandle = TRUE;

            HANDLE hOutRead = nullptr, hOutWrite = nullptr;
            HANDLE hErrRead = nullptr, hErrWrite = nullptr;
            CreatePipe(&hOutRead, &hOutWrite, &sa, 0);
            CreatePipe(&hErrRead, &hErrWrite, &sa, 0);
            SetHandleInformation(hOutRead, HANDLE_FLAG_INHERIT, 0);
            SetHandleInformation(hErrRead, HANDLE_FLAG_INHERIT, 0);

            STARTUPINFOW si = {};
            si.cb = sizeof(si);
            si.dwFlags = STARTF_USESTDHANDLES | STARTF_USESHOWWINDOW;
            si.wShowWindow = SW_HIDE;
            si.hStdOutput = hOutWrite;
            si.hStdError = hErrWrite;
            si.hStdInput = nullptr;

            PROCESS_INFORMATION pi = {};
            std::vector<wchar_t> cmdBuf(cmdLine.begin(), cmdLine.end());
            cmdBuf.push_back(L'\0');

            BOOL started = CreateProcessW(nullptr, cmdBuf.data(), nullptr, nullptr, TRUE, CREATE_NO_WINDOW, nullptr, nullptr, &si, &pi);
            CloseHandle(hOutWrite);
            CloseHandle(hErrWrite);

            if (!started) {
                CloseHandle(hOutRead);
                CloseHandle(hErrRead);
                lastErrorW = tr.ffsendNotFound;
                break;
            }

            {
                std::lock_guard<std::mutex> lock(st->procMutex);
                st->hUploadProc = pi.hProcess;
            }

            std::string stdoutAll;
            std::string stderrAll;

            // Read stdout in a side thread
            std::thread outReader([&]() {
                char buf[2048];
                DWORD rd = 0;
                while (ReadFile(hOutRead, buf, sizeof(buf), &rd, nullptr) && rd > 0) {
                    stdoutAll.append(buf, rd);
                }
            });

            // Read stderr in real time for progress updates
            std::string lineBuf;
            char errBuf[512];
            DWORD rd = 0;
            while (ReadFile(hErrRead, errBuf, sizeof(errBuf), &rd, nullptr) && rd > 0) {
                for (DWORD k = 0; k < rd; ++k) {
                    char ch = errBuf[k];
                    if (ch == '\r' || ch == '\n') {
                        if (!lineBuf.empty()) {
                            stderrAll += lineBuf + "\n";
                            int pct = 0;
                            std::wstring progText;
                            if (ParseFfsendProgressLine(lineBuf, cur.host, tr.etaPrefix, pct, progText)) {
                                PostProgress(hwnd, pct, false);
                                PostStatus(hwnd, progText);
                            }
                            lineBuf.clear();
                        }
                    } else {
                        lineBuf.push_back(ch);
                    }
                }
            }
            if (!lineBuf.empty()) {
                stderrAll += lineBuf + "\n";
                int pct = 0;
                std::wstring progText;
                if (ParseFfsendProgressLine(lineBuf, cur.host, tr.etaPrefix, pct, progText)) {
                    PostProgress(hwnd, pct, false);
                    PostStatus(hwnd, progText);
                }
            }

            WaitForSingleObject(pi.hProcess, INFINITE);
            if (outReader.joinable()) outReader.join();

            DWORD exitCode = (DWORD)-1;
            GetExitCodeProcess(pi.hProcess, &exitCode);
            lastExitCode = exitCode;

            {
                std::lock_guard<std::mutex> lock(st->procMutex);
                st->hUploadProc = nullptr;
            }
            CloseHandle(pi.hThread);
            CloseHandle(pi.hProcess);
            CloseHandle(hOutRead);
            CloseHandle(hErrRead);

            if (st->cancelled.load()) {
                cleanupTemp();
                return;
            }

            std::string extracted = ExtractShareUrlFromStdout(stdoutAll);
            if (exitCode == 0 && !extracted.empty()) {
                shareUrlW = Utf8ToWide(extracted);
                uploaded = true;
                break;
            }

            lastErrorW = Utf8ToWide(TrimA(stderrAll.empty() ? stdoutAll : stderrAll));
            if (lastErrorW.empty()) {
                wchar_t codeBuf[64];
                swprintf_s(codeBuf, tr.uploadErrorFmt, (unsigned int)exitCode);
                lastErrorW = codeBuf;
            }

            if (i + 1 < eligible.size()) {
                wchar_t fbBuf[256];
                swprintf_s(fbBuf, tr.switchingFmt,
                    finalHostW.c_str(), Utf8ToWide(eligible[i + 1].host).c_str(), (unsigned long long)eligible[i + 1].pingMs);
                PostStatus(hwnd, fbBuf);
                Sleep(500);
            }
        }

        cleanupTemp();

        if (uploaded) {
            CopyTextToClipboardW(hwnd, shareUrlW);
            wchar_t okBuf[256];
            swprintf_s(okBuf, tr.successFmt, finalHostW.c_str());
            PostDone(hwnd, true, okBuf, shareUrlW);
        } else {
            wchar_t errTitle[128];
            swprintf_s(errTitle, tr.uploadErrorFmt, (unsigned int)lastExitCode);
            PostDone(hwnd, false, errTitle, lastErrorW);
        }
    } catch (...) {
        cleanupTemp();
        PostDone(hwnd, false, tr.unexpectedError, tr.noConnectionHint);
    }
}

bool IsSystemDarkMode() {
    DWORD val = 1;
    DWORD sz = sizeof(val);
    if (RegGetValueW(
            HKEY_CURRENT_USER,
            L"Software\\Microsoft\\Windows\\CurrentVersion\\Themes\\Personalize",
            L"AppsUseLightTheme",
            RRF_RT_REG_DWORD,
            nullptr,
            &val,
            &sz) == ERROR_SUCCESS) {
        return val == 0;
    }
    return false;
}

bool ShouldUseDarkMode(DialogTheme theme) {
    if (theme == DialogTheme::Dark) return true;
    if (theme == DialogTheme::Light) return false;
    return IsSystemDarkMode();
}

int ScalePx(int px, double scale) {
    return (int)std::round((double)px * scale);
}

double ResolveDpiScale(HWND hwnd, int dpiScalePercent) {
    if (dpiScalePercent >= 50) {
        return (double)dpiScalePercent / 100.0;
    }
    HDC hdc = GetDC(hwnd);
    int dpiY = hdc ? GetDeviceCaps(hdc, LOGPIXELSY) : 96;
    if (hdc) ReleaseDC(hwnd, hdc);
    return (dpiY > 0) ? ((double)dpiY / 96.0) : 1.0;
}

LRESULT CALLBACK UploadDialogProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    auto* st = (UploadDialogState*)GetWindowLongPtrW(hwnd, GWLP_USERDATA);

    switch (msg) {
        case WM_NCCREATE: {
            auto* cs = (CREATESTRUCTW*)lParam;
            SetWindowLongPtrW(hwnd, GWLP_USERDATA, (LONG_PTR)cs->lpCreateParams);
            return TRUE;
        }
        case WM_CREATE: {
            st = (UploadDialogState*)((CREATESTRUCTW*)lParam)->lpCreateParams;
            st->hwnd = hwnd;
            {
                std::lock_guard<std::mutex> lock(g_threadsMutex);
                g_dialogWindows.push_back(hwnd);
            }
            st->isDark = ShouldUseDarkMode(st->settings.theme);
            st->dpiScale = ResolveDpiScale(hwnd, st->settings.dpiScalePercent);
            double sc = st->dpiScale;

            // Enable DWM dark title bar when in dark mode
            BOOL darkVal = st->isDark ? TRUE : FALSE;
            DwmSetWindowAttribute(hwnd, 20 /* DWMWA_USE_IMMERSIVE_DARK_MODE */, &darkVal, sizeof(darkVal));

            st->hBgBrush = CreateSolidBrush(st->isDark ? RGB(32, 32, 32) : RGB(248, 249, 250));
            st->hEditBrush = CreateSolidBrush(st->isDark ? RGB(45, 45, 45) : RGB(255, 255, 255));

            int regH = -ScalePx((int)std::round(st->settings.fontSize * 96.0 / 72.0), sc);
            int boldH = -ScalePx((int)std::round((st->settings.fontSize + 1.5) * 96.0 / 72.0), sc);

            st->hFontRegular = CreateFontW(regH, 0, 0, 0, FW_NORMAL, FALSE, FALSE, FALSE, DEFAULT_CHARSET,
                OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS, CLEARTYPE_QUALITY, DEFAULT_PITCH | FF_SWISS, L"Segoe UI");
            st->hFontBold = CreateFontW(boldH, 0, 0, 0, FW_BOLD, FALSE, FALSE, FALSE, DEFAULT_CHARSET,
                OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS, CLEARTYPE_QUALITY, DEFAULT_PITCH | FF_SWISS, L"Segoe UI");

            int iconSize = ScalePx(36, sc);
            st->hDialogIcon = LoadAppIcon(st->settings, std::max(16, iconSize));
            if (st->hDialogIcon) {
                SendMessageW(hwnd, WM_SETICON, ICON_BIG, (LPARAM)st->hDialogIcon);
                SendMessageW(hwnd, WM_SETICON, ICON_SMALL, (LPARAM)st->hDialogIcon);
            }

            st->hIconCtrl = CreateWindowExW(0, L"STATIC", nullptr, WS_CHILD | WS_VISIBLE | SS_ICON | SS_REALSIZECONTROL,
                ScalePx(16, sc), ScalePx(16, sc), iconSize, iconSize, hwnd, (HMENU)kCtrlIcon, nullptr, nullptr);
            if (st->hDialogIcon) {
                SendMessageW(st->hIconCtrl, STM_SETICON, (WPARAM)st->hDialogIcon, 0);
            }

            const LocalizedStrings& tr = GetLocalizedStrings(st->settings.language);
            std::wstring initExt = L".zip";
            if (st->settings.archiveFormat == ArchiveFormat::Tar) initExt = L".tar";
            else if (st->settings.archiveFormat == ArchiveFormat::TarGz) initExt = L".tar.gz";
            else if (st->settings.archiveFormat == ArchiveFormat::SevenZip) initExt = L".7z";

            std::wstring titleText;
            if (st->filePaths.empty()) {
                titleText = tr.noFile;
            } else if (st->filePaths.size() == 1) {
                titleText = IsDirectoryW(st->filePaths[0]) ? (GetFileNameW(st->filePaths[0]) + initExt) : GetFileNameW(st->filePaths[0]);
            } else {
                titleText = GetFileNameWithoutExtW(st->filePaths[0]) + tr.packSuffix + initExt;
            }

            st->hTitle = CreateWindowExW(0, L"STATIC", titleText.c_str(), WS_CHILD | WS_VISIBLE | SS_ENDELLIPSIS,
                ScalePx(62, sc), ScalePx(14, sc), ScalePx(422, sc), ScalePx(24, sc), hwnd, (HMENU)kCtrlTitle, nullptr, nullptr);
            SendMessageW(st->hTitle, WM_SETFONT, (WPARAM)st->hFontBold, TRUE);

            st->hStatus = CreateWindowExW(0, L"STATIC", tr.searchingServers, WS_CHILD | WS_VISIBLE | SS_ENDELLIPSIS,
                ScalePx(62, sc), ScalePx(40, sc), ScalePx(422, sc), ScalePx(22, sc), hwnd, (HMENU)kCtrlStatus, nullptr, nullptr);
            SendMessageW(st->hStatus, WM_SETFONT, (WPARAM)st->hFontRegular, TRUE);

            st->hProgress = CreateWindowExW(0, PROGRESS_CLASSW, nullptr, WS_CHILD | WS_VISIBLE | PBS_MARQUEE,
                ScalePx(16, sc), ScalePx(72, sc), ScalePx(468, sc), ScalePx(22, sc), hwnd, (HMENU)kCtrlProgress, nullptr, nullptr);
            SendMessageW(st->hProgress, PBM_SETRANGE, 0, MAKELPARAM(0, 100));
            SendMessageW(st->hProgress, PBM_SETMARQUEE, TRUE, 30);
            if (st->isDark) {
                SendMessageW(st->hProgress, PBM_SETBKCOLOR, 0, RGB(50, 50, 50));
                SendMessageW(st->hProgress, PBM_SETBARCOLOR, 0, RGB(10, 132, 255));
            }

            st->hLink = CreateWindowExW(WS_EX_CLIENTEDGE, L"EDIT", L"", WS_CHILD | ES_AUTOHSCROLL | ES_READONLY,
                ScalePx(16, sc), ScalePx(72, sc), ScalePx(468, sc), ScalePx(25, sc), hwnd, (HMENU)kCtrlLink, nullptr, nullptr);
            SendMessageW(st->hLink, WM_SETFONT, (WPARAM)st->hFontRegular, TRUE);

            st->hCloseBtn = CreateWindowExW(0, L"BUTTON", tr.cancel, WS_CHILD | WS_VISIBLE | BS_PUSHBUTTON | WS_TABSTOP,
                ScalePx(394, sc), ScalePx(114, sc), ScalePx(90, sc), ScalePx(32, sc), hwnd, (HMENU)kCtrlCloseBtn, nullptr, nullptr);
            SendMessageW(st->hCloseBtn, WM_SETFONT, (WPARAM)st->hFontRegular, TRUE);
            if (st->isDark) {
                SetWindowTheme(st->hCloseBtn, L"DarkMode_Explorer", nullptr);
                SetWindowTheme(st->hLink, L"DarkMode_Explorer", nullptr);
            }

            st->workerThread = std::thread(RunUploadWorker, st);
            return 0;
        }
        case WM_ERASEBKGND: {
            if (st && st->hBgBrush) {
                RECT rc;
                GetClientRect(hwnd, &rc);
                FillRect((HDC)wParam, &rc, st->hBgBrush);
                return 1;
            }
            break;
        }
        case WM_CTLCOLOREDIT: {
            if (st && st->hEditBrush) {
                HDC hdc = (HDC)wParam;
                SetBkColor(hdc, st->isDark ? RGB(45, 45, 45) : RGB(255, 255, 255));
                SetTextColor(hdc, st->isDark ? RGB(240, 240, 240) : RGB(25, 25, 25));
                return (LRESULT)st->hEditBrush;
            }
            break;
        }
        case WM_CTLCOLORSTATIC: {
            if (st) {
                HDC hdc = (HDC)wParam;
                HWND hCtrl = (HWND)lParam;
                if (hCtrl == st->hLink) {
                    SetBkColor(hdc, st->isDark ? RGB(45, 45, 45) : RGB(255, 255, 255));
                    SetTextColor(hdc, st->isDark ? RGB(240, 240, 240) : RGB(25, 25, 25));
                    return (LRESULT)(st->hEditBrush ? st->hEditBrush : GetSysColorBrush(COLOR_WINDOW));
                }
                SetBkMode(hdc, TRANSPARENT);
                if (hCtrl == st->hStatus) {
                    if (st->isError) {
                        SetTextColor(hdc, st->isDark ? RGB(255, 105, 105) : RGB(200, 30, 30));
                    } else if (st->isSuccess) {
                        SetTextColor(hdc, st->isDark ? RGB(76, 209, 118) : RGB(0, 140, 60));
                    } else {
                        SetTextColor(hdc, st->isDark ? RGB(185, 185, 185) : RGB(90, 90, 90));
                    }
                } else {
                    SetTextColor(hdc, st->isDark ? RGB(242, 242, 242) : RGB(25, 25, 25));
                }
                return (LRESULT)(st->hBgBrush ? st->hBgBrush : GetSysColorBrush(COLOR_WINDOW));
            }
            break;
        }
        case WM_APP_UPDATE_TITLE: {
            std::wstring* s = (std::wstring*)lParam;
            if (s) {
                if (st && st->hTitle) SetWindowTextW(st->hTitle, s->c_str());
                delete s;
            }
            return 0;
        }
        case WM_APP_UPDATE_STATUS: {
            std::wstring* s = (std::wstring*)lParam;
            if (s) {
                if (st && st->hStatus) {
                    st->isError = (wParam & 1) != 0;
                    st->isSuccess = (wParam & 2) != 0;
                    SetWindowTextW(st->hStatus, s->c_str());
                    InvalidateRect(st->hStatus, nullptr, TRUE);
                }
                delete s;
            }
            return 0;
        }
        case WM_APP_UPDATE_PROGRESS: {
            if (st && st->hProgress) {
                bool wantMarquee = (lParam != 0);
                if (wantMarquee != st->isMarquee) {
                    LONG_PTR style = GetWindowLongPtrW(st->hProgress, GWL_STYLE);
                    if (wantMarquee) {
                        style |= PBS_MARQUEE;
                        SetWindowLongPtrW(st->hProgress, GWL_STYLE, style);
                        SendMessageW(st->hProgress, PBM_SETMARQUEE, TRUE, 30);
                    } else {
                        SendMessageW(st->hProgress, PBM_SETMARQUEE, FALSE, 0);
                        style &= ~PBS_MARQUEE;
                        SetWindowLongPtrW(st->hProgress, GWL_STYLE, style);
                    }
                    st->isMarquee = wantMarquee;
                }
                if (!wantMarquee) {
                    SendMessageW(st->hProgress, PBM_SETPOS, wParam, 0);
                }
            }
            return 0;
        }
        case WM_APP_UPLOAD_DONE: {
            DonePayload* p = (DonePayload*)lParam;
            if (p && st) {
                st->isSuccess = p->success;
                st->isError = !p->success;
                SetWindowTextW(st->hStatus, p->statusText.c_str());
                InvalidateRect(st->hStatus, nullptr, TRUE);

                ShowWindow(st->hProgress, SW_HIDE);
                SetWindowTextW(st->hLink, p->linkOrError.c_str());
                ShowWindow(st->hLink, SW_SHOW);
                SetWindowTextW(st->hCloseBtn, GetLocalizedStrings(st->settings.language).close);

                if (p->success && st->settings.autoCloseMs > 0) {
                    SetTimer(hwnd, kAutoCloseTimerId, (UINT)st->settings.autoCloseMs, nullptr);
                }
            }
            delete p;
            return 0;
        }
        case WM_TIMER: {
            if (wParam == kAutoCloseTimerId) {
                KillTimer(hwnd, kAutoCloseTimerId);
                DestroyWindow(hwnd);
                return 0;
            }
            break;
        }
        case WM_COMMAND: {
            if (LOWORD(wParam) == kCtrlCloseBtn) {
                DestroyWindow(hwnd);
                return 0;
            }
            break;
        }
        case WM_KEYDOWN: {
            if (wParam == VK_ESCAPE) {
                DestroyWindow(hwnd);
                return 0;
            }
            break;
        }
        case WM_CLOSE: {
            DestroyWindow(hwnd);
            return 0;
        }
        case WM_DESTROY: {
            {
                std::lock_guard<std::mutex> lock(g_threadsMutex);
                auto it = std::find(g_dialogWindows.begin(), g_dialogWindows.end(), hwnd);
                if (it != g_dialogWindows.end()) {
                    g_dialogWindows.erase(it);
                }
            }
            if (st) {
                st->cancelled.store(true);
                {
                    std::lock_guard<std::mutex> lock(st->procMutex);
                    if (st->hUploadProc) {
                        TerminateProcess(st->hUploadProc, 1);
                    }
                }
                if (st->workerThread.joinable()) {
                    st->workerThread.join();
                }
                if (st->hFontRegular) { DeleteObject(st->hFontRegular); st->hFontRegular = nullptr; }
                if (st->hFontBold) { DeleteObject(st->hFontBold); st->hFontBold = nullptr; }
                if (st->hBgBrush) { DeleteObject(st->hBgBrush); st->hBgBrush = nullptr; }
                if (st->hEditBrush) { DeleteObject(st->hEditBrush); st->hEditBrush = nullptr; }
                if (st->hDialogIcon) { DestroyIcon(st->hDialogIcon); st->hDialogIcon = nullptr; }
            }
            PostQuitMessage(0);
            return 0;
        }
    }
    return DefWindowProcW(hwnd, msg, wParam, lParam);
}

std::mutex g_wndClassMutex;
bool g_wndClassRegistered = false;
const wchar_t* kDialogClassName = L"WhFfsendUploadDialog";

bool EnsureDialogClassRegistered() {
    std::lock_guard<std::mutex> lock(g_wndClassMutex);
    if (g_wndClassRegistered) return true;

    HMODULE hMod = GetCurrentModuleHandle();
    WNDCLASSEXW wc = {};
    wc.cbSize = sizeof(wc);
    wc.lpfnWndProc = UploadDialogProc;
    wc.hInstance = hMod;
    wc.hCursor = LoadCursorW(nullptr, IDC_ARROW);
    wc.hbrBackground = GetSysColorBrush(COLOR_WINDOW);
    wc.lpszClassName = kDialogClassName;
    if (!RegisterClassExW(&wc)) {
        DWORD err = GetLastError();
        if (err != ERROR_CLASS_ALREADY_EXISTS) {
            Wh_Log(L"RegisterClassExW failed: %lu", err);
            return false;
        }
    }
    g_wndClassRegistered = true;
    return true;
}

void LaunchUploadDialogAsync(std::vector<std::wstring> paths, Settings settings) {
    if (paths.empty() || g_unloading.load()) return;

    SpawnTrackedThread([paths = std::move(paths), settings = std::move(settings)]() mutable {
        if (g_unloading.load()) return;

        INITCOMMONCONTROLSEX icc = {sizeof(icc), ICC_PROGRESS_CLASS};
        InitCommonControlsEx(&icc);

        if (!EnsureDialogClassRegistered()) return;

        auto* st = new UploadDialogState();
        st->filePaths = std::move(paths);
        st->settings = std::move(settings);

        double sc = ResolveDpiScale(nullptr, st->settings.dpiScalePercent);
        RECT rc = {0, 0, ScalePx(500, sc), ScalePx(160, sc)};
        DWORD style = WS_OVERLAPPED | WS_CAPTION | WS_SYSMENU;
        AdjustWindowRectEx(&rc, style, FALSE, 0);
        int w = rc.right - rc.left;
        int h = rc.bottom - rc.top;
        int x = (GetSystemMetrics(SM_CXSCREEN) - w) / 2;
        int y = (GetSystemMetrics(SM_CYSCREEN) - h) / 2;

        HWND hwnd = CreateWindowExW(
            WS_EX_APPWINDOW | WS_EX_DLGMODALFRAME,
            kDialogClassName,
            L"Send (ffsend)",
            style,
            x, y, w, h,
            nullptr, nullptr, GetCurrentModuleHandle(), st);

        if (hwnd) {
            if (g_unloading.load()) {
                DestroyWindow(hwnd);
            } else {
                ShowWindow(hwnd, SW_SHOW);
                UpdateWindow(hwnd);
                SetForegroundWindow(hwnd);

                MSG msg;
                while (GetMessageW(&msg, nullptr, 0, 0) > 0) {
                    if (msg.message == WM_KEYDOWN && msg.wParam == VK_ESCAPE) {
                        PostMessageW(hwnd, WM_CLOSE, 0, 0);
                        continue;
                    }
                    TranslateMessage(&msg);
                    DispatchMessageW(&msg);
                }
            }
        }

        delete st;
    });
}

// ============================================================================
// Explorer Context Menu Hooking
// ============================================================================

struct MenuContextData {
    bool isBackground = false;
    HWND ownerHwnd = nullptr;
    std::vector<std::wstring> allPaths;
    UINT cmdOffsetSend = (UINT)-1;
    UINT reservedCmdId = 0;
    HMENU hMainMenu = nullptr;
};

static bool ContainsPathCaseInsensitive(const std::vector<std::wstring>& list, const std::wstring& target) {
    for (const auto& p : list) {
        if (_wcsicmp(p.c_str(), target.c_str()) == 0) {
            return true;
        }
    }
    return false;
}

static bool ExtractSelectionFromShellBrowser(IShellBrowser* psb, std::vector<std::wstring>& outFiles) {
    if (!psb) return false;
    IShellView* psv = nullptr;
    if (FAILED(psb->QueryActiveShellView(&psv)) || !psv) return false;

    bool gotAny = false;
    IDataObject* pdo = nullptr;
    if (SUCCEEDED(psv->GetItemObject(SVGIO_SELECTION, IID_PPV_ARGS(&pdo))) && pdo) {
        FORMATETC fmt = {CF_HDROP, nullptr, DVASPECT_CONTENT, -1, TYMED_HGLOBAL};
        STGMEDIUM stg = {};
        if (SUCCEEDED(pdo->GetData(&fmt, &stg)) && stg.hGlobal) {
            HDROP hDrop = (HDROP)stg.hGlobal;
            UINT nFiles = DragQueryFileW(hDrop, 0xFFFFFFFF, nullptr, 0);
            for (UINT i = 0; i < nFiles; ++i) {
                UINT len = DragQueryFileW(hDrop, i, nullptr, 0);
                if (len > 0) {
                    std::wstring path(len + 1, L'\0');
                    DragQueryFileW(hDrop, i, path.data(), len + 1);
                    path.resize(len);
                    if (!path.empty()) {
                        outFiles.push_back(std::move(path));
                        gotAny = true;
                    }
                }
            }
            ReleaseStgMedium(&stg);
        }
        pdo->Release();
    }
    psv->Release();
    return gotAny;
}

// On Windows 11 Explorer, SHCreateDefaultContextMenu may pass only 1 item in apidl
// for multi-file selections. Expand safely ONLY when the clicked item is actually
// part of the active view's selection (so Navigation pane / breadcrumb right-clicks
// never upload unrelated selected files).
static void ExpandMultiSelectionIfSafe(IUnknown* pContextMenuObj, HWND hwnd, std::vector<std::wstring>& paths) {
    if (paths.size() != 1) return;
    const std::wstring clickedItem = paths[0];
    std::vector<std::wstring> sbFiles;

    // 1. Prefer IObjectWithSite on the IContextMenu itself (same-thread, exact active tab on Win11)
    if (pContextMenuObj) {
        IObjectWithSite* pows = nullptr;
        if (SUCCEEDED(pContextMenuObj->QueryInterface(IID_PPV_ARGS(&pows))) && pows) {
            IServiceProvider* psp = nullptr;
            if (SUCCEEDED(pows->GetSite(IID_PPV_ARGS(&psp))) && psp) {
                IShellBrowser* psb = nullptr;
                if (SUCCEEDED(psp->QueryService(SID_STopLevelBrowser, IID_PPV_ARGS(&psb))) && psb) {
                    ExtractSelectionFromShellBrowser(psb, sbFiles);
                    psb->Release();
                }
                psp->Release();
            }
            pows->Release();
        }
    }

    // 2. Fallback: query IShellWindows only if site lookup didn't return a multi-selection
    if (sbFiles.size() <= 1 && hwnd) {
        sbFiles.clear();
        HWND rootHwnd = GetAncestor(hwnd, GA_ROOT);
        if (!rootHwnd) rootHwnd = hwnd;

        IShellWindows* psw = nullptr;
        if (SUCCEEDED(CoCreateInstance(CLSID_ShellWindows, nullptr, CLSCTX_LOCAL_SERVER | CLSCTX_INPROC_SERVER, IID_PPV_ARGS(&psw))) && psw) {
            long count = 0;
            psw->get_Count(&count);
            for (long i = 0; i < count; ++i) {
                VARIANT v;
                VariantInit(&v);
                v.vt = VT_I4;
                v.lVal = i;
                IDispatch* pDisp = nullptr;
                if (SUCCEEDED(psw->Item(v, &pDisp)) && pDisp) {
                    IWebBrowserApp* pwba = nullptr;
                    if (SUCCEEDED(pDisp->QueryInterface(IID_PPV_ARGS(&pwba))) && pwba) {
                        SHANDLE_PTR wbHwnd = 0;
                        if (SUCCEEDED(pwba->get_HWND(&wbHwnd)) && (HWND)wbHwnd == rootHwnd) {
                            IServiceProvider* psp = nullptr;
                            if (SUCCEEDED(pwba->QueryInterface(IID_PPV_ARGS(&psp))) && psp) {
                                IShellBrowser* psb = nullptr;
                                if (SUCCEEDED(psp->QueryService(SID_STopLevelBrowser, IID_PPV_ARGS(&psb))) && psb) {
                                    std::vector<std::wstring> candidate;
                                    if (ExtractSelectionFromShellBrowser(psb, candidate) &&
                                        candidate.size() > 1 &&
                                        ContainsPathCaseInsensitive(candidate, clickedItem)) {
                                        sbFiles = std::move(candidate);
                                    }
                                    psb->Release();
                                }
                                psp->Release();
                            }
                        }
                        pwba->Release();
                    }
                    pDisp->Release();
                }
                VariantClear(&v);
                if (sbFiles.size() > 1) break;
            }

            if (sbFiles.size() <= 1) {
                wchar_t cls[64] = {};
                GetClassNameW(rootHwnd, cls, ARRAYSIZE(cls));
                if (_wcsicmp(cls, L"Progman") == 0 || _wcsicmp(cls, L"WorkerW") == 0) {
                    VARIANT vEmpty = {};
                    long lHwnd = 0;
                    IDispatch* pDisp = nullptr;
                    if (SUCCEEDED(psw->FindWindowSW(&vEmpty, &vEmpty, SWC_DESKTOP, &lHwnd, SWFO_NEEDDISPATCH, &pDisp)) && pDisp) {
                        IServiceProvider* psp = nullptr;
                        if (SUCCEEDED(pDisp->QueryInterface(IID_PPV_ARGS(&psp))) && psp) {
                            IShellBrowser* psb = nullptr;
                            if (SUCCEEDED(psp->QueryService(SID_STopLevelBrowser, IID_PPV_ARGS(&psb))) && psb) {
                                std::vector<std::wstring> candidate;
                                if (ExtractSelectionFromShellBrowser(psb, candidate) &&
                                    candidate.size() > 1 &&
                                    ContainsPathCaseInsensitive(candidate, clickedItem)) {
                                    sbFiles = std::move(candidate);
                                }
                                psb->Release();
                            }
                            psp->Release();
                        }
                        pDisp->Release();
                    }
                }
            }
            psw->Release();
        }
    }

    // Only accept the expanded selection if the right-clicked item is genuinely inside it
    if (sbFiles.size() > 1 && ContainsPathCaseInsensitive(sbFiles, clickedItem)) {
        paths = std::move(sbFiles);
    }
}

std::mutex g_menuMapMutex;
std::unordered_map<IContextMenu*, MenuContextData> g_menuDataMap;
std::mutex g_vtableHookMutex;

void ExtractPathsFromShell(
    IShellFolder* psf,
    PCIDLIST_ABSOLUTE pidlFolder,
    UINT cidl,
    PCUITEMID_CHILD_ARRAY apidl,
    MenuContextData& data)
{
    data.isBackground = (cidl == 0 || !apidl);
    if (data.isBackground || !psf) {
        return;
    }

    for (UINT i = 0; i < cidl; ++i) {
        if (!apidl[i]) continue;
        PIDLIST_ABSOLUTE fullPidl = pidlFolder ? ILCombine(pidlFolder, apidl[i]) : nullptr;
        if (fullPidl) {
            wchar_t pathBuf[MAX_PATH * 2] = {};
            if (SHGetPathFromIDListW(fullPidl, pathBuf) && pathBuf[0] != L'\0') {
                data.allPaths.push_back(pathBuf);
            }
            CoTaskMemFree(fullPidl);
        } else {
            STRRET str = {};
            if (SUCCEEDED(psf->GetDisplayNameOf(apidl[i], SHGDN_FORPARSING, &str))) {
                LPWSTR psz = nullptr;
                if (SUCCEEDED(StrRetToStrW(&str, apidl[i], &psz)) && psz) {
                    if (psz[0] != L'\0' && !PathIsURLW(psz) && psz[0] != L':') {
                        data.allPaths.push_back(psz);
                    }
                    CoTaskMemFree(psz);
                }
            }
        }
    }
}

std::wstring NormalizeMenuTextW(const std::wstring& s) {
    std::wstring out;
    out.reserve(s.size());
    for (wchar_t c : s) {
        if (c == L'&') continue;
        out.push_back((wchar_t)towlower(c));
    }
    return TrimW(out);
}

std::unordered_set<std::wstring> GetSendToFolderDisplayNames() {
    std::unordered_set<std::wstring> names;
    PWSTR sendToDir = nullptr;
    if (SUCCEEDED(SHGetKnownFolderPath(FOLDERID_SendTo, 0, nullptr, &sendToDir)) && sendToDir) {
        std::wstring pattern = std::wstring(sendToDir) + L"\\*";
        WIN32_FIND_DATAW fd = {};
        HANDLE hFind = FindFirstFileW(pattern.c_str(), &fd);
        if (hFind != INVALID_HANDLE_VALUE) {
            do {
                if (wcscmp(fd.cFileName, L".") == 0 || wcscmp(fd.cFileName, L"..") == 0) continue;
                if (fd.dwFileAttributes & FILE_ATTRIBUTE_HIDDEN) continue;
                std::wstring fullPath = std::wstring(sendToDir) + L"\\" + fd.cFileName;
                SHFILEINFOW sfi = {};
                if (SHGetFileInfoW(fullPath.c_str(), 0, &sfi, sizeof(sfi), SHGFI_DISPLAYNAME) && sfi.szDisplayName[0] != L'\0') {
                    std::wstring norm = NormalizeMenuTextW(sfi.szDisplayName);
                    if (!norm.empty()) names.insert(std::move(norm));
                }
                std::wstring baseName = NormalizeMenuTextW(GetFileNameWithoutExtW(fd.cFileName));
                if (!baseName.empty()) names.insert(std::move(baseName));
            } while (FindNextFileW(hFind, &fd));
            FindClose(hFind);
        }
        CoTaskMemFree(sendToDir);
    }
    return names;
}

bool IsSendToSubMenu(HMENU /*hMainMenu*/, HMENU hSubMenu) {
    if (!hSubMenu || !IsMenu(hSubMenu)) return false;

    int subCount = GetMenuItemCount(hSubMenu);
    if (subCount <= 0) return false;

    // Language-independent detection: match submenu entries against the actual
    // localized display names inside FOLDERID_SendTo (%APPDATA%\Microsoft\Windows\SendTo).
    std::unordered_set<std::wstring> sendToNames = GetSendToFolderDisplayNames();
    if (sendToNames.empty()) return false;

    int matches = 0;
    for (int i = 0; i < subCount; ++i) {
        MENUITEMINFOW mii = {};
        wchar_t text[256] = {};
        mii.cbSize = sizeof(mii);
        mii.fMask = MIIM_STRING | MIIM_FTYPE;
        mii.dwTypeData = text;
        mii.cch = ARRAYSIZE(text);
        if (!GetMenuItemInfoW(hSubMenu, i, TRUE, &mii)) continue;
        if (mii.fType & MFT_SEPARATOR) continue;
        std::wstring norm = NormalizeMenuTextW(text);
        if (!norm.empty() && sendToNames.find(norm) != sendToNames.end()) {
            matches++;
            if (matches >= 2) return true;
        }
    }
    return (matches == 1 && sendToNames.size() == 1);
}

UINT FindAlphabeticalInsertPos(HMENU hSubMenu, const std::wstring& itemText) {
    int count = GetMenuItemCount(hSubMenu);
    std::wstring targetLower = ToLowerW(itemText);
    for (int i = 0; i < count; ++i) {
        MENUITEMINFOW mii = {};
        wchar_t text[256] = {};
        mii.cbSize = sizeof(mii);
        mii.fMask = MIIM_STRING | MIIM_FTYPE;
        mii.dwTypeData = text;
        mii.cch = ARRAYSIZE(text);
        if (!GetMenuItemInfoW(hSubMenu, i, TRUE, &mii)) continue;
        if (mii.fType & MFT_SEPARATOR) continue;

        std::wstring existing = ToLowerW(text);
        // Stop before mapped drive entries (contain "(X:)" etc.) so we stay in the main group
        if (existing.find(L":)") != std::wstring::npos) {
            return (UINT)i;
        }
        if (existing > targetLower) {
            return (UINT)i;
        }
    }
    return (UINT)(count > 0 ? count : 0);
}

void TryInjectIntoSendToSubMenuData(MenuContextData& dataCopy, HMENU hSubMenu, IUnknown* pContextMenuObj = nullptr) {
    if (!hSubMenu || !IsMenu(hSubMenu)) return;
    if (dataCopy.isBackground || dataCopy.allPaths.empty() ||
        dataCopy.cmdOffsetSend == (UINT)-1 || dataCopy.reservedCmdId == 0) {
        return;
    }
    if (!IsSendToSubMenu(dataCopy.hMainMenu, hSubMenu)) return;

    // Avoid duplicate insertion
    int count = GetMenuItemCount(hSubMenu);
    for (int i = 0; i < count; ++i) {
        MENUITEMINFOW chk = {};
        chk.cbSize = sizeof(chk);
        chk.fMask = MIIM_DATA;
        if (GetMenuItemInfoW(hSubMenu, i, TRUE, &chk) && chk.dwItemData == kWhSendMenuTag) {
            return;
        }
    }

    // Lazily expand multi-selection only when the user actually opens "Send to"
    ExpandMultiSelectionIfSafe(pContextMenuObj, dataCopy.ownerHwnd, dataCopy.allPaths);

    Settings settings = GetSettingsCopy();
    HBITMAP hbmp = GetMenuIconBitmap(settings);
    UINT insertPos = FindAlphabeticalInsertPos(hSubMenu, settings.menuText);

    std::wstring label = settings.menuText;
    if (dataCopy.allPaths.size() > 1) {
        label += L" (" + std::to_wstring(dataCopy.allPaths.size()) + L")";
    }

    MENUITEMINFOW mii = {};
    mii.cbSize = sizeof(mii);
    mii.fMask = MIIM_ID | MIIM_STRING | MIIM_DATA | MIIM_STATE | (hbmp ? MIIM_BITMAP : 0);
    mii.wID = dataCopy.reservedCmdId;
    mii.dwTypeData = (LPWSTR)label.c_str();
    mii.dwItemData = kWhSendMenuTag;
    mii.fState = MFS_ENABLED;
    mii.hbmpItem = hbmp;

    InsertMenuItemW(hSubMenu, insertPos, TRUE, &mii);
}

void TryInjectIntoSendToSubMenu(IUnknown* pThis, HMENU hSubMenu) {
    if (!pThis || !hSubMenu || !IsMenu(hSubMenu)) return;

    IContextMenu* pcmKey = nullptr;
    if (FAILED(pThis->QueryInterface(IID_PPV_ARGS(&pcmKey))) || !pcmKey) return;

    MenuContextData dataCopy;
    bool found = false;
    {
        std::lock_guard<std::mutex> lock(g_menuMapMutex);
        auto it = g_menuDataMap.find(pcmKey);
        if (it != g_menuDataMap.end() &&
            !it->second.isBackground &&
            !it->second.allPaths.empty() &&
            it->second.cmdOffsetSend != (UINT)-1 &&
            it->second.reservedCmdId != 0) {
            dataCopy = it->second;
            found = true;
        }
    }

    if (found) {
        TryInjectIntoSendToSubMenuData(dataCopy, hSubMenu, pcmKey);
    }
    pcmKey->Release();
}

// Thread-local active context menu tracking during TrackPopupMenu / TrackPopupMenuEx
struct ActiveTrackState {
    HHOOK hHook = nullptr;
    MenuContextData data;
    bool valid = false;
};

thread_local ActiveTrackState t_activeTrack;

LRESULT CALLBACK CallWndRetHookProc(int nCode, WPARAM wParam, LPARAM lParam) {
    if (nCode == HC_ACTION && lParam && t_activeTrack.valid) {
        auto* cw = (CWPRETSTRUCT*)lParam;
        if (cw->message == WM_INITMENUPOPUP && cw->wParam) {
            TryInjectIntoSendToSubMenuData(t_activeTrack.data, (HMENU)cw->wParam);
        }
    }
    return CallNextHookEx(t_activeTrack.hHook, nCode, wParam, lParam);
}

bool FindMenuDataByHMenu(HMENU hmenu, MenuContextData& outData) {
    if (!hmenu) return false;
    std::lock_guard<std::mutex> lock(g_menuMapMutex);
    for (const auto& kv : g_menuDataMap) {
        if (kv.second.hMainMenu == hmenu &&
            !kv.second.isBackground &&
            !kv.second.allPaths.empty() &&
            kv.second.cmdOffsetSend != (UINT)-1 &&
            kv.second.reservedCmdId != 0) {
            outData = kv.second;
            return true;
        }
    }
    return false;
}

using TrackPopupMenuEx_t = BOOL(WINAPI*)(HMENU hmenu, UINT uFlags, int x, int y, HWND hwnd, LPTPMPARAMS lptpm);
TrackPopupMenuEx_t TrackPopupMenuEx_Original = nullptr;

BOOL WINAPI TrackPopupMenuEx_Hook(HMENU hmenu, UINT uFlags, int x, int y, HWND hwnd, LPTPMPARAMS lptpm) {
    MenuContextData data;
    ActiveTrackState prev = t_activeTrack;
    bool installed = false;

    if (FindMenuDataByHMenu(hmenu, data)) {
        t_activeTrack.data = data;
        t_activeTrack.valid = true;
        t_activeTrack.hHook = SetWindowsHookExW(WH_CALLWNDPROCRET, CallWndRetHookProc, nullptr, GetCurrentThreadId());
        installed = (t_activeTrack.hHook != nullptr);
    }

    BOOL result = TrackPopupMenuEx_Original(hmenu, uFlags, x, y, hwnd, lptpm);

    if (installed && t_activeTrack.hHook) {
        UnhookWindowsHookEx(t_activeTrack.hHook);
    }
    t_activeTrack = prev;

    return result;
}

using TrackPopupMenu_t = BOOL(WINAPI*)(HMENU hMenu, UINT uFlags, int x, int y, int nReserved, HWND hWnd, const RECT* prcRect);
TrackPopupMenu_t TrackPopupMenu_Original = nullptr;

BOOL WINAPI TrackPopupMenu_Hook(HMENU hMenu, UINT uFlags, int x, int y, int nReserved, HWND hWnd, const RECT* prcRect) {
    MenuContextData data;
    ActiveTrackState prev = t_activeTrack;
    bool installed = false;

    if (FindMenuDataByHMenu(hMenu, data)) {
        t_activeTrack.data = data;
        t_activeTrack.valid = true;
        t_activeTrack.hHook = SetWindowsHookExW(WH_CALLWNDPROCRET, CallWndRetHookProc, nullptr, GetCurrentThreadId());
        installed = (t_activeTrack.hHook != nullptr);
    }

    BOOL result = TrackPopupMenu_Original(hMenu, uFlags, x, y, nReserved, hWnd, prcRect);

    if (installed && t_activeTrack.hHook) {
        UnhookWindowsHookEx(t_activeTrack.hHook);
    }
    t_activeTrack = prev;

    return result;
}

using QueryContextMenu_t = HRESULT(STDMETHODCALLTYPE*)(
    IContextMenu* This, HMENU hmenu, UINT indexMenu, UINT idCmdFirst, UINT idCmdLast, UINT uFlags);
using InvokeCommand_t = HRESULT(STDMETHODCALLTYPE*)(
    IContextMenu* This, CMINVOKECOMMANDINFO* pici);
using GetCommandString_t = HRESULT(STDMETHODCALLTYPE*)(
    IContextMenu* This, UINT_PTR idCmd, UINT uType, UINT* pReserved, CHAR* pszName, UINT cchMax);
using HandleMenuMsg_t = HRESULT(STDMETHODCALLTYPE*)(
    IContextMenu2* This, UINT uMsg, WPARAM wParam, LPARAM lParam);
using HandleMenuMsg2_t = HRESULT(STDMETHODCALLTYPE*)(
    IContextMenu3* This, UINT uMsg, WPARAM wParam, LPARAM lParam, LRESULT* plResult);

HRESULT Common_QueryContextMenu(
    QueryContextMenu_t origFn,
    IContextMenu* This,
    HMENU hmenu,
    UINT indexMenu,
    UINT idCmdFirst,
    UINT idCmdLast,
    UINT uFlags)
{
    HRESULT hr = origFn(This, hmenu, indexMenu, idCmdFirst, idCmdLast, uFlags);
    if (FAILED(hr) || !hmenu) return hr;
    if (uFlags & (CMF_DEFAULTONLY | CMF_VERBSONLY)) return hr;

    USHORT nextOffset = (USHORT)HRESULT_CODE(hr);
    UINT nextId = idCmdFirst + nextOffset;
    if (nextId >= idCmdLast) return hr;

    bool reserved = false;
    {
        std::lock_guard<std::mutex> lock(g_menuMapMutex);
        auto it = g_menuDataMap.find(This);
        if (it != g_menuDataMap.end() && !it->second.isBackground && !it->second.allPaths.empty()) {
            it->second.cmdOffsetSend = nextOffset;
            it->second.reservedCmdId = nextId;
            it->second.hMainMenu = hmenu;
            nextOffset++;
            reserved = true;
        }
    }

    return reserved ? MAKE_HRESULT(SEVERITY_SUCCESS, 0, nextOffset) : hr;
}

HRESULT Common_InvokeCommand(
    InvokeCommand_t origFn,
    IContextMenu* This,
    CMINVOKECOMMANDINFO* pici)
{
    if (pici && IS_INTRESOURCE(pici->lpVerb)) {
        UINT cmdOffset = (UINT)(ULONG_PTR)pici->lpVerb;
        MenuContextData dataCopy;
        bool matched = false;

        {
            std::lock_guard<std::mutex> lock(g_menuMapMutex);
            auto it = g_menuDataMap.find(This);
            if (it != g_menuDataMap.end() && it->second.cmdOffsetSend == cmdOffset) {
                dataCopy = it->second;
                matched = true;
            }
        }

        if (matched && !dataCopy.allPaths.empty()) {
            HWND hwnd = pici->hwnd ? pici->hwnd : dataCopy.ownerHwnd;
            ExpandMultiSelectionIfSafe(This, hwnd, dataCopy.allPaths);
            LaunchUploadDialogAsync(std::move(dataCopy.allPaths), GetSettingsCopy());
            return S_OK;
        }
    }

    return origFn(This, pici);
}

HRESULT Common_GetCommandString(
    GetCommandString_t origFn,
    IContextMenu* This,
    UINT_PTR idCmd,
    UINT uType,
    UINT* pReserved,
    CHAR* pszName,
    UINT cchMax)
{
    if (pszName && cchMax > 0) {
        bool matched = false;
        {
            std::lock_guard<std::mutex> lock(g_menuMapMutex);
            auto it = g_menuDataMap.find(This);
            if (it != g_menuDataMap.end() && it->second.cmdOffsetSend == idCmd) {
                matched = true;
            }
        }

        if (matched) {
            if (uType == GCS_VERBW) {
                lstrcpynW((LPWSTR)pszName, L"wh_ffsend_upload", (int)cchMax);
                return S_OK;
            }
            if (uType == GCS_VERBA) {
                lstrcpynA(pszName, "wh_ffsend_upload", (int)cchMax);
                return S_OK;
            }
            if (uType == GCS_HELPTEXTW || uType == GCS_HELPTEXTA) {
                return E_NOTIMPL;
            }
            if (uType == GCS_VALIDATEW || uType == GCS_VALIDATEA) {
                return S_OK;
            }
        }
    }

    return origFn(This, idCmd, uType, pReserved, pszName, cchMax);
}

template <int Slot>
struct VtableHookSlot {
    inline static void* vtablePtr = nullptr;
    inline static QueryContextMenu_t origQuery = nullptr;
    inline static InvokeCommand_t origInvoke = nullptr;
    inline static GetCommandString_t origGetStr = nullptr;

    static HRESULT STDMETHODCALLTYPE HookQuery(
        IContextMenu* This, HMENU hmenu, UINT indexMenu, UINT idCmdFirst, UINT idCmdLast, UINT uFlags) {
        return Common_QueryContextMenu(origQuery, This, hmenu, indexMenu, idCmdFirst, idCmdLast, uFlags);
    }

    static HRESULT STDMETHODCALLTYPE HookInvoke(IContextMenu* This, CMINVOKECOMMANDINFO* pici) {
        return Common_InvokeCommand(origInvoke, This, pici);
    }

    static HRESULT STDMETHODCALLTYPE HookGetStr(
        IContextMenu* This, UINT_PTR idCmd, UINT uType, UINT* pReserved, CHAR* pszName, UINT cchMax) {
        return Common_GetCommandString(origGetStr, This, idCmd, uType, pReserved, pszName, cchMax);
    }

    static bool TryInstall(void** vtable) {
        if (vtablePtr != nullptr) {
            return vtablePtr == (void*)vtable;
        }
        vtablePtr = (void*)vtable;
        Wh_SetFunctionHook(vtable[3], (void*)HookQuery, (void**)&origQuery);
        Wh_SetFunctionHook(vtable[4], (void*)HookInvoke, (void**)&origInvoke);
        Wh_SetFunctionHook(vtable[5], (void*)HookGetStr, (void**)&origGetStr);
        Wh_ApplyHookOperations();
        return true;
    }
};

template <int Slot>
struct Msg2HookSlot {
    inline static void* vtablePtr = nullptr;
    inline static HandleMenuMsg_t origHandleMsg = nullptr;

    static HRESULT STDMETHODCALLTYPE HookHandleMsg(
        IContextMenu2* This, UINT uMsg, WPARAM wParam, LPARAM lParam) {
        HRESULT hr = origHandleMsg(This, uMsg, wParam, lParam);
        if (uMsg == WM_INITMENUPOPUP) {
            TryInjectIntoSendToSubMenu(This, (HMENU)wParam);
        }
        return hr;
    }

    static bool TryInstall(void** vtable) {
        if (vtablePtr != nullptr) {
            return vtablePtr == (void*)vtable;
        }
        vtablePtr = (void*)vtable;
        Wh_SetFunctionHook(vtable[6], (void*)HookHandleMsg, (void**)&origHandleMsg);
        Wh_ApplyHookOperations();
        return true;
    }
};

template <int Slot>
struct Msg3HookSlot {
    inline static void* vtablePtr = nullptr;
    inline static HandleMenuMsg2_t origHandleMsg2 = nullptr;

    static HRESULT STDMETHODCALLTYPE HookHandleMsg2(
        IContextMenu3* This, UINT uMsg, WPARAM wParam, LPARAM lParam, LRESULT* plResult) {
        HRESULT hr = origHandleMsg2(This, uMsg, wParam, lParam, plResult);
        if (uMsg == WM_INITMENUPOPUP) {
            TryInjectIntoSendToSubMenu(This, (HMENU)wParam);
        }
        return hr;
    }

    static bool TryInstall(void** vtable) {
        if (vtablePtr != nullptr) {
            return vtablePtr == (void*)vtable;
        }
        vtablePtr = (void*)vtable;
        Wh_SetFunctionHook(vtable[7], (void*)HookHandleMsg2, (void**)&origHandleMsg2);
        Wh_ApplyHookOperations();
        return true;
    }
};

void EnsureVtableHooked(IUnknown* pUnk) {
    if (!pUnk) return;

    void** vtableCM = nullptr;
    IContextMenu* pcm = nullptr;
    if (SUCCEEDED(pUnk->QueryInterface(IID_PPV_ARGS(&pcm))) && pcm) {
        vtableCM = *(void***)pcm;
        pcm->Release();
    }

    void** vtableCM2 = nullptr;
    IContextMenu2* pcm2 = nullptr;
    if (SUCCEEDED(pUnk->QueryInterface(IID_PPV_ARGS(&pcm2))) && pcm2) {
        vtableCM2 = *(void***)pcm2;
        pcm2->Release();
    }

    void** vtableCM3 = nullptr;
    IContextMenu3* pcm3 = nullptr;
    if (SUCCEEDED(pUnk->QueryInterface(IID_PPV_ARGS(&pcm3))) && pcm3) {
        vtableCM3 = *(void***)pcm3;
        pcm3->Release();
    }

    std::lock_guard<std::mutex> lock(g_vtableHookMutex);
    if (vtableCM) {
        if (!VtableHookSlot<0>::TryInstall(vtableCM) &&
            !VtableHookSlot<1>::TryInstall(vtableCM) &&
            !VtableHookSlot<2>::TryInstall(vtableCM)) {
            VtableHookSlot<3>::TryInstall(vtableCM);
        }
    }
    if (vtableCM2) {
        if (!Msg2HookSlot<0>::TryInstall(vtableCM2) &&
            !Msg2HookSlot<1>::TryInstall(vtableCM2) &&
            !Msg2HookSlot<2>::TryInstall(vtableCM2)) {
            Msg2HookSlot<3>::TryInstall(vtableCM2);
        }
    }
    if (vtableCM3) {
        if (!Msg3HookSlot<0>::TryInstall(vtableCM3) &&
            !Msg3HookSlot<1>::TryInstall(vtableCM3) &&
            !Msg3HookSlot<2>::TryInstall(vtableCM3)) {
            Msg3HookSlot<3>::TryInstall(vtableCM3);
        }
    }
}

void RegisterMenuContext(
    IUnknown* pUnk,
    HWND hwnd,
    IShellFolder* psf,
    PCIDLIST_ABSOLUTE pidlFolder,
    UINT cidl,
    PCUITEMID_CHILD_ARRAY apidl)
{
    if (!pUnk) return;
    EnsureVtableHooked(pUnk);

    IContextMenu* pcm = nullptr;
    if (FAILED(pUnk->QueryInterface(IID_PPV_ARGS(&pcm))) || !pcm) return;

    MenuContextData data;
    data.ownerHwnd = hwnd;
    ExtractPathsFromShell(psf, pidlFolder, cidl, apidl, data);

    {
        std::lock_guard<std::mutex> lock(g_menuMapMutex);
        if (g_menuDataMap.size() > 128) {
            g_menuDataMap.clear();
        }
        g_menuDataMap[pcm] = std::move(data);
    }
    pcm->Release();
}

using SHCreateDefaultContextMenu_t = HRESULT(WINAPI*)(const DEFCONTEXTMENU* pdcm, REFIID riid, void** ppv);
SHCreateDefaultContextMenu_t SHCreateDefaultContextMenu_Original = nullptr;
SHCreateDefaultContextMenu_t Storage_SHCreateDefaultContextMenu_Original = nullptr;

HRESULT WINAPI SHCreateDefaultContextMenu_Hook(const DEFCONTEXTMENU* pdcm, REFIID riid, void** ppv) {
    HRESULT hr = SHCreateDefaultContextMenu_Original(pdcm, riid, ppv);
    if (SUCCEEDED(hr) && ppv && *ppv && pdcm) {
        RegisterMenuContext((IUnknown*)*ppv, pdcm->hwnd, pdcm->psf, pdcm->pidlFolder, pdcm->cidl, pdcm->apidl);
    }
    return hr;
}

HRESULT WINAPI Storage_SHCreateDefaultContextMenu_Hook(const DEFCONTEXTMENU* pdcm, REFIID riid, void** ppv) {
    HRESULT hr = Storage_SHCreateDefaultContextMenu_Original(pdcm, riid, ppv);
    if (SUCCEEDED(hr) && ppv && *ppv && pdcm) {
        RegisterMenuContext((IUnknown*)*ppv, pdcm->hwnd, pdcm->psf, pdcm->pidlFolder, pdcm->cidl, pdcm->apidl);
    }
    return hr;
}

using CDefFolderMenu_Create2_t = HRESULT(WINAPI*)(
    PCIDLIST_ABSOLUTE pidlFolder, HWND hwnd, UINT cidl, PCUITEMID_CHILD_ARRAY apidl,
    IShellFolder* psf, LPFNDFMCALLBACK pfn, UINT nKeys, const HKEY* ahkeys, IContextMenu** ppcm);
CDefFolderMenu_Create2_t CDefFolderMenu_Create2_Original = nullptr;
CDefFolderMenu_Create2_t Storage_CDefFolderMenu_Create2_Original = nullptr;

HRESULT WINAPI CDefFolderMenu_Create2_Hook(
    PCIDLIST_ABSOLUTE pidlFolder, HWND hwnd, UINT cidl, PCUITEMID_CHILD_ARRAY apidl,
    IShellFolder* psf, LPFNDFMCALLBACK pfn, UINT nKeys, const HKEY* ahkeys, IContextMenu** ppcm)
{
    HRESULT hr = CDefFolderMenu_Create2_Original(pidlFolder, hwnd, cidl, apidl, psf, pfn, nKeys, ahkeys, ppcm);
    if (SUCCEEDED(hr) && ppcm && *ppcm) {
        RegisterMenuContext(*ppcm, hwnd, psf, pidlFolder, cidl, apidl);
    }
    return hr;
}

HRESULT WINAPI Storage_CDefFolderMenu_Create2_Hook(
    PCIDLIST_ABSOLUTE pidlFolder, HWND hwnd, UINT cidl, PCUITEMID_CHILD_ARRAY apidl,
    IShellFolder* psf, LPFNDFMCALLBACK pfn, UINT nKeys, const HKEY* ahkeys, IContextMenu** ppcm)
{
    HRESULT hr = Storage_CDefFolderMenu_Create2_Original(pidlFolder, hwnd, cidl, apidl, psf, pfn, nKeys, ahkeys, ppcm);
    if (SUCCEEDED(hr) && ppcm && *ppcm) {
        RegisterMenuContext(*ppcm, hwnd, psf, pidlFolder, cidl, apidl);
    }
    return hr;
}

// ============================================================================
// Windhawk Lifecycle
// ============================================================================

BOOL Wh_ModInit() {
    Wh_Log(L"Initializing ffsend-context-menu v0.4.1");
    LoadSettings();

    bool anyHooked = false;

    HMODULE hUser32 = GetModuleHandleW(L"user32.dll");
    if (!hUser32) hUser32 = LoadLibraryW(L"user32.dll");
    if (hUser32) {
        void* pTrackEx = (void*)GetProcAddress(hUser32, "TrackPopupMenuEx");
        if (pTrackEx) {
            Wh_SetFunctionHook(pTrackEx, (void*)TrackPopupMenuEx_Hook, (void**)&TrackPopupMenuEx_Original);
        }
        void* pTrack = (void*)GetProcAddress(hUser32, "TrackPopupMenu");
        if (pTrack) {
            Wh_SetFunctionHook(pTrack, (void*)TrackPopupMenu_Hook, (void**)&TrackPopupMenu_Original);
        }
    }

    HMODULE hShell32 = GetModuleHandleW(L"shell32.dll");
    if (hShell32) {
        void* pSHCreate = (void*)GetProcAddress(hShell32, "SHCreateDefaultContextMenu");
        if (pSHCreate) {
            Wh_SetFunctionHook(pSHCreate, (void*)SHCreateDefaultContextMenu_Hook, (void**)&SHCreateDefaultContextMenu_Original);
            anyHooked = true;
        }
        void* pDefMenu = (void*)GetProcAddress(hShell32, "CDefFolderMenu_Create2");
        if (pDefMenu) {
            Wh_SetFunctionHook(pDefMenu, (void*)CDefFolderMenu_Create2_Hook, (void**)&CDefFolderMenu_Create2_Original);
            anyHooked = true;
        }
    }

    HMODULE hStorage = GetModuleHandleW(L"windows.storage.dll");
    if (!hStorage) {
        hStorage = LoadLibraryExW(L"windows.storage.dll", nullptr, LOAD_LIBRARY_SEARCH_SYSTEM32);
    }
    if (hStorage) {
        // windows.storage.dll
        WindhawkUtils::SYMBOL_HOOK storageHooks[] = {
            {
                {L"long __cdecl SHCreateDefaultContextMenu(struct DEFCONTEXTMENU const *,struct _GUID const &,void * *)"},
                &Storage_SHCreateDefaultContextMenu_Original,
                Storage_SHCreateDefaultContextMenu_Hook,
                true
            },
            {
                {L"long __cdecl CDefFolderMenu_Create2(struct _ITEMIDLIST_ABSOLUTE const *,struct HWND__ *,unsigned int,struct _ITEMIDLIST_RELATIVE const * const *,struct IShellFolder *,long (__cdecl *)(struct IShellFolder *,struct HWND__ *,struct IDataObject *,unsigned int,unsigned __int64,__int64),unsigned int,struct HKEY__ * const *,struct IContextMenu * *)"},
                &Storage_CDefFolderMenu_Create2_Original,
                Storage_CDefFolderMenu_Create2_Hook,
                true
            }
        };
        if (WindhawkUtils::HookSymbols(hStorage, storageHooks, ARRAYSIZE(storageHooks))) {
            anyHooked = true;
        }
    }

    return anyHooked ? TRUE : FALSE;
}

void Wh_ModUninit() {
    Wh_Log(L"Uninitializing ffsend-context-menu");
    g_unloading.store(true);

    std::vector<HANDLE> threads;
    std::vector<HWND> dialogs;
    {
        std::lock_guard<std::mutex> lock(g_threadsMutex);
        dialogs = g_dialogWindows;
        threads.swap(g_threads);
    }
    for (HWND hwnd : dialogs) {
        if (IsWindow(hwnd)) {
            PostMessageW(hwnd, WM_CLOSE, 0, 0);
        }
    }
    for (HANDLE h : threads) {
        WaitForSingleObject(h, INFINITE);
        CloseHandle(h);
    }
    {
        std::lock_guard<std::mutex> lock(g_wndClassMutex);
        if (g_wndClassRegistered) {
            UnregisterClassW(kDialogClassName, GetCurrentModuleHandle());
            g_wndClassRegistered = false;
        }
    }
    {
        std::lock_guard<std::mutex> lock(g_menuMapMutex);
        g_menuDataMap.clear();
    }
    {
        std::lock_guard<std::mutex> lock(g_iconMutex);
        if (g_hbmpMenuIcon) {
            DeleteObject(g_hbmpMenuIcon);
            g_hbmpMenuIcon = nullptr;
        }
        g_iconsLoaded = false;
        g_loadedIconSource.clear();
    }
}

void Wh_ModSettingsChanged() {
    LoadSettings();
}

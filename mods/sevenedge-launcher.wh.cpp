// ==WindhawkMod==
// @id              sevenedge-launcher
// @name            Glass Start Menu with Spotlight Search
// @description     A frosted glass launcher in place of the Start menu, and a Spotlight-style search bar in place of the taskbar search and the Run box. Windows 10; not tested on Windows 11
// @version         0.16.0
// @author          SEVENEDGE
// @github          https://github.com/adix65
// @homepage        https://sevenedge.pl
// @include         explorer.exe
// @architecture    x86-64
// @compilerOptions -lgdi32 -lshell32 -lshcore -ldwmapi -ld2d1 -ldwrite -lole32 -luuid -ladvapi32 -lwinhttp
// @license         CC-BY-NC-ND-4.0
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Glass Start Menu with Spotlight Search

SEVENEDGE Launcher: a frosted glass panel with a search field and all your
apps in place of the Windows Start menu, and a Spotlight-style search bar in
place of the taskbar search and the Run box.

![The Start panel](https://raw.githubusercontent.com/sevenedge-pl/sevenedge-windhawk-mods/main/images/launcher-start-panel.png)

The screenshots are from a Windows set to Polish. On other systems the labels
are in English.

## What opens it

- The **Windows key**, **Ctrl+Esc** and the **Start button** open the panel.
- **Win+S** opens the search bar. On the Windows 10 taskbar, so does a click
  on its search box or search icon.
- **Win+R** opens the same bar in place of the Run box.

Each of the three can be turned off in the settings. Hold **Shift** while you
press the Windows key or click the Start button or the search box, and
Windows' own Start or search opens instead. Disable the mod and everything is
as it was: nothing in Windows is replaced or changed, the original is only
kept from showing.

## The panel

- Just type. The list filters as you go, ignoring case and accents,
  and names that start with what you typed come first.
- **Enter** opens the selected app, the **arrows** move the selection, **Esc**
  clears the search and then closes.
- The apps you open most, and the ones pinned to the taskbar or on the
  desktop, are listed first.
- **Right-click** an app for Windows' own menu for it: open, run as
  administrator, open file location, pin, uninstall.
- The buttons at the bottom left open File Explorer, Documents, Downloads,
  Pictures, Settings and Task Manager. The ones on the right lock, sleep,
  restart and shut down. Restart and shut down ask for a second click.

## The search bar

![The search bar](https://raw.githubusercontent.com/sevenedge-pl/sevenedge-windhawk-mods/main/images/launcher-search-bar.png)

A bar in the upper middle of the screen, with results underneath:

- apps, pages of Settings, and files and folders from the Desktop, Documents
  and Downloads (from the third letter on);
- sums and units: `23*17`, `15% of 240`, `sqrt(2)`, `10 km to mi`,
  `72 f to c`. Enter copies the answer;
- currencies, if you turn them on in the settings: `100 eur`,
  `250 usd to pln`;
- commands: lock, sleep, sign out, restart, shut down, empty the Recycle Bin,
  show the desktop. Also `timer 10` (a kitchen timer, in minutes) and
  `kill chrome` (ends a program). The ones that can't be undone ask for Enter
  twice;
- last, a web search for what you typed, which opens in your browser (Google,
  unless you give another address in the settings).

Opened as the Run box, whatever you type runs the way Run would run it: cmd,
regedit, a folder, an address, a program with its switches.

The interface is in English, and in Polish when Windows is in Polish. Numbers
are written the way your regional settings write them.

## Internet

The mod contacts one server, and only if you turn on currencies in the
settings (they're off by default): `api.nbp.pl`, the National Bank of Poland,
for its table of average exchange rates. It asks for the table only while you
type a sum of money in one of the table's currencies: the first time, then
when the table is 12 hours old, and at most every 30 seconds while it can't
be fetched. It's a plain GET request with nothing about you in it.

## How it differs from other mods

Siri Plus Launchpad is the closest: a bigger glass Start for Windows 11 with
its own search over apps, files and Settings pages, a calculator, power
commands and timers, plus voice and clipboard features. It replaces only the
Start menu. Fullscreen Start, StartPad and Nimbus Menu replace Start too,
Spotlight Launcher adds a search bar, and Modern Run Dialog UI replaces the
Run box. This mod puts one search behind the Windows key, Win+S, the taskbar
search box and Win+R, and it runs on Windows 10: the same apps, Settings
pages, files, sums, units and commands come up whichever way you open it. It
draws its own glass, so it doesn't need another tool for the blur.

## Limits

- Made and tested on Windows 10 (21H2). It hasn't been tested on Windows 11,
  where the panel may open in the wrong place on the centered taskbar.
- The glass is a picture of the screen taken when the launcher opens; what
  moves behind it afterwards isn't followed.
- Settings pages are found by their English and Polish names.

## Credits and license

Hooking `ShowStartView` is how the Start-replacing mods in the Windhawk
catalogue do it (Fullscreen Start by Rafael Mendes among them); the fallback
follows Open-Shell. The code here is our own.

Licensed under [CC BY-NC-ND 4.0](https://creativecommons.org/licenses/by-nc-nd/4.0/):
you can use it and share it unchanged with credit, but not sell it or publish
changed versions.

Made by [SEVENEDGE](https://sevenedge.pl), a software house in Krosno, Poland.
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- layout: panel
  $name: Layout
  $options:
  - panel: A panel
  - fullscreen: The whole screen
- position: start
  $name: Where the panel opens
  $options:
  - start: Above the Start button, where Windows' own Start is
  - bottom: Above the middle of the taskbar
  - center: In the middle of the screen
- takeStart: true
  $name: Replace the Start menu
  $description: The Windows key, Ctrl+Esc and the Start button open the launcher.
- takeSearch: true
  $name: Replace the taskbar search
  $description: Win+S opens the search bar, and so does a click on the search box or search icon of the Windows 10 taskbar.
- takeRun: true
  $name: Replace the Run box
  $description: Win+R opens the search bar instead of Windows' Run dialog. What is typed is run the way Run would run it - cmd, regedit, a folder, an address, a program with its switches.
- searchCommands: true
  $name: Commands in the search bar
  $description: lock, sleep, sign out, restart, shut down, recycle bin, desktop - and "timer 10" (a kitchen timer, in minutes) and "kill chrome" (ends a program). The ones that cannot be undone ask for Enter twice.
- searchFiles: true
  $name: Files in the search bar
  $description: The files and folders of the Desktop, Documents and Downloads (two levels deep), found by name from the third letter on.
- calc: true
  $name: Sums and units in the search bar
  $description: Type 23*17, 15% of 240, sqrt(2), 10 km to mi or 72 f to c - the answer is the first result, and Enter copies it.
- calcMoney: false
  $name: Currencies in the search bar (uses the internet)
  $description: 100 eur, 250 usd to pln - at the average rate of the National Bank of Poland, fetched from api.nbp.pl the first time a sum of money is typed, and again after 12 hours.
- webSearch: "https://www.google.com/search?q=%s"
  $name: Web search address
  $description: The last result in the search bar opens this address, with what was typed in place of %s.
- tintColor: "1A1D27"
  $name: Glass tint (RRGGBB)
- tintOpacity: 44
  $name: Glass tint strength (%)
  $description: Higher is darker and easier to read; lower shows more of what is behind.
- sheen: 11
  $name: Sheen (%)
  $description: How much lighter the glass is towards its top. 0 turns it off.
- blur: 28
  $name: Blur (px)
- iconSize: 52
  $name: Icon size (px at 100% scaling)
- animMs: 210
  $name: Opening animation (ms)
*/
// ==/WindhawkModSettings==

// SEVENEDGE Launcher (Glass Start Menu with Spotlight Search)
// Copyright (C) 2026 SEVENEDGE - https://sevenedge.pl
// Licensed under the Creative Commons Attribution-NonCommercial-NoDerivatives
// 4.0 International License: https://creativecommons.org/licenses/by-nc-nd/4.0/

#include <windows.h>
#include <windowsx.h>
#include <shellapi.h>
#include <shlobj.h>
#include <shobjidl.h>
#include <shellscalingapi.h>
#include <dwmapi.h>
#include <tlhelp32.h>
#include <d2d1.h>
#include <dwrite.h>
#include <winhttp.h>
#include <windhawk_utils.h>

#include <algorithm>
#include <atomic>
#include <cmath>
#include <string>
#include <vector>

namespace {

// -----------------------------------------------------------------------------
// Small things
// -----------------------------------------------------------------------------

template <class T>
struct Com {
    T* p = nullptr;
    Com() = default;
    Com(const Com&) = delete;
    Com& operator=(const Com&) = delete;
    ~Com() { reset(); }
    void reset() { if (p) { p->Release(); p = nullptr; } }
    T** operator&() { reset(); return &p; }
    T* operator->() const { return p; }
    operator T*() const { return p; }
};

struct Settings {
    bool  fullscreen  = false;
    int   position    = 0;          // 0 above the Start button, 1 above the taskbar's middle, 2 centre
    bool  takeStart   = true;
    bool  takeSearch  = true;
    bool  takeRun     = true;
    bool  calc = true;
    bool  searchCommands = true, searchFiles = true, calcMoney = false;
    float tint[3]     = { 0x1A / 255.0f, 0x1D / 255.0f, 0x27 / 255.0f };
    float tintOpacity = 0.44f;
    float sheen       = 0.11f;
    int   blur        = 28;
    int   iconSize    = 52;
    int   animMs      = 210;
};
Settings g_cfg;

// The interface is in English, and in Polish when Windows is.
bool g_pl = false;
const wchar_t* Tr(const wchar_t* en, const wchar_t* pl) { return g_pl ? pl : en; }

int ClampInt(PCWSTR name, int lo, int hi) {
    const int v = Wh_GetIntSetting(name);
    return v < lo ? lo : v > hi ? hi : v;
}

void LoadSettings() {
    Settings c;
    {
        WindhawkUtils::StringSetting s = WindhawkUtils::StringSetting::make(L"layout");
        c.fullscreen = !wcscmp(s.get(), L"fullscreen");
    }
    {
        WindhawkUtils::StringSetting s = WindhawkUtils::StringSetting::make(L"position");
        c.position = !wcscmp(s.get(), L"center") ? 2 : !wcscmp(s.get(), L"bottom") ? 1 : 0;
    }
    c.takeStart      = Wh_GetIntSetting(L"takeStart") != 0;
    c.takeSearch     = Wh_GetIntSetting(L"takeSearch") != 0;
    c.takeRun        = Wh_GetIntSetting(L"takeRun") != 0;
    c.calc           = Wh_GetIntSetting(L"calc") != 0;
    c.searchCommands = Wh_GetIntSetting(L"searchCommands") != 0;
    c.searchFiles    = Wh_GetIntSetting(L"searchFiles") != 0;
    c.calcMoney      = Wh_GetIntSetting(L"calcMoney") != 0;
    {
        WindhawkUtils::StringSetting s = WindhawkUtils::StringSetting::make(L"tintColor");
        PCWSTR t = s.get();
        if (*t == L'#') ++t;
        wchar_t* end = nullptr;
        const unsigned long rgb = wcstoul(t, &end, 16);
        if (end && end - t == 6) {
            c.tint[0] = ((rgb >> 16) & 255) / 255.0f;
            c.tint[1] = ((rgb >> 8) & 255) / 255.0f;
            c.tint[2] = (rgb & 255) / 255.0f;
        }
    }
    c.tintOpacity = ClampInt(L"tintOpacity", 0, 95) / 100.0f;
    c.blur        = ClampInt(L"blur", 0, 80);
    c.sheen       = ClampInt(L"sheen", 0, 40) / 100.0f;
    c.iconSize    = ClampInt(L"iconSize", 24, 96);
    c.animMs      = ClampInt(L"animMs", 0, 800);
    g_cfg = c;
}

// Lower case and without accents, in any language: "lacznosc" finds
// "Łączność", "cafe" finds "Café". Letters are taken apart into the letter
// and its marks, and the marks dropped; ł does not come apart, so it is told.
std::wstring Fold(const std::wstring& in) {
    std::wstring s = in;
    if (!s.empty())
        LCMapStringEx(LOCALE_NAME_USER_DEFAULT, LCMAP_LOWERCASE, in.c_str(), (int)in.size(),
                      s.data(), (int)s.size(), nullptr, nullptr, 0);
    std::wstring apart(s.size() * 4 + 4, L'\0');
    const int n = s.empty() ? 0 : FoldStringW(MAP_COMPOSITE, s.c_str(), (int)s.size(), apart.data(), (int)apart.size());
    if (n > 0) {
        s.clear();
        for (int i = 0; i < n; ++i)
            if (apart[i] < 0x300 || apart[i] > 0x36F) s.push_back(apart[i]);
    }
    for (auto& ch : s) if (ch == 0x142) ch = L'l';
    return s;
}

double Now() {
    static LARGE_INTEGER f = [] { LARGE_INTEGER q; QueryPerformanceFrequency(&q); return q; }();
    LARGE_INTEGER c;
    QueryPerformanceCounter(&c);
    return (double)c.QuadPart / (double)f.QuadPart;
}

// -----------------------------------------------------------------------------
// The apps
// -----------------------------------------------------------------------------
// The same list as "All apps" in Start: the virtual folder shell:AppsFolder,
// which has classic programs and Store apps alike.

struct App {
    std::wstring name, fold, target;
    std::wstring find;              // what a search looks in: the name, and what the program is called underneath
    std::vector<UINT32> px;         // icon, premultiplied BGRA
    int  iw = 0, ih = 0;
    int  uses = 0;
    int  tier = 0;                  // 2 pinned to the taskbar, 1 on the desktop
    int  kind = 0;                  // 0 an app, 1 a page of Settings, 2 the web, 3 a command to run, 4 an answer,
                                    // 5 something the launcher does itself, 6 a file or a folder (search only)
    WCHAR key[16] = {};
    ID2D1Bitmap* bmp = nullptr;     // made on the launcher's thread, on first draw
};
using AppList = std::vector<App>;

constexpr GUID kBhidEnumItems =
    { 0x94f60519, 0x2850, 0x4924, { 0xaa, 0x5a, 0xd1, 0x5e, 0x84, 0x86, 0x80, 0x39 } };

std::atomic<bool> g_stop{false};

void LoadIcon(IShellItem* item, int size, App& app) {
    Com<IShellItemImageFactory> factory;
    HBITMAP hbm = nullptr;
    if (FAILED(item->QueryInterface(__uuidof(IShellItemImageFactory), (void**)&factory)) ||
        FAILED(factory->GetImage(SIZE{ size, size }, SIIGBF_ICONONLY, &hbm)) || !hbm)
        return;
    BITMAP bm{};
    if (GetObjectW(hbm, sizeof(bm), &bm) && bm.bmWidth > 0 && bm.bmHeight != 0) {
        const int w = bm.bmWidth, h = std::abs(bm.bmHeight);
        std::vector<UINT32> px((size_t)w * h);
        BITMAPINFO bi{};
        bi.bmiHeader.biSize        = sizeof(bi.bmiHeader);
        bi.bmiHeader.biWidth       = w;
        bi.bmiHeader.biHeight      = -h;
        bi.bmiHeader.biPlanes      = 1;
        bi.bmiHeader.biBitCount    = 32;
        bi.bmiHeader.biCompression = BI_RGB;
        HDC dc = GetDC(nullptr);
        const int lines = GetDIBits(dc, hbm, 0, h, px.data(), &bi, DIB_RGB_COLORS);
        ReleaseDC(nullptr, dc);
        if (lines) {
            // An icon with no alpha at all is opaque; one whose colours
            // exceed its alpha is not premultiplied yet.
            bool anyAlpha = false, premul = true;
            for (UINT32 p : px) {
                const UINT a = p >> 24;
                if (a) anyAlpha = true;
                if (((p >> 16) & 255) > a || ((p >> 8) & 255) > a || (p & 255) > a) premul = false;
            }
            for (auto& p : px) {
                if (!anyAlpha) { p |= 0xFF000000u; continue; }
                if (premul) continue;
                const UINT a = p >> 24;
                p = (a << 24) | ((((p >> 16) & 255) * a / 255) << 16) |
                    ((((p >> 8) & 255) * a / 255) << 8) | ((p & 255) * a / 255);
            }
            app.px = std::move(px);
            app.iw = w;
            app.ih = h;
        }
    }
    DeleteObject(hbm);
}

// What installers leave in the Start menu besides the program itself: help
// files, manuals, web links, uninstallers. Told mostly by what the shortcut
// points at - a document is not an app.
bool Unwanted(const std::wstring& fold, const std::wstring& target) {
    if (fold.empty()) return true;
    const std::wstring t = Fold(target);
    static const wchar_t* const docs[] = {
        L".chm", L".hlp", L".htm", L".html", L".url", L".txt", L".pdf", L".rtf", L".ini",
        L".log", L".xml", L".website", L".mht", L".md", L".doc", L".docx",
    };
    for (const wchar_t* ext : docs) {
        const size_t n = wcslen(ext);
        if (t.size() > n && t.compare(t.size() - n, n, ext) == 0) return true;
    }
    static const wchar_t* const words[] = {
        L"uninstall", L"odinstaluj", L"readme", L"release notes", L"documentation", L"dokumentacja",
        L"on the web", L"what's new", L"co nowego",
    };
    for (const wchar_t* w : words) if (fold.find(w) != std::wstring::npos) return true;
    return t.find(L"unins") != std::wstring::npos || t.rfind(L"http://", 0) == 0 ||
           t.rfind(L"https://", 0) == 0;
}

// The names of what the user keeps at hand: shortcuts pinned to the taskbar
// and on the desktop. Apps with those names are listed first.
void CollectFavourites(std::vector<std::pair<std::wstring, int>>& out) {
    const auto scan = [&](const std::wstring& dir, int tier) {
        WIN32_FIND_DATAW fd{};
        HANDLE h = FindFirstFileW((dir + L"\\*.lnk").c_str(), &fd);
        if (h == INVALID_HANDLE_VALUE) return;
        do {
            std::wstring name = fd.cFileName;
            if (name.size() > 4) name.resize(name.size() - 4);
            out.emplace_back(Fold(name), tier);
        } while (FindNextFileW(h, &fd));
        FindClose(h);
    };
    const auto known = [](REFKNOWNFOLDERID id) {
        std::wstring path;
        PWSTR p = nullptr;
        if (SUCCEEDED(SHGetKnownFolderPath(id, 0, nullptr, &p)) && p) path = p;
        CoTaskMemFree(p);
        return path;
    };
    if (const std::wstring roaming = known(FOLDERID_RoamingAppData); !roaming.empty())
        scan(roaming + L"\\Microsoft\\Internet Explorer\\Quick Launch\\User Pinned\\TaskBar", 2);
    if (const std::wstring desk = known(FOLDERID_Desktop); !desk.empty()) scan(desk, 1);
    if (const std::wstring pub = known(FOLDERID_PublicDesktop); !pub.empty()) scan(pub, 1);
}

void UsageKey(const std::wstring& target, WCHAR out[16]) {
    UINT32 h = 2166136261u;
    for (wchar_t c : Fold(target)) { h ^= (UINT32)c; h *= 16777619u; }
    wsprintfW(out, L"u%08X", h);
}

// What a program is called underneath its display name: "cmd" for Command
// Prompt (whatever the language of Windows calls it), "regedit", "code",
// "calculator". Typing that finds it too.
std::wstring AliasOf(const std::wstring& parsing) {
    std::wstring s = Fold(parsing);
    const size_t bang = s.find(L'!');                   // a packaged app: family!app
    if (bang != std::wstring::npos) s.resize(bang);
    const size_t slash = s.find_last_of(L"\\/");
    if (slash != std::wstring::npos) s.erase(0, slash + 1);
    if (bang != std::wstring::npos) {
        const size_t under = s.find(L'_');              // ...family_publisher
        if (under != std::wstring::npos) s.resize(under);
    } else {
        const size_t dot = s.rfind(L'.');               // the extension of a file
        if (dot != std::wstring::npos && s.size() - dot <= 5) s.resize(dot);
    }
    if (s.find(L'{') != std::wstring::npos) return L"";
    for (auto& c : s) if (c == L'.' || c == L'_' || c == L'-') c = L' ';
    return s;
}

AppList* EnumerateApps(int iconPx) {
    auto* list = new AppList;
    Com<IShellItem> folder;
    Com<IEnumShellItems> items;
    if (FAILED(SHCreateItemFromParsingName(L"shell:AppsFolder", nullptr,
                                           __uuidof(IShellItem), (void**)&folder)) ||
        FAILED(folder->BindToHandler(nullptr, kBhidEnumItems,
                                     __uuidof(IEnumShellItems), (void**)&items)))
        return list;
    std::vector<std::pair<std::wstring, int>> favourites;
    CollectFavourites(favourites);
    for (;;) {
        Com<IShellItem> item;
        if (g_stop || items->Next(1, &item, nullptr) != S_OK) break;
        PWSTR name = nullptr, parsing = nullptr;
        if (SUCCEEDED(item->GetDisplayName(SIGDN_NORMALDISPLAY, &name)) &&
            SUCCEEDED(item->GetDisplayName(SIGDN_PARENTRELATIVEPARSING, &parsing)) && name && parsing) {
            App app;
            app.name   = name;
            app.fold   = Fold(app.name);
            app.target = std::wstring(L"shell:AppsFolder\\") + parsing;
            app.find   = app.fold;
            if (const std::wstring alias = AliasOf(parsing); !alias.empty() && app.fold.find(alias) == std::wstring::npos) {
                app.find += L' ';
                app.find += alias;
            }
            if (!Unwanted(app.fold, parsing)) {
                UsageKey(app.target, app.key);
                app.uses = Wh_GetIntValue(app.key, 0);
                for (const auto& f : favourites)
                    if (f.first == app.fold && f.second > app.tier) app.tier = f.second;
                // What every Start menu has at hand.
                static const wchar_t* const staples[] = {
                    L"microsoft.windows.explorer", L"immersivecontrolpanel", L"microsoft.windows.controlpanel",
                    L"microsoft.windowscalculator", L"\\notepad.exe", L"\\taskmgr.exe",
                };
                if (!app.tier) {
                    const std::wstring t = Fold(parsing);
                    for (const wchar_t* st : staples)
                        if (t.find(st) != std::wstring::npos) { app.tier = 1; break; }
                }
                LoadIcon(item, iconPx, app);
                list->push_back(std::move(app));
            }
        }
        CoTaskMemFree(name);
        CoTaskMemFree(parsing);
    }
    std::stable_sort(list->begin(), list->end(), [](const App& a, const App& b) {
        return CompareStringEx(LOCALE_NAME_USER_DEFAULT, LINGUISTIC_IGNORECASE | SORT_DIGITSASNUMBERS,
                               a.name.c_str(), (int)a.name.size(), b.name.c_str(), (int)b.name.size(),
                               nullptr, nullptr, 0) == CSTR_LESS_THAN;
    });
    // The same app can be there twice: a shortcut for this user and one for all.
    list->erase(std::unique(list->begin(), list->end(), [](const App& a, const App& b) {
        return a.fold == b.fold && Fold(a.target) == Fold(b.target);
    }), list->end());
    return list;
}

// What search finds besides apps: the pages of Settings, and the web. A page
// is found by its English and its Polish name, whichever Windows is in.
struct SettingsPage { const wchar_t* en; const wchar_t* pl; const wchar_t* uri; const wchar_t* also; };
const SettingsPage kSettingsPages[] = {
    { L"Display",             L"Ekran",                       L"ms-settings:display",                    L"monitor resolution scale screen rozdzielczosc skalowanie wyswietlacz" },
    { L"Night light",         L"Nocne światło",               L"ms-settings:nightlight",                 L"blue light screen ekran" },
    { L"Sound",               L"Dźwięk",                      L"ms-settings:sound",                      L"speaker microphone audio volume glosnik mikrofon glosnosc" },
    { L"Bluetooth & devices", L"Bluetooth i urządzenia",      L"ms-settings:bluetooth",                  L"headphones sluchawki" },
    { L"Printers & scanners", L"Drukarki i skanery",          L"ms-settings:printers",                   L"" },
    { L"Mouse",               L"Mysz",                        L"ms-settings:mousetouchpad",              L"cursor touchpad kursor" },
    { L"Typing",              L"Pisanie",                     L"ms-settings:typing",                     L"keyboard klawiatura" },
    { L"Wi-Fi",               L"Wi-Fi",                       L"ms-settings:network-wifi",               L"wifi wireless network internet siec" },
    { L"Ethernet",            L"Ethernet",                    L"ms-settings:network-ethernet",           L"network cable siec kabel" },
    { L"Network & internet",  L"Sieć i Internet",             L"ms-settings:network-status",             L"" },
    { L"VPN",                 L"VPN",                         L"ms-settings:network-vpn",                L"network siec" },
    { L"Personalization",     L"Personalizacja",              L"ms-settings:personalization",            L"appearance wyglad" },
    { L"Background",          L"Tło pulpitu",                 L"ms-settings:personalization-background", L"wallpaper desktop tapeta" },
    { L"Colors",              L"Kolory",                      L"ms-settings:colors",                     L"dark mode accent ciemny motyw akcent" },
    { L"Themes",              L"Motywy",                      L"ms-settings:themes",                     L"" },
    { L"Lock screen",         L"Ekran blokady",               L"ms-settings:lockscreen",                 L"" },
    { L"Fonts",               L"Czcionki",                    L"ms-settings:fonts",                      L"" },
    { L"Taskbar",             L"Pasek zadań",                 L"ms-settings:taskbar",                    L"" },
    { L"Installed apps",      L"Zainstalowane aplikacje",     L"ms-settings:appsfeatures",               L"apps features uninstall programs aplikacje i funkcje odinstaluj programy" },
    { L"Default apps",        L"Aplikacje domyślne",          L"ms-settings:defaultapps",                L"browser przegladarka" },
    { L"Startup apps",        L"Autostart",                   L"ms-settings:startupapps",                L"startup uruchamianie" },
    { L"Windows Update",      L"Windows Update",              L"ms-settings:windowsupdate",              L"updates aktualizacje" },
    { L"Windows Security",    L"Zabezpieczenia Windows",      L"ms-settings:windowsdefender",            L"antivirus defender antywirus" },
    { L"Troubleshoot",        L"Rozwiązywanie problemów",     L"ms-settings:troubleshoot",               L"" },
    { L"Power & sleep",       L"Zasilanie i uśpienie",        L"ms-settings:powersleep",                 L"battery bateria" },
    { L"Storage",             L"Pamięć",                      L"ms-settings:storagesense",               L"disk space dysk miejsce" },
    { L"Notifications",       L"Powiadomienia",               L"ms-settings:notifications",              L"" },
    { L"Multitasking",        L"Wielozadaniowość",            L"ms-settings:multitasking",               L"snap windows przyciaganie okien" },
    { L"Clipboard",           L"Schowek",                     L"ms-settings:clipboard",                  L"" },
    { L"Date & time",         L"Data i godzina",              L"ms-settings:dateandtime",                L"clock time czas zegar" },
    { L"Language & region",   L"Język i region",              L"ms-settings:regionlanguage",             L"" },
    { L"Your info",           L"Twoje informacje",            L"ms-settings:yourinfo",                   L"accounts user konta uzytkownik" },
    { L"Sign-in options",     L"Opcje logowania",             L"ms-settings:signinoptions",              L"password pin haslo" },
    { L"Privacy & security",  L"Prywatność i zabezpieczenia", L"ms-settings:privacy",                    L"" },
    { L"Game Mode",           L"Tryb gry",                    L"ms-settings:gaming-gamemode",            L"games gry" },
    { L"About",               L"Informacje",                  L"ms-settings:about",                      L"system computer version pc komputer wersja informacje o systemie" },
};

void AppendExtras(AppList& list) {
    for (const SettingsPage& p : kSettingsPages) {
        App a;
        a.kind   = 1;
        a.name   = Tr(p.en, p.pl);
        a.fold   = Fold(a.name) + L" " + Fold(g_pl ? p.en : p.pl);
        if (p.also[0]) { a.fold += L' '; a.fold += p.also; }
        a.target = p.uri;
        UsageKey(a.target, a.key);
        a.uses   = Wh_GetIntValue(a.key, 0);
        list.push_back(std::move(a));
    }
    App run;                            // its name is the command typed
    run.kind = 3;
    list.push_back(std::move(run));
    App web;                            // its name is what is being searched for
    web.kind = 2;
    list.push_back(std::move(web));
    App answer;                         // its name is the result of a sum, or of a conversion
    answer.kind = 4;
    list.push_back(std::move(answer));
    if (g_cfg.searchCommands) {
        static const struct { const wchar_t* en; const wchar_t* pl; const wchar_t* also; const wchar_t* what; } kCommands[] = {
            { L"Lock the computer",      L"Zablokuj komputer",         L"lock blokada",                                L"lock" },
            { L"Sleep",                  L"Uśpij komputer",            L"sleep spij",                                  L"sleep" },
            { L"Sign out",               L"Wyloguj",                   L"logout log off wylogowanie",                  L"logoff" },
            { L"Restart the computer",   L"Uruchom ponownie komputer", L"restart reboot",                              L"restart" },
            { L"Shut down the computer", L"Wyłącz komputer",           L"shutdown power off zamknij",                  L"off" },
            { L"Empty the Recycle Bin",  L"Opróżnij kosz",             L"recycle bin trash smieci",                    L"bin" },
            { L"Show the desktop",       L"Pokaż pulpit",              L"desktop minimize all minimalizuj wszystko",   L"desk" },
        };
        for (const auto& c : kCommands) {
            App a;
            a.kind   = 5;
            a.name   = Tr(c.en, c.pl);
            a.fold   = Fold(a.name) + L" " + Fold(g_pl ? c.en : c.pl) + L" " + c.also;
            a.target = c.what;
            list.push_back(std::move(a));
        }
    }
}

// The files and folders of a folder, and of the folders in it.
void AddFolder(AppList& list, const std::wstring& dir, int depth, int& left) {
    WIN32_FIND_DATAW fd{};
    HANDLE h = FindFirstFileExW((dir + L"\\*").c_str(), FindExInfoBasic, &fd, FindExSearchNameMatch, nullptr, FIND_FIRST_EX_LARGE_FETCH);
    if (h == INVALID_HANDLE_VALUE) return;
    do {
        if (left <= 0) break;
        if (fd.cFileName[0] == L'.' || fd.cFileName[0] == L'~' || fd.cFileName[0] == L'$') continue;
        if (fd.dwFileAttributes & (FILE_ATTRIBUTE_HIDDEN | FILE_ATTRIBUTE_SYSTEM)) continue;
        const bool folder = (fd.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) != 0;
        const wchar_t* ext = wcsrchr(fd.cFileName, L'.');
        if (!folder && ext && (!_wcsicmp(ext, L".lnk") || !_wcsicmp(ext, L".url") || !_wcsicmp(ext, L".ini") || !_wcsicmp(ext, L".tmp"))) continue;
        const std::wstring path = dir + L"\\" + fd.cFileName;
        App a;
        a.kind   = 6;
        a.tier   = folder ? 1 : 0;
        a.name   = fd.cFileName;
        a.fold   = Fold(a.name);
        a.target = path;
        list.push_back(std::move(a));
        --left;
        if (folder && depth > 0 && !(fd.dwFileAttributes & FILE_ATTRIBUTE_REPARSE_POINT)) AddFolder(list, path, depth - 1, left);
    } while (FindNextFileW(h, &fd));
    FindClose(h);
}

void AppendFiles(AppList& list) {
    int left = 4000;
    for (const KNOWNFOLDERID* id : { &FOLDERID_Desktop, &FOLDERID_Documents, &FOLDERID_Downloads }) {
        PWSTR path = nullptr;
        if (SUCCEEDED(SHGetKnownFolderPath(*id, 0, nullptr, &path)) && path) AddFolder(list, path, 1, left);
        CoTaskMemFree(path);
    }
}

// What Win+R would run: the name of a program, a console or a Control Panel
// item that Windows can find by itself - "cmd", "regedit", "services".
bool Runnable(const std::wstring& q, std::wstring& path) {
    if (q.size() < 2 || q.size() > 60 || q.find_first_of(L" \t\"<>|*?") != std::wstring::npos) return false;
    WCHAR found[MAX_PATH] = {};
    for (const wchar_t* ext : { L".exe", L".msc", L".cpl" }) {
        if (SearchPathW(nullptr, q.c_str(), ext, MAX_PATH, found, nullptr)) {
            path = found;
            return true;
        }
    }
    return false;
}

int CountApps(const AppList& list) {
    return (int)std::count_if(list.begin(), list.end(), [](const App& a) { return a.kind == 0; });
}

// The text of a query as part of an address.
std::wstring UrlEncode(const std::wstring& text) {
    std::string utf8;
    const int n = WideCharToMultiByte(CP_UTF8, 0, text.c_str(), (int)text.size(), nullptr, 0, nullptr, nullptr);
    if (n > 0) {
        utf8.resize(n);
        WideCharToMultiByte(CP_UTF8, 0, text.c_str(), (int)text.size(), utf8.data(), n, nullptr, nullptr);
    }
    std::wstring out;
    for (const unsigned char c : utf8) {
        if ((c >= '0' && c <= '9') || (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') ||
            c == '-' || c == '_' || c == '.' || c == '~') {
            out.push_back((wchar_t)c);
        } else {
            static const wchar_t hex[] = L"0123456789ABCDEF";
            out.push_back(L'%');
            out.push_back(hex[c >> 4]);
            out.push_back(hex[c & 15]);
        }
    }
    return out;
}

// -----------------------------------------------------------------------------
// State of the launcher window (its own thread only, unless said otherwise)
// -----------------------------------------------------------------------------

constexpr WCHAR kClass[] = L"SevenedgeLauncher";
constexpr UINT WM_APP_TOGGLE = WM_APP + 1;      // wParam: 1 = asked for as search, 2 = as the Run box
constexpr UINT WM_APP_APPS   = WM_APP + 2;      // lParam: AppList*
constexpr UINT WM_APP_RELOAD = WM_APP + 3;      // settings changed
constexpr UINT WM_APP_RATES  = WM_APP + 6;      // the exchange rates have come

std::atomic<HWND> g_wnd{nullptr};               // read by the hooks
HANDLE g_thread = nullptr, g_loader = nullptr;
std::atomic<bool> g_loading{false};
std::atomic<bool> g_symbolRoute{false};         // Start is taken at ShowStartView

AppList g_apps;
bool    g_appsLoaded = false;
double  g_appsAt = 0.0;
std::vector<int> g_view;                        // indices into g_apps, as shown
std::wstring g_query;
int  g_sel = 0, g_hover = -1, g_hoverPower = -1, g_hoverPlace = -1;
float g_scroll = 0.0f;                          // pixels
int  g_split = 0;                               // how many of g_view are the favourites
int  g_web = -1;                                // where in g_apps the web search is
int  g_run = -1;                                // ...and the command to run
int  g_calc = -1;                               // ...and the answer to a sum
int  g_confirm = -1;                            // the entry of g_apps that wants Enter once more
double g_confirmAt = 0.0;
POINT g_openPt{ LONG_MIN, LONG_MIN };           // where the pointer was when the launcher opened
bool g_grow = false;                            // the search panel is changing height
double g_growLast = 0.0;
bool g_search = false;                          // opened as search: a bar, not the panel
bool g_runMode = false;                         // ...and that bar stands in for the Run box

// The list as laid out: rows of tiles, and the captions between them.
struct Row { int kind; int first; int count; float y, h; };     // kind 0 tiles, 1/2 a caption
std::vector<Row> g_rows;
float g_contentH = 0.0f;
// The menu of an app (right click), drawn by the launcher in its own style.
// The entries are the ones Windows has for that app.
struct MenuItem { std::wstring text; UINT id = 0; bool sep = false; };
struct CtxMenu {
    bool open = false;
    D2D1_RECT_F rc{};
    std::vector<MenuItem> items;
    int hover = -1;
    float rowH = 0, sepH = 0;
    IContextMenu* cm = nullptr;
    HMENU menu = nullptr;
    POINT at{};
} g_ctx;
int  g_armed = -1;                              // power button waiting for its second click
bool g_keyNav = false;                          // the arrows were used: show which app is selected
double g_armedAt = 0.0;

bool   g_shown = false;
int    g_dir = 0;                               // +1 opening, -1 closing, 0 at rest
float  g_anim = 0.0f;
double g_animLast = 0.0;

struct Layout {
    float s = 1.0f;                 // DPI scale
    int   winX = 0, winY = 0, winW = 0, winH = 0;
    D2D1_RECT_F panel{};
    D2D1_RECT_F glass{};            // what the blurred picture was taken of; the panel may be smaller
    bool  spot = false;             // the search bar, with results unfolding under it
    float rowH = 0;
    int   maxRows = 7;
    float spotTo = 0;               // the bottom the search panel is growing towards
    D2D1_POINT_2F origin{};         // the point the panel grows out of
    float slide = 1.0f;             // +1: it rises into place, -1: it drops
    float radius = 0, margin = 0;
    D2D1_RECT_F search{};
    float gridL = 0, gridT = 0, cellW = 0, cellH = 0, icon = 0;
    int   cols = 1, rows = 1;
    D2D1_RECT_F power[4]{};
    D2D1_RECT_F place[6]{};
    D2D1_RECT_F hint{};
    float gridH = 0, capH = 0;
} L;

struct Surface {
    HDC dc = nullptr;
    HBITMAP bmp = nullptr;
    HGDIOBJ old = nullptr;
    void* bits = nullptr;
    int w = 0, h = 0;
    void Free() {
        if (dc) { if (old) SelectObject(dc, old); DeleteDC(dc); dc = nullptr; }
        if (bmp) { DeleteObject(bmp); bmp = nullptr; }
        old = nullptr; bits = nullptr; w = h = 0;
    }
} g_surf;

// Released by UiThread when the mod goes. When Explorer exits instead, the
// mod is not told and Direct2D may be gone already: nothing is released then.
[[clang::no_destroy]] Com<ID2D1Factory>        g_d2d;
[[clang::no_destroy]] Com<IDWriteFactory>      g_dw;
[[clang::no_destroy]] Com<ID2D1DCRenderTarget> g_rt;
[[clang::no_destroy]] Com<ID2D1SolidColorBrush> g_brush;
[[clang::no_destroy]] Com<ID2D1Bitmap>         g_back;                // the blurred screen
[[clang::no_destroy]] Com<IDWriteTextFormat>   g_fSearch, g_fLabel, g_fHint, g_fHintMid, g_fGlyph, g_fBig;
float g_formatScale = 0.0f;

// The places every Start menu keeps within reach.
struct Place { const wchar_t* glyph; const wchar_t* en; const wchar_t* pl; const wchar_t* run; };
const Place kPlaces[6] = {
    { L"\xEC50", L"File Explorer", L"Eksplorator plików", L"explorer.exe" },
    { L"\xE8A5", L"Documents",     L"Dokumenty",          L"shell:Personal" },
    { L"\xE896", L"Downloads",     L"Pobrane",            L"shell:Downloads" },
    { L"\xE91B", L"Pictures",      L"Obrazy",             L"shell:My Pictures" },
    { L"\xE713", L"Settings",      L"Ustawienia",         L"ms-settings:" },
    { L"\xE9D9", L"Task Manager",  L"Menedżer zadań",     L"taskmgr.exe" },
};
const wchar_t* const kPowerGlyph[4] = { L"\xE72E", L"\xE708", L"\xE72C", L"\xE7E8" };
const wchar_t* const kPowerEn[4]    = { L"Lock", L"Sleep", L"Restart", L"Shut down" };
const wchar_t* const kPowerPl[4]    = { L"Zablokuj", L"Uśpij", L"Uruchom ponownie", L"Wyłącz" };
const wchar_t* PowerName(int i) { return Tr(kPowerEn[i], kPowerPl[i]); }
const wchar_t* PlaceName(int i) { return Tr(kPlaces[i].en, kPlaces[i].pl); }

// -----------------------------------------------------------------------------
// The glass: a blurred picture of what is behind the panel
// -----------------------------------------------------------------------------

void BoxBlur(std::vector<UINT32>& img, int w, int h, int r) {
    if (r < 1 || w < 2 || h < 2) return;
    std::vector<UINT32> tmp(img.size());
    for (int pass = 0; pass < 2; ++pass) {
        const bool horiz = pass == 0;
        const int n = horiz ? w : h, lines = horiz ? h : w;
        const std::vector<UINT32>& src = horiz ? img : tmp;
        std::vector<UINT32>& dst = horiz ? tmp : img;
        for (int l = 0; l < lines; ++l) {
            auto at = [&](int i) -> UINT32 {
                i = i < 0 ? 0 : i >= n ? n - 1 : i;
                return horiz ? src[(size_t)l * w + i] : src[(size_t)i * w + l];
            };
            int sb = 0, sg = 0, sr = 0;
            for (int i = -r; i <= r; ++i) {
                const UINT32 p = at(i);
                sb += p & 255; sg += (p >> 8) & 255; sr += (p >> 16) & 255;
            }
            const int div = 2 * r + 1;
            for (int i = 0; i < n; ++i) {
                const UINT32 out = 0xFF000000u | ((UINT32)(sr / div) << 16) |
                                   ((UINT32)(sg / div) << 8) | (UINT32)(sb / div);
                if (horiz) dst[(size_t)l * w + i] = out; else dst[(size_t)i * w + l] = out;
                const UINT32 a = at(i + r + 1), b = at(i - r);
                sb += (int)(a & 255) - (int)(b & 255);
                sg += (int)((a >> 8) & 255) - (int)((b >> 8) & 255);
                sr += (int)((a >> 16) & 255) - (int)((b >> 16) & 255);
            }
        }
    }
}

// The screen at `rc`, a quarter of the size, blurred. Taken before the
// launcher is shown, so the launcher is not in it.
bool GrabBlurred(const RECT& rc, int blurPx, std::vector<UINT32>& out, int& w, int& h) {
    const int sw = rc.right - rc.left, sh = rc.bottom - rc.top;
    w = std::max(8, sw / 4);
    h = std::max(8, sh / 4);
    BITMAPINFO bi{};
    bi.bmiHeader.biSize        = sizeof(bi.bmiHeader);
    bi.bmiHeader.biWidth       = w;
    bi.bmiHeader.biHeight      = -h;
    bi.bmiHeader.biPlanes      = 1;
    bi.bmiHeader.biBitCount    = 32;
    bi.bmiHeader.biCompression = BI_RGB;
    HDC screen = GetDC(nullptr);
    if (!screen) return false;
    void* bits = nullptr;
    HBITMAP hbm = CreateDIBSection(screen, &bi, DIB_RGB_COLORS, &bits, nullptr, 0);
    bool ok = false;
    if (hbm && bits) {
        HDC mem = CreateCompatibleDC(screen);
        HGDIOBJ old = SelectObject(mem, hbm);
        SetStretchBltMode(mem, HALFTONE);
        SetBrushOrgEx(mem, 0, 0, nullptr);
        ok = StretchBlt(mem, 0, 0, w, h, screen, rc.left, rc.top, sw, sh, SRCCOPY) != FALSE;
        GdiFlush();
        if (ok) {
            out.assign((const UINT32*)bits, (const UINT32*)bits + (size_t)w * h);
            for (auto& p : out) p |= 0xFF000000u;
        }
        SelectObject(mem, old);
        DeleteDC(mem);
    }
    if (hbm) DeleteObject(hbm);
    ReleaseDC(nullptr, screen);
    if (!ok) return false;
    const int r = std::max(1, blurPx / 8);       // three passes of a box come close to a Gaussian
    if (blurPx > 0) for (int i = 0; i < 3; ++i) BoxBlur(out, w, h, r);
    return true;
}

// -----------------------------------------------------------------------------
// Filtering
// -----------------------------------------------------------------------------

// 0: the name starts with it; 1: a word in the name does; 2: it is somewhere
// inside; -1: not there.
int Rank(const App& a, const std::wstring& q) {
    if (q.empty()) return 0;
    const std::wstring& in = a.find.empty() ? a.fold : a.find;
    const size_t pos = in.find(q);
    if (pos == std::wstring::npos) return -1;
    if (pos == 0) return 0;
    for (size_t at = pos; at != std::wstring::npos; at = in.find(q, at + 1))
        if (in[at - 1] == L' ' || in[at - 1] == L'-' || in[at - 1] == L'.') return 1;
    return 2;
}

// Lays g_view out as rows: with nothing typed, the favourites under one
// caption and everything else under another; while searching, just results.
void BuildRows() {
    g_rows.clear();
    float y = 0.0f;
    const int cols = std::max(1, L.cols);
    const auto tiles = [&](int from, int to) {
        for (int i = from; i < to; i += cols) {
            g_rows.push_back(Row{ 0, i, std::min(cols, to - i), y, L.cellH });
            y += L.cellH;
        }
    };
    const int n = (int)g_view.size();
    if (g_split > 0 && g_split < n) {
        g_rows.push_back(Row{ 1, 0, 0, y, L.capH }); y += L.capH;
        tiles(0, g_split);
        y += 6.0f * L.s;
        g_rows.push_back(Row{ 2, 0, 0, y, L.capH }); y += L.capH;
        tiles(g_split, n);
    } else {
        tiles(0, n);
    }
    g_contentH = y;
    if (L.spot) {
        // The bar alone, or the bar and what was found (or one line to say nothing was).
        const int lines = n > 0 ? n : g_query.empty() ? 0 : 1;
        L.spotTo = L.search.bottom + (lines ? 4.0f * L.s + lines * L.rowH + 8.0f * L.s : 0.0f);
        if (g_shown && g_cfg.animMs > 0 && L.spotTo != L.panel.bottom) {
            if (!g_grow) g_growLast = Now();
            g_grow = true;
        } else {
            L.panel.bottom = L.spotTo;
        }
    }
}

// -----------------------------------------------------------------------------
// From the internet: exchange rates
// -----------------------------------------------------------------------------
// One thing is fetched, on a thread of its own and only when asked for: the
// table of average exchange rates of the National Bank of Poland, from
// api.nbp.pl, when a sum of money is typed into the search bar - and only if
// currencies are turned on in the settings.

std::atomic<bool> g_netQuit{false};      // the mod is going: no further fetch is begun
SRWLOCK   g_netLock = SRWLOCK_INIT;
HINTERNET g_netLive[2] = {};             // the requests on their way, one for each fetching thread

// The mod is going and will not wait for a server that is slow to answer:
// closing a request ends whatever call is waiting on it.
void AbortNet() {
    g_netQuit = true;
    AcquireSRWLockExclusive(&g_netLock);
    for (HINTERNET& h : g_netLive) if (h) { WinHttpCloseHandle(h); h = nullptr; }
    ReleaseSRWLockExclusive(&g_netLock);
}

// `status`, if asked for: what the server answered (0 - it was not reached).
bool HttpGet(const std::wstring& url, std::string& out, size_t cap, DWORD* statusOut = nullptr) {
    out.clear();
    if (statusOut) *statusOut = 0;
    if (g_netQuit) return false;
    WCHAR host[200] = {}, path[1500] = {}, extra[1500] = {};
    URL_COMPONENTS uc{};
    uc.dwStructSize = sizeof(uc);
    uc.lpszHostName = host;   uc.dwHostNameLength = 200;
    uc.lpszUrlPath = path;    uc.dwUrlPathLength = 1500;
    uc.lpszExtraInfo = extra; uc.dwExtraInfoLength = 1500;
    if (!WinHttpCrackUrl(url.c_str(), 0, 0, &uc)) return false;
    const std::wstring full = std::wstring(path) + extra;
    HINTERNET s = WinHttpOpen(L"SEVENEDGE Launcher", WINHTTP_ACCESS_TYPE_DEFAULT_PROXY, WINHTTP_NO_PROXY_NAME,
                              WINHTTP_NO_PROXY_BYPASS, 0);
    if (!s) return false;
    WinHttpSetTimeouts(s, 4000, 4000, 4000, 6000);
    HINTERNET c = WinHttpConnect(s, host, uc.nPort, 0);
    HINTERNET r = c ? WinHttpOpenRequest(c, L"GET", full.c_str(), nullptr, WINHTTP_NO_REFERER, WINHTTP_DEFAULT_ACCEPT_TYPES,
                                         uc.nScheme == INTERNET_SCHEME_HTTPS ? WINHTTP_FLAG_SECURE : 0) : nullptr;
    // Listed, so that the unload can end it; a request the unload has closed is not closed again here.
    int slot = -1;
    if (r) {
        AcquireSRWLockExclusive(&g_netLock);
        if (g_netQuit) { WinHttpCloseHandle(r); r = nullptr; }
        else for (int i = 0; i < 2 && slot < 0; ++i) if (!g_netLive[i]) { g_netLive[i] = r; slot = i; }
        ReleaseSRWLockExclusive(&g_netLock);
    }
    bool ok = false;
    if (r && WinHttpSendRequest(r, WINHTTP_NO_ADDITIONAL_HEADERS, 0, WINHTTP_NO_REQUEST_DATA, 0, 0, 0) &&
        WinHttpReceiveResponse(r, nullptr)) {
        DWORD status = 0, len = sizeof(status);
        WinHttpQueryHeaders(r, WINHTTP_QUERY_STATUS_CODE | WINHTTP_QUERY_FLAG_NUMBER, WINHTTP_HEADER_NAME_BY_INDEX,
                            &status, &len, WINHTTP_NO_HEADER_INDEX);
        if (statusOut) *statusOut = status;
        if (status == 200) {
            for (;;) {
                char buf[8192];
                DWORD got = 0;
                if (!WinHttpReadData(r, buf, sizeof(buf), &got) || !got) break;
                if (out.size() + got > cap) { out.clear(); break; }
                out.append(buf, got);
            }
            ok = !out.empty();
        }
    }
    if (r) {
        AcquireSRWLockExclusive(&g_netLock);
        const bool cut = slot >= 0 && g_netLive[slot] != r;       // closed by the unload
        if (slot >= 0 && !cut) g_netLive[slot] = nullptr;
        ReleaseSRWLockExclusive(&g_netLock);
        if (cut) { ok = false; out.clear(); } else WinHttpCloseHandle(r);
    }
    if (c) WinHttpCloseHandle(c);
    WinHttpCloseHandle(s);
    return ok;
}

HANDLE g_netThread[2] = {};             // [0] the rates' fetch; joined when the mod goes

void StartNetThread(int which, LPTHREAD_START_ROUTINE proc, std::atomic<bool>& busy) {
    if (g_netThread[which]) { WaitForSingleObject(g_netThread[which], INFINITE); CloseHandle(g_netThread[which]); }
    g_netThread[which] = CreateThread(nullptr, 0, proc, nullptr, 0, nullptr);
    if (!g_netThread[which]) busy = false;
}

// --- exchange rates: zloty for one unit of each currency
struct Rates {
    SRWLOCK lock = SRWLOCK_INIT;
    std::vector<std::pair<std::wstring, double>> list;
    double at = -1.0e9;                 // when they were last asked for
    std::atomic<bool> busy{false};
} g_rates;

// ..."code":"USD","mid":4.0123...
void ParseRates(const std::string& json, std::vector<std::pair<std::wstring, double>>& out) {
    for (size_t at = 0; (at = json.find("\"code\":\"", at)) != std::string::npos; ) {
        at += 8;
        if (at + 3 >= json.size() || json[at + 3] != '"') continue;
        const std::string code = json.substr(at, 3);
        const size_t mid = json.find("\"mid\":", at);
        if (mid == std::string::npos || mid - at > 40) continue;
        const double v = atof(json.c_str() + mid + 6);
        if (v > 0.0) out.emplace_back(std::wstring(code.begin(), code.end()), v);
    }
}

DWORD WINAPI RatesProc(void*) {
    std::string body;
    std::vector<std::pair<std::wstring, double>> list;
    if (HttpGet(L"https://api.nbp.pl/api/exchangerates/tables/A?format=json", body, 300000)) ParseRates(body, list);
    AcquireSRWLockExclusive(&g_rates.lock);
    if (!list.empty()) g_rates.list.swap(list);
    ReleaseSRWLockExclusive(&g_rates.lock);
    g_rates.busy = false;
    if (HWND w = g_wnd.load()) PostMessageW(w, WM_APP_RATES, 0, 0);
    return 0;
}

// Zloty for one `code`; 0 if it is not known (yet). Asks for the table when
// there is none, or when it is half a day old.
double RateOf(const std::wstring& code) {
    double rate = code == L"PLN" ? 1.0 : 0.0;
    AcquireSRWLockShared(&g_rates.lock);
    const bool none = g_rates.list.empty();
    for (const auto& r : g_rates.list) if (r.first == code) rate = r.second;
    ReleaseSRWLockShared(&g_rates.lock);
    if (Now() - g_rates.at > (none ? 30.0 : 43200.0) && !g_rates.busy.exchange(true)) {
        g_rates.at = Now();
        StartNetThread(0, RatesProc, g_rates.busy);
    }
    return none ? 0.0 : rate;
}

// --- a kitchen timer, set from the search bar ("timer 10", "minutnik 90 s")
double g_timerEnd = 0.0;                // 0: none is running
int    g_timerSecs = 0;

void TimerText(int secs, WCHAR out[24]) {
    if (secs < 0) secs = 0;
    if (secs >= 3600) _snwprintf(out, 23, L"%d:%02d:%02d", secs / 3600, secs / 60 % 60, secs % 60);
    else              _snwprintf(out, 23, L"%d:%02d", secs / 60, secs % 60);
    out[23] = 0;
}

void StartTimer(int secs) {
    HWND w = g_wnd.load();
    if (!w) return;
    KillTimer(w, 4);
    g_timerEnd = 0.0;
    if (secs <= 0) { Wh_Log(L"timer: stopped"); return; }
    g_timerSecs = secs;
    g_timerEnd = Now() + secs;
    SetTimer(w, 4, (UINT)secs * 1000u, nullptr);
    Wh_Log(L"timer: set for %d s", secs);
}

// Time is up: a sound, and a notification from Windows (it comes from an
// icon put in the notification area for a moment).
void TimerDone(HWND w) {
    KillTimer(w, 4);
    g_timerEnd = 0.0;
    MessageBeep(MB_ICONASTERISK);
    NOTIFYICONDATAW nid{};
    nid.cbSize = sizeof(nid);
    nid.hWnd   = w;
    nid.uID    = 77;
    Shell_NotifyIconW(NIM_DELETE, &nid);
    nid.uFlags = NIF_ICON | NIF_TIP | NIF_INFO;
    nid.hIcon  = ::LoadIconW(nullptr, IDI_INFORMATION);
    wcscpy(nid.szTip, Tr(L"SEVENEDGE - timer", L"SEVENEDGE - minutnik"));
    wcscpy(nid.szInfoTitle, Tr(L"Timer", L"Minutnik"));
    WCHAR len[24] = L"";
    TimerText(g_timerSecs, len);
    if (g_pl) _snwprintf(nid.szInfo, 255, L"Czas minął (%s).", len);
    else      _snwprintf(nid.szInfo, 255, L"Time's up (%s).", len);
    nid.dwInfoFlags = NIIF_INFO;
    Shell_NotifyIconW(NIM_ADD, &nid);
    SetTimer(w, 5, 15000, nullptr);     // the icon goes again
    Wh_Log(L"timer: time is up");
}

void TimerIconGone(HWND w) {
    KillTimer(w, 5);
    NOTIFYICONDATAW nid{};
    nid.cbSize = sizeof(nid);
    nid.hWnd   = w;
    nid.uID    = 77;
    Shell_NotifyIconW(NIM_DELETE, &nid);
}

// -----------------------------------------------------------------------------
// Sums and units, in the search bar
// -----------------------------------------------------------------------------
// "23*17", "15% z 240", "sqrt(2)+1", "10 km na mile", "72 f na c". What was
// typed is worked out only if all of it makes sense as a sum or a conversion;
// the name of a program never does.

struct Sum {
    const wchar_t* p = L"";
    bool ok = true;
    bool worked = false;            // something was calculated, not merely written down
    bool pct = false;               // the term just read was a bare percentage: "+ 15%" is fifteen per cent more
    int  depth = 0;

    void Skip() { while (*p == L' ' || *p == 0x00A0) ++p; }
    double Fail() { ok = false; return 0.0; }

    static wchar_t LocaleChar(LCTYPE what, wchar_t fallback) {
        WCHAR b[8] = {};
        return GetLocaleInfoEx(LOCALE_NAME_USER_DEFAULT, what, b, 8) > 0 && b[0] ? b[0] : fallback;
    }
    // The user's decimal sign (and a dot, always) begins the fraction; their
    // separator between the thousands is passed over where three digits follow.
    double Number() {
        Skip();
        const wchar_t dec = LocaleChar(LOCALE_SDECIMAL, L'.'), sep = LocaleChar(LOCALE_STHOUSAND, 0);
        const auto isDec = [&](wchar_t c) { return c == L'.' || c == dec; };
        if (!iswdigit(*p) && !(isDec(*p) && iswdigit(p[1]))) return Fail();
        double v = 0.0;
        for (;;) {
            while (iswdigit(*p)) v = v * 10.0 + (*p++ - L'0');
            if (sep && !isDec(sep) && *p == sep && iswdigit(p[1]) && iswdigit(p[2]) && iswdigit(p[3]) && !iswdigit(p[4])) {
                ++p;
                continue;
            }
            break;
        }
        if (isDec(*p) && iswdigit(p[1])) {
            ++p;
            double f = 0.1;
            while (iswdigit(*p)) { v += (*p++ - L'0') * f; f *= 0.1; }
        }
        return v;
    }
    double Primary() {
        Skip();
        if (++depth > 48) return Fail();
        double v = 0.0;
        if (*p == L'(') {
            ++p;
            v = Add();
            Skip();
            if (*p != L')') return Fail();
            ++p;
        } else if (iswalpha(*p)) {
            wchar_t word[12] = {};
            int n = 0;
            while (iswalpha(*p) && n < 11) word[n++] = *p++;
            if (iswalpha(*p)) return Fail();
            Skip();
            if (!wcscmp(word, L"pi")) { v = 3.14159265358979323846; worked = true; }
            else if (*p != L'(') return Fail();
            else {
                ++p;
                const double a = Add();
                Skip();
                if (*p != L')') return Fail();
                ++p;
                const double rad = a * 3.14159265358979323846 / 180.0;      // angles in degrees
                if      (!wcscmp(word, L"sqrt") || !wcscmp(word, L"pierw")) { if (a < 0) return Fail(); v = std::sqrt(a); }
                else if (!wcscmp(word, L"sin"))   v = std::sin(rad);
                else if (!wcscmp(word, L"cos"))   v = std::cos(rad);
                else if (!wcscmp(word, L"tan") || !wcscmp(word, L"tg")) v = std::tan(rad);
                else if (!wcscmp(word, L"ln"))    { if (a <= 0) return Fail(); v = std::log(a); }
                else if (!wcscmp(word, L"log"))   { if (a <= 0) return Fail(); v = std::log10(a); }
                else if (!wcscmp(word, L"abs"))   v = std::fabs(a);
                else if (!wcscmp(word, L"round")) v = std::round(a);
                else return Fail();
                worked = true;
            }
        } else {
            v = Number();
        }
        Skip();
        pct = false;
        if (*p == L'%') { ++p; v /= 100.0; worked = true; pct = true; }
        --depth;
        return v;
    }
    double Power() {
        const double base = Primary();
        Skip();
        if (ok && *p == L'^') { ++p; worked = true; return std::pow(base, Signed()); }
        return base;
    }
    double Signed() {
        Skip();
        if (++depth > 48) return Fail();
        double v;
        if (*p == L'-' || *p == 0x2212) { ++p; v = -Signed(); }
        else if (*p == L'+')            { ++p; v = Signed(); }
        else v = Power();
        --depth;
        return v;
    }
    double Mul() {
        double v = Signed();
        for (;;) {
            Skip();
            if (!ok) return 0.0;
            if (*p == L'*' || *p == 0x00D7) { ++p; v *= Signed(); worked = true; pct = false; }
            else if (*p == L'/' || *p == 0x00F7 || *p == L':') {
                ++p;
                const double d = Signed();
                if (d == 0.0) return Fail();
                v /= d;
                worked = true;
                pct = false;
            } else return v;
        }
    }
    double Add() {
        double v = Mul();
        for (;;) {
            Skip();
            if (!ok) return 0.0;
            if (*p == L'+')                      { ++p; const double r = Mul(); v += pct ? v * r : r; worked = true; }
            else if (*p == L'-' || *p == 0x2212) { ++p; const double r = Mul(); v -= pct ? v * r : r; worked = true; }
            else return v;
        }
    }
};

// A number as the user's regional settings write it: their decimal sign and,
// if `grouped`, their separator between the thousands. `t` is like "1234.5".
std::wstring LocalNumber(const std::wstring& t, bool grouped) {
    WCHAR dec[8] = L".", sep[8] = L",";
    if (GetLocaleInfoEx(LOCALE_NAME_USER_DEFAULT, LOCALE_SDECIMAL, dec, 8) <= 0 || !dec[0]) wcscpy(dec, L".");
    if (GetLocaleInfoEx(LOCALE_NAME_USER_DEFAULT, LOCALE_STHOUSAND, sep, 8) <= 0) sep[0] = 0;
    const size_t dot = t.find(L'.');
    std::wstring whole = dot == std::wstring::npos ? t : t.substr(0, dot);
    const std::wstring rest = dot == std::wstring::npos ? std::wstring() : t.substr(dot + 1);
    if (grouped && sep[0] && whole.find_first_of(L"eE") == std::wstring::npos) {
        const size_t start = !whole.empty() && whole[0] == L'-' ? 1 : 0;
        for (size_t i = whole.size(); i > start + 3; ) { i -= 3; whole.insert(i, sep); }
    }
    return dot == std::wstring::npos ? whole : whole + dec + rest;
}

// Ten significant digits.
std::wstring Figure(double v, bool grouped) {
    if (std::fabs(v) < 1e-12) v = 0.0;
    WCHAR b[64] = L"";
    _snwprintf(b, 63, L"%.10g", v);
    return LocalNumber(b, grouped);
}

struct Unit { const wchar_t* names; int dim; double k, add; const wchar_t* shown; const wchar_t* other; };
// k and add bring a value to the base unit of its kind: base = value * k + add.
constexpr Unit kUnits[] = {
    { L"mm",                            1, 0.001,       0, L"mm",   L"cal" },
    { L"cm",                            1, 0.01,        0, L"cm",   L"cal" },
    { L"m meter meters metre metres metr metry metrow",           1, 1.0,         0, L"m",    L"ft" },
    { L"km",                            1, 1000.0,      0, L"km",   L"mi" },
    { L"in inch inches cal cale cali \"",      1, 0.0254,      0, L"cali", L"cm" },
    { L"ft foot feet stopa stopy stop '",         1, 0.3048,      0, L"ft",   L"m" },
    { L"yd yard yards jard jardy jardow",          1, 0.9144,      0, L"yd",   L"m" },
    { L"mi mile miles mila mil",              1, 1609.344,    0, L"mil",  L"km" },
    { L"mg",                            2, 1e-6,        0, L"mg",   L"g" },
    { L"g gram grams gramy gramow",           2, 0.001,       0, L"g",    L"oz" },
    { L"dag deko",                      2, 0.01,        0, L"dag",  L"g" },
    { L"kg kilo",                       2, 1.0,         0, L"kg",   L"lb" },
    { L"t ton tons tonne tonnes tona tony",               2, 1000.0,      0, L"t",    L"kg" },
    { L"lb lbs pound pounds funt funty funtow",      2, 0.45359237,  0, L"lb",   L"kg" },
    { L"oz ounce ounces uncja uncje uncji",          2, 0.028349523125, 0, L"oz", L"g" },
    { L"ml",                            3, 0.001,       0, L"ml",   L"l" },
    { L"l liter liters litre litres litr litry litrow",           3, 1.0,         0, L"l",    L"gal" },
    { L"gal gallon gallons galon galony galonow",      3, 3.785411784, 0, L"gal",  L"l" },
    { L"c °c celsius celsjusza",           4, 1.0,         273.15, L"°C", L"f" },
    { L"f °f fahrenheit fahrenheita",         4, 5.0 / 9.0,   255.3722222222222, L"°F", L"c" },
    { L"k kelvin kelwin kelwinow",             4, 1.0,         0, L"K",    L"c" },
    { L"b byte bytes bajt bajty bajtow",           5, 1.0,         0, L"B",    L"kb" },
    { L"kb",                            5, 1024.0,      0, L"KB",   L"mb" },
    { L"mb",                            5, 1048576.0,   0, L"MB",   L"gb" },
    { L"gb",                            5, 1073741824.0, 0, L"GB",  L"mb" },
    { L"tb",                            5, 1099511627776.0, 0, L"TB", L"gb" },
    { L"s sec second seconds sek sekund sekundy",          6, 1.0,         0, L"s",    L"min" },
    { L"min minute minutes minut minuty",              6, 60.0,        0, L"min",  L"h" },
    { L"h hour hours godz godzin godziny",         6, 3600.0,      0, L"h",    L"min" },
    { L"d day days dni dzien doba doby",         6, 86400.0,     0, L"dni",  L"h" },
    { L"km/h kmh",                      7, 1.0 / 3.6,   0, L"km/h", L"mph" },
    { L"mph",                           7, 0.44704,     0, L"mph",  L"km/h" },
    { L"m/s",                           7, 1.0,         0, L"m/s",  L"km/h" },
};

const Unit* FindUnit(const std::wstring& word) {
    if (word.empty()) return nullptr;
    for (const Unit& u : kUnits) {
        for (const wchar_t* n = u.names; *n; ) {
            const wchar_t* e = n;
            while (*e && *e != L' ') ++e;
            if ((size_t)(e - n) == word.size() && !wcsncmp(n, word.c_str(), word.size())) return &u;
            n = *e ? e + 1 : e;
        }
    }
    return nullptr;
}

// The unit as written in an answer: a few are written with a Polish word.
const wchar_t* UnitLabel(const Unit* u) {
    if (g_pl) return u->shown;
    if (!wcscmp(u->shown, L"cali")) return L"in";
    if (!wcscmp(u->shown, L"mil")) return L"mi";
    if (!wcscmp(u->shown, L"dni")) return L"d";
    return u->shown;
}

// 0: nothing to answer. 1: an answer, certainly meant. 2: a guess (a number
// and a unit, with no word of what to turn it into) - shown after the apps.
// `shown` is the row's text, `copy` what Enter puts on the clipboard.
int AnswerUnits(const std::wstring& typed, std::wstring& shown, std::wstring& copy) {
    if (typed.size() < 2 || typed.size() > 80) return 0;
    std::wstring q = Fold(typed);
    while (!q.empty() && q.back() == L' ') q.pop_back();
    while (!q.empty() && q.back() == L'=') q.pop_back();
    if (q.find_first_of(L"0123456789") == std::wstring::npos && q.find(L"pi") == std::wstring::npos) return 0;

    // A sum.
    {
        std::wstring e = q;
        for (size_t at; (at = e.find(L"% z ")) != std::wstring::npos; ) e.replace(at, 4, L"% * ");
        for (size_t at; (at = e.find(L"% of ")) != std::wstring::npos; ) e.replace(at, 5, L"% * ");
        Sum sum;
        sum.p = e.c_str();
        const double v = sum.Add();
        sum.Skip();
        if (sum.ok && sum.worked && *sum.p == 0 && std::isfinite(v)) {
            shown = L"= " + Figure(v, true);
            copy  = Figure(v, false);
            return 1;
        }
    }
    // A conversion: a number, a unit, and perhaps what to turn it into.
    Sum num;
    num.p = q.c_str();
    num.Skip();
    bool minus = false;
    if (*num.p == L'-') { minus = true; ++num.p; }
    double v = num.Number();
    if (!num.ok) return 0;
    if (minus) v = -v;
    num.Skip();
    const auto word = [&]() {
        std::wstring w;
        while (*num.p && *num.p != L' ') w += *num.p++;
        num.Skip();
        return w;
    };
    const Unit* from = FindUnit(word());
    if (!from) return 0;
    std::wstring next = word();
    const bool said = !next.empty();
    if (next == L"na" || next == L"w" || next == L"to" || next == L"in" || next == L"do" || next == L"ile" || next == L"->")
        next = word();
    if (*num.p) return 0;                           // more was typed than a conversion has
    const Unit* to = FindUnit(said ? next : std::wstring(from->other));
    if (!to || to == from || to->dim != from->dim) return 0;
    const double out = (v * from->k + from->add - to->add) / to->k;
    if (!std::isfinite(out)) return 0;
    WCHAR b[32] = L"";
    _snwprintf(b, 31, L"%.5g", out);
    const double rounded = _wtof(b);
    shown = L"= " + Figure(rounded, true) + L" " + UnitLabel(to);
    copy  = Figure(rounded, false);
    return said ? 1 : 2;
}

// Two decimals, written as the user's regional settings write numbers.
std::wstring MoneyFigure(double v, bool grouped) {
    WCHAR b[64] = L"";
    _snwprintf(b, 63, L"%.2f", v);
    return LocalNumber(b, grouped);
}

// The currency a word names: its three-letter code, or nothing.
std::wstring CurrencyOf(const std::wstring& word) {
    static const struct { const wchar_t* names; const wchar_t* code; } kNames[] = {
        { L"zl pln zloty zlote zlotych zlotowek", L"PLN" }, { L"eur euro €", L"EUR" },
        { L"usd dollar dollars dolar dolary dolarow $", L"USD" },           { L"gbp", L"GBP" },
        { L"chf franc francs frank franki frankow", L"CHF" },             { L"czk korona korony koron", L"CZK" },
    };
    for (const auto& n : kNames) {
        for (const wchar_t* p = n.names; *p; ) {
            const wchar_t* e = p;
            while (*e && *e != L' ') ++e;
            if ((size_t)(e - p) == word.size() && !wcsncmp(p, word.c_str(), word.size())) return n.code;
            p = *e ? e + 1 : e;
        }
    }
    if (word.size() != 3) return L"";
    std::wstring code = word;
    for (auto& ch : code) { if (ch < L'a' || ch > L'z') return L""; ch = (wchar_t)(ch - L'a' + L'A'); }
    // Only the currencies of the bank's table: "3 kot" is not a sum of money, and asks nothing of the internet.
    static const wchar_t kCodes[] = L" THB USD AUD HKD CAD NZD SGD EUR HUF CHF GBP UAH JPY CZK DKK ISK NOK SEK RON BGN TRY ILS CLP PHP MXN ZAR BRL MYR IDR INR KRW CNY XDR PLN ";
    return wcsstr(kCodes, (L" " + code + L" ").c_str()) ? code : L"";
}

// The user's own currency, as their regional settings have it - if the
// bank's table has it; zloty otherwise.
std::wstring HomeCurrency() {
    WCHAR b[9] = {};
    if (GetLocaleInfoEx(LOCALE_NAME_USER_DEFAULT, LOCALE_SINTLSYMBOL, b, 9) > 0 && wcslen(b) == 3) {
        std::wstring code = b;
        for (auto& ch : code) ch = (wchar_t)towlower(ch);
        const std::wstring known = CurrencyOf(code);
        if (!known.empty()) return known;
    }
    return L"PLN";
}

// "100 eur", "250 usd to pln", "1500 zl w euro" - at the National Bank of Poland's average rate.
int Money(const std::wstring& q, std::wstring& shown, std::wstring& copy) {
    Sum num;
    num.p = q.c_str();
    const double v = num.Number();
    if (!num.ok) return 0;
    num.Skip();
    const auto word = [&]() {
        std::wstring w;
        while (*num.p && *num.p != L' ') w += *num.p++;
        num.Skip();
        return w;
    };
    const std::wstring from = CurrencyOf(word());
    if (from.empty()) return 0;
    std::wstring next = word();
    const bool said = !next.empty();
    if (next == L"na" || next == L"w" || next == L"to" || next == L"in" || next == L"do" || next == L"ile") next = word();
    if (*num.p) return 0;
    // With nothing said: into the user's own currency, and that one into euro.
    const std::wstring home = HomeCurrency();
    const std::wstring to = said ? CurrencyOf(next) : std::wstring(from == home ? (home == L"EUR" ? L"USD" : L"EUR") : home);
    if (to.empty() || to == from) return 0;
    const double a = RateOf(from), b = RateOf(to);
    if (a <= 0.0 || b <= 0.0) return 0;           // not known, or the table is still on its way
    const double out = v * a / b;
    const std::wstring unit = to == L"PLN" && g_pl ? L"zł" : to;
    shown = L"= " + MoneyFigure(out, true) + L" " + unit + L"   ·   " + Tr(L"NBP rate", L"kurs NBP");
    copy  = MoneyFigure(out, false);
    return said ? 1 : 2;
}

// A timer, or a program to be ended: rows that do something when Enter is
// pressed. What, is in `action` - "timer:600", "kill:chrome.exe".
int Instant(const std::wstring& q, std::wstring& shown, std::wstring& action) {
    const auto after = [&](const wchar_t* word) -> const wchar_t* {
        const size_t n = wcslen(word);
        if (q.compare(0, n, word) != 0 || (q.size() > n && q[n] != L' ')) return nullptr;
        const wchar_t* p = q.c_str() + n;
        while (*p == L' ') ++p;
        return p;
    };
    const wchar_t* rest = after(L"timer");
    if (!rest) rest = after(L"minutnik");
    if (rest) {
        const bool running = g_timerEnd > Now();
        if (!*rest || !wcscmp(rest, L"stop") || !wcscmp(rest, L"0")) {
            if (!running) return 0;
            WCHAR left[24] = L"";
            TimerText((int)(g_timerEnd - Now() + 0.5), left);
            shown  = g_pl ? std::wstring(L"Minutnik: zostało ") + left + L" - zatrzymać?"
                          : std::wstring(L"Timer: ") + left + L" left - stop it?";
            action = L"timer:0";
            return 1;
        }
        Sum num;
        num.p = rest;
        double v = num.Number();
        if (!num.ok) return 0;
        num.Skip();
        const std::wstring unit = num.p;
        if (unit.empty() || unit == L"m" || unit == L"min" || unit == L"minute" || unit == L"minutes" ||
            unit == L"minut" || unit == L"minuty") v *= 60.0;
        else if (unit == L"h" || unit == L"hour" || unit == L"hours" || unit == L"godz" || unit == L"godzin" ||
                 unit == L"godziny") v *= 3600.0;
        else if (unit != L"s" && unit != L"sec" && unit != L"second" && unit != L"seconds" && unit != L"sek" &&
                 unit != L"sekund") return 0;
        if (v < 1.0 || v > 86400.0) return 0;
        WCHAR len[24] = L"";
        TimerText((int)(v + 0.5), len);
        shown = g_pl ? std::wstring(L"Minutnik na ") + len + (running ? L" (zastąpi obecny)" : L"")
                     : std::wstring(L"Timer for ") + len + (running ? L" (replaces the running one)" : L"");
        WCHAR act[32] = L"";
        _snwprintf(act, 31, L"timer:%d", (int)(v + 0.5));
        action = act;
        return 1;
    }
    rest = after(L"zabij");
    if (!rest) rest = after(L"kill");
    if (rest && wcslen(rest) >= 2 && !wcschr(rest, L' ')) {
        std::wstring name;
        int count = 0;
        HANDLE snap = CreateToolhelp32Snapshot(TH32CS_SNAPPROCESS, 0);
        if (snap == INVALID_HANDLE_VALUE) return 0;
        PROCESSENTRY32W pe{};
        pe.dwSize = sizeof(pe);
        const size_t n = wcslen(rest);
        for (BOOL ok = Process32FirstW(snap, &pe); ok; ok = Process32NextW(snap, &pe)) {
            if (name.empty() ? _wcsnicmp(pe.szExeFile, rest, n) != 0 : _wcsicmp(pe.szExeFile, name.c_str()) != 0) continue;
            if (name.empty()) name = pe.szExeFile;
            ++count;
        }
        CloseHandle(snap);
        static const wchar_t* const kNever[] = { L"explorer.exe", L"dwm.exe", L"csrss.exe", L"winlogon.exe", L"lsass.exe",
                                                 L"services.exe", L"smss.exe", L"wininit.exe", L"svchost.exe" };
        for (const wchar_t* no : kNever) if (!_wcsicmp(name.c_str(), no)) return 0;
        if (!count) return 0;
        WCHAR text[160] = L"";
        if (g_pl) _snwprintf(text, 159, L"Zakończ %s%s", name.c_str(), count > 1 ? L" (wszystkie)" : L"");
        else      _snwprintf(text, 159, L"End %s%s", name.c_str(), count > 1 ? L" (all of them)" : L"");
        shown  = text;
        action = L"kill:" + name;
        return 1;
    }
    return 0;
}

void KillAll(const std::wstring& exe) {
    HANDLE snap = CreateToolhelp32Snapshot(TH32CS_SNAPPROCESS, 0);
    if (snap == INVALID_HANDLE_VALUE) return;
    PROCESSENTRY32W pe{};
    pe.dwSize = sizeof(pe);
    int ended = 0;
    for (BOOL ok = Process32FirstW(snap, &pe); ok; ok = Process32NextW(snap, &pe)) {
        if (_wcsicmp(pe.szExeFile, exe.c_str()) || pe.th32ProcessID == GetCurrentProcessId()) continue;
        if (HANDLE p = OpenProcess(PROCESS_TERMINATE, FALSE, pe.th32ProcessID)) {
            if (TerminateProcess(p, 1)) ++ended;
            CloseHandle(p);
        }
    }
    CloseHandle(snap);
    Wh_Log(L"search: ended %d of %s", ended, exe.c_str());
}

// Everything the search bar can answer by itself. As AnswerUnits; `copy` is
// what Enter puts on the clipboard, or - with "timer:" or "kill:" in front -
// what it does.
int Answer(const std::wstring& typed, std::wstring& shown, std::wstring& copy) {
    if (g_cfg.calc) {
        if (const int r = AnswerUnits(typed, shown, copy)) return r;
        if (typed.size() >= 3 && typed.size() <= 60 && g_cfg.calcMoney) {
            std::wstring q = Fold(typed);
            while (!q.empty() && q.back() == L' ') q.pop_back();
            if (const int r = Money(q, shown, copy)) return r;
        }
    }
    if (g_cfg.searchCommands && typed.size() >= 5 && typed.size() <= 60) {
        std::wstring q = Fold(typed);
        while (!q.empty() && q.back() == L' ') q.pop_back();
        if (const int r = Instant(q, shown, copy)) return r;
    }
    return 0;
}

void Refilter() {
    g_confirm = -1;
    const std::wstring q = Fold(g_query);
    std::vector<std::pair<int, int>> ranked;        // rank, index
    for (int i = 0; i < (int)g_apps.size(); ++i) {
        // Settings pages are for search to find; the web is added at the end.
        const int kind = g_apps[i].kind;
        if ((kind >= 2 && kind <= 4) || (kind != 0 && !L.spot)) continue;
        if (kind == 6 && q.size() < 3) continue;        // files: from the third letter, and after everything else
        const int r = Rank(g_apps[i], q);
        if (r >= 0) ranked.emplace_back(kind == 6 ? r + 10 : r, i);
    }
    g_view.clear();
    g_split = 0;
    if (L.spot && q.empty()) {
        // Search starts empty: a bar waiting for the first letter.
    } else if (q.empty()) {
        // Favourites first - used, pinned to the taskbar, on the desktop, or a
        // system staple - most used at the front; three rows of them at most.
        // Then everything else, in alphabetical order (as g_apps already is).
        std::vector<int> fav;
        for (const auto& r : ranked)
            if (g_apps[r.second].uses > 0 || g_apps[r.second].tier > 0) fav.push_back(r.second);
        std::stable_sort(fav.begin(), fav.end(), [](int a, int b) {
            if (g_apps[a].uses != g_apps[b].uses) return g_apps[a].uses > g_apps[b].uses;
            return g_apps[a].tier > g_apps[b].tier;
        });
        const size_t most = (size_t)std::max(1, L.cols) * 3;
        if (fav.size() > most) fav.resize(most);
        std::vector<char> taken(g_apps.size(), 0);
        for (int i : fav) { taken[i] = 1; g_view.push_back(i); }
        g_split = (int)fav.size();
        for (const auto& r : ranked) if (!taken[r.second]) g_view.push_back(r.second);
    } else {
        // g_apps is in alphabetical order, and the sort is stable.
        std::stable_sort(ranked.begin(), ranked.end(), [](const auto& a, const auto& b) {
            if (a.first != b.first) return a.first < b.first;
            const App& x = g_apps[a.second];
            const App& y = g_apps[b.second];
            if (x.uses != y.uses) return x.uses > y.uses;
            return x.tier > y.tier;
        });
        const bool web = L.spot && g_web >= 0 && g_web < (int)g_apps.size() && g_apps[g_web].kind == 2;
        std::wstring command;
        const bool haveRun = L.spot && g_run >= 0 && g_run < (int)g_apps.size() && g_apps[g_run].kind == 3;
        // Opened as the Run box: what was typed is the first thing offered,
        // whatever it is - Enter runs it, as it would there.
        const bool runFirst = haveRun && g_runMode;
        const bool run = haveRun && !runFirst && Runnable(g_query, command);
        // A sum or a conversion: its answer first. A mere guess at one - "3 d"
        // could be three days, or the start of a name - only after the apps.
        std::wstring shown, copy;
        const int calc = L.spot && !g_runMode && g_calc >= 0 && g_calc < (int)g_apps.size() &&
                         g_apps[g_calc].kind == 4 ? Answer(g_query, shown, copy) : 0;
        if (calc) {
            g_apps[g_calc].name   = shown;
            g_apps[g_calc].target = copy;
        }
        const bool calcFirst = calc == 1 || (calc == 2 && ranked.empty());
        if (calcFirst) g_view.push_back(g_calc);
        if (runFirst) {
            g_apps[g_run].name   = std::wstring(Tr(L"Run: ", L"Uruchom: ")) + g_query;
            g_apps[g_run].target = g_query;
            g_view.push_back(g_run);
        }
        const int most = L.maxRows - (web ? 1 : 0) - (run ? 1 : 0) - (calc && !calcFirst ? 1 : 0);
        for (const auto& r : ranked) {
            if (L.spot && (int)g_view.size() >= most) break;
            g_view.push_back(r.second);
        }
        if (calc && !calcFirst) g_view.push_back(g_calc);
        if (run) {
            g_apps[g_run].name   = std::wstring(Tr(L"Run: ", L"Uruchom: ")) + g_query;
            g_apps[g_run].target = command;
            g_view.push_back(g_run);
        }
        if (web) {
            g_apps[g_web].name = std::wstring(Tr(L"Search the web: ", L"Szukaj w internecie: ")) + g_query;
            g_view.push_back(g_web);
        }
    }
    g_sel = 0;
    g_scroll = 0.0f;
    g_hover = -1;
    BuildRows();
}

// -----------------------------------------------------------------------------
// Layout
// -----------------------------------------------------------------------------

void ComputeLayout() {
    POINT cur{};
    GetCursorPos(&cur);
    HMONITOR mon = MonitorFromPoint(cur, MONITOR_DEFAULTTOPRIMARY);
    MONITORINFO mi{}; mi.cbSize = sizeof(mi);
    GetMonitorInfoW(mon, &mi);
    UINT dx = 96, dy = 96;
    GetDpiForMonitor(mon, MDT_EFFECTIVE_DPI, &dx, &dy);
    const float s = dx / 96.0f;
    const RECT& wa = mi.rcWork;
    const float waW = (float)(wa.right - wa.left), waH = (float)(wa.bottom - wa.top);

    L = Layout{};
    L.s = s;
    if (g_search) {
        // Search is its own thing: a bar in the upper middle of the screen,
        // the way Spotlight is, with what it finds unfolding underneath.
        L.spot    = true;
        L.maxRows = 7;
        L.rowH    = 50.0f * s;
        const float w   = std::round(std::min(700.0f * s, waW - 80.0f * s));
        const float bar = std::round(64.0f * s);
        const float all = bar + 4.0f * s + L.maxRows * L.rowH + 8.0f * s;
        L.margin = std::round(44.0f * s);
        L.radius = 18.0f * s;
        L.winW = (int)(w + 2 * L.margin);
        L.winH = (int)(std::round(all) + 2 * L.margin);
        L.winX = wa.left + (int)((waW - L.winW) / 2);
        L.winY = wa.top + (int)(waH * 0.22f) - (int)L.margin;
        L.glass  = D2D1::RectF(L.margin, L.margin, L.margin + w, L.margin + std::round(all));
        L.panel  = D2D1::RectF(L.margin, L.margin, L.margin + w, L.margin + bar);
        L.search = L.panel;
        L.origin = D2D1::Point2F(L.margin + w / 2, L.margin + bar / 2);
        L.slide  = -1.0f;
        L.icon   = 30.0f * s;
        L.cols   = 1;
        L.rows   = L.maxRows;
        L.cellH  = L.rowH;
        L.cellW  = w - 16.0f * s;
        L.gridL  = L.panel.left + 8.0f * s;
        L.gridT  = L.panel.top + bar + 4.0f * s;
        L.gridH  = L.maxRows * L.rowH;
        return;                         // no footer: its buttons stay empty and are never hit
    }
    float pw, ph;
    if (g_cfg.fullscreen) {
        pw = waW; ph = waH;
        L.margin = 0; L.radius = 0;
    } else {
        const bool centred = g_cfg.position == 2;
        pw = std::min((centred ? 780.0f : 690.0f) * s, waW - 40.0f * s);
        ph = std::min((centred ? 640.0f : 740.0f) * s, waH - 40.0f * s);
        L.margin = std::round(44.0f * s);
        L.radius = 18.0f * s;
    }
    pw = std::round(pw); ph = std::round(ph);
    L.winW = (int)(pw + 2 * L.margin);
    L.winH = (int)(ph + 2 * L.margin);
    L.panel = D2D1::RectF(L.margin, L.margin, L.margin + pw, L.margin + ph);

    // Centred by default; otherwise against the taskbar, by the Start button.
    float px = wa.left + (waW - pw) / 2, py = wa.top + (waH - ph) * (g_cfg.fullscreen ? 0.5f : 0.42f);
    L.origin = D2D1::Point2F((L.panel.left + L.panel.right) / 2, (L.panel.top + L.panel.bottom) / 2);
    L.slide = 1.0f;
    if (!g_cfg.fullscreen && g_cfg.position != 2) {
        const RECT& mr = mi.rcMonitor;
        const float gap = 12.0f * s;
        const bool barTop = wa.top > mr.top, barLeft = wa.left > mr.left, barRight = wa.right < mr.right;
        RECT sb{};
        HWND tray  = FindWindowW(L"Shell_TrayWnd", nullptr);
        HWND start = tray ? FindWindowExW(tray, nullptr, L"Start", nullptr) : nullptr;
        const bool haveStart = start && GetWindowRect(start, &sb) &&
                               MonitorFromRect(&sb, MONITOR_DEFAULTTONULL) == mon;
        const bool middle = g_cfg.position == 1;
        if (barLeft || barRight) {
            const bool nearTop = !haveStart || (sb.top + sb.bottom) / 2 < (mr.top + mr.bottom) / 2;
            px = barLeft ? wa.left + gap : wa.right - pw - gap;
            py = middle ? wa.top + (waH - ph) / 2 : nearTop ? wa.top + gap : wa.bottom - ph - gap;
            L.origin = D2D1::Point2F(barLeft ? L.panel.left : L.panel.right,
                                     middle ? L.origin.y : nearTop ? L.panel.top + 40.0f * s : L.panel.bottom - 40.0f * s);
            L.slide = 0.0f;
        } else {
            const bool nearLeft = !haveStart || (sb.left + sb.right) / 2 < (mr.left + mr.right) / 2;
            py = barTop ? wa.top + gap : wa.bottom - ph - gap;
            px = middle ? wa.left + (waW - pw) / 2 : nearLeft ? wa.left + gap : wa.right - pw - gap;
            L.origin = D2D1::Point2F(middle ? L.origin.x : nearLeft ? L.panel.left + 40.0f * s : L.panel.right - 40.0f * s,
                                     barTop ? L.panel.top : L.panel.bottom);
            L.slide = barTop ? -1.0f : 1.0f;
        }
    }
    L.winX = (int)std::round(px) - (int)L.margin;
    L.winY = (int)std::round(py) - (int)L.margin;
    L.glass = L.panel;

    const float pad = (g_cfg.fullscreen ? 64.0f : 26.0f) * s;
    const float sw  = g_cfg.fullscreen ? std::min(560.0f * s, pw - 2 * pad) : pw - 2 * pad;
    const float sx  = L.panel.left + (pw - sw) / 2;
    const float sy  = L.panel.top + (g_cfg.fullscreen ? 56.0f : 22.0f) * s;
    L.search = D2D1::RectF(sx, sy, sx + sw, sy + 44.0f * s);

    const float footer = 60.0f * s;
    L.icon  = (float)g_cfg.iconSize * s;
    L.cellH = L.icon + 62.0f * s;
    L.capH  = 30.0f * s;
    L.gridT = L.search.bottom + 14.0f * s;
    const float gridW = pw - 2 * pad;
    L.gridH = L.panel.bottom - footer - L.gridT;
    L.cols  = std::max(3, (int)(gridW / (L.icon + 72.0f * s)));
    L.rows  = std::max(1, (int)(L.gridH / L.cellH));
    L.cellW = gridW / L.cols;
    L.gridL = L.panel.left + pad;

    // Footer: places on the left, power on the right, a name between them.
    const float b = 36.0f * s, by = L.panel.bottom - footer + (footer - b) / 2 - 2.0f * s;
    for (int i = 0; i < 4; ++i) {
        const float x = L.panel.right - pad - (4 - i) * (b + 6.0f * s) + 6.0f * s;
        L.power[i] = D2D1::RectF(x, by, x + b, by + b);
    }
    for (int i = 0; i < 6; ++i) {
        const float x = L.panel.left + pad - 4.0f * s + i * (b + 6.0f * s);
        L.place[i] = D2D1::RectF(x, by, x + b, by + b);
    }
    L.hint = D2D1::RectF(L.place[5].right + 10.0f * s, by, L.power[0].left - 10.0f * s, by + b);
}

float MaxScroll() {
    return std::max(0.0f, g_contentH - L.gridH);
}

int RowOf(int viewIndex) {
    for (int r = 0; r < (int)g_rows.size(); ++r)
        if (g_rows[r].kind == 0 && viewIndex >= g_rows[r].first && viewIndex < g_rows[r].first + g_rows[r].count)
            return r;
    return -1;
}

void KeepSelectionVisible() {
    if (g_view.empty()) { g_sel = 0; g_scroll = 0.0f; return; }
    g_sel = std::clamp(g_sel, 0, (int)g_view.size() - 1);
    if (const int r = RowOf(g_sel); r >= 0) {
        // A caption just above comes along, so the first row never loses its heading.
        float top = g_rows[r].y;
        if (r > 0 && g_rows[r - 1].kind != 0) top = g_rows[r - 1].y;
        if (top < g_scroll) g_scroll = top;
        if (g_rows[r].y + g_rows[r].h > g_scroll + L.gridH) g_scroll = g_rows[r].y + g_rows[r].h - L.gridH;
    }
    g_scroll = std::clamp(g_scroll, 0.0f, MaxScroll());
}

// One row up or down, keeping the column where the row is long enough.
int MoveVertically(int sel, int dir) {
    const int r = RowOf(sel);
    if (r < 0) return sel;
    const int col = sel - g_rows[r].first;
    for (int k = r + dir; k >= 0 && k < (int)g_rows.size(); k += dir)
        if (g_rows[k].kind == 0) return g_rows[k].first + std::min(col, g_rows[k].count - 1);
    return sel;
}

bool In(const D2D1_RECT_F& r, float x, float y) {
    return x >= r.left && x < r.right && y >= r.top && y < r.bottom;
}

// Which app (index into g_view) is at this point of the window, or -1.
int HitApp(float x, float y) {
    if (x < L.gridL || y < L.gridT || y >= L.gridT + L.gridH) return -1;
    if (L.spot && (y >= L.panel.bottom || x >= L.gridL + L.cellW)) return -1;
    const float yy = y - L.gridT + g_scroll;
    for (const Row& row : g_rows) {
        if (row.kind != 0 || yy < row.y || yy >= row.y + row.h) continue;
        const int c = (int)((x - L.gridL) / L.cellW);
        return c >= 0 && c < row.count ? row.first + c : -1;
    }
    return -1;
}

int HitPower(float x, float y) {
    for (int i = 0; i < 4; ++i) if (In(L.power[i], x, y)) return i;
    return -1;
}

int HitPlace(float x, float y) {
    for (int i = 0; i < 6; ++i) if (In(L.place[i], x, y)) return i;
    return -1;
}

// -----------------------------------------------------------------------------
// Drawing
// -----------------------------------------------------------------------------

bool EnsureSurface() {
    if (g_surf.dc && g_surf.w == L.winW && g_surf.h == L.winH) return true;
    g_surf.Free();
    BITMAPINFO bi{};
    bi.bmiHeader.biSize        = sizeof(bi.bmiHeader);
    bi.bmiHeader.biWidth       = L.winW;
    bi.bmiHeader.biHeight      = -L.winH;
    bi.bmiHeader.biPlanes      = 1;
    bi.bmiHeader.biBitCount    = 32;
    bi.bmiHeader.biCompression = BI_RGB;
    HDC screen = GetDC(nullptr);
    g_surf.dc  = CreateCompatibleDC(screen);
    g_surf.bmp = CreateDIBSection(screen, &bi, DIB_RGB_COLORS, &g_surf.bits, nullptr, 0);
    ReleaseDC(nullptr, screen);
    if (!g_surf.dc || !g_surf.bmp) { g_surf.Free(); return false; }
    g_surf.old = SelectObject(g_surf.dc, g_surf.bmp);
    g_surf.w = L.winW;
    g_surf.h = L.winH;
    return true;
}

void DropDeviceResources() {
    for (auto& a : g_apps) if (a.bmp) { a.bmp->Release(); a.bmp = nullptr; }
    g_back.reset();
    g_brush.reset();
    g_rt.reset();
}

bool EnsureTarget() {
    if (g_rt) return true;
    if (!g_d2d) return false;
    const D2D1_RENDER_TARGET_PROPERTIES props = D2D1::RenderTargetProperties(
        D2D1_RENDER_TARGET_TYPE_DEFAULT,
        D2D1::PixelFormat(DXGI_FORMAT_B8G8R8A8_UNORM, D2D1_ALPHA_MODE_PREMULTIPLIED), 96.0f, 96.0f);
    if (FAILED(g_d2d->CreateDCRenderTarget(&props, &g_rt))) return false;
    g_rt->SetTextAntialiasMode(D2D1_TEXT_ANTIALIAS_MODE_GRAYSCALE);
    if (FAILED(g_rt->CreateSolidColorBrush(D2D1::ColorF(0, 0), &g_brush))) { g_rt.reset(); return false; }
    return true;
}

void MakeFormat(Com<IDWriteTextFormat>& f, PCWSTR family, float px, DWRITE_FONT_WEIGHT weight,
                DWRITE_TEXT_ALIGNMENT align, bool wrap) {
    f.reset();
    if (FAILED(g_dw->CreateTextFormat(family, nullptr, weight, DWRITE_FONT_STYLE_NORMAL,
                                      DWRITE_FONT_STRETCH_NORMAL, px, L"", &f)) || !f.p)
        return;
    f->SetTextAlignment(align);
    f->SetParagraphAlignment(wrap ? DWRITE_PARAGRAPH_ALIGNMENT_NEAR : DWRITE_PARAGRAPH_ALIGNMENT_CENTER);
    f->SetWordWrapping(wrap ? DWRITE_WORD_WRAPPING_WRAP : DWRITE_WORD_WRAPPING_NO_WRAP);
    DWRITE_TRIMMING trim{ DWRITE_TRIMMING_GRANULARITY_CHARACTER, 0, 0 };
    Com<IDWriteInlineObject> dots;
    if (SUCCEEDED(g_dw->CreateEllipsisTrimmingSign(f, &dots))) f->SetTrimming(&trim, dots);
}

void EnsureFormats() {
    if (g_fSearch && g_formatScale == L.s) return;
    g_formatScale = L.s;
    MakeFormat(g_fSearch, L"Segoe UI", 17.0f * L.s, DWRITE_FONT_WEIGHT_NORMAL, DWRITE_TEXT_ALIGNMENT_LEADING, false);
    MakeFormat(g_fLabel,  L"Segoe UI", 12.5f * L.s, DWRITE_FONT_WEIGHT_NORMAL, DWRITE_TEXT_ALIGNMENT_CENTER, true);
    MakeFormat(g_fHint,   L"Segoe UI", 12.5f * L.s, DWRITE_FONT_WEIGHT_NORMAL, DWRITE_TEXT_ALIGNMENT_LEADING, false);
    MakeFormat(g_fHintMid, L"Segoe UI", 12.5f * L.s, DWRITE_FONT_WEIGHT_NORMAL, DWRITE_TEXT_ALIGNMENT_CENTER, false);
    MakeFormat(g_fBig,    L"Segoe UI", 23.0f * L.s, DWRITE_FONT_WEIGHT_LIGHT, DWRITE_TEXT_ALIGNMENT_LEADING, false);
    MakeFormat(g_fGlyph,  L"Segoe MDL2 Assets", 16.0f * L.s, DWRITE_FONT_WEIGHT_NORMAL, DWRITE_TEXT_ALIGNMENT_CENTER, false);
}

void Fill(const D2D1_RECT_F& r, const D2D1_COLOR_F& c, float radius) {
    g_brush->SetColor(c);
    if (radius > 0) g_rt->FillRoundedRectangle(D2D1::RoundedRect(r, radius, radius), g_brush);
    else            g_rt->FillRectangle(r, g_brush);
}

void Text(const std::wstring& t, IDWriteTextFormat* f, const D2D1_RECT_F& r, const D2D1_COLOR_F& c) {
    if (!f || t.empty()) return;
    g_brush->SetColor(c);
    g_rt->DrawText(t.c_str(), (UINT32)t.size(), f, r, g_brush, D2D1_DRAW_TEXT_OPTIONS_CLIP);
}

float Ease(float t) {                   // out cubic
    const float u = 1.0f - std::clamp(t, 0.0f, 1.0f);
    return 1.0f - u * u * u;
}

// The menu of an app, on top of everything: a smaller sheet of the same glass.
void DrawMenu() {
    const float s = L.s;
    if (g_ctx.open) {
        const D2D1_RECT_F& m = g_ctx.rc;
        const float mr = 12.0f * s;
        for (int i = 10; i >= 1; --i) {
            g_brush->SetColor(D2D1::ColorF(0, 0, 0, 0.035f));
            const float d = (float)i * s;
            g_rt->FillRoundedRectangle(D2D1::RoundedRect(D2D1::RectF(m.left - d, m.top - d + 4.0f * s, m.right + d, m.bottom + d + 4.0f * s),
                                                         mr + d, mr + d), g_brush);
        }
        Fill(m, D2D1::ColorF(std::min(1.0f, g_cfg.tint[0] + 0.07f), std::min(1.0f, g_cfg.tint[1] + 0.07f),
                             std::min(1.0f, g_cfg.tint[2] + 0.08f), 0.97f), mr);
        g_brush->SetColor(D2D1::ColorF(1, 1, 1, 0.16f));
        g_rt->DrawRoundedRectangle(D2D1::RoundedRect(D2D1::RectF(m.left + 0.5f, m.top + 0.5f, m.right - 0.5f, m.bottom - 0.5f),
                                                     mr, mr), g_brush, 1.0f);
        float top = m.top + 6.0f * s;
        for (int i = 0; i < (int)g_ctx.items.size(); ++i) {
            const MenuItem& it = g_ctx.items[i];
            if (it.sep) {
                Fill(D2D1::RectF(m.left + 12.0f * s, top + g_ctx.sepH / 2, m.right - 12.0f * s, top + g_ctx.sepH / 2 + 1.0f),
                     D2D1::ColorF(1, 1, 1, 0.10f), 0);
                top += g_ctx.sepH;
                continue;
            }
            if (i == g_ctx.hover)
                Fill(D2D1::RectF(m.left + 5.0f * s, top + 1.0f * s, m.right - 5.0f * s, top + g_ctx.rowH - 1.0f * s),
                     D2D1::ColorF(1, 1, 1, 0.12f), 8.0f * s);
            Text(it.text, g_fHint, D2D1::RectF(m.left + 16.0f * s, top, m.right - 12.0f * s, top + g_ctx.rowH),
                 D2D1::ColorF(1, 1, 1, 0.94f));
            top += g_ctx.rowH;
        }
    }
}

// Search: the bar, and under it what was found.
void DrawSpotContent() {
    const float s = L.s;
    const D2D1_RECT_F& sr = L.search;
    const float mid = (sr.top + sr.bottom) / 2;
    {
        const float cx = sr.left + 32.0f * s, cy = mid - 1.5f * s;
        g_brush->SetColor(D2D1::ColorF(1, 1, 1, 0.75f));
        g_rt->DrawEllipse(D2D1::Ellipse(D2D1::Point2F(cx, cy), 7.5f * s, 7.5f * s), g_brush, 2.0f * s);
        g_rt->DrawLine(D2D1::Point2F(cx + 5.6f * s, cy + 5.6f * s),
                       D2D1::Point2F(cx + 11.5f * s, cy + 11.5f * s), g_brush, 2.0f * s);
    }
    const D2D1_RECT_F st = D2D1::RectF(sr.left + 60.0f * s, sr.top, sr.right - 22.0f * s, sr.bottom);
    if (g_query.empty()) {
        Text(g_runMode ? Tr(L"Run", L"Uruchom") : Tr(L"Search", L"Szukaj"), g_fBig, st, D2D1::ColorF(1, 1, 1, 0.42f));
    } else {
        Text(g_query, g_fBig, st, D2D1::ColorF(1, 1, 1, 0.97f));
        Com<IDWriteTextLayout> lay;
        if (g_fBig && SUCCEEDED(g_dw->CreateTextLayout(g_query.c_str(), (UINT32)g_query.size(), g_fBig,
                                                       4096.0f, sr.bottom - sr.top, &lay)) && lay.p) {
            DWRITE_TEXT_METRICS m{};
            lay->GetMetrics(&m);
            const float x = std::min(st.left + m.widthIncludingTrailingWhitespace + 2.0f * s, st.right);
            Fill(D2D1::RectF(x, mid - 13.0f * s, x + std::max(1.0f, 1.5f * s), mid + 13.0f * s),
                 D2D1::ColorF(1, 1, 1, 0.9f), 0);
        }
    }
    if (g_query.empty()) return;

    // A hairline, then the results - only as much of them as the panel has
    // room for yet, while it is still growing.
    if (L.panel.bottom <= sr.bottom + 2.0f * s) return;
    Fill(D2D1::RectF(sr.left + 14.0f * s, sr.bottom, sr.right - 14.0f * s, sr.bottom + 1.0f),
         D2D1::ColorF(1, 1, 1, 0.10f), 0);
    g_rt->PushAxisAlignedClip(D2D1::RectF(L.panel.left, sr.bottom + 1.0f, L.panel.right, L.panel.bottom - 4.0f * s),
                              D2D1_ANTIALIAS_MODE_ALIASED);
    if (g_view.empty()) {
        Text(g_appsLoaded ? Tr(L"No results", L"Brak wyników") : Tr(L"Loading apps\u2026", L"Wczytuję aplikacje\u2026"), g_fSearch,
             D2D1::RectF(L.gridL + 14.0f * s, L.gridT, sr.right, L.gridT + L.rowH), D2D1::ColorF(1, 1, 1, 0.55f));
    }
    for (int i = 0; i < (int)g_view.size(); ++i) {
        App& app = g_apps[g_view[i]];
        const float top = L.gridT + i * L.rowH;
        const D2D1_RECT_F row = D2D1::RectF(L.gridL, top + 2.0f * s, L.gridL + L.cellW, top + L.rowH - 2.0f * s);
        if (i == g_sel)        Fill(row, D2D1::ColorF(1, 1, 1, 0.14f), 10.0f * s);
        else if (i == g_hover) Fill(row, D2D1::ColorF(1, 1, 1, 0.07f), 10.0f * s);
        const float ix = row.left + 14.0f * s, iy = top + (L.rowH - L.icon) / 2;
        if (!app.bmp && app.iw > 0) {
            g_rt->CreateBitmap(D2D1::SizeU(app.iw, app.ih), app.px.data(), app.iw * 4,
                               D2D1::BitmapProperties(D2D1::PixelFormat(DXGI_FORMAT_B8G8R8A8_UNORM,
                                                                        D2D1_ALPHA_MODE_PREMULTIPLIED)),
                               &app.bmp);
        }
        const D2D1_RECT_F at = D2D1::RectF(ix, iy, ix + L.icon, iy + L.icon);
        if (app.kind != 0) {
            // No icon of its own: a small tile with a gear, or a globe.
            Fill(at, D2D1::ColorF(1, 1, 1, 0.12f), 8.0f * s);
            const bool does = app.kind == 4 && (!app.target.compare(0, 6, L"timer:") || !app.target.compare(0, 5, L"kill:"));
            Text(app.kind == 1 ? L"\uE713" : app.kind == 3 ? L"\uE756" : app.kind == 4 ? (does ? L"\uE916" : L"\uE8EF") :
                 app.kind == 5 ? L"\uE7E8" : app.kind == 6 ? (app.tier ? L"\uE8B7" : L"\uE7C3") : L"\uE774", g_fGlyph, at,
                 D2D1::ColorF(1, 1, 1, 0.9f));
        } else if (app.bmp) {
            g_rt->DrawBitmap(app.bmp, at, 1.0f, D2D1_BITMAP_INTERPOLATION_MODE_LINEAR);
        }
        const bool ask = g_confirm == g_view[i] && Now() - g_confirmAt < 5.0;
        Text(ask ? app.name + L"  \u2014  " + Tr(L"press Enter again", L"Enter jeszcze raz") : app.name, g_fSearch,
             D2D1::RectF(ix + L.icon + 14.0f * s, top, row.right - 112.0f * s, top + L.rowH),
             ask ? D2D1::ColorF(1.0f, 0.77f, 0.36f, 1.0f) : D2D1::ColorF(1, 1, 1, 0.95f));
        // On the right, in small letters: what kind of thing this is.
        const wchar_t* kind = app.kind == 1 ? Tr(L"Settings", L"Ustawienia") : app.kind == 2 ? Tr(L"Web", L"Internet")
                            : app.kind == 3 ? Tr(L"Command", L"Polecenie")
                            : app.kind == 4 ? (!app.target.compare(0, 6, L"timer:") ? Tr(L"Enter sets", L"Enter ustawia")
                                               : !app.target.compare(0, 5, L"kill:") ? Tr(L"Enter ends", L"Enter kończy")
                                                                                     : Tr(L"Enter copies", L"Enter kopiuje"))
                            : app.kind == 5 ? Tr(L"Command", L"Polecenie")
                            : app.kind == 6 ? (app.tier ? L"Folder" : Tr(L"File", L"Plik")) : Tr(L"App", L"Aplikacja");
        Com<IDWriteTextLayout> lay;
        if (g_fHint && SUCCEEDED(g_dw->CreateTextLayout(kind, (UINT32)wcslen(kind), g_fHint,
                                                        100.0f * s, L.rowH, &lay)) && lay.p) {
            lay->SetTextAlignment(DWRITE_TEXT_ALIGNMENT_TRAILING);
            lay->SetParagraphAlignment(DWRITE_PARAGRAPH_ALIGNMENT_CENTER);
            g_brush->SetColor(D2D1::ColorF(1, 1, 1, i == g_sel ? 0.62f : 0.38f));
            g_rt->DrawTextLayout(D2D1::Point2F(row.right - 114.0f * s, top), lay, g_brush);
        }
    }
    g_rt->PopAxisAlignedClip();
}

void DrawPanel() {
    const float s = L.s;
    const D2D1_RECT_F& p = L.panel;

    // A soft shadow: thin rings, fainter the further out.
    if (L.margin > 0) {
        const int rings = (int)(L.margin * 0.6f);
        for (int i = rings; i >= 1; --i) {
            const float k = 1.0f - (float)i / rings;
            g_brush->SetColor(D2D1::ColorF(0, 0, 0, 0.05f * k * k));
            const float d = (float)i, drop = 6.0f * s;
            g_rt->FillRoundedRectangle(
                D2D1::RoundedRect(D2D1::RectF(p.left - d, p.top - d + drop, p.right + d, p.bottom + d + drop),
                                  L.radius + d, L.radius + d), g_brush);
        }
    }

    // The glass: the blurred screen, then the tint over it.
    const D2D1_ROUNDED_RECT rr = D2D1::RoundedRect(p, L.radius, L.radius);
    if (g_back) {
        Com<ID2D1BitmapBrush> bb;
        if (SUCCEEDED(g_rt->CreateBitmapBrush(g_back, &bb)) && bb.p) {
            const D2D1_SIZE_F bs = g_back->GetSize();
            bb->SetInterpolationMode(D2D1_BITMAP_INTERPOLATION_MODE_LINEAR);
            const D2D1_RECT_F& gl = L.glass;       // the picture stays put when the panel changes height
            bb->SetTransform(D2D1::Matrix3x2F::Scale((gl.right - gl.left) / bs.width, (gl.bottom - gl.top) / bs.height) *
                             D2D1::Matrix3x2F::Translation(gl.left, gl.top));
            if (L.radius > 0) g_rt->FillRoundedRectangle(rr, bb);
            else              g_rt->FillRectangle(p, bb);
        }
        Fill(p, D2D1::ColorF(g_cfg.tint[0], g_cfg.tint[1], g_cfg.tint[2], g_cfg.tintOpacity), L.radius);
    } else {
        Fill(p, D2D1::ColorF(g_cfg.tint[0], g_cfg.tint[1], g_cfg.tint[2], 0.96f), L.radius);
    }
    // What makes it read as glass even over a dark, empty desktop: a sheen
    // that is lighter towards the top, and an edge that catches the light.
    {
        const D2D1_GRADIENT_STOP sheen[2] = { { 0.0f, D2D1::ColorF(1, 1, 1, g_cfg.sheen) },
                                              { 1.0f, D2D1::ColorF(1, 1, 1, 0.0f) } };
        const D2D1_GRADIENT_STOP edge[2]  = { { 0.0f, D2D1::ColorF(1, 1, 1, 0.36f) },
                                              { 1.0f, D2D1::ColorF(1, 1, 1, 0.07f) } };
        Com<ID2D1GradientStopCollection> gs, ge;
        Com<ID2D1LinearGradientBrush> bs, be;
        const float hgt = p.bottom - p.top;
        if (g_cfg.sheen > 0.0f &&
            SUCCEEDED(g_rt->CreateGradientStopCollection(sheen, 2, D2D1_GAMMA_2_2, D2D1_EXTEND_MODE_CLAMP, &gs)) &&
            SUCCEEDED(g_rt->CreateLinearGradientBrush(
                D2D1::LinearGradientBrushProperties(D2D1::Point2F(0, p.top), D2D1::Point2F(0, p.top + hgt * 0.6f)),
                gs, &bs)) && bs.p) {
            if (L.radius > 0) g_rt->FillRoundedRectangle(rr, bs);
            else              g_rt->FillRectangle(p, bs);
        }
        if (L.radius > 0 &&
            SUCCEEDED(g_rt->CreateGradientStopCollection(edge, 2, D2D1_GAMMA_2_2, D2D1_EXTEND_MODE_CLAMP, &ge)) &&
            SUCCEEDED(g_rt->CreateLinearGradientBrush(
                D2D1::LinearGradientBrushProperties(D2D1::Point2F(0, p.top), D2D1::Point2F(0, p.top + hgt * 0.5f)),
                ge, &be)) && be.p) {
            g_rt->DrawRoundedRectangle(
                D2D1::RoundedRect(D2D1::RectF(p.left + 0.5f, p.top + 0.5f, p.right - 0.5f, p.bottom - 0.5f),
                                  L.radius, L.radius), be, 1.0f);
        }
    }

    if (L.spot) {
        DrawSpotContent();
        DrawMenu();
        return;
    }

    // Search field.
    const D2D1_RECT_F& sr = L.search;
    Fill(sr, D2D1::ColorF(1, 1, 1, 0.09f), (sr.bottom - sr.top) / 2);
    g_brush->SetColor(D2D1::ColorF(1, 1, 1, 0.10f));
    g_rt->DrawRoundedRectangle(D2D1::RoundedRect(D2D1::RectF(sr.left + 0.5f, sr.top + 0.5f, sr.right - 0.5f, sr.bottom - 0.5f),
                                                 (sr.bottom - sr.top) / 2, (sr.bottom - sr.top) / 2), g_brush, 1.0f);
    {
        const float cx = sr.left + 22.0f * s, cy = (sr.top + sr.bottom) / 2 - 1.0f * s;
        g_brush->SetColor(D2D1::ColorF(1, 1, 1, 0.70f));
        g_rt->DrawEllipse(D2D1::Ellipse(D2D1::Point2F(cx, cy), 5.5f * s, 5.5f * s), g_brush, 1.6f * s);
        g_rt->DrawLine(D2D1::Point2F(cx + 4.0f * s, cy + 4.0f * s),
                       D2D1::Point2F(cx + 8.5f * s, cy + 8.5f * s), g_brush, 1.6f * s);
    }
    const D2D1_RECT_F st = D2D1::RectF(sr.left + 44.0f * s, sr.top, sr.right - 18.0f * s, sr.bottom);
    if (g_query.empty()) {
        Text(Tr(L"Search apps", L"Szukaj aplikacji"), g_fSearch, st, D2D1::ColorF(1, 1, 1, 0.50f));
    } else {
        Text(g_query, g_fSearch, st, D2D1::ColorF(1, 1, 1, 0.96f));
        // The caret, after the text.
        Com<IDWriteTextLayout> lay;
        if (g_fSearch && SUCCEEDED(g_dw->CreateTextLayout(g_query.c_str(), (UINT32)g_query.size(), g_fSearch,
                                                          4096.0f, sr.bottom - sr.top, &lay)) && lay.p) {
            DWRITE_TEXT_METRICS m{};
            lay->GetMetrics(&m);
            const float x = std::min(st.left + m.widthIncludingTrailingWhitespace + 1.5f * s, st.right);
            const float mid = (sr.top + sr.bottom) / 2;
            Fill(D2D1::RectF(x, mid - 10.0f * s, x + std::max(1.0f, 1.5f * s), mid + 10.0f * s),
                 D2D1::ColorF(1, 1, 1, 0.9f), 0);
        }
    }

    // The apps, row by row, clipped to their part of the panel.
    if (!g_appsLoaded) {
        Text(Tr(L"Loading apps\x2026", L"Wczytuję aplikacje\x2026"), g_fHint,
             D2D1::RectF(L.gridL, L.gridT, p.right, L.gridT + 40.0f * s), D2D1::ColorF(1, 1, 1, 0.6f));
    } else if (g_view.empty()) {
        Text(Tr(L"No results", L"Brak wyników"), g_fHint,
             D2D1::RectF(L.gridL, L.gridT, p.right, L.gridT + 40.0f * s), D2D1::ColorF(1, 1, 1, 0.6f));
    }
    g_rt->PushAxisAlignedClip(D2D1::RectF(p.left, L.gridT, p.right, L.gridT + L.gridH),
                              D2D1_ANTIALIAS_MODE_ALIASED);
    for (const Row& row : g_rows) {
        const float top = L.gridT + row.y - g_scroll;
        if (top + row.h < L.gridT || top > L.gridT + L.gridH) continue;
        if (row.kind != 0) {
            Text(row.kind == 1 ? Tr(L"Pinned and frequent", L"Przypięte i często używane") : Tr(L"All apps", L"Wszystkie aplikacje"), g_fHint,
                 D2D1::RectF(L.gridL + 8.0f * s, top, p.right, top + row.h), D2D1::ColorF(1, 1, 1, 0.50f));
            continue;
        }
        for (int k = 0; k < row.count; ++k) {
            const int i = row.first + k;
            App& app = g_apps[g_view[i]];
            const float left = L.gridL + k * L.cellW;
            const D2D1_RECT_F c = D2D1::RectF(left, top, left + L.cellW, top + L.cellH);
            const bool selected = i == g_sel && (g_keyNav || !g_query.empty());
            if (selected || i == g_hover)
                Fill(D2D1::RectF(c.left + 5.0f * s, c.top + 3.0f * s, c.right - 5.0f * s, c.bottom - 5.0f * s),
                     D2D1::ColorF(1, 1, 1, selected ? 0.13f : 0.07f), 14.0f * s);
            const float ix = (c.left + c.right - L.icon) / 2, iy = c.top + 12.0f * s;
            const float grow = i == g_hover ? L.icon * 0.05f : 0.0f;
            if (!app.bmp && app.iw > 0) {
                g_rt->CreateBitmap(D2D1::SizeU(app.iw, app.ih), app.px.data(), app.iw * 4,
                                   D2D1::BitmapProperties(D2D1::PixelFormat(DXGI_FORMAT_B8G8R8A8_UNORM,
                                                                            D2D1_ALPHA_MODE_PREMULTIPLIED)),
                                   &app.bmp);
            }
            if (app.bmp) {
                g_rt->DrawBitmap(app.bmp, D2D1::RectF(ix - grow, iy - grow, ix + L.icon + grow, iy + L.icon + grow),
                                 1.0f, D2D1_BITMAP_INTERPOLATION_MODE_LINEAR);
            } else {
                Fill(D2D1::RectF(ix, iy, ix + L.icon, iy + L.icon), D2D1::ColorF(1, 1, 1, 0.12f), 10.0f * s);
            }
            Text(app.name, g_fLabel,
                 D2D1::RectF(c.left + 8.0f * s, iy + L.icon + 7.0f * s, c.right - 8.0f * s, c.bottom - 6.0f * s),
                 D2D1::ColorF(1, 1, 1, 0.92f));
        }
    }
    g_rt->PopAxisAlignedClip();
    // A thin bar at the right when there is more than fits.
    if (const float more = MaxScroll(); more > 0.5f) {
        const float h = std::max(24.0f * s, L.gridH * L.gridH / g_contentH);
        const float y = L.gridT + (L.gridH - h) * g_scroll / more;
        const float x = p.right - 10.0f * s;
        Fill(D2D1::RectF(x, y, x + 4.0f * s, y + h), D2D1::ColorF(1, 1, 1, 0.22f), 2.0f * s);
    }

    // Footer: a hairline, places on the left, power on the right.
    Fill(D2D1::RectF(L.gridL, L.gridT + L.gridH + 2.0f * s, p.right - (L.gridL - p.left), L.gridT + L.gridH + 3.0f * s),
         D2D1::ColorF(1, 1, 1, 0.08f), 0);
    for (int i = 0; i < 6; ++i) {
        if (i == g_hoverPlace) Fill(L.place[i], D2D1::ColorF(1, 1, 1, 0.12f), 8.0f * s);
        Text(kPlaces[i].glyph, g_fGlyph, L.place[i], D2D1::ColorF(1, 1, 1, 0.85f));
    }
    for (int i = 0; i < 4; ++i) {
        if (i == g_hoverPower || i == g_armed)
            Fill(L.power[i], i == g_armed ? D2D1::ColorF(0.86f, 0.30f, 0.28f, 0.55f) : D2D1::ColorF(1, 1, 1, 0.12f),
                 8.0f * s);
        Text(kPowerGlyph[i], g_fGlyph, L.power[i], D2D1::ColorF(1, 1, 1, 0.85f));
    }
    std::wstring hint;
    if (g_armed >= 0)            hint = std::wstring(Tr(L"Once more: ", L"Jeszcze raz: ")) + PowerName(g_armed);
    else if (g_hoverPower >= 0)  hint = PowerName(g_hoverPower);
    else if (g_hoverPlace >= 0)  hint = PlaceName(g_hoverPlace);
    Text(hint, g_fHintMid, L.hint, D2D1::ColorF(1, 1, 1, g_armed >= 0 ? 0.95f : 0.70f));

    DrawMenu();
}

// One frame onto the screen. `g_anim` scales the panel a little and fades it.
void Render() {
    HWND wnd = g_wnd.load();
    if (!wnd || !EnsureSurface() || !EnsureTarget()) return;
    EnsureFormats();
    const RECT bind{ 0, 0, g_surf.w, g_surf.h };
    if (FAILED(g_rt->BindDC(g_surf.dc, &bind))) return;

    const float e = Ease(g_anim);
    const float k = 0.93f + 0.07f * e;
    g_rt->BeginDraw();
    g_rt->Clear(D2D1::ColorF(0, 0, 0, 0));
    g_rt->SetTransform(D2D1::Matrix3x2F::Scale(k, k, L.origin) *
                       D2D1::Matrix3x2F::Translation(0, (1.0f - e) * 12.0f * L.s * L.slide));
    DrawPanel();
    g_rt->SetTransform(D2D1::Matrix3x2F::Identity());
    if (g_rt->EndDraw() == (HRESULT)D2DERR_RECREATE_TARGET) { DropDeviceResources(); return; }

    POINT dst{ L.winX, L.winY }, src{ 0, 0 };
    SIZE size{ g_surf.w, g_surf.h };
    BLENDFUNCTION blend{ AC_SRC_OVER, 0, (BYTE)std::lround(255.0f * e), AC_SRC_ALPHA };
    UpdateLayeredWindow(wnd, nullptr, &dst, &size, g_surf.dc, &src, 0, &blend, ULW_ALPHA);
}

// -----------------------------------------------------------------------------
// Opening, closing, launching
// -----------------------------------------------------------------------------

DWORD WINAPI LoaderProc(void* param) {
    const int iconPx = (int)(INT_PTR)param;
    const HRESULT hr = CoInitializeEx(nullptr, COINIT_APARTMENTTHREADED | COINIT_DISABLE_OLE1DDE);
    AppList* list = EnumerateApps(iconPx);
    if (list) AppendExtras(*list);
    if (list && g_cfg.searchFiles) AppendFiles(*list);
    if (SUCCEEDED(hr)) CoUninitialize();
    HWND wnd = g_wnd.load();
    if (g_stop || !wnd || !PostMessageW(wnd, WM_APP_APPS, 0, (LPARAM)list)) delete list;
    g_loading = false;
    return 0;
}

void StartLoading() {
    if (g_stop || g_loading.exchange(true)) return;
    if (g_loader) { WaitForSingleObject(g_loader, INFINITE); CloseHandle(g_loader); g_loader = nullptr; }
    UINT dpi = GetDpiForSystem();
    if (!dpi) dpi = 96;
    const int iconPx = std::max(32, (int)std::lround(g_cfg.iconSize * dpi / 96.0));
    g_loader = CreateThread(nullptr, 0, LoaderProc, (void*)(INT_PTR)iconPx, 0, nullptr);
    if (!g_loader) g_loading = false;
}

// SetForegroundWindow works for the process that received the last input
// event; an empty SendInput makes this one that process.
void TakeFocus(HWND wnd) {
    INPUT in{};
    in.type = INPUT_MOUSE;
    SendInput(1, &in, sizeof(in));
    SetForegroundWindow(wnd);
    if (GetForegroundWindow() != wnd) Wh_Log(L"launcher: could not take the keyboard - click it to type");
    SetFocus(wnd);
}

void Open(bool asSearch) {
    HWND wnd = g_wnd.load();
    if (!wnd) return;
    g_search = asSearch;
    GetCursorPos(&g_openPt);
    ComputeLayout();
    if (!EnsureSurface() || !EnsureTarget()) return;

    // The glass, from the screen as it is right now.
    g_back.reset();
    std::vector<UINT32> px;
    int bw = 0, bh = 0;
    const RECT area{ L.winX + (LONG)L.glass.left, L.winY + (LONG)L.glass.top,
                     L.winX + (LONG)L.glass.right, L.winY + (LONG)L.glass.bottom };
    if (GrabBlurred(area, g_cfg.blur, px, bw, bh))
        g_rt->CreateBitmap(D2D1::SizeU(bw, bh), px.data(), bw * 4,
                           D2D1::BitmapProperties(D2D1::PixelFormat(DXGI_FORMAT_B8G8R8A8_UNORM,
                                                                    D2D1_ALPHA_MODE_IGNORE)),
                           &g_back);

    g_query.clear();
    g_armed = -1;
    g_keyNav = false;
    g_hover = g_hoverPower = g_hoverPlace = -1;
    Refilter();
    if (!g_appsLoaded || Now() - g_appsAt > 180.0) StartLoading();

    g_shown = true;
    g_dir = g_cfg.animMs > 0 ? +1 : 0;
    g_anim = g_cfg.animMs > 0 ? 0.0f : 1.0f;
    g_animLast = Now();
    Render();
    SetWindowPos(wnd, HWND_TOPMOST, L.winX, L.winY, L.winW, L.winH, SWP_NOACTIVATE | SWP_SHOWWINDOW);
    TakeFocus(wnd);
}

void CloseMenu();

void Hide() {
    HWND wnd = g_wnd.load();
    CloseMenu();
    g_shown = false;
    g_dir = 0;
    g_anim = 0.0f;
    g_grow = false;
    if (wnd) ShowWindow(wnd, SW_HIDE);
    g_back.reset();
}

void Close() {
    if (!g_shown || g_dir < 0) return;
    if (g_cfg.animMs <= 0) { Hide(); return; }
    g_dir = -1;
    g_animLast = Now();
}

// What the Run box does with a line: the first word - or the longest
// beginning that names something on disk - is what to open, and the rest is
// handed to it. "cmd /k dir", "%appdata%", "shell:startup", an address,
// "C:\Program Files\App\app.exe -x". False if Windows could not run it; it
// has said so itself by then.
bool SplitLine(const std::wstring& typed, std::wstring& file, std::wstring& args) {
    const auto trim = [](std::wstring t) {
        const size_t a = t.find_first_not_of(L" \t");
        if (a == std::wstring::npos) return std::wstring();
        const size_t b = t.find_last_not_of(L" \t");
        return t.substr(a, b - a + 1);
    };
    const auto exists = [](const std::wstring& p) {
        return !p.empty() && GetFileAttributesW(p.c_str()) != INVALID_FILE_ATTRIBUTES;
    };
    std::wstring s = trim(typed);
    file.clear();
    args.clear();
    if (s.empty()) return false;
    {
        WCHAR wide[2048] = {};
        const DWORD n = ExpandEnvironmentStringsW(s.c_str(), wide, 2048);
        if (n > 0 && n <= 2048) s = wide;
    }
    // An address - "https://...", "shell:startup", "ms-settings:display" - is
    // one thing whatever is in it; a drive letter's colon does not make one.
    const size_t space = s.find(L' '), colon = s.find(L':');
    const bool address = colon != std::wstring::npos && colon >= 2 && (space == std::wstring::npos || colon < space);
    if (s[0] == L'"') {
        const size_t e = s.find(L'"', 1);
        file = e == std::wstring::npos ? s.substr(1) : s.substr(1, e - 1);
        if (e != std::wstring::npos) args = trim(s.substr(e + 1));
    } else if (space == std::wstring::npos || address || exists(s)) {
        file = s;
    } else {
        size_t cut = std::wstring::npos;
        for (size_t i = s.find(L' '); i != std::wstring::npos; i = s.find(L' ', i + 1))
            if (exists(s.substr(0, i))) cut = i;
        if (cut == std::wstring::npos) cut = s.find(L' ');
        file = s.substr(0, cut);
        args = trim(s.substr(cut + 1));
    }
    return !file.empty();
}

bool RunLine(const std::wstring& typed) {
    std::wstring file, args;
    if (!SplitLine(typed, file, args)) return false;
    WCHAR home[MAX_PATH] = {};
    const bool atHome = GetEnvironmentVariableW(L"USERPROFILE", home, MAX_PATH) > 0;
    SHELLEXECUTEINFOW sei{};
    sei.cbSize       = sizeof(sei);
    sei.fMask        = SEE_MASK_ASYNCOK | SEE_MASK_DOENVSUBST | SEE_MASK_FLAG_NO_UI;
    sei.lpFile       = file.c_str();
    sei.lpParameters = args.empty() ? nullptr : args.c_str();
    sei.lpDirectory  = atHome ? home : nullptr;
    sei.nShow        = SW_SHOWNORMAL;
    if (ShellExecuteExW(&sei)) return true;
    // Not as a program and what to hand it: as one thing, then - and this
    // time Windows says what is wrong, as the Run box would.
    std::wstring whole = typed;
    sei.fMask        = SEE_MASK_ASYNCOK | SEE_MASK_DOENVSUBST;
    sei.lpFile       = whole.c_str();
    sei.lpParameters = nullptr;
    if (ShellExecuteExW(&sei)) return true;
    Wh_Log(L"run: could not run what was typed (%u)", GetLastError());
    return false;
}

void Power(int which);

// True the second time within a few seconds: what cannot be undone wants Enter twice.
bool Confirmed(int appIndex) {
    if (g_confirm == appIndex && Now() - g_confirmAt < 5.0) { g_confirm = -1; return true; }
    g_confirm = appIndex;
    g_confirmAt = Now();
    Render();
    return false;
}

void RunCommand(const std::wstring& what, int appIndex) {
    const bool twice = what == L"logoff" || what == L"restart" || what == L"off" || what == L"bin";
    if (twice && !Confirmed(appIndex)) return;
    if (what == L"lock")  { Power(0); return; }
    if (what == L"sleep") { Power(1); return; }
    Close();
    if (what == L"logoff")       ExitWindowsEx(EWX_LOGOFF, SHTDN_REASON_FLAG_PLANNED);
    else if (what == L"restart") ShellExecuteW(nullptr, L"open", L"shutdown.exe", L"/r /t 0", nullptr, SW_HIDE);
    else if (what == L"off")     ShellExecuteW(nullptr, L"open", L"shutdown.exe", L"/s /hybrid /t 0", nullptr, SW_HIDE);
    else if (what == L"bin")     SHEmptyRecycleBinW(nullptr, nullptr, SHERB_NOCONFIRMATION);
    else if (what == L"desk")    { if (HWND tray = FindWindowW(L"Shell_TrayWnd", nullptr)) PostMessageW(tray, WM_COMMAND, 407, 0); }
}

void Launch(int viewIndex) {
    if (viewIndex < 0 || viewIndex >= (int)g_view.size()) return;
    App& app = g_apps[g_view[viewIndex]];
    std::wstring target = app.target;
    if (app.kind == 5) { RunCommand(target, g_view[viewIndex]); return; }
    if (app.kind == 4 && !target.compare(0, 6, L"timer:")) {
        Close();
        StartTimer(_wtoi(target.c_str() + 6));
        return;
    }
    if (app.kind == 4 && !target.compare(0, 5, L"kill:")) {
        if (!Confirmed(g_view[viewIndex])) return;
        Close();
        KillAll(target.substr(5));
        return;
    }
    if (app.kind == 4) {
        // An answer: onto the clipboard, to be pasted wherever it is wanted.
        if (OpenClipboard(g_wnd.load())) {
            EmptyClipboard();
            const size_t bytes = (target.size() + 1) * sizeof(wchar_t);
            if (HGLOBAL mem = GlobalAlloc(GMEM_MOVEABLE, bytes)) {
                if (void* to = GlobalLock(mem)) {
                    memcpy(to, target.c_str(), bytes);
                    GlobalUnlock(mem);
                    if (!SetClipboardData(CF_UNICODETEXT, mem)) GlobalFree(mem);
                } else {
                    GlobalFree(mem);
                }
            }
            CloseClipboard();
        }
        Close();
        return;
    }
    if (app.kind == 2) {
        // The user's search engine, with %s where the words go.
        WindhawkUtils::StringSetting url = WindhawkUtils::StringSetting::make(L"webSearch");
        std::wstring pattern = url.get();
        if (pattern.find(L"%s") == std::wstring::npos ||
            (pattern.compare(0, 8, L"https://") != 0 && pattern.compare(0, 7, L"http://") != 0))
            pattern = L"https://www.google.com/search?q=%s";
        pattern.replace(pattern.find(L"%s"), 2, UrlEncode(g_query));
        target = pattern;
    } else if (app.kind == 3 || app.kind == 6) {
        // as found when it was typed; a file is opened by whatever opens its kind
    } else {
        ++app.uses;
        Wh_SetIntValue(app.key, app.uses);
    }
    const bool line = app.kind == 3 && g_runMode;
    Close();
    if (line) { RunLine(target); return; }
    // A command starts where the Run box would start it: in the user's folder.
    WCHAR home[MAX_PATH] = {};
    const bool atHome = app.kind == 3 && GetEnvironmentVariableW(L"USERPROFILE", home, MAX_PATH) > 0;
    SHELLEXECUTEINFOW sei{};
    sei.cbSize = sizeof(sei);
    sei.fMask  = SEE_MASK_ASYNCOK | SEE_MASK_FLAG_NO_UI;
    sei.lpFile = target.c_str();
    sei.lpDirectory = atHome ? home : nullptr;
    sei.nShow  = SW_SHOWNORMAL;
    if (!ShellExecuteExW(&sei)) Wh_Log(L"launch failed (%u): %s", GetLastError(), target.c_str());
}

// Right click on an app. The entries come from Windows - open, run as
// administrator, open file location, pin, uninstall: whatever it has for
// that app - but the menu is drawn here, as part of the panel.
constexpr GUID kBhidSFUIObject =
    { 0x3981e225, 0xf559, 0x11d3, { 0x8e, 0x3a, 0x00, 0xc0, 0x4f, 0x68, 0x37, 0xd5 } };

void CloseMenu() {
    if (g_ctx.cm) { g_ctx.cm->Release(); g_ctx.cm = nullptr; }
    if (g_ctx.menu) { DestroyMenu(g_ctx.menu); g_ctx.menu = nullptr; }
    g_ctx.items.clear();
    g_ctx.open = false;
    g_ctx.hover = -1;
}

int HitMenu(float x, float y) {
    if (!g_ctx.open || !In(g_ctx.rc, x, y)) return -1;
    float top = g_ctx.rc.top + 6.0f * L.s;
    for (int i = 0; i < (int)g_ctx.items.size(); ++i) {
        const float h = g_ctx.items[i].sep ? g_ctx.sepH : g_ctx.rowH;
        if (y >= top && y < top + h) return g_ctx.items[i].sep ? -1 : i;
        top += h;
    }
    return -1;
}

// As wide as its longest entry, placed at the pointer but kept inside the panel.
void LayoutMenu(float x, float y) {
    const float s = L.s;
    g_ctx.rowH = 32.0f * s;
    g_ctx.sepH = 9.0f * s;
    float width = 190.0f * s, height = 12.0f * s;
    for (const MenuItem& m : g_ctx.items) {
        height += m.sep ? g_ctx.sepH : g_ctx.rowH;
        Com<IDWriteTextLayout> lay;
        if (!m.sep && g_fHint && g_dw &&
            SUCCEEDED(g_dw->CreateTextLayout(m.text.c_str(), (UINT32)m.text.size(), g_fHint, 2000.0f, g_ctx.rowH, &lay)) &&
            lay.p) {
            DWRITE_TEXT_METRICS tm{};
            lay->GetMetrics(&tm);
            width = std::max(width, tm.width + 40.0f * s);
        }
    }
    width = std::min(width, 340.0f * s);
    const D2D1_RECT_F& in = L.glass;
    const float px = std::clamp(x, in.left + 8.0f * s, std::max(in.left + 8.0f * s, in.right - width - 8.0f * s));
    const float py = std::clamp(y, in.top + 8.0f * s, std::max(in.top + 8.0f * s, in.bottom - height - 8.0f * s));
    g_ctx.rc = D2D1::RectF(px, py, px + width, py + height);
}

void OpenMenu(int viewIndex, float x, float y, POINT screen) {
    CloseMenu();
    if (viewIndex < 0 || viewIndex >= (int)g_view.size()) return;
    if (g_apps[g_view[viewIndex]].kind != 0) return;       // only apps have a menu
    const std::wstring target = g_apps[g_view[viewIndex]].target;
    Com<IShellItem> item;
    if (FAILED(SHCreateItemFromParsingName(target.c_str(), nullptr, __uuidof(IShellItem), (void**)&item)) ||
        FAILED(item->BindToHandler(nullptr, kBhidSFUIObject, __uuidof(IContextMenu), (void**)&g_ctx.cm)) ||
        !g_ctx.cm)
        return;
    g_ctx.menu = CreatePopupMenu();
    if (!g_ctx.menu || FAILED(g_ctx.cm->QueryContextMenu(g_ctx.menu, 0, 1, 0x7FFF, CMF_NORMAL))) { CloseMenu(); return; }

    const int count = GetMenuItemCount(g_ctx.menu);
    for (int i = 0; i < count; ++i) {
        WCHAR text[160] = {};
        MENUITEMINFOW mii{};
        mii.cbSize = sizeof(mii);
        mii.fMask = MIIM_FTYPE | MIIM_ID | MIIM_STRING | MIIM_SUBMENU | MIIM_STATE;
        mii.dwTypeData = text;
        mii.cch = 159;
        if (!GetMenuItemInfoW(g_ctx.menu, (UINT)i, TRUE, &mii)) continue;
        if (mii.fType & MFT_SEPARATOR) {
            if (!g_ctx.items.empty() && !g_ctx.items.back().sep) { MenuItem m; m.sep = true; g_ctx.items.push_back(m); }
            continue;
        }
        if (mii.hSubMenu || (mii.fState & MFS_DISABLED) || !text[0]) continue;
        MenuItem m;
        for (const wchar_t* c = text; *c && *c != L'\t'; ++c) if (*c != L'&') m.text.push_back(*c);
        m.id = mii.wID;
        if (!m.text.empty()) g_ctx.items.push_back(m);
    }
    while (!g_ctx.items.empty() && g_ctx.items.back().sep) g_ctx.items.pop_back();
    if (g_ctx.items.empty()) { CloseMenu(); return; }

    LayoutMenu(x, y);
    g_ctx.at = screen;
    g_ctx.hover = -1;
    g_ctx.open = true;
}

void Close();

void InvokeMenu(HWND wnd, int index) {
    if (!g_ctx.open || index < 0 || index >= (int)g_ctx.items.size() || !g_ctx.cm) return;
    const UINT id = g_ctx.items[index].id;
    IContextMenu* cm = g_ctx.cm;
    cm->AddRef();
    const POINT at = g_ctx.at;
    CloseMenu();
    CMINVOKECOMMANDINFOEX ici{};
    ici.cbSize   = sizeof(ici);
    ici.fMask    = CMIC_MASK_UNICODE | CMIC_MASK_PTINVOKE;
    ici.hwnd     = wnd;
    ici.lpVerb   = MAKEINTRESOURCEA(id - 1);
    ici.lpVerbW  = MAKEINTRESOURCEW(id - 1);
    ici.nShow    = SW_SHOWNORMAL;
    ici.ptInvoke = at;
    Close();
    cm->InvokeCommand((CMINVOKECOMMANDINFO*)&ici);
    cm->Release();
    g_appsAt = 0.0;                     // it may have been an uninstall: list afresh next time
}

void Power(int which) {
    if (which == 0) { Close(); LockWorkStation(); return; }
    if (which == 1) {
        // Sleep, the way the Start menu's own button does it.
        Close();
        if (HMODULE pp = LoadLibraryExW(L"powrprof.dll", nullptr, LOAD_LIBRARY_SEARCH_SYSTEM32)) {
            using Fn = BOOLEAN(WINAPI*)(BOOLEAN, BOOLEAN, BOOLEAN);
            if (Fn f = (Fn)(void*)GetProcAddress(pp, "SetSuspendState")) f(FALSE, FALSE, FALSE);
            FreeLibrary(pp);
        }
        return;
    }
    // Restart and shut down want a second click within a few seconds.
    if (g_armed != which || Now() - g_armedAt > 4.0) {
        g_armed = which;
        g_armedAt = Now();
        Render();
        return;
    }
    Close();
    ShellExecuteW(nullptr, L"open", L"shutdown.exe", which == 2 ? L"/r /t 0" : L"/s /hybrid /t 0",
                  nullptr, SW_HIDE);
}

// -----------------------------------------------------------------------------
// The window
// -----------------------------------------------------------------------------

LRESULT CALLBACK WndProc(HWND wnd, UINT msg, WPARAM wp, LPARAM lp) {
    switch (msg) {
    case WM_APP_TOGGLE:
        // Start asks for the panel, search for the bar; asking for the one
        // while the other is up swaps them.
        // And the bar is the Run box when asked for as that (2).
        if (g_shown && g_dir >= 0) {
            if ((wp != 0) != g_search || (wp != 0 && (wp == 2) != g_runMode)) {
                Hide();
                g_runMode = wp == 2;
                Open(wp != 0);
            } else {
                Close();
            }
        } else if (!g_shown) {
            g_runMode = wp == 2;
            Open(wp != 0);
        }
        return 0;

    case WM_APP_RATES:                  // a sum of money may be waiting for them
        if (g_shown && L.spot && !g_query.empty()) {
            const int sel = g_sel;
            Refilter();
            g_sel = std::min(sel, std::max(0, (int)g_view.size() - 1));
            Render();
        }
        return 0;

    case WM_APP_APPS: {
        AppList* list = (AppList*)lp;
        // A listing that came back empty is a listing that failed: what is
        // already here is better than nothing.
        if (CountApps(*list) == 0 && CountApps(g_apps) > 0) {
            delete list;
            Wh_Log(L"apps: the new listing was empty - keeping the previous %d", CountApps(g_apps));
            return 0;
        }
        for (auto& a : g_apps) if (a.bmp) { a.bmp->Release(); a.bmp = nullptr; }
        g_apps = std::move(*list);
        delete list;
        g_appsLoaded = true;
        g_appsAt = Now();
        g_web = g_run = g_calc = -1;
        for (int i = 0; i < (int)g_apps.size(); ++i) {
            if (g_apps[i].kind == 2) g_web = i;
            if (g_apps[i].kind == 3) g_run = i;
            if (g_apps[i].kind == 4) g_calc = i;
        }
        Wh_Log(L"apps: %d listed", CountApps(g_apps));
        if (g_shown) {
            const int sel = g_sel;
            const float scroll = g_scroll;
            Refilter();
            g_sel = sel;
            g_scroll = std::clamp(scroll, 0.0f, MaxScroll());
            if (g_keyNav) KeepSelectionVisible();
            Render();
        }
        return 0;
    }

    case WM_APP_RELOAD:
        if (g_shown) Hide();
        g_fSearch.reset();              // sizes may have changed
        g_appsAt = 0.0;                 // so may the icon size, and the commands offered
        return 0;

    case WM_ACTIVATE:
        if (LOWORD(wp) == WA_INACTIVE && g_shown) Close();
        return 0;

    case WM_CHAR:
        if (!g_shown || g_ctx.open) return 0;
        if (wp >= 32 && wp != 127 && g_query.size() < 64) {
            g_query.push_back((wchar_t)wp);
            Refilter();
            Render();
        }
        return 0;

    case WM_KEYDOWN: {
        if (!g_shown) return 0;
        if (g_ctx.open) {
            // The menu has the keys while it is up.
            const int n = (int)g_ctx.items.size();
            int h = g_ctx.hover;
            if (wp == VK_ESCAPE) { CloseMenu(); Render(); return 0; }
            if (wp == VK_RETURN) { if (h >= 0) InvokeMenu(wnd, h); return 0; }
            if (wp == VK_DOWN || wp == VK_UP) {
                const int step = wp == VK_DOWN ? 1 : -1;
                for (int k = 0; k < n; ++k) {
                    h = (h + step + n) % n;
                    if (h < 0) h = step > 0 ? 0 : n - 1;
                    if (!g_ctx.items[h].sep) break;
                }
                g_ctx.hover = h;
                Render();
            }
            return 0;
        }
        const bool ctrl = (GetKeyState(VK_CONTROL) & 0x8000) != 0;
        int sel = g_sel;
        switch (wp) {
        case VK_ESCAPE:
            if (!g_query.empty()) { g_query.clear(); Refilter(); Render(); }
            else Close();
            return 0;
        case VK_BACK:
            if (!g_query.empty()) {
                if (ctrl) g_query.clear(); else g_query.pop_back();
                Refilter();
                Render();
            }
            return 0;
        case VK_RETURN: Launch(g_sel); return 0;
        case VK_LEFT:   --sel; break;
        case VK_RIGHT:  ++sel; break;
        case VK_UP:     sel = MoveVertically(sel, -1); break;
        case VK_DOWN:   sel = MoveVertically(sel, +1); break;
        case VK_PRIOR:  for (int k = 0; k < L.rows; ++k) sel = MoveVertically(sel, -1); break;
        case VK_NEXT:   for (int k = 0; k < L.rows; ++k) sel = MoveVertically(sel, +1); break;
        case VK_HOME:   if (ctrl) sel = 0; break;
        case VK_END:    if (ctrl) sel = (int)g_view.size() - 1; break;
        default: return 0;
        }
        g_sel = sel;
        g_keyNav = true;
        KeepSelectionVisible();
        g_armed = -1;
        Render();
        return 0;
    }

    case WM_MOUSEMOVE: {
        if (!g_shown) return 0;
        const float x = (float)GET_X_LPARAM(lp), y = (float)GET_Y_LPARAM(lp);
        if (g_ctx.open) {
            const int mh = HitMenu(x, y);
            if (mh != g_ctx.hover) { g_ctx.hover = mh; if (g_dir == 0) Render(); }
            TRACKMOUSEEVENT t{ sizeof(t), TME_LEAVE, wnd, 0 };
            TrackMouseEvent(&t);
            return 0;
        }
        // The launcher came to the pointer, not the pointer to it: nothing
        // lights up under a pointer that has not moved since.
        if (POINT at{}; GetCursorPos(&at) && at.x == g_openPt.x && at.y == g_openPt.y) return 0;
        g_openPt.x = LONG_MIN;
        const int h = HitApp(x, y), hp = HitPower(x, y), hl = HitPlace(x, y);
        if (h != g_hover || hp != g_hoverPower || hl != g_hoverPlace) {
            g_hover = h;
            g_hoverPower = hp;
            g_hoverPlace = hl;
            if (g_dir == 0) Render();
        }
        TRACKMOUSEEVENT t{ sizeof(t), TME_LEAVE, wnd, 0 };
        TrackMouseEvent(&t);
        return 0;
    }
    case WM_MOUSELEAVE:
        if (g_ctx.open) return 0;
        if (g_hover != -1 || g_hoverPower != -1 || g_hoverPlace != -1) {
            g_hover = g_hoverPower = g_hoverPlace = -1;
            if (g_shown && g_dir == 0) Render();
        }
        return 0;

    case WM_LBUTTONUP: {
        if (!g_shown) return 0;
        const float x = (float)GET_X_LPARAM(lp), y = (float)GET_Y_LPARAM(lp);
        if (g_ctx.open) {
            // On an entry: do it. Anywhere else: just put the menu away.
            if (const int mh = HitMenu(x, y); mh >= 0) InvokeMenu(wnd, mh);
            else if (!In(g_ctx.rc, x, y)) { CloseMenu(); Render(); }
            return 0;
        }
        if (const int hp = HitPower(x, y); hp >= 0) { Power(hp); return 0; }
        if (g_armed >= 0) { g_armed = -1; Render(); }
        if (const int hl = HitPlace(x, y); hl >= 0) {
            Close();
            ShellExecuteW(nullptr, L"open", kPlaces[hl].run, nullptr, nullptr, SW_SHOWNORMAL);
            return 0;
        }
        if (const int h = HitApp(x, y); h >= 0) { Launch(h); return 0; }
        // In the shadow around the panel: that is outside, as far as the eye goes.
        if (!In(L.panel, x, y)) Close();
        return 0;
    }

    case WM_MOUSEWHEEL: {
        if (!g_shown) return 0;
        if (g_ctx.open) { CloseMenu(); Render(); }
        const float steps = (float)GET_WHEEL_DELTA_WPARAM(wp) / (float)WHEEL_DELTA;
        const float to = std::clamp(g_scroll - steps * L.cellH * 0.75f, 0.0f, MaxScroll());
        if (to != g_scroll) { g_scroll = to; g_hover = -1; Render(); }
        return 0;
    }

    case WM_RBUTTONUP: {
        if (!g_shown) return 0;
        const float x = (float)GET_X_LPARAM(lp), y = (float)GET_Y_LPARAM(lp);
        CloseMenu();
        if (const int h = HitApp(x, y); h >= 0) {
            g_hover = h;
            POINT pt{ GET_X_LPARAM(lp), GET_Y_LPARAM(lp) };
            ClientToScreen(wnd, &pt);
            OpenMenu(h, x, y, pt);
        }
        Render();
        return 0;
    }

    case WM_DISPLAYCHANGE:
    case WM_DPICHANGED:
        if (g_shown) Hide();
        return 0;

    case WM_TIMER:
        // Here as well as in the loop: while something moves, the loop hands timers on to this.
        if (wp == 4) TimerDone(wnd);
        else if (wp == 5) TimerIconGone(wnd);
        return 0;

    case WM_CLOSE:
        KillTimer(wnd, 4);              // a timer running, or its notification still up: gone with the window
        TimerIconGone(wnd);
        DestroyWindow(wnd);
        return 0;
    case WM_DESTROY:
        PostQuitMessage(0);
        return 0;
    }
    return DefWindowProcW(wnd, msg, wp, lp);
}

// -----------------------------------------------------------------------------
// Taking over Start and search
// -----------------------------------------------------------------------------

bool ShiftHeld() { return (GetAsyncKeyState(VK_SHIFT) & 0x8000) != 0; }

// Asks the launcher to open or close. False if there is no launcher to ask,
// in which case Windows' own must be left to do its job.
bool Toggle(bool asSearch, bool asRun = false) {
    HWND wnd = g_wnd.load();
    return wnd && PostMessageW(wnd, WM_APP_TOGGLE, asRun ? 2 : asSearch ? 1 : 0, 0);
}

// Every way of opening Start goes through this one function of Explorer.
using ShowStartView_t = HRESULT(WINAPI*)(void* pThis, int method, int flags);
ShowStartView_t ShowStartView_Original;
HRESULT WINAPI ShowStartView_Hook(void* pThis, int method, int flags) {
    if (g_cfg.takeStart && !ShiftHeld() && Toggle(false)) return S_OK;
    return ShowStartView_Original(pThis, method, flags);
}

// Messages on their way to the taskbar: the search hotkey,
// clicks on the search box, and - when ShowStartView could not be hooked -
// the Windows key and the Start button, the way Open-Shell takes them.
HHOOK g_trayHook = nullptr;
HWND  g_tray = nullptr;

bool IsOrIsIn(HWND wnd, PCWSTR cls) {
    for (int depth = 0; wnd && depth < 6; ++depth, wnd = GetAncestor(wnd, GA_PARENT)) {
        WCHAR name[64] = {};
        GetClassNameW(wnd, name, 64);
        if (!_wcsicmp(name, cls)) return true;
        if (!_wcsicmp(name, L"Shell_TrayWnd")) break;
    }
    return false;
}

// The search on the taskbar as an icon is a TrayButton - the first of them;
// Task View comes after it. Whether search is an icon at all is read from the
// setting Explorer itself goes by (nothing is written to it).
bool SearchIsIcon() {
    DWORD mode = 0, size = sizeof(mode);
    return RegGetValueW(HKEY_CURRENT_USER, L"Software\\Microsoft\\Windows\\CurrentVersion\\Search", L"SearchboxTaskbarMode",
                        RRF_RT_REG_DWORD, nullptr, &mode, &size) == ERROR_SUCCESS && mode == 1;
}

bool IsSearchButton(HWND wnd) {
    WCHAR cls[32] = {};
    GetClassNameW(wnd, cls, 32);
    if (_wcsicmp(cls, L"TrayButton") || !SearchIsIcon()) return false;
    HWND tray = GetAncestor(wnd, GA_ROOT);
    RECT me{};
    GetWindowRect(wnd, &me);
    for (HWND c = FindWindowExW(tray, nullptr, L"TrayButton", nullptr); c;
         c = FindWindowExW(tray, c, L"TrayButton", nullptr)) {
        if (c == wnd || !IsWindowVisible(c)) continue;
        RECT r{};
        GetWindowRect(c, &r);
        if (r.left < me.left || (r.left == me.left && r.top < me.top)) return false;    // not the first
    }
    return true;
}

// Win+S and Win+Q, taken before Windows sees them. The letter is swallowed;
// an unassigned key is then typed so that letting go of the Windows key is
// not taken for a press of it alone, which would open Start.
HANDLE g_keyThread = nullptr;
std::atomic<bool> g_keyHooked{false};

LRESULT CALLBACK KeyProc(int code, WPARAM wp, LPARAM lp) {
    static bool held = false;
    if (code == HC_ACTION && (g_cfg.takeSearch || g_cfg.takeRun)) {
        const KBDLLHOOKSTRUCT* k = (const KBDLLHOOKSTRUCT*)lp;
        const bool search = g_cfg.takeSearch && (k->vkCode == 'S' || k->vkCode == 'Q');
        const bool run    = g_cfg.takeRun && k->vkCode == 'R';
        if ((search || run) && !(k->flags & LLKHF_INJECTED)) {
            const bool down = wp == WM_KEYDOWN || wp == WM_SYSKEYDOWN;
            const bool win = ((GetAsyncKeyState(VK_LWIN) | GetAsyncKeyState(VK_RWIN)) & 0x8000) != 0;
            const bool other = ((GetAsyncKeyState(VK_CONTROL) | GetAsyncKeyState(VK_MENU) |
                                 GetAsyncKeyState(VK_SHIFT)) & 0x8000) != 0;
            if (win && !other && g_wnd.load()) {
                if (down && !held) {
                    held = true;
                    keybd_event(0xE8, 0, 0, 0);
                    keybd_event(0xE8, 0, KEYEVENTF_KEYUP, 0);
                    Toggle(true, run);
                }
                if (!down) held = false;
                return 1;
            }
            if (!down) held = false;
        }
    }
    return CallNextHookEx(nullptr, code, wp, lp);
}

LRESULT CALLBACK ShellMsgProc(int code, WPARAM wp, LPARAM lp) {
    static bool eatUp = false;
    if (code == HC_ACTION && wp == PM_REMOVE && lp && !ShiftHeld()) {
        MSG* m = (MSG*)lp;
        bool taken = false;
        switch (m->message) {
        case WM_HOTKEY:
            // Win+S and Win+Q: search.
            if (g_cfg.takeSearch && LOWORD(m->lParam) == MOD_WIN &&
                (HIWORD(m->lParam) == 'S' || HIWORD(m->lParam) == 'Q'))
                taken = Toggle(true);
            // Win+R: the Run box.
            else if (g_cfg.takeRun && LOWORD(m->lParam) == MOD_WIN && HIWORD(m->lParam) == 'R')
                taken = Toggle(true, true);
            break;
        case WM_SYSCOMMAND:
            // The Windows key and Ctrl+Esc, as the shell is told of them.
            if (g_cfg.takeStart && !g_symbolRoute && (m->wParam & 0xFFF0) == SC_TASKLIST)
                taken = Toggle(false);
            break;
        case WM_LBUTTONDOWN:
        case WM_LBUTTONDBLCLK:
            if (g_cfg.takeSearch && (IsOrIsIn(m->hwnd, L"TrayDummySearchControl") || IsSearchButton(m->hwnd))) {
                taken = Toggle(true);
            } else if (g_cfg.takeStart && IsOrIsIn(m->hwnd, L"Start")) {
                // The Start button is taken here whichever way the key is:
                // a click that never reaches the button cannot open both.
                taken = Toggle(false);
            }
            eatUp = taken;
            break;
        case WM_LBUTTONUP:
            if (eatUp) { eatUp = false; taken = true; }
            break;
        }
        if (taken) m->message = WM_NULL;
    }
    return CallNextHookEx(nullptr, code, wp, lp);
}

// Windows hands every key pressed anywhere to this hook and waits for its
// answer on the thread that set it. That must not be the launcher's thread,
// which draws and animates: typing in every program would wait for it. So
// the hook has a thread of its own that does nothing else, and only posts
// to the launcher what it has seen.
DWORD WINAPI KeyThread(void* ready) {
    MSG msg;
    PeekMessageW(&msg, nullptr, WM_USER, WM_USER, PM_NOREMOVE);     // a queue, before anything is posted to it
    SetThreadPriority(GetCurrentThread(), THREAD_PRIORITY_HIGHEST);
    HMODULE self = nullptr;
    GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS | GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
                       (LPCWSTR)(void*)&KeyProc, &self);
    const HHOOK hook = SetWindowsHookExW(WH_KEYBOARD_LL, KeyProc, self, 0);
    g_keyHooked = hook != nullptr;
    SetEvent((HANDLE)ready);
    while (hook && GetMessageW(&msg, nullptr, 0, 0) > 0) DispatchMessageW(&msg);
    if (hook) UnhookWindowsHookEx(hook);
    g_keyHooked = false;
    return 0;
}

void StartKeyThread() {
    if (g_keyThread) return;
    HANDLE ready = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    if (!ready) return;
    g_keyThread = CreateThread(nullptr, 0, KeyThread, ready, 0, nullptr);
    if (g_keyThread) WaitForSingleObject(ready, INFINITE);
    CloseHandle(ready);
}

void StopKeyThread() {
    if (!g_keyThread) return;
    // Asked until it has gone: a message posted before its queue was there would be lost.
    do PostThreadMessageW(GetThreadId(g_keyThread), WM_QUIT, 0, 0);
    while (WaitForSingleObject(g_keyThread, 50) == WAIT_TIMEOUT);
    CloseHandle(g_keyThread);
    g_keyThread = nullptr;
}

// A hook that has been taken off may still be at work on its thread at that
// moment; the thread is let come round once before the code goes.
void SettleThreadOf(HWND w) {
    DWORD_PTR res = 0;
    if (w && IsWindow(w) && GetWindowThreadProcessId(w, nullptr) != GetCurrentThreadId())
        SendMessageTimeoutW(w, WM_NULL, 0, 0, SMTO_ABORTIFHUNG | SMTO_BLOCK, 1500, &res);
}

// The taskbar may not exist yet when Explorer is only just starting.
void HookShellThreads() {
    if (g_trayHook) return;
    HWND tray = FindWindowW(L"Shell_TrayWnd", nullptr);
    DWORD pid = 0;
    const DWORD tid = tray ? GetWindowThreadProcessId(tray, &pid) : 0;
    if (!tid || pid != GetCurrentProcessId()) return;
    g_tray = tray;
    g_trayHook = SetWindowsHookExW(WH_GETMESSAGE, ShellMsgProc, nullptr, tid);
    Wh_Log(L"shell: taskbar %s; Start is taken %s", g_trayHook ? L"hooked" : L"NOT hooked",
           g_symbolRoute ? L"at ShowStartView" : L"from the shell's messages");
}

DWORD WINAPI UiThread(void*) {
    SetThreadDpiAwarenessContext(DPI_AWARENESS_CONTEXT_PER_MONITOR_AWARE_V2);
    const HRESULT co = CoInitializeEx(nullptr, COINIT_APARTMENTTHREADED | COINIT_DISABLE_OLE1DDE);

    // The class belongs to the mod's own module, so that it goes with the
    // mod's code and not with Explorer's.
    HMODULE inst = nullptr;
    GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS | GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
                       (LPCWSTR)(void*)&WndProc, &inst);
    HWND wnd = nullptr;
    WNDCLASSEXW wc{};
    wc.cbSize        = sizeof(wc);
    wc.lpfnWndProc   = WndProc;
    wc.hInstance     = inst;
    wc.hCursor       = LoadCursorW(nullptr, IDC_ARROW);
    wc.lpszClassName = kClass;
    const bool registered = inst && RegisterClassExW(&wc) != 0;

    if (registered &&
        SUCCEEDED(D2D1CreateFactory(D2D1_FACTORY_TYPE_SINGLE_THREADED, __uuidof(ID2D1Factory),
                                    nullptr, (void**)&g_d2d)) &&
        SUCCEEDED(DWriteCreateFactory(DWRITE_FACTORY_TYPE_SHARED, __uuidof(IDWriteFactory),
                                      (IUnknown**)&g_dw))) {
        wnd = CreateWindowExW(WS_EX_LAYERED | WS_EX_TOOLWINDOW | WS_EX_TOPMOST, kClass, L"SEVENEDGE Launcher",
                              WS_POPUP, 0, 0, 0, 0, nullptr, nullptr, inst, nullptr);
    }
    if (!wnd) {
        Wh_Log(L"launcher: could not be created - Windows' own Start stays");
    } else {
        g_wnd = wnd;
        // Turned off before it was ready: Wh_ModUninit has either seen the
        // window and asked it to close, or this sees g_stop and does not start.
        if (!g_stop) {
            Wh_Log(L"launcher: ready");
            StartKeyThread();
            Wh_Log(L"search: Win+S %s", g_keyHooked ? L"is taken by the launcher (the keys are watched on a thread of their own)"
                                                    : L"could not be taken");
            SetTimer(wnd, 1, 1500, nullptr);        // the taskbar hook, and the first load of the apps
            bool loaded = false;

            for (bool run = true; run;) {
                MSG msg;
                if (g_dir != 0 || g_grow) {
                    // Animating: one frame per screen refresh.
                    while (PeekMessageW(&msg, nullptr, 0, 0, PM_REMOVE)) {
                        if (msg.message == WM_QUIT) { run = false; break; }
                        TranslateMessage(&msg);
                        DispatchMessageW(&msg);
                    }
                    if (!run) break;
                    const double now = Now();
                    if (g_dir != 0) {
                        const float dur = std::max(1, g_cfg.animMs) / 1000.0f * (g_dir > 0 ? 1.0f : 0.7f);
                        g_anim += (float)g_dir * (float)(now - g_animLast) / dur;
                        g_animLast = now;
                        if (g_dir > 0 && g_anim >= 1.0f) { g_anim = 1.0f; g_dir = 0; }
                        if (g_dir < 0 && g_anim <= 0.0f) { Hide(); continue; }
                    }
                    if (g_grow) {
                        // The search panel follows its results: most of the way
                        // at once, the rest ever more gently.
                        const float dt = (float)std::clamp(now - g_growLast, 0.0, 0.05);
                        g_growLast = now;
                        const float left = L.spotTo - L.panel.bottom;
                        if (!g_shown || !L.spot || std::fabs(left) < 0.75f) {
                            if (L.spot) L.panel.bottom = L.spotTo;
                            g_grow = false;
                        } else {
                            L.panel.bottom += left * (1.0f - std::exp(-dt * 24.0f));
                        }
                    }
                    Render();
                    DwmFlush();
                    continue;
                }
                const BOOL got = GetMessageW(&msg, nullptr, 0, 0);
                if (got <= 0) break;
                if (msg.message == WM_TIMER && msg.hwnd == wnd && msg.wParam == 1) {
                    HookShellThreads();
                    if (!loaded) { loaded = true; StartLoading(); }
                    if (g_trayHook) KillTimer(wnd, 1);
                    continue;
                }
                TranslateMessage(&msg);
                DispatchMessageW(&msg);
            }
        }
        if (IsWindow(wnd)) { KillTimer(wnd, 4); TimerIconGone(wnd); DestroyWindow(wnd); }
        g_wnd = nullptr;
    }

    // Nothing of the mod's may still be running when it is unloaded: the fetch is short, and no new one is begun.
    AbortNet();
    for (HANDLE& t : g_netThread) if (t) { WaitForSingleObject(t, INFINITE); CloseHandle(t); t = nullptr; }
    { MSG m; while (PeekMessageW(&m, nullptr, WM_APP_RATES, WM_APP_RATES, PM_REMOVE)) {} }
    StopKeyThread();
    const bool hadTray = g_trayHook != nullptr;
    if (g_trayHook) { UnhookWindowsHookEx(g_trayHook); g_trayHook = nullptr; }
    if (hadTray) SettleThreadOf(g_tray);
    g_stop = true;
    if (g_loader) { WaitForSingleObject(g_loader, INFINITE); CloseHandle(g_loader); g_loader = nullptr; }
    // A list that was posted but never received.
    {
        MSG msg;
        while (PeekMessageW(&msg, nullptr, WM_APP_APPS, WM_APP_APPS, PM_REMOVE))
            delete (AppList*)msg.lParam;
    }
    DropDeviceResources();
    g_fSearch.reset(); g_fLabel.reset(); g_fHint.reset(); g_fHintMid.reset(); g_fGlyph.reset(); g_fBig.reset();
    g_dw.reset();
    g_d2d.reset();
    g_surf.Free();
    g_apps.clear();
    if (registered) UnregisterClassW(kClass, inst);
    if (SUCCEEDED(co)) CoUninitialize();
    return 0;
}

// Only the Explorer that is the shell: with "Launch folder windows in a
// separate process" there is a second one, which never shows Start.
bool IsShellProcess() {
    const std::wstring cmd = Fold(GetCommandLineW());
    return cmd.find(L"/factory") == std::wstring::npos && cmd.find(L"-embedding") == std::wstring::npos &&
           cmd.find(L"/separate") == std::wstring::npos;
}

}  // namespace

BOOL Wh_ModInit() {
    if (!IsShellProcess()) {
        Wh_Log(L"init: a folder-window Explorer - nothing to do here");
        return FALSE;
    }
    g_pl = PRIMARYLANGID(GetUserDefaultUILanguage()) == LANG_POLISH;
    LoadSettings();

    if (HMODULE twinui = LoadLibraryExW(L"twinui.pcshell.dll", nullptr, LOAD_LIBRARY_SEARCH_SYSTEM32)) {
        // twinui.pcshell.dll
        WindhawkUtils::SYMBOL_HOOK twinuiPcshellHooks[] = {
            {
                { LR"(public: virtual long __cdecl XamlLauncher::ShowStartView(enum IMMERSIVELAUNCHERSHOWMETHOD,enum IMMERSIVELAUNCHERSHOWFLAGS))" },
                &ShowStartView_Original,
                ShowStartView_Hook,
            },
        };
        g_symbolRoute = WindhawkUtils::HookSymbols(twinui, twinuiPcshellHooks, ARRAYSIZE(twinuiPcshellHooks));
    }
    Wh_Log(L"init: v0.16.0, ShowStartView %s", g_symbolRoute ? L"hooked" : L"not found - falling back to the shell's messages");

    g_stop = false;
    g_netQuit = false;
    g_thread = CreateThread(nullptr, 0, UiThread, nullptr, 0, nullptr);
    return g_thread != nullptr;
}

void Wh_ModSettingsChanged() {
    LoadSettings();
    if (HWND wnd = g_wnd.load()) PostMessageW(wnd, WM_APP_RELOAD, 0, 0);
}

void Wh_ModUninit() {
    if (!g_thread) return;
    g_stop = true;
    AbortNet();
    // Asked until it has gone: turned off straight after being turned on, the
    // thread may have neither its window nor its queue yet, and a single
    // request would be lost - with Explorer left waiting here for good.
    do {
        if (HWND wnd = g_wnd.load()) PostMessageW(wnd, WM_CLOSE, 0, 0);
        else PostThreadMessageW(GetThreadId(g_thread), WM_QUIT, 0, 0);
    } while (WaitForSingleObject(g_thread, 50) == WAIT_TIMEOUT);
    CloseHandle(g_thread);
    g_thread = nullptr;
}

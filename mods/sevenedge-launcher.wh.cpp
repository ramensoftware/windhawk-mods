// ==WindhawkMod==
// @id              sevenedge-launcher
// @name            Glass Start Menu with Spotlight Search
// @description     A glass launcher in place of the Start menu and the taskbar search: type to find an app, Enter to open it. Opens on the Windows key, the Start button, Ctrl+Esc, Win+S and the search box.
// @version         0.15.0
// @author          SEVENEDGE
// @github          https://github.com/adix65
// @homepage        https://sevenedge.pl
// @include         explorer.exe
// @architecture    x86-64
// @compilerOptions -lgdi32 -lshell32 -lshcore -ldwmapi -ld2d1 -ldwrite -lole32 -luuid -ladvapi32 -lwinhttp -lwindowscodecs
// @license         CC-BY-NC-ND-4.0
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Glass Start Menu with Spotlight Search

SEVENEDGE Launcher: a frosted glass panel with a search field and all your
apps, in place of the Windows Start menu and the taskbar search.

## What opens it

- The **Windows key**, **Ctrl+Esc** and the **Start button** open the panel.
- **Win+S** and a click on the taskbar's search box or search button open the
  search bar.
- **Win+R** opens the same bar in place of the Run box (can be turned off).

Hold **Shift** while you press the Windows key or click the Start button or the
search box, and Windows' own Start or search opens instead. Turn the mod off and everything is as it was: nothing in Windows is replaced,
the original is only kept from showing.

## The panel

- Just type. The list filters as you go, ignoring case and Polish accents,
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

Opened with Win+S, it's a bar in the upper middle of the screen with results
underneath:

- apps, pages of Settings, and files and folders from the Desktop, Documents
  and Downloads (from the third letter on);
- sums and units: `23*17`, `sqrt(2)`, `10 km to mi`, `72 f to c`. Enter copies
  the answer;
- currencies at the average rate of the National Bank of Poland:
  `100 eur`, `250 usd to pln`;
- commands: lock, sleep, logout, restart, shutdown, empty the recycle bin,
  hide the desktop icons, pause the animations, show the desktop. Also
  `timer 10` (a kitchen timer, in minutes) and `kill chrome` (ends a program).
  The ones that can't be undone ask for Enter twice;
- last, a web search for what you typed.

Opened as the Run box, whatever you type runs the way Run would run it: cmd,
regedit, a folder, an address, a program with its switches.

## Desktop and taskbar

- The taskbar gets the same glass as the panel and rounded corners, and the
  search box becomes an icon. Each can be turned off, and all of it is put
  back when the mod is disabled.
- An eye button on the taskbar, Win+Shift+D or a double-click on an empty spot
  of the desktop fades the desktop icons out, and back in. Hidden icons stay
  hidden after a restart.
- While the icons are hidden, a glass card in the middle of the main monitor
  shows the time and date, the month, and what Spotify is playing, with
  previous, play/pause and next buttons. With more monitors, the calendar and
  the music get a card of their own.
- Dragging a selection on the desktop draws a rounded sheet of frosted glass
  that melts away when you let go. Selected and pointed-at icons get the same
  glass instead of Windows' flat blue box.

## Made together with SEVENEDGE Motion

The launcher was built alongside SEVENEDGE Motion, our window animation mod,
which isn't in the catalog yet. Three settings only matter with Motion, so
they're off by default: a taskbar button that pauses all window animations
(for a game or a screen recording), pausing them while a game runs in
exclusive full screen, and keeping Windows' own menu animation off for
Motion's glass right-click menus.

## What it sends over the internet

Two things, only when they're used: it fetches the exchange rate table from
the National Bank of Poland when you type a sum of money, and it sends the
artist and title of the Spotify song to Apple's public music catalogue to get
its cover. Both can be turned off in the settings.

## How it takes over Start

Explorer shows Start through one function, `XamlLauncher::ShowStartView` in
`twinui.pcshell.dll`, and the mod hooks it (Windhawk downloads the symbols of
that file the first time). If that function can't be found, the mod falls
back to the way Open-Shell has always done it on Windows 10: it takes the
message the Windows key sends to the shell, and the clicks on the Start
button. The log says which of the two is in use.

## Limits

- The glass is a picture of the screen taken when the launcher opens; what
  moves behind it afterwards isn't followed.
- The interface and the names of the Settings pages are in Polish for now.
  The search commands work in English and in Polish.
- Close TranslucentTB if you run it. The two would keep overruling each
  other's taskbar.
- With the log file on in the settings, what the mod does is written to
  SEVENEDGE-log.txt on the Desktop.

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
  - panel: Panel in the middle of the screen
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
  $description: Win+S and a click on the search box open the launcher.
- takeRun: true
  $name: Replace the Run box
  $description: Win+R opens the glass bar instead of Windows' Run dialog. What is typed is run the way Run would run it - cmd, regedit, a folder, an address, a program with its switches.
- taskbarGlass: true
  $name: Glass taskbar
  $description: The taskbar gets the same blur and tint as the panel. Close TranslucentTB if you run it - the two would keep overruling each other.
- taskbarDock: true
  $name: Rounded taskbar
  $description: The taskbar gets rounded corners and a little room at its ends, like the panel.
- iconsButton: true
  $name: Button that hides the desktop icons
  $description: A small button on the taskbar, left of the clock area. A click fades every icon on the desktop out; another click fades them back in.
- iconsKey: true
  $name: Win+Shift+D hides the desktop icons
  $description: The same as a click on the button with the eye, from the keyboard.
- iconsRemember: true
  $name: Remember hidden icons
  $description: Icons that were hidden stay hidden after a restart of the computer or of Explorer.
- motionSwitch: false
  $name: Button that switches the animations off
  $description: Next to the eye. While it is off, SEVENEDGE Motion (4.17 or later) animates no window at all - for a game, or while recording the screen. A click turns them back on; so does a restart.
- desktopClock: true
  $name: Clock on the empty desktop
  $description: While the icons are hidden, a glass card with the time and the date sits in the middle of the main monitor, behind every window.
- clockCalendar: true
  $name: Calendar under the clock
  $description: The month, with today marked.
- clockSeconds: false
  $name: Seconds on the clock
- clockMusic: true
  $name: Spotify on the empty desktop
  $description: While Spotify is running, a card shows what is playing, with buttons for the previous track, play or pause, and the next.
- clockSpread: true
  $name: A card for each monitor
  $description: With more than one monitor the time stays on the main one, the calendar moves to the next and the music to the one after. Off - everything on the main monitor, one under the other.
- iconsDouble: true
  $name: Double-click on the empty desktop hides the icons
  $description: And another double-click brings them back.
- motionAuto: false
  $name: Animations off while a game runs full screen
  $description: While a program has the whole screen to itself (exclusive full screen), SEVENEDGE Motion animates nothing; afterwards it does again.
- musicCover: true
  $name: Cover of the song on the Spotify card
  $description: Looked up on the internet, in Apple's public catalogue of music, by the artist and the title - those two are sent there. Off - no cover, nothing sent.
- searchCommands: true
  $name: Commands in the search bar
  $description: zablokuj, uspij, wyloguj, restart, wylacz, kosz, ikony, animacje, pulpit - and "timer 10" (a kitchen timer, in minutes) and "zabij chrome" (ends a program). The ones that cannot be undone ask for Enter twice.
- searchFiles: true
  $name: Files in the search bar
  $description: The files and folders of the Desktop, Documents and Downloads (two levels deep), found by name from the third letter on.
- calcMoney: true
  $name: Currencies in the search bar
  $description: 100 eur, 250 usd na pln - at the average rate of the National Bank of Poland, fetched from its website when first needed.
- calc: true
  $name: Sums and units in the search bar
  $description: Type 23*17, 15% z 240, sqrt(2), 10 km na mile or 72 f na c - the answer is the first result, and Enter copies it.
- selectionGlass: true
  $name: Glass selection rectangle
  $description: Dragging a selection on the desktop draws a rounded, frosted rectangle that melts away when you let go.
- iconGlass: true
  $name: Glass highlight on desktop icons
  $description: A selected or pointed-at icon on the desktop gets the same rounded sheet of glass instead of Windows' flat blue box.
- menuGlass: false
  $name: Make way for glass menus
  $description: The glass right-click menus themselves are drawn by SEVENEDGE Motion (4.8 or later). They need Windows' own menu animation off, and this keeps it off.
- searchBox: icon
  $name: Search on the taskbar
  $options:
  - icon: Show it as an icon
  - hidden: Hide it (Win+S still opens the launcher)
  - keep: Leave it as it is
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
- logFile: false
  $name: Write a log file on the Desktop
  $description: SEVENEDGE-log.txt - what the launcher saw and did, for reporting problems.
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
#include <commctrl.h>
#include <d2d1.h>
#include <dwrite.h>
#include <winhttp.h>
#include <wincodec.h>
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
    bool  taskbarGlass = true;
    bool  taskbarDock = true;
    bool  selectionGlass = true;
    bool  iconsButton = true;
    bool  desktopClock = true;
    bool  iconsKey = true;
    bool  iconsRemember = true;
    bool  motionSwitch = true;
    bool  clockCalendar = true;
    bool  clockSeconds = false;
    bool  clockMusic = true;
    bool  clockSpread = true;
    bool  calc = true;
    bool  iconsDouble = true, motionAuto = true, musicCover = true;
    bool  searchCommands = true, searchFiles = true, calcMoney = true;
    bool  iconGlass = true;
    bool  menuGlass = true;
    int   searchBox   = 1;          // 1 icon, 0 hidden, -1 leave alone
    float tint[3]     = { 0x1A / 255.0f, 0x1D / 255.0f, 0x27 / 255.0f };
    float tintOpacity = 0.44f;
    float sheen       = 0.11f;
    int   blur        = 28;
    int   iconSize    = 52;
    int   animMs      = 210;
};
Settings g_cfg;
std::atomic<bool> g_logFile{false};      // SEVENEDGE-log.txt on the Desktop, only when asked for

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
    c.takeStart  = Wh_GetIntSetting(L"takeStart") != 0;
    c.takeSearch = Wh_GetIntSetting(L"takeSearch") != 0;
    c.takeRun    = Wh_GetIntSetting(L"takeRun") != 0;
    c.taskbarGlass = Wh_GetIntSetting(L"taskbarGlass") != 0;
    c.taskbarDock  = Wh_GetIntSetting(L"taskbarDock") != 0;
    c.selectionGlass = Wh_GetIntSetting(L"selectionGlass") != 0;
    c.iconsButton    = Wh_GetIntSetting(L"iconsButton") != 0;
    c.desktopClock   = Wh_GetIntSetting(L"desktopClock") != 0;
    c.iconsKey       = Wh_GetIntSetting(L"iconsKey") != 0;
    c.iconsRemember  = Wh_GetIntSetting(L"iconsRemember") != 0;
    c.motionSwitch   = Wh_GetIntSetting(L"motionSwitch") != 0;
    c.clockCalendar  = Wh_GetIntSetting(L"clockCalendar") != 0;
    c.clockSeconds   = Wh_GetIntSetting(L"clockSeconds") != 0;
    c.clockMusic     = Wh_GetIntSetting(L"clockMusic") != 0;
    c.clockSpread    = Wh_GetIntSetting(L"clockSpread") != 0;
    c.calc           = Wh_GetIntSetting(L"calc") != 0;
    c.iconsDouble    = Wh_GetIntSetting(L"iconsDouble") != 0;
    c.motionAuto     = Wh_GetIntSetting(L"motionAuto") != 0;
    c.musicCover     = Wh_GetIntSetting(L"musicCover") != 0;
    c.searchCommands = Wh_GetIntSetting(L"searchCommands") != 0;
    c.searchFiles    = Wh_GetIntSetting(L"searchFiles") != 0;
    c.calcMoney      = Wh_GetIntSetting(L"calcMoney") != 0;
    c.iconGlass      = Wh_GetIntSetting(L"iconGlass") != 0;
    c.menuGlass      = Wh_GetIntSetting(L"menuGlass") != 0;
    {
        WindhawkUtils::StringSetting s = WindhawkUtils::StringSetting::make(L"searchBox");
        c.searchBox = !wcscmp(s.get(), L"keep") ? -1 : !wcscmp(s.get(), L"hidden") ? 0 : 1;
    }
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
    g_logFile.store(Wh_GetIntSetting(L"logFile") != 0);
    g_cfg = c;
}

// Lower case, without the Polish accents, so "lacznosc" finds "Łączność".
std::wstring Fold(const std::wstring& in) {
    std::wstring s = in;
    if (!s.empty())
        LCMapStringEx(LOCALE_NAME_USER_DEFAULT, LCMAP_LOWERCASE, in.c_str(), (int)in.size(),
                      s.data(), (int)s.size(), nullptr, nullptr, 0);
    static const wchar_t from[] = L"\x0105\x0107\x0119\x0142\x0144\x00F3\x015B\x017A\x017C";
    static const wchar_t to[]   = L"acelnoszz";
    for (auto& ch : s)
        for (int i = 0; from[i]; ++i)
            if (ch == from[i]) { ch = to[i]; break; }
    return s;
}

// Everything logged also goes to SEVENEDGE-log.txt on the Desktop (shared
// with SEVENEDGE Motion), so a report can come with what the mod saw.
// Where the log goes: the Desktop as the user sees it - which may live in
// OneDrive rather than in the profile folder.
static bool LogFilePath(wchar_t path[MAX_PATH]) {
    wchar_t raw[MAX_PATH] = {};
    DWORD cb = sizeof(raw) - sizeof(wchar_t);
    path[0] = 0;
    if (RegGetValueW(HKEY_CURRENT_USER,
                     L"Software\\Microsoft\\Windows\\CurrentVersion\\Explorer\\User Shell Folders", L"Desktop",
                     RRF_RT_REG_SZ | RRF_RT_REG_EXPAND_SZ | RRF_NOEXPAND, nullptr, raw, &cb) == ERROR_SUCCESS && raw[0]) {
        const DWORD n = ExpandEnvironmentStringsW(raw, path, MAX_PATH - 24);
        if (n == 0 || n > MAX_PATH - 24) path[0] = 0;
    }
    if (!path[0]) {
        const DWORD n = GetEnvironmentVariableW(L"USERPROFILE", path, MAX_PATH);
        if (n == 0 || n >= MAX_PATH - 40) { path[0] = 0; return false; }
        wcscat(path, L"\\Desktop");
    }
    wcscat(path, L"\\SEVENEDGE-log.txt");
    return true;
}

void FileLog(const wchar_t* text) {
    if (!g_logFile.load()) return;
    static SRWLOCK lock = SRWLOCK_INIT;
    static HANDLE  file = INVALID_HANDLE_VALUE;
    static bool    tried = false;
    AcquireSRWLockExclusive(&lock);
    if (!tried) {
        tried = true;
        wchar_t path[MAX_PATH] = {};
        const DWORD share = FILE_SHARE_READ | FILE_SHARE_WRITE | FILE_SHARE_DELETE;
        if (LogFilePath(path))
            file = CreateFileW(path, FILE_APPEND_DATA, share, nullptr, OPEN_ALWAYS, FILE_ATTRIBUTE_NORMAL, nullptr);
        if (file == INVALID_HANDLE_VALUE) {
            // No Desktop to write to: the temp folder then.
            const DWORD t = GetTempPathW(MAX_PATH, path);
            if (t > 0 && t < MAX_PATH - 24) {
                wcscat(path, L"SEVENEDGE-log.txt");
                file = CreateFileW(path, FILE_APPEND_DATA, share, nullptr, OPEN_ALWAYS, FILE_ATTRIBUTE_NORMAL, nullptr);
            }
        }
    }
    if (file != INVALID_HANDLE_VALUE) {
        SYSTEMTIME st{};
        GetLocalTime(&st);
        wchar_t line[640];
        const int len = _snwprintf(line, 639, L"%02d:%02d:%02d.%03d launcher: %s\r\n",
                                   st.wHour, st.wMinute, st.wSecond, st.wMilliseconds, text);
        if (len > 0) {
            char utf8[2000];
            const int bytes = WideCharToMultiByte(CP_UTF8, 0, line, len, utf8, (int)sizeof(utf8), nullptr, nullptr);
            DWORD written = 0;
            if (bytes > 0) WriteFile(file, utf8, (DWORD)bytes, &written, nullptr);
        }
    }
    ReleaseSRWLockExclusive(&lock);
}

#define SLog(fmt, ...) do {                                         \
        wchar_t sl_[440];                                           \
        _snwprintf(sl_, 439, fmt, ##__VA_ARGS__);                   \
        sl_[439] = 0;                                               \
        Wh_Log(L"%s", sl_);                                         \
        FileLog(sl_);                                               \
    } while (0)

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

// What search finds besides apps: the pages of Settings, and the web.
struct SettingsPage { const wchar_t* name; const wchar_t* uri; const wchar_t* also; };
const SettingsPage kSettingsPages[] = {
    { L"Ekran",                        L"ms-settings:display",                    L"monitor rozdzielczosc skalowanie wyswietlacz" },
    { L"Nocne światło",      L"ms-settings:nightlight",                 L"ekran" },
    { L"Dźwięk",             L"ms-settings:sound",                      L"glosnik mikrofon audio glosnosc" },
    { L"Bluetooth i urządzenia",  L"ms-settings:bluetooth",                  L"sluchawki" },
    { L"Drukarki i skanery",           L"ms-settings:printers",                   L"" },
    { L"Mysz",                         L"ms-settings:mousetouchpad",              L"kursor" },
    { L"Pisanie",                      L"ms-settings:typing",                     L"klawiatura" },
    { L"Wi-Fi",                        L"ms-settings:network-wifi",               L"wifi siec internet" },
    { L"Ethernet",                     L"ms-settings:network-ethernet",           L"siec kabel" },
    { L"Sieć i Internet",         L"ms-settings:network-status",             L"" },
    { L"VPN",                          L"ms-settings:network-vpn",                L"siec" },
    { L"Personalizacja",               L"ms-settings:personalization",            L"wyglad" },
    { L"Tło pulpitu",             L"ms-settings:personalization-background", L"tapeta" },
    { L"Kolory",                       L"ms-settings:colors",                     L"ciemny motyw akcent" },
    { L"Motywy",                       L"ms-settings:themes",                     L"" },
    { L"Ekran blokady",                L"ms-settings:lockscreen",                 L"" },
    { L"Czcionki",                     L"ms-settings:fonts",                      L"" },
    { L"Pasek zadań",             L"ms-settings:taskbar",                    L"" },
    { L"Aplikacje i funkcje",          L"ms-settings:appsfeatures",               L"odinstaluj programy" },
    { L"Aplikacje domyślne",      L"ms-settings:defaultapps",                L"przegladarka" },
    { L"Autostart",                    L"ms-settings:startupapps",                L"uruchamianie" },
    { L"Windows Update",               L"ms-settings:windowsupdate",              L"aktualizacje" },
    { L"Zabezpieczenia Windows",       L"ms-settings:windowsdefender",            L"antywirus defender" },
    { L"Rozwiązywanie problemów", L"ms-settings:troubleshoot",          L"" },
    { L"Zasilanie i uśpienie",    L"ms-settings:powersleep",                 L"" },
    { L"Pamięć",             L"ms-settings:storagesense",               L"dysk miejsce" },
    { L"Powiadomienia",                L"ms-settings:notifications",              L"" },
    { L"Wielozadaniowość",   L"ms-settings:multitasking",               L"przyciaganie okien" },
    { L"Schowek",                      L"ms-settings:clipboard",                  L"" },
    { L"Data i godzina",               L"ms-settings:dateandtime",                L"czas zegar" },
    { L"Język",                   L"ms-settings:regionlanguage",             L"region" },
    { L"Konta",                        L"ms-settings:yourinfo",                   L"uzytkownik" },
    { L"Opcje logowania",              L"ms-settings:signinoptions",              L"haslo pin" },
    { L"Prywatność",         L"ms-settings:privacy",                    L"" },
    { L"Tryb gry",                     L"ms-settings:gaming-gamemode",            L"gry" },
    { L"Informacje o systemie",        L"ms-settings:about",                      L"komputer wersja" },
};

void AppendExtras(AppList& list) {
    for (const SettingsPage& p : kSettingsPages) {
        App a;
        a.kind   = 1;
        a.name   = p.name;
        a.fold   = Fold(a.name);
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
        static const struct { const wchar_t* name; const wchar_t* also; const wchar_t* what; } kCommands[] = {
            { L"Zablokuj komputer", L"lock blokada", L"lock" },
            { L"U\u015Bpij komputer", L"sleep spij", L"sleep" },
            { L"Wyloguj", L"logout wylogowanie", L"logoff" },
            { L"Uruchom ponownie komputer", L"restart reboot", L"restart" },
            { L"Wy\u0142\u0105cz komputer", L"shutdown zamknij", L"off" },
            { L"Opr\u00F3\u017Cnij kosz", L"recycle bin smieci", L"bin" },
            { L"Ukryj lub poka\u017C ikony pulpitu", L"desktop icons", L"icons" },
            { L"Wy\u0142\u0105cz lub w\u0142\u0105cz animacje", L"motion animations", L"motion" },
            { L"Poka\u017C pulpit", L"desktop minimalizuj wszystko", L"desk" },
        };
        for (const auto& c : kCommands) {
            App a;
            a.kind   = 5;
            a.name   = c.name;
            a.fold   = Fold(a.name) + L" " + c.also;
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
constexpr UINT WM_APP_COVER  = WM_APP + 7;      // a cover has come (or has not)
constexpr UINT WM_APP_ICONS  = WM_APP + 5;      // the button on the taskbar was clicked
constexpr UINT WM_APP_SELEND = WM_APP + 4;      // lParam: RECT* (screen) - a selection was let go of

std::atomic<HWND> g_wnd{nullptr};               // read by the hooks
std::atomic<bool> g_motionOff{false};           // the animations are switched off (the button on the taskbar)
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

Com<ID2D1Factory>        g_d2d;
Com<IDWriteFactory>      g_dw;
Com<ID2D1DCRenderTarget> g_rt;
Com<ID2D1SolidColorBrush> g_brush;
Com<ID2D1Bitmap>         g_back;                // the blurred screen
Com<IDWriteTextFormat>   g_fSearch, g_fLabel, g_fHint, g_fHintMid, g_fGlyph, g_fBig;
float g_formatScale = 0.0f;

// The places every Start menu keeps within reach.
struct Place { const wchar_t* glyph; const wchar_t* name; const wchar_t* run; };
const Place kPlaces[6] = {
    { L"\xEC50", L"Eksplorator plik\x00F3w", L"explorer.exe" },
    { L"\xE8A5", L"Dokumenty", L"shell:Personal" },
    { L"\xE896", L"Pobrane", L"shell:Downloads" },
    { L"\xE91B", L"Obrazy", L"shell:My Pictures" },
    { L"\xE713", L"Ustawienia", L"ms-settings:" },
    { L"\xE9D9", (L"Mened\x017C" L"er zada\x0144"), L"taskmgr.exe" },
};
const wchar_t* const kPowerGlyph[4] = { L"\xE72E", L"\xE708", L"\xE72C", L"\xE7E8" };
const wchar_t* const kPowerName[4]  = { L"Zablokuj", L"U\x015Bpij", L"Uruchom ponownie", (L"Wy\x0142\x0105" L"cz") };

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
// From the internet: exchange rates, and the covers of songs
// -----------------------------------------------------------------------------
// Two things are fetched, each on a thread of its own and only when asked
// for: the table of average exchange rates of the National Bank of Poland
// (when a sum of money is typed into the search bar), and the cover of the
// song Spotify is playing (looked up by artist and title in Apple's public
// catalogue - the names are sent there, nothing else).

bool HttpGet(const std::wstring& url, std::string& out, size_t cap) {
    out.clear();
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
    bool ok = false;
    if (r && WinHttpSendRequest(r, WINHTTP_NO_ADDITIONAL_HEADERS, 0, WINHTTP_NO_REQUEST_DATA, 0, 0, 0) &&
        WinHttpReceiveResponse(r, nullptr)) {
        DWORD status = 0, len = sizeof(status);
        WinHttpQueryHeaders(r, WINHTTP_QUERY_STATUS_CODE | WINHTTP_QUERY_FLAG_NUMBER, WINHTTP_HEADER_NAME_BY_INDEX,
                            &status, &len, WINHTTP_NO_HEADER_INDEX);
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
    if (r) WinHttpCloseHandle(r);
    if (c) WinHttpCloseHandle(c);
    WinHttpCloseHandle(s);
    return ok;
}

HANDLE g_netThread[2] = {};             // 0 the rates, 1 a cover; joined when the mod goes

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

// --- the cover of what is playing
struct Cover {
    SRWLOCK lock = SRWLOCK_INIT;
    std::vector<UINT32> px;             // premultiplied BGRA
    int w = 0, h = 0;
    std::wstring have, want, tried;     // "artist\ntitle": of the picture held, wanted, last looked for
    std::atomic<bool> busy{false};
} g_cover;

bool DecodeImage(const std::string& bytes, std::vector<UINT32>& px, int& w, int& h) {
    Com<IWICImagingFactory> wic;
    if (FAILED(CoCreateInstance(CLSID_WICImagingFactory, nullptr, CLSCTX_INPROC_SERVER, IID_IWICImagingFactory,
                                (void**)&wic)) || !wic.p) return false;
    Com<IWICStream> stream;
    if (FAILED(wic->CreateStream(&stream)) || !stream.p ||
        FAILED(stream->InitializeFromMemory((BYTE*)bytes.data(), (DWORD)bytes.size()))) return false;
    Com<IWICBitmapDecoder> dec;
    if (FAILED(wic->CreateDecoderFromStream(stream, nullptr, WICDecodeMetadataCacheOnDemand, &dec)) || !dec.p) return false;
    Com<IWICBitmapFrameDecode> frame;
    if (FAILED(dec->GetFrame(0, &frame)) || !frame.p) return false;
    Com<IWICFormatConverter> conv;
    if (FAILED(wic->CreateFormatConverter(&conv)) || !conv.p ||
        FAILED(conv->Initialize(frame, GUID_WICPixelFormat32bppPBGRA, WICBitmapDitherTypeNone, nullptr, 0.0,
                                WICBitmapPaletteTypeCustom))) return false;
    UINT cw = 0, ch = 0;
    if (FAILED(conv->GetSize(&cw, &ch)) || cw < 8 || ch < 8 || cw > 2048 || ch > 2048) return false;
    px.resize((size_t)cw * ch);
    if (FAILED(conv->CopyPixels(nullptr, cw * 4, (UINT)(px.size() * 4), (BYTE*)px.data()))) return false;
    w = (int)cw;
    h = (int)ch;
    return true;
}

std::wstring UrlEncode(const std::wstring& text);

DWORD WINAPI CoverProc(void*) {
    AcquireSRWLockShared(&g_cover.lock);
    const std::wstring key = g_cover.want;
    ReleaseSRWLockShared(&g_cover.lock);
    std::wstring term = key;
    for (auto& ch : term) if (ch == L'\n') ch = L' ';
    std::vector<UINT32> px;
    int w = 0, h = 0;
    std::string body, image;
    if (!key.empty() && HttpGet(L"https://itunes.apple.com/search?entity=song&limit=1&term=" + UrlEncode(term), body, 200000)) {
        const size_t at = body.find("\"artworkUrl100\":\"");
        const size_t end = at == std::string::npos ? at : body.find('"', at + 17);
        if (end != std::string::npos) {
            std::string url = body.substr(at + 17, end - at - 17);
            for (size_t i; (i = url.find("\\/")) != std::string::npos; ) url.erase(i, 1);
            if (const size_t size = url.rfind("100x100"); size != std::string::npos) url.replace(size, 7, "400x400");
            if (url.compare(0, 8, "https://") == 0 && HttpGet(std::wstring(url.begin(), url.end()), image, 1500000)) {
                const HRESULT co = CoInitializeEx(nullptr, COINIT_MULTITHREADED);
                if (!DecodeImage(image, px, w, h)) px.clear();
                if (SUCCEEDED(co)) CoUninitialize();
            }
        }
    }
    AcquireSRWLockExclusive(&g_cover.lock);
    g_cover.tried = key;
    if (!px.empty()) { g_cover.px.swap(px); g_cover.w = w; g_cover.h = h; g_cover.have = key; }
    ReleaseSRWLockExclusive(&g_cover.lock);
    g_cover.busy = false;
    if (HWND wnd = g_wnd.load()) PostMessageW(wnd, WM_APP_COVER, 0, 0);
    return 0;
}

// Asks for the cover of this song, unless it is held or was looked for already.
void WantCover(const std::wstring& artist, const std::wstring& title) {
    if (title.empty()) return;
    const std::wstring key = artist + L"\n" + title;
    AcquireSRWLockExclusive(&g_cover.lock);
    const bool need = g_cover.have != key && g_cover.tried != key;
    if (need) g_cover.want = key;
    ReleaseSRWLockExclusive(&g_cover.lock);
    if (need && !g_cover.busy.exchange(true)) StartNetThread(1, CoverProc, g_cover.busy);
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
    if (secs <= 0) { SLog(L"timer: stopped"); return; }
    g_timerSecs = secs;
    g_timerEnd = Now() + secs;
    SetTimer(w, 4, (UINT)secs * 1000u, nullptr);
    SLog(L"timer: set for %d s", secs);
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
    wcscpy(nid.szTip, L"SEVENEDGE - minutnik");
    wcscpy(nid.szInfoTitle, L"Minutnik");
    WCHAR len[24] = L"";
    TimerText(g_timerSecs, len);
    _snwprintf(nid.szInfo, 255, L"Czas minął (%s).", len);
    nid.dwInfoFlags = NIIF_INFO;
    Shell_NotifyIconW(NIM_ADD, &nid);
    SetTimer(w, 5, 15000, nullptr);     // the icon goes again
    SLog(L"timer: time is up");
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

    double Number() {
        Skip();
        if (!iswdigit(*p) && !((*p == L'.' || *p == L',') && iswdigit(p[1]))) return Fail();
        double v = 0.0;
        while (iswdigit(*p)) v = v * 10.0 + (*p++ - L'0');
        if ((*p == L'.' || *p == L',') && iswdigit(p[1])) {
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

// Ten significant digits, a decimal comma; `grouped` with thin gaps between the thousands.
std::wstring Figure(double v, bool grouped) {
    if (std::fabs(v) < 1e-12) v = 0.0;
    WCHAR b[64] = L"";
    _snwprintf(b, 63, L"%.10g", v);
    std::wstring t = b;
    const bool plain = t.find(L'e') == std::wstring::npos;
    for (auto& ch : t) if (ch == L'.') ch = L',';
    if (!grouped || !plain) return t;
    size_t end = t.find(L',');
    if (end == std::wstring::npos) end = t.size();
    const size_t start = !t.empty() && t[0] == L'-' ? 1 : 0;
    for (size_t i = end; i > start + 3; ) { i -= 3; t.insert(i, 1, (wchar_t)0x00A0); }
    return t;
}

struct Unit { const wchar_t* names; int dim; double k, add; const wchar_t* shown; const wchar_t* other; };
// k and add bring a value to the base unit of its kind: base = value * k + add.
constexpr Unit kUnits[] = {
    { L"mm",                            1, 0.001,       0, L"mm",   L"cal" },
    { L"cm",                            1, 0.01,        0, L"cm",   L"cal" },
    { L"m metr metry metrow",           1, 1.0,         0, L"m",    L"ft" },
    { L"km",                            1, 1000.0,      0, L"km",   L"mi" },
    { L"cal cale cali in inch \"",      1, 0.0254,      0, L"cali", L"cm" },
    { L"ft stopa stopy stop '",         1, 0.3048,      0, L"ft",   L"m" },
    { L"yd jard jardy jardow",          1, 0.9144,      0, L"yd",   L"m" },
    { L"mi mila mile mil",              1, 1609.344,    0, L"mil",  L"km" },
    { L"mg",                            2, 1e-6,        0, L"mg",   L"g" },
    { L"g gram gramy gramow",           2, 0.001,       0, L"g",    L"oz" },
    { L"dag deko",                      2, 0.01,        0, L"dag",  L"g" },
    { L"kg kilo",                       2, 1.0,         0, L"kg",   L"lb" },
    { L"t tona tony ton",               2, 1000.0,      0, L"t",    L"kg" },
    { L"lb lbs funt funty funtow",      2, 0.45359237,  0, L"lb",   L"kg" },
    { L"oz uncja uncje uncji",          2, 0.028349523125, 0, L"oz", L"g" },
    { L"ml",                            3, 0.001,       0, L"ml",   L"l" },
    { L"l litr litry litrow",           3, 1.0,         0, L"l",    L"gal" },
    { L"gal galon galony galonow",      3, 3.785411784, 0, L"gal",  L"l" },
    { L"c °c celsjusza",           4, 1.0,         273.15, L"°C", L"f" },
    { L"f °f fahrenheita",         4, 5.0 / 9.0,   255.3722222222222, L"°F", L"c" },
    { L"k kelwin kelwinow",             4, 1.0,         0, L"K",    L"c" },
    { L"b bajt bajty bajtow",           5, 1.0,         0, L"B",    L"kb" },
    { L"kb",                            5, 1024.0,      0, L"KB",   L"mb" },
    { L"mb",                            5, 1048576.0,   0, L"MB",   L"gb" },
    { L"gb",                            5, 1073741824.0, 0, L"GB",  L"mb" },
    { L"tb",                            5, 1099511627776.0, 0, L"TB", L"gb" },
    { L"s sek sekund sekundy",          6, 1.0,         0, L"s",    L"min" },
    { L"min minut minuty",              6, 60.0,        0, L"min",  L"h" },
    { L"h godz godzin godziny",         6, 3600.0,      0, L"h",    L"min" },
    { L"d dni dzien doba doby",         6, 86400.0,     0, L"dni",  L"h" },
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
    shown = L"= " + Figure(rounded, true) + L" " + to->shown;
    copy  = Figure(rounded, false);
    return said ? 1 : 2;
}

// Two decimals, a decimal comma, thin gaps between the thousands if `grouped`.
std::wstring MoneyFigure(double v, bool grouped) {
    WCHAR b[64] = L"";
    _snwprintf(b, 63, L"%.2f", v);
    std::wstring t = b;
    for (auto& ch : t) if (ch == L'.') ch = L',';
    if (!grouped) return t;
    const size_t end = t.find(L',');
    const size_t start = !t.empty() && t[0] == L'-' ? 1 : 0;
    for (size_t i = end == std::wstring::npos ? t.size() : end; i > start + 3; ) { i -= 3; t.insert(i, 1, (wchar_t)0x00A0); }
    return t;
}

// The currency a word names: its three-letter code, or nothing.
std::wstring CurrencyOf(const std::wstring& word) {
    static const struct { const wchar_t* names; const wchar_t* code; } kNames[] = {
        { L"zl pln zloty zlote zlotych zlotowek", L"PLN" }, { L"eur euro €", L"EUR" },
        { L"usd dolar dolary dolarow $", L"USD" },           { L"gbp", L"GBP" },
        { L"chf frank franki frankow", L"CHF" },             { L"czk korona korony koron", L"CZK" },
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
    return code;
}

// "100 eur", "250 usd na pln", "1500 zl w euro" - at the National Bank of Poland's average rate.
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
    const std::wstring to = said ? CurrencyOf(next) : std::wstring(from == L"PLN" ? L"EUR" : L"PLN");
    if (to.empty() || to == from) return 0;
    const double a = RateOf(from), b = RateOf(to);
    if (a <= 0.0 || b <= 0.0) return 0;           // not known, or the table is still on its way
    const double out = v * a / b;
    const std::wstring unit = to == L"PLN" ? L"zł" : to;
    shown = L"= " + MoneyFigure(out, true) + L" " + unit + L"   ·   kurs NBP";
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
            shown  = std::wstring(L"Minutnik: zostało ") + left + L" - zatrzymać?";
            action = L"timer:0";
            return 1;
        }
        Sum num;
        num.p = rest;
        double v = num.Number();
        if (!num.ok) return 0;
        num.Skip();
        const std::wstring unit = num.p;
        if (unit.empty() || unit == L"m" || unit == L"min" || unit == L"minut" || unit == L"minuty") v *= 60.0;
        else if (unit == L"h" || unit == L"godz" || unit == L"godzin" || unit == L"godziny") v *= 3600.0;
        else if (unit != L"s" && unit != L"sek" && unit != L"sekund") return 0;
        if (v < 1.0 || v > 86400.0) return 0;
        WCHAR len[24] = L"";
        TimerText((int)(v + 0.5), len);
        shown = std::wstring(L"Minutnik na ") + len + (running ? L" (zastąpi obecny)" : L"");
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
        _snwprintf(text, 159, L"Zakończ %s%s", name.c_str(), count > 1 ? L" (wszystkie)" : L"");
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
    SLog(L"search: ended %d of %s", ended, exe.c_str());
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
            g_apps[g_run].name   = L"Uruchom: " + g_query;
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
            g_apps[g_run].name   = L"Uruchom: " + g_query;
            g_apps[g_run].target = command;
            g_view.push_back(g_run);
        }
        if (web) {
            g_apps[g_web].name = L"Szukaj w internecie: " + g_query;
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
        Text(g_runMode ? L"Uruchom" : L"Szukaj", g_fBig, st, D2D1::ColorF(1, 1, 1, 0.42f));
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
        Text(g_appsLoaded ? L"Brak wynik\u00F3w" : L"Wczytuj\u0119 aplikacje\u2026", g_fSearch,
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
        Text(ask ? app.name + L"  \u2014  Enter jeszcze raz" : app.name, g_fSearch,
             D2D1::RectF(ix + L.icon + 14.0f * s, top, row.right - 112.0f * s, top + L.rowH),
             ask ? D2D1::ColorF(1.0f, 0.77f, 0.36f, 1.0f) : D2D1::ColorF(1, 1, 1, 0.95f));
        // On the right, in small letters: what kind of thing this is.
        const wchar_t* kind = app.kind == 1 ? L"Ustawienia" : app.kind == 2 ? L"Internet"
                            : app.kind == 3 ? L"Polecenie"
                            : app.kind == 4 ? (!app.target.compare(0, 6, L"timer:") ? L"Enter ustawia" :
                                               !app.target.compare(0, 5, L"kill:") ? L"Enter ko\u0144czy" : L"Enter kopiuje")
                            : app.kind == 5 ? L"Polecenie" : app.kind == 6 ? (app.tier ? L"Folder" : L"Plik") : L"Aplikacja";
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
        Text(L"Szukaj aplikacji", g_fSearch, st, D2D1::ColorF(1, 1, 1, 0.50f));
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
        Text(L"Wczytuj\x0119 aplikacje\x2026", g_fHint,
             D2D1::RectF(L.gridL, L.gridT, p.right, L.gridT + 40.0f * s), D2D1::ColorF(1, 1, 1, 0.6f));
    } else if (g_view.empty()) {
        Text(L"Brak wynik\x00F3w", g_fHint,
             D2D1::RectF(L.gridL, L.gridT, p.right, L.gridT + 40.0f * s), D2D1::ColorF(1, 1, 1, 0.6f));
    }
    g_rt->PushAxisAlignedClip(D2D1::RectF(p.left, L.gridT, p.right, L.gridT + L.gridH),
                              D2D1_ANTIALIAS_MODE_ALIASED);
    for (const Row& row : g_rows) {
        const float top = L.gridT + row.y - g_scroll;
        if (top + row.h < L.gridT || top > L.gridT + L.gridH) continue;
        if (row.kind != 0) {
            Text(row.kind == 1 ? L"Przypi\x0119te i cz\x0119sto u\x017Cywane" : L"Wszystkie aplikacje", g_fHint,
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
    if (g_armed >= 0)            hint = std::wstring(L"Jeszcze raz: ") + kPowerName[g_armed];
    else if (g_hoverPower >= 0)  hint = kPowerName[g_hoverPower];
    else if (g_hoverPlace >= 0)  hint = kPlaces[g_hoverPlace].name;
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
    if (GetForegroundWindow() != wnd) {
        // Refused. Borrowing the input state of whoever has the foreground
        // is the other way that is allowed to work.
        const DWORD other = GetWindowThreadProcessId(GetForegroundWindow(), nullptr);
        const DWORD mine  = GetCurrentThreadId();
        if (other && other != mine && AttachThreadInput(mine, other, TRUE)) {
            SetForegroundWindow(wnd);
            AttachThreadInput(mine, other, FALSE);
        }
        if (GetForegroundWindow() != wnd) SLog(L"launcher: could not take the keyboard - click it to type");
    }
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
    SLog(L"run: could not run what was typed (%u)", GetLastError());
    return false;
}

void ToggleIcons();
void ToggleMotion();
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
    else if (what == L"icons")   ToggleIcons();
    else if (what == L"motion")  ToggleMotion();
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
        target = L"https://www.google.com/search?q=" + UrlEncode(g_query);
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
    if (!ShellExecuteExW(&sei)) SLog(L"launch failed (%u): %s", GetLastError(), target.c_str());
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

void ApplyTaskbarGlass();
void ApplySearchBox(bool restore);
void StartSelectionFade(const RECT& rc);
void HookMenus(bool on);
void ToggleIcons();
void ToggleMotion();
void PlaceIconsButton();
void ClockCoverCame();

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

    case WM_APP_ICONS:
        if (wp == 1) ToggleMotion();
        else         ToggleIcons();
        return 0;

    case WM_APP_RATES:                  // a sum of money may be waiting for them
        if (g_shown && L.spot && !g_query.empty()) {
            const int sel = g_sel;
            Refilter();
            g_sel = std::min(sel, std::max(0, (int)g_view.size() - 1));
            Render();
        }
        return 0;

    case WM_APP_COVER:
        ClockCoverCame();
        return 0;

    case WM_APP_APPS: {
        AppList* list = (AppList*)lp;
        // A listing that came back empty is a listing that failed: what is
        // already here is better than nothing.
        if (CountApps(*list) == 0 && CountApps(g_apps) > 0) {
            delete list;
            SLog(L"apps: the new listing was empty - keeping the previous %d", CountApps(g_apps));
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
        SLog(L"apps: %d listed", CountApps(g_apps));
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

    case WM_APP_SELEND: {
        RECT* rc = (RECT*)lp;
        if (rc) { if (g_cfg.selectionGlass) StartSelectionFade(*rc); delete rc; }
        return 0;
    }

    case WM_APP_RELOAD:
        if (!g_cfg.motionSwitch && g_motionOff.load()) ToggleMotion();     // its switch is gone: on again
        PlaceIconsButton();
        HookMenus(g_cfg.menuGlass);
        if (g_shown) Hide();
        ApplyTaskbarGlass();
        ApplySearchBox(false);
        g_fSearch.reset();              // sizes may have changed
        g_appsAt = 0.0;                 // so may the icon size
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

    case WM_CLOSE:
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

// Messages on their way to the taskbar and to the desktop: the search hotkey,
// clicks on the search box, and - when ShowStartView could not be hooked -
// the Windows key and the Start button, the way Open-Shell takes them.
HHOOK g_trayHook = nullptr, g_progHook = nullptr;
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

// The search on the taskbar as an icon is a TrayButton - as is Task View,
// which comes after it and is told apart by its name.
std::atomic<bool> g_searchIsIcon{false};

bool IsSearchButton(HWND wnd) {
    if (!g_searchIsIcon.load()) return false;
    WCHAR cls[32] = {};
    GetClassNameW(wnd, cls, 32);
    if (_wcsicmp(cls, L"TrayButton")) return false;
    WCHAR name[80] = {};
    GetWindowTextW(wnd, name, 80);
    if (wcsstr(name, L"Task") || wcsstr(name, L"zada") || wcsstr(name, L"Zada")) return false;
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
HHOOK g_keyHook = nullptr;

LRESULT CALLBACK KeyProc(int code, WPARAM wp, LPARAM lp) {
    static bool held = false;
    // Win+Shift+D: the desktop's icons, hidden or shown.
    static bool heldIcons = false;
    if (code == HC_ACTION && g_cfg.iconsKey) {
        const KBDLLHOOKSTRUCT* k = (const KBDLLHOOKSTRUCT*)lp;
        if (k->vkCode == 'D' && !(k->flags & LLKHF_INJECTED)) {
            const bool down  = wp == WM_KEYDOWN || wp == WM_SYSKEYDOWN;
            const bool win   = ((GetAsyncKeyState(VK_LWIN) | GetAsyncKeyState(VK_RWIN)) & 0x8000) != 0;
            const bool shift = (GetAsyncKeyState(VK_SHIFT) & 0x8000) != 0;
            const bool other = ((GetAsyncKeyState(VK_CONTROL) | GetAsyncKeyState(VK_MENU)) & 0x8000) != 0;
            HWND to = g_wnd.load();
            if (win && shift && !other && to) {
                if (down && !heldIcons) {
                    heldIcons = true;
                    keybd_event(0xE8, 0, 0, 0);             // so that letting go of Win does not open Start
                    keybd_event(0xE8, 0, KEYEVENTF_KEYUP, 0);
                    PostMessageW(to, WM_APP_ICONS, 0, 0);
                }
                if (!down) heldIcons = false;
                return 1;
            }
            if (!down) heldIcons = false;
        }
    }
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

// The button that hides the icons is made by the taskbar's own thread, when
// asked to with this message. (Made by the launcher's thread instead, as a
// window inside the taskbar, it tied the two threads' keyboard focus together
// - and the launcher, opened from the Windows key, sometimes closed again at
// once.)
UINT g_iconsMsg = 0;
void PlaceIconsButtonOnTray(HWND tray);

// A double-click on the desktop where there is no icon: the icons, hidden or
// shown. With the icons shown it comes to their list; with them hidden, to
// the window the list lies in (which may know of single clicks only: two of
// those, close together in time and place, are taken for one). Desktop thread.
void DesktopClick(const MSG* m) {
    WCHAR cls[32] = {};
    if (!GetClassNameW(m->hwnd, cls, 32)) return;
    HWND to = g_wnd.load();
    if (!to) return;
    if (!wcscmp(cls, L"SysListView32")) {
        if (m->message != WM_LBUTTONDBLCLK) return;
        WCHAR parent[32] = {};
        HWND view = GetParent(m->hwnd);
        if (!view || !GetClassNameW(view, parent, 32) || wcscmp(parent, L"SHELLDLL_DefView")) return;
        HWND top = GetParent(view);
        if (!top || !GetClassNameW(top, parent, 32) || (wcscmp(parent, L"Progman") && wcscmp(parent, L"WorkerW"))) return;
        LVHITTESTINFO ht{};
        ht.pt.x = GET_X_LPARAM(m->lParam);
        ht.pt.y = GET_Y_LPARAM(m->lParam);
        if (SendMessageW(m->hwnd, LVM_HITTEST, 0, (LPARAM)&ht) != -1) return;       // on an icon: that is to open it
        PostMessageW(to, WM_APP_ICONS, 0, 0);
        return;
    }
    if (wcscmp(cls, L"SHELLDLL_DefView") && wcscmp(cls, L"Progman") && wcscmp(cls, L"WorkerW")) return;
    static HWND  lastWnd = nullptr;
    static DWORD lastTime = 0;
    static POINT lastPt{};
    const POINT pt{ GET_X_LPARAM(m->lParam), GET_Y_LPARAM(m->lParam) };
    const bool second = m->message == WM_LBUTTONDBLCLK ||
                        (lastWnd == m->hwnd && m->time - lastTime <= GetDoubleClickTime() &&
                         std::abs(pt.x - lastPt.x) <= 4 && std::abs(pt.y - lastPt.y) <= 4);
    lastWnd  = second ? nullptr : m->hwnd;
    lastTime = m->time;
    lastPt   = pt;
    if (second) PostMessageW(to, WM_APP_ICONS, 0, 0);
}

LRESULT CALLBACK ShellMsgProc(int code, WPARAM wp, LPARAM lp) {
    static bool eatUp = false;
    if (code == HC_ACTION && wp == PM_REMOVE && lp && g_cfg.iconsDouble &&
        (((MSG*)lp)->message == WM_LBUTTONDBLCLK || ((MSG*)lp)->message == WM_LBUTTONDOWN))
        DesktopClick((MSG*)lp);
    if (code == HC_ACTION && wp == PM_REMOVE && lp && g_iconsMsg && ((MSG*)lp)->message == g_iconsMsg) {
        WCHAR cls[32] = {};
        if (GetClassNameW(((MSG*)lp)->hwnd, cls, 32) && !wcscmp(cls, L"Shell_TrayWnd"))
            PlaceIconsButtonOnTray(((MSG*)lp)->hwnd);
    }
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

// The taskbar may not exist yet when Explorer is only just starting.
void HookShellThreads() {
    if (g_trayHook) return;
    HWND tray = FindWindowW(L"Shell_TrayWnd", nullptr);
    DWORD pid = 0;
    const DWORD tid = tray ? GetWindowThreadProcessId(tray, &pid) : 0;
    if (!tid || pid != GetCurrentProcessId()) return;
    g_tray = tray;
    g_trayHook = SetWindowsHookExW(WH_GETMESSAGE, ShellMsgProc, nullptr, tid);
    HWND prog = FindWindowW(L"Progman", nullptr);
    DWORD ppid = 0;
    const DWORD ptid = prog ? GetWindowThreadProcessId(prog, &ppid) : 0;
    if (ptid && ppid == GetCurrentProcessId() && ptid != tid)
        g_progHook = SetWindowsHookExW(WH_GETMESSAGE, ShellMsgProc, nullptr, ptid);
    SLog(L"shell: taskbar %s, desktop %s; Start is taken %s",
           g_trayHook ? L"hooked" : L"NOT hooked", g_progHook ? L"hooked" : L"not hooked (same thread or absent)",
           g_symbolRoute ? L"at ShowStartView" : L"from the shell's messages");
}

// -----------------------------------------------------------------------------
// The taskbar: the same glass as the panel
// -----------------------------------------------------------------------------
// Explorer tells the compositor how to draw the taskbar through one call, and
// makes it again whenever something changes. The call is caught, and for a
// taskbar our own answer is given instead: blur behind, with the panel's
// tint. Nothing has to be re-applied on a timer.

struct AccentPolicy { int state; int flags; DWORD color; int animation; };
struct CompositionData { int attribute; void* data; SIZE_T size; };
using SetWca_t = BOOL(WINAPI*)(HWND, CompositionData*);
SetWca_t SetWca_Original;

bool IsTaskbar(HWND wnd) {
    WCHAR cls[40] = {};
    GetClassNameW(wnd, cls, 40);
    return !wcscmp(cls, L"Shell_TrayWnd") || !wcscmp(cls, L"Shell_SecondaryTrayWnd");
}

AccentPolicy GlassPolicy() {
    const Settings c = g_cfg;
    const DWORD a = (DWORD)std::clamp((int)std::lround(c.tintOpacity * 255.0f), 1, 255);
    // A shade lighter than the panel's tint: the panel has a sheen and a
    // bright edge to read as glass, the taskbar has only its colour.
    const auto lift = [](float v) { return (DWORD)std::lround((v + (1.0f - v) * 0.20f) * 255.0f); };
    const DWORD r = lift(c.tint[0]), g = lift(c.tint[1]), b = lift(c.tint[2]);
    // 4: acrylic blur behind; flags 2: the colour below is the tint (AABBGGRR).
    return AccentPolicy{ 4, 2, (a << 24) | (b << 16) | (g << 8) | r, 0 };
}

BOOL WINAPI SetWca_Hook(HWND wnd, CompositionData* d) {
    if (g_cfg.taskbarGlass && d && d->attribute == 19 && d->data && d->size >= sizeof(AccentPolicy) &&
        IsTaskbar(wnd)) {
        static std::atomic<int> seen{0};
        if (seen.fetch_add(1) < 3)
            SLog(L"taskbar: Explorer set its look (state %d) - answered with glass", ((AccentPolicy*)d->data)->state);
        AccentPolicy p = GlassPolicy();
        CompositionData mine{ 19, &p, sizeof(p) };
        return SetWca_Original(wnd, &mine);
    }
    return SetWca_Original(wnd, d);
}

void ForEachTaskbar(void (*fn)(HWND)) {
    if (HWND t = FindWindowW(L"Shell_TrayWnd", nullptr)) fn(t);
    for (HWND t = nullptr; (t = FindWindowExW(nullptr, t, L"Shell_SecondaryTrayWnd", nullptr)) != nullptr;) fn(t);
}

// Rounded corners and a little room at the ends, so the taskbar is a bar of
// the same glass as the panel rather than a strip across the screen. The
// bottom edge is left alone: the lines that mark running apps live there.
void ShapeTaskbar(HWND t) {
    static HWND  shaped[8] = {};
    static SIZE  size[8] = {};
    RECT rc{};
    if (!GetWindowRect(t, &rc)) return;
    const int w = rc.right - rc.left, h = rc.bottom - rc.top;
    int slot = -1;
    for (int i = 0; i < 8; ++i) if (shaped[i] == t) slot = i;
    if (!g_cfg.taskbarDock) {
        if (slot >= 0) { SetWindowRgn(t, nullptr, TRUE); shaped[slot] = nullptr; }
        return;
    }
    HRGN have = CreateRectRgn(0, 0, 0, 0);
    const bool hasRegion = GetWindowRgn(t, have) > NULLREGION;      // Explorer may have dropped ours
    DeleteObject(have);
    if (slot >= 0 && size[slot].cx == w && size[slot].cy == h && hasRegion) return;
    if (slot < 0) for (int i = 0; i < 8 && slot < 0; ++i) if (!shaped[i] || !IsWindow(shaped[i])) slot = i;
    if (slot < 0) return;
    UINT dpi = GetDpiForWindow(t);
    if (!dpi) dpi = 96;
    const int m = MulDiv(8, (int)dpi, 96), r = MulDiv(11, (int)dpi, 96), top = MulDiv(2, (int)dpi, 96);
    HRGN rgn = w >= h ? CreateRoundRectRgn(m, top, w - m + 1, h + 1, 2 * r, 2 * r)
                      : CreateRoundRectRgn(top, m, w + 1, h - m + 1, 2 * r, 2 * r);
    const bool ok = rgn && SetWindowRgn(t, rgn, TRUE);
    if (ok) { shaped[slot] = t; size[slot] = SIZE{ w, h }; }
    else if (rgn) DeleteObject(rgn);
    static bool said = false;
    if (!said) { said = true; SLog(L"taskbar: %s, %dx%d", ok ? L"given its rounded shape" : L"would not take a shape", w, h); }
}

// Another program that restyles the taskbar wins over this mod: it makes its
// calls from its own process, after ours.
bool ProcessRunning(const wchar_t* exe) {
    HANDLE snap = CreateToolhelp32Snapshot(TH32CS_SNAPPROCESS, 0);
    if (snap == INVALID_HANDLE_VALUE) return false;
    PROCESSENTRY32W pe{};
    pe.dwSize = sizeof(pe);
    bool found = false;
    if (Process32FirstW(snap, &pe)) {
        do {
            if (!_wcsicmp(pe.szExeFile, exe)) { found = true; break; }
        } while (Process32NextW(snap, &pe));
    }
    CloseHandle(snap);
    return found;
}

// Now, rather than whenever Explorer next has a reason to make the call.
void ApplyTaskbarGlass() {
    ForEachTaskbar(ShapeTaskbar);
    if (!SetWca_Original) return;
    if (g_cfg.taskbarGlass) {
        ForEachTaskbar([](HWND t) {
            AccentPolicy p = GlassPolicy();
            CompositionData d{ 19, &p, sizeof(p) };
            const BOOL ok = SetWca_Original(t, &d);
            static bool said = false;
            if (!said) {
                said = true;
                SLog(L"taskbar: glass asked for, colour %08X, answer %d%s", p.color, ok,
                     ProcessRunning(L"TranslucentTB.exe")
                         ? L" - but TranslucentTB is running, and it sets the taskbar's look after this mod" : L"");
            }
        });
    } else {
        // Ask Explorer to draw it its own way again.
        ForEachTaskbar([](HWND t) {
            SendNotifyMessageW(t, WM_DWMCOMPOSITIONCHANGED, 1, 0);
            SendNotifyMessageW(t, WM_DWMCOLORIZATIONCOLORCHANGED, 0, 0);
            SendNotifyMessageW(t, WM_THEMECHANGED, 0, 0);
        });
    }
}

// The search box on the taskbar is Explorer's own and cannot be redrawn, but
// it can be an icon, which sits on glass the way the other buttons do. What
// the user had is remembered and put back when the mod is turned off.
constexpr WCHAR kSearchKey[]   = L"Software\\Microsoft\\Windows\\CurrentVersion\\Search";
constexpr WCHAR kSearchValue[] = L"SearchboxTaskbarMode";

int SearchBoxMode(int set) {            // returns what it was; set < 0 only reads
    HKEY key = nullptr;
    if (RegOpenKeyExW(HKEY_CURRENT_USER, kSearchKey, 0, KEY_QUERY_VALUE | KEY_SET_VALUE, &key) != ERROR_SUCCESS)
        return -1;
    DWORD cur = 2, size = sizeof(cur), type = 0;
    if (RegQueryValueExW(key, kSearchValue, nullptr, &type, (BYTE*)&cur, &size) != ERROR_SUCCESS || type != REG_DWORD)
        cur = 2;                        // absent means the full box
    if (set >= 0 && (DWORD)set != cur) {
        const DWORD v = (DWORD)set;
        if (RegSetValueExW(key, kSearchValue, 0, REG_DWORD, (const BYTE*)&v, sizeof(v)) == ERROR_SUCCESS)
            SendNotifyMessageW(HWND_BROADCAST, WM_SETTINGCHANGE, 0, (LPARAM)L"TraySettings");
    }
    RegCloseKey(key);
    return (int)cur;
}

void ApplySearchBox(bool restore) {
    const int saved = Wh_GetIntValue(L"searchBoxBefore", -1);
    if (restore || g_cfg.searchBox < 0) {
        if (saved >= 0) { SearchBoxMode(saved); Wh_SetIntValue(L"searchBoxBefore", -1); }
        g_searchIsIcon.store(SearchBoxMode(-1) == 1);
        return;
    }
    const int was = SearchBoxMode(-1);
    if (was < 0) return;
    if (saved < 0) Wh_SetIntValue(L"searchBoxBefore", was);
    SearchBoxMode(g_cfg.searchBox);
    g_searchIsIcon.store(g_cfg.searchBox == 1);
    SLog(L"search: the taskbar's box was mode %d, now %d", was, g_cfg.searchBox);
}

// -----------------------------------------------------------------------------
// The launcher's thread
// -----------------------------------------------------------------------------

// -----------------------------------------------------------------------------
// The selection rectangle
// -----------------------------------------------------------------------------
// Dragging on an empty part of the desktop (or of any other classic list view
// in Explorer) draws Windows' flat blue rectangle. Here it is drawn as a sheet
// of frosted glass with rounded corners instead - by the list view itself, in
// its own paint, so it is exactly as immediate as the one it replaces - and
// when the button comes up it does not vanish but melts away.
//
// It is put together from one small picture of a rounded rectangle, cut in
// nine: corners as they are, edges and middle stretched. Nine blits, whatever
// the size of the selection.

struct GlassTile {
    HDC     dc = nullptr;
    HBITMAP bmp = nullptr;
    HGDIOBJ old = nullptr;
    int     corner = 0;                 // size of a corner piece
    int     size = 0;                   // of the whole tile: 2 corners and 2 px between
    UINT    dpi = 0;
    void Free() {
        if (dc) { SelectObject(dc, old); DeleteDC(dc); dc = nullptr; }
        if (bmp) { DeleteObject(bmp); bmp = nullptr; }
        size = corner = 0;
        dpi = 0;
    }
};
// One for the thread that paints the desktop, one for the launcher's.
thread_local GlassTile t_tile;

// How much of the pixel (px, py) lies inside a rounded rectangle, 0..1.
float RoundCover(float px, float py, float l, float t, float r, float b, float rad) {
    int in = 0;
    for (int sy = 0; sy < 4; ++sy) {
        for (int sx = 0; sx < 4; ++sx) {
            const float x = px + (sx + 0.5f) / 4.0f, y = py + (sy + 0.5f) / 4.0f;
            if (x < l || x > r || y < t || y > b) continue;
            const float cx = std::clamp(x, l + rad, r - rad), cy = std::clamp(y, t + rad, b - rad);
            const float dx = x - cx, dy = y - cy;
            if (dx * dx + dy * dy <= rad * rad) ++in;
        }
    }
    return (float)in / 16.0f;
}

bool EnsureTile(GlassTile& tile, UINT dpi) {
    if (tile.dc && tile.dpi == dpi) return true;
    tile.Free();
    const float s = (float)dpi / 96.0f;
    const float rad = 6.0f * s, line = std::max(1.0f, std::round(s));
    const int corner = (int)std::ceil(rad) + 1, size = corner * 2 + 2;
    BITMAPINFO bi{};
    bi.bmiHeader.biSize        = sizeof(bi.bmiHeader);
    bi.bmiHeader.biWidth       = size;
    bi.bmiHeader.biHeight      = -size;
    bi.bmiHeader.biPlanes      = 1;
    bi.bmiHeader.biBitCount    = 32;
    bi.bmiHeader.biCompression = BI_RGB;
    void* bits = nullptr;
    HDC screen = GetDC(nullptr);
    tile.dc  = CreateCompatibleDC(screen);
    tile.bmp = CreateDIBSection(screen, &bi, DIB_RGB_COLORS, &bits, nullptr, 0);
    ReleaseDC(nullptr, screen);
    if (!tile.dc || !tile.bmp || !bits) { tile.Free(); return false; }
    tile.old = SelectObject(tile.dc, tile.bmp);
    // A pale sheet with a brighter rim, and inside the rim a faint darker
    // line, so that the edge reads on a light wallpaper as well as a dark one.
    UINT32* px = (UINT32*)bits;
    const float w = (float)size;
    for (int y = 0; y < size; ++y) {
        for (int x = 0; x < size; ++x) {
            const float outer = RoundCover((float)x, (float)y, 0, 0, w, w, rad);
            const float inner = RoundCover((float)x, (float)y, line, line, w - line, w - line, std::max(0.0f, rad - line));
            const float inmost = RoundCover((float)x, (float)y, 2 * line, 2 * line, w - 2 * line, w - 2 * line,
                                            std::max(0.0f, rad - 2 * line));
            const float rim = outer - inner, shade = inner - inmost, fill = inmost;
            // premultiplied: alpha, then white or black times its own alpha
            const float aRim = 0.66f * rim, aShade = 0.22f * shade, aFill = 0.19f * fill;
            const float alpha = aRim + aShade + aFill;
            // The rim is white; the shade adds no light; the fill is two parts
            // white to one of black, so it lightens a dark wallpaper and
            // greys a light one - it shows on both.
            const float white = aRim + 0.125f * fill;
            const UINT32 A = (UINT32)std::lround(std::clamp(alpha, 0.0f, 1.0f) * 255.0f);
            const UINT32 V = (UINT32)std::lround(std::clamp(white, 0.0f, 1.0f) * 255.0f);
            px[(size_t)y * size + x] = (A << 24) | (V << 16) | (V << 8) | V;
        }
    }
    tile.corner = corner;
    tile.size = size;
    tile.dpi = dpi;
    return true;
}

// Draws the sheet at `rc` of `dc`, `opacity` 0..1.
void DrawGlassRect(HDC dc, const RECT& rc, UINT dpi, float opacity) {
    GlassTile& tile = t_tile;
    const int w = rc.right - rc.left, h = rc.bottom - rc.top;
    if (w < 2 || h < 2 || opacity <= 0.004f || !EnsureTile(tile, dpi)) return;
    const int c = tile.corner, s = tile.size;
    // A selection smaller than two corners gets smaller corners.
    const int cw = std::min(c, w / 2), ch = std::min(c, h / 2);
    BLENDFUNCTION bf{ AC_SRC_OVER, 0, (BYTE)std::lround(std::clamp(opacity, 0.0f, 1.0f) * 255.0f), AC_SRC_ALPHA };
    const int dx[4] = { rc.left, rc.left + cw, rc.right - cw, rc.right };
    const int dy[4] = { rc.top,  rc.top + ch,  rc.bottom - ch, rc.bottom };
    const int sx[4] = { 0, c, s - c, s };
    const int sy[4] = { 0, c, s - c, s };
    for (int j = 0; j < 3; ++j) {
        for (int i = 0; i < 3; ++i) {
            const int dw = dx[i + 1] - dx[i], dh = dy[j + 1] - dy[j];
            if (dw <= 0 || dh <= 0) continue;
            GdiAlphaBlend(dc, dx[i], dy[j], dw, dh, tile.dc, sx[i], sy[j], sx[i + 1] - sx[i], sy[j + 1] - sy[j], bf);
        }
    }
}

// The selection in progress. All of it belongs to the thread that owns the
// list view - Explorer's desktop thread.
struct SelectionState {
    HWND   view = nullptr;
    bool   armed = false;               // a button went down on an empty part of it
    bool   drawn = false;               // and the rectangle has been on screen
    POINT  anchor{};                    // where, in the view's own coordinates
    POINT  origin{};                    // the view's scroll position then
    bool   hasOrigin = false;
    int    button = VK_LBUTTON;
    double since = 0.0;
    RECT   last{};                      // as last drawn, in the view's coordinates
    bool   full = false;                // ...and that was at its full strength
    int    paints = 0;
};
thread_local SelectionState t_sel;

// The desktop's own list of icons is being painted, on this thread, right now.
thread_local int  t_deskPaint = 0;
thread_local UINT t_deskDpi = 96;

using ListViewProc_t = LRESULT(__cdecl*)(void*, HWND, UINT, WPARAM, LPARAM);
ListViewProc_t ListViewProc_Original;
using PaintMarquee_t = void(__cdecl*)(void*, HDC, void*, const RECT*);
PaintMarquee_t PaintMarquee_Original;
bool g_selectionHooked = false;

// The rectangle as it stands now: from where the button went down to where
// the pointer is.
bool CurrentSelection(RECT& rc) {
    SelectionState& st = t_sel;
    if (!st.armed || !st.view || !IsWindow(st.view)) return false;
    if (!(GetAsyncKeyState(st.button) & 0x8000)) return false;
    POINT cur{};
    if (!GetCursorPos(&cur) || !ScreenToClient(st.view, &cur)) return false;
    POINT a = st.anchor;
    POINT now{};
    if (st.hasOrigin && ListViewProc_Original &&
        SendMessageW(st.view, LVM_GETORIGIN, 0, (LPARAM)&now)) {
        a.x += st.origin.x - now.x;     // the view has scrolled since
        a.y += st.origin.y - now.y;
    }
    RECT client{};
    GetClientRect(st.view, &client);
    cur.x = std::clamp(cur.x, client.left, client.right);
    cur.y = std::clamp(cur.y, client.top, client.bottom);
    rc = RECT{ std::min(a.x, cur.x), std::min(a.y, cur.y), std::max(a.x, cur.x), std::max(a.y, cur.y) };
    // Not until the pointer has gone far enough for it to be a drag.
    return rc.right - rc.left >= GetSystemMetrics(SM_CXDRAG) || rc.bottom - rc.top >= GetSystemMetrics(SM_CYDRAG);
}

// The four edges of `r`, as bands `band` thick: asked to be painted again.
void RepaintEdges(HWND view, const RECT& r, int band) {
    RECT o = r;
    InflateRect(&o, 2, 2);
    const RECT parts[4] = {
        { o.left, o.top, o.right, o.top + band },
        { o.left, o.bottom - band, o.right, o.bottom },
        { o.left, o.top, o.left + band, o.bottom },
        { o.right - band, o.top, o.right, o.bottom },
    };
    for (const RECT& p : parts) InvalidateRect(view, &p, FALSE);
}

// Windows repaints only what changed between one position of its rectangle
// and the next - enough for a flat fill with a hairline round it. The sheet
// has a rim two pixels deep and rounded corners, and those were left behind
// wherever an edge had been: a trail of lines across the desktop. So the
// sheet is always drawn whole, from where the button went down to where the
// pointer is, and whenever it has changed, the edges of where it was and of
// where it is now are asked to be painted again - the middle is the same
// everywhere and needs nothing.
void __cdecl PaintMarquee_Hook(void* self, HDC dc, void* buffer, const RECT* rc) {
    if (!g_cfg.selectionGlass || !t_sel.armed) {
        PaintMarquee_Original(self, dc, buffer, rc);    // not one of ours: Windows' own
        return;
    }
    RECT sel{};
    if (!CurrentSelection(sel)) return;
    SelectionState& st = t_sel;
    UINT dpi = GetDpiForWindow(st.view);
    if (!dpi) dpi = 96;
    if (!st.drawn) {
        st.drawn = true;
        st.since = Now();
        st.last = sel;
        st.full = false;
        st.paints = 0;
    }
    ++st.paints;
    static std::atomic<int> said{0};
    if (rc && st.paints == 12 && said.fetch_add(1) < 3)
        SLog(L"selection: whole %d,%d-%d,%d; Windows asked for %d,%d-%d,%d", sel.left, sel.top, sel.right, sel.bottom,
             rc->left, rc->top, rc->right, rc->bottom);
    // In over the first moments rather than all at once. While it is coming
    // in, all of it changes from one paint to the next.
    const float in = (float)std::clamp((Now() - st.since) / 0.07, 0.0, 1.0);
    if (!st.full) {
        RECT both{};
        UnionRect(&both, &sel, &st.last);
        InflateRect(&both, 2, 2);
        InvalidateRect(st.view, &both, FALSE);
    } else if (!EqualRect(&sel, &st.last)) {
        const int band = MulDiv(7, (int)dpi, 96) + 3;
        RepaintEdges(st.view, st.last, band);
        RepaintEdges(st.view, sel, band);
    }
    st.full = in >= 1.0f;
    st.last = sel;
    DrawGlassRect(dc, sel, dpi, 0.35f + 0.65f * in);
}

// The button is up: what was drawn last goes to the launcher's thread, which
// shows it once more, fading.
void FinishSelection() {
    SelectionState& st = t_sel;
    const bool drawn = st.drawn;
    RECT last = st.last;
    const HWND view = st.view;
    st.armed = false;
    st.drawn = false;
    if (!drawn || !view || !IsWindow(view)) return;
    {
        // Nothing of the sheet may stay behind on the desktop itself.
        RECT gone = last;
        InflateRect(&gone, 3, 3);
        InvalidateRect(view, &gone, FALSE);
    }
    MapWindowPoints(view, nullptr, (POINT*)&last, 2);
    if (HWND to = g_wnd.load()) {
        RECT* copy = new RECT(last);
        if (!PostMessageW(to, WM_APP_SELEND, 0, (LPARAM)copy)) delete copy;
    }
}

// The list of icons on the desktop, and no other list in Explorer.
bool IsDesktopView(HWND wnd) {
    static thread_local HWND asked = nullptr;
    static thread_local bool was = false;
    if (wnd == asked) return was;
    bool is = false;
    WCHAR cls[32] = {};
    HWND view = GetParent(wnd);
    if (view && GetClassNameW(view, cls, 32) && !wcscmp(cls, L"SHELLDLL_DefView")) {
        HWND top = GetParent(view);
        if (top && GetClassNameW(top, cls, 32)) is = !wcscmp(cls, L"Progman") || !wcscmp(cls, L"WorkerW");
    }
    asked = wnd;
    was = is;
    return is;
}

// The box round a selected or pointed-at icon is drawn by the theme, as part
// "list item" of the list view. While the desktop paints itself, that part is
// drawn here instead: the same sheet of glass as the selection rectangle.
using DrawTheme_t   = HRESULT(WINAPI*)(HANDLE, HDC, int, int, const RECT*, const RECT*);
struct ThemeOptions { DWORD size; DWORD flags; RECT clip; };
using DrawThemeEx_t = HRESULT(WINAPI*)(HANDLE, HDC, int, int, const RECT*, const ThemeOptions*);
DrawTheme_t   DrawTheme_Original;
DrawThemeEx_t DrawThemeEx_Original;

bool IconSheet(HDC dc, int part, int state, const RECT* rc, const RECT* clip) {
    // 2 pointed at, 3 selected, 5 selected in a view that is not the active one, 6 both
    if (t_deskPaint <= 0 || part != 1 || !rc || !(state == 2 || state == 3 || state == 5 || state == 6)) return false;
    if (!g_cfg.iconGlass || rc->right - rc->left < 8 || rc->bottom - rc->top < 8) return false;
    int saved = 0;
    if (clip) {
        saved = SaveDC(dc);
        IntersectClipRect(dc, clip->left, clip->top, clip->right, clip->bottom);
    }
    DrawGlassRect(dc, *rc, t_deskDpi, state == 2 ? 0.50f : state == 5 ? 0.80f : 1.0f);
    if (state == 6) DrawGlassRect(dc, *rc, t_deskDpi, 0.30f);      // selected, and the pointer on it: a touch brighter
    if (saved) RestoreDC(dc, saved);
    static std::atomic<bool> said{false};
    if (!said.exchange(true)) SLog(L"selection: the highlight of desktop icons is drawn as glass");
    return true;
}

HRESULT WINAPI DrawTheme_Hook(HANDLE theme, HDC dc, int part, int state, const RECT* rc, const RECT* clip) {
    if (t_deskPaint > 0 && IconSheet(dc, part, state, rc, clip)) return S_OK;
    return DrawTheme_Original(theme, dc, part, state, rc, clip);
}

HRESULT WINAPI DrawThemeEx_Hook(HANDLE theme, HDC dc, int part, int state, const RECT* rc, const ThemeOptions* o) {
    // Only the plain case: no options, or none but a clip rectangle.
    if (t_deskPaint > 0 && (!o || (o->size == sizeof(ThemeOptions) && !(o->flags & ~1u))) &&
        IconSheet(dc, part, state, rc, o && (o->flags & 1u) ? &o->clip : nullptr))
        return S_OK;
    return DrawThemeEx_Original(theme, dc, part, state, rc, o);
}

LRESULT __cdecl ListViewProc_Hook(void* self, HWND wnd, UINT msg, WPARAM wp, LPARAM lp) {
    // While the desktop's list paints: its icons' highlights are ours to draw.
    struct Painting {
        bool on;
        explicit Painting(bool o, HWND w) : on(o) {
            if (!on) return;
            if (++t_deskPaint == 1) { t_deskDpi = GetDpiForWindow(w); if (!t_deskDpi) t_deskDpi = 96; }
        }
        ~Painting() { if (on) --t_deskPaint; }
    } painting((msg == WM_PAINT || msg == WM_PRINTCLIENT) && g_cfg.iconGlass && IsDesktopView(wnd), wnd);

    SelectionState& st = t_sel;
    if (st.armed) {
        // A selection that outlived the call it began in: over when its button is up.
        if (st.view == wnd && !(GetAsyncKeyState(st.button) & 0x8000) &&
            (msg == WM_LBUTTONUP || msg == WM_RBUTTONUP || msg == WM_MOUSEMOVE || msg == WM_CAPTURECHANGED))
            FinishSelection();
        return ListViewProc_Original(self, wnd, msg, wp, lp);
    }
    if ((msg != WM_LBUTTONDOWN && msg != WM_RBUTTONDOWN) || !g_cfg.selectionGlass)
        return ListViewProc_Original(self, wnd, msg, wp, lp);

    // A press on an empty part of the view starts a selection. The view
    // tracks it in a message loop of its own, inside this very call, and
    // returns when the button comes up.
    LVHITTESTINFO hit{};
    hit.pt = POINT{ GET_X_LPARAM(lp), GET_Y_LPARAM(lp) };
    const bool empty = ListViewProc_Original(self, wnd, LVM_HITTEST, 0, (LPARAM)&hit) == -1;
    if (empty) {
        st = SelectionState{};
        st.view   = wnd;
        st.anchor = hit.pt;
        st.button = msg == WM_LBUTTONDOWN ? VK_LBUTTON : VK_RBUTTON;
        if (GetSystemMetrics(SM_SWAPBUTTON)) st.button = st.button == VK_LBUTTON ? VK_RBUTTON : VK_LBUTTON;
        st.hasOrigin = ListViewProc_Original(self, wnd, LVM_GETORIGIN, 0, (LPARAM)&st.origin) != 0;
        st.armed  = true;
    }
    const LRESULT res = ListViewProc_Original(self, wnd, msg, wp, lp);
    // Back, and the button is up: it was tracked in there, and is over.
    // Still down: it is tracked from outside, and ends above.
    if (empty && st.armed && !(GetAsyncKeyState(st.button) & 0x8000)) FinishSelection();
    return res;
}

// comctl32 version 6 - the one with the themed list view - by way of the
// manifest shell32 carries, as a process may also have the old one loaded.
HMODULE LoadThemedComCtl() {
    HMODULE shell32 = GetModuleHandleW(L"shell32.dll");
    if (!shell32) return nullptr;
    ACTCTXW ctx{};
    ctx.cbSize         = sizeof(ctx);
    ctx.dwFlags        = ACTCTX_FLAG_RESOURCE_NAME_VALID | ACTCTX_FLAG_HMODULE_VALID;
    ctx.lpResourceName = MAKEINTRESOURCEW(124);
    ctx.hModule        = shell32;
    HANDLE act = CreateActCtxW(&ctx);
    if (act == INVALID_HANDLE_VALUE) return nullptr;
    ULONG_PTR cookie = 0;
    HMODULE mod = nullptr;
    if (ActivateActCtx(act, &cookie)) {
        mod = LoadLibraryExW(L"comctl32.dll", nullptr, LOAD_LIBRARY_SEARCH_SYSTEM32);
        DeactivateActCtx(0, cookie);
    }
    ReleaseActCtx(act);
    if (mod) {
        // Version 6 lives in the side-by-side store, version 5 in System32.
        WCHAR path[MAX_PATH] = {};
        GetModuleFileNameW(mod, path, MAX_PATH);
        CharLowerW(path);
        if (!wcsstr(path, L"winsxs")) { FreeLibrary(mod); mod = nullptr; }
    }
    return mod;
}

void HookSelection() {
    HMODULE comctl = LoadThemedComCtl();
    if (!comctl) { SLog(L"selection: the themed list view was not found - Windows' own rectangle stays"); return; }
    WindhawkUtils::SYMBOL_HOOK comctl32DllHooks[] = {
        {
            { LR"(private: void __cdecl CLVDrawManager::_PaintMarquee(struct HDC__ *,void *,struct tagRECT const *))" },
            &PaintMarquee_Original,
            PaintMarquee_Hook,
        },
        {
            { LR"(public: __int64 __cdecl CListView::WndProc(struct HWND__ *,unsigned int,unsigned __int64,__int64))" },
            &ListViewProc_Original,
            ListViewProc_Hook,
        },
    };
    g_selectionHooked = WindhawkUtils::HookSymbols(comctl, comctl32DllHooks, ARRAYSIZE(comctl32DllHooks));
    if (g_selectionHooked) {
        // The theme's drawing, for the highlight of icons.
        if (HMODULE ux = GetModuleHandleW(L"uxtheme.dll")) {
            if (void* fn = (void*)GetProcAddress(ux, "DrawThemeBackground"))
                Wh_SetFunctionHook(fn, (void*)DrawTheme_Hook, (void**)&DrawTheme_Original);
            if (void* fn = (void*)GetProcAddress(ux, "DrawThemeBackgroundEx"))
                Wh_SetFunctionHook(fn, (void*)DrawThemeEx_Hook, (void**)&DrawThemeEx_Original);
        }
    }
    SLog(L"selection: %s", g_selectionHooked ? L"the desktop's selection rectangle is drawn by the launcher"
                                             : L"could not be hooked - Windows' own rectangle stays");
}

// The rectangle that was let go of, shown once more in a window of its own
// and faded out. Launcher thread only.
struct SelectionFade {
    HWND    wnd = nullptr;
    HDC     dc = nullptr;
    HBITMAP bmp = nullptr;
    HGDIOBJ old = nullptr;
    RECT    rc{};
    double  since = 0.0;
    bool    on = false;
} g_fade;

void EndSelectionFade() {
    if (g_fade.wnd) ShowWindow(g_fade.wnd, SW_HIDE);
    if (g_fade.dc) { SelectObject(g_fade.dc, g_fade.old); DeleteDC(g_fade.dc); g_fade.dc = nullptr; }
    if (g_fade.bmp) { DeleteObject(g_fade.bmp); g_fade.bmp = nullptr; }
    g_fade.on = false;
}

void StepSelectionFade() {
    if (!g_fade.on) return;
    const float t = (float)((Now() - g_fade.since) / 0.16);
    if (t >= 1.0f || !g_fade.wnd) { EndSelectionFade(); return; }
    const float left = (1.0f - t) * (1.0f - t);         // quick at first, then lingering
    POINT dst{ g_fade.rc.left, g_fade.rc.top }, src{ 0, 0 };
    SIZE size{ g_fade.rc.right - g_fade.rc.left, g_fade.rc.bottom - g_fade.rc.top };
    BLENDFUNCTION bf{ AC_SRC_OVER, 0, (BYTE)std::lround(255.0f * left), AC_SRC_ALPHA };
    UpdateLayeredWindow(g_fade.wnd, nullptr, &dst, &size, g_fade.dc, &src, 0, &bf, ULW_ALPHA);
}

void StartSelectionFade(const RECT& rc) {
    EndSelectionFade();
    const int w = rc.right - rc.left, h = rc.bottom - rc.top;
    if (w < 4 || h < 4 || w > 16000 || h > 16000) return;
    if (!g_fade.wnd) {
        g_fade.wnd = CreateWindowExW(WS_EX_LAYERED | WS_EX_TRANSPARENT | WS_EX_TOOLWINDOW | WS_EX_TOPMOST | WS_EX_NOACTIVATE,
                                     L"Static", L"", WS_POPUP, 0, 0, 0, 0, nullptr, nullptr, nullptr, nullptr);
        if (!g_fade.wnd) return;
    }
    BITMAPINFO bi{};
    bi.bmiHeader.biSize        = sizeof(bi.bmiHeader);
    bi.bmiHeader.biWidth       = w;
    bi.bmiHeader.biHeight      = -h;
    bi.bmiHeader.biPlanes      = 1;
    bi.bmiHeader.biBitCount    = 32;
    bi.bmiHeader.biCompression = BI_RGB;
    void* bits = nullptr;
    HDC screen = GetDC(nullptr);
    g_fade.dc  = CreateCompatibleDC(screen);
    g_fade.bmp = CreateDIBSection(screen, &bi, DIB_RGB_COLORS, &bits, nullptr, 0);
    ReleaseDC(nullptr, screen);
    if (!g_fade.dc || !g_fade.bmp || !bits) { EndSelectionFade(); return; }
    g_fade.old = SelectObject(g_fade.dc, g_fade.bmp);
    memset(bits, 0, (size_t)w * h * 4);
    HMONITOR mon = MonitorFromRect(&rc, MONITOR_DEFAULTTONEAREST);
    UINT dx = 96, dy = 96;
    if (FAILED(GetDpiForMonitor(mon, MDT_EFFECTIVE_DPI, &dx, &dy)) || !dx) dx = 96;
    const RECT local{ 0, 0, w, h };
    DrawGlassRect(g_fade.dc, local, dx, 1.0f);
    g_fade.rc = rc;
    g_fade.since = Now();
    g_fade.on = true;
    StepSelectionFade();
    SetWindowPos(g_fade.wnd, HWND_TOPMOST, rc.left, rc.top, w, h, SWP_NOACTIVATE | SWP_SHOWWINDOW);
}

void DestroySelectionFade() {
    EndSelectionFade();
    if (g_fade.wnd) { DestroyWindow(g_fade.wnd); g_fade.wnd = nullptr; }
    t_tile.Free();
}

// -----------------------------------------------------------------------------
// Pop-up menus
// -----------------------------------------------------------------------------
// The glass menus are SEVENEDGE Motion's work: it is loaded into every
// program and can change how a menu is drawn, which cannot be done from
// here. What it needs of Windows is that menus are drawn straight onto the
// screen rather than faded in as a picture - Windows' own menu animation off.
// That is seen to here, and put back as it was when this mod goes.

void HookMenus(bool on) {
    static bool changed = false;
    static BOOL hadAnimation = FALSE;
    if (on && !changed) {
        if (SystemParametersInfoW(SPI_GETMENUANIMATION, 0, &hadAnimation, 0) && hadAnimation) {
            SystemParametersInfoW(SPI_SETMENUANIMATION, 0, (PVOID)(INT_PTR)FALSE, 0);
            changed = true;
            SLog(L"menu: Windows' own menu animation switched off, for the glass menus");
        }
    } else if (!on && changed) {
        SystemParametersInfoW(SPI_SETMENUANIMATION, 0, (PVOID)(INT_PTR)hadAnimation, 0);
        changed = false;
    }
}

// -----------------------------------------------------------------------------
// The button that hides the desktop's icons
// -----------------------------------------------------------------------------
// A small button on the taskbar, just left of the notification area. A click
// fades the icons of the desktop out and hides them; another brings them
// back. The fade is the icon list itself made see-through step by step
// (Windows allows that for a window inside another since Windows 8); should
// that be refused, they go and come at once. Launcher thread only.

// -----------------------------------------------------------------------------
// The clock on the empty desktop
// -----------------------------------------------------------------------------
// With the icons out of the way: a rounded card of glass in the middle of the
// main monitor - the date, and under it the time, large and light. It lies at
// the bottom of the pile of windows, on the desktop itself, and lets clicks
// through.
//
// It is drawn here, whole, as one picture with soft edges: the piece of
// wallpaper behind it, blurred; a smoky tint over that; a hairline of light
// round the edge; a soft shadow underneath; the text. (Asking the compositor
// for blur behind a window gave a card with hard, jagged corners and blur
// showing past them.) The wallpaper is photographed from the screen at a
// moment when nothing lies over that spot; until there is such a moment the
// card is tinted only. Launcher thread only.

constexpr WCHAR kClockClass[] = L"SevenedgeDesktopClock";

// One card. What is on it: the time (with the date over it), the month, what
// is playing - each on a monitor of its own where there are monitors enough,
// otherwise one under the other on the main one.
struct ClockCard {
    HWND   wnd = nullptr;
    Surface surf;
    RECT   rc{};                        // the window, on screen
    RECT   card{};                      // the card, on screen
    float  s = 1.0f;                    // scale
    std::vector<UINT32> back;           // the wallpaper behind the card, blurred, a quarter of its size
    int    bw = 0, bh = 0;
    double tried = 0.0;
    bool   time = false, cal = false, music = false;
    RECT   btn[3]{};                    // previous, play or pause, next - in the window
    int    hot = -1;                    // the one the pointer is on
};
constexpr int kMaxCards = 3;
ClockCard g_cards[kMaxCards];
int g_cardCount = 0;

struct DesktopClock {
    float  alpha = 0.0f, target = 0.0f; // how much of the cards shows; and is to show
    bool   anim = false;
    double last = 0.0;
    WCHAR  shown[16] = L"";             // the time as drawn
    int    day = 0;                     // ...and the day
    int    weeks = 0;                   // rows the calendar was given room for
    bool   music = false;               // the cards were laid out with something playing
} g_clock;

// What Spotify is playing. It says so in the title of its window: "Artist -
// Title" while something plays, its own name while nothing does. The buttons
// on the card are the keys of a media keyboard, sent to that window.
struct NowPlaying {
    HWND   wnd = nullptr;
    double scanned = -100.0;
    std::wstring title, artist;
    bool   playing = false;
} g_music;

BOOL CALLBACK FindSpotifyProc(HWND w, LPARAM lp) {
    WCHAR cls[40] = {};
    if (!GetClassNameW(w, cls, 40) || wcsncmp(cls, L"Chrome_WidgetWin_", 17)) return TRUE;
    if (GetWindow(w, GW_OWNER)) return TRUE;
    WCHAR text[4] = {};
    if (InternalGetWindowText(w, text, 4) < 1) return TRUE;
    DWORD pid = 0;
    GetWindowThreadProcessId(w, &pid);
    HANDLE p = OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION, FALSE, pid);
    if (!p) return TRUE;
    WCHAR path[MAX_PATH] = {};
    DWORD n = MAX_PATH;
    const bool got = QueryFullProcessImageNameW(p, 0, path, &n) != 0;
    CloseHandle(p);
    const WCHAR* base = wcsrchr(path, L'\\');
    if (!got || _wcsicmp(base ? base + 1 : path, L"Spotify.exe")) return TRUE;
    *(HWND*)lp = w;
    return FALSE;
}

// Looks at Spotify again. True if what there is to show has changed.
bool MusicPoll() {
    NowPlaying& m = g_music;
    bool changed = false;
    if (m.wnd && !IsWindow(m.wnd)) { m.wnd = nullptr; m.playing = false; m.title.clear(); m.artist.clear(); changed = true; }
    if (!m.wnd) {
        if (Now() - m.scanned < 4.0) return changed;
        m.scanned = Now();
        HWND found = nullptr;
        EnumWindows(FindSpotifyProc, (LPARAM)&found);
        if (!found) return changed;
        m.wnd = found;
        changed = true;
    }
    WCHAR text[300] = {};
    InternalGetWindowText(m.wnd, text, 300);
    const WCHAR* dash = wcsstr(text, L" - ");
    const bool playing = text[0] && wcsncmp(text, L"Spotify", 7) != 0;
    if (playing) {
        const std::wstring artist = dash ? std::wstring(text, dash - text) : std::wstring();
        const std::wstring title  = dash ? std::wstring(dash + 3) : std::wstring(text);
        if (title != m.title || artist != m.artist) { m.title = title; m.artist = artist; changed = true; }
    }
    if (playing != m.playing) { m.playing = playing; changed = true; }
    return changed;
}

void MusicKey(int which) {              // 0 previous, 1 play or pause, 2 next
    static const int kCmd[3] = { APPCOMMAND_MEDIA_PREVIOUSTRACK, APPCOMMAND_MEDIA_PLAY_PAUSE, APPCOMMAND_MEDIA_NEXTTRACK };
    if (which < 0 || which > 2 || !g_music.wnd || !IsWindow(g_music.wnd)) return;
    PostMessageW(g_music.wnd, WM_APPCOMMAND, 0, MAKELPARAM(0, kCmd[which]));
}

// The month as rows of seven, Monday first: how many empty places before its
// first day, how many days, and how many rows that makes.
int CalendarWeeks(int* lead = nullptr, int* days = nullptr, int* today = nullptr) {
    SYSTEMTIME st{};
    GetLocalTime(&st);
    static const int kDays[12] = { 31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31 };
    int n = kDays[(st.wMonth + 11) % 12];
    if (st.wMonth == 2 && ((st.wYear % 4 == 0 && st.wYear % 100 != 0) || st.wYear % 400 == 0)) n = 29;
    const int firstDow = (((int)st.wDayOfWeek - ((int)st.wDay - 1)) % 7 + 7) % 7;      // of the 1st; 0 is Sunday
    const int before = (firstDow + 6) % 7;
    if (lead)  *lead = before;
    if (days)  *days = n;
    if (today) *today = st.wDay;
    return (before + n + 6) / 7;
}

bool IsClockCard(HWND w) {
    for (int i = 0; i < g_cardCount; ++i) if (g_cards[i].wnd == w) return true;
    return false;
}

// Whether any window lies over `rc` - anything above the cards in the pile.
bool ClockCovered(const RECT& rc) {
    int guard = 0;
    for (HWND w = GetTopWindow(nullptr); w && guard < 800; w = GetWindow(w, GW_HWNDNEXT), ++guard) {
        if (IsClockCard(w)) continue;
        if (!IsWindowVisible(w) || IsIconic(w)) continue;
        RECT wr{}, both{};
        if (!GetWindowRect(w, &wr) || !IntersectRect(&both, &wr, &rc)) continue;
        WCHAR cls[32] = {};
        GetClassNameW(w, cls, 32);
        if (!wcscmp(cls, L"Progman") || !wcscmp(cls, L"WorkerW")) break;       // the desktop: nothing above it was in the way
        DWORD cloaked = 0;
        if (SUCCEEDED(DwmGetWindowAttribute(w, DWMWA_CLOAKED, &cloaked, sizeof(cloaked))) && cloaked) continue;
        return true;
    }
    return false;
}

void ClockPresent(ClockCard& c) {
    if (!c.wnd || !c.surf.dc) return;
    POINT dst{ c.rc.left, c.rc.top }, src{ 0, 0 };
    SIZE size{ c.surf.w, c.surf.h };
    BLENDFUNCTION bf{ AC_SRC_OVER, 0, (BYTE)std::lround(255.0f * std::clamp(g_clock.alpha, 0.0f, 1.0f)), AC_SRC_ALPHA };
    UpdateLayeredWindow(c.wnd, nullptr, &dst, &size, c.surf.dc, &src, 0, &bf, ULW_ALPHA);
}

void ClockPresentAll() {
    for (int i = 0; i < g_cardCount; ++i) ClockPresent(g_cards[i]);
}

// The heights of a card's parts, at 100% scaling.
constexpr int kTimeH = 214, kMusicH = 88, kMusicBigH = 420;
// On a card of its own the music has room for its cover, large; under the time it is a strip.
bool MusicBig(const ClockCard& c) { return c.music && !c.time && !c.cal && g_cfg.musicCover; }
int  MusicH(const ClockCard& c)   { return MusicBig(c) ? kMusicBigH : kMusicH; }

// A cover has come, or it is known now that there is none: the card with the music is drawn again.
void ClockRender(ClockCard& c);
void ClockPresent(ClockCard& c);
void ClockCoverCame() {
    for (int i = 0; i < g_cardCount; ++i)
        if (g_cards[i].music) { ClockRender(g_cards[i]); ClockPresent(g_cards[i]); }
    if (g_cardCount && g_cfg.clockMusic && g_cfg.musicCover) WantCover(g_music.artist, g_music.title);   // the song may have changed meanwhile
}
int CalendarH(const ClockCard& c) { return c.time ? 8 + 26 + 27 * g_clock.weeks + 14 : 58 + 26 + 27 * g_clock.weeks + 18; }

void ClockRender(ClockCard& c) {
    const int w = c.rc.right - c.rc.left, h = c.rc.bottom - c.rc.top;
    if (w < 8 || h < 8 || !g_d2d || !g_dw) return;
    if (!c.surf.dc || c.surf.w != w || c.surf.h != h) {
        c.surf.Free();
        BITMAPINFO bi{};
        bi.bmiHeader.biSize        = sizeof(bi.bmiHeader);
        bi.bmiHeader.biWidth       = w;
        bi.bmiHeader.biHeight      = -h;
        bi.bmiHeader.biPlanes      = 1;
        bi.bmiHeader.biBitCount    = 32;
        bi.bmiHeader.biCompression = BI_RGB;
        HDC screen = GetDC(nullptr);
        c.surf.dc  = CreateCompatibleDC(screen);
        c.surf.bmp = CreateDIBSection(screen, &bi, DIB_RGB_COLORS, &c.surf.bits, nullptr, 0);
        ReleaseDC(nullptr, screen);
        if (!c.surf.dc || !c.surf.bmp) { c.surf.Free(); return; }
        c.surf.old = SelectObject(c.surf.dc, c.surf.bmp);
        c.surf.w = w;
        c.surf.h = h;
    }
    Com<ID2D1DCRenderTarget> rt;
    const D2D1_RENDER_TARGET_PROPERTIES props = D2D1::RenderTargetProperties(
        D2D1_RENDER_TARGET_TYPE_DEFAULT,
        D2D1::PixelFormat(DXGI_FORMAT_B8G8R8A8_UNORM, D2D1_ALPHA_MODE_PREMULTIPLIED), 96.0f, 96.0f);
    if (FAILED(g_d2d->CreateDCRenderTarget(&props, &rt)) || !rt.p) return;
    const RECT all{ 0, 0, w, h };
    if (FAILED(rt->BindDC(c.surf.dc, &all))) return;
    Com<ID2D1SolidColorBrush> brush;
    if (FAILED(rt->CreateSolidColorBrush(D2D1::ColorF(0, 0), &brush)) || !brush.p) return;
    rt->SetAntialiasMode(D2D1_ANTIALIAS_MODE_PER_PRIMITIVE);
    rt->SetTextAntialiasMode(D2D1_TEXT_ANTIALIAS_MODE_GRAYSCALE);

    const float s = c.s;
    const D2D1_RECT_F card = D2D1::RectF((float)(c.card.left - c.rc.left), (float)(c.card.top - c.rc.top),
                                         (float)(c.card.right - c.rc.left), (float)(c.card.bottom - c.rc.top));
    const float rad = (c.time || c.cal || MusicBig(c) ? 44.0f : 34.0f) * s;
    const float padX = 34.0f * s;
    rt->BeginDraw();
    rt->Clear(D2D1::ColorF(0, 0, 0, 0));
    // The shadow: rings of faint black, wider and fainter outwards, a little lower than the card.
    for (int i = 14; i >= 1; --i) {
        const float d = (float)i * 2.0f * s;
        brush->SetColor(D2D1::ColorF(0, 0, 0, 0.016f));
        rt->FillRoundedRectangle(D2D1::RoundedRect(D2D1::RectF(card.left - d, card.top - d + 7.0f * s, card.right + d,
                                                               card.bottom + d + 7.0f * s), rad + d, rad + d), brush);
    }
    const D2D1_ROUNDED_RECT shape = D2D1::RoundedRect(card, rad, rad);
    bool glass = false;
    if (!c.back.empty() && c.bw > 0 && c.bh > 0) {
        Com<ID2D1Bitmap> bmp;
        if (SUCCEEDED(rt->CreateBitmap(D2D1::SizeU((UINT32)c.bw, (UINT32)c.bh), c.back.data(), (UINT32)c.bw * 4,
                                       D2D1::BitmapProperties(D2D1::PixelFormat(DXGI_FORMAT_B8G8R8A8_UNORM,
                                                                                D2D1_ALPHA_MODE_IGNORE)), &bmp)) && bmp.p) {
            Com<ID2D1BitmapBrush> fill;
            if (SUCCEEDED(rt->CreateBitmapBrush(bmp, &fill)) && fill.p) {
                fill->SetInterpolationMode(D2D1_BITMAP_INTERPOLATION_MODE_LINEAR);
                fill->SetTransform(D2D1::Matrix3x2F::Scale((card.right - card.left) / (float)c.bw,
                                                           (card.bottom - card.top) / (float)c.bh) *
                                   D2D1::Matrix3x2F::Translation(card.left, card.top));
                rt->FillRoundedRectangle(shape, fill);
                glass = true;
            }
        }
    }
    // The tint: smoky, and a breath of white over it so that it reads as a sheet of something.
    brush->SetColor(D2D1::ColorF(0.07f, 0.08f, 0.10f, glass ? 0.34f : 0.58f));
    rt->FillRoundedRectangle(shape, brush);
    brush->SetColor(D2D1::ColorF(1, 1, 1, 0.05f));
    rt->FillRoundedRectangle(shape, brush);
    // The edge: a hairline of light just inside.
    brush->SetColor(D2D1::ColorF(1, 1, 1, 0.20f));
    rt->DrawRoundedRectangle(D2D1::RoundedRect(D2D1::RectF(card.left + 0.5f, card.top + 0.5f, card.right - 0.5f,
                                                           card.bottom - 0.5f), rad - 0.5f, rad - 0.5f), brush, 1.0f);

    const auto format = [&](Com<IDWriteTextFormat>& f, const wchar_t* face, DWRITE_FONT_WEIGHT weight, float px, bool centred) {
        g_dw->CreateTextFormat(face, nullptr, weight, DWRITE_FONT_STYLE_NORMAL, DWRITE_FONT_STRETCH_NORMAL, px * s, L"", &f);
        if (f.p) {
            f->SetTextAlignment(centred ? DWRITE_TEXT_ALIGNMENT_CENTER : DWRITE_TEXT_ALIGNMENT_LEADING);
            f->SetParagraphAlignment(DWRITE_PARAGRAPH_ALIGNMENT_CENTER);
            f->SetWordWrapping(DWRITE_WORD_WRAPPING_NO_WRAP);
        }
    };
    const auto hairline = [&](float y) {
        brush->SetColor(D2D1::ColorF(1, 1, 1, 0.12f));
        rt->FillRectangle(D2D1::RectF(card.left + padX, y, card.right - padX, y + 1.0f), brush);
    };
    float top = card.top;               // where the next part begins

    // The date, and the time.
    if (c.time) {
        WCHAR date[80] = L"";
        GetDateFormatEx(LOCALE_NAME_USER_DEFAULT, 0, nullptr, L"dddd, d MMMM", date, 80, nullptr);
        if (g_timerEnd > Now()) {       // a timer is running: what is left of it, where the date was
            WCHAR left[24] = L"";
            TimerText((int)(g_timerEnd - Now() + 0.5), left);
            _snwprintf(date, 79, L"Minutnik   %s", left);
        }
        Com<IDWriteTextFormat> big; format(big, L"Segoe UI", DWRITE_FONT_WEIGHT_LIGHT, g_cfg.clockSeconds ? 80.0f : 104.0f, true);
        Com<IDWriteTextFormat> small; format(small, L"Segoe UI", DWRITE_FONT_WEIGHT_SEMI_BOLD, 18.0f, true);
        const float ch = (float)kTimeH * s;
        if (small.p) {
            brush->SetColor(D2D1::ColorF(1, 1, 1, 0.74f));
            rt->DrawText(date, (UINT32)wcslen(date), small,
                         D2D1::RectF(card.left, top + ch * 0.13f, card.right, top + ch * 0.31f), brush);
        }
        if (big.p) {
            brush->SetColor(D2D1::ColorF(1, 1, 1, 0.97f));
            rt->DrawText(g_clock.shown, (UINT32)wcslen(g_clock.shown), big,
                         D2D1::RectF(card.left, top + ch * 0.27f, card.right, top + ch * 0.93f), brush);
        }
        top += ch;
    }

    // The month: today on a disc of light. Under the time it follows a
    // hairline; on a card of its own it has the month's name over it.
    if (c.cal && g_clock.weeks > 0) {
        int lead = 0, days = 30, today = 1;
        CalendarWeeks(&lead, &days, &today);
        const float cellW = (card.right - card.left - 2.0f * padX) / 7.0f, rowH = 27.0f * s, headH = 26.0f * s;
        float y0;
        if (c.time) {
            hairline(top - 4.0f * s);
            y0 = top + 4.0f * s;
        } else {
            WCHAR month[80] = L"";
            GetDateFormatEx(LOCALE_NAME_USER_DEFAULT, 0, nullptr, L"MMMM yyyy", month, 80, nullptr);
            if (month[0]) CharUpperBuffW(month, 1);
            Com<IDWriteTextFormat> title; format(title, L"Segoe UI", DWRITE_FONT_WEIGHT_SEMI_BOLD, 19.0f, true);
            if (title.p) {
                brush->SetColor(D2D1::ColorF(1, 1, 1, 0.92f));
                rt->DrawText(month, (UINT32)wcslen(month), title, D2D1::RectF(card.left, top + 14.0f * s, card.right, top + 58.0f * s), brush);
            }
            y0 = top + 58.0f * s;
        }
        Com<IDWriteTextFormat> head; format(head, L"Segoe UI", DWRITE_FONT_WEIGHT_SEMI_BOLD, 12.0f, true);
        Com<IDWriteTextFormat> day; format(day, L"Segoe UI", DWRITE_FONT_WEIGHT_NORMAL, 14.0f, true);
        Com<IDWriteTextFormat> bold; format(bold, L"Segoe UI", DWRITE_FONT_WEIGHT_SEMI_BOLD, 14.0f, true);
        static const wchar_t* const kNames[7] = { L"Pn", L"Wt", L"Śr", L"Cz", L"Pt", L"So", L"Nd" };
        if (head.p) {
            for (int i = 0; i < 7; ++i) {
                brush->SetColor(D2D1::ColorF(1, 1, 1, i >= 5 ? 0.36f : 0.50f));
                const float x = card.left + padX + cellW * (float)i;
                rt->DrawText(kNames[i], (UINT32)wcslen(kNames[i]), head, D2D1::RectF(x, y0, x + cellW, y0 + headH), brush);
            }
        }
        for (int d = 1; d <= days && day.p && bold.p; ++d) {
            const int at = lead + d - 1, col = at % 7, row = at / 7;
            if (row >= g_clock.weeks) break;
            const float x = card.left + padX + cellW * (float)col, y = y0 + headH + rowH * (float)row;
            WCHAR text[4] = L"";
            _snwprintf(text, 3, L"%d", d);
            if (d == today) {
                brush->SetColor(D2D1::ColorF(1, 1, 1, 0.92f));
                rt->FillEllipse(D2D1::Ellipse(D2D1::Point2F(x + cellW / 2.0f, y + rowH / 2.0f), 12.5f * s, 12.5f * s), brush);
                brush->SetColor(D2D1::ColorF(0.07f, 0.08f, 0.10f, 1.0f));
                rt->DrawText(text, (UINT32)wcslen(text), bold, D2D1::RectF(x, y, x + cellW, y + rowH), brush);
            } else {
                brush->SetColor(D2D1::ColorF(1, 1, 1, col >= 5 ? 0.52f : 0.86f));
                rt->DrawText(text, (UINT32)wcslen(text), day, D2D1::RectF(x, y, x + cellW, y + rowH), brush);
            }
        }
        top += (float)CalendarH(c) * s;
    }

    // What is playing: the cover, the title, who by, and three buttons.
    for (RECT& b : c.btn) b = RECT{};
    if (c.music) {
        const bool big = MusicBig(c), alone = !c.time && !c.cal;
        if (!alone) hairline(top);
        const bool live = g_music.wnd != nullptr;
        const std::wstring title  = !g_music.title.empty() ? g_music.title : L"Spotify";
        const std::wstring artist = !g_music.title.empty() ? g_music.artist : (live ? L"Nic nie gra" : L"Nie jest uruchomiony");
        // The cover, if it is the one of this song.
        Com<ID2D1Bitmap> art;
        AcquireSRWLockShared(&g_cover.lock);
        if (g_cfg.musicCover && !g_cover.px.empty() && !g_music.title.empty() && g_cover.have == g_music.artist + L"\n" + g_music.title)
            rt->CreateBitmap(D2D1::SizeU((UINT32)g_cover.w, (UINT32)g_cover.h), g_cover.px.data(), (UINT32)g_cover.w * 4,
                             D2D1::BitmapProperties(D2D1::PixelFormat(DXGI_FORMAT_B8G8R8A8_UNORM, D2D1_ALPHA_MODE_PREMULTIPLIED)), &art);
        ReleaseSRWLockShared(&g_cover.lock);
        const auto picture = [&](const D2D1_RECT_F& at, float corner) {
            const D2D1_ROUNDED_RECT rr = D2D1::RoundedRect(at, corner, corner);
            Com<ID2D1BitmapBrush> fill;
            if (art.p && SUCCEEDED(rt->CreateBitmapBrush(art, &fill)) && fill.p) {
                const D2D1_SIZE_F size = art->GetSize();
                fill->SetInterpolationMode(D2D1_BITMAP_INTERPOLATION_MODE_LINEAR);
                fill->SetTransform(D2D1::Matrix3x2F::Scale((at.right - at.left) / size.width, (at.bottom - at.top) / size.height) *
                                   D2D1::Matrix3x2F::Translation(at.left, at.top));
                rt->FillRoundedRectangle(rr, fill);
            } else {
                brush->SetColor(D2D1::ColorF(1, 1, 1, 0.08f));
                rt->FillRoundedRectangle(rr, brush);
                Com<IDWriteTextFormat> note; format(note, L"Segoe MDL2 Assets", DWRITE_FONT_WEIGHT_NORMAL, (at.right - at.left) / s * 0.30f, true);
                if (note.p) { brush->SetColor(D2D1::ColorF(1, 1, 1, 0.35f)); rt->DrawText(L"", 1, note, at, brush); }
            }
            brush->SetColor(D2D1::ColorF(1, 1, 1, 0.14f));
            rt->DrawRoundedRectangle(rr, brush, 1.0f);
        };
        const float bs = 38.0f * s, gap = 4.0f * s;
        Com<IDWriteTextFormat> glyph; format(glyph, L"Segoe MDL2 Assets", DWRITE_FONT_WEIGHT_NORMAL, 16.0f, true);
        Com<IDWriteTextFormat> ft; format(ft, L"Segoe UI", DWRITE_FONT_WEIGHT_SEMI_BOLD, big ? 18.0f : 16.0f, big);
        Com<IDWriteTextFormat> fa; format(fa, L"Segoe UI", DWRITE_FONT_WEIGHT_NORMAL, big ? 14.5f : 13.5f, big);
        for (IDWriteTextFormat* f : { ft.p, fa.p }) {
            if (!f) continue;
            Com<IDWriteInlineObject> dots;
            g_dw->CreateEllipsisTrimmingSign(f, &dots);
            const DWRITE_TRIMMING trim{ DWRITE_TRIMMING_GRANULARITY_CHARACTER, 0, 0 };
            f->SetTrimming(&trim, dots.p);
        }
        static const wchar_t* const kGlyph[3] = { L"", L"", L"" };
        const auto buttons = [&](float left, float cy) {
            for (int i = 0; i < 3; ++i) {
                const float x = left + (bs + gap) * (float)i;
                const D2D1_RECT_F r = D2D1::RectF(x, cy - bs / 2.0f, x + bs, cy + bs / 2.0f);
                c.btn[i] = RECT{ (LONG)r.left, (LONG)r.top, (LONG)r.right, (LONG)r.bottom };
                if (i == 1 || c.hot == i) {
                    brush->SetColor(D2D1::ColorF(1, 1, 1, c.hot == i ? 0.22f : 0.10f));
                    rt->FillEllipse(D2D1::Ellipse(D2D1::Point2F(x + bs / 2.0f, cy), bs / 2.0f, bs / 2.0f), brush);
                }
                if (glyph.p) {
                    const wchar_t* g = i == 1 && g_music.playing ? L"" : kGlyph[i];
                    brush->SetColor(D2D1::ColorF(1, 1, 1, live ? 0.95f : 0.40f));
                    rt->DrawText(g, 1, glyph, r, brush);
                }
            }
        };
        const float row = bs * 3.0f + gap * 2.0f;
        if (big) {
            // The cover, large; under it the title and the artist, centred; under those the buttons.
            const float side = 250.0f * s, cx = (card.left + card.right) / 2.0f, y = top + 30.0f * s;
            picture(D2D1::RectF(cx - side / 2.0f, y, cx + side / 2.0f, y + side), 18.0f * s);
            if (ft.p) {
                brush->SetColor(D2D1::ColorF(1, 1, 1, 0.96f));
                rt->DrawText(title.c_str(), (UINT32)title.size(), ft, D2D1::RectF(card.left + padX, y + side + 14.0f * s, card.right - padX, y + side + 40.0f * s), brush);
            }
            if (fa.p && !artist.empty()) {
                brush->SetColor(D2D1::ColorF(1, 1, 1, 0.60f));
                rt->DrawText(artist.c_str(), (UINT32)artist.size(), fa, D2D1::RectF(card.left + padX, y + side + 40.0f * s, card.right - padX, y + side + 62.0f * s), brush);
            }
            buttons(cx - row / 2.0f, y + side + 92.0f * s);
        } else {
            const float mh = (float)kMusicH * s, cy = top + mh / 2.0f + (alone ? 0.0f : 1.0f * s);
            const float right = card.right - padX + 8.0f * s;
            buttons(right - row, cy);
            float textL = card.left + padX;
            if (art.p) {
                const float side = 52.0f * s;
                picture(D2D1::RectF(textL - 6.0f * s, cy - side / 2.0f, textL - 6.0f * s + side, cy + side / 2.0f), 9.0f * s);
                textL += side + 6.0f * s;
            }
            const float textR = right - row - 12.0f * s;
            const bool two = !artist.empty();
            if (ft.p) {
                brush->SetColor(D2D1::ColorF(1, 1, 1, 0.95f));
                rt->DrawText(title.c_str(), (UINT32)title.size(), ft, D2D1::RectF(textL, cy - (two ? 23.0f : 12.0f) * s, textR, cy + (two ? 1.0f : 12.0f) * s), brush);
            }
            if (fa.p && two) {
                brush->SetColor(D2D1::ColorF(1, 1, 1, 0.58f));
                rt->DrawText(artist.c_str(), (UINT32)artist.size(), fa, D2D1::RectF(textL, cy + 1.0f * s, textR, cy + 23.0f * s), brush);
            }
        }
    }
    rt->EndDraw();
    GdiFlush();
}

// The wallpaper behind the card, if it can be seen right now. The card
// itself must be fully see-through when this is called.
bool ClockGrab(ClockCard& c) {
    c.tried = Now();
    if (ClockCovered(c.card)) return false;
    std::vector<UINT32> px;
    int bw = 0, bh = 0;
    if (!GrabBlurred(c.card, 56, px, bw, bh)) return false;
    c.back.swap(px);
    c.bw = bw;
    c.bh = bh;
    return true;
}

void ClockShow();
void ClockTime(WCHAR out[16]) {
    GetTimeFormatEx(LOCALE_NAME_USER_DEFAULT, 0, nullptr, g_cfg.clockSeconds ? L"HH:mm:ss" : L"HH:mm", out, 16);
}
int ClockDay() { SYSTEMTIME st{}; GetLocalTime(&st); return st.wDay; }

// The cards taken away at once and laid out afresh: what goes on them has changed.
void ClockRebuild() {
    g_clock.alpha = 0.0f;
    ClockPresentAll();
    DwmFlush();
    DwmFlush();
    ClockShow();
}

LRESULT CALLBACK ClockProc(HWND wnd, UINT msg, WPARAM wp, LPARAM lp) {
    ClockCard* card = nullptr;
    for (int i = 0; i < g_cardCount; ++i) if (g_cards[i].wnd == wnd) card = &g_cards[i];
    if (!card) return DefWindowProcW(wnd, msg, wp, lp);
    const auto buttonAt = [&](LPARAM at) {
        const POINT p{ GET_X_LPARAM(at), GET_Y_LPARAM(at) };
        for (int i = 0; i < 3; ++i) if (PtInRect(&card->btn[i], p)) return i;
        return -1;
    };
    switch (msg) {
    case WM_TIMER: {
        // The first card's clock ticks for them all.
        if (card != &g_cards[0] || g_clock.target <= 0.0f || g_clock.anim) return 0;
        const bool musicNow = g_cfg.clockMusic && (MusicPoll(), g_music.wnd != nullptr);
        const bool tune = g_cfg.clockMusic;
        // A month with a row more or fewer, Spotify started or closed: laid out again.
        if ((g_clock.weeks > 0 && CalendarWeeks() != g_clock.weeks) || musicNow != g_clock.music) {
            ClockRebuild();
            return 0;
        }
        WCHAR now[16] = L"";
        ClockTime(now);
        static bool timing = false;
        const bool newTime = wcscmp(now, g_clock.shown) != 0 || g_timerEnd > 0.0 || timing;
        timing = g_timerEnd > 0.0;
        const bool newDay  = ClockDay() != g_clock.day;
        static std::wstring drawnTitle, drawnArtist;
        static bool drawnPlaying = false;
        const bool newTune = tune && (drawnTitle != g_music.title || drawnArtist != g_music.artist || drawnPlaying != g_music.playing);
        if (newTime) wcscpy(g_clock.shown, now);
        if (newDay) g_clock.day = ClockDay();
        if (newTune) { drawnTitle = g_music.title; drawnArtist = g_music.artist; drawnPlaying = g_music.playing; }
        if (tune && g_cfg.musicCover) WantCover(g_music.artist, g_music.title);
        for (int i = 0; i < g_cardCount; ++i) {
            ClockCard& c = g_cards[i];
            bool redraw = (c.time && (newTime || newDay)) || (c.cal && newDay) || (c.music && newTune);
            // Still without its glass: looked for again when nothing is in the way.
            if (c.back.empty() && Now() - c.tried > 3.0 && !ClockCovered(c.card)) {
                const float was = g_clock.alpha;
                g_clock.alpha = 0.0f;
                ClockPresent(c);
                DwmFlush();
                DwmFlush();
                if (ClockGrab(c)) redraw = true;
                g_clock.alpha = was;
                if (!redraw) ClockPresent(c);
            }
            if (redraw) { ClockRender(c); ClockPresent(c); }
            SetWindowPos(c.wnd, HWND_BOTTOM, 0, 0, 0, 0, SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE);
        }
        return 0;
    }
    case WM_MOUSEACTIVATE:
        return MA_NOACTIVATE;
    case WM_MOUSEMOVE: {
        const int hot = buttonAt(lp);
        if (hot != card->hot) {
            card->hot = hot;
            TRACKMOUSEEVENT tme{ sizeof(tme), TME_LEAVE, wnd, 0 };
            TrackMouseEvent(&tme);
            ClockRender(*card);
            ClockPresent(*card);
        }
        return 0;
    }
    case WM_MOUSELEAVE:
        if (card->hot != -1) { card->hot = -1; ClockRender(*card); ClockPresent(*card); }
        return 0;
    case WM_LBUTTONUP: {
        const int b = buttonAt(lp);
        if (b >= 0) {
            MusicKey(b);
            if (b == 1) g_music.playing = !g_music.playing;    // shown at once; Spotify's own word follows within a second
            ClockRender(*card);
            ClockPresent(*card);
        }
        return 0;
    }
    }
    return DefWindowProcW(wnd, msg, wp, lp);
}

void ClockDestroyCards() {
    for (int i = 0; i < kMaxCards; ++i) {
        ClockCard& c = g_cards[i];
        if (c.wnd) { HWND w = c.wnd; c.wnd = nullptr; DestroyWindow(w); }
        c.surf.Free();
        c.back.clear();
        c = ClockCard{};
    }
    g_cardCount = 0;
}

struct ClockScreen { RECT work; UINT dpi; bool primary; };
BOOL CALLBACK ClockScreenProc(HMONITOR mon, HDC, LPRECT, LPARAM lp) {
    auto* list = (std::vector<ClockScreen>*)lp;
    MONITORINFO mi{};
    mi.cbSize = sizeof(mi);
    if (!GetMonitorInfoW(mon, &mi)) return TRUE;
    UINT dx = 96, dy = 96;
    if (FAILED(GetDpiForMonitor(mon, MDT_EFFECTIVE_DPI, &dx, &dy)) || !dx) dx = 96;
    list->push_back(ClockScreen{ mi.rcWork, dx, (mi.dwFlags & MONITORINFOF_PRIMARY) != 0 });
    return TRUE;
}

// The icons are gone: the cards come. The time on the main monitor; with more
// monitors the month moves to the next one (the leftmost first) and what is
// playing to the one after - each screen its own card. Whatever has no
// monitor of its own stays on the main one, under the time.
void ClockShow() {
    if (!g_cfg.desktopClock) return;
    static bool registered = false;
    if (!registered) {
        WNDCLASSEXW wc{};
        wc.cbSize        = sizeof(wc);
        wc.lpfnWndProc   = ClockProc;
        wc.hInstance     = GetModuleHandleW(nullptr);
        wc.hCursor       = LoadCursorW(nullptr, IDC_ARROW);
        wc.lpszClassName = kClockClass;
        registered = RegisterClassExW(&wc) != 0;
    }
    ClockDestroyCards();
    std::vector<ClockScreen> screens;
    EnumDisplayMonitors(nullptr, nullptr, ClockScreenProc, (LPARAM)&screens);
    if (screens.empty()) return;
    std::stable_sort(screens.begin(), screens.end(), [](const ClockScreen& a, const ClockScreen& b) {
        if (a.primary != b.primary) return a.primary;
        return a.work.left < b.work.left;
    });
    if (g_cfg.clockMusic) { g_music.scanned = -100.0; MusicPoll(); }
    if (g_cfg.clockMusic && g_cfg.musicCover) WantCover(g_music.artist, g_music.title);
    g_clock.music = g_cfg.clockMusic && g_music.wnd != nullptr;
    g_clock.weeks = g_cfg.clockCalendar ? CalendarWeeks() : 0;
    ClockTime(g_clock.shown);
    g_clock.day = ClockDay();
    g_clock.alpha = 0.0f;

    // What goes where.
    const int spare = g_cfg.clockSpread ? (int)screens.size() - 1 : 0;
    const bool parts[2] = { g_clock.weeks > 0, g_clock.music };        // the month, the music
    g_cards[0].time = true;
    int used = 1;
    for (int k = 0; k < 2; ++k) {
        if (!parts[k]) continue;
        ClockCard& c = used - 1 < spare && used < kMaxCards ? g_cards[used++] : g_cards[0];
        (k == 0 ? c.cal : c.music) = true;
    }
    int glassy = 0;
    for (int i = 0; i < used; ++i) {
        ClockCard& c = g_cards[i];
        const ClockScreen& scr = screens[(size_t)i];
        c.s = (float)scr.dpi / 96.0f;
        const int tall = (c.time ? kTimeH : 0) + (c.cal ? CalendarH(c) : 0) + (c.music ? MusicH(c) : 0);
        const int w = MulDiv(430, (int)scr.dpi, 96), h = MulDiv(tall, (int)scr.dpi, 96), m = MulDiv(40, (int)scr.dpi, 96);
        const int x = (scr.work.left + scr.work.right - w) / 2;
        const int y = (scr.work.top + scr.work.bottom - h) / 2 - MulDiv(36, (int)scr.dpi, 96);
        c.card = RECT{ x, y, x + w, y + h };
        c.rc   = RECT{ x - m, y - m, x + w + m, y + h + m + m / 2 };
        // The card with the buttons takes clicks; the others let them through to the desktop.
        c.wnd = CreateWindowExW(WS_EX_LAYERED | WS_EX_TOOLWINDOW | WS_EX_NOACTIVATE | (c.music ? 0 : WS_EX_TRANSPARENT),
                                kClockClass, L"", WS_POPUP, 0, 0, 0, 0, nullptr, nullptr, GetModuleHandleW(nullptr), nullptr);
        if (!c.wnd) continue;
        g_cardCount = i + 1;
        if (ClockGrab(c)) ++glassy;         // it is not on screen yet
        ClockRender(c);
        ClockPresent(c);
        SetWindowPos(c.wnd, HWND_BOTTOM, c.rc.left, c.rc.top, c.rc.right - c.rc.left, c.rc.bottom - c.rc.top,
                     SWP_NOACTIVATE | SWP_SHOWWINDOW);
    }
    if (!g_cardCount || !g_cards[0].wnd) { ClockDestroyCards(); return; }
    SetTimer(g_cards[0].wnd, 1, 1000, nullptr);
    g_clock.target = 1.0f;
    g_clock.anim = true;
    g_clock.last = Now();
    static int said = 0;
    if (said++ < 4) SLog(L"clock: %d card%s on %d monitor%s (%d with the wallpaper blurred behind)%s%s", g_cardCount,
                         g_cardCount == 1 ? L"" : L"s", (int)screens.size(), screens.size() == 1 ? L"" : L"s", glassy,
                         g_clock.weeks ? L", calendar" : L"", g_clock.music ? L", Spotify" : L"");
}

void ClockHide() {
    if (!g_cardCount || g_clock.target == 0.0f) return;
    g_clock.target = 0.0f;
    g_clock.anim = true;
    g_clock.last = Now();
}

void StepClock() {
    DesktopClock& c = g_clock;
    if (!c.anim) return;
    const double now = Now();
    const float dt = (float)std::clamp(now - c.last, 0.0, 0.05);
    c.last = now;
    const float step = dt / (c.target > 0.0f ? 0.32f : 0.18f);
    c.alpha = c.target > c.alpha ? std::min(c.target, c.alpha + step) : std::max(c.target, c.alpha - step);
    ClockPresentAll();
    if (c.alpha == c.target) {
        c.anim = false;
        if (c.target == 0.0f) ClockDestroyCards();
    }
}

void ClockDestroy() {
    ClockDestroyCards();
    g_clock.anim = false;
    g_clock.alpha = g_clock.target = 0.0f;
    UnregisterClassW(kClockClass, GetModuleHandleW(nullptr));
}

// -----------------------------------------------------------------------------
// The button that hides the desktop's icons
// -----------------------------------------------------------------------------
// A small button on the taskbar, just left of the notification area. A click
// fades the icons of the desktop out; another fades them back in. The list of
// icons is made see-through step by step (Windows allows that for a window
// inside another since Windows 8). Once fully see-through it is hidden as
// well: the wallpaper is painted by the desktop only where that list is not,
// and left merely invisible, the list had the wallpaper go blank behind it
// after a while. Coming back it is shown while still see-through, waited
// for, and only then faded in. The fading is the launcher thread's.

constexpr WCHAR kIconsClass[] = L"SevenedgeIconsButton";
struct IconsToggle {
    std::atomic<HWND> button{nullptr};  // made, painted and destroyed by the taskbar's thread
    HWND   list = nullptr;              // the list that was last faded
    bool   hidden = false;              // the icons are (being) hidden
    bool   on = false;                  // a fade is running
    int    hot = -1;                    // the cell of the button the pointer is on
    float  alpha = 1.0f;
    double last = 0.0;
    HFONT  font = nullptr;
    UINT   fontDpi = 0;
} g_icons;

HWND FindDesktopList() {
    HWND view = nullptr;
    if (HWND prog = FindWindowW(L"Progman", nullptr)) view = FindWindowExW(prog, nullptr, L"SHELLDLL_DefView", nullptr);
    for (HWND w = nullptr; !view && (w = FindWindowExW(nullptr, w, L"WorkerW", nullptr)) != nullptr;)
        view = FindWindowExW(w, nullptr, L"SHELLDLL_DefView", nullptr);
    return view ? FindWindowExW(view, nullptr, L"SysListView32", nullptr) : nullptr;
}

void StepIconsFade() {
    IconsToggle& ic = g_icons;
    if (!ic.on) return;
    if (!ic.list || !IsWindow(ic.list)) { ic.on = false; return; }
    const double now = Now();
    const float dt = (float)std::clamp(now - ic.last, 0.0, 0.05);
    ic.last = now;
    const float to = ic.hidden ? 0.0f : 1.0f, step = dt / (ic.hidden ? 0.22f : 0.30f);
    ic.alpha = to > ic.alpha ? std::min(to, ic.alpha + step) : std::max(to, ic.alpha - step);
    const float e = ic.alpha * ic.alpha * (3.0f - 2.0f * ic.alpha);
    SetLayeredWindowAttributes(ic.list, 0, (BYTE)std::lround(255.0f * e), LWA_ALPHA);
    if (ic.alpha == to) {
        ic.on = false;
        if (ic.hidden) {
            ShowWindowAsync(ic.list, SW_HIDE);  // out of the wallpaper's way
            if (HWND view = GetParent(ic.list)) RedrawWindow(GetParent(view) ? GetParent(view) : view, nullptr, nullptr,
                                                             RDW_INVALIDATE | RDW_ERASE | RDW_ALLCHILDREN);
            ClockShow();                        // the desktop is empty: the clock comes
        }
    }
}

void ToggleIcons() {
    IconsToggle& ic = g_icons;
    HWND list = FindDesktopList();
    if (!list) { SLog(L"icons: the desktop's icon list was not found"); return; }
    if (list != ic.list || (!ic.on && ic.hidden != (IsWindowVisible(list) == 0))) {     // not as it was left: as it is found
        ic.list = list;
        ic.hidden = IsWindowVisible(list) == 0;
        ic.alpha = ic.hidden ? 0.0f : 1.0f;
        ic.on = false;
    }
    EnableWindow(list, TRUE);                   // an earlier version of this mod switched it off while hidden
    const LONG_PTR ex = GetWindowLongPtrW(list, GWL_EXSTYLE);
    if (!(ex & WS_EX_LAYERED)) SetWindowLongPtrW(list, GWL_EXSTYLE, ex | WS_EX_LAYERED);
    const float e = ic.alpha * ic.alpha * (3.0f - 2.0f * ic.alpha);
    const bool can = SetLayeredWindowAttributes(list, 0, (BYTE)std::lround(255.0f * e), LWA_ALPHA) != 0;
    ic.hidden = !ic.hidden;
    if (!ic.hidden) {
        if (can && !IsWindowVisible(list)) {
            ShowWindow(list, SW_SHOWNA);        // still fully see-through
            UpdateWindow(list);
        }
        ClockHide();
    }
    if (!can) {
        // No fading on this Windows: there or not there.
        if (!(ex & WS_EX_LAYERED)) SetWindowLongPtrW(list, GWL_EXSTYLE, ex);
        ShowWindow(list, ic.hidden ? SW_HIDE : SW_SHOWNA);
        ic.alpha = ic.hidden ? 0.0f : 1.0f;
        if (ic.hidden) ClockShow();
    } else {
        ic.on = true;
        ic.last = Now();
    }
    if (g_cfg.iconsRemember) Wh_SetIntValue(L"iconsHidden", ic.hidden ? 1 : 0);
    static int said = 0;
    if (said++ < 3) SLog(L"icons: %s, %s", ic.hidden ? L"hiding" : L"showing", can ? L"fading" : L"at once (the fade was refused)");
    if (HWND b = ic.button.load()) InvalidateRect(b, nullptr, FALSE);
}

// The button has a cell for each thing it does, left to right: 0 the eye
// (the desktop's icons), 1 the switch of the animations.
int ButtonCells(int kinds[2]) {
    int n = 0;
    if (g_cfg.iconsButton)  kinds[n++] = 0;
    if (g_cfg.motionSwitch) kinds[n++] = 1;
    return n;
}

// The animations of SEVENEDGE Motion, off and on. Off is said to every
// program at once by an event with a name, kept in existence for as long as
// it lasts: Motion looks for it before it animates anything. Launcher thread.
HANDLE g_motionEvent = nullptr;

// A program with the whole screen to itself - a game in exclusive full
// screen: the same word to Motion, for as long as it lasts. Launcher thread.
HANDLE g_motionAuto = nullptr;

void CheckFullScreen() {
    QUERY_USER_NOTIFICATION_STATE st = QUNS_ACCEPTS_NOTIFICATIONS;
    const bool game = g_cfg.motionAuto && SUCCEEDED(SHQueryUserNotificationState(&st)) && st == QUNS_RUNNING_D3D_FULL_SCREEN;
    if (game == (g_motionAuto != nullptr)) return;
    if (game) {
        g_motionAuto = CreateEventW(nullptr, TRUE, TRUE, L"Local\\SevenEdge.Motion.Paused");
    } else {
        CloseHandle(g_motionAuto);
        g_motionAuto = nullptr;
    }
    SLog(L"motion: a game has the screen to itself - animations %s", game ? L"off" : L"on again");
}

void ToggleMotion() {
    if (g_motionEvent) {
        CloseHandle(g_motionEvent);
        g_motionEvent = nullptr;
    } else {
        g_motionEvent = CreateEventW(nullptr, TRUE, TRUE, L"Local\\SevenEdge.Motion.Paused");
    }
    g_motionOff = g_motionEvent != nullptr;
    SLog(L"motion: the animations are switched %s", g_motionOff.load() ? L"off" : L"on");
    if (HWND b = g_icons.button.load()) InvalidateRect(b, nullptr, FALSE);
}

LRESULT CALLBACK IconsButtonProc(HWND wnd, UINT msg, WPARAM wp, LPARAM lp) {
    int kinds[2] = { 0, 0 };
    const int cells = std::max(1, ButtonCells(kinds));
    RECT rc{};
    GetClientRect(wnd, &rc);
    const int cw = std::max<LONG>(1, rc.right / cells);
    switch (msg) {
    case WM_ERASEBKGND:
        return 1;
    case WM_PAINT: {
        PAINTSTRUCT ps{};
        HDC dc = BeginPaint(wnd, &ps);
        // Black is the taskbar's own glass; a dark grey over it, a faint veil.
        FillRect(dc, &rc, (HBRUSH)GetStockObject(BLACK_BRUSH));
        UINT dpi = GetDpiForWindow(wnd);
        if (!dpi) dpi = 96;
        if (!g_icons.font || g_icons.fontDpi != dpi) {
            if (g_icons.font) DeleteObject(g_icons.font);
            g_icons.font = CreateFontW(-MulDiv(16, (int)dpi, 96), 0, 0, 0, FW_NORMAL, FALSE, FALSE, FALSE, DEFAULT_CHARSET,
                                       OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS, ANTIALIASED_QUALITY, DEFAULT_PITCH,
                                       L"Segoe MDL2 Assets");
            g_icons.fontDpi = dpi;
        }
        HGDIOBJ old = g_icons.font ? SelectObject(dc, g_icons.font) : nullptr;
        SetBkMode(dc, TRANSPARENT);
        for (int i = 0; i < cells; ++i) {
            RECT cell{ i * cw, 0, i == cells - 1 ? rc.right : (i + 1) * cw, rc.bottom };
            if (g_icons.hot == i) {
                HBRUSH hot = CreateSolidBrush(RGB(48, 48, 48));
                FillRect(dc, &cell, hot);
                DeleteObject(hot);
            }
            if (kinds[i] == 0) {
                // An eye; struck through while the icons are hidden.
                SetTextColor(dc, RGB(255, 255, 255));
                DrawTextW(dc, g_icons.hidden ? L"" : L"", 1, &cell, DT_CENTER | DT_VCENTER | DT_SINGLELINE);
            } else {
                // What a click would do, as on a player: pause them, or - amber, while they are off - play.
                const bool off = g_motionOff.load();
                SetTextColor(dc, off ? RGB(255, 196, 92) : RGB(255, 255, 255));
                DrawTextW(dc, off ? L"" : L"", 1, &cell, DT_CENTER | DT_VCENTER | DT_SINGLELINE);
            }
        }
        if (old) SelectObject(dc, old);
        EndPaint(wnd, &ps);
        return 0;
    }
    case WM_MOUSEMOVE: {
        const int cell = std::clamp(GET_X_LPARAM(lp) / cw, 0, cells - 1);
        if (g_icons.hot != cell) {
            g_icons.hot = cell;
            TRACKMOUSEEVENT tme{ sizeof(tme), TME_LEAVE, wnd, 0 };
            TrackMouseEvent(&tme);
            InvalidateRect(wnd, nullptr, FALSE);
        }
        return 0;
    }
    case WM_MOUSELEAVE:
        g_icons.hot = -1;
        InvalidateRect(wnd, nullptr, FALSE);
        return 0;
    case WM_LBUTTONUP: {
        const int cell = std::clamp(GET_X_LPARAM(lp) / cw, 0, cells - 1);
        if (HWND to = g_wnd.load()) PostMessageW(to, WM_APP_ICONS, (WPARAM)kinds[cell], 0);
        return 0;
    }
    case WM_NCDESTROY:
        if (g_icons.font) { DeleteObject(g_icons.font); g_icons.font = nullptr; g_icons.fontDpi = 0; }
        g_icons.button = nullptr;
        break;
    }
    return DefWindowProcW(wnd, msg, wp, lp);
}

// Made, and kept in its place: left of the notification area of the main
// taskbar. On the taskbar's own thread.
void PlaceIconsButtonOnTray(HWND tray) {
    if (GetWindowThreadProcessId(tray, nullptr) != GetCurrentThreadId()) return;
    HWND button = g_icons.button.load();
    HWND notify = FindWindowExW(tray, nullptr, L"TrayNotifyWnd", nullptr);
    RECT tr{}, nr{};
    int kinds[2] = { 0, 0 };
    const int cells = ButtonCells(kinds);
    const bool can = cells > 0 && !g_stop && notify && GetClientRect(tray, &tr) && GetWindowRect(notify, &nr) &&
                     tr.right > tr.bottom * 3;                  // a taskbar lying along the top or bottom
    if (!can) {
        if (button) DestroyWindow(button);
        return;
    }
    MapWindowPoints(nullptr, tray, (POINT*)&nr, 2);
    UINT dpi = GetDpiForWindow(tray);
    if (!dpi) dpi = 96;
    const int w = MulDiv(cells > 1 ? 36 : 40, (int)dpi, 96) * cells;
    if (button && (!IsWindow(button) || GetParent(button) != tray)) button = nullptr;
    if (!button) {
        static bool registered = false;
        if (!registered) {
            WNDCLASSEXW wc{};
            wc.cbSize        = sizeof(wc);
            wc.lpfnWndProc   = IconsButtonProc;
            wc.hInstance     = GetModuleHandleW(nullptr);
            wc.hCursor       = LoadCursorW(nullptr, IDC_ARROW);
            wc.lpszClassName = kIconsClass;
            registered = RegisterClassExW(&wc) != 0;
        }
        button = CreateWindowExW(WS_EX_NOACTIVATE, kIconsClass, L"", WS_CHILD | WS_CLIPSIBLINGS, 0, 0, 0, 0,
                                 tray, nullptr, GetModuleHandleW(nullptr), nullptr);
        if (!button) return;
        g_icons.button = button;
        SLog(L"icons: button placed on the taskbar, by the taskbar's own thread");
    }
    RECT now{};
    GetWindowRect(button, &now);
    MapWindowPoints(nullptr, tray, (POINT*)&now, 2);
    if (now.left != nr.left - w || now.top != 0 || now.right - now.left != w || now.bottom - now.top != tr.bottom ||
        !IsWindowVisible(button))
        SetWindowPos(button, HWND_TOP, nr.left - w, 0, w, tr.bottom, SWP_NOACTIVATE | SWP_SHOWWINDOW);
    InvalidateRect(button, nullptr, FALSE);
}

// Asks the taskbar's thread to see to the button. Launcher thread.
void PlaceIconsButton() {
    if (!g_iconsMsg) g_iconsMsg = RegisterWindowMessageW(L"SevenEdge.Launcher.IconsButton");
    if (HWND tray = FindWindowW(L"Shell_TrayWnd", nullptr)) PostMessageW(tray, g_iconsMsg, 0, 0);
}

void DestroyIconsButton() {
    g_icons.on = false;
    if (HWND list = FindDesktopList()) {    // the mod is going: the icons back, and as they were
        const LONG_PTR ex = GetWindowLongPtrW(list, GWL_EXSTYLE);
        if (g_icons.list == list && (ex & WS_EX_LAYERED)) {
            SetLayeredWindowAttributes(list, 0, 255, LWA_ALPHA);
            SetWindowLongPtrW(list, GWL_EXSTYLE, ex & ~(LONG_PTR)WS_EX_LAYERED);
        }
        EnableWindow(list, TRUE);
        if (g_icons.hidden || !IsWindowVisible(list)) ShowWindowAsync(list, SW_SHOWNA);
        g_icons.hidden = false;
        g_icons.alpha = 1.0f;
    }
    ClockDestroy();
    if (g_motionEvent) { CloseHandle(g_motionEvent); g_motionEvent = nullptr; }     // the animations: on again
    if (g_motionAuto)  { CloseHandle(g_motionAuto);  g_motionAuto = nullptr; }
    g_motionOff = false;
    // The button is its own thread's to destroy: it is asked to.
    if (HWND b = g_icons.button.load()) {
        DWORD_PTR res = 0;
        SendMessageTimeoutW(b, WM_CLOSE, 0, 0, SMTO_ABORTIFHUNG | SMTO_BLOCK, 1000, &res);
    }
    UnregisterClassW(kIconsClass, GetModuleHandleW(nullptr));
}

// The compositor, watched. When it fails, Windows starts it again - every
// screen goes black for a moment and windows may come back wrong. Whether
// that happened, and when, goes in the log: it says more than any
// description of the screens going black.
struct DwmWatch { DWORD pid = 0; FILETIME born{}; } g_dwm;

DWORD FindDwm(FILETIME& born) {
    DWORD session = 0, found = 0;
    ProcessIdToSessionId(GetCurrentProcessId(), &session);
    HANDLE snap = CreateToolhelp32Snapshot(TH32CS_SNAPPROCESS, 0);
    if (snap == INVALID_HANDLE_VALUE) return 0;
    PROCESSENTRY32W pe{};
    pe.dwSize = sizeof(pe);
    for (BOOL ok = Process32FirstW(snap, &pe); ok && !found; ok = Process32NextW(snap, &pe)) {
        if (_wcsicmp(pe.szExeFile, L"dwm.exe")) continue;
        // Its session cannot always be asked for from here (it runs as
        // another user); then the first one found is taken to be it.
        DWORD s = 0;
        if (!ProcessIdToSessionId(pe.th32ProcessID, &s) || s == session) found = pe.th32ProcessID;
    }
    CloseHandle(snap);
    born = FILETIME{};
    if (found) {
        if (HANDLE h = OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION, FALSE, found)) {
            FILETIME exited{}, kernel{}, user{};
            GetProcessTimes(h, &born, &exited, &kernel, &user);
            CloseHandle(h);
        }
    }
    return found;
}

void CheckDwm(bool first) {
    FILETIME born{};
    const DWORD pid = FindDwm(born);
    if (!pid || (!first && pid == g_dwm.pid)) return;
    SYSTEMTIME st{};
    FILETIME local{};
    const bool when = (born.dwLowDateTime || born.dwHighDateTime) && FileTimeToLocalFileTime(&born, &local) &&
                      FileTimeToSystemTime(&local, &st);
    if (first)
        SLog(L"dwm: the compositor has been running since %02d:%02d:%02d", when ? st.wHour : 0, when ? st.wMinute : 0,
             when ? st.wSecond : 0);
    else
        SLog(L"dwm: THE COMPOSITOR WAS RESTARTED at %02d:%02d:%02d - every screen goes black for a moment when it fails",
             when ? st.wHour : 0, when ? st.wMinute : 0, when ? st.wSecond : 0);
    g_dwm.pid = pid;
    g_dwm.born = born;
}

DWORD WINAPI UiThread(void*) {
    SetThreadDpiAwarenessContext(DPI_AWARENESS_CONTEXT_PER_MONITOR_AWARE_V2);
    const HRESULT co = CoInitializeEx(nullptr, COINIT_APARTMENTTHREADED | COINIT_DISABLE_OLE1DDE);

    HWND wnd = nullptr;
    const HINSTANCE inst = GetModuleHandleW(nullptr);
    WNDCLASSEXW wc{};
    wc.cbSize        = sizeof(wc);
    wc.lpfnWndProc   = WndProc;
    wc.hInstance     = inst;
    wc.hCursor       = LoadCursorW(nullptr, IDC_ARROW);
    wc.lpszClassName = kClass;
    const bool registered = RegisterClassExW(&wc) != 0;

    if (registered &&
        SUCCEEDED(D2D1CreateFactory(D2D1_FACTORY_TYPE_SINGLE_THREADED, __uuidof(ID2D1Factory),
                                    nullptr, (void**)&g_d2d)) &&
        SUCCEEDED(DWriteCreateFactory(DWRITE_FACTORY_TYPE_SHARED, __uuidof(IDWriteFactory),
                                      (IUnknown**)&g_dw))) {
        wnd = CreateWindowExW(WS_EX_LAYERED | WS_EX_TOOLWINDOW | WS_EX_TOPMOST, kClass, L"SEVENEDGE Launcher",
                              WS_POPUP, 0, 0, 0, 0, nullptr, nullptr, inst, nullptr);
    }
    if (!wnd) {
        SLog(L"launcher: could not be created - Windows' own Start stays");
    } else {
        g_wnd = wnd;
        SLog(L"launcher: ready");
        HMODULE self = nullptr;
        GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS | GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
                           (LPCWSTR)(void*)&KeyProc, &self);
        g_keyHook = SetWindowsHookExW(WH_KEYBOARD_LL, KeyProc, self, 0);
        SLog(L"search: Win+S %s", g_keyHook ? L"is taken by the launcher" : L"could not be taken");
        SetTimer(wnd, 1, 1500, nullptr);        // the taskbar hooks, and the first load of the apps
        CheckDwm(true);
        SetTimer(wnd, 3, 4000, nullptr);        // the compositor
        bool loaded = false;
        // Hidden when the computer was last switched off: hidden again, once the desktop is there.
        bool hideAgain = g_cfg.iconsRemember && Wh_GetIntValue(L"iconsHidden", 0) != 0;
        HookMenus(g_cfg.menuGlass);

        for (bool run = true; run;) {
            MSG msg;
            if (g_dir != 0 || g_grow || g_fade.on || g_icons.on || g_clock.anim) {
                // Animating: one frame per screen refresh.
                while (PeekMessageW(&msg, nullptr, 0, 0, PM_REMOVE)) {
                    if (msg.message == WM_QUIT) { run = false; break; }
                    TranslateMessage(&msg);
                    DispatchMessageW(&msg);
                }
                if (!run) break;
                StepIconsFade();
                StepClock();
                if ((g_fade.on || g_icons.on || g_clock.anim) && g_dir == 0 && !g_grow) {
                    StepSelectionFade();
                    DwmFlush();
                    continue;
                }
                if (g_dir != 0 || g_grow) {
                    const double now = Now();
                    StepSelectionFade();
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
                }
                continue;
            }
            const BOOL got = GetMessageW(&msg, nullptr, 0, 0);
            if (got <= 0) break;
            if (msg.message == WM_TIMER && msg.hwnd == wnd && msg.wParam == 1) {
                HookShellThreads();
                if (!loaded) { loaded = true; StartLoading(); }
                if (g_trayHook) {
                    KillTimer(wnd, 1);
                    ApplyTaskbarGlass();
                    ApplySearchBox(false);
                    SetTimer(wnd, 2, 2500, nullptr);    // the taskbar's shape, should it change size
                    PlaceIconsButton();
                }
                continue;
            }
            if (msg.message == WM_TIMER && msg.hwnd == wnd && msg.wParam == 2) {
                ForEachTaskbar(ShapeTaskbar);
                PlaceIconsButton();
                if (hideAgain) {
                    if (HWND list = FindDesktopList()) {
                        hideAgain = false;
                        if (IsWindowVisible(list)) {
                            SLog(L"icons: they were hidden before the restart - hidden again");
                            ToggleIcons();
                        }
                    }
                }
                continue;
            }
            if (msg.message == WM_TIMER && msg.hwnd == wnd && msg.wParam == 3) {
                CheckDwm(false);
                CheckFullScreen();
                continue;
            }
            if (msg.message == WM_TIMER && msg.hwnd == wnd && msg.wParam == 4) { TimerDone(wnd); continue; }
            if (msg.message == WM_TIMER && msg.hwnd == wnd && msg.wParam == 5) { TimerIconGone(wnd); continue; }
            TranslateMessage(&msg);
            DispatchMessageW(&msg);
        }
        g_wnd = nullptr;
    }

    if (wnd) { KillTimer(wnd, 4); TimerIconGone(wnd); }
    HookMenus(false);
    DestroyIconsButton();
    // Nothing of the mod's may still be running when it is unloaded: the two fetches are short.
    for (HANDLE& t : g_netThread) if (t) { WaitForSingleObject(t, INFINITE); CloseHandle(t); t = nullptr; }
    { MSG m; while (PeekMessageW(&m, nullptr, WM_APP_RATES, WM_APP_COVER, PM_REMOVE)) {} }
    DestroySelectionFade();
    {
        MSG msg;
        while (PeekMessageW(&msg, nullptr, WM_APP_SELEND, WM_APP_SELEND, PM_REMOVE)) delete (RECT*)msg.lParam;
    }
    if (g_keyHook) { UnhookWindowsHookEx(g_keyHook); g_keyHook = nullptr; }
    if (g_trayHook) { UnhookWindowsHookEx(g_trayHook); g_trayHook = nullptr; }
    if (g_progHook) { UnhookWindowsHookEx(g_progHook); g_progHook = nullptr; }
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
        SLog(L"init: a folder-window Explorer - nothing to do here");
        return FALSE;
    }
    LoadSettings();

    // twinui.pcshell.dll
    if (HMODULE twinui = LoadLibraryExW(L"twinui.pcshell.dll", nullptr, LOAD_LIBRARY_SEARCH_SYSTEM32)) {
        // twinui.pcshell.dll
        WindhawkUtils::SYMBOL_HOOK twinuiPcshellDllHooks[] = {
            {
                { LR"(public: virtual long __cdecl XamlLauncher::ShowStartView(enum IMMERSIVELAUNCHERSHOWMETHOD,enum IMMERSIVELAUNCHERSHOWFLAGS))" },
                &ShowStartView_Original,
                ShowStartView_Hook,
            },
        };
        g_symbolRoute = WindhawkUtils::HookSymbols(twinui, twinuiPcshellDllHooks, ARRAYSIZE(twinuiPcshellDllHooks));
    }
    SLog(L"init: v0.15.0, ShowStartView %s", g_symbolRoute ? L"hooked" : L"not found - falling back to the shell's messages");

    // The taskbar's glass.
    if (HMODULE user32 = GetModuleHandleW(L"user32.dll")) {
        if (void* fn = (void*)GetProcAddress(user32, "SetWindowCompositionAttribute"))
            Wh_SetFunctionHook(fn, (void*)SetWca_Hook, (void**)&SetWca_Original);
    }

    // The selection rectangle on the desktop.
    HookSelection();

    g_stop = false;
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
    if (HWND wnd = g_wnd.load()) PostMessageW(wnd, WM_CLOSE, 0, 0);
    else PostThreadMessageW(GetThreadId(g_thread), WM_QUIT, 0, 0);
    WaitForSingleObject(g_thread, INFINITE);
    CloseHandle(g_thread);
    g_thread = nullptr;

    // The hooks are gone by now: let Explorer draw its taskbar its own way
    // again, and give the search box back as it was.
    g_cfg.taskbarGlass = false;
    g_cfg.taskbarDock = false;
    ForEachTaskbar([](HWND t) {
        SetWindowRgn(t, nullptr, TRUE);
        SendNotifyMessageW(t, WM_DWMCOMPOSITIONCHANGED, 1, 0);
        SendNotifyMessageW(t, WM_DWMCOLORIZATIONCOLORCHANGED, 0, 0);
        SendNotifyMessageW(t, WM_THEMECHANGED, 0, 0);
    });
    ApplySearchBox(true);
}

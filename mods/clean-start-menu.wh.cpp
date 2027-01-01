// ==WindhawkMod==
// @id              clean-start-menu
// @name            Clean Start Menu
// @description     A Start menu with two columns like in Windows 7, made for Windows 11. With your own apps and folders, a search and six designs
// @description:de-DE Ein Startmenü mit zwei Spalten wie in Windows 7, gemacht für Windows 11. Mit eigenen Apps und Ordnern, Suche und sechs Designs
// @version         1.2.0
// @author          Pouyan
// @github          https://github.com/Pouyand2
// @include         explorer.exe
// @architecture    x86-64
// @compilerOptions -lole32 -luuid -lshlwapi -lgdi32 -ld2d1 -ldwrite -ldwmapi -lpowrprof -lwtsapi32 -lshcore -lruntimeobject
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Clean Start Menu

A Start menu with two columns like in Windows 7, but made to fit Windows 11. Your apps are
on the left, your folders on the right. No ads, no recommended files, no web results.

![Clean Start Menu on a Windows 11 desktop](https://raw.githubusercontent.com/Pouyand2/clean-start-menu/main/images/hero.jpg)

![Short video of the menu, the designs and the backgrounds](https://raw.githubusercontent.com/Pouyand2/clean-start-menu/main/images/demo.webp)

## Designs

There are six: Standard, Round, Split, Slim, Header and Grid. You can switch between them
on the Settings tab.

The menu opens on the left or in the middle, depending on the taskbar alignment you picked in
Windows. It sits right at the taskbar. If you'd rather have a little space around it, like
other Windows 11 flyouts, there's a setting for that too.

![Standard, Round, Split, Slim, Header and Grid](https://raw.githubusercontent.com/Pouyand2/clean-start-menu/main/images/designs.jpg)

## Backgrounds

If there's a bright window behind the menu, the glass gets a bit darker so you can still
read the text.

![Acrylic, Blur, Liquid Glass, Aero, Clear and Solid](https://raw.githubusercontent.com/Pouyand2/clean-start-menu/main/images/backgrounds.jpg)

The menu follows the light or dark mode of Windows, or you pick your own color.

![Light mode, dark mode and a custom color](https://raw.githubusercontent.com/Pouyand2/clean-start-menu/main/images/colors.jpg)

## Search

Open the menu and start typing. It finds programs, Windows settings and files, and small
typos are okay. Enter opens the first result, or you pick another one with the arrow keys.
Ctrl+Shift+Enter starts a program as administrator.

![Searching for "sound", "blutooth" and "wallpaper"](https://raw.githubusercontent.com/Pouyand2/clean-start-menu/main/images/search.jpg)

## Effects

They're off by default and work with every design.

![Short video of the effects and the colors](https://raw.githubusercontent.com/Pouyand2/clean-start-menu/main/images/effects.webp)

* Glow: the menu lights up in the color of the app you're pointing at.
* Light edge: a light follows your mouse along the edge of the menu.
* Mono: app icons stay grey until you point at them.
* Slide: the menu slides up from the taskbar when it opens.

## Changing what's in the menu

* Right-click a program and choose *Add to Start menu*. You can drag your apps to sort them.
  By default, the rest of the list is filled with the apps you use most. You can remove them
  with a right-click, and *Bring back* gets them back.
* Right-click the right side to add a folder, or to move or remove entries. If you removed
  one of the built-in entries, you can get it back there too.
* Folders you added can have their own icon: right-click the folder and choose *Change icon*.
* Lots of folders? In the settings you can put them all into one entry, *My folders*, that opens
  to the side. Then the menu doesn't get taller with every folder.
* Click your picture to open your user folder.

## Compared to other Start menu mods

This is its own menu, not a restyled version of the Windows one. It's a small window with two
columns, so there's no fullscreen launcher, no tiles and no extra dock or bar.

## Notes

* It opens with the Windows key and the Start button. You can turn off either one if you
  want to keep the normal menu there.
* Win+X, right-clicking the Start button and Win+S work as before.
* The Windows 11 taskbar stays as it is. The one in the pictures is Clean Taskbar, another
  mod of mine.
* No Windows files are changed. If you turn the mod off, the normal Start menu is back.
* The mod doesn't go online. Windhawk itself downloads symbols from Microsoft on the first
  start and after some Windows updates, which can take a minute.
* It's for 64-bit Windows 11. Don't use it together with another mod that replaces the
  Start menu.
* The menu is in English or German.

Photos in the pictures: [Anders Jildén](https://unsplash.com/photos/uwbajDCODj4),
[Dave Hoefler](https://unsplash.com/photos/jWM64nraN_Y) and
[Mark Harpur](https://unsplash.com/photos/K2s_YE031CA) on Unsplash.
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- look:
  - design: modern
    $name: Design
    $options:
    - modern: "Standard: one sheet of glass"
    - refined: "Round: no lines, round search box"
    - split: "Split: four separate panes"
    - slim: "Slim: folders as symbols only"
    - header: "Header: search and shut down at the top"
    - grid: "Grid: large icons instead of a list"
    $options:de-DE:
    - modern: "Standard: ein durchgehendes Glas"
    - refined: "Rund: ohne Linien, runde Suche"
    - split: "Geteilt: vier einzelne Flächen"
    - slim: "Schmal: Ordner nur als Symbole"
    - header: "Kopfzeile: Suche und Herunterfahren oben"
    - grid: "Raster: große Symbole statt Liste"
  - backdrop: blur
    $name: Background
    $name:de-DE: Hintergrund
    $options:
    - acrylic: "Acrylic (blurred with a fine grain, like Windows 11)"
    - blur: Blur (smooth glass)
    - liquid: Liquid Glass (clear glass that bends the light at its edges)
    - aero: Aero (shiny glass like Windows 7)
    - clear: Clear (no blur)
    - solid: Solid (no transparency)
    $options:de-DE:
    - acrylic: "Acryl (verschwommen mit feiner Körnung, wie Windows 11)"
    - blur: Unschärfe (glattes Glas)
    - liquid: Liquid Glass (klares Glas, das am Rand das Licht bricht)
    - aero: Aero (glänzendes Glas wie Windows 7)
    - clear: Durchsichtig (ohne Unschärfe)
    - solid: Deckend (keine Transparenz)
  - opacity: 0
    $name: "Opacity (0 to 100)"
    $name:de-DE: "Deckkraft (0 bis 100)"
    $description: "0 = clear glass, 100 = full color. Acrylic looks like Windows 11 at about 75."
    $description:de-DE: "0 = klares Glas, 100 = volle Farbe. Acryl sieht bei etwa 75 aus wie Windows 11."
  - color: ""
    $name: Background color
    $name:de-DE: Hintergrundfarbe
    $description: "Empty = like Windows. Or a color such as #1E3A5F, which shows from about 30 opacity on."
    $description:de-DE: "Leer = wie Windows. Oder eine Farbe wie #1E3A5F, man sieht sie ab etwa 30 Deckkraft."
  - textSize: small
    $name: Text size
    $name:de-DE: Schriftgröße
    $options:
    - small: Normal
    - large: Large
    $options:de-DE:
    - small: Normal
    - large: Groß
  - spacing: none
    $name: Space around the menu
    $name:de-DE: Abstand zum Rand
    $options:
    - none: "None: right at the taskbar"
    - small: "A little, like other Windows 11 flyouts"
    $options:de-DE:
    - none: "Keiner: direkt an der Taskleiste"
    - small: "Etwas, wie andere Fenster von Windows 11"
  $name: Look
  $name:de-DE: Aussehen
- content:
  - appList: fill10
    $name: Apps on the left
    $name:de-DE: Apps auf der linken Seite
    $description: "Add your own apps in the menu: right-click an app. Automatic means the apps you use most."
    $description:de-DE: "Eigene Apps fügst du im Menü per Rechtsklick auf eine App hinzu. Automatisch heißt: deine meistbenutzten."
    $options:
    - own: Only my own apps
    - fill10: "10 apps: mine first, the rest automatic"
    - fill12: "12 apps: mine first, the rest automatic"
    - fill15: "15 apps: mine first, the rest automatic"
    - fill20: "20 apps: mine first, the rest automatic"
    $options:de-DE:
    - own: Nur meine eigenen Apps
    - fill10: "10 Apps: meine zuerst, der Rest automatisch"
    - fill12: "12 Apps: meine zuerst, der Rest automatisch"
    - fill15: "15 Apps: meine zuerst, der Rest automatisch"
    - fill20: "20 Apps: meine zuerst, der Rest automatisch"
  - userPicture: windows
    $name: Profile picture
    $name:de-DE: Profilbild
    $options:
    - windows: Windows profile picture
    - none: None
    $options:de-DE:
    - windows: Windows-Profilbild
    - none: Keins
  - folders: menu
    $name: Folders you added
    $name:de-DE: Eigene Ordner
    $description: "Add a folder in the menu: right-click the right side."
    $description:de-DE: "Einen Ordner fügst du im Menü per Rechtsklick auf die rechte Seite hinzu."
    $options:
    - menu: In the menu
    - flyout: "In a flyout: one entry for all of them, so the menu stays small"
    $options:de-DE:
    - menu: Direkt im Menü
    - flyout: "Als Flyout: ein Eintrag für alle, so bleibt das Menü klein"
  $name: Content
  $name:de-DE: Inhalt
- effects:
  - glow: false
    $name: "Glow: the menu lights up in the color of the app under the mouse"
    $name:de-DE: "Leuchten: das Menü leuchtet in der Farbe der App unter der Maus"
  - edge: false
    $name: "Light edge: a light follows the mouse along the edge"
    $name:de-DE: "Lichtkante: ein Licht folgt der Maus am Rand"
  - mono: false
    $name: "Mono: app icons are gray until the mouse is on them"
    $name:de-DE: "Mono: App-Symbole sind grau, bis die Maus darauf steht"
  - slide: false
    $name: "Slide: the menu slides up from the taskbar when it opens"
    $name:de-DE: "Gleiten: das Menü gleitet beim Öffnen hinter der Taskleiste hervor"
  $name: Effects
  $name:de-DE: Effekte
  $description: They work with every design and can be combined.
  $description:de-DE: Sie gehen mit jedem Design und lassen sich kombinieren.
- open:
  - winKey: true
    $name: Windows key
    $name:de-DE: Windows-Taste
  - startButton: true
    $name: Start button
    $name:de-DE: Startknopf
  $name: Open this menu with
  $name:de-DE: Dieses Menü öffnen mit
*/
// ==/WindhawkModSettings==

#include <d2d1.h>
#include <dwmapi.h>
#include <dwrite.h>
#include <eventtoken.h>
#include <msdasc.h>
#include <objbase.h>
#include <oledb.h>
#include <oledberr.h>
#include <powrprof.h>
#include <propkey.h>
#include <roapi.h>
#include <sddl.h>
#include <shellapi.h>
#include <shellscalingapi.h>
#include <shlobj.h>
#include <shlwapi.h>
#include <shobjidl.h>
#include <uxtheme.h>
#include <wincodec.h>
#include <windhawk_utils.h>
#include <windows.h>
#include <windowsx.h>
#include <winstring.h>
#include <wtsapi32.h>
#include <cstddef>

#include <algorithm>
#include <array>
#include <atomic>
#include <chrono>
#include <climits>
#include <cmath>
#include <cstdint>
#include <functional>
#include <initializer_list>
#include <memory>
#include <mutex>
#include <string>
#include <thread>
#include <unordered_map>
#include <unordered_set>
#include <utility>
#include <vector>

// ============================================================================
// Basics
// ============================================================================

template <class T>
class CP {
   public:
    T* p = nullptr;
    CP() = default;
    explicit CP(T* x) : p(x) {}
    CP(const CP& o) : p(o.p) {
        if (p)
            p->AddRef();
    }
    CP(CP&& o) noexcept : p(o.p) { o.p = nullptr; }
    ~CP() { reset(); }
    CP& operator=(const CP& o) {
        if (o.p)
            o.p->AddRef();
        reset();
        p = o.p;
        return *this;
    }
    CP& operator=(CP&& o) noexcept {
        if (this != &o) {
            reset();
            p = o.p;
            o.p = nullptr;
        }
        return *this;
    }
    T* operator->() const { return p; }
    T** put() {
        reset();
        return &p;
    }
    T* get() const { return p; }
    explicit operator bool() const { return p != nullptr; }
    void reset() {
        if (p) {
            p->Release();
            p = nullptr;
        }
    }
};

// GUIDs (defined locally so that we do not depend on what libuuid contains)
static const GUID kFOLDERID_AppsFolder = {
    0x1e87508d,
    0x89c2,
    0x42f0,
    {0x8a, 0x7e, 0x64, 0x5a, 0x0f, 0x50, 0xca, 0x58}};
static const GUID kFOLDERID_Programs = {
    0xA77F5D77,
    0x2E2B,
    0x44C3,
    {0xA6, 0xA2, 0xAB, 0xA6, 0x01, 0x05, 0x4A, 0x51}};
static const GUID kFOLDERID_CommonPrograms = {
    0x0139D44E,
    0x6AFE,
    0x49F2,
    {0x86, 0x90, 0x3D, 0xAF, 0xCA, 0xE6, 0xFF, 0xB8}};
static const GUID kFOLDERID_Recent = {
    0xAE50C081,
    0xEBD2,
    0x438A,
    {0x86, 0x55, 0x8A, 0x09, 0x2E, 0x34, 0x98, 0x7A}};
static const GUID kFOLDERID_Documents = {
    0xFDD39AD0,
    0x238F,
    0x46AF,
    {0xAD, 0xB4, 0x6C, 0x85, 0x48, 0x03, 0x69, 0xC7}};
static const GUID kFOLDERID_Pictures = {
    0x33E28130,
    0x4E1E,
    0x4676,
    {0x83, 0x5A, 0x98, 0x39, 0x5C, 0x3B, 0xC3, 0xBB}};
static const GUID kFOLDERID_Music = {
    0x4BD8D571,
    0x6D19,
    0x48D3,
    {0xBE, 0x97, 0x42, 0x22, 0x20, 0x08, 0x0E, 0x43}};
static const GUID kFOLDERID_Downloads = {
    0x374DE290,
    0x123F,
    0x4565,
    {0x91, 0x64, 0x39, 0xC4, 0x92, 0x5E, 0x46, 0x7B}};
static const GUID kFOLDERID_Profile = {
    0x5E6C858F,
    0x0E22,
    0x4760,
    {0x9A, 0xFE, 0xEA, 0x33, 0x17, 0xB6, 0x71, 0x73}};
static const GUID kFOLDERID_RoamingAppData = {
    0x3EB685DB,
    0x65F9,
    0x4CF6,
    {0xA0, 0x3A, 0xE3, 0xEF, 0x65, 0x72, 0x9F, 0x3D}};
static const GUID kFOLDERID_LocalAppData = {
    0xF1B32785,
    0x6FBA,
    0x4FCF,
    {0x9D, 0x55, 0x7B, 0x8E, 0x7F, 0x15, 0x70, 0x91}};
static const GUID kCLSID_ShellLink = {
    0x00021401,
    0x0000,
    0x0000,
    {0xC0, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x46}};
static const GUID kBHID_EnumItems = {
    0x94f60519,
    0x2850,
    0x4924,
    {0xaa, 0x5a, 0xd1, 0x5e, 0x84, 0x86, 0x80, 0x39}};
static const GUID kBHID_SFUIObject = {
    0x3981e225,
    0xf559,
    0x11d3,
    {0x8e, 0x3a, 0x00, 0xc0, 0x4f, 0x68, 0x37, 0xd5}};
static const GUID kCLSID_WICImagingFactory = {
    0xcacaf262,
    0x9370,
    0x4615,
    {0xa1, 0x3b, 0x9f, 0x55, 0x39, 0xda, 0x4c, 0x0a}};
static const GUID kWICPixelFormat32bppPBGRA = {
    0x6fddc324,
    0x4e03,
    0x4bfe,
    {0xb1, 0x85, 0x3d, 0x77, 0x76, 0x8d, 0xc9, 0x10}};

// DWM attributes (defined locally, older headers lack some of them)
enum : DWORD {
    kDWMWA_USE_IMMERSIVE_DARK_MODE = 20,
    kDWMWA_WINDOW_CORNER_PREFERENCE = 33,
    kDWMWA_BORDER_COLOR = 34,
    kDWMWA_SYSTEMBACKDROP_TYPE = 38,
};

enum : UINT {
    WM_CSM_TOGGLE = WM_APP + 1,  // wParam = StartMethod
    WM_CSM_DATAREADY,
    WM_CSM_ICONREADY,
    WM_CSM_QUIT,
    WM_CSM_SETTINGS,
    WM_CSM_ADDFOLDER,
    WM_CSM_MOREFOUND,   // files or settings for the open search
    WM_CSM_MENUCLOSED,  // a menu of the right mouse button
};

// How Windows was asked to open its Start menu (values of its
// IMMERSIVELAUNCHERSHOWMETHOD).
enum StartMethod { BY_KEY = 1, BY_BUTTON = 11 };

static HINSTANCE g_hInst;
static std::atomic<bool> g_stopping{false};
static std::atomic<HWND> g_msgWnd{nullptr};
static float g_scale = 1.0f;

enum BackdropStyle {
    BD_ACRYLIC,
    BD_BLUR,
    BD_LIQUID,
    BD_AERO,
    BD_CLEAR,
    BD_SOLID
};
enum UserPicStyle { PIC_WINDOWS, PIC_NONE };
enum DesignStyle {
    DS_MODERN,
    DS_REFINED,
    DS_SPLIT,
    DS_SLIM,
    DS_HEADER,
    DS_GRID
};
enum Effect { FX_GLOW = 1, FX_EDGE = 2, FX_MONO = 4 };  // can be combined
static const uint32_t kAutoColor = 0xFFFFFFFF;

struct Settings {
    int fillTo = 10;  // fill the user's own apps up to this many with the most
                      // used (0 = don't)
    bool winKey = true;
    bool startButton = true;
    int backdrop = BD_BLUR;
    uint32_t color = kAutoColor;  // 0xRRGGBB or kAutoColor
    int opacity = 0;              // tint opacity in percent
    int userPicture = PIC_WINDOWS;
    bool folderFlyout = false;  // the added folders share one entry
    int design = DS_MODERN;
    bool largeText = false;
    bool spacing = false;  // some space to the taskbar and the screen edges
    int effects = 0;       // Effect flags
    bool slide = false;    // comes up from behind the taskbar
};
static Settings g_set;

// "#RRGGBB", "RRGGBB" or "#RGB"; anything else means automatic.
static uint32_t ParseColor(const wchar_t* s) {
    if (!s)
        return kAutoColor;
    while (*s == L' ' || *s == L'#')
        s++;
    std::wstring h;
    for (; *s && *s != L' '; s++) {
        if (!iswxdigit(*s))
            return kAutoColor;
        h += *s;
    }
    if (h.size() == 3)
        h = {h[0], h[0], h[1], h[1], h[2], h[2]};
    if (h.size() != 6)
        return kAutoColor;
    return (uint32_t)wcstoul(h.c_str(), nullptr, 16);
}

static int FindName(const wchar_t* s,
                    std::initializer_list<const wchar_t*> names) {
    int i = 0;
    for (auto n : names) {
        if (s && !wcscmp(s, n))
            return i;
        i++;
    }
    return 0;
}

static int ParseBackdrop(const wchar_t* s) {  // as in BackdropStyle
    int i = FindName(
        s, {L"acrylic", L"blur", L"liquid", L"aero", L"clear", L"solid"});
    return i || (s && !wcscmp(s, L"acrylic")) ? i : BD_BLUR;
}

static int ParseDesign(const wchar_t* s) {  // as in DesignStyle
    return FindName(
        s, {L"modern", L"refined", L"split", L"slim", L"header", L"grid"});
}

static void LoadSettings() {
    PCWSTR a = Wh_GetStringSetting(L"content.appList");
    g_set.fillTo =
        a && !wcsncmp(a, L"fill", 4) ? std::clamp(_wtoi(a + 4), 0, 20) : 0;
    if (a)
        Wh_FreeStringSetting(a);
    g_set.winKey = Wh_GetIntSetting(L"open.winKey") != 0;
    g_set.startButton = Wh_GetIntSetting(L"open.startButton") != 0;
    PCWSTR b = Wh_GetStringSetting(L"look.backdrop");
    g_set.backdrop = ParseBackdrop(b);
    if (b)
        Wh_FreeStringSetting(b);
    PCWSTR c = Wh_GetStringSetting(L"look.color");
    g_set.color = ParseColor(c);
    if (c)
        Wh_FreeStringSetting(c);
    g_set.opacity = std::clamp(Wh_GetIntSetting(L"look.opacity"), 0, 100);
    PCWSTR p = Wh_GetStringSetting(L"content.userPicture");
    g_set.userPicture = (p && wcscmp(p, L"none") == 0) ? PIC_NONE : PIC_WINDOWS;
    if (p)
        Wh_FreeStringSetting(p);
    PCWSTR f = Wh_GetStringSetting(L"content.folders");
    g_set.folderFlyout = f && !wcscmp(f, L"flyout");
    if (f)
        Wh_FreeStringSetting(f);
    PCWSTR d = Wh_GetStringSetting(L"look.design");
    g_set.design = ParseDesign(d);
    if (d)
        Wh_FreeStringSetting(d);
    PCWSTR t = Wh_GetStringSetting(L"look.textSize");
    g_set.largeText = t && !wcscmp(t, L"large");
    if (t)
        Wh_FreeStringSetting(t);
    PCWSTR e = Wh_GetStringSetting(L"look.spacing");
    g_set.spacing = e && !wcscmp(e, L"small");
    if (e)
        Wh_FreeStringSetting(e);
    g_set.effects = (Wh_GetIntSetting(L"effects.glow") ? FX_GLOW : 0) |
                    (Wh_GetIntSetting(L"effects.edge") ? FX_EDGE : 0) |
                    (Wh_GetIntSetting(L"effects.mono") ? FX_MONO : 0);
    g_set.slide = Wh_GetIntSetting(L"effects.slide") != 0;
}

// ----------------------------------------------------------------------------
// Strings
// ----------------------------------------------------------------------------
struct Strings {
    const wchar_t *allPrograms, *back, *moreResults, *programs, *recent, *pc,
        *controlPanel, *settings, *run, *shutdown, *switchUser, *logoff, *lock,
        *restart, *sleep, *hibernate, *pin, *unpin, *removeFromList, *noResults,
        *settingsSection, *files, *moveUp, *moveDown, *listEmpty, *listHint,
        *searchHint, *open, *folders, *addFolder, *changeIcon, *bringBack,
        *pickFolder, *notSaved, *notDone;
};
static const Strings kDE = {L"Alle Programme",
                            L"Zurück",
                            L"Weitere Ergebnisse anzeigen",
                            L"Programme",
                            L"Zuletzt verwendet",
                            L"PC",
                            L"Systemsteuerung",
                            L"Einstellungen",
                            L"Ausführen...",
                            L"Herunterfahren",
                            L"Benutzer wechseln",
                            L"Abmelden",
                            L"Sperren",
                            L"Neu starten",
                            L"Energie sparen",
                            L"Ruhezustand",
                            L"Zum Startmenü hinzufügen",
                            L"Aus dem Startmenü entfernen",
                            L"Aus Liste entfernen",
                            L"Keine Elemente entsprechen der Suche.",
                            L"Einstellungen",
                            L"Dateien",
                            L"Nach oben",
                            L"Nach unten",
                            L"Hier stehen deine Apps.",
                            L"Rechtsklick auf eine App → hinzufügen",
                            L"Suchen",
                            L"Öffnen",
                            L"Meine Ordner",
                            L"Ordner hinzufügen...",
                            L"Symbol ändern",
                            L"Zurückholen",
                            L"Ordner für das Startmenü auswählen",
                            L"Die Änderung konnte nicht gespeichert werden. "
                            L"Vielleicht ist kein Platz mehr frei, oder ein "
                            L"anderes Programm benutzt die Liste gerade.",
                            L"Windows hat das nicht ausgeführt."};
static const Strings kEN = {L"All Programs",
                            L"Back",
                            L"See more results",
                            L"Programs",
                            L"Recent items",
                            L"This PC",
                            L"Control Panel",
                            L"Settings",
                            L"Run...",
                            L"Shut down",
                            L"Switch user",
                            L"Sign out",
                            L"Lock",
                            L"Restart",
                            L"Sleep",
                            L"Hibernate",
                            L"Add to Start menu",
                            L"Remove from Start menu",
                            L"Remove from this list",
                            L"No items match your search.",
                            L"Settings",
                            L"Files",
                            L"Move up",
                            L"Move down",
                            L"Your apps go here.",
                            L"Right-click an app → Add",
                            L"Search",
                            L"Open",
                            L"My folders",
                            L"Add folder...",
                            L"Change icon",
                            L"Bring back",
                            L"Choose a folder for the Start menu",
                            L"The change could not be saved. The disk may be "
                            L"full, or another program is using the list.",
                            L"Windows did not do this."};
static const Strings* S = &kEN;
static bool g_englishUi = true;  // S is also English for all other languages

// ----------------------------------------------------------------------------
// Small helpers
// ----------------------------------------------------------------------------
static std::wstring Lower(std::wstring s) {
    if (!s.empty())
        CharLowerBuffW(s.data(), (DWORD)s.size());
    return s;
}

// For comparing names in the search: lower case, without accents, dashes and
// dots as spaces, umlauts spelled out. So "task manager" finds "Task-Manager",
// "cafe" finds "Café" and "geraete" finds "Geräte". With plain, an umlaut only
// loses its dots, for those who type "gerate".
static std::wstring Fold(const std::wstring& s, bool plain = false) {
    std::wstring r;
    r.reserve(s.size() + 4);
    for (wchar_t c : Lower(s)) {
        switch (c) {
            case L'ä':
                r += plain ? L"a" : L"ae";
                break;
            case L'ö':
                r += plain ? L"o" : L"oe";
                break;
            case L'ü':
                r += plain ? L"u" : L"ue";
                break;
            case L'ß':
                r += L"ss";
                break;
            case L'æ':
                r += L"ae";
                break;
            case L'œ':
                r += L"oe";
                break;
            case L'ø':
                r += L'o';
                break;
            case L'ł':
                r += L'l';
                break;
            case L'đ':
                r += L'd';
                break;
            case L'ı':
            case L'İ':
                r += L'i';
                break;
            case L'-':
            case L'_':
            case L'.':
            case L'(':
            case L')':
            case L',':
            case L'–':
            case L'\u00A0':
                r += L' ';
                break;
            default: {
                if (c < 0xC0 || c >= 0x2000) {  // no letters with accents
                    r += c;
                    break;
                }
                // the letter, followed by its accents
                wchar_t parts[8];
                const int n = FoldStringW(MAP_COMPOSITE, &c, 1, parts, 8);
                for (int i = 0; i < n; i++)
                    if (parts[i] < 0x300 || parts[i] > 0x36F)
                        r += parts[i];
            }
        }
    }
    return r;
}

static bool HasUmlaut(const std::wstring& s) {
    return s.find_first_of(L"äöüÄÖÜ") != std::wstring::npos;
}

static std::wstring KnownFolderPath(const GUID& id) {
    PWSTR p = nullptr;
    std::wstring r;
    if (SUCCEEDED(SHGetKnownFolderPath(id, 0, nullptr, &p)) && p)
        r = p;
    CoTaskMemFree(p);
    return r;
}

static std::wstring FileDisplayName(const std::wstring& path) {
    SHFILEINFOW sfi{};
    if (SHGetFileInfoW(path.c_str(), 0, &sfi, sizeof(sfi), SHGFI_DISPLAYNAME) &&
        sfi.szDisplayName[0])
        return sfi.szDisplayName;
    std::wstring n = PathFindFileNameW(path.c_str());
    return n;
}

// The lists of the user (apps, folders) and the list of Windows settings live
// in one folder. Without it only the name comes back, and such a file is
// neither read nor written. The next call asks for the folder again.
static std::wstring DataFile(const wchar_t* name) {
    static std::mutex mx;
    static std::wstring dir;
    std::lock_guard<std::mutex> lk(mx);
    if (dir.empty()) {
        wchar_t path[MAX_PATH] = L"";
        if (!Wh_GetModStoragePath(path, ARRAYSIZE(path)) ||
            PathIsRelativeW(path)) {
            Wh_Log(L"No folder for the lists");
            return name;
        }
        CreateDirectoryW(path, nullptr);  // does nothing if it exists
        dir = path;
    }
    return dir + L"\\" + name;
}

// Lists that may be there, but could not be read, by their file name. They must
// not be replaced by a list that was made without knowing what is in them.
static std::mutex g_unreadMx;
static std::unordered_set<std::wstring> g_unread;

static void NoteUnread(const std::wstring& file, bool unread) {
    std::lock_guard<std::mutex> lk(g_unreadMx);
    if (unread)
        g_unread.insert(PathFindFileNameW(file.c_str()));
    else
        g_unread.erase(PathFindFileNameW(file.c_str()));
}

static bool ListFileExists(const std::wstring& file) {
    bool missing = false;
    if (!PathIsRelativeW(file.c_str())) {
        if (GetFileAttributesW(file.c_str()) != INVALID_FILE_ATTRIBUTES)
            return true;
        DWORD e = GetLastError();
        missing = e == ERROR_FILE_NOT_FOUND || e == ERROR_PATH_NOT_FOUND;
    }
    NoteUnread(file, !missing);
    return false;
}

constexpr size_t kMaxListSize = 8 * 1024 * 1024;  // it has a few kilobytes

static bool ReadWhole(const std::wstring& file, std::string& buf) {
    if (PathIsRelativeW(file.c_str()))
        return false;
    HANDLE f =
        CreateFileW(file.c_str(), GENERIC_READ,
                    FILE_SHARE_READ | FILE_SHARE_WRITE | FILE_SHARE_DELETE,
                    nullptr, OPEN_EXISTING, 0, nullptr);
    if (f == INVALID_HANDLE_VALUE) {
        DWORD e = GetLastError();
        return e == ERROR_FILE_NOT_FOUND || e == ERROR_PATH_NOT_FOUND;
    }
    LARGE_INTEGER size{};
    DWORD rd = 0;
    bool ok =
        GetFileSizeEx(f, &size) && size.QuadPart <= (LONGLONG)kMaxListSize;
    if (ok && size.QuadPart) {
        buf.resize((size_t)size.QuadPart);
        ok = ReadFile(f, buf.data(), (DWORD)buf.size(), &rd, nullptr) &&
             rd == buf.size();
    }
    CloseHandle(f);
    return ok;
}

static std::vector<std::wstring> ReadLines(const std::wstring& file) {
    std::vector<std::wstring> out;
    std::string buf;
    // another program, like a backup, may have the file open for a moment
    bool ok = ReadWhole(file, buf);
    for (int i = 0; i < 3 && !ok && !PathIsRelativeW(file.c_str()); i++) {
        Sleep(20);
        buf.clear();
        ok = ReadWhole(file, buf);
    }
    NoteUnread(file, !ok);
    if (!ok) {
        Wh_Log(L"Could not read %s", PathFindFileNameW(file.c_str()));
        return out;
    }
    int wn = MultiByteToWideChar(CP_UTF8, 0, buf.data(), (int)buf.size(),
                                 nullptr, 0);
    std::wstring w(wn, 0);
    MultiByteToWideChar(CP_UTF8, 0, buf.data(), (int)buf.size(), w.data(), wn);
    size_t pos = !w.empty() && w[0] == 0xFEFF
                     ? 1
                     : 0;  // some editors put a mark at the start
    while (pos < w.size()) {
        size_t e = w.find(L'\n', pos);
        if (e == std::wstring::npos)
            e = w.size();
        std::wstring line = w.substr(pos, e - pos);
        while (!line.empty() && (line.back() == L'\r' || line.back() == L' '))
            line.pop_back();
        if (!line.empty())
            out.push_back(line);
        pos = e + 1;
    }
    return out;
}

// The new file takes the place of the old one in a single step, so that there
// is always a whole list, even if the PC goes off right now.
static bool WriteLines(const std::wstring& file,
                       const std::vector<std::wstring>& lines) {
    const wchar_t* name = PathFindFileNameW(file.c_str());
    {
        std::lock_guard<std::mutex> lk(g_unreadMx);
        if (g_unread.count(name) || PathIsRelativeW(file.c_str())) {
            Wh_Log(L"Did not save %s, as it could not be read", name);
            return false;
        }
    }
    std::wstring w;
    for (auto& l : lines)
        w += l + L"\r\n";
    int n = WideCharToMultiByte(CP_UTF8, 0, w.data(), (int)w.size(), nullptr, 0,
                                nullptr, nullptr);
    std::string s(n, 0);
    WideCharToMultiByte(CP_UTF8, 0, w.data(), (int)w.size(), s.data(), n,
                        nullptr, nullptr);
    if (s.size() > kMaxListSize) {  // it could not be read again
        Wh_Log(L"Did not save %s, as it is too long", name);
        return false;
    }
    const std::wstring fresh = file + L".new";
    HANDLE f = CreateFileW(fresh.c_str(), GENERIC_WRITE, 0, nullptr,
                           CREATE_ALWAYS, 0, nullptr);
    DWORD wr = 0;
    bool ok = f != INVALID_HANDLE_VALUE;
    if (ok) {
        ok = WriteFile(f, s.data(), (DWORD)s.size(), &wr, nullptr) &&
             wr == s.size();
        CloseHandle(f);
        // A virus scanner or a backup may have the file open for a moment.
        for (int i = 0; ok && !MoveFileExW(fresh.c_str(), file.c_str(),
                                           MOVEFILE_REPLACE_EXISTING);
             i++) {
            if (i < 10)
                Sleep(20);
            else
                ok = false;
        }
        if (!ok)
            DeleteFileW(fresh.c_str());
    }
    if (!ok)
        Wh_Log(L"Could not save %s", name);
    return ok;
}

static D2D1_COLOR_F Col(uint32_t rgb, float a = 1.0f) {
    return D2D1::ColorF(((rgb >> 16) & 255) / 255.0f,
                        ((rgb >> 8) & 255) / 255.0f, (rgb & 255) / 255.0f, a);
}

// ============================================================================
// Worker thread (all shell work happens here)
// ============================================================================
static HANDLE g_workerThread;
static DWORD g_workerThreadId;

static void PostWork(std::function<void()> f) {
    auto* p = new std::function<void()>(std::move(f));
    if (!g_workerThreadId ||
        !PostThreadMessageW(g_workerThreadId, WM_APP, 0, (LPARAM)p))
        delete p;
}

static void CloseProgramWatches();

static DWORD WINAPI WorkerThread(void* readyEvent) {
    CoInitializeEx(nullptr, COINIT_APARTMENTTHREADED);
    SetThreadPriority(GetCurrentThread(), THREAD_PRIORITY_BELOW_NORMAL);
    MSG m;
    PeekMessageW(&m, nullptr, 0, 0, PM_NOREMOVE);
    SetEvent((HANDLE)readyEvent);
    while (GetMessageW(&m, nullptr, 0, 0) > 0) {
        if (m.message == WM_APP && m.hwnd == nullptr) {
            auto* f = (std::function<void()>*)m.lParam;
            if (!g_stopping)
                (*f)();
            delete f;
            continue;
        }
        TranslateMessage(&m);
        DispatchMessageW(&m);
    }
    // Drain remaining tasks
    while (PeekMessageW(&m, nullptr, WM_APP, WM_APP, PM_REMOVE)) {
        if (m.hwnd == nullptr)
            delete (std::function<void()>*)m.lParam;
    }
    CloseProgramWatches();
    CoUninitialize();
    return 0;
}

// ============================================================================
// Icons
// ============================================================================
struct IconImg {
    int w = 0, h = 0;
    std::vector<uint32_t> px;  // premultiplied BGRA
    // made when an effect first needs them, only used by the thread that draws
    std::shared_ptr<IconImg> grey, inverted;
    int plain = -1;     // 1 = only white, 2 = only black, 0 = anything else
    int64_t tone = -1;  // strongest color, 0xRRGGBB
};
using IconPtr = std::shared_ptr<IconImg>;

static std::mutex g_iconMx;
struct CachedIcon {
    IconPtr img;
    uint64_t used = 0;  // the higher, the later
};
static std::unordered_map<std::wstring, CachedIcon> g_icons;
static uint64_t g_iconUse;
static size_t g_iconBytes;
// Room for some thousand icons at 100 %, much more than the menu shows at once.
constexpr size_t kIconBytes = 16 * 1024 * 1024;
static std::unordered_set<std::wstring> g_iconPending;
static std::atomic<bool> g_iconNotifyPosted{false};

static IconPtr HBitmapToIcon(HBITMAP hb) {
    BITMAP bm{};
    if (!GetObjectW(hb, sizeof(bm), &bm) || bm.bmWidth <= 0 || bm.bmHeight == 0)
        return nullptr;
    int w = bm.bmWidth, h = std::abs(bm.bmHeight);
    auto img = std::make_shared<IconImg>();
    img->w = w;
    img->h = h;
    img->px.resize((size_t)w * h);
    BITMAPINFO bi{};
    bi.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
    bi.bmiHeader.biWidth = w;
    bi.bmiHeader.biHeight = -h;
    bi.bmiHeader.biPlanes = 1;
    bi.bmiHeader.biBitCount = 32;
    bi.bmiHeader.biCompression = BI_RGB;
    HDC dc = GetDC(nullptr);
    int ok = GetDIBits(dc, hb, 0, h, img->px.data(), &bi, DIB_RGB_COLORS);
    ReleaseDC(nullptr, dc);
    if (!ok)
        return nullptr;
    bool anyAlpha = false, straight = false;
    for (uint32_t c : img->px) {
        uint32_t a = c >> 24;
        if (a)
            anyAlpha = true;
        if (((c >> 16) & 255) > a || ((c >> 8) & 255) > a || (c & 255) > a)
            straight = true;
    }
    if (!anyAlpha) {
        for (auto& c : img->px)
            c |= 0xFF000000u;
    } else if (straight) {
        for (auto& c : img->px) {
            uint32_t a = c >> 24;
            uint32_t r = ((c >> 16) & 255) * a / 255,
                     g = ((c >> 8) & 255) * a / 255, b = (c & 255) * a / 255;
            c = (a << 24) | (r << 16) | (g << 8) | b;
        }
    }
    return img;
}

static IconPtr LoadShellIcon(const std::wstring& parsing, int size) {
    CP<IShellItem> si;
    if (FAILED(SHCreateItemFromParsingName(parsing.c_str(), nullptr,
                                           IID_PPV_ARGS(si.put()))))
        return nullptr;
    CP<IShellItemImageFactory> f;
    if (FAILED(si->QueryInterface(IID_PPV_ARGS(f.put()))))
        return nullptr;
    HBITMAP hb = nullptr;
    if (FAILED(f->GetImage(SIZE{size, size}, SIIGBF_ICONONLY, &hb)) || !hb)
        return nullptr;
    IconPtr r = HBitmapToIcon(hb);
    DeleteObject(hb);
    return r;
}

static IconPtr LoadImageFile(const std::wstring& path, int size) {
    CP<IWICImagingFactory> wic;
    if (FAILED(CoCreateInstance(kCLSID_WICImagingFactory, nullptr,
                                CLSCTX_INPROC_SERVER, IID_PPV_ARGS(wic.put()))))
        return nullptr;
    CP<IWICBitmapDecoder> dec;
    if (FAILED(wic->CreateDecoderFromFilename(
            path.c_str(), nullptr, GENERIC_READ, WICDecodeMetadataCacheOnDemand,
            dec.put())))
        return nullptr;
    CP<IWICBitmapFrameDecode> frame;
    if (FAILED(dec->GetFrame(0, frame.put())))
        return nullptr;
    CP<IWICBitmapScaler> scaler;
    if (FAILED(wic->CreateBitmapScaler(scaler.put())))
        return nullptr;
    if (FAILED(scaler->Initialize(frame.get(), size, size,
                                  WICBitmapInterpolationModeFant)))
        return nullptr;
    CP<IWICFormatConverter> conv;
    if (FAILED(wic->CreateFormatConverter(conv.put())))
        return nullptr;
    if (FAILED(conv->Initialize(scaler.get(), kWICPixelFormat32bppPBGRA,
                                WICBitmapDitherTypeNone, nullptr, 0,
                                WICBitmapPaletteTypeCustom)))
        return nullptr;
    auto img = std::make_shared<IconImg>();
    img->w = size;
    img->h = size;
    img->px.resize((size_t)size * size);
    if (FAILED(conv->CopyPixels(nullptr, size * 4, size * size * 4,
                                (BYTE*)img->px.data())))
        return nullptr;
    return img;
}

// Call with g_iconMx held. When there are too many icons, the ones that were
// not needed for the longest time go.
static void StoreIcon(const std::wstring& key, IconPtr img) {
    auto bytes = [](const IconPtr& i) {
        return i ? i->px.size() * sizeof(uint32_t) : 0;
    };
    CachedIcon& icon = g_icons[key];
    g_iconBytes += bytes(img) - bytes(icon.img);
    icon = {std::move(img), ++g_iconUse};
    if (g_iconBytes <= kIconBytes)
        return;
    std::vector<std::pair<uint64_t, std::wstring>> byAge;
    for (auto& [k, i] : g_icons)
        byAge.emplace_back(i.used, k);
    std::sort(byAge.begin(), byAge.end());
    for (auto& [used, k] : byAge) {
        if (g_iconBytes <= kIconBytes / 4 * 3)
            break;
        auto it = g_icons.find(k);
        g_iconBytes -= bytes(it->second.img);
        g_icons.erase(it);
    }
    Wh_Log(L"Icons: %d kept", (int)g_icons.size());
}

static void NotifyIconReady() {
    if (!g_iconNotifyPosted.exchange(true))
        if (HWND w = g_msgWnd)
            PostMessageW(w, WM_CSM_ICONREADY, 0, 0);
}

// Returns the icon if loaded; otherwise schedules a load and returns null.
static IconPtr GetIcon(const std::wstring& parsing, int px) {
    if (parsing.empty() || px <= 0)
        return nullptr;
    std::wstring key = parsing + L"|" + std::to_wstring(px);
    {
        std::lock_guard<std::mutex> lk(g_iconMx);
        auto it = g_icons.find(key);
        if (it != g_icons.end()) {
            it->second.used = ++g_iconUse;
            return it->second.img;
        }
        if (g_iconPending.count(key))
            return nullptr;
        g_iconPending.insert(key);
    }
    PostWork([key, parsing, px] {
        IconPtr img = LoadShellIcon(parsing, px);
        {
            std::lock_guard<std::mutex> lk(g_iconMx);
            StoreIcon(key, img);
            g_iconPending.erase(key);
        }
        NotifyIconReady();
    });
    return nullptr;
}

// Icons that could not be loaded get another chance.
static void ForgetMissingIcons() {
    std::lock_guard<std::mutex> lk(g_iconMx);
    std::erase_if(g_icons, [](const auto& i) { return !i.second.img; });
}

// ============================================================================
// Data model
// ============================================================================
struct Entry {
    std::wstring name, parsing, appId;
};

struct Node {
    std::wstring name, parsing;
    bool folder = false;
    bool expanded = false;
    std::vector<std::shared_ptr<Node>> kids;
};

enum RightKind { RK_OPEN, RK_RECENT, RK_FOLDERS };

struct RightDef {
    std::wstring text, target, iconParsing;
    wchar_t glyph = 0;
    int kind = RK_OPEN;
    bool sepBefore = false;
    std::wstring id;  // of a built-in entry; empty for a folder the user added
    int line = 0;     // place in folders.txt (see BuildFolders)
};

struct Data {
    std::vector<Entry> apps;  // every app from the Apps folder, sorted by name
    std::vector<Entry> mfu;   // frequently used, see ComputeMfu
    std::shared_ptr<Node> root;
    std::vector<Entry> recent;
    std::vector<RightDef> right;
    IconPtr userPic;
    std::wstring userPicFrom;  // the file, its time and the size
    std::wstring userName;
    ULONGLONG time = 0;
};

static std::mutex g_dataMx;
static std::shared_ptr<Data> g_data;
static std::atomic<bool> g_refreshing{false}, g_refreshAgain{false};

static std::shared_ptr<Data> CurrentData() {
    std::lock_guard<std::mutex> lk(g_dataMx);
    return g_data;
}

static void EnumApps(std::vector<Entry>& out) {
    CP<IShellItem> folder;
    if (FAILED(SHGetKnownFolderItem(kFOLDERID_AppsFolder, KF_FLAG_DEFAULT,
                                    nullptr, IID_PPV_ARGS(folder.put()))))
        return;
    CP<IEnumShellItems> en;
    if (FAILED(folder->BindToHandler(nullptr, kBHID_EnumItems,
                                     IID_PPV_ARGS(en.put()))))
        return;
    for (;;) {
        CP<IShellItem> it;
        ULONG n = 0;
        if (en->Next(1, it.put(), &n) != S_OK || !n)
            break;
        PWSTR name = nullptr, id = nullptr;
        it->GetDisplayName(SIGDN_NORMALDISPLAY, &name);
        it->GetDisplayName(SIGDN_PARENTRELATIVEPARSING, &id);
        if (name && id && *name)
            out.push_back({name, std::wstring(L"shell:AppsFolder\\") + id, id});
        CoTaskMemFree(name);
        CoTaskMemFree(id);
    }
    std::sort(out.begin(), out.end(), [](const Entry& a, const Entry& b) {
        return CompareStringEx(LOCALE_NAME_USER_DEFAULT,
                               LINGUISTIC_IGNORECASE | SORT_DIGITSASNUMBERS,
                               a.name.c_str(), -1, b.name.c_str(), -1, nullptr,
                               nullptr, 0) == CSTR_LESS_THAN;
    });
}

static bool NameLess(const std::wstring& a, const std::wstring& b) {
    return CompareStringEx(LOCALE_NAME_USER_DEFAULT,
                           LINGUISTIC_IGNORECASE | SORT_DIGITSASNUMBERS,
                           a.c_str(), -1, b.c_str(), -1, nullptr, nullptr,
                           0) == CSTR_LESS_THAN;
}

static void ScanDir(const std::wstring& dir, Node& node, int depth) {
    if (depth > 8)
        return;
    WIN32_FIND_DATAW fd;
    HANDLE h = FindFirstFileW((dir + L"\\*").c_str(), &fd);
    if (h == INVALID_HANDLE_VALUE)
        return;
    do {
        std::wstring fn = fd.cFileName;
        if (fn == L"." || fn == L"..")
            continue;
        if (fd.dwFileAttributes &
            (FILE_ATTRIBUTE_HIDDEN | FILE_ATTRIBUTE_SYSTEM))
            continue;
        std::wstring full = dir + L"\\" + fn;
        std::wstring display = FileDisplayName(full);
        if (fd.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) {
            std::shared_ptr<Node> child;
            for (auto& k : node.kids)
                if (k->folder &&
                    CompareStringOrdinal(k->name.c_str(), -1, display.c_str(),
                                         -1, TRUE) == CSTR_EQUAL)
                    child = k;
            if (!child) {
                child = std::make_shared<Node>();
                child->name = display;
                child->parsing = full;
                child->folder = true;
                node.kids.push_back(child);
            }
            ScanDir(full, *child, depth + 1);
        } else {
            std::wstring ext = Lower(PathFindExtensionW(fn.c_str()));
            if (ext == L".ini")
                continue;
            bool dup = false;
            for (auto& k : node.kids)
                if (!k->folder &&
                    CompareStringOrdinal(k->name.c_str(), -1, display.c_str(),
                                         -1, TRUE) == CSTR_EQUAL)
                    dup = true;
            if (dup)
                continue;
            auto n = std::make_shared<Node>();
            n->name = display;
            n->parsing = full;
            node.kids.push_back(n);
        }
    } while (FindNextFileW(h, &fd));
    FindClose(h);
}

static void SortTree(Node& n) {
    // Windows 7 order: programs first, then folders, each alphabetically.
    n.kids.erase(std::remove_if(n.kids.begin(), n.kids.end(),
                                [](const std::shared_ptr<Node>& k) {
                                    if (k->folder)
                                        SortTree(*k);
                                    return k->folder && k->kids.empty();
                                }),
                 n.kids.end());
    std::sort(
        n.kids.begin(), n.kids.end(),
        [](const std::shared_ptr<Node>& a, const std::shared_ptr<Node>& b) {
            if (a->folder != b->folder)
                return !a->folder;
            return NameLess(a->name, b->name);
        });
}

static void CollectNames(const Node& n, std::unordered_set<std::wstring>& out) {
    for (auto& k : n.kids) {
        if (k->folder)
            CollectNames(*k, out);
        else
            out.insert(Lower(k->name));
    }
}

static std::wstring Rot13(const std::wstring& s) {
    std::wstring r = s;
    for (auto& c : r) {
        if (c >= L'A' && c <= L'Z')
            c = L'A' + (c - L'A' + 13) % 26;
        else if (c >= L'a' && c <= L'z')
            c = L'a' + (c - L'a' + 13) % 26;
    }
    return r;
}

struct UsageRec {
    std::wstring id;
    int count;       // starts; Windows does not count those from the taskbar
    DWORD activeMs;  // time in the foreground
    ULONGLONG last;
};

static std::vector<UsageRec> ReadUserAssist() {
    std::vector<UsageRec> out;
    HKEY k;
    if (RegOpenKeyExW(HKEY_CURRENT_USER,
                      L"Software\\Microsoft\\Windows\\CurrentVersion\\Explorer"
                      L"\\UserAssist\\"
                      L"{CEBFF5CD-ACE2-4F4F-9178-9926F41749EA}\\Count",
                      0, KEY_READ, &k) != ERROR_SUCCESS)
        return out;
    for (DWORD i = 0;; i++) {
        wchar_t name[1024];
        DWORD nlen = 1024, type = 0;
        BYTE data[128];
        DWORD dlen = sizeof(data);
        LONG r = RegEnumValueW(k, i, name, &nlen, nullptr, &type, data, &dlen);
        if (r == ERROR_NO_MORE_ITEMS)
            break;
        if (r != ERROR_SUCCESS || type != REG_BINARY || dlen < 68)
            continue;
        UsageRec u;
        u.id = Rot13(name);
        memcpy(&u.count, data + 4, 4);
        memcpy(&u.activeMs, data + 12, 4);
        memcpy(&u.last, data + 60, 8);
        if (u.count > 0 || u.activeMs > 0)
            out.push_back(u);
    }
    RegCloseKey(k);
    return out;
}

static std::wstring LinkAppId(const std::wstring& lnk) {
    CP<IShellItem2> si;
    if (FAILED(SHCreateItemFromParsingName(lnk.c_str(), nullptr,
                                           IID_PPV_ARGS(si.put()))))
        return L"";
    PWSTR v = nullptr;
    std::wstring r;
    if (SUCCEEDED(si->GetString(PKEY_AppUserModel_ID, &v)) && v)
        r = v;
    CoTaskMemFree(v);
    return r;
}

static void TaskbarPinned(std::unordered_set<std::wstring>& names,
                          std::unordered_set<std::wstring>& ids) {
    std::wstring dir =
        KnownFolderPath(kFOLDERID_RoamingAppData) +
        L"\\Microsoft\\Internet Explorer\\Quick Launch\\User Pinned\\TaskBar";
    WIN32_FIND_DATAW fd;
    HANDLE h = FindFirstFileW((dir + L"\\*.lnk").c_str(), &fd);
    if (h == INVALID_HANDLE_VALUE)
        return;
    do {
        std::wstring full = dir + L"\\" + fd.cFileName;
        names.insert(Lower(FileDisplayName(full)));
        std::wstring n = fd.cFileName;
        if (n.size() > 4)
            names.insert(Lower(n.substr(0, n.size() - 4)));
        std::wstring id = LinkAppId(full);
        if (!id.empty())
            ids.insert(Lower(id));
    } while (FindNextFileW(h, &fd));
    FindClose(h);
}

// The user's own apps, in the user's order.
static std::wstring PinFile() {
    return DataFile(L"startlist.txt");
}
static bool ListExists() {
    return ListFileExists(PinFile());
}
static std::wstring HiddenFile() {
    return DataFile(L"hidden.txt");
}

// The apps the user removed from the automatic part of the list.
static std::unordered_set<std::wstring> HiddenApps() {
    std::unordered_set<std::wstring> out;
    for (auto& l : ReadLines(HiddenFile()))
        out.insert(Lower(l));
    return out;
}
static bool IsHidden(const std::unordered_set<std::wstring>& hidden,
                     const Entry& e) {
    return hidden.count(Lower(e.parsing)) || hidden.count(Lower(e.appId));
}

// lines: "<parsing>\t<name>"
static std::vector<Entry> LoadPinned() {
    std::vector<Entry> out;
    for (auto& l : ReadLines(PinFile())) {
        size_t t = l.find(L'\t');
        Entry e;
        e.parsing = t == std::wstring::npos ? l : l.substr(0, t);
        e.name = t == std::wstring::npos ? FileDisplayName(l) : l.substr(t + 1);
        out.push_back(e);
    }
    return out;
}

static bool SavePinned(const std::vector<Entry>& v) {
    std::vector<std::wstring> lines;
    for (auto& e : v)
        lines.push_back(e.parsing + L"\t" + e.name);
    return WriteLines(PinFile(), lines);
}

static std::wstring UserPicturePath(int mode) {
    if (mode == PIC_NONE)
        return L"";
    std::wstring sid;
    HANDLE tok;
    if (OpenProcessToken(GetCurrentProcess(), TOKEN_QUERY, &tok)) {
        BYTE buf[256];
        DWORD len = 0;
        if (GetTokenInformation(tok, TokenUser, buf, sizeof(buf), &len)) {
            PWSTR s = nullptr;
            if (ConvertSidToStringSidW(((TOKEN_USER*)buf)->User.Sid, &s)) {
                sid = s;
                LocalFree(s);
            }
        }
        CloseHandle(tok);
    }
    if (!sid.empty()) {
        std::wstring key =
            L"SOFTWARE\\Microsoft\\Windows\\CurrentVersion\\AccountPicture\\Use"
            L"rs\\" +
            sid;
        for (const wchar_t* v :
             {L"Image192", L"Image240", L"Image448", L"Image96"}) {
            wchar_t path[MAX_PATH];
            DWORD sz = sizeof(path);
            if (RegGetValueW(HKEY_LOCAL_MACHINE, key.c_str(), v, RRF_RT_REG_SZ,
                             nullptr, path, &sz) == ERROR_SUCCESS &&
                GetFileAttributesW(path) != INVALID_FILE_ATTRIBUTES)
                return path;
        }
    }
    wchar_t pd[MAX_PATH];
    if (GetEnvironmentVariableW(L"ProgramData", pd, MAX_PATH)) {
        for (const wchar_t* f :
             {L"\\Microsoft\\User Account Pictures\\user-192.png",
              L"\\Microsoft\\User Account Pictures\\user.png"}) {
            std::wstring p = std::wstring(pd) + f;
            if (GetFileAttributesW(p.c_str()) != INVALID_FILE_ATTRIBUTES)
                return p;
        }
    }
    return L"";
}

static std::vector<RightDef> BuildRight(std::wstring& userName) {
    std::vector<RightDef> r;
    std::wstring profile = KnownFolderPath(kFOLDERID_Profile);
    userName = profile.empty() ? L"" : FileDisplayName(profile);
    auto add = [&](const wchar_t* id, const std::wstring& text,
                   const std::wstring& target, wchar_t glyph,
                   int kind = RK_OPEN, bool sep = false,
                   std::wstring iconParsing = L"") {
        RightDef d;
        d.id = id;
        d.text = text;
        d.target = target;
        d.glyph = glyph;
        d.kind = kind;
        d.sepBefore = sep;
        d.iconParsing = iconParsing.empty() ? target : iconParsing;
        r.push_back(d);
    };
    if (!profile.empty())
        add(L"user", userName, profile, 0xEC25);
    const struct {
        const wchar_t* id;
        const GUID& folder;
        wchar_t glyph;
    } known[] = {{L"documents", kFOLDERID_Documents, 0xF000},
                 {L"downloads", kFOLDERID_Downloads, 0xE896},
                 {L"pictures", kFOLDERID_Pictures, 0xEB9F},
                 {L"music", kFOLDERID_Music, 0xEC4F}};
    for (auto& k : known) {
        std::wstring p = KnownFolderPath(k.folder);
        if (!p.empty())
            add(k.id, FileDisplayName(p), p, k.glyph);
    }
    add(L"recent", S->recent, KnownFolderPath(kFOLDERID_Recent), 0xE823,
        RK_RECENT, true);
    add(L"pc", S->pc, L"shell:::{20D04FE0-3AEA-1069-A2D8-08002B30309D}",
        0xEC4E);
    add(L"settings", S->settings, L"ms-settings:", 0xE713, RK_OPEN, true,
        L"shell:AppsFolder\\windows.immersivecontrolpanel_cw5n1h2txyewy!"
        L"microsoft.windows.immersivecontrolpanel");
    add(L"control", S->controlPanel,
        L"shell:::{26EE0668-A00A-44D7-9371-BEB064C98683}", 0xF8A6);
    add(L"run", S->run, L"shell:::{2559a1f3-21d7-11d4-bdaf-00c04f60b9f0}",
        0xE7EF);
    return r;
}

// Installers, uninstallers and help files. Only whole words count, or
// "HelpDesk" would be missing, too. In the middle of a name, "setup" and the
// like belong to real programs like "Inno Setup Compiler". At the end they do
// if the program is used often, like "Revo Uninstaller". The other words always
// count: nobody misses "Uninstall Foo" or "Foo Help".
static bool LooksLikeInstaller(const std::wstring& name,
                               bool usedOften = false) {
    std::vector<std::wstring> words;
    for (wchar_t c : L' ' + Fold(name)) {
        if (c != L' ')
            words.back() += c;
        else if (words.empty() || !words.back().empty())
            words.emplace_back();
    }
    while (words.size() > 1 &&  // "Foo Setup 1.2 (64-bit)" ends with "Setup"
           (words.back().empty() || words.back() == L"bit" ||
            words.back().find_first_of(L"0123456789") != std::wstring::npos))
        words.pop_back();
    for (auto& w : words) {
        if (w == L"setup" || w == L"installer" || w == L"uninstaller") {
            if (!usedOften && (&w == &words.front() || &w == &words.back()))
                return true;
            continue;
        }
        if (w == L"readme" || w == L"help" || w == L"hilfe")
            return true;
        for (const wchar_t* start :
             {L"uninstall", L"deinstall", L"desinstal", L"disinstalla"})
            if (w.starts_with(start))
                return true;
    }
    return false;
}

// Manuals, web pages and the like, which programs put next to themselves in the
// Start menu
static bool LooksLikeDocument(const Entry& e) {
    std::wstring id = Lower(e.appId), name = Lower(e.name);
    if (id.starts_with(L"http"))
        return true;
    for (const wchar_t* w : {L".htm", L".html", L".txt", L".pdf", L".chm",
                             L".url", L".rtf", L".md"})
        if (id.ends_with(w))
            return true;
    for (const wchar_t* w : {L"manual", L"release notes", L"documentation",
                             L"license", L"website", L"faq"})
        if (name.find(w) != std::wstring::npos)
            return true;
    return false;
}

// Names of the programs in the Start menu folders, newest first; one per
// program folder, because some programs put half a dozen links there. Windows'
// own tools are left out.
static std::vector<std::wstring> NewestPrograms(
    const std::unordered_set<std::wstring>& usable) {
    struct Link {
        std::wstring name;
        ULONGLONG time;
    };
    std::vector<Link> all;
    std::function<void(const std::wstring&, int)> scan =
        [&](const std::wstring& dir, int depth) {
            WIN32_FIND_DATAW fd;
            HANDLE h = FindFirstFileW((dir + L"\\*").c_str(), &fd);
            if (h == INVALID_HANDLE_VALUE)
                return;
            Link best{L"", 0};
            do {
                std::wstring n = Lower(fd.cFileName);
                if (fd.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) {
                    static const std::unordered_set<std::wstring> skip = {
                        L".",
                        L"..",
                        L"startup",
                        L"administrative tools",
                        L"accessories",
                        L"accessibility",
                        L"system tools",
                        L"windows powershell",
                        L"maintenance"};
                    if (depth < 4 && !skip.count(n))
                        scan(dir + L"\\" + fd.cFileName, depth + 1);
                    continue;
                }
                if (!n.ends_with(L".lnk"))
                    continue;
                Link l{n.substr(0, n.size() - 4),
                       ((ULONGLONG)fd.ftCreationTime.dwHighDateTime << 32) |
                           fd.ftCreationTime.dwLowDateTime};
                if (!usable.count(l.name))
                    continue;
                if (depth == 0)
                    all.push_back(l);
                else if (l.time > best.time)
                    best = l;
            } while (FindNextFileW(h, &fd));
            FindClose(h);
            if (best.time)
                all.push_back(best);
        };
    for (const GUID* id : {&kFOLDERID_Programs, &kFOLDERID_CommonPrograms}) {
        std::wstring p = KnownFolderPath(*id);
        if (!p.empty())
            scan(p, 0);
    }
    std::sort(all.begin(), all.end(),
              [](const Link& a, const Link& b) { return a.time > b.time; });
    std::vector<std::wstring> out;
    for (auto& l : all)
        out.push_back(l.name);
    return out;
}

// The automatic part of the left list: the most used apps, then those that are
// on the taskbar anyway, then new programs, then the apps of Windows. The last
// two are for PCs where Windows has not counted enough yet; without them the
// list would be too short. Apps the user removed are in it, too, so that they
// can be brought back; FrequentApps leaves them out.
static std::vector<Entry> ComputeMfu(const std::vector<Entry>& apps) {
    std::unordered_map<std::wstring, const Entry*> byId;
    for (auto& a : apps)
        byId[Lower(a.appId)] = &a;
    std::unordered_set<std::wstring> excludedIds, excludedNames, taskbarIds,
        taskbarNames;
    TaskbarPinned(taskbarNames, taskbarIds);
    for (auto& e : LoadPinned()) {
        excludedIds.insert(Lower(e.parsing));
        excludedNames.insert(Lower(e.name));
        if (Lower(e.parsing).ends_with(
                L".lnk")) {  // the same app has another address there
            std::wstring id = LinkAppId(e.parsing);
            if (!id.empty())
                excludedIds.insert(Lower(id));
        }
    }
    const auto hidden = HiddenApps();
    auto unwanted = [&](const Entry& e, bool usedOften = false) {
        std::wstring name = Lower(e.name);
        return excludedIds.count(Lower(e.appId)) ||
               excludedIds.count(Lower(e.parsing)) ||
               excludedNames.count(name) || LooksLikeInstaller(name, usedOften);
    };

    FILETIME ftNow;
    GetSystemTimeAsFileTime(&ftNow);
    ULONGLONG now =
        ((ULONGLONG)ftNow.dwHighDateTime << 32) | ftNow.dwLowDateTime;
    struct Cand {
        const Entry* e;
        double score;
        bool taskbar;  // one click away already: only used when there are not
                       // enough others
    };
    std::vector<Cand> cands;
    std::unordered_set<const Entry*> seen;
    for (auto& u : ReadUserAssist()) {
        auto it = byId.find(Lower(u.id));
        if (it == byId.end())
            continue;
        const Entry* e = it->second;
        if (seen.count(e))
            continue;
        double usage =
            u.count +
            u.activeMs / 120000.0;  // two minutes in front count like one start
        if (unwanted(*e, usage >= 3))
            continue;
        double ageDays = u.last && u.last < now
                             ? (double)(now - u.last) / 864000000000.0
                             : 365.0;
        double score = usage * (std::pow(0.5, ageDays / 10.0) + 0.0001);
        cands.push_back({e, score,
                         taskbarIds.count(Lower(e->appId)) ||
                             taskbarIds.count(Lower(e->parsing)) ||
                             taskbarNames.count(Lower(e->name))});
        seen.insert(e);
    }
    for (auto& a : apps) {
        if (seen.count(&a) || !(taskbarIds.count(Lower(a.appId)) ||
                                taskbarNames.count(Lower(a.name))))
            continue;
        if (unwanted(a))
            continue;
        cands.push_back({&a, 0, true});
    }
    std::sort(cands.begin(), cands.end(), [](const Cand& a, const Cand& b) {
        return a.taskbar != b.taskbar ? b.taskbar : a.score > b.score;
    });
    const size_t enough =
        g_set.fillTo + 10;  // a few spare ones, see FrequentApps
    std::vector<Entry> out;
    std::unordered_set<std::wstring> names, hiddenNames;
    auto take = [&](const Entry& e) {
        auto& known = IsHidden(hidden, e) ? hiddenNames : names;
        if (names.size() < enough && known.insert(Lower(e.name)).second)
            out.push_back(e);
    };
    for (auto& c : cands)
        take(*c.e);
    if (names.size() < enough) {
        std::unordered_map<std::wstring, const Entry*> byName;
        std::unordered_set<std::wstring> usable;
        for (auto& a : apps) {
            if (unwanted(a) || LooksLikeDocument(a))
                continue;
            const Entry*& known = byName[Lower(a.name)];
            if (!known || IsHidden(hidden, *known))
                known = &a;
            usable.insert(Lower(a.name));
        }
        for (auto& n : NewestPrograms(usable))
            take(*byName[n]);
        for (auto& a : apps)  // sorted by name
            if (a.appId.find(L'!') != std::wstring::npos && !unwanted(a))
                take(a);
    }
    return out;
}

// The file or folder that a shortcut leads to, or nothing if it leads to
// something else.
static std::wstring ShortcutTarget(const std::wstring& shortcut) {
    CP<IShellLinkW> link;
    CP<IPersistFile> file;
    if (FAILED(CoCreateInstance(kCLSID_ShellLink, nullptr, CLSCTX_INPROC_SERVER,
                                IID_PPV_ARGS(link.put()))) ||
        FAILED(link->QueryInterface(IID_PPV_ARGS(file.put()))) ||
        FAILED(file->Load(shortcut.c_str(), STGM_READ)))
        return L"";
    wchar_t raw[1024] = L"", path[1024] = L"";
    if (link->GetPath(raw, ARRAYSIZE(raw), nullptr, SLGP_RAWPATH) != S_OK)
        return L"";
    DWORD n = ExpandEnvironmentStringsW(raw, path, ARRAYSIZE(path));
    return n && n <= ARRAYSIZE(path) ? path : raw;
}

// Only looks at the disks of this PC: a network folder that is gone would take
// seconds to answer.
static bool IsGone(const std::wstring& path) {
    wchar_t root[] = L"?:\\";
    root[0] = path[0];
    return path.size() > 2 && path[1] == L':' &&
           GetDriveTypeW(root) == DRIVE_FIXED &&
           GetFileAttributesW(path.c_str()) == INVALID_FILE_ATTRIBUTES;
}

// Windows keeps a shortcut for everything that was opened. Among them are also
// addresses inside of apps, like a page of the settings, and files that were
// deleted since.
static std::vector<Entry> ReadRecent() {
    std::vector<Entry> out;
    std::wstring dir = KnownFolderPath(kFOLDERID_Recent);
    if (dir.empty())
        return out;
    struct R {
        std::wstring name, path;
        ULONGLONG t;
    };
    std::vector<R> v;
    WIN32_FIND_DATAW fd;
    HANDLE h = FindFirstFileW((dir + L"\\*.lnk").c_str(), &fd);
    if (h != INVALID_HANDLE_VALUE) {
        do {
            if (fd.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY)
                continue;
            std::wstring n = fd.cFileName;
            n = n.substr(0, n.size() - 4);
            v.push_back({n, dir + L"\\" + fd.cFileName,
                         ((ULONGLONG)fd.ftLastWriteTime.dwHighDateTime << 32) |
                             fd.ftLastWriteTime.dwLowDateTime});
        } while (FindNextFileW(h, &fd));
        FindClose(h);
    }
    std::sort(v.begin(), v.end(),
              [](const R& a, const R& b) { return a.t > b.t; });
    std::unordered_set<std::wstring> seen;
    for (size_t i = 0; i < v.size() && i < 60 && out.size() < 15; i++) {
        std::wstring target = ShortcutTarget(v[i].path);
        if (target.empty() || IsGone(target) ||
            !seen.insert(Lower(target)).second)
            continue;
        // the name of the shortcut may have a number behind it
        std::wstring name = PathFindFileNameW(target.c_str());
        if (name.empty() || PathIsRootW(target.c_str()))
            name = v[i].name;
        out.push_back({name, v[i].path, L""});
    }
    return out;
}

// The app list and the All Programs tree are the expensive part (about a
// second) and rarely change, so they are only rebuilt when a Start Menu folder
// or the folder of the packaged apps changed, or after 10 minutes, when the
// menu has closed. Worker thread only.
static HANDLE g_progWatch[3];
static std::atomic<ULONGLONG> g_fullBuildTime{0};
static const ULONGLONG kFullBuildAfter = 10 * 60 * 1000;
static void BuildTree(Data& d);

static bool ProgramsChanged() {
    bool changed = false;
    for (HANDLE h : g_progWatch) {
        if (h && WaitForSingleObject(h, 0) == WAIT_OBJECT_0) {
            changed = true;
            FindNextChangeNotification(h);
        }
    }
    return changed;
}

static void CloseProgramWatches() {
    for (HANDLE& h : g_progWatch) {
        if (h)
            FindCloseChangeNotification(h);
        h = nullptr;
    }
}

// opening: the menu is about to be used, so nothing takes long that can wait
static void BuildData(bool opening) {
    ULONGLONG t0 = GetTickCount64();
    auto d = std::make_shared<Data>();
    auto prev = CurrentData();
    bool full = !prev || !prev->root || ProgramsChanged() ||
                (!opening && t0 - g_fullBuildTime > kFullBuildAfter);
    if (!full) {
        d->apps = prev->apps;
        d->root = prev->root;
    } else {
        const GUID* folders[3] = {&kFOLDERID_Programs,
                                  &kFOLDERID_CommonPrograms,
                                  &kFOLDERID_LocalAppData};
        for (int i = 0; i < 3; i++) {
            std::wstring p = KnownFolderPath(*folders[i]);
            if (g_progWatch[i] || p.empty())
                continue;
            // Watch first, so that no change is missed. Each packaged app has a
            // folder in "Packages"; what happens inside of it doesn't matter.
            const bool packages = i == 2;
            HANDLE h = FindFirstChangeNotificationW(
                packages ? (p + L"\\Packages").c_str() : p.c_str(), !packages,
                packages ? FILE_NOTIFY_CHANGE_DIR_NAME
                         : FILE_NOTIFY_CHANGE_FILE_NAME |
                               FILE_NOTIFY_CHANGE_DIR_NAME |
                               FILE_NOTIFY_CHANGE_LAST_WRITE);
            g_progWatch[i] = h == INVALID_HANDLE_VALUE ? nullptr : h;
        }
        ForgetMissingIcons();
        g_fullBuildTime = t0;
        EnumApps(d->apps);
    }
    ULONGLONG tApps = GetTickCount64();
    // without the automatic part only needed to start the own list once (see
    // BuildLeft)
    if (g_set.fillTo > 0 || !ListExists())
        d->mfu = ComputeMfu(d->apps);
    ULONGLONG tMfu = GetTickCount64();
    if (full)
        BuildTree(*d);
    ULONGLONG tTree = GetTickCount64();
    d->recent = ReadRecent();
    d->right = BuildRight(d->userName);
    int picMode = g_set.userPicture;
    std::wstring pic = UserPicturePath(picMode);
    WIN32_FILE_ATTRIBUTE_DATA info{};
    if (!pic.empty() &&
        GetFileAttributesExW(pic.c_str(), GetFileExInfoStandard, &info)) {
        const int px = (int)std::lround(62 * g_scale);
        d->userPicFrom =
            pic + L"|" + std::to_wstring(info.ftLastWriteTime.dwHighDateTime) +
            L"|" + std::to_wstring(info.ftLastWriteTime.dwLowDateTime) + L"|" +
            std::to_wstring(px);
        if (prev && prev->userPic && prev->userPicFrom == d->userPicFrom) {
            d->userPic = prev->userPic;
        } else {
            d->userPic = LoadImageFile(pic, px);
            Wh_Log(L"User picture (mode %d) loaded: %d", picMode,
                   d->userPic != nullptr);
        }
    }
    d->time = GetTickCount64();
    {
        std::lock_guard<std::mutex> lk(g_dataMx);
        g_data = d;
    }
    Wh_Log(
        L"Data built in %d ms (%s; apps %d, frequent %d, tree %d, rest %d): %d "
        L"apps, %d mfu, %d recent",
        (int)(GetTickCount64() - t0), full ? L"full" : L"quick",
        (int)(tApps - t0), (int)(tMfu - tApps), (int)(tTree - tMfu),
        (int)(GetTickCount64() - tTree), (int)d->apps.size(),
        (int)d->mfu.size(), (int)d->recent.size());
    if (HWND w = g_msgWnd)
        PostMessageW(w, WM_CSM_DATAREADY, 0, 0);
}

static void BuildTree(Data& data) {
    Data* d = &data;
    d->root = std::make_shared<Node>();
    d->root->folder = true;
    for (auto& g : {kFOLDERID_Programs, kFOLDERID_CommonPrograms}) {
        std::wstring p = KnownFolderPath(g);
        if (!p.empty())
            ScanDir(p, *d->root, 0);
    }
    SortTree(*d->root);
    // Packaged apps (UWP / MSIX) have no shortcut in the Start Menu folders.
    std::unordered_set<std::wstring> names;
    CollectNames(*d->root, names);
    std::vector<std::shared_ptr<Node>> extra;
    for (auto& a : d->apps) {
        if (a.appId.find(L'!') == std::wstring::npos)
            continue;
        if (names.count(Lower(a.name)))
            continue;
        names.insert(Lower(a.name));
        auto n = std::make_shared<Node>();
        n->name = a.name;
        n->parsing = a.parsing;
        extra.push_back(n);
    }
    if (!extra.empty()) {
        d->root->kids.insert(d->root->kids.end(), extra.begin(), extra.end());
        std::stable_sort(
            d->root->kids.begin(), d->root->kids.end(),
            [](const std::shared_ptr<Node>& a, const std::shared_ptr<Node>& b) {
                if (a->folder != b->folder)
                    return !a->folder;
                return NameLess(a->name, b->name);
            });
    }
}

// Size of the app icons in the left column.
static float AppIconSize() {
    return g_set.design == DS_GRID ? 40.0f : 32.0f;
}

static void LoadSettingsOnce();

// A thousand icons take seconds. Only one of them waits in line at a time, so
// an icon that is needed on the screen comes next instead of last.
static void LoadOneByOne(std::shared_ptr<std::vector<std::wstring>> list,
                         size_t i,
                         int px) {
    while (i < list->size() && GetIcon((*list)[i], px))
        i++;  // already there
    if (++i < list->size())
        PostWork([list, i, px] { LoadOneByOne(list, i, px); });
}

// In the order in which they are needed: the menu itself, the settings for the
// search, and at last the long tree of All Programs.
static void PreloadIcons(std::shared_ptr<Data> d) {
    int s16 = (int)std::lround(16 * g_scale),
        s64 = (int)std::lround(64 * g_scale);
    int app = (int)std::lround(AppIconSize() * g_scale);
    for (auto& e : LoadPinned())
        GetIcon(e.parsing, app);
    for (auto& e : d->mfu)
        GetIcon(e.parsing, app);
    for (auto& r : d->right)
        GetIcon(r.iconParsing, s64);
    PostWork(LoadSettingsOnce);
    auto tree = std::make_shared<std::vector<std::wstring>>();
    std::function<void(const Node&)> walk = [&](const Node& n) {
        for (auto& k : n.kids) {
            tree->push_back(k->parsing);
            if (k->folder)
                walk(*k);
        }
    };
    walk(*d->root);
    PostWork([tree, s16] { LoadOneByOne(tree, 0, s16); });
}

// ============================================================================
// Search sources besides the programs: Windows settings and indexed files
// ============================================================================

// --- Settings --------------------------------------------------------------
// Windows lists every searchable setting in
// %WINDIR%\ImmersiveControlPanel\Settings\AllSystemSettings_*.xml (the list its
// own search uses): a localized name, keywords, an icon glyph, and either a
// command (Control Panel) or the internal ID of a Settings page. The Settings
// app maps those page IDs to ms-settings: addresses with a table whose strings
// sit in SystemSettings.dll in pairs (page ID directly followed by its
// address).
struct SettingItem {
    std::wstring name, lname, keys, target;
    wchar_t glyph = 0;
    bool page = false;  // a whole page, not a detail on one
};
static std::mutex g_settingsMx;
static std::shared_ptr<const std::vector<SettingItem>> g_settingsIdx;

static std::shared_ptr<const std::vector<SettingItem>> CurrentSettings() {
    std::lock_guard<std::mutex> lk(g_settingsMx);
    return g_settingsIdx;
}

static bool ReadWholeFile(const std::wstring& path, std::string& out) {
    HANDLE f = CreateFileW(path.c_str(), GENERIC_READ,
                           FILE_SHARE_READ | FILE_SHARE_DELETE, nullptr,
                           OPEN_EXISTING, 0, nullptr);
    if (f == INVALID_HANDLE_VALUE)
        return false;
    LARGE_INTEGER sz{};
    bool ok = GetFileSizeEx(f, &sz) && sz.QuadPart > 0 &&
              sz.QuadPart < 64 * 1024 * 1024;
    if (ok) {
        out.resize((size_t)sz.QuadPart);
        DWORD rd = 0;
        ok = ReadFile(f, out.data(), (DWORD)out.size(), &rd, nullptr) &&
             rd == out.size();
    }
    CloseHandle(f);
    return ok;
}

static std::wstring WinDir() {
    wchar_t w[MAX_PATH];
    UINT n = GetWindowsDirectoryW(w, MAX_PATH);
    return n && n < MAX_PATH ? std::wstring(w, n) : L"C:\\Windows";
}

// The Settings app fills its address table in code: every entry loads the
// address and the page ID with "lea reg, [rip+string]" a few bytes apart.
// Pairing those references gives each page all of its addresses; the one that
// best matches the page's name is used (SettingsPageAudio: "sound" rather than
// "apps-volume"). Should that ever find nothing, the order of the strings
// themselves is the fallback.
static std::unordered_map<std::wstring, std::wstring> SettingsPageUris() {
    std::unordered_map<std::wstring, std::wstring> map;
    std::string bin;
    if (!ReadWholeFile(
            WinDir() + L"\\ImmersiveControlPanel\\SystemSettings.dll", bin) ||
        bin.size() < 0x400)
        return map;
    const BYTE* d = (const BYTE*)bin.data();
    size_t size = bin.size();
    auto rd32 = [&](size_t o) -> uint32_t {
        return o + 4 <= size ? *(const uint32_t*)(d + o) : 0;
    };
    auto rd16 = [&](size_t o) -> uint16_t {
        return o + 2 <= size ? *(const uint16_t*)(d + o) : 0;
    };
    size_t pe = rd32(0x3C);
    if (pe + 24 > size || rd32(pe) != 0x4550)
        return map;
    size_t nsec = rd16(pe + 6), optsz = rd16(pe + 20), sh = pe + 24 + optsz;
    struct Sec {
        uint32_t va, vsize, raw, rawsize, flags;
    };
    std::vector<Sec> secs;
    for (size_t i = 0; i < nsec && sh + i * 40 + 40 <= size; i++) {
        size_t o = sh + i * 40;
        secs.push_back({rd32(o + 12), rd32(o + 8), rd32(o + 20), rd32(o + 16),
                        rd32(o + 36)});
    }
    auto toRva = [&](size_t off) -> uint32_t {
        for (auto& sc : secs)
            if (off >= sc.raw && off < (size_t)sc.raw + sc.rawsize)
                return (uint32_t)(off - sc.raw + sc.va);
        return 0;
    };

    // UTF-16 strings of interest, in file order
    std::unordered_map<uint32_t, std::wstring> strs;  // RVA -> text
    std::vector<std::pair<std::wstring, std::wstring>> adjacent;
    {
        const wchar_t* w = (const wchar_t*)d;
        size_t n = size / 2;
        std::wstring prev;
        size_t prevEnd = 0;
        for (size_t i = 0; i < n;) {
            if (w[i] < 0x20 || w[i] > 0x7E) {
                i++;
                continue;
            }
            size_t st = i;
            while (i < n && w[i] >= 0x20 && w[i] <= 0x7E)
                i++;
            if (i >= n || w[i] != 0 || i - st < 6)
                continue;
            std::wstring str(w + st, i - st);
            bool uri = str.rfind(L"ms-settings:", 0) == 0,
                 page = str.rfind(L"SettingsPage", 0) == 0;
            if (uri || page) {
                if (uint32_t r = toRva(st * 2))
                    strs[r] = str;
            }
            if (uri && prev.rfind(L"SettingsPage", 0) == 0 &&
                st - prevEnd < 100)
                adjacent.push_back({prev, str});
            prev = std::move(str);
            prevEnd = i;
        }
    }

    // lea r64, [rip+disp32] in the code sections that point at those strings
    std::vector<std::pair<uint32_t, const std::wstring*>> refs;
    for (auto& sc : secs) {
        if (!(sc.flags & IMAGE_SCN_CNT_CODE))
            continue;
        size_t endOff = std::min(size, (size_t)sc.raw + sc.rawsize);
        for (size_t o = sc.raw; o + 7 <= endOff; o++) {
            if ((d[o] != 0x48 && d[o] != 0x4C) || d[o + 1] != 0x8D ||
                (d[o + 2] & 0xC7) != 0x05)
                continue;
            uint32_t rva = (uint32_t)(o - sc.raw + sc.va);
            uint32_t target = rva + 7 + (int32_t)rd32(o + 3);
            auto it = strs.find(target);
            if (it != strs.end())
                refs.push_back({rva, &it->second});
        }
    }
    std::unordered_map<std::wstring, std::vector<std::wstring>> cand;
    for (size_t i = 0; i < refs.size(); i++) {
        if (refs[i].second->rfind(L"ms-settings:", 0) != 0)
            continue;
        const std::wstring* best = nullptr;
        uint32_t bestDist = 48;
        for (size_t j = i >= 3 ? i - 3 : 0; j < std::min(refs.size(), i + 4);
             j++) {
            if (refs[j].second->rfind(L"SettingsPage", 0) != 0)
                continue;
            uint32_t dist = refs[j].first > refs[i].first
                                ? refs[j].first - refs[i].first
                                : refs[i].first - refs[j].first;
            if (dist < bestDist) {
                bestDist = dist;
                best = refs[j].second;
            }
        }
        if (best)
            cand[*best].push_back(*refs[i].second);
    }
    for (auto& [page, uris] : cand) {
        // words of the page ID: SettingsPagePowerAndBattery -> power, and,
        // battery
        std::vector<std::wstring> words;
        std::wstring cur;
        for (size_t i = 12; i <= page.size(); i++) {
            if (i == page.size() || iswupper(page[i])) {
                if (cur.size() >= 3)
                    words.push_back(Lower(cur));
                cur.clear();
            }
            if (i < page.size())
                cur += page[i];
        }
        const std::wstring* pick = nullptr;
        int pickScore = -1;
        for (auto& u : uris) {
            int score = 0;
            for (auto& wd : words)
                if (u.find(wd, 12) != std::wstring::npos)
                    score++;
            if (!pick || score > pickScore ||
                (score == pickScore &&
                 (u.size() < pick->size() ||
                  (u.size() == pick->size() && u < *pick)))) {
                pick = &u;
                pickScore = score;
            }
        }
        if (pick)
            map[page] = *pick;
    }
    for (auto& [page, uri] : adjacent)
        map.emplace(page, uri);  // only fills gaps
    return map;
}

static std::wstring XmlUnescape(std::wstring s) {
    std::wstring o;
    o.reserve(s.size());
    for (size_t i = 0; i < s.size(); i++) {
        if (s[i] != L'&') {
            o += s[i];
            continue;
        }
        size_t e = s.find(L';', i);
        if (e == std::wstring::npos) {
            o += s[i];
            continue;
        }
        std::wstring ent = s.substr(i + 1, e - i - 1);
        if (ent == L"amp")
            o += L'&';
        else if (ent == L"lt")
            o += L'<';
        else if (ent == L"gt")
            o += L'>';
        else if (ent == L"quot")
            o += L'"';
        else if (ent == L"apos")
            o += L'\'';
        else if (!ent.empty() && ent[0] == L'#')
            o += (wchar_t)wcstoul(
                ent.c_str() +
                    (ent.size() > 1 && (ent[1] == L'x' || ent[1] == L'X') ? 2
                                                                          : 1),
                nullptr,
                ent.size() > 1 && (ent[1] == L'x' || ent[1] == L'X') ? 16 : 10);
        else
            o += s.substr(i, e - i + 1);
        i = e;
    }
    return o;
}

// Inner text of the first <tag ...>...</tag> between from and to.
static std::wstring XmlTag(const std::wstring& x,
                           size_t from,
                           size_t to,
                           const std::wstring& tag) {
    size_t a = x.find(L"<" + tag, from);
    while (a != std::wstring::npos && a < to) {
        wchar_t c = a + 1 + tag.size() < x.size() ? x[a + 1 + tag.size()] : 0;
        if (c == L'>' || c == L' ')
            break;
        a = x.find(L"<" + tag, a + 1);
    }
    if (a == std::wstring::npos || a >= to)
        return L"";
    size_t b = x.find(L'>', a);
    size_t c = x.find(L"</" + tag + L">", b);
    if (b == std::wstring::npos || c == std::wstring::npos || c > to)
        return L"";
    return XmlUnescape(x.substr(b + 1, c - b - 1));
}

static std::wstring ResolveIndirect(const std::wstring& s) {
    if (s.empty() || s[0] != L'@')
        return s;
    wchar_t buf[2048];
    if (SUCCEEDED(
            SHLoadIndirectString(s.c_str(), buf, ARRAYSIZE(buf), nullptr)))
        return buf;
    return L"";
}

// Words people look for that are missing in Windows' own list.
static void AddSettingWords(std::vector<SettingItem>& items) {
    static const struct {
        const wchar_t *page, *words;
    } kMore[] = {
        {L"ms-settings:startupapps", L";autostart;programme beim start"},
        {L"ms-settings:colors",
         L";dunkel;dunkelmodus;dunkler modus;hell;hellmodus;dark mode;light "
         L"mode"},
        {L"ms-settings:installed-apps", L";programme deinstallieren;uninstall"},
    };
    for (auto& it : items) {
        for (auto& m : kMore)
            if (it.target == m.page)
                it.keys += m.words;
        std::wstring plain;
        if (HasUmlaut(it.name + it.keys))
            plain = L";" + Fold(it.name + L";" + it.keys, true);
        it.keys = Fold(it.keys) + plain;
    }
}

static void LoadSettingsIndex() {
    ULONGLONG t0 = GetTickCount64();
    // The largest list is the complete one (the others are older variants).
    std::wstring dir = WinDir() + L"\\ImmersiveControlPanel\\Settings\\", best;
    ULONGLONG bestSize = 0;
    WIN32_FIND_DATAW fd;
    HANDLE h = FindFirstFileW((dir + L"AllSystemSettings_*.xml").c_str(), &fd);
    if (h != INVALID_HANDLE_VALUE) {
        do {
            ULONGLONG sz =
                ((ULONGLONG)fd.nFileSizeHigh << 32) | fd.nFileSizeLow;
            if (sz > bestSize) {
                bestSize = sz;
                best = dir + fd.cFileName;
            }
        } while (FindNextFileW(h, &fd));
        FindClose(h);
    }
    auto items = std::make_shared<std::vector<SettingItem>>();
    // Resolving the localized names is slow (seconds), so the result is kept in
    // a file and only rebuilt when Windows' list, the Settings app or the
    // display language changes.
    auto stamp = [](const std::wstring& f) {
        WIN32_FILE_ATTRIBUTE_DATA a{};
        if (!GetFileAttributesExW(f.c_str(), GetFileExInfoStandard, &a))
            return std::wstring(L"-");
        wchar_t b[96];
        swprintf(b, 96, L"%lu.%lu.%lu", a.nFileSizeLow,
                 a.ftLastWriteTime.dwHighDateTime,
                 a.ftLastWriteTime.dwLowDateTime);
        return std::wstring(b);
    };
    std::wstring key =
        L"v3|" + best + L"|" + stamp(best) + L"|" +
        stamp(WinDir() + L"\\ImmersiveControlPanel\\SystemSettings.dll") +
        L"|" + std::to_wstring(GetUserDefaultUILanguage());
    std::wstring cacheFile = DataFile(L"settings-index.txt");
    {
        auto lines = ReadLines(cacheFile);
        if (!lines.empty() && lines[0] == key) {
            for (size_t i = 1; i < lines.size(); i++) {
                auto& l = lines[i];
                size_t a = l.find(L'\t'),
                       b = a == std::wstring::npos ? a : l.find(L'\t', a + 1),
                       c = b == std::wstring::npos ? b : l.find(L'\t', b + 1),
                       d = c == std::wstring::npos ? c : l.find(L'\t', c + 1);
                if (d == std::wstring::npos)
                    continue;
                SettingItem it;
                it.target = l.substr(0, a);
                it.glyph = (wchar_t)wcstoul(l.substr(a + 1, b - a - 1).c_str(),
                                            nullptr, 16);
                it.name = l.substr(b + 1, c - b - 1);
                it.lname = Fold(it.name);
                it.page = l[c + 1] == L'p';
                it.keys = l.substr(d + 1);
                items->push_back(std::move(it));
            }
            Wh_Log(L"Settings index: %d entries from the cache in %d ms",
                   (int)items->size(), (int)(GetTickCount64() - t0));
            AddSettingWords(*items);
            std::lock_guard<std::mutex> lk(g_settingsMx);
            g_settingsIdx = items;
            return;
        }
    }
    std::string raw;
    if (best.empty() || !ReadWholeFile(best, raw)) {
        std::lock_guard<std::mutex> lk(g_settingsMx);
        g_settingsIdx = items;
        return;
    }
    int wn = MultiByteToWideChar(CP_UTF8, 0, raw.data(), (int)raw.size(),
                                 nullptr, 0);
    std::wstring x(wn, 0);
    MultiByteToWideChar(CP_UTF8, 0, raw.data(), (int)raw.size(), x.data(), wn);
    raw.clear();
    auto pages = SettingsPageUris();
    std::unordered_set<std::wstring> seen;
    size_t pos = 0;
    const std::wstring open = L"<SearchableContent",
                       close = L"</SearchableContent>";
    while (!g_stopping && (pos = x.find(open, pos)) != std::wstring::npos) {
        size_t end = x.find(close, pos);
        if (end == std::wstring::npos)
            break;
        std::wstring target;
        bool page = false;
        std::wstring link = XmlTag(x, pos, end, L"DeepLink");
        if (!link.empty()) {
            std::wstring host = Lower(XmlTag(x, pos, end, L"HostID"));
            if (host ==
                L"{12b1697e-d3a0-4dbc-b568-ccf64a3f934d}")  // a command line
                target = L"cmd:" + link;
            else if (host ==
                     L"{7e0522fc-1ac4-41ca-afd0-3610417a9c41}")  // a Control
                                                                 // Panel item
                target = L"cmd:%windir%\\system32\\control.exe /name " +
                         link.substr(0, link.find(L'\\'));
            else if (host ==
                     L"{6e6ddbcb-9c89-434b-a994-d5f22239523b}")  // Windows
                                                                 // Security
                target = L"windowsdefender:";
        } else {
            size_t p = x.find(L"<Node Type=\"Page\">", pos);
            if (p != std::wstring::npos && p < end) {
                p += 18;
                size_t q = x.find(L'<', p);
                auto it = pages.find(x.substr(p, q - p));
                if (it != pages.end())
                    target = it->second;
                const size_t group = std::min(x.find(L"\"Group\"", p),
                                              x.find(L"\"Setting\"", p));
                page = group > end;
            }
        }
        if (!target.empty()) {
            SettingItem it;
            it.name = ResolveIndirect(XmlTag(x, pos, end, L"Description"));
            if (!it.name.empty()) {
                it.lname = Fold(it.name);
                if (seen.insert(it.lname + L"|" + target).second) {
                    it.keys = Lower(
                        ResolveIndirect(XmlTag(x, pos, end, L"HighKeywords")) +
                        L";" +
                        ResolveIndirect(XmlTag(x, pos, end, L"Keywords")));
                    std::wstring g = XmlTag(x, pos, end, L"Glyph");
                    std::wstring font = XmlTag(x, pos, end, L"FontFamily");
                    it.glyph = g.size() == 1 &&
                                       font.find(L"Segoe") != std::wstring::npos
                                   ? g[0]
                                   : 0xE713;
                    it.target = target;
                    it.page = page;
                    items->push_back(std::move(it));
                }
            }
        }
        pos = end;
    }
    Wh_Log(L"Settings index: %d entries (%d page addresses) in %d ms",
           (int)items->size(), (int)pages.size(), (int)(GetTickCount64() - t0));
    if (!g_stopping) {
        auto clean = [](std::wstring v) {
            for (auto& ch : v)
                if (ch == L'\t' || ch == L'\r' || ch == L'\n')
                    ch = L' ';
            return v;
        };
        std::vector<std::wstring> lines{key};
        for (auto& it : *items) {
            wchar_t g[8];
            swprintf(g, 8, L"%X", (unsigned)it.glyph);
            lines.push_back(clean(it.target) + L"\t" + g + L"\t" +
                            clean(it.name) + (it.page ? L"\tp\t" : L"\t-\t") +
                            clean(it.keys));
        }
        WriteLines(cacheFile, lines);
    }
    AddSettingWords(*items);
    std::lock_guard<std::mutex> lk(g_settingsMx);
    g_settingsIdx = items;
}

// --- Files -----------------------------------------------------------------
// The Windows Search index, queried through its OLE DB provider on a thread of
// its own, so typing never waits for it. Only the newest query counts.
struct FileHit {
    std::wstring name, path;
    bool late = false;  // shown after the others
};
static const GUID kCLSID_MSDAINITIALIZE = {
    0x2206CDB0,
    0x19C1,
    0x11D1,
    {0x89, 0xE0, 0x00, 0xC0, 0x4F, 0xD7, 0xA8, 0x29}};
static const GUID kIID_IDataInitialize = {
    0x2206CCB1,
    0x19C1,
    0x11D1,
    {0x89, 0xE0, 0x00, 0xC0, 0x4F, 0xD7, 0xA8, 0x29}};
static const GUID kIID_IDBInitialize = {
    0x0C733A8B,
    0x2A1C,
    0x11CE,
    {0xAD, 0xE5, 0x00, 0xAA, 0x00, 0x44, 0x77, 0x3D}};
static const GUID kIID_IDBCreateSession = {
    0x0C733A5D,
    0x2A1C,
    0x11CE,
    {0xAD, 0xE5, 0x00, 0xAA, 0x00, 0x44, 0x77, 0x3D}};
static const GUID kIID_IDBCreateCommand = {
    0x0C733A1D,
    0x2A1C,
    0x11CE,
    {0xAD, 0xE5, 0x00, 0xAA, 0x00, 0x44, 0x77, 0x3D}};
static const GUID kIID_ICommandText = {
    0x0C733A27,
    0x2A1C,
    0x11CE,
    {0xAD, 0xE5, 0x00, 0xAA, 0x00, 0x44, 0x77, 0x3D}};
static const GUID kIID_IRowset = {
    0x0C733A7C,
    0x2A1C,
    0x11CE,
    {0xAD, 0xE5, 0x00, 0xAA, 0x00, 0x44, 0x77, 0x3D}};
static const GUID kIID_IAccessor = {
    0x0C733A8C,
    0x2A1C,
    0x11CE,
    {0xAD, 0xE5, 0x00, 0xAA, 0x00, 0x44, 0x77, 0x3D}};
static const GUID kIID_ICommandProperties = {
    0x0C733A79,
    0x2A1C,
    0x11CE,
    {0xAD, 0xE5, 0x00, 0xAA, 0x00, 0x44, 0x77, 0x3D}};
static const GUID kDBPROPSET_ROWSET = {
    0xC8B522BE,
    0x5CF3,
    0x11CE,
    {0xAD, 0xE5, 0x00, 0xAA, 0x00, 0x44, 0x77, 0x3D}};
static const GUID kDBGUID_DEFAULT = {
    0xC8B521FB,
    0x5CF3,
    0x11CE,
    {0xAD, 0xE5, 0x00, 0xAA, 0x00, 0x44, 0x77, 0x3D}};

static HANDLE g_fsThread, g_fsEvent;
static std::mutex g_fsMx;
static std::wstring g_fsQuery;         // requested (guarded by g_fsMx)
static unsigned g_fsGen = 0;           // generation of the request
static std::vector<FileHit> g_fsHits;  // results (guarded by g_fsMx)
static std::wstring g_fsHitsQuery;
static unsigned g_fsHitsGen = 0;

static bool OpenSearchSession(CP<IDBCreateCommand>& out) {
    CP<IDataInitialize> di;
    if (FAILED(CoCreateInstance(kCLSID_MSDAINITIALIZE, nullptr,
                                CLSCTX_INPROC_SERVER, kIID_IDataInitialize,
                                (void**)di.put())))
        return false;
    CP<IDBInitialize> init;
    wchar_t conn[] =
        L"Provider=Search.CollatorDSO;Extended "
        L"Properties='Application=Windows';";
    if (FAILED(di->GetDataSource(nullptr, CLSCTX_INPROC_SERVER, conn,
                                 kIID_IDBInitialize, (IUnknown**)init.put())) ||
        FAILED(init->Initialize()))
        return false;
    CP<IDBCreateSession> cs;
    if (FAILED(init->QueryInterface(kIID_IDBCreateSession, (void**)cs.put())))
        return false;
    return SUCCEEDED(cs->CreateSession(nullptr, kIID_IDBCreateCommand,
                                       (IUnknown**)out.put()));
}

// Words of the query as a CONTAINS condition: every word as a prefix ("rech*").
static std::wstring ContainsCondition(const std::wstring& q) {
    std::wstring cond, word;
    int words = 0;
    auto flush = [&] {
        if (!word.empty() && words < 6) {
            if (!cond.empty())
                cond += L" AND ";
            cond += L"\"" + word + L"*\"";
            words++;
        }
        word.clear();
    };
    for (wchar_t c : q) {
        if (c == L' ' || c == L'\t') {
            flush();
        } else if (c == L'"' || c == L'\'' || c == L'*' || c == L'(' ||
                   c == L')' || c == L'%' || c < 0x20) {
            // left out: they would break the query
        } else {
            word += c;
        }
    }
    flush();
    return cond;
}

// Files nobody looks for in a Start menu: shortcuts of programs (they are
// listed already), hidden helper files and what belongs to programs and
// programming tools. The path is in lower case.
static bool IsClutter(const std::wstring& path) {
    for (auto dir :
         {L"\\start menu\\", L"\\appdata\\", L"\\programdata\\",
          L"\\program files\\", L"\\program files (x86)\\", L"\\node_modules\\",
          L"\\site-packages\\", L"\\__pycache__\\", L"\\$recycle.bin\\", L"\\.",
          L"\\cache\\", L" cache\\"})
        if ((path + L"\\").find(dir) != std::wstring::npos)
            return true;
    std::wstring file = path.substr(path.rfind(L'\\') + 1);
    if (file == L"desktop.ini" || file == L"thumbs.db" ||
        file.rfind(L"~$", 0) == 0)
        return true;
    size_t dot = file.rfind(L'.');
    if (dot == std::wstring::npos)
        return false;
    for (auto ext :
         {L".lnk", L".dll", L".sys", L".mui", L".pak", L".pyc", L".pyo",
          L".pyd", L".pdb", L".obj", L".lib", L".ilk", L".tmp"})
        if (file.compare(dot, std::wstring::npos, ext) == 0)
            return true;
    return false;
}

// Files that rather belong to a program: technical kinds, and anything many
// folders down.
static bool IsTechnical(const std::wstring& path) {
    if (std::count(path.begin(), path.end(), L'\\') > 8)
        return true;
    size_t dot = path.rfind(L'.');
    if (dot == std::wstring::npos ||
        path.find(L'\\', dot) != std::wstring::npos)
        return false;
    for (auto ext : {L".h", L".hpp", L".inl", L".winmd", L".dat", L".bin",
                     L".db", L".log", L".map", L".jsonlz4", L".mozlz4"})
        if (path.compare(dot, std::wstring::npos, ext) == 0)
            return true;
    return false;
}

// The index of Windows can take half a minute when it is busy, and nothing from
// outside ends that. The menu cannot stop before the search does, so a query
// gets a limit.
constexpr LONG kFileSearchSeconds = 5;

static void LimitTime(ICommandText* cmd) {
    CP<ICommandProperties> props;
    if (FAILED(
            cmd->QueryInterface(kIID_ICommandProperties, (void**)props.put())))
        return;
    DBPROP limit{};
    limit.dwPropertyID = DBPROP_COMMANDTIMEOUT;
    limit.dwOptions = DBPROPOPTIONS_OPTIONAL;
    limit.vValue.vt = VT_I4;
    limit.vValue.lVal = kFileSearchSeconds;
    DBPROPSET set{};
    set.rgProperties = &limit;
    set.cProperties = 1;
    set.guidPropertySet = kDBPROPSET_ROWSET;
    props->SetProperties(1, &set);
}

static bool QueryFiles(CP<IDBCreateCommand>& session,
                       const std::wstring& q,
                       std::vector<FileHit>& out) {
    std::wstring cond = ContainsCondition(q);
    if (cond.empty())
        return true;
    // System.ItemUrl ("file:C:/Users/...") is the real path;
    // System.ItemPathDisplay would be the translated one ("C:\\Benutzer\\..."),
    // which cannot be opened.
    std::wstring sql =
        L"SELECT TOP 400 System.ItemUrl, System.ItemNameDisplay FROM "
        L"SystemIndex WHERE SCOPE='file:' AND "
        L"CONTAINS(System.ItemNameDisplay, '" +
        cond + L"') ORDER BY System.DateModified DESC";
    CP<ICommandText> cmd;
    if (FAILED(session->CreateCommand(nullptr, kIID_ICommandText,
                                      (IUnknown**)cmd.put())) ||
        FAILED(cmd->SetCommandText(kDBGUID_DEFAULT, sql.c_str())))
        return false;
    LimitTime(cmd.get());
    CP<IRowset> rs;
    if (g_stopping ||
        FAILED(cmd->Execute(nullptr, kIID_IRowset, nullptr, nullptr,
                            (IUnknown**)rs.put())) ||
        !rs)
        return false;
    CP<IAccessor> acc;
    if (FAILED(rs->QueryInterface(kIID_IAccessor, (void**)acc.put())))
        return false;
    struct Row {
        DBSTATUS st1;
        DBLENGTH len1;
        wchar_t path[MAX_PATH + 1];
        DBSTATUS st2;
        DBLENGTH len2;
        wchar_t name[MAX_PATH + 1];
    };
    DBBINDING b[2] = {};
    for (int i = 0; i < 2; i++) {
        b[i].iOrdinal = i + 1;
        b[i].dwPart = DBPART_VALUE | DBPART_LENGTH | DBPART_STATUS;
        b[i].dwMemOwner = DBMEMOWNER_CLIENTOWNED;
        b[i].eParamIO = DBPARAMIO_NOTPARAM;
        b[i].wType = DBTYPE_WSTR;
        b[i].cbMaxLen = sizeof(Row::path);
    }
    b[0].obStatus = offsetof(Row, st1);
    b[0].obLength = offsetof(Row, len1);
    b[0].obValue = offsetof(Row, path);
    b[1].obStatus = offsetof(Row, st2);
    b[1].obLength = offsetof(Row, len2);
    b[1].obValue = offsetof(Row, name);
    HACCESSOR ha = 0;
    if (FAILED(acc->CreateAccessor(DBACCESSOR_ROWDATA, 2, b, sizeof(Row), &ha,
                                   nullptr)))
        return false;
    auto row = std::make_unique<Row>();
    HRESULT hr;
    for (;;) {
        if (g_stopping)
            return false;
        HROW rows[20];
        HROW* prows = rows;
        DBCOUNTITEM got = 0;
        hr = rs->GetNextRows(DB_NULL_HCHAPTER, 0, 20, &got, &prows);
        for (DBCOUNTITEM i = 0; i < got; i++) {
            *row = {};
            if (SUCCEEDED(rs->GetData(rows[i], ha, row.get())) &&
                row->st1 == DBSTATUS_S_OK && row->st2 == DBSTATUS_S_OK) {
                std::wstring path = row->path, name = row->name;
                if (path.rfind(L"file:", 0) != 0)
                    continue;
                path.erase(0, 5);
                for (auto& ch : path)
                    if (ch == L'/')
                        ch = L'\\';
                std::wstring lp = Lower(path);
                if (!name.empty() && !IsClutter(lp))
                    out.push_back({name, path, IsTechnical(lp)});
            }
        }
        if (got)
            rs->ReleaseRows(got, rows, nullptr, nullptr, nullptr);
        if (FAILED(hr) || hr == DB_S_ENDOFROWSET || got == 0)
            break;
    }
    acc->ReleaseAccessor(ha, nullptr);
    return SUCCEEDED(hr);
}

static DWORD WINAPI FileSearchThread(void*) {
    CoInitializeEx(nullptr, COINIT_MULTITHREADED);
    SetThreadPriority(GetCurrentThread(), THREAD_PRIORITY_BELOW_NORMAL);
    {
        CP<IDBCreateCommand> session;
        unsigned done = 0;
        while (WaitForSingleObject(g_fsEvent, INFINITE) == WAIT_OBJECT_0 &&
               !g_stopping) {
            std::wstring q;
            unsigned gen;
            {
                std::lock_guard<std::mutex> lk(g_fsMx);
                q = g_fsQuery;
                gen = g_fsGen;
            }
            if (gen == done)
                continue;
            if (q.empty()) {  // nothing to look for
                done = gen;
                {
                    std::lock_guard<std::mutex> lk(g_fsMx);
                    g_fsHits.clear();
                    g_fsHitsQuery.clear();
                    g_fsHitsGen = gen;
                }
                if (HWND w = g_msgWnd)
                    PostMessageW(w, WM_CSM_MOREFOUND, 0, 0);
                continue;
            }
            Sleep(60);  // still typing? then only the last word counts
            {
                std::lock_guard<std::mutex> lk(g_fsMx);
                if (gen != g_fsGen) {
                    SetEvent(g_fsEvent);
                    continue;
                }
            }
            done = gen;
            std::vector<FileHit> hits;
            ULONGLONG t0 = GetTickCount64();
            bool ok = (session || OpenSearchSession(session)) &&
                      QueryFiles(session, q, hits);
            if (!ok && !g_stopping && GetTickCount64() - t0 < 1000) {
                // the index may have restarted; try once with a new connection
                session.reset();
                hits.clear();
                ok = OpenSearchSession(session) && QueryFiles(session, q, hits);
            }
            Wh_Log(L"File search: %d hits in %d ms%s", (int)hits.size(),
                   (int)(GetTickCount64() - t0), ok ? L"" : L" (failed)");
            {
                std::lock_guard<std::mutex> lk(g_fsMx);
                if (gen != g_fsGen)
                    continue;
                g_fsHits = std::move(hits);
                g_fsHitsQuery = q;
                g_fsHitsGen = gen;
            }
            if (HWND w = g_msgWnd)
                PostMessageW(w, WM_CSM_MOREFOUND, 0, 0);
        }
    }
    CoUninitialize();
    return 0;
}

static void RequestFileSearch(std::wstring q) {
    // A single letter matches nearly everything and keeps the index busy for a
    // second.
    if (q.size() < 2)
        q.clear();
    {
        std::lock_guard<std::mutex> lk(g_fsMx);
        g_fsQuery = q;
        g_fsGen++;
    }
    if (!g_fsEvent)
        g_fsEvent = CreateEventW(nullptr, FALSE, FALSE, nullptr);
    if (!g_fsThread && g_fsEvent)
        g_fsThread =
            CreateThread(nullptr, 0, FileSearchThread, nullptr, 0, nullptr);
    if (g_fsEvent)
        SetEvent(g_fsEvent);
}

static void StopFileSearch() {
    if (g_fsThread) {
        SetEvent(g_fsEvent);
        WaitForSingleObject(g_fsThread, INFINITE);
        CloseHandle(g_fsThread);
        g_fsThread = nullptr;
    }
    if (g_fsEvent) {
        CloseHandle(g_fsEvent);
        g_fsEvent = nullptr;
    }
}

// Once is enough; Windows' list only changes with updates.
static void LoadSettingsOnce() {
    if (CurrentSettings())
        return;
    LoadSettingsIndex();
    if (HWND w = g_msgWnd)  // the user may be searching already
        PostMessageW(w, WM_CSM_MOREFOUND, 0, 0);
}

// If this is asked for while the data is being read, for example because a
// setting was changed, it is read once more.
static void RequestRefresh(bool opening = false) {
    if (!opening)
        g_refreshAgain = true;
    if (g_refreshing.exchange(true))
        return;
    // the user's own apps are known right away, so their icons do not have to
    // wait
    for (auto& e : LoadPinned())
        GetIcon(e.parsing, (int)std::lround(AppIconSize() * g_scale));
    PostWork([opening] {
        g_refreshAgain = false;
        BuildData(opening);
        g_refreshing = false;
        if (g_refreshAgain)
            RequestRefresh();
        if (auto d = CurrentData())
            PreloadIcons(d);
    });
}

// ============================================================================
// Graphics
// ============================================================================
[[clang::no_destroy]] static CP<ID2D1Factory> g_d2d;
[[clang::no_destroy]] static CP<IDWriteFactory> g_dw;
[[clang::no_destroy]] static CP<IDWriteTextFormat> g_fmtText, g_fmtTextBig,
    g_fmtTextCenter, g_fmtTextCenterBig, g_fmtHeader, g_fmtGlyph16,
    g_fmtGlyph10, g_fmtGlyph14;
static std::wstring g_glyphFont = L"Segoe Fluent Icons";

static CP<IDWriteTextFormat> MakeFormat(const wchar_t* family,
                                        float size,
                                        DWRITE_FONT_WEIGHT weight,
                                        DWRITE_TEXT_ALIGNMENT align,
                                        bool trim) {
    CP<IDWriteTextFormat> f;
    if (FAILED(g_dw->CreateTextFormat(
            family, nullptr, weight, DWRITE_FONT_STYLE_NORMAL,
            DWRITE_FONT_STRETCH_NORMAL, size, L"", f.put())))
        return f;
    f->SetTextAlignment(align);
    f->SetParagraphAlignment(DWRITE_PARAGRAPH_ALIGNMENT_CENTER);
    f->SetWordWrapping(DWRITE_WORD_WRAPPING_NO_WRAP);
    if (trim) {
        DWRITE_TRIMMING t{DWRITE_TRIMMING_GRANULARITY_CHARACTER, 0, 0};
        CP<IDWriteInlineObject> sign;
        if (SUCCEEDED(g_dw->CreateEllipsisTrimmingSign(f.get(), sign.put())))
            f->SetTrimming(&t, sign.get());
    }
    return f;
}

static bool InitGraphics() {
    if (FAILED(D2D1CreateFactory(D2D1_FACTORY_TYPE_SINGLE_THREADED,
                                 __uuidof(ID2D1Factory), nullptr,
                                 (void**)g_d2d.put())))
        return false;
    if (FAILED(DWriteCreateFactory(DWRITE_FACTORY_TYPE_SHARED,
                                   __uuidof(IDWriteFactory),
                                   (IUnknown**)g_dw.put())))
        return false;
    CP<IDWriteFontCollection> fc;
    g_dw->GetSystemFontCollection(fc.put(), FALSE);
    UINT32 idx;
    BOOL exists = FALSE;
    if (fc)
        fc->FindFamilyName(L"Segoe Fluent Icons", &idx, &exists);
    if (!exists)
        g_glyphFont = L"Segoe MDL2 Assets";
    g_fmtText = MakeFormat(L"Segoe UI", 12.0f, DWRITE_FONT_WEIGHT_NORMAL,
                           DWRITE_TEXT_ALIGNMENT_LEADING, true);
    g_fmtTextBig = MakeFormat(L"Segoe UI", 13.0f, DWRITE_FONT_WEIGHT_NORMAL,
                              DWRITE_TEXT_ALIGNMENT_LEADING, true);
    g_fmtTextCenter = MakeFormat(L"Segoe UI", 12.0f, DWRITE_FONT_WEIGHT_NORMAL,
                                 DWRITE_TEXT_ALIGNMENT_CENTER, true);
    g_fmtTextCenterBig =
        MakeFormat(L"Segoe UI", 13.0f, DWRITE_FONT_WEIGHT_NORMAL,
                   DWRITE_TEXT_ALIGNMENT_CENTER, true);
    g_fmtHeader = MakeFormat(L"Segoe UI", 12.0f, DWRITE_FONT_WEIGHT_SEMI_BOLD,
                             DWRITE_TEXT_ALIGNMENT_LEADING, true);
    g_fmtGlyph16 =
        MakeFormat(g_glyphFont.c_str(), 16.0f, DWRITE_FONT_WEIGHT_NORMAL,
                   DWRITE_TEXT_ALIGNMENT_CENTER, false);
    g_fmtGlyph14 =
        MakeFormat(g_glyphFont.c_str(), 14.0f, DWRITE_FONT_WEIGHT_NORMAL,
                   DWRITE_TEXT_ALIGNMENT_CENTER, false);
    g_fmtGlyph10 =
        MakeFormat(g_glyphFont.c_str(), 10.0f, DWRITE_FONT_WEIGHT_NORMAL,
                   DWRITE_TEXT_ALIGNMENT_CENTER, false);
    return g_fmtText && g_fmtTextBig && g_fmtTextCenter && g_fmtTextCenterBig &&
           g_fmtHeader && g_fmtGlyph16 && g_fmtGlyph14 && g_fmtGlyph10;
}

static float TextWidth(const std::wstring& s, IDWriteTextFormat* f) {
    if (s.empty())
        return 0;
    CP<IDWriteTextLayout> l;
    if (FAILED(g_dw->CreateTextLayout(s.c_str(), (UINT32)s.size(), f, 4000.0f,
                                      50.0f, l.put())))
        return 0;
    DWRITE_TEXT_METRICS m;
    l->GetMetrics(&m);
    return m.widthIncludingTrailingWhitespace;
}

struct Theme {
    D2D1_COLOR_F bg, text, textDim, hover, sep, glyph, glyphDim, scroll,
        popupBg;
};
static Theme T;
static bool g_dark = true;

static uint32_t g_tint = 0x2C2C2C;  // background color actually used

static void LoadTheme() {
    DWORD v = 0, sz = sizeof(v);
    bool sysDark = !(RegGetValueW(HKEY_CURRENT_USER,
                                  L"Software\\Microsoft\\Windows\\CurrentVersio"
                                  L"n\\Themes\\Personalize",
                                  L"SystemUsesLightTheme", RRF_RT_REG_DWORD,
                                  nullptr, &v, &sz) == ERROR_SUCCESS &&
                     v == 1);
    if (g_set.color != kAutoColor) {
        g_tint = g_set.color;
        float lum =
            (0.2126f * ((g_tint >> 16) & 255) +
             0.7152f * ((g_tint >> 8) & 255) + 0.0722f * (g_tint & 255)) /
            255.0f;
        g_dark = lum < 0.55f;  // also for clear glass: ShadeFor adds as much of
                               // the color as the text needs
    } else {
        g_dark = sysDark;
        g_tint = g_dark ? 0x2C2C2C : 0xEEEEEE;
        if (g_set.backdrop == BD_AERO)
            g_tint =
                g_dark ? 0x1D3550 : 0xC4DBF2;  // the blue glass of Windows 7
    }
    if (g_dark) {
        T.bg = Col(0x262626);
        T.text = Col(0xFFFFFF);
        T.textDim = Col(0xFFFFFF, 0.62f);
        T.hover = Col(0xFFFFFF, 0.115f);
        T.sep = Col(0xFFFFFF, 0.075f);
        T.glyph = Col(0xFFFFFF);
        T.glyphDim = Col(0xFFFFFF, 0.78f);
        T.scroll = Col(0xFFFFFF, 0.5f);
        T.popupBg = Col(0x2C2C2C);
    } else {
        T.bg = Col(0xF3F3F3);
        T.text = Col(0x000000);
        T.textDim = Col(0x000000, 0.6f);
        T.hover = Col(0x000000, 0.065f);
        T.sep = Col(0x000000, 0.09f);
        T.glyph = Col(0x1A1A1A);
        T.glyphDim = Col(0x000000, 0.7f);
        T.scroll = Col(0x000000, 0.4f);
        T.popupBg = Col(0xF9F9F9);
    }
}

// One render surface per window.
// Draws with Direct2D into a 32-bit DIB and copies it into the window. The
// alpha channel is kept, so the DWM backdrop (acrylic) shows through where we
// want it.
struct Surface {
    HWND hwnd = nullptr;
    RECT place{};           // where the window belongs (see PlaceMenu)
    HDC paintDC = nullptr;  // set by WM_PAINT
    CP<ID2D1DCRenderTarget> rt;
    CP<ID2D1SolidColorBrush> br;
    // The icon goes along, as another one can get the address of one that is
    // gone.
    struct Drawn {
        std::weak_ptr<IconImg> img;
        CP<ID2D1Bitmap> bmp;
    };
    std::unordered_map<const IconImg*, Drawn> bmps;
    UINT w = 0, h = 0;
    float dpi = 96;
    HDC mem = nullptr;
    HBITMAP dib = nullptr;
    HGDIOBJ oldBmp = nullptr;
    void* bits = nullptr;
    IconPtr glass;  // liquid glass: the finished background, and for which
                    // place it was made
    RECT glassRc{};
    float shade =
        0;  // the least tint that keeps the text readable (see ShadeFor)

    void Forget(IconPtr& img) {
        if (img)
            bmps.erase(img.get());
        img.reset();
    }

    void FreeDib() {
        if (mem) {
            SelectObject(mem, oldBmp);
            DeleteDC(mem);
            mem = nullptr;
        }
        if (dib) {
            DeleteObject(dib);
            dib = nullptr;
        }
    }

    bool Begin() {
        RECT rc;
        GetClientRect(hwnd, &rc);
        UINT cw = std::max<LONG>(1, rc.right),
             ch = std::max<LONG>(1, rc.bottom);
        float d = 96.0f * g_scale;
        if (!mem || cw != w || ch != h) {
            FreeDib();
            HDC screen = GetDC(nullptr);
            mem = CreateCompatibleDC(screen);
            BITMAPINFO bi{};
            bi.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
            bi.bmiHeader.biWidth = (LONG)cw;
            bi.bmiHeader.biHeight = -(LONG)ch;
            bi.bmiHeader.biPlanes = 1;
            bi.bmiHeader.biBitCount = 32;
            dib = CreateDIBSection(screen, &bi, DIB_RGB_COLORS, &bits, nullptr,
                                   0);
            ReleaseDC(nullptr, screen);
            if (!dib) {
                FreeDib();
                return false;
            }
            oldBmp = SelectObject(mem, dib);
            w = cw;
            h = ch;
        }
        if (!rt || d != dpi) {
            rt.reset();
            br.reset();
            bmps.clear();
            // Drawn by the CPU: the menu is small, and the result has to end up
            // in a bitmap anyway; going through the graphics card would load
            // its driver and copy every frame back from it.
            auto props = D2D1::RenderTargetProperties(
                D2D1_RENDER_TARGET_TYPE_SOFTWARE,
                D2D1::PixelFormat(DXGI_FORMAT_B8G8R8A8_UNORM,
                                  D2D1_ALPHA_MODE_PREMULTIPLIED),
                d, d);
            HRESULT hr = g_d2d->CreateDCRenderTarget(&props, rt.put());
            if (FAILED(hr)) {
                Wh_Log(L"CreateDCRenderTarget failed 0x%08X", (unsigned)hr);
                return false;
            }
            if (FAILED(rt->CreateSolidColorBrush(D2D1::ColorF(1, 1, 1, 1),
                                                 br.put()))) {
                rt.reset();
                return false;
            }
            rt->SetTextAntialiasMode(D2D1_TEXT_ANTIALIAS_MODE_GRAYSCALE);
            dpi = d;
        }
        RECT r = {0, 0, (LONG)w, (LONG)h};
        if (FAILED(rt->BindDC(mem, &r)))
            return false;
        rt->BeginDraw();
        rt->SetTransform(D2D1::Matrix3x2F::Identity());
        return true;
    }
    void End() {
        HRESULT hr = rt->EndDraw();
        if (FAILED(hr))
            Wh_Log(L"EndDraw failed 0x%08X", (unsigned)hr);
        if (hr == (HRESULT)D2DERR_RECREATE_TARGET) {
            rt.reset();
            br.reset();
            bmps.clear();
            return;
        }
        HDC dc = paintDC ? paintDC : GetDC(hwnd);
        BitBlt(dc, 0, 0, (int)w, (int)h, mem, 0, 0, SRCCOPY);
        if (!paintDC)
            ReleaseDC(hwnd, dc);
    }
    void Release() {
        decltype(bmps)().swap(bmps);  // clear() would keep some of the memory
        br.reset();
        rt.reset();
        FreeDib();
    }
    void Fill(float x0,
              float y0,
              float x1,
              float y1,
              D2D1_COLOR_F c,
              float r = 0) {
        br->SetColor(c);
        if (r > 0)
            rt->FillRoundedRectangle(
                D2D1::RoundedRect(D2D1::RectF(x0, y0, x1, y1), r, r), br.get());
        else
            rt->FillRectangle(D2D1::RectF(x0, y0, x1, y1), br.get());
    }
    void Stroke(float x0,
                float y0,
                float x1,
                float y1,
                D2D1_COLOR_F c,
                float r,
                float wdt = 1.0f) {
        br->SetColor(c);
        rt->DrawRoundedRectangle(
            D2D1::RoundedRect(D2D1::RectF(x0, y0, x1, y1), r, r), br.get(),
            wdt);
    }
    // Lines that fade out at both ends, one physical pixel wide.
    void SoftLine(float x0, float x1, float y, D2D1_COLOR_F c) {
        y = std::round(y * g_scale) / g_scale;
        Fade({x0, 0}, {x1, 0}, D2D1::RectF(x0, y, x1, y + 1.0f / g_scale), c);
    }
    void SoftLineDown(float x, float y0, float y1, D2D1_COLOR_F c) {
        x = std::round(x * g_scale) / g_scale;
        Fade({0, y0}, {0, y1}, D2D1::RectF(x, y0, x + 1.0f / g_scale, y1), c);
    }
    void Fade(D2D1_POINT_2F from,
              D2D1_POINT_2F to,
              D2D1_RECT_F area,
              D2D1_COLOR_F c) {
        D2D1_COLOR_F none = c;
        none.a = 0;
        D2D1_GRADIENT_STOP stops[] = {
            {0, none}, {0.14f, c}, {0.86f, c}, {1, none}};
        CP<ID2D1GradientStopCollection> sc;
        CP<ID2D1LinearGradientBrush> b;
        if (SUCCEEDED(rt->CreateGradientStopCollection(
                stops, 4, D2D1_GAMMA_2_2, D2D1_EXTEND_MODE_CLAMP, sc.put())) &&
            SUCCEEDED(rt->CreateLinearGradientBrush(
                D2D1::LinearGradientBrushProperties(from, to),
                D2D1::BrushProperties(), sc.get(), b.put())))
            rt->FillRectangle(area, b.get());
    }
    void Text(const std::wstring& s,
              IDWriteTextFormat* f,
              float x0,
              float y0,
              float x1,
              float y1,
              D2D1_COLOR_F c) {
        if (s.empty() || x1 <= x0)
            return;
        br->SetColor(c);
        rt->DrawText(s.c_str(), (UINT32)s.size(), f,
                     D2D1::RectF(x0, y0, x1, y1), br.get(),
                     D2D1_DRAW_TEXT_OPTIONS_CLIP);
    }
    void Glyph(wchar_t g,
               IDWriteTextFormat* f,
               float cx,
               float cy,
               D2D1_COLOR_F c) {
        if (g == 0x0001) {  // Control Panel: sliders inside a rounded box
            Stroke(cx - 7.5f, cy - 6.5f, cx + 7.5f, cy + 6.5f, c, 2.0f, 1.0f);
            float px = 1.0f / g_scale;
            br->SetColor(c);
            rt->FillRectangle(
                D2D1::RectF(cx - 4.5f, cy - 2.5f, cx + 4.5f, cy - 2.5f + px),
                br.get());
            rt->FillRectangle(
                D2D1::RectF(cx - 4.5f, cy + 2.5f, cx + 4.5f, cy + 2.5f + px),
                br.get());
            rt->FillEllipse(
                D2D1::Ellipse(D2D1::Point2F(cx - 1.5f, cy - 2.5f + px / 2),
                              1.6f, 1.6f),
                br.get());
            rt->FillEllipse(
                D2D1::Ellipse(D2D1::Point2F(cx + 2.0f, cy + 2.5f + px / 2),
                              1.6f, 1.6f),
                br.get());
            return;
        }
        wchar_t s[2] = {g, 0};
        br->SetColor(c);
        rt->DrawText(s, 1, f, D2D1::RectF(cx - 12, cy - 12, cx + 12, cy + 12),
                     br.get());
    }
    ID2D1Bitmap* Cached(const IconPtr& img) {
        if (!img || img->px.empty())
            return nullptr;
        auto it = bmps.find(img.get());
        if (it == bmps.end() || it->second.img.lock() != img) {
            if (bmps.size() >= 400)  // several times what one picture needs
                bmps.clear();
            CP<ID2D1Bitmap> nb;
            auto props = D2D1::BitmapProperties(D2D1::PixelFormat(
                DXGI_FORMAT_B8G8R8A8_UNORM, D2D1_ALPHA_MODE_PREMULTIPLIED));
            if (FAILED(rt->CreateBitmap(D2D1::SizeU(img->w, img->h),
                                        img->px.data(), img->w * 4, props,
                                        nb.put())))
                return nullptr;
            it = bmps.insert_or_assign(img.get(), Drawn{img, std::move(nb)})
                     .first;
        }
        return it->second.bmp.get();
    }
    void Bitmap(const IconPtr& img, float x, float y, float wdt, float hgt) {
        if (auto* b = Cached(img))
            rt->DrawBitmap(b, D2D1::RectF(x, y, x + wdt, y + hgt), 1.0f,
                           D2D1_BITMAP_INTERPOLATION_MODE_LINEAR);
    }
    // The picture as a circle.
    void Round(const IconPtr& img, float cx, float cy, float d) {
        CP<ID2D1BitmapBrush> bb;
        if (auto* b = Cached(img))
            rt->CreateBitmapBrush(b, bb.put());
        if (!bb)
            return;
        // the bitmap is 96 dpi, so its size in DIPs equals its pixel size
        bb->SetTransform(D2D1::Matrix3x2F::Scale(d / img->w, d / img->h) *
                         D2D1::Matrix3x2F::Translation(cx - d / 2, cy - d / 2));
        bb->SetInterpolationMode(D2D1_BITMAP_INTERPOLATION_MODE_LINEAR);
        rt->FillEllipse(D2D1::Ellipse(D2D1::Point2F(cx, cy), d / 2, d / 2),
                        bb.get());
    }
    void Icon(const IconPtr& img, float x, float y, float size) {
        // snap to physical pixels
        Bitmap(img, std::round(x * g_scale) / g_scale,
               std::round(y * g_scale) / g_scale, size, size);
    }
};

// The main window with everything in it, the menus opening from it, and the
// names shown next to a column of symbols. The design "split" is made of
// several panes: each is a window of its own that only shows the background,
// and the main window lies transparent above them.
static const int kPanes = 4;
[[clang::no_destroy]] static Surface g_sMain, g_sPopup, g_sTip, g_sPane[kPanes];

// The menu is on its way from behind the taskbar (see StartSlide).
static struct {
    bool on = false;
    std::chrono::steady_clock::time_point start;
    int edge = 0;  // of the taskbar
    int frames = 0;
} g_slide;

// Applies Windows 11 window styling (rounded corners, border) and the
// background effect. The DWM "system backdrop" only works for windows with a
// title bar, so the blur comes from the accent policy (the same mechanism the
// taskbar uses), which also takes a tint color with opacity.
struct AccentPolicy {
    int state;
    int flags;
    DWORD gradient;  // AABBGGRR
    int animation;
};
struct WinCompAttrData {
    int attrib;
    void* data;
    SIZE_T size;
};
using SetWindowCompositionAttribute_t = BOOL(WINAPI*)(HWND, WinCompAttrData*);

static bool g_effectOk = false;

static bool SetAccent(HWND h, int state, DWORD abgr) {
    static auto fn = (SetWindowCompositionAttribute_t)GetProcAddress(
        GetModuleHandleW(L"user32.dll"), "SetWindowCompositionAttribute");
    if (!fn)
        return false;
    AccentPolicy ap = {state, state == 4 ? 2 : 0, abgr, 0};
    WinCompAttrData d = {19 /* WCA_ACCENT_POLICY */, &ap, sizeof(ap)};
    return fn(h, &d) != FALSE;
}

static DWORD TintABGR(float opacity01) {
    uint32_t a = (uint32_t)std::lround(std::clamp(opacity01, 0.0f, 1.0f) * 255);
    return (a << 24) | ((g_tint & 0xFF) << 16) | (g_tint & 0xFF00) |
           ((g_tint >> 16) & 0xFF);
}

// How much of the tint covers the background. Glass stays glass even at 100 %,
// and keeps a little tint at 0 %, because the text has to stay readable without
// a strong blur.
static float TintAmount() {
    float a = g_set.opacity / 100.0f;
    if (g_set.backdrop == BD_LIQUID)
        return 0.28f + 0.42f * a;
    if (g_set.backdrop == BD_AERO)
        return (g_dark ? 0.22f : 0.40f) + 0.48f * a;
    // light mode: with less white, the blur of a dark or colorful picture looks
    // grey and dirty
    if (g_set.backdrop == BD_BLUR && !g_dark && g_set.color == kAutoColor)
        return 0.70f + 0.30f * a;
    return a;
}

enum WinKind { WK_MAIN, WK_PANE, WK_POPUP };

static void StyleWindow(HWND h, WinKind kind) {
    bool overlay =
        kind == WK_MAIN &&
        g_set.design == DS_SPLIT;  // the panes below it have the effect
    BOOL dark = g_dark;
    DwmSetWindowAttribute(h, kDWMWA_USE_IMMERSIVE_DARK_MODE, &dark,
                          sizeof(dark));
    int corner = overlay ? 1 /* DWMWCP_DONOTROUND */ : 2 /* DWMWCP_ROUND */;
    DwmSetWindowAttribute(h, kDWMWA_WINDOW_CORNER_PREFERENCE, &corner,
                          sizeof(corner));
    int none = 1;  // DWMSBT_NONE
    DwmSetWindowAttribute(h, kDWMWA_SYSTEMBACKDROP_TYPE, &none, sizeof(none));
    bool ownEdge = overlay || g_set.backdrop == BD_LIQUID ||
                   g_set.backdrop == BD_AERO ||  // drawn by us
                   (kind != WK_POPUP && (g_set.effects & FX_EDGE));
    COLORREF border =
        ownEdge ? 0xFFFFFFFE /* none */ : 0xFFFFFFFF /* default */;
    DwmSetWindowAttribute(h, kDWMWA_BORDER_COLOR, &border, sizeof(border));
    // "Blur" behind an empty region: DWM then respects our transparency,
    // without any effect.
    HRGN empty = CreateRectRgn(0, 0, -1, -1);
    DWM_BLURBEHIND bb = {DWM_BB_ENABLE | DWM_BB_BLURREGION,
                         overlay || g_set.backdrop == BD_CLEAR, empty, FALSE};
    HRESULT clear = DwmEnableBlurBehindWindow(h, &bb);
    DeleteObject(empty);
    // the shadow comes with the window class; it has to follow the panes, not
    // the whole rectangle
    if (kind == WK_MAIN)
        SetClassLongPtrW(h, GCL_STYLE, overlay ? 0 : CS_DROPSHADOW);
    if (overlay || g_set.backdrop == BD_SOLID || g_set.backdrop == BD_CLEAR ||
        (g_set.backdrop == BD_LIQUID && kind != WK_POPUP)) {
        // no effect by DWM; liquid glass draws what is behind it itself (see
        // BuildGlass)
        MARGINS m = {0, 0, 0, 0};
        DwmExtendFrameIntoClientArea(h, &m);
        SetAccent(h, 0 /* ACCENT_DISABLED */, 0);
        if (overlay)
            return;
        if (g_set.backdrop == BD_SOLID)
            g_effectOk = false;
        if (g_set.backdrop == BD_CLEAR)
            g_effectOk = SUCCEEDED(clear);
        return;
    }
    MARGINS m = {-1, -1, -1, -1};
    DwmExtendFrameIntoClientArea(h, &m);
    if (g_set.backdrop == BD_ACRYLIC)  // acrylic takes the tint itself (minimum
                                       // alpha 1, 0 misbehaves)
        g_effectOk =
            SetAccent(h, 4 /* ACCENT_ENABLE_ACRYLICBLURBEHIND */,
                      TintABGR(std::max(1.0f / 255, g_set.opacity / 100.0f)));
    else
        g_effectOk = SetAccent(h, 3 /* ACCENT_ENABLE_BLURBEHIND */, 0);
}

// Background fill for the content layer: transparent over acrylic, the tint
// over the other effects, opaque when solid (or when the effect is
// unavailable).
static D2D1_COLOR_F ContentBackground(const Surface& s) {
    if (g_set.backdrop == BD_SOLID || !g_effectOk)
        return Col(g_tint);
    float a = std::max(TintAmount(), s.shade);
    if (g_set.backdrop == BD_ACRYLIC) {  // has the tint already; only what is
                                         // missing comes on top
        float has = std::max(1.0f / 255, TintAmount());
        a = a > has ? 1 - (1 - a) / (1 - has) : 0;
    }
    return Col(
        g_tint,
        a);  // not premultiplied: Direct2D does that itself, in Clear as well
}

// ---------------------------------------------------------------------------
// Liquid glass: DWM can blur what is behind a window, but not bend it. So the
// menu takes a picture of that part of the screen just before it opens, and
// draws it as seen through a pane with rounded, polished edges. The picture
// stays in memory only while the menu is open. It is not updated: a menu is
// open for seconds, and a live picture would have to hide the menu from every
// screenshot.
// ---------------------------------------------------------------------------
struct Shot {
    std::vector<uint32_t> px;
    int x = 0, y = 0, w = 0, h = 0;  // screen position
};
static Shot g_shot;

static void DropGlass() {
    g_shot = {};
    g_sMain.Forget(g_sMain.glass);
    for (auto& p : g_sPane)
        p.Forget(p.glass);
}

static const float kGlassBand = 26,
                   kGlassBend =
                       18;  // width of the round edge, how far it bends

static Shot GrabScreen(int x, int top, int w, int h) {
    Shot shot;
    if (w <= 0 || h <= 0)
        return shot;
    HDC screen = GetDC(nullptr), mem = CreateCompatibleDC(screen);
    BITMAPINFO bi{};
    bi.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
    bi.bmiHeader.biWidth = w;
    bi.bmiHeader.biHeight = -h;
    bi.bmiHeader.biPlanes = 1;
    bi.bmiHeader.biBitCount = 32;
    void* bits = nullptr;
    if (HBITMAP dib =
            CreateDIBSection(screen, &bi, DIB_RGB_COLORS, &bits, nullptr, 0)) {
        HGDIOBJ old = SelectObject(mem, dib);
        if (BitBlt(mem, 0, 0, w, h, screen, x, top, SRCCOPY)) {
            GdiFlush();
            shot.px.assign((uint32_t*)bits, (uint32_t*)bits + (size_t)w * h);
            shot.x = x;
            shot.y = top;
            shot.w = w;
            shot.h = h;
        }
        SelectObject(mem, old);
        DeleteObject(dib);
    }
    DeleteDC(mem);
    ReleaseDC(nullptr, screen);
    return shot;
}

// rc: the menu; top, bottom: how far it may grow while it is open; screen: its
// monitor
static void CaptureBehind(const RECT& rc,
                          int top,
                          int bottom,
                          const RECT& screenRc) {
    DropGlass();
    int margin =
        (int)std::ceil((kGlassBend + 2) *
                       g_scale);  // the edge shows what lies beside the menu
    int x = std::max(rc.left - margin, screenRc.left);
    top = std::max(top - margin, (int)screenRc.top);
    g_shot = GrabScreen(x, top, std::min(rc.right + margin, screenRc.right) - x,
                        std::min(bottom + margin, (int)screenRc.bottom) - top);
}

// Clear glass is beautiful until a white page lies behind the white text. This
// looks at what a window is about to cover and says how much tint it needs at
// least: none over a dark desktop, about two thirds over white. With black text
// it is the other way round.
static float ShadeFor(const RECT& rc) {
    if (g_set.backdrop == BD_SOLID)
        return 0;
    auto t0 = std::chrono::steady_clock::now();
    Shot shot =
        GrabScreen(rc.left, rc.top, rc.right - rc.left, rc.bottom - rc.top);
    auto light = [](uint32_t c) {
        return (0.2126f * ((c >> 16) & 255) + 0.7152f * ((c >> 8) & 255) +
                0.0722f * (c & 255)) /
               255;
    };
    // The average of small squares, because that is what the blur leaves of it;
    // then the quarter of them that is worst for the text.
    std::vector<float> bad;
    const float dim = g_set.backdrop == BD_BLUR || g_set.backdrop == BD_AERO
                          ? 0.85f
                          : 1;  // Windows' blur is darker
    const int step = std::max(8, (int)std::lround(16 * g_scale));
    for (int y = 0; y < shot.h; y += step)
        for (int x = 0; x < shot.w; x += step) {
            float sum = 0;
            int n = 0;
            for (int v = y; v < std::min(y + step, shot.h); v += 2)
                for (int u = x; u < std::min(x + step, shot.w); u += 2, n++)
                    sum += light(shot.px[(size_t)v * shot.w + u]);
            bad.push_back(g_dark ? sum / n : 1 - dim * sum / n);
        }
    if (bad.empty())
        return 0;
    std::sort(bad.begin(), bad.end(), std::greater<>());
    float worst = 0;
    const size_t quarter = (bad.size() + 3) / 4;
    for (size_t i = 0; i < quarter; i++)
        worst += bad[i] / quarter;
    const float tint = g_dark ? light(g_tint) : 1 - light(g_tint),
                limit = std::max(0.46f, tint + 0.08f);
    float shade = worst > limit ? (worst - limit) / (worst - tint) : 0;
    Wh_Log(L"Behind the window: %.2f, shade %.2f, %.1f ms", worst, shade,
           std::chrono::duration<float, std::milli>(
               std::chrono::steady_clock::now() - t0)
               .count());
    return shade;
}

// Runs fn(first, last) for all rows on up to four processor cores and waits for
// the end.
template <class F>
static void ForRows(int rows, F fn) {
    int n = std::clamp((int)std::thread::hardware_concurrency(), 1, 4);
    std::vector<std::thread> threads;
    for (int i = 1; i < n; i++)
        threads.emplace_back(fn, rows * i / n, rows * (i + 1) / n);
    fn(0, rows / n);
    for (auto& t : threads)
        t.join();
}

// One direction of a box blur; writes the result transposed, so two calls do
// both.
static void BlurTransposed(const std::vector<uint32_t>& in,
                           std::vector<uint32_t>& out,
                           int w,
                           int h,
                           int r) {
    int n = 2 * r + 1;
    ForRows(h, [&](int first, int last) {
        for (int y = first; y < last; y++) {
            const uint32_t* p = &in[(size_t)y * w];
            int sum[3] = {n / 2, n / 2, n / 2};
            auto at = [&](int x) { return p[std::clamp(x, 0, w - 1)]; };
            auto add = [&](uint32_t c, int f) {
                sum[0] += f * (int)(c & 255);
                sum[1] += f * (int)((c >> 8) & 255);
                sum[2] += f * (int)((c >> 16) & 255);
            };
            for (int x = -r; x <= r; x++)
                add(at(x), 1);
            for (int x = 0; x < w; x++) {
                out[(size_t)x * h + y] =
                    0xFF000000u | (uint32_t)(sum[2] / n) << 16 |
                    (uint32_t)(sum[1] / n) << 8 | (uint32_t)(sum[0] / n);
                add(at(x + r + 1), 1);
                add(at(x - r), -1);
            }
        }
    });
}

static void Blur(std::vector<uint32_t>& px, int w, int h, int r, int passes) {
    std::vector<uint32_t> tmp(px.size());
    for (int i = 0; i < passes && r > 0; i++) {
        BlurTransposed(px, tmp, w, h, r);
        BlurTransposed(tmp, px, h, w, r);
    }
}

// Distance to the edge of a rounded rectangle (positive inside) and the
// direction outwards.
static float EdgeDistance(float x,
                          float y,
                          float w,
                          float h,
                          float r,
                          float& nx,
                          float& ny) {
    float px = x - w / 2, py = y - h / 2;
    float qx = std::fabs(px) - (w / 2 - r), qy = std::fabs(py) - (h / 2 - r);
    float sx = px < 0 ? -1.0f : 1.0f, sy = py < 0 ? -1.0f : 1.0f;
    if (qx > 0 && qy > 0) {
        float len = std::sqrt(qx * qx + qy * qy);
        nx = sx * qx / len;
        ny = sy * qy / len;
        return r - len;
    }
    nx = qx > qy ? sx : 0;
    ny = qx > qy ? 0 : sy;
    return r - std::max(qx, qy);
}

static IconPtr BuildGlass(const RECT& rc) {
    int w = rc.right - rc.left, h = rc.bottom - rc.top;
    if (g_shot.px.empty() || w <= 0 || h <= 0)
        return nullptr;
    ULONGLONG t0 = GetTickCount64();
    // the part behind the menu and a margin around it, edges repeated where the
    // picture ends
    const int m = (int)std::ceil((kGlassBend + 2) * g_scale), W = w + 2 * m,
              H = h + 2 * m;
    std::vector<uint32_t> clear((size_t)W * H);
    for (int y = 0; y < H; y++) {
        int sy = std::clamp((int)rc.top - m + y - g_shot.y, 0, g_shot.h - 1);
        for (int x = 0; x < W; x++)
            clear[(size_t)y * W + x] =
                g_shot.px[(size_t)sy * g_shot.w +
                          std::clamp((int)rc.left - m + x - g_shot.x, 0,
                                     g_shot.w - 1)];
    }
    auto soft = clear;
    Blur(clear, W, H, std::max(1, (int)std::lround(2 * g_scale)),
         2);  // the edge is clearer ...
    Blur(soft, W, H, (int)std::lround(5 * g_scale),
         3);  // ... than what is behind the text

    auto img = std::make_shared<IconImg>();
    img->w = w;
    img->h = h;
    img->px.resize((size_t)w * h);
    const float band = kGlassBand * g_scale, bend = kGlassBend * g_scale,
                tint = TintAmount();
    const float tc[3] = {(float)(g_tint & 255), (float)((g_tint >> 8) & 255),
                         (float)((g_tint >> 16) & 255)};
    const float light = g_dark ? 1.0f : 1.25f;
    // color between four pixels, so the bent edge has no steps
    auto sample = [&](const std::vector<uint32_t>& px, float x, float y,
                      float* c) {
        x = std::clamp(x + m - 0.5f, 0.0f, W - 1.01f);
        y = std::clamp(y + m - 0.5f, 0.0f, H - 1.01f);
        int ix = (int)x, iy = (int)y;
        float u = x - ix, v = y - iy;
        const uint32_t* p = &px[(size_t)iy * W + ix];
        for (int k = 0; k < 3; k++) {
            auto ch = [&](uint32_t q) { return (float)((q >> (8 * k)) & 255); };
            c[k] = (ch(p[0]) * (1 - u) + ch(p[1]) * u) * (1 - v) +
                   (ch(p[W]) * (1 - u) + ch(p[W + 1]) * u) * v;
        }
    };
    ForRows(h, [&](int first, int last) {
        for (int y = first; y < last; y++) {
            for (int x = 0; x < w; x++) {
                float c[3], add = 0;
                if (std::min({x, y, w - 1 - x, h - 1 - y}) < (int)band + 1) {
                    float fx = x + 0.5f, fy = y + 0.5f;
                    // Each direction bends on its own, which also gives round
                    // corners without a seam.
                    float ux = std::max(0.0f, 1 - std::min(fx, w - fx) / band),
                          uy = std::max(0.0f, 1 - std::min(fy, h - fy) / band);
                    float sx = fx + (fx < w / 2.0f ? -1 : 1) * bend * ux * ux,
                          sy = fy + (fy < h / 2.0f ? -1 : 1) * bend * uy * uy;
                    float u = std::min(1.0f, std::sqrt(ux * ux + uy * uy)),
                          mix = u * u * (3 - 2 * u);
                    float a[3], b[3];
                    sample(soft, sx, sy, a);
                    sample(clear, sx, sy, b);
                    for (int k = 0; k < 3; k++)
                        c[k] = a[k] * (1 - mix) + b[k] * mix;
                    // a fine line of light, brightest at the upper left and
                    // lower right
                    float nx, ny,
                        d = EdgeDistance(fx, fy, (float)w, (float)h,
                                         8 * g_scale, nx, ny) /
                            g_scale;
                    float dot = nx * 0.6f + ny * 0.8f,
                          glow = std::clamp(1 - d / 9, 0.0f, 1.0f);
                    add = light * (std::clamp(1.5f - d, 0.0f, 1.0f) *
                                       (30 + 105 * dot * dot) +
                                   14 * glow * glow);
                } else {
                    uint32_t q = soft[(size_t)(y + m) * W + x + m];
                    for (int k = 0; k < 3; k++)
                        c[k] = (float)((q >> (8 * k)) & 255);
                }
                // Text stays readable on any background: under white text the
                // bright parts get darker, under black text the dark parts
                // lighter. The same everywhere, or the edge looks lit.
                float lum = 0.0722f * c[0] + 0.7152f * c[1] + 0.2126f * c[2];
                float keep = 1 - 0.42f * (g_dark ? lum : 255 - lum) / 255;
                uint32_t out = 0xFF000000u;
                for (int k = 0; k < 3; k++) {
                    float v =
                        lum +
                        (c[k] - lum) * 1.35f;  // glass makes colors look richer
                    v = g_dark ? v * keep : 255 - (255 - v) * keep;
                    v = v * (1 - tint) + tc[k] * tint + add;
                    out |= (uint32_t)std::clamp(v, 0.0f, 255.0f) << (8 * k);
                }
                img->px[(size_t)y * w + x] = out;
            }
        }
    });
    Wh_Log(L"Glass drawn (%dx%d) in %d ms", w, h, (int)(GetTickCount64() - t0));
    return img;
}

// The background of the main window or of a pane, beneath everything else.
static void PaintBackground(Surface& s) {
    if (&s == &g_sMain && g_set.design == DS_SPLIT) {
        s.rt->Clear(D2D1::ColorF(0, 0, 0, 0));
        return;
    }
    s.rt->Clear(ContentBackground(s));
    RECT rc = s.place;
    if (!g_slide.on)
        GetWindowRect(s.hwnd, &rc);
    float w = (rc.right - rc.left) / g_scale,
          h = (rc.bottom - rc.top) / g_scale;
    if (g_set.backdrop == BD_LIQUID) {
        if (!s.glass || !EqualRect(&rc, &s.glassRc)) {
            s.Forget(s.glass);
            s.glass = BuildGlass(rc);
            s.glassRc = rc;
        }
        s.rt->Clear(Col(g_tint));  // opaque, should there be no picture
        if (s.glass)
            s.Bitmap(s.glass, 0, 0, w, h);
    } else if (g_set.backdrop == BD_AERO) {
        // the reflections of the Windows 7 glass: a bright upper half, slanted
        // streaks, a light inner edge
        auto gradient = [&](std::initializer_list<D2D1_GRADIENT_STOP> stops,
                            D2D1_POINT_2F a, D2D1_POINT_2F b) {
            CP<ID2D1GradientStopCollection> sc;
            CP<ID2D1LinearGradientBrush> gb;
            if (FAILED(s.rt->CreateGradientStopCollection(
                    stops.begin(), (UINT32)stops.size(), D2D1_GAMMA_2_2,
                    D2D1_EXTEND_MODE_CLAMP, sc.put())))
                return;
            if (FAILED(s.rt->CreateLinearGradientBrush(
                    D2D1::LinearGradientBrushProperties(a, b),
                    D2D1::BrushProperties(), sc.get(), gb.put())))
                return;
            s.rt->FillRectangle(D2D1::RectF(0, 0, w, h), gb.get());
        };
        float k = g_dark ? 1.0f : 1.8f;
        gradient({{0, Col(0xFFFFFF, 0.20f * k)},
                  {0.10f, Col(0xFFFFFF, 0.07f * k)},
                  {0.45f, Col(0xFFFFFF, 0.02f * k)},
                  {1, Col(0xFFFFFF, 0)}},
                 {0, 0}, {0, h});
        gradient({{0.00f, Col(0xFFFFFF, 0)},
                  {0.12f, Col(0xFFFFFF, 0)},
                  {0.20f, Col(0xFFFFFF, 0.09f * k)},
                  {0.30f, Col(0xFFFFFF, 0.05f * k)},
                  {0.31f, Col(0xFFFFFF, 0)},
                  {0.46f, Col(0xFFFFFF, 0)},
                  {0.50f, Col(0xFFFFFF, 0.07f * k)},
                  {0.62f, Col(0xFFFFFF, 0.02f * k)},
                  {0.63f, Col(0xFFFFFF, 0)},
                  {1, Col(0xFFFFFF, 0)}},
                 {0, h * 0.15f}, {w, h * 0.85f});
        float px = 1 / g_scale;
        s.Stroke(px / 2, px / 2, w - px / 2, h - px / 2, Col(0x000000, 0.55f),
                 8, px);
        s.Stroke(px * 1.5f, px * 1.5f, w - px * 1.5f, h - px * 1.5f,
                 Col(0xFFFFFF, 0.38f), 7, px);
    }
}

// ============================================================================
// Actions
// ============================================================================
// Threads that start a program or show the folder dialog. They may take a
// while, and the mod must not be unloaded before they are done.
static std::mutex g_jobMx;
static std::vector<HANDLE> g_jobs;

static bool StartJob(LPTHREAD_START_ROUTINE routine, void* param) {
    HANDLE thread = CreateThread(nullptr, 0, routine, param, 0, nullptr);
    if (!thread)
        return false;
    std::lock_guard<std::mutex> lk(g_jobMx);
    std::erase_if(g_jobs, [](HANDLE h) {
        if (WaitForSingleObject(h, 0) != WAIT_OBJECT_0)
            return false;
        CloseHandle(h);
        return true;
    });
    g_jobs.push_back(thread);
    return true;
}

static BOOL CALLBACK CancelDialog(HWND h, LPARAM) {
    if (IsWindowVisible(h))
        PostMessageW(h, WM_COMMAND, IDCANCEL, 0);
    return TRUE;
}

static void FinishJobs() {
    std::vector<HANDLE> jobs;
    {
        std::lock_guard<std::mutex> lk(g_jobMx);
        jobs.swap(g_jobs);
    }
    for (HANDLE h : jobs) {
        // an open folder dialog gets closed
        while (WaitForSingleObject(h, 100) == WAIT_TIMEOUT)
            EnumThreadWindows(GetThreadId(h), CancelDialog, 0);
        CloseHandle(h);
    }
}

// One message at a time, on a thread of its own, so that Explorer goes on.
static std::atomic<bool> g_messageOpen;

static DWORD WINAPI MessageThread(void* p) {
    std::unique_ptr<std::wstring> text((std::wstring*)p);
    MessageBoxW(nullptr, text->c_str(), L"Clean Start Menu",
                MB_OK | MB_ICONWARNING | MB_SETFOREGROUND | MB_TOPMOST);
    g_messageOpen = false;
    return 0;
}

static void ShowMessage(const std::wstring& text) {
    if (g_messageOpen.exchange(true))
        return;
    auto* p = new std::wstring(text);
    if (!StartJob(MessageThread, p)) {
        delete p;
        g_messageOpen = false;
    }
}

// For changes made by the user: tells them if one could not be saved.
static bool SavedOrTold(bool saved) {
    if (!saved)
        ShowMessage(S->notSaved);
    return saved;
}

struct LaunchJob {
    std::wstring target, verb;
};

// A real WINAPI function: a lambda would not convert to a thread routine on
// 32-bit.
static DWORD WINAPI LaunchThread(void* p) {
    CoInitializeEx(nullptr, COINIT_APARTMENTTHREADED | COINIT_DISABLE_OLE1DDE);
    {
        std::unique_ptr<LaunchJob> j((LaunchJob*)p);
        SHELLEXECUTEINFOW sei{sizeof(sei)};
        sei.fMask = SEE_MASK_FLAG_LOG_USAGE | SEE_MASK_NOASYNC;
        sei.nShow = SW_SHOWNORMAL;
        sei.lpVerb = j->verb.empty() ? nullptr : j->verb.c_str();
        PIDLIST_ABSOLUTE pidl = nullptr;
        std::wstring file = j->target, params;
        if (file.rfind(L"cmd:", 0) ==
            0) {  // a command line: program and arguments
            wchar_t ex[2048];
            DWORD n =
                ExpandEnvironmentStringsW(file.c_str() + 4, ex, ARRAYSIZE(ex));
            std::wstring c = n && n <= ARRAYSIZE(ex) ? ex : file.substr(4);
            if (c.empty())
                c = L" ";
            size_t split = c[0] == L'"' ? c.find(L'"', 1) : c.find(L' ');
            if (c[0] == L'"') {
                file =
                    c.substr(1, split == std::wstring::npos ? std::wstring::npos
                                                            : split - 1);
                if (split != std::wstring::npos)
                    split++;
            } else {
                file = c.substr(0, split);
            }
            size_t a = split == std::wstring::npos
                           ? std::wstring::npos
                           : c.find_first_not_of(L' ', split);
            if (a != std::wstring::npos)
                params = c.substr(a);
        }
        bool usePidl = file.rfind(L"shell:", 0) == 0 &&
                       SUCCEEDED(SHParseDisplayName(file.c_str(), nullptr,
                                                    &pidl, 0, nullptr));
        if (usePidl) {
            sei.fMask |= SEE_MASK_INVOKEIDLIST;
            sei.lpIDList = pidl;
        } else {
            sei.lpFile = file.c_str();
            if (!params.empty())
                sei.lpParameters = params.c_str();
        }
        // no names in the log, they can be private
        if (ShellExecuteExW(&sei))
            Wh_Log(L"Launched");
        else
            Wh_Log(L"ShellExecuteEx failed %u", GetLastError());
        if (pidl)
            CoTaskMemFree(pidl);
    }
    CoUninitialize();
    return 0;
}

static void LaunchAsync(const std::wstring& target,
                        const std::wstring& verb = L"") {
    auto* job = new LaunchJob{target, verb};
    if (!StartJob(LaunchThread, job))
        delete job;
}

enum PowerAction {
    PA_SHUTDOWN = 1,
    PA_RESTART,
    PA_LOGOFF,
    PA_LOCK,
    PA_SWITCH,
    PA_SLEEP,
    PA_HIBERNATE
};

// Explorer may shut down the PC, but this right is off until it is needed. It
// goes back to how it was afterwards.
class ShutdownRight {
   public:
    ShutdownRight() {
        if (!OpenProcessToken(GetCurrentProcess(),
                              TOKEN_ADJUST_PRIVILEGES | TOKEN_QUERY, &m_token))
            return;
        TOKEN_PRIVILEGES on{};
        on.PrivilegeCount = 1;
        on.Privileges[0].Attributes = SE_PRIVILEGE_ENABLED;
        DWORD size = sizeof(m_before);
        if (!LookupPrivilegeValueW(nullptr, SE_SHUTDOWN_NAME,
                                   &on.Privileges[0].Luid) ||
            !AdjustTokenPrivileges(m_token, FALSE, &on, sizeof(m_before),
                                   &m_before, &size))
            m_before.PrivilegeCount = 0;
    }
    ~ShutdownRight() {
        if (m_before.PrivilegeCount)  // 0 if it was on already
            AdjustTokenPrivileges(m_token, FALSE, &m_before, 0, nullptr,
                                  nullptr);
        if (m_token)
            CloseHandle(m_token);
    }
    ShutdownRight(const ShutdownRight&) = delete;
    ShutdownRight& operator=(const ShutdownRight&) = delete;

   private:
    HANDLE m_token = nullptr;
    TOKEN_PRIVILEGES m_before{};
};

// Returns 0, or the error if Windows did not do it.
static DWORD RunPowerAction(int a) {
    DWORD reason = SHTDN_REASON_MAJOR_OTHER | SHTDN_REASON_MINOR_OTHER |
                   SHTDN_REASON_FLAG_PLANNED;
    BOOL done = FALSE;
    switch (a) {
        case PA_SHUTDOWN: {
            ShutdownRight right;
            DWORD hb = 0, sz = sizeof(hb);
            RegGetValueW(
                HKEY_LOCAL_MACHINE,
                L"SYSTEM\\CurrentControlSet\\Control\\Session Manager\\Power",
                L"HiberbootEnabled", RRF_RT_REG_DWORD, nullptr, &hb, &sz);
            UINT flags = EWX_SHUTDOWN | EWX_POWEROFF;
            done = hb && ExitWindowsEx(flags | EWX_HYBRID_SHUTDOWN, reason);
            if (!done)
                done = ExitWindowsEx(flags, reason);
            return done ? 0 : GetLastError();
        }
        case PA_RESTART: {
            ShutdownRight right;
            done = ExitWindowsEx(EWX_REBOOT, reason);
            return done ? 0 : GetLastError();
        }
        case PA_LOGOFF:
            done = ExitWindowsEx(EWX_LOGOFF, 0);
            break;
        case PA_LOCK:
            done = LockWorkStation();
            break;
        case PA_SWITCH:
            done = WTSDisconnectSession(WTS_CURRENT_SERVER_HANDLE,
                                        WTS_CURRENT_SESSION, FALSE);
            break;
        case PA_SLEEP:
        case PA_HIBERNATE: {
            ShutdownRight right;
            done = SetSuspendState(a == PA_HIBERNATE, FALSE, FALSE);
            return done ? 0 : GetLastError();
        }
    }
    return done ? 0 : GetLastError();
}

static void DoPower(int a) {
    Wh_Log(L"Power action %d", a);
    DWORD error = RunPowerAction(a);
    if (!error)
        return;
    Wh_Log(L"Power action failed %u", error);
    wchar_t why[512] = L"";
    FormatMessageW(FORMAT_MESSAGE_FROM_SYSTEM | FORMAT_MESSAGE_IGNORE_INSERTS,
                   nullptr, error, 0, why, ARRAYSIZE(why), nullptr);
    ShowMessage(std::wstring(S->notDone) + L"\n\n" + why);
}

// ============================================================================
// Windows: main menu, user picture, popup
// ============================================================================
static HWND g_main, g_pic, g_popup;
static HWND g_tip, g_pane[kPanes];

enum Mode { MODE_MAIN, MODE_ALL, MODE_SEARCH };
enum Zone {
    Z_NONE,
    Z_LEFT,
    Z_LEFTBOTTOM,
    Z_RIGHT,
    Z_SEARCH,
    Z_POWER,
    Z_SCROLL,
    Z_PIC
};

struct LeftRow {  // the user's own apps first, then the most used ones
    Entry e;
    bool pinned = false;
};
struct ListRow {  // rows of the All Programs tree and of search results
    std::shared_ptr<Node> node;
    Entry e;
    int depth = 0;
    bool header = false;
    std::wstring iconSrc;  // icon source when it differs from e.parsing
    wchar_t glyph = 0;     // settings show a symbol instead of an icon
};

static std::shared_ptr<Data> g_ui;  // data snapshot used while visible
static std::vector<LeftRow> g_left;
static std::vector<ListRow> g_rows;
static int g_mode = MODE_MAIN;
static float g_scroll = 0;
static std::wstring g_search;
static bool g_allMarked = false;  // Ctrl+A: the next letter replaces the text
static int g_hotZone = Z_NONE, g_hotIdx = -1, g_hotPart = 0;
// The search result that Enter starts. The mouse on something that is not a
// result, like the button for shutting down, does not change it.
static int g_pick = -1;
// The last selection was made with the keyboard. Only a mouse that really moves
// makes another one.
static bool g_byKeys = false;
// Where the left button went down. It only counts as a click if the button
// comes up at the same place.
struct Press {
    HWND window = nullptr;
    int zone = Z_NONE, idx = -1, part = 0;
    bool operator==(const Press&) const = default;
};
static Press g_press;
// The user's own apps need more room than there is, so the list scrolls.
static bool g_longList = false;
static bool g_caretOn = true;
static bool g_inModal = false;
// timers of g_msgWnd
enum : UINT_PTR { kFocusTimer = 10, kHeldTimer, kReturnTimer, kLitTimer };
// when the menu closed because another window took the keyboard, 0 = otherwise
static ULONGLONG g_lostFocusTick = 0;
static bool g_pressHeld =
    false;  // the mouse went down on the taskbar, that closed the menu
static ULONGLONG g_holdFocusUntil =
    0;  // ignore focus loss until then (the menu has just opened)
static bool g_tracking = false;
static LPARAM g_mouseAt = -1;  // last position of the mouse in the menu
static bool g_dragScroll = false;
// Dragging in the left list: pressed on row g_dragFrom; once the mouse has
// moved a few pixels it becomes a drag, and the row is shown at place g_dragTo
// of the own apps. A most used app dragged up there joins them; -1 = not over
// them, it stays.
static int g_dragFrom = -1, g_dragTo = -1;
static bool g_dragActive = false;
static float g_dragStartX = 0, g_dragStartY = 0;
static float g_dragOffset = 0;
static IconPtr g_picHoverIcon;
static bool g_picHover = false;

// Where everything is (DIPs, relative to the main window). Filled by
// ComputeLayout for the chosen design; painting, mouse and keyboard only look
// here.
struct Box {
    float x0 = 0, y0 = 0, x1 = 0, y1 = 0;
    bool Has(float x, float y, float around = 0) const {
        return x >= x0 - around && x <= x1 + around && y >= y0 - around &&
               y <= y1 + around;
    }
    float CX() const { return (x0 + x1) / 2; }
    float CY() const { return (y0 + y1) / 2; }
    RECT OnScreen() const;
};

struct Layout {
    float w = 440, h = 465;
    bool softLines = true;   // fine lines between the groups
    float radius = 5;        // corners of a highlighted row
    std::vector<Box> panes;  // the separate surfaces of the design "split"
    // apps
    float listX0 = 8, listX1 = 252, listTop = 8, listBottom = 386;
    float pitch = 38, rowH = 38,
          gap = 9;  // gap: between the own and the most used apps
    int cols = 1;
    float treeTop = 7, treeX1 = 240;  // All Programs
    Box all;                          // the row "All Programs"
    // folders
    float rightX0 = 266, rightX1 = 432, rightHalf = 17;
    std::vector<float> rightCY;
    bool full = false;     // the screen is too low for another folder
    bool symbols = false;  // the folders without their names
    float divider = 0;     // x of a line between apps and folders
    float headLine =
        0;  // y of a line below the search box, when that is at the top
    // search, shut down
    Box search, power;
    float searchR = 6;       // its corners
    float powerSplit = 375;  // right of it the button opens the menu
    // user picture: sticks out above the menu, or sits inside it
    float picX = 349, picY = 2, picD = 62;
    bool picInside = false;
};
static Layout lay;
static const float kTextUp = 1;  // centers the capitals next to the icon
static IDWriteTextFormat* TextFmt() {
    return (g_set.largeText ? g_fmtTextBig : g_fmtText).get();
}
static IDWriteTextFormat* TextFmtCenter() {
    return (g_set.largeText ? g_fmtTextCenterBig : g_fmtTextCenter).get();
}

static const float kSmallRow = 22;

RECT Box::OnScreen() const {
    RECT mr;
    GetWindowRect(g_main, &mr);
    return {mr.left + (LONG)std::lround(x0 * g_scale),
            mr.top + (LONG)std::lround(y0 * g_scale),
            mr.left + (LONG)std::lround(x1 * g_scale),
            mr.top + (LONG)std::lround(y1 * g_scale)};
}

// The automatic part of the left list. The snapshot may be older than the
// user's last change, so what was added or removed since is left out here.
// removed: the apps that would be among the first ones, had the user not
// removed them.
static std::vector<Entry> FrequentApps(const std::vector<Entry>& own,
                                       std::vector<Entry>* removed = nullptr,
                                       int most = INT_MAX) {
    std::vector<Entry> out;
    int count = std::min(g_set.fillTo - (int)own.size(), most);
    if (!g_ui || count <= 0)
        return out;
    std::unordered_set<std::wstring> skip, names;
    for (auto& e : own) {
        skip.insert(Lower(e.parsing));
        names.insert(Lower(e.name));
    }
    const auto hidden = HiddenApps();
    for (auto& m : g_ui->mfu) {
        if ((int)out.size() >= count)
            break;
        if (skip.count(Lower(m.parsing)) || names.count(Lower(m.name)))
            continue;
        if (!IsHidden(hidden, m)) {
            names.insert(Lower(m.name));
            out.push_back(m);
        } else if (removed) {
            removed->push_back(m);
        }
    }
    return out;
}

// The taskbars of this process. FindWindow could also return a window that
// another program has given the same class name.
static bool IsTaskbar(HWND h, bool mainOnly = false) {
    DWORD pid = 0;
    wchar_t cls[32];
    return h && GetWindowThreadProcessId(h, &pid) &&
           pid == GetCurrentProcessId() &&
           GetClassNameW(h, cls, ARRAYSIZE(cls)) &&
           (!wcscmp(cls, L"Shell_TrayWnd") ||
            (!mainOnly && !wcscmp(cls, L"Shell_SecondaryTrayWnd")));
}

static HWND MainTaskbar() {
    HWND h = nullptr;
    while ((h = FindWindowExW(nullptr, h, L"Shell_TrayWnd", nullptr)) !=
           nullptr)
        if (IsTaskbar(h, true))
            return h;
    return nullptr;
}

static HWND TaskbarUnderMouse() {
    POINT pt;
    if (!GetCursorPos(&pt))
        return nullptr;
    HWND h = WindowFromPoint(pt);
    if (h)
        h = GetAncestor(h, GA_ROOT);
    return IsTaskbar(h) ? h : nullptr;
}

static bool MouseHeldOnTaskbar() {
    int button = GetSystemMetrics(SM_SWAPBUTTON) ? VK_RBUTTON : VK_LBUTTON;
    return GetAsyncKeyState(button) < 0 && TaskbarUnderMouse();
}

// The menu opens on the screen of the taskbar whose Start button was clicked,
// and with the Windows key on the screen of the main taskbar.
static HWND g_clickedTaskbar;
static HMONITOR MenuMonitor() {
    HWND bar = IsWindow(g_clickedTaskbar) ? g_clickedTaskbar : MainTaskbar();
    return bar ? MonitorFromWindow(bar, MONITOR_DEFAULTTOPRIMARY)
               : MonitorFromPoint(POINT{0, 0}, MONITOR_DEFAULTTOPRIMARY);
}

// The screen of the menu. A taskbar that hides itself takes no room, but it
// comes back as soon as the mouse is there, and the menu must not be in its
// way.
static MONITORINFO MenuScreen() {
    MONITORINFO mi{sizeof(mi)};
    GetMonitorInfoW(MenuMonitor(), &mi);
    APPBARDATA state{sizeof(state)};
    RECT bar;
    HWND h = IsWindow(g_clickedTaskbar) ? g_clickedTaskbar : MainTaskbar();
    if (h && GetWindowRect(h, &bar) &&
        (SHAppBarMessage(ABM_GETSTATE, &state) & ABS_AUTOHIDE)) {
        const LONG height = bar.bottom - bar.top;
        if (bar.top + bar.bottom < mi.rcMonitor.top + mi.rcMonitor.bottom)
            mi.rcWork.top = std::max(mi.rcWork.top, mi.rcMonitor.top + height);
        else
            mi.rcWork.bottom =
                std::min(mi.rcWork.bottom, mi.rcMonitor.bottom - height);
    }
    return mi;
}

// The part of it the menu may cover.
static RECT MenuArea() {
    RECT area = MenuScreen().rcWork;
    const int space = g_set.spacing ? (int)std::lround(12 * g_scale) : 0;
    InflateRect(&area, -space, -space);
    return area;
}

static float AppsRight() {
    return g_longList ? lay.treeX1 : lay.listX1;  // room for the scroll bar
}

// Place k of the app list, when the first "own" apps are the user's and others
// follow. Does not know about scrolling.
static Box ItemBox(int k, int own, bool others) {
    const float right = AppsRight();
    if (lay.cols > 1) {
        float w = (right - lay.listX0 - 2.0f * (lay.cols - 1)) / lay.cols;
        float x = lay.listX0 + (k % lay.cols) * (w + 2),
              y = lay.listTop + (k / lay.cols) * lay.pitch;
        return {x, y, x + w, y + lay.rowH};
    }
    float y = lay.listTop + k * lay.pitch +
              (own > 0 && others && k >= own ? lay.gap : 0);
    return {lay.listX0, y, right, y + lay.rowH};
}

// ---------------------------------------------------------------------------
// The right column: the built-in entries and the folders the user added, in the
// user's order. folders.txt exists once something was changed. A line is the id
// of a built-in entry, "-" for the gap between two groups, or "<path>\t<name>"
// of an added folder, with "\t<icon>" behind it if the user chose an icon.
// ---------------------------------------------------------------------------
static std::vector<RightDef> g_right;    // as shown
static std::vector<RightDef> g_folders;  // the added ones, if they are in a
                                         // flyout instead of the column

// The icons to choose from for an added folder; the first one is the normal
// one.
static const struct FolderIcon {
    const wchar_t* id;  // in folders.txt
    wchar_t glyph;
    const wchar_t *de, *en;
} kFolderIcons[] = {{L"", 0xE8B7, L"Ordner", L"Folder"},
                    {L"games", 0xE7FC, L"Spiele", L"Games"},
                    {L"movies", 0xE8B2, L"Filme", L"Movies"},
                    {L"music", 0xEC4F, L"Musik", L"Music"},
                    {L"photos", 0xE722, L"Fotos", L"Photos"},
                    {L"work", 0xE821, L"Arbeit", L"Work"},
                    {L"school", 0xE7BE, L"Schule", L"School"},
                    {L"books", 0xE82D, L"Bücher", L"Books"},
                    {L"code", 0xE943, L"Code", L"Code"},
                    {L"desktop", 0xE7F4, L"Desktop", L"Desktop"},
                    {L"drive", 0xEDA2, L"Laufwerk", L"Drive"},
                    {L"cloud", 0xE753, L"Cloud", L"Cloud"},
                    {L"star", 0xE734, L"Stern", L"Star"},
                    {L"heart", 0xEB51, L"Herz", L"Heart"}};

// The place in kFolderIcons for the line of an added folder
static int FolderIconOf(const std::wstring& line) {
    size_t tab = line.find(L'\t', line.find(L'\t') + 1);
    if (tab != std::wstring::npos)
        for (int i = 1; i < (int)std::size(kFolderIcons); i++)
            if (line.compare(tab + 1, std::wstring::npos, kFolderIcons[i].id) ==
                0)
                return i;
    return 0;
}

static void SetFolderIcon(std::wstring& line, int icon) {
    size_t tab = line.find(L'\t', line.find(L'\t') + 1);
    if (tab != std::wstring::npos)
        line.resize(tab);
    if (icon > 0)
        line += std::wstring(L"\t") + kFolderIcons[icon].id;
}

static std::wstring FolderFile() {
    return DataFile(L"folders.txt");
}

static std::vector<std::wstring> FolderLines() {
    if (ListFileExists(FolderFile()))
        return ReadLines(FolderFile());
    std::vector<std::wstring> lines;
    if (g_ui)
        for (auto& d : g_ui->right) {
            if (d.sepBefore)
                lines.push_back(L"-");
            lines.push_back(d.id);
        }
    return lines;
}

// No gap at the ends, no two in a row
static std::vector<std::wstring> TidyGaps(
    const std::vector<std::wstring>& lines) {
    std::vector<std::wstring> out;
    for (auto& l : lines)
        if (l != L"-" || (!out.empty() && out.back() != L"-"))
            out.push_back(l);
    if (!out.empty() && out.back() == L"-")
        out.pop_back();
    return out;
}

static bool SaveFolders(const std::vector<std::wstring>& lines) {
    return WriteLines(FolderFile(), TidyGaps(lines));
}

// The added folders share one entry of the column, which opens a flyout:
// because the user wants it, or because the column has no room for all of them.
// The entry stands where the first of them is. The file stays the same, so
// nothing is lost when they are in the column again.
static bool g_folderFlyout;

static bool IsAdded(const std::wstring& line) {
    return line.find(L'\t') != std::wstring::npos;
}

// The picture opens the user's folder, so it needs no entry of its own.
static bool FolderShown(const std::wstring& line) {
    return line != L"user" || g_set.userPicture == PIC_NONE;
}

static int FirstAdded(const std::vector<std::wstring>& lines) {
    return (int)(std::find_if(lines.begin(), lines.end(), IsAdded) -
                 lines.begin());
}

// Where an entry of the column goes when it moves one step up or down: to the
// next entry, or across the gap before that. -1 = it is the last one.
static int NextPlace(const std::vector<std::wstring>& lines, int at, int step) {
    int gap = -1;
    for (int i = at + step; i >= 0 && i < (int)lines.size(); i += step) {
        if (lines[i] == L"-")
            gap = i;
        else if ((g_folderFlyout && IsAdded(lines[i])) ? i == FirstAdded(lines)
                                                       : FolderShown(lines[i]))
            return gap < 0 ? i : gap;
    }
    return -1;
}

static void MoveEntry(std::vector<std::wstring>& lines, int at, int step) {
    int to = NextPlace(lines, at, step), end = at + 1;
    if (to < 0)
        return;
    if (!g_folderFlyout) {
        std::rotate(lines.begin() + std::min(at, to),
                    lines.begin() + (step < 0 ? at : at + 1),
                    lines.begin() + std::max(at, to) + 1);
        return;
    }
    // The folders of the flyout stay together, those further down are picked up
    // on the way.
    if (IsAdded(lines[at]))
        while (end < (int)lines.size() && IsAdded(lines[end]))
            end++;
    if (step > 0) {
        while (IsAdded(lines[to]) && to + 1 < (int)lines.size() &&
               IsAdded(lines[to + 1]))
            to++;
        auto from = lines.begin() + at;
        if (IsAdded(lines[at]))
            std::stable_partition(from, lines.begin() + to + 1,
                                  [](auto& l) { return !IsAdded(l); });
        else
            std::rotate(from, from + 1, lines.begin() + to + 1);
    } else {
        std::rotate(lines.begin() + to, lines.begin() + at,
                    lines.begin() + end);
    }
}

static RightDef AddedFolder(const std::wstring& line, int at) {
    const size_t tab = line.find(L'\t');
    RightDef d;
    d.target = d.iconParsing = line.substr(0, tab);
    d.text = line.substr(tab + 1, line.find(L'\t', tab + 1) - tab - 1);
    d.glyph = kFolderIcons[FolderIconOf(line)].glyph;
    d.line = at;
    return d;
}

static void BuildFolders(const std::vector<std::wstring>& lines, bool flyout) {
    g_folderFlyout = flyout;
    g_right.clear();
    g_folders.clear();
    bool gap = false;
    for (int i = 0; i < (int)lines.size(); i++) {
        auto& l = lines[i];
        if (l == L"-") {
            gap = !g_right.empty();
            continue;
        }
        RightDef d;
        if (IsAdded(l)) {
            d = AddedFolder(l, i);
            if (flyout) {
                g_folders.push_back(d);
                if (g_folders.size() > 1)
                    continue;
                d.id = L"folders";
                d.target.clear();
                d.kind = RK_FOLDERS;
                d.text = S->folders;
                d.glyph = kFolderIcons[0].glyph;
            }
        } else {
            auto it = std::find_if(g_ui->right.begin(), g_ui->right.end(),
                                   [&](auto& x) { return x.id == l; });
            if (it == g_ui->right.end() || !FolderShown(l))
                continue;
            d = *it;
        }
        d.sepBefore = gap;
        d.line = i;
        gap = false;
        g_right.push_back(d);
    }
}

// A new folder comes below those added before; the first one opens a group of
// its own.
static void InsertFolder(std::vector<std::wstring>& lines,
                         const std::wstring& path) {
    const std::wstring line = path + L"\t" + FileDisplayName(path);
    int last = -1;
    for (int i = 0; i < (int)lines.size(); i++) {
        size_t tab = lines[i].find(L'\t');
        if (tab == std::wstring::npos)
            continue;
        if (Lower(lines[i].substr(0, tab)) == Lower(path))
            return;  // is there already
        last = i;
    }
    if (last >= 0) {
        lines.insert(lines.begin() + last + 1, line);
    } else {
        auto end = std::find(lines.begin(), lines.end(), L"-");
        lines.insert(end, {L"-", line});
    }
}

// Puts a built-in entry back where it belongs: beside its neighbours, or into a
// group of its own when none of them is left.
static void InsertBuiltIn(std::vector<std::wstring>& lines,
                          const std::wstring& id) {
    std::vector<std::pair<std::wstring, int>> all;  // id, group
    int group = 0, me = -1;
    for (auto& d : g_ui->right) {
        if (d.sepBefore)
            group++;
        if (d.id == id)
            me = (int)all.size();
        all.push_back({d.id, group});
    }
    if (me < 0)
        return;
    const int count = (int)all.size(), mine = all[me].second;
    auto place = [&](int i) {
        return std::find(lines.begin(), lines.end(), all[i].first);
    };
    for (int i = me - 1; i >= 0 && all[i].second == mine; i--)
        if (auto it = place(i); it != lines.end()) {
            lines.insert(it + 1, id);
            return;
        }
    for (int i = me + 1; i < count && all[i].second == mine; i++)
        if (auto it = place(i); it != lines.end()) {
            lines.insert(it, id);
            return;
        }
    for (int i = me - 1; i >= 0; i--)  // after the group before
        if (auto it = place(i); it != lines.end()) {
            lines.insert(std::find(it, lines.end(), L"-"), {L"-", id});
            return;
        }
    lines.insert(lines.begin(), {id, L"-"});
}

static void ComputeLayout() {
    const int design = g_set.design;
    const bool slim = design == DS_SLIM, header = design == DS_HEADER,
               split = design == DS_SPLIT, round = design == DS_REFINED;
    const bool picture = g_set.userPicture != PIC_NONE;
    Layout l;
    // The common frame: 8 around everything, symbols and texts in the same
    // columns everywhere. The standard design is just this, the others only say
    // what they do differently.
    float below = 92;       // what the menu needs besides the apps ...
    float overhang = 36;    // ... and above itself for the picture
    float foot = 60;        // from the last folder to the lower edge, at least
    float folderTop = 65;   // center of the first folder: they are in line with
                            // the apps beside
    float folderStep = 38;  // them, only the lines separate their groups
    float folderGap = 0;
    float searchH = 30;  // also of the shutdown button beside it
    switch (design) {
        case DS_REFINED:
            l.softLines = false;
            folderGap = 10;  // without lines the groups need a gap
            searchH = 32;
            l.radius = 8;
            l.searchR = 16;
            break;
        case DS_SPLIT:
            l.listX1 = 246;
            l.rightX0 = 270;
            below = 108;
            foot = 66;
            break;
        case DS_SLIM:
            l.w = 310;
            l.rightX0 = 268;
            l.rightX1 = 302;
            l.symbols = true;
            l.divider = 260;
            if (!picture)
                folderTop = 27;
            break;
        case DS_HEADER:
            l.listTop = 54;
            l.headLine = 48;
            l.searchR = 17;
            folderTop = 73;
            folderGap = 9;
            below = 98;
            foot = 12;
            break;
        case DS_GRID:
            l.w = 504;
            l.listX1 = 316;
            l.cols = 3;
            l.rowH = 90;
            l.pitch = 92;
            l.rightX0 = 330;
            l.rightX1 = 496;
            break;
    }
    l.treeTop = l.listTop;
    l.treeX1 = l.listX1 - 10;
    l.picX = (l.rightX0 + l.rightX1) / 2;
    if (slim || header) {  // the picture is in line with the symbols
        l.picInside = true;
        l.picD = 34;
        if (header)
            l.picX = l.listX0 + 25;
        l.picY = header ? 25.0f : 27.0f;
        overhang = 8;
    }

    const RECT work = MenuArea();
    const float workH = (work.bottom - work.top) / g_scale;
    float cy = 0;
    const float lowest =
        workH - overhang - foot - l.rightHalf;  // for the last folder
    size_t groups = 0;                          // after the first one
    std::vector<std::wstring> lines;
    if (g_ui && !g_ui->right.empty())
        lines = FolderLines();
    for (bool flyout = g_set.folderFlyout;; flyout = true) {
        BuildFolders(lines, flyout);
        l.rightCY.clear();
        cy = folderTop;
        groups = 0;
        for (size_t i = 0; i < g_right.size() && cy <= lowest; i++) {
            if (g_right[i].sepBefore) {
                cy += folderGap;
                if (i > 0)
                    groups++;
            }
            l.rightCY.push_back(cy);
            cy += folderStep;
        }
        // No room for all of them? Then the added folders share an entry.
        if (flyout || l.rightCY.size() == g_right.size() ||
            std::count_if(lines.begin(), lines.end(), IsAdded) < 2)
            break;
    }
    l.full = cy + folderGap > lowest;
    float rightBottom = l.rightCY.empty() ? 0 : l.rightCY.back() + l.rightHalf;

    // As tall as the right column or the apps on the left need, whichever is
    // more (10 apps while the right column is not loaded yet).
    auto own = LoadPinned();
    int frequent = (int)FrequentApps(own).size();
    int n = (int)own.size() + frequent;
    float gap = l.cols == 1 && !own.empty() && frequent ? l.gap : 0;
    if (l.rightCY.empty())
        n = std::max(n, 10);
    int rows = (n + l.cols - 1) / l.cols;
    rows = std::min(rows,
                    std::max(1, (int)((workH - overhang - below) / l.pitch)));
    const float listEnd = l.listTop + l.pitch * rows + gap;

    const float pad = l.listX0, allH = 34,
                line = l.softLines
                           ? 2
                           : 0;  // room for the line above "All Programs"
    const float columns =
        std::max(listEnd + line + allH, rightBottom);  // where both columns end
    l.listBottom = columns - allH - line;
    l.all = {l.listX0, columns - allH, l.listX1, columns};
    if (header) {
        l.power = {l.rightX1 - 34, pad, l.rightX1, pad + 34};
        l.search = {picture ? l.listX0 + 52 : l.listX0, pad, l.power.x0 - 8,
                    pad + 34};
        l.h = columns + pad;
    } else {
        float y = columns + pad;
        if (split)
            y += 8 + pad;  // the gap between the panes
        l.search = {l.listX0, y, l.listX1, y + searchH};
        l.power = {l.rightX0, y, l.rightX1, l.search.y1};
        l.h = l.search.y1 + pad;
        if (round) {
            l.power.x0 = l.power.x1 - 32;
            l.search.x1 = l.power.x0 - 8;
        }
        if (split) {
            const float x = l.listX1 + pad, x2 = l.rightX0 - pad,
                        bottom = columns + pad;
            l.panes = {{0, 0, x, bottom},
                       {x2, 0, l.w, bottom},
                       {0, bottom + 8, x, l.h},
                       {x2, bottom + 8, l.w, l.h}};
        }
    }
    l.powerSplit = round || slim || header
                       ? l.power.x0
                       : l.rightX1 - 24;  // a mere symbol only opens the menu
    // "Kopfzeile" ends with the folders: its groups share the space that is
    // left, so that both columns end at the same height. If that is a lot, one
    // row is left out between them.
    if (header && groups > 0) {
        float share = (columns - rightBottom) / groups;
        if (share > 50)
            share = l.pitch - folderGap;
        float move = 0;
        for (size_t i = 0, group = 0; i < l.rightCY.size(); i++) {
            if (g_right[i].sepBefore && i > 0)
                move =
                    ++group == groups ? columns - rightBottom : share * group;
            l.rightCY[i] += std::round(move * g_scale) / g_scale;
        }
    }
    lay = std::move(l);
}

// ---------------------------------------------------------------------------
// Left list: the user's own apps in the user's order, a line, the most used
// apps
// ---------------------------------------------------------------------------
static int OwnRows() {
    int n = 0;
    while (n < (int)g_left.size() && g_left[n].pinned)
        n++;
    return n;
}

static float ListAreaTop();
static float ListAreaBottom();
static void ClampScroll();
static void EnsureRowVisible(int i);

static int DragTarget(float x, float y) {
    int own = OwnRows();
    if (g_longList)
        y = std::clamp(y, ListAreaTop(), ListAreaBottom() - 1) + g_scroll;
    if (lay.cols > 1) {
        float w = (AppsRight() - lay.listX0 + 2) / lay.cols;
        int col = std::clamp((int)((x - lay.listX0) / w), 0, lay.cols - 1);
        int k = std::max(0, (int)std::floor((y - lay.listTop) / lay.pitch)) *
                    lay.cols +
                col;
        if (g_dragFrom < own)
            return std::min(k, own - 1);
        return k <= own && k != g_dragFrom ? k : -1;
    }
    float at = std::max(0.0f, (y - lay.listTop) / lay.pitch);
    if (g_dragFrom < own)
        return std::min((int)at, own - 1);
    if (own == 0)
        return at < 1 && g_dragFrom > 0 ? 0
                                        : -1;  // no own apps yet: the very top
    // upper half of a row: before it, lower half (and the line below the last
    // one): after it
    return y < lay.listTop + own * lay.pitch + lay.gap + 6
               ? std::min((int)(at + 0.5f), own)
               : -1;
}

static void BuildLeft() {
    g_left.clear();
    g_longList = false;
    if (!g_ui)
        return;
    if (g_set.fillTo == 0 && !ListExists()) {
        // Only the own list is shown, and there is none yet: start it with the
        // apps used most, once the app data is there, instead of showing an
        // empty menu.
        if (g_ui->apps.empty())
            return;
        auto list = LoadPinned();
        std::unordered_set<std::wstring> have;
        for (auto& e : list)
            have.insert(Lower(e.parsing));
        const auto hidden = HiddenApps();
        for (auto& m : g_ui->mfu) {
            if (list.size() >= 10)
                break;
            if (!IsHidden(hidden, m) && have.insert(Lower(m.parsing)).second)
                list.push_back(m);
        }
        if (SavePinned(list))
            Wh_Log(L"Start list created with %d apps", (int)list.size());
    }
    auto own = LoadPinned();
    auto frequent = FrequentApps(own);
    auto fits = [&](bool others) {
        return ItemBox((int)g_left.size(), (int)own.size(), others).y1 <=
               lay.listBottom + 2;
    };
    for (auto& e : own) {
        g_longList = g_longList || !fits(false);
        g_left.push_back({e, true});
    }
    if (g_mode == MODE_MAIN)
        ClampScroll();
    if (g_longList)
        return;
    for (auto& e : frequent)
        if (fits(true))
            g_left.push_back({e, false});
}

// ---------------------------------------------------------------------------
// All programs / search rows
// ---------------------------------------------------------------------------
static void FlattenTree(const std::shared_ptr<Node>& n, int depth) {
    for (auto& k : n->kids) {
        ListRow r;
        r.node = k;
        r.e = {k->name, k->parsing, L""};
        r.depth = depth;
        g_rows.push_back(r);
        if (k->folder && k->expanded)
            FlattenTree(k, depth + 1);
    }
}

static void BuildAllRows() {
    g_rows.clear();
    if (g_ui && g_ui->root)
        FlattenTree(g_ui->root, 0);
}

static std::vector<std::wstring> QueryWords(const std::wstring& q) {
    std::vector<std::wstring> w;
    size_t i = 0;
    while (i < q.size()) {
        size_t e = q.find(L' ', i);
        if (e == std::wstring::npos)
            e = q.size();
        if (e > i)
            w.push_back(q.substr(i, e - i));
        i = e + 1;
    }
    return w;
}

// What is being looked for, prepared for comparing.
struct Query {
    std::wstring text;  // as typed, lower case
    std::wstring folded,
        joined;  // its words with one space between them, and without
    std::vector<std::wstring> words;
    explicit Query(const std::wstring& q)
        : text(q), words(QueryWords(Fold(q))) {
        for (auto& w : words) {
            if (!folded.empty())
                folded += L' ';
            folded += w;
            joined += w;
        }
    }
};

// Where the text starts in a name that went through Fold():
// 0 = at the beginning, 1 = at the beginning of a word, 2 = inside a word, -1 =
// nowhere.
static int PlaceInName(const std::wstring& name, const std::wstring& q) {
    size_t p = name.find(q);
    if (p == 0 || p == std::wstring::npos)
        return p == 0 ? 0 : -1;
    for (; p != std::wstring::npos; p = name.find(q, p + 1))
        if (name[p - 1] == L' ')
            return 1;
    return 2;
}

// 0 to 2 as above, 2 also for all words in any order, 3 = only without the
// spaces, -1 = no match. The name went through Fold() already.
static int FoldedScore(const std::wstring& n, const Query& q) {
    if (q.words.empty())
        return -1;
    int place = PlaceInName(n, q.folded);
    if (place >= 0)
        return place;
    bool all = true;
    for (auto& w : q.words)
        all = all && n.find(w) != std::wstring::npos;
    if (all)
        return 2;
    if (q.joined.size() < 4)
        return -1;
    std::wstring joined;
    for (wchar_t c : n)
        if (c != L' ')
            joined += c;
    return joined.find(q.joined) != std::wstring::npos ? 3 : -1;
}

static int MatchScore(const std::wstring& name, const Query& q) {
    const int score = FoldedScore(Fold(name), q);
    return score < 0 && HasUmlaut(name) ? FoldedScore(Fold(name, true), q)
                                        : score;
}

// The technical name of an app: "cmd" is "Eingabeaufforderung", "notepad" is
// "Editor". 0 = exactly the name of its program file, 1 = exactly a part of its
// id, 3 = the beginning.
static int TechScore(const std::wstring& appId, std::wstring q) {
    if (q.size() > 4 && q.compare(q.size() - 4, 4, L".exe") == 0)
        q.resize(q.size() - 4);
    if (q.size() < 3)
        return -1;
    std::wstring id = Lower(appId);
    size_t slash = id.rfind(L'\\');
    if (slash != std::wstring::npos) {
        std::wstring file = id.substr(slash + 1);
        if (file.size() > 4 && file.compare(file.size() - 4, 4, L".exe") == 0)
            file.resize(file.size() - 4);
        return file == q ? 0 : file.rfind(q, 0) == 0 ? 3 : -1;
    }
    id.resize(
        std::min(id.find(L'!'),
                 id.size()));  // "Microsoft.WindowsNotepad_8wekyb3d8bbwe!App"
    size_t hash = id.rfind(L'_');
    if (hash != std::wstring::npos && id.size() - hash == 14)
        id.resize(hash);
    int best = -1;
    for (size_t i = 0; i < id.size();) {
        size_t e = std::min(id.find(L'.', i), id.size());
        std::wstring part = id.substr(i, e - i);
        i = e + 1;
        for (auto maker : {L"microsoft", L"windows"})
            if (part.rfind(maker, 0) == 0)
                part.erase(0, wcslen(maker));
        if (part.empty() || part[0] == L'{' || part == L"office" ||
            part == L"exe" || part == L"com" || part == L"autogenerated" ||
            part == L"shell")
            continue;
        if (part == q || (q.size() > 5 && L"ms" + part == q))
            return 1;  // "mspaint"
        if (part.rfind(q, 0) == 0)
            best = 3;
    }
    return best;
}

// How many typing mistakes (a letter wrong, missing, too many or two swapped)
// lie between them.
static int Mistakes(const std::wstring& a, const std::wstring& b) {
    std::vector<int> before, last(b.size() + 1), now(b.size() + 1);
    for (size_t j = 0; j <= b.size(); j++)
        last[j] = (int)j;
    for (size_t i = 1; i <= a.size(); i++) {
        now[0] = (int)i;
        for (size_t j = 1; j <= b.size(); j++) {
            now[j] = std::min({last[j] + 1, now[j - 1] + 1,
                               last[j - 1] + (a[i - 1] != b[j - 1])});
            if (i > 1 && j > 1 && a[i - 1] == b[j - 2] && a[i - 2] == b[j - 1])
                now[j] = std::min(now[j], before[j - 2] + 1);
        }
        before = last;
        last = now;
    }
    return last[b.size()];
}

// "wndhawk" is close to "Windhawk", "exel" to "Excel". The smaller the closer,
// whole words before beginnings of words, -1 = something else.
static int AlmostScore(const std::wstring& name, const Query& q) {
    if (q.folded.size() < 4)
        return -1;
    const int allowed = q.folded.size() < 8 ? 1 : 2;
    const std::wstring n = Fold(name);
    int best = -1;
    for (size_t i = 0; i < n.size(); i++) {
        if (n[i] == L' ' || (i > 0 && n[i - 1] != L' '))
            continue;  // only at the beginning of a word
        if (n[i] != q.folded[0] &&
            (i + 1 >= n.size() || n[i + 1] != q.folded[0]))
            continue;
        for (size_t len = q.folded.size() - 1;
             len <= q.folded.size() + 1 && i + len <= n.size(); len++) {
            int m = Mistakes(q.folded, n.substr(i, len));
            if (m > allowed)
                continue;
            bool whole = i + len == n.size() || n[i + len] == L' ';
            int score = m * 10 + (whole ? 0 : 5) + (i > 0);
            if (best < 0 || score < best)
                best = score;
        }
    }
    return best;
}

// Windows' own tools that nothing else stands for, by the name of their file:
// taskmgr, ncpa ...
static std::wstring SystemTool(std::wstring q) {
    if (q.size() < 3 || q.find_first_of(L"\\/:*?\"<>| ") != std::wstring::npos)
        return L"";
    std::wstring ext;
    if (size_t dot = q.rfind(L'.'); dot != std::wstring::npos) {
        ext = q.substr(dot);
        q.resize(dot);
    }
    for (auto one : {L".exe", L".msc", L".cpl"}) {
        if (!ext.empty() && ext != one)
            continue;
        for (auto& dir : {WinDir() + L"\\System32\\", WinDir() + L"\\"}) {
            std::wstring file = dir + q + one;
            if (GetFileAttributesW(file.c_str()) == INVALID_FILE_ATTRIBUTES)
                continue;
            // only programs with a window, not the ones for the command line
            SHFILEINFOW info{};
            if (wcscmp(one, L".exe") ||
                HIWORD(SHGetFileInfoW(file.c_str(), 0, &info, sizeof(info),
                                      SHGFI_EXETYPE)))
                return file;
        }
    }
    return L"";
}

// An emoji is made of two units that only make sense together.
static void DropLastLetter(std::wstring& s) {
    const size_t n = s.size();
    const bool pair = n > 1 && IS_SURROGATE_PAIR(s[n - 2], s[n - 1]);
    s.resize(n - (pair ? 2 : 1));
}

static std::wstring TrimmedQuery() {
    std::wstring q = Lower(g_search);
    while (!q.empty() && q.back() == L' ')
        q.pop_back();
    while (!q.empty() && q.front() == L' ')
        q.erase(0, 1);
    return q;
}

// How well a setting fits, 0 = best, -1 = not at all. Names count first, then
// Windows' keywords
// ("maus" finds "Zeigergeschwindigkeit ändern"), and whole pages such as
// "Soundeinstellungen" before the details on them. Every word must be found
// somewhere.
static const int kWeakSetting = 10;  // only shown when nothing fits better
static int SettingScore(const SettingItem& it, const Query& q) {
    if (q.words.empty())
        return -1;
    const std::wstring& n = it.lname;
    auto ends = [&](const wchar_t* e) {
        size_t len = wcslen(e);
        return n.size() >= len && n.compare(n.size() - len, len, e) == 0;
    };
    // "maus" stands alone in "maus", "maus einstellungen" and
    // "mauseinstellungen"
    auto alone = [&](const std::wstring& s, size_t end) {
        return end >= s.size() || s[end] == L' ' || s[end] == L';' ||
               s.compare(end, 13, L"einstellungen") == 0;
    };
    // In other languages the word for "settings" can stand anywhere: there only
    // Windows' own list tells what a page is.
    const bool byName = S == &kDE || g_englishUi;
    const bool page = byName ? ends(L"einstellungen") || ends(L" settings") ||
                                   n.rfind(L"einstellungen fuer", 0) == 0
                             : it.page;
    const size_t len = q.folded.size();
    int place = PlaceInName(n, q.folded);
    if (len < 3 && q.folded[0] < 0x2E80)  // Chinese words are that short
        return place == 0 ? 4 : place == 1 ? 5 : -1;
    if (page && place == 0 && alone(n, len))
        return 0;
    if (page && !byName && place == 1) {  // "Configurações de som"
        if (ends((L' ' + q.folded).c_str()))
            return 0;
        place = 0;
    }

    // the keywords are "one;two three;four"
    bool exact = false, whole = false, start = false;
    for (size_t p = it.keys.find(q.folded); p != std::wstring::npos;
         p = it.keys.find(q.folded, p + 1)) {
        size_t b = p;
        while (b > 0 && it.keys[b - 1] == L' ')
            b--;
        if (b > 0 && it.keys[b - 1] != L';')
            continue;
        start = true;
        if (!alone(it.keys, p + len))
            continue;
        whole = true;
        std::wstring rest = it.keys.substr(
            p + len,
            std::min(it.keys.find(L';', p + len), it.keys.size()) - p - len);
        rest.erase(std::remove(rest.begin(), rest.end(), L' '), rest.end());
        exact = exact || rest.empty() || rest == L"einstellungen" ||
                rest == L"settings";
    }
    if (page && exact)
        return 1;
    // the file behind it: "devmgmt" is the "Geräte-Manager"
    if (len > 3 && q.words.size() == 1)
        for (auto ext : {L".msc", L".cpl", L".exe"}) {
            const std::wstring file = L"\\" + q.folded + ext,
                               target = Lower(it.target);
            if (target.size() > file.size() &&
                target.compare(target.size() - file.size(), file.size(),
                               file) == 0)
                return 1;
        }
    if (page && place == 0)
        return 2;
    if (page && whole)
        return 3;
    if (place >= 0)
        return 4 + place;
    bool inName = true, atWords = true;
    for (auto& w : q.words) {
        if (n.find(w) != std::wstring::npos)
            continue;
        inName = false;
        size_t p = it.keys.find(w);
        if (p == std::wstring::npos)
            return -1;
        while (p != std::wstring::npos && p > 0 && it.keys[p - 1] != L' ' &&
               it.keys[p - 1] != L';')
            p = it.keys.find(w, p + 1);
        if (p == std::wstring::npos)
            atWords = false;
    }
    return inName ? 7 : start ? 8 : atWords ? 9 : kWeakSetting;
}

static bool g_filesPending =
    false;  // a file search for the current text is still running

static ListRow SettingRow(const SettingItem& it) {
    ListRow r;
    r.e = {it.name, it.target, L""};
    r.glyph = it.glyph;
    return r;
}

static void BuildSearchRows() {
    g_rows.clear();
    if (!g_ui)
        return;
    std::wstring q = TrimmedQuery();
    if (q.empty())
        return;
    const Query query(q);

    // Programs, the user's own ones first among those that match equally well
    std::vector<ListRow> progs;
    int bestProg = 99, bestSet = 99;
    bool ownProg = false;
    {
        struct C {
            const Entry* e;
            int s;
            bool own;
        };
        std::unordered_set<std::wstring> own;
        for (auto& i : g_left)
            if (i.pinned)
                own.insert(Lower(i.e.parsing));
        std::vector<C> c;
        std::unordered_set<std::wstring> seen;
        for (auto& a : g_ui->apps) {
            int sc = MatchScore(a.name, query), tech = TechScore(a.appId, q);
            if (sc < 0 || (tech >= 0 && tech < sc))
                sc = tech;
            if (sc < 0)
                continue;
            if (!seen.insert(Lower(a.name)).second)
                continue;
            c.push_back({&a, sc, own.count(Lower(a.parsing)) > 0});
        }
        std::stable_sort(c.begin(), c.end(), [](const C& a, const C& b) {
            return a.s != b.s ? a.s < b.s : a.own > b.own;
        });
        if (!c.empty())
            bestProg = c[0].s, ownProg = c[0].own;
        for (auto& x : c) {
            ListRow r;
            r.e = *x.e;
            progs.push_back(r);
        }
    }

    // Settings: the right column's items (Control Panel, ...) first, then
    // Windows' list
    std::vector<ListRow> sets;
    {
        std::unordered_set<std::wstring> seen;
        auto folders = g_ui->right;  // also what was removed from the menu, and
                                     // what was added
        for (auto* shown : {&g_right, &g_folders})
            for (auto& rd : *shown)
                if (rd.id.empty())
                    folders.push_back(rd);
        for (auto& rd : folders) {
            int sc = rd.kind == RK_OPEN ? MatchScore(rd.text, query) : -1;
            if (sc < 0 || (sc > 1 && q.size() < 3))
                continue;
            bestSet = std::min(bestSet, sc ? 4 + sc : 0);
            ListRow r;
            r.e = {rd.text, rd.target, L""};
            r.iconSrc = rd.iconParsing;
            sets.push_back(r);
            seen.insert(Fold(rd.text));
        }
        if (auto idx = CurrentSettings()) {
            struct C {
                const SettingItem* it;
                int s;
            };
            std::vector<C> c;
            for (auto& it : *idx) {
                int sc = SettingScore(it, query);
                if (sc >= 0)
                    c.push_back({&it, sc});
            }
            std::stable_sort(c.begin(), c.end(), [](const C& a, const C& b) {
                return a.s != b.s ? a.s < b.s
                                  : a.it->name.size() < b.it->name.size();
            });
            if (!c.empty() && c[0].s < kWeakSetting)
                while (c.back().s >= kWeakSetting)
                    c.pop_back();
            if (!c.empty())
                bestSet = std::min(bestSet, c[0].s);
            for (auto& x : c) {
                if (!seen.insert(x.it->lname).second)
                    continue;  // same text twice (feature variants)
                sets.push_back(SettingRow(*x.it));
            }
        }
    }

    // Files from the search index (they arrive a moment later, see
    // WM_CSM_FILESREADY)
    std::vector<ListRow> files;
    {
        std::lock_guard<std::mutex> lk(g_fsMx);
        g_filesPending = g_fsHitsGen != g_fsGen;
        if (Lower(g_fsHitsQuery) == q || !g_filesPending) {
            struct C {
                const FileHit* f;
                int s;
            };
            std::vector<C> c;
            if (Lower(g_fsHitsQuery) == q)
                for (auto& f : g_fsHits) {
                    int sc = MatchScore(f.name, query);
                    c.push_back({&f, (sc < 0 ? 3 : sc) + (f.late ? 10 : 0)});
                }
            std::stable_sort(c.begin(), c.end(),
                             [](const C& a, const C& b) { return a.s < b.s; });
            for (auto& x : c) {
                ListRow r;
                r.e = {x.f->name, x.f->path, L""};
                files.push_back(r);
            }
        }
    }

    if (progs.empty())
        if (std::wstring tool = SystemTool(q); !tool.empty()) {
            wchar_t name[128];
            DWORD len = ARRAYSIZE(name);
            if (FAILED(AssocQueryStringW(ASSOCF_OPEN_BYEXENAME,
                                         ASSOCSTR_FRIENDLYAPPNAME, tool.c_str(),
                                         nullptr, name, &len)))
                lstrcpynW(name, PathFindFileNameW(tool.c_str()),
                          ARRAYSIZE(name));
            ListRow r;
            r.e = {name, tool, L""};
            for (auto& a : g_ui->apps)
                if (Fold(a.name) == Fold(name))
                    r.e = a;
            progs.push_back(r);
            bestProg = 0;
        }

    // Nothing at all? Then perhaps a typing mistake.
    if (progs.empty() && sets.empty() && files.empty() && !g_filesPending) {
        auto collect = [&](auto& items, std::vector<ListRow>& to, size_t most,
                           auto make) {
            std::vector<std::pair<int, size_t>> c;
            for (size_t i = 0; i < items.size(); i++)
                if (int m = AlmostScore(items[i].name, query); m >= 0)
                    c.push_back({m, i});
            std::stable_sort(c.begin(), c.end(), [](auto& a, auto& b) {
                return a.first < b.first;
            });
            std::unordered_set<std::wstring> seen;
            for (size_t i = 0; i < c.size() && to.size() < most; i++)
                if (seen.insert(items[c[i].second].name).second)
                    to.push_back(make(items[c[i].second]));
        };
        collect(g_ui->apps, progs, 4, [](const Entry& a) {
            ListRow r;
            r.e = a;
            return r;
        });
        if (auto idx = CurrentSettings())
            collect(*idx, sets, 4, SettingRow);
    }

    // As many rows as fit: every group gets a few, the rest is shared out in
    // turn. "See more results" opens the complete Windows search.
    struct G {
        const wchar_t* title;
        std::vector<ListRow>* rows;
        size_t cap, take = 0;
    };
    G groups[3] = {{S->programs, &progs, 8},
                   {S->settingsSection, &sets, 6},
                   {S->files, &files, 8}};
    // Enter opens the first result, so settings come first where they clearly
    // fit better
    // ("speicher": the settings for it, not "Windows-Speicherdiagnose").
    if (!ownProg &&
        ((bestSet == 0 && bestProg >= 1) || (bestSet <= 4 && bestProg >= 2)))
        std::swap(groups[0], groups[1]);
    int avail = (int)((ListAreaBottom() - ListAreaTop()) / kSmallRow);
    for (auto& g : groups)
        if (!g.rows->empty())
            avail--;  // header
    for (auto& g : groups) {
        g.take = std::min(
            {g.rows->size(), g.cap, (size_t)std::max(0, std::min(avail, 3))});
        avail -= (int)g.take;
    }
    for (bool more = true; more && avail > 0;) {
        more = false;
        for (auto& g : groups) {
            if (avail > 0 && g.take < std::min(g.rows->size(), g.cap)) {
                g.take++;
                avail--;
                more = true;
            }
        }
    }
    for (auto& g : groups) {
        if (g.rows->empty() || g.take == 0)
            continue;
        ListRow h;
        h.header = true;
        h.e.name = g.title;
        g_rows.push_back(h);
        g_rows.insert(g_rows.end(), g.rows->begin(), g.rows->begin() + g.take);
    }
}

static float ListAreaTop() {
    return g_mode == MODE_ALL ? lay.treeTop : lay.listTop;
}
static float RowStep() {
    return g_mode == MODE_MAIN ? lay.pitch : kSmallRow;
}
static float ListAreaBottom() {
    // only whole rows, no row that is cut off at the lower edge
    float room = lay.listBottom - ListAreaTop();
    if (g_mode == MODE_MAIN)
        room += 2 + lay.pitch - lay.rowH;  // the same as in BuildLeft
    return ListAreaTop() + std::floor(room / RowStep()) * RowStep();
}
static float ContentHeight() {
    int rows = (int)g_rows.size();
    if (g_mode == MODE_MAIN)
        rows = ((int)g_left.size() + lay.cols - 1) / lay.cols;
    return rows * RowStep();
}
static float MaxScroll() {
    if (g_mode == MODE_MAIN && !g_longList)
        return 0;
    return std::max(0.0f, ContentHeight() - (ListAreaBottom() - ListAreaTop()));
}
static void ClampScroll() {
    g_scroll = std::clamp(g_scroll, 0.0f, MaxScroll());
}

static void EnsureRowVisible(int i) {
    const float step = RowStep(), vis = ListAreaBottom() - ListAreaTop();
    float top = (g_mode == MODE_MAIN ? i / lay.cols : i) * step;
    if (top < g_scroll)
        g_scroll = top;
    if (top + step > g_scroll + vis)
        g_scroll = top + step - vis;
    ClampScroll();
}

static bool RowSelectable(int i) {
    return i >= 0 && i < (int)g_rows.size() && !g_rows[i].header;
}

// ---------------------------------------------------------------------------
// Popup (shutdown menu, recent items, added folders)
// ---------------------------------------------------------------------------
struct PopItem {
    std::wstring text;
    wchar_t glyph = 0;
    std::wstring iconParsing;
    bool sep = false;
    int id = 0;
    float top = 0, h = 0;
};
enum PopKind { POP_NONE, POP_POWER, POP_RECENT, POP_FOLDERS };

// The small menu that an entry of the right column opens
static int PopOf(const RightDef& d) {
    return d.kind == RK_RECENT    ? POP_RECENT
           : d.kind == RK_FOLDERS ? POP_FOLDERS
                                  : POP_NONE;
}
static int PopOfRow(int row) {
    return row >= 0 && row < (int)g_right.size() ? PopOf(g_right[row])
                                                 : POP_NONE;
}

static std::vector<PopItem> g_pop;
static int g_popKind = POP_NONE;
static int g_popHot = -1;
static bool g_popByKeys = false;  // g_popHot was chosen with the keyboard
// Opened with a click or a key, not just because the mouse rests on its button.
// Only OpenPopup sets this, so it always belongs to the menu that is open now.
static bool g_popOnPurpose = false;
static LPARAM g_popMouseAt = -1;  // last position of the mouse there
static int g_popRow = -1;         // the row on the right this menu belongs to
static float g_popW = 150, g_popH = 100;
static const float kPopPad = 6, kPopRow = 26;

static float FlyoutHeight(size_t rows) {
    return 2 * kPopPad + kPopRow * rows;
}

static void ClosePopup() {
    if (g_popKind == POP_NONE)
        return;
    g_popKind = POP_NONE;
    g_popHot = -1;
    if (g_press.window == g_popup)
        g_press = {};
    ShowWindow(g_popup, SW_HIDE);
    InvalidateRect(g_main, nullptr, FALSE);
}

static void ShowTip(const std::wstring& text, float cy);
static void EndSlide();

static void OpenPopup(int kind,
                      std::vector<PopItem> items,
                      RECT anchor,
                      bool rightOf,
                      bool onPurpose) {
    EndSlide();
    ShowTip(L"", 0);
    if (g_press.window == g_popup)  // its rows are others now
        g_press = {};
    g_pop = std::move(items);
    g_popKind = kind;
    g_popHot = -1;
    g_popByKeys = false;
    g_popOnPurpose = onPurpose;
    g_popMouseAt = -1;
    // The small menus have the margins and lines of the big one. The last row
    // is level with "Shut down", the first one with the entry it belongs to.
    const float pad = kind == POP_POWER ? 10 : kPopPad;
    float y = pad, maxText = 0;
    for (auto& it : g_pop) {
        it.top = y;
        it.h = it.sep ? 9.0f : kPopRow;
        y += it.h;
        if (!it.sep)
            maxText = std::max(maxText, TextWidth(it.text, TextFmt()));
    }
    g_popH = y + pad;
    g_popW = std::max(150.0f, std::ceil(maxText) + 71);
    int pw = (int)std::ceil(g_popW * g_scale),
        ph = (int)std::ceil(g_popH * g_scale);
    HMONITOR mon = MonitorFromRect(&anchor, MONITOR_DEFAULTTONEAREST);
    MONITORINFO mi{sizeof(mi)};
    GetMonitorInfoW(mon, &mi);
    int x, yy;
    if (rightOf) {  // to the right of the anchor, bottom-aligned with it
        x = anchor.right;
        yy = anchor.bottom - ph;
    } else {  // to the right, top-aligned (cascading submenu)
        x = anchor.right;
        yy = anchor.top;
        yy = std::min(yy, (int)Box{0, 0, lay.w, lay.h}.OnScreen().bottom -
                              ph);  // not below the menu
    }
    if (x + pw > mi.rcWork.right)
        x = anchor.left - pw;
    if (yy + ph > mi.rcWork.bottom)
        yy = mi.rcWork.bottom - ph;
    if (yy < mi.rcWork.top)
        yy = mi.rcWork.top;
    g_sPopup.shade = ShadeFor({x, yy, x + pw, yy + ph});
    SetWindowPos(g_popup, HWND_TOPMOST, x, yy, pw, ph,
                 SWP_NOACTIVATE | SWP_SHOWWINDOW);
    InvalidateRect(g_popup, nullptr, FALSE);
    InvalidateRect(g_main, nullptr, FALSE);
}

// ---------------------------------------------------------------------------
// User picture window (layered, sticks out above the menu)
// ---------------------------------------------------------------------------
static const float kPicWin = 76;

static float PicSize() {
    return lay.picD + (g_hotZone == Z_PIC ? 4 : 0);
}  // a little larger under the mouse

static RECT PicPlace(const RECT& menu) {
    const int size = (int)std::ceil(kPicWin * g_scale);
    const LONG x = menu.left + (LONG)std::lround(lay.picX * g_scale) - size / 2,
               y = menu.top + (LONG)std::lround(lay.picY * g_scale) - size / 2;
    return {x, y, x + size, y + size};
}

static void RenderPic() {
    if (!g_pic || !IsWindowVisible(g_main) || lay.picInside)
        return;
    int sz = (int)std::ceil(kPicWin * g_scale);
    const float picD = PicSize();
    HDC screen = GetDC(nullptr);
    HDC mem = CreateCompatibleDC(screen);
    BITMAPINFO bi{};
    bi.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
    bi.bmiHeader.biWidth = sz;
    bi.bmiHeader.biHeight = -sz;
    bi.bmiHeader.biPlanes = 1;
    bi.bmiHeader.biBitCount = 32;
    void* bits = nullptr;
    HBITMAP dib =
        CreateDIBSection(screen, &bi, DIB_RGB_COLORS, &bits, nullptr, 0);
    if (!dib) {
        DeleteDC(mem);
        ReleaseDC(nullptr, screen);
        return;
    }
    HGDIOBJ old = SelectObject(mem, dib);
    memset(bits, 0, (size_t)sz * sz * 4);

    CP<ID2D1DCRenderTarget> rt;
    auto props = D2D1::RenderTargetProperties(
        D2D1_RENDER_TARGET_TYPE_SOFTWARE,
        D2D1::PixelFormat(DXGI_FORMAT_B8G8R8A8_UNORM,
                          D2D1_ALPHA_MODE_PREMULTIPLIED),
        96.0f * g_scale, 96.0f * g_scale);
    if (SUCCEEDED(g_d2d->CreateDCRenderTarget(&props, rt.put()))) {
        RECT rc = {0, 0, sz, sz};
        rt->BindDC(mem, &rc);
        rt->BeginDraw();
        rt->Clear(D2D1::ColorF(0, 0, 0, 0));
        float c = kPicWin / 2;
        auto draw = [&](const IconPtr& img, float size, bool circle) {
            if (!img)
                return;
            CP<ID2D1Bitmap> b;
            auto bp = D2D1::BitmapProperties(D2D1::PixelFormat(
                DXGI_FORMAT_B8G8R8A8_UNORM, D2D1_ALPHA_MODE_PREMULTIPLIED));
            if (FAILED(rt->CreateBitmap(D2D1::SizeU(img->w, img->h),
                                        img->px.data(), img->w * 4, bp,
                                        b.put())))
                return;
            D2D1_RECT_F dst = D2D1::RectF(c - size / 2, c - size / 2,
                                          c + size / 2, c + size / 2);
            if (circle) {
                CP<ID2D1BitmapBrush> bb;
                rt->CreateBitmapBrush(b.get(), bb.put());
                if (!bb)
                    return;
                // the bitmap is 96 dpi, so its size in DIPs equals its pixel
                // size
                bb->SetTransform(
                    D2D1::Matrix3x2F::Scale(size / (float)img->w,
                                            size / (float)img->h) *
                    D2D1::Matrix3x2F::Translation(dst.left, dst.top));
                bb->SetInterpolationMode(D2D1_BITMAP_INTERPOLATION_MODE_LINEAR);
                rt->FillEllipse(
                    D2D1::Ellipse(D2D1::Point2F(c, c), size / 2, size / 2),
                    bb.get());
            } else {
                rt->DrawBitmap(b.get(), dst, 1.0f,
                               D2D1_BITMAP_INTERPOLATION_MODE_LINEAR);
            }
        };
        if (g_picHover && g_picHoverIcon) {
            draw(g_picHoverIcon, 64, false);
        } else if (g_set.userPicture == PIC_NONE) {
            // nothing: fully transparent, so clicks go through as well
        } else {
            {  // a soft shadow, so it stands out from bright windows as well
                const float r = c, edge = picD / 2 / r;
                D2D1_GRADIENT_STOP stops[] = {{0, Col(0, 0.3f)},
                                              {edge - 0.05f, Col(0, 0.3f)},
                                              {edge + 0.07f, Col(0, 0.1f)},
                                              {1, Col(0, 0)}};
                CP<ID2D1GradientStopCollection> list;
                CP<ID2D1RadialGradientBrush> shadow;
                rt->CreateGradientStopCollection(stops, ARRAYSIZE(stops),
                                                 list.put());
                if (list)
                    rt->CreateRadialGradientBrush(
                        D2D1::RadialGradientBrushProperties(
                            D2D1::Point2F(c, c + 1), D2D1::Point2F(0, 0), r - 1,
                            r - 1),
                        list.get(), shadow.put());
                if (shadow)
                    rt->FillEllipse(
                        D2D1::Ellipse(D2D1::Point2F(c, c + 1), r - 1, r - 1),
                        shadow.get());
            }
            if (g_ui && g_ui->userPic) {
                draw(g_ui->userPic, picD, true);
            } else {
                CP<ID2D1SolidColorBrush> b;
                if (SUCCEEDED(
                        rt->CreateSolidColorBrush(Col(0xFAFAFA), b.put())))
                    rt->FillEllipse(
                        D2D1::Ellipse(D2D1::Point2F(c, c), picD / 2, picD / 2),
                        b.get());
            }
        }
        rt->EndDraw();
    }
    RECT rc;
    GetWindowRect(g_main, &rc);
    rc = PicPlace(rc);
    POINT pos = {rc.left, rc.top};
    SIZE size = {sz, sz};
    POINT src = {0, 0};
    BLENDFUNCTION bf = {AC_SRC_OVER, 0, 255, AC_SRC_ALPHA};
    UpdateLayeredWindow(g_pic, screen, &pos, &size, mem, &src, 0, &bf,
                        ULW_ALPHA);
    SelectObject(mem, old);
    DeleteObject(dib);
    DeleteDC(mem);
    ReleaseDC(nullptr, screen);
}

static void SetPicHover(bool on, const IconPtr& icon) {
    if (on == g_picHover && icon == g_picHoverIcon)
        return;
    g_picHover = on;
    g_picHoverIcon = icon;
    RenderPic();
}

// ---------------------------------------------------------------------------
// Main window: hit testing
// ---------------------------------------------------------------------------
static Box Scrolled(Box b) {
    b.y0 -= g_scroll;
    b.y1 -= g_scroll;
    return b;
}
// The place of app i in the list as it is shown when nothing is being dragged.
static Box LeftBox(int i) {
    int own = OwnRows();
    return Scrolled(ItemBox(i, own, own < (int)g_left.size()));
}

static void HitTest(float x, float y, int& zone, int& idx, int& part) {
    zone = Z_NONE;
    idx = -1;
    part = 0;
    if (lay.search.Has(x, y, 1)) {
        zone = Z_SEARCH;
        return;
    }
    if (lay.power.Has(x, y)) {
        zone = Z_POWER;
        part = x >= lay.powerSplit ? 1 : 0;
        return;
    }
    if (lay.picInside && g_set.userPicture != PIC_NONE &&
        std::hypot(x - lay.picX, y - lay.picY) <= lay.picD / 2) {
        zone = Z_PIC;
        return;
    }
    if (x >= lay.listX0 && x <= lay.listX1) {
        if (lay.all.Has(x, y)) {
            zone = Z_LEFTBOTTOM;
            return;
        }
        const bool inArea = y >= ListAreaTop() && y < ListAreaBottom();
        if (g_mode != MODE_SEARCH && inArea && MaxScroll() > 0 &&
            x >= lay.treeX1) {
            zone = Z_SCROLL;
            return;
        }
        if (g_mode == MODE_MAIN) {
            for (int i = 0; i < (int)g_left.size(); i++) {
                if (g_longList && !inArea)
                    break;
                Box b = LeftBox(i);
                if (x >= b.x0 && x <= b.x1 && y >= b.y0 &&
                    y < b.y0 + lay.pitch) {
                    zone = Z_LEFT;
                    idx = i;
                    return;
                }
            }
        } else if (inArea) {
            int i = (int)std::floor((y - ListAreaTop() + g_scroll) / kSmallRow);
            if (RowSelectable(i)) {
                zone = Z_LEFT;
                idx = i;
            }
        }
        return;
    }
    if (x >= lay.rightX0 && x <= lay.rightX1 && g_ui) {
        const float half = lay.rightHalf;
        for (size_t i = 0; i < lay.rightCY.size(); i++) {
            if (y >= lay.rightCY[i] - half && y < lay.rightCY[i] + half) {
                zone = Z_RIGHT;
                idx = (int)i;
                return;
            }
        }
    }
}

// ---------------------------------------------------------------------------
// Main window: painting
// ---------------------------------------------------------------------------
static int IconPx(float dip) {
    return (int)std::lround(dip * g_scale);
}

// ---------------------------------------------------------------------------
// Effects that work with every design
// ---------------------------------------------------------------------------
// The strongest color of an icon, as 0xRRGGBB: the hue that covers most of it.
static uint32_t IconTone(IconImg& img) {
    if (img.tone >= 0)
        return (uint32_t)img.tone;
    struct Bin {
        float weight = 0, c[3] = {};
    } bins[18];
    int step = std::max(1, std::max(img.w, img.h) / 32);
    for (int y = 0; y < img.h; y += step)
        for (int x = 0; x < img.w; x += step) {
            uint32_t p = img.px[(size_t)y * img.w + x], a = p >> 24;
            if (a < 128)
                continue;
            float r = std::min(1.0f, ((p >> 16) & 255) / (float)a),
                  g = std::min(1.0f, ((p >> 8) & 255) / (float)a),
                  b = std::min(1.0f, (p & 255) / (float)a);
            float hi = std::max({r, g, b}), d = hi - std::min({r, g, b});
            if (hi < 0.3f || d < 0.3f * hi)
                continue;
            float hue = hi == r   ? (g - b) / d
                        : hi == g ? 2 + (b - r) / d
                                  : 4 + (r - g) / d;  // -1 .. 5
            float weight = d;                         // saturation x brightness
            auto& bin = bins[(int)((hue + 1) * 3) % 18];
            bin.weight += weight;
            bin.c[0] += r * weight;
            bin.c[1] += g * weight;
            bin.c[2] += b * weight;
        }
    auto* best = std::max_element(
        bins, bins + 18, [](auto& a, auto& b) { return a.weight < b.weight; });
    img.tone = 0x7D8798;  // a grey icon
    if (best->weight > 1)
        img.tone = (int64_t)std::lround(best->c[0] / best->weight * 255) << 16 |
                   (int64_t)std::lround(best->c[1] / best->weight * 255) << 8 |
                   std::lround(best->c[2] / best->weight * 255);
    return (uint32_t)img.tone;
}

static IconPtr GreyIcon(const IconPtr& img) {
    if (!img || img->grey)
        return img ? img->grey : nullptr;
    auto g = std::make_shared<IconImg>(IconImg{img->w, img->h, img->px});
    for (auto& p : g->px) {
        float a = (p >> 24) / 255.0f;
        float v = (0.2126f * ((p >> 16) & 255) + 0.7152f * ((p >> 8) & 255) +
                   0.0722f * (p & 255)) /
                  255.0f;
        v = std::clamp(((v - 0.5f * a) * 1.06f + 0.5f * a) * 1.08f, 0.0f, a) *
            0.92f;
        uint32_t c = (uint32_t)std::lround(v * 255);
        p = (uint32_t)std::lround(a * 0.92f * 255) << 24 | c << 16 | c << 8 | c;
    }
    return img->grey = g;
}

// A purely white icon cannot be seen in a light menu, a purely black one not in
// a dark one. Windows has a second version of these icons, but only shows it
// itself: it is the inverted one.
static IconPtr VisibleIcon(const IconPtr& img) {
    if (!img)
        return img;
    if (img->plain < 0) {
        size_t all = 0, white = 0, black = 0;
        for (uint32_t p : img->px) {
            uint32_t a = p >> 24, r = (p >> 16) & 255, g = (p >> 8) & 255,
                     b = p & 255;
            if (a < 200)
                continue;
            all++;
            white += std::min({r, g, b}) * 255 / a > 225;
            black += std::max({r, g, b}) * 255 / a < 45;
        }
        img->plain = !all                      ? 0
                     : white * 100 >= all * 97 ? 1
                     : black * 100 >= all * 97 ? 2
                                               : 0;
    }
    if (img->plain != (g_dark ? 2 : 1))
        return img;
    if (!img->inverted) {
        img->inverted =
            std::make_shared<IconImg>(IconImg{img->w, img->h, img->px});
        for (auto& p : img->inverted->px) {
            uint32_t a = p >> 24;
            auto turn = [&](int shift) {
                return (a - std::min(a, (p >> shift) & 255)) << shift;
            };
            p = a << 24 | turn(16) | turn(8) | turn(0);
        }
    }
    return img->inverted;
}

static void PaintAppIcon(Surface& s,
                         const IconPtr& img,
                         float x,
                         float y,
                         float size,
                         bool hot) {
    const IconPtr icon = VisibleIcon(img);
    s.Icon((g_set.effects & FX_MONO) && !hot ? GreyIcon(icon) : icon, x, y,
           size);
}

static D2D1_COLOR_F AppText(bool hot) {
    if (!(g_set.effects & FX_MONO) || hot)
        return T.text;
    return Col(g_dark ? 0xFFFFFF : 0x000000, g_dark ? 0.84f : 0.8f);
}

// The glow behind the app under the mouse: r, g, b, x, y. It glides from one to
// the next.
static const int kGlowTimer = 4;
static const float kGlowMs = 280;
struct Glow {
    bool on = false, moving = false;
    std::array<float, 5> from, to, now;
    std::chrono::steady_clock::time_point start;
};
static Glow g_glow;
static float g_lightX = 120, g_lightY = 0;  // where the mouse lights the edge

static bool WindowsAnimates() {
    BOOL on = TRUE;
    SystemParametersInfoW(SPI_GETCLIENTAREAANIMATION, 0, &on, 0);
    return on;
}

// Which app glows, and how far the glide has come.
static void StepGlow() {
    std::wstring app;
    float x = lay.listX0 + 25, y = 0, size = 16;
    if (g_mode == MODE_MAIN) {
        int i = g_hotZone == Z_LEFT ? g_hotIdx : g_glow.on ? -1 : 0;
        if (i >= 0 && i < (int)g_left.size()) {
            Box b = LeftBox(i);
            app = g_left[i].e.parsing;
            size = AppIconSize();
            y = b.CY();
            if (lay.cols > 1)
                x = b.CX();
        }
    } else if (g_hotZone == Z_LEFT && RowSelectable(g_hotIdx) &&
               !g_rows[g_hotIdx].glyph) {
        auto& r = g_rows[g_hotIdx];
        app = r.iconSrc.empty() ? r.e.parsing : r.iconSrc;
        y = ListAreaTop() + g_hotIdx * kSmallRow - g_scroll + kSmallRow / 2;
    }
    if (IconPtr icon = app.empty() ? nullptr : GetIcon(app, IconPx(size))) {
        uint32_t c = IconTone(*icon);
        float rgb[3] = {((c >> 16) & 255) / 255.0f, ((c >> 8) & 255) / 255.0f,
                        (c & 255) / 255.0f};
        // the text above it has to stay readable
        float lum = 0.2126f * rgb[0] + 0.7152f * rgb[1] + 0.0722f * rgb[2];
        for (float& v : rgb) {
            if (g_dark && lum > 0.45f)
                v *= 0.45f / lum;
            if (!g_dark && lum < 0.6f)
                v += (1 - v) * (0.6f - lum) / (1 - lum);
        }
        std::array<float, 5> to = {rgb[0], rgb[1], rgb[2], x, y};
        if (!g_glow.on || to != g_glow.to) {
            g_glow.from = g_glow.on ? g_glow.now : to;
            g_glow.moving = g_glow.on && WindowsAnimates();
            g_glow.to = g_glow.now = to;
            g_glow.on = true;
            g_glow.start = std::chrono::steady_clock::now();
            if (g_glow.moving)
                SetTimer(g_main, kGlowTimer, USER_TIMER_MINIMUM, nullptr);
        }
    }
    if (!g_glow.moving)
        return;
    float t = std::chrono::duration<float, std::milli>(
                  std::chrono::steady_clock::now() - g_glow.start)
                  .count() /
              kGlowMs;
    if (t >= 1) {
        t = 1;
        g_glow.moving = false;
        KillTimer(g_main, kGlowTimer);
    }
    float e = 1 - (1 - t) * (1 - t) * (1 - t);
    for (int k = 0; k < 5; k++)
        g_glow.now[k] = g_glow.from[k] + (g_glow.to[k] - g_glow.from[k]) * e;
}

static void PaintEffects(Surface& s) {
    if (!(g_set.effects & (FX_GLOW | FX_EDGE)))
        return;
    std::vector<Box> all = {{0, 0, s.w / g_scale, s.h / g_scale}};
    const auto& panes = lay.panes.empty() ? all : lay.panes;
    const float r = lay.panes.empty()
                        ? 0
                        : 8;  // a normal window is rounded by Windows itself
    auto radial = [&](float x, float y, float rx, float ry,
                      std::initializer_list<D2D1_GRADIENT_STOP> stops) {
        CP<ID2D1GradientStopCollection> sc;
        CP<ID2D1RadialGradientBrush> b;
        if (SUCCEEDED(s.rt->CreateGradientStopCollection(
                stops.begin(), (UINT32)stops.size(), D2D1_GAMMA_2_2,
                D2D1_EXTEND_MODE_CLAMP, sc.put())))
            s.rt->CreateRadialGradientBrush(
                D2D1::RadialGradientBrushProperties({x, y}, {0, 0}, rx, ry),
                D2D1::BrushProperties(), sc.get(), b.put());
        return b;
    };
    auto fill = [&](const CP<ID2D1RadialGradientBrush>& b) {
        if (!b)
            return;
        for (auto& p : panes)
            s.rt->FillRoundedRectangle(
                D2D1::RoundedRect(D2D1::RectF(p.x0, p.y0, p.x1, p.y1), r, r),
                b.get());
    };
    if (g_set.effects & FX_GLOW) {
        StepGlow();
        if (g_glow.on) {
            auto& n = g_glow.now;
            float k = g_dark ? 1.0f : 0.8f;
            auto c = [&](float a) {
                return D2D1::ColorF(n[0], n[1], n[2], a * k);
            };
            fill(radial(n[3], n[4], 330, 250,
                        {{0, c(0.80f)}, {0.46f, c(0.32f)}, {1, c(0)}}));
        }
    }
    if (g_set.effects & FX_EDGE) {
        auto light = [](float a) { return Col(0xFFFFFF, a); };
        const float x = g_lightX, y = g_lightY, px = 1 / g_scale;
        fill(radial(x, y, 240, 240,
                    {{0, light(g_dark ? 0.12f : 0.4f)}, {1, light(0)}}));
        auto margin = radial(x, y, 230, 230,
                             {{0, light(1)},
                              {0.42f, light(0.45f)},
                              {0.78f, light(0)},
                              {1, light(0)}});
        auto far_ =
            radial(lay.w - x, lay.h - y, 200, 200,
                   {{0, light(0.62f)}, {0.8f, light(0)}, {1, light(0)}});
        for (auto& p : panes) {
            s.Stroke(p.x0 + px / 2, p.y0 + px / 2, p.x1 - px / 2, p.y1 - px / 2,
                     Col(g_dark ? 0xFFFFFF : 0x000000, g_dark ? 0.10f : 0.16f),
                     8, px);
            auto rr = D2D1::RoundedRect(D2D1::RectF(p.x0 + 0.75f, p.y0 + 0.75f,
                                                    p.x1 - 0.75f, p.y1 - 0.75f),
                                        7.25f, 7.25f);
            if (far_)
                s.rt->DrawRoundedRectangle(rr, far_.get(), 1.5f);
            if (margin)
                s.rt->DrawRoundedRectangle(rr, margin.get(), 1.5f);
        }
    }
}

// ---------------------------------------------------------------------------
// The parts of the menu
// ---------------------------------------------------------------------------
static D2D1_COLOR_F SoftSep() {
    return Col(g_dark ? 0xFFFFFF : 0x000000, 0.13f);
}

static void PaintScrollBar(Surface& s) {
    if (MaxScroll() <= 0)
        return;
    float top = ListAreaTop(), vis = ListAreaBottom() - top,
          total = ContentHeight();
    float th = std::max(24.0f, vis * vis / total);
    float ty = top + (vis - th) * (g_scroll / MaxScroll());
    bool hotSb = g_hotZone == Z_SCROLL || g_dragScroll;
    float w = hotSb ? 4.0f : 2.0f, cx = lay.treeX1 + 6;
    s.Fill(cx - w / 2, ty + 2, cx + w / 2, ty + th - 2, T.scroll, w / 2);
}

static void PaintApps(Surface& s) {
    // While dragging, the list is shown as it would be after dropping.
    std::vector<int> own, frequent;
    for (int i = 0; i < (int)g_left.size(); i++)
        (g_left[i].pinned ? own : frequent).push_back(i);
    if (g_dragActive && g_dragFrom >= 0 && g_dragTo >= 0) {
        std::erase(own, g_dragFrom);
        std::erase(frequent, g_dragFrom);
        own.insert(own.begin() + std::min(g_dragTo, (int)own.size()),
                   g_dragFrom);
    }
    const int count = (int)own.size();
    const float size = AppIconSize(), inset = 9, space = 11;
    const float top = ListAreaTop(), bottom = ListAreaBottom();
    auto item = [&](int i, int k) {
        auto& r = g_left[i];
        Box b = Scrolled(ItemBox(k, count, !frequent.empty()));
        if (g_longList && (b.y1 <= top || b.y0 >= bottom))
            return;
        bool hot = g_dragActive ? i == g_dragFrom
                                : (g_hotZone == Z_LEFT && g_hotIdx == i);
        if (hot) {
            s.Fill(b.x0, b.y0, b.x1, b.y1, T.hover, lay.radius);
        }
        IconPtr icon = GetIcon(r.e.parsing, IconPx(size));
        if (lay.cols > 1) {
            PaintAppIcon(s, icon, b.CX() - size / 2, b.y0 + 13, size, hot);
            s.Text(r.e.name, TextFmtCenter(), b.x0 + 2, b.y0 + 58, b.x1 - 2,
                   b.y0 + 80, AppText(hot));
            return;
        }
        PaintAppIcon(s, icon, b.x0 + inset, b.y0 + (lay.rowH - size) / 2, size,
                     hot);
        s.Text(r.e.name, TextFmt(), b.x0 + inset + size + space, b.y0 - 1,
               b.x1 - 8, b.y1 - 1, AppText(hot));
    };
    if (g_longList)
        s.rt->PushAxisAlignedClip(D2D1::RectF(0, top, lay.treeX1, bottom),
                                  D2D1_ANTIALIAS_MODE_ALIASED);
    int k = 0;
    for (int i : own)
        item(i, k++);
    for (int i : frequent)
        item(i, k++);
    if (g_longList) {
        s.rt->PopAxisAlignedClip();
        PaintScrollBar(s);
    }
    if (lay.softLines && lay.cols == 1 && !own.empty() && !frequent.empty())
        s.SoftLine(lay.listX0, lay.listX1,
                   lay.listTop + count * lay.pitch + lay.gap / 2, SoftSep());
    if (g_left.empty() && g_ui && !g_ui->apps.empty()) {
        float x = lay.listX0 + 17;
        s.Text(S->listEmpty, TextFmt(), x, lay.listTop + 4, lay.listX1 - 4,
               lay.listTop + 26, T.textDim);
        s.Text(S->listHint, TextFmt(), x, lay.listTop + 24, lay.listX1 - 4,
               lay.listTop + 46, T.textDim);
    }
}

// The tree of All Programs and the search results.
static void PaintRows(Surface& s) {
    float top = ListAreaTop(), bottom = ListAreaBottom();
    const bool tree = g_mode == MODE_ALL;
    // small icons are centered below the large ones, texts begin where they
    // always do
    const float iconX = lay.listX0 + 17, textX = lay.listX0 + 52,
                headX = lay.listX0 + 17;
    float rowRight = tree ? lay.treeX1 : lay.listX1;
    s.rt->PushAxisAlignedClip(D2D1::RectF(0, top, rowRight, bottom),
                              D2D1_ANTIALIAS_MODE_ALIASED);
    int first = std::max(0, (int)std::floor(g_scroll / kSmallRow));
    for (int i = first; i < (int)g_rows.size(); i++) {
        float y = top + i * kSmallRow - g_scroll;
        if (y > bottom)
            break;
        auto& r = g_rows[i];
        if (r.header) {
            s.Text(r.e.name, g_fmtHeader.get(), headX, y, rowRight - 6,
                   y + kSmallRow, T.textDim);
            continue;
        }
        bool hot = g_mode == MODE_SEARCH ? i == g_pick
                                         : g_hotZone == Z_LEFT && g_hotIdx == i;
        if (hot)
            s.Fill(lay.listX0, y + 1, rowRight, y + kSmallRow - 1, T.hover, 4);
        float indent = r.depth * 16.0f;
        if (r.glyph) {
            s.Glyph(r.glyph, g_fmtGlyph14.get(), iconX + 8 + indent,
                    y + kSmallRow / 2, T.glyph);
        } else {
            const std::wstring& iconSrc =
                r.iconSrc.empty() ? r.e.parsing : r.iconSrc;
            PaintAppIcon(s, GetIcon(iconSrc, IconPx(16)), iconX + indent, y + 3,
                         16, hot);
        }
        s.Text(r.e.name, TextFmt(), textX + indent, y - kTextUp, rowRight - 6,
               y + kSmallRow - kTextUp, AppText(hot));
    }
    if (g_mode == MODE_SEARCH && g_rows.empty() && !g_filesPending) {
        s.Text(S->noResults, TextFmt(), headX, top, lay.listX1 - 4, top + 30,
               T.textDim);
    }
    s.rt->PopAxisAlignedClip();
    if (tree)
        PaintScrollBar(s);
}

// "All Programs" / "Back" / "See more results"
static void PaintAllRow(Surface& s) {
    const Box& b = lay.all;
    bool hot = g_hotZone == Z_LEFTBOTTOM;
    if (hot)  // the line would sit right on the upper edge
        s.Fill(b.x0, b.y0, b.x1, b.y1, T.hover, lay.radius);
    else if (lay.softLines)
        s.SoftLine(b.x0, b.x1, (lay.listBottom + b.y0) / 2, SoftSep());
    float cy = b.CY(), gx = b.x0 + 25, tx = b.x0 + 52;
    auto color =
        hot ? T.text : Col(g_dark ? 0xFFFFFF : 0x000000, g_dark ? 0.78f : 0.7f);
    wchar_t glyph = g_mode == MODE_MAIN  ? 0xE76C
                    : g_mode == MODE_ALL ? 0xE76B
                                         : 0xE721;
    const wchar_t* text = g_mode == MODE_MAIN  ? S->allPrograms
                          : g_mode == MODE_ALL ? S->back
                                               : S->moreResults;
    s.Glyph(glyph, g_fmtGlyph10.get(), gx, cy, color);
    s.Text(text, TextFmt(), tx, b.y0 - kTextUp, b.x1 - 4, b.y1 - kTextUp,
           color);
}

static void PaintFolders(Surface& s) {
    if (!g_ui)
        return;
    const float x0 = lay.rightX0, x1 = lay.rightX1, half = lay.rightHalf;
    if (lay.divider > 0)
        s.SoftLineDown(lay.divider, lay.listTop, lay.h - lay.listTop,
                       SoftSep());
    if (lay.headLine > 0)
        s.SoftLine(lay.listX0, x1, lay.headLine, SoftSep());
    for (size_t i = 0; i < g_right.size() && i < lay.rightCY.size(); i++) {
        auto& rd = g_right[i];
        float cy = lay.rightCY[i];
        if (rd.sepBefore && lay.softLines &&
            i > 0) {  // in the middle of the gap, unless that is a wide one
            float above = lay.rightCY[i - 1] + half, below = cy - half;
            if (below - above < 70)
                s.SoftLine(x0, x1, (above + below) / 2, SoftSep());
        }
        const bool more = PopOf(rd) != POP_NONE;
        bool hot = (g_hotZone == Z_RIGHT && g_hotIdx == (int)i) ||
                   (more && g_popKind == PopOf(rd));
        if (hot) {
            s.Fill(x0, cy - half, x1, cy + half, T.hover, lay.radius);
        }
        if (lay.symbols) {
            s.Glyph(rd.glyph, g_fmtGlyph16.get(), (x0 + x1) / 2, cy, T.glyph);
            continue;
        }
        s.Glyph(rd.glyph, g_fmtGlyph16.get(), x0 + 18, cy, T.glyph);
        s.Text(rd.text, TextFmt(), x0 + 37, cy - 16 - kTextUp,
               x1 - (more ? 18 : 4), cy + 16 - kTextUp, T.text);
        if (more)
            s.Glyph(0xE76C, g_fmtGlyph10.get(), x1 - 12, cy, T.glyph);
    }
}

static D2D1_COLOR_F SysCol(int index) {
    const COLORREF c = GetSysColor(index);
    return Col(GetRValue(c) << 16 | GetGValue(c) << 8 | GetBValue(c));
}

static void PaintSearch(Surface& s) {
    const Box& b = lay.search;
    const bool beside = b.x0 > lay.listX0;  // the picture is to its left
    IDWriteTextFormat* fmt = TextFmt();
    float textX = b.x0 + (beside ? 38 : 52), boxRight = b.x1 - 14,
          caret = (b.y1 - b.y0 - 16) / 2;
    if (lay.panes.empty())
        s.Fill(b.x0, b.y0, b.x1, b.y1, Col(0x000000, g_dark ? 0.42f : 0.13f),
               lay.searchR);
    s.Glyph(0xE721, g_fmtGlyph14.get(), b.x0 + (beside ? 17 : 25), b.CY(),
            T.glyphDim);
    if (g_search.empty())
        s.Text(S->searchHint, fmt, textX, b.y0 - 1, boxRight, b.y1 - 1,
               T.textDim);
    float tw = TextWidth(g_search, fmt);
    float shift = std::max(0.0f, tw - (boxRight - textX - 2));
    s.rt->PushAxisAlignedClip(
        D2D1::RectF(textX - 3, b.y0 + 1, boxRight, b.y1 - 1),
        D2D1_ANTIALIAS_MODE_ALIASED);
    if (!g_search.empty()) {
        if (g_allMarked)
            s.Fill(textX - shift - 1, b.y0 + caret - 1, textX + tw - shift + 1,
                   b.y1 - caret + 1, SysCol(COLOR_HIGHLIGHT));
        s.br->SetColor(g_allMarked ? SysCol(COLOR_HIGHLIGHTTEXT) : T.text);
        CP<IDWriteTextLayout> l;
        g_dw->CreateTextLayout(g_search.c_str(), (UINT32)g_search.size(), fmt,
                               4000, b.y1 - b.y0, l.put());
        if (l) {
            l->SetTrimming(nullptr, nullptr);
            s.rt->DrawTextLayout(D2D1::Point2F(textX - shift, b.y0 - 1),
                                 l.get(), s.br.get());
        }
    }
    if (g_caretOn && !g_allMarked) {
        const float before =
            g_search.empty() ? 2.0f : 0.0f;  // not right at the hint
        float cx =
            std::round((textX + tw - shift - before) * g_scale) / g_scale;
        s.Fill(cx, b.y0 + caret, cx + 1.0f / g_scale, b.y1 - caret, T.text);
    }
    s.rt->PopAxisAlignedClip();
}

static void PaintPower(Surface& s) {
    const Box& b = lay.power;
    float cy = b.CY(), split = lay.powerSplit;
    bool hot = g_hotZone == Z_POWER || g_popKind == POP_POWER;
    if (split <= b.x0) {  // a mere symbol
        if (hot)
            s.Fill(b.x0, b.y0, b.x1, b.y1, T.hover,
                   std::min(lay.radius * 2, lay.searchR));
        s.Glyph(0xE7E8, g_fmtGlyph16.get(), b.CX(), cy, T.glyph);
        return;
    }
    if (hot) {
        // the part under the mouse looks like every other highlight, the other
        // one is fainter
        const bool arrow =
            (g_hotZone == Z_POWER && g_hotPart == 1) || g_popKind == POP_POWER;
        const auto rest =
            Col(g_dark ? 0xFFFFFF : 0x000000, g_dark ? 0.035f : 0.025f);
        s.Fill(arrow ? b.x0 : split, b.y0, arrow ? split : b.x1, b.y1, rest,
               lay.radius);
        s.Fill(arrow ? split : b.x0, b.y0, arrow ? b.x1 : split, b.y1, T.hover,
               lay.radius);
    }
    s.Glyph(0xE7E8, g_fmtGlyph16.get(), b.x0 + 18, cy, T.glyph);
    s.Text(S->shutdown, TextFmt(), b.x0 + 37, b.y0 - kTextUp, split - 3,
           b.y1 - kTextUp, T.text);
    s.Glyph(0xE76C, g_fmtGlyph10.get(), (split + b.x1) / 2, cy, T.glyph);
}

// The user picture of the designs that have it inside the menu.
static void PaintPicInside(Surface& s) {
    if (!lay.picInside || g_set.userPicture == PIC_NONE)
        return;
    static IconPtr shown;  // keeps its address taken, so the cached bitmap
                           // always belongs to it
    IconPtr pic = g_ui ? g_ui->userPic : nullptr;
    if (shown != pic) {
        s.Forget(shown);
        shown = pic;
    }
    const float d = PicSize(), r = d / 2;
    if (pic)
        s.Round(pic, lay.picX, lay.picY, d);
    else
        s.Fill(lay.picX - r, lay.picY - r, lay.picX + r, lay.picY + r,
               Col(0xFAFAFA), r);
    if (!g_dark)
        s.Stroke(lay.picX - r, lay.picY - r, lay.picX + r, lay.picY + r, T.sep,
                 r);  // a white picture on white
}

static void PaintMain() {
    Surface& s = g_sMain;
    if (!s.Begin())
        return;
    PaintBackground(s);
    PaintEffects(s);
    if (g_mode == MODE_MAIN)
        PaintApps(s);
    else
        PaintRows(s);
    PaintAllRow(s);
    PaintFolders(s);
    PaintSearch(s);
    PaintPower(s);
    PaintPicInside(s);
    s.End();
}

static void PaintPane(int k) {
    Surface& s = g_sPane[k];
    if (!s.Begin())
        return;
    PaintBackground(s);
    s.End();
}

// The name of a symbol, beside the menu in the narrow design.
static std::wstring g_tipText;

static void PaintTip() {
    Surface& s = g_sTip;
    if (!s.Begin())
        return;
    s.rt->Clear(ContentBackground(s));
    s.Text(g_tipText, TextFmtCenter(), 0, -1, s.w / g_scale, s.h / g_scale - 1,
           T.text);
    s.End();
}

static void ShowTip(const std::wstring& text, float cy) {
    if (text.empty() || !lay.symbols) {
        if (g_tipText.empty())
            return;
        g_tipText.clear();
        ShowWindow(g_tip, SW_HIDE);
        return;
    }
    g_tipText = text;
    int w = (int)std::ceil((TextWidth(text, TextFmt()) + 24) * g_scale),
        h = (int)std::ceil(30 * g_scale);
    RECT a = Box{lay.divider, cy - 15, lay.w + 4, cy + 15}.OnScreen();
    MONITORINFO mi{sizeof(mi)};
    GetMonitorInfoW(MonitorFromWindow(g_main, MONITOR_DEFAULTTONEAREST), &mi);
    int x = a.right + w > mi.rcWork.right ? a.left - w : a.right;
    g_sTip.shade = ShadeFor({x, a.top, x + w, a.top + h});
    SetWindowPos(g_tip, HWND_TOPMOST, x, a.top, w, h,
                 SWP_NOACTIVATE | SWP_SHOWWINDOW);
    InvalidateRect(g_tip, nullptr, FALSE);
}

static void PaintPopup() {
    Surface& s = g_sPopup;
    if (!s.Begin())
        return;
    s.rt->Clear(ContentBackground(s));
    const float side = 8, iconX = 26, textX = 45;
    for (size_t i = 0; i < g_pop.size(); i++) {
        auto& it = g_pop[i];
        if (it.sep) {
            s.SoftLine(side, g_popW - side, it.top + 4, SoftSep());
            continue;
        }
        if ((int)i == g_popHot)
            s.Fill(side, it.top, g_popW - side, it.top + it.h, T.hover,
                   lay.radius);
        float cy = it.top + it.h / 2;
        if (it.glyph)
            s.Glyph(it.glyph, g_fmtGlyph16.get(), iconX, cy, T.glyph);
        else if (!it.iconParsing.empty())
            s.Icon(GetIcon(it.iconParsing, IconPx(16)), iconX - 8, cy - 8, 16);
        s.Text(it.text, TextFmt(), textX, it.top, g_popW - 10, it.top + it.h,
               T.text);
    }
    s.End();
}

// ---------------------------------------------------------------------------
// Main window: behaviour
// ---------------------------------------------------------------------------
static void HideMenu();
static void DismissMenu();
static void SetMode(int m);

static void Invalidate() {
    if (g_main)
        InvalidateRect(g_main, nullptr, FALSE);
}

static void OpenPowerMenu(bool onPurpose) {
    std::vector<PopItem> it;
    // From harmless to final: first what concerns the user, then the PC. The
    // last row is the one beside the button.
    it.push_back({S->lock, 0xE72E, L"", false, PA_LOCK});
    it.push_back({S->switchUser, 0xE748, L"", false, PA_SWITCH});
    it.push_back({S->logoff, 0xE8D7, L"", false, PA_LOGOFF});
    it.push_back({L"", 0, L"", true, 0});
    it.push_back({S->sleep, 0xE708, L"", false, PA_SLEEP});
    if (IsPwrHibernateAllowed())
        it.push_back({S->hibernate, 0xE823, L"", false, PA_HIBERNATE});
    // a mere symbol only opens this menu, so shutting down has to be in it
    if (lay.powerSplit <= lay.power.x0)
        it.push_back({S->shutdown, 0xE7E8, L"", false, PA_SHUTDOWN});
    it.push_back({S->restart, 0xE777, L"", false, PA_RESTART});
    Box at = lay.power;
    bool up = at.CY() > lay.h / 2;
    at = {at.x0, 0, lay.w + 4, lay.h};  // beside the menu, not on top of it
    RECT a = at.OnScreen();
    OpenPopup(POP_POWER, std::move(it), a, up, onPurpose);
}

// The small menu of an entry in the right column
static void OpenRowMenu(int rightIdx, bool onPurpose) {
    const int kind = PopOfRow(rightIdx);
    std::vector<PopItem> it;
    if (kind == POP_FOLDERS) {
        for (auto& d : g_folders) {
            PopItem p;
            p.text = d.text;
            p.glyph = d.glyph;
            p.id = (int)it.size();
            it.push_back(p);
        }
    } else if (kind == POP_RECENT && g_ui) {
        const size_t most = 10;
        for (size_t i = 0; i < g_ui->recent.size() && i < most; i++) {
            PopItem p;
            p.text = g_ui->recent[i].name;
            p.iconParsing = g_ui->recent[i].parsing;
            p.id = (int)i;
            it.push_back(p);
        }
    }
    if (it.empty() || rightIdx >= (int)lay.rightCY.size()) {
        ClosePopup();  // another one may still be open
        return;
    }
    float cy = lay.rightCY[rightIdx];
    Box at = {lay.rightX0, cy - 19, lay.w + 4, cy + 16};
    RECT a = at.OnScreen();
    g_popRow = rightIdx;
    OpenPopup(kind, std::move(it), a, false, onPurpose);
}

// Shows the added folders, if they are in a flyout.
static bool OpenFolderFlyout() {
    for (int i = 0; i < (int)g_right.size(); i++)
        if (g_right[i].kind == RK_FOLDERS) {
            OpenRowMenu(i, true);
            return g_popKind == POP_FOLDERS;
        }
    return false;
}

static void PopupPick(int i) {
    if (i < 0 || i >= (int)g_pop.size() || g_pop[i].sep)
        return;
    int kind = g_popKind, id = g_pop[i].id;
    std::wstring path;
    if (kind == POP_RECENT)
        path = g_pop[i].iconParsing;
    else if (kind == POP_FOLDERS && id < (int)g_folders.size())
        path = g_folders[id].target;
    HideMenu();
    if (kind == POP_POWER)
        DoPower(id);
    else if (!path.empty())
        LaunchAsync(path);
}

static const Entry* HotEntry() {
    if (g_hotZone != Z_LEFT)
        return nullptr;
    if (g_mode == MODE_MAIN) {
        if (g_hotIdx >= 0 && g_hotIdx < (int)g_left.size())
            return &g_left[g_hotIdx].e;
        return nullptr;
    }
    if (RowSelectable(g_hotIdx) &&
        !(g_rows[g_hotIdx].node && g_rows[g_hotIdx].node->folder))
        return &g_rows[g_hotIdx].e;
    return nullptr;
}

static void ActivateHot(bool elevated = false) {
    KillTimer(g_main, 2);  // a click decides; a submenu it closes must not open
                           // again by itself
    switch (g_hotZone) {
        case Z_LEFT: {
            if (g_mode == MODE_ALL && RowSelectable(g_hotIdx) &&
                g_rows[g_hotIdx].node && g_rows[g_hotIdx].node->folder) {
                auto n = g_rows[g_hotIdx].node;
                n->expanded = !n->expanded;
                BuildAllRows();
                ClampScroll();
                // keep the folder hot and show its content
                for (int i = 0; i < (int)g_rows.size(); i++)
                    if (g_rows[i].node == n) {
                        g_hotIdx = i;
                        if (n->expanded)
                            EnsureRowVisible(
                                std::min<int>(i + (int)n->kids.size(),
                                              (int)g_rows.size() - 1));
                        EnsureRowVisible(i);
                    }
                Invalidate();
                return;
            }
            const Entry* e = HotEntry();
            if (!e)
                return;
            std::wstring target = e->parsing;
            HideMenu();
            LaunchAsync(target, elevated ? L"runas" : L"");
            return;
        }
        case Z_LEFTBOTTOM:
            if (g_mode == MODE_MAIN)
                SetMode(MODE_ALL);
            else if (g_mode == MODE_ALL)
                SetMode(MODE_MAIN);
            else {
                std::wstring q = g_search;
                HideMenu();
                wchar_t enc[1024];
                DWORD n = 1024;
                if (UrlEscapeW(q.c_str(), enc, &n,
                               URL_ESCAPE_SEGMENT_ONLY | URL_ESCAPE_PERCENT) !=
                    S_OK)
                    enc[0] = 0;
                LaunchAsync(std::wstring(L"search-ms:query=") + enc);
            }
            return;
        case Z_RIGHT: {
            if (!g_ui || g_hotIdx < 0 || g_hotIdx >= (int)g_right.size())
                return;
            auto& rd = g_right[g_hotIdx];
            if (const int pop = PopOf(rd); pop != POP_NONE) {
                if (g_popKind == pop)
                    ClosePopup();
                else
                    OpenRowMenu(g_hotIdx, true);
                return;
            }
            std::wstring t = rd.target;
            HideMenu();
            LaunchAsync(t);
            return;
        }
        case Z_PIC: {
            std::wstring target = KnownFolderPath(kFOLDERID_Profile);
            HideMenu();
            if (!target.empty())
                LaunchAsync(target);
            return;
        }
        case Z_POWER:
            if (g_hotPart == 1) {
                if (g_popKind == POP_POWER)
                    ClosePopup();
                else
                    OpenPowerMenu(true);
            } else {
                HideMenu();
                DoPower(PA_SHUTDOWN);
            }
            return;
    }
}

static void SetMode(int m) {
    g_mode = m;
    g_allMarked = false;
    g_scroll = 0;
    g_hotZone = Z_NONE;
    g_hotIdx = -1;
    if (m == MODE_ALL)
        BuildAllRows();
    if (m == MODE_SEARCH)
        BuildSearchRows();
    if (m == MODE_MAIN) {
        g_search.clear();
        BuildLeft();
    }
    ClosePopup();
    Invalidate();
}

static void DropMarked() {
    if (g_allMarked)
        g_search.clear();
}

static void Unmark() {
    if (std::exchange(g_allMarked, false))
        Invalidate();
}

static void OnSearchChanged() {
    g_allMarked = false;
    if (g_search.empty()) {
        SetMode(MODE_MAIN);
        return;
    }
    g_mode = MODE_SEARCH;
    g_scroll = 0;
    RequestFileSearch(TrimmedQuery());
    BuildSearchRows();
    g_hotZone = Z_NONE;
    g_hotIdx = g_pick = -1;
    for (int i = 0; i < (int)g_rows.size(); i++)
        if (RowSelectable(i)) {
            g_hotZone = Z_LEFT;
            g_hotIdx = g_pick = i;
            break;
        }
    ClosePopup();
    g_caretOn = true;
    Invalidate();
}

static bool TaskbarCentered();

// Left edge of the menu: in the middle or at the left, as set in Windows. Other
// mods move the icons away from the left without changing that setting, so then
// the menu opens at the Start button. The main taskbar keeps an invisible
// window at its place. On other screens only the setting counts.
static int MenuLeft(const RECT& work, int width) {
    if (TaskbarCentered())
        return (work.left + work.right - width) / 2;
    HWND bar = IsWindow(g_clickedTaskbar) ? g_clickedTaskbar : MainTaskbar();
    HWND start = IsTaskbar(bar, true)
                     ? FindWindowExW(bar, nullptr, L"Start", nullptr)
                     : nullptr;
    RECT rc;
    if (!start || !GetWindowRect(start, &rc) || rc.right <= rc.left ||
        rc.left - work.left <= 60 * g_scale || rc.right > work.right)
        return work.left;
    return std::max(work.left, std::min(rc.left, work.right - width));
}

static void PlaceMenu() {
    const MONITORINFO mi = MenuScreen();
    int w = (int)std::ceil(lay.w * g_scale),
        hgt = (int)std::ceil(lay.h * g_scale);
    const RECT area = MenuArea();
    int x = MenuLeft(area, w);
    int y = area.bottom - hgt;
    // taskbar at the top?
    if (mi.rcWork.top > mi.rcMonitor.top)
        y = area.top + (lay.picInside ? 0 : (int)std::ceil(30 * g_scale));
    SetWindowPos(g_main, HWND_TOPMOST, x, y, w, hgt, SWP_NOACTIVATE);
    g_sMain.place = {x, y, x + w, y + hgt};
    for (int k = 0; k < (int)lay.panes.size() && k < kPanes; k++) {
        RECT r = g_sPane[k].place = lay.panes[k].OnScreen();
        SetWindowPos(g_pane[k], g_main, r.left, r.top, r.right - r.left,
                     r.bottom - r.top, SWP_NOACTIVATE);
        InvalidateRect(g_pane[k], nullptr, FALSE);
    }
}

// The panes of the design "split" belong directly below the main window.
static void ShowPanes(bool show) {
    for (int k = 0; k < kPanes; k++) {
        if (show && k < (int)lay.panes.size()) {
            SetWindowPos(
                g_pane[k], g_main, 0, 0, 0, 0,
                SWP_NOACTIVATE | SWP_NOMOVE | SWP_NOSIZE | SWP_SHOWWINDOW);
            UpdateWindow(g_pane[k]);
        } else if (IsWindowVisible(g_pane[k])) {
            ShowWindow(g_pane[k], SW_HIDE);
        }
    }
}

// ----------------------------------------------------------------------------
// The effect "Slide". On its way the menu ends at the taskbar and gets taller
// with every picture of the screen, so nothing is ever drawn over the taskbar.
// Between two pictures all messages are handled as usual. A key or a click ends
// it at once, the click does nothing else (see UiThread).
// ----------------------------------------------------------------------------
static const float kSlideMs = 200;

static void SlideTo(float done) {
    const int down =
        (int)std::lround((1 - done) * (g_slide.edge - g_sMain.place.top));
    // All windows move at the same moment, or the panes of the design "split"
    // would fall behind.
    HDWP all = BeginDeferWindowPos(kPanes + 2);
    auto move = [&](HWND h, HWND above, RECT r, bool whole) {
        OffsetRect(&r, 0, down);
        const bool show = (whole ? r.bottom : r.top + 1) <= g_slide.edge;
        const LONG end = std::min(r.bottom, (LONG)g_slide.edge);
        if (all)
            all = DeferWindowPos(all, h, above, r.left, r.top, r.right - r.left,
                                 std::max(1L, end - r.top),
                                 SWP_NOACTIVATE |
                                     (show ? SWP_SHOWWINDOW : SWP_HIDEWINDOW) |
                                     (whole ? SWP_NOSIZE : 0));
    };
    move(g_main, HWND_TOPMOST, g_sMain.place, false);
    for (int k = 0; k < (int)lay.panes.size() && k < kPanes; k++)
        move(g_pane[k], g_main, g_sPane[k].place, false);
    if (!lay.picInside)
        move(g_pic, HWND_TOPMOST, PicPlace(g_sMain.place), true);
    if (all)
        EndDeferWindowPos(all);
    InvalidateRect(g_main, nullptr, FALSE);
    UpdateWindow(g_main);
    for (int k = 0; k < (int)lay.panes.size() && k < kPanes; k++) {
        InvalidateRect(g_pane[k], nullptr, FALSE);
        UpdateWindow(g_pane[k]);
    }
}

static void ShowPic() {
    const int size = (int)std::ceil(kPicWin * g_scale);
    if (!lay.picInside)
        SetWindowPos(g_pic, HWND_TOPMOST, 0, 0, size, size,
                     SWP_NOACTIVATE | SWP_SHOWWINDOW | SWP_NOMOVE);
    RenderPic();
}

static bool StartSlide() {
    const MONITORINFO mi = MenuScreen();
    if (!g_set.slide || !WindowsAnimates() ||
        mi.rcWork.top > mi.rcMonitor.top)  // the taskbar is at the top
        return false;
    g_slide = {true, std::chrono::steady_clock::now(), mi.rcWork.bottom, 0};
    SlideTo(0.1f);
    return true;
}

static void EndSlide() {
    if (!std::exchange(g_slide.on, false))
        return;
    PlaceMenu();
    ShowPanes(true);
    ShowPic();
    Invalidate();
    UpdateWindow(g_main);
}

static void StepSlide() {
    if (FAILED(DwmFlush()))  // waits for the next picture of the screen
        Sleep(10);
    if (!g_slide.frames++)
        g_slide.start = std::chrono::steady_clock::now();
    const float t = std::chrono::duration<float, std::milli>(
                        std::chrono::steady_clock::now() - g_slide.start)
                        .count() /
                    kSlideMs;
    if (t < 1) {
        SlideTo(1 - 0.9f * (1 - t) * (1 - t) * (1 - t));
        return;
    }
    EndSlide();
    Wh_Log(L"Slide: %d pictures", g_slide.frames);
}

// The list changed while the menu is open: it may need more or less room.
static void Relayout() {
    EndSlide();
    float oldH = lay.h;
    ComputeLayout();
    BuildLeft();
    if (g_mode == MODE_ALL)
        BuildAllRows();
    if (lay.h != oldH && IsWindowVisible(g_main)) {
        PlaceMenu();
        RenderPic();
    }
    Invalidate();
}

static void MoveListItem(int from, int to) {
    auto list = LoadPinned();
    if (from < 0 || from >= (int)list.size())
        return;
    to = std::clamp(to, 0, (int)list.size() - 1);
    if (to == from)
        return;
    Entry e = list[from];
    list.erase(list.begin() + from);
    list.insert(list.begin() + to, e);
    if (!SavedOrTold(SavePinned(list)))
        return;
    BuildLeft();
    g_hotZone = Z_LEFT;
    g_hotIdx = to;
    EnsureRowVisible(to);
    Invalidate();
}

// The address the most used apps have. An app added from All Programs has the
// one of its shortcut. Many shortcuts do not say which app they are, the Apps
// folder then has the app under the same name.
static std::wstring AppAddress(const Entry& e) {
    if (Lower(e.parsing).ends_with(L".lnk")) {
        const std::wstring id = LinkAppId(e.parsing);
        if (!id.empty())
            return L"shell:AppsFolder\\" + id;
        if (g_ui)
            for (auto& a : g_ui->apps)
                if (Lower(a.name) == Lower(e.name))
                    return a.parsing;
    }
    return e.parsing;
}

// The user does not want to see this app among the most used ones.
static bool HideFrequent(const Entry& e) {
    const std::wstring address = AppAddress(e);
    auto hidden = ReadLines(HiddenFile());
    for (auto& l : hidden)
        if (Lower(l) == Lower(address))
            return true;
    hidden.push_back(address);
    return SavedOrTold(WriteLines(HiddenFile(), hidden));
}

static bool Unhide(const Entry& e) {
    const std::unordered_set<std::wstring> ids = {
        Lower(e.parsing), Lower(e.appId), Lower(AppAddress(e))};
    auto hidden = ReadLines(HiddenFile());
    return !std::erase_if(hidden, [&](const std::wstring& l) {
        return ids.count(Lower(l)) > 0;
    }) || WriteLines(HiddenFile(), hidden);
}

// An app the user adds is wanted, even if it was once removed from the most
// used ones.
static void AddListItem(const Entry& e, int at) {
    auto list = LoadPinned();
    list.insert(list.begin() + std::clamp(at, 0, (int)list.size()), e);
    if (!SavedOrTold(SavePinned(list)))
        return;
    Unhide(e);
    if (g_mode == MODE_MAIN) {  // the rows move
        g_hotZone = Z_NONE;
        g_hotIdx = -1;
    }
    Relayout();
    if (g_mode == MODE_MAIN)
        EnsureRowVisible(std::clamp(at, 0, (int)list.size() - 1));
}

// Shows a menu and returns what was chosen, or 0. While it is open, the Start
// menu stays, no matter which window has the keyboard.
static int RunMenu(HMENU menu, int x, int y) {
    g_inModal = true;
    int cmd = TrackPopupMenuEx(menu, TPM_RETURNCMD | TPM_RIGHTBUTTON, x, y,
                               g_main, nullptr);
    g_inModal = false;
    PostMessageW(g_msgWnd, WM_CSM_MENUCLOSED, 0, 0);
    return cmd;
}

// Context menu with the shell's own entries plus add/remove/move
[[clang::no_destroy]] static CP<IContextMenu3> g_cm3;
[[clang::no_destroy]] static CP<IContextMenu2> g_cm2;

// On an app, or on an empty place of the list.
static void ShowContextMenu(int x, int y) {
    const Entry* hot = HotEntry();
    auto pinned = LoadPinned();
    std::vector<Entry> removed;
    if (g_mode == MODE_MAIN) {
        // On a small screen not all rows fit. An app that would stay out of
        // sight is not offered.
        const int rows = (int)g_left.size() - OwnRows();
        const bool all = (int)FrequentApps(pinned).size() <= rows;
        FrequentApps(pinned, &removed, all ? INT_MAX : rows);
    }
    if (!hot && (removed.empty() || g_hotZone != Z_NONE))
        return;
    if (g_mode == MODE_SEARCH && RowSelectable(g_hotIdx) &&
        g_rows[g_hotIdx].glyph)
        return;  // a setting
    Entry e = hot ? *hot : Entry{};
    bool inList =
        g_mode == MODE_MAIN && g_hotIdx >= 0 && g_hotIdx < (int)g_left.size();
    int pos = -1;
    for (int k = 0; k < (int)pinned.size() && pos < 0; k++)
        if (Lower(pinned[k].parsing) == Lower(e.parsing))
            pos = k;

    CP<IShellItem> si;
    CP<IContextMenu> cm;
    if (hot && SUCCEEDED(SHCreateItemFromParsingName(e.parsing.c_str(), nullptr,
                                                     IID_PPV_ARGS(si.put()))))
        si->BindToHandler(nullptr, kBHID_SFUIObject, IID_PPV_ARGS(cm.put()));
    HMENU menu = CreatePopupMenu();
    enum {
        ID_PIN = 0x7F01,
        ID_UNPIN,
        ID_UP,
        ID_DOWN,
        ID_HIDE,
        ID_BACK,  // + k: removed app k
        ID_FIRST = 1,
        ID_LAST = 0x7EFF
    };
    if (pos >= 0) {
        AppendMenuW(menu, MF_STRING, ID_UNPIN, S->unpin);
        if (inList) {
            AppendMenuW(menu, MF_STRING | (pos == 0 ? MF_GRAYED : 0), ID_UP,
                        S->moveUp);
            AppendMenuW(
                menu,
                MF_STRING | (pos + 1 >= (int)pinned.size() ? MF_GRAYED : 0),
                ID_DOWN, S->moveDown);
        }
    } else if (hot) {
        AppendMenuW(menu, MF_STRING, ID_PIN, S->pin);
        if (inList)
            AppendMenuW(menu, MF_STRING, ID_HIDE,
                        S->removeFromList);  // a most used app
    }
    if (!removed.empty()) {
        HMENU back = CreatePopupMenu();
        for (int k = 0; k < (int)removed.size(); k++) {
            std::wstring name;
            for (wchar_t c : removed[k].name)
                name += c == L'&' ? L"&&" : std::wstring(1, c);
            AppendMenuW(back, MF_STRING, ID_BACK + k, name.c_str());
        }
        AppendMenuW(menu, MF_POPUP, (UINT_PTR)back, S->bringBack);
    }
    if (cm) {
        AppendMenuW(menu, MF_SEPARATOR, 0, nullptr);
        cm->QueryContextMenu(menu, GetMenuItemCount(menu), ID_FIRST, ID_LAST,
                             CMF_NORMAL);
        // Windows' own "Pin to Start"/"Unpin from Start" act on the Windows 11
        // Start menu, which is not shown any more; next to our own entries they
        // only confuse.
        for (int k = GetMenuItemCount(menu) - 1; k >= 0; k--) {
            UINT id = GetMenuItemID(menu, k);
            if (id < ID_FIRST || id > ID_LAST)
                continue;
            wchar_t verb[128] = L"";
            if (FAILED(cm->GetCommandString(id - ID_FIRST, GCS_VERBW, nullptr,
                                            (LPSTR)verb, ARRAYSIZE(verb))))
                verb[0] = 0;
            std::wstring v = Lower(verb);
            if (v.find(L"startscreen") != std::wstring::npos ||
                v == L"pintostart" || v == L"unpinfromstart")
                DeleteMenu(menu, k, MF_BYPOSITION);
        }
        cm->QueryInterface(IID_PPV_ARGS(g_cm3.put()));
        cm->QueryInterface(IID_PPV_ARGS(g_cm2.put()));
    }
    int cmd = RunMenu(menu, x, y);
    g_cm3.reset();
    g_cm2.reset();
    if (cmd == ID_PIN) {  // added at the end; dragging puts it elsewhere
        AddListItem(e, (int)pinned.size());
    } else if (cmd == ID_HIDE) {
        if (HideFrequent(e)) {
            g_hotIdx = -1;
            Relayout();
        }
    } else if (cmd >= ID_BACK && cmd < ID_BACK + (int)removed.size()) {
        if (SavedOrTold(Unhide(removed[cmd - ID_BACK]))) {
            g_hotIdx = -1;
            Relayout();
        }
    } else if (cmd == ID_UNPIN) {
        pinned.erase(pinned.begin() + pos);
        // Hidden first, or it would come back right below the line. As long as
        // it is in the user's list, that changes nothing.
        const auto before = ReadLines(HiddenFile());
        if (g_set.fillTo > 0 && !HideFrequent(e)) {
            // told already
        } else if (SavedOrTold(SavePinned(pinned))) {
            if (inList)
                g_hotIdx = -1;
            Relayout();
        } else if (ReadLines(HiddenFile()) != before) {  // both or none
            WriteLines(HiddenFile(), before);
        }
    } else if (cmd == ID_UP || cmd == ID_DOWN) {
        MoveListItem(pos, cmd == ID_UP ? pos - 1 : pos + 1);
    } else if (cmd >= ID_FIRST && cmd <= ID_LAST && cm) {
        CMINVOKECOMMANDINFOEX ici{};
        ici.cbSize = sizeof(ici);
        ici.fMask = CMIC_MASK_UNICODE | CMIC_MASK_PTINVOKE | CMIC_MASK_ASYNCOK;
        ici.hwnd = g_main;
        ici.lpVerb = MAKEINTRESOURCEA(cmd - ID_FIRST);
        ici.lpVerbW = MAKEINTRESOURCEW(cmd - ID_FIRST);
        ici.nShow = SW_SHOWNORMAL;
        ici.ptInvoke = {x, y};
        HideMenu();
        cm->InvokeCommand((CMINVOKECOMMANDINFO*)&ici);
    }
    DestroyMenu(menu);
}

// ---------------------------------------------------------------------------
// Right-click in the right column: remove, move, add, bring back
// ---------------------------------------------------------------------------
static std::atomic<bool> g_picking{false};

// The folder dialog runs on a thread of its own, so the menu can close and
// keeps working. A real WINAPI function, like LaunchThread.
static DWORD WINAPI PickFolderThread(void*) {
    CoInitializeEx(nullptr, COINIT_APARTMENTTHREADED | COINIT_DISABLE_OLE1DDE);
    {
        static const GUID kCLSID_FileOpenDialog = {
            0xDC1C5A9C,
            0xE88A,
            0x4DDE,
            {0xA5, 0xA1, 0x60, 0xF8, 0x2A, 0x20, 0xAE, 0xF7}};
        CP<IFileOpenDialog> dlg;
        CP<IShellItem> item;
        HRESULT hr =
            CoCreateInstance(kCLSID_FileOpenDialog, nullptr,
                             CLSCTX_INPROC_SERVER, IID_PPV_ARGS(dlg.put()));
        if (SUCCEEDED(hr)) {
            dlg->SetOptions(FOS_PICKFOLDERS | FOS_FORCEFILESYSTEM |
                            FOS_PATHMUSTEXIST | FOS_NOCHANGEDIR);
            dlg->SetTitle(S->pickFolder);
            hr = dlg->Show(nullptr);
        }
        if (SUCCEEDED(hr) && SUCCEEDED(dlg->GetResult(item.put()))) {
            PWSTR path = nullptr;
            if (SUCCEEDED(item->GetDisplayName(SIGDN_FILESYSPATH, &path)) &&
                path) {
                auto* msg = new std::wstring(path);
                HWND w = g_msgWnd;
                if (!w || !PostMessageW(w, WM_CSM_ADDFOLDER, 0, (LPARAM)msg))
                    delete msg;
            }
            CoTaskMemFree(path);
        } else if (hr != HRESULT_FROM_WIN32(ERROR_CANCELLED)) {
            Wh_Log(L"Folder dialog failed 0x%08X", (unsigned)hr);
        }
    }
    CoUninitialize();
    g_picking = false;
    return 0;
}

static void PickFolder() {
    if (g_picking.exchange(true))
        return;  // one dialog is enough
    if (!StartJob(PickFolderThread, nullptr))
        g_picking = false;
}

static void UpdateHot(int zone, int idx, int part);
static void HotToPopup();

// A symbol as a picture for a context menu, in the color of the menu's text.
// Explorer's menus are dark when apps are, whatever the taskbar looks like.
static HBITMAP MenuGlyph(wchar_t glyph) {
    COLORREF color = GetSysColor(COLOR_MENUTEXT);
    HIGHCONTRASTW hc{sizeof(hc)};
    if (!SystemParametersInfoW(SPI_GETHIGHCONTRAST, sizeof(hc), &hc, 0) ||
        !(hc.dwFlags & HCF_HIGHCONTRASTON)) {
        DWORD light = 1, size = sizeof(light);
        RegGetValueW(HKEY_CURRENT_USER,
                     L"Software\\Microsoft\\Windows\\CurrentVersion\\Themes\\"
                     L"Personalize",
                     L"AppsUseLightTheme", RRF_RT_REG_DWORD, nullptr, &light,
                     &size);
        if (!light)
            color = RGB(255, 255, 255);
    }
    const int px = (int)std::lround(16 * g_scale);
    BITMAPINFO bi{};
    bi.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
    bi.bmiHeader.biWidth = px;
    bi.bmiHeader.biHeight = -px;
    bi.bmiHeader.biPlanes = 1;
    bi.bmiHeader.biBitCount = 32;
    void* bits = nullptr;
    HBITMAP dib =
        CreateDIBSection(nullptr, &bi, DIB_RGB_COLORS, &bits, nullptr, 0);
    if (!dib)
        return nullptr;
    HDC dc = CreateCompatibleDC(nullptr);
    HFONT font =
        CreateFontW(-px, 0, 0, 0, FW_NORMAL, FALSE, FALSE, FALSE,
                    DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
                    ANTIALIASED_QUALITY, DEFAULT_PITCH, g_glyphFont.c_str());
    HGDIOBJ oldDib = SelectObject(dc, dib), oldFont = SelectObject(dc, font);
    SetBkMode(dc, TRANSPARENT);
    SetTextColor(dc, RGB(255, 255, 255));
    RECT all{0, 0, px, px};
    DrawTextW(dc, &glyph, 1, &all,
              DT_CENTER | DT_VCENTER | DT_SINGLELINE | DT_NOPREFIX | DT_NOCLIP);
    GdiFlush();
    // white on black: the brightness is how much of the color belongs there
    for (uint32_t *p = (uint32_t*)bits, *end = p + px * px; p < end; p++) {
        const uint32_t a = *p & 255;
        *p = a << 24 | GetRValue(color) * a / 255 << 16 |
             GetGValue(color) * a / 255 << 8 | GetBValue(color) * a / 255;
    }
    SelectObject(dc, oldFont);
    SelectObject(dc, oldDib);
    DeleteObject(font);
    DeleteDC(dc);
    return dib;
}

// idx: the entry under the mouse, or -1 for a place without one. In the flyout
// it counts the folders there.
static void ShowFolderMenu(int idx, int x, int y, bool flyout = false) {
    if (!g_ui || g_ui->right.empty())
        return;
    auto lines = FolderLines();
    const auto& shown = flyout ? g_folders : g_right;
    const bool entry = idx >= 0 && idx < (int)shown.size() &&
                       shown[idx].line < (int)lines.size();
    const RightDef def = entry ? shown[idx] : RightDef{};
    const int at = entry ? def.line : -1;
    int to = idx;             // the place in the flyout after the change
    std::vector<int> places;  // of the folders there, in the file
    for (auto& f : g_folders)
        places.push_back(f.line);
    auto canMove = [&](int step) {
        return flyout ? idx + step >= 0 && idx + step < (int)shown.size()
                      : NextPlace(lines, at, step) >= 0;
    };
    // A folder more needs room in the column, or in the flyout. A full column
    // has room again as soon as the added folders share an entry there.
    const RECT work = MenuScreen().rcWork;
    const auto added = g_folders.empty()
                           ? std::count_if(lines.begin(), lines.end(), IsAdded)
                           : 0;
    const bool full = g_folders.empty()
                          ? lay.full && added < 1
                          : FlyoutHeight(g_folders.size() + 1) * g_scale >
                                work.bottom - work.top;
    enum {
        ID_OPEN = 1,
        ID_REMOVE,
        ID_UP,
        ID_DOWN,
        ID_ADD,
        ID_ICON,  // + k: icon k
        ID_BACK =
            ID_ICON + (int)std::size(kFolderIcons)  // + k: missing entry k
    };
    HMENU menu = CreatePopupMenu(), back = CreatePopupMenu();
    std::vector<HBITMAP> pictures;
    if (entry) {
        if (def.kind == RK_OPEN) {
            AppendMenuW(menu, MF_STRING, ID_OPEN, S->open);
            AppendMenuW(menu, MF_SEPARATOR, 0, nullptr);
        }
        if (def.id.empty()) {  // a folder the user added
            HMENU icons = CreatePopupMenu();
            for (int i = 0; i < (int)std::size(kFolderIcons); i++) {
                auto& k = kFolderIcons[i];
                AppendMenuW(icons, MF_STRING, ID_ICON + i,
                            S == &kDE ? k.de : k.en);
                if (HBITMAP picture = MenuGlyph(k.glyph)) {
                    pictures.push_back(picture);
                    MENUITEMINFOW info{sizeof(info), MIIM_BITMAP};
                    info.hbmpItem = picture;
                    SetMenuItemInfoW(icons, i, TRUE, &info);
                }
            }
            // the current one: checked, and bold as the picture covers the mark
            const int now = FolderIconOf(lines[at]);
            CheckMenuRadioItem(icons, 0, (int)std::size(kFolderIcons) - 1, now,
                               MF_BYPOSITION);
            SetMenuDefaultItem(icons, now, TRUE);
            AppendMenuW(menu, MF_POPUP, (UINT_PTR)icons, S->changeIcon);
        }
        if (def.kind != RK_FOLDERS)  // that would be all of them at once
            AppendMenuW(menu, MF_STRING, ID_REMOVE, S->unpin);
        AppendMenuW(menu, MF_STRING | (canMove(-1) ? 0 : MF_GRAYED), ID_UP,
                    S->moveUp);
        AppendMenuW(menu, MF_STRING | (canMove(1) ? 0 : MF_GRAYED), ID_DOWN,
                    S->moveDown);
        AppendMenuW(menu, MF_SEPARATOR, 0, nullptr);
    }
    std::vector<std::wstring> gone;
    for (auto& d : g_ui->right)
        if (!flyout && FolderShown(d.id) &&
            std::find(lines.begin(), lines.end(), d.id) == lines.end()) {
            AppendMenuW(back, MF_STRING, ID_BACK + gone.size(), d.text.c_str());
            gone.push_back(d.id);
        }
    AppendMenuW(menu, MF_STRING | (full ? MF_GRAYED : 0), ID_ADD, S->addFolder);
    if (flyout)
        DestroyMenu(back);
    else
        AppendMenuW(
            menu,
            MF_POPUP |
                (gone.empty() || (lay.full && added < 3) ? MF_GRAYED : 0),
            (UINT_PTR)back, S->bringBack);
    int cmd = RunMenu(menu, x, y);
    DestroyMenu(menu);  // together with its submenus
    for (HBITMAP picture : pictures)
        DeleteObject(picture);
    if (cmd == ID_OPEN) {
        HideMenu();
        LaunchAsync(def.target);
        return;
    }
    if (cmd == ID_ADD) {
        HideMenu();
        PickFolder();
        return;
    }
    const int step = cmd == ID_UP ? -1 : 1;
    if (cmd == ID_REMOVE) {
        lines.erase(lines.begin() + at);
    } else if ((cmd == ID_UP || cmd == ID_DOWN) && flyout) {
        // in the file, other entries may lie between the two
        to += step;
        if (to < 0 || to >= (int)places.size() ||
            places[to] >= (int)lines.size())
            return;
        std::swap(lines[at], lines[places[to]]);
    } else if (cmd == ID_UP || cmd == ID_DOWN) {
        MoveEntry(lines, at, step);
    } else if (cmd >= ID_ICON && cmd < ID_BACK) {
        SetFolderIcon(lines[at], cmd - ID_ICON);
    } else if (cmd >= ID_BACK && cmd < ID_BACK + (int)gone.size()) {
        InsertBuiltIn(lines, gone[cmd - ID_BACK]);
    } else {
        return;
    }
    if (!SavedOrTold(SaveFolders(lines)))
        return;
    // It stays open and shows the change, unless the menu was closed meanwhile.
    if (flyout && IsWindowVisible(g_main)) {
        const bool keys = g_popByKeys;
        Relayout();
        if (OpenFolderFlyout()) {
            HotToPopup();
            if (keys) {
                g_popHot = std::min(to, (int)g_pop.size() - 1);
                g_popByKeys = true;
            }
            return;
        }
    }
    ClosePopup();
    UpdateHot(Z_NONE, -1, 0);
    Relayout();
}

static void UpdateHot(int zone, int idx, int part) {
    if (g_mode == MODE_SEARCH && zone == Z_LEFT)
        g_pick = idx;
    if (zone == g_hotZone && idx == g_hotIdx && part == g_hotPart)
        return;
    const bool pic = (zone == Z_PIC) != (g_hotZone == Z_PIC);
    g_hotZone = zone;
    g_hotIdx = idx;
    g_hotPart = part;
    Invalidate();
    // picture: show the icon of the hovered right-column item
    if (zone == Z_RIGHT && g_ui && idx >= 0 && idx < (int)g_right.size()) {
        auto icon = GetIcon(g_right[idx].iconParsing, IconPx(64));
        SetPicHover(true, icon);
    } else {
        SetPicHover(false, nullptr);
    }
    if (pic)
        RenderPic();
    if (zone == Z_RIGHT && (g_popKind == POP_NONE || g_popKind == POP_POWER) &&
        idx >= 0 && g_ui && idx < (int)g_right.size() &&
        idx < (int)lay.rightCY.size())
        ShowTip(g_right[idx].text, lay.rightCY[idx]);
    else if (zone == Z_PIC && g_ui && !g_ui->right.empty() &&
             g_ui->right[0].id == L"user")
        ShowTip(g_ui->right[0].text, lay.picY);
    else
        ShowTip(L"", 0);
    // submenus open on hover
    KillTimer(g_main, 2);
    KillTimer(g_main, 3);
    const int wanted = zone == Z_POWER && part == 1 ? POP_POWER
                       : zone == Z_RIGHT            ? PopOfRow(idx)
                                                    : POP_NONE;
    if (wanted != POP_NONE && g_popKind != wanted)
        SetTimer(g_main, 2, 350, nullptr);
    else if (g_popKind != POP_NONE && wanted == POP_NONE)
        SetTimer(g_main, 3, 400,
                 nullptr);  // on another entry or an empty place
}

// The small menus also open by themselves when the mouse rests on their button.
// Then the keyboard stays where it was: while the user searches, the arrow keys
// and Enter belong to the results, and they never get to "Shut down".
static bool PopupHasKeys() {
    return g_popKind != POP_NONE &&
           (g_popOnPurpose ||
            (g_popKind != POP_POWER && g_mode != MODE_SEARCH));
}

// The mouse is in the small menu or on its way there: its entry stays marked,
// nothing closes.
static void HotToPopup() {
    if (g_popKind == POP_POWER)
        UpdateHot(Z_POWER, -1, 1);
    else if (g_popKind != POP_NONE)
        UpdateHot(Z_RIGHT, g_popRow, 0);
}

static void MoveKeyboard(int dy) {
    if (g_mode == MODE_MAIN) {
        if (g_hotZone == Z_PIC ||
            (g_set.userPicture != PIC_NONE && g_hotZone == Z_RIGHT &&
             g_hotIdx <= 0 && dy < 0)) {
            if (dy < 0 || lay.rightCY.empty())
                UpdateHot(Z_PIC, -1, 0);
            else
                UpdateHot(Z_RIGHT, 0, 0);
            return;
        }
        if (g_hotZone == Z_RIGHT && g_ui) {
            int n = (int)std::min(g_right.size(), lay.rightCY.size());
            if (n == 0)
                return;
            int i = g_hotIdx < 0 ? 0 : std::clamp(g_hotIdx + dy, 0, n - 1);
            UpdateHot(Z_RIGHT, i, 0);
            return;
        }
        // the apps (in rows of lay.cols), then "All Programs"
        int n = (int)g_left.size(),
            cur = g_hotZone == Z_LEFT         ? g_hotIdx
                  : g_hotZone == Z_LEFTBOTTOM ? n
                                              : -1,
            to;
        if (cur < 0)
            to = dy > 0 ? 0 : n;
        else if (cur == n)
            to = dy > 0 ? n : n - 1;
        else if (dy < 0)
            to = std::max(cur - lay.cols, cur % lay.cols);
        else  // down from the last row to "All Programs"; the last row may be
              // shorter
            to = cur / lay.cols == (n - 1) / lay.cols
                     ? n
                     : std::min(cur + lay.cols, n - 1);
        if (to < 0 || to >= n) {
            UpdateHot(Z_LEFTBOTTOM, -1, 0);
        } else {
            EnsureRowVisible(to);
            UpdateHot(Z_LEFT, to, 0);
            Invalidate();
        }
        return;
    }
    int i = g_mode == MODE_SEARCH ? g_pick
            : g_hotZone == Z_LEFT ? g_hotIdx
                                  : -1;
    int n = (int)g_rows.size();
    if (n == 0)
        return;
    int j = i;
    do {
        j += dy;
        if (j < 0 || j >= n) {
            j = i;
            break;
        }
    } while (!RowSelectable(j));
    if (j < 0 && dy > 0)
        j = 0;
    if (RowSelectable(j)) {
        EnsureRowVisible(j);
        UpdateHot(Z_LEFT, j, 0);
    }
}

static void ShowMenu();

static const int kDragTimer = 5;

// An app that is dragged to the upper or lower end of a long list moves it on.
static void ScrollWhileDragging() {
    if (!g_dragActive) {
        KillTimer(g_main, kDragTimer);
        return;
    }
    const float x = GET_X_LPARAM(g_mouseAt) / g_scale,
                y = GET_Y_LPARAM(g_mouseAt) / g_scale, end = 12,
                before = g_scroll;
    if (y < ListAreaTop() + end)
        g_scroll -= 4;
    else if (y > ListAreaBottom() - end)
        g_scroll += 4;
    ClampScroll();
    if (g_scroll != before) {
        g_dragTo = DragTarget(x, y);
        Invalidate();
    }
}

static LRESULT CALLBACK MainProc(HWND h, UINT msg, WPARAM wp, LPARAM lp) {
    if (g_cm3 && (msg == WM_INITMENUPOPUP || msg == WM_DRAWITEM ||
                  msg == WM_MEASUREITEM || msg == WM_MENUCHAR)) {
        LRESULT r = 0;
        if (SUCCEEDED(g_cm3->HandleMenuMsg2(msg, wp, lp, &r)))
            return r;
    } else if (g_cm2 && (msg == WM_INITMENUPOPUP || msg == WM_DRAWITEM ||
                         msg == WM_MEASUREITEM)) {
        if (SUCCEEDED(g_cm2->HandleMenuMsg(msg, wp, lp)))
            return 0;
    }
    switch (msg) {
        case WM_ERASEBKGND:
            return 1;
        case WM_PAINT: {
            PAINTSTRUCT ps;
            BeginPaint(h, &ps);
            g_sMain.paintDC = ps.hdc;
            PaintMain();
            g_sMain.paintDC = nullptr;
            EndPaint(h, &ps);
            return 0;
        }
        case WM_ACTIVATE:
            if (LOWORD(wp) == WA_INACTIVE && !g_inModal) {
                HWND other = (HWND)lp;
                // another window may still be about to take the focus while the
                // menu opens
                if (GetTickCount64() < g_holdFocusUntil)
                    return 0;
                if (other != g_popup && other != g_pic) {
                    // The mouse goes down on the Start button and closes the
                    // menu. The click comes when it goes up, and must not open
                    // the menu again.
                    g_pressHeld = MouseHeldOnTaskbar();
                    if (g_pressHeld)
                        SetTimer(g_msgWnd, kHeldTimer, 30, nullptr);
                    if (IsWindowVisible(h))
                        g_lostFocusTick = GetTickCount64();
                    HideMenu();
                }
            }
            return 0;
        case WM_MOUSEMOVE: {
            if (!g_tracking) {
                TRACKMOUSEEVENT t{sizeof(t), TME_LEAVE, h, 0};
                TrackMouseEvent(&t);
                g_tracking = true;
            }
            // Windows repeats the last position when a window appears. A
            // resting mouse must not close a small menu that was opened with
            // the keyboard.
            // Nor does it take away what the keyboard has selected.
            const bool moved = lp != g_mouseAt;
            g_mouseAt = lp;
            if (!moved && (g_popKind != POP_NONE || g_byKeys))
                return 0;
            g_byKeys = false;
            float x = GET_X_LPARAM(lp) / g_scale,
                  y = GET_Y_LPARAM(lp) / g_scale;
            if ((g_set.effects & FX_EDGE) && (x != g_lightX || y != g_lightY)) {
                g_lightX = x;
                g_lightY = y;
                Invalidate();
            }
            if (g_dragScroll) {
                float top = ListAreaTop(), vis = ListAreaBottom() - top,
                      total = ContentHeight();
                float th = std::max(24.0f, vis * vis / total);
                float frac =
                    (y - g_dragOffset - top) / std::max(1.0f, vis - th);
                g_scroll = frac * MaxScroll();
                ClampScroll();
                Invalidate();
                return 0;
            }
            if (g_dragFrom >= 0) {
                float far_ =
                    std::max(std::fabs(y - g_dragStartY),
                             lay.cols > 1 ? std::fabs(x - g_dragStartX) : 0);
                if (!g_dragActive && far_ >= 6) {
                    g_dragActive = true;
                    ClosePopup();
                    if (g_longList)
                        SetTimer(h, kDragTimer, USER_TIMER_MINIMUM, nullptr);
                }
                if (g_dragActive) {
                    int to = DragTarget(x, y);
                    if (to != g_dragTo) {
                        g_dragTo = to;
                        Invalidate();
                    }
                    return 0;
                }
            }
            int z, i, p;
            HitTest(x, y, z, i, p);
            UpdateHot(z, i, p);
            return 0;
        }
        case WM_CANCELMODE:
            g_press = {};
            break;
        case WM_CAPTURECHANGED:
            if ((HWND)lp != h)
                g_press = {};
            if ((HWND)lp != h && g_dragScroll) {
                g_dragScroll = false;
                Invalidate();
            }
            if ((HWND)lp != h && g_dragFrom >= 0) {
                g_dragFrom = g_dragTo = -1;
                if (g_dragActive) {
                    g_dragActive = false;
                    Invalidate();
                }
            }
            return 0;
        case WM_MOUSELEAVE:
            g_tracking = false;
            if (g_popKind == POP_NONE)
                UpdateHot(Z_NONE, -1, 0);
            else if (g_hotZone == Z_NONE)
                HotToPopup();  // out across the edge
            return 0;
        case WM_LBUTTONDOWN: {
            float x = GET_X_LPARAM(lp) / g_scale,
                  y = GET_Y_LPARAM(lp) / g_scale;
            int z, i, p;
            HitTest(x, y, z, i, p);
            g_press = {h, z, i, p};
            Unmark();
            if (z == Z_SCROLL) {
                float top = ListAreaTop(), vis = ListAreaBottom() - top,
                      total = ContentHeight();
                float th = std::max(24.0f, vis * vis / total);
                float ty =
                    top + (vis - th) * (g_scroll / std::max(1.0f, MaxScroll()));
                if (y < ty || y > ty + th) {  // page jump
                    g_scroll += (y < ty ? -vis : vis);
                    ClampScroll();
                    ty = top +
                         (vis - th) * (g_scroll / std::max(1.0f, MaxScroll()));
                }
                g_dragScroll = true;
                g_dragOffset = y - ty;
                SetCapture(h);
                Invalidate();
            } else if (z == Z_LEFT && g_mode == MODE_MAIN && i >= 0 &&
                       i < (int)g_left.size()) {
                g_dragFrom = i;
                g_dragTo = g_left[i].pinned ? i : -1;
                g_dragActive = false;
                g_dragStartX = x;
                g_dragStartY = y;
                SetCapture(h);
            }
            return 0;
        }
        case WM_LBUTTONUP: {
            const Press press = std::exchange(g_press, {});
            if (g_dragScroll) {
                g_dragScroll = false;
                ReleaseCapture();
                Invalidate();
                return 0;
            }
            if (g_dragFrom >= 0) {
                int from = g_dragFrom, to = g_dragTo;
                bool moved = g_dragActive;
                g_dragFrom = g_dragTo = -1;  // before ReleaseCapture, so
                                             // WM_CAPTURECHANGED leaves it
                g_dragActive = false;
                ReleaseCapture();
                if (moved) {
                    if (from >= OwnRows() && to >= 0 &&
                        from < (int)g_left.size())
                        AddListItem(Entry(g_left[from].e), to);
                    else if (from < OwnRows() && to != from)
                        MoveListItem(from, to);
                    else
                        Invalidate();
                    return 0;
                }
            }
            float x = GET_X_LPARAM(lp) / g_scale,
                  y = GET_Y_LPARAM(lp) / g_scale;
            int z, i, p;
            HitTest(x, y, z, i, p);
            UpdateHot(z, i, p);
            if (z == Z_NONE || z == Z_SEARCH)
                ClosePopup();
            if (press != Press{h, z, i, p})
                return 0;
            bool elevated =
                (GetKeyState(VK_CONTROL) < 0) && (GetKeyState(VK_SHIFT) < 0);
            ActivateHot(elevated);
            return 0;
        }
        case WM_RBUTTONUP: {
            float x = GET_X_LPARAM(lp) / g_scale,
                  y = GET_Y_LPARAM(lp) / g_scale;
            int z, i, p;
            HitTest(x, y, z, i, p);
            UpdateHot(z, i, p);
            POINT pt = {GET_X_LPARAM(lp), GET_Y_LPARAM(lp)};
            ClientToScreen(h, &pt);
            ClosePopup();
            ShowTip(L"", 0);
            if (z == Z_RIGHT || z == Z_PIC ||
                (z == Z_NONE && x >= lay.rightX0 && x <= lay.rightX1 &&
                 y < lay.all.y1))
                ShowFolderMenu(z == Z_RIGHT ? i : -1, pt.x, pt.y);
            else if (z == Z_LEFT || (x >= lay.listX0 && x <= lay.listX1 &&
                                     y >= lay.listTop && y < lay.listBottom))
                ShowContextMenu(pt.x, pt.y);
            return 0;
        }
        case WM_MOUSEWHEEL:
            if (g_mode != MODE_MAIN || g_longList) {
                const float step = g_mode != MODE_MAIN ? 3 * kSmallRow
                                   : lay.cols > 1      ? lay.pitch
                                                       : 2 * lay.pitch;
                g_scroll -= GET_WHEEL_DELTA_WPARAM(wp) / 120.0f * step;
                ClampScroll();
                POINT pt = {GET_X_LPARAM(lp), GET_Y_LPARAM(lp)};
                ScreenToClient(h, &pt);
                const float x = pt.x / g_scale, y = pt.y / g_scale;
                if (g_dragActive) {
                    g_dragTo = DragTarget(x, y);
                } else {
                    int z, i, p;
                    HitTest(x, y, z, i, p);
                    UpdateHot(z, i, p);
                }
                Invalidate();
            }
            return 0;
        case WM_TIMER:
            if (wp == 1) {  // caret blink
                g_caretOn = !g_caretOn;
                Invalidate();
            } else if (wp == 2) {  // open submenu
                KillTimer(h, 2);
                if (g_hotZone == Z_POWER && g_hotPart == 1 &&
                    g_popKind != POP_POWER)
                    OpenPowerMenu(false);
                else if (g_hotZone == Z_RIGHT &&
                         PopOfRow(g_hotIdx) != POP_NONE &&
                         PopOfRow(g_hotIdx) != g_popKind)
                    OpenRowMenu(g_hotIdx, false);
            } else if (wp == 3) {  // close submenu
                KillTimer(h, 3);
                POINT pt;
                GetCursorPos(&pt);
                RECT pr;
                GetWindowRect(g_popup, &pr);
                if (!PtInRect(&pr, pt)) {
                    ClosePopup();
                    if (!g_tracking)
                        UpdateHot(Z_NONE, -1,
                                  0);  // the mouse has left meanwhile
                }
            } else if (wp == kGlowTimer) {
                Invalidate();
            } else if (wp == kDragTimer) {
                ScrollWhileDragging();
            }
            return 0;
        case WM_CHAR: {
            g_byKeys = true;
            wchar_t c = (wchar_t)wp;
            if (c >= 32 && c != 127) {
                DropMarked();
                g_search += c;
                OnSearchChanged();
            }
            return 0;
        }
        case WM_KEYDOWN: {
            bool ctrl = GetKeyState(VK_CONTROL) < 0,
                 shift = GetKeyState(VK_SHIFT) < 0;
            g_byKeys = true;
            if (g_popKind != POP_NONE && (wp == VK_ESCAPE || wp == VK_LEFT)) {
                ClosePopup();
                return 0;
            }
            if (PopupHasKeys() &&
                (wp == VK_UP || wp == VK_DOWN || wp == VK_RETURN)) {
                if (wp == VK_RETURN) {
                    // The mouse may just be resting there. That's not enough to
                    // shut down the PC.
                    if (g_popKind != POP_POWER || g_popByKeys)
                        PopupPick(g_popHot);
                    return 0;
                }
                int n = (int)g_pop.size(), d = wp == VK_DOWN ? 1 : -1,
                    j = g_popHot < 0 && d < 0 ? 0 : g_popHot;
                for (int k = 0; k < n; k++) {
                    j = (j + d + n) % n;
                    if (!g_pop[j].sep)
                        break;
                }
                g_popHot = j;
                g_popByKeys = true;
                InvalidateRect(g_popup, nullptr, FALSE);
                return 0;
            }
            if (wp >= VK_END && wp <= VK_DOWN)  // End, Home and the arrows
                Unmark();
            switch (wp) {
                case VK_ESCAPE:
                    if (!g_search.empty())
                        SetMode(MODE_MAIN);
                    else if (g_mode == MODE_ALL)
                        SetMode(MODE_MAIN);
                    else
                        DismissMenu();
                    return 0;
                case VK_BACK:
                    if (!g_search.empty()) {
                        if (g_allMarked) {
                            g_search.clear();
                        } else if (ctrl) {
                            while (!g_search.empty() && g_search.back() == L' ')
                                g_search.pop_back();
                            while (!g_search.empty() && g_search.back() != L' ')
                                g_search.pop_back();
                        } else {
                            DropLastLetter(g_search);
                        }
                        OnSearchChanged();
                    } else if (g_mode == MODE_ALL) {
                        SetMode(MODE_MAIN);
                    }
                    return 0;
                case VK_DELETE:
                    if (g_allMarked) {
                        g_search.clear();
                        OnSearchChanged();
                    }
                    return 0;
                case 'A':
                    // Not with Alt: AltGr+A is a letter in some languages.
                    if (ctrl && GetKeyState(VK_MENU) >= 0 &&
                        !g_search.empty()) {
                        g_allMarked = true;
                        Invalidate();
                    }
                    return 0;
                case VK_UP:
                case VK_DOWN:
                    ClosePopup();  // the selection leaves its button
                    MoveKeyboard(wp == VK_UP ? -1 : 1);
                    return 0;
                case VK_RIGHT:
                    if (g_mode == MODE_MAIN && g_hotZone == Z_LEFT &&
                        g_hotIdx % lay.cols + 1 < lay.cols &&
                        g_hotIdx + 1 <
                            (int)g_left
                                .size()) {  // the next one in the same row
                        UpdateHot(Z_LEFT, g_hotIdx + 1, 0);
                    } else if (g_mode == MODE_MAIN && g_hotZone != Z_RIGHT) {
                        if (!lay.rightCY.empty())
                            UpdateHot(Z_RIGHT, 0, 0);
                        else if (g_set.userPicture != PIC_NONE)
                            UpdateHot(Z_PIC, -1, 0);
                    } else if (g_mode == MODE_MAIN && g_hotZone == Z_RIGHT &&
                               PopOfRow(g_hotIdx) != POP_NONE) {
                        OpenRowMenu(g_hotIdx, true);
                        if (g_popKind != POP_NONE) {
                            g_popHot = 0;
                            g_popByKeys = true;
                            InvalidateRect(g_popup, nullptr, FALSE);
                        }
                    } else if (g_mode == MODE_ALL && g_hotZone == Z_LEFT &&
                               RowSelectable(g_hotIdx) &&
                               g_rows[g_hotIdx].node &&
                               g_rows[g_hotIdx].node->folder &&
                               !g_rows[g_hotIdx].node->expanded) {
                        ActivateHot();
                    }
                    return 0;
                case VK_LEFT:
                    if (g_mode == MODE_MAIN &&
                        (g_hotZone == Z_RIGHT || g_hotZone == Z_PIC)) {
                        EnsureRowVisible(0);
                        UpdateHot(Z_LEFT, g_left.empty() ? -1 : 0, 0);
                    } else if (g_mode == MODE_MAIN && g_hotZone == Z_LEFT &&
                               g_hotIdx % lay.cols > 0) {
                        UpdateHot(Z_LEFT, g_hotIdx - 1, 0);
                    } else if (g_mode == MODE_ALL && g_hotZone == Z_LEFT &&
                               RowSelectable(g_hotIdx)) {
                        auto& r = g_rows[g_hotIdx];
                        if (r.node && r.node->folder && r.node->expanded) {
                            ActivateHot();
                        } else if (r.depth > 0) {
                            for (int i = g_hotIdx - 1; i >= 0; i--)
                                if (g_rows[i].depth == r.depth - 1) {
                                    EnsureRowVisible(i);
                                    UpdateHot(Z_LEFT, i, 0);
                                    break;
                                }
                        }
                    }
                    return 0;
                case VK_RETURN:
                    if (g_mode == MODE_SEARCH) {  // wherever the mouse is
                        if (!RowSelectable(g_pick))
                            return 0;
                        UpdateHot(Z_LEFT, g_pick, 0);
                    } else if (g_hotZone == Z_POWER) {
                        return 0;  // only the mouse gets there
                    }
                    ActivateHot(ctrl && shift);
                    return 0;
                case VK_HOME:
                case VK_END:
                    if (g_mode != MODE_MAIN && g_search.empty()) {
                        int n = (int)g_rows.size();
                        int i = wp == VK_HOME ? 0 : n - 1;
                        while (i >= 0 && i < n && !RowSelectable(i))
                            i += wp == VK_HOME ? 1 : -1;
                        if (RowSelectable(i)) {
                            EnsureRowVisible(i);
                            UpdateHot(Z_LEFT, i, 0);
                        }
                    }
                    return 0;
                case 'V':
                    if (ctrl && OpenClipboard(h)) {
                        HANDLE d = GetClipboardData(CF_UNICODETEXT);
                        if (d) {
                            const wchar_t* t = (const wchar_t*)GlobalLock(d);
                            if (t) {
                                DropMarked();
                                for (; *t && *t != L'\r' && *t != L'\n'; t++)
                                    g_search += *t;
                                GlobalUnlock(d);
                            }
                        }
                        CloseClipboard();
                        OnSearchChanged();
                    }
                    return 0;
                case VK_APPS: {
                    if (g_mode == MODE_SEARCH && RowSelectable(g_pick))
                        UpdateHot(Z_LEFT, g_pick, 0);
                    RECT r;
                    if (g_popKind == POP_FOLDERS && g_popHot >= 0) {
                        const PopItem p = g_pop[g_popHot];
                        GetWindowRect(g_popup, &r);
                        ShowFolderMenu(p.id, r.left + (int)(45 * g_scale),
                                       r.top + (int)((p.top + p.h) * g_scale),
                                       true);
                        return 0;
                    }
                    GetWindowRect(h, &r);
                    float x = lay.listX0 + 52, y = lay.listTop + 52;
                    if (g_mode == MODE_MAIN && g_hotZone == Z_LEFT &&
                        g_hotIdx >= 0 && g_hotIdx < (int)g_left.size()) {
                        EnsureRowVisible(g_hotIdx);
                        Box b = LeftBox(g_hotIdx);
                        x = b.x0 + 52;
                        y = b.y1;
                    }
                    if (g_hotZone == Z_RIGHT && g_hotIdx >= 0 &&
                        g_hotIdx < (int)lay.rightCY.size()) {
                        x = lay.rightX0 + 37;
                        y = lay.rightCY[g_hotIdx] + lay.rightHalf;
                        ShowFolderMenu(g_hotIdx, r.left + (int)(x * g_scale),
                                       r.top + (int)(y * g_scale));
                        return 0;
                    }
                    ShowContextMenu(r.left + (int)(x * g_scale),
                                    r.top + (int)(y * g_scale));
                    return 0;
                }
            }
            return 0;
        }
        case WM_SYSKEYDOWN:
            if (wp == VK_F4) {
                DismissMenu();
                return 0;
            }
            break;
        case WM_SYSCOMMAND:
            if ((wp & 0xFFF0) == SC_KEYMENU)
                return 0;
            break;
        case WM_MOUSEACTIVATE:
            return MA_ACTIVATE;
        case WM_CLOSE:
            DismissMenu();
            return 0;
    }
    return DefWindowProcW(h, msg, wp, lp);
}

static int PopupItemAt(LPARAM lp) {
    const float y = GET_Y_LPARAM(lp) / g_scale;
    for (size_t i = 0; i < g_pop.size(); i++)
        if (!g_pop[i].sep && y >= g_pop[i].top && y < g_pop[i].top + g_pop[i].h)
            return (int)i;
    return -1;
}

static LRESULT CALLBACK PopupProc(HWND h, UINT msg, WPARAM wp, LPARAM lp) {
    switch (msg) {
        case WM_ERASEBKGND:
            return 1;
        case WM_PAINT: {
            PAINTSTRUCT ps;
            BeginPaint(h, &ps);
            g_sPopup.paintDC = ps.hdc;
            PaintPopup();
            g_sPopup.paintDC = nullptr;
            EndPaint(h, &ps);
            return 0;
        }
        case WM_MOUSEACTIVATE:
            return MA_NOACTIVATE;
        case WM_MOUSEMOVE: {
            TRACKMOUSEEVENT t{sizeof(t), TME_LEAVE, h, 0};
            TrackMouseEvent(&t);
            KillTimer(g_main, 3);
            HotToPopup();
            const bool moved = lp != g_popMouseAt;
            g_popMouseAt = lp;
            if (!moved && g_popByKeys)
                return 0;
            g_popByKeys = false;
            const int hot = PopupItemAt(lp);
            if (hot != g_popHot) {
                g_popHot = hot;
                InvalidateRect(h, nullptr, FALSE);
            }
            return 0;
        }
        case WM_MOUSELEAVE:
            if (g_popHot != -1) {
                g_popHot = -1;
                InvalidateRect(h, nullptr, FALSE);
            }
            return 0;
        case WM_RBUTTONUP:
            if (g_popKind == POP_FOLDERS) {
                const int i = PopupItemAt(lp);
                POINT pt = {GET_X_LPARAM(lp), GET_Y_LPARAM(lp)};
                ClientToScreen(h, &pt);
                ShowFolderMenu(i < 0 ? -1 : g_pop[i].id, pt.x, pt.y, true);
            }
            return 0;
        case WM_CANCELMODE:
            g_press = {};
            break;
        case WM_LBUTTONDOWN:
            g_press = {h, Z_NONE, PopupItemAt(lp), 0};
            return 0;
        case WM_LBUTTONUP: {
            const int i = PopupItemAt(lp);
            if (std::exchange(g_press, {}) == Press{h, Z_NONE, i, 0})
                PopupPick(i);
            return 0;
        }
    }
    return DefWindowProcW(h, msg, wp, lp);
}

// The panes of the design "split" and the names next to the symbols: they only
// show something.
static LRESULT CALLBACK PaneProc(HWND h, UINT msg, WPARAM wp, LPARAM lp) {
    switch (msg) {
        case WM_ERASEBKGND:
            return 1;
        case WM_PAINT: {
            PAINTSTRUCT ps;
            BeginPaint(h, &ps);
            if (h == g_tip) {
                g_sTip.paintDC = ps.hdc;
                PaintTip();
                g_sTip.paintDC = nullptr;
            }
            for (int k = 0; k < kPanes; k++) {
                if (h != g_pane[k])
                    continue;
                g_sPane[k].paintDC = ps.hdc;
                PaintPane(k);
                g_sPane[k].paintDC = nullptr;
            }
            EndPaint(h, &ps);
            return 0;
        }
        case WM_NCHITTEST:
            return HTTRANSPARENT;
        case WM_MOUSEACTIVATE:
            return MA_NOACTIVATE;
    }
    return DefWindowProcW(h, msg, wp, lp);
}

static LRESULT CALLBACK PicProc(HWND h, UINT msg, WPARAM wp, LPARAM lp) {
    switch (msg) {
        case WM_MOUSEACTIVATE:
            return MA_NOACTIVATE;
        case WM_MOUSEMOVE: {
            TRACKMOUSEEVENT track = {sizeof(track), TME_LEAVE, h, 0};
            TrackMouseEvent(&track);
            UpdateHot(Z_PIC, -1, 0);
            return 0;
        }
        case WM_MOUSELEAVE:
            if (g_hotZone == Z_PIC)
                UpdateHot(Z_NONE, -1, 0);
            return 0;
        case WM_CANCELMODE:
            g_press = {};
            break;
        case WM_LBUTTONDOWN:
            g_press = {h, Z_PIC, -1, 0};
            return 0;
        case WM_LBUTTONUP:
            if (std::exchange(g_press, {}) != Press{h, Z_PIC, -1, 0})
                return 0;
            UpdateHot(Z_PIC, -1, 0);
            ActivateHot();
            return 0;
        case WM_RBUTTONUP: {
            POINT pt = {GET_X_LPARAM(lp), GET_Y_LPARAM(lp)};
            ClientToScreen(h, &pt);
            ClosePopup();
            ShowFolderMenu(-1, pt.x, pt.y);
            return 0;
        }
    }
    return DefWindowProcW(h, msg, wp, lp);
}

// ---------------------------------------------------------------------------
// Show / hide
// ---------------------------------------------------------------------------
// Explorer may take the foreground, as the key press or the click went to it.
// Should Windows refuse anyway, switching like Alt+Tab does it.
static void TakeForeground(HWND h) {
    if (!SetForegroundWindow(h) || GetForegroundWindow() != h)
        SwitchToThisWindow(h, TRUE);
}

static bool IsCloaked(HWND h) {
    DWORD cloaked = 0;
    return SUCCEEDED(DwmGetWindowAttribute(h, DWMWA_CLOAKED, &cloaked,
                                           sizeof(cloaked))) &&
           cloaked;
}

// When the Windows key is pressed, Windows first gives the keyboard to its own
// search window, which nobody can see at that time.
static bool InvisibleForeground() {
    HWND h = GetForegroundWindow();
    return !h || IsCloaked(h);
}

// Gives the keyboard back to the topmost normal window, or to the desktop.
static void ReturnForeground() {
    HWND found = nullptr;
    EnumWindows(
        [](HWND h, LPARAM result) -> BOOL {
            const LONG_PTR skip =
                WS_EX_TOOLWINDOW | WS_EX_NOACTIVATE | WS_EX_TOPMOST;
            if (!IsWindowVisible(h) || !IsWindowEnabled(h) || IsIconic(h) ||
                (GetWindowLongPtrW(h, GWL_EXSTYLE) & skip) || IsCloaked(h))
                return TRUE;
            *(HWND*)result = h;
            return FALSE;
        },
        (LPARAM)&found);
    TakeForeground(found ? found : GetShellWindow());
}

static bool TaskbarCentered() {
    DWORD v = 1, sz = sizeof(v);
    if (RegGetValueW(
            HKEY_CURRENT_USER,
            L"Software\\Microsoft\\Windows\\CurrentVersion\\Explorer\\Advanced",
            L"TaskbarAl", RRF_RT_REG_DWORD, nullptr, &v, &sz) != ERROR_SUCCESS)
        return true;
    return v != 0;
}

static float MonitorScale(HMONITOR mon) {
    UINT dx = 96, dy = 96;
    GetDpiForMonitor(mon, MDT_EFFECTIVE_DPI, &dx, &dy);
    return dx / 96.0f;
}

static ULONGLONG g_lastHideTick;

static void StyleAll() {
    StyleWindow(g_main, WK_MAIN);
    for (HWND p : g_pane)
        StyleWindow(p, WK_PANE);
    StyleWindow(g_tip, WK_POPUP);
    StyleWindow(g_popup, WK_POPUP);
}

static void ReleaseSurfaces() {
    g_sMain.Release();
    g_sPopup.Release();
    g_sTip.Release();
    for (auto& p : g_sPane)
        p.Release();
}

static void ShowMenu() {
    if (IsWindowVisible(g_main))
        return;
    g_ui = CurrentData();
    // What was opened or installed since the menu was closed. The menu doesn't
    // wait for it (see TakeNewData).
    if (!g_ui || GetTickCount64() - g_ui->time > 2000)
        RequestRefresh(true);
    if (!g_ui)
        g_ui = std::make_shared<Data>();
    HMONITOR mon = MenuMonitor();
    float newScale = MonitorScale(mon);
    if (newScale != g_scale) {
        g_scale = newScale;
        ReleaseSurfaces();
    }
    LoadTheme();
    StyleAll();
    g_glow = {};
    g_lightX = 120;
    g_lightY = 0;
    g_mode = MODE_MAIN;
    g_search.clear();
    g_allMarked = false;
    g_scroll = 0;
    g_hotZone = Z_NONE;
    g_hotIdx = g_pick = -1;
    g_byKeys = false;
    g_press = {};
    g_picHover = false;
    g_picHoverIcon.reset();
    ComputeLayout();
    BuildLeft();

    PlaceMenu();
    if (g_set.backdrop != BD_SOLID && GetTickCount64() - g_lastHideTick < 200)
        DwmFlush();  // the menu itself must be gone from the screen
    RECT rc;
    GetWindowRect(g_main, &rc);
    if (g_set.backdrop == BD_LIQUID) {
        const MONITORINFO mi = MenuScreen();
        CaptureBehind(rc, mi.rcWork.top, mi.rcWork.bottom, mi.rcMonitor);
        g_sMain.shade = 0;  // this glass takes care of it itself
    } else {
        g_sMain.shade = ShadeFor(rc);
    }
    for (auto& p : g_sPane)
        p.shade = g_sMain.shade;
    g_caretOn = true;
    SetTimer(g_main, 1, GetCaretBlinkTime() > 0 ? GetCaretBlinkTime() : 530,
             nullptr);
    const bool slides = StartSlide();
    if (!slides)
        ShowPanes(true);
    ShowWindow(g_main, SW_SHOW);
    UpdateWindow(g_main);
    TakeForeground(g_main);
    SetFocus(g_main);
    if (slides) {
        RenderPic();
    } else {
        ShowPanes(true);  // taking the foreground has moved the main window up
        ShowPic();
    }
    Wh_Log(L"Menu shown (%.0fx%.0f) scale %.2f", lay.w, lay.h, g_scale);
}

// ----------------------------------------------------------------------------
// A click on the Start button switches its highlight on or off, like a check
// box. Windows corrects it when its own Start menu reports that it was opened
// or closed. Our menu takes that place and has to report it as well, or the
// button stays highlighted after the menu is gone. The interface is not
// documented. If a Windows update changes it, its id changes too, and all that
// happens is that the highlight stays on.
// ----------------------------------------------------------------------------
struct IShellViewCoordinator : IInspectable {
    virtual HRESULT WINAPI AddShowRequested(void*, void*) = 0;
    virtual HRESULT WINAPI RemoveShowRequested(EventRegistrationToken) = 0;
    virtual HRESULT WINAPI AddDismissRequested(void*, void*) = 0;
    virtual HRESULT WINAPI RemoveDismissRequested(EventRegistrationToken) = 0;
    virtual HRESULT WINAPI ReportVisibility(int visibility) = 0;
};
struct IShellViewCoordinatorFactory : IInspectable {
    virtual HRESULT WINAPI CreateInstance(int view,
                                          IShellViewCoordinator** result) = 0;
};
static const GUID kCoordinatorFactoryId = {
    0xbb8446e1,
    0x05d0,
    0x5510,
    {0x80, 0xdd, 0x96, 0xe9, 0xeb, 0xd9, 0xe0, 0x06}};
static IShellViewCoordinator* g_startView;  // only used by the UI thread

static void ConnectStartView() {
    const int startMenu = 2;
    const wchar_t name[] = L"WindowsUdk.UI.Shell.ShellViewCoordinator";
    HSTRING_HEADER header;
    HSTRING cls;
    IShellViewCoordinatorFactory* factory = nullptr;
    HRESULT hr =
        WindowsCreateStringReference(name, ARRAYSIZE(name) - 1, &header, &cls);
    if (SUCCEEDED(hr))
        hr = RoGetActivationFactory(cls, kCoordinatorFactoryId,
                                    (void**)&factory);
    if (SUCCEEDED(hr)) {
        hr = factory->CreateInstance(startMenu, &g_startView);
        factory->Release();
    }
    if (FAILED(hr))
        Wh_Log(L"No access to the Start button's highlight: %08X", hr);
}

static void ReportStartVisible(bool visible) {
    if (g_startView)
        g_startView->ReportVisibility(visible ? 0 : 1);
}

static bool g_buttonLit;     // changes with every click on the Start button
static bool g_reportedOpen;  // the second half of the report is still to come

// The button only hears about changes. So it is told that the menu is open, and
// a moment later that it is closed. At once would be too fast to be noticed.
static void SwitchOffStartButton() {
    if (g_buttonLit)
        SetTimer(g_msgWnd, kLitTimer, 30, nullptr);
}

static void OnLitTimer() {
    if (g_reportedOpen) {
        ReportStartVisible(false);
        g_reportedOpen = g_buttonLit = false;
    } else if (g_buttonLit) {
        // the mouse button is still down, or has just gone up: the click that
        // comes with it switches the highlight as well
        if (g_pressHeld || GetTickCount64() - g_lastHideTick < 60)
            return;
        ReportStartVisible(true);
        g_reportedOpen = true;
        SetTimer(g_msgWnd, kLitTimer, 100, nullptr);
        return;
    }
    KillTimer(g_msgWnd, kLitTimer);
}

static void HideMenu() {
    if (!IsWindowVisible(g_main))
        return;
    g_press = {};
    g_dragFrom = g_dragTo = -1;
    g_dragActive = g_dragScroll = g_tracking = false;
    if (GetCapture() == g_main)
        ReleaseCapture();
    g_lastHideTick = GetTickCount64();
    g_slide.on = false;
    ClosePopup();
    KillTimer(g_main, 1);
    KillTimer(g_main, 2);
    KillTimer(g_main, 3);
    KillTimer(g_main, kGlowTimer);
    KillTimer(g_main, kDragTimer);
    ShowTip(L"", 0);
    ShowWindow(g_pic, SW_HIDE);
    ShowWindow(g_main, SW_HIDE);
    ShowPanes(false);
    DropGlass();
    SwitchOffStartButton();
    g_search.clear();
    g_mode = MODE_MAIN;
    g_hotZone = Z_NONE;
    g_hotIdx = -1;
    if (g_ui && g_ui->root) {
        std::function<void(Node&)> collapse = [&](Node& n) {
            n.expanded = false;
            for (auto& k : n.kids)
                if (k->folder)
                    collapse(*k);
        };
        collapse(*g_ui->root);
    }
    auto d = CurrentData();
    if (const ULONGLONG now = GetTickCount64();
        !d || now - d->time > 15000 || now - g_fullBuildTime > kFullBuildAfter)
        RequestRefresh();
}

// Closes the menu without starting anything: the program before it goes on.
static void DismissMenu() {
    HideMenu();
    SetTimer(g_msgWnd, kReturnTimer, 50, nullptr);  // see InvisibleForeground
}

// ============================================================================
// UI thread
// ============================================================================
static HANDLE g_uiThread;
static DWORD g_uiThreadId;
static std::atomic<bool> g_uiReady{false};  // the menu can be shown
static const wchar_t* kMsgClass = L"CSM_Msg";
static const wchar_t* kMainClass = L"CSM_StartMenu";
static const wchar_t* kPopupClass = L"CSM_Popup";
static const wchar_t* kPicClass = L"CSM_UserPic";
static const wchar_t* kPaneClass = L"CSM_Pane";

// More was found: the selection stays on the same item.
static void UpdateSearchRows() {
    // The first result stays the first one, also when better ones come later.
    // Another one was chosen on purpose.
    std::wstring picked;
    bool first = true;
    for (int i = 0; i < g_pick && first; i++)
        first = !RowSelectable(i);
    if (!first && RowSelectable(g_pick))
        picked = g_rows[g_pick].e.parsing;
    BuildSearchRows();
    int sel = -1;
    for (int i = 0; i < (int)g_rows.size() && sel < 0; i++)
        if (RowSelectable(i) &&
            (picked.empty() || g_rows[i].e.parsing == picked))
            sel = i;
    if (sel < 0)
        for (int i = 0; i < (int)g_rows.size() && sel < 0; i++)
            if (RowSelectable(i))
                sel = i;
    g_pick = sel;
    if (g_hotZone == Z_LEFT || g_hotZone == Z_NONE) {
        g_hotZone = sel >= 0 ? Z_LEFT : Z_NONE;
        g_hotIdx = sel;
    }
    Invalidate();
}

// New data for the open menu. What was installed or opened a moment ago can be
// found right away. But nothing that is already on the screen moves away from
// under the mouse; that waits until the menu opens the next time.
static void TakeNewData() {
    auto fresh = CurrentData();
    if (!fresh || fresh == g_ui)
        return;
    if (!IsWindowVisible(g_main)) {
        g_ui = fresh;
        return;
    }
    if (!g_ui || g_ui->apps.empty()) {  // opened before anything was loaded
        g_ui = fresh;
        Relayout();
        RenderPic();
    } else {
        auto d = std::make_shared<Data>(*g_ui);
        d->apps = fresh->apps;
        if (g_mode != MODE_ALL)
            d->root = fresh->root;
        if (g_popKind != POP_RECENT)
            d->recent = fresh->recent;
        g_ui = d;
    }
    if (g_mode == MODE_SEARCH)
        UpdateSearchRows();
}

static LRESULT CALLBACK MsgProc(HWND h, UINT msg, WPARAM wp, LPARAM lp) {
    switch (msg) {
        case WM_CSM_TOGGLE: {
            // Windows was about to open its own Start menu (see
            // ShowStartView_Hook).
            if (wp == BY_BUTTON)
                g_buttonLit = !g_buttonLit;
            if (IsWindowVisible(g_main)) {
                DismissMenu();
                return 0;
            }
            // This key press has just closed the menu by taking the keyboard
            // away from it, and must not open it again.
            bool closedByKey = wp == BY_KEY && g_lostFocusTick &&
                               GetTickCount64() - g_lostFocusTick < 1000 &&
                               InvisibleForeground();
            g_lostFocusTick = 0;
            if (closedByKey) {
                DismissMenu();
                return 0;
            }
            if (wp == BY_BUTTON &&
                (g_pressHeld || GetTickCount64() - g_lastHideTick < 300)) {
                SwitchOffStartButton();
                return 0;  // this click has just closed it
            }
            g_clickedTaskbar = wp == BY_BUTTON ? TaskbarUnderMouse() : nullptr;
            ShowMenu();
            if (GetForegroundWindow() !=
                g_main) {  // try again for a moment (see WM_TIMER)
                g_holdFocusUntil = GetTickCount64() + 600;
                SetTimer(h, kFocusTimer, 50, nullptr);
            }
            return 0;
        }
        case WM_CSM_ADDFOLDER: {
            std::unique_ptr<std::wstring> path((std::wstring*)lp);
            if (auto d = CurrentData())
                g_ui = d;
            if (!g_ui || g_ui->right.empty() || path->empty())
                return 0;
            auto lines = FolderLines();
            InsertFolder(lines, *path);
            if (!SavedOrTold(SaveFolders(lines)))
                return 0;
            if (IsWindowVisible(g_main))
                Relayout();
            else
                ShowMenu();  // the user sees the new entry
            if (IsWindowVisible(g_main) && OpenFolderFlyout())
                HotToPopup();
            return 0;
        }
        case WM_CSM_MOREFOUND:
            if (g_mode == MODE_SEARCH && IsWindowVisible(g_main))
                UpdateSearchRows();
            return 0;
        case WM_CSM_DATAREADY:
            if (!g_inModal)  // otherwise when that menu is closed
                TakeNewData();
            return 0;
        case WM_CSM_MENUCLOSED:
            // Another window may have taken the keyboard meanwhile. The menu
            // would not notice a click elsewhere any more.
            if (!g_inModal && IsWindowVisible(g_main) &&
                GetForegroundWindow() != g_main)
                HideMenu();
            TakeNewData();
            return 0;
        case WM_CSM_ICONREADY:
            g_iconNotifyPosted = false;
            if (IsWindowVisible(g_main)) {
                Invalidate();
                if (g_popKind != POP_NONE)
                    InvalidateRect(g_popup, nullptr, FALSE);
                if (g_picHover && !g_picHoverIcon && g_hotZone == Z_RIGHT &&
                    g_ui && g_hotIdx >= 0 && g_hotIdx < (int)g_right.size()) {
                    g_picHoverIcon =
                        GetIcon(g_right[g_hotIdx].iconParsing, IconPx(64));
                    RenderPic();
                }
            }
            return 0;
        case WM_CSM_SETTINGS:
            HideMenu();
            LoadSettings();
            RequestRefresh();
            return 0;
        case WM_TIMER:
            if (wp == kHeldTimer && !MouseHeldOnTaskbar()) {
                KillTimer(h, kHeldTimer);
                g_pressHeld = false;
                g_lastHideTick = GetTickCount64();
            }
            if (wp == kReturnTimer) {
                KillTimer(h, kReturnTimer);
                if (!IsWindowVisible(g_main) && InvisibleForeground())
                    ReturnForeground();
            }
            if (wp == kLitTimer)
                OnLitTimer();
            if (wp == kFocusTimer) {
                bool last = GetTickCount64() >= g_holdFocusUntil;
                if (last)
                    KillTimer(h, kFocusTimer);
                if (IsWindowVisible(g_main) &&
                    GetForegroundWindow() != g_main &&
                    !IsWindowVisible(g_popup) && !g_inModal) {
                    TakeForeground(g_main);
                    // Without the keyboard focus the menu cannot notice a click
                    // elsewhere and would stay open; closing it is better than
                    // leaving it hanging.
                    if (last && GetForegroundWindow() != g_main) {
                        Wh_Log(L"No foreground for the menu, closing it");
                        HideMenu();
                    }
                }
            }
            return 0;
        case WM_CSM_QUIT:
            EndMenu();  // an open context menu
            HideMenu();
            PostQuitMessage(0);
            return 0;
    }
    return DefWindowProcW(h, msg, wp, lp);
}

static DWORD WINAPI UiThread(void* ready) {
    CoInitializeEx(nullptr, COINIT_APARTMENTTHREADED);
    SetThreadDpiAwarenessContext(DPI_AWARENESS_CONTEXT_PER_MONITOR_AWARE_V2);
    LoadTheme();
    g_scale = MonitorScale(MenuMonitor());  // so that icons are loaded in the
                                            // right size from the start
    bool gfx = InitGraphics();
    if (!gfx)
        Wh_Log(L"Graphics init failed");

    WNDCLASSEXW wc{sizeof(wc)};
    wc.hInstance = g_hInst;
    wc.hCursor = LoadCursorW(nullptr, IDC_ARROW);
    wc.lpfnWndProc = MsgProc;
    wc.lpszClassName = kMsgClass;
    RegisterClassExW(&wc);
    wc.lpfnWndProc = MainProc;
    wc.lpszClassName = kMainClass;
    wc.style = CS_DROPSHADOW;
    RegisterClassExW(&wc);
    wc.lpfnWndProc = PopupProc;
    wc.lpszClassName = kPopupClass;
    RegisterClassExW(&wc);
    wc.lpfnWndProc = PaneProc;
    wc.lpszClassName = kPaneClass;
    RegisterClassExW(&wc);
    wc.style = 0;
    wc.lpfnWndProc = PicProc;
    wc.lpszClassName = kPicClass;
    RegisterClassExW(&wc);

    g_msgWnd = CreateWindowExW(0, kMsgClass, L"", 0, 0, 0, 0, 0, HWND_MESSAGE,
                               nullptr, g_hInst, nullptr);
    g_main = CreateWindowExW(WS_EX_TOOLWINDOW | WS_EX_TOPMOST, kMainClass,
                             L"Start", WS_POPUP, 0, 0, 427, 465, nullptr,
                             nullptr, g_hInst, nullptr);
    g_popup = CreateWindowExW(
        WS_EX_TOOLWINDOW | WS_EX_TOPMOST | WS_EX_NOACTIVATE, kPopupClass, L"",
        WS_POPUP, 0, 0, 150, 100, g_main, nullptr, g_hInst, nullptr);
    g_pic = CreateWindowExW(
        WS_EX_TOOLWINDOW | WS_EX_TOPMOST | WS_EX_NOACTIVATE | WS_EX_LAYERED,
        kPicClass, L"", WS_POPUP, 0, 0, 76, 76, g_main, nullptr, g_hInst,
        nullptr);
    g_tip = CreateWindowExW(WS_EX_TOOLWINDOW | WS_EX_TOPMOST | WS_EX_NOACTIVATE,
                            kPaneClass, L"", WS_POPUP, 0, 0, 100, 30, g_main,
                            nullptr, g_hInst, nullptr);
    for (int k = 0; k < kPanes; k++)  // no owner: a window always lies above
                                      // its owner, these lie below
        g_sPane[k].hwnd = g_pane[k] = CreateWindowExW(
            WS_EX_TOOLWINDOW | WS_EX_TOPMOST | WS_EX_NOACTIVATE, kPaneClass,
            L"", WS_POPUP, 0, 0, 100, 100, nullptr, nullptr, g_hInst, nullptr);
    g_sMain.hwnd = g_main;
    g_sPopup.hwnd = g_popup;
    g_sTip.hwnd = g_tip;
    // Without one of them there is no menu. Then the thread ends right away,
    // and Windows' own Start menu stays in use.
    bool ok = gfx && g_msgWnd && g_main && g_popup && g_pic && g_tip;
    for (HWND p : g_pane)
        ok = ok && p;
    if (ok) {
        StyleAll();
        ConnectStartView();
    }
    g_uiReady = ok;
    SetEvent((HANDLE)ready);

    MSG m;
    UINT dropUp = 0;  // the button-up of a click that ended the slide
    while (ok) {
        if (g_slide.on && !PeekMessageW(&m, nullptr, 0, 0, PM_NOREMOVE)) {
            StepSlide();
            continue;
        }
        if (GetMessageW(&m, nullptr, 0, 0) <= 0)
            break;
        if (m.message == WM_LBUTTONDOWN || m.message == WM_RBUTTONDOWN) {
            dropUp = 0;
        } else if (dropUp && m.message == dropUp) {
            dropUp = 0;
            continue;
        }
        if (g_slide.on) {
            // the menu moves, not the mouse
            if (m.message == WM_MOUSEMOVE)
                continue;
            if (m.message == WM_LBUTTONDOWN || m.message == WM_RBUTTONDOWN) {
                // The menu jumps to its place, so another entry than the
                // clicked one may be under the mouse now. The click does
                // nothing else.
                EndSlide();
                dropUp =
                    m.message == WM_LBUTTONDOWN ? WM_LBUTTONUP : WM_RBUTTONUP;
                continue;
            }
            if (m.message == WM_KEYDOWN || m.message == WM_MOUSEWHEEL)
                EndSlide();
        }
        TranslateMessage(&m);
        DispatchMessageW(&m);
    }

    if (g_startView) {
        if (g_buttonLit && !g_reportedOpen) {
            ReportStartVisible(true);
            Sleep(100);
        }
        if (g_buttonLit)
            ReportStartVisible(false);
        g_startView->Release();
        g_startView = nullptr;
    }
    g_buttonLit = g_reportedOpen = false;
    ReleaseSurfaces();
    for (HWND& p : g_pane) {
        DestroyWindow(p);
        p = nullptr;
    }
    DestroyWindow(g_tip);
    g_tip = nullptr;
    DestroyWindow(g_pic);
    DestroyWindow(g_popup);
    DestroyWindow(g_main);
    DestroyWindow(g_msgWnd);
    g_pic = g_popup = g_main = nullptr;
    g_msgWnd = nullptr;
    UnregisterClassW(kMsgClass, g_hInst);
    UnregisterClassW(kMainClass, g_hInst);
    UnregisterClassW(kPopupClass, g_hInst);
    UnregisterClassW(kPicClass, g_hInst);
    UnregisterClassW(kPaneClass, g_hInst);
    g_ui.reset();
    g_fmtText.reset();
    g_fmtTextBig.reset();
    g_fmtTextCenter.reset();
    g_fmtTextCenterBig.reset();
    g_fmtHeader.reset();
    g_fmtGlyph16.reset();
    g_fmtGlyph14.reset();
    g_fmtGlyph10.reset();
    g_dw.reset();
    g_d2d.reset();
    CoUninitialize();
    return 0;
}

// ============================================================================
// Lifecycle
// ============================================================================
static void Stop();

static bool Start() {
    LANGID lang = GetUserDefaultUILanguage();
    S = PRIMARYLANGID(lang) == LANG_GERMAN ? &kDE : &kEN;
    g_englishUi = PRIMARYLANGID(lang) == LANG_ENGLISH;
    g_scale = MonitorScale(MenuMonitor());
    g_uiReady = false;
    HANDLE ready = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    if (!ready)
        return false;
    g_workerThread =
        CreateThread(nullptr, 0, WorkerThread, ready, 0, &g_workerThreadId);
    if (g_workerThread) {
        WaitForSingleObject(ready, INFINITE);
        ResetEvent(ready);
        g_uiThread =
            CreateThread(nullptr, 0, UiThread, ready, 0, &g_uiThreadId);
        if (g_uiThread)
            WaitForSingleObject(ready, INFINITE);
    }
    CloseHandle(ready);
    if (!g_uiReady) {
        Wh_Log(L"The menu could not be created");
        Stop();
        return false;
    }
    RequestRefresh();
    Wh_Log(L"Clean Start Menu started");
    return true;
}

static void Stop() {
    g_stopping = true;
    if (g_uiThread) {
        if (!g_msgWnd || !PostMessageW(g_msgWnd, WM_CSM_QUIT, 0, 0))
            PostThreadMessageW(g_uiThreadId, WM_QUIT, 0, 0);
        WaitForSingleObject(g_uiThread, INFINITE);
        CloseHandle(g_uiThread);
        g_uiThread = nullptr;
    }
    FinishJobs();
    StopFileSearch();
    {
        std::lock_guard<std::mutex> lk(g_settingsMx);
        g_settingsIdx.reset();
    }
    if (g_workerThread) {
        PostThreadMessageW(g_workerThreadId, WM_QUIT, 0, 0);
        WaitForSingleObject(g_workerThread, INFINITE);
        CloseHandle(g_workerThread);
        g_workerThread = nullptr;
        g_workerThreadId = 0;
    }
    {
        std::lock_guard<std::mutex> lk(g_iconMx);
        g_icons.clear();
        g_iconBytes = 0;
        g_iconPending.clear();
    }
    {
        std::lock_guard<std::mutex> lk(g_dataMx);
        g_data.reset();
    }
    Wh_Log(L"Clean Start Menu stopped");
}

static std::atomic<bool> g_started{false};
static HANDLE g_bootThread, g_bootStop, g_taskbarReady;

static DWORD WINAPI BootThread(void*) {
    HANDLE events[] = {g_bootStop, g_taskbarReady};
    if (WaitForMultipleObjects(ARRAYSIZE(events), events, FALSE, INFINITE) ==
        WAIT_OBJECT_0 + 1)
        g_started = Start();
    return 0;
}

// When Windows starts, the mod is loaded before Explorer has made its taskbar.
using CreateWindowExW_t = decltype(&CreateWindowExW);
static CreateWindowExW_t CreateWindowExW_Original;
static HWND WINAPI CreateWindowExW_Hook(DWORD exStyle,
                                        LPCWSTR cls,
                                        LPCWSTR name,
                                        DWORD style,
                                        int x,
                                        int y,
                                        int w,
                                        int h,
                                        HWND parent,
                                        HMENU menu,
                                        HINSTANCE inst,
                                        void* param) {
    HWND hwnd = CreateWindowExW_Original(exStyle, cls, name, style, x, y, w, h,
                                         parent, menu, inst, param);
    if (hwnd && !IS_INTRESOURCE(cls) && !_wcsicmp(cls, L"Shell_TrayWnd"))
        SetEvent(g_taskbarReady);
    return hwnd;
}

// ----------------------------------------------------------------------------
// Windows' own Start menu is opened inside Explorer, by
// XamlLauncher::ShowStartView in twinui.pcshell.dll. The Windows key, Ctrl+Esc
// and the Start button all end there, each with its own method. Catching that
// call opens our menu instead. The name comes from Microsoft's public symbols,
// which Windhawk downloads once. If a Windows update renames it, the mod does
// not load and Windows' own Start menu works as usual.
// ----------------------------------------------------------------------------
using ShowStartView_t = long(WINAPI*)(void* self, int method, int flags);
static ShowStartView_t ShowStartView_Original;
static long WINAPI ShowStartView_Hook(void* self, int method, int flags) {
    bool wanted = (method == BY_KEY && g_set.winKey) ||
                  (method == BY_BUTTON && g_set.startButton);
    if (wanted && g_started && !g_stopping &&
        PostMessageW(g_msgWnd, WM_CSM_TOGGLE, method, 0))
        return S_OK;
    return ShowStartView_Original(self, method, flags);
}

static bool HookWindowsStart() {
    HMODULE module = LoadLibraryExW(L"twinui.pcshell.dll", nullptr,
                                    LOAD_LIBRARY_SEARCH_SYSTEM32);
    if (!module)
        return false;
    // twinui.pcshell.dll
    WindhawkUtils::SYMBOL_HOOK startHooks[] = {
        {
            {LR"(public: virtual long __cdecl XamlLauncher::ShowStartView(enum IMMERSIVELAUNCHERSHOWMETHOD,enum IMMERSIVELAUNCHERSHOWFLAGS))"},
            &ShowStartView_Original,
            ShowStartView_Hook,
        },
    };
    return WindhawkUtils::HookSymbols(module, startHooks,
                                      ARRAYSIZE(startHooks));
}

BOOL Wh_ModInit() {
    // Folder windows can run in explorer.exe processes of their own. There is
    // no taskbar there.
    DWORD shellPid = 0;
    if (HWND shell = GetShellWindow())
        GetWindowThreadProcessId(shell, &shellPid);
    if (shellPid && shellPid != GetCurrentProcessId())
        return FALSE;

    if (!HookWindowsStart()) {
        Wh_Log(L"Could not find where Windows opens its Start menu");
        return FALSE;
    }
    WindhawkUtils::SetFunctionHook(CreateWindowExW, CreateWindowExW_Hook,
                                   &CreateWindowExW_Original);
    GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS |
                           GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
                       (LPCWSTR)&Wh_ModInit, &g_hInst);
    LoadSettings();
    g_bootStop = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    g_taskbarReady = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    return TRUE;
}

void Wh_ModAfterInit() {
    if (MainTaskbar())
        SetEvent(g_taskbarReady);  // enabled while Explorer is running
    g_bootThread = CreateThread(nullptr, 0, BootThread, nullptr, 0, nullptr);
}

void Wh_ModUninit() {
    SetEvent(g_bootStop);
    if (g_bootThread) {
        WaitForSingleObject(g_bootThread, INFINITE);
        CloseHandle(g_bootThread);
    }
    if (g_started)
        Stop();
    CloseHandle(g_taskbarReady);
    CloseHandle(g_bootStop);
}

void Wh_ModSettingsChanged() {
    // read by the thread that uses them
    if (!g_msgWnd || !PostMessageW(g_msgWnd, WM_CSM_SETTINGS, 0, 0))
        LoadSettings();
}

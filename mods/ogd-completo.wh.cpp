// ==WindhawkMod==
// @id              ogd-completo
// @name            OGD Completo
// @description     Il pacchetto #OGD in un mod solo: finestre, dischi, barra, orologio sul desktop, volume e stile Windows 10
// @version         1.0.0.0
// @author          #OGD Productions
// @github          https://github.com/OldGamerDarthyTv
// @homepage        https://github.com/OldGamerDarthyTv/OGD-RetroShell
// @include         dwm.exe
// @include         explorer.exe
// @architecture    x86-64
// @compilerOptions -lgdi32 -luser32 -lshell32 -lgdiplus -ladvapi32 -lole32 -loleaut32 -lruntimeobject
// @license         GPL-3.0-or-later
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# OGD Completo

Il pacchetto mod #OGD di **OGD RetroShell** in un solo mod. Ogni parte ha il
suo interruttore **Attiva questa parte** nelle impostazioni:

| Parte | Dove lavora | Cosa fa |
|---|---|---|
| Finestre | dwm.exe | Angoli squadrati e bordo oro (o grigio, invisibile, personalizzato) |
| Proprieta dei dischi | explorer.exe | Quadrante #OGD a tacche con la percentuale, colori a semaforo |
| Barra | explorer.exe (solo il processo della barra) | CPU, RAM e spazio dei dischi sulla barra |
| Orologio sul desktop | explorer.exe (solo il processo della barra) | Ora, data in italiano, CPU, RAM, spazio dei dischi |
| Volume | explorer.exe (solo il processo della barra) | Icona del volume a quadrante: rotellina, clic = mixer, clic destro = muto |
| Stile | explorer.exe (solo il processo della barra) | Motore di stile OGD: barra in stile Windows 10, senza altri mod (non usarlo con Windows 11 Taskbar Styler) |

**Finestre** funziona solo se in Windhawk, *Impostazioni > Avanzate*, e attivo
l'inserimento nei processi critici di sistema (dwm.exe e uno di questi).

Prima di attivarlo spegni i mod che fanno le stesse cose: Disk Pie Chart,
Mond Desktop Clock, Taskbar System Info, Invisible Window Borders,
Win10 Colored Borders.

Cambiare un'impostazione ricarica il mod: l'effetto e immediato.

Generato da `Tools/Windhawk/Unisci-Mod.py` partendo dai sei mod singoli in
`Windhawk/mods/`: correggi quelli e rigenera, non questo file.

## Funziona al meglio con OGD RetroShell installato
Questo mod e una parte del tema #OGD: da solo cambia barra, orologio, dischi e
volume, ma il tema completo (icone #OGD, sfondi #OGD, tema piatto, Start ed
Esplora file in stile Windows 10) si ha solo con **tutta l'app OGD RetroShell
installata**, cioe con il suo **setup**. Il setup si scarica dalla pagina
*Releases* del progetto su GitHub:
[github.com/OldGamerDarthyTv/OGD-RetroShell/releases](https://github.com/OldGamerDarthyTv/OGD-RetroShell/releases)

## Link
- Autore: **OldGamerDarthy - #OGD Productions** - [github.com/OldGamerDarthyTv](https://github.com/OldGamerDarthyTv)
- Progetto **OGD RetroShell**: [github.com/OldGamerDarthyTv/OGD-RetroShell](https://github.com/OldGamerDarthyTv/OGD-RetroShell)

## Crediti
Vedi i sei mod singoli: disable-rounded-corners, window-border-customizer
(Lockframe, MIT), Disk Pie Chart (aubymori, MIT), Mond Desktop Clock
(Elmidin Mahmud, MIT), Taskbar System Info (GPL-3.0). Codice #OGD Productions,
GPL-3.0-or-later.
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- finestre:
  - attivo: true
    $name: Attiva questa parte
  - angoli: squadrati
    $name: Angoli delle finestre
    $options:
    - windows: Come Windows (arrotondati)
    - squadrati: Squadrati (#OGD)
  - bordo: oro
    $name: Bordo delle finestre
    $options:
    - windows: Come Windows
    - invisibile: Invisibile
    - oro: Oro #OGD
    - grigio: Grigio #OGD
    - personalizzato: Colore personalizzato
  - colore: "#FFE8B84A"
    $name: Colore personalizzato
    $description: Formato #AARRGGBB (AA = opacità). Usato solo con "Colore personalizzato".
  $name: Finestre (angoli e bordi, in dwm.exe)
- dischi:
  - attivo: true
    $name: Attiva questa parte
  - stile: quadrante
    $name: Stile del grafico
    $options:
    - quadrante: Quadrante #OGD a tacche
    - anello: Anello #OGD con percentuale
    - torta: Torta piatta
    - classico: Torta 3D classica (Windows XP)
  - colore: semaforo
    $name: Colore dello spazio usato
    $options:
    - semaforo: "Semaforo: verde, blu, giallo, giallo scuro, arancio, rosso"
    - blu: Blu (come le barre di Windows)
    - oro: Oro #OGD
  - percentuale: true
    $name: Percentuale al centro (anello e quadrante)
  $name: Proprieta dei dischi (grafico #OGD)
- barra:
  - attivo: false
    $name: Attiva questa parte
  - posizione: notifiche
    $name: Posizione
    $options:
    - notifiche: A sinistra dell'area di notifica
    - sinistra: Bordo sinistro della barra
  - cpu: true
    $name: Mostra la CPU
  - ram: true
    $name: Mostra la RAM
  - dischi: "C"
    $name: Dischi da mostrare
    $description: Lettere separate da virgola (es. C,G). Vuoto = nessun disco.
  - secondi: 2
    $name: Aggiornamento (secondi)
  - margine: 8
    $name: Distanza dal riferimento (px a 100%)
  $name: Barra delle applicazioni (CPU, RAM, dischi)
- desktop:
  - attivo: true
    $name: Attiva questa parte
  - posizione: altoDestra
    $name: Posizione
    $options:
    - altoDestra: In alto a destra
    - altoSinistra: In alto a sinistra
    - bassoDestra: In basso a destra
    - bassoSinistra: In basso a sinistra
    - centro: Al centro
  - margine: 48
    $name: Distanza dal bordo dello schermo (px a 100%)
  - scala: 100
    $name: Grandezza (%)
  - colori: ogd
    $name: Colori
    $options:
    - ogd: "#OGD (ora oro, testo bianco)"
    - chiaro: Bianco
    - scuro: Scuro (per sfondi chiari)
  - secondi: false
    $name: Mostra i secondi
  - data: true
    $name: Mostra la data
  - cpu: true
    $name: Mostra la CPU in uso
  - ram: true
    $name: Mostra la RAM in uso
  - dischi: "C"
    $name: Dischi da mostrare
    $description: Lettere separate da virgola (es. C,E,G). Vuoto = nessun disco.
  $name: Orologio sul desktop
- volume:
  - attivo: true
    $name: Attiva questa parte
  - passo: 2
    $name: Passo della rotellina (%)
    $description: Di quanto cambia il volume a ogni scatto della rotellina.
  $name: Icona del volume nella barra
- stile:
  - attivo: true
    $name: Attiva questa parte
  - variante: scuro
    $name: Colori della barra
    $options:
    - scuro: Scuro
    - chiaro: Chiaro
    - ogd: Nero e oro OGD
  - startOgd: true
    $name: Il pulsante Start apre OGD Start
    $description: >-
      Con il clic sinistro sul pulsante Start si apre direttamente OGD Start, senza
      passare dallo Start di Windows. Il clic destro (menu Win+X) resta di Windows.
      Se OGD Start non e in esecuzione, il pulsante funziona come sempre. Con
      l'interruttore in fondo a OGD Start si sceglie quale Start aprire; Maiusc+clic
      apre l'altro, una volta.
  - albero: false
    $name: Salva la struttura della barra (diagnosi)
    $description: >-
      Scrive in %LOCALAPPDATA%\OGD\RetroShell\Stile l'elenco degli elementi che
      il motore vede. Serve solo per le prove.
  $name: Stile Windows 10 della barra (motore OGD)
*/
// ==/WindhawkModSettings==

// Generated by Tools/Windhawk/Unisci-Mod.py: edit the single mods in Windhawk/mods and regenerate.

#include <windhawk_utils.h>

#include <algorithm>
#include <atomic>
#include <cmath>
#include <cstdio>
#include <cwchar>
#include <endpointvolume.h>
#include <gdiplus/gdiplus.h>
#include <mmdeviceapi.h>
#include <mutex>
#include <ocidl.h>
#include <shellapi.h>
#include <shlobj.h>
#include <string>
#include <unordered_map>
#include <vector>
#include <windows.h>
#include <xamlom.h>

#undef GetCurrentTime
#include <winrt/Windows.Foundation.Collections.h>
#include <winrt/Windows.Foundation.h>
#include <winrt/Windows.UI.Core.h>
#include <winrt/Windows.UI.Input.h>
#include <winrt/Windows.UI.Xaml.Controls.h>
#include <winrt/Windows.UI.Xaml.Input.h>
#include <winrt/Windows.UI.Xaml.Markup.h>
#include <winrt/Windows.UI.Xaml.Media.h>
#include <winrt/Windows.UI.Xaml.Shapes.h>
#include <winrt/Windows.UI.Xaml.h>
#include <winrt/Windows.UI.h>
#include <winrt/base.h>

using namespace Gdiplus;

namespace Finestre {
// DWM's colour (D3DCOLORVALUE): floats 0..1.
struct OgdColor {
    float r, g, b, a;
};

enum class Corners { Windows, Square };
enum class Border { Windows, Invisible, Gold, Grey, Custom };

static std::atomic<int> g_corners{(int)Corners::Square};
static std::atomic<int> g_border{(int)Border::Gold};
static OgdColor g_custom{0.909f, 0.722f, 0.290f, 1.0f};
static SRWLOCK g_lock = SRWLOCK_INIT;

static bool ParseArgb(const wchar_t* text, OgdColor* out) {
    if (!text || text[0] != L'#') return false;
    size_t n = wcslen(text + 1);
    if (n != 6 && n != 8) return false;
    unsigned long v = wcstoul(text + 1, nullptr, 16);
    unsigned a = n == 8 ? (v >> 24) & 0xFF : 0xFF;
    out->a = a / 255.0f;
    out->r = ((v >> 16) & 0xFF) / 255.0f;
    out->g = ((v >> 8) & 0xFF) / 255.0f;
    out->b = (v & 0xFF) / 255.0f;
    return true;
}

static void LoadSettings() {
    PCWSTR c = Wh_GetStringSetting(L"finestre.angoli");
    g_corners = (c && wcscmp(c, L"windows") == 0) ? (int)Corners::Windows : (int)Corners::Square;
    Wh_FreeStringSetting(c);

    PCWSTR b = Wh_GetStringSetting(L"finestre.bordo");
    Border border = Border::Gold;
    if (b) {
        if (wcscmp(b, L"windows") == 0) border = Border::Windows;
        else if (wcscmp(b, L"invisibile") == 0) border = Border::Invisible;
        else if (wcscmp(b, L"grigio") == 0) border = Border::Grey;
        else if (wcscmp(b, L"personalizzato") == 0) border = Border::Custom;
    }
    Wh_FreeStringSetting(b);

    PCWSTR hex = Wh_GetStringSetting(L"finestre.colore");
    OgdColor parsed;
    AcquireSRWLockExclusive(&g_lock);
    if (ParseArgb(hex, &parsed)) g_custom = parsed;
    ReleaseSRWLockExclusive(&g_lock);
    Wh_FreeStringSetting(hex);
    g_border = (int)border;
    Wh_Log(L"angoli=%d bordo=%d", g_corners.load(), g_border.load());
}

// ---- corners: CTopLevelWindow::GetEffectiveCornerStyle ----
// 0 = not rounded (the value "Disable rounded corners" returns).
using GetEffectiveCornerStyle_t = int(WINAPI*)(void* pThis);
static GetEffectiveCornerStyle_t GetEffectiveCornerStyle_Original;
static int WINAPI GetEffectiveCornerStyle_Hook(void* pThis) {
    if (g_corners == (int)Corners::Square) return 0;
    return GetEffectiveCornerStyle_Original(pThis);
}

// ---- border colour: CWindowBorder::SetBorderParameters ----
using SetBorderParameters_t = long(WINAPI*)(void* pThis, const RECT& rect, float radius, int dpi,
                                            const OgdColor& color, int borderStyle, int shadowStyle);
static SetBorderParameters_t SetBorderParameters_Original;
static long WINAPI SetBorderParameters_Hook(void* pThis, const RECT& rect, float radius, int dpi,
                                            const OgdColor& color, int borderStyle, int shadowStyle) {
    int mode = g_border;
    // Windows' own colour, and maximized windows (DWM passes a transparent border): untouched.
    if (mode == (int)Border::Windows || color.a <= 0.001f) {
        return SetBorderParameters_Original(pThis, rect, radius, dpi, color, borderStyle, shadowStyle);
    }
    OgdColor c;
    switch (mode) {
        case (int)Border::Invisible: c = {0.0f, 0.0f, 0.0f, 0.0f}; break;
        case (int)Border::Grey: c = {0x2A / 255.0f, 0x2A / 255.0f, 0x36 / 255.0f, 1.0f}; break;   // #2A2A36
        case (int)Border::Custom:
            AcquireSRWLockShared(&g_lock);
            c = g_custom;
            ReleaseSRWLockShared(&g_lock);
            break;
        default: c = {0xE8 / 255.0f, 0xB8 / 255.0f, 0x4A / 255.0f, 1.0f}; break;                   // #E8B84A
    }
    return SetBorderParameters_Original(pThis, rect, radius, dpi, c, borderStyle, shadowStyle);
}

// Translucent/invisible colours need DWM to stop forcing an opaque edge.
using EdgeBorderMustBeOpaque_t = int(WINAPI*)(void* pThis);
static EdgeBorderMustBeOpaque_t EdgeBorderMustBeOpaque_Original;
static int WINAPI EdgeBorderMustBeOpaque_Hook(void* pThis) {
    if (g_border == (int)Border::Windows) return EdgeBorderMustBeOpaque_Original(pThis);
    return 0;
}

// Every window redraws its frame (colour change notice), so a new setting shows at once.
static void Redraw() {
    PostMessageW(HWND_BROADCAST, WM_DWMCOLORIZATIONCOLORCHANGED, 0, 0);
}

BOOL Init() {
    LoadSettings();
    HMODULE udwm = LoadLibraryW(L"uDWM.dll");
    if (!udwm) {
        Wh_Log(L"uDWM.dll non caricata: questo mod va incluso solo in dwm.exe");
        return FALSE;
    }
    WindhawkUtils::SYMBOL_HOOK udwmDllHooks[] = {
        {{LR"(private: enum CORNER_STYLE __cdecl CTopLevelWindow::GetEffectiveCornerStyle(void))"},
         (void**)&GetEffectiveCornerStyle_Original, (void*)GetEffectiveCornerStyle_Hook, true},
        {{LR"(public: long __cdecl CWindowBorder::SetBorderParameters(struct tagRECT const &,float,int,struct _D3DCOLORVALUE const &,enum CWindowBorder::BorderStyle,enum CWindowBorder::ShadowStyle))"},
         (void**)&SetBorderParameters_Original, (void*)SetBorderParameters_Hook, true},
        {{LR"(private: int __cdecl CTopLevelWindow::EdgeBorderMustBeOpaque(void))",
          LR"(private: int __cdecl CTopLevelWindow::EdgeBorderMustBeOpaque(void)const )"},
         (void**)&EdgeBorderMustBeOpaque_Original, (void*)EdgeBorderMustBeOpaque_Hook, true},
    };
    if (!WindhawkUtils::HookSymbols(udwm, udwmDllHooks, ARRAYSIZE(udwmDllHooks))) {
        Wh_Log(L"simboli di uDWM non trovati: questa versione di Windows non e supportata");
        return FALSE;
    }
    Wh_Log(L"angoli %s, bordo %s", GetEffectiveCornerStyle_Original ? L"ok" : L"NON agganciati",
           SetBorderParameters_Original ? L"ok" : L"NON agganciato");
    return TRUE;
}

void AfterInit() {
    Redraw();
}

void SettingsChanged() {
    LoadSettings();
    Redraw();
}

void Uninit() {
    Redraw();
}
}  // namespace Finestre

namespace Dischi {
enum class Style { Gauge, Ring, Pie, Classic };

static struct {
    Style style = Style::Gauge;
    bool gold = false;
    bool traffic = true;
    bool percent = true;
} g;

// Control ids of the drive property page (shell32), as in the Windows sources.
constexpr int kIdUsedColor = 0x3840 + 0x03;
constexpr int kIdFreeColor = 0x3840 + 0x04;
constexpr int kIdCacheColor = 697;

constexpr COLORREF kBlue = RGB(0x26, 0xA0, 0xDA);
constexpr COLORREF kGold = RGB(0xE8, 0xB8, 0x4A);
constexpr COLORREF kRed = RGB(0xDA, 0x26, 0x26);
constexpr COLORREF kGreen = RGB(0x3B, 0xAA, 0x4A);
constexpr COLORREF kYellow = RGB(0xF0, 0xC4, 0x1B);
constexpr COLORREF kDarkYellow = RGB(0xD9, 0x96, 0x00);
constexpr COLORREF kOrangeRed = RGB(0xE8, 0x5A, 0x24);
constexpr COLORREF kFree = RGB(0xE6, 0xE6, 0xE6);
constexpr COLORREF kEdge = RGB(0x8C, 0x8C, 0x8C);

// The last value drawn: the legend squares follow it (red when almost full).
static DWORD g_lastPer1000 = 0;

static COLORREF UsedColor(DWORD per1000) {
    if (per1000 > 900) return kRed;   // less than 10% free, like the bars on the drive icons
    if (g.traffic) {   // used: under 30% green, 30-50% blue, 50-65% yellow, 65-80% dark yellow, 80-90% orange red, over 90% red
        if (per1000 < 300) return kGreen;
        if (per1000 < 500) return kBlue;
        if (per1000 < 650) return kYellow;
        if (per1000 < 800) return kDarkYellow;
        return kOrangeRed;
    }
    return g.gold ? kGold : kBlue;
}

static void LoadSettings() {
    PCWSTR s = Wh_GetStringSetting(L"dischi.stile");
    g.style = Style::Gauge;
    if (s && wcscmp(s, L"anello") == 0) g.style = Style::Ring;
    else if (s && wcscmp(s, L"torta") == 0) g.style = Style::Pie;
    else if (s && wcscmp(s, L"classico") == 0) g.style = Style::Classic;
    Wh_FreeStringSetting(s);
    PCWSTR c = Wh_GetStringSetting(L"dischi.colore");
    g.gold = c && wcscmp(c, L"oro") == 0;
    g.traffic = !c || !*c || wcscmp(c, L"semaforo") == 0;
    Wh_FreeStringSetting(c);
    g.percent = Wh_GetIntSetting(L"dischi.percentuale") != 0;
}

// ---- drawing: 4x supersampled, then reduced with HALFTONE (smooth edges with plain GDI) ----
static void Solid(HDC dc, COLORREF fill, COLORREF line) {
    SelectObject(dc, GetStockObject(DC_BRUSH));
    SelectObject(dc, GetStockObject(DC_PEN));
    SetDCBrushColor(dc, fill);
    SetDCPenColor(dc, line);
}

// Used slice: from 12 o'clock, clockwise. GDI's Pie goes counter-clockwise from the first radial.
static void UsedSlice(HDC dc, int l, int t, int r, int b, double frac) {
    if (frac <= 0.0005) return;
    if (frac >= 0.9995) { Ellipse(dc, l, t, r, b); return; }
    const double pi = 3.14159265358979323846;
    double cx = (l + r) / 2.0, cy = (t + b) / 2.0, R = (r - l) * 2.0;
    double a0 = pi / 2 - 2 * pi * frac, a1 = pi / 2;
    Pie(dc, l, t, r, b, (int)std::lround(cx + R * std::cos(a0)), (int)std::lround(cy - R * std::sin(a0)),
        (int)std::lround(cx + R * std::cos(a1)), (int)std::lround(cy - R * std::sin(a1)));
}

// ---- Quadrante #OGD: 270 degrees made of 24 segments, gold reference ticks inside, gold dot where the used space ends ----
// Angles in degrees on screen (y down): 0 = 3 o'clock, growing clockwise; the dial starts at 135 (bottom left).
constexpr int kSegments = 24;
constexpr double kStart = 135.0, kSpan = 270.0;

static POINT OnCircle(double cx, double cy, double R, double deg) {
    double a = deg * 3.14159265358979323846 / 180.0;
    return POINT{(LONG)std::lround(cx + R * std::cos(a)), (LONG)std::lround(cy + R * std::sin(a))};
}

static HPEN GeoPen(int width, COLORREF c, DWORD cap) {
    LOGBRUSH lb{BS_SOLID, c, 0};
    return ExtCreatePen(PS_GEOMETRIC | PS_SOLID | cap | PS_JOIN_ROUND, width < 1 ? 1 : width, &lb, 0, nullptr);
}

static void DrawGauge(HDC dc, double cx, double cy, int d, int k, double frac, COLORREF used, COLORREF back) {
    int th = d * 11 / 100;                                // segment thickness
    int dr = th * 62 / 100;                               // radius of the end dot
    double R = d / 2.0 - dr - 2 * k;                      // centre line of the segments: the dot stays inside
    double step = kSpan / kSegments, gap = 3.0;           // degrees
    int lit = (int)std::lround(frac * kSegments);
    if (frac > 0.0005 && lit == 0) lit = 1;
    SetArcDirection(dc, AD_CLOCKWISE);
    SelectObject(dc, GetStockObject(NULL_BRUSH));
    HPEN on = GeoPen(th, used, PS_ENDCAP_FLAT), off = GeoPen(th, kFree, PS_ENDCAP_FLAT);
    HGDIOBJ old = SelectObject(dc, off);
    for (int i = 0; i < kSegments; i++) {
        double a0 = kStart + i * step + gap / 2, a1 = kStart + (i + 1) * step - gap / 2;
        SelectObject(dc, i < lit ? on : off);
        POINT p0 = OnCircle(cx, cy, R, a0), p1 = OnCircle(cx, cy, R, a1);
        Arc(dc, (int)std::lround(cx - R), (int)std::lround(cy - R), (int)std::lround(cx + R), (int)std::lround(cy + R),
            p0.x, p0.y, p1.x, p1.y);
    }
    // Gold ticks every 25%, just inside the dial.
    HPEN tick = GeoPen(th / 5 > 2 * k ? th / 5 : 2 * k, kGold, PS_ENDCAP_ROUND);
    SelectObject(dc, tick);
    double r0 = R - th * 1.05, r1 = R - th * 0.75;
    for (int i = 0; i <= 4; i++) {
        double a = kStart + i * kSpan / 4;
        POINT p0 = OnCircle(cx, cy, r0, a), p1 = OnCircle(cx, cy, r1, a);
        MoveToEx(dc, p0.x, p0.y, nullptr);
        LineTo(dc, p1.x, p1.y);
    }
    // Dot at the end of the used part: white with a gold edge, visible on green, yellow and red alike.
    (void)back;
    HPEN ring = GeoPen(th / 4 > k ? th / 4 : k, kGold, PS_ENDCAP_ROUND);
    SelectObject(dc, ring);
    SelectObject(dc, GetStockObject(DC_BRUSH));
    SetDCBrushColor(dc, RGB(0xFF, 0xFF, 0xFF));
    POINT c = OnCircle(cx, cy, R, kStart + lit * step);
    Ellipse(dc, c.x - dr, c.y - dr, c.x + dr, c.y + dr);
    SelectObject(dc, old);
    DeleteObject(on); DeleteObject(off); DeleteObject(tick); DeleteObject(ring);
}

// Text drawn after the reduction, at screen size: ClearType stays sharp.
static void GaugeText(HDC dc, int w, int h, int dOut, DWORD per1000, HFONT font, bool gauge) {
    LOGFONTW lf{};
    if (!GetObjectW(font ? font : GetStockObject(DEFAULT_GUI_FONT), sizeof(lf), &lf)) return;
    lf.lfQuality = CLEARTYPE_QUALITY;
    LOGFONTW big = lf;
    big.lfHeight = -(dOut * (gauge ? 24 : 18) / 100);
    big.lfWeight = FW_SEMIBOLD;
    big.lfWidth = 0;
    HFONT fBig = CreateFontIndirectW(&big);
    wchar_t text[16];
    swprintf(text, 16, L"%u%%", (unsigned)((per1000 + 5) / 10));
    SetBkMode(dc, TRANSPARENT);
    HGDIOBJ old = SelectObject(dc, fBig);
    SetTextColor(dc, per1000 > 900 ? kRed : GetSysColor(COLOR_WINDOWTEXT));
    RECT tr{0, 0, w, h};
    if (gauge) tr.top -= dOut * 4 / 100, tr.bottom -= dOut * 4 / 100;
    DrawTextW(dc, text, -1, &tr, DT_CENTER | DT_VCENTER | DT_SINGLELINE | DT_NOPREFIX);
    if (gauge) {
        LOGFONTW small = lf;
        small.lfHeight = -(dOut * 9 / 100 > 10 ? dOut * 9 / 100 : 10);
        small.lfWidth = 0;
        HFONT fSmall = CreateFontIndirectW(&small);
        SelectObject(dc, fSmall);
        SetTextColor(dc, GetSysColor(COLOR_GRAYTEXT));
        RECT ur{0, h / 2 + dOut * 12 / 100, w, h / 2 + dOut * 26 / 100};
        DrawTextW(dc, L"usato", -1, &ur, DT_CENTER | DT_TOP | DT_SINGLELINE | DT_NOPREFIX);
        SelectObject(dc, old);
        DeleteObject(fSmall);
    }
    SelectObject(dc, old);
    DeleteObject(fBig);
}

static void DrawOgdChart(HDC target, const RECT& rc, DWORD per1000, HFONT font) {
    int w = rc.right - rc.left, h = rc.bottom - rc.top;
    if (w < 8 || h < 8) return;
    const int k = 4;
    COLORREF back = GetPixel(target, rc.left + 1, rc.top + 1);   // the page's own background
    if (back == CLR_INVALID) back = GetSysColor(COLOR_WINDOW);

    HDC mem = CreateCompatibleDC(target);
    HBITMAP bmp = CreateCompatibleBitmap(target, w * k, h * k);
    HGDIOBJ oldBmp = SelectObject(mem, bmp);
    RECT all{0, 0, w * k, h * k};
    SetDCBrushColor(mem, back);
    FillRect(mem, &all, (HBRUSH)GetStockObject(DC_BRUSH));

    int d = (h < w ? h : w) * k - 2 * k;                 // circle diameter
    int l = (w * k - d) / 2, t = (h * k - d) / 2, r = l + d, b = t + d;
    double frac = per1000 / 1000.0;
    COLORREF used = UsedColor(per1000);

    if (g.style == Style::Gauge) {
        DrawGauge(mem, (l + r) / 2.0, (t + b) / 2.0, d, k, frac, used, back);
    } else {
        Solid(mem, kFree, kFree);
        Ellipse(mem, l, t, r, b);
        Solid(mem, used, used);
        UsedSlice(mem, l, t, r, b, frac);
    }
    if (g.style == Style::Ring) {
        int th = d * 22 / 100;                           // ring thickness
        Solid(mem, back, back);
        Ellipse(mem, l + th, t + th, r - th, b - th);
    }

    HDC out = CreateCompatibleDC(target);
    HBITMAP outBmp = CreateCompatibleBitmap(target, w, h);
    HGDIOBJ oldOut = SelectObject(out, outBmp);
    SetStretchBltMode(out, HALFTONE);
    SetBrushOrgEx(out, 0, 0, nullptr);
    StretchBlt(out, 0, 0, w, h, mem, 0, 0, w * k, h * k, SRCCOPY);

    if ((g.style == Style::Ring || g.style == Style::Gauge) && g.percent)
        GaugeText(out, w, h, d / k, per1000, font, g.style == Style::Gauge);
    BitBlt(target, rc.left, rc.top, w, h, out, 0, 0, SRCCOPY);

    SelectObject(out, oldOut);
    DeleteObject(outBmp);
    DeleteDC(out);
    SelectObject(mem, oldBmp);
    DeleteObject(bmp);
    DeleteDC(mem);
}

// ---- hooks ----

// Windows' 3D pie (wpdshext.dll), used for the classic style.
using DrawPie3D_t = void(__fastcall*)(HDC, LPCRECT, UINT, UINT, const unsigned long*);
static DrawPie3D_t g_drawPie3D;

// shell32 DrawPie: the chart of the General page.
using DrawPie_t = int(__fastcall*)(HDC, LPRECT, DWORD, DWORD);
static DrawPie_t DrawPie_Original;
static int __fastcall DrawPie_Hook(HDC hdc, LPRECT prc, DWORD per1000, DWORD perCache1000) {
    if (per1000 > 1000) per1000 = 1000;
    g_lastPer1000 = per1000;
    HWND wnd = WindowFromDC(hdc);
    HWND parent = wnd ? GetParent(wnd) : nullptr;
    if (!parent) return DrawPie_Original(hdc, prc, per1000, perCache1000);

    HDC pdc = GetDC(parent);
    if (!pdc) return DrawPie_Original(hdc, prc, per1000, perCache1000);
    RECT rc;
    GetWindowRect(wnd, &rc);
    MapWindowPoints(HWND_DESKTOP, parent, (LPPOINT)&rc, 2);
    int dpiX = GetDeviceCaps(pdc, LOGPIXELSX), dpiY = GetDeviceCaps(pdc, LOGPIXELSY);
    // The pie control is narrower than the space it owns on the page (same margins Windows XP used).
    rc.left -= MulDiv(39, dpiX, 96);
    rc.right += MulDiv(26, dpiX, 96);
    rc.bottom += MulDiv(5, dpiY, 96);

    if (g.style == Style::Classic && g_drawPie3D) {
        g_drawPie3D(pdc, &rc, per1000, (rc.bottom - rc.top) / 6, nullptr);
    } else {
        HFONT font = (HFONT)SendMessageW(parent, WM_GETFONT, 0, 0);
        DrawOgdChart(pdc, rc, per1000, font);
    }
    ReleaseDC(parent, pdc);
    // The used/free legend squares are redrawn with the matching colour.
    InvalidateRect(GetDlgItem(parent, kIdUsedColor), nullptr, TRUE);
    return 0;
}

// The legend squares (owner-drawn).
using DrvPrshtDrawItem_t = void(__fastcall*)(void*, LPDRAWITEMSTRUCT);
static DrvPrshtDrawItem_t DrvPrshtDrawItem_Original;
static void __fastcall DrvPrshtDrawItem_Hook(void* page, LPDRAWITEMSTRUCT di) {
    COLORREF c;
    switch (di->CtlID) {
        case kIdUsedColor: case kIdCacheColor: c = UsedColor(g_lastPer1000); break;
        case kIdFreeColor: c = kFree; break;
        default: DrvPrshtDrawItem_Original(page, di); return;
    }
    SetDCBrushColor(di->hDC, c);
    FillRect(di->hDC, &di->rcItem, (HBRUSH)GetStockObject(DC_BRUSH));
    SetDCBrushColor(di->hDC, kEdge);
    FrameRect(di->hDC, &di->rcItem, (HBRUSH)GetStockObject(DC_BRUSH));
}

BOOL Init() {
    LoadSettings();

    // Optional: without it the classic style falls back to the #OGD pie.
    if (HMODULE wpd = LoadLibraryExW(L"wpdshext.dll", nullptr, LOAD_LIBRARY_SEARCH_SYSTEM32)) {
        WindhawkUtils::SYMBOL_HOOK wpdshextDllHooks[] = {
            {{LR"(void __cdecl _DrawPie(struct HDC__ *,struct tagRECT const *,unsigned int,unsigned int,unsigned long const *))"},
             (void**)&g_drawPie3D, nullptr, true},
        };
        WindhawkUtils::HookSymbols(wpd, wpdshextDllHooks, ARRAYSIZE(wpdshextDllHooks));
    }

    HMODULE shell32 = LoadLibraryExW(L"shell32.dll", nullptr, LOAD_LIBRARY_SEARCH_SYSTEM32);
    if (!shell32) return FALSE;
    WindhawkUtils::SYMBOL_HOOK shell32DllHooks[] = {
        {{LR"(void __cdecl _DrvPrshtDrawItem(struct DRIVEPROPSHEETPAGE const *,struct tagDRAWITEMSTRUCT const *))"},
         (void**)&DrvPrshtDrawItem_Original, (void*)DrvPrshtDrawItem_Hook, false},
        {{L"DrawPie"}, (void**)&DrawPie_Original, (void*)DrawPie_Hook, false},
    };
    if (!WindhawkUtils::HookSymbols(shell32, shell32DllHooks, ARRAYSIZE(shell32DllHooks))) {
        Wh_Log(L"simboli di shell32 non trovati: questa versione di Windows non e supportata");
        return FALSE;
    }
    Wh_Log(L"pronto: stile %d, torta 3D %s", (int)g.style, g_drawPie3D ? L"disponibile" : L"non trovata");
    return TRUE;
}

void SettingsChanged() {
    LoadSettings();
}
}  // namespace Dischi

namespace Barra {
struct Settings {
    bool nearTray = true;
    bool cpu = true, ram = true;
    std::vector<wchar_t> drives;
    int seconds = 2;
    int margin = 8;
};
static Settings g_s;
static SRWLOCK g_lock = SRWLOCK_INIT;

static void LoadSettings() {
    Settings s;
    PCWSTR v = Wh_GetStringSetting(L"barra.posizione");
    s.nearTray = !(v && wcscmp(v, L"sinistra") == 0);
    Wh_FreeStringSetting(v);
    s.cpu = Wh_GetIntSetting(L"barra.cpu") != 0;
    s.ram = Wh_GetIntSetting(L"barra.ram") != 0;
    v = Wh_GetStringSetting(L"barra.dischi");
    for (const wchar_t* p = v; p && *p; p++) {
        wchar_t c = towupper(*p);
        if (c >= L'A' && c <= L'Z' && std::find(s.drives.begin(), s.drives.end(), c) == s.drives.end()) s.drives.push_back(c);
    }
    Wh_FreeStringSetting(v);
    s.seconds = std::clamp(Wh_GetIntSetting(L"barra.secondi"), 1, 60);
    s.margin = std::clamp(Wh_GetIntSetting(L"barra.margine"), 0, 400);
    AcquireSRWLockExclusive(&g_lock);
    g_s = s;
    ReleaseSRWLockExclusive(&g_lock);
}

// ---------------- measurements ----------------

static ULONGLONG Ft(const FILETIME& f) { return ((ULONGLONG)f.dwHighDateTime << 32) | f.dwLowDateTime; }
static ULONGLONG g_idle, g_total;

static int CpuPercent() {
    FILETIME idle, kernel, user;
    if (!GetSystemTimes(&idle, &kernel, &user)) return -1;
    ULONGLONG i = Ft(idle), t = Ft(kernel) + Ft(user);   // kernel time includes idle time
    int pct = -1;
    if (g_total && t > g_total) pct = (int)(100 - (i - g_idle) * 100 / (t - g_total));
    g_idle = i; g_total = t;
    return std::clamp(pct, -1, 100);
}

static int RamPercent() {
    MEMORYSTATUSEX m{sizeof(m)};
    return GlobalMemoryStatusEx(&m) ? (int)m.dwMemoryLoad : -1;
}

struct Item { std::wstring label, value; float fill; bool red; };

static std::vector<Item> Measure(const Settings& s) {
    std::vector<Item> out;
    wchar_t buf[48];
    int cpu = CpuPercent();   // always sampled, so the next reading has a baseline
    if (s.cpu) {
        if (cpu >= 0) swprintf(buf, 48, L"%d%%", cpu); else wcscpy(buf, L"--");
        out.push_back({L"CPU", buf, cpu < 0 ? 0 : cpu / 100.0f, cpu > 90});
    }
    if (s.ram) {
        int r = RamPercent();
        if (r >= 0) swprintf(buf, 48, L"%d%%", r); else wcscpy(buf, L"--");
        out.push_back({L"RAM", buf, r < 0 ? 0 : r / 100.0f, r > 90});
    }
    for (wchar_t l : s.drives) {
        wchar_t root[] = {l, L':', L'\\', 0}, label[] = {l, L':', 0};
        ULARGE_INTEGER avail{}, total{}, freeAll{};
        if (GetDiskFreeSpaceExW(root, &avail, &total, &freeAll) && total.QuadPart) {
            double gb = avail.QuadPart / 1073741824.0;
            if (gb >= 1000) swprintf(buf, 48, L"%.1f TB", gb / 1024); else swprintf(buf, 48, L"%.0f GB", gb);
            out.push_back({label, buf, (float)((total.QuadPart - avail.QuadPart) / (double)total.QuadPart),
                           avail.QuadPart * 10 < total.QuadPart});
        } else {
            out.push_back({label, L"--", 0, false});
        }
    }
    return out;
}

// ---------------- window ----------------

static const wchar_t kClass[] = L"OGD.RetroShell.Barra";
constexpr UINT WM_OGD_RELOAD = WM_APP + 1;
constexpr UINT_PTR kTimer = 1;
static HWND g_wnd, g_tray;
static HANDLE g_thread;
static HANDLE g_stop;   // set by Wh_ModUninit: every wait of the thread also watches it
static ULONG_PTR g_gdiplus;
static UINT g_taskbarCreated;

static bool LightTheme() {
    DWORD v = 0, size = sizeof(v);
    RegGetValueW(HKEY_CURRENT_USER, L"Software\\Microsoft\\Windows\\CurrentVersion\\Themes\\Personalize",
                 L"SystemUsesLightTheme", RRF_RT_REG_DWORD, nullptr, &v, &size);
    return v != 0;
}

// The taskbar of this explorer process (another explorer.exe may own it).
static HWND OwnTray() {
    HWND t = FindWindowW(L"Shell_TrayWnd", nullptr);
    DWORD pid = 0;
    if (t) GetWindowThreadProcessId(t, &pid);
    return pid == GetCurrentProcessId() ? t : nullptr;
}

static void Paint() {
    if (!g_wnd) return;
    if (!g_tray || !IsWindow(g_tray)) {
        g_tray = OwnTray();
        if (!g_tray) { ShowWindow(g_wnd, SW_HIDE); return; }
        SetWindowLongPtrW(g_wnd, GWLP_HWNDPARENT, (LONG_PTR)g_tray);   // owned: stays above the taskbar
    }
    AcquireSRWLockShared(&g_lock);
    Settings s = g_s;
    ReleaseSRWLockShared(&g_lock);

    RECT tb; GetWindowRect(g_tray, &tb);
    HMONITOR mon = MonitorFromWindow(g_tray, MONITOR_DEFAULTTONEAREST);
    MONITORINFO mi{sizeof(mi)}; GetMonitorInfoW(mon, &mi);
    RECT vis; IntersectRect(&vis, &tb, &mi.rcMonitor);
    int tbH = tb.bottom - tb.top, tbW = tb.right - tb.left;
    // Auto-hidden or vertical taskbar: nothing to show.
    if (tbH <= 0 || tbW < tbH * 3 || (vis.bottom - vis.top) < tbH / 2) { ShowWindow(g_wnd, SW_HIDE); return; }

    auto items = Measure(s);
    if (items.empty()) { ShowWindow(g_wnd, SW_HIDE); return; }

    UINT dpi = GetDpiForWindow(g_tray); if (!dpi) dpi = 96;
    float k = dpi / 96.0f;
    auto px = [&](float v) { return v * k; };

    bool light = LightTheme();
    Color cText = light ? Color(255, 0x1D, 0x1A, 0x14) : Color(255, 0xF2, 0xEF, 0xE6);
    Color cLabel = light ? Color(255, 0x6A, 0x60, 0x50) : Color(255, 0xE8, 0xB8, 0x4A);
    Color cTrack = light ? Color(255, 0xD0, 0xD0, 0xD0) : Color(140, 0xE6, 0xE6, 0xE6);
    Color cBlue(255, 0x26, 0xA0, 0xDA), cRed(255, 0xDA, 0x26, 0x26);

    FontFamily fam(L"Segoe UI");
    Font fLabel(&fam, px(10), FontStyleBold, UnitPixel);
    Font fValue(&fam, px(12), FontStyleRegular, UnitPixel);

    // Widths, measured first.
    std::vector<float> widths;
    float gap = px(12), total = 0;
    {
        Bitmap scratch(1, 1, PixelFormat32bppPARGB);
        Graphics g(&scratch);
        g.SetTextRenderingHint(TextRenderingHintAntiAliasGridFit);
        for (auto& it : items) {
            RectF a, b;
            g.MeasureString(it.label.c_str(), -1, &fLabel, PointF(0, 0), &a);
            g.MeasureString(it.value.c_str(), -1, &fValue, PointF(0, 0), &b);
            float w = std::max(a.Width + b.Width, px(46));
            widths.push_back(w);
            total += w;
        }
        total += gap * (items.size() - 1) + px(4);
    }
    int w = (int)total + 1, h = tbH;
    int m = (int)px((float)s.margin);
    int x = tb.left + m;
    if (s.nearTray) {
        HWND notify = FindWindowExW(g_tray, nullptr, L"TrayNotifyWnd", nullptr);
        RECT nr;
        if (notify && GetWindowRect(notify, &nr) && nr.right > nr.left) x = nr.left - m - w;
        else x = tb.right - (int)px(320) - m - w;   // no tray window: keep clear of the clock area
    }
    int y = tb.top;

    BITMAPINFO bi{}; bi.bmiHeader = {sizeof(BITMAPINFOHEADER), w, -h, 1, 32, BI_RGB};
    void* bits = nullptr;
    HDC screen = GetDC(nullptr);
    HDC mem = CreateCompatibleDC(screen);
    HBITMAP dib = CreateDIBSection(screen, &bi, DIB_RGB_COLORS, &bits, nullptr, 0);
    HGDIOBJ old = SelectObject(mem, dib);
    {
        Bitmap surface(w, h, w * 4, PixelFormat32bppPARGB, (BYTE*)bits);
        Graphics g(&surface);
        // An almost invisible backdrop keeps the text crisp (ClearType needs an opaque-ish surface).
        g.Clear(Color(1, 0, 0, 0));
        g.SetTextRenderingHint(TextRenderingHintAntiAliasGridFit);
        SolidBrush bText(cText), bLabel(cLabel), bTrack(cTrack), bBlue(cBlue), bRed(cRed);
        float cx = px(2);
        float textY = h / 2.0f - px(11), barY = h / 2.0f + px(6), barH = std::max(2.0f, px(3));
        for (size_t i = 0; i < items.size(); i++) {
            const auto& it = items[i];
            RectF a;
            g.MeasureString(it.label.c_str(), -1, &fLabel, PointF(0, 0), &a);
            g.DrawString(it.label.c_str(), -1, &fLabel, PointF(cx, textY + px(2)), &bLabel);
            g.DrawString(it.value.c_str(), -1, &fValue, PointF(cx + a.Width - px(2), textY), &bText);
            g.FillRectangle(&bTrack, cx, barY, widths[i], barH);
            g.FillRectangle(it.red ? &bRed : &bBlue, cx, barY, widths[i] * std::clamp(it.fill, 0.0f, 1.0f), barH);
            cx += widths[i] + gap;
        }
    }
    POINT pos{x, y}, src{0, 0}; SIZE size{w, h};
    BLENDFUNCTION blend{AC_SRC_OVER, 0, 255, AC_SRC_ALPHA};
    UpdateLayeredWindow(g_wnd, screen, &pos, &size, mem, &src, 0, &blend, ULW_ALPHA);
    SelectObject(mem, old);
    DeleteObject(dib);
    DeleteDC(mem);
    ReleaseDC(nullptr, screen);
    if (!IsWindowVisible(g_wnd)) ShowWindow(g_wnd, SW_SHOWNOACTIVATE);
}

static void Arm() {
    AcquireSRWLockShared(&g_lock);
    int sec = g_s.seconds;
    ReleaseSRWLockShared(&g_lock);
    SetTimer(g_wnd, kTimer, sec * 1000, nullptr);
}

static LRESULT CALLBACK WndProc(HWND w, UINT msg, WPARAM wp, LPARAM lp) {
    if (msg == g_taskbarCreated && g_taskbarCreated) { g_tray = nullptr; Paint(); return 0; }
    switch (msg) {
        case WM_TIMER:
            if (WaitForSingleObject(g_stop, 0) == WAIT_OBJECT_0) { DestroyWindow(w); return 0; }
            Paint();
            return 0;
        case WM_OGD_RELOAD: LoadSettings(); Arm(); Paint(); return 0;
        case WM_DISPLAYCHANGE: case WM_SETTINGCHANGE: case WM_DPICHANGED: Paint(); return 0;
        case WM_MOUSEACTIVATE: return MA_NOACTIVATE;
        case WM_CLOSE: DestroyWindow(w); return 0;
        case WM_DESTROY: KillTimer(w, kTimer); PostQuitMessage(0); return 0;
    }
    return DefWindowProcW(w, msg, wp, lp);
}

static HMODULE ThisModule() {
    HMODULE m = nullptr;
    GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS | GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
                       (LPCWSTR)&ThisModule, &m);
    return m;
}

static DWORD WINAPI UiThread(LPVOID) {
    // Only the explorer.exe that owns the taskbar shows the panel; wait for it at logon.
    for (int i = 0; i < 120 && !(g_tray = OwnTray()); i++) {
        if (FindWindowW(L"Shell_TrayWnd", nullptr)) return 0;   // the taskbar belongs to another explorer.exe
        if (WaitForSingleObject(g_stop, 500) == WAIT_OBJECT_0) return 0;
    }
    if (!g_tray) return 0;

    SetThreadDpiAwarenessContext(DPI_AWARENESS_CONTEXT_PER_MONITOR_AWARE_V2);
    WNDCLASSW wc{}; wc.lpfnWndProc = WndProc; wc.hInstance = ThisModule(); wc.lpszClassName = kClass;
    RegisterClassW(&wc);
    g_taskbarCreated = RegisterWindowMessageW(L"TaskbarCreated");
    g_wnd = CreateWindowExW(WS_EX_LAYERED | WS_EX_TRANSPARENT | WS_EX_TOOLWINDOW | WS_EX_NOACTIVATE, kClass,
                            L"OGD Barra", WS_POPUP, 0, 0, 1, 1, g_tray, nullptr, wc.hInstance, nullptr);
    if (!g_wnd) { UnregisterClassW(kClass, wc.hInstance); return 1; }
    // Uninit may have run while the window was being created: it could not post WM_CLOSE to it.
    if (WaitForSingleObject(g_stop, 0) == WAIT_OBJECT_0) DestroyWindow(g_wnd);
    CpuPercent();   // baseline for the first reading
    Paint();
    Arm();
    MSG msg;
    while (GetMessageW(&msg, nullptr, 0, 0) > 0) { TranslateMessage(&msg); DispatchMessageW(&msg); }
    g_wnd = nullptr;
    UnregisterClassW(kClass, wc.hInstance);
    return 0;
}

BOOL Init() {
    LoadSettings();
    GdiplusStartupInput in;
    if (GdiplusStartup(&g_gdiplus, &in, nullptr) != Ok) return FALSE;
    g_stop = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    g_thread = g_stop ? CreateThread(nullptr, 0, UiThread, nullptr, 0, nullptr) : nullptr;
    return g_thread != nullptr;
}

void SettingsChanged() {
    if (g_wnd) PostMessageW(g_wnd, WM_OGD_RELOAD, 0, 0);
    else LoadSettings();
}

void Uninit() {
    if (g_stop) SetEvent(g_stop);
    if (g_wnd) PostMessageW(g_wnd, WM_CLOSE, 0, 0);
    if (g_thread) {
        // The thread must be gone before the DLL is unloaded: its code lives in this DLL.
        // WM_CLOSE ends it at once; if it was still creating the window, the next timer tick does.
        WaitForSingleObject(g_thread, INFINITE);
        CloseHandle(g_thread);
    }
    if (g_stop) CloseHandle(g_stop);
    GdiplusShutdown(g_gdiplus);
}
}  // namespace Barra

namespace Desktop {
// ---------------- settings ----------------

struct Settings {
    std::wstring position = L"altoDestra";
    int margin = 48;
    int scale = 100;
    std::wstring colors = L"ogd";
    bool seconds = false;
    bool date = true;
    bool cpu = true;
    bool ram = true;
    std::vector<wchar_t> drives;
};
static Settings g_s;
static SRWLOCK g_lock = SRWLOCK_INIT;

static void LoadSettings() {
    Settings s;
    PCWSTR v = Wh_GetStringSetting(L"desktop.posizione"); if (v && *v) s.position = v; Wh_FreeStringSetting(v);
    s.margin = std::clamp(Wh_GetIntSetting(L"desktop.margine"), 0, 2000);
    s.scale = std::clamp(Wh_GetIntSetting(L"desktop.scala"), 40, 400);
    v = Wh_GetStringSetting(L"desktop.colori"); if (v && *v) s.colors = v; Wh_FreeStringSetting(v);
    s.seconds = Wh_GetIntSetting(L"desktop.secondi") != 0;
    s.date = Wh_GetIntSetting(L"desktop.data") != 0;
    s.cpu = Wh_GetIntSetting(L"desktop.cpu") != 0;
    s.ram = Wh_GetIntSetting(L"desktop.ram") != 0;
    v = Wh_GetStringSetting(L"desktop.dischi");
    for (const wchar_t* p = v; p && *p; p++) {
        wchar_t c = towupper(*p);
        if (c >= L'A' && c <= L'Z' && std::find(s.drives.begin(), s.drives.end(), c) == s.drives.end()) s.drives.push_back(c);
    }
    Wh_FreeStringSetting(v);
    AcquireSRWLockExclusive(&g_lock);
    g_s = s;
    ReleaseSRWLockExclusive(&g_lock);
}

// ---------------- drawing ----------------

static const wchar_t kClass[] = L"OGD.RetroShell.Desktop";
constexpr UINT WM_OGD_RELOAD = WM_APP + 1;
constexpr UINT_PTR kTimer = 1;
static HWND g_wnd;
static HANDLE g_thread;
static HANDLE g_stop;   // set on uninit: every wait of the thread also watches it
static ULONG_PTR g_gdiplus;

struct DriveLine { wchar_t letter; double freeGb, totalGb; bool ok; };

static std::vector<DriveLine> MeasureDrives(const std::vector<wchar_t>& letters) {
    std::vector<DriveLine> out;
    for (wchar_t l : letters) {
        wchar_t root[] = {l, L':', L'\\', 0};
        ULARGE_INTEGER avail{}, total{}, freeAll{};
        DriveLine d{l, 0, 0, false};
        if (GetDiskFreeSpaceExW(root, &avail, &total, &freeAll) && total.QuadPart) {
            d.freeGb = avail.QuadPart / 1073741824.0;
            d.totalGb = total.QuadPart / 1073741824.0;
            d.ok = true;
        }
        out.push_back(d);
    }
    return out;
}

// CPU in use since the previous call (GetSystemTimes: kernel time includes idle).
static int CpuPercent() {
    static ULONGLONG lastIdle, lastTotal;
    FILETIME fi, fk, fu;
    if (!GetSystemTimes(&fi, &fk, &fu)) return -1;
    auto q = [](FILETIME f) { return ((ULONGLONG)f.dwHighDateTime << 32) | f.dwLowDateTime; };
    ULONGLONG idle = q(fi), total = q(fk) + q(fu);
    ULONGLONG dIdle = idle - lastIdle, dTotal = total - lastTotal;
    bool first = lastTotal == 0;
    lastIdle = idle; lastTotal = total;
    if (first || !dTotal) return -1;
    return (int)std::clamp<LONGLONG>((LONGLONG)(100 - dIdle * 100 / dTotal), 0, 100);
}

static std::wstring Now(bool seconds, bool withDate, std::wstring* dateOut) {
    SYSTEMTIME st; GetLocalTime(&st);
    wchar_t t[32];
    if (seconds) swprintf(t, 32, L"%02u:%02u:%02u", st.wHour, st.wMinute, st.wSecond);
    else swprintf(t, 32, L"%02u:%02u", st.wHour, st.wMinute);
    if (withDate) {
        wchar_t d[96] = L"";
        GetDateFormatEx(L"it-IT", 0, &st, L"dddd d MMMM yyyy", d, 96, nullptr);
        *dateOut = d;
    }
    return t;
}

static void Paint() {
    if (!g_wnd) return;
    AcquireSRWLockShared(&g_lock);
    Settings s = g_s;
    ReleaseSRWLockShared(&g_lock);

    UINT dpi = GetDpiForWindow(g_wnd); if (!dpi) dpi = 96;
    float k = dpi / 96.0f * s.scale / 100.0f;
    auto px = [&](float v) { return (int)(v * k + 0.5f); };

    std::wstring date;
    std::wstring time = Now(s.seconds, s.date, &date);
    auto drives = MeasureDrives(s.drives);
    std::wstring sys;
    if (s.cpu) {
        int c = CpuPercent();
        wchar_t t[32]; if (c >= 0) swprintf(t, 32, L"CPU %d%%", c); else swprintf(t, 32, L"CPU --");
        sys = t;
    }
    if (s.ram) {
        MEMORYSTATUSEX ms{sizeof(ms)};
        if (GlobalMemoryStatusEx(&ms)) {
            wchar_t t[64];
            swprintf(t, 64, L"RAM %lu%%  (%.1f di %.0f GB)", ms.dwMemoryLoad,
                     (ms.ullTotalPhys - ms.ullAvailPhys) / 1073741824.0, ms.ullTotalPhys / 1073741824.0);
            if (!sys.empty()) sys += L"     ";
            sys += t;
        }
    }

    Color cTime(255, 0xE8, 0xB8, 0x4A), cText(255, 0xF2, 0xEF, 0xE6), cShadow(150, 0, 0, 0);
    if (s.colors == L"chiaro") { cTime = Color(255, 255, 255, 255); cText = Color(235, 255, 255, 255); }
    else if (s.colors == L"scuro") { cTime = Color(255, 0x1D, 0x1A, 0x14); cText = Color(255, 0x3A, 0x36, 0x2E); cShadow = Color(90, 255, 255, 255); }

    FontFamily famTime(L"Segoe UI Variable Display"), famText(L"Segoe UI");
    FontFamily* ft = famTime.IsAvailable() ? &famTime : &famText;
    Font fTime(ft, (REAL)px(64), FontStyleRegular, UnitPixel);
    Font fDate(&famText, (REAL)px(18), FontStyleRegular, UnitPixel);
    Font fDrive(&famText, (REAL)px(14), FontStyleRegular, UnitPixel);

    // Size: measured on a scratch surface.
    int w = px(360), h = 0;
    {
        Bitmap scratch(1, 1, PixelFormat32bppPARGB);
        Graphics g(&scratch);
        RectF r;
        g.MeasureString(time.c_str(), -1, &fTime, PointF(0, 0), &r); w = std::max(w, (int)r.Width + px(16));
        h += (int)r.Height;
        if (s.date) {
            g.MeasureString(date.c_str(), -1, &fDate, PointF(0, 0), &r);
            w = std::max(w, (int)r.Width + px(16));
            h += (int)r.Height + px(2);
        }
        if (!sys.empty()) {
            g.MeasureString(sys.c_str(), -1, &fDrive, PointF(0, 0), &r);
            w = std::max(w, (int)r.Width + px(16));
            h += (int)r.Height + px(6);
        }
    }
    int rowH = px(34);
    h += px(10) + (int)drives.size() * rowH + px(8);

    // Position on the primary monitor's work area.
    HMONITOR mon = MonitorFromPoint(POINT{0, 0}, MONITOR_DEFAULTTOPRIMARY);
    MONITORINFO mi{sizeof(mi)}; GetMonitorInfoW(mon, &mi);
    RECT wa = mi.rcWork; int m = px((float)s.margin);
    bool right = s.position == L"altoDestra" || s.position == L"bassoDestra";
    bool bottom = s.position == L"bassoDestra" || s.position == L"bassoSinistra";
    int x = right ? wa.right - m - w : wa.left + m, y = bottom ? wa.bottom - m - h : wa.top + m;
    if (s.position == L"centro") { x = (wa.left + wa.right - w) / 2; y = (wa.top + wa.bottom - h) / 2; }
    StringAlignment align = right ? StringAlignmentFar : (s.position == L"centro" ? StringAlignmentCenter : StringAlignmentNear);

    // Premultiplied 32-bit surface for UpdateLayeredWindow.
    BITMAPINFO bi{}; bi.bmiHeader = {sizeof(BITMAPINFOHEADER), w, -h, 1, 32, BI_RGB};
    void* bits = nullptr;
    HDC screen = GetDC(nullptr);
    HDC mem = CreateCompatibleDC(screen);
    HBITMAP dib = CreateDIBSection(screen, &bi, DIB_RGB_COLORS, &bits, nullptr, 0);
    HGDIOBJ old = SelectObject(mem, dib);
    {
        Bitmap surface(w, h, w * 4, PixelFormat32bppPARGB, (BYTE*)bits);
        Graphics g(&surface);
        g.Clear(Color(0, 0, 0, 0));
        g.SetTextRenderingHint(TextRenderingHintAntiAliasGridFit);
        g.SetSmoothingMode(SmoothingModeAntiAlias);
        StringFormat sf; sf.SetAlignment(align);
        SolidBrush bShadow(cShadow), bTime(cTime), bText(cText);
        float cy = 0;
        auto text = [&](const std::wstring& str, Font& f, SolidBrush& b) {
            RectF r(0, cy, (REAL)w, (REAL)h);
            RectF sh(r.X + px(1.5f), r.Y + px(1.5f), r.Width, r.Height);
            g.DrawString(str.c_str(), -1, &f, sh, &sf, &bShadow);
            g.DrawString(str.c_str(), -1, &f, r, &sf, &b);
            RectF m; g.MeasureString(str.c_str(), -1, &f, PointF(0, 0), &m);
            cy += m.Height;
        };
        text(time, fTime, bTime);
        if (s.date) { cy -= px(6); text(date, fDate, bText); }
        if (!sys.empty()) { cy += px(6); text(sys, fDrive, bText); }
        cy += px(10);
        int barW = px(220), barH = px(6);
        for (const auto& d : drives) {
            wchar_t line[96];
            if (d.ok) swprintf(line, 96, L"%c:   %.1f GB liberi su %.0f GB", d.letter, d.freeGb, d.totalGb);
            else swprintf(line, 96, L"%c:   non disponibile", d.letter);
            text(line, fDrive, bText);
            if (d.ok) {
                float bx = right ? w - barW : (s.position == L"centro" ? (w - barW) / 2.0f : 0);
                float used = (float)((d.totalGb - d.freeGb) / d.totalGb);
                bool red = d.freeGb * 10 < d.totalGb;   // same rule as the drive icons
                SolidBrush track(Color(200, 0xE6, 0xE6, 0xE6)), fill(red ? Color(255, 0xDA, 0x26, 0x26) : Color(255, 0x26, 0xA0, 0xDA));
                g.FillRectangle(&track, bx, cy + px(2), (REAL)barW, (REAL)barH);
                g.FillRectangle(&fill, bx, cy + px(2), barW * used, (REAL)barH);
                cy += barH + px(10);
            }
        }
    }
    POINT pos{x, y}, src{0, 0}; SIZE size{w, h};
    BLENDFUNCTION blend{AC_SRC_OVER, 0, 255, AC_SRC_ALPHA};
    UpdateLayeredWindow(g_wnd, screen, &pos, &size, mem, &src, 0, &blend, ULW_ALPHA);
    SelectObject(mem, old);
    DeleteObject(dib);
    DeleteDC(mem);
    ReleaseDC(nullptr, screen);
}

// ---------------- staying on the desktop ----------------

// The window right above the desktop (Progman/WorkerW with the icons): we sit just under every other window.
static HWND DesktopHost() {
    HWND progman = FindWindowW(L"Progman", nullptr);
    if (progman && FindWindowExW(progman, nullptr, L"SHELLDLL_DefView", nullptr)) return progman;
    HWND found = nullptr;
    EnumWindows([](HWND w, LPARAM p) -> BOOL {
        if (FindWindowExW(w, nullptr, L"SHELLDLL_DefView", nullptr)) { *(HWND*)p = w; return FALSE; }
        return TRUE;
    }, (LPARAM)&found);
    return found ? found : progman;
}

static HWND InsertAfter() {
    HWND host = DesktopHost();
    if (!host) return HWND_BOTTOM;
    for (HWND w = GetWindow(host, GW_HWNDPREV); w; w = GetWindow(w, GW_HWNDPREV)) {
        if (w != g_wnd && IsWindowVisible(w)) return w;
    }
    return HWND_TOP;
}

static void ScheduleTick() {
    AcquireSRWLockShared(&g_lock);
    bool sec = g_s.seconds;
    bool live = g_s.cpu || g_s.ram;   // CPU and RAM: every 2 seconds
    ReleaseSRWLockShared(&g_lock);
    SYSTEMTIME st; GetLocalTime(&st);
    UINT ms = sec ? 1000 - st.wMilliseconds : live ? 2000 - (st.wSecond % 2) * 1000 - st.wMilliseconds
                                                   : (60 - st.wSecond) * 1000 - st.wMilliseconds;
    SetTimer(g_wnd, kTimer, ms + 15, nullptr);
}

static LRESULT CALLBACK WndProc(HWND w, UINT msg, WPARAM wp, LPARAM lp) {
    switch (msg) {
        case WM_TIMER:
            if (WaitForSingleObject(g_stop, 0) == WAIT_OBJECT_0) { DestroyWindow(w); return 0; }
            Paint();
            ScheduleTick();
            return 0;
        case WM_OGD_RELOAD: LoadSettings(); Paint(); ScheduleTick(); return 0;
        case WM_DISPLAYCHANGE: case WM_DPICHANGED: case WM_SETTINGCHANGE: Paint(); return 0;
        case WM_WINDOWPOSCHANGING: {
            auto* p = (WINDOWPOS*)lp;
            if (!(p->flags & SWP_NOZORDER)) p->hwndInsertAfter = InsertAfter();
            return 0;
        }
        case WM_MOUSEACTIVATE: return MA_NOACTIVATE;
        case WM_CLOSE: DestroyWindow(w); return 0;
        case WM_DESTROY: KillTimer(w, kTimer); PostQuitMessage(0); return 0;
    }
    return DefWindowProcW(w, msg, wp, lp);
}

static HMODULE ThisModule() {
    HMODULE m = nullptr;
    GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS | GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
                       (LPCWSTR)&ThisModule, &m);
    return m;
}

// Inside explorer.exe (the single-file "OGD Completo" build) only the process that owns the taskbar
// draws the clock; in the tool process this is skipped.
static bool WaitForOwnShell() {
    if (!GetModuleHandleW(L"explorer.exe")) return true;
    for (int i = 0; i < 120; i++) {
        HWND t = FindWindowW(L"Shell_TrayWnd", nullptr);
        DWORD pid = 0;
        if (t) GetWindowThreadProcessId(t, &pid);
        if (t) return pid == GetCurrentProcessId();
        if (WaitForSingleObject(g_stop, 500) == WAIT_OBJECT_0) return false;
    }
    return false;
}

static DWORD WINAPI UiThread(LPVOID) {
    if (!WaitForOwnShell()) return 0;
    SetThreadDpiAwarenessContext(DPI_AWARENESS_CONTEXT_PER_MONITOR_AWARE_V2);
    WNDCLASSW wc{}; wc.lpfnWndProc = WndProc; wc.hInstance = ThisModule(); wc.lpszClassName = kClass;
    RegisterClassW(&wc);
    g_wnd = CreateWindowExW(WS_EX_LAYERED | WS_EX_TRANSPARENT | WS_EX_TOOLWINDOW | WS_EX_NOACTIVATE, kClass, L"OGD Desktop",
                            WS_POPUP, 0, 0, 1, 1, nullptr, nullptr, wc.hInstance, nullptr);
    if (!g_wnd) { UnregisterClassW(kClass, wc.hInstance); return 1; }
    // Uninit may have run while the window was being created: it could not post WM_CLOSE to it.
    if (WaitForSingleObject(g_stop, 0) == WAIT_OBJECT_0) DestroyWindow(g_wnd);
    Paint();
    SetWindowPos(g_wnd, InsertAfter(), 0, 0, 0, 0, SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE | SWP_SHOWWINDOW);
    ScheduleTick();
    MSG msg;
    while (GetMessageW(&msg, nullptr, 0, 0) > 0) { TranslateMessage(&msg); DispatchMessageW(&msg); }
    g_wnd = nullptr;
    UnregisterClassW(kClass, wc.hInstance);
    return 0;
}

// ---------------- tool mod callbacks ----------------

BOOL Init() {
    LoadSettings();
    GdiplusStartupInput in;
    if (GdiplusStartup(&g_gdiplus, &in, nullptr) != Ok) return FALSE;
    g_stop = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    g_thread = g_stop ? CreateThread(nullptr, 0, UiThread, nullptr, 0, nullptr) : nullptr;
    return g_thread != nullptr;
}

void SettingsChanged() {
    if (g_wnd) PostMessageW(g_wnd, WM_OGD_RELOAD, 0, 0);
}

void Uninit() {
    if (g_stop) SetEvent(g_stop);
    if (g_wnd) PostMessageW(g_wnd, WM_CLOSE, 0, 0);
    if (g_thread) {
        // The thread must be gone before the DLL is unloaded: its code lives in this DLL.
        WaitForSingleObject(g_thread, INFINITE);
        CloseHandle(g_thread);
    }
    if (g_stop) CloseHandle(g_stop);
    GdiplusShutdown(g_gdiplus);
}
}  // namespace Desktop

namespace Volume {
static int g_step = 2;

static void LoadSettings() {
    g_step = std::clamp(Wh_GetIntSetting(L"volume.passo"), 1, 20);
}

// ---- disegno ----
// Same colours as the drive dial (OGD Dischi, "semaforo").
static Color LevelColor(int pct) {
    if (pct < 30) return Color(255, 0x3B, 0xAA, 0x4A);
    if (pct < 50) return Color(255, 0x26, 0xA0, 0xDA);
    if (pct < 65) return Color(255, 0xF0, 0xC4, 0x1B);
    if (pct < 80) return Color(255, 0xD9, 0x96, 0x00);
    if (pct <= 90) return Color(255, 0xE8, 0x5A, 0x24);
    return Color(255, 0xDA, 0x26, 0x26);
}

// 10 segments on 270 degrees (starting bottom left, clockwise) and a speaker in the middle.
static void DrawVolume(Graphics& g, float s, int pct, bool muted, bool lightBar) {
    g.SetSmoothingMode(SmoothingModeAntiAlias);
    g.SetPixelOffsetMode(PixelOffsetModeHalf);
    g.SetTextRenderingHint(TextRenderingHintAntiAliasGridFit);
    const int n = 10;
    const float start = 135.0f, span = 270.0f, step = span / n, gap = 7.0f;
    float th = std::max(2.0f, s * 0.17f);
    float r = s / 2.0f - th / 2.0f - s * 0.02f;
    Color off = lightBar ? Color(70, 0, 0, 0) : Color(90, 255, 255, 255);
    Color on = muted ? off : LevelColor(pct);
    int lit = muted ? 0 : (int)std::lround(pct * n / 100.0);
    if (!muted && pct > 0 && lit == 0) lit = 1;
    Pen penOn(on, th), penOff(off, th);
    RectF box(s / 2.0f - r, s / 2.0f - r, 2 * r, 2 * r);
    for (int i = 0; i < n; i++)
        g.DrawArc(i < lit ? &penOn : &penOff, box, start + i * step + gap / 2, step - gap);

    // Speaker glyph: muted, or 0-3 waves by level (Segoe Fluent Icons, Segoe MDL2 Assets as fallback).
    PCWSTR glyph = muted ? L"" : pct == 0 ? L"" : pct < 34 ? L"" : pct < 67 ? L"" : L"";
    FontFamily fluent(L"Segoe Fluent Icons"), mdl2(L"Segoe MDL2 Assets");
    FontFamily* fam = fluent.IsAvailable() ? &fluent : &mdl2;
    Font font(fam, s * 0.42f, FontStyleRegular, UnitPixel);
    StringFormat sf;
    sf.SetAlignment(StringAlignmentCenter);
    sf.SetLineAlignment(StringAlignmentCenter);
    SolidBrush ink(lightBar ? Color(255, 0x1A, 0x1A, 0x1A) : Color(255, 0xFF, 0xFF, 0xFF));
    g.DrawString(glyph, -1, &font, RectF(0, s * 0.02f, s, s), &sf, &ink);
}
// ---- fine disegno ----

// ---------------- audio ----------------

static const wchar_t kClass[] = L"OGD.RetroShell.Volume";
constexpr UINT WM_OGD_TRAY = WM_APP + 1;
constexpr UINT WM_OGD_UPDATE = WM_APP + 2;
constexpr UINT WM_OGD_REBIND = WM_APP + 3;
constexpr UINT WM_OGD_WHEEL = WM_APP + 4;
constexpr UINT WM_OGD_LEAVE = WM_APP + 5;
constexpr UINT WM_OGD_RELOAD = WM_APP + 6;
constexpr UINT kIconId = 1;

static HWND g_wnd;
static HANDLE g_thread;
static HANDLE g_stop;   // set on uninit: every wait of the thread also watches it
static ULONG_PTR g_gdiplus;
static IMMDeviceEnumerator* g_enum;
static IAudioEndpointVolume* g_vol;
static HICON g_icon;
static bool g_added;
static UINT g_taskbarCreated;
static HHOOK g_hook;
static RECT g_iconRect;

// Volume and device notifications come on audio threads: they only post to our window.
class VolumeCallback : public IAudioEndpointVolumeCallback {
public:
    ULONG STDMETHODCALLTYPE AddRef() override { return 1; }
    ULONG STDMETHODCALLTYPE Release() override { return 1; }
    HRESULT STDMETHODCALLTYPE QueryInterface(REFIID riid, void** out) override {
        if (riid == __uuidof(IUnknown) || riid == __uuidof(IAudioEndpointVolumeCallback)) { *out = this; return S_OK; }
        *out = nullptr;
        return E_NOINTERFACE;
    }
    HRESULT STDMETHODCALLTYPE OnNotify(PAUDIO_VOLUME_NOTIFICATION_DATA) override {
        if (g_wnd) PostMessageW(g_wnd, WM_OGD_UPDATE, 0, 0);
        return S_OK;
    }
};

class DeviceCallback : public IMMNotificationClient {
public:
    ULONG STDMETHODCALLTYPE AddRef() override { return 1; }
    ULONG STDMETHODCALLTYPE Release() override { return 1; }
    HRESULT STDMETHODCALLTYPE QueryInterface(REFIID riid, void** out) override {
        if (riid == __uuidof(IUnknown) || riid == __uuidof(IMMNotificationClient)) { *out = this; return S_OK; }
        *out = nullptr;
        return E_NOINTERFACE;
    }
    HRESULT STDMETHODCALLTYPE OnDefaultDeviceChanged(EDataFlow flow, ERole role, LPCWSTR) override {
        if (flow == eRender && role == eMultimedia && g_wnd) PostMessageW(g_wnd, WM_OGD_REBIND, 0, 0);
        return S_OK;
    }
    HRESULT STDMETHODCALLTYPE OnDeviceStateChanged(LPCWSTR, DWORD) override { return S_OK; }
    HRESULT STDMETHODCALLTYPE OnDeviceAdded(LPCWSTR) override { return S_OK; }
    HRESULT STDMETHODCALLTYPE OnDeviceRemoved(LPCWSTR) override { return S_OK; }
    HRESULT STDMETHODCALLTYPE OnPropertyValueChanged(LPCWSTR, const PROPERTYKEY) override { return S_OK; }
};

static VolumeCallback g_volumeCallback;
static DeviceCallback g_deviceCallback;

static void Unbind() {
    if (!g_vol) return;
    g_vol->UnregisterControlChangeNotify(&g_volumeCallback);
    g_vol->Release();
    g_vol = nullptr;
}

// The default playback device (it changes when speakers or headphones are switched).
static void Bind() {
    Unbind();
    IMMDevice* dev = nullptr;
    if (!g_enum || FAILED(g_enum->GetDefaultAudioEndpoint(eRender, eMultimedia, &dev))) return;
    if (SUCCEEDED(dev->Activate(__uuidof(IAudioEndpointVolume), CLSCTX_ALL, nullptr, (void**)&g_vol)))
        g_vol->RegisterControlChangeNotify(&g_volumeCallback);
    dev->Release();
}

static bool ReadLevel(int* pct, bool* muted) {
    *pct = 0;
    *muted = true;
    if (!g_vol) return false;
    float v = 0;
    BOOL m = FALSE;
    if (FAILED(g_vol->GetMasterVolumeLevelScalar(&v)) || FAILED(g_vol->GetMute(&m))) return false;
    *pct = std::clamp((int)std::lround(v * 100), 0, 100);
    *muted = m != FALSE;
    return true;
}

// ---------------- icon ----------------

static bool LightTaskbar() {
    DWORD v = 0, size = sizeof(v);
    return RegGetValueW(HKEY_CURRENT_USER, L"Software\\Microsoft\\Windows\\CurrentVersion\\Themes\\Personalize",
                        L"SystemUsesLightTheme", RRF_RT_REG_DWORD, nullptr, &v, &size) == ERROR_SUCCESS && v != 0;
}

static HICON MakeIcon(int size, int pct, bool muted, bool lightBar) {
    Bitmap bmp(size, size, PixelFormat32bppARGB);
    {
        Graphics g(&bmp);
        g.Clear(Color(0, 0, 0, 0));
        DrawVolume(g, (float)size, pct, muted, lightBar);
    }
    HICON icon = nullptr;
    bmp.GetHICON(&icon);
    return icon;
}

static void UpdateIcon(bool add) {
    if (!g_wnd) return;
    int pct;
    bool muted;
    bool ok = ReadLevel(&pct, &muted);
    HWND tray = FindWindowW(L"Shell_TrayWnd", nullptr);
    UINT dpi = tray ? GetDpiForWindow(tray) : 96;
    if (!dpi) dpi = 96;
    HICON icon = MakeIcon(GetSystemMetricsForDpi(SM_CXSMICON, dpi), pct, muted, LightTaskbar());

    NOTIFYICONDATAW nid{};
    nid.cbSize = sizeof(nid);
    nid.hWnd = g_wnd;
    nid.uID = kIconId;
    nid.uFlags = NIF_ICON | NIF_TIP | NIF_MESSAGE | NIF_SHOWTIP;
    nid.uCallbackMessage = WM_OGD_TRAY;
    nid.hIcon = icon;
    if (!ok) swprintf(nid.szTip, ARRAYSIZE(nid.szTip), L"Volume: nessun dispositivo audio");
    else if (muted) swprintf(nid.szTip, ARRAYSIZE(nid.szTip), L"Volume %d%% (audio muto)", pct);
    else swprintf(nid.szTip, ARRAYSIZE(nid.szTip), L"Volume %d%%", pct);

    if (add || !g_added) {
        Shell_NotifyIconW(NIM_DELETE, &nid);   // a copy left by a previous load of the mod
        if (Shell_NotifyIconW(NIM_ADD, &nid)) {
            nid.uVersion = NOTIFYICON_VERSION_4;
            Shell_NotifyIconW(NIM_SETVERSION, &nid);
            g_added = true;
        }
    } else {
        Shell_NotifyIconW(NIM_MODIFY, &nid);
    }
    if (g_icon) DestroyIcon(g_icon);
    g_icon = icon;
}

static void RemoveIcon() {
    if (!g_added) return;
    NOTIFYICONDATAW nid{};
    nid.cbSize = sizeof(nid);
    nid.hWnd = g_wnd;
    nid.uID = kIconId;
    Shell_NotifyIconW(NIM_DELETE, &nid);
    g_added = false;
}

// ---------------- mouse wheel over the icon ----------------
// Notification icons get no wheel messages: while the mouse is over ours, a low-level mouse hook catches
// the wheel. It is set when the icon reports the mouse and removed as soon as the mouse leaves the icon.

static HMODULE ThisModule() {
    HMODULE m = nullptr;
    GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS | GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
                       (LPCWSTR)&ThisModule, &m);
    return m;
}

static LRESULT CALLBACK MouseHook(int code, WPARAM wp, LPARAM lp) {
    if (code == HC_ACTION) {
        auto* m = (MSLLHOOKSTRUCT*)lp;
        bool inside = PtInRect(&g_iconRect, m->pt) != FALSE;
        if (wp == WM_MOUSEWHEEL && inside) {
            PostMessageW(g_wnd, WM_OGD_WHEEL, (WPARAM)(SHORT)HIWORD(m->mouseData), 0);
            return 1;   // the wheel is ours: nothing under the icon scrolls
        }
        if (wp == WM_MOUSEMOVE && !inside) PostMessageW(g_wnd, WM_OGD_LEAVE, 0, 0);
    }
    return CallNextHookEx(nullptr, code, wp, lp);
}

static void StartHook() {
    NOTIFYICONIDENTIFIER id{};
    id.cbSize = sizeof(id);
    id.hWnd = g_wnd;
    id.uID = kIconId;
    if (FAILED(Shell_NotifyIconGetRect(&id, &g_iconRect))) return;
    if (!g_hook) g_hook = SetWindowsHookExW(WH_MOUSE_LL, MouseHook, ThisModule(), 0);
}

static void StopHook() {
    if (g_hook) UnhookWindowsHookEx(g_hook);
    g_hook = nullptr;
}

static void Wheel(int delta) {
    if (!g_vol) return;
    float v = 0;
    if (FAILED(g_vol->GetMasterVolumeLevelScalar(&v))) return;
    v = std::clamp(v + delta / (float)WHEEL_DELTA * g_step / 100.0f, 0.0f, 1.0f);
    v = std::round(v * 100.0f) / 100.0f;
    g_vol->SetMasterVolumeLevelScalar(v, nullptr);
    BOOL m = FALSE;
    if (delta > 0 && SUCCEEDED(g_vol->GetMute(&m)) && m) g_vol->SetMute(FALSE, nullptr);
}

static void ToggleMute() {
    BOOL m = FALSE;
    if (g_vol && SUCCEEDED(g_vol->GetMute(&m))) g_vol->SetMute(!m, nullptr);
}

// ---------------- window ----------------

static LRESULT CALLBACK WndProc(HWND w, UINT msg, WPARAM wp, LPARAM lp) {
    switch (msg) {
        case WM_OGD_TRAY:
            switch (LOWORD(lp)) {
                case WM_MOUSEMOVE: StartHook(); break;
                case NIN_SELECT: case NIN_KEYSELECT:
                    ShellExecuteW(nullptr, L"open", L"ms-settings:apps-volume", nullptr, nullptr, SW_SHOWNORMAL);
                    break;
                case WM_CONTEXTMENU: ToggleMute(); break;
            }
            return 0;
        case WM_OGD_UPDATE: UpdateIcon(false); return 0;
        case WM_OGD_REBIND: Bind(); UpdateIcon(false); return 0;
        case WM_OGD_WHEEL: Wheel((int)(SHORT)wp); return 0;
        case WM_OGD_LEAVE: StopHook(); return 0;
        case WM_OGD_RELOAD: LoadSettings(); return 0;
        case WM_SETTINGCHANGE: case WM_DISPLAYCHANGE: UpdateIcon(false); return 0;   // light/dark taskbar, DPI
        case WM_CLOSE: DestroyWindow(w); return 0;
        case WM_DESTROY: StopHook(); RemoveIcon(); PostQuitMessage(0); return 0;
    }
    if (msg == g_taskbarCreated && g_taskbarCreated) {   // the taskbar was recreated: the icon must be added again
        g_added = false;
        UpdateIcon(true);
        return 0;
    }
    return DefWindowProcW(w, msg, wp, lp);
}

// Only the explorer.exe that owns the taskbar shows the icon (other explorer windows may run in their own process).
static bool WaitForOwnShell() {
    for (int i = 0; i < 120; i++) {
        HWND t = FindWindowW(L"Shell_TrayWnd", nullptr);
        DWORD pid = 0;
        if (t) GetWindowThreadProcessId(t, &pid);
        if (t) return pid == GetCurrentProcessId();
        if (WaitForSingleObject(g_stop, 500) == WAIT_OBJECT_0) return false;
    }
    return false;
}

static DWORD WINAPI UiThread(LPVOID) {
    if (!WaitForOwnShell()) return 0;
    SetThreadDpiAwarenessContext(DPI_AWARENESS_CONTEXT_PER_MONITOR_AWARE_V2);
    if (FAILED(CoInitializeEx(nullptr, COINIT_APARTMENTTHREADED))) return 1;
    if (SUCCEEDED(CoCreateInstance(__uuidof(MMDeviceEnumerator), nullptr, CLSCTX_ALL, __uuidof(IMMDeviceEnumerator),
                                   (void**)&g_enum)))
        g_enum->RegisterEndpointNotificationCallback(&g_deviceCallback);
    g_taskbarCreated = RegisterWindowMessageW(L"TaskbarCreated");

    WNDCLASSW wc{};
    wc.lpfnWndProc = WndProc;
    wc.hInstance = ThisModule();
    wc.lpszClassName = kClass;
    RegisterClassW(&wc);
    g_wnd = CreateWindowExW(WS_EX_TOOLWINDOW, kClass, L"OGD Volume", WS_POPUP, 0, 0, 0, 0, nullptr, nullptr,
                            wc.hInstance, nullptr);
    if (g_wnd) {
        // Uninit may have run while the window was being created: it could not post WM_CLOSE to it.
        if (WaitForSingleObject(g_stop, 0) == WAIT_OBJECT_0) {
            DestroyWindow(g_wnd);
        } else {
            Bind();
            UpdateIcon(true);
        }
        MSG msg;
        while (GetMessageW(&msg, nullptr, 0, 0) > 0) { TranslateMessage(&msg); DispatchMessageW(&msg); }
    }
    g_wnd = nullptr;
    Unbind();
    if (g_enum) {
        g_enum->UnregisterEndpointNotificationCallback(&g_deviceCallback);
        g_enum->Release();
        g_enum = nullptr;
    }
    if (g_icon) DestroyIcon(g_icon);
    g_icon = nullptr;
    UnregisterClassW(kClass, wc.hInstance);
    CoUninitialize();
    return 0;
}

// ---------------- mod callbacks ----------------

BOOL Init() {
    LoadSettings();
    GdiplusStartupInput in;
    if (GdiplusStartup(&g_gdiplus, &in, nullptr) != Ok) return FALSE;
    g_stop = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    g_thread = g_stop ? CreateThread(nullptr, 0, UiThread, nullptr, 0, nullptr) : nullptr;
    return g_thread != nullptr;
}

void SettingsChanged() {
    if (g_wnd) PostMessageW(g_wnd, WM_OGD_RELOAD, 0, 0);
}

void Uninit() {
    if (g_stop) SetEvent(g_stop);
    if (g_wnd) PostMessageW(g_wnd, WM_CLOSE, 0, 0);
    if (g_thread) {
        // The thread must be gone before the DLL is unloaded: its code lives in this DLL.
        WaitForSingleObject(g_thread, INFINITE);
        CloseHandle(g_thread);
    }
    if (g_stop) CloseHandle(g_stop);
    GdiplusShutdown(g_gdiplus);
}
}  // namespace Volume

namespace Stile {
#undef GetCurrentTime   // winbase.h macro that breaks the XAML headers



// ---------------- stili #OGD ----------------
// target: a chain of "Type#Name" joined by " > " (each one the direct parent of the next). A short type
// ("Grid") matches the full one ("Windows.UI.Xaml.Controls.Grid"). styles: "Property=Value; ...".
// $fondo and $bordo are the colours of the chosen variant.

struct StyleRule {
    const wchar_t* target;
    const wchar_t* styles;
};

static const StyleRule kTaskbarRules[] = {
    {L"Taskbar.TaskbarFrame > Grid#RootGrid > Taskbar.TaskbarBackground > Grid > Rectangle#BackgroundFill",
     L"Fill=$fondo"},
    {L"Rectangle#BackgroundStroke", L"Fill=$bordo"},
    {L"MenuFlyoutPresenter", L"CornerRadius=0"},
    {L"ToolTip > ContentPresenter#LayoutRoot", L"CornerRadius=0"},
    // Windows 10: the highlight of the taskbar buttons is square and fills the button (names read from the
    // tree of build 26300 with the "albero" option).
    {L"Grid#IconPanel > Border#BackgroundElement", L"CornerRadius=0; Margin=0"},
    {L"Border#BackgroundBorder", L"CornerRadius=0"},
    // Windows 10: the line under open apps is flat, thin and as wide as the button.
    {L"Rectangle#RunningIndicator", L"RadiusX=0; RadiusY=0; Height=2; MinWidth=38; VerticalAlignment=Bottom"},
};

// New elements, added next to the target (in the same panel). $logo is the colour of the variant.
struct InsertRule {
    const wchar_t* target;
    const wchar_t* name;     // x:Name of the new element: it is never added twice
    const wchar_t* markup;
};

// The Windows logo is a Microsoft trademark and is not drawn by #OGD mods. The Start button gets the #OGD
// logo instead, when OGD RetroShell has put it in %LOCALAPPDATA%\OGD\RetroShell\Stile\ogd-start-logo.png
// (the theme does it); without the file the button keeps its own logo.
static const std::vector<InsertRule> kInserts = {};

static const wchar_t kLogoTarget[] = L"AnimatedVisualPlayer#Icon";

// file:/// URI of the logo, or empty when the file is not there. '#' (as in a user name) and spaces are escaped.
static std::wstring LogoUri() {
    wchar_t path[MAX_PATH];
    if (!ExpandEnvironmentStringsW(L"%LOCALAPPDATA%\\OGD\\RetroShell\\Stile\\ogd-start-logo.png", path, MAX_PATH)) return L"";
    if (GetFileAttributesW(path) == INVALID_FILE_ATTRIBUTES) return L"";
    std::wstring uri = L"file:///";
    for (const wchar_t* c = path; *c; c++) {
        switch (*c) {
            case L'\\': uri += L'/'; break;
            case L' ': uri += L"%20"; break;
            case L'#': uri += L"%23"; break;
            case L'%': uri += L"%25"; break;
            case L'\'': uri += L"%27"; break;
            default: uri += *c;
        }
    }
    return uri;
}

struct Variant {
    const wchar_t* id;
    const wchar_t* fondo;
    const wchar_t* bordo;
    const wchar_t* logo;
};

static const Variant kVariants[] = {
    {L"scuro", L"#121218", L"#2A2A36", L"#FFFFFF"},
    {L"chiaro", L"#EBE6DA", L"#D9D2C2", L"#1A1A1A"},
    {L"ogd", L"#0B0B0F", L"#E8B84A", L"#E8B84A"},
};

// ---------------- rules, parsed ----------------

namespace wf = winrt::Windows::Foundation;
namespace wux = winrt::Windows::UI::Xaml;

struct Segment {
    std::wstring type, name;
};

struct Setter {
    std::wstring prop, value;
};

struct Rule {
    std::vector<Segment> chain;
    std::vector<Setter> setters;
};

static std::vector<Rule> g_rules;

struct Insert {
    std::vector<Segment> chain;
    std::wstring name, markup;
};

static std::vector<Insert> g_inserts;
static bool g_dumpTree;
static bool g_startOgd;

static std::wstring Trim(std::wstring s) {
    size_t a = s.find_first_not_of(L" \t"), b = s.find_last_not_of(L" \t");
    return a == std::wstring::npos ? std::wstring() : s.substr(a, b - a + 1);
}

static std::vector<std::wstring> Split(const std::wstring& s, const std::wstring& sep) {
    std::vector<std::wstring> out;
    size_t pos = 0;
    for (;;) {
        size_t next = s.find(sep, pos);
        out.push_back(Trim(s.substr(pos, next == std::wstring::npos ? std::wstring::npos : next - pos)));
        if (next == std::wstring::npos) break;
        pos = next + sep.size();
    }
    return out;
}

static std::wstring Expand(std::wstring v, const Variant& var) {
    struct { const wchar_t* key; const wchar_t* val; } tokens[] = {{L"$fondo", var.fondo}, {L"$bordo", var.bordo}, {L"$logo", var.logo}};
    for (auto& t : tokens)
        for (size_t p; (p = v.find(t.key)) != std::wstring::npos;) v.replace(p, wcslen(t.key), t.val);
    return v;
}

static void LoadSettings() {
    PCWSTR id = Wh_GetStringSetting(L"stile.variante");
    const Variant* var = &kVariants[0];
    for (auto& v : kVariants)
        if (id && wcscmp(id, v.id) == 0) var = &v;
    Wh_FreeStringSetting(id);
    g_dumpTree = Wh_GetIntSetting(L"stile.albero") != 0;
    g_startOgd = Wh_GetIntSetting(L"stile.startOgd") != 0;

    auto parseChain = [](const wchar_t* target) {
        std::vector<Segment> chain;
        for (auto& seg : Split(target, L">")) {
            size_t hash = seg.find(L'#');
            chain.push_back(hash == std::wstring::npos ? Segment{seg, L""}
                                                       : Segment{seg.substr(0, hash), seg.substr(hash + 1)});
        }
        return chain;
    };
    g_inserts.clear();
    for (auto& ins : kInserts) g_inserts.push_back({parseChain(ins.target), ins.name, Expand(ins.markup, *var)});
    g_rules.clear();
    std::wstring logo = LogoUri();
    if (!logo.empty()) {
        g_inserts.push_back({parseChain(kLogoTarget), L"OGDStartLogo",
                             L"<Image xmlns='http://schemas.microsoft.com/winfx/2006/xaml/presentation' Name='OGDStartLogo'"
                             L" Width='26' Height='26' Stretch='Uniform' HorizontalAlignment='Center' VerticalAlignment='Center'"
                             L" IsHitTestVisible='False' Source='" + logo + L"'/>"});
        Rule hide;
        hide.chain = parseChain(kLogoTarget);
        hide.setters.push_back({L"Visibility", L"Collapsed"});
        g_rules.push_back(std::move(hide));
    }
    for (auto& r : kTaskbarRules) {
        Rule rule;
        rule.chain = parseChain(r.target);
        for (auto& st : Split(r.styles, L";")) {
            size_t eq = st.find(L'=');
            if (eq != std::wstring::npos)
                rule.setters.push_back({Trim(st.substr(0, eq)), Expand(Trim(st.substr(eq + 1)), *var)});
        }
        g_rules.push_back(std::move(rule));
    }
}

// ---------------- the tree the engine has seen ----------------

struct Node {
    InstanceHandle parent;
    std::wstring type, name;
};

static std::mutex g_treeLock;
static std::unordered_map<InstanceHandle, Node> g_tree;

static bool TypeMatches(const std::wstring& want, const std::wstring& full) {
    if (want.empty() || want == full) return true;
    return full.size() > want.size() && full[full.size() - want.size() - 1] == L'.' &&
           full.compare(full.size() - want.size(), want.size(), want) == 0;
}

static bool SegmentMatches(const Segment& s, const Node& n) {
    return TypeMatches(s.type, n.type) && (s.name.empty() || s.name == n.name);
}

// Called with g_treeLock held: the last segment is the element, each earlier one its direct parent.
static bool ChainMatches(const std::vector<Segment>& chain, InstanceHandle handle) {
    InstanceHandle h = handle;
    for (size_t i = chain.size(); i-- > 0;) {
        auto it = g_tree.find(h);
        if (it == g_tree.end() || !SegmentMatches(chain[i], it->second)) return false;
        h = it->second.parent;
    }
    return true;
}

static bool RuleMatches(const Rule& r, InstanceHandle handle) { return ChainMatches(r.chain, handle); }

// ---------------- properties ----------------

enum class Kind { Brush, Corner, Thickness, Number, Visibility, HAlign, VAlign };

static wux::DependencyProperty FindProperty(const wux::DependencyObject& o, const std::wstring& p, Kind& k) {
    using namespace wux::Controls;
    namespace sh = wux::Shapes;
    if (p == L"Fill" || p == L"Stroke") {
        k = Kind::Brush;
        if (o.try_as<sh::Shape>()) return p == L"Fill" ? sh::Shape::FillProperty() : sh::Shape::StrokeProperty();
        return nullptr;
    }
    if (p == L"Background" || p == L"BorderBrush" || p == L"Foreground") {
        k = Kind::Brush;
        bool bg = p == L"Background", bb = p == L"BorderBrush";
        if (o.try_as<Control>())
            return bg ? Control::BackgroundProperty() : bb ? Control::BorderBrushProperty() : Control::ForegroundProperty();
        if (o.try_as<ContentPresenter>())
            return bg ? ContentPresenter::BackgroundProperty()
                      : bb ? ContentPresenter::BorderBrushProperty() : ContentPresenter::ForegroundProperty();
        if (!bg && !bb && o.try_as<TextBlock>()) return TextBlock::ForegroundProperty();
        if (o.try_as<Border>()) return bg ? Border::BackgroundProperty() : bb ? Border::BorderBrushProperty() : nullptr;
        if (o.try_as<Grid>()) return bg ? Panel::BackgroundProperty() : bb ? Grid::BorderBrushProperty() : nullptr;
        if (bg && o.try_as<Panel>()) return Panel::BackgroundProperty();
        return nullptr;
    }
    if (p == L"CornerRadius" || p == L"BorderThickness" || p == L"Padding") {
        bool cr = p == L"CornerRadius", bt = p == L"BorderThickness";
        k = cr ? Kind::Corner : Kind::Thickness;
        if (o.try_as<Control>())
            return cr ? Control::CornerRadiusProperty() : bt ? Control::BorderThicknessProperty() : Control::PaddingProperty();
        if (o.try_as<ContentPresenter>())
            return cr ? ContentPresenter::CornerRadiusProperty()
                      : bt ? ContentPresenter::BorderThicknessProperty() : ContentPresenter::PaddingProperty();
        if (o.try_as<Border>())
            return cr ? Border::CornerRadiusProperty() : bt ? Border::BorderThicknessProperty() : Border::PaddingProperty();
        if (o.try_as<Grid>())
            return cr ? Grid::CornerRadiusProperty() : bt ? Grid::BorderThicknessProperty() : Grid::PaddingProperty();
        if (!cr && !bt && o.try_as<TextBlock>()) return TextBlock::PaddingProperty();
        return nullptr;
    }
    if (p == L"Margin") { k = Kind::Thickness; return wux::FrameworkElement::MarginProperty(); }
    if (p == L"Width") { k = Kind::Number; return wux::FrameworkElement::WidthProperty(); }
    if (p == L"Height") { k = Kind::Number; return wux::FrameworkElement::HeightProperty(); }
    if (p == L"MinWidth") { k = Kind::Number; return wux::FrameworkElement::MinWidthProperty(); }
    if (p == L"MinHeight") { k = Kind::Number; return wux::FrameworkElement::MinHeightProperty(); }
    if (p == L"MaxWidth") { k = Kind::Number; return wux::FrameworkElement::MaxWidthProperty(); }
    if (p == L"Opacity") { k = Kind::Number; return wux::UIElement::OpacityProperty(); }
    if (p == L"Visibility") { k = Kind::Visibility; return wux::UIElement::VisibilityProperty(); }
    if (p == L"HorizontalAlignment") { k = Kind::HAlign; return wux::FrameworkElement::HorizontalAlignmentProperty(); }
    if (p == L"VerticalAlignment") { k = Kind::VAlign; return wux::FrameworkElement::VerticalAlignmentProperty(); }
    if (p == L"RadiusX" || p == L"RadiusY") {
        k = Kind::Number;
        if (o.try_as<sh::Rectangle>()) return p == L"RadiusX" ? sh::Rectangle::RadiusXProperty() : sh::Rectangle::RadiusYProperty();
        return nullptr;
    }
    if (p == L"FontSize") {
        k = Kind::Number;
        if (o.try_as<Control>()) return Control::FontSizeProperty();
        if (o.try_as<TextBlock>()) return TextBlock::FontSizeProperty();
        return nullptr;
    }
    return nullptr;
}

static std::vector<double> Numbers(const std::wstring& v) {
    std::vector<double> out;
    for (auto& part : Split(v, L",")) out.push_back(_wtof(part.c_str()));
    return out;
}

static wf::IInspectable MakeValue(Kind k, const std::wstring& v) {
    switch (k) {
        case Kind::Brush: {
            winrt::Windows::UI::Color c{0, 0, 0, 0};
            if (v.size() == 7 || v.size() == 9) {
                unsigned long x = wcstoul(v.c_str() + 1, nullptr, 16);
                c.A = v.size() == 9 ? (uint8_t)(x >> 24) : 255;
                c.R = (uint8_t)(x >> 16);
                c.G = (uint8_t)(x >> 8);
                c.B = (uint8_t)x;
            } else if (v != L"Transparent") {
                return nullptr;
            }
            return wux::Media::SolidColorBrush(c);
        }
        case Kind::Corner: {
            auto n = Numbers(v);
            if (n.size() == 1) return winrt::box_value(wux::CornerRadius{n[0], n[0], n[0], n[0]});
            if (n.size() == 4) return winrt::box_value(wux::CornerRadius{n[0], n[1], n[2], n[3]});
            return nullptr;
        }
        case Kind::Thickness: {
            auto n = Numbers(v);
            if (n.size() == 1) return winrt::box_value(wux::Thickness{n[0], n[0], n[0], n[0]});
            if (n.size() == 2) return winrt::box_value(wux::Thickness{n[0], n[1], n[0], n[1]});
            if (n.size() == 4) return winrt::box_value(wux::Thickness{n[0], n[1], n[2], n[3]});
            return nullptr;
        }
        case Kind::Number: return winrt::box_value(_wtof(v.c_str()));
        case Kind::Visibility:
            return winrt::box_value(v == L"Collapsed" ? wux::Visibility::Collapsed : wux::Visibility::Visible);
        case Kind::HAlign:
            return winrt::box_value(v == L"Left" ? wux::HorizontalAlignment::Left
                                    : v == L"Right" ? wux::HorizontalAlignment::Right
                                    : v == L"Center" ? wux::HorizontalAlignment::Center
                                                     : wux::HorizontalAlignment::Stretch);
        case Kind::VAlign:
            return winrt::box_value(v == L"Top" ? wux::VerticalAlignment::Top
                                    : v == L"Bottom" ? wux::VerticalAlignment::Bottom
                                    : v == L"Center" ? wux::VerticalAlignment::Center
                                                     : wux::VerticalAlignment::Stretch);
    }
    return nullptr;
}

// Every value we set, with the one it replaced: Uninit puts them back.
struct Applied {
    winrt::weak_ref<wux::DependencyObject> element;
    wux::DependencyProperty property{nullptr};
    wf::IInspectable previous;
    winrt::Windows::UI::Core::CoreDispatcher dispatcher{nullptr};
};

static std::mutex g_appliedLock;
static int g_appliedCount;
static std::vector<Applied> g_applied;

static void ApplySetters(const wux::DependencyObject& o, const Rule& r) {
    for (auto& s : r.setters) {
        Kind k;
        wux::DependencyProperty dp{nullptr};
        try {
            dp = FindProperty(o, s.prop, k);
        } catch (...) {
        }
        if (!dp) {
            Wh_Log(L"proprieta %s non supportata qui", s.prop.c_str());
            continue;
        }
        try {
            auto value = MakeValue(k, s.value);
            if (!value) { Wh_Log(L"valore non valido: %s=%s", s.prop.c_str(), s.value.c_str()); continue; }
            Applied a;
            a.element = winrt::make_weak(o);
            a.property = dp;
            a.previous = o.ReadLocalValue(dp);
            a.dispatcher = o.Dispatcher();
            o.SetValue(dp, value);
            std::lock_guard<std::mutex> lock(g_appliedLock);
            g_applied.push_back(std::move(a));
            g_appliedCount++;
        } catch (winrt::hresult_error const& e) {
            Wh_Log(L"%s non impostata: %08X", s.prop.c_str(), (unsigned)e.code());
        } catch (...) {
        }
    }
}

// Elements we added: Uninit takes them out again.
struct Added {
    winrt::weak_ref<wux::Controls::Panel> panel;
    wux::UIElement element{nullptr};
    winrt::Windows::UI::Core::CoreDispatcher dispatcher{nullptr};
};

static std::vector<Added> g_added;   // under g_appliedLock

static void InsertNextTo(const wux::DependencyObject& target, const Insert& ins) {
    try {
        auto panel = wux::Media::VisualTreeHelper::GetParent(target).try_as<wux::Controls::Panel>();
        if (!panel) { Wh_Log(L"%s: il genitore non e un pannello", ins.name.c_str()); return; }
        for (auto const& child : panel.Children()) {
            auto fe = child.try_as<wux::FrameworkElement>();
            if (fe && fe.Name() == ins.name) return;   // already there
        }
        auto element = wux::Markup::XamlReader::Load(ins.markup).as<wux::UIElement>();
        panel.Children().Append(element);
        std::lock_guard<std::mutex> lock(g_appliedLock);
        g_added.push_back({winrt::make_weak(panel), element, panel.Dispatcher()});
        g_appliedCount++;
    } catch (winrt::hresult_error const& e) {
        Wh_Log(L"%s non aggiunto: %08X", ins.name.c_str(), (unsigned)e.code());
    } catch (...) {
    }
}

static void RemoveAdded() {
    std::vector<Added> list;
    {
        std::lock_guard<std::mutex> lock(g_appliedLock);
        list.swap(g_added);
    }
    for (auto& a : list) {
        if (!a.dispatcher) continue;
        HANDLE done = CreateEventW(nullptr, TRUE, FALSE, nullptr);
        try {
            a.dispatcher.RunAsync(winrt::Windows::UI::Core::CoreDispatcherPriority::Normal, [&a, done] {
                try {
                    if (auto panel = a.panel.get()) {
                        uint32_t i;
                        if (panel.Children().IndexOf(a.element, i)) panel.Children().RemoveAt(i);
                    }
                } catch (...) {
                }
                SetEvent(done);
            });
            WaitForSingleObject(done, 5000);
        } catch (...) {
        }
        CloseHandle(done);
    }
}

// ---- Start button -> OGD Start ----------------------------------------------------------------------
// OGD Start waits on a named event and shows itself when it is set. The left click on the Start button is
// taken before the button sees it (handlers on its inner panel run first, and a handled press never reaches
// the button), so the Windows Start menu does not open at all.

static const wchar_t kOgdStartShow[] = L"Local\\OGD.RetroShell.Start.Show";

struct StartHook {
    winrt::weak_ref<wux::UIElement> element;
    winrt::event_token pressed, released;
    winrt::Windows::UI::Core::CoreDispatcher dispatcher{nullptr};
};

static std::vector<StartHook> g_startHooks;   // under g_appliedLock
static bool g_ogdStartWasOpen;
static bool g_takeClick;   // this press is ours: the release opens OGD Start

// The choice made with the switch in OGD Start (1 = the Windows Start menu). Shift inverts it for one click.
static bool WantOgdStart() {
    DWORD v = 0, size = sizeof(v);
    RegGetValueW(HKEY_CURRENT_USER, L"Software\\OGD\\RetroShell\\Start", L"StartWindows", RRF_RT_REG_DWORD, nullptr, &v, &size);
    bool ogd = v != 1;
    if (GetKeyState(VK_SHIFT) & 0x8000) ogd = !ogd;
    return ogd;
}

static bool OgdStartRunning() {
    HANDLE ev = OpenEventW(EVENT_MODIFY_STATE, FALSE, kOgdStartShow);
    if (!ev) return false;
    CloseHandle(ev);
    return true;
}

// Is a visible window of OGD-Start.exe on screen right now?
static bool OgdStartOpen() {
    struct Ctx { bool open; } ctx{false};
    EnumWindows([](HWND h, LPARAM lp) -> BOOL {
        if (!IsWindowVisible(h)) return TRUE;
        DWORD pid = 0;
        GetWindowThreadProcessId(h, &pid);
        HANDLE proc = OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION, FALSE, pid);
        if (!proc) return TRUE;
        wchar_t path[MAX_PATH];
        DWORD len = MAX_PATH;
        bool ours = QueryFullProcessImageNameW(proc, 0, path, &len) &&
                    _wcsicmp(wcsrchr(path, L'\\') ? wcsrchr(path, L'\\') + 1 : path, L"OGD-Start.exe") == 0;
        CloseHandle(proc);
        RECT r;
        if (ours && GetWindowRect(h, &r) && r.right - r.left > 200 && r.bottom - r.top > 200) {
            reinterpret_cast<Ctx*>(lp)->open = true;
            return FALSE;
        }
        return TRUE;
    }, reinterpret_cast<LPARAM>(&ctx));
    return ctx.open;
}

static void HookStartButton(const wux::DependencyObject& o) {
    auto el = o.try_as<wux::UIElement>();
    if (!el) return;
    {
        std::lock_guard<std::mutex> lock(g_appliedLock);
        for (auto& h : g_startHooks)
            if (h.element.get() == el) return;
    }
    StartHook h;
    h.element = winrt::make_weak(el);
    h.dispatcher = el.Dispatcher();
    h.pressed = el.PointerPressed([](wf::IInspectable const& sender, wux::Input::PointerRoutedEventArgs const& e) {
        if (!g_startOgd || !OgdStartRunning()) return;
        auto ui = sender.try_as<wux::UIElement>();
        g_takeClick = false;
        if (!ui || !e.GetCurrentPoint(ui).Properties().IsLeftButtonPressed() || !WantOgdStart()) return;
        g_takeClick = true;
        g_ogdStartWasOpen = OgdStartOpen();
        e.Handled(true);
    });
    h.released = el.PointerReleased([](wf::IInspectable const& sender, wux::Input::PointerRoutedEventArgs const& e) {
        if (!g_startOgd || !g_takeClick || !OgdStartRunning()) return;
        g_takeClick = false;
        auto ui = sender.try_as<wux::UIElement>();
        if (!ui || e.GetCurrentPoint(ui).Properties().PointerUpdateKind() !=
                       winrt::Windows::UI::Input::PointerUpdateKind::LeftButtonReleased)
            return;
        e.Handled(true);
        if (g_ogdStartWasOpen) return;   // it was open: this click closes it (it hides itself on deactivation)
        if (HANDLE ev = OpenEventW(EVENT_MODIFY_STATE, FALSE, kOgdStartShow)) {
            SetEvent(ev);
            CloseHandle(ev);
        }
    });
    std::lock_guard<std::mutex> lock(g_appliedLock);
    g_startHooks.push_back(std::move(h));
    g_appliedCount++;
}

static void UnhookStartButtons() {
    std::vector<StartHook> list;
    {
        std::lock_guard<std::mutex> lock(g_appliedLock);
        list.swap(g_startHooks);
    }
    for (auto& h : list) {
        if (!h.dispatcher) continue;
        HANDLE done = CreateEventW(nullptr, TRUE, FALSE, nullptr);
        try {
            h.dispatcher.RunAsync(winrt::Windows::UI::Core::CoreDispatcherPriority::Normal, [&h, done] {
                try {
                    if (auto el = h.element.get()) {
                        el.PointerPressed(h.pressed);
                        el.PointerReleased(h.released);
                    }
                } catch (...) {
                }
                SetEvent(done);
            });
            WaitForSingleObject(done, 5000);
        } catch (...) {
        }
        CloseHandle(done);
    }
}

static bool IsStartPanel(InstanceHandle handle, const Node& n) {
    if (!TypeMatches(L"TaskListButtonPanel", n.type) || n.name != L"ExperienceToggleButtonRootPanel") return false;
    // An ancestor must be the Start button (LaunchListButton); the search stops after a few levels.
    InstanceHandle h = n.parent;
    for (int depth = 0; depth < 6 && h; depth++) {
        auto it = g_tree.find(h);
        if (it == g_tree.end()) return false;
        if (it->second.name == L"LaunchListButton") return true;
        h = it->second.parent;
    }
    return false;
}

static void RestoreAll() {
    UnhookStartButtons();
    RemoveAdded();
    std::vector<Applied> list;
    {
        std::lock_guard<std::mutex> lock(g_appliedLock);
        list.swap(g_applied);
    }
    // Each element is restored on its own UI thread; we wait for every thread before the DLL goes away.
    while (!list.empty()) {
        auto dispatcher = list.back().dispatcher;
        std::vector<Applied> batch, rest;
        for (auto& a : list) (a.dispatcher == dispatcher ? batch : rest).push_back(std::move(a));
        list.swap(rest);
        if (!dispatcher) continue;
        HANDLE done = CreateEventW(nullptr, TRUE, FALSE, nullptr);
        try {
            auto op = dispatcher.RunAsync(winrt::Windows::UI::Core::CoreDispatcherPriority::Normal, [&batch, done] {
                for (size_t i = batch.size(); i-- > 0;) {
                    try {
                        auto o = batch[i].element.get();
                        if (!o) continue;
                        if (batch[i].previous == wux::DependencyProperty::UnsetValue())
                            o.ClearValue(batch[i].property);
                        else
                            o.SetValue(batch[i].property, batch[i].previous);
                    } catch (...) {
                    }
                }
                SetEvent(done);
            });
            if (WaitForSingleObject(done, 5000) != WAIT_OBJECT_0) Wh_Log(L"ripristino: thread dell'interfaccia occupato");
        } catch (...) {
        }
        CloseHandle(done);
    }
}

// ---------------- diagnosis: the tree, written to a file ----------------

// Plain Win32 writes in UTF-8: the CRT wide-text mode wrote nothing inside explorer.
static HANDLE g_dump = INVALID_HANDLE_VALUE;

static bool OpenDump() {
    if (g_dump == INVALID_HANDLE_VALUE) {
        WCHAR dir[MAX_PATH];
        if (!ExpandEnvironmentStringsW(L"%LOCALAPPDATA%\\OGD\\RetroShell\\Stile", dir, MAX_PATH)) return false;
        SHCreateDirectoryExW(nullptr, dir, nullptr);
        WCHAR path[MAX_PATH];
        swprintf(path, MAX_PATH, L"%s\\albero-explorer-%lu.txt", dir, GetCurrentProcessId());
        g_dump = CreateFileW(path, GENERIC_WRITE, FILE_SHARE_READ, nullptr, CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, nullptr);
    }
    return g_dump != INVALID_HANDLE_VALUE;
}

static void DumpWrite(const std::wstring& line) {
    int n = WideCharToMultiByte(CP_UTF8, 0, line.c_str(), (int)line.size(), nullptr, 0, nullptr, nullptr);
    if (n <= 0) return;
    std::string utf8(n, '\0');
    WideCharToMultiByte(CP_UTF8, 0, line.c_str(), (int)line.size(), utf8.data(), n, nullptr, nullptr);
    DWORD written;
    WriteFile(g_dump, utf8.data(), (DWORD)utf8.size(), &written, nullptr);
}

static void CloseDump() {
    if (g_dump != INVALID_HANDLE_VALUE) CloseHandle(g_dump);
    g_dump = INVALID_HANDLE_VALUE;
}

// A "#" line in the diagnosis file (called with g_treeLock held).
static void DumpNote(PCWSTR text, unsigned code) {
    if (!g_dumpTree || !OpenDump()) return;
    WCHAR buf[160];
    swprintf(buf, 160, L"# %s: %08X\r\n", text, code);
    DumpWrite(buf);
}

static void DumpLine(InstanceHandle handle, const Node& n) {
    if (!OpenDump()) return;
    int depth = 0;
    for (InstanceHandle h = n.parent; depth < 200; depth++) {
        auto it = g_tree.find(h);
        if (it == g_tree.end()) break;
        h = it->second.parent;
    }
    std::wstring line(depth * 2, L' ');
    line += n.type;
    if (!n.name.empty()) line += L"#" + n.name;
    line += L"\r\n";
    DumpWrite(line);
    (void)handle;
}

// ---------------- XAML diagnostics ----------------

static winrt::com_ptr<IXamlDiagnostics> g_diag;

class TreeWatcher final : public IVisualTreeServiceCallback2 {
public:
    ULONG STDMETHODCALLTYPE AddRef() override { return 1; }
    ULONG STDMETHODCALLTYPE Release() override { return 1; }
    HRESULT STDMETHODCALLTYPE QueryInterface(REFIID riid, void** out) override {
        if (riid == __uuidof(IUnknown) || riid == __uuidof(IVisualTreeServiceCallback) ||
            riid == __uuidof(IVisualTreeServiceCallback2)) {
            *out = static_cast<IVisualTreeServiceCallback2*>(this);
            return S_OK;
        }
        *out = nullptr;
        return E_NOINTERFACE;
    }

    HRESULT STDMETHODCALLTYPE OnVisualTreeChange(ParentChildRelation relation, VisualElement element,
                                                 VisualMutationType mutation) override {
        try {
            if (mutation == Remove) {
                std::lock_guard<std::mutex> lock(g_treeLock);
                g_tree.erase(element.Handle);
                return S_OK;
            }
            Node n{relation.Parent, element.Type ? element.Type : L"", element.Name ? element.Name : L""};
            std::vector<const Rule*> hits;
            std::vector<const Insert*> inserts;
            bool startPanel = false;
            {
                std::lock_guard<std::mutex> lock(g_treeLock);
                g_tree[element.Handle] = n;
                if (g_dumpTree) DumpLine(element.Handle, n);
                for (auto& r : g_rules)
                    if (RuleMatches(r, element.Handle)) hits.push_back(&r);
                for (auto& ins : g_inserts)
                    if (ChainMatches(ins.chain, element.Handle)) inserts.push_back(&ins);
                startPanel = IsStartPanel(element.Handle, n);
            }
            if ((hits.empty() && inserts.empty() && !startPanel) || !g_diag) return S_OK;
            winrt::com_ptr<IInspectable> insp;
            if (FAILED(g_diag->GetIInspectableFromHandle(element.Handle, insp.put()))) return S_OK;
            auto o = insp.try_as<wux::DependencyObject>();
            if (!o) return S_OK;
            for (auto* r : hits) ApplySetters(o, *r);
            for (auto* ins : inserts) InsertNextTo(o, *ins);
            if (startPanel) HookStartButton(o);
        } catch (...) {
        }
        return S_OK;
    }

    HRESULT STDMETHODCALLTYPE OnElementStateChanged(InstanceHandle, VisualElementState, LPCWSTR) override {
        return S_OK;
    }
};

static TreeWatcher g_watcher;
static bool g_advised;

static HMODULE ThisModule() {
    HMODULE m = nullptr;
    GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS | GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
                       (LPCWSTR)&ThisModule, &m);
    return m;
}

// XAML loads our DLL as its "TAP" and gives the diagnostics object to SetSite.
class Tap final : public IObjectWithSite {
public:
    ULONG STDMETHODCALLTYPE AddRef() override { return 1; }
    ULONG STDMETHODCALLTYPE Release() override { return 1; }
    HRESULT STDMETHODCALLTYPE QueryInterface(REFIID riid, void** out) override {
        if (riid == __uuidof(IUnknown) || riid == __uuidof(IObjectWithSite)) {
            *out = static_cast<IObjectWithSite*>(this);
            return S_OK;
        }
        *out = nullptr;
        return E_NOINTERFACE;
    }
    HRESULT STDMETHODCALLTYPE SetSite(IUnknown* site) override {
        // A new connection (the mod reloaded in the same explorer): the old advise goes first.
        if (g_diag && g_advised) {
            winrt::com_ptr<IVisualTreeService3> old;
            if (SUCCEEDED(g_diag->QueryInterface(__uuidof(IVisualTreeService3), old.put_void())))
                old->UnadviseVisualTreeChange(&g_watcher);
            g_advised = false;
        }
        g_diag = nullptr;
        if (!site) return S_OK;
        // Loading the TAP took a reference on this DLL and it is kept on purpose: XAML holds on to our objects
        // after the mod stops, and calling them in an unloaded DLL crashed explorer (17/12/2026, 0xc000027b in
        // Windows.UI.Xaml.dll at a recompile). The old copy stays in memory, idle, until explorer restarts.
        if (FAILED(site->QueryInterface(__uuidof(IXamlDiagnostics), g_diag.put_void()))) return S_OK;
        // Advising from this thread can hang the UI thread: it is done from a thread of its own.
        HANDLE t = CreateThread(nullptr, 0, [](LPVOID) -> DWORD {
            winrt::com_ptr<IVisualTreeService3> svc;
            if (g_diag && SUCCEEDED(g_diag->QueryInterface(__uuidof(IVisualTreeService3), svc.put_void()))) {
                HRESULT hr = svc->AdviseVisualTreeChange(&g_watcher);
                g_advised = SUCCEEDED(hr);
                Wh_Log(L"AdviseVisualTreeChange: %08X", (unsigned)hr);
                // The existing tree has been sent by now: write down how it went.
                std::lock_guard<std::mutex> lock(g_treeLock);
                DumpNote(L"AdviseVisualTreeChange", (unsigned)hr);
                DumpNote(L"elementi visti", (unsigned)g_tree.size());
                DumpNote(L"valori impostati", (unsigned)g_appliedCount);
            }
            return 0;
        }, nullptr, 0, nullptr);
        if (t) CloseHandle(t);
        return S_OK;
    }
    HRESULT STDMETHODCALLTYPE GetSite(REFIID riid, void** out) override {
        if (!g_diag) { *out = nullptr; return E_FAIL; }
        return g_diag->QueryInterface(riid, out);
    }
};

static Tap g_tap;

class TapFactory final : public IClassFactory {
public:
    ULONG STDMETHODCALLTYPE AddRef() override { return 1; }
    ULONG STDMETHODCALLTYPE Release() override { return 1; }
    HRESULT STDMETHODCALLTYPE QueryInterface(REFIID riid, void** out) override {
        if (riid == __uuidof(IUnknown) || riid == __uuidof(IClassFactory)) {
            *out = static_cast<IClassFactory*>(this);
            return S_OK;
        }
        *out = nullptr;
        return E_NOINTERFACE;
    }
    HRESULT STDMETHODCALLTYPE CreateInstance(IUnknown* outer, REFIID riid, void** out) override {
        if (outer) { *out = nullptr; return CLASS_E_NOAGGREGATION; }
        return g_tap.QueryInterface(riid, out);
    }
    HRESULT STDMETHODCALLTYPE LockServer(BOOL) override { return S_OK; }
};

static TapFactory g_factory;

// {6F2D9A41-0B7E-4C3A-9E15-7D0A4B2C8E31}: the class XAML asks this DLL for.
static constexpr CLSID kTapClsid = {0x6f2d9a41, 0x0b7e, 0x4c3a, {0x9e, 0x15, 0x7d, 0x0a, 0x4b, 0x2c, 0x8e, 0x31}};

// XAML finds these two by name, so they are exported explicitly (the automatic export leaves out Dll* names).
#pragma clang diagnostic push
#pragma clang diagnostic ignored "-Wdll-attribute-on-redeclaration"
__declspec(dllexport) STDAPI DllGetClassObject(REFCLSID clsid, REFIID riid, LPVOID* out) {
    if (clsid != kTapClsid) { *out = nullptr; return CLASS_E_CLASSNOTAVAILABLE; }
    return g_factory.QueryInterface(riid, out);
}

__declspec(dllexport) STDAPI DllCanUnloadNow() {
    return S_FALSE;   // Windhawk unloads the mod, not COM
}
#pragma clang diagnostic pop

using InitXamlDiagEx = HRESULT(WINAPI*)(LPCWSTR, DWORD, LPCWSTR, LPCWSTR, CLSID, LPCWSTR);

static bool Connect() {
    HMODULE wux = GetModuleHandleW(L"Windows.UI.Xaml.dll");
    if (!wux) return false;
    auto init = (InitXamlDiagEx)GetProcAddress(wux, "InitializeXamlDiagnosticsEx");
    WCHAR self[MAX_PATH];
    DWORD n = GetModuleFileNameW(ThisModule(), self, MAX_PATH);
    if (!init || !n || n == MAX_PATH) return false;
    // XAML has one connection name per UI thread: try them in order until one is there.
    HRESULT hr = E_FAIL;
    for (int i = 1; i <= 10000; i++) {
        WCHAR name[64];
        swprintf(name, 64, L"VisualDiagConnection%d", i);
        hr = init(name, GetCurrentProcessId(), L"", self, kTapClsid, nullptr);
        if (hr != HRESULT_FROM_WIN32(ERROR_NOT_FOUND)) break;
    }
    Wh_Log(L"InitializeXamlDiagnosticsEx: %08X", (unsigned)hr);
    {
        std::lock_guard<std::mutex> lock(g_treeLock);
        DumpNote(L"InitializeXamlDiagnosticsEx", (unsigned)hr);
    }
    return SUCCEEDED(hr);
}

// ---------------- mod callbacks ----------------

static HANDLE g_stop;
static HANDLE g_thread;

// The taskbar's XAML may not be loaded yet when explorer starts: wait for it (up to two minutes).
static DWORD WINAPI ConnectThread(LPVOID) {
    for (int i = 0; i < 240; i++) {
        if (GetModuleHandleW(L"Windows.UI.Xaml.dll") && FindWindowW(L"Shell_TrayWnd", nullptr)) {
            DWORD pid = 0;
            GetWindowThreadProcessId(FindWindowW(L"Shell_TrayWnd", nullptr), &pid);
            if (pid != GetCurrentProcessId()) return 0;   // another explorer owns the taskbar
            Connect();
            return 0;
        }
        if (WaitForSingleObject(g_stop, 500) == WAIT_OBJECT_0) return 0;
    }
    return 0;
}

BOOL Init() {
    LoadSettings();
    g_stop = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    g_thread = g_stop ? CreateThread(nullptr, 0, ConnectThread, nullptr, 0, nullptr) : nullptr;
    return g_thread != nullptr;
}

void Uninit() {
    if (g_stop) SetEvent(g_stop);
    if (g_thread) {
        WaitForSingleObject(g_thread, INFINITE);
        CloseHandle(g_thread);
    }
    if (g_diag && g_advised) {
        winrt::com_ptr<IVisualTreeService3> svc;
        if (SUCCEEDED(g_diag->QueryInterface(__uuidof(IVisualTreeService3), svc.put_void())))
            svc->UnadviseVisualTreeChange(&g_watcher);
        g_advised = false;
    }
    RestoreAll();
    g_diag = nullptr;
    {
        std::lock_guard<std::mutex> lock(g_treeLock);
        g_tree.clear();
        CloseDump();
    }
    if (g_stop) CloseHandle(g_stop);
}
}  // namespace Stile

// ---------------- dispatcher ----------------

static bool g_running[6];

static bool On(PCWSTR group) {
    return Wh_GetIntSetting(L"%s.attivo", group) != 0;
}

static bool IsProcess(PCWSTR exe) {
    WCHAR path[MAX_PATH];
    DWORD n = GetModuleFileNameW(nullptr, path, MAX_PATH);
    if (!n || n == MAX_PATH) return false;
    PCWSTR name = wcsrchr(path, L'\\');
    return _wcsicmp(name ? name + 1 : path, exe) == 0;
}

BOOL Wh_ModInit() {
    if (IsProcess(L"dwm.exe")) {
        if (On(L"finestre")) {
            if (Finestre::Init()) g_running[0] = true;
            else Wh_Log(L"Finestre: non avviata");
        }
    } else if (IsProcess(L"explorer.exe")) {
        if (On(L"dischi")) {
            if (Dischi::Init()) g_running[1] = true;
            else Wh_Log(L"Dischi: non avviata");
        }
        if (On(L"barra")) {
            if (Barra::Init()) g_running[2] = true;
            else Wh_Log(L"Barra: non avviata");
        }
        if (On(L"desktop")) {
            if (Desktop::Init()) g_running[3] = true;
            else Wh_Log(L"Desktop: non avviata");
        }
        if (On(L"volume")) {
            if (Volume::Init()) g_running[4] = true;
            else Wh_Log(L"Volume: non avviata");
        }
        if (On(L"stile")) {
            if (Stile::Init()) g_running[5] = true;
            else Wh_Log(L"Stile: non avviata");
        }
    }
    return TRUE;
}

void Wh_ModAfterInit() {
    if (g_running[0]) Finestre::AfterInit();
}

// Any change (a switch or an option) reloads the mod, so the parts start and stop cleanly.
BOOL Wh_ModSettingsChanged(BOOL* bReload) {
    *bReload = TRUE;
    return TRUE;
}

void Wh_ModUninit() {
    if (g_running[5]) Stile::Uninit();
    if (g_running[4]) Volume::Uninit();
    if (g_running[3]) Desktop::Uninit();
    if (g_running[2]) Barra::Uninit();
    if (g_running[0]) Finestre::Uninit();
}

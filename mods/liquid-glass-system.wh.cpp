// ==WindhawkMod==
// @id              liquid-glass-system
// @name            Liquid Glass System (Neutral + Water Physics)
// @name:es         Sistema Liquid Glass (Neutro + Física de Agua)
// @description     Neutral frosted Liquid Glass for Windows 11 (70% transparent, 30% blur, zero blue tint) with water-bounce spring borders, native acrylic submenu blur, and dark system dialogs.
// @description:es  Cristal líquido neutro para Windows 11 (70% transparente, 30% blur, sin tonos azulados) con bordes de rebote tipo agua, desenfoque acrílico en submenús y diálogos oscuros.
// @version         2.0.0
// @author          abderosa7-blip
// @github          https://github.com/abderosa7-blip
// @homepage        https://github.com/abderosa7-blip/liquid-glass-windhawk
// @license         MIT
// @include         StartMenuExperienceHost.exe
// @include         SearchHost.exe
// @include         ShellHost.exe
// @include         ShellExperienceHost.exe
// @include         explorer.exe
// @include         rundll32.exe
// @architecture    x86-64
// @compilerOptions -ldwmapi -luser32 -lgdi32 -lkernel32 -lole32
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Liquid Glass System (Neutral + Water Physics)

A lightweight Windhawk mod for Windows 11 (24H2+) that delivers a **neutral crystal Liquid Glass** aesthetic with zero blue/cyan tint:

- **70% transparent / 30% blur (`0x4D1E1E1E`)** neutral frosted acrylic tint.
- **Under-damped spring border physics** (`stiffness = 520`, `damping = 12`) that briefly animates `DWMWA_BORDER_COLOR` from pure specular white (`#FFFFFF`) down to neutral silver (`#888888`) when windows open or gain focus.
- **Native desktop menus & submenus (`PopupWindowSiteBridge` and `#32768`)**: enables rounded corners and neutral `ACCENT_ENABLE_ACRYLICBLURBEHIND`.
- **Standard Windows system dialogs (`#32770`)**: applies dark mode, rounded corners, and `DWMSBT_TRANSIENTWINDOW` backdrop to Run (`Win+R`), Properties, and confirmation dialogs.
- **Clean WinUI host handling**: explicitly keeps transparent shell hosts (`CoreWindow`, `XamlExplorerHostIslandWindow`, `TopLevelWindowForOverflowXamlIsland`, `ControlCenterWindow`) free of DWM border/backdrop boxes.
- **Security boundary respected**: never hooks or modifies `consent.exe` (UAC / Secure Desktop) or third-party applications.

For the companion styler presets (Start Menu, Taskbar, Notification Center, Search, and File Explorer), see the [liquid-glass-windhawk repository](https://github.com/abderosa7-blip/liquid-glass-windhawk).
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- enableSpecularPulse: true
  $name: Water-bounce spring border animation
  $name:es: Animación de rebote tipo agua (spring)
  $description: Animates the neutral Liquid Glass window border with under-damped spring physics when Explorer windows or dialogs open or focus.
  $description:es: Anima el borde neutro de cristal líquido con rebote amortiguado al abrir o enfocar ventanas del Explorador o diálogos.
- enableExplorerRoundDark: true
  $name: Rounded corners and dark mode in Explorer
  $name:es: Esquinas redondeadas y modo oscuro en Explorador
  $description: Applies rounded corners and immersive dark mode to CabinetWClass without overriding File Explorer Styler.
  $description:es: Aplica esquinas redondeadas y modo oscuro inmersivo en CabinetWClass sin pisar File Explorer Styler.
- enablePopupBlur: true
  $name: Real acrylic blur on menus and submenus
  $name:es: Desenfoque real en menús y submenús
  $description: Enables neutral ACCENT_ENABLE_ACRYLICBLURBEHIND on PopupWindowSiteBridge (modern desktop menus) and #32768 (classic menus and sub-submenus).
  $description:es: Activa ACCENT_ENABLE_ACRYLICBLURBEHIND neutro en PopupWindowSiteBridge (menús modernos de escritorio) y #32768 (menús y sub-submenús clásicos).
- enableDialogGlass: true
  $name: Liquid Glass on system dialogs (#32770)
  $name:es: Cristal líquido en cuadros de diálogo (#32770)
  $description: Applies dark native transient backdrop and specular border to Run, Properties, and standard Windows dialogs.
  $description:es: Aplica acrílico oscuro nativo y borde especular en Ejecutar, Propiedades y diálogos estándar del sistema.
- springStiffness: 520
  $name: Spring stiffness
  $name:es: Rigidez del resorte
- springDamping: 12
  $name: Spring damping (lower = more bounce)
  $name:es: Amortiguación del resorte (menor = más rebote)
- animationDurationMs: 520
  $name: Animation duration (ms)
  $name:es: Duración de la animación (ms)
- causticColorHex: "FFFFFF"
  $name: Initial specular highlight color (RRGGBB)
  $name:es: Color especular inicial neutro (RRGGBB)
- settledRimColorHex: "888888"
  $name: Settled border color (RRGGBB)
  $name:es: Color del borde en reposo neutro (RRGGBB)
*/
// ==/WindhawkModSettings==

#include <windows.h>
#include <dwmapi.h>
#include <cmath>
#include <cstdint>
#include <cstring>
#include <cwchar>

#ifndef DWMWA_USE_IMMERSIVE_DARK_MODE
#define DWMWA_USE_IMMERSIVE_DARK_MODE 20
#endif
#ifndef DWMWA_WINDOW_CORNER_PREFERENCE
#define DWMWA_WINDOW_CORNER_PREFERENCE 33
#endif
#ifndef DWMWA_BORDER_COLOR
#define DWMWA_BORDER_COLOR 34
#endif
#ifndef DWMWA_SYSTEMBACKDROP_TYPE
#define DWMWA_SYSTEMBACKDROP_TYPE 38
#endif
#ifndef DWMWA_COLOR_DEFAULT
#define DWMWA_COLOR_DEFAULT 0xFFFFFFFFu
#endif
#ifndef DWMWA_COLOR_NONE
#define DWMWA_COLOR_NONE 0xFFFFFFFEu
#endif
#ifndef DWMWCP_ROUND
#define DWMWCP_ROUND 2
#endif
#ifndef DWMSBT_NONE
#define DWMSBT_NONE 1
#endif
#ifndef DWMSBT_TRANSIENTWINDOW
#define DWMSBT_TRANSIENTWINDOW 3
#endif

// Undocumented composition API for PopupWindowSiteBridge and #32768 menus
struct ACCENT_POLICY {
    int AccentState;
    int AccentFlags;
    DWORD GradientColor;  // 0xAABBGGRR
    int AnimationId;
};

struct WINDOWCOMPOSITIONATTRIBDATA {
    int Attribute;
    PVOID Data;
    SIZE_T SizeOfData;
};

using SetWindowCompositionAttribute_t =
    BOOL(WINAPI*)(HWND, WINDOWCOMPOSITIONATTRIBDATA*);
static const int WCA_ACCENT_POLICY = 19;
static const int ACCENT_DISABLED = 0;
static const int ACCENT_ENABLE_ACRYLICBLURBEHIND = 4;
// Neutral dark #1E1E1E at 30% alpha (70% transparent) in ABGR format
static const DWORD LIQUID_ACRYLIC_ABGR = 0x4D1E1E1Eu;

struct LiquidSettings {
    volatile LONG enableSpecularPulse;
    volatile LONG enableExplorerRoundDark;
    volatile LONG enablePopupBlur;
    volatile LONG enableDialogGlass;
    volatile LONG springStiffness;
    volatile LONG springDamping;
    volatile LONG animationDurationMs;
    volatile LONG causticColorRef;     // 0x00BBGGRR
    volatile LONG settledRimColorRef;  // 0x00BBGGRR
};

struct ActiveAnim {
    HWND hwnd;
    ULONGLONG startTick;
    DWORD durationMs;
    BOOL active;
};

static const int MAX_ANIMS = 24;
static const int MAX_TRACKED = 128;

static LiquidSettings g_settings = {};
static CRITICAL_SECTION g_cs;
static BOOL g_csInit = FALSE;
static ActiveAnim g_anims[MAX_ANIMS] = {};
static HWND g_trackedHwnds[MAX_TRACKED] = {};
static int g_trackedCount = 0;

static HANDLE g_stopEvent = NULL;
static HANDLE g_wakeEvent = NULL;
static HANDLE g_workerThread = NULL;
static DWORD g_selfPid = 0;
static BOOL g_isExplorer = FALSE;
static BOOL g_isRundll32 = FALSE;
static SetWindowCompositionAttribute_t g_pSWCA = nullptr;

static int ClampInt(int v, int lo, int hi) {
    if (v < lo) return lo;
    if (v > hi) return hi;
    return v;
}

static COLORREF ParseHexRGBToColorRef(PCWSTR hex, COLORREF fallback) {
    if (!hex || !hex[0]) return fallback;
    if (hex[0] == L'#') hex++;
    unsigned long val = 0;
    int digits = 0;
    for (int i = 0; i < 6 && hex[i]; i++) {
        wchar_t c = hex[i];
        unsigned long d = 0;
        if (c >= L'0' && c <= L'9') {
            d = (unsigned long)(c - L'0');
        } else if (c >= L'a' && c <= L'f') {
            d = (unsigned long)(c - L'a' + 10);
        } else if (c >= L'A' && c <= L'F') {
            d = (unsigned long)(c - L'A' + 10);
        } else {
            return fallback;
        }
        val = (val << 4) | d;
        digits++;
    }
    if (digits != 6) return fallback;
    return RGB((int)((val >> 16) & 0xFF),
               (int)((val >> 8) & 0xFF),
               (int)(val & 0xFF));
}

static COLORREF LerpColorRef(COLORREF a, COLORREF b, double t) {
    if (t < 0.0) t = 0.0;
    if (t > 1.0) t = 1.0;
    int r = (int)(GetRValue(a) + (GetRValue(b) - GetRValue(a)) * t + 0.5);
    int g = (int)(GetGValue(a) + (GetGValue(b) - GetGValue(a)) * t + 0.5);
    int bl = (int)(GetBValue(a) + (GetBValue(b) - GetBValue(a)) * t + 0.5);
    return RGB(ClampInt(r, 0, 255),
               ClampInt(g, 0, 255),
               ClampInt(bl, 0, 255));
}

// Under-damped harmonic oscillator (water-impact bounce physics)
static double EvalSpring(double tSec, double stiffness, double damping) {
    if (tSec <= 0.0) return 0.0;
    double w0 = std::sqrt(stiffness);
    double zeta = damping / (2.0 * w0);
    if (zeta < 0.999) {
        double wd = w0 * std::sqrt(1.0 - zeta * zeta);
        double env = std::exp(-zeta * w0 * tSec);
        return 1.0 -
               env * (std::cos(wd * tSec) +
                      ((zeta * w0) / wd) * std::sin(wd * tSec));
    }
    double env = std::exp(-w0 * tSec);
    return 1.0 - env * (1.0 + w0 * tSec);
}

static void LoadSettings() {
    InterlockedExchange(&g_settings.enableSpecularPulse,
                        Wh_GetIntSetting(L"enableSpecularPulse"));
    InterlockedExchange(&g_settings.enableExplorerRoundDark,
                        Wh_GetIntSetting(L"enableExplorerRoundDark"));
    InterlockedExchange(&g_settings.enablePopupBlur,
                        Wh_GetIntSetting(L"enablePopupBlur"));
    InterlockedExchange(&g_settings.enableDialogGlass,
                        Wh_GetIntSetting(L"enableDialogGlass"));

    int stiff = Wh_GetIntSetting(L"springStiffness");
    if (stiff < 80 || stiff > 1500) stiff = 520;
    InterlockedExchange(&g_settings.springStiffness, stiff);

    int damp = Wh_GetIntSetting(L"springDamping");
    if (damp < 4 || damp > 80) damp = 12;
    InterlockedExchange(&g_settings.springDamping, damp);

    int dur = Wh_GetIntSetting(L"animationDurationMs");
    if (dur < 120 || dur > 2000) dur = 520;
    InterlockedExchange(&g_settings.animationDurationMs, dur);

    PCWSTR caustic = Wh_GetStringSetting(L"causticColorHex");
    COLORREF cCol = ParseHexRGBToColorRef(caustic, RGB(0xFF, 0xFF, 0xFF));
    Wh_FreeStringSetting(caustic);
    InterlockedExchange(&g_settings.causticColorRef, (LONG)cCol);

    PCWSTR settled = Wh_GetStringSetting(L"settledRimColorHex");
    COLORREF sCol = ParseHexRGBToColorRef(settled, RGB(0x88, 0x88, 0x88));
    Wh_FreeStringSetting(settled);
    InterlockedExchange(&g_settings.settledRimColorRef, (LONG)sCol);
}

static void DetectProcessName() {
    wchar_t path[MAX_PATH] = {};
    if (!GetModuleFileNameW(NULL, path, MAX_PATH)) return;
    const wchar_t* name = wcsrchr(path, L'\\');
    name = name ? (name + 1) : path;
    g_isExplorer = (_wcsicmp(name, L"explorer.exe") == 0);
    g_isRundll32 = (_wcsicmp(name, L"rundll32.exe") == 0);
}

static BOOL IsTransparentHostClass(const wchar_t* cls) {
    return _wcsicmp(cls, L"Windows.UI.Core.CoreWindow") == 0 ||
           _wcsicmp(cls, L"XamlExplorerHostIslandWindow") == 0 ||
           _wcsicmp(cls, L"TopLevelWindowForOverflowXamlIsland") == 0 ||
           _wcsicmp(cls, L"ControlCenterWindow") == 0 ||
           wcsstr(cls, L"CoreWindow") != nullptr ||
           wcsstr(cls, L"IslandWindow") != nullptr;
}

static void ApplyAcrylicBlur(HWND hwnd, BOOL enable) {
    if (!g_pSWCA) return;
    ACCENT_POLICY policy = {};
    if (enable) {
        policy.AccentState = ACCENT_ENABLE_ACRYLICBLURBEHIND;
        policy.AccentFlags = 2;
        policy.GradientColor = LIQUID_ACRYLIC_ABGR;
    } else {
        policy.AccentState = ACCENT_DISABLED;
    }
    WINDOWCOMPOSITIONATTRIBDATA data = {};
    data.Attribute = WCA_ACCENT_POLICY;
    data.Data = &policy;
    data.SizeOfData = sizeof(policy);
    g_pSWCA(hwnd, &data);
}

static void TrackWindow(HWND hwnd) {
    EnterCriticalSection(&g_cs);
    for (int i = 0; i < g_trackedCount; i++) {
        if (g_trackedHwnds[i] == hwnd) {
            LeaveCriticalSection(&g_cs);
            return;
        }
    }
    if (g_trackedCount >= MAX_TRACKED) {
        int writeIdx = 0;
        for (int i = 0; i < g_trackedCount; i++) {
            if (IsWindow(g_trackedHwnds[i])) {
                g_trackedHwnds[writeIdx++] = g_trackedHwnds[i];
            }
        }
        g_trackedCount = writeIdx;
    }
    if (g_trackedCount < MAX_TRACKED) {
        g_trackedHwnds[g_trackedCount++] = hwnd;
    }
    LeaveCriticalSection(&g_cs);
}

static void SchedulePulse(HWND hwnd) {
    if (InterlockedCompareExchange(&g_settings.enableSpecularPulse, 0, 0) == 0) {
        return;
    }

    EnterCriticalSection(&g_cs);
    int slot = -1;
    for (int i = 0; i < MAX_ANIMS; i++) {
        if (g_anims[i].active && g_anims[i].hwnd == hwnd) {
            slot = i;
            break;
        }
        if (!g_anims[i].active && slot < 0) {
            slot = i;
        }
    }
    if (slot >= 0) {
        g_anims[slot].hwnd = hwnd;
        g_anims[slot].startTick = GetTickCount64();
        g_anims[slot].durationMs =
            (DWORD)InterlockedCompareExchange(&g_settings.animationDurationMs, 0, 0);
        g_anims[slot].active = TRUE;
    }
    LeaveCriticalSection(&g_cs);

    if (g_wakeEvent) SetEvent(g_wakeEvent);
}

static void ProcessWindow(HWND hwnd, BOOL pulse) {
    if (!hwnd || !IsWindow(hwnd)) return;
    DWORD pid = 0;
    GetWindowThreadProcessId(hwnd, &pid);
    if (pid != g_selfPid) return;
    if (!IsWindowVisible(hwnd) || IsIconic(hwnd)) return;

    wchar_t cls[128] = {};
    if (!GetClassNameW(hwnd, cls, 128)) return;

    // 1. Keep WinUI XAML transparent hosts completely free of DWM boxes
    if (IsTransparentHostClass(cls)) {
        DWORD noneBorder = DWMWA_COLOR_NONE;
        int noneBackdrop = DWMSBT_NONE;
        DwmSetWindowAttribute(hwnd, DWMWA_SYSTEMBACKDROP_TYPE, &noneBackdrop,
                              sizeof(noneBackdrop));
        DwmSetWindowAttribute(hwnd, DWMWA_BORDER_COLOR, &noneBorder,
                              sizeof(noneBorder));
        return;
    }

    RECT rc = {};
    if (!GetWindowRect(hwnd, &rc)) return;
    int w = rc.right - rc.left;
    int h = rc.bottom - rc.top;
    if (w < 30 || h < 20) return;

    // 2. Modern desktop context menus & submenus (PopupWindowSiteBridge)
    if (g_isExplorer &&
        _wcsicmp(cls, L"Microsoft.UI.Content.PopupWindowSiteBridge") == 0) {
        if (InterlockedCompareExchange(&g_settings.enablePopupBlur, 0, 0) != 0) {
            int roundCorner = DWMWCP_ROUND;
            DwmSetWindowAttribute(hwnd, DWMWA_WINDOW_CORNER_PREFERENCE,
                                  &roundCorner, sizeof(roundCorner));
            DWORD noneBorder = DWMWA_COLOR_NONE;
            DwmSetWindowAttribute(hwnd, DWMWA_BORDER_COLOR, &noneBorder,
                                  sizeof(noneBorder));
            ApplyAcrylicBlur(hwnd, TRUE);
            TrackWindow(hwnd);
        }
        return;
    }

    // 3. Classic Win32 context menus & sub-submenus (#32768)
    if (_wcsicmp(cls, L"#32768") == 0) {
        if (InterlockedCompareExchange(&g_settings.enablePopupBlur, 0, 0) != 0) {
            int dark = 1;
            DwmSetWindowAttribute(hwnd, DWMWA_USE_IMMERSIVE_DARK_MODE, &dark,
                                  sizeof(dark));
            int roundCorner = DWMWCP_ROUND;
            DwmSetWindowAttribute(hwnd, DWMWA_WINDOW_CORNER_PREFERENCE,
                                  &roundCorner, sizeof(roundCorner));
            COLORREF rim = (COLORREF)InterlockedCompareExchange(
                &g_settings.settledRimColorRef, 0, 0);
            DwmSetWindowAttribute(hwnd, DWMWA_BORDER_COLOR, &rim, sizeof(rim));
            ApplyAcrylicBlur(hwnd, TRUE);
            TrackWindow(hwnd);
            if (pulse) SchedulePulse(hwnd);
        }
        return;
    }

    // 4. Standard Windows system dialogs (#32770: Run, Properties, etc.)
    if ((g_isExplorer || g_isRundll32) && _wcsicmp(cls, L"#32770") == 0) {
        if (InterlockedCompareExchange(&g_settings.enableDialogGlass, 0, 0) != 0 &&
            w >= 120 && h >= 60) {
            int dark = 1;
            DwmSetWindowAttribute(hwnd, DWMWA_USE_IMMERSIVE_DARK_MODE, &dark,
                                  sizeof(dark));
            int roundCorner = DWMWCP_ROUND;
            DwmSetWindowAttribute(hwnd, DWMWA_WINDOW_CORNER_PREFERENCE,
                                  &roundCorner, sizeof(roundCorner));
            int backdrop = DWMSBT_TRANSIENTWINDOW;
            DwmSetWindowAttribute(hwnd, DWMWA_SYSTEMBACKDROP_TYPE, &backdrop,
                                  sizeof(backdrop));
            COLORREF rim = (COLORREF)InterlockedCompareExchange(
                &g_settings.settledRimColorRef, 0, 0);
            DwmSetWindowAttribute(hwnd, DWMWA_BORDER_COLOR, &rim, sizeof(rim));
            TrackWindow(hwnd);
            if (pulse) SchedulePulse(hwnd);
        }
        return;
    }

    // 5. Framed shell windows (File Explorer CabinetWClass & MultitaskingViewFrame)
    if (g_isExplorer && w >= 160 && h >= 80 &&
        (_wcsicmp(cls, L"CabinetWClass") == 0 ||
         _wcsicmp(cls, L"MultitaskingViewFrame") == 0)) {
        if (InterlockedCompareExchange(&g_settings.enableExplorerRoundDark, 0, 0) != 0) {
            int dark = 1;
            DwmSetWindowAttribute(hwnd, DWMWA_USE_IMMERSIVE_DARK_MODE, &dark,
                                  sizeof(dark));
            int roundCorner = DWMWCP_ROUND;
            DwmSetWindowAttribute(hwnd, DWMWA_WINDOW_CORNER_PREFERENCE,
                                  &roundCorner, sizeof(roundCorner));
        }
        COLORREF rim = (COLORREF)InterlockedCompareExchange(
            &g_settings.settledRimColorRef, 0, 0);
        DwmSetWindowAttribute(hwnd, DWMWA_BORDER_COLOR, &rim, sizeof(rim));
        TrackWindow(hwnd);
        if (pulse) SchedulePulse(hwnd);
    }
}

static void CALLBACK WinEventProc(HWINEVENTHOOK hook,
                                  DWORD event,
                                  HWND hwnd,
                                  LONG idObject,
                                  LONG idChild,
                                  DWORD dwEventThread,
                                  DWORD dwmsEventTime) {
    (void)hook;
    (void)idChild;
    (void)dwEventThread;
    (void)dwmsEventTime;
    if (idObject != OBJID_WINDOW || !hwnd) return;
    if (event == EVENT_OBJECT_SHOW || event == EVENT_SYSTEM_FOREGROUND ||
        event == EVENT_OBJECT_CREATE) {
        ProcessWindow(hwnd, TRUE);
    }
}

static BOOL CALLBACK EnumInitialProc(HWND hwnd, LPARAM lParam) {
    (void)lParam;
    ProcessWindow(hwnd, FALSE);
    return TRUE;
}

static DWORD WINAPI WorkerThreadProc(LPVOID param) {
    (void)param;

    HWINEVENTHOOK hShow =
        SetWinEventHook(EVENT_OBJECT_CREATE, EVENT_OBJECT_SHOW, NULL,
                        WinEventProc, g_selfPid, 0, WINEVENT_OUTOFCONTEXT);
    HWINEVENTHOOK hFg =
        SetWinEventHook(EVENT_SYSTEM_FOREGROUND, EVENT_SYSTEM_FOREGROUND, NULL,
                        WinEventProc, g_selfPid, 0, WINEVENT_OUTOFCONTEXT);

    EnumWindows(EnumInitialProc, 0);

    HANDLE waits[2] = {g_stopEvent, g_wakeEvent};

    for (;;) {
        BOOL hasActive = FALSE;
        EnterCriticalSection(&g_cs);
        for (int i = 0; i < MAX_ANIMS; i++) {
            if (g_anims[i].active) {
                hasActive = TRUE;
                break;
            }
        }
        LeaveCriticalSection(&g_cs);

        DWORD timeout = hasActive ? 16 : 3000;
        DWORD wr =
            MsgWaitForMultipleObjects(2, waits, FALSE, timeout, QS_ALLINPUT);
        if (wr == WAIT_OBJECT_0) break;

        if (wr == WAIT_OBJECT_0 + 2) {
            MSG msg;
            while (PeekMessageW(&msg, NULL, 0, 0, PM_REMOVE)) {
                TranslateMessage(&msg);
                DispatchMessageW(&msg);
            }
        }

        ULONGLONG now = GetTickCount64();
        double stiffness = (double)InterlockedCompareExchange(
            &g_settings.springStiffness, 0, 0);
        double damping = (double)InterlockedCompareExchange(
            &g_settings.springDamping, 0, 0);
        COLORREF causticCol = (COLORREF)InterlockedCompareExchange(
            &g_settings.causticColorRef, 0, 0);
        COLORREF settledCol = (COLORREF)InterlockedCompareExchange(
            &g_settings.settledRimColorRef, 0, 0);
        COLORREF pureSpecular = RGB(0xFF, 0xFF, 0xFF);

        EnterCriticalSection(&g_cs);
        for (int i = 0; i < MAX_ANIMS; i++) {
            if (!g_anims[i].active) continue;
            HWND hwnd = g_anims[i].hwnd;
            if (!IsWindow(hwnd) || !IsWindowVisible(hwnd)) {
                g_anims[i].active = FALSE;
                continue;
            }
            double elapsedMs = (double)(now - g_anims[i].startTick);
            double durMs =
                (double)(g_anims[i].durationMs > 0 ? g_anims[i].durationMs : 520);
            if (elapsedMs >= durMs) {
                DwmSetWindowAttribute(hwnd, DWMWA_BORDER_COLOR, &settledCol,
                                      sizeof(settledCol));
                g_anims[i].active = FALSE;
                continue;
            }
            double tSec = (elapsedMs / durMs) * 0.72;
            double s = EvalSpring(tSec, stiffness, damping);
            // Water-impact bounce shimmer: pure white crest oscillates to silver
            double crest = std::fabs(s - 1.0) * 1.65;
            if (crest > 1.0) crest = 1.0;
            double settleT = elapsedMs / durMs;
            COLORREF base = LerpColorRef(causticCol, settledCol, settleT);
            COLORREF borderCol =
                LerpColorRef(base, pureSpecular, crest * (1.0 - settleT * 0.45));
            DwmSetWindowAttribute(hwnd, DWMWA_BORDER_COLOR, &borderCol,
                                  sizeof(borderCol));
        }
        LeaveCriticalSection(&g_cs);
    }

    if (hShow) UnhookWinEvent(hShow);
    if (hFg) UnhookWinEvent(hFg);
    return 0;
}

static void RestoreAllWindows() {
    EnterCriticalSection(&g_cs);
    DWORD defColor = DWMWA_COLOR_DEFAULT;
    for (int i = 0; i < g_trackedCount; i++) {
        HWND hwnd = g_trackedHwnds[i];
        if (IsWindow(hwnd)) {
            DwmSetWindowAttribute(hwnd, DWMWA_BORDER_COLOR, &defColor,
                                  sizeof(defColor));
            wchar_t cls[128] = {};
            if (GetClassNameW(hwnd, cls, 128)) {
                if (_wcsicmp(cls,
                             L"Microsoft.UI.Content.PopupWindowSiteBridge") == 0 ||
                    _wcsicmp(cls, L"#32768") == 0) {
                    ApplyAcrylicBlur(hwnd, FALSE);
                }
            }
        }
    }
    g_trackedCount = 0;
    for (int i = 0; i < MAX_ANIMS; i++) g_anims[i].active = FALSE;
    LeaveCriticalSection(&g_cs);
}

BOOL Wh_ModInit() {
    Wh_Log(L"Liquid Glass System v2.0.0 init");
    g_selfPid = GetCurrentProcessId();
    DetectProcessName();

    HMODULE hUser32 = GetModuleHandleW(L"user32.dll");
    if (hUser32) {
        g_pSWCA = reinterpret_cast<SetWindowCompositionAttribute_t>(
            GetProcAddress(hUser32, "SetWindowCompositionAttribute"));
    }

    InitializeCriticalSection(&g_cs);
    g_csInit = TRUE;
    LoadSettings();

    g_stopEvent = CreateEventW(NULL, TRUE, FALSE, NULL);
    g_wakeEvent = CreateEventW(NULL, FALSE, FALSE, NULL);
    if (!g_stopEvent || !g_wakeEvent) return FALSE;

    g_workerThread = CreateThread(NULL, 0, WorkerThreadProc, NULL, 0, NULL);
    return g_workerThread != NULL;
}

void Wh_ModSettingsChanged() {
    Wh_Log(L"Liquid Glass System v2.0.0 settings changed");
    LoadSettings();
    if (g_wakeEvent) SetEvent(g_wakeEvent);
}

void Wh_ModUninit() {
    Wh_Log(L"Liquid Glass System v2.0.0 uninit");
    if (g_stopEvent) SetEvent(g_stopEvent);
    if (g_workerThread) {
        WaitForSingleObject(g_workerThread, 3000);
        CloseHandle(g_workerThread);
        g_workerThread = NULL;
    }
    if (g_csInit) {
        RestoreAllWindows();
        DeleteCriticalSection(&g_cs);
        g_csInit = FALSE;
    }
    if (g_stopEvent) {
        CloseHandle(g_stopEvent);
        g_stopEvent = NULL;
    }
    if (g_wakeEvent) {
        CloseHandle(g_wakeEvent);
        g_wakeEvent = NULL;
    }
}

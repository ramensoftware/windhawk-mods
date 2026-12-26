// ==WindhawkMod==
// @id              classic-charging-animation
// @name            Classic Charging Animation
// @description     Shows the battery level when you plug in, in the style of the Windows 11 volume and brightness indicators.
// @description:it-IT Mostra il livello della batteria al collegamento del caricatore, nello stile degli indicatori di volume e luminosità di Windows 11.
// @version         1.6.4
// @author          mamt104
// @github          https://github.com/mamt104
// @license         MIT
// @include         windhawk.exe
// @compilerOptions -lgdiplus -lgdi32 -luser32 -ladvapi32 -ldwmapi -lshell32 -lwtsapi32 -ld3d11 -luuid -lruntimeobject -lole32 -loleaut32
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Classic Charging Animation

Plug in the charger to see the battery percentage in a small bar at the bottom center of the primary display. The bar takes its shape, position and motion from the Windows 11 volume and brightness indicators. By default it uses the Windows notification duration; a custom duration can be set.

If you plug in while the screen is off or Windows is locked, the bar waits until you return to the desktop. Unplugging before then cancels it.

![Preview of the charging bar at different battery levels](https://raw.githubusercontent.com/mamt104/windhawk-mods/69c605cce728f97219930ce121b3c3bef5401710/previews/classic-charging-animation-preview.gif)

Below 30% the bar starts amber. Below 15% it starts red, and below 5% an exclamation mark appears. At 95% and above a highlight crosses the bar. A check mark appears at 100%. The indicator follows the Windows light, dark, high contrast and animation settings. If Windows cannot report a percentage, the indicator shows a dash.

The flyout uses an acrylic backdrop when supported and allowed, with a solid fallback. You can choose a percentage layout and use the Windows accent color. Choose **Automatic**, **Pulse** or **Segments** in the settings. With **Preview on save** enabled, saving the settings shows the bar without reconnecting the charger.

[Charging Animation](https://windhawk.net/mods/charging-animation) offers selectable effects and a battery statistics card for power changes. Here, the battery level at plug-in determines the warning or confirmation shown in a single system-style indicator.

### Italiano

Quando colleghi il caricatore, una barra in basso al centro dello schermo principale mostra la percentuale della batteria. Riprende l’aspetto degli indicatori di volume e luminosità di Windows 11 e segue la durata delle notifiche di Windows, regolabile nelle impostazioni.

Se colleghi il caricatore a schermo spento o con Windows bloccato, la barra compare quando torni al desktop. Se prima scolleghi il cavo, la barra si annulla.

Sotto il 30% la barra parte in ambra, sotto il 15% in rosso. Sotto il 5% compare un punto esclamativo. Dal 95% un riflesso attraversa la barra e al 100% appare un segno di spunta. Puoi cambiare il formato della percentuale, usare il colore di Windows e scegliere **Automatico**, **Impulso** o **Segmenti** e vedere un’anteprima salvando le impostazioni.
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- effect: fluent
  $name: Bar style
  $name:it-IT: Stile della barra
  $options:
  - fluent: Automatic
  - impulso: Pulse
  - scansione: Segments
  $options:it-IT:
  - fluent: Automatico
  - impulso: Impulso
  - scansione: Segmenti
- chargeColor: battery
  $name: Charging bar color
  $name:it-IT: Colore della barra di ricarica
  $options:
  - battery: Based on battery level
  - windows: Windows accent with low battery warnings
  $options:it-IT:
  - battery: In base al livello della batteria
  - windows: Colore principale di Windows, con avvisi di batteria scarica
- percentLayout: replace
  $name: Battery percentage
  $name:it-IT: Percentuale di carica
  $options:
  - replace: Icon becomes the percentage
  - icon: Icon and bar only
  - right: Percentage on the right
  $options:it-IT:
  - replace: L’icona diventa la percentuale
  - icon: Solo icona e barra
  - right: Percentuale a destra
- durationMs: 0
  $name: Notification duration (milliseconds)
  $name:it-IT: Durata dell’avviso (millisecondi)
  $description: Use 0 for the Windows notification duration.
  $description:it-IT: 0 usa la durata degli avvisi impostata in Windows.
- percentDelayMs: 0
  $name: Delay before percentage (milliseconds)
  $name:it-IT: Attesa prima della percentuale (millisecondi)
  $description: Use 0 to calculate the delay automatically.
  $description:it-IT: 0 calcola l’attesa automaticamente.
- previewOnSave: true
  $name: Preview on save
  $name:it-IT: Anteprima al salvataggio
*/
// ==/WindhawkModSettings==

#include <windows.h>
#include <dwmapi.h>
#include <d3d11.h>
#include <d2d1_1.h>
#include <d2d1effects.h>
#include <dxgi1_2.h>
#include <dispatcherqueue.h>
#include <windows.ui.composition.interop.h>
#include <gdiplus.h>
#include <roapi.h>
#include <shellapi.h>
#include <wtsapi32.h>
#include <winrt/Windows.Foundation.h>
#include <winrt/Windows.System.h>
#include <winrt/Windows.UI.Composition.Desktop.h>
#include <winrt/Windows.UI.Composition.Core.h>
#include <winrt/Windows.UI.ViewManagement.h>
#include <winrt/Windows.Graphics.Effects.h>
#include <algorithm>
#include <chrono>
#include <cmath>
#include <cstddef>
#include <cstring>
#include <cwchar>
#include <optional>
#include <vector>

// This desktop-target interop declaration is missing from the Windhawk SDK header.
struct GlowDesktopInterop : IUnknown {
    virtual HRESULT STDMETHODCALLTYPE CreateDesktopWindowTarget(HWND, BOOL, void**) = 0;
    virtual HRESULT STDMETHODCALLTYPE EnsureOnThread(DWORD) = 0;
};
__CRT_UUID_DECL(GlowDesktopInterop, 0x29e691fa, 0x4567, 0x4dca, 0xb3, 0x19, 0xd0, 0xf2, 0x07, 0xeb, 0x68, 0x07)
struct GlowEffectInterop : IUnknown {
    virtual HRESULT STDMETHODCALLTYPE GetEffectId(GUID*) = 0;
    virtual HRESULT STDMETHODCALLTYPE GetNamedPropertyMapping(PCWSTR, UINT*, int*) = 0;
    virtual HRESULT STDMETHODCALLTYPE GetPropertyCount(UINT*) = 0;
    virtual HRESULT STDMETHODCALLTYPE GetProperty(UINT, void**) = 0;
    virtual HRESULT STDMETHODCALLTYPE GetSource(UINT, void**) = 0;
    virtual HRESULT STDMETHODCALLTYPE GetSourceCount(UINT*) = 0;
};
__CRT_UUID_DECL(GlowEffectInterop, 0x2fc57384, 0xa068, 0x44d7, 0xa3, 0x31, 0x30, 0x98, 0x2f, 0xcf, 0x71, 0x77)

namespace {
using namespace Gdiplus;

constexpr wchar_t kWindowClass[] = L"Windhawk.ClassicChargingAnimation.1";
constexpr wchar_t kGlassClass[] = L"Windhawk.ClassicChargingAnimation.Material.1";
constexpr UINT kGlassDpiChanged = WM_APP + 1;
constexpr GUID kPowerSource = {0x5d3e9a59, 0xe9d5, 0x4b00,
                              {0xa6, 0xbd, 0xff, 0x34, 0xff, 0x51, 0x65, 0x48}};
constexpr GUID kPowerSaving = {0xe00958c0, 0xc213, 0x4ace,
                               {0xac, 0x77, 0xfe, 0xcc, 0xed, 0x2e, 0xee, 0xa5}};
constexpr GUID kBatteryPercent = {0xa7ad8041, 0xb45a, 0x4cae,
                                  {0x87, 0xa3, 0xee, 0xcb, 0xb4, 0x68, 0xa9, 0xe1}};
constexpr wchar_t kPersonalize[] = L"Software\\Microsoft\\Windows\\CurrentVersion\\Themes\\Personalize";
// GUID_SESSION_DISPLAY_STATUS, scoped to the session showing the bar.
constexpr GUID kSessionDisplay = {
    0x2b84c20e,
    0xad23,
    0x4ddf,
    {0x93, 0xdb, 0x05, 0xff, 0xbd, 0x7e, 0xfc, 0xa5}};
HANDLE gStop, gSettingsChanged, gThread;

bool Win32Failure(PCWSTR operation, DWORD error = GetLastError()) {
    Wh_Log(L"%ls fallita (Win32 %lu)", operation, error);
    return false;
}

bool GraphicsOk(PCWSTR operation, Status status) {
    if (status == Ok) return true;
    Wh_Log(L"%ls fallita (GDI+ %d)", operation, static_cast<int>(status));
    return false;
}

enum class Style { Automatic, Pulse, Segments };
enum class PercentLayout { Replace, Icon, Right };
enum class Supply { Unknown, Mains, Battery, ShortTerm };

Supply LineSource(BYTE ac) {
    return ac == 1 ? Supply::Mains : ac == 0 ? Supply::Battery : Supply::Unknown;
}

bool HasBattery(const SYSTEM_POWER_STATUS& s) {
    if (s.BatteryFlag == BATTERY_FLAG_UNKNOWN) return s.BatteryLifePercent <= 100;
    return !(s.BatteryFlag & BATTERY_FLAG_NO_BATTERY);
}

using Clock = std::chrono::steady_clock;
constexpr float kHeight = 46.f;
constexpr float kFlyoutBorder = 1.f;
constexpr float kFlyoutRadius = 8.f;
float BodyWidth(PercentLayout layout) { return layout == PercentLayout::Right ? 196.f : 170.f; }
constexpr float kBottomGap = 14.f;
constexpr float kShow = .30f, kExitTime = .17f;
constexpr float kFillStart = .025f, kFillTime = .315f;
constexpr float kSweepStart = .36f, kSweepTime = .44f, kTickStart = .53f, kTickTime = .16f;
constexpr float kPulseStart = .21f, kPulseTime = .40f;
constexpr float kCriticalFirst = .10f, kCriticalSecond = .47f, kCriticalPulse = .33f;

float Unit(float x) { return std::clamp(x, 0.f, 1.f); }
float Smooth(float x) {
    x = Unit(x);
    return x * x * (3.f - 2.f * x);
}
float FluentEntrance(float x) {
    // For cubic-bezier(0, 0, 0, 1), x = t^3 and y = smoothstep(t).
    return Smooth(std::cbrt(Unit(x)));
}
float Pulse(float t, float start, float length) {
    if (t <= start || t >= start + length) return 0.f;
    return std::sin((t - start) / length * 3.14159265f);
}

enum class Warning { None, Amber, Red, Critical };

Warning WarningFor(BYTE level) {
    if (level < 5) return Warning::Critical;
    if (level < 15) return Warning::Red;
    if (level < 30) return Warning::Amber;
    return Warning::None;
}

struct Palette {
    unsigned surface, border, fg, track, accent, highlight;
    unsigned red, amber;
    BYTE textAlpha = 255, trackAlpha = 255, borderAlpha = 255, surfaceAlpha = 255;
};

using UISettings = winrt::Windows::UI::ViewManagement::UISettings;
struct Preferences {
    bool light = true, contrast = false, material = false, motion = false;
    float duration = 5.f;
};

bool PersonalizationFlag(PCWSTR name, bool fallback) {
    DWORD value{}, bytes = sizeof(value);
    return RegGetValueW(HKEY_CURRENT_USER, kPersonalize, name, RRF_RT_REG_DWORD,
                        nullptr, &value, &bytes) == ERROR_SUCCESS ? value != 0 : fallback;
}

Preferences WindowsPreferences(const UISettings& settings, int durationMs) {
    Preferences prefs;
    prefs.light = PersonalizationFlag(L"SystemUsesLightTheme", true);
    HIGHCONTRASTW hc{sizeof(hc)};
    prefs.contrast = SystemParametersInfoW(SPI_GETHIGHCONTRAST, sizeof(hc), &hc, 0) &&
                     (hc.dwFlags & HCF_HIGHCONTRASTON);
    BOOL animated = FALSE;
    const bool spi = !!SystemParametersInfoW(SPI_GETCLIENTAREAANIMATION, 0, &animated, 0);
    prefs.motion = spi && animated;
    // Older runtimes can implement only a subset of the UISettings interfaces.
    bool haveEffects = false;
    if (settings) {
        try { prefs.motion = settings.AnimationsEnabled() && (!spi || animated); }
        catch (const winrt::hresult_error&) {}
        try { prefs.material = settings.AdvancedEffectsEnabled(); haveEffects = true; }
        catch (const winrt::hresult_error&) {}
    }
    // The Settings switch and effective system policy can update at different
    // times. Either can turn off transparency, including during an open alert.
    const bool transparencyOn = PersonalizationFlag(L"EnableTransparency", haveEffects);
    prefs.material = transparencyOn && (!haveEffects || prefs.material);
    SYSTEM_POWER_STATUS power{};
    prefs.material = prefs.material && !prefs.contrast &&
                     !(GetSystemPowerStatus(&power) && power.SystemStatusFlag == 1) &&
                     !GetSystemMetrics(SM_REMOTESESSION);
    prefs.motion = prefs.motion && !prefs.contrast;
    ULONG seconds{};
    if (durationMs > 0) {
        prefs.duration = float(durationMs / 1000.);
    } else if (SystemParametersInfoW(SPI_GETMESSAGEDURATION, 0, &seconds, 0) && seconds) {
        prefs.duration = static_cast<float>(seconds);
    } else if (settings) {
        try { if (auto value = settings.MessageDuration()) prefs.duration = float(value); }
        catch (const winrt::hresult_error&) {}
    }
    return prefs;
}

using UIColorType = winrt::Windows::UI::ViewManagement::UIColorType;

unsigned AccentColor(const UISettings& settings, bool light) {
    // AccentFillColorDefaultBrush in the Windows slider resource dictionary.
    if (settings) {
        for (auto type : {light ? UIColorType::AccentDark1 : UIColorType::AccentLight2, UIColorType::Accent}) {
            try {
                const auto c = settings.GetColorValue(type);
                if (c.A) return unsigned(c.R) << 16 | unsigned(c.G) << 8 | c.B;
            } catch (const winrt::hresult_error&) {}
        }
    }
    DWORD accent{};
    BOOL opaque{};
    if (SUCCEEDED(DwmGetColorizationColor(&accent, &opaque)) && (accent >> 24)) return accent & 0xFFFFFF;
    const COLORREF color = GetSysColor(COLOR_HIGHLIGHT);
    return unsigned(GetRValue(color)) << 16 | unsigned(GetGValue(color)) << 8 | GetBValue(color);
}

unsigned MixRgb(unsigned from, unsigned to, float fraction);

Palette WindowsPalette(const Preferences& prefs, const UISettings& settings, bool useWindowsAccent) {
    if (prefs.contrast) {
        const auto rgb = [](int color) {
            const COLORREF c = GetSysColor(color);
            return static_cast<unsigned>(GetRValue(c) << 16 | GetGValue(c) << 8 | GetBValue(c));
        };
        const unsigned text = rgb(COLOR_WINDOWTEXT);
        return {rgb(COLOR_WINDOW), text, text, rgb(COLOR_GRAYTEXT), rgb(COLOR_HIGHLIGHT),
                rgb(COLOR_HIGHLIGHTTEXT), text, text};
    }
    unsigned accent = prefs.light ? 0x167b42 : 0x48db80;
    unsigned shine = prefs.light ? 0x81e9a7 : 0xc4ffda;
    if (useWindowsAccent) {
        accent = AccentColor(settings, prefs.light);
        shine = MixRgb(accent, 0xffffff, .52f);
    }
    if (prefs.light) return {0xf9f9f9, 0, 0, 0, accent, shine, 0xb62b36, 0x986300,
                             0xe4, 0x72, 0x0f, BYTE(prefs.material ? 0xd9 : 255)};
    return {0x2c2c2c, 0, 0xffffff, 0xffffff, accent, shine, 0xff686c, 0xffcb56,
            255, 0x8b, 0x33, BYTE(prefs.material ? 0xb3 : 255)};
}

Color Shade(unsigned rgb, float alpha) {
    return Color((static_cast<unsigned>(Unit(alpha) * 255.f) << 24) | rgb);
}

unsigned MixRgb(unsigned from, unsigned to, float fraction) {
    unsigned result = 0;
    for (const unsigned shift : {0u, 8u, 16u}) {
        const auto channel = [shift](unsigned rgb) { return static_cast<float>((rgb >> shift) & 255u); };
        const auto value = static_cast<unsigned>(std::lerp(channel(from), channel(to), fraction) + .5f);
        result |= value << shift;
    }
    return result;
}

void RoundPath(GraphicsPath& path, RectF r, float radius) {
    const float d = std::min({r.Width, r.Height, radius * 2.f});
    path.StartFigure();
    path.AddArc(r.X, r.Y, d, d, 180, 90);
    path.AddArc(r.GetRight() - d, r.Y, d, d, 270, 90);
    path.AddArc(r.GetRight() - d, r.GetBottom() - d, d, d, 0, 90);
    path.AddArc(r.X, r.GetBottom() - d, d, d, 90, 90);
    path.CloseFigure();
}

void Rounded(Graphics& g, RectF box, float radius, unsigned rgb, float opacity) {
    if (box.Width < .2f || opacity <= 0) return;
    GraphicsPath path;
    RoundPath(path, box, radius);
    SolidBrush brush(Shade(rgb, opacity));
    g.FillPath(&brush, &path);
}

struct Artwork {
    float fill{}, flash{}, signal{}, sweep = -1.f, check{}, percentMix{};
    bool operator==(const Artwork&) const = default;
};

void BatteryIcon(Graphics& g, const Palette& p, const Artwork& a, Warning warning, float opacity) {
    if (opacity <= 0.f) return;
    GraphicsPath body;
    RoundPath(body, {13.5f, 18.5f, 15, 11}, 2.1f);
    const bool emphasized = warning != Warning::None || a.signal > .08f || a.check > 0.f;
    const unsigned outline = emphasized ? p.accent : p.fg;
    const float outlineAlpha = emphasized ? opacity : opacity * (p.textAlpha / 255.f);
    Pen stroke(Shade(outline, outlineAlpha), 1.25f);
    g.DrawPath(&stroke, &body);
    Rounded(g, {29.5f, 22, 1.6f, 4}, .8f, outline, outlineAlpha);

    if (warning != Warning::Critical && a.check < 1.f) {
        const PointF bolt[] = {{22, 19.8f}, {18.4f, 24.5f}, {20.6f, 24.5f},
                              {20, 28.3f}, {24.1f, 23.1f}, {21.85f, 23.1f}};
        SolidBrush brush(Shade(p.accent, opacity * (1.f - a.check)));
        g.FillPolygon(&brush, bolt, 6);
    }
    if (warning == Warning::Critical) {
        const float strength = opacity * (.70f + .30f * a.flash);
        Rounded(g, {20.2f, 19.8f, 1.6f, 5.2f}, .8f, p.accent, strength);
        Rounded(g, {20.2f, 26.3f, 1.6f, 1.6f}, .8f, p.accent, strength);
    }
    if (a.check > 0.f) {
        // Trace the short downstroke, then the longer upstroke.
        constexpr float turn = .37f;
        const float down = Unit(a.check / turn), up = Unit((a.check - turn) / (1.f - turn));
        const PointF tick[] = {{18, 24}, {18.f + 2.3f * down, 24.f + 2.1f * down},
                              {20.3f + 4.4f * up, 26.1f - 4.6f * up}};
        Pen pen(Shade(p.accent, opacity * Unit(a.check * 3.f)), 1.6f);
        pen.SetStartCap(LineCapRound);
        pen.SetEndCap(LineCapRound);
        pen.SetLineJoin(LineJoinRound);
        g.DrawLines(&pen, tick, up > 0.f ? 3 : 2);
    }
}

void ChargeBar(Graphics& g, const Palette& p, const Artwork& a, Style style, PercentLayout layout) {
    const RectF track = layout == PercentLayout::Right ? RectF{42.5f, 21, 104, 4}
                                                       : RectF{44, 21, 110, 4};
    Rounded(g, track, 2, p.track, p.trackAlpha / 255.f);
    const float width = track.Width * a.fill;
    GraphicsPath filled;
    if (style == Style::Segments) {
        const float cell = track.Width / 10;
        for (int i = 0; i < 10; ++i) {
            const float left = cell * i;
            const float span = std::min(cell - 1.6f, width - left);
            if (span < .2f) break;
            RoundPath(filled, {track.X + left, track.Y, span, track.Height}, 1.3f);
        }
    } else if (width >= .2f) {
        RoundPath(filled, {track.X, track.Y, width, track.Height}, 2.f);
    }
    if (width >= .2f) {
        SolidBrush ink(Shade(p.accent, 1.f));
        g.FillPath(&ink, &filled);
    }
    if (a.signal > 0.f && width >= .2f) {
        const float pulseWidth = std::clamp(width, 8.f, 42.f);
        const float span = std::min(width, pulseWidth);
        if (style != Style::Segments)
            Rounded(g, {track.X, track.Y - 1.5f, span, 7.f}, 3.5f, p.accent, .30f * a.signal);
        const auto saved = g.Save();
        g.SetClip(&filled, CombineModeIntersect);
        Rounded(g, {track.X, track.Y, span, track.Height}, 2.f, p.highlight, .65f * a.signal);
        g.Restore(saved);
    }
    if (a.sweep < 0.f || width < 1.f) return;
    const float radius = std::clamp(width * .24f, 4.f, 18.f);
    const float center = track.X - radius + (width + 2.f * radius) * Smooth(a.sweep);
    const float left = center - radius, right = center + radius;
    const float clippedLeft = std::max(track.X, left);
    const float clippedRight = std::min(track.X + width, right);
    if (clippedRight <= clippedLeft) return;
    const Color colors[] = {Shade(p.highlight, 0), Shade(p.highlight, .16f),
                            Shade(p.highlight, .68f), Shade(p.highlight, .16f), Shade(p.highlight, 0)};
    const REAL stops[] = {0, .25f, .5f, .75f, 1};
    LinearGradientBrush reflection(PointF(left, track.Y), PointF(right, track.Y), colors[0], colors[4]);
    reflection.SetInterpolationColors(colors, stops, 5);
    const auto saved = g.Save();
    g.SetClip(RectF(clippedLeft, track.Y, clippedRight - clippedLeft, track.Height), CombineModeIntersect);
    g.FillPath(&reflection, &filled);
    g.Restore(saved);
}

struct Frame {
    Artwork art;
    float slide{}, next{};  // slide is the fraction of travel below the resting position.
};

Frame Sample(float t, BYTE level, Style style, PercentLayout layout, bool motion,
             float duration, int percentDelayMs) {
    const Warning warning = WarningFor(level);
    Frame f;
    f.next = duration;
    auto& a = f.art;
    a.fill = level <= 100 ? level / 100.f : 0.f;
    a.flash = warning == Warning::Critical ? 1.f : 0.f;
    a.check = level == 100 ? 1.f : 0.f;
    const bool replace = layout == PercentLayout::Replace && level <= 100;
    a.percentMix = replace ? 1.f : 0.f;
    if (!motion || duration < .5f) return f;

    // The flyout translates at full size and opacity through the work-area edge.
    // All content, including the native material, uses the same bounds.
    const float exitStart = duration - kExitTime;
    auto animate = [&](float start, float length) {
        if (t < start) f.next = std::min(f.next, start);
        else if (t < start + length) f.next = t;
    };
    animate(0.f, kShow);
    animate(exitStart, kExitTime);
    f.slide = t < kShow ? 1.f - FluentEntrance(t / kShow)
                        : 1.f - FluentEntrance((duration - t) / kExitTime);
    if (replace) {
        const float length = std::min(.18f, exitStart * .18f);
        const float desired = percentDelayMs > 0 ? float(percentDelayMs / 1000.) :
            std::clamp(duration * .20f, kSweepStart + kSweepTime, 1.25f);
        const float start = std::min(desired, exitStart - length - std::min(.35f, exitStart * .22f));
        animate(start, length);
        a.percentMix = Smooth((t - start) / length);
    }
    if (a.fill > 0.f) {
        animate(kFillStart, kFillTime);
        a.fill *= FluentEntrance((t - kFillStart) / kFillTime);
    }
    if (level > 100) return f;
    if (warning == Warning::Critical) {
        animate(kCriticalFirst, kCriticalPulse);
        animate(kCriticalSecond, kCriticalPulse);
        a.flash = std::max(Pulse(t, kCriticalFirst, kCriticalPulse), Pulse(t, kCriticalSecond, kCriticalPulse));
        a.signal = a.flash;
    } else if (style == Style::Pulse) {
        animate(kPulseStart, kPulseTime);
        a.signal = .68f * Pulse(t, kPulseStart, kPulseTime);
    } else {
        animate(kSweepStart, kSweepTime);
        const float sweep = (t - kSweepStart) / kSweepTime;
        if (sweep > 0.f && sweep < 1.f) a.sweep = sweep;
    }
    if (level == 100) {
        animate(kTickStart, kTickTime);
        a.check = Smooth((t - kTickStart) / kTickTime);
    }
    return f;
}

struct Canvas {
    SIZE size{};
    float scale{};
    float cornerRadius{};
    GraphicsPath outline, borderRing{FillModeAlternate};
    PercentLayout layout = PercentLayout::Replace;
    HDC dc{};
    HBITMAP dib{};
    HGDIOBJ stock{};
    void* bits{};
    std::optional<Bitmap> surface;
    std::optional<Font> amountFont;
    StringFormat amountFormat{StringFormat::GenericTypographic()};

    bool Create(SIZE next, PercentLayout selected) {
        size = next;
        layout = selected;
        dc = CreateCompatibleDC(nullptr);
        if (!dc) return Win32Failure(L"CreateCompatibleDC");
        BITMAPINFO info{};
        info.bmiHeader = {sizeof(BITMAPINFOHEADER), size.cx, -size.cy, 1, 32, BI_RGB};
        dib = CreateDIBSection(dc, &info, DIB_RGB_COLORS, &bits, nullptr, 0);
        if (!dib || !bits) return Win32Failure(L"CreateDIBSection");
        stock = SelectObject(dc, dib);
        if (!stock || stock == HGDI_ERROR) return Win32Failure(L"SelectObject");
        surface.emplace(size.cx, size.cy, PixelFormat32bppPARGB);
        if (!GraphicsOk(L"Bitmap", surface->GetLastStatus())) return false;
        const float width = static_cast<float>(size.cx), height = static_cast<float>(size.cy);
        scale = std::min(width / (BodyWidth(layout) + 2 * kFlyoutBorder),
                         height / (kHeight + 2 * kFlyoutBorder));
        cornerRadius = kFlyoutRadius * scale;
        const float stroke = kFlyoutBorder * scale;
        RoundPath(outline, {0, 0, width, height}, cornerRadius);
        if (!GraphicsOk(L"Contorno", borderRing.AddPath(&outline, FALSE))) return false;
        RoundPath(borderRing, {stroke, stroke, width - 2 * stroke, height - 2 * stroke},
                  cornerRadius - stroke);
        if (layout == PercentLayout::Icon) return true;
        amountFont.emplace(L"Segoe UI", 13.5f, FontStyleRegular, UnitPixel);
        if (amountFont->GetLastStatus() != Ok) {
            amountFont.emplace(FontFamily::GenericSansSerif(), 13.5f, FontStyleRegular, UnitPixel);
            if (!GraphicsOk(L"Font", amountFont->GetLastStatus())) amountFont.reset();
        }
        amountFormat.SetFormatFlags(amountFormat.GetFormatFlags() | StringFormatFlagsNoWrap);
        amountFormat.SetLineAlignment(StringAlignmentCenter);
        amountFormat.SetAlignment(layout == PercentLayout::Right ? StringAlignmentFar : StringAlignmentCenter);
        return true;
    }

    bool Draw(const Artwork& a, BYTE level, Style style, const Palette& p,
              const wchar_t* amount, bool material) {
        Graphics g(&*surface);
        if (!GraphicsOk(L"Graphics", g.GetLastStatus()) ||
            !GraphicsOk(L"Clear", g.Clear(Color(0, 0, 0, 0)))) return false;
        g.SetPageUnit(UnitPixel);
        g.SetSmoothingMode(SmoothingModeAntiAlias);
        g.SetTextRenderingHint(TextRenderingHintAntiAliasGridFit);
        {
            // Both paths use physical pixel edges. The stroke sits entirely
            // inside the same outer curve the compositor uses for the glass.
            g.SetPixelOffsetMode(PixelOffsetModeHalf);
            if (!material) {
                SolidBrush face(Shade(p.surface, p.surfaceAlpha / 255.f));
                if (!GraphicsOk(L"FillPath", g.FillPath(&face, &outline))) return false;
            }
            SolidBrush edge(Shade(p.border, p.borderAlpha / 255.f));
            if (!GraphicsOk(L"Bordo", g.FillPath(&edge, &borderRing))) return false;
            g.SetPixelOffsetMode(PixelOffsetModeDefault);
        }

        const float width = BodyWidth(layout);
        g.TranslateTransform((size.cx - width * scale) / 2.f, (size.cy - kHeight * scale) / 2.f);
        g.ScaleTransform(scale, scale);
        Palette colors = p;
        const auto warning = WarningFor(level);
        if (level > 100) {
            colors.accent = p.fg;
        } else if (warning != Warning::None) {
            colors.accent = warning == Warning::Amber ? p.amber : p.red;
            colors.highlight = MixRgb(colors.accent, p.fg, .38f);
        }
        const float mix = amountFont && level <= 100 ? a.percentMix : 0.f;
        BatteryIcon(g, colors, a, warning, 1.f - Unit(mix / .65f));
        ChargeBar(g, colors, a, style, layout);
        const float labelAlpha = layout == PercentLayout::Right ? 1.f : Unit((mix - .35f) / .65f);
        if (amountFont && level <= 100 && labelAlpha > 0) {
            SolidBrush ink(Shade(p.fg, labelAlpha * (p.textAlpha / 255.f)));
            const RectF box = layout == PercentLayout::Right ? RectF{147, 0, 40, kHeight}
                                                              : RectF{2, 0, 40, kHeight};
            g.DrawString(amount, -1, &*amountFont, box, &amountFormat, &ink);
        }
        return true;
    }

    bool Paint(const Artwork& a, BYTE level, Style style, const Palette& p,
               const wchar_t* amount, bool material) {
        if (!Draw(a, level, style, p, amount, material)) return false;
        // The drawing context is closed. Publish completed premultiplied pixels to USER32.
        const Rect bounds(0, 0, size.cx, size.cy);
        BitmapData data{};
        if (!GraphicsOk(L"LockBits", surface->LockBits(&bounds, ImageLockModeRead,
                                                       PixelFormat32bppPARGB, &data))) return false;
        const auto* src = static_cast<const BYTE*>(data.Scan0);
        const auto stride = static_cast<std::ptrdiff_t>(size.cx) * 4;
        if (data.Stride == stride) {
            std::memcpy(bits, src, stride * size.cy);
        } else {
            auto* dst = static_cast<BYTE*>(bits);
            for (LONG y = 0; y < size.cy; ++y)
                std::memcpy(dst + y * stride, src + std::ptrdiff_t(y) * data.Stride, stride);
        }
        return GraphicsOk(L"UnlockBits", surface->UnlockBits(&data));
    }

    // One static premultiplied BGRA texture supplies the outline alpha and
    // fine acrylic grain. It is generated from our vector path on layout only.
    bool MaterialMask(std::vector<DWORD>& pixels) const {
        Bitmap mask(size.cx, size.cy, PixelFormat32bppPARGB);
        if (!GraphicsOk(L"Bitmap maschera", mask.GetLastStatus())) return false;
        {
            Graphics g(&mask);
            g.SetPageUnit(UnitPixel);
            g.SetSmoothingMode(SmoothingModeAntiAlias);
            g.SetPixelOffsetMode(PixelOffsetModeHalf);
            SolidBrush white(Color(255, 255, 255, 255));
            if (!GraphicsOk(L"Clear maschera", g.Clear(Color(0, 0, 0, 0))) ||
                !GraphicsOk(L"FillPath maschera", g.FillPath(&white, &outline))) return false;
        }

        pixels.resize(size_t(size.cx) * size.cy);
        const Rect bounds(0, 0, size.cx, size.cy);
        BitmapData data{};
        if (!GraphicsOk(L"LockBits maschera", mask.LockBits(&bounds, ImageLockModeRead,
                                                            PixelFormat32bppPARGB, &data))) return false;
        DWORD noise = 0x7f4a7c15;
        for (LONG y = 0; y < size.cy; ++y) {
            const auto* row = reinterpret_cast<const DWORD*>(
                static_cast<const BYTE*>(data.Scan0) + std::ptrdiff_t(y) * data.Stride);
            auto* dst = pixels.data() + size_t(y) * size.cx;
            for (LONG x = 0; x < size.cx; ++x) {
                const DWORD alpha = row[x] >> 24;
                noise = 1664525u * noise + 1013904223u;
                const DWORD gray = ((noise >> 24) * alpha + 127) / 255;
                dst[x] = (alpha << 24) | (gray * 0x010101u);
            }
        }
        return GraphicsOk(L"UnlockBits maschera", mask.UnlockBits(&data));
    }

    // Also exclude fully uncovered pixels from the native window itself. All
    // partially covered pixels stay inside so the compositor can antialias them.
    bool ClipMaterialWindow(HWND window, const std::vector<DWORD>& mask) const {
        std::vector<RECT> bands;
        for (LONG y = 0; y < size.cy; ++y) {
            const auto* row = mask.data() + size_t(y) * size.cx;
            LONG left = 0, right = size.cx;
            while (left < right && !(row[left] >> 24)) ++left;
            while (right > left && !(row[right - 1] >> 24)) --right;
            if (left == right) continue;
            if (!bands.empty() && bands.back().bottom == y &&
                bands.back().left == left && bands.back().right == right) {
                bands.back().bottom = y + 1;
            } else {
                bands.push_back({left, y, right, y + 1});
            }
        }
        if (bands.empty()) return false;
        const auto bytes = static_cast<DWORD>(bands.size() * sizeof(RECT));
        const RGNDATAHEADER header{sizeof(RGNDATAHEADER), RDH_RECTANGLES,
                                   static_cast<DWORD>(bands.size()), bytes, {0, 0, size.cx, size.cy}};
        std::vector<BYTE> data(sizeof(header) + bytes);
        std::memcpy(data.data(), &header, sizeof(header));
        std::memcpy(data.data() + sizeof(header), bands.data(), bytes);
        HRGN region = ExtCreateRegion(nullptr, static_cast<DWORD>(data.size()),
                                      reinterpret_cast<const RGNDATA*>(data.data()));
        if (!region) return Win32Failure(L"ExtCreateRegion");
        if (SetWindowRgn(window, region, IsWindowVisible(window))) return true;  // USER32 owns the region.
        const DWORD error = GetLastError();
        DeleteObject(region);
        return Win32Failure(L"SetWindowRgn", error);
    }

    ~Canvas() {
        if (stock && stock != HGDI_ERROR) SelectObject(dc, stock);
        if (dib) DeleteObject(dib);
        if (dc) DeleteDC(dc);
    }
};

namespace Wuc = winrt::Windows::UI::Composition;
using EffectSource = winrt::Windows::Graphics::Effects::IGraphicsEffectSource;
using GraphicsEffect = winrt::Windows::Graphics::Effects::IGraphicsEffect;

// Blend and Composite have two inputs and one enumeration property at index zero.
struct TwoInputEffect : winrt::implements<TwoInputEffect, GraphicsEffect, EffectSource, GlowEffectInterop> {
    GUID effectId;
    winrt::hstring name;
    winrt::Windows::Foundation::IPropertyValue mode;
    EffectSource inputs[2];
    TwoInputEffect(GUID id, UINT32 value, EffectSource const& back, EffectSource const& front)
        : effectId(id), mode(winrt::Windows::Foundation::PropertyValue::CreateUInt32(value).as<winrt::Windows::Foundation::IPropertyValue>()),
          inputs{back, front} {}
    winrt::hstring Name() const { return name; }
    void Name(winrt::hstring const& value) { name = value; }
    HRESULT STDMETHODCALLTYPE GetEffectId(GUID* out) noexcept override {
        if (!out) return E_POINTER;
        *out = effectId; return S_OK;
    }
    HRESULT STDMETHODCALLTYPE GetNamedPropertyMapping(PCWSTR, UINT*, int*) noexcept override { return E_INVALIDARG; }
    HRESULT STDMETHODCALLTYPE GetPropertyCount(UINT* out) noexcept override {
        if (!out) return E_POINTER;
        *out = 1; return S_OK;
    }
    HRESULT STDMETHODCALLTYPE GetProperty(UINT index, void** out) noexcept override {
        if (!out) return E_POINTER;
        *out = nullptr;
        if (index != 0) return E_INVALIDARG;
        winrt::copy_to_abi(mode, *out); return S_OK;
    }
    HRESULT STDMETHODCALLTYPE GetSourceCount(UINT* out) noexcept override {
        if (!out) return E_POINTER;
        *out = 2; return S_OK;
    }
    HRESULT STDMETHODCALLTYPE GetSource(UINT index, void** out) noexcept override {
        if (!out) return E_POINTER;
        *out = nullptr;
        if (index >= 2) return E_INVALIDARG;
        winrt::copy_to_abi(inputs[index], *out); return S_OK;
    }
};

// Direct2D composites the first input as destination and the second as source.
// Destination-in multiplies the complete tinted backdrop by the outline alpha.
GraphicsEffect MaskedAcrylicGraph(const EffectSource& scene, const EffectSource& luma,
                                  const EffectSource& tint, const EffectSource& mask) {
    auto luminosity = winrt::make<TwoInputEffect>(CLSID_D2D1Blend, D2D1_BLEND_MODE_COLOR, scene, luma);
    auto color = winrt::make<TwoInputEffect>(CLSID_D2D1Blend, D2D1_BLEND_MODE_LUMINOSITY,
                                            luminosity.as<EffectSource>(), tint);
    return winrt::make<TwoInputEffect>(CLSID_D2D1Composite, D2D1_COMPOSITE_MODE_DESTINATION_IN,
                                       color.as<EffectSource>(), mask);
}

struct CompositionQueue {
    HMODULE library{};
    winrt::Windows::System::DispatcherQueueController owned{nullptr};
    void Ensure() {
        if (owned || winrt::Windows::System::DispatcherQueue::GetForCurrentThread()) return;
        if (!library) library = LoadLibraryExW(L"CoreMessaging.dll", nullptr, LOAD_LIBRARY_SEARCH_SYSTEM32);
        auto create = library ? reinterpret_cast<decltype(&CreateDispatcherQueueController)>(
                                   GetProcAddress(library, "CreateDispatcherQueueController")) : nullptr;
        if (!create) throw winrt::hresult_error(E_NOTIMPL);
        const DispatcherQueueOptions options{sizeof(options), DQTYPE_THREAD_CURRENT, DQTAT_COM_NONE};
        winrt::check_hresult(create(options, reinterpret_cast<PDISPATCHERQUEUECONTROLLER*>(winrt::put_abi(owned))));
    }
    ~CompositionQueue() {
        if (owned) try {
            auto done = owned.ShutdownQueueAsync();
            // No callbacks into the mod after the worker leaves its apartment.
            while (done.Status() == winrt::Windows::Foundation::AsyncStatus::Started) {
                MsgWaitForMultipleObjectsEx(0, nullptr, 20, QS_ALLINPUT, MWMO_INPUTAVAILABLE);
                MSG msg;
                while (PeekMessageW(&msg, nullptr, 0, 0, PM_REMOVE)) DispatchMessageW(&msg);
            }
        } catch (const winrt::hresult_error&) {}
        owned = nullptr;
        if (library) FreeLibrary(library);
    }
};

struct SurfaceTexture {
    winrt::com_ptr<IDXGISwapChain1> chain;
    Wuc::CompositionSurfaceBrush brush{nullptr};

    void Create(const Wuc::Compositor& compositor, IDXGIFactory2* factory, ID3D11Device* device, SIZE size) {
        DXGI_SWAP_CHAIN_DESC1 desc{};
        desc.Width = size.cx;
        desc.Height = size.cy;
        desc.Format = DXGI_FORMAT_B8G8R8A8_UNORM;
        desc.SampleDesc.Count = 1;
        desc.BufferUsage = DXGI_USAGE_RENDER_TARGET_OUTPUT;
        desc.BufferCount = 2;
        desc.Scaling = DXGI_SCALING_STRETCH;
        desc.SwapEffect = DXGI_SWAP_EFFECT_FLIP_SEQUENTIAL;
        desc.AlphaMode = DXGI_ALPHA_MODE_PREMULTIPLIED;
        winrt::check_hresult(factory->CreateSwapChainForComposition(device, &desc, nullptr, chain.put()));
        Wuc::ICompositionSurface surface{nullptr};
        using Interop = ABI::Windows::UI::Composition::ICompositorInterop;
        winrt::check_hresult(compositor.as<Interop>()->CreateCompositionSurfaceForSwapChain(chain.get(),
            reinterpret_cast<ABI::Windows::UI::Composition::ICompositionSurface**>(winrt::put_abi(surface))));
        brush = compositor.CreateSurfaceBrush(surface);
        brush.Stretch(Wuc::CompositionStretch::None);
        brush.HorizontalAlignmentRatio(0.f);
        brush.VerticalAlignmentRatio(0.f);
    }

    void Upload(ID3D11DeviceContext* context, const void* pixels, UINT stride) {
        winrt::com_ptr<ID3D11Texture2D> back;
        winrt::check_hresult(chain->GetBuffer(0, IID_PPV_ARGS(back.put())));
        context->UpdateSubresource(back.get(), 0, nullptr, pixels, stride, 0);
        winrt::check_hresult(chain->Present(0, 0));
    }
};

struct FlyoutGlass {
    HWND targetWindow{};
    Wuc::Core::CompositorController controller{nullptr};
    Wuc::Compositor compositor{nullptr};
    Wuc::Desktop::DesktopWindowTarget target{nullptr};
    Wuc::ContainerVisual root{nullptr};
    Wuc::SpriteVisual material{nullptr}, grain{nullptr}, foreground{nullptr};
    Wuc::CompositionEffectBrush acrylic{nullptr};
    Wuc::CompositionColorBrush luma{nullptr}, tint{nullptr};
    winrt::com_ptr<ID3D11Device> device;
    winrt::com_ptr<ID3D11DeviceContext> context;
    winrt::com_ptr<IDXGIFactory2> factory;
    SurfaceTexture mask, ink;
    SIZE extent{};

    void SetTheme(bool light) {
        // WinUI's default flyout acrylic recipe, applied to the live host backdrop.
        const BYTE neutral = light ? 0xfc : 0x2c;
        luma.Color({BYTE(light ? 217 : 245), neutral, neutral, neutral});
        tint.Color({BYTE(light ? 0 : 38), neutral, neutral, neutral});
        if (extent.cx) controller.Commit();
    }

    void Open(HWND window, CompositionQueue& queue, bool light) {
        targetWindow = window;
        queue.Ensure();
        const BOOL enable = TRUE;
        winrt::check_hresult(DwmSetWindowAttribute(window, DWMWA_USE_HOSTBACKDROPBRUSH, &enable, sizeof(enable)));
        controller = Wuc::Core::CompositorController();
        compositor = controller.Compositor();
        winrt::check_hresult(compositor.as<GlowDesktopInterop>()->CreateDesktopWindowTarget(window, TRUE, winrt::put_abi(target)));
        auto host = compositor.CreateHostBackdropBrush();
        if (!host) throw winrt::hresult_error(E_NOTIMPL);
        Wuc::CompositionEffectSourceParameter scene(L"Scene"), luminosity(L"Luma"), color(L"Tint"), outline(L"Outline");
        acrylic = compositor.CreateEffectFactory(MaskedAcrylicGraph(scene, luminosity, color, outline)).CreateBrush();
        luma = compositor.CreateColorBrush();
        tint = compositor.CreateColorBrush();
        acrylic.SetSourceParameter(L"Scene", host);
        acrylic.SetSourceParameter(L"Luma", luma);
        acrylic.SetSourceParameter(L"Tint", tint);
        SetTheme(light);

        root = compositor.CreateContainerVisual();
        material = compositor.CreateSpriteVisual();
        grain = compositor.CreateSpriteVisual();
        foreground = compositor.CreateSpriteVisual();
        material.Brush(acrylic);
        grain.Opacity(.02f);
        root.Children().InsertAtBottom(material);
        root.Children().InsertAtTop(grain);
        root.Children().InsertAtTop(foreground);

        HRESULT hr = D3D11CreateDevice(nullptr, D3D_DRIVER_TYPE_HARDWARE, nullptr,
            D3D11_CREATE_DEVICE_BGRA_SUPPORT, nullptr, 0, D3D11_SDK_VERSION, device.put(), nullptr, context.put());
        if (FAILED(hr)) winrt::check_hresult(D3D11CreateDevice(nullptr, D3D_DRIVER_TYPE_WARP, nullptr,
            D3D11_CREATE_DEVICE_BGRA_SUPPORT, nullptr, 0, D3D11_SDK_VERSION, device.put(), nullptr, context.put()));
        winrt::com_ptr<IDXGIAdapter> adapter;
        winrt::check_hresult(device.as<IDXGIDevice>()->GetAdapter(adapter.put()));
        winrt::check_hresult(adapter->GetParent(IID_PPV_ARGS(factory.put())));
    }

    void Upload(const Canvas& canvas) {
        const SIZE size = canvas.size;
        const UINT stride = UINT(size.cx) * 4;
        if (size.cx != extent.cx || size.cy != extent.cy) {
            std::vector<DWORD> coverage;
            if (!canvas.MaterialMask(coverage) || !canvas.ClipMaterialWindow(targetWindow, coverage))
                throw winrt::hresult_error(E_FAIL);
            SurfaceTexture nextMask, nextInk;
            nextMask.Create(compositor, factory.get(), device.get(), size);
            nextInk.Create(compositor, factory.get(), device.get(), size);
            nextMask.Upload(context.get(), coverage.data(), stride);
            nextInk.Upload(context.get(), canvas.bits, stride);
            acrylic.SetSourceParameter(L"Outline", nextMask.brush);
            grain.Brush(nextMask.brush);
            foreground.Brush(nextInk.brush);
            const winrt::Windows::Foundation::Numerics::float2 dimensions{float(size.cx), float(size.cy)};
            root.Size(dimensions);
            material.Size(dimensions);
            grain.Size(dimensions);
            foreground.Size(dimensions);
            // Attach the tree only after all layers have valid premultiplied pixels.
            if (!extent.cx) target.Root(root);
            mask = std::move(nextMask);
            ink = std::move(nextInk);
            extent = size;
        } else {
            ink.Upload(context.get(), canvas.bits, stride);
        }
        controller.Commit();
    }

    ~FlyoutGlass() {
        if (target) try { target.Close(); } catch (const winrt::hresult_error&) {}
        if (controller) try { controller.Close(); } catch (const winrt::hresult_error&) {}
    }
};

bool ReadWindowsAccent() {
    PCWSTR value = Wh_GetStringSetting(L"chargeColor");
    if (!value) return false;
    const bool windows = std::wcscmp(value, L"windows") == 0;
    Wh_FreeStringSetting(value);
    return windows;
}

Style ReadStyle() {
    Style style = Style::Automatic;
    if (PCWSTR effect = Wh_GetStringSetting(L"effect")) {
        if (std::wcscmp(effect, L"impulso") == 0) style = Style::Pulse;
        else if (std::wcscmp(effect, L"scansione") == 0) style = Style::Segments;
        Wh_FreeStringSetting(effect);
    }
    return style;
}

PercentLayout ReadPercentLayout() {
    PercentLayout layout = PercentLayout::Replace;
    if (PCWSTR value = Wh_GetStringSetting(L"percentLayout")) {
        if (std::wcscmp(value, L"icon") == 0) layout = PercentLayout::Icon;
        if (std::wcscmp(value, L"right") == 0) layout = PercentLayout::Right;
        Wh_FreeStringSetting(value);
    }
    return layout;
}

// A slide exposes only the portion of the flyout above the work-area edge.
// Both the DWM and layered paths present precisely this rectangle.
RECT FlyoutBounds(RECT work, SIZE size, float scale, float slide) {
    const LONG x = work.left + (work.right - work.left - size.cx) / 2;
    const LONG rest = std::max<LONG>(work.top, work.bottom - size.cy - std::lround(kBottomGap * scale));
    const LONG y = rest + std::lround((work.bottom - rest) * Unit(slide));
    return {x, y, x + size.cx, std::min(work.bottom, y + size.cy)};
}

class FrameSync {
    using WaitForClock = DWORD (WINAPI*)(UINT, const HANDLE*, DWORD);
    HMODULE dcomp{};
    WaitForClock wait{};
    bool tried = false;
public:
    ~FrameSync() { if (dcomp) FreeLibrary(dcomp); }

    DWORD Wait(DWORD fallbackMs) {
        if (!tried) {
            tried = true;
            dcomp = LoadLibraryExW(L"dcomp.dll", nullptr, LOAD_LIBRARY_SEARCH_SYSTEM32);
            if (dcomp) wait = reinterpret_cast<WaitForClock>(GetProcAddress(dcomp, "DCompositionWaitForCompositorClock"));
        }
        if (!wait) return fallbackMs;
        const auto start = Clock::now();
        const DWORD status = wait(1, &gStop, 50);
        constexpr DWORD presentOccluded = 0xc01e0006;  // STATUS_GRAPHICS_PRESENT_OCCLUDED
        if (status == presentOccluded) return 50;
        const auto elapsed = Clock::now() - start;
        if (status == 0 && elapsed >= std::chrono::microseconds(250)) return 0;
        const auto waited = std::chrono::duration_cast<std::chrono::milliseconds>(elapsed).count();
        return waited >= fallbackMs ? 0 : fallbackMs - static_cast<DWORD>(waited);
    }
};

void ConfigurePopupFrame(HWND window) {
    const BOOL disableTransitions = TRUE;
    DwmSetWindowAttribute(window, DWMWA_TRANSITIONS_FORCEDISABLED, &disableTransitions, sizeof(disableTransitions));
    const COLORREF noBorder = DWMWA_COLOR_NONE;
    DwmSetWindowAttribute(window, DWMWA_BORDER_COLOR, &noBorder, sizeof(noBorder));
    const DWM_SYSTEMBACKDROP_TYPE noWindowMaterial = DWMSBT_NONE;
    DwmSetWindowAttribute(window, DWMWA_SYSTEMBACKDROP_TYPE, &noWindowMaterial, sizeof(noWindowMaterial));
}

LRESULT CALLBACK GlassWindowProc(HWND window, UINT msg, WPARAM wp, LPARAM lp) {
    if (msg == WM_NCCREATE) {
        auto* create = reinterpret_cast<CREATESTRUCTW*>(lp);
        SetWindowLongPtrW(window, GWLP_USERDATA, reinterpret_cast<LONG_PTR>(create->lpCreateParams));
    } else if (msg == WM_DPICHANGED) {
        auto receiver = reinterpret_cast<HWND>(GetWindowLongPtrW(window, GWLP_USERDATA));
        if (receiver) PostMessageW(receiver, kGlassDpiChanged, 0, 0);
        return 0;
    } else if (msg == WM_ERASEBKGND) {
        return 1;
    } else if (msg == WM_PAINT) {
        PAINTSTRUCT ps{};
        BeginPaint(window, &ps);
        EndPaint(window, &ps);
        return 0;
    } else if (msg == WM_NCHITTEST) {
        return HTTRANSPARENT;
    } else if (msg == WM_MOUSEACTIVATE) {
        return MA_NOACTIVATE;
    }
    return DefWindowProcW(window, msg, wp, lp);
}

ATOM RegisterGlassClass(HINSTANCE module) {
    WNDCLASSW cls{};
    cls.hInstance = module;
    cls.lpszClassName = kGlassClass;
    cls.lpfnWndProc = GlassWindowProc;
    return RegisterClassW(&cls);  // No class brush or shadow.
}

struct Overlay {
    HWND hwnd{}, glassWindow{};
    ATOM glassClass{};
    HPOWERNOTIFY sourceNotification{}, saverNotification{}, percentNotification{};
    UISettings systemSettings{nullptr};
    CompositionQueue compositionQueue;
    std::optional<FlyoutGlass> glass;
    ULONG_PTR gdiplus{};
    Style style = Style::Automatic;
    bool useWindowsAccent = false;
    PercentLayout percentLayout = PercentLayout::Replace;
    int durationMs{}, percentDelayMs{};
    Preferences prefs{};
    bool materialRejected = false, resetMaterial = false;
    Supply source = Supply::Unknown;
    bool pendingPlug = false, displayOn = true, awaitingWake = false, locked = false;
    bool motion = true, preview = false, layoutDirty = true, appearanceDirty = true;
    bool firstFrame = true;
    unsigned failedFrames = 0;
    BYTE battery = 255;
    wchar_t amount[8]{};
    Palette palette{};
    RECT work{}, lastBounds{};
    DWORD frameMs = 17;
    std::optional<Clock::time_point> started;
    std::optional<Canvas> canvas;
    std::optional<Artwork> lastArt;

    HWND DisplayWindow() const { return glass ? glassWindow : hwnd; }

    ~Overlay() {
        LayeredSurface();
        canvas.reset();
        if (gdiplus) GdiplusShutdown(gdiplus);
    }

    void Hide() {
        if (hwnd && IsWindowVisible(hwnd)) ShowWindow(hwnd, SW_HIDE);
        started.reset();
        LayeredSurface();
        canvas.reset();
        lastArt.reset();
        lastBounds = {};
    }

    void SetLevel(BYTE level) {
        battery = level <= 100 ? level : 255;
        if (battery <= 100) std::swprintf(amount, 8, L"%u%%", static_cast<unsigned>(battery));
        else amount[0] = L'\0';
        lastArt.reset();
    }

    void RefreshVisibleLevel(const SYSTEM_POWER_STATUS& status) {
        const BYTE level = HasBattery(status) && status.BatteryLifePercent <= 100 ? status.BatteryLifePercent : 255;
        if (started && battery != level) SetLevel(level);
    }

    void Start(BYTE level, bool isPreview = false) {
        if (awaitingWake || locked || !displayOn) return;
        if (!started) materialRejected = false;
        SetLevel(level);
        preview = isPreview;
        layoutDirty = appearanceDirty = true;
        firstFrame = true;
        failedFrames = 0;
        started = Clock::now();
    }

    void Preview() {
        SYSTEM_POWER_STATUS status{};
        Start(GetSystemPowerStatus(&status) && HasBattery(status) ? status.BatteryLifePercent : 255, true);
    }

    void LayeredSurface() {
        if (!glassWindow) return;
        if (IsWindowVisible(glassWindow)) ShowWindow(glassWindow, SW_HIDE);
        glass.reset();
        DestroyWindow(glassWindow);
        glassWindow = nullptr;
        layoutDirty = true;
        lastBounds = {};
    }

    void SelectSurface() {
        if (resetMaterial) {
            LayeredSurface();
            resetMaterial = materialRejected = false;
        }
        BOOL composing = FALSE;
        if (!prefs.material || !glassClass || materialRejected || FAILED(DwmIsCompositionEnabled(&composing)) || !composing) {
            LayeredSurface();
            return;
        }
        try {
            if (glass) {
                glass->SetTheme(prefs.light);
                return;
            }
            // Never reuse a formerly layered HWND as a composition target. This
            // popup starts without a redirection bitmap or a whole-window backdrop.
            const auto module = reinterpret_cast<HINSTANCE>(GetWindowLongPtrW(hwnd, GWLP_HINSTANCE));
            glassWindow = CreateWindowExW(WS_EX_NOREDIRECTIONBITMAP | WS_EX_TOPMOST | WS_EX_NOACTIVATE |
                WS_EX_TOOLWINDOW | WS_EX_TRANSPARENT, MAKEINTATOM(glassClass), L"", WS_POPUP | WS_DISABLED,
                0, 0, 1, 1, nullptr, nullptr, module, hwnd);
            if (!glassWindow) winrt::throw_last_error();
            ConfigurePopupFrame(glassWindow);
            glass.emplace().Open(glassWindow, compositionQueue, prefs.light);
            if (IsWindowVisible(hwnd)) ShowWindow(hwnd, SW_HIDE);
            layoutDirty = true;
            lastBounds = {};
            Wh_Log(L"Sfondo: acrilico con maschera alpha");
        } catch (...) {
            Wh_Log(L"Acrilico con maschera non disponibile (0x%08X), uso trasparenza per pixel",
                   unsigned(winrt::to_hresult().value));
            materialRejected = true;
            LayeredSurface();
        }
    }

    void ReadAppearance() {
        prefs = WindowsPreferences(systemSettings, durationMs);
        palette = WindowsPalette(prefs, systemSettings, useWindowsAccent);
        // Turning motion off settles the current alert immediately. Enabling
        // it again should not replay an entrance or replace an already visible number.
        motion = prefs.motion && (firstFrame || motion);
        SelectSurface();
        lastArt.reset();
    }

    bool PrepareLayout() {
        const HWND display = DisplayWindow();
        MONITORINFOEXW mi{};
        mi.cbSize = sizeof(mi);
        const auto monitor = MonitorFromPoint({0, 0}, MONITOR_DEFAULTTOPRIMARY);
        if (!GetMonitorInfoW(monitor, &mi)) return Win32Failure(L"GetMonitorInfo");
        work = mi.rcWork;
        const RECT& r = work;
        if (IsRectEmpty(&r)) return Win32Failure(L"Area di lavoro", ERROR_INVALID_DATA);
        if (MonitorFromWindow(display, MONITOR_DEFAULTTONEAREST) != monitor) {
            // GetDpiForWindow follows the popup. Move the hidden HWND to the
            // primary monitor before sizing the bitmap for its physical pixels.
            ShowWindow(display, SW_HIDE);
            if (!SetWindowPos(display, nullptr, r.left + (r.right - r.left) / 2,
                              r.top + (r.bottom - r.top) / 2, 1, 1, SWP_NOZORDER | SWP_NOACTIVATE))
                return Win32Failure(L"SetWindowPos");
        }
        const UINT dpi = GetDpiForWindow(display);
        const int effectiveDpi = dpi ? static_cast<int>(dpi) : 96;
        const SIZE size{
            std::min<LONG>(r.right - r.left, MulDiv(static_cast<int>(BodyWidth(percentLayout) + 2 * kFlyoutBorder), effectiveDpi, 96)),
            std::min<LONG>(r.bottom - r.top, MulDiv(static_cast<int>(kHeight + 2 * kFlyoutBorder), effectiveDpi, 96))};
        if (size.cx <= 0 || size.cy <= 0) return Win32Failure(L"Dimensione finestra", ERROR_INVALID_DATA);
        DEVMODEW mode{};
        mode.dmSize = sizeof(mode);
        const DWORD hz = EnumDisplaySettingsW(mi.szDevice, ENUM_CURRENT_SETTINGS, &mode)
                             ? mode.dmDisplayFrequency : 0;
        frameMs = hz > 1 ? std::clamp<DWORD>((1000 + hz - 1) / hz, 4, 50) : 17;
        if (canvas && canvas->layout == percentLayout &&
            canvas->size.cx == size.cx && canvas->size.cy == size.cy) return true;
        if (!gdiplus) {
            GdiplusStartupInput input;
            ULONG_PTR token{};
            if (!GraphicsOk(L"GdiplusStartup", GdiplusStartup(&token, &input, nullptr))) return false;
            gdiplus = token;
        }
        canvas.emplace();
        lastArt.reset();
        if (canvas->Create(size, percentLayout)) return true;
        canvas.reset();
        return false;
    }

    bool Present(const RECT& bounds, bool repaint) {
        POINT position{bounds.left, bounds.top};
        SIZE visible{bounds.right - bounds.left, bounds.bottom - bounds.top};
        const bool resized = visible.cx != lastBounds.right - lastBounds.left ||
                             visible.cy != lastBounds.bottom - lastBounds.top;
        if (glass) {
            try {
                if (repaint) glass->Upload(*canvas);
            } catch (...) {
                Wh_Log(L"Presentazione acrilico fallita (0x%08X)", unsigned(winrt::to_hresult().value));
                return false;
            }
            // The client crops the complete masked scene during reveal and dismissal.
            return EqualRect(&lastBounds, &bounds) || SetWindowPos(glassWindow, nullptr, position.x, position.y,
                                                                   visible.cx, visible.cy, SWP_NOACTIVATE | SWP_NOZORDER);
        }
        if (!repaint && !resized)
            return !!SetWindowPos(hwnd, nullptr, position.x, position.y, 0, 0,
                                  SWP_NOSIZE | SWP_NOACTIVATE | SWP_NOZORDER);
        POINT zero{};
        BLENDFUNCTION blend{AC_SRC_OVER, 0, 255, AC_SRC_ALPHA};
        const auto upload = [&] {
            return UpdateLayeredWindow(hwnd, nullptr, &position, &visible, canvas->dc,
                                       &zero, 0, &blend, ULW_ALPHA);
        };
        if (upload()) return true;
        const DWORD error = GetLastError();
        const LONG_PTR styles = GetWindowLongPtrW(hwnd, GWL_EXSTYLE);
        DWORD flags{};
        if ((styles & WS_EX_LAYERED) && error != ERROR_INVALID_PARAMETER &&
            !GetLayeredWindowAttributes(hwnd, nullptr, nullptr, &flags))
            return Win32Failure(L"UpdateLayeredWindow", error);
        // SetLayeredWindowAttributes and per-pixel alpha are mutually exclusive
        // until the window's layered style is reset. Only touch our own popup.
        const auto setStyles = [&](LONG_PTR value) {
            SetLastError(ERROR_SUCCESS);
            return SetWindowLongPtrW(hwnd, GWL_EXSTYLE, value) || GetLastError() == ERROR_SUCCESS;
        };
        if ((styles & WS_EX_LAYERED) && !setStyles(styles & ~LONG_PTR(WS_EX_LAYERED)))
            return Win32Failure(L"SetWindowLongPtr");
        if (!setStyles(styles | WS_EX_LAYERED)) return Win32Failure(L"SetWindowLongPtr");
        return upload() || Win32Failure(L"UpdateLayeredWindow");
    }

    DWORD RetryFrame() {
        lastArt.reset();
        if (++failedFrames < 3) return 60 * failedFrames;
        Hide();
        return INFINITE;
    }

    DWORD FrameAt(Clock::time_point now) {
        if (pendingPlug && displayOn && !awaitingWake && !locked) {
            BOOL inputDesktop = TRUE;
            if (GetUserObjectInformationW(GetThreadDesktop(GetCurrentThreadId()),
                                          UOI_IO, &inputDesktop, sizeof(inputDesktop), nullptr) &&
                !inputDesktop)
                return 250;
            pendingPlug = false;
            SYSTEM_POWER_STATUS status{};
            if (GetSystemPowerStatus(&status) && HasBattery(status) &&
                status.ACLineStatus == 1)
                Start(status.BatteryLifePercent);
        }
        if (!started) return INFINITE;
        if (appearanceDirty) {
            appearanceDirty = false;
            ReadAppearance();
        }
        float t = std::chrono::duration<float>(now - *started).count();
        if (!firstFrame && t >= prefs.duration) {
            Hide();
            return INFINITE;
        }
        if (layoutDirty) {
            if (!PrepareLayout()) return RetryFrame();
            layoutDirty = false;
        }
        if (firstFrame) t = motion && prefs.duration >= .5f ?
            std::clamp<DWORD>(frameMs, 8, 24) / 1000.f : 0.f;
        const auto f = Sample(t, battery, style, percentLayout, motion, prefs.duration, percentDelayMs);
        const bool repaint = !lastArt || *lastArt != f.art;
        if (repaint) {
            if (!canvas->Paint(f.art, battery, style, palette, amount, glass.has_value())) return RetryFrame();
            lastArt = f.art;
        }
        const HWND display = DisplayWindow();
        const RECT bounds = FlyoutBounds(work, canvas->size, canvas->scale, f.slide);
        if (IsRectEmpty(&bounds)) {
            if (IsWindowVisible(display)) ShowWindow(display, SW_HIDE);
        } else if (repaint || !EqualRect(&lastBounds, &bounds) || !IsWindowVisible(display)) {
            if (!Present(bounds, repaint)) {
                if (glass) {
                    materialRejected = true;
                    LayeredSurface();
                    appearanceDirty = true;
                    lastArt.reset();
                    return 1;
                }
                return RetryFrame();
            }
            if (!IsWindowVisible(display)) {
                if (!SetWindowPos(display, HWND_TOPMOST, 0, 0, 0, 0,
                                  SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE | SWP_SHOWWINDOW)) {
                    Win32Failure(L"SetWindowPos (avviso)");
                    return RetryFrame();
                }
            }
            lastBounds = bounds;
        }
        if (firstFrame) {
            // Font loading, a delayed message or a retry must not consume the visible hold.
            started = Clock::now() - std::chrono::duration_cast<Clock::duration>(std::chrono::duration<float>(t));
            firstFrame = false;
            Wh_Log(L"Primo fotogramma presentato (x %ld, y %ld)", bounds.left, bounds.top);
        }
        failedFrames = 0;
        return static_cast<DWORD>(std::min<double>(INFINITE - 1,
            std::ceil(std::max(0., double(f.next) - t) * 1000.)));
    }

    void SourceChanged(Supply next) {
        if (next == Supply::Unknown || next == source) return;
        const auto old = source;
        source = next;
        if (next != Supply::Mains) {
            pendingPlug = false;
            if (started && !preview) Hide();
        } else if (old == Supply::Battery || old == Supply::ShortTerm) {
            pendingPlug = true;
        }
    }

    void Defer() {
        if (started) {
            if (!preview && source == Supply::Mains) pendingPlug = true;
            Hide();
        }
    }

    void RefreshPower() {
        SYSTEM_POWER_STATUS status{};
        if (!GetSystemPowerStatus(&status)) return;
        const auto next = LineSource(status.ACLineStatus);
        // A UPS may also report its AC line as offline.
        if (source != Supply::ShortTerm || next != Supply::Battery) SourceChanged(next);
        RefreshVisibleLevel(status);
    }

    void ApplySettings(bool saved) {
        style = ReadStyle();
        useWindowsAccent = ReadWindowsAccent();
        percentLayout = ReadPercentLayout();
        durationMs = Wh_GetIntSetting(L"durationMs");
        percentDelayMs = Wh_GetIntSetting(L"percentDelayMs");
        layoutDirty = appearanceDirty = true;
        if (saved && Wh_GetIntSetting(L"previewOnSave")) {
            Wh_Log(L"Anteprima richiesta");
            Preview();
        } else {
            lastArt.reset();
        }
    }

    void Resync() {
        SYSTEM_POWER_STATUS s{};
        source = GetSystemPowerStatus(&s) ? LineSource(s.ACLineStatus) : Supply::Unknown;
    }
};

LRESULT CALLBACK WindowProc(HWND hwnd, UINT msg, WPARAM wp, LPARAM lp) {
    if (msg == WM_NCCREATE) {
        auto* overlay = static_cast<Overlay*>(reinterpret_cast<CREATESTRUCTW*>(lp)->lpCreateParams);
        overlay->hwnd = hwnd;
        SetWindowLongPtrW(hwnd, GWLP_USERDATA, reinterpret_cast<LONG_PTR>(overlay));
    }
    auto* overlay = reinterpret_cast<Overlay*>(GetWindowLongPtrW(hwnd, GWLP_USERDATA));
    if (!overlay) return DefWindowProcW(hwnd, msg, wp, lp);
    if (msg == kGlassDpiChanged) {
        overlay->layoutDirty = true;
        return 0;
    }
    if (msg == WM_POWERBROADCAST) {
        if (wp == PBT_POWERSETTINGCHANGE && lp) {
            const auto* setting = reinterpret_cast<const POWERBROADCAST_SETTING*>(lp);
            if (setting->DataLength != sizeof(DWORD)) return TRUE;
            DWORD value{};
            std::memcpy(&value, setting->Data, sizeof(value));
            if (IsEqualGUID(setting->PowerSetting, kPowerSource) && value <= 2)
                overlay->SourceChanged(value == 0 ? Supply::Mains : value == 1 ? Supply::Battery : Supply::ShortTerm);
            if (IsEqualGUID(setting->PowerSetting, kSessionDisplay) && value <= 2) {
                overlay->displayOn = value != 0;
                if (overlay->displayOn) {
                    if (value == 1) overlay->awaitingWake = false;
                    overlay->RefreshPower();
                } else {
                    overlay->Defer();
                }
            }
            if (IsEqualGUID(setting->PowerSetting, kPowerSaving))
                overlay->appearanceDirty = true;
            if (IsEqualGUID(setting->PowerSetting, kBatteryPercent) && overlay->started) {
                SYSTEM_POWER_STATUS status{};
                if (GetSystemPowerStatus(&status)) overlay->RefreshVisibleLevel(status);
            }
        } else if (wp == PBT_APMPOWERSTATUSCHANGE) {
            overlay->appearanceDirty = true;
            overlay->RefreshPower();
        } else if (wp == PBT_APMSUSPEND) {
            overlay->awaitingWake = true;
            overlay->Defer();
        } else if (wp == PBT_APMRESUMEAUTOMATIC || wp == PBT_APMRESUMESUSPEND) {
            if (wp == PBT_APMRESUMESUSPEND) overlay->awaitingWake = false;
            overlay->RefreshPower();
        }
        return TRUE;
    }
    if (msg == WM_WTSSESSION_CHANGE) {
        if (wp == WTS_SESSION_LOCK) {
            overlay->locked = true;
            overlay->Defer();
        } else if (wp == WTS_SESSION_UNLOCK) {
            overlay->locked = false;
            overlay->awaitingWake = false;
            overlay->RefreshPower();
        }
        return 0;
    }
    if (msg == WM_DISPLAYCHANGE || msg == WM_DPICHANGED || msg == WM_SETTINGCHANGE)
        overlay->layoutDirty = true;
    if (msg == WM_DWMCOMPOSITIONCHANGED) overlay->resetMaterial = true;
    if (msg == WM_THEMECHANGED || msg == WM_SYSCOLORCHANGE || msg == WM_SETTINGCHANGE ||
        msg == WM_DWMCOMPOSITIONCHANGED || msg == WM_DWMCOLORIZATIONCOLORCHANGED)
        overlay->appearanceDirty = true;
    if (msg == WM_ERASEBKGND) return 1;
    if (msg == WM_NCHITTEST) return HTTRANSPARENT;
    return DefWindowProcW(hwnd, msg, wp, lp);
}

// Personalization also changes directly in Settings. Wake the existing window
// loop during a long hold without a timer or a callback on another thread.
struct PersonalizationWatch {
    HKEY key{};
    HANDLE event{};
    bool Arm() {
        return key && event && RegNotifyChangeKeyValue(key, FALSE, REG_NOTIFY_CHANGE_LAST_SET,
                                                       event, TRUE) == ERROR_SUCCESS;
    }
    PersonalizationWatch() {
        if (RegOpenKeyExW(HKEY_CURRENT_USER, kPersonalize, 0, KEY_NOTIFY, &key) == ERROR_SUCCESS)
            event = CreateEventW(nullptr, FALSE, FALSE, nullptr);
    }
    ~PersonalizationWatch() {
        if (key) RegCloseKey(key);
        if (event) CloseHandle(event);
    }
};

void RunReceiver() {
    SetThreadDpiAwarenessContext(DPI_AWARENESS_CONTEXT_PER_MONITOR_AWARE_V2);

    HINSTANCE module{};
    if (!GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS |
                            GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT, kWindowClass, &module)) {
        Win32Failure(L"GetModuleHandleEx");
        return;
    }
    WNDCLASSW cls{};
    cls.lpfnWndProc = WindowProc;
    cls.hInstance = module;
    cls.lpszClassName = kWindowClass;
    if (!RegisterClassW(&cls)) {
        Win32Failure(L"RegisterClass");
        return;
    }
    struct Runtime {
        HRESULT initialized = RoInitialize(RO_INIT_SINGLETHREADED);
        ~Runtime() { if (SUCCEEDED(initialized)) RoUninitialize(); }
    } runtime;
    Overlay overlay;
    overlay.glassClass = RegisterGlassClass(module);
    if (!overlay.glassClass) Win32Failure(L"RegisterClass (acrilico)");
    if (SUCCEEDED(runtime.initialized)) {
        try { overlay.systemSettings = UISettings(); }
        catch (const winrt::hresult_error&) {}
    }
    HWND hwnd = CreateWindowExW(WS_EX_LAYERED | WS_EX_TOPMOST | WS_EX_TRANSPARENT |
                                WS_EX_NOACTIVATE | WS_EX_TOOLWINDOW, kWindowClass, L"", WS_POPUP | WS_DISABLED,
                                0, 0, 1, 1, nullptr, nullptr, module, &overlay);
    if (hwnd) {
        ConfigurePopupFrame(hwnd);
        overlay.Resync();
        overlay.sourceNotification = RegisterPowerSettingNotification(hwnd, &kPowerSource, DEVICE_NOTIFY_WINDOW_HANDLE);
        if (!overlay.sourceNotification) Win32Failure(L"RegisterPowerSettingNotification");
        overlay.saverNotification = RegisterPowerSettingNotification(hwnd, &kPowerSaving, DEVICE_NOTIFY_WINDOW_HANDLE);
        overlay.percentNotification = RegisterPowerSettingNotification(hwnd, &kBatteryPercent, DEVICE_NOTIFY_WINDOW_HANDLE);
        overlay.displayOn = false;
        const auto display = RegisterPowerSettingNotification(hwnd, &kSessionDisplay, DEVICE_NOTIFY_WINDOW_HANDLE);
        if (!display) overlay.displayOn = true;
        const auto suspend = RegisterSuspendResumeNotification(hwnd, DEVICE_NOTIFY_WINDOW_HANDLE);
        const bool session = WTSRegisterSessionNotification(hwnd, NOTIFY_FOR_THIS_SESSION);
        overlay.ApplySettings(false);
        Wh_Log(L"Ricevitore pronto (PID %lu)", GetCurrentProcessId());
        FrameSync frames;
        PersonalizationWatch personalization;
        const HANDLE events[]{gStop, gSettingsChanged, personalization.event};
        DWORD waitCount = personalization.Arm() ? 3 : 2;
        while (WaitForSingleObject(gStop, 0) == WAIT_TIMEOUT) {
            MSG msg{};
            while (WaitForSingleObject(gStop, 0) == WAIT_TIMEOUT && PeekMessageW(&msg, nullptr, 0, 0, PM_REMOVE))
                DispatchMessageW(&msg);
            if (WaitForSingleObject(gStop, 0) != WAIT_TIMEOUT) break;
            DWORD delay = overlay.FrameAt(Clock::now());
            if (!delay) delay = frames.Wait(overlay.frameMs);
            const DWORD result = MsgWaitForMultipleObjectsEx(waitCount, events, delay, QS_ALLINPUT, MWMO_INPUTAVAILABLE);
            if (result == WAIT_FAILED) {
                Win32Failure(L"MsgWaitForMultipleObjectsEx");
                break;
            }
            if (result == WAIT_OBJECT_0) break;
            // The wait consumes the auto-reset settings event.
            if (result == WAIT_OBJECT_0 + 1) overlay.ApplySettings(true);
            if (waitCount == 3 && result == WAIT_OBJECT_0 + 2) {
                if (!personalization.Arm()) waitCount = 2;
                overlay.appearanceDirty = true;
            }
        }
        if (session) WTSUnRegisterSessionNotification(hwnd);
        if (suspend) UnregisterSuspendResumeNotification(suspend);
        if (display) UnregisterPowerSettingNotification(display);
        if (overlay.percentNotification) UnregisterPowerSettingNotification(overlay.percentNotification);
        if (overlay.saverNotification) UnregisterPowerSettingNotification(overlay.saverNotification);
        if (overlay.sourceNotification) UnregisterPowerSettingNotification(overlay.sourceNotification);
        overlay.Hide();
        DestroyWindow(hwnd);
    } else Win32Failure(L"CreateWindowEx");
    if (overlay.glassClass) UnregisterClassW(MAKEINTATOM(overlay.glassClass), module);
    UnregisterClassW(kWindowClass, module);
}

DWORD WINAPI RunOverlay(void*) {
    RunReceiver();
    return 0;
}
}  // namespace

BOOL WhTool_ModInit() {
    gStop = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    if (!gStop) return Win32Failure(L"CreateEvent (stop)");
    gSettingsChanged = CreateEventW(nullptr, FALSE, FALSE, nullptr);
    if (gSettingsChanged) {
        gThread = CreateThread(nullptr, 0, RunOverlay, nullptr, 0, nullptr);
        if (gThread) return TRUE;
        Win32Failure(L"CreateThread");
        CloseHandle(gSettingsChanged);
        gSettingsChanged = nullptr;
    } else Win32Failure(L"CreateEvent (impostazioni)");
    CloseHandle(gStop);
    gStop = nullptr;
    return FALSE;
}

void WhTool_ModSettingsChanged() {
    SetEvent(gSettingsChanged);
}

void WhTool_ModUninit() {
    SetEvent(gStop);
    if (gThread) {
        WaitForSingleObject(gThread, INFINITE);
        CloseHandle(gThread);
        gThread = nullptr;
    }
    CloseHandle(gSettingsChanged);
    CloseHandle(gStop);
    gSettingsChanged = gStop = nullptr;
}

////////////////////////////////////////////////////////////////////////////////
// Windhawk tool mod implementation for mods which don't need to inject to other
// processes or hook other functions. Context:
// https://github.com/ramensoftware/windhawk/wiki/Mods-as-tools:-Running-mods-in-a-dedicated-process
//
// The mod will load and run in a dedicated windhawk.exe process.
//
// Paste the code below as part of the mod code, and use these callbacks:
// * WhTool_ModInit
// * WhTool_ModSettingsChanged
// * WhTool_ModUninit
//
// Currently, other callbacks are not supported.

bool g_isToolModProcessLauncher;
HANDLE g_toolModProcessMutex;

void WINAPI EntryPoint_Hook() {
    Wh_Log(L">");
    ExitThread(0);
}

BOOL Wh_ModInit() {
    DWORD sessionId;
    if (ProcessIdToSessionId(GetCurrentProcessId(), &sessionId) &&
        sessionId == 0) {
        return FALSE;
    }

    bool isExcluded = false;
    bool isToolModProcess = false;
    bool isCurrentToolModProcess = false;
    int argc;
    LPWSTR* argv = CommandLineToArgvW(GetCommandLine(), &argc);
    if (!argv) {
        Wh_Log(L"CommandLineToArgvW failed");
        return FALSE;
    }

    for (int i = 1; i < argc; i++) {
        if (wcscmp(argv[i], L"-service") == 0 ||
            wcscmp(argv[i], L"-service-start") == 0 ||
            wcscmp(argv[i], L"-service-stop") == 0) {
            isExcluded = true;
            break;
        }
    }

    for (int i = 1; i < argc - 1; i++) {
        if (wcscmp(argv[i], L"-tool-mod") == 0) {
            isToolModProcess = true;
            if (wcscmp(argv[i + 1], WH_MOD_ID) == 0) {
                isCurrentToolModProcess = true;
            }
            break;
        }
    }

    LocalFree(argv);

    if (isExcluded) {
        return FALSE;
    }

    if (isCurrentToolModProcess) {
        g_toolModProcessMutex =
            CreateMutex(nullptr, TRUE, L"windhawk-tool-mod_" WH_MOD_ID);
        if (!g_toolModProcessMutex) {
            Wh_Log(L"CreateMutex failed");
            ExitProcess(1);
        }

        if (GetLastError() == ERROR_ALREADY_EXISTS) {
            Wh_Log(L"Tool mod already running (%s)", WH_MOD_ID);
            ExitProcess(1);
        }

        if (!WhTool_ModInit()) {
            ExitProcess(1);
        }

        IMAGE_DOS_HEADER* dosHeader =
            (IMAGE_DOS_HEADER*)GetModuleHandle(nullptr);
        IMAGE_NT_HEADERS* ntHeaders =
            (IMAGE_NT_HEADERS*)((BYTE*)dosHeader + dosHeader->e_lfanew);

        DWORD entryPointRVA = ntHeaders->OptionalHeader.AddressOfEntryPoint;
        void* entryPoint = (BYTE*)dosHeader + entryPointRVA;

        Wh_SetFunctionHook(entryPoint, (void*)EntryPoint_Hook, nullptr);
        return TRUE;
    }

    if (isToolModProcess) {
        return FALSE;
    }

    g_isToolModProcessLauncher = true;
    return TRUE;
}

void Wh_ModAfterInit() {
    if (!g_isToolModProcessLauncher) {
        return;
    }

    WCHAR currentProcessPath[MAX_PATH];
    switch (GetModuleFileName(nullptr, currentProcessPath,
                              ARRAYSIZE(currentProcessPath))) {
        case 0:
        case ARRAYSIZE(currentProcessPath):
            Wh_Log(L"GetModuleFileName failed");
            return;
    }

    WCHAR
    commandLine[MAX_PATH + 2 +
                (sizeof(L" -tool-mod \"" WH_MOD_ID "\"") / sizeof(WCHAR)) - 1];
    swprintf_s(commandLine, L"\"%s\" -tool-mod \"%s\"", currentProcessPath,
               WH_MOD_ID);

    HMODULE kernelModule = GetModuleHandle(L"kernelbase.dll");
    if (!kernelModule) {
        kernelModule = GetModuleHandle(L"kernel32.dll");
        if (!kernelModule) {
            Wh_Log(L"No kernelbase.dll/kernel32.dll");
            return;
        }
    }

    using CreateProcessInternalW_t = BOOL(WINAPI*)(
        HANDLE hUserToken, LPCWSTR lpApplicationName, LPWSTR lpCommandLine,
        LPSECURITY_ATTRIBUTES lpProcessAttributes,
        LPSECURITY_ATTRIBUTES lpThreadAttributes, WINBOOL bInheritHandles,
        DWORD dwCreationFlags, LPVOID lpEnvironment, LPCWSTR lpCurrentDirectory,
        LPSTARTUPINFOW lpStartupInfo,
        LPPROCESS_INFORMATION lpProcessInformation,
        PHANDLE hRestrictedUserToken);
    CreateProcessInternalW_t pCreateProcessInternalW =
        (CreateProcessInternalW_t)GetProcAddress(kernelModule,
                                                 "CreateProcessInternalW");
    if (!pCreateProcessInternalW) {
        Wh_Log(L"No CreateProcessInternalW");
        return;
    }

    STARTUPINFO si{
        .cb = sizeof(STARTUPINFO),
        .dwFlags = STARTF_FORCEOFFFEEDBACK,
    };
    PROCESS_INFORMATION pi;
    if (!pCreateProcessInternalW(nullptr, currentProcessPath, commandLine,
                                 nullptr, nullptr, FALSE, NORMAL_PRIORITY_CLASS,
                                 nullptr, nullptr, &si, &pi, nullptr)) {
        Wh_Log(L"CreateProcess failed");
        return;
    }

    CloseHandle(pi.hProcess);
    CloseHandle(pi.hThread);
}

void Wh_ModSettingsChanged() {
    if (g_isToolModProcessLauncher) {
        return;
    }

    WhTool_ModSettingsChanged();
}

void Wh_ModUninit() {
    if (g_isToolModProcessLauncher) {
        return;
    }

    WhTool_ModUninit();
    ExitProcess(0);
}

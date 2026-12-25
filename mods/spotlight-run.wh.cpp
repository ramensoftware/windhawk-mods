// ==WindhawkMod==
// @id              spotlight-run
// @name            Spotlight Run
// @description     Centers and restyles the classic Windows Run dialog while keeping its native controls.
// @description:it-IT Centra Esegui e trasforma la finestra classica in una barra in stile Spotlight.
// @version         1.4.0
// @author          sulfur
// @github          https://github.com/sulfur
// @include         explorer.exe
// @architecture    x86-64
// @compilerOptions -lcomctl32 -ldwmapi -lgdi32 -lgdiplus -ladvapi32 -lshell32 -lole32 -luuid
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Spotlight Run

Press **Win + R** for a compact, centered version of the classic Run dialog.
Windows still runs commands, completes paths and manages command history.
Use the chevron or F4 for history, the folder for Browse, the cross to cancel
and the return arrow to run. Drag the lens to move the bar.

Suggestions match command names from the first 64 Run history entries and a
built-in list of common commands. Paths and arguments are excluded. The mod
shows up to five matches without indexing installed apps. Previous commands take
priority for equal scores. Click a result or use the arrow keys to fill the
edit box. Press Enter to run the current text. Ctrl + Backspace deletes the
previous word. Ctrl + Z undoes the edit.

## Screenshots

| Dark mode | Light mode |
| --- | --- |
| ![Run with notepad.exe in dark mode](https://raw.githubusercontent.com/sulfur/OpenIconForChargingBattery/ed4cc01be18c470bcd1bce7ade08a9c00cde8a06/spotlight-run-dark-bar.png) | ![Run with notepad.exe in light mode](https://raw.githubusercontent.com/sulfur/OpenIconForChargingBattery/ed4cc01be18c470bcd1bce7ade08a9c00cde8a06/spotlight-run-light-bar.png) |
| ![Command suggestions for ms in dark mode](https://raw.githubusercontent.com/sulfur/OpenIconForChargingBattery/ed4cc01be18c470bcd1bce7ade08a9c00cde8a06/spotlight-run-dark-suggestions.png) | ![Command suggestions for ms in light mode](https://raw.githubusercontent.com/sulfur/OpenIconForChargingBattery/ed4cc01be18c470bcd1bce7ade08a9c00cde8a06/spotlight-run-light-suggestions.png) |
| ![History with display settings selected in dark mode](https://raw.githubusercontent.com/sulfur/OpenIconForChargingBattery/ed4cc01be18c470bcd1bce7ade08a9c00cde8a06/spotlight-run-dark-history.png) | ![History with display settings selected in light mode](https://raw.githubusercontent.com/sulfur/OpenIconForChargingBattery/ed4cc01be18c470bcd1bce7ade08a9c00cde8a06/spotlight-run-light-history.png) |

Shown at 150% scale with transparency set to 0%. The examples use sample commands.

## Compatibility and privacy

Modern Run Dialog UI provides its own input field and launcher. Spotlight Run
restyles the original Windows combo box and edit field, so Windows still
handles path completion, command history and execution.

Tested on Windows 11 x64 with the classic dialog in explorer.exe. The optional
modern WinUI dialog, high contrast, and dialogs with extra administrative
controls are left alone. Avoid enabling other Run dialog stylers at the same
time. Settings apply to the next dialog.

Matching runs locally. No commands are logged or sent over the network by the
mod. By default, Run gets a Fluent icon and a separate taskbar group. An
existing pinned shortcut may stay separate. The icon is cached in Windhawk's
storage for this mod and removed by Windhawk on uninstall. Enable **Keep the
Windows taskbar icon** to preserve the original grouping and skip icon creation.

## Italiano

Premi **Win + R**. La freccia apre la cronologia, la cartella apre Sfoglia.
Seleziona un suggerimento con le frecce o con un clic e premi Invio per
eseguirlo. I suggerimenti sono locali. Le impostazioni si applicano alla
prossima apertura. Serve la finestra Esegui classica di Windows.
Per impostazione predefinita la mod usa un'icona Fluent e un gruppo separato.
Attiva **Mantieni l'icona di Windows nella barra delle applicazioni** per
conservare il gruppo originale ed evitare la creazione del file dell'icona.
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- Theme: auto
  $name: Theme
  $name:it-IT: Tema
  $options:
  - auto: Follow Windows
  - dark: Dark
  - light: Light
  $options:it-IT:
  - auto: Segui Windows
  - dark: Scuro
  - light: Chiaro
- Transparency: 12
  $name: Transparency (%)
  $name:it-IT: Trasparenza (%)
  $description: 0 to 50. Set to 0 for opaque windows and less compositing.
  $description:it-IT: Da 0 a 50. A 0 la barra è opaca e richiede meno lavoro grafico.
- Scale: 100
  $name: Interface scale (%)
  $name:it-IT: Dimensioni dell'interfaccia (%)
  $description: 80 to 150. Scales the bar, text, menus and icons together.
  $description:it-IT: Da 80 a 150. Ridimensiona barra, testo, menu e icone insieme.
- Width: 540
  $name: Bar width
  $name:it-IT: Larghezza della barra
  $description: 420 to 1200 pixels before scaling.
  $description:it-IT: Da 420 a 1200 pixel prima del ridimensionamento.
- Monitor: cursor
  $name: Display
  $name:it-IT: Schermo
  $options:
  - cursor: Display with pointer
  - primary: Primary display
  - windows: Windows default
  $options:it-IT:
  - cursor: Schermo con il puntatore
  - primary: Schermo principale
  - windows: Schermo scelto da Windows
- Placeholder: ""
  $name: Placeholder
  $name:it-IT: Testo del campo vuoto
  $description: Leave blank to use the localized Run window title.
  $description:it-IT: Lascia vuoto per usare il titolo di Esegui nella lingua di Windows.
- Suggestions: true
  $name: Suggest commands while typing
  $name:it-IT: Suggerisci comandi mentre scrivo
  $description: Turn off to skip matching. Manual history stays available.
  $description:it-IT: Disattiva per evitare la ricerca. La cronologia resta disponibile.
- ExactOnly: false
  $name: Skip typo correction
  $name:it-IT: Disattiva la correzione dei refusi
  $description: Only match literal prefixes and substrings in suggestions.
  $description:it-IT: Cerca solo sequenze di lettere esatte nei suggerimenti.
- NativeIcon: false
  $name: Keep the Windows taskbar icon
  $name:it-IT: Mantieni l'icona di Windows nella barra delle applicazioni
  $description: Keep the original grouping and skip creating the Fluent icon.
  $description:it-IT: Mantieni il gruppo originale ed evita di generare l'icona Fluent.
*/
// ==/WindhawkModSettings==

#include <windows.h>
#include <commctrl.h>
#include <dwmapi.h>
#include <gdiplus.h>
#include <shobjidl.h>
#include <shlobj.h>
#include <windhawk_utils.h>
#include <algorithm>
#include <atomic>
#include <new>
#include <string>
#include <string_view>
#include <vector>

namespace {
constexpr int kCombo = 12298, kBrowse = 12288;
constexpr int kDialogIcon = 12297, kInstructions = 12289, kOpenLabel = 12305;
// Additional controls on administrative variants of the dialog.
constexpr int kAdminNotice = 12307, kAdminControl1 = 12326, kAdminControl2 = 12327;
constexpr int kControls[] = {kDialogIcon, kInstructions, kOpenLabel, kCombo,
                             kBrowse, IDCANCEL, IDOK};
constexpr UINT_PTR kSubclass = 0x5350524e;
constexpr wchar_t kProperty[] = L"Windhawk.SpotlightRun.1";
constexpr DWORD kDarkMode = 20, kCorners = 33, kBorder = 34;
constexpr UINT kLayoutFlags = SWP_NOZORDER | SWP_NOACTIVATE | SWP_NOOWNERZORDER;
static UINT g_restore;
static std::atomic<bool> g_stopping{false};
static decltype(&ShowWindow) g_show;

struct Palette {
    COLORREF base, ink, icon, muted, down, key, keyEdge, edge, focus;
};
constexpr Palette darkColors{RGB(43, 43, 47),    RGB(245, 245, 248), RGB(207, 207, 214),
                             RGB(172, 172, 181), RGB(77, 77, 85),    RGB(57, 57, 63),
                             RGB(81, 81, 88),    RGB(92, 92, 99),    RGB(115, 179, 255)};
constexpr Palette lightColors{RGB(248, 248, 250), RGB(30, 30, 34),    RGB(70, 70, 78),
                              RGB(108, 108, 119), RGB(213, 213, 220), RGB(237, 237, 241),
                              RGB(215, 215, 221), RGB(195, 195, 204), RGB(26, 107, 208)};

struct Options {
    int scale = 100, transparency = 12;
    bool suggestions = true, exactOnly = false, nativeIcon = false;
    int width = 540;
    bool dark = true;
    enum { Cursor, Primary, Windows } monitor = Cursor;
    wchar_t cue[128]{};
};

Options ReadOptions() {
    Options o;
    int scale = Wh_GetIntSetting(L"Scale");
    if (scale) {
        o.scale = std::clamp(scale, 80, 150);
    }
    o.transparency = std::clamp(Wh_GetIntSetting(L"Transparency"), 0, 50);
    o.suggestions = Wh_GetIntSetting(L"Suggestions") != 0;
    o.exactOnly = Wh_GetIntSetting(L"ExactOnly") != 0;
    o.nativeIcon = Wh_GetIntSetting(L"NativeIcon") != 0;
    int width = Wh_GetIntSetting(L"Width");
    if (width) {
        o.width = std::clamp(width, 420, 1200);
    }
    auto theme = WindhawkUtils::StringSetting::make(L"Theme");
    DWORD light = 0, bytes = sizeof(light);
    if (!wcscmp(theme, L"auto")) {
        RegGetValueW(HKEY_CURRENT_USER,
                     L"Software\\Microsoft\\Windows\\CurrentVersion\\Themes\\Personalize",
                     L"AppsUseLightTheme", RRF_RT_REG_DWORD, nullptr, &light, &bytes);
    }
    o.dark = !wcscmp(theme, L"dark") || (wcscmp(theme, L"light") && !light);
    auto mon = WindhawkUtils::StringSetting::make(L"Monitor");
    if (!wcscmp(mon, L"primary")) {
        o.monitor = Options::Primary;
    }
    if (!wcscmp(mon, L"windows")) {
        o.monitor = Options::Windows;
    }
    auto cue = WindhawkUtils::StringSetting::make(L"Placeholder");
    lstrcpynW(o.cue, cue, ARRAYSIZE(o.cue));
    return o;
}

struct Child {
    HWND window{};
    RECT bounds{};
};

struct Skin {
    PROPVARIANT oldResource{}, oldAppId{};
    bool resourceSet{}, appIdSet{};
    HICON largeIcon{}, smallIcon{}, previousLarge{}, previousSmall{};
    struct Candidate {
        std::wstring text, key;
    };
    std::vector<Candidate> commands;
    bool commandsReady{};
    bool history{}, layerAdded{};
    int wheel{};
    HWND hints{};
    bool inserting{};
    int picked = -1;
    HWND dlg{}, combo{}, edit{}, list{}, buttons[3]{};
    Child children[ARRAYSIZE(kControls)]{};
    RECT original{};
    LONG_PTR style{};
    HFONT oldFont{}, font{}, listFont{};
    int oldRows{}, oldItemHeight{}, rows = 7;
    DWORD oldListCorners{}, oldListBorder = 0xffffffff;
    HBRUSH bg{};
    ULONG_PTR token{};
    int dpi = 96;
    Options options{};
    Palette colors{};
    DWORD oldDark{}, oldCorners{}, oldBorder = 0xffffffff;
    bool layingOut{}, ready{}, composing{};
    int px(int units) const { return MulDiv(units, dpi, 96); }
    ~Skin() {
        PropVariantClear(&oldResource);
        PropVariantClear(&oldAppId);
        if (largeIcon) {
            DestroyIcon(largeIcon);
        }
        if (smallIcon) {
            DestroyIcon(smallIcon);
        }
        if (font) {
            DeleteObject(font);
        }
        if (listFont) {
            DeleteObject(listFont);
        }
        if (bg) {
            DeleteObject(bg);
        }
        if (token) {
            Gdiplus::GdiplusShutdown(token);
        }
    }
};

bool ClassIs(HWND w, PCWSTR expected) {
    wchar_t cls[64];
    return GetClassNameW(w, cls, ARRAYSIZE(cls)) && !_wcsicmp(cls, expected);
}

// Restrict styling to the ordinary shell Run template. Never suppress a
// privilege notice, a checkbox, or any unknown visible control.
bool IsRun(HWND w) {
    if ((GetWindowLongPtrW(w, GWL_STYLE) & WS_CHILD) ||
        !ClassIs(GetDlgItem(w, kCombo), L"ComboBox") ||
        !ClassIs(GetDlgItem(w, kBrowse), L"Button") ||
        !ClassIs(GetDlgItem(w, IDOK), L"Button") ||
        !ClassIs(GetDlgItem(w, IDCANCEL), L"Button") ||
        !ClassIs(GetDlgItem(w, kOpenLabel), L"Static") || !GetDlgItem(w, kInstructions) ||
        !GetDlgItem(w, kDialogIcon) || GetDlgItem(w, kAdminNotice) ||
        GetDlgItem(w, kAdminControl1) || GetDlgItem(w, kAdminControl2)) {
        return false;
    }
    for (HWND c = GetWindow(w, GW_CHILD); c; c = GetWindow(c, GW_HWNDNEXT)) {
        if (!(GetWindowLongPtrW(c, GWL_STYLE) & WS_VISIBLE)) {
            continue;
        }
        bool known = false;
        for (int id : kControls) {
            if (GetDlgCtrlID(c) == id) {
                known = true;
            }
        }
        if (!known) {
            return false;
        }
    }
    HIGHCONTRASTW hc{sizeof(hc)};
    return !SystemParametersInfoW(SPI_GETHIGHCONTRAST, sizeof(hc), &hc, 0) ||
           !(hc.dwFlags & HCF_HIGHCONTRASTON);
}

Gdiplus::Color ColorOf(COLORREF c) {
    return Gdiplus::Color(255, GetRValue(c), GetGValue(c), GetBValue(c));
}

void RoundBox(Gdiplus::Graphics& g,
              float x,
              float y,
              float w,
              float h,
              float r,
              COLORREF fill,
              COLORREF stroke,
              float weight) {
    using namespace Gdiplus;
    GraphicsPath path;
    float d = r * 2;
    path.AddArc(x, y, d, d, 180.f, 90.f);
    path.AddArc(x + w - d, y, d, d, 270.f, 90.f);
    path.AddArc(x + w - d, y + h - d, d, d, 0.f, 90.f);
    path.AddArc(x, y + h - d, d, d, 90.f, 90.f);
    path.CloseFigure();
    SolidBrush brush(ColorOf(fill));
    g.FillPath(&brush, &path);
    if (weight > 0) {
        Pen pen(ColorOf(stroke), weight);
        g.DrawPath(&pen, &path);
    }
}

// A 24-unit Fluent-style command lens. Same vector paths at every DPI.
void DrawRunIcon(Gdiplus::Graphics& g) {
    using namespace Gdiplus;
    const auto saved = g.Save();
    g.SetSmoothingMode(SmoothingModeAntiAlias);
    g.SetPixelOffsetMode(PixelOffsetModeHalf);
    g.TranslateTransform(-12.f, -12.f);
    {
        auto angled = g.Save();
        g.TranslateTransform(15.f, 15.f);
        g.RotateTransform(45.f);
        LinearGradientBrush grip(PointF(0, -2.1f), PointF(0, 2.1f), Color(255, 154, 158, 255),
                                 Color(255, 78, 43, 186));
        Color gripColors[] = {Color(255, 153, 161, 255), Color(255, 116, 109, 248),
                              Color(255, 74, 45, 190)};
        REAL stops[] = {0, .42f, 1};
        grip.SetInterpolationColors(gripColors, stops, 3);
        Pen handle(&grip, 4.f);
        handle.SetLineCap(LineCapRound, LineCapRound, DashCapRound);
        g.DrawLine(&handle, 0.f, 0.f, 8.35f, 0.f);
        LinearGradientBrush shade(PointF(1.f, 0), PointF(6.6f, 0), Color(170, 28, 12, 126),
                                  Color(0, 28, 12, 126));
        g.FillRectangle(&shade, 1.f, -1.96f, 5.55f, 3.92f);
        g.Restore(angled);
    }
    LinearGradientBrush rim(PointF(5.f, .65f), PointF(15.f, 19.5f), Color(255, 129, 247, 255),
                            Color(255, 47, 51, 196));
    Color colors[] = {Color(255, 140, 246, 255), Color(255, 28, 196, 251),
                      Color(255, 41, 123, 246), Color(255, 52, 48, 193)};
    REAL stops[] = {0, .32f, .72f, 1};
    rim.SetInterpolationColors(colors, stops, 4);
    g.FillEllipse(&rim, 1.f, 1.f, 18.3f, 18.3f);
    LinearGradientBrush glass(PointF(6.f, 2.f), PointF(14.f, 18.f), Color(255, 7, 189, 236),
                              Color(255, 58, 66, 219));
    Color lens[] = {Color(255, 12, 186, 231), Color(255, 12, 133, 237),
                    Color(255, 52, 75, 224)};
    REAL positions[] = {0, .52f, 1};
    glass.SetInterpolationColors(lens, positions, 3);
    g.FillEllipse(&glass, 2.43f, 2.43f, 15.44f, 15.44f);
    GraphicsPath sheen;
    sheen.AddArc(2.43f, 2.43f, 15.44f, 15.44f, 172.f, 161.f);
    sheen.AddBezier(17.02f, 6.65f, 13.4f, 11.8f, 7.4f, 8.05f, 2.5f, 11.23f);
    sheen.CloseFigure();
    LinearGradientBrush glint(PointF(9.f, 2.f), PointF(9.f, 11.5f), Color(104, 205, 252, 255),
                              Color(14, 202, 247, 255));
    g.FillPath(&glint, &sheen);
    Pen stroke(Color(255, 255, 255, 255), 1.68f);
    stroke.SetLineCap(LineCapRound, LineCapRound, DashCapRound);
    stroke.SetLineJoin(LineJoinRound);
    PointF prompt[] = {{6.55f, 7.42f}, {9.4f, 10.15f}, {6.55f, 12.88f}};
    g.DrawLines(&stroke, prompt, 3);
    g.DrawLine(&stroke, 10.9f, 12.88f, 14.f, 12.88f);
    g.Restore(saved);
}

// Draw a real per-window icon for the shell. Never change the shared
// #32770 class icon or the icon of the Explorer process.
HICON MakeRunIcon(int side) {
    Gdiplus::Bitmap image(side, side, PixelFormat32bppARGB);
    if (image.GetLastStatus() != Gdiplus::Ok) {
        return nullptr;
    }
    {
        Gdiplus::Graphics g(&image);
        g.Clear(Gdiplus::Color(0, 0, 0, 0));
        g.TranslateTransform(side * .5f, side * .5f);
        g.ScaleTransform(side / 24.f, side / 24.f);
        DrawRunIcon(g);
    }
    HICON icon{};
    return image.GetHICON(&icon) == Gdiplus::Ok ? icon : nullptr;
}

// The Run AppUserModelID has an explicit shell32 icon which overrides
// WM_SETICON on the taskbar. Give that window its own on-disk resource.
constexpr PROPERTYKEY kRelaunchIcon = {
    {0x9f4c2855, 0x9f79, 0x4b39, {0xa8, 0xd0, 0xe1, 0xd4, 0x2d, 0xe1, 0xd5, 0xf3}},
    3};
constexpr PROPERTYKEY kWindowAppId = {kRelaunchIcon.fmtid, 5};

std::wstring IconResource() {
    wchar_t folder[MAX_PATH]{};
    if (!Wh_GetModStoragePath(folder, ARRAYSIZE(folder))) {
        return {};
    }
    std::wstring dir = folder;
    if (!CreateDirectoryW(dir.c_str(), nullptr) && GetLastError() != ERROR_ALREADY_EXISTS) {
        return {};
    }
    std::wstring file = dir + L"\\FluentRun-v1.ico";
    constexpr int side = 64, pixels = 4 * side * side, mask = side * side / 8;
    constexpr DWORD bytes = 22 + sizeof(BITMAPINFOHEADER) + pixels + mask;
    WIN32_FILE_ATTRIBUTE_DATA attr{};
    if (GetFileAttributesExW(file.c_str(), GetFileExInfoStandard, &attr)) {
        return attr.nFileSizeLow == bytes ? file + L",0" : L"";
    }
    std::vector<BYTE> data(bytes);
    auto put = [&](size_t offset, auto value) {
        memcpy(data.data() + offset, &value, sizeof(value));
    };
    put(2, WORD(1));
    put(4, WORD(1));
    data[6] = side;
    data[7] = side;
    put(10, WORD(1));
    put(12, WORD(32));
    put(14, DWORD(bytes - 22));
    put(18, DWORD(22));
    BITMAPINFOHEADER header{sizeof(BITMAPINFOHEADER), side, side * 2, 1, 32, BI_RGB, pixels};
    put(22, header);
    Gdiplus::Bitmap image(side, side, PixelFormat32bppARGB);
    {
        Gdiplus::Graphics g(&image);
        g.Clear(Gdiplus::Color(0, 0, 0, 0));
        g.TranslateTransform(side * .5f, side * .5f);
        g.ScaleTransform(side / 24.f, side / 24.f);
        DrawRunIcon(g);
    }
    Gdiplus::BitmapData bits{};
    Gdiplus::Rect rc(0, 0, side, side);
    if (image.LockBits(&rc, Gdiplus::ImageLockModeRead, PixelFormat32bppARGB, &bits) !=
        Gdiplus::Ok) {
        return {};
    }
    auto dib = data.data() + 22 + sizeof(header);
    for (int y = 0; y < side; y++) {
        auto row = (BYTE*)bits.Scan0 + (side - 1 - y) * bits.Stride;
        memcpy(dib + y * side * 4, row, side * 4);
        for (int x = 0; x < side; x++) {
            if (!row[x * 4 + 3]) {
                dib[pixels + y * side / 8 + x / 8] |= 0x80 >> (x % 8);
            }
        }
    }
    image.UnlockBits(&bits);
    HANDLE f = CreateFileW(file.c_str(), GENERIC_WRITE, 0, nullptr, CREATE_NEW,
                           FILE_ATTRIBUTE_NORMAL, nullptr);
    if (f == INVALID_HANDLE_VALUE) {
        return {};
    }
    DWORD written = 0;
    bool ok = WriteFile(f, data.data(), bytes, &written, nullptr) && written == bytes;
    CloseHandle(f);
    if (!ok) {
        DeleteFileW(file.c_str());
        return {};
    }
    return file + L",0";
}

void SetTaskbarResource(Skin& s, bool restore) {
    if (restore && !s.resourceSet) {
        return;
    }
    IPropertyStore* store = nullptr;
    if (FAILED(SHGetPropertyStoreForWindow(s.dlg, IID_PPV_ARGS(&store)))) {
        return;
    }
    if (restore) {
        store->SetValue(kRelaunchIcon, s.oldResource);
        if (s.appIdSet) {
            store->SetValue(kWindowAppId, s.oldAppId);
        }
        s.appIdSet = false;
        s.resourceSet = false;
    } else if (SUCCEEDED(store->GetValue(kRelaunchIcon, &s.oldResource))) {
        auto path = IconResource();
        if (!path.empty()) {
            PROPVARIANT value{};
            value.vt = VT_LPWSTR;
            value.pwszVal = path.data();
            s.resourceSet = SUCCEEDED(store->SetValue(kRelaunchIcon, value));
            // The stock Run group retains its shell icon even after the
            // resource changes. Set a window-only ID last, after its icon.
            if (s.resourceSet && SUCCEEDED(store->GetValue(kWindowAppId, &s.oldAppId)) &&
                s.oldAppId.vt == VT_LPWSTR && s.oldAppId.pwszVal &&
                !wcscmp(s.oldAppId.pwszVal, L"Microsoft.Windows.Shell.RunDialog")) {
                wchar_t id[] = L"Windhawk.SpotlightRun.Dialog";
                value.pwszVal = id;
                s.appIdSet = SUCCEEDED(store->SetValue(kWindowAppId, value));
            }
        }
    }
    store->Release();
}

void SetRunIcons(Skin& s) {
    SetTaskbarResource(s, false);
    UINT dpi = GetDpiForWindow(s.dlg);
    s.largeIcon = MakeRunIcon(std::max(32, GetSystemMetricsForDpi(SM_CXICON, dpi)));
    s.smallIcon = MakeRunIcon(std::max(16, GetSystemMetricsForDpi(SM_CXSMICON, dpi)));
    if (s.largeIcon) {
        s.previousLarge =
            (HICON)SendMessageW(s.dlg, WM_SETICON, ICON_BIG, (LPARAM)s.largeIcon);
    }
    if (s.smallIcon) {
        s.previousSmall =
            (HICON)SendMessageW(s.dlg, WM_SETICON, ICON_SMALL, (LPARAM)s.smallIcon);
    }
}

void RestoreRunIcons(Skin& s) {
    SetTaskbarResource(s, true);
    if (s.smallIcon && (HICON)SendMessageW(s.dlg, WM_GETICON, ICON_SMALL, 0) == s.smallIcon) {
        SendMessageW(s.dlg, WM_SETICON, ICON_SMALL, (LPARAM)s.previousSmall);
    }
    if (s.largeIcon && (HICON)SendMessageW(s.dlg, WM_GETICON, ICON_BIG, 0) == s.largeIcon) {
        SendMessageW(s.dlg, WM_SETICON, ICON_BIG, (LPARAM)s.previousLarge);
    }
}

void Draw(Skin& s, HWND w, HDC dc) {
    using namespace Gdiplus;
    RECT rc{};
    GetClientRect(w, &rc);
    FillRect(dc, &rc, s.bg);
    const auto& c = s.colors;
    float z = s.dpi / 96.f;
    float width = rc.right / z, height = rc.bottom / z;
    Graphics g(dc);
    g.SetSmoothingMode(SmoothingModeAntiAlias);
    g.SetPixelOffsetMode(PixelOffsetModeHalf);
    g.ScaleTransform(z, z);
    if (w == s.dlg) {
        const float inset = 0.5f / z;
        RoundBox(g, inset, inset, width - 2 * inset, height - 2 * inset, 8.f, c.base, c.edge,
                 1.f / z);
        g.TranslateTransform(25.f, height / 2);
        DrawRunIcon(g);
        g.ResetTransform();
        Pen line(ColorOf(c.keyEdge), 1.f);
        float x = rc.right - float(s.px(115)) + .5f;
        g.DrawLine(&line, x, float(s.px(19)), x, rc.bottom - float(s.px(19)));
        return;
    }
    if (w == s.combo) {
        COMBOBOXINFO info{sizeof(info)};
        if (!GetComboBoxInfo(w, &info)) {
            return;
        }
        float x = (info.rcButton.left + info.rcButton.right) * .5f / z;
        float y = height * .5f;
        Pen arrow(ColorOf(c.muted), 1.5f);
        arrow.SetLineCap(LineCapRound, LineCapRound, DashCapRound);
        arrow.SetLineJoin(LineJoinRound);
        PointF points[] = {{x - 3.5f, y - 1.6f}, {x, y + 1.9f}, {x + 3.5f, y - 1.6f}};
        g.DrawLines(&arrow, points, 3);
        return;
    }

    bool enabled = IsWindowEnabled(w);
    bool focus = GetFocus() == w;
    bool pressed = (SendMessageW(w, BM_GETSTATE, 0, 0) & BST_PUSHED) != 0;
    bool ok = w == s.buttons[2];
    g.TranslateTransform(width / 2, height / 2);
    g.ScaleTransform(.8f, .8f);
    if (ok || focus || pressed) {
        COLORREF fill = pressed ? c.down : ok ? c.key : c.base;
        RoundBox(g, ok ? -18.f : -16.f, -15.f, ok ? 36.f : 32.f, 30.f, 7.5f, fill,
                 focus ? c.focus : c.keyEdge,
                 focus ? 1.6f
                 : ok  ? 1.f / z
                       : 0.f);
    }
    if (pressed) {
        g.TranslateTransform(0.f, 1.f);
    }
    Pen pen(ColorOf(enabled ? (ok ? c.ink : c.icon) : c.edge), 1.7f);
    pen.SetLineCap(LineCapRound, LineCapRound, DashCapRound);
    pen.SetLineJoin(LineJoinRound);
    if (w == s.buttons[0]) {
        GraphicsPath p;
        p.AddLine(-8.5f, 4.7f, -8.5f, -5.f);
        p.AddArc(-8.5f, -7.f, 4.f, 4.f, 180.f, 90.f);
        p.AddLine(-6.5f, -7.f, -2.8f, -7.f);
        p.AddLine(-2.8f, -7.f, -.2f, -4.5f);
        p.AddLine(-.2f, -4.5f, 6.5f, -4.5f);
        p.AddArc(4.5f, -4.5f, 4.f, 4.f, 270.f, 90.f);
        p.AddLine(8.5f, -2.5f, 8.5f, 4.7f);
        p.AddArc(4.5f, 2.7f, 4.f, 4.f, 0.f, 90.f);
        p.AddLine(6.5f, 6.7f, -6.5f, 6.7f);
        p.AddArc(-8.5f, 2.7f, 4.f, 4.f, 90.f, 90.f);
        p.CloseFigure();
        g.DrawPath(&pen, &p);
    } else if (w == s.buttons[1]) {
        g.DrawLine(&pen, -5.2f, -5.2f, 5.2f, 5.2f);
        g.DrawLine(&pen, 5.2f, -5.2f, -5.2f, 5.2f);
    } else {
        GraphicsPath p;
        p.AddLine(7.f, -5.7f, 7.f, -.6f);
        p.AddArc(2.f, -3.1f, 5.f, 5.f, 0.f, 90.f);
        p.AddLine(4.5f, 1.9f, -7.f, 1.9f);
        g.DrawPath(&pen, &p);
        PointF arrow[] = {{-2.8f, -2.3f}, {-7.f, 1.9f}, {-2.8f, 6.1f}};
        g.DrawLines(&pen, arrow, 3);
    }
}

LRESULT Paint(Skin& s, HWND w, WPARAM suppliedDC) {
    PAINTSTRUCT ps{};
    HDC dc = suppliedDC ? (HDC)suppliedDC : BeginPaint(w, &ps);
    if (dc) {
        Draw(s, w, dc);
    }
    if (!suppliedDC) {
        EndPaint(w, &ps);
    }
    return 0;
}

LRESULT Colors(Skin& s, WPARAM wp) {
    SetTextColor((HDC)wp, s.colors.ink);
    SetBkColor((HDC)wp, s.colors.base);
    SetBkMode((HDC)wp, OPAQUE);
    return (LRESULT)s.bg;
}

// Draw the existing ComboLBox. The list and the selection always belong to
// the shell. Read only the visible rows while painting, with no history cache.
void DrawHistory(Skin& s, HWND w, HDC dc) {
    using namespace Gdiplus;
    RECT rc{};
    GetClientRect(w, &rc);
    int width = rc.right, height = rc.bottom;
    if (width <= 0 || height <= 0) {
        return;
    }
    HDC mem = CreateCompatibleDC(dc);
    HBITMAP buffer = CreateCompatibleBitmap(dc, width, height);
    if (!mem || !buffer) {
        if (mem) {
            DeleteDC(mem);
        }
        if (buffer) {
            DeleteObject(buffer);
        }
        return;
    }
    auto oldBitmap = SelectObject(mem, buffer);
    if (!s.listFont) {
        s.listFont =
            CreateFontW(-s.px(15), 0, 0, 0, FW_NORMAL, FALSE, FALSE, FALSE, DEFAULT_CHARSET,
                        OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS, CLEARTYPE_QUALITY,
                        DEFAULT_PITCH | FF_SWISS, L"Segoe UI Variable Text");
    }
    auto oldFont = SelectObject(mem, s.listFont ? s.listFont : s.font);
    FillRect(mem, &rc, s.bg);
    SetBkMode(mem, TRANSPARENT);
    int first = (int)SendMessageW(w, LB_GETTOPINDEX, 0, 0);
    int count = (int)SendMessageW(w, LB_GETCOUNT, 0, 0);
    int current = w == s.hints ? s.picked : (int)SendMessageW(w, LB_GETCURSEL, 0, 0);
    float z = s.dpi / 96.f;
    for (int i = std::max(0, first); i < count; ++i) {
        RECT row{};
        if (SendMessageW(w, LB_GETITEMRECT, i, (LPARAM)&row) == LB_ERR || row.top >= height) {
            break;
        }
        if (row.bottom <= 0) {
            continue;
        }
        bool selected = i == current;
        {
            Graphics g(mem);
            g.SetSmoothingMode(SmoothingModeAntiAlias);
            g.SetPixelOffsetMode(PixelOffsetModeHalf);
            g.ScaleTransform(z, z);
            float center = (row.top + row.bottom) * .5f / z;
            if (selected) {
                COLORREF accent = s.options.dark ? RGB(32, 105, 207) : RGB(12, 101, 209);
                RoundBox(g, 0.f, row.top / z + .5f, width / z,
                         (row.bottom - row.top) / z - 1.f, 6.f, accent, accent, 0.f);
            }
            // Rotating arrow and clock hands distinguish recent commands.
            Pen stroke(ColorOf(selected ? RGB(238, 246, 255) : s.colors.muted), 1.35f);
            stroke.SetLineCap(LineCapRound, LineCapRound, DashCapRound);
            stroke.SetLineJoin(LineJoinRound);
            g.TranslateTransform(19.f, center);
            g.DrawArc(&stroke, -6.1f, -6.1f, 12.2f, 12.2f, 197.f, 310.f);
            PointF tail[] = {{-6.3f, -5.f}, {-6.f, -1.3f}, {-2.6f, -2.f}};
            PointF hands[] = {{0.f, -3.3f}, {0.f, .2f}, {2.5f, 1.8f}};
            g.DrawLines(&stroke, tail, 3);
            g.DrawLines(&stroke, hands, 3);
            if (selected) {
                g.TranslateTransform(width / z - 37.f, 0.f);
                PointF line[] = {{5.f, -4.f}, {5.f, 1.f}, {-5.f, 1.f}};
                PointF head[] = {{-2.f, -2.f}, {-5.f, 1.f}, {-2.f, 4.f}};
                g.DrawLines(&stroke, line, 3);
                g.DrawLines(&stroke, head, 3);
            }
        }
        int length = (int)SendMessageW(w, LB_GETTEXTLEN, i, 0);
        if (length <= 0 || length > 65535) {
            continue;
        }
        wchar_t localText[512];
        auto text = length < 512 ? localText : new (std::nothrow) wchar_t[length + 1];
        if (!text) {
            continue;
        }
        LRESULT n = SendMessageW(w, LB_GETTEXT, i, (LPARAM)text);
        if (n > 0) {
            row.left = s.px(36);
            row.right = width - s.px(selected ? 35 : 12);
            SetTextColor(mem, selected ? RGB(255, 255, 255) : s.colors.ink);
            DrawTextW(mem, text, (int)n, &row,
                      DT_SINGLELINE | DT_VCENTER | DT_NOPREFIX | DT_END_ELLIPSIS);
        }
        if (text != localText) {
            delete[] text;
        }
    }
    BitBlt(dc, 0, 0, width, height, mem, 0, 0, SRCCOPY);
    SelectObject(mem, oldFont);
    SelectObject(mem, oldBitmap);
    DeleteObject(buffer);
    DeleteDC(mem);
}

void HistoryFrame(Skin& s, HWND w, HDC target = nullptr) {
    using namespace Gdiplus;
    RECT box{}, client{};
    GetWindowRect(w, &box);
    GetClientRect(w, &client);
    MapWindowPoints(w, nullptr, (POINT*)&client, 2);
    OffsetRect(&client, -box.left, -box.top);
    int width = box.right - box.left, height = box.bottom - box.top;
    if (width <= 0 || height <= 0) {
        return;
    }
    HDC dc = target ? target : GetWindowDC(w);
    if (!dc) {
        return;
    }
    int saved = SaveDC(dc);
    ExcludeClipRect(dc, client.left, client.top, client.right, client.bottom);
    RECT area{0, 0, width, height};
    FillRect(dc, &area, s.bg);
    {
        Graphics g(dc);
        g.SetSmoothingMode(SmoothingModeAntiAlias);
        g.SetPixelOffsetMode(PixelOffsetModeHalf);
        RoundBox(g, .5f, .5f, width - 1.f, height - 1.f, (float)s.px(8), s.colors.base,
                 s.colors.edge, 1.f);
        SCROLLINFO si{sizeof(si), SIF_ALL};
        bool haveScroll = GetScrollInfo(w, SB_VERT, &si);
        if (w == s.hints && s.history) {
            si.nMin = 0;
            si.nMax = (int)SendMessageW(w, LB_GETCOUNT, 0, 0) - 1;
            si.nPage = s.rows;
            si.nPos = (int)SendMessageW(w, LB_GETTOPINDEX, 0, 0);
            haveScroll = true;
        }
        if (haveScroll && si.nPage && UINT(si.nMax - si.nMin + 1) > si.nPage) {
            float track = height - 2.f * s.px(7);
            float total = float(si.nMax - si.nMin + 1);
            float thumb = std::max(float(s.px(14)), track * si.nPage / total);
            float y = s.px(7) + (track - thumb) * (si.nPos - si.nMin) / (total - si.nPage);
            float thickness = float(s.px(4));
            RoundBox(g, width - float(s.px(9)), y, thickness, thumb, thickness / 2,
                     s.colors.muted, s.colors.muted, 0.f);
        }
    }
    if (saved) {
        RestoreDC(dc, saved);
    }
    if (!target) {
        ReleaseDC(w, dc);
    }
}

constexpr UINT_PTR kSuggestTimer = 0x53505250;

LRESULT CALLBACK HistoryProc(HWND, UINT, WPARAM, LPARAM, UINT_PTR, DWORD_PTR);

bool ApplyTransparency(HWND target, int percent) {
    if (!percent) {
        return false;
    }
    LONG_PTR ex = GetWindowLongPtrW(target, GWL_EXSTYLE);
    if (ex & WS_EX_LAYERED) {
        return false;
    }
    SetWindowLongPtrW(target, GWL_EXSTYLE, ex | WS_EX_LAYERED);
    if (SetLayeredWindowAttributes(target, 0, (BYTE)MulDiv(255, 100 - percent, 100),
                                   LWA_ALPHA)) {
        return true;
    }
    SetWindowLongPtrW(target, GWL_EXSTYLE, ex);
    return false;
}

// Most Run sessions never show a menu. Allocate its HWND on first use.
bool EnsureMenu(Skin& s) {
    if (s.hints) {
        return true;
    }
    HWND menu =
        CreateWindowExW(WS_EX_TOOLWINDOW | WS_EX_NOACTIVATE, L"ListBox", L"Spotlight Run",
                        WS_POPUP | LBS_NOINTEGRALHEIGHT | LBS_HASSTRINGS, 0, 0, 0, 0, s.dlg,
                        nullptr, GetModuleHandleW(nullptr), nullptr);
    if (!menu) {
        return false;
    }
    if (!SetWindowSubclass(menu, HistoryProc, kSubclass, (DWORD_PTR)&s)) {
        DestroyWindow(menu);
        return false;
    }
    s.hints = menu;
    DWORD corners = 2, border = 0xfffffffe;
    DwmSetWindowAttribute(menu, kCorners, &corners, sizeof(corners));
    DwmSetWindowAttribute(menu, kBorder, &border, sizeof(border));
    ApplyTransparency(menu, s.options.transparency);
    return true;
}

void HideHints(Skin& s) {
    KillTimer(s.dlg, kSuggestTimer);
    if (s.hints && IsWindowVisible(s.hints)) {
        ShowWindow(s.hints, SW_HIDE);
    }
    s.picked = -1;
    s.history = false;
    s.wheel = 0;
}

// Do not capture the mouse above the popup. Native combo tracking in this
// gap can repeatedly scroll upward, even while the cursor is stationary.
void ToggleHistory(Skin& s) {
    bool open = s.history && IsWindowVisible(s.hints);
    HideHints(s);
    if (open) {
        return;
    }
    if (!EnsureMenu(s)) {
        SendMessageW(s.combo, CB_SHOWDROPDOWN, TRUE, 0);
        return;
    }
    SetFocus(s.edit);
    int count = (int)SendMessageW(s.combo, CB_GETCOUNT, 0, 0);
    if (count <= 0) {
        return;
    }
    std::vector<wchar_t> text;
    SendMessageW(s.hints, LB_RESETCONTENT, 0, 0);
    SendMessageW(s.hints, LB_SETITEMHEIGHT, 0, s.px(32));
    for (int i = 0; i < count; ++i) {
        auto n = SendMessageW(s.combo, CB_GETLBTEXTLEN, i, 0);
        if (n < 0 || n > 65535) {
            return;
        }
        text.resize(n + 1);
        if (SendMessageW(s.combo, CB_GETLBTEXT, i, (LPARAM)text.data()) == CB_ERR) {
            return;
        }
        if (SendMessageW(s.hints, LB_ADDSTRING, 0, (LPARAM)text.data()) != i) {
            return;
        }
    }
    s.history = true;
    SetWindowPos(s.hints, HWND_TOP, 0, 0, 1, 1,
                 SWP_NOACTIVATE | SWP_SHOWWINDOW | SWP_FRAMECHANGED);
    SendMessageW(s.hints, LB_SETTOPINDEX, 0, 0);
    InvalidateRect(s.hints, nullptr, FALSE);
}

void ScrollHints(Skin& s, WPARAM wp) {
    s.wheel += GET_WHEEL_DELTA_WPARAM(wp);
    int steps = s.wheel / WHEEL_DELTA;
    s.wheel %= WHEEL_DELTA;
    if (!steps) {
        return;
    }
    int top = (int)SendMessageW(s.hints, LB_GETTOPINDEX, 0, 0);
    int count = (int)SendMessageW(s.hints, LB_GETCOUNT, 0, 0);
    int next = std::clamp(top - steps * 3, 0, std::max(0, count - s.rows));
    if (next != top) {
        SendMessageW(s.hints, LB_SETTOPINDEX, next, 0);
        InvalidateRect(s.hints, nullptr, FALSE);
    }
}

void AcceptHint(Skin& s, int index, bool close) {
    if (!s.hints || index < 0 || index >= SendMessageW(s.hints, LB_GETCOUNT, 0, 0)) {
        return;
    }
    if (s.history) {
        s.inserting = true;
        s.picked = index;
        int top = (int)SendMessageW(s.hints, LB_GETTOPINDEX, 0, 0);
        if (index < top || index >= top + s.rows) {
            SendMessageW(s.hints, LB_SETTOPINDEX, index < top ? index : index - s.rows + 1,
                         0);
        }
        SendMessageW(s.combo, CB_SETCURSEL, index, 0);
        SendMessageW(s.dlg, WM_COMMAND, MAKEWPARAM(kCombo, CBN_SELCHANGE), (LPARAM)s.combo);
        SendMessageW(s.edit, EM_SETSEL, 0, -1);
        s.inserting = false;
        InvalidateRect(s.hints, nullptr, FALSE);
        if (close) {
            HideHints(s);
        }
        return;
    }
    wchar_t text[512]{};
    int n = (int)SendMessageW(s.hints, LB_GETTEXTLEN, index, 0);
    if (n <= 0 || n >= 512) {
        return;
    }
    if (SendMessageW(s.hints, LB_GETTEXT, index, (LPARAM)text) == LB_ERR) {
        return;
    }
    s.inserting = true;
    s.picked = index;
    InvalidateRect(s.hints, nullptr, FALSE);
    SendMessageW(s.edit, EM_SETSEL, 0, -1);
    SendMessageW(s.edit, EM_REPLACESEL, TRUE, (LPARAM)text);
    s.inserting = false;
    if (close) {
        HideHints(s);
    }
}

// Prefix, substring, then small edits (including adjacent transpositions).
// Bound both dimensions so the shell's UI thread never scans long arguments.
int Rank(std::wstring_view query, std::wstring_view name, bool exactOnly = false) {
    if (name.starts_with(query)) {
        return 0;
    }
    auto at = name.find(query);
    if (at != std::wstring::npos && query.size() >= 2) {
        return 10 + int(std::min<size_t>(at, 40));
    }
    int n = (int)query.size();
    if (exactOnly || n < 3 || n > 64) {
        return 999;
    }
    int m = std::min(n + 2, (int)name.size());
    int threshold = n >= 6 ? 2 : 1;
    if (m < n - threshold) {
        return 999;
    }
    // Three rows retain the adjacent transposition case. Costs fit in a byte.
    unsigned char d[3][67];
    for (int j = 0; j <= m; ++j) {
        d[0][j] = j;
    }
    for (int i = 1; i <= n; ++i) {
        auto row = d[i % 3], prev = d[(i + 2) % 3], older = d[(i + 1) % 3];
        row[0] = i;
        int low = i;
        for (int j = 1; j <= m; ++j) {
            int value = std::min(
                {prev[j] + 1, row[j - 1] + 1, prev[j - 1] + (query[i - 1] != name[j - 1])});
            if (i > 1 && j > 1 && query[i - 1] == name[j - 2] &&
                query[i - 2] == name[j - 1]) {
                value = std::min(value, older[j - 2] + 1);
            }
            row[j] = (unsigned char)value;
            low = std::min(low, value);
        }
        if (low > threshold) {
            return 999;
        }
    }
    int best = 999;
    for (int j = std::max(2, n - 2); j <= m; ++j) {
        if (d[n % 3][j] <= (n >= 6 ? 2 : 1)) {
            best = std::min(best, 100 + 10 * d[n % 3][j] + abs(n - j));
        }
    }
    return best;
}

void UpdateHints(Skin& s) {
    KillTimer(s.dlg, kSuggestTimer);
    if (s.history || !s.options.suggestions || !s.ready || s.layingOut) {
        return;
    }
    if (s.composing || GetFocus() != s.edit || !IsWindowVisible(s.dlg) ||
        SendMessageW(s.combo, CB_GETDROPPEDSTATE, 0, 0)) {
        HideHints(s);
        return;
    }
    wchar_t q[66]{};
    int n = GetWindowTextW(s.edit, q, ARRAYSIZE(q));
    if (!n || n > 64 || wcspbrk(q, L"\\/:\"% \t")) {
        HideHints(s);
        return;
    }
    CharLowerBuffW(q, n);
    std::wstring_view query(q, n);
    // Keep at most five results, preserving MRU order for equal scores.
    struct Match {
        int score;
        std::wstring text, key;
    };
    Match matches[5];
    int rows = 0, limit = std::min(5, s.rows);
    auto add = [&](PCWSTR text, std::wstring_view key) {
        if (key == query || key.empty()) {
            return;
        }
        int score = Rank(query, key, s.options.exactOnly);
        if (score >= 999 || (rows == limit && score >= matches[limit - 1].score)) {
            return;
        }
        int pos = 0;
        for (int i = 0; i < rows; ++i) {
            if (matches[i].key == key) {
                return;
            }
            if (matches[i].score <= score) {
                pos++;
            }
        }
        if (rows < limit) {
            rows++;
        }
        for (int i = rows - 1; i > pos; --i) {
            matches[i] = std::move(matches[i - 1]);
        }
        matches[pos] = {score, text, std::wstring(key)};
    };
    if (!s.commandsReady) {
        // Only command names, only for this dialog. Never cache paths or arguments.
        s.commands.clear();
        int count = (int)SendMessageW(s.combo, CB_GETCOUNT, 0, 0);
        for (int i = 0; i < std::min(count, 64); ++i) {
            wchar_t value[512];
            auto len = SendMessageW(s.combo, CB_GETLBTEXTLEN, i, 0);
            if (len > 0 && len < 512 &&
                SendMessageW(s.combo, CB_GETLBTEXT, i, (LPARAM)value) != CB_ERR) {
                if (wcspbrk(value, L"\\/:\"% \t\r\n")) {
                    continue;
                }
                wchar_t key[512];
                wmemcpy(key, value, len);
                CharLowerBuffW(key, (DWORD)len);
                std::wstring_view normalized(key, len);
                if (normalized.ends_with(L".exe")) {
                    normalized.remove_suffix(4);
                }
                s.commands.push_back({value, std::wstring(normalized)});
            }
        }
        s.commandsReady = true;
    }
    for (const auto& entry : s.commands) {
        add(entry.text.c_str(), entry.key);
        if (rows == limit && matches[rows - 1].score == 0) {
            break;
        }
    }
    for (auto cmd : {L"notepad",      L"calc",         L"cmd",          L"control",
                     L"explorer",     L"taskmgr",      L"powershell",   L"regedit",
                     L"services.msc", L"devmgmt.msc",  L"appwiz.cpl",   L"msconfig",
                     L"msinfo32",     L"mspaint",      L"mstsc",        L"msiexec",
                     L"mmc",          L"magnify",      L"winver",       L"resmon",
                     L"perfmon",      L"eventvwr.msc", L"diskmgmt.msc", L"compmgmt.msc",
                     L"snippingtool", L"cleanmgr",     L"dxdiag",       L"charmap",
                     L"ncpa.cpl",     L"sysdm.cpl",    L"inetcpl.cpl",  L"timedate.cpl",
                     L"osk",          L"colorcpl",     L"taskschd.msc", L"optionalfeatures",
                     L"certmgr.msc",  L"fonts",        L"mmsys.cpl"}) {
        if (rows == limit && matches[rows - 1].score == 0) {
            break;
        }
        add(cmd, cmd);
    }
    if (!rows || !EnsureMenu(s)) {
        HideHints(s);
        return;
    }
    bool visible = IsWindowVisible(s.hints);
    int prior = visible ? (int)SendMessageW(s.hints, LB_GETCOUNT, 0, 0) : -1;
    bool same = prior == rows;
    for (int i = 0; same && i < rows; i++) {
        wchar_t value[512];
        auto len = SendMessageW(s.hints, LB_GETTEXTLEN, i, 0);
        same = len > 0 && len < 512 &&
               SendMessageW(s.hints, LB_GETTEXT, i, (LPARAM)value) != LB_ERR &&
               matches[i].text == value;
    }
    if (same && s.picked < 0) {
        return;
    }
    s.picked = -1;
    if (!same) {
        SendMessageW(s.hints, LB_RESETCONTENT, 0, 0);
        if (!visible) {
            SendMessageW(s.hints, LB_SETITEMHEIGHT, 0, s.px(32));
        }
        for (int i = 0; i < rows; ++i) {
            SendMessageW(s.hints, LB_ADDSTRING, 0, (LPARAM)matches[i].text.c_str());
        }
    }
    if (prior != rows) {
        SetWindowPos(s.hints, HWND_TOP, 0, 0, 1, 1,
                     SWP_NOACTIVATE | SWP_SHOWWINDOW | SWP_FRAMECHANGED);
    }
    InvalidateRect(s.hints, nullptr, FALSE);
}

LRESULT CALLBACK
HistoryProc(HWND w, UINT msg, WPARAM wp, LPARAM lp, UINT_PTR id, DWORD_PTR data) {
    auto& s = *reinterpret_cast<Skin*>(data);
    if (msg == WM_NCDESTROY) {
        if (w == s.hints) {
            s.hints = nullptr;
        }
        KillTimer(w, kSubclass);
        RemoveWindowSubclass(w, HistoryProc, id);
        return DefSubclassProc(w, msg, wp, lp);
    }
    if (!s.ready) {
        return DefSubclassProc(w, msg, wp, lp);
    }
    if (w == s.hints) {
        if (msg == WM_MOUSEACTIVATE) {
            return MA_NOACTIVATE;
        }
        if (msg == WM_MOUSEWHEEL) {
            ScrollHints(s, wp);
            return 0;
        }
        if (msg == WM_LBUTTONDOWN) {
            auto item = SendMessageW(w, LB_ITEMFROMPOINT, 0, lp);
            if (!HIWORD(item)) {
                AcceptHint(s, LOWORD(item), true);
            }
            return 0;
        }
        if (msg == WM_LBUTTONUP || msg == WM_LBUTTONDBLCLK) {
            return 0;
        }
    }
    switch (msg) {
        case WM_WINDOWPOSCHANGING: {
            LRESULT res = DefSubclassProc(w, msg, wp, lp);
            auto p = reinterpret_cast<WINDOWPOS*>(lp);
            RECT bar{};
            if (!(p->flags & SWP_HIDEWINDOW) && GetWindowRect(s.dlg, &bar)) {
                int count = (int)SendMessageW(w, LB_GETCOUNT, 0, 0);
                int item = (int)SendMessageW(w, LB_GETITEMHEIGHT, 0, 0);
                if (item <= 0) {
                    item = s.px(32);
                }
                int h = item * std::clamp(count, 1, s.rows) + 2 * s.px(6);
                if (!(p->flags & SWP_NOSIZE)) {
                    p->cx = bar.right - bar.left;
                    p->cy = h;
                }
                if (!(p->flags & SWP_NOMOVE)) {
                    p->x = bar.left;
                    p->y = bar.bottom + s.px(5);
                    MONITORINFO mi{sizeof(mi)};
                    if (GetMonitorInfoW(MonitorFromWindow(s.dlg, MONITOR_DEFAULTTONEAREST),
                                        &mi) &&
                        p->y + h > mi.rcWork.bottom &&
                        bar.top - h - s.px(5) >= mi.rcWork.top) {
                        p->y = bar.top - h - s.px(5);
                    }
                }
            }
            return res;
        }
        case WM_NCCALCSIZE: {
            auto r = (RECT*)lp;
            InflateRect(r, -s.px(6), -s.px(6));
            if ((GetWindowLongPtrW(w, GWL_STYLE) & WS_VSCROLL) ||
                (w == s.hints && s.history)) {
                r->right -= s.px(8);
            }
            return 0;
        }
        case WM_NCPAINT:
            HistoryFrame(s, w);
            return 0;
        case WM_WINDOWPOSCHANGED: {
            auto p = reinterpret_cast<WINDOWPOS*>(lp);
            if (w == s.list && (p->flags & SWP_SHOWWINDOW)) {
                SetTimer(w, kSubclass, 40, nullptr);
            }
            break;
        }
        case WM_SHOWWINDOW:
            if (wp && w == s.list) {
                SetTimer(w, kSubclass, 40, nullptr);
            } else {
                KillTimer(w, kSubclass);
            }
            break;
        case WM_MOUSEMOVE:
        case WM_MOUSELEAVE:
        case WM_MOUSEHOVER:
        case WM_NCMOUSEMOVE:
        case WM_NCMOUSELEAVE:
            // Pointer motion alone never selects or repaints a row.
            if (!(GetKeyState(VK_LBUTTON) & 0x8000) || w == s.hints) {
                return 0;
            }
            break;
        case WM_NCLBUTTONUP:
            PostMessageW(w, WM_NCPAINT, 1, 0);
            break;
        case WM_ERASEBKGND:
            return 1;
        case WM_PAINT: {
            PAINTSTRUCT ps{};
            HDC dc = BeginPaint(w, &ps);
            if (dc) {
                DrawHistory(s, w, dc);
            }
            EndPaint(w, &ps);
            HistoryFrame(s, w);
            return 0;
        }
        case WM_PRINTCLIENT:
            if (wp) {
                DrawHistory(s, w, (HDC)wp);
            }
            return 0;
        case WM_PRINT:
            if (wp) {
                HDC dc = (HDC)wp;
                int saved = SaveDC(dc);
                if (lp & PRF_NONCLIENT) {
                    HistoryFrame(s, w, dc);
                }
                OffsetViewportOrgEx(dc, s.px(6), s.px(6), nullptr);
                if (lp & PRF_CLIENT) {
                    DrawHistory(s, w, dc);
                }
                if (saved) {
                    RestoreDC(dc, saved);
                }
            }
            return 0;
        case WM_TIMER:
            if (wp == kSubclass) {
                KillTimer(w, kSubclass);
                if (IsWindowVisible(w)) {
                    HistoryFrame(s, w);
                }
                return 0;
            }
            [[fallthrough]];
        case WM_VSCROLL:
        case WM_MOUSEWHEEL:
        case WM_KEYDOWN:
        case WM_LBUTTONDOWN:
        case LB_SETTOPINDEX:
        case LB_SETCURSEL:
        case LB_SETCARETINDEX:
            InvalidateRect(w, nullptr, FALSE);
            break;
    }
    return DefSubclassProc(w, msg, wp, lp);
}

// The classic edit interprets Ctrl+Backspace as a literal U+007F.
// Replace a native selection so undo, change notifications and the caret work.
void DeletePreviousWord(HWND edit) {
    DWORD start = 0, end = 0;
    SendMessageW(edit, EM_GETSEL, (WPARAM)&start, (LPARAM)&end);
    if (start == end) {
        int length = GetWindowTextLengthW(edit);
        if (!start || length <= 0 || start > DWORD(length)) {
            return;
        }
        std::vector<wchar_t> text(length + 1);
        if (GetWindowTextW(edit, text.data(), length + 1) < int(start)) {
            return;
        }
        auto separator = [](wchar_t c) { return wcschr(L"\\/:.,;\"'()[]{}=", c) != nullptr; };
        while (start && iswspace(text[start - 1])) {
            --start;
        }
        if (start) {
            bool punctuation = separator(text[start - 1]);
            while (start && !iswspace(text[start - 1]) &&
                   separator(text[start - 1]) == punctuation) {
                --start;
            }
        }
        SendMessageW(edit, EM_SETSEL, start, end);
    }
    SendMessageW(edit, EM_REPLACESEL, TRUE, (LPARAM)L"");
}

// The stock cue uses a fixed gray that's difficult to read on graphite.
// Only paint the empty field. Caret, IME, selection and typed text stay native.
LRESULT CALLBACK
EditProc(HWND w, UINT msg, WPARAM wp, LPARAM lp, UINT_PTR id, DWORD_PTR data) {
    auto& s = *reinterpret_cast<Skin*>(data);
    if (msg == WM_CHAR && !s.composing &&
        (wp == 0x7f || (wp == VK_BACK && (GetKeyState(VK_CONTROL) & 0x8000)))) {
        DeletePreviousWord(w);
        return 0;
    }
    if (msg == WM_KILLFOCUS || msg == WM_IME_STARTCOMPOSITION) {
        HideHints(s);
    }
    if (((msg == WM_KEYDOWN && wp == VK_F4) ||
         (msg == WM_SYSKEYDOWN && (wp == VK_DOWN || wp == VK_UP)))) {
        if (!(lp & (1L << 30))) {
            ToggleHistory(s);
        }
        return 0;
    }
    if ((msg == WM_MOUSEWHEEL || msg == WM_LBUTTONDOWN || msg == WM_GETDLGCODE ||
         msg == WM_KEYDOWN) &&
        s.hints && IsWindowVisible(s.hints)) {
        if (msg == WM_MOUSEWHEEL) {
            ScrollHints(s, wp);
            return 0;
        }
        if (msg == WM_LBUTTONDOWN) {
            HideHints(s);
        }
        if (msg == WM_GETDLGCODE && wp == VK_ESCAPE && s.history) {
            return DLGC_WANTMESSAGE;
        }
        if (msg == WM_KEYDOWN && wp == VK_ESCAPE && s.history) {
            HideHints(s);
            return 0;
        }
    }
    if (msg == WM_KEYDOWN && (wp == VK_DOWN || wp == VK_UP) && s.hints &&
        IsWindowVisible(s.hints) && !(GetKeyState(VK_CONTROL) & 0x8000) &&
        !(GetKeyState(VK_SHIFT) & 0x8000)) {
        int count = (int)SendMessageW(s.hints, LB_GETCOUNT, 0, 0);
        if (count > 0) {
            int next = wp == VK_DOWN ? (s.picked + 1) % count
                                     : (s.picked <= 0 ? count - 1 : s.picked - 1);
            AcceptHint(s, next, false);
            return 0;
        }
    }
    if (msg == WM_NCDESTROY) {
        RemoveWindowSubclass(w, EditProc, id);
    } else if (msg == WM_SETFOCUS || msg == WM_KILLFOCUS || msg == WM_SETTEXT) {
        InvalidateRect(w, nullptr, FALSE);
    } else if (msg == WM_IME_STARTCOMPOSITION || msg == WM_IME_ENDCOMPOSITION) {
        s.composing = (msg == WM_IME_STARTCOMPOSITION);
        InvalidateRect(w, nullptr, TRUE);
    } else if ((msg == WM_PAINT || (msg == WM_PRINTCLIENT && wp)) && s.ready && s.font &&
               !s.composing && !GetWindowTextLengthW(w)) {
        PAINTSTRUCT ps{};
        HDC dc = msg == WM_PAINT ? BeginPaint(w, &ps) : (HDC)wp;
        if (dc) {
            int saved = SaveDC(dc);
            RECT rc{};
            GetClientRect(w, &rc);
            FillRect(dc, &rc, s.bg);
            SendMessageW(w, EM_GETRECT, 0, (LPARAM)&rc);
            SelectObject(dc, s.font);
            SetBkMode(dc, TRANSPARENT);
            SetTextColor(dc, s.colors.muted);
            DrawTextW(dc, s.options.cue, -1, &rc,
                      DT_SINGLELINE | DT_NOPREFIX | DT_VCENTER | DT_END_ELLIPSIS);
            if (saved) {
                RestoreDC(dc, saved);
            }
        }
        if (msg == WM_PAINT) {
            EndPaint(w, &ps);
        }
        return 0;
    }
    return DefSubclassProc(w, msg, wp, lp);
}

LRESULT CALLBACK
ControlProc(HWND w, UINT msg, WPARAM wp, LPARAM lp, UINT_PTR id, DWORD_PTR data) {
    auto& s = *reinterpret_cast<Skin*>(data);
    if (w == s.combo) {
        if (msg == CB_RESETCONTENT || msg == CB_DELETESTRING || msg == CB_ADDSTRING ||
            msg == CB_INSERTSTRING) {
            s.commandsReady = false;
            s.commands.clear();
        }
        if (msg == WM_LBUTTONDOWN) {
            ToggleHistory(s);
            return 0;
        }
        if (msg == WM_LBUTTONUP || msg == WM_LBUTTONDBLCLK) {
            return 0;
        }
        if (msg == WM_MOUSEWHEEL && s.hints && IsWindowVisible(s.hints)) {
            ScrollHints(s, wp);
            return 0;
        }
    }
    switch (msg) {
        case WM_NCDESTROY:
            RemoveWindowSubclass(w, ControlProc, id);
            break;
        case WM_PAINT:
            return Paint(s, w, 0);
        case WM_PRINTCLIENT:
            if (wp) {
                return Paint(s, w, wp);
            }
            break;
        case WM_ERASEBKGND:
            return 1;
        case WM_NCPAINT:
            return 0;
        case WM_CTLCOLOREDIT:
        case WM_CTLCOLORLISTBOX:
            return Colors(s, wp);
        case WM_COMMAND:
            if ((HWND)lp == s.edit && HIWORD(wp) == EN_CHANGE) {
                InvalidateRect(s.edit, nullptr, FALSE);
            }
            break;
        case WM_MOUSEMOVE:
        case WM_MOUSEHOVER:
        case WM_MOUSELEAVE:
            if (GetCapture() != w) {
                return 0;
            }
            break;
        case WM_ENABLE:
        case BM_SETSTATE:
        case BM_SETSTYLE:
        case WM_SETFOCUS:
        case WM_KILLFOCUS:
        case WM_CAPTURECHANGED:
        case WM_LBUTTONUP:
        case WM_LBUTTONDOWN:
            InvalidateRect(w, nullptr, FALSE);
            break;
    }
    return DefSubclassProc(w, msg, wp, lp);
}

HMONITOR TargetMonitor(const Skin& s) {
    POINT pt{};
    if (s.options.monitor == Options::Primary) {
        return MonitorFromPoint(pt, MONITOR_DEFAULTTOPRIMARY);
    }
    if (s.options.monitor == Options::Cursor && GetCursorPos(&pt)) {
        return MonitorFromPoint(pt, MONITOR_DEFAULTTONEAREST);
    }
    return MonitorFromWindow(s.dlg, MONITOR_DEFAULTTONEAREST);
}

bool Layout(Skin& s, HMONITOR monitor, const RECT* suggested = nullptr) {
    if (s.layingOut) {
        return true;
    }
    HideHints(s);
    MONITORINFO mi{sizeof(mi)};
    if (!GetMonitorInfoW(monitor, &mi)) {
        return false;
    }
    s.layingOut = true;
    // Keep the native sizing and DPI transition in sync when changing monitors.
    const RECT& r = mi.rcMonitor;
    int mw = r.right - r.left, mh = r.bottom - r.top;
    for (int pass = 0; pass < 2; ++pass) {
        int monitorDpi = GetDpiForWindow(s.dlg);
        s.dpi = MulDiv(monitorDpi ? monitorDpi : 96, s.options.scale, 100);
        int w = std::min(s.px(s.options.width), mw - s.px(32)), h = s.px(56);
        // Preserve the drag position when crossing a DPI boundary.
        int x = suggested ? suggested->left : r.left + (mw - w) / 2;
        int y = suggested ? suggested->top : r.top + (mh - h) / 2;
        if (w < s.px(300) ||
            !SetWindowPos(s.dlg, nullptr, x, y, w, h,
                          kLayoutFlags | SWP_FRAMECHANGED)) {
            s.layingOut = false;
            return false;
        }
        if (int(GetDpiForWindow(s.dlg)) == monitorDpi) {
            break;
        }
    }
    RECT client{};
    GetClientRect(s.dlg, &client);
    int w = client.right, h = client.bottom;
    auto font =
        CreateFontW(-s.px(20), 0, 0, 0, FW_NORMAL, FALSE, FALSE, FALSE, DEFAULT_CHARSET,
                    OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS, CLEARTYPE_QUALITY,
                    DEFAULT_PITCH | FF_SWISS, L"Segoe UI Variable Display");
    if (!font) {
        s.layingOut = false;
        return false;
    }
    // Move the three original labels outside the client area. Their text and
    // dialog mnemonics remain intact, as do the native tab stops and control IDs.
    for (int i = 0; i < 3; ++i) {
        SetWindowPos(s.children[i].window, nullptr, -2, -2, 1, 1, kLayoutFlags);
    }
    DWORD lo{}, hi{};
    SendMessageW(s.edit, EM_GETSEL, (WPARAM)&lo, (LPARAM)&hi);
    SendMessageW(s.combo, WM_SETFONT, (WPARAM)font, FALSE);
    if (s.font) {
        DeleteObject(s.font);
    }
    s.font = font;
    if (s.listFont) {
        DeleteObject(s.listFont);
        s.listFont = nullptr;
    }
    int x = s.px(42), right = w - s.px(125);
    // The total height of a combo includes its drop-down list.
    int dropHeight = std::min(s.px(262), (mh - h) / 2);
    s.rows = std::clamp(dropHeight / s.px(32) - 1, 3, 7);
    SendMessageW(s.combo, CB_SETMINVISIBLE, s.rows, 0);
    SendMessageW(s.combo, CB_SETITEMHEIGHT, 0, s.px(32));
    SetWindowPos(s.combo, nullptr, x, 0, right - x, dropHeight, kLayoutFlags);
    RECT cb{};
    GetWindowRect(s.combo, &cb);
    SetWindowPos(s.combo, nullptr, x, (h - (cb.bottom - cb.top)) / 2, 0, 0,
                 kLayoutFlags | SWP_NOSIZE);
    SendMessageW(s.edit, EM_SETSEL, lo, hi);
    for (int i = 0; i < 3; ++i) {
        int left = w - s.px(107 - 32 * i);
        SetWindowPos(s.buttons[i], nullptr, left, (h - s.px(32)) / 2, s.px(32), s.px(32),
                     kLayoutFlags);
    }
    s.layingOut = false;
    RedrawWindow(s.dlg, nullptr, nullptr, RDW_INVALIDATE | RDW_ALLCHILDREN | RDW_FRAME);
    return true;
}

LRESULT CALLBACK DialogProc(HWND, UINT, WPARAM, LPARAM, UINT_PTR, DWORD_PTR);

void Detach(Skin* s, bool restore) {
    HWND w = s->dlg;
    RemovePropW(w, kProperty);
    RemoveWindowSubclass(w, DialogProc, kSubclass);
    if (restore) {
        RestoreRunIcons(*s);
        KillTimer(w, kSuggestTimer);
        if (s->hints) {
            DestroyWindow(s->hints);
        }
        KillTimer(s->list, kSubclass);
        RemoveWindowSubclass(s->list, HistoryProc, kSubclass);
        RemoveWindowSubclass(s->edit, EditProc, kSubclass);
        RemoveWindowSubclass(s->combo, ControlProc, kSubclass);
        for (auto button : s->buttons) {
            RemoveWindowSubclass(button, ControlProc, kSubclass);
        }
        if (s->ready) {
            if (s->layerAdded) {
                SetWindowLongPtrW(w, GWL_EXSTYLE,
                                  GetWindowLongPtrW(w, GWL_EXSTYLE) & ~WS_EX_LAYERED);
            }
            DwmSetWindowAttribute(s->list, kCorners, &s->oldListCorners, sizeof(DWORD));
            DwmSetWindowAttribute(s->list, kBorder, &s->oldListBorder, sizeof(DWORD));
            if (s->oldItemHeight > 0) {
                SendMessageW(s->combo, CB_SETITEMHEIGHT, 0, s->oldItemHeight);
            }
            if (s->oldRows > 0) {
                SendMessageW(s->combo, CB_SETMINVISIBLE, s->oldRows, 0);
            }
            SendMessageW(s->combo, WM_SETFONT, (WPARAM)s->oldFont, FALSE);
            SetWindowLongPtrW(w, GWL_STYLE,
                              s->style | (GetWindowLongPtrW(w, GWL_STYLE) & WS_VISIBLE));
            DwmSetWindowAttribute(w, kDarkMode, &s->oldDark, sizeof(DWORD));
            DwmSetWindowAttribute(w, kCorners, &s->oldCorners, sizeof(DWORD));
            DwmSetWindowAttribute(w, kBorder, &s->oldBorder, sizeof(DWORD));
            auto& b = s->original;
            SetWindowPos(w, nullptr, b.left, b.top, b.right - b.left, b.bottom - b.top,
                         kLayoutFlags | SWP_FRAMECHANGED);
            for (const Child& child : s->children) {
                auto& box = child.bounds;
                SetWindowPos(child.window, nullptr, box.left, box.top, box.right - box.left,
                             box.bottom - box.top, kLayoutFlags);
            }
            RedrawWindow(w, nullptr, nullptr,
                         RDW_INVALIDATE | RDW_ERASE | RDW_FRAME | RDW_ALLCHILDREN);
        }
    }
    delete s;
}

LRESULT CALLBACK
DialogProc(HWND w, UINT msg, WPARAM wp, LPARAM lp, UINT_PTR, DWORD_PTR data) {
    auto& s = *reinterpret_cast<Skin*>(data);
    if (msg == g_restore) {
        Detach(&s, true);
        return 0;
    }
    if (msg == WM_NCDESTROY) {
        Detach(&s, false);
        return DefSubclassProc(w, msg, wp, lp);
    }
    if (s.ready) {
        switch (msg) {
            case WM_DESTROY:
                RestoreRunIcons(s);
                break;
            case WM_TIMER:
                if (wp == kSuggestTimer) {
                    UpdateHints(s);
                    return 0;
                }
                break;
            case WM_ACTIVATE:
                if (LOWORD(wp) == WA_INACTIVE) {
                    HideHints(s);
                }
                break;
            case WM_ENTERSIZEMOVE:
                HideHints(s);
                break;
            case WM_NCCALCSIZE:
                return 0;
            case WM_NCHITTEST:
                return HTCLIENT;
            case WM_NCACTIVATE:
                return TRUE;
            case 0x00AE:  // WM_NCUAHDRAWCAPTION
            case 0x00AF:  // WM_NCUAHDRAWFRAME
            case WM_NCPAINT:
                return 0;
            case WM_ERASEBKGND:
                return 1;
            case WM_PAINT:
                return Paint(s, w, 0);
            case WM_PRINTCLIENT:
                if (wp) {
                    return Paint(s, w, wp);
                }
                break;
            case WM_CTLCOLORLISTBOX:
            case WM_CTLCOLOREDIT:
                return Colors(s, wp);
            case WM_COMMAND:
                if ((HWND)lp == s.combo && !s.inserting && s.ready && !s.layingOut) {
                    if (HIWORD(wp) == CBN_EDITCHANGE) {
                        if (!s.options.suggestions && !s.history) {
                            break;
                        }
                        int length = GetWindowTextLengthW(s.edit);
                        if (s.history || length == 0 || length > 64) {
                            HideHints(s);
                        }
                        if (s.options.suggestions && length > 0 && length <= 64) {
                            if (s.hints && IsWindowVisible(s.hints)) {
                                UpdateHints(s);
                            } else {
                                SetTimer(w, kSuggestTimer, 75, nullptr);
                            }
                        }
                    } else if (HIWORD(wp) == CBN_DROPDOWN || HIWORD(wp) == CBN_SELCHANGE) {
                        HideHints(s);
                    }
                }
                if ((HWND)lp == s.combo &&
                    (HIWORD(wp) == CBN_SELCHANGE || HIWORD(wp) == CBN_DROPDOWN)) {
                    InvalidateRect(s.list, nullptr, FALSE);
                    if (HIWORD(wp) == CBN_DROPDOWN) {
                        SetTimer(s.list, kSubclass, 40, nullptr);
                    }
                }
                break;
            case WM_LBUTTONDOWN:
                ReleaseCapture();
                return SendMessageW(w, WM_NCLBUTTONDOWN, HTCAPTION, GetMessagePos());
            case WM_DPICHANGED:
                if (!s.layingOut && lp) {
                    auto r = (RECT*)lp;
                    Layout(s, MonitorFromRect(r, MONITOR_DEFAULTTONEAREST), r);
                }
                return 0;
            case WM_DISPLAYCHANGE: {
                RECT current{};
                MONITORINFO mi{sizeof(mi)};
                auto monitor = MonitorFromWindow(w, MONITOR_DEFAULTTONULL);
                if (monitor && GetWindowRect(w, &current) && GetMonitorInfoW(monitor, &mi) &&
                    current.left >= mi.rcMonitor.left && current.top >= mi.rcMonitor.top &&
                    current.right <= mi.rcMonitor.right && current.bottom <= mi.rcMonitor.bottom) {
                    Layout(s, monitor, &current);
                } else {
                    Layout(s, monitor ? monitor : TargetMonitor(s));
                }
                return 0;
            }
        }
    }
    return DefSubclassProc(w, msg, wp, lp);
}

bool Attach(HWND dlg, const Options& options) {
    COMBOBOXINFO info{sizeof(info)};
    HWND combo = GetDlgItem(dlg, kCombo);
    if (!GetComboBoxInfo(combo, &info) || !ClassIs(info.hwndItem, L"Edit") ||
        !ClassIs(info.hwndList, L"ComboLBox")) {
        return false;
    }
    Skin* s = new (std::nothrow) Skin;
    if (!s) {
        return false;
    }
    s->dlg = dlg;
    s->combo = combo;
    s->edit = info.hwndItem;
    s->list = info.hwndList;
    s->options = options;
    if (!*s->options.cue) {
        GetWindowTextW(dlg, s->options.cue, ARRAYSIZE(s->options.cue));
    }
    s->colors = options.dark ? darkColors : lightColors;
    s->buttons[0] = GetDlgItem(dlg, kBrowse);
    s->buttons[1] = GetDlgItem(dlg, IDCANCEL);
    s->buttons[2] = GetDlgItem(dlg, IDOK);
    s->style = GetWindowLongPtrW(dlg, GWL_STYLE);
    GetWindowRect(dlg, &s->original);
    s->oldFont = (HFONT)SendMessageW(combo, WM_GETFONT, 0, 0);
    s->oldRows = (int)SendMessageW(combo, CB_GETMINVISIBLE, 0, 0);
    s->oldItemHeight = (int)SendMessageW(combo, CB_GETITEMHEIGHT, 0, 0);
    for (size_t i = 0; i < ARRAYSIZE(kControls); ++i) {
        auto& ch = s->children[i];
        ch.window = GetDlgItem(dlg, kControls[i]);
        if (ch.window != combo ||
            !SendMessageW(combo, CB_GETDROPPEDCONTROLRECT, 0, (LPARAM)&ch.bounds)) {
            GetWindowRect(ch.window, &ch.bounds);
        }
        MapWindowPoints(nullptr, dlg, (POINT*)&ch.bounds, 2);
    }
    Gdiplus::GdiplusStartupInput input;
    s->bg = CreateSolidBrush(s->colors.base);
    if (!s->bg || Gdiplus::GdiplusStartup(&s->token, &input, nullptr) != Gdiplus::Ok ||
        !SetPropW(dlg, kProperty, (HANDLE)1)) {
        delete s;
        return false;
    }
    if (!SetWindowSubclass(dlg, DialogProc, kSubclass, (DWORD_PTR)s) ||
        !SetWindowSubclass(combo, ControlProc, kSubclass, (DWORD_PTR)s) ||
        !SetWindowSubclass(s->list, HistoryProc, kSubclass, (DWORD_PTR)s) ||
        !SetWindowSubclass(s->edit, EditProc, kSubclass, (DWORD_PTR)s)) {
        Detach(s, true);
        return false;
    }
    for (HWND button : s->buttons) {
        if (!SetWindowSubclass(button, ControlProc, kSubclass, (DWORD_PTR)s)) {
            Detach(s, true);
            return false;
        }
    }
    DwmGetWindowAttribute(dlg, kDarkMode, &s->oldDark, sizeof(DWORD));
    DwmGetWindowAttribute(dlg, kCorners, &s->oldCorners, sizeof(DWORD));
    DwmGetWindowAttribute(dlg, kBorder, &s->oldBorder, sizeof(DWORD));
    DwmGetWindowAttribute(s->list, kCorners, &s->oldListCorners, sizeof(DWORD));
    DwmGetWindowAttribute(s->list, kBorder, &s->oldListBorder, sizeof(DWORD));
    s->ready = true;
    // Retain the shell frame for its DWM shadow, system menu and accessibility.
    // WM_NCCALCSIZE assigns the entire frame to the custom client area.
    SetWindowLongPtrW(dlg, GWL_STYLE, s->style | WS_CLIPCHILDREN);
    DWORD dark = options.dark, corners = 2, border = 0xfffffffe;
    DwmSetWindowAttribute(dlg, kDarkMode, &dark, sizeof(dark));
    DwmSetWindowAttribute(dlg, kCorners, &corners, sizeof(corners));
    DwmSetWindowAttribute(dlg, kBorder, &border, sizeof(border));
    DwmSetWindowAttribute(s->list, kCorners, &corners, sizeof(corners));
    DwmSetWindowAttribute(s->list, kBorder, &border, sizeof(border));
    if (!Layout(*s, TargetMonitor(*s))) {
        Detach(s, true);
        return false;
    }
    s->layerAdded = ApplyTransparency(dlg, options.transparency);
    if (!options.nativeIcon) {
        SetRunIcons(*s);
    }
    InvalidateRect(s->edit, nullptr, TRUE);
    return true;
}

// The classic dialog is fully initialized here, before the first visible frame.
// Leave command dispatch, its input, the MRU list and autocomplete to shell32.
BOOL WINAPI ShowHook(HWND w, int cmd) {
    if (cmd == SW_HIDE || !w || g_stopping.load(std::memory_order_relaxed)) {
        return g_show(w, cmd);
    }
    DWORD lastError = GetLastError();
    if (GetClassLongPtrW(w, GCW_ATOM) == 32770 &&
        GetWindowThreadProcessId(w, nullptr) == GetCurrentThreadId() &&
        !GetPropW(w, kProperty) && !IsWindowVisible(w) && IsRun(w)) {
        if (Attach(w, ReadOptions())) {
            Wh_Log(L"Spotlight Run attached");
        }
    }
    SetLastError(lastError);
    return g_show(w, cmd);
}

BOOL CALLBACK RestoreIfStyled(HWND w, LPARAM) {
    DWORD pid = 0;
    GetWindowThreadProcessId(w, &pid);
    if (pid == GetCurrentProcessId() && GetPropW(w, kProperty)) {
        SendMessageW(w, g_restore, 0, 0);
    }
    return TRUE;
}
}  // namespace

BOOL Wh_ModInit() {
    g_restore = RegisterWindowMessageW(L"Windhawk.SpotlightRun.Restore.1");
    return g_restore && WindhawkUtils::SetFunctionHook(ShowWindow, ShowHook, &g_show);
}

void Wh_ModBeforeUninit() {
    g_stopping.store(true);
    EnumWindows(RestoreIfStyled, 0);
}

void Wh_ModUninit() {
    EnumWindows(RestoreIfStyled, 0);
}

void Wh_ModSettingsChanged() {
    // Each new dialog reads its own settings on the UI thread.
}

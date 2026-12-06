// ==WindhawkMod==
// @id              barra-grafica-ram
// @name            Barra gráfica RAM
// @description     Widget de RAM que vive SOLO en el escritorio, con el estilo de la gráfica de Memoria del Administrador de tareas: gráfica oscura con rejilla, línea azul clara y área rellena, 60 segundos de historial. Mantiene el fondo transparente y los bordes suaves difuminados que se funden con el fondo de pantalla, y el color azul claro semitransparente. Muestra GB usados / totales y % en tiempo real. Arrastrar está bloqueado: pulsa Ctrl+Alt+Shift+R para moverlo.
// @version         0.2.2
// @author          miguuel-webb
// @github         https://github.com/miguuel-webb
// @include         explorer.exe
// @architecture    x86-64
// @compilerOptions -lole32 -ld2d1 -ldwrite -lgdi32 -luser32
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Barra gráfica RAM

Una barra de uso de RAM que vive SOLO en el escritorio, como el reloj y el
reproductor de música. NO es un aviso de la bandeja ni está siempre
encima: está justo encima de los iconos del escritorio y debajo de todas
las ventanas normales.

## Qué muestra
- La gráfica de Memoria del Administrador de tareas: rejilla, línea azul
  clara y área rellena, con los últimos 60 segundos de uso de RAM, en
  tiempo real
- "Memoria", GB totales y tipo arriba, y GB usados, como en el
  Administrador de tareas
- Fondo casi transparente, con bordes suaves difuminados que se funden
  con el fondo de pantalla, y el color azul claro semitransparente

## Moverlo (bloqueado por defecto, como el reloj)
Normalmente NO puedes arrastrarlo: al hacer clic no pasa nada. Para
moverlo, pulsa Ctrl+Alt+Shift+R (o el atajo de los ajustes). Aparece un
borde brillante: arrástralo por cualquier parte vacía, luego pulsa
Ctrl+Alt+Shift+R otra vez (o Enter) para guardar y bloquearlo. Posición
por defecto: abajo a la derecha, justo encima de la barra de tareas.
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- width: 380
  $name: Ancho del widget
- height: 220
  $name: Alto del widget
- bgOpacity: 50
  $name: Opacidad del fondo (%)
  $description: 0-100. El fondo se mantiene casi transparente, como antes; bájalo más si quieres ver el fondo de pantalla aún más claro.
- barColor: "8FD0FF"
  $name: Color de la barra (hex RRGGBB)
  $description: Azul claro por defecto, como la línea de la gráfica del Administrador de tareas.
- font: "Segoe UI"
  $name: Fuente
  $description: Estilo de letra del título y los números. Elige uno de la lista.
  $options:
  - "Segoe UI": Segoe UI
  - "Segoe UI Variable Display": Segoe UI Variable Display
  - Arial: Arial
  - Calibri: Calibri
  - Verdana: Verdana
  - "Trebuchet MS": Trebuchet MS
  - Georgia: Georgia
  - Bahnschrift: Bahnschrift
  - Candara: Candara
  - "Cascadia Mono": Cascadia Mono
- memoryType: "DDR4"
  $name: Tipo de memoria
  $description: Se muestra arriba a la derecha junto al total, como "16,0 GB DDR4". Cámbialo si la tuya es DDR5.
- refreshMs: 1000
  $name: Actualización (ms)
  $description: Cada cuánto lee el uso de RAM.
- editHotkey: "Ctrl+Alt+Shift+R"
  $name: Atajo para mover
  $description: Púlsalo para desbloquear el arrastre, púlsalo otra vez para guardar y bloquear. Modificadores Ctrl, Alt, Shift, Win más una tecla (A-Z, 0-9, F1-F24).
*/
// ==/WindhawkModSettings==

#define NOMINMAX
#include <windows.h>
#include <d2d1.h>
#include <d2d1helper.h>
#include <dwrite.h>
#include <algorithm>
#include <cmath>
#include <atomic>
#include <mutex>
#include <string>
#include <vector>

struct RamState {
    double totalGB = 0;
    double usedGB = 0;
    double percent = 0;
};
static RamState g_ram;
static std::vector<double> g_history; // últimas 60 muestras, 1 por segundo
static std::mutex g_ramMutex;
static std::atomic<bool> g_stop{false};
static bool g_editing = false;
static double g_dispPct = 0;

static DWORD WINAPI RamThread(LPVOID) {
    while (!g_stop) {
        MEMORYSTATUSEX ms = {};
        ms.dwLength = sizeof(ms);
        if (GlobalMemoryStatusEx(&ms)) {
            RamState st;
            st.totalGB = ms.ullTotalPhys / 1073741824.0;
            st.usedGB = (ms.ullTotalPhys - ms.ullAvailPhys) / 1073741824.0;
            st.percent = ms.dwMemoryLoad;
            std::lock_guard<std::mutex> lock(g_ramMutex);
            g_ram = st;
            g_history.push_back(st.percent);
            if (g_history.size() > 60) g_history.erase(g_history.begin());
        }
        for (int i = 0; i < 20 && !g_stop; i++) Sleep(50);
    }
    return 0;
}

struct Settings {
    int width = 380;
    int height = 220;
    int bgOpacity = 50;
    int refreshMs = 1000;
    unsigned int barColor = 0x8FD0FF;
    std::wstring font = L"Segoe UI";
    std::wstring memoryType = L"DDR4";
    std::wstring hotkey = L"Ctrl+Alt+Shift+R";
};
static Settings g_set;

static unsigned int HexColor(PCWSTR s, unsigned int fallback) {
    if (!s) return fallback;
    unsigned int v = 0;
    for (const wchar_t* p = s; *p; p++) {
        wchar_t c = *p;
        unsigned int d = 0;
        if (c >= L'0' && c <= L'9') d = c - L'0';
        else if (c >= L'a' && c <= L'f') d = c - L'a' + 10;
        else if (c >= L'A' && c <= L'F') d = c - L'A' + 10;
        else continue;
        v = v * 16 + d;
    }
    return v;
}
static void LoadSettings() {
    g_set.width = std::clamp((int)Wh_GetIntSetting(L"width"), 260, 900);
    g_set.height = std::clamp((int)Wh_GetIntSetting(L"height"), 150, 400);
    g_set.bgOpacity = std::clamp((int)Wh_GetIntSetting(L"bgOpacity"), 0, 100);
    g_set.refreshMs = std::clamp((int)Wh_GetIntSetting(L"refreshMs"), 250, 5000);
    PCWSTR b = Wh_GetStringSetting(L"barColor");
    g_set.barColor = HexColor(b, 0x8FD0FF);
    if (b) Wh_FreeStringSetting(b);
    PCWSTR fn = Wh_GetStringSetting(L"font");
    g_set.font = (fn && *fn) ? fn : L"Segoe UI";
    if (fn) Wh_FreeStringSetting(fn);
    PCWSTR mt = Wh_GetStringSetting(L"memoryType");
    g_set.memoryType = (mt && *mt) ? mt : L"DDR4";
    if (mt) Wh_FreeStringSetting(mt);
    PCWSTR h = Wh_GetStringSetting(L"editHotkey");
    g_set.hotkey = (h && *h) ? h : L"Ctrl+Alt+Shift+R";
    if (h) Wh_FreeStringSetting(h);
}
static bool ParseHotkey(const std::wstring& s, UINT* mods, UINT* vk) {
    *mods = MOD_NOREPEAT;
    *vk = 0;
    size_t i = 0;
    while (i <= s.size()) {
        size_t j = s.find(L'+', i);
        if (j == std::wstring::npos) j = s.size();
        std::wstring tok = s.substr(i, j - i);
        i = j + 1;
        std::wstring t;
        for (wchar_t c : tok) { if (c == L' ') continue; if (c >= L'a' && c <= L'z') c = c - L'a' + L'A'; t += c; }
        if (t.empty()) continue;
        if (t == L"CTRL" || t == L"CONTROL") *mods |= MOD_CONTROL;
        else if (t == L"ALT") *mods |= MOD_ALT;
        else if (t == L"SHIFT") *mods |= MOD_SHIFT;
        else if (t == L"WIN") *mods |= MOD_WIN;
        else if (t.size() == 1 && ((t[0] >= L'A' && t[0] <= L'Z') || (t[0] >= L'0' && t[0] <= L'9'))) *vk = t[0];
        else if (t[0] == L'F' && t.size() >= 2) { int n = (int)wcstol(t.c_str() + 1, nullptr, 10); if (n >= 1 && n <= 24) *vk = VK_F1 + (n - 1); }
    }
    return *vk != 0;
}

static int g_posX = -1, g_posY = -1;
static void LoadPos() {
    wchar_t buf[64] = {};
    if (Wh_GetStringValue(L"ram.pos", buf, 64) != 0) {
        int x = -1, y = -1;
        if (swscanf_s(buf, L"%d,%d", &x, &y) == 2) { g_posX = x; g_posY = y; }
    }
    RECT wa = {};
    SystemParametersInfoW(SPI_GETWORKAREA, 0, &wa, 0);
    if (g_posX < 0 || g_posY < 0) {
        g_posX = wa.right - g_set.width - 20;
        g_posY = wa.bottom - g_set.height - 20;
    }
    if (g_posY + g_set.height > wa.bottom - 20) g_posY = wa.bottom - g_set.height - 20;
    if (g_posY < wa.top) g_posY = wa.top;
    if (g_posX + g_set.width > wa.right - 20) g_posX = wa.right - g_set.width - 20;
    if (g_posX < wa.left) g_posX = wa.left;
}
static void SavePos() {
    wchar_t buf[64];
    wsprintfW(buf, L"%d,%d", g_posX, g_posY);
    Wh_SetStringValue(L"ram.pos", buf);
}

static ID2D1Factory* g_d2d = nullptr;
static IDWriteFactory* g_dw = nullptr;
static ID2D1DCRenderTarget* g_rt = nullptr;
static IDWriteTextFormat* g_fmtTitle = nullptr;
static IDWriteTextFormat* g_fmtSmall = nullptr;
static std::wstring g_fmtFontName;

template <typename T> static void SafeRelease(T*& p) { if (p) { p->Release(); p = nullptr; } }
static bool EnsureGraphics() {
    if (!g_d2d) D2D1CreateFactory(D2D1_FACTORY_TYPE_SINGLE_THREADED, &g_d2d);
    if (!g_dw) DWriteCreateFactory(DWRITE_FACTORY_TYPE_SHARED, __uuidof(IDWriteFactory), (IUnknown**)&g_dw);
    if (!g_d2d || !g_dw) return false;
    if (g_fmtTitle && g_fmtFontName != g_set.font) {
        SafeRelease(g_fmtTitle);
        SafeRelease(g_fmtSmall);
    }
    auto makeFmt = [&](float size, bool bold, IDWriteTextFormat** out) {
        if (*out) return;
        g_dw->CreateTextFormat(g_set.font.c_str(), nullptr,
            bold ? DWRITE_FONT_WEIGHT_SEMI_BOLD : DWRITE_FONT_WEIGHT_NORMAL,
            DWRITE_FONT_STYLE_NORMAL, DWRITE_FONT_STRETCH_NORMAL, size, L"en-us", out);
        if (*out) {
            (*out)->SetTextAlignment(DWRITE_TEXT_ALIGNMENT_LEADING);
            (*out)->SetParagraphAlignment(DWRITE_PARAGRAPH_ALIGNMENT_NEAR);
            (*out)->SetWordWrapping(DWRITE_WORD_WRAPPING_NO_WRAP);
        }
    };
    makeFmt(14, true, &g_fmtTitle);
    makeFmt(11, false, &g_fmtSmall);
    g_fmtFontName = g_set.font;
    if (g_rt) return true;
    D2D1_RENDER_TARGET_PROPERTIES props = D2D1::RenderTargetProperties(
        D2D1_RENDER_TARGET_TYPE_DEFAULT, D2D1::PixelFormat(DXGI_FORMAT_B8G8R8A8_UNORM, D2D1_ALPHA_MODE_PREMULTIPLIED));
    return SUCCEEDED(g_d2d->CreateDCRenderTarget(&props, &g_rt));
}
struct Frame { HDC dc = nullptr; HBITMAP bmp = nullptr; HGDIOBJ old = nullptr; };
static bool CreateFrame(Frame& f, int w, int h) {
    HDC scr = GetDC(nullptr);
    if (!scr) return false;
    f.dc = CreateCompatibleDC(scr);
    BITMAPINFO bi = {};
    bi.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
    bi.bmiHeader.biWidth = w;
    bi.bmiHeader.biHeight = -h;
    bi.bmiHeader.biPlanes = 1;
    bi.bmiHeader.biBitCount = 32;
    bi.bmiHeader.biCompression = BI_RGB;
    void* bits = nullptr;
    f.bmp = CreateDIBSection(scr, &bi, DIB_RGB_COLORS, &bits, nullptr, 0);
    ReleaseDC(nullptr, scr);
    if (!f.dc || !f.bmp) return false;
    f.old = SelectObject(f.dc, f.bmp);
    return true;
}
static void DestroyFrame(Frame& f) {
    if (f.dc) { SelectObject(f.dc, f.old); DeleteDC(f.dc); }
    if (f.bmp) DeleteObject(f.bmp);
    f.dc = nullptr; f.bmp = nullptr;
}
static ID2D1SolidColorBrush* Brush(float r, float g, float b, float a) {
    ID2D1SolidColorBrush* br = nullptr;
    if (g_rt) g_rt->CreateSolidColorBrush(D2D1::ColorF(r, g, b, a), &br);
    return br;
}
static void Rgb(unsigned int hex, float& r, float& g, float& b) {
    r = ((hex >> 16) & 255) / 255.0f; g = ((hex >> 8) & 255) / 255.0f; b = (hex & 255) / 255.0f;
}
static void DrawText(const wchar_t* text, float x, float y, float w, float h, float size, float a) {
    if (!text || !*text || !g_dw || !g_rt) return;
    IDWriteTextFormat* fmt = (size >= 14) ? g_fmtTitle : g_fmtSmall;
    if (!fmt) return;
    IDWriteTextLayout* lay = nullptr;
    if (SUCCEEDED(g_dw->CreateTextLayout(text, (UINT32)wcslen(text), fmt, w, h, &lay)) && lay) {
        ID2D1SolidColorBrush* sh = Brush(0, 0, 0, a * 0.55f);
        if (sh) g_rt->DrawTextLayout(D2D1::Point2F(x + 1, y + 1), lay, sh, D2D1_DRAW_TEXT_OPTIONS_CLIP);
        SafeRelease(sh);
        ID2D1SolidColorBrush* br = Brush(1, 1, 1, a);
        if (br) g_rt->DrawTextLayout(D2D1::Point2F(x, y), lay, br, D2D1_DRAW_TEXT_OPTIONS_CLIP);
        SafeRelease(br);
        lay->Release();
    }
}

static float MeasureTextW(const std::wstring& text, IDWriteTextFormat* fmt) {
    if (!g_dw || text.empty() || !fmt) return 0.0f;
    IDWriteTextLayout* lay = nullptr;
    float w = 0;
    if (SUCCEEDED(g_dw->CreateTextLayout(text.c_str(), (UINT32)text.size(), fmt, 10000, 30, &lay)) && lay) {
        DWRITE_TEXT_METRICS m = {}; lay->GetMetrics(&m); w = m.width;
        lay->Release();
    }
    return w;
}
static void DrawTextRight(const wchar_t* text, float rightX, float y, float h, float size, float a) {
    if (!text || !*text) return;
    IDWriteTextFormat* fmt = (size >= 14) ? g_fmtTitle : g_fmtSmall;
    float w = MeasureTextW(text, fmt);
    DrawText(text, rightX - w, y, w + 4, h, size, a);
}
static std::wstring FormatGB(double gb) {
    wchar_t b[32];
    swprintf_s(b, L"%.1f GB", gb);
    for (wchar_t* q = b; *q; q++) if (*q == L'.') *q = L',';
    return b;
}

static void Render(HWND hwnd) {
    if (!hwnd || !EnsureGraphics()) return;
    int W = g_set.width, H = g_set.height;
    RamState st;
    std::vector<double> hist;
    { std::lock_guard<std::mutex> lock(g_ramMutex); st = g_ram; hist = g_history; }
    g_dispPct += (st.percent - g_dispPct) * 0.15;
    if (fabs(st.percent - g_dispPct) < 0.1) g_dispPct = st.percent;

    static Frame f; static int fW = 0, fH = 0;
    if (!f.dc || fW != W || fH != H) { DestroyFrame(f); if (!CreateFrame(f, W, H)) return; fW = W; fH = H; }
    RECT rc = {0, 0, W, H};
    if (SUCCEEDED(g_rt->BindDC(f.dc, &rc))) {
        g_rt->BeginDraw();
        g_rt->SetTextAntialiasMode(D2D1_TEXT_ANTIALIAS_MODE_GRAYSCALE);
        D2D1_COLOR_F clear = {0, 0, 0, 0};
        g_rt->Clear(&clear);
        // Fondo transparente, como antes: tres rectángulos redondeados
        // concéntricos, cada uno más tenue al extenderse, para que la tarjeta
        // se funda con el fondo de pantalla en vez de terminar en una línea dura.
        // Sin bordes: el borde es un difuminado, cinco capas suaves que
        // se desvanecen paso a paso, para que la tarjeta translúcida se funda
        // con el fondo de pantalla. La banda clara superior también se quitó,
        // su borde inferior duro parecía un borde.
        float a = g_set.bgOpacity / 100.0f * 0.12f;
        ID2D1SolidColorBrush* h5 = Brush(0.07f, 0.07f, 0.08f, a * 0.06f);
        ID2D1SolidColorBrush* h4 = Brush(0.07f, 0.07f, 0.08f, a * 0.12f);
        ID2D1SolidColorBrush* h3 = Brush(0.07f, 0.07f, 0.08f, a * 0.22f);
        ID2D1SolidColorBrush* h2 = Brush(0.07f, 0.07f, 0.08f, a * 0.35f);
        ID2D1SolidColorBrush* h1 = Brush(0.07f, 0.07f, 0.08f, a * 0.55f);
        ID2D1SolidColorBrush* bg = Brush(0.07f, 0.07f, 0.08f, a);
        D2D1_ROUNDED_RECT r5 = {{-15, -15, (float)W + 15, (float)H + 15}, 35.0f, 35.0f};
        D2D1_ROUNDED_RECT r4 = {{-12, -12, (float)W + 12, (float)H + 12}, 32.0f, 32.0f};
        D2D1_ROUNDED_RECT r3 = {{-9, -9, (float)W + 9, (float)H + 9}, 29.0f, 29.0f};
        D2D1_ROUNDED_RECT r2 = {{-6, -6, (float)W + 6, (float)H + 6}, 26.0f, 26.0f};
        D2D1_ROUNDED_RECT r1 = {{-3, -3, (float)W + 3, (float)H + 3}, 23.0f, 23.0f};
        D2D1_ROUNDED_RECT card = {{0, 0, (float)W, (float)H}, 20.0f, 20.0f};
        if (h5) g_rt->FillRoundedRectangle(&r5, h5);
        if (h4) g_rt->FillRoundedRectangle(&r4, h4);
        if (h3) g_rt->FillRoundedRectangle(&r3, h3);
        if (h2) g_rt->FillRoundedRectangle(&r2, h2);
        if (h1) g_rt->FillRoundedRectangle(&r1, h1);
        if (bg) g_rt->FillRoundedRectangle(&card, bg);
        SafeRelease(h5); SafeRelease(h4); SafeRelease(h3); SafeRelease(h2); SafeRelease(h1); SafeRelease(bg);
        if (g_editing) {
            ID2D1SolidColorBrush* eb = Brush(0.30f, 0.76f, 1.0f, 1.0f);
            if (eb) g_rt->DrawRoundedRectangle(&card, eb, 2.0f, nullptr);
            SafeRelease(eb);
        }

        // Encabezado del Administrador de tareas, como en la captura
        DrawText(L"Memoria", 16, 8, 120, 24, 14, 0.98f);
        std::wstring totalStr = FormatGB(st.totalGB);
        if (!g_set.memoryType.empty()) { totalStr += L" "; totalStr += g_set.memoryType; }
        DrawTextRight(totalStr.c_str(), (float)W - 16, 10, 20, 11, 0.90f);
        DrawText(L"Uso de memoria", 16, 32, 140, 18, 11, 0.75f);
        std::wstring usedStr = FormatGB(st.usedGB);
        DrawTextRight(usedStr.c_str(), (float)W - 16, 32, 18, 11, 0.90f);

        // Área de la gráfica, como el Administrador de tareas
        float gx = 16, gy = 54, gw = (float)W - 32, gh = (float)H - 54 - 16; // la gráfica llega ahora hasta abajo, sin barra de composición
        if (gh < 40) gh = 40;
        ID2D1SolidColorBrush* grid = Brush(1, 1, 1, 0.08f);
        if (grid) {
            for (int i = 1; i < 5; i++) {
                float y = gy + gh * i / 5.0f;
                g_rt->DrawLine(D2D1::Point2F(gx, y), D2D1::Point2F(gx + gw, y), grid, 1.0f);
            }
            for (int i = 1; i < 7; i++) {
                float x = gx + gw * i / 7.0f;
                g_rt->DrawLine(D2D1::Point2F(x, gy), D2D1::Point2F(x, gy + gh), grid, 1.0f);
            }
        }
        SafeRelease(grid);

        // Línea azul clara + área rellena, semitransparente, del historial
        if (hist.size() >= 2 && g_d2d) {
            float br, bgc, bb; Rgb(g_set.barColor, br, bgc, bb);
            if (g_dispPct >= 80.0) { br = 1.0f; bgc = 0.30f; bb = 0.30f; } // >=80%: alerta en rojo
            float step = gw / 59.0f;
            float startX = gx + gw - (float)(hist.size() - 1) * step;
            ID2D1PathGeometry* fillGeo = nullptr;
            ID2D1PathGeometry* lineGeo = nullptr;
            if (SUCCEEDED(g_d2d->CreatePathGeometry(&fillGeo)) && fillGeo &&
                SUCCEEDED(g_d2d->CreatePathGeometry(&lineGeo)) && lineGeo) {
                ID2D1GeometrySink* fs = nullptr;
                ID2D1GeometrySink* ls = nullptr;
                if (SUCCEEDED(fillGeo->Open(&fs)) && fs && SUCCEEDED(lineGeo->Open(&ls)) && ls) {
                    auto pt = [&](size_t i) {
                        float x = startX + (float)i * step;
                        float y = gy + gh - (float)(hist[i] / 100.0) * gh;
                        return D2D1::Point2F(x, y);
                    };
                    fs->BeginFigure(D2D1::Point2F(startX, gy + gh), D2D1_FIGURE_BEGIN_FILLED);
                    fs->AddLine(pt(0));
                    ls->BeginFigure(pt(0), D2D1_FIGURE_BEGIN_HOLLOW);
                    for (size_t i = 1; i < hist.size(); i++) {
                        fs->AddLine(pt(i));
                        ls->AddLine(pt(i));
                    }
                    fs->AddLine(D2D1::Point2F(startX + (float)(hist.size() - 1) * step, gy + gh));
                    fs->EndFigure(D2D1_FIGURE_END_CLOSED);
                    ls->EndFigure(D2D1_FIGURE_END_OPEN);
                    fs->Close(); ls->Close();
                }
                ID2D1SolidColorBrush* fill = Brush(br, bgc, bb, 0.35f);
                if (fill) { g_rt->FillGeometry(fillGeo, fill); SafeRelease(fill); }
                ID2D1SolidColorBrush* line = Brush(br, bgc, bb, 0.95f);
                if (line) { g_rt->DrawGeometry(lineGeo, line, 1.5f); SafeRelease(line); }
            }
            if (fillGeo) fillGeo->Release();
            if (lineGeo) lineGeo->Release();
        }


        g_rt->EndDraw();
        BLENDFUNCTION bf = {AC_SRC_OVER, 0, 255, AC_SRC_ALPHA};
        POINT src = {0, 0};
        SIZE sz = {W, H};
        UpdateLayeredWindow(hwnd, nullptr, nullptr, &sz, f.dc, &src, 0, &bf, ULW_ALPHA);
    }
}

static const wchar_t kCtrlClass[] = L"WhRamBar_Ctrl";
static const wchar_t kPlayerClass[] = L"WhRamBar_Player";
static HWND g_ctrl = nullptr, g_player = nullptr;
static HANDLE g_ramThread = nullptr;
static bool g_dragging = false;
#define HOTKEY_EDIT 1
static void RegisterEditHotkey() {
    if (!g_ctrl) return;
    UnregisterHotKey(g_ctrl, HOTKEY_EDIT);
    UINT mods, vk;
    if (ParseHotkey(g_set.hotkey, &mods, &vk)) {
        if (!RegisterHotKey(g_ctrl, HOTKEY_EDIT, mods, vk))
            Wh_Log(L"RegisterHotKey (move mode) failed (%lu)", GetLastError());
    }
}
static POINT g_dragOff = {};
static DWORD g_threadId = 0;

static BOOL CALLBACK EnumFindIconsHolder(HWND top, LPARAM lp) {
    if (FindWindowExW(top, nullptr, L"SHELLDLL_DefView", nullptr)) {
        *reinterpret_cast<HWND*>(lp) = top;
        return FALSE;
    }
    return TRUE;
}
static HWND FindIconsHolder() {
    HWND progman = FindWindowW(L"Progman", nullptr);
    if (!progman) return nullptr;
    if (FindWindowExW(progman, nullptr, L"SHELLDLL_DefView", nullptr)) return progman;
    HWND holder = nullptr;
    EnumWindows(EnumFindIconsHolder, reinterpret_cast<LPARAM>(&holder));
    return holder ? holder : progman;
}
static void PlaceZ() {
    if (!g_player || !IsWindow(g_player)) return;
    HWND holder = FindIconsHolder();
    if (!holder) return;
    for (HWND w = GetWindow(g_player, GW_HWNDNEXT); w; w = GetWindow(w, GW_HWNDNEXT)) {
        if (w == holder) return;
    }
    HWND prev = GetWindow(holder, GW_HWNDPREV);
    if (prev && (GetWindowLongW(prev, GWL_EXSTYLE) & WS_EX_TOPMOST)) prev = nullptr;
    SetWindowPos(g_player, prev ? prev : HWND_TOP, 0, 0, 0, 0, SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE);
}
static bool EnsureAttached() {
    if (g_player && IsWindow(g_player)) return true;
    HWND prog = FindWindowW(L"Progman", nullptr);
    if (!prog) return false;
    g_player = CreateWindowExW(WS_EX_LAYERED | WS_EX_NOACTIVATE | WS_EX_TOOLWINDOW, kPlayerClass,
        L"RamBar", WS_POPUP, g_posX, g_posY, g_set.width, g_set.height,
        nullptr, nullptr, GetModuleHandleW(nullptr), nullptr);
    if (!g_player) return false;
    ShowWindow(g_player, SW_SHOWNOACTIVATE);
    PlaceZ();
    return true;
}
static LRESULT CALLBACK PlayerProc(HWND hwnd, UINT msg, WPARAM wp, LPARAM lp) {
    switch (msg) {
        case WM_MOUSEACTIVATE: return MA_NOACTIVATE;
        case WM_ERASEBKGND: return 1;
        case WM_MOUSEMOVE: {
            if (g_dragging) {
                POINT p; GetCursorPos(&p);
                g_posX = p.x - g_dragOff.x; g_posY = p.y - g_dragOff.y;
                SetWindowPos(hwnd, nullptr, g_posX, g_posY, 0, 0, SWP_NOSIZE | SWP_NOZORDER | SWP_NOACTIVATE);
            }
            return 0;
        }
        case WM_LBUTTONDOWN: {
            if (!g_editing) return 0;
            g_dragging = true;
            g_dragOff = {LOWORD(lp), HIWORD(lp)};
            SetCapture(hwnd);
            return 0;
        }
        case WM_LBUTTONUP:
            if (g_dragging) { g_dragging = false; ReleaseCapture(); SavePos(); }
            return 0;
    }
    return DefWindowProcW(hwnd, msg, wp, lp);
}
static LRESULT CALLBACK CtrlProc(HWND hwnd, UINT msg, WPARAM wp, LPARAM lp) {
    if (msg == WM_HOTKEY && wp == HOTKEY_EDIT) {
        g_editing = !g_editing;
        if (!g_editing) SavePos();
        if (g_player) Render(g_player);
        return 0;
    }
    if (msg == WM_TIMER && wp == 1) {
        if (!g_stop) {
            HWND prog = FindWindowW(L"Progman", nullptr);
            if (prog) {
                DWORD pid = 0; GetWindowThreadProcessId(prog, &pid);
                if (pid != GetCurrentProcessId()) { PostQuitMessage(0); return 0; }
            }
            if (!EnsureAttached()) return 0;
            PlaceZ();
            Render(g_player);
        }
        return 0;
    }
    if (msg == WM_APP + 1) {
        LoadSettings();
        RegisterEditHotkey();
        if (g_player) {
            SetWindowPos(g_player, nullptr, g_posX, g_posY, g_set.width, g_set.height,
                SWP_NOZORDER | SWP_NOACTIVATE);
            Render(g_player);
        }
        return 0;
    }
    return DefWindowProcW(hwnd, msg, wp, lp);
}
static DWORD WINAPI WorkerThread(LPVOID) {
    CoInitializeEx(nullptr, COINIT_APARTMENTTHREADED);
    LoadSettings();
    LoadPos();
    HINSTANCE hi = GetModuleHandleW(nullptr);
    WNDCLASSW wc = {};
    wc.hInstance = hi;
    wc.lpfnWndProc = CtrlProc; wc.lpszClassName = kCtrlClass; RegisterClassW(&wc);
    wc.lpfnWndProc = PlayerProc; wc.lpszClassName = kPlayerClass;
    RegisterClassW(&wc);
    g_ctrl = CreateWindowExW(WS_EX_TOOLWINDOW, kCtrlClass, L"RamBarCtrl", WS_POPUP, 0, 0, 0, 0, nullptr, nullptr, hi, nullptr);
    g_ramThread = CreateThread(nullptr, 0, RamThread, nullptr, 0, nullptr);
    if (g_ctrl) {
        RegisterEditHotkey();
        SetTimer(g_ctrl, 1, 50, nullptr);
        MSG msg;
        while (GetMessageW(&msg, nullptr, 0, 0) > 0) { TranslateMessage(&msg); DispatchMessageW(&msg); }
        KillTimer(g_ctrl, 1);
    }
    if (g_player) DestroyWindow(g_player);
    if (g_ctrl) DestroyWindow(g_ctrl);
    g_player = g_ctrl = nullptr;
    SafeRelease(g_rt);
    SafeRelease(g_d2d);
    SafeRelease(g_dw);
    CoUninitialize();
    return 0;
}

static HANDLE g_thread = nullptr;
BOOL Wh_ModInit() {
    Wh_Log(L"barra grafica RAM init");
    g_stop = false;
    g_thread = CreateThread(nullptr, 0, WorkerThread, nullptr, 0, &g_threadId);
    return g_thread != nullptr;
}
void Wh_ModSettingsChanged() {
    if (g_ctrl && IsWindow(g_ctrl)) PostMessageW(g_ctrl, WM_APP + 1, 0, 0);
}
void Wh_ModUninit() {
    Wh_Log(L"barra grafica RAM uninit");
    g_stop = true;
    if (g_thread) {
        for (int i = 0; i < 50 && WaitForSingleObject(g_thread, 100) == WAIT_TIMEOUT; i++)
            PostThreadMessageW(g_threadId, WM_QUIT, 0, 0);
        CloseHandle(g_thread);
        g_thread = nullptr;
    }
    if (g_ramThread) { WaitForSingleObject(g_ramThread, 2000); CloseHandle(g_ramThread); g_ramThread = nullptr; }
}

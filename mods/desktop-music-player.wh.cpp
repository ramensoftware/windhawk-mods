// ==WindhawkMod==
// @id              desktop-music-player
// @name            Reproductor de música de escritorio
// @description     Reproductor de música solo en el escritorio, estilo Dynamic Island: carátula, título, artista, progreso, controles y volumen.
// @version         0.7.10
// @author          miguuel-webb
// @github         https://github.com/miguuel-webb
// @include         explorer.exe
// @architecture    x86-64
// @compilerOptions -lole32 -ld2d1 -ldwrite -lgdi32 -luser32 -lwindowsapp -lruntimeobject -lwindowscodecs
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Reproductor de música de escritorio

Un reproductor de música que vive SOLO en el escritorio, como el widget de
reloj de escritorio. NO es una Dynamic Island ni un aviso de la bandeja:
está justo encima de los iconos del escritorio y debajo de todas las
ventanas normales, así que solo lo ves (y solo puedes hacer clic en él)
en el escritorio. Abre una ventana encima y queda tapado, como el reloj.

## Qué muestra
- Carátula, título y artista de lo que está sonando
- Barra de progreso (haz clic para buscar) y tiempo transcurrido / total
- Botones Anterior / Reproducir-Pausa / Siguiente

Funciona con cualquier reproductor que use los controles multimedia de
Windows: Spotify, Spotube, Convx, YouTube Music en el navegador, etc.

## Moverlo (bloqueado por defecto, como el reloj)
Normalmente NO puedes arrastrarlo: al hacer clic en el fondo no pasa
nada, solo funcionan los botones y la barra de progreso. Para moverlo,
pulsa Ctrl+Alt+Shift+M (o el atajo de los ajustes). Aparece un borde
brillante: arrástralo por cualquier parte vacía, luego pulsa
Ctrl+Alt+Shift+M otra vez (o Enter) para guardar y bloquearlo. Posición
por defecto: abajo a la izquierda, justo encima de la barra de tareas.

## Estilo
Copiado de la tarjeta multimedia de Dynamic Island: cristal oscuro, sin
relleno negro plano, borde blanco sutil, pista de progreso fina y botones
de cristal suaves: el botón de reproducir es solo un poco más brillante
que anterior/siguiente, no un círculo naranja sólido.

## Si no se ve nada
Pon primero una canción. Si sigue diciendo "Sin música", el reproductor
no está exponiendo su pista a Windows (algunos reproductores viejos no
lo hacen). Spotify, Spotube y Convx sí.
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- width: 380
  $name: Ancho del reproductor
- height: 184
  $name: Alto del reproductor
- font: "Segoe UI"
  $name: Fuente
  $description: Estilo de letra del título, el artista y los tiempos. Elige uno de la lista.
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
- idleImagePath: ""
  $name: Imagen cuando no hay música
  $description: Ruta completa a una imagen de tus archivos, por ejemplo C:\Users\Pedro\Pictures\mi-foto.png. Se muestra en el cuadro de la carátula cuando no está sonando nada. Déjalo vacío para el cuadro gris de siempre.
- idleTitle: "Sin música"
  $name: Título cuando no hay música
- idleText: "Pon algo en Spotify, Spotube o Convx"
  $name: Texto cuando no hay música
  $description: Este es el texto que sale debajo de "Sin música". Escríbelo como quieras.
- textColor: "FFFFFF"
  $name: Color del texto (hex RRGGBB)
- accentColor: "FFFFFF"
  $name: Color de acento (hex RRGGBB)
  $description: Relleno de la barra de progreso. Estilo Island = blanco, no naranja.
- progressBarStyle: "wave"
  $name: Estilo barra de progreso
  $description: Elige cómo se ve la barra de progreso de la música.
  $options:
  - wave: Onda
  - line: Línea fina
  - thick: Barra gruesa
  - blocks: Bloques
  - dots: Puntos
- volumeBarStyle: "knob"
  $name: Estilo barra de volumen
  $description: Elige cómo se ve la barra de volumen.
  $options:
  - knob: Con bolita
  - line: Línea fina
  - thick: Barra gruesa
  - blocks: Bloques
- bgOpacity: 50
  $name: Opacidad del fondo (%)
  $description: 0-100. Fondo de cristal oscuro. La tarjeta es casi transparente por defecto; bájalo más si quieres ver el fondo de pantalla aún más claro.
- editHotkey: "Ctrl+Alt+Shift+M"
  $name: Atajo para mover
  $description: Púlsalo para desbloquear el arrastre, púlsalo otra vez para guardar y bloquear. Modificadores Ctrl, Alt, Shift, Win más una tecla (A-Z, 0-9, F1-F24).
- refreshMs: 500
  $name: Actualización (ms)
  $description: Cada cuánto le pregunta a Windows qué está sonando.
*/
// ==/WindhawkModSettings==

#define NOMINMAX
#include <windows.h>
#include <d2d1.h>
#include <d2d1helper.h>
#include <dwrite.h>
#include <wincodec.h>
#include <mmdeviceapi.h>
#include <endpointvolume.h>
#include <winrt/base.h>
#include <winrt/Windows.Foundation.h>
#include <winrt/Windows.Media.Control.h>
#include <winrt/Windows.Storage.Streams.h>
#include <algorithm>
#include <cmath>
#include <atomic>
#include <mutex>
#include <string>
#include <thread>
#include <vector>

namespace smtc = winrt::Windows::Media::Control;

// ---------------------------------------------------------------------------
// Estado multimedia compartido (el hilo SMTC escribe, el hilo de UI lee)
// ---------------------------------------------------------------------------
struct MediaState {
    bool hasSession = false;
    bool playing = false;
    std::wstring title;
    std::wstring artist;
    std::wstring album;
    std::wstring source;
    double posSec = 0;
    double durSec = 0;
    ULONGLONG updatedMs = 0;
    std::vector<unsigned char> thumb;
    unsigned long long thumbRev = 0;
};
static MediaState g_media;
static std::mutex g_mediaMutex;
static std::atomic<bool> g_stop{false};
// ytm-rs (y otros players nativos) reportan la duración bien por SMTC
// pero NO actualizan Position en cada poll: siempre devuelven 0 o el
// mismo valor. Si guardáramos updatedMs = ahora en cada poll, el widget
// re-calcula dispPos = pos + (ahora - updatedMs) y se queda en 0:00.
// Por eso se guarda solo el momento en que la posición REAL cambió.
static double g_lastReportedPos = -1;
static ULONGLONG g_lastReportedPosMs = 0;
static std::wstring g_lastReportedTitle;
static bool g_lastPlaying = false;
static bool g_editing = false; // move mode: Ctrl+Alt+Shift+M, declared early so Render() can see it
// Animaciones, copiadas de la Island: encoger al pulsar, brillo al pasar el ratón,
// deslizamiento/fundido al cambiar de pista, progreso suave, marquee, acento del álbum.
static std::wstring g_animTitle;
static ULONGLONG g_animStartMs = 0;
static int g_pressedAction = -1;
static ULONGLONG g_pressStartMs = 0;
static int g_hoverAction = -1;
static bool g_scrubbing = false;
static bool g_volDragging = false;
static bool g_volHover = false; // ratón sobre la barra de volumen: mostrar la bolita solo entonces
static float g_volume = 0.5f;
static IAudioEndpointVolume* g_epVol = nullptr;
static std::wstring g_epId; // ID del dispositivo al que pertenece g_epVol, para notar cuando Windows lo cambia
static D2D1_RECT_F g_volumeRect = {};
static void InitVolume() {
    if (g_epVol) { g_epVol->Release(); g_epVol = nullptr; }
    g_epId.clear();
    IMMDeviceEnumerator* en = nullptr;
    if (FAILED(CoCreateInstance(__uuidof(MMDeviceEnumerator), nullptr, CLSCTX_ALL, IID_PPV_ARGS(&en))) || !en) return;
    IMMDevice* dev = nullptr;
    if (SUCCEEDED(en->GetDefaultAudioEndpoint(eRender, eConsole, &dev)) && dev) {
        LPWSTR id = nullptr;
        if (SUCCEEDED(dev->GetId(&id)) && id) { g_epId = id; CoTaskMemFree(id); }
        dev->Activate(__uuidof(IAudioEndpointVolume), CLSCTX_ALL, nullptr, (void**)&g_epVol);
        dev->Release();
    }
    en->Release();
    if (g_epVol) { float v = 0.5f; if (SUCCEEDED(g_epVol->GetMasterVolumeLevelScalar(&v))) g_volume = v; }
}
// Los altavoces/auriculares Bluetooth cambian el dispositivo de salida predeterminado de Windows.
// El código viejo guardaba el primer dispositivo para siempre, así que el deslizador seguía escribiendo en
// los altavoces viejos y el dispositivo nuevo nunca se movía. Volver a obtener el endpoint
// cada vez que cambia el ID del dispositivo predeterminado.
static void RefreshVolumeEndpoint() {
    IMMDeviceEnumerator* en = nullptr;
    if (FAILED(CoCreateInstance(__uuidof(MMDeviceEnumerator), nullptr, CLSCTX_ALL, IID_PPV_ARGS(&en))) || !en) return;
    IMMDevice* dev = nullptr;
    std::wstring curId;
    if (SUCCEEDED(en->GetDefaultAudioEndpoint(eRender, eConsole, &dev)) && dev) {
        LPWSTR id = nullptr;
        if (SUCCEEDED(dev->GetId(&id)) && id) { curId = id; CoTaskMemFree(id); }
        dev->Release();
    }
    en->Release();
    if (curId != g_epId) InitVolume();
}
static void SetVolume(float v) {
    RefreshVolumeEndpoint();
    g_volume = std::clamp(v, 0.0f, 1.0f);
    if (g_epVol) g_epVol->SetMasterVolumeLevelScalar(g_volume, nullptr);
}
static float g_albumR = 1.0f, g_albumG = 1.0f, g_albumB = 1.0f;
static float EaseOut(float t) { return 1.0f - (1.0f - t) * (1.0f - t) * (1.0f - t); }
static std::atomic<unsigned long long> g_thumbRevCounter{1};

static void MediaAction(int action, double seekSec) {
    // Corre en su propio hilo de vida corta: nunca bloquear el hilo de UI con WinRT.
    std::thread([action, seekSec]() {
        try {
            winrt::init_apartment(winrt::apartment_type::multi_threaded);
            auto manager = smtc::GlobalSystemMediaTransportControlsSessionManager::RequestAsync().get();
            auto session = manager.GetCurrentSession();
            if (session) {
                if (action == 0) { auto op = session.TryTogglePlayPauseAsync(); op.get(); }
                else if (action == 1) { auto op = session.TrySkipPreviousAsync(); op.get(); }
                else if (action == 2) { auto op = session.TrySkipNextAsync(); op.get(); }
                else if (action == 3) {
                    const int64_t ticks = static_cast<int64_t>(seekSec * 10000000.0);
                    auto op = session.TryChangePlaybackPositionAsync(ticks);
                    op.get();
                }
            }
            winrt::uninit_apartment();
        } catch (...) {}
    }).detach();
}

static DWORD WINAPI SmtcThread(LPVOID) {
    try {
        winrt::init_apartment(winrt::apartment_type::multi_threaded);
        auto manager = smtc::GlobalSystemMediaTransportControlsSessionManager::RequestAsync().get();
        while (!g_stop) {
            try {
                auto session = manager.GetCurrentSession();
                MediaState st;
                if (session) {
                    st.hasSession = true;
                    auto props = session.TryGetMediaPropertiesAsync().get();
                    st.title = props.Title().c_str();
                    st.artist = props.Artist().c_str();
                    st.source = session.SourceAppUserModelId().c_str(); // nombre correcto: SourceAppUserModelId, no SourceAppId
                    st.album = props.AlbumTitle().c_str();
                    auto info = session.GetPlaybackInfo();
                    st.playing = info.PlaybackStatus() ==
                        smtc::GlobalSystemMediaTransportControlsSessionPlaybackStatus::Playing;
                    auto tl = session.GetTimelineProperties();
                    double newPos = tl.Position().count() / 10000000.0;
                    double newDur = tl.EndTime().count() / 10000000.0;
                    ULONGLONG nowMs = GetTickCount64();
                    // Nueva canción, seek, o la posición por fin avanzó:
                    // anclar el reloj local a ese valor y a este instante.
                    if (st.title != g_lastReportedTitle ||
                        fabs(newPos - g_lastReportedPos) > 0.05 ||
                        g_lastReportedPos < 0) {
                        g_lastReportedPos = newPos;
                        g_lastReportedPosMs = nowMs;
                        g_lastReportedTitle = st.title;
                    }
                    // Al reanudar tras una pausa, el reloj no debe contar
                    // el tiempo que estuvo pausado.
                    if (st.playing && !g_lastPlaying) {
                        g_lastReportedPosMs = nowMs;
                    }
                    g_lastPlaying = st.playing;
                    st.posSec = g_lastReportedPos;
                    st.durSec = newDur;
                    st.updatedMs = g_lastReportedPosMs;
                    // Miniatura: comprobar si cambió es muy costoso aquí:
                    // se descarga y se compara con la guardada por tamaño + primeros bytes.
                    if (auto thumb = props.Thumbnail()) {
                        auto stream = thumb.OpenReadAsync().get();
                        winrt::Windows::Storage::Streams::DataReader reader(stream);
                        auto size = stream.Size();
                        if (size > 0 && size < 20 * 1024 * 1024) {
                            reader.LoadAsync((unsigned int)size).get();
                            std::vector<unsigned char> bytes((size_t)size);
                            reader.ReadBytes(winrt::array_view<unsigned char>(bytes));
                            st.thumb = std::move(bytes);
                        }
                    }
                }
                {
                    std::lock_guard<std::mutex> lock(g_mediaMutex);
                    unsigned long long oldRev = g_media.thumbRev;
                    bool thumbChanged = st.thumb != g_media.thumb;
                    g_media.hasSession = st.hasSession;
                    g_media.playing = st.playing;
                    g_media.title = st.title;
                    g_media.artist = st.artist;
                    g_media.source = st.source;
                    g_media.album = st.album;
                    g_media.posSec = st.posSec;
                    g_media.durSec = st.durSec;
                    g_media.updatedMs = st.updatedMs;
                    if (thumbChanged) {
                        g_media.thumb = st.thumb;
                        g_media.thumbRev = g_thumbRevCounter.fetch_add(1);
                    } else {
                        g_media.thumbRev = oldRev;
                    }
                }
            } catch (...) {}
            for (int i = 0; i < 10 && !g_stop; i++) Sleep(50);
        }
        winrt::uninit_apartment();
    } catch (...) {}
    return 0;
}

// ---------------------------------------------------------------------------
// Ajustes / posición
// ---------------------------------------------------------------------------
struct Settings {
    int width = 380;
    int height = 184;
    int bgOpacity = 68;
    int refreshMs = 500;
    unsigned int textColor = 0xFFFFFF;
    unsigned int accentColor = 0xFFFFFF;
    int progressBarStyle = 0; // 0 onda, 1 línea fina, 2 gruesa, 3 bloques, 4 puntos
    int volumeBarStyle = 0; // 0 con bolita, 1 línea fina, 2 gruesa, 3 bloques
    std::wstring font = L"Segoe UI";
    std::wstring idleImagePath;
    std::wstring idleTitle = L"Sin música";
    std::wstring idleText = L"Pon algo en Spotify, Spotube o Convx";
    std::wstring hotkey = L"Ctrl+Alt+Shift+M";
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
    g_set.width = std::clamp((int)Wh_GetIntSetting(L"width"), 320, 900);
    g_set.height = std::clamp((int)Wh_GetIntSetting(L"height"), 184, 300);
    // El diseño Island necesita 184 px (los controles están en y=148). Windhawk guarda
    // la altura guardada vieja (112 de v0.2/v0.3), así que el mínimo es 184 aquí
    // en vez de 110, o los controles se cortan abajo.
    g_set.bgOpacity = std::clamp((int)Wh_GetIntSetting(L"bgOpacity"), 0, 100);
    g_set.refreshMs = std::clamp((int)Wh_GetIntSetting(L"refreshMs"), 200, 5000);
    PCWSTR t = Wh_GetStringSetting(L"textColor");
    g_set.textColor = HexColor(t, 0xFFFFFF);
    if (t) Wh_FreeStringSetting(t);
    PCWSTR a = Wh_GetStringSetting(L"accentColor");
    g_set.accentColor = HexColor(a, 0xFFFFFF);
    if (a) Wh_FreeStringSetting(a);
    PCWSTR pb = Wh_GetStringSetting(L"progressBarStyle");
    g_set.progressBarStyle = 0;
    if (pb) {
        if (wcscmp(pb, L"line") == 0) g_set.progressBarStyle = 1;
        else if (wcscmp(pb, L"thick") == 0) g_set.progressBarStyle = 2;
        else if (wcscmp(pb, L"blocks") == 0) g_set.progressBarStyle = 3;
        else if (wcscmp(pb, L"dots") == 0) g_set.progressBarStyle = 4;
        Wh_FreeStringSetting(pb);
    }
    PCWSTR vb = Wh_GetStringSetting(L"volumeBarStyle");
    g_set.volumeBarStyle = 0;
    if (vb) {
        if (wcscmp(vb, L"line") == 0) g_set.volumeBarStyle = 1;
        else if (wcscmp(vb, L"thick") == 0) g_set.volumeBarStyle = 2;
        else if (wcscmp(vb, L"blocks") == 0) g_set.volumeBarStyle = 3;
        Wh_FreeStringSetting(vb);
    }
    PCWSTR f = Wh_GetStringSetting(L"font");
    g_set.font = (f && *f) ? f : L"Segoe UI";
    if (f) Wh_FreeStringSetting(f);
    PCWSTR ip = Wh_GetStringSetting(L"idleImagePath");
    g_set.idleImagePath = ip ? ip : L"";
    if (ip) Wh_FreeStringSetting(ip);
    PCWSTR it = Wh_GetStringSetting(L"idleTitle");
    g_set.idleTitle = (it && *it) ? it : L"Sin música";
    if (it) Wh_FreeStringSetting(it);
    PCWSTR ix = Wh_GetStringSetting(L"idleText");
    g_set.idleText = (ix && *ix) ? ix : L"Pon algo en Spotify, Spotube o Convx";
    if (ix) Wh_FreeStringSetting(ix);
    PCWSTR h = Wh_GetStringSetting(L"editHotkey");
    g_set.hotkey = (h && *h) ? h : L"Ctrl+Alt+Shift+M";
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
    if (Wh_GetStringValue(L"music.pos", buf, 64) != 0) {
        int x = -1, y = -1;
        if (swscanf_s(buf, L"%d,%d", &x, &y) == 2) { g_posX = x; g_posY = y; }
    }
    if (g_posX < 0 || g_posY < 0) {
        RECT wa = {};
        SystemParametersInfoW(SPI_GETWORKAREA, 0, &wa, 0);
        g_posX = wa.left + 20;
        g_posY = wa.bottom - g_set.height - 20;
    }
    // La tarjeta creció de 112 a 184, así que un borde superior guardado de la altura vieja
    // empujaría el borde inferior 72 px por debajo del área de trabajo. Se ajusta hacia arriba.
    {
        RECT wa = {};
        SystemParametersInfoW(SPI_GETWORKAREA, 0, &wa, 0);
        if (g_posY + g_set.height > wa.bottom - 20) g_posY = wa.bottom - g_set.height - 20;
        if (g_posY < wa.top) g_posY = wa.top;
    }
}
static void SavePos() {
    wchar_t buf[64];
    wsprintfW(buf, L"%d,%d", g_posX, g_posY);
    Wh_SetStringValue(L"music.pos", buf);
}

// ---------------------------------------------------------------------------
// Gráficos: Direct2D sobre un DIB, enviado con UpdateLayeredWindow.
// NOTA: el desenfoque Acrylic real se probó en v0.5.0 y falló en esta
// posición de escritorio: la tarjeta salía como un rectángulo negro sólido
// sin contenido. Las ventanas por capas no pueden difuminar el fondo de
// pantalla, así que la tarjeta usa un tinte translúcido claro, que es lo
// que funcionó en v0.4.1.
// ---------------------------------------------------------------------------
static ID2D1Factory* g_d2d = nullptr;
static IDWriteFactory* g_dw = nullptr;
static ID2D1DCRenderTarget* g_rt = nullptr;
static IWICImagingFactory* g_wic = nullptr;
static ID2D1Bitmap* g_thumbBmp = nullptr;
static void DrawRoundedBitmap(ID2D1Bitmap* bmp, float x, float y, float w, float h, float radius) {
    if (!g_d2d || !g_rt || !bmp) return;
    ID2D1RoundedRectangleGeometry* geo = nullptr;
    if (FAILED(g_d2d->CreateRoundedRectangleGeometry(D2D1::RoundedRect(D2D1::RectF(x, y, x + w, y + h), radius, radius), &geo)) || !geo) return;
    D2D1_LAYER_PARAMETERS lp = D2D1::LayerParameters(D2D1::RectF(x, y, x + w, y + h), geo);
    g_rt->PushLayer(&lp, nullptr);
    g_rt->DrawBitmap(bmp, D2D1::RectF(x, y, x + w, y + h), 1.0f, D2D1_BITMAP_INTERPOLATION_MODE_LINEAR, nullptr);
    g_rt->PopLayer();
    geo->Release();
}
// Formatos DWrite en caché: crear un TextFormat + TextLayout por cada
// texto, en cada frame (30x/seg), es lo que hacía que el ratón mostrara
// el cursor de espera al pasar por encima. Se crean una vez y se reutilizan.
static IDWriteTextFormat* g_fmtTitle = nullptr;
static IDWriteTextFormat* g_fmtArtist = nullptr;
static IDWriteTextFormat* g_fmtSmall = nullptr;
static std::wstring g_fmtFontName;
static float g_titleW = 0, g_artistW = 0, g_albumW = 0;
static std::wstring g_measuredTitle, g_measuredArtist, g_measuredAlbum;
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
static unsigned long long g_thumbBmpRev = 0;

template <typename T> static void SafeRelease(T*& p) { if (p) { p->Release(); p = nullptr; } }
// Fuentes: se llaman en cada Render, no solo al crearlas. El código viejo
// creaba los formatos dentro de EnsureGraphics() después de un return
// temprano cuando g_rt ya existía, así que cambiar la fuente en Ajustes
// nunca se aplicaba.
static void EnsureFormats() {
    if (!g_dw) return;
    if (g_fmtTitle && g_fmtFontName != g_set.font) {
        SafeRelease(g_fmtTitle);
        SafeRelease(g_fmtArtist);
        SafeRelease(g_fmtSmall);
        g_measuredTitle.clear(); g_measuredArtist.clear(); g_measuredAlbum.clear();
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
    makeFmt(15, true, &g_fmtTitle);
    makeFmt(12, false, &g_fmtArtist);
    makeFmt(11, false, &g_fmtSmall);
    g_fmtFontName = g_set.font;
}
static bool EnsureGraphics() {
    if (!g_d2d) D2D1CreateFactory(D2D1_FACTORY_TYPE_SINGLE_THREADED, &g_d2d);
    if (!g_dw) DWriteCreateFactory(DWRITE_FACTORY_TYPE_SHARED, __uuidof(IDWriteFactory), (IUnknown**)&g_dw);
    if (!g_wic) CoCreateInstance(CLSID_WICImagingFactory, nullptr, CLSCTX_INPROC_SERVER, IID_PPV_ARGS(&g_wic));
    if (!g_d2d || !g_dw) return false;
    EnsureFormats();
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
static void DrawText(const wchar_t* text, float x, float y, float w, float h, float size, bool bold, float a) {
    if (!text || !*text || !g_dw || !g_rt) return;
    IDWriteTextFormat* fmt = (size >= 15) ? g_fmtTitle : (size >= 12 ? g_fmtArtist : g_fmtSmall);
    if (!fmt) return;
    IDWriteTextLayout* lay = nullptr;
    if (SUCCEEDED(g_dw->CreateTextLayout(text, (UINT32)wcslen(text), fmt, w, h, &lay)) && lay) {
        float tr, tg, tb; Rgb(g_set.textColor, tr, tg, tb);
        ID2D1SolidColorBrush* sh = Brush(0, 0, 0, a * 0.55f);
        D2D1_POINT_2F ps = {x + 1, y + 1};
        if (sh) g_rt->DrawTextLayout(ps, lay, sh, D2D1_DRAW_TEXT_OPTIONS_CLIP);
        SafeRelease(sh);
        ID2D1SolidColorBrush* br = Brush(tr, tg, tb, a);
        D2D1_POINT_2F p = {x, y};
        if (br) g_rt->DrawTextLayout(p, lay, br, D2D1_DRAW_TEXT_OPTIONS_CLIP);
        SafeRelease(br);
        lay->Release();
    }
}
static void DrawThumb(const std::vector<unsigned char>& bytes, unsigned long long rev, float x, float y, float w, float h) {
    if (!g_wic || !g_rt || bytes.empty()) return;
    if (!g_thumbBmp || rev != g_thumbBmpRev) {
        SafeRelease(g_thumbBmp);
        g_thumbBmpRev = rev;
        HGLOBAL hg = GlobalAlloc(GMEM_MOVEABLE, bytes.size());
        if (!hg) return;
        void* dst = GlobalLock(hg);
        memcpy(dst, bytes.data(), bytes.size());
        GlobalUnlock(hg);
        IStream* st = nullptr;
        if (SUCCEEDED(CreateStreamOnHGlobal(hg, TRUE, &st)) && st) {
            IWICBitmapDecoder* dec = nullptr;
            if (SUCCEEDED(g_wic->CreateDecoderFromStream(st, nullptr, WICDecodeMetadataCacheOnLoad, &dec)) && dec) {
                IWICBitmapFrameDecode* frame = nullptr;
                if (SUCCEEDED(dec->GetFrame(0, &frame)) && frame) {
                    IWICFormatConverter* conv = nullptr;
                    if (SUCCEEDED(g_wic->CreateFormatConverter(&conv)) && conv) {
                        if (SUCCEEDED(conv->Initialize(frame, GUID_WICPixelFormat32bppPBGRA,
                                WICBitmapDitherTypeNone, nullptr, 0.0, WICBitmapPaletteTypeCustom)) ) {
                            g_rt->CreateBitmapFromWicBitmap(conv, &g_thumbBmp);
                        }
                        conv->Release();
                    }
                    frame->Release();
                }
                dec->Release();
            }
            st->Release();
        }
    }
    if (g_thumbBmp) DrawRoundedBitmap(g_thumbBmp, x, y, w, h, 16.0f);
}

// Imagen sin música: una imagen de los archivos del usuario, mostrada como el cuadro de carátula
// cuando no suena nada. Se recarga solo cuando cambia la ruta en Ajustes.
static ID2D1Bitmap* g_idleBmp = nullptr;
static std::wstring g_idleBmpPath;
static bool DrawIdleArt(float x, float y, float w, float h) {
    if (!g_wic || !g_rt || g_set.idleImagePath.empty()) return false;
    if (!g_idleBmp || g_idleBmpPath != g_set.idleImagePath) {
        SafeRelease(g_idleBmp);
        g_idleBmpPath = g_set.idleImagePath;
        IWICBitmapDecoder* dec = nullptr;
        if (SUCCEEDED(g_wic->CreateDecoderFromFilename(g_set.idleImagePath.c_str(), nullptr, GENERIC_READ, WICDecodeMetadataCacheOnLoad, &dec)) && dec) {
            IWICBitmapFrameDecode* frame = nullptr;
            if (SUCCEEDED(dec->GetFrame(0, &frame)) && frame) {
                IWICFormatConverter* conv = nullptr;
                if (SUCCEEDED(g_wic->CreateFormatConverter(&conv)) && conv) {
                    if (SUCCEEDED(conv->Initialize(frame, GUID_WICPixelFormat32bppPBGRA,
                            WICBitmapDitherTypeNone, nullptr, 0.0, WICBitmapPaletteTypeCustom))) {
                        g_rt->CreateBitmapFromWicBitmap(conv, &g_idleBmp);
                    }
                    conv->Release();
                }
                frame->Release();
            }
            dec->Release();
        }
    }
    if (!g_idleBmp) return false;
    DrawRoundedBitmap(g_idleBmp, x, y, w, h, 16.0f);
    return true;
}

// Geometría de los botones, compartida por el dibujo y la detección de clics.
struct Btn { float cx, cy, r; int action; }; // acción: 0 cambiar, 1 anterior, 2 siguiente
static Btn g_btns[3];
static D2D1_RECT_F g_progressRect = {};

static void Render(HWND hwnd) {
    if (!hwnd || !EnsureGraphics()) return;
    int W = g_set.width, H = g_set.height;
    MediaState st;
    { std::lock_guard<std::mutex> lock(g_mediaMutex); st = g_media; }
    // Reutilizar un DIB en vez de reservar uno nuevo en cada frame.
    static Frame f; static int fW = 0, fH = 0;
    if (!f.dc || fW != W || fH != H) { DestroyFrame(f); if (!CreateFrame(f, W, H)) return; fW = W; fH = H; }
    RECT rc = {0, 0, W, H};
    if (SUCCEEDED(g_rt->BindDC(f.dc, &rc))) {
        g_rt->BeginDraw();
        g_rt->SetTextAntialiasMode(D2D1_TEXT_ANTIALIAS_MODE_GRAYSCALE);
        D2D1_COLOR_F clear = {0, 0, 0, 0};
        g_rt->Clear(&clear);
        // Fondo: tinte translúcido claro, para que el fondo de pantalla se vea
        // a través, como la barra de tareas. bgOpacity 50 por defecto = alfa 0,46.
        float a = g_set.bgOpacity / 100.0f * 0.22f; // 68 stored -> 0.15, almost transparent
        ID2D1SolidColorBrush* bg = Brush(0.07f, 0.07f, 0.08f, a);
        ID2D1SolidColorBrush* border = Brush(1, 1, 1, 0.20f);
        ID2D1SolidColorBrush* topLight = Brush(1, 1, 1, 0.06f);
        D2D1_ROUNDED_RECT card = {{0, 0, (float)W, (float)H}, 24.0f, 24.0f};
        if (bg) g_rt->FillRoundedRectangle(&card, bg);
        if (topLight) {
            D2D1_ROUNDED_RECT top = {{1, 1, (float)W - 1, (float)H * 0.45f}, 24.0f, 24.0f};
            g_rt->FillRoundedRectangle(&top, topLight);
        }
        // Resplandor de acento: un susurro del color del álbum, 0,115 como en la Island.
        ID2D1SolidColorBrush* bloom = Brush(g_albumR, g_albumG, g_albumB, 0.10f);
        if (bloom) g_rt->FillRoundedRectangle(&card, bloom);
        if (border) g_rt->DrawRoundedRectangle(&card, border, 1.0f, nullptr);
        SafeRelease(bg); SafeRelease(border); SafeRelease(topLight); SafeRelease(bloom);
        if (g_editing) {
            ID2D1SolidColorBrush* eb = Brush(0.30f, 0.76f, 1.0f, 1.0f);
            if (eb) g_rt->DrawRoundedRectangle(&card, eb, 2.0f, nullptr);
            SafeRelease(eb);
        }

        // --- MediaLayout, exacto de Dynamic Island 1.4.0 ---
        // W=380 H=184, carátula 64 en (24,10) radio 16, barra en y=114,
        // controles en y=148, separación 64, radios 16/22.
        float art = 64;
        float ax = 24, ay = 10; // centrada en la banda superior clara (y 1-83, centro ~42)
        if (st.hasSession && !st.thumb.empty()) {
            DrawThumb(st.thumb, st.thumbRev, ax, ay, art, art);
            ID2D1SolidColorBrush* artBorder = Brush(1, 1, 1, 0.15f);
            D2D1_ROUNDED_RECT artRc = {{ax, ay, ax + art, ay + art}, 16.0f, 16.0f};
            if (artBorder) g_rt->DrawRoundedRectangle(&artRc, artBorder, 1.0f, nullptr);
            SafeRelease(artBorder);
        } else if (!DrawIdleArt(ax, ay, art, art)) {
            ID2D1SolidColorBrush* ph = Brush(0.25f, 0.25f, 0.3f, 0.9f);
            D2D1_ROUNDED_RECT artRc = {{ax, ay, ax + art, ay + art}, 16.0f, 16.0f};
            if (ph) g_rt->FillRoundedRectangle(&artRc, ph);
            SafeRelease(ph);
        } else {
            ID2D1SolidColorBrush* artBorder = Brush(1, 1, 1, 0.15f);
            D2D1_ROUNDED_RECT artRc = {{ax, ay, ax + art, ay + art}, 16.0f, 16.0f};
            if (artBorder) g_rt->DrawRoundedRectangle(&artRc, artBorder, 1.0f, nullptr);
            SafeRelease(artBorder);
        }

        float tx = ax + art + 18; // 106
        float waveW = 32;
        float waveX = (float)W - 24 - waveW;
        float tw = waveX - 16 - tx; // ~202, like the Island
        float animT = 1.0f;
        if (g_animStartMs) {
            animT = EaseOut(std::clamp((GetTickCount64() - g_animStartMs) / 350.0f, 0.0f, 1.0f));
        }
        float slideY = (1.0f - animT) * 8.0f;
        // Medir los anchos solo cuando cambia el texto (en el temporizador), nunca por frame.
        if (st.title != g_measuredTitle) { g_measuredTitle = st.title; g_titleW = MeasureTextW(st.title, g_fmtTitle); }
        if (st.artist != g_measuredArtist) { g_measuredArtist = st.artist; g_artistW = MeasureTextW(st.artist, g_fmtArtist); }
        if (st.album != g_measuredAlbum) { g_measuredAlbum = st.album; g_albumW = MeasureTextW(st.album, g_fmtArtist); }
        auto marqueeX = [](const std::wstring& text, float w, float twd) -> float {
            if (text.empty()) return 0.0f;
            if (twd <= w) return 0.0f;
            float scroll = (twd - w) / 30.0f;
            float cycle = 2.0f + scroll + 2.0f;
            float t = fmodf((GetTickCount64() - g_animStartMs) / 1000.0f, cycle);
            if (t < 2.0f) return 0.0f;
            if (t > 2.0f + scroll) return -(twd - w);
            return -30.0f * (t - 2.0f);
        };
        if (st.hasSession) {
            std::wstring title = st.title.empty() ? L"Desconocido" : st.title;
            std::wstring artist = st.artist.empty() ? L"" : st.artist;
            // Etiqueta de origen, como en la referencia: punto azul + nombre de la app encima del título.
            std::wstring src = L"MÚSICA";
            if (st.source.find(L"Spotify") != std::wstring::npos) src = L"SPOTIFY";
            else if (st.source.find(L"Spotube") != std::wstring::npos) src = L"SPOTUBE";
            else if (st.source.find(L"Convx") != std::wstring::npos) src = L"CONVX";
            else if (st.source.find(L"ytm") != std::wstring::npos) src = L"YOUTUBE MUSIC";
            else if (st.source.find(L"YTM") != std::wstring::npos) src = L"YOUTUBE MUSIC";
            else if (st.source.find(L"Chrome") != std::wstring::npos) src = L"YOUTUBE MUSIC";
            ID2D1SolidColorBrush* dot = Brush(0.30f, 0.79f, 0.94f, 0.95f);
            if (dot) g_rt->FillEllipse(D2D1::Ellipse(D2D1::Point2F(tx + 4, 24 + slideY), 3.0f, 3.0f), dot);
            SafeRelease(dot);
            DrawText(src.c_str(), tx + 12, 16 + slideY, tw, 14, 10, true, 0.75f * animT);
            g_rt->PushAxisAlignedClip(D2D1::RectF(tx, 34 + slideY, tx + tw, 54 + slideY), D2D1_ANTIALIAS_MODE_PER_PRIMITIVE);
            DrawText(title.c_str(), tx + marqueeX(title, tw, g_titleW), 34 + slideY, tw, 20, 15, true, 0.98f * animT);
            g_rt->PopAxisAlignedClip();
            g_rt->PushAxisAlignedClip(D2D1::RectF(tx, 54 + slideY, tx + tw, 74 + slideY), D2D1_ANTIALIAS_MODE_PER_PRIMITIVE);
            DrawText(artist.c_str(), tx + marqueeX(artist, tw, g_artistW), 54 + slideY, tw, 20, 12, false, 0.80f * animT);
            g_rt->PopAxisAlignedClip();
        } else {
            DrawText(g_set.idleTitle.c_str(), tx, 34 + slideY, tw, 20, 15, true, 0.98f * animT);
            static float idleTextW = 0;
            static std::wstring idleTextMeasured;
            if (g_set.idleText != idleTextMeasured) { idleTextMeasured = g_set.idleText; idleTextW = MeasureTextW(g_set.idleText, g_fmtArtist); }
            g_rt->PushAxisAlignedClip(D2D1::RectF(tx, 54 + slideY, tx + tw, 74 + slideY), D2D1_ANTIALIAS_MODE_PER_PRIMITIVE);
            DrawText(g_set.idleText.c_str(), tx + marqueeX(g_set.idleText, tw, idleTextW), 54 + slideY, tw, 20, 12, false, 0.80f * animT);
            g_rt->PopAxisAlignedClip();
        }

        // Onda, como en la referencia: una banda ondulada a lo ancho de la tarjeta,
        // brillante donde ya sonó, tenue donde no, con una marca en la posición
        // actual. Haz clic o arrastra para buscar.
        double dispPos = st.posSec;
        if (st.playing && st.updatedMs) dispPos = st.posSec + (GetTickCount64() - st.updatedMs) / 1000.0;
        if (st.durSec > 0) dispPos = std::clamp(dispPos, 0.0, st.durSec);
        float progress = st.durSec > 0 ? (float)(dispPos / st.durSec) : 0.0f;
        float waveLeft = 24, waveRight = (float)W - 24;
        float waveCy = 96, waveHalf = 13;
        g_progressRect = {waveLeft, waveCy - 16, waveRight, waveCy + 16};
        auto fmtTime = [](double sec) -> std::wstring {
            if (sec <= 0) return L"0:00";
            wchar_t b[16]; swprintf_s(b, L"%d:%02d", (int)sec / 60, (int)sec % 60); return b;
        };
        std::wstring elapsedStr = fmtTime(dispPos);
        std::wstring totalStr = fmtTime(st.durSec);
        DrawText(elapsedStr.c_str(), waveLeft, 116, 40, 16, 11, false, 0.80f);
        DrawText(totalStr.c_str(), waveRight - 40, 116, 40, 16, 11, false, 0.80f);
        if (g_set.progressBarStyle == 0) {
        // Construir la forma de la onda una vez por frame: borde superior de izquierda
        // a derecha, luego borde inferior de derecha a izquierda, para rellenarla
        // como una sola forma de lente.
        if (g_d2d) {
            ID2D1PathGeometry* geo = nullptr;
            if (SUCCEEDED(g_d2d->CreatePathGeometry(&geo)) && geo) {
                ID2D1GeometrySink* sink = nullptr;
                if (SUCCEEDED(geo->Open(&sink)) && sink) {
                    const float step = 4.0f;
                    auto ampAt = [](float x) -> float {
                        float a = 0.5f + 0.5f * sinf(x * 0.11f + 0.7f) * sinf(x * 0.037f + 2.0f);
                        return 2.0f + 10.0f * a;
                    };
                    sink->BeginFigure(D2D1::Point2F(waveLeft, waveCy - ampAt(waveLeft)), D2D1_FIGURE_BEGIN_FILLED);
                    for (float x = waveLeft + step; x <= waveRight; x += step)
                        sink->AddLine(D2D1::Point2F(x, waveCy - ampAt(x)));
                    for (float x = waveRight; x >= waveLeft; x -= step)
                        sink->AddLine(D2D1::Point2F(x, waveCy + ampAt(x)));
                    sink->EndFigure(D2D1_FIGURE_END_CLOSED);
                    sink->Close();
                }
                ID2D1SolidColorBrush* dim = Brush(1, 1, 1, 0.30f);
                if (dim) { g_rt->FillGeometry(geo, dim); SafeRelease(dim); }
                float playX = waveLeft + (waveRight - waveLeft) * progress;
                if (progress > 0.001f) {
                    g_rt->PushAxisAlignedClip(D2D1::RectF(waveLeft, waveCy - waveHalf - 2, playX, waveCy + waveHalf + 2), D2D1_ANTIALIAS_MODE_PER_PRIMITIVE);
                    ID2D1SolidColorBrush* bright = Brush(0.65f, 0.85f, 1.0f, 0.95f);
                    if (bright) { g_rt->FillGeometry(geo, bright); SafeRelease(bright); }
                    g_rt->PopAxisAlignedClip();
                }
                if (progress > 0.001f && progress < 0.999f) {
                    ID2D1SolidColorBrush* tick = Brush(1, 1, 1, 0.98f);
                    D2D1_RECT_F tr = {playX - 1, waveCy - waveHalf, playX + 1, waveCy + waveHalf};
                    if (tick) g_rt->FillRectangle(&tr, tick);
                    SafeRelease(tick);
                }
                geo->Release();
            }
        }

        } else {
            // Otros estilos de progreso, mismo rectángulo y mismo clic/arrastre para buscar.
            float playX = waveLeft + (waveRight - waveLeft) * progress;
            if (g_set.progressBarStyle == 1) {
                // Línea fina, relleno blanco + bolita blanca.
                ID2D1SolidColorBrush* tr = Brush(1, 1, 1, 0.30f);
                D2D1_ROUNDED_RECT trr = {{waveLeft, waveCy - 1.5f, waveRight, waveCy + 1.5f}, 1.5f, 1.5f};
                if (tr) g_rt->FillRoundedRectangle(&trr, tr);
                SafeRelease(tr);
                if (progress > 0.001f) {
                    ID2D1SolidColorBrush* fl = Brush(1, 1, 1, 0.90f);
                    D2D1_ROUNDED_RECT frr = {{waveLeft, waveCy - 1.5f, playX, waveCy + 1.5f}, 1.5f, 1.5f};
                    if (fl) g_rt->FillRoundedRectangle(&frr, fl);
                    SafeRelease(fl);
                    ID2D1SolidColorBrush* th = Brush(1, 1, 1, 0.98f);
                    if (th) g_rt->FillEllipse(D2D1::Ellipse(D2D1::Point2F(playX, waveCy), 5.0f, 5.0f), th);
                    SafeRelease(th);
                }
            } else if (g_set.progressBarStyle == 2) {
                // Barra gruesa redondeada, relleno azul claro.
                ID2D1SolidColorBrush* tr = Brush(1, 1, 1, 0.30f);
                D2D1_ROUNDED_RECT trr = {{waveLeft, waveCy - 5, waveRight, waveCy + 5}, 5.0f, 5.0f};
                if (tr) g_rt->FillRoundedRectangle(&trr, tr);
                SafeRelease(tr);
                if (progress > 0.001f) {
                    ID2D1SolidColorBrush* fl = Brush(0.65f, 0.85f, 1.0f, 0.95f);
                    D2D1_ROUNDED_RECT frr = {{waveLeft, waveCy - 5, playX, waveCy + 5}, 5.0f, 5.0f};
                    if (fl) g_rt->FillRoundedRectangle(&frr, fl);
                    SafeRelease(fl);
                }
            } else if (g_set.progressBarStyle == 3) {
                // Bloques: 24 segmentos, azul brillante hasta el progreso.
                const int n = 24; const float gap = 4.0f;
                float bw = ((waveRight - waveLeft) - gap * (n - 1)) / n;
                for (int i = 0; i < n; i++) {
                    float x0 = waveLeft + i * (bw + gap);
                    bool filled = ((i + 0.5f) / n) <= progress;
                    ID2D1SolidColorBrush* br = filled ? Brush(0.65f, 0.85f, 1.0f, 0.95f) : Brush(1, 1, 1, 0.30f);
                    D2D1_ROUNDED_RECT rr = {{x0, waveCy - 6, x0 + bw, waveCy + 6}, 2.0f, 2.0f};
                    if (br) g_rt->FillRoundedRectangle(&rr, br);
                    SafeRelease(br);
                }
            } else {
                // Puntos: 24 círculos, azul brillante hasta el progreso.
                const int n = 24;
                for (int i = 0; i < n; i++) {
                    float cx = waveLeft + (i + 0.5f) * (waveRight - waveLeft) / n;
                    bool filled = ((i + 0.5f) / n) <= progress;
                    ID2D1SolidColorBrush* br = filled ? Brush(0.65f, 0.85f, 1.0f, 0.95f) : Brush(1, 1, 1, 0.30f);
                    if (br) g_rt->FillEllipse(D2D1::Ellipse(D2D1::Point2F(cx, waveCy), 4.0f, 4.0f), br);
                    SafeRelease(br);
                }
            }
        }

        // Fila de abajo, como en la referencia: anterior / reproducir / siguiente a la izquierda,
        // deslizador de volumen + % a la derecha, todo en y=152.
        float cy = 152;
        g_btns[0] = {48, cy, 14, 1};
        g_btns[1] = {88, cy, 18, 0};
        g_btns[2] = {128, cy, 14, 2};
        for (int i = 0; i < 3; i++) {
            Btn b = g_btns[i];
            bool primary = (i == 1);
            float press = 0.0f;
            if (g_pressedAction == b.action && g_pressStartMs) {
                press = std::clamp(1.0f - (GetTickCount64() - g_pressStartMs) / 180.0f, 0.0f, 1.0f);
                if (press <= 0.0f) g_pressedAction = -1;
            }
            float rr = b.r * (1.0f - 0.13f * press);
            bool hover = (g_hoverAction == b.action);
            // Reproducir es un círculo blanco sólido (icono negro dentro), como en la
            // referencia. Anterior/siguiente no tienen círculo, solo un disco tenue al pasar el ratón.
            if (primary) {
                ID2D1SolidColorBrush* fill = Brush(1, 1, 1, 0.95f);
                D2D1_ELLIPSE el = {{b.cx, b.cy}, rr, rr};
                if (fill) g_rt->FillEllipse(&el, fill);
                SafeRelease(fill);
            } else if (hover || press > 0) {
                ID2D1SolidColorBrush* fill = Brush(1, 1, 1, press > 0 ? 0.18f : 0.09f);
                D2D1_ELLIPSE el = {{b.cx, b.cy}, rr, rr};
                if (fill) g_rt->FillEllipse(&el, fill);
                SafeRelease(fill);
            }
            ID2D1SolidColorBrush* fg = primary
                ? Brush(0, 0, 0, 0.95f)
                : Brush(1, 1, 1, hover ? 1.0f : 0.85f);
            if (fg) {
                if (i == 1) {
                    if (st.playing) {
                        D2D1_RECT_F r1 = {b.cx - 6, b.cy - 7, b.cx - 1.5f, b.cy + 7};
                        D2D1_RECT_F r2 = {b.cx + 1.5f, b.cy - 7, b.cx + 6, b.cy + 7};
                        g_rt->FillRectangle(&r1, fg); g_rt->FillRectangle(&r2, fg);
                    } else {
                        D2D1_POINT_2F pts[3] = {{b.cx - 5, b.cy - 8}, {b.cx - 5, b.cy + 8}, {b.cx + 8, b.cy}};
                        ID2D1PathGeometry* geo = nullptr;
                        if (g_d2d && SUCCEEDED(g_d2d->CreatePathGeometry(&geo)) && geo) {
                            ID2D1GeometrySink* sink = nullptr;
                            if (SUCCEEDED(geo->Open(&sink)) && sink) {
                                sink->BeginFigure(pts[0], D2D1_FIGURE_BEGIN_FILLED);
                                sink->AddLines(pts + 1, 2);
                                sink->EndFigure(D2D1_FIGURE_END_CLOSED);
                                sink->Close();
                            }
                            g_rt->FillGeometry(geo, fg);
                            geo->Release();
                        }
                    }
                } else {
                    float dir = (i == 0) ? -1.0f : 1.0f;
                    D2D1_POINT_2F pts[3] = {{b.cx - dir * 6, b.cy - 7}, {b.cx - dir * 6, b.cy + 7}, {b.cx + dir * 7, b.cy}};
                    ID2D1PathGeometry* geo = nullptr;
                    if (g_d2d && SUCCEEDED(g_d2d->CreatePathGeometry(&geo)) && geo) {
                        ID2D1GeometrySink* sink = nullptr;
                        if (SUCCEEDED(geo->Open(&sink)) && sink) {
                            sink->BeginFigure(pts[0], D2D1_FIGURE_BEGIN_FILLED);
                            sink->AddLines(pts + 1, 2);
                            sink->EndFigure(D2D1_FIGURE_END_CLOSED);
                            sink->Close();
                        }
                        g_rt->FillGeometry(geo, fg);
                        geo->Release();
                    }
                    D2D1_RECT_F bar = (i == 0)
                        ? D2D1_RECT_F{b.cx - 10, b.cy - 7, b.cx - 7, b.cy + 7}
                        : D2D1_RECT_F{b.cx + 7, b.cy - 7, b.cx + 10, b.cy + 7};
                    g_rt->FillRectangle(&bar, fg);
                }
                SafeRelease(fg);
            }
        }
        // Deslizador de volumen: estilo elegido en Ajustes, el texto % siempre se muestra.
        {
            float volLeft = 168, volRight = 312;
            g_volumeRect = {volLeft, cy - 10, volRight, cy + 10};
            float knobX = volLeft + (volRight - volLeft) * g_volume;
            if (g_set.volumeBarStyle == 0) {
                ID2D1SolidColorBrush* vtrack = Brush(1, 1, 1, 0.30f);
                D2D1_ROUNDED_RECT vtr = {{volLeft, cy - 1.5f, volRight, cy + 1.5f}, 1.5f, 1.5f};
                if (vtrack) g_rt->FillRoundedRectangle(&vtr, vtrack);
                SafeRelease(vtrack);
                if (g_volume > 0.001f) {
                    ID2D1SolidColorBrush* vfill = Brush(1, 1, 1, 0.90f);
                    D2D1_ROUNDED_RECT vfr = {{volLeft, cy - 1.5f, volLeft + (volRight - volLeft) * g_volume, cy + 1.5f}, 1.5f, 1.5f};
                    if (vfill) g_rt->FillRoundedRectangle(&vfr, vfill);
                    SafeRelease(vfill);
                }
            } else if (g_set.volumeBarStyle == 1) {
                // Línea fina, sin bolita.
                ID2D1SolidColorBrush* vtrack = Brush(1, 1, 1, 0.30f);
                D2D1_ROUNDED_RECT vtr = {{volLeft, cy - 1.5f, volRight, cy + 1.5f}, 1.5f, 1.5f};
                if (vtrack) g_rt->FillRoundedRectangle(&vtr, vtrack);
                SafeRelease(vtrack);
                if (g_volume > 0.001f) {
                    ID2D1SolidColorBrush* vfill = Brush(1, 1, 1, 0.90f);
                    D2D1_ROUNDED_RECT vfr = {{volLeft, cy - 1.5f, volLeft + (volRight - volLeft) * g_volume, cy + 1.5f}, 1.5f, 1.5f};
                    if (vfill) g_rt->FillRoundedRectangle(&vfr, vfill);
                    SafeRelease(vfill);
                }
            } else if (g_set.volumeBarStyle == 2) {
                // Barra gruesa redondeada.
                ID2D1SolidColorBrush* vtrack = Brush(1, 1, 1, 0.30f);
                D2D1_ROUNDED_RECT vtr = {{volLeft, cy - 4, volRight, cy + 4}, 4.0f, 4.0f};
                if (vtrack) g_rt->FillRoundedRectangle(&vtr, vtrack);
                SafeRelease(vtrack);
                if (g_volume > 0.001f) {
                    ID2D1SolidColorBrush* vfill = Brush(1, 1, 1, 0.90f);
                    D2D1_ROUNDED_RECT vfr = {{volLeft, cy - 4, volLeft + (volRight - volLeft) * g_volume, cy + 4}, 4.0f, 4.0f};
                    if (vfill) g_rt->FillRoundedRectangle(&vfr, vfill);
                    SafeRelease(vfill);
                }
            } else {
                // Bloques: 12 segmentos.
                const int n = 12; const float gap = 3.0f;
                float bw = ((volRight - volLeft) - gap * (n - 1)) / n;
                for (int i = 0; i < n; i++) {
                    float x0 = volLeft + i * (bw + gap);
                    bool filled = ((i + 0.5f) / n) <= g_volume;
                    ID2D1SolidColorBrush* br = filled ? Brush(1, 1, 1, 0.90f) : Brush(1, 1, 1, 0.30f);
                    D2D1_ROUNDED_RECT rr = {{x0, cy - 5, x0 + bw, cy + 5}, 2.0f, 2.0f};
                    if (br) g_rt->FillRoundedRectangle(&rr, br);
                    SafeRelease(br);
                }
            }
            // La bolita solo se muestra al interactuar con la barra de volumen
            // (al pasar el ratón o al arrastrarla), en todos los estilos de volumen.
            if (g_volHover || g_volDragging) {
                ID2D1SolidColorBrush* knob = Brush(1, 1, 1, 0.98f);
                if (knob) g_rt->FillEllipse(D2D1::Ellipse(D2D1::Point2F(knobX, cy), 5.0f, 5.0f), knob);
                SafeRelease(knob);
            }
            wchar_t volBuf[16];
            swprintf_s(volBuf, L"%d%%", (int)roundf(g_volume * 100.0f));
            DrawText(volBuf, volRight + 8, cy - 8, 36, 16, 11, false, 0.85f);
        }

        g_rt->EndDraw();
        BLENDFUNCTION bf = {AC_SRC_OVER, 0, 255, AC_SRC_ALPHA};
        POINT src = {0, 0};
        SIZE sz = {W, H};
        UpdateLayeredWindow(hwnd, nullptr, nullptr, &sz, f.dc, &src, 0, &bf, ULW_ALPHA);
    }
}

// ---------------------------------------------------------------------------
// Ventana: encima de los iconos, debajo de las ventanas normales, clicable solo en el escritorio
// ---------------------------------------------------------------------------
static const wchar_t kCtrlClass[] = L"WhDesktopMusic_Ctrl";
static const wchar_t kPlayerClass[] = L"WhDesktopMusic_Player";
static HWND g_ctrl = nullptr, g_player = nullptr;
static HANDLE g_smtcThread = nullptr;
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
static std::wstring g_lastSig;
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
        L"DesktopMusicPlayer", WS_POPUP, g_posX, g_posY, g_set.width, g_set.height,
        nullptr, nullptr, GetModuleHandleW(nullptr), nullptr);
    if (!g_player) return false;
    ShowWindow(g_player, SW_SHOWNOACTIVATE);
    PlaceZ();
    return true;
}
static int HitButton(int x, int y) {
    for (int i = 0; i < 3; i++) {
        float dx = x - g_btns[i].cx, dy = y - g_btns[i].cy;
        if (dx * dx + dy * dy <= g_btns[i].r * g_btns[i].r) return g_btns[i].action;
    }
    return -1;
}
static LRESULT CALLBACK PlayerProc(HWND hwnd, UINT msg, WPARAM wp, LPARAM lp) {
    switch (msg) {
        case WM_MOUSEACTIVATE: return MA_NOACTIVATE;
        case WM_ERASEBKGND: return 1;
        case WM_MOUSEMOVE: {
            TRACKMOUSEEVENT tme = {sizeof(tme), TME_LEAVE, hwnd, 0};
            TrackMouseEvent(&tme);
            int x = LOWORD(lp), y = HIWORD(lp);
            int act = HitButton(x, y);
            if (act != g_hoverAction) { g_hoverAction = act; }
            g_volHover = (x >= g_volumeRect.left - 4 && x <= g_volumeRect.right + 4 &&
                y >= g_volumeRect.top - 4 && y <= g_volumeRect.bottom + 4);
            if (g_scrubbing) {
                MediaState st2; { std::lock_guard<std::mutex> lock(g_mediaMutex); st2 = g_media; }
                if (st2.durSec > 0) {
                    double frac = std::clamp((x - g_progressRect.left) / (g_progressRect.right - g_progressRect.left), 0.0f, 1.0f);
                    MediaAction(3, frac * st2.durSec);
                }
            }
            if (g_volDragging) {
                float frac = std::clamp((x - g_volumeRect.left) / (g_volumeRect.right - g_volumeRect.left), 0.0f, 1.0f);
                SetVolume(frac);
            }
            if (g_dragging) {
                POINT p; GetCursorPos(&p);
                g_posX = p.x - g_dragOff.x; g_posY = p.y - g_dragOff.y;
                SetWindowPos(hwnd, nullptr, g_posX, g_posY, 0, 0, SWP_NOSIZE | SWP_NOZORDER | SWP_NOACTIVATE);
            }
            return 0;
        }
        case WM_MOUSELEAVE:
            g_hoverAction = -1;
            g_volHover = false;
            return 0;
        case WM_LBUTTONDOWN: {
            int x = LOWORD(lp), y = HIWORD(lp);
            int act = HitButton(x, y);
            if (act >= 0) { g_pressedAction = act; g_pressStartMs = GetTickCount64(); MediaAction(act, 0); return 0; }
            if (x >= g_volumeRect.left && x <= g_volumeRect.right &&
                y >= g_volumeRect.top && y <= g_volumeRect.bottom) {
                g_volDragging = true; SetCapture(hwnd);
                float frac = std::clamp((x - g_volumeRect.left) / (g_volumeRect.right - g_volumeRect.left), 0.0f, 1.0f);
                SetVolume(frac);
                return 0;
            }
            if (x >= g_progressRect.left && x <= g_progressRect.right &&
                y >= g_progressRect.top && y <= g_progressRect.bottom) {
                g_scrubbing = true; SetCapture(hwnd);
                MediaState st; { std::lock_guard<std::mutex> lock(g_mediaMutex); st = g_media; }
                if (st.durSec > 0) {
                    double frac = std::clamp((x - g_progressRect.left) / (g_progressRect.right - g_progressRect.left), 0.0f, 1.0f);
                    MediaAction(3, frac * st.durSec);
                }
                return 0;
            }
            if (!g_editing) return 0; // bloqueado: el clic en el fondo no hace nada
            g_dragging = true;
            g_dragOff = {x, y};
            SetCapture(hwnd);
            return 0;
        }
        case WM_LBUTTONUP:
            if (g_volDragging) { g_volDragging = false; ReleaseCapture(); }
            else if (g_scrubbing) { g_scrubbing = false; ReleaseCapture(); }
            else if (g_dragging) { g_dragging = false; ReleaseCapture(); SavePos(); }
            return 0;
        case WM_LBUTTONDBLCLK:
            MediaAction(0, 0);
            return 0;
    }
    return DefWindowProcW(hwnd, msg, wp, lp);
}
static LRESULT CALLBACK CtrlProc(HWND hwnd, UINT msg, WPARAM wp, LPARAM lp) {
    if (msg == WM_HOTKEY && wp == HOTKEY_EDIT) {
        g_editing = !g_editing;
        if (!g_editing) SavePos();
        g_lastSig.clear();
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
            MediaState st; { std::lock_guard<std::mutex> lock(g_mediaMutex); st = g_media; }
            if (st.title != g_animTitle) { g_animTitle = st.title; g_animStartMs = GetTickCount64(); }
            static int volTick = 0;
            if (++volTick >= 10) {
                volTick = 0;
                RefreshVolumeEndpoint();
                float v = g_volume;
                if (g_epVol && SUCCEEDED(g_epVol->GetMasterVolumeLevelScalar(&v)) && !g_volDragging)
                    g_volume = v;
            }
            Render(g_player); // en cada frame: el progreso, el marquee y pulsar/pasar el ratón lo necesitan
        }
        return 0;
    }
    if (msg == WM_APP + 1) { // ajustes cambiados
        LoadSettings();
        RegisterEditHotkey();
        if (g_player) {
            SetWindowPos(g_player, nullptr, g_posX, g_posY, g_set.width, g_set.height,
                SWP_NOZORDER | SWP_NOACTIVATE);
            g_lastSig.clear();
            Render(g_player);
        }
        return 0;
    }
    return DefWindowProcW(hwnd, msg, wp, lp);
}
static DWORD WINAPI WorkerThread(LPVOID) {
    CoInitializeEx(nullptr, COINIT_APARTMENTTHREADED);
    InitVolume();
    LoadSettings();
    LoadPos();
    HINSTANCE hi = GetModuleHandleW(nullptr);
    WNDCLASSW wc = {};
    wc.hInstance = hi;
    wc.lpfnWndProc = CtrlProc; wc.lpszClassName = kCtrlClass; RegisterClassW(&wc);
    wc.lpfnWndProc = PlayerProc; wc.lpszClassName = kPlayerClass;
    wc.style = CS_DBLCLKS;
    RegisterClassW(&wc);
    g_ctrl = CreateWindowExW(WS_EX_TOOLWINDOW, kCtrlClass, L"DesktopMusicCtrl", WS_POPUP, 0, 0, 0, 0, nullptr, nullptr, hi, nullptr);
    g_smtcThread = CreateThread(nullptr, 0, SmtcThread, nullptr, 0, nullptr);
    if (g_ctrl) {
        RegisterEditHotkey();
        SetTimer(g_ctrl, 1, 50, nullptr); // 20 fps bastan para el progreso/marquee; con 33 ms los mensajes del ratón se quedaban sin atender y salía el cursor de espera
        MSG msg;
        while (GetMessageW(&msg, nullptr, 0, 0) > 0) { TranslateMessage(&msg); DispatchMessageW(&msg); }
        KillTimer(g_ctrl, 1);
    }
    if (g_player) DestroyWindow(g_player);
    if (g_ctrl) DestroyWindow(g_ctrl);
    g_player = g_ctrl = nullptr;
    SafeRelease(g_thumbBmp);
    if (g_epVol) { g_epVol->Release(); g_epVol = nullptr; }
    SafeRelease(g_rt);
    SafeRelease(g_d2d);
    SafeRelease(g_dw);
    SafeRelease(g_wic);
    CoUninitialize();
    return 0;
}

static HANDLE g_thread = nullptr;
BOOL Wh_ModInit() {
    Wh_Log(L"Desktop Music Player init");
    g_stop = false;
    g_thread = CreateThread(nullptr, 0, WorkerThread, nullptr, 0, &g_threadId);
    return g_thread != nullptr;
}
void Wh_ModSettingsChanged() {
    if (g_ctrl && IsWindow(g_ctrl)) PostMessageW(g_ctrl, WM_APP + 1, 0, 0);
}
void Wh_ModUninit() {
    Wh_Log(L"Desktop Music Player uninit");
    g_stop = true;
    if (g_thread) {
        for (int i = 0; i < 50 && WaitForSingleObject(g_thread, 100) == WAIT_TIMEOUT; i++)
            PostThreadMessageW(g_threadId, WM_QUIT, 0, 0);
        CloseHandle(g_thread);
        g_thread = nullptr;
    }
    if (g_smtcThread) { WaitForSingleObject(g_smtcThread, 2000); CloseHandle(g_smtcThread); g_smtcThread = nullptr; }
}

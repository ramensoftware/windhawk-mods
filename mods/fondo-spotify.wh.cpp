// ==WindhawkMod==
// @id              fondo-spotify
// @name            Spotify Desktop Background
// @name:es-ES      Fondo Spotify
// @description     Shows animated album art, progress and synced lyrics on the desktop while Spotify plays
// @description:es-ES Al sonar Spotify muestra portada, progreso y letra animados sobre el escritorio.
// @version         2.8
// @author          Angel Escamilla
// @github          https://github.com/Angelescamilla26
// @include         windhawk.exe
// @compilerOptions -lgdi32 -lgdiplus -lole32 -loleaut32 -lruntimeobject -lshlwapi -lshell32 -luser32 -luuid -lmsimg32 -lwinmm -lbcrypt
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Spotify Desktop Background

While **Spotify desktop** is playing, this mod covers the desktop with a moving
background in the colors of the album cover, plus the cover itself, a progress
bar and synced lyrics. When nothing is playing, your normal wallpaper is shown
untouched.

![Normal theme](https://i.imgur.com/4LBKj5g.png)
![Alerts theme](https://i.imgur.com/gMnFftO.png)

## Features
- **Moving background:** soft color blobs taken from the cover that drift and
  pulse with the bass.
- **Cover card:** rounded cover with glow, title, artist, progress bar and an
  equalizer.
- **Synced lyrics** in two themes: *Normal* (scrolling, with the sung part
  highlighted) and *Simulated Windows alerts* (the lyrics appear as fake
  Windows Vista-style dialogs, at most 4 at a time, which freeze and fade out).
  The alerts are only drawn pictures, they are not real windows.
- **Song change animation:** the old card shrinks and slides out (starting a
  moment before the song ends) and the new one slides in with a small bounce,
  while the background colors blend into the new ones.
- **Effects that follow the rhythm:** the mod listens to the audio your PC
  plays and adapts the effects (bass hits, swaying with the beat, flashes, or
  slow movement for calm songs). It does not know the genre; it infers it from
  the sound, so it is only an approximation.
- **Saves resources:** it stops drawing while another window is in front, or
  the screen is locked, and resumes when you go back to the desktop. When Spotify
  is not playing it does not poll; it waits for Windows media events.

An AI model (u2netp, Apache 2.0, run locally with Windows ML) finds the main
figure on the cover so that it can be animated.

## How this mod differs from similar mods

There are other Windhawk mods that display music information or audio visualizations on the desktop. However, Spotify Desktop Background focuses on a different experience: turning the desktop itself into an animated visual extension of the music playing in Spotify.

- **Compared with Desktop Audio Visualizer Plus:** That mod provides an audio visualizer with features such as lyrics, album artwork, and audio-reactive elements. Spotify Desktop Background instead focuses on a full-desktop animated background generated from the current album artwork. It can also use an AI model to detect and animate the main figure on the cover, blend visual elements between tracks, and adapt its effects to the music's rhythm.

- **Compared with SMTC Now Playing Desktop Widgets:** That mod displays now-playing information through desktop widgets. Spotify Desktop Background is not a conventional information widget. It creates a full-desktop visual experience, combining animated album artwork, background effects, song transitions, audio-reactive animations, and synchronized lyrics in two different visual themes.

The goal is not to replace general-purpose audio visualizers or now-playing widgets. It is to provide a Spotify-focused desktop experience in which the album artwork, lyrics, and music-reactive effects work together as one continuous visual presentation.

## Audio
The equalizer and the rhythm effects read the audio that your PC outputs
(WASAPI loopback). Nothing is recorded, stored or sent anywhere.


## Internet connections

This mod makes external connections only for the optional AI model download and synchronized lyrics. Both features can be disabled through the mod settings.

- **AI model** (setting `ia`, "Use AI to animate the figure on the cover"): When AI-based figure animation is enabled and the model is not already available locally, the mod downloads the u2netp model (approximately 4.5 MB) from the [rembg GitHub release](https://github.com/danielgatis/rembg/releases/tag/v0.0.0). The model is stored in the mod's storage folder and runs locally using Windows ML. No album artwork, audio, or personal files are uploaded to the model provider. The download request is the only information sent to the hosting service. The downloaded file is checked against a pinned SHA-256 hash before it is accepted and loaded. A file that fails validation is rejected.

- **Lyrics** (setting `letra`, "Show lyrics"): For each track, the mod queries [LRCLIB](https://lrclib.net) using the track title, artist name, and duration to find synchronized lyrics. The album name, audio, and personal files are not sent. Lyrics retrieval runs asynchronously so that the network request does not need to run directly in the visual rendering loop.

Disabling `ia` or `animacion` prevents the AI model download. Disabling `letra` prevents LRCLIB requests.

The mod does not continuously upload or stream user data to either service. These connections are used only for the specific features described above.

## Notes
- It only reads Spotify desktop (Windows media session).
- Use the "Fill" wallpaper fit. Do not combine it with other animated
  wallpaper mods.
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- tema: normal
  $name: Lyrics theme
  $name:es-ES: Tema de la letra
  $options:
  - normal: Normal (scrolling lyrics)
  - alertas: Simulated Windows alerts
  $options:es-ES:
  - normal: Normal (letra con desplazamiento)
  - alertas: Alertas de Windows simuladas
- fondoVivo: true
  $name: Moving background
  $name:es-ES: Fondo en movimiento
- transicion: true
  $name: Animation when the song changes (needs the moving background)
  $name:es-ES: Animación al cambiar de canción (necesita fondo en movimiento)
- ritmo: true
  $name: Effects that follow the rhythm of the song
  $name:es-ES: Efectos según el ritmo de la canción
- ia: true
  $name: Use AI to animate the figure on the cover
  $name:es-ES: Usar IA para animar la figura de la portada
- umbral: 35
  $name: Figure detection sensitivity (10 to 90)
  $name:es-ES: Sensibilidad de la detección de la figura (10 a 90)
- letra: true
  $name: Show lyrics
  $name:es-ES: Mostrar letra de la canción
- desfase: 0
  $name: Lyrics offset (ms)
  $name:es-ES: Ajuste de la letra (ms)
  $description: Positive shows the lyrics earlier, negative later.
  $description:es-ES: Positivo adelanta la letra, negativo la atrasa.
- animacion: true
  $name: Animations and transitions
  $name:es-ES: Animaciones y transiciones
- barra: true
  $name: Progress bar
  $name:es-ES: Barra de progreso
- logo: false
  $name: Crop the Spotify strip from the cover
  $name:es-ES: Recortar la franja de Spotify en la portada
*/
// ==/WindhawkModSettings==

#include <windows.h>
#include <shlwapi.h>
#include <shobjidl.h>
#include <mmsystem.h>
#include <mmdeviceapi.h>
#include <audioclient.h>
#include <bcrypt.h>

#include <algorithm>
#include <array>
#include <complex>
#include <atomic>
#include <cmath>
#include <cwctype>
#include <future>
#include <map>
#include <memory>
#include <mutex>
#include <string>
#include <thread>
#include <vector>

#include <gdiplus.h>

#include <winrt/Windows.AI.MachineLearning.h>
#include <winrt/Windows.Data.Json.h>
#include <winrt/Windows.Foundation.Collections.h>
#include <winrt/Windows.Foundation.h>
#include <winrt/Windows.Media.Control.h>
#include <winrt/Windows.Storage.Streams.h>

namespace gp = Gdiplus;
namespace ml = winrt::Windows::AI::MachineLearning;
namespace mc = winrt::Windows::Media::Control;
namespace js = winrt::Windows::Data::Json;
namespace st = winrt::Windows::Storage::Streams;

constexpr int kN = 320;  // entrada del modelo
constexpr ULONGLONG kTam = 4574861;
constexpr PCWSTR kUrl =
    L"https://github.com/danielgatis/rembg/releases/download/v0.0.0/u2netp.onnx";
constexpr PCWSTR kClase = L"FondoAsciiSpotify_" WH_MOD_ID;

struct Cfg {
    int umbral = 35, desfase = 0;
    bool ritmo = true, transicion = true, fondoVivo = true, alertas = false, ia = true, letra = true, logo = false,
         animacion = true, barra = true;
};

// Imagen en memoria donde se dibuja cada cuadro.
struct Lienzo {
    int w, h;
    HDC dc = nullptr;
    HBITMAP bm = nullptr;
    HGDIOBJ old = nullptr;
    uint32_t* px = nullptr;

    Lienzo(int an, int al) : w(an), h(al) {
        BITMAPINFO bi{};
        bi.bmiHeader.biSize = sizeof(bi.bmiHeader);
        bi.bmiHeader.biWidth = w;
        bi.bmiHeader.biHeight = -h;
        bi.bmiHeader.biPlanes = 1;
        bi.bmiHeader.biBitCount = 32;
        dc = CreateCompatibleDC(nullptr);
        bm = CreateDIBSection(dc, &bi, DIB_RGB_COLORS, (void**)&px, nullptr, 0);
        if (bm) {
            old = SelectObject(dc, bm);
        }
    }
    ~Lienzo() {
        if (old) SelectObject(dc, old);
        if (bm) DeleteObject(bm);
        if (dc) DeleteDC(dc);
    }
    Lienzo(const Lienzo&) = delete;
    bool ok() const { return dc && bm && px; }
};
using PL = std::shared_ptr<Lienzo>;
using Masc = std::shared_ptr<std::vector<float>>;

struct Verso {
    double t;
    std::wstring s;
};

// Ventana de alerta simulada que muestra un verso.
struct Alerta {
    int k;  // verso
    double nac, mue;  // nacimiento y muerte (s); mue < 0: sigue viva
    float r1, r2;  // posicion al azar
    int icono, botones;
    int id = 0;
};

// Imagen ya dibujada de una alerta (se reutiliza entre cuadros).
struct EntAlerta {
    std::wstring txt;
    float u = 0, an = 0, al = 0;
    int est = -1;
    std::shared_ptr<gp::Bitmap> bmp;
};

struct Pista {
    bool sonando = false;
    std::wstring titulo, artista, album;
    double raw = 0, edad = 0, dur = 0;  // datos de tiempo de Spotify
    long long sello = 0;
    std::vector<uint8_t> arte;
};

struct Vista {
    HWND hw;
    RECT rc;  // monitor, coordenadas de pantalla
};

// Posiciones de la portada y la letra, y color sacado de la portada.
struct Geo {
    int x = 0, y = 0, lado = 0, yBarra = 0;
    float xLetra = 0;
    COLORREF acento = RGB(235, 235, 240);
    std::shared_ptr<gp::Bitmap> capa;  // lo que se mueve sobre la portada
    float zoom = 0.03f;
    std::array<COLORREF, 4> pal{RGB(70, 70, 100), RGB(100, 70, 110),
                                RGB(60, 100, 110), RGB(30, 30, 40)};
};

struct Fila {
    std::wstring s;
    float an;
};
using Bloques = std::vector<std::vector<Fila>>;  // filas de cada verso

struct Cache {
    PL base, cuadro, tmp;
    unsigned ver = 0, verL = 0;
    Geo geo;
    Bloques filas;
    double foco = 0;  // verso centrado (con decimales mientras se mueve)
    int linea = -9;
    bool sucio = true;
    PL fg;                 // paneles y portada con transparencia
    RECT fgR[2]{};         // donde hay algo en esa capa
    PL peq;                // lienzo chico del fondo en movimiento
    PL pp[2];              // dos cuadros que se alternan
    int ppi = 0;
    std::map<int, EntAlerta> ent;
    PL papelC;             // fondo de escritorio ya cargado
    std::wstring papelRuta;
    PL fgViejo;            // tarjeta de la cancion anterior
    RECT fgRViejo[2]{};
    std::array<COLORREF, 4> palViejo{};
};

std::mutex g_mx;
Cfg g_cfg;
std::vector<Vista> g_vistas;
std::map<HWND, PL> g_cuadros;
std::atomic<unsigned> g_gen{1};
std::atomic<bool> g_fin{false};
HANDLE g_evFin, g_evListo, g_evDespierta;
std::atomic<bool> g_sesCambio{false}, g_cerrando{false};
HWINEVENTHOOK g_hook1, g_hook2;
HWND g_hwSis;
UINT g_msgTaskbar;
std::thread g_hiloUi, g_hiloTrab;
DWORD g_tidUi;
ULONG_PTR g_gdip;
gp::FontFamily* g_ff = nullptr;  // se crea una sola vez en el hilo de trabajo
bool g_es = false;  // el idioma de Windows es espanol

// Texto en el idioma de Windows (espanol o ingles).
PCWSTR T(PCWSTR es, PCWSTR en) { return g_es ? es : en; }

// ---------------------------------------------------------------- utilidades

std::wstring Minus(std::wstring s) {
    for (auto& c : s) c = towlower(c);
    return s;
}

std::wstring Codificar(const std::wstring& s) {
    std::string u = winrt::to_string(s);
    std::wstring r;
    for (unsigned char c : u) {
        if (isalnum(c) || c == '-' || c == '_' || c == '.' || c == '~') {
            r += (wchar_t)c;
        } else {
            WCHAR b[4];
            wsprintfW(b, L"%%%02X", c);
            r += b;
        }
    }
    return r;
}

ULONGLONG TamArchivo(const std::wstring& p) {
    WIN32_FILE_ATTRIBUTE_DATA a{};
    if (!GetFileAttributesExW(p.c_str(), GetFileExInfoStandard, &a)) return 0;
    return ((ULONGLONG)a.nFileSizeHigh << 32) | a.nFileSizeLow;
}

// ------------------------------------------------------------------- modelo

// Convierte la salida del modelo en figura/no figura y rellena los huecos.
Masc Recortar(const std::vector<float>& a, float lim) {
    auto m = std::make_shared<std::vector<float>>(kN * kN, 0.0f);
    auto [mn, mx] = std::minmax_element(a.begin(), a.end());
    float base = *mn, r = *mx - *mn;
    if (*mx < 0.3f || r < 1e-4f) return m;  // no hay figura clara

    std::vector<uint8_t> fuera(kN * kN, 0);
    std::vector<int> pila;
    auto meter = [&](int i) {
        if (!fuera[i] && (a[i] - base) / r <= lim) {
            fuera[i] = 1;
            pila.push_back(i);
        }
    };
    for (int i = 0; i < kN; i++) {
        meter(i);
        meter((kN - 1) * kN + i);
        meter(i * kN);
        meter(i * kN + kN - 1);
    }
    while (!pila.empty()) {
        int i = pila.back();
        pila.pop_back();
        if (i % kN > 0) meter(i - 1);
        if (i % kN < kN - 1) meter(i + 1);
        if (i >= kN) meter(i - kN);
        if (i < kN * (kN - 1)) meter(i + kN);
    }
    for (int i = 0; i < kN * kN; i++) (*m)[i] = fuera[i] ? 0.0f : 1.0f;
    return m;
}

// SHA-256 del modelo u2netp.onnx (se comprueba tras la descarga y antes de
// cada carga).
constexpr BYTE kHash[32] = {0x30, 0x9c, 0x84, 0x69, 0x25, 0x8d, 0xda, 0x74, 0x27, 0x93, 0xdc, 0xe0, 0xeb, 0xea, 0x8e, 0x6d, 0xd3, 0x93, 0x17, 0x4f, 0x89, 0x93, 0x47, 0x33, 0xec, 0xc8, 0xb1, 0x4c, 0x76, 0xf4, 0xdd, 0xd8};

bool HashModeloOk(const std::wstring& ruta) {
    HANDLE f = CreateFileW(ruta.c_str(), GENERIC_READ, FILE_SHARE_READ, nullptr,
                           OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, nullptr);
    if (f == INVALID_HANDLE_VALUE) return false;
    LARGE_INTEGER sz{};
    std::vector<BYTE> datos;
    bool ok = GetFileSizeEx(f, &sz) && sz.QuadPart == (LONGLONG)kTam;
    if (ok) {
        datos.resize((size_t)sz.QuadPart);
        DWORD leidos = 0;
        ok = ReadFile(f, datos.data(), (DWORD)datos.size(), &leidos, nullptr) &&
             leidos == datos.size();
    }
    CloseHandle(f);
    if (!ok) return false;
    BCRYPT_ALG_HANDLE alg = nullptr;
    BCRYPT_HASH_HANDLE hh = nullptr;
    BYTE h[32] = {};
    ok = BCryptOpenAlgorithmProvider(&alg, BCRYPT_SHA256_ALGORITHM, nullptr, 0) == 0 &&
         BCryptCreateHash(alg, &hh, nullptr, 0, nullptr, 0, 0) == 0 &&
         BCryptHashData(hh, datos.data(), (ULONG)datos.size(), 0) == 0 &&
         BCryptFinishHash(hh, h, sizeof(h), 0) == 0;
    if (hh) BCryptDestroyHash(hh);
    if (alg) BCryptCloseAlgorithmProvider(alg, 0);
    return ok && memcmp(h, kHash, sizeof(h)) == 0;
}

struct Modelo {
    ml::LearningModelSession ses{nullptr};
    winrt::hstring ent, sal;
    ULONGLONG sigIntento = 0;

    bool Cargar() {
        if (ses) return true;
        if (GetTickCount64() < sigIntento) return false;
        sigIntento = GetTickCount64() + 60000;

        WCHAR dir[MAX_PATH];
        if (!Wh_GetModStoragePath(dir, ARRAYSIZE(dir))) return false;
        CreateDirectoryW(dir, nullptr);
        std::wstring ruta = std::wstring(dir) + L"\\u2netp.onnx";

        if (!HashModeloOk(ruta)) {  // no esta, o no es el archivo esperado
            std::wstring tmp = ruta + L".tmp";
            DeleteFileW(tmp.c_str());
            WH_GET_URL_CONTENT_OPTIONS op{};
            op.optionsSize = sizeof(op);
            op.targetFilePath = tmp.c_str();
            const WH_URL_CONTENT* r = Wh_GetUrlContent(kUrl, &op);
            bool bien = r && r->statusCode == 200 && HashModeloOk(tmp);
            if (r) Wh_FreeUrlContent(r);
            if (!bien || !MoveFileExW(tmp.c_str(), ruta.c_str(),
                                      MOVEFILE_REPLACE_EXISTING)) {
                DeleteFileW(tmp.c_str());
                Wh_Log(L"Could not download a valid model");
                return false;
            }
        }

        try {
            auto m = ml::LearningModel::LoadFromFilePath(ruta);
            ent = m.InputFeatures().GetAt(0).Name();
            sal = m.OutputFeatures().GetAt(0).Name();
            ses = ml::LearningModelSession(
                m, ml::LearningModelDevice(ml::LearningModelDeviceKind::Cpu));
            return true;
        } catch (winrt::hresult_error const& e) {
            Wh_Log(L"Windows ML: %s", e.message().c_str());
            return false;
        }
    }

    // Pasa una imagen de kN x kN por el modelo.
    std::vector<float> Inferir(const Lienzo& p) {
        GdiFlush();
        int top = 1;
        for (int i = 0; i < kN * kN; i++) {
            uint32_t c = p.px[i];
            top = std::max({top, (int)(c & 255), (int)((c >> 8) & 255),
                            (int)((c >> 16) & 255)});
        }
        static const float med[3] = {0.485f, 0.456f, 0.406f};
        static const float des[3] = {0.229f, 0.224f, 0.225f};
        std::vector<float> v(3 * kN * kN);
        for (int i = 0; i < kN * kN; i++) {
            for (int k = 0; k < 3; k++) {
                float a = ((p.px[i] >> (16 - 8 * k)) & 255) / (float)top;
                v[k * kN * kN + i] = (a - med[k]) / des[k];
            }
        }
        auto t = ml::TensorFloat::CreateFromArray(
            std::vector<int64_t>{1, 3, kN, kN},
            winrt::array_view<float const>(v));
        ml::LearningModelBinding b(ses);
        b.Bind(ent, t);
        auto res = ses.Evaluate(b, L"");
        auto view =
            res.Outputs().Lookup(sal).as<ml::TensorFloat>().GetAsVectorView();
        std::vector<float> m(kN * kN);
        view.GetMany(0, winrt::array_view<float>(m));
        return m;
    }

    // Mascara de kN x kN (1 = figura) de la imagen.
    Masc Detectar(const Lienzo& o, float lim) {
        if (!Cargar()) return nullptr;
        try {
            Lienzo p(kN, kN);
            if (!p.ok()) return nullptr;
            SetStretchBltMode(p.dc, HALFTONE);
            SetBrushOrgEx(p.dc, 0, 0, nullptr);
            StretchBlt(p.dc, 0, 0, kN, kN, o.dc, 0, 0, o.w, o.h, SRCCOPY);
            return Recortar(Inferir(p), lim);
        } catch (winrt::hresult_error const& e) {
            Wh_Log(L"Windows ML: %s", e.message().c_str());
            return nullptr;
        }
    }
};

// Recorta la portada segun la mascara, para moverla aparte.
std::shared_ptr<gp::Bitmap> CapaFigura(const Lienzo& p,
                                       const std::vector<float>& m) {
    int n = p.w;
    std::shared_ptr<gp::Bitmap> b(new gp::Bitmap(n, n, PixelFormat32bppARGB));
    gp::BitmapData d;
    gp::Rect r(0, 0, n, n);
    if (n < 2 || b->LockBits(&r, gp::ImageLockModeWrite, PixelFormat32bppARGB,
                             &d) != gp::Ok) {
        return nullptr;
    }
    for (int y = 0; y < n; y++) {
        auto* o = (uint32_t*)((BYTE*)d.Scan0 + (ptrdiff_t)y * d.Stride);
        float fy = y * (kN - 1.0f) / (n - 1);
        int y0 = (int)fy, y1 = std::min(y0 + 1, kN - 1);
        for (int x = 0; x < n; x++) {
            float fx = x * (kN - 1.0f) / (n - 1);
            int x0 = (int)fx, x1 = std::min(x0 + 1, kN - 1);
            float wx = fx - x0, wy = fy - y0;
            float a = (m[y0 * kN + x0] * (1 - wx) + m[y0 * kN + x1] * wx) *
                          (1 - wy) +
                      (m[y1 * kN + x0] * (1 - wx) + m[y1 * kN + x1] * wx) * wy;
            o[x] = (p.px[y * n + x] & 0xFFFFFF) |
                   ((uint32_t)(std::clamp(a, 0.0f, 1.0f) * 255) << 24);
        }
    }
    b->UnlockBits(&d);
    return b;
}

// -------------------------------------------------------------------- audio

using Niveles = std::array<float, 7>;

// Escucha lo que suena en la PC y lo reparte en 7 bandas, de grave a agudo.
struct Audio {
    static constexpr int kF = 2048;  // muestras por analisis
    winrt::com_ptr<IAudioClient> cli;
    winrt::com_ptr<IAudioCaptureClient> cap;
    std::vector<float> buf = std::vector<float>(kF, 0.0f);
    Niveles niv{};
    float tope = -20;  // ganancia automatica, en dB
    ULONGLONG ultimo = 0, sig = 0;

    // Ritmo, deducido del propio sonido (no se conoce el genero).
    float graves = 0.35f, brillo = 0.1f, energia = 0.4f, bpm = 0, conf = 0,
          pulso = 0;
    double fase = 0, edad = 0, tKick = 0, ultAn = 0;
    float bajoAnt = 0, bajoMedia = 0, flujoMedia = 0;
    std::vector<double> ivs;  // tiempos entre golpes de bombo

    void Reiniciar() {
        graves = 0.35f, brillo = 0.1f, energia = 0.4f;
        bpm = conf = pulso = 0;
        fase = edad = tKick = 0;
        bajoAnt = bajoMedia = flujoMedia = 0;
        ivs.clear();
    }

    void Cerrar() {
        if (cli) cli->Stop();
        cap = nullptr;
        cli = nullptr;
        niv = {};
    }
    ~Audio() { Cerrar(); }

    bool Abrir() {
        winrt::com_ptr<IMMDeviceEnumerator> en;
        winrt::com_ptr<IMMDevice> dev;
        // Mono, flotante, 48 kHz: Windows hace la conversion.
        WAVEFORMATEX f{3, 1, 48000, 48000 * 4, 4, 32, 0};
        DWORD op = AUDCLNT_STREAMFLAGS_LOOPBACK | 0x80000000 | 0x08000000;
        bool bien =
            SUCCEEDED(CoCreateInstance(__uuidof(MMDeviceEnumerator), nullptr,
                                       CLSCTX_ALL,
                                       __uuidof(IMMDeviceEnumerator),
                                       en.put_void())) &&
            SUCCEEDED(en->GetDefaultAudioEndpoint(eRender, eConsole,
                                                  dev.put())) &&
            SUCCEEDED(dev->Activate(__uuidof(IAudioClient), CLSCTX_ALL, nullptr,
                                    cli.put_void())) &&
            SUCCEEDED(cli->Initialize(AUDCLNT_SHAREMODE_SHARED, op, 5000000, 0,
                                      &f, nullptr)) &&
            SUCCEEDED(cli->GetService(__uuidof(IAudioCaptureClient),
                                      cap.put_void())) &&
            SUCCEEDED(cli->Start());
        if (!bien) Cerrar();
        ultimo = GetTickCount64();
        return bien;
    }

    void Leer() {
        ULONGLONG t = GetTickCount64();
        if (!cli) {
            if (t < sig) return;
            sig = t + 3000;
            if (!Abrir()) return;
        }
        UINT32 n = 0;
        HRESULT hr = cap->GetNextPacketSize(&n);
        while (SUCCEEDED(hr) && n) {
            BYTE* d;
            UINT32 cuantas;
            DWORD fl;
            hr = cap->GetBuffer(&d, &cuantas, &fl, nullptr, nullptr);
            if (FAILED(hr)) break;
            const float* m = (const float*)d;
            for (UINT32 i = 0; i < cuantas; i++) {
                buf.push_back(fl & AUDCLNT_BUFFERFLAGS_SILENT ? 0 : m[i]);
            }
            cap->ReleaseBuffer(cuantas);
            ultimo = t;
            hr = cap->GetNextPacketSize(&n);
        }
        buf.erase(buf.begin(), buf.end() - kF);
        // Sin datos un rato: silencio, o cambio la salida de audio.
        if (FAILED(hr) || t - ultimo > 3000) {
            Cerrar();
            return;
        }
        if (t - ultimo > 200) std::fill(buf.begin(), buf.end(), 0.0f);
        Analizar();
    }

    void Analizar() {
        constexpr float kPi = 3.14159265f;
        double ahora = GetTickCount64() / 1000.0;
        double dt = std::clamp(ahora - ultAn, 0.001, 0.2);
        ultAn = ahora;
        std::vector<std::complex<float>> a(kF);
        for (int i = 0; i < kF; i++) {
            a[i] = buf[i] * (0.5f - 0.5f * std::cos(2 * kPi * i / (kF - 1)));
        }
        for (int i = 1, j = 0; i < kF; i++) {  // FFT
            int bit = kF >> 1;
            for (; j & bit; bit >>= 1) j ^= bit;
            j ^= bit;
            if (i < j) std::swap(a[i], a[j]);
        }
        for (int len = 2; len <= kF; len <<= 1) {
            auto paso = std::polar(1.0f, -2 * kPi / len);
            for (int i = 0; i < kF; i += len) {
                std::complex<float> w(1);
                for (int j = 0; j < len / 2; j++, w *= paso) {
                    auto u = a[i + j], v = a[i + j + len / 2] * w;
                    a[i + j] = u + v;
                    a[i + j + len / 2] = u - v;
                }
            }
        }
        static const int lim[8] = {2, 6, 14, 30, 70, 160, 360, 700};
        float db[7], suma[7], mayor = -100;
        for (int k = 0; k < 7; k++) {
            float m = 0, sm = 0;
            for (int i = lim[k]; i < lim[k + 1]; i++) {
                float v = std::abs(a[i]);
                m = std::max(m, v);
                sm += v;
            }
            suma[k] = sm;
            // Los agudos traen menos energia: se compensan.
            db[k] = 20 * std::log10(m * 4 / kF + 1e-6f) + k * 3;
            mayor = std::max(mayor, db[k]);
        }
        tope = std::max({mayor, tope - 0.3f, -40.0f});
        // Las canciones suaves bajan mas despacio, las percusivas mas rapido.
        float caida = 0.72f + 0.16f * (1 - energia);
        for (int k = 0; k < 7; k++) {
            float v = std::clamp((db[k] - tope + 30) / 30, 0.0f, 1.0f);
            niv[k] = std::max(v, niv[k] * caida);
        }

        // ---- ritmo
        float total = 1e-6f;
        for (int k = 0; k < 7; k++) total += suma[k];
        float bajo = suma[0] + suma[1];
        float en = 0;
        for (int k = 0; k < 7; k++) en += niv[k];
        en /= 7;
        edad += dt;
        float kk = (float)(1 - std::exp(-dt / std::min(6.0, 0.6 + edad * 0.5)));
        graves += (bajo / total - graves) * kk;
        brillo += ((suma[5] + suma[6]) / total - brillo) * kk;
        energia += (en - energia) * kk;

        // Golpe de bombo: subida brusca en los graves.
        float flujo = std::max(0.0f, bajo - bajoAnt);
        bajoAnt = bajo;
        bajoMedia += (bajo - bajoMedia) * (float)(1 - std::exp(-dt / 1.0));
        flujoMedia += (flujo - flujoMedia) * (float)(1 - std::exp(-dt / 1.5));
        pulso *= (float)std::exp(-dt / 0.14);
        if (bajoMedia > 5 && ahora - tKick > 0.22 &&
            flujo > 1.6f * flujoMedia && flujo > 0.12f * bajoMedia) {
            double iv = ahora - tKick;
            tKick = ahora;
            pulso = 1;
            if (iv < 1.1) {
                ivs.push_back(iv);
                if (ivs.size() > 12) ivs.erase(ivs.begin());
            }
            double fr = fase - std::floor(fase);  // engancha el compas al golpe
            fase += 0.25 * (fr < 0.5 ? -fr : 1 - fr);
        }
        if (ivs.size() >= 5) {
            std::vector<double> v = ivs;
            std::sort(v.begin(), v.end());
            double med = v[v.size() / 2];
            int cerca = 0;
            for (double x : v) cerca += std::fabs(x - med) < 0.14 * med;
            conf = (float)cerca / v.size();
            double b = 60 / med;
            while (b > 175) b /= 2;
            while (b < 70) b *= 2;
            bpm = (float)b;
        } else {
            conf *= 0.99f;
        }
        if (ahora - tKick > 2.5) conf *= 0.97f;
        if (bpm > 0) fase += dt * bpm / 60.0;  // en tiempos (beats)
    }
};

// Como se mueve todo segun el ritmo de la cancion. Con valores en cero,
// los efectos quedan como siempre.
struct Perfil {
    float vel = 1;      // velocidad del fondo
    float golpe = 0;    // fuerza de los golpes de graves (bombo)
    float vaiven = 0;   // balanceo al compas
    float chispa = 0;   // destellos (musica rapida y fuerte)
    float calma = 0;    // cancion suave
    float pulso = 0;    // golpe de este instante (1 -> 0)
    double fase = 0;    // tiempos transcurridos
    double tBg = 0;     // reloj propio del fondo (corre segun vel)
};

void ActualizarPerfil(Perfil& p, const Audio& a, double dt) {
    auto lim = [](float x) { return std::clamp(x, 0.0f, 1.0f); };
    float golpe = lim((a.graves - 0.30f) / 0.25f) * (0.4f + 0.6f * a.conf);
    float vaiven = lim(a.conf * 1.3f - 0.2f) * (1 - 0.7f * golpe) *
                   ((a.bpm >= 80 && a.bpm <= 150) ? 1.0f : 0.5f);
    float chispa = lim((a.bpm - 112) / 35.0f) * lim((a.energia - 0.3f) / 0.3f);
    float calma = lim((0.45f - a.energia) / 0.3f);
    float vel = 0.6f + (a.bpm > 0 ? 1.2f * lim((a.bpm - 70) / 70.0f) : 0.3f) +
                0.3f * a.energia - 0.2f * calma;
    float k = (float)(1 - std::exp(-dt / 1.5));
    p.golpe += (golpe - p.golpe) * k;
    p.vaiven += (vaiven - p.vaiven) * k;
    p.chispa += (chispa - p.chispa) * k;
    p.calma += (calma - p.calma) * k;
    p.vel += (vel - p.vel) * k;
    p.pulso = a.pulso;
    p.fase = a.fase;
    p.tBg += dt * p.vel;
}

// ------------------------------------------------------------------- dibujo

// Dibuja una imagen llenando el rectangulo (recorta lo que sobra).
void Llenar(gp::Graphics& g, gp::Image& im, const gp::RectF& d,
            const gp::RectF* parte = nullptr) {
    gp::RectF o = parte ? *parte
                        : gp::RectF(0, 0, (float)im.GetWidth(),
                                    (float)im.GetHeight());
    float e = std::max(d.Width / o.Width, d.Height / o.Height);
    float an = d.Width / e, al = d.Height / e;
    gp::ImageAttributes at;
    at.SetWrapMode(gp::WrapModeTileFlipXY);
    g.DrawImage(&im, d, o.X + (o.Width - an) / 2, o.Y + (o.Height - al) / 2,
                an, al, gp::UnitPixel, &at);
}

void Redondo(gp::GraphicsPath& p, const gp::RectF& r, float rad) {
    float d = rad * 2, x2 = r.X + r.Width - d, y2 = r.Y + r.Height - d;
    p.AddArc(r.X, r.Y, d, d, 180.0f, 90.0f);
    p.AddArc(x2, r.Y, d, d, 270.0f, 90.0f);
    p.AddArc(x2, y2, d, d, 0.0f, 90.0f);
    p.AddArc(r.X, y2, d, d, 90.0f, 90.0f);
    p.CloseFigure();
}

void Caja(gp::Graphics& g, const gp::RectF& r, float rad, const gp::Color& c) {
    gp::GraphicsPath p;
    Redondo(p, r, rad);
    gp::SolidBrush b(c);
    g.FillPath(&b, &p);
}

gp::Color Tinta(COLORREF c, BYTE a) {
    return gp::Color(a, GetRValue(c), GetGValue(c), GetBValue(c));
}

// Panel de cristal: lo de atras desenfocado, oscurecido y con borde fino.
void Cristal(gp::Graphics& g, const Lienzo& borroso, const gp::RectF& r,
             float rad, bool translucido = false) {
    gp::GraphicsPath p;
    Redondo(p, r, rad);
    if (!translucido) {  // con fondo fijo: lo de atras desenfocado
        gp::Bitmap b(borroso.w, borroso.h, borroso.w * 4, PixelFormat32bppRGB,
                     (BYTE*)borroso.px);
        gp::TextureBrush tex(&b);
        g.FillPath(&tex, &p);
    }
    gp::SolidBrush velo(gp::Color(translucido ? 150 : 140, 10, 10, 16));
    g.FillPath(&velo, &p);
    gp::Pen borde(gp::Color(45, 255, 255, 255), 1.5f);
    g.DrawPath(&borde, &p);
}

// Escribe texto y devuelve la altura usada. Con pinta=false solo mide.
float Texto(gp::Graphics& g, const std::wstring& s, float x, float y, float an,
            float tam, BYTE alfa,
            gp::StringAlignment al = gp::StringAlignmentNear,
            COLORREF col = RGB(255, 255, 255), bool pinta = true) {
    const gp::FontFamily& ff = *g_ff;
    gp::Font f(&ff, tam, gp::FontStyleBold, gp::UnitPixel);
    gp::StringFormat fmt;
    fmt.SetTrimming(gp::StringTrimmingEllipsisWord);
    fmt.SetAlignment(al);
    gp::RectF caja(x, y, an, tam * 2.8f), usado;
    g.MeasureString(s.c_str(), -1, &f, caja, &fmt, &usado);
    if (pinta) {
        gp::SolidBrush sombra(gp::Color((BYTE)(alfa / 2), 0, 0, 0));
        gp::SolidBrush br(Tinta(col, alfa));
        gp::RectF s2(x + 2, y + 2, an, tam * 2.8f);
        g.DrawString(s.c_str(), -1, &f, s2, &fmt, &sombra);
        g.DrawString(s.c_str(), -1, &f, caja, &fmt, &br);
    }
    return usado.Height;
}

PL DibujarEscritorio(int w, int h, const std::wstring& ruta, COLORREF color) {
    auto l = std::make_shared<Lienzo>(w, h);
    if (!l->ok()) return nullptr;
    {
        gp::Graphics g(l->dc);
        g.Clear(Tinta(color, 255));
        g.SetInterpolationMode(gp::InterpolationModeHighQualityBicubic);
        if (!ruta.empty()) {
            gp::Image im(ruta.c_str());
            if (im.GetLastStatus() == gp::Ok && im.GetWidth()) {
                Llenar(g, im, gp::RectF(0, 0, (float)w, (float)h));
            }
        }
    }
    GdiFlush();
    return l;
}

// Color mas vivo de la portada, aclarado para que se lea sobre el fondo.
COLORREF Acento(gp::Bitmap& b) {
    double peso[12] = {}, sr[12] = {}, sg[12] = {}, sb[12] = {};
    for (UINT y = 0; y < b.GetHeight(); y++) {
        for (UINT x = 0; x < b.GetWidth(); x++) {
            gp::Color c;
            b.GetPixel(x, y, &c);
            int r = c.GetR(), g = c.GetG(), a = c.GetB();
            int mx = std::max({r, g, a}), mn = std::min({r, g, a});
            if (mx < 50 || mx - mn < 30) continue;  // grises y negros
            double d = mx - mn;
            double h = mx == r   ? std::fmod((g - a) / d + 6, 6)
                       : mx == g ? (a - r) / d + 2
                                 : (r - g) / d + 4;
            int k = (int)(h * 2) % 12;
            double q = d / mx * mx / 255;
            peso[k] += q, sr[k] += r * q, sg[k] += g * q, sb[k] += a * q;
        }
    }
    int k = (int)(std::max_element(peso, peso + 12) - peso);
    if (peso[k] < 4) return RGB(235, 235, 240);  // portada sin color
    double r = sr[k] / peso[k], g = sg[k] / peso[k], a = sb[k] / peso[k];
    double e = 255 / std::max({r, g, a, 1.0});
    auto claro = [&](double v) { return (int)(v * e * 0.75 + 255 * 0.25); };
    return RGB(claro(r), claro(g), claro(a));
}

// Cuatro colores de la portada para el fondo en movimiento.
std::array<COLORREF, 4> Paleta(gp::Bitmap& b, COLORREF acento) {
    double peso[12] = {}, sr[12] = {}, sg[12] = {}, sb[12] = {};
    double tr = 0, tg = 0, tb = 0;
    int n = 0;
    for (UINT y = 0; y < b.GetHeight(); y++) {
        for (UINT x = 0; x < b.GetWidth(); x++) {
            gp::Color c;
            b.GetPixel(x, y, &c);
            int r = c.GetR(), g = c.GetG(), a = c.GetB();
            tr += r, tg += g, tb += a, n++;
            int mx = std::max({r, g, a}), mn = std::min({r, g, a});
            if (mx < 50 || mx - mn < 30) continue;
            double d = mx - mn;
            double h = mx == r   ? std::fmod((g - a) / d + 6, 6)
                       : mx == g ? (a - r) / d + 2
                                 : (r - g) / d + 4;
            int k = (int)(h * 2) % 12;
            double q = d / mx * mx / 255;
            peso[k] += q, sr[k] += r * q, sg[k] += g * q, sb[k] += a * q;
        }
    }
    int ord[12];
    for (int i = 0; i < 12; i++) ord[i] = i;
    std::sort(ord, ord + 12, [&](int x, int y) { return peso[x] > peso[y]; });
    COLORREF media = n ? RGB((int)(tr / n), (int)(tg / n), (int)(tb / n))
                       : RGB(30, 30, 40);
    auto bin = [&](int k, COLORREF falta) -> COLORREF {
        int i = ord[k];
        if (peso[i] < 3) return falta;
        double r = sr[i] / peso[i], g = sg[i] / peso[i], a = sb[i] / peso[i];
        double e = 220 / std::max({r, g, a, 1.0});
        return RGB(std::min(255, (int)(r * e)), std::min(255, (int)(g * e)),
                   std::min(255, (int)(a * e)));
    };
    return {{acento, bin(1, media), bin(2, acento), media}};
}

// Fondo en movimiento: manchas de color que se desplazan y laten con los
// graves. Se dibuja chico y se agranda, asi queda suave.
void FondoVivo(Lienzo& dst, Lienzo& peq, double t,
               const std::array<COLORREF, 4>& pal, const Niveles& niv,
               const Perfil& pf) {
    int pw = peq.w, ph = peq.h;
    {
        gp::Graphics g(peq.dc);
        g.SetSmoothingMode(gp::SmoothingModeAntiAlias);
        COLORREF b = pal[3];
        g.Clear(gp::Color(255, GetRValue(b) / 4 + 6, GetGValue(b) / 4 + 6,
                          GetBValue(b) / 4 + 8));
        float bajo = std::clamp(niv[0] * 0.6f + niv[1] * 0.4f, 0.0f, 1.0f);
        bajo = std::max(bajo, pf.golpe * pf.pulso);
        for (int k = 0; k < 4; k++) {
            float cx = pw * (0.5f + 0.40f * (float)std::sin(t * (0.11 + 0.043 * k) + k * 1.7) +
                                      pf.vaiven * 0.05f * (float)std::sin(3.14159 * pf.fase + k));
            float cy = ph * (0.5f + 0.38f * (float)std::cos(t * (0.09 + 0.037 * k) + k * 2.3));
            float r = pw * (0.34f + 0.04f * k) * (1 + 0.16f * bajo);
            COLORREF c = pal[k];
            gp::GraphicsPath path;
            path.AddEllipse(cx - r, cy - r, 2 * r, 2 * r);
            gp::PathGradientBrush pg(&path);
            pg.SetCenterColor(Tinta(c, 190));
            gp::Color borde = Tinta(c, 0);
            int cuantos = 1;
            pg.SetSurroundColors(&borde, &cuantos);
            g.FillPath(&pg, &path);
        }
        gp::SolidBrush oscuro(gp::Color((BYTE)(70 + 30 * pf.calma), 0, 0, 0));
        g.FillRectangle(&oscuro, 0, 0, pw, ph);
        if (pf.chispa * pf.pulso > 0.02f) {  // destello en cada golpe
            gp::SolidBrush flash(
                gp::Color((BYTE)(45 * pf.chispa * pf.pulso), 255, 255, 255));
            g.FillRectangle(&flash, 0, 0, pw, ph);
        }
    }
    GdiFlush();
    gp::Bitmap b(pw, ph, pw * 4, PixelFormat32bppRGB, (BYTE*)peq.px);
    gp::Graphics gd(dst.dc);
    gd.SetCompositingMode(gp::CompositingModeSourceCopy);
    gd.SetInterpolationMode(gp::InterpolationModeBilinear);
    gd.SetPixelOffsetMode(gp::PixelOffsetModeHighQuality);
    Llenar(gd, b, gp::RectF(0, 0, (float)dst.w, (float)dst.h));
}

// Dibuja el fondo en movimiento y pone encima la capa fija, solo donde hay
// algo (AlphaBlend del sistema, mucho mas rapido que GDI+). La tarjeta de la
// portada (zona 0) se puede omitir para dibujarla aparte, en movimiento.
void ComponerFondo(Lienzo& dst, Cache& q, double t, const Niveles& niv,
                   const std::array<COLORREF, 4>& pal, bool conTarjeta,
                   const Perfil& pf) {
    FondoVivo(dst, *q.peq, t, pal, niv, pf);
    BLENDFUNCTION bf{AC_SRC_OVER, 0, 255, AC_SRC_ALPHA};
    for (int k = conTarjeta ? 0 : 1; k < 2; k++) {
        const RECT& r = q.fgR[k];
        if (r.right <= r.left || r.bottom <= r.top) continue;
        AlphaBlend(dst.dc, r.left, r.top, r.right - r.left, r.bottom - r.top,
                   q.fg->dc, r.left, r.top, r.right - r.left,
                   r.bottom - r.top, bf);
    }
    GdiFlush();
}

// ---------------------------------------------------- cambio de cancion

float Suave(float x) {
    x = std::clamp(x, 0.0f, 1.0f);
    return x * x * (3 - 2 * x);
}

// Llega un poco mas lejos de la meta y vuelve (pequeno rebote).
float Rebote(float x) {
    x = std::clamp(x, 0.0f, 1.0f);
    const float c1 = 1.70158f, c3 = c1 + 1;
    return 1 + c3 * std::pow(x - 1, 3.0f) + c1 * std::pow(x - 1, 2.0f);
}

COLORREF Mezcla(COLORREF a, COLORREF b, float t) {
    auto m = [&](int x, int y) { return x + (int)((y - x) * t); };
    return RGB(m(GetRValue(a), GetRValue(b)), m(GetGValue(a), GetGValue(b)),
               m(GetBValue(a), GetBValue(b)));
}

// Dibuja la tarjeta (portada, titulo y panel) movida, girada y con transparencia.
void MoverTarjeta(Lienzo& dst, const Lienzo& capa, const RECT& r, float dx,
                  float sc, float rot, float alfa) {
    float bw = (float)(r.right - r.left), bh = (float)(r.bottom - r.top);
    if (bw <= 0 || bh <= 0 || alfa <= 0.01f) return;
    gp::Bitmap spr(capa.w, capa.h, capa.w * 4, PixelFormat32bppPARGB,
                   (BYTE*)capa.px);
    gp::Graphics g(dst.dc);
    g.SetInterpolationMode(gp::InterpolationModeHighQualityBilinear);
    g.SetPixelOffsetMode(gp::PixelOffsetModeHighQuality);
    g.TranslateTransform((r.left + r.right) / 2.0f + dx,
                         (r.top + r.bottom) / 2.0f);
    g.RotateTransform(rot);
    g.ScaleTransform(sc, sc);
    gp::ColorMatrix cm = {{{1, 0, 0, 0, 0},
                           {0, 1, 0, 0, 0},
                           {0, 0, 1, 0, 0},
                           {0, 0, 0, alfa, 0},
                           {0, 0, 0, 0, 1}}};
    gp::ImageAttributes ia;
    ia.SetColorMatrix(&cm);
    ia.SetWrapMode(gp::WrapModeClamp);
    g.DrawImage(&spr, gp::RectF(-bw / 2, -bh / 2, bw, bh), (float)r.left,
                (float)r.top, bw, bh, gp::UnitPixel, &ia);
}

// Al caer la portada nueva: un aro del color del disco que se expande y un
// destello que cruza la portada.
void Aterrizaje(Lienzo& dst, const Geo& geo, float k) {
    k = std::clamp(k, 0.0f, 1.0f);
    float fx = (float)geo.x, fy = (float)geo.y, fl = (float)geo.lado;
    gp::Graphics g(dst.dc);
    g.SetSmoothingMode(gp::SmoothingModeAntiAlias);
    float e = fl * 0.12f * k;
    gp::GraphicsPath aro;
    Redondo(aro, gp::RectF(fx - e, fy - e, fl + 2 * e, fl + 2 * e),
            fl * 0.05f + e);
    gp::Pen pen(Tinta(geo.acento, (BYTE)(200 * (1 - k))), fl * 0.012f);
    g.DrawPath(&pen, &aro);

    gp::GraphicsPath marco;
    Redondo(marco, gp::RectF(fx, fy, fl, fl), fl * 0.05f);
    g.SetClip(&marco);
    g.TranslateTransform(fx - fl * 0.4f + fl * 1.8f * k, fy + fl / 2);
    g.RotateTransform(20.0f);
    gp::RectF banda(-fl * 0.15f, -fl, fl * 0.3f, 2 * fl);
    gp::LinearGradientBrush lg(banda, gp::Color(0, 255, 255, 255),
                               gp::Color(0, 255, 255, 255),
                               gp::LinearGradientModeHorizontal);
    gp::Color cols[3] = {gp::Color(0, 255, 255, 255),
                         gp::Color(120, 255, 255, 255),
                         gp::Color(0, 255, 255, 255)};
    gp::REAL pos[3] = {0.0f, 0.5f, 1.0f};
    lg.SetInterpolationColors(cols, pos, 3);
    g.FillRectangle(&lg, banda);
}

// fv 1: la tarjeta vieja sale (se encoge, gira y se desliza a la izquierda).
// fv 3: la nueva entra por la derecha y se asienta con un rebote.
void TarjetaFase(Lienzo& fin, Cache& q, int fv, float p) {
    float w = (float)fin.w;
    if (fv == 1 && q.fgViejo) {
        float u = Suave(p);
        MoverTarjeta(fin, *q.fgViejo, q.fgRViejo[0], -0.20f * w * u,
                     1 - 0.45f * u, -8.0f * u, 1 - Suave((u - 0.5f) * 2));
    } else if (fv == 3 && q.fg) {
        float e = Rebote(p);
        MoverTarjeta(fin, *q.fg, q.fgR[0], 0.25f * w * (1 - e),
                     0.55f + 0.45f * e, 8.0f * (1 - e), Suave(p / 0.35f));
        if (p > 0.5f) Aterrizaje(fin, q.geo, (p - 0.5f) * 2);
    }
}

// Desenfoque de caja (tres pasadas se parecen a un desenfoque gaussiano).
void Difuminar(Lienzo& l, int radio) {
    int w = l.w, h = l.h;
    std::vector<uint32_t> t(std::max(w, h));
    auto linea = [&](uint32_t* p, int n, int paso) {
        for (int i = 0; i < n; i++) t[i] = p[(size_t)i * paso];
        int r = 0, g = 0, b = 0, m = 2 * radio + 1;
        auto en = [&](int i) { return t[std::clamp(i, 0, n - 1)]; };
        for (int i = -radio; i <= radio; i++) {
            uint32_t c = en(i);
            r += (c >> 16) & 255, g += (c >> 8) & 255, b += c & 255;
        }
        for (int i = 0; i < n; i++) {
            p[(size_t)i * paso] = ((r / m) << 16) | ((g / m) << 8) | (b / m);
            uint32_t e = en(i + radio + 1), s = en(i - radio);
            r += (int)((e >> 16) & 255) - (int)((s >> 16) & 255);
            g += (int)((e >> 8) & 255) - (int)((s >> 8) & 255);
            b += (int)(e & 255) - (int)(s & 255);
        }
    };
    GdiFlush();
    for (int n = 0; n < 3; n++) {
        for (int y = 0; y < h; y++) linea(l.px + (size_t)y * w, w, 1);
        for (int x = 0; x < w; x++) linea(l.px + x, h, w);
    }
}

// Fondo + paneles + portada + titulo (lo que no se mueve).
PL DibujarBase(const Lienzo& papel, const Pista& p, const Cfg& c, Modelo& mod,
               Geo& geo, const std::wstring& nota, PL* fgOut = nullptr,
               RECT* cajas = nullptr) {
    int w = papel.w, h = papel.h;
    // Con fondo en movimiento no hace falta un cuadro completo aqui.
    auto l = std::make_shared<Lienzo>(c.fondoVivo ? 1 : w, c.fondoVivo ? 1 : h);
    Lienzo borroso(w, h);
    Lienzo ch(std::max(16, w / 12), std::max(9, h / 12));
    if (!l->ok() || !borroso.ok() || !ch.ok()) return nullptr;

    std::unique_ptr<gp::Image> arte;
    winrt::com_ptr<IStream> flujo;
    if (!p.arte.empty()) {
        flujo.attach(SHCreateMemStream(p.arte.data(), (UINT)p.arte.size()));
        if (flujo) {
            arte.reset(gp::Image::FromStream(flujo.get()));
            if (arte && (arte->GetLastStatus() != gp::Ok || !arte->GetWidth())) {
                arte.reset();
            }
        }
    }

    // Sin panel de letra, la portada va centrada y mas grande.
    int lado = (int)(c.letra ? std::min(h * 0.50f, w * 0.32f)
                             : std::min(h * 0.57f, w * 0.42f));
    int x = !c.letra ? (w - lado) / 2 : (int)(w * 0.08f);
    int y = (int)((h - lado - h * 0.17f) / 2);
    geo = Geo{x, y, lado, 0, w * 0.50f,
              RGB(235, 235, 240)};

    gp::RectF parte;
    if (arte) {
        parte = gp::RectF(0, 0, (float)arte->GetWidth(),
                          (float)arte->GetHeight());
        if (c.logo) {
            float e = arte->GetWidth() / 300.0f;
            parte = gp::RectF(33 * e, 1 * e, 233 * e, 233 * e);
        }
        gp::Bitmap m(32, 32, PixelFormat32bppARGB);
        {
            gp::Graphics gm(&m);
            Llenar(gm, *arte, gp::RectF(0, 0, 32, 32), &parte);
        }
        geo.acento = Acento(m);
        geo.pal = Paleta(m, geo.acento);
    }

    // Copia pequena y difuminada: del fondo del usuario o de la portada.
    {
        gp::Bitmap src(w, h, w * 4, PixelFormat32bppRGB, (BYTE*)papel.px);
        gp::Graphics g(ch.dc);
        g.SetInterpolationMode(gp::InterpolationModeHighQualityBilinear);
        gp::RectF todo(0, 0, (float)ch.w, (float)ch.h);
        if (arte) {
            Llenar(g, *arte, todo, &parte);
        } else {
            Llenar(g, src, todo);
        }
    }
    Difuminar(ch, std::max(2, ch.w / 30));
    {
        gp::Bitmap b(ch.w, ch.h, ch.w * 4, PixelFormat32bppRGB, (BYTE*)ch.px);
        gp::Graphics g(borroso.dc);
        g.SetInterpolationMode(gp::InterpolationModeHighQualityBilinear);
        g.SetPixelOffsetMode(gp::PixelOffsetModeHighQuality);
        Llenar(g, b, gp::RectF(0, 0, (float)w, (float)h));
    }
    GdiFlush();
    std::shared_ptr<gp::Bitmap> capaFg;
    if (c.fondoVivo) {  // paneles y portada sobre una capa con transparencia
        capaFg.reset(new gp::Bitmap(w, h, PixelFormat32bppPARGB));
    } else {
        BitBlt(l->dc, 0, 0, w, h, borroso.dc, 0, 0, SRCCOPY);
    }

    {
        std::unique_ptr<gp::Graphics> gptr(
            c.fondoVivo ? new gp::Graphics(capaFg.get())
                        : new gp::Graphics(l->dc));
        gp::Graphics& g = *gptr;
        g.SetSmoothingMode(gp::SmoothingModeAntiAlias);
        g.SetTextRenderingHint(gp::TextRenderingHintAntiAlias);
        g.SetInterpolationMode(gp::InterpolationModeHighQualityBicubic);

        if (!c.fondoVivo) {
            gp::SolidBrush oscuro(gp::Color(70, 0, 0, 0));
            g.FillRectangle(&oscuro, 0, 0, w, h);
        }

        float fx = (float)x, fy = (float)y, fl = (float)lado;
        float yt = fy + fl + h * 0.022f;
        float t1 = h * 0.030f, t2 = h * 0.021f;
        auto centro = gp::StringAlignmentCenter;
        float a = Texto(g, p.titulo, fx, yt, fl, t1, 255, centro, geo.acento,
                        false);
        float b = Texto(g, p.artista, fx, yt + a, fl, t2, 190, centro,
                        geo.acento, false);
        geo.yBarra = (int)(yt + a + b + h * 0.010f);
        float pad = h * 0.030f;
        float fin = geo.yBarra + (c.barra ? h * 0.048f : 0.0f);
        Cristal(g, borroso,
                gp::RectF(fx - pad, fy - pad, fl + 2 * pad,
                          fin - fy + 1.5f * pad),
                pad, c.fondoVivo);
        if (c.letra && !c.alertas) {
            Cristal(g, borroso,
                    gp::RectF(geo.xLetra - w * 0.02f, h * 0.05f, w * 0.48f,
                              h * 0.90f),
                    pad, c.fondoVivo);
        }

        // Resplandor del color del disco y sombra bajo la portada.
        for (int i = 10; i >= 1; i--) {
            float e = i * fl * 0.004f;
            Caja(g, gp::RectF(fx - e, fy - e, fl + 2 * e, fl + 2 * e),
                 fl * 0.05f + e, Tinta(geo.acento, 9));
        }
        float rad = fl * 0.05f;
        gp::Bitmap port(lado, lado, PixelFormat32bppARGB);
        {
            gp::Graphics gc(&port);
            gc.Clear(gp::Color(255, 40, 40, 48));
            gc.SetInterpolationMode(gp::InterpolationModeHighQualityBicubic);
            if (arte) Llenar(gc, *arte, gp::RectF(0, 0, fl, fl), &parte);
        }
        gp::TextureBrush tex(&port, gp::WrapModeClamp);
        tex.TranslateTransform(fx, fy);
        gp::GraphicsPath marco;
        Redondo(marco, gp::RectF(fx, fy, fl, fl), rad);
        g.FillPath(&tex, &marco);
        gp::Pen borde(gp::Color(60, 255, 255, 255), 1.5f);
        g.DrawPath(&borde, &marco);

        Lienzo pl(lado, lado);
        if (arte && c.animacion && pl.ok()) {
            {
                gp::Graphics gl(pl.dc);
                gl.DrawImage(&port, 0, 0, lado, lado);
            }
            GdiFlush();
            if (c.ia) {
                if (auto m = mod.Detectar(pl, c.umbral / 100.0f)) {
                    double area = 0;
                    for (float q : *m) area += q;
                    area /= kN * kN;
                    if (area > 0.05 && area < 0.85) {
                        geo.capa = CapaFigura(pl, *m);
                        geo.zoom = 0.055f;
                    }
                }
            }
            // Sin figura clara: se mueve suavemente la portada completa.
            if (!geo.capa) {
                geo.capa =
                    CapaFigura(pl, std::vector<float>(kN * kN, 1.0f));
            }
        }

        Texto(g, p.titulo, fx, yt, fl, t1, 255, centro);
        Texto(g, p.artista, fx, yt + a, fl, t2, 230, centro, geo.acento);
        if (!nota.empty()) {
            Texto(g, nota, w * 0.2f, h * 0.93f, w * 0.6f, h * 0.018f, 150,
                  centro);
        }
    }
    GdiFlush();
    if (c.fondoVivo) {
        // La capa pasa a un DIB con alfa premultiplicado, y se anota en que
        // zonas hay algo (mitad izquierda y derecha).
        auto d = std::make_shared<Lienzo>(w, h);
        gp::BitmapData bd;
        gp::Rect rr(0, 0, w, h);
        if (!capaFg || !fgOut || !d->ok() ||
            capaFg->LockBits(&rr, gp::ImageLockModeRead, PixelFormat32bppPARGB,
                             &bd) != gp::Ok) {
            return nullptr;
        }
        int lim = c.letra ? (int)(w * 0.45f) : w + 1;  // sin letra: una sola zona
        int x0[2] = {w, w}, x1[2] = {-1, -1}, y0[2] = {h, h}, y1[2] = {-1, -1};
        for (int y = 0; y < h; y++) {
            const uint32_t* o =
                (const uint32_t*)((const BYTE*)bd.Scan0 + (ptrdiff_t)y * bd.Stride);
            memcpy(d->px + (size_t)y * w, o, (size_t)w * 4);
            for (int x = 0; x < w; x++) {
                if (!(o[x] >> 24)) continue;
                int k = x < lim ? 0 : 1;
                x0[k] = std::min(x0[k], x), x1[k] = std::max(x1[k], x);
                y0[k] = std::min(y0[k], y), y1[k] = std::max(y1[k], y);
            }
        }
        capaFg->UnlockBits(&bd);
        if (cajas) {
            for (int k = 0; k < 2; k++) {
                cajas[k] = x1[k] < 0 ? RECT{0, 0, 0, 0}
                                     : RECT{x0[k], y0[k], x1[k] + 1, y1[k] + 1};
            }
        }
        *fgOut = d;
    }
    return l;
}

// Parte cada verso en filas que caben en el ancho dado.
Bloques Maquetar(Lienzo& l, const std::vector<Verso>& v, float an, float tam) {
    gp::Graphics g(l.dc);
    g.SetTextRenderingHint(gp::TextRenderingHintAntiAlias);
    const gp::FontFamily& ff = *g_ff;
    gp::Font f(&ff, tam, gp::FontStyleBold, gp::UnitPixel);
    gp::StringFormat fmt(gp::StringFormat::GenericTypographic());
    fmt.SetFormatFlags(fmt.GetFormatFlags() |
                       gp::StringFormatFlagsMeasureTrailingSpaces);
    auto ancho = [&](const std::wstring& s) {
        gp::RectF r;
        g.MeasureString(s.c_str(), -1, &f, gp::PointF(0, 0), &fmt, &r);
        return r.Width;
    };
    Bloques res;
    for (auto const& q : v) {
        std::wstring resto = q.s.empty() ? L"♪" : q.s;
        std::vector<Fila> filas;
        while (!resto.empty()) {
            size_t n = resto.size();
            while (n > 1 && ancho(resto.substr(0, n)) > an) {
                size_t e = resto.rfind(L' ', n - 1);
                n = e != std::wstring::npos && e > 0 ? e : n - 1;
            }
            std::wstring fila = resto.substr(0, n);
            filas.push_back({fila, ancho(fila)});
            resto.erase(0, n);
            while (!resto.empty() && resto[0] == L' ') resto.erase(0, 1);
        }
        res.push_back(filas);
    }
    return res;
}

// Cuanto se ha cantado del verso i (0 a 1).
float Avance(const std::vector<Verso>& v, int i, double pos) {
    double dur = 0.8 + v[i].s.size() * 0.11;
    if (i + 1 < (int)v.size()) {
        double hueco = v[i + 1].t - v[i].t;
        dur = v[i].s.empty() ? hueco : std::min(dur, hueco);
    }
    return (float)std::clamp((pos - v[i].t) / std::max(dur, 0.2), 0.0, 1.0);
}

// ------------------------------------------------------------------ alertas

float Azar(unsigned n) {
    n ^= n >> 16, n *= 0x7feb352d, n ^= n >> 15, n *= 0x846ca68b, n ^= n >> 16;
    return (n & 0xFFFFFF) / (float)0x1000000;
}

void Icono(gp::Graphics& g, int tipo, float x, float y, float s) {
    const gp::FontFamily& ff = *g_ff;
    gp::StringFormat c;
    c.SetAlignment(gp::StringAlignmentCenter);
    c.SetLineAlignment(gp::StringAlignmentCenter);
    gp::Font f(&ff, s * 0.55f, gp::FontStyleBold, gp::UnitPixel);
    if (tipo == 0) {  // advertencia
        gp::PointF pt[3] = {gp::PointF(x + s / 2, y + s * 0.04f),
                            gp::PointF(x + s * 0.98f, y + s * 0.92f),
                            gp::PointF(x + s * 0.02f, y + s * 0.92f)};
        gp::LinearGradientBrush lg(gp::PointF(x, y), gp::PointF(x, y + s),
                                   gp::Color(255, 255, 232, 95),
                                   gp::Color(255, 240, 168, 0));
        g.FillPolygon(&lg, pt, 3);
        gp::Pen pn(gp::Color(255, 170, 120, 0), s * 0.06f);
        pn.SetLineJoin(gp::LineJoinRound);
        g.DrawPolygon(&pn, pt, 3);
        gp::SolidBrush k(gp::Color(255, 40, 30, 0));
        g.DrawString(L"!", -1, &f, gp::RectF(x, y + s * 0.24f, s, s * 0.7f), &c,
                     &k);
        return;
    }
    gp::Color a = gp::Color(255, 240, 120, 110), b = gp::Color(255, 200, 30, 30);
    const wchar_t* gl = L"X";
    if (tipo == 2) {
        a = gp::Color(255, 130, 190, 245), b = gp::Color(255, 30, 100, 200);
        gl = L"i";
    } else if (tipo == 3) {
        gl = L"?";
        a = gp::Color(255, 130, 190, 245), b = gp::Color(255, 30, 100, 200);
    }
    gp::LinearGradientBrush lg(gp::PointF(x, y), gp::PointF(x, y + s), a, b);
    g.FillEllipse(&lg, x + s * 0.03f, y + s * 0.03f, s * 0.94f, s * 0.94f);
    gp::Pen pn(gp::Color(230, 255, 255, 255), s * 0.06f);
    g.DrawEllipse(&pn, x + s * 0.06f, y + s * 0.06f, s * 0.88f, s * 0.88f);
    gp::SolidBrush w(gp::Color(255, 255, 255, 255));
    g.DrawString(gl, -1, &f, gp::RectF(x, y + s * 0.1f, s, s * 0.8f), &c, &w);
}

// Parte un texto en filas que caben en el ancho dado (maximo 4).
std::vector<Fila> Partir(gp::Graphics& g, const gp::Font& f,
                         const gp::StringFormat& fmt, const std::wstring& texto,
                         float an) {
    auto ancho = [&](const std::wstring& s) {
        gp::RectF r;
        g.MeasureString(s.c_str(), -1, &f, gp::PointF(0, 0), &fmt, &r);
        return r.Width;
    };
    std::vector<Fila> filas;
    std::wstring resto = texto;
    while (!resto.empty()) {
        size_t n = resto.size();
        while (n > 1 && ancho(resto.substr(0, n)) > an) {
            size_t e = resto.rfind(L' ', n - 1);
            n = e != std::wstring::npos && e > 0 ? e : n - 1;
        }
        std::wstring fila = resto.substr(0, n);
        filas.push_back({fila, ancho(fila)});
        resto.erase(0, n);
        while (!resto.empty() && resto[0] == L' ') resto.erase(0, 1);
    }
    if (filas.size() > 4) {
        filas.resize(4);
        filas[3].s += L"…";
        filas[3].an = ancho(filas[3].s);
    }
    return filas;
}

// Una ventana de alerta al estilo Windows Vista, con sombra y margen.
std::unique_ptr<gp::Bitmap> DibujarAlerta(const std::wstring& texto,
                                          const std::wstring& titulo,
                                          const Alerta& a, float u, bool activa,
                                          float prog, COLORREF col,
                                          bool colgada, float& an, float& al) {
    const float m = 20 * u, dw = 440 * u, tb = 31 * u, bd = 7 * u, pie = 52 * u;
    const float tx = bd + 70 * u, tw = dw - 2 * bd - 90 * u;
    const gp::FontFamily& ff = *g_ff;
    const std::wstring tt = colgada ? titulo + T(L" (No responde)", L" (Not responding)") : titulo;
    gp::Font fm(&ff, 17 * u, gp::FontStyleRegular, gp::UnitPixel);
    gp::StringFormat fmt;
    fmt.SetTrimming(gp::StringTrimmingEllipsisWord);

    gp::StringFormat ft2(gp::StringFormat::GenericTypographic());
    ft2.SetFormatFlags(ft2.GetFormatFlags() |
                       gp::StringFormatFlagsMeasureTrailingSpaces |
                       gp::StringFormatFlagsNoWrap);
    float lh = 17 * u * 1.32f;
    std::vector<Fila> filas;
    {
        gp::Bitmap tmp(1, 1, PixelFormat32bppARGB);
        gp::Graphics gm(&tmp);
        gm.SetTextRenderingHint(gp::TextRenderingHintAntiAliasGridFit);
        filas = Partir(gm, fm, ft2, texto, tw);
    }
    float cont = std::max(100 * u, filas.size() * lh + 48 * u);
    float dh = tb + cont + pie + bd;
    an = dw + 2 * m;
    al = dh + 2 * m;
    std::unique_ptr<gp::Bitmap> bmp(new gp::Bitmap((int)std::ceil(an),
                                                   (int)std::ceil(al),
                                                   PixelFormat32bppARGB));
    gp::Graphics g(bmp.get());
    g.SetSmoothingMode(gp::SmoothingModeAntiAlias);
    g.SetTextRenderingHint(gp::TextRenderingHintAntiAliasGridFit);
    g.TranslateTransform(m, m);

    for (int i = 9; i >= 1; i--) {  // sombra
        float e = i * u * 1.3f;
        Caja(g, gp::RectF(-e, -e + 5 * u, dw + 2 * e, dh + 2 * e), 7 * u + e,
             gp::Color((BYTE)(activa ? 11 : 7), 0, 0, 0));
    }
    gp::GraphicsPath marco;
    Redondo(marco, gp::RectF(0, 0, dw, dh), 7 * u);
    gp::LinearGradientBrush vidrio(
        gp::PointF(0, 0), gp::PointF(0, tb + 20 * u),
        activa ? gp::Color(255, 176, 203, 232) : gp::Color(255, 214, 227, 241),
        activa ? gp::Color(255, 205, 223, 242) : gp::Color(255, 226, 235, 245));
    g.FillPath(&vidrio, &marco);
    gp::Pen borde(gp::Color(activa ? 170 : 110, 20, 30, 45), 1.0f);
    g.DrawPath(&borde, &marco);
    gp::GraphicsPath dentro;
    Redondo(dentro, gp::RectF(1, 1, dw - 2, dh - 2), 6 * u);
    gp::Pen brillo(gp::Color(130, 255, 255, 255), 1.0f);
    g.DrawPath(&brillo, &dentro);

    // Titulo con halo blanco
    gp::Font ft(&ff, 15 * u, gp::FontStyleRegular, gp::UnitPixel);
    gp::StringFormat fs;
    fs.SetTrimming(gp::StringTrimmingEllipsisCharacter);
    fs.SetFormatFlags(gp::StringFormatFlagsNoWrap);
    gp::SolidBrush halo(gp::Color(150, 255, 255, 255)),
        negro(gp::Color(activa ? 255 : 150, 0, 0, 0));
    for (int dx = -1; dx <= 1; dx += 2) {
        for (int dy = -1; dy <= 1; dy += 2) {
            g.DrawString(tt.c_str(), -1, &ft,
                         gp::RectF(10 * u + dx, 6 * u + dy, dw - 80 * u, tb),
                         &fs, &halo);
        }
    }
    g.DrawString(tt.c_str(), -1, &ft,
                 gp::RectF(10 * u, 6 * u, dw - 80 * u, tb), &fs, &negro);
    {  // boton de cerrar
        gp::RectF r(dw - 54 * u, 1.5f * u, 46 * u, 19 * u);
        gp::GraphicsPath cp;
        Redondo(cp, r, 4 * u);
        gp::LinearGradientBrush lg(
            gp::PointF(0, r.Y), gp::PointF(0, r.Y + r.Height),
            activa ? gp::Color(255, 220, 120, 110) : gp::Color(255, 205, 215, 228),
            activa ? gp::Color(255, 176, 40, 36) : gp::Color(255, 168, 182, 200));
        g.FillPath(&lg, &cp);
        gp::Pen pb(gp::Color(170, 40, 40, 50), 1.0f);
        g.DrawPath(&pb, &cp);
        gp::Pen px(gp::Color(255, 255, 255, 255), 2 * u);
        float cx = r.X + r.Width / 2, cy = r.Y + r.Height / 2, k = 4.5f * u;
        g.DrawLine(&px, cx - k, cy - k, cx + k, cy + k);
        g.DrawLine(&px, cx - k, cy + k, cx + k, cy - k);
    }

    // Zona blanca y barra de botones
    gp::SolidBrush blanco(gp::Color(255, 255, 255, 255)),
        gris(gp::Color(255, 240, 240, 240));
    g.FillRectangle(&blanco, bd, tb, dw - 2 * bd, cont);
    g.FillRectangle(&gris, bd, tb + cont, dw - 2 * bd, pie);
    gp::Pen lin(gp::Color(255, 223, 223, 223), 1.0f);
    g.DrawLine(&lin, bd, tb + cont, dw - bd, tb + cont);
    gp::Pen marc(gp::Color(255, 120, 130, 145), 1.0f);
    g.DrawRectangle(&marc, bd, tb, dw - 2 * bd, dh - tb - bd);

    Icono(g, a.icono, bd + 20 * u, tb + 24 * u, 38 * u);
    gp::SolidBrush tinta(gp::Color(255, 0, 0, 0));
    {   // El verso en negro; lo ya cantado se tine con el color del disco.
        gp::SolidBrush luz(gp::Color(255, GetRValue(col) * 55 / 100,
                                     GetGValue(col) * 55 / 100,
                                     GetBValue(col) * 55 / 100));
        float cantado = 0;
        for (auto const& q : filas) cantado += q.an;
        cantado *= prog;
        for (size_t r = 0; r < filas.size(); r++) {
            gp::PointF pt(tx, tb + 24 * u + r * lh);
            g.DrawString(filas[r].s.c_str(), -1, &fm, pt, &ft2, &tinta);
            float parte = std::min(cantado, filas[r].an);
            cantado -= parte;
            if (parte > 0) {
                g.SetClip(gp::RectF(pt.X - 2, pt.Y - 2, parte + 2, lh + 4));
                g.DrawString(filas[r].s.c_str(), -1, &fm, pt, &ft2, &luz);
                g.ResetClip();
            }
        }
    }

    static const wchar_t* const nombresEs[4][2] = {{L"Sí", L"No"},
                                                   {L"Aceptar", nullptr},
                                                   {L"Reintentar", L"Cancelar"},
                                                   {L"Aceptar", L"Cancelar"}};
    static const wchar_t* const nombresEn[4][2] = {{L"Yes", L"No"},
                                                   {L"OK", nullptr},
                                                   {L"Retry", L"Cancel"},
                                                   {L"OK", L"Cancel"}};
    auto& nombres = g_es ? nombresEs : nombresEn;
    float bw = 92 * u, bh = 26 * u, by = tb + cont + (pie - bh) / 2;
    gp::Font fb(&ff, 14 * u, gp::FontStyleRegular, gp::UnitPixel);
    gp::StringFormat fc;
    fc.SetAlignment(gp::StringAlignmentCenter);
    fc.SetLineAlignment(gp::StringAlignmentCenter);
    int nb = nombres[a.botones][1] ? 2 : 1;
    for (int k = 0; k < nb; k++) {
        float bx = dw - bd - 14 * u - (nb - k) * bw - (nb - k - 1) * 10 * u;
        gp::GraphicsPath bp;
        Redondo(bp, gp::RectF(bx, by, bw, bh), 3 * u);
        gp::LinearGradientBrush lg(gp::PointF(0, by), gp::PointF(0, by + bh),
                                   gp::Color(255, 250, 250, 250),
                                   gp::Color(255, 219, 219, 219));
        g.FillPath(&lg, &bp);
        gp::Pen pb(k == 0 ? gp::Color(255, 60, 127, 177)
                          : gp::Color(255, 112, 112, 112),
                   k == 0 ? 1.6f : 1.0f);
        g.DrawPath(&pb, &bp);
        if (k == 0) {
            gp::GraphicsPath ip;
            Redondo(ip, gp::RectF(bx + 2 * u, by + 2 * u, bw - 4 * u, bh - 4 * u),
                    2 * u);
            gp::Pen glow(gp::Color(255, 170, 214, 242), 1.2f);
            g.DrawPath(&glow, &ip);
        }
        g.DrawString(nombres[a.botones][k], -1, &fb, gp::RectF(bx, by, bw, bh),
                     &fc, &tinta);
    }
    return bmp;
}

// Dibuja las alertas apiladas. Las mas viejas se desvanecen al sumarse otras.
RECT PintarAlertas(Lienzo& l, const Lienzo& base, const std::vector<Verso>& v,
                   const std::vector<Alerta>& lista, double ahora, bool anim,
                   const std::wstring& titulo, const std::wstring& aviso,
                   double posL, const Geo& geo,
                   std::map<int, EntAlerta>& ent) {
    int w = base.w, h = base.h;
    // rc: zona que se repinta (con margen para el rastro); rin: donde caen.
    RECT rc{(LONG)(w * 0.42f), 0, (LONG)w, (LONG)h};
    RECT rin{(LONG)(w * 0.44f), (LONG)(h * 0.04f), (LONG)(w * 0.99f),
             (LONG)(h * 0.96f)};
    BitBlt(l.dc, rc.left, rc.top, rc.right - rc.left, rc.bottom - rc.top,
           base.dc, rc.left, rc.top, SRCCOPY);
    gp::Graphics g(l.dc);
    g.SetSmoothingMode(gp::SmoothingModeAntiAlias);
    g.SetInterpolationMode(gp::InterpolationModeHighQualityBicubic);
    g.SetPixelOffsetMode(gp::PixelOffsetModeHighQuality);
    g.SetClip(gp::RectF((float)rc.left, (float)rc.top,
                        (float)(rc.right - rc.left),
                        (float)(rc.bottom - rc.top)));
    float u = h / 1080.0f * 1.15f;

    std::vector<Alerta> prov;
    const std::vector<Alerta>* ls = &lista;
    if (v.empty()) {  // todavia sin letra: un aviso
        prov.push_back({-1, ahora - 1, -1, 0.5f, 0.5f, 2, 1, -1});
        ls = &prov;
    }
    for (auto it = ent.begin(); it != ent.end();) {  // olvidar las que ya no estan
        bool esta = false;
        for (auto const& a : *ls) esta |= a.id == it->first;
        it = esta ? std::next(it) : ent.erase(it);
    }
    int ultima = -1;
    for (int i = 0; i < (int)ls->size(); i++) {
        if ((*ls)[i].mue < 0) ultima = i;
    }
    for (int i = 0; i < (int)ls->size(); i++) {
        const Alerta& a = (*ls)[i];
        if (a.k >= (int)v.size()) continue;
        std::wstring txt = a.k < 0 ? aviso
                           : v[a.k].s.empty() ? L"♪ ♪ ♪"
                                              : v[a.k].s;
        float an, al;
        float prog = 1;
        if (i == ultima && a.k >= 0 && a.k < (int)v.size()) {
            prog = Avance(v, a.k, posL);
        }
        int est = (i == ultima ? 1 : 0) | (a.mue >= 0 ? 2 : 0);
        bool dinamica = i == ultima && prog < 1;  // el relleno cambia cada cuadro
        EntAlerta& en = ent[a.id];
        if (dinamica || !en.bmp || en.txt != txt || en.u != u || en.est != est) {
            en.bmp = DibujarAlerta(txt, titulo, a, u, i == ultima, prog,
                                   geo.acento, a.mue >= 0, en.an, en.al);
            en.txt = txt;
            en.u = u;
            en.est = dinamica ? -1 : est;
        }
        auto bmp = en.bmp;
        an = en.an;
        al = en.al;
        float m = 20 * u, dw = an - 2 * m, dh = al - 2 * m;
        float rw = (float)(rin.right - rin.left), rh = (float)(rin.bottom - rin.top);
        float px = rin.left + 10 * u + (rw - dw - 20 * u) * (0.5f + (a.r1 - 0.5f) * 0.9f);
        float py = rin.top + 10 * u + (rh - dh - 20 * u) * (0.5f + (a.r2 - 0.5f) * 0.9f);

        float p = anim ? (float)std::clamp((ahora - a.nac) / 0.2, 0.0, 1.0) : 1.0f;
        float e = 1 - (1 - p) * (1 - p) * (1 - p);
        gp::ImageAttributes ia;
        ia.SetWrapMode(gp::WrapModeClamp);
        auto dibuja = [&](float cx, float cy, float s, float alfa) {
            gp::ColorMatrix cm = {{{1, 0, 0, 0, 0},
                                   {0, 1, 0, 0, 0},
                                   {0, 0, 1, 0, 0},
                                   {0, 0, 0, alfa, 0},
                                   {0, 0, 0, 0, 1}}};
            ia.SetColorMatrix(&cm);
            g.DrawImage(bmp.get(),
                        gp::RectF(cx - an * s / 2, cy - al * s / 2, an * s,
                                  al * s),
                        0.0f, 0.0f, an, al, gp::UnitPixel, &ia);
        };
        float cx = px + dw / 2, cy = py + dh / 2;
        if (a.mue >= 0 && anim) {
            // La ventana se "congela" y, al arrastrarla, deja un rastro de
            // copias antes de borrarse.
            float d = (float)std::clamp((ahora - a.mue) / 0.95, 0.0, 1.0);
            float mov = std::clamp((d - 0.12f) / 0.88f, 0.0f, 1.0f);
            float ang = 3.14159f * (0.12f + 0.76f * a.r2);
            float vx = std::cos(ang) * (cx < (rin.left + rin.right) / 2 ? 1.0f : -1.0f);
            float vy = std::sin(ang) * (cy < (rin.top + rin.bottom) / 2 ? 1.0f : -1.0f);
            float dist = 170 * u;
            float fin = d > 0.75f ? (1 - d) / 0.25f : 1.0f;
            int n = (int)(mov * 18);
            for (int k = 0; k <= n; k++) {
                float f = k / 18.0f;
                dibuja(cx + vx * dist * f, cy + vy * dist * f, 1.0f, fin);
            }
            dibuja(cx + vx * dist * mov, cy + vy * dist * mov, 1.0f, fin);
        } else {
            dibuja(cx, cy, 0.9f + 0.1f * e, e);
        }
    }
    GdiFlush();
    return rc;
}

// Agrega un verso vacio donde hay un intervalo largo sin voz.
std::vector<Verso> ConPausas(const std::vector<Verso>& v) {
    std::vector<Verso> r;
    if (!v.empty() && v[0].t > 1) r.push_back({0, L""});
    for (size_t i = 0; i < v.size(); i++) {
        r.push_back(v[i]);
        if (v[i].s.empty() || i + 1 >= v.size()) continue;
        double fin = v[i].t + 1.5 + v[i].s.size() * 0.11;
        if (v[i + 1].t - fin > 6) r.push_back({fin, L""});
    }
    return r;
}

// Redibuja solo la zona de la letra sobre l y devuelve esa zona.
RECT PintarLetra(Lienzo& l, const Lienzo& base, const std::vector<Verso>& v,
                 const Bloques& filas, double foco, int i, double pos,
                 const std::wstring& aviso, const std::wstring& pie,
                 const Geo& geo) {
    int w = base.w, h = base.h;
    float x = geo.xLetra, an = w * 0.44f;
    float tam = h * 0.047f, lh = tam * 1.22f, sep = h * 0.030f;
    RECT rc{(LONG)(x - 18), (LONG)(h * 0.06f),
            (LONG)std::min<float>((float)w, x + an + 16), (LONG)(h * 0.94f)};
    BitBlt(l.dc, rc.left, rc.top, rc.right - rc.left, rc.bottom - rc.top,
           base.dc, rc.left, rc.top, SRCCOPY);
    gp::Graphics g(l.dc);
    g.SetSmoothingMode(gp::SmoothingModeAntiAlias);
    g.SetTextRenderingHint(gp::TextRenderingHintAntiAlias);
    if (!pie.empty()) Texto(g, pie, x, h * 0.90f, an, h * 0.018f, 140);
    if (v.empty() || filas.size() != v.size()) {
        Texto(g, aviso, x, h * 0.47f, an, h * 0.028f, 180);
        GdiFlush();
        return rc;
    }

    int n = (int)v.size();
    int a = std::clamp((int)std::floor(foco), 0, n - 1);
    int k0 = std::max(0, a - 3), k1 = std::min(n - 1, a + 4);
    auto escala = [&](int k) {
        return 0.66f + 0.34f * (float)std::max(0.0, 1 - std::fabs(k - foco));
    };
    std::vector<float> arriba(k1 - k0 + 1), alto(k1 - k0 + 1);
    float y = 0;
    for (int k = k0; k <= k1; k++) {
        alto[k - k0] = filas[k].size() * lh * escala(k);
        arriba[k - k0] = y;
        y += alto[k - k0] + sep;
    }
    auto centro = [&](int k) { return arriba[k - k0] + alto[k - k0] / 2; };
    float c = centro(a);
    if (a < k1) c += (centro(a + 1) - c) * (float)std::clamp(foco - a, 0.0, 1.0);
    float base_y = h * 0.47f - c;

    const gp::FontFamily& ff = *g_ff;
    gp::Font f(&ff, tam, gp::FontStyleBold, gp::UnitPixel);
    gp::StringFormat fmt(gp::StringFormat::GenericTypographic());
    fmt.SetFormatFlags(fmt.GetFormatFlags() |
                       gp::StringFormatFlagsMeasureTrailingSpaces |
                       gp::StringFormatFlagsNoWrap |
                       gp::StringFormatFlagsNoClip);

    for (int k = k0; k <= k1; k++) {
        float sc = escala(k);
        float yy = base_y + arriba[k - k0];
        if (yy < h * 0.08f || yy + alto[k - k0] > h * 0.88f) continue;
        double d = std::fabs(k - foco);
        double al = d < 1 ? 255 - 120 * d : std::max(35.0, 135 - 50 * (d - 1));
        if (k < foco - 0.5) al *= 0.65;
        bool actual = k == i;
        float cantado = 0;
        if (actual) {
            for (auto const& q : filas[k]) cantado += q.an;
            cantado *= Avance(v, k, pos);
        }

        g.ResetTransform();
        g.ResetClip();
        if (actual) {  // marca del verso actual
            Caja(g, gp::RectF(x - 14, yy + 6, 5, std::max(8.0f, alto[k - k0] - 12)),
                 2.5f, Tinta(geo.acento, (BYTE)al));
        }
        g.TranslateTransform(x, yy);
        g.ScaleTransform(sc, sc);
        if (v[k].s.empty()) {  // tres puntos que se llenan
            float av = actual ? Avance(v, k, pos) : (k < i ? 1.0f : 0.0f);
            for (int j = 0; j < 3; j++) {
                float lleno = std::clamp(av * 3 - j, 0.0f, 1.0f);
                float rad = tam * (0.16f + 0.05f * lleno);
                float cx = tam * (0.3f + 0.65f * j), cy = lh / 2;
                gp::SolidBrush gris(
                    gp::Color((BYTE)(al * 0.3), 255, 255, 255));
                gp::SolidBrush luz(Tinta(geo.acento, (BYTE)(al * lleno)));
                g.FillEllipse(&gris, cx - rad, cy - rad, 2 * rad, 2 * rad);
                g.FillEllipse(&luz, cx - rad, cy - rad, 2 * rad, 2 * rad);
            }
            continue;
        }
        for (size_t r = 0; r < filas[k].size(); r++) {
            const Fila& q = filas[k][r];
            gp::PointF pt(0, r * lh);
            gp::SolidBrush sombra(gp::Color((BYTE)(al / 2), 0, 0, 0));
            g.DrawString(q.s.c_str(), -1, &f, gp::PointF(2, r * lh + 2), &fmt,
                         &sombra);
            gp::SolidBrush br(
                gp::Color((BYTE)(actual ? al * 0.45 : al), 255, 255, 255));
            g.DrawString(q.s.c_str(), -1, &f, pt, &fmt, &br);
            float parte = std::min(cantado, q.an);
            cantado -= parte;
            if (parte > 0) {
                // La parte ya cantada se ilumina con el color del disco.
                g.SetClip(gp::RectF(-2, r * lh - 2, parte + 2, lh + 4));
                gp::SolidBrush luz(Tinta(geo.acento, (BYTE)al));
                g.DrawString(q.s.c_str(), -1, &f, pt, &fmt, &luz);
                g.ResetClip();
            }
        }
    }
    GdiFlush();
    return rc;
}

// Barra de progreso redondeada bajo el titulo.
RECT PintarBarra(Lienzo& l, const Lienzo& base, const Geo& geo, double pos,
                 double dur, const Niveles& niv) {
    int h = base.h;
    float r = h * 0.007f, grosor = h * 0.006f;
    RECT rc{(LONG)(geo.x - r - 2), geo.yBarra, (LONG)(geo.x + geo.lado + r + 2),
            geo.yBarra + (LONG)(h * 0.046f)};
    BitBlt(l.dc, rc.left, rc.top, rc.right - rc.left, rc.bottom - rc.top,
           base.dc, rc.left, rc.top, SRCCOPY);
    pos = std::clamp(pos, 0.0, dur);
    float x = (float)geo.x, an = (float)geo.lado, cy = geo.yBarra + r + 2;
    float hecho = std::max(grosor, (float)(pos / dur) * an);
    {
        gp::Graphics g(l.dc);
        g.SetSmoothingMode(gp::SmoothingModeAntiAlias);
        g.SetTextRenderingHint(gp::TextRenderingHintAntiAlias);
        Caja(g, gp::RectF(x, cy - grosor / 2, an, grosor), grosor / 2,
             gp::Color(60, 255, 255, 255));
        Caja(g, gp::RectF(x, cy - grosor / 2, hecho, grosor), grosor / 2,
             Tinta(geo.acento, 255));
        gp::SolidBrush punto(gp::Color(255, 255, 255, 255));
        g.FillEllipse(&punto, x + hecho - r, cy - r, 2 * r, 2 * r);
        WCHAR a[16], b[16];
        wsprintfW(a, L"%d:%02d", (int)pos / 60, (int)pos % 60);
        wsprintfW(b, L"%d:%02d", (int)dur / 60, (int)dur % 60);
        Texto(g, a, x, cy + r + 2, an, h * 0.016f, 190);
        Texto(g, b, x, cy + r + 2, an, h * 0.016f, 190, gp::StringAlignmentFar);
        // Ecualizador con el audio real, entre los dos tiempos.
        float bw = h * 0.004f, maxH = h * 0.020f, piso = cy + r + 4 + maxH;
        for (int k = 0; k < 7; k++) {
            float al = maxH * (0.12f + 0.88f * niv[k]);
            Caja(g,
                 gp::RectF(x + an / 2 + (k - 3.5f) * bw * 1.8f, piso - al, bw,
                           al),
                 bw / 2, Tinta(geo.acento, 230));
        }
    }
    GdiFlush();
    return rc;
}

// Portada viva: halo que late y figura que se acerca y se aleja.
RECT PintarPortada(Lienzo& l, const Lienzo& base, const Geo& geo, double t,
                   const Perfil& pf) {
    float fx = (float)geo.x, fy = (float)geo.y, fl = (float)geo.lado;
    int e = (int)(fl * 0.05f);
    RECT rc{geo.x - e, geo.y - e, geo.x + geo.lado + e, geo.y + geo.lado + e};
    BitBlt(l.dc, rc.left, rc.top, rc.right - rc.left, rc.bottom - rc.top,
           base.dc, rc.left, rc.top, SRCCOPY);
    {
        gp::Graphics g(l.dc);
        g.SetSmoothingMode(gp::SmoothingModeAntiAlias);
        g.SetInterpolationMode(gp::InterpolationModeBilinear);
        // Respira lento; con graves fuertes, late con cada golpe.
        float resp = 0.5f - 0.5f * (float)std::cos(t * (1.6 - 0.6 * pf.calma));
        float s = resp * (1 - pf.golpe) + pf.pulso * pf.golpe;
        float fuerza = std::min(1.0f, std::max(s, pf.pulso * pf.chispa));
        float sw = (float)std::sin(3.14159 * pf.fase) * pf.vaiven * fl * 0.012f;
        for (int i = 1; i <= 4; i++) {
            float m = i * e / 5.0f;
            gp::GraphicsPath aro;
            Redondo(aro, gp::RectF(fx - m, fy - m, fl + 2 * m, fl + 2 * m),
                    fl * 0.05f + m);
            gp::Pen luz(Tinta(geo.acento, (BYTE)(fuerza * 110 / i)), 3.0f);
            g.DrawPath(&luz, &aro);
        }
        if (geo.capa) {
            gp::GraphicsPath marco;
            Redondo(marco, gp::RectF(fx, fy, fl, fl), fl * 0.05f);
            g.SetClip(&marco);
            float d = fl * (1 + geo.zoom * (1 + 1.2f * pf.golpe) * s);
            g.DrawImage(geo.capa.get(), fx - (d - fl) / 2 + sw, fy - (d - fl), d, d);
        }
    }
    GdiFlush();
    return rc;
}

// -------------------------------------------------------------------- letra

std::vector<Verso> LeerLrc(const std::wstring& t) {
    std::vector<Verso> v;
    size_t a = 0;
    while (a < t.size()) {
        size_t b = t.find(L'\n', a);
        if (b == std::wstring::npos) b = t.size();
        std::wstring ln = t.substr(a, b - a);
        a = b + 1;

        std::vector<double> tiempos;
        size_t p = 0;
        while (p < ln.size() && ln[p] == L'[') {
            size_t q = ln.find(L']', p);
            int m;
            double s;
            if (q == std::wstring::npos ||
                swscanf(ln.c_str() + p, L"[%d:%lf", &m, &s) != 2) {
                break;
            }
            tiempos.push_back(m * 60 + s);
            p = q + 1;
        }
        while (p < ln.size() && iswspace(ln[p])) p++;
        std::wstring s = ln.substr(p);
        while (!s.empty() && iswspace(s.back())) s.pop_back();
        for (double q : tiempos) v.push_back({q, s});
    }
    std::stable_sort(v.begin(), v.end(), [](const Verso& x, const Verso& y) {
        return x.t < y.t;
    });
    return v;
}

std::wstring Bajar(const std::wstring& url, int& est) {
    est = 0;
    for (int intento = 0; intento < 2; intento++) {
        const WH_URL_CONTENT* r = Wh_GetUrlContent(url.c_str(), nullptr);
        if (!r) return L"";
        est = r->statusCode;
        std::wstring s;
        if (est == 200 && r->data) {
            s = winrt::to_hstring(std::string_view(r->data, r->length)).c_str();
        }
        Wh_FreeUrlContent(r);
        if (est != 503) return s;
        Sleep(1200);  // servidor ocupado
    }
    return L"";
}

std::wstring Sincronizada(const js::JsonObject& o) {
    if (o.HasKey(L"syncedLyrics") &&
        o.GetNamedValue(L"syncedLyrics").ValueType() ==
            js::JsonValueType::String) {
        return o.GetNamedString(L"syncedLyrics").c_str();
    }
    return L"";
}

// Quita " - Remastered", "(feat. ...)" y similares.
std::wstring Limpio(std::wstring s) {
    for (PCWSTR m : {L" - ", L" (", L" ["}) {
        size_t i = s.find(m);
        if (i != std::wstring::npos && i > 0) s.erase(i);
    }
    return s;
}

struct Res {
    std::wstring clave, aviso;
    std::vector<Verso> v;
};

Res Consultar(Pista p, std::wstring clave) {
    Res res{clave, L"", {}};
    int est = 0;
    bool respondio = false;
    try {
        const std::wstring api = L"https://lrclib.net/api/";
        std::wstring uno = p.artista.substr(0, p.artista.find_first_of(L",;"));
        std::wstring corto = Limpio(p.titulo);

        if (p.dur >= 1 && p.dur <= 3600) {
            std::wstring url = api + L"get?track_name=" + Codificar(p.titulo) +
                               L"&artist_name=" + Codificar(p.artista) +
                               L"&duration=" +
                               std::to_wstring((int)std::lround(p.dur));
            js::JsonObject o{nullptr};
            if (js::JsonObject::TryParse(Bajar(url, est), o)) {
                res.v = LeerLrc(Sincronizada(o));
            }
            respondio |= est == 200 || est == 404;
        }

        const std::wstring busquedas[] = {
            L"search?track_name=" + Codificar(p.titulo) + L"&artist_name=" +
                Codificar(p.artista),
            L"search?track_name=" + Codificar(corto) + L"&artist_name=" +
                Codificar(uno),
            L"search?q=" + Codificar(corto + L" " + uno),
        };
        for (auto const& b : busquedas) {
            if (!res.v.empty()) break;
            js::JsonArray arr{nullptr};
            bool ok = js::JsonArray::TryParse(Bajar(api + b, est), arr);
            respondio |= est == 200;
            if (!ok) {
                if (est == 0) break;  // sin conexion
                continue;
            }
            // La version con la duracion mas parecida.
            double mejor = 9;
            std::wstring elegida;
            for (auto const& it : arr) {
                if (it.ValueType() != js::JsonValueType::Object) continue;
                auto ob = it.GetObject();
                auto s = Sincronizada(ob);
                if (s.empty()) continue;
                double dif = 0;
                if (p.dur > 1) {
                    auto d = ob.GetNamedValue(L"duration", nullptr);
                    if (!d || d.ValueType() != js::JsonValueType::Number) {
                        continue;
                    }
                    dif = std::fabs(d.GetNumber() - p.dur);
                }
                if (dif < mejor) {
                    mejor = dif;
                    elegida = s;
                }
            }
            res.v = LeerLrc(elegida);
        }
    } catch (winrt::hresult_error const& e) {
        res.aviso = T(L"Error al leer la letra: ", L"Error reading lyrics: ");
        res.aviso += e.message().c_str();
    } catch (...) {
        res.aviso = T(L"Error al leer la letra", L"Error reading lyrics");
    }
    if (res.v.empty() && res.aviso.empty()) {
        if (respondio) {
            res.aviso = T(L"LRCLIB no tiene letra sincronizada de esta canción",
                         L"LRCLIB has no synced lyrics for this song");
        } else if (est == 0) {
            res.aviso = T(L"No hay conexión con LRCLIB", L"Cannot reach LRCLIB");
        } else {
            res.aviso = std::wstring(T(L"LRCLIB respondió con error ",
                                   L"LRCLIB returned error ")) +
                        std::to_wstring(est);
        }
    }
    return res;
}

// ------------------------------------------------------------------ Spotify

Pista LeerSpotify(mc::GlobalSystemMediaTransportControlsSessionManager& mgr,
                  const std::wstring& previa, bool conArte) {
    Pista p;
    for (auto const& s : mgr.GetSessions()) {
        if (Minus(s.SourceAppUserModelId().c_str()).find(L"spotify") ==
            std::wstring::npos) {
            continue;
        }
        bool toca =
            s.GetPlaybackInfo().PlaybackStatus() ==
            mc::GlobalSystemMediaTransportControlsSessionPlaybackStatus::Playing;
        if (!toca) continue;
        auto pr = s.TryGetMediaPropertiesAsync().get();
        if (!pr || pr.Title().empty()) continue;
        p.sonando = true;
        p.titulo = pr.Title().c_str();
        p.artista = pr.Artist().c_str();
        p.album = pr.AlbumTitle().c_str();

        auto tl = s.GetTimelineProperties();
        using seg = std::chrono::duration<double>;
        p.raw = seg(tl.Position()).count();
        p.dur = seg(tl.EndTime() - tl.StartTime()).count();
        p.edad = seg(winrt::clock::now() - tl.LastUpdatedTime()).count();
        p.sello = tl.LastUpdatedTime().time_since_epoch().count();

        // La portada solo se lee al cambiar de cancion.
        if (!conArte && p.titulo + L"|" + p.artista == previa) break;
        try {
            if (auto ref = pr.Thumbnail()) {
                auto in = ref.OpenReadAsync().get();
                uint64_t n = in.Size();
                if (n > 0 && n < 16 * 1024 * 1024) {
                    st::Buffer buf((uint32_t)n);
                    auto r = in.ReadAsync(buf, (uint32_t)n,
                                          st::InputStreamOptions::None)
                                 .get();
                    if (r.Length()) {
                        p.arte.assign(r.data(), r.data() + r.Length());
                    }
                }
            }
        } catch (...) {
        }
        break;
    }
    return p;
}

// --------------------------------------------------------- hilo de trabajo

void Publicar(HWND hw, const PL& l) {
    if (!l) return;
    {
        std::lock_guard<std::mutex> k(g_mx);
        g_cuadros[hw] = l;
    }
    ShowWindowAsync(hw, SW_SHOWNOACTIVATE);
    InvalidateRect(hw, nullptr, FALSE);
}

// Hay otra ventana al frente en ese monitor: se pausa hasta volver al escritorio.
bool Ocupado(const RECT& rc) {
    // Pantalla bloqueada o aviso de permisos: nada que dibujar.
    HDESK d = OpenInputDesktop(0, FALSE, DESKTOP_READOBJECTS);
    if (!d) return true;
    CloseDesktop(d);
    HWND f = GetForegroundWindow();
    if (!f || IsIconic(f) || !IsWindowVisible(f)) return false;
    WCHAR cl[64]{};
    GetClassNameW(f, cl, ARRAYSIZE(cl));
    // Escritorio y partes del shell: el usuario sigue "en el escritorio".
    static const PCWSTR libres[] = {
        L"Progman", L"WorkerW", L"Shell_TrayWnd", L"Shell_SecondaryTrayWnd",
        L"Windows.UI.Core.CoreWindow", L"XamlExplorerHostIslandWindow",
        L"TopLevelWindowForOverflowXamlIsland", L"NotifyIconOverflowWindow",
        L"#32768"};
    for (PCWSTR n : libres) {
        if (!wcscmp(cl, n)) return false;
    }
    DWORD pid = 0;
    GetWindowThreadProcessId(f, &pid);
    if (pid == GetCurrentProcessId()) return false;
    return MonitorFromWindow(f, MONITOR_DEFAULTTONULL) ==
           MonitorFromRect(&rc, MONITOR_DEFAULTTONULL);
}

// Pasa una zona ya dibujada al cuadro visible.
void Mostrar(HWND hw, Lienzo& cuadro, const Lienzo& tmp, const RECT& rc) {
    {
        std::lock_guard<std::mutex> k(g_mx);
        BitBlt(cuadro.dc, rc.left, rc.top, rc.right - rc.left,
               rc.bottom - rc.top, tmp.dc, rc.left, rc.top, SRCCOPY);
        GdiFlush();
    }
    InvalidateRect(hw, &rc, FALSE);
}

struct Paso {
    HWND hw;
    PL de, a;
    bool sube;
};

// Fundido suave entre dos cuadros.
void Animar(const std::vector<Paso>& pasos) {
    constexpr float kMs = 700;
    ULONGLONG t0 = GetTickCount64();
    std::vector<std::array<PL, 2>> bufs(pasos.size());
    unsigned n = 0;
    while (!pasos.empty()) {
        float t = std::min(1.0f, (GetTickCount64() - t0) / kMs);
        BLENDFUNCTION bf{AC_SRC_OVER, 0,
                         (BYTE)(255 * t * t * (3 - 2 * t)), 0};
        for (auto const& q : pasos) {
            int w = q.a->w, h = q.a->h;
            PL& slot = bufs[&q - pasos.data()][n & 1];
            if (!slot) slot = std::make_shared<Lienzo>(w, h);
            PL l = slot;
            if (!l->ok()) continue;
            BitBlt(l->dc, 0, 0, w, h, q.de->dc, 0, 0, SRCCOPY);
            float resto = (1 - t) * (1 - t) * (1 - t);
            int off = q.sube ? (int)(h * 0.05f * resto) : 0;
            AlphaBlend(l->dc, 0, off, w, h, q.a->dc, 0, 0, w, h, bf);
            GdiFlush();
            Publicar(q.hw, l);
        }
        n++;
        if (t >= 1 || WaitForSingleObject(g_evFin, 15) == WAIT_OBJECT_0) break;
    }
}

std::wstring RutaFondo(IDesktopWallpaper* dw, const RECT& rc) {
    if (!dw) return L"";
    std::wstring res;
    PWSTR ruta = nullptr;
    UINT n = 0;
    dw->GetMonitorDevicePathCount(&n);
    for (UINT i = 0; i < n && res.empty(); i++) {
        PWSTR id = nullptr;
        if (FAILED(dw->GetMonitorDevicePathAt(i, &id))) continue;
        RECT r{};
        if (SUCCEEDED(dw->GetMonitorRECT(id, &r)) && EqualRect(&r, &rc) &&
            SUCCEEDED(dw->GetWallpaper(id, &ruta)) && ruta) {
            res = ruta;
            CoTaskMemFree(ruta);
            ruta = nullptr;
        }
        CoTaskMemFree(id);
    }
    if (res.empty() && SUCCEEDED(dw->GetWallpaper(nullptr, &ruta)) && ruta) {
        res = ruta;
        CoTaskMemFree(ruta);
    }
    return res;
}

PL Papel(IDesktopWallpaper* dw, const RECT& rc, std::wstring* ruta = nullptr) {
    std::wstring r = RutaFondo(dw, rc);
    COLORREF col = 0;
    if (dw) dw->GetBackgroundColor(&col);
    if (ruta) *ruta = r;
    return DibujarEscritorio(rc.right - rc.left, rc.bottom - rc.top, r, col);
}

// Suscripcion a los eventos de una sesion de Spotify.
struct SubSes {
    mc::GlobalSystemMediaTransportControlsSession ses{nullptr};
    mc::GlobalSystemMediaTransportControlsSession::PlaybackInfoChanged_revoker r1;
    mc::GlobalSystemMediaTransportControlsSession::MediaPropertiesChanged_revoker r2;
    mc::GlobalSystemMediaTransportControlsSession::TimelinePropertiesChanged_revoker r3;
};

void Trabajo() {
    winrt::init_apartment(winrt::apartment_type::multi_threaded);
    SetThreadDpiAwarenessContext(DPI_AWARENESS_CONTEXT_PER_MONITOR_AWARE_V2);
    timeBeginPeriod(1);  // esperas precisas para un ritmo parejo
    SetThreadPriority(GetCurrentThread(), THREAD_PRIORITY_BELOW_NORMAL);
    {
        gp::FontFamily familia(L"Segoe UI");
        g_ff = &familia;
        winrt::com_ptr<IDesktopWallpaper> dw;
        CoCreateInstance(CLSID_DesktopWallpaper, nullptr, CLSCTX_ALL,
                         IID_PPV_ARGS(dw.put()));
        mc::GlobalSystemMediaTransportControlsSessionManager mgr{nullptr};
        Modelo mod;
        std::map<HWND, Cache> cache;
        std::vector<Verso> letra;
        std::wstring clave, aviso;
        Pista actual;
        unsigned gen = 0, ver = 0, verL = 1;
        ULONGLONG ultSon = 0, tCambio = 0, limArte = 0, tAnt = 0, tPoll = 0,
                  tCuadro = 0;
        bool pendiente = false, cambio = false, sonaba = false, vivo = false;
        std::future<Res> consulta;
        bool sinLetra = false;
        std::vector<Alerta> alertas;
        int ultAlerta = -9, idAlerta = 0;
        Audio audio;
        Perfil pf, pf0;  // pf0: todo en cero (sin efectos de ritmo)
        ULONGLONG tLogR = 0;
        // Cambio de cancion: 0 normal, 1 sale la tarjeta vieja, 2 fuera,
        // 3 entra la nueva.
        int fase = 0;
        double tFase = 0, dSale = 0.55;
        bool esperaCambio = false, construida = false, reiniciaFase = false;
        auto capturar = [&]() {  // guarda la tarjeta actual para que salga
            bool alguno = false;
            for (auto& par : cache) {
                Cache& q = par.second;
                if (!q.fg) continue;
                q.fgViejo = q.fg;
                q.fgRViejo[0] = q.fgR[0];
                q.fgRViejo[1] = q.fgR[1];
                q.palViejo = q.geo.pal;
                alguno = true;
            }
            return alguno;
        };
        std::vector<uint8_t> arteVieja;
        double reloj = 0, rawAnt = -1;
        long long selloAnt = -1;

        // Eventos de Windows en lugar de sondeo: el hilo duerme hasta que
        // cambia algo (sesion de medios, ventana al frente, ajustes, monitores).
        bool pausadoVentana = false;
        mc::GlobalSystemMediaTransportControlsSessionManager::SessionsChanged_revoker
            revMgr;
        std::vector<SubSes> subs;
        auto suscribir = [&]() {
            subs.clear();
            if (!mgr) return;
            for (auto const& se : mgr.GetSessions()) {
                if (Minus(se.SourceAppUserModelId().c_str()).find(L"spotify") ==
                    std::wstring::npos) {
                    continue;
                }
                subs.emplace_back();
                SubSes& q = subs.back();
                q.ses = se;
                q.r1 = se.PlaybackInfoChanged(winrt::auto_revoke, [](auto&&, auto&&) {
                    SetEvent(g_evDespierta);
                });
                q.r2 = se.MediaPropertiesChanged(winrt::auto_revoke, [](auto&&, auto&&) {
                    SetEvent(g_evDespierta);
                });
                q.r3 = se.TimelinePropertiesChanged(winrt::auto_revoke, [](auto&&, auto&&) {
                    SetEvent(g_evDespierta);
                });
            }
        };
        ULONGLONG sigFrame = 0;
        for (;;) {
            ULONGLONG ya = GetTickCount64();
            DWORD espera;
            if (vivo) {
                espera = sigFrame > ya ? (DWORD)(sigFrame - ya) : 0;
            } else if (pausadoVentana) {
                espera = 1000;  // otra ventana al frente: despierta el hook
            } else if (sonaba || ya - ultSon < 2500 || consulta.valid() ||
                       pendiente) {
                espera = 200;
            } else if (!mgr) {
                espera = 5000;  // reintentar la conexion con Windows
            } else {
                espera = 30000;  // reposo: solo despiertan los eventos
            }
            HANDLE hs[2] = {g_evFin, g_evDespierta};
            DWORD cual = vivo ? WaitForSingleObject(g_evFin, espera)
                              : WaitForMultipleObjects(2, hs, FALSE, espera);
            if (cual == WAIT_OBJECT_0) break;
            if (cual == WAIT_OBJECT_0 + 1) tPoll = 0;  // evento: revisar ya
            ULONGLONG ini = GetTickCount64();
            sigFrame = ini > sigFrame + 66 ? ini + 33 : sigFrame + 33;  // 30 fps
            try {
                Cfg c;
                std::vector<Vista> vistas;
                {
                    std::lock_guard<std::mutex> k(g_mx);
                    c = g_cfg;
                    vistas = g_vistas;
                }
                if (gen != g_gen) {
                    gen = g_gen;
                    cache.clear();
                    fase = 0;
                    esperaCambio = false;
                    alertas.clear();
                    ultAlerta = -9;
                    // La cancion sigue siendo la misma: no se vuelve a pedir la
                    // letra, salvo que se acabe de activar y falte.
                    if (c.letra && letra.empty() && !sinLetra &&
                        !consulta.valid() && !clave.empty()) {
                        pendiente = true;
                        tCambio = GetTickCount64() - 1500;
                    }
                }
                if (vistas.empty()) continue;

                // Otra ventana al frente en todos los monitores: no se hace
                // nada (ni audio, ni dibujo) hasta volver al escritorio.
                pausadoVentana = false;
                bool todasOcupadas = true;
                for (auto const& v : vistas) {
                    if (!Ocupado(v.rc)) {
                        todasOcupadas = false;
                        break;
                    }
                }
                if (todasOcupadas) {
                    audio.Cerrar();
                    vivo = false;
                    pausadoVentana = true;
                    continue;
                }

                ULONGLONG t = GetTickCount64();
                if (t - tPoll >= 350) {
                    tPoll = t;
                    Pista p;
                    try {
                        if (!mgr) {
                            mgr = mc::
                                GlobalSystemMediaTransportControlsSessionManager::
                                    RequestAsync()
                                        .get();
                            revMgr = mgr.SessionsChanged(
                                winrt::auto_revoke, [](auto&&, auto&&) {
                                    g_sesCambio = true;
                                    SetEvent(g_evDespierta);
                                });
                            g_sesCambio = true;
                        }
                        if (g_sesCambio.exchange(false)) suscribir();
                        p = LeerSpotify(mgr, clave,
                                        actual.arte.empty() ||
                                            GetTickCount64() - tCambio < 5000);
                    } catch (winrt::hresult_error const& e) {
                        Wh_Log(L"Spotify: %s", e.message().c_str());
                        mgr = nullptr;
                        revMgr = decltype(revMgr){};
                        subs.clear();
                    }

                    t = GetTickCount64();
                    if (p.sonando) {
                        ultSon = t;
                        std::wstring k = p.titulo + L"|" + p.artista;
                        if (k != clave) {
                            clave = k;
                            tCambio = t;
                            arteVieja = actual.arte;
                            actual = p;
                            letra.clear();
                            sinLetra = false;
                            alertas.clear();
                            ultAlerta = -9;
                            verL++;
                            pendiente = c.letra;
                            aviso = T(L"Buscando letra...", L"Searching for lyrics...");
                            cambio = true;
                            limArte = t + 1200;
                            reloj = 0;
                            ver++;
                            construida = false;
                            audio.Reiniciar();
                            if (c.animacion && c.fondoVivo && c.transicion) {
                                if (esperaCambio) {
                                    esperaCambio = false;  // ya salio antes
                                } else if ((fase == 0 || fase == 3) &&
                                           capturar()) {
                                    fase = 1;
                                    dSale = 0.55;
                                    tFase = t / 1000.0;
                                    reiniciaFase = true;
                                }
                            }
                        } else {
                            // La portada a veces llega despues que el titulo.
                            if (!p.arte.empty() && p.arte != actual.arte) {
                                actual.arte = p.arte;
                                ver++;
                            }
                            actual.dur = p.dur;
                            if (sonaba) reloj += (t - tAnt) / 1000.0;
                        }
                        // Reloj propio; se corrige cuando Spotify informa.
                        if (p.raw != rawAnt || p.sello != selloAnt) {
                            rawAnt = p.raw;
                            selloAnt = p.sello;
                            if (p.dur > 1) {
                                reloj = p.raw;
                                if (p.edad > 0 && p.edad < p.dur) {
                                    reloj += p.edad;
                                }
                            }
                        }
                    }
                    sonaba = p.sonando;
                    tAnt = t;
                }

                if (consulta.valid() &&
                    consulta.wait_for(std::chrono::seconds(0)) ==
                        std::future_status::ready) {
                    Res r = consulta.get();
                    if (r.clave == clave) {
                        letra = ConPausas(r.v);
                        sinLetra = letra.empty();
                        if (sinLetra) ver++;  // redibujar centrado
                        aviso = r.aviso;
                        verL++;
                    }
                }
                // Se espera un poco: la duracion puede llegar tarde.
                if (pendiente && !consulta.valid() && t - tCambio >= 1500) {
                    pendiente = false;
                    consulta = std::async(std::launch::async, Consultar, actual,
                                          clave);
                }

                if (sinLetra) c.letra = false;

                double dt = std::min((t - tCuadro) / 1000.0, 0.1);
                tCuadro = t;
                vivo = false;

                // Margen para que no parpadee al cambiar de cancion.
                if (!clave.empty() && t - ultSon < 1500) {
                    if (cambio && t < limArte &&
                        (actual.arte.empty() || actual.arte == arteVieja)) {
                        continue;
                    }
                    if ((c.barra || c.ritmo) && sonaba) audio.Leer();
                    if (c.ritmo) {
                        ActualizarPerfil(pf, audio, dt);
                        if (t - tLogR > 6000) {  // para ajustar los umbrales
                            tLogR = t;
                            Wh_Log(L"Ritmo: bpm=%.0f conf=%.2f graves=%.2f brillo=%.2f energia=%.2f | vel=%.2f golpe=%.2f vaiven=%.2f chispa=%.2f calma=%.2f",
                                   audio.bpm, audio.conf, audio.graves,
                                   audio.brillo, audio.energia, pf.vel, pf.golpe,
                                   pf.vaiven, pf.chispa, pf.calma);
                        }
                    }
                    double pos = reloj + (sonaba ? (t - tAnt) / 1000.0 : 0);
                    double posL = pos + c.desfase / 1000.0;
                    int i = -1;
                    while (i + 1 < (int)letra.size() && letra[i + 1].t <= posL) {
                        i++;
                    }
                    int meta = std::max(i, 0);
                    bool animando = false;
                    double ts = t / 1000.0;
                    const Perfil& pfv = c.ritmo ? pf : pf0;
                    if (c.animacion && c.fondoVivo && c.transicion) {
                        // Poco antes de terminar la cancion, la tarjeta ya sale.
                        if (fase == 0 && sonaba && !cambio && actual.dur > 8 &&
                            pos > 5 && actual.dur - pos <= 0.8 &&
                            actual.dur - pos > -1 && capturar()) {
                            fase = 1;
                            tFase = ts;
                            dSale = 0.8;
                            esperaCambio = true;
                        }
                        if (fase == 1 && reiniciaFase && ts - tFase > 3) {
                            reiniciaFase = false;  // no se pudo construir: seguir
                        }
                        if (fase == 1 && !reiniciaFase && ts - tFase >= dSale) {
                            fase = 2;
                            tFase = ts;
                        }
                        if (fase == 2) {
                            if (!esperaCambio && construida) {
                                fase = 3;
                                tFase = ts;
                            } else if (esperaCambio && ts - tFase > 4.5) {
                                esperaCambio = false;  // no hubo cambio: vuelve
                                fase = 3;
                                tFase = ts;
                            }
                        }
                        if (fase == 3 && ts - tFase >= 0.95) {
                            fase = 0;
                            for (auto& par : cache) par.second.fgViejo = nullptr;
                        }
                    } else {
                        fase = 0;
                    }
                    if (c.alertas && c.letra) {
                        if (i != ultAlerta) {
                            ultAlerta = i;
                            if (i >= 0 && i < (int)letra.size()) {
                                unsigned sem = verL * 131u + i * 4u;
                                float q = Azar(sem + 3);
                                alertas.push_back(
                                    {i, ts, -1.0, Azar(sem + 1), Azar(sem + 2),
                                     q < 0.5f ? 0 : q < 0.7f ? 1 : q < 0.85f ? 2 : 3,
                                     (int)(Azar(sem + 4) * 4) % 4, ++idAlerta});
                            }
                        }
                        int vivas = 0;
                        for (auto& a : alertas) vivas += a.mue < 0;
                        for (auto& a : alertas) {  // maximo 4 a la vez
                            if (vivas <= 4) break;
                            if (a.mue < 0) {
                                a.mue = ts;
                                vivas--;
                            }
                        }
                        alertas.erase(
                            std::remove_if(alertas.begin(), alertas.end(),
                                           [&](const Alerta& a) {
                                               return a.mue >= 0 &&
                                                      (!c.animacion ||
                                                       ts - a.mue > 0.95);
                                           }),
                            alertas.end());
                        for (auto& a : alertas) {
                            animando |= a.mue >= 0 || ts - a.nac < 0.25;
                        }
                        animando |= sonaba && i >= 0 && i < (int)letra.size() &&
                                    Avance(letra, i, posL) < 1;
                    }
                    std::wstring pie =
                        actual.dur > 1 || letra.empty()
                            ? L""
                            : T(L"Spotify no informa el tiempo de la canción",
                              L"Spotify does not report the song time");
                    double ahora = c.animacion ? GetTickCount64() / 1000.0 : 0;
                    std::vector<Paso> pasos;
                    std::vector<std::pair<HWND, PL>> salida;
                    auto texto = [&](Lienzo& dst, const Lienzo& bs,
                                     Cache& q) -> RECT {
                        if (c.alertas) {
                            return PintarAlertas(dst, bs, letra, alertas, ts,
                                                 c.animacion, actual.titulo,
                                                 aviso, posL, q.geo, q.ent);
                        }
                        return PintarLetra(dst, bs, letra, q.filas, q.foco, i,
                                           posL, aviso, pie, q.geo);
                    };
                    for (auto const& v : vistas) {
                        Cache& q = cache[v.hw];
                        int w = v.rc.right - v.rc.left;
                        int h = v.rc.bottom - v.rc.top;
                        bool nueva = !q.base || q.ver != ver;
                        if (!nueva && Ocupado(v.rc)) {
                            q.sucio = true;  // no gastar CPU si no se ve
                            continue;
                        }
                        PL papel;
                        if (nueva) {
                            {  // el fondo de escritorio se carga una sola vez
                                std::wstring ruta = RutaFondo(dw.get(), v.rc);
                                if (!q.papelC || q.papelRuta != ruta) {
                                    q.papelC = Papel(dw.get(), v.rc);
                                    q.papelRuta = ruta;
                                }
                                papel = q.papelC;
                            }
                            if (!papel) continue;
                            q.geo = Geo{};
                            q.base = DibujarBase(*papel, actual, c, mod,
                                                 q.geo,
                                                 sinLetra ? aviso : L"", &q.fg, q.fgR);
                            q.peq = std::make_shared<Lienzo>(std::max(32, w / 6),
                                                             std::max(18, h / 6));
                            q.tmp = std::make_shared<Lienzo>(c.fondoVivo ? 1 : w,
                                                             c.fondoVivo ? 1 : h);
                            if (!q.base || !q.tmp->ok()) {
                                q.base = nullptr;
                                continue;
                            }
                            q.ver = ver;
                            construida = true;
                            if (reiniciaFase) {  // la salida arranca ya construida la nueva
                                tFase = GetTickCount64() / 1000.0;
                                reiniciaFase = false;
                            }
                        }
                        bool fondoVivo = c.fondoVivo && q.fg && q.peq &&
                                         q.peq->ok();
                        bool otraLetra = q.verL != verL || nueva;
                        if (otraLetra) {
                            q.filas = Maquetar(*q.tmp, letra, w * 0.43f,
                                               h * 0.047f);
                            q.verL = verL;
                            q.foco = meta;
                        }
                        bool mueve = std::fabs(meta - q.foco) > 0.004;
                        if (std::fabs(meta - q.foco) > 3) {
                            q.foco = meta;  // salto en la cancion
                        } else {
                            q.foco += (meta - q.foco) * (1 - std::exp(-dt * 10));
                            if (std::fabs(meta - q.foco) <= 0.004) q.foco = meta;
                        }
                        bool canta = sonaba && i >= 0 && !letra.empty() &&
                                     Avance(letra, i, posL) < 1;
                        bool todoL = otraLetra || q.sucio || mueve ||
                                     q.linea != i;
                        if (nueva || fondoVivo) {
                            PL fin;
                            int fv = 0;
                            float pfase = 0;
                            if (fondoVivo) {  // dos cuadros que se alternan
                                if (!q.pp[0] || q.pp[0]->w != w ||
                                    q.pp[0]->h != h) {
                                    q.pp[0] = std::make_shared<Lienzo>(w, h);
                                    q.pp[1] = std::make_shared<Lienzo>(w, h);
                                }
                                q.ppi ^= 1;
                                fin = q.pp[q.ppi];
                                if (!fin->ok()) continue;
                                fv = fase;
                                if ((fv == 1 || fv == 2) && !q.fgViejo) fv = 0;
                                pfase = (float)std::clamp(
                                    (ts - tFase) / (fv == 1 ? dSale : 0.95), 0.0,
                                    1.0);
                                std::array<COLORREF, 4> pal = q.geo.pal;
                                if (q.fgViejo) {  // los colores cambian poco a poco
                                    if (fv == 1 || fv == 2) {
                                        pal = q.palViejo;
                                    } else if (fv == 3) {
                                        for (int k = 0; k < 4; k++) {
                                            pal[k] = Mezcla(q.palViejo[k],
                                                            q.geo.pal[k],
                                                            Suave(pfase));
                                        }
                                    }
                                }
                                ComponerFondo(*fin, q, c.ritmo ? pf.tBg : ts, audio.niv, pal,
                                              fv == 0, pfv);
                            } else {
                                fin = std::make_shared<Lienzo>(w, h);
                                if (!fin->ok()) continue;
                                BitBlt(fin->dc, 0, 0, w, h, q.base->dc, 0, 0,
                                       SRCCOPY);
                            }
                            const Lienzo& bs = fondoVivo ? *fin : *q.base;
                            if (c.letra) {
                                texto(*fin, bs, q);
                            }
                            if (fv == 0) {
                                if (c.barra && actual.dur > 1) {
                                    PintarBarra(*fin, bs, q.geo, pos,
                                                actual.dur, audio.niv);
                                }
                                if (c.animacion) {
                                    PintarPortada(*fin, bs, q.geo, ahora, pfv);
                                }
                            } else {
                                TarjetaFase(*fin, q, fv, pfase);
                            }
                            if (c.animacion && nueva && fv == 0) {
                                pasos.push_back(
                                    {v.hw, q.cuadro ? q.cuadro : papel, fin,
                                     true});
                            }
                            q.cuadro = fin;
                            salida.push_back({v.hw, fin});
                        } else {
                            if (c.letra && (todoL || (c.alertas ? animando : canta))) {
                                RECT r = texto(*q.tmp, *q.base, q);
                                Mostrar(v.hw, *q.cuadro, *q.tmp, r);
                            }
                            if (c.barra && actual.dur > 1) {
                                RECT r = PintarBarra(*q.tmp, *q.base, q.geo,
                                                     pos, actual.dur, audio.niv);
                                Mostrar(v.hw, *q.cuadro, *q.tmp, r);
                            }
                            if (c.animacion) {
                                RECT r = PintarPortada(*q.tmp, *q.base, q.geo, ahora, pfv);
                                Mostrar(v.hw, *q.cuadro, *q.tmp, r);
                            }
                        }
                        vivo |= sonaba && (c.animacion || c.barra || mueve || canta || animando ||
                                         fondoVivo);
                        q.linea = i;
                        q.sucio = false;
                    }
                    Animar(pasos);
                    for (auto const& [hw, fin] : salida) Publicar(hw, fin);
                    cambio = false;
                } else {
                    // Sin musica: desvanecer y dejar el fondo original.
                    audio.Cerrar();
                    fase = 0;
                    esperaCambio = false;
                    std::vector<Paso> pasos;
                    for (auto const& v : vistas) {
                        auto it = cache.find(v.hw);
                        if (c.animacion && it != cache.end() &&
                            it->second.cuadro && !Ocupado(v.rc)) {
                            if (PL papel = Papel(dw.get(), v.rc)) {
                                pasos.push_back(
                                    {v.hw, it->second.cuadro, papel,
                                     false});
                            }
                        }
                    }
                    Animar(pasos);
                    for (auto const& v : vistas) {
                        if (IsWindowVisible(v.hw)) {
                            ShowWindowAsync(v.hw, SW_HIDE);
                        } else {  // ya oculta: soltar el ultimo cuadro
                            std::lock_guard<std::mutex> k(g_mx);
                            g_cuadros.erase(v.hw);
                        }
                    }
                    // Libera la memoria.
                    for (auto& [hw, q] : cache) {
                        q.base = q.cuadro = q.tmp = q.fgViejo = nullptr;
                        q.fg = q.peq = q.pp[0] = q.pp[1] = q.papelC = nullptr;
                        q.ent.clear();
                    }
                }
            } catch (winrt::hresult_error const& e) {
                Wh_Log(L"Error %08X: %s", (unsigned)e.code(),
                       e.message().c_str());
            } catch (...) {
                Wh_Log(L"Unknown error");
            }
        }
        g_ff = nullptr;
    }
    timeEndPeriod(1);
    winrt::uninit_apartment();
}

// ---------------------------------------------------------- ventanas (UI)

HWND g_padre, g_iconos, g_atras;
bool g_nuevo;  // escritorio de Windows 11 24H2 o posterior

constexpr UINT WM_REVISAR = WM_APP + 1;

// Pide al hilo de ventanas que revise monitores y escritorio.
void PedirRevisar() { PostThreadMessageW(g_tidUi, WM_REVISAR, 0, 0); }

// Cambio de ventana al frente o de escritorio (bloqueo): despierta al hilo de
// trabajo, que asi no necesita revisar nada por su cuenta.
void CALLBACK HookFg(HWINEVENTHOOK, DWORD, HWND, LONG, LONG, DWORD, DWORD) {
    SetEvent(g_evDespierta);
}

// Ventana oculta de nivel superior: recibe los avisos de Windows de que
// cambiaron los monitores o de que Explorer se reinicio.
LRESULT CALLBACK ProcSis(HWND hw, UINT m, WPARAM wp, LPARAM lp) {
    if (m == WM_DISPLAYCHANGE || (g_msgTaskbar && m == g_msgTaskbar)) {
        PedirRevisar();
        return 0;
    }
    return DefWindowProcW(hw, m, wp, lp);
}

LRESULT CALLBACK Proc(HWND hw, UINT m, WPARAM wp, LPARAM lp) {
    switch (m) {
        case WM_NCHITTEST:
            return HTTRANSPARENT;
        case WM_ERASEBKGND:
            return 1;
        case WM_DESTROY:  // Explorer cerro su escritorio: hay que volver a crear
            if (!g_cerrando) PedirRevisar();
            break;
        case WM_PAINT: {
            PAINTSTRUCT ps;
            HDC dc = BeginPaint(hw, &ps);
            {
                std::lock_guard<std::mutex> k(g_mx);
                auto it = g_cuadros.find(hw);
                if (it != g_cuadros.end()) {
                    BitBlt(dc, 0, 0, it->second->w, it->second->h,
                           it->second->dc, 0, 0, SRCCOPY);
                }
            }
            EndPaint(hw, &ps);
            return 0;
        }
    }
    return DefWindowProcW(hw, m, wp, lp);
}

bool BuscarEscritorio() {
    HWND prog = GetShellWindow();
    if (!prog) prog = FindWindowW(L"Progman", nullptr);
    if (!prog) return false;
    DWORD_PTR r;
    SendMessageTimeoutW(prog, 0x052C, 0xD, 0, SMTO_ABORTIFHUNG, 1000, &r);
    SendMessageTimeoutW(prog, 0x052C, 0xD, 1, SMTO_ABORTIFHUNG, 1000, &r);

    g_iconos = nullptr;
    HWND anfitrion = nullptr;
    HWND w = nullptr;
    while ((w = FindWindowExW(nullptr, w, nullptr, nullptr))) {
        HWND d = FindWindowExW(w, nullptr, L"SHELLDLL_DefView", nullptr);
        DWORD a = 0, b = 0;
        GetWindowThreadProcessId(w, &a);
        GetWindowThreadProcessId(prog, &b);
        if (d && a == b) {
            anfitrion = w;
            g_iconos = d;
            break;
        }
    }
    if (!g_iconos) return false;

    g_atras = FindWindowExW(anfitrion, nullptr, L"WorkerW", nullptr);
    g_nuevo = (GetWindowLongPtrW(anfitrion, GWL_EXSTYLE) &
               WS_EX_NOREDIRECTIONBITMAP) ||
              g_atras;
    g_padre = g_nuevo ? anfitrion
                      : FindWindowExW(nullptr, anfitrion, L"WorkerW", nullptr);
    return g_padre != nullptr;
}

void Ordenar(HWND hw) {
    if (!g_nuevo) {
        SetWindowPos(hw, HWND_BOTTOM, 0, 0, 0, 0,
                     SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE);
        return;
    }
    // Debajo de los iconos y encima del fondo de Windows.
    for (HWND w = GetWindow(g_iconos, GW_HWNDNEXT); w;
         w = GetWindow(w, GW_HWNDNEXT)) {
        if (w == hw) return;
        if (w == g_atras) break;
    }
    SetWindowPos(hw, g_iconos, 0, 0, 0, 0,
                 SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE);
}

BOOL CALLBACK UnMonitor(HMONITOR, HDC, LPRECT r, LPARAM p) {
    ((std::vector<RECT>*)p)->push_back(*r);
    return TRUE;
}

void Cerrar() {
    std::vector<Vista> v;
    {
        std::lock_guard<std::mutex> k(g_mx);
        v.swap(g_vistas);
    }
    g_cerrando = true;
    for (auto& q : v) {
        if (IsWindow(q.hw)) DestroyWindow(q.hw);
    }
    g_cerrando = false;
    std::lock_guard<std::mutex> k(g_mx);
    g_cuadros.clear();
}

void Revisar() {
    std::vector<RECT> mons;
    EnumDisplayMonitors(nullptr, nullptr, UnMonitor, (LPARAM)&mons);

    std::vector<Vista> act;
    {
        std::lock_guard<std::mutex> k(g_mx);
        act = g_vistas;
    }
    bool igual = !act.empty() && act.size() == mons.size();
    for (size_t i = 0; igual && i < act.size(); i++) {
        igual = IsWindow(act[i].hw) && GetParent(act[i].hw) == g_padre &&
                EqualRect(&act[i].rc, &mons[i]);
    }
    if (igual) {
        for (auto& v : act) Ordenar(v.hw);
        return;
    }

    Cerrar();
    if (!BuscarEscritorio()) {
        Wh_Log(L"Desktop window not found");
        return;
    }
    std::vector<Vista> nuevas;
    for (auto const& r : mons) {
        POINT o{r.left, r.top};
        MapWindowPoints(nullptr, g_padre, &o, 1);
        HWND hw = CreateWindowExW(
            WS_EX_NOACTIVATE | WS_EX_TRANSPARENT | WS_EX_NOPARENTNOTIFY |
                (g_nuevo ? WS_EX_LAYERED : 0),
            // En el escritorio nuevo no usar WS_CLIPSIBLINGS: la capa de
            // iconos cubre toda la pantalla y no se pintaria nada.
            kClase, L"", WS_CHILD | (g_nuevo ? 0 : WS_CLIPSIBLINGS), o.x, o.y,
            r.right - r.left, r.bottom - r.top, g_padre, nullptr,
            GetModuleHandleW(nullptr), nullptr);
        if (!hw) {
            Wh_Log(L"CreateWindowEx: %u", GetLastError());
            continue;
        }
        if (g_nuevo) SetLayeredWindowAttributes(hw, 0, 255, LWA_ALPHA);
        Ordenar(hw);
        nuevas.push_back({hw, r});
    }
    {
        std::lock_guard<std::mutex> k(g_mx);
        g_vistas = nuevas;
    }
    g_gen++;
    SetEvent(g_evDespierta);
}

void Interfaz() {
    SetThreadDpiAwarenessContext(DPI_AWARENESS_CONTEXT_PER_MONITOR_AWARE_V2);
    MSG m;
    PeekMessageW(&m, nullptr, 0, 0, PM_NOREMOVE);
    g_tidUi = GetCurrentThreadId();
    SetEvent(g_evListo);

    HINSTANCE inst = GetModuleHandleW(nullptr);
    WNDCLASSW wc{};
    wc.lpfnWndProc = Proc;
    wc.hInstance = inst;
    wc.lpszClassName = kClase;
    RegisterClassW(&wc);
    const WCHAR* kClaseSis = L"FondoSpotifySys_" WH_MOD_ID;
    WNDCLASSW ws{};
    ws.lpfnWndProc = ProcSis;
    ws.hInstance = inst;
    ws.lpszClassName = kClaseSis;
    RegisterClassW(&ws);
    g_msgTaskbar = RegisterWindowMessageW(L"TaskbarCreated");
    g_hwSis = CreateWindowExW(WS_EX_TOOLWINDOW, kClaseSis, L"", WS_POPUP, 0, 0, 0,
                              0, nullptr, nullptr, inst, nullptr);
    g_hook1 = SetWinEventHook(EVENT_SYSTEM_FOREGROUND, EVENT_SYSTEM_FOREGROUND,
                              nullptr, HookFg, 0, 0, WINEVENT_OUTOFCONTEXT);
    g_hook2 = SetWinEventHook(EVENT_SYSTEM_DESKTOPSWITCH,
                              EVENT_SYSTEM_DESKTOPSWITCH, nullptr, HookFg, 0, 0,
                              WINEVENT_OUTOFCONTEXT);

    // Solo se usa un temporizador si no se encontro el escritorio (por ejemplo,
    // mientras Explorer arranca): se reintenta cada 2 s hasta lograrlo.
    UINT_PTR reintento = 0;
    auto revisar = [&]() {
        Revisar();
        bool vacio;
        {
            std::lock_guard<std::mutex> k(g_mx);
            vacio = g_vistas.empty();
        }
        if (vacio && !reintento) {
            reintento = SetTimer(nullptr, 0, 2000, nullptr);
        } else if (!vacio && reintento) {
            KillTimer(nullptr, reintento);
            reintento = 0;
        }
    };
    revisar();
    while (GetMessageW(&m, nullptr, 0, 0) > 0) {
        if (!m.hwnd && (m.message == WM_REVISAR || m.message == WM_TIMER)) {
            revisar();
        } else {
            DispatchMessageW(&m);
        }
    }
    if (reintento) KillTimer(nullptr, reintento);
    if (g_hook1) UnhookWinEvent(g_hook1);
    if (g_hook2) UnhookWinEvent(g_hook2);
    if (g_hwSis) DestroyWindow(g_hwSis);
    Cerrar();
    UnregisterClassW(kClaseSis, inst);
    UnregisterClassW(kClase, inst);
}

// ---------------------------------------------------------------------- mod

void Ajustes() {
    Cfg c;
    c.umbral = std::clamp(Wh_GetIntSetting(L"umbral"), 10, 90);
    c.desfase = Wh_GetIntSetting(L"desfase");
    PCWSTR tema = Wh_GetStringSetting(L"tema");
    c.alertas = tema && !wcscmp(tema, L"alertas");
    Wh_FreeStringSetting(tema);
    c.fondoVivo = Wh_GetIntSetting(L"fondoVivo");
    c.transicion = Wh_GetIntSetting(L"transicion");
    c.ritmo = Wh_GetIntSetting(L"ritmo");
    c.ia = Wh_GetIntSetting(L"ia");
    c.letra = Wh_GetIntSetting(L"letra");
    c.logo = Wh_GetIntSetting(L"logo");
    c.animacion = Wh_GetIntSetting(L"animacion");
    c.barra = Wh_GetIntSetting(L"barra");
    std::lock_guard<std::mutex> k(g_mx);
    g_cfg = c;
}

BOOL WhTool_ModInit() {
    gp::GdiplusStartupInput in;
    if (gp::GdiplusStartup(&g_gdip, &in, nullptr) != gp::Ok) return FALSE;
    Ajustes();
    g_evFin = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    g_evListo = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    g_evDespierta = CreateEventW(nullptr, FALSE, FALSE, nullptr);  // auto-reset
    g_es = PRIMARYLANGID(GetUserDefaultUILanguage()) == LANG_SPANISH;
    g_hiloUi = std::thread(Interfaz);
    WaitForSingleObject(g_evListo, INFINITE);
    g_hiloTrab = std::thread(Trabajo);
    return TRUE;
}

void WhTool_ModSettingsChanged() {
    Ajustes();
    g_gen++;
    SetEvent(g_evDespierta);
}

void WhTool_ModUninit() {
    SetEvent(g_evFin);
    if (g_hiloTrab.joinable()) g_hiloTrab.join();
    PostThreadMessageW(g_tidUi, WM_QUIT, 0, 0);
    if (g_hiloUi.joinable()) g_hiloUi.join();
    CloseHandle(g_evFin);
    CloseHandle(g_evListo);
    CloseHandle(g_evDespierta);
    gp::GdiplusShutdown(g_gdip);
}

////////////////////////////////////////////////////////////////////////////////
// Windhawk tool mod implementation for mods which don't need to inject to other
// processes or hook other functions. Context:
// https://github.com/ramensoftware/windhawk/wiki/Mods-as-tools:-Running-mods-in-a-dedicated-process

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

// ==WindhawkMod==
// @id              tocadiscos-pixel
// @name            Pixel Jukebox
// @name:es         Tocadiscos Pixel
// @description     A pixel art jukebox with album art, animated notes and media controls on the Windows 11 taskbar.
// @description:es  Tocadiscos con notas verticales y controles en la barra de Windows 11.
// @version         1.3.1
// @author          Lucapim
// @github          https://github.com/Lucapim
// @include         explorer.exe
// @architecture    x86-64
// @compilerOptions -lole32 -loleaut32 -lruntimeobject -lkernel32 -luser32 -lgdi32 -lshlwapi -lwindowscodecs -luuid
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Pixel Jukebox

Display the current track, artist and pixelated cover on the left of the primary Windows 11 taskbar. Designed for x64 systems with a horizontal taskbar and centered icons. If the weather widget overlaps the player, increase the left margin or turn off Widgets.

![Pixel Jukebox preview](https://raw.githubusercontent.com/Lucapim/tocadiscos-pixel/v1.3.0/demo.gif)

Click the widget to open the player. Drag the progress bar to seek. Space toggles playback and the arrow keys skip five seconds. Click the large jukebox or press Esc to close. Available controls depend on the Windows media session.

Settings apply immediately. Adjust the size, notes, text and animation, or try floating mode if another taskbar mod interferes. Disable any local copy before installing the catalog version.

The bundled Monocraft glyphs are licensed under SIL OFL 1.1. The jukebox artwork belongs to the respective Minecraft rights holders. This independent project is not affiliated with Mojang or Microsoft.

## Español · Tocadiscos Pixel

Para Windows 11 x64, barra principal horizontal e iconos centrados.
Si el tiempo ocupa la esquina izquierda, oculta Widgets en la configuración
de la barra de tareas o sube el margen en los ajustes del mod.

Pulsa el bloque para abrir el reproductor y el tocadiscos grande para cerrarlo. Espacio pausa o continúa, las
flechas avanzan o retroceden 5 segundos, Esc cierra el panel. Arrastra la
barra para buscar. Los controles dependen de la sesión multimedia de Windows.
La miniatura se integra en la barra y se oculta al abrir el reproductor.
En Ajustes puedes cambiar el tamaño, las notas, el texto y la animación.
Si otro mod modifica la barra y hay problemas, prueba el modo flotante.
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- Width: 284
  $name: Widget width
  $name:es: Ancho del bloque
  $description: 180 to 480 pixels at 100% display scaling.
  $description:es: Entre 180 y 480 píxeles a escala del 100 %.
- Offset: 8
  $name: Left margin
  $name:es: Margen izquierdo
  $description: Increase this value to leave room for Widgets.
  $description:es: Sube este valor si mantienes Widgets visible.
- BlockSize: 40
  $name: Compact jukebox size
  $name:es: Tamaño del tocadiscos pequeño
  $description: 20 to 46 pixels, limited by the available height.
  $description:es: De 20 a 46 píxeles. Se limita a la altura disponible.
- ExpandMs: 150
  $name: Expansion duration
  $name:es: Duración de la expansión
  $description: 0 to 800 milliseconds. Set to 0 to open instantly.
  $description:es: De 0 a 800 milisegundos. Usa 0 para abrir al instante.
- KeepMini: false
  $name: Keep the compact widget visible while the player is open
  $name:es: Mantener el bloque pequeño con el panel abierto
- MiniNote: 2
  $name: Compact note size
  $name:es: Tamaño de la nota pequeña
  $description: 1 to 4. Each step adds 8 pixels of height.
  $description:es: De 1 a 4. Cada nivel añade 8 píxeles de alto.
- PanelNote: 5
  $name: Expanded note size
  $name:es: Tamaño de la nota del panel
  $description: 1 to 8. Each step adds 8 pixels of height.
  $description:es: De 1 a 8. Cada nivel añade 8 píxeles de alto.
- Overflow: 26
  $name: Note height above the frame
  $name:es: Altura de las notas sobre el marco
  $description: 0 to 100 pixels. Set to 0 to keep notes inside the frame.
  $description:es: De 0 a 100 píxeles. Con 0 se quedan dentro del marco.
- PeriodMs: 880
  $name: Time between notes
  $name:es: Intervalo entre notas
  $description: 300 to 3000 milliseconds. Notes rise vertically.
  $description:es: De 300 a 3000 milisegundos. Cada nota sube en vertical.
- MiniText: 100
  $name: Compact text size
  $name:es: Tamaño del texto pequeño
  $description: 80% to 110%. Scales both the title and artist.
  $description:es: Del 80 al 110 %. El título y el artista cambian juntos.
- HardEdges: false
  $name: Disable text smoothing
  $name:es: Desactivar el suavizado del texto
  $description: Leave off for smoother text at fractional display scales.
  $description:es: Mantén esta opción desactivada para suavizar los trazos a escalas fraccionarias.
- Floating: false
  $name: Use floating compatibility mode
  $name:es: Usar el modo flotante de compatibilidad
  $description: By default the widget is embedded in the taskbar. Enable this if another mod interferes.
  $description:es: Por defecto el bloque se integra en la barra de Windows. Activa esta opción si otro mod interfiere.
- Cover: 22
  $name: Cover resolution
  $name:es: Resolución de la portada
  $description: 8 to 40. Lower values produce larger pixels.
  $description:es: De 8 a 40. Cuanto menor sea el valor, más grandes se verán los píxeles.
- Font: Minecraft
  $name: Font family
  $name:es: Fuente instalada
  $description: Minecraft uses the local font if available, otherwise the bundled Monocraft glyphs. Enter Monocraft to always use the bundled glyphs.
  $description:es: Minecraft usa la fuente local si existe y Monocraft integrada en caso contrario. Escribe Monocraft para usar siempre la integrada.
*/
// ==/WindhawkModSettings==

#include <algorithm>
#include <optional>
#include <utility>
#include <array>
#include <string_view>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <memory>
#include <mutex>
#include <string>
#include <vector>
#ifdef _WIN32
#include <windows.h>
#include <windowsx.h>
#include <shlwapi.h>
#include <wincodec.h>
#include <winrt/Windows.Foundation.h>
#include <winrt/Windows.Foundation.Collections.h>
#include <winrt/Windows.Storage.Streams.h>
#include <winrt/Windows.Media.Control.h>
#undef min
#undef max
#endif

namespace pixel {
using std::clamp;
using std::wstring;
using Color = uint32_t;
constexpr int PW = 480, PH = 220;
constexpr double pi = 3.141592653589793;
struct Options {
    int width = 284, offset = 8, resolution = 22;
    int block = 40, miniNote = 2, panelNote = 5, overflow = 26, text = 100;
    double duration = .15, period = .88;
    bool keepMini = false, hardEdges = false, floating = false;
    wstring font = L"Minecraft";
} opt;

// Settings callbacks run outside the drawing thread. Only the drawing thread
// replaces opt after startup. A burst of saves needs just the last snapshot.
struct SettingsInbox {
    std::mutex mutex;
    std::optional<Options> latest;
    void publish(Options value) {
        std::lock_guard lock(mutex);
        latest = std::move(value);
    }
    bool apply(Options& current) {
        std::lock_guard lock(mutex);
        if (!latest)
            return false;
        current = std::move(*latest);
        latest.reset();
        return true;
    }
} settings;
int coverResolution = 22;  // protected by shared while the worker runs

int ir(double v) {
    return int(std::lround(v + 1e-7));
}
int ch(Color c, int shift) {
    return (c >> shift) & 255;
}
Color rgb(int r, int g, int b) {
    return (clamp(r, 0, 255) << 16) | (clamp(g, 0, 255) << 8) | clamp(b, 0, 255);
}
Color mix(Color a, Color b, double t) {
    auto f = [&](int s) { return ir(ch(a, s) * (1 - t) + ch(b, s) * t); };
    return rgb(f(16), f(8), f(0));
}
Color shade(Color c, double f) {
    return rgb(ir(ch(c, 16) * f), ir(ch(c, 8) * f), ir(ch(c, 0) * f));
}
struct Image {
    int w = 0, h = 0;
    std::vector<Color> px;
    Image() = default;
    Image(int W, int H) : w(W), h(H), px(size_t(W) * H) {}
    Color& at(int x, int y) { return px[y * w + x]; }
    Color get(int x, int y) const { return px[clamp(y, 0, h - 1) * w + clamp(x, 0, w - 1)]; }
    Color sample(double x, double y) const {
        int u = int(floor(x)), v = int(floor(y));
        return mix(mix(get(u, v), get(u + 1, v), x - u),
                   mix(get(u, v + 1), get(u + 1, v + 1), x - u), y - v);
    }
};
struct Canvas : Image {
    double s;
    Canvas(int W, int H, double scale) : Image(ir(W * scale), ir(H * scale)), s(scale) {}
    int p(double x) const { return ir(x * s); }
    void box(double x, double y, double width, double height, Color c) {
        int l = clamp(p(x), 0, w), r = clamp(p(x + width), 0, w);
        if (r <= l)
            return;
        for (int j = std::max(0, p(y)); j < std::min(h, p(y + height)); j++)
            std::fill_n(&at(l, j), r - l, c | 0xff000000);
    }
    // Signed distance coverage at the pixel center. Edge colors in a
    // layered Win32 window must already be multiplied by their alpha.
    void paint(int x, int y, Color color, double opacity) {
        if (x < 0 || y < 0 || x >= w || y >= h || opacity <= 0)
            return;
        at(x, y) = 0xff000000 | (opacity >= 1 ? color : mix(at(x, y), color, opacity));
    }
    void disk(double cx, double cy, double radius, Color color) {
        double r = radius * s;
        for (int j = p(cy - radius) - 1; j <= p(cy + radius); j++)
            for (int i = p(cx - radius) - 1; i <= p(cx + radius); i++) {
                double dx = i + .5 - cx * s, dy = j + .5 - cy * s;
                paint(i, j, color, r + .5 - sqrt(dx * dx + dy * dy));
            }
    }
    void triangle(double cx, double cy, int dir, Color color) {
        for (int y = p(cy - 11); y <= p(cy + 11); y++)
            for (int x = p(cx - 10); x <= p(cx + 10); x++) {
                double dx = (x + .5 - cx * s) * dir, dy = fabs(y + .5 - cy * s);
                double distance = std::min(dx + 8 * s, (10 * (8 * s - dx) - 16 * dy) / sqrt(356.));
                paint(x, y, color, clamp(distance + .5, 0., 1.));
            }
    }
    void corners(double radius, Color edge) {
        const double r = radius * s, stroke = std::max(1., .83 * s);
        for (int y = 0; y < h; y++) {
            double dy = std::max(0., r - std::min(y + .5, h - y - .5));
            int end = dy > 0 ? (w + 1) / 2 : int(ceil(r)) + 1;
            for (int x = 0; x < end; x++) {
                double dx = std::max(0., r - (x + .5));
                double d = r - sqrt(dx * dx + dy * dy);
                if (d > stroke + .5)
                    break;
                double outside = clamp(d + .5, 0., 1.);
                double inside = clamp(d + .5 - stroke, 0., 1.);
                auto apply = [&](int xx) {
                    Color ink = mix(edge, at(xx, y), inside);
                    at(xx, y) = (Color(ir(255 * outside)) << 24) | shade(ink, outside);
                };
                apply(x);
                if (x != w - 1 - x)
                    apply(w - 1 - x);
            }
        }
    }
};
const Image& originalBlock();

// Straight from the 300 x 300 canvas, including its transparent margins.
// Area filtering averages covered texels without stretching either axis.
Image blockAt(int n) {
    const auto& src = originalBlock();
    Image out(n, n);
    double step = double(src.w) / n;
    for (int j = 0; j < n; j++)
        for (int i = 0; i < n; i++) {
            double x0 = i * step, x1 = (i + 1) * step, y0 = j * step, y1 = (j + 1) * step;
            double a = 0, r = 0, g = 0, b = 0;
            for (int y = int(y0); y < y1 && y < src.h; y++)
                for (int x = int(x0); x < x1 && x < src.w; x++) {
                    auto c = src.get(x, y);
                    if (!(c >> 24))
                        continue;
                    double amount = (std::min(x1, x + 1.) - std::max(x0, double(x))) *
                                    (std::min(y1, y + 1.) - std::max(y0, double(y)));
                    a += amount;
                    r += amount * ch(c, 16);
                    g += amount * ch(c, 8);
                    b += amount * ch(c, 0);
                }
            if (a > 0)
                out.at(i, j) = (Color(ir(255 * a / (step * step))) << 24) |
                               rgb(ir(r / a), ir(g / a), ir(b / a));
        }
    return out;
}
void jukebox(Canvas& a, double x, double y, double size) {
    static Image cache[3];
    int n = a.p(size);
    auto& block = cache[size < 45 ? 0 : size == 160 ? 1 : 2];
    if (n != block.w)
        block = blockAt(n);
    int left = a.p(x), top = a.p(y);
    for (int j = 0; j < n; j++)
        for (int i = 0; i < n; i++) {
            auto c = block.get(i, j);
            if (!(c >> 24))
                continue;
            int xx = left + i, yy = top + j;
            if (xx < 0 || xx >= a.w || yy < 0 || yy >= a.h)
                continue;
            if (a.at(xx, yy) == 0)
                a.at(xx, yy) = c;
            else
                a.paint(xx, yy, c & 0xffffff, ch(c, 24) / 255.);
        }
}
// The part of a note above the frame lives in a separate click-through
// surface. Keep the card's hit rectangle and the seek coordinates intact.
struct Spill {
    Canvas ink;
    int left = 0;
    bool used = false;
    explicit Spill(double scale) : ink(56, opt.overflow, scale) {}
};
struct Note {
    double x, y, slot, q, alpha;
    int color;
};
Note risingNote(double cx, double top, double size, double t) {
    double tick = t / opt.period;
    double phase = tick - floor(tick);
    double slot = top + size * (68. / 300);
    double rise = 1 - pow(1 - phase, 1.45);
    double k = clamp((size - 46) / 114., 0., 1.);
    double q = opt.miniNote + (opt.panelNote - opt.miniNote) * k;
    double range = slot + opt.overflow;
    q = std::min(q, range / 8.);
    // Reveal the note from the record slot, also with zero overflow.
    double y = slot - rise * range;
    return {cx, std::max(-double(opt.overflow), y), slot,
            q,  clamp((1 - phase) / .25, 0., 1.),   int(fmod(floor(tick), 12))};
}
void notes(Canvas& a, double cx, double top, double size, double t, Spill* spill = nullptr) {
    static constexpr Color palette[] = {0xffda13, 0x39e554, 0x50baff, 0xff6959, 0xc585ff, 0x58f6bc,
                                        0xff922a, 0x64dcff, 0xff519f, 0xa4ec29, 0x8680ff, 0xff4646};
    constexpr int sprite[] = {6, 7, 5, 4, 4, 4, 28, 28};
    auto note = risingNote(cx, top, size, t);
    double q = note.q;
    if (spill)
        spill->left = a.p(cx - 28);
    Color base = palette[note.color];
    for (int pass = 0; pass < 2; pass++) {
        double offset = pass ? 0 : q * .76;
        for (int j = 0; j < 8; j++)
            for (int i = 0; i < 5; i++) {
                if (!(sprite[j] & (16 >> i)))
                    continue;
                double u = note.x + (i - 2.5) * q + offset, v = note.y + j * q + offset;
                double bottom = std::min(v + q, note.slot + offset);
                if (bottom <= v)
                    continue;
                Color ink = pass ? shade(base, (i == 0 || i == 4 || j == 7) ? .68 : 1.) : 0x241723;
                for (int py = a.p(v); py < a.p(bottom); py++)
                    for (int px = a.p(u); px < a.p(u + q); px++) {
                        if (py >= 0)
                            a.paint(px, py, ink, note.alpha);
                        else if (spill && py >= -spill->ink.h && note.alpha > 0) {
                            int x = px - spill->left;
                            if (x < 0 || x >= spill->ink.w)
                                continue;
                            spill->used = true;
                            spill->ink.at(x, py + spill->ink.h) =
                                (Color(ir(255 * note.alpha)) << 24) | shade(ink, note.alpha);
                        }
                    }
            }
    }
}
/*
Monocraft Regular v4.2.1, Latin bitmap subset with proportional spacing.
https://github.com/IdreesInc/Monocraft/releases/tag/v4.2.1
The following license applies to the glyph data only.

Copyright (c) 2022, Idrees Hassan (https://github.com/IdreesInc/Monocraft)

This Font Software is licensed under the SIL Open Font License, Version 1.1.
This license is copied below, and is also available with a FAQ at:
http://scripts.sil.org/OFL


-----------------------------------------------------------
SIL OPEN FONT LICENSE Version 1.1 - 26 February 2007
-----------------------------------------------------------

PREAMBLE
The goals of the Open Font License (OFL) are to stimulate worldwide
development of collaborative font projects, to support the font creation
efforts of academic and linguistic communities, and to provide a free and
open framework in which fonts may be shared and improved in partnership
with others.

The OFL allows the licensed fonts to be used, studied, modified and
redistributed freely as long as they are not sold by themselves. The
fonts, including any derivative works, can be bundled, embedded,
redistributed and/or sold with any software provided that any reserved
names are not used by derivative works. The fonts and derivatives,
however, cannot be released under any other type of license. The
requirement for fonts to remain under this license does not apply
to any document created using the fonts or their derivatives.

DEFINITIONS
"Font Software" refers to the set of files released by the Copyright
Holder(s) under this license and clearly marked as such. This may
include source files, build scripts and documentation.

"Reserved Font Name" refers to any names specified as such after the
copyright statement(s).

"Original Version" refers to the collection of Font Software components as
distributed by the Copyright Holder(s).

"Modified Version" refers to any derivative made by adding to, deleting,
or substituting -- in part or in whole -- any of the components of the
Original Version, by changing formats or by porting the Font Software to a
new environment.

"Author" refers to any designer, engineer, programmer, technical
writer or other person who contributed to the Font Software.

PERMISSION & CONDITIONS
Permission is hereby granted, free of charge, to any person obtaining
a copy of the Font Software, to use, study, copy, merge, embed, modify,
redistribute, and sell modified and unmodified copies of the Font
Software, subject to the following conditions:

1) Neither the Font Software nor any of its individual components,
in Original or Modified Versions, may be sold by itself.

2) Original or Modified Versions of the Font Software may be bundled,
redistributed and/or sold with any software, provided that each copy
contains the above copyright notice and this license. These can be
included either as stand-alone text files, human-readable headers or
in the appropriate machine-readable metadata fields within text or
binary files as long as those fields can be easily viewed by the user.

3) No Modified Version of the Font Software may use the Reserved Font
Name(s) unless explicit written permission is granted by the corresponding
Copyright Holder. This restriction only applies to the primary font name as
presented to the users.

4) The name(s) of the Copyright Holder(s) or the Author(s) of the Font
Software shall not be used to promote, endorse or advertise any
Modified Version, except to acknowledge the contribution(s) of the
Copyright Holder(s) and the Author(s) or with their explicit written
permission.

5) The Font Software, modified or unmodified, in part or in whole,
must be distributed entirely under this license, and must not be
distributed under any other license. The requirement for fonts to
remain under this license does not apply to any document created
using the Font Software.

TERMINATION
This license becomes null and void if any of the above conditions are
not met.

DISCLAIMER
THE FONT SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND,
EXPRESS OR IMPLIED, INCLUDING BUT NOT LIMITED TO ANY WARRANTIES OF
MERCHANTABILITY, FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT
OF COPYRIGHT, PATENT, TRADEMARK, OR OTHER RIGHT. IN NO EVENT SHALL THE
COPYRIGHT HOLDER BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER LIABILITY,
INCLUDING ANY GENERAL, SPECIAL, INDIRECT, INCIDENTAL, OR CONSEQUENTIAL
DAMAGES, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING
FROM, OUT OF THE USE OR INABILITY TO USE THE FONT SOFTWARE OR FROM
OTHER DEALINGS IN THE FONT SOFTWARE.
*/
struct Glyph {
    wchar_t c;
    uint16_t col[6];
};
constexpr Glyph letters[] = {
    {32, {0}},
    {33, {760}},
    {34, {24, 0, 24}},
    {35, {160, 1016, 160, 1016, 160}},
    {36, {288, 336, 856, 336, 144}},
    {37, {536, 384, 64, 48, 776}},
    {38, {384, 592, 744, 400, 576}},
    {39, {24}},
    {40, {224, 272, 520}},
    {41, {520, 272, 224}},
    {42, {40, 16, 40}},
    {43, {64, 64, 496, 64, 64}},
    {44, {512, 256}},
    {45, {64, 64, 64, 64, 64}},
    {46, {512}},
    {47, {512, 384, 64, 48, 8}},
    {48, {496, 648, 584, 552, 496}},
    {49, {512, 528, 1016, 512, 512}},
    {50, {784, 648, 584, 584, 816}},
    {51, {272, 520, 584, 584, 432}},
    {52, {192, 160, 144, 136, 1016}},
    {53, {312, 552, 552, 552, 456}},
    {54, {480, 592, 584, 584, 384}},
    {55, {24, 8, 904, 72, 56}},
    {56, {432, 584, 584, 584, 432}},
    {57, {48, 584, 584, 328, 240}},
    {58, {544}},
    {59, {1024, 544}},
    {60, {64, 160, 272, 520}},
    {61, {288, 288, 288, 288, 288}},
    {62, {520, 272, 160, 64}},
    {63, {16, 8, 648, 72, 48}},
    {64, {992, 1040, 1488, 1296, 1504}},
    {65, {1008, 40, 40, 40, 1008}},
    {66, {1016, 552, 552, 552, 464}},
    {67, {496, 520, 520, 520, 272}},
    {68, {1016, 520, 520, 520, 496}},
    {69, {1016, 552, 552, 520, 520}},
    {70, {1016, 40, 40, 8, 8}},
    {71, {496, 520, 520, 552, 488}},
    {72, {1016, 32, 32, 32, 1016}},
    {73, {520, 1016, 520}},
    {74, {256, 512, 512, 512, 504}},
    {75, {1016, 32, 32, 80, 904}},
    {76, {1016, 512, 512, 512, 512}},
    {77, {1016, 16, 32, 16, 1016}},
    {78, {1016, 16, 32, 64, 1016}},
    {79, {496, 520, 520, 520, 496}},
    {80, {1016, 40, 40, 40, 16}},
    {81, {496, 520, 520, 264, 752}},
    {82, {1016, 40, 40, 40, 976}},
    {83, {272, 552, 552, 552, 456}},
    {84, {8, 8, 1016, 8, 8}},
    {85, {504, 512, 512, 512, 504}},
    {86, {120, 384, 512, 384, 120}},
    {87, {1016, 256, 128, 256, 1016}},
    {88, {904, 80, 32, 80, 904}},
    {89, {8, 16, 992, 16, 8}},
    {90, {776, 648, 584, 552, 536}},
    {91, {1016, 520, 520}},
    {92, {8, 48, 64, 384, 512}},
    {93, {520, 520, 1016}},
    {94, {32, 16, 8, 16, 32}},
    {95, {1024, 1024, 1024, 1024, 1024}},
    {96, {8, 16}},
    {97, {256, 672, 672, 672, 960}},
    {98, {1016, 576, 544, 544, 448}},
    {99, {448, 544, 544, 544, 320}},
    {100, {448, 544, 544, 576, 1016}},
    {101, {448, 672, 672, 672, 704}},
    {102, {32, 1008, 40, 40}},
    {103, {1216, 1312, 1312, 1312, 992}},
    {104, {1016, 64, 32, 32, 960}},
    {105, {32, 488, 512, 512}},
    {106, {768, 1024, 1024, 1024, 1000}},
    {107, {1016, 128, 320, 544}},
    {108, {8, 504, 512, 512}},
    {109, {992, 32, 192, 32, 960}},
    {110, {992, 32, 32, 32, 960}},
    {111, {448, 544, 544, 544, 448}},
    {112, {2016, 320, 288, 288, 192}},
    {113, {192, 288, 288, 320, 2016}},
    {114, {992, 64, 32, 32, 64}},
    {115, {576, 672, 672, 672, 288}},
    {116, {32, 504, 544, 512}},
    {117, {480, 512, 512, 512, 992}},
    {118, {224, 256, 512, 256, 224}},
    {119, {480, 512, 896, 512, 992}},
    {120, {544, 320, 128, 320, 544}},
    {121, {1248, 1280, 1280, 1280, 992}},
    {122, {544, 800, 672, 608, 544}},
    {123, {64, 64, 432, 520}},
    {124, {1016}},
    {125, {520, 432, 64, 64}},
    {126, {192, 32, 64, 128, 96}},
    {160, {0}},
    {161, {2000}},
    {162, {448, 544, 1584, 544, 320}},
    {163, {576, 1008, 584, 584, 528}},
    {164, {544, 448, 544, 544, 448, 544}},
    {165, {328, 336, 992, 336, 328}},
    {166, {952}},
    {167, {592, 680, 680, 680, 328}},
    {168, {8, 0, 8}},
    {169, {496, 520, 744, 680, 520, 496}},
    {170, {288, 360, 360, 368}},
    {171, {64, 160, 272, 64, 160, 272}},
    {172, {64, 64, 64, 64, 448}},
    {174, {224, 272, 744, 600, 680, 272}},
    {175, {8, 8, 8, 8, 8}},
    {176, {48, 72, 72, 48}},
    {177, {544, 544, 760, 544, 544}},
    {178, {144, 200, 168, 144}},
    {179, {80, 136, 168, 80}},
    {180, {16, 8}},
    {181, {2016, 512, 512, 512, 480}},
    {182, {32, 112, 1016, 8, 1016, 8}},
    {183, {64}},
    {184, {1024, 1280, 512}},
    {185, {144, 248, 128}},
    {186, {304, 328, 328, 304}},
    {187, {272, 160, 64, 272, 160, 64}},
    {188, {16, 632, 384, 64, 432, 328}},
    {189, {16, 632, 384, 64, 48, 840}},
    {190, {72, 600, 424, 64, 432, 328}},
    {191, {768, 1152, 1104, 1024, 512}},
    {192, {1008, 41, 42, 40, 1008}},
    {193, {1008, 40, 42, 41, 1008}},
    {194, {1008, 42, 41, 42, 1008}},
    {195, {1008, 42, 41, 42, 1009}},
    {196, {1008, 42, 40, 42, 1008}},
    {197, {1008, 42, 45, 42, 1008}},
    {198, {1008, 40, 1016, 552, 520}},
    {199, {496, 520, 2568, 1544, 272}},
    {200, {1016, 553, 554, 520, 520}},
    {201, {1016, 552, 554, 521, 520}},
    {202, {1016, 554, 553, 522, 520}},
    {203, {1016, 554, 552, 522, 520}},
    {204, {521, 1018, 520}},
    {205, {520, 1018, 521}},
    {206, {522, 1017, 522}},
    {207, {522, 1016, 522}},
    {208, {32, 1016, 552, 520, 520, 496}},
    {209, {1016, 18, 33, 66, 1017}},
    {210, {496, 521, 522, 520, 496}},
    {211, {496, 520, 522, 521, 496}},
    {212, {496, 522, 521, 522, 496}},
    {213, {496, 522, 521, 522, 497}},
    {214, {496, 522, 520, 522, 496}},
    {215, {272, 160, 64, 160, 272}},
    {216, {496, 904, 584, 568, 496}},
    {217, {504, 513, 514, 512, 504}},
    {218, {504, 512, 514, 513, 504}},
    {219, {504, 514, 513, 514, 504}},
    {220, {504, 514, 512, 514, 504}},
    {221, {8, 16, 994, 17, 8}},
    {222, {1016, 160, 160, 160, 64}},
    {223, {2032, 8, 552, 552, 464}},
    {224, {256, 676, 680, 672, 960}},
    {225, {256, 672, 680, 676, 960}},
    {226, {256, 680, 676, 680, 960}},
    {227, {256, 680, 676, 680, 964}},
    {228, {256, 680, 672, 680, 960}},
    {229, {256, 676, 682, 676, 960}},
    {230, {256, 672, 960, 672, 704}},
    {231, {448, 544, 2592, 1568, 320}},
    {232, {448, 676, 680, 672, 704}},
    {233, {448, 672, 680, 676, 704}},
    {234, {448, 680, 676, 680, 704}},
    {235, {448, 680, 672, 680, 704}},
    {236, {36, 488, 512, 512}},
    {237, {32, 488, 516, 512}},
    {238, {40, 484, 520, 512}},
    {239, {40, 480, 520, 512}},
    {240, {256, 648, 680, 656, 488}},
    {241, {992, 40, 36, 40, 964}},
    {242, {448, 548, 552, 544, 448}},
    {243, {448, 544, 552, 548, 448}},
    {244, {448, 552, 548, 552, 448}},
    {245, {448, 552, 548, 552, 452}},
    {246, {448, 552, 544, 552, 448}},
    {247, {64, 64, 336, 64, 64}},
    {248, {448, 800, 672, 608, 448}},
    {249, {480, 516, 520, 512, 992}},
    {250, {480, 512, 520, 516, 992}},
    {251, {480, 520, 516, 520, 992}},
    {252, {480, 520, 512, 520, 992}},
    {253, {1248, 1280, 1288, 1284, 992}},
    {254, {2040, 288, 288, 288, 192}},
    {255, {1248, 1288, 1280, 1288, 992}},
    {8211, {64, 64, 64, 64, 64, 64}},
    {8212, {64, 64, 64, 64, 64, 64}},
    {8216, {48, 8}},
    {8217, {32, 24}},
    {8220, {48, 8, 48, 8}},
    {8221, {32, 24, 32, 24}},
    {8226, {192, 192}},
    {8230, {512, 0, 0, 512}},
    {8364, {160, 496, 680, 520, 272}},
    {9834, {768, 768, 1016, 24, 48}},
    {9835, {768, 768, 1008, 16, 392, 392}},
};
struct Char {
    const Glyph* glyph = nullptr;
    int width = 5;
    explicit Char(wchar_t c) {
        auto end = letters + sizeof(letters) / sizeof(*letters);
        auto it = std::lower_bound(letters, end, c,
                                   [](const Glyph& g, wchar_t key) { return g.c < key; });
        if (it != end && it->c == c) {
            glyph = it;
            width = 6;
            while (width && !it->col[width - 1])
                --width;
            if (!width)
                width = 3;
        }
    }
};
#ifdef _WIN32
bool systemText(Canvas&, const wstring&, double, double, double, double, Color, double, bool);
#endif
double scroll(double excess, double t) {
    if (excess <= 0)
        return 0;
    double travel = excess / 25.;
    double phase = fmod(t, travel * 2 + 4);
    return clamp((phase < travel + 2 ? phase - 2 : travel * 2 + 2 - phase) * 25., 0., excess);
}
void label(Canvas& a,
           const wstring& str,
           double left,
           double top,
           double q,
           double space,
           Color color,
           double t = 0,
           bool right = false) {
    double width = -q;
    bool unsupported = false;
    for (auto c : str) {
        Char g(c);
        width += (g.width + 1) * q;
        unsupported |= !g.glyph;
    }
#ifdef _WIN32
    if ((unsupported || !opt.font.empty()) &&
        systemText(a, str, left, top, q, space, color, t, right))
        return;
#else
    (void)unsupported;
#endif
    // Snap the origin, including the scrolling offset, to a physical pixel.
    // Accumulate the exact coverage of adjacent cells before blending once,
    // keeping stems even at 125% and 150% without blurring integral pixels.
    int x0 = a.p(left), y0 = a.p(top), w = a.p(space), h = a.p(12 * q) + 4;
    if (w < 1)
        return;
    int yMin = y0 - a.p(q * 3) - 1;
    std::vector<float> mask(size_t(w) * h);
    double x =
        (x0 + a.p(right ? std::max(0., space - width) : 0) - a.p(scroll(width - space, t))) / a.s;
    {
        auto dot = [&](int i, int j) {
            double l = (x + i * q) * a.s - x0, r = l + q * a.s;
            double u = y0 - yMin + j * q * a.s, d = u + q * a.s;
            for (int yy = std::max(0, int(floor(u))); yy < std::min(h, int(ceil(d))); yy++)
                for (int xx = std::max(0, int(floor(l))); xx < std::min(w, int(ceil(r))); xx++) {
                    double area = (std::min(r, xx + 1.) - std::max(l, double(xx))) *
                                  (std::min(d, yy + 1.) - std::max(u, double(yy)));
                    mask[yy * w + xx] += float(area);
                }
        };
        for (auto c : str) {
            Char g(c);
            if (x >= left + space)
                break;
            if (x + 6 * q >= left) {
                for (int i = 0; i < g.width; i++)
                    for (int j = -3; j < 9; j++) {
                        if (g.glyph ? (g.glyph->col[i] & (1 << (j + 3)))
                                    : (j >= 0 && j <= 6 && (i == 0 || i == 4 || j == 0 || j == 6)))
                            dot(i, j);
                    }
            }
            x += (g.width + 1) * q;
        }
    }
    for (int pass = 0; pass < 2; pass++) {
        int off = pass ? 0 : std::max(1, a.p(q * .55));
        for (int j = 0; j < h; j++)
            for (int i = 0; i < w; i++) {
                double alpha = mask[j * w + i];
                if (opt.hardEdges)
                    alpha = alpha >= .5 ? 1 : 0;
                if (alpha > 0)
                    a.paint(x0 + i + off, yMin + j + off, pass ? color : 0x160f17, alpha);
            }
    }
}

struct Art {
    Image tile, blur;
    explicit Art(const Image& source, int resolution) : tile(resolution, resolution), blur(32, 16) {
        // Area averages give a pixelated thumbnail without aliasing thin features.
        int n = tile.w;
        for (int y = 0; y < n; y++)
            for (int x = 0; x < n; x++) {
                int r = 0, g = 0, b = 0, k = 0;
                for (int j = y * source.h / n; j < (y + 1) * source.h / n; j++)
                    for (int i = x * source.w / n; i < (x + 1) * source.w / n; i++) {
                        auto c = source.get(i, j);
                        r += ch(c, 16);
                        g += ch(c, 8);
                        b += ch(c, 0);
                        k++;
                    }
                tile.at(x, y) =
                    k ? rgb(r / k, g / k, b / k) : source.get(x * source.w / n, y * source.h / n);
            }
        // Sample a Gaussian over the cover, independently of the thumbnail resolution.
        for (int y = 0; y < blur.h; y++)
            for (int x = 0; x < blur.w; x++) {
                double r = 0, g = 0, b = 0, sum = 0;
                for (int j = -9; j <= 9; j++)
                    for (int i = -9; i <= 9; i++) {
                        double k = exp(-(i * i + j * j) / 28.);
                        auto c = source.get(ir((x + i + .5) * source.w / 32.),
                                            ir((y + j + .5) * source.h / 16.));
                        r += ch(c, 16) * k;
                        g += ch(c, 8) * k;
                        b += ch(c, 0) * k;
                        sum += k;
                    }
                blur.at(x, y) = rgb(ir(r / sum), ir(g / sum), ir(b / sum));
            }
    }
};
// Windhawk localizes its settings. The widget follows the Windows UI language.
const wchar_t* localized(const wchar_t* en, const wchar_t* es) {
#ifdef _WIN32
    if (PRIMARYLANGID(GetUserDefaultUILanguage()) == LANG_SPANISH)
        return es;
#else
    (void)es;
#endif
    return en;
}
struct Track {
    wstring title = localized(L"Nothing playing", L"Sin reproducción"),
            artist = localized(L"Pixel Jukebox", L"Tocadiscos");
    bool active = false, playing = false, canToggle = false, canBack = false, canNext = false,
         seek = false;
    double position = 0, duration = 0, timestamp = 0, rate = 1, changed = 0;
    int64_t startTicks = 0;
    std::shared_ptr<const Art> art;
    double elapsed(double now) const {
        return clamp(position + (playing ? (now - timestamp) * rate : 0.), 0., duration);
    }
};
struct MiniLayout {
    int block, cover, coverX, coverY, textX;
    double blockY, titleY, artistY, titleQ, artistQ;
    explicit MiniLayout(int h) {
        block = std::min(opt.block, h - 2);
        blockY = (h - block) * .5;
        cover = std::min(32, h - 6);
        coverX = block + 8;
        coverY = (h - cover) / 2;
        textX = coverX + cover + 9;
        double k = std::min(h / 38., opt.text * .01);
        titleY = std::max(h * .5 - 14.5 * k, 6 * k + .5);
        artistY = h * .5 + 5 * k;
        titleQ = 2 * k;
        artistQ = 1.5 * k;
    }
};
bool showMini(bool open) {
    return !open || opt.keepMini;
}
Canvas compact(const Track& m,
               int height,
               double scale,
               double now,
               bool hover,
               Spill* spill = nullptr) {
    int w = opt.width;
    Canvas a(w, height, scale);
    Color base = hover ? 0x302e38 : 0x191a21;
    if (m.art)
        base = mix(base, m.art->blur.get(14, 7), .17);
    a.box(0, 0, w, height, base);
    MiniLayout layout(height);
    jukebox(a, 4, layout.blockY, layout.block);
    int x = layout.coverX, size = layout.cover, y = layout.coverY;
    if (m.art) {
        auto& tile = m.art->tile;
        for (int j = 0; j < tile.h; j++)
            for (int i = 0; i < tile.w; i++)
                a.box(x + double(i * size) / tile.w, y + double(j * size) / tile.h,
                      double(size) / tile.w, double(size) / tile.h, tile.get(i, j));
    } else {
        a.box(x, y, size, size, 0x38303a);
        a.disk(x + size / 2, y + size / 2, size * .42, 0x100f16);
        a.disk(x + size / 2, y + size / 2, size * .19, 0xb6e378);
        a.disk(x + size / 2, y + size / 2, 1, 0x22222a);
    }
    x = layout.textX;
    label(a, m.title, x, layout.titleY, layout.titleQ, w - x - 9, 0xfffafa, now - m.changed);
    label(a, m.artist, x, layout.artistY, layout.artistQ, w - x - 9, 0xe5dfe2, now - m.changed);
    a.corners(8, hover ? 0x858387 : mix(base, 0xffffff, .15));
    if (m.playing)
        notes(a, 4 + layout.block * .5, layout.blockY, layout.block, now, spill);
    return a;
}
wstring clockText(double secs) {
    int v = int(secs);
    wchar_t s[32];
    if (v >= 3600)
        swprintf(s, 32, L"%d:%02d:%02d", v / 3600, v / 60 % 60, v % 60);
    else
        swprintf(s, 32, L"%d:%02d", v / 60, v % 60);
    return s;
}
enum Action { Nothing, Back, Toggle, Next, Seek, Collapse };
constexpr int barLeft = 201, barRight = 451, barY = 174;
Action target(int x, int y, const Track& m) {
    if (x >= 16 && x < 176 && y >= 36 && y < 196)
        return Collapse;
    if (y >= barY - 11 && y <= barY + 13 && x >= barLeft - 6 && x <= barRight + 6 && m.seek)
        return Seek;
    if (y < 103 || y > 155)
        return Nothing;
    if (abs(x - 258) < 26 && m.canBack)
        return Back;
    if (abs(x - 326) < 27 && m.canToggle)
        return Toggle;
    if (abs(x - 394) < 26 && m.canNext)
        return Next;
    return Nothing;
}
double fraction(double x) {
    return clamp((x - barLeft) / (barRight - barLeft), 0., 1.);
}
Canvas backdrop(const Track& m, double scale) {
    Canvas a(PW, PH, scale);
    for (int y = 0; y < a.h; y++)
        for (int x = 0; x < a.w; x++) {
            double u = double(x) / a.w, v = double(y) / a.h;
            Color c = m.art ? m.art->blur.sample(u * 31, v * 15) : mix(0x90563c, 0x322331, u);
            double light = .9 - .54 * v - .16 * u + .18 * sin(u * pi * 2);
            a.at(x, y) = 0xff000000 | mix(shade(c, light), 0x17131c, .22);
        }
    return a;
}
Canvas expanded(const Canvas& bg,
                const Track& m,
                double now,
                Action hover,
                double drag = -1,
                Spill* spill = nullptr) {
    Canvas a = bg;
    jukebox(a, 16, 36, 160);
    label(a, m.title, barLeft, 34, 3.4, 252, 0xffffff, now - m.changed);
    label(a, m.artist, barLeft, 73, 2.05, 252, 0xf5e7da, now - m.changed);
    auto drawButton = [&](Action id, int x, bool enabled) {
        int y = 129;
        bool hot = hover == id;
        Color ink = enabled ? 0xfff9ef : mix(bg.get(a.p(x), a.p(y)), 0xffffff, .35);
        if (hot)
            ink = 0xffd276;
        if (id == Toggle) {
            a.disk(x, y, 22, ink);
            ink = 0x261d20;
            if (m.playing) {
                a.box(x - 8, y - 10, 5, 20, ink);
                a.box(x + 3, y - 10, 5, 20, ink);
                return;
            }
        }
        int dir = id == Back ? -1 : 1;
        a.triangle(x + (id == Toggle ? 2 : -2 * dir), y, dir, ink);
        if (id != Toggle)
            a.box(x + dir * 9 - 2, y - 10, 4, 20, ink);
    };
    drawButton(Back, 258, m.canBack);
    drawButton(Toggle, 326, m.canToggle);
    drawButton(Next, 394, m.canNext);
    double f = drag >= 0 ? drag : (m.duration > 0 ? m.elapsed(now) / m.duration : 0.);
    int px = ir(f * (barRight - barLeft));
    a.box(barLeft, barY - 2, barRight - barLeft, 4, 0x867a79);
    for (int i = 0; i < px; i++)
        a.box(barLeft + i, barY - 2, 1, 4, mix(0xffad45, 0xfff1b8, i / 250.));
    if (m.seek)
        a.disk(barLeft + px, barY, hover == Seek || drag >= 0 ? 6 : 4, 0xfffbef);
    label(a, m.duration ? clockText(m.duration * f) : L"--:--", barLeft, 188, 1.35, 120, 0xfff6ec);
    label(a, m.duration ? clockText(m.duration) : L"--:--", barRight - 120, 188, 1.35, 120,
          0xfff6ec, 0, true);
    a.corners(24, 0xc5bcb3);
    if (m.playing)
        notes(a, 96, 36, 160, now, spill);
    return a;
}

// Animate the actual layout. The block, text and border share the compact
// coordinates at t=0, while the thumbnail dissolves into the blurred cover.
double expansion(double elapsed) {
    if (opt.duration <= 0)
        return 1;
    double u = clamp(elapsed / opt.duration, 0., 1.);
    return 1 - pow(1 - u, 3) * (1 + 3 * u);
}
Canvas opening(const Canvas& bg,
               const Track& m,
               double now,
               double f,
               int height,
               Spill* spill = nullptr) {
    if (f <= 0)
        return compact(m, height, bg.s, now, true, spill);
    if (f >= 1)
        return expanded(bg, m, now, Nothing, -1, spill);
    auto tween = [&](double from, double to) { return from + (to - from) * f; };
    int w = ir(tween(opt.width, PW)), h = ir(tween(height, PH));
    Canvas a(w, h, bg.s);
    Color base = m.art ? mix(0x302e38, m.art->blur.get(14, 7), .17) : 0x302e38;
    for (int j = 0; j < a.h; j++)
        for (int i = 0; i < a.w; i++) {
            int u = clamp(i * bg.w / a.w, 0, bg.w - 1), v = clamp(j * bg.h / a.h, 0, bg.h - 1);
            a.at(i, j) = 0xff000000 | mix(base, bg.get(u, v), f);
        }
    MiniLayout layout(height);
    double x = tween(4, 16), y = tween(layout.blockY, 36), n = tween(layout.block, 160);
    if (f < .54) {
        Canvas small = compact(m, height, bg.s, now, true);
        int l = a.p(tween(layout.coverX, 169)), top = a.p(tween(layout.coverY, 53));
        int from = a.p(layout.coverX), start = a.p(layout.coverY), sz = layout.cover;
        for (int j = 0; j < a.p(sz); j++)
            for (int i = 0; i < a.p(sz); i++)
                a.paint(l + i, top + j, small.get(from + i, start + j), 1 - f / .54);
    }
    jukebox(a, x, y, n);
    double tx = tween(layout.textX, barLeft), space = tween(opt.width - layout.textX - 9, 252);
    label(a, m.title, tx, tween(layout.titleY, 34), tween(layout.titleQ, 3.4), space, 0xffffff,
          now - m.changed);
    label(a, m.artist, tx, tween(layout.artistY, 73), tween(layout.artistQ, 2.05), space,
          mix(0xe5dfe2, 0xf5e7da, f), now - m.changed);
    if (f > .63) {
        auto controls = expanded(bg, m, now, Nothing);
        double opacity = (f - .63) / .37;
        // Grow the controls as one group to keep the timestamps within
        // the bottom edge even at intermediate heights.
        int x0 = a.p(tx + space * .5), y0 = a.p(h - 68 * f);
        for (int y = -a.p(50 * f); y <= a.p(51 * f); y++)
            for (int x = -a.p(133 * f); x <= a.p(133 * f); x++) {
                int i = a.p(326) + ir(x / f), j = a.p(152) + ir(y / f);
                Color c = controls.get(i, j);
                if (c != bg.get(i, j))
                    a.paint(x0 + x, y0 + y, c, opacity);
            }
    }
    a.corners(tween(8, 24), mix(0x858387, 0xc5bcb3, f));
    if (m.playing)
        notes(a, x + n / 2, y, n, now, spill);
    return a;
}

#ifndef _WIN32
}  // namespace pixel
#else
using winrt::check_hresult;
using winrt::com_ptr;
namespace media = winrt::Windows::Media::Control;
using Manager = media::GlobalSystemMediaTransportControlsSessionManager;
using Session = media::GlobalSystemMediaTransportControlsSession;
using Status = media::GlobalSystemMediaTransportControlsSessionPlaybackStatus;
using namespace winrt::Windows::Storage::Streams;
double seconds() {
    return GetTickCount64() * .001;
}
HANDLE stopEvent = nullptr, commandEvent = nullptr;
struct Request {
    Action action = Nothing;
    double pos = 0, trackId = 0;
};
std::mutex shared;
Track published;
Request pending;
bool stopped(DWORD timeout = 0) {
    return WaitForSingleObject(stopEvent, timeout) != WAIT_TIMEOUT;
}
void post(Action a, double value, double id) {
    std::lock_guard lock(shared);
    pending = {a, value, id};
    SetEvent(commandEvent);
}

template <class Operation>
auto finish(Operation op) {
    using winrt::Windows::Foundation::AsyncStatus;
    double limit = seconds() + 3.;
    while (op.Status() == AsyncStatus::Started) {
        if (stopped(10) || seconds() > limit) {
            op.Cancel();
            throw winrt::hresult_error(E_ABORT);
        }
    }
    return op.GetResults();
}

std::shared_ptr<const Art> artwork(const IRandomAccessStreamReference& ref, int resolution) {
    if (!ref)
        return {};
    auto stream = finish(ref.OpenReadAsync());
    if (!stream)
        return {};
    uint64_t size = stream.Size();
    if (!size || size > 12 * 1024 * 1024)
        return {};
    auto data =
        finish(stream.ReadAsync(Buffer(UINT32(size)), UINT32(size), InputStreamOptions::None));
    if (!data || !data.Length())
        return {};
    com_ptr<IStream> mem;
    mem.attach(SHCreateMemStream(data.data(), data.Length()));
    if (!mem)
        return {};
    auto factory = winrt::create_instance<IWICImagingFactory>(CLSID_WICImagingFactory);
    com_ptr<IWICBitmapDecoder> decoder;
    check_hresult(factory->CreateDecoderFromStream(mem.get(), nullptr,
                                                   WICDecodeMetadataCacheOnDemand, decoder.put()));
    com_ptr<IWICBitmapFrameDecode> frame;
    check_hresult(decoder->GetFrame(0, frame.put()));
    UINT w = 0, h = 0;
    check_hresult(frame->GetSize(&w, &h));
    if (!w || !h || uint64_t(w) * h > 50000000)
        return {};
    int edge = int(std::min(w, h));
    WICRect crop{(int(w) - edge) / 2, (int(h) - edge) / 2, edge, edge};
    com_ptr<IWICBitmapClipper> clip;
    check_hresult(factory->CreateBitmapClipper(clip.put()));
    check_hresult(clip->Initialize(frame.get(), &crop));
    com_ptr<IWICBitmapScaler> scale;
    check_hresult(factory->CreateBitmapScaler(scale.put()));
    check_hresult(scale->Initialize(clip.get(), 128, 128, WICBitmapInterpolationModeFant));
    com_ptr<IWICFormatConverter> conv;
    check_hresult(factory->CreateFormatConverter(conv.put()));
    check_hresult(conv->Initialize(scale.get(), GUID_WICPixelFormat32bppBGRA,
                                   WICBitmapDitherTypeNone, nullptr, 0,
                                   WICBitmapPaletteTypeCustom));
    Image src(128, 128);
    check_hresult(
        conv->CopyPixels(nullptr, 512, 128 * 512, reinterpret_cast<BYTE*>(src.px.data())));
    return std::make_shared<Art>(src, resolution);
}
wstring clean(winrt::hstring const& str) {
    wstring value(str.c_str(), std::min<size_t>(str.size(), 512));
    for (auto& c : value)
        if (c < 32)
            c = ' ';
    return value;
}
void transport(const Session& s, Request cmd, const Track& m) {
    if (cmd.action == Nothing || cmd.trackId != m.changed)
        return;
    switch (cmd.action) {
        case Toggle: {
            auto info = s.GetPlaybackInfo();
            if (info && info.Controls() && info.Controls().IsPlayPauseToggleEnabled())
                finish(s.TryTogglePlayPauseAsync());
            else if (m.playing)
                finish(s.TryPauseAsync());
            else
                finish(s.TryPlayAsync());
            break;
        }
        case Back:
            finish(s.TrySkipPreviousAsync());
            break;
        case Next:
            finish(s.TrySkipNextAsync());
            break;
        case Seek:
            if (m.seek)
                finish(s.TryChangePlaybackPositionAsync(
                    m.startTicks + int64_t(clamp(cmd.pos, 0., 1.) * m.duration * 1e7)));
            break;
        default:
            break;
    }
}
void mediaLoop() {
    Manager manager{nullptr};
    Track m;
    double nextMeta = 0, nextCover = 0;
    int resolution = 0;
    wstring source;
    HANDLE events[] = {stopEvent, commandEvent};
    while (!stopped()) {
        DWORD delay = 450;
        try {
            if (!manager)
                manager = finish(Manager::RequestAsync());
            if (!manager)
                throw winrt::hresult_error(E_FAIL);
            auto session = manager.GetCurrentSession();
            Request cmd;
            {
                std::lock_guard lock(shared);
                cmd = pending;
                pending = {};
                if (resolution != coverResolution) {
                    resolution = coverResolution;
                    nextMeta = nextCover = 0;
                }
            }
            if (!session) {
                source.clear();
                m = Track{};
                delay = 900;
            } else {
                auto id = clean(session.SourceAppUserModelId());
                bool isNew = !m.active || source != id;
                if (isNew) {
                    m = Track{};
                    source = id;
                    nextMeta = 0;
                } else if (cmd.action != Nothing) {
                    try {
                        transport(session, cmd, m);
                    } catch (...) {
                    }
                    nextMeta = 0;
                    delay = 110;
                }
                auto info = session.GetPlaybackInfo();
                if (!info)
                    throw winrt::hresult_error(E_FAIL);
                auto controls = info.Controls();
                if (!controls)
                    throw winrt::hresult_error(E_FAIL);
                m.active = true;
                bool wasPlaying = m.playing;
                m.playing = info.PlaybackStatus() == Status::Playing;
                m.canToggle = controls.IsPlayPauseToggleEnabled() ||
                              (m.playing ? controls.IsPauseEnabled() : controls.IsPlayEnabled());
                m.canNext = controls.IsNextEnabled();
                m.canBack = controls.IsPreviousEnabled();
                auto rate = info.PlaybackRate();
                m.rate = rate ? rate.Value() : 1.;
                if (!std::isfinite(m.rate) || m.rate < 0 || m.rate > 32)
                    m.rate = 1;
                if (seconds() >= nextMeta || wasPlaying != m.playing) {
                    auto prop = finish(session.TryGetMediaPropertiesAsync());
                    if (!prop)
                        throw winrt::hresult_error(E_FAIL);
                    auto title = clean(prop.Title()), artist = clean(prop.Artist());
                    if (artist.empty())
                        artist = clean(prop.AlbumArtist());
                    if (artist.empty())
                        artist = clean(prop.Subtitle());
                    if (title.empty())
                        title = localized(L"Untitled", L"Sin título");
                    if (artist.empty())
                        artist = localized(L"Unknown artist", L"Autor desconocido");
                    if (isNew || title != m.title || artist != m.artist) {
                        m.changed = seconds();
                        m.title = title;
                        m.artist = artist;
                        m.art.reset();
                        nextCover = 0;
                    }
                    if (seconds() >= nextCover) {
                        try {
                            auto ref = prop.Thumbnail();
                            if (ref) {
                                auto img = artwork(ref, resolution);
                                if (img)
                                    m.art = std::move(img);
                            }
                        } catch (...) {
                        }
                        nextCover = seconds() + (m.art ? 45. : 3.);
                    }
                    nextMeta = seconds() + .85;
                }
                auto line = session.GetTimelineProperties();
                if (!line)
                    throw winrt::hresult_error(E_FAIL);
                m.startTicks = line.StartTime().count();
                m.duration = line.EndTime().count() / 1e7 - m.startTicks / 1e7;
                if (m.duration < 0 || m.duration > 31536000)
                    m.duration = 0;
                m.position = line.Position().count() / 1e7 - m.startTicks / 1e7;
                double age = (winrt::clock::now().time_since_epoch().count() / 1e7 -
                              line.LastUpdatedTime().time_since_epoch().count() / 1e7);
                m.timestamp = seconds() - (age >= 0 && age < 31536000 ? age : 0);
                m.seek = m.duration > 0 && controls.IsPlaybackPositionEnabled();
            }
        } catch (...) {
            manager = nullptr;
            m = Track{};
            delay = 1250;
        }
        {
            std::lock_guard lock(shared);
            published = m;
        }
        WaitForMultipleObjects(2, events, FALSE, delay);
    }
}

DWORD WINAPI worker(void*) {
    try {
        winrt::init_apartment(winrt::apartment_type::multi_threaded);
        mediaLoop();
        winrt::clear_factory_cache();
        winrt::uninit_apartment();
    } catch (...) {
    }
    return 0;
}

// Top-down 32-bit DIB shared between the text renderer and the layered windows.
struct Surface {
    HDC dc = CreateCompatibleDC(nullptr);
    Color* bits = nullptr;
    HBITMAP bmp = nullptr;
    HGDIOBJ old = nullptr;
    Surface(int w, int h) {
        BITMAPINFO bi{};
        bi.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
        bi.bmiHeader.biWidth = w;
        bi.bmiHeader.biHeight = -h;
        bi.bmiHeader.biPlanes = 1;
        bi.bmiHeader.biBitCount = 32;
        bmp =
            CreateDIBSection(dc, &bi, DIB_RGB_COLORS, reinterpret_cast<void**>(&bits), nullptr, 0);
        if (dc && bmp)
            old = SelectObject(dc, bmp);
    }
    ~Surface() {
        if (old)
            SelectObject(dc, old);
        if (bmp)
            DeleteObject(bmp);
        if (dc)
            DeleteDC(dc);
    }
};
bool fontAvailable = false;
bool installed() {
    if (opt.font.empty() || !_wcsicmp(opt.font.c_str(), L"Monocraft"))
        return false;
    Surface surf(1, 1);
    HFONT f = CreateFontW(-16, 0, 0, 0, FW_NORMAL, 0, 0, 0, DEFAULT_CHARSET, 0, 0, 0, 0,
                          opt.font.c_str());
    if (!f)
        return false;
    auto prior = SelectObject(surf.dc, f);
    wchar_t actual[LF_FACESIZE]{};
    GetTextFaceW(surf.dc, LF_FACESIZE, actual);
    SelectObject(surf.dc, prior);
    DeleteObject(f);
    return !_wcsicmp(actual, opt.font.c_str());
}
bool systemText(Canvas& a,
                const wstring& str,
                double left,
                double top,
                double q,
                double space,
                Color color,
                double t,
                bool right) {
    bool unicode = std::any_of(str.begin(), str.end(), [](auto c) { return !Char(c).glyph; });
    if (!unicode && !fontAvailable)
        return false;
    int w = a.p(space), h = a.p(q * 13);
    if (w < 1 || h < 1 || str.empty())
        return false;
    Surface buf(w, h);
    if (!buf.old)
        return false;
    HFONT f = CreateFontW(-a.p(q * 9.5), 0, 0, 0, FW_NORMAL, FALSE, FALSE, FALSE, DEFAULT_CHARSET,
                          OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
                          opt.hardEdges ? NONANTIALIASED_QUALITY : ANTIALIASED_QUALITY,
                          DEFAULT_PITCH, fontAvailable ? opt.font.c_str() : L"Segoe UI");
    if (!f)
        return false;
    auto prior = SelectObject(buf.dc, f);
    SetBkColor(buf.dc, 0);
    SetTextColor(buf.dc, 0xffffff);
    PatBlt(buf.dc, 0, 0, w, h, BLACKNESS);
    SIZE extent{};
    GetTextExtentPoint32W(buf.dc, str.c_str(), int(str.size()), &extent);
    int x = right ? std::max(0, w - int(extent.cx)) : 0;
    x -= a.p(scroll((extent.cx - w) / a.s, t));
    TextOutW(buf.dc, x, (h - extent.cy) / 2, str.c_str(), int(str.size()));
    GdiFlush();
    SelectObject(buf.dc, prior);
    DeleteObject(f);
    for (int pass = 0; pass < 2; pass++) {
        int offset = pass ? 0 : std::max(1, a.p(q * .6));
        int l = a.p(left) + offset, y0 = a.p(top - 3 * q) + offset;
        for (int j = 0; j < h; j++)
            for (int i = 0; i < w; i++)
                a.paint(l + i, y0 + j, pass ? color : 0x160f17, (buf.bits[j * w + i] & 255) / 255.);
    }
    return true;
}
constexpr wchar_t className[] = L"Tocadiscos.Pixel.Win11.1";
constexpr UINT raiseFlags = SWP_NOSIZE | SWP_NOMOVE | SWP_NOACTIVATE | SWP_SHOWWINDOW;
bool present(HWND window, int x, int y, const Canvas& a, HWND parent = nullptr) {
    Surface buf(a.w, a.h);
    if (!buf.old)
        return false;
    memcpy(buf.bits, a.px.data(), a.px.size() * 4);
    POINT pos{x, y}, origin{};
    SIZE size{a.w, a.h};
    BLENDFUNCTION alpha{AC_SRC_OVER, 0, 255, AC_SRC_ALPHA};
    if (parent) {
        // Child positions are client coordinates. Leave positioning to
        // SetWindowPos, so UpdateLayeredWindow never reinterprets them.
        RECT actual{};
        if (!GetWindowRect(window, &actual) || !ScreenToClient(parent, &pos))
            return false;
        if (actual.left != x || actual.top != y || GetWindow(window, GW_HWNDPREV))
            if (!SetWindowPos(window, HWND_TOP, pos.x, pos.y, 0, 0, SWP_NOSIZE | SWP_NOACTIVATE))
                return false;
    }
    if (!UpdateLayeredWindow(window, nullptr, parent ? nullptr : &pos, &size, buf.dc, &origin, 0,
                             &alpha, ULW_ALPHA))
        return false;
    if (!IsWindowVisible(window))
        return SetWindowPos(window, parent ? HWND_TOP : HWND_TOPMOST, 0, 0, 0, 0, raiseFlags) !=
               FALSE;
    return true;
}
void conceal(HWND window) {
    if (window && (GetWindowLongPtrW(window, GWL_STYLE) & WS_VISIBLE))
        ShowWindow(window, SW_HIDE);
}
void drawSpill(HWND window, const Spill& spill, int x, int y) {
    if (!window)
        return;
    if (!spill.used) {
        conceal(window);
        return;
    }
    present(window, x + spill.left, y - spill.ink.h, spill.ink);
}
struct Interface {
    HWND bar = nullptr, panel = nullptr, dock = nullptr, tray = nullptr;
    HWND barNote = nullptr, panelNote = nullptr;
    HMODULE module = nullptr;
    bool attached = false, canDock = false;
    double retryAt = 0;
    double scale = 1, drag = -1;
    Track track;
    std::unique_ptr<Canvas> background;
    std::shared_ptr<const Art> lastArt;
    bool open = false, over = false, visible = false;
    Action hover = Nothing, pressed = Nothing;
    int bx = 0, by = 0, px = 0, py = 0, height = 40;
    void closePanel() {
        if (!open)
            return;
        open = false;
        drag = -1;
        hover = pressed = Nothing;
        over = false;
        if (GetCapture() == panel)
            ReleaseCapture();
        if (visible && !stopped())
            paintMini(seconds());
        conceal(panelNote);
        conceal(panel);
        ensureVisible();
    }
    bool locate() {
        HWND candidate = FindWindowW(L"Shell_TrayWnd", nullptr);
        RECT r{};
        if (!candidate || !GetWindowRect(candidate, &r))
            return false;
        if (tray != candidate) {
            tray = candidate;
            retryAt = 0;
            if (dock) {
                DestroyWindow(dock);
                dock = nullptr;
            }
            attached = canDock = false;
        }
        MONITORINFO mi{sizeof(mi), {}, {}, 0};
        if (!GetMonitorInfoW(MonitorFromWindow(tray, MONITOR_DEFAULTTOPRIMARY), &mi))
            return false;
        double dpi = std::max(1., GetDpiForWindow(tray) / 96.);
        if (r.right - r.left < ir(490 * dpi) || r.bottom - r.top < ir(30 * dpi) ||
            r.bottom - r.top > ir(190 * dpi))
            return false;
        // Anchor to the visible edge even during taskbar auto-hide and
        // Start animations. A foreground window is not a reason to hide.
        LONG h = r.bottom - r.top;
        if (h > mi.rcMonitor.bottom - mi.rcMonitor.top)
            return false;
        const RECT bounds = r;
        r.top = std::clamp(r.top, mi.rcMonitor.top, mi.rcMonitor.bottom - h);
        r.bottom = r.top + h;
        scale = dpi;
        height = clamp(ir(h / scale) - 6, 30, 48);
        bx = std::min(int(r.left) + ir(opt.offset * scale), int(r.right) - ir(opt.width * scale));
        by = (r.bottom + r.top - ir(height * scale)) / 2;
        canDock =
            IsWindowVisible(tray) && by >= bounds.top && by + ir(height * scale) <= bounds.bottom;
        px = clamp(bx, int(r.left), int(r.right) - ir((PW + 6) * scale));
        py = r.top - ir((PH + 10) * scale);
        if (py < mi.rcMonitor.top)
            py = r.bottom + ir(10 * scale);
        return true;
    }
    // The taskbar can move above all regular topmost windows when Start
    // opens. In Windhawk, render directly in the taskbar's child stack.
    // A portable process never parents across processes.
    bool dockFrame(const Canvas& image, double now) {
        if (opt.floating || !canDock || now < retryAt || !IsWindow(tray))
            return false;
        if (!dock) {
            DWORD process = 0;
            GetWindowThreadProcessId(tray, &process);
            if (process != GetCurrentProcessId())
                return false;
            dock = CreateWindowExW(WS_EX_LAYERED | WS_EX_NOACTIVATE | WS_EX_NOPARENTNOTIFY,
                                   className, localized(L"Pixel Jukebox", L"Tocadiscos"),
                                   WS_CHILD | WS_CLIPSIBLINGS, 0, 0, 1, 1, tray, nullptr, module,
                                   this);
        }
        if (dock && present(dock, bx, by, image, tray) && IsWindowVisible(dock)) {
            RECT actual{};
            if (GetWindowRect(dock, &actual) && actual.left == bx && actual.top == by &&
                actual.right - bx == image.w && actual.bottom - by == image.h)
                return true;
        }
        retryAt = now + 2;
        return false;
    }
    void paintMini(double now) {
        if (!showMini(open)) {
            conceal(dock);
            conceal(bar);
            conceal(barNote);
            return;
        }
        Spill spill(scale);
        auto image = compact(track, height, scale, now, over, &spill);
        attached = dockFrame(image, now);
        if (attached)
            conceal(bar);
        else {
            present(bar, bx, by, image);
            conceal(dock);
        }
        drawSpill(barNote, spill, bx, by);
    }
    void ensureVisible() {
        if (!visible || !showMini(open) || openingNow())
            return;
        if (attached && dock) {
            if (GetWindow(dock, GW_HWNDPREV) || !IsWindowVisible(dock))
                SetWindowPos(dock, HWND_TOP, 0, 0, 0, 0, raiseFlags);
            return;
        }
        POINT center{bx + ir(opt.width * scale / 2), by + ir(height * scale / 2)};
        HWND covering = WindowFromPoint(center);
        if (covering == panel ||
            (covering == bar && (GetWindowLongPtrW(bar, GWL_EXSTYLE) & WS_EX_TOPMOST)))
            return;
        if (IsIconic(bar))
            ShowWindow(bar, SW_SHOWNOACTIVATE);
        SetWindowPos(bar, HWND_TOPMOST, 0, 0, 0, 0, raiseFlags);
        SetWindowPos(bar, HWND_TOP, 0, 0, 0, 0, raiseFlags);
    }
    double openedAt = 0;
    bool openingNow() const { return open && seconds() - openedAt < opt.duration; }
    void paintPanel(double now) {
        if (!open)
            return;
        if (!background || lastArt != track.art || background->s != scale) {
            lastArt = track.art;
            background = std::make_unique<Canvas>(backdrop(track, scale));
        }
        double f = expansion(now - openedAt);
        Spill spill(scale);
        int x = ir(bx + (px - bx) * f), y = ir(by + (py - by) * f);
        auto image = f < 1 ? opening(*background, track, now, f, height, &spill)
                           : expanded(*background, track, now, hover, drag, &spill);
        if (!present(panel, x, y, image)) {
            closePanel();
            return;
        }
        drawSpill(panelNote, spill, x, y);
    }
    void frame() {
        if (settings.apply(opt)) {
            fontAvailable = installed();
            retryAt = 0;
            std::lock_guard lock(shared);
            if (coverResolution != opt.resolution) {
                coverResolution = opt.resolution;
                SetEvent(commandEvent);
            }
        }
        // Keep the last known position when Explorer briefly rebuilds the tray.
        if (!locate() && !visible)
            return;
        visible = true;
        double prev = track.changed;
        {
            std::lock_guard lock(shared);
            track = published;
        }
        if (prev != track.changed) {
            drag = -1;
            pressed = Nothing;
            if (GetCapture() == panel)
                ReleaseCapture();
        }
        double now = seconds();
        paintMini(now);
        paintPanel(now);
        ensureVisible();
    }
    void toggle() {
        if (open) {
            closePanel();
            return;
        }
        open = true;
        BOOL animate = TRUE;
        SystemParametersInfoW(SPI_GETCLIENTAREAANIMATION, 0, &animate, 0);
        openedAt = seconds() - (animate ? 0 : opt.duration);
        paintPanel(seconds());
        if (!open)
            return;
        if (!showMini(open))
            paintMini(seconds());
        SetForegroundWindow(panel);
        SetFocus(panel);
    }
    void mediaAction(Action a, double f = 0) {
        if (a != Nothing)
            post(a, f, track.changed);
    }
    LRESULT handle(HWND wnd, UINT msg, WPARAM wp, LPARAM lp) {
        bool mini = wnd == bar || wnd == dock;
        int x = ir(GET_X_LPARAM(lp) / scale), y = ir(GET_Y_LPARAM(lp) / scale);
        switch (msg) {
            case WM_NCDESTROY:
                if (wnd == dock) {
                    dock = nullptr;
                    attached = false;
                }
                SetWindowLongPtrW(wnd, GWLP_USERDATA, 0);
                break;
            case WM_MOUSEACTIVATE:
                if (mini)
                    return MA_NOACTIVATE;
                break;
            case WM_ACTIVATE:
                if (!mini && open && LOWORD(wp) == WA_INACTIVE && reinterpret_cast<HWND>(lp) != bar)
                    closePanel();
                return 0;
            case WM_MOUSEMOVE: {
                TRACKMOUSEEVENT event{sizeof(event), TME_LEAVE, wnd, 0};
                TrackMouseEvent(&event);
                if (mini)
                    over = true;
                else {
                    hover = target(x, y, track);
                    if (drag >= 0)
                        drag = fraction(x);
                }
                return 0;
            }
            case WM_MOUSELEAVE:
                if (mini)
                    over = false;
                else
                    hover = Nothing;
                return 0;
            case WM_SETCURSOR:
                SetCursor(LoadCursorW(nullptr, mini || hover != Nothing ? IDC_HAND : IDC_ARROW));
                return TRUE;
            case WM_LBUTTONDOWN:
                if (mini) {
                    toggle();
                    return 0;
                }
                if (openingNow())
                    return 0;
                pressed = target(x, y, track);
                if (pressed == Seek)
                    drag = fraction(x);
                if (pressed != Nothing)
                    SetCapture(panel);
                return 0;
            case WM_LBUTTONUP:
                if (!mini) {
                    if (drag >= 0)
                        mediaAction(Seek, fraction(x));
                    else if (pressed == target(x, y, track)) {
                        if (pressed == Collapse)
                            closePanel();
                        else
                            mediaAction(pressed);
                    }
                    drag = -1;
                    pressed = Nothing;
                    if (GetCapture() == panel)
                        ReleaseCapture();
                }
                return 0;
            case WM_CAPTURECHANGED:
                drag = -1;
                pressed = Nothing;
                return 0;
            case WM_KEYDOWN:
                if (wp == VK_ESCAPE)
                    closePanel();
                if (wp == VK_SPACE && track.canToggle && !(lp & (1LL << 30)))
                    mediaAction(Toggle);
                if ((wp == VK_LEFT || wp == VK_RIGHT) && track.seek)
                    mediaAction(Seek, (track.elapsed(seconds()) + (wp == VK_LEFT ? -5 : 5)) /
                                          track.duration);
                return 0;
            case WM_RBUTTONUP:
                closePanel();
                return 0;
            case WM_CLOSE:
                closePanel();
                return 0;
        }
        return DefWindowProcW(wnd, msg, wp, lp);
    }
};
LRESULT CALLBACK dispatch(HWND wnd, UINT msg, WPARAM wp, LPARAM lp) {
    if (msg == WM_NCCREATE) {
        auto data = reinterpret_cast<CREATESTRUCTW*>(lp);
        SetWindowLongPtrW(wnd, GWLP_USERDATA, reinterpret_cast<LONG_PTR>(data->lpCreateParams));
    }
    auto ui = reinterpret_cast<Interface*>(GetWindowLongPtrW(wnd, GWLP_USERDATA));
    if (ui && ui->panel && ui->bar) {
        try {
            return ui->handle(wnd, msg, wp, lp);
        } catch (...) {
            SetEvent(stopEvent);
            return 0;
        }
    }
    return DefWindowProcW(wnd, msg, wp, lp);
}
// The out-of-context notification runs on our message-loop thread.
Interface* foregroundUI = nullptr;
void CALLBACK foregroundChanged(HWINEVENTHOOK, DWORD, HWND, LONG, LONG, DWORD, DWORD) {
    if (foregroundUI)
        foregroundUI->ensureVisible();
}
DWORD WINAPI gui(void*) {
    SetThreadDpiAwarenessContext(DPI_AWARENESS_CONTEXT_PER_MONITOR_AWARE_V2);
    HMODULE module = nullptr;
    GetModuleHandleExW(
        GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS | GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
        reinterpret_cast<LPCWSTR>(&gui), &module);
    WNDCLASSW wc{};
    wc.hInstance = module;
    wc.lpfnWndProc = dispatch;
    wc.lpszClassName = className;
    if (!RegisterClassW(&wc)) {
        SetEvent(stopEvent);
        return 1;
    }
    Interface ui;
    ui.module = module;
    fontAvailable = installed();
    DWORD style = WS_EX_TOPMOST | WS_EX_LAYERED | WS_EX_TOOLWINDOW;
    ui.bar = CreateWindowExW(style | WS_EX_NOACTIVATE, className,
                             localized(L"Pixel Jukebox", L"Tocadiscos"), WS_POPUP, 0, 0, 1, 1,
                             nullptr, nullptr, module, &ui);
    ui.panel = CreateWindowExW(style, className, localized(L"Media player", L"Reproductor"),
                               WS_POPUP, 0, 0, 1, 1, nullptr, nullptr, module, &ui);
    auto noteWindow = [&]() {
        return CreateWindowExW(style | WS_EX_NOACTIVATE | WS_EX_TRANSPARENT, L"STATIC", nullptr,
                               WS_POPUP, 0, 0, 1, 1, nullptr, nullptr, module, nullptr);
    };
    ui.barNote = noteWindow();
    ui.panelNote = noteWindow();
    foregroundUI = &ui;
    auto foregroundHook = SetWinEventHook(EVENT_SYSTEM_FOREGROUND, EVENT_SYSTEM_FOREGROUND, nullptr,
                                          foregroundChanged, 0, 0, WINEVENT_OUTOFCONTEXT);
    try {
        ULONGLONG next = 0;
        while (ui.bar && ui.panel && !stopped()) {
            ULONGLONG now = GetTickCount64();
            if (now >= next) {
                ui.frame();
                bool idle = !ui.track.active && !ui.open && !ui.over;
                next = now + (!ui.visible ? 120 : ui.openingNow() ? 12 : idle ? 80 : 33);
            }
            now = GetTickCount64();
            MsgWaitForMultipleObjectsEx(1, &stopEvent, now < next ? DWORD(next - now) : 0,
                                        QS_ALLINPUT, MWMO_INPUTAVAILABLE);
            MSG msg{};
            while (PeekMessageW(&msg, nullptr, 0, 0, PM_REMOVE)) {
                if (msg.message == WM_QUIT) {
                    SetEvent(stopEvent);
                    break;
                }
                TranslateMessage(&msg);
                DispatchMessageW(&msg);
                if (msg.message == WM_LBUTTONDOWN && ui.openingNow())
                    next = 0;
            }
        }
    } catch (...) {
    }
    SetEvent(stopEvent);
    if (foregroundHook)
        UnhookWinEvent(foregroundHook);
    foregroundUI = nullptr;
    if (ui.barNote)
        DestroyWindow(ui.barNote);
    if (ui.panelNote)
        DestroyWindow(ui.panelNote);
    if (ui.dock)
        DestroyWindow(ui.dock);
    if (ui.panel)
        DestroyWindow(ui.panel);
    if (ui.bar)
        DestroyWindow(ui.bar);
    UnregisterClassW(className, module);
    return 0;
}

HANDLE threads[2]{};
HANDLE singleton = nullptr;
void shutdown() {
    if (stopEvent)
        SetEvent(stopEvent);
    for (auto& t : threads)
        if (t) {
            WaitForSingleObject(t, INFINITE);
            CloseHandle(t);
            t = nullptr;
        }
    if (stopEvent)
        CloseHandle(stopEvent);
    if (commandEvent)
        CloseHandle(commandEvent);
    if (singleton)
        CloseHandle(singleton);
    singleton = stopEvent = commandEvent = nullptr;
    published = Track{};
    pending = {};
}
bool launch() {
    singleton = CreateMutexW(nullptr, FALSE, L"Local\\TocadiscosPixel.Win11");
    if (!singleton || GetLastError() == ERROR_ALREADY_EXISTS) {
        if (singleton)
            CloseHandle(singleton);
        singleton = nullptr;
        return false;
    }
    stopEvent = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    commandEvent = CreateEventW(nullptr, FALSE, FALSE, nullptr);
    if (!stopEvent || !commandEvent) {
        shutdown();
        return false;
    }
    threads[0] = CreateThread(nullptr, 0, gui, nullptr, 0, nullptr);
    threads[1] = CreateThread(nullptr, 0, worker, nullptr, 0, nullptr);
    if (!threads[0] || !threads[1]) {
        shutdown();
        return false;
    }
    return true;
}
}  // namespace pixel

static pixel::Options readOptions() {
    pixel::Options o;
    o.width = std::clamp(Wh_GetIntSetting(L"Width"), 180, 480);
    o.offset = std::clamp(Wh_GetIntSetting(L"Offset"), 0, 600);
    o.resolution = std::clamp(Wh_GetIntSetting(L"Cover"), 8, 40);
    // Older installations may have only the first four settings.
    if (Wh_GetIntSetting(L"BlockSize") > 0) {
        o.block = std::clamp(Wh_GetIntSetting(L"BlockSize"), 20, 46);
        o.duration = std::clamp(Wh_GetIntSetting(L"ExpandMs"), 0, 800) * .001;
        o.keepMini = Wh_GetIntSetting(L"KeepMini") != 0;
        o.miniNote = std::clamp(Wh_GetIntSetting(L"MiniNote"), 1, 4);
        o.panelNote = std::clamp(Wh_GetIntSetting(L"PanelNote"), 1, 8);
        o.overflow = std::clamp(Wh_GetIntSetting(L"Overflow"), 0, 100);
        o.period = std::clamp(Wh_GetIntSetting(L"PeriodMs"), 300, 3000) * .001;
        o.text = std::clamp(Wh_GetIntSetting(L"MiniText"), 80, 110);
        o.hardEdges = Wh_GetIntSetting(L"HardEdges") != 0;
        o.floating = Wh_GetIntSetting(L"Floating") != 0;
    }
    auto name = Wh_GetStringSetting(L"Font");
    o.font = name ? name : L"";
    if (name)
        Wh_FreeStringSetting(name);
    return o;
}
BOOL Wh_ModInit() {
    HWND taskbar = FindWindowW(L"Shell_TrayWnd", nullptr);
    DWORD owner = 0;
    if (taskbar && GetWindowThreadProcessId(taskbar, &owner) && owner != GetCurrentProcessId())
        return FALSE;
    pixel::opt = readOptions();
    pixel::coverResolution = pixel::opt.resolution;
    return pixel::launch();
}
void Wh_ModUninit() {
    pixel::shutdown();
}
void Wh_ModSettingsChanged() {
    // Never stop the GUI, release the singleton or join threads on Save.
    try {
        pixel::settings.publish(readOptions());
    } catch (...) {
        Wh_Log(L"Unable to read settings. Keeping previous values.");
    }
}
#endif

namespace pixel {
// The Minecraft artwork below is excluded from the code license.
// Jukebox JE2 BE2, 300 x 300. Matching reference: minecraft.wiki/images/Jukebox_JE2_BE2.png
// Lossless palette runs. The high byte is the repeat count; the low byte is the color.
const Image& originalBlock() {
    static constexpr Color palette[] = {
        0x0,        0xff282720, 0xff593320, 0xff342e2b, 0xff593b29, 0xff794f39, 0xff925c41,
        0xff181514, 0xff21211a, 0xff191814, 0xff4a3122, 0xff372519, 0xff65412f, 0xff4b3123,
        0xff794c36, 0xff5a3928, 0xff28180f, 0xff352114, 0xff372014, 0xff4a2a1a,
    };
    static constexpr uint16_t runs[] = {
        65280, 49664, 513,   65280, 10496, 1537,  65280, 9472,  2561,  65280, 8448,  3585,  65280,
        7424,  4609,  65280, 6400,  5633,  65280, 5376,  6657,  65280, 4352,  7681,  65280, 3328,
        4097,  514,   3841,  259,   65280, 2304,  4097,  1538,  2817,  1283,  65280, 1280,  4097,
        2562,  1793,  2307,  65280, 256,   4097,  3586,  769,   3331,  64512, 4097,  260,   4098,
        260,   4099,  63488, 1027,  3073,  1284,  3074,  1284,  4099,  62464, 2051,  2049,  2308,
        2050,  2308,  4099,  61440, 3075,  1025,  3332,  1026,  3332,  4099,  60416, 4099,  8708,
        4099,  59392, 4099,  4356,  1029,  3332,  1029,  3331,  769,   58368, 4099,  4356,  2053,
        2308,  2053,  2307,  1793,  57344, 4099,  4356,  3077,  1284,  3077,  1283,  2817,  56320,
        4099,  4356,  4101,  260,   4101,  259,   3841,  55296, 769,   3331,  4356,  774,   3589,
        774,   4357,  4097,  54272, 1793,  2307,  4356,  1798,  2565,  1798,  4357,  4097,  53248,
        2817,  1283,  4356,  2822,  1541,  2822,  4357,  4097,  52224, 3841,  259,   4356,  3846,
        517,   3846,  4357,  4097,  51200, 4097,  4356,  4358,  517,   4358,  3589,  772,   3585,
        515,   50176, 4097,  4356,  4358,  1541,  4358,  2565,  1796,  2561,  1539,  49152, 4097,
        4356,  4358,  2565,  4358,  1541,  2820,  1537,  2563,  48128, 4097,  4356,  4358,  3589,
        4358,  517,   3844,  513,   3587,  47104, 259,   3841,  4356,  4358,  4613,  4358,  4356,
        4099,  46080, 1283,  2817,  4356,  4358,  5637,  4358,  4356,  4099,  45056, 2307,  1793,
        4356,  4358,  6661,  4358,  4356,  4099,  44032, 3331,  769,   4356,  4358,  7685,  4358,
        4356,  4099,  43008, 4099,  261,   4100,  4358,  8709,  4102,  261,   4356,  4099,  41984,
        4099,  1285,  3076,  4358,  9733,  3078,  1285,  4356,  4099,  40960, 4099,  2309,  2052,
        4358,  10757, 2054,  2309,  4356,  4099,  39936, 4099,  3333,  1028,  4358,  11781, 1030,
        3333,  4356,  4099,  38912, 4099,  4357,  4358,  17157, 4356,  4099,  37888, 4099,  4357,
        4358,  12805, 1028,  3333,  5380,  4099,  36864, 4099,  4357,  4358,  12805, 2052,  2309,
        6404,  4099,  35840, 4099,  4357,  4358,  12805, 3076,  1285,  7428,  4099,  34816, 4099,
        4357,  4358,  12805, 4100,  261,   8452,  4099,  33792, 4099,  4357,  4358,  12805, 4356,
        769,   8708,  4099,  32768, 4099,  4357,  4358,  12805, 4356,  1793,  8708,  4099,  31744,
        4099,  4357,  4358,  12805, 4356,  2817,  8708,  4099,  30720, 4099,  4357,  4358,  12805,
        4356,  3841,  8708,  4099,  29696, 4099,  772,   3589,  4358,  12805, 4356,  4865,  3588,
        773,   3588,  773,   3587,  513,   28672, 4099,  1796,  2565,  4358,  12805, 4356,  5889,
        2564,  1797,  2564,  1797,  2563,  1537,  27648, 4099,  2820,  1541,  4358,  12805, 4356,
        6913,  1540,  2821,  1540,  2821,  1539,  2561,  26624, 4099,  3844,  517,   4358,  12805,
        4356,  7937,  516,   3845,  516,   3845,  515,   3585,  25600, 4099,  4356,  4358,  12805,
        4356,  519,   3841,  263,   3841,  516,   3845,  518,   4357,  3841,  259,   24576, 4099,
        4356,  4358,  12805, 4356,  1543,  2817,  1287,  2817,  1540,  2821,  1542,  4357,  2817,
        1283,  23552, 4099,  4356,  4358,  12805, 4356,  2567,  1793,  2311,  1793,  2564,  1797,
        2566,  4357,  1793,  2307,  22528, 4099,  4356,  4358,  12805, 4356,  3591,  769,   3335,
        769,   3588,  773,   3590,  4357,  769,   3331,  21504, 4099,  4356,  4358,  12805, 4356,
        8455,  4356,  261,   4358,  4101,  260,   4099,  20480, 4099,  4356,  4358,  12805, 4356,
        8455,  4356,  1285,  4358,  3077,  1284,  3075,  1025,  19456, 4099,  4356,  4358,  12805,
        4356,  8455,  4356,  2309,  4358,  2053,  2308,  2051,  2049,  18432, 4099,  4356,  4358,
        12805, 4356,  8455,  4356,  3333,  4358,  1029,  3332,  1027,  3073,  17408, 4099,  4356,
        4358,  12805, 4356,  8455,  4356,  4357,  4358,  4356,  4097,  16384, 1025,  3075,  4356,
        4358,  12805, 4356,  8455,  4356,  5381,  4358,  4356,  4097,  15360, 2049,  2051,  4356,
        4358,  12805, 4356,  8455,  4356,  6405,  4358,  4356,  4097,  14336, 3073,  1027,  4356,
        4358,  12805, 4356,  8455,  4356,  7429,  4358,  4356,  4097,  13312, 4097,  4356,  4358,
        12805, 4356,  8455,  4356,  8453,  4358,  4356,  4097,  12288, 4097,  1026,  3332,  773,
        3590,  12805, 4356,  8455,  4356,  9477,  3590,  773,   3332,  1026,  4097,  11264, 4097,
        2050,  2308,  1797,  2566,  12805, 4356,  8455,  4356,  10501, 2566,  1797,  2308,  2050,
        4097,  10240, 4097,  3074,  1284,  2821,  1542,  12805, 4356,  8455,  4356,  11525, 1542,
        2821,  1284,  3074,  4097,  9216,  4097,  4098,  260,   3845,  518,   12805, 4356,  8455,
        4356,  12549, 518,   3845,  260,   4098,  4097,  8448,  264,   4353,  3586,  772,   3589,
        518,   12293, 4356,  8455,  4356,  13061, 518,   3589,  772,   3586,  4353,  265,   8192,
        776,   4353,  2562,  1796,  2565,  1542,  11269, 4356,  8455,  4356,  13061, 1542,  2565,
        1796,  2562,  4353,  777,   8192,  1288,  4353,  1538,  2820,  1541,  2566,  10245, 4356,
        8455,  4356,  13061, 2566,  1541,  2820,  1538,  4353,  1289,  8192,  1800,  4353,  514,
        3844,  517,   3590,  9221,  4356,  8455,  4356,  13061, 3590,  517,   3844,  514,   4353,
        1801,  8192,  2312,  4353,  3844,  517,   4102,  8197,  4356,  8455,  4356,  13061, 4102,
        4356,  515,   3841,  2313,  8192,  2824,  4353,  2820,  1541,  4102,  7173,  4356,  8455,
        4356,  13061, 4102,  4356,  1539,  2817,  2825,  8192,  3336,  4353,  1796,  2565,  4102,
        6149,  4356,  8455,  4356,  13061, 4102,  4356,  2563,  1793,  3337,  8192,  3848,  4353,
        772,   3589,  4102,  5125,  4356,  8455,  4356,  13061, 4102,  4356,  3587,  769,   3849,
        8192,  4360,  4097,  259,   4357,  4102,  4101,  4356,  8455,  4356,  13061, 4102,  261,
        4100,  4355,  4361,  8192,  4872,  3073,  1283,  4357,  4102,  3077,  4356,  8455,  4356,
        13061, 4102,  1285,  3076,  4355,  4873,  8192,  5384,  2049,  2307,  4357,  4102,  2053,
        4356,  8455,  4356,  13061, 4102,  2309,  2052,  4355,  5385,  8192,  5896,  1025,  3331,
        4357,  4102,  1029,  4356,  8455,  4356,  13061, 4102,  3333,  1028,  4355,  5897,  8192,
        6408,  4355,  4101,  260,   4102,  4356,  8455,  4356,  13061, 4102,  4357,  4355,  6409,
        8192,  6920,  4355,  3077,  1284,  3078,  1029,  3332,  1025,  3335,  1025,  3079,  4356,
        13061, 4102,  4357,  4355,  6921,  8192,  2056,  266,   5128,  4355,  2053,  2308,  2054,
        2053,  2308,  2049,  2311,  2049,  2055,  4356,  13061, 4102,  4357,  4355,  5129,  267,
        2057,  8192,  2056,  778,   5128,  4355,  1029,  3332,  1030,  3077,  1284,  3073,  1287,
        3073,  1031,  4356,  13061, 4102,  4357,  4355,  5129,  779,   2057,  8192,  2056,  1290,
        5128,  4355,  4356,  4101,  260,   4097,  263,   4097,  4356,  13061, 4102,  4357,  4355,
        5129,  1291,  2057,  8192,  2056,  1802,  5128,  4355,  4356,  3333,  772,   7681,  4356,
        13061, 4102,  4357,  4355,  5129,  1803,  2057,  8192,  2056,  2314,  5128,  4355,  4356,
        2309,  1796,  6657,  4356,  13061, 4102,  4357,  4355,  5129,  2315,  2057,  8192,  2056,
        2314,  524,   5128,  4355,  4356,  1285,  2820,  5633,  4356,  13061, 4102,  4357,  4355,
        5129,  525,   2315,  2057,  8192,  2056,  2314,  1036,  5128,  4355,  4356,  261,   3844,
        4609,  4356,  13061, 4102,  4357,  4355,  5129,  1037,  2315,  2057,  8192,  2056,  2314,
        1548,  5128,  4355,  8452,  3585,  4356,  13061, 4102,  772,   3589,  4355,  5129,  1549,
        2315,  2057,  8192,  2056,  2314,  2060,  5128,  4355,  8452,  2561,  4356,  13061, 4102,
        1796,  2565,  4355,  5129,  2061,  2315,  2057,  8192,  2056,  2314,  2060,  526,   5128,
        4355,  8452,  1537,  4356,  13061, 4102,  2820,  1541,  4355,  5129,  527,   2061,  2315,
        2057,  8192,  2056,  2314,  2060,  1038,  5128,  4355,  8452,  513,   4356,  13061, 4102,
        3844,  517,   4355,  5129,  1039,  2061,  2315,  2057,  8192,  2056,  524,   1802,  2060,
        1550,  5128,  4355,  3844,  517,   3588,  517,   3844,  13061, 4102,  4356,  4355,  5129,
        1551,  2061,  1803,  525,   2057,  8192,  2056,  1036,  1290,  2060,  2062,  5128,  4355,
        2820,  1541,  2564,  1541,  2820,  13061, 4102,  4356,  4355,  5129,  2063,  2061,  1291,
        1037,  2057,  8192,  2056,  1548,  778,   2060,  2574,  5128,  4355,  1796,  2565,  1540,
        2565,  1796,  13061, 4102,  4356,  4355,  5129,  525,   2063,  2061,  779,   1549,  2057,
        8192,  2056,  2060,  266,   2060,  3086,  5128,  4355,  772,   3589,  516,   3589,  772,
        13061, 4102,  4356,  4355,  5129,  1037,  2063,  2061,  267,   2061,  2057,  8192,  2056,
        2316,  270,   1804,  3598,  5128,  4355,  8197,  262,   12805, 4102,  4356,  4355,  5129,
        1549,  2063,  1805,  272,   2317,  2057,  8192,  2056,  2316,  782,   1292,  4110,  5128,
        4355,  7173,  1286,  11781, 4102,  4356,  4355,  5129,  2061,  2063,  1293,  784,   2317,
        2057,  8192,  2056,  2316,  1294,  780,   4366,  268,   5128,  4355,  6149,  2310,  10757,
        4102,  4356,  4355,  5129,  271,   2317,  2063,  781,   1296,  2317,  2057,  8192,  2056,
        2316,  1806,  268,   4366,  780,   5128,  4355,  5125,  3334,  9733,  4102,  4356,  4355,
        5129,  783,   2317,  2063,  269,   1808,  2317,  2057,  8192,  2056,  2316,  2062,  273,
        4110,  1292,  5128,  4355,  4357,  4102,  8709,  4102,  261,   4100,  4355,  5129,  1295,
        2317,  1807,  269,   2064,  2317,  2057,  8192,  2056,  2316,  2062,  785,   3598,  1804,
        5128,  4355,  4357,  4102,  7685,  4102,  1285,  3076,  4355,  5129,  1807,  2317,  1295,
        781,   2064,  2317,  2057,  8192,  2056,  526,   1804,  2062,  1297,  3086,  2316,  5128,
        4355,  4357,  4102,  6661,  4102,  2309,  2052,  4355,  5129,  2319,  2317,  783,   1293,
        2064,  1805,  527,   2057,  8192,  2056,  1038,  1292,  2062,  1809,  2574,  2828,  5128,
        4355,  4357,  4102,  5637,  4102,  3333,  1028,  4355,  5129,  2831,  2317,  271,   1805,
        2064,  1293,  1039,  2057,  8192,  2056,  1550,  780,   2062,  2065,  2318,  3340,  5128,
        4355,  4357,  4102,  4613,  4102,  4357,  4355,  5129,  3343,  2061,  272,   2061,  2064,
        781,   1551,  2057,  8192,  2056,  2062,  268,   2062,  2065,  2318,  3852,  5128,  4355,
        3333,  1028,  4102,  3589,  4102,  4357,  1025,  3331,  5129,  3855,  1549,  784,   2061,
        2064,  269,   2063,  2057,  8192,  2056,  2318,  273,   1806,  2065,  2318,  4364,  5128,
        4355,  2309,  2052,  4102,  2565,  4102,  4357,  2049,  2307,  5129,  4367,  1037,  1296,
        2061,  2064,  2319,  2057,  8192,  2056,  2318,  785,   1294,  2065,  2318,  4364,  526,
        5128,  4355,  1285,  3076,  4102,  1541,  4102,  4357,  3073,  1283,  5129,  4879,  525,
        1808,  2061,  2064,  2319,  2057,  8192,  2056,  2318,  1297,  782,   2065,  2318,  4364,
        1038,  5128,  4355,  261,   4100,  4102,  517,   4102,  4357,  4097,  259,   5129,  5391,
        2320,  2061,  2064,  2319,  2057,  8192,  2056,  2318,  1809,  270,   2065,  2318,  529,
        3852,  1550,  5128,  3587,  769,   4356,  3590,  517,   3590,  4357,  4353,  5129,  5903,
        2320,  2061,  2064,  2319,  2057,  8192,  2056,  2318,  2065,  270,   1809,  2318,  1041,
        3340,  2062,  5128,  2563,  1793,  4356,  2566,  1541,  2566,  4357,  4353,  5129,  6415,
        2320,  1805,  274,   2064,  2319,  2057,  8192,  2056,  2318,  2065,  782,   1297,  2318,
        1553,  2828,  2574,  5128,  1539,  2817,  4356,  1542,  2565,  1542,  4357,  4353,  5129,
        6927,  2320,  1293,  786,   2064,  2319,  2057,  8192,  2056,  2318,  2065,  1294,  785,
        2318,  2065,  2316,  3086,  5128,  515,   3841,  4356,  518,   3589,  518,   4357,  4353,
        5129,  7439,  2320,  781,   1298,  2064,  2319,  2057,  8192,  2056,  2318,  2065,  1806,
        273,   2318,  2065,  526,   1804,  3598,  5128,  3841,  515,   4356,  3589,  516,   3845,
        515,   3841,  5129,  5391,  528,   2063,  2320,  269,   1810,  2064,  2319,  2057,  8192,
        2056,  2318,  2065,  2062,  275,   2062,  2065,  1038,  1292,  4110,  5128,  2817,  1539,
        4356,  2565,  1540,  2821,  1539,  2817,  5129,  5391,  1040,  2063,  2064,  271,   2066,
        2064,  2319,  2057,  8192,  2056,  2318,  2065,  2062,  787,   1550,  2065,  1550,  780,
        4622,  5128,  1793,  2563,  4356,  1541,  2564,  1797,  2563,  1793,  5129,  525,   4879,
        1552,  2063,  1552,  783,   2066,  2064,  2319,  2057,  8192,  2056,  2318,  2065,  2062,
        1299,  1038,  2065,  2062,  268,   5134,  5128,  769,   3587,  4356,  517,   3588,  773,
        3587,  769,   5129,  1037,  4367,  2064,  2063,  1040,  1295,  2066,  2064,  2319,  2057,
        8192,  2056,  2830,  1553,  2062,  1811,  526,   2065,  2318,  273,   5390,  5128,  4099,
        257,   3844,  514,   3844,  4355,  5129,  1549,  4111,  2320,  2063,  528,   1807,  2066,
        1552,  530,   2319,  2057,  8192,  2056,  3342,  1041,  2062,  2323,  2065,  2318,  785,
        5390,  5128,  3075,  1281,  2820,  1538,  2820,  4355,  5129,  2061,  4111,  2320,  4367,
        2066,  1040,  1042,  2319,  2057,  8192,  2056,  3854,  529,   2062,  2323,  2065,  2318,
        1297,  5390,  5128,  2051,  2305,  1796,  2562,  1796,  4355,  5129,  2573,  4111,  2320,
        1551,  530,   2319,  2066,  528,   1554,  2319,  2057,  8192,  2056,  6414,  2323,  2065,
        2318,  1809,  5390,  5128,  1027,  3329,  772,   3586,  772,   4355,  5129,  3085,  4111,
        2320,  1039,  1042,  2319,  4114,  2319,  2057,  8192,  2056,  4366,  529,   1550,  2323,
        2065,  2318,  2065,  5646,  5128,  4353,  4098,  257,   4099,  5129,  3597,  1807,  272,
        2063,  2320,  527,   1554,  2319,  1554,  525,   2066,  2319,  2057,  8192,  2056,  4366,
        1041,  1038,  2323,  2065,  2318,  2065,  6158,  5128,  4353,  3074,  1281,  3075,  5129,
        4109,  1295,  784,   2063,  2320,  2066,  2319,  1042,  1037,  2066,  2319,  2057,  8192,
        2056,  524,   3854,  1553,  526,   2323,  2065,  531,   1806,  2065,  6414,  268,   5128,
        4353,  2050,  2305,  2051,  5129,  271,   4365,  783,   1296,  2063,  2320,  2066,  2319,
        530,   1549,  2066,  2319,  2057,  8192,  2056,  1036,  3342,  2065,  2323,  2065,  1043,
        1294,  2065,  6414,  780,   5128,  4353,  1026,  3329,  1027,  5129,  783,   4365,  271,
        1808,  2063,  2320,  2066,  2319,  2061,  2066,  2319,  2057,  8192,  2056,  1548,  2830,
        2065,  526,   1811,  2065,  1555,  782,   2065,  2062,  273,   4110,  1292,  5128,  8705,
        5129,  1295,  4109,  271,   2064,  2063,  2320,  2066,  1807,  528,   2061,  2066,  2319,
        2057,  8192,  2056,  2060,  2318,  2065,  1038,  1299,  2065,  2067,  270,   2065,  2062,
        785,   3598,  1804,  5128,  7681,  5129,  1807,  3597,  783,   2064,  2063,  2320,  2066,
        1295,  1040,  2061,  2066,  2319,  2057,  8192,  2056,  2316,  275,   1806,  2065,  1550,
        787,   2065,  2323,  270,   1809,  2062,  1297,  3086,  2060,  270,   5128,  6657,  5129,
        2319,  3085,  1295,  2064,  1807,  274,   2320,  2066,  783,   1552,  2061,  1810,  269,
        2319,  2057,  8192,  2056,  2316,  787,   1294,  2065,  2062,  275,   2065,  2323,  782,
        1297,  2062,  1809,  2574,  2060,  782,   5128,  5633,  5129,  2831,  2573,  1807,  2064,
        1295,  786,   2320,  2066,  271,   2064,  2061,  1298,  781,   2319,  2057,  8192,  2056,
        2316,  1299,  782,   2065,  2318,  275,   1809,  2323,  1294,  785,   2062,  2321,  2062,
        2060,  1294,  5128,  4609,  5129,  3343,  2061,  2319,  2064,  783,   1298,  2320,  1810,
        271,   2320,  2061,  786,   1293,  2319,  2057,  8192,  2056,  2316,  1811,  270,   2065,
        2318,  787,   1297,  2323,  1806,  273,   2062,  2321,  2062,  2060,  1806,  5128,  3585,
        5129,  3855,  1549,  528,   2319,  2064,  271,   1810,  2320,  1298,  783,   2320,  2061,
        274,   1805,  2319,  2057,  8192,  2056,  2316,  2067,  2065,  2318,  1299,  785,   2323,
        2062,  275,   1806,  2321,  2062,  2060,  2318,  5128,  2561,  5129,  4367,  1037,  1040,
        2319,  1808,  271,   2066,  2320,  786,   1295,  2320,  1805,  274,   2061,  2319,  2057,
        8192,  2056,  2316,  2067,  2065,  2318,  1811,  273,   2323,  2062,  787,   1294,  2321,
        2062,  2060,  2318,  524,   5128,  1537,  5129,  525,   4367,  525,   1552,  2319,  1296,
        783,   2066,  2320,  274,   1807,  2320,  1293,  786,   2061,  2319,  2057,  8192,  2056,
        526,   1804,  2067,  2065,  2318,  2067,  270,   2067,  2062,  1299,  782,   2321,  2062,
        2060,  2318,  1036,  5128,  513,   5129,  1037,  4367,  2064,  2319,  784,   1295,  2066,
        2064,  274,   2063,  2320,  781,   1298,  2061,  1807,  525,   2057,  8192,  2056,  1038,
        1292,  2067,  2065,  2318,  2067,  782,   1555,  2062,  1811,  270,   2321,  2062,  529,
        1548,  2318,  1548,  4872,  4873,  1549,  4367,  2064,  2319,  272,   1807,  2066,  1552,
        786,   2063,  2320,  269,   1810,  2061,  1295,  1037,  2057,  8192,  2056,  1550,  780,
        2067,  2065,  275,   2062,  2067,  1294,  1043,  2062,  2067,  2321,  2062,  1041,  1036,
        2318,  2060,  4360,  4361,  2061,  4367,  2064,  2063,  274,   2063,  2066,  1040,  1298,
        2063,  2320,  2066,  2061,  783,   1549,  2057,  8192,  2056,  2062,  268,   2067,  2065,
        787,   1550,  2067,  1806,  531,   2062,  2067,  2321,  2062,  1553,  524,   2318,  2060,
        522,   3848,  3849,  523,   2061,  4367,  2064,  1551,  786,   2063,  2066,  528,   1810,
        2063,  2320,  2066,  2061,  271,   2061,  2057,  8192,  2056,  2574,  1811,  2065,  1299,
        1038,  2067,  4366,  2067,  2321,  2062,  2065,  2318,  2060,  1034,  3336,  3337,  1035,
        2061,  4367,  2064,  1039,  1298,  2063,  4370,  2063,  2320,  2066,  1805,  272,   2317,
        2057,  8192,  2056,  3086,  1299,  2065,  1811,  526,   2067,  2318,  529,   1550,  2067,
        2321,  2062,  2065,  524,   1806,  2060,  1546,  2824,  2825,  1547,  2061,  1807,  528,
        2063,  2064,  527,   1810,  2063,  1554,  527,   2322,  2063,  2320,  2066,  1293,  784,
        2317,  2057,  8192,  2056,  3598,  787,   2065,  4371,  2318,  1041,  1038,  2067,  2321,
        2062,  2065,  1036,  1294,  2060,  2058,  2312,  2313,  2059,  2061,  1295,  1040,  2063,
        2064,  2322,  2063,  1042,  1039,  2322,  2063,  2320,  2066,  781,   1296,  2317,  2057,
        8192,  2056,  4110,  275,   2065,  2323,  526,   1555,  2318,  1553,  526,   2067,  2321,
        531,   1550,  2065,  1548,  782,   2060,  2314,  2056,  2057,  2315,  2061,  783,   1552,
        2063,  2064,  2322,  2063,  530,   1551,  2322,  1551,  530,   2320,  2066,  269,   1808,
        2317,  2057,  8192,  2056,  4366,  275,   1809,  2323,  1038,  1043,  2318,  2065,  2067,
        2321,  1043,  1038,  2065,  2060,  270,   2060,  2314,  2056,  2057,  2315,  2061,  271,
        2064,  2063,  2064,  2322,  4111,  2322,  1039,  1042,  2320,  1810,  269,   2064,  2317,
        2057,  8192,  2056,  4366,  787,   1297,  2323,  1550,  531,   2318,  2065,  526,   1555,
        2321,  1555,  526,   2065,  2316,  273,   1804,  2314,  2056,  2057,  2315,  1805,  271,
        2320,  2063,  2064,  2322,  1551,  528,   2063,  2322,  527,   1554,  2320,  1298,  781,
        2064,  2317,  2057,  8192,  2056,  268,   4110,  1299,  785,   2323,  4366,  2065,  1038,
        1043,  2321,  2067,  2065,  2316,  785,   1292,  2314,  2056,  2057,  2315,  1293,  783,
        2320,  2063,  2064,  2322,  1039,  1040,  2063,  4370,  2320,  786,   1293,  2064,  2061,
        267,   2057,  8192,  2056,  780,   3598,  1811,  273,   2323,  2062,  531,   1806,  2065,
        1550,  531,   2321,  2067,  526,   1553,  2316,  1297,  780,   2314,  2056,  2057,  2315,
        781,   1295,  2320,  1551,  530,   2064,  2322,  527,   1552,  2063,  1810,  527,   2066,
        2320,  274,   1805,  2064,  1549,  779,   2057,  8192,  2056,  1292,  3086,  2067,  270,
        2067,  2062,  1043,  1294,  2065,  2062,  2321,  2067,  1038,  1041,  2316,  1809,  268,
        2314,  2056,  2057,  2315,  269,   1807,  2320,  1039,  1042,  2064,  2322,  2064,  2063,
        1298,  1039,  2066,  2064,  274,   2061,  2064,  1037,  1291,  2057,  8192,  2056,  1804,
        2574,  2067,  782,   1555,  2062,  1555,  782,   2065,  2062,  531,   1809,  2067,  1550,
        529,   2316,  2065,  268,   2058,  2056,  2057,  2059,  269,   2063,  2320,  527,   1554,
        2064,  1810,  527,   2064,  2063,  786,   1551,  2066,  1552,  786,   2061,  2064,  525,
        1803,  2057,  8192,  2056,  2316,  2062,  2067,  1294,  1043,  2062,  2067,  270,   2065,
        2062,  1043,  1297,  2067,  2062,  2316,  2065,  780,   1546,  2056,  2057,  1547,  781,
        2063,  2320,  2066,  2064,  1298,  1039,  2064,  2063,  274,   2063,  2066,  1040,  1298,
        2061,  2064,  2315,  2057,  8192,  2056,  2316,  529,   1550,  2067,  1806,  531,   2062,
        2323,  2065,  2062,  1555,  785,   2067,  2062,  531,   1804,  2065,  1292,  1034,  2056,
        2057,  1035,  1293,  2063,  1808,  527,   2066,  2064,  786,   1551,  2064,  1807,  274,
        2319,  2066,  528,   1810,  2061,  2064,  2315,  2057,  8192,  2056,  2316,  1041,  1038,
        2067,  4366,  2323,  2065,  2062,  2067,  273,   2067,  2062,  1043,  1292,  2065,  1804,
        522,   2056,  2057,  523,   1805,  2063,  1296,  1039,  2066,  2064,  274,   2063,  2064,
        1295,  786,   2319,  4370,  2061,  2064,  2315,  2057,  8192,  2056,  2316,  1553,  526,
        2067,  2318,  529,   1550,  2323,  2065,  2062,  2323,  270,   1811,  2062,  1555,  780,
        2065,  2316,  2056,  2057,  2317,  2063,  784,   1551,  2066,  1808,  274,   2319,  2064,
        783,   1298,  2319,  1554,  527,   2322,  2061,  2064,  2315,  2057,  8192,  2056,  2316,
        2065,  2067,  2318,  1041,  1038,  2323,  2065,  2062,  2323,  782,   1299,  2062,  2067,
        268,   2065,  2316,  2056,  2057,  2317,  2063,  272,   2063,  2066,  1296,  786,   2319,
        2064,  271,   1810,  2319,  1042,  1039,  2322,  2061,  2064,  2315,  2057,  8192,  2056,
        2316,  2065,  526,   1555,  2318,  1553,  526,   2323,  2065,  275,   1806,  2323,  1294,
        787,   2062,  2323,  2065,  2316,  2056,  2057,  2317,  1807,  272,   2319,  2066,  784,
        1298,  2319,  2064,  2066,  2319,  530,   1551,  2322,  1549,  530,   2064,  2315,  2057,
        8192,  2056,  266,   2060,  2065,  1038,  1043,  2318,  2065,  2323,  2065,  787,   1294,
        2323,  1806,  275,   2062,  2323,  2065,  2316,  2056,  2057,  2317,  1295,  784,   2319,
        2066,  272,   1810,  2319,  2064,  2066,  4367,  2322,  1037,  1042,  2064,  2059,  271,
        2057,  8192,  2056,  778,   1548,  2065,  1550,  531,   2318,  2065,  526,   1811,  2065,
        1299,  782,   2323,  2062,  273,   1806,  2323,  2065,  2316,  2056,  2057,  2317,  783,
        1296,  2319,  1810,  271,   2066,  2319,  2064,  2066,  1807,  528,   2063,  2322,  525,
        1554,  2064,  1547,  783,   2057,  8192,  2056,  1290,  1036,  2065,  4366,  2065,  1038,
        1299,  2065,  1811,  270,   2323,  2062,  785,   1294,  2323,  2065,  2316,  2056,  2057,
        2317,  271,   1808,  2319,  1298,  783,   2066,  2319,  2064,  2066,  1295,  1040,  2063,
        4370,  2064,  1035,  1295,  2057,  8192,  2056,  1802,  524,   2065,  2062,  531,   1806,
        2065,  1550,  787,   2065,  2067,  270,   2067,  2062,  1297,  782,   2323,  2065,  270,
        2060,  2056,  2057,  2061,  271,   2064,  2319,  786,   1295,  2066,  2063,  274,   2064,
        2066,  783,   1552,  2063,  1810,  527,   2066,  2064,  523,   1807,  2057,  8192,  2056,
        2314,  2065,  2062,  1043,  1294,  2065,  2062,  275,   2065,  2067,  782,   1555,  2062,
        1809,  270,   2323,  2065,  782,   1548,  2056,  2057,  1549,  783,   2064,  2319,  274,
        1807,  2066,  1551,  786,   2064,  2066,  271,   2064,  2063,  1298,  1039,  2066,  2064,
        2319,  2057,  8192,  2056,  2314,  524,   1553,  2062,  1555,  782,   2065,  2318,  275,
        1809,  2067,  1294,  1043,  2062,  2065,  268,   2067,  2065,  1294,  1036,  2056,  2057,
        1037,  1295,  2064,  2063,  272,   2063,  2066,  1039,  1298,  2064,  1810,  269,   2320,
        2063,  786,   1551,  2066,  1552,  530,   2319,  2057,  8192,  2056,  2314,  1036,  1041,
        2062,  2067,  270,   2065,  2318,  787,   1297,  2067,  1806,  531,   2062,  2065,  780,
        1555,  2065,  1806,  524,   2056,  2057,  525,   1807,  2064,  1551,  784,   2063,  2066,
        527,   1810,  2064,  1298,  781,   2320,  2063,  274,   2063,  2066,  1040,  1042,  2319,
        2057,  8192,  2056,  2314,  1548,  529,   2062,  2323,  2065,  2318,  1299,  785,   2067,
        4366,  2065,  1292,  1043,  2065,  2318,  2056,  2057,  2319,  2064,  1039,  1296,  2063,
        4370,  2064,  786,   1293,  2320,  1807,  274,   2319,  2066,  528,   1554,  2319,  2057,
        8192,  2056,  2314,  2060,  2062,  2323,  2065,  2318,  1811,  273,   2067,  2318,  531,
        1550,  2065,  1804,  531,   2065,  2318,  2056,  2057,  2319,  2064,  527,   1808,  2063,
        1554,  527,   2322,  2064,  274,   1805,  2320,  1295,  786,   2319,  4114,  2319,  2057,
        8192,  2056,  2314,  2060,  529,   1550,  2323,  2065,  2318,  2067,  268,   1811,  2318,
        1043,  1038,  2065,  2316,  2065,  2318,  2056,  2057,  2319,  4368,  2063,  1042,  1039,
        2322,  1808,  274,   2061,  2320,  783,   1298,  2319,  1554,  525,   2066,  2319,  2057,
        8192,  2056,  2314,  2060,  1041,  1038,  2323,  2065,  2318,  2067,  780,   1299,  2318,
        1555,  526,   2065,  2316,  531,   1553,  2318,  2056,  2057,  2319,  1552,  527,   2320,
        2063,  530,   1551,  2322,  1296,  786,   2061,  2320,  271,   1810,  2319,  1042,  1037,
        2066,  2319,  2057,  8192,  2056,  524,   1802,  2060,  1553,  526,   2323,  2065,  275,
        2062,  2067,  1292,  787,   2318,  2067,  2065,  2316,  1043,  1041,  2318,  2056,  2057,
        2319,  1040,  1039,  2320,  4111,  2322,  784,   1298,  2061,  2320,  2066,  2319,  530,
        1549,  2066,  1807,  525,   2057,  8192,  2056,  1036,  1290,  2060,  2065,  2323,  2065,
        787,   1550,  2067,  1804,  275,   2318,  2067,  2065,  2316,  1555,  529,   2318,  2056,
        2057,  2319,  528,   1551,  2320,  1551,  530,   2063,  2322,  272,   1810,  2061,  2320,
        2066,  2319,  2061,  2066,  1295,  1037,  2057,  8192,  2056,  1548,  778,   2060,  2065,
        526,   1811,  2065,  1299,  1038,  2067,  2060,  273,   2062,  2067,  2065,  2316,  2067,
        2318,  2056,  2057,  4367,  2320,  1039,  1042,  2063,  2066,  271,   2066,  2061,  2320,
        2066,  1807,  528,   2061,  2066,  783,   1549,  2057,  8192,  2056,  2060,  266,   2060,
        2065,  1038,  1299,  2065,  1811,  526,   2067,  2060,  785,   1550,  2067,  2065,  2316,
        2067,  2318,  2056,  2057,  4367,  2320,  527,   1554,  2063,  1554,  783,   2066,  2061,
        2320,  2066,  1295,  1040,  2061,  2066,  271,   2061,  2057,  8192,  2056,  2316,  275,
        1804,  2065,  1550,  787,   2065,  4371,  2060,  1297,  1038,  2067,  2065,  2316,  2067,
        2318,  2056,  2057,  4367,  2320,  2066,  2063,  1042,  1295,  2066,  2061,  2320,  2066,
        783,   1552,  2061,  1810,  2573,  2057,  8192,  2056,  2316,  787,   1292,  2065,  2062,
        275,   2065,  2323,  526,   1555,  2060,  1809,  526,   2067,  2065,  531,   1804,  2067,
        2318,  2056,  2057,  4367,  2320,  2066,  2063,  530,   1807,  2066,  1549,  530,   2320,
        2066,  271,   2064,  2061,  1298,  3085,  2057,  8192,  2056,  2316,  1299,  780,   2065,
        2318,  275,   1809,  2323,  1038,  1043,  2060,  2321,  2067,  2065,  1043,  1292,  2067,
        2318,  2056,  2057,  4367,  2320,  2066,  4367,  2066,  1037,  1042,  2320,  1810,  269,
        2320,  2061,  786,   3597,  2057,  8192,  2056,  2316,  1811,  268,   2065,  2318,  787,
        1297,  2323,  1550,  531,   2060,  2321,  526,   1555,  2065,  1555,  780,   2067,  2318,
        2056,  2057,  4367,  2320,  2066,  1551,  528,   2319,  2066,  525,   1554,  2320,  1298,
        781,   2320,  2061,  274,   4109,  2057,  8192,  2056,  2316,  2067,  2065,  2318,  1299,
        785,   2323,  2062,  2060,  2321,  1038,  1043,  2065,  2067,  268,   2067,  2318,  2056,
        2057,  4367,  2320,  2066,  1039,  1040,  2319,  4114,  2320,  786,   1293,  2320,  1805,
        274,   4365,  2057,  8192,  2056,  2316,  2067,  2065,  2318,  1811,  273,   2323,  2062,
        531,   1548,  2321,  1550,  531,   2065,  2323,  268,   1811,  2318,  2056,  2057,  4111,
        274,   2320,  2066,  527,   1552,  2319,  1554,  527,   2066,  2320,  274,   1805,  2320,
        1293,  786,   4365,  2057,  8192,  2056,  526,   1804,  2067,  2065,  2318,  2067,  268,
        2067,  2062,  1043,  1036,  2321,  2062,  2065,  2323,  780,   1299,  2318,  2056,  2057,
        3599,  786,   2320,  2066,  2064,  2319,  1042,  1039,  2066,  2064,  274,   2061,  2320,
        781,   1298,  4365,  2057,  8192,  2056,  1038,  1292,  2067,  2065,  2318,  2067,  780,
        1555,  2062,  1555,  524,   2321,  2062,  531,   1553,  2323,  1292,  787,   2318,  2056,
        2057,  3087,  1298,  2320,  1554,  527,   2064,  2319,  530,   1551,  2066,  1552,  786,
        2061,  2320,  269,   1810,  4365,  2057,  8192,  2056,  1550,  780,   2067,  2065,  275,
        2062,  2067,  1292,  1043,  2062,  2067,  2321,  2062,  1043,  1041,  2323,  1804,  275,
        2318,  2056,  2057,  2575,  1810,  2320,  1042,  1039,  2064,  4367,  2066,  1040,  1298,
        2061,  2320,  2066,  4365,  2057,  8192,  2056,  2062,  268,   2067,  2065,  787,   1550,
        2067,  1804,  531,   2062,  2067,  2321,  2062,  1555,  529,   2323,  2060,  2318,  2056,
        2057,  2063,  269,   2066,  2320,  530,   1551,  2064,  1807,  530,   2063,  2066,  528,
        1810,  2061,  2320,  2066,  4365,  2057,  8192,  2056,  2318,  268,   1811,  2065,  1299,
        1038,  2067,  2316,  2062,  2067,  2321,  2062,  4371,  2060,  2318,  2056,  2057,  1551,
        781,   2066,  2320,  2063,  2064,  1295,  1042,  2063,  4370,  2061,  2320,  2066,  1805,
        272,   2317,  2057,  8192,  2056,  2318,  780,   1299,  2065,  1811,  526,   2067,  2316,
        529,   1550,  2067,  2321,  2062,  2067,  524,   1811,  2060,  2318,  2056,  2057,  1039,
        1293,  2066,  1808,  530,   2063,  2064,  783,   1554,  2063,  1554,  527,   2322,  2061,
        2320,  2066,  1293,  784,   2317,  2057,  8192,  2056,  2318,  1292,  787,   2065,  4371,
        2316,  1041,  1038,  2067,  2321,  2062,  2067,  1036,  1299,  2060,  2318,  2056,  2057,
        527,   1805,  2066,  1296,  1042,  2063,  2064,  271,   2066,  2063,  1042,  1039,  2322,
        2061,  2320,  2066,  781,   1296,  2317,  2057,  8192,  2056,  2318,  1804,  275,   2065,
        2323,  526,   1555,  2316,  1553,  526,   2067,  2321,  275,   1806,  2067,  1548,  787,
        2060,  2318,  2056,  2057,  2317,  2066,  784,   1554,  2063,  2064,  2322,  2063,  530,
        1551,  2322,  1549,  530,   2320,  2066,  269,   1808,  2317,  2057,  8192,  2056,  2318,
        2060,  275,   1809,  2323,  1038,  1043,  2316,  2065,  2067,  2321,  787,   1294,  2067,
        2060,  275,   2060,  2318,  2056,  2057,  2317,  2066,  272,   2066,  2063,  2064,  2322,
        4111,  2322,  1037,  1042,  2320,  1810,  269,   2064,  2317,  2057,  8192,  2056,  2318,
        2060,  787,   1297,  2323,  1550,  531,   2316,  2065,  526,   1555,  2321,  1299,  782,
        2067,  2316,  273,   1804,  2318,  2056,  2057,  2317,  1810,  271,   2322,  2063,  2064,
        2322,  1551,  528,   2063,  2322,  525,   1554,  2320,  1298,  781,   2064,  2317,  2057,
        8192,  2056,  268,   2062,  2060,  1299,  785,   2323,  2062,  2316,  2065,  1038,  1043,
        2321,  1811,  270,   2067,  2316,  785,   1292,  2318,  2056,  2057,  2317,  1298,  783,
        2322,  2063,  2064,  2322,  1039,  1040,  2063,  4370,  2320,  786,   1293,  2064,  2061,
        267,   2057,  8192,  2056,  780,   1550,  2060,  1811,  273,   2323,  2062,  531,   1804,
        2065,  1550,  531,   2321,  2067,  270,   1811,  2316,  1297,  780,   2318,  2056,  2057,
        2317,  786,   1295,  2322,  1807,  274,   2064,  2322,  527,   1552,  2063,  1810,  527,
        2066,  2320,  274,   1805,  2064,  1549,  779,   2057,  8192,  2056,  1292,  1038,  2060,
        2067,  268,   2067,  2062,  1043,  1292,  2065,  2062,  2321,  2067,  782,   1299,  2316,
        1809,  268,   2318,  2056,  2057,  2317,  274,   1807,  2322,  1295,  786,   2064,  2322,
        2064,  2063,  1298,  1039,  2066,  2064,  274,   2061,  2064,  1037,  1291,  2057,  8192,
        2056,  1804,  526,   2060,  2067,  780,   1555,  2062,  1555,  780,   2065,  2062,  531,
        1809,  2067,  1294,  787,   2316,  2065,  268,   2062,  2056,  2057,  2061,  2319,  2322,
        783,   1298,  2064,  1810,  525,   2064,  2063,  786,   1551,  2066,  1552,  786,   2061,
        2064,  525,   1803,  2057,  8192,  2056,  4364,  2067,  1292,  1043,  2062,  2067,  268,
        2065,  2062,  1043,  1297,  2067,  1806,  275,   2316,  2065,  780,   1550,  2056,  2057,
        1549,  2831,  2322,  271,   1810,  2064,  1298,  1037,  2064,  2063,  274,   2063,  2066,
        1040,  1298,  2061,  2064,  2315,  2057,  8192,  2056,  2316,  529,   1548,  2067,  1804,
        531,   2062,  2323,  2065,  2062,  1555,  785,   2067,  2062,  275,   2060,  2065,  1292,
        1038,  2056,  2057,  1037,  3343,  2066,  271,   2066,  2064,  786,   1549,  2064,  1807,
        274,   2319,  2066,  528,   1810,  2061,  2064,  2315,  2057,  8192,  2056,  2316,  1041,
        1036,  2067,  2316,  2062,  2323,  2065,  2062,  2067,  273,   2067,  2062,  787,   1548,
        2065,  1804,  526,   2056,  2057,  525,   3855,  1554,  783,   2066,  2064,  274,   2061,
        2064,  1295,  786,   2319,  4370,  2061,  2064,  2315,  2057,  8192,  2056,  2316,  1553,
        524,   2067,  2316,  529,   1550,  2323,  2065,  2062,  2323,  268,   1811,  2062,  1299,
        1036,  2065,  2316,  2056,  2057,  4367,  1042,  1295,  2066,  1808,  274,   2317,  2064,
        783,   1298,  2319,  1554,  527,   2322,  2061,  2064,  2315,  2057,  8192,  2056,  2316,
        2065,  2067,  2316,  1041,  1038,  2323,  2065,  2062,  2323,  780,   1299,  2062,  1811,
        524,   2065,  2316,  2056,  2057,  4367,  530,   1807,  2066,  1296,  786,   2317,  2064,
        271,   1810,  2319,  1042,  1039,  2322,  2061,  2064,  2315,  2057,  8192,  2056,  2316,
        2065,  524,   1555,  2316,  1553,  526,   2323,  2065,  275,   1806,  2323,  1292,  787,
        2062,  2323,  2065,  2316,  2056,  2057,  6671,  2066,  784,   1298,  2317,  2064,  2066,
        2319,  530,   1551,  2322,  1549,  530,   2064,  2315,  2057,  8192,  2056,  2316,  2065,
        1036,  1043,  2316,  2065,  2323,  2065,  787,   1294,  2323,  1804,  275,   2062,  2323,
        2065,  2316,  2056,  2057,  3855,  528,   2319,  2066,  272,   1810,  2317,  2064,  2066,
        4367,  2322,  1037,  1042,  2064,  2059,  269,   2057,  8192,  2056,  2316,  2065,  1548,
        531,   2316,  2065,  526,   1811,  2065,  1299,  782,   2323,  2060,  273,   1806,  2323,
        2065,  2316,  2056,  2057,  3343,  1040,  2319,  1810,  271,   2066,  2317,  2064,  2066,
        1807,  528,   2063,  2322,  525,   1554,  2064,  1547,  781,   2057,  8192,  2056,  2316,
        2065,  4364,  2065,  1038,  1299,  2065,  1811,  270,   2323,  2060,  785,   1294,  2323,
        2065,  2316,  2056,  2057,  2831,  1552,  2319,  1298,  783,   2066,  2317,  2064,  2066,
        1295,  1040,  2063,  4370,  2064,  1035,  1293,  2057,  8192,  2056,  2316,  2065,  2060,
        531,   1804,  2065,  1550,  787,   2065,  2067,  270,   2067,  2060,  1297,  782,   2323,
        2065,  2316,  2056,  2057,  2319,  2064,  2319,  786,   1295,  2066,  2061,  274,   2064,
        2066,  783,   1552,  2063,  1810,  525,   2066,  2064,  523,   1805,  2057,  8192,  2056,
        2316,  2065,  2060,  1043,  1292,  2065,  2062,  275,   2065,  2067,  782,   1555,  2060,
        1809,  270,   2323,  2065,  522,   1804,  2056,  2057,  1807,  525,   2064,  2319,  274,
        1807,  2066,  1549,  786,   2064,  2066,  271,   2064,  2063,  1298,  1037,  2066,  2064,
        2317,  2057,  8192,  2056,  2316,  522,   1553,  2060,  1555,  780,   2065,  2318,  275,
        1809,  2067,  1294,  1043,  2060,  2065,  268,   2067,  2065,  1034,  1292,  2056,  2057,
        1295,  1037,  2064,  2063,  272,   2063,  2066,  1037,  1298,  2064,  1810,  269,   2320,
        2063,  786,   1549,  2066,  2064,  2317,  2057,  8192,  2056,  2316,  1034,  1041,  2060,
        2067,  268,   2065,  2318,  787,   1297,  2067,  1806,  531,   2060,  2065,  780,   1555,
        2065,  1546,  780,   2056,  2057,  783,   1549,  2064,  1551,  784,   2063,  2066,  525,
        1810,  2064,  1298,  781,   2320,  2063,  274,   2061,  2066,  2064,  2317,  2057,  8192,
        2056,  2316,  1546,  529,   2060,  2323,  2065,  2318,  1299,  785,   2067,  2318,  2060,
        2065,  1292,  1043,  2065,  2058,  268,   2056,  2057,  271,   2061,  2064,  1039,  1296,
        2063,  4370,  2064,  786,   1293,  2320,  1807,  274,   2317,  2066,  2064,  2317,  2057,
        8192,  2056,  2316,  2058,  2060,  2323,  2065,  2318,  1811,  273,   2067,  2318,  531,
        1548,  2065,  1804,  531,   2065,  2314,  2056,  2057,  2317,  2064,  527,   1808,  2063,
        1554,  527,   2322,  2064,  274,   1805,  2320,  1295,  786,   2317,  2066,  2064,  2317,
        2057,  8192,  2056,  2316,  2058,  529,   1548,  2323,  2065,  2318,  2067,  268,   1811,
        2318,  1043,  1036,  2065,  2316,  2065,  2314,  2056,  2057,  2317,  4368,  2063,  1042,
        1039,  2322,  1808,  274,   2061,  2320,  783,   1298,  2317,  1554,  525,   2064,  2317,
        2057,  8192,  2056,  2316,  2058,  1041,  1036,  2323,  2065,  2318,  2067,  780,   1299,
        2318,  1555,  524,   2065,  2316,  531,   1553,  2314,  2056,  2057,  2317,  1552,  525,
        2320,  2063,  530,   1551,  2322,  1296,  786,   2061,  2320,  271,   1810,  2317,  1042,
        1037,  2064,  2317,  2057,  8192,  2056,  522,   1804,  2058,  1553,  524,   2323,  2065,
        275,   2062,  2067,  1292,  787,   2318,  2067,  2065,  2316,  1043,  1041,  2314,  2056,
        2057,  2317,  1040,  1037,  2320,  4111,  2322,  784,   1298,  2061,  2320,  2066,  2317,
        530,   1549,  2064,  1805,  523,   2057,  8192,  2056,  1034,  1292,  2058,  2065,  2323,
        2065,  787,   1550,  2067,  1804,  275,   2318,  2067,  2065,  2316,  1555,  529,   2314,
        2056,  2057,  2317,  528,   1549,  2320,  1551,  530,   2063,  2322,  272,   1810,  2061,
        2320,  2066,  4365,  2064,  1293,  1035,  2057,  8192,  2056,  1546,  780,   2058,  2065,
        524,   1811,  2065,  1299,  1038,  2067,  2060,  273,   2062,  2067,  2065,  2316,  2067,
        2314,  2056,  2057,  4365,  2320,  1039,  1042,  2063,  2066,  271,   2066,  2061,  2320,
        2066,  1805,  528,   2061,  2064,  781,   1547,  2057,  8192,  2056,  2058,  268,   2058,
        2065,  1036,  1299,  2065,  1811,  526,   2067,  2060,  785,   1550,  2067,  2065,  2316,
        2067,  526,   1802,  2056,  2057,  1805,  523,   2061,  2320,  527,   1554,  2063,  1554,
        783,   2066,  2061,  2320,  2066,  1293,  1040,  2061,  2064,  269,   2059,  2057,  8192,
        2056,  2314,  273,   1802,  2065,  1548,  787,   2065,  4371,  2060,  1297,  1038,  2067,
        2065,  2316,  2067,  1038,  1290,  2056,  2057,  1293,  1035,  2061,  2320,  2066,  2063,
        1042,  1295,  2066,  2061,  2320,  2066,  781,   1552,  2061,  1808,  269,   2315,  2057,
        8192,  2056,  2314,  785,   1290,  2065,  2060,  275,   2065,  2323,  524,   1555,  2060,
        1809,  526,   2067,  2065,  531,   1804,  2067,  1550,  778,   2056,  2057,  781,   1547,
        2061,  2320,  2066,  2063,  530,   1807,  2066,  1549,  530,   2320,  2066,  269,   2064,
        2061,  1296,  781,   2315,  2057,  8192,  2056,  2314,  1297,  778,   2065,  2316,  275,
        1809,  2323,  1036,  1043,  2060,  2321,  2067,  2065,  1043,  1292,  2067,  2062,  266,
        2056,  2057,  269,   2059,  2061,  2320,  2066,  4367,  2066,  1037,  1042,  2320,  1810,
        269,   2320,  2061,  784,   1293,  2315,  2057,  8192,  2056,  2314,  1809,  266,   2065,
        2316,  787,   1297,  2323,  1548,  531,   2060,  2321,  526,   1555,  2065,  1555,  780,
        2067,  2318,  2056,  2057,  2315,  2061,  2320,  2066,  1551,  528,   2319,  2066,  525,
        1554,  2320,  1298,  781,   2320,  2061,  272,   1805,  2315,  2057,  8192,  2056,  2314,
        4113,  2316,  1299,  785,   2323,  4108,  2321,  1038,  1043,  2065,  2067,  268,   2067,
        2318,  2056,  2057,  2315,  2061,  2320,  2066,  1039,  1040,  2319,  4114,  2320,  786,
        1293,  2320,  1805,  272,   2061,  2315,  2057,  8192,  2056,  2314,  4113,  2316,  1811,
        273,   2323,  2060,  531,   1548,  2321,  1550,  531,   2065,  2323,  268,   1811,  2318,
        2056,  2057,  2315,  1805,  274,   2320,  2066,  527,   1552,  2319,  1554,  525,   2066,
        2320,  274,   1805,  2320,  1293,  784,   2061,  2315,  2057,  8192,  2056,  2314,  4113,
        2316,  2067,  268,   2067,  2060,  1043,  1036,  2321,  2062,  2065,  2323,  780,   1299,
        2318,  2056,  2057,  2315,  1293,  786,   2320,  2066,  2064,  2319,  1042,  1037,  2066,
        2064,  274,   2061,  2320,  781,   1296,  2061,  2315,  2057,  8192,  2056,  2314,  4113,
        2316,  2067,  780,   1555,  2060,  1555,  524,   2321,  2062,  531,   1553,  2323,  1292,
        787,   2318,  2056,  2057,  2315,  781,   1298,  2320,  1554,  525,   2064,  2319,  530,
        1549,  2066,  1552,  786,   2061,  2320,  269,   1808,  2061,  2315,  2057,  8192,  2056,
        2314,  4369,  2060,  2067,  1292,  1043,  2060,  2067,  2321,  2062,  1043,  1041,  2323,
        1804,  275,   2318,  2056,  2057,  2315,  269,   1810,  2320,  1042,  1037,  2064,  2319,
        2061,  2066,  1040,  1298,  2061,  4368,  2061,  2315,  2057,  8192,  2056,  2314,  4881,
        1548,  2067,  1804,  531,   2060,  2067,  2321,  2062,  1555,  529,   2323,  2316,  2062,
        2056,  2057,  2059,  269,   2066,  2320,  530,   1549,  2064,  1807,  530,   2061,  2066,
        528,   1810,  2061,  4368,  2061,  2315,  2057,  8192,  2056,  2570,  5137,  1036,  2067,
        4364,  2067,  2321,  2062,  4371,  2828,  1550,  2056,  2057,  1547,  781,   2066,  2320,
        2061,  2064,  1295,  1042,  2061,  4370,  2061,  4368,  1805,  2571,  2057,  8192,  2056,
        3082,  5137,  524,   2067,  2316,  529,   1548,  2067,  2321,  2062,  2067,  524,   1811,
        3340,  1038,  2056,  2057,  1035,  1293,  2066,  1808,  530,   2061,  2064,  783,   1554,
        2061,  1554,  525,   2322,  2061,  4368,  1293,  3083,  2057,  8192,  2056,  3594,  5137,
        2067,  2316,  1041,  1036,  2067,  2321,  2062,  2067,  1036,  1299,  3852,  526,   2056,
        2057,  523,   1805,  2066,  1296,  1042,  2061,  2064,  271,   2066,  2061,  1042,  1037,
        2322,  2061,  4368,  781,   3595,  2057,  8192,  2056,  4106,  4625,  524,   1555,  2316,
        1553,  524,   2067,  2321,  275,   1806,  2067,  1548,  787,   4364,  2056,  2057,  2317,
        2066,  784,   1554,  2061,  2064,  2322,  2061,  530,   1549,  2322,  1549,  4880,  269,
        4107,  2057,  8192,  2056,  4618,  4113,  1036,  1043,  2316,  2065,  2067,  2321,  787,
        1294,  2067,  2060,  275,   4364,  2056,  2057,  2317,  2066,  272,   2066,  2061,  2064,
        2322,  4109,  2322,  1037,  5136,  4619,  2057,  8192,  2056,  5130,  3601,  1548,  531,
        2316,  2065,  524,   1555,  2321,  1299,  782,   2067,  2316,  273,   4108,  2056,  2057,
        2317,  1810,  269,   2322,  2061,  2064,  2322,  1549,  528,   2061,  2322,  525,   5136,
        5131,  2057,  8192,  2312,  5386,  3089,  4364,  2065,  1036,  1043,  2321,  1811,  270,
        2067,  2316,  785,   3596,  2056,  2057,  2317,  1298,  781,   2322,  2061,  2064,  2322,
        1037,  1040,  2061,  2322,  5136,  5387,  2313,  8192,  2824,  5386,  2577,  2060,  529,
        1804,  2065,  1548,  531,   2321,  2067,  268,   1811,  2316,  1297,  3084,  2056,  2057,
        2317,  786,   1293,  2322,  1805,  274,   2064,  2322,  525,   1552,  2061,  1810,  525,
        4624,  5387,  2825,  8192,  3336,  5386,  2065,  2060,  1041,  1292,  2065,  2060,  2321,
        2067,  780,   1299,  2316,  1809,  2572,  2056,  2057,  2317,  274,   1805,  2322,  1293,
        786,   2064,  2322,  2064,  2061,  1298,  1037,  4112,  5387,  3337,  8192,  3848,  5386,
        1553,  2060,  1553,  780,   2065,  2060,  531,   1809,  2067,  1292,  787,   2316,  2065,
        2316,  2056,  2057,  2061,  271,   2061,  2322,  781,   1298,  2064,  1810,  525,   2064,
        2061,  786,   1549,  3600,  5387,  3849,  8192,  4360,  5386,  1041,  2060,  2065,  268,
        2065,  2060,  1043,  1297,  2067,  1804,  275,   2316,  2065,  2316,  2056,  2057,  1549,
        783,   2061,  2322,  269,   1810,  2064,  1298,  1037,  2064,  2061,  274,   2061,  3088,
        5387,  4361,  8192,  4872,  5386,  529,   2060,  4369,  2060,  1555,  785,   2067,  2060,
        275,   2060,  2065,  2316,  2056,  2057,  1037,  1295,  2061,  2066,  269,   2066,  2064,
        786,   1549,  2064,  1805,  272,   2317,  2576,  5387,  4873,  8448,  5128,  5386,  2060,
        4369,  2060,  2067,  273,   2067,  2060,  787,   1548,  2065,  2316,  2056,  2057,  525,
        1807,  2061,  1554,  781,   2066,  2064,  274,   2061,  2064,  1293,  784,   2317,  2064,
        5387,  5129,  9216,  5128,  5386,  1548,  4369,  2060,  2323,  268,   1811,  2060,  1299,
        1036,  2065,  2316,  2056,  2057,  2319,  2061,  1042,  1293,  2066,  1808,  274,   2317,
        2064,  781,   1296,  2317,  1552,  5387,  5129,  10240, 5128,  5386,  1036,  4369,  2060,
        2323,  780,   1299,  2060,  1811,  524,   2065,  2316,  2056,  2057,  2319,  2061,  530,
        1805,  2066,  1296,  786,   2317,  2064,  269,   1808,  2317,  1040,  5387,  5129,  11264,
        5128,  5386,  524,   4625,  1804,  2323,  1292,  787,   2060,  2323,  2065,  2316,  2056,
        2057,  2319,  4365,  2066,  784,   1298,  2317,  4112,  2317,  528,   5387,  5129,  12288,
        5128,  5386,  5137,  1292,  2323,  1804,  275,   2060,  2323,  2065,  2316,  2056,  2057,
        2319,  1549,  528,   2317,  2066,  272,   1810,  2317,  4112,  2317,  5387,  5129,  13312,
        5128,  5386,  5137,  780,   2323,  2060,  273,   1804,  2323,  2065,  2316,  2056,  2057,
        2319,  1037,  1040,  2317,  1810,  269,   2066,  2317,  4112,  1805,  5387,  5129,  14336,
        5128,  5386,  5137,  268,   2323,  2060,  785,   1292,  2323,  2065,  2316,  2056,  2057,
        2319,  525,   1552,  2317,  1298,  781,   2066,  2317,  4112,  1293,  5387,  5129,  15360,
        5128,  5386,  4881,  268,   2067,  2060,  1297,  780,   2323,  2065,  2316,  2056,  2057,
        2319,  2064,  2317,  786,   1293,  2066,  2061,  4368,  781,   5387,  5129,  16384, 5128,
        5386,  4369,  780,   1555,  2060,  1809,  268,   2323,  2065,  522,   1804,  2056,  2057,
        1807,  525,   2064,  2317,  274,   1805,  2066,  1549,  4880,  269,   5387,  5129,  17408,
        5128,  5386,  3857,  1292,  1043,  2060,  2065,  268,   2067,  2065,  1034,  1292,  2056,
        2057,  1295,  1037,  2064,  2061,  272,   2061,  2066,  1037,  5136,  5387,  5129,  18432,
        5128,  5386,  3345,  1804,  531,   2060,  2065,  780,   1555,  2065,  1546,  780,   2056,
        2057,  783,   1549,  2064,  1549,  784,   2061,  2066,  525,   5136,  5387,  5129,  19456,
        5128,  5386,  2833,  4364,  2065,  1292,  1043,  2065,  2058,  268,   2056,  2057,  271,
        2061,  2064,  1037,  1296,  2061,  2066,  5136,  5387,  5129,  20480, 5128,  5386,  2321,
        2316,  529,   1548,  2065,  1804,  531,   2065,  2314,  2056,  2057,  2317,  2064,  525,
        1808,  2061,  1554,  525,   4624,  5387,  5129,  21504, 5128,  5386,  1809,  2316,  1041,
        1036,  2065,  2316,  2065,  2314,  2056,  2057,  2317,  4368,  2061,  1042,  1037,  4112,
        5387,  5129,  22528, 5128,  5386,  1297,  2316,  1553,  524,   2065,  2316,  2065,  2314,
        2056,  2057,  2317,  1552,  523,   2320,  2061,  530,   1549,  3600,  5387,  5129,  23552,
        5128,  5386,  785,   2316,  4113,  2316,  2065,  2314,  2056,  2057,  2317,  1040,  1035,
        2320,  4109,  3088,  5387,  5129,  24576, 5128,  5386,  273,   2316,  4113,  2316,  2065,
        2314,  2056,  2057,  2317,  528,   1547,  2320,  1549,  528,   2061,  2576,  5387,  5129,
        25600, 5128,  5386,  2060,  4113,  2316,  2065,  2314,  2056,  2057,  2317,  2059,  2320,
        1037,  1040,  2061,  2064,  5387,  5129,  26624, 5128,  5386,  1548,  4113,  2316,  2065,
        524,   1802,  2056,  2057,  2317,  2059,  2320,  525,   1552,  2061,  1552,  5387,  5129,
        27648, 5128,  5386,  1036,  4113,  2316,  2065,  1036,  1290,  2056,  2057,  2317,  2059,
        4368,  2061,  1040,  5387,  5129,  28672, 5128,  5386,  524,   4625,  1804,  2065,  1548,
        778,   2056,  2057,  2317,  2059,  4368,  2061,  528,   5387,  5129,  29696, 5128,  5386,
        5137,  1292,  2065,  2060,  266,   2056,  2057,  2317,  2059,  4368,  2061,  5387,  5129,
        30720, 5128,  5386,  5137,  780,   2065,  2316,  2056,  2057,  2317,  2059,  4368,  1549,
        5387,  5129,  31744, 5128,  5386,  5137,  268,   2065,  2316,  2056,  2057,  2317,  2059,
        4368,  1037,  5387,  5129,  32768, 5128,  5386,  4881,  268,   1809,  2316,  2056,  2057,
        2317,  1803,  4624,  525,   5387,  5129,  33792, 5128,  5386,  4369,  780,   1297,  2316,
        2056,  2057,  2317,  1291,  5136,  5387,  5129,  34816, 5128,  5386,  3857,  1292,  785,
        2316,  2056,  2057,  2317,  779,   5136,  5387,  5129,  35840, 5128,  5386,  3345,  1804,
        273,   2316,  2056,  2057,  2317,  267,   5136,  5387,  5129,  36864, 5128,  5386,  2833,
        2060,  266,   2060,  2056,  2057,  2061,  267,   4880,  5387,  5129,  37888, 5128,  5386,
        2321,  2060,  778,   1548,  2056,  2057,  1549,  779,   4368,  5387,  5129,  38912, 5128,
        5386,  1809,  2060,  1290,  1036,  2056,  2057,  1037,  1291,  3856,  5387,  5129,  39936,
        5128,  5386,  1297,  2060,  1802,  524,   2056,  2057,  525,   1803,  3344,  5387,  5129,
        40960, 5128,  5386,  785,   2060,  2314,  2056,  2057,  2315,  2832,  5387,  5129,  41984,
        5128,  5386,  273,   2060,  2314,  2056,  2057,  2315,  2320,  5387,  5129,  43008, 5128,
        5386,  1804,  2314,  2056,  2057,  2315,  1808,  5387,  5129,  44032, 5128,  5386,  1292,
        2314,  2056,  2057,  2315,  1296,  5387,  5129,  45056, 5128,  5386,  780,   2314,  2056,
        2057,  2315,  784,   5387,  5129,  46080, 5128,  5386,  268,   2314,  2056,  2057,  2315,
        272,   5387,  5129,  47104, 5128,  7434,  2056,  2057,  7435,  5129,  48128, 5128,  6922,
        2056,  2057,  6923,  5129,  49152, 5128,  6410,  2056,  2057,  6411,  5129,  50176, 5128,
        5898,  2056,  2057,  5899,  5129,  51200, 5128,  5386,  2056,  2057,  5387,  5129,  52224,
        5128,  4874,  2056,  2057,  4875,  5129,  53248, 5128,  4362,  2056,  2057,  4363,  5129,
        54272, 5128,  3850,  2056,  2057,  3851,  5129,  55296, 5128,  3338,  2056,  2057,  3339,
        5129,  56320, 5128,  2826,  2056,  2057,  2827,  5129,  57344, 5128,  2314,  2056,  2057,
        2315,  5129,  58368, 5128,  1802,  2056,  2057,  1803,  5129,  59392, 5128,  1290,  2056,
        2057,  1291,  5129,  60416, 5128,  778,   2056,  2057,  779,   5129,  61440, 5128,  266,
        2056,  2057,  267,   5129,  62464, 6920,  6921,  63488, 6408,  6409,  64512, 5896,  5897,
        65280, 256,   5384,  5385,  65280, 1280,  4872,  4873,  65280, 2304,  4360,  4361,  65280,
        3328,  3848,  3849,  65280, 4352,  3336,  3337,  65280, 5376,  2824,  2825,  65280, 6400,
        2312,  2313,  65280, 7424,  1800,  1801,  65280, 8448,  1288,  1289,  65280, 9472,  776,
        777,   65280, 10496, 264,   265,   65280, 49664,
    };
    static_assert([] {
        int count = 0;
        for (auto run : runs)
            count += run >> 8;
        return count == 90000;
    }());
    static const Image original = [] {
        Image src(300, 300);
        auto it = src.px.begin();
        for (auto run : runs)
            it = std::fill_n(it, run >> 8, palette[run & 255]);
        return src;
    }();
    return original;
}

}  // namespace pixel

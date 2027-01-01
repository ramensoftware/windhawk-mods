// ==WindhawkMod==
// @id              desktop-power-menu
// @name            Desktop Power Menu
// @description     Hold the middle mouse button on the desktop to open an animated power menu
// @version         1.0.1
// @author          J.vps
// @github          https://github.com/JotaVPS
// @include         windhawk.exe
// @compilerOptions -lgdiplus -lgdi32 -lpowrprof -lshlwapi -lshell32 -ladvapi32 -lole32
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Desktop Power Menu

**Hold the middle mouse button on the desktop** and a full-screen power menu
opens: clock, your own picture and animated buttons to lock, sign out, sleep,
restart or shut down.

![Radial](https://raw.githubusercontent.com/JotaVPS/desktop-power-menu/main/radial-small.png)
*Radial*

![Fan](https://raw.githubusercontent.com/JotaVPS/desktop-power-menu/main/fan-small.png)
*Fan*

![Pills](https://raw.githubusercontent.com/JotaVPS/desktop-power-menu/main/pills-small.png)
*Pills*

## How to use it

| Action | Result |
|---|---|
| Hold the wheel on an empty spot of the desktop | Opens the menu |
| Let go of the wheel, then click an option | Runs it |
| Drag to an option and let go (only with *Release to select*) | Runs it |
| `Esc`, right click or click outside | Closes |

Restart and shut down ask for a second click (you can turn this off).

## Make it yours

* **Three layouts:** radial, fan from the bottom, or a row of pills.
* **Sizes and placement:** buttons, picture, spacing, text, rotation and offset.
* **Colors:** follows your Windows accent color, or set every color yourself.
* **Pictures:** center picture (circle, rounded or square), background image,
  frosted or dimmed desktop, and your own icon for each option.
* **Clock:** six positions, custom time and date formats.
* **Texts:** automatic in English, Spanish, Portuguese, French, German and
  Italian. Rename any option and write your own phrases.
* **Options:** reorder, hide or add hibernate.

## Lightweight

While closed it only watches for the middle button. GDI+ and the fonts are
loaded once when the mod starts, so the menu opens quickly. The menu's
pictures and drawing memory are loaded when it opens and released when it
closes.

---

## En español

**Mantené apretada la ruedita sobre el escritorio** y se abre el menú de
energía. Soltá la ruedita y hacé clic en una opción.
Todo se cambia en la pestaña **Ajustes**: forma, tamaños, colores, imágenes,
reloj, textos e idioma.
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- general:
  - layout: radial
    $name: Layout
    $name:es-ES: Forma
    $options:
    - radial: Radial
    - fan: Fan from the bottom
    - pills: Row of pills
    $options:es-ES:
    - radial: Radial
    - fan: Abanico desde abajo
    - pills: Fila de píldoras
  - position: center
    $name: Position
    $name:es-ES: Posición
    $options:
    - cursor: At the mouse pointer
    - center: Center of the screen
    $options:es-ES:
    - cursor: Donde está el mouse
    - center: En el centro de la pantalla
  - releaseToSelect: false
    $name: Release to select
    $name:es-ES: Elegir soltando
    $description: Drag to an option and release the middle button
    $description:es-ES: Arrastrá hasta una opción y soltá la ruedita
  - holdMs: 350
    $name: Hold time (ms)
    $name:es-ES: Cuánto mantener (ms)
  - modifier: none
    $name: Extra key to open
    $name:es-ES: Tecla extra para abrir
    $options:
    - none: None
    - ctrl: Ctrl
    - alt: Alt
    - shift: Shift
    $options:es-ES:
    - none: Ninguna
    - ctrl: Ctrl
    - alt: Alt
    - shift: Shift
  - confirmPower: true
    $name: Confirm restart and shut down
    $name:es-ES: Confirmar reiniciar y apagar
  - speed: 100
    $name: Animation speed (%)
    $name:es-ES: Velocidad de animación (%)
  $name: General
  $name:es-ES: General
- sizes:
  - size: 100
    $name: Size (%)
    $name:es-ES: Tamaño (%)
  - buttonSize: 100
    $name: Button size (%)
    $name:es-ES: Tamaño de los botones (%)
  - pictureSize: 100
    $name: Center picture size (%)
    $name:es-ES: Tamaño de la imagen central (%)
  - spread: 100
    $name: Distance between buttons (%)
    $name:es-ES: Separación de los botones (%)
  - textSize: 100
    $name: Option name size (%)
    $name:es-ES: Tamaño del nombre y la frase (%)
  - rotation: 0
    $name: Radial rotation (degrees)
    $name:es-ES: Giro de la forma radial (grados)
  - offsetX: 0
    $name: Move menu horizontally (px)
    $name:es-ES: Correr el menú en horizontal (px)
  - offsetY: 0
    $name: Move menu vertically (px)
    $name:es-ES: Correr el menú en vertical (px)
  $name: Size and placement
  $name:es-ES: Tamaños y ubicación
- colors:
  - color: ""
    $name: Custom color (#RRGGBB)
    $name:es-ES: Color propio (#RRGGBB)
    $description: Empty follows the Windows accent color
    $description:es-ES: Vacío usa el color de acento de Windows
  - buttonColor: ""
    $name: Button color (#RRGGBB)
    $name:es-ES: Color de los botones (#RRGGBB)
  - hoverColor: ""
    $name: Highlighted button color (#RRGGBB)
    $name:es-ES: Color del botón señalado (#RRGGBB)
  - iconColor: ""
    $name: Icon color (#RRGGBB)
    $name:es-ES: Color de los íconos (#RRGGBB)
  - hoverIconColor: ""
    $name: Highlighted icon color (#RRGGBB)
    $name:es-ES: Color del ícono señalado (#RRGGBB)
  - textColor: ""
    $name: Text and clock color (#RRGGBB)
    $name:es-ES: Color del texto y el reloj (#RRGGBB)
  - ringColor: ""
    $name: Ring and picture border color (#RRGGBB)
    $name:es-ES: Color del aro y el borde de la imagen (#RRGGBB)
  - tintColor: ""
    $name: Background tint (#RRGGBB)
    $name:es-ES: Tinte del fondo (#RRGGBB)
  $name: Colors
  $name:es-ES: Colores
- pictures:
  - image: ""
    $name: Center picture (full path to a PNG or JPG)
    $name:es-ES: Imagen del centro (ruta completa a un PNG o JPG)
  - pictureShape: circle
    $name: Picture shape
    $name:es-ES: Forma de la imagen
    $options:
    - circle: Circle
    - rounded: Rounded square
    - square: Square
    $options:es-ES:
    - circle: Círculo
    - rounded: Cuadrado redondeado
    - square: Cuadrado
  - background: dim
    $name: Background
    $name:es-ES: Fondo
    $options:
    - dim: Dimmed
    - blur: Frosted
    $options:es-ES:
    - dim: Oscurecido
    - blur: Esmerilado
  - backgroundImage: ""
    $name: Background picture (full path)
    $name:es-ES: Imagen de fondo (ruta completa)
    $description: Replaces the desktop behind the menu
    $description:es-ES: Reemplaza al escritorio detrás del menú
  - opacity: 70
    $name: Background darkness (0-100)
    $name:es-ES: Oscuridad del fondo (0-100)
  - showRing: true
    $name: Show ring line
    $name:es-ES: Mostrar el aro
  $name: Pictures and background
  $name:es-ES: Imágenes y fondo
- clock:
  - showClock: true
    $name: Show clock and date
    $name:es-ES: Mostrar reloj y fecha
  - clockPosition: top
    $name: Clock position
    $name:es-ES: Posición del reloj
    $options:
    - top: Top
    - bottom: Bottom
    - topLeft: Top left
    - topRight: Top right
    - bottomLeft: Bottom left
    - bottomRight: Bottom right
    $options:es-ES:
    - top: Arriba
    - bottom: Abajo
    - topLeft: Arriba a la izquierda
    - topRight: Arriba a la derecha
    - bottomLeft: Abajo a la izquierda
    - bottomRight: Abajo a la derecha
  - clockSize: 100
    $name: Clock size (%)
    $name:es-ES: Tamaño del reloj (%)
  - timeFormat: ""
    $name: Time format (empty = Windows)
    $name:es-ES: Formato de hora (vacío = Windows)
    $description: For example HH:mm or h:mm tt
    $description:es-ES: Por ejemplo HH:mm o h:mm tt
  - dateFormat: ""
    $name: Date format (empty = Windows)
    $name:es-ES: Formato de fecha (vacío = Windows)
    $description: For example dddd d MMMM
  $name: Clock
  $name:es-ES: Reloj
- texts:
  - language: auto
    $name: Language
    $name:es-ES: Idioma
    $options:
    - auto: Automatic (Windows language)
    - en: English
    - es: Español
    - pt: Português
    - fr: Français
    - de: Deutsch
    - it: Italiano
  - font: Segoe UI
    $name: Font
    $name:es-ES: Tipografía
  - showLabel: true
    $name: Show option name
    $name:es-ES: Mostrar el nombre de la opción
  - showPhrase: true
    $name: Show phrase
    $name:es-ES: Mostrar la frase
  - confirmText: ""
    $name: Confirmation text (empty = automatic)
    $name:es-ES: Texto de confirmación (vacío = automático)
  $name: Texts and language
  $name:es-ES: Textos e idioma
- options:
  - - action: lock
      $name: Action
      $options:
      - lock: Lock
      - signout: Sign out
      - sleep: Sleep
      - hibernate: Hibernate
      - restart: Restart
      - shutdown: Shut down
      - none: (hidden)
    - label: ""
      $name: Name (empty = automatic)
      $name:es-ES: Nombre (vacío = automático)
    - phrase: ""
      $name: Phrase (empty = automatic)
      $name:es-ES: Frase (vacío = automática)
    - icon: ""
      $name: Custom icon (PNG path)
    - color: ""
      $name: Highlight color (#RRGGBB)
  - - action: signout
    - label: ""
    - phrase: ""
    - icon: ""
    - color: ""
  - - action: sleep
    - label: ""
    - phrase: ""
    - icon: ""
    - color: ""
  - - action: restart
    - label: ""
    - phrase: ""
    - icon: ""
    - color: ""
  - - action: shutdown
    - label: ""
    - phrase: ""
    - icon: ""
    - color: ""
  $name: Options
  $name:es-ES: Opciones
*/
// ==/WindhawkModSettings==

#include <windows.h>
#include <objidl.h>
#include <algorithm>
using std::max;
using std::min;
#include <gdiplus.h>
#include <powrprof.h>
#include <shlwapi.h>
#include <math.h>
#include <atomic>

using namespace Gdiplus;

enum Accion { NADA, BLOQUEAR, SALIR, SUSPENDER, HIBERNAR, REINICIAR, APAGAR };
enum Forma { RADIAL, ABANICO, PILDORAS };

struct Opcion {
    Accion accion;
    WCHAR nombre[64];
    WCHAR frase[128];
    float x, y, resalte;
    int color;
    WCHAR icono[MAX_PATH];
    Image *dibujo;
};

static const int MAX_OPCIONES = 8;

static struct {
    Forma forma;
    bool enElMouse, soltando, confirmar, esmerilado, reloj;
    int oscuridad;
    float tam, velocidad;
    WCHAR confirmacion[96];
    WCHAR imagen[MAX_PATH];
    WCHAR imagenFondo[MAX_PATH];
    float kBoton, kFoto, kSep, kTexto, kReloj, giro;
    int corrX, corrY, posReloj, formaFoto;
    int cBoton, cSobre, cIcono, cIconoSobre, cTexto, cTinte, cAro;  // 0xRRGGBB
    bool verNombre, verFrase, verAro;
    WCHAR fuente[64], fHora[32], fFecha[48];
} cfg;

static Opcion opciones[MAX_OPCIONES];
static int cuantas;

static HANDLE hilo;
static DWORD idHilo;
static HINSTANCE modulo;
static ULONG_PTR gdi;

// estado del menu abierto
static HWND ventana;
static POINT origen, pantalla;
static int ancho, alto, encima, armado, elegida;
static float cx, cy, s;
static bool movido, sucio;
static ULONGLONG inicio, cierre;
static WCHAR hora[32], fecha[96];
static float relojX, relojY, textoY;
static HDC dc;
static HBITMAP dib;
static HGDIOBJ dibAntes;
static DWORD *pixeles, *fondo;
static Bitmap *lienzo;
static Image *foto;
static RECT zona;

static float Tramo(float t) { return t < 0 ? 0 : t > 1 ? 1 : t; }
static float Rebote(float x) { float y = x - 1; return 1 + 2.70158f * y * y * y + 1.70158f * y * y; }
static BYTE A(float a) { return (BYTE)(Tramo(a) * 255); }

static int Mezcla(int a, int b, float v) {
    v = Tramo(v);
    int r = 0;
    for (int d = 0; d < 24; d += 8) r |= (int)(((a >> d) & 255) + (((b >> d) & 255) - ((a >> d) & 255)) * v) << d;
    return r;
}

static Color Pintar(float alfa, int rgb) {
    return Color(A(alfa), (BYTE)(rgb >> 16), (BYTE)(rgb >> 8), (BYTE)rgb);
}

static void Texto1(PCWSTR clave, WCHAR *destino, int tam) {
    PCWSTR v = Wh_GetStringSetting(clave);
    lstrcpynW(destino, v, tam);
    Wh_FreeStringSetting(v);
}

static bool Es(PCWSTR clave, PCWSTR valor) {
    PCWSTR v = Wh_GetStringSetting(clave);
    bool igual = !lstrcmpW(v, valor);
    Wh_FreeStringSetting(v);
    return igual;
}

// "#RRGGBB" o, si esta vacio o mal escrito, el valor por defecto
static int LeerColor(PCWSTR texto, int defecto) {
    if (lstrlenW(texto) != 7 || texto[0] != L'#') return defecto;
    WCHAR hex[12] = L"0x";
    lstrcatW(hex, texto + 1);
    int rgb = 0;
    return StrToIntExW(hex, STIF_SUPPORT_HEX, &rgb) ? rgb : defecto;
}

static int ColorAjuste(PCWSTR clave, int defecto) {
    WCHAR v[16];
    Texto1(clave, v, 16);
    return LeerColor(v, defecto);
}

// porcentaje entre 40 y 250; sin valor = 100
static float Porciento(PCWSTR clave) {
    int v = Wh_GetIntSetting(clave);
    return (v ? max(40, min(250, v)) : 100) / 100.f;
}

// textos por idioma, en el orden: bloquear, cerrar sesion, suspender, hibernar, reiniciar, apagar
struct Textos {
    PCWSTR codigo;
    WORD idioma;
    PCWSTR nombre[6], frase[6], confirmar;
};

static const Textos TEXTOS[] = {
    {L"en", LANG_ENGLISH,
     {L"Lock", L"Sign out", L"Sleep", L"Hibernate", L"Restart", L"Shut down"},
     {L"Your session stays protected", L"Your apps will close", L"The PC takes a rest", L"Everything is saved, then off",
      L"Back in a moment", L"See you next time"},
     L"Click again to confirm"},
    {L"es", LANG_SPANISH,
     {L"Bloquear", L"Cerrar sesión", L"Suspender", L"Hibernar", L"Reiniciar", L"Apagar"},
     {L"Tu sesión queda protegida", L"Se cierran tus programas", L"La PC queda en reposo", L"Se guarda todo y se apaga",
      L"Vuelve en un momento", L"Hasta la próxima"},
     L"Clic otra vez para confirmar"},
    {L"pt", LANG_PORTUGUESE,
     {L"Bloquear", L"Sair", L"Suspender", L"Hibernar", L"Reiniciar", L"Desligar"},
     {L"Sua sessão fica protegida", L"Seus programas serão fechados", L"O PC descansa", L"Tudo é salvo e desliga",
      L"Volta já", L"Até a próxima"},
     L"Clique de novo para confirmar"},
    {L"fr", LANG_FRENCH,
     {L"Verrouiller", L"Se déconnecter", L"Veille", L"Veille prolongée", L"Redémarrer", L"Arrêter"},
     {L"Votre session reste protégée", L"Vos applications seront fermées", L"Le PC se repose", L"Tout est enregistré",
      L"De retour dans un instant", L"À la prochaine"},
     L"Cliquez à nouveau pour confirmer"},
    {L"de", LANG_GERMAN,
     {L"Sperren", L"Abmelden", L"Energie sparen", L"Ruhezustand", L"Neu starten", L"Herunterfahren"},
     {L"Deine Sitzung bleibt geschützt", L"Deine Programme werden beendet", L"Der PC ruht sich aus",
      L"Alles wird gespeichert", L"Gleich wieder da", L"Bis zum nächsten Mal"},
     L"Zum Bestätigen erneut klicken"},
    {L"it", LANG_ITALIAN,
     {L"Blocca", L"Disconnetti", L"Sospendi", L"Iberna", L"Riavvia", L"Arresta"},
     {L"La sessione resta protetta", L"I programmi verranno chiusi", L"Il PC si riposa", L"Tutto salvato",
      L"Torna subito", L"Alla prossima"},
     L"Clicca di nuovo per confermare"},
};

static const Textos &IdiomaActual() {
    WORD sistema = PRIMARYLANGID(GetUserDefaultUILanguage());
    for (const Textos &t : TEXTOS)
        if (Es(L"texts.language", t.codigo)) return t;
    for (const Textos &t : TEXTOS)
        if (t.idioma == sistema) return t;
    return TEXTOS[0];
}

static void LeerOpciones() {
    const Textos &idioma = IdiomaActual();
    cfg.forma = Es(L"general.layout", L"fan") ? ABANICO : Es(L"general.layout", L"pills") ? PILDORAS : RADIAL;
    cfg.enElMouse = Es(L"general.position", L"cursor");
    cfg.soltando = Wh_GetIntSetting(L"general.releaseToSelect") != 0;
    cfg.confirmar = Wh_GetIntSetting(L"general.confirmPower") != 0;
    cfg.esmerilado = Es(L"pictures.background", L"blur");
    cfg.reloj = Wh_GetIntSetting(L"clock.showClock") != 0;
    cfg.verNombre = Wh_GetIntSetting(L"texts.showLabel") != 0;
    cfg.verFrase = Wh_GetIntSetting(L"texts.showPhrase") != 0;
    cfg.verAro = Wh_GetIntSetting(L"pictures.showRing") != 0;
    cfg.oscuridad = max(0, min(100, Wh_GetIntSetting(L"pictures.opacity")));
    cfg.tam = Porciento(L"sizes.size");
    cfg.velocidad = Porciento(L"general.speed");
    cfg.kBoton = Porciento(L"sizes.buttonSize");
    cfg.kFoto = Porciento(L"sizes.pictureSize");
    cfg.kSep = Porciento(L"sizes.spread");
    cfg.kTexto = Porciento(L"sizes.textSize");
    cfg.kReloj = Porciento(L"clock.clockSize");
    cfg.giro = (float)Wh_GetIntSetting(L"sizes.rotation");
    cfg.corrX = Wh_GetIntSetting(L"sizes.offsetX");
    cfg.corrY = Wh_GetIntSetting(L"sizes.offsetY");
    static const PCWSTR lugares[] = {L"top", L"bottom", L"topLeft", L"topRight", L"bottomLeft", L"bottomRight"};
    cfg.posReloj = 0;
    for (int i = 1; i < 6; i++)
        if (Es(L"clock.clockPosition", lugares[i])) cfg.posReloj = i;
    cfg.formaFoto = Es(L"pictures.pictureShape", L"square") ? 2 : Es(L"pictures.pictureShape", L"rounded") ? 1 : 0;
    Texto1(L"texts.confirmText", cfg.confirmacion, 96);
    if (!*cfg.confirmacion) lstrcpynW(cfg.confirmacion, idioma.confirmar, 96);
    Texto1(L"pictures.image", cfg.imagen, MAX_PATH);
    Texto1(L"pictures.backgroundImage", cfg.imagenFondo, MAX_PATH);
    Texto1(L"texts.font", cfg.fuente, 64);
    Texto1(L"clock.timeFormat", cfg.fHora, 32);
    Texto1(L"clock.dateFormat", cfg.fFecha, 48);

    // acento de Windows (guardado como ABGR) salvo que haya un color propio
    DWORD abgr = 0x00D47800, bytes = sizeof(abgr);
    RegGetValueW(HKEY_CURRENT_USER, L"Software\\Microsoft\\Windows\\DWM", L"AccentColor", RRF_RT_REG_DWORD, NULL, &abgr, &bytes);
    int acento = ColorAjuste(L"colors.color", ((abgr & 255) << 16) | (abgr & 0xFF00) | ((abgr >> 16) & 255));
    cfg.cBoton = ColorAjuste(L"colors.buttonColor", Mezcla(acento, 0, .78f));
    cfg.cSobre = ColorAjuste(L"colors.hoverColor", Mezcla(acento, 0xFFFFFF, .5f));
    cfg.cIcono = ColorAjuste(L"colors.iconColor", 0xFFFFFF);
    cfg.cIconoSobre = ColorAjuste(L"colors.hoverIconColor", Mezcla(acento, 0, .82f));
    cfg.cTexto = ColorAjuste(L"colors.textColor", 0xFFFFFF);
    cfg.cTinte = ColorAjuste(L"colors.tintColor", Mezcla(acento, 0, .9f));
    cfg.cAro = ColorAjuste(L"colors.ringColor", Mezcla(acento, 0xFFFFFF, .45f));

    cuantas = 0;
    static const PCWSTR nombres[] = {L"lock", L"signout", L"sleep", L"hibernate", L"restart", L"shutdown"};
    for (int i = 0; i < 16 && cuantas < MAX_OPCIONES; i++) {
        PCWSTR accion = Wh_GetStringSetting(L"options[%d].action", i);
        bool fin = !*accion;
        Accion a = NADA;
        for (int j = 0; j < 6; j++)
            if (!lstrcmpW(accion, nombres[j])) a = (Accion)(j + 1);
        Wh_FreeStringSetting(accion);
        if (fin) break;
        if (a == NADA) continue;
        Opcion &o = opciones[cuantas++];
        o.accion = a;
        o.resalte = 0;
        o.dibujo = NULL;
        PCWSTR n = Wh_GetStringSetting(L"options[%d].label", i);
        PCWSTR f = Wh_GetStringSetting(L"options[%d].phrase", i);
        PCWSTR im = Wh_GetStringSetting(L"options[%d].icon", i);
        PCWSTR col = Wh_GetStringSetting(L"options[%d].color", i);
        lstrcpynW(o.nombre, n, 64);
        lstrcpynW(o.frase, f, 128);
        if (!*o.nombre) lstrcpynW(o.nombre, idioma.nombre[a - 1], 64);
        if (!*o.frase) lstrcpynW(o.frase, idioma.frase[a - 1], 128);
        lstrcpynW(o.icono, im, MAX_PATH);
        o.color = LeerColor(col, cfg.cSobre);
        Wh_FreeStringSetting(n);
        Wh_FreeStringSetting(f);
        Wh_FreeStringSetting(im);
        Wh_FreeStringSetting(col);
    }
}

// --- geometria --------------------------------------------------------------

static float RadioFoto() { return (cfg.forma == RADIAL ? 74 : 56) * s * cfg.kFoto; }

static void Ubicar(const RECT &trabajo) {
    float libreAbajo = (float)(trabajo.bottom - pantalla.y);
    cx = cfg.enElMouse ? (float)(origen.x - pantalla.x) : ancho / 2.f;
    cy = cfg.enElMouse ? (float)(origen.y - pantalla.y) : alto / 2.f + 30 * s;
    float n = (float)max(1, cuantas), kb = cfg.kBoton, kd = cfg.kSep;
    float paso = 124 * max(kd, kb);
    float radioR = 185 * kd, radioA = 250 * kd;

    if (cfg.forma == ABANICO) {
        cx = ancho / 2.f;
        cy = libreAbajo - 80 * s;
    } else {
        float medioX = cfg.forma == RADIAL ? (radioR + 105 * kb) * s : (n * paso / 2 + 20) * s;
        float arriba = cfg.forma == RADIAL ? (radioR + 65 * kb) * s : (70 + 90 * cfg.kFoto + 30) * s;
        float abajo = cfg.forma == RADIAL ? (radioR + 85 * kb + 80 * cfg.kTexto) * s : (60 + 70 * kb + 80 * cfg.kTexto) * s;
        cx = max(medioX, min(ancho - medioX, cx));
        cy = max(arriba, min(alto - abajo, cy));
    }
    cx += cfg.corrX;
    cy += cfg.corrY;

    for (int i = 0; i < cuantas; i++) {
        if (cfg.forma == ABANICO) {
            float g = (cuantas > 1 ? 188 + i * 164.f / (cuantas - 1) : 270) * 0.0174533f;
            opciones[i].x = cx + cosf(g) * radioA * s;
            opciones[i].y = cy + sinf(g) * radioA * s;
        } else if (cfg.forma == RADIAL) {
            float g = (-90 + cfg.giro + i * 360.f / n) * 0.0174533f;
            opciones[i].x = cx + cosf(g) * radioR * s;
            opciones[i].y = cy + sinf(g) * radioR * s;
        } else {
            opciones[i].x = cx + (i - (n - 1) / 2) * paso * s;
            opciones[i].y = cy + 60 * s;
        }
    }
    textoY = cfg.forma == ABANICO ? cy - (radioA + 90 * kb) * s
             : cfg.forma == PILDORAS ? cy + (60 + 70 * kb) * s : cy + (radioR + 85 * kb) * s;

    float margen = 250 * s * cfg.kReloj;
    bool abajoReloj = cfg.posReloj == 1 || cfg.posReloj >= 4;
    relojX = cfg.posReloj < 2 ? ancho / 2.f : (cfg.posReloj == 2 || cfg.posReloj == 4) ? margen : ancho - margen;
    relojY = abajoReloj ? alto - 210 * s * cfg.kReloj : 150 * s * cfg.kReloj;
    // si el menu quedo arriba y tapa al reloj del medio, el reloj baja
    if (cfg.posReloj == 0 && cfg.forma != ABANICO && cy - 270 * s < relojY + 80 * s) relojY = alto - 210 * s * cfg.kReloj;
}

static int Boton(float x, float y) {
    for (int i = 0; i < cuantas; i++) {
        float dx = x - opciones[i].x, dy = y - opciones[i].y;
        float k = s * cfg.kBoton;
        if (cfg.forma == PILDORAS ? fabsf(dx) <= 60 * k && fabsf(dy) <= 36 * k : dx * dx + dy * dy <= 60 * k * 60 * k)
            return i;
    }
    return -1;
}

// --- dibujo -----------------------------------------------------------------

static void Circulo(Graphics &g, float x, float y, float r, const Color &c) {
    SolidBrush b(c);
    g.FillEllipse(&b, x - r, y - r, r * 2, r * 2);
}

static void Texto(Graphics &g, PCWSTR texto, PCWSTR fuente, float px, int estilo, float x, float y, const Color &c) {
    FontFamily elegida_(fuente);
    bool icono = !lstrcmpW(fuente, L"Segoe Fluent Icons");
    FontFamily respaldo(icono ? L"Segoe MDL2 Assets" : L"Segoe UI");
    Font f(elegida_.IsAvailable() ? &elegida_ : &respaldo, px, estilo, UnitPixel);
    StringFormat fmt;
    fmt.SetAlignment(StringAlignmentCenter);
    fmt.SetLineAlignment(StringAlignmentCenter);
    SolidBrush b(c);
    g.DrawString(texto, -1, &f, PointF(x, y), &fmt, &b);
}

static void Pildora(Graphics &g, float x, float y, float w, float h, const Color &c) {
    GraphicsPath p;
    p.AddArc(x - w / 2, y - h / 2, h, h, 90, 180);
    p.AddArc(x + w / 2 - h, y - h / 2, h, h, 270, 180);
    p.CloseFigure();
    SolidBrush b(c);
    g.FillPath(&b, &p);
}

static PCWSTR Glifo(Accion a) {
    switch (a) {
    case BLOQUEAR: return L"\xE72E";
    case SALIR: return L"\xF3B1";
    case SUSPENDER: return L"\xE708";
    case HIBERNAR: return L"\xE823";
    case REINICIAR: return L"\xE72C";
    default: return L"\xE7E8";
    }
}

static void Marco(GraphicsPath &p, float x, float y, float r) {
    if (cfg.formaFoto == 0) p.AddEllipse(x - r, y - r, r * 2, r * 2);
    else if (cfg.formaFoto == 2) p.AddRectangle(RectF(x - r, y - r, r * 2, r * 2));
    else {
        float c = r * .7f;
        p.AddArc(x - r, y - r, c, c, 180, 90);
        p.AddArc(x + r - c, y - r, c, c, 270, 90);
        p.AddArc(x + r - c, y + r - c, c, c, 0, 90);
        p.AddArc(x - r, y + r - c, c, c, 90, 90);
        p.CloseFigure();
    }
}

static void Retrato(Graphics &g, float x, float y, float k) {
    if (k <= .02f) return;
    float r = RadioFoto() * k;
    GraphicsPath halo, borde, recorte;
    Marco(halo, x, y, r * 1.34f);
    Marco(borde, x, y, r);
    Marco(recorte, x, y, r * .94f);
    SolidBrush suave(Pintar(.18f * k, cfg.cAro)), claro(Pintar(k, Mezcla(cfg.cAro, 0xFFFFFF, .7f)));
    g.FillPath(&suave, &halo);
    g.FillPath(&claro, &borde);
    if (!foto) return;
    g.SetClip(&recorte, CombineModeIntersect);
    g.DrawImage(foto, x - r * .94f, y - r * .94f, r * 1.88f, r * 1.88f);
    g.SetClip(Rect(zona.left, zona.top, zona.right - zona.left, zona.bottom - zona.top), CombineModeReplace);
}

static void Icono(Graphics &g, const Opcion &o, float x, float y, float px, const Color &tinta) {
    if (o.dibujo) g.DrawImage(o.dibujo, x - px * .6f, y - px * .6f, px * 1.2f, px * 1.2f);
    else Texto(g, Glifo(o.accion), L"Segoe Fluent Icons", px, FontStyleRegular, x, y + 2 * s, tinta);
}

static void Escena(Graphics &g, float t, float salida) {
    float entrada = Tramo(t / 220) * salida;
    if (cfg.reloj) {
        float k = s * cfg.kReloj, y = relojY + (1 - Tramo(t / 320)) * 30 * s;
        Texto(g, hora, L"Segoe UI Light", 92 * k, FontStyleRegular, relojX, y, Pintar(entrada * .92f, cfg.cTexto));
        Texto(g, fecha, cfg.fuente, 20 * k, FontStyleRegular, relojX, y + 63 * k, Pintar(entrada * .65f, cfg.cTexto));
    }

    float centro = Rebote(Tramo(t / 300)) * salida;
    if (cfg.forma != PILDORAS) {
        float r = (cfg.forma == ABANICO ? 250 : 185) * s * cfg.kSep * Rebote(Tramo(t / 380)) * salida;
        Pen aro(Pintar(entrada * .45f, cfg.cAro), 1.6f * s);
        if (cfg.verAro && r > 1) g.DrawArc(&aro, cx - r, cy - r, r * 2, r * 2, cfg.forma == ABANICO ? 180.f : 0.f, cfg.forma == ABANICO ? 180.f : 360.f);
        Retrato(g, cx, cy, centro);
    } else {
        Retrato(g, cx, cy - 70 * s * cfg.kFoto, centro);
    }

    float kb = s * cfg.kBoton;
    for (int i = 0; i < cuantas; i++) {
        Opcion &o = opciones[i];
        float p = Tramo((t - 40 - i * 45) / 300);
        if (p <= 0) continue;
        float e = Rebote(p) * salida, v = o.resalte, alfa = p * salida;
        float desdeY = cfg.forma == PILDORAS ? o.y : cy;
        float x = cx + (o.x - cx) * e, y = desdeY + (o.y - desdeY) * e;
        Color relleno = Pintar(alfa * .97f, Mezcla(cfg.cBoton, o.color, v));
        Color tinta = Pintar(alfa, Mezcla(cfg.cIcono, cfg.cIconoSobre, v));
        float crece = (.4f + .6f * e) * (1 + .12f * v);
        if (cfg.forma == PILDORAS) {
            Pildora(g, x, y, 108 * kb * crece, 58 * kb * crece, relleno);
            Icono(g, o, x, y, 26 * kb * crece, tinta);
        } else {
            float r = (cfg.forma == ABANICO ? 46 : 52) * kb * crece;
            if (v > .02f) Circulo(g, x, y, r + 30 * kb * v, Pintar(alfa * .24f * v, o.color));
            Circulo(g, x, y, r, relleno);
            Icono(g, o, x, y, 30 * kb * crece, tinta);
        }
    }

    if (encima >= 0) {
        Opcion &o = opciones[encima];
        float k = armado == encima ? 1 : o.resalte, baja = (1 - k) * 14 * s, kt = s * cfg.kTexto;
        if (cfg.verNombre)
            Texto(g, o.nombre, cfg.fuente, 40 * kt, FontStyleBold, cx, textoY + baja, Pintar(entrada * k, cfg.cTexto));
        // el pedido de confirmacion se muestra aunque las frases esten apagadas
        if (cfg.verFrase || armado == encima)
            Texto(g, armado == encima ? cfg.confirmacion : o.frase, cfg.fuente, 18 * kt, FontStyleItalic, cx,
                  textoY + 40 * kt + baja, Pintar(entrada * k * .75f, cfg.cTexto));
    }
}

// Solo se redibuja el rectangulo donde se mueve algo; el resto queda como estaba.
static void Dibujar() {
    float t = (float)(GetTickCount64() - inicio) * cfg.velocidad;
    float salida = cierre ? 1 - Tramo((float)(GetTickCount64() - cierre) * cfg.velocidad / 180) : 1;
    for (int y = zona.top; y < zona.bottom; y++)
        CopyMemory(pixeles + (size_t)y * ancho + zona.left, fondo + (size_t)y * ancho + zona.left,
                   (size_t)(zona.right - zona.left) * 4);
    {
        Graphics g(lienzo);
        g.SetSmoothingMode(SmoothingModeAntiAlias);
        g.SetTextRenderingHint(TextRenderingHintAntiAliasGridFit);
        g.SetInterpolationMode(InterpolationModeHighQualityBilinear);
        g.SetClip(Rect(zona.left, zona.top, zona.right - zona.left, zona.bottom - zona.top), CombineModeReplace);
        Escena(g, t, salida);
    }
    POINT cero = {0, 0};
    SIZE tam = {ancho, alto};
    // el fundido del conjunto lo hace Windows, sin tocar pixel por pixel
    BLENDFUNCTION mezcla = {AC_SRC_OVER, 0, A(min(Tramo(t / 200), salida)), AC_SRC_ALPHA};
    UPDATELAYEREDWINDOWINFO info = {sizeof(info), NULL, &pantalla, &tam, dc, &cero, 0, &mezcla, ULW_ALPHA, &zona};
    UpdateLayeredWindowIndirect(ventana, &info);
}

static void Velo(Graphics &g, float alfa) {
    SolidBrush velo(Pintar(alfa, cfg.cTinte));
    g.FillRectangle(&velo, 0, 0, ancho, alto);
}

static bool PrepararFondo() {
    size_t total = (size_t)ancho * alto;
    fondo = (DWORD *)VirtualAlloc(NULL, total * 4, MEM_COMMIT | MEM_RESERVE, PAGE_READWRITE);
    if (!fondo) return false;

    Image *propia = *cfg.imagenFondo ? new Image(cfg.imagenFondo) : NULL;
    if (propia && propia->GetLastStatus() == Ok && propia->GetWidth() && propia->GetHeight()) {
        // cubre la pantalla sin deformar la imagen
        float w = (float)propia->GetWidth(), h = (float)propia->GetHeight(), k = max(ancho / w, alto / h);
        Graphics g(lienzo);
        g.SetInterpolationMode(InterpolationModeHighQualityBicubic);
        g.DrawImage(propia, (ancho - w * k) / 2, (alto - h * k) / 2, w * k, h * k);
        Velo(g, cfg.oscuridad / 100.f * .85f);
    } else if (cfg.esmerilado) {
        // foto de la pantalla achicada 12 veces y vuelta a agrandar: desenfoque barato
        int w = max(1, ancho / 12), h = max(1, alto / 12);
        HDC real = GetDC(NULL), chico = CreateCompatibleDC(real);
        HBITMAP mapa = CreateCompatibleBitmap(real, w, h);
        HGDIOBJ antes = SelectObject(chico, mapa);
        SetStretchBltMode(chico, HALFTONE);
        StretchBlt(chico, 0, 0, w, h, real, pantalla.x, pantalla.y, ancho, alto, SRCCOPY);
        SelectObject(chico, antes);
        {
            Bitmap reducida(mapa, (HPALETTE)NULL);
            Graphics g(lienzo);
            g.SetInterpolationMode(InterpolationModeHighQualityBicubic);
            g.SetPixelOffsetMode(PixelOffsetModeHalf);
            ImageAttributes bordes;
            bordes.SetWrapMode(WrapModeTileFlipXY);
            g.DrawImage(&reducida, Rect(0, 0, ancho, alto), 0, 0, w, h, UnitPixel, &bordes);
            Velo(g, cfg.oscuridad / 100.f * .85f);
        }
        DeleteObject(mapa);
        DeleteDC(chico);
        ReleaseDC(NULL, real);
    } else {
        Graphics g(lienzo);
        // con alfa 0 la ventana dejaria pasar los clics
        g.Clear(Pintar(max(cfg.oscuridad, 1) / 100.f, cfg.cTinte));
    }
    delete propia;
    CopyMemory(fondo, pixeles, total * 4);
    return true;
}

// --- acciones ---------------------------------------------------------------

static void PermisoDeApagado() {
    HANDLE token;
    TOKEN_PRIVILEGES p = {1};
    p.Privileges[0].Attributes = SE_PRIVILEGE_ENABLED;
    if (!OpenProcessToken(GetCurrentProcess(), TOKEN_ADJUST_PRIVILEGES, &token)) return;
    if (LookupPrivilegeValueW(NULL, L"SeShutdownPrivilege", &p.Privileges[0].Luid))
        AdjustTokenPrivileges(token, FALSE, &p, 0, NULL, NULL);
    CloseHandle(token);
}

static void Apagado(PCWSTR argumentos) {
    WCHAR exe[MAX_PATH], cmd[MAX_PATH];
    GetSystemDirectoryW(exe, MAX_PATH);
    lstrcatW(exe, L"\\shutdown.exe");
    lstrcpyW(cmd, L"shutdown.exe ");
    lstrcatW(cmd, argumentos);
    STARTUPINFOW si = {sizeof(si)};
    PROCESS_INFORMATION pi;
    if (CreateProcessW(exe, cmd, NULL, NULL, FALSE, CREATE_NO_WINDOW, NULL, NULL, &si, &pi)) {
        CloseHandle(pi.hThread);
        CloseHandle(pi.hProcess);
    }
}

static void Ejecutar(Accion a) {
    Wh_Log(L"accion %d", a);
    switch (a) {
    case BLOQUEAR: LockWorkStation(); break;
    case SALIR: ExitWindowsEx(EWX_LOGOFF, 0); break;
    case SUSPENDER:
    case HIBERNAR:
        PermisoDeApagado();
        SetSuspendState(a == HIBERNAR, FALSE, FALSE);
        break;
    case REINICIAR: Apagado(L"/r /t 0"); break;
    case APAGAR: {
        DWORD rapido = 0, bytes = sizeof(rapido);
        RegGetValueW(HKEY_LOCAL_MACHINE, L"SYSTEM\\CurrentControlSet\\Control\\Session Manager\\Power", L"HiberbootEnabled",
                     RRF_RT_REG_DWORD, NULL, &rapido, &bytes);
        Apagado(rapido ? L"/s /hybrid /t 0" : L"/s /t 0");
        break;
    }
    default: break;
    }
}

// --- ventana ----------------------------------------------------------------

static void Cerrar(int opcion) {
    if (cierre) return;
    elegida = opcion;
    cierre = GetTickCount64();
}

static void Elegir(int i) {
    if (i < 0) return;
    Accion a = opciones[i].accion;
    if (cfg.confirmar && (a == REINICIAR || a == APAGAR) && armado != i) {
        armado = i;
        sucio = true;
        return;
    }
    Cerrar(i);
}

static void Sobre(float x, float y) {
    int i = Boton(x, y);
    if (i == encima) return;
    encima = i;
    armado = -1;
    sucio = true;
}

// libera todo lo del menu abierto (sirve tambien si quedo a medio abrir)
static void Liberar() {
    DestroyWindow(ventana);
    ventana = NULL;
    delete foto;
    for (int i = 0; i < cuantas; i++) {
        delete opciones[i].dibujo;
        opciones[i].dibujo = NULL;
    }
    delete lienzo;
    foto = NULL;
    lienzo = NULL;
    if (dc) {
        if (dib) {
            SelectObject(dc, dibAntes);
            DeleteObject(dib);
        }
        DeleteDC(dc);
    }
    dc = NULL;
    dib = NULL;
    if (fondo) VirtualFree(fondo, 0, MEM_RELEASE);
    fondo = NULL;
}

static void Destruir() {
    Accion a = elegida >= 0 ? opciones[elegida].accion : NADA;
    Liberar();
    Ejecutar(a);
}

static LRESULT CALLBACK Ventana(HWND h, UINT m, WPARAM w, LPARAM l) {
    switch (m) {
    case WM_MOUSEMOVE:
        Sobre((short)LOWORD(l), (short)HIWORD(l));
        return 0;
    case WM_SETCURSOR:
        SetCursor(LoadCursorW(NULL, encima >= 0 ? (PCWSTR)IDC_HAND : (PCWSTR)IDC_ARROW));
        return TRUE;
    case WM_LBUTTONDOWN: {
        int i = Boton((short)LOWORD(l), (short)HIWORD(l));
        if (i < 0) Cerrar(-1);
        else Elegir(i);
        return 0;
    }
    case WM_RBUTTONDOWN:
        Cerrar(-1);
        return 0;
    case WM_TIMER: {
        if (GetAsyncKeyState(VK_ESCAPE) < 0) Cerrar(-1);
        ULONGLONG ahora = GetTickCount64();
        if (cierre && (ahora - cierre) * cfg.velocidad > 190) {
            Destruir();
            return 0;
        }
        bool animando = cierre || (ahora - inicio) * cfg.velocidad < 340 + 45 * cuantas;
        for (int i = 0; i < cuantas; i++) {
            float meta = i == encima ? 1.f : 0.f, falta = meta - opciones[i].resalte;
            if (falta == 0) continue;
            opciones[i].resalte = fabsf(falta) < .02f ? meta : opciones[i].resalte + falta * min(1.f, .22f * cfg.velocidad);
            animando = true;
        }
        // quieto = no se dibuja nada
        if (animando || sucio) {
            sucio = false;
            Dibujar();
        }
        return 0;
    }
    }
    return DefWindowProcW(h, m, w, l);
}

static void Abrir() {
    if (ventana || !gdi) return;
    ULONGLONG empieza = GetTickCount64();
    LeerOpciones();
    if (!cuantas) return;

    MONITORINFO mon = {sizeof(mon)};
    GetMonitorInfoW(MonitorFromPoint(origen, MONITOR_DEFAULTTOPRIMARY), &mon);
    pantalla = {mon.rcMonitor.left, mon.rcMonitor.top};
    ancho = mon.rcMonitor.right - mon.rcMonitor.left;
    alto = mon.rcMonitor.bottom - mon.rcMonitor.top;

    ventana = CreateWindowExW(WS_EX_LAYERED | WS_EX_TOPMOST | WS_EX_TOOLWINDOW, L"DesktopPowerMenu", L"", WS_POPUP,
                              pantalla.x, pantalla.y, ancho, alto, NULL, NULL, modulo, NULL);
    if (!ventana) return;
    s = GetDpiForWindow(ventana) / 96.f * cfg.tam * min(1.f, alto / 1000.f);
    BITMAPINFO bi = {};
    bi.bmiHeader.biSize = sizeof(bi.bmiHeader);
    bi.bmiHeader.biWidth = ancho;
    bi.bmiHeader.biHeight = -alto;
    bi.bmiHeader.biPlanes = 1;
    bi.bmiHeader.biBitCount = 32;
    dc = CreateCompatibleDC(NULL);
    dib = CreateDIBSection(dc, &bi, DIB_RGB_COLORS, (void **)&pixeles, NULL, 0);
    if (!dib) {
        Liberar();
        return;
    }
    dibAntes = SelectObject(dc, dib);
    lienzo = new Bitmap(ancho, alto, ancho * 4, PixelFormat32bppPARGB, (BYTE *)pixeles);
    if (!PrepararFondo()) {
        Liberar();
        return;
    }

    if (*cfg.imagen) {
        foto = new Image(cfg.imagen);
        if (foto->GetLastStatus() != Ok) {
            delete foto;
            foto = NULL;
        }
    }
    for (int i = 0; i < cuantas; i++) {
        if (!*opciones[i].icono) continue;
        Image *im = new Image(opciones[i].icono);
        if (im->GetLastStatus() == Ok) opciones[i].dibujo = im;
        else delete im;
    }
    GetTimeFormatEx(LOCALE_NAME_USER_DEFAULT, *cfg.fHora ? 0 : TIME_NOSECONDS, NULL, *cfg.fHora ? cfg.fHora : NULL, hora, 32);
    GetDateFormatEx(LOCALE_NAME_USER_DEFAULT, *cfg.fFecha ? 0 : DATE_LONGDATE, NULL, *cfg.fFecha ? cfg.fFecha : NULL, fecha, 96, NULL);

    Ubicar(mon.rcWork);
    encima = armado = elegida = -1;
    movido = false;
    cierre = 0;

    // primer cuadro: pantalla entera (el fondo); despues solo la zona del menu
    zona = {0, 0, ancho, alto};
    inicio = GetTickCount64();
    Dibujar();
    ShowWindow(ventana, SW_SHOW);
    // una entrada vacia permite tomar el foco desde un proceso en segundo plano
    INPUT vacia = {};
    SendInput(1, &vacia, sizeof(INPUT));
    SetForegroundWindow(ventana);
    Wh_Log(L"menu opened in %llu ms", GetTickCount64() - empieza);
    // zona que se redibuja: todo lo que puede moverse
    zona = {ancho, alto, 0, 0};
    auto incluir = [](float x, float y, float mx, float arriba, float abajo) {
        zona.left = max(0L, min(zona.left, (LONG)(x - mx)));
        zona.right = min((LONG)ancho, max(zona.right, (LONG)(x + mx)));
        zona.top = max(0L, min(zona.top, (LONG)(y - arriba)));
        zona.bottom = min((LONG)alto, max(zona.bottom, (LONG)(y + abajo)));
    };
    float foto_ = RadioFoto() * 1.6f + 90 * s * cfg.kFoto, boton = 130 * s * cfg.kBoton;
    incluir(cx, cy, foto_, foto_, foto_);
    for (int i = 0; i < cuantas; i++) incluir(opciones[i].x, opciones[i].y, boton, boton, boton);
    incluir(cx, textoY, 460 * s * cfg.kTexto, 60 * s * cfg.kTexto, 100 * s * cfg.kTexto);
    if (cfg.reloj) incluir(relojX, relojY, 420 * s * cfg.kReloj, 100 * s * cfg.kReloj, 130 * s * cfg.kReloj);
    SetTimer(ventana, 1, 15, NULL);
}

// --- deteccion del gesto ----------------------------------------------------

static UINT_PTR espera;
static std::atomic<bool> seguir;
static std::atomic<int> teclaGesto, esperaMs;

static void Soltar() {
    if (espera) KillTimer(NULL, espera);
    espera = 0;
}

static ULONGLONG apretado;

static void CALLBACK Vencio(HWND, UINT, UINT_PTR, DWORD) {
    Soltar();
    Wh_Log(L"hold finished %llu ms after the press", GetTickCount64() - apretado);
    Abrir();
}

static bool EsEscritorio(POINT p) {
    HWND raiz = GetAncestor(WindowFromPoint(p), GA_ROOT);
    WCHAR clase[32];
    return raiz && GetClassNameW(raiz, clase, 32) && (!lstrcmpW(clase, L"Progman") || !lstrcmpW(clase, L"WorkerW"));
}

// corre en el hilo del menu
static void Gesto(WPARAM w, POINT p) {
    if (ventana) {
        if (abs(p.x - origen.x) > 30 || abs(p.y - origen.y) > 30) movido = true;
        // el boton se apreto sobre el escritorio: el movimiento le llega a el, no a la ventana
        if (w == WM_MOUSEMOVE) Sobre((float)(p.x - pantalla.x), (float)(p.y - pantalla.y));
        // sin moverse no se elige nada: el menu pudo abrir con un boton debajo del puntero
        else if (w == WM_MBUTTONUP && cfg.soltando && movido && !cierre) Elegir(Boton((float)(p.x - pantalla.x), (float)(p.y - pantalla.y)));
    } else if (w == WM_MBUTTONDOWN) {
        Soltar();
        int tecla = teclaGesto;
        if ((!tecla || GetAsyncKeyState(tecla) < 0) && EsEscritorio(p)) {
            origen = p;
            apretado = GetTickCount64();
            espera = SetTimer(NULL, 0, esperaMs, Vencio);
        }
    } else if (w == WM_MBUTTONUP) {
        Soltar();
    } else if (w == WM_MOUSEMOVE && espera && (abs(p.x - origen.x) > 10 || abs(p.y - origen.y) > 10)) {
        Soltar();
    }
}

// El enganche vive en un hilo aparte que no hace nada mas: dibujar el menu nunca frena el mouse.
static LRESULT CALLBACK Raton(int codigo, WPARAM w, LPARAM l) {
    if (codigo == HC_ACTION && (w == WM_MBUTTONDOWN || w == WM_MBUTTONUP || (w == WM_MOUSEMOVE && seguir))) {
        POINT p = ((MSLLHOOKSTRUCT *)l)->pt;
        // las coordenadas de pantalla entran en 16 bits con signo
        PostThreadMessageW(idHilo, WM_APP, w, MAKELPARAM(p.x, p.y));
    }
    return CallNextHookEx(NULL, codigo, w, l);
}

static DWORD WINAPI Entrada(LPVOID) {
    HHOOK gancho = SetWindowsHookExW(WH_MOUSE_LL, Raton, modulo, 0);
    MSG m;
    while (GetMessageW(&m, NULL, 0, 0) > 0) DispatchMessageW(&m);
    if (gancho) UnhookWindowsHookEx(gancho);
    return 0;
}

// el hilo puede no tener cola de mensajes todavia: insistir hasta que termine
static void Parar(HANDLE h, DWORD id) {
    do PostThreadMessageW(id, WM_QUIT, 0, 0);
    while (WaitForSingleObject(h, 200) == WAIT_TIMEOUT);
    CloseHandle(h);
}

// GDI+ loads the installed fonts the first time text is drawn, which can be slow on a
// cold boot: do it once when the mod starts instead of when the menu is opened.
static void Precalentar() {
    ULONGLONG empieza = GetTickCount64();
    LeerOpciones();
    Bitmap prueba(64, 64, PixelFormat32bppPARGB);
    Graphics g(&prueba);
    PCWSTR fuentes[] = {cfg.fuente, L"Segoe UI Light", L"Segoe Fluent Icons"};
    for (PCWSTR fuente : fuentes) Texto(g, L"12:00", fuente, 20, FontStyleRegular, 32, 32, Color(255, 255, 255, 255));
    // the option name is bold and the phrase italic: for most fonts those are separate files
    Texto(g, L"12:00", cfg.fuente, 20, FontStyleBold, 32, 32, Color(255, 255, 255, 255));
    Texto(g, L"12:00", cfg.fuente, 20, FontStyleItalic, 32, 32, Color(255, 255, 255, 255));
    Wh_Log(L"ready, fonts loaded in %llu ms", GetTickCount64() - empieza);
}

static DWORD WINAPI Hilo(LPVOID) {
    WNDCLASSW clase = {};
    clase.lpfnWndProc = Ventana;
    clase.hInstance = modulo;
    clase.lpszClassName = L"DesktopPowerMenu";
    RegisterClassW(&clase);

    MSG m;
    PeekMessageW(&m, NULL, 0, 0, PM_NOREMOVE);  // crea la cola antes de que lleguen eventos
    DWORD idEntrada;
    HANDLE entrada = CreateThread(NULL, 0, Entrada, NULL, 0, &idEntrada);

    // GDI+ stays loaded while the mod runs, so its font cache is kept between openings
    GdiplusStartupInput arranque;
    if (GdiplusStartup(&gdi, &arranque, NULL) == Ok) {
        Precalentar();
    } else {
        Wh_Log(L"GdiplusStartup failed, the menu won't open");
        gdi = 0;
    }

    while (GetMessageW(&m, NULL, 0, 0) > 0) {
        if (!m.hwnd && m.message == WM_APP) Gesto(m.wParam, {(short)LOWORD(m.lParam), (short)HIWORD(m.lParam)});
        else DispatchMessageW(&m);
        // el movimiento solo interesa mientras se espera o con el menu abierto
        seguir = espera || ventana;
    }

    if (entrada) Parar(entrada, idEntrada);
    if (ventana) {
        elegida = -1;
        Destruir();
    }
    if (gdi) GdiplusShutdown(gdi);
    gdi = 0;
    UnregisterClassW(L"DesktopPowerMenu", modulo);
    return 0;
}

static void LeerGesto() {
    teclaGesto = Es(L"general.modifier", L"ctrl") ? VK_CONTROL : Es(L"general.modifier", L"alt") ? VK_MENU : Es(L"general.modifier", L"shift") ? VK_SHIFT : 0;
    esperaMs = max(100, min(2000, Wh_GetIntSetting(L"general.holdMs")));
}

BOOL WhTool_ModInit() {
    GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS | GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
                       (LPCWSTR)&WhTool_ModInit, &modulo);
    LeerGesto();
    hilo = CreateThread(NULL, 0, Hilo, NULL, 0, &idHilo);
    return hilo != NULL;
}

// las del menu se leen al abrirlo; las del gesto, ahora
void WhTool_ModSettingsChanged() {
    LeerGesto();
}

void WhTool_ModUninit() {
    if (!hilo) return;
    Parar(hilo, idHilo);
    hilo = NULL;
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

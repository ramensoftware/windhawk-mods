// ==WindhawkMod==
// @id              winui-context-menu-animation
// @name            WinUI Context Menu Animation
// @name:pt         Menus de Contexto com Animação WinUI
// @name:es         Menús contextuales con animación WinUI
// @description     Adds WinUI-style opening and closing animations to classic Win32 context menus and, optionally, ComboBox dropdowns in Windows 11
// @description:pt  Adiciona animações de abertura e fechamento no estilo WinUI aos menus de contexto Win32 clássicos e, opcionalmente, às listas de ComboBox no Windows 11
// @description:es  Agrega animaciones de apertura y cierre al estilo WinUI a los menús contextuales clásicos de Win32 y, opcionalmente, a las listas de ComboBox en Windows 11
// @version         1.0.2.1
// @author          DanIsOnGit
// @github          https://github.com/DanIsOnGit
// @include         *
// @compilerOptions -lgdi32 -lcomctl32 -ldwmapi -ldcomp -ld2d1
// @license         MIT
// ==/WindhawkMod==

// ==WindhawkModSettings==
/*
- contextMenus:
    - animationDuration: 250
      $name: Animation duration (ms)
      $name:pt: Duração da animação (ms)
      $name:es: Duración de la animación (ms)
      $description: "Total duration of the menu opening animation in milliseconds. WinUI standard values: 167 (fast), 250 (normal), 333 (slow)."
      $description:pt: "Tempo total da animação de abertura do menu em milissegundos. Valores padrão do WinUI: 167 (rápido), 250 (normal), 333 (lento)."
      $description:es: "Duración total de la animación de apertura del menú en milisegundos. Valores estándar de WinUI: 167 (rápido), 250 (normal), 333 (lento)."
    - fadeDuration: 33
      $name: Fade-in duration (%)
      $name:pt: Duração do fade-in (%)
      $name:es: Duración del desvanecimiento (%)
      $description: "Percentage of the animation used for the linear fade-in effect (0 = no fade, 100 = fade for the entire animation). The WinUI spec defines opacity fade as linear at 83 ms; at the default 250 ms duration this corresponds to 33%."
      $description:pt: "Porcentagem da animação usada para o efeito de fade-in linear (0 = sem fade, 100 = fade durante toda a animação). O spec WinUI define o fade de opacidade como linear em 83 ms; na duração padrão de 250 ms isso corresponde a 33%."
      $description:es: "Porcentaje de la animación utilizado para el efecto de desvanecimiento lineal (0 = sin fade, 100 = fade durante toda la animación). La especificación de WinUI define el fade de opacidad como lineal en 83 ms; con la duración predeterminada de 250 ms esto corresponde al 33%."
    - commandBarFlyoutOpening: false
      $name: CommandBarFlyout-style opening
      $name:pt: Abertura como CommandBarFlyout
      $name:es: Apertura al estilo CommandBarFlyout
      $description: "Open context menus in place with a fixed 83 ms fade, like File Explorer. Menus from menu bars and buttons, and submenus, slide using the animation duration and fade settings above."
      $description:pt: "Abre os menus de contexto na posição final com um fade fixo de 83 ms, como no Explorador de Arquivos. Os menus de barras de menu e de botões e os submenus deslizam com a duração e a porcentagem de fade configuradas acima."
      $description:es: "Abre los menús contextuales en su posición final con un desvanecimiento fijo de 83 ms, como en el Explorador de archivos. Los menús de barras de menú y de botones y los submenús se deslizan con la duración y el porcentaje configurados arriba."
    - suppressSelectionFade: false
      $name: Suppress selection fade
      $name:pt: Suprimir fade de seleção
      $name:es: Suprimir fade de selección
      $description: "Suppresses the item highlight fade that lingers after closing a menu (Windows selection fade). When enabled, the selected item disappears immediately instead of fading out."
      $description:pt: "Suprime o fade do item destacado que persiste após fechar o menu (selection fade do Windows). Quando ativado, o item selecionado desaparece imediatamente em vez de desaparecer gradualmente."
      $description:es: "Suprime el fade del elemento resaltado que persiste tras cerrar un menú (selection fade de Windows). Cuando está activado, el elemento seleccionado desaparece inmediatamente en lugar de desvanecerse."
  $name: "— Context Menus —"
  $name:pt: "— Menus de Contexto —"
  $name:es: "— Menús Contextuales —"

- comboBox:
    - enabled: false
      $name: Enable WinUI ComboBox animation
      $name:pt: Ativar animação de ComboBox estilo WinUI
      $name:es: Activar animación de ComboBox estilo WinUI
      $description: "Replace the Windows slide of Win32 ComboBox and Auto-Suggest Dropdown lists with the WinUI ComboBox opening, also used by the File Explorer view slider. The list starts at half its height and grows to its full height from where it opens, with the WinUI easing; the view slider grows from its middle. The date picker calendar opens like the WinUI CalendarDatePicker, sliding in from its box in 367 ms. All of them fade out in 83 ms when they close."
      $description:pt: "Substitui o slide do Windows nas listas de ComboBox Win32 e Auto-Suggest Dropdown pela abertura do ComboBox do WinUI, usada também no seletor de exibição do Explorador de Arquivos. A lista começa com metade da altura e cresce até a altura inteira a partir de onde abre, com o easing do WinUI; o seletor de exibição cresce a partir do meio. O calendário dos seletores de data abre como o CalendarDatePicker do WinUI, deslizando a partir da caixa em 367 ms. Todos somem com um fade de 83 ms ao fechar."
      $description:es: "Sustituye el slide de Windows en las listas de ComboBox Win32 y Auto-Suggest Dropdown por la apertura del ComboBox de WinUI, usada también en el selector de vista del Explorador de archivos. La lista empieza con la mitad de su altura y crece hasta su altura completa desde donde se abre, con el easing de WinUI; el selector de vista crece desde su centro. El calendario de los selectores de fecha se abre como el CalendarDatePicker de WinUI, deslizándose desde su cuadro en 367 ms. Todos desaparecen con un desvanecimiento de 83 ms al cerrarse."
    - openOverSelection: true
      $name: Open over the selected item
      $name:pt: Abrir sobre o item selecionado
      $name:es: Abrir sobre el elemento seleccionado
      $description: "Like the WinUI ComboBox, the list of a non-editable ComboBox opens with the selected item over the box and grows from it. Editable ComboBoxes keep opening below or above the box."
      $description:pt: "Como no ComboBox do WinUI, a lista de uma combobox não editável abre com o item selecionado sobre a caixa e cresce a partir dele. As comboboxes editáveis continuam abrindo abaixo ou acima da caixa."
      $description:es: "Como en el ComboBox de WinUI, la lista de un ComboBox no editable se abre con el elemento seleccionado sobre el cuadro y crece desde él. Los ComboBox editables siguen abriéndose debajo o encima del cuadro."
    - animationDuration: 0
      $name: Animation duration (ms)
      $name:pt: Duração da animação (ms)
      $name:es: Duración de la animación (ms)
      $description: "Duration of the list opening in milliseconds. Set to 0 to use the WinUI duration of 250 ms."
      $description:pt: "Duração da abertura da lista em milissegundos. Defina como 0 para usar a duração do WinUI, de 250 ms."
      $description:es: "Duración de la apertura de la lista en milisegundos. Establece 0 para usar la duración de WinUI, de 250 ms."
  $name: "— ComboBox Dropdowns —"
  $name:pt: "— Dropdowns de ComboBox —"
  $name:es: "— Dropdowns de ComboBox —"

- cornerRadius:
    - enabled: false
      $name: Use a custom corner radius
      $name:pt: Usar raio personalizado
      $name:es: Usar radio personalizado
      $description: "Turn on only if you use a mod that changes the corner radius of windows, such as Custom Window Corner Radius, and enter the same values here. This radius only applies during the animations, to the copy of the menu or list that is animated; it doesn't change the corners of the menus themselves. When off, the animations use the Windows default corners."
      $description:pt: "Ative só se você usa um mod que muda o arredondamento das janelas, como o Custom Window Corner Radius, e use aqui os mesmos valores. Este raio só vale durante as animações, na cópia do menu ou da lista que é animada; ele não muda o arredondamento dos menus em si. Desativado, as animações usam os cantos padrão do Windows."
      $description:es: "Actívalo solo si usas un mod que cambia el redondeo de las ventanas, como Custom Window Corner Radius, y usa aquí los mismos valores. Este radio solo se aplica durante las animaciones, a la copia del menú o de la lista que se anima; no cambia el redondeo de los menús en sí. Desactivado, las animaciones usan las esquinas predeterminadas de Windows."
    - smallRadius: 4
      $name: Small corner radius (px)
      $name:pt: Raio pequeno (px)
      $name:es: Radio pequeño (px)
      $description: "Used by menus and lists. Windows default: 4."
      $description:pt: "Usado pelos menus e pelas listas. Padrão do Windows: 4."
      $description:es: "Usado por los menús y las listas. Predeterminado de Windows: 4."
    - radius: 8
      $name: Corner radius (px)
      $name:pt: Raio normal (px)
      $name:es: Radio normal (px)
      $description: "Used by popups with large corners. Windows default: 8."
      $description:pt: "Usado pelos popups com cantos grandes. Padrão do Windows: 8."
      $description:es: "Usado por las ventanas emergentes con esquinas grandes. Predeterminado de Windows: 8."
  $name: "— Rounded Corners —"
  $name:pt: "— Cantos Arredondados —"
  $name:es: "— Esquinas Redondeadas —"
*/
// ==/WindhawkModSettings==

// ==WindhawkModReadme==
/*
![Preview](https://raw.githubusercontent.com/DanIsOnGit/assets/refs/heads/main/WinUI%20Context%20Menu%20Animation%201.0.2%20-%20Menus.gif)
![Preview](https://raw.githubusercontent.com/DanIsOnGit/assets/refs/heads/main/WinUI%20Context%20Menu%20Animation%201.0.2%20-%20ComboBox.gif)
# WinUI Context Menu Animation

## English

This mod brings the motion of modern **WinUI applications** to classic **Win32
context menus and popup menus** in Windows 11, and optionally to **ComboBox
dropdowns**.

Instead of appearing instantly, menus slide into view with the **WinUI "Direct
Entry" easing curve** and a short fade-in, and close with the 83 ms fade of the
WinUI MenuFlyout.

Each menu and submenu independently determines whether it should animate **upward or
downward** based on its actual position on the screen. This ensures consistent behavior
with how Windows naturally flips menus near screen edges.

### Features

• WinUI-style vertical slide with the exact easing curve, cubic-bezier(0, 0, 0, 1)  
• 83 ms fade-out when a menu closes, like the WinUI MenuFlyout  
• WinUI-like shadow that fades in after the slide  
• Optional CommandBarFlyout-style opening: context menus fade in place, like in File Explorer  
• Configurable animation and fade times  
• Independent direction detection for menus and submenus  
• Compatible with context menus, menu bars, and nested submenus  
• Follows the DWM corner preference, with an optional custom radius for corner mods  
• Frames paced on the compositor clock  
• Automatic support for transparency mods

### ComboBox dropdowns (optional)

Turned on with **Enable WinUI ComboBox animation**:

• ComboBox lists and Auto-Suggest dropdowns (such as the File Explorer address bar) open like the WinUI ComboBox: the list starts at half its height and grows from where it opens  
• The list of a non-editable ComboBox opens with the selected item over the box, like in WinUI (**Open over the selected item**)  
• The File Explorer view slider grows from its middle  
• The date picker calendar opens like the WinUI CalendarDatePicker, sliding in from its box in 367 ms  
• All of them fade out in 83 ms when they close

### Compatibility with transparency mods

Each menu is checked when it opens, so no setting is needed. Menus with the
material of **Win32 UI Modernizer**, **Translucent Windows** or
**TranslucentFlyouts** keep it during the animation:

| Menu material | Animation |
|------|------|
| Opaque | Slide |
| Acrylic or blur (accent) | Slide, with the same material behind the menu |
| Mica / Mica Alt | Slide |
| Acrylic (SystemBackdrop) | Fade with a short shift: the system does not draw this material in a copy of the menu, so the menu itself fades in and moves a few pixels |

TranslucentFlyouts has its own menu animation; turn it off to use this one.

### Rounded corners

The animations use the Windows default corners. If a mod such as **Custom
Window Corner Radius** changes the corner radius, turn on **Use a custom corner
radius** and enter the same values. This radius only applies to the animated
copy, not to the menus themselves, and it applies to every program, so programs
excluded in the other mod show the Windows radius only once the animation ends.

### Windows settings

While the mod runs, it turns off the Windows menu animation for the current session,
so that only this animation plays. Your own choices in Performance Options are
kept: they are read when needed and restored when the mod is disabled.

When updating from 1.0.1, which saved "menu animation off" to your profile,
the first start turns menu animation back on in your profile once. If you had
turned it off yourself, turn it off again in Performance Options.

### Credits

This mod is based on the excellent work by **aubymori**:

Menu/Tooltip Slide Animation
https://windhawk.net/mods/menu-tooltip-slide-animation

The original mod restored the classic Windows 98/XP menu animation system.
This fork adapts the animation engine to replicate the **modern WinUI motion style**
used throughout Windows 11. The way it hooks into the menus (system settings,
TrackPopupMenu, the menu window and its animation state) still comes from the
original; the animation, the composition and the ComboBox support were rewritten.

Changes from the original mod:

• Replacing the classic animation with a WinUI-style vertical easing motion  
• Removing tooltip animation logic  
• Removing horizontal animation  
• Improving submenu direction detection  
• Implementing an accurate cubic-bezier solver for smooth motion

---

## Português (Brasil)

Este mod traz o movimento dos **aplicativos modernos com WinUI** para os **menus
de contexto e menus popup clássicos do Win32** no Windows 11 e, opcionalmente,
para as **listas de ComboBox**.

Em vez de aparecerem instantaneamente, os menus deslizam com a **curva de easing
de "Entrada Direta" do WinUI** e um fade-in curto, e fecham com o fade de 83 ms
do MenuFlyout do WinUI.

Cada menu e submenu determina **de forma independente** se deve animar para cima
ou para baixo com base em sua posição real na tela. Isso garante um comportamento
natural quando o menu precisa inverter sua direção próximo às bordas da tela.

### Recursos

• Deslizamento vertical no estilo WinUI com a curva de easing exata, cubic-bezier(0, 0, 0, 1)  
• Fade-out de 83 ms ao fechar o menu, como no MenuFlyout do WinUI  
• Sombra semelhante à do WinUI, que surge depois do deslizamento  
• Abertura opcional como CommandBarFlyout: os menus de contexto surgem no lugar com um fade, como no Explorador de Arquivos  
• Tempo de animação e fade configuráveis  
• Detecção independente de direção para menus e submenus  
• Compatível com menus de contexto, barras de menu e submenus aninhados  
• Segue a preferência de cantos do DWM, com um raio personalizado opcional para mods de cantos  
• Quadros no ritmo do relógio do compositor  
• Suporte automático a mods de transparência

### Listas de ComboBox (opcional)

Ativadas com **Ativar animação de ComboBox estilo WinUI**:

• As listas de ComboBox e de Auto-Suggest (como a da barra de endereço do Explorador de Arquivos) abrem como o ComboBox do WinUI: a lista começa com metade da altura e cresce a partir de onde abre  
• A lista de uma combobox não editável abre com o item selecionado sobre a caixa, como no WinUI (**Abrir sobre o item selecionado**)  
• O seletor de exibição do Explorador de Arquivos cresce a partir do meio  
• O calendário dos seletores de data abre como o CalendarDatePicker do WinUI, deslizando a partir da caixa em 367 ms  
• Todos somem com um fade de 83 ms ao fechar

### Compatibilidade com mods de transparência

Cada menu é verificado ao abrir, então nenhuma configuração é necessária. Menus
com o material do **Win32 UI Modernizer**, do **Translucent Windows** ou do
**TranslucentFlyouts** mantêm esse material durante a animação:

| Material do menu | Animação |
|------|------|
| Opaco | Deslizamento |
| Acrílico ou desfoque (accent) | Deslizamento, com o mesmo material atrás do menu |
| Mica / Mica Alt | Deslizamento |
| Acrylic (SystemBackdrop) | Fade com um pequeno deslocamento: o sistema não desenha esse material numa cópia do menu, então o próprio menu surge aos poucos e se move alguns pixels |

O TranslucentFlyouts tem animação própria de menus; desative-a para usar esta.

### Cantos arredondados

As animações usam os cantos padrão do Windows. Se um mod como o **Custom Window
Corner Radius** muda o arredondamento, ative **Usar raio personalizado** e use
os mesmos valores. Esse raio só vale para a cópia animada, não para os menus em
si, e vale para todos os programas, então os programas excluídos no outro mod só
mostram o raio do Windows quando a animação termina.

### Configurações do Windows

Enquanto o mod roda, ele desliga a animação de menus do Windows na sessão
atual, para que só esta animação apareça. As suas escolhas nas Opções de
desempenho são mantidas: elas são lidas quando necessário e restauradas quando o
mod é desativado.

Ao atualizar da 1.0.1, que gravava "animação de menus desligada" no seu perfil,
a primeira execução religa a animação de menus no seu perfil uma vez. Se você
mesmo a tinha desligado, desligue de novo nas Opções de desempenho.

### Créditos

Este mod é baseado no trabalho de **aubymori**:

Menu/Tooltip Slide Animation
https://windhawk.net/mods/menu-tooltip-slide-animation

O mod original restaurava as animações clássicas de menus do Windows 98/XP.
Esta versão adapta o mecanismo de animação para reproduzir o **estilo de
movimento moderno do WinUI presente no Windows 11**. A forma de se ligar aos
menus (configurações do sistema, TrackPopupMenu, a janela do menu e o estado da
animação dela) ainda vem do original; a animação, a composição e o suporte a
ComboBox foram reescritos.

Principais mudanças em relação ao mod original:

• Substituição da animação clássica por movimento vertical estilo WinUI  
• Remoção da animação de tooltips  
• Remoção da animação horizontal  
• Melhoria na detecção de direção de submenus  
• Implementação de um solver cubic-bezier preciso para animação suave

---

## Español

Este mod lleva el movimiento de las **aplicaciones modernas basadas en WinUI** a
los **menús de contexto y menús emergentes clásicos de Win32** en Windows 11 y,
opcionalmente, a las **listas de ComboBox**.

En lugar de aparecer instantáneamente, los menús se deslizan con la **curva de
easing de "Entrada Directa" de WinUI** y un breve fade-in, y se cierran con el
desvanecimiento de 83 ms del MenuFlyout de WinUI.

Cada menú y submenú determina **de forma independiente** si debe animarse hacia
arriba o hacia abajo según su posición real en la pantalla, manteniendo un
comportamiento natural cuando Windows invierte la dirección cerca de los bordes.

### Características

• Deslizamiento vertical al estilo WinUI con la curva de easing exacta, cubic-bezier(0, 0, 0, 1)  
• Desvanecimiento de 83 ms al cerrar el menú, como en el MenuFlyout de WinUI  
• Sombra similar a la de WinUI, que aparece después del deslizamiento  
• Apertura opcional al estilo CommandBarFlyout: los menús contextuales aparecen en su lugar con un fade, como en el Explorador de archivos  
• Tiempos de animación y desvanecimiento configurables  
• Detección independiente de dirección para menús y submenús  
• Compatible con menús de contexto, barras de menú y submenús anidados  
• Sigue la preferencia de esquinas del DWM, con un radio personalizado opcional para mods de esquinas  
• Fotogramas al ritmo del reloj del compositor  
• Soporte automático para mods de transparencia

### Listas de ComboBox (opcional)

Se activan con **Activar animación de ComboBox estilo WinUI**:

• Las listas de ComboBox y de Auto-Suggest (como la de la barra de direcciones del Explorador de archivos) se abren como el ComboBox de WinUI: la lista empieza con la mitad de su altura y crece desde donde se abre  
• La lista de un ComboBox no editable se abre con el elemento seleccionado sobre el cuadro, como en WinUI (**Abrir sobre el elemento seleccionado**)  
• El selector de vista del Explorador de archivos crece desde su centro  
• El calendario de los selectores de fecha se abre como el CalendarDatePicker de WinUI, deslizándose desde su cuadro en 367 ms  
• Todos desaparecen con un desvanecimiento de 83 ms al cerrarse

### Compatibilidad con mods de transparencia

Cada menú se comprueba al abrirse, así que no hace falta ninguna configuración.
Los menús con el material de **Win32 UI Modernizer**, **Translucent Windows** o
**TranslucentFlyouts** lo mantienen durante la animación:

| Material del menú | Animación |
|------|------|
| Opaco | Deslizamiento |
| Acrílico o desenfoque (accent) | Deslizamiento, con el mismo material detrás del menú |
| Mica / Mica Alt | Deslizamiento |
| Acrylic (SystemBackdrop) | Fade con un pequeño desplazamiento: el sistema no dibuja este material en una copia del menú, así que el propio menú aparece gradualmente y se mueve unos píxeles |

TranslucentFlyouts tiene su propia animación de menús; desactívala para usar esta.

### Esquinas redondeadas

Las animaciones usan las esquinas predeterminadas de Windows. Si un mod como
**Custom Window Corner Radius** cambia el redondeo, activa **Usar radio
personalizado** y usa los mismos valores. Ese radio solo se aplica a la copia
animada, no a los menús en sí, y se aplica a todos los programas, así que los
programas excluidos en el otro mod solo muestran el radio de Windows cuando
termina la animación.

### Configuración de Windows

Mientras el mod se ejecuta, desactiva la animación de menús de Windows en la
sesión actual, para que solo se vea esta animación. Tus propias opciones de
Opciones de rendimiento se conservan: se leen cuando hace falta y se restauran
cuando se desactiva el mod.

Al actualizar desde la 1.0.1, que guardaba "animación de menús desactivada" en
tu perfil, el primer inicio vuelve a activar la animación de menús en tu perfil
una vez. Si la habías desactivado tú, vuelve a desactivarla en Opciones de
rendimiento.

### Créditos

Este mod está basado en el trabajo de **aubymori**:

Menu/Tooltip Slide Animation
https://windhawk.net/mods/menu-tooltip-slide-animation

El mod original restauraba las animaciones clásicas de menús de Windows 98/XP.
Esta versión adapta el motor de animación para reproducir el **estilo de
movimiento moderno de WinUI utilizado en Windows 11**. La forma de engancharse
a los menús (configuración del sistema, TrackPopupMenu, la ventana del menú y el
estado de su animación) todavía viene del original; la animación, la composición
y el soporte de ComboBox se reescribieron.

Cambios principales respecto al mod original:

• Reemplazo de la animación clásica por movimiento vertical estilo WinUI  
• Eliminación de la animación de tooltips  
• Eliminación de la animación horizontal  
• Mejora en la detección de dirección de submenús  
• Implementación precisa de la curva cubic-bezier
*/
// ==/WindhawkModReadme==

#include <wingdi.h>
#include <windhawk_utils.h>
#include <commctrl.h>
#include <dwmapi.h>
#include <sddl.h>
#include <initguid.h>
#include <dcomp.h>
#include <d2d1_1.h>
#include <d2d1effects.h>
#include <wrl/client.h>
#include <cmath>
#include <cstring>
#include <exception>
#include <memory>
#include <new>
#include <thread>
#include <atomic>
#include <chrono>
#include <algorithm>
#include <cwchar>
#include <optional>
#include <utility>
#include <vector>

// Donos de handles: o WIL exige -fms-extensions, que o windhawk_utils.h do
// Windhawk 1.6 não compila.
template <typename T, auto Close>
class UniqueHandle
{
public:
    UniqueHandle() = default;
    explicit UniqueHandle(T handle) : m_handle(handle) {}
    UniqueHandle(UniqueHandle&& other) noexcept : m_handle(other.release()) {}
    UniqueHandle& operator=(UniqueHandle&& other) noexcept
    {
        if (this != &other)
            reset(other.release());
        return *this;
    }
    UniqueHandle(const UniqueHandle&) = delete;
    UniqueHandle& operator=(const UniqueHandle&) = delete;
    ~UniqueHandle() { reset(); }

    T get() const { return m_handle; }
    explicit operator bool() const { return m_handle != nullptr; }
    T release() { return std::exchange(m_handle, nullptr); }
    void reset(T handle = nullptr)
    {
        if (T old = std::exchange(m_handle, handle))
            Close(old);
    }
    T* put()
    {
        reset();
        return &m_handle;
    }

private:
    T m_handle = nullptr;
};

using UniqueHwnd = UniqueHandle<HWND, DestroyWindow>;
using UniqueHdc = UniqueHandle<HDC, DeleteDC>;
using UniqueHbitmap = UniqueHandle<HBITMAP, DeleteObject>;

template <typename F>
class ScopeExit
{
public:
    explicit ScopeExit(F f) : m_f(std::move(f)) {}
    ScopeExit(const ScopeExit&) = delete;
    ScopeExit& operator=(const ScopeExit&) = delete;
    ~ScopeExit() { m_f(); }

private:
    F m_f;
};

// ============================================================
//  Parâmetros do sistema
// ============================================================

static inline bool UIEffectsEnabled()
{
    BOOL v = FALSE;
    SystemParametersInfoW(SPI_GETUIEFFECTS, 0, &v, 0);
    return v != FALSE;
}

// O mod muda essas configurações só na sessão; as escolhas do usuário ficam no
// UserPreferencesMask do perfil dele. Bit = (SPI_GETxxx - 0x1000) / 2.
static constexpr DWORD kPrefMenuAnimation = 1u << ((SPI_GETMENUANIMATION - 0x1000) / 2);
static constexpr DWORD kPrefMenuFade = 1u << ((SPI_GETMENUFADE - 0x1000) / 2);
static constexpr DWORD kPrefSelectionFade = 1u << ((SPI_GETSELECTIONFADE - 0x1000) / 2);

static DWORD UserPreferenceBits()
{
    BYTE mask[64]{};
    DWORD size = sizeof(mask);
    if (RegGetValueW(HKEY_CURRENT_USER, L"Control Panel\\Desktop", L"UserPreferencesMask", RRF_RT_REG_BINARY,
                     nullptr, mask, &size) != ERROR_SUCCESS || size < sizeof(DWORD))
        return kPrefMenuAnimation | kPrefMenuFade | kPrefSelectionFade;  // Padrões do Windows.
    DWORD bits;
    memcpy(&bits, mask, sizeof(bits));
    return bits;
}

// O mod substitui tanto o deslizamento quanto o fade dos menus.
static inline bool MenuAnimationEnabled()
{
    return (UserPreferenceBits() & kPrefMenuAnimation) != 0;
}

using SystemParametersInfo_t = decltype(&SystemParametersInfoW);
SystemParametersInfo_t SystemParametersInfoW_orig;
SystemParametersInfo_t SystemParametersInfoA_orig;

#define USPF_ININIT     0x1   // Chamado em Wh_ModInit   (usa SPI real, sem hook)
#define USPF_INUNINIT   0x2   // Chamado em Wh_ModUninit (restaura as escolhas do usuário)

// atomic: lido em hooks chamados de threads arbitrarias, escrito em
// Wh_ModSettingsChanged (potencialmente outra thread).
static std::atomic<bool> g_bSuppressSelFade{false};

// Sem SPIF_UPDATEINIFILE: só a sessão muda, e um logoff desfaz o que sobrar
// de um unload interrompido.
static void UpdateSystemParameters(DWORD dwFlags)
{
    SystemParametersInfo_t pfnSPI = (dwFlags & (USPF_ININIT | USPF_INUNINIT))
        ? SystemParametersInfoW
        : SystemParametersInfoW_orig;
    if (!pfnSPI)
        return;

    const DWORD bits = UserPreferenceBits();
    const bool fSelFade = bits & kPrefSelectionFade;
    if (dwFlags & USPF_INUNINIT)
    {
        pfnSPI(SPI_SETMENUANIMATION, 0, (LPVOID)(UINT_PTR)(BOOL)((bits & kPrefMenuAnimation) != 0), 0);
        pfnSPI(SPI_SETMENUFADE, 0, (LPVOID)(UINT_PTR)(BOOL)((bits & kPrefMenuFade) != 0), 0);
        pfnSPI(SPI_SETSELECTIONFADE, 0, (LPVOID)(UINT_PTR)(BOOL)fSelFade, 0);
        return;
    }

    // A animação nativa sai e este mod anima no lugar dela.
    pfnSPI(SPI_SETMENUANIMATION, 0, (LPVOID)(UINT_PTR)(BOOL)FALSE, 0);
    pfnSPI(SPI_SETMENUFADE, 0, (LPVOID)(UINT_PTR)(BOOL)TRUE, 0);
    const bool fSelFadeNow = !g_bSuppressSelFade.load(std::memory_order_relaxed) && fSelFade;
    pfnSPI(SPI_SETSELECTIONFADE, 0, (LPVOID)(UINT_PTR)(BOOL)fSelFadeNow, 0);
}

// A 1.0.1 gravava "animação desligada" no perfil de cada usuário e a escolha em
// AnimateMenus, compartilhado pela máquina. Devolve a escolha uma vez por usuário;
// AnimateMenus fica para o uninit da 1.0.1 em processos que ainda a rodam.
static void MigrateSavedSystemParameters()
{
    wchar_t valueName[200] = L"Migrated101_";
    HANDLE token = nullptr;
    if (!OpenProcessToken(GetCurrentProcess(), TOKEN_QUERY, &token))
        return;
    alignas(TOKEN_USER) BYTE buffer[sizeof(TOKEN_USER) + SECURITY_MAX_SID_SIZE];
    DWORD size = 0;
    PWSTR sid = nullptr;
    const bool haveSid = GetTokenInformation(token, TokenUser, buffer, sizeof(buffer), &size) &&
                         ConvertSidToStringSidW(reinterpret_cast<TOKEN_USER*>(buffer)->User.Sid, &sid);
    CloseHandle(token);
    if (!haveSid)
        return;
    const bool fits = wcslen(valueName) + wcslen(sid) < ARRAYSIZE(valueName);
    if (fits)
        wcscat(valueName, sid);
    LocalFree(sid);
    if (!fits || Wh_GetIntValue(valueName, 0))
        return;
    if (Wh_GetIntValue(L"AnimateMenus", 0) && !MenuAnimationEnabled())
        SystemParametersInfoW(SPI_SETMENUANIMATION, 0, (LPVOID)(UINT_PTR)TRUE, SPIF_UPDATEINIFILE);
    Wh_SetIntValue(valueName, 1);
    // Valores sem uso; o SelectionFade das versões de desenvolvimento podia ser o do próprio mod.
    Wh_DeleteValue(L"FadeMenus");
    Wh_DeleteValue(L"SelectionFade");
    Wh_DeleteValue(L"UserMenuAnimation");
}

static bool HandleSPICall(SystemParametersInfo_t original, UINT uiAction, UINT uiParam, LPVOID pvParam,
                          UINT fWinIni, BOOL *pfResult)
{
    switch (uiAction)
    {
        case SPI_GETMENUANIMATION:
        case SPI_GETMENUFADE:
        case SPI_GETSELECTIONFADE:
        {
            // Os apps veem as escolhas do usuário, não os valores da sessão: as
            // Opções de desempenho gravam de volta o que leem.
            if (!pvParam) { *pfResult = FALSE; return true; }
            const DWORD bit = uiAction == SPI_GETMENUANIMATION ? kPrefMenuAnimation
                            : uiAction == SPI_GETMENUFADE      ? kPrefMenuFade
                                                               : kPrefSelectionFade;
            *(BOOL *)pvParam = UIEffectsEnabled() && (UserPreferenceBits() & bit);
            *pfResult = TRUE;
            return true;
        }
        case SPI_SETMENUANIMATION:
        case SPI_SETMENUFADE:
        case SPI_SETSELECTIONFADE:
            // A escolha vai para o perfil como o app pediu; depois a sessão
            // volta aos valores de que o mod precisa.
            *pfResult = original(uiAction, uiParam, pvParam, fWinIni);
            UpdateSystemParameters(0);
            return true;
        default:
            return false;
    }
}

BOOL WINAPI SystemParametersInfoW_hook(UINT uiAction, UINT uiParam, LPVOID pvParam, UINT fWinIni)
{
    BOOL fResult = FALSE;
    if (HandleSPICall(SystemParametersInfoW_orig, uiAction, uiParam, pvParam, fWinIni, &fResult))
        return fResult;
    return SystemParametersInfoW_orig(uiAction, uiParam, pvParam, fWinIni);
}

BOOL WINAPI SystemParametersInfoA_hook(UINT uiAction, UINT uiParam, LPVOID pvParam, UINT fWinIni)
{
    BOOL fResult = FALSE;
    if (HandleSPICall(SystemParametersInfoA_orig, uiAction, uiParam, pvParam, fWinIni, &fResult))
        return fResult;
    return SystemParametersInfoA_orig(uiAction, uiParam, pvParam, fWinIni);
}

// ============================================================
//  Easing WinUI — "Entrada Direta": cubic-bezier(0, 0, 0, 1)
// ============================================================
//
//  Curva exata do spec WinUI para objetos entrando na cena ("Direct Entry").
//  Referencia: https://learn.microsoft.com/windows/apps/design/signature-experiences/motion
//
//  Com P1=(0,0) e P2=(0,1), a componente X reduz-se a Bx(u) = u^3,
//  portanto u = cbrt(t) — solucao analitica exata, sem solver iterativo.
//  A componente Y resulta em By(u) = 3u^2 - 2u^3 (smoothstep sobre cbrt(t)).
//
//  Propriedades: velocidade inicial maxima, desaceleracao pura ate parar
//  suavemente. O menu entra rapido e desacelera ate a posicao final.
//  Nao ha risco de divisao por zero em u->0 (ao contrario do solver de Newton
//  que diverge quando a derivada X' se aproxima de zero).

static double WinUIEase(double t)
{
    if (t <= 0.0) return 0.0;
    if (t >= 1.0) return 1.0;
    double u = cbrt(t);
    return u * u * (3.0 - 2.0 * u);
}

// Fração da abertura usada pelo fade-in; escrita em Wh_ModSettingsChanged.
static std::atomic<double> g_dFadeWindow{0.33};

// Fade-in linear de opacidade durante a fração inicial da abertura (~83 ms no WinUI).
static BYTE MenuOpeningAlpha(double t)
{
    const double fadeWindow = g_dFadeWindow.load(std::memory_order_relaxed);
    if (fadeWindow <= 0.0 || t >= fadeWindow)
        return 255;
    return static_cast<BYTE>(255.0 * std::clamp(t / fadeWindow, 0.0, 1.0));
}

// Parâmetros de animação configuráveis (lidos em Wh_ModSettingsChanged).
// atomic: escritos em Wh_ModSettingsChanged, lidos a partir de hooks que
// rodam em threads/momentos arbitrarios.
static std::atomic<double> g_dAnimDuration{250.0};
// g_dFadeWindow declarado antes de MenuOpeningAlpha
static std::atomic<bool>   g_bCommandBarFlyoutOpening{false};
// g_bSuppressSelFade declarado antes de UpdateSystemParameters
static std::atomic<DWORD>  g_uComboAnimDuration{0};
static std::atomic<bool>   g_bComboEnabled{false};
static std::atomic<bool>   g_bComboOverSelection{true};

// ============================================================
//  Animação de menus
// ============================================================

#define MENUCLASS       MAKEINTATOM(0x8000)
#define WM_UAHINITMENU  0x0093
static constexpr UINT kMenuSelectItemMessage = 0x01E5;  // MN_SELECTITEM
#define MFISPOPUP       0x00000001
#define DCX_USESTYLE    0x00010000L

// Flags de direção da animação (somente vertical)
#define MNA_UP          0x4
#define MNA_DOWN        0x8

// Parâmetro do WM_UAHINITMENU
typedef struct tagUAHMENU {
    HMENU hmenu;
    HDC   hdc;
    DWORD dwFlags;
} UAHMENU, *PUAHMENU;

using Microsoft::WRL::ComPtr;

struct MenuAccentPolicy
{
    int state;
    int flags;
    DWORD tint;
    int animation;
};

struct WindowCompositionAttribute
{
    int attribute;
    void* data;
    SIZE_T size;
};

using SetCompositionAttribute_t = BOOL(WINAPI*)(HWND, WindowCompositionAttribute*);
using CreateSharedThumbnail_t = HRESULT(WINAPI*)(HWND, HWND, DWORD, DWM_THUMBNAIL_PROPERTIES*,
                                                void*, void**, HTHUMBNAIL*);
static SetCompositionAttribute_t g_setCompositionAttributeOrig;
static CreateSharedThumbnail_t g_createSharedThumbnail;
static constexpr int kAccentPolicyAttribute = 19;
// A accent fica só no DWM: GetWindowCompositionAttribute não a devolve.
// O hook guarda estado e flags em uma propriedade e o tint em outra.
static constexpr wchar_t kMenuAccentProp[] = L"Windhawk.WinUIContextMenuAnimation.Accent";
static constexpr wchar_t kMenuAccentTintProp[] = L"Windhawk.WinUIContextMenuAnimation.AccentTint";
static constexpr wchar_t kModernizerSurfaceProp[] = L"Win32UIModernizer.MenuSurfaceOwned";

// Material que o DWM desenha atrás do conteúdo do popup.
struct MenuMaterial
{
    MenuAccentPolicy accent{};
    DWORD backdropType = DWMSBT_AUTO;
    BOOL darkMode = FALSE;

    bool HasAccent() const { return accent.state > 0; }
    bool HasMica() const { return backdropType == DWMSBT_MAINWINDOW || backdropType == DWMSBT_TABBEDWINDOW; }
    // O acrílico do sistema aparece numa miniatura só como cor sólida.
    bool HasSystemAcrylic() const { return backdropType == DWMSBT_TRANSIENTWINDOW; }
};

static MenuMaterial ReadMenuMaterial(HWND hwnd)
{
    MenuMaterial material;
    const auto accent = reinterpret_cast<ULONG_PTR>(GetPropW(hwnd, kMenuAccentProp));
    if (accent)
    {
        material.accent.state = static_cast<int>(accent & 0xFF);
        material.accent.flags = static_cast<int>((accent >> 8) & 0xFFFF);
        material.accent.tint = static_cast<DWORD>(reinterpret_cast<ULONG_PTR>(GetPropW(hwnd, kMenuAccentTintProp)));
    }
    if (FAILED(DwmGetWindowAttribute(hwnd, DWMWA_SYSTEMBACKDROP_TYPE, &material.backdropType,
                                     sizeof(material.backdropType))))
        material.backdropType = DWMSBT_AUTO;
    if (FAILED(DwmGetWindowAttribute(hwnd, DWMWA_USE_IMMERSIVE_DARK_MODE, &material.darkMode,
                                     sizeof(material.darkMode))))
        material.darkMode = FALSE;
    return material;
}

struct MaterialPresentation
{
    HWND window = nullptr;
    HWND backdropWindow = nullptr;
    UniqueHwnd outlineWindow;
    HTHUMBNAIL backdropThumbnail = nullptr;
    HTHUMBNAIL menuThumbnail = nullptr;
    ComPtr<IDCompositionDesktopDevice> device;
    ComPtr<IDCompositionTarget> target;
    ComPtr<IDCompositionVisual2> viewport;
    ComPtr<IDCompositionVisual2> card;
    ComPtr<IDCompositionVisual> backdrop;
    ComPtr<IDCompositionVisual> menu;
    ComPtr<IDCompositionEffectGroup> fade;

    ~MaterialPresentation()
    {
        // A cópia sai inteira antes das miniaturas. Na ordem inversa, o DWM
        // pode compor um quadro só com o material, sem os itens do menu.
        if (window)
            DestroyWindow(window);
        if (menuThumbnail && FAILED(DwmUnregisterThumbnail(menuThumbnail)))
            Wh_Log(L"Falha ao remover a miniatura do menu");
        if (backdropThumbnail && FAILED(DwmUnregisterThumbnail(backdropThumbnail)))
            Wh_Log(L"Falha ao remover a miniatura do acrílico");
        if (backdropWindow)
            DestroyWindow(backdropWindow);
    }

    bool Present(float y, BYTE alpha)
    {
        // O recorte desliza, enquanto a amostra do fundo fica alinhada à tela.
        return SUCCEEDED(card->SetOffsetY(topMargin + y)) &&
               (!backdrop || SUCCEEDED(backdrop->SetOffsetY(-(topMargin + y)))) &&
               SUCCEEDED(fade->SetOpacity(alpha / 255.0f)) &&
               SUCCEEDED(device->Commit());
    }

    // A cópia parada aparece só entre top e bottom, opaca desde o primeiro quadro.
    bool PresentBand(float top, float bottom)
    {
        return SUCCEEDED(viewport->SetClip(D2D_RECT_F{0.0f, top, width, bottom})) &&
               SUCCEEDED(card->SetOffsetY(0.0f)) && (!backdrop || SUCCEEDED(backdrop->SetOffsetY(0.0f))) &&
               SUCCEEDED(fade->SetOpacity(1.0f)) && SUCCEEDED(device->Commit());
    }

    float width = 0.0f;
    // Espaço acima do popup na janela da cópia, por onde o Flyout chega.
    float topMargin = 0.0f;
};

struct MenuShadow
{
    HWND window = nullptr;
    HDC dc = nullptr;
    HBITMAP bitmap = nullptr;
    HGDIOBJ oldBitmap = nullptr;
    DWORD* pixels = nullptr;
    RECT menuBounds{};
    float scale = 1.0f;
    float radius = 0.0f;
    int padding = 0;
    BYTE opacity = 0;
    int offsetY = 0;
    DWM_WINDOW_CORNER_PREFERENCE cornerPreference = DWMWCP_DEFAULT;
    BOOL darkFrame = FALSE;

    ~MenuShadow()
    {
        if (window)
            DestroyWindow(window);
        if (oldBitmap)
            SelectObject(dc, oldBitmap);
        if (bitmap)
            DeleteObject(bitmap);
        if (dc)
            DeleteDC(dc);
    }

    void Render();
    // dy desloca a sombra junto com o cartão do Flyout.
    bool Present(HWND below, BYTE alpha, int dy = 0);
};

enum class MenuPresentation : BYTE
{
    Snapshot,     // Captura WM_PRINT opaca em um popup ULW, sem miniaturas do DWM.
    Material,     // Miniaturas do DWM, com a accent replicada atrás do conteúdo.
    LayeredFade,  // Fade do próprio popup nativo, sem cópia e sem deslize.
};

struct MNANIMATEINFO
{
    HWND      hwndAni;
    int       iDropDir;         // MNA_UP ou MNA_DOWN
    HDC       hdcWndAni;        // DC da janela do menu, base dos DCs de captura
    HBITMAP   hbmAni;
    HGDIOBJ   hOldBmp;
    HDC       hdcAni;           // Fonte off-screen capturada via WM_PRINT
    HWND      hwndVisual;       // Popup de composição, transparente à entrada
    void     *pMenuBits;        // Captura ARGB pré-multiplicada com o contorno
    HDC       hdcFrame;         // Destino 32-bit ARGB para UpdateLayeredWindow
    HBITMAP   hbmFrame;         // DIB section 32-bit associado a hdcFrame
    HGDIOBJ   hOldBmpFrame;     // Bitmap anterior em hdcFrame (para restauração)
    void     *pFrameBits;       // Ponteiro direto aos pixels de hbmFrame (pré-multiplicado)
    MaterialPresentation* material;  // Mantém o material e o menu em visuais recortáveis.
    MenuShadow* shadow;
    double    openingEndProgress;
    double    slideDistance;    // Zero no modo de abertura só com fade.
    bool      openingSettled;
    bool      snapshotDirty;
    bool      capturingSnapshot;
    bool      handingOff;       // Popup nativo visível sob a cópia, à espera do material.
    POINT     origin;           // Posição da superfície criada para a animação
    int       cxAni;            // Largura total do menu
    int       cyAni;            // Altura total do menu
    DWM_WINDOW_CORNER_PREFERENCE cornerPreference;
    float     cornerRadius;     // Raio efetivo em pixels físicos
    bool      fMouseMoved;
    POINT     ptInitialMousePos;
    // O modo escolhido na abertura define os recursos e a pintura até o fim.
    MenuPresentation presentation;
    // Lista de combobox e seletor de modo de exibição: a cópia fica parada e
    // uma faixa cresce a partir do ponto de abertura, em vez de deslizar.
    bool      split;
    // OffsetFromCenter da faixa, em pixels a partir do centro (negativo para cima).
    float     splitOffset;
    // Altura inicial da faixa em relação ao popup (ClosedLength / OpenedLength).
    float     splitClosedRatio;
    // Calendário do DateTimePicker: o cartão inteiro desliza, sem recorte,
    // como no Flyout do WinUI; a sombra o acompanha quando flyoutShadow.
    bool      flyout;
    bool      flyoutShadow;
};

// A faixa da SplitOpenThemeAnimation do ComboBox do WinUI (ThemeAnimations.cpp):
// ClosedLength centrado em OffsetFromCenter, crescendo até cobrir o popup.
// Perto da borda, a escala inicial cresce para a faixa não sair do popup.
static void SplitOpenBand(const MNANIMATEINFO& info, double eased, float* top, float* bottom)
{
    // Sem ClosedLength, o WinUI começa com metade da altura.
    const double closedRatio = info.splitClosedRatio > 0.0f ? info.splitClosedRatio : 0.5;
    const double length = info.cyAni;
    const double offset = std::clamp(static_cast<double>(info.splitOffset), -length / 2.0, length / 2.0);
    const double maxOffset = length * (1.0 - closedRatio) / 2.0;
    double initialScale = closedRatio;
    if (std::abs(offset) > maxOffset)
    {
        const double pixelsOff = length * closedRatio / 2.0 - (length / 2.0 - std::abs(offset));
        initialScale = pixelsOff / length * 2.0 + closedRatio;
    }
    const double finalScale = (0.5 + std::abs(offset) / length) * 2.0;
    const double half = (initialScale + (finalScale - initialScale) * eased) * length / 2.0;
    const double center = length / 2.0 + offset;
    *top = static_cast<float>(std::max(center - half, 0.0));
    *bottom = static_cast<float>(std::min(center + half, length));
}

static bool PresentFlyoutFrame(MNANIMATEINFO& info, double t);

// Mostra a cópia inteira, parada e opaca.
static bool PresentOpenedCopy(MNANIMATEINFO& info)
{
    if (info.flyout)
        return PresentFlyoutFrame(info, 1.0);
    return info.split ? info.material->PresentBand(0.0f, static_cast<float>(info.cyAni))
                      : info.material->Present(0.0f, 255);
}

thread_local bool           g_fMenuAnimating = false;
thread_local ULONG          g_uMenuDepth     = 0;

struct MenuInvocation
{
    HMENU root;
    POINT anchor;
    // Origem do pedido: no modo CommandBarFlyout, só menus de contexto fazem o fade.
    bool excludesRect;
    POINT messagePos;
    POINT cursorPos;
    LONG messageTime;
};

thread_local MenuInvocation g_menuInvocation{};
// Maior que zero enquanto a thread gera ou trata um WM_CONTEXTMENU.
thread_local ULONG g_contextMenuSource = 0;

thread_local HHOOK          g_hMouseHook    = NULL;
thread_local HHOOK          g_hKeyboardHook = NULL;

thread_local MNANIMATEINFO  g_mnAnimInfo    = {};

static SRWLOCK g_menuSubclassLock = SRWLOCK_INIT;
static std::atomic<bool> g_unloading{false};
static UINT g_cleanupMenuMessage;
// Postada ao popup a cada quadro do fade layered: a UI ajusta alfa e posição juntos.
static UINT g_layeredFadeTickMessage;
// Postada ao popup do shell no fim do show, para escolher a apresentação.
static UINT g_popupStartMessage;

static bool IsComboPopup(HWND hwnd);
static bool IsShellPopup(HWND hwnd);

// Cor de borda que um mod pediu ao DWM para a lista; o DWM não a devolve na leitura.
static constexpr wchar_t kComboBorderColorProp[] = L"Windhawk.WinUIContextMenuAnimation.BorderColor";

// A cor registrada em BGRA opaco, ou zero sem uma cor própria.
static DWORD ReadDwmBorderColor(HWND hwnd)
{
    const auto stored = reinterpret_cast<ULONG_PTR>(GetPropW(hwnd, kComboBorderColorProp));
    if (!stored)
        return 0;
    const COLORREF color = static_cast<COLORREF>(stored & 0xFFFFFF);
    return 0xFF000000u | (GetRValue(color) << 16) | (GetGValue(color) << 8) | GetBValue(color);
}

using DwmSetWindowAttribute_t = decltype(&DwmSetWindowAttribute);
static DwmSetWindowAttribute_t DwmSetWindowAttribute_orig;

static HRESULT WINAPI DwmSetWindowAttribute_hook(HWND hwnd, DWORD attribute, LPCVOID value, DWORD size)
{
    const HRESULT hr = DwmSetWindowAttribute_orig(hwnd, attribute, value, size);
    if (SUCCEEDED(hr) && attribute == DWMWA_BORDER_COLOR && value && size == sizeof(COLORREF) &&
        !g_unloading.load(std::memory_order_relaxed) && (IsComboPopup(hwnd) || IsShellPopup(hwnd)))
    {
        DWORD pid = 0;
        GetWindowThreadProcessId(hwnd, &pid);
        if (pid != GetCurrentProcessId())
            return hr;
        // O bit acima da cor marca a prop, já que o preto também é uma cor válida.
        const COLORREF color = *static_cast<const COLORREF*>(value);
        if (color == DWMWA_COLOR_DEFAULT || color == DWMWA_COLOR_NONE)
            RemovePropW(hwnd, kComboBorderColorProp);
        else
            SetPropW(hwnd, kComboBorderColorProp,
                     reinterpret_cast<HANDLE>(static_cast<ULONG_PTR>((color & 0xFFFFFF) | 0x1000000)));
    }
    return hr;
}

// Lista de combobox sendo aberta com a accent desligada, à espera do mod que a reaplica.
thread_local HWND g_accentWatch = nullptr;
thread_local bool g_accentReapplied = false;

static BOOL WINAPI SetCompositionAttribute_hook(HWND hwnd, WindowCompositionAttribute* data)
{
    const BOOL ok = g_setCompositionAttributeOrig(hwnd, data);
    // O Modernizer aplica a mesma accent aos menus, às listas das comboboxes e
    // aos popups do shell com o tema dos menus.
    if (ok && data && data->attribute == kAccentPolicyAttribute &&
        data->size >= sizeof(MenuAccentPolicy) && data->data &&
        !g_unloading.load(std::memory_order_relaxed) &&
        (GetClassLongW(hwnd, GCW_ATOM) == 0x8000 || IsComboPopup(hwnd) || IsShellPopup(hwnd)))
    {
        DWORD pid = 0;
        GetWindowThreadProcessId(hwnd, &pid);
        if (pid != GetCurrentProcessId())
            return ok;
        // Qualquer mod pode aplicar a accent; a animação replica a que valer por último.
        const auto& policy = *static_cast<const MenuAccentPolicy*>(data->data);
        if (policy.state > 0 && policy.state <= 0xFF)
        {
            const ULONG_PTR packed = static_cast<ULONG_PTR>(policy.state) |
                                     (static_cast<ULONG_PTR>(policy.flags & 0xFFFF) << 8);
            SetPropW(hwnd, kMenuAccentProp, reinterpret_cast<HANDLE>(packed));
            SetPropW(hwnd, kMenuAccentTintProp, reinterpret_cast<HANDLE>(static_cast<ULONG_PTR>(policy.tint)));
        }
        else
        {
            RemovePropW(hwnd, kMenuAccentProp);
            RemovePropW(hwnd, kMenuAccentTintProp);
        }
        if (hwnd == g_accentWatch)
            g_accentReapplied = true;
    }
    return ok;
}

// ---- Estado do thread de animação ----
//
// A thread de animação espera o compositor. A UI thread continua responsável
// por pintar e recebe o progresso pelo ponteiro para seu próprio estado TLS.

using WaitForCompositorClock_t = DWORD(WINAPI*)(UINT, const HANDLE*, DWORD);
static WaitForCompositorClock_t g_waitForCompositorClock;
thread_local std::atomic<float> g_animProgress{0.0f};
// Troca para o popup nativo: 0 = ainda não começou, 1 = popup visível sob a
// cópia, 2 = a cópia já saiu e os recursos podem ser liberados.
enum : int { kHandoffPending, kHandoffStarted, kHandoffReady };
thread_local std::atomic<int> g_handoffState{kHandoffPending};
// Quadros do compositor entre revelar o popup e remover a cópia. Sem espera,
// o popup aparece com o material de fallback; com dois, a miniatura congelada
// já começa a mostrar a camada do material (medido a 144 Hz).
static constexpr int kHandoffFrames = 1;
thread_local HANDLE g_animStopEvent = nullptr;

// Ponteiro, não objeto-valor: Wh_ModUninit NÃO é chamado quando o processo
// hospedeiro termina (só no unload do mod) — um std::thread por valor ainda
// joinable() nesse momento teria seu destrutor chamado pela CRT na saída da
// thread/processo, e ~thread() em estado joinable() chama std::terminate(),
// abortando o processo inteiro. Um ponteiro tem destrutor trivial; na saída
// abrupta ele é apenas vazado (o SO já encerrou a thread de qualquer forma).
thread_local std::thread*       g_animThread = nullptr;

// Declarações antecipadas
static void MNAnimateCancel();
static void MNAnimateExit(bool fNaturalEnd);
static bool ApplyULWFrame(const MNANIMATEINFO& info, int y, int yOff, int cyFull, double frac, BYTE alpha);

static constexpr wchar_t kMenuPreparationProp[] = L"Windhawk.WinUIContextMenuAnimation.Prepared";
enum : ULONG_PTR { kMenuCloaked = 1, kMenuLayered = 2, kMenuRestoreRTL = 4 };

static void PrepareMenuWindow(HWND hwnd)
{
    if (GetPropW(hwnd, kMenuPreparationProp))
        return;

    DWORD alreadyCloaked = 0;
    if (FAILED(DwmGetWindowAttribute(hwnd, DWMWA_CLOAKED, &alreadyCloaked, sizeof(alreadyCloaked))) ||
        alreadyCloaked || !SetPropW(hwnd, kMenuPreparationProp, reinterpret_cast<HANDLE>(kMenuCloaked)))
        return;

    // Alguns mods aplicam o material só no primeiro WM_NCPAINT, depois deste
    // ponto. O popup fica oculto até WM_WINDOWPOSCHANGED escolher a apresentação.
    // Mostrado antes do cloak, ele levaria o material para a miniatura.
    const BOOL cloak = TRUE;
    if (FAILED(DwmSetWindowAttribute(hwnd, DWMWA_CLOAK, &cloak, sizeof(cloak))))
        RemovePropW(hwnd, kMenuPreparationProp);
}

// Troca o cloak por um popup layered transparente, que o fade revela com o material nativo.
static bool PrepareLayeredFade(HWND hwnd)
{
    ULONG_PTR preparation = reinterpret_cast<ULONG_PTR>(GetPropW(hwnd, kMenuPreparationProp));
    const DWORD style = GetWindowLongW(hwnd, GWL_EXSTYLE);
    if (!(preparation & kMenuCloaked) || (style & WS_EX_LAYERED))
        return false;

    preparation |= kMenuLayered | ((style & WS_EX_LAYOUTRTL) ? kMenuRestoreRTL : 0);
    if (!SetPropW(hwnd, kMenuPreparationProp, reinterpret_cast<HANDLE>(preparation)))
        return false;
    SetWindowLongW(hwnd, GWL_EXSTYLE, (style & ~WS_EX_LAYOUTRTL) | WS_EX_LAYERED);
    if (!SetLayeredWindowAttributes(hwnd, 0, 0, LWA_ALPHA))
        return false;

    const BOOL cloak = FALSE;
    if (FAILED(DwmSetWindowAttribute(hwnd, DWMWA_CLOAK, &cloak, sizeof(cloak))))
        return false;
    SetPropW(hwnd, kMenuPreparationProp, reinterpret_cast<HANDLE>(preparation & ~kMenuCloaked));
    RedrawWindow(hwnd, nullptr, nullptr, RDW_ERASE | RDW_INVALIDATE | RDW_FRAME);
    return true;
}

// Devolve true quando o popup nativo deixa de estar oculto pelo cloak.
static bool RestoreMenuWindow(HWND hwnd, bool destroying = false)
{
    const auto preparation = reinterpret_cast<ULONG_PTR>(RemovePropW(hwnd, kMenuPreparationProp));
    if (!preparation)
        return false;

    if (preparation & kMenuLayered)
    {
        SetLayeredWindowAttributes(hwnd, 0, 255, LWA_ALPHA);
        DWORD style = GetWindowLongW(hwnd, GWL_EXSTYLE) & ~WS_EX_LAYERED;
        if (preparation & kMenuRestoreRTL)
            style |= WS_EX_LAYOUTRTL;
        SetWindowLongW(hwnd, GWL_EXSTYLE, style);
        // Sem WS_EX_LAYERED, a janela precisa de uma nova superfície pintada.
        if (!destroying)
            RedrawWindow(hwnd, nullptr, nullptr, RDW_ERASE | RDW_INVALIDATE | RDW_UPDATENOW | RDW_FRAME);
    }

    // O popup oculto continuou pintando normalmente. Repintar aqui apagaria os
    // itens antes de desenhá-los, e o DWM poderia mostrar o fundo vazio.
    if (!(preparation & kMenuCloaked))
        return false;
    const BOOL cloak = FALSE;
    const HRESULT hr = DwmSetWindowAttribute(hwnd, DWMWA_CLOAK, &cloak, sizeof(cloak));
    if (FAILED(hr))
        Wh_Log(L"Falha ao reexibir o menu nativo (0x%08lX)", hr);
    return SUCCEEDED(hr);
}

static void StopMenuAnimationClock()
{
    if (g_animStopEvent)
        SetEvent(g_animStopEvent);
    if (g_animThread)
    {
        g_animThread->join();
        delete g_animThread;
        g_animThread = nullptr;
    }
    if (g_animStopEvent)
    {
        CloseHandle(g_animStopEvent);
        g_animStopEvent = nullptr;
    }
}

// ---- Hooks de janelas do Windows (mouse / teclado) ----

LRESULT WINAPI MouseProc(int nCode, WPARAM wParam, LPARAM lParam)
{
    if (nCode >= 0 && g_fMenuAnimating && g_mnAnimInfo.hwndAni)
    {
        POINT pt = reinterpret_cast<MOUSEHOOKSTRUCT *>(lParam)->pt;

        // Se o mouse não se moveu desde que o menu abriu, não cancela a animação.
        // Isso cobre o caso em que o usuário abriu o menu pelo teclado.
        if (!g_mnAnimInfo.fMouseMoved
            && pt.x == g_mnAnimInfo.ptInitialMousePos.x
            && pt.y == g_mnAnimInfo.ptInitialMousePos.y)
        {
            goto done;
        }

        g_mnAnimInfo.fMouseMoved = true;
        if (wParam != WM_LBUTTONDOWN && wParam != WM_RBUTTONDOWN)
            goto done;

        // Obtém o rect atual da janela em animação para teste de interseção
        RECT rcMenu{};
        if (!GetWindowRect(g_mnAnimInfo.hwndAni, &rcMenu))
            goto done;

        bool fInsideMenu = (pt.x > rcMenu.left && pt.x < rcMenu.right
                         && pt.y > rcMenu.top  && pt.y < rcMenu.bottom);

        if (fInsideMenu)
            MNAnimateCancel();
    }

done:
    return CallNextHookEx(g_hMouseHook, nCode, wParam, lParam);
}

LRESULT WINAPI KeyboardProc(int nCode, WPARAM wParam, LPARAM lParam)
{
    // O Shift pode fazer parte da abertura do menu clássico. Só teclas
    // pressionadas para interagir com o menu interrompem a animação.
    const bool isShift = wParam == VK_SHIFT || wParam == VK_LSHIFT || wParam == VK_RSHIFT;
    if (nCode == HC_ACTION && g_fMenuAnimating && !isShift && !(HIWORD(lParam) & KF_UP))
        MNAnimateCancel();

    return CallNextHookEx(g_hKeyboardHook, nCode, wParam, lParam);
}

static void RegisterWindowsHooks()
{
    g_hMouseHook = SetWindowsHookExW(WH_MOUSE, MouseProc, NULL, GetCurrentThreadId());

    // Hook de teclado apenas necessário para popups de primeiro nível;
    // submenus são encerrados via WM_WINDOWPOSCHANGED do menu seguinte.
    if (g_uMenuDepth == 1)
        g_hKeyboardHook = SetWindowsHookExW(WH_KEYBOARD, KeyboardProc, NULL, GetCurrentThreadId());
}

static void UnregisterWindowsHooks()
{
    if (g_hMouseHook)    { UnhookWindowsHookEx(g_hMouseHook);    g_hMouseHook    = NULL; }
    if (g_hKeyboardHook) { UnhookWindowsHookEx(g_hKeyboardHook); g_hKeyboardHook = NULL; }
}

// ---- Gerenciamento de recursos GDI ----

static void ResetMNAnimateInfo(bool destroying = false)
{
    StopMenuAnimationClock();
    g_animProgress.store(0.0f, std::memory_order_relaxed);
    g_handoffState.store(kHandoffPending, std::memory_order_relaxed);

    HWND hwndReset = g_mnAnimInfo.hwndAni;
    HWND hwndVisual = g_mnAnimInfo.hwndVisual;
    std::unique_ptr<MaterialPresentation> material(g_mnAnimInfo.material);
    std::unique_ptr<MenuShadow> shadow(g_mnAnimInfo.shadow);
    // Um fade layered interrompido devolve o popup à posição original, desde
    // que o deslocamento ainda seja o do fade e não do próprio menu.
    POINT moveBack{};
    bool restorePosition = false;
    if (hwndReset && !destroying && g_mnAnimInfo.presentation == MenuPresentation::LayeredFade &&
        g_mnAnimInfo.slideDistance > 0.0)
    {
        RECT bounds{};
        const int travel = static_cast<int>(std::ceil(g_mnAnimInfo.slideDistance));
        restorePosition = GetWindowRect(hwndReset, &bounds) && bounds.left == g_mnAnimInfo.origin.x &&
                          bounds.top != g_mnAnimInfo.origin.y && std::abs(bounds.top - g_mnAnimInfo.origin.y) <= travel;
        moveBack = g_mnAnimInfo.origin;
    }

    if (g_mnAnimInfo.hOldBmp)
        SelectObject(g_mnAnimInfo.hdcAni, g_mnAnimInfo.hOldBmp);

    if (g_mnAnimInfo.hOldBmpFrame)
        SelectObject(g_mnAnimInfo.hdcFrame, g_mnAnimInfo.hOldBmpFrame);

    if (g_mnAnimInfo.hdcWndAni)
        ReleaseDC(g_mnAnimInfo.hwndAni, g_mnAnimInfo.hdcWndAni);

    if (g_mnAnimInfo.hbmAni)
        DeleteObject(g_mnAnimInfo.hbmAni);

    if (g_mnAnimInfo.hdcAni)
        DeleteDC(g_mnAnimInfo.hdcAni);

    if (g_mnAnimInfo.hbmFrame)
        DeleteObject(g_mnAnimInfo.hbmFrame);   // pFrameBits inválido após este ponto

    if (g_mnAnimInfo.hdcFrame)
        DeleteDC(g_mnAnimInfo.hdcFrame);

    ZeroMemory(&g_mnAnimInfo, sizeof(g_mnAnimInfo));
    UnregisterWindowsHooks();
    g_fMenuAnimating = false;

    if (restorePosition)
        SetWindowPos(hwndReset, nullptr, moveBack.x, moveBack.y, 0, 0,
                     SWP_NOSIZE | SWP_NOZORDER | SWP_NOOWNERZORDER | SWP_NOACTIVATE);
    const bool revealed = hwndReset && RestoreMenuWindow(hwndReset, destroying);
    // A cópia cobre o primeiro quadro composto do popup nativo, que ainda pode
    // vir sem a sombra do DWM. Só depois a cópia e a sombra própria saem.
    if (revealed && !destroying && (hwndVisual || material || shadow))
        DwmFlush();
    shadow.reset();
    if (hwndVisual)
        DestroyWindow(hwndVisual);
}

// fNaturalEnd=true: thread encerrou no tempo — ultimo frame ja foi composto
// em WM_PAINT; apenas liberamos recursos.
// fNaturalEnd=false: cancelamento explicito — exibimos o menu completo
// instantaneamente antes de liberar recursos.
static void MNAnimateExit(bool fNaturalEnd)
{
    StopMenuAnimationClock();

    // O fade layered termina ao restaurar o popup nativo com alfa total.
    if (!fNaturalEnd)
    {
        if (g_mnAnimInfo.material)
            PresentOpenedCopy(g_mnAnimInfo);
        else if (g_mnAnimInfo.hwndVisual)
            ApplyULWFrame(g_mnAnimInfo, 0, 0, g_mnAnimInfo.cyAni, 0.0, 255);
    }

    ResetMNAnimateInfo();
}

// ---- Detecção de taxa de atualização do monitor ----

struct MonitorRateEntry { HMONITOR hMon; UINT rate; };

// O cache é global (não thread_local) para beneficiar todas as threads que
// abrem menus — diferente de g_animThread/g_mnAnimInfo, aqui múltiplas
// threads podem ler/escrever concorrentemente, por isso precisa de lock.
// SRWLOCK é leve (sem alocação, nativo do Win32) e adequado: leituras
// (cache hit, caminho comum) usam lock compartilhado; só a inserção em
// cache miss precisa do lock exclusivo.
static SRWLOCK           g_rateCacheLock  = SRWLOCK_INIT;
static MonitorRateEntry  g_rateCache[8]   = {};
static int               g_rateCacheCount = 0;

static UINT DetectRefreshRate(HWND hwnd)
{
    HMONITOR hMon = MonitorFromWindow(hwnd, MONITOR_DEFAULTTONEAREST);

    // Procura no cache (tipicamente 1-2 monitores — loop de custo zero).
    AcquireSRWLockShared(&g_rateCacheLock);
    for (int i = 0; i < g_rateCacheCount; i++)
    {
        if (g_rateCache[i].hMon == hMon)
        {
            UINT cached = g_rateCache[i].rate;
            ReleaseSRWLockShared(&g_rateCacheLock);
            return cached;
        }
    }
    ReleaseSRWLockShared(&g_rateCacheLock);

    // Cache miss: consulta o sistema (syscall), fora do lock.
    UINT rate = 60;
    MONITORINFOEXW mi = {};
    mi.cbSize = sizeof(mi);
    DEVMODEW dm = {};
    dm.dmSize = sizeof(dm);
    if (GetMonitorInfoW(hMon, (LPMONITORINFO)&mi)
        && EnumDisplaySettingsW(mi.szDevice, ENUM_CURRENT_SETTINGS, &dm)
        && dm.dmDisplayFrequency > 1)
    {
        rate = dm.dmDisplayFrequency;
    }

    // Guarda no cache (array fixo, sem alocacao). Duas threads podem colidir
    // num cache-miss simultaneo para o mesmo monitor — na pior hipotese
    // gravam a mesma taxa duas vezes; inofensivo.
    AcquireSRWLockExclusive(&g_rateCacheLock);
    if (g_rateCacheCount < 8)
        g_rateCache[g_rateCacheCount++] = { hMon, rate };
    ReleaseSRWLockExclusive(&g_rateCacheLock);

    return rate;
}

// ---- Thread de animação ----
//
// O relógio dita a cadência, mas o tempo monotônico determina o progresso.
// O evento de parada acorda tanto a espera do compositor quanto o fallback.

static void AnimThreadFunc(
    HWND   hwnd,
    double durationMs,
    std::chrono::steady_clock::time_point startTime,
    std::atomic<float>* pProgress,
    std::atomic<int>* pHandoff,
    MaterialPresentation* material,
    HANDLE stopEvent,
    bool   layeredFade)
{
    using namespace std::chrono;
    auto waitForClock = g_waitForCompositorClock;
    double fallbackFrameMs = 0.0;
    int handoffFrames = 0;
    // Com miniaturas, invalidar o popup repintaria os itens a cada quadro, e a
    // miniatura viva mostraria as etapas da pintura. A janela da cópia recebe os quadros.
    const HWND tickWindow = material ? material->window : hwnd;

    while (WaitForSingleObject(stopEvent, 0) == WAIT_TIMEOUT)
    {
        const double elapsed = duration<double, std::milli>(
            steady_clock::now() - startTime).count();
        const double progress = std::min(elapsed / durationMs, 1.0);
        pProgress->store(static_cast<float>(progress), std::memory_order_release);
        // O fade layered muda alfa e posição do popup, sem repintar os itens.
        // A mensagem é postada: SetWindowPos daqui enviaria mensagens síncronas
        // à UI thread, que pode estar esperando esta thread terminar.
        if (layeredFade)
        {
            if (!PostMessageW(hwnd, g_layeredFadeTickMessage, 0, 0) || progress >= 1.0)
                return;
        }
        else if (progress < 1.0)
        {
            if (!InvalidateRect(tickWindow, nullptr, FALSE))
                return;
        }
        else
        {
            // A UI revela o popup nativo sob a cópia. Os quadros seguintes
            // passam sem repintura, até o DWM exibir o material do popup.
            const int handoff = pHandoff->load(std::memory_order_acquire);
            if (handoff == kHandoffPending && !InvalidateRect(tickWindow, nullptr, FALSE))
                return;
            if (handoff != kHandoffPending && ++handoffFrames >= kHandoffFrames)
            {
                // Some com a cópia no quadro em que o material do popup aparece,
                // sem esperar a UI thread. Nesta fase só esta thread usa o device.
                if (material && SUCCEEDED(material->fade->SetOpacity(0.0f)))
                    material->device->Commit();
                pHandoff->store(kHandoffReady, std::memory_order_release);
                InvalidateRect(tickWindow, nullptr, FALSE);
                return;
            }
        }

        const double remainingMs = progress >= 1.0 ? 50.0 : durationMs - elapsed;
        if (waitForClock)
        {
            const DWORD timeout = static_cast<DWORD>(std::clamp(std::ceil(remainingMs), 1.0, 50.0));
            const DWORD status = waitForClock(1, &stopEvent, timeout);
            if (status == WAIT_OBJECT_0)
                return;
            // O sinal do compositor vem depois do único evento passado à API.
            if (status == WAIT_OBJECT_0 + 1)
                continue;
            // Oclusão, monitor desligado ou falha podem retornar imediatamente.
            // Usa o fallback interrompível para evitar um loop ocupado.
            waitForClock = nullptr;
            if (status == WAIT_TIMEOUT)
                continue;  // Recalcula o tempo antes de entrar no fallback.
        }

        if (!fallbackFrameMs)
            fallbackFrameMs = 1000.0 / DetectRefreshRate(hwnd);
        const DWORD timeout = static_cast<DWORD>(std::ceil(std::min(remainingMs, fallbackFrameMs)));
        if (WaitForSingleObject(stopEvent, timeout) != WAIT_TIMEOUT)
            return;
    }
}

// ---- Cancelamento da animação ----

static void MNAnimateCancel()
{
    if (g_fMenuAnimating)
        MNAnimateExit(false);
}

// ============================================================
//  Helpers de composicao ULW
// ============================================================

static HBITMAP CreateMenuDib(HDC hdc, int width, int height, void** bits)
{
    BITMAPINFO bmi{};
    bmi.bmiHeader.biSize = sizeof(bmi.bmiHeader);
    bmi.bmiHeader.biWidth = width;
    bmi.bmiHeader.biHeight = -height;
    bmi.bmiHeader.biPlanes = 1;
    bmi.bmiHeader.biBitCount = 32;
    bmi.bmiHeader.biCompression = BI_RGB;
    return CreateDIBSection(hdc, &bmi, DIB_RGB_COLORS, bits, nullptr, 0);
}

static float MenuEdgeDistance(float x, float y, float radius)
{
    const float dx = radius - x;
    const float dy = radius - y;
    if (dx <= 0.0f || dy <= 0.0f)
        return std::max(dx, dy) - radius;
    return std::sqrt(dx * dx + dy * dy) - radius;
}

static void AddMenuOutline(DWORD* pixels, int width, int height, float radius, float thickness,
                           bool useSystemBorderColors = true)
{
    struct EdgeColor { DWORD captured; DWORD composed; };
    const auto neutralLevel = [](DWORD rgb) {
        const int r = (rgb >> 16) & 0xFF;
        const int g = (rgb >> 8) & 0xFF;
        const int b = rgb & 0xFF;
        return std::max({r, g, b}) - std::min({r, g, b}) <= 3 ? (r + g + b + 1) / 3 : -1;
    };
    const auto sampleEdge = [&](int x, int y, int innerX, int innerY) {
        const DWORD captured = pixels[static_cast<size_t>(y) * width + x] & 0x00FFFFFFu;
        const DWORD background = pixels[static_cast<size_t>(innerY) * width + innerX] & 0x00FFFFFFu;
        EdgeColor result{captured, captured};
        const int edgeLevel = neutralLevel(captured);
        const int fillLevel = neutralLevel(background);
        if (useSystemBorderColors && edgeLevel >= 0 && fillLevel >= 0)
        {
            // A captura pode trazer um cinza de contraste maior do que o que
            // o DWM compõe. Usa as cores medidas só perto dos fundos padrão.
            if (fillLevel >= 0x20 && fillLevel <= 0x40 && edgeLevel - fillLevel > 32)
                result.composed = 0x3E3E3Eu;
            else if (fillLevel >= 0xE8 && fillLevel - edgeLevel > 32)
                result.composed = 0xE5E5E5u;
        }
        return result;
    };
    const int centerX = width / 2;
    const int centerY = height / 2;
    const int insetX = std::min(2, centerX);
    const int insetY = std::min(2, centerY);
    const EdgeColor top = sampleEdge(centerX, 0, centerX, insetY);
    const EdgeColor bottom = sampleEdge(centerX, height - 1, centerX, height - 1 - insetY);
    const EdgeColor left = sampleEdge(0, centerY, insetX, centerY);
    const EdgeColor right = sampleEdge(width - 1, centerY, width - 1 - insetX, centerY);
    const int band = static_cast<int>(std::ceil(std::max(radius, thickness)));

    // Mantém as cores capturadas nas retas e usa a cor da borda para
    // continuar o traço nas curvas criadas pelo recorte.
    for (int y = 0; y < height; ++y)
    {
        const int edgeY = std::min(y, height - 1 - y);
        DWORD* row = pixels + static_cast<size_t>(y) * width;
        for (int x = 0; x < width; ++x)
        {
            const int edgeX = std::min(x, width - 1 - x);
            if (edgeX >= band && edgeY >= band)
                continue;
            const DWORD sourceColor = row[x] & 0x00FFFFFFu;
            const EdgeColor& edge = edgeY <= edgeX ? (y < centerY ? top : bottom) :
                                                   (x < centerX ? left : right);
            DWORD strokeColor = sourceColor;
            if ((edgeX < radius && edgeY < radius) || sourceColor == edge.captured)
                strokeColor = edge.composed;

            const float distance = MenuEdgeDistance(edgeX + 0.5f, edgeY + 0.5f, radius);
            const float coverage = std::clamp(0.5f - distance, 0.0f, 1.0f);
            const float interior = std::clamp(0.5f - distance - thickness, 0.0f, 1.0f);
            const float outline = coverage - interior;

            DWORD pixel = static_cast<DWORD>(coverage * 255.0f + 0.5f) << 24;
            for (int shift = 0; shift < 24; shift += 8)
            {
                const int border = (strokeColor >> shift) & 255;
                const int source = (sourceColor >> shift) & 255;
                pixel |= static_cast<DWORD>(source * interior + border * outline + 0.5f) << shift;
            }
            row[x] = pixel;
        }
    }
}

static float MenuDpiScale(HWND hwnd)
{
    const UINT dpi = GetDpiForWindow(hwnd);
    return dpi ? dpi / 96.0f : 1.0f;
}

static DWM_WINDOW_CORNER_PREFERENCE MenuCornerPreference(HWND hwnd)
{
    DWM_WINDOW_CORNER_PREFERENCE preference{};
    if (SUCCEEDED(DwmGetWindowAttribute(hwnd, DWMWA_WINDOW_CORNER_PREFERENCE,
                                        &preference, sizeof(preference))) &&
        preference != DWMWCP_DEFAULT)
        return preference;

    // A política padrão do DWM para os popups nativos de menu usa o raio pequeno.
    return DWMWCP_ROUNDSMALL;
}

static std::atomic<bool> g_bCustomCornerRadius{false};
static std::atomic<int>  g_iSmallCornerRadius{4};
static std::atomic<int>  g_iCornerRadius{8};

// O DWM não expõe o raio que um mod de cantos aplica; o usuário o repete nas configurações.
static int CustomMenuCornerRadius(DWM_WINDOW_CORNER_PREFERENCE corners)
{
    if (!g_bCustomCornerRadius.load(std::memory_order_relaxed))
        return -1;
    return (corners == DWMWCP_ROUNDSMALL ? g_iSmallCornerRadius : g_iCornerRadius).load(std::memory_order_relaxed);
}

static float MenuCornerRadius(const MNANIMATEINFO& info)
{
    if (info.cornerPreference == DWMWCP_DONOTROUND)
        return 0.0f;
    const int custom = CustomMenuCornerRadius(info.cornerPreference);
    const float radiusDip = custom >= 0 ? static_cast<float>(custom) :
                            (info.cornerPreference == DWMWCP_ROUNDSMALL ? 4.0f : 8.0f);
    return std::min(radiusDip * MenuDpiScale(info.hwndAni), std::min(info.cxAni, info.cyAni) * 0.5f);
}

static void PrepareULWSnapshot(const MNANIMATEINFO& info)
{
    GdiFlush();  // WM_PRINT desenhou na DIB via GDI antes do acesso direto aos pixels.
    auto* pixels = static_cast<DWORD*>(info.pMenuBits);
    const size_t count = static_cast<size_t>(info.cxAni) * info.cyAni;
    for (size_t i = 0; i < count; ++i)
        pixels[i] |= 0xFF000000u;

    UINT borderWidth = 0;
    if (FAILED(DwmGetWindowAttribute(info.hwndAni, DWMWA_VISIBLE_FRAME_BORDER_THICKNESS,
                                    &borderWidth, sizeof(borderWidth))) ||
        (!borderWidth && info.cornerPreference != DWMWCP_DONOTROUND))
        borderWidth = 1;
    HIGHCONTRASTW contrast{sizeof(contrast)};
    const bool highContrast = SystemParametersInfoW(SPI_GETHIGHCONTRAST, sizeof(contrast), &contrast, 0) &&
                              (contrast.dwFlags & HCF_HIGHCONTRASTON);
    AddMenuOutline(pixels, info.cxAni, info.cyAni, info.cornerRadius, static_cast<float>(borderWidth), !highContrast);
}

static constexpr DWORD kAnimationPopupExStyle = WS_EX_TRANSPARENT | WS_EX_TOOLWINDOW | WS_EX_NOACTIVATE | WS_EX_TOPMOST;

static HWND CreateAnimationPopup(const WINDOWPOS& position, DWORD style)
{
    return CreateWindowExW(style | kAnimationPopupExStyle,
        L"Static", L"", WS_POPUP, position.x, position.y, position.cx, position.cy,
        nullptr, nullptr, GetModuleHandleW(nullptr), nullptr);
}

// Uma janela de CreateAnimationPopup desta thread: cópia, sombra ou fonte do material.
static bool IsAnimationPopup(HWND hwnd)
{
    WCHAR name[8] = {};
    return (static_cast<DWORD>(GetWindowLongW(hwnd, GWL_EXSTYLE)) & kAnimationPopupExStyle) == kAnimationPopupExStyle &&
           GetWindowThreadProcessId(hwnd, nullptr) == GetCurrentThreadId() &&
           GetClassNameW(hwnd, name, ARRAYSIZE(name)) && _wcsicmp(name, L"Static") == 0;
}

static float ShadowFalloff(float distance, float blur)
{
    const float edge = std::clamp(0.5f - distance / (2.0f * blur), 0.0f, 1.0f);
    return edge * edge * (3.0f - 2.0f * edge);
}

static float DwmMenuShadowExtent(const MenuShadow& shadow)
{
    return (shadow.cornerPreference == DWMWCP_ROUNDSMALL ? 16.0f : 64.0f) * shadow.scale;
}

static float ShadowAtlasPosition(float pixel, float length, float atlasLength, float inset)
{
    const float edge = std::min(inset, length * 0.5f);
    if (pixel < edge)
        return pixel;
    if (pixel >= length - edge)
        return pixel - length + atlasLength;
    return std::lerp(inset, atlasLength - inset, (pixel - edge) / (length - 2.0f * edge));
}

static bool DrawDwmShadowAtlas(HDC dc, const RECT& bounds, float inner, const MenuShadow& shadow)
{
    ComPtr<ID2D1Factory> factory;
    ComPtr<ID2D1DCRenderTarget> target;
    ComPtr<ID2D1DeviceContext> context;
    const auto props = D2D1::RenderTargetProperties(D2D1_RENDER_TARGET_TYPE_SOFTWARE,
        D2D1::PixelFormat(DXGI_FORMAT_B8G8R8A8_UNORM, D2D1_ALPHA_MODE_PREMULTIPLIED), 96.0f, 96.0f);
    if (FAILED(D2D1CreateFactory(D2D1_FACTORY_TYPE_SINGLE_THREADED, factory.GetAddressOf())) ||
        FAILED(factory->CreateDCRenderTarget(&props, &target)) ||
        FAILED(target.As(&context)) ||
        FAILED(target->BindDC(dc, &bounds)))
        return false;

    ComPtr<ID2D1BitmapRenderTarget> maskTarget;
    ComPtr<ID2D1SolidColorBrush> brush;
    if (FAILED(context->CreateCompatibleRenderTarget(&maskTarget)) ||
        FAILED(maskTarget->CreateSolidColorBrush(D2D1::ColorF(D2D1::ColorF::Black), &brush)))
        return false;

    const float extent = DwmMenuShadowExtent(shadow);
    const float farEdge = extent + inner;
    maskTarget->BeginDraw();
    maskTarget->Clear();
    maskTarget->FillRoundedRectangle(
        D2D1::RoundedRect(D2D1::RectF(extent, extent, farEdge, farEdge), shadow.radius, shadow.radius),
        brush.Get());
    ComPtr<ID2D1Bitmap> mask;
    if (FAILED(maskTarget->EndDraw()) || FAILED(maskTarget->GetBitmap(&mask)))
        return false;

    const auto makeLayer = [&](float blur, float alpha, ID2D1Effect** effect) {
        if (FAILED(context->CreateEffect(CLSID_D2D1Shadow, effect)) ||
            FAILED((*effect)->SetValue(D2D1_SHADOW_PROP_BLUR_STANDARD_DEVIATION, blur / 3.0f)) ||
            FAILED((*effect)->SetValue(D2D1_SHADOW_PROP_COLOR, D2D1::Vector4F(0.0f, 0.0f, 0.0f, alpha))))
            return false;
        (*effect)->SetInput(0, mask.Get());
        return true;
    };

    // uDWM: CWindowBorder::GetShadowParameters e CCachedBorderBrush::CreateBorderSurface.
    // O tema altera a intensidade do ROUND. ROUNDSMALL usa só a primeira camada.
    const bool small = shadow.cornerPreference == DWMWCP_ROUNDSMALL;
    const float broadAlpha = small ? 0.14f : (shadow.darkFrame ? 0.37f : 0.19f);
    const float detailAlpha = shadow.darkFrame ? 0.37f : 0.15f;
    ComPtr<ID2D1Effect> broad;
    ComPtr<ID2D1Effect> detail;
    if (!makeLayer(extent, broadAlpha, &broad) ||
        (!small && !makeLayer(extent / 3.0f, detailAlpha, &detail)))
        return false;

    context->BeginDraw();
    context->Clear();
    context->DrawImage(broad.Get());
    if (detail)
    {
        context->SetTransform(D2D1::Matrix3x2F::Translation(0.0f, 2.0f * shadow.scale - extent * 0.5f));
        context->DrawImage(detail.Get());
    }
    return SUCCEEDED(context->EndDraw());
}

// O atlas só depende do canto, da escala e do tema, e o render em software custa
// ~16 ms. Guarda os últimos, para aberturas e fechamentos seguidos.
struct ShadowAtlas
{
    float scale = 0.0f;
    float radius = 0.0f;
    bool small = false;
    bool dark = false;
    int side = 0;
    std::shared_ptr<const std::vector<BYTE>> alpha;
};
static constexpr size_t kMaxShadowAtlases = 8;
static SRWLOCK g_shadowAtlasLock = SRWLOCK_INIT;
static ShadowAtlas g_shadowAtlases[kMaxShadowAtlases];
static size_t g_nextShadowAtlas = 0;

static std::shared_ptr<const std::vector<BYTE>> DwmShadowAtlas(const MenuShadow& shadow, int side, float inner)
{
    const bool small = shadow.cornerPreference == DWMWCP_ROUNDSMALL;
    // O tema só muda as camadas do canto grande.
    const bool dark = !small && shadow.darkFrame;
    AcquireSRWLockShared(&g_shadowAtlasLock);
    std::shared_ptr<const std::vector<BYTE>> cached;
    for (const ShadowAtlas& atlas : g_shadowAtlases)
    {
        if (atlas.alpha && atlas.scale == shadow.scale && atlas.radius == shadow.radius && atlas.small == small &&
            atlas.dark == dark && atlas.side == side)
        {
            cached = atlas.alpha;
            break;
        }
    }
    ReleaseSRWLockShared(&g_shadowAtlasLock);
    if (cached)
        return cached;

    const RECT bounds{0, 0, side, side};
    UniqueHdc dc(CreateCompatibleDC(nullptr));
    void* bits = nullptr;
    UniqueHbitmap bitmap(dc ? CreateMenuDib(dc.get(), side, side, &bits) : nullptr);
    if (!bitmap || !bits)
        return nullptr;
    HGDIOBJ old = SelectObject(dc.get(), bitmap.get());
    if (!old)
        return nullptr;
    const auto restore = ScopeExit([&] { SelectObject(dc.get(), old); });
    if (!DrawDwmShadowAtlas(dc.get(), bounds, inner, shadow))
        return nullptr;
    GdiFlush();
    std::shared_ptr<std::vector<BYTE>> alpha;
    try
    {
        alpha = std::make_shared<std::vector<BYTE>>(static_cast<size_t>(side) * side);
    }
    catch (const std::bad_alloc&)
    {
        return nullptr;
    }
    const auto* pixels = static_cast<const DWORD*>(bits);
    for (size_t i = 0; i < alpha->size(); ++i)
        (*alpha)[i] = static_cast<BYTE>(pixels[i] >> 24);

    AcquireSRWLockExclusive(&g_shadowAtlasLock);
    ShadowAtlas& slot = g_shadowAtlases[g_nextShadowAtlas];
    g_nextShadowAtlas = (g_nextShadowAtlas + 1) % kMaxShadowAtlases;
    slot = {shadow.scale, shadow.radius, small, dark, side, alpha};
    ReleaseSRWLockExclusive(&g_shadowAtlasLock);
    return alpha;
}

static void ClearShadowAtlases()
{
    AcquireSRWLockExclusive(&g_shadowAtlasLock);
    for (ShadowAtlas& atlas : g_shadowAtlases)
        atlas = {};
    ReleaseSRWLockExclusive(&g_shadowAtlasLock);
}

static bool RenderDwmMenuShadow(const MenuShadow& shadow, int width, int height)
{
    const float extent = DwmMenuShadowExtent(shadow);
    const float inset = shadow.radius + 2.0f;
    const float inner = std::max(2.0f * inset, extent);
    const int side = static_cast<int>(std::ceil(2.0f * extent + inner));
    const auto atlasAlpha = DwmShadowAtlas(shadow, side, inner);
    if (!atlasAlpha)
        return false;

    // Preserva os cantos da textura e estende as faixas centrais até o
    // tamanho real do popup. Só os pixels fora do cartão recebem sombra.
    const BYTE* atlas = atlasAlpha->data();
    const int stride = width + 2 * shadow.padding;
    for (int row = 0; row < height + 2 * shadow.padding; ++row)
    {
        const float y = row - shadow.padding + 0.5f;
        const float edgeY = std::min(y, height - y);
        const float srcY = ShadowAtlasPosition(y, height, inner, inset) + extent * 0.5f;
        DWORD* line = shadow.pixels + static_cast<size_t>(row) * stride;
        if (srcY < 0.0f || srcY >= side)
        {
            std::fill_n(line, stride, 0);
            continue;
        }
        const BYTE* atlasLine = atlas + static_cast<size_t>(srcY) * side;
        for (int column = 0; column < stride; ++column)
        {
            const float x = column - shadow.padding + 0.5f;
            const float edgeX = std::min(x, width - x);
            if (edgeX >= shadow.radius + 0.5f && edgeY >= shadow.radius + 0.5f)
            {
                const int lastInterior = stride - column - 1;
                std::fill(line + column, line + lastInterior + 1, 0);
                column = lastInterior;
                continue;
            }
            const float srcX = ShadowAtlasPosition(x, width, inner, inset) + extent;
            const float distance = MenuEdgeDistance(edgeX, edgeY, shadow.radius);
            const float outside = std::clamp(distance + 0.5f, 0.0f, 1.0f);
            const DWORD alpha = srcX >= 0.0f && srcX < side ? atlasLine[static_cast<size_t>(srcX)] : 0;
            line[column] = static_cast<DWORD>(outside * alpha + 0.5f) << 24;
        }
    }
    return true;
}

void MenuShadow::Render()
{
    const int width = menuBounds.right - menuBounds.left;
    const int height = menuBounds.bottom - menuBounds.top;
    const int stride = width + 2 * padding;
    if (RenderDwmMenuShadow(*this, width, height))
        return;

    const float corner = std::min(radius, height * 0.5f);
    const float drop = 8.0f * scale;
    const float ambientBlur = 10.0f * scale;
    const float dropBlur = 15.0f * scale;

    // Só o halo recebe alfa. O miolo fica vazio para não escurecer o acrílico.
    for (int row = 0; row < height + 2 * padding; ++row)
    {
        DWORD* line = pixels + static_cast<size_t>(row) * stride;
        const float y = row - padding + 0.5f;
        const float edgeY = std::min(y, height - y);
        const float dropY = std::min(y - drop, height + drop - y);
        for (int column = 0; column < stride; ++column)
        {
            const float x = column - padding + 0.5f;
            const float edgeX = std::min(x, width - x);
            if (edgeX >= corner + 0.5f && edgeY >= corner + 0.5f)
            {
                const int lastInterior = stride - column - 1;
                std::fill(line + column, line + lastInterior + 1, 0);
                column = lastInterior;
                continue;
            }

            const float distance = MenuEdgeDistance(edgeX, edgeY, corner);
            const float outside = std::clamp(distance + 0.5f, 0.0f, 1.0f);
            const float shiftedDistance = MenuEdgeDistance(edgeX - 4.0f * scale, dropY, corner);
            const float coverage = 0.028f * ShadowFalloff(distance, ambientBlur) +
                                   0.105f * ShadowFalloff(shiftedDistance, dropBlur);
            line[column] = static_cast<DWORD>(outside * coverage * 255.0f + 0.5f) << 24;
        }
    }
}

bool MenuShadow::Present(HWND below, BYTE alpha, int dy)
{
    if (alpha == opacity && dy == offsetY)
        return true;

    const int width = menuBounds.right - menuBounds.left;
    const int height = menuBounds.bottom - menuBounds.top;
    const int stride = width + 2 * padding;
    POINT dest{menuBounds.left - padding, menuBounds.top - padding + dy};
    POINT source{};
    SIZE size{stride, height + 2 * padding};
    BLENDFUNCTION blend{AC_SRC_OVER, 0, alpha, AC_SRC_ALPHA};
    if (!UpdateLayeredWindow(window, nullptr, &dest, &size, dc, &source, 0, &blend, ULW_ALPHA))
        return false;
    // Fica abaixo do cartão e acima da fonte de acrílico, fora da amostra do blur.
    if (!opacity && !SetWindowPos(window, below, 0, 0, 0, 0,
                                   SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE | SWP_NOOWNERZORDER | SWP_SHOWWINDOW))
        return false;
    opacity = alpha;
    offsetY = dy;
    return true;
}

static MenuShadow* CreateMenuShadow(const MNANIMATEINFO& info)
{
    std::unique_ptr<MenuShadow> shadow(new (std::nothrow) MenuShadow);
    if (!shadow || !GetWindowRect(info.hwndAni, &shadow->menuBounds))
        return nullptr;

    shadow->cornerPreference = info.cornerPreference;
    DwmGetWindowAttribute(info.hwndAni, DWMWA_USE_IMMERSIVE_DARK_MODE, &shadow->darkFrame, sizeof(shadow->darkFrame));
    shadow->scale = MenuDpiScale(info.hwndAni);
    shadow->radius = info.cornerRadius;
    shadow->padding = static_cast<int>(std::ceil(1.5f * DwmMenuShadowExtent(*shadow)));
    const RECT& rect = shadow->menuBounds;
    if (rect.right <= rect.left || rect.bottom <= rect.top)
        return nullptr;
    WINDOWPOS bounds{};
    bounds.x = rect.left - shadow->padding;
    bounds.y = rect.top - shadow->padding;
    bounds.cx = rect.right - rect.left + 2 * shadow->padding;
    bounds.cy = rect.bottom - rect.top + 2 * shadow->padding;
    shadow->dc = CreateCompatibleDC(nullptr);
    if (!shadow->dc)
        return nullptr;

    void* bits = nullptr;
    shadow->bitmap = CreateMenuDib(shadow->dc, bounds.cx, bounds.cy, &bits);
    if (!shadow->bitmap || !bits)
        return nullptr;
    shadow->pixels = static_cast<DWORD*>(bits);
    shadow->oldBitmap = SelectObject(shadow->dc, shadow->bitmap);
    if (!shadow->oldBitmap)
        return nullptr;

    shadow->window = CreateAnimationPopup(bounds, WS_EX_LAYERED);
    if (!shadow->window)
        return nullptr;
    shadow->Render();
    return shadow.release();
}

// UpdateDropShadowVisualForThemeTransitionClip no WinUI: fade após o recorte.
static constexpr double kShadowFadeDurationMs = 500.0;
// ControlFasterAnimationDuration, o fade do OpeningOpacityStoryboard.
static constexpr double kLayeredFadeDurationMs = 83.0;
// Deslocamento do popup no fade que substitui o deslize.
static constexpr float kLayeredFadeTravelDip = 10.0f;

// cubic-bezier(x1, y1, x2, y2) em progress, resolvido por bissecção.
static double CubicBezierEase(double progress, double x1, double y1, double x2, double y2)
{
    if (progress <= 0.0 || progress >= 1.0)
        return std::clamp(progress, 0.0, 1.0);

    const auto coordinate = [](double t, double p1, double p2) {
        const double inverse = 1.0 - t;
        return 3.0 * inverse * t * (inverse * p1 + t * p2) + t * t * t;
    };
    double low = 0.0;
    double high = 1.0;
    for (int i = 0; i < 16; ++i)
    {
        const double mid = (low + high) * 0.5;
        if (coordinate(mid, x1, x2) < progress)
            low = mid;
        else
            high = mid;
    }
    return coordinate((low + high) * 0.5, y1, y2);
}

static double WinUIShadowEase(double progress)
{
    return CubicBezierEase(progress, 0.17, 0.8, 0.33, 0.99);
}

// PopupThemeTransition do Flyout do CalendarDatePicker. O TAS_SHOWPOPUP do
// tema de animações do Windows, lido pelo ThemeGenerator do WinUI, desloca em
// 367 ms com cubic-bezier(0.1, 0.9, 0.2, 1) e faz o fade linear entre 83 e
// 166 ms; o FlyoutBase parte a 50 DIP do alvo (g_entranceThemeOffset).
static constexpr double kFlyoutOpenDurationMs = 367.0;
static constexpr double kFlyoutFadeBeginMs = 83.0;
static constexpr double kFlyoutFadeDurationMs = 83.0;
static constexpr float kFlyoutEntranceOffsetDip = 50.0f;

// Deslocamento do cartão em t, em pixels inteiros para a sombra seguir junto.
static double FlyoutOffset(const MNANIMATEINFO& info, double t)
{
    const double travel = std::round(info.slideDistance * (1.0 - CubicBezierEase(t, 0.1, 0.9, 0.2, 1.0)));
    return info.iDropDir == MNA_UP ? travel : -travel;
}

static BYTE FlyoutAlpha(double t)
{
    const double fade = (t * kFlyoutOpenDurationMs - kFlyoutFadeBeginMs) / kFlyoutFadeDurationMs;
    return static_cast<BYTE>(std::lround(255.0 * std::clamp(fade, 0.0, 1.0)));
}

static bool PresentMenuShadow(MNANIMATEINFO& info, double progress)
{
    HWND visual = info.material ? info.material->window : info.hwndVisual;
    if (progress <= info.openingEndProgress)
        return true;
    const double fade = (progress - info.openingEndProgress) / (1.0 - info.openingEndProgress);
    const BYTE alpha = static_cast<BYTE>(std::lround(255.0 * WinUIShadowEase(fade)));
    if (!alpha)
        return true;

    if (!info.shadow)
        info.shadow = CreateMenuShadow(info);
    return info.shadow && info.shadow->Present(visual, alpha);
}

// Um quadro do Flyout: o cartão e a sombra se deslocam e surgem juntos.
static bool PresentFlyoutFrame(MNANIMATEINFO& info, double t)
{
    const double offset = FlyoutOffset(info, t);
    const BYTE alpha = FlyoutAlpha(t);
    if (!info.material->Present(static_cast<float>(offset), alpha))
        return false;
    if (!info.flyoutShadow || (!alpha && !info.shadow))
        return true;
    if (!info.shadow)
        info.shadow = CreateMenuShadow(info);
    return info.shadow && info.shadow->Present(info.material->window, alpha, static_cast<int>(offset));
}

static void RunMaterialFrame();

static LRESULT CALLBACK AcrylicVisualSubclass(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam,
                                             UINT_PTR id, DWORD_PTR)
{
    if (msg == WM_NCHITTEST)
        return HTTRANSPARENT;
    // A thread de animação invalida esta janela a cada quadro do compositor.
    if (msg == WM_PAINT)
    {
        PAINTSTRUCT ps;
        BeginPaint(hwnd, &ps);
        EndPaint(hwnd, &ps);
        if (g_mnAnimInfo.material && g_mnAnimInfo.material->window == hwnd)
            RunMaterialFrame();
        return 0;
    }
    if (msg == WM_NCDESTROY)
        RemoveWindowSubclass(hwnd, AcrylicVisualSubclass, id);
    return DefSubclassProc(hwnd, msg, wParam, lParam);
}

static bool SetRoundedClipBounds(IDCompositionRectangleClip* clip, const D2D_RECT_F& bounds, float radius)
{
    return SUCCEEDED(clip->SetLeft(bounds.left)) && SUCCEEDED(clip->SetTop(bounds.top)) &&
           SUCCEEDED(clip->SetRight(bounds.right)) && SUCCEEDED(clip->SetBottom(bounds.bottom)) &&
           SUCCEEDED(clip->SetTopLeftRadiusX(radius)) && SUCCEEDED(clip->SetTopLeftRadiusY(radius)) &&
           SUCCEEDED(clip->SetTopRightRadiusX(radius)) && SUCCEEDED(clip->SetTopRightRadiusY(radius)) &&
           SUCCEEDED(clip->SetBottomLeftRadiusX(radius)) && SUCCEEDED(clip->SetBottomLeftRadiusY(radius)) &&
           SUCCEEDED(clip->SetBottomRightRadiusX(radius)) && SUCCEEDED(clip->SetBottomRightRadiusY(radius));
}

static DWORD ScalePremultipliedPixel(DWORD pixel, BYTE opacity)
{
    DWORD result = 0;
    for (int shift = 0; shift < 32; shift += 8)
        result |= ((((pixel >> shift) & 255) * opacity + 127) / 255) << shift;
    return result;
}

// ---- Saída dos menus e popups ----
//
// MenuPopupThemeTransition do WinUI (LayoutTransition_partial.cpp): ao fechar,
// o MenuFlyout some com um fade linear de 83 ms, sem deslize; o Flyout do
// calendário, pelo TAS_HIDEPOPUP do tema, também. As listas, o DropDown e o
// seletor de exibição usam o mesmo fade. O popup Win32 desaparece na hora;
// uma captura do que a tela mostrava faz o fade no lugar dele.

// MenuPopupThemeTransition::s_OpacityChangeDuration e a duração do TAS_HIDEPOPUP.
static constexpr double kMenuFadeOutDurationMs = 83.0;
// Uma cadeia de submenus fecha de uma vez; além disso, o menu some sem fade.
static constexpr size_t kMaxMenuFadeOuts = 8;

struct MenuFadeOut
{
    HWND window = nullptr;
    HWND shadow = nullptr;
    BYTE shadowAlpha = 255;
    // A cobertura da troca fica opaca por holdTicks e sai sem fade; source é o popup coberto.
    HWND source = nullptr;
    int holdTicks = 0;
    double durationMs = kMenuFadeOutDurationMs;
    HANDLE stop = nullptr;
    std::thread thread;
    std::atomic<bool> done{false};

    ~MenuFadeOut()
    {
        if (thread.joinable())
            thread.join();
        if (stop)
            CloseHandle(stop);
    }
};

static SRWLOCK g_menuFadeOutLock = SRWLOCK_INIT;
// Sem destrutor global: no fim do processo ele faria join das threads sob o loader lock.
[[clang::no_destroy]] static std::optional<std::vector<std::unique_ptr<MenuFadeOut>>> g_menuFadeOuts{std::in_place};

// As janelas pertencem à UI thread do menu; esta thread só muda o alfa e pede o fechamento.
static void RunMenuFadeOut(MenuFadeOut* fade)
{
    using namespace std::chrono;
    auto waitForClock = g_waitForCompositorClock;
    double fallbackFrameMs = 0.0;
    // Espera o próximo quadro; false quando o fade é interrompido.
    const auto nextFrame = [&] {
        if (waitForClock)
        {
            const DWORD status = waitForClock(1, &fade->stop, 50);
            if (status == WAIT_OBJECT_0)
                return false;
            if (status == WAIT_OBJECT_0 + 1)
                return true;
            waitForClock = nullptr;
        }
        if (!fallbackFrameMs)
            fallbackFrameMs = 1000.0 / DetectRefreshRate(fade->window);
        return WaitForSingleObject(fade->stop, static_cast<DWORD>(std::ceil(fallbackFrameMs))) == WAIT_TIMEOUT;
    };
    bool running = true;
    for (int tick = 0; running && tick < fade->holdTicks; ++tick)
        running = nextFrame();
    const auto start = steady_clock::now();
    while (running && fade->durationMs > 0.0)
    {
        const double elapsed = duration<double, std::milli>(steady_clock::now() - start).count();
        const double t = std::min(elapsed / fade->durationMs, 1.0);
        BLENDFUNCTION blend{AC_SRC_OVER, 0, static_cast<BYTE>(std::lround(255.0 * (1.0 - t))), AC_SRC_ALPHA};
        UpdateLayeredWindow(fade->window, nullptr, nullptr, nullptr, nullptr, nullptr, 0, &blend, ULW_ALPHA);
        blend.SourceConstantAlpha = static_cast<BYTE>(std::lround(fade->shadowAlpha * (1.0 - t)));
        if (fade->shadow)
            UpdateLayeredWindow(fade->shadow, nullptr, nullptr, nullptr, nullptr, nullptr, 0, &blend, ULW_ALPHA);
        if (t >= 1.0)
            break;
        running = nextFrame();
    }
    PostMessageW(fade->window, WM_CLOSE, 0, 0);
    if (fade->shadow)
        PostMessageW(fade->shadow, WM_CLOSE, 0, 0);
    fade->done.store(true, std::memory_order_release);
}

// Chamado com g_menuFadeOutLock exclusivo.
static void ReapMenuFadeOuts()
{
    std::erase_if(*g_menuFadeOuts, [](const std::unique_ptr<MenuFadeOut>& fade) {
        return fade->done.load(std::memory_order_acquire);
    });
}

static bool MenuFadeOutsFull()
{
    AcquireSRWLockExclusive(&g_menuFadeOutLock);
    ReapMenuFadeOuts();
    const bool full = g_menuFadeOuts->size() >= kMaxMenuFadeOuts;
    ReleaseSRWLockExclusive(&g_menuFadeOutLock);
    return full;
}

// Inicia a thread do job; com true, as janelas passam a ser do job.
static bool StartMenuFadeOutJob(std::unique_ptr<MenuFadeOut>& fade)
{
    bool started = false;
    AcquireSRWLockExclusive(&g_menuFadeOutLock);
    // O unload espera os fades em andamento; depois dele, nenhum começa.
    if (!g_unloading.load(std::memory_order_acquire))
    {
        try
        {
            fade->thread = std::thread(RunMenuFadeOut, fade.get());
            g_menuFadeOuts->push_back(std::move(fade));
            started = true;
        }
        catch (const std::exception&)
        {
        }
    }
    ReleaseSRWLockExclusive(&g_menuFadeOutLock);
    return started;
}

// Captura o que a tela mostra sobre o popup numa janela ULW ainda oculta.
// Fora do arredondamento, a tela mostra o que está atrás dele.
static HWND CreateScreenCopy(const MNANIMATEINFO& info)
{
    UniqueHdc memory(CreateCompatibleDC(nullptr));
    void* bits = nullptr;
    UniqueHbitmap bitmap(memory ? CreateMenuDib(memory.get(), info.cxAni, info.cyAni, &bits) : nullptr);
    if (!bitmap || !bits)
        return nullptr;
    HGDIOBJ old = SelectObject(memory.get(), bitmap.get());
    if (!old)
        return nullptr;
    const auto restore = ScopeExit([&] { SelectObject(memory.get(), old); });
    HDC screen = GetDC(nullptr);
    const bool captured = screen && BitBlt(memory.get(), 0, 0, info.cxAni, info.cyAni, screen, info.origin.x,
                                           info.origin.y, SRCCOPY | CAPTUREBLT);
    if (screen)
        ReleaseDC(nullptr, screen);
    if (!captured)
        return nullptr;
    GdiFlush();
    auto* pixels = static_cast<DWORD*>(bits);
    for (int row = 0; row < info.cyAni; ++row)
    {
        const float y = row + 0.5f;
        const float edgeY = std::min(y, info.cyAni - y);
        DWORD* line = pixels + static_cast<size_t>(row) * info.cxAni;
        for (int column = 0; column < info.cxAni; ++column)
        {
            const float x = column + 0.5f;
            const float distance = MenuEdgeDistance(std::min(x, info.cxAni - x), edgeY, info.cornerRadius);
            const float coverage = std::clamp(0.5f - distance, 0.0f, 1.0f);
            line[column] = ScalePremultipliedPixel(line[column] | 0xFF000000u,
                                                   static_cast<BYTE>(coverage * 255.0f + 0.5f));
        }
    }

    const WINDOWPOS pos{nullptr, nullptr, info.origin.x, info.origin.y, info.cxAni, info.cyAni, 0};
    UniqueHwnd window(CreateAnimationPopup(pos, WS_EX_LAYERED));
    POINT dest{info.origin.x, info.origin.y};
    POINT source{};
    SIZE size{info.cxAni, info.cyAni};
    BLENDFUNCTION blend{AC_SRC_OVER, 0, 255, AC_SRC_ALPHA};
    if (!window ||
        !UpdateLayeredWindow(window.get(), nullptr, &dest, &size, memory.get(), &source, 0, &blend, ULW_ALPHA))
        return nullptr;
    return window.release();
}

// Ticks do compositor em que a captura cobre a troca: a revelação do popup, o
// primeiro quadro dele e a remoção da cópia, com folga.
static constexpr int kHandoffCoverTicks = 5;

// Com material, a cópia é translúcida e deixa ver o primeiro quadro do popup
// revelado, que o DWM às vezes compõe sem a mistura do material ou vazio. Uma
// captura opaca da cópia pronta fica por cima enquanto a troca acontece.
static void StartHandoffCover(const MNANIMATEINFO& opening)
{
    if (g_unloading.load(std::memory_order_acquire) || MenuFadeOutsFull())
        return;
    MNANIMATEINFO info{};
    info.hwndAni = opening.hwndAni;
    info.origin = opening.origin;
    info.cxAni = opening.cxAni;
    info.cyAni = opening.cyAni;
    info.cornerPreference = opening.cornerPreference;
    info.cornerRadius = opening.cornerRadius;
    // A captura precisa do último quadro da cópia já composto.
    DwmFlush();
    UniqueHwnd window(CreateScreenCopy(info));
    if (!window)
        return;
    ShowWindow(window.get(), SW_SHOWNOACTIVATE);
    auto cover = std::make_unique<MenuFadeOut>();
    cover->stop = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    if (!cover->stop)
        return;
    cover->window = window.get();
    cover->source = opening.hwndAni;
    cover->holdTicks = kHandoffCoverTicks;
    cover->durationMs = 0.0;
    if (StartMenuFadeOutJob(cover))
        window.release();
}

// O popup fechado leva junto a cobertura da troca, na thread dele. Uma cobertura
// já terminada ainda espera o WM_CLOSE postado e também sai aqui.
static void StopHandoffCovers(HWND source)
{
    std::vector<HWND> windows;
    AcquireSRWLockExclusive(&g_menuFadeOutLock);
    for (const auto& fade : *g_menuFadeOuts)
    {
        if (fade->source != source || !fade->window)
            continue;
        SetEvent(fade->stop);
        if (fade->thread.joinable())
            fade->thread.join();
        // Sem a thread, ninguém mais usa a janela; o job só espera ser recolhido.
        windows.push_back(std::exchange(fade->window, nullptr));
    }
    ReleaseSRWLockExclusive(&g_menuFadeOutLock);
    for (HWND window : windows)
        if (IsWindow(window))
            DestroyWindow(window);
}

// No WM_WINDOWPOSCHANGING que esconde o popup, enquanto a tela ainda o mostra:
// com o material, ou parcial se o fechamento interrompeu a abertura.
static void StartPopupFadeOut(HWND hwnd, DWM_WINDOW_CORNER_PREFERENCE cornerPreference)
{
    // A cobertura da troca sai com o popup; a captura do fade já a traz.
    const auto stopCovers = ScopeExit([hwnd] { StopHandoffCovers(hwnd); });
    RECT bounds{};
    if (g_unloading.load(std::memory_order_acquire) || !IsWindowVisible(hwnd) || !GetWindowRect(hwnd, &bounds) ||
        IsRectEmpty(&bounds))
        return;
    // Sob o cloak, à espera da abertura, o popup ainda não apareceu na tela.
    DWORD cloaked = 0;
    if (!(g_fMenuAnimating && g_mnAnimInfo.hwndAni == hwnd) &&
        SUCCEEDED(DwmGetWindowAttribute(hwnd, DWMWA_CLOAKED, &cloaked, sizeof(cloaked))) && cloaked)
        return;
    if (MenuFadeOutsFull())
        return;

    MNANIMATEINFO info{};
    info.hwndAni = hwnd;
    info.origin = {bounds.left, bounds.top};
    info.cxAni = bounds.right - bounds.left;
    info.cyAni = bounds.bottom - bounds.top;
    info.cornerPreference = cornerPreference;
    info.cornerRadius = MenuCornerRadius(info);
    UniqueHwnd window(CreateScreenCopy(info));
    if (!window)
        return;

    // A sombra nativa some com o menu; a própria, idêntica a ela, faz o fade
    // junto. Fechada na abertura, a cópia ainda mostrava a sombra parcial.
    BYTE shadowAlpha = 255;
    const auto& opening = g_mnAnimInfo;
    if (g_fMenuAnimating && opening.hwndAni == hwnd && opening.presentation != MenuPresentation::LayeredFade)
        shadowAlpha = opening.shadow ? opening.shadow->opacity : 0;
    BOOL dropShadow = FALSE;
    std::unique_ptr<MenuShadow> shadow;
    if (shadowAlpha && info.cornerPreference != DWMWCP_DONOTROUND &&
        SystemParametersInfoW(SPI_GETDROPSHADOW, 0, &dropShadow, 0) && dropShadow)
        shadow.reset(CreateMenuShadow(info));
    // A cópia aparece no quadro em que o menu some só logo após um tick do
    // compositor; fora dele, um quadro mostra as duas sombras.
    if (g_waitForCompositorClock)
        g_waitForCompositorClock(0, nullptr, 50);
    // No lugar do popup na ordem das janelas: uma janela que subiu por cima
    // dele com o clique que o fechou continua por cima da cópia. As janelas
    // do próprio mod acima do popup (esta cópia, a sombra dela e as da
    // abertura) ficam abaixo da cópia.
    HWND above = GetWindow(hwnd, GW_HWNDPREV);
    while (above && IsAnimationPopup(above))
        above = GetWindow(above, GW_HWNDPREV);
    if (!SetWindowPos(window.get(), above ? above : HWND_TOPMOST, 0, 0, 0, 0,
                      SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE | SWP_NOOWNERZORDER | SWP_SHOWWINDOW))
        ShowWindow(window.get(), SW_SHOWNOACTIVATE);
    UniqueHwnd shadowWindow;
    if (shadow && shadow->Present(window.get(), shadowAlpha))
        std::swap(shadow->window, *shadowWindow.put());
    shadow.reset();

    auto fade = std::make_unique<MenuFadeOut>();
    fade->stop = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    if (!fade->stop)
        return;
    fade->window = window.get();
    fade->shadow = shadowWindow.get();
    fade->shadowAlpha = shadowAlpha;
    if (StartMenuFadeOutJob(fade))
    {
        window.release();
        shadowWindow.release();
    }
}

static void StartMenuFadeOut(HWND hwnd)
{
    if (UIEffectsEnabled() && MenuAnimationEnabled())
        StartPopupFadeOut(hwnd, MenuCornerPreference(hwnd));
}

// Escondido no meio da abertura, o popup deixa a miniatura da cópia sem
// conteúdo, e o DWM mostra o placeholder dela até a cópia sair.
static void HideOpeningCopy(HWND popup)
{
    const auto& info = g_mnAnimInfo;
    if (!g_fMenuAnimating || info.hwndAni != popup || !info.material || !info.material->window)
        return;
    const BOOL cloak = TRUE;
    DwmSetWindowAttribute(info.material->window, DWMWA_CLOAK, &cloak, sizeof(cloak));
}

// No unload: interrompe os fades e fecha as janelas nas threads que as criaram.
static void StopMenuFadeOuts()
{
    std::vector<std::unique_ptr<MenuFadeOut>> fades;
    AcquireSRWLockExclusive(&g_menuFadeOutLock);
    fades.swap(*g_menuFadeOuts);
    ReleaseSRWLockExclusive(&g_menuFadeOutLock);
    for (const auto& fade : fades)
    {
        SetEvent(fade->stop);
        if (fade->thread.joinable())
            fade->thread.join();
        for (HWND window : {fade->window, fade->shadow})
            if (window && IsWindow(window))
                SendMessageW(window, WM_CLOSE, 0, 0);
    }
}

// knownColor, em BGRA, vem da borda do DWM registrada; zero amostra o WM_PRINT.
static ComPtr<IDCompositionVisual2> CreateAcrylicOutline(MaterialPresentation& visual, HWND menu,
                                                        const WINDOWPOS& pos, float radius, DWORD knownColor)
{
    UniqueHdc dc(CreateCompatibleDC(nullptr));
    void* bits = nullptr;
    UniqueHbitmap bitmap(dc ? CreateMenuDib(dc.get(), pos.cx, pos.cy, &bits) : nullptr);
    if (!bitmap || !bits)
        return {};
    HGDIOBJ old = SelectObject(dc.get(), bitmap.get());
    if (!old)
        return {};
    const auto restore = ScopeExit([&] { SelectObject(dc.get(), old); });

    auto* pixels = static_cast<DWORD*>(bits);
    DWORD color = knownColor;
    if (!color)
    {
        // O Modernizer repinta a cor do traço em WM_PRINT. Amostra a borda
        // superior e reaproveita a mesma DIB para desenhar o contorno animado.
        constexpr DWORD sentinel = 0xDEADBEEFu;
        DWORD& edgePixel = pixels[pos.cx / 2];
        edgePixel = sentinel;
        SendMessageW(menu, WM_PRINT, reinterpret_cast<WPARAM>(dc.get()), PRF_NONCLIENT);
        GdiFlush();
        if (edgePixel == sentinel)
            return {};
        color = 0xFF000000u | (edgePixel & 0x00FFFFFFu);
    }

    for (int row = 0; row < pos.cy; ++row)
    {
        const float y = row + 0.5f;
        const float edgeY = std::min(y, pos.cy - y);
        DWORD* line = pixels + static_cast<size_t>(row) * pos.cx;
        for (int column = 0; column < pos.cx; ++column)
        {
            const float x = column + 0.5f;
            const float distance = MenuEdgeDistance(std::min(x, pos.cx - x), edgeY, radius);
            // Recorta a face interna do traço. O cartão aplica a curva
            // externa ao contorno e ao material na mesma geometria.
            const float coverage = std::clamp(distance + 1.5f, 0.0f, 1.0f);
            line[column] = ScalePremultipliedPixel(color, static_cast<BYTE>(coverage * 255.0f + 0.5f));
        }
    }

    UniqueHwnd window(CreateAnimationPopup(pos, WS_EX_LAYERED));
    const BOOL cloak = TRUE;
    if (!window || FAILED(DwmSetWindowAttribute(window.get(), DWMWA_CLOAK, &cloak, sizeof(cloak))))
        return {};
    POINT dest{pos.x, pos.y};
    POINT source{};
    SIZE size{pos.cx, pos.cy};
    BLENDFUNCTION blend{AC_SRC_OVER, 0, 255, AC_SRC_ALPHA};
    if (!UpdateLayeredWindow(window.get(), nullptr, &dest, &size, dc.get(), &source, 0, &blend, ULW_ALPHA))
        return {};
    ShowWindow(window.get(), SW_SHOWNOACTIVATE);

    ComPtr<IUnknown> surface;
    ComPtr<IDCompositionVisual2> stroke;
    if (FAILED(visual.device->CreateSurfaceFromHwnd(window.get(), &surface)) ||
        FAILED(visual.device->CreateVisual(&stroke)) ||
        FAILED(stroke->SetContent(surface.Get())))
        return {};
    visual.outlineWindow = std::move(window);
    return stroke;
}

static bool GetAcrylicMenuContentBounds(HWND menu, const WINDOWPOS& pos, D2D_RECT_F* bounds)
{
    RECT client{};
    RECT window{};
    if (!GetClientRect(menu, &client) || !GetWindowRect(menu, &window))
        return false;
    SetLastError(ERROR_SUCCESS);
    if (!MapWindowPoints(menu, nullptr, reinterpret_cast<POINT*>(&client), 2) && GetLastError() != ERROR_SUCCESS)
        return false;
    OffsetRect(&client, -window.left, -window.top);
    // Deixa fora a borda da miniatura, que pode ocupar dois pixels em DPI elevado.
    const RECT inside{2, 2, pos.cx - 2, pos.cy - 2};
    if (!IntersectRect(&client, &client, &inside))
        return false;
    *bounds = {static_cast<float>(client.left), static_cast<float>(client.top),
               static_cast<float>(client.right), static_cast<float>(client.bottom)};
    return true;
}

static MaterialPresentation* CreateMaterialPresentation(const MNANIMATEINFO& info, const WINDOWPOS& pos,
                                                        const MenuMaterial& material)
{
    std::unique_ptr<MaterialPresentation> visual(new (std::nothrow) MaterialPresentation);
    if (!visual)
        return nullptr;

    // Sem recorte, o Flyout passa fora do popup: a cópia e a fonte da accent
    // cobrem também o caminho do deslocamento.
    WINDOWPOS area = pos;
    if (info.flyout)
    {
        const int travel = static_cast<int>(std::ceil(info.slideDistance));
        area.cy += travel;
        if (info.iDropDir != MNA_UP)
        {
            area.y -= travel;
            visual->topMargin = static_cast<float>(travel);
        }
    }

    // A miniatura do popup oculto desde a abertura conserva o alfa dos itens,
    // mas não traz a accent. Uma segunda fonte aplica a mesma accent atrás
    // dela. A Mica, que vem do papel de parede, já aparece na própria miniatura.
    visual->window = CreateAnimationPopup(area, WS_EX_NOREDIRECTIONBITMAP);
    if (!visual->window || !SetWindowSubclass(visual->window, AcrylicVisualSubclass, 0, 0))
        return nullptr;
    if (material.HasAccent() && !material.HasMica())
    {
        visual->backdropWindow = CreateAnimationPopup(area, WS_EX_NOREDIRECTIONBITMAP | WS_EX_LAYERED);
        MenuAccentPolicy policy = material.accent;
        WindowCompositionAttribute accent{kAccentPolicyAttribute, &policy, sizeof(policy)};
        if (!visual->backdropWindow || !SetLayeredWindowAttributes(visual->backdropWindow, 0, 0, LWA_ALPHA))
            return nullptr;
        DwmSetWindowAttribute(visual->backdropWindow, DWMWA_USE_IMMERSIVE_DARK_MODE,
                              &material.darkMode, sizeof(material.darkMode));
        if (!g_setCompositionAttributeOrig(visual->backdropWindow, &accent))
            return nullptr;
        ShowWindow(visual->backdropWindow, SW_SHOWNOACTIVATE);
    }

    constexpr DWORD kThumbnailEnableComposition = 0x04000000;
    DWM_THUMBNAIL_PROPERTIES props{};
    props.dwFlags = DWM_TNP_VISIBLE | DWM_TNP_RECTDESTINATION | kThumbnailEnableComposition;
    props.fVisible = TRUE;
    props.rcDestination = {0, 0, pos.cx, pos.cy};
    DWM_THUMBNAIL_PROPERTIES backdropProps = props;
    backdropProps.rcDestination = {0, 0, area.cx, area.cy};
    if (FAILED(DCompositionCreateDevice2(nullptr, IID_PPV_ARGS(&visual->device))) ||
        FAILED(visual->device->CreateTargetForHwnd(visual->window, TRUE, &visual->target)) ||
        FAILED(visual->device->CreateVisual(&visual->viewport)) ||
        FAILED(visual->device->CreateVisual(&visual->card)) ||
        FAILED(visual->device->CreateEffectGroup(&visual->fade)) ||
        (visual->backdropWindow &&
         FAILED(g_createSharedThumbnail(visual->window, visual->backdropWindow, 0, &backdropProps,
            visual->device.Get(), reinterpret_cast<void**>(visual->backdrop.GetAddressOf()), &visual->backdropThumbnail))) ||
        FAILED(g_createSharedThumbnail(visual->window, info.hwndAni, 0, &props,
            visual->device.Get(), reinterpret_cast<void**>(visual->menu.GetAddressOf()), &visual->menuThumbnail)))
        return nullptr;

    ComPtr<IDCompositionRectangleClip> outline;
    const float width = static_cast<float>(pos.cx);
    const float height = static_cast<float>(pos.cy);
    const float radius = info.cornerRadius;
    visual->width = width;
    const D2D_RECT_F bounds{0.0f, 0.0f, width, height};
    ComPtr<IDCompositionVisual2> stroke;
    // Em DPI elevado, a borda da miniatura ocupa dois pixels; um traço de um
    // pixel a substitui. Nos menus, o traço amostra a borda que o Modernizer
    // repinta em WM_PRINT; outros mods pintam essa borda de preto e mantêm a da
    // miniatura. Nas listas, vem da cor de borda que um mod pediu ao DWM.
    const DWORD borderColor = ReadDwmBorderColor(info.hwndAni);
    if (visual->backdrop && (GetPropW(info.hwndAni, kModernizerSurfaceProp) || borderColor) &&
        MenuDpiScale(info.hwndAni) > 1.0f && radius > 0.0f)
    {
        D2D_RECT_F contentBounds{};
        if (GetAcrylicMenuContentBounds(info.hwndAni, pos, &contentBounds))
        {
            stroke = CreateAcrylicOutline(*visual, info.hwndAni, pos, radius, borderColor);
            // Nos cantos, a borda da miniatura entra mais que o recuo: o recorte
            // acompanha o arco do traço para ela não aparecer dentro dele.
            const float inset = std::min({contentBounds.left, contentBounds.top, width - contentBounds.right,
                                          height - contentBounds.bottom});
            ComPtr<IDCompositionRectangleClip> contentClip;
            if (stroke && (FAILED(visual->device->CreateRectangleClip(&contentClip)) ||
                           !SetRoundedClipBounds(contentClip.Get(), contentBounds, std::max(radius - inset, 0.0f)) ||
                           FAILED(visual->menu->SetClip(contentClip.Get()))))
                return nullptr;
        }
    }
    // A miniatura não deixa transparentes os cantos fora do arredondamento: a
    // Mica os preenche e, num popup opaco, vem parte da sombra nativa.
    if (FAILED(visual->device->CreateRectangleClip(&outline)) ||
        !SetRoundedClipBounds(outline.Get(), bounds, radius) ||
        FAILED(visual->card->SetBorderMode(DCOMPOSITION_BORDER_MODE_SOFT)) ||
        FAILED(visual->card->SetClip(outline.Get())) ||
        FAILED(visual->viewport->SetClip(D2D_RECT_F{0.0f, 0.0f, width, static_cast<float>(area.cy)})))
        return nullptr;

    IDCompositionVisual* below = nullptr;
    ComPtr<IDCompositionVisual2> backdropMask;
    if (visual->backdrop)
    {
        // O traço separado cobre a transição interna do material. Sem ele,
        // reserva a borda que já vem na miniatura.
        ComPtr<IDCompositionRectangleClip> backdropClip;
        const float inset = std::min(stroke ? 0.5f : 1.0f, (std::min(width, height) - 1.0f) * 0.5f);
        const D2D_RECT_F backdropBounds{inset, inset, width - inset, height - inset};
        if (FAILED(visual->device->CreateRectangleClip(&backdropClip)) ||
            FAILED(visual->device->CreateVisual(&backdropMask)) ||
            !SetRoundedClipBounds(backdropClip.Get(), backdropBounds, std::max(radius - inset, 0.0f)) ||
            FAILED(backdropMask->SetClip(backdropClip.Get())) ||
            FAILED(backdropMask->AddVisual(visual->backdrop.Get(), FALSE, nullptr)) ||
            FAILED(visual->card->AddVisual(backdropMask.Get(), FALSE, nullptr)))
            return nullptr;
        below = backdropMask.Get();
    }
    if (stroke)
    {
        if (FAILED(visual->card->AddVisual(stroke.Get(), below != nullptr, below)))
            return nullptr;
        below = stroke.Get();
    }
    if (FAILED(visual->card->AddVisual(visual->menu.Get(), below != nullptr, below)) ||
        FAILED(visual->viewport->AddVisual(visual->card.Get(), FALSE, nullptr)) ||
        FAILED(visual->viewport->SetEffect(visual->fade.Get())) ||
        FAILED(visual->target->SetRoot(visual->viewport.Get())) ||
        !visual->Present(static_cast<float>(info.flyout                ? FlyoutOffset(info, 0.0)
                                            : info.iDropDir == MNA_UP ? info.slideDistance
                                                                      : -info.slideDistance),
                         0))
        return nullptr;

    ShowWindow(visual->window, SW_SHOWNOACTIVATE);
    return visual.release();
}

static bool ApplyULWFrame(const MNANIMATEINFO& info, int y, int yOff, int cyFull, double frac, BYTE alpha)
{
    const size_t stride = info.cxAni;
    auto* frame = static_cast<DWORD*>(info.pFrameBits);
    const auto* menu = static_cast<const DWORD*>(info.pMenuBits);

    // O contorno faz parte da captura. Copiar as mesmas linhas para o destino
    // move e recorta a moldura junto com os itens, nas duas direcoes.
    std::memset(frame, 0, static_cast<size_t>(y) * stride * sizeof(DWORD));
    std::memcpy(frame + y * stride, menu + yOff * stride, cyFull * stride * sizeof(DWORD));
    const int end = y + cyFull;
    std::memset(frame + end * stride, 0, (info.cyAni - end) * stride * sizeof(DWORD));

    if (frac > 0.004 && cyFull < info.cyAni)
    {
        const bool up = (info.iDropDir & MNA_UP) != 0;
        DWORD* dest = frame + (up ? y - 1 : cyFull) * stride;
        const DWORD* src = menu + (up ? 0 : info.cyAni - 1) * stride;
        const BYTE opacity = static_cast<BYTE>(frac * 255.0 + 0.5);
        for (size_t x = 0; x < stride; ++x)
            dest[x] = ScalePremultipliedPixel(src[x], opacity);
    }

    POINT source{};
    SIZE size{ info.cxAni, info.cyAni };
    BLENDFUNCTION blend = { AC_SRC_OVER, 0, alpha, AC_SRC_ALPHA };
    return UpdateLayeredWindow(info.hwndVisual, nullptr, nullptr, &size,
                               info.hdcFrame, &source, 0, &blend, ULW_ALPHA) != FALSE;
}

// Um popup oculto desde a criação mostra o material só depois de aparecer.
// A cópia congelada cobre esse quadro; a thread de animação a remove em seguida.
static void StepMenuHandoff()
{
    auto& info = g_mnAnimInfo;
    if (g_handoffState.load(std::memory_order_acquire) == kHandoffReady)
    {
        ResetMNAnimateInfo();
        return;
    }
    if (info.handingOff)
        return;

    info.handingOff = true;
    if (info.material && info.material->backdrop)
    {
        const HWND menu = info.hwndAni;
        StartHandoffCover(info);
        if (g_mnAnimInfo.hwndAni != menu)
            return;
    }
    // DWM_TNP_FREEZE: sem ele, a miniatura do popup visível passa a trazer
    // a camada do material sem o desfoque e escurece a cópia.
    if (info.material)
    {
        constexpr DWORD kThumbnailFreeze = 0x00100000;
        DWM_THUMBNAIL_PROPERTIES props{};
        props.dwFlags = kThumbnailFreeze;
        if (FAILED(DwmUpdateThumbnailProperties(info.material->menuThumbnail, &props)))
        {
            ResetMNAnimateInfo();
            return;
        }
    }
    else
    {
        // A captura substituiu a pintura do popup oculto; ele se pinta antes de aparecer.
        const HWND menu = info.hwndAni;
        RedrawWindow(menu, nullptr, nullptr, RDW_ERASE | RDW_INVALIDATE | RDW_UPDATENOW | RDW_FRAME);
        if (g_mnAnimInfo.hwndAni != menu)
            return;
    }
    // A sombra do popup revelado substitui a da cópia. As duas mudanças de
    // cloak só caem no mesmo quadro quando feitas logo após um tick do
    // compositor; fora dele, um quadro mostra as duas sombras ou nenhuma.
    if (g_waitForCompositorClock)
        g_waitForCompositorClock(0, nullptr, 50);
    if (!RestoreMenuWindow(info.hwndAni))
    {
        ResetMNAnimateInfo();
        return;
    }
    if (info.shadow)
    {
        const BOOL cloak = TRUE;
        DwmSetWindowAttribute(info.shadow->window, DWMWA_CLOAK, &cloak, sizeof(cloak));
    }
    g_handoffState.store(kHandoffStarted, std::memory_order_release);
}

// Um quadro da cópia por miniaturas, chamado do WM_PAINT da janela da cópia.
static void RunMaterialFrame()
{
    auto& info = g_mnAnimInfo;
    if (!g_fMenuAnimating || !info.material)
        return;
    const double progress = g_animProgress.load(std::memory_order_acquire);
    if (progress >= 1.0)
    {
        // Sem a fase da sombra, o deslize termina no mesmo tick que a animação.
        if (!info.openingSettled && !PresentOpenedCopy(info))
        {
            ResetMNAnimateInfo();
            return;
        }
        info.openingSettled = true;
        StepMenuHandoff();
        return;
    }
    const double t = std::min(progress / info.openingEndProgress, 1.0);
    // WinUI "Entrada Direta": cubic-bezier(0, 0, 0, 1) — desaceleração pura.
    bool presented = info.openingSettled;
    if (!presented && info.split)
    {
        float top = 0.0f;
        float bottom = 0.0f;
        SplitOpenBand(info, WinUIEase(t), &top, &bottom);
        presented = info.material->PresentBand(top, bottom);
    }
    else if (!presented && info.flyout)
        presented = PresentFlyoutFrame(info, t);
    else if (!presented)
    {
        const double travel = info.slideDistance * (1.0 - WinUIEase(t));
        const float offset = static_cast<float>(info.iDropDir == MNA_UP ? travel : -travel);
        presented = info.material->Present(offset, MenuOpeningAlpha(t));
    }
    if (presented)
    {
        info.openingSettled = t >= 1.0;
        presented = PresentMenuShadow(info, progress);
    }
    if (!presented)
        ResetMNAnimateInfo();
}

// ============================================================
//  Subclasse da janela de menu
// ============================================================

static bool FindSubmenuParentItem(HWND submenuWindow, HMENU submenu, RECT& itemRect)
{
    bool found = false;
    const DWORD threadId = GetCurrentThreadId();
    HWND popup = nullptr;
    while ((popup = FindWindowExW(nullptr, popup, MENUCLASS, nullptr)) != nullptr)
    {
        if (popup == submenuWindow || !IsWindowVisible(popup) ||
            GetWindowThreadProcessId(popup, nullptr) != threadId)
            continue;

        const auto menu = reinterpret_cast<HMENU>(SendMessageW(popup, MN_GETHMENU, 0, 0));
        const int count = GetMenuItemCount(menu);
        for (int index = 0; index < count; ++index)
        {
            MENUITEMINFOW item{sizeof(item)};
            item.fMask = MIIM_SUBMENU | MIIM_STATE;
            RECT candidate{};
            if (!GetMenuItemInfoW(menu, index, TRUE, &item) || item.hSubMenu != submenu ||
                !GetMenuItemRect(popup, menu, index, &candidate) || IsRectEmpty(&candidate))
                continue;
            // O mesmo HMENU pode estar associado a mais de um item.
            if (item.fState & MFS_HILITE)
            {
                itemRect = candidate;
                return true;
            }
            if (!found)
            {
                itemRect = candidate;
                found = true;
            }
        }
    }
    return found;
}

static bool SubmenuOpensUpward(HWND hwnd, HMENU submenu, const WINDOWPOS& bounds)
{
    RECT parentItem{}, firstItem{};
    if (!FindSubmenuParentItem(hwnd, submenu, parentItem) ||
        !GetMenuItemRect(hwnd, submenu, 0, &firstItem) || IsRectEmpty(&firstItem))
        return false;

    // Compara as linhas para descontar a moldura do popup.
    const int tolerance = static_cast<int>(std::ceil(MenuDpiScale(hwnd)));
    const int upwardShift = parentItem.top - firstItem.top;
    if (upwardShift <= tolerance)
        return false;

    const RECT popup{bounds.x, bounds.y, bounds.x + bounds.cx, bounds.y + bounds.cy};
    MONITORINFO monitor{sizeof(monitor)};
    // Confirma que o alinhamento pelo topo faria o popup ultrapassar a área útil.
    return GetMonitorInfoW(MonitorFromRect(&popup, MONITOR_DEFAULTTONEAREST), &monitor) &&
           popup.bottom + upwardShift > monitor.rcWork.bottom - tolerance;
}

static bool MenuMatchesAnimationBounds(HWND hwnd)
{
    const auto& info = g_mnAnimInfo;
    // O fade layered desloca o próprio popup na vertical.
    const int travel = info.presentation == MenuPresentation::LayeredFade
        ? static_cast<int>(std::ceil(info.slideDistance)) : 0;
    RECT bounds{};
    return GetWindowRect(hwnd, &bounds) &&
           bounds.left == info.origin.x && std::abs(bounds.top - info.origin.y) <= travel &&
           bounds.right - bounds.left == info.cxAni && bounds.bottom - bounds.top == info.cyAni;
}

// Distância máxima entre o ponto de abertura e o clique num menu de contexto.
static constexpr float kContextAnchorToleranceDip = 2.0f;

// O app pode ler o cursor entre o clique e o TrackPopupMenu: vale qualquer
// ponto por onde o cursor passou desde a mensagem que pediu o menu.
static bool CursorPassedAnchor(const MenuInvocation& invocation, LONG tolerance)
{
    POINT physical{};
    if (!GetPhysicalCursorPos(&physical))
        return false;
    // A busca exige um ponto do histórico, que pode diferir 1 px do cursor
    // depois de movimentos absolutos.
    static constexpr int kOffsets[] = {0, 1, -1};
    MOUSEMOVEPOINT history[64];
    int count = -1;
    for (int dy : kOffsets)
        for (int dx : kOffsets)
        {
            if (count >= 0)
                break;
            MOUSEMOVEPOINT current{(physical.x + dx) & 0xFFFF, (physical.y + dy) & 0xFFFF};
            count = GetMouseMovePointsEx(sizeof(current), &current, history, ARRAYSIZE(history),
                                         GMMP_USE_DISPLAY_POINTS);
        }
    for (int i = 0; i < count; ++i)
    {
        if (static_cast<LONG>(history[i].time - static_cast<DWORD>(invocation.messageTime)) < 0)
            continue;
        // Monitores à esquerda ou acima do principal chegam com 65536 somado.
        // O histórico já vem nas coordenadas da thread, como o ponto de abertura.
        const POINT point{history[i].x > 32767 ? history[i].x - 65536 : history[i].x,
                          history[i].y > 32767 ? history[i].y - 65536 : history[i].y};
        if (std::abs(point.x - invocation.anchor.x) <= tolerance &&
            std::abs(point.y - invocation.anchor.y) <= tolerance)
            return true;
    }
    return false;
}

// No modo CommandBarFlyout, só os menus de contexto fazem o fade, como no
// Explorador; os de barras de menu e de botões deslizam como o MenuFlyout.
static bool IsContextMenuOpening(HWND hwnd)
{
    if (g_contextMenuSource)
        return true;
    const auto& invocation = g_menuInvocation;
    if (!invocation.root || invocation.excludesRect)
        return false;
    // Sem a mensagem de origem, como no tray, vale o menu aberto no ponto do clique.
    const LONG tolerance = std::lround(kContextAnchorToleranceDip * MenuDpiScale(hwnd));
    const auto atAnchor = [&](POINT point) {
        return std::abs(point.x - invocation.anchor.x) <= tolerance &&
               std::abs(point.y - invocation.anchor.y) <= tolerance;
    };
    return atAnchor(invocation.messagePos) || atAnchor(invocation.cursorPos) ||
           CursorPassedAnchor(invocation, tolerance);
}

// Um quadro do fade layered: alfa e deslocamento do próprio popup, sem repintura.
static void StepLayeredFade()
{
    auto& info = g_mnAnimInfo;
    const HWND hwnd = info.hwndAni;
    const double t = std::min<double>(g_animProgress.load(std::memory_order_acquire), 1.0);
    if (info.slideDistance > 0.0)
    {
        // WinUI "Entrada Direta", como o deslize, com o fade na fração inicial.
        const double travel = info.slideDistance * (1.0 - WinUIEase(t));
        const double offset = info.flyout ? FlyoutOffset(info, t) : info.iDropDir == MNA_UP ? travel : -travel;
        const int y = info.origin.y + static_cast<int>(std::lround(offset));
        SetWindowPos(hwnd, nullptr, info.origin.x, y, 0, 0,
                     SWP_NOSIZE | SWP_NOZORDER | SWP_NOOWNERZORDER | SWP_NOACTIVATE);
        if (info.hwndAni != hwnd)
            return;
    }
    // Sem deslocamento, o fade do CommandBarFlyout é linear do início ao fim.
    const BYTE alpha = info.flyout ? FlyoutAlpha(t)
                       : info.slideDistance > 0.0 ? MenuOpeningAlpha(t) : static_cast<BYTE>(t * 255.0);
    if (!SetLayeredWindowAttributes(hwnd, 0, alpha, LWA_ALPHA))
        ResetMNAnimateInfo();
    else if (t >= 1.0)
        MNAnimateExit(true);
}

// A espera acontece fora da thread de UI. O evento também libera
// imediatamente a espera quando o popup é fechado ou cancelado.
static bool StartAnimationThread(HWND hwnd, double openingDuration)
{
    g_animProgress.store(0.0f, std::memory_order_relaxed);
    const bool layeredFade = g_mnAnimInfo.presentation == MenuPresentation::LayeredFade;
    double totalDuration = openingDuration;
    g_mnAnimInfo.openingEndProgress = 1.0;
    BOOL dropShadow = FALSE;
    if (!layeredFade && g_mnAnimInfo.cornerPreference != DWMWCP_DONOTROUND &&
        SystemParametersInfoW(SPI_GETDROPSHADOW, 0, &dropShadow, 0) && dropShadow)
    {
        // A sombra do Flyout entra com o cartão, sem a fase depois do recorte.
        if (g_mnAnimInfo.flyout)
            g_mnAnimInfo.flyoutShadow = true;
        else
        {
            totalDuration += kShadowFadeDurationMs;
            g_mnAnimInfo.openingEndProgress = openingDuration / totalDuration;
        }
    }
    g_animStopEvent = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    if (!g_animStopEvent)
        return false;
    g_fMenuAnimating = true;
    RegisterWindowsHooks();
    try
    {
        g_handoffState.store(kHandoffPending, std::memory_order_relaxed);
        g_animThread = new std::thread(AnimThreadFunc,
            hwnd, totalDuration, std::chrono::steady_clock::now(),
            &g_animProgress, &g_handoffState, g_mnAnimInfo.material, g_animStopEvent, layeredFade);
    }
    catch (const std::exception&)
    {
        return false;
    }
    return true;
}

LRESULT CALLBACK MenuSubclassProc(
    HWND hwnd, UINT uMsg, WPARAM wParam, LPARAM lParam,
    UINT_PTR uIDSubclass, DWORD_PTR dwRefData)
{
    if (g_cleanupMenuMessage && uMsg == g_cleanupMenuMessage)
    {
        if (g_mnAnimInfo.hwndAni == hwnd)
            ResetMNAnimateInfo();
        else
            RestoreMenuWindow(hwnd);
        RemoveWindowSubclass(hwnd, MenuSubclassProc, uIDSubclass);
        return 0;
    }
    if (g_layeredFadeTickMessage && uMsg == g_layeredFadeTickMessage)
    {
        if (g_fMenuAnimating && g_mnAnimInfo.hwndAni == hwnd &&
            g_mnAnimInfo.presentation == MenuPresentation::LayeredFade)
            StepLayeredFade();
        return 0;
    }

    switch (uMsg)
    {
    // -----------------------------------------------------------------
    case WM_DESTROY:
    // -----------------------------------------------------------------
        if (g_uMenuDepth > 0) g_uMenuDepth--;

        // Ao navegar pela barra de menus via hover, o Windows destrói o popup
        // anterior antes de criar o novo. Só resetamos se for a janela animando.
        if (g_mnAnimInfo.hwndAni == hwnd)
            ResetMNAnimateInfo(true);
        else
            RestoreMenuWindow(hwnd, true);
        RemovePropW(hwnd, kMenuAccentProp);
        RemovePropW(hwnd, kMenuAccentTintProp);

        goto DWP;

    // -----------------------------------------------------------------
    case WM_WINDOWPOSCHANGING:
    // -----------------------------------------------------------------
    {
        LPWINDOWPOS pwpC = (LPWINDOWPOS)lParam;
        // Menus da barra e de contexto fecham com o fade do MenuFlyout.
        if (pwpC->flags & SWP_HIDEWINDOW)
        {
            StartMenuFadeOut(hwnd);
            HideOpeningCopy(hwnd);
            goto DWP;
        }
        if (!(pwpC->flags & SWP_SHOWWINDOW) || g_unloading.load(std::memory_order_acquire))
            goto DWP;
        if (!UIEffectsEnabled() || !MenuAnimationEnabled())
            goto DWP;

        PrepareMenuWindow(hwnd);
        goto DWP;
    }

    case kMenuSelectItemMessage:
    {
        if (g_mnAnimInfo.hwndAni != hwnd || !g_mnAnimInfo.hwndVisual)
            goto DWP;
        const HWND visual = g_mnAnimInfo.hwndVisual;
        const LRESULT result = DefSubclassProc(hwnd, uMsg, wParam, lParam);
        if (g_mnAnimInfo.hwndAni == hwnd && g_mnAnimInfo.hwndVisual == visual)
            g_mnAnimInfo.snapshotDirty = true;
        return result;
    }

    // -----------------------------------------------------------------
    case WM_PAINT:
    // -----------------------------------------------------------------
    {
        if (!g_fMenuAnimating || g_mnAnimInfo.hwndAni != hwnd || g_mnAnimInfo.capturingSnapshot)
            goto DWP;

        // Le o progresso atomico escrito pelo thread de animacao.
        // memory_order_acquire garante que vemos o valor mais recente
        // publicado com memory_order_release no thread.
        const double progress = g_animProgress.load(std::memory_order_acquire);
        const double t = std::min(progress / g_mnAnimInfo.openingEndProgress, 1.0);
        const bool fDone = progress >= 1.0;
        const bool openingDone = t >= 1.0;
        bool   fFrameFailed = false;

        // Os quadros do fade chegam por mensagem; o popup nativo continua pintando seus itens.
        if (g_mnAnimInfo.presentation == MenuPresentation::LayeredFade)
        {
            const LRESULT result = DefSubclassProc(hwnd, uMsg, wParam, lParam);
            if (fDone && g_mnAnimInfo.hwndAni == hwnd)
                MNAnimateExit(true);
            return result;
        }
        // A miniatura mostra a pintura nativa ao vivo; os quadros chegam pela
        // janela da cópia, para não repintar o popup a cada quadro.
        if (g_mnAnimInfo.presentation == MenuPresentation::Material)
            goto DWP;

        // Com a sombra completa, o popup nativo assume a pintura sob a cópia.
        if (fDone)
        {
            const LRESULT result = DefSubclassProc(hwnd, uMsg, wParam, lParam);
            if (g_mnAnimInfo.hwndAni != hwnd)
                return result;
            // Sem a fase da sombra, o deslize termina no mesmo tick que a animação.
            if (!g_mnAnimInfo.openingSettled &&
                !ApplyULWFrame(g_mnAnimInfo, 0, 0, g_mnAnimInfo.cyAni, 0.0, 255))
            {
                ResetMNAnimateInfo();
                return result;
            }
            g_mnAnimInfo.openingSettled = true;
            StepMenuHandoff();
            return result;
        }

        // WinUI "Entrada Direta": cubic-bezier(0, 0, 0, 1) — desaceleracao pura.
        const double travel = g_mnAnimInfo.slideDistance * (1.0 - WinUIEase(t));
        double cyFloat = g_mnAnimInfo.cyAni - travel;
        int    cyFull  = std::min((int)cyFloat, g_mnAnimInfo.cyAni);
        double frac    = (cyFull < g_mnAnimInfo.cyAni) ? (cyFloat - cyFull) : 0.0;

        const BYTE alpha = MenuOpeningAlpha(t);

        // O Win32 já atualizou a seleção. Recaptura no próximo quadro do
        // compositor, enquanto o fade da sombra segue seu próprio progresso.
        const bool refreshSnapshot = openingDone && !fDone && g_mnAnimInfo.snapshotDirty && g_mnAnimInfo.hwndVisual;
        if (refreshSnapshot)
        {
            const HWND visual = g_mnAnimInfo.hwndVisual;
            g_mnAnimInfo.snapshotDirty = false;
            g_mnAnimInfo.capturingSnapshot = true;
            std::memset(g_mnAnimInfo.pMenuBits, 0,
                        static_cast<size_t>(g_mnAnimInfo.cxAni) * g_mnAnimInfo.cyAni * sizeof(DWORD));
            SendMessageW(hwnd, WM_PRINT, reinterpret_cast<WPARAM>(g_mnAnimInfo.hdcAni),
                         PRF_CLIENT | PRF_NONCLIENT | PRF_ERASEBKGND);
            if (g_mnAnimInfo.hwndAni != hwnd || g_mnAnimInfo.hwndVisual != visual)
                goto DWP;
            g_mnAnimInfo.capturingSnapshot = false;
            if (!MenuMatchesAnimationBounds(hwnd))
            {
                ResetMNAnimateInfo();
                goto DWP;
            }
            PrepareULWSnapshot(g_mnAnimInfo);
        }

        PAINTSTRUCT ps;
        BeginPaint(hwnd, &ps);

        // Coordenadas de destino e offset na fonte.
        int y, yOff;
        if (g_mnAnimInfo.iDropDir & MNA_UP)
        {
            y    = g_mnAnimInfo.cyAni - cyFull;
            yOff = 0;
        }
        else
        {
            y    = 0;
            yOff = g_mnAnimInfo.cyAni - cyFull;
        }

        fFrameFailed = (!g_mnAnimInfo.openingSettled || refreshSnapshot) &&
                       !ApplyULWFrame(g_mnAnimInfo, y, yOff, cyFull, frac, alpha);
        if (!fFrameFailed)
        {
            g_mnAnimInfo.openingSettled = openingDone;
            fFrameFailed = !PresentMenuShadow(g_mnAnimInfo, progress);
        }

        EndPaint(hwnd, &ps);

        if (fFrameFailed)
            ResetMNAnimateInfo();

        return 0;
    }

    // -----------------------------------------------------------------
    case WM_WINDOWPOSCHANGED:
    // -----------------------------------------------------------------
    {
        LPWINDOWPOS pwp = (LPWINDOWPOS)lParam;
        if (g_mnAnimInfo.hwndAni == hwnd)
        {
            // A captura e o recorte têm tamanho fixo. Se o menu se mover
            // ou mudar de tamanho, entrega ao HWND nativo sem blitar a cópia antiga.
            // Se WM_PRINT estiver em andamento, a captura verifica os limites ao voltar.
            if (g_fMenuAnimating && !g_mnAnimInfo.capturingSnapshot && !MenuMatchesAnimationBounds(hwnd))
                ResetMNAnimateInfo();
            goto DWP;
        }
        if (!(pwp->flags & SWP_SHOWWINDOW))
            goto DWP;

        const auto preparation = reinterpret_cast<ULONG_PTR>(GetPropW(hwnd, kMenuPreparationProp));
        if (!preparation)
            goto DWP;
        if (g_unloading.load(std::memory_order_acquire) ||
            !UIEffectsEnabled() || !MenuAnimationEnabled())
        {
            RestoreMenuWindow(hwnd);
            goto DWP;
        }

        // Encerra animação anterior (ex: submenu abrindo durante animação do pai,
        // ou hover na barra antes que a animação anterior termine).
        MNAnimateCancel();

        g_uMenuDepth++;

        const auto menu = reinterpret_cast<HMENU>(dwRefData);
        const bool isRootMenu = g_menuInvocation.root
            ? menu == g_menuInvocation.root
            : g_uMenuDepth == 1;
        int iDropDir = MNA_DOWN;
        if (isRootMenu)
        {
            if (g_menuInvocation.root)
                iDropDir = (pwp->y >= g_menuInvocation.anchor.y - 4) ? MNA_DOWN : MNA_UP;
            else
            {
                // Menu raiz sem ponto de invocação, como os da barra de menus.
                POINT cursor{};
                if (GetCursorPos(&cursor) && cursor.y - pwp->y > pwp->cy / 2)
                    iDropDir = MNA_UP;
            }
        }
        else if (SubmenuOpensUpward(hwnd, menu, *pwp))
        {
            iDropDir = MNA_UP;
        }

        // -----------------------------------------------------------------
        //  Inicializa estado GDI da animação
        // -----------------------------------------------------------------
        g_mnAnimInfo.hwndAni           = hwnd;
        g_mnAnimInfo.iDropDir          = iDropDir;
        g_mnAnimInfo.origin            = {pwp->x, pwp->y};
        g_mnAnimInfo.cxAni             = pwp->cx;
        g_mnAnimInfo.cyAni             = pwp->cy;
        // ClosedRatio de MenuFlyout e MenuFlyoutSubItem, respectivamente.
        g_mnAnimInfo.slideDistance     = pwp->cy * (isRootMenu ? 0.5 : 0.67);
        g_mnAnimInfo.cornerPreference  = MenuCornerPreference(hwnd);
        g_mnAnimInfo.cornerRadius      = MenuCornerRadius(g_mnAnimInfo);
        GetCursorPos(&g_mnAnimInfo.ptInitialMousePos);

        {
            // O material já foi aplicado: os mods o definem até o primeiro WM_NCPAINT.
            const MenuMaterial material = ReadMenuMaterial(hwnd);
            const bool translucent = material.HasAccent() || material.HasMica() || material.HasSystemAcrylic();
            // A accent precisa do setter original para ser replicada atrás da miniatura.
            const bool canCompose = g_createSharedThumbnail && (!material.HasAccent() || g_setCompositionAttributeOrig);
            const bool fadeOnly = isRootMenu && g_bCommandBarFlyoutOpening.load(std::memory_order_relaxed) &&
                                  IsContextMenuOpening(hwnd);

            // O fade do próprio popup leva junto o material e a sombra do DWM.
            // Também cobre o acrílico do sistema, que uma cópia não reproduz.
            if (fadeOnly || material.HasSystemAcrylic() || (translucent && !canCompose))
            {
                g_mnAnimInfo.presentation = MenuPresentation::LayeredFade;
                // Sem cópia, o deslize vira um pequeno deslocamento do próprio popup.
                g_mnAnimInfo.slideDistance = fadeOnly ? 0.0 : kLayeredFadeTravelDip * MenuDpiScale(hwnd);
                if (!PrepareLayeredFade(hwnd))
                {
                    ResetMNAnimateInfo();
                    goto DWP;
                }
                goto StartAnimationClock;
            }

            // A miniatura traz a pintura nativa e o que o DWM desenha no popup, como
            // a borda definida por DWMWA_BORDER_COLOR, que uma captura WM_PRINT não tem.
            if (canCompose)
            {
                g_mnAnimInfo.presentation = MenuPresentation::Material;
                // Deixa o mod de transparência pintar o buffer real, inclusive o alfa dos ícones.
                RedrawWindow(hwnd, nullptr, nullptr, RDW_ERASE | RDW_INVALIDATE | RDW_UPDATENOW | RDW_FRAME);
                if (g_mnAnimInfo.hwndAni != hwnd)
                    goto DWP;
                std::unique_ptr<MaterialPresentation> visual(CreateMaterialPresentation(g_mnAnimInfo, *pwp, material));
                if (g_mnAnimInfo.hwndAni != hwnd)
                    goto DWP;
                if (!visual)
                {
                    ResetMNAnimateInfo();
                    goto DWP;
                }
                g_mnAnimInfo.material = visual.release();
                goto StartAnimationClock;
            }
        }

        g_mnAnimInfo.presentation      = MenuPresentation::Snapshot;
        g_mnAnimInfo.hdcWndAni         = GetDCEx(hwnd, NULL, DCX_WINDOW | DCX_USESTYLE);
        g_mnAnimInfo.hdcAni            = CreateCompatibleDC(g_mnAnimInfo.hdcWndAni);
        g_mnAnimInfo.hbmAni            = CreateMenuDib(g_mnAnimInfo.hdcWndAni, pwp->cx, pwp->cy,
                                                       &g_mnAnimInfo.pMenuBits);
        g_mnAnimInfo.hdcFrame          = CreateCompatibleDC(g_mnAnimInfo.hdcWndAni);
        if (g_mnAnimInfo.hdcFrame)
        {
            g_mnAnimInfo.hbmFrame = CreateMenuDib(g_mnAnimInfo.hdcFrame, pwp->cx, pwp->cy,
                                                 &g_mnAnimInfo.pFrameBits);
            if (g_mnAnimInfo.hbmFrame)
                g_mnAnimInfo.hOldBmpFrame = SelectObject(g_mnAnimInfo.hdcFrame, g_mnAnimInfo.hbmFrame);
        }

        // Verifica falha de alocação GDI (OOM extremo) antes de SelectObject.
        if (!g_mnAnimInfo.hdcWndAni || !g_mnAnimInfo.hdcAni || !g_mnAnimInfo.hbmAni ||
            !g_mnAnimInfo.pMenuBits || !g_mnAnimInfo.hdcFrame || !g_mnAnimInfo.hOldBmpFrame ||
            !g_mnAnimInfo.pFrameBits)
        {
            ResetMNAnimateInfo();
            goto DWP;
        }

        // Captura o menu no estado totalmente renderizado (fonte da animação).
        g_mnAnimInfo.hOldBmp = SelectObject(g_mnAnimInfo.hdcAni, g_mnAnimInfo.hbmAni);
        if (!g_mnAnimInfo.hOldBmp)
        {
            ResetMNAnimateInfo();
            goto DWP;
        }
        SendMessageW(hwnd, WM_PRINT, (WPARAM)g_mnAnimInfo.hdcAni,
            PRF_CLIENT | PRF_NONCLIENT | PRF_ERASEBKGND);
        if (g_mnAnimInfo.hwndAni != hwnd)
            goto DWP;

        {
            PrepareULWSnapshot(g_mnAnimInfo);

            // O popup visual precisa ficar fora da cadeia de ownership do menu
            // oculto. O modo layered + transparente deixa a entrada passar.
            g_mnAnimInfo.hwndVisual = CreateAnimationPopup(*pwp, WS_EX_LAYERED);

            const int y = iDropDir == MNA_UP ? pwp->cy : 0;
            if (!g_mnAnimInfo.hwndVisual || !ApplyULWFrame(g_mnAnimInfo, y, pwp->cy - y, 0, 0.0, 0))
            {
                ResetMNAnimateInfo();
                goto DWP;
            }
            ShowWindow(g_mnAnimInfo.hwndVisual, SW_SHOWNOACTIVATE);
        }

    StartAnimationClock:
        if (!MenuMatchesAnimationBounds(hwnd))
        {
            ResetMNAnimateInfo();
            goto DWP;
        }

        {
            // ControlFasterAnimationDuration do OpeningOpacityStoryboard no fade
            // sem deslocamento; o deslocamento segue a duração do deslize.
            const double openingDuration =
                g_mnAnimInfo.presentation == MenuPresentation::LayeredFade && g_mnAnimInfo.slideDistance == 0.0
                    ? kLayeredFadeDurationMs : g_dAnimDuration.load(std::memory_order_relaxed);
            if (!StartAnimationThread(hwnd, openingDuration))
                ResetMNAnimateInfo();
        }
        goto DWP;
    }

    case WM_NCDESTROY:
        RemoveWindowSubclass(hwnd, MenuSubclassProc, uIDSubclass);
        goto DWP;

    default:
        goto DWP;
    }

DWP:
    return DefSubclassProc(hwnd, uMsg, wParam, lParam);
}

// ============================================================
//  Hooks de DefWindowProc / DefDlgProc / etc.
//  — interceptam WM_UAHINITMENU para instalar a subclasse do menu
//
//  WM_UAHINITMENU (0x0093) é uma mensagem UAH (User API Hook) interna
//  enviada à janela proprietária imediatamente antes de cada popup ser
//  exibido — inclusive durante navegação hover na barra de menus.
//  Neste ponto a janela do menu já existe e FindWindowExW localiza o
//  HWND de forma confiável.
// ============================================================

static void InstallShellPopupSubclass(HWND hwnd);
static void PrepareReusedShellPopup(HWND hwnd);

static void SlideAnimWndProc(HWND hwnd, UINT uMsg, WPARAM wParam, LPARAM lParam)
{
    // Os popups do shell repassam o WM_NCCREATE ao DefWindowProc, antes do show.
    if (uMsg == WM_NCCREATE)
    {
        if (!g_unloading.load(std::memory_order_acquire))
            InstallShellPopupSubclass(hwnd);
        return;
    }
    // Um popup criado antes do mod carregar é reaproveitado sem novo WM_NCCREATE.
    if (uMsg == WM_WINDOWPOSCHANGING && (reinterpret_cast<const WINDOWPOS*>(lParam)->flags & SWP_SHOWWINDOW))
    {
        if (!g_unloading.load(std::memory_order_acquire))
            PrepareReusedShellPopup(hwnd);
        return;
    }
    if (uMsg != WM_UAHINITMENU || g_unloading.load(std::memory_order_acquire))
        return;

    if (!UIEffectsEnabled() || !MenuAnimationEnabled())
        return;

    PUAHMENU puim = (PUAHMENU)lParam;
    if (!(puim->dwFlags & MFISPOPUP))
        return;

    // Localiza o HWND da janela de menu que exibe este HMENU.
    // SetWindowSubclass é idempotente para o mesmo (hwnd, uIDSubclass):
    // chamá-lo novamente apenas atualiza os dados, sem duplicar o hook.
    HWND hwndMenu = NULL;
    while ((hwndMenu = FindWindowExW(NULL, hwndMenu, MENUCLASS, nullptr)) != NULL)
    {
        if (GetWindowThreadProcessId(hwndMenu, nullptr) != GetCurrentThreadId())
            continue;
        HMENU hm = (HMENU)SendMessageW(hwndMenu, MN_GETHMENU, 0, 0);
        if (hm == puim->hmenu)
            break;
    }

    if (hwndMenu)
    {
        AcquireSRWLockShared(&g_menuSubclassLock);
        if (!g_unloading.load(std::memory_order_relaxed))
            SetWindowSubclass(hwndMenu, MenuSubclassProc, 0, (DWORD_PTR)puim->hmenu);
        ReleaseSRWLockShared(&g_menuSubclassLock);
    }
}

// Mensagens em que o DefWindowProc gera ou repassa o WM_CONTEXTMENU:
// clique direito, Shift+F10 e o próprio WM_CONTEXTMENU subindo ao pai.
static bool GeneratesContextMenu(UINT uMsg, WPARAM wParam)
{
    switch (uMsg)
    {
    case WM_CONTEXTMENU:
    case WM_RBUTTONUP:
    case WM_NCRBUTTONUP:
        return true;
    case WM_KEYDOWN:
    case WM_SYSKEYDOWN:
        return wParam == VK_F10;
    default:
        return false;
    }
}

#define DWP_HOOK_(name, defArgs, callArgs)               \
LRESULT (CALLBACK *name##_orig) defArgs;                 \
LRESULT CALLBACK   name##_hook  defArgs                  \
{                                                         \
    SlideAnimWndProc(hWnd, uMsg, wParam, lParam);        \
    if (!GeneratesContextMenu(uMsg, wParam))             \
        return name##_orig callArgs;                     \
    ++g_contextMenuSource;                               \
    const auto restore = ScopeExit([] { --g_contextMenuSource; }); \
    return name##_orig callArgs;                         \
}

#define DWP_HOOK(name, defArgs, callArgs)  \
    DWP_HOOK_(name##A, defArgs, callArgs)  \
    DWP_HOOK_(name##W, defArgs, callArgs)

DWP_HOOK(DefWindowProc,
    (HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam),
    (hWnd, uMsg, wParam, lParam))
DWP_HOOK(DefFrameProc,
    (HWND hWnd, HWND hWndMDIClient, UINT uMsg, WPARAM wParam, LPARAM lParam),
    (hWnd, hWndMDIClient, uMsg, wParam, lParam))
DWP_HOOK(DefMDIChildProc,
    (HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam),
    (hWnd, uMsg, wParam, lParam))
DWP_HOOK(DefDlgProc,
    (HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam),
    (hWnd, uMsg, wParam, lParam))

// ============================================================
//  Hooks de TrackPopupMenu / TrackPopupMenuEx
//  — registram o ponto de invocação para detecção de direção
// ============================================================

using TrackPopupMenu_t   = decltype(&TrackPopupMenu);
using TrackPopupMenuEx_t = decltype(&TrackPopupMenuEx);

TrackPopupMenu_t   TrackPopupMenu_orig;
TrackPopupMenuEx_t TrackPopupMenuEx_orig;

static MenuInvocation RecordMenuInvocation(HMENU menu, int x, int y, bool excludesRect)
{
    MenuInvocation invocation{menu, {x, y}, excludesRect};
    const DWORD messagePos = GetMessagePos();
    invocation.messagePos = {static_cast<short>(LOWORD(messagePos)), static_cast<short>(HIWORD(messagePos))};
    if (!GetCursorPos(&invocation.cursorPos))
        invocation.cursorPos = invocation.messagePos;
    invocation.messageTime = GetMessageTime();
    return invocation;
}

BOOL WINAPI TrackPopupMenu_hook(
    HMENU hMenu, UINT uFlags, int x, int y,
    int nReserved, HWND hWnd, const RECT *prcRect)
{
    const auto previous = g_menuInvocation;
    g_menuInvocation = RecordMenuInvocation(hMenu, x, y, false);
    const auto restore = ScopeExit([&] { g_menuInvocation = previous; });
    return TrackPopupMenu_orig(hMenu, uFlags, x, y, nReserved, hWnd, prcRect);
}

BOOL WINAPI TrackPopupMenuEx_hook(
    HMENU hMenu, UINT uFlags, int x, int y, HWND hwnd, LPTPMPARAMS lptpm)
{
    // Botões e toolbars passam o próprio retângulo para o menu não cobri-lo.
    const bool excludesRect = lptpm && lptpm->cbSize >= sizeof(TPMPARAMS) && !IsRectEmpty(&lptpm->rcExclude);
    const auto previous = g_menuInvocation;
    g_menuInvocation = RecordMenuInvocation(hMenu, x, y, excludesRect);
    const auto restore = ScopeExit([&] { g_menuInvocation = previous; });
    return TrackPopupMenuEx_orig(hMenu, uFlags, x, y, hwnd, lptpm);
}

// A tecla Menu posta o WM_CONTEXTMENU na fila, fora de qualquer DefWindowProc.
#define DISPATCH_HOOK(name)                                                  \
LRESULT (WINAPI *name##_orig)(const MSG*);                                   \
LRESULT WINAPI name##_hook(const MSG* msg)                                   \
{                                                                            \
    if (!msg || msg->message != WM_CONTEXTMENU)                              \
        return name##_orig(msg);                                             \
    ++g_contextMenuSource;                                                   \
    const auto restore = ScopeExit([] { --g_contextMenuSource; });     \
    return name##_orig(msg);                                                 \
}

DISPATCH_HOOK(DispatchMessageA)
DISPATCH_HOOK(DispatchMessageW)

// ============================================================
//  Hook AnimateWindow — abertura das listas de ComboBox no estilo WinUI
// ============================================================
//
//  O Windows mostra ComboLBox e Auto-Suggest Dropdown pelo slide do
//  AnimateWindow. O hook mostra a lista oculta pelo cloak e anima uma cópia
//  por miniatura, como os menus, com a geometria da SplitOpenThemeAnimation
//  do ComboBox do WinUI.

using AnimateWindow_t = BOOL(WINAPI*)(HWND, DWORD, DWORD);
AnimateWindow_t AnimateWindow_orig;

// Atom cache: evita GetClassNameW em janelas que nao sao ComboLBox.
static std::atomic<ATOM> g_awAtomComboLBox{0};
static std::atomic<ATOM> g_awAtomAutoSuggest{0};

static bool IsComboPopup(HWND hwnd)
{
    ATOM cls = (ATOM)GetClassLongW(hwnd, GCW_ATOM);
    if (!cls) return false;
    if (cls == g_awAtomComboLBox.load(std::memory_order_relaxed))   return true;
    if (cls == g_awAtomAutoSuggest.load(std::memory_order_relaxed)) return true;
    WCHAR name[32] = {};
    GetClassNameW(hwnd, name, ARRAYSIZE(name));
    if (_wcsicmp(name, L"ComboLBox") == 0)
        { g_awAtomComboLBox.store(cls, std::memory_order_relaxed); return true; }
    if (_wcsicmp(name, L"Auto-Suggest Dropdown") == 0)
        { g_awAtomAutoSuggest.store(cls, std::memory_order_relaxed); return true; }
    return false;
}

// SplitOpenThemeAnimation::s_OpenDuration, o tempo de abertura do ComboBox do WinUI.
static constexpr double kComboOpenDurationMs = 250.0;
// Marca os popups com a subclasse, para o unload devolvê-los.
static constexpr wchar_t kPopupSubclassProp[] = L"Windhawk.WinUIContextMenuAnimation.ComboList";

// Popups animados fora dos menus; o tipo vai no dado da subclasse.
enum PopupKind : DWORD_PTR
{
    kComboListPopup,   // Lista de ComboBox ou Auto-Suggest, aberta pelo AnimateWindow.
    kShellDropDown,    // Lista das setas da barra de endereço: desliza como um menu.
    kViewSlider,       // Seletor de modo de exibição: a faixa do ComboBox, a partir do meio.
    kDateCalendar,     // Calendário do DateTimePicker: o Flyout do CalendarDatePicker.
    kNotAnimatedPopup,
};

static bool IsCommonControlsModule(HMODULE module)
{
    WCHAR path[MAX_PATH];
    const DWORD length = GetModuleFileNameW(module, path, ARRAYSIZE(path));
    if (!length || length >= ARRAYSIZE(path))
        return false;
    const WCHAR* name = wcsrchr(path, L'\\');
    return _wcsicmp(name ? name + 1 : path, L"comctl32.dll") == 0;
}

// DropDown e ViewControlClass são popups do shell com o tema dos menus; o
// comctl32 v6 registra outro DropDown para o calendário do DateTimePicker.
// O nome DropDown é genérico; só valem as classes registradas pelo Windows.
static PopupKind ShellPopupKind(HWND hwnd)
{
    WCHAR name[24] = {};
    if (!GetClassNameW(hwnd, name, ARRAYSIZE(name)))
        return kNotAnimatedPopup;
    PopupKind kind;
    if (_wcsicmp(name, L"DropDown") == 0)
        kind = kShellDropDown;
    else if (_wcsicmp(name, L"ViewControlClass") == 0)
        kind = kViewSlider;
    else
        return kNotAnimatedPopup;
    const auto module = reinterpret_cast<HMODULE>(GetClassLongPtrW(hwnd, GCLP_HMODULE));
    if (!module)
        return kNotAnimatedPopup;
    if (module == GetModuleHandleW(L"shell32.dll") || module == GetModuleHandleW(L"explorerframe.dll"))
        return kind;
    return kind == kShellDropDown && IsCommonControlsModule(module) ? kDateCalendar : kNotAnimatedPopup;
}

static bool IsShellPopup(HWND hwnd)
{
    return ShellPopupKind(hwnd) != kNotAnimatedPopup;
}

// O DropDown segue os menus; o seletor de exibição e o calendário, a opção das comboboxes.
static bool ShellPopupAnimates(PopupKind kind)
{
    if (!g_createSharedThumbnail || g_unloading.load(std::memory_order_acquire) || !UIEffectsEnabled())
        return false;
    if (kind == kShellDropDown)
        return MenuAnimationEnabled();
    return (kind == kViewSlider || kind == kDateCalendar) && g_bComboEnabled.load(std::memory_order_relaxed);
}

static bool PopupFadesOut(PopupKind kind)
{
    if (kind != kComboListPopup)
        return ShellPopupAnimates(kind);
    return g_bComboEnabled.load(std::memory_order_relaxed) && UIEffectsEnabled();
}

// Os popups nativos têm cantos retos; o Modernizer pede o arredondamento ao DWM.
static DWM_WINDOW_CORNER_PREFERENCE ComboCornerPreference(HWND hwnd)
{
    DWM_WINDOW_CORNER_PREFERENCE preference{};
    if (SUCCEEDED(DwmGetWindowAttribute(hwnd, DWMWA_WINDOW_CORNER_PREFERENCE, &preference, sizeof(preference))) &&
        preference != DWMWCP_DEFAULT)
        return preference;
    return DWMWCP_DONOTROUND;
}

enum class PopupMotion
{
    MenuSlide,  // Desliza dentro do próprio recorte, como um menu raiz.
    Split,      // Faixa da SplitOpenThemeAnimation, a partir de splitOffset.
    Flyout,     // PopupThemeTransition: o cartão inteiro desliza, sem recorte.
};

// Anima o popup já visível e oculto pelo cloak.
static void StartPopupAnimation(HWND hwnd, const RECT& bounds, int dropDir, PopupMotion motion, float splitOffset,
                                double duration, float splitClosedRatio = 0.0f)
{
    auto& info = g_mnAnimInfo;
    info.hwndAni = hwnd;
    info.iDropDir = dropDir;
    info.origin = {bounds.left, bounds.top};
    info.cxAni = bounds.right - bounds.left;
    info.cyAni = bounds.bottom - bounds.top;
    info.split = motion == PopupMotion::Split;
    info.flyout = motion == PopupMotion::Flyout;
    info.splitOffset = splitOffset;
    info.splitClosedRatio = splitClosedRatio;
    // No menu raiz, o ClosedRatio do MenuFlyout.
    info.slideDistance = info.split    ? 0.0
                         : info.flyout ? kFlyoutEntranceOffsetDip * MenuDpiScale(hwnd)
                                       : info.cyAni * 0.5;
    info.cornerPreference = ComboCornerPreference(hwnd);
    info.cornerRadius = MenuCornerRadius(info);
    GetCursorPos(&info.ptInitialMousePos);

    const MenuMaterial material = ReadMenuMaterial(hwnd);
    if (material.HasSystemAcrylic() || (material.HasAccent() && !g_setCompositionAttributeOrig))
    {
        // Sem cópia, como nos menus: fade do próprio popup com um pequeno
        // deslocamento. O Flyout, que não recorta, mantém o seu.
        info.presentation = MenuPresentation::LayeredFade;
        info.split = false;
        if (!info.flyout)
            info.slideDistance = kLayeredFadeTravelDip * MenuDpiScale(hwnd);
        if (!PrepareLayeredFade(hwnd))
        {
            ResetMNAnimateInfo();
            return;
        }
    }
    else
    {
        info.presentation = MenuPresentation::Material;
        RedrawWindow(hwnd, nullptr, nullptr, RDW_ERASE | RDW_INVALIDATE | RDW_UPDATENOW | RDW_FRAME);
        if (info.hwndAni != hwnd)
            return;
        const WINDOWPOS pos{hwnd, nullptr, bounds.left, bounds.top, info.cxAni, info.cyAni, 0};
        MaterialPresentation* visual = CreateMaterialPresentation(info, pos, material);
        if (info.hwndAni != hwnd)
        {
            delete visual;
            return;
        }
        if (!visual)
        {
            ResetMNAnimateInfo();
            return;
        }
        info.material = visual;
    }

    if (!MenuMatchesAnimationBounds(hwnd) || !StartAnimationThread(hwnd, duration))
        ResetMNAnimateInfo();
}

// O Flyout do CalendarDatePicker abre abaixo da caixa e, sem espaço, acima.
// O DateTimePicker mantém o foco com o calendário aberto.
static bool CalendarOpensDownward(const RECT& bounds, POINT cursor)
{
    const HWND picker = GetFocus();
    WCHAR name[24] = {};
    RECT box{};
    if (picker && GetClassNameW(picker, name, ARRAYSIZE(name)) && _wcsicmp(name, L"SysDateTimePick32") == 0 &&
        GetWindowRect(picker, &box))
        return bounds.top >= (box.top + box.bottom) / 2;
    return cursor.y <= bounds.top + (bounds.bottom - bounds.top) / 2;
}

// Os popups do shell são criados visíveis. A escolha espera a mensagem postada
// no fim do show: o Modernizer pode aplicar o material só depois da criação.
static void StartShellPopup(HWND hwnd, PopupKind kind)
{
    RECT bounds{};
    const auto preparation = reinterpret_cast<ULONG_PTR>(GetPropW(hwnd, kMenuPreparationProp));
    if (!(preparation & kMenuCloaked) || (g_fMenuAnimating && g_mnAnimInfo.hwndAni == hwnd))
        return;
    // O DropDown do comctl32 só é o calendário com o SysMonthCal32, criado antes do show.
    if (!ShellPopupAnimates(kind) || !IsWindowVisible(hwnd) || !GetWindowRect(hwnd, &bounds) ||
        IsRectEmpty(&bounds) || (kind == kDateCalendar && !FindWindowExW(hwnd, nullptr, L"SysMonthCal32", nullptr)))
    {
        RestoreMenuWindow(hwnd);
        return;
    }
    MNAnimateCancel();

    POINT cursor{};
    GetCursorPos(&cursor);
    const LONG height = bounds.bottom - bounds.top;
    const LONG middle = bounds.top + height / 2;
    if (kind == kViewSlider)
    {
        // O seletor abre sobre o botão, quase centrado nele; a faixa nasce no
        // meio e começa menor que a metade da lista da combobox.
        constexpr float kViewSliderClosedRatio = 0.4f;
        const DWORD custom = g_uComboAnimDuration.load(std::memory_order_relaxed);
        StartPopupAnimation(hwnd, bounds, MNA_DOWN, PopupMotion::Split, 0.0f, custom ? custom : kComboOpenDurationMs,
                            kViewSliderClosedRatio);
        return;
    }
    if (kind == kDateCalendar)
    {
        StartPopupAnimation(hwnd, bounds, CalendarOpensDownward(bounds, cursor) ? MNA_DOWN : MNA_UP,
                            PopupMotion::Flyout, 0.0f, kFlyoutOpenDurationMs);
        return;
    }
    // Abaixo do ponto de abertura, desliza para baixo; acima, para cima.
    StartPopupAnimation(hwnd, bounds, cursor.y > middle ? MNA_UP : MNA_DOWN, PopupMotion::MenuSlide, 0.0f,
                        g_dAnimDuration.load(std::memory_order_relaxed));
}

// LBCB_STARTTRACK: a combobox põe a lista para acompanhar o ponteiro.
static constexpr UINT kComboListStartTrack = 0x01AE;

// A lista aberta sobre a caixa enquanto o botão que a abriu segue pressionado.
thread_local HWND g_comboOpeningPress = nullptr;

static LRESULT CALLBACK PopupSubclass(HWND hwnd, UINT uMsg, WPARAM wParam, LPARAM lParam,
                                      UINT_PTR id, DWORD_PTR refData)
{
    const auto kind = static_cast<PopupKind>(refData);
    if (g_comboOpeningPress == hwnd)
    {
        // Com a lista sob o cursor, a combobox repassa a ela o clique que a abriu,
        // ao mostrá-la ou no movimento seguinte. Na posição nativa, a lista só
        // passa a acompanhar o ponteiro, sem clique; sobre o item, ele apareceria
        // como pressionado. O WinUI abre a lista ao soltar o botão.
        if (uMsg == WM_LBUTTONDOWN)
            return DefSubclassProc(hwnd, kComboListStartTrack, FALSE, 0);
        if (uMsg == WM_LBUTTONUP || uMsg == kComboListStartTrack || uMsg == WM_NCDESTROY ||
            (uMsg == WM_MOUSEMOVE && !(wParam & MK_LBUTTON)) ||
            (uMsg == WM_WINDOWPOSCHANGING && (reinterpret_cast<const WINDOWPOS*>(lParam)->flags & SWP_HIDEWINDOW)))
            g_comboOpeningPress = nullptr;
    }
    if (g_cleanupMenuMessage && uMsg == g_cleanupMenuMessage)
    {
        if (g_mnAnimInfo.hwndAni == hwnd)
            ResetMNAnimateInfo();
        else
            RestoreMenuWindow(hwnd);
        RemovePropW(hwnd, kPopupSubclassProp);
        RemoveWindowSubclass(hwnd, PopupSubclass, id);
        return 0;
    }
    if (g_layeredFadeTickMessage && uMsg == g_layeredFadeTickMessage)
    {
        if (g_fMenuAnimating && g_mnAnimInfo.hwndAni == hwnd &&
            g_mnAnimInfo.presentation == MenuPresentation::LayeredFade)
            StepLayeredFade();
        return 0;
    }
    if (g_popupStartMessage && uMsg == g_popupStartMessage)
    {
        if (kind != kComboListPopup)
            StartShellPopup(hwnd, kind);
        return 0;
    }
    switch (uMsg)
    {
    case WM_WINDOWPOSCHANGING:
    {
        // Oculto antes do primeiro show, como os menus: mostrado antes do
        // cloak, o popup levaria o material para a miniatura.
        const auto* pos = reinterpret_cast<const WINDOWPOS*>(lParam);
        if (kind != kComboListPopup && (pos->flags & SWP_SHOWWINDOW) && ShellPopupAnimates(kind))
            PrepareMenuWindow(hwnd);
        // Fecham com o fade de 83 ms dos menus e do Flyout.
        if ((pos->flags & SWP_HIDEWINDOW) && PopupFadesOut(kind))
            StartPopupFadeOut(hwnd, ComboCornerPreference(hwnd));
        if (pos->flags & SWP_HIDEWINDOW)
            HideOpeningCopy(hwnd);
        break;
    }
    case WM_WINDOWPOSCHANGED:
    {
        const auto* pos = reinterpret_cast<const WINDOWPOS*>(lParam);
        const bool changedDuringOpening = g_fMenuAnimating && g_mnAnimInfo.hwndAni == hwnd &&
                                          ((pos->flags & SWP_HIDEWINDOW) || !MenuMatchesAnimationBounds(hwnd));
        // Na primeira abertura, o DropDown cresce logo depois de aparecer, quando
        // os itens chegam. A abertura recomeça com o tamanho novo, ainda sob o cloak.
        if (changedDuringOpening && kind != kComboListPopup && !(pos->flags & SWP_HIDEWINDOW) &&
            g_mnAnimInfo.presentation == MenuPresentation::Material)
        {
            const HANDLE preparation = RemovePropW(hwnd, kMenuPreparationProp);
            ResetMNAnimateInfo();
            if (!preparation || !SetPropW(hwnd, kMenuPreparationProp, preparation) ||
                !PostMessageW(hwnd, g_popupStartMessage, 0, 0))
                RestoreMenuWindow(hwnd);
        }
        // Fechado, movido ou redimensionado durante a abertura, o popup volta ao nativo.
        else if (changedDuringOpening)
            ResetMNAnimateInfo();
        else if (kind != kComboListPopup && (pos->flags & SWP_SHOWWINDOW) &&
                 (reinterpret_cast<ULONG_PTR>(GetPropW(hwnd, kMenuPreparationProp)) & kMenuCloaked) &&
                 !PostMessageW(hwnd, g_popupStartMessage, 0, 0))
            RestoreMenuWindow(hwnd);
        break;
    }
    case WM_DESTROY:
        if (g_mnAnimInfo.hwndAni == hwnd)
            ResetMNAnimateInfo(true);
        else
            RestoreMenuWindow(hwnd, true);
        RemovePropW(hwnd, kMenuAccentProp);
        RemovePropW(hwnd, kMenuAccentTintProp);
        RemovePropW(hwnd, kComboBorderColorProp);
        break;
    case WM_NCDESTROY:
        RemovePropW(hwnd, kPopupSubclassProp);
        RemoveWindowSubclass(hwnd, PopupSubclass, id);
        break;
    }
    return DefSubclassProc(hwnd, uMsg, wParam, lParam);
}

static bool InstallPopupSubclass(HWND hwnd, PopupKind kind)
{
    if (GetPropW(hwnd, kPopupSubclassProp))
        return true;
    AcquireSRWLockShared(&g_menuSubclassLock);
    const bool installed = !g_unloading.load(std::memory_order_relaxed) &&
                           SetWindowSubclass(hwnd, PopupSubclass, 0, kind);
    ReleaseSRWLockShared(&g_menuSubclassLock);
    if (installed && SetPropW(hwnd, kPopupSubclassProp, reinterpret_cast<HANDLE>(1)))
        return true;
    if (installed)
        RemoveWindowSubclass(hwnd, PopupSubclass, 0);
    return false;
}

static void InstallShellPopupSubclass(HWND hwnd)
{
    const PopupKind kind = ShellPopupKind(hwnd);
    if (kind != kNotAnimatedPopup)
        InstallPopupSubclass(hwnd, kind);
}

// Chamado no WM_WINDOWPOSCHANGING de show que chega ao DefWindowProc. Esta
// mensagem já passou pelas subclasses; o cloak é aplicado aqui, e a subclasse
// recebe o WM_WINDOWPOSCHANGED que vem a seguir.
static void PrepareReusedShellPopup(HWND hwnd)
{
    if (GetPropW(hwnd, kPopupSubclassProp))
        return;
    const PopupKind kind = ShellPopupKind(hwnd);
    if (kind == kNotAnimatedPopup)
        return;
    if (InstallPopupSubclass(hwnd, kind) && ShellPopupAnimates(kind))
        PrepareMenuWindow(hwnd);
}

// Só classes de combobox recebem CB_GETCOMBOBOXINFO; as do WinForms e outras
// superclasses trazem "combobox" no nome.
static bool ComboOwnsList(HWND combo, HWND list)
{
    WCHAR name[64] = {};
    if (!GetClassNameW(combo, name, ARRAYSIZE(name)))
        return false;
    CharLowerW(name);
    COMBOBOXINFO info{sizeof(info)};
    return wcsstr(name, L"combobox") && GetComboBoxInfo(combo, &info) && info.hwndList == list;
}

struct ListComboSearch
{
    HWND list;
    HWND combo;
};

static BOOL CALLBACK FindListComboChild(HWND window, LPARAM lp)
{
    auto* search = reinterpret_cast<ListComboSearch*>(lp);
    if (ComboOwnsList(window, search->list))
        search->combo = window;
    return !search->combo;
}

static BOOL CALLBACK FindListComboTop(HWND top, LPARAM lp)
{
    EnumChildWindows(top, FindListComboChild, lp);
    return !reinterpret_cast<ListComboSearch*>(lp)->combo;
}

// A ComboLBox não aponta para a combobox; quem a mostra é a combobox, nesta
// thread, quase sempre com o foco nela ou na caixa de edição dela.
static HWND FindListCombo(HWND list)
{
    const HWND focus = GetFocus();
    for (HWND window : {focus, focus ? GetParent(focus) : nullptr})
        if (window && ComboOwnsList(window, list))
            return window;
    ListComboSearch search{list, nullptr};
    EnumThreadWindows(GetCurrentThreadId(), FindListComboTop, reinterpret_cast<LPARAM>(&search));
    return search.combo;
}

// ComboBox::m_MaxNumberOfItemsThatCanBeShownOnOneSide (ComboBox_Partial.h).
static constexpr int kComboItemsAboveSelection = 4;

// GetNonPannablePopupLayout do ComboBox do WinUI (ComboBox_Partial.cpp): a lista
// de uma combobox não editável abre com o item selecionado sobre a caixa, ou o
// primeiro sem seleção, e se desloca só para caber na área de trabalho. Devolve
// em splitOffset a distância do centro da caixa ao centro da lista (DropDownOffset).
static bool PlaceListOverSelection(HWND list, RECT& bounds, float& splitOffset)
{
    WCHAR name[16] = {};
    if (!g_bComboOverSelection.load(std::memory_order_relaxed) || !GetClassNameW(list, name, ARRAYSIZE(name)) ||
        _wcsicmp(name, L"ComboLBox") != 0)
        return false;
    const HWND combo = FindListCombo(list);
    RECT box{};
    if (!combo || (GetWindowLongW(combo, GWL_STYLE) & 3) != CBS_DROPDOWNLIST || !GetWindowRect(combo, &box))
        return false;
    const int count = static_cast<int>(SendMessageW(list, LB_GETCOUNT, 0, 0));
    if (count <= 0)
        return false;
    int selected = static_cast<int>(SendMessageW(list, LB_GETCURSEL, 0, 0));
    if (selected < 0 || selected >= count)
        selected = 0;

    // Numa lista que rola, até quatro itens ficam acima do selecionado. A
    // rolagem é sempre definida: a seleção feita antes do primeiro tamanho
    // da lista pode tê-la deixado além do que o listbox corrige ao aparecer.
    RECT client{};
    const int itemHeight = static_cast<int>(SendMessageW(list, LB_GETITEMHEIGHT, selected, 0));
    if (GetClientRect(list, &client) && itemHeight > 0)
    {
        const int visible = std::max<int>(client.bottom / itemHeight, 1);
        const int above = std::min(kComboItemsAboveSelection, (visible - 1) / 2);
        SendMessageW(list, LB_SETTOPINDEX, std::clamp(selected - above, 0, std::max(count - visible, 0)), 0);
    }
    RECT item{};
    if (SendMessageW(list, LB_GETITEMRECT, selected, reinterpret_cast<LPARAM>(&item)) == LB_ERR)
        return false;
    MapWindowPoints(list, nullptr, reinterpret_cast<POINT*>(&item), 2);

    const LONG boxCenter = (box.top + box.bottom) / 2;
    const LONG height = bounds.bottom - bounds.top;
    LONG top = bounds.top + boxCenter - (item.top + item.bottom) / 2;
    MONITORINFO monitor{sizeof(monitor)};
    if (GetMonitorInfoW(MonitorFromRect(&box, MONITOR_DEFAULTTONEAREST), &monitor))
        top = std::max(std::min(top, monitor.rcWork.bottom - height), monitor.rcWork.top);
    OffsetRect(&bounds, 0, top - bounds.top);
    splitOffset = static_cast<float>(boxCenter) - (bounds.top + bounds.bottom) * 0.5f;
    return true;
}

// Mostra a lista e anima sua abertura. Devolve false sem mostrá-la, para o
// slide nativo assumir, quando não há como compor a cópia.
static bool OpenComboList(HWND hwnd, DWORD flags)
{
    RECT bounds{};
    if ((flags & AW_HIDE) || IsWindowVisible(hwnd) || !g_createSharedThumbnail ||
        g_unloading.load(std::memory_order_acquire) || !GetWindowRect(hwnd, &bounds) || IsRectEmpty(&bounds) ||
        !InstallPopupSubclass(hwnd, kComboListPopup))
        return false;

    MNAnimateCancel();
    float splitOffset = 0.0f;
    const bool overSelection = PlaceListOverSelection(hwnd, bounds, splitOffset);
    PrepareMenuWindow(hwnd);
    if (!(reinterpret_cast<ULONG_PTR>(GetPropW(hwnd, kMenuPreparationProp)) & kMenuCloaked))
        return false;
    // A lista é reaproveitada entre aberturas. Com a accent de uma abertura
    // anterior, a miniatura da lista oculta traz o conteúdo sem a mistura do
    // material. Reaplicada sob o cloak, a accent volta a valer como na primeira.
    const MenuAccentPolicy previous = ReadMenuMaterial(hwnd).accent;
    const bool resetAccent = previous.state > 0 && g_setCompositionAttributeOrig;
    if (resetAccent)
    {
        MenuAccentPolicy disabled{};
        WindowCompositionAttribute data{kAccentPolicyAttribute, &disabled, sizeof(disabled)};
        g_setCompositionAttributeOrig(hwnd, &data);
        g_accentWatch = hwnd;
        g_accentReapplied = false;
    }
    // Como o AnimateWindow, mostra sem ativar. Os mods de transparência
    // aplicam o material até o primeiro WM_NCPAINT, dentro desta chamada.
    SetWindowPos(hwnd, nullptr, bounds.left, bounds.top, 0, 0,
                 SWP_SHOWWINDOW | SWP_NOSIZE | SWP_NOZORDER | SWP_NOOWNERZORDER | SWP_NOACTIVATE |
                     (overSelection ? 0 : SWP_NOMOVE));
    if (resetAccent)
    {
        g_accentWatch = nullptr;
        // Sem um mod que a reaplique a cada abertura, devolve a accent anterior.
        if (!g_accentReapplied)
        {
            MenuAccentPolicy policy = previous;
            WindowCompositionAttribute data{kAccentPolicyAttribute, &policy, sizeof(policy)};
            g_setCompositionAttributeOrig(hwnd, &data);
        }
    }
    if (!IsWindowVisible(hwnd))
    {
        RestoreMenuWindow(hwnd);
        return false;
    }

    // Sobre o item selecionado, a faixa nasce da caixa; abaixo ou acima dela,
    // nasce do item na borda junto à caixa.
    int dropDir = (flags & AW_VER_NEGATIVE) ? MNA_UP : MNA_DOWN;
    const float height = static_cast<float>(bounds.bottom - bounds.top);
    if (overSelection)
    {
        dropDir = splitOffset > 0.0f ? MNA_UP : MNA_DOWN;
        // A combobox abre no botão principal pressionado, que pode ser o direito.
        g_comboOpeningPress = ((GetKeyState(VK_LBUTTON) | GetKeyState(VK_RBUTTON)) & 0x8000) ? hwnd : nullptr;
        // O clique repassado precisa chegar aqui antes das subclasses de outros
        // mods, que podem ter sido instaladas depois desta: ela volta ao topo.
        AcquireSRWLockShared(&g_menuSubclassLock);
        if (!g_unloading.load(std::memory_order_relaxed) && RemoveWindowSubclass(hwnd, PopupSubclass, 0) &&
            !SetWindowSubclass(hwnd, PopupSubclass, 0, kComboListPopup))
            RemovePropW(hwnd, kPopupSubclassProp);
        ReleaseSRWLockShared(&g_menuSubclassLock);
    }
    else
        splitOffset = height * (dropDir == MNA_UP ? 0.25f : -0.25f);
    const DWORD custom = g_uComboAnimDuration.load(std::memory_order_relaxed);
    StartPopupAnimation(hwnd, bounds, dropDir, PopupMotion::Split, splitOffset, custom ? custom : kComboOpenDurationMs);
    return true;
}

BOOL WINAPI AnimateWindow_hook(HWND hwnd, DWORD dwTime, DWORD dwFlags)
{
    if (g_bComboEnabled.load(std::memory_order_relaxed) && IsComboPopup(hwnd) && UIEffectsEnabled() &&
        OpenComboList(hwnd, dwFlags))
        return TRUE;
    return AnimateWindow_orig(hwnd, dwTime, dwFlags);
}

// ============================================================
//  Ciclo de vida do mod
// ============================================================

// Macro auxiliar de dois níveis para converter o nome da função em wide string.
// O operador # gera uma string estreita (char); L#func não é válido em C/C++.
// A solução é passar por um macro intermediário que força a expansão antes
// de concatenar o prefixo L.
#define WIDEN2(x) L ## x
#define WIDEN(x)  WIDEN2(x)

// WindhawkUtils::SetFunctionHook em vez de casts manuais para (void*)/(void**):
// o compilador verifica que func, func##_hook e &func##_orig têm o mesmo tipo.
#define HOOK(func)                                                                               \
    if (!WindhawkUtils::SetFunctionHook(func, func##_hook, &func##_orig)) {                     \
        Wh_Log(L"Falha ao hookar %s", WIDEN(#func));                                        \
        return FALSE;                                                                            \
    }

#define HOOK_A_W(func) HOOK(func##A) HOOK(func##W)

static void LoadSettings()
{
    // Invalida o cache de taxa de atualizacao — pode ter mudado se o utilizador
    // alterou a resolucao ou ligou/desligou um monitor entre chamadas.
    AcquireSRWLockExclusive(&g_rateCacheLock);
    g_rateCacheCount = 0;
    ReleaseSRWLockExclusive(&g_rateCacheLock);

    // -- Menus de contexto --
    int iDuration = Wh_GetIntSetting(L"contextMenus.animationDuration");
    g_dAnimDuration.store((iDuration >= 50) ? (double)iDuration : 50.0, std::memory_order_relaxed);

    int iFade = Wh_GetIntSetting(L"contextMenus.fadeDuration");
    if (iFade < 0)   iFade = 0;
    if (iFade > 100) iFade = 100;
    g_dFadeWindow.store(iFade / 100.0, std::memory_order_relaxed);

    g_bCommandBarFlyoutOpening.store(Wh_GetIntSetting(L"contextMenus.commandBarFlyoutOpening") != 0, std::memory_order_relaxed);
    g_bSuppressSelFade.store(Wh_GetIntSetting(L"contextMenus.suppressSelectionFade") != 0, std::memory_order_relaxed);

    // -- ComboBox --
    g_bComboEnabled.store(Wh_GetIntSetting(L"comboBox.enabled") != 0, std::memory_order_relaxed);
    g_bComboOverSelection.store(Wh_GetIntSetting(L"comboBox.openOverSelection") != 0, std::memory_order_relaxed);

    int iComboDuration = Wh_GetIntSetting(L"comboBox.animationDuration");
    g_uComboAnimDuration.store((iComboDuration > 0) ? (DWORD)iComboDuration : 0, std::memory_order_relaxed);

    // -- Cantos --
    g_bCustomCornerRadius.store(Wh_GetIntSetting(L"cornerRadius.enabled") != 0, std::memory_order_relaxed);
    g_iSmallCornerRadius.store(std::max(Wh_GetIntSetting(L"cornerRadius.smallRadius"), 0), std::memory_order_relaxed);
    g_iCornerRadius.store(std::max(Wh_GetIntSetting(L"cornerRadius.radius"), 0), std::memory_order_relaxed);
}

void Wh_ModSettingsChanged()
{
    LoadSettings();
    UpdateSystemParameters(0);
}

BOOL Wh_ModInit()
{
    g_cleanupMenuMessage = RegisterWindowMessageW(L"Windhawk.WinUIContextMenuAnimation.Cleanup");
    g_layeredFadeTickMessage = RegisterWindowMessageW(L"Windhawk.WinUIContextMenuAnimation.LayeredFadeTick");
    g_popupStartMessage = RegisterWindowMessageW(L"Windhawk.WinUIContextMenuAnimation.PopupStart");
    if (!g_cleanupMenuMessage || !g_layeredFadeTickMessage || !g_popupStartMessage)
        return FALSE;

    g_waitForCompositorClock = reinterpret_cast<WaitForCompositorClock_t>(
        GetProcAddress(GetModuleHandleW(L"dcomp.dll"), "DCompositionWaitForCompositorClock"));

    LoadSettings();
    MigrateSavedSystemParameters();
    UpdateSystemParameters(USPF_ININIT);

    HOOK_A_W(DefWindowProc)
    HOOK_A_W(DefFrameProc)
    HOOK_A_W(DefMDIChildProc)
    HOOK_A_W(DefDlgProc)
    HOOK(TrackPopupMenu)
    HOOK(TrackPopupMenuEx)
    HOOK_A_W(DispatchMessage)
    HOOK_A_W(SystemParametersInfo)
    HOOK(AnimateWindow)
    // Sem a cor de borda, as listas só deixam de ganhar o traço próprio.
    if (!WindhawkUtils::SetFunctionHook(DwmSetWindowAttribute, DwmSetWindowAttribute_hook, &DwmSetWindowAttribute_orig))
        Wh_Log(L"Falha ao hookar DwmSetWindowAttribute");

    // O DWM não devolve a accent de uma janela. Observa o setter usado pelos
    // mods de transparência; sem ele, menus translúcidos usam o fade layered.
    g_createSharedThumbnail = reinterpret_cast<CreateSharedThumbnail_t>(
        GetProcAddress(GetModuleHandleW(L"dwmapi.dll"), MAKEINTRESOURCEA(147)));
    const auto setCompositionAttribute = reinterpret_cast<SetCompositionAttribute_t>(
        GetProcAddress(GetModuleHandleW(L"user32.dll"), "SetWindowCompositionAttribute"));
    if (g_createSharedThumbnail && setCompositionAttribute &&
        !WindhawkUtils::SetFunctionHook(setCompositionAttribute, SetCompositionAttribute_hook,
                                       &g_setCompositionAttributeOrig))
        g_createSharedThumbnail = nullptr;

    return TRUE;
}

static BOOL CALLBACK CleanupMenuWindow(HWND hwnd, LPARAM)
{
    DWORD pid = 0;
    GetWindowThreadProcessId(hwnd, &pid);
    if (pid != GetCurrentProcessId())
        return TRUE;
    // A accent e a borda são gravadas também em popups que nunca abriram pela animação.
    const bool subclassed = GetClassLongW(hwnd, GCW_ATOM) == 0x8000 || GetPropW(hwnd, kPopupSubclassProp);
    if (subclassed || IsComboPopup(hwnd) || IsShellPopup(hwnd))
    {
        RemovePropW(hwnd, kMenuAccentProp);
        RemovePropW(hwnd, kMenuAccentTintProp);
        RemovePropW(hwnd, kComboBorderColorProp);
    }
    if (subclassed)
        SendMessageW(hwnd, g_cleanupMenuMessage, 0, 0);
    return TRUE;
}

void Wh_ModBeforeUninit()
{
    // Impede novas subclasses antes de devolver cada popup à sua thread de UI.
    AcquireSRWLockExclusive(&g_menuSubclassLock);
    g_unloading.store(true, std::memory_order_release);
    ReleaseSRWLockExclusive(&g_menuSubclassLock);
    EnumWindows(CleanupMenuWindow, 0);
    StopMenuFadeOuts();
}

void Wh_ModUninit()
{
    UpdateSystemParameters(USPF_INUNINIT);
    ClearShadowAtlases();
}

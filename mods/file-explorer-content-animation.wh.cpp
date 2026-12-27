// ==WindhawkMod==
// @id              file-explorer-content-animation
// @name            File Explorer WinUI-Like Content Animation
// @name:pt         Animação de Conteúdo do Explorador de Arquivos estilo WinUI
// @name:es         Animación de Contenido del Explorador de Archivos estilo WinUI
// @description     Smooth WinUI-like page transition animations for the File Explorer content area.
// @description:pt  Animações suaves de transição de página inspiradas no WinUI para a área de conteúdo do Explorador de Arquivos.
// @description:es  Animaciones suaves de transición de página inspiradas en WinUI para el área de contenido del Explorador de Archivos.
// @version         1.0.5
// @author          DanIsOnGit
// @github          https://github.com/DanIsOnGit
// @include         explorer.exe
// @architecture    x86-64
// @compilerOptions -lgdi32 -lcomctl32 -ld3d11 -ldxgi
// @license         MIT
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*

![Preview](https://raw.githubusercontent.com/DanIsOnGit/assets/refs/heads/main/Anima%C3%A7%C3%A3o%20WinUI%20do%20Explorador%20de%20Arquivos.gif)

---

## English

A smooth, WinUI-inspired page transition system for the File Explorer content area on Windows 11.

### Features

- Smooth slide animation with refined easing
- Context-aware page transitions (back, forward, entrance)
- Optional fade: GPU-accelerated DirectComposition overlay, compatible with Mica and Acrylic
- Optional staggered item reveal with the WinUI AddDelete curves
- Expanding and collapsing groups uses the Windows theme duration and easing instead of Explorer's linear motion (x64 only)
- Refreshing, sorting or grouping the folder and changing the icon size or the view mode use the Windows theme's content transition
- Per-window first open delay (optional)
- Navigation delay to hide the "Working on it..." message
- Zero flicker / no black flashes
- Runs on the system compositor, staying smooth while thumbnails and large folders load; on builds where this isn't available, the mod keeps Explorer's native layout and the fade
- Waits for the first files in slow folders before moving
- Clicking or pressing a key during an animation finishes it quickly
- Compatible with the Translucent Windows mod
- Requires symbol resolution on explorerframe.dll, dui70.dll and duser.dll, plus windows.storage.dll for added and deleted files (handled automatically by Windhawk)

### Settings

- **Animation Duration** - Controls how long the slide lasts.
- **Slide Distance** - Controls how far the content moves before settling.
- **Fade** - GPU-accelerated fade overlay showing the previous folder content. Compatible with Mica/Acrylic backdrop mods.
- **Motion animations** - Moves DirectUI folder content and items through native composition. Enabled by default. If symbol errors appear after a Windows update, turn it off until a Windows update with available symbols, or a mod update that fixes the detection; folders then appear without motion, with the fade when enabled.
- **Staggered item reveal** - Uses native composition for WinUI AddDelete scale and opacity keyframes, with automatic DirectUI fallback when unavailable. Supported Shell builds also animate files added to the open folder, with the wait, scale and opacity of the Windows theme, and actual item removals with a short composition exit. The other items and the group headers then slide to their new places. Does not change native layout or XAML views. Requires Motion animations. Disabled by default.
- **Reverse Direction** - Slide down instead of up. Does not apply to property pages or horizontal transitions.
- **Page Transitions** - Smart detection of back/forward navigation with distinct animations. The previous folder slides out before the new one slides in; the slide needs Motion animations.
- **Animate Nav Pane** - Slide the navigation tree in from the left.
- **Styler text compatibility** - During the animation, draws the text with the same curve as the entire-window translucent effect of the Windows 11 File Explorer Styler mod (curve from Styler 1.7.2). Optional even with the Styler active: only turn it on if you notice a difference in the text after the animation ends.
- **Animate Property Pages** - Animates tab switching in Properties and Folder Options windows.
- **Property Page Tab Transitions** - Directional animations when switching tabs in Properties windows. Tabs to the right slide forward, to the left slide back. Requires Animate Property Pages.
- **First Open Delay** - Applies only when a new Explorer window is opened.
- **Navigation Delay** - Brief delay during folder switching to hide loading text.

### Navigation pane in dark mode

When the navigation pane animation is enabled in dark mode, a white background may briefly appear
before the tree content fills in. This is a Windows GDI limitation: the system does not respect
the dark theme for the SysTreeView32 background during the first paint. This behaviour has been
observed on stable Windows 11 builds; it appears to be resolved in recent Insider/Beta builds.

---

## Portugues

Uma animacao suave de transicao de pagina inspirada no WinUI para o Explorador de Arquivos no Windows 11.

### Recursos

- Animacao suave com easing refinado
- Transicoes de pagina contextuais (voltar, avancar, entrada)
- Fade opcional: overlay DirectComposition acelerado por GPU, compativel com Mica e Acrilico
- Revelacao escalonada opcional dos itens com as curvas AddDelete do WinUI
- Abrir e fechar grupos usa a duracao e a curva do tema do Windows no lugar do movimento linear do Explorer (somente x64)
- Atualizar, classificar ou agrupar a pasta e trocar o tamanho dos icones ou o modo de exibicao usam a transicao de conteudo do tema do Windows
- Delay opcional na primeira abertura
- Delay de navegacao para esconder o "Trabalhando nisso..."
- Sem flicker / sem flashes pretos
- Roda no compositor do sistema e continua suave enquanto miniaturas e pastas grandes carregam; nas builds em que isso nao estiver disponivel, o mod mantem o layout nativo do Explorer e o fade
- Espera os primeiros arquivos em pastas lentas antes de se mover
- Clicar ou pressionar uma tecla durante a animacao a conclui rapido
- Compativel com o mod Translucent Windows
- Requer resolucao de simbolos no explorerframe.dll, dui70.dll e duser.dll, e tambem windows.storage.dll para arquivos adicionados e excluidos (feito automaticamente pelo Windhawk)

### Configuracoes

- **Duracao da Animacao** - Define quanto tempo a animacao leva.
- **Distancia do Slide** - Define o deslocamento inicial.
- **Fade** - Overlay de fade GPU mostrando o conteudo da pasta anterior. Compativel com mods de backdrop Mica/Acrilico.
- **Animacoes de movimento** - Move o conteudo e os itens das pastas DirectUI pela composicao nativa. Ativado por padrao. Se aparecerem erros de simbolos depois de uma atualizacao do Windows, desative ate uma nova atualizacao do Windows com simbolos disponiveis, ou uma atualizacao do mod que corrija a deteccao; as pastas passam a aparecer sem movimento, com o fade quando ativado.
- **Revelacao escalonada dos itens** - Usa composicao nativa para os keyframes de escala e opacidade AddDelete do WinUI, com fallback DirectUI automatico quando indisponivel. Builds Shell suportadas tambem animam os arquivos adicionados a pasta aberta, com a espera, a escala e a opacidade do tema do Windows, e a remocao real dos itens com uma saida curta em composicao. Os demais itens e os cabecalhos de grupo deslizam entao ate os novos lugares. Nao altera o layout nativo nem views XAML. Requer Animacoes de movimento. Desativado por padrao.
- **Direcao Reversa** - Faz o conteudo descer ao inves de subir. Nao se aplica a paginas de Propriedades nem a transicoes horizontais.
- **Transicoes de Pagina** - Deteccao inteligente de navegacao voltar/avancar com animacoes distintas. A pasta anterior sai deslizando antes de a nova entrar; o deslize precisa das Animacoes de movimento.
- **Animar Painel de Navegacao** - Desliza a arvore de navegacao da esquerda.
- **Compatibilidade com o texto do Styler** - Durante a animacao, desenha o texto com a mesma curva do efeito translucido de janela inteira do mod Windows 11 File Explorer Styler (curva do Styler 1.7.2). Opcional mesmo com o Styler ativo: so precisa ser ativada se voce notar diferenca no texto apos o fim da animacao.
- **Animar Paginas de Propriedades** - Anima a troca de abas em Propriedades e Opcoes de Pasta.
- **Transicoes de Aba nas Propriedades** - Animacoes direcionais ao trocar abas nas janelas de Propriedades. Aba a direita desliza para frente, a esquerda para tras. Requer Animar Paginas de Propriedades ativo.
- **Delay na Primeira Abertura** - Aplicado apenas ao abrir uma nova janela.
- **Delay ao Trocar de Pasta** - Pequeno atraso para esconder o texto de carregamento.

### Painel de navegacao no modo escuro

Com a animacao do painel de navegacao ativa no modo escuro, um fundo branco pode aparecer
brevemente antes dos itens da arvore serem exibidos. Isso e uma limitacao do GDI do Windows:
o sistema nao respeita o tema escuro para o fundo do SysTreeView32 durante o primeiro paint.
Esse comportamento foi observado em builds estaveis do Windows 11; parece estar resolvido em
builds recentes do canal Insider/Beta.

---

## Espanol

Una animacion suave de transicion de pagina inspirada en WinUI para el Explorador de Archivos en Windows 11.

### Caracteristicas

- Animacion suave con easing refinado
- Transiciones de pagina contextuales (atras, adelante, entrada)
- Fundido opcional: overlay DirectComposition acelerado por GPU, compatible con Mica y Acrilico
- Aparicion escalonada opcional de elementos con las curvas AddDelete de WinUI
- Expandir y contraer grupos usa la duracion y la curva del tema de Windows en lugar del movimiento lineal del Explorador (solo x64)
- Actualizar, ordenar o agrupar la carpeta y cambiar el tamano de los iconos o el modo de vista usan la transicion de contenido del tema de Windows
- Retraso opcional en la primera apertura
- Retraso de navegacion para ocultar el texto de carga
- Sin parpadeo / sin destellos negros
- Se ejecuta en el compositor del sistema y sigue fluida mientras se cargan miniaturas y carpetas grandes; en las versiones donde esto no esta disponible, el mod conserva la distribucion nativa del Explorador y el fundido
- Espera a los primeros archivos en carpetas lentas antes de moverse
- Hacer clic o pulsar una tecla durante la animacion la termina rapido
- Compatible con el mod Translucent Windows
- Requiere resolucion de simbolos en explorerframe.dll, dui70.dll y duser.dll, y tambien windows.storage.dll para archivos agregados y eliminados (manejado automaticamente por Windhawk)

### Configuracion

- **Duracion de la Animacion** - Controla cuanto dura el efecto.
- **Distancia del Deslizamiento** - Define el desplazamiento inicial.
- **Fundido** - Overlay de fundido GPU mostrando el contenido de la carpeta anterior. Compatible con mods de backdrop Mica/Acrilico.
- **Animaciones de movimiento** - Mueve el contenido y los elementos de las carpetas DirectUI mediante composicion nativa. Activado por defecto. Si aparecen errores de simbolos tras una actualizacion de Windows, desactivalo hasta una nueva actualizacion de Windows con simbolos disponibles, o una actualizacion del mod que corrija la deteccion; las carpetas apareceran sin movimiento, con el fundido si esta activado.
- **Aparicion escalonada de elementos** - Usa composicion nativa para los keyframes de escala y opacidad AddDelete de WinUI, con alternativa DirectUI automatica cuando no esta disponible. Las versiones Shell compatibles tambien animan los archivos agregados a la carpeta abierta, con la espera, la escala y la opacidad del tema de Windows, y las eliminaciones reales con una salida corta en composicion. Los demas elementos y los encabezados de grupo se deslizan entonces hasta sus nuevos lugares. No cambia la distribucion nativa ni las vistas XAML. Requiere Animaciones de movimiento. Desactivado por defecto.
- **Direccion Inversa** - Desliza hacia abajo en lugar de hacia arriba. No se aplica a paginas de Propiedades ni a transiciones horizontales.
- **Transiciones de Pagina** - Deteccion inteligente de navegacion atras/adelante con animaciones distintas. La carpeta anterior sale deslizandose antes de que entre la nueva; el deslizamiento necesita Animaciones de movimiento.
- **Animar Panel de Navegacion** - Desliza el arbol desde la izquierda.
- **Compatibilidad con el texto del Styler** - Durante la animacion, dibuja el texto con la misma curva del efecto translucido de ventana completa del mod Windows 11 File Explorer Styler (curva del Styler 1.7.2). Opcional incluso con el Styler activo: solo hace falta activarla si notas una diferencia en el texto despues de que termine la animacion.
- **Animar Paginas de Propiedades** - Anima el cambio de pestanas en Propiedades.
- **Transiciones de Pestana en Propiedades** - Animaciones direccionales al cambiar pestanas en ventanas de Propiedades. Las pestanas a la derecha deslizan hacia adelante, a la izquierda hacia atras. Requiere Animar Paginas de Propiedades activado.
- **Retraso en la Primera Apertura** - Solo al abrir una nueva ventana.
- **Retraso al Cambiar de Carpeta** - Pequeno retraso para ocultar el texto de carga.

### Panel de navegacion en modo oscuro

Con la animacion del panel de navegacion activa en modo oscuro, puede aparecer brevemente un
fondo blanco antes de que se muestren los elementos del arbol. Esta es una limitacion del GDI
de Windows: el sistema no respeta el tema oscuro para el fondo del SysTreeView32 durante el
primer pintado. Este comportamiento se observo en builds estables de Windows 11; parece estar
resuelto en builds recientes del canal Insider/Beta.

*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- duration: 450
  $name: Animation duration (ms)
  $name:pt: Duracao da animacao (ms)
  $name:es: Duracion de la animacion (ms)
  $description: Total timeline including the initial hold. WinUI default is 150 ms hold plus 300 ms motion.
  $description:pt: Timeline total incluindo a espera inicial. O padrao WinUI e 150 ms de espera mais 300 ms de movimento.
  $description:es: Timeline total con la espera inicial. WinUI usa 150 ms de espera mas 300 ms de movimiento.

- distance: 140
  $name: Entrance distance (DIPs; WinUI default 140)
  $name:pt: Distancia da entrance (DIPs; padrao WinUI 140)
  $name:es: Distancia entrance (DIPs; predeterminado WinUI 140)

- fade: false
  $name: Fade
  $name:pt: Fade
  $name:es: Fundido
  $description: Fades the background out smoothly while navigating, using a DirectComposition opacity animation (GPU). Compatible with Mica, Acrylic and transparency mods.
  $description:pt: Faz o fundo desaparecer gradualmente ao navegar, usando animacao de opacidade via DirectComposition (GPU). Compativel com Mica, Acrilico e mods de transparencia.
  $description:es: Desvanece el fondo suavemente al navegar, usando animacion de opacidad via DirectComposition (GPU). Compatible con Mica, Acrilico y mods de transparencia.

- motion: true
  $name: Motion animations
  $name:pt: Animacoes de movimento
  $name:es: Animaciones de movimiento
  $description: "Moves the DirectUI folder content and its items through DirectUI's native composition, using symbols from dui70.dll, duser.dll and explorerframe.dll. If symbol errors appear after a Windows update, turn this off until a Windows update with available symbols, or a mod update that fixes the detection; folders then appear without motion, with the fade when it is enabled. Home, Gallery and other WinUI pages are not affected. Also gives expanding and collapsing groups the Windows theme duration and easing, and animates refresh, sort, group by, icon size and view mode changes with the theme's content transition. Required by the staggered item reveal."
  $description:pt: "Move o conteudo das pastas DirectUI e seus itens pela composicao nativa da DirectUI, usando simbolos do dui70.dll, duser.dll e explorerframe.dll. Se aparecerem erros de simbolos depois de uma atualizacao do Windows, desative ate uma nova atualizacao do Windows com simbolos disponiveis, ou uma atualizacao do mod que corrija a deteccao; as pastas passam a aparecer sem movimento, com o fade quando ativado. Inicio, Galeria e outras paginas WinUI nao sao afetadas. Tambem da a abertura e ao fechamento de grupos a duracao e a curva do tema do Windows, e anima o Atualizar, o classificar, o agrupar e a troca de tamanho dos icones e de modo de exibicao com a transicao de conteudo do tema. Necessario para a revelacao escalonada dos itens."
  $description:es: "Mueve el contenido de las carpetas DirectUI y sus elementos mediante la composicion nativa de DirectUI, usando simbolos de dui70.dll, duser.dll y explorerframe.dll. Si aparecen errores de simbolos tras una actualizacion de Windows, desactivalo hasta una nueva actualizacion de Windows con simbolos disponibles, o una actualizacion del mod que corrija la deteccion; las carpetas apareceran sin movimiento, con el fundido si esta activado. Inicio, Galeria y otras paginas WinUI no se ven afectadas. Tambien da a la expansion y contraccion de grupos la duracion y la curva del tema de Windows, y anima el actualizar, el ordenar, el agrupar y el cambio de tamano de los iconos y de modo de vista con la transicion de contenido del tema. Necesario para la aparicion escalonada de elementos."

- stagger: false
  $name: Staggered item reveal
  $name:pt: Revelacao escalonada dos itens
  $name:es: Aparicion escalonada de elementos
  $description: "Animates scale and opacity through native composition, with automatic DirectUI fallback. Uses WinUI AddDelete curves: 90% to 100% over 333 ms and an extra 80 ms entrance hold at the default duration. Supported Shell builds also animate files added to the open folder and removals over 100 ms. Does not change layout. DirectUI views only; disabled by default."
  $description:pt: "Anima escala e opacidade por composicao nativa, com fallback DirectUI automatico. Usa curvas AddDelete do WinUI: 90% a 100% durante 333 ms e espera adicional de 80 ms na entrada com a duracao padrao. Builds Shell suportadas tambem animam arquivos adicionados a pasta aberta e remocoes em 100 ms. Nao altera layout. Apenas views DirectUI; desativado por padrao."
  $description:es: "Anima escala y opacidad mediante composicion nativa, con alternativa DirectUI automatica. Usa curvas AddDelete de WinUI: del 90% al 100% durante 333 ms y espera adicional de 80 ms con la duracion predeterminada. Las versiones Shell compatibles tambien animan archivos agregados a la carpeta abierta y eliminaciones en 100 ms. No cambia la distribucion. Solo vistas DirectUI; desactivado por defecto."

- reverseDirection: false
  $name: Reverse direction
  $name:pt: Direcao reversa
  $name:es: Direccion inversa
  $description: Content slides down instead of up. Does not apply to Properties pages, the navigation pane, or horizontal transitions (back/forward).
  $description:pt: O conteudo desce ao inves de subir. Nao se aplica as paginas de Propriedades, ao painel de navegacao, nem as transicoes horizontais (voltar/avancar).
  $description:es: El contenido se desliza hacia abajo en lugar de hacia arriba. No se aplica a las paginas de Propiedades, al panel de navegacion, ni a las transiciones horizontales (atras/adelante).

- pageTransitions: false
  $name: Page transitions
  $name:pt: Transicoes de pagina
  $name:es: Transiciones de pagina
  $description: Automatically detects the navigation type and applies different animations. Back slides from the left, forward from the right, and subfolders use the entrance transition. Requires symbol resolution on explorerframe.dll (automatic). When disabled, all navigations use the default entrance animation.
  $description:pt: Detecta automaticamente o tipo de navegacao e aplica animacoes diferentes. Voltar desliza da esquerda, avancar da direita e subpastas usam a transicao entrance. Requer resolucao de simbolos no explorerframe.dll (automatico). Quando desativado, todas as navegacoes usam a animacao de entrada padrao.
  $description:es: Detecta automaticamente el tipo de navegacion y aplica animaciones diferentes. Atras desliza desde la izquierda, adelante desde la derecha y las subcarpetas usan la transicion entrance. Requiere resolucion de simbolos en explorerframe.dll (automatico). Cuando esta desactivado, todas las navegaciones usan la animacion de entrada predeterminada.

- animateNavPane: false
  $name: Animate navigation pane
  $name:pt: Animar painel de navegacao
  $name:es: Animar panel de navegacion
  $description: The navigation tree slides in from the left when opening Explorer or a new tab. In dark mode, a white background may briefly appear -- a Windows GDI limitation observed on stable builds. Appears resolved in recent Insider/Beta builds.
  $description:pt: A arvore de navegacao desliza da esquerda ao abrir o Explorer ou uma nova aba. No modo escuro, um fundo branco pode aparecer brevemente -- limitacao do GDI observada em builds estaveis. Parece resolvido em builds recentes do canal Insider/Beta.
  $description:es: El arbol de navegacion se desliza desde la izquierda al abrir el Explorador o una nueva pestana. En modo oscuro, puede aparecer brevemente un fondo blanco -- limitacion del GDI observada en builds estables. Parece resuelto en builds recientes del canal Insider/Beta.

- stylerTextCompatibility: false
  $name: Styler text compatibility
  $name:pt: Compatibilidade com o texto do Styler
  $name:es: Compatibilidad con el texto del Styler
  $description: "During the animation, draws the text with the same curve as the entire-window translucent effect of the Windows 11 File Explorer Styler mod (curve from Styler 1.7.2). Optional even with the Styler active: only turn this on if you notice a difference in the text after the animation ends."
  $description:pt: "Durante a animacao, desenha o texto com a mesma curva do efeito translucido de janela inteira do mod Windows 11 File Explorer Styler (curva do Styler 1.7.2). Opcional mesmo com o Styler ativo: so precisa ser ativada se voce notar diferenca no texto apos o fim da animacao."
  $description:es: "Durante la animacion, dibuja el texto con la misma curva del efecto translucido de ventana completa del mod Windows 11 File Explorer Styler (curva del Styler 1.7.2). Opcional incluso con el Styler activo: solo hace falta activarla si notas una diferencia en el texto despues de que termine la animacion."

- propertyPages:
    - animate: false
      $name: Animate property pages
      $name:pt: Animar paginas de propriedades
      $name:es: Animar paginas de propiedades
      $description: Animates tab switching in folder and file Properties windows (General, Tools, etc.). Reverse direction does not apply here.
      $description:pt: Anima a troca de abas em janelas de Propriedades de pasta e arquivo (Geral, Ferramentas, etc.). A direcao reversa nao se aplica aqui.
      $description:es: Anima el cambio de pestanas en ventanas de Propiedades de carpeta y archivo (General, Herramientas, etc.). La direccion inversa no se aplica aqui.
    - tabTransitions: false
      $name: Tab transitions
      $name:pt: Transicoes de aba
      $name:es: Transiciones de pestana
      $description: Applies directional animations when switching tabs. Tabs to the right slide forward, to the left slide back. Requires "Animate property pages" to be enabled.
      $description:pt: Aplica animacoes direcionais ao trocar abas. Aba a direita desliza para frente, a esquerda para tras. Requer "Animar paginas de propriedades" ativo.
      $description:es: Aplica animaciones direccionales al cambiar pestanas. Las pestanas a la derecha deslizan hacia adelante, a la izquierda hacia atras. Requiere "Animar paginas de propiedades" activado.
  $name: Property Pages
  $name:pt: Paginas de Propriedades
  $name:es: Paginas de Propiedades

- firstOpenDelay: 500
  $name: First open delay (ms)
  $name:pt: Delay na primeira abertura (ms)
  $name:es: Retraso en la primera apertura (ms)
  $description: Delay applied only to the first animation of each Explorer window.
  $description:pt: Atraso aplicado apenas na primeira animacao de cada janela do Explorer.
  $description:es: Retraso aplicado solo en la primera animacion de cada ventana del Explorador.

- navigationDelay: 140
  $name: Folder navigation delay (ms)
  $name:pt: Delay ao trocar de pasta (ms)
  $name:es: Retraso al cambiar de carpeta (ms)
  $description: Time used to hide the "Working on it..." message during navigation.
  $description:pt: Tempo para esconder o "Trabalhando nisso..." durante navegacao.
  $description:es: Tiempo utilizado para ocultar el mensaje "Trabajando en ello..." durante la navegacion.
*/
// ==/WindhawkModSettings==

#include <windhawk_utils.h>
#include <windows.h>
#include <dcomp.h>
#include <dwmapi.h>
#include <dxgi.h>
#include <dxgi1_5.h>
#include <d3d11.h>
#include <shlobj.h>
#include <shobjidl.h>
#include <wrl/client.h>
#include <commctrl.h>
#include <uxtheme.h>
#include <vsanimation.h>
#include <algorithm>
#include <atomic>
#include <chrono>
#include <cmath>
#include <condition_variable>
#include <cstddef>
#include <cwctype>
#include <mutex>
#include <memory>
#include <new>
#include <string>
#include <system_error>
#include <thread>
#include <unordered_map>
#include <unordered_set>
#include <vector>

// -----------------------------------------------
// Tipo de transicao de pagina
// -----------------------------------------------

enum class TransitionType {
    Entrance,     // slide vertical padrao (abrir janela, aba, navegacao geral)
    SlideBack,    // slide horizontal da esquerda (voltar)
    SlideForward  // slide horizontal da direita (avancar)
};

// -----------------------------------------------
// Configuracoes
// -----------------------------------------------

struct Settings {
    int  duration;
    int  distance;
    int  firstOpenDelay;
    int  navigationDelay;
    bool alphaFade;
    bool reverseDirection;
    bool pageTransitions;
    bool animateNavPane;
    bool animatePropertyPages;
    bool propPageTransitions;
    bool stagger = false;
    bool motion = true;
    bool stylerTextCompatibility = false;
};

static Settings g_s{450, 140, 500, 140, false, false, false, false, false, false};
static SRWLOCK  g_sLock = SRWLOCK_INIT;


static void LoadSettings() {
    Settings fresh;
    fresh.duration             = std::clamp(Wh_GetIntSetting(L"duration"),           60,  800);
    fresh.distance             = std::clamp(Wh_GetIntSetting(L"distance"),             0,  600);
    fresh.firstOpenDelay       = std::clamp(Wh_GetIntSetting(L"firstOpenDelay"),       0, 5000);
    fresh.navigationDelay      = std::clamp(Wh_GetIntSetting(L"navigationDelay"),      0,  500);
    fresh.alphaFade            = !!Wh_GetIntSetting(L"fade");
    fresh.reverseDirection     = !!Wh_GetIntSetting(L"reverseDirection");
    fresh.pageTransitions      = !!Wh_GetIntSetting(L"pageTransitions");
    fresh.animateNavPane       = !!Wh_GetIntSetting(L"animateNavPane");
    fresh.animatePropertyPages = !!Wh_GetIntSetting(L"propertyPages.animate");
    fresh.propPageTransitions  = !!Wh_GetIntSetting(L"propertyPages.tabTransitions");
    fresh.stagger              = !!Wh_GetIntSetting(L"stagger");
    fresh.motion               = !!Wh_GetIntSetting(L"motion");
    fresh.stylerTextCompatibility = !!Wh_GetIntSetting(L"stylerTextCompatibility");

    AcquireSRWLockExclusive(&g_sLock);
    g_s = fresh;
    ReleaseSRWLockExclusive(&g_sLock);
}

// -----------------------------------------------
// Easing
// -----------------------------------------------

struct Spline { double x1, y1, x2, y2; };
// WinUI ThemeTransitions.cpp: spline de entrada (0.1, 0.9), (0.2, 1).
constexpr Spline kEntranceSpline{.1, .9, .2, 1.};
// SlideNavigationTransitionInfo: a pagina que sai acelera em (0.7, 0), (1, 0.5).
constexpr Spline kSlideExitSpline{.7, 0., 1., .5};
// Distancias do WinUI em DIPs, na escala da opcao de distancia (padrao 140).
constexpr int kEntranceDips = 140, kSlideForwardDips = 200, kSlideBackDips = 150;
static double SlideDistance(int setting, int dips, UINT dpi) {
    return double(setting) * dips / kEntranceDips * (dpi ? dpi : USER_DEFAULT_SCREEN_DPI) / USER_DEFAULT_SCREEN_DPI;
}
// A coordenada X representa tempo; inverter a Bezier evita tratar u como t.
static double SplineEase(const Spline& s, double t) {
    if (t <= 0.0) return 0.0;
    if (t >= 1.0) return 1.0;
    double lo = 0.0, hi = 1.0;
    for (int i = 0; i < 24; ++i) {
        double u = (lo + hi) * 0.5;
        double v = 1.0 - u;
        double x = 3.0 * s.x1 * v * v * u + 3.0 * s.x2 * v * u * u + u * u * u;
        if (x < t) lo = u; else hi = u;
    }
    double u = (lo + hi) * 0.5;
    double v = 1.0 - u;
    return 3.0 * s.y1 * v * v * u + 3.0 * s.y2 * v * u * u + u * u * u;
}
static double WinUIEntranceEase(double t) { return SplineEase(kEntranceSpline, t); }

// -----------------------------------------------
// Animacoes do tema do Windows
//
// A classe "Animations" do tema e a fonte que o WinUI consulta para
// AddDelete. Os valores abaixo valem ate a leitura e quando ela falha.
// -----------------------------------------------

struct ThemeMotion { int durationMs; float scale; Spline spline; int startMs = 0, fadeStartMs = 0, fadeMs = 0; };
struct ThemeMotions {
    ThemeMotion add, remove, expand;
    ThemeMotion pushed, closed; // itens deslocados
    ThemeMotion incoming, outgoing; // troca de conteudo (tamanho ou modo de exibicao)
};
constexpr ThemeMotions kThemeFallback{
    {333, .9f, {.1, .9, .2, 1.}, 166},
    {100, .9f, {.11, .5, .24, .96}},
    {367, 1.f, {.1, .9, .2, 1.}},
    {400, 1.f, {.1, .9, .2, 1.}},
    {333, 1.f, {.1, .9, .2, 1.}},
    {500, 1.f, {.1, .9, .2, 1.}, 0, 50, 170},
    {50, 1.f, {}, 0, 0, 50},
};
// Escrito so pelo worker de preparo, antes de ser publicado no ponteiro.
static ThemeMotions g_loadedMotions;
static std::atomic<const ThemeMotions*> g_themeMotions{&kThemeFallback};
static const ThemeMotions& CurrentThemeMotions() {
    return *g_themeMotions.load(std::memory_order_acquire);
}

struct ThemeAnimationApi {
    decltype(&OpenThemeData) open = nullptr;
    decltype(&CloseThemeData) close = nullptr;
    decltype(&GetThemeAnimationProperty) property = nullptr;
    decltype(&GetThemeAnimationTransform) transform = nullptr;
    decltype(&GetThemeTimingFunction) timing = nullptr;
};

static bool ReadThemeMotion(const ThemeAnimationApi& api, HTHEME animations, HTHEME timings,
                            int story, int target, TA_TRANSFORM_TYPE type, ThemeMotion& out) {
    DWORD count = 0, size = 0;
    if (FAILED(api.property(animations, story, target, TAP_TRANSFORMCOUNT, &count, sizeof(count), &size)))
        return false;
    ThemeMotion motion{0, 1.f, {}};
    DWORD startMs = 0, opacityStart = 0, opacityMs = 0;
    bool found = false, opacity = false;
    for (DWORD i = 0; i < count; ++i) {
        alignas(8) BYTE data[128]{};
        if (FAILED(api.transform(animations, story, target, i, nullptr, 0, &size)) && !size) return false;
        if (size < sizeof(TA_TRANSFORM) || size > sizeof(data)) return false;
        auto* transform = reinterpret_cast<TA_TRANSFORM*>(data);
        if (FAILED(api.transform(animations, story, target, i, transform, size, &size))) return false;
        if (transform->eTransformType == TATT_OPACITY) {
            opacity = true;
            opacityStart = transform->dwStartTime;
            opacityMs = transform->dwDurationTime;
            if (type != TATT_OPACITY) continue;
            found = true;
            startMs = opacityStart;
            motion.durationMs = int(std::min<DWORD>(opacityMs, 10000));
            continue;
        }
        if (transform->eTransformType != type || size < sizeof(TA_TRANSFORM_2D)) continue;
        found = true;
        startMs = transform->dwStartTime;
        motion.durationMs = int(std::min<DWORD>(transform->dwDurationTime, 10000));
        if (type == TATT_SCALE_2D) {
            // A entrada parte de rInitial; a saida termina em r.
            auto* scale = reinterpret_cast<TA_TRANSFORM_2D*>(data);
            bool initial = transform->eFlags & TATF_HASINITIALVALUES;
            motion.scale = initial ? scale->rInitialX : scale->rX;
            if (motion.scale != (initial ? scale->rInitialY : scale->rY)) return false;
        }
        alignas(8) BYTE curve[64]{};
        DWORD id = transform->dwTimingFunctionId;
        if (FAILED(api.timing(timings, id, nullptr, 0, &size)) && !size) return false;
        if (size < sizeof(TA_CUBIC_BEZIER) || size > sizeof(curve)) return false;
        auto* bezier = reinterpret_cast<TA_CUBIC_BEZIER*>(curve);
        if (FAILED(api.timing(timings, id, reinterpret_cast<TA_TIMINGFUNCTION*>(curve), size, &size)) ||
            bezier->header.eTimingFunctionType != TTFT_CUBIC_BEZIER) return false;
        motion.spline = {bezier->rX0, bezier->rY0, bezier->rX1, bezier->rY1};
    }
    auto unit = [](double value) { return value >= 0. && value <= 1.; };
    motion.startMs = int(std::min<DWORD>(startMs, 10000));
    if (!found || motion.durationMs < 1 || motion.durationMs > 2000 || motion.startMs > 1000 ||
        !(motion.scale >= .5f && motion.scale <= 1.f) ||
        !unit(motion.spline.x1) || !unit(motion.spline.x2) ||
        !unit(motion.spline.y1) || !unit(motion.spline.y2)) return false;
    // O mod usa um so relogio para escala e opacidade do item.
    if (type == TATT_SCALE_2D && (!opacity || opacityStart != startMs ||
        opacityMs != DWORD(motion.durationMs))) return false;
    motion.fadeStartMs = int(std::min<DWORD>(opacityStart, 1000));
    motion.fadeMs = int(std::min<DWORD>(opacityMs, 2000));
    out = motion;
    return true;
}

// Uma vez por processo, no worker de preparo.
static void LoadThemeMotions() {
    HMODULE module = GetModuleHandleW(L"uxtheme.dll");
    if (!module) return;
    ThemeAnimationApi api;
    auto resolve = [module](auto& function, const char* name) {
        function = reinterpret_cast<std::remove_reference_t<decltype(function)>>(GetProcAddress(module, name));
        return function != nullptr;
    };
    if (!resolve(api.open, "OpenThemeData") || !resolve(api.close, "CloseThemeData") ||
        !resolve(api.property, "GetThemeAnimationProperty") ||
        !resolve(api.transform, "GetThemeAnimationTransform") ||
        !resolve(api.timing, "GetThemeTimingFunction")) return;
    HTHEME animations = api.open(nullptr, L"Animations");
    HTHEME timings = api.open(nullptr, L"TimingFunction");
    ThemeMotions motions = kThemeFallback;
    bool add = false, remove = false, expand = false, pushed = false, closed = false;
    bool incoming = false, outgoing = false;
    if (animations && timings) {
        add = ReadThemeMotion(api, animations, timings, TAS_ADDTOGRID, TA_ADDTOGRID_ADDED,
            TATT_SCALE_2D, motions.add);
        remove = ReadThemeMotion(api, animations, timings, TAS_DELETEFROMGRID, TA_DELETEFROMGRID_DELETED,
            TATT_SCALE_2D, motions.remove);
        expand = ReadThemeMotion(api, animations, timings, TAS_EXPAND, TA_EXPAND_AFFECTED,
            TATT_TRANSLATE_2D, motions.expand);
        pushed = ReadThemeMotion(api, animations, timings, TAS_ADDTOGRID, TA_ADDTOGRID_AFFECTED,
            TATT_TRANSLATE_2D, motions.pushed);
        closed = ReadThemeMotion(api, animations, timings, TAS_DELETEFROMGRID, TA_DELETEFROMGRID_REMAINING,
            TATT_TRANSLATE_2D, motions.closed);
        ThemeMotion entering{};
        incoming = ReadThemeMotion(api, animations, timings, TAS_TRANSITIONCONTENT, TA_TRANSITIONCONTENT_INCOMING,
            TATT_TRANSLATE_2D, entering) && entering.fadeMs > 0;
        if (incoming) motions.incoming = entering;
        outgoing = ReadThemeMotion(api, animations, timings, TAS_TRANSITIONCONTENT, TA_TRANSITIONCONTENT_OUTGOING,
            TATT_OPACITY, motions.outgoing);
    }
    if (timings) api.close(timings);
    if (animations) api.close(animations);
    g_loadedMotions = motions;
    g_themeMotions.store(&g_loadedMotions, std::memory_order_release);
    Wh_Log(L"[THEME] add=%d (%d ms) remove=%d (%d ms) expand=%d (%d ms) pushed=%d (%d ms) closed=%d (%d ms) incoming=%d (%d ms, opacity %d+%d) outgoing=%d (%d ms)",
        add, motions.add.durationMs, remove, motions.remove.durationMs, expand, motions.expand.durationMs,
        pushed, motions.pushed.durationMs, closed, motions.closed.durationMs,
        incoming, motions.incoming.durationMs, motions.incoming.fadeStartMs, motions.incoming.fadeMs,
        outgoing, motions.outgoing.durationMs);
}

// -----------------------------------------------
// Estado de animacao
//
// g_unloading: sinaliza para threads em voo que o mod esta sendo
// descarregado. Threads checam isso antes de acessar estado global.
// -----------------------------------------------

static std::unordered_set<HWND>       g_animating;
#ifdef _WIN64
static bool EntranceVisible(HWND view);
static void FinishEntrance(HWND view);
#endif
struct SlideAnimation;
static std::unordered_map<HWND, std::shared_ptr<SlideAnimation>> g_slides;
static unsigned                       g_animationWorkers = 0;
static std::mutex                      g_animMtx;
static std::condition_variable         g_animDoneCv;
static std::atomic<bool>               g_unloading{false};

// Permite interromper imediatamente os workers quando o mod
// comeca a descarregar, evitando use-after-free com firstOpenDelay longo.
static std::mutex              g_sleepMtx;
static std::condition_variable g_sleepCv;

// -----------------------------------------------
// Transicao pendente por root window
//
// Gravada pelo hook de BrowseObject antes da navegacao executar.
// Consumida por Classify() quando o novo conteudo fica visivel.
// Expira apos 3s para evitar transicoes orfas.
// -----------------------------------------------

struct PendingNav {
    TransitionType type;
    ULONGLONG      timestamp;
    bool           consumed = false;
    bool           dcompPrepared = false;
};

static std::unordered_map<HWND, PendingNav> g_pendingNav;
static std::mutex                           g_pendingMtx;

static constexpr ULONGLONG PENDING_EXPIRE_MS = 3000;

// -----------------------------------------------
// Subclass de CabinetWClass para interceptar WM_APPCOMMAND
//
// Fallback para quando o PDB de explorerframe.dll nao esta disponivel
// (comum em builds Insider/Beta). Captura Back e Forward sem precisar
// de simbolo, usando a mensagem padrao do sistema.
//
// WM_APPCOMMAND dispara ANTES da navegacao, entao gravamos o tipo
// pendente antes do ShowWindow/SetWindowPos do novo conteudo disparar.
// hwnd no subclass proc = CabinetWClass = GetAncestor(content, GA_ROOT),
// o mesmo root que ConsumePendingTransition usa. Mapeamento correto.
// -----------------------------------------------

// Mensagens customizadas registadas via RegisterWindowMessageW para evitar
// colisao com WM_USER+N que CabinetWClass ou outros mods possam usar.
// Valores no range 0xC000-0xFFFF, unicos por processo.
static UINT WM_WH_REMOVE_SUBCLASS = 0;
static UINT WM_WH_ANIMATION_FRAME = 0;
static UINT WM_WH_BIND_REMOVAL = 0;


// Forward declarations -- definidos mais abaixo. O hook de navegacao e
// resolvido junto com os demais simbolos do explorerframe no worker de preparo.
using BrowseObject_t = HRESULT(WINAPI*)(void*, LPCITEMIDLIST, UINT);
static BrowseObject_t g_origBrowseObject = nullptr;
HRESULT WINAPI HookBrowseObject(void* pThis, LPCITEMIDLIST pidl, UINT wFlags);
namespace ItemStagger { static void RequestPreparation(); static void BindVisibleViews(HWND root); }
static constexpr UINT_PTR APPCOMMAND_SUBCLASS_ID = 0xFECA;

static std::unordered_set<HWND> g_subclassedWindows;
static std::mutex                g_subclassMtx;

// Estado de transicao de abas por PropertySheet.
// pendingOldIndex: indice capturado em TCN_SELCHANGING e consumido em Classify.
// -1 significa primeira abertura (Entrance) ou sem transicao pendente.
// hTab e buttonRowTop sao cacheados na primeira subclasse -- PropertySheets
// tem tamanho fixo, entao buttonRowTop nao muda durante a vida da janela.
struct PropSheetState {
    HWND hTab;            // SysTabControl32 cacheado
    int  buttonRowTop;    // posicao Y do row de botoes, cacheada na subclasse
    int  pendingOldIndex; // -1 = primeira abertura ou sem pendencia
};
static std::unordered_map<HWND, PropSheetState> g_propSheets;
static std::mutex                                g_propSheetMtx;

static constexpr UINT_PTR PROPSHEET_SUBCLASS_ID = 0xFECB;

static LRESULT CALLBACK ExplorerSubclassProc(HWND hwnd, UINT msg,
    WPARAM wp, LPARAM lp, DWORD_PTR) {
    if (msg == WM_APPCOMMAND && !g_unloading.load(std::memory_order_relaxed)) {
        int cmd = GET_APPCOMMAND_LPARAM(lp);
        if (cmd == APPCOMMAND_BROWSER_BACKWARD ||
            cmd == APPCOMMAND_BROWSER_FORWARD) {
            TransitionType type = (cmd == APPCOMMAND_BROWSER_BACKWARD)
                                  ? TransitionType::SlideBack
                                  : TransitionType::SlideForward;
            std::lock_guard<std::mutex> lk(g_pendingMtx);
            g_pendingNav[hwnd] = {type, GetTickCount64()};
        }
    }
    if (WM_WH_BIND_REMOVAL && msg == WM_WH_BIND_REMOVAL) {
        if (!g_unloading.load(std::memory_order_acquire)) ItemStagger::BindVisibleViews(hwnd);
        return 0;
    }
    // Solicitacao de remocao antes do DLL descarregar (enviada por Wh_ModBeforeUninit).
    if (msg == WM_WH_REMOVE_SUBCLASS) {
        WindhawkUtils::RemoveWindowSubclassFromAnyThread(hwnd, ExplorerSubclassProc);
        std::lock_guard<std::mutex> lk(g_subclassMtx);
        g_subclassedWindows.erase(hwnd);
        return 0;
    }
    if (msg == WM_DESTROY) {
        // RemoveWindowSubclassFromAnyThread garante que a subclass e
        // removida com os parametros correctos (SubclassProcWrapper + id).
        // Sem isso, a limpeza dependeria exclusivamente do auto-remove em
        // WM_NCDESTROY, o que e seguro mas atrasa a remocao.
        WindhawkUtils::RemoveWindowSubclassFromAnyThread(hwnd, ExplorerSubclassProc);
        {
            std::lock_guard<std::mutex> lk(g_pendingMtx);
            g_pendingNav.erase(hwnd);
        }
        {
            std::lock_guard<std::mutex> lk(g_subclassMtx);
            g_subclassedWindows.erase(hwnd);
        }
    }
    return DefSubclassProc(hwnd, msg, wp, lp);
}

// Subclass proc de PropertySheet: interceta TCN_SELCHANGING para capturar
// o indice da aba anterior antes do CommCtrl mostrar a nova pagina.
// Corre no UI thread do Explorer -- sem concorrencia com Classify.
static LRESULT CALLBACK PropSheetSubclassProc(HWND hwnd, UINT msg,
    WPARAM wp, LPARAM lp, DWORD_PTR) {
    if (msg == WM_NOTIFY && !g_unloading.load(std::memory_order_relaxed)) {
        auto* hdr = reinterpret_cast<NMHDR*>(lp);
        if (hdr && hdr->code == TCN_SELCHANGING) {
            std::lock_guard<std::mutex> lk(g_propSheetMtx);
            auto it = g_propSheets.find(hwnd);
            // Verificar que e o tab control correto (PropertySheet pode ter
            // outros controlos que emitem WM_NOTIFY).
            if (it != g_propSheets.end() && it->second.hTab == hdr->hwndFrom)
                it->second.pendingOldIndex = TabCtrl_GetCurSel(hdr->hwndFrom);
        }
    }
    if (msg == WM_WH_REMOVE_SUBCLASS) {
        WindhawkUtils::RemoveWindowSubclassFromAnyThread(hwnd, PropSheetSubclassProc);
        std::lock_guard<std::mutex> lk(g_propSheetMtx);
        g_propSheets.erase(hwnd);
        return 0;
    }
    if (msg == WM_DESTROY) {
        WindhawkUtils::RemoveWindowSubclassFromAnyThread(hwnd, PropSheetSubclassProc);
        std::lock_guard<std::mutex> lk(g_propSheetMtx);
        g_propSheets.erase(hwnd);
    }
    return DefSubclassProc(hwnd, msg, wp, lp);
}

// Subclasseia um PropertySheet na primeira vez que uma das suas tab pages
// e classificada para animacao. hTab e buttonRowTop sao cacheados para evitar
// enumeracao de filhos nas trocas subsequentes. Nao-op se ja subclassado.
static void TrySubclassPropSheet(HWND hwndSheet, HWND hTab, int buttonRowTop) {
    {
        std::lock_guard<std::mutex> lk(g_propSheetMtx);
        if (g_unloading.load(std::memory_order_acquire) || g_propSheets.count(hwndSheet)) return;
    }
    // Lock liberado antes da chamada -- SetWindowSubclassFromAnyThread pode
    // bloquear (SendMessage cross-thread) se hwndSheet estiver noutra thread;
    // segurar g_propSheetMtx durante isso travaria PropSheetSubclassProc,
    // Classify() e Wh_ModUninit ate a chamada retornar.
    if (!WindhawkUtils::SetWindowSubclassFromAnyThread(
            hwndSheet, PropSheetSubclassProc, PROPSHEET_SUBCLASS_ID)) return;
    // O snapshot do unload e feito sob o mesmo lock depois de g_unloading:
    // ou ele ve este registro, ou este caminho ve o unload e desfaz a subclass.
    bool unloading;
    {
        std::lock_guard<std::mutex> lk(g_propSheetMtx);
        unloading = g_unloading.load(std::memory_order_acquire);
        if (!unloading) g_propSheets[hwndSheet] = {hTab, buttonRowTop, -1};
    }
    if (unloading)
        WindhawkUtils::RemoveWindowSubclassFromAnyThread(hwndSheet, PropSheetSubclassProc);
}

static void TrySubclassExplorerWindow(HWND hwnd) {
    {
        std::lock_guard<std::mutex> lk(g_subclassMtx);
        if (g_unloading.load(std::memory_order_acquire) || g_subclassedWindows.count(hwnd)) return;
    }
    if (!WindhawkUtils::SetWindowSubclassFromAnyThread(
            hwnd, ExplorerSubclassProc, APPCOMMAND_SUBCLASS_ID)) {
        Wh_Log(L"[SUBCLASS] falhou para hwnd=%p", hwnd);
        return;
    }
    // Mesmo protocolo de TrySubclassPropSheet contra o snapshot do unload.
    bool unloading;
    {
        std::lock_guard<std::mutex> lk(g_subclassMtx);
        unloading = g_unloading.load(std::memory_order_acquire);
        if (!unloading) g_subclassedWindows.insert(hwnd);
    }
    if (unloading) {
        WindhawkUtils::RemoveWindowSubclassFromAnyThread(hwnd, ExplorerSubclassProc);
        return;
    }
    // O explorerframe pode carregar depois do worker iniciar; a primeira
    // janela o acorda para resolver os simbolos fora da UI.
    ItemStagger::RequestPreparation();
}

// -----------------------------------------------
// Batch por root window
// -----------------------------------------------

static constexpr ULONGLONG BATCH_WINDOW_MS = 500;

struct BatchInfo { ULONGLONG startAt, createdAt; bool first; };

static std::unordered_set<HWND>            g_rootSeen;
static std::unordered_map<HWND, BatchInfo> g_rootBatch;
static std::mutex                          g_rootMtx;

// first: a leva e a primeira da janela, aberta agora.
static ULONGLONG GetBatchStartAt(HWND root, bool* first = nullptr) {
    // Snapshot dos delays sob lock antes de adquirir g_rootMtx para
    // evitar inversao de ordem de lock (g_sLock -> g_rootMtx).
    int navDelay, firstDelay;
    AcquireSRWLockShared(&g_sLock);
    navDelay   = g_s.navigationDelay;
    firstDelay = g_s.firstOpenDelay;
    ReleaseSRWLockShared(&g_sLock);

    std::lock_guard<std::mutex> lk(g_rootMtx);
    // Limpeza periodica de HWNDs invalidos (janelas fechadas).
    // Executada no maximo uma vez a cada 10s para evitar IsWindow()
    // em pastas com muitos arquivos onde animacoes disparam frequentemente.
    static ULONGLONG lastCleanup = 0;
    ULONGLONG nowClean = GetTickCount64();
    if (nowClean - lastCleanup >= 10000) {
        lastCleanup = nowClean;
        for (auto it = g_rootSeen.begin();  it != g_rootSeen.end();  )
            it = IsWindow(*it)       ? ++it : g_rootSeen.erase(it);
        for (auto it = g_rootBatch.begin(); it != g_rootBatch.end(); )
            it = IsWindow(it->first) ? ++it : g_rootBatch.erase(it);
    }
    ULONGLONG now = GetTickCount64();
    auto it = g_rootBatch.find(root);
    if (it != g_rootBatch.end() && (now - it->second.createdAt) < BATCH_WINDOW_MS) {
        if (first) *first = it->second.first;
        return it->second.startAt;
    }
    bool      seen    = g_rootSeen.count(root) > 0;
    int       delay   = seen ? navDelay : firstDelay;
    g_rootSeen.insert(root);
    ULONGLONG startAt = now + (ULONGLONG)delay;
    g_rootBatch[root] = {startAt, now, !seen};
    if (first) *first = !seen;
    return startAt;
}

// -----------------------------------------------
// Eixo de animacao
// -----------------------------------------------

enum class AnimAxis { Vertical, Horizontal };

// -----------------------------------------------
// Deteccao de janelas
// -----------------------------------------------

static BOOL CALLBACK DetectFolderPayload(HWND child, LPARAM data) {
        wchar_t name[64]{};
        if (GetClassNameW(child, name, ARRAYSIZE(name)) &&
            (!wcscmp(name, L"DirectUIHWND") ||
             !wcscmp(name, L"FileExplorer_FolderViewIsland") ||
             !wcscmp(name, L"UIItemsView") || !wcscmp(name, L"ItemsView") ||
             !wcscmp(name, L"SysListView32"))) {
            *reinterpret_cast<bool*>(data) = true;
            return FALSE;
        }
        return TRUE;
}
static bool HasFolderPayload(HWND hwnd) {
    bool found = false;
    EnumChildWindows(hwnd, DetectFolderPayload, reinterpret_cast<LPARAM>(&found));
    return found;
}

static bool IsExplorerContent(HWND hwnd) {
    wchar_t c[128] = {}; RealGetWindowClassW(hwnd, c, 128);
    bool defView = !wcscmp(c, L"SHELLDLL_DefView");
    if (!defView && wcscmp(c, L"UIItemsView") && wcscmp(c, L"ItemsView"))
        return false;
    HWND root = GetAncestor(hwnd, GA_ROOT);
    wchar_t rc[64] = {}; RealGetWindowClassW(root, rc, 64);
    if (wcscmp(rc, L"CabinetWClass")) return false;
    // O DefView auxiliar do Painel de Controle nao hospeda a superficie:
    // ela pertence a um DUIViewWndClassName irmao. Um DefView ainda sendo
    // construido, sem esse irmao, continua elegivel para a entrance normal.
    if (defView && !HasFolderPayload(hwnd)) {
        HWND parent = GetParent(hwnd);
        wchar_t pc[64]{};
        RealGetWindowClassW(parent, pc, ARRAYSIZE(pc));
        if (!wcscmp(pc, L"ShellTabWindowClass")) {
            for (HWND child = GetWindow(parent, GW_CHILD); child;
                 child = GetWindow(child, GW_HWNDNEXT)) {
                wchar_t cc[64]{};
                RealGetWindowClassW(child, cc, ARRAYSIZE(cc));
                if (!wcscmp(cc, L"DUIViewWndClassName")) return false;
            }
        }
    }

    // Identidade canonica da pasta, usada pelo tracking de itens DirectUI.
    // O alvo visual e escolhido separadamente, sem duplicar host e payload.
    if (!defView) {
        for (HWND parent = GetParent(hwnd); parent && parent != root;
             parent = GetParent(parent)) {
            wchar_t pc[64]{};
            RealGetWindowClassW(parent, pc, 64);
            if (!wcscmp(pc, L"SHELLDLL_DefView")) return false;
        }
    }
    return true;
}

struct FolderChildSearch { PCWSTR name; HWND found; };
static BOOL CALLBACK FindFolderChildProc(HWND child, LPARAM data) {
    auto& search = *reinterpret_cast<FolderChildSearch*>(data);
    wchar_t name[64]{};
    if (GetClassNameW(child, name, ARRAYSIZE(name)) && !wcscmp(name, search.name)) {
        search.found = child;
        return FALSE;
    }
    return TRUE;
}
static HWND FindFolderChild(HWND view, PCWSTR className) {
    FolderChildSearch search{className, nullptr};
    EnumChildWindows(view, FindFolderChildProc, reinterpret_cast<LPARAM>(&search));
    return search.found;
}
static bool IsFolderIsland(HWND hwnd) {
    wchar_t name[64]{}, rootClass[64]{};
    GetClassNameW(hwnd, name, ARRAYSIZE(name));
    GetClassNameW(GetAncestor(hwnd, GA_ROOT), rootClass, ARRAYSIZE(rootClass));
    return !wcscmp(name, L"FileExplorer_FolderViewIsland") && !wcscmp(rootClass, L"CabinetWClass");
}
static HWND ResolveAnimationTarget(HWND hwnd) {
    if (!IsExplorerContent(hwnd)) return hwnd;
    if (HWND island = FindFolderChild(hwnd, L"FileExplorer_FolderViewIsland")) return island;
    // Um DefView ainda vazio aguarda o payload, em vez de mover o host.
    return HasFolderPayload(hwnd) ? hwnd : nullptr;
}

static bool IsNavPaneContent(HWND hwnd, bool animateNavPane) {
    if (!animateNavPane) return false;
    wchar_t c[128] = {}; RealGetWindowClassW(hwnd, c, 128);
    if (wcscmp(c, L"SysTreeView32") && wcscmp(c, L"UITreeView"))
        return false;
    HWND root = GetAncestor(hwnd, GA_ROOT);
    wchar_t rc[64] = {}; RealGetWindowClassW(root, rc, 64);
    return !wcscmp(rc, L"CabinetWClass");
}

static bool IsPropertyPage(HWND hwnd, bool animatePropertyPages) {
    if (!animatePropertyPages) return false;
    wchar_t c[128]; GetClassNameW(hwnd, c, 128);
    if (wcscmp(c, L"#32770")) return false;
    // Tab pages sao WS_CHILD do PropertySheet. Sub-dialogs owned (ex:
    // "Atributos Avancados") sao WS_POPUP top-level e nao pertencem ao
    // espaco de coordenadas cliente usado no slide das paginas filhas.
    if (!(GetWindowLongPtrW(hwnd, GWL_STYLE) & WS_CHILD)) return false;
    HWND parent = GetParent(hwnd);
    if (!parent) return false;
    wchar_t pc[128]; GetClassNameW(parent, pc, 128);
    if (wcscmp(pc, L"#32770")) return false;
    HWND child = GetWindow(parent, GW_CHILD);
    while (child) {
        wchar_t sc[64] = {}; GetClassNameW(child, sc, 64);
        if (!wcscmp(sc, L"SysTabControl32")) return true;
        child = GetWindow(child, GW_HWNDNEXT);
    }
    return false;
}

// -----------------------------------------------
// SetWindowRgn helpers
// -----------------------------------------------

// Oculta a janela antes de ShowWindow para evitar o flash do primeiro frame.
// SetWindowRgn assume ownership do HRGN em sucesso; libera em falha.
static void HideViaRgn(HWND hwnd) {
    HRGN empty = CreateRectRgn(0, 0, 0, 0);
    if (empty && !SetWindowRgn(hwnd, empty, FALSE))
        DeleteObject(empty);
}

// -----------------------------------------------
// DirectComposition fade overlay
//
// Substitui o fade CPU (WS_EX_LAYERED + SetLayeredWindowAttributes por frame)
// por um overlay DComp de opacidade 1->0, correndo inteiramente na GPU.
//
// Fluxo:
//   1. Antes de a navegacao trocar o conteudo: copia a area da janela, com o
//      material (Mica/Acrylic), numa miniatura congelada do DWM
//   2. Cria target DComp sobre o HWND com a copia
//   3. Anima opacidade via DComp
//   4. ShowWindow + ApplySlideFrame correm normalmente (sem BeginFade/SetAlpha/EndFade)
//   5. Worker leve destroi os recursos DComp apos a animacao
//
// Compativel com Mica, Acrylic e mods de transparencia porque:
//   - Nao aplica WS_EX_LAYERED na janela de conteudo
//   - O overlay e uma layer DComp separada, nao interfere com o backdrop DWM
// -----------------------------------------------

// WinUI Entrance: fade de saida de 150 ms numa timeline de 450 ms.
// A configuracao de duracao escala a mesma proporcao, inclusive na abertura.
static int CalcFadeDuration(int effectiveDuration) {
    return std::max(1, effectiveDuration / 3);
}

// Compensa o intervalo entre BrowseObject e ShowWindow para o bitmap antigo
// começar a desaparecer apenas quando a nova view ja estiver composta.
static constexpr int DCOMP_FADE_SYNC_MARGIN_MS = 32;
// Entradas preparadas em ApplySlideFrame (abertura e novas abas) recebem tempo
// suficiente para o compositor apresentar o hold e toda a transicao.
static constexpr int   ENTRANCE_DCOMP_HOLD_MS       = 48;

static ID3D11Device*               g_d3dDevice  = nullptr;
static IDXGIDevice*                g_dxgiDevice = nullptr;
static std::atomic<IDCompositionDesktopDevice*> g_dcDevice{nullptr};
// Mantem dcomp.dll carregada enquanto qualquer objeto criado por ela existir.
static HMODULE g_dcompModule = nullptr;
// Resolvido uma vez no init thread a partir de g_dcompModule; zerado antes do FreeLibrary.
using CompositorClockWaitFn = DWORD(WINAPI*)(UINT, const HANDLE*, DWORD);
static std::atomic<CompositorClockWaitFn> g_compositorClockWait{nullptr};

// Geometria da area de conteudo ainda composta pelo DWM, capturada antes
// da navegacao substituir o conteudo.
struct CapturedFrame {
    POINT ptScreen  = {};   // origem no ecra
    POINT ptInRoot  = {};   // offset do conteudo dentro do root (CabinetWClass)
    int   w         = 0;
    int   h         = 0;
};

struct DCompFadeAnim {
    IDCompositionTarget*      pTarget  = nullptr;
    IDCompositionVisual2*     pVisual  = nullptr;
    IDCompositionSurface*     pSurface = nullptr;
    // Miniaturas congeladas do DWM; pSurface so existe na copia reserva.
    IDCompositionVisual2*     pThumbs[5] = {};
    HTHUMBNAIL                thumbs[5] = {};
    int                       thumbCount = 0;
    IDCompositionEffectGroup* pEffect  = nullptr;
    // Cortina que acompanha a rolagem: faixas fixas em volta da area rolavel e,
    // dentro dela, a copia que se move (pMove), recortada nas duas camadas.
    IDCompositionVisual2*     pParts[6] = {};
    IDCompositionVisual2*     pMove    = nullptr;
    uint64_t                  generation = 0; // identifica instancia unica do fade
    int                       curtainHolders = 0; // > 0: cortina de devolucao ativa
    ULONGLONG                 curtainReadyAt = 0;
};

// Copia sem captura: uma miniatura do DWM da propria janela, congelada no quadro atual.
// O destino nao pode ser a janela de origem; uma auxiliar 1x1 oculta registra a
// miniatura, e o visual entra na arvore da janela do Explorer.
// A exportacao 147 da dwmapi nao e documentada: sem ela, vale a copia reserva.
using CreateSharedThumbnailFn = HRESULT(WINAPI*)(HWND, HWND, DWORD, DWM_THUMBNAIL_PROPERTIES*,
                                                 void*, void**, HTHUMBNAIL*);
using UnregisterThumbnailFn = HRESULT(WINAPI*)(HTHUMBNAIL);
static CreateSharedThumbnailFn g_createSharedThumbnail = nullptr; // publicados por g_thumbHost
static UnregisterThumbnailFn   g_unregisterThumbnail   = nullptr;
static std::atomic<HWND>       g_thumbHost{nullptr};
static std::thread*            g_thumbThread = nullptr;

static void ThumbHostProc() {
    HMODULE dwm = GetModuleHandleW(L"dwmapi.dll");
    if (!dwm) return;
    g_createSharedThumbnail = reinterpret_cast<CreateSharedThumbnailFn>(
        GetProcAddress(dwm, MAKEINTRESOURCEA(147)));
    g_unregisterThumbnail = reinterpret_cast<UnregisterThumbnailFn>(
        GetProcAddress(dwm, "DwmUnregisterThumbnail"));
    using SetAttributeFn = HRESULT(WINAPI*)(HWND, DWORD, LPCVOID, DWORD);
    auto setAttribute = reinterpret_cast<SetAttributeFn>(GetProcAddress(dwm, "DwmSetWindowAttribute"));
    if (!g_createSharedThumbnail || !g_unregisterThumbnail || !setAttribute) return;
    HWND host = CreateWindowExW(WS_EX_TOOLWINDOW | WS_EX_NOACTIVATE | WS_EX_NOREDIRECTIONBITMAP,
                                L"Static", L"", WS_POPUP, 0, 0, 1, 1, nullptr, nullptr, nullptr, nullptr);
    if (!host) return;
    const BOOL cloak = TRUE;
    setAttribute(host, DWMWA_CLOAK, &cloak, sizeof(cloak));
    ShowWindow(host, SW_SHOWNOACTIVATE);
    g_thumbHost.store(host, std::memory_order_release);
    MSG msg;
    while (!g_unloading.load(std::memory_order_acquire) && GetMessageW(&msg, nullptr, 0, 0) > 0)
        DispatchMessageW(&msg);
    g_thumbHost.store(nullptr, std::memory_order_release);
    DestroyWindow(host);
}

static bool AddFrozenThumbnail(IDCompositionDesktopDevice* dev, DCompFadeAnim& anim, HWND window,
                               const CapturedFrame& frame, IDCompositionVisual2* parent) {
    HWND host = g_thumbHost.load(std::memory_order_acquire);
    HWND root = GetAncestor(window, GA_ROOT);
    RECT rect{};
    if (!host || !root || anim.thumbCount >= 5 || !GetWindowRect(root, &rect)) return false;
    constexpr DWORD kThumbnailEnableComposition = 0x04000000, kThumbnailFreeze = 0x00100000;
    DWM_THUMBNAIL_PROPERTIES props{};
    props.dwFlags = DWM_TNP_VISIBLE | DWM_TNP_RECTDESTINATION | DWM_TNP_RECTSOURCE |
                    kThumbnailEnableComposition | kThumbnailFreeze;
    props.fVisible = TRUE;
    props.rcDestination = {0, 0, frame.w, frame.h};
    const int x = frame.ptScreen.x - rect.left, y = frame.ptScreen.y - rect.top;
    props.rcSource = {x, y, x + frame.w, y + frame.h};
    const int i = anim.thumbCount;
    HRESULT hr = g_createSharedThumbnail(host, root, 0, &props, dev,
        reinterpret_cast<void**>(&anim.pThumbs[i]), &anim.thumbs[i]);
    if (FAILED(hr) || !anim.pThumbs[i]) {
        Wh_Log(L"[DComp] miniatura falhou: %08X", (unsigned)hr);
        return false;
    }
    ++anim.thumbCount;
    return SUCCEEDED(parent->AddVisual(anim.pThumbs[i], TRUE, nullptr));
}

// Com o Blur (accent) do Styler e do Translucent Windows, a miniatura sai com outra cor de
// fundo. A politica de accent nao pode ser lida; os dois mods deixam o tipo de fundo em AUTO.
static bool ThumbnailKeepsBackdrop(HWND window) {
    constexpr DWORD kSystemBackdropType = 38; // DWMWA_SYSTEMBACKDROP_TYPE
    int type = 0;
    using GetAttributeFn = HRESULT(WINAPI*)(HWND, DWORD, PVOID, DWORD);
    HMODULE dwm = GetModuleHandleW(L"dwmapi.dll");
    auto getAttribute = dwm ? reinterpret_cast<GetAttributeFn>(GetProcAddress(dwm, "DwmGetWindowAttribute")) : nullptr;
    HRESULT hr = getAttribute ? getAttribute(GetAncestor(window, GA_ROOT), kSystemBackdropType, &type, sizeof(type)) : E_FAIL;
    return FAILED(hr) || type != 0; // DWMSBT_AUTO
}

static void ReleaseFadeObjects(DCompFadeAnim& a) {
    if (a.pTarget) { a.pTarget->SetRoot(nullptr); a.pTarget->Release(); }
    if (a.pEffect)  a.pEffect->Release();
    for (IDCompositionVisual2* part : a.pParts) if (part) part->Release();
    if (a.pVisual)  a.pVisual->Release();
    if (a.pSurface) a.pSurface->Release();
    for (int i = 0; i < a.thumbCount; ++i) {
        a.pThumbs[i]->Release();
        g_unregisterThumbnail(a.thumbs[i]);
    }
    a = {};
}

static std::mutex                               g_dcFadeMtx;
static std::unordered_map<HWND, DCompFadeAnim>  g_dcFades;
static std::atomic<uint64_t>                    g_dcFadeGen{0}; // contador de geracao

// Worker de cleanup DComp: substitui thread detachada por navegacao por um
// unico thread de longa duracao. Elimina criacao de thread em navegacao rapida.
// A fila armazena refs de device AddRef'd -- sempre libertados no cleanup ou drain.
// hwndRoot e a chave usada para consultar g_dcFades no momento do cleanup.
// generation identifica a instancia exata do fade que este cleanup deve destruir --
// se a geracao no mapa nao bater (nova navegacao substituiu o fade), o cleanup
// apenas liberta o ref do device sem destruir o visual corrente.
struct PendingCleanup {
    HWND                        hwndRoot;
    IDCompositionDesktopDevice* dev;      // AddRef'd
    ULONGLONG                   destroyAt;
    uint64_t                    generation;
};
static std::vector<PendingCleanup> g_cleanupQueue;
static std::mutex                  g_cleanupMtx;
static std::condition_variable     g_cleanupCv;
static std::thread*                g_cleanupThread = nullptr;
static std::thread*                g_initThread    = nullptr; // D3D/DComp init em background

static bool CaptureContentFrame(HWND hwndContent, HWND root,
                                CapturedFrame& frame) {
    RECT rc{};
    if (!GetClientRect(hwndContent, &rc)) return false;

    int w = rc.right - rc.left;
    int h = rc.bottom - rc.top;
    if (w <= 1 || h <= 1) return false;

    POINT ptInRoot{0, 0};
    SetLastError(ERROR_SUCCESS);
    if (!MapWindowPoints(hwndContent, root, &ptInRoot, 1)) {
        DWORD error = GetLastError();
        if (error != ERROR_SUCCESS) return false;
    }

    POINT ptScreen{0, 0};
    if (!ClientToScreen(hwndContent, &ptScreen)) return false;

    frame = {ptScreen, ptInRoot, w, h};
    return true;
}

// Worker de cleanup: unico thread de longa duracao que substitui N threads
// detachadas. Dorme ate o proximo item ficar pronto, processa em batch,
// e drena a fila em shutdown (join ocorre antes de Wh_ModUninit libertar devices).
//
// Ordem de locks: StartDCompFade adquire g_dcFadeMtx como lock externo (cobre
// TODAS as chamadas DComp) e depois g_cleanupMtx (aninhado, para enfileirar).
// CleanupWorkerProc liberta g_cleanupMtx (lk.unlock) antes de adquirir
// g_dcFadeMtx para teardown -- nunca aninhados no worker, sem inversao.
static void CleanupWorkerProc() {
    std::unique_lock<std::mutex> lk(g_cleanupMtx);
    for (;;) {
        // Dorme enquanto a fila estiver vazia e o mod nao estiver a descarregar.
        g_cleanupCv.wait(lk, [] {
            return g_unloading.load(std::memory_order_relaxed) ||
                   !g_cleanupQueue.empty();
        });

        if (g_unloading.load(std::memory_order_relaxed)) {
            // Drenagem em shutdown: processar tudo imediatamente.
            // g_dcDevice ainda valido aqui -- join ocorre antes de Wh_ModUninit.
            std::vector<PendingCleanup> drain = std::move(g_cleanupQueue);
            lk.unlock();
            for (auto& c : drain) {
                std::lock_guard<std::mutex> lkf(g_dcFadeMtx);
                auto it = g_dcFades.find(c.hwndRoot);
                if (it != g_dcFades.end() &&
                    it->second.generation == c.generation) {
                    DCompFadeAnim a = it->second;
                    g_dcFades.erase(it);
                    ReleaseFadeObjects(a);
                    if (c.dev) { c.dev->Commit(); c.dev->Release(); }
                } else {
                    // Fade cancelado por nova navegacao (geracao diferente ou
                    // entrada ausente): resources ja libertados em StartDCompFade.
                    if (c.dev) c.dev->Release();
                }
            }
            return;
        }

        // Calcular o destroyAt mais proximo entre os itens pendentes.
        ULONGLONG nearest = (ULONGLONG)(~0ULL);
        for (auto& c : g_cleanupQueue)
            if (c.destroyAt < nearest) nearest = c.destroyAt;

        ULONGLONG now = GetTickCount64();
        if (now < nearest) {
            // Dorme ate o proximo item, uma notificacao (novo item, talvez com
            // destroyAt mais cedo) ou o stop; o topo do laco reavalia tudo.
            // Sem predicado: com ele, a notificacao de um novo item era ignorada.
            g_cleanupCv.wait_for(lk, std::chrono::milliseconds(nearest - now));
            continue;
        }

        // Coletar todos os itens cujo tempo chegou.
        std::vector<PendingCleanup> ready;
        now = GetTickCount64();
        for (auto it = g_cleanupQueue.begin(); it != g_cleanupQueue.end(); ) {
            if (it->destroyAt <= now) {
                ready.push_back(*it);
                it = g_cleanupQueue.erase(it);
            } else {
                ++it;
            }
        }
        lk.unlock();

        for (auto& c : ready) {
            std::lock_guard<std::mutex> lkf(g_dcFadeMtx);
            auto it = g_dcFades.find(c.hwndRoot);
            if (it != g_dcFades.end() &&
                it->second.generation == c.generation) {
                DCompFadeAnim a = it->second;
                g_dcFades.erase(it);
                ReleaseFadeObjects(a);
                if (c.dev) { c.dev->Commit(); c.dev->Release(); }
            } else {
                // Fade cancelado por nova navegacao rapida (geracao diferente
                // ou entrada ausente): resources ja libertados em
                // StartDCompFade. Libertar apenas o ref do device.
                if (c.dev) c.dev->Release();
            }
        }

        lk.lock();
    }
}

static bool SetCopyContent(IDCompositionDesktopDevice* dev, DCompFadeAnim& anim, HWND owner,
                           const CapturedFrame& frame, IDCompositionVisual2* visual) {
    return anim.pSurface ? SUCCEEDED(visual->SetContent(anim.pSurface))
                         : AddFrozenThumbnail(dev, anim, owner, frame, visual);
}

// Faixas fixas (cabecalho, barra de rolagem) em volta da area rolavel e, dentro
// dela, uma janela recortada com a copia movel, recortada tambem nas proprias
// coordenadas para a parte de fora da area nunca entrar com o deslocamento.
static bool BuildScrollCurtain(IDCompositionDesktopDevice* dev, DCompFadeAnim& anim, HWND owner,
                               const CapturedFrame& frame, RECT area) {
    RECT full{0, 0, frame.w, frame.h};
    if (!IntersectRect(&area, &area, &full)) return false;
    const RECT strips[4] = {
        {0, 0, frame.w, area.top}, {0, area.bottom, frame.w, frame.h},
        {0, area.top, area.left, area.bottom}, {area.right, area.top, frame.w, area.bottom}};
    int count = 0;
    auto add = [&](IDCompositionVisual2* parent, const RECT& clip, bool content) -> IDCompositionVisual2* {
        IDCompositionVisual2* visual = nullptr;
        if (FAILED(dev->CreateVisual(&visual))) return nullptr;
        anim.pParts[count++] = visual;
        D2D_RECT_F rect{(float)clip.left, (float)clip.top, (float)clip.right, (float)clip.bottom};
        if ((content && !SetCopyContent(dev, anim, owner, frame, visual)) ||
            FAILED(visual->SetClip(rect)) ||
            FAILED(parent->AddVisual(visual, TRUE, nullptr))) return nullptr;
        return visual;
    };
    for (const RECT& strip : strips)
        if (!IsRectEmpty(&strip) && !add(anim.pVisual, strip, true)) return false;
    IDCompositionVisual2* window = add(anim.pVisual, area, false);
    anim.pMove = window ? add(window, area, true) : nullptr;
    return anim.pMove != nullptr;
}

// Copia reserva: a duplicacao da saida entrega a composicao no formato dela (FP16 com
// HDR ou gerenciamento automatico de cores), copiada na GPU. Uma leitura GDI do ecra
// traria a versao SDR, que semitransparente muda de matiz. A janela que atravessa
// monitores leva so a parte do monitor que contem a maior parte dela (shown, em
// coordenadas do frame).
// A duplicacao espera o proximo quadro do DWM: a 60 Hz ou com a GPU ocupada, 50 ms era pouco.
static constexpr UINT kScreenDuplicationWaitMs = 100;
static bool DuplicateScreen(IDCompositionDesktopDevice* dev, const CapturedFrame& frame,
                            IDCompositionSurface** out, RECT& shown) {
    using Microsoft::WRL::ComPtr;
    RECT want{frame.ptScreen.x, frame.ptScreen.y, frame.ptScreen.x + frame.w, frame.ptScreen.y + frame.h};
    MONITORINFOEXW monitor{};
    monitor.cbSize = sizeof(monitor);
    auto unavailable = [](HRESULT hr) {
        Wh_Log(L"[DComp] duplicacao da saida falhou: %08X", (unsigned)hr);
        return false;
    };
    if (!GetMonitorInfoW(MonitorFromRect(&want, MONITOR_DEFAULTTONEAREST), &monitor)) return unavailable(E_FAIL);
    RECT part{};
    if (!IntersectRect(&part, &want, &monitor.rcMonitor)) return unavailable(E_INVALIDARG);
    ComPtr<IDXGIAdapter> adapter;
    if (!g_d3dDevice || !g_dxgiDevice || FAILED(g_dxgiDevice->GetAdapter(&adapter))) return unavailable(E_POINTER);
    ComPtr<IDXGIOutput5> output;
    DXGI_OUTPUT_DESC desc{};
    for (UINT i = 0; !output; ++i) {
        ComPtr<IDXGIOutput> candidate;
        // A saida em outro adaptador nao copia para a superficie deste dispositivo.
        if (FAILED(adapter->EnumOutputs(i, &candidate))) return unavailable(DXGI_ERROR_NOT_FOUND);
        if (SUCCEEDED(candidate->GetDesc(&desc)) && !wcscmp(desc.DeviceName, monitor.szDevice) &&
            FAILED(candidate.As(&output))) return unavailable(E_NOINTERFACE);
    }
    if (desc.Rotation != DXGI_MODE_ROTATION_IDENTITY && desc.Rotation != DXGI_MODE_ROTATION_UNSPECIFIED)
        return unavailable(DXGI_ERROR_UNSUPPORTED);
    const DXGI_FORMAT formats[] = {DXGI_FORMAT_R16G16B16A16_FLOAT, DXGI_FORMAT_B8G8R8A8_UNORM};
    ComPtr<IDXGIOutputDuplication> duplication;
    HRESULT hr = output->DuplicateOutput1(g_d3dDevice, 0, ARRAYSIZE(formats), formats, &duplication);
    DXGI_OUTDUPL_FRAME_INFO info{};
    ComPtr<IDXGIResource> resource;
    // Quadro sem LastPresentTime nao traz imagem: numa duplicacao nova a textura dele e
    // preta. Descarta e espera um com imagem, dentro do mesmo limite.
    const ULONGLONG deadline = GetTickCount64() + kScreenDuplicationWaitMs;
    while (SUCCEEDED(hr)) {
        const ULONGLONG now = GetTickCount64();
        hr = now < deadline ? duplication->AcquireNextFrame(UINT(deadline - now), &info, &resource)
                            : DXGI_ERROR_WAIT_TIMEOUT;
        if (FAILED(hr) || info.LastPresentTime.QuadPart) break;
        resource.Reset();
        duplication->ReleaseFrame();
    }
    if (FAILED(hr)) return unavailable(hr);
    bool copied = false;
    ComPtr<ID3D11Texture2D> desktop;
    D3D11_TEXTURE2D_DESC texture{};
    if (SUCCEEDED(resource.As(&desktop))) desktop->GetDesc(&texture);
    const RECT& origin = desc.DesktopCoordinates;
    D3D11_BOX box{UINT(part.left - origin.left), UINT(part.top - origin.top), 0,
                  UINT(part.right - origin.left), UINT(part.bottom - origin.top), 1};
    ComPtr<IDCompositionSurface> surface;
    ComPtr<ID3D11Texture2D> target;
    POINT offset{};
    if (desktop && box.right <= texture.Width && box.bottom <= texture.Height &&
        (texture.Format == DXGI_FORMAT_R16G16B16A16_FLOAT || texture.Format == DXGI_FORMAT_B8G8R8A8_UNORM) &&
        SUCCEEDED(dev->CreateSurface((UINT)frame.w, (UINT)frame.h, texture.Format, DXGI_ALPHA_MODE_IGNORE, &surface)) &&
        SUCCEEDED(surface->BeginDraw(nullptr, __uuidof(ID3D11Texture2D), reinterpret_cast<void**>(target.GetAddressOf()), &offset))) {
        ComPtr<ID3D11DeviceContext> context;
        g_d3dDevice->GetImmediateContext(&context);
        context->CopySubresourceRegion(target.Get(), 0, offset.x + UINT(part.left - want.left), offset.y + UINT(part.top - want.top), 0,
                                       desktop.Get(), 0, &box);
        copied = SUCCEEDED(surface->EndDraw());
    }
    duplication->ReleaseFrame();
    if (!copied) return unavailable(E_FAIL);
    *out = surface.Detach();
    shown = {part.left - want.left, part.top - want.top, part.right - want.left, part.bottom - want.top};
    return true;
}

// Saida do slide: a copia da pasta antiga anda dentro da area dela, que fica recortada.
struct PageExit {
    float offset; // em pixels, com sinal
    bool fade;    // apaga na segunda metade; sem ele, some no fim do movimento
};
static HRESULT AnimateExit(IDCompositionDesktopDevice* dev, IDCompositionVisual2* visual,
                           double delay, double seconds, float offset) {
    constexpr int kSteps = 16;
    Microsoft::WRL::ComPtr<IDCompositionAnimation> move;
    HRESULT hr = dev->CreateAnimation(&move);
    if (SUCCEEDED(hr) && delay > 0.) hr = move->AddCubic(0., 0.f, 0.f, 0.f, 0.f);
    const double step = seconds / kSteps;
    for (int i = 0; SUCCEEDED(hr) && i < kSteps; ++i) {
        double from = SplineEase(kSlideExitSpline, double(i) / kSteps);
        double to = SplineEase(kSlideExitSpline, double(i + 1) / kSteps);
        hr = move->AddCubic(delay + i * step, float(offset * from), float(offset * (to - from) / step), 0.f, 0.f);
    }
    if (SUCCEEDED(hr)) hr = move->End(delay + seconds, offset);
    return SUCCEEDED(hr) ? visual->SetOffsetX(move.Get()) : hr;
}

// Prepara o overlay DComp sobre a janela-alvo de conteudo ou navegacao.
// Chamado em BrowseObject (conteudo antigo ainda visivel) para garantir
// que o overlay esta commitado antes de qualquer nova janela aparecer.
// hwndRoot: CabinetWClass para a pasta, ou HWND da arvore para o painel.
// frame: area copiada, com o material da janela (Mica/Acrylic).
// aboveChildWindows=TRUE e usado apenas nas entradas criadas em ApplySlideFrame:
// o bitmap precisa ficar acima da nova ItemsView para o crossfade ser visivel.
// BrowseObject mantem FALSE para preservar o empilhamento das navegacoes.
// waitFrozen: o conteudo pode mudar logo apos o retorno; ate o DWM receber o commit, a
// miniatura ainda acompanharia a troca.
static bool StartDCompFade(HWND hwndRoot, CapturedFrame frame,
                           int fadeMs, int startDelayMs,
                           bool aboveChildWindows, const RECT* scrollArea = nullptr,
                           bool waitFrozen = true, const PageExit* exit = nullptr) {
    // Serializar TODAS as chamadas DComp no device e nos seus objectos.
    // DirectComposition nao e internamente thread-safe; sem este lock, o
    // cleanup worker pode chamar SetRoot/Release/Commit concorrentemente
    // com a criacao de um novo fade, corrompendo o estado de composicao.
    //
    // O device e lido AQUI DENTRO, ja com o lock adquirido, de proposito --
    // Wh_ModUninit tambem liberta g_dcDevice sob este mesmo mutex, entao ler
    // o ponteiro fora do lock deixaria uma janela onde StartDCompFade guarda
    // um dcDev valido no momento da leitura mas Wh_ModUninit o liberta antes
    // do lkDC ser adquirido, e as chamadas abaixo usariam um ponteiro solto
    // (use-after-free). Ler dentro do lock fecha essa janela: ou esta funcao
    // termina antes de Wh_ModUninit conseguir o lock, ou Wh_ModUninit ja
    // zerou g_dcDevice antes desta leitura e caimos no fallback abaixo.
    std::lock_guard<std::mutex> lkDC(g_dcFadeMtx);

    IDCompositionDesktopDevice* dcDev = g_dcDevice.load(std::memory_order_acquire);
    if (!dcDev || frame.w <= 0 || frame.h <= 0) {
        return false;
    }

    // Cancelar fade anterior neste root se existir.
    {
        auto it = g_dcFades.find(hwndRoot);
        if (it != g_dcFades.end()) {
            DCompFadeAnim prev = it->second;
            g_dcFades.erase(it);
            ReleaseFadeObjects(prev);
            dcDev->Commit();
        }
    }

    // Miniatura primeiro; a duplicacao so entra se ela nao existir ou falhar.
    DCompFadeAnim anim;
    HRESULT hr = S_OK;
    RECT shown{0, 0, frame.w, frame.h};
    bool ready = false;
    for (bool thumbnail : {true, false}) {
        if (thumbnail ? !g_thumbHost.load(std::memory_order_acquire) || !ThumbnailKeepsBackdrop(hwndRoot)
                      : !DuplicateScreen(dcDev, frame, &anim.pSurface, shown)) continue;
        ready = SUCCEEDED(dcDev->CreateTargetForHwnd(hwndRoot, aboveChildWindows ? TRUE : FALSE, &anim.pTarget)) &&
                SUCCEEDED(dcDev->CreateVisual(&anim.pVisual)) &&
                (!exit || (SUCCEEDED(dcDev->CreateVisual(&anim.pParts[0])) &&
                           SUCCEEDED(anim.pVisual->AddVisual(anim.pParts[0], TRUE, nullptr)) &&
                           SUCCEEDED(AnimateExit(dcDev, anim.pParts[0], startDelayMs / 1000., fadeMs / 1000., exit->offset)))) &&
                (scrollArea ? BuildScrollCurtain(dcDev, anim, hwndRoot, frame, *scrollArea)
                            : SetCopyContent(dcDev, anim, hwndRoot, frame, exit ? anim.pParts[0] : anim.pVisual));
        if (ready) break;
        ReleaseFadeObjects(anim);
    }
    if (!ready) return false;
    anim.pVisual->SetOffsetX((float)frame.ptInRoot.x);
    anim.pVisual->SetOffsetY((float)frame.ptInRoot.y);
    // So a parte copiada: fora dela a superficie nao tem conteudo definido.
    if (exit || shown.left > 0 || shown.top > 0 || shown.right < frame.w || shown.bottom < frame.h) {
        D2D_RECT_F clip{(float)shown.left, (float)shown.top, (float)shown.right, (float)shown.bottom};
        if (FAILED(anim.pVisual->SetClip(clip)) || (exit && FAILED(anim.pParts[0]->SetClip(clip)))) {
            ReleaseFadeObjects(anim);
            return false;
        }
    }

    IDCompositionEffectGroup* pEffect = nullptr;
    hr = dcDev->CreateEffectGroup(&pEffect);
    if (FAILED(hr) || !pEffect) {
        ReleaseFadeObjects(anim);
        return false;
    }

    IDCompositionAnimation* pOpacity = nullptr;
    hr = dcDev->CreateAnimation(&pOpacity);
    if (FAILED(hr) || !pOpacity) {
        pEffect->Release();
        ReleaseFadeObjects(anim);
        return false;
    }

    const double totalSec = (startDelayMs + fadeMs) / 1000.0;
    const double durSec   = exit ? fadeMs / 2000.0 : fadeMs / 1000.0;
    const double delaySec = totalSec - durSec;
    if (delaySec > 0.0)
        hr = pOpacity->AddCubic(0.0, 1.0f, 0.0f, 0.0f, 0.0f);
    // O hold sincroniza o crossfade com o inicio da nova view.
    if (SUCCEEDED(hr) && (!exit || exit->fade))
        hr = pOpacity->AddCubic(delaySec, 1.0f,
                               (float)(-1.0 / durSec), 0.0f, 0.0f);
    if (SUCCEEDED(hr)) hr = pOpacity->End(totalSec, 0.0f);
    if (SUCCEEDED(hr)) hr = pEffect->SetOpacity(pOpacity);
    pOpacity->Release();
    if (FAILED(hr)) {
        pEffect->Release();
        ReleaseFadeObjects(anim);
        return false;
    }

    hr = anim.pVisual->SetEffect(pEffect);
    if (FAILED(hr)) {
        pEffect->Release();
        ReleaseFadeObjects(anim);
        return false;
    }
    anim.pEffect = pEffect;

    hr = anim.pTarget->SetRoot(anim.pVisual);
    if (FAILED(hr)) {
        ReleaseFadeObjects(anim);
        return false;
    }

    hr = dcDev->Commit();
    if (FAILED(hr)) {
        ReleaseFadeObjects(anim);
        return false;
    }

    if (anim.thumbCount && waitFrozen) dcDev->WaitForCommitCompletion();

    // Atribuir geracao unica a esta instancia do fade.
    uint64_t gen = g_dcFadeGen.fetch_add(1, std::memory_order_relaxed);
    anim.generation = gen;
    g_dcFades[hwndRoot] = anim;

    // O overlay comeca imediatamente, como no caminho DComp original.
    dcDev->AddRef();
    {
        std::lock_guard<std::mutex> lk(g_cleanupMtx);
        g_cleanupQueue.push_back({hwndRoot, dcDev,
                                  GetTickCount64() +
                                      (ULONGLONG)(startDelayMs + fadeMs + 50),
                                  gen});
        g_cleanupCv.notify_one();
    }

    return true;
}

static bool HasDCompFade(HWND hwndRoot) {
    std::lock_guard<std::mutex> lk(g_dcFadeMtx);
    return g_dcFades.find(hwndRoot) != g_dcFades.end();
}

// -----------------------------------------------
// Cortina de devolucao composicao -> GDI
//
// Ao despromover uma camada, o DirectUI repinta o conteudo pelo GDI da janela
// filha enquanto o visual da camada sai pelo DirectComposition; os dois chegam
// ao DWM sem sincronia (frame vazio ou texto sobreposto). Uma copia opaca da
// view, no device do mod, cobre a troca ate o GDI ja reparado ser apresentado.
// -----------------------------------------------

static constexpr int CURTAIN_READY_MS  = 34;  // copia apresentada antes de despromover
static constexpr int CURTAIN_HOLD_MS   = 34;  // reparo GDI apresentado antes do fade
static constexpr int CURTAIN_FADE_MS   = 80;
static constexpr int CURTAIN_SAFETY_MS = 600; // retirada automatica se o owner nao liberar

static void DestroyFadeLocked(IDCompositionDesktopDevice* dcDev, DCompFadeAnim& a) {
    ReleaseFadeObjects(a);
    if (dcDev) dcDev->Commit();
}

// Retira na hora a cortina dessa view, inclusive ja em fade-out.
static void DropOverlay(HWND key) {
    std::lock_guard<std::mutex> lk(g_dcFadeMtx);
    auto it = g_dcFades.find(key);
    if (it == g_dcFades.end()) return;
    DCompFadeAnim dead = it->second;
    g_dcFades.erase(it);
    DestroyFadeLocked(g_dcDevice.load(std::memory_order_acquire), dead);
}

// Cortinas (inclusive em fade-out) das views desta thread.
static int CurtainViews(DWORD thread, HWND* out, int max) {
    int n = 0;
    std::lock_guard<std::mutex> lk(g_dcFadeMtx);
    for (const auto& [key, anim] : g_dcFades)
        if (anim.curtainReadyAt && n < max && GetWindowThreadProcessId(key, nullptr) == thread)
            out[n++] = key;
    return n;
}

// Menu (Win32 ou WinUI), tooltip ou popup da propria thread sobre a view entraria
// na copia e ficaria como fantasma ao fechar. Outras threads (barra de tarefas
// auto-oculta, outras janelas) nao contam: o primeiro plano ja as cobre.
// EnumWindows percorre uma lista tirada antes dos callbacks, de cima para baixo na
// ordem Z: um laco GetWindow(GW_HWNDPREV) pode ciclar se a ordem mudar no meio.
struct PopupSearch {
    HWND root;
    RECT area;
    DWORD thread;
    HRESULT(WINAPI* cloakedQuery)(HWND, DWORD, PVOID, DWORD);
    int visited;
    bool found;
};
static BOOL CALLBACK PopupSearchProc(HWND window, LPARAM data) {
    auto& search = *reinterpret_cast<PopupSearch*>(data);
    if (window == search.root || ++search.visited > 4096) return FALSE;
    RECT rect{}, overlap{};
    if (GetWindowThreadProcessId(window, nullptr) != search.thread || !IsWindowVisible(window) ||
        !GetWindowRect(window, &rect) || !IntersectRect(&overlap, &rect, &search.area)) return TRUE;
    DWORD cloaked = 0; // DWMWA_CLOAKED
    if (search.cloakedQuery && SUCCEEDED(search.cloakedQuery(window, 14, &cloaked, sizeof(cloaked))) && cloaked)
        return TRUE;
    search.found = true;
    return FALSE;
}
static bool PopupOverView(HWND view, HWND root) {
    using CloakedFn = HRESULT(WINAPI*)(HWND, DWORD, PVOID, DWORD);
    HMODULE dwm = GetModuleHandleW(L"dwmapi.dll");
    PopupSearch search{root, {}, GetWindowThreadProcessId(view, nullptr),
        dwm ? reinterpret_cast<CloakedFn>(GetProcAddress(dwm, "DwmGetWindowAttribute")) : nullptr, 0, false};
    if (!GetWindowRect(view, &search.area)) return false;
    EnumWindows(PopupSearchProc, reinterpret_cast<LPARAM>(&search));
    return search.found;
}

// A retirada de seguranca comeca em CURTAIN_SAFETY_MS desde a criacao.
static ULONGLONG CurtainSafetyAt(const DCompFadeAnim& a) {
    return a.curtainReadyAt - CURTAIN_READY_MS + CURTAIN_SAFETY_MS;
}

// Chamado no owner da view. Uma cortina ja levantada e compartilhada (contagem);
// generation identifica a instancia que cada dono deve liberar.
// scrollArea (coordenadas da view): a cortina nova pode acompanhar a rolagem.
static bool RaiseCurtain(HWND view, ULONGLONG& readyAt, uint64_t& generation,
                         const RECT* scrollArea = nullptr, bool leavesNow = false) {
    if (g_unloading.load(std::memory_order_acquire) || !IsWindowVisible(view)) return false;
    // A copia reserva vem da tela: outra janela sobre o Explorer entraria nela.
    HWND root = GetAncestor(view, GA_ROOT);
    if (!root || GetForegroundWindow() != root) return false;
    {
        std::lock_guard<std::mutex> lk(g_dcFadeMtx);
        auto it = g_dcFades.find(view);
        if (it != g_dcFades.end() && it->second.curtainHolders > 0) {
            // Perto da retirada de seguranca nao cobriria a devolucao; uma copia
            // nova copiaria a propria cortina.
            if (GetTickCount64() + CURTAIN_HOLD_MS + CURTAIN_FADE_MS + 100 >= CurtainSafetyAt(it->second))
                return false;
            ++it->second.curtainHolders;
            readyAt = it->second.curtainReadyAt;
            generation = it->second.generation;
            return true;
        }
    }
    if (PopupOverView(view, root)) return false;
    CapturedFrame frame;
    if (!CaptureContentFrame(view, view, frame) ||
        !StartDCompFade(view, frame, CURTAIN_FADE_MS, CURTAIN_SAFETY_MS, true, scrollArea,
                        leavesNow))
        return false;
    std::lock_guard<std::mutex> lk(g_dcFadeMtx);
    auto it = g_dcFades.find(view);
    if (it == g_dcFades.end()) return false;
    it->second.curtainHolders = 1;
    it->second.curtainReadyAt = readyAt = GetTickCount64() + CURTAIN_READY_MS;
    generation = it->second.generation;
    return true;
}

// Seguro em qualquer thread: so toca o device do mod.
static void LowerCurtain(HWND view, uint64_t generation, int holdMs = CURTAIN_HOLD_MS,
                         int fadeMs = CURTAIN_FADE_MS) {
    std::lock_guard<std::mutex> lk(g_dcFadeMtx);
    auto it = g_dcFades.find(view);
    if (it == g_dcFades.end() || it->second.generation != generation ||
        it->second.curtainHolders <= 0 || --it->second.curtainHolders)
        return;
    // No unload o worker de cleanup ja terminou; Wh_ModUninit libera a entrada.
    IDCompositionDesktopDevice* dcDev = g_dcDevice.load(std::memory_order_acquire);
    if (!dcDev || g_unloading.load(std::memory_order_acquire)) return;
    // Ja na retirada de seguranca: reanimar traria a copia antiga de volta.
    if (GetTickCount64() >= CurtainSafetyAt(it->second)) return;
    DCompFadeAnim& a = it->second;
    const double hold = holdMs / 1000.0, fade = fadeMs / 1000.0;
    IDCompositionAnimation* opacity = nullptr;
    HRESULT hr = dcDev->CreateAnimation(&opacity);
    if (SUCCEEDED(hr) && holdMs > 0) hr = opacity->AddCubic(0.0, 1.0f, 0.0f, 0.0f, 0.0f);
    if (SUCCEEDED(hr)) hr = opacity->AddCubic(hold, 1.0f, (float)(-1.0 / fade), 0.0f, 0.0f);
    if (SUCCEEDED(hr)) hr = opacity->End(hold + fade, 0.0f);
    if (SUCCEEDED(hr)) hr = a.pEffect->SetOpacity(opacity);
    if (opacity) opacity->Release();
    if (SUCCEEDED(hr)) hr = dcDev->Commit();
    if (FAILED(hr)) {
        Wh_Log(L"[DComp] retirada da cortina falhou: %08X", (unsigned)hr);
        DCompFadeAnim dead = a;
        g_dcFades.erase(it);
        DestroyFadeLocked(dcDev, dead);
        return;
    }
    dcDev->AddRef();
    std::lock_guard<std::mutex> lkq(g_cleanupMtx);
    g_cleanupQueue.push_back({view, dcDev,
        GetTickCount64() + (ULONGLONG)(holdMs + fadeMs + 50), a.generation});
    g_cleanupCv.notify_one();
}

// Cortina dessa geracao ainda na tela e capaz de acompanhar a rolagem.
static bool CurtainFollowable(HWND view, uint64_t generation) {
    std::lock_guard<std::mutex> lk(g_dcFadeMtx);
    auto it = g_dcFades.find(view);
    return it != g_dcFades.end() && it->second.generation == generation && it->second.pMove;
}

// Mais um dono para a cortina que acompanha a rolagem, se ela ainda cobrir a devolucao.
static bool HoldCurtain(HWND view, uint64_t generation, ULONGLONG& readyAt) {
    std::lock_guard<std::mutex> lk(g_dcFadeMtx);
    auto it = g_dcFades.find(view);
    if (it == g_dcFades.end() || it->second.generation != generation || !it->second.pMove ||
        it->second.curtainHolders <= 0 ||
        GetTickCount64() + CURTAIN_HOLD_MS + CURTAIN_FADE_MS + 100 >= CurtainSafetyAt(it->second))
        return false;
    ++it->second.curtainHolders;
    readyAt = it->second.curtainReadyAt;
    return true;
}

// Desloca a copia movel; dx/dy fora da area a escondem sem tirar as faixas fixas.
static bool OffsetCurtain(HWND view, uint64_t generation, int dx, int dy) {
    std::lock_guard<std::mutex> lk(g_dcFadeMtx);
    auto it = g_dcFades.find(view);
    IDCompositionDesktopDevice* dcDev = g_dcDevice.load(std::memory_order_acquire);
    if (!dcDev || it == g_dcFades.end() || it->second.generation != generation || !it->second.pMove)
        return false;
    HRESULT hr = it->second.pMove->SetOffsetX((float)dx);
    if (SUCCEEDED(hr)) hr = it->second.pMove->SetOffsetY((float)dy);
    if (SUCCEEDED(hr)) hr = dcDev->Commit();
    return SUCCEEDED(hr);
}

// Rolagem do conteudo (definida depois de ItemStagger).
static void HandleContentScroll();

// Navegacao: o conteudo antigo nao pode permanecer sobre a pagina nova.
static void DropCurtain(HWND view) {
    std::lock_guard<std::mutex> lk(g_dcFadeMtx);
    auto it = g_dcFades.find(view);
    // Inclui a cortina ja em fade-out (sem donos): a view so e chave de cortinas.
    if (it == g_dcFades.end() || !it->second.curtainReadyAt) return;
    DCompFadeAnim dead = it->second;
    g_dcFades.erase(it);
    DestroyFadeLocked(g_dcDevice.load(std::memory_order_acquire), dead);
}



// -----------------------------------------------
// Revelacao por item: escala nativa DirectUser, nunca X/Y ou margens.
// DOCUMENTED EXCEPTION: DirectUser actions sao o frame source dos elementos
// sem HWND; OnDestroy e DeleteHandle cobrem elemento e contexto destruido.
struct AnimationTimeline {
    ULONGLONG tickOrigin = 0;
    std::chrono::steady_clock::time_point origin{};
    void Init() {
        origin = std::chrono::steady_clock::now();
        tickOrigin = GetTickCount64();
    }
    double Now() const {
        // Steady clock/QPC evita passos de GetTickCount64 em monitores rapidos.
        return double(tickOrigin) + std::chrono::duration<double, std::milli>(
            std::chrono::steady_clock::now() - origin).count();
    }
};
namespace ItemStagger {
#ifdef _WIN64
#define STAGGER_MEMBER
#else
#define STAGGER_MEMBER __thiscall
#endif
struct Action {
    DWORD size;
    float delay, duration, period;
    int repeat;
    DWORD pause;
    void (WINAPI* callback)(void*);
    void* data;
};
static_assert(sizeof(Action) == (sizeof(void*) == 8 ? 0x28 : 0x20));
using DisplayFn = HRESULT(WINAPI*)(HANDLE, void*, void*);
using DestroyFn = void(STAGGER_MEMBER*)(void*);
using GetClassFn = PCWSTR(STAGGER_MEMBER*)(void*, void**);
using ReleaseFn = void(STAGGER_MEMBER*)(void*);
using NodeFn = HANDLE(STAGGER_MEMBER*)(void*);
using ParentFn = void*(STAGGER_MEMBER*)(void*);
using AlphaGetFn = int(STAGGER_MEMBER*)(void*);
using AlphaSetFn = HRESULT(STAGGER_MEMBER*)(void*, int);
using IdFn = WORD(STAGGER_MEMBER*)(void*);
using RootBoundsFn = HRESULT(STAGGER_MEMBER*)(void*, RECT*);
using GetPairFn = BOOL(WINAPI*)(HANDLE, float*, float*);
using SetPairFn = BOOL(WINAPI*)(HANDLE, float, float);
using RotationFn = BOOL(WINAPI*)(HANDLE, float*);
using RectFn = BOOL(WINAPI*)(HANDLE, RECT*, DWORD);
using HwndFn = HWND(WINAPI*)(void*);
using CreateActionFn = HANDLE(WINAPI*)(const Action*);
using DeleteFn = BOOL(WINAPI*)(HANDLE);
using InvalidateFn = BOOL(WINAPI*)(HANDLE);
using GadgetStyleFn = DWORD(WINAPI*)(HANDLE);
using LayerRefFn = BOOL(WINAPI*)(HANDLE);
using GadgetVisualFn = BOOL(WINAPI*)(UINT, HANDLE, void**, void**, void**);
// ABI privada do simbolo DuVisual::xrDrawFull(PaintInfo*). Copiar o contexto
// completo: o nativo tambem consulta origem e modo de desenho da camada.
struct NativePaintInfo {
    const RECT* dirty;
    const RECT* bounds;
    void* surface;
    void* transform;
    void* inverseTransform;
    BOOL buffered;
    BOOL useAlpha;
    POINT origin;
    BOOL drawingLayer;
};
static_assert(offsetof(NativePaintInfo, useAlpha) == (sizeof(void*) == 8 ? 0x2c : 0x18));
static_assert(sizeof(NativePaintInfo) == (sizeof(void*) == 8 ? 0x40 : 0x28));
using DrawFullFn = void(STAGGER_MEMBER*)(HANDLE, NativePaintInfo*);
static DrawFullFn originalDrawFull;
static std::atomic<bool> alphaPaintLive{false};
namespace Removal {
static void Bind(HWND view);
static void Observe(void* item, HWND view);
static void ObservePaint(void* element);
static void Destroy(void* element);
static void CancelView(HWND view);
static void ContextGone();
static void Reclaim();
static bool Active();
static int Views(HWND* out, int max);
static bool NeedsAlpha(HANDLE node, HWND* view = nullptr);
static bool Stage();
static void Enable(bool ready);
static void Uninit();
}
static DisplayFn originalDisplay;
static DestroyFn originalDestroy;
static DeleteFn originalDelete;
static GetClassFn getClass;
static ReleaseFn releaseValue;
static NodeFn getNode;
static ParentFn getParent;
static AlphaGetFn getAlpha;
static AlphaSetFn setAlpha;
static IdFn getId; // opcional: sem ele, pasta vazia espera o limite de conteudo
static RootBoundsFn rootBounds; // opcional: sem ele, a rolagem cancela sem cortina
static GetPairFn getScale, getCenter;
static SetPairFn setScale, setCenter;
static RotationFn getRotation;
static RectFn getRect;
static HwndFn getHwnd;
static CreateActionFn createAction;
static InvalidateFn invalidate;
static GadgetStyleFn getGadgetStyle, getGadgetFlags;
static LayerRefFn addLayeredRef, releaseLayeredRef;
static GadgetVisualFn getGadgetVisual;
static bool NativeCompositionAvailable() {
    return originalDrawFull && getGadgetStyle && getGadgetFlags &&
        addLayeredRef && releaseLayeredRef && getGadgetVisual;
}
// O device nativo pertence ao contexto DUI. Chamadas e referencias do mod
// ficam no owner; o mutex tambem serializa o descarte de um owner encerrado.
static std::mutex compositionMutex;
struct CompositionState {
    Microsoft::WRL::ComPtr<IDCompositionDevice> device;
    Microsoft::WRL::ComPtr<IDCompositionVisual> parent, content, bridge;
    Microsoft::WRL::ComPtr<IDCompositionVisual> clip; // parado em volta da ponte, so em itens deslocados
    Microsoft::WRL::ComPtr<IDCompositionScaleTransform> transform;
    Microsoft::WRL::ComPtr<IDCompositionAnimation> curve;
    Microsoft::WRL::ComPtr<IDCompositionAnimation> opacityCurve;
    Microsoft::WRL::ComPtr<IDCompositionAnimation> pageX, pageY;
    Microsoft::WRL::ComPtr<IDCompositionEffectGroup> opacity;
    bool layerRef = false, contentRemoved = false, contentInBridge = false, bridgeAttached = false;
    ULONGLONG curveStart = 0, finishAt = 0;
};
static void DeleteComposition(CompositionState* state) {
    std::lock_guard<std::mutex> lock(compositionMutex);
    delete state;
}
static HMODULE duiModule, duserModule, itemModule;
static void* nativeItemVtable;
static void* nativeHeaderVtable; // cabecalho de grupo
static std::mutex setupMutex;
static std::atomic<bool> live{false}, stopping{false};
static std::atomic<bool> setupAttempted{false};
// O explorerframe e resolvido uma unica vez, numa so chamada: listas
// diferentes no mesmo modulo invalidariam o cache de simbolos do Windhawk.
static std::atomic<bool> frameResolved{false};
static std::atomic<bool> removalAttempted{false};
static std::mutex preparationMutex;
static std::condition_variable preparationCv;
// Apenas os callbacks de lifecycle do Windhawk criam/joinam este worker.
// O ponteiro trivial tambem evita abort no teardown CRT do processo.
static std::thread* preparationThread = nullptr;
static std::atomic<bool> preparationRunning{false}, preparationFailed{false};
static bool preparationStop = true, preparationRequested = false, preparationDone = true;
enum { Free, Reserved, Busy };
constexpr int kMembers = 192;
constexpr int kFirstBatchWaitMs = 750;
// Sem simbolos em cache, a primeira view nao fica vazia esperando o download.
constexpr int kPreparationWaitMs = 250;
// AddDeleteThemeTransition calls TAS_ADDTOGRID / TA_ADDTOGRID_ADDED even
// for list contexts (WinUI LayoutTransition_partial.cpp). ThemeGenerator
// obtains these transforms from the Windows "Animations" theme. The extra
// 300/600 ms collection-reflow choreography is not a folder page transition.
static int ThemeTime(int nativeMs, int totalMs) {
    return std::max(1, int((int64_t(nativeMs) * std::max(1, totalMs) + 225) / 450));
}
// Folder entrance already has a preparation hold. Keep the native curve,
// shortening only AddToGrid's additional 166 ms delay to 80 ms.
static int AddHoldDuration(int totalMs) { return ThemeTime(80, totalMs); }
static int GrowDuration(int totalMs) { return ThemeTime(CurrentThemeMotions().add.durationMs, totalMs); }
static int DeleteDuration(int totalMs) { return ThemeTime(CurrentThemeMotions().remove.durationMs, totalMs); }
struct Member {
    void* element = nullptr;
    HANDLE node = nullptr;
    float last = 1.f, centerX = 0.f, centerY = 0.f;
    ULONGLONG start = 0;
    bool done = false;
    bool modified = false, centerModified = false;
    bool repaintPending = false;
    bool parentRepaintPending = false;
    int lastAlpha = 255;
    bool alphaModified = false;
    // Ponteiro trivial: o CRT do processo nao deve liberar interfaces de um
    // contexto DUI ja destruido. Lifecycle e OnDestroy descartam no owner.
    CompositionState* composition = nullptr;
    bool compositionTried = false;
    bool nameFrame = false; // moldura da caixa de renomear: so opacidade, a janela dentro nao escala
    POINT shift{}; // itens deslocados: distancia da posicao antiga, em pixels
    bool painted = false; // a camada ja recebeu o conteudo
    bool settled = false; // curva composta terminada, aguardando a devolucao do grupo
};
struct Group {
    std::atomic<int> state{Free};
    std::atomic<DWORD> owner{0};
    HANDLE ownerHandle = nullptr;
    // Apenas o owner acessa estes campos; o scanner le so state/ownerHandle.
    HANDLE action = nullptr;
    HWND view = nullptr;
    HWND list = nullptr; // DirectUIHWND da lista, onde a marca de pintura das camadas vai
    ULONGLONG reveal = 0, acceptUntil = 0;
    ULONGLONG firstBatch = 0, waitUntil = 0;
    ULONGLONG sequenceEnd = 0;
    ULONGLONG deadlineAt = 0;
    int growMs = 1, holdMs = 0, maxDelay = 0, stepMs = 20, count = 0, collectMs = 0;
    int scheduled = 0;
    float fromScale = kThemeFallback.add.scale;
    Spline spline = kEntranceSpline;
    bool frameDriven = false;
    bool useComposition = false, compositionFailureLogged = false;
    bool pageMotion = false;
    bool content = false; // pagina de uma troca de tamanho, modo ou Atualizar (namespace Content)
    int fadeMs = 1, coverMs = 1; // entrada do novo e saida do antigo; holdMs atrasa a entrada
    uint64_t cover = 0; // copia do conteudo antigo, ate a entrada comecar
    bool moves = false; // itens deslocados por um arquivo novo ou excluido (namespace Shift)
    bool additions = false; // arquivos novos numa pasta ja aberta (namespace Added)
    HWND nameBox = nullptr; // caixa de renomear que acompanha a entrada de um deles
    HWND nativeNameBox = nullptr; // caixa que ja apareceu e nao volta a se esconder
    POINT pageOffset{};
    AnimationTimeline timeline;
    bool canceling = false;
    bool repairing = false;
    unsigned repairPass = 0;
    // Devolucao natural: cortina levantada uma vez e despromocao a partir de handoffAt (tick).
    bool curtain = false, handoffReady = false, awaitingHandoff = false;
    ULONGLONG handoffAt = 0;
    // Pagina: um item ja concluiu sua pintura nativa sob a ponte preparada.
    bool contentPainted = false;
    unsigned serial = 0;
    uint64_t curtainGeneration = 0;
    // Pagina: container inteiro, se o LineScroller registrado nao puder ser promovido.
    void* pageFallback = nullptr;
    Member members[kMembers];
};
static Group groups[16];
static SRWLOCK ownerLock = SRWLOCK_INIT;
static std::atomic<int> busy{0};
// Cortina que acompanha a rolagem (definida depois de Removal). A distancia
// rolada vem dos proprios itens: a barra usa unidades por secao, e o container
// do LineScroller salta em linhas inteiras.
namespace Follow {
struct Ref { void* element; void* identity; LONG left, top; };
struct Setup { RECT area; Ref refs[4]; int count; };
static bool Prepare(HWND view, Setup& setup);
static bool Register(HWND view, uint64_t generation, const Setup& setup);
static bool Follows(HWND view, uint64_t* generation = nullptr);
static void Update();
static void TrackPaint(void* element);
static void Forget(void* element);
static void ForgetThread();
static void ClearTracked();
static bool Any();
}
namespace Added {
static bool OnPaint(void* element);
static void FrameNameBox(Group& group, double now);
static void ShowNameBox(Group& group);
}
namespace Content {
static thread_local bool applying; // layout da troca em andamento nesta thread
static bool Settling();
}
namespace Shift {
static void Frame(Group& group);
static void Forget(Group& group);
static void Signal(void* collection, bool removal);
static void Cover();
static bool Holding(HWND view);
}
static thread_local bool inPaint;
// Movimento DirectUI por composicao nativa; desligado, as paginas so usam o fade.
static bool MotionEnabled() {
    AcquireSRWLockShared(&g_sLock);
    bool enabled = g_s.motion;
    ReleaseSRWLockShared(&g_sLock);
    return enabled;
}
static float FromScale(const Group& group, const Member& member) {
    return member.nameFrame ? 1.f : group.fromScale;
}
static bool Enabled() {
    AcquireSRWLockShared(&g_sLock);
    bool enabled = g_s.stagger && g_s.motion;
    ReleaseSRWLockShared(&g_sLock);
    return enabled;
}
static bool StylerTextCurveEnabled() {
    AcquireSRWLockShared(&g_sLock);
    bool enabled = g_s.stylerTextCompatibility;
    ReleaseSRWLockShared(&g_sLock);
    return enabled;
}
static bool IsItemClass(PCWSTR name) {
    // Classes do UIFILE ExplorerFrame 40960, nao filhos checkbox/syncstatus
    // nem cabecalhos UIGroupItem, que usam item.general.grouped.
    return name && (!wcscmp(name, L"item.icons") ||
        !wcscmp(name, L"item.details") || !wcscmp(name, L"item.smallicons") ||
        !wcscmp(name, L"item.list") || !wcscmp(name, L"item.list.grouped") ||
        !wcscmp(name, L"item.tiles") || !wcscmp(name, L"item.tiles.frequent") ||
        !wcscmp(name, L"item.tiles.recent") || !wcscmp(name, L"item.smart.alpha") ||
        !wcscmp(name, L"item.smart.beta") || !wcscmp(name, L"item.smart.gamma") ||
        !wcscmp(name, L"item.smart.delta"));
}

static void* FindPaintedItem(void* element, int* ancestorDepth) {
    // Um item sem fundo/conteudo proprio pode nao receber Paint. O icone,
    // texto ou checkbox ainda pinta: animar seu ancestral, nunca esse filho.
    for (int depth = 0; element && depth < 8; ++depth) {
        void* value = nullptr;
        PCWSTR name = getClass(element, &value);
        // UIItem na view de miniaturas pode nao ter Class visual. Comparar
        // somente o vptr ABI com a vtable exata resolvida por simbolos: sem
        // offsets de campos privados, sem aceitar UIGroupItem/UIRootItem.
        void* vtable = nullptr;
        memcpy(&vtable, element, sizeof(vtable));
        bool item = IsItemClass(name) || (nativeItemVtable && vtable == nativeItemVtable);
        if (value) releaseValue(value);
        if (item) {
            *ancestorDepth = depth;
            return element;
        }
        element = getParent(element);
    }
    return nullptr;
}

// ownerLock exclusivo, e nenhum callback do owner pode continuar neste slot.
static void ReleaseLocked(Group& group) {
    if (group.ownerHandle) CloseHandle(group.ownerHandle);
    group.ownerHandle = nullptr;
    for (int i = 0; i < group.count; ++i) {
        // Chamado sem Restore apenas depois da morte do contexto/owner:
        // liberar COM, nunca consultar gadgets que ja deixaram de existir.
        DeleteComposition(group.members[i].composition);
        group.members[i].composition = nullptr;
    }
    group.count = 0;
    Shift::Forget(group);
    if (group.cover) LowerCurtain(group.view, group.cover);
    group.cover = 0;
    group.content = false;
    // O reparo dos pais ja foi pedido: a cortina segura o hold e entao some.
    if (group.curtain) LowerCurtain(group.view, group.curtainGeneration);
    group.curtain = false;
    group.handoffReady = false;
    group.awaitingHandoff = false;
    group.handoffAt = 0;
    group.pageFallback = nullptr;
    group.view = nullptr;
    group.list = nullptr;
    group.action = nullptr;
    group.owner.store(0, std::memory_order_relaxed);
    group.state.store(Free, std::memory_order_seq_cst);
    // Itens pintados so servem de referencia enquanto ha animacao.
    if (busy.fetch_sub(1, std::memory_order_acq_rel) == 1) Follow::ClearTracked();
}
static void Release(Group& group) {
    Added::ShowNameBox(group);
    AcquireSRWLockExclusive(&ownerLock);
    ReleaseLocked(group);
    ReleaseSRWLockExclusive(&ownerLock);
}
static void ReclaimExitedOwners() {
    AcquireSRWLockExclusive(&ownerLock);
    for (Group& group : groups) {
        if (group.state.load(std::memory_order_acquire) == Busy &&
            WaitForSingleObject(group.ownerHandle, 0) == WAIT_OBJECT_0) {
            int expected = Busy;
            if (group.state.compare_exchange_strong(expected, Reserved))
                ReleaseLocked(group);
        }
    }
    ReleaseSRWLockExclusive(&ownerLock);
}
static bool Owned(const Group& group) {
    return group.state.load(std::memory_order_acquire) == Busy &&
        group.owner.load(std::memory_order_relaxed) == GetCurrentThreadId();
}
// Texto GDI na pintura com alfa forcado: o GDI grava a cor e deixa o alfa como
// estava, e a superficie premultiplicada soma essa cor ao que esta atras. Texto
// preto some, cinza vira marcas claras no modo claro e, no escuro, o texto sai
// mais claro. O DWrite de outros mods nao passa por aqui e fica intacto; a
// superficie DComp nao expoe bits, entao DTT_COMPOSITED tambem nao grava alfa nela.
static thread_local int alphaPaintDepth;
static thread_local bool layerTextPass;
using ExtTextOutFn = decltype(&ExtTextOutW);
static ExtTextOutFn originalExtTextOut;
// Regiao logica que o trecho pode tocar. false: DC que o desenho fora dele nao reproduz.
static bool LayerTextArea(HDC hdc, int x, int y, UINT options, const RECT* rect, LPCWSTR text,
                          UINT count, const INT* dx, RECT& area) {
    UINT align = GetTextAlign(hdc);
    if (align & TA_UPDATECP) return false;
    bool mirrored = (GetLayout(hdc) & LAYOUT_RTL) != 0;
    int mapMode = GetMapMode(hdc);
    if (mapMode != MM_TEXT) {
        // DC espelhado usa MM_ANISOTROPIC internamente; escala de verdade fica de fora.
        SIZE viewport{}, window{};
        if (!mirrored || mapMode != MM_ANISOTROPIC || !GetViewportExtEx(hdc, &viewport) ||
            !GetWindowExtEx(hdc, &window) || std::abs(viewport.cx) != std::abs(window.cx) ||
            viewport.cy != window.cy) return false;
    }
    if (GetGraphicsMode(hdc) == GM_ADVANCED) {
        // O DirectUI pinta em coordenadas locais do item por translacao: a area e o
        // destino do blend sao logicos e acompanham. Escala ou rotacao ficam de fora.
        XFORM form{};
        if (!GetWorldTransform(hdc, &form) || form.eM11 != 1.f || form.eM12 != 0.f || form.eM21 != 0.f ||
            form.eM22 != 1.f) return false;
    }
    TEXTMETRICW metrics{};
    LOGFONTW font{};
    if (!GetTextMetricsW(hdc, &metrics) ||
        !GetObjectW(GetCurrentObject(hdc, OBJ_FONT), sizeof(font), &font) ||
        font.lfEscapement || font.lfOrientation) return false;
    SIZE size{};
    BOOL measured = (options & ETO_GLYPH_INDEX)
        ? GetTextExtentPointI(hdc, const_cast<LPWORD>(reinterpret_cast<const WORD*>(text)), count, &size)
        : GetTextExtentPoint32W(hdc, text, count, &size);
    if (!measured) return false;
    LONG width = size.cx;
    if (dx) {
        LONG total = 0;
        UINT step = (options & ETO_PDY) ? 2 : 1;
        for (UINT i = 0; i < count; ++i) total += std::abs(dx[i * step]);
        width = std::max(width, total);
    }
    LONG left = x, right = x + width, top = y;
    // Com RTL, cobrir os dois lados do ponto: nem todo caminho de shaping foi medido.
    if (mirrored || (options & ETO_RTLREADING) || (align & TA_RTLREADING)) left = x - width;
    else if ((align & TA_CENTER) == TA_CENTER) { left = x - width / 2; right = left + width; }
    else if (align & TA_RIGHT) { left = x - width; right = x; }
    if ((align & TA_BASELINE) == TA_BASELINE) top -= metrics.tmAscent;
    else if (align & TA_BOTTOM) top -= metrics.tmHeight;
    // Saliencias dos glifos ficam fora da largura de avanco e da altura da celula.
    LONG padX = metrics.tmHeight / 2 + 1, padY = metrics.tmHeight / 4 + 1;
    area = {left - padX, top - padY, right + padX, top + metrics.tmHeight + padY};
    if (rect && (options & ETO_CLIPPED)) IntersectRect(&area, &area, rect);
    if (rect && (options & ETO_OPAQUE)) UnionRect(&area, &area, rect);
    RECT clip{};
    if (GetClipBox(hdc, &clip) == ERROR) return false;
    IntersectRect(&area, &area, &clip);
    return true;
}
// DC e DIB reaproveitados entre os trechos: criar os dois por chamada custava mais
// que o proprio texto. Limitado em tamanho; maior que isso, ou em DC espelhado (que
// espelha pela largura do bitmap), o trecho usa um bitmap so dele.
constexpr int kLayerTextBufferW = 1024, kLayerTextBufferH = 128;
static std::mutex layerTextBufferMutex;
struct LayerTextBuffer { HDC dc; HBITMAP dib; HGDIOBJ oldBitmap; BYTE* bits; int pitch; };
static LayerTextBuffer layerTextBuffer;
static bool CreateLayerTextBuffer(HDC reference, int w, int h, LayerTextBuffer& buffer) {
    BITMAPINFO bitmap{};
    bitmap.bmiHeader.biSize = sizeof(bitmap.bmiHeader);
    bitmap.bmiHeader.biWidth = w;
    bitmap.bmiHeader.biHeight = -h;
    bitmap.bmiHeader.biPlanes = 1;
    bitmap.bmiHeader.biBitCount = 32;
    void* bits = nullptr;
    buffer = {};
    buffer.dc = CreateCompatibleDC(reference);
    buffer.dib = buffer.dc ? CreateDIBSection(nullptr, &bitmap, DIB_RGB_COLORS, &bits, nullptr, 0) : nullptr;
    if (!buffer.dib || !bits) {
        if (buffer.dib) DeleteObject(buffer.dib);
        if (buffer.dc) DeleteDC(buffer.dc);
        buffer = {};
        return false;
    }
    buffer.oldBitmap = SelectObject(buffer.dc, buffer.dib);
    buffer.bits = static_cast<BYTE*>(bits);
    buffer.pitch = w;
    return true;
}
static void DestroyLayerTextBuffer(LayerTextBuffer& buffer) {
    if (buffer.dc) {
        SelectObject(buffer.dc, buffer.oldBitmap);
        DeleteDC(buffer.dc);
    }
    if (buffer.dib) DeleteObject(buffer.dib);
    buffer = {};
}
// Aproxima a cobertura neutra do peso percebido do ClearType, que varia com a cor do texto.
constexpr double kDarkLayerTextGamma = 1.10, kLightLayerTextGamma = 0.95;
constexpr int kLayerTextFringe = 8;
struct LayerTextCurves { BYTE dark[256], light[256], stylerDark[256], stylerLight[256]; };
static const LayerTextCurves& GetLayerTextCurves() {
    static const LayerTextCurves curves = [] {
        LayerTextCurves result{};
        for (int i = 0; i < 256; ++i) {
            result.dark[i] = BYTE(std::lround(255.0 * std::pow(i / 255.0, kDarkLayerTextGamma)));
            result.light[i] = BYTE(std::lround(255.0 * std::pow(i / 255.0, kLightLayerTextGamma)));
            // InitTextAlphaLuts do Windows 11 File Explorer Styler 1.7.2.
            float a = i / 255.0f;
            result.stylerDark[i] = BYTE(i * 0xE4 / 255);
            result.stylerLight[i] = BYTE(std::pow(a, 1.0f / (1.2f + 0.3f * a)) * 255.0f + 0.5f);
        }
        return result;
    }();
    return curves;
}
// Sem franja o texto ja esta em tons de cinza e a devolucao mantem esse peso:
// o RGB desenhado reproduz o GDI, sem nada do ClearType a imitar.
static void ApplyLayerTextCoverage(LayerTextBuffer& buffer, int w, int h, const int color[3], bool neutral) {
    const LayerTextCurves& curves = GetLayerTextCurves();
    const BYTE* curve = (54 * color[2] + 183 * color[1] + 19 * color[0]) / 256 < 128 ? curves.dark : curves.light;
    bool fringed = false;
    for (int row = 0; neutral && row < h && !fringed; ++row) {
        const BYTE* black = buffer.bits + size_t(row) * buffer.pitch * 4;
        const BYTE* white = buffer.bits + size_t(row + h) * buffer.pitch * 4;
        for (int column = 0; column < w && !fringed; ++column, black += 4, white += 4) {
            int through[3];
            for (int c = 0; c < 3; ++c) through[c] = int(white[c]) - int(black[c]);
            fringed = std::max({through[0], through[1], through[2]}) - std::min({through[0], through[1], through[2]}) > kLayerTextFringe;
        }
    }
    for (int row = 0; row < h; ++row) {
        BYTE* black = buffer.bits + size_t(row) * buffer.pitch * 4;
        const BYTE* white = buffer.bits + size_t(row + h) * buffer.pitch * 4;
        for (int column = 0; column < w; ++column, black += 4, white += 4) {
            int coverage[3];
            for (int c = 0; c < 3; ++c) coverage[c] = 255 - std::clamp(int(white[c]) - int(black[c]), 0, 255);
            if (fringed) {
                int alpha = curve[(54 * coverage[2] + 183 * coverage[1] + 19 * coverage[0] + 128) / 256];
                for (int c = 0; c < 3; ++c) black[c] = BYTE((alpha * color[c] + 127) / 255);
                black[3] = BYTE(alpha);
            } else {
                int alpha = (coverage[0] + coverage[1] + coverage[2] + 1) / 3;
                for (int c = 0; c < 3; ++c) black[c] = BYTE(std::min<int>(black[c], alpha));
                black[3] = BYTE(alpha);
            }
        }
    }
}
// Mesmo processo do ExtTextOutWithAlpha do Styler: mascara branca sobre preto, cobertura
// e curva dele. A segunda metade do buffer guarda a mascara; a primeira recebe o resultado.
static void ApplyStylerTextCurve(LayerTextBuffer& buffer, int w, int h, const int color[3]) {
    const LayerTextCurves& curves = GetLayerTextCurves();
    bool dark = color[2] * 299 + color[1] * 587 + color[0] * 114 < 128000;
    const BYTE* curve = dark ? curves.stylerDark : curves.stylerLight;
    for (int row = 0; row < h; ++row) {
        BYTE* out = buffer.bits + size_t(row) * buffer.pitch * 4;
        const BYTE* mask = buffer.bits + size_t(row + h) * buffer.pitch * 4;
        for (int column = 0; column < w; ++column, out += 4, mask += 4) {
            int alpha = curve[(mask[0] + (mask[1] << 1) + mask[2]) >> 2];
            for (int c = 0; c < 3; ++c) out[c] = BYTE((color[c] * alpha) >> 8);
            out[3] = BYTE(alpha);
        }
    }
}
// Desenha o trecho no buffer transparente; se o renderizador gravou alfa, usa direto.
// Sem alfa, desenha de novo sobre branco: a diferenca entre os dois da a cobertura,
// para qualquer cor e igual em layout ao GDI direto. Um canal de alfa nao comporta o
// ClearType, que volta na devolucao ao GDI: o texto fica neutro na cor dele, sem franja
// que dependa do fundo, com a cobertura pesada pela luminancia, como o olho percebe.
// Fundo opaco nao e a cor do texto: esse trecho mantem o RGB desenhado.
static bool DrawLayerTextInto(HDC hdc, LayerTextBuffer& buffer, const RECT& area, int x, int y, UINT options,
                              const RECT* rect, LPCWSTR text, UINT count, const INT* dx) {
    int w = area.right - area.left, h = area.bottom - area.top;
    HDC mem = buffer.dc;
    for (int row = 0; row < h; ++row) memset(buffer.bits + size_t(row) * buffer.pitch * 4, 0, size_t(w) * 4);
    HGDIOBJ oldFont = SelectObject(mem, GetCurrentObject(hdc, OBJ_FONT));
    SetLayout(mem, GetLayout(hdc));
    SetGraphicsMode(mem, GetGraphicsMode(hdc));
    SetTextColor(mem, GetTextColor(hdc));
    SetBkColor(mem, GetBkColor(hdc));
    SetBkMode(mem, GetBkMode(hdc));
    SetTextAlign(mem, GetTextAlign(hdc));
    SetTextCharacterExtra(mem, GetTextCharacterExtra(hdc));
    bool previous = layerTextPass;
    layerTextPass = true;
    SetWindowOrgEx(mem, area.left, area.top, nullptr);
    bool drawn = !!originalExtTextOut(mem, x, y, options, rect, text, count, dx);
    GdiFlush();
    bool hasAlpha = false;
    for (int row = 0; row < h && !hasAlpha; ++row) {
        const BYTE* line = buffer.bits + size_t(row) * buffer.pitch * 4;
        for (int column = 0; column < w && !hasAlpha; ++column) hasAlpha = line[size_t(column) * 4 + 3] != 0;
    }
    if (drawn && !hasAlpha) {
        COLORREF textColor = GetTextColor(hdc);
        const int color[3] = {GetBValue(textColor), GetGValue(textColor), GetRValue(textColor)};
        // Indice de paleta nao carrega a cor nos bytes baixos.
        bool neutral = !(options & ETO_OPAQUE) && GetBkMode(hdc) != OPAQUE && (textColor >> 24) != 1;
        // O Styler deixa o trecho sem opcoes para o GDI.
        bool stylerCurve = neutral && options && StylerTextCurveEnabled();
        SetWindowOrgEx(mem, area.left, area.top - h, nullptr);
        PatBlt(mem, area.left, area.top, w, h, stylerCurve ? BLACKNESS : WHITENESS);
        if (stylerCurve) SetTextColor(mem, RGB(255, 255, 255));
        drawn = !!originalExtTextOut(mem, x, y, options, rect, text, count, dx);
        GdiFlush();
        if (stylerCurve) ApplyStylerTextCurve(buffer, w, h, color);
        else ApplyLayerTextCoverage(buffer, w, h, color, neutral);
    }
    layerTextPass = previous;
    if (drawn) {
        SetWindowOrgEx(mem, area.left, area.top, nullptr);
        BLENDFUNCTION blend{AC_SRC_OVER, 0, 255, AC_SRC_ALPHA};
        drawn = !!GdiAlphaBlend(hdc, area.left, area.top, w, h, mem, area.left, area.top, w, h, blend);
    }
    // O DC reaproveitado nao pode segurar a fonte do chamador nem o espelhamento.
    SelectObject(mem, oldFont);
    SetLayout(mem, 0);
    return drawn;
}
static bool DrawLayerText(HDC hdc, int x, int y, UINT options, const RECT* rect, LPCWSTR text,
                          UINT count, const INT* dx) {
    RECT area{};
    if (!LayerTextArea(hdc, x, y, options, rect, text, count, dx, area) || IsRectEmpty(&area)) return false;
    int w = area.right - area.left, h = area.bottom - area.top;
    if (w > 8192 || h > 2048) return false;
    if (w > kLayerTextBufferW || h > kLayerTextBufferH || (GetLayout(hdc) & LAYOUT_RTL)) {
        LayerTextBuffer own;
        if (!CreateLayerTextBuffer(hdc, w, 2 * h, own)) return false;
        bool drawn = DrawLayerTextInto(hdc, own, area, x, y, options, rect, text, count, dx);
        DestroyLayerTextBuffer(own);
        return drawn;
    }
    std::lock_guard<std::mutex> lock(layerTextBufferMutex);
    if (!layerTextBuffer.dc && !CreateLayerTextBuffer(hdc, kLayerTextBufferW, 2 * kLayerTextBufferH, layerTextBuffer))
        return false;
    return DrawLayerTextInto(hdc, layerTextBuffer, area, x, y, options, rect, text, count, dx);
}
static BOOL WINAPI ExtTextOutHook(HDC hdc, int x, int y, UINT options, const RECT* rect, LPCWSTR text,
                                  UINT count, const INT* dx) {
    if (alphaPaintDepth && !layerTextPass && count && text &&
        DrawLayerText(hdc, x, y, options, rect, text, count, dx)) return TRUE;
    return originalExtTextOut(hdc, x, y, options, rect, text, count, dx);
}
// O uxtheme deriva o alfa de uma mascara propria desenhada com GDI: esse texto ja sai
// em tons de cinza e com alfa, e alterar o desenho da mascara afina o resultado.
using DrawTextWithGlowFn = HRESULT(WINAPI*)(HDC, LPCWSTR, UINT, RECT*, DWORD, COLORREF, COLORREF, UINT, UINT, BOOL,
                                            void*, LPARAM);
static DrawTextWithGlowFn originalDrawTextWithGlow;
static HRESULT WINAPI DrawTextWithGlowHook(HDC hdc, LPCWSTR text, UINT count, RECT* rect, DWORD flags, COLORREF color,
                                           COLORREF glow, UINT radius, UINT intensity, BOOL premultiply, void* callback,
                                           LPARAM param) {
    bool previous = layerTextPass;
    layerTextPass = true;
    HRESULT result = originalDrawTextWithGlow(hdc, text, count, rect, flags, color, glow, radius, intensity,
                                              premultiply, callback, param);
    layerTextPass = previous;
    return result;
}
// Marca a janela enquanto uma camada com alfa forcado pinta, na thread dela. O Win32 UI
// Modernizer nao escreve ali o painel translucido do Mica: a camada fica sobre o painel
// da janela, e o alfa dobraria. Em pinturas aninhadas, so a de fora marca e desmarca.
static constexpr wchar_t kLayerPaintProp[] = L"FileExplorerContentAnimation.LayerPaint";
// Registrado no init: cada pintura de camada evita tres buscas pelo nome na tabela de atoms.
static ATOM g_layerPaintAtom = 0;
static LPCWSTR LayerPaintKey() { return g_layerPaintAtom ? MAKEINTATOM(g_layerPaintAtom) : kLayerPaintProp; }
struct LayerPaintMark {
    HWND hwnd = nullptr;
    explicit LayerPaintMark(HWND view) {
        if (view && !GetPropW(view, LayerPaintKey()) &&
            SetPropW(view, LayerPaintKey(), reinterpret_cast<HANDLE>(ULONG_PTR(GetCurrentThreadId()))))
            hwnd = view;
    }
    ~LayerPaintMark() { if (hwnd) RemovePropW(hwnd, LayerPaintKey()); }
    LayerPaintMark(const LayerPaintMark&) = delete;
    LayerPaintMark& operator=(const LayerPaintMark&) = delete;
};
static void STAGGER_MEMBER DrawFullHook(HANDLE node, NativePaintInfo* info) {
    if (!originalDrawFull) return;
    HWND removalView = nullptr;
    if (info && !info->drawingLayer && alphaPaintLive.load(std::memory_order_acquire) &&
        Removal::NeedsAlpha(node, &removalView)) {
        LayerPaintMark mark(removalView);
        NativePaintInfo local = *info;
        local.useAlpha = TRUE;
        bool previous = inPaint;
        inPaint = true;
        ++alphaPaintDepth;
        originalDrawFull(node, &local);
        --alphaPaintDepth;
        inPaint = previous;
        return;
    }
    if (info && !info->drawingLayer && alphaPaintLive.load(std::memory_order_acquire) &&
        busy.load(std::memory_order_acquire)) {
        for (Group& group : groups) if (Owned(group)) {
            for (int i = 0; i < group.count; ++i) {
                Member& member = group.members[i];
                if (member.node != node || !member.element || member.done || !member.composition ||
                    !member.composition->contentInBridge) continue;
                // Contexto local preserva o caller e propaga alfa ao paint dos
                // filhos. Nao alterar superficie/estilo nem invalidar no paint.
                LayerPaintMark mark(group.list);
                NativePaintInfo local = *info;
                local.useAlpha = TRUE;
                bool previous = inPaint;
                inPaint = true;
                ++alphaPaintDepth;
                unsigned serial = group.serial;
                originalDrawFull(node, &local);
                if (Owned(group) && group.serial == serial && member.node == node) member.painted = true;
                --alphaPaintDepth;
                inPaint = previous;
                return;
            }
        }
    }
    originalDrawFull(node, info);
}
static bool Near(float a, float b) { return std::abs(a - b) < .0001f; }
static bool NativeIdentity(HANDLE node) {
    float x = 0.f, y = 0.f, rotation = 0.f;
    // GetCenterPoint devolve (1,1) quando nao existe XForm; nao (0,0).
    return getScale(node, &x, &y) && Near(x, 1.f) && Near(y, 1.f) &&
        getCenter(node, &x, &y) && Near(x, 1.f) && Near(y, 1.f) &&
        getRotation(node, &rotation) && Near(rotation, 0.f);
}
static bool DetachComposition(Member& member, bool destroying = false) {
    CompositionState* state = member.composition;
    if (!state) return true;
    member.composition = nullptr;
    void* element = member.element;
    HANDLE node = member.node;
    bool okay = true;
    {
        std::lock_guard<std::mutex> lock(compositionMutex);
        auto check = [&](HRESULT hr) { okay = SUCCEEDED(hr) && okay; };
        if (state->bridge) check(state->bridge->SetTransform(static_cast<IDCompositionTransform*>(nullptr)));
        if (state->contentInBridge) {
            HRESULT hr = state->bridge->RemoveVisual(state->content.Get());
            check(hr);
            if (SUCCEEDED(hr)) state->contentInBridge = false;
        }
        if (state->contentRemoved && !state->contentInBridge) {
            HRESULT hr = state->parent->AddVisual(state->content.Get(), TRUE,
                !state->bridgeAttached ? nullptr : state->clip ? state->clip.Get() : state->bridge.Get());
            check(hr);
            if (SUCCEEDED(hr)) state->contentRemoved = false;
        }
        if (state->bridgeAttached) {
            HRESULT hr = state->parent->RemoveVisual(state->clip ? state->clip.Get() : state->bridge.Get());
            check(hr);
            if (SUCCEEDED(hr)) state->bridgeAttached = false;
        }
        if (state->device) check(state->device->Commit());
    }
    // OnDestroy vai destruir a referencia junto com o gadget. Nao disparar
    // mudancas de estilo/reentrancia na destruicao nem tocar depois nela.
    if (state->layerRef && !destroying && member.element == element && member.node == node)
        okay = !!releaseLayeredRef(node) && okay;
    member.parentRepaintPending = state->layerRef && !destroying;
    DeleteComposition(state);
    if (!okay) Wh_Log(L"[STAGGER] restauracao da composicao falhou; verifique device/contexto nativo");
    return okay;
}
static double SplineSlope(const Spline& spline, double t) {
    constexpr double delta = .0001;
    double lo = std::max(0., t - delta), hi = std::min(1., t + delta);
    return (SplineEase(spline, hi) - SplineEase(spline, lo)) / (hi - lo);
}
constexpr int kCompositionSegments = 32;
struct CompositionCubic { float p, v, c2, c3; };
static CompositionCubic CompositionSegment(int index, double seconds, float from,
                                           const Spline& spline = kEntranceSpline) {
    double h = seconds / kCompositionSegments;
    double t0 = double(index) / kCompositionSegments, t1 = double(index + 1) / kCompositionSegments;
    double p0 = from + (1. - from) * SplineEase(spline, t0);
    double p1 = from + (1. - from) * SplineEase(spline, t1);
    double v0 = (1. - from) * SplineSlope(spline, t0) / seconds;
    double v1 = (1. - from) * SplineSlope(spline, t1) / seconds;
    return {(float)p0, (float)v0,
        (float)((3. * (p1 - p0) / h - 2. * v0 - v1) / h),
        (float)((2. * (p0 - p1) / h + v0 + v1) / (h * h))};
}
// Hermite por trechos aproxima a spline temporal do tema, sem trocar a curva
// por uma ease-out diferente. Os coeficientes sao calculados so ao armar.
static HRESULT BuildCompositionCurve(IDCompositionAnimation* curve, double delay, int growMs, float from,
                                     const Spline& spline) {
    HRESULT hr = curve->Reset();
    if (FAILED(hr)) return hr;
    if (delay > 0.) {
        hr = curve->AddCubic(0., from, 0.f, 0.f, 0.f);
        if (FAILED(hr)) return hr;
    }
    double seconds = growMs / 1000., h = seconds / kCompositionSegments;
    for (int i = 0; i < kCompositionSegments; ++i) {
        auto c = CompositionSegment(i, seconds, from, spline);
        hr = curve->AddCubic(delay + i * h, c.p, c.v, c.c2, c.c3);
        if (FAILED(hr)) return hr;
    }
    return curve->End(delay + seconds, 1.f);
}
static bool PrepareComposition(Member& member, float from, float fromOpacity = 1.f,
                               const POINT* pageOffset = nullptr, const D2D_RECT_F* clip = nullptr) {
    if (!alphaPaintLive.load(std::memory_order_acquire) || !NativeCompositionAvailable()) return false;
    // Um gadget que exige pintura opaca nao deve perder esse estado nativo.
    if (getGadgetFlags(member.node) & 0x200) return false;
    // Nao inserir uma ponte num gadget ja controlado por uma transicao nativa.
    if (getGadgetStyle(member.node) & 0x80000) return false;
    void* element = member.element;
    HANDLE node = member.node;
    RECT rect{};
    if (!getRect(node, &rect, 8) || rect.right <= rect.left || rect.bottom <= rect.top) return false;
    auto* state = new (std::nothrow) CompositionState;
    if (!state) return false;
    if (!addLayeredRef(node)) { DeleteComposition(state); return false; }
    if (member.element != element || member.node != node) { DeleteComposition(state); return false; }
    state->layerRef = true;
    member.composition = state;
    HRESULT hr = E_FAIL;
    // O getter nativo pode reentrar no DUI: nunca chama-lo sob o mutex COM.
    IUnknown *rawParent = nullptr, *rawContent = nullptr, *rawDevice = nullptr;
    BOOL visual = getGadgetVisual(0, node, reinterpret_cast<void**>(&rawParent),
        reinterpret_cast<void**>(&rawContent), reinterpret_cast<void**>(&rawDevice));
    {
        std::lock_guard<std::mutex> lock(compositionMutex);
        Microsoft::WRL::ComPtr<IUnknown> parent, content, device;
        parent.Attach(rawParent); content.Attach(rawContent); device.Attach(rawDevice);
        if (member.composition != state || member.element != element || member.node != node) return false;
        if (visual && parent && content && device) {
            constexpr IID visualIid{0x4d93059d,0x097b,0x4651,{0x9a,0x60,0xf0,0xf2,0x51,0x16,0xe2,0xf3}};
            hr = parent->QueryInterface(visualIid, reinterpret_cast<void**>(state->parent.GetAddressOf()));
            if (SUCCEEDED(hr)) hr = content->QueryInterface(visualIid, reinterpret_cast<void**>(state->content.GetAddressOf()));
            if (SUCCEEDED(hr)) hr = device.As(&state->device);
            if (SUCCEEDED(hr)) hr = state->device->CreateVisual(&state->bridge);
            if (SUCCEEDED(hr)) hr = state->device->CreateScaleTransform(&state->transform);
            if (SUCCEEDED(hr)) hr = state->device->CreateAnimation(&state->curve);
            if (SUCCEEDED(hr)) hr = state->device->CreateAnimation(&state->opacityCurve);
            if (SUCCEEDED(hr)) hr = state->device->CreateEffectGroup(&state->opacity);
            if (SUCCEEDED(hr)) hr = state->opacity->SetOpacity(fromOpacity);
            if (SUCCEEDED(hr)) hr = state->bridge->SetEffect(state->opacity.Get());
            if (SUCCEEDED(hr)) hr = state->transform->SetCenterX((rect.right - rect.left) * .5f);
            if (SUCCEEDED(hr)) hr = state->transform->SetCenterY((rect.bottom - rect.top) * .5f);
            if (SUCCEEDED(hr)) hr = state->transform->SetScaleX(from);
            if (SUCCEEDED(hr)) hr = state->transform->SetScaleY(from);
            if (SUCCEEDED(hr)) hr = state->bridge->SetTransform(state->transform.Get());
            if (SUCCEEDED(hr) && pageOffset) hr = state->bridge->SetOffsetX(float(pageOffset->x));
            if (SUCCEEDED(hr) && pageOffset) hr = state->bridge->SetOffsetY(float(pageOffset->y));
            // A ponte ocupa exatamente o lugar do conteudo na lista do pai.
            // Nenhuma transformacao, clip ou conteudo da Shell e substituido.
            if (SUCCEEDED(hr) && clip) hr = state->device->CreateVisual(&state->clip);
            if (SUCCEEDED(hr) && clip) hr = state->clip->SetClip(*clip);
            if (SUCCEEDED(hr) && clip) hr = state->clip->AddVisual(state->bridge.Get(), TRUE, nullptr);
            if (SUCCEEDED(hr)) hr = state->parent->AddVisual(state->clip ? state->clip.Get() : state->bridge.Get(), TRUE, state->content.Get());
            if (SUCCEEDED(hr)) state->bridgeAttached = true;
            if (SUCCEEDED(hr)) hr = state->parent->RemoveVisual(state->content.Get());
            if (SUCCEEDED(hr)) state->contentRemoved = true;
            if (SUCCEEDED(hr)) hr = state->bridge->AddVisual(state->content.Get(), TRUE, nullptr);
            if (SUCCEEDED(hr)) state->contentInBridge = true;
            if (SUCCEEDED(hr)) hr = state->device->Commit();
        }
    }
    if (FAILED(hr)) {
        if (!DetachComposition(member)) member.done = true;
        return false;
    }
    return true;
}
static void Restore(Member& member);
static bool ApplyComposition(Member& member, Group& group, double now) {
    if (!member.element || member.done || !member.node) return true;
    if (!member.compositionTried) {
        // Nao promover um lote atrasado que nao cabe mais na acao nativa.
        if (group.timeline.Now() + 16 + group.growMs + 32 > group.deadlineAt) {
            Restore(member);
            return true;
        }
        member.compositionTried = true;
        if (!PrepareComposition(member, FromScale(group, member), 0.f)) {
            if (!group.compositionFailureLogged) {
                group.compositionFailureLogged = true;
                Wh_Log(L"[STAGGER] composicao indisponivel para um item; usando fallback DirectUI");
            }
            return false;
        }
    }
    CompositionState* state = member.composition;
    if (!state || member.done) return false;
    if (state->curveStart && now >= state->finishAt) {
        // Na escala final a ponte e identica ao conteudo nativo: devolver o
        // grupo inteiro de uma vez, sob uma unica cortina.
        if (group.frameDriven && !group.handoffReady) {
            member.settled = true;
            return true;
        }
        void* element = member.element;
        HANDLE node = member.node;
        DetachComposition(member);
        if (member.element != element || member.node != node) return true;
        invalidate(node);
        member.done = true;
        member.node = nullptr;
        return true;
    }
    if (state->curveStart == member.start) return true;
    // Uma curva que ja iniciou nao e reiniciada pela chegada de outro lote.
    if (state->curveStart && now >= state->curveStart) return true;
    double actualNow = group.timeline.Now();
    member.start = std::max(member.start, (ULONGLONG)std::ceil(actualNow) + 16);
    if (member.start + group.growMs + 32 > group.deadlineAt) {
        Restore(member);
        return true;
    }
    double delay = std::max(0., (double(member.start) - actualNow) / 1000.);
    HRESULT hr;
    {
        std::lock_guard<std::mutex> lock(compositionMutex);
        hr = BuildCompositionCurve(state->curve.Get(), delay, group.growMs, FromScale(group, member), group.spline);
        // Native linear opacity shares the scale's adapted hold and
        // active interval, independently of Entrance's background crossfade.
        if (SUCCEEDED(hr)) hr = state->opacityCurve->Reset();
        if (SUCCEEDED(hr) && delay > 0.) hr = state->opacityCurve->AddCubic(0., 0.f, 0.f, 0.f, 0.f);
        if (SUCCEEDED(hr)) hr = state->opacityCurve->AddCubic(delay, 0.f, 1000.f / group.growMs, 0.f, 0.f);
        if (SUCCEEDED(hr)) hr = state->opacityCurve->End(delay + group.growMs / 1000., 1.f);
        if (SUCCEEDED(hr)) hr = state->opacity->SetOpacity(state->opacityCurve.Get());
        if (SUCCEEDED(hr)) hr = state->transform->SetScaleX(state->curve.Get());
        if (SUCCEEDED(hr)) hr = state->transform->SetScaleY(state->curve.Get());
        if (SUCCEEDED(hr)) hr = state->device->Commit();
    }
    if (FAILED(hr)) {
        if (!DetachComposition(member)) member.done = true;
        Wh_Log(L"[STAGGER] curva de composicao falhou: %08X; fallback DirectUI", (unsigned)hr);
        return false;
    }
    state->curveStart = member.start;
    state->finishAt = member.start + group.growMs + 32;
    member.modified = true;
    // Uma pintura inicial alimenta a superficie. A curva nao solicita paints
    // nem setters por frame; miniaturas/estados continuam atualizados pelo DUI.
    invalidate(member.node);
    if (member.element && member.node) if (void* parent = getParent(member.element)) {
        if (HANDLE parentNode = getNode(parent)) invalidate(parentNode);
    }
    member.repaintPending = false;
    return true;
}
static void Restore(Member& member) {
    void* element = member.element;
    if (!element || member.done || !member.node) return;
    HANDLE node = member.node;
    if (member.composition) {
        DetachComposition(member);
        if (member.element != element || member.node != node) return;
        invalidate(node);
        member.done = true;
        member.repaintPending = false;
        member.node = nullptr;
        return;
    }
    float x = 0.f, y = 0.f;
    // Somente transformacoes inicialmente ausentes sao elegiveis. Cada
    // componente so e restaurado se ainda contiver o ultimo valor do mod.
    if (member.modified && getScale(node, &x, &y) && member.element == element && member.node == node &&
        Near(x, member.last) && Near(y, member.last)) {
        if (!setScale(node, 1.f, 1.f))
            Wh_Log(L"[STAGGER] restauracao de escala falhou: %08X", GetLastError());
    }
    if (member.element != element || !member.node) return;
    if (member.centerModified && getCenter(node, &x, &y) &&
        member.element == element && member.node == node &&
        Near(x, member.centerX) && Near(y, member.centerY)) {
        // Centro zero + escala identidade remove o XForm nativo temporario.
        if (!setCenter(node, 0.f, 0.f))
            Wh_Log(L"[STAGGER] restauracao do centro falhou: %08X", GetLastError());
    }
    if (member.element != element || !member.node) return;
    if (member.alphaModified && getAlpha && setAlpha && getAlpha(element) == member.lastAlpha) {
        if (FAILED(setAlpha(element, 255)))
            Wh_Log(L"[STAGGER] restauracao de opacidade falhou");
    }
    if (member.element != element || !member.node) return;
    invalidate(node);
    member.done = true;
    member.repaintPending = false;
    member.node = nullptr;
}
static bool Apply(Member& member, double now, int growMs, float fromScale, const Spline& spline) {
    void* element = member.element;
    if (!element || member.done) return false;
    if (inPaint) { member.repaintPending = true; return false; }
    if (!member.centerModified && !NativeIdentity(member.node)) {
        Restore(member);
        return false;
    }
    float x = 0.f, y = 0.f;
    if (!getScale(member.node, &x, &y) || !Near(x, member.last) || !Near(y, member.last)) {
        Restore(member);
        return false;
    }
    if (member.centerModified && (!getCenter(member.node, &x, &y) ||
        !Near(x, member.centerX) || !Near(y, member.centerY))) {
        Restore(member);
        return false;
    }
    if (getAlpha && getAlpha(element) != member.lastAlpha) {
        Restore(member);
        return false;
    }
    if (now >= member.start + growMs) {
        Restore(member);
        return false;
    }
    if (!member.centerModified) {
        RECT rect{};
        // GMA_RECT_LOGICAL (8): dimensoes nao transformadas, locais ao item.
        if (!getRect(member.node, &rect, 8) || rect.right <= rect.left || rect.bottom <= rect.top) {
            Restore(member);
            return false;
        }
        member.centerX = (rect.right - rect.left) * .5f;
        member.centerY = (rect.bottom - rect.top) * .5f;
        member.centerModified = true;
        BOOL centered;
        {
            centered = setCenter(member.node, member.centerX, member.centerY);
        }
        if (!centered) {
            Wh_Log(L"[STAGGER] SetGadgetCenterPoint falhou: %08X", GetLastError());
            Restore(member);
            return false;
        }
        if (member.element != element || !member.node) return false;
    }
    double t = std::clamp((now - double(member.start)) / growMs, 0., 1.);
    if (getAlpha && setAlpha) {
        int alpha = int(std::lround(255. * t));
        if (alpha != member.lastAlpha) {
            int previous = member.lastAlpha;
            member.lastAlpha = alpha;
            member.alphaModified = true;
            HRESULT hr = setAlpha(element, alpha);
            if (member.element != element || !member.node) return false;
            if (FAILED(hr)) {
                member.lastAlpha = previous;
                Restore(member);
                return false;
            }
        }
    }
    float scale;
    {
        scale = fromScale + (1.f - fromScale) * (float)SplineEase(spline, t);
    }
    if (Near(scale, member.last)) return false;
    float previous = member.last;
    member.last = scale;
    member.modified = true;
    BOOL scaled;
    {
        scaled = setScale(member.node, scale, scale);
    }
    if (!scaled) {
        Wh_Log(L"[STAGGER] SetGadgetScale falhou: %08X", GetLastError());
        if (member.element == element) { member.last = previous; Restore(member); }
        return false;
    }
    if (member.element == element && member.node) {
        member.repaintPending = false;
        invalidate(member.node);
    }
    return true;
}
static void WINAPI ActionProc(void* info);
static void RepaintParents(Group& group) {
    HANDLE repainted[kMembers]{};
    int count = 0;
    for (int i = 0; i < group.count; ++i) {
        Member& member = group.members[i];
        if (!member.element || !member.parentRepaintPending) continue;
        member.parentRepaintPending = false;
        // OnDestroy conserva este ponteiro somente enquanto o item vive.
        if (void* parent = getParent(member.element)) {
            if (HANDLE node = getNode(parent)) {
                bool duplicate = false;
                for (int j = 0; j < count; ++j) duplicate = duplicate || repainted[j] == node;
                if (!duplicate) { repainted[count++] = node; invalidate(node); }
            }
        }
    }
}
static bool QueueParentRepaint(Group& group) {
    bool pending = false;
    for (int i = 0; i < group.count; ++i)
        pending = pending || (group.members[i].element && group.members[i].parentRepaintPending);
    if (!pending) return false;
    // ReleaseLayeredRef agenda a despromocao. Invalidar no mesmo ciclo ainda
    // pode compor os glifos sobre o backing antigo; deixar um ciclo nativo
    // completar antes de reconstruir o pai, sem repaints por frame.
    group.repairing = true;
    group.canceling = false;
    Action action{sizeof(Action), 0.f, .05f, 0.f, 0, 8u, ActionProc, &group};
    group.action = createAction(&action);
    if (group.action) return true;
    DWORD error = GetLastError();
    group.repairing = false;
    RepaintParents(group);
    Wh_Log(L"[STAGGER] nao foi possivel agendar repintura apos composicao: %08X", error);
    return false;
}
static void Cancel(Group& group) {
    if (!Owned(group) || group.canceling || group.repairing) return;
    group.canceling = true;
    Added::ShowNameBox(group);
    HANDLE action = group.action;
    group.action = nullptr;
    // DeleteHandle pode chamar ActionProc sincronamente; canceling o bloqueia.
    bool deleted = !action || originalDelete(action);
    for (int i = 0; i < group.count; ++i) Restore(group.members[i]);
    if (!deleted) {
        group.action = action;
        group.canceling = false;
        group.acceptUntil = 0;
        group.waitUntil = 0;
        Wh_Log(L"[STAGGER] DeleteHandle falhou; aguardando fim natural");
        return;
    }
    if (QueueParentRepaint(group)) return;
    group.state.store(Reserved, std::memory_order_seq_cst);
    Release(group);
}
static void CancelView(HWND view) {
    Removal::CancelView(view);
    if (!busy.load(std::memory_order_acquire)) return;
    for (Group& group : groups)
        if (Owned(group) && group.view == view) Cancel(group);
}
static void Schedule(Group& group, ULONGLONG now) {
    if (group.scheduled == group.count) return;
    if (group.additions) {
        for (int i = group.scheduled; i < group.count; ++i)
            if (!group.members[i].start) group.members[i].start = now + 16 + group.holdMs;
        group.scheduled = group.count;
        return;
    }
    int first = 0;
    // Nunca atrasar um crescimento que ja comecou; so redistribuir a cauda.
    while (first < group.scheduled && group.members[first].start <= now) ++first;
    ULONGLONG begin = first ? std::max(now, group.members[first - 1].start + group.stepMs)
                            : std::max(group.reveal, now + 16) + group.holdMs;
    if (!group.sequenceEnd) group.sequenceEnd = begin + group.maxDelay;
    if (begin > group.sequenceEnd) {
        for (int i = group.scheduled; i < group.count; ++i) {
            Restore(group.members[i]);
        }
    } else {
        int intervals = group.count - first - 1;
        ULONGLONG span = std::min<ULONGLONG>(intervals * group.stepMs, group.sequenceEnd - begin);
        for (int i = first; i < group.count; ++i)
            group.members[i].start = begin + (intervals ? span * (i - first) / intervals : 0);
    }
    group.scheduled = group.count;
}
// Levanta a cortina na primeira chamada; true quando a despromocao pode comecar.
// A copia congelaria outro grupo ainda animando na mesma view (pagina e
// staggering): esperar todos chegarem ao fim e compartilhar uma cortina.
static bool HandoffDue(Group& group) {
    if (group.handoffReady) return true;
    group.awaitingHandoff = true;
    for (const Group& other : groups)
        if (&other != &group && Owned(other) && other.view == group.view &&
            !other.canceling && !other.repairing && !other.awaitingHandoff) return false;
    if (!group.handoffAt) {
        ULONGLONG readyAt = 0;
        // Com a area rolavel conhecida, uma rolagem durante a devolucao move a
        // copia junto com o conteudo em vez de derruba-la.
        Follow::Setup setup;
        bool follow = Follow::Prepare(group.view, setup);
        group.curtain = RaiseCurtain(group.view, readyAt, group.curtainGeneration,
                                     follow ? &setup.area : nullptr);
        if (group.curtain && follow) Follow::Register(group.view, group.curtainGeneration, setup);
        group.handoffAt = group.curtain ? readyAt : 1;
    }
    if (GetTickCount64() < group.handoffAt) return false;
    group.handoffReady = true;
    return true;
}
static HRESULT BuildPageCurve(IDCompositionAnimation* curve, double delay, int duration, float offset,
                              const Spline& spline = kEntranceSpline) {
    HRESULT hr = curve->Reset();
    if (SUCCEEDED(hr) && delay > 0.) hr = curve->AddCubic(0., offset, 0.f, 0.f, 0.f);
    double seconds = duration / 1000., h = seconds / kCompositionSegments;
    for (int i = 0; SUCCEEDED(hr) && i < kCompositionSegments; ++i) {
        auto c = CompositionSegment(i, seconds, 0.f, spline);
        hr = curve->AddCubic(delay + i * h, offset * (1.f - c.p),
            -offset * c.v, -offset * c.c2, -offset * c.c3);
    }
    if (SUCCEEDED(hr)) hr = curve->End(delay + seconds, 0.f);
    return hr;
}
// Clique ou tecla durante a animacao: concluir em pouco tempo, a partir do valor
// atual de cada curva, e devolver pelo caminho natural (cortina com o conteudo
// final). Despromover no meio deixaria a copia da cortina parada no meio-termo.
constexpr int kInterruptFinishMs = 100;
static bool Accelerate(HWND view) {
    if (!busy.load(std::memory_order_acquire) || inPaint || stopping.load(std::memory_order_acquire) ||
        g_unloading.load(std::memory_order_acquire)) return false;
    bool accelerated = false;
    for (Group& group : groups) {
        if (!Owned(group) || group.view != view || !group.frameDriven || group.canceling ||
            group.repairing) continue;
        if (group.moves) { accelerated = accelerated || group.count; continue; }
        // Ja entregando sob a cortina: deixar terminar em vez de cancelar no meio.
        if (group.awaitingHandoff) { accelerated = true; continue; }
        double now = group.timeline.Now();
        ULONGLONG start = (ULONGLONG)std::ceil(now) + 16;
        double delay = (double(start) - now) / 1000.;
        int previous = std::max(1, group.growMs);
        if (!group.pageMotion && !group.firstBatch) {
            // Nenhum item ainda: sem camadas; o proximo frame cancela o grupo e
            // os itens que chegarem ficam nativos.
            group.waitUntil = std::min<ULONGLONG>(group.waitUntil, (ULONGLONG)now);
            continue;
        }
        group.growMs = std::min(group.growMs, kInterruptFinishMs);
        double seconds = group.growMs / 1000.;
        if (group.pageMotion) {
            CompositionState* state = group.count ? group.members[0].composition : nullptr;
            group.contentPainted = true; // sem curva ainda: o proximo frame a envia ja curta
            if (!state) continue;
            accelerated = true;
            if (!state->curveStart || now >= state->finishAt) continue;
            // A curva atual ja termina antes da curta: mante-la.
            if (start + group.growMs >= state->curveStart + previous) continue;
            float remain = float(1. - WinUIEntranceEase(std::clamp((now - double(state->curveStart)) / previous, 0., 1.)));
            HRESULT hr;
            {
                std::lock_guard<std::mutex> lock(compositionMutex);
                hr = BuildPageCurve(state->pageX.Get(), delay, group.growMs, group.pageOffset.x * remain);
                if (SUCCEEDED(hr)) hr = BuildPageCurve(state->pageY.Get(), delay, group.growMs, group.pageOffset.y * remain);
                if (SUCCEEDED(hr)) hr = state->bridge->SetOffsetX(state->pageX.Get());
                if (SUCCEEDED(hr)) hr = state->bridge->SetOffsetY(state->pageY.Get());
                if (SUCCEEDED(hr)) hr = state->device->Commit();
            }
            if (FAILED(hr)) { Wh_Log(L"[PAGE] aceleracao falhou: %08X", (unsigned)hr); continue; }
            group.members[0].start = start;
            state->curveStart = start;
            state->finishAt = start + group.growMs + 32;
            continue;
        }
        // Itens que chegarem depois ficam nativos; os pendentes comecam agora.
        group.acceptUntil = std::min<ULONGLONG>(group.acceptUntil, (ULONGLONG)now);
        group.scheduled = group.count;
        for (int i = 0; i < group.count; ++i) {
            Member& member = group.members[i];
            if (!member.element || member.done) continue;
            CompositionState* state = member.composition;
            if (!state || !state->curveStart) {
                // So camadas DComp tem a corrida com o GDI; o fallback cancela na hora.
                if (state) accelerated = true;
                if (!state && member.modified && member.start <= now) {
                    // Fallback DirectUI: conservar o progresso ao encurtar a duracao.
                    double t = std::clamp((now - double(member.start)) / previous, 0., 1.);
                    member.start = (ULONGLONG)std::max(0., now - t * group.growMs);
                } else {
                    member.start = start;
                }
                continue;
            }
            if (now >= state->finishAt) continue;
            accelerated = true;
            // A curva atual ja termina antes da curta: mante-la.
            if (start + group.growMs >= state->curveStart + previous) continue;
            double t = std::clamp((now - double(state->curveStart)) / previous, 0., 1.);
            float from = FromScale(group, member);
            float scale = from + (1.f - from) * float(SplineEase(group.spline, t));
            float opacity = float(t);
            HRESULT hr;
            {
                std::lock_guard<std::mutex> lock(compositionMutex);
                hr = BuildCompositionCurve(state->curve.Get(), delay, group.growMs, scale, group.spline);
                if (SUCCEEDED(hr)) hr = state->opacityCurve->Reset();
                if (SUCCEEDED(hr) && delay > 0.) hr = state->opacityCurve->AddCubic(0., opacity, 0.f, 0.f, 0.f);
                if (SUCCEEDED(hr)) hr = state->opacityCurve->AddCubic(delay, opacity, float((1. - opacity) / seconds), 0.f, 0.f);
                if (SUCCEEDED(hr)) hr = state->opacityCurve->End(delay + seconds, 1.f);
                if (SUCCEEDED(hr)) hr = state->opacity->SetOpacity(state->opacityCurve.Get());
                if (SUCCEEDED(hr)) hr = state->transform->SetScaleX(state->curve.Get());
                if (SUCCEEDED(hr)) hr = state->transform->SetScaleY(state->curve.Get());
                if (SUCCEEDED(hr)) hr = state->device->Commit();
            }
            if (FAILED(hr)) { Wh_Log(L"[STAGGER] aceleracao falhou: %08X", (unsigned)hr); continue; }
            member.start = start;
            state->curveStart = start;
            state->finishAt = start + group.growMs + 32;
        }
    }
    return accelerated;
}
static void UpdatePage(Group& group, bool restore, double now) {
    if (!group.count) return;
    Member& member = group.members[0];
    bool finished = member.composition && member.composition->curveStart &&
        now >= member.composition->finishAt;
    if (!restore && finished && group.frameDriven && !HandoffDue(group)) return;
    if (restore || finished) {
        Restore(member);
        return;
    }
    if (!member.element || member.done || inPaint) return;
    if (!member.compositionTried) {
        // Nao iniciar apenas a cauda da curva depois de carregar miniaturas.
        if (now + group.growMs + 64 > group.deadlineAt) { Restore(member); return; }
        member.compositionTried = true;
        // A ponte nasce na posicao inicial: o conteudo que chegar pinta deslocado
        // e parado ate a curva comecar.
        if (!PrepareComposition(member, 1.f, group.content ? 0.f : 1.f, &group.pageOffset)) {
            // LineScroller nao promovivel: o container inteiro, como antes, no proximo frame.
            if (void* fallback = group.pageFallback) {
                group.pageFallback = nullptr;
                HANDLE node = member.done ? nullptr : getNode(fallback);
                if (node) {
                    member = {};
                    member.element = fallback;
                    member.node = node;
                    member.repaintPending = true;
                    return;
                }
            }
            Wh_Log(L"[PAGE] container DirectUI sem composicao elegivel; mantendo pagina estatica");
            Restore(member);
            return;
        }
        member.modified = true;
        member.repaintPending = false;
        invalidate(member.node);
        if (void* parent = getParent(member.element))
            if (HANDLE node = getNode(parent)) invalidate(node);
        if (!group.frameDriven) group.contentPainted = true;
        return;
    }
    auto* state = member.composition;
    if (!state || state->curveStart) return;
    // Em pastas pesadas o container pode pintar muito antes dos itens: mover so
    // depois do primeiro item pintado. Sem itens ate waitUntil (pasta vazia ou
    // lenta), move o que existir, como antes.
    if (!group.contentPainted && now <= group.waitUntil) return;
    if (now + group.growMs + 64 > group.deadlineAt) { Restore(member); return; }
    double actualNow = group.timeline.Now();
    member.start = std::max(group.reveal, (ULONGLONG)std::ceil(actualNow) + 16);
    double delay = std::max(0., (double(member.start) - actualNow) / 1000.);
    HRESULT hr;
    {
        std::lock_guard<std::mutex> lock(compositionMutex);
        hr = state->device->CreateAnimation(&state->pageX);
        if (SUCCEEDED(hr)) hr = state->device->CreateAnimation(&state->pageY);
        if (SUCCEEDED(hr)) hr = BuildPageCurve(state->pageX.Get(), delay, group.growMs, float(group.pageOffset.x), group.spline);
        if (SUCCEEDED(hr)) hr = BuildPageCurve(state->pageY.Get(), delay, group.growMs, float(group.pageOffset.y), group.spline);
        if (SUCCEEDED(hr) && group.content) hr = BuildCompositionCurve(state->opacityCurve.Get(),
            delay + group.holdMs / 1000., group.fadeMs, 0.f, group.spline);
        if (SUCCEEDED(hr) && group.content) hr = state->opacity->SetOpacity(state->opacityCurve.Get());
        if (SUCCEEDED(hr)) hr = state->bridge->SetOffsetX(state->pageX.Get());
        if (SUCCEEDED(hr)) hr = state->bridge->SetOffsetY(state->pageY.Get());
        if (SUCCEEDED(hr)) hr = state->device->Commit();
    }
    if (FAILED(hr)) {
        Wh_Log(L"[PAGE] curva DirectUI falhou: %08X", (unsigned)hr);
        Restore(member);
        return;
    }
    state->curveStart = member.start;
    state->finishAt = member.start + std::max(group.growMs, group.content ? group.holdMs + group.fadeMs : 0) + 32;
    if (group.cover) {
        LowerCurtain(group.view, group.cover, int(delay * 1000.), group.coverMs);
        group.cover = 0;
    }
}
static void UpdateGroup(Group* group, bool finished, double frameTime = -1.) {
    bool restore = finished || stopping.load(std::memory_order_acquire) ||
        g_unloading.load(std::memory_order_acquire) || (!group->pageMotion && !Enabled());
    if (restore) group->acceptUntil = 0;
    double now = frameTime >= 0. ? frameTime : group->timeline.Now();
    if (group->pageMotion) { UpdatePage(*group, restore, now); return; }
    if (!restore && !inPaint) Schedule(*group, (ULONGLONG)now);
    for (int i = 0; i < group->count; ++i) {
        if (restore) Restore(group->members[i]);
        else if (!group->useComposition || inPaint ||
                 !ApplyComposition(group->members[i], *group, now))
            Apply(group->members[i], now, group->growMs, FromScale(*group, group->members[i]), group->spline);
        Member& member = group->members[i];
        if (!restore && member.element && member.node && member.repaintPending) {
            member.repaintPending = false;
            invalidate(member.node);
        }
    }
}
static void FrameGroup(Group& group, double frameTime = -1.) {
    if (inPaint || !Owned(group) || !group.frameDriven || group.canceling || group.repairing) return;
    bool cancel = stopping.load(std::memory_order_acquire) ||
        g_unloading.load(std::memory_order_acquire);
    if (cancel || (!group.pageMotion && !Enabled())) { Cancel(group); return; }
    if (group.moves) { Shift::Frame(group); return; }
    double now = frameTime >= 0. ? frameTime : group.timeline.Now();
    if (group.pageMotion) {
        UpdateGroup(&group, false, frameTime);
        if (now >= group.deadlineAt || (!group.count && now > group.waitUntil) ||
            (group.count && (!group.members[0].element || group.members[0].done))) Cancel(group);
        return;
    }
    ULONGLONG hardEnd = group.deadlineAt;
    double firstEnd = std::max(double(group.reveal), now + 16.) + group.holdMs + group.maxDelay + group.growMs;
    if (now >= hardEnd || (!group.scheduled && group.count && firstEnd > hardEnd)) {
        Cancel(group);
        return;
    }
    UpdateGroup(&group, false, frameTime);
    if (group.additions) Added::FrameNameBox(group, now);
    bool settled = group.firstBatch && now > group.acceptUntil, composed = false;
    for (int i = 0; settled && i < group.count; ++i) {
        const Member& member = group.members[i];
        settled = !member.element || member.done || member.settled;
        composed = composed || (member.element && !member.done && member.settled);
    }
    if (settled && composed && HandoffDue(group)) UpdateGroup(&group, false, frameTime);
    bool done = group.firstBatch && now > group.acceptUntil;
    for (int i = 0; done && i < group.count; ++i)
        done = !group.members[i].element || group.members[i].done;
    // O cancelamento ocorre no owner, fora do callback da acao nativa.
    if (done) Cancel(group);
    else if (!group.firstBatch && now > group.waitUntil) Cancel(group);
}
static void FrameView(HWND view, double frameTime = -1.) {
    if (inPaint || !busy.load(std::memory_order_acquire)) return;
    for (Group& group : groups)
        if (Owned(group) && group.view == view) FrameGroup(group, frameTime);
}
static bool WaitingForItems(HWND view, double now) {
    if (!busy.load(std::memory_order_acquire) || stopping.load(std::memory_order_acquire) ||
        g_unloading.load(std::memory_order_acquire) || !Enabled()) return false;
    for (Group& group : groups)
        if (Owned(group) && !group.pageMotion && !group.additions && !group.moves && group.frameDriven && !group.canceling && !group.repairing && group.view == view) {
            if (!group.firstBatch) return now <= group.waitUntil;
            for (int i = 0; i < group.count; ++i) {
                const Member& member = group.members[i];
                if (member.element && !member.done && !member.modified) return true;
            }
            return false;
        }
    return false;
}
static bool ActiveView(HWND view) {
    if (!busy.load(std::memory_order_acquire)) return false;
    for (Group& group : groups)
        if (Owned(group) && !group.canceling && !group.repairing && group.view == view) return true;
    return false;
}
static void RebasePending(HWND view, ULONGLONG reveal) {
    if (!busy.load(std::memory_order_acquire)) return;
    for (Group& group : groups)
        if (Owned(group) && group.frameDriven && !group.canceling && !group.repairing &&
            group.view == view && !group.pageMotion && !group.additions && !group.moves && !group.scheduled) {
            if (reveal > group.waitUntil) { Cancel(group); continue; }
            group.reveal = reveal;
            if (group.firstBatch) {
                group.firstBatch = std::max(group.firstBatch, reveal);
                group.acceptUntil = group.firstBatch + group.collectMs;
            }
            // waitUntil e o limite absoluto armado com a acao: nao prolongar
            // indefinidamente uma pasta vazia nem exceder o lifetime nativo.
        }
}
static void WINAPI ActionProc(void* info) {
    BYTE* bytes = static_cast<BYTE*>(info);
    Group* group = *reinterpret_cast<Group**>(bytes + sizeof(void*));
    bool finished = *reinterpret_cast<BOOL*>(bytes +
        (sizeof(void*) == 8 ? 0x20 : 0x18)) != FALSE;
    if (!group || !Owned(*group) || group->canceling) return;
    if (group->repairing) {
        if (group->repairPass++) RepaintParents(*group);
        if (finished) {
            group->action = nullptr;
            // UI ocupada pode entregar so o callback final. Reagendar conserva
            // um ciclo entre a despromocao e a primeira repintura do pai.
            if (QueueParentRepaint(*group)) return;
            group->state.store(Reserved, std::memory_order_seq_cst);
            Release(*group);
        }
        return;
    }
    // Sem navegacao nao ha worker: a propria acao dirige os arquivos novos.
    if ((group->additions || group->moves || group->content) && !finished) {
        FrameGroup(*group);
        return;
    }
    // O worker da view dirige os frames no owner. A acao DUI conserva o
    // lifetime/contexto; fora desse caminho, tambem fornece os frames.
    if (!group->frameDriven || finished || stopping.load(std::memory_order_acquire) ||
        g_unloading.load(std::memory_order_acquire) || (!group->pageMotion && !Enabled()))
        UpdateGroup(group, finished);
    if (finished) {
        // O HACTION deixa de existir depois deste callback natural.
        group->action = nullptr;
        if (QueueParentRepaint(*group)) return;
        group->state.store(Reserved, std::memory_order_seq_cst);
        Release(*group);
    }
}
static void ForgetElement(void* element) {
    Follow::Forget(element);
    Removal::Destroy(element);
    if (busy.load(std::memory_order_acquire)) {
        for (Group& group : groups) if (Owned(group)) {
            if (group.pageFallback == element) group.pageFallback = nullptr;
            for (int i = 0; i < group.count; ++i)
                if (group.members[i].element == element) {
                    DetachComposition(group.members[i], true);
                    group.members[i] = {};
                }
        }
    }
}
static void STAGGER_MEMBER DestroyHook(void* element) {
    ForgetElement(element);
    originalDestroy(element);
}
static void AfterDeleteHandle() {
    bool follow = Follow::Any();
    if (!busy.load(std::memory_order_acquire) && !Removal::Active() && !follow) return;
    bool owned = false;
    for (Group& group : groups) owned = owned || Owned(group);
    if (!owned && !Removal::Active() && !follow) return;
    DWORD error = GetLastError();
    SetLastError(ERROR_SUCCESS);
    createAction(nullptr);
    bool gone = GetLastError() == 0x80040014; // DU_E_NOCONTEXT
    if (gone) {
        Follow::ForgetThread();
        Removal::ContextGone();
        for (Group& group : groups) if (Owned(group)) {
            // O contexto ja destruiu os gadgets: nao tocar neles nem HACTION.
            group.state.store(Reserved, std::memory_order_seq_cst);
            Release(group);
        }
    }
    SetLastError(error);
}
static BOOL WINAPI DeleteHook(HANDLE handle) {
    BOOL result = originalDelete(handle);
    AfterDeleteHandle();
    return result;
}
static void* EmptyFolderText(void* element);
// Area rolavel das views de itens; a distancia da rolagem e a pagina partem dela.
static bool IsLineScrollerElement(void* element) {
    void* value = nullptr;
    PCWSTR name = getClass(element, &value);
    bool match = name && !wcscmp(name, L"LineScroller");
    if (value) releaseValue(value);
    return match;
}
static bool OnPagePaint(void* element) {
    if (!live.load(std::memory_order_acquire) || !busy.load(std::memory_order_acquire) ||
        stopping.load(std::memory_order_acquire) || g_unloading.load(std::memory_order_acquire)) return true;
    bool interested = false;
    for (Group& group : groups)
        interested = interested || (Owned(group) && group.pageMotion && !group.canceling && !group.repairing &&
            (!group.count || (group.members[0].element && !group.members[0].modified && !group.members[0].done)));
    if (!interested) return true;
    // A pagina move a area rolavel (LineScroller), nao o cabecalho de colunas:
    // a camada e pintada fora do BeginPaint e preserva alfa, e mods que
    // estilizam o header pelo caminho GDI normal (Styler, Modernizer) mudariam
    // a cor dele so durante a animacao. Sem LineScroller (pasta vazia em outra
    // estrutura), o filho comum abaixo do HWNDElement, nunca a raiz/background.
    void* container = element;
    void* scroller = nullptr;
    for (int depth = 0; container && depth < 64; ++depth) {
        if (!scroller && IsLineScrollerElement(container)) scroller = container;
        void* parent = getParent(container);
        if (!parent || !getParent(parent)) break;
        container = parent;
    }
    if (!container || !getParent(container)) return true;
    HWND hwnd = nullptr;
    void* ancestor = container;
    for (int depth = 0; ancestor && !hwnd && depth < 64; ++depth) {
        hwnd = getHwnd(ancestor);
        ancestor = getParent(ancestor);
    }
    for (Group& group : groups) if (Owned(group) && group.pageMotion && !group.canceling &&
        !group.repairing && (hwnd == group.view || IsChild(group.view, hwnd))) {
        if (group.count) {
            // Segura so o que fica dentro da camada ate a ponte estar pronta.
            auto& member = group.members[0];
            bool inside = member.element == scroller || member.element == container;
            return !inside || member.modified || member.done;
        }
        if (group.timeline.Now() > group.waitUntil) return true;
        // O cabecalho pinta antes da lista: espera um elemento da area rolavel.
        void* page = scroller ? scroller : EmptyFolderText(element) ? container : nullptr;
        if (!page) return true;
        HANDLE node = getNode(page);
        if (!node || !NativeIdentity(node) || getAlpha(page) != 255) return true;
        auto& member = group.members[0];
        member = {};
        member.element = page;
        member.node = node;
        member.repaintPending = true;
        group.pageFallback = page == scroller ? container : nullptr;
        group.count = 1;
        // Somente registrar/gatear: promover e submeter curvas no proximo
        // frame do owner, nunca dentro do callback de pintura.
        return false;
    }
    return true;
}
static bool OnPaint(void* element) {
    if (!live.load(std::memory_order_acquire) || !busy.load(std::memory_order_acquire) ||
        stopping.load(std::memory_order_acquire) ||
        g_unloading.load(std::memory_order_acquire) || !Enabled()) return true;
    bool owned = false;
    for (Group& group : groups) if (Owned(group) && !group.pageMotion && !group.additions && !group.moves && !group.canceling && !group.repairing) {
        owned = true;
    }
    if (!owned) return true;
    int ancestorDepth = 0;
    void* item = FindPaintedItem(element, &ancestorDepth);
    if (!item) return true;
    element = item;
    HWND hwnd = nullptr;
    void* ancestor = element;
    for (int depth = 0; ancestor && !hwnd && depth < 64; ++depth) {
        hwnd = getHwnd(ancestor);
        ancestor = getParent(ancestor);
    }
    Group* target = nullptr;
    for (Group& group : groups) if (Owned(group) && !group.pageMotion && !group.additions && !group.moves && !group.canceling && !group.repairing &&
        (hwnd == group.view || IsChild(group.view, hwnd))) {
        target = &group;
        break;
    }
    if (!target) return true;
    Removal::Observe(element, target->view);
    ULONGLONG now = (ULONGLONG)target->timeline.Now();
    for (int i = 0; i < target->count; ++i)
        if (target->members[i].element == element) {
            bool ready = target->members[i].modified || target->members[i].done;
            return ready;
        }
    ULONGLONG acceptUntil = target->frameDriven && !target->firstBatch
        ? target->waitUntil : target->acceptUntil;
    if (now > acceptUntil) {
        return true;
    }
    if (target->count >= kMembers) {
        return true;
    }
    HANDLE node = getNode(element);
    // Nao disputar transformacoes preexistentes da Shell ou de outro mod.
    if (!node || !NativeIdentity(node) || (getAlpha && getAlpha(element) != 255)) return true;
    if (target->frameDriven && !target->firstBatch) {
        target->firstBatch = std::max(target->reveal, now);
        target->acceptUntil = target->firstBatch + target->collectMs;
        target->reveal = target->firstBatch;
    }
    Member& member = target->members[target->count++];
    member = {};
    member.element = element;
    member.node = node;
    // O primeiro tick distribui os inicios pelo lote completo e prepara a
    // escala fora do paint. Ate la, nem o item nem seus filhos sao pintados.
    member.repaintPending = true;
    return false;
}
// Texto "Esta pasta esta vazia": id EmptyTextFocusable do UIFILE 40960 do
// ExplorerFrame. O atomo local e o mesmo devolvido por Element::GetID, mas e
// recriado com outro valor quando a ultima view que o usa fecha: sem cache.
static void* EmptyFolderText(void* element) {
    if (!getId) return nullptr;
    ATOM id = FindAtomW(L"EmptyTextFocusable");
    if (!id) return nullptr;
    for (int depth = 0; element && depth < 3; ++depth, element = getParent(element))
        if (getId(element) == id) return element;
    return nullptr;
}
// Pagina preparada aguardando conteudo: o elemento e um item (ou filho dele),
// ou o texto de pasta vazia, dentro do seu container. Avaliado antes do
// callback, que pode destrui-lo.
static Group* PageAwaitingContent(void* element) {
    if (!busy.load(std::memory_order_acquire)) return nullptr;
    void* item = nullptr;
    bool searched = false;
    for (Group& group : groups) {
        if (!Owned(group) || !group.pageMotion || group.canceling || group.repairing ||
            group.contentPainted || !group.count) continue;
        const Member& page = group.members[0];
        if (!page.element || page.done || !page.composition || page.composition->curveStart) continue;
        if (!searched) {
            int depth = 0;
            item = FindPaintedItem(element, &depth);
            if (!item) item = EmptyFolderText(element);
            searched = true;
        }
        void* ancestor = item;
        for (int depth = 0; ancestor && depth < 64; ++depth, ancestor = getParent(ancestor))
            if (ancestor == page.element) return &group;
    }
    return nullptr;
}
static HRESULT WINAPI DisplayHook(HANDLE node, void* element, void* event) {
    // EventMsg: cbSize e mensagem sao DWORDs nas duas arquiteturas.
    // 0x8002 despacha o Paint virtual; 0x40001 e o resultado handled nativo.
    struct Header { DWORD size, message; } header{};
    if (event) memcpy(&header, event, sizeof(header));
    if (!element || header.size < sizeof(header) || header.message != 0x8002)
        return originalDisplay(node, element, event);
    bool previous = inPaint;
    inPaint = true;
    // O layout da roda nativa so se aplica depois do OnPositionChanged: a
    // pintura e o primeiro ponto com a posicao final dos itens.
    Follow::Update();
    if (busy.load(std::memory_order_acquire)) Follow::TrackPaint(element);
    Removal::ObservePaint(element);
    Group* waiting = PageAwaitingContent(element);
    unsigned serial = waiting ? waiting->serial : 0;
    bool ready = OnPagePaint(element) && OnPaint(element) && Added::OnPaint(element);
    HRESULT result = ready ? originalDisplay(node, element, event) : HRESULT(0x40001);
    // Paint bloqueado pelo staggering ou com falha nao libera o movimento.
    if (waiting && ready && SUCCEEDED(result) && Owned(*waiting) && waiting->serial == serial)
        waiting->contentPainted = true;
    inPaint = previous;
    return result;
}
static FARPROC Export(HMODULE module, const char* x64, const char* x86) {
    return GetProcAddress(module, sizeof(void*) == 8 ? x64 : x86);
}
namespace Removal {
// IDefItem is queried, never obtained by subtracting an object offset. The
// private IID and 8-byte ITEMKEY were checked against CDefItem's QITAB and
// GetItemData. The x64 Shell notification path requires the exact symbols
// and capture APIs; unavailable dependencies keep entrance unaffected.
struct Key { DWORD slot, generation; };
static_assert(sizeof(Key) == 8);
struct DefItem : IUnknown {
    virtual HRESULT STDMETHODCALLTYPE SetItemData(const Key*, IUnknown*) = 0;
    virtual HRESULT STDMETHODCALLTYPE GetItemData(Key*, IUnknown**) = 0;
};
constexpr IID defItemIid{0xb2334792,0x88cf,0x479c,{0xad,0x3b,0xe2,0xf3,0x0e,0x64,0x83,0x94}};
constexpr IID unknownIid{0,0,0,{0xc0,0,0,0,0,0,0,0x46}};
using ItemFn = HRESULT(STAGGER_MEMBER*)(void*, IUnknown**);
using EnumFn = HRESULT(STAGGER_MEMBER*)(void*, HRESULT(*)(void*, void*), void*);
using ViewFn = void*(*)(void*);
using BoundsFn = HRESULT(STAGGER_MEMBER*)(void*, RECT*);
using DeletedFn = void(STAGGER_MEMBER*)(void*, const Key*, ULONG);
using DetachFn = BOOL(WINAPI*)(UINT, HANDLE, DWORD*, IUnknown**, IUnknown**, IUnknown**, IUnknown**);
using ReleaseDetachedFn = BOOL(WINAPI*)(UINT, DWORD);
static ItemFn getItem;
static EnumFn enumItems;
static ViewFn getView;
static BoundsFn getBounds;
static DeletedFn originalDeleted;
static DetachFn detachVisuals;
static ReleaseDetachedFn releaseDetached;
static HMODULE storageModule;
static std::atomic<bool> ready{false};
static bool NativeDeletionAvailable() {
#ifdef _WIN64
    return NativeCompositionAvailable() && getItem && enumItems && getView &&
        getBounds && detachVisuals && releaseDetached && nativeItemVtable && originalDeleted;
#else
    return false;
#endif
}
struct Witness {
    DWORD owner = 0;
    HANDLE ownerHandle = nullptr;
    HWND view = nullptr;
    void* itemsView = nullptr;
};
static Witness witnesses[16]; // ownerLock protects reservation and reclamation.
struct Surface {
    Microsoft::WRL::ComPtr<IDCompositionDevice> device;
    Microsoft::WRL::ComPtr<IDCompositionVisual> placement, parent, content;
    Microsoft::WRL::ComPtr<IDCompositionEffectGroup> opacity;
    Microsoft::WRL::ComPtr<IDCompositionAnimation> opacityCurve;
    DWORD ticket = ~0u;
    bool attached = false;
};
// Chave e colecao do item que o elemento mostra agora; o Explorer reaproveita elementos.
static bool ItemKey(void* element, Key& key, void*& collection) {
    Microsoft::WRL::ComPtr<IUnknown> native, source, identity;
    Microsoft::WRL::ComPtr<DefItem> def;
    if (FAILED(getItem(element, native.GetAddressOf())) || !native ||
        FAILED(native->QueryInterface(defItemIid, reinterpret_cast<void**>(def.GetAddressOf()))) ||
        FAILED(def->GetItemData(&key, source.GetAddressOf())) || !source || FAILED(source.As(&identity)))
        return false;
    collection = identity.Get();
    return true;
}
namespace Scene {
static bool Active();
static int Views(HWND* out,int max);
static bool NeedsAlpha(HANDLE node, HWND* view);
static void CancelView(HWND view);
static void Destroy(void* element);
static void ContextGone();
static void Reclaim();
}
static bool NeedsAlpha(HANDLE node, HWND* view) {return Scene::NeedsAlpha(node, view);}
static HRESULT BuildScale(IDCompositionAnimation* curve, int ms, const ThemeMotion& motion) {
    HRESULT hr = curve->Reset();
    double seconds = ms / 1000., h = seconds / kCompositionSegments;
    auto value = [&](double t) { return 1. - (1. - motion.scale) * SplineEase(motion.spline, t); };
    auto slope = [&](double t) {
        double a = std::max(0., t-.0001), b = std::min(1., t+.0001);
        return (value(b)-value(a))/(b-a)/seconds;
    };
    for (int i = 0; SUCCEEDED(hr) && i < kCompositionSegments; ++i) {
        double a = double(i)/kCompositionSegments, b = double(i+1)/kCompositionSegments;
        double p = value(a), q = value(b), v = slope(a), w = slope(b);
        hr = curve->AddCubic(i*h, (float)p, (float)v,
            (float)((3*(q-p)/h-2*v-w)/h), (float)((2*(p-q)/h+v+w)/(h*h)));
    }
    return FAILED(hr) ? hr : curve->End(seconds, motion.scale);
}
namespace Scene {
struct Item {
    Member member;
    Key key{};
    void* collection=nullptr; // identity token only; never dereferenced or released off-owner
    bool selected=false, started=false;
};
struct Data {
    HWND view=nullptr, hwnd=nullptr;
    SIZE viewport{};
    UINT_PTR subclassId=0;
    bool subclassed=false, inputRemoveFailed=false;
    void* parent=nullptr;
    HANDLE parentNode=nullptr, action=nullptr;
    Member root;
    Surface snapshot;
    Item items[kMembers];
    int count=0, durationMs=100;
    bool preparing=true, detached=false, canceled=false, canceling=false, contextDead=false;
    bool rootRef=false, retiring=false, backingReleased=false, held=false;
    bool curtain=false, curtainTried=false, coverCancel=false;
    uint64_t curtainGeneration=0;
    unsigned repairPass=0;
    unsigned nativeDepth=0;
    ULONGLONG created=0, swapAt=0, exitAt=0, hiddenAt=0; // exitAt: fim da saida do item
};
struct Slot {
    std::atomic<int> state{Free};
    std::atomic<DWORD> owner{0};
    HANDLE ownerHandle=nullptr;
    Data* data=nullptr; // trivial static storage; explicit owner/context cleanup
};
static Slot slots[16];
static std::atomic<unsigned> active{0};
static bool Owned(const Slot& s) {return s.state.load(std::memory_order_acquire)==Busy&&s.owner==GetCurrentThreadId();}
static bool Active() {
    // Include reservations: unload must not pass a slot still allocating its
    // owner data before the second stopping check below.
    for(auto& s:slots)if(s.state.load(std::memory_order_seq_cst)!=Free)return true;
    return false;
}
static bool NeedsAlpha(HANDLE node, HWND* view) {
    if(!active.load(std::memory_order_acquire)||!node)return false;
    for(auto& s:slots)if(Owned(s)&&s.data){
        auto& d=*s.data;
        bool layer=d.root.element&&(d.rootRef||(d.root.composition&&d.root.composition->layerRef))&&d.root.node==node&&!(getGadgetFlags(node)&0x200);
        if(!layer&&!d.detached)for(int i=0;i<d.count&&!layer;++i){auto& m=d.items[i].member;
            layer=m.element&&m.node==node&&m.composition&&m.composition->layerRef;
        }
        if(layer){if(view)*view=d.hwnd;return true;}
    }
    return false;
}
static Slot* Find(HWND view) {for(auto& s:slots)if(Owned(s)&&s.data&&s.data->view==view)return &s;return nullptr;}
static LRESULT CALLBACK InputSubclass(HWND,UINT,WPARAM,LPARAM,UINT_PTR,DWORD_PTR);
static bool RemoveInput(Data& d) {
    if(!d.subclassed)return true;
    if(d.hwnd&&!RemoveWindowSubclass(d.hwnd,InputSubclass,d.subclassId)&&IsWindow(d.hwnd)){
        if(!d.inputRemoveFailed)Wh_Log(L"[STAGGER] falha ao remover protecao de entrada hwnd=%p",d.hwnd);
        d.inputRemoveFailed=true;return false;
    }
    d.subclassed=false;
    return true;
}
static void FreeSlot(Slot& s,bool ownerLockHeld=false) {
    // Native tickets/gadgets are owned by a dead context on this path, or
    // have already been retired by the owner. Only COM/handles remain.
    if(s.data&&s.owner==GetCurrentThreadId()&&WaitForSingleObject(s.ownerHandle,0)==WAIT_TIMEOUT&&!RemoveInput(*s.data)){
        s.data->contextDead=true;return; // Keep callback userdata alive until removal succeeds.
    }
    if(!ownerLockHeld)AcquireSRWLockExclusive(&ownerLock);
    if(s.data&&s.data->curtain){LowerCurtain(s.data->view,s.data->curtainGeneration);s.data->curtain=false;}
    {std::lock_guard<std::mutex> lock(compositionMutex);
        if(s.data){
            delete s.data->root.composition;
            for(int i=0;i<s.data->count;++i)delete s.data->items[i].member.composition;
            delete s.data;
        }
    }
    s.data=nullptr;
    if(s.ownerHandle)CloseHandle(s.ownerHandle);
    s.ownerHandle=nullptr;s.state.store(Free,std::memory_order_release);active.fetch_sub(1,std::memory_order_acq_rel);
    if(!ownerLockHeld)ReleaseSRWLockExclusive(&ownerLock);
}
static HRESULT SwapAt(Data& d,int delayMs) {
    // Two complementary step curves: native layout is never suspended.
    auto* live=d.root.composition;
    if(!live||!live->opacity)return E_FAIL;
    auto& snap=d.snapshot;
    HRESULT hr=live->opacityCurve->Reset();
    if(SUCCEEDED(hr))hr=snap.opacityCurve->Reset();
    if(SUCCEEDED(hr))hr=live->opacityCurve->AddCubic(0.,0.f,0.f,0.f,0.f);
    if(SUCCEEDED(hr))hr=live->opacityCurve->End(delayMs/1000.,1.f);
    if(SUCCEEDED(hr))hr=snap.opacityCurve->AddCubic(0.,1.f,0.f,0.f,0.f);
    if(SUCCEEDED(hr))hr=snap.opacityCurve->End(delayMs/1000.,0.f);
    if(SUCCEEDED(hr))hr=live->opacity->SetOpacity(live->opacityCurve.Get());
    if(SUCCEEDED(hr))hr=snap.opacity->SetOpacity(snap.opacityCurve.Get());
    if(SUCCEEDED(hr))hr=snap.device->Commit();
    if(SUCCEEDED(hr))d.swapAt=GetTickCount64()+delayMs;
    return hr;
}
// Segura a troca pela lista viva enquanto os itens deslocados viram camadas; exact marca o
// instante definitivo, junto do inicio do deslize.
static void Hold(Data& d,int delayMs,bool exact=false) {
    if(d.preparing||d.retiring||d.canceled||GetTickCount64()>=d.swapAt)return; // ja trocada: nao trazer a lista antiga de volta
    d.held=!exact;
    std::lock_guard<std::mutex> lock(compositionMutex);
    HRESULT hr=SwapAt(d,delayMs);
    if(FAILED(hr)){Wh_Log(L"[STAGGER] troca da cena falhou: %08X",(unsigned)hr);d.canceled=true;}
}
static void Retire(Data& d) {
    if(d.retiring)return;
    d.retiring=true;
    RemoveInput(d);
    HRESULT hr=S_OK;
    {std::lock_guard<std::mutex> lock(compositionMutex);
        if(d.root.composition&&d.root.composition->opacity)hr=d.root.composition->opacity->SetOpacity(1.f);
        if(d.snapshot.opacity){HRESULT h=d.snapshot.opacity->SetOpacity(0.f);if(FAILED(h))hr=h;}
        if(d.snapshot.attached){HRESULT h=d.snapshot.parent->RemoveVisual(d.snapshot.placement.Get());
            if(SUCCEEDED(h))d.snapshot.attached=false;else hr=h;}
        if(d.snapshot.device){HRESULT h=d.snapshot.device->Commit();if(FAILED(h))hr=h;}
    }
    if(FAILED(hr))Wh_Log(L"[STAGGER] falha ao revelar layout apos remocao: %08X",(unsigned)hr);
    d.hiddenAt=GetTickCount64();
}
static LRESULT CALLBACK InputSubclass(HWND hwnd,UINT msg,WPARAM wp,LPARAM lp,UINT_PTR,DWORD_PTR ref) {
    auto* slot=reinterpret_cast<Slot*>(ref);
    if(slot&&Owned(*slot)&&slot->data&&slot->data->hwnd==hwnd){auto& d=*slot->data;
        if(d.contextDead){FreeSlot(*slot);return DefSubclassProc(hwnd,msg,wp,lp);}
        bool resize=msg==WM_SIZE&&(LOWORD(lp)!=d.viewport.cx||HIWORD(lp)!=d.viewport.cy);
        // Movimento/hover nao cancelam: a reorganizacao do layout tambem gera
        // WM_MOUSEMOVE, e a copia retida vive so ~100 ms apos a exclusao.
        bool input=msg==WM_LBUTTONDOWN||msg==WM_LBUTTONDBLCLK||msg==WM_RBUTTONDOWN||
            msg==WM_MBUTTONDOWN||msg==WM_XBUTTONDOWN||msg==WM_MOUSEWHEEL||msg==WM_MOUSEHWHEEL||
            msg==WM_KEYDOWN||msg==WM_SYSKEYDOWN||msg==WM_HSCROLL||msg==WM_VSCROLL;
        // Clique e tecla nao interrompem o deslize dos itens, que ja mostra o layout final.
        if(input&&msg!=WM_MOUSEWHEEL&&msg!=WM_MOUSEHWHEEL&&msg!=WM_HSCROLL&&msg!=WM_VSCROLL&&
            GetTickCount64()>=d.swapAt&&Shift::Holding(d.view))input=false;
        if(input||resize||msg==WM_NCDESTROY||(msg==WM_SHOWWINDOW&&!wp)){
            // Clique e tecla nao movem o conteudo: a devolucao ao GDI fica sob a cortina.
            d.coverCancel=input&&msg!=WM_MOUSEWHEEL&&msg!=WM_MOUSEHWHEEL&&msg!=WM_HSCROLL&&msg!=WM_VSCROLL;
            d.canceled=true;
            if(!d.preparing&&!inPaint)Retire(d);
            if(msg==WM_NCDESTROY){RemoveInput(d);d.hwnd=nullptr;}
        }
    }
    return DefSubclassProc(hwnd,msg,wp,lp);
}
static void ReleaseBacking(Data& d) {
    ++d.nativeDepth;
    if(d.snapshot.ticket!=~0u){
        if(!releaseDetached(0,d.snapshot.ticket))Wh_Log(L"[STAGGER] falha ao liberar layout de saida: %08X",GetLastError());
        d.snapshot.ticket=~0u;
    }
    if(d.root.composition&&!d.contextDead)DetachComposition(d.root,!d.root.element);
    if(!d.contextDead&&d.rootRef&&d.root.element&&d.root.node)releaseLayeredRef(d.root.node);
    d.rootRef=false;
    d.backingReleased=true;
    --d.nativeDepth;
}
static void Repair(Data& d) {
    if(d.parent&&d.parentNode)invalidate(d.parentNode);
    else if(d.root.element&&d.root.node)invalidate(d.root.node);
}
// O Explorer reaproveita o elemento do item excluido para outro item muito antes
// de destrui-lo (ate segundos depois). Outra chave na mesma colecao confirma a
// exclusao; falha na consulta nao confirma nada.
static bool Rebound(const Item& item) {
    Key current{};
    void* collection=nullptr;
    return item.member.element&&item.collection&&ItemKey(item.member.element,current,collection)&&
        collection==item.collection&&(current.slot!=item.key.slot||current.generation!=item.key.generation);
}
static bool Start(Data& d,Item& item);
static void WINAPI Tick(void* info) {
    auto* bytes=static_cast<BYTE*>(info);
    auto* s=*reinterpret_cast<Slot**>(bytes+sizeof(void*));
    bool final=*reinterpret_cast<BOOL*>(bytes+(sizeof(void*)==8?0x20:0x18))!=FALSE;
    if(!s||!Owned(*s)||!s->data)return;
    auto& d=*s->data;
    if(d.canceling)return;
    if(d.preparing){if(final)d.action=nullptr;return;}
    if(d.contextDead){FreeSlot(*s);return;}
    if(d.detached&&!d.retiring&&!d.canceled&&!final)
        for(int i=0;i<d.count;++i){auto& item=d.items[i];
            if(item.selected&&!item.started&&Rebound(item))Start(d,item);
        }
    // Os itens que fecham o espaco deslizam dentro desta cena: devolver tudo junto no fim deles.
    if(d.canceled||stopping.load()||g_unloading.load()||!Enabled()||
        (GetTickCount64()>=d.swapAt+32&&!Shift::Holding(d.view))||final)Retire(d);
    // Fim natural ou interrupcao por clique/tecla: cobrir a devolucao do container ao GDI.
    if(d.retiring&&!d.backingReleased&&!d.curtainTried&&!stopping.load()&&!g_unloading.load()&&Enabled()&&
        (d.coverCancel||(!d.canceled&&GetTickCount64()>=d.swapAt))){
        d.curtainTried=true;ULONGLONG ready=0;
        if((d.curtain=RaiseCurtain(d.view,ready,d.curtainGeneration)))d.hiddenAt=std::max(d.hiddenAt,ready-32);
    }
    if(d.retiring&&!d.backingReleased&&GetTickCount64()>=d.hiddenAt+32)ReleaseBacking(d);
    if(d.contextDead){FreeSlot(*s);return;}
    if(d.retiring&&d.backingReleased&&d.repairPass++==1)Repair(d);
    if(!final&&d.retiring&&d.backingReleased&&d.repairPass>=2){
        HANDLE action=d.action;d.canceling=true;
        bool deleted=!action||originalDelete(action);
        if(!Owned(*s)||s->data!=&d)return;
        d.canceling=false;
        if(deleted){d.action=nullptr;FreeSlot(*s);return;}
    }
    if(final){
        d.action=nullptr;
        if(!d.backingReleased||d.repairPass<2){
            Action repair{sizeof(Action),0.f,.1f,0.f,0,8,Tick,s};d.action=createAction(&repair);
            if(d.action)return;
        }
        if(!d.backingReleased)ReleaseBacking(d);
        if(d.repairPass<2)Repair(d);
        FreeSlot(*s);
    }
}
static void CancelView(HWND view) {
    for(auto& s:slots)if(Owned(s)&&s.data&&s.data->view==view){
        // Rolagem/navegacao: sem cortina, mesmo depois de clique ou tecla.
        s.data->coverCancel=false;
        s.data->canceled=true;
        if(!s.data->preparing&&!inPaint)Retire(*s.data);
    }
}
static int Views(HWND* out,int max) {
    int n=0;
    for(auto& s:slots)if(Owned(s)&&s.data&&s.data->view&&n<max){
        bool known=false;for(int i=0;i<n;++i)known=known||out[i]==s.data->view;
        if(!known)out[n++]=s.data->view;
    }
    return n;
}
static void ContextGone() {
    for(auto& s:slots)if(Owned(s)&&s.data){
        if(s.data->preparing||s.data->nativeDepth){
            s.data->contextDead=true;
            s.data->canceled=true;
        }else{
            FreeSlot(s);
        }
    }
}
static void Reclaim() {
    AcquireSRWLockExclusive(&ownerLock);
    for(auto& s:slots)if(s.state.load(std::memory_order_acquire)==Busy&&WaitForSingleObject(s.ownerHandle,0)==WAIT_OBJECT_0)FreeSlot(s,true);
    ReleaseSRWLockExclusive(&ownerLock);
}
static bool Start(Data& d,Item& item) {
    auto* c=item.member.composition;
    BOOL animations=TRUE;SystemParametersInfoW(SPI_GETCLIENTAREAANIMATION,0,&animations,0);
    if(!c||d.preparing||!d.detached||d.retiring||d.canceled||inPaint||!animations||!Enabled()||
        stopping.load()||g_unloading.load()||GetTickCount64()>=d.swapAt||GetTickCount64()>d.created+350)return false;
    HRESULT hr;
    {std::lock_guard<std::mutex> lock(compositionMutex);
        hr=BuildScale(c->curve.Get(),d.durationMs,CurrentThemeMotions().remove);
        if(SUCCEEDED(hr))hr=c->opacityCurve->Reset();
        if(SUCCEEDED(hr))hr=c->opacityCurve->AddCubic(0.,1.f,-1000.f/d.durationMs,0.f,0.f);
        if(SUCCEEDED(hr))hr=c->opacityCurve->End(d.durationMs/1000.,0.f);
        if(SUCCEEDED(hr))hr=c->transform->SetScaleX(c->curve.Get());
        if(SUCCEEDED(hr))hr=c->transform->SetScaleY(c->curve.Get());
        if(SUCCEEDED(hr))hr=c->opacity->SetOpacity(c->opacityCurve.Get());
        if(SUCCEEDED(hr))hr=SwapAt(d,std::max(d.durationMs,d.held?int(d.swapAt-GetTickCount64()):0));
        if(SUCCEEDED(hr))d.exitAt=GetTickCount64()+d.durationMs;
    }
    if(FAILED(hr)){Wh_Log(L"[STAGGER] curva da saida retida falhou: %08X",(unsigned)hr);d.canceled=true;return false;}
    item.started=true;return true;
}
static void Destroy(void* element) {
    for(auto& s:slots)if(Owned(s)&&s.data){auto& d=*s.data;
        if(d.root.element==element){
            if(d.root.composition)DetachComposition(d.root,true);
            d.root.element=nullptr;d.root.node=nullptr;d.rootRef=false;d.canceled=true;
        }
        if(d.parent==element){d.parent=nullptr;d.parentNode=nullptr;d.canceled=true;}
        for(int i=0;i<d.count;++i){auto& item=d.items[i];auto& m=item.member;
            if(m.element!=element)continue;
            if(!d.detached){if(m.composition)DetachComposition(m,true);}
            else if(item.selected&&!item.started)Start(d,item);
            m.element=nullptr;m.node=nullptr;
        }
    }
}
static HRESULT Collect(void* element,void* context) {
    auto& d=*static_cast<Data*>(context);
    if(d.canceled||d.count>=kMembers||!element)return S_OK;
    void* vtable=nullptr;memcpy(&vtable,element,sizeof(vtable));
    if(!nativeItemVtable||vtable!=nativeItemVtable)return S_OK;
    RECT bounds{},client{},intersection{};
    if(FAILED(getBounds(element,&bounds))||IsRectEmpty(&bounds)||!GetClientRect(d.hwnd,&client)||!IntersectRect(&intersection,&bounds,&client))return S_OK;
    auto& item=d.items[d.count++];item.member.element=element;item.member.node=getNode(element);
    ItemKey(element,item.key,item.collection);
    return S_OK;
}
static Slot* Begin(HWND view,void* nativeView,IUnknown* source=nullptr,const Key* key=nullptr) {
    if(Slot* existing=Find(view))return existing;
    if(inPaint||stopping.load(std::memory_order_seq_cst)||g_unloading.load()||!Enabled()||
        !originalDelete||!alphaPaintLive.load()||!enumItems||!getBounds)return nullptr;
    Slot* slot=nullptr;
    AcquireSRWLockExclusive(&ownerLock);
    for(auto& s:slots){int expected=Free;if(s.state.compare_exchange_strong(expected,Reserved)){slot=&s;break;}}
    if(slot){slot->ownerHandle=OpenThread(SYNCHRONIZE,FALSE,GetCurrentThreadId());
        if(!slot->ownerHandle){slot->state.store(Free);slot=nullptr;}}
    ReleaseSRWLockExclusive(&ownerLock);
    if(!slot)return nullptr;
    auto* data=new(std::nothrow) Data;
    if(!data){CloseHandle(slot->ownerHandle);slot->ownerHandle=nullptr;slot->state.store(Free);return nullptr;}
    slot->data=data;slot->owner=GetCurrentThreadId();active.fetch_add(1);slot->state.store(Busy,std::memory_order_seq_cst);
    if(stopping.load(std::memory_order_seq_cst)||g_unloading.load()||!Enabled()){FreeSlot(*slot);return nullptr;}
    auto& d=*data;d.view=view;d.hwnd=getHwnd(nativeView);d.created=GetTickCount64();d.swapAt=d.created+250;
    AcquireSRWLockShared(&g_sLock);d.durationMs=DeleteDuration(g_s.duration);ReleaseSRWLockShared(&g_sLock);
    bool okay=d.hwnd&&IsWindowVisible(d.hwnd)&&GetWindowThreadProcessId(d.hwnd,nullptr)==GetCurrentThreadId()&&
        nativeView;
    if(okay)okay=SUCCEEDED(enumItems(nativeView,Collect,&d))&&d.count>0&&!d.canceled;
    if(okay&&source&&key){
        bool matched=false;
        for(int i=0;i<d.count;++i){auto& item=d.items[i];
            item.selected=item.collection==source&&item.key.slot==key->slot&&item.key.generation==key->generation;
            matched=matched||item.selected;
        }
        // Offscreen/unrelated changes must not snapshot or hold this view.
        if(!matched){FreeSlot(*slot);return nullptr;}
    }
    // UIItemsView can itself be the HWND root. Never detach that root: its
    // backing/background and target attachment belong to the host. Freeze the
    // common child containing all realized items/sections, not the HWND backing.
    void* container=okay?d.items[0].member.element:nullptr;
    for(int depth=0;container&&depth<64;++depth){void* p=getParent(container);if(!p||!getParent(p))break;container=p;}
    // So a area rolavel, como na entrada da pagina: o cabecalho de colunas fica no
    // caminho normal, fora da camada, onde o fundo dele nao se soma ao da janela.
    // Sem LineScroller que contenha todos os itens, vale o filho da raiz.
    {
        auto under=[&](void* ancestor,void* element){
            for(int depth=0;element&&element!=ancestor&&depth<64;++depth)element=getParent(element);
            return element&&element==ancestor;
        };
        void* scroller=nullptr;
        for(void* a=container?getParent(d.items[0].member.element):nullptr;a&&a!=container&&!scroller;a=getParent(a))
            if(IsLineScrollerElement(a))scroller=a;
        HANDLE node=scroller?getNode(scroller):nullptr;
        bool usable=node&&getParent(scroller)&&getAlpha(scroller)==255&&NativeIdentity(node)&&
            !(getGadgetStyle(node)&0x80000)&&!(getGadgetFlags(node)&0x200);
        for(int i=0;usable&&i<d.count;++i)usable=under(scroller,d.items[i].member.element);
        if(usable)container=scroller;
    }
    d.root.element=container;d.root.node=container?getNode(container):nullptr;
    d.parent=container?getParent(container):nullptr;d.parentNode=d.parent?getNode(d.parent):nullptr;
    okay=okay&&d.parentNode&&d.root.node&&getAlpha(container)==255&&NativeIdentity(d.root.node)&&
        !(getGadgetStyle(d.root.node)&0x80000)&&!(getGadgetFlags(d.root.node)&0x200);
    for(int i=0;okay&&i<d.count;++i){
        void* ancestor=d.items[i].member.element;
        for(int depth=0;ancestor&&ancestor!=container&&depth<64;++depth)ancestor=getParent(ancestor);
        okay=ancestor==container;
    }
    if(!okay){FreeSlot(*slot);return nullptr;}
    Action action{sizeof(Action),0.f,(5*d.durationMs+1500)/1000.f,0.f,0,8,Tick,slot};
    if(!d.contextDead)d.action=createAction(&action);okay=okay&&d.action;
    if(okay){
        RECT client{};okay=!!GetClientRect(d.hwnd,&client);
        d.viewport={client.right-client.left,client.bottom-client.top};d.subclassId=reinterpret_cast<UINT_PTR>(slot);
        if(okay){d.subclassed=!!SetWindowSubclass(d.hwnd,InputSubclass,d.subclassId,reinterpret_cast<DWORD_PTR>(slot));okay=d.subclassed;}
    }
    // The snapshot is a sibling of live content INSIDE its own buffer. Never
    // promote the host root merely to obtain an attachment point for the copy.
    if(okay){d.rootRef=!!addLayeredRef(d.root.node);okay=d.rootRef;}
    for(int i=0;okay&&i<d.count;++i){auto& m=d.items[i].member;
        if(m.element&&m.node&&getAlpha(m.element)==255&&NativeIdentity(m.node))PrepareComposition(m,1.f);
        okay=!d.canceled&&!d.contextDead;
    }
    if(okay&&source){bool eligible=false;
        for(int i=0;i<d.count;++i)eligible=eligible||(d.items[i].selected&&d.items[i].member.composition);
        okay=eligible;
    }
    if(okay){
        invalidate(d.root.node);if(d.parentNode)invalidate(d.parentNode);
        RedrawWindow(d.hwnd,nullptr,nullptr,RDW_INVALIDATE|RDW_UPDATENOW);
        okay=!d.canceled&&!d.contextDead&&d.root.element&&!stopping.load()&&!g_unloading.load()&&Enabled();
    }
    if(okay){
        Microsoft::WRL::ComPtr<IUnknown> p,c,dev,b,co,pl,device;
        if(okay)okay=!!detachVisuals(0,d.root.node,&d.snapshot.ticket,b.GetAddressOf(),co.GetAddressOf(),pl.GetAddressOf(),device.GetAddressOf());
        if(okay){
            d.detached=true;
            for(int i=0;i<d.count;++i){auto& m=d.items[i].member;
                if(d.contextDead||!d.root.element)break;
                if(m.composition&&m.composition->layerRef){m.composition->layerRef=false;
                    if(m.element&&m.node)releaseLayeredRef(m.node);}
                m.node=nullptr;
            }
            if(d.canceled||d.contextDead||!d.root.element)okay=false;
            if(okay){
                auto* live=new(std::nothrow) CompositionState;
                d.root.composition=live;
                if(live){live->layerRef=true;d.rootRef=false;}
                HRESULT hr=live?S_OK:E_OUTOFMEMORY;
                if(SUCCEEDED(hr)&&!getGadgetVisual(0,d.root.node,reinterpret_cast<void**>(p.GetAddressOf()),reinterpret_cast<void**>(c.GetAddressOf()),reinterpret_cast<void**>(dev.GetAddressOf())))hr=E_FAIL;
                if(d.canceled||d.contextDead||!d.root.element)hr=E_ABORT;
                {
                    std::lock_guard<std::mutex> lock(compositionMutex);
                    constexpr IID vi{0x4d93059d,0x097b,0x4651,{0x9a,0x60,0xf0,0xf2,0x51,0x16,0xe2,0xf3}};
                    Microsoft::WRL::ComPtr<IDCompositionVisual> oldBuffer;
                    if(SUCCEEDED(hr))hr=b->QueryInterface(vi,reinterpret_cast<void**>(oldBuffer.GetAddressOf()));
                    if(SUCCEEDED(hr))hr=co->QueryInterface(vi,reinterpret_cast<void**>(d.snapshot.content.GetAddressOf()));
                    if(SUCCEEDED(hr))hr=device.As(&d.snapshot.device);
                    if(SUCCEEDED(hr))hr=p->QueryInterface(vi,reinterpret_cast<void**>(live->parent.GetAddressOf()));
                    if(SUCCEEDED(hr))hr=c->QueryInterface(vi,reinterpret_cast<void**>(live->content.GetAddressOf()));
                    if(SUCCEEDED(hr))hr=dev.As(&live->device);
                    if(SUCCEEDED(hr))d.snapshot.parent=live->parent;
                    if(SUCCEEDED(hr))hr=live->device->CreateVisual(&live->bridge);
                    if(SUCCEEDED(hr))hr=live->device->CreateEffectGroup(&live->opacity);
                    if(SUCCEEDED(hr))hr=live->device->CreateAnimation(&live->opacityCurve);
                    if(SUCCEEDED(hr))hr=live->opacity->SetOpacity(0.f);
                    if(SUCCEEDED(hr))hr=live->bridge->SetEffect(live->opacity.Get());
                    if(SUCCEEDED(hr))hr=live->parent->AddVisual(live->bridge.Get(),TRUE,live->content.Get());
                    if(SUCCEEDED(hr))live->bridgeAttached=true;
                    if(SUCCEEDED(hr))hr=live->parent->RemoveVisual(live->content.Get());
                    if(SUCCEEDED(hr))live->contentRemoved=true;
                    if(SUCCEEDED(hr))hr=live->bridge->AddVisual(live->content.Get(),TRUE,nullptr);
                    if(SUCCEEDED(hr))live->contentInBridge=true;
                    if(SUCCEEDED(hr))hr=live->device->CreateVisual(&d.snapshot.placement);
                    if(SUCCEEDED(hr))hr=live->device->CreateEffectGroup(&d.snapshot.opacity);
                    if(SUCCEEDED(hr))hr=live->device->CreateAnimation(&d.snapshot.opacityCurve);
                    if(SUCCEEDED(hr))hr=d.snapshot.placement->SetEffect(d.snapshot.opacity.Get());
                    // Old content is already in container-local coordinates.
                    // Its native placement/clip stays on the live container.
                    if(SUCCEEDED(hr))hr=oldBuffer->RemoveVisual(d.snapshot.content.Get());
                    if(SUCCEEDED(hr))hr=d.snapshot.placement->AddVisual(d.snapshot.content.Get(),TRUE,nullptr);
                    if(SUCCEEDED(hr))hr=d.snapshot.parent->AddVisual(d.snapshot.placement.Get(),TRUE,nullptr);
                    if(SUCCEEDED(hr))d.snapshot.attached=true;
                    if(SUCCEEDED(hr))hr=SwapAt(d,250);
                    okay=SUCCEEDED(hr);
                }
            }
        }
        // Native gadget APIs run on the owner, outside our COM lock. Dispose
        // their returned references explicitly under the common DComp lock.
        {std::lock_guard<std::mutex> lock(compositionMutex);
            p.Reset();c.Reset();dev.Reset();b.Reset();co.Reset();pl.Reset();device.Reset();
        }
    }
    // O detach entrega superficies novas ao container: repintar tudo enquanto a
    // ponte viva esta oculta, nao apenas os filhos que mudaram de posicao.
    if(okay&&d.detached&&!d.contextDead&&d.root.element&&d.root.node)invalidate(d.root.node);
    d.preparing=false;
    if(d.contextDead){FreeSlot(*slot);return nullptr;}
    d.created=GetTickCount64();
    if(okay&&!d.action){d.action=createAction(&action);okay=d.action!=nullptr;}
    if(!okay){
        if(!d.detached)for(int i=0;i<d.count;++i)if(d.items[i].member.composition)DetachComposition(d.items[i].member);
        d.canceled=true;Retire(d);
        if(!d.action){ReleaseBacking(d);Repair(d);FreeSlot(*slot);}
        return nullptr;
    }
    return slot;
}
static void Mark(Slot& slot,IUnknown* source,const Key& key) {
    if(!Owned(slot)||!slot.data)return;
    auto& d=*slot.data;
    if(d.retiring||d.canceled||GetTickCount64()>=d.swapAt||GetTickCount64()>d.created+350)return;
    for(int i=0;i<d.count;++i){auto& item=d.items[i];
        if(item.collection!=source||item.key.slot!=key.slot||item.key.generation!=key.generation||!item.member.element)continue;
        // UIItem recycling can change its binding without destroying the
        // element. Recheck the current identity before selecting the old copy.
        Key current{};
        void* collection=nullptr;
        if(ItemKey(item.member.element,current,collection)&&collection==source&&
            current.slot==key.slot&&current.generation==key.generation)
            item.selected=true;
    }
}
} // namespace Scene
static void CancelView(HWND view) {Scene::CancelView(view);}
static int Views(HWND* out,int max) {return Scene::Views(out,max);}
static bool Active() {return Scene::Active();}
static void Reclaim() {
    Scene::Reclaim();
    AcquireSRWLockExclusive(&ownerLock);
    for(Witness& w:witnesses)if(w.ownerHandle&&(WaitForSingleObject(w.ownerHandle,0)==WAIT_OBJECT_0||
        !IsWindow(w.view)||GetWindowThreadProcessId(w.view,nullptr)!=w.owner)){
        CloseHandle(w.ownerHandle);w={};
    }
    ReleaseSRWLockExclusive(&ownerLock);
}
static void ContextGone() {
    Scene::ContextGone();
    AcquireSRWLockShared(&ownerLock);
    for(Witness& w:witnesses)if(w.owner==GetCurrentThreadId())w.itemsView=nullptr;
    ReleaseSRWLockShared(&ownerLock);
}
static void Bind(HWND view) {
    if (!ready.load(std::memory_order_acquire)) return;
    CancelView(view);
    Reclaim();
    AcquireSRWLockExclusive(&ownerLock);
    Witness* slot = nullptr;
    for (Witness& w : witnesses) if (w.owner == GetCurrentThreadId() && w.view == view) { slot=&w; break; }
    if (!slot) for (Witness& w : witnesses) if (!w.ownerHandle) { slot=&w; break; }
    if (slot) {
        if (!slot->ownerHandle) slot->ownerHandle = OpenThread(SYNCHRONIZE,FALSE,GetCurrentThreadId());
        if (slot->ownerHandle) {
            slot->owner=GetCurrentThreadId();slot->view=view;slot->itemsView=nullptr;
        }
    }
    ReleaseSRWLockExclusive(&ownerLock);
}
static void Observe(void* item, HWND view) {
    if (!ready.load(std::memory_order_acquire)) return;
    AcquireSRWLockShared(&ownerLock);
    for (Witness& w : witnesses) if (w.owner == GetCurrentThreadId() && w.view == view && !w.itemsView) {
        w.itemsView = getView(item);
        break;
    }
    ReleaseSRWLockShared(&ownerLock);
}
static void ObservePaint(void* element) {
    if (!ready.load(std::memory_order_acquire) || !Enabled() || stopping.load(std::memory_order_acquire) ||
        g_unloading.load(std::memory_order_acquire)) return;
    bool needsBinding=false;
    AcquireSRWLockShared(&ownerLock);
    for(Witness& w:witnesses) if(w.owner==GetCurrentThreadId()&&!w.itemsView) needsBinding=true;
    ReleaseSRWLockShared(&ownerLock);
    if (!needsBinding) return;
    int depth=0;
    void* item=FindPaintedItem(element,&depth);
    void* nativeView=item?getView(item):nullptr;
    HWND hwnd=nativeView?getHwnd(nativeView):nullptr;
    if (!hwnd) return;
    AcquireSRWLockShared(&ownerLock);
    for(Witness& w:witnesses) if(w.owner==GetCurrentThreadId()&&!w.itemsView&&
        (hwnd==w.view||IsChild(w.view,hwnd))) w.itemsView=nativeView;
    ReleaseSRWLockShared(&ownerLock);
}
static void Destroy(void* element) {
    Scene::Destroy(element);
    AcquireSRWLockShared(&ownerLock);
    for(Witness& w:witnesses)if(w.owner==GetCurrentThreadId()&&w.itemsView==element)w.itemsView=nullptr;
    ReleaseSRWLockShared(&ownerLock);
}
// O mesmo aviso sai quando um item so e atualizado (renomear, sobrescrever, completar um
// arquivo novo). O bit 4 diz que ele continua na pasta: _UpdateItem passa 5 ou 15, e
// _MergeOperationChanges, 12. As remocoes passam 0 ou 1.
constexpr ULONG kItemStays = 4;
[[maybe_unused]] static void STAGGER_MEMBER Deleted(void* collection, const Key* key, ULONG flags) {
    if (ready.load(std::memory_order_acquire) && key && !(flags & kItemStays) && !inPaint && Enabled() &&
        !stopping.load(std::memory_order_acquire) && !g_unloading.load(std::memory_order_acquire)) {
        // The notification is informational. Never wait for an owner thread
        // or slow a file operation to manufacture an exit animation.
        BOOL animations=TRUE;
        SystemParametersInfoW(SPI_GETCLIENTAREAANIMATION,0,&animations,0);
        Microsoft::WRL::ComPtr<IUnknown> identity;
        if (animations && SUCCEEDED(static_cast<IUnknown*>(collection)->QueryInterface(unknownIid,
                reinterpret_cast<void**>(identity.GetAddressOf())))) {
            Witness local[ARRAYSIZE(witnesses)]{};
            int count=0;
            AcquireSRWLockShared(&ownerLock);
            for (Witness& w : witnesses) if (w.owner==GetCurrentThreadId() && w.itemsView) local[count++]=w;
            ReleaseSRWLockShared(&ownerLock);
            Shift::Signal(identity.Get(), true);
            for (int i=0;i<count;++i) {
                Witness& w=local[i];
                // Re-read the owner binding after each potentially reentrant
                // capture. A navigation/destruction invalidates old witnesses.
                bool valid=false;
                AcquireSRWLockShared(&ownerLock);
                for (Witness& current:witnesses) if(current.owner==w.owner && current.view==w.view &&
                    current.itemsView==w.itemsView) valid=true;
                ReleaseSRWLockShared(&ownerLock);
                bool groupBusy=false;
                for(Group& group:groups) if(ItemStagger::Owned(group)&&group.view==w.view&&!(group.moves&&!group.count)) groupBusy=true;
                if (!valid || !IsWindow(w.view) || GetWindowThreadProcessId(w.view,nullptr)!=w.owner || groupBusy) continue;
                if(auto* scene=Scene::Begin(w.view,w.itemsView,identity.Get(),key))Scene::Mark(*scene,identity.Get(),*key);
            }
            Shift::Cover();
        }
    }
    originalDeleted(collection,key,flags);
}
} // namespace Removal
// Arquivos que aparecem numa pasta ja aberta. A colecao informa a chave do item antes de
// a view criar o elemento; a primeira pintura dele o reconhece e inicia a entrada. Poucos
// arquivos chegam um a um (_OnAddViewItem); com muitos, o Shell so avisa que a pasta mudou
// (_OnUpdateDir) e entrega a releitura como uma lista de mudancas. A abertura da pasta usa
// a mesma lista sem esse aviso, e por isso nao anima.
namespace Added {
constexpr int kPendingMs = 1500, kCollectMs = 1000, kReadAgainMs = 10000, kNameBoxWaitMs = 200;
using AddedFn = void(STAGGER_MEMBER*)(void*, Removal::Key, int, int);
using UpdateDirFn = void(STAGGER_MEMBER*)(void*);
struct ChangeRecord {
    int type;
    Removal::Key key, source;
};
constexpr int kChangeAdded = 0;
struct ItemChangeArray : IUnknown {
    virtual HRESULT STDMETHODCALLTYPE GetCount(int*) = 0;
    virtual HRESULT STDMETHODCALLTYPE GetAt(int, ChangeRecord*) = 0;
};
using MergeFn = int(STAGGER_MEMBER*)(void*, ItemChangeArray*);
static AddedFn originalAdded;
static UpdateDirFn originalUpdateDir;
static MergeFn originalMerge;
struct Entry {
    void* collection; // so identidade, nunca acessado
    Removal::Key key;
    ULONGLONG expireAt;
};
static Entry entries[kMembers];
static int nextEntry;
static std::mutex mutex;
struct Reading { void* collection; ULONGLONG expireAt; };
static Reading readings[16];
static int nextReading;
static std::atomic<ULONGLONG> pendingUntil{0};
static bool Pending() { return GetTickCount64() < pendingUntil.load(std::memory_order_acquire); }
static void Add(void* collection, const Removal::Key& key) {
    ULONGLONG expireAt = GetTickCount64() + kPendingMs;
    std::lock_guard<std::mutex> lock(mutex);
    entries[nextEntry] = {collection, key, expireAt};
    nextEntry = (nextEntry + 1) % kMembers;
    pendingUntil.store(expireAt, std::memory_order_release);
}
static bool Take(void* collection, const Removal::Key& key) {
    ULONGLONG now = GetTickCount64();
    std::lock_guard<std::mutex> lock(mutex);
    for (Entry& entry : entries) {
        if (entry.collection != collection || entry.key.slot != key.slot ||
            entry.key.generation != key.generation) continue;
        bool fresh = now < entry.expireAt;
        entry = {};
        return fresh;
    }
    return false;
}
static bool Awaits(void* collection, const Removal::Key& key) {
    std::lock_guard<std::mutex> lock(mutex);
    for (const Entry& entry : entries)
        if (entry.collection == collection && entry.key.slot == key.slot && entry.key.generation == key.generation)
            return true;
    return false;
}
static void Clear() {
    std::lock_guard<std::mutex> lock(mutex);
    for (Entry& entry : entries) entry = {};
    for (Reading& reading : readings) reading = {};
    pendingUntil.store(0, std::memory_order_release);
}
static bool Available() {
    return Removal::ready.load(std::memory_order_acquire) && live.load(std::memory_order_acquire) && Enabled() &&
        !stopping.load(std::memory_order_acquire) && !g_unloading.load(std::memory_order_acquire);
}
// Identidade da colecao, ou nulo se nada deve animar agora.
static void* Collection(void* collection) {
    BOOL animations = TRUE;
    if (!collection || !Available()) return nullptr;
    SystemParametersInfoW(SPI_GETCLIENTAREAANIMATION, 0, &animations, 0);
    Microsoft::WRL::ComPtr<IUnknown> identity;
    if (!animations || FAILED(static_cast<IUnknown*>(collection)->QueryInterface(Removal::unknownIid,
            reinterpret_cast<void**>(identity.GetAddressOf())))) return nullptr;
    return identity.Get();
}
[[maybe_unused]] static void STAGGER_MEMBER Reported(void* collection, Removal::Key key, int single, int reserved) {
    if (void* identity = Collection(collection)) {
        Add(identity, key);
        Shift::Signal(identity, false);
        Shift::Cover();
    }
    originalAdded(collection, key, single, reserved);
}
[[maybe_unused]] static void STAGGER_MEMBER UpdateDir(void* collection) {
    if (void* identity = Collection(collection)) {
        std::lock_guard<std::mutex> lock(mutex);
        Reading* slot = nullptr;
        for (Reading& reading : readings) if (reading.collection == identity) slot = &reading;
        if (!slot) {
            slot = &readings[nextReading];
            nextReading = (nextReading + 1) % (int)ARRAYSIZE(readings);
        }
        *slot = {identity, GetTickCount64() + kReadAgainMs};
    }
    originalUpdateDir(collection);
}
static bool ReadingAgain(void* collection) {
    ULONGLONG now = GetTickCount64();
    std::lock_guard<std::mutex> lock(mutex);
    for (const Reading& reading : readings)
        if (reading.collection == collection && now < reading.expireAt) return true;
    return false;
}
[[maybe_unused]] static int STAGGER_MEMBER Merge(void* collection, ItemChangeArray* changes) {
    void* identity = changes ? Collection(collection) : nullptr;
    int count = 0;
    if (identity && ReadingAgain(identity) && SUCCEEDED(changes->GetCount(&count))) {
        Removal::Key added[kMembers];
        int found = 0;
        for (int i = 0; i < count && found <= kMembers; ++i) {
            ChangeRecord record{};
            if (FAILED(changes->GetAt(i, &record)) || record.type != kChangeAdded) continue;
            if (found < kMembers) added[found] = record.key;
            ++found;
        }
        // Mais do que cabe num grupo: metade animada e metade nao ficaria pior.
        if (found <= kMembers) for (int i = 0; i < found; ++i) Add(identity, added[i]);
        if (count) {
            Shift::Signal(identity, !found);
            Shift::Cover();
        }
    }
    return originalMerge(collection, changes);
}
// A caixa de renomear e uma janela Edit sobre a lista, fora da camada do item: sem isto
// ela aparece pronta antes do arquivo. Acompanha so a opacidade; o foco e o texto ficam
// nativos. Devolve o host da caixa, filho direto da lista.
static HWND NameBoxHost(HWND edit, HWND list) {
    wchar_t name[32]{};
    HWND host = GetParent(edit);
    return host && GetParent(host) == list && GetClassNameW(host, name, ARRAYSIZE(name)) &&
        !wcscmp(name, L"CtrlNotifySink") ? host : nullptr;
}
static HWND FindNameBox(HWND list) {
    for (HWND host = nullptr; (host = FindWindowExW(list, host, L"CtrlNotifySink", nullptr));)
        if (IsWindowVisible(host) && FindWindowExW(host, nullptr, L"Edit", nullptr)) return host;
    return nullptr;
}
static void HideNameBox(Group& group, HWND host) {
    LONG_PTR style = GetWindowLongPtrW(host, GWL_EXSTYLE);
    if (style & WS_EX_LAYERED) return;
    SetWindowLongPtrW(host, GWL_EXSTYLE, style | WS_EX_LAYERED);
    if (SetLayeredWindowAttributes(host, 0, 0, LWA_ALPHA)) group.nameBox = host;
    else SetWindowLongPtrW(host, GWL_EXSTYLE, style);
}
static void ShowNameBox(Group& group) {
    HWND host = group.nameBox;
    group.nameBox = nullptr;
    if (host) group.nativeNameBox = host;
    if (!host || !IsWindow(host) || GetParent(host) != group.list) return;
    SetLayeredWindowAttributes(host, 0, 255, LWA_ALPHA);
    SetWindowLongPtrW(host, GWL_EXSTYLE, GetWindowLongPtrW(host, GWL_EXSTYLE) & ~WS_EX_LAYERED);
    RedrawWindow(host, nullptr, nullptr, RDW_INVALIDATE | RDW_ERASE | RDW_ALLCHILDREN | RDW_UPDATENOW);
}
// Arquivo sob a caixa que ainda nao terminou de entrar.
static const Member* NameBoxMember(const Group& group, HWND host) {
    RECT box{};
    if (!Removal::getBounds || !GetWindowRect(host, &box)) return nullptr;
    MapWindowPoints(nullptr, group.list, reinterpret_cast<POINT*>(&box), 2);
    POINT center{(box.left + box.right) / 2, (box.top + box.bottom) / 2};
    for (int i = 0; i < group.count; ++i) {
        const Member& member = group.members[i];
        RECT bounds{};
        if (member.element && !member.nameFrame && !member.done && !member.settled &&
            SUCCEEDED(Removal::getBounds(member.element, &bounds)) && PtInRect(&bounds, center)) return &member;
    }
    return nullptr;
}
static void FrameNameBox(Group& group, double now) {
    HWND host = group.nameBox ? group.nameBox : FindNameBox(group.list);
    if (!host || host == group.nativeNameBox) return;
    HWND edit = FindWindowExW(host, nullptr, L"Edit", nullptr);
    // Quem ja comecou a digitar precisa ver o texto.
    if (!edit || SendMessageW(edit, EM_GETMODIFY, 0, 0)) { ShowNameBox(group); return; }
    if (group.nameBox && !group.count) return; // o arquivo ainda nao pintou; o grupo tem prazo
    const Member* member = NameBoxMember(group, host);
    if (!member) { ShowNameBox(group); return; }
    double progress = (now - member->start) / std::max(1, group.growMs);
    if (progress >= 1.) { ShowNameBox(group); return; }
    if (!group.nameBox) HideNameBox(group, host);
    if (group.nameBox) SetLayeredWindowAttributes(host, 0, (BYTE)(255 * std::max(0., progress)), LWA_ALPHA);
}
static Group* Arm(HWND view);
// Grupo de arquivos novos da view. false: outra animacao ocupa a view, ou o lote
// anterior ja esta sendo devolvido.
static bool FindGroup(HWND view, Group*& target) {
    target = nullptr;
    if (Removal::Scene::Find(view)) return false;
    for (Group& group : groups) {
        if (!Owned(group) || group.view != view || group.moves) continue;
        if (!group.additions || group.canceling || group.repairing || group.awaitingHandoff) return false;
        target = &group;
    }
    return true;
}
// A caixa nasce oculta e antes da primeira pintura do arquivo: o grupo comeca aqui, sem
// itens, e a devolve se nenhum arquivo entrar em kNameBoxWaitMs.
static void OnCreatedWindow(HWND hwnd, PCWSTR className) {
    if (_wcsicmp(className, L"Edit")) return;
    if (!Available() || (!Pending() && !busy.load(std::memory_order_acquire))) return;
    HWND list = GetAncestor(GetParent(hwnd), GA_PARENT), view = nullptr;
    HWND host = list ? NameBoxHost(hwnd, list) : nullptr;
    if (!host) return;
    AcquireSRWLockShared(&ownerLock);
    for (const Removal::Witness& w : Removal::witnesses)
        if (w.view && w.owner == GetCurrentThreadId() && (w.view == list || IsChild(w.view, list))) view = w.view;
    ReleaseSRWLockShared(&ownerLock);
    Group* group = nullptr;
    if (!view || !FindGroup(view, group)) return;
    if (!group) {
        if (!Pending() || !(group = Arm(view))) return;
        group->acceptUntil += kNameBoxWaitMs;
    }
    if (!group->nameBox && group->list == list) HideNameBox(*group, host);
}
// A moldura e o fundo da caixa sao um elemento da lista (UIRenameTextElement), irmao dos
// itens e pouco maior que a janela. false: fica retida ate a camada dela existir.
static bool OnFramePaint(Group& group, void* element) {
    for (int i = 0; i < group.count; ++i)
        if (group.members[i].nameFrame && group.members[i].element == element)
            return group.members[i].modified || group.members[i].done;
    if (!group.nameBox || !group.count || group.count >= kMembers) return true;
    RECT frame{}, box{};
    if (!Removal::getBounds || FAILED(Removal::getBounds(element, &frame)) || !GetWindowRect(group.nameBox, &box)) return true;
    MapWindowPoints(nullptr, group.list, reinterpret_cast<POINT*>(&box), 2);
    int border = MulDiv(4, GetDpiForWindow(group.list), USER_DEFAULT_SCREEN_DPI);
    auto around = [border](LONG outer) { return outer >= 0 && outer <= border; };
    void* parent = getParent(element);
    if (IsRectEmpty(&box) || !around(box.left - frame.left) || !around(box.top - frame.top) ||
        !around(frame.right - box.right) || !around(frame.bottom - box.bottom) ||
        !parent || !IsLineScrollerElement(parent)) return true;
    const Member* item = NameBoxMember(group, group.nameBox);
    HANDLE node = getNode(element);
    ULONGLONG now = (ULONGLONG)group.timeline.Now();
    // Item ja aparecendo: a caixa chegou depois e fica nativa.
    if (!item || (item->start && item->start <= now + 16) ||
        !node || !NativeIdentity(node) || getAlpha(element) != 255) { ShowNameBox(group); return true; }
    ULONGLONG start = item->start;
    Member& member = group.members[group.count++];
    member = {};
    member.element = element;
    member.node = node;
    member.start = start;
    member.nameFrame = true;
    member.repaintPending = true;
    return false;
}
// Dentro da pintura: so registra e segura o item. A camada nasce no quadro seguinte.
static bool OnPaint(void* element) {
    if (!nativeItemVtable || !Available()) return true;
    bool pending = Pending(), animating = false;
    if (busy.load(std::memory_order_acquire))
        for (Group& group : groups) animating = animating || (Owned(group) && group.additions);
    if (!pending && !animating) return true;
    if (animating)
        for (Group& group : groups)
            if (Owned(group) && group.additions && !group.canceling && !group.repairing && !OnFramePaint(group, element)) return false;
    void* item = nullptr;
    for (int depth = 0; element && depth < 8 && !item; ++depth, element = getParent(element)) {
        void* vtable = nullptr;
        memcpy(&vtable, element, sizeof(vtable));
        if (vtable == nativeItemVtable) item = element;
    }
    if (!item) return true;
    if (animating)
        for (Group& group : groups) if (Owned(group) && group.additions && !group.canceling && !group.repairing)
            for (int i = 0; i < group.count; ++i)
                if (group.members[i].element == item) return group.members[i].modified || group.members[i].done;
    Removal::Key key{};
    void* collection = nullptr;
    if (!pending || !Removal::ItemKey(item, key, collection) || !Take(collection, key)) return true;
    void* nativeView = Removal::getView(item);
    HWND view = nullptr;
    AcquireSRWLockShared(&ownerLock);
    for (const Removal::Witness& w : Removal::witnesses)
        if (nativeView && w.owner == GetCurrentThreadId() && w.itemsView == nativeView) view = w.view;
    ReleaseSRWLockShared(&ownerLock);
    HANDLE node = getNode(item);
    if (!view || !node || !NativeIdentity(node) || getAlpha(item) != 255) return true;
    Group* target = nullptr;
    if (!FindGroup(view, target)) return true;
    if (!target) target = Arm(view);
    if (!target || target->count >= kMembers) return true;
    ULONGLONG now = (ULONGLONG)target->timeline.Now();
    if (now > target->waitUntil) return true;
    target->acceptUntil = now;
    Member& member = target->members[target->count++];
    member = {};
    member.element = item;
    member.node = node;
    member.repaintPending = true;
    return false;
}
} // namespace Added
// Itens empurrados por um arquivo novo ou que fecham o espaco de um excluido. O aviso da
// colecao chega antes do layout: ali as posicoes sao anotadas pela chave do item, pois o
// Explorer reaproveita elementos. Quando o layout muda, cada item vira uma camada parada
// na posicao antiga e desliza ate a nova. Ate as camadas estarem prontas, a cortina (ou a
// cena de exclusao) segura a imagem anterior.
static Group* ReserveGroup(HWND view, const AnimationTimeline* timeline);
static bool StartGroup(Group& group, ULONGLONG now, ULONGLONG end, DWORD pause);
namespace Shift {
constexpr int kItems = 512, kHeaders = 48;
constexpr int kLayoutWaitMs = 400, kQuietMs = 160, kExitWaitMs = 250, kPaintWaitMs = 200, kHoldMs = 600, kLifetimeMs = 7500;
enum Phase { Waiting, Prepared, Running };
struct Place {
    void* element;
    void* section; // grupo que contem o item ou o cabecalho
    Removal::Key key;
    void* collection;
    RECT rect;
    POINT shift; // deslocamento visual quando a foto foi tirada no meio de um deslize
};
struct Layout {
    int items, headers;
    void *grid, *section; // ultimo par lido por CollectItem
    bool full;
    RECT viewport;
    Place places[kItems], heads[kHeaders];
};
struct Snapshot {
    std::atomic<Group*> group{nullptr};
    void* itemsView;
    Phase phase;
    bool removal;
    ULONGLONG takenAt, changedAt, preparedAt, paintedAt;
    Layout before;
};
static Snapshot snapshots[4]; // so o dono do grupo acessa o conteudo
static Snapshot* Find(const Group& group) {
    for (Snapshot& snapshot : snapshots) if (snapshot.group.load(std::memory_order_acquire) == &group) return &snapshot;
    return nullptr;
}
static void Forget(Group& group) {
    if (Snapshot* snapshot = Find(group)) snapshot->group.store(nullptr, std::memory_order_release);
}
static bool Holding(HWND view) {
    for (const Group& group : groups)
        if (Owned(group) && group.moves && group.view == view && !group.canceling && !group.repairing &&
            !group.awaitingHandoff) return true;
    return false;
}
using GadgetFn = HANDLE(WINAPI*)(HANDLE, UINT);
using NodeElementFn = void*(WINAPI*)(HANDLE);
static GadgetFn getGadget;
static NodeElementFn nodeElement;
constexpr UINT kNext = 1, kTopChild = 3; // GG_NEXT e GG_TOPCHILD
template <typename F> static void EachChild(void* element, F&& visit) {
    HANDLE node = getNode(element);
    int guard = 0;
    for (HANDLE child = node ? getGadget(node, kTopChild) : nullptr; child && guard < 4096; child = getGadget(child, kNext), ++guard) {
        void* item = nodeElement(child);
        if (item && getParent(item) == element) visit(item);
    }
}
static bool IsHeader(void* element) {
    void* vtable = nullptr;
    memcpy(&vtable, element, sizeof(vtable));
    return nativeHeaderVtable && vtable == nativeHeaderVtable;
}
// Grupo da pasta: o ancestral que tem o cabecalho como filho direto.
static void* SectionOf(void* grid) {
    if (!nativeHeaderVtable || !getGadget || !nodeElement) return nullptr;
    for (int depth = 0; grid && depth < 8 && !IsLineScrollerElement(grid); ++depth, grid = getParent(grid)) {
        bool found = false;
        if (depth) EachChild(grid, [&found](void* child) { found = found || IsHeader(child); });
        if (found) return grid;
    }
    return nullptr;
}
static HRESULT CollectItem(void* element, void* context) {
    auto& layout = *static_cast<Layout*>(context);
    if (!element) return S_OK;
    if (layout.items >= kItems) { layout.full = true; return S_OK; }
    Place& place = layout.places[layout.items];
    place = {};
    if (FAILED(Removal::getBounds(element, &place.rect)) || IsRectEmpty(&place.rect) ||
        !Removal::ItemKey(element, place.key, place.collection)) return S_OK;
    place.element = element;
    void* grid = getParent(element);
    if (!layout.items || layout.grid != grid) {
        layout.grid = grid;
        layout.section = SectionOf(grid);
    }
    place.section = layout.section;
    ++layout.items;
    return S_OK;
}
static bool Read(void* itemsView, Layout& layout) {
    layout.items = layout.headers = 0;
    layout.full = false;
    layout.viewport = {};
    if (FAILED(Removal::enumItems(itemsView, CollectItem, &layout)) || !layout.items || layout.full) return false;
    void* scroller = layout.places[0].element;
    for (int depth = 0; scroller && depth < 16 && !IsLineScrollerElement(scroller); ++depth) scroller = getParent(scroller);
    if (!scroller || FAILED(Removal::getBounds(scroller, &layout.viewport)) || IsRectEmpty(&layout.viewport)) return false;
    if (!layout.places[0].section) return true;
    // Cabecalhos, inclusive de grupos fechados: lista de grupos > grupo > cabecalho.
    if (void* list = getParent(layout.places[0].section)) EachChild(list, [&layout](void* section) {
        EachChild(section, [&layout, section](void* element) {
            if (!IsHeader(element) || layout.headers >= kHeaders) return;
            Place& place = layout.heads[layout.headers];
            place = {};
            if (FAILED(Removal::getBounds(element, &place.rect)) || IsRectEmpty(&place.rect)) return;
            place.element = element;
            place.section = section;
            ++layout.headers;
        });
    });
    return true;
}
static bool Visible(const RECT& rect, POINT shift, const RECT& viewport) {
    RECT moved = rect, overlap;
    OffsetRect(&moved, shift.x, shift.y);
    return IntersectRect(&overlap, &rect, &viewport) || IntersectRect(&overlap, &moved, &viewport);
}
static const Place* Same(const Layout& before, const Place& place) {
    for (int i = 0; i < before.items; ++i) {
        const Place& old = before.places[i];
        if (old.key.slot == place.key.slot && old.key.generation == place.key.generation &&
            old.collection == place.collection) return &old;
    }
    return nullptr;
}
// O elemento do cabecalho tambem e reaproveitado: vale se o grupo ainda tem um item dele.
static const Place* SameHeader(const Layout& before, const Layout& after, const Place& head) {
    const Place* old = nullptr;
    for (int i = 0; i < before.headers; ++i)
        if (before.heads[i].element == head.element && before.heads[i].section == head.section) old = &before.heads[i];
    if (!old) return nullptr;
    bool hasItems = false;
    for (int i = 0; i < after.items; ++i) {
        if (after.places[i].section != head.section) continue;
        hasItems = true;
        const Place* item = Same(before, after.places[i]);
        if (item && item->section == head.section) return old;
    }
    return hasItems ? nullptr : old;
}
static POINT Delta(const Place& old, const Place& now) {
    return {old.rect.left + old.shift.x - now.rect.left, old.rect.top + old.shift.y - now.rect.top};
}
struct Step { bool animate; POINT shift; };
// Como os itens de um grupo se distribuem: em linhas (icones) ou em colunas (Lista).
struct Flow {
    bool rows = false, columns = false;
    LONG span = 0;  // comprimento de uma linha ou coluna cheia
    LONG pitch = 0; // distancia ate a proxima
};
static Flow FlowOf(const Layout& before, const Layout& after, const void* section) {
    Flow flow;
    for (const Layout* layout : {&after, &before}) {
        RECT area{};
        LONG cellX = 0, cellY = 0, nextX = 0, nextY = 0;
        const Place* last = nullptr;
        for (int i = 0; i < layout->items; ++i) {
            const Place& place = layout->places[i];
            if (place.section != section) continue;
            if (last) {
                LONG dx = place.rect.left - last->rect.left, dy = place.rect.top - last->rect.top;
                if (!dy && dx > 0) cellX = dx;
                else if (!dx && dy > 0) cellY = dy;
                else if (dy > 0) nextY = dy;
                else if (dx > 0) nextX = dx;
                area = {std::min(area.left, place.rect.left), std::min(area.top, place.rect.top),
                    std::max(area.right, place.rect.left), std::max(area.bottom, place.rect.top)};
            } else {
                area = {place.rect.left, place.rect.top, place.rect.left, place.rect.top};
            }
            last = &place;
        }
        if (cellX && !flow.columns) {
            flow.rows = true;
            flow.span = std::max(flow.span, area.right - area.left + cellX);
            if (!flow.pitch) flow.pitch = nextY;
        } else if (cellY && nextX && !flow.rows) {
            flow.columns = true;
            flow.span = std::max(flow.span, area.bottom - area.top + cellY);
            if (!flow.pitch) flow.pitch = nextX;
        }
    }
    return flow;
}
// Quantas linhas ou colunas o item mudou.
static LONG Turns(LONG distance, LONG pitch) {
    if (!distance) return 0;
    LONG turns = pitch ? std::lround(double(distance) / pitch) : 0;
    return turns ? turns : distance > 0 ? 1 : -1;
}
// Distancia de cada item ate a posicao antiga. Quem troca de linha entra pela borda da
// linha nova, como ROWIN do tema, em vez de cruzar a pasta; numa lista em colunas, pela
// borda de cima ou de baixo.
static void Plan(const Layout& before, const Layout& after, bool removal, Step* items, Step* heads) {
    auto headShift = [&](const void* section) -> LONG {
        for (int i = 0; i < after.headers; ++i) if (after.heads[i].section == section)
            if (const Place* old = SameHeader(before, after, after.heads[i])) return Delta(*old, after.heads[i]).y;
        return 0;
    };
    const void* current = nullptr;
    Flow flow;
    LONG lift = 0;
    POINT previous{};
    bool started = false;
    for (int i = 0; i < after.items; ++i) {
        const Place& place = after.places[i];
        if (!started || place.section != current) {
            current = place.section;
            started = true;
            lift = headShift(current);
            flow = FlowOf(before, after, current);
            previous = {0, lift};
        }
        const Place* old = Same(before, place);
        POINT shift = previous;
        if (old) {
            shift = Delta(*old, place);
            LONG w = place.rect.right - place.rect.left, h = place.rect.bottom - place.rect.top;
            bool across = std::abs(shift.x) > w / 2, down = std::abs(shift.y - lift) > h / 2;
            if (!old->shift.x && !old->shift.y) {
                if (flow.rows && down)
                    shift = {std::clamp(shift.x + Turns(shift.y - lift, flow.pitch) * flow.span, -flow.span, flow.span), lift};
                else if (flow.columns && across)
                    shift = {0, lift + std::clamp(shift.y - lift + Turns(shift.x, flow.pitch) * flow.span, -flow.span, flow.span)};
            }
            previous = shift;
        } else if (Added::Awaits(place.collection, place.key)) {
            shift = {};
        } else if (removal && !shift.x && shift.y == lift && i && after.places[i - 1].section == current) {
            // Veio de fora da area visivel e ninguem antes dele se moveu: chega um passo depois.
            const RECT& last = after.places[i - 1].rect;
            if (last.top == place.rect.top) shift.x = place.rect.left - last.left;
            else shift.y += place.rect.bottom - place.rect.top;
        }
        items[i] = {shift.x || shift.y, shift};
    }
    for (int i = 0; i < after.headers; ++i) {
        const Place* old = SameHeader(before, after, after.heads[i]);
        POINT shift = old ? Delta(*old, after.heads[i]) : POINT{};
        heads[i] = {shift.x || shift.y, shift};
    }
}
static POINT ShiftNow(const Group& group, const Member& member) {
    const CompositionState* state = member.composition;
    if (!state || member.done) return {};
    if (!state->curveStart) return member.shift;
    double t = std::clamp((group.timeline.Now() - double(state->curveStart)) / std::max(1, group.growMs), 0., 1.);
    double left = 1. - WinUIEntranceEase(t);
    return {std::lround(member.shift.x * left), std::lround(member.shift.y * left)};
}
static void DropCover(Group& group) {
    if (!group.curtain) return;
    group.curtain = false;
    DropCurtain(group.view);
}
static void Abandon(Group& group) {
    DropCover(group);
    // Soltar a cena segurada sem cortar a saida do item excluido.
    if (Removal::Scene::Slot* scene = Removal::Scene::Find(group.view)) {
        ULONGLONG now = GetTickCount64(), end = scene->data->exitAt ? scene->data->exitAt : scene->data->created + kExitWaitMs;
        Removal::Scene::Hold(*scene->data, end > now ? int(end - now) : 1, true);
    }
    Cancel(group);
}
static void Signal(HWND view, void* itemsView, void* collection, bool removal) {
    if (!IsWindowVisible(view)) return;
    Group* group = nullptr;
    for (Group& other : groups) {
        if (!Owned(other) || other.view != view) continue;
        // Outra animacao ocupa a view, ou as camadas ja estao sendo devolvidas.
        if ((!other.moves && !other.additions) || other.canceling || other.repairing || other.awaitingHandoff) return;
        if (other.moves) group = &other;
    }
    Removal::Scene::Slot* scene = Removal::Scene::Find(view);
    if (scene && scene->data->retiring) return;
    Snapshot* snapshot = group ? Find(*group) : nullptr;
    if (group && !snapshot) return;
    if (snapshot && snapshot->phase == Waiting) {
        // Sem renovar o prazo: avisos seguidos de arquivos fora da tela prenderiam a cortina.
        snapshot->removal = snapshot->removal && removal;
        return;
    }
    if (!group) {
        if (!(group = ReserveGroup(view, nullptr))) return;
        for (Snapshot& free : snapshots) {
            Group* expected = nullptr;
            if (free.group.compare_exchange_strong(expected, group)) { snapshot = &free; break; }
        }
        if (!snapshot) { Release(*group); return; }
    }
    Layout& before = snapshot->before;
    bool ours = Read(itemsView, before);
    if (ours) {
        ours = false;
        for (int i = 0; i < before.items && !ours; ++i) ours = before.places[i].collection == collection;
    }
    if (!ours) {
        if (group->state.load(std::memory_order_acquire) == Reserved) Release(*group);
        return;
    }
    auto visual = [group](Place& place) {
        for (int i = 0; i < group->count; ++i)
            if (group->members[i].element == place.element) place.shift = ShiftNow(*group, group->members[i]);
    };
    for (int i = 0; i < before.items; ++i) visual(before.places[i]);
    for (int i = 0; i < before.headers; ++i) visual(before.heads[i]);
    snapshot->itemsView = itemsView;
    snapshot->phase = Waiting;
    snapshot->removal = removal;
    snapshot->takenAt = GetTickCount64();
    snapshot->changedAt = 0;
    if (group->state.load(std::memory_order_acquire) == Busy) return;
    group->moves = group->frameDriven = group->useComposition = true;
    ULONGLONG now = (ULONGLONG)group->timeline.Now();
    StartGroup(*group, now, now + kLifetimeMs, 8u);
}
static void Signal(void* collection, bool removal) {
    if (inPaint || !Added::Available()) return;
    Removal::Witness local[ARRAYSIZE(Removal::witnesses)]{};
    int count = 0;
    AcquireSRWLockShared(&ownerLock);
    for (const Removal::Witness& w : Removal::witnesses)
        if (w.owner == GetCurrentThreadId() && w.itemsView) local[count++] = w;
    ReleaseSRWLockShared(&ownerLock);
    for (int i = 0; i < count; ++i) Signal(local[i].view, local[i].itemsView, collection, removal);
}
// Depois do aviso e antes do layout. A cena de exclusao recem-criada ja cobre a lista.
static void Cover() {
    for (Group& group : groups) {
        if (!Owned(group) || !group.moves || group.canceling || group.repairing || group.curtain) continue;
        Snapshot* snapshot = Find(group);
        if (!snapshot || snapshot->phase != Waiting) continue;
        Removal::Scene::Slot* scene = Removal::Scene::Find(group.view);
        if (scene && !scene->data->retiring && !scene->data->canceled && GetTickCount64() + kQuietMs < scene->data->swapAt) continue;
        ULONGLONG readyAt = 0;
        group.curtain = RaiseCurtain(group.view, readyAt, group.curtainGeneration);
        // Sem cobertura o pulo apareceria antes do deslize: ficar nativo.
        if (!group.curtain && !group.count) Cancel(group);
    }
}
static bool Attach(Group& group, const Place& place, POINT shift, const RECT& viewport) {
    // Recorte no espaco do item: a camada nao respeita a area da lista sozinha.
    D2D_RECT_F clip{float(viewport.left - place.rect.left), float(viewport.top - place.rect.top),
        float(viewport.right - place.rect.left), float(viewport.bottom - place.rect.top)};
    for (int i = 0; i < group.count; ++i) {
        Member& member = group.members[i];
        if (member.element != place.element || member.done || !member.composition) continue;
        CompositionState* state = member.composition;
        member.shift = shift;
        state->curveStart = 0;
        std::lock_guard<std::mutex> lock(compositionMutex);
        HRESULT hr = state->bridge->SetOffsetX(float(shift.x));
        if (SUCCEEDED(hr)) hr = state->bridge->SetOffsetY(float(shift.y));
        if (SUCCEEDED(hr) && state->clip) hr = state->clip->SetClip(clip);
        if (SUCCEEDED(hr)) hr = state->device->Commit();
        return SUCCEEDED(hr);
    }
    if ((!shift.x && !shift.y) || !Visible(place.rect, shift, viewport)) return true;
    for (const Group& other : groups)
        if (&other != &group && Owned(other) && other.view == group.view)
            for (int i = 0; i < other.count; ++i) if (other.members[i].element == place.element) return true;
    HANDLE node = getNode(place.element);
    if (!node || !NativeIdentity(node) || getAlpha(place.element) != 255) return true;
    if (group.count >= kMembers) return false;
    Member& member = group.members[group.count++];
    member = {};
    member.element = place.element;
    member.node = node;
    member.shift = shift;
    member.compositionTried = true;
    if (!PrepareComposition(member, 1.f, 1.f, &shift, &clip)) { member.done = true; return true; }
    member.modified = true;
    if (member.node) invalidate(member.node);
    if (member.element) if (void* parent = getParent(member.element))
        if (HANDLE parentNode = getNode(parent)) invalidate(parentNode);
    return true;
}
static bool Begin(Group& group, Snapshot& snapshot, double now) {
    CompositionState* last = nullptr;
    HRESULT hr = S_OK;
    ULONGLONG start = (ULONGLONG)std::ceil(now) + 16;
    // O item excluido termina de sumir antes de o espaco fechar.
    if (Removal::Scene::Slot* scene = Removal::Scene::Find(group.view)) {
        start = std::max(start, scene->data->exitAt);
        Removal::Scene::Hold(*scene->data, int(start - (ULONGLONG)now), true);
    }
    const ThemeMotions& motions = CurrentThemeMotions();
    AcquireSRWLockShared(&g_sLock);
    int totalMs = g_s.duration;
    ReleaseSRWLockShared(&g_sLock);
    group.growMs = ThemeTime(snapshot.removal ? motions.closed.durationMs : motions.pushed.durationMs, totalMs);
    std::lock_guard<std::mutex> lock(compositionMutex);
    double delay = std::max(0., (double(start) - group.timeline.Now()) / 1000.);
    for (int i = 0; i < group.count && SUCCEEDED(hr); ++i) {
        Member& member = group.members[i];
        CompositionState* state = member.composition;
        if (!member.element || member.done || !state) continue;
        if (!state->pageX) hr = state->device->CreateAnimation(&state->pageX);
        if (SUCCEEDED(hr) && !state->pageY) hr = state->device->CreateAnimation(&state->pageY);
        if (SUCCEEDED(hr)) hr = BuildPageCurve(state->pageX.Get(), delay, group.growMs, float(member.shift.x));
        if (SUCCEEDED(hr)) hr = BuildPageCurve(state->pageY.Get(), delay, group.growMs, float(member.shift.y));
        if (SUCCEEDED(hr)) hr = state->bridge->SetOffsetX(state->pageX.Get());
        if (SUCCEEDED(hr)) hr = state->bridge->SetOffsetY(state->pageY.Get());
        member.start = state->curveStart = start;
        state->finishAt = start + group.growMs + 32;
        last = state;
    }
    if (last && SUCCEEDED(hr)) hr = last->device->Commit();
    if (FAILED(hr)) Wh_Log(L"[SHIFT] curva falhou: %08X", (unsigned)hr);
    return last && SUCCEEDED(hr);
}
// A lista pode ter sido trocada enquanto o layout nao vinha.
static bool Alive(HWND view, void* itemsView) {
    bool alive = false;
    AcquireSRWLockShared(&ownerLock);
    for (const Removal::Witness& w : Removal::witnesses)
        alive = alive || (w.owner == GetCurrentThreadId() && w.view == view && w.itemsView == itemsView);
    ReleaseSRWLockShared(&ownerLock);
    return alive;
}
// Nada se moveu: voltar ao deslize em curso ou devolver o grupo vazio.
static void Dismiss(Group& group, Snapshot& snapshot) {
    DropCover(group);
    if (group.count) snapshot.phase = Running;
    else Cancel(group);
}
static void Frame(Group& group) {
    Snapshot* snapshot = Find(group);
    ULONGLONG tick = GetTickCount64();
    double now = group.timeline.Now();
    if (!snapshot || now + 64 >= group.deadlineAt) { Abandon(group); return; }
    if (snapshot->phase == Waiting) {
        // Grande demais para a pilha: um dono por vez; os outros tentam no proximo quadro.
        static Layout after;
        static Step items[kItems], heads[kHeaders];
        static std::atomic<bool> taken{false};
        if (taken.exchange(true, std::memory_order_acquire)) return;
        struct Return { ~Return() { taken.store(false, std::memory_order_release); } } giveBack;
        if (!Alive(group.view, snapshot->itemsView)) { Abandon(group); return; }
        bool readable = Read(snapshot->itemsView, after);
        const Layout& before = snapshot->before;
        bool moved = false, changed = !readable || after.items != before.items;
        for (int i = 0; readable && i < after.items && !moved; ++i) {
            const Place* old = Same(before, after.places[i]);
            changed = changed || !old;
            if (!old) moved = snapshot->removal && Visible(after.places[i].rect, {}, after.viewport);
            else moved = (old->rect.left != after.places[i].rect.left || old->rect.top != after.places[i].rect.top);
        }
        for (int i = 0; readable && i < after.headers && !moved; ++i) {
            const Place* old = SameHeader(before, after, after.heads[i]);
            moved = old && old->rect.top != after.heads[i].rect.top;
        }
        if (!moved) {
            if (changed && !snapshot->changedAt) snapshot->changedAt = tick;
            if (tick >= snapshot->takenAt + kLayoutWaitMs ||
                (snapshot->changedAt && tick >= snapshot->changedAt + kQuietMs)) Dismiss(group, *snapshot);
            return;
        }
        // A cena segue mostrando a lista antiga ate Begin marcar a troca junto do deslize.
        if (Removal::Scene::Slot* scene = Removal::Scene::Find(group.view)) Removal::Scene::Hold(*scene->data, kHoldMs);
        Plan(before, after, snapshot->removal, items, heads);
        unsigned serial = group.serial;
        bool fits = true;
        for (int i = 0; i < after.headers && fits; ++i)
            fits = Attach(group, after.heads[i], heads[i].shift, after.viewport) && Owned(group) && group.serial == serial;
        for (int i = 0; i < after.items && fits; ++i)
            fits = Attach(group, after.places[i], items[i].shift, after.viewport) && Owned(group) && group.serial == serial;
        if (!Owned(group) || group.serial != serial) return;
        bool any = false;
        for (int i = 0; i < group.count; ++i) any = any || (group.members[i].element && !group.members[i].done);
        if (!fits || !any) { Abandon(group); return; }
        snapshot->phase = Prepared;
        snapshot->preparedAt = tick;
        snapshot->paintedAt = 0;
        return;
    }
    if (snapshot->phase == Prepared) {
        bool painted = true;
        for (int i = 0; i < group.count; ++i) {
            const Member& member = group.members[i];
            painted = painted && (!member.element || member.done || member.painted);
        }
        if (!painted && tick < snapshot->preparedAt + kPaintWaitMs) return;
        if (!snapshot->paintedAt) { snapshot->paintedAt = tick; return; }
        if (tick < snapshot->paintedAt + 16) return;
        // A cena so sabe quando o item excluido some ao iniciar a saida dele.
        if (Removal::Scene::Slot* scene = Removal::Scene::Find(group.view))
            if (!scene->data->retiring && (scene->data->exitAt ? tick + 32 < scene->data->exitAt
                                                               : tick < scene->data->created + kExitWaitMs)) return;
        if (!Begin(group, *snapshot, now)) { Abandon(group); return; }
        DropCover(group);
        snapshot->phase = Running;
        return;
    }
    bool finished = true;
    for (int i = 0; i < group.count; ++i) {
        Member& member = group.members[i];
        if (!member.element || member.done || !member.composition) continue;
        if (now < member.composition->finishAt) finished = false;
        else member.settled = true;
    }
    if (finished && HandoffDue(group)) Cancel(group);
}
} // namespace Shift
namespace Removal {
// Os simbolos do explorerframe ja vem de ResolveExplorerFrame.
static bool Stage() {
    getBounds=reinterpret_cast<BoundsFn>(Export(duiModule,
        "?GetRootRelativeBounds@Element@DirectUI@@QEAAJPEAUtagRECT@@@Z",
        "?GetRootRelativeBounds@Element@DirectUI@@QAEJPAUtagRECT@@@Z"));
    Shift::getGadget=reinterpret_cast<Shift::GadgetFn>(GetProcAddress(duserModule,"GetGadget"));
    Shift::nodeElement=reinterpret_cast<Shift::NodeElementFn>(GetProcAddress(duiModule,"ElementFromGadget"));
    detachVisuals=reinterpret_cast<DetachFn>(GetProcAddress(duserModule,"DetachGadgetVisuals"));
    releaseDetached=reinterpret_cast<ReleaseDetachedFn>(GetProcAddress(duserModule,"ReleaseDetachedObjects"));
#ifdef _WIN64
    if (!storageModule && !GetModuleHandleExW(0,L"windows.storage.dll",&storageModule)) {
        Wh_Log(L"[DELETE] windows.storage.dll indisponivel: %08X; mantendo remocao nativa", GetLastError());
        return false;
    }
    bool views=getItem && enumItems && getView;
    if (!views || !getBounds || !detachVisuals || !releaseDetached || !nativeItemVtable) {
        Wh_Log(L"[DELETE] dependencias indisponiveis: views=%d item=%d enum=%d view=%d bounds=%d detach=%d release=%d type=%d; mantendo remocao nativa",
            views, getItem != nullptr, enumItems != nullptr, getView != nullptr, getBounds != nullptr,
            detachVisuals != nullptr, releaseDetached != nullptr, nativeItemVtable != nullptr);
        return false;
    }
    // windows.storage.dll
    WindhawkUtils::SYMBOL_HOOK hooks[]={
        {{L"private: void __cdecl CDefCollection::_OnDeleteViewItem(struct tagITEMKEY const *,unsigned long)"},&originalDeleted,Deleted,true},
        {{L"private: void __cdecl CDefCollection::_OnAddViewItem(struct tagITEMKEY,int,int)"},&Added::originalAdded,Added::Reported,true},
        {{L"private: void __cdecl CDefCollection::_OnUpdateDir(void)"},&Added::originalUpdateDir,Added::UpdateDir,true},
        {{L"private: enum MERGE_RESULT_FLAGS __cdecl CDefCollection::_MergeOperationChanges(struct IItemChangeArray *)"},&Added::originalMerge,Added::Merge,true},
    };
    bool hooked=WindhawkUtils::HookSymbols(storageModule,hooks,ARRAYSIZE(hooks)) && originalDeleted;
    if (!hooked)
        Wh_Log(L"[DELETE] CDefCollection::_OnDeleteViewItem indisponivel ou hook recusado; mantendo remocao nativa");
    if (!Added::originalAdded || !Added::originalUpdateDir || !Added::originalMerge)
        Wh_Log(L"[ADD] simbolos indisponiveis: item=%d pasta=%d lista=%d; esses arquivos novos aparecem sem animacao",
            Added::originalAdded != nullptr, Added::originalUpdateDir != nullptr, Added::originalMerge != nullptr);
    return hooked && NativeDeletionAvailable();
#else
    return false;
#endif
}
static void Enable(bool value) {ready.store(value && NativeDeletionAvailable(),std::memory_order_release);}
static void Uninit() {
    ready.store(false,std::memory_order_release);
    Added::Clear();
    AcquireSRWLockExclusive(&ownerLock);
    for (Witness& w : witnesses) {if(w.ownerHandle)CloseHandle(w.ownerHandle);w={};}
    ReleaseSRWLockExclusive(&ownerLock);
    if (storageModule) {FreeLibrary(storageModule);storageModule=nullptr;}
}
} // namespace Removal
namespace Follow {
constexpr int kTracked = 48, kEntries = 8;
// Itens pintados enquanto ha animacao: referencias da pagina sem escalonamento.
struct Tracked { void* element; DWORD owner; };
struct Entry {
    HWND view; DWORD owner; uint64_t generation; Setup setup;
    int dx, dy; bool lost; ULONGLONG expireAt; double checkedAt;
};
static Tracked tracked[kTracked];
static int nextTracked;
static Entry entries[kEntries];
static std::mutex mutex;
static std::atomic<bool> anyTracked{false};
static std::atomic<int> liveEntries{0};
static double Now() {
    LARGE_INTEGER counter, frequency;
    QueryPerformanceCounter(&counter);
    QueryPerformanceFrequency(&frequency);
    return counter.QuadPart * 1000.0 / frequency.QuadPart;
}
// O Explorer reaproveita elementos: um elemento que perde ou troca o item
// nao mede mais o mesmo conteudo.
static void* Identity(void* element) {
    void* vtable = nullptr;
    if (element) memcpy(&vtable, element, sizeof(vtable));
    if (!element || !Removal::getItem || !nativeItemVtable || vtable != nativeItemVtable) return nullptr;
    IUnknown* item = nullptr;
    if (FAILED(Removal::getItem(element, &item)) || !item) return nullptr;
    void* raw = item;
    item->Release();
    return raw;
}
static bool Bounds(void* element, RECT& rect) {
    rect = {};
    return rootBounds && element && SUCCEEDED(rootBounds(element, &rect));
}
static void ClearEntry(Entry& entry) {
    if (entry.view) liveEntries.fetch_sub(1, std::memory_order_acq_rel);
    entry = {};
}
// Roda em cada pintura durante a animacao: so leitura do vptr, sem Value.
static void TrackPaint(void* element) {
    if (!nativeItemVtable) return;
    void* item = nullptr;
    for (int depth = 0; element && depth < 8 && !item; ++depth, element = getParent(element)) {
        void* vtable = nullptr;
        memcpy(&vtable, element, sizeof(vtable));
        if (vtable == nativeItemVtable) item = element;
    }
    if (!item) return;
    DWORD self = GetCurrentThreadId();
    std::lock_guard<std::mutex> lock(mutex);
    for (const Tracked& t : tracked) if (t.element == item) return;
    tracked[nextTracked] = {item, self};
    nextTracked = (nextTracked + 1) % kTracked;
    anyTracked.store(true, std::memory_order_release);
}
static void Forget(void* element) {
    if (!anyTracked.load(std::memory_order_acquire) && !liveEntries.load(std::memory_order_acquire)) return;
    std::lock_guard<std::mutex> lock(mutex);
    for (Tracked& t : tracked) if (t.element == element) t = {};
    for (Entry& entry : entries)
        for (int i = 0; i < entry.setup.count; ++i)
            if (entry.setup.refs[i].element == element) entry.setup.refs[i].element = nullptr;
}
static void ForgetThread() {
    DWORD self = GetCurrentThreadId();
    std::lock_guard<std::mutex> lock(mutex);
    for (Tracked& t : tracked) if (t.owner == self) t = {};
    for (Entry& entry : entries) if (entry.view && entry.owner == self) ClearEntry(entry);
}
static void ClearTracked() {
    std::lock_guard<std::mutex> lock(mutex);
    for (Tracked& t : tracked) t = {};
    anyTracked.store(false, std::memory_order_release);
}
static bool Any() {
    if (anyTracked.load(std::memory_order_acquire)) return true;
    if (!liveEntries.load(std::memory_order_acquire)) return false;
    ULONGLONG now = GetTickCount64();
    std::lock_guard<std::mutex> lock(mutex);
    for (Entry& entry : entries) if (entry.view && now >= entry.expireAt) ClearEntry(entry);
    return liveEntries.load(std::memory_order_acquire) > 0;
}
// Area do LineScroller (fixa, abaixo do cabecalho) em coordenadas da view e ate
// quatro itens visiveis espalhados, com a identidade de cada um.
static bool Prepare(HWND view, Setup& setup) {
    setup = {};
    if (!rootBounds || !Removal::getItem || !nativeItemVtable || !getClass || !releaseValue || !getParent ||
        !busy.load(std::memory_order_acquire)) return false;
    DWORD self = GetCurrentThreadId();
    void* page = nullptr;
    void* candidates[kMembers + kTracked];
    int count = 0, owned = 0;
    for (Group& group : groups) {
        if (!Owned(group) || group.view != view) continue;
        if (group.pageMotion) {
            if (group.count && group.members[0].element) page = group.members[0].element;
            continue;
        }
        for (int i = 0; i < group.count && count < kMembers; ++i)
            if (group.members[i].element) candidates[count++] = group.members[i].element;
    }
    owned = count;
    {
        // Itens de outras abas da mesma thread ficam fora: so os sob a pagina desta view.
        std::lock_guard<std::mutex> lock(mutex);
        if (page) for (const Tracked& t : tracked)
            if (t.element && t.owner == self && count < (int)ARRAYSIZE(candidates)) candidates[count++] = t.element;
    }
    void* scroller = nullptr;
    struct Candidate { void* element; RECT rect; };
    Candidate visible[ARRAYSIZE(candidates)];
    int found = 0;
    for (int i = 0; i < count; ++i) {
        void* element = candidates[i];
        bool duplicate = false;
        for (int j = 0; j < found; ++j) duplicate = duplicate || visible[j].element == element;
        if (duplicate) continue;
        void* line = nullptr;
        bool underPage = false;
        for (void* a = getParent(element); a; a = getParent(a)) {
            if (!line && (scroller ? a == scroller : IsLineScrollerElement(a))) line = a;
            if (a == page) { underPage = true; break; }
        }
        if (!line || (i >= owned && !underPage)) continue;
        if (!scroller) scroller = line;
        RECT rect;
        if (Bounds(element, rect)) visible[found++] = {element, rect};
    }
    RECT area;
    if (!scroller || !found || !Bounds(scroller, area) || IsRectEmpty(&area)) return false;
    int inside = 0;
    for (int i = 0; i < found; ++i) {
        RECT overlap;
        if (IntersectRect(&overlap, &visible[i].rect, &area)) visible[inside++] = visible[i];
    }
    std::sort(visible, visible + inside, [](const Candidate& a, const Candidate& b) {
        return a.rect.top != b.rect.top ? a.rect.top < b.rect.top : a.rect.left < b.rect.left;
    });
    // Espalhados pela area: o que sai primeiro de vista nao leva todas as referencias.
    for (int slot = 0; slot < 4 && inside; ++slot) {
        for (int k = 0; k < inside; ++k) {
            const Candidate& c = visible[(inside * (2 * slot + 1) / 8 + k) % inside];
            bool taken = false;
            for (int j = 0; j < setup.count; ++j) taken = taken || setup.refs[j].element == c.element;
            void* identity = taken ? nullptr : Identity(c.element);
            if (!identity) continue;
            setup.refs[setup.count++] = {c.element, identity, c.rect.left, c.rect.top};
            break;
        }
    }
    if (!setup.count) return false;
    // Coordenadas da raiz DirectUI para a view, onde fica o alvo da cortina.
    POINT origin{};
    if (HWND host = FindFolderChild(view, L"DirectUIHWND")) MapWindowPoints(host, view, &origin, 1);
    OffsetRect(&area, origin.x, origin.y);
    setup.area = area;
    return true;
}
static bool Register(HWND view, uint64_t generation, const Setup& setup) {
    DWORD self = GetCurrentThreadId();
    ULONGLONG now = GetTickCount64();
    std::lock_guard<std::mutex> lock(mutex);
    Entry* slot = nullptr;
    for (Entry& entry : entries) {
        if (entry.view == view && entry.generation == generation) return true;
        if (entry.view && now >= entry.expireAt) ClearEntry(entry);
    }
    for (Entry& entry : entries) {
        // Uma cortina por view: a nova substitui a anterior.
        if (entry.view == view) ClearEntry(entry);
        if (!slot && !entry.view) slot = &entry;
    }
    if (!slot) return false;
    *slot = {view, self, generation, setup, 0, 0, false, now + CURTAIN_SAFETY_MS + 100, 0.};
    liveEntries.fetch_add(1, std::memory_order_acq_rel);
    return true;
}
static bool Follows(HWND view, uint64_t* generation) {
    if (!liveEntries.load(std::memory_order_acquire)) return false;
    DWORD self = GetCurrentThreadId();
    uint64_t current = 0;
    bool found = false;
    {
        std::lock_guard<std::mutex> lock(mutex);
        for (Entry& entry : entries)
            if (entry.view == view && entry.owner == self && GetTickCount64() < entry.expireAt) {
                current = entry.generation;
                found = true;
            }
    }
    if (!found || !CurtainFollowable(view, current)) return false;
    if (generation) *generation = current;
    return true;
}
// Consenso das referencias que ainda mostram o mesmo item. Sem consenso, a copia
// movel sai de vista e ficam as faixas fixas ate a retirada normal.
static void Update() {
    if (!liveEntries.load(std::memory_order_acquire) || g_unloading.load(std::memory_order_acquire)) return;
    DWORD self = GetCurrentThreadId();
    double now = Now();
    ULONGLONG tick = GetTickCount64();
    Entry work[kEntries];
    int index[kEntries], count = 0;
    {
        std::lock_guard<std::mutex> lock(mutex);
        for (int i = 0; i < kEntries; ++i) {
            Entry& entry = entries[i];
            if (!entry.view || entry.owner != self) continue;
            if (tick >= entry.expireAt) { ClearEntry(entry); continue; }
            // Uma leitura por rajada de pintura basta: o layout ja esta aplicado.
            if (entry.lost || now - entry.checkedAt < 1.5) continue;
            entry.checkedAt = now;
            work[count] = entry;
            index[count++] = i;
        }
    }
    for (int w = 0; w < count; ++w) {
        Entry& entry = work[w];
        int dxs[4], dys[4], valid = 0;
        for (int i = 0; i < entry.setup.count; ++i) {
            Ref& ref = entry.setup.refs[i];
            RECT rect;
            if (!ref.element) continue;
            if (Identity(ref.element) != ref.identity || !Bounds(ref.element, rect)) { ref.element = nullptr; continue; }
            dxs[valid] = rect.left - ref.left;
            dys[valid++] = rect.top - ref.top;
        }
        int best = 0, dx = 0, dy = 0;
        for (int i = 0; i < valid; ++i) {
            int votes = 0;
            for (int j = 0; j < valid; ++j) votes += dxs[j] == dxs[i] && dys[j] == dys[i];
            if (votes > best) { best = votes; dx = dxs[i]; dy = dys[i]; }
        }
        bool agreed = valid && (best >= 2 || valid == 1);
        bool alive = true;
        if (!agreed) {
            entry.lost = true;
            alive = OffsetCurtain(entry.view, entry.generation, 0, 1 << 20);
        } else if (dx != entry.dx || dy != entry.dy) {
            entry.dx = dx;
            entry.dy = dy;
            alive = OffsetCurtain(entry.view, entry.generation, dx, dy);
        }
        std::lock_guard<std::mutex> lock(mutex);
        Entry& stored = entries[index[w]];
        if (stored.view != entry.view || stored.generation != entry.generation) continue;
        if (!alive) { ClearEntry(stored); continue; }
        // Forget pode ter zerado uma referencia enquanto a copia era medida.
        for (int i = 0; i < entry.setup.count; ++i)
            if (!stored.setup.refs[i].element) entry.setup.refs[i].element = nullptr;
        stored.setup = entry.setup;
        stored.dx = entry.dx;
        stored.dy = entry.dy;
        stored.lost = entry.lost;
    }
}
static void Uninit() {
    std::lock_guard<std::mutex> lock(mutex);
    for (Tracked& t : tracked) t = {};
    for (Entry& entry : entries) ClearEntry(entry);
    anyTracked.store(false, std::memory_order_release);
}
} // namespace Follow
// Antes da copia da cortina: camadas no estado final (escala e opacidade 100%,
// pagina sem deslocamento), para a copia nao mostrar itens a meio caminho que o
// fade parece terminar enquanto os itens novos da rolagem ja estao parados. O
// DWM so congela a miniatura no quadro seguinte, que ja inclui este commit.
static void SnapToFinal(HWND view) {
    IDCompositionDevice* devices[4]{};
    int deviceCount = 0;
    std::lock_guard<std::mutex> lock(compositionMutex);
    for (Group& group : groups) {
        if (!Owned(group) || group.view != view || group.canceling || group.repairing) continue;
        for (int i = 0; i < group.count; ++i) {
            CompositionState* state = group.members[i].composition;
            if (!state || !state->device) continue;
            HRESULT hr = S_OK;
            if (group.pageMotion || group.moves) {
                if (state->bridge) hr = state->bridge->SetOffsetX(0.f);
                if (SUCCEEDED(hr) && state->bridge) hr = state->bridge->SetOffsetY(0.f);
                if (SUCCEEDED(hr) && group.content && state->opacity) hr = state->opacity->SetOpacity(1.f);
            } else {
                if (state->transform) hr = state->transform->SetScaleX(1.f);
                if (SUCCEEDED(hr) && state->transform) hr = state->transform->SetScaleY(1.f);
                if (SUCCEEDED(hr) && state->opacity) hr = state->opacity->SetOpacity(1.f);
            }
            if (FAILED(hr)) continue;
            bool known = false;
            for (int d = 0; d < deviceCount; ++d) known = known || devices[d] == state->device.Get();
            if (!known && deviceCount < (int)ARRAYSIZE(devices)) devices[deviceCount++] = state->device.Get();
        }
    }
    for (int d = 0; d < deviceCount; ++d) devices[d]->Commit();
}
// Rolagem com camadas na view: a cortina que acompanha o conteudo cobre a
// devolucao, e os grupos despromovem na hora. Esperar a copia aparecer deixaria
// o primeiro passo da rolagem mover dezenas de camadas (caro em pastas grandes);
// o commit da cortina ja precede a liberacao, que o DirectUI so envia no
// proximo render desta thread. Sem cortina possivel, cancela igual.
static void ScrollHandoff(HWND view) {
    Removal::CancelView(view);
    if (!busy.load(std::memory_order_acquire)) return;
    ULONGLONG readyAt = 0;
    uint64_t generation = 0;
    bool following = Follow::Follows(view, &generation);
    // Todos seguram a cortina antes de qualquer cancelamento: um grupo sem
    // repintura pendente e liberado na hora e comecaria a retirada sozinho.
    // Os que ja estao sob uma cortina (a que acompanha segue cobrindo; uma
    // parada ja saiu) tambem despromovem agora, antes do passo com camadas.
    Group* active[ARRAYSIZE(groups)];
    int count = 0, pending = 0;
    for (Group& group : groups)
        if (Owned(group) && group.view == view && !group.canceling && !group.repairing) {
            active[count++] = &group;
            if (!group.curtain) ++pending;
        }
    if (!count) return;
    bool covered = false;
    if (pending) {
        covered = following && HoldCurtain(view, generation, readyAt);
        if (!covered) {
            Follow::Setup setup;
            bool prepared = Follow::Prepare(view, setup);
            if (prepared) SnapToFinal(view);
            if (prepared && RaiseCurtain(view, readyAt, generation, &setup.area, true)) {
                // Sem registro, ninguem a moveria: uma copia parada sobre o conteudo.
                covered = CurtainFollowable(view, generation) && Follow::Register(view, generation, setup);
                if (!covered) LowerCurtain(view, generation);
            }
        }
    }
    // O primeiro pendente usa o dono que a cortina acabou de ganhar.
    bool first = true;
    for (int i = 0; i < count; ++i) {
        Group& group = *active[i];
        if (group.curtain) continue;
        bool held = covered && (first || HoldCurtain(view, generation, readyAt));
        first = false;
        if (!held) continue;
        group.curtain = true;
        group.curtainGeneration = generation;
    }
    for (int i = 0; i < count; ++i) Cancel(*active[i]);
}
// Views desta thread com camadas do mod (grupos ou cena de exclusao).
static int ScrollViews(HWND* out, int max) {
    int n = Removal::Views(out, max);
    if (!busy.load(std::memory_order_acquire)) return n;
    for (Group& group : groups) {
        if (!Owned(group) || !group.view || n >= max) continue;
        bool known = false;
        for (int i = 0; i < n; ++i) known = known || out[i] == group.view;
        if (!known) out[n++] = group.view;
    }
    return n;
}
// O Explorer sincroniza a barra com o conteudo a cada passo, venha a rolagem da
// roda, da barra, do teclado ou de UI Automation (Smooth Scroll): sinal unico.
using PositionChangedFn = void(STAGGER_MEMBER*)(void*, void*);
static PositionChangedFn originalPositionChanged;
static void STAGGER_MEMBER PositionChangedHook(void* bar, void* value) {
    if (!inPaint && !Content::Settling()) HandleContentScroll();
    originalPositionChanged(bar, value);
    // Rolagem suave: a posicao ja vem aplicada; a roda nativa as vezes a aplica aqui.
    if (!inPaint) Follow::Update();
}
static bool EnsureHooks() {
    if (live.load(std::memory_order_acquire)) return true;
    std::unique_lock<std::mutex> lock(setupMutex, std::try_to_lock);
    if (!lock.owns_lock()) return false;
    if (live.load(std::memory_order_acquire)) return true;
    if (setupAttempted.load(std::memory_order_acquire) || stopping.load(std::memory_order_acquire) ||
        g_unloading.load(std::memory_order_acquire)) return false;
    if (!GetModuleHandleW(L"dui70.dll") || !GetModuleHandleW(L"duser.dll")) {
        return false;
    }
    setupAttempted.store(true, std::memory_order_release);
    if (!GetModuleHandleExW(0, L"dui70.dll", &duiModule) ||
        !GetModuleHandleExW(0, L"duser.dll", &duserModule)) return false;
#define STAGGER_EXPORT(type, x64, x86) reinterpret_cast<type>(Export(duiModule, x64, x86))
    getClass = STAGGER_EXPORT(GetClassFn, "?GetClass@Element@DirectUI@@QEAAPEBGPEAPEAVValue@2@@Z", "?GetClass@Element@DirectUI@@QAEPBGPAPAVValue@2@@Z");
    releaseValue = STAGGER_EXPORT(ReleaseFn, "?Release@Value@DirectUI@@QEAAXXZ", "?Release@Value@DirectUI@@QAEXXZ");
    getNode = STAGGER_EXPORT(NodeFn, "?GetDisplayNode@Element@DirectUI@@QEAAPEAUHGADGET__@@XZ", "?GetDisplayNode@Element@DirectUI@@QAEPAUHGADGET__@@XZ");
    getParent = STAGGER_EXPORT(ParentFn, "?GetParent@Element@DirectUI@@QEAAPEAV12@XZ", "?GetParent@Element@DirectUI@@QAEPAV12@XZ");
    getAlpha = STAGGER_EXPORT(AlphaGetFn, "?GetAlpha@Element@DirectUI@@QEAAHXZ", "?GetAlpha@Element@DirectUI@@QAEHXZ");
    setAlpha = STAGGER_EXPORT(AlphaSetFn, "?SetAlpha@Element@DirectUI@@QEAAJH@Z", "?SetAlpha@Element@DirectUI@@QAEJH@Z");
    getId = STAGGER_EXPORT(IdFn, "?GetID@Element@DirectUI@@QEAAGXZ", "?GetID@Element@DirectUI@@QAEGXZ");
    rootBounds = STAGGER_EXPORT(RootBoundsFn, "?GetRootRelativeBounds@Element@DirectUI@@QEAAJPEAUtagRECT@@@Z",
        "?GetRootRelativeBounds@Element@DirectUI@@QAEJPAUtagRECT@@@Z");
    // Este helper e simbolo privado, nao export. Ele verifica a classe antes
    // de consultar o HWND; um UIItem comum nao possui HWND proprio.
    if (!getHwnd) {
        WindhawkUtils::SYMBOL_HOOK dui70_dll_hooks[] = {
#ifdef _WIN64
            {{L"struct HWND__ * __cdecl DirectUI::GetHwndFromElement(class DirectUI::Element *)"}, &getHwnd, nullptr, true},
#else
            {{L"struct HWND__ * __stdcall DirectUI::GetHwndFromElement(class DirectUI::Element *)"}, &getHwnd, nullptr, true},
#endif
        };
        WindhawkUtils::HookSymbols(duiModule, dui70_dll_hooks, ARRAYSIZE(dui70_dll_hooks));
    }
    auto display = STAGGER_EXPORT(DisplayFn, "?_DisplayNodeCallback@Element@DirectUI@@SAJPEAUHGADGET__@@PEAXPEAUEventMsg@@@Z", "?_DisplayNodeCallback@Element@DirectUI@@SGJPAUHGADGET__@@PAXPAUEventMsg@@@Z");
    auto destroy = STAGGER_EXPORT(DestroyFn, "?OnDestroy@Element@DirectUI@@UEAAXXZ", "?OnDestroy@Element@DirectUI@@UAEXXZ");
#undef STAGGER_EXPORT
    createAction = reinterpret_cast<CreateActionFn>(GetProcAddress(duserModule, "CreateAction"));
    invalidate = reinterpret_cast<InvalidateFn>(GetProcAddress(duserModule, "InvalidateGadget"));
    getGadgetStyle = reinterpret_cast<GadgetStyleFn>(GetProcAddress(duserModule, "GetGadgetStyle"));
    getGadgetFlags = reinterpret_cast<GadgetStyleFn>(GetProcAddress(duserModule, "GetGadgetFlags"));
    addLayeredRef = reinterpret_cast<LayerRefFn>(GetProcAddress(duserModule, "AddLayeredRef"));
    releaseLayeredRef = reinterpret_cast<LayerRefFn>(GetProcAddress(duserModule, "ReleaseLayeredRef"));
    getGadgetVisual = reinterpret_cast<GadgetVisualFn>(GetProcAddress(duserModule, "GetGadgetVisual"));
    getScale = reinterpret_cast<GetPairFn>(GetProcAddress(duserModule, "GetGadgetScale"));
    setScale = reinterpret_cast<SetPairFn>(GetProcAddress(duserModule, "SetGadgetScale"));
    getCenter = reinterpret_cast<GetPairFn>(GetProcAddress(duserModule, "GetGadgetCenterPoint"));
    setCenter = reinterpret_cast<SetPairFn>(GetProcAddress(duserModule, "SetGadgetCenterPoint"));
    getRotation = reinterpret_cast<RotationFn>(GetProcAddress(duserModule, "GetGadgetRotation"));
    getRect = reinterpret_cast<RectFn>(GetProcAddress(duserModule, "GetGadgetRect"));
    auto deleteHandle = reinterpret_cast<DeleteFn>(GetProcAddress(duserModule, "DeleteHandle"));
    if (!getClass || !releaseValue || !getNode || !getParent || !getHwnd || !getAlpha || !setAlpha ||
        !getScale || !setScale || !getCenter || !setCenter || !getRotation || !getRect ||
        !createAction || !invalidate || !deleteHandle || !display || !destroy) {
        Wh_Log(L"[STAGGER] exports DUI indisponiveis; mantendo entrance normal");
        Wh_Log(L"[STAGGER] APIs host=%d display=%d destroy=%d action=%d delete=%d escala=%d centro=%d geometria=%d alpha=%d",
                getHwnd != nullptr, display != nullptr, destroy != nullptr, createAction != nullptr,
                deleteHandle != nullptr, getScale && setScale, getCenter && setCenter, getRotation && getRect, getAlpha && setAlpha);
        return false;
    }
    // Gates ficam fechados se um hook falhar, mesmo com staging parcial.
    if (stopping.load(std::memory_order_acquire) || g_unloading.load(std::memory_order_acquire))
        return false;
    bool ok = WindhawkUtils::SetFunctionHook(destroy, DestroyHook, &originalDestroy);
    ok = WindhawkUtils::SetFunctionHook(deleteHandle, DeleteHook, &originalDelete) && ok;
    ok = WindhawkUtils::SetFunctionHook(display, DisplayHook, &originalDisplay) && ok;
    // Resolver a assinatura exata tambem em DLLs atualizadas. Timestamp e
    // checksum da build nao determinam disponibilidade desta capacidade.
    WindhawkUtils::SYMBOL_HOOK duserDllHooks[] = {
#ifdef _WIN64
        {{L"private: void __cdecl DuVisual::xrDrawFull(struct PaintInfo *)"}, &originalDrawFull, DrawFullHook, true},
#else
        {{L"private: void __thiscall DuVisual::xrDrawFull(struct PaintInfo *)"}, &originalDrawFull, DrawFullHook, true},
#endif
    };
    bool alphaStaged = WindhawkUtils::HookSymbols(duserModule, duserDllHooks, ARRAYSIZE(duserDllHooks)) && originalDrawFull;
    if (!alphaStaged)
        Wh_Log(L"[STAGGER] DuVisual::xrDrawFull indisponivel ou hook recusado; usando fallback DirectUI");
    else if (!NativeCompositionAvailable())
        Wh_Log(L"[STAGGER] APIs de composicao nativa indisponiveis: style=%d flags=%d add=%d release=%d visual=%d",
            getGadgetStyle != nullptr, getGadgetFlags != nullptr, addLayeredRef != nullptr,
            releaseLayeredRef != nullptr, getGadgetVisual != nullptr);
    // Opcional: sem ele, so a entrada na propria janela retira as camadas.
    auto positionChanged = reinterpret_cast<PositionChangedFn>(Export(duiModule,
        "?OnPositionChanged@BaseScrollBar@DirectUI@@QEAAXPEAVValue@2@@Z",
        "?OnPositionChanged@BaseScrollBar@DirectUI@@QAEXPAVValue@2@@Z"));
    if (!positionChanged ||
        !WindhawkUtils::SetFunctionHook(positionChanged, PositionChangedHook, &originalPositionChanged))
        Wh_Log(L"[STAGGER] BaseScrollBar::OnPositionChanged indisponivel; rolagem pela barra mantem as camadas");
    // Opcional: sem ele, texto GDI escuro some nas camadas durante a animacao.
    if (!WindhawkUtils::SetFunctionHook(ExtTextOutW, ExtTextOutHook, &originalExtTextOut))
        Wh_Log(L"[STAGGER] hook de ExtTextOutW falhou; texto GDI das camadas fica sem alfa");
    // Sem nome exportado: so o ordinal. Opcional, como o anterior: sem ele, o texto com
    // brilho do uxtheme fica mais fino nas camadas.
    HMODULE uxtheme = GetModuleHandleW(L"uxtheme.dll");
    auto drawTextWithGlow = uxtheme ? reinterpret_cast<DrawTextWithGlowFn>(GetProcAddress(uxtheme, MAKEINTRESOURCEA(126))) : nullptr;
    if (!drawTextWithGlow || !WindhawkUtils::SetFunctionHook(drawTextWithGlow, DrawTextWithGlowHook, &originalDrawTextWithGlow))
        Wh_Log(L"[STAGGER] hook de DrawTextWithGlow indisponivel");
    bool applied = Wh_ApplyHookOperations();
    if (!applied) ok = false;
    alphaPaintLive.store(ok && applied && alphaStaged && NativeCompositionAvailable(), std::memory_order_release);
    live.store(ok, std::memory_order_release);
    if (!ok) Wh_Log(L"[STAGGER] hooks indisponiveis; mantendo entrance normal");
    return ok;
}
// Abrir e fechar grupos: o Explorer anima com CAnimationManager, em linha reta.
// So o tempo e a curva mudam; ele continua dono dos quadros e do desenho.
#ifdef _WIN64
namespace GroupMotion {
// So em x64: no codigo ARM64 nativo o compilador embutiu estas duas funcoes nos
// chamadores, e nao ha o que interceptar.
#ifdef _M_X64
struct AnimatingRect;
using AddLinearFn = UINT(AnimatingRect*, int, UINT, UINT, double, double, int, int);
using InterpolateFn = int(int, int, int, DWORD, DWORD);
static AddLinearFn* originalAddLinear;
static InterpolateFn* originalInterpolate;
constexpr UINT kNativeMs = 167;
constexpr int kMaxCurves = 5;
// Lista de curvas dentro do AnimatingRect nativo, lida de _AddLinearAnimation e _Transform.
struct NativeCurve { int value, from, to; DWORD start, end; int done, bezier, control; };
struct NativeCurves { int count; NativeCurve items[kMaxCurves]; };
static_assert(sizeof(NativeCurve) == 0x20 && offsetof(NativeCurves, items) == 4);
static NativeCurves* Curves(AnimatingRect* rect) {
    return reinterpret_cast<NativeCurves*>(reinterpret_cast<BYTE*>(rect) + 0x30);
}

// So as animacoes de grupo passam por esta funcao. nativeMs ja vem dez vezes
// maior quando o Explorer pede camera lenta.
extern "C" __attribute__((used)) UINT GroupMotionAddLinear(AnimatingRect* rect, int value, UINT start, UINT nativeMs,
                      double minSpeed, double maxSpeed, int from, int to) {
    if (!rect || !originalInterpolate || !nativeMs || from == to || !MotionEnabled())
        return originalAddLinear(rect, value, start, nativeMs, minSpeed, maxSpeed, from, to);
    AcquireSRWLockShared(&g_sLock);
    int totalMs = g_s.duration;
    ReleaseSRWLockShared(&g_sLock);
    UINT duration = UINT(ThemeTime(CurrentThemeMotions().expand.durationMs, totalMs)) * nativeMs / kNativeMs;
    duration = std::max(1u, duration);
    NativeCurves* curves = Curves(rect);
    int index = curves->count;
    // Sem limite de velocidade, a duracao pedida vale para qualquer distancia.
    UINT added = originalAddLinear(rect, value, start, duration, 0., 1e9, from, to);
    if (index < 0 || index >= kMaxCurves || curves->count != index + 1) return added;
    NativeCurve& curve = curves->items[index];
    if (curve.value != value || curve.from != from || curve.to != to || curve.done || curve.bezier ||
        curve.control || curve.end < curve.start || curve.end - curve.start > duration ||
        curve.end - curve.start + 1 < duration) return added; // outro layout: fica linear
    curve.end = curve.start + duration;
    // Controle igual ao destino marca a curva para Interpolate e, se o mod sair no
    // meio, ainda e uma desaceleracao valida para o Explorer.
    curve.control = to;
    curve.bezier = 1;
    return duration;
}
extern "C" __attribute__((used)) int GroupMotionInterpolate(int from, int control, int to, DWORD duration, DWORD elapsed) {
    if (control != to || from == to || !duration)
        return originalInterpolate(from, control, to, duration, elapsed);
    double eased = SplineEase(CurrentThemeMotions().expand.spline, double(elapsed) / duration);
    return from + int(std::lround((double(to) - from) * eased));
}
// O compilador do explorerframe sabe quais registradores volateis cada funcao
// interna usa e deixa valores vivos nos outros: _Transform conta com r9, r10 e r11
// depois de _BezierInterpolation. A entrada do hook preserva todos, menos rax.
extern "C" UINT GroupMotionAddLinearEntry(AnimatingRect*, int, UINT, UINT, double, double, int, int);
extern "C" int GroupMotionInterpolateEntry(int, int, int, DWORD, DWORD);
#define GROUP_MOTION_ENTRY(name, target) \
    asm(".text\n.p2align 4\n.globl " name "\n" \
        ".def " name "; .scl 2; .type 32; .endef\n" \
        ".seh_proc " name "\n" name ":\n" \
        "subq $216, %rsp\n.seh_stackalloc 216\n.seh_endprologue\n" \
        "movq %rcx, 64(%rsp)\nmovq %rdx, 72(%rsp)\nmovq %r8, 80(%rsp)\n" \
        "movq %r9, 88(%rsp)\nmovq %r10, 96(%rsp)\nmovq %r11, 104(%rsp)\n" \
        "movaps %xmm0, 112(%rsp)\nmovaps %xmm1, 128(%rsp)\nmovaps %xmm2, 144(%rsp)\n" \
        "movaps %xmm3, 160(%rsp)\nmovaps %xmm4, 176(%rsp)\nmovaps %xmm5, 192(%rsp)\n" \
        "movq 256(%rsp), %rax\nmovq %rax, 32(%rsp)\nmovq 264(%rsp), %rax\nmovq %rax, 40(%rsp)\n" \
        "movq 272(%rsp), %rax\nmovq %rax, 48(%rsp)\nmovq 280(%rsp), %rax\nmovq %rax, 56(%rsp)\n" \
        "call " target "\n" \
        "movq 64(%rsp), %rcx\nmovq 72(%rsp), %rdx\nmovq 80(%rsp), %r8\n" \
        "movq 88(%rsp), %r9\nmovq 96(%rsp), %r10\nmovq 104(%rsp), %r11\n" \
        "movaps 112(%rsp), %xmm0\nmovaps 128(%rsp), %xmm1\nmovaps 144(%rsp), %xmm2\n" \
        "movaps 160(%rsp), %xmm3\nmovaps 176(%rsp), %xmm4\nmovaps 192(%rsp), %xmm5\n" \
        "addq $216, %rsp\nretq\n.seh_endproc\n")
GROUP_MOTION_ENTRY("GroupMotionAddLinearEntry", "GroupMotionAddLinear");
GROUP_MOTION_ENTRY("GroupMotionInterpolateEntry", "GroupMotionInterpolate");
#undef GROUP_MOTION_ENTRY
#endif

// As copias da lista usadas na animacao sao pintadas fora de WM_PAINT. O efeito de janela
// inteira do Styler so tira o fundo de um DC de memoria durante BeginPaint/EndPaint; sem
// isso, a cor do fundo se soma ao material enquanto o grupo anima.
using PaintViewFn = HRESULT(STAGGER_MEMBER*)(void*, int*);
static PaintViewFn originalPaintView;
static BOOL CALLBACK FindStylerRoot(HWND window, LPARAM found) {
    if (!GetPropW(window, L"windhawk_background_effect-windows-11-file-explorer-styler")) return TRUE;
    *reinterpret_cast<HWND*>(found) = window;
    return FALSE;
}
static HRESULT STAGGER_MEMBER PaintViewHook(void* manager, int* index) {
    HWND root = nullptr, scope = nullptr;
    if (MotionEnabled()) EnumThreadWindows(GetCurrentThreadId(), FindStylerRoot, reinterpret_cast<LPARAM>(&root));
    // Filha vazia e oculta: abre a pintura sem consumir a area pendente da lista.
    if (root) scope = CreateWindowExW(WS_EX_NOPARENTNOTIFY, L"Static", nullptr, WS_CHILD, 0, 0, 0, 0, root, nullptr, nullptr, nullptr);
    PAINTSTRUCT paint{};
    bool painting = scope && BeginPaint(scope, &paint);
    HRESULT hr = originalPaintView(manager, index);
    if (painting) EndPaint(scope, &paint);
    if (scope) DestroyWindow(scope);
    return hr;
}
}
#endif
namespace Content {
#ifdef _WIN64
using ViewSettingsFn = void(STAGGER_MEMBER*)(void*, DWORD);
static ViewSettingsFn originalViewSettings;
static void STAGGER_MEMBER ViewSettingsHook(void* itemsView, DWORD flags);
using ResetRootFn = HRESULT(STAGGER_MEMBER*)(void*, void*, void*);
static ResetRootFn originalResetRoot;
static HRESULT STAGGER_MEMBER ResetRootHook(void* itemsView, void* root, void* collection);
#endif
}
// Todos os simbolos do explorerframe numa chamada, fora da UI: navegacao,
// tipo UIItem e as consultas usadas pela exclusao. Ate o hook de navegacao
// entrar, voltar/avancar sao reconhecidos pelo WM_APPCOMMAND.
static void ResolveExplorerFrame() {
    if (frameResolved.load(std::memory_order_acquire) || g_unloading.load(std::memory_order_acquire) ||
        !GetModuleHandleExW(0, L"ExplorerFrame.dll", &itemModule)) return;
    frameResolved.store(true, std::memory_order_release);
    WindhawkUtils::SYMBOL_HOOK explorerframeDllHooks[] = {
        {{
            LR"(public: virtual long __cdecl CShellBrowser::BrowseObject(struct _ITEMIDLIST_RELATIVE const __unaligned *,unsigned int))",
            LR"(public: virtual long __cdecl CShellBrowser::BrowseObject(struct _ITEMIDLIST const *,unsigned int))",
        }, &g_origBrowseObject, HookBrowseObject, true},
        // Opcional: builds/modos antigos ainda usam as classes do UIFILE.
        {{L"const UIItem::`vftable'"}, &nativeItemVtable, nullptr, true},
        {{L"const UIGroupHeader::`vftable'"}, &nativeHeaderVtable, nullptr, true},
#ifdef _WIN64
        {{L"public: virtual long __cdecl UIItem::GetItem(struct IItem * *)"}, &Removal::getItem, nullptr, true},
        {{L"public: long __cdecl UIItemsView::EnumUIItems(long (__cdecl*)(class UIItem *,void *),void *)"}, &Removal::enumItems, nullptr, true},
        {{L"class UIItemsView * __cdecl GetUIItemsView(class DirectUI::Element *)"}, &Removal::getView, nullptr, true},
#ifdef _M_X64
        {{L"unsigned int __cdecl _AddSpeedBoundedLinearAnimation(struct AnimatingRect *,enum VALUETYPE,unsigned int,unsigned int,double,double,int,int)"},
            &GroupMotion::originalAddLinear, GroupMotion::GroupMotionAddLinearEntry, true},
        {{L"int __cdecl _BezierInterpolation(int,int,int,unsigned long,unsigned long)"},
            &GroupMotion::originalInterpolate, GroupMotion::GroupMotionInterpolateEntry, true},
#endif
        {{L"private: long __cdecl CAnimationManager::_PaintCurrentViewHBITMAP(int *)"},
            &GroupMotion::originalPaintView, GroupMotion::PaintViewHook, true},
        {{L"public: void __cdecl UIItemsView::BroadcastViewSettingsChanged(unsigned long)"},
            &Content::originalViewSettings, Content::ViewSettingsHook, true},
        {{L"private: long __cdecl UIItemsView::_ResetRoot(struct IItem *,struct IItemCollection *)"},
            &Content::originalResetRoot, Content::ResetRootHook, true},
#endif
    };
    WindhawkUtils::HookSymbols(itemModule, explorerframeDllHooks, ARRAYSIZE(explorerframeDllHooks));
    if (!nativeItemVtable)
        Wh_Log(L"[STAGGER] tipo UIItem indisponivel; usando apenas classes visuais");
    if (!g_origBrowseObject)
        Wh_Log(L"[INIT] BrowseObject indisponivel; usando entrance e APPCOMMAND");
#ifdef _M_X64
    if (!GroupMotion::originalAddLinear || !GroupMotion::originalInterpolate)
        Wh_Log(L"[GROUP] simbolos indisponiveis: linear=%d interpolacao=%d; grupos ficam nativos",
            GroupMotion::originalAddLinear != nullptr, GroupMotion::originalInterpolate != nullptr);
#endif
    if (!g_unloading.load(std::memory_order_acquire) && !Wh_ApplyHookOperations())
        Wh_Log(L"[INIT] falha ao aplicar os hooks do explorerframe");
}
// Uma view so e vinculada a exclusao durante uma navegacao; as que ja estavam
// na tela quando a exclusao ficou disponivel sao vinculadas pelo proprio owner.
static void RequestViewBinding() {
    std::vector<HWND> windows;
    {
        std::lock_guard<std::mutex> lk(g_subclassMtx);
        windows.assign(g_subclassedWindows.begin(), g_subclassedWindows.end());
    }
    for (HWND hwnd : windows) PostMessageW(hwnd, WM_WH_BIND_REMOVAL, 0, 0);
}
// A exclusao so e preparada com o escalonamento ligado; ligar a opcao depois
// tambem a prepara. Ela depende das consultas do explorerframe: sem elas, espera.
static void StageRemoval() {
    if (removalAttempted.load(std::memory_order_acquire) || !frameResolved.load(std::memory_order_acquire) ||
        !live.load(std::memory_order_acquire) ||
        !alphaPaintLive.load(std::memory_order_acquire) || !Enabled() ||
        stopping.load(std::memory_order_acquire) || g_unloading.load(std::memory_order_acquire)) return;
    removalAttempted.store(true, std::memory_order_release);
    bool staged = NativeCompositionAvailable() && Removal::Stage();
    bool applied = staged && !g_unloading.load(std::memory_order_acquire) && Wh_ApplyHookOperations();
    if (staged && !applied) Wh_Log(L"[DELETE] falha ao aplicar o hook de exclusao; mantendo remocao nativa");
    if (applied) {
        Removal::Enable(true);
        RequestViewBinding();
    }
}
static bool PreparationPending() {
    if (!frameResolved.load(std::memory_order_acquire)) return true;
    if (!MotionEnabled()) return false;
    if (!live.load(std::memory_order_acquire)) return !preparationFailed.load(std::memory_order_acquire);
    return !removalAttempted.load(std::memory_order_acquire) && Enabled();
}
static void RequestPreparation() {
    if (!preparationRunning.load(std::memory_order_acquire) || !PreparationPending() ||
        g_unloading.load(std::memory_order_acquire)) return;
    {
        std::lock_guard<std::mutex> lock(preparationMutex);
        if (preparationStop) return;
        preparationRequested = true;
    }
    preparationCv.notify_one();
}
static void StartPreparation(bool (*prepare)() = EnsureHooks) {
    if (preparationThread || g_unloading.load(std::memory_order_acquire)) return;
    std::lock_guard<std::mutex> lock(preparationMutex);
    preparationStop = false;
    preparationRequested = true;
    preparationDone = false;
    try {
        preparationThread = new std::thread([prepare] {
            LoadThemeMotions();
            std::unique_lock<std::mutex> lock(preparationMutex);
            for (;;) {
                preparationCv.wait(lock, [] { return preparationStop || preparationRequested; });
                if (preparationStop) break;
                preparationRequested = false;
                lock.unlock();
                try { ResolveExplorerFrame(); }
                catch (...) { Wh_Log(L"[INIT] excecao ao resolver o explorerframe"); }
                if (!g_unloading.load(std::memory_order_acquire) && MotionEnabled() &&
                    !live.load(std::memory_order_acquire) && !preparationFailed.load(std::memory_order_acquire)) {
                    bool ready = false;
                    try { ready = prepare(); }
                    catch (...) {
                        preparationFailed.store(true, std::memory_order_release);
                        Wh_Log(L"[STAGGER] excecao durante preparo; mantendo entrance normal");
                    }
                    if (!ready && setupAttempted.load(std::memory_order_acquire))
                        preparationFailed.store(true, std::memory_order_release);
                }
                try { StageRemoval(); }
                catch (...) { Wh_Log(L"[DELETE] excecao ao preparar a exclusao; mantendo remocao nativa"); }
                lock.lock();
            }
            preparationDone = true;
            lock.unlock();
            preparationCv.notify_all();
        });
        preparationRunning.store(true, std::memory_order_release);
    } catch (const std::system_error&) {
        preparationStop = true;
        preparationDone = true;
        preparationFailed.store(true, std::memory_order_release);
        Wh_Log(L"[STAGGER] nao foi possivel criar worker de preparo; mantendo entrance normal");
    }
}
static void StopPreparation() {
    {
        std::lock_guard<std::mutex> lock(preparationMutex);
        preparationStop = true;
        preparationRequested = false;
        preparationRunning.store(false, std::memory_order_release);
    }
    preparationCv.notify_all();
    if (preparationThread) {
        {
            std::unique_lock<std::mutex> lock(preparationMutex);
            if (!preparationCv.wait_for(lock, std::chrono::seconds(2), [] { return preparationDone; }))
                Wh_Log(L"[STAGGER] aguardando resolucao de simbolos antes do unload");
        }
        if (preparationThread->joinable()) preparationThread->join();
        delete preparationThread;
        preparationThread = nullptr;
    }
}
static BOOL CALLBACK DetectDirectUi(HWND child, LPARAM data) {
    wchar_t name[64]{};
    if (GetClassNameW(child, name, ARRAYSIZE(name)) && !wcscmp(name, L"DirectUIHWND")) {
        *reinterpret_cast<bool*>(data) = true;
        return FALSE;
    }
    return TRUE;
}
static bool HasDirectUiPayload(HWND view) {
    bool directUi = false;
    EnumChildWindows(view, DetectDirectUi, reinterpret_cast<LPARAM>(&directUi));
    return directUi;
}
static void TrackRemoval(HWND view) {
    if (!Removal::ready.load(std::memory_order_acquire) || !Enabled()) return;
    bool bound=false;
    AcquireSRWLockShared(&ownerLock);
    for(auto& w:Removal::witnesses) if(w.owner==GetCurrentThreadId()&&w.view==view) bound=true;
    ReleaseSRWLockShared(&ownerLock);
    if (!bound && IsExplorerContent(view) && HasDirectUiPayload(view)) Removal::Bind(view);
}
static BOOL CALLBACK BindVisibleView(HWND child, LPARAM) {
    // Abas inativas ficam ocultas; vincula-las so ocuparia slots de witness.
    if (IsWindowVisible(child) && IsExplorerContent(child)) TrackRemoval(child);
    return TRUE;
}
static void BindVisibleViews(HWND root) {
    EnumChildWindows(root, BindVisibleView, 0);
}
// Slot livre com todos os campos no estado inicial, ainda reservado.
static Group* ReserveGroup(HWND view, const AnimationTimeline* timeline) {
    ReclaimExitedOwners();
    for (Group& group : groups) {
        int expected = Free;
        if (!group.state.compare_exchange_strong(expected, Reserved,
                std::memory_order_seq_cst)) continue;
        busy.fetch_add(1, std::memory_order_acq_rel);
        group.count = 0;
        group.ownerHandle = stopping.load(std::memory_order_seq_cst)
            ? nullptr : OpenThread(SYNCHRONIZE, FALSE, GetCurrentThreadId());
        if (!group.ownerHandle) { Release(group); return nullptr; }
        group.owner.store(GetCurrentThreadId(), std::memory_order_relaxed);
        group.action = nullptr;
        group.view = view;
        {
            wchar_t name[32]{};
            group.list = GetClassNameW(view, name, ARRAYSIZE(name)) && !wcscmp(name, L"DirectUIHWND")
                ? view : FindFolderChild(view, L"DirectUIHWND");
        }
        if (timeline) group.timeline = *timeline;
        else group.timeline.Init();
        group.additions = false;
        group.moves = false;
        group.content = false;
        group.cover = 0;
        group.pageMotion = false;
        group.pageOffset = {};
        group.nameBox = group.nativeNameBox = nullptr;
        group.compositionFailureLogged = false;
        group.sequenceEnd = 0;
        group.scheduled = 0;
        group.canceling = false;
        group.repairing = false;
        group.repairPass = 0;
        group.curtain = false;
        group.handoffReady = false;
        group.awaitingHandoff = false;
        group.handoffAt = 0;
        group.pageFallback = nullptr;
        group.contentPainted = false;
        ++group.serial;
        return &group;
    }
    Wh_Log(L"[STAGGER] limite de views simultaneas; mantendo entrance normal");
    return nullptr;
}
// Publica o grupo e cria a acao nativa que o mantem vivo ate o fim previsto.
static bool StartGroup(Group& group, ULONGLONG now, ULONGLONG end, DWORD pause) {
    group.deadlineAt = end;
    int remaining = (int)std::clamp<ULONGLONG>(end > now ? end - now : 1, 1, 8000);
    group.state.store(Busy, std::memory_order_release);
    Action action{sizeof(Action), 0.f, remaining / 1000.f, 0.f, 0, pause, ActionProc, &group};
    group.action = createAction(&action);
    if (group.action) return true;
    DWORD error = GetLastError();
    group.state.store(Reserved, std::memory_order_seq_cst);
    Release(group);
    Wh_Log(L"[STAGGER] CreateAction falhou: %08X", error);
    return false;
}
static Group* Added::Arm(HWND view) {
    Group* group = ReserveGroup(view, nullptr);
    if (!group) return nullptr;
    AcquireSRWLockShared(&g_sLock);
    int totalMs = g_s.duration;
    ReleaseSRWLockShared(&g_sLock);
    const ThemeMotion& add = CurrentThemeMotions().add;
    ULONGLONG now = (ULONGLONG)group->timeline.Now();
    group->additions = true;
    group->frameDriven = true;
    group->useComposition = true;
    group->reveal = group->firstBatch = group->acceptUntil = now;
    group->waitUntil = now + kCollectMs;
    group->growMs = GrowDuration(totalMs);
    // A espera do tema cobre a troca do icone generico pela miniatura.
    group->holdMs = add.startMs ? ThemeTime(add.startMs, totalMs) : 0;
    group->fromScale = add.scale;
    group->spline = add.spline;
    group->collectMs = group->maxDelay = 0;
    ULONGLONG end = group->waitUntil + group->holdMs + group->growMs + 160 + CURTAIN_READY_MS;
    return StartGroup(*group, now, end, 8u) ? group : nullptr;
}
static ULONGLONG Arm(HWND view, ULONGLONG reveal, int totalMs, bool frameDriven = false,
                     const AnimationTimeline* timeline = nullptr,
                     bool composition = false, const POINT* pageOffset = nullptr, int pageMoveMs = 1,
                     ULONGLONG minEnd = 0) {
    if (!view || !IsWindow(view) ||
        GetWindowThreadProcessId(view, nullptr) != GetCurrentThreadId() ||
        stopping.load(std::memory_order_seq_cst) ||
        g_unloading.load(std::memory_order_acquire) || (!pageOffset && !Enabled())) return 0;
    if (!HasDirectUiPayload(view)) {
        return 0;
    }
    BOOL animations = TRUE;
    SystemParametersInfoW(SPI_GETCLIENTAREAANIMATION, 0, &animations, 0);
    if (!animations || !MotionEnabled()) {
        return 0;
    }
    if (!live.load(std::memory_order_acquire)) {
        RequestPreparation();
        return 0;
    }
    // O grupo da pagina coexiste com o staggering ja armado nesta mesma view.
    if (!pageOffset) { CancelView(view); Removal::Bind(view); }
    Group* reserved = ReserveGroup(view, timeline);
    if (!reserved) return 0;
    Group& group = *reserved;
    ULONGLONG now = (ULONGLONG)group.timeline.Now();
    group.reveal = reveal;
    group.collectMs = std::min(100, totalMs / 3);
    group.firstBatch = 0;
    group.waitUntil = std::max(reveal, now) + kFirstBatchWaitMs;
    group.acceptUntil = frameDriven ? 0 : reveal + group.collectMs;
    group.growMs = GrowDuration(totalMs);
    group.holdMs = AddHoldDuration(totalMs);
    const ThemeMotion& add = CurrentThemeMotions().add;
    group.fromScale = add.scale;
    group.spline = pageOffset ? kEntranceSpline : add.spline;
    group.frameDriven = frameDriven;
    group.useComposition = composition;
    group.pageMotion = pageOffset != nullptr;
    group.pageOffset = pageOffset ? *pageOffset : POINT{};
    if (pageOffset) { group.growMs = std::max(1, pageMoveMs); group.holdMs = 0; }
    group.stepMs = 20;
    group.maxDelay = std::min(160, totalMs / 3);
    ULONGLONG end = frameDriven ? group.waitUntil + group.collectMs + 16 + group.holdMs + group.maxDelay + group.growMs
        : std::max(group.reveal, group.acceptUntil + 16) + group.holdMs + group.maxDelay + group.growMs;
    if (composition) end += 64 + CURTAIN_READY_MS; // curva, cortina e cleanup
    // A pagina aguarda o staggering da mesma view para devolver sob a mesma cortina.
    if (pageOffset) end = std::max(group.waitUntil + group.growMs + 96 + CURTAIN_READY_MS, minEnd);
    return StartGroup(group, now, end, frameDriven ? 50u : 8u) ? end : 0;
}
// Troca de tamanho dos icones, de modo de exibicao, Atualizar, ordenar ou agrupar, com a ContentThemeTransition
// do WinUI: a lista inteira sai e entra como uma pagina so.
namespace Content {
// O layout da troca reposiciona a barra: isso nao e uma rolagem do usuario.
static bool Settling() {
    if (applying) return true;
    if (!busy.load(std::memory_order_acquire)) return false;
    for (Group& group : groups)
        if (Owned(group) && group.content && !group.canceling && !group.repairing &&
            !(group.count && group.members[0].composition && group.members[0].composition->curveStart)) return true;
    return false;
}
#ifdef _WIN64
constexpr DWORD kModeOrSize = 3; // os outros bits (ordem, colunas, grupos) nao sao animados
constexpr ULONGLONG kBurstMs = 400; // trocas em sequencia: so a primeira anima
constexpr int kPaintWaitMs = 400;
constexpr int kOffsetDip = 28; // ContentThemeTransition::VerticalOffset
static thread_local HWND lastView;
static thread_local ULONGLONG lastAt;
static HWND ViewOf(void* itemsView) {
    HWND view = getHwnd ? getHwnd(itemsView) : nullptr;
    while (view && !IsExplorerContent(view)) {
        view = GetAncestor(view, GA_PARENT);
        if (view == GetDesktopWindow()) return nullptr;
    }
    return view;
}
// Ctrl+roda da varios passos seguidos: cada um cortaria a saida do anterior, piscando.
// Os atalhos de modo usam Ctrl+Shift.
static bool WheelZoom() {
    return GetKeyState(VK_CONTROL) < 0 && GetKeyState(VK_SHIFT) >= 0;
}
static bool CanAnimate(HWND view, bool replacesEntrance) {
    if (!IsWindowVisible(view) || GetForegroundWindow() != GetAncestor(view, GA_ROOT) ||
        !MotionEnabled() || !HasDirectUiPayload(view)) return false;
    BOOL animations = TRUE;
    SystemParametersInfoW(SPI_GETCLIENTAREAANIMATION, 0, &animations, 0);
    if (!animations) return false;
    if (replacesEntrance && EntranceVisible(view)) return true;
    std::lock_guard<std::mutex> lock(g_animMtx);
    return !g_animating.count(view); // a entrada da pasta ja cobre a troca
}
static void Arm(HWND view, uint64_t cover) {
    Group* group = ReserveGroup(view, nullptr);
    if (!group) { if (cover) LowerCurtain(view, cover); return; }
    AcquireSRWLockShared(&g_sLock);
    int totalMs = g_s.duration;
    ReleaseSRWLockShared(&g_sLock);
    const ThemeMotions& theme = CurrentThemeMotions();
    UINT dpi = GetDpiForWindow(view);
    ULONGLONG now = (ULONGLONG)group->timeline.Now();
    group->content = group->pageMotion = group->frameDriven = group->useComposition = true;
    group->cover = cover;
    group->pageOffset = {0, MulDiv(kOffsetDip, dpi ? dpi : USER_DEFAULT_SCREEN_DPI, USER_DEFAULT_SCREEN_DPI)};
    group->spline = theme.incoming.spline;
    group->growMs = ThemeTime(theme.incoming.durationMs, totalMs);
    group->holdMs = theme.incoming.fadeStartMs ? ThemeTime(theme.incoming.fadeStartMs, totalMs) : 0;
    group->fadeMs = ThemeTime(theme.incoming.fadeMs, totalMs);
    group->coverMs = ThemeTime(theme.outgoing.durationMs, totalMs);
    group->reveal = group->firstBatch = group->acceptUntil = now;
    group->waitUntil = now + kPaintWaitMs;
    int moveMs = std::max(group->growMs, group->holdMs + group->fadeMs);
    StartGroup(*group, now, group->waitUntil + moveMs + 160 + CURTAIN_READY_MS, 8u);
}
static HWND EligibleView(void* itemsView) {
    if (inPaint || applying || !live.load(std::memory_order_acquire) ||
        stopping.load(std::memory_order_acquire) || g_unloading.load(std::memory_order_acquire)) return nullptr;
    return ViewOf(itemsView);
}
static bool Running(HWND view) {
    for (Group& group : groups)
        if (Owned(group) && group.view == view && group.content && !group.canceling && !group.repairing) return true;
    return false;
}
// change refaz o layout da lista; so a primeira troca de uma sequencia anima.
// sameItems: Atualizar repetido traz a mesma lista, entao a transicao em andamento segue.
// Ele esvazia a lista: no meio da entrada da pasta, toma o lugar dela.
template <typename Change>
static void Replace(HWND view, bool allowed, bool sameItems, PCWSTR reason, Change&& change) {
    ULONGLONG now = GetTickCount64();
    // Clicar de novo na pasta aberta e uma navegacao, que ja encerrou a transicao anterior.
    bool burst = lastView == view && now - lastAt < kBurstMs && (!sameItems || Running(view));
    bool animate = allowed && !burst && CanAnimate(view, sameItems);
    lastView = view;
    ULONGLONG readyAt = 0;
    uint64_t cover = 0;
    // Menu ainda aberto sobre a view: sem copia do antigo, so a entrada.
    if (animate) RaiseCurtain(view, readyAt, cover, nullptr, true);
    if (animate && sameItems) {
        FinishEntrance(view);
        DropOverlay(GetAncestor(view, GA_ROOT)); // copia da navegacao: a pasta e a mesma
    }
    if (animate || (burst && !sameItems)) CancelView(view);
    if (burst && !sameItems) DropCurtain(view);
    applying = true;
    change();
    applying = false;
    lastAt = GetTickCount64();
    if (animate) Arm(view, cover);
    Wh_Log(L"[CONTENT] %s animado=%d copia=%d layout=%llu ms", reason, animate, cover != 0, lastAt - now);
}
static void STAGGER_MEMBER ViewSettingsHook(void* itemsView, DWORD flags) {
    HWND view = (flags & kModeOrSize) && !(flags & ~kModeOrSize) ? EligibleView(itemsView) : nullptr;
    if (!view) { originalViewSettings(itemsView, flags); return; }
    Replace(view, !WheelZoom(), false, L"exibicao", [&] { originalViewSettings(itemsView, flags); });
}
// Atualizar (F5, menu ou barra de enderecos), ordenar e agrupar trocam a colecao da view
// ja aberta; ao navegar, a view nova ainda esta oculta ou com a propria entrada em andamento.
static HRESULT STAGGER_MEMBER ResetRootHook(void* itemsView, void* root, void* collection) {
    HWND view = EligibleView(itemsView);
    if (!view || !IsWindowVisible(view)) return originalResetRoot(itemsView, root, collection);
    HRESULT hr = S_OK;
    Replace(view, true, true, L"atualizar", [&] { hr = originalResetRoot(itemsView, root, collection); });
    return hr;
}
#endif
} // namespace Content
static void BeforeUninit() {
    StopPreparation();
    stopping.store(true, std::memory_order_seq_cst);
    // CancelView na subclass restaura os elementos no owner. O scanner so
    // libera threads encerrados; callbacks remanescentes precisam drenar.
    for (;;) {
        ReclaimExitedOwners();
        Removal::Reclaim();
        bool active = Removal::Active();
        for (Group& group : groups)
            active = active || group.state.load(std::memory_order_seq_cst) != Free;
        if (!active) break;
        Sleep(8);
    }
}
static void Uninit() {
    {
        std::lock_guard<std::mutex> lock(layerTextBufferMutex);
        DestroyLayerTextBuffer(layerTextBuffer);
    }
    Follow::Uninit();
    Removal::Uninit();
    if (duiModule && FreeLibrary(duiModule)) duiModule = nullptr;
    if (duserModule && FreeLibrary(duserModule)) duserModule = nullptr;
    if (itemModule && FreeLibrary(itemModule)) itemModule = nullptr;
    nativeItemVtable = nativeHeaderVtable = nullptr;
}
#undef STAGGER_MEMBER
} // namespace ItemStagger

// Alpha fade helpers (CPU — usado quando DComp nao disponivel)
//
// Aplicado apenas ao conteudo do Explorer (IsExplorerContent), nao a nav
// pane nem as prop pages -- esses dois tem comportamentos de background
// GDI e clip de layout que interagem mal com WS_EX_LAYERED.
//
// WS_EX_LAYERED em janela filha (Windows 8+) nao afeta o backdrop DWM da
// raiz quando o backdrop e Mica/Acrylic nativo. No entanto, mods que
// estendem o backdrop via DwmExtendFrameIntoClientArea ou DwmSetWindowAttribute
// aplicam o efeito no nivel do swap chain da raiz -- o DWM compoe a filha
// layered sobre o background cru do parent (preto antes do efeito ser
// aplicado), resultando no flash preto que o aviso do setting descreve.
// -----------------------------------------------

static void BeginFade(HWND hwnd) {
    LONG_PTR ex = GetWindowLongPtrW(hwnd, GWL_EXSTYLE);
    SetWindowLongPtrW(hwnd, GWL_EXSTYLE, ex | WS_EX_LAYERED);
    // alpha=1: forca o DWM a inicializar a superficie de composicao antes
    // do primeiro frame visivel, eliminando o flash de "nao composto -> composto".
    // Visualmente indistinguivel de 0.
    SetLayeredWindowAttributes(hwnd, 0, 1, LWA_ALPHA);
}

static void SetAlpha(HWND hwnd, BYTE alpha) {
    SetLayeredWindowAttributes(hwnd, 0, alpha, LWA_ALPHA);
}

static void EndFade(HWND hwnd) {
    if (!IsWindow(hwnd)) return;
    SetLayeredWindowAttributes(hwnd, 0, 255, LWA_ALPHA);
    LONG_PTR ex = GetWindowLongPtrW(hwnd, GWL_EXSTYLE);
    SetWindowLongPtrW(hwnd, GWL_EXSTYLE, ex & ~WS_EX_LAYERED);
    // Forcar repaint para o DWM recompor sem o flag layered.
    RedrawWindow(hwnd, nullptr, nullptr, RDW_INVALIDATE | RDW_UPDATENOW);
}

// -----------------------------------------------
// Frames de slide aplicados no thread proprietario da view
// -----------------------------------------------

struct AnimInfo {
    AnimAxis axis;
    bool isPropPage;
    bool useFade;
    bool useDCompFade;
    int buttonRowTop;
    TransitionType transition;
    bool nativePage = false;
};

static constexpr UINT_PTR SLIDE_SUBCLASS_ID = 0xFECC;
static std::atomic<UINT_PTR> g_slideGeneration{1};

struct CompositorClock {
    using WaitFn = CompositorClockWaitFn;
    enum class Result { Frame, Canceled, Fallback };
    HANDLE wake = nullptr;
    WaitFn wait = nullptr;
    CompositorClock() = default;
    CompositorClock(const CompositorClock&) = delete;
    CompositorClock& operator=(const CompositorClock&) = delete;
    ~CompositorClock() {
        if (wake) CloseHandle(wake);
    }
    // Ate o dcomp.dll do init thread ficar pronto, o worker usa o fallback temporizado.
    void Init() {
        wake = CreateEventW(nullptr, TRUE, FALSE, nullptr);
        if (wake) wait = g_compositorClockWait.load(std::memory_order_acquire);
    }
    void Cancel() { if (wake) SetEvent(wake); }
    Result Wait(DWORD timeoutMs) const {
        if (!wait || !wake) return Result::Fallback;
        // DOCUMENTED EXCEPTION: espera do compositor somente no worker,
        // limitada e cancelavel. Nao usa DwmFlush nem bloqueia o owner DUI.
        DWORD status = wait(1, &wake, timeoutMs);
        if (WaitForSingleObject(wake, 0) == WAIT_OBJECT_0) return Result::Canceled;
        if (status == WAIT_OBJECT_0 || status == WAIT_OBJECT_0 + 1 || status == WAIT_TIMEOUT)
            return Result::Frame;
        // Display desligado/ocluido pode retornar imediatamente: usar o
        // fallback temporizado para nao criar um loop ocupado.
        return Result::Fallback;
    }
};
static std::chrono::steady_clock::time_point NextFrameDeadline(
    std::chrono::steady_clock::time_point previous,
    std::chrono::steady_clock::time_point now, long long frameUs) {
    auto step = std::chrono::microseconds(std::max(1LL, frameUs));
    auto next = previous + step;
    if (next <= now) next += step * ((now - next) / step + 1);
    return next;
}

struct SlideAnimation {
    HWND hwnd = nullptr;
    HWND inputHost = nullptr;
    HWND parent = nullptr;
    UINT_PTR generation = 0;
    AnimInfo info{};
    Settings settings{};
    POINT base{};
    POINT offset{};
    POINT initialOffset{};
    HRGN originalRegion = nullptr;
    ULONGLONG startAt = 0;
    // startAt e imutavel para o worker; os inicios efetivos pertencem ao owner.
    double effectiveStartAt = 0., moveStartAt = 0.;
    double preparationDeadline = 0.;
    int holdMs = 0;
    int moveMs = 0;
    int totalMs = 0;
    bool started = false;
    bool moveStarted = false;
    bool staggerPending = false;
    bool windowOpening = false;
    bool positioned = false;
    bool applying = false;
    bool finishing = false;
    bool accelerated = false; // clique/tecla: grupos concluindo rapido, slide segue
    bool revealed = false;
    int lastClipH = -1;
    long long frameUs = 16667;
    CompositorClock clock;
    AnimationTimeline timeline;
    std::atomic<bool> stop{false};
    std::atomic<bool> frameQueued{false};
    // DOCUMENTED EXCEPTION: o CRT pode destruir g_slides sem unload no exit.
    // Nao destruir um thread joinable nesse caminho; o SO recupera o objeto.
    // FinishSlide sempre faz join/delete no fim normal, cancelamento e unload.
    std::thread* worker = nullptr;

    ~SlideAnimation() {
        if (originalRegion) DeleteObject(originalRegion);
    }
};

static std::shared_ptr<SlideAnimation> FindSlide(HWND hwnd) {
    std::lock_guard<std::mutex> lk(g_animMtx);
    auto it = g_slides.find(hwnd);
    return it != g_slides.end() ? it->second : nullptr;
}

// A rolagem move o conteudo sob camadas que nao recebem o clip do viewport:
// devolver as camadas desta thread. Uma cortina parada ficaria por cima do
// conteudo em movimento e sai; a que acompanha a rolagem continua cobrindo.
static void HandleContentScroll() {
    if (g_unloading.load(std::memory_order_acquire)) return;
    HWND views[16], curtains[8];
    int curtainCount = CurtainViews(GetCurrentThreadId(), curtains, 8);
    for (int i = 0; i < curtainCount; ++i)
        if (!ItemStagger::Follow::Follows(curtains[i])) DropOverlay(curtains[i]);
    int count = ItemStagger::ScrollViews(views, 16);
    for (int i = 0; i < count; ++i) ItemStagger::ScrollHandoff(views[i]);
}

static LRESULT CALLBACK SlideSubclassProc(
    HWND, UINT, WPARAM, LPARAM, UINT_PTR, DWORD_PTR);
static LRESULT CALLBACK PageInputSubclassProc(
    HWND, UINT, WPARAM, LPARAM, UINT_PTR, DWORD_PTR);

static void RestoreSlideRegion(const std::shared_ptr<SlideAnimation>& s) {
    // Preservar o original: cada SetWindowRgn recebe uma copia transferivel.
    HRGN copy = nullptr;
    if (s->originalRegion) {
        copy = CreateRectRgn(0, 0, 0, 0);
        if (!copy) return;
        if (CombineRgn(copy, s->originalRegion, nullptr, RGN_COPY) == ERROR) {
            DeleteObject(copy);
            return;
        }
    }
    if (!SetWindowRgn(s->hwnd, copy, TRUE) && copy)
        DeleteObject(copy);
}

static void FinishSlide(const std::shared_ptr<SlideAnimation>& s,
                        bool restore = true) {
    if (s->finishing) return;
    s->finishing = true;
    {
        // Sob o mutex do worker: entre o teste do predicado e o sono a
        // notificacao se perderia, e o join esperaria o timeout inteiro.
        std::lock_guard<std::mutex> lk(g_sleepMtx);
        s->stop.store(true, std::memory_order_release);
    }
    s->clock.Cancel();
    g_sleepCv.notify_all();
    // O worker apenas posta frames: pode ser aguardado sem depender da UI.
    if (s->worker && s->worker->joinable()) s->worker->join();
    delete s->worker;
    s->worker = nullptr;
    if (s->inputHost) RemoveWindowSubclass(s->inputHost, PageInputSubclassProc, SLIDE_SUBCLASS_ID);
    s->inputHost = nullptr;
    ItemStagger::CancelView(s->hwnd);
    if (restore && IsWindow(s->hwnd)) {
        if (GetParent(s->hwnd) == s->parent &&
            (s->offset.x || s->offset.y)) {
            s->applying = true;
            SetWindowPos(s->hwnd, nullptr, s->base.x, s->base.y, 0, 0,
                         SWP_NOSIZE | SWP_NOZORDER | SWP_NOACTIVATE);
            s->applying = false;
        }
        RestoreSlideRegion(s);
        if (s->info.useFade && !s->info.useDCompFade)
            EndFade(s->hwnd);
    }
    RemoveWindowSubclass(s->hwnd, SlideSubclassProc, SLIDE_SUBCLASS_ID);
    {
        std::lock_guard<std::mutex> lk(g_animMtx);
        auto it = g_slides.find(s->hwnd);
        if (it != g_slides.end() && it->second == s) {
            g_slides.erase(it);
            g_animating.erase(s->hwnd);
        }
    }
    g_animDoneCv.notify_all();
}

#ifdef _WIN64
// Entrada DirectUI que ja mostra a pasta nova; antes do inicio a view esta oculta.
static bool EntranceVisible(HWND view) {
    auto s = FindSlide(view);
    return s && s->started && s->info.nativePage && !s->finishing;
}
static void FinishEntrance(HWND view) {
    if (auto s = FindSlide(view)) FinishSlide(s);
}
#endif

// Roda ou barra sobre a pagina: a rolagem devolve as camadas sob a cortina que
// acompanha o conteudo. Antes do inicio ainda nao ha camadas e a pagina aparece.
static void ScrollSlide(const std::shared_ptr<SlideAnimation>& s) {
    if (!s->started || !s->info.nativePage) FinishSlide(s);
    else ItemStagger::ScrollHandoff(s->hwnd);
}

static LRESULT CALLBACK PageInputSubclassProc(
    HWND hwnd, UINT msg, WPARAM wp, LPARAM lp, UINT_PTR, DWORD_PTR view) {
    auto s = FindSlide(reinterpret_cast<HWND>(view));
    // Layout e hover fazem parte da abertura normal. Cancelar aqui tambem
    // descartaria o staggering antes de seu primeiro frame.
    bool interrupt = msg == WM_LBUTTONDOWN || msg == WM_RBUTTONDOWN || msg == WM_MBUTTONDOWN ||
        msg == WM_XBUTTONDOWN || msg == WM_KEYDOWN || msg == WM_SYSKEYDOWN || msg == WM_CONTEXTMENU;
    bool scroll = msg == WM_MOUSEWHEEL || msg == WM_MOUSEHWHEEL || msg == WM_VSCROLL || msg == WM_HSCROLL;
    // Clique e tecla concluem as camadas rapido; a rolagem as devolve sob a cortina.
    if (s && interrupt && (s->accelerated || ItemStagger::Accelerate(s->hwnd))) {
        s->accelerated = true;
    } else if (s && scroll) {
        ScrollSlide(s);
    } else if (s && (interrupt || msg == WM_NCDESTROY || (msg == WM_SHOWWINDOW && !wp))) {
        FinishSlide(s);
    }
    if (msg == WM_NCDESTROY) RemoveWindowSubclass(hwnd, PageInputSubclassProc, SLIDE_SUBCLASS_ID);
    return DefSubclassProc(hwnd, msg, wp, lp);
}

static void ApplySlideFrame(const std::shared_ptr<SlideAnimation>& s) {
    if (g_unloading.load(std::memory_order_acquire) ||
        GetParent(s->hwnd) != s->parent || !IsWindowVisible(s->hwnd)) {
        FinishSlide(s);
        return;
    }
    double now = s->timeline.Now();
    if (now < s->startAt) return;
    if (!s->started && s->settings.stagger && !s->info.isPropPage)
        ItemStagger::Removal::CancelView(s->hwnd);
    if (s->settings.stagger && !s->info.isPropPage) ItemStagger::TrackRemoval(s->hwnd);
    if (!s->started && s->staggerPending && !ItemStagger::live.load(std::memory_order_acquire)) {
        bool available = ItemStagger::preparationRunning.load(std::memory_order_acquire) &&
            !ItemStagger::preparationFailed.load(std::memory_order_acquire) && ItemStagger::Enabled();
        if (available && now < s->preparationDeadline) return;
        s->staggerPending = false;
    }
    if (!s->started && s->info.nativePage && s->settings.motion &&
        !ItemStagger::live.load(std::memory_order_acquire) &&
        ItemStagger::preparationRunning.load(std::memory_order_acquire) &&
        !ItemStagger::preparationFailed.load(std::memory_order_acquire) && now < s->preparationDeadline) return;
    if (!s->started) {
        s->started = true;
        s->effectiveStartAt = s->info.isPropPage ? double(s->startAt) : now;
        ULONGLONG staggerEnd = 0;
        if (s->staggerPending) {
            s->staggerPending = false;
            staggerEnd = ItemStagger::Arm(s->hwnd, (ULONGLONG)now + s->holdMs, s->totalMs, true,
                &s->timeline, true);
        }
        if (s->info.nativePage) {
            ItemStagger::Arm(s->hwnd, (ULONGLONG)now + s->holdMs,
                s->totalMs, true, &s->timeline, true, &s->initialOffset, s->moveMs, staggerEnd);
        }
        ItemStagger::RebasePending(s->hwnd, (ULONGLONG)s->effectiveStartAt + s->holdMs);
        bool navEntrance = !s->info.isPropPage &&
            s->info.axis == AnimAxis::Horizontal &&
            s->info.transition == TransitionType::Entrance &&
            s->settings.animateNavPane;
        if (!s->info.isPropPage &&
            s->info.transition == TransitionType::Entrance &&
            (s->info.useFade || s->info.useDCompFade || navEntrance) &&
            s->settings.alphaFade &&
            g_dcDevice.load(std::memory_order_acquire)) {
            if (s->info.useFade && !s->info.useDCompFade)
                EndFade(s->hwnd);
            s->info.useFade = false;
            s->info.useDCompFade = true;
            // O painel tem um target proprio; o target da pasta continua no
            // CabinetWClass. Nenhum deles substitui o overlay do outro.
            HWND root = navEntrance ? s->hwnd : GetAncestor(s->hwnd, GA_ROOT);
            // Janela recem-aberta nao tem conteudo antigo: a copia pegaria o que esta
            // atras dela ou a janela ainda sem pintura (preto).
            if (!s->windowOpening && !HasDCompFade(root)) {
                CapturedFrame frame;
                if (CaptureContentFrame(s->hwnd, root, frame)) {
                    int hold = std::min(s->totalMs - 1,
                                        s->holdMs + ENTRANCE_DCOMP_HOLD_MS);
                    int fade = CalcFadeDuration(s->totalMs);
                    if (!StartDCompFade(root, frame, fade,
                                        hold, true))
                        Wh_Log(L"[DComp] fade de entrada falhou root=%p", root);
                }
            }
        }
    }

    ItemStagger::FrameView(s->hwnd, now);
    double elapsed = now - s->effectiveStartAt;
    bool reveal = elapsed >= s->holdMs;
    if (!s->info.isPropPage && reveal) {
        // A regiao sera liberada ainda na posicao inicial, para o primeiro
        // paint inscrever os itens sem mostrar seu tamanho nativo por um frame.
        if (!s->moveStarted && !ItemStagger::WaitingForItems(s->hwnd, now)) {
            s->moveStarted = true;
            s->moveStartAt = now;
        }
        elapsed = s->holdMs + (s->moveStarted ? now - s->moveStartAt : 0.);
    }
    // WinUI: keyframes em 0/150/450 ms; configuracoes escalam a timeline.
    double t = std::clamp((elapsed - s->holdMs) / s->moveMs, 0.0, 1.0);
    double remaining = 1.0 - WinUIEntranceEase(t);
    POINT offset = {
        (LONG)std::lround(s->initialOffset.x * remaining),
        (LONG)std::lround(s->initialOffset.y * remaining)
    };
    if (!s->info.nativePage && (!s->positioned || offset.x != s->offset.x || offset.y != s->offset.y)) {
        s->positioned = true;
        s->offset = offset;
        s->applying = true;
        BOOL moved = SetWindowPos(
            s->hwnd, nullptr, s->base.x + offset.x, s->base.y + offset.y,
            0, 0, SWP_NOSIZE | SWP_NOZORDER | SWP_NOACTIVATE);
        s->applying = false;
        if (!moved) {
            FinishSlide(s);
            return;
        }
    }

    // A view nova permanece oculta durante a fase de saida de 150 ms.
    if (reveal) {
        if (!s->revealed) {
            RestoreSlideRegion(s);
            s->revealed = true;
        }
        if (s->info.buttonRowTop >= 0) {
            RECT rc{};
            if (GetClientRect(s->hwnd, &rc)) {
                int visible = s->info.buttonRowTop - s->base.y - s->offset.y;
                int clipH = std::clamp(visible, 0, (int)rc.bottom);
                if (clipH != s->lastClipH) {
                    s->lastClipH = clipH;
                    RestoreSlideRegion(s);
                    HRGN clip = CreateRectRgn(0, 0, rc.right, clipH);
                    if (clip && s->originalRegion)
                        CombineRgn(clip, clip, s->originalRegion, RGN_AND);
                    if (clip && !SetWindowRgn(s->hwnd, clip, TRUE))
                        DeleteObject(clip);
                }
            }
        }
    }

    if (s->info.useFade && !s->info.useDCompFade) {
        double fadeT = std::clamp(
            (elapsed - s->holdMs) / CalcFadeDuration(s->totalMs), 0.0, 1.0);
        SetAlpha(s->hwnd, (BYTE)std::clamp(
            (int)std::lround(WinUIEntranceEase(fadeT) * 255.0), 1, 255));
    }
    if (elapsed >= s->totalMs && !ItemStagger::ActiveView(s->hwnd))
        FinishSlide(s);
}

static LRESULT CALLBACK SlideSubclassProc(
    HWND hwnd, UINT msg, WPARAM wp, LPARAM lp, UINT_PTR, DWORD_PTR generation) {
    auto s = FindSlide(hwnd);
    if (!s || s->generation != generation)
        return DefSubclassProc(hwnd, msg, wp, lp);

    if (msg == WM_WH_ANIMATION_FRAME) {
        if (wp != generation) return 0;
        s->frameQueued.store(false, std::memory_order_release);
        ApplySlideFrame(s);
        return 0;
    }
    if (msg == WM_WH_REMOVE_SUBCLASS) {
        FinishSlide(s);
        return 0;
    }
    if (msg == WM_NCDESTROY) {
        FinishSlide(s, false);
    } else if (s->info.nativePage &&
        (msg == WM_LBUTTONDOWN || msg == WM_RBUTTONDOWN || msg == WM_MBUTTONDOWN ||
         msg == WM_KEYDOWN || msg == WM_MOUSEWHEEL || msg == WM_MOUSEHWHEEL)) {
        bool wheel = msg == WM_MOUSEWHEEL || msg == WM_MOUSEHWHEEL;
        // A transformacao e somente visual: devolver a superficie nativa
        // antes de interagir, sem deslocar hit targets. Layout fica nativo.
        // Clique e tecla concluem as camadas rapido em vez de cortar no meio.
        if (wheel) ScrollSlide(s);
        else if (s->accelerated || ItemStagger::Accelerate(s->hwnd)) s->accelerated = true;
        else FinishSlide(s);
    } else if (msg == WM_WINDOWPOSCHANGING && s->applying) {
        // Consumir so a chamada propria; um layout reentrante continua nativo.
        s->applying = false;
    } else if (msg == WM_WINDOWPOSCHANGING && !s->finishing) {
        auto pos = reinterpret_cast<WINDOWPOS*>(lp);
        if (pos->flags & SWP_HIDEWINDOW) {
            FinishSlide(s);
        } else if (!s->info.nativePage && !(pos->flags & SWP_NOMOVE)) {
            // O layout nativo fornece o novo destino; o offset e temporario.
            // Um reposicionamento para a posicao atual nao acumula o offset.
            if (pos->x != s->base.x + s->offset.x ||
                pos->y != s->base.y + s->offset.y)
                s->base = {pos->x, pos->y};
            pos->x = s->base.x + s->offset.x;
            pos->y = s->base.y + s->offset.y;
        }
    }
    return DefSubclassProc(hwnd, msg, wp, lp);
}

static bool PrepareSlide(HWND hwnd, AnimInfo info) {
    DWORD ownerThread = GetWindowThreadProcessId(hwnd, nullptr);
    if (ownerThread != GetCurrentThreadId() ||
        !(GetWindowLongPtrW(hwnd, GWL_STYLE) & WS_CHILD)) {
        Wh_Log(L"[ANIM] view ignorada hwnd=%p owner=%lu caller=%lu", hwnd,
               ownerThread, GetCurrentThreadId());
        return false;
    }
    auto s = std::make_shared<SlideAnimation>();
    s->timeline.Init();
    s->hwnd = hwnd;
    s->parent = GetParent(hwnd);
    s->generation = g_slideGeneration.fetch_add(1, std::memory_order_relaxed);
    s->info = info;
    AcquireSRWLockShared(&g_sLock);
    s->settings = g_s;
    ReleaseSRWLockShared(&g_sLock);

    RECT rect{};
    if (!s->parent || !GetWindowRect(hwnd, &rect)) return false;
    MapWindowPoints(nullptr, s->parent, reinterpret_cast<POINT*>(&rect), 2);
    s->base = {rect.left, rect.top};
    UINT dpi = GetDpiForWindow(hwnd);
    s->clock.Init();
    MONITORINFOEXW monitor{};
    monitor.cbSize = sizeof(monitor);
    if (GetMonitorInfoW(MonitorFromWindow(hwnd, MONITOR_DEFAULTTONEAREST), &monitor)) {
        DEVMODEW mode{};
        mode.dmSize = sizeof(mode);
        if (EnumDisplaySettingsW(monitor.szDevice, ENUM_CURRENT_SETTINGS, &mode) &&
            mode.dmDisplayFrequency >= 24)
            s->frameUs = 1000000LL / mode.dmDisplayFrequency;
    }
    int offset = (int)std::lround(SlideDistance(s->settings.distance,
        info.transition == TransitionType::SlideForward ? kSlideForwardDips :
        info.transition == TransitionType::SlideBack ? kSlideBackDips : kEntranceDips, dpi));
    if (info.axis == AnimAxis::Horizontal)
        s->initialOffset.x = info.transition == TransitionType::SlideForward
            ? offset : -offset;
    else
        s->initialOffset.y = s->settings.reverseDirection && !info.isPropPage
            ? -offset : offset;

    s->totalMs = s->settings.duration;
    s->holdMs = s->totalMs / 3;
    s->moveMs = std::max(1, s->totalMs - s->holdMs);
    s->startAt = info.isPropPage ? (ULONGLONG)s->timeline.Now() : GetBatchStartAt(
        GetAncestor(hwnd, GA_ROOT), &s->windowOpening);
    if (info.axis == AnimAxis::Horizontal &&
        info.transition == TransitionType::Entrance)
        s->startAt += 16;

    s->originalRegion = CreateRectRgn(0, 0, 0, 0);
    if (s->originalRegion && GetWindowRgn(hwnd, s->originalRegion) == ERROR) {
        DeleteObject(s->originalRegion);
        s->originalRegion = nullptr;
    }
    {
        std::lock_guard<std::mutex> lk(g_animMtx);
        if (g_unloading.load(std::memory_order_acquire) ||
            g_animating.count(hwnd))
            return false;
        g_animating.insert(hwnd);
        g_slides.emplace(hwnd, s);
    }
    if (!SetWindowSubclass(hwnd, SlideSubclassProc, SLIDE_SUBCLASS_ID,
                           s->generation)) {
        std::lock_guard<std::mutex> lk(g_animMtx);
        g_animating.erase(hwnd);
        g_slides.erase(hwnd);
        return false;
    }
    if (info.useFade && !info.useDCompFade)
        BeginFade(hwnd);
    HideViaRgn(hwnd);
    s->preparationDeadline = std::max(double(s->startAt), s->timeline.Now()) + ItemStagger::kPreparationWaitMs;
    if (info.nativePage) {
        ItemStagger::RequestPreparation();
        HWND host = FindFolderChild(hwnd, L"DirectUIHWND");
        if (host && SetWindowSubclass(host, PageInputSubclassProc, SLIDE_SUBCLASS_ID,
            reinterpret_cast<DWORD_PTR>(hwnd))) s->inputHost = host;
        else { FinishSlide(s); return false; }
    }
    if (s->settings.stagger && s->settings.motion && !info.isPropPage &&
        info.axis == AnimAxis::Vertical && info.transition == TransitionType::Entrance) {
        s->staggerPending = ItemStagger::HasDirectUiPayload(hwnd);
        s->preparationDeadline = std::max(double(s->startAt), s->timeline.Now()) + ItemStagger::kPreparationWaitMs;
        if (s->staggerPending) {
            BOOL animations = TRUE;
            SystemParametersInfoW(SPI_GETCLIENTAREAANIMATION, 0, &animations, 0);
            s->staggerPending = animations != FALSE;
            if (s->staggerPending) ItemStagger::RequestPreparation();
        }
    }
    return true;
}

// Consulta g_pendingNav para o root desta janela e consome a entrada.
// Retorna Entrance se nao houver pendencia ou se pageTransitions esta
// desativado. Chamada sempre no thread da UI do Explorer.
static TransitionType ConsumePendingTransition(HWND hwnd) {
    HWND root = GetAncestor(hwnd, GA_ROOT);
    if (!root)
        return TransitionType::Entrance;

    std::lock_guard<std::mutex> lk(g_pendingMtx);
    auto it = g_pendingNav.find(root);
    if (it == g_pendingNav.end())
        return TransitionType::Entrance;

    TransitionType type = it->second.type;
    ULONGLONG      ts   = it->second.timestamp;
    ULONGLONG      age  = GetTickCount64() - ts;

    if (age > PENDING_EXPIRE_MS) {
        g_pendingNav.erase(it);
        return TransitionType::Entrance;
    }

    if (it->second.consumed)
        return TransitionType::Entrance;

    // Manter direcionais brevemente apos o consumo. O Explorer pode chamar
    // BrowseObject de novo com um PIDL absoluto durante a mesma navegacao.
    if (type == TransitionType::SlideBack ||
        type == TransitionType::SlideForward) {
        it->second.consumed = true;
    } else {
        g_pendingNav.erase(it);
    }

    return type;
}

static bool Classify(HWND hwnd, AnimInfo& info) {
    // Snapshot dos flags relevantes sob lock compartilhado para evitar
    // data race com LoadSettings (chamado do thread do Windhawk).
    bool alphaFade, animateNavPane, animatePropertyPages, pageTransitions, propPageTransitions;
    AcquireSRWLockShared(&g_sLock);
    alphaFade            = g_s.alphaFade;
    animateNavPane       = g_s.animateNavPane;
    animatePropertyPages = g_s.animatePropertyPages;
    pageTransitions      = g_s.pageTransitions;
    propPageTransitions  = g_s.propPageTransitions;
    ReleaseSRWLockShared(&g_sLock);

    if (IsExplorerContent(hwnd) || IsFolderIsland(hwnd)) {
        if (ResolveAnimationTarget(hwnd) != hwnd) return false;
        TransitionType transition = ConsumePendingTransition(hwnd);
        if (!pageTransitions)
            transition = TransitionType::Entrance;

        bool dcompReady =
            g_dcDevice.load(std::memory_order_acquire) != nullptr;
        // Basear o caminho no device. Uma aba nova pode nao ter
        // frame capturado; usar WS_EX_LAYERED nesse caso deixa ItemsView vazio.
        bool useDCompFade = dcompReady && alphaFade;
        bool nativePage = !IsFolderIsland(hwnd) && ItemStagger::HasDirectUiPayload(hwnd);
        bool useCpuFade = !useDCompFade && alphaFade && !nativePage && !IsFolderIsland(hwnd);

        AnimAxis axis = AnimAxis::Vertical;
        if (transition == TransitionType::SlideBack   ||
            transition == TransitionType::SlideForward)
            axis = AnimAxis::Horizontal;

        info = {axis, false, useCpuFade, useDCompFade, -1, transition};
        info.nativePage = nativePage;
        return true;
    }
    if (IsNavPaneContent(hwnd, animateNavPane)) {
        info = {AnimAxis::Horizontal, false, false, false, -1, TransitionType::Entrance};
        return true;
    }
    if (IsPropertyPage(hwnd, animatePropertyPages)) {
        int  buttonRowTop = -1;
        HWND parent       = GetParent(hwnd);
        HWND hTab         = nullptr;
        TransitionType transition = TransitionType::Entrance;

        if (propPageTransitions && parent) {
            // Fast path: PropertySheet ja subclassado -- ler hTab, buttonRowTop
            // e pendingOldIndex do cache sem enumeracao de filhos.
            // Cobre a grande maioria das trocas de aba apos a primeira abertura.
            std::unique_lock<std::mutex> lk(g_propSheetMtx);
            auto it = g_propSheets.find(parent);
            if (it != g_propSheets.end()) {
                hTab         = it->second.hTab;
                buttonRowTop = it->second.buttonRowTop;
                int oldIdx   = it->second.pendingOldIndex;
                it->second.pendingOldIndex = -1; // consumir: uma transicao por show
                lk.unlock();
                if (oldIdx >= 0 && hTab) {
                    int newIdx = TabCtrl_GetCurSel(hTab);
                    transition = (newIdx > oldIdx) ? TransitionType::SlideForward
                               : (newIdx < oldIdx) ? TransitionType::SlideBack
                               : TransitionType::Entrance;
                }
                // oldIdx == -1: primeira aba -> Entrance (default ja correto)
            } else {
                lk.unlock();
                // Primeira aba deste PropertySheet: enumerar filhos para obter
                // hTab e buttonRowTop, depois subclassar e cachear ambos.
                bool foundBtn = false;
                HWND sib = GetWindow(parent, GW_CHILD);
                while (sib) {
                    wchar_t sc[32] = {}; GetClassNameW(sib, sc, 32);
                    if (!foundBtn && !wcscmp(sc, L"Button")) {
                        RECT brc; GetWindowRect(sib, &brc);
                        POINT bp = {brc.left, brc.top};
                        ScreenToClient(parent, &bp);
                        buttonRowTop = bp.y;
                        foundBtn = true;
                    } else if (!hTab && !wcscmp(sc, L"SysTabControl32")) {
                        hTab = sib;
                    }
                    if (foundBtn && hTab) break;
                    sib = GetWindow(sib, GW_HWNDNEXT);
                }
                TrySubclassPropSheet(parent, hTab, buttonRowTop);
                // pendingOldIndex == -1 na insercao -> Entrance (default ja correto)
            }
        } else {
            // propPageTransitions desativado: procurar apenas Button para
            // buttonRowTop, sem tocar em SysTabControl32 nem em g_propSheets.
            if (parent) {
                HWND sib = GetWindow(parent, GW_CHILD);
                while (sib) {
                    wchar_t sc[32] = {}; GetClassNameW(sib, sc, 32);
                    if (!wcscmp(sc, L"Button")) {
                        RECT brc; GetWindowRect(sib, &brc);
                        POINT bp = {brc.left, brc.top};
                        ScreenToClient(parent, &bp);
                        buttonRowTop = bp.y;
                        break;
                    }
                    sib = GetWindow(sib, GW_HWNDNEXT);
                }
            }
        }

        AnimAxis axis = (transition == TransitionType::SlideBack ||
                         transition == TransitionType::SlideForward)
                        ? AnimAxis::Horizontal : AnimAxis::Vertical;
        info = {axis, true, false, false, buttonRowTop, transition};
        return true;
    }
    return false;
}

// -----------------------------------------------
// Hook: CShellBrowser::BrowseObject (explorerframe.dll)
//
// Navegacao relativa e absoluta usa Entrance. Apenas voltar, avancar e subir
// recebem slide horizontal; o marcador por root cobre chamadas complementares.
//
// Este hook e opcional: se a resolucao de simbolos falhar, o mod
// funciona normalmente usando Entrance para todas as navegacoes.
// -----------------------------------------------

// -----------------------------------------------
// Hook: CreateWindowExW -- detecta novas janelas CabinetWClass
// -----------------------------------------------

using CreateWindowExW_t = HWND(WINAPI*)(DWORD, LPCWSTR, LPCWSTR, DWORD,
    int, int, int, int, HWND, HMENU, HINSTANCE, LPVOID);
static CreateWindowExW_t g_origCWEW = nullptr;
static void AnimateCreatedPayload(HWND hwnd);

HWND WINAPI HookCreateWindowExW(DWORD exStyle, LPCWSTR className,
    LPCWSTR windowName, DWORD style, int x, int y, int cx, int cy,
    HWND parent, HMENU menu, HINSTANCE inst, LPVOID param) {
    HWND hwnd = g_origCWEW(exStyle, className, windowName, style, x, y, cx, cy,
                            parent, menu, inst, param);
    // className pode ser um ATOM (inteiro de 16 bits passado como ponteiro,
    // ex: (LPCWSTR)0x8001). IS_INTRESOURCE detecta isso antes de qualquer
    // acesso via ponteiro -- sem esse check, wcscmp trava o processo.
    if (hwnd && className &&
        !IS_INTRESOURCE(className) &&
        !wcscmp(className, L"CabinetWClass"))
        TrySubclassExplorerWindow(hwnd);
    if (hwnd && className && !IS_INTRESOURCE(className))
        ItemStagger::Added::OnCreatedWindow(hwnd, className);
    if (hwnd) AnimateCreatedPayload(hwnd);
    return hwnd;
}

// Pesquisa recursiva pelo host de conteudo animavel do Explorer.
// visivel e correctamente dimensionado (w>1, h>1) na arvore de hwndParent.
// Funcao estatica: evita overhead e potenciais problemas do std::function.
static HWND FindVisibleContent(HWND hwndParent) {
    if (IsExplorerContent(hwndParent) || IsFolderIsland(hwndParent)) {
        HWND target = ResolveAnimationTarget(hwndParent);
        if (target && IsWindowVisible(target)) {
            RECT r{}; GetClientRect(target, &r);
            if (r.right > 1 && r.bottom > 1) return target;
        }
    }
    HWND ch = GetWindow(hwndParent, GW_CHILD);
    while (ch) {
        if (HWND f = FindVisibleContent(ch)) return f;
        ch = GetWindow(ch, GW_HWNDNEXT);
    }
    return nullptr;
}

HRESULT WINAPI HookBrowseObject(void* pThis, LPCITEMIDLIST pidl, UINT wFlags) {
    if (!pThis || !g_origBrowseObject) return E_FAIL;
    if (g_unloading.load(std::memory_order_acquire))
        return g_origBrowseObject(pThis, pidl, wFlags);

    TransitionType type = TransitionType::Entrance;
    if (wFlags & (SBSP_NAVIGATEBACK | SBSP_PARENT))
        type = TransitionType::SlideBack;
    else if (wFlags & SBSP_NAVIGATEFORWARD)
        type = TransitionType::SlideForward;

    Settings snap;
    AcquireSRWLockShared(&g_sLock);
    snap = g_s;
    ReleaseSRWLockShared(&g_sLock);

    Microsoft::WRL::ComPtr<IOleWindow> browserWindow;
    auto unknown = reinterpret_cast<IUnknown*>(pThis);
    HWND browser = nullptr;
    if (FAILED(unknown->QueryInterface(IID_PPV_ARGS(&browserWindow))) ||
        FAILED(browserWindow->GetWindow(&browser)) || !browser) {
        return g_origBrowseObject(pThis, pidl, wFlags);
    }

    HWND root = GetAncestor(browser, GA_ROOT);
    HWND content = FindVisibleContent(browser);
    if (!root || !content)
        return g_origBrowseObject(pThis, pidl, wFlags);
    // Uma nova navegacao cancela a cauda do staggering antes de reutilizar
    // os itens/host da pagina anterior.
    auto retire = [content] {
        if (auto active = FindSlide(content)) FinishSlide(active);
        ItemStagger::CancelView(content);
    };
    HWND views[16];
    int layered = ItemStagger::ScrollViews(views, ARRAYSIZE(views));
    bool layers = std::find(views, views + layered, content) != views + layered;
    // As camadas so voltam ao GDI numa pintura futura: sem elas os itens faltariam na
    // copia abaixo, que e tirada com todos na posicao final.
    if (layers) ItemStagger::SnapToFinal(content);
    else retire();
    DropCurtain(content);

    bool prepared = false;
    {
        std::lock_guard<std::mutex> lk(g_pendingMtx);
        auto it = g_pendingNav.find(root);
        ULONGLONG now = GetTickCount64();
        bool preserve = type == TransitionType::Entrance &&
            it != g_pendingNav.end() &&
            it->second.type != TransitionType::Entrance &&
            now - it->second.timestamp < 200;
        if (preserve) {
            type = it->second.type;
            prepared = it->second.dcompPrepared;
            it->second.timestamp = now;
        } else {
            g_pendingNav[root] = {type, now};
        }
    }

    // A pasta antiga sai para o lado oposto ao da entrada, com a distancia da outra direcao.
    bool slides = type != TransitionType::Entrance && snap.pageTransitions && snap.motion && snap.distance > 0;
    bool forward = type == TransitionType::SlideForward;
    double exitOffset = SlideDistance(snap.distance, forward ? kSlideBackDips : kSlideForwardDips, GetDpiForWindow(root));
    PageExit exit{float(std::lround(forward ? -exitOffset : exitOffset)), snap.alphaFade};

    // Nenhum lock de navegacao atravessa COM, captura, DComp ou o original.
    if ((snap.alphaFade || slides) && !prepared &&
        g_dcDevice.load(std::memory_order_acquire)) {
        CapturedFrame frame;
        if (CaptureContentFrame(content, root, frame)) {
            ULONGLONG start = GetBatchStartAt(root);
            ULONGLONG now = GetTickCount64();
            // O slide sai enquanto a pasta nova espera oculta; o fade, enquanto ela entra.
            int delay = (int)std::min<ULONGLONG>(start > now ? start - now : 0, 5000) +
                DCOMP_FADE_SYNC_MARGIN_MS + (slides ? 0 : snap.duration / 3);
            bool started = StartDCompFade(root, frame, CalcFadeDuration(snap.duration), delay, false,
                                          nullptr, true, slides ? &exit : nullptr);
            if (started) {
                std::lock_guard<std::mutex> lk(g_pendingMtx);
                auto it = g_pendingNav.find(root);
                if (it != g_pendingNav.end() && it->second.type == type)
                    it->second.dcompPrepared = true;
            } else {
                Wh_Log(L"[DComp] fade de navegacao falhou root=%p", root);
            }
        }
    }
    if (layers) retire();

    return g_origBrowseObject(pThis, pidl, wFlags);
}

// -----------------------------------------------
// Despacho de animacao
// -----------------------------------------------

static void DispatchAnimation(HWND hwnd) {
    auto s = FindSlide(hwnd);
    if (!s) return;
    bool accepted;
    {
        std::lock_guard<std::mutex> lk(g_animMtx);
        accepted = !g_unloading.load(std::memory_order_acquire);
        if (accepted) ++g_animationWorkers;
    }
    if (!accepted) {
        FinishSlide(s);
        return;
    }

    try {
        s->worker = new std::thread([s]() {
            ULONGLONG now = (ULONGLONG)s->timeline.Now();
            if (now < s->startAt) {
                std::unique_lock<std::mutex> lk(g_sleepMtx);
                g_sleepCv.wait_for(lk, std::chrono::milliseconds(s->startAt - now), [&] {
                    return g_unloading.load(std::memory_order_acquire) ||
                           s->stop.load(std::memory_order_acquire);
                });
            }
            auto nextFrame = std::chrono::steady_clock::now();
            for (;;) {
                if (g_unloading.load(std::memory_order_acquire) ||
                    s->stop.load(std::memory_order_acquire)) break;
                auto result = s->clock.Wait(50);
                if (result == CompositorClock::Result::Canceled) break;
                if (result == CompositorClock::Result::Fallback) {
                    nextFrame = NextFrameDeadline(nextFrame, std::chrono::steady_clock::now(), s->frameUs);
                    std::unique_lock<std::mutex> lk(g_sleepMtx);
                    g_sleepCv.wait_until(lk, nextFrame, [&] {
                        return g_unloading.load(std::memory_order_acquire) ||
                               s->stop.load(std::memory_order_acquire);
                    });
                }
                if (g_unloading.load(std::memory_order_acquire) ||
                    s->stop.load(std::memory_order_acquire)) break;
                ULONGLONG now = (ULONGLONG)s->timeline.Now();
                if (now >= s->startAt) {
                    if (!s->frameQueued.exchange(true, std::memory_order_acq_rel)) {
                        if (!PostMessageW(s->hwnd, WM_WH_ANIMATION_FRAME, s->generation, 0)) {
                            s->frameQueued.store(false, std::memory_order_release);
                        }
                    }
                }
                // Somente o owner sabe quando o movimento realmente comecou.
                // FinishSlide cancela a espera e encerra este worker sem
                // depender de mensagens adicionais da UI para fazer o join.
            }
            {
                std::lock_guard<std::mutex> lk(g_animMtx);
                --g_animationWorkers;
            }
            g_animDoneCv.notify_all();
        });
    } catch (const std::system_error&) {
        {
            std::lock_guard<std::mutex> lk(g_animMtx);
            --g_animationWorkers;
        }
        FinishSlide(s);
        g_animDoneCv.notify_all();
        Wh_Log(L"[ANIM] nao foi possivel criar o worker hwnd=%p", hwnd);
    }
}

// -- Hook 1: ShowWindow ----------------------------
// Intercept ShowWindow para janelas de conteudo que serao mostradas pela
// primeira vez (IsWindowVisible == false). So os comandos que revelam uma
// janela oculta sao tratados; variantes de minimize/hide sao ignoradas.
using ShowWindow_t = BOOL(WINAPI*)(HWND, int);
static ShowWindow_t      g_origSW = nullptr;
static thread_local bool g_inSW   = false;

static void AnimateCreatedPayload(HWND hwnd) {
    if (g_unloading.load(std::memory_order_acquire)) return;
    wchar_t name[64]{};
    GetClassNameW(hwnd, name, ARRAYSIZE(name));
    bool island = IsFolderIsland(hwnd);
    if (!island && wcscmp(name, L"DirectUIHWND")) return;
    HWND target = island ? hwnd : nullptr;
    for (HWND parent = GetParent(hwnd); parent; parent = GetParent(parent)) {
        if (!IsExplorerContent(parent)) continue;
        if (island) {
            if (auto previous = FindSlide(parent)) FinishSlide(previous);
        } else {
            target = ResolveAnimationTarget(parent);
        }
        break;
    }
    if (!target || FindSlide(target) || !IsWindowVisible(target)) return;
    AnimInfo info;
    if (Classify(target, info) && PrepareSlide(target, info)) DispatchAnimation(target);
}

BOOL WINAPI HookShowWindow(HWND hwnd, int cmd) {
    if (g_inSW || g_unloading.load(std::memory_order_acquire) ||
        IsWindowVisible(hwnd) || FindSlide(hwnd))
        return g_origSW(hwnd, cmd);
    if (cmd != SW_SHOW && cmd != SW_SHOWNA &&
        cmd != SW_SHOWNORMAL && cmd != SW_SHOWNOACTIVATE)
        return g_origSW(hwnd, cmd);

    HWND target = ResolveAnimationTarget(hwnd);
    AnimInfo info;
    if (!target || FindSlide(target) || !Classify(target, info) || !PrepareSlide(target, info))
        return g_origSW(hwnd, cmd);
    g_inSW = true;
    BOOL result = g_origSW(hwnd, cmd);
    g_inSW = false;
    DispatchAnimation(target);
    return result;
}

// -- Hook 2: SetWindowPos --------------------------
using SetWindowPos_t = BOOL(WINAPI*)(HWND, HWND, int, int, int, int, UINT);
static SetWindowPos_t g_origSWP = nullptr;
static thread_local bool g_inSWP = false;

BOOL WINAPI HookSetWindowPos(HWND hwnd, HWND hwndAfter,
                            int x, int y, int cx, int cy, UINT flags) {
    if (g_inSWP || g_unloading.load(std::memory_order_acquire) ||
        !(flags & SWP_SHOWWINDOW) || IsWindowVisible(hwnd) || FindSlide(hwnd))
        return g_origSWP(hwnd, hwndAfter, x, y, cx, cy, flags);

    HWND target = ResolveAnimationTarget(hwnd);
    AnimInfo info;
    if (!target || FindSlide(target) || !Classify(target, info) || !PrepareSlide(target, info))
        return g_origSWP(hwnd, hwndAfter, x, y, cx, cy, flags);
    g_inSWP = true;
    BOOL result = g_origSWP(hwnd, hwndAfter, x, y, cx, cy, flags);
    g_inSWP = false;
    if (result)
        DispatchAnimation(target);
    else if (auto s = FindSlide(target))
        FinishSlide(s);
    return result;
}

// -----------------------------------------------
// Windhawk entrypoints
// -----------------------------------------------

// O Painel de Controle roda num explorer.exe proprio (/factory com
// CLSID_ControlPanelProcessExplorerHost), inclusive quando outra janela navega
// para ele; ali nao ha conteudo do Explorador de Arquivos para animar.
static bool IsControlPanelHostProcess() {
    std::wstring line = GetCommandLineW();
    for (wchar_t& c : line) c = (wchar_t)towupper(c);
    return line.find(L"5BD95610-9434-43C2-886C-57852CC8A120") != std::wstring::npos;
}

BOOL Wh_ModInit() {
    if (IsControlPanelHostProcess()) {
        Wh_Log(L"[INIT] processo do Painel de Controle; mod inativo nele");
        return FALSE;
    }
    LoadSettings();

    // Registar mensagens customizadas no range 0xC000-0xFFFF para evitar
    // colisao com WM_USER+N que CabinetWClass possa usar internamente.
    WM_WH_REMOVE_SUBCLASS = RegisterWindowMessageW(
        L"Windhawk_FileExplorerContentAnimation_RemoveSubclass");
    if (!WM_WH_REMOVE_SUBCLASS) {
        Wh_Log(L"[INIT] RegisterWindowMessageW(RemoveSubclass) falhou: %lu",
               GetLastError());
        return FALSE;
    }
    WM_WH_ANIMATION_FRAME = RegisterWindowMessageW(
        L"Windhawk_FileExplorerContentAnimation_Frame");
    if (!WM_WH_ANIMATION_FRAME) {
        Wh_Log(L"[INIT] RegisterWindowMessageW(Frame) falhou: %lu", GetLastError());
        return FALSE;
    }
    WM_WH_BIND_REMOVAL = RegisterWindowMessageW(
        L"Windhawk_FileExplorerContentAnimation_BindRemoval");
    if (!WM_WH_BIND_REMOVAL) {
        Wh_Log(L"[INIT] RegisterWindowMessageW(BindRemoval) falhou: %lu", GetLastError());
        return FALSE;
    }

    // Registar hooks ANTES de iniciar threads.
    // Se qualquer Wh_SetFunctionHook falhar, retornamos FALSE e o Windhawk
    // nao chama Wh_ModUninit. Se as threads ja estivessem a correr,
    // ficariam orfas (sem join nem g_unloading).
    if (!WindhawkUtils::SetFunctionHook(
            ShowWindow, HookShowWindow, &g_origSW)) {
        Wh_Log(L"[INIT] hook ShowWindow falhou");
        return FALSE;
    }

    if (!WindhawkUtils::SetFunctionHook(
            SetWindowPos, HookSetWindowPos, &g_origSWP)) {
        Wh_Log(L"[INIT] hook SetWindowPos falhou");
        return FALSE;
    }

    if (!WindhawkUtils::SetFunctionHook(
            CreateWindowExW, HookCreateWindowExW, &g_origCWEW)) {
        Wh_Log(L"[INIT] hook CreateWindowExW falhou");
        return FALSE;
    }

    // Depois da ultima saida com FALSE: sem Wh_ModUninit, o atom ficaria registrado.
    ItemStagger::g_layerPaintAtom = GlobalAddAtomW(ItemStagger::kLayerPaintProp);
    return TRUE;
}

static BOOL CALLBACK EnumExplorerWindowsProc(HWND hwnd, LPARAM) {
    // Filtrar por processo: apenas janelas do nosso explorer.exe.
    // Sem filtro, CabinetWClass de outras instancias de Explorer
    // receberia tentativa de subclass cross-process.
    DWORD pid = 0;
    GetWindowThreadProcessId(hwnd, &pid);
    if (pid != GetCurrentProcessId()) return TRUE;

    wchar_t cls[64];
    if (GetClassNameW(hwnd, cls, 64) && !wcscmp(cls, L"CabinetWClass"))
        TrySubclassExplorerWindow(hwnd);
    return TRUE;
}

void Wh_ModAfterInit() {
    ItemStagger::StartPreparation();
    // Hooks ja aplicados pelo Windhawk neste ponto -- seguro iniciar
    // threads de suporte.

    // Worker de cleanup DComp: dorme e processa a fila de cleanup.
    // Heap-allocated (como g_initThread) para evitar std::terminate() em
    // DLL_PROCESS_DETACH quando Explorer termina sem mod unload.
    g_cleanupThread = new std::thread(CleanupWorkerProc);
    // Janela de destino das miniaturas do DWM.
    g_thumbThread = new std::thread(ThumbHostProc);

    // Iniciar D3D11/DComp em background para maximizar a probabilidade de
    // estar pronto antes da primeira navegacao do utilizador.
    // Heap-allocated para evitar std::terminate() em DLL_PROCESS_DETACH
    // (Explorer shutdown/restart -- ver std::thread destructor rules).
    // Joined em Wh_ModBeforeUninit para evitar UAF durante mod unload.
    g_initThread = new std::thread([]() {
        D3D_FEATURE_LEVEL level;

        // Tentar reutilizar um adapter DXGI ja carregado pelo Explorer para
        // evitar o custo de inicializacao do driver (~100-300ms na primeira chamada).
        // Se nao houver adapter disponivel, criar um device minimo.
        IDXGIFactory1* pFactory = nullptr;
        HRESULT hrFactory = CreateDXGIFactory1(
            __uuidof(IDXGIFactory1), reinterpret_cast<void**>(&pFactory));
        if (SUCCEEDED(hrFactory) && pFactory) {
            IDXGIAdapter* pAdapter = nullptr;
            HRESULT hrAdapter = pFactory->EnumAdapters(0, &pAdapter);
            pFactory->Release();

            if (SUCCEEDED(hrAdapter) && pAdapter) {
                if (g_unloading.load(std::memory_order_relaxed)) {
                    pAdapter->Release();
                    return;
                }
                HRESULT hrDevice = D3D11CreateDevice(
                    pAdapter,
                    D3D_DRIVER_TYPE_UNKNOWN, // UNKNOWN quando adapter explicito
                    nullptr,
                    D3D11_CREATE_DEVICE_BGRA_SUPPORT,
                    nullptr, 0, D3D11_SDK_VERSION,
                    &g_d3dDevice, &level, nullptr);
                pAdapter->Release();
                if (FAILED(hrDevice)) {
                    Wh_Log(L"[DComp] D3D11CreateDevice(adapter) falhou: 0x%08X",
                           (unsigned)hrDevice);
                    if (g_d3dDevice) {
                        g_d3dDevice->Release();
                        g_d3dDevice = nullptr;
                    }
                }
            } else if (FAILED(hrAdapter)) {
                Wh_Log(L"[DComp] IDXGIFactory1::EnumAdapters falhou: 0x%08X",
                       (unsigned)hrAdapter);
            }
        } else {
            Wh_Log(L"[DComp] CreateDXGIFactory1 falhou: 0x%08X",
                   (unsigned)hrFactory);
        }

        if (g_unloading.load(std::memory_order_relaxed)) return;

        // Fallback: device WARP (software) — sempre disponivel, init instantanea.
        if (!g_d3dDevice) {
            HRESULT hrWarp = D3D11CreateDevice(
                nullptr,
                D3D_DRIVER_TYPE_WARP,
                nullptr,
                D3D11_CREATE_DEVICE_BGRA_SUPPORT,
                nullptr, 0, D3D11_SDK_VERSION,
                &g_d3dDevice, &level, nullptr);
            if (FAILED(hrWarp)) {
                Wh_Log(L"[DComp] D3D11CreateDevice(WARP) falhou: 0x%08X",
                       (unsigned)hrWarp);
                if (g_d3dDevice) {
                    g_d3dDevice->Release();
                    g_d3dDevice = nullptr;
                }
            }
        }

        if (g_unloading.load(std::memory_order_relaxed)) return;

        if (g_d3dDevice) {
            HRESULT hrDxgi = g_d3dDevice->QueryInterface(
                __uuidof(IDXGIDevice),
                reinterpret_cast<void**>(&g_dxgiDevice));
            if (FAILED(hrDxgi)) {
                Wh_Log(L"[DComp] QueryInterface(IDXGIDevice) falhou: 0x%08X",
                       (unsigned)hrDxgi);
                if (g_dxgiDevice) g_dxgiDevice->Release();
                g_dxgiDevice = nullptr;
            }
        }
        if (g_dxgiDevice) {
            using DCompCreate2_t = HRESULT(WINAPI*)(IUnknown*, REFIID, void**);
            HMODULE hDComp = LoadLibraryExW(L"dcomp.dll", nullptr,
                                            LOAD_LIBRARY_SEARCH_SYSTEM32);
            if (hDComp) {
                auto pfn = reinterpret_cast<DCompCreate2_t>(
                    GetProcAddress(hDComp, "DCompositionCreateDevice2"));
                if (pfn) {
                    IDCompositionDesktopDevice* pDC = nullptr;
                    HRESULT hrDComp = pfn(
                        g_dxgiDevice, __uuidof(IDCompositionDesktopDevice),
                        reinterpret_cast<void**>(&pDC));
                    if (SUCCEEDED(hrDComp) && pDC) {
                        g_dcompModule = hDComp;
                        hDComp = nullptr; // ownership transferido para o estado global
                        g_compositorClockWait.store(reinterpret_cast<CompositorClockWaitFn>(
                            GetProcAddress(g_dcompModule, "DCompositionWaitForCompositorClock")),
                            std::memory_order_release);
                        // Store com release publica devices e o modulo retido.
                        g_dcDevice.store(pDC, std::memory_order_release);
                    } else {
                        Wh_Log(L"[DComp] DCompositionCreateDevice2 falhou: "
                               L"0x%08X device=%p", (unsigned)hrDComp, pDC);
                        if (pDC) pDC->Release();
                    }
                } else {
                    Wh_Log(L"[DComp] DCompositionCreateDevice2 nao exportada: %lu",
                           GetLastError());
                }
                if (hDComp) FreeLibrary(hDComp);
            } else {
                Wh_Log(L"[DComp] LoadLibraryExW(dcomp.dll) falhou: %lu",
                       GetLastError());
            }
        }
    });

    // Subclassear janelas CabinetWClass ja abertas quando o mod e instalado
    // com o Explorer em execucao. Novas janelas sao capturadas pelo hook de
    // CreateWindowExW.
    EnumWindows(EnumExplorerWindowsProc, 0);
}

static void RemoveSubclassBeforeUnload(HWND hwnd) {
    for (int attempt = 0; attempt < 3 && IsWindow(hwnd); ++attempt) {
        if (SendMessageTimeoutW(hwnd, WM_WH_REMOVE_SUBCLASS, 0, 0,
                                SMTO_BLOCK | SMTO_ABORTIFHUNG, 1000, nullptr))
            return;
    }
    if (IsWindow(hwnd)) {
        Wh_Log(L"[UNLOAD] aguardando a UI para restaurar hwnd=%p", hwnd);
        SendMessageW(hwnd, WM_WH_REMOVE_SUBCLASS, 0, 0);
    }
}

void Wh_ModBeforeUninit() {
    // Sinaliza para todas as threads em voo que devem encerrar.
    g_unloading.store(true, std::memory_order_release);
    ItemStagger::StopPreparation();
    // Acorda imediatamente os workers aguardando o proximo frame. O lock vazio
    // ordena o store antes de um worker que esteja entre o predicado e o sono.
    { std::lock_guard<std::mutex> lk(g_sleepMtx); }
    g_sleepCv.notify_all();

    // Aguardar o init thread D3D/DComp terminar antes de prosseguir.
    // Se o mod for descarregado durante a inicializacao (cold driver ~100-300ms),
    // sem este join o thread continuaria a escrever g_d3dDevice/g_dxgiDevice
    // enquanto Wh_ModUninit os liberta -> UAF.
    if (g_initThread && g_initThread->joinable())
        g_initThread->join();
    delete g_initThread;
    g_initThread = nullptr;

    // Os workers so postam mensagens; restaurar e remover a subclass na UI
    // tambem faz join, sem nenhuma espera circular por chamadas Win32.
    {
        std::vector<HWND> windows;
        {
            std::lock_guard<std::mutex> lk(g_animMtx);
            for (const auto& [hwnd, slide] : g_slides) windows.push_back(hwnd);
        }
        for (HWND hwnd : windows) RemoveSubclassBeforeUnload(hwnd);
    }

    // Remover subclasses antes do DLL descarregar para evitar crash com
    // proc invalido. Envia WM_WH_REMOVE_SUBCLASS para o thread da janela
    // (unico thread que pode chamar RemoveWindowSubclass com seguranca).
    // Tentar com timeout primeiro; uma falha persistente exige esperar pela UI.
    {
        std::vector<HWND> toRemove;
        {
            std::lock_guard<std::mutex> lk(g_subclassMtx);
            toRemove.assign(g_subclassedWindows.begin(), g_subclassedWindows.end());
        }
        for (HWND hw : toRemove) {
            RemoveSubclassBeforeUnload(hw);
        }
    }

    // Remover subclasses de PropertySheets abertos.
    {
        std::vector<HWND> toRemoveProp;
        {
            std::lock_guard<std::mutex> lk(g_propSheetMtx);
            for (auto& [hw, s] : g_propSheets)
                toRemoveProp.push_back(hw);
        }
        for (HWND hw : toRemoveProp) {
            RemoveSubclassBeforeUnload(hw);
        }
    }

    // A primeira espera limitada permite diagnosticar stalls antes de aguardar
    // todos os workers; nenhum thread pode sobreviver ao unload.
    {
        std::unique_lock<std::mutex> lk(g_animMtx);
        if (!g_animDoneCv.wait_for(lk, std::chrono::milliseconds(2000),
                [] { return g_animationWorkers == 0; })) {
            Wh_Log(L"[UNLOAD] aguardando workers de animacao");
            g_animDoneCv.wait(lk, [] { return g_animationWorkers == 0; });
        }
    }

    // Acordar e aguardar o worker de cleanup DComp.
    // Join aqui garante que todos os refs de device AddRef'd sao libertados
    // antes de Wh_ModUninit libertar g_dcDevice.
    g_cleanupCv.notify_one();
    if (g_cleanupThread && g_cleanupThread->joinable())
        g_cleanupThread->join();
    delete g_cleanupThread;
    g_cleanupThread = nullptr;
    if (g_thumbThread) {
        if (g_thumbThread->joinable()) {
            // Repetido: a janela pode ser publicada depois da primeira leitura.
            while (WaitForSingleObject(g_thumbThread->native_handle(), 10) == WAIT_TIMEOUT)
                if (HWND host = g_thumbHost.load(std::memory_order_acquire)) PostMessageW(host, WM_NULL, 0, 0);
            g_thumbThread->join();
        }
        delete g_thumbThread;
        g_thumbThread = nullptr;
    }
    ItemStagger::BeforeUninit();
}

void Wh_ModUninit() {
    ItemStagger::Uninit();
    // Os hooks ja sairam: nenhuma pintura de camada usa mais o atom.
    if (ItemStagger::g_layerPaintAtom) {
        GlobalDeleteAtom(ItemStagger::g_layerPaintAtom);
        ItemStagger::g_layerPaintAtom = 0;
    }
    // Limpar estado global. Neste ponto todas as threads ja terminaram
    // (garantido pelo Wh_ModBeforeUninit acima).

    // Limpar animacoes DComp em voo e libertar o device sob o MESMO lock que
    // StartDCompFade usa para ler g_dcDevice -- ver comentario em
    // StartDCompFade. Isso serializa contra qualquer chamada de HookBrowseObject
    // que ainda esteja em voo neste exato instante (o motor do Windhawk nao
    // garante que uma chamada de hook ja em curso termine antes de
    // Wh_ModBeforeUninit/Wh_ModUninit rodarem -- so bloqueia chamadas novas).
    {
        std::lock_guard<std::mutex> lkd(g_dcFadeMtx);
        for (auto& [hwnd, a] : g_dcFades) ReleaseFadeObjects(a);
        g_dcFades.clear();
        // Referencias enfileiradas depois do join do worker (ex.: cortina
        // levantada durante o unload) so podem ser liberadas aqui.
        {
            std::lock_guard<std::mutex> lkq(g_cleanupMtx);
            for (auto& c : g_cleanupQueue) if (c.dev) c.dev->Release();
            g_cleanupQueue.clear();
        }

        IDCompositionDesktopDevice* dcDev = g_dcDevice.exchange(nullptr, std::memory_order_relaxed);
        if (dcDev)  { dcDev->Commit();  dcDev->Release(); }
    }
    if (g_dxgiDevice){ g_dxgiDevice->Release(); g_dxgiDevice = nullptr; }
    if (g_d3dDevice) { g_d3dDevice->Release();  g_d3dDevice  = nullptr; }
    g_compositorClockWait.store(nullptr, std::memory_order_release);
    if (g_dcompModule) {
        // So zera o ponteiro em sucesso -- se FreeLibrary falhar, o modulo
        // continua carregado e a variavel deve continuar a refletir isso.
        if (FreeLibrary(g_dcompModule))
            g_dcompModule = nullptr;
        else
            Wh_Log(L"[UNLOAD] FreeLibrary(dcomp.dll) falhou: %lu",
                   GetLastError());
    }

    std::lock_guard<std::mutex> lk(g_animMtx);
    g_animating.clear();

    {
        std::lock_guard<std::mutex> lk2(g_rootMtx);
        g_rootSeen.clear();
        g_rootBatch.clear();
    }
    {
        std::lock_guard<std::mutex> lk3(g_pendingMtx);
        g_pendingNav.clear();
    }
    {
        std::lock_guard<std::mutex> lk4(g_subclassMtx);
        g_subclassedWindows.clear();
    }
    {
        std::lock_guard<std::mutex> lk5(g_propSheetMtx);
        g_propSheets.clear();
    }
}

BOOL Wh_ModSettingsChanged(BOOL* bReload) {
    bool motionBefore = ItemStagger::MotionEnabled();
    LoadSettings();
    // A opcao existe para contornar simbolos quebrados: desligada, os hooks
    // DirectUI ja instalados saem com o recarregamento do mod.
    *bReload = motionBefore && !ItemStagger::MotionEnabled() &&
        ItemStagger::setupAttempted.load(std::memory_order_acquire);
    if (*bReload) return TRUE;
    // Exclusao ja preparada: as views abertas com o escalonamento desligado nao foram vinculadas.
    if (ItemStagger::Removal::ready.load(std::memory_order_acquire) && ItemStagger::Enabled())
        ItemStagger::RequestViewBinding();
    ItemStagger::StartPreparation();
    ItemStagger::RequestPreparation();
    return TRUE;
}

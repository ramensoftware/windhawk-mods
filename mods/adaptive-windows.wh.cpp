// ==WindhawkMod==
// @id              adaptive-windows
// @name            Endless Desktop
// @name:pt-BR      Endless Desktop
// @description     Automatic grid, endless sliding desktop, focus border and Alt + mouse moves in one mod, with its own settings panel.
// @description:pt-BR Grade automática, área de trabalho sem fim, borda da janela em foco e mover com Alt + mouse num mod só, com painel de configurações próprio.
// @version         2.1.0
// @author          Thiago Silva
// @github          https://github.com/brideinflame-rgb
// @donateUrl       https://livepix.gg/kurokobr
// @include         windhawk.exe
// @compilerOptions -ldwmapi -luser32 -lgdi32 -lshell32 -lshcore -lgdiplus -ld2d1 -ldwrite -lcomdlg32 -ladvapi32 -lole32
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Endless Desktop

*(Português do Brasil logo abaixo / Brazilian Portuguese below)*

![The endless desktop: windows in an endless row, and the overview](https://raw.githubusercontent.com/brideinflame-rgb/Endless-desktop/main/screenshot/endless-desktop.gif)

![The settings panel](https://raw.githubusercontent.com/brideinflame-rgb/Endless-desktop/main/screenshot/settings-panel.gif)

## English

Four tools in one mod. Each one works on its own and can be turned on or off:

| Part | Like | What it does |
|---|---|---|
| **Automatic grid** | Komorebi | Windows arrange themselves on each monitor, with fluid animations |
| **Endless desktop** | niri | The primary monitor becomes a window into a huge ultrawide desktop made of screen-sized segments |
| **Focus border** | Tacky Borders | A colored, optionally animated border around the active window |
| **Mouse** | AltSnap | Alt + drag to move or resize any window, plus a radial menu for the grid |

![The automatic grid and the focus border](https://raw.githubusercontent.com/brideinflame-rgb/Endless-desktop/main/screenshot/overview.gif)

It runs in its own `windhawk.exe` process (a Windhawk tool mod), not inside Explorer, so a problem in
it cannot take down the taskbar.

### Settings panel

Every setting is in a panel of its own, applied live. Open it with:

- the **tray icon** (right-click it to turn the four parts on or off),
- **Win + Ctrl + Alt + S**,
- the **gear** in the top right corner of the overview.

The panel is in English, Portuguese, Spanish, French, German, Italian and Simplified Chinese
(*General → Language*, or the same as Windows). Settings that don't apply to your current choices turn gray and say why. *Backup and defaults* saves
everything to a file and brings it back, has a *Help* page that explains every setting in plain words,
and can open empty test windows to try the mod without touching your real ones. The same settings are also in Windhawk; what you change in
the panel sits on top of them, and changing a setting in Windhawk later makes Windhawk's value count
again.

### Endless desktop

- Every segment has **its own grid and layout** (Win + Ctrl + G changes the one in view).
- **Segments can be narrower than the screen** (three quarters, two thirds, half, a third): you then see
  more than one at a time, and new windows go to the one under the mouse.
- **Smooth scrolling:** set *Scrolling stops* to a window's edge or wherever it stops, and the wheel moves
  the view continuously, the window at the edge sliding out little by little.
  The desktop then becomes an endless row of columns: new windows go to the end of the row, and in the
  overview the arrows pick windows, **Shift + arrows** move the picked one along the row, **Shift + Home/End**
  send it to the start or the end, and dragging a window drops it exactly between two others.
  Like in niri, a column can hold several windows: **Win+Ctrl+Shift + ←/→** put the window into the
  neighboring column or take it out of its column, **↑/↓** move it up or down in it, and in the overview
  dropping a window on the middle of another stacks them.
- **New windows** open in the segment on screen; there is always an empty segment at the end. By default
  they open on the monitor with the mouse (*Grid → New windows open*), even if the app (like Chrome)
  would put them next to its last window.
- **Maximizing** a window gives it a segment of its own, right after the current one. With smooth
  scrolling it goes to the end of the row instead (the others close the gap), whichever way it was
  maximized.
- With smooth scrolling, **the last window of the row follows the view**: it fills up to the right edge
  of the screen, gets smaller step by step (whole screen, ⅔, ⅓…) as you scroll back, and grows again as
  you come back to it. Clicking its taskbar icon takes you to it at full width.
- **Two or three columns:** *Grid → Layout* has *Two columns side by side* (half the screen each) and
  *Three columns side by side* (a third each).
- **Minimized windows come back** in the segment on screen.
- **Overview:** hold **Win + Ctrl + Alt** and tap **← / →**: the screen zooms out and shows every
  segment. Release the keys to dive into the chosen one.
- **Organize:** **Win + Ctrl + Alt + ↑** opens the overview locked: drag windows between segments,
  **G** changes a segment's layout, **Enter** dives in, **Esc** goes back.
- **Alt+Tab** takes you to the window's segment; a window outside the grid comes into the segment on
  screen.

Segments live on the primary monitor; the other monitors keep a normal grid. When the mod is turned
off, every window comes back.

### Shortcuts

| Shortcut | Action |
|---|---|
| Win + Ctrl + Alt + S | Settings panel |
| Win + Ctrl + Alt + ← / → | Overview / previous or next segment |
| Win + Ctrl + Alt + ↑ | Overview to organize |
| Win + Ctrl + Alt + Shift + ← / → | Send the window to the previous / next segment |
| Win + Ctrl + Alt + Home | Back to the first segment |
| Shift + wheel, touchpad, middle button drag | Slide the desktop |
| Win + Ctrl + G | Change the layout |
| Win + Ctrl + T | Take the window out of the grid / put it back |
| Win + Alt + F | One window at a time |
| Win + Alt + arrows | Swap the window with its neighbor (smooth scrolling: ←/→ move its column, ↑/↓ change its width) |
| Win + Ctrl + Shift + arrows | Smooth scrolling: ←/→ put the window into the next column or take it out, ↑/↓ move it within the column |
| Win + Alt + Home | Rearrange everything |
| Win + Ctrl + Alt + Shift + 1 / 2 / 3 | Save the current arrangement |
| Win + Ctrl + Alt + 1 / 2 / 3 | Bring a saved arrangement back |
| Win + Ctrl + Alt + P | Presentation mode: the view stays where it is |

All of them can be changed in the panel (click one and press the new keys). If a combination is already
registered by Windows or by another program (Win + Alt + ↑, for example), the mod takes it over while it
runs, and the Windhawk log lists which ones. Win + Ctrl + T is also PowerToys' *Always On Top* shortcut;
change one of them if you use both.

### Good to know

- Six animation styles (Fluid, Smooth, Quick, Glide, Soft bounce, none); only Soft bounce goes past the spot.
- Works with **MacOS Minimize Animation** and **Windows Animations**: the genie lands right where the
  window will be.
- Each app's minimum size is respected; if a layout doesn't fit, the automatic one is used.
- Drag a window edge to resize it in the grid; drop a window on another to swap them.
- **Arrangements:** save up to three (coding, research, admin…) and bring them back later, also from the
  tray menu. Windows are recognized by their program; programs that aren't open are skipped.
- **Presentation mode** (Win + Ctrl + Alt + P or the tray menu): while screen sharing, the desktop doesn't
  slide, so the audience doesn't see the view jump.
- **Small windows** (*Grid*): set a size and anything smaller (Blip, mini players, pickers) floats instead
  of taking a column. Secondary windows of an app (owned windows) can also join the grid if you want.
- The mouse gesture key can be Alt, Win or Ctrl + Alt (*Mouse*), for apps that already use Alt + drag.
- **If you also use AltSnap or AltDrag**, turn off *Mouse* here or change the gesture there.
- **Endless Desktop is the new version of Adaptive Windows** (same mod, new name). Its settings are
  organized in a new way, so after updating from Adaptive Windows 1.0 they start from the defaults.
- Apps can be kept out of the grid (*Grid*) or pinned to the screen (*Endless desktop*).
- Windows running as administrator may refuse to move; they float after a few tries.
- **Files it creates:** only the panel's icon, once, in the mod's own storage folder (Windhawk removes it
  with the mod), and backups where you save them. The mod does not go online.

### Community

Source code, issues and requests: [github.com/brideinflame-rgb/Endless-desktop](https://github.com/brideinflame-rgb/Endless-desktop).

News, help and sharing your setup: the **[Windhawk Mods by Thiago](https://discord.gg/RVXwxDtMPS)** Discord server.

---

## Português (Brasil)

Quatro ferramentas num mod só. Cada uma funciona sozinha e pode ser ligada ou desligada:

| Parte | Como o | O que faz |
|---|---|---|
| **Grade automática** | Komorebi | As janelas se organizam sozinhas em cada monitor, com animações fluidas |
| **Área de trabalho sem fim** | niri | O monitor principal vira uma janela para uma área de trabalho ultrawide enorme, feita de trechos do tamanho da tela |
| **Borda da janela em foco** | Tacky Borders | Uma borda colorida, animada se você quiser, em volta da janela ativa |
| **Mouse** | AltSnap | Alt + arrastar para mover ou redimensionar qualquer janela, e um menu radial para a grade |

Ele roda no seu próprio processo `windhawk.exe` (um mod-ferramenta do Windhawk), fora do Explorer,
então um problema nele não derruba a barra de tarefas.

### Painel de configurações

Todas as configurações ficam num painel próprio, e valem na hora.
Abra por:

- o **ícone na bandeja** (com o botão direito, liga ou desliga as quatro partes),
- **Win + Ctrl + Alt + S**,
- a **engrenagem** no canto de cima da visão afastada.

O painel está em português, inglês, espanhol, francês, alemão, italiano e chinês simplificado
(*Geral → Idioma*, ou igual ao Windows). O que não se aplica às suas escolhas fica cinza e diz o motivo. *Backup e padrões* salva tudo num
arquivo e traz de volta, tem uma página de *Ajuda* que explica cada opção em palavras simples e abre
janelas de teste vazias para experimentar o mod sem mexer nas suas janelas de verdade. As mesmas configurações também estão no Windhawk; o que você muda no painel
fica por cima delas, e mudar uma configuração no Windhawk depois faz o valor do Windhawk voltar a
valer.

### Área de trabalho sem fim

- Cada trecho tem **a sua grade e o seu layout** (Win + Ctrl + G troca o do trecho à vista).
- **Trechos podem ser mais estreitos que a tela** (três quartos, dois terços, meia tela, um terço): aí
  você vê mais de um por vez, e janelas novas vão para o que está sob o mouse.
- **Rolagem contínua:** em *A rolagem para*, escolha a borda de uma janela ou onde parar, e a roda move a
  visão sem saltos, com a janela da beirada saindo aos poucos.
  A área vira uma fila sem fim de colunas: janelas novas vão para o fim da fila e, na visão afastada, as
  setas escolhem janelas, **Shift + setas** andam com a escolhida na fila, **Shift + Home/End** a mandam
  para o começo ou o fim, e arrastar uma janela a solta exatamente entre duas outras.
  Como no niri, uma coluna pode ter várias janelas: **Win+Ctrl+Shift + ←/→** põem a janela na coluna
  vizinha ou a tiram da coluna, **↑/↓** a sobem ou descem nela, e na visão afastada soltar uma janela no
  meio de outra empilha as duas.
- **Janelas novas** abrem no trecho que está na tela; sempre há um trecho vazio no fim. Por padrão elas
  abrem no monitor do mouse (*Grade → Janelas novas abrem*), mesmo que o app (como o Chrome) fosse
  colocá-las perto da última janela dele.
- **Maximizar** uma janela dá a ela um trecho só dela, logo depois do atual. Na rolagem contínua ela vai
  para o fim da fila (as outras fecham o espaço), seja qual for o jeito de maximizar.
- Na rolagem contínua, **a última janela da fila acompanha a visão**: ela ocupa até a beira direita da
  tela, diminui aos poucos (tela toda, ⅔, ⅓…) quando você volta pela fila e cresce de novo quando chega
  nela. Clicar no ícone dela na barra de tarefas leva até ela na largura da tela.
- **Duas ou três colunas:** em *Grade → Layout* há *Duas colunas lado a lado* (metade da tela cada) e
  *Três colunas lado a lado* (um terço cada).
- **Janelas minimizadas voltam** no trecho que está na tela.
- **Visão afastada:** segure **Win + Ctrl + Alt** e toque **← / →**: a tela se afasta e mostra todos
  os trechos. Solte as teclas para mergulhar no escolhido.
- **Organizar:** **Win + Ctrl + Alt + ↑** abre a visão afastada travada: arraste janelas entre
  trechos, **G** troca o layout de um trecho, **Enter** mergulha, **Esc** volta.
- **Alt+Tab** leva até o trecho da janela; uma janela fora da grade vem para o trecho que está na
  tela.

Os trechos ficam no monitor principal; os outros monitores têm uma grade normal. Ao desligar o mod,
todas as janelas voltam.

### Atalhos

| Atalho | Ação |
|---|---|
| Win + Ctrl + Alt + S | Painel de configurações |
| Win + Ctrl + Alt + ← / → | Visão afastada / trecho anterior ou próximo |
| Win + Ctrl + Alt + ↑ | Visão afastada para organizar |
| Win + Ctrl + Alt + Shift + ← / → | Mandar a janela para o trecho anterior / próximo |
| Win + Ctrl + Alt + Home | Voltar ao primeiro trecho |
| Shift + roda, touchpad, arrastar com o botão do meio | Deslizar a área de trabalho |
| Win + Ctrl + G | Trocar o layout |
| Win + Ctrl + T | Tirar a janela da grade / devolver |
| Win + Alt + F | Uma janela por vez |
| Win + Alt + setas | Trocar a janela de lugar com a vizinha (rolagem contínua: ←/→ andam com a coluna, ↑/↓ mudam a largura) |
| Win + Ctrl + Shift + setas | Rolagem contínua: ←/→ põem a janela na coluna vizinha ou a tiram dela, ↑/↓ a sobem ou descem na coluna |
| Win + Alt + Home | Reorganizar tudo |
| Win + Ctrl + Alt + Shift + 1 / 2 / 3 | Salvar o arranjo atual |
| Win + Ctrl + Alt + 1 / 2 / 3 | Trazer de volta um arranjo salvo |
| Win + Ctrl + Alt + P | Modo apresentação: a visão fica parada onde está |

Todos podem ser trocados no painel (clique num deles e aperte as teclas novas). Se uma combinação já
estiver registrada pelo Windows ou por outro programa (como Win + Alt + ↑), o mod a assume enquanto
estiver rodando, e o log do Windhawk diz quais. Win + Ctrl + T também é o atalho do *Sempre visível* do
PowerToys; troque um deles se usar os dois.

### Bom saber

- Seis estilos de animação (Fluida, Suave, Rápida, Deslizar, Quique suave, sem animação); só o Quique suave passa do ponto.
- Funciona com o **MacOS Minimize Animation** e o **Windows Animations**: o genie termina exatamente
  onde a janela vai ficar.
- O tamanho mínimo de cada app é respeitado; se um layout não couber, o automático é usado.
- Arraste a borda de uma janela para redimensioná-la na grade; solte uma janela sobre outra para
  trocá-las de lugar.
- **Arranjos:** salve até três (programar, pesquisar, administrativo…) e traga de volta depois, também
  pelo menu da bandeja. As janelas são reconhecidas pelo programa; programas fechados são pulados.
- **Modo apresentação** (Win + Ctrl + Alt + P ou o menu da bandeja): ao compartilhar a tela, a área de
  trabalho não desliza, e quem assiste não vê a visão pular.
- **Janelas pequenas** (*Grade*): defina um tamanho e o que for menor (Blip, mini players, seletores) fica
  solto em vez de ocupar uma coluna. Janelas secundárias de um app também podem entrar na grade se quiser.
- A tecla dos gestos do mouse pode ser Alt, Win ou Ctrl + Alt (*Mouse*), para apps que já usam Alt + arrastar.
- **Se você também usa o AltSnap ou o AltDrag**, desligue o *Mouse* aqui ou troque o gesto lá.
- **O Endless Desktop é a nova versão do Adaptive Windows** (o mesmo mod, com outro nome). As
  configurações foram reorganizadas, então quem atualiza do Adaptive Windows 1.0 começa pelos padrões.
- Apps podem ficar fora da grade (*Grade*) ou fixos na tela (*Área sem fim*).
- Janelas rodando como administrador podem se recusar a mover; elas ficam soltas depois de algumas
  tentativas.
- **Arquivos que ele cria:** só o ícone do painel, uma vez, na pasta de armazenamento do próprio mod (o
  Windhawk apaga junto com o mod), e os backups onde você salvar. O mod não acessa a internet.

### Comunidade

Código, problemas e pedidos: [github.com/brideinflame-rgb/Endless-desktop](https://github.com/brideinflame-rgb/Endless-desktop).

Novidades, ajuda e para mostrar o seu desktop: o servidor do Discord **[Windhawk Mods by Thiago](https://discord.gg/RVXwxDtMPS)**.
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- general:
  - gridOn: true
    $name: "Automatic grid"
    $name:pt-BR: "Grade automática"
    $description: "Windows arrange themselves on each screen (Komorebi)."
    $description:pt-BR: "As janelas se organizam sozinhas em cada tela (Komorebi)."
  - canvasOn: true
    $name: "Endless desktop"
    $name:pt-BR: "Área de trabalho sem fim"
    $description: "Slide sideways between screen-sized segments (niri)."
    $description:pt-BR: "Deslize para os lados entre trechos do tamanho da tela (niri)."
  - bordersOn: true
    $name: "Focus border"
    $name:pt-BR: "Borda da janela em foco"
    $description: "A colored border around the active window (Tacky Borders)."
    $description:pt-BR: "Uma borda colorida em volta da janela ativa (Tacky Borders)."
  - mouseOn: false
    $name: "Mouse moves and resizes"
    $name:pt-BR: "Mover e redimensionar com o mouse"
    $description: "Alt + drag anywhere in a window (AltSnap)."
    $description:pt-BR: "Alt + arrastar em qualquer ponto da janela (AltSnap)."
  - language: "auto"
    $name: "Language"
    $name:pt-BR: "Idioma"
    $description: "Of the settings panel and the tray menu."
    $description:pt-BR: "Do painel de configurações e do menu da bandeja."
    $options:
    - auto: "Same as Windows"
    - pt: "Português"
    - en: "English"
    - es: "Español"
    - fr: "Français"
    - de: "Deutsch"
    - it: "Italiano"
    - zh: "中文（简体）"
    $options:pt-BR:
    - auto: "Igual ao Windows"
    - pt: "Português"
    - en: "English"
    - es: "Español"
    - fr: "Français"
    - de: "Deutsch"
    - it: "Italiano"
    - zh: "中文（简体）"
  - trayIcon: true
    $name: "Icon in the tray"
    $name:pt-BR: "Ícone na bandeja"
    $description: "Click it to open the settings panel; right-click to turn parts on or off."
    $description:pt-BR: "Clique para abrir o painel de configurações; com o botão direito, liga ou desliga as partes."
  $name: "General"
  $name:pt-BR: "Geral"
  $description: "Turn each part of the mod on or off. Everything here is also in the mod's own settings panel: tray icon, Win+Ctrl+Alt+S or the gear in the overview. What you change in the panel sits on top of these settings; changing a setting here later makes this value count again."
  $description:pt-BR: "Ligue ou desligue cada parte do mod. Tudo aqui também está no painel de configurações do próprio mod: ícone na bandeja, Win+Ctrl+Alt+S ou a engrenagem da visão afastada. O que você muda no painel fica por cima destas configurações; mudar uma configuração aqui depois faz este valor voltar a valer."
- grid:
  - layout: "auto"
    $name: "Layout"
    $name:pt-BR: "Layout"
    $description: "How the windows of a screen are arranged. With smooth scrolling: how many windows each column of the row stacks."
    $description:pt-BR: "Como as janelas de uma tela são organizadas. Na rolagem contínua: quantas janelas cada coluna da fila empilha."
    $options:
    - auto: "Automatic (columns up to 3 windows, then grid)"
    - columns: "Two columns side by side"
    - columns3: "Three columns side by side"
    - rows: "Stacked rows"
    - grid: "Square grid"
    - mainleft: "Main window on the left"
    - maintop: "Main window on top"
    $options:pt-BR:
    - auto: "Automático (colunas até 3 janelas, depois grade)"
    - columns: "Duas colunas lado a lado"
    - columns3: "Três colunas lado a lado"
    - rows: "Linhas empilhadas"
    - grid: "Grade quadrada"
    - mainleft: "Principal à esquerda"
    - maintop: "Principal em cima"
  - newWindows: "mouse"
    $name: "New windows open"
    $name:pt-BR: "Janelas novas abrem"
    $description: "Which monitor a new window goes to (Chrome, for example, opens it next to its last window)."
    $description:pt-BR: "Em qual monitor uma janela nova fica (o Chrome, por exemplo, abre perto da última janela dele)."
    $options:
    - mouse: "On the monitor with the mouse"
    - primary: "Always on the primary monitor"
    - app: "Where the app opens them"
    $options:pt-BR:
    - mouse: "No monitor do mouse"
    - primary: "Sempre no monitor principal"
    - app: "Onde o app abrir"
  - gap: 10
    $name: "Gap between windows (px)"
    $name:pt-BR: "Espaço entre janelas (px)"
  - padding: 12
    $name: "Screen edge margin (px)"
    $name:pt-BR: "Margem da borda da tela (px)"
  - marginBottom: 0
    $name: "Space at the bottom (px)"
    $name:pt-BR: "Espaço embaixo (px)"
    $description: "0 = follow the taskbar. Raise it if a dock from another mod covers windows."
    $description:pt-BR: "0 = acompanha a barra de tarefas. Aumente se a dock de outro mod cobrir as janelas."
  - corners: "default"
    $name: "Window corners"
    $name:pt-BR: "Cantos das janelas"
    $options:
    - default: "Windows default"
    - round: "Rounded"
    - small: "Slightly rounded"
    - square: "Square"
    $options:pt-BR:
    - default: "Padrão do Windows"
    - round: "Arredondados"
    - small: "Pouco arredondados"
    - square: "Quadrados"
  - keepMaximized: false
    $name: "Keep maximized windows maximized"
    $name:pt-BR: "Manter janelas maximizadas"
    $description: "Off: a maximized window takes its own segment (or goes back to the grid)."
    $description:pt-BR: "Desligado: uma janela maximizada ganha um trecho só dela (ou volta para a grade)."
  - ownedWindows: false
    $name: "Secondary windows join the grid"
    $name:pt-BR: "Janelas secundárias entram na grade"
    $description: "Windows that belong to another window of the same app (tool panels, secondary windows). Dialogs stay out."
    $description:pt-BR: "Janelas que pertencem a outra janela do mesmo app (painéis, janelas secundárias). Caixas de diálogo ficam fora."
  - smallWindows: 0
    $name: "Small windows stay out (px)"
    $name:pt-BR: "Janelas pequenas ficam fora (px)"
    $description: "A window that opens narrower or shorter than this floats instead of joining the grid. 0 = off."
    $description:pt-BR: "Uma janela que abre mais estreita ou mais baixa que isto fica solta em vez de entrar na grade. 0 = desligado."
  - ignoreList: ""
    $name: "Apps that stay out of the grid"
    $name:pt-BR: "Apps que ficam fora da grade"
    $description: "Program names separated by ;  e.g. obs64;spotify"
    $description:pt-BR: "Nomes dos programas separados por ;  ex.: obs64;spotify"
  $name: "Grid"
  $name:pt-BR: "Grade"
  $description: "Windows arrange themselves, like Komorebi."
  $description:pt-BR: "As janelas se organizam sozinhas, como no Komorebi."
- endless:
  - stop: "segment"
    $name: "Scrolling stops"
    $name:pt-BR: "A rolagem para"
    $description: "Smooth scrolling turns the desktop into an endless row of columns, each window as wide as you make it."
    $description:pt-BR: "Na rolagem contínua, a área vira uma fila sem fim de colunas, cada janela da largura que você quiser."
    $options:
    - segment: "On a whole segment"
    - window: "On a window's edge (smooth scrolling)"
    - free: "Wherever it stops (smooth scrolling)"
    $options:pt-BR:
    - segment: "Num trecho inteiro"
    - window: "Na borda de uma janela (rolagem contínua)"
    - free: "Onde parar (rolagem contínua)"
  - cut: "full"
    $name: "Width of each segment"
    $name:pt-BR: "Largura de cada trecho"
    $description: "Narrower than the screen: you see more than one segment at a time, each with its own grid. (Whole-segment mode only.)"
    $description:pt-BR: "Menor que a tela: você vê mais de um trecho por vez, cada um com a sua grade. (Só no modo de trecho inteiro.)"
    $options:
    - full: "The whole screen"
    - threequarters: "Three quarters of the screen"
    - twothirds: "Two thirds of the screen"
    - half: "Half the screen"
    - third: "A third of the screen"
    $options:pt-BR:
    - full: "A tela inteira"
    - threequarters: "Três quartos da tela"
    - twothirds: "Dois terços da tela"
    - half: "Meia tela"
    - third: "Um terço da tela"
  - colWidth: "layout"
    $name: "Width of a new column"
    $name:pt-BR: "Largura de uma coluna nova"
    $description: "Smooth scrolling: how wide a window starts in the row (when it opens, or when the mod starts with windows open). The two and three column layouts always use half and a third."
    $description:pt-BR: "Rolagem contínua: com que largura uma janela começa na fila (ao abrir, ou quando o mod inicia com janelas abertas). Os layouts de duas e três colunas usam sempre metade e um terço."
    $options:
    - layout: "As the layout says (two columns: half, three: a third)"
    - half: "Half the screen"
    - third: "A third of the screen"
    - twothirds: "Two thirds of the screen"
    - full: "The whole screen"
    - app: "The size the app opens with"
    $options:pt-BR:
    - layout: "Pelo layout (duas colunas: metade, três: um terço)"
    - half: "Meia tela"
    - third: "Um terço da tela"
    - twothirds: "Dois terços da tela"
    - full: "A tela inteira"
    - app: "O tamanho com que o app abre"
  - wheel: true
    $name: "Scroll sideways over the desktop"
    $name:pt-BR: "Rolar para os lados sobre a área de trabalho"
    $description: "Shift + mouse wheel, touchpad or tilt wheel."
    $description:pt-BR: "Shift + roda do mouse, touchpad ou roda inclinável."
  - middleDrag: true
    $name: "Drag the desktop with the middle button"
    $name:pt-BR: "Arrastar a área de trabalho com o botão do meio"
  - followFocus: true
    $name: "Follow the active window"
    $name:pt-BR: "Acompanhar a janela ativa"
    $description: "Clicking a window in the taskbar slides to its segment."
    $description:pt-BR: "Clicar numa janela na barra de tarefas desliza até o trecho dela."
  - altTab: true
    $name: "Alt+Tab takes you to the window"
    $name:pt-BR: "Alt+Tab leva até a janela"
    $description: "A window outside the grid comes to the segment on screen."
    $description:pt-BR: "Uma janela fora da grade vem para o trecho que está na tela."
  - overview: true
    $name: "Zoom out when changing segments"
    $name:pt-BR: "Afastar a visão ao trocar de trecho"
    $description: "With the arrow shortcuts: see everything, release the keys to dive in. Off: they slide the desktop like Shift + wheel."
    $description:pt-BR: "Pelos atalhos de seta: vê tudo e mergulha ao soltar as teclas. Desligado: eles deslizam a área de trabalho como Shift + roda."
  - seamless: true
    $name: "Overview as one continuous screen"
    $name:pt-BR: "Visão afastada como uma tela contínua"
    $description: "Off: each segment is a separate panel."
    $description:pt-BR: "Desligado: cada trecho vira um painel separado."
  - indicator: true
    $name: "Show the segment indicator"
    $name:pt-BR: "Mostrar o indicador de trechos"
  - pinned: ""
    $name: "Apps that never leave the screen"
    $name:pt-BR: "Apps que nunca saem da tela"
    $description: "They stay put when you slide. Separated by ;  e.g. obs64;spotify"
    $description:pt-BR: "Ficam parados quando você desliza. Separados por ;  ex.: obs64;spotify"
  $name: "Endless desktop"
  $name:pt-BR: "Área sem fim"
  $description: "A huge desktop made of screen-sized segments, like niri."
  $description:pt-BR: "Uma área de trabalho enorme feita de trechos do tamanho da tela, como no niri."
- borders:
  - color: "7B8CFF"
    $name: "Color"
    $name:pt-BR: "Cor"
    $description: "RGB hex, e.g. 7B8CFF"
    $description:pt-BR: "RGB hex, ex.: 7B8CFF"
  - style: "static"
    $name: "Effect"
    $name:pt-BR: "Efeito"
    $options:
    - static: "Solid"
    - pulse: "Pulse"
    - rainbow: "Rainbow"
    - gradient: "Gradient"
    $options:pt-BR:
    - static: "Fixa"
    - pulse: "Pulsar"
    - rainbow: "Arco-íris"
    - gradient: "Degradê"
  - color2: "FF5CE1"
    $name: "Second gradient color"
    $name:pt-BR: "Segunda cor do degradê"
    $description: "RGB hex, e.g. 7B8CFF"
    $description:pt-BR: "RGB hex, ex.: 7B8CFF"
  - speed: 4
    $name: "Seconds per cycle (s)"
    $name:pt-BR: "Segundos por ciclo (s)"
  - width: 1
    $name: "Width (px)"
    $name:pt-BR: "Largura (px)"
  - glow: 0
    $name: "Glow (px)"
    $name:pt-BR: "Brilho (px)"
  - radius: 8
    $name: "Corner radius (px)"
    $name:pt-BR: "Raio dos cantos (px)"
  $name: "Borders"
  $name:pt-BR: "Bordas"
  $description: "A border around the window in focus, like Tacky Borders."
  $description:pt-BR: "Uma borda em volta da janela em foco, como no Tacky Borders."
- mouse:
  - dragKey: "alt"
    $name: "Key for moving and resizing"
    $name:pt-BR: "Tecla para mover e redimensionar"
    $description: "Change it if Alt + drag is already used by your design or 3D apps."
    $description:pt-BR: "Troque se Alt + arrastar já for usado pelos seus apps de design ou 3D."
    $options:
    - alt: "Alt"
    - win: "Win"
    - ctrlalt: "Ctrl + Alt"
    $options:pt-BR:
    - alt: "Alt"
    - win: "Win"
    - ctrlalt: "Ctrl + Alt"
  - move: true
    $name: "Move with the key + left button"
    $name:pt-BR: "Mover com a tecla + botão esquerdo"
    $description: "Pulls the window out of the grid."
    $description:pt-BR: "Tira a janela da grade."
  - resize: true
    $name: "Resize with the key + right button"
    $name:pt-BR: "Redimensionar com a tecla + botão direito"
  - radial: "off"
    $name: "Radial menu"
    $name:pt-BR: "Menu radial"
    $description: "Hold, then point to where the window goes."
    $description:pt-BR: "Segure e aponte para onde a janela vai."
    $options:
    - off: "Off"
    - right: "Hold the right button"
    - middle: "Hold the middle button"
    - altleft: "Alt + hold the left button"
    - winleft: "Win + hold the left button"
    $options:pt-BR:
    - off: "Desligado"
    - right: "Segurar o botão direito"
    - middle: "Segurar o botão do meio"
    - altleft: "Alt + segurar o botão esquerdo"
    - winleft: "Win + segurar o botão esquerdo"
  - radialTheme: "liquid"
    $name: "Ring theme"
    $name:pt-BR: "Tema do anel"
    $options:
    - liquid: "Liquid glass"
    - glass: "Frosted glass"
    - classic: "Classic"
    $options:pt-BR:
    - liquid: "Vidro líquido"
    - glass: "Vidro fosco"
    - classic: "Clássico"
  - radialColors: "border"
    $name: "Ring colors"
    $name:pt-BR: "Cores do anel"
    $options:
    - border: "Same as the border"
    - custom: "Custom"
    $options:pt-BR:
    - border: "As mesmas da borda"
    - custom: "Personalizadas"
  - ringColor: "FFFFFF"
    $name: "Ring color"
    $name:pt-BR: "Cor do anel"
    $description: "RGB hex, e.g. 7B8CFF"
    $description:pt-BR: "RGB hex, ex.: 7B8CFF"
  - selColor: "7B8CFF"
    $name: "Selection color"
    $name:pt-BR: "Cor da seleção"
    $description: "RGB hex, e.g. 7B8CFF"
    $description:pt-BR: "RGB hex, ex.: 7B8CFF"
  $name: "Mouse"
  $name:pt-BR: "Mouse"
  $description: "Move and resize windows with Alt and the mouse, like AltSnap, and the radial menu."
  $description:pt-BR: "Mover e redimensionar janelas com Alt e o mouse, como no AltSnap, e o menu radial."
- animation:
  - preset: "fluid"
    $name: "Style"
    $name:pt-BR: "Estilo"
    $description: "Only \"Soft bounce\" goes past the spot; the others stop exactly on it."
    $description:pt-BR: "Só o \"Quique suave\" passa do ponto; os outros param exatamente nele."
    $options:
    - fluid: "Fluid (eases into place)"
    - smooth: "Smooth (slower and even)"
    - quick: "Quick"
    - glide: "Glide (new windows come from the right)"
    - bounce: "Soft bounce (goes a little past and settles)"
    - off: "No animation"
    $options:pt-BR:
    - fluid: "Fluida (desacelera até o lugar)"
    - smooth: "Suave (mais lenta e uniforme)"
    - quick: "Rápida"
    - glide: "Deslizar (janelas novas entram pela direita)"
    - bounce: "Quique suave (passa um pouco e volta)"
    - off: "Sem animação"
  - launchSync: true
    $name: "Wait for open/close animations"
    $name:pt-BR: "Esperar as animações de abrir e fechar"
    $description: "For mods like MacOS Minimize Animation."
    $description:pt-BR: "Para mods como o MacOS Minimize Animation."
  $name: "Animations"
  $name:pt-BR: "Animações"
  $description: "How windows move into place."
  $description:pt-BR: "Como as janelas vão para o lugar."
- hotkeys:
  - panel: "Win+Ctrl+Alt+S"
    $name: "Open the settings panel"
    $name:pt-BR: "Abrir o painel de configurações"
  - layout: "Win+Ctrl+G"
    $name: "Change the layout"
    $name:pt-BR: "Trocar o layout"
    $description: "In smooth scrolling: cycles the window's width (a third, half, two thirds, the whole screen)."
    $description:pt-BR: "Na rolagem contínua: passa pelas larguras da janela (um terço, metade, dois terços, a tela toda)."
  - float: "Win+Ctrl+T"
    $name: "Pull the window out of the grid / back"
    $name:pt-BR: "Tirar a janela da grade / devolver"
  - retile: "Win+Alt+Home"
    $name: "Rearrange every window"
    $name:pt-BR: "Reorganizar todas as janelas"
  - monocle: "Win+Alt+F"
    $name: "One window at a time (full screen)"
    $name:pt-BR: "Uma janela por vez (tela cheia)"
  - swap: "Win+Alt"
    $name: "Swap the window with a neighbor"
    $name:pt-BR: "Trocar a janela de lugar com a vizinha"
    $description: "These keys + an arrow. In smooth scrolling: ←/→ move its column along the row, ↑/↓ make the column wider or narrower. Write only the modifiers, e.g. Win+Alt."
    $description:pt-BR: "Estas teclas + uma seta. Na rolagem contínua: ←/→ andam com a coluna dela na fila, ↑/↓ deixam a coluna mais larga ou estreita. Escreva só os modificadores, ex.: Win+Alt."
  - stack: "Win+Ctrl+Shift"
    $name: "Stack windows in a column (smooth scrolling)"
    $name:pt-BR: "Empilhar janelas numa coluna (rolagem contínua)"
    $description: "These keys + an arrow, like niri: ←/→ put the window into the neighboring column, or take it out of its column; ↑/↓ move it up or down in the column. Write only the modifiers, e.g. Win+Alt."
    $description:pt-BR: "Estas teclas + uma seta, como no niri: ←/→ põem a janela na coluna vizinha ou a tiram da coluna; ↑/↓ a sobem ou descem na coluna. Escreva só os modificadores, ex.: Win+Alt."
  - prev: "Win+Ctrl+Alt+Left"
    $name: "Previous segment"
    $name:pt-BR: "Trecho anterior"
    $description: "Zooms out to pick a segment. With zooming out off: slides like Shift + wheel."
    $description:pt-BR: "Afasta a visão para escolher o trecho. Com o afastamento desligado: desliza como Shift + roda."
  - next: "Win+Ctrl+Alt+Right"
    $name: "Next segment"
    $name:pt-BR: "Próximo trecho"
    $description: "Zooms out to pick a segment. With zooming out off: slides like Shift + wheel."
    $description:pt-BR: "Afasta a visão para escolher o trecho. Com o afastamento desligado: desliza como Shift + roda."
  - home: "Win+Ctrl+Alt+Home"
    $name: "Back to the first segment"
    $name:pt-BR: "Voltar ao primeiro trecho"
  - overview: "Win+Ctrl+Alt+Up"
    $name: "Overview to organize"
    $name:pt-BR: "Visão afastada para organizar"
    $description: "Drag windows between segments (smooth scrolling: drop on the middle of a window to stack them), G changes the layout, Esc goes back."
    $description:pt-BR: "Arraste janelas entre trechos (na rolagem contínua: solte no meio de uma janela para empilhar), G troca o layout, Esc volta."
  - moveNext: "Win+Ctrl+Alt+Shift+Right"
    $name: "Send the window to the next segment"
    $name:pt-BR: "Mandar a janela para o próximo trecho"
    $description: "In smooth scrolling: one place forward in the row."
    $description:pt-BR: "Na rolagem contínua: um lugar à frente na fila."
  - movePrev: "Win+Ctrl+Alt+Shift+Left"
    $name: "Send the window to the previous segment"
    $name:pt-BR: "Mandar a janela para o trecho anterior"
    $description: "In smooth scrolling: one place back in the row."
    $description:pt-BR: "Na rolagem contínua: um lugar atrás na fila."
  - arrangements: "Win+Ctrl+Alt"
    $name: "Arrangements"
    $name:pt-BR: "Arranjos"
    $description: "These keys + 1, 2 or 3 put the open windows back as saved; + Shift saves the current arrangement. Write only the modifiers. Also in the tray menu."
    $description:pt-BR: "Estas teclas + 1, 2 ou 3 devolvem as janelas abertas ao arranjo salvo; + Shift salva o arranjo atual. Escreva só os modificadores. Também no menu da bandeja."
  - presentation: "Win+Ctrl+Alt+P"
    $name: "Presentation mode"
    $name:pt-BR: "Modo apresentação"
    $description: "Turns on and off: the view stays where it is, for sharing your screen. Also in the tray menu."
    $description:pt-BR: "Liga e desliga: a visão fica parada, para compartilhar a tela. Também no menu da bandeja."
  $name: "Keyboard shortcuts"
  $name:pt-BR: "Atalhos"
  $description: "Format: Win+Ctrl+Alt+S (any of Win, Ctrl, Alt, Shift + a key). Empty = off. In the settings panel, just click one and press the keys."
  $description:pt-BR: "Formato: Win+Ctrl+Alt+S (Win, Ctrl, Alt ou Shift + uma tecla). Vazio = desligado. No painel de configurações, é só clicar e apertar as teclas."
*/
// ==/WindhawkModSettings==

#include <windows.h>
#include <dwmapi.h>
#include <shellscalingapi.h>

#include <algorithm>
#include <cmath>
#include <cstring>
#include <cwchar>
#include <cwctype>
#include <map>
#include <string>
#include <vector>
#include <atomic>
#include <mutex>
#include <cstdint>
#include <objidl.h>
#include <string_view>
#include <unordered_map>
#include <unordered_set>
namespace Gdiplus {
using std::max;
using std::min;
}  // namespace Gdiplus
#include <gdiplus.h>
#include <d2d1.h>
#include <dwrite.h>
#include <commdlg.h>
#include <propsys.h>
#include <shobjidl.h>

// The mod's own module: window classes and hooks are registered with it (not with windhawk.exe's handle), so
// they can be unregistered cleanly when the mod unloads.
extern "C" IMAGE_DOS_HEADER __ImageBase;
#define THIS_INSTANCE ((HINSTANCE)&__ImageBase)

#ifndef DWMWA_BORDER_COLOR
#define DWMWA_BORDER_COLOR 34
#endif
#ifndef DWMWA_CLOAKED
#define DWMWA_CLOAKED 14
#endif
#ifndef EVENT_OBJECT_CLOAKED
#define EVENT_OBJECT_CLOAKED 0x8017
#define EVENT_OBJECT_UNCLOAKED 0x8018
#endif

// ---------------------------------------------------------------------------
// Configuração
// ---------------------------------------------------------------------------

enum Entry { EN_NONE, EN_RIGHT, EN_UP, EN_DOWN };

struct Bezier { double x1 = 0.22, y1 = 1.0, x2 = 0.36, y2 = 1.0; };

struct Config {
    int gap = 10;
    int padding = 12;
    int mBottom = 0;
    int duration = 450;
    Bezier bez;
    Entry entry = EN_RIGHT;
    int layout = 0;  // 0 auto, 1 colunas, 2 linhas, 3 grade, 4 principal esq., 5 principal em cima
    int hz = 0;    // 0 = sincronizar com o DWM; -1 = maior taxa dos monitores; senão Hz fixo
    bool launchSync = true;
    bool keepMaximized = false;
    int smallWin = 0;           // janelas que abrem menores que isto (largura ou altura, px lógicos) ficam soltas
    bool ownedWindows = false;  // janelas com dono (secundárias) também entram na grade
    int corner = -1;  // -1 = não mexer; senão valor de DWM_WINDOW_CORNER_PREFERENCE
    bool borderOn = true;
    COLORREF borderColor = RGB(0x7B, 0x8C, 0xFF);
    COLORREF borderColor2 = RGB(0xFF, 0x5C, 0xE1);
    int borderStyle = 0;  // 0 fixa, 1 pulsar, 2 arco-íris, 3 degradê
    double borderSpeed = 4.0;
    int borderWidth = 1;
    int borderGlow = 0;
    int borderRadius = 8;
    int borderOffset = 0;
    int radialTheme = 2;       // anel do menu radial: 0 = clássico, 1 = vidro (fosco), 2 = vidro líquido (transparente, refração nas bordas)
    bool radialCustom = false; // false = cores da borda; true = cores próprias do anel e da seleção
    COLORREF radialRing = RGB(0xFF, 0xFF, 0xFF);
    COLORREF radialSel = RGB(0x7B, 0x8C, 0xFF);
    int radialThickness = 0;   // espessura do anel em px a 100% de escala; 0 = a do tema
};

static Config g_cfg;
static int g_layoutRt = -1;  // layout escolhido pelo atalho (-1 = usar o das configurações)
static double g_mainFrac = 0;  // fração da janela principal ajustada pelo usuário (0 = padrão)

// ---------------------------------------------------------------------------
// Configurações: uma tabela com todas elas. O valor vem do Windhawk; o que o usuário muda no painel do
// próprio mod fica guardado por cima, junto com o valor do Windhawk que ele substituiu. Se depois o valor
// mudar no Windhawk, o do Windhawk volta a valer (como no Siri Plus).
// ---------------------------------------------------------------------------

enum CfgKind { CK_BOOL, CK_INT, CK_CHOICE, CK_COLOR, CK_HOTKEY, CK_ARROWS, CK_TEXT, CK_BUTTON, CK_INFO };
struct CfgOpt { PCWSTR v, en, pt; };
// dependências: quando não se aplica, a linha fica cinza e diz o motivo
enum CfgDep { DEP_NONE, DEP_GRID, DEP_CANVAS, DEP_BORDER, DEP_BORDER_ANIM, DEP_BORDER_GRAD, DEP_MOUSE, DEP_RADIAL, DEP_RADIAL_CUSTOM,
              DEP_OVERVIEW, DEP_TRAY, DEP_RADIAL_MENU, DEP_SEGMENTS, DEP_SMOOTH };
enum CfgSec { SEC_GENERAL, SEC_GRID, SEC_ENDLESS, SEC_BORDERS, SEC_MOUSE, SEC_ANIM, SEC_KEYS, SEC_BACKUP, SEC_COUNT };
struct CfgDef {
    int sec; CfgKind k; PCWSTR key; PCWSTR def; PCWSTR en, pt, dEn, dPt;
    int mn, mx; PCWSTR unit; const CfgOpt* o; int no; int dep;
};
struct CfgSection { PCWSTR en, pt, dEn, dPt; wchar_t glyph; UINT32 color; };

static const CfgSection kSections[SEC_COUNT] = {
    {L"General", L"Geral", L"Turn each part of the mod on or off.", L"Ligue ou desligue cada parte do mod.", 0xE713, 0x8E8E93},
    {L"Grid", L"Grade", L"Windows arrange themselves, like Komorebi.", L"As janelas se organizam sozinhas, como no Komorebi.", 0xE80A, 0x0A84FF},
    {L"Endless desktop", L"Área sem fim", L"A huge desktop made of screen-sized segments, like niri.",
     L"Uma área de trabalho enorme feita de trechos do tamanho da tela, como no niri.", 0xE7C4, 0xBF5AF2},
    {L"Borders", L"Bordas", L"A border around the window in focus, like Tacky Borders.", L"Uma borda em volta da janela em foco, como no Tacky Borders.",
     0xE790, 0xFF375F},
    {L"Mouse", L"Mouse", L"Move and resize windows with Alt and the mouse, like AltSnap, and the radial menu.",
     L"Mover e redimensionar janelas com Alt e o mouse, como no AltSnap, e o menu radial.", 0xE962, 0xFF9F0A},
    {L"Animations", L"Animações", L"How windows move into place.", L"Como as janelas vão para o lugar.", 0xE945, 0x30D158},
    {L"Keyboard shortcuts", L"Atalhos", L"Every shortcut of the mod. Click one and press the new keys.",
     L"Todos os atalhos do mod. Clique num deles e aperte as teclas novas.", 0xE765, 0x64D2FF},
    {L"Backup and defaults", L"Backup e padrões", L"Save your settings to a file, bring them back, or start over.",
     L"Salve suas configurações num arquivo, traga de volta ou comece do zero.", 0xE74E, 0x5E5CE6},
};

static const CfgOpt kOptLang[] = {{L"auto", L"Same as Windows", L"Igual ao Windows"}, {L"pt", L"Português", L"Português"},
                                  {L"en", L"English", L"English"},         {L"es", L"Español", L"Español"},
                                  {L"fr", L"Français", L"Français"},        {L"de", L"Deutsch", L"Deutsch"},
                                  {L"it", L"Italiano", L"Italiano"},        {L"zh", L"中文（简体）", L"中文（简体）"}};
static const CfgOpt kOptLayout[] = {
    {L"auto", L"Automatic (columns up to 3 windows, then grid)", L"Automático (colunas até 3 janelas, depois grade)"},
    {L"columns", L"Two columns side by side", L"Duas colunas lado a lado"},
    {L"columns3", L"Three columns side by side", L"Três colunas lado a lado"},
    {L"rows", L"Stacked rows", L"Linhas empilhadas"},
    {L"grid", L"Square grid", L"Grade quadrada"},
    {L"mainleft", L"Main window on the left", L"Principal à esquerda"},
    {L"maintop", L"Main window on top", L"Principal em cima"}};
static const CfgOpt kOptNewWin[] = {{L"mouse", L"On the monitor with the mouse", L"No monitor do mouse"},
                                    {L"primary", L"Always on the primary monitor", L"Sempre no monitor principal"},
                                    {L"app", L"Where the app opens them", L"Onde o app abrir"}};
static const CfgOpt kOptCut[] = {{L"full", L"The whole screen", L"A tela inteira"}, {L"threequarters", L"Three quarters of the screen", L"Três quartos da tela"},
                                 {L"twothirds", L"Two thirds of the screen", L"Dois terços da tela"}, {L"half", L"Half the screen", L"Meia tela"},
                                 {L"third", L"A third of the screen", L"Um terço da tela"}};
static const CfgOpt kOptStop[] = {{L"segment", L"On a whole segment", L"Num trecho inteiro"},
                                  {L"window", L"On a window's edge (smooth scrolling)", L"Na borda de uma janela (rolagem contínua)"},
                                  {L"free", L"Wherever it stops (smooth scrolling)", L"Onde parar (rolagem contínua)"}};
static const CfgOpt kOptColW[] = {{L"layout", L"As the layout says (two columns: half, three: a third)", L"Pelo layout (duas colunas: metade, três: um terço)"},
                                  {L"half", L"Half the screen", L"Meia tela"}, {L"third", L"A third of the screen", L"Um terço da tela"},
                                  {L"twothirds", L"Two thirds of the screen", L"Dois terços da tela"},
                                  {L"full", L"The whole screen", L"A tela inteira"},
                                  {L"app", L"The size the app opens with", L"O tamanho com que o app abre"}};
static const CfgOpt kOptCorners[] = {{L"default", L"Windows default", L"Padrão do Windows"}, {L"round", L"Rounded", L"Arredondados"},
                                     {L"small", L"Slightly rounded", L"Pouco arredondados"}, {L"square", L"Square", L"Quadrados"}};
static const CfgOpt kOptBorderStyle[] = {{L"static", L"Solid", L"Fixa"}, {L"pulse", L"Pulse", L"Pulsar"},
                                         {L"rainbow", L"Rainbow", L"Arco-íris"}, {L"gradient", L"Gradient", L"Degradê"}};
static const CfgOpt kOptRadial[] = {{L"off", L"Off", L"Desligado"}, {L"right", L"Hold the right button", L"Segurar o botão direito"},
                                    {L"middle", L"Hold the middle button", L"Segurar o botão do meio"},
                                    {L"altleft", L"Alt + hold the left button", L"Alt + segurar o botão esquerdo"},
                                    {L"winleft", L"Win + hold the left button", L"Win + segurar o botão esquerdo"}};
static const CfgOpt kOptDragKey[] = {{L"alt", L"Alt", L"Alt"}, {L"win", L"Win", L"Win"}, {L"ctrlalt", L"Ctrl + Alt", L"Ctrl + Alt"}};
static const CfgOpt kOptRadialTheme[] = {{L"liquid", L"Liquid glass", L"Vidro líquido"}, {L"glass", L"Frosted glass", L"Vidro fosco"},
                                         {L"classic", L"Classic", L"Clássico"}};
static const CfgOpt kOptRadialColors[] = {{L"border", L"Same as the border", L"As mesmas da borda"}, {L"custom", L"Custom", L"Personalizadas"}};
static const CfgOpt kOptPreset[] = {{L"fluid", L"Fluid (eases into place)", L"Fluida (desacelera até o lugar)"},
                                    {L"smooth", L"Smooth (slower and even)", L"Suave (mais lenta e uniforme)"},
                                    {L"quick", L"Quick", L"Rápida"},
                                    {L"glide", L"Glide (new windows come from the right)", L"Deslizar (janelas novas entram pela direita)"},
                                    {L"bounce", L"Soft bounce (goes a little past and settles)", L"Quique suave (passa um pouco e volta)"},
                                    {L"off", L"No animation", L"Sem animação"}};
#define OPTS(a) a, (int)(sizeof(a) / sizeof(a[0]))

static const CfgDef kCfg[] = {
    // Geral
    {SEC_GENERAL, CK_BOOL, L"general.gridOn", L"1", L"Automatic grid", L"Grade automática",
     L"Windows arrange themselves on each screen (Komorebi).", L"As janelas se organizam sozinhas em cada tela (Komorebi).", 0, 0, nullptr, nullptr, 0, DEP_NONE},
    {SEC_GENERAL, CK_BOOL, L"general.canvasOn", L"1", L"Endless desktop", L"Área de trabalho sem fim",
     L"Slide sideways between screen-sized segments (niri).", L"Deslize para os lados entre trechos do tamanho da tela (niri).", 0, 0, nullptr, nullptr, 0, DEP_NONE},
    {SEC_GENERAL, CK_BOOL, L"general.bordersOn", L"1", L"Focus border", L"Borda da janela em foco",
     L"A colored border around the active window (Tacky Borders).", L"Uma borda colorida em volta da janela ativa (Tacky Borders).", 0, 0, nullptr, nullptr, 0, DEP_NONE},
    {SEC_GENERAL, CK_BOOL, L"general.mouseOn", L"0", L"Mouse moves and resizes", L"Mover e redimensionar com o mouse",
     L"Alt + drag anywhere in a window (AltSnap).", L"Alt + arrastar em qualquer ponto da janela (AltSnap).", 0, 0, nullptr, nullptr, 0, DEP_NONE},
    {SEC_GENERAL, CK_CHOICE, L"general.language", L"auto", L"Language", L"Idioma", L"Of the settings panel and the tray menu.",
     L"Do painel de configurações e do menu da bandeja.", 0, 0, nullptr, OPTS(kOptLang), DEP_NONE},
    {SEC_GENERAL, CK_BOOL, L"general.trayIcon", L"1", L"Icon in the tray", L"Ícone na bandeja",
     L"Click it to open the settings panel; right-click to turn parts on or off.", L"Clique para abrir o painel de configurações; com o botão direito, liga ou desliga as partes.",
     0, 0, nullptr, nullptr, 0, DEP_NONE},

    // Grade
    {SEC_GRID, CK_CHOICE, L"grid.layout", L"auto", L"Layout", L"Layout", L"How the windows of a screen are arranged. With smooth scrolling: how many windows each column of the row stacks.",
     L"Como as janelas de uma tela são organizadas. Na rolagem contínua: quantas janelas cada coluna da fila empilha.", 0, 0, nullptr, OPTS(kOptLayout), DEP_GRID},
    {SEC_GRID, CK_CHOICE, L"grid.newWindows", L"mouse", L"New windows open", L"Janelas novas abrem",
     L"Which monitor a new window goes to (Chrome, for example, opens it next to its last window).",
     L"Em qual monitor uma janela nova fica (o Chrome, por exemplo, abre perto da última janela dele).", 0, 0, nullptr,
     OPTS(kOptNewWin), DEP_GRID},
    {SEC_GRID, CK_INT, L"grid.gap", L"10", L"Gap between windows", L"Espaço entre janelas", nullptr, nullptr, 0, 60, L"px", nullptr, 0, DEP_GRID},
    {SEC_GRID, CK_INT, L"grid.padding", L"12", L"Screen edge margin", L"Margem da borda da tela", nullptr, nullptr, 0, 80, L"px", nullptr, 0, DEP_GRID},
    {SEC_GRID, CK_INT, L"grid.marginBottom", L"0", L"Space at the bottom", L"Espaço embaixo",
     L"0 = follow the taskbar. Raise it if a dock from another mod covers windows.",
     L"0 = acompanha a barra de tarefas. Aumente se a dock de outro mod cobrir as janelas.", 0, 200, L"px", nullptr, 0, DEP_GRID},
    {SEC_GRID, CK_CHOICE, L"grid.corners", L"default", L"Window corners", L"Cantos das janelas", nullptr, nullptr, 0, 0, nullptr,
     OPTS(kOptCorners), DEP_GRID},
    {SEC_GRID, CK_BOOL, L"grid.keepMaximized", L"0", L"Keep maximized windows maximized", L"Manter janelas maximizadas",
     L"Off: a maximized window takes its own segment (or goes back to the grid).",
     L"Desligado: uma janela maximizada ganha um trecho só dela (ou volta para a grade).", 0, 0, nullptr, nullptr, 0, DEP_GRID},
    {SEC_GRID, CK_BOOL, L"grid.ownedWindows", L"0", L"Secondary windows join the grid", L"Janelas secundárias entram na grade",
     L"Windows that belong to another window of the same app (tool panels, secondary windows). Dialogs stay out.",
     L"Janelas que pertencem a outra janela do mesmo app (painéis, janelas secundárias). Caixas de diálogo ficam fora.",
     0, 0, nullptr, nullptr, 0, DEP_GRID},
    {SEC_GRID, CK_INT, L"grid.smallWindows", L"0", L"Small windows stay out", L"Janelas pequenas ficam fora",
     L"A window that opens narrower or shorter than this floats instead of joining the grid. 0 = off.",
     L"Uma janela que abre mais estreita ou mais baixa que isto fica solta em vez de entrar na grade. 0 = desligado.",
     0, 1200, L"px", nullptr, 0, DEP_GRID},
    {SEC_GRID, CK_TEXT, L"grid.ignoreList", L"", L"Apps that stay out of the grid", L"Apps que ficam fora da grade",
     L"Program names separated by ;  e.g. obs64;spotify", L"Nomes dos programas separados por ;  ex.: obs64;spotify", 0, 0, nullptr, nullptr, 0, DEP_GRID},

    // Área sem fim
    {SEC_ENDLESS, CK_CHOICE, L"endless.stop", L"segment", L"Scrolling stops", L"A rolagem para",
     L"Smooth scrolling turns the desktop into an endless row of columns, each window as wide as you make it.",
     L"Na rolagem contínua, a área vira uma fila sem fim de colunas, cada janela da largura que você quiser.", 0, 0, nullptr, OPTS(kOptStop), DEP_CANVAS},
    {SEC_ENDLESS, CK_CHOICE, L"endless.cut", L"full", L"Width of each segment", L"Largura de cada trecho",
     L"Narrower than the screen: you see more than one segment at a time, each with its own grid.",
     L"Menor que a tela: você vê mais de um trecho por vez, cada um com a sua grade.", 0, 0, nullptr, OPTS(kOptCut), DEP_SEGMENTS},
    {SEC_ENDLESS, CK_CHOICE, L"endless.colWidth", L"layout", L"Width of a new column", L"Largura de uma coluna nova",
     L"Smooth scrolling: how wide a window starts in the row (when it opens, or when the mod starts with windows open). The two and three column layouts always use half and a third.",
     L"Rolagem contínua: com que largura uma janela começa na fila (ao abrir, ou quando o mod inicia com janelas abertas). Os layouts de duas e três colunas usam sempre metade e um terço.",
     0, 0, nullptr, OPTS(kOptColW), DEP_SMOOTH},
    {SEC_ENDLESS, CK_BOOL, L"endless.wheel", L"1", L"Scroll sideways over the desktop", L"Rolar para os lados sobre a área de trabalho",
     L"Shift + mouse wheel, touchpad or tilt wheel.", L"Shift + roda do mouse, touchpad ou roda inclinável.", 0, 0, nullptr, nullptr, 0, DEP_CANVAS},
    {SEC_ENDLESS, CK_BOOL, L"endless.middleDrag", L"1", L"Drag the desktop with the middle button", L"Arrastar a área de trabalho com o botão do meio",
     nullptr, nullptr, 0, 0, nullptr, nullptr, 0, DEP_CANVAS},
    {SEC_ENDLESS, CK_BOOL, L"endless.followFocus", L"1", L"Follow the active window", L"Acompanhar a janela ativa",
     L"Clicking a window in the taskbar slides to its segment.", L"Clicar numa janela na barra de tarefas desliza até o trecho dela.", 0, 0, nullptr,
     nullptr, 0, DEP_CANVAS},
    {SEC_ENDLESS, CK_BOOL, L"endless.altTab", L"1", L"Alt+Tab takes you to the window", L"Alt+Tab leva até a janela",
     L"A window outside the grid comes to the segment on screen.", L"Uma janela fora da grade vem para o trecho que está na tela.", 0, 0, nullptr,
     nullptr, 0, DEP_CANVAS},
    {SEC_ENDLESS, CK_BOOL, L"endless.overview", L"1", L"Zoom out when changing segments", L"Afastar a visão ao trocar de trecho",
     L"With the arrow shortcuts: see everything, release the keys to dive in. Off: they slide the desktop like Shift + wheel.", L"Pelos atalhos de seta: vê tudo e mergulha ao soltar as teclas. Desligado: eles deslizam a área de trabalho como Shift + roda.", 0, 0,
     nullptr, nullptr, 0, DEP_CANVAS},
    {SEC_ENDLESS, CK_BOOL, L"endless.seamless", L"1", L"Overview as one continuous screen", L"Visão afastada como uma tela contínua",
     L"Off: each segment is a separate panel.", L"Desligado: cada trecho vira um painel separado.", 0, 0, nullptr, nullptr, 0, DEP_CANVAS},
    {SEC_ENDLESS, CK_BOOL, L"endless.indicator", L"1", L"Show the segment indicator", L"Mostrar o indicador de trechos", nullptr, nullptr, 0, 0,
     nullptr, nullptr, 0, DEP_CANVAS},
    {SEC_ENDLESS, CK_TEXT, L"endless.pinned", L"", L"Apps that never leave the screen", L"Apps que nunca saem da tela",
     L"They stay put when you slide. Separated by ;  e.g. obs64;spotify", L"Ficam parados quando você desliza. Separados por ;  ex.: obs64;spotify", 0,
     0, nullptr, nullptr, 0, DEP_CANVAS},

    // Bordas
    {SEC_BORDERS, CK_COLOR, L"borders.color", L"7B8CFF", L"Color", L"Cor", nullptr, nullptr, 0, 0, nullptr, nullptr, 0, DEP_BORDER},
    {SEC_BORDERS, CK_CHOICE, L"borders.style", L"static", L"Effect", L"Efeito", nullptr, nullptr, 0, 0, nullptr, OPTS(kOptBorderStyle), DEP_BORDER},
    {SEC_BORDERS, CK_COLOR, L"borders.color2", L"FF5CE1", L"Second gradient color", L"Segunda cor do degradê", nullptr, nullptr, 0, 0, nullptr, nullptr,
     0, DEP_BORDER_GRAD},
    {SEC_BORDERS, CK_INT, L"borders.speed", L"4", L"Seconds per cycle", L"Segundos por ciclo", nullptr, nullptr, 1, 20, L"s", nullptr, 0,
     DEP_BORDER_ANIM},
    {SEC_BORDERS, CK_INT, L"borders.width", L"1", L"Width", L"Largura", nullptr, nullptr, 1, 20, L"px", nullptr, 0, DEP_BORDER},
    {SEC_BORDERS, CK_INT, L"borders.glow", L"0", L"Glow", L"Brilho", nullptr, nullptr, 0, 40, L"px", nullptr, 0, DEP_BORDER},
    {SEC_BORDERS, CK_INT, L"borders.radius", L"8", L"Corner radius", L"Raio dos cantos", nullptr, nullptr, 0, 40, L"px", nullptr, 0, DEP_BORDER},

    // Mouse
    {SEC_MOUSE, CK_CHOICE, L"mouse.dragKey", L"alt", L"Key for moving and resizing", L"Tecla para mover e redimensionar",
     L"Change it if Alt + drag is already used by your design or 3D apps.",
     L"Troque se Alt + arrastar já for usado pelos seus apps de design ou 3D.", 0, 0, nullptr, OPTS(kOptDragKey), DEP_MOUSE},
    {SEC_MOUSE, CK_BOOL, L"mouse.move", L"1", L"Move with the key + left button", L"Mover com a tecla + botão esquerdo",
     L"Pulls the window out of the grid.", L"Tira a janela da grade.", 0, 0, nullptr, nullptr, 0, DEP_MOUSE},
    {SEC_MOUSE, CK_BOOL, L"mouse.resize", L"1", L"Resize with the key + right button", L"Redimensionar com a tecla + botão direito", nullptr, nullptr, 0,
     0, nullptr, nullptr, 0, DEP_MOUSE},
    {SEC_MOUSE, CK_CHOICE, L"mouse.radial", L"off", L"Radial menu", L"Menu radial", L"Hold, then point to where the window goes.",
     L"Segure e aponte para onde a janela vai.", 0, 0, nullptr, OPTS(kOptRadial), DEP_RADIAL_MENU},
    {SEC_MOUSE, CK_CHOICE, L"mouse.radialTheme", L"liquid", L"Ring theme", L"Tema do anel", nullptr, nullptr, 0, 0, nullptr, OPTS(kOptRadialTheme),
     DEP_RADIAL},
    {SEC_MOUSE, CK_CHOICE, L"mouse.radialColors", L"border", L"Ring colors", L"Cores do anel", nullptr, nullptr, 0, 0, nullptr, OPTS(kOptRadialColors),
     DEP_RADIAL},
    {SEC_MOUSE, CK_COLOR, L"mouse.ringColor", L"FFFFFF", L"Ring color", L"Cor do anel", nullptr, nullptr, 0, 0, nullptr, nullptr, 0, DEP_RADIAL_CUSTOM},
    {SEC_MOUSE, CK_COLOR, L"mouse.selColor", L"7B8CFF", L"Selection color", L"Cor da seleção", nullptr, nullptr, 0, 0, nullptr, nullptr, 0,
     DEP_RADIAL_CUSTOM},

    // Animações
    {SEC_ANIM, CK_CHOICE, L"animation.preset", L"fluid", L"Style", L"Estilo", L"Only \"Soft bounce\" goes past the spot; the others stop exactly on it.", L"Só o \"Quique suave\" passa do ponto; os outros param exatamente nele.", 0, 0, nullptr, OPTS(kOptPreset), DEP_NONE},
    {SEC_ANIM, CK_BOOL, L"animation.launchSync", L"1", L"Wait for open/close animations", L"Esperar as animações de abrir e fechar",
     L"For mods like MacOS Minimize Animation.", L"Para mods como o MacOS Minimize Animation.", 0, 0, nullptr, nullptr, 0, DEP_NONE},

    // Atalhos
    {SEC_KEYS, CK_HOTKEY, L"hotkeys.panel", L"Win+Ctrl+Alt+S", L"Open the settings panel", L"Abrir o painel de configurações", nullptr, nullptr, 0, 0, nullptr, nullptr, 0,
     DEP_NONE},
    {SEC_KEYS, CK_HOTKEY, L"hotkeys.layout", L"Win+Ctrl+G", L"Change the layout", L"Trocar o layout",
     L"In smooth scrolling: cycles the window's width (a third, half, two thirds, the whole screen).",
     L"Na rolagem contínua: passa pelas larguras da janela (um terço, metade, dois terços, a tela toda).", 0, 0, nullptr, nullptr, 0,
     DEP_GRID},
    {SEC_KEYS, CK_HOTKEY, L"hotkeys.float", L"Win+Ctrl+T", L"Pull the window out of the grid / back", L"Tirar a janela da grade / devolver", nullptr,
     nullptr, 0, 0, nullptr, nullptr, 0, DEP_GRID},
    {SEC_KEYS, CK_HOTKEY, L"hotkeys.retile", L"Win+Alt+Home", L"Rearrange every window", L"Reorganizar todas as janelas", nullptr, nullptr, 0, 0,
     nullptr, nullptr, 0, DEP_GRID},
    {SEC_KEYS, CK_HOTKEY, L"hotkeys.monocle", L"Win+Alt+F", L"One window at a time (full screen)", L"Uma janela por vez (tela cheia)", nullptr,
     nullptr, 0, 0, nullptr, nullptr, 0, DEP_GRID},
    {SEC_KEYS, CK_ARROWS, L"hotkeys.swap", L"Win+Alt", L"Swap the window with a neighbor", L"Trocar a janela de lugar com a vizinha",
     L"These keys + an arrow. In smooth scrolling: ←/→ move its column along the row, ↑/↓ make the column wider or narrower.",
     L"Estas teclas + uma seta. Na rolagem contínua: ←/→ andam com a coluna dela na fila, ↑/↓ deixam a coluna mais larga ou estreita.", 0, 0, nullptr, nullptr, 0, DEP_GRID},
    {SEC_KEYS, CK_ARROWS, L"hotkeys.stack", L"Win+Ctrl+Shift", L"Stack windows in a column (smooth scrolling)",
     L"Empilhar janelas numa coluna (rolagem contínua)",
     L"These keys + an arrow, like niri: ←/→ put the window into the neighboring column, or take it out of its column; ↑/↓ move it up or down in the column.",
     L"Estas teclas + uma seta, como no niri: ←/→ põem a janela na coluna vizinha ou a tiram da coluna; ↑/↓ a sobem ou descem na coluna.", 0, 0,
     nullptr, nullptr, 0, DEP_GRID},
    {SEC_KEYS, CK_HOTKEY, L"hotkeys.prev", L"Win+Ctrl+Alt+Left", L"Previous segment", L"Trecho anterior", L"Zooms out to pick a segment. With zooming out off: slides like Shift + wheel.", L"Afasta a visão para escolher o trecho. Com o afastamento desligado: desliza como Shift + roda.", 0, 0, nullptr, nullptr, 0,
     DEP_CANVAS},
    {SEC_KEYS, CK_HOTKEY, L"hotkeys.next", L"Win+Ctrl+Alt+Right", L"Next segment", L"Próximo trecho", L"Zooms out to pick a segment. With zooming out off: slides like Shift + wheel.", L"Afasta a visão para escolher o trecho. Com o afastamento desligado: desliza como Shift + roda.", 0, 0, nullptr, nullptr, 0,
     DEP_CANVAS},
    {SEC_KEYS, CK_HOTKEY, L"hotkeys.home", L"Win+Ctrl+Alt+Home", L"Back to the first segment", L"Voltar ao primeiro trecho", nullptr, nullptr, 0, 0,
     nullptr, nullptr, 0, DEP_CANVAS},
    {SEC_KEYS, CK_HOTKEY, L"hotkeys.overview", L"Win+Ctrl+Alt+Up", L"Overview to organize", L"Visão afastada para organizar",
     L"Drag windows between segments (smooth scrolling: drop on the middle of a window to stack them), G changes the layout, Esc goes back.",
     L"Arraste janelas entre trechos (na rolagem contínua: solte no meio de uma janela para empilhar), G troca o layout, Esc volta.", 0, 0,
     nullptr, nullptr, 0, DEP_CANVAS},
    {SEC_KEYS, CK_HOTKEY, L"hotkeys.moveNext", L"Win+Ctrl+Alt+Shift+Right", L"Send the window to the next segment",
     L"Mandar a janela para o próximo trecho", L"In smooth scrolling: one place forward in the row.", L"Na rolagem contínua: um lugar à frente na fila.", 0, 0, nullptr, nullptr, 0, DEP_CANVAS},
    {SEC_KEYS, CK_HOTKEY, L"hotkeys.movePrev", L"Win+Ctrl+Alt+Shift+Left", L"Send the window to the previous segment",
     L"Mandar a janela para o trecho anterior", L"In smooth scrolling: one place back in the row.", L"Na rolagem contínua: um lugar atrás na fila.", 0, 0, nullptr, nullptr, 0, DEP_CANVAS},
    {SEC_KEYS, CK_ARROWS, L"hotkeys.arrangements", L"Win+Ctrl+Alt", L"Arrangements", L"Arranjos",
     L"These keys + 1, 2 or 3 put the open windows back as saved; + Shift saves the current arrangement. Also in the tray menu.",
     L"Estas teclas + 1, 2 ou 3 devolvem as janelas abertas ao arranjo salvo; + Shift salva o arranjo atual. Também no menu da bandeja.",
     0, 0, nullptr, nullptr, 0, DEP_GRID},
    {SEC_KEYS, CK_HOTKEY, L"hotkeys.presentation", L"Win+Ctrl+Alt+P", L"Presentation mode", L"Modo apresentação",
     L"Turns on and off: the view stays where it is, for sharing your screen. Also in the tray menu.",
     L"Liga e desliga: a visão fica parada, para compartilhar a tela. Também no menu da bandeja.", 0, 0, nullptr, nullptr, 0, DEP_CANVAS},

    // Backup e padrões
    {SEC_BACKUP, CK_BUTTON, L"backup.help", L"", L"Help", L"Ajuda", L"What each setting does, in plain words.",
     L"O que cada opção faz, em palavras simples.", 0, 0, nullptr, nullptr, 0, DEP_NONE},
    {SEC_BACKUP, CK_BUTTON, L"backup.testOpen", L"", L"Open a test window", L"Abrir uma janela de teste",
     L"An empty window to try things out. Each click opens one more.", L"Uma janela vazia para testar. Cada clique abre mais uma.", 0, 0, nullptr,
     nullptr, 0, DEP_NONE},
    {SEC_BACKUP, CK_BUTTON, L"backup.testClose", L"", L"Close the test windows", L"Fechar as janelas de teste", nullptr, nullptr, 0, 0, nullptr,
     nullptr, 0, DEP_NONE},
    {SEC_BACKUP, CK_BUTTON, L"backup.save", L"", L"Save a backup", L"Fazer backup", L"Every setting in a .edesktop file.",
     L"Todas as configurações num arquivo .edesktop.", 0, 0, nullptr, nullptr, 0, DEP_NONE},
    {SEC_BACKUP, CK_BUTTON, L"backup.load", L"", L"Restore a backup", L"Restaurar backup", nullptr, nullptr, 0, 0, nullptr, nullptr, 0, DEP_NONE},
    {SEC_BACKUP, CK_BUTTON, L"backup.reset", L"", L"Restore all defaults", L"Restaurar todos os padrões",
     L"Forgets every change made in this panel; the Windhawk settings are used again.",
     L"Esquece tudo o que foi mudado neste painel; voltam a valer as configurações do Windhawk.", 0, 0, nullptr, nullptr, 0, DEP_NONE},
    {SEC_BACKUP, CK_INFO, L"backup.info", L"", L"Changes made here sit on top of the Windhawk settings. Changing a setting later in Windhawk makes Windhawk's value count again.",
     L"O que você muda aqui fica por cima das configurações do Windhawk. Se depois você mudar uma configuração no Windhawk, a do Windhawk volta a valer.",
     nullptr, nullptr, 0, 0, nullptr, nullptr, 0, DEP_NONE},
};
static const int kCfgCount = (int)(sizeof(kCfg) / sizeof(kCfg[0]));

static bool CfgHasValue(const CfgDef& d) { return d.k != CK_BUTTON && d.k != CK_INFO; }
static bool CfgIsString(const CfgDef& d) { return d.k != CK_BOOL && d.k != CK_INT; }

static std::mutex g_cfgLock;
static std::unordered_map<std::wstring, std::wstring> g_cfgVals;  // valor em uso de cada configuração

static const CfgDef* CfgFind(PCWSTR key) {
    for (int i = 0; i < kCfgCount; i++)
        if (!wcscmp(kCfg[i].key, key)) return &kCfg[i];
    return nullptr;
}

// nomes dos valores guardados: "v_grid_gap" (o valor do painel) e "b_grid_gap" (o do Windhawk que ele substituiu)
static std::wstring CfgStoreName(PCWSTR prefix, PCWSTR key) {
    std::wstring n = prefix;
    for (const wchar_t* p = key; *p; p++) n += *p == L'.' ? L'_' : *p;
    return n;
}

// The longest value kept (a stored value that doesn't fit the buffer would read back as missing).
static const size_t kCfgMaxStored = 8000;

// Held across CfgReload and CfgSet, so a reload can't run between the two writes of a change and drop it.
static std::recursive_mutex g_cfgStoreLock;

static bool CfgGetStored(const std::wstring& name, std::wstring* out) {
    std::vector<wchar_t> buf(kCfgMaxStored + 8, L'\0');
    buf[0] = L'\x01';
    Wh_GetStringValue(name.c_str(), buf.data(), buf.size());
    if (buf[0] == L'\x01') return false;  // não existe
    // o Windhawk devolve "" para um valor que não existe: por isso todo valor guardado começa com '='
    if (buf[0] != L'=') return false;
    *out = buf.data() + 1;
    return true;
}

static std::wstring CfgWindhawk(const CfgDef& d) {
    if (!CfgIsString(d)) return std::to_wstring(Wh_GetIntSetting(d.key));
    PCWSTR v = Wh_GetStringSetting(d.key);
    std::wstring s = v ? v : L"";
    if (v) Wh_FreeStringSetting(v);
    return s;
}

// Relê tudo (no início, quando as configurações do Windhawk mudam e depois de uma mudança no painel).
static void CfgReload() {
    std::lock_guard<std::recursive_mutex> storeLock(g_cfgStoreLock);
    std::unordered_map<std::wstring, std::wstring> vals;
    for (int i = 0; i < kCfgCount; i++) {
        const CfgDef& d = kCfg[i];
        if (!CfgHasValue(d)) continue;
        std::wstring wh = CfgWindhawk(d), mine, base;
        const bool hasMine = CfgGetStored(CfgStoreName(L"v_", d.key), &mine);
        const bool hasBase = CfgGetStored(CfgStoreName(L"b_", d.key), &base);
        if (hasMine && hasBase && base == wh) {
            vals[d.key] = mine;
        } else {
            vals[d.key] = wh;
            // a mudança feita depois no Windhawk aposenta a do painel de vez; sem isso, voltar a opção do
            // Windhawk ao valor antigo fazia o valor do painel valer de novo (e a mudança "não fazia nada")
            if (hasMine || hasBase) {
                Wh_DeleteValue(CfgStoreName(L"v_", d.key).c_str());
                Wh_DeleteValue(CfgStoreName(L"b_", d.key).c_str());
            }
        }
    }
    std::lock_guard<std::mutex> lock(g_cfgLock);
    g_cfgVals.swap(vals);
}

static std::wstring CfgStr(PCWSTR key) {
    std::lock_guard<std::mutex> lock(g_cfgLock);
    auto it = g_cfgVals.find(key);
    if (it != g_cfgVals.end()) return it->second;
    const CfgDef* d = CfgFind(key);
    return d && d->def ? d->def : L"";
}

static int CfgInt(PCWSTR key) { return _wtoi(CfgStr(key).c_str()); }
static bool CfgBool(PCWSTR key) { return CfgInt(key) != 0; }

// "Largura de cada trecho" em % da tela.
static int CfgCutPct() {
    const std::wstring v = CfgStr(L"endless.cut");
    if (v == L"threequarters") return 75;
    if (v == L"twothirds") return 67;
    if (v == L"half") return 50;
    if (v == L"third") return 33;
    return 100;
}

// Mudança feita no painel: guarda o valor e o do Windhawk que ele substitui.
static void CfgSet(PCWSTR key, const std::wstring& valueIn) {
    std::lock_guard<std::recursive_mutex> storeLock(g_cfgStoreLock);
    const CfgDef* d = CfgFind(key);
    if (!d || !CfgHasValue(*d)) return;
    const std::wstring value = valueIn.substr(0, kCfgMaxStored - 1);
    const std::wstring wh = CfgWindhawk(*d);
    Wh_SetStringValue(CfgStoreName(L"v_", key).c_str(), (L"=" + value).c_str());
    Wh_SetStringValue(CfgStoreName(L"b_", key).c_str(), (L"=" + wh).c_str());
    std::lock_guard<std::mutex> lock(g_cfgLock);
    g_cfgVals[key] = value;
}

static void CfgResetAll() {
    std::lock_guard<std::recursive_mutex> storeLock(g_cfgStoreLock);
    for (int i = 0; i < kCfgCount; i++) {
        if (!CfgHasValue(kCfg[i])) continue;
        Wh_DeleteValue(CfgStoreName(L"v_", kCfg[i].key).c_str());
        Wh_DeleteValue(CfgStoreName(L"b_", kCfg[i].key).c_str());
    }
    CfgReload();
}

// Panel and tray texts in Spanish, French, German, Italian and Simplified Chinese, looked up by the English text
// (English and Portuguese live next to each setting). A text missing here shows in English.
struct TrRow { PCWSTR en; PCWSTR t[5]; };
static const TrRow kTrRows[] = {
    {L"General", {L"General", L"Général", L"Allgemein", L"Generale", L"常规"}},
    {L"Turn each part of the mod on or off.", {L"Activa o desactiva cada parte del mod.", L"Activez ou désactivez chaque partie du mod.", L"Jeden Teil des Mods ein- oder ausschalten.", L"Attiva o disattiva ogni parte della mod.", L"开启或关闭模组的每个部分。"}},
    {L"Grid", {L"Cuadrícula", L"Grille", L"Raster", L"Griglia", L"网格"}},
    {L"Windows arrange themselves, like Komorebi.", {L"Las ventanas se ordenan solas, como en Komorebi.", L"Les fenêtres s’organisent toutes seules, comme dans Komorebi.", L"Fenster ordnen sich von selbst an, wie bei Komorebi.", L"Le finestre si dispongono da sole, come in Komorebi.", L"窗口自动排列，类似 Komorebi。"}},
    {L"Borders", {L"Bordes", L"Bordures", L"Rahmen", L"Bordi", L"边框"}},
    {L"A border around the window in focus, like Tacky Borders.", {L"Un borde alrededor de la ventana activa, como en Tacky Borders.", L"Une bordure autour de la fenêtre active, comme dans Tacky Borders.", L"Ein Rahmen um das aktive Fenster, wie bei Tacky Borders.", L"Un bordo attorno alla finestra attiva, come in Tacky Borders.", L"在活动窗口周围显示边框，类似 Tacky Borders。"}},
    {L"Animations", {L"Animaciones", L"Animations", L"Animationen", L"Animazioni", L"动画"}},
    {L"How windows move into place.", {L"Cómo las ventanas llegan a su lugar.", L"Comment les fenêtres rejoignent leur place.", L"Wie Fenster an ihren Platz gleiten.", L"Come le finestre raggiungono il loro posto.", L"窗口如何移动到位。"}},
    {L"Automatic grid", {L"Cuadrícula automática", L"Grille automatique", L"Automatisches Raster", L"Griglia automatica", L"自动网格"}},
    {L"Windows arrange themselves on each screen (Komorebi).", {L"Las ventanas se ordenan solas en cada pantalla (Komorebi).", L"Les fenêtres s’organisent toutes seules sur chaque écran (Komorebi).", L"Fenster ordnen sich auf jedem Bildschirm von selbst an (Komorebi).", L"Le finestre si dispongono da sole su ogni schermo (Komorebi).", L"窗口在每个屏幕上自动排列（Komorebi）。"}},
    {L"Endless desktop", {L"Escritorio sin fin", L"Bureau sans fin", L"Endloser Desktop", L"Desktop infinito", L"无尽桌面"}},
    {L"Slide sideways between screen-sized segments (niri).", {L"Deslízate de lado entre tramos del tamaño de la pantalla (niri).", L"Glissez latéralement entre des segments de la taille de l’écran (niri).", L"Seitlich zwischen bildschirmgroßen Abschnitten gleiten (niri).", L"Scorri di lato tra sezioni grandi quanto lo schermo (niri).", L"在屏幕大小的分段之间横向滑动（niri）。"}},
    {L"Focus border", {L"Borde de foco", L"Bordure de focus", L"Fokusrahmen", L"Bordo di focus", L"焦点边框"}},
    {L"A colored border around the active window (Tacky Borders).", {L"Un borde de color alrededor de la ventana activa (Tacky Borders).", L"Une bordure colorée autour de la fenêtre active (Tacky Borders).", L"Ein farbiger Rahmen um das aktive Fenster (Tacky Borders).", L"Un bordo colorato attorno alla finestra attiva (Tacky Borders).", L"活动窗口周围的彩色边框（Tacky Borders）。"}},
    {L"Mouse moves and resizes", {L"Mover y redimensionar con el mouse", L"Déplacer et redimensionner à la souris", L"Mit der Maus verschieben und skalieren", L"Sposta e ridimensiona con il mouse", L"用鼠标移动和调整大小"}},
    {L"Alt + drag anywhere in a window (AltSnap).", {L"Alt + arrastrar en cualquier parte de una ventana (AltSnap).", L"Alt + glisser n’importe où dans une fenêtre (AltSnap).", L"Alt + an beliebiger Stelle eines Fensters ziehen (AltSnap).", L"Alt + trascina in qualsiasi punto di una finestra (AltSnap).", L"Alt + 在窗口任意位置拖动（AltSnap）。"}},
    {L"Language", {L"Idioma", L"Langue", L"Sprache", L"Lingua", L"语言"}},
    {L"Of the settings panel and the tray menu.", {L"Del panel de configuración y del menú de la bandeja.", L"Du panneau de réglages et du menu de la zone de notification.", L"Des Einstellungsfensters und des Infobereich-Menüs.", L"Del pannello delle impostazioni e del menu dell’area di notifica.", L"设置面板和托盘菜单的语言。"}},
    {L"Icon in the tray", {L"Icono en la bandeja", L"Icône dans la zone de notification", L"Symbol im Infobereich", L"Icona nell’area di notifica", L"托盘图标"}},
    {L"Click it to open the settings panel; right-click to turn parts on or off.", {L"Haz clic para abrir el panel; clic derecho para activar o desactivar partes.", L"Cliquez pour ouvrir le panneau ; clic droit pour activer ou désactiver des parties.", L"Klicken öffnet das Einstellungsfenster; Rechtsklick schaltet Teile ein oder aus.", L"Fai clic per aprire il pannello; clic destro per attivare o disattivare le parti.", L"单击打开设置面板；右键单击开启或关闭各部分。"}},
    {L"Layout", {L"Diseño", L"Disposition", L"Layout", L"Layout", L"布局"}},
    {L"How the windows of a screen are arranged. With smooth scrolling: how many windows each column of the row stacks.", {L"Cómo se ordenan las ventanas de una pantalla. Con desplazamiento continuo: cuántas ventanas apila cada columna de la fila.", L"Comment les fenêtres d’un écran sont disposées. En défilement continu : combien de fenêtres chaque colonne de la rangée empile.", L"Wie die Fenster eines Bildschirms angeordnet werden. Bei fließendem Scrollen: wie viele Fenster jede Spalte der Reihe stapelt.", L"Come sono disposte le finestre di uno schermo. Con lo scorrimento continuo: quante finestre impila ogni colonna della fila.", L"一个屏幕上窗口的排列方式。连续滚动时：每列堆叠多少个窗口。"}},
    {L"New windows open", {L"Las ventanas nuevas se abren", L"Les nouvelles fenêtres s’ouvrent", L"Neue Fenster öffnen sich", L"Le nuove finestre si aprono", L"新窗口打开位置"}},
    {L"Which monitor a new window goes to (Chrome, for example, opens it next to its last window).", {L"A qué monitor va una ventana nueva (Chrome, por ejemplo, la abre junto a su última ventana).", L"Sur quel écran va une nouvelle fenêtre (Chrome, par exemple, l’ouvre à côté de sa dernière fenêtre).", L"Auf welchen Monitor ein neues Fenster kommt (Chrome öffnet es z. B. neben seinem letzten Fenster).", L"Su quale monitor va una nuova finestra (Chrome, per esempio, la apre accanto alla sua ultima finestra).", L"新窗口出现在哪个显示器上（例如 Chrome 会把它打开在上一个窗口旁边）。"}},
    {L"Gap between windows", {L"Espacio entre ventanas", L"Espace entre les fenêtres", L"Abstand zwischen Fenstern", L"Spazio tra le finestre", L"窗口间距"}},
    {L"Screen edge margin", {L"Margen del borde de la pantalla", L"Marge au bord de l’écran", L"Rand zum Bildschirmrand", L"Margine dal bordo dello schermo", L"屏幕边缘边距"}},
    {L"Space at the bottom", {L"Espacio abajo", L"Espace en bas", L"Abstand unten", L"Spazio in basso", L"底部留空"}},
    {L"0 = follow the taskbar. Raise it if a dock from another mod covers windows.", {L"0 = seguir la barra de tareas. Auméntalo si un dock de otro mod tapa ventanas.", L"0 = suivre la barre des tâches. Augmentez-le si le dock d’un autre mod couvre des fenêtres.", L"0 = der Taskleiste folgen. Erhöhen, wenn ein Dock eines anderen Mods Fenster verdeckt.", L"0 = segui la barra delle applicazioni. Aumentalo se il dock di un’altra mod copre le finestre.", L"0 = 跟随任务栏。如果其他模组的程序坞遮挡窗口，请调高。"}},
    {L"Window corners", {L"Esquinas de las ventanas", L"Coins des fenêtres", L"Fensterecken", L"Angoli delle finestre", L"窗口圆角"}},
    {L"Keep maximized windows maximized", {L"Mantener maximizadas las ventanas maximizadas", L"Garder maximisées les fenêtres maximisées", L"Maximierte Fenster maximiert lassen", L"Mantieni ingrandite le finestre ingrandite", L"保持最大化窗口为最大化"}},
    {L"Off: a maximized window takes its own segment (or goes back to the grid).", {L"Desactivado: una ventana maximizada ocupa su propio tramo (o vuelve a la cuadrícula).", L"Désactivé : une fenêtre maximisée prend son propre segment (ou retourne dans la grille).", L"Aus: Ein maximiertes Fenster bekommt einen eigenen Abschnitt (oder kehrt ins Raster zurück).", L"Disattivato: una finestra ingrandita prende una sezione tutta sua (o torna nella griglia).", L"关闭时：最大化的窗口占用自己的分段（或回到网格）。"}},
    {L"Secondary windows join the grid", {L"Las ventanas secundarias entran en la cuadrícula", L"Les fenêtres secondaires entrent dans la grille", L"Nebenfenster kommen ins Raster", L"Le finestre secondarie entrano nella griglia", L"次要窗口进入网格"}},
    {L"Windows that belong to another window of the same app (tool panels, secondary windows). Dialogs stay out.", {L"Ventanas que pertenecen a otra ventana de la misma aplicación (paneles, ventanas secundarias). Los cuadros de diálogo quedan fuera.", L"Fenêtres qui appartiennent à une autre fenêtre de la même application (panneaux, fenêtres secondaires). Les boîtes de dialogue restent à l’écart.", L"Fenster, die zu einem anderen Fenster derselben App gehören (Werkzeugleisten, Nebenfenster). Dialoge bleiben draußen.", L"Finestre che appartengono a un’altra finestra della stessa app (pannelli, finestre secondarie). Le finestre di dialogo restano fuori.", L"属于同一应用另一个窗口的窗口（工具面板、次要窗口）。对话框不进入。"}},
    {L"Small windows stay out", {L"Las ventanas pequeñas quedan fuera", L"Les petites fenêtres restent à l’écart", L"Kleine Fenster bleiben draußen", L"Le finestre piccole restano fuori", L"小窗口不进入网格"}},
    {L"A window that opens narrower or shorter than this floats instead of joining the grid. 0 = off.", {L"Una ventana que se abre más estrecha o más baja que esto flota en vez de entrar en la cuadrícula. 0 = desactivado.", L"Une fenêtre qui s’ouvre plus étroite ou moins haute que cela reste libre au lieu d’entrer dans la grille. 0 = désactivé.", L"Ein Fenster, das schmaler oder niedriger als dieser Wert öffnet, schwebt frei statt ins Raster zu gehen. 0 = aus.", L"Una finestra che si apre più stretta o più bassa di così resta libera invece di entrare nella griglia. 0 = disattivato.", L"打开时宽度或高度小于此值的窗口保持浮动，不进入网格。0 = 关闭。"}},
    {L"Apps that stay out of the grid", {L"Apps que quedan fuera de la cuadrícula", L"Applications hors de la grille", L"Apps außerhalb des Rasters", L"App che restano fuori dalla griglia", L"不进入网格的应用"}},
    {L"Program names separated by ;  e.g. obs64;spotify", {L"Nombres de programa separados por ;  p. ej. obs64;spotify", L"Noms de programmes séparés par ;  ex. obs64;spotify", L"Programmnamen durch ; getrennt, z. B. obs64;spotify", L"Nomi dei programmi separati da ;  es. obs64;spotify", L"程序名以 ; 分隔，例如 obs64;spotify"}},
    {L"Width of each segment", {L"Ancho de cada tramo", L"Largeur de chaque segment", L"Breite jedes Abschnitts", L"Larghezza di ogni sezione", L"每个分段的宽度"}},
    {L"Narrower than the screen: you see more than one segment at a time, each with its own grid.", {L"Más estrecho que la pantalla: ves más de un tramo a la vez, cada uno con su cuadrícula.", L"Plus étroit que l’écran : vous voyez plusieurs segments à la fois, chacun avec sa grille.", L"Schmaler als der Bildschirm: Sie sehen mehrere Abschnitte gleichzeitig, jeder mit eigenem Raster.", L"Più stretta dello schermo: vedi più sezioni alla volta, ognuna con la sua griglia.", L"比屏幕窄：可同时看到多个分段，每个分段有自己的网格。"}},
    {L"Scrolling stops", {L"El desplazamiento se detiene", L"Le défilement s’arrête", L"Das Scrollen hält an", L"Lo scorrimento si ferma", L"滚动停止位置"}},
    {L"Smooth scrolling turns the desktop into an endless row of columns, each window as wide as you make it.", {L"El desplazamiento continuo convierte el escritorio en una fila sin fin de columnas, cada ventana del ancho que quieras.", L"Le défilement continu transforme le bureau en une rangée infinie de colonnes, chaque fenêtre aussi large que vous le voulez.", L"Fließendes Scrollen macht den Desktop zu einer endlosen Reihe von Spalten, jedes Fenster so breit, wie Sie möchten.", L"Lo scorrimento continuo trasforma il desktop in una fila infinita di colonne, ogni finestra larga quanto vuoi.", L"连续滚动会把桌面变成一排无尽的列，每个窗口的宽度由你决定。"}},
    {L"Width of a new column", {L"Ancho de una columna nueva", L"Largeur d’une nouvelle colonne", L"Breite einer neuen Spalte", L"Larghezza di una nuova colonna", L"新列的宽度"}},
    {L"Smooth scrolling: how wide a window starts in the row (when it opens, or when the mod starts with windows open). The two and three column layouts always use half and a third.", {L"Desplazamiento continuo: con qué ancho empieza una ventana en la fila (al abrirse o cuando el mod inicia con ventanas abiertas). Los diseños de dos y tres columnas usan siempre la mitad y un tercio.", L"Défilement continu : la largeur de départ d’une fenêtre dans la rangée (à l’ouverture, ou quand le mod démarre avec des fenêtres ouvertes). Les dispositions à deux et trois colonnes utilisent toujours la moitié et un tiers.", L"Fließendes Scrollen: mit welcher Breite ein Fenster in der Reihe beginnt (beim Öffnen oder wenn der Mod mit offenen Fenstern startet). Die Layouts mit zwei und drei Spalten verwenden immer die Hälfte und ein Drittel.", L"Scorrimento continuo: con quale larghezza parte una finestra nella fila (all’apertura o quando la mod si avvia con finestre aperte). I layout a due e tre colonne usano sempre metà e un terzo.", L"连续滚动：窗口进入行时的起始宽度（打开时，或模组启动时已打开的窗口）。两列和三列布局始终使用一半和三分之一。"}},
    {L"Smooth scrolling: the last window (or the maximized one sent to the end) fills up to the screen's edge, getting smaller as you scroll back and bigger as you come back to it.", {L"Desplazamiento continuo: la última ventana (o la maximizada enviada al final) llega hasta el borde de la pantalla, se achica al volver hacia atrás y crece al llegar a ella.", L"Défilement continu : la dernière fenêtre (ou la fenêtre maximisée envoyée à la fin) va jusqu’au bord de l’écran, rétrécit quand vous revenez en arrière et grandit quand vous la rejoignez.", L"Fließendes Scrollen: Das letzte Fenster (oder das ans Ende geschickte maximierte) reicht bis zum Bildschirmrand, wird beim Zurückscrollen kleiner und beim Hinscrollen wieder größer.", L"Scorrimento continuo: l’ultima finestra (o quella ingrandita mandata in fondo) arriva fino al bordo dello schermo, si rimpicciolisce tornando indietro e cresce quando la raggiungi.", L"连续滚动：最后一个窗口（或被移到末尾的最大化窗口）延伸到屏幕边缘，向回滚动时变小，回到它时变大。"}},
    {L"Scroll sideways over the desktop", {L"Desplazarse de lado sobre el escritorio", L"Défiler latéralement sur le bureau", L"Seitlich über den Desktop scrollen", L"Scorri di lato sul desktop", L"在桌面上横向滚动"}},
    {L"Shift + mouse wheel, touchpad or tilt wheel.", {L"Shift + rueda del mouse, touchpad o rueda inclinable.", L"Maj + molette, pavé tactile ou molette inclinable.", L"Umschalt + Mausrad, Touchpad oder Neigerad.", L"Maiusc + rotellina, touchpad o rotellina inclinabile.", L"Shift + 鼠标滚轮、触控板或倾斜滚轮。"}},
    {L"Drag the desktop with the middle button", {L"Arrastrar el escritorio con el botón central", L"Faire glisser le bureau avec le bouton du milieu", L"Desktop mit der mittleren Taste ziehen", L"Trascina il desktop con il tasto centrale", L"用鼠标中键拖动桌面"}},
    {L"Follow the active window", {L"Seguir la ventana activa", L"Suivre la fenêtre active", L"Dem aktiven Fenster folgen", L"Segui la finestra attiva", L"跟随活动窗口"}},
    {L"Clicking a window in the taskbar slides to its segment.", {L"Al hacer clic en una ventana de la barra de tareas, se desliza hasta su tramo.", L"Cliquer sur une fenêtre dans la barre des tâches fait glisser jusqu’à son segment.", L"Ein Klick auf ein Fenster in der Taskleiste gleitet zu seinem Abschnitt.", L"Facendo clic su una finestra nella barra delle applicazioni si scorre alla sua sezione.", L"在任务栏中单击窗口会滑动到它所在的分段。"}},
    {L"Alt+Tab takes you to the window", {L"Alt+Tab te lleva a la ventana", L"Alt+Tab vous emmène à la fenêtre", L"Alt+Tab führt zum Fenster", L"Alt+Tab ti porta alla finestra", L"Alt+Tab 跳到该窗口"}},
    {L"A window outside the grid comes to the segment on screen.", {L"Una ventana fuera de la cuadrícula viene al tramo en pantalla.", L"Une fenêtre hors de la grille vient dans le segment à l’écran.", L"Ein Fenster außerhalb des Rasters kommt in den sichtbaren Abschnitt.", L"Una finestra fuori dalla griglia arriva nella sezione sullo schermo.", L"网格外的窗口会来到当前屏幕上的分段。"}},
    {L"Zoom out when changing segments", {L"Alejar la vista al cambiar de tramo", L"Dézoomer en changeant de segment", L"Beim Abschnittswechsel herauszoomen", L"Allontana la vista cambiando sezione", L"切换分段时缩小视图"}},
    {L"With the arrow shortcuts: see everything, release the keys to dive in. Off: they slide the desktop like Shift + wheel.", {L"Con los atajos de flechas: ve todo y suelta las teclas para entrar. Desactivado: deslizan el escritorio como Mayús + rueda.", L"Avec les raccourcis fléchés : tout voir, relâchez les touches pour plonger. Désactivé : ils font glisser le bureau comme Maj + molette.", L"Mit den Pfeil-Tastenkürzeln: alles sehen, Tasten loslassen zum Eintauchen. Aus: sie verschieben den Desktop wie Umschalt + Mausrad.", L"Con le scorciatoie a freccia: vedi tutto, rilascia i tasti per entrare. Disattivato: fanno scorrere il desktop come Maiusc + rotellina.", L"使用方向键快捷键：查看全部，松开按键即可进入。关闭时：它们像 Shift + 滚轮一样滑动桌面。"}},
    {L"Overview as one continuous screen", {L"Vista general como una sola pantalla continua", L"Vue d’ensemble en un seul écran continu", L"Übersicht als ein durchgehender Bildschirm", L"Panoramica come un unico schermo continuo", L"概览显示为一个连续屏幕"}},
    {L"Off: each segment is a separate panel.", {L"Desactivado: cada tramo es un panel separado.", L"Désactivé : chaque segment est un panneau séparé.", L"Aus: Jeder Abschnitt ist eine eigene Tafel.", L"Disattivato: ogni sezione è un pannello separato.", L"关闭时：每个分段是单独的面板。"}},
    {L"Show the segment indicator", {L"Mostrar el indicador de tramo", L"Afficher l’indicateur de segment", L"Abschnittsanzeige einblenden", L"Mostra l’indicatore di sezione", L"显示分段指示器"}},
    {L"Apps that never leave the screen", {L"Apps que nunca salen de la pantalla", L"Applications qui ne quittent jamais l’écran", L"Apps, die den Bildschirm nie verlassen", L"App che non lasciano mai lo schermo", L"始终留在屏幕上的应用"}},
    {L"They stay put when you slide. Separated by ;  e.g. obs64;spotify", {L"Se quedan quietas al deslizar. Separadas por ;  p. ej. obs64;spotify", L"Elles restent en place quand vous faites glisser. Séparées par ;  ex. obs64;spotify", L"Sie bleiben beim Gleiten stehen. Durch ; getrennt, z. B. obs64;spotify", L"Restano ferme quando scorri. Separate da ;  es. obs64;spotify", L"滑动时保持不动。以 ; 分隔，例如 obs64;spotify"}},
    {L"Color", {L"Color", L"Couleur", L"Farbe", L"Colore", L"颜色"}},
    {L"Effect", {L"Efecto", L"Effet", L"Effekt", L"Effetto", L"效果"}},
    {L"Second gradient color", {L"Segundo color del degradado", L"Seconde couleur du dégradé", L"Zweite Verlaufsfarbe", L"Secondo colore della sfumatura", L"渐变第二种颜色"}},
    {L"Seconds per cycle", {L"Segundos por ciclo", L"Secondes par cycle", L"Sekunden pro Durchlauf", L"Secondi per ciclo", L"每周期秒数"}},
    {L"Width", {L"Grosor", L"Épaisseur", L"Stärke", L"Spessore", L"宽度"}},
    {L"Glow", {L"Brillo", L"Halo", L"Leuchten", L"Bagliore", L"光晕"}},
    {L"Corner radius", {L"Radio de las esquinas", L"Rayon des coins", L"Eckenradius", L"Raggio degli angoli", L"圆角半径"}},
    {L"Key for moving and resizing", {L"Tecla para mover y redimensionar", L"Touche pour déplacer et redimensionner", L"Taste zum Verschieben und Skalieren", L"Tasto per spostare e ridimensionare", L"移动和调整大小的按键"}},
    {L"Change it if Alt + drag is already used by your design or 3D apps.", {L"Cámbiala si Alt + arrastrar ya lo usan tus aplicaciones de diseño o 3D.", L"Changez-la si Alt + glisser est déjà utilisé par vos applications de design ou 3D.", L"Ändern Sie sie, wenn Alt + Ziehen schon von Ihren Design- oder 3D-Apps verwendet wird.", L"Cambialo se Alt + trascina è già usato dalle tue app di grafica o 3D.", L"如果 Alt + 拖动已被你的设计或 3D 应用占用，请更换。"}},
    {L"Move with the key + left button", {L"Mover con la tecla + botón izquierdo", L"Déplacer avec la touche + bouton gauche", L"Mit der Taste + linker Maustaste verschieben", L"Sposta con il tasto + pulsante sinistro", L"按键 + 左键移动"}},
    {L"Pulls the window out of the grid.", {L"Saca la ventana de la cuadrícula.", L"Sort la fenêtre de la grille.", L"Holt das Fenster aus dem Raster.", L"Estrae la finestra dalla griglia.", L"将窗口拉出网格。"}},
    {L"Resize with the key + right button", {L"Redimensionar con la tecla + botón derecho", L"Redimensionner avec la touche + bouton droit", L"Mit der Taste + rechter Maustaste skalieren", L"Ridimensiona con il tasto + pulsante destro", L"按键 + 右键调整大小"}},
    {L"Radial menu", {L"Menú radial", L"Menu radial", L"Radialmenü", L"Menu radiale", L"环形菜单"}},
    {L"Hold, then point to where the window goes.", {L"Mantén pulsado y apunta adonde va la ventana.", L"Maintenez, puis pointez où va la fenêtre.", L"Gedrückt halten und dorthin zeigen, wo das Fenster hin soll.", L"Tieni premuto, poi indica dove va la finestra.", L"按住，然后指向窗口要去的位置。"}},
    {L"Ring theme", {L"Tema del anillo", L"Thème de l’anneau", L"Ring-Design", L"Tema dell’anello", L"圆环主题"}},
    {L"Ring colors", {L"Colores del anillo", L"Couleurs de l’anneau", L"Ringfarben", L"Colori dell’anello", L"圆环颜色"}},
    {L"Ring color", {L"Color del anillo", L"Couleur de l’anneau", L"Ringfarbe", L"Colore dell’anello", L"圆环颜色"}},
    {L"Selection color", {L"Color de selección", L"Couleur de sélection", L"Auswahlfarbe", L"Colore della selezione", L"选中颜色"}},
    {L"Style", {L"Estilo", L"Style", L"Stil", L"Stile", L"样式"}},
    {L"Only \"Soft bounce\" goes past the spot; the others stop exactly on it.", {L"Solo \"Rebote suave\" pasa del lugar; los demás se detienen justo en él.", L"Seul \"Rebond doux\" dépasse l’emplacement ; les autres s’y arrêtent exactement.", L"Nur \"Sanftes Federn\" schießt über den Platz hinaus; die anderen halten genau dort.", L"Solo \"Rimbalzo morbido\" supera il punto; gli altri si fermano esattamente lì.", L"只有“轻柔回弹”会越过目标位置；其他样式都准确停在那里。"}},
    {L"Wait for open/close animations", {L"Esperar las animaciones de abrir/cerrar", L"Attendre les animations d’ouverture/fermeture", L"Auf Öffnen-/Schließen-Animationen warten", L"Attendi le animazioni di apertura/chiusura", L"等待打开/关闭动画"}},
    {L"For mods like MacOS Minimize Animation.", {L"Para mods como MacOS Minimize Animation.", L"Pour des mods comme MacOS Minimize Animation.", L"Für Mods wie MacOS Minimize Animation.", L"Per mod come MacOS Minimize Animation.", L"适用于 MacOS Minimize Animation 等模组。"}},
    {L"Open the settings panel", {L"Abrir el panel de configuración", L"Ouvrir le panneau de réglages", L"Einstellungsfenster öffnen", L"Apri il pannello delle impostazioni", L"打开设置面板"}},
    {L"Change the layout", {L"Cambiar el diseño", L"Changer de disposition", L"Layout wechseln", L"Cambia layout", L"切换布局"}},
    {L"In smooth scrolling: cycles the window's width (a third, half, two thirds, the whole screen).", {L"En desplazamiento continuo: alterna el ancho de la ventana (un tercio, la mitad, dos tercios, toda la pantalla).", L"En défilement continu : fait varier la largeur de la fenêtre (un tiers, la moitié, deux tiers, tout l’écran).", L"Bei fließendem Scrollen: wechselt die Fensterbreite (ein Drittel, die Hälfte, zwei Drittel, der ganze Bildschirm).", L"Con lo scorrimento continuo: cambia la larghezza della finestra (un terzo, metà, due terzi, tutto lo schermo).", L"连续滚动时：循环切换窗口宽度（三分之一、一半、三分之二、全屏）。"}},
    {L"Pull the window out of the grid / back", {L"Sacar la ventana de la cuadrícula / devolverla", L"Sortir la fenêtre de la grille / l’y remettre", L"Fenster aus dem Raster holen / zurücklegen", L"Togli la finestra dalla griglia / rimettila", L"将窗口移出网格 / 放回"}},
    {L"Rearrange every window", {L"Reordenar todas las ventanas", L"Réorganiser toutes les fenêtres", L"Alle Fenster neu anordnen", L"Riordina tutte le finestre", L"重新排列所有窗口"}},
    {L"One window at a time (full screen)", {L"Una ventana a la vez (pantalla completa)", L"Une fenêtre à la fois (plein écran)", L"Ein Fenster nach dem anderen (Vollbild)", L"Una finestra alla volta (schermo intero)", L"一次一个窗口（全屏）"}},
    {L"Swap the window with a neighbor", {L"Intercambiar la ventana con una vecina", L"Échanger la fenêtre avec une voisine", L"Fenster mit einem Nachbarn tauschen", L"Scambia la finestra con una vicina", L"与相邻窗口交换"}},
    {L"These keys + an arrow. In smooth scrolling: ←/→ move its column along the row, ↑/↓ make the column wider or narrower.", {L"Estas teclas + una flecha. En desplazamiento continuo: ←/→ mueven su columna por la fila, ↑/↓ hacen la columna más ancha o más estrecha.", L"Ces touches + une flèche. En défilement continu : ←/→ déplacent sa colonne dans la rangée, ↑/↓ l’élargissent ou la rétrécissent.", L"Diese Tasten + ein Pfeil. Bei fließendem Scrollen: ←/→ verschieben seine Spalte in der Reihe, ↑/↓ machen die Spalte breiter oder schmaler.", L"Questi tasti + una freccia. Con lo scorrimento continuo: ←/→ spostano la sua colonna nella fila, ↑/↓ la allargano o la restringono.", L"这些按键 + 方向键。连续滚动时：←/→ 在行中移动其所在列，↑/↓ 加宽或缩窄该列。"}},
    {L"Stack windows in a column (smooth scrolling)", {L"Apilar ventanas en una columna (desplazamiento continuo)", L"Empiler des fenêtres dans une colonne (défilement continu)", L"Fenster in einer Spalte stapeln (fließendes Scrollen)", L"Impila finestre in una colonna (scorrimento continuo)", L"在一列中堆叠窗口（连续滚动）"}},
    {L"These keys + an arrow, like niri: ←/→ put the window into the neighboring column, or take it out of its column; ↑/↓ move it up or down in the column.", {L"Estas teclas + una flecha, como en niri: ←/→ meten la ventana en la columna vecina o la sacan de su columna; ↑/↓ la suben o bajan en la columna.", L"Ces touches + une flèche, comme dans niri : ←/→ mettent la fenêtre dans la colonne voisine ou la sortent de sa colonne ; ↑/↓ la montent ou la descendent dans la colonne.", L"Diese Tasten + ein Pfeil, wie bei niri: ←/→ setzen das Fenster in die Nachbarspalte oder holen es aus seiner Spalte; ↑/↓ schieben es in der Spalte nach oben oder unten.", L"Questi tasti + una freccia, come in niri: ←/→ mettono la finestra nella colonna vicina o la tolgono dalla sua colonna; ↑/↓ la spostano su o giù nella colonna.", L"这些按键 + 方向键，与 niri 相同：←/→ 将窗口放入相邻列或移出所在列；↑/↓ 在列中上下移动。"}},
    {L"Previous segment", {L"Tramo anterior", L"Segment précédent", L"Vorheriger Abschnitt", L"Sezione precedente", L"上一个分段"}},
    {L"Zooms out to pick a segment. With zooming out off: slides like Shift + wheel.", {L"Aleja la vista para elegir el tramo. Con el alejamiento desactivado: se desliza como Mayús + rueda.", L"Éloigne la vue pour choisir le segment. Sans l’éloignement : glisse comme Maj + molette.", L"Zoomt heraus, um den Abschnitt zu wählen. Ohne Herauszoomen: gleitet wie Umschalt + Mausrad.", L"Allontana la vista per scegliere il tratto. Senza l’allontanamento: scorre come Maiusc + rotellina.", L"缩小视图以选择段。关闭缩小视图时：像 Shift + 滚轮一样滑动。"}},
    {L"Next segment", {L"Tramo siguiente", L"Segment suivant", L"Nächster Abschnitt", L"Sezione successiva", L"下一个分段"}},
    {L"Back to the first segment", {L"Volver al primer tramo", L"Revenir au premier segment", L"Zurück zum ersten Abschnitt", L"Torna alla prima sezione", L"回到第一个分段"}},
    {L"Overview to organize", {L"Vista general para organizar", L"Vue d’ensemble pour organiser", L"Übersicht zum Ordnen", L"Panoramica per organizzare", L"整理用概览"}},
    {L"Drag windows between segments (smooth scrolling: drop on the middle of a window to stack them), G changes the layout, Esc goes back.", {L"Arrastra ventanas entre tramos (desplazamiento continuo: suéltala en el centro de otra ventana para apilarlas), G cambia el diseño, Esc vuelve.", L"Faites glisser des fenêtres entre segments (défilement continu : déposez-la au milieu d’une autre pour les empiler), G change la disposition, Échap revient.", L"Fenster zwischen Abschnitten ziehen (fließendes Scrollen: auf die Mitte eines anderen Fensters ziehen, um sie zu stapeln), G wechselt das Layout, Esc geht zurück.", L"Trascina le finestre tra le sezioni (scorrimento continuo: rilasciala al centro di un’altra per impilarle), G cambia layout, Esc torna indietro.", L"在分段之间拖动窗口（连续滚动：拖到另一个窗口中间即可堆叠），G 切换布局，Esc 返回。"}},
    {L"Send the window to the next segment", {L"Enviar la ventana al tramo siguiente", L"Envoyer la fenêtre au segment suivant", L"Fenster in den nächsten Abschnitt schicken", L"Manda la finestra alla sezione successiva", L"将窗口发送到下一个分段"}},
    {L"In smooth scrolling: one place forward in the row.", {L"En desplazamiento continuo: un lugar adelante en la fila.", L"En défilement continu : une place plus loin dans la rangée.", L"Bei fließendem Scrollen: einen Platz weiter in der Reihe.", L"Con lo scorrimento continuo: un posto avanti nella fila.", L"连续滚动时：在行中前移一位。"}},
    {L"Arrangements", {L"Disposiciones", L"Dispositions", L"Anordnungen", L"Disposizioni", L"布局方案"}},
    {L"These keys + 1, 2 or 3 put the open windows back as saved; + Shift saves the current arrangement. Also in the tray menu.", {L"Estas teclas + 1, 2 o 3 devuelven las ventanas abiertas a la disposición guardada; + Mayús guarda la disposición actual. También en el menú de la bandeja.", L"Ces touches + 1, 2 ou 3 remettent les fenêtres ouvertes comme enregistré ; + Maj enregistre la disposition actuelle. Aussi dans le menu de la zone de notification.", L"Diese Tasten + 1, 2 oder 3 stellen die offenen Fenster wie gespeichert wieder her; + Umschalt speichert die aktuelle Anordnung. Auch im Infobereich-Menü.", L"Questi tasti + 1, 2 o 3 riportano le finestre aperte come salvato; + Maiusc salva la disposizione attuale. Anche nel menu dell’area di notifica.", L"这些键 + 1、2 或 3 将打开的窗口恢复为保存的布局；再加 Shift 保存当前布局。也可在托盘菜单中使用。"}},
    {L"Arrangement %d", {L"Disposición %d", L"Disposition %d", L"Anordnung %d", L"Disposizione %d", L"布局方案 %d"}},
    {L"Could not be saved.", {L"No se pudo guardar.", L"Impossible d’enregistrer.", L"Konnte nicht gespeichert werden.", L"Impossibile salvare.", L"无法保存。"}},
    {L"Saved.", {L"Guardada.", L"Enregistrée.", L"Gespeichert.", L"Salvata.", L"已保存。"}},
    {L"Windows put back in place.", {L"Ventanas de vuelta en su lugar.", L"Fenêtres remises en place.", L"Fenster wieder an ihrem Platz.", L"Finestre rimesse al loro posto.", L"窗口已恢复到原位。"}},
    {L"Nothing saved in this one yet.", {L"Aún no hay nada guardado aquí.", L"Rien n’est encore enregistré ici.", L"Hier ist noch nichts gespeichert.", L"Qui non è ancora salvato niente.", L"这里还没有保存任何内容。"}},
    {L"Bring back arrangement %d", {L"Volver a la disposición %d", L"Revenir à la disposition %d", L"Anordnung %d wiederherstellen", L"Torna alla disposizione %d", L"恢复布局方案 %d"}},
    {L"Save as arrangement %d", {L"Guardar como disposición %d", L"Enregistrer comme disposition %d", L"Als Anordnung %d speichern", L"Salva come disposizione %d", L"保存为布局方案 %d"}},
    {L"Presentation mode", {L"Modo presentación", L"Mode présentation", L"Präsentationsmodus", L"Modalità presentazione", L"演示模式"}},
    {L"Turns on and off: the view stays where it is, for sharing your screen. Also in the tray menu.", {L"Activa y desactiva: la vista se queda quieta, para compartir la pantalla. También en el menú de la bandeja.", L"Active et désactive : la vue reste immobile, pour partager votre écran. Aussi dans le menu de la zone de notification.", L"Ein und aus: Die Ansicht bleibt stehen, zum Teilen des Bildschirms. Auch im Infobereich-Menü.", L"Attiva e disattiva: la vista resta ferma, per condividere lo schermo. Anche nel menu dell’area di notifica.", L"开启或关闭：视图保持不动，便于共享屏幕。也可在托盘菜单中切换。"}},
    {L"On: the view stays where it is.", {L"Activado: la vista se queda quieta.", L"Activé : la vue reste immobile.", L"Ein: Die Ansicht bleibt stehen.", L"Attivo: la vista resta ferma.", L"已开启：视图保持不动。"}},
    {L"Off: the view moves again.", {L"Desactivado: la vista vuelve a moverse.", L"Désactivé : la vue bouge à nouveau.", L"Aus: Die Ansicht bewegt sich wieder.", L"Disattivato: la vista torna a muoversi.", L"已关闭：视图恢复移动。"}},
    {L"Send the window to the previous segment", {L"Enviar la ventana al tramo anterior", L"Envoyer la fenêtre au segment précédent", L"Fenster in den vorherigen Abschnitt schicken", L"Manda la finestra alla sezione precedente", L"将窗口发送到上一个分段"}},
    {L"In smooth scrolling: one place back in the row.", {L"En desplazamiento continuo: un lugar atrás en la fila.", L"En défilement continu : une place en arrière dans la rangée.", L"Bei fließendem Scrollen: einen Platz zurück in der Reihe.", L"Con lo scorrimento continuo: un posto indietro nella fila.", L"连续滚动时：在行中后移一位。"}},
    {L"Save a backup", {L"Guardar una copia de seguridad", L"Enregistrer une sauvegarde", L"Sicherung speichern", L"Salva un backup", L"保存备份"}},
    {L"Every setting in a .edesktop file.", {L"Todas las configuraciones en un archivo .edesktop.", L"Tous les réglages dans un fichier .edesktop.", L"Alle Einstellungen in einer .edesktop-Datei.", L"Tutte le impostazioni in un file .edesktop.", L"所有设置保存在一个 .edesktop 文件中。"}},
    {L"Restore a backup", {L"Restaurar una copia de seguridad", L"Restaurer une sauvegarde", L"Sicherung wiederherstellen", L"Ripristina un backup", L"恢复备份"}},
    {L"Restore all defaults", {L"Restaurar todos los valores predeterminados", L"Rétablir toutes les valeurs par défaut", L"Alle Standardwerte wiederherstellen", L"Ripristina tutte le impostazioni predefinite", L"恢复所有默认值"}},
    {L"Forgets every change made in this panel; the Windhawk settings are used again.", {L"Olvida todos los cambios hechos en este panel; vuelven a valer las configuraciones de Windhawk.", L"Oublie tous les changements faits dans ce panneau ; les réglages de Windhawk s’appliquent de nouveau.", L"Vergisst alle Änderungen in diesem Fenster; die Windhawk-Einstellungen gelten wieder.", L"Dimentica tutte le modifiche fatte in questo pannello; tornano a valere le impostazioni di Windhawk.", L"忘记在此面板中所做的所有更改；重新使用 Windhawk 中的设置。"}},
    {L"Changes made here sit on top of the Windhawk settings. Changing a setting later in Windhawk makes Windhawk's value count again.", {L"Los cambios hechos aquí quedan por encima de las configuraciones de Windhawk. Cambiar luego un ajuste en Windhawk hace que vuelva a valer el de Windhawk.", L"Les changements faits ici passent avant les réglages de Windhawk. Modifier ensuite un réglage dans Windhawk redonne la priorité à sa valeur.", L"Änderungen hier haben Vorrang vor den Windhawk-Einstellungen. Wird eine Einstellung später in Windhawk geändert, gilt wieder der Windhawk-Wert.", L"Le modifiche fatte qui hanno la precedenza sulle impostazioni di Windhawk. Cambiando poi un’impostazione in Windhawk torna a valere quella di Windhawk.", L"此处的更改优先于 Windhawk 中的设置。之后在 Windhawk 中更改某项设置时，会重新使用 Windhawk 的值。"}},
    {L"Same as Windows", {L"Igual que Windows", L"Comme Windows", L"Wie Windows", L"Come Windows", L"跟随 Windows"}},
    {L"Português", {L"Português", L"Português", L"Português", L"Português", L"Português"}},
    {L"English", {L"English", L"English", L"English", L"English", L"English"}},
    {L"Automatic (columns up to 3 windows, then grid)", {L"Automático (columnas hasta 3 ventanas, luego cuadrícula)", L"Automatique (colonnes jusqu’à 3 fenêtres, puis grille)", L"Automatisch (Spalten bis 3 Fenster, dann Raster)", L"Automatico (colonne fino a 3 finestre, poi griglia)", L"自动（最多 3 个窗口用列，之后用网格）"}},
    {L"Two columns side by side", {L"Dos columnas lado a lado", L"Deux colonnes côte à côte", L"Zwei Spalten nebeneinander", L"Due colonne affiancate", L"两列并排"}},
    {L"Three columns side by side", {L"Tres columnas lado a lado", L"Trois colonnes côte à côte", L"Drei Spalten nebeneinander", L"Tre colonne affiancate", L"三列并排"}},
    {L"Stacked rows", {L"Filas apiladas", L"Rangées empilées", L"Gestapelte Zeilen", L"Righe impilate", L"堆叠行"}},
    {L"Square grid", {L"Cuadrícula cuadrada", L"Grille carrée", L"Quadratisches Raster", L"Griglia quadrata", L"方形网格"}},
    {L"Main window on the left", {L"Ventana principal a la izquierda", L"Fenêtre principale à gauche", L"Hauptfenster links", L"Finestra principale a sinistra", L"主窗口在左侧"}},
    {L"Main window on top", {L"Ventana principal arriba", L"Fenêtre principale en haut", L"Hauptfenster oben", L"Finestra principale in alto", L"主窗口在顶部"}},
    {L"On the monitor with the mouse", {L"En el monitor del mouse", L"Sur l’écran de la souris", L"Auf dem Monitor mit der Maus", L"Sul monitor del mouse", L"在鼠标所在的显示器"}},
    {L"Always on the primary monitor", {L"Siempre en el monitor principal", L"Toujours sur l’écran principal", L"Immer auf dem Hauptmonitor", L"Sempre sul monitor principale", L"始终在主显示器"}},
    {L"Where the app opens them", {L"Donde la app las abra", L"Là où l’application les ouvre", L"Wo die App sie öffnet", L"Dove le apre l’app", L"由应用决定"}},
    {L"The whole screen", {L"Toda la pantalla", L"Tout l’écran", L"Der ganze Bildschirm", L"Tutto lo schermo", L"整个屏幕"}},
    {L"Three quarters of the screen", {L"Tres cuartos de la pantalla", L"Trois quarts de l’écran", L"Drei Viertel des Bildschirms", L"Tre quarti dello schermo", L"屏幕的四分之三"}},
    {L"Two thirds of the screen", {L"Dos tercios de la pantalla", L"Deux tiers de l’écran", L"Zwei Drittel des Bildschirms", L"Due terzi dello schermo", L"屏幕的三分之二"}},
    {L"Half the screen", {L"La mitad de la pantalla", L"La moitié de l’écran", L"Die Hälfte des Bildschirms", L"Metà schermo", L"屏幕的一半"}},
    {L"A third of the screen", {L"Un tercio de la pantalla", L"Un tiers de l’écran", L"Ein Drittel des Bildschirms", L"Un terzo dello schermo", L"屏幕的三分之一"}},
    {L"On a whole segment", {L"En un tramo entero", L"Sur un segment entier", L"An einem ganzen Abschnitt", L"Su una sezione intera", L"整个分段"}},
    {L"On a window's edge (smooth scrolling)", {L"En el borde de una ventana (desplazamiento continuo)", L"Au bord d’une fenêtre (défilement continu)", L"An einer Fensterkante (fließendes Scrollen)", L"Sul bordo di una finestra (scorrimento continuo)", L"窗口边缘（连续滚动）"}},
    {L"Wherever it stops (smooth scrolling)", {L"Donde se detenga (desplazamiento continuo)", L"Là où il s’arrête (défilement continu)", L"Wo es stehen bleibt (fließendes Scrollen)", L"Dove si ferma (scorrimento continuo)", L"停在哪里就是哪里（连续滚动）"}},
    {L"As the layout says (two columns: half, three: a third)", {L"Según el diseño (dos columnas: la mitad, tres: un tercio)", L"Selon la disposition (deux colonnes : la moitié, trois : un tiers)", L"Wie das Layout vorgibt (zwei Spalten: Hälfte, drei: Drittel)", L"Come dice il layout (due colonne: metà, tre: un terzo)", L"按布局（两列：一半，三列：三分之一）"}},
    {L"The size the app opens with", {L"El tamaño con el que abre la app", L"La taille d’ouverture de l’application", L"Die Größe, mit der die App öffnet", L"La dimensione con cui si apre l’app", L"应用打开时的大小"}},
    {L"Windows default", {L"Predeterminado de Windows", L"Par défaut de Windows", L"Windows-Standard", L"Predefinito di Windows", L"Windows 默认"}},
    {L"Rounded", {L"Redondeadas", L"Arrondis", L"Abgerundet", L"Arrotondati", L"圆角"}},
    {L"Slightly rounded", {L"Ligeramente redondeadas", L"Légèrement arrondis", L"Leicht abgerundet", L"Leggermente arrotondati", L"小圆角"}},
    {L"Square", {L"Rectas", L"Carrés", L"Eckig", L"Squadrati", L"直角"}},
    {L"Solid", {L"Sólido", L"Uni", L"Einfarbig", L"Tinta unita", L"纯色"}},
    {L"Pulse", {L"Pulso", L"Pulsation", L"Pulsieren", L"Pulsazione", L"脉动"}},
    {L"Rainbow", {L"Arcoíris", L"Arc-en-ciel", L"Regenbogen", L"Arcobaleno", L"彩虹"}},
    {L"Gradient", {L"Degradado", L"Dégradé", L"Verlauf", L"Sfumatura", L"渐变"}},
    {L"Off", {L"Desactivado", L"Désactivé", L"Aus", L"Disattivato", L"关闭"}},
    {L"Hold the right button", {L"Mantener el botón derecho", L"Maintenir le bouton droit", L"Rechte Taste gedrückt halten", L"Tieni premuto il tasto destro", L"按住右键"}},
    {L"Hold the middle button", {L"Mantener el botón central", L"Maintenir le bouton du milieu", L"Mittlere Taste gedrückt halten", L"Tieni premuto il tasto centrale", L"按住中键"}},
    {L"Alt + hold the left button", {L"Alt + mantener el botón izquierdo", L"Alt + maintenir le bouton gauche", L"Alt + linke Taste gedrückt halten", L"Alt + tieni premuto il tasto sinistro", L"Alt + 按住左键"}},
    {L"Win + hold the left button", {L"Win + mantener el botón izquierdo", L"Win + maintenir le bouton gauche", L"Win + linke Taste gedrückt halten", L"Win + tieni premuto il tasto sinistro", L"Win + 按住左键"}},
    {L"Liquid glass", {L"Vidrio líquido", L"Verre liquide", L"Flüssigglas", L"Vetro liquido", L"液态玻璃"}},
    {L"Frosted glass", {L"Vidrio esmerilado", L"Verre dépoli", L"Milchglas", L"Vetro smerigliato", L"磨砂玻璃"}},
    {L"Classic", {L"Clásico", L"Classique", L"Klassisch", L"Classico", L"经典"}},
    {L"Same as the border", {L"Igual que el borde", L"Comme la bordure", L"Wie der Rahmen", L"Come il bordo", L"与边框相同"}},
    {L"Custom", {L"Personalizado", L"Personnalisé", L"Benutzerdefiniert", L"Personalizzato", L"自定义"}},
    {L"Fluid (eases into place)", {L"Fluida (llega suavemente)", L"Fluide (arrive en douceur)", L"Fließend (gleitet sanft an)", L"Fluida (arriva dolcemente)", L"流畅（平滑到位）"}},
    {L"Smooth (slower and even)", {L"Suave (más lenta y pareja)", L"Douce (plus lente et régulière)", L"Sanft (langsamer und gleichmäßig)", L"Morbida (più lenta e regolare)", L"柔和（较慢且均匀）"}},
    {L"Quick", {L"Rápida", L"Rapide", L"Schnell", L"Rapida", L"快速"}},
    {L"Glide (new windows come from the right)", {L"Deslizar (las ventanas nuevas llegan desde la derecha)", L"Glisser (les nouvelles fenêtres arrivent par la droite)", L"Gleiten (neue Fenster kommen von rechts)", L"Scivola (le nuove finestre arrivano da destra)", L"滑入（新窗口从右侧进入）"}},
    {L"Soft bounce (goes a little past and settles)", {L"Rebote suave (se pasa un poco y se asienta)", L"Rebond doux (dépasse un peu puis se pose)", L"Sanftes Federn (schießt etwas hinaus und setzt sich)", L"Rimbalzo morbido (supera un po’ e si assesta)", L"轻柔回弹（稍微越过后停稳）"}},
    {L"No animation", {L"Sin animación", L"Sans animation", L"Keine Animation", L"Nessuna animazione", L"无动画"}},
    {L"Turn on Automatic grid in General", {L"Activa Cuadrícula automática en General", L"Activez Grille automatique dans Général", L"Automatisches Raster unter Allgemein einschalten", L"Attiva Griglia automatica in Generale", L"请在“常规”中开启自动网格"}},
    {L"Turn on Endless desktop in General", {L"Activa Escritorio sin fin en General", L"Activez Bureau sans fin dans Général", L"Endlosen Desktop unter Allgemein einschalten", L"Attiva Desktop infinito in Generale", L"请在“常规”中开启无尽桌面"}},
    {L"Turn on Focus border in General", {L"Activa Borde de foco en General", L"Activez Bordure de focus dans Général", L"Fokusrahmen unter Allgemein einschalten", L"Attiva Bordo di focus in Generale", L"请在“常规”中开启焦点边框"}},
    {L"Only for the Pulse, Rainbow and Gradient effects", {L"Solo para los efectos Pulso, Arcoíris y Degradado", L"Uniquement pour les effets Pulsation, Arc-en-ciel et Dégradé", L"Nur für die Effekte Pulsieren, Regenbogen und Verlauf", L"Solo per gli effetti Pulsazione, Arcobaleno e Sfumatura", L"仅适用于脉动、彩虹和渐变效果"}},
    {L"Only for the Gradient effect", {L"Solo para el efecto Degradado", L"Uniquement pour l’effet Dégradé", L"Nur für den Verlaufseffekt", L"Solo per l’effetto Sfumatura", L"仅适用于渐变效果"}},
    {L"Turn on Mouse moves and resizes in General", {L"Activa Mover y redimensionar con el mouse en General", L"Activez Déplacer et redimensionner à la souris dans Général", L"Mit der Maus verschieben und skalieren unter Allgemein einschalten", L"Attiva Sposta e ridimensiona con il mouse in Generale", L"请在“常规”中开启用鼠标移动和调整大小"}},
    {L"The radial menu swaps windows in the grid: turn on Automatic grid", {L"El menú radial intercambia ventanas de la cuadrícula: activa Cuadrícula automática", L"Le menu radial échange les fenêtres de la grille : activez Grille automatique", L"Das Radialmenü tauscht Fenster im Raster: Automatisches Raster einschalten", L"Il menu radiale scambia le finestre della griglia: attiva Griglia automatica", L"环形菜单用于交换网格中的窗口：请开启自动网格"}},
    {L"Choose how the radial menu opens first", {L"Elige primero cómo se abre el menú radial", L"Choisissez d’abord comment s’ouvre le menu radial", L"Zuerst wählen, wie sich das Radialmenü öffnet", L"Scegli prima come si apre il menu radiale", L"请先选择环形菜单的打开方式"}},
    {L"Choose Ring colors: Custom", {L"Elige Colores del anillo: Personalizado", L"Choisissez Couleurs de l’anneau : Personnalisé", L"Ringfarben: Benutzerdefiniert wählen", L"Scegli Colori dell’anello: Personalizzato", L"请将圆环颜色设为“自定义”"}},
    {L"+Arrows", {L"+Flechas", L"+Flèches", L"+Pfeile", L"+Frecce", L"+方向键"}},
    {L"Search", {L"Buscar", L"Rechercher", L"Suchen", L"Cerca", L"搜索"}},
    {L"None", {L"Ninguno", L"Aucun", L"Keine", L"Nessuno", L"无"}},
    {L"Press the keys…", {L"Pulsa las teclas…", L"Appuyez sur les touches…", L"Tasten drücken…", L"Premi i tasti…", L"请按下按键…"}},
    {L"Results for “", {L"Resultados para “", L"Résultats pour « ", L"Ergebnisse für „", L"Risultati per “", L"搜索结果：“"}},
    {L"Nothing found.", {L"No se encontró nada.", L"Rien trouvé.", L"Nichts gefunden.", L"Nessun risultato.", L"未找到任何内容。"}},
    {L"Backup saved.", {L"Copia de seguridad guardada.", L"Sauvegarde enregistrée.", L"Sicherung gespeichert.", L"Backup salvato.", L"备份已保存。"}},
    {L"Could not save the backup.", {L"No se pudo guardar la copia de seguridad.", L"Impossible d’enregistrer la sauvegarde.", L"Die Sicherung konnte nicht gespeichert werden.", L"Impossibile salvare il backup.", L"无法保存备份。"}},
    {L"Backup restored.", {L"Copia de seguridad restaurada.", L"Sauvegarde restaurée.", L"Sicherung wiederhergestellt.", L"Backup ripristinato.", L"备份已恢复。"}},
    {L"This file has no settings.", {L"Este archivo no tiene configuraciones.", L"Ce fichier ne contient aucun réglage.", L"Diese Datei enthält keine Einstellungen.", L"Questo file non contiene impostazioni.", L"此文件不包含任何设置。"}},
    {L"Only when Scrolling stops: On a whole segment", {L"Solo cuando El desplazamiento se detiene: En un tramo entero", L"Seulement si Le défilement s’arrête : Sur un segment entier", L"Nur wenn Das Scrollen hält an: An einem ganzen Abschnitt", L"Solo quando Lo scorrimento si ferma: Su una sezione intera", L"仅当“滚动停止位置”为“整个分段”时"}},
    {L"Only with smooth scrolling (Scrolling stops: on a window's edge or wherever it stops)", {L"Solo con desplazamiento continuo (El desplazamiento se detiene: en el borde de una ventana o donde pare)", L"Seulement avec le défilement continu (Le défilement s’arrête : au bord d’une fenêtre ou là où il s’arrête)", L"Nur mit fließendem Scrollen (Das Scrollen hält an: an einer Fensterkante oder wo es stehen bleibt)", L"Solo con lo scorrimento continuo (Lo scorrimento si ferma: sul bordo di una finestra o dove si ferma)", L"仅限连续滚动（“滚动停止位置”为“窗口边缘”或“停在哪里就是哪里”）"}},
    {L"Help", {L"Ayuda", L"Aide", L"Hilfe", L"Aiuto", L"帮助"}},
    {L"What each setting does, in plain words.", {L"Qué hace cada opción, en palabras sencillas.", L"Ce que fait chaque réglage, en mots simples.", L"Was jede Einstellung bewirkt, in einfachen Worten.", L"Cosa fa ogni impostazione, in parole semplici.", L"用简单的话说明每个设置的作用。"}},
    {L"Open a test window", {L"Abrir una ventana de prueba", L"Ouvrir une fenêtre de test", L"Testfenster öffnen", L"Apri una finestra di prova", L"打开测试窗口"}},
    {L"An empty window to try things out. Each click opens one more.", {L"Una ventana vacía para probar. Cada clic abre una más.", L"Une fenêtre vide pour essayer. Chaque clic en ouvre une de plus.", L"Ein leeres Fenster zum Ausprobieren. Jeder Klick öffnet eines mehr.", L"Una finestra vuota per provare. Ogni clic ne apre un’altra.", L"用于试用的空白窗口。每单击一次多开一个。"}},
    {L"Close the test windows", {L"Cerrar las ventanas de prueba", L"Fermer les fenêtres de test", L"Testfenster schließen", L"Chiudi le finestre di prova", L"关闭测试窗口"}},
    {L"Test window", {L"Ventana de prueba", L"Fenêtre de test", L"Testfenster", L"Finestra di prova", L"测试窗口"}},
    {L"Close it with the X or from the settings panel.", {L"Ciérrala con la X o desde el panel de configuración.", L"Fermez-la avec le X ou depuis le panneau de réglages.", L"Schließen Sie es mit dem X oder im Einstellungsfenster.", L"Chiudila con la X o dal pannello delle impostazioni.", L"用 X 或在设置面板中关闭它。"}},
    {L"How to use this panel", {L"Cómo usar este panel", L"Comment utiliser ce panneau", L"So benutzen Sie dieses Fenster", L"Come usare questo pannello", L"如何使用此面板"}},
    {L"Back to the settings", {L"Volver a la configuración", L"Retour aux réglages", L"Zurück zu den Einstellungen", L"Torna alle impostazioni", L"返回设置"}},
    {L"Every setting of the mod, explained. Click one to go to it.", {L"Cada opción del mod, explicada. Haz clic en una para ir a ella.", L"Chaque réglage du mod, expliqué. Cliquez sur l’un pour y aller.", L"Jede Einstellung des Mods, erklärt. Klicken Sie auf eine, um hinzugehen.", L"Ogni impostazione del mod, spiegata. Fai clic su una per andarci.", L"模组的每个设置都有说明。单击即可跳转。"}},
    {L"Default:", {L"Predeterminado:", L"Par défaut :", L"Standard:", L"Predefinito:", L"默认："}},
    {L"On", {L"Activado", L"Activé", L"Ein", L"Attivato", L"打开"}},
    {L"Test windows closed.", {L"Ventanas de prueba cerradas.", L"Fenêtres de test fermées.", L"Testfenster geschlossen.", L"Finestre di prova chiuse.", L"测试窗口已关闭。"}},
    {L"There are already 12 test windows.", {L"Ya hay 12 ventanas de prueba.", L"Il y a déjà 12 fenêtres de test.", L"Es gibt schon 12 Testfenster.", L"Ci sono già 12 finestre di prova.", L"已经有 12 个测试窗口了。"}},
    {L"Restore all defaults?", {L"¿Restaurar todos los valores predeterminados?", L"Restaurer toutes les valeurs par défaut ?", L"Alle Standardwerte wiederherstellen?", L"Ripristinare tutti i valori predefiniti?", L"要恢复所有默认设置吗？"}},
    {L"Cancel", {L"Cancelar", L"Annuler", L"Abbrechen", L"Annulla", L"取消"}},
    {L"Restore", {L"Restaurar", L"Restaurer", L"Wiederherstellen", L"Ripristina", L"恢复"}},
    {L"Forget every change made in this panel? The Windhawk settings will be used again.", {L"¿Olvidar todos los cambios hechos en este panel? Volverán a valer las configuraciones de Windhawk.", L"Oublier tous les changements faits dans ce panneau ? Les réglages de Windhawk s’appliqueront de nouveau.", L"Alle Änderungen in diesem Fenster vergessen? Dann gelten wieder die Windhawk-Einstellungen.", L"Dimenticare tutte le modifiche fatte in questo pannello? Torneranno a valere le impostazioni di Windhawk.", L"要忘记在此面板中所做的所有更改吗？将重新使用 Windhawk 中的设置。"}},
    {L"Defaults restored.", {L"Valores predeterminados restaurados.", L"Valeurs par défaut rétablies.", L"Standardwerte wiederhergestellt.", L"Impostazioni predefinite ripristinate.", L"已恢复默认值。"}},
    {L"Settings…", {L"Configuración…", L"Réglages…", L"Einstellungen…", L"Impostazioni…", L"设置…"}},
    {L"A huge desktop made of screen-sized segments, like niri.", {L"Un escritorio enorme hecho de tramos del tamaño de la pantalla, como en niri.", L"Un immense bureau fait de segments de la taille de l’écran, comme dans niri.", L"Ein riesiger Desktop aus bildschirmgroßen Abschnitten, wie bei niri.", L"Un desktop enorme fatto di sezioni grandi quanto lo schermo, come in niri.", L"由屏幕大小的分段组成的巨大桌面，类似 niri。"}},
    {L"Mouse", {L"Mouse", L"Souris", L"Maus", L"Mouse", L"鼠标"}},
    {L"Move and resize windows with Alt and the mouse, like AltSnap, and the radial menu.", {L"Mueve y redimensiona ventanas con Alt y el mouse, como en AltSnap, y el menú radial.", L"Déplacez et redimensionnez les fenêtres avec Alt et la souris, comme dans AltSnap, plus le menu radial.", L"Fenster mit Alt und der Maus verschieben und skalieren, wie bei AltSnap, dazu das Radialmenü.", L"Sposta e ridimensiona le finestre con Alt e il mouse, come in AltSnap, più il menu radiale.", L"用 Alt 和鼠标移动、调整窗口大小（类似 AltSnap），以及环形菜单。"}},
    {L"Keyboard shortcuts", {L"Atajos de teclado", L"Raccourcis clavier", L"Tastenkürzel", L"Scorciatoie da tastiera", L"键盘快捷键"}},
    {L"Every shortcut of the mod. Click one and press the new keys.", {L"Todos los atajos del mod. Haz clic en uno y pulsa las teclas nuevas.", L"Tous les raccourcis du mod. Cliquez sur l’un d’eux et appuyez sur les nouvelles touches.", L"Alle Tastenkürzel des Mods. Eines anklicken und die neuen Tasten drücken.", L"Tutte le scorciatoie della mod. Fai clic su una e premi i nuovi tasti.", L"模组的所有快捷键。单击其中一个并按下新按键。"}},
    {L"Backup and defaults", {L"Copia de seguridad y valores predeterminados", L"Sauvegarde et valeurs par défaut", L"Sicherung und Standardwerte", L"Backup e impostazioni predefinite", L"备份与默认值"}},
    {L"Save your settings to a file, bring them back, or start over.", {L"Guarda tu configuración en un archivo, recupérala o empieza de cero.", L"Enregistrez vos réglages dans un fichier, récupérez-les ou repartez de zéro.", L"Einstellungen in einer Datei speichern, zurückholen oder neu anfangen.", L"Salva le impostazioni in un file, recuperale o ricomincia da zero.", L"将设置保存到文件、恢复设置或从头开始。"}},
};

// Language of the panel and the tray menu: 0 = English, 1 = Portuguese, 2..6 = the columns of kTrRows.
static int CfgLang() {
    std::wstring l = CfgStr(L"general.language");
    static const PCWSTR kCodes[] = {L"en", L"pt", L"es", L"fr", L"de", L"it", L"zh"};
    for (int i = 0; i < 7; i++)
        if (l == kCodes[i]) return i;
    const LANGID id = GetUserDefaultUILanguage();
    switch (PRIMARYLANGID(id)) {
        case LANG_PORTUGUESE: return 1;
        case LANG_SPANISH: return 2;
        case LANG_FRENCH: return 3;
        case LANG_GERMAN: return 4;
        case LANG_ITALIAN: return 5;
        case LANG_CHINESE:  // Simplified Chinese (mainland, Singapore); Traditional stays in English
            return (SUBLANGID(id) == SUBLANG_CHINESE_SIMPLIFIED || SUBLANGID(id) == SUBLANG_CHINESE_SINGAPORE) ? 6 : 0;
    }
    return 0;
}
static PCWSTR Tr(PCWSTR en, PCWSTR pt) {
    if (!en) return pt;
    const int l = CfgLang();
    if (l == 1) return pt ? pt : en;
    if (l < 2) return en;
    static const std::unordered_map<std::wstring_view, const TrRow*> map = [] {
        std::unordered_map<std::wstring_view, const TrRow*> m;
        for (const TrRow& r : kTrRows) m.emplace(r.en, &r);
        return m;
    }();
    auto it = map.find(en);
    return it != map.end() ? it->second->t[l - 2] : en;
}

// Ajuda do painel: uma explicação simples de cada opção (en, pt, es, fr, de, it, zh)
struct HelpRow { PCWSTR key; PCWSTR t[7]; };
static const HelpRow kHelpRows[] = {
    {L"_panel", {L"Every change here takes effect right away; there is no Save button. A setting that looks faded depends on another one: the line under it says what to turn on first. Lists open with a click. To change a shortcut, click it and press the new keys (Esc cancels, Backspace removes the shortcut). Use Search at the top left to find any setting by name. Click any item below to go straight to it.", L"Tudo o que você muda aqui vale na hora; não existe botão Salvar. Uma opção apagada depende de outra: a linha embaixo dela diz o que ligar antes. As listas abrem com um clique. Para trocar um atalho, clique nele e aperte as teclas novas (Esc cancela, Backspace apaga o atalho). Use a Pesquisa no alto, à esquerda, para achar qualquer opção pelo nome. Clique em qualquer item abaixo para ir direto até ele.", L"Todo lo que cambias aquí se aplica al instante; no hay botón Guardar. Una opción atenuada depende de otra: la línea de abajo dice qué activar primero. Las listas se abren con un clic. Para cambiar un atajo, haz clic en él y pulsa las teclas nuevas (Esc cancela, Retroceso borra el atajo). Usa la Búsqueda arriba a la izquierda para encontrar cualquier opción por su nombre. Haz clic en cualquier elemento de abajo para ir directamente a él.", L"Tout ce que vous changez ici s’applique tout de suite ; il n’y a pas de bouton Enregistrer. Un réglage estompé dépend d’un autre : la ligne en dessous indique quoi activer d’abord. Les listes s’ouvrent d’un clic. Pour changer un raccourci, cliquez dessus et appuyez sur les nouvelles touches (Échap annule, Retour arrière supprime le raccourci). La Recherche en haut à gauche trouve n’importe quel réglage par son nom. Cliquez sur un élément ci-dessous pour y aller directement.", L"Alles, was Sie hier ändern, gilt sofort; es gibt keinen Speichern-Knopf. Eine blasse Einstellung hängt von einer anderen ab: Die Zeile darunter sagt, was zuerst eingeschaltet werden muss. Listen öffnen sich mit einem Klick. Um ein Tastenkürzel zu ändern, klicken Sie darauf und drücken die neuen Tasten (Esc bricht ab, Rücktaste entfernt das Kürzel). Mit der Suche oben links finden Sie jede Einstellung über ihren Namen. Ein Klick auf einen Eintrag unten führt direkt dorthin.", L"Tutto ciò che cambi qui vale subito; non c’è un pulsante Salva. Un’impostazione sbiadita dipende da un’altra: la riga sotto dice cosa attivare prima. Gli elenchi si aprono con un clic. Per cambiare una scorciatoia, fai clic su di essa e premi i nuovi tasti (Esc annulla, Backspace elimina la scorciatoia). Usa la Ricerca in alto a sinistra per trovare qualsiasi impostazione per nome. Fai clic su una voce qui sotto per andarci direttamente.", L"在这里所做的更改会立即生效，没有“保存”按钮。显示为灰色的设置依赖于另一个设置：它下面的一行会说明需要先打开什么。列表单击即可展开。要更改快捷键，请单击它并按下新的按键（Esc 取消，Backspace 删除该快捷键）。左上角的“搜索”可以按名称找到任何设置。单击下面的任意条目即可直接跳转到该设置。"}},
    {L"general.gridOn", {L"Turns the automatic grid on or off. With it on, every window you open is placed and sized by itself, side by side with the others, so nothing overlaps. Turn it off if you prefer to place windows by hand; the options in the Grid section then stop working.", L"Liga ou desliga a grade automática. Ligada, toda janela que você abre é posicionada e dimensionada sozinha, lado a lado com as outras, sem nada ficar por cima de nada. Desligue se preferir posicionar as janelas à mão; as opções da seção Grade param de valer.", L"Activa o desactiva la cuadrícula automática. Activada, cada ventana que abres se coloca y se ajusta sola, al lado de las demás, sin que nada quede encima. Desactívala si prefieres colocar las ventanas a mano; las opciones de la sección Cuadrícula dejan de funcionar.", L"Active ou désactive la grille automatique. Activée, chaque fenêtre que vous ouvrez est placée et dimensionnée toute seule, à côté des autres, sans chevauchement. Désactivez-la si vous préférez placer les fenêtres à la main ; les réglages de la section Grille ne s’appliquent plus.", L"Schaltet das automatische Raster ein oder aus. Eingeschaltet wird jedes geöffnete Fenster selbstständig neben den anderen platziert und in der Größe angepasst, ohne Überlappungen. Schalten Sie es aus, wenn Sie Fenster lieber von Hand anordnen; die Einstellungen im Bereich Raster wirken dann nicht mehr.", L"Attiva o disattiva la griglia automatica. Attiva, ogni finestra che apri viene posizionata e ridimensionata da sola, accanto alle altre, senza sovrapposizioni. Disattivala se preferisci sistemare le finestre a mano; le opzioni della sezione Griglia smettono di funzionare.", L"打开或关闭自动网格。打开后，你打开的每个窗口都会自动摆放并调整大小，与其他窗口并排，互不重叠。如果你更喜欢手动摆放窗口，就把它关掉；此时“网格”部分的选项将不再生效。"}},
    {L"general.canvasOn", {L"Turns the endless desktop on or off. With it on, your desktop becomes much wider than the monitor: windows that don't fit go to the side, and you slide left and right to reach them (with Shift + mouse wheel, the touchpad or the shortcuts). Turn it off for a normal desktop the size of the screen.", L"Liga ou desliga a área de trabalho sem fim. Ligada, sua área de trabalho fica bem mais larga que o monitor: as janelas que não cabem vão para o lado, e você desliza para a esquerda e para a direita para chegar nelas (com Shift + roda do mouse, o touchpad ou os atalhos). Desligue para ter uma área de trabalho normal, do tamanho da tela.", L"Activa o desactiva el escritorio sin fin. Activado, tu escritorio se vuelve mucho más ancho que el monitor: las ventanas que no caben van a un lado y te deslizas a izquierda y derecha para llegar a ellas (con Mayús + rueda del ratón, el panel táctil o los atajos). Desactívalo para tener un escritorio normal del tamaño de la pantalla.", L"Active ou désactive le bureau sans fin. Activé, votre bureau devient bien plus large que l’écran : les fenêtres qui ne tiennent pas vont sur le côté, et vous glissez à gauche et à droite pour les atteindre (Maj + molette, pavé tactile ou raccourcis). Désactivez-le pour un bureau normal de la taille de l’écran.", L"Schaltet den endlosen Desktop ein oder aus. Eingeschaltet wird Ihr Desktop viel breiter als der Monitor: Fenster, die nicht passen, kommen zur Seite, und Sie gleiten nach links und rechts, um sie zu erreichen (mit Umschalt + Mausrad, Touchpad oder den Tastenkürzeln). Ausgeschaltet haben Sie einen normalen Desktop in Bildschirmgröße.", L"Attiva o disattiva il desktop infinito. Attivo, il desktop diventa molto più largo del monitor: le finestre che non ci stanno vanno di lato, e scorri a sinistra e a destra per raggiungerle (con Maiusc + rotella del mouse, il touchpad o le scorciatoie). Disattivalo per un desktop normale grande quanto lo schermo.", L"打开或关闭无限桌面。打开后，桌面会比显示器宽得多：放不下的窗口会排到旁边，你可以向左、向右滑动去找它们（用 Shift + 鼠标滚轮、触摸板或快捷键）。关闭后就是普通的、与屏幕一样大的桌面。"}},
    {L"general.bordersOn", {L"Draws a colored border around the window you are using, so you always know which one will receive what you type. The look of the border is set in the Borders section.", L"Desenha uma borda colorida em volta da janela que você está usando, para você sempre saber qual delas vai receber o que você digitar. A aparência da borda fica na seção Bordas.", L"Dibuja un borde de color alrededor de la ventana que estás usando, para que siempre sepas cuál recibirá lo que escribes. El aspecto del borde se ajusta en la sección Bordes.", L"Dessine une bordure colorée autour de la fenêtre que vous utilisez, pour savoir toujours laquelle recevra ce que vous tapez. L’apparence de la bordure se règle dans la section Bordures.", L"Zeichnet einen farbigen Rahmen um das Fenster, das Sie gerade benutzen, damit Sie immer wissen, welches Ihre Eingaben erhält. Das Aussehen des Rahmens stellen Sie im Bereich Rahmen ein.", L"Disegna un bordo colorato attorno alla finestra che stai usando, così sai sempre quale riceverà ciò che scrivi. L’aspetto del bordo si imposta nella sezione Bordi.", L"在你正在使用的窗口周围画一圈彩色边框，让你随时知道输入会进入哪个窗口。边框的外观在“边框”部分设置。"}},
    {L"general.mouseOn", {L"Lets you move a window by holding Alt and dragging with the left button anywhere inside it, not only by the title bar, and resize it by holding Alt and dragging with the right button. It also enables the radial menu. Off by default because some apps and games use Alt + mouse themselves.", L"Permite mover uma janela segurando Alt e arrastando com o botão esquerdo em qualquer ponto dela, não só pela barra de título, e redimensionar segurando Alt e arrastando com o botão direito. Também ativa o menu radial. Vem desligado porque alguns apps e jogos usam Alt + mouse para outras coisas.", L"Te permite mover una ventana manteniendo Alt y arrastrando con el botón izquierdo desde cualquier punto de ella, no solo desde la barra de título, y cambiar su tamaño manteniendo Alt y arrastrando con el botón derecho. También activa el menú radial. Viene desactivado porque algunas aplicaciones y juegos usan Alt + ratón para otras cosas.", L"Permet de déplacer une fenêtre en maintenant Alt et en faisant glisser avec le bouton gauche depuis n’importe quel point, pas seulement la barre de titre, et de la redimensionner avec Alt + bouton droit. Active aussi le menu radial. Désactivé par défaut car certaines applications et certains jeux utilisent déjà Alt + souris.", L"Damit verschieben Sie ein Fenster, indem Sie Alt halten und mit der linken Taste an beliebiger Stelle ziehen, nicht nur an der Titelleiste, und ändern die Größe mit Alt + rechter Taste. Aktiviert auch das Radialmenü. Standardmäßig aus, weil manche Apps und Spiele Alt + Maus selbst verwenden.", L"Permette di spostare una finestra tenendo premuto Alt e trascinando con il tasto sinistro da qualsiasi punto, non solo dalla barra del titolo, e di ridimensionarla con Alt + tasto destro. Attiva anche il menu radiale. È disattivato per impostazione predefinita perché alcune app e giochi usano già Alt + mouse.", L"按住 Alt 并用鼠标左键在窗口任意位置拖动即可移动窗口（不只是标题栏），按住 Alt 并用右键拖动即可调整大小。同时还会启用环形菜单。默认关闭，因为有些应用和游戏自己会用到 Alt + 鼠标。"}},
    {L"general.language", {L"The language of this panel and of the tray icon menu. \"Same as Windows\" follows the language of your system.", L"O idioma deste painel e do menu do ícone na bandeja. \"Igual ao Windows\" segue o idioma do seu sistema.", L"El idioma de este panel y del menú del icono de la bandeja. «Igual que Windows» sigue el idioma de tu sistema.", L"La langue de ce panneau et du menu de l’icône de la barre d’état. « Comme Windows » suit la langue de votre système.", L"Die Sprache dieses Fensters und des Menüs des Infobereichssymbols. „Wie Windows“ folgt der Sprache Ihres Systems.", L"La lingua di questo pannello e del menu dell’icona nell’area di notifica. «Come Windows» segue la lingua del sistema.", L"此面板和托盘图标菜单使用的语言。“跟随 Windows”会跟随系统语言。"}},
    {L"general.trayIcon", {L"Shows the mod's icon next to the clock. Click it to open this panel; right-click it to turn each part on or off quickly. If you hide it, open the panel with its shortcut (Win+Ctrl+Alt+S by default).", L"Mostra o ícone do mod ao lado do relógio. Clique nele para abrir este painel; com o botão direito, liga ou desliga cada parte rapidinho. Se esconder o ícone, abra o painel pelo atalho (Win+Ctrl+Alt+S, se você não mudou).", L"Muestra el icono del mod junto al reloj. Haz clic para abrir este panel; con el botón derecho activas o desactivas cada parte rápidamente. Si lo ocultas, abre el panel con su atajo (Win+Ctrl+Alt+S por defecto).", L"Affiche l’icône du mod à côté de l’horloge. Cliquez dessus pour ouvrir ce panneau ; clic droit pour activer ou désactiver chaque partie rapidement. Si vous la masquez, ouvrez le panneau avec son raccourci (Win+Ctrl+Alt+S par défaut).", L"Zeigt das Symbol des Mods neben der Uhr. Ein Klick öffnet dieses Fenster; mit Rechtsklick schalten Sie jeden Teil schnell ein oder aus. Wenn Sie es ausblenden, öffnen Sie das Fenster mit seinem Tastenkürzel (standardmäßig Win+Strg+Alt+S).", L"Mostra l’icona del mod accanto all’orologio. Fai clic per aprire questo pannello; con il tasto destro attivi o disattivi rapidamente ogni parte. Se la nascondi, apri il pannello con la sua scorciatoia (Win+Ctrl+Alt+S per impostazione predefinita).", L"在时钟旁显示模组图标。单击图标打开此面板；右键单击可快速打开或关闭各个部分。如果隐藏了图标，可以用快捷键打开面板（默认 Win+Ctrl+Alt+S）。"}},
    {L"grid.layout", {L"How the windows on a screen are arranged. Automatic: one window fills the screen, two or three sit side by side in columns, and from four on they form a grid. Two or Three columns: always that many columns side by side. Stacked rows: one window above the other. Square grid: equal boxes. Main on the left or on top: one big window and the others small next to it. With smooth scrolling, the layout says how wide each column is and how many windows stack in it. You can also switch layouts with Win+Ctrl+G.", L"Como as janelas de uma tela ficam organizadas. Automático: uma janela ocupa a tela, duas ou três ficam lado a lado em colunas, e a partir de quatro viram uma grade. Duas ou Três colunas: sempre essa quantidade de colunas lado a lado. Linhas empilhadas: uma janela em cima da outra. Grade quadrada: caixas iguais. Principal à esquerda ou em cima: uma janela grande e as outras pequenas ao lado. Na rolagem contínua, o layout diz a largura de cada coluna e quantas janelas se empilham nela. Você também troca o layout com Win+Ctrl+G.", L"Cómo se organizan las ventanas de una pantalla. Automático: una ventana ocupa la pantalla, dos o tres van lado a lado en columnas y a partir de cuatro forman una cuadrícula. Dos o Tres columnas: siempre esas columnas lado a lado. Filas apiladas: una ventana encima de otra. Cuadrícula cuadrada: cajas iguales. Principal a la izquierda o arriba: una ventana grande y las demás pequeñas al lado. En el desplazamiento continuo, el diseño indica el ancho de cada columna y cuántas ventanas se apilan en ella. También cambias el diseño con Win+Ctrl+G.", L"Comment les fenêtres d’un écran sont disposées. Automatique : une fenêtre remplit l’écran, deux ou trois se placent côte à côte en colonnes, et à partir de quatre elles forment une grille. Deux ou Trois colonnes : toujours ce nombre de colonnes côte à côte. Lignes empilées : une fenêtre au-dessus de l’autre. Grille carrée : des cases égales. Principale à gauche ou en haut : une grande fenêtre et les autres petites à côté. En défilement continu, la disposition fixe la largeur de chaque colonne et le nombre de fenêtres qui s’y empilent. Vous pouvez aussi changer de disposition avec Win+Ctrl+G.", L"Wie die Fenster eines Bildschirms angeordnet werden. Automatisch: ein Fenster füllt den Bildschirm, zwei oder drei stehen in Spalten nebeneinander, ab vier bilden sie ein Raster. Zwei oder Drei Spalten: immer so viele Spalten nebeneinander. Gestapelte Zeilen: ein Fenster über dem anderen. Quadratisches Raster: gleich große Felder. Hauptfenster links oder oben: ein großes Fenster und die anderen klein daneben. Beim fließenden Scrollen bestimmt das Layout, wie breit jede Spalte ist und wie viele Fenster sich darin stapeln. Sie können das Layout auch mit Win+Strg+G wechseln.", L"Come vengono disposte le finestre di uno schermo. Automatico: una finestra riempie lo schermo, due o tre stanno affiancate in colonne e da quattro in su formano una griglia. Due o Tre colonne: sempre quel numero di colonne affiancate. Righe impilate: una finestra sopra l’altra. Griglia quadrata: riquadri uguali. Principale a sinistra o in alto: una finestra grande e le altre piccole accanto. Nello scorrimento continuo, il layout stabilisce la larghezza di ogni colonna e quante finestre vi si impilano. Puoi cambiare layout anche con Win+Ctrl+G.", L"屏幕上窗口的排列方式。自动：一个窗口占满屏幕，两三个窗口按列并排，四个及以上则排成网格。两列或三列：始终并排这么多列。堆叠行：窗口上下排列。方形网格：大小相同的格子。主窗口在左或在上：一个大窗口，其余小窗口排在旁边。在连续滚动中，布局决定每列的宽度以及每列堆叠几个窗口。也可以用 Win+Ctrl+G 切换布局。"}},
    {L"grid.newWindows", {L"For computers with more than one monitor: where a newly opened window goes. On the monitor with the mouse: where your pointer is. Always on the primary monitor: on the main one. Where the app opens them: the mod doesn't interfere (Chrome, for example, opens new windows next to its last one).", L"Para quem tem mais de um monitor: para onde vai uma janela que acabou de abrir. No monitor do mouse: onde o ponteiro estiver. Sempre no monitor principal: no principal. Onde o app abrir: o mod não interfere (o Chrome, por exemplo, abre janelas novas perto da última).", L"Para quien tiene más de un monitor: adónde va una ventana recién abierta. En el monitor del ratón: donde esté el puntero. Siempre en el monitor principal: en el principal. Donde la abra la aplicación: el mod no interviene (Chrome, por ejemplo, abre las ventanas nuevas junto a la última).", L"Pour plusieurs écrans : où va une fenêtre qui vient de s’ouvrir. Sur l’écran de la souris : là où se trouve le pointeur. Toujours sur l’écran principal : sur le principal. Là où l’application l’ouvre : le mod n’intervient pas (Chrome, par exemple, ouvre les nouvelles fenêtres près de la dernière).", L"Für mehrere Monitore: wohin ein neu geöffnetes Fenster kommt. Auf dem Monitor mit der Maus: dorthin, wo der Zeiger ist. Immer auf dem Hauptmonitor: auf den Hauptmonitor. Wo die App es öffnet: Der Mod greift nicht ein (Chrome zum Beispiel öffnet neue Fenster neben dem letzten).", L"Per chi ha più monitor: dove va una finestra appena aperta. Sul monitor del mouse: dove si trova il puntatore. Sempre sul monitor principale: su quello principale. Dove la apre l’app: il mod non interviene (Chrome, ad esempio, apre le nuove finestre vicino all’ultima).", L"适用于多显示器：新打开的窗口放到哪里。在鼠标所在的显示器：放到指针所在的屏幕。始终在主显示器：放到主显示器。由应用决定：模组不干预（例如 Chrome 会把新窗口开在上一个窗口旁边）。"}},
    {L"grid.gap", {L"The empty space, in pixels, between one window and the next. 0 makes the windows touch.", L"O espaço vazio, em pixels, entre uma janela e outra. 0 deixa as janelas encostadas.", L"El espacio vacío, en píxeles, entre una ventana y otra. Con 0 las ventanas quedan pegadas.", L"L’espace vide, en pixels, entre deux fenêtres. 0 colle les fenêtres l’une à l’autre.", L"Der leere Abstand in Pixeln zwischen zwei Fenstern. Bei 0 berühren sich die Fenster.", L"Lo spazio vuoto, in pixel, tra una finestra e l’altra. Con 0 le finestre si toccano.", L"窗口之间的空隙，单位为像素。设为 0 时窗口彼此紧贴。"}},
    {L"grid.padding", {L"The empty space, in pixels, between the windows and the edges of the screen.", L"O espaço vazio, em pixels, entre as janelas e as beiras da tela.", L"El espacio vacío, en píxeles, entre las ventanas y los bordes de la pantalla.", L"L’espace vide, en pixels, entre les fenêtres et les bords de l’écran.", L"Der leere Abstand in Pixeln zwischen den Fenstern und den Bildschirmrändern.", L"Lo spazio vuoto, in pixel, tra le finestre e i bordi dello schermo.", L"窗口与屏幕边缘之间的空隙，单位为像素。"}},
    {L"grid.marginBottom", {L"Extra room at the bottom of the screen. Leave it at 0 and the windows stop right above the taskbar. If you use a dock from another mod (like a macOS-style dock) and it covers the bottom of the windows, raise this number until they stop above it.", L"Um espaço a mais embaixo da tela. Deixe em 0 e as janelas param logo acima da barra de tarefas. Se você usa a dock de outro mod (como uma dock estilo macOS) e ela cobre a parte de baixo das janelas, aumente esse número até elas pararem acima dela.", L"Espacio extra en la parte inferior de la pantalla. Déjalo en 0 y las ventanas se detienen justo encima de la barra de tareas. Si usas el dock de otro mod (como un dock estilo macOS) y tapa la parte de abajo de las ventanas, aumenta este número hasta que queden por encima.", L"De la place en plus en bas de l’écran. À 0, les fenêtres s’arrêtent juste au-dessus de la barre des tâches. Si vous utilisez le dock d’un autre mod (comme un dock façon macOS) et qu’il couvre le bas des fenêtres, augmentez ce nombre jusqu’à ce qu’elles s’arrêtent au-dessus.", L"Zusätzlicher Platz am unteren Bildschirmrand. Bei 0 enden die Fenster direkt über der Taskleiste. Wenn Sie das Dock eines anderen Mods nutzen (etwa ein Dock im macOS-Stil) und es den unteren Teil der Fenster verdeckt, erhöhen Sie den Wert, bis sie darüber enden.", L"Spazio in più in fondo allo schermo. Lascialo a 0 e le finestre si fermano subito sopra la barra delle applicazioni. Se usi il dock di un altro mod (come un dock in stile macOS) e copre la parte bassa delle finestre, aumenta questo numero finché non si fermano sopra.", L"屏幕底部额外留出的空间。保持 0 时，窗口会停在任务栏正上方。如果你使用其他模组的程序坞（例如 macOS 风格的 Dock）并且它挡住了窗口底部，就调大这个数字，直到窗口停在它上方。"}},
    {L"grid.corners", {L"The shape of the window corners: the Windows default, rounded, slightly rounded or square.", L"O formato dos cantos das janelas: o padrão do Windows, arredondados, pouco arredondados ou quadrados.", L"La forma de las esquinas de las ventanas: la predeterminada de Windows, redondeadas, poco redondeadas o cuadradas.", L"La forme des coins des fenêtres : celle de Windows, arrondis, légèrement arrondis ou carrés.", L"Die Form der Fensterecken: wie bei Windows, abgerundet, leicht abgerundet oder eckig.", L"La forma degli angoli delle finestre: quella di Windows, arrotondati, poco arrotondati o squadrati.", L"窗口圆角的形状：Windows 默认、圆角、小圆角或直角。"}},
    {L"grid.keepMaximized", {L"What happens when you maximize a window. Off: the maximized window gets a space of its own (with smooth scrolling, it goes to the end of the row) and the others close the gap. On: it stays maximized over the others, the way Windows does it.", L"O que acontece quando você maximiza uma janela. Desligado: a janela maximizada ganha um espaço só dela (na rolagem contínua, ela vai para o fim da fila) e as outras fecham o buraco. Ligado: ela fica maximizada por cima das outras, como o Windows faz.", L"Qué pasa al maximizar una ventana. Desactivado: la ventana maximizada recibe un espacio propio (en el desplazamiento continuo va al final de la fila) y las demás cierran el hueco. Activado: se queda maximizada encima de las demás, como hace Windows.", L"Ce qui se passe quand vous agrandissez une fenêtre. Désactivé : la fenêtre agrandie obtient son propre espace (en défilement continu, elle va au bout de la rangée) et les autres comblent le vide. Activé : elle reste agrandie par-dessus les autres, comme le fait Windows.", L"Was passiert, wenn Sie ein Fenster maximieren. Aus: Das maximierte Fenster bekommt einen eigenen Platz (beim fließenden Scrollen ans Ende der Reihe) und die anderen schließen die Lücke. Ein: Es bleibt maximiert über den anderen, wie bei Windows.", L"Cosa succede quando ingrandisci una finestra. Disattivato: la finestra ingrandita ottiene uno spazio tutto suo (nello scorrimento continuo va in fondo alla fila) e le altre chiudono il buco. Attivato: resta ingrandita sopra le altre, come fa Windows.", L"最大化窗口时会发生什么。关闭：最大化的窗口会获得自己的位置（在连续滚动中会移到这一行的末尾），其余窗口补上空位。打开：它会像 Windows 默认那样盖在其他窗口上方保持最大化。"}},
    {L"grid.ownedWindows", {L"Some apps open extra windows that belong to their main window: tool panels in image editors, a second window of a chat app, a player's playlist. By default they float freely over the grid. Turn this on and they get a place in the grid like any other window. Dialogs (Open, Save, Properties and the like) always stay out.", L"Alguns apps abrem janelas extras que pertencem à janela principal: painéis de ferramentas em editores de imagem, uma segunda janela de um app de conversa, a lista de músicas de um player. Por padrão elas ficam soltas por cima da grade. Ligue isto e elas ganham um lugar na grade como qualquer janela. Caixas de diálogo (Abrir, Salvar, Propriedades e afins) ficam sempre fora.", L"Algunas aplicaciones abren ventanas extra que pertenecen a su ventana principal: paneles de herramientas en editores de imagen, una segunda ventana de una app de chat, la lista de un reproductor. Por defecto flotan libres sobre la cuadrícula. Activa esto y tendrán un lugar en la cuadrícula como cualquier otra ventana. Los cuadros de diálogo (Abrir, Guardar, Propiedades y similares) siempre quedan fuera.", L"Certaines applications ouvrent des fenêtres supplémentaires qui appartiennent à leur fenêtre principale : panneaux d’outils des éditeurs d’images, deuxième fenêtre d’une messagerie, liste de lecture d’un lecteur. Par défaut, elles flottent librement au-dessus de la grille. Activez ceci et elles prennent une place dans la grille comme n’importe quelle fenêtre. Les boîtes de dialogue (Ouvrir, Enregistrer, Propriétés, etc.) restent toujours à l’écart.", L"Manche Apps öffnen zusätzliche Fenster, die zu ihrem Hauptfenster gehören: Werkzeugleisten in Bildbearbeitungen, ein zweites Fenster einer Chat-App, die Wiedergabeliste eines Players. Standardmäßig schweben sie frei über dem Raster. Schalten Sie dies ein, und sie bekommen einen Platz im Raster wie jedes andere Fenster. Dialoge (Öffnen, Speichern, Eigenschaften usw.) bleiben immer draußen.", L"Alcune app aprono finestre extra che appartengono alla finestra principale: pannelli degli strumenti negli editor di immagini, una seconda finestra di un’app di chat, la playlist di un lettore. Per impostazione predefinita restano libere sopra la griglia. Attiva questa opzione e avranno un posto nella griglia come qualsiasi altra finestra. Le finestre di dialogo (Apri, Salva, Proprietà e simili) restano sempre fuori.", L"有些应用会打开属于主窗口的额外窗口：图像编辑器的工具面板、聊天应用的第二个窗口、播放器的播放列表。默认情况下，它们在网格上方自由浮动。开启此项后，它们会像其他窗口一样在网格中占有位置。对话框（打开、保存、属性等）始终不进入。"}},
    {L"grid.smallWindows", {L"Small helper apps (a file-sharing popup like Blip, a color picker, a mini player) don't make sense as a column of the grid. With a number here, any window that opens narrower or shorter than that many pixels stays floating where it opened. It only looks at the size when the window first appears, so a normal window you shrink later stays in the grid. A floating window can still be put in the grid with Win+Ctrl+T. 0 turns this off.", L"Apps pequenos de apoio (uma janelinha de envio de arquivos como o Blip, um seletor de cores, um mini player) não fazem sentido como uma coluna da grade. Com um número aqui, qualquer janela que abrir mais estreita ou mais baixa que esse tanto de pixels fica solta onde abriu. Só conta o tamanho quando a janela aparece, então uma janela normal que você diminuir depois continua na grade. Uma janela solta ainda pode entrar na grade com Win+Ctrl+T. 0 desliga isto.", L"Las pequeñas aplicaciones de apoyo (una ventanita para compartir archivos como Blip, un selector de color, un minirreproductor) no tienen sentido como columna de la cuadrícula. Con un número aquí, cualquier ventana que se abra más estrecha o más baja que esos píxeles queda flotando donde se abrió. Solo cuenta el tamaño cuando la ventana aparece, así que una ventana normal que reduzcas después sigue en la cuadrícula. Una ventana flotante aún puede entrar en la cuadrícula con Win+Ctrl+T. 0 lo desactiva.", L"Les petites applications d’appoint (une fenêtre de partage de fichiers comme Blip, un sélecteur de couleur, un mini-lecteur) n’ont pas de sens comme colonne de la grille. Avec un nombre ici, toute fenêtre qui s’ouvre plus étroite ou moins haute que ce nombre de pixels reste libre là où elle s’est ouverte. Seule la taille à l’apparition compte : une fenêtre normale que vous réduisez ensuite reste dans la grille. Une fenêtre libre peut toujours entrer dans la grille avec Win+Ctrl+T. 0 désactive cette option.", L"Kleine Hilfs-Apps (ein Dateiübertragungsfenster wie Blip, eine Farbauswahl, ein Mini-Player) ergeben als Spalte im Raster keinen Sinn. Mit einer Zahl hier bleibt jedes Fenster, das schmaler oder niedriger als so viele Pixel öffnet, frei dort, wo es geöffnet wurde. Es zählt nur die Größe beim Erscheinen; ein normales Fenster, das Sie später verkleinern, bleibt im Raster. Ein freies Fenster kann weiterhin mit Win+Strg+T ins Raster. 0 schaltet dies aus.", L"Le piccole app di supporto (una finestrella per inviare file come Blip, un selettore di colori, un mini player) non hanno senso come colonna della griglia. Con un numero qui, ogni finestra che si apre più stretta o più bassa di quei pixel resta libera dove si è aperta. Conta solo la dimensione quando la finestra appare, quindi una finestra normale che rimpicciolisci dopo resta nella griglia. Una finestra libera può comunque entrare nella griglia con Win+Ctrl+T. 0 disattiva questa opzione.", L"小型辅助应用（例如 Blip 这样的文件传输小窗口、取色器、迷你播放器）作为网格的一列没有意义。在此填写数字后，打开时宽度或高度小于该像素值的窗口会停留在打开的位置，保持浮动。只看窗口刚出现时的大小，因此之后被你缩小的普通窗口仍留在网格中。浮动窗口仍可用 Win+Ctrl+T 放入网格。0 表示关闭。"}},
    {L"grid.ignoreList", {L"Programs the grid should leave alone, for apps that should float freely (like OBS or a calculator). Type the name of the program file without .exe, separated by ; for example: obs64;spotify;calc. To find the name, open Task Manager, right-click the app, choose \"Go to details\" and look at the highlighted name. A single window can also be pulled out of the grid with Win+Ctrl+T.", L"Programas que a grade deve deixar em paz, para apps que devem ficar soltos (como o OBS ou a calculadora). Escreva o nome do arquivo do programa sem o .exe, separados por ; por exemplo: obs64;spotify;calc. Para descobrir o nome, abra o Gerenciador de Tarefas, clique com o botão direito no app, escolha \"Ir para detalhes\" e veja o nome destacado. Uma janela só também pode sair da grade com Win+Ctrl+T.", L"Programas que la cuadrícula debe dejar en paz, para aplicaciones que deben flotar libres (como OBS o la calculadora). Escribe el nombre del archivo del programa sin .exe, separado por ; por ejemplo: obs64;spotify;calc. Para saber el nombre, abre el Administrador de tareas, haz clic derecho en la aplicación, elige «Ir a detalles» y mira el nombre resaltado. Una sola ventana también puede salir de la cuadrícula con Win+Ctrl+T.", L"Les programmes que la grille doit laisser tranquilles, pour les applications qui doivent rester libres (comme OBS ou la calculatrice). Tapez le nom du fichier du programme sans .exe, séparé par ; par exemple : obs64;spotify;calc. Pour trouver le nom, ouvrez le Gestionnaire des tâches, faites un clic droit sur l’application, choisissez « Accéder aux détails » et regardez le nom en surbrillance. Une seule fenêtre peut aussi sortir de la grille avec Win+Ctrl+T.", L"Programme, die das Raster in Ruhe lassen soll, für Apps, die frei schweben sollen (wie OBS oder der Rechner). Geben Sie den Namen der Programmdatei ohne .exe ein, getrennt durch ; zum Beispiel: obs64;spotify;calc. Den Namen finden Sie im Task-Manager: Rechtsklick auf die App, „Zu Details wechseln“ und den markierten Namen ablesen. Ein einzelnes Fenster nehmen Sie auch mit Win+Strg+T aus dem Raster.", L"Programmi che la griglia deve lasciare stare, per le app che devono restare libere (come OBS o la calcolatrice). Scrivi il nome del file del programma senza .exe, separati da ; ad esempio: obs64;spotify;calc. Per trovare il nome, apri Gestione attività, fai clic destro sull’app, scegli «Vai ai dettagli» e guarda il nome evidenziato. Una singola finestra può uscire dalla griglia anche con Win+Ctrl+T.", L"网格不去管理的程序，适合需要自由浮动的应用（例如 OBS 或计算器）。输入程序文件名（不带 .exe），用 ; 分隔，例如：obs64;spotify;calc。要查找名称，打开任务管理器，右键单击该应用，选择“转到详细信息”，查看高亮显示的名称。单个窗口也可以用 Win+Ctrl+T 移出网格。"}},
    {L"endless.stop", {L"The most important choice of the endless desktop: how it moves. On a whole segment: the desktop is split into screen-sized pages and always stops showing one whole page, like turning pages. On a window's edge (smooth scrolling): the windows form one long row of columns, as in niri, and the view stops lined up with the edge of a window. Wherever it stops (smooth scrolling): the same row, but the view stops exactly where you let go.", L"A escolha mais importante da área sem fim: como ela se move. Num trecho inteiro: a área é dividida em páginas do tamanho da tela e sempre para mostrando uma página inteira, como virar páginas. Na borda de uma janela (rolagem contínua): as janelas formam uma fila comprida de colunas, como no niri, e a visão para alinhada com a borda de uma janela. Onde parar (rolagem contínua): a mesma fila, mas a visão para exatamente onde você soltar.", L"La elección más importante del escritorio sin fin: cómo se mueve. En un tramo entero: el escritorio se divide en páginas del tamaño de la pantalla y siempre se detiene mostrando una página entera, como pasar páginas. En el borde de una ventana (desplazamiento continuo): las ventanas forman una larga fila de columnas, como en niri, y la vista se detiene alineada con el borde de una ventana. Donde se detenga (desplazamiento continuo): la misma fila, pero la vista se detiene justo donde sueltas.", L"Le choix le plus important du bureau sans fin : comment il se déplace. Sur un segment entier : le bureau est divisé en pages de la taille de l’écran et s’arrête toujours sur une page entière, comme on tourne des pages. Au bord d’une fenêtre (défilement continu) : les fenêtres forment une longue rangée de colonnes, comme dans niri, et la vue s’arrête alignée sur le bord d’une fenêtre. Là où il s’arrête (défilement continu) : la même rangée, mais la vue s’arrête exactement où vous lâchez.", L"Die wichtigste Wahl des endlosen Desktops: wie er sich bewegt. An einem ganzen Abschnitt: Der Desktop ist in bildschirmgroße Seiten geteilt und hält immer auf einer ganzen Seite, wie beim Umblättern. An einer Fensterkante (fließendes Scrollen): Die Fenster bilden eine lange Reihe von Spalten wie in niri, und die Ansicht hält bündig an der Kante eines Fensters. Wo es stehen bleibt (fließendes Scrollen): dieselbe Reihe, aber die Ansicht hält genau dort, wo Sie loslassen.", L"La scelta più importante del desktop infinito: come si muove. Su una sezione intera: il desktop è diviso in pagine grandi quanto lo schermo e si ferma sempre su una pagina intera, come sfogliare. Sul bordo di una finestra (scorrimento continuo): le finestre formano una lunga fila di colonne, come in niri, e la vista si ferma allineata al bordo di una finestra. Dove si ferma (scorrimento continuo): la stessa fila, ma la vista si ferma esattamente dove lasci.", L"无限桌面最重要的选择：它如何移动。在整个分段上：桌面被分成与屏幕一样大的页面，总是停在完整的一页上，就像翻页。窗口边缘（连续滚动）：窗口排成一长行列，就像 niri，视图停下时与某个窗口的边缘对齐。停在哪里就是哪里（连续滚动）：同样的一行，但视图会正好停在你松手的位置。"}},
    {L"endless.cut", {L"Only when the scrolling stops on a whole segment. Sets how wide each page is. The whole screen: one page at a time. Smaller sizes (three quarters, two thirds, half, a third): you see one page and part of the next, and each page arranges its own windows.", L"Só quando a rolagem para num trecho inteiro. Define a largura de cada página. A tela inteira: uma página por vez. Tamanhos menores (três quartos, dois terços, metade, um terço): você vê uma página e um pedaço da próxima, e cada página organiza as próprias janelas.", L"Solo cuando el desplazamiento se detiene en un tramo entero. Define el ancho de cada página. La pantalla entera: una página a la vez. Tamaños menores (tres cuartos, dos tercios, media, un tercio): ves una página y parte de la siguiente, y cada página organiza sus propias ventanas.", L"Uniquement quand le défilement s’arrête sur un segment entier. Fixe la largeur de chaque page. L’écran entier : une page à la fois. Tailles plus petites (trois quarts, deux tiers, moitié, un tiers) : vous voyez une page et une partie de la suivante, et chaque page dispose ses propres fenêtres.", L"Nur wenn das Scrollen an einem ganzen Abschnitt hält. Legt fest, wie breit jede Seite ist. Der ganze Bildschirm: eine Seite auf einmal. Kleinere Größen (drei Viertel, zwei Drittel, halb, ein Drittel): Sie sehen eine Seite und einen Teil der nächsten, und jede Seite ordnet ihre eigenen Fenster an.", L"Solo quando lo scorrimento si ferma su una sezione intera. Stabilisce la larghezza di ogni pagina. Lo schermo intero: una pagina alla volta. Dimensioni minori (tre quarti, due terzi, metà, un terzo): vedi una pagina e parte della successiva, e ogni pagina dispone le proprie finestre.", L"仅当滚动停在整个分段上时有效。设置每一页的宽度。整个屏幕：一次一页。更小的尺寸（四分之三、三分之二、一半、三分之一）：你会看到一页以及下一页的一部分，每一页各自排列自己的窗口。"}},
    {L"endless.colWidth", {L"Only with smooth scrolling. How wide a window is when it joins the row (when it opens, or when the mod starts with windows already open). As the layout says: half the screen with two columns, a third with three. You can also pick half, a third, two thirds, the whole screen, or the size the app opens with. You can change the width of any window later with Win+Ctrl+G or by dragging its edge.", L"Só na rolagem contínua. A largura de uma janela quando ela entra na fila (ao abrir, ou quando o mod inicia com janelas já abertas). Pelo layout: metade da tela com duas colunas, um terço com três. Também dá para escolher metade, um terço, dois terços, a tela inteira ou o tamanho com que o app abre. Depois você muda a largura de qualquer janela com Win+Ctrl+G ou puxando a borda dela.", L"Solo con desplazamiento continuo. El ancho de una ventana al entrar en la fila (al abrirse, o cuando el mod se inicia con ventanas ya abiertas). Según el diseño: media pantalla con dos columnas, un tercio con tres. También puedes elegir media, un tercio, dos tercios, la pantalla entera o el tamaño con el que abre la aplicación. Luego cambias el ancho de cualquier ventana con Win+Ctrl+G o arrastrando su borde.", L"Uniquement en défilement continu. La largeur d’une fenêtre quand elle rejoint la rangée (à l’ouverture, ou quand le mod démarre avec des fenêtres déjà ouvertes). Selon la disposition : moitié de l’écran avec deux colonnes, un tiers avec trois. Vous pouvez aussi choisir moitié, un tiers, deux tiers, l’écran entier ou la taille d’ouverture de l’application. Ensuite, changez la largeur de n’importe quelle fenêtre avec Win+Ctrl+G ou en tirant son bord.", L"Nur beim fließenden Scrollen. Wie breit ein Fenster ist, wenn es in die Reihe kommt (beim Öffnen oder wenn der Mod mit bereits offenen Fenstern startet). Wie das Layout sagt: halber Bildschirm bei zwei Spalten, ein Drittel bei drei. Sie können auch halb, ein Drittel, zwei Drittel, den ganzen Bildschirm oder die Größe wählen, mit der die App startet. Später ändern Sie die Breite jedes Fensters mit Win+Strg+G oder durch Ziehen am Rand.", L"Solo con lo scorrimento continuo. La larghezza di una finestra quando entra nella fila (all’apertura, o quando il mod si avvia con finestre già aperte). Secondo il layout: metà schermo con due colonne, un terzo con tre. Puoi anche scegliere metà, un terzo, due terzi, lo schermo intero o la dimensione con cui si apre l’app. Poi cambi la larghezza di qualsiasi finestra con Win+Ctrl+G o trascinandone il bordo.", L"仅限连续滚动。窗口加入这一行时的宽度（打开时，或模组启动时已有窗口打开）。按布局：两列时为半屏，三列时为三分之一。也可以选择一半、三分之一、三分之二、整个屏幕，或应用打开时的大小。之后可以用 Win+Ctrl+G 或拖动窗口边缘来改变任何窗口的宽度。"}},
    {L"endless.wheel", {L"Lets you slide the desktop sideways by holding Shift and turning the mouse wheel over an empty part of the desktop, by swiping sideways on the touchpad, or with a mouse that has a tilt wheel.", L"Permite deslizar a área de trabalho para os lados segurando Shift e girando a roda do mouse sobre uma parte vazia da área de trabalho, arrastando para o lado no touchpad, ou com um mouse que tenha roda inclinável.", L"Te permite deslizar el escritorio de lado manteniendo Mayús y girando la rueda del ratón sobre una parte vacía del escritorio, deslizando de lado en el panel táctil o con un ratón con rueda inclinable.", L"Permet de faire glisser le bureau sur le côté en maintenant Maj et en tournant la molette au-dessus d’une partie vide du bureau, en balayant de côté sur le pavé tactile, ou avec une souris à molette inclinable.", L"Damit verschieben Sie den Desktop seitwärts, indem Sie Umschalt halten und das Mausrad über einer leeren Stelle des Desktops drehen, seitlich über das Touchpad wischen oder ein Mausrad zum Kippen benutzen.", L"Permette di far scorrere il desktop di lato tenendo premuto Maiusc e girando la rotella del mouse su una parte vuota del desktop, scorrendo di lato sul touchpad o con un mouse con rotella inclinabile.", L"在桌面空白处按住 Shift 并转动鼠标滚轮、在触摸板上横向滑动，或使用可左右倾斜的滚轮，即可左右滑动桌面。"}},
    {L"endless.middleDrag", {L"Lets you grab the desktop with the middle mouse button (press the wheel) on an empty part of the desktop and drag it left or right.", L"Permite pegar a área de trabalho com o botão do meio do mouse (apertando a roda) numa parte vazia da área de trabalho e arrastar para a esquerda ou para a direita.", L"Te permite agarrar el escritorio con el botón central del ratón (pulsando la rueda) en una parte vacía del escritorio y arrastrarlo a izquierda o derecha.", L"Permet d’attraper le bureau avec le bouton du milieu (en appuyant sur la molette) sur une partie vide du bureau et de le faire glisser à gauche ou à droite.", L"Damit greifen Sie den Desktop mit der mittleren Maustaste (Mausrad drücken) an einer leeren Stelle und ziehen ihn nach links oder rechts.", L"Permette di afferrare il desktop con il tasto centrale del mouse (premendo la rotella) su una parte vuota del desktop e trascinarlo a sinistra o a destra.", L"在桌面空白处按下鼠标中键（按下滚轮）即可抓住桌面，并向左或向右拖动。"}},
    {L"endless.followFocus", {L"When you click a window on the taskbar and it is off screen, the desktop slides to it by itself. Off: the window still becomes active, but the view stays where it is.", L"Quando você clica numa janela na barra de tarefas e ela está fora da tela, a área de trabalho desliza sozinha até ela. Desligado: a janela fica ativa, mas a visão fica onde está.", L"Al hacer clic en una ventana de la barra de tareas que está fuera de la pantalla, el escritorio se desliza solo hasta ella. Desactivado: la ventana se activa, pero la vista se queda donde está.", L"Quand vous cliquez sur une fenêtre dans la barre des tâches et qu’elle est hors écran, le bureau glisse tout seul jusqu’à elle. Désactivé : la fenêtre devient active, mais la vue reste où elle est.", L"Wenn Sie in der Taskleiste auf ein Fenster klicken, das außerhalb des Bildschirms liegt, gleitet der Desktop von selbst dorthin. Aus: Das Fenster wird aktiv, aber die Ansicht bleibt, wo sie ist.", L"Quando fai clic su una finestra nella barra delle applicazioni ed è fuori dallo schermo, il desktop scorre da solo fino a lei. Disattivato: la finestra diventa attiva, ma la vista resta dov’è.", L"在任务栏上单击一个不在屏幕内的窗口时，桌面会自动滑到它所在的位置。关闭后：窗口仍会被激活，但视图保持不动。"}},
    {L"endless.altTab", {L"When you pick a window with Alt+Tab: windows in the grid make the desktop slide to them; a window that is outside the grid (floating) comes to the part of the desktop you are looking at.", L"Quando você escolhe uma janela com Alt+Tab: as janelas da grade fazem a área de trabalho deslizar até elas; uma janela que está fora da grade (solta) vem para o pedaço da área de trabalho que você está vendo.", L"Al elegir una ventana con Alt+Tab: las ventanas de la cuadrícula hacen que el escritorio se deslice hasta ellas; una ventana fuera de la cuadrícula (flotante) viene a la parte del escritorio que estás viendo.", L"Quand vous choisissez une fenêtre avec Alt+Tab : pour les fenêtres de la grille, le bureau glisse jusqu’à elles ; une fenêtre hors de la grille (flottante) vient dans la partie du bureau que vous regardez.", L"Wenn Sie ein Fenster mit Alt+Tab wählen: Bei Fenstern im Raster gleitet der Desktop zu ihnen; ein Fenster außerhalb des Rasters (schwebend) kommt in den Teil des Desktops, den Sie gerade sehen.", L"Quando scegli una finestra con Alt+Tab: per le finestre della griglia il desktop scorre fino a loro; una finestra fuori dalla griglia (libera) viene nella parte del desktop che stai guardando.", L"用 Alt+Tab 选择窗口时：网格中的窗口会让桌面滑到它们那里；网格外（浮动）的窗口则会来到你当前正在看的那部分桌面。"}},
    {L"endless.overview", {L"When you change place with the arrow shortcuts (Win+Ctrl+Alt+← or →), the view zooms out so you can see all your windows at once; keep the keys held and press the arrows to choose, then release them to dive into the chosen place. Turned off, the arrows slide the desktop exactly like Shift + mouse wheel, without zooming out; hold them to keep sliding.", L"Quando você troca de lugar pelos atalhos de seta (Win+Ctrl+Alt+← ou →), a visão se afasta para você ver todas as janelas de uma vez; continue segurando as teclas e aperte as setas para escolher, e solte para mergulhar no lugar escolhido. Desligado, as setas deslizam a área de trabalho exatamente como Shift + roda do mouse, sem afastar a visão; segure para continuar deslizando.", L"Al cambiar de lugar con los atajos de flecha (Win+Ctrl+Alt+← o →), la vista se aleja para que veas todas tus ventanas a la vez; mantén las teclas y pulsa las flechas para elegir, y suéltalas para entrar en el lugar elegido. Desactivado, las flechas deslizan el escritorio igual que Mayús + rueda del ratón, sin alejar la vista; mantenlas para seguir deslizando.", L"Quand vous changez de place avec les raccourcis fléchés (Win+Ctrl+Alt+← ou →), la vue s’éloigne pour montrer toutes vos fenêtres d’un coup ; gardez les touches enfoncées et appuyez sur les flèches pour choisir, puis relâchez pour plonger à l’endroit choisi. Désactivé, les flèches font glisser le bureau exactement comme Maj + molette, sans éloigner la vue ; maintenez-les pour continuer à glisser.", L"Wenn Sie mit den Pfeil-Tastenkürzeln (Win+Strg+Alt+← oder →) den Ort wechseln, zoomt die Ansicht heraus, sodass Sie alle Fenster auf einmal sehen; halten Sie die Tasten, wählen Sie mit den Pfeilen und lassen Sie los, um an den gewählten Ort zu springen. Ausgeschaltet verschieben die Pfeile den Desktop genau wie Umschalt + Mausrad, ohne herauszuzoomen; gedrückt halten, um weiterzugleiten.", L"Quando cambi posto con le scorciatoie a freccia (Win+Ctrl+Alt+← o →), la vista si allontana per mostrarti tutte le finestre insieme; tieni premuti i tasti e usa le frecce per scegliere, poi rilasciali per entrare nel posto scelto. Disattivato, le frecce fanno scorrere il desktop esattamente come Maiusc + rotellina, senza allontanare la vista; tienile premute per continuare a scorrere.", L"用方向键快捷键（Win+Ctrl+Alt+← 或 →）切换位置时，视图会缩小，让你一次看到所有窗口；按住这些键并用方向键选择，松开后即进入所选位置。关闭后，方向键会像 Shift + 鼠标滚轮一样滑动桌面，不缩小视图；按住即可持续滑动。"}},
    {L"endless.seamless", {L"How the zoomed-out view looks. On: the whole desktop appears as one long continuous strip. Off: each segment appears as a separate panel.", L"Como a visão afastada aparece. Ligado: a área de trabalho inteira aparece como uma faixa comprida e contínua. Desligado: cada trecho aparece como um painel separado.", L"Cómo se ve la vista alejada. Activado: todo el escritorio aparece como una franja larga y continua. Desactivado: cada tramo aparece como un panel separado.", L"L’aspect de la vue éloignée. Activé : tout le bureau apparaît comme une longue bande continue. Désactivé : chaque segment apparaît comme un panneau séparé.", L"Wie die herausgezoomte Ansicht aussieht. Ein: Der ganze Desktop erscheint als ein langer durchgehender Streifen. Aus: Jeder Abschnitt erscheint als eigenes Feld.", L"Come appare la vista allontanata. Attivo: tutto il desktop appare come una lunga striscia continua. Disattivo: ogni sezione appare come un pannello separato.", L"缩小视图的样子。打开：整个桌面显示为一条连续的长条。关闭：每个分段显示为独立的面板。"}},
    {L"endless.indicator", {L"Shows a small indicator while you slide, so you can see where you are on the desktop. It disappears by itself shortly after you stop.", L"Mostra um pequeno indicador enquanto você desliza, para você ver em que parte da área de trabalho está. Ele some sozinho pouco depois de você parar.", L"Muestra un pequeño indicador mientras te deslizas, para que veas en qué parte del escritorio estás. Desaparece solo poco después de detenerte.", L"Affiche un petit indicateur pendant le défilement, pour voir où vous êtes sur le bureau. Il disparaît tout seul peu après l’arrêt.", L"Zeigt beim Gleiten eine kleine Anzeige, damit Sie sehen, wo auf dem Desktop Sie sind. Sie verschwindet kurz nach dem Anhalten von selbst.", L"Mostra un piccolo indicatore mentre scorri, così vedi in che punto del desktop ti trovi. Scompare da solo poco dopo che ti fermi.", L"滑动时显示一个小指示器，让你知道自己在桌面的哪个位置。停下后不久它会自动消失。"}},
    {L"endless.pinned", {L"Apps that always stay on the screen, even when you slide the desktop (useful for a music player, a chat or OBS). Type the program names without .exe, separated by ; for example: spotify;obs64. See \"Apps that stay out of the grid\" for how to find a program's name.", L"Apps que ficam sempre na tela, mesmo quando você desliza a área de trabalho (útil para um player de música, um chat ou o OBS). Escreva os nomes dos programas sem o .exe, separados por ; por exemplo: spotify;obs64. Veja em \"Apps que ficam fora da grade\" como descobrir o nome de um programa.", L"Aplicaciones que siempre se quedan en la pantalla, incluso al deslizar el escritorio (útil para un reproductor de música, un chat u OBS). Escribe los nombres de los programas sin .exe, separados por ; por ejemplo: spotify;obs64. Consulta «Apps que quedan fuera de la cuadrícula» para saber cómo encontrar el nombre de un programa.", L"Des applications qui restent toujours à l’écran, même quand vous faites glisser le bureau (utile pour un lecteur de musique, une messagerie ou OBS). Tapez les noms des programmes sans .exe, séparés par ; par exemple : spotify;obs64. Voir « Applications hors de la grille » pour savoir comment trouver le nom d’un programme.", L"Apps, die immer auf dem Bildschirm bleiben, auch wenn Sie den Desktop verschieben (praktisch für einen Musikplayer, einen Chat oder OBS). Geben Sie die Programmnamen ohne .exe ein, getrennt durch ; zum Beispiel: spotify;obs64. Wie Sie den Namen eines Programms finden, steht unter „Apps außerhalb des Rasters“.", L"App che restano sempre sullo schermo, anche quando fai scorrere il desktop (utile per un lettore musicale, una chat o OBS). Scrivi i nomi dei programmi senza .exe, separati da ; ad esempio: spotify;obs64. Vedi «App che restano fuori dalla griglia» per sapere come trovare il nome di un programma.", L"即使滑动桌面也始终留在屏幕上的应用（适合音乐播放器、聊天工具或 OBS）。输入程序名称（不带 .exe），用 ; 分隔，例如：spotify;obs64。如何查找程序名称，请参见“不进入网格的应用”。"}},
    {L"borders.color", {L"The color of the border around the active window. Click the colored square to choose a color.", L"A cor da borda em volta da janela ativa. Clique no quadradinho colorido para escolher uma cor.", L"El color del borde alrededor de la ventana activa. Haz clic en el cuadradito de color para elegir uno.", L"La couleur de la bordure autour de la fenêtre active. Cliquez sur le petit carré coloré pour choisir une couleur.", L"Die Farbe des Rahmens um das aktive Fenster. Klicken Sie auf das farbige Quadrat, um eine Farbe zu wählen.", L"Il colore del bordo attorno alla finestra attiva. Fai clic sul quadratino colorato per scegliere un colore.", L"活动窗口周围边框的颜色。单击彩色小方块即可选择颜色。"}},
    {L"borders.style", {L"How the border looks. Solid: one fixed color. Pulse: the color slowly fades in and out. Rainbow: it cycles through every color. Gradient: it blends two colors (the second one appears below once you pick this).", L"Como a borda aparece. Fixa: uma cor parada. Pulsar: a cor acende e apaga devagar. Arco-íris: passa por todas as cores. Degradê: mistura duas cores (a segunda aparece logo abaixo quando você escolhe esta).", L"Cómo se ve el borde. Fijo: un color quieto. Pulsar: el color se enciende y se apaga despacio. Arcoíris: recorre todos los colores. Degradado: mezcla dos colores (el segundo aparece debajo al elegir esta opción).", L"L’aspect de la bordure. Fixe : une seule couleur. Pulsation : la couleur s’allume et s’éteint doucement. Arc-en-ciel : elle passe par toutes les couleurs. Dégradé : elle mélange deux couleurs (la seconde apparaît dessous quand vous choisissez ceci).", L"Wie der Rahmen aussieht. Fest: eine feste Farbe. Pulsieren: Die Farbe wird langsam heller und dunkler. Regenbogen: Sie durchläuft alle Farben. Verlauf: Sie mischt zwei Farben (die zweite erscheint darunter, wenn Sie dies wählen).", L"Come appare il bordo. Fisso: un colore fermo. Pulsante: il colore si accende e si spegne lentamente. Arcobaleno: passa per tutti i colori. Sfumato: unisce due colori (il secondo compare sotto quando scegli questa opzione).", L"边框的样子。固定：单一颜色。脉动：颜色缓慢地亮起和变暗。彩虹：依次显示所有颜色。渐变：混合两种颜色（选择此项后，第二种颜色会出现在下方）。"}},
    {L"borders.color2", {L"Only for the Gradient effect: the second color of the blend.", L"Só para o efeito Degradê: a segunda cor da mistura.", L"Solo para el efecto Degradado: el segundo color de la mezcla.", L"Uniquement pour l’effet Dégradé : la seconde couleur du mélange.", L"Nur für den Verlauf-Effekt: die zweite Farbe der Mischung.", L"Solo per l’effetto Sfumato: il secondo colore della miscela.", L"仅用于“渐变”效果：混合的第二种颜色。"}},
    {L"borders.speed", {L"For the Pulse, Rainbow and Gradient effects: how many seconds one full cycle takes. Bigger numbers are slower and calmer.", L"Para os efeitos Pulsar, Arco-íris e Degradê: quantos segundos leva um ciclo completo. Números maiores ficam mais lentos e calmos.", L"Para los efectos Pulsar, Arcoíris y Degradado: cuántos segundos dura un ciclo completo. Los números más altos son más lentos y tranquilos.", L"Pour les effets Pulsation, Arc-en-ciel et Dégradé : combien de secondes dure un cycle complet. Plus le nombre est grand, plus c’est lent et calme.", L"Für die Effekte Pulsieren, Regenbogen und Verlauf: wie viele Sekunden ein ganzer Durchlauf dauert. Größere Zahlen sind langsamer und ruhiger.", L"Per gli effetti Pulsante, Arcobaleno e Sfumato: quanti secondi dura un ciclo completo. Numeri più alti sono più lenti e tranquilli.", L"用于“脉动”“彩虹”和“渐变”效果：完成一个完整循环所需的秒数。数字越大越慢、越柔和。"}},
    {L"borders.width", {L"How thick the border is, in pixels.", L"A grossura da borda, em pixels.", L"El grosor del borde, en píxeles.", L"L’épaisseur de la bordure, en pixels.", L"Die Dicke des Rahmens in Pixeln.", L"Lo spessore del bordo, in pixel.", L"边框的粗细，单位为像素。"}},
    {L"borders.glow", {L"A soft light around the border, in pixels. 0 means no glow.", L"Uma luz suave em volta da borda, em pixels. 0 é sem brilho.", L"Una luz suave alrededor del borde, en píxeles. 0 es sin brillo.", L"Une lumière douce autour de la bordure, en pixels. 0 signifie sans halo.", L"Ein weiches Leuchten um den Rahmen, in Pixeln. 0 bedeutet kein Leuchten.", L"Una luce morbida attorno al bordo, in pixel. 0 significa nessun bagliore.", L"边框周围的柔和光晕，单位为像素。0 表示没有光晕。"}},
    {L"borders.radius", {L"How rounded the corners of the border are, in pixels. 8 matches the rounded windows of Windows 11; 0 makes square corners. If you changed \"Window corners\" in the Grid section, adjust this to match.", L"O quanto os cantos da borda são arredondados, em pixels. 8 combina com as janelas arredondadas do Windows 11; 0 deixa os cantos quadrados. Se você mudou \"Cantos das janelas\" na seção Grade, ajuste este valor para combinar.", L"Lo redondeadas que son las esquinas del borde, en píxeles. 8 coincide con las ventanas redondeadas de Windows 11; 0 deja esquinas cuadradas. Si cambiaste «Esquinas de las ventanas» en la sección Cuadrícula, ajústalo para que coincida.", L"L’arrondi des coins de la bordure, en pixels. 8 correspond aux fenêtres arrondies de Windows 11 ; 0 donne des coins carrés. Si vous avez changé « Coins des fenêtres » dans la section Grille, ajustez ceci pour que ça corresponde.", L"Wie stark die Ecken des Rahmens abgerundet sind, in Pixeln. 8 passt zu den abgerundeten Fenstern von Windows 11; 0 ergibt eckige Ecken. Wenn Sie „Fensterecken“ im Bereich Raster geändert haben, passen Sie diesen Wert an.", L"Quanto sono arrotondati gli angoli del bordo, in pixel. 8 corrisponde alle finestre arrotondate di Windows 11; 0 rende gli angoli squadrati. Se hai cambiato «Angoli delle finestre» nella sezione Griglia, regolalo di conseguenza.", L"边框圆角的大小，单位为像素。8 与 Windows 11 的圆角窗口一致；0 为直角。如果你在“网格”部分修改了“窗口圆角”，请相应调整此值。"}},
    {L"mouse.dragKey", {L"The key you hold with the mouse to move (left button) and resize (right button) windows. It is Alt by default, like AltSnap; but many design and 3D programs (Blender, Photoshop, Figma...) use Alt + drag themselves, so here you can pick Win or Ctrl + Alt instead. Wherever the help mentions Alt for moving or resizing, it means this key.", L"A tecla que você segura junto com o mouse para mover (botão esquerdo) e redimensionar (botão direito) janelas. Por padrão é Alt, como no AltSnap; mas muitos programas de design e 3D (Blender, Photoshop, Figma...) usam Alt + arrastar para outras coisas, então aqui dá para escolher Win ou Ctrl + Alt. Onde a ajuda fala em Alt para mover ou redimensionar, vale esta tecla.", L"La tecla que mantienes con el ratón para mover (botón izquierdo) y redimensionar (botón derecho) ventanas. Por defecto es Alt, como en AltSnap; pero muchos programas de diseño y 3D (Blender, Photoshop, Figma...) usan Alt + arrastrar, así que aquí puedes elegir Win o Ctrl + Alt. Donde la ayuda menciona Alt para mover o redimensionar, se refiere a esta tecla.", L"La touche que vous maintenez avec la souris pour déplacer (bouton gauche) et redimensionner (bouton droit) les fenêtres. C’est Alt par défaut, comme dans AltSnap ; mais de nombreux logiciels de design et de 3D (Blender, Photoshop, Figma...) utilisent déjà Alt + glisser, vous pouvez donc choisir Win ou Ctrl + Alt. Là où l’aide parle d’Alt pour déplacer ou redimensionner, il s’agit de cette touche.", L"Die Taste, die Sie mit der Maus halten, um Fenster zu verschieben (linke Taste) und zu skalieren (rechte Taste). Standardmäßig Alt wie bei AltSnap; viele Design- und 3D-Programme (Blender, Photoshop, Figma...) nutzen Alt + Ziehen aber selbst, daher können Sie hier Win oder Strg + Alt wählen. Wo die Hilfe Alt zum Verschieben oder Skalieren erwähnt, ist diese Taste gemeint.", L"Il tasto che tieni premuto con il mouse per spostare (pulsante sinistro) e ridimensionare (pulsante destro) le finestre. Di default è Alt, come in AltSnap; ma molti programmi di grafica e 3D (Blender, Photoshop, Figma...) usano già Alt + trascina, quindi qui puoi scegliere Win o Ctrl + Alt. Dove la guida parla di Alt per spostare o ridimensionare, si intende questo tasto.", L"用鼠标移动（左键）和调整大小（右键）窗口时按住的键。默认是 Alt，与 AltSnap 相同；但许多设计和 3D 程序（Blender、Photoshop、Figma…）自己就使用 Alt + 拖动，因此可以在这里改为 Win 或 Ctrl + Alt。帮助中提到用 Alt 移动或调整大小时，指的就是这个键。"}},
    {L"mouse.move", {L"Hold the chosen key (Alt by default) and drag with the left button anywhere inside a window to move it. Moving it this way takes the window out of the grid, so it floats freely; press Win+Ctrl+T to put it back.", L"Segure a tecla escolhida (Alt por padrão) e arraste com o botão esquerdo em qualquer ponto de uma janela para movê-la. Movida assim, a janela sai da grade e fica solta; aperte Win+Ctrl+T para devolver.", L"Mantén la tecla elegida (Alt por defecto) y arrastra con el botón izquierdo desde cualquier punto de una ventana para moverla. Al moverla así, la ventana sale de la cuadrícula y queda flotando; pulsa Win+Ctrl+T para devolverla.", L"Maintenez la touche choisie (Alt par défaut) et faites glisser avec le bouton gauche n’importe où dans une fenêtre pour la déplacer. Déplacée ainsi, la fenêtre sort de la grille et flotte librement ; appuyez sur Win+Ctrl+T pour la remettre.", L"Halten Sie die gewählte Taste (standardmäßig Alt) und ziehen Sie mit der linken Taste an beliebiger Stelle in einem Fenster, um es zu verschieben. So verschoben verlässt das Fenster das Raster und schwebt frei; mit Win+Strg+T kommt es zurück.", L"Tieni premuto il tasto scelto (Alt per impostazione predefinita) e trascina con il tasto sinistro da qualsiasi punto di una finestra per spostarla. Spostata così, la finestra esce dalla griglia e resta libera; premi Win+Ctrl+T per rimetterla.", L"按住所选的键（默认为 Alt）并用左键在窗口任意位置拖动即可移动它。这样移动后，窗口会离开网格自由浮动；按 Win+Ctrl+T 可以放回去。"}},
    {L"mouse.resize", {L"Hold the chosen key (Alt by default) and drag with the right button inside a window to resize it from the nearest corner, without having to aim at the thin edge.", L"Segure a tecla escolhida (Alt por padrão) e arraste com o botão direito dentro de uma janela para redimensioná-la pelo canto mais próximo, sem precisar mirar na borda fininha.", L"Mantén la tecla elegida (Alt por defecto) y arrastra con el botón derecho dentro de una ventana para cambiar su tamaño desde la esquina más cercana, sin tener que apuntar al borde fino.", L"Maintenez la touche choisie (Alt par défaut) et faites glisser avec le bouton droit dans une fenêtre pour la redimensionner depuis le coin le plus proche, sans viser le bord fin.", L"Halten Sie die gewählte Taste (standardmäßig Alt) und ziehen Sie mit der rechten Taste in einem Fenster, um seine Größe von der nächsten Ecke aus zu ändern, ohne den schmalen Rand treffen zu müssen.", L"Tieni premuto il tasto scelto (Alt per impostazione predefinita) e trascina con il tasto destro dentro una finestra per ridimensionarla dall’angolo più vicino, senza dover mirare al bordo sottile.", L"按住所选的键（默认为 Alt）并用右键在窗口内拖动，即可从最近的角调整大小，无需瞄准细细的边缘。"}},
    {L"mouse.radial", {L"A round menu that appears around the pointer. Hold the button you choose here over a window, point to a direction and release: the window swaps places with its neighbor on that side. Choose which button opens it: the right one, the middle one, Alt + left or Win + left. Off turns the menu off. It needs the automatic grid turned on.", L"Um menu redondo que aparece em volta do ponteiro. Segure o botão que você escolher aqui em cima de uma janela, aponte para uma direção e solte: a janela troca de lugar com a vizinha daquele lado. Escolha qual botão abre o menu: o direito, o do meio, Alt + esquerdo ou Win + esquerdo. Desligado desliga o menu. Precisa da grade automática ligada.", L"Un menú redondo que aparece alrededor del puntero. Mantén el botón que elijas aquí sobre una ventana, apunta a una dirección y suelta: la ventana cambia de lugar con su vecina de ese lado. Elige qué botón lo abre: el derecho, el central, Alt + izquierdo o Win + izquierdo. Desactivado apaga el menú. Necesita la cuadrícula automática activada.", L"Un menu rond qui apparaît autour du pointeur. Maintenez le bouton choisi ici au-dessus d’une fenêtre, pointez une direction et relâchez : la fenêtre échange sa place avec sa voisine de ce côté. Choisissez quel bouton l’ouvre : le droit, celui du milieu, Alt + gauche ou Win + gauche. Désactivé coupe le menu. Il faut que la grille automatique soit activée.", L"Ein rundes Menü, das um den Mauszeiger erscheint. Halten Sie die hier gewählte Taste über einem Fenster, zeigen Sie in eine Richtung und lassen Sie los: Das Fenster tauscht den Platz mit seinem Nachbarn auf dieser Seite. Wählen Sie, welche Taste es öffnet: rechts, Mitte, Alt + links oder Win + links. Aus schaltet das Menü ab. Das automatische Raster muss eingeschaltet sein.", L"Un menu rotondo che appare attorno al puntatore. Tieni premuto il tasto scelto qui sopra una finestra, punta una direzione e rilascia: la finestra scambia posto con la vicina da quel lato. Scegli quale tasto lo apre: il destro, quello centrale, Alt + sinistro o Win + sinistro. Disattivato spegne il menu. Serve la griglia automatica attiva.", L"在指针周围出现的圆形菜单。在窗口上按住这里选择的按键，指向一个方向后松开：窗口会与该方向上的相邻窗口交换位置。选择用哪个按键打开它：右键、中键、Alt + 左键或 Win + 左键。选择“关闭”即停用菜单。需要打开自动网格。"}},
    {L"mouse.radialTheme", {L"The look of the round menu: liquid glass, frosted glass or classic (solid).", L"A aparência do menu redondo: vidro líquido, vidro fosco ou clássico (sólido).", L"El aspecto del menú redondo: vidrio líquido, vidrio esmerilado o clásico (sólido).", L"L’apparence du menu rond : verre liquide, verre dépoli ou classique (opaque).", L"Das Aussehen des runden Menüs: flüssiges Glas, Milchglas oder klassisch (deckend).", L"L’aspetto del menu rotondo: vetro liquido, vetro smerigliato o classico (pieno).", L"圆形菜单的外观：液态玻璃、磨砂玻璃或经典（不透明）。"}},
    {L"mouse.radialColors", {L"The colors of the round menu. Same as the border: it uses the border color. Custom: you pick the ring color and the selection color in the two options below.", L"As cores do menu redondo. As mesmas da borda: usa a cor da borda. Personalizadas: você escolhe a cor do anel e a cor da seleção nas duas opções logo abaixo.", L"Los colores del menú redondo. Los mismos del borde: usa el color del borde. Personalizados: eliges el color del anillo y el de la selección en las dos opciones de abajo.", L"Les couleurs du menu rond. Comme la bordure : il utilise la couleur de la bordure. Personnalisées : vous choisissez la couleur de l’anneau et celle de la sélection dans les deux réglages en dessous.", L"Die Farben des runden Menüs. Wie der Rahmen: Es nutzt die Rahmenfarbe. Eigene: Sie wählen die Ringfarbe und die Auswahlfarbe in den beiden Einstellungen darunter.", L"I colori del menu rotondo. Come il bordo: usa il colore del bordo. Personalizzati: scegli il colore dell’anello e quello della selezione nelle due opzioni qui sotto.", L"圆形菜单的颜色。与边框相同：使用边框颜色。自定义：在下方两个选项中分别选择环的颜色和选中项的颜色。"}},
    {L"mouse.ringColor", {L"Only with custom colors: the color of the ring of the round menu.", L"Só com cores personalizadas: a cor do anel do menu redondo.", L"Solo con colores personalizados: el color del anillo del menú redondo.", L"Uniquement avec des couleurs personnalisées : la couleur de l’anneau du menu rond.", L"Nur mit eigenen Farben: die Farbe des Rings des runden Menüs.", L"Solo con colori personalizzati: il colore dell’anello del menu rotondo.", L"仅在自定义颜色时：圆形菜单环的颜色。"}},
    {L"mouse.selColor", {L"Only with custom colors: the color of the direction you are pointing at.", L"Só com cores personalizadas: a cor da direção para onde você está apontando.", L"Solo con colores personalizados: el color de la dirección a la que apuntas.", L"Uniquement avec des couleurs personnalisées : la couleur de la direction que vous pointez.", L"Nur mit eigenen Farben: die Farbe der Richtung, auf die Sie zeigen.", L"Solo con colori personalizzati: il colore della direzione a cui stai puntando.", L"仅在自定义颜色时：你所指方向的颜色。"}},
    {L"animation.preset", {L"How windows move when they change place. Fluid: they slow down gently as they arrive. Smooth: slower and steady. Quick: fast. Glide: like Fluid, and new windows come in from the right. Soft bounce: they go a little past the spot and settle back. No animation: they jump straight to the spot, the lightest choice for slower computers.", L"Como as janelas se movem quando mudam de lugar. Fluida: desaceleram suavemente ao chegar. Suave: mais lenta e constante. Rápida: rápida. Deslizar: como a Fluida, e as janelas novas entram pela direita. Quique suave: passam um pouco do ponto e voltam. Sem animação: pulam direto para o lugar, a opção mais leve para computadores mais simples.", L"Cómo se mueven las ventanas al cambiar de lugar. Fluida: frenan suavemente al llegar. Suave: más lenta y constante. Rápida: rápida. Deslizar: como Fluida, y las ventanas nuevas entran por la derecha. Rebote suave: se pasan un poco del sitio y vuelven. Sin animación: saltan directamente al sitio, la opción más ligera para equipos modestos.", L"Comment les fenêtres bougent quand elles changent de place. Fluide : elles ralentissent doucement en arrivant. Douce : plus lente et régulière. Rapide : rapide. Glisser : comme Fluide, et les nouvelles fenêtres arrivent par la droite. Rebond doux : elles dépassent un peu et reviennent. Sans animation : elles sautent directement à leur place, le choix le plus léger pour les ordinateurs modestes.", L"Wie sich Fenster bewegen, wenn sie den Platz wechseln. Fließend: Sie bremsen beim Ankommen sanft ab. Weich: langsamer und gleichmäßig. Schnell: schnell. Gleiten: wie Fließend, und neue Fenster kommen von rechts. Sanftes Federn: Sie schießen etwas über das Ziel hinaus und kehren zurück. Keine Animation: Sie springen direkt an ihren Platz, die leichteste Wahl für schwächere Computer.", L"Come si muovono le finestre quando cambiano posto. Fluida: rallentano dolcemente all’arrivo. Morbida: più lenta e costante. Rapida: veloce. Scivolare: come Fluida, e le nuove finestre entrano da destra. Rimbalzo morbido: superano un po’ il punto e tornano. Nessuna animazione: saltano direttamente al loro posto, la scelta più leggera per i computer meno potenti.", L"窗口换位置时的移动方式。流畅：到达时平缓减速。平滑：更慢、更均匀。快速：很快。滑入：与“流畅”相同，新窗口从右侧进入。轻柔回弹：稍微越过目标再回来。无动画：直接跳到位置，是配置较低电脑最轻量的选择。"}},
    {L"animation.launchSync", {L"If you use another mod that animates windows opening, closing or minimizing (like MacOS Minimize Animation), this makes the grid wait for that animation to finish before moving the other windows, so the two don't fight. Leave it on unless windows feel slow to rearrange.", L"Se você usa outro mod que anima as janelas abrindo, fechando ou minimizando (como o MacOS Minimize Animation), isto faz a grade esperar essa animação terminar antes de mover as outras janelas, para as duas não brigarem. Deixe ligado, a não ser que as janelas pareçam demorar para se reorganizar.", L"Si usas otro mod que anima las ventanas al abrir, cerrar o minimizar (como MacOS Minimize Animation), esto hace que la cuadrícula espere a que termine esa animación antes de mover las demás ventanas, para que no choquen. Déjalo activado salvo que las ventanas tarden en reorganizarse.", L"Si vous utilisez un autre mod qui anime l’ouverture, la fermeture ou la réduction des fenêtres (comme MacOS Minimize Animation), la grille attend la fin de cette animation avant de déplacer les autres fenêtres, pour qu’elles ne se gênent pas. Laissez activé sauf si le réarrangement vous paraît lent.", L"Wenn Sie einen anderen Mod nutzen, der das Öffnen, Schließen oder Minimieren von Fenstern animiert (wie MacOS Minimize Animation), wartet das Raster, bis diese Animation fertig ist, bevor es die anderen Fenster bewegt, damit sich beide nicht stören. Lassen Sie es an, außer das Neuordnen wirkt zu langsam.", L"Se usi un altro mod che anima l’apertura, la chiusura o la riduzione delle finestre (come MacOS Minimize Animation), la griglia aspetta che quell’animazione finisca prima di spostare le altre finestre, così non si ostacolano. Lascialo attivo, a meno che il riordino non ti sembri lento.", L"如果你使用了其他为窗口打开、关闭或最小化添加动画的模组（例如 MacOS Minimize Animation），此选项会让网格等那段动画结束后再移动其他窗口，避免两者互相干扰。除非觉得窗口重新排列太慢，否则请保持开启。"}},
    {L"hotkeys.panel", {L"Opens this settings panel from anywhere. Useful if you hid the tray icon.", L"Abre este painel de configurações de qualquer lugar. Útil se você escondeu o ícone da bandeja.", L"Abre este panel de configuración desde cualquier lugar. Útil si ocultaste el icono de la bandeja.", L"Ouvre ce panneau de réglages de n’importe où. Pratique si vous avez masqué l’icône de la barre d’état.", L"Öffnet dieses Einstellungsfenster von überall. Praktisch, wenn Sie das Infobereichssymbol ausgeblendet haben.", L"Apre questo pannello delle impostazioni da qualsiasi punto. Utile se hai nascosto l’icona nell’area di notifica.", L"在任何地方打开此设置面板。如果你隐藏了托盘图标会很有用。"}},
    {L"hotkeys.layout", {L"Switches to the next layout of the grid (columns, rows, grid...). With smooth scrolling, it changes the width of the active window instead: a third, half, two thirds, the whole screen.", L"Passa para o próximo layout da grade (colunas, linhas, grade...). Na rolagem contínua, muda a largura da janela ativa: um terço, metade, dois terços, a tela inteira.", L"Pasa al siguiente diseño de la cuadrícula (columnas, filas, cuadrícula...). En el desplazamiento continuo cambia el ancho de la ventana activa: un tercio, media, dos tercios, la pantalla entera.", L"Passe à la disposition suivante de la grille (colonnes, lignes, grille...). En défilement continu, change plutôt la largeur de la fenêtre active : un tiers, moitié, deux tiers, l’écran entier.", L"Wechselt zum nächsten Layout des Rasters (Spalten, Zeilen, Raster ...). Beim fließenden Scrollen ändert es stattdessen die Breite des aktiven Fensters: ein Drittel, halb, zwei Drittel, ganzer Bildschirm.", L"Passa al layout successivo della griglia (colonne, righe, griglia...). Nello scorrimento continuo cambia invece la larghezza della finestra attiva: un terzo, metà, due terzi, lo schermo intero.", L"切换到网格的下一个布局（列、行、网格……）。在连续滚动中，则改为调整活动窗口的宽度：三分之一、一半、三分之二、整个屏幕。"}},
    {L"hotkeys.float", {L"Takes the active window out of the grid so you can place it wherever you want. Press it again to put the window back into the grid.", L"Tira a janela ativa da grade para você colocar onde quiser. Aperte de novo para a janela voltar para a grade.", L"Saca la ventana activa de la cuadrícula para que la pongas donde quieras. Púlsalo otra vez para devolverla a la cuadrícula.", L"Sort la fenêtre active de la grille pour la placer où vous voulez. Appuyez de nouveau pour la remettre dans la grille.", L"Nimmt das aktive Fenster aus dem Raster, damit Sie es beliebig platzieren können. Erneut drücken, um es ins Raster zurückzulegen.", L"Toglie la finestra attiva dalla griglia così puoi metterla dove vuoi. Premilo di nuovo per rimetterla nella griglia.", L"将活动窗口移出网格，让你随意摆放。再按一次即可放回网格。"}},
    {L"hotkeys.retile", {L"Puts every window back in its place in the grid. Use it if something looks out of order.", L"Coloca todas as janelas de volta no lugar da grade. Use se algo parecer fora de ordem.", L"Vuelve a colocar todas las ventanas en su sitio de la cuadrícula. Úsalo si algo parece desordenado.", L"Remet toutes les fenêtres à leur place dans la grille. Utile si quelque chose semble en désordre.", L"Setzt alle Fenster wieder an ihren Platz im Raster. Nützlich, wenn etwas durcheinander aussieht.", L"Rimette tutte le finestre al loro posto nella griglia. Usalo se qualcosa sembra fuori posto.", L"把所有窗口放回网格中的位置。看起来有些乱时可以用它。"}},
    {L"hotkeys.monocle", {L"Shows one window at a time, filling the screen, for focusing on a single task. Press it again to return to the normal grid.", L"Mostra uma janela por vez, ocupando a tela toda, para focar numa tarefa só. Aperte de novo para voltar à grade normal.", L"Muestra una ventana a la vez, ocupando toda la pantalla, para concentrarte en una sola tarea. Púlsalo otra vez para volver a la cuadrícula normal.", L"Affiche une fenêtre à la fois, en plein écran, pour se concentrer sur une seule tâche. Appuyez de nouveau pour revenir à la grille normale.", L"Zeigt jeweils ein Fenster bildschirmfüllend, um sich auf eine Aufgabe zu konzentrieren. Erneut drücken, um zum normalen Raster zurückzukehren.", L"Mostra una finestra alla volta, a tutto schermo, per concentrarti su un solo compito. Premilo di nuovo per tornare alla griglia normale.", L"每次只显示一个窗口并占满屏幕，便于专注于一项任务。再按一次即可回到普通网格。"}},
    {L"hotkeys.swap", {L"Hold these keys and press an arrow to swap the active window with its neighbor in that direction. With smooth scrolling: ← and → move the window's column along the row, ↑ and ↓ make the column wider or narrower. To change it, click it and press only the keys you want to hold (the arrows are added by themselves).", L"Segure estas teclas e aperte uma seta para trocar a janela ativa de lugar com a vizinha naquela direção. Na rolagem contínua: ← e → movem a coluna da janela pela fila, ↑ e ↓ deixam a coluna mais larga ou mais estreita. Para mudar, clique e aperte só as teclas que você quer segurar (as setas entram sozinhas).", L"Mantén estas teclas y pulsa una flecha para intercambiar la ventana activa con su vecina en esa dirección. En el desplazamiento continuo: ← y → mueven la columna de la ventana por la fila, ↑ y ↓ hacen la columna más ancha o más estrecha. Para cambiarlo, haz clic y pulsa solo las teclas que quieres mantener (las flechas se añaden solas).", L"Maintenez ces touches et appuyez sur une flèche pour échanger la fenêtre active avec sa voisine dans cette direction. En défilement continu : ← et → déplacent la colonne de la fenêtre le long de la rangée, ↑ et ↓ élargissent ou rétrécissent la colonne. Pour le changer, cliquez et appuyez seulement sur les touches à maintenir (les flèches s’ajoutent toutes seules).", L"Halten Sie diese Tasten und drücken Sie einen Pfeil, um das aktive Fenster mit seinem Nachbarn in dieser Richtung zu tauschen. Beim fließenden Scrollen: ← und → verschieben die Spalte des Fensters in der Reihe, ↑ und ↓ machen die Spalte breiter oder schmaler. Zum Ändern klicken und nur die zu haltenden Tasten drücken (die Pfeile kommen von selbst dazu).", L"Tieni premuti questi tasti e premi una freccia per scambiare la finestra attiva con la vicina in quella direzione. Nello scorrimento continuo: ← e → spostano la colonna della finestra lungo la fila, ↑ e ↓ rendono la colonna più larga o più stretta. Per cambiarlo, fai clic e premi solo i tasti da tenere (le frecce si aggiungono da sole).", L"按住这些键再按方向键，即可让活动窗口与该方向上的相邻窗口交换位置。在连续滚动中：← 和 → 沿着这一行移动窗口所在的列，↑ 和 ↓ 让该列变宽或变窄。要更改时，单击后只按下需要按住的键（方向键会自动加上）。"}},
    {L"hotkeys.stack", {L"Only with smooth scrolling, like in niri. Hold these keys and press an arrow: ← or → puts the active window into the column next to it (one above the other), or takes it out of its column again; ↑ or ↓ moves it up or down inside its column. You can also stack windows by dropping one onto the middle of another in the overview.", L"Só na rolagem contínua, como no niri. Segure estas teclas e aperte uma seta: ← ou → coloca a janela ativa na coluna do lado (uma em cima da outra), ou tira ela da coluna de novo; ↑ ou ↓ sobe ou desce a janela dentro da coluna. Você também empilha janelas soltando uma no meio de outra na visão afastada.", L"Solo con desplazamiento continuo, como en niri. Mantén estas teclas y pulsa una flecha: ← o → mete la ventana activa en la columna de al lado (una encima de otra) o la saca de su columna; ↑ o ↓ la sube o baja dentro de la columna. También puedes apilar ventanas soltando una en el centro de otra en la vista alejada.", L"Uniquement en défilement continu, comme dans niri. Maintenez ces touches et appuyez sur une flèche : ← ou → met la fenêtre active dans la colonne voisine (l’une au-dessus de l’autre) ou l’en ressort ; ↑ ou ↓ la monte ou la descend dans sa colonne. Vous pouvez aussi empiler des fenêtres en en déposant une au milieu d’une autre dans la vue éloignée.", L"Nur beim fließenden Scrollen, wie in niri. Halten Sie diese Tasten und drücken Sie einen Pfeil: ← oder → setzt das aktive Fenster in die Nachbarspalte (übereinander) oder holt es wieder heraus; ↑ oder ↓ bewegt es in seiner Spalte nach oben oder unten. Fenster lassen sich auch stapeln, indem Sie in der Übersicht eines auf die Mitte eines anderen ziehen.", L"Solo con lo scorrimento continuo, come in niri. Tieni premuti questi tasti e premi una freccia: ← o → mette la finestra attiva nella colonna accanto (una sopra l’altra) o la toglie di nuovo dalla colonna; ↑ o ↓ la sposta su o giù nella colonna. Puoi anche impilare le finestre trascinandone una al centro di un’altra nella vista allontanata.", L"仅限连续滚动，与 niri 相同。按住这些键再按方向键：← 或 → 把活动窗口放进旁边的列（上下叠放），或再把它从列中取出；↑ 或 ↓ 在列内上下移动它。也可以在缩小视图中把一个窗口拖到另一个窗口中间来叠放。"}},
    {L"hotkeys.prev", {L"Goes to the segment on the left. With \u201cZoom out when changing segments\u201d on, the view zooms out so you can pick the place, and dives in when you release the keys. Turned off, it slides the desktop to the left exactly like Shift + mouse wheel; hold the keys to keep sliding.", L"Vai para o trecho da esquerda. Com \u201cAfastar a visão ao trocar de trecho\u201d ligado, a visão se afasta para você escolher o lugar e mergulha quando você solta as teclas. Desligado, desliza a área de trabalho para a esquerda exatamente como Shift + roda do mouse; segure as teclas para continuar deslizando.", L"Va al tramo de la izquierda. Con \u201cAlejar la vista al cambiar de tramo\u201d activado, la vista se aleja para que elijas el lugar y entra al soltar las teclas. Desactivado, desliza el escritorio a la izquierda igual que Mayús + rueda del ratón; mantén las teclas para seguir deslizando.", L"Va au segment de gauche. Avec « Dézoomer en changeant de segment » activé, la vue s’éloigne pour choisir l’endroit et plonge au relâchement des touches. Désactivé, fait glisser le bureau vers la gauche exactement comme Maj + molette ; maintenez les touches pour continuer.", L"Wechselt zum Abschnitt links. Ist „Beim Abschnittswechsel herauszoomen“ an, zoomt die Ansicht heraus, damit Sie den Ort wählen, und taucht beim Loslassen der Tasten ein. Ausgeschaltet verschiebt es den Desktop nach links genau wie Umschalt + Mausrad; Tasten gedrückt halten, um weiterzugleiten.", L"Va al tratto a sinistra. Con «Allontana la vista cambiando sezione» attivo, la vista si allontana per scegliere il posto e rientra al rilascio dei tasti. Disattivato, fa scorrere il desktop a sinistra esattamente come Maiusc + rotellina; tieni premuti i tasti per continuare.", L"前往左侧的分段。开启“切换分段时缩小视图”时，视图会缩小以便选择位置，松开按键即进入。关闭时，会像 Shift + 鼠标滚轮一样把桌面向左滑动；按住按键可持续滑动。"}},
    {L"hotkeys.next", {L"Goes to the segment on the right. With \u201cZoom out when changing segments\u201d on, the view zooms out so you can pick the place, and dives in when you release the keys. Turned off, it slides the desktop to the right exactly like Shift + mouse wheel; hold the keys to keep sliding.", L"Vai para o trecho da direita. Com \u201cAfastar a visão ao trocar de trecho\u201d ligado, a visão se afasta para você escolher o lugar e mergulha quando você solta as teclas. Desligado, desliza a área de trabalho para a direita exatamente como Shift + roda do mouse; segure as teclas para continuar deslizando.", L"Va al tramo de la derecha. Con \u201cAlejar la vista al cambiar de tramo\u201d activado, la vista se aleja para que elijas el lugar y entra al soltar las teclas. Desactivado, desliza el escritorio a la derecha igual que Mayús + rueda del ratón; mantén las teclas para seguir deslizando.", L"Va au segment de droite. Avec « Dézoomer en changeant de segment » activé, la vue s’éloigne pour choisir l’endroit et plonge au relâchement des touches. Désactivé, fait glisser le bureau vers la droite exactement comme Maj + molette ; maintenez les touches pour continuer.", L"Wechselt zum Abschnitt rechts. Ist „Beim Abschnittswechsel herauszoomen“ an, zoomt die Ansicht heraus, damit Sie den Ort wählen, und taucht beim Loslassen der Tasten ein. Ausgeschaltet verschiebt es den Desktop nach rechts genau wie Umschalt + Mausrad; Tasten gedrückt halten, um weiterzugleiten.", L"Va al tratto a destra. Con «Allontana la vista cambiando sezione» attivo, la vista si allontana per scegliere il posto e rientra al rilascio dei tasti. Disattivato, fa scorrere il desktop a destra esattamente come Maiusc + rotellina; tieni premuti i tasti per continuare.", L"前往右侧的分段。开启“切换分段时缩小视图”时，视图会缩小以便选择位置，松开按键即进入。关闭时，会像 Shift + 鼠标滚轮一样把桌面向右滑动；按住按键可持续滑动。"}},
    {L"hotkeys.home", {L"Goes straight back to the beginning of the desktop.", L"Volta direto para o começo da área de trabalho.", L"Vuelve directamente al principio del escritorio.", L"Revient directement au début du bureau.", L"Springt direkt zum Anfang des Desktops zurück.", L"Torna direttamente all’inizio del desktop.", L"直接回到桌面的开头。"}},
    {L"hotkeys.overview", {L"Zooms out to show the whole desktop so you can organize it. Drag a window to another place to move it; with smooth scrolling, drop it on the middle of another window to stack them. Use the arrows to choose a window, G to change the layout, and Esc (or the shortcut again) to go back.", L"Afasta a visão para mostrar a área de trabalho inteira e você organizar. Arraste uma janela para outro lugar para mudá-la de posição; na rolagem contínua, solte no meio de outra janela para empilhar as duas. Use as setas para escolher uma janela, G para trocar o layout e Esc (ou o atalho de novo) para voltar.", L"Aleja la vista para mostrar todo el escritorio y que lo organices. Arrastra una ventana a otro lugar para moverla; en el desplazamiento continuo, suéltala en el centro de otra ventana para apilarlas. Usa las flechas para elegir una ventana, G para cambiar el diseño y Esc (o el atajo otra vez) para volver.", L"Éloigne la vue pour montrer tout le bureau et l’organiser. Faites glisser une fenêtre ailleurs pour la déplacer ; en défilement continu, déposez-la au milieu d’une autre pour les empiler. Les flèches choisissent une fenêtre, G change la disposition, et Échap (ou le raccourci à nouveau) revient.", L"Zoomt heraus und zeigt den ganzen Desktop, damit Sie ihn ordnen können. Ziehen Sie ein Fenster an eine andere Stelle, um es zu verschieben; beim fließenden Scrollen legen Sie es auf die Mitte eines anderen Fensters, um sie zu stapeln. Mit den Pfeilen wählen Sie ein Fenster, G wechselt das Layout, Esc (oder das Kürzel erneut) führt zurück.", L"Allontana la vista per mostrare tutto il desktop e organizzarlo. Trascina una finestra in un altro punto per spostarla; nello scorrimento continuo, rilasciala al centro di un’altra finestra per impilarle. Usa le frecce per scegliere una finestra, G per cambiare layout ed Esc (o di nuovo la scorciatoia) per tornare.", L"缩小视图显示整个桌面，方便你整理。把窗口拖到别处即可移动它；在连续滚动中，把它放到另一个窗口的中间即可叠放。用方向键选择窗口，按 G 切换布局，按 Esc（或再按一次快捷键）返回。"}},
    {L"hotkeys.moveNext", {L"Takes the active window with you to the next segment. With smooth scrolling: moves it one place forward in the row.", L"Leva a janela ativa com você para o próximo trecho. Na rolagem contínua: move a janela um lugar para a frente na fila.", L"Lleva la ventana activa contigo al siguiente tramo. En el desplazamiento continuo: la mueve un lugar hacia delante en la fila.", L"Emmène la fenêtre active avec vous vers le segment suivant. En défilement continu : la déplace d’une place vers l’avant dans la rangée.", L"Nimmt das aktive Fenster mit zum nächsten Abschnitt. Beim fließenden Scrollen: verschiebt es um einen Platz nach vorn in der Reihe.", L"Porta con te la finestra attiva alla sezione successiva. Nello scorrimento continuo: la sposta di un posto in avanti nella fila.", L"把活动窗口一起带到下一个分段。在连续滚动中：把它在这一行中向前移一个位置。"}},
    {L"hotkeys.movePrev", {L"Takes the active window with you to the previous segment. With smooth scrolling: moves it one place back in the row.", L"Leva a janela ativa com você para o trecho anterior. Na rolagem contínua: move a janela um lugar para trás na fila.", L"Lleva la ventana activa contigo al tramo anterior. En el desplazamiento continuo: la mueve un lugar hacia atrás en la fila.", L"Emmène la fenêtre active avec vous vers le segment précédent. En défilement continu : la déplace d’une place vers l’arrière dans la rangée.", L"Nimmt das aktive Fenster mit zum vorherigen Abschnitt. Beim fließenden Scrollen: verschiebt es um einen Platz zurück in der Reihe.", L"Porta con te la finestra attiva alla sezione precedente. Nello scorrimento continuo: la sposta di un posto indietro nella fila.", L"把活动窗口一起带到上一个分段。在连续滚动中：把它在这一行中向后移一个位置。"}},
    {L"hotkeys.arrangements", {L"Saves how your windows are arranged, to bring it back later: one arrangement for coding, another for research, another for admin work. Arrange the windows, then press these keys + Shift + 1, 2 or 3 to save. Later, press these keys + the same number and the open windows go back to the saved places: monitor, order, segment, column width, stacked or floating. Windows are recognized by their program, so it works the next day too; programs that aren't open are skipped (the mod doesn't open them), and windows that weren't in the arrangement go after the others. The tray menu has the same, under Arrangements.",
      L"Guarda como as janelas estão arrumadas para trazer de volta depois: um arranjo para programar, outro para pesquisar, outro para tarefas administrativas. Arrume as janelas e aperte estas teclas + Shift + 1, 2 ou 3 para salvar. Depois, aperte estas teclas + o mesmo número e as janelas abertas voltam aos lugares salvos: monitor, ordem, trecho, largura da coluna, empilhadas ou soltas. As janelas são reconhecidas pelo programa, então funciona no dia seguinte também; programas que não estão abertos são pulados (o mod não os abre), e janelas que não estavam no arranjo ficam depois das outras. O menu da bandeja tem o mesmo, em Arranjos.",
      L"Guarda cómo están dispuestas tus ventanas para recuperarlo después: una disposición para programar, otra para investigar, otra para tareas administrativas. Organiza las ventanas y pulsa estas teclas + Mayús + 1, 2 o 3 para guardar. Después, pulsa estas teclas + el mismo número y las ventanas abiertas vuelven a sus lugares guardados: monitor, orden, tramo, ancho de columna, apiladas o flotantes. Las ventanas se reconocen por su programa, así que también funciona al día siguiente; los programas que no están abiertos se omiten (el mod no los abre), y las ventanas que no estaban en la disposición van después de las demás. El menú de la bandeja tiene lo mismo, en Disposiciones.",
      L"Enregistre la façon dont vos fenêtres sont disposées pour la retrouver plus tard : une disposition pour coder, une autre pour la recherche, une autre pour l’administratif. Disposez les fenêtres, puis appuyez sur ces touches + Maj + 1, 2 ou 3 pour enregistrer. Plus tard, appuyez sur ces touches + le même chiffre et les fenêtres ouvertes reprennent leurs places : écran, ordre, segment, largeur de colonne, empilées ou libres. Les fenêtres sont reconnues par leur programme, donc cela marche aussi le lendemain ; les programmes fermés sont ignorés (le mod ne les ouvre pas) et les fenêtres absentes de la disposition passent après les autres. Le menu de la zone de notification propose la même chose, sous Dispositions.",
      L"Speichert, wie Ihre Fenster angeordnet sind, um es später wiederherzustellen: eine Anordnung zum Programmieren, eine für Recherche, eine für Verwaltung. Ordnen Sie die Fenster an und drücken Sie diese Tasten + Umschalt + 1, 2 oder 3 zum Speichern. Später drücken Sie diese Tasten + dieselbe Zahl, und die offenen Fenster kehren an die gespeicherten Plätze zurück: Monitor, Reihenfolge, Abschnitt, Spaltenbreite, gestapelt oder frei. Fenster werden an ihrem Programm erkannt, daher klappt es auch am nächsten Tag; nicht geöffnete Programme werden übersprungen (der Mod öffnet sie nicht), und Fenster, die nicht in der Anordnung waren, kommen nach den anderen. Das Infobereich-Menü bietet dasselbe unter Anordnungen.",
      L"Salva come sono disposte le finestre per ripristinarle in seguito: una disposizione per programmare, una per fare ricerche, una per il lavoro amministrativo. Disponi le finestre e premi questi tasti + Maiusc + 1, 2 o 3 per salvare. Poi premi questi tasti + lo stesso numero e le finestre aperte tornano ai posti salvati: monitor, ordine, tratto, larghezza della colonna, impilate o libere. Le finestre sono riconosciute dal programma, quindi funziona anche il giorno dopo; i programmi non aperti vengono saltati (il mod non li apre) e le finestre che non erano nella disposizione vanno dopo le altre. Il menu dell’area di notifica offre lo stesso, in Disposizioni.",
      L"保存窗口的排列方式，以便之后恢复：一个用于写代码，一个用于查资料，一个用于行政事务。排好窗口后，按这些键 + Shift + 1、2 或 3 保存。之后按这些键 + 同一个数字，打开的窗口就会回到保存的位置：显示器、顺序、段、列宽、叠放或浮动。窗口按程序识别，因此第二天也能用；未打开的程序会被跳过（模组不会打开它们），不在布局中的窗口排在其他窗口之后。托盘菜单的“布局方案”中也有相同功能。"}},
    {L"hotkeys.presentation", {L"For sharing your screen in a call or a presentation. While it's on, the view of the endless desktop stays exactly where it is: scrolling, dragging, the overview and following the focused window all stop, so whoever is watching doesn't get a tour of your desktop. Windows still work normally. Press the shortcut again, or use the tray menu, to turn it off. It is not saved: the mod always starts with it off.", L"Para compartilhar a tela numa chamada ou apresentação. Enquanto está ligado, a visão da área sem fim fica exatamente onde está: rolar, arrastar, a visão afastada e seguir a janela em foco param, e quem está assistindo não faz um passeio pela sua área de trabalho. As janelas continuam funcionando normalmente. Aperte o atalho de novo, ou use o menu da bandeja, para desligar. Não fica salvo: o mod sempre começa com ele desligado.", L"Para compartir la pantalla en una llamada o presentación. Mientras está activo, la vista del escritorio infinito se queda exactamente donde está: desplazar, arrastrar, la vista general y seguir la ventana con el foco se detienen, así quien mira no hace un recorrido por tu escritorio. Las ventanas siguen funcionando con normalidad. Pulsa el atajo de nuevo, o usa el menú de la bandeja, para desactivarlo. No se guarda: el mod siempre empieza con él desactivado.", L"Pour partager votre écran lors d’un appel ou d’une présentation. Tant qu’il est actif, la vue du bureau infini reste exactement où elle est : le défilement, le glissement, la vue d’ensemble et le suivi de la fenêtre active s’arrêtent, et ceux qui regardent ne font pas le tour de votre bureau. Les fenêtres fonctionnent normalement. Appuyez à nouveau sur le raccourci, ou utilisez le menu de la zone de notification, pour le désactiver. Il n’est pas enregistré : le mod démarre toujours avec ce mode désactivé.", L"Zum Teilen des Bildschirms in einem Anruf oder einer Präsentation. Solange er aktiv ist, bleibt die Ansicht des endlosen Desktops genau dort, wo sie ist: Scrollen, Ziehen, die Übersicht und das Folgen des aktiven Fensters halten an, damit Zuschauer keine Rundreise über Ihren Desktop bekommen. Fenster funktionieren normal weiter. Drücken Sie das Kürzel erneut oder nutzen Sie das Infobereich-Menü, um ihn auszuschalten. Er wird nicht gespeichert: Der Mod startet immer ohne ihn.", L"Per condividere lo schermo in una chiamata o in una presentazione. Finché è attiva, la vista del desktop infinito resta esattamente dov’è: scorrimento, trascinamento, vista d’insieme e inseguimento della finestra attiva si fermano, così chi guarda non fa un giro del tuo desktop. Le finestre funzionano normalmente. Premi di nuovo la scorciatoia, o usa il menu dell’area di notifica, per disattivarla. Non viene salvata: il mod parte sempre con la modalità disattivata.", L"用于在通话或演示中共享屏幕。开启期间，无尽桌面的视图会完全停在原处：滚动、拖动、概览以及跟随焦点窗口都会停止，观看者不会看到你的桌面被来回浏览。窗口本身照常工作。再次按下快捷键或使用托盘菜单即可关闭。此设置不会保存：模组每次启动时都处于关闭状态。"}},
    {L"backup.save", {L"Saves every setting of the mod to a .edesktop file. Keep it to take your setup to another computer or to recover it after reinstalling.", L"Salva todas as configurações do mod num arquivo .edesktop. Guarde para levar sua configuração para outro computador ou recuperar depois de reinstalar.", L"Guarda todas las configuraciones del mod en un archivo .edesktop. Consérvalo para llevar tu configuración a otro equipo o recuperarla tras reinstalar.", L"Enregistre tous les réglages du mod dans un fichier .edesktop. Gardez-le pour emporter votre configuration sur un autre ordinateur ou la récupérer après une réinstallation.", L"Speichert alle Einstellungen des Mods in einer .edesktop-Datei. Bewahren Sie sie auf, um Ihre Einrichtung auf einen anderen Computer mitzunehmen oder nach einer Neuinstallation wiederherzustellen.", L"Salva tutte le impostazioni del mod in un file .edesktop. Conservalo per portare la tua configurazione su un altro computer o recuperarla dopo una reinstallazione.", L"把模组的所有设置保存到 .edesktop 文件中。保留它，就能把配置带到另一台电脑，或在重装后恢复。"}},
    {L"backup.load", {L"Opens a .edesktop file saved before and puts all of its settings back.", L"Abre um arquivo .edesktop salvo antes e coloca todas as configurações dele de volta.", L"Abre un archivo .edesktop guardado antes y restaura todas sus configuraciones.", L"Ouvre un fichier .edesktop enregistré auparavant et rétablit tous ses réglages.", L"Öffnet eine zuvor gespeicherte .edesktop-Datei und stellt alle ihre Einstellungen wieder her.", L"Apre un file .edesktop salvato in precedenza e ripristina tutte le sue impostazioni.", L"打开之前保存的 .edesktop 文件，并恢复其中的所有设置。"}},
    {L"backup.reset", {L"Undoes every change made in this panel, after asking you to confirm. The mod goes back to the values set on the mod's page in Windhawk (if you never changed them there, those are the original defaults). Save a backup first if you might want your settings back.", L"Desfaz todas as mudanças feitas neste painel, depois de pedir confirmação. O mod volta para os valores da página do mod no Windhawk (se você nunca mudou nada lá, são os padrões originais). Faça um backup antes, se puder querer suas configurações de volta.", L"Deshace todos los cambios hechos en este panel, tras pedir confirmación. El mod vuelve a los valores de la página del mod en Windhawk (si nunca cambiaste nada allí, son los originales). Haz antes una copia de seguridad si quizá quieras recuperar tus configuraciones.", L"Annule tous les changements faits dans ce panneau, après confirmation. Le mod revient aux valeurs de la page du mod dans Windhawk (si vous n’y avez rien changé, ce sont les valeurs d’origine). Faites d’abord une sauvegarde si vous risquez de vouloir retrouver vos réglages.", L"Macht nach einer Rückfrage alle Änderungen in diesem Fenster rückgängig. Der Mod kehrt zu den Werten auf der Seite des Mods in Windhawk zurück (wenn Sie dort nichts geändert haben, sind das die ursprünglichen). Sichern Sie vorher, falls Sie Ihre Einstellungen zurückhaben möchten.", L"Annulla tutte le modifiche fatte in questo pannello, dopo aver chiesto conferma. Il mod torna ai valori della pagina del mod in Windhawk (se non hai mai cambiato nulla lì, sono quelli originali). Fai prima un backup se potresti volere indietro le tue impostazioni.", L"在你确认后，撤销在此面板中所做的全部更改。模组会恢复为 Windhawk 中该模组页面上的值（如果你从未在那里修改过，就是原始默认值）。如果以后可能还想要现在的设置，请先备份。"}},
    {L"backup.help", {L"This page.", L"Esta página.", L"Esta página.", L"Cette page.", L"Diese Seite.", L"Questa pagina.", L"本页面。"}},
    {L"backup.testOpen", {L"Opens an empty window to practice with, so you can try the grid, the endless desktop, the borders and the shortcuts without touching your real windows. Each click opens one more (up to 12). They behave like any app window: close them with the X or with the button below.", L"Abre uma janela vazia para você treinar, testando a grade, a área sem fim, as bordas e os atalhos sem mexer nas suas janelas de verdade. Cada clique abre mais uma (até 12). Elas se comportam como a janela de qualquer app: feche pelo X ou pelo botão logo abaixo.", L"Abre una ventana vacía para practicar, así pruebas la cuadrícula, el escritorio sin fin, los bordes y los atajos sin tocar tus ventanas reales. Cada clic abre una más (hasta 12). Se comportan como la ventana de cualquier aplicación: ciérralas con la X o con el botón de abajo.", L"Ouvre une fenêtre vide pour s’entraîner, afin d’essayer la grille, le bureau sans fin, les bordures et les raccourcis sans toucher à vos vraies fenêtres. Chaque clic en ouvre une de plus (jusqu’à 12). Elles se comportent comme la fenêtre de n’importe quelle application : fermez-les avec le X ou avec le bouton en dessous.", L"Öffnet ein leeres Übungsfenster, damit Sie Raster, endlosen Desktop, Rahmen und Tastenkürzel ausprobieren können, ohne Ihre echten Fenster anzufassen. Jeder Klick öffnet eines mehr (bis zu 12). Sie verhalten sich wie jedes App-Fenster: Schließen Sie sie mit dem X oder mit der Schaltfläche darunter.", L"Apre una finestra vuota per fare pratica, così provi la griglia, il desktop infinito, i bordi e le scorciatoie senza toccare le tue finestre vere. Ogni clic ne apre un’altra (fino a 12). Si comportano come la finestra di qualsiasi app: chiudile con la X o con il pulsante qui sotto.", L"打开一个空白的练习窗口，让你在不动真实窗口的情况下试用网格、无限桌面、边框和快捷键。每单击一次就多开一个（最多 12 个）。它们和普通应用窗口一样：用 X 或下面的按钮关闭。"}},
    {L"backup.testClose", {L"Closes every test window at once.", L"Fecha todas as janelas de teste de uma vez.", L"Cierra todas las ventanas de prueba a la vez.", L"Ferme toutes les fenêtres de test d’un coup.", L"Schließt alle Testfenster auf einmal.", L"Chiude tutte le finestre di prova in una volta.", L"一次关闭所有测试窗口。"}},
};
static PCWSTR HelpText(PCWSTR key) {
    for (const HelpRow& r : kHelpRows)
        if (!wcscmp(r.key, key)) return r.t[CfgLang()];
    return nullptr;
}


// Rolagem contínua ("A rolagem para" = borda de janela ou onde parar): em vez de uma grade por trecho, as
// janelas do monitor principal formam uma fila infinita de colunas, como no niri.
static std::atomic<bool> g_stripCont{false};
static int g_colWDefault = -1;  // largura de uma coluna nova: -1 = pelo layout, 0 = a do app, 1 = ⅓, 2 = ½, 3 = ⅔, 4 = a tela toda
static bool g_stripRegroup = false;
static bool g_stripEdgeStop = false;  // "A rolagem para": na borda de uma janela
static std::unordered_set<HWND> g_stripAdaptive;  // a última da fila, que se ajusta à visão (sob g_stripLock)
// a largura mínima e a máxima dela (a parte visível), para o deslize mostrar a mesma largura que ela vai ter
static std::unordered_map<HWND, std::pair<LONG, LONG>> g_stripAdaptRange;
static std::unordered_set<HWND> g_stripNoPark;  // "onde parar": maximizadas aparecem mesmo cortadas (sob g_stripLock)  // o layout mudou: reagrupa as colunas da faixa contínua pelo layout novo
static std::wstring GetStr(PCWSTR name) { return CfgStr(name); }

namespace panel {
void RequestOpen();  // a engrenagem da visão afastada abre o painel
}

static std::vector<std::wstring> g_ignore;

static std::wstring Lower(std::wstring v) {
    for (auto& ch : v) ch = (wchar_t)towlower(ch);
    return v;
}

// "Ctrl+Alt+G" -> modificadores + tecla. Vazio ou inválido = false (atalho desligado).
// Nomes das teclas nos atalhos (o painel escreve assim e o leitor abaixo entende).
static const struct { UINT vk; PCWSTR name; } kKeyNames[] = {
    {VK_LEFT, L"Left"}, {VK_RIGHT, L"Right"}, {VK_UP, L"Up"}, {VK_DOWN, L"Down"}, {VK_HOME, L"Home"}, {VK_END, L"End"},
    {VK_PRIOR, L"PageUp"}, {VK_NEXT, L"PageDown"}, {VK_INSERT, L"Insert"}, {VK_DELETE, L"Delete"}, {VK_SPACE, L"Space"},
    {VK_BACK, L"Backspace"}, {VK_RETURN, L"Enter"}, {VK_OEM_COMMA, L"Comma"}, {VK_OEM_PERIOD, L"Period"}, {VK_OEM_MINUS, L"Minus"},
    {VK_OEM_PLUS, L"Plus"}};

static std::wstring KeyName(UINT vk) {
    if ((vk >= 'A' && vk <= 'Z') || (vk >= '0' && vk <= '9')) return std::wstring(1, (wchar_t)vk);
    if (vk >= VK_F1 && vk <= VK_F24) return L"F" + std::to_wstring(vk - VK_F1 + 1);
    for (const auto& k : kKeyNames)
        if (k.vk == vk) return k.name;
    return L"";
}

static UINT KeyFromName(const std::wstring& lowerName) {
    if (lowerName.size() == 1 && iswalnum(lowerName[0])) return (UINT)towupper(lowerName[0]);
    if (lowerName.size() >= 2 && lowerName[0] == L'f' && iswdigit(lowerName[1])) {
        int n = _wtoi(lowerName.c_str() + 1);
        if (n >= 1 && n <= 24) return VK_F1 + n - 1;
    }
    for (const auto& k : kKeyNames)
        if (_wcsicmp(k.name, lowerName.c_str()) == 0) return k.vk;
    return 0;
}

static bool ParseHotkey(const std::wstring& text, UINT* mods, UINT* vk) {
    UINT m = MOD_NOREPEAT, key = 0;
    std::wstring t = Lower(text), tok;
    t += L"+";
    for (wchar_t ch : t) {
        if (ch == L'+') {
            size_t a = tok.find_first_not_of(L" \t"), b = tok.find_last_not_of(L" \t");
            tok = a == std::wstring::npos ? L"" : tok.substr(a, b - a + 1);
            if (tok == L"ctrl" || tok == L"control") m |= MOD_CONTROL;
            else if (tok == L"alt") m |= MOD_ALT;
            else if (tok == L"shift") m |= MOD_SHIFT;
            else if (tok == L"win") m |= MOD_WIN;
            else if (UINT k = KeyFromName(tok)) key = k;
            else if (!tok.empty()) return false;
            tok.clear();
        } else tok += ch;
    }
    if (!key || m == MOD_NOREPEAT) return false;  // exige tecla e ao menos um modificador
    *mods = m; *vk = key;
    return true;
}

static void LoadIgnoreList() {
    std::wstring raw = Lower(GetStr(L"grid.ignoreList"));
    std::vector<std::wstring> out;
    size_t i = 0;
    while (i <= raw.size()) {
        size_t j = raw.find_first_of(L";\n", i);
        if (j == std::wstring::npos) j = raw.size();
        std::wstring t = raw.substr(i, j - i);
        size_t a = t.find_first_not_of(L" \t\r"), b = t.find_last_not_of(L" \t\r");
        if (a != std::wstring::npos) out.push_back(t.substr(a, b - a + 1));
        i = j + 1;
    }
    g_ignore = std::move(out);
}

// Nome do arquivo do programa de um processo, em minúsculas (ex.: "chrome.exe"); vazio se não der para ler.
static std::wstring ProcessExeName(DWORD pid) {
    std::wstring name;
    HANDLE p = pid ? OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION, FALSE, pid) : nullptr;
    if (!p) return name;
    wchar_t path[MAX_PATH] = L"";
    DWORD len = MAX_PATH;
    if (QueryFullProcessImageNameW(p, 0, path, &len)) {
        const wchar_t* base = wcsrchr(path, L'\\');
        name = Lower(base ? base + 1 : path);
    }
    CloseHandle(p);
    return name;
}

// Programa dono da janela. Apps da Microsoft Store (Configurações, Calculadora...) têm a moldura no
// ApplicationFrameHost.exe e o conteúdo no processo do app: nesse caso vale o processo do conteúdo.
// O resultado fica guardado por janela, porque a consulta é feita a cada evento de janela.
static std::wstring WindowExeName(HWND h) {
    struct Entry { HWND h; DWORD pid; std::wstring name; };
    static std::vector<Entry> cache;
    DWORD pid = 0;
    GetWindowThreadProcessId(h, &pid);
    for (const auto& e : cache)
        if (e.h == h && e.pid == pid && e.name != L"applicationframehost.exe") return e.name;
    std::wstring name = ProcessExeName(pid);
    if (name == L"applicationframehost.exe") {
        HWND core = FindWindowExW(h, nullptr, L"Windows.UI.Core.CoreWindow", nullptr);
        DWORD cpid = 0;
        if (core) GetWindowThreadProcessId(core, &cpid);
        if (cpid && cpid != pid) {
            std::wstring inner = ProcessExeName(cpid);
            if (!inner.empty()) name = inner;
        }
    }
    cache.erase(std::remove_if(cache.begin(), cache.end(), [&](const Entry& e) { return e.h == h; }), cache.end());
    if (cache.size() >= 128) cache.erase(cache.begin());
    cache.push_back({h, pid, name});
    return name;
}

// Lista de aplicativos que ficam fora da grade. Um item vale se for o nome do programa (com ou sem ".exe":
// "spotify" = spotify.exe) ou se aparecer no título da janela (ou na classe dela).
static bool IsIgnored(HWND h, PCWSTR cls) {
    if (g_ignore.empty()) return false;
    const std::wstring exe = WindowExeName(h);
    wchar_t title[256] = L"";
    GetWindowTextW(h, title, 256);
    const std::wstring t = Lower(title), c = Lower(cls);
    for (const auto& k : g_ignore) {
        const bool hasExt = k.size() > 4 && k.compare(k.size() - 4, 4, L".exe") == 0;
        if (!exe.empty() && exe == (hasExt ? k : k + L".exe")) return true;
        if (!hasExt && (t.find(k) != std::wstring::npos || c.find(k) != std::wstring::npos)) return true;
    }
    return false;
}

// "#RRGGBB" ou "RRGGBB" -> cor. Retorna false (e não mexe em out) se o texto não tiver 6 dígitos.
static bool ParseHexColor(const std::wstring& text, COLORREF* out) {
    size_t k = 0;
    while (k < text.size() && (text[k] == L'#' || iswspace(text[k]))) k++;
    if (text.size() - k < 6) return false;
    for (size_t i = k; i < k + 6; i++)
        if (!iswxdigit(text[i])) return false;  // exactly six hex digits ("7B8CFZ" is not a color)
    unsigned long v = wcstoul(text.substr(k, 6).c_str(), nullptr, 16);
    *out = RGB((v >> 16) & 0xFF, (v >> 8) & 0xFF, v & 0xFF);
    return true;
}

static void LoadSettings() {
    LoadIgnoreList();
    Config c;
    // the same limits as the panel (a huge value typed in Windhawk would push windows off the monitor)
    c.gap = std::clamp(CfgInt(L"grid.gap"), 0, 60);
    c.padding = std::clamp(CfgInt(L"grid.padding"), 0, 80);
    c.mBottom = std::clamp(CfgInt(L"grid.marginBottom"), 0, 200);

    {
        std::wstring l = GetStr(L"grid.layout");
        c.layout = l == L"columns" ? 1 : l == L"rows" ? 2 : l == L"grid" ? 3 : l == L"mainleft" ? 4 : l == L"maintop" ? 5 :
                   l == L"columns3" ? 7 : 0;  // 6 = tudo maximizado (só pelo atalho)
        static int s_lastLayout = -1;
        // only a new layout in the settings drops the one picked with the shortcut (not any other change)
        if (s_lastLayout != c.layout) g_layoutRt = -1;
        if (s_lastLayout >= 0 && s_lastLayout != c.layout) g_stripRegroup = true;  // layout trocado no painel
        s_lastLayout = c.layout;
    }
    {
        c.hz = 0;  // sempre no ritmo do DWM
        c.launchSync = CfgBool(L"animation.launchSync");
        c.keepMaximized = CfgBool(L"grid.keepMaximized");
        c.smallWin = std::clamp(CfgInt(L"grid.smallWindows"), 0, 1200);
        c.ownedWindows = CfgBool(L"grid.ownedWindows");
        g_stripCont = CfgStr(L"endless.stop") != L"segment";
        g_stripEdgeStop = CfgStr(L"endless.stop") == L"window";
        const std::wstring cw = CfgStr(L"endless.colWidth");
        g_colWDefault = cw == L"third" ? 1 : cw == L"twothirds" ? 3 : cw == L"full" ? 4 : cw == L"app" ? 0 : cw == L"half" ? 2 : -1;
    }

    std::wstring corners = GetStr(L"grid.corners");
    if (corners == L"round") c.corner = 2;
    else if (corners == L"small") c.corner = 3;
    else if (corners == L"square") c.corner = 1;
    else c.corner = -1;

    // Estilos de animação: todos desaceleram até parar, sem passar do ponto nem quicar.
    // (a janela mantém o tamanho durante o movimento, então a entrada é sempre um deslize curto, não uma escala)
    std::wstring preset = GetStr(L"animation.preset");
    if (preset == L"smooth") {         // Suave: mais lenta e uniforme, a janela nova só aparece no lugar
        c.duration = 420; c.bez = {0.4, 0.0, 0.2, 1.0}; c.entry = EN_NONE;
    } else if (preset == L"quick" || preset == L"snappy") {  // Rápida
        c.duration = 200; c.bez = {0.2, 0.9, 0.3, 1.0}; c.entry = EN_NONE;
    } else if (preset == L"glide") {   // Deslizar: a janela nova entra pela direita
        c.duration = 380; c.bez = {0.25, 1.0, 0.5, 1.0}; c.entry = EN_RIGHT;
    } else if (preset == L"bounce") {  // Quique suave: só quando o usuário escolhe
        c.duration = 420; c.bez = {0.34, 1.32, 0.64, 1.0}; c.entry = EN_DOWN;
    } else if (preset == L"off") {     // Sem animação
        c.duration = 0; c.bez = {0.0, 0.0, 1.0, 1.0}; c.entry = EN_NONE;
    } else {                           // Fluida (padrão): desacelera suave; a janela nova sobe um pouco ao entrar
        c.duration = 320; c.bez = {0.22, 1.0, 0.36, 1.0}; c.entry = EN_DOWN;
    }

    c.borderOn = ParseHexColor(GetStr(L"borders.color"), &c.borderColor) && CfgBool(L"general.bordersOn");
    {
        std::wstring st = GetStr(L"borders.style");
        c.borderStyle = st == L"pulse" ? 1 : st == L"rainbow" ? 2 : st == L"gradient" ? 3 : 0;
        c.borderSpeed = std::max(0.5, (double)CfgInt(L"borders.speed"));
        c.borderWidth = std::min(40, std::max(1, CfgInt(L"borders.width")));
        c.borderGlow = std::min(60, std::max(0, CfgInt(L"borders.glow")));
        c.borderRadius = std::min(80, std::max(0, CfgInt(L"borders.radius")));
        c.borderOffset = 0;
        ParseHexColor(GetStr(L"borders.color2"), &c.borderColor2);
    }
    {
        std::wstring rt = GetStr(L"mouse.radialTheme");
        c.radialTheme = rt == L"glass" ? 1 : rt == L"liquid" ? 2 : 0;
    }
    c.radialCustom = GetStr(L"mouse.radialColors") == L"custom";
    ParseHexColor(GetStr(L"mouse.ringColor"), &c.radialRing);
    ParseHexColor(GetStr(L"mouse.selColor"), &c.radialSel);
    c.radialThickness = 0;  // a do tema
    g_cfg = c;
}

// ---------------------------------------------------------------------------
// Curva cubic-bezier (igual ao CSS)
// ---------------------------------------------------------------------------

static double Ease(double t) {
    if (t <= 0.0) return 0.0;
    if (t >= 1.0) return 1.0;
    const Bezier& b = g_cfg.bez;
    auto X = [&](double s) { return 3 * b.x1 * s * (1 - s) * (1 - s) + 3 * b.x2 * s * s * (1 - s) + s * s * s; };
    auto Y = [&](double s) { return 3 * b.y1 * s * (1 - s) * (1 - s) + 3 * b.y2 * s * s * (1 - s) + s * s * s; };
    double lo = 0.0, hi = 1.0, s = t;
    for (int i = 0; i < 28; i++) {
        s = (lo + hi) / 2;
        if (X(s) < t) lo = s; else hi = s;
    }
    return Y(s);
}

// ---------------------------------------------------------------------------
// Estado (tocado apenas pela thread de trabalho)
// ---------------------------------------------------------------------------

struct Item {
    HWND h = nullptr;
    bool floating = false;
    bool fresh = true;  // acabou de entrar: anima vindo da direita
    bool zoomed = false;  // último estado de "maximizada" visto (para detectar quando volta ao normal)
    RECT applied{};  // último retângulo enviado ao app durante a animação (evita chamadas repetidas)
    LONG minW = 0, minH = 0;  // tamanho mínimo da janela (retângulo externo) que o app aceita
    bool minRead = false;
    int minTries = 0;  // consultas ao app já tentadas (a consulta é repetida se o app não respondeu a tempo)
    int learned = 0;
    UINT mDpi = 0;  // DPI em que minW/minH/lW/lH foram medidos (monitores com escala diferente mudam o mínimo em pixels)
    LONG lW = 0, lH = 0;  // mínimo aprendido na conferência (separado do informado pelo app, para poder ser descartado)
    double verifyAt = 0;  // quando conferir se a janela chegou ao tamanho final
    int verifyTries = 0;
    bool snap = false;  // entrou escondida por outro mod: vai direto ao slot final, sem animar
    bool anim = false;
    RECT cur{}, from{}, to{};  // from/to: retângulo inicial e FINAL da janela
    RECT mfrom{}, mto{};       // trajetória de movimento (pode ter tamanho fixo)
    double t0 = 0;
    HMONITOR mon = nullptr;
    int origCorner = 0;
    bool origRead = false;
    int cornerApplied = -1;
    RECT lastInset{};  // diferença entre o retângulo da janela e a área visível (última medida)
    double wx = 1, wy = 1;  // proporção de largura/altura escolhida pelo usuário ao redimensionar
    long seq = 0;  // posição na ordem da grade; g_items fica sempre ordenada por ele (ver SwapItems e OnAdd)
    // área de trabalho sem fim: a janela pertence a um trecho (do tamanho da tela) do monitor principal
    bool strip = false;
    int seg = 0;       // trecho (do tamanho da tela) da área de trabalho sem fim em que a janela fica
    RECT stripOuter{}; // lugar da janela no canvas (retângulo completo, com as bordas invisíveis)
    bool hasStripOuter = false;
    // faixa contínua (rolagem contínua): as janelas ficam numa fila infinita de colunas
    double pos = 0;    // ordem na fila (só a ordem importa)
    LONG colW = 0;     // largura da coluna escolhida pelo usuário (0 = a padrão)
    int col = -1;      // coluna da fila em que ela está (as do mesmo número ficam empilhadas)
    bool stacked = false;   // fica embaixo da janela anterior da fila, na mesma coluna (como no niri)
    bool maxCol = false;    // foi maximizada: coluna da largura da tela, que fica no fim da fila
    bool filled = false;    // widened once to fill a sliver at the screen's edge (never again: the widths don't drift)
    LONG extraW = 0;        // "na borda": a coluna antes das maximizadas cresce para cobrir o vão até elas
    LONG adaptW = 0;        // largura atual da última da fila (que acompanha a visão)
    int adaptOff = INT_MIN; // posição da visão em que adaptW foi calculada
    LONG lastClampLog = 0;  // última largura ajustada já registrada no log
    bool stackSet = false;  // já decidido (pelo layout ao entrar, ou pelo usuário depois)
    // depois de um deslize: de onde a janela parte (onde o canvas a pôs), sem perguntar ao Windows
    RECT settleFrom{};
    bool useSettleFrom = false;
};

static std::vector<Item> g_items;
struct Pend { HWND first; ULONGLONG second; int tries = 0; };
static std::vector<Pend> g_pending;  // janelas novas aguardando "assentar"
static bool g_monocle = false;
static HWND g_dragHwnd = nullptr;  // janela sendo arrastada pelo usuário

// Área de trabalho sem fim (ver namespace idesk): enquanto ela desliza, a grade não mexe em nada; cada trecho
// tem a sua grade (RetileStrip).
static std::atomic<bool> g_canvasActive{false};
static std::atomic<bool> g_gridOn{true};  // "Grade automática" ligada (Geral)
static std::atomic<int> g_cutPct{100};    // largura de cada trecho, em % da tela (Área sem fim)
static bool g_addFromOpen = false;
static HWND g_stripFocus = nullptr;
// Reorganização logo depois de um deslize: o canvas acabou de mover as janelas com pedidos assíncronos, e
// o Windows ainda pode informar a posição antiga. Partir dela fazia cada janela voltar e andar de novo, cada
// uma no seu ritmo, e o espaço entre elas mudava ("se batendo"). Então parte de onde o canvas as pôs.
static bool g_settleRetile = false;  // última janela da faixa em foco (as novas entram logo depois dela)
struct Item;
static double StripPosEnd(const Item* self);  // OnAdd chamado para uma janela que acabou de aparecer (thread de trabalho)
static std::atomic<bool> g_canvasBusy{false};
static std::atomic<long> g_canvasSettleSeq{0};
static bool g_canvasRetilePending = false;
// Girar a roda com o anel aberto troca de trecho: g_ringOpen = anel aberto; g_ringNav = o gesto atual já trocou
// de trecho (o anel fechou, mas o botão continua pressionado e a roda continua valendo).
static std::atomic<bool> g_ringOpen{false};
static std::atomic<bool> g_ringNav{false};
// A grade calcula o lugar de cada janela dos trechos em coordenadas do canvas (com deslocamento 0) e publica
// aqui; o canvas usa esses lugares ao deslizar. g_canvasOffset = deslocamento atual da visão.
static std::atomic<int> g_canvasOffset{0};
static std::mutex g_stripLock;
static std::unordered_map<HWND, RECT> g_stripCanvas;
static std::vector<std::pair<LONG, LONG>> g_stripEdges;  // esquerda/direita de cada trecho, no canvas
static std::vector<RECT> g_stripOtherMons;  // monitores que não são o principal (para estacionar janelas)
static std::vector<int> g_segLayout;        // layout de cada trecho (-1 = o layout geral)
static int g_segCount = 1;                  // trechos com janelas (mais o que está à vista)
static std::unordered_map<HWND, int> g_stripMinSeg;  // janelas da faixa minimizadas/escondidas (voltam ao principal)
static const UINT WM_APP_SEGMOVE = WM_APP + 41;    // wParam = trecho, lParam = janela
static const UINT WM_APP_SEGLAYOUT = WM_APP + 42;  // wParam = trecho
static const UINT WM_APP_ALTTAB = WM_APP + 43;     // lParam = janela escolhida no Alt+Tab
static const UINT WM_APP_ROWSTACK = WM_APP + 45;   // faixa contínua: lParam = janela, wParam = empilha embaixo desta
static const UINT WM_APP_ROWSTACKUP = WM_APP + 46; // ... em cima desta
static const UINT WM_APP_ROWMOVE = WM_APP + 44;    // faixa contínua: lParam = janela, wParam = vai antes desta (0 = fim)
static long g_seqNext = 0;
static ULONGLONG g_retileAt = 0;  // quando refazer o layout depois de um arrasto
static HWND g_stripReveal = nullptr;   // janela a mostrar depois do próximo cálculo da faixa
static const UINT WM_APP_ARR = WM_APP + 47;   // arrangement from the tray menu: wParam = slot, lParam = 1 to save
static const UINT WM_APP_FILL = WM_APP + 48;  // widen a row column to fill a sliver: wParam = window, lParam = px
static const UINT WM_APP_STRIP = WM_APP + 40;  // ações da faixa pedidas pelos atalhos do canvas
static bool StripActive() { return g_canvasActive && g_gridOn; }
static HMONITOR PrimaryMon() { return MonitorFromPoint(POINT{0, 0}, MONITOR_DEFAULTTOPRIMARY); }
// Presentation mode: the endless desktop's view stays where it is (no scrolling, no sliding to a focused or new
// window), so whoever watches a shared screen doesn't get a tour of the desktop. Toggled with a shortcut or from
// the tray menu; it is not saved and starts off.
static std::atomic<bool> g_viewLocked{false};
static void NotifyViewLock(bool on);  // tray notification (the panel's thread shows it)
static void ToggleViewLock() {
    // called from the canvas thread (hotkey) and the panel's thread (tray menu)
    bool on = g_viewLocked.load();
    while (!g_viewLocked.compare_exchange_weak(on, !on)) {
    }
    on = !on;
    Wh_Log(L"Presentation mode %s: the view %s", on ? L"on" : L"off", on ? L"stays where it is" : L"moves again");
    NotifyViewLock(on);
}

namespace idesk {
void RequestPages(int dir);
void RequestReveal(HWND h);
void RequestClamp();
void RequestShiftView(int dx);
void RequestDisplayChanged();
}

static bool CanvasInView(HWND h) {
    if (!g_canvasActive) return true;
    RECT r;
    if (!GetWindowRect(h, &r)) return true;
    POINT c{(r.left + r.right) / 2, (r.top + r.bottom) / 2};
    return MonitorFromPoint(c, MONITOR_DEFAULTTONULL) != nullptr;
}

// Relógio de alta precisão (GetTickCount64 tem passo de ~15 ms e causa "degraus" na animação).
static double NowMs() {
    static LARGE_INTEGER freq = [] { LARGE_INTEGER f; QueryPerformanceFrequency(&f); return f; }();
    LARGE_INTEGER c;
    QueryPerformanceCounter(&c);
    return (double)c.QuadPart * 1000.0 / (double)freq.QuadPart;
}
static HWND g_borderHwnd = nullptr;

static HANDLE g_thread = nullptr;
static DWORD g_threadId = 0;
static std::atomic<bool> g_stop{false};

static const UINT WM_APP_RELOAD = WM_APP + 1;
static const int HK_FLOAT = 1, HK_MONOCLE = 2, HK_LEFT = 3, HK_RIGHT = 4, HK_RETILE = 5, HK_LAYOUT = 6, HK_UP = 7, HK_DOWN = 8, HK_ESC = 9, HK_ESC_ALT = 10, HK_ESC_WIN = 11,
                 HK_STK_LEFT = 12, HK_STK_RIGHT = 13, HK_STK_UP = 14, HK_STK_DOWN = 15, HK_ESC_CTRLALT = 16,
                 HK_ARR_LOAD = 20, HK_ARR_SAVE = 30;  // + 1..3: bring back / save an arrangement

static int FindItem(HWND h) {
    for (size_t i = 0; i < g_items.size(); i++)
        if (g_items[i].h == h) return (int)i;
    return -1;
}

// ---------------------------------------------------------------------------
// Janelas gerenciáveis
// ---------------------------------------------------------------------------

static bool AppCloaked(HWND h) {
    DWORD c = 0;
    return SUCCEEDED(DwmGetWindowAttribute(h, DWMWA_CLOAKED, &c, sizeof(c))) && c == 1;  // DWM_CLOAKED_APP
}

// Janelas do próprio mod (o painel de configurações e os diálogos dele) nunca entram na grade nem no canvas.
// As janelas de teste (Backup e padrões > Abrir uma janela de teste) contam como janelas de um app qualquer.
static const wchar_t kTestClass[] = L"EndlessDesktop_TestWindow";
static bool IsOwnWindow(HWND h) {
    DWORD pid = 0;
    GetWindowThreadProcessId(h, &pid);
    if (pid != GetCurrentProcessId()) return false;
    wchar_t cls[40] = L"";
    GetClassNameW(h, cls, 40);
    return wcscmp(cls, kTestClass) != 0;
}

// Janela fora da grade (grade desligada, app ignorado ou janela que a grade não organiza) que ainda pode ser
// movida e redimensionada com Alt + mouse, como no AltSnap: uma janela normal, com moldura, visível e no
// lugar; nunca a área de trabalho, a barra de tarefas nem as janelas do próprio mod.
// (allowZoomed: a borda também vale para janelas maximizadas.)
static bool FreeMovable(HWND h, bool allowZoomed = false) {
    if (!h || !IsWindowVisible(h) || IsIconic(h) || (IsZoomed(h) && !allowZoomed) || IsOwnWindow(h) || IsHungAppWindow(h)) return false;
    if (h == GetShellWindow() || h == GetDesktopWindow()) return false;
    const LONG_PTR st = GetWindowLongPtrW(h, GWL_STYLE);
    if (st & WS_CHILD) return false;
    if ((st & WS_CAPTION) != WS_CAPTION && !(st & WS_THICKFRAME)) return false;  // menus, dicas, barras...
    BOOL cloaked = FALSE;
    DwmGetWindowAttribute(h, DWMWA_CLOAKED, &cloaked, sizeof(cloaked));
    if (cloaked) return false;
    wchar_t cls[64] = L"";
    GetClassNameW(h, cls, 64);
    static const wchar_t* const kShell[] = {L"Progman", L"WorkerW", L"Shell_TrayWnd", L"Shell_SecondaryTrayWnd"};
    for (auto c : kShell)
        if (!wcscmp(cls, c)) return false;
    return true;
}

static bool IsManageable(HWND h, bool allowAppCloak = false) {
    if (!g_gridOn) return false;  // grade desligada em Geral
    if (IsOwnWindow(h)) return false;
    if (!IsWindow(h) || !IsWindowVisible(h) || IsIconic(h)) return false;
    if (GetAncestor(h, GA_ROOT) != h) return false;
    const bool owned = GetWindow(h, GW_OWNER) != nullptr;
    if (owned && !g_cfg.ownedWindows) return false;  // a window that belongs to another one (optional)

    wchar_t cls[64] = L"";
    GetClassNameW(h, cls, 64);
    if (owned && !wcscmp(cls, L"#32770")) return false;  // dialogs (open/save, properties...) never
    if (owned && !IsWindowEnabled(GetWindow(h, GW_OWNER))) return false;  // a modal dialog of any kind: it disables its owner
    LONG_PTR ex = GetWindowLongPtrW(h, GWL_EXSTYLE);
    LONG_PTR st = GetWindowLongPtrW(h, GWL_STYLE);

    // diagnóstico: por que uma janela de navegador/app ficou fora da grade (uma vez por janela e motivo)
    auto why = [&](const wchar_t* motivo) {
        if (GetWindowTextLengthW(h) == 0) return;
        static HWND lastH = nullptr;
        static const wchar_t* lastM = nullptr;
        if (lastH == h && lastM == motivo) return;
        lastH = h; lastM = motivo;
        wchar_t t[80] = L"";
        GetWindowTextW(h, t, 80);
        Wh_Log(L"Ignored [%s] \"%s\": %s (style=%08lX, ex style=%08lX)", cls, t, motivo,
               (unsigned long)st, (unsigned long)ex);
    };

    if (ex & (WS_EX_TOOLWINDOW | WS_EX_NOACTIVATE | WS_EX_TOPMOST)) { why(L"tool/topmost/no-activate window"); return false; }
    // precisa poder ser redimensionada; a barra de título própria (WS_CAPTION) não é exigida,
    // porque navegadores e apps com moldura customizada não a têm
    if (!(st & WS_THICKFRAME)) { why(L"not resizable"); return false; }

    DWORD cloaked = 0;
    if (SUCCEEDED(DwmGetWindowAttribute(h, DWMWA_CLOAKED, &cloaked, sizeof(cloaked))) && cloaked &&
        !(allowAppCloak && cloaked == 1)) {
        why(L"hidden (cloaked)");
        return false;
    }

    if (GetWindowTextLengthW(h) == 0) return false;

    static const wchar_t* skip[] = {L"Shell_TrayWnd", L"Shell_SecondaryTrayWnd", L"Progman",
                                    L"WorkerW", L"Windows.UI.Core.CoreWindow",
                                    L"TopLevelWindowForOverflowXamlIsland"};
    for (auto sk : skip)
        if (!wcscmp(cls, sk)) return false;

    if (IsIgnored(h, cls)) { why(L"in the ignore list"); return false; }
    return true;
}

// Diferença entre o retângulo "real" da janela e a parte visível (bordas invisíveis do DWM).
static RECT FrameInset(HWND h) {
    RECT w{}, f{};
    GetWindowRect(h, &w);
    if (FAILED(DwmGetWindowAttribute(h, DWMWA_EXTENDED_FRAME_BOUNDS, &f, sizeof(f))))
        return RECT{0, 0, 0, 0};
    RECT in{f.left - w.left, f.top - w.top, w.right - f.right, w.bottom - f.bottom};
    // Some apps (Chrome, Claude...) drop their invisible borders while they are as wide as the screen and put
    // them back when they get narrower. Measured at the wrong moment, the window was placed 7 px off and then
    // corrected, so the last window of the row shook every time the view stopped. A window that has shown
    // borders keeps them (zero borders are only believed for windows that never had any).
    static std::mutex s_lock;
    static std::unordered_map<HWND, RECT> s_seen;
    std::lock_guard<std::mutex> lock(s_lock);
    const bool none = !in.left && !in.top && !in.right && !in.bottom;
    if (!none && in.left <= 48 && in.right <= 48 && in.bottom <= 48 && in.top <= 48 && !IsZoomed(h)) {
        if (s_seen.size() > 512) s_seen.clear();
        s_seen[h] = in;
    } else if (none && !IsZoomed(h)) {
        auto it = s_seen.find(h);
        if (it != s_seen.end() && IsWindow(h)) return it->second;
    }
    return in;
}

// ---------------------------------------------------------------------------
// Borda de foco
// ---------------------------------------------------------------------------

static COLORREF HsvToRgb(double h, double s, double v) {
    h = std::fmod(h, 360.0);
    if (h < 0) h += 360.0;
    double c = v * s, x = c * (1 - std::fabs(std::fmod(h / 60.0, 2.0) - 1)), m = v - c;
    double r = 0, g = 0, b = 0;
    if (h < 60) { r = c; g = x; }
    else if (h < 120) { r = x; g = c; }
    else if (h < 180) { g = c; b = x; }
    else if (h < 240) { g = x; b = c; }
    else if (h < 300) { r = x; b = c; }
    else { r = c; b = x; }
    return RGB((int)std::lround((r + m) * 255), (int)std::lround((g + m) * 255), (int)std::lround((b + m) * 255));
}

static COLORREF Lerp(COLORREF a, COLORREF b, double t) {
    auto ch = [&](int sh) { return (int)std::lround(((a >> sh) & 0xFF) * (1 - t) + ((b >> sh) & 0xFF) * t); };
    return RGB(ch(0), ch(8), ch(16));
}

// cor da borda no instante atual, conforme o efeito escolhido
static COLORREF BorderColorNow() {
    if (g_cfg.borderStyle == 0) return g_cfg.borderColor;
    double ph = std::fmod(NowMs() / (g_cfg.borderSpeed * 1000.0), 1.0);
    switch (g_cfg.borderStyle) {
        case 1: {  // pulsar: vai e volta entre a cor e uma versão escura dela
            double k = 0.5 - 0.5 * std::cos(ph * 6.283185307);
            return Lerp(Lerp(g_cfg.borderColor, RGB(0, 0, 0), 0.7), g_cfg.borderColor, k);
        }
        case 2: return HsvToRgb(ph * 360.0, 0.75, 1.0);
        default: {  // degradê: vai e volta entre as duas cores
            double k = 0.5 - 0.5 * std::cos(ph * 6.283185307);
            return Lerp(g_cfg.borderColor, g_cfg.borderColor2, k);
        }
    }
}


// ---- borda desenhada por cima (largura e brilho personalizados) ----
static HWND g_ov = nullptr;
static HDC g_ovDC = nullptr;
static HBITMAP g_ovBmp = nullptr;
static uint32_t* g_ovBits = nullptr;
static int g_ovW = 0, g_ovH = 0;
static RECT g_ovLast{};
static HWND g_ovLastTarget = nullptr;

// Espaço, margem e borda são configurados em pixels a 100% de escala e ajustados à escala de cada monitor.
// g_scale vale para o monitor cujo layout está sendo calculado agora (definido por quem chama ComputeSlots).
static double g_scale = 1.0;
static double MonScale(HMONITOR m) {
    UINT dx = 96, dy = 96;
    if (m && SUCCEEDED(GetDpiForMonitor(m, MDT_EFFECTIVE_DPI, &dx, &dy)) && dx) return dx / 96.0;
    return 1.0;
}
static int Px(int v) { return (int)std::lround(v * g_scale); }

static bool UseOverlay() { return g_cfg.borderOn && (g_cfg.borderWidth > 1 || g_cfg.borderGlow > 0); }

static void HideOverlay() {
    if (g_ov && IsWindowVisible(g_ov)) ShowWindow(g_ov, SW_HIDE);
    g_ovLastTarget = nullptr;
}

static void DestroyOverlay() {
    if (g_ov) { DestroyWindow(g_ov); g_ov = nullptr; }
    if (g_ovBmp) { DeleteObject(g_ovBmp); g_ovBmp = nullptr; }
    if (g_ovDC) { DeleteDC(g_ovDC); g_ovDC = nullptr; }
    g_ovBits = nullptr;
    g_ovW = g_ovH = 0;
}

static bool EnsureOverlay(int W, int H) {
    if (!g_ov) {
        static bool reg = false;
        if (!reg) {
            WNDCLASSW wc{};
            wc.lpfnWndProc = DefWindowProcW;
            wc.hInstance = THIS_INSTANCE;
            wc.lpszClassName = L"EndlessDesktop_Border";
            RegisterClassW(&wc);
            reg = true;
        }
        g_ov = CreateWindowExW(WS_EX_LAYERED | WS_EX_TRANSPARENT | WS_EX_TOOLWINDOW | WS_EX_NOACTIVATE,
                               L"EndlessDesktop_Border", L"", WS_POPUP, 0, 0, 1, 1, nullptr, nullptr,
                               THIS_INSTANCE, nullptr);
        if (!g_ov) return false;
    }
    if (!g_ovDC) g_ovDC = CreateCompatibleDC(nullptr);
    if (!g_ovBmp || W != g_ovW || H != g_ovH) {
        if (g_ovBmp) { DeleteObject(g_ovBmp); g_ovBmp = nullptr; }
        BITMAPINFO bi{};
        bi.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
        bi.bmiHeader.biWidth = W;
        bi.bmiHeader.biHeight = -H;  // de cima para baixo
        bi.bmiHeader.biPlanes = 1;
        bi.bmiHeader.biBitCount = 32;
        bi.bmiHeader.biCompression = BI_RGB;
        void* bits = nullptr;
        g_ovBmp = CreateDIBSection(g_ovDC, &bi, DIB_RGB_COLORS, &bits, nullptr, 0);
        if (!g_ovBmp || !bits) return false;
        g_ovBits = (uint32_t*)bits;  // começa zerado (transparente)
        g_ovW = W; g_ovH = H;
        SelectObject(g_ovDC, g_ovBmp);
    }
    return true;
}

struct CovPx { uint32_t idx; float a; float ang; };
struct CovKey {
    int W, H, fw, fh, w, glow, off, rad;
    bool operator==(const CovKey& o) const {
        return W == o.W && H == o.H && fw == o.fw && fh == o.fh && w == o.w && glow == o.glow && off == o.off && rad == o.rad;
    }
};
static std::vector<CovPx> g_cov;
static CovKey g_covKey{};
static bool g_covValid = false;

static void DrawOverlay(HWND t) {
    DWORD cl = 0;
    // Uma janela maximizada ocupa o monitor inteiro: a borda, que é desenhada por FORA da janela, cairia
    // toda no monitor vizinho. Ela não recebe a borda desenhada.
    if (!t || !IsWindow(t) || !IsWindowVisible(t) || IsIconic(t) || IsZoomed(t) ||
        (SUCCEEDED(DwmGetWindowAttribute(t, DWMWA_CLOAKED, &cl, sizeof(cl))) && cl)) {
        HideOverlay();
        return;
    }
    RECT fr{};
    if (FAILED(DwmGetWindowAttribute(t, DWMWA_EXTENDED_FRAME_BOUNDS, &fr, sizeof(fr)))) GetWindowRect(t, &fr);
    int fw = fr.right - fr.left, fh = fr.bottom - fr.top;
    if (fw < 20 || fh < 20) { HideOverlay(); return; }

    // largura, brilho, deslocamento e raio são configurados a 100% de escala: ajusta à escala do monitor da janela
    const double sc = MonScale(MonitorFromWindow(t, MONITOR_DEFAULTTONEAREST));
    auto sPx = [&](int v) { return (int)std::lround(v * sc); };
    const int w = std::max(1, sPx(g_cfg.borderWidth)), glow = sPx(g_cfg.borderGlow);
    const int off = sPx(g_cfg.borderOffset);
    const int m = w + glow + 2 + std::abs(off);
    const int W = fw + 2 * m, H = fh + 2 * m;

    bool animated = g_cfg.borderStyle != 0;
    bool same = EqualRect(&fr, &g_ovLast) && t == g_ovLastTarget;
    if (same && !animated && IsWindowVisible(g_ov)) return;  // nada mudou
    if (!EnsureOverlay(W, H)) return;
    g_ovLast = fr;
    g_ovLastTarget = t;

    const int rad = sPx(g_cfg.borderRadius);
    const double r = (double)rad;
    double ph = std::fmod(NowMs() / (g_cfg.borderSpeed * 1000.0), 1.0);
    double pulse = 1.0;
    if (g_cfg.borderStyle == 1) pulse = 0.35 + 0.65 * (0.5 - 0.5 * std::cos(ph * 6.283185307));
    const double cx = W / 2.0, cy = H / 2.0, hx = fw / 2.0, hy = fh / 2.0;
    const int sB = m + rad + 3;  // faixas que contêm a borda; o miolo da janela fica transparente

    // A cobertura (transparência) e o ângulo de cada pixel só dependem da geometria; mudam apenas quando o
    // tamanho da janela ou as medidas da borda mudam. Ficam guardados, e a cada quadro só as cores são refeitas.
    const CovKey key{W, H, fw, fh, w, glow, off, rad};
    if (!g_covValid || !(key == g_covKey)) {
        g_covKey = key;
        g_covValid = true;
        g_cov.clear();
        memset(g_ovBits, 0, (size_t)W * H * sizeof(uint32_t));
        auto px = [&](int x, int y) {
            double dx = std::fabs(x + 0.5 - cx) - (hx - r), dy = std::fabs(y + 0.5 - cy) - (hy - r);
            double ox = std::max(dx, 0.0), oy = std::max(dy, 0.0);
            double d = std::sqrt(ox * ox + oy * oy) + std::min(std::max(dx, dy), 0.0) - r - off;  // >0 = fora da linha de referência
            if (d <= -1.0) return;
            double cov1 = std::min(1.0, std::max(0.0, d + 0.5));
            double cov2 = std::min(1.0, std::max(0.0, w - d + 0.5));
            double a = cov1 * cov2;
            if (glow > 0 && d > w) {
                double g = 1.0 - (d - w) / glow;
                if (g > 0) a = std::max(a, 0.45 * g * g * cov1);
            }
            if (a <= 0.002) return;
            double ang = std::atan2(y + 0.5 - cy, x + 0.5 - cx) / 6.283185307 + 0.5;  // 0..1 em volta da janela
            g_cov.push_back({(uint32_t)((size_t)y * W + x), (float)a, (float)ang});
        };
        for (int y = 0; y < H; y++) {
            if (y < sB || y >= H - sB) {
                for (int x = 0; x < W; x++) px(x, y);
            } else {
                for (int x = 0; x < m + 3; x++) px(x, y);
                for (int x = W - m - 3; x < W; x++) px(x, y);
            }
        }
    }
    // Colors around the window: a small table per frame (512 steps around the border) instead of a sine or an
    // HSV conversion for every pixel, which kept a slow CPU busy with an animated border.
    constexpr int kSteps = 512;
    static COLORREF lut[kSteps];
    const bool varies = g_cfg.borderStyle == 2 || g_cfg.borderStyle == 3;
    for (int k = 0; k < (varies ? kSteps : 1); k++) {
        const double a = (double)k / kSteps + ph;
        if (g_cfg.borderStyle == 2) lut[k] = HsvToRgb(a * 360.0, 0.8, 1.0);
        else if (g_cfg.borderStyle == 3) lut[k] = Lerp(g_cfg.borderColor, g_cfg.borderColor2, 0.5 - 0.5 * std::cos(a * 6.283185307 * 2.0));
        else lut[k] = g_cfg.borderColor;
    }
    for (const CovPx& c : g_cov) {
        const COLORREF col = varies ? lut[(int)(c.ang * kSteps) & (kSteps - 1)] : lut[0];
        const uint32_t A = (uint32_t)(c.a * pulse * 255.0 + 0.5);
        const uint32_t R = (GetRValue(col) * A + 127) / 255, G = (GetGValue(col) * A + 127) / 255, B = (GetBValue(col) * A + 127) / 255;
        g_ovBits[c.idx] = (A << 24) | (R << 16) | (G << 8) | B;
    }

    POINT dst{fr.left - m, fr.top - m}, src{0, 0};
    SIZE sz{W, H};
    // A borda e o brilho ficam por fora da janela; junto da borda da tela eles passariam para o monitor
    // vizinho. Recorta o desenho no monitor da janela (menos durante um arrasto, quando a janela pode
    // estar de propósito entre dois monitores).
    MONITORINFO omi{sizeof(omi)};
    if (t != g_dragHwnd && GetMonitorInfoW(MonitorFromWindow(t, MONITOR_DEFAULTTONEAREST), &omi)) {
        RECT full{dst.x, dst.y, dst.x + W, dst.y + H}, clip{};
        if (!IntersectRect(&clip, &full, &omi.rcMonitor)) {
            HideOverlay();
            return;
        }
        src.x = clip.left - full.left;
        src.y = clip.top - full.top;
        dst.x = clip.left;
        dst.y = clip.top;
        sz.cx = clip.right - clip.left;
        sz.cy = clip.bottom - clip.top;
    }
    BLENDFUNCTION bf{AC_SRC_OVER, 0, 255, AC_SRC_ALPHA};
    UpdateLayeredWindow(g_ov, nullptr, &dst, &sz, g_ovDC, &src, 0, &bf, ULW_ALPHA);
    // fica logo acima da janela ativa (e não por cima de tudo)
    HWND prev = GetWindow(t, GW_HWNDPREV);
    if (prev != g_ov)
        SetWindowPos(g_ov, prev ? prev : HWND_TOP, 0, 0, 0, 0, SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE | SWP_SHOWWINDOW);
    else if (!IsWindowVisible(g_ov))
        ShowWindow(g_ov, SW_SHOWNOACTIVATE);
}

static void SetBorder(HWND h, bool on) {
    if (!h || !IsWindow(h)) return;
    if (UseOverlay()) {
        if (!on) {
            COLORREF d = 0xFFFFFFFF;
            DwmSetWindowAttribute(h, DWMWA_BORDER_COLOR, &d, sizeof(d));
        }
        return;  // a borda desenhada por cima é atualizada em TickBorder
    }
    COLORREF c = on ? BorderColorNow() : 0xFFFFFFFF;  // 0xFFFFFFFF = DWMWA_COLOR_DEFAULT
    DwmSetWindowAttribute(h, DWMWA_BORDER_COLOR, &c, sizeof(c));
}

// Only the animated styles (pulse, rainbow, gradient) need a periodic tick. A static border, drawn by
// the mod or by DWM, is updated from events (focus change, EVENT_OBJECT_LOCATIONCHANGE).
static bool BorderAnimated() {
    if (!g_cfg.borderOn || !g_borderHwnd || !IsWindow(g_borderHwnd)) return false;
    return g_cfg.borderStyle != 0;
}

static void TickBorder() {
    if (g_cfg.borderStyle == 0) return;
    static double last = 0;
    double n = NowMs();
    if (n - last < 32) return;  // ~30 updates a second are plenty for a color that drifts (and halve the CPU use)
    last = n;
    if (UseOverlay()) {
        if (g_borderHwnd && IsWindow(g_borderHwnd)) DrawOverlay(g_borderHwnd);
        else HideOverlay();
        return;
    }
    if (g_ov) HideOverlay();
    if (BorderAnimated()) SetBorder(g_borderHwnd, true);
}

static void UpdateBorder(HWND focus) {
    // the old window loses its color also when the border was turned off or became the drawn (overlay) style
    if (g_borderHwnd && (g_borderHwnd != focus || !g_cfg.borderOn || UseOverlay())) SetBorder(g_borderHwnd, false);
    g_borderHwnd = nullptr;
    if (g_ov) HideOverlay();
    // como o Tacky Borders: qualquer janela comum em foco, esteja ela na grade ou não
    if (g_cfg.borderOn && focus && (FindItem(focus) >= 0 || FreeMovable(focus, true))) {
        SetBorder(focus, true);
        g_borderHwnd = focus;
        if (UseOverlay()) DrawOverlay(focus);  // static overlay: no tick, so draw it here
    }
}

// ---------------------------------------------------------------------------
// Layout adaptativo
// ---------------------------------------------------------------------------

// Divide "total" em partes iguais, mas nenhuma parte fica abaixo do mínimo pedido (req).
// Se os mínimos não couberem, as partes que pedem mais ficam com o mínimo e as outras dividem o resto.
static std::vector<double> Distribute(double total, const std::vector<double>& req, const std::vector<double>* wt = nullptr) {
    size_t n = req.size();
    std::vector<double> reqF(req);
    for (auto& v : reqF) v = std::max(v, 120.0);  // nenhuma janela some (largura/altura 0) quando os mínimos dos outros estouram o espaço
    const std::vector<double>& req_ = reqF;
    auto W = [&](size_t i) { return (wt && i < wt->size() && (*wt)[i] > 0) ? (*wt)[i] : 1.0; };
    std::vector<double> h(n, 0.0);
    {
        double sw = 0;
        for (size_t i = 0; i < n; i++) sw += W(i);
        for (size_t i = 0; i < n; i++) h[i] = sw > 0 ? total * W(i) / sw : 0.0;
    }
    std::vector<bool> fixed(n, false);
    for (size_t iter = 0; iter <= n; iter++) {
        double fixedSum = 0;
        size_t freeCnt = 0;
        for (size_t i = 0; i < n; i++) {
            if (fixed[i]) fixedSum += h[i];
            else freeCnt++;
        }
        if (!freeCnt) break;
        double freeW = 0;
        for (size_t i = 0; i < n; i++)
            if (!fixed[i]) freeW += W(i);
        bool changed = false;
        for (size_t i = 0; i < n; i++) {
            if (fixed[i]) continue;
            double share = (total - fixedSum) * W(i) / freeW;
            if (req_[i] > share) { h[i] = req_[i]; fixed[i] = true; changed = true; }
            else h[i] = share;
        }
        if (!changed) break;
    }
    return h;
}

// mins[i] = tamanho mínimo (da área visível) que a i-ésima janela aceita; 0 = sem mínimo.
// Empurra o espaço para dentro da área, mas nunca para fora do lado esquerdo/de cima dela (não invade o
// monitor vizinho); se for maior que a área, o excesso sai pela borda direita/de baixo. Soma o excesso em "over".
static void ClampIntoArea(RECT& r, const RECT& a, double* over) {
    if (r.bottom > a.bottom) {
        LONG d = r.bottom - a.bottom;
        LONG m = std::max<LONG>(0, std::min(d, r.top - a.top));
        r.top -= m;
        r.bottom -= m;
        if (over) *over += d;
    }
    if (r.right > a.right) {
        LONG d = r.right - a.right;
        LONG m = std::max<LONG>(0, std::min(d, r.left - a.left));
        r.left -= m;
        r.right -= m;
        if (over) *over += d;
    }
}

static std::vector<RECT> ComputeSlotsEx(int n, RECT a, const std::vector<SIZE>& mins, int layout, bool pad, double* overflow = nullptr,
                                         const std::vector<std::pair<double, double>>* wts = nullptr) {
    std::vector<RECT> out;
    if (overflow) *overflow = 0;
    if (n <= 0) return out;
    if (layout == 7) layout = 1;  // três colunas: num trecho, são colunas lado a lado (a diferença é na rolagem contínua)
    if (pad) {
        const int pd = Px(g_cfg.padding);
        a.left += pd; a.top += pd;
        a.right -= pd; a.bottom -= pd;
    }

    int gap = Px(g_cfg.gap);
    double availW = a.right - a.left, availH = a.bottom - a.top;
    auto WT = [&](int i) { return (wts && i < (int)wts->size()) ? (*wts)[i] : std::pair<double, double>(1.0, 1.0); };

    // Principal + resto: o resto usa o mesmo cálculo de grade (respeitando mínimos), então
    // se não couber empilhado ele se divide em mais colunas/linhas em vez de sobrepor.
    if ((layout == 4 || layout == 5) && n >= 2) {
        bool left = (layout == 4);
        double total = left ? availW : availH;
        double mainReq = mins.empty() ? 0.0 : (left ? mins[0].cx : mins[0].cy);
        std::vector<SIZE> restMins(mins.size() > 1 ? mins.begin() + 1 : mins.end(), mins.end());
        std::vector<RECT> best;
        double bestMain = 0, bestOver = 1e18;
        std::vector<double> fracs = {0.6, 0.5, 0.42, 0.34, 0.28};
        if (g_mainFrac > 0.05 && g_mainFrac < 0.95) fracs.insert(fracs.begin(), g_mainFrac);
        std::vector<std::pair<double, double>> restW;
        if (wts && wts->size() > 1) restW.assign(wts->begin() + 1, wts->end());
        for (double frac : fracs) {
            double mainSz = std::max(mainReq, std::round((total - gap) * frac));
            mainSz = std::min(mainSz, total - gap - 1);
            RECT ra = left ? RECT{(LONG)std::lround(a.left + mainSz + gap), a.top, a.right, a.bottom}
                           : RECT{a.left, (LONG)std::lround(a.top + mainSz + gap), a.right, a.bottom};
            double over = 0;
            auto rest = ComputeSlotsEx(n - 1, ra, restMins, left ? 2 : 1, false, &over, restW.empty() ? nullptr : &restW);
            if (over < bestOver) { bestOver = over; best = rest; bestMain = mainSz; }
            if (over <= 0) break;
        }
        if (bestOver > 0) {
            // principal + resto não cabem juntos (ex.: Outlook 648 + Spotify 715 de altura mínima numa tela de 1250):
            // em vez de sobrepor janelas, usa o layout automático em colunas, que respeita os mínimos
            return ComputeSlotsEx(n, a, mins, 0, false, overflow, wts);
        }
        RECT m = left ? RECT{a.left, a.top, (LONG)std::lround(a.left + bestMain), a.bottom}
                      : RECT{a.left, a.top, a.right, (LONG)std::lround(a.top + bestMain)};
        out.push_back(m);
        for (auto& r : best) out.push_back(r);
        return out;
    }

    // Colunas com pilhas independentes: cada coluna divide a própria altura entre as janelas dela
    // (muito mais fácil de caber do que linhas compartilhadas, porque os mínimos de altura só
    // precisam caber dentro da coluna).
    if (layout != 2) {
        auto groupsOf = [&](int c) {
            std::vector<std::vector<int>> g(c);
            int base = n / c, extra = n % c, k = 0;
            for (int col = 0; col < c; col++) {
                int cnt = base + (col < extra ? 1 : 0);
                for (int j = 0; j < cnt; j++) g[col].push_back(k++);
            }
            return g;
        };
        auto overOf = [&](int c) {
            auto g = groupsOf(c);
            double needW = gap * (c - 1), over = 0;
            for (auto& col : g) {
                double needH = gap * ((double)col.size() - 1), cw = 0;
                for (int i : col)
                    if (i < (int)mins.size()) { needH += mins[i].cy; cw = std::max(cw, (double)mins[i].cx); }
                needW += cw;
                over += std::max(0.0, needH - availH);
            }
            return over + std::max(0.0, needW - availW);
        };
        int dc = (layout == 1) ? n : (layout == 3 ? (int)std::ceil(std::sqrt((double)n))
                                                  : (n <= 3 ? n : (n <= 6 ? (n + 1) / 2 : (int)std::ceil(std::sqrt((double)n)))));
        dc = std::max(1, std::min(n, dc));
        int cols = dc;
        double bestScore = 1e18;
        for (int c = 1; c <= n; c++) {
            double over = overOf(c);
            double score = over * 1000.0 + std::abs(c - dc);
            if (c == dc && over <= 0) { cols = c; break; }
            if (score < bestScore) { bestScore = score; cols = c; }
        }
        auto g = groupsOf(cols);
        std::vector<double> reqW(cols, 0.0), wC(cols, 0.0);
        for (int col = 0; col < cols; col++) {
            for (int i : g[col]) {
                if (i < (int)mins.size()) reqW[col] = std::max(reqW[col], (double)mins[i].cx);
                wC[col] += WT(i).first;
            }
            wC[col] /= std::max<size_t>(1, g[col].size());
        }
        std::vector<double> colW = Distribute(availW - gap * (cols - 1), reqW, &wC);
        out.assign(n, RECT{0, 0, 0, 0});
        double x = a.left;
        for (int col = 0; col < cols; col++) {
            std::vector<double> reqH(g[col].size(), 0.0), wR(g[col].size(), 1.0);
            for (size_t k = 0; k < g[col].size(); k++) {
                int i = g[col][k];
                if (i < (int)mins.size()) reqH[k] = mins[i].cy;
                wR[k] = WT(i).second;
            }
            std::vector<double> hh = Distribute(availH - gap * ((double)g[col].size() - 1), reqH, &wR);
            double y = a.top;
            for (size_t k = 0; k < g[col].size(); k++) {
                RECT r;
                r.left = (LONG)std::lround(x); r.right = (LONG)std::lround(x + colW[col]);
                r.top = (LONG)std::lround(y); r.bottom = (LONG)std::lround(y + hh[k]);
                out[g[col][k]] = r;
                y += hh[k] + gap;
            }
            x += colW[col] + gap;
        }
        for (auto& r : out) {
            ClampIntoArea(r, a, overflow);
        }
        return out;
    }

    int defCols;
    if (layout == 1) defCols = n;
    else if (layout == 2) defCols = 1;
    else if (layout == 3) defCols = (int)std::ceil(std::sqrt((double)n));
    else if (n <= 3) defCols = n;
    else if (n <= 6) defCols = (n + 1) / 2;
    else defCols = (int)std::ceil(std::sqrt((double)n));

    // Escolhe o formato (colunas x linhas): o padrão, se couber respeitando os tamanhos mínimos;
    // senão o formato que cabe mais parecido com o padrão; senão o que sobra menos.
    int cols = defCols;
    {
        double bestScore = 1e18;
        for (int c = 1; c <= n; c++) {
            int rws = (n + c - 1) / c;
            double needH = gap * (rws - 1), needW = 0;
            for (int r = 0; r < rws; r++) {
                double rh = 0, rw = gap * (std::min(c, n - r * c) - 1);
                for (int k = 0; k < c && r * c + k < n; k++) {
                    int i = r * c + k;
                    if (i < (int)mins.size()) { rh = std::max(rh, (double)mins[i].cy); rw += mins[i].cx; }
                }
                needH += rh;
                needW = std::max(needW, rw);
            }
            double over = std::max(0.0, needH - availH) + std::max(0.0, needW - availW);
            double score = over * 1000.0 + std::abs(c - defCols);  // sobra pesa mais que parecer com o padrão
            if (c == defCols && over <= 0) { cols = c; bestScore = -1; break; }
            if (score < bestScore) { bestScore = score; cols = c; }
        }
    }
    int rows = (n + cols - 1) / cols;
    // alturas das linhas respeitando o mínimo de cada janela da linha
    std::vector<double> reqH(rows, 0.0), wRow(rows, 0.0);
    std::vector<int> cRow(rows, 0);
    for (int i = 0; i < n; i++) {
        int r = i / cols;
        if (i < (int)mins.size()) reqH[r] = std::max(reqH[r], (double)mins[i].cy);
        wRow[r] += WT(i).second;
        cRow[r]++;
    }
    for (int r = 0; r < rows; r++) wRow[r] = cRow[r] ? wRow[r] / cRow[r] : 1.0;
    std::vector<double> rowH = Distribute((double)((a.bottom - a.top) - gap * (rows - 1)), reqH, &wRow);

    int placed = 0;
    double y = a.top;
    for (int r = 0; r < rows; r++) {
        int count = std::min(cols, n - placed);
        std::vector<double> reqW(count, 0.0), wCol(count, 1.0);
        for (int c = 0; c < count; c++) {
            if (placed + c < (int)mins.size()) reqW[c] = (double)mins[placed + c].cx;
            wCol[c] = WT(placed + c).first;
        }
        std::vector<double> colW = Distribute((double)((a.right - a.left) - gap * (count - 1)), reqW, &wCol);
        double x = a.left;
        for (int c = 0; c < count; c++) {
            RECT s;
            s.left = (LONG)std::lround(x);
            s.right = (LONG)std::lround(x + colW[c]);
            s.top = (LONG)std::lround(y);
            s.bottom = (LONG)std::lround(y + rowH[r]);
            out.push_back(s);
            x += colW[c] + gap;
        }
        y += rowH[r] + gap;
        placed += count;
    }
    // se os mínimos não couberem, a janela sobrepõe a de cima em vez de ficar fora da área útil
    double localOver = 0;
    for (auto& r : out) {
        ClampIntoArea(r, a, &localOver);
    }
    // "Linhas" compartilha a altura entre janelas da mesma linha e por isso estoura com facilidade
    // (ex.: Outlook 648 + Spotify 715 de altura mínima numa tela de 1250). No layout de nível superior,
    // se não couber, usa o automático em colunas com pilhas, que respeita os mínimos, em vez de sobrepor.
    if (layout == 2 && pad && localOver > 0) return ComputeSlotsEx(n, a, mins, 0, false, overflow, wts);
    if (overflow) *overflow += localOver;
    return out;
}

static std::vector<RECT> ComputeSlots(int n, RECT a, const std::vector<SIZE>& mins,
                                      const std::vector<std::pair<double, double>>* wts = nullptr) {
    return ComputeSlotsEx(n, a, mins, g_layoutRt >= 0 ? g_layoutRt : g_cfg.layout, true, nullptr, wts);
}

// Pergunta ao app o menor tamanho de janela que ele aceita (WM_GETMINMAXINFO).
static void QueryMin(Item& it) {
    if (it.minRead || it.minTries >= 4) return;  // app ocupado: tenta de novo na próxima vez, até 4 vezes
    it.minTries++;
    MINMAXINFO mmi{};
    mmi.ptMinTrackSize.x = GetSystemMetrics(SM_CXMINTRACK);
    mmi.ptMinTrackSize.y = GetSystemMetrics(SM_CYMINTRACK);
    DWORD_PTR res = 0;
    if (SendMessageTimeoutW(it.h, WM_GETMINMAXINFO, 0, (LPARAM)&mmi, SMTO_ABORTIFHUNG | SMTO_BLOCK, 20, &res)) {
        it.minRead = true;
        it.minW = std::max<LONG>(it.minW, mmi.ptMinTrackSize.x);
        it.minH = std::max<LONG>(it.minH, mmi.ptMinTrackSize.y);
        {
            wchar_t cls[64] = L"";
            GetClassNameW(it.h, cls, 64);
            Wh_Log(L"Minimum size [%s]: %ldx%ld", cls, (long)it.minW, (long)it.minH);
        }
    }
}

// Os mínimos são medidos em pixels de um monitor; se a janela está em outro com escala diferente
// (ex.: 100% -> 125%), o mínimo em pixels muda na mesma proporção. Converte antes de usar.
static void ScaleMinsToDpi(Item& it) {
    UINT cur = GetDpiForWindow(it.h);
    if (!cur) return;
    if (it.mDpi && it.mDpi != cur) {
        auto sc = [&](LONG v) { return (LONG)std::lround((double)v * cur / it.mDpi); };
        it.minW = sc(it.minW); it.minH = sc(it.minH); it.lW = sc(it.lW); it.lH = sc(it.lH);
        Wh_Log(L"Monitor scale changed (%u -> %u DPI): minimums converted to %ldx%ld", it.mDpi, cur, (long)std::max(it.minW, it.lW), (long)std::max(it.minH, it.lH));
    }
    it.mDpi = cur;
}

// converte o mínimo da janela (retângulo externo) no mínimo da área visível (slot)
static SIZE SlotMin(Item& it) {
    QueryMin(it);
    ScaleMinsToDpi(it);
    RECT in = FrameInset(it.h);
    SIZE z;
    z.cx = std::max<LONG>(0, std::max(it.minW, it.lW) - (in.left + in.right));
    z.cy = std::max<LONG>(0, std::max(it.minH, it.lH) - (in.top + in.bottom));
    return z;
}

// Preferência de cantos do Win11 (DWMWA_WINDOW_CORNER_PREFERENCE = 33). Só vale para janelas organizadas.
static void ApplyCorner(Item& it) {
    if (!it.origRead) {
        DWORD v = 0;
        if (FAILED(DwmGetWindowAttribute(it.h, 33, &v, sizeof(v)))) v = 0;
        it.origCorner = (int)v;
        it.origRead = true;
    }
    if (g_cfg.corner < 0 && it.cornerApplied < 0) return;  // nunca mexemos nesta janela
    int want = (it.floating || g_cfg.corner < 0) ? it.origCorner : g_cfg.corner;
    if (want == it.cornerApplied) return;
    DWORD v = (DWORD)want;
    DwmSetWindowAttribute(it.h, 33, &v, sizeof(v));
    it.cornerApplied = want;
}

static void SetTarget(Item& it, RECT slot) {
    RECT in = FrameInset(it.h);
    it.lastInset = in;
    RECT to{slot.left - in.left, slot.top - in.top, slot.right + in.right, slot.bottom + in.bottom};

    if (it.snap) {
        // janela escondida por outro mod (animação de abrir): vai direto ao slot final
        it.snap = false;
        it.fresh = false;
        it.anim = false;
        it.from = it.cur = it.to = to;
        SetWindowPos(it.h, nullptr, to.left, to.top, to.right - to.left, to.bottom - to.top,
                     SWP_NOZORDER | SWP_NOACTIVATE | SWP_NOOWNERZORDER | SWP_ASYNCWINDOWPOS);
        return;
    }
    if (!it.fresh && !it.anim && EqualRect(&to, &it.to)) return;

    RECT from;
    if (it.fresh) {
        from = to;
        LONG w = to.right - to.left, h = to.bottom - to.top;
        switch (g_cfg.entry) {
            case EN_RIGHT: OffsetRect(&from, w / 10, 0); break;
            case EN_UP: OffsetRect(&from, 0, -h / 14); break;
            case EN_DOWN: OffsetRect(&from, 0, h / 14); break;
            default: break;
        }
        it.fresh = false;
    } else if (it.anim) {
        from = it.cur;
    } else if (it.useSettleFrom) {
        from = it.settleFrom;  // (ver g_settleRetile)
    } else {
        GetWindowRect(it.h, &from);
    }
    it.useSettleFrom = false;

    it.from = from;
    it.cur = from;
    it.to = to;

    LONG fw = from.right - from.left, fh = from.bottom - from.top;
    LONG tw = to.right - to.left, th = to.bottom - to.top;
    // tamanho fixo durante o movimento (como ao arrastar): usa o menor entre o inicial e o final,
    // então a janela que diminui encolhe já no começo e a que cresce só cresce no fim (sem sobrepor)
    LONG mw = std::min(fw, tw), mh = std::min(fh, th);
    if (mw != fw || mh != fh) {
        SetWindowPos(it.h, nullptr, from.left, from.top, mw, mh,
                     SWP_NOZORDER | SWP_NOACTIVATE | SWP_NOOWNERZORDER | SWP_ASYNCWINDOWPOS);
    }
    it.mfrom = RECT{from.left, from.top, from.left + mw, from.top + mh};
    it.mto = RECT{to.left, to.top, to.left + mw, to.top + mh};
    it.t0 = NowMs();
    it.anim = true;
    it.applied = RECT{0, 0, 0, 0};
}

// Área útil do monitor: a área de trabalho do Windows (que já desconta a barra de tarefas quando ela
// reserva espaço) e, embaixo, o "Espaço embaixo" configurado (vale o maior entre os dois, não soma).
static RECT UsableArea(HMONITOR, const MONITORINFO& mi) {
    RECT w = mi.rcWork;
    w.bottom = std::min(w.bottom, mi.rcMonitor.bottom - g_cfg.mBottom);
    return w;
}

// Janelas minimizadas: o mod do genie anima a janela voltando para o retângulo em que ela está no
// instante em que o app pede para restaurar, e esse retângulo não muda durante a animação. Como o mod
// só descobre a janela depois (e a coloca num slot novo, no fim da lista), a animação terminava no
// lugar antigo e a janela pulava. Por isso, enquanto a janela está minimizada, gravamos no Windows a
// posição "normal" dela como o slot que ela vai ocupar ao voltar: o genie já anima até o lugar certo.
struct MinEntry { HWND h; HMONITOR mon; LONG minW, minH; RECT inset; RECT last; RECT orig{}; bool haveOrig = false; };
static std::vector<MinEntry> g_minimized;
static bool StripMinTarget(const MinEntry& e, RECT* to);

static void UpdateMinimizedPlacements() {
    if (g_minimized.empty()) return;
    RECT pw{};
    SystemParametersInfoW(SPI_GETWORKAREA, 0, &pw, 0);  // coordenadas de "workspace" partem da área de trabalho primária
    for (size_t i = 0; i < g_minimized.size();) {
        MinEntry& e = g_minimized[i];
        if (!IsWindow(e.h)) { g_minimized.erase(g_minimized.begin() + i); continue; }
        UINT cl = 0;
        DwmGetWindowAttribute(e.h, DWMWA_CLOAKED, &cl, sizeof(cl));
        // já voltou ao normal (visível, sem cloak): não é mais minimizada
        if (!IsIconic(e.h) && IsWindowVisible(e.h) && !cl) { g_minimized.erase(g_minimized.begin() + i); continue; }
        i++;
        // só mexe na posição de janelas de fato minimizadas (SetWindowPlacement em outra janela a mostraria)
        if (!IsIconic(e.h)) continue;
        // área sem fim: a janela volta no trecho que estiver na tela, no slot que ela vai ocupar lá
        if (StripActive() && (e.mon == PrimaryMon() || g_stripMinSeg.count(e.h))) {
            RECT to{};
            if (!StripMinTarget(e, &to)) continue;
            WINDOWPLACEMENT wp{sizeof(wp)};
            if (!GetWindowPlacement(e.h, &wp)) continue;
            RECT want{to.left - pw.left, to.top - pw.top, to.right - pw.left, to.bottom - pw.top};
            if (EqualRect(&want, &wp.rcNormalPosition)) continue;
            if (!e.haveOrig) { e.orig = wp.rcNormalPosition; e.haveOrig = true; }
            wp.rcNormalPosition = want;
            wp.flags |= WPF_ASYNCWINDOWPLACEMENT;
            wp.showCmd = SW_SHOWMINNOACTIVE;
            SetWindowPlacement(e.h, &wp);
            e.last = to;
            continue;
        }
        MONITORINFO mi{sizeof(mi)};
        if (!GetMonitorInfoW(e.mon, &mi)) continue;
        if (g_monocle) continue;
        std::vector<SIZE> mins;
        for (auto& it : g_items)
            if (!it.floating && !IsZoomed(it.h) && !IsIconic(it.h) && it.mon == e.mon && CanvasInView(it.h)) mins.push_back(SlotMin(it));
        size_t n = mins.size();
        RECT inset = e.inset;
        SIZE z;
        z.cx = std::max<LONG>(0, e.minW - (inset.left + inset.right));
        z.cy = std::max<LONG>(0, e.minH - (inset.top + inset.bottom));
        mins.push_back(z);
        g_scale = MonScale(e.mon);
        auto slots = ComputeSlots((int)n + 1, UsableArea(e.mon, mi), mins, nullptr);
        if (slots.size() <= n) continue;
        RECT sl = slots[n];
        RECT to{sl.left - inset.left, sl.top - inset.top, sl.right + inset.right, sl.bottom + inset.bottom};
        if (EqualRect(&to, &e.last)) continue;
        WINDOWPLACEMENT wp{sizeof(wp)};
        if (!GetWindowPlacement(e.h, &wp)) continue;
        if (!e.haveOrig) { e.orig = wp.rcNormalPosition; e.haveOrig = true; }  // para devolver ao descarregar o mod
        wp.rcNormalPosition = RECT{to.left - pw.left, to.top - pw.top, to.right - pw.left, to.bottom - pw.top};
        wp.flags |= WPF_ASYNCWINDOWPLACEMENT;
        wp.showCmd = SW_SHOWMINNOACTIVE;  // continua minimizada (o genie ignora janelas já minimizadas)
        SetWindowPlacement(e.h, &wp);
        e.last = to;
        {
            wchar_t cls[64] = L"";
            GetClassNameW(e.h, cls, 64);
            Wh_Log(L"Minimized [%s]: restores to %ldx%ld at (%ld,%ld)", cls, to.right - to.left, to.bottom - to.top, to.left, to.top);
        }
    }
}

static void ResetWeights();

static BOOL CALLBACK StripMonProc(HMONITOR, HDC, LPRECT r, LPARAM lp) {
    ((std::vector<RECT>*)lp)->push_back(*r);
    return TRUE;
}

// Onde uma janela da faixa deve estar na tela com o deslocamento 'off' do canvas: o lugar dela no canvas
// deslocado, ou estacionada fora de todos os monitores se invadiria um monitor que não é o principal.
static RECT StripScreenRect(const RECT& outer, int off) {
    RECT so = outer;
    OffsetRect(&so, -off, 0);
    RECT t;
    for (const auto& m : g_stripOtherMons) {
        if (IntersectRect(&t, &so, &m)) {
            LONG dx = (GetSystemMetrics(SM_XVIRTUALSCREEN) - (so.right - so.left) - 64) - so.left;
            OffsetRect(&so, dx, 0);
            break;
        }
    }
    return so;
}

// O lugar na tela de uma janela da faixa: como StripScreenRect, mas a maximizada no modo "onde parar" nunca é
// escondida (ela aparece mesmo cortada). Todo lugar que compara posições usa esta, senão a conferência achava a
// janela "fora do lugar" e a grade a movia de novo sem parar.
static RECT StripScreenRectFor(const Item& it, const RECT& outer, int off) {
    if (it.maxCol && g_stripCont && !g_stripEdgeStop) {
        RECT so = outer;
        OffsetRect(&so, -off, 0);
        return so;
    }
    return StripScreenRect(outer, off);
}

// Monitor de uma janela que entra na grade. Com a área sem fim ligada, janelas de trechos fora da visão ficam
// estacionadas fora de todos os monitores; o "monitor mais próximo" delas costuma ser um monitor secundário,
// e por isso elas acabavam indo parar na grade dele. Só conta como de outro monitor a janela que está de fato
// em cima dele; o resto (estacionada, fora da tela, minimizada da faixa) pertence ao principal.
static HMONITOR EntryMon(HWND h) {
    if (!StripActive()) return MonitorFromWindow(h, MONITOR_DEFAULTTONEAREST);
    if (g_stripMinSeg.count(h)) return PrimaryMon();
    {
        std::lock_guard<std::mutex> lock(g_stripLock);
        if (g_stripCanvas.count(h)) return PrimaryMon();
    }
    if (IsIconic(h)) return PrimaryMon();
    RECT r{};
    if (!GetWindowRect(h, &r)) return PrimaryMon();
    POINT c{(r.left + r.right) / 2, (r.top + r.bottom) / 2};
    HMONITOR m = MonitorFromPoint(c, MONITOR_DEFAULTTONULL);
    return m ? m : PrimaryMon();
}

// Largura de um trecho: a tela inteira ou uma parte dela ("Largura de cada trecho").
static LONG SegWidthOf(const MONITORINFO& mi) {
    const LONG W = std::max<LONG>(1, mi.rcWork.right - mi.rcWork.left);
    return std::max<LONG>(1, (LONG)std::lround(W * std::clamp((int)g_cutPct, 20, 100) / 100.0));
}

static LONG SegWidth() {
    MONITORINFO mi{sizeof(mi)};
    if (!GetMonitorInfoW(PrimaryMon(), &mi)) return 1;
    return SegWidthOf(mi);
}

// Área de um trecho no canvas (sg = 0 é o primeiro).
static RECT SegArea(const RECT& area, int sg, LONG Ws) {
    RECT a = area;
    a.left = area.left + sg * Ws;
    a.right = a.left + Ws;
    return a;
}

// Trechos que aparecem na tela agora (mesmo que em parte).
static void VisibleSegs(int* first, int* last) {
    MONITORINFO mi{sizeof(mi)};
    GetMonitorInfoW(PrimaryMon(), &mi);
    const LONG W = std::max<LONG>(1, mi.rcWork.right - mi.rcWork.left), Ws = SegWidthOf(mi);
    const double off = g_canvasOffset;
    *first = std::max(0, (int)std::floor((off + 1) / Ws));
    *last = std::max(*first, (int)std::floor((off + W - 2) / Ws));
}

// O trecho "à vista", para onde vão janelas novas e restauradas: o que está sob o mouse (no monitor
// principal); sem o mouse ali, o que aparece mais na tela.
static int ViewSeg() {
    MONITORINFO mi{sizeof(mi)};
    GetMonitorInfoW(PrimaryMon(), &mi);
    const LONG Ws = SegWidthOf(mi);
    int first, last;
    VisibleSegs(&first, &last);
    POINT pt{};
    if (GetCursorPos(&pt) && PtInRect(&mi.rcMonitor, pt)) {
        const int sg = (int)std::floor((double)(pt.x - mi.rcWork.left + g_canvasOffset) / Ws);
        return std::clamp(sg, first, last);
    }
    return std::clamp((int)std::lround((double)g_canvasOffset / Ws), first, last);
}

// 0..5 = layouts da grade; 6 = tudo maximizado (cada janela ocupa o trecho inteiro)
static int SegLayout(int seg);

// Slot (na tela) que uma janela minimizada da faixa vai ocupar ao voltar: no fim da grade do trecho à vista.
// Faixa contínua: a janela que fica por último na tela (a coluna mais à direita que começa à vista); uma janela
// restaurada entra logo depois dela, e assim volta para a tela que está à vista.
static Item* StripRestoreAnchor(HWND except) {
    HMONITOR pm = PrimaryMon();
    MONITORINFO mi{sizeof(mi)};
    if (!GetMonitorInfoW(pm, &mi)) return nullptr;
    const LONG off = g_canvasOffset;
    Item* best = nullptr;
    for (auto& it : g_items) {
        if (it.h == except || !it.strip || it.floating || IsIconic(it.h) || IsZoomed(it.h) || !it.hasStripOuter) continue;
        const LONG l = it.stripOuter.left - off;
        if (l >= mi.rcWork.right - 100) continue;  // começa fora da tela (ou quase)
        if (it.stripOuter.right - off <= mi.rcWork.left + 100) continue;  // já saiu pela esquerda
        if (!best || it.stripOuter.left > best->stripOuter.left ||
            (it.stripOuter.left == best->stripOuter.left && it.pos > best->pos))
            best = &it;
    }
    return best;
}

// Largura padrão de uma coluna nova ("Largura de uma coluna nova").
static LONG StripDefaultColW(const MONITORINFO& mi) {
    const LONG pd = Px(g_cfg.padding), gp = Px(g_cfg.gap);
    const LONG inner = (mi.rcWork.right - mi.rcWork.left) - 2 * pd;
    const LONG pick[5] = {(inner - gp) / 2, (inner - 2 * gp) / 3, (inner - gp) / 2, (inner - gp) * 2 / 3, inner};
    const int lay = SegLayout(0);
    if (lay == 7) return std::max<LONG>(200, pick[1]);  // três colunas: um terço
    if (lay == 1) return std::max<LONG>(200, pick[2]);  // duas colunas: metade
    return std::max<LONG>(200, pick[g_colWDefault > 0 ? g_colWDefault : 2]);
}

static bool StripMinTarget(const MinEntry& e, RECT* to) {
    if (g_stripCont) {
        // faixa contínua: ela volta como coluna nova logo depois da última janela à vista, e a visão anda só o
        // necessário para ela aparecer inteira; o genie anima direto até esse lugar
        HMONITOR pm = PrimaryMon();
        MONITORINFO mi{sizeof(mi)};
        if (!GetMonitorInfoW(pm, &mi)) return false;
        g_scale = MonScale(pm);
        const RECT area = UsableArea(pm, mi);
        const LONG pd = Px(g_cfg.padding), gp = Px(g_cfg.gap);
        const RECT in = e.inset;
        LONG w = StripDefaultColW(mi);
        w = std::max<LONG>(w, e.minW - (in.left + in.right));
        w = std::min<LONG>(w, (mi.rcWork.right - mi.rcWork.left) - 2 * pd);
        const LONG off = g_canvasOffset;
        LONG left = area.left + pd + off;  // fila vazia na tela: começa na margem
        if (Item* a = StripRestoreAnchor(e.h)) {
            const RECT ai = a->lastInset;
            left = a->stripOuter.right - ai.right + gp;
        }
        RECT slot{left, area.top + pd, left + w, area.bottom - pd};  // coordenadas do canvas
        const RECT outer{slot.left - in.left, slot.top - in.top, slot.right + in.right, slot.bottom + in.bottom};
        // o mesmo cálculo de quando a visão vai até uma janela (StripRevealOffset, pela parte visível)
        LONG t = off;
        if (slot.right + pd - t > mi.rcWork.right) t = slot.right + pd - mi.rcWork.right;
        if (slot.left - pd - t < mi.rcWork.left) t = slot.left - pd - mi.rcWork.left;
        *to = RECT{outer.left - t, outer.top, outer.right - t, outer.bottom};
        return true;
    }
    HMONITOR pm = PrimaryMon();
    MONITORINFO mi{sizeof(mi)};
    if (!GetMonitorInfoW(pm, &mi)) return false;
    g_scale = MonScale(pm);
    const RECT area = UsableArea(pm, mi);
    const int vs = ViewSeg();
    const RECT a = SegArea(area, vs, SegWidthOf(mi));
    std::vector<SIZE> mins;
    std::vector<std::pair<double, double>> wts;
    for (auto& it : g_items)
        if (it.strip && it.seg == vs && !it.floating && !IsZoomed(it.h) && !IsIconic(it.h)) {
            mins.push_back(SlotMin(it));
            wts.push_back({it.wx, it.wy});
        }
    const size_t n = mins.size();
    const RECT in = e.inset;
    mins.push_back(SIZE{std::max<LONG>(0, e.minW - (in.left + in.right)), std::max<LONG>(0, e.minH - (in.top + in.bottom))});
    wts.push_back({1.0, 1.0});
    const int layout = SegLayout(vs);
    RECT sl;
    if (g_monocle || layout == 6) {
        const int pd = Px(g_cfg.padding);
        sl = RECT{a.left + pd, a.top + pd, a.right - pd, a.bottom - pd};
    } else {
        auto slots = ComputeSlotsEx((int)n + 1, a, mins, layout, true, nullptr, &wts);
        if (slots.size() <= n) return false;
        sl = slots[n];
    }
    const int off = g_canvasOffset;
    *to = RECT{sl.left - in.left - off, sl.top - in.top, sl.right + in.right - off, sl.bottom + in.bottom};
    return true;
}

static int SegLayout(int seg) {
    if (seg >= 0 && seg < (int)g_segLayout.size() && g_segLayout[seg] >= 0) return g_segLayout[seg];
    return g_layoutRt >= 0 ? g_layoutRt : g_cfg.layout;
}

// Tira os trechos que ficaram vazios (menos o que está à vista). Se algum sumiu antes da visão, o canvas
// desloca a visão junto, então nada muda de lugar na tela.
static void CompactSegs() {
    int view, lastVisible;
    VisibleSegs(&view, &lastVisible);  // nenhum trecho que aparece na tela some
    std::vector<int> keep;
    for (int sg = view; sg <= lastVisible; sg++) keep.push_back(sg);
    for (auto& it : g_items)
        if (it.strip) keep.push_back(it.seg);
    std::sort(keep.begin(), keep.end());
    keep.erase(std::unique(keep.begin(), keep.end()), keep.end());
    bool same = true;
    for (size_t k = 0; k < keep.size(); k++) same &= keep[k] == (int)k;
    if (same) {
        g_segCount = (int)keep.size();
        return;
    }
    auto newIdx = [&](int sg) { return (int)(std::lower_bound(keep.begin(), keep.end(), sg) - keep.begin()); };
    const int removedBefore = view - newIdx(view);
    std::vector<int> lay;
    for (int sg : keep) lay.push_back(sg < (int)g_segLayout.size() ? g_segLayout[sg] : -1);
    g_segLayout.swap(lay);
    for (auto& it : g_items)
        if (it.strip) it.seg = newIdx(it.seg);
    for (auto i = g_stripMinSeg.begin(); i != g_stripMinSeg.end();) {
        if (!IsWindow(i->first)) {
            i = g_stripMinSeg.erase(i);
            continue;
        }
        i->second = std::min(newIdx(i->second), (int)keep.size() - 1);
        ++i;
    }
    g_segCount = (int)keep.size();
    if (removedBefore > 0) {
        const int dx = removedBefore * SegWidth();
        g_canvasOffset -= dx;
        idesk::RequestShiftView(dx);
        Wh_Log(L"Segments: removed %d empty segment(s) before the view", removedBefore);
    }
}

// Área de trabalho sem fim: o monitor principal vira um monitor gigante feito de trechos do tamanho da tela,
// lado a lado; cada trecho tem a sua própria grade (com o layout dele). Fora da tela, o canvas leva as janelas.
// Faixa contínua: o layout em uso (o atalho de trocar layout muda o de toda a faixa).
static int StripLayout() { return SegLayout(0); }

// Peso da altura de uma janela empilhada numa coluna (k = posição nela, de cima para baixo).
static double StripRowWeight(const Item& it, size_t k, int lay) {
    const double base = lay == 5 && k == 0 ? 1.6 : 1.0;  // principal em cima: a de cima começa maior
    return std::max(0.05, it.wy) * base;
}

// Faixa contínua: a janela i foi redimensionada até 'now' (retângulo completo). A largura vale para a
// coluna inteira; a altura, numa coluna com mais de uma janela, muda a divisão entre elas.
static void StripResized(int i, const RECT& now) {
    Item& me = g_items[i];
    RECT in = FrameInset(me.h);
    const LONG nw = std::max<LONG>(100, (now.right - now.left) - in.left - in.right);
    const LONG nh = (now.bottom - now.top) - in.top - in.bottom;
    std::vector<Item*> col;
    for (auto& o : g_items)
        if (o.strip && !o.floating && !IsZoomed(o.h) && !IsIconic(o.h) && me.col >= 0 && o.col == me.col) col.push_back(&o);
    if (col.empty()) col.push_back(&me);
    std::stable_sort(col.begin(), col.end(), [](const Item* a, const Item* b) { return a->pos < b->pos; });
    // the other columns give (or take) the difference, so the row keeps filling the screen with no empty space.
    // (The resized width itself stays as the user left it.)
    if (me.hasStripOuter && me.col >= 0) {
        const RECT was = StripScreenRectFor(me, me.stripOuter, g_canvasOffset);
        const LONG oldW = (was.right - was.left) - in.left - in.right;
        const LONG delta = nw - oldW;
        if (std::abs(delta) > 2) {
            const bool rightMoved = std::abs(now.right - was.right) >= std::abs(now.left - was.left);
            auto columnAt = [&](int c) {
                std::vector<Item*> v;
                for (auto& o : g_items)
                    if (o.strip && !o.floating && !IsZoomed(o.h) && !IsIconic(o.h) && o.col == c) v.push_back(&o);
                return v;
            };
            HMONITOR pm = PrimaryMon();
            MONITORINFO mi{sizeof(mi)};
            GetMonitorInfoW(pm, &mi);
            g_scale = MonScale(pm);
            const LONG maxW = std::max<LONG>(200, (mi.rcWork.right - mi.rcWork.left) - 2 * Px(g_cfg.padding));
            // Right edge moved: the columns after it are laid out again from the new edge, and the last one that
            // starts on screen is stretched (or shrunk) so it ends exactly at the screen's right edge. A window
            // cut by that edge would be half on the other monitor, so it is hidden (parked) and left an empty
            // hole; this way no window is ever cut there. If that column cannot get that narrow (its app's
            // minimum), it goes past the edge and the one before it fills up to the edge instead.
            // Left edge moved: the previous columns give or take the difference, nearest first.
            auto widthOf = [&](int c, LONG* mnOut) -> LONG {
                std::vector<Item*> v = columnAt(c);
                LONG cur = 0, mn = 120;
                for (Item* o : v) {
                    RECT r{}, oi = FrameInset(o->h);
                    if (o->hasStripOuter) r = o->stripOuter;
                    else GetWindowRect(o->h, &r);
                    cur = std::max<LONG>(cur, (r.right - r.left) - oi.left - oi.right);
                    mn = std::max<LONG>(mn, SlotMin(*o).cx);
                }
                if (mnOut) *mnOut = mn;
                return cur;
            };
            auto setWidth = [&](int c, LONG w) {
                for (Item* o : columnAt(c)) {
                    o->colW = w;
                    o->maxCol = false;
                    o->extraW = 0;
                    o->lW = 0;
                }
            };
            bool filled = false;
            if (rightMoved) {
                const LONG gp = Px(g_cfg.gap), limit = mi.rcWork.right - Px(g_cfg.padding);
                struct ColAt { int c; LONG x, w, mn; };
                std::vector<ColAt> after;
                LONG x = (now.right - in.right) + gp;
                for (int c = me.col + 1; c <= me.col + 64 && x < limit - 40; c++) {
                    if (columnAt(c).empty()) break;
                    LONG mn = 120;
                    const LONG w = widthOf(c, &mn);
                    after.push_back({c, x, w, mn});
                    x += w + gp;
                }
                for (int k = (int)after.size() - 1; k >= 0 && !filled; k--) {
                    const LONG need = limit - after[k].x;
                    if (need < std::min(after[k].mn, maxW) || need > maxW) continue;
                    if (std::abs(need - after[k].w) > 2) {
                        setWidth(after[k].c, need);
                        Wh_Log(L"Row: column %d now ends at the screen edge: %ld to %ld px", after[k].c, (long)after[k].w, (long)need);
                    }
                    filled = true;
                }
            }
            std::vector<int> order;
            if (!filled) {
                for (int c = me.col - 1; c >= 0; c--) order.push_back(c);
                if (order.empty() && !rightMoved)
                    for (int c = me.col + 1; c <= me.col + 64; c++) order.push_back(c);
            }
            LONG left = filled ? 0 : -delta;  // > 0: width to give out; < 0: width to take back
            for (int c : order) {
                if (std::abs(left) <= 2) break;
                std::vector<Item*> nb = columnAt(c);
                if (nb.empty()) continue;
                LONG cur = 0, mn = 120;
                for (Item* o : nb) {
                    RECT r{}, oi = FrameInset(o->h);
                    if (o->hasStripOuter) r = o->stripOuter;
                    else GetWindowRect(o->h, &r);
                    cur = std::max<LONG>(cur, (r.right - r.left) - oi.left - oi.right);
                    mn = std::max<LONG>(mn, SlotMin(*o).cx);
                }
                const LONG w = std::clamp<LONG>(cur + left, std::min(mn, maxW), maxW);
                if (w == cur) continue;
                for (Item* o : nb) {
                    o->colW = w;
                    o->maxCol = false;
                    o->extraW = 0;
                    o->lW = 0;
                }
                Wh_Log(L"Row: column %d adjusts from %ld to %ld px", c, (long)cur, (long)w);
                left -= w - cur;
            }
            if (std::abs(left) > 2) Wh_Log(L"Row: %ld px could not be given to any column", (long)left);
        }
    }
    for (Item* o : col) {
        o->colW = nw;
        o->maxCol = false;  // largura escolhida pelo usuário: deixa de ser "a maximizada do fim"
        o->extraW = 0;
    }
    // the last window of the row only re-measures itself when the view moves; a resize changes where it starts,
    // so it re-measures now too and grows (or shrinks) up to the screen's edge instead of leaving a gap
    for (auto& o : g_items)
        if (o.strip) o.adaptOff = INT_MIN;
    // o usuário escolheu o tamanho: um mínimo "aprendido" antes (às vezes de um tamanho passageiro) não
    // pode desfazer a escolha; o mínimo que o próprio app informa continua valendo
    me.lW = me.lH = 0;
    Wh_Log(L"Row: column resized to %ld px (app minimum: %ld px)", (long)nw,
           (long)std::max<LONG>(0, me.minW - (in.left + in.right)));
    if (col.size() < 2) return;
    HMONITOR pm = PrimaryMon();
    MONITORINFO mi{sizeof(mi)};
    if (!GetMonitorInfoW(pm, &mi)) return;
    g_scale = MonScale(pm);
    const RECT area = UsableArea(pm, mi);
    const LONG pd = Px(g_cfg.padding), gp = Px(g_cfg.gap);
    const double avail = (area.bottom - area.top) - 2.0 * pd - gp * (double)(col.size() - 1);
    if (avail <= 0) return;
    const double f = std::clamp(nh / avail, 0.12, 0.88);
    const int lay = StripLayout();
    double others = 0;
    size_t mine = 0;
    for (size_t k = 0; k < col.size(); k++) {
        if (col[k] == &me) mine = k;
        else others += StripRowWeight(*col[k], k, lay);
    }
    const double base = StripRowWeight(me, mine, lay) / std::max(0.05, me.wy);
    me.wy = std::max(0.05, f / (1 - f) * others / base);
    Wh_Log(L"Row: height in the column = %.0f%%", f * 100);
}

static void RetileStrip() {
    HMONITOR pm = PrimaryMon();
    MONITORINFO mi{sizeof(mi)};
    if (!GetMonitorInfoW(pm, &mi)) return;
    g_scale = MonScale(pm);
    const RECT area = UsableArea(pm, mi);
    const LONG W = SegWidthOf(mi);
    const int off = g_canvasOffset;

    const bool cont = g_stripCont;
    // janelas novas no monitor principal (ou que já existiam ao carregar) entram no trecho onde estão
    // (na faixa contínua: na fila, pela posição em que estão)
    for (auto& it : g_items) {
        if (it.strip || it.floating || it.mon != pm) continue;
        RECT r{};
        GetWindowRect(it.h, &r);
        LONG cx = (r.left + r.right) / 2 + off - area.left;
        it.strip = true;
        it.seg = std::max(0, (int)std::floor((double)cx / W));
        if (it.pos == 0) it.pos = (double)cx;
    }
    if (!cont) CompactSegs();
    else g_segCount = 1;
    const int offNow = g_canvasOffset;  // pode ter mudado ao tirar trechos vazios
    if ((int)g_segLayout.size() < g_segCount + 1) g_segLayout.resize(g_segCount + 1, -1);

    std::vector<RECT> mons;
    EnumDisplayMonitors(nullptr, nullptr, StripMonProc, (LPARAM)&mons);
    g_stripOtherMons.clear();
    for (const auto& m : mons)
        if (!EqualRect(&m, &mi.rcMonitor)) g_stripOtherMons.push_back(m);
    auto onMonitor = [&](const RECT& r) {
        RECT t;
        for (const auto& m : mons)
            if (IntersectRect(&t, &r, &m)) return true;
        return false;
    };

    std::unordered_map<HWND, RECT> map;
    std::vector<std::pair<LONG, LONG>> edges;
    std::vector<HWND> adaptiveH;  // a última da fila, que se ajusta à visão
    std::vector<std::pair<LONG, LONG>> adaptiveR;  // ... e a largura mínima e máxima dela
    auto place = [&](Item& it, const RECT& slot) {
        RECT in = FrameInset(it.h);
        RECT outer{slot.left - in.left, slot.top - in.top, slot.right + in.right, slot.bottom + in.bottom};
        map[it.h] = outer;
        RECT cur{};
        GetWindowRect(it.h, &cur);
        if (g_settleRetile && !it.anim && it.hasStripOuter && it.h != g_dragHwnd) {
            // logo depois de um deslize: a janela está (ou está chegando) onde o canvas a pôs
            cur = StripScreenRectFor(it, it.stripOuter, offNow);
            it.settleFrom = cur;
            it.useSettleFrom = true;
            it.to = RECT{0, 0, 0, 0};  // destino na tela mudou com o deslocamento: recalcula a partir daí
            // nada anima depois que a visão para: se algo estiver fora do lugar, vai direto (sem tremer)
            if (std::abs(cur.left - (outer.left - offNow)) > 1 || std::abs(cur.right - (outer.right - offNow)) > 1 ||
                std::abs(cur.top - outer.top) > 1 || std::abs(cur.bottom - outer.bottom) > 1)
                it.snap = true;
        } else if (!it.anim && it.hasStripOuter && it.h != g_dragHwnd) {
            RECT exp = StripScreenRectFor(it, it.stripOuter, offNow);
            if (std::abs(cur.left - exp.left) > 4 || std::abs(cur.top - exp.top) > 4 ||
                std::abs(cur.right - exp.right) > 4 || std::abs(cur.bottom - exp.bottom) > 4)
                it.to = RECT{0, 0, 0, 0};
        }
        it.stripOuter = outer;
        it.hasStripOuter = true;
        RECT so = StripScreenRectFor(it, outer, offNow);  // ("onde parar": a maximizada aparece mesmo cortada)
        RECT ss{so.left + in.left, so.top + in.top, so.right - in.right, so.bottom - in.bottom};
        const bool park = so.left != outer.left - offNow;
        if (g_settleRetile && it.useSettleFrom &&
            (std::abs(so.left - cur.left) > 1 || std::abs(so.top - cur.top) > 1 || std::abs(so.right - cur.right) > 1 ||
             std::abs(so.bottom - cur.bottom) > 1)) {
            wchar_t cls[48] = L"";
            GetClassNameW(it.h, cls, 48);
            Wh_Log(L"After the slide: the grid moves [%s] from (%ld,%ld %ldx%ld) to (%ld,%ld %ldx%ld)", cls, (long)cur.left,
                   (long)cur.top, (long)(cur.right - cur.left), (long)(cur.bottom - cur.top), (long)so.left, (long)so.top,
                   (long)(so.right - so.left), (long)(so.bottom - so.top));
        }
        if (it.h == g_dragHwnd) return;
        if (g_settleRetile && it.useSettleFrom) {
            // right after a slide nothing animates: the canvas already put every window where the copy showed it.
            // A window that is already there is left alone (an animation "from where it is to where it is" still
            // moved it by its own start rectangle and made the row shake when it stopped); one that isn't goes
            // straight to its place.
            RECT real{};
            GetWindowRect(it.h, &real);
            if (std::abs(real.left - so.left) <= 1 && std::abs(real.top - so.top) <= 1 && std::abs(real.right - so.right) <= 1 &&
                std::abs(real.bottom - so.bottom) <= 1) {
                it.useSettleFrom = false;
                it.anim = false;
                it.fresh = false;
                it.lastInset = in;
                it.from = it.cur = it.to = so;
                return;
            }
            it.snap = true;
        }
        if (park || !onMonitor(so) || !onMonitor(cur)) it.snap = true;
        SetTarget(it, ss);
    };
    if (cont) {
        // fila infinita de colunas. O layout da grade decide quantas janelas cada coluna empilha:
        // colunas = uma por coluna; linhas = duas por coluna, da largura da tela; grade = duas por coluna;
        // principal à esquerda = a primeira sozinha e as outras de duas em duas; principal em cima = duas por
        // coluna, a de cima maior; automático = uma por coluna até 3 janelas, depois duas.
        std::vector<Item*> list;
        for (auto& it : g_items)
            if (it.strip && !it.floating && !IsZoomed(it.h) && !IsIconic(it.h)) {
                if (it.pos == 0) it.pos = it.hasStripOuter ? (double)it.stripOuter.left + 1 : 1;  // veio dos trechos
                list.push_back(&it);
            }
        std::stable_sort(list.begin(), list.end(), [](const Item* a, const Item* b) { return a->pos < b->pos; });
        for (size_t k = 0; k < list.size(); k++) list[k]->pos = (double)(k + 1) * 1000.0;  // ordem limpa
        const LONG pd = Px(g_cfg.padding), gp = Px(g_cfg.gap);
        const LONG screenW = mi.rcWork.right - mi.rcWork.left;
        const LONG maxW = std::max<LONG>(200, screenW - 2 * pd);
        const LONG defW = std::max<LONG>(200, (screenW - 2 * pd - gp) / 2);
        const int lay = g_monocle ? 6 : StripLayout();
        const int n = (int)list.size();
        if (g_stripRegroup) {
            g_stripRegroup = false;
            for (Item* it : list) {
                it->stackSet = false;
                it->colW = 0;  // layout novo: as larguras voltam ao padrão dele
            }
        }
        // quem empilha com quem: o usuário decide (atalhos e visão afastada); janelas que acabaram de entrar
        // seguem o padrão do layout
        std::vector<std::vector<Item*>> cols;
        for (int k = 0; k < n; k++) {
            Item* it = list[k];
            if (!it->stackSet) {
                const int c = (int)cols.size() - 1;  // coluna que está aberta agora
                int per = 1;
                if (lay == 2 || lay == 3 || lay == 5) per = 2;
                else if (lay == 0) per = n <= 3 ? 1 : 2;
                else if (lay == 4) per = c <= 0 ? 1 : 2;
                it->stacked = c >= 0 && (int)cols[c].size() < per;
                it->stackSet = true;
            }
            if (k == 0 || !it->stacked) {
                it->stacked = false;
                cols.emplace_back();
            }
            cols.back().push_back(it);
        }
        const LONG fullH = (area.bottom - pd) - (area.top + pd);
        // uma coluna em que as janelas não cabem na altura (o app não deixa ficar mais baixa que o mínimo
        // dele): as de baixo saem para colunas próprias, em vez de passarem para baixo da barra de tarefas
        for (size_t c = 0; c < cols.size(); c++) {
            for (;;) {
                auto& col = cols[c];
                if (col.size() < 2) break;
                LONG need = gp * (LONG)(col.size() - 1);
                for (Item* it : col) need += SlotMin(*it).cy;
                if (need <= fullH) break;
                Item* out = col.back();
                col.pop_back();
                out->stacked = false;
                out->stackSet = true;
                cols.insert(cols.begin() + c + 1, std::vector<Item*>{out});
                Wh_Log(L"Row: window does not fit stacked (needs %ld px of height, the screen has %ld): own column", (long)need,
                       (long)fullH);
            }
        }
        // largura de cada coluna
        auto widthOf = [&](size_t c) -> LONG {
            auto& col = cols[c];
            Item* lead = col.front();
            LONG mnW = 0;
            for (Item* it : col) {
                it->col = (int)c;
                mnW = std::max<LONG>(mnW, SlotMin(*it).cx);
            }
            LONG cw = 0;
            for (Item* it : col)
                if (it->colW > 0) {
                    cw = it->colW;
                    break;
                }
            if (cw <= 0 && col.size() == 1 && g_colWDefault == 0 && lay != 1 && lay != 7) {
                // "o tamanho do app": uma janela sozinha na coluna fica com a largura que já tem na tela
                RECT r{};
                if (GetWindowRect(lead->h, &r)) {
                    RECT in = FrameInset(lead->h);
                    const LONG vw = (r.right - r.left) - in.left - in.right;
                    if (vw >= 200 && vw <= maxW) cw = vw;
                }
            }
            if (cw <= 0) {
                const LONG inner = screenW - 2 * pd;
                const LONG pick[5] = {defW, (inner - 2 * gp) / 3, defW, (inner - gp) * 2 / 3, maxW};
                // os layouts de colunas mandam na largura (duas = metade, três = um terço); nos outros vale
                // "Largura de uma coluna nova"
                cw = lay == 2 || lay == 6 ? maxW : (lay == 4 && c == 0) ? (inner - gp) * 2 / 3
                     : lay == 7 ? pick[1] : lay == 1 ? pick[2] : g_colWDefault > 0 ? pick[g_colWDefault] : pick[2];
            }
            for (Item* it : col) it->colW = cw;  // a coluna inteira tem uma largura só
            const LONG w = std::clamp<LONG>(cw, std::min<LONG>(mnW, maxW), maxW);
            if (w != cw && cw > 0 && lead->lastClampLog != w) {  // once per change, not on every rearrangement
                lead->lastClampLog = w;
                Wh_Log(L"Row: requested width %ld px became %ld px (window minimum %ld, maximum %ld)", (long)cw, (long)w,
                       (long)mnW, (long)maxW);
            }
            return w;
        };
        std::vector<LONG> ws(cols.size());
        for (size_t c = 0; c < cols.size(); c++) ws[c] = widthOf(c);
        LONG tailFullExtra = 0;
        {
            // "Na borda de uma janela", com janelas maximizadas no fim da fila: quando a visão para mostrando o
            // vão entre a última coluna normal e a maximizada (que ficaria cortada), essa última coluna cresce
            // até a beira da tela e fica assim, esperando a próxima janela (que entra no lugar e a faz voltar)
            int firstMax = (int)cols.size();
            while (firstMax > 0) {
                bool mx = true;
                for (Item* it : cols[firstMax - 1]) mx = mx && it->maxCol;
                if (!mx) break;
                firstMax--;
            }
            const int f = firstMax - 1;  // última coluna normal antes das maximizadas
            const bool tailMax = firstMax < (int)cols.size() && f >= 0;
            // a última janela da fila (ou a maximizada que foi para o fim) se adapta à visão: ela ocupa da coluna
            // anterior até a beira direita da tela. Voltando pela fila ela diminui aos poucos (tela toda, ⅔, ⅓...)
            // até a largura dela no grid e sai da tela; indo até ela, cresce de novo até a tela toda
            const int tailIdx = tailMax ? firstMax : (int)cols.size() - 1;  // a última (ou a 1ª maximizada do fim)
            const LONG screenRight = offNow + mi.rcWork.right - pd;            // beira direita da tela (no canvas)
            // largura que se ajusta à visão: só muda quando a visão parou num lugar novo (nunca por causa de outra
            // reorganização), e com freio: se ficar mudando sem parar (algo empurrando a visão), congela um tempo
            auto adapt = [&](int ad, LONG want, LONG lo) {
                Item* lead = cols[ad].front();
                static ULONGLONG s_win = 0, s_frozenUntil = 0;
                static int s_changes = 0;
                const ULONGLONG now = GetTickCount64();
                const bool viewMoved = lead->adaptOff == INT_MIN || std::abs(offNow - lead->adaptOff) > 1;
                if (lead->adaptW > 0 && (!viewMoved || now < s_frozenUntil)) {
                    want = std::clamp<LONG>(lead->adaptW, lo, maxW);
                } else if (want != lead->adaptW) {
                    if (now - s_win > 1500) {
                        s_win = now;
                        s_changes = 0;
                    }
                    if (++s_changes > 4) {
                        s_frozenUntil = now + 3000;
                        Wh_Log(L"Row: the adapting window changed width too many times in a row: frozen for 3 s");
                        if (lead->adaptW > 0) want = lead->adaptW;
                    } else {
                        Wh_Log(L"Row: adapting window is %ld px wide (view at %d)", (long)want, offNow);
                    }
                }
                for (Item* it : cols[ad]) {
                    it->adaptW = want;
                    it->adaptOff = offNow;
                    it->extraW = 0;
                }
                return want;
            };
            auto minOf = [&](int c) {
                LONG m = 0;
                for (Item* it : cols[c]) {
                    it->lW = 0;  // só o mínimo que o próprio app informa
                    m = std::max<LONG>(m, SlotMin(*it).cx);
                }
                return m;
            };
            auto startOf = [&](int c) {  // início da coluna c no canvas
                LONG x0 = area.left + pd;
                for (int k = 0; k < c; k++) x0 += ws[k] + gp;
                return x0;
            };
            for (auto& col : cols)
                for (Item* it : col) it->extraW = 0;
            if (cols.empty()) {
                // no window left in the row (the last one was just closed): nothing to adapt. Before, this fell
                // into the branch below with column -1 and the mod crashed.
            } else if (cols.size() == 1) {
                ws[0] = maxW;  // uma janela só: a tela toda
            } else {
                // "A última janela da fila": ela ocupa da coluna anterior até a beira direita da tela. Voltando pela
                // fila ela diminui aos poucos (tela toda, ⅔, ⅓...) até a largura dela no grid e sai da tela; indo
                // até ela, cresce de novo até a tela toda
                const int ad = tailIdx;
                bool isMax = true;
                for (Item* it : cols[ad]) isMax = isMax && it->maxCol;
                const LONG inner = screenW - 2 * pd;
                const LONG pick[5] = {(inner - gp) / 2, (inner - 2 * gp) / 3, (inner - gp) / 2, (inner - gp) * 2 / 3, inner};
                // a largura dela no grid: a do layout (maximizada) ou a que ela já tem
                const LONG gridW = !isMax ? ws[ad]
                                   : lay == 7 ? pick[1] : lay == 1 ? pick[2] : (lay == 2 || lay == 6) ? maxW
                                   : g_colWDefault > 0 ? pick[g_colWDefault] : pick[2];
                const LONG lo = std::min<LONG>(maxW, std::max<LONG>(gridW, minOf(ad)));
                const LONG want = std::clamp<LONG>(screenRight - startOf(ad), lo, maxW);
                ws[ad] = adapt(ad, want, lo);
                tailFullExtra = maxW - ws[ad];  // a fila pode rolar até ela caber inteira
                for (Item* it : cols[ad]) {
                    adaptiveH.push_back(it->h);
                    adaptiveR.push_back({lo, maxW});
                }
            }
        }
        {
            // A column cut by the right edge of the screen would be half on the other monitor, so it is hidden
            // (parked) and leaves an empty hole. Instead, the column before it (fully on screen) stretches up to
            // the screen's edge and pushes the cut one out of view. It goes back to its own width as soon as the
            // view moves on, like the last window of the row does.
            const LONG viewL = offNow + mi.rcWork.left + pd, viewR = offNow + mi.rcWork.right - pd;
            LONG x0 = area.left + pd;
            for (size_t c = 0; c < cols.size(); c++) {
                const LONG l = x0, r = x0 + ws[c];
                if (l < viewR - 1 && r > viewR + 1) {
                    if (c > 0) {
                        const LONG pl = l - gp - ws[c - 1];
                        if (pl >= viewL - 1 && pl < viewR) {
                            const LONG grown = std::min<LONG>(maxW, viewR - pl);
                            if (grown > ws[c - 1]) {
                                Wh_Log(L"Row: column %d is cut by the screen edge: column %d grows from %ld to %ld px to fill it",
                                       (int)c, (int)c - 1, (long)ws[c - 1], (long)grown);
                                ws[c - 1] = grown;
                            }
                        }
                    }
                    break;
                }
                x0 = r + gp;
            }
        }
        LONG x = area.left + pd;
        for (size_t c = 0; c < cols.size(); c++) {
            auto& col = cols[c];
            const LONG w = ws[c];
            // alturas: pelo peso de cada uma (que muda quando o usuário puxa a borda de cima ou de baixo)
            const LONG avail = fullH - gp * (LONG)(col.size() - 1);
            // pelo peso, mas nenhuma abaixo do mínimo do app (o que falta sai das outras, também pelo peso)
            std::vector<double> hs(col.size(), 0);
            {
                std::vector<bool> fixed(col.size(), false);
                for (int pass = 0; pass < (int)col.size(); pass++) {
                    double left = avail, tot = 0;
                    for (size_t k = 0; k < col.size(); k++)
                        if (fixed[k]) left -= hs[k];
                        else tot += StripRowWeight(*col[k], k, lay);
                    bool again = false;
                    for (size_t k = 0; k < col.size(); k++) {
                        if (fixed[k]) continue;
                        hs[k] = tot > 0 ? left * StripRowWeight(*col[k], k, lay) / tot : 0;
                        const LONG mh = SlotMin(*col[k]).cy;
                        if (hs[k] < mh) {
                            hs[k] = mh;
                            fixed[k] = true;
                            again = true;
                        }
                    }
                    if (!again) break;
                }
            }
            double y = area.top + pd;
            for (size_t k = 0; k < col.size(); k++) {
                const double hgt = col.size() == 1 ? fullH : hs[k];
                const LONG top = (LONG)std::lround(y);
                const LONG bot = k + 1 == col.size() ? area.bottom - pd : (LONG)std::lround(y + hgt);
                place(*col[k], RECT{x, top, x + w, bot});
                y += hgt + gp;
            }
            x += w + gp;
        }
        edges.push_back({area.left, std::max<LONG>(area.left + screenW, x - gp + pd + tailFullExtra)});
    }
    for (int sg = 0; !cont && sg <= g_segCount; sg++) {  // sempre um trecho vazio no fim, para começar outro
        const RECT a = SegArea(area, sg, W);
        edges.push_back({a.left, a.right});
        std::vector<Item*> list;
        for (auto& it : g_items)
            if (it.strip && it.seg == sg && !it.floating && !IsZoomed(it.h) && !IsIconic(it.h)) list.push_back(&it);
        if (list.empty()) continue;
        std::vector<SIZE> mins;
        std::vector<std::pair<double, double>> wts;
        for (auto* it : list) {
            mins.push_back(SlotMin(*it));
            wts.push_back({it->wx, it->wy});
        }
        const int layout = SegLayout(sg);
        std::vector<RECT> slots;
        if (g_monocle || layout == 6) {
            const int pd = Px(g_cfg.padding);
            RECT full{a.left + pd, a.top + pd, a.right - pd, a.bottom - pd};
            slots.assign(list.size(), full);
        } else {
            slots = ComputeSlotsEx((int)list.size(), a, mins, layout, true, nullptr, &wts);
        }
        // (fora do lugar sem ser arrastada: place() esquece o destino antigo, comparando com o deslocamento atual)
        for (size_t k = 0; k < list.size() && k < slots.size(); k++) place(*list[k], slots[k]);
    }
    bool changed;
    {
        std::lock_guard<std::mutex> lock(g_stripLock);
        g_stripCanvas.swap(map);
        g_stripNoPark.clear();
        g_stripAdaptive.clear();
        g_stripAdaptive.insert(adaptiveH.begin(), adaptiveH.end());
        g_stripAdaptRange.clear();
        for (size_t k = 0; k < adaptiveH.size(); k++) g_stripAdaptRange[adaptiveH[k]] = adaptiveR[k];
        if (cont && !g_stripEdgeStop)
            for (const auto& it : g_items)
                if (it.strip && it.maxCol) g_stripNoPark.insert(it.h);
        changed = edges != g_stripEdges;
        g_stripEdges.swap(edges);
    }
    if (changed) idesk::RequestClamp();
    if (g_stripReveal && (g_stripCanvas.count(g_stripReveal) || !IsWindow(g_stripReveal))) {
        HWND r = g_stripReveal;
        g_stripReveal = nullptr;
        if (IsWindow(r)) idesk::RequestReveal(r);
    }
}

static void Retile();

// Faixa contínua: lugar no fim da fila.
static double StripPosEnd(const Item* self) {
    // fim da fila, mas antes das janelas maximizadas que estão no fim: uma janela nova ocupa o lugar que uma
    // maximizada deixou ao ir para o fim, em vez de ficar depois dela
    double last = 0, lastFree = -1;
    for (const auto& it : g_items) {
        if (!it.strip || it.floating || &it == self) continue;
        last = std::max(last, it.pos);
        if (!it.maxCol) lastFree = std::max(lastFree, it.pos);
    }
    double firstMaxAfter = -1;
    for (const auto& it : g_items)
        if (it.strip && !it.floating && &it != self && it.maxCol && it.pos > lastFree &&
            (firstMaxAfter < 0 || it.pos < firstMaxAfter))
            firstMaxAfter = it.pos;
    if (firstMaxAfter < 0) return last + 1000;
    return lastFree >= 0 ? (lastFree + firstMaxAfter) / 2 : firstMaxAfter - 1000;
}

// Depois de todas, inclusive das maximizadas (para onde vai uma janela que acabou de ser maximizada).
static double StripPosAfterAll(const Item* self) {
    double last = 0;
    for (const auto& it : g_items)
        if (it.strip && !it.floating && &it != self) last = std::max(last, it.pos);
    return last + 1000;
}

// Ações dos atalhos: 4 = mandar a janela ativa para o próximo trecho, 5 = para o anterior,
// 6 = trocar o layout do trecho à vista.
// Faixa contínua: a janela sai da coluna em que está empilhada (a de baixo dela, se houver, vira a
// primeira da coluna).
static void StripDetach(Item& me) {
    Item* next = nullptr;
    for (auto& o : g_items)
        if (o.strip && !o.floating && !IsIconic(o.h) && &o != &me && o.pos > me.pos && (!next || o.pos < next->pos)) next = &o;
    if (!me.stacked && next && next->stacked) next->stacked = false;
    me.stacked = false;
    me.stackSet = true;
}

// Visão afastada: empilha h embaixo (ou em cima) de target, na coluna dela.
static void RowStack(HWND h, HWND target, bool above) {
    int i = FindItem(h), t = FindItem(target);
    if (i < 0 || t < 0 || i == t || !StripActive() || !g_stripCont || !g_items[t].strip) return;
    Item& me = g_items[i];
    Item& tg = g_items[t];
    me.strip = true;
    me.floating = false;
    StripDetach(me);
    if (above) {
        me.pos = tg.pos - 0.5;
        me.stacked = tg.stacked;  // assume o lugar dela (se ela era a primeira da coluna, agora é esta)
        tg.stacked = true;
    } else {
        me.pos = tg.pos + 0.5;
        me.stacked = true;
    }
    me.stackSet = tg.stackSet = true;
    me.colW = tg.colW;
    me.maxCol = tg.maxCol;  // empilhada: segue a coluna em que entrou
    for (auto& o : g_items) o.to = RECT{0, 0, 0, 0};
    g_stripReveal = h;
    Wh_Log(L"Row: window stacked %s another one", above ? L"above" : L"below");
    Retile();
}

static void StripAction(int a, HWND target = nullptr) {
    if (!StripActive()) return;
    if (g_stripCont) {
        std::vector<Item*> order;
        for (auto& o : g_items)
            if (o.strip && !o.floating && !IsIconic(o.h)) order.push_back(&o);
        std::sort(order.begin(), order.end(), [](const Item* x, const Item* y) { return x->pos < y->pos; });
        HWND fg = target ? target : GetForegroundWindow();
        int at = -1;
        for (size_t k = 0; k < order.size(); k++)
            if (order[k]->h == fg || (at < 0 && order[k]->h == g_stripFocus)) at = (int)k;
        if (a == 7 || a == 8) {  // janela anterior / próxima: ela ganha o foco e a visão vai até ela
            if (order.empty()) return;
            const int to = at < 0 ? 0 : std::clamp(at + (a == 8 ? 1 : -1), 0, (int)order.size() - 1);
            HWND th = order[to]->h;
            g_stripFocus = th;
            SetForegroundWindow(th);
            idesk::RequestReveal(th);
            return;
        }
        if (a == 6 || a == 9 || a == 10) {  // largura da coluna: um terço, metade, dois terços, a tela toda
            if (at < 0) return;
            Item& it = *order[at];
            MONITORINFO mi{sizeof(mi)};
            GetMonitorInfoW(PrimaryMon(), &mi);
            g_scale = MonScale(PrimaryMon());
            const LONG pd = Px(g_cfg.padding), gp = Px(g_cfg.gap);
            const LONG inner = (mi.rcWork.right - mi.rcWork.left) - 2 * pd;
            const LONG steps[4] = {(inner - 2 * gp) / 3, (inner - gp) / 2, (inner - gp) * 2 / 3, inner};
            RECT r{};
            GetWindowRect(it.h, &r);
            RECT in = FrameInset(it.h);
            const LONG cw = it.colW > 0 ? it.colW : (r.right - r.left) - in.left - in.right;
            int k0 = 0;  // o passo mais perto da largura atual
            for (int k = 1; k < 4; k++)
                if (std::abs(steps[k] - cw) < std::abs(steps[k0] - cw)) k0 = k;
            const bool on = std::abs(steps[k0] - cw) <= 8;
            int k;
            if (a == 9) k = std::min(3, (!on && cw < steps[k0]) ? k0 : k0 + 1);        // mais larga
            else if (a == 10) k = std::max(0, (!on && cw > steps[k0]) ? k0 : k0 - 1);  // mais estreita
            else k = on ? (k0 + 1) % 4 : k0;                                           // passar pelas larguras
            for (auto& o : g_items)
                if (&o == &it || (it.col >= 0 && o.strip && !o.floating && o.col == it.col)) {
                    o.colW = steps[k];
                    o.maxCol = false;
                }
            for (auto& o : g_items) o.to = RECT{0, 0, 0, 0};
            g_stripReveal = it.h;
            Wh_Log(L"Row: column width %ld", (long)it.colW);
            Retile();
            return;
        }
        // colunas da fila, pela ordem e por quem está empilhado
        std::vector<std::vector<Item*>> cols;
        int c = -1, r = -1;  // coluna e linha da janela em foco
        for (Item* o : order) {
            if (cols.empty() || !o->stacked) cols.emplace_back();
            cols.back().push_back(o);
            if (o->h == fg) {
                c = (int)cols.size() - 1;
                r = (int)cols.back().size() - 1;
            }
        }
        auto renumber = [&] {
            double p = 1000;
            for (auto& col : cols)
                for (size_t k = 0; k < col.size(); k++) {
                    col[k]->pos = p;
                    col[k]->stacked = k > 0;
                    col[k]->stackSet = true;
                    p += 1000;
                }
        };
        auto done = [&](const wchar_t* what) {
            for (auto& o : g_items) o.to = RECT{0, 0, 0, 0};
            g_stripReveal = fg;
            Wh_Log(L"Row: %s", what);
            Retile();
        };
        if (c < 0) return;
        if (a == 11 || a == 12) {
            // como no niri: sozinha na coluna, entra na coluna vizinha; empilhada, sai para uma coluna só dela
            const int d = a == 12 ? 1 : -1;
            Item* me = cols[c][r];
            if (cols[c].size() == 1) {
                const int nc = c + d;
                if (nc < 0 || nc >= (int)cols.size()) return;
                me->colW = cols[nc].front()->colW;
                cols[c].clear();
                if (d < 0) cols[nc].push_back(me);  // entra embaixo na da esquerda
                else cols[nc].insert(cols[nc].begin(), me);  // e em cima na da direita (perto de onde estava)
                cols.erase(cols.begin() + c);
                renumber();
                done(L"window joined the neighboring column");
            } else {
                cols[c].erase(cols[c].begin() + r);
                cols.insert(cols.begin() + (d < 0 ? c : c + 1), std::vector<Item*>{me});
                renumber();
                done(L"window left its column");
            }
            return;
        }
        if (a == 13 || a == 14) {  // sobe ou desce dentro da coluna
            const int nr = r + (a == 14 ? 1 : -1);
            if (nr < 0 || nr >= (int)cols[c].size()) return;
            std::swap(cols[c][r], cols[c][nr]);
            renumber();
            done(L"window swapped places in its column");
            return;
        }
        if (a == 15 || a == 16) {  // foco na janela de cima / de baixo da coluna
            const int nr = r + (a == 16 ? 1 : -1);
            if (nr < 0 || nr >= (int)cols[c].size()) return;
            SetForegroundWindow(cols[c][nr]->h);
            return;
        }
        // faixa contínua: a coluna da janela troca de lugar com a coluna vizinha
        if (a == 4 || a == 5) {
            const int nc = c + (a == 4 ? 1 : -1);
            if (nc < 0 || nc >= (int)cols.size()) return;
            std::swap(cols[c], cols[nc]);
            renumber();
            done(L"column swapped places with its neighbor");
            return;
        }
        HWND fh = fg;
        int i = FindItem(fh);
        if (i < 0 || !g_items[i].strip || g_items[i].floating) return;
        int best = -1;
        for (size_t k = 0; k < g_items.size(); k++) {
            const Item& o = g_items[k];
            if ((int)k == i || !o.strip || o.floating) continue;
            const bool ahead = a == 4 ? o.pos > g_items[i].pos : o.pos < g_items[i].pos;
            if (ahead && (best < 0 || std::fabs(o.pos - g_items[i].pos) < std::fabs(g_items[best].pos - g_items[i].pos)))
                best = (int)k;
        }
        if (best < 0) return;
        std::swap(g_items[i].pos, g_items[best].pos);
        g_items[i].to = g_items[best].to = RECT{0, 0, 0, 0};
        g_stripReveal = fh;
        Retile();
        return;
    }
    if (a == 6) {
        const int sg = ViewSeg();
        if ((int)g_segLayout.size() <= sg) g_segLayout.resize(sg + 1, -1);
        g_segLayout[sg] = (SegLayout(sg) + 1) % 7;
        ResetWeights();
        for (auto& it : g_items) it.to = RECT{0, 0, 0, 0};
        Wh_Log(L"Segment %d: layout %d", sg, g_segLayout[sg]);
        Retile();
        return;
    }
    if (a != 4 && a != 5) return;  // an action meant for smooth scrolling, posted just before the mode changed
    HWND h = GetForegroundWindow();
    int i = FindItem(h);
    if (i < 0 || !g_items[i].strip || g_items[i].floating) return;
    int ns = g_items[i].seg + (a == 4 ? 1 : -1);
    if (ns < 0) return;
    g_items[i].seg = ns;
    g_items[i].to = RECT{0, 0, 0, 0};
    ResetWeights();
    g_stripReveal = h;  // a visão acompanha a janela
    Wh_Log(L"Window sent to segment %d", ns);
    Retile();
}

// Visão afastada: janela arrastada para outro trecho.
static void SegMove(HWND h, int sg) {
    int i = FindItem(h);
    if (i < 0 || sg < 0 || !StripActive()) return;
    g_items[i].strip = true;
    g_items[i].floating = false;
    g_items[i].seg = sg;
    if (g_stripCont) {
        // faixa contínua: entra na fila no ponto do trecho onde foi solta
        MONITORINFO mi{sizeof(mi)};
        GetMonitorInfoW(PrimaryMon(), &mi);
        const LONG x = mi.rcWork.left + sg * SegWidthOf(mi) + SegWidthOf(mi) / 2;
        double before = -1, last = 0;
        for (const auto& o : g_items) {
            if (!o.strip || o.floating || o.h == h) continue;
            last = std::max(last, o.pos);
            if (o.hasStripOuter && (o.stripOuter.left + o.stripOuter.right) / 2 > x && (before < 0 || o.pos < before))
                before = o.pos;
        }
        StripDetach(g_items[i]);
        g_items[i].pos = before >= 0 ? before - 1 : last + 1000;
        g_stripReveal = h;
    }
    g_items[i].to = RECT{0, 0, 0, 0};
    if (!g_stripCont) ResetWeights();  // na faixa contínua as alturas escolhidas nas colunas ficam
    Retile();
}

// Faixa contínua: a janela passa para antes de outra na fila (before = nullptr: para o fim).
static void RowMove(HWND h, HWND before) {
    int i = FindItem(h);
    if (i < 0 || !StripActive() || !g_stripCont) return;
    Item& me = g_items[i];
    me.strip = true;
    me.floating = false;
    StripDetach(me);
    double last = 0;
    for (const auto& o : g_items)
        if (o.strip && !o.floating && o.h != h) last = std::max(last, o.pos);
    double pos = last + 1000;  // sem "before": vai para o fim
    if (before) {
        int b = FindItem(before);
        if (b < 0 || !g_items[b].strip) return;
        // entra como coluna nova antes da coluna de "before" (antes da primeira janela dela)
        const Item* lead = &g_items[b];
        while (lead->stacked) {
            const Item* prev = nullptr;
            for (const auto& o : g_items)
                if (o.strip && !o.floating && !IsIconic(o.h) && o.h != h && o.pos < lead->pos && (!prev || o.pos > prev->pos)) prev = &o;
            if (!prev) break;
            lead = prev;
        }
        pos = lead->pos - 0.5;
    }
    me.pos = pos;
    me.stacked = false;
    me.stackSet = true;
    if (me.maxCol && before) {  // a maximizada levada para o meio da fila volta a ser uma janela do grid
        me.maxCol = false;
        me.colW = 0;
    }
    for (auto& o : g_items) o.to = RECT{0, 0, 0, 0};
    Retile();
}

static bool OnAdd(HWND h);

// Janela escolhida no Alt+Tab: se está num trecho, a visão vai até ela; se está fora da grade (outro monitor,
// solta fora da tela, ou minimizada e de volta), ela entra na grade do trecho que está na tela.
static void AltTabPick(HWND h) {
    if (!StripActive() || !h || !IsWindow(h)) return;
    h = GetAncestor(h, GA_ROOT);
    MONITORINFO mi{sizeof(mi)};
    if (!GetMonitorInfoW(PrimaryMon(), &mi)) return;
    RECT r{};
    GetWindowRect(h, &r);
    POINT c{(r.left + r.right) / 2, (r.top + r.bottom) / 2};
    const bool onScreen = PtInRect(&mi.rcMonitor, c) != FALSE;

    int i = FindItem(h);
    if (i < 0) {
        if (!IsManageable(h)) {
            // fora da grade e sem lugar nela (diálogo, janela de ferramenta...): só vem para a tela em vista
            if (!onScreen && !IsIconic(h)) {
                const RECT& w = mi.rcWork;
                LONG ww = std::min<LONG>(r.right - r.left, w.right - w.left);
                LONG hh = std::min<LONG>(r.bottom - r.top, w.bottom - w.top);
                SetWindowPos(h, nullptr, w.left + ((w.right - w.left) - ww) / 2, w.top + ((w.bottom - w.top) - hh) / 2,
                             ww, hh, SWP_NOZORDER | SWP_NOACTIVATE | SWP_ASYNCWINDOWPOS);
            }
            return;
        }
        OnAdd(h);  // ainda aguardava entrar na grade (por exemplo, acabou de ser restaurada)
        i = FindItem(h);
        if (i < 0) return;
    }
    Item& it = g_items[i];
    if (it.strip && it.mon == PrimaryMon() && !it.floating) {
        g_stripReveal = h;  // já está num trecho: a visão vai até lá
        Retile();
        return;
    }
    if (it.floating && onScreen) return;  // solta e à vista: fica como está
    g_stripMinSeg.erase(h);
    const int seg = ViewSeg();  // vem para o trecho que está na tela
    Wh_Log(L"Alt+Tab: window brought to segment %d", seg);
    it.floating = false;
    it.mon = PrimaryMon();
    it.strip = true;
    it.seg = seg;
    if (g_stripCont) it.pos = StripPosEnd(&it);
    it.anim = false;
    it.to = RECT{0, 0, 0, 0};
    ResetWeights();
    g_stripReveal = h;
    Retile();
}

static void SegCycleLayout(int sg) {
    if (sg < 0 || !StripActive()) return;
    if (g_stripCont) {
        sg = 0;  // faixa contínua: um layout para a fila toda; as larguras voltam ao padrão do layout novo
        for (auto& it : g_items) it.colW = 0;
        g_stripRegroup = true;
    }
    if ((int)g_segLayout.size() <= sg) g_segLayout.resize(sg + 1, -1);
    g_segLayout[sg] = (SegLayout(sg) + 1) % 7;
    ResetWeights();
    for (auto& it : g_items) it.to = RECT{0, 0, 0, 0};
    Retile();
}

static void Retile() {
    // a área de trabalho está deslizando: a grade é refeita quando ela parar
    if (g_canvasBusy) {
        g_canvasRetilePending = true;
        return;
    }
    const bool strip = StripActive();
    if (strip) RetileStrip();
    // agrupa por monitor, mantendo a ordem do vetor
    std::vector<HMONITOR> mons;
    for (auto& it : g_items) {
        if (it.floating || IsZoomed(it.h) || IsIconic(it.h) || !CanvasInView(it.h) || (strip && it.strip)) continue;
        if (std::find(mons.begin(), mons.end(), it.mon) == mons.end()) mons.push_back(it.mon);
    }
    for (HMONITOR m : mons) {
        MONITORINFO mi{sizeof(mi)};
        if (!GetMonitorInfoW(m, &mi)) continue;
        std::vector<Item*> list;
        for (auto& it : g_items)
            if (!it.floating && !IsZoomed(it.h) && !IsIconic(it.h) && it.mon == m && CanvasInView(it.h) && !(strip && it.strip)) list.push_back(&it);

        if (g_monocle) {
            RECT full = UsableArea(m, mi);
            g_scale = MonScale(m);
            const int pd = Px(g_cfg.padding);
            full.left += pd; full.top += pd;
            full.right -= pd; full.bottom -= pd;
            for (auto* it : list) if (it->h != g_dragHwnd) SetTarget(*it, full);
        } else {
            g_scale = MonScale(m);
            std::vector<SIZE> mins;
            for (auto* it : list) mins.push_back(SlotMin(*it));
            std::vector<std::pair<double, double>> wts;
            for (auto* it : list) wts.push_back({it->wx, it->wy});
            auto slots = ComputeSlots((int)list.size(), UsableArea(m, mi), mins, &wts);
            for (size_t i = 0; i < list.size(); i++) {
                {
                    wchar_t cls[64] = L"", ttl[40] = L"";
                    GetClassNameW(list[i]->h, cls, 64);
                    GetWindowTextW(list[i]->h, ttl, 40);
                    Wh_Log(L"Grid %zu/%zu [%s] \"%s\": %ldx%ld at (%ld,%ld)", i + 1, list.size(), cls, ttl,
                           slots[i].right - slots[i].left, slots[i].bottom - slots[i].top, slots[i].left, slots[i].top);
                }
                if (list[i]->h != g_dragHwnd) SetTarget(*list[i], slots[i]);
            }
        }
    }
    for (auto& it : g_items) ApplyCorner(it);
    UpdateMinimizedPlacements();
}

// ---------------------------------------------------------------------------
// Animação
// ---------------------------------------------------------------------------

static void StepAnimations() {
    double now = NowMs();
    const UINT flags = SWP_NOZORDER | SWP_NOACTIVATE | SWP_NOOWNERZORDER | SWP_ASYNCWINDOWPOS;
    for (auto& it : g_items) {
        if (!it.anim) continue;
        // maximizada no meio da animação: para de movê-la (SetWindowPos numa janela maximizada a deixaria
        // "maximizada" fora do lugar, sobrando para o monitor vizinho)
        if (IsZoomed(it.h)) {
            it.anim = false;
            it.verifyAt = 0;
            continue;
        }
        double t = g_cfg.duration <= 0 ? 1.0 : (now - it.t0) / (double)g_cfg.duration;
        if (t >= 1.0) {
            // fim: posição E tamanho finais (é aqui que as janelas que crescem crescem)
            it.anim = false;
            it.cur = it.to;
            SetWindowPos(it.h, nullptr, it.to.left, it.to.top, it.to.right - it.to.left,
                         it.to.bottom - it.to.top, flags);
            it.verifyAt = now + 250;  // apps lentos (UWP/Explorer) levam um tempo para crescer
            it.verifyTries = 0;
            continue;
        }
        double e = Ease(t);
        auto L = [&](LONG a, LONG b) { return a + (LONG)std::lround((b - a) * e); };
        it.cur = RECT{L(it.mfrom.left, it.mto.left), L(it.mfrom.top, it.mto.top),
                      L(it.mfrom.right, it.mto.right), L(it.mfrom.bottom, it.mto.bottom)};
        // a cauda da curva muda menos de 1 px por quadro: não vale chamar o app de novo
        if (EqualRect(&it.cur, &it.applied)) continue;
        it.applied = it.cur;
        SetWindowPos(it.h, nullptr, it.cur.left, it.cur.top, it.cur.right - it.cur.left,
                     it.cur.bottom - it.cur.top, flags);
    }
}

// Depois que a animação termina, confere se o app realmente aceitou o tamanho final.
// Se não, reaplica (até 8 vezes) e registra o que ocorreu no log
// (janela maximizada, tamanho mínimo do app, etc.). Retorna true se ainda há conferências pendentes.
static bool VerifyItems() {
    double now = NowMs();
    bool pending = false, relayout = false;
    const UINT flags = SWP_NOZORDER | SWP_NOACTIVATE | SWP_NOOWNERZORDER | SWP_ASYNCWINDOWPOS;
    for (auto& it : g_items) {
        if (it.verifyAt <= 0) continue;
        if (it.anim || it.floating || it.h == g_dragHwnd) { it.verifyAt = 0; continue; }
        // em outra tela da área de trabalho sem fim (ou indo para lá): não é puxada de volta
        if (g_canvasBusy || !CanvasInView(it.h)) { it.verifyAt = 0; continue; }
        if (now < it.verifyAt) { pending = true; continue; }
        // outro mod (animação de abrir/restaurar) ainda está mexendo na janela: espera terminar
        if (AppCloaked(it.h) && it.verifyTries < 40) { it.verifyTries++; it.verifyAt = now + 100; pending = true; continue; }
        RECT r;
        if (!GetWindowRect(it.h, &r)) { it.verifyAt = 0; continue; }
        // maximizada depois de organizada: está fora da grade, não é reposicionada
        if (IsZoomed(it.h)) { it.verifyAt = 0; continue; }
        const RECT& t = it.to;
        bool bad = std::abs(r.left - t.left) > 4 || std::abs(r.top - t.top) > 4 ||
                   std::abs(r.right - t.right) > 4 || std::abs(r.bottom - t.bottom) > 4;
        if (!bad) { it.verifyAt = 0; continue; }
        {
            wchar_t cls[64] = L"";
            GetClassNameW(it.h, cls, 64);
            Wh_Log(L"Check (%d) [%s]: expected %ldx%ld at (%ld,%ld), actual %ldx%ld at (%ld,%ld)%s",
                   it.verifyTries + 1, cls, t.right - t.left, t.bottom - t.top, t.left, t.top,
                   r.right - r.left, r.bottom - r.top, r.left, r.top,
                   IsZoomed(it.h) ? L" [maximized window]" : L"");
        }
        // o app não aceitou: aprende o tamanho mínimo dele e refaz o layout respeitando-o
        // só aprende o mínimo se a janela ficou NO lugar esperado (senão foi movida/restaurada pelo usuário ou pelo app)
        bool samePos = std::abs(r.left - t.left) <= 2 && std::abs(r.top - t.top) <= 2;
        // (na faixa contínua a largura não é aprendida: apps lentos, como a Store, ainda estão diminuindo quando a
        // conferência olha, e o "mínimo" aprendido deixava uma coluna larga demais e um vão na tela)
        const bool learnW = !(g_stripCont && it.strip);
        if (samePos && it.learned < 2 && it.verifyTries >= 1 &&
            ((learnW && r.right - r.left > (t.right - t.left) + 2) || r.bottom - r.top > (t.bottom - t.top) + 2)) {
            it.learned++;
            ScaleMinsToDpi(it);
            if (learnW) it.lW = std::max<LONG>(it.lW, (r.right - r.left > (t.right - t.left) + 2) ? r.right - r.left : 0);
            it.lH = std::max<LONG>(it.lH, (r.bottom - r.top > (t.bottom - t.top) + 2) ? r.bottom - r.top : 0);
            it.verifyAt = 0;
            relayout = true;
            continue;
        }
        if (it.verifyTries >= 8) {
            it.verifyAt = 0;
            // nem a posição foi aceita (ex.: app rodando como administrador): solta a janela da grade
            if (!samePos) {
                it.floating = true;
                Wh_Log(L"Window refuses to be placed: it floats now (use the rearrange shortcut to try again)");
                relayout = true;
            }
            continue;
        }
        it.verifyTries++;
        // sempre assíncrono: uma chamada síncrona a um app ocupado ou travado bloquearia a thread do mod
        // inteira (e com ela os atalhos); apps que não respondem são simplesmente ignorados
        if (!IsHungAppWindow(it.h))
            SetWindowPos(it.h, nullptr, t.left, t.top, t.right - t.left, t.bottom - t.top, flags);
        it.verifyAt = now + 80 + 120 * it.verifyTries;  // reaplica com intervalos crescentes
        pending = true;
    }
    if (relayout) {
        for (auto& it : g_items) it.to = RECT{0, 0, 0, 0};
        Retile();
        pending = true;
    }
    return pending;
}

static bool AnyAnimating() {
    for (auto& it : g_items)
        if (it.anim) return true;
    return false;
}

static bool OnAdd(HWND h);

// Janela da faixa que saiu do lugar sem ser arrastada pelo usuário (o Windows a mandou para outro monitor ao
// religar um monitor, o app se reposicionou, Win+Shift+Seta...): agenda a volta dela para a coluna.
static void ScheduleRetile(HWND h, ULONGLONG ms);

static void CheckStripDrift(HWND h) {
    if (!StripActive() || g_canvasBusy || h == g_dragHwnd) return;
    int i = FindItem(h);
    if (i < 0) return;
    const Item& it = g_items[i];
    if (!it.strip || it.floating || it.anim || !it.hasStripOuter || IsZoomed(h) || IsIconic(h)) return;
    if (g_retileAt) return;  // já há uma reorganização a caminho
    RECT r;
    if (!GetWindowRect(h, &r)) return;
    RECT exp = StripScreenRectFor(it, it.stripOuter, g_canvasOffset);
    if (std::abs(r.left - exp.left) > 8 || std::abs(r.top - exp.top) > 8) {
        // freio: se a mesma janela continua "fora do lugar" depois de colocada (algo a puxa de volta), para de
        // brigar com ela por um tempo, em vez de mover as janelas sem parar
        static std::unordered_map<HWND, std::pair<ULONGLONG, int>> s_drift;
        const ULONGLONG now = GetTickCount64();
        auto& d = s_drift[h];
        if (now - d.first > 3000) d = {now, 0};
        if (++d.second > 3) {
            if (d.second == 4)
                Wh_Log(L"Row: window still out of place at (%ld,%ld), expected (%ld,%ld): not correcting it for 3 s",
                       (long)r.left, (long)r.top, (long)exp.left, (long)exp.top);
            return;
        }
        Wh_Log(L"Row: window out of place at (%ld,%ld), expected (%ld,%ld): putting it back in its column",
               (long)r.left, (long)r.top, (long)exp.left, (long)exp.top);
        ScheduleRetile(h, 400);
    }
}

// Detecta uma janela que mudou entre maximizada e normal e refaz a grade.
// Chamada a partir de EVENT_OBJECT_LOCATIONCHANGE (que também informa maximizar/restaurar).
// Faixa contínua: uma janela maximizada (de qualquer jeito, de qualquer lugar da fila) sai de onde estava (as
// outras fecham o espaço) e vai para o fim da fila, numa coluna da largura da tela; a visão vai até ela. Lá ela
// é a última da fila e acompanha a visão (diminui quando você volta, cresce quando chega nela).
static void StripMaximizeToEnd(Item& it) {
    MONITORINFO mi{sizeof(mi)};
    GetMonitorInfoW(PrimaryMon(), &mi);
    g_scale = MonScale(PrimaryMon());
    StripDetach(it);
    it.pos = StripPosAfterAll(&it);
    it.colW = (mi.rcWork.right - mi.rcWork.left) - 2 * Px(g_cfg.padding);
    it.maxCol = true;
    it.zoomed = false;
    for (auto& o : g_items) o.to = RECT{0, 0, 0, 0};
    g_stripReveal = it.h;
    Wh_Log(L"Window maximized: it goes to the end of the row, in a column as wide as the screen");
}

static void CheckZoom(HWND h) {
    int i = FindItem(h);
    if (i < 0) return;
    Item& it = g_items[i];
    bool z = IsZoomed(h) != 0;
    if (z == it.zoomed) return;
    if (z && it.strip && StripActive() && !it.floating && g_stripCont) {
        // faixa contínua: maximizar (botão, duplo clique, Win+↑ ...) = ir para o fim da fila
        ShowWindowAsync(h, SW_RESTORE);
        StripMaximizeToEnd(it);
    } else if (z && it.strip && StripActive() && !it.floating) {
        // maximizar = a janela ganha um trecho só dela, logo depois do trecho em que estava
        ShowWindowAsync(h, SW_RESTORE);
        int others = 0;
        for (auto& o : g_items)
            if (o.strip && !o.floating && o.h != h && o.seg == it.seg) others++;
        if (others > 0) {
            const int sg = it.seg;
            for (auto& o : g_items)
                if (o.strip && o.seg > sg) o.seg++;
            if ((int)g_segLayout.size() > sg + 1) g_segLayout.insert(g_segLayout.begin() + sg + 1, -1);
            it.seg = sg + 1;
            ResetWeights();
            Wh_Log(L"Window maximized: it got segment %d", it.seg);
        }
        g_stripReveal = h;
    }
    it.zoomed = z;
    it.to = RECT{0, 0, 0, 0};
    if (z) {
        // passou a maximizada: sai da grade; cancela o que estava pendente para ela
        it.anim = false;
        it.verifyAt = 0;
    }
    Retile();
    if (h == g_borderHwnd && UseOverlay()) DrawOverlay(h);  // esconde/mostra a borda desenhada
}

// processa janelas novas que já "assentaram" (título/estilo definidos)
static void ProcessPending() {
    ULONGLONG now = GetTickCount64();
    for (size_t i = 0; i < g_pending.size();) {
        if (g_pending[i].second <= now) {
            Pend p = g_pending[i];
            g_pending.erase(g_pending.begin() + i);
            // janela escondida por outro mod ainda sem título/estilo: tenta de novo em breve
            g_addFromOpen = true;  // janela que acabou de aparecer: pode ir para o monitor escolhido em "Janelas novas abrem"
            const bool added = OnAdd(p.first);
            g_addFromOpen = false;
            if (!added && p.tries < 6 && g_cfg.launchSync && IsWindow(p.first) && AppCloaked(p.first)) {
                p.tries++;
                p.second = GetTickCount64() + 30;
                g_pending.push_back(p);
            }
        } else {
            i++;
        }
    }
}

// ---------------------------------------------------------------------------
// Eventos
// ---------------------------------------------------------------------------

// Ordem das janelas na grade: cada janela tem um 'seq' e g_items fica sempre ordenada por ele.
// Ao trocar de área de trabalho virtual o Windows esconde (cloak) as janelas da outra área; elas saem da grade
// e, na volta, reentram juntas. Guardamos o 'seq' (e se estavam soltas) para que voltem na mesma ordem e
// no mesmo lugar, sem repetir a animação de entrada.
struct VDeskMem { HWND h; long seq; bool floating; };
static std::vector<VDeskMem> g_vdesk;

static void RememberVDesk(HWND h) {
    DWORD c = 0;
    if (FAILED(DwmGetWindowAttribute(h, DWMWA_CLOAKED, &c, sizeof(c))) || !(c & 2)) return;  // 2 = DWM_CLOAKED_SHELL (outra área de trabalho)
    int i = FindItem(h);
    if (i < 0) return;
    g_vdesk.erase(std::remove_if(g_vdesk.begin(), g_vdesk.end(), [&](const VDeskMem& e) { return e.h == h || !IsWindow(e.h); }), g_vdesk.end());
    g_vdesk.push_back({h, g_items[i].seq, g_items[i].floating});
}

static void ResetWeights() {
    for (auto& it : g_items) it.wx = it.wy = 1.0;
    g_mainFrac = 0;
}

// Monitor em que uma janela nova deve abrir ("Janelas novas abrem" em Grade); nullptr = onde o app a abriu.
static HMONITOR NewWindowMon() {
    const std::wstring nw = GetStr(L"grid.newWindows");
    if (nw == L"primary") return PrimaryMon();
    if (nw == L"mouse") {
        POINT pt;
        if (GetCursorPos(&pt)) return MonitorFromPoint(pt, MONITOR_DEFAULTTONEAREST);
    }
    return nullptr;
}

// Leva uma janela que acabou de abrir para o meio da área útil de outro monitor (antes da animação de entrada).
static void MoveToMonitor(HWND h, HMONITOR mon, RECT* cur) {
    MONITORINFO mi{sizeof(mi)};
    if (!GetMonitorInfoW(mon, &mi)) return;
    const RECT& w = mi.rcWork;
    LONG ww = std::min<LONG>(cur->right - cur->left, w.right - w.left);
    LONG hh = std::min<LONG>(cur->bottom - cur->top, w.bottom - w.top);
    RECT to{w.left + ((w.right - w.left) - ww) / 2, w.top + ((w.bottom - w.top) - hh) / 2, 0, 0};
    to.right = to.left + ww;
    to.bottom = to.top + hh;
    // async, and never on a hung window: a busy app must not hold up the grid's thread
    if (!IsHungAppWindow(h))
        SetWindowPos(h, nullptr, to.left, to.top, ww, hh, SWP_NOZORDER | SWP_NOACTIVATE | SWP_NOOWNERZORDER | SWP_ASYNCWINDOWPOS);
    *cur = to;
}

static bool OnAdd(HWND h) {
    if (FindItem(h) >= 0) return true;
    bool ac = g_cfg.launchSync && AppCloaked(h);
    if (!IsManageable(h, ac)) return false;
    Item it;
    it.h = h;
    it.snap = ac;
    it.fresh = !ac;
    {
        wchar_t cls[64] = L"", ttl[48] = L"";
        GetClassNameW(h, cls, 64);
        GetWindowTextW(h, ttl, 48);
        Wh_Log(L"New window [%s] \"%s\": hidden by another mod=%d (%s)", cls, ttl, (int)ac,
               ac ? L"goes straight to its slot" : L"animated entrance");
    }
    it.mon = EntryMon(h);
    GetWindowRect(h, &it.cur);
    {
        // janela realmente nova (não restaurada, não de volta de outra área de trabalho virtual)
        bool known = g_stripMinSeg.count(h) > 0;
        for (const auto& e : g_minimized) known = known || e.h == h;
        for (const auto& v : g_vdesk) known = known || v.h == h;
        HMONITOR want = g_addFromOpen && !known && !IsZoomed(h) ? NewWindowMon() : nullptr;
        if (want && want != it.mon) {
            MoveToMonitor(h, want, &it.cur);
            it.mon = want;
            Wh_Log(L"New window moved to the monitor chosen in 'New windows open'");
        }
    }
    it.to = it.cur;
    if (g_cfg.smallWin > 0 && !IsZoomed(h)) {
        // a small window (a file-sharing popup, a picker, a mini player) floats instead of joining the grid; only
        // windows that are really new, not ones coming back from minimized or another virtual desktop
        bool known = false;
        for (const auto& e : g_minimized) known = known || e.h == h;
        for (const auto& v : g_vdesk) known = known || v.h == h;
        RECT f{};
        if (!known && SUCCEEDED(DwmGetWindowAttribute(h, DWMWA_EXTENDED_FRAME_BOUNDS, &f, sizeof(f)))) {
            const double sc = MonScale(it.mon);
            const int w = (int)((f.right - f.left) / sc), hh = (int)((f.bottom - f.top) / sc);
            if (w < g_cfg.smallWin || hh < g_cfg.smallWin) {
                it.floating = true;
                it.fresh = false;
                it.snap = false;
                Wh_Log(L"Small window (%dx%d, less than %d px): it floats", w, hh, g_cfg.smallWin);
            }
        }
    }
    if (IsZoomed(h)) {
        // janela que volta/entra maximizada: devolve ao modo normal para ela assumir a grade
        // (com "manter maximizadas" ligado, ela fica como está, fora da grade, até deixar de estar maximizada)
        it.zoomed = true;
        it.fresh = false;
        it.snap = false;
        if (!g_cfg.keepMaximized) ShowWindowAsync(h, SW_RESTORE);
    }
    it.seq = ++g_seqNext;
    if (StripActive() && it.mon == PrimaryMon()) {
        it.strip = true;
        g_stripMinSeg.erase(h);
        it.seg = ViewSeg();  // nova ou restaurada: entra no trecho que está à vista
        if (g_stripCont && !it.floating) {  // (a small floating window doesn't take a place in the row)
            bool restored = false;
            for (const auto& e : g_minimized) restored = restored || e.h == h;
            Item* a = restored ? StripRestoreAnchor(h) : nullptr;
            if (a) {
                // restaurada: volta como coluna nova logo depois da última janela à vista (onde o genie a levou)
                it.pos = a->pos + 0.5;
                it.stacked = false;
                it.stackSet = true;
            } else {
                it.pos = StripPosEnd(nullptr);  // nova: entra no fim da fila
            }
            g_stripReveal = h;  // e a visão vai até ela
            for (auto& o : g_items) o.extraW = 0;  // a coluna que esperava volta à largura dela
        }
    }
    for (size_t k = 0; k < g_vdesk.size(); k++) {
        if (g_vdesk[k].h != h) continue;
        // voltou de outra área de trabalho virtual: retoma o lugar na ordem e o estado de solta, sem animar a entrada
        it.seq = g_vdesk[k].seq;
        it.floating = g_vdesk[k].floating;
        it.fresh = false;
        it.snap = false;
        g_vdesk.erase(g_vdesk.begin() + k);
        break;
    }
    ResetWeights();
    for (size_t i = 0; i < g_minimized.size();)
        if (g_minimized[i].h == h) g_minimized.erase(g_minimized.begin() + i);
        else i++;
    g_items.insert(std::upper_bound(g_items.begin(), g_items.end(), it.seq, [](long v, const Item& x) { return v < x.seq; }), it);
    Retile();
    if (GetForegroundWindow() == h) UpdateBorder(h);
    return true;
}

static void OnRemove(HWND h) {
    for (size_t i = 0; i < g_pending.size();)
        if (g_pending[i].first == h) g_pending.erase(g_pending.begin() + i);
        else i++;

    int i = FindItem(h);
    if (i < 0) {
        // janela fora da grade com a borda (minimizada, escondida, fechada): a borda sai junto
        if (g_borderHwnd == h) {
            SetBorder(h, false);
            g_borderHwnd = nullptr;
            if (g_ov) HideOverlay();
        }
        return;
    }
    // saiu da grade por ter sido minimizada: lembra onde ela vai entrar ao voltar (ver UpdateMinimizedPlacements)
    // (o genie esconde a janela com "cloak" ANTES de minimizá-la de verdade, então o evento de remoção chega
    // com a janela ainda não minimizada: por isso basta a janela existir, e a posição só é gravada quando ela já estiver minimizada)
    if (!g_items[i].floating && IsWindow(h)) {
        bool have = false;
        for (auto& e : g_minimized) if (e.h == h) have = true;
        if (!have)
            g_minimized.push_back(MinEntry{h, g_items[i].mon, std::max(g_items[i].minW, g_items[i].lW), std::max(g_items[i].minH, g_items[i].lH), g_items[i].lastInset, RECT{0, 0, 0, 0}});
    }
    // the window leaves the grid: give back everything the mod changed on it (focus border, corner preference)
    if (g_borderHwnd == h) {
        SetBorder(h, false);
        g_borderHwnd = nullptr;
        if (g_ov) HideOverlay();
    }
    {
        Item& gone = g_items[i];
        if (gone.cornerApplied >= 0 && gone.cornerApplied != gone.origCorner) {
            DWORD v = (DWORD)gone.origCorner;
            DwmSetWindowAttribute(h, 33, &v, sizeof(v));
        }
    }
    if (g_dragHwnd == h) g_dragHwnd = nullptr;
    if (g_items[i].strip && IsWindow(h)) g_stripMinSeg[h] = g_items[i].seg;
    g_items.erase(g_items.begin() + i);
    ResetWeights();
    Retile();
}

// Troca duas janelas de posição na lista SEM carregar o estado de animação junto:
// cada janela recomeça a animação a partir de onde ela está de fato na tela.
static void SwapItems(size_t i, size_t j) {
    std::swap(g_items[i], g_items[j]);
    std::swap(g_items[i].seq, g_items[j].seq);  // o 'seq' acompanha a posição na grade, não a janela
    if (g_items[i].strip && g_items[j].strip) {
        // na faixa, a coluna e a largura também ficam com a posição
        std::swap(g_items[i].seg, g_items[j].seg);
        std::swap(g_items[i].pos, g_items[j].pos);
    }
    for (size_t k : {i, j}) {
        Item& it = g_items[k];
        GetWindowRect(it.h, &it.cur);
        it.anim = false;
        it.to = RECT{0, 0, 0, 0};
    }
}

static RECT g_dragStart{};
static bool g_retileResetAll = false;  // o próximo "retile" agendado recalcula o destino de todas as janelas
static bool g_dragEdge = false;  // o arrasto começou na borda da janela (redimensionar) e não na barra de título (mover)
static HWND g_retileHwnd = nullptr;

// Depois de soltar uma janela, espera um instante antes de reorganizar: o Windows pode ainda estar
// aplicando o "snap" de borda (meia tela/maximizar) e sobrescreveria a posição que o mod acabou de pedir.
static void ScheduleRetile(HWND h, ULONGLONG ms) {
    g_retileHwnd = h;
    g_retileAt = GetTickCount64() + ms;
}

static void RunScheduledRetile() {
    if (!g_retileAt || GetTickCount64() < g_retileAt) return;
    g_retileAt = 0;
    HWND h = g_retileHwnd;
    g_retileHwnd = nullptr;
    int i = FindItem(h);
    if (i >= 0) {
        Item& it = g_items[i];
        if (IsZoomed(h) && !g_cfg.keepMaximized) {
            // o arrasto até a borda de cima maximizou a janela: devolve ao modo normal para ela voltar à grade
            Wh_Log(L"A drag maximized the window: restoring it so it goes back to the grid");
            ShowWindowAsync(h, SW_RESTORE);
            it.zoomed = false;
            if (it.strip && StripActive() && !it.floating && g_stripCont) StripMaximizeToEnd(it);  // vai para o fim
            g_retileAt = GetTickCount64() + 150;
            g_retileHwnd = h;
            return;
        }
        it.anim = false;
        GetWindowRect(h, &it.cur);
        it.to = RECT{0, 0, 0, 0};
    }
    if (g_retileResetAll) {
        g_retileResetAll = false;
        for (auto& o : g_items) o.to = RECT{0, 0, 0, 0};
    }
    Retile();
}

static void LiveBegin(HWND h, const RECT& start, bool native);

static void OnMoveStart(HWND h) {
    int i = FindItem(h);
    if (i >= 0) {
        GetWindowRect(h, &g_dragStart);
        {
            POINT c{};
            GetCursorPos(&c);
            RECT in = FrameInset(h);
            RECT vis{g_dragStart.left + in.left, g_dragStart.top + in.top, g_dragStart.right - in.right, g_dragStart.bottom - in.bottom};
            const LONG e = 12;
            g_dragEdge = c.x <= vis.left + e || c.x >= vis.right - e || c.y >= vis.bottom - e || c.y <= vis.top + 5;
        }
        {
            wchar_t cls[64] = L"", ttl[48] = L"";
            GetClassNameW(h, cls, 64);
            GetWindowTextW(h, ttl, 48);
            Wh_Log(L"Drag started [%s] \"%s\" (%s) at (%ld,%ld) %ldx%ld%s", cls, ttl, g_dragEdge ? L"by the edge" : L"by the middle", (long)g_dragStart.left, (long)g_dragStart.top,
                   (long)(g_dragStart.right - g_dragStart.left), (long)(g_dragStart.bottom - g_dragStart.top),
                   g_items[i].floating ? L" [floating]" : L"");
        }
        g_items[i].anim = false;
        g_dragHwnd = h;
        // arrasto pela borda de uma janela da grade: as vizinhas acompanham enquanto ela muda de tamanho
        // (na faixa contínua as vizinhas não mudam de tamanho: a coluna só fica mais larga ou estreita)
        if (g_dragEdge && !g_items[i].floating && !(g_stripCont && g_items[i].strip)) LiveBegin(h, g_dragStart, true);
    }
}

// O usuário puxou a borda de uma janela organizada: transforma o novo tamanho em proporções
// (pesos) para que o grid se ajuste, em vez de desfazer o redimensionamento.
static bool ApplyResize(size_t i, const RECT& now) {
    const RECT st = g_dragStart;
    const LONG thr = 6;
    LONG dL = now.left - st.left, dR = now.right - st.right, dT = now.top - st.top, dB = now.bottom - st.bottom;
    if (std::abs((now.right - now.left) - (st.right - st.left)) <= thr &&
        std::abs((now.bottom - now.top) - (st.bottom - st.top)) <= thr)
        return false;  // só mudou de lugar

    Item& me = g_items[i];
    if (me.to.right <= me.to.left) return false;
    const bool inSeg = me.strip && StripActive();  // na área sem fim, só contam as janelas do mesmo trecho
    std::vector<size_t> idx;
    for (size_t j = 0; j < g_items.size(); j++)
        if (!g_items[j].floating && !IsZoomed(g_items[j].h) && !IsIconic(g_items[j].h) && g_items[j].mon == me.mon &&
            g_items[j].to.right > g_items[j].to.left &&
            (!inSeg || (g_items[j].strip && g_items[j].seg == me.seg)))
            idx.push_back(j);
    if (idx.size() < 2) return true;

    int layout = inSeg ? SegLayout(me.seg) : (g_layoutRt >= 0 ? g_layoutRt : g_cfg.layout);
    bool master = (layout == 4 || layout == 5) && idx.size() >= 2;
    size_t mainIdx = master ? idx[0] : (size_t)-1;
    g_scale = MonScale(me.mon);
    int gap = Px(g_cfg.gap);
    RECT bb{LONG_MAX, LONG_MAX, LONG_MIN, LONG_MIN};
    for (size_t j : idx) {
        bb.left = std::min(bb.left, g_items[j].to.left); bb.top = std::min(bb.top, g_items[j].to.top);
        bb.right = std::max(bb.right, g_items[j].to.right); bb.bottom = std::max(bb.bottom, g_items[j].to.bottom);
    }
    // as janelas têm bordas invisíveis (a área de destino 'to' as inclui); vizinhança e alinhamento
    // precisam ser medidos na área visível, onde o espaço entre janelas é exatamente o 'gap'
    auto vis = [&](size_t j) {
        RECT r = g_items[j].to;
        const RECT& in = g_items[j].lastInset;
        r.left += in.left; r.top += in.top; r.right -= in.right; r.bottom -= in.bottom;
        return r;
    };
    const RECT t = vis(i);
    auto closeTo = [](LONG a, LONG b, LONG tol) { return std::abs(a - b) <= tol; };
    auto overlapV = [](const RECT& a, const RECT& b) { return std::min(a.bottom, b.bottom) - std::max(a.top, b.top) > 0; };
    auto overlapH = [](const RECT& a, const RECT& b) { return std::min(a.right, b.right) - std::max(a.left, b.left) > 0; };

    // pesos de partida = tamanhos atuais em pixels (assim só o que foi arrastado muda)
    for (size_t j : idx) {
        g_items[j].wx = (double)(g_items[j].to.right - g_items[j].to.left);
        g_items[j].wy = (double)(g_items[j].to.bottom - g_items[j].to.top);
    }
    const double kMin = 80.0;

    // --- horizontal ---
    auto horiz = [&](LONG delta, bool rightEdge) {
        if (std::abs(delta) <= thr) return;
        if (master && layout == 4) {
            double W = (double)(bb.right - bb.left) - gap;
            if (i == mainIdx && rightEdge) g_mainFrac = ((double)(now.right - bb.left)) / W;
            else if (i != mainIdx && !rightEdge) g_mainFrac = ((double)(now.left - gap - bb.left)) / W;
            if (i == mainIdx || !rightEdge) return;
        }
        for (size_t j : idx) {
            if (j == i) continue;
            const RECT r = vis(j);
            bool adj = rightEdge ? closeTo(r.left, t.right + gap, 8) : closeTo(r.right + gap, t.left, 8);
            if (!adj || !overlapV(r, t)) continue;
            if (master && layout == 4 && (j == mainIdx || i == mainIdx)) continue;
            double d = (double)delta * (rightEdge ? 1 : -1);
            // a largura é da coluna inteira: todas as janelas empilhadas nela mudam juntas
            for (size_t q : idx) {
                if (closeTo(vis(q).left, t.left, 4)) g_items[q].wx = std::max(kMin, g_items[q].wx + d);
                else if (closeTo(vis(q).left, r.left, 4)) g_items[q].wx = std::max(kMin, g_items[q].wx - d);
            }
        }
    };
    horiz(dR, true);
    horiz(dL, false);

    // --- vertical ---
    auto vert = [&](LONG delta, bool bottomEdge) {
        if (std::abs(delta) <= thr) return;
        if (master && layout == 5) {
            double H = (double)(bb.bottom - bb.top) - gap;
            if (i == mainIdx && bottomEdge) g_mainFrac = ((double)(now.bottom - bb.top)) / H;
            else if (i != mainIdx && !bottomEdge) g_mainFrac = ((double)(now.top - gap - bb.top)) / H;
            if (i == mainIdx || !bottomEdge) return;
        }
        // vizinha = a janela logo abaixo/acima (na mesma coluna); só as duas trocam altura
        size_t nb = (size_t)-1;
        for (size_t j : idx) {
            if (j == i) continue;
            const RECT r = vis(j);
            if (!overlapH(r, t)) continue;
            if (bottomEdge ? closeTo(r.top, t.bottom + gap, 8) : closeTo(r.bottom + gap, t.top, 8)) { nb = j; break; }
        }
        if (nb == (size_t)-1) {
            // layout de linhas (itens lado a lado): cai no comportamento por linha
            std::vector<size_t> mine, other;
            for (size_t j : idx) {
                const RECT r = vis(j);
                if (closeTo(r.top, t.top, 4)) mine.push_back(j);
                else if (bottomEdge && closeTo(r.top, t.bottom + gap, 8)) other.push_back(j);
                else if (!bottomEdge && closeTo(r.bottom + gap, t.top, 8)) other.push_back(j);
            }
            if (other.empty()) return;
            double d2 = (double)delta * (bottomEdge ? 1 : -1);
            for (size_t j : mine) g_items[j].wy = std::max(kMin, g_items[j].wy + d2);
            for (size_t j : other) g_items[j].wy = std::max(kMin, g_items[j].wy - d2);
            return;
        }
        if (master && layout == 5 && nb == mainIdx) return;
        double d = (double)delta * (bottomEdge ? 1 : -1);
        g_items[i].wy = std::max(kMin, g_items[i].wy + d);
        g_items[nb].wy = std::max(kMin, g_items[nb].wy - d);
    };
    vert(dB, true);
    vert(dT, false);
    return true;
}

// ---------------------------------------------------------------------------
// Redimensionamento ao vivo
// ---------------------------------------------------------------------------
// Enquanto uma janela da grade muda de tamanho (pela borda ou com Alt + botão direito), as outras são
// reposicionadas na hora para ceder ou ocupar o espaço, em vez de só se ajustarem quando o botão é solto.
//
// Apps demoram tempos diferentes para se redesenhar (o Explorador de Arquivos e os apps da Microsoft Store
// são bem mais lentos que os outros). Mandar posições novas sem esperar deixa o app lento cada vez mais
// para trás e abre buracos entre as janelas. Por isso a grade avança em passos:
//   1. as janelas que crescem recebem a posição nova;
//   2. quando elas chegam lá (ou passa um tempo-limite), as que diminuem recebem a delas;
//   3. só então começa o passo seguinte, já com a posição mais recente do cursor.
// Assim todas andam no ritmo da mais lenta, e no meio de um passo as janelas se sobrepõem um pouco em vez
// de deixar um vão.

struct LiveResize {
    bool active = false;
    bool native = false;  // true = arrasto pela borda (o Windows move a própria janela); false = Alt + botão direito
    HWND h = nullptr;     // janela sendo redimensionada
    RECT start{};         // retângulo dela no início
    RECT lastNow{};       // último retângulo dela visto (arrasto pela borda)
    // A grade como estava no início. A cada passo os pesos são recalculados a partir dela (e não do passo
    // anterior), então o resultado depende só do tamanho atual da janela arrastada.
    struct Base { HWND h; RECT to; double wx, wy; };
    std::vector<Base> base;
    double baseMainFrac = 0;
    struct Want { HWND h; RECT r; };
    std::vector<Want> want;     // onde cada janela deve ficar agora
    std::vector<Want> later;    // as que diminuem neste passo: enviadas depois que as que crescem chegarem
    std::vector<HWND> waiting;  // janelas cuja chegada estamos esperando
    int phase = 0;              // 0 = livre, 1 = esperando as que crescem, 2 = esperando as que diminuem
    double sentAt = 0;
};
static LiveResize g_live;

static void LiveBegin(HWND h, const RECT& start, bool native) {
    LiveResize& L = g_live;
    if (native && L.active) return;  // um redimensionamento com Alt + botão direito já está em curso
    L = LiveResize{};
    L.active = true;
    L.native = native;
    L.h = h;
    L.start = start;
    L.lastNow = start;
    for (auto& o : g_items) {
        o.anim = false;
        o.applied = RECT{0, 0, 0, 0};
        L.base.push_back({o.h, o.to, o.wx, o.wy});
    }
    L.baseMainFrac = g_mainFrac;
}

static void LiveEnd() { g_live = LiveResize{}; }

// Devolve a grade ao estado do início (destinos e pesos). Retorna false se alguma janela entrou ou saiu da
// grade nesse meio tempo: o estado guardado não vale mais.
static bool LiveRestoreBase() {
    LiveResize& L = g_live;
    if (L.base.size() != g_items.size()) return false;
    for (const auto& b : L.base) {
        int k = FindItem(b.h);
        if (k < 0) return false;
        g_items[k].to = b.to;
        g_items[k].wx = b.wx;
        g_items[k].wy = b.wy;
    }
    g_mainFrac = L.baseMainFrac;
    return true;
}

// Recalcula onde cada janela do monitor deve ficar para o tamanho atual (now) da janela arrastada.
// Retorna false se a grade mudou e o redimensionamento ao vivo deve ser encerrado.
static bool LiveCompute(const RECT& now) {
    LiveResize& L = g_live;
    int i = FindItem(L.h);
    if (i < 0 || !LiveRestoreBase()) return false;
    g_dragStart = L.start;
    if (!ApplyResize((size_t)i, now)) LiveRestoreBase();  // mudança pequena demais: fica como no início
    L.want.clear();
    HMONITOR m = g_items[i].mon;
    MONITORINFO mi{sizeof(mi)};
    if (g_monocle || !GetMonitorInfoW(m, &mi)) return true;
    const bool inSeg = g_items[i].strip && StripActive();
    const int seg = g_items[i].seg;
    std::vector<Item*> list;
    for (auto& it : g_items)
        if (!it.floating && !IsZoomed(it.h) && !IsIconic(it.h) && it.mon == m &&
            (!inSeg || (it.strip && it.seg == seg)))
            list.push_back(&it);
    g_scale = MonScale(m);
    std::vector<SIZE> mins;
    std::vector<std::pair<double, double>> wts;
    for (auto* it : list) {
        mins.push_back(SlotMin(*it));
        wts.push_back({it->wx, it->wy});
    }
    std::vector<RECT> slots;
    if (inSeg) {
        // o trecho na tela: a área do monitor deslocada pelo trecho e pela visão
        RECT a = SegArea(UsableArea(m, mi), seg, SegWidthOf(mi));
        OffsetRect(&a, -g_canvasOffset, 0);
        slots = ComputeSlotsEx((int)list.size(), a, mins, SegLayout(seg), true, nullptr, &wts);
    } else {
        slots = ComputeSlots((int)list.size(), UsableArea(m, mi), mins, &wts);
    }
    for (size_t k = 0; k < list.size() && k < slots.size(); k++) {
        if (L.native && list[k]->h == L.h) continue;  // no arrasto pela borda, o Windows é quem move a janela
        const RECT& in = list[k]->lastInset;
        L.want.push_back({list[k]->h, RECT{slots[k].left - in.left, slots[k].top - in.top, slots[k].right + in.right, slots[k].bottom + in.bottom}});
    }
    return true;
}

static void LiveSend(const LiveResize::Want& w) {
    int k = FindItem(w.h);
    if (k < 0) return;
    Item& it = g_items[k];
    it.anim = false;
    it.verifyAt = 0;
    it.applied = w.r;
    it.cur = w.r;
    g_live.waiting.push_back(w.h);
    if (IsHungAppWindow(w.h)) return;
    SetWindowPos(w.h, nullptr, w.r.left, w.r.top, w.r.right - w.r.left, w.r.bottom - w.r.top,
                 SWP_NOZORDER | SWP_NOACTIVATE | SWP_NOOWNERZORDER | SWP_ASYNCWINDOWPOS);
}

// As janelas do passo atual já chegaram onde foram mandadas? (ou passou o tempo-limite)
static bool LiveSettled() {
    LiveResize& L = g_live;
    if (NowMs() - L.sentAt > 120.0) return true;  // app que não responde ou que recusou o tamanho: segue em frente
    for (HWND h : L.waiting) {
        int k = FindItem(h);
        RECT r{};
        if (k < 0 || !GetWindowRect(h, &r)) continue;
        const RECT& a = g_items[k].applied;
        if (std::abs(r.left - a.left) > 2 || std::abs(r.top - a.top) > 2 || std::abs(r.right - a.right) > 2 ||
            std::abs(r.bottom - a.bottom) > 2)
            return false;
    }
    return true;
}

// Avança o redimensionamento ao vivo. Chamada a cada volta do laço da thread de trabalho.
static void LivePump() {
    LiveResize& L = g_live;
    if (!L.active) return;
    if (L.phase != 0) {
        if (!LiveSettled()) return;
        L.waiting.clear();
        if (L.phase == 1 && !L.later.empty()) {
            for (const auto& w : L.later) LiveSend(w);
            L.later.clear();
            L.phase = 2;
            L.sentAt = NowMs();
            return;
        }
        L.phase = 0;
    }
    // novo passo: primeiro as janelas que crescem, depois (na fase seguinte) as que diminuem
    std::vector<LiveResize::Want> grow;
    for (const auto& w : L.want) {
        int k = FindItem(w.h);
        if (k < 0) continue;
        RECT cur = g_items[k].applied;
        if (cur.right <= cur.left) GetWindowRect(w.h, &cur);
        if (EqualRect(&cur, &w.r)) continue;
        const LONGLONG areaNow = (LONGLONG)(cur.right - cur.left) * (cur.bottom - cur.top);
        const LONGLONG areaNew = (LONGLONG)(w.r.right - w.r.left) * (w.r.bottom - w.r.top);
        if (areaNew >= areaNow) grow.push_back(w);
        else L.later.push_back(w);
    }
    if (grow.empty() && L.later.empty()) return;
    if (grow.empty()) {
        for (const auto& w : L.later) LiveSend(w);
        L.later.clear();
        L.phase = 2;
    } else {
        for (const auto& w : grow) LiveSend(w);
        L.phase = 1;
    }
    L.sentAt = NowMs();
}

// Arrasto pela borda: acompanha o tamanho que o Windows está dando à janela e ajusta as vizinhas.
static void NativeLiveTick() {
    LiveResize& L = g_live;
    if (!L.active || !L.native) return;
    RECT r{};
    if (g_dragHwnd != L.h || !GetWindowRect(L.h, &r)) {
        LiveEnd();
        return;
    }
    if (!EqualRect(&r, &L.lastNow)) {
        L.lastNow = r;
        if (!LiveCompute(r)) {
            LiveEnd();
            return;
        }
    }
    LivePump();
}

static void OnMoveEnd(HWND h) {
    g_dragHwnd = nullptr;
    int i = FindItem(h);
    if (g_live.active && g_live.native) {
        // fim do arrasto pela borda com as vizinhas acompanhando: volta à grade do início para que o
        // cálculo final abaixo parta dela, e pede que todas as janelas sejam conferidas no fim
        const bool ok = LiveRestoreBase();
        LiveEnd();
        g_retileResetAll = true;
        if (!ok) {
            ScheduleRetile(h, 60);
            return;
        }
    }
    wchar_t cls[64] = L"", ttl[48] = L"";
    {
        GetClassNameW(h, cls, 64);
        GetWindowTextW(h, ttl, 48);
    }
    if (i < 0) {
        // janela que ainda não estava na grade (ex.: já existia ao carregar o mod, ou foi ignorada antes):
        // se ela é elegível agora, passa a fazer parte
        bool ok = GetAncestor(h, GA_ROOT) == h && IsManageable(h) && OnAdd(h);
        Wh_Log(L"Drag ended on a window outside the grid [%s] \"%s\": %s", cls, ttl, ok ? L"adopted by the grid" : L"not eligible (see 'Ignored' above)");
        return;
    }
    {
        HMONITOR nm = MonitorFromWindow(h, MONITOR_DEFAULTTONEAREST);
        if (nm != g_items[i].mon) {
            g_items[i].mon = nm;  // os mínimos em pixels são reconvertidos para a escala do novo monitor (ScaleMinsToDpi)
            if (nm != PrimaryMon()) g_items[i].strip = false;  // levada a outro monitor: sai da faixa
        }
    }
    RECT nowR{};
    GetWindowRect(h, &nowR);
    if (!g_dragEdge) {
        LONG dw = (nowR.right - nowR.left) - (g_dragStart.right - g_dragStart.left);
        LONG dh = (nowR.bottom - nowR.top) - (g_dragStart.bottom - g_dragStart.top);
        if (std::abs(dw) > 6 || std::abs(dh) > 6)
            Wh_Log(L"WARNING: the size changed during a move (%ldx%ld -> %ldx%ld): something else resized the window",
                   (long)(g_dragStart.right - g_dragStart.left), (long)(g_dragStart.bottom - g_dragStart.top),
                   (long)(nowR.right - nowR.left), (long)(nowR.bottom - nowR.top));
    }
    auto logEnd = [&](const wchar_t* decisao) {
        Wh_Log(L"Drag ended [%s] \"%s\" at (%ld,%ld) %ldx%ld%s: %s", cls, ttl, (long)nowR.left, (long)nowR.top,
                   (long)(nowR.right - nowR.left), (long)(nowR.bottom - nowR.top), IsZoomed(h) ? L" [maximized]" : L"", decisao);
    };

    if (!g_items[i].floating && g_dragEdge && g_stripCont && g_items[i].strip) {
        // faixa contínua: a nova largura fica sendo a da coluna; as outras só andam para o lado
        StripResized(i, nowR);
        for (auto& it : g_items) it.to = RECT{0, 0, 0, 0};
        g_items[i].anim = false;
        g_items[i].cur = nowR;
        logEnd(L"column resized in the continuous row");
        ScheduleRetile(h, 60);
        return;
    }
    if (!g_items[i].floating && g_dragEdge) {
        if (ApplyResize((size_t)i, nowR)) {
            RECT st = g_dragStart;
            bool resized = std::abs((nowR.right - nowR.left) - (st.right - st.left)) > 6 ||
                           std::abs((nowR.bottom - nowR.top) - (st.bottom - st.top)) > 6;
            if (resized) {
                for (auto& it : g_items) it.to = RECT{0, 0, 0, 0};
                g_items[i].anim = false;
                g_items[i].cur = nowR;
                logEnd(L"resized: grid adjusted");
                ScheduleRetile(h, 60);
                return;
            }
        }
    }
    if (!g_items[i].floating) {
        // soltou com o cursor sobre outra janela organizada? troca de lugar
        POINT pt{};
        GetCursorPos(&pt);
        for (size_t j = 0; j < g_items.size(); j++) {
            if ((int)j == i || g_items[j].floating) continue;
            RECT vis = g_items[j].to;  // retângulo de destino da outra janela, sem as bordas invisíveis
            RECT in = FrameInset(g_items[j].h);
            vis.left += in.left; vis.top += in.top; vis.right -= in.right; vis.bottom -= in.bottom;
            if (PtInRect(&vis, pt)) {
                SwapItems((size_t)i, j);
                logEnd(L"swapped places with another window");
                ScheduleRetile(h, 60);
                return;
            }
        }
        logEnd(L"back to the layout");
    } else {
        logEnd(L"floating window: left out of the layout (Win+Ctrl+T or 'rearrange everything' brings it back)");
        return;
    }
    // padrão: volta ao layout animando a partir de onde foi solta
    ScheduleRetile(h, 120);
}

static void CALLBACK WinEventProc(HWINEVENTHOOK, DWORD ev, HWND hwnd, LONG idObj, LONG idChild, DWORD, DWORD) {
    if (idObj != OBJID_WINDOW || idChild != CHILDID_SELF || !hwnd) return;
    switch (ev) {
        case EVENT_OBJECT_SHOW:
        case EVENT_OBJECT_UNCLOAKED:
        case EVENT_SYSTEM_MINIMIZEEND:
            if (FindItem(hwnd) < 0) {
                // só janelas de nível superior sem dono interessam (evita a enxurrada de eventos de janelas filhas)
                if (GetAncestor(hwnd, GA_ROOT) != hwnd || (GetWindow(hwnd, GW_OWNER) && !g_cfg.ownedWindows)) break;
                // escondida por outro mod (genie): posiciona já; senão espera assentar
                ULONGLONG d = (g_cfg.launchSync && AppCloaked(hwnd)) ? 0 : 150;
                g_pending.push_back({hwnd, GetTickCount64() + d, 0});
            } else if (ev == EVENT_OBJECT_UNCLOAKED) {
                // fim da animação do outro mod: confere se a janela ficou onde deveria
                Item& it = g_items[FindItem(hwnd)];
                RECT r;
                if (!it.anim && !it.floating && GetWindowRect(hwnd, &r) &&
                    (std::abs(r.left - it.to.left) > 2 || std::abs(r.top - it.to.top) > 2 ||
                     std::abs(r.right - it.to.right) > 2 || std::abs(r.bottom - it.to.bottom) > 2)) {
                    it.to = RECT{0, 0, 0, 0};
                    Retile();
                }
            }
            break;
        case EVENT_SYSTEM_MINIMIZESTART:
            OnRemove(hwnd);
            UpdateMinimizedPlacements();  // a janela do genie chega aqui já removida da grade e agora minimizada
            break;
        case EVENT_OBJECT_DESTROY:
            g_stripMinSeg.erase(hwnd);
            for (size_t k = 0; k < g_minimized.size();)
                if (g_minimized[k].h == hwnd) g_minimized.erase(g_minimized.begin() + k);
                else k++;
            OnRemove(hwnd);
            break;
        case EVENT_OBJECT_CLOAKED:
            RememberVDesk(hwnd);
            OnRemove(hwnd);
            break;
        case EVENT_OBJECT_HIDE:
            OnRemove(hwnd);
            break;
        case EVENT_SYSTEM_FOREGROUND:
            UpdateBorder(hwnd);
            {
                int fi = FindItem(hwnd);
                if (fi >= 0 && g_items[fi].strip && !g_items[fi].floating) g_stripFocus = hwnd;
            }
            break;
        case EVENT_OBJECT_LOCATIONCHANGE:
            // a static drawn border follows its window from here; animated styles redraw on their tick
            if (hwnd == g_borderHwnd && g_cfg.borderStyle == 0 && UseOverlay()) DrawOverlay(hwnd);
            CheckZoom(hwnd);
            CheckStripDrift(hwnd);
            break;
        case EVENT_SYSTEM_MOVESIZESTART:
            OnMoveStart(hwnd);
            break;
        case EVENT_SYSTEM_MOVESIZEEND:
            OnMoveEnd(hwnd);
            break;
    }
}

// ---------------------------------------------------------------------------
// Atalhos
// ---------------------------------------------------------------------------

// Janela vizinha da i-ésima no lado pedido, procurada pela posição real na tela (mesmo monitor), qualquer
// que seja o layout. dir: 0 = cima, 1 = esquerda, 2 = direita, 3 = baixo. Retorna -1 se não houver.
static int FindNeighbor(int i, int dir) {
    if (i < 0 || g_items[i].floating) return -1;
    if (g_items[i].to.right <= g_items[i].to.left) return -1;  // ainda sem posição final calculada
    auto vis = [&](const Item& it) {
        RECT r = it.to;
        r.left += it.lastInset.left; r.top += it.lastInset.top;
        r.right -= it.lastInset.right; r.bottom -= it.lastInset.bottom;
        return r;
    };
    const RECT t = vis(g_items[i]);
    int best = -1;
    LONG bestGap = LONG_MAX, bestOv = 0;
    for (size_t j = 0; j < g_items.size(); j++) {
        if ((int)j == i) continue;
        const Item& o = g_items[j];
        if (o.floating || o.mon != g_items[i].mon || IsZoomed(o.h) || IsIconic(o.h) || o.to.right <= o.to.left) continue;
        const RECT r = vis(o);
        LONG ov, gap;
        if (dir == 0) {  // cima: sobreposta na horizontal e acima
            ov = std::min(r.right, t.right) - std::max(r.left, t.left);
            if (r.top >= t.top) continue;
            gap = t.top - r.bottom;
        } else if (dir == 1) {  // esquerda: sobreposta na vertical e à esquerda
            ov = std::min(r.bottom, t.bottom) - std::max(r.top, t.top);
            if (r.left >= t.left) continue;
            gap = t.left - r.right;
        } else if (dir == 2) {  // direita
            ov = std::min(r.bottom, t.bottom) - std::max(r.top, t.top);
            if (r.left <= t.left) continue;
            gap = r.left - t.right;
        } else {  // baixo: sobreposta na horizontal e abaixo
            ov = std::min(r.right, t.right) - std::max(r.left, t.left);
            if (r.top <= t.top) continue;
            gap = r.top - t.bottom;
        }
        if (ov <= 0 || gap < -4) continue;  // não é vizinha daquele lado (gap negativo = sobrepõe)
        if (gap < bestGap || (gap == bestGap && ov > bestOv)) { best = (int)j; bestGap = gap; bestOv = ov; }
    }
    return best;
}

// Move a janela em foco na direção da seta: troca de lugar com a janela vizinha naquele lado.
static void SwapFocusedDir(int dir) {
    int i = FindItem(GetForegroundWindow());
    int best = FindNeighbor(i, dir);
    if (best < 0) {
        Wh_Log(L"Move window shortcut (%s): no window on that side of the focused one",
               dir == 0 ? L"up" : dir == 1 ? L"left" : dir == 2 ? L"right" : L"down");
        return;
    }
    SwapItems((size_t)i, (size_t)best);
    Retile();
}

// ---------------------------------------------------------------------------
// Menu radial: mover a janela com o mouse
// ---------------------------------------------------------------------------
// Enquanto o botão do mouse escolhido fica pressionado sobre uma janela, um anel aparece no cursor. Mover o
// mouse para um lado escolhe a janela vizinha daquele lado (o espaço de destino é destacado na tela); soltar o
// botão troca as duas de lugar. Soltar sem sair do centro do anel devolve o clique ao app; Esc cancela.
// O gancho de mouse só avisa que o botão foi pressionado/solto; a posição do cursor é lida a cada quadro.

struct Radial {
    bool active = false;
    HWND target = nullptr;  // janela que será movida
    POINT origin{};         // onde o cursor estava quando o menu abriu (centro do anel)
    int dir = -1;           // direção escolhida (-1 = nenhuma)
    int nb = -1;            // índice da vizinha naquela direção (-1 = não há)
    double scale = 1.0;
    HWND ring = nullptr;
    HWND prev = nullptr;
    HDC dc = nullptr;
    HBITMAP bmp = nullptr;
    HGDIOBJ dcOrig = nullptr;  // the DC's own bitmap, put back before ours is deleted
    uint32_t* bits = nullptr;
    int size = 0;
    int drawnDir = -2;
    bool drawnOk = false;
    bool floatTarget = false;  // a janela sob o cursor está solta: o anel só oferece devolvê-la à grade
    bool canHold = true;       // segurar no centro solta/prende a janela (só na grade sem a área sem fim)
    double holdStart = 0;      // desde quando o cursor está parado no centro com o anel visível (0 = não está)
    double hold = 0;           // 0..1: quanto o centro já encheu
    bool armed = false;        // o centro encheu: soltar o botão agora solta a janela da grade (ou a devolve)
    int drawnHold = -1;
    bool shown = false;     // o anel já apareceu (ele espera um instante, para não piscar num clique rápido)
    double beganAt = 0;
    std::vector<uint32_t> back;  // tema vidro: o que estava na tela sob o anel quando ele abriu, já desfocado
    int backSize = 0;
};
static Radial g_radial;

// Cores do anel: as da borda da janela em foco (acompanhando o efeito dela) ou as escolhidas pelo usuário.
// A cor da seleção é também a do destaque sobre a janela que vai receber a que está sendo movida.
static COLORREF RadialSelColor() { return g_cfg.radialCustom ? g_cfg.radialSel : BorderColorNow(); }
static COLORREF RadialRingColor() { return g_cfg.radialCustom ? g_cfg.radialRing : RGB(255, 255, 255); }
static bool RadialColorsAnimated() { return !g_cfg.radialCustom && g_cfg.borderStyle != 0; }
// Medidas do anel. O furo do meio tem tamanho fixo; a espessura (do tema ou a escolhida) cresce para fora.
static double RadialHalf(double scale) {
    const int th = g_cfg.radialThickness > 0 ? g_cfg.radialThickness : (g_cfg.radialTheme >= 1 ? 20 : 10);
    return th * scale / 2.0;
}
static double RadialRad(double scale) { return 28.0 * scale + RadialHalf(scale); }  // raio do meio do anel
static int RadialSize(double scale) {
    // em volta do anel: a sombra / o disco de fundo; no vidro líquido, também a faixa de onde a borda puxa o fundo
    double margin = (g_cfg.radialTheme >= 1 ? 10.0 : 8.0) * scale;
    if (g_cfg.radialTheme == 2) margin = std::max(margin, RadialHalf(scale) * 0.85 + 4.0 * scale);
    return std::max(48, (int)std::lround(2.0 * (RadialRad(scale) + RadialHalf(scale) + margin)) + 2);
}

// Botão que abre o menu radial (opcional): 0 = desligado, 1 = botão do meio, 2 = Alt + botão esquerdo,
// 3 = Win + botão esquerdo, 4 = botão direito. Um gancho de mouse de baixo nível, numa thread própria, segura o clique e avisa
// a thread de trabalho; se nada for escolhido, o clique é devolvido ao app.
static int g_mouseMode = 0;
static bool g_mouseCanceled = false;  // o menu foi cancelado com Esc: o clique não é devolvido
static bool g_resizeMouse = false;    // Alt + botão direito redimensiona a janela (opcional, mesmo gancho)
static bool g_moveMouse = false;      // Alt + botão esquerdo move uma janela solta, fora da grade (opcional, mesmo gancho)
static UINT g_dragMods = MOD_ALT;     // a tecla de mover/redimensionar (Alt, Win ou Ctrl + Alt)
// O clique não foi sobre uma janela da grade: a thread de trabalho já devolveu o "pressionar" ao app e pede
// ao gancho que deixe passar o "soltar" verdadeiro. Assim, fora da grade, clicar e arrastar com o botão
// continuam funcionando normalmente.
static std::atomic<bool> g_mhPassUp{false};
static bool g_mouseDownInjected = false;  // só a thread de trabalho usa

static LRESULT CALLBACK RadialPrevProc(HWND h, UINT m, WPARAM w, LPARAM l) {
    if (m == WM_ERASEBKGND) {
        RECT rc{};
        GetClientRect(h, &rc);
        HBRUSH br = CreateSolidBrush(RadialSelColor());
        FillRect((HDC)w, &rc, br);
        DeleteObject(br);
        return 1;
    }
    return DefWindowProcW(h, m, w, l);
}

static bool RadialEnsureWindows() {
    static bool reg = false;
    HINSTANCE inst = THIS_INSTANCE;
    if (!reg) {
        WNDCLASSW wc{};
        wc.lpfnWndProc = DefWindowProcW;
        wc.hInstance = inst;
        wc.lpszClassName = L"EndlessDesktop_RadialRing";
        RegisterClassW(&wc);
        WNDCLASSW wp{};
        wp.style = CS_HREDRAW | CS_VREDRAW;
        wp.lpfnWndProc = RadialPrevProc;
        wp.hInstance = inst;
        wp.lpszClassName = L"EndlessDesktop_RadialPreview";
        RegisterClassW(&wp);
        reg = true;
    }
    const DWORD ex = WS_EX_LAYERED | WS_EX_TRANSPARENT | WS_EX_TOOLWINDOW | WS_EX_NOACTIVATE | WS_EX_TOPMOST;
    if (!g_radial.ring)
        g_radial.ring = CreateWindowExW(ex, L"EndlessDesktop_RadialRing", L"", WS_POPUP, 0, 0, 1, 1, nullptr, nullptr, inst, nullptr);
    if (!g_radial.prev) {
        g_radial.prev = CreateWindowExW(ex, L"EndlessDesktop_RadialPreview", L"", WS_POPUP, 0, 0, 1, 1, nullptr, nullptr, inst, nullptr);
        if (g_radial.prev) {
            SetLayeredWindowAttributes(g_radial.prev, 0, 80, LWA_ALPHA);
            DWORD round = 2;  // DWMWCP_ROUND
            DwmSetWindowAttribute(g_radial.prev, 33, &round, sizeof(round));
        }
    }
    return g_radial.ring && g_radial.prev;
}

static void RadialDestroyWindows() {
    if (g_radial.ring) DestroyWindow(g_radial.ring);
    if (g_radial.prev) DestroyWindow(g_radial.prev);
    // a bitmap still selected into a DC can't be deleted: the DC goes first
    if (g_radial.dc) {
        if (g_radial.dcOrig) SelectObject(g_radial.dc, g_radial.dcOrig);
        DeleteDC(g_radial.dc);
    }
    if (g_radial.bmp) DeleteObject(g_radial.bmp);
    g_radial = Radial{};
}

// Tema vidro: copia o que está na tela sob o anel (antes de ele aparecer) e desfoca. O anel fica parado
// onde abriu, então uma cópia só basta; se a cópia falhar, usa um cinza neutro.
static void RadialCaptureBackdrop() {
    Radial& R = g_radial;
    const int S = RadialSize(R.scale);
    R.back.assign((size_t)S * S, 0x00808080);
    R.backSize = S;
    HDC scr = GetDC(nullptr);
    if (!scr) return;
    HDC mem = CreateCompatibleDC(scr);
    BITMAPINFO bi{};
    bi.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
    bi.bmiHeader.biWidth = S;
    bi.bmiHeader.biHeight = -S;
    bi.bmiHeader.biPlanes = 1;
    bi.bmiHeader.biBitCount = 32;
    bi.bmiHeader.biCompression = BI_RGB;
    void* bits = nullptr;
    HBITMAP bmp = mem ? CreateDIBSection(mem, &bi, DIB_RGB_COLORS, &bits, nullptr, 0) : nullptr;
    if (bmp && bits) {
        HGDIOBJ old = SelectObject(mem, bmp);
        if (BitBlt(mem, 0, 0, S, S, scr, R.origin.x - S / 2, R.origin.y - S / 2, SRCCOPY)) {
            GdiFlush();
            memcpy(R.back.data(), bits, (size_t)S * S * sizeof(uint32_t));
        }
        SelectObject(mem, old);
    }
    if (bmp) DeleteObject(bmp);
    if (mem) DeleteDC(mem);
    ReleaseDC(nullptr, scr);

    // o vidro líquido é transparente: mostra o fundo nítido, só curvado nas bordas (sem desfoque)
    if (g_cfg.radialTheme == 2) return;
    // desfoque: média móvel na horizontal e na vertical, duas vezes (aproxima um desfoque gaussiano)
    const int rad = std::max(2, (int)std::lround(5 * R.scale));
    std::vector<uint32_t> tmp((size_t)S * S);
    auto pass = [&](const std::vector<uint32_t>& src, std::vector<uint32_t>& dst, bool horizontal) {
        for (int a = 0; a < S; a++) {
            int sr = 0, sg = 0, sb = 0, cnt = 0;
            auto at = [&](int k) { return horizontal ? src[(size_t)a * S + k] : src[(size_t)k * S + a]; };
            for (int k = 0; k <= rad && k < S; k++) {
                uint32_t v = at(k);
                sr += (v >> 16) & 0xFF;
                sg += (v >> 8) & 0xFF;
                sb += v & 0xFF;
                cnt++;
            }
            for (int k = 0; k < S; k++) {
                uint32_t o = ((uint32_t)(sr / cnt) << 16) | ((uint32_t)(sg / cnt) << 8) | (uint32_t)(sb / cnt);
                if (horizontal) dst[(size_t)a * S + k] = o;
                else dst[(size_t)k * S + a] = o;
                int in = k + rad + 1, out = k - rad;
                if (in < S) {
                    uint32_t v = at(in);
                    sr += (v >> 16) & 0xFF;
                    sg += (v >> 8) & 0xFF;
                    sb += v & 0xFF;
                    cnt++;
                }
                if (out >= 0) {
                    uint32_t v = at(out);
                    sr -= (v >> 16) & 0xFF;
                    sg -= (v >> 8) & 0xFF;
                    sb -= v & 0xFF;
                    cnt--;
                }
            }
        }
    };
    for (int rep = 0; rep < 2; rep++) {
        pass(R.back, tmp, true);
        pass(tmp, R.back, false);
    }
}

// Um pixel do anel, com as cores já multiplicadas pela transparência (formato do UpdateLayeredWindow).
static uint32_t RadialPack(double r, double g, double b, double a) {
    auto c8 = [](double v) { return (uint32_t)std::lround(std::min(255.0, std::max(0.0, v))); };
    return (c8(a * 255.0) << 24) | (c8(r * a) << 16) | (c8(g * a) << 8) | c8(b * a);
}

// Tema clássico: anel liso sobre um disco escuro. sel = o pixel está na fatia escolhida.
static uint32_t RadialPixelClassic(double d, bool sel, COLORREF ringCol, COLORREF selCol, double scale) {
    const double rad = RadialRad(scale), half = RadialHalf(scale);
    const double disc = rad + half + 6.0 * scale;  // disco escuro de fundo, para o anel aparecer sobre qualquer janela
    const double aBack = 0.38 * std::min(1.0, std::max(0.0, disc - d + 0.5));
    double aRing = std::min(1.0, std::max(0.0, half - std::fabs(d - rad) + 0.5));
    const COLORREF col = sel ? selCol : ringCol;
    aRing *= sel ? 1.0 : 0.80;
    const double A = aRing + aBack * (1.0 - aRing);
    if (A <= 0) return 0;
    // anel por cima do disco preto
    const double k = aRing / A;
    return RadialPack(GetRValue(col) * k, GetGValue(col) * k, GetBValue(col) * k, A);
}

// Tema vidro: o anel é um tubo de vidro. Dentro dele aparece o fundo desfocado e
// deslocado (refração), com brilho do lado da luz (em cima, à esquerda), sombra do lado oposto e um
// filete claro nas bordas. A fatia escolhida é tingida com a cor da seleção.
static uint32_t RadialPixelGlass(int x, int y, double dx, double dy, double d, bool sel, COLORREF ringCol, COLORREF selCol) {
    const Radial& R = g_radial;
    const int S = R.size;
    const double sc = R.scale;
    const double rad = RadialRad(sc), half = RadialHalf(sc);
    const double off = std::fabs(d - rad);
    const double cov = std::min(1.0, std::max(0.0, half - off + 0.5));
    // sombra suave em volta do tubo
    const double sh = off > half ? 0.26 * std::max(0.0, 1.0 - (off - half) / (8.0 * sc)) : 0.26;
    if (cov <= 0) return sh > 0.003 ? RadialPack(0, 0, 0, sh * sh / 0.26) : 0;
    const double ux = d > 0.001 ? dx / d : 0.0, uy = d > 0.001 ? dy / d : 0.0;
    const double t = std::min(1.0, std::max(-1.0, (d - rad) / half));  // -1 = borda interna, +1 = borda externa
    // refração: o vidro curvo mostra o fundo puxado em direção ao meio do tubo
    const double bend = -t * std::fabs(t) * 0.9 * half;
    const int sx = std::min(S - 1, std::max(0, (int)std::lround(x + ux * bend)));
    const int sy = std::min(S - 1, std::max(0, (int)std::lround(y + uy * bend)));
    const uint32_t bk = (R.backSize == S && !R.back.empty()) ? R.back[(size_t)sy * S + sx] : 0x00808080;
    double c[3] = {(double)((bk >> 16) & 0xFF), (double)((bk >> 8) & 0xFF), (double)(bk & 0xFF)};
    const double ring[3] = {(double)GetRValue(ringCol), (double)GetGValue(ringCol), (double)GetBValue(ringCol)};
    const double tint[3] = {(double)GetRValue(selCol), (double)GetGValue(selCol), (double)GetBValue(selCol)};
    // luz vinda de cima, à esquerda; a "inclinação" do vidro cresce do meio do tubo para as bordas
    const double facing = -(ux * t * 0.6 + uy * t * 0.8);
    const double hl = 0.60 * std::pow(std::max(0.0, facing), 1.5);
    const double sd = 0.30 * std::pow(std::max(0.0, -facing), 1.5);
    const double edge = 0.50 * std::min(1.0, std::max(0.0, 1.0 - (1.0 - std::fabs(t)) * half / (1.4 * sc)));
    for (int k = 0; k < 3; k++) {
        double v = c[k] * 0.80 + ring[k] * 0.20;          // vidro levemente fosco, na cor do anel
        if (sel) v = v * 0.36 + tint[k] * 0.64;           // fatia escolhida
        v *= 1.0 - sd;
        v += (255.0 - v) * hl;
        v += (255.0 - v) * edge;
        c[k] = v;
    }
    const double A = cov + sh * (1.0 - cov);
    const double k = cov / A;  // o vidro por cima da sombra preta
    return RadialPack(c[0] * k, c[1] * k, c[2] * k, A);
}

// Pinta uma cor por cima de um pixel já calculado (os dois com a cor multiplicada pela transparência).
static uint32_t RadialOver(uint32_t dst, COLORREF col, double a) {
    if (a <= 0) return dst;
    const double k = 1.0 - a;
    auto ch = [&](int shift, double c) {
        const double v = c * a + (double)((dst >> shift) & 0xFF) * k;
        return (uint32_t)std::lround(std::min(255.0, std::max(0.0, v)));
    };
    return (ch(24, 255.0) << 24) | (ch(16, GetRValue(col)) << 16) | (ch(8, GetGValue(col)) << 8) | ch(0, GetBValue(col));
}

// Tempo, em ms, que o cursor precisa ficar parado no centro do anel para ele encher.
static const double kRadialHoldMs = 550.0;

// Tema vidro líquido: o mesmo vidro do mod Siri Plus Launchpad, aplicado ao anel. O vidro é transparente e
// mostra o fundo nítido; perto das duas bordas (a de dentro e a de fora) o fundo é puxado de mais longe, como
// através de um vidro grosso e curvo: numa faixa junto da borda a imagem vem de até "depth" pixels além dela,
// mais quanto mais perto da borda. Por cima vão um leve ganho de cor, um brilho suave no alto e um filete de
// luz nas bordas, claro em cima e embaixo. A fatia escolhida recebe a cor da seleção, sem perder a transparência.
static uint32_t RadialPixelLiquid(double fx, double fy, double dx, double dy, double d, bool sel, COLORREF ringCol, COLORREF selCol) {
    const Radial& R = g_radial;
    const int S = R.size;
    const double sc = R.scale;
    const double rad = RadialRad(sc), half = RadialHalf(sc);
    const double off = std::fabs(d - rad);
    const double cov = std::min(1.0, std::max(0.0, half - off + 0.5));
    // sombra suave projetada em volta do vidro
    const double shMax = 0.16;
    const double sh = off > half ? shMax * std::pow(std::max(0.0, 1.0 - (off - half) / (9.0 * sc)), 2.0) : shMax;
    if (cov <= 0) return sh > 0.003 ? RadialPack(0, 0, 0, sh) : 0;
    const double ux = d > 0.001 ? dx / d : 0.0, uy = d > 0.001 ? dy / d : 0.0;
    const double side = d >= rad ? 1.0 : -1.0;  // lado da borda mais próxima: +1 = a de fora, -1 = a de dentro
    // refração: mesma curva do Siri Plus (faixa junto da borda, deslocamento = profundidade * t^2,2, a 60 %)
    const double band = std::max(1.0, std::min(half * 0.84, 30.0 * sc));
    const double depth = band * 0.96;
    const double inside = half - off;  // distância até a borda mais próxima, para dentro do vidro
    const double t = std::min(1.0, std::max(0.0, 1.0 - inside / band));
    const double k = depth * std::pow(t, 2.2);
    // amostra o fundo deslocado, com interpolação entre os 4 pixels vizinhos
    double c[3] = {128.0, 128.0, 128.0};
    if (R.backSize == S && !R.back.empty()) {
        const double sx = std::min((double)S - 1.001, std::max(0.0, fx + ux * side * k - 0.5));
        const double sy = std::min((double)S - 1.001, std::max(0.0, fy + uy * side * k - 0.5));
        const int x0 = (int)sx, y0 = (int)sy;
        const double ax = sx - x0, ay = sy - y0;
        const uint32_t p00 = R.back[(size_t)y0 * S + x0], p10 = R.back[(size_t)y0 * S + x0 + 1];
        const uint32_t p01 = R.back[(size_t)(y0 + 1) * S + x0], p11 = R.back[(size_t)(y0 + 1) * S + x0 + 1];
        for (int q = 0; q < 3; q++) {
            const int shift = 16 - 8 * q;
            const double top = ((p00 >> shift) & 0xFF) * (1.0 - ax) + ((p10 >> shift) & 0xFF) * ax;
            const double bot = ((p01 >> shift) & 0xFF) * (1.0 - ax) + ((p11 >> shift) & 0xFF) * ax;
            c[q] = top * (1.0 - ay) + bot * ay;
        }
    }
    // um pouco mais saturado e claro, como luz atravessando vidro
    const double lum = 0.2126 * c[0] + 0.7152 * c[1] + 0.0722 * c[2];
    const double ring[3] = {(double)GetRValue(ringCol), (double)GetGValue(ringCol), (double)GetBValue(ringCol)};
    const double tint[3] = {(double)GetRValue(selCol), (double)GetGValue(selCol), (double)GetBValue(selCol)};
    const bool ringTinted = ringCol != RGB(255, 255, 255);
    // brilho suave no alto do anel e filete de luz nas bordas (claro em cima e embaixo, discreto dos lados)
    const double outer = rad + half;
    const double v = std::min(1.0, std::max(0.0, (fy - (S / 2.0 - outer)) / (2.0 * outer)));  // 0 = topo, 1 = base
    const double glowH = std::min(0.22, 14.0 * sc / (2.0 * outer));
    const double glow = v < glowH ? 0.07 * (1.0 - v / glowH) : 0.0;
    const double rimLine = std::min(1.0, std::max(0.0, 1.0 - inside / (1.3 * sc)));
    const double rimEnds = std::pow(std::fabs(v - 0.5) * 2.0, 1.6);  // 1 no topo e na base, 0 no meio
    const double rimLight = rimLine * (0.20 + 0.50 * rimEnds);
    const double rimDark = rimLine * 0.22 * (1.0 - rimEnds);
    for (int q = 0; q < 3; q++) {
        double x = (lum + (c[q] - lum) * 1.12) * 1.03 + 4.0;
        if (ringTinted) x = x * 0.88 + ring[q] * 0.12;  // cor personalizada do anel: só um leve tom
        if (sel) x = x * 0.50 + tint[q] * 0.50;         // fatia escolhida: vidro colorido, ainda transparente
        x += (255.0 - x) * glow;
        x *= 1.0 - rimDark;
        x += (255.0 - x) * rimLight;
        c[q] = x;
    }
    const double A = cov + sh * (1.0 - cov);
    const double w = cov / A;  // o vidro por cima da sombra preta
    return RadialPack(c[0] * w, c[1] * w, c[2] * w, A);
}

// Desenha o anel. dir = fatia destacada (-1 = nenhuma); ok = há uma janela vizinha naquela direção.
// O centro mostra o "segurar para soltar/prender": um círculo guia que se enche enquanto o cursor fica parado
// nele; cheio (R.armed), o anel inteiro acende.
static void RadialDrawRing(int dir, bool ok) {
    Radial& R = g_radial;
    const int S = RadialSize(R.scale);
    if (!R.dc) R.dc = CreateCompatibleDC(nullptr);
    if (!R.bmp || R.size != S) {
        if (R.bmp) {
            if (R.dcOrig) SelectObject(R.dc, R.dcOrig);  // deselect it first, or DeleteObject fails and it leaks
            DeleteObject(R.bmp);
            R.bmp = nullptr;
        }
        BITMAPINFO bi{};
        bi.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
        bi.bmiHeader.biWidth = S;
        bi.bmiHeader.biHeight = -S;
        bi.bmiHeader.biPlanes = 1;
        bi.bmiHeader.biBitCount = 32;
        bi.bmiHeader.biCompression = BI_RGB;
        void* bits = nullptr;
        R.bmp = CreateDIBSection(R.dc, &bi, DIB_RGB_COLORS, &bits, nullptr, 0);
        if (!R.bmp || !bits) return;
        R.bits = (uint32_t*)bits;
        R.size = S;
        HGDIOBJ prev = SelectObject(R.dc, R.bmp);
        if (!R.dcOrig) R.dcOrig = prev;
    }
    const double c = S / 2.0;
    // ângulo central de cada direção (atan2 com y para baixo): cima, esquerda, direita, baixo
    static const double kCenter[4] = {-1.5707963, 3.1415927, 0.0, 1.5707963};
    const COLORREF ringCol = RadialRingColor();
    const COLORREF fillCol = RadialSelColor();
    const COLORREF selCol = (ok || R.armed) ? fillCol : RGB(150, 150, 150);
    const int theme = g_cfg.radialTheme;
    const double guideR = 20.0 * R.scale;   // círculo guia do centro (fica dentro da zona onde nada é escolhido)
    const double fillR = guideR * R.hold;
    for (int y = 0; y < S; y++) {
        for (int x = 0; x < S; x++) {
            const double dx = x + 0.5 - c, dy = y + 0.5 - c;
            const double d = std::sqrt(dx * dx + dy * dy);
            bool sel = R.armed;
            if (dir >= 0) {
                double diff = std::fabs(std::atan2(dy, dx) - kCenter[dir]);
                if (diff > 3.1415927) diff = 6.2831853 - diff;
                sel = diff <= 0.7853982;
            }
            uint32_t px;
            if (theme == 2) px = RadialPixelLiquid(x + 0.5, y + 0.5, dx, dy, d, sel, ringCol, selCol);
            else if (theme == 1) px = RadialPixelGlass(x, y, dx, dy, d, sel, ringCol, selCol);
            else px = RadialPixelClassic(d, sel, ringCol, selCol, R.scale);
            if (R.canHold && dir < 0 && d < guideR + 2.0 * R.scale) {
                // contorno fino do círculo guia, e o preenchimento que cresce do meio para fora
                const double line = std::min(1.0, std::max(0.0, 0.9 * R.scale - std::fabs(d - guideR) + 0.5));
                px = RadialOver(px, RGB(255, 255, 255), 0.45 * line);
                px = RadialOver(px, fillCol, 0.92 * std::min(1.0, std::max(0.0, fillR - d + 0.5)));
            }
            R.bits[(size_t)y * S + x] = px;
        }
    }
    POINT dst{R.origin.x - S / 2, R.origin.y - S / 2}, src{0, 0};
    SIZE sz{S, S};
    BLENDFUNCTION bf{AC_SRC_OVER, 0, 255, AC_SRC_ALPHA};
    UpdateLayeredWindow(R.ring, nullptr, &dst, &sz, R.dc, &src, 0, &bf, ULW_ALPHA);
    SetWindowPos(R.ring, HWND_TOPMOST, 0, 0, 0, 0, SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE | SWP_SHOWWINDOW);
    R.drawnDir = dir;
    R.drawnOk = ok;
    R.drawnHold = (int)(R.hold * 40.0);
}

// Solta a janela da grade, ou a devolve se já estava solta (o mesmo que o atalho de soltar/prender).
static void ToggleFloatItem(int i) {
    g_items[i].floating = !g_items[i].floating;
    if (!g_items[i].floating) g_items[i].to = RECT{0, 0, 0, 0};
    Retile();
}

// Fecha o menu. Retorna true se a janela foi movida.
static bool RadialEnd(bool apply) {
    Radial& R = g_radial;
    if (!R.active) return false;
    R.active = false;
    g_ringOpen = false;
    if (R.ring) ShowWindow(R.ring, SW_HIDE);
    if (R.prev) ShowWindow(R.prev, SW_HIDE);
    int i = FindItem(R.target);
    if (apply && i >= 0 && R.dir < 0 && R.armed && R.canHold) {
        Wh_Log(L"Radial menu: center held, window %s", g_items[i].floating ? L"back in the grid" : L"out of the grid");
        ToggleFloatItem(i);
        return true;
    }
    if (!apply || i < 0 || R.dir < 0) {
        Wh_Log(L"Radial menu: canceled");
        return false;
    }
    int nb = FindNeighbor(i, R.dir);
    if (nb < 0) {
        Wh_Log(L"Radial menu: no window on that side");
        return false;
    }
    Wh_Log(L"Radial menu: window moved %s", R.dir == 0 ? L"up" : R.dir == 1 ? L"left" : R.dir == 2 ? L"right" : L"down");
    SwapItems((size_t)i, (size_t)nb);
    Retile();
    return true;
}

// Abre o menu para a janela administrada que está sob o cursor (da grade ou solta). Retorna true se abriu.
static bool RadialBegin() {
    Radial& R = g_radial;
    if (R.active) return false;
    POINT pt{};
    GetCursorPos(&pt);
    HWND under = WindowFromPoint(pt);
    if (under) under = GetAncestor(under, GA_ROOT);
    int i = FindItem(under);
    if (i < 0 || IsZoomed(g_items[i].h)) return false;
    if (!RadialEnsureWindows()) return false;
    R.target = g_items[i].h;
    R.floatTarget = g_items[i].floating;
    // In the endless desktop a window is never taken out of the row from the ring; there the center only
    // gives back a window that is already loose. Taking windows out stays for the grid on its own.
    R.canHold = !StripActive() || R.floatTarget;
    R.holdStart = 0;
    R.hold = 0;
    R.armed = false;
    R.drawnHold = -1;
    R.origin = pt;
    R.dir = -1;
    R.nb = -1;
    R.scale = MonScale(MonitorFromPoint(pt, MONITOR_DEFAULTTONEAREST));
    R.active = true;
    R.shown = false;  // o anel só aparece se o botão continuar pressionado ou o mouse se mover (RadialTick)
    R.beganAt = NowMs();
    R.drawnDir = -2;
    g_ringOpen = true;
    return true;
}

static bool KeyIsDown(int vk);

// Chamada a cada volta do laço da thread de trabalho enquanto o menu está aberto.
static void RadialTick() {
    Radial& R = g_radial;
    if (!R.active) return;
    int i = FindItem(R.target);
    if (i < 0 || KeyIsDown(VK_ESCAPE)) {
        g_mouseCanceled = true;
        RadialEnd(false);
        return;
    }
    POINT pt{};
    GetCursorPos(&pt);
    const double dx = pt.x - R.origin.x, dy = pt.y - R.origin.y;
    if (!R.shown) {
        // Um clique rápido (para abrir o menu de contexto, por exemplo) não mostra o anel: ele aparece
        // depois de o botão ficar pressionado por um instante, ou assim que o mouse começa a se mover.
        const double moved = 6.0 * R.scale;
        if (NowMs() - R.beganAt < 180.0 && dx * dx + dy * dy < moved * moved) return;
        R.shown = true;
        if (g_cfg.radialTheme >= 1) RadialCaptureBackdrop();  // antes de o anel aparecer na tela
        RadialDrawRing(-1, false);
    }
    const double dead = 22.0 * R.scale;  // dentro do centro do anel nada é escolhido
    int dir = -1;
    // uma janela solta não tem vizinhas: para ela o anel só oferece o centro (devolver à grade)
    if (!R.floatTarget && dx * dx + dy * dy >= dead * dead) {
        if (std::fabs(dx) >= std::fabs(dy)) dir = dx < 0 ? 1 : 2;
        else dir = dy < 0 ? 0 : 3;
    }
    int nb = dir >= 0 ? FindNeighbor(i, dir) : -1;
    R.dir = dir;
    // Segurar parado no centro enche o círculo; cheio, soltar o botão solta a janela da grade (ou a devolve).
    // Sair do centro zera a contagem. Numa janela solta, afastar-se do anel também zera.
    const bool inCenter = R.canHold && dir < 0 && dx * dx + dy * dy < dead * dead;
    if (inCenter) {
        if (R.holdStart == 0) R.holdStart = NowMs();
        R.hold = std::min(1.0, (NowMs() - R.holdStart) / kRadialHoldMs);
    } else {
        R.holdStart = 0;
        R.hold = 0;
    }
    R.armed = R.hold >= 1.0;
    const bool holdChanged = (int)(R.hold * 40.0) != R.drawnHold;
    const bool animated = RadialColorsAnimated();  // cores da borda com efeito (pulsar, arco-íris, degradê)
    if (dir != R.drawnDir || (nb >= 0) != R.drawnOk || holdChanged || (animated && (dir >= 0 || R.hold > 0)))
        RadialDrawRing(dir, nb >= 0);
    if (animated && nb >= 0 && nb == R.nb) InvalidateRect(R.prev, nullptr, TRUE);
    if (nb == R.nb) return;
    R.nb = nb;
    if (nb < 0) {
        ShowWindow(R.prev, SW_HIDE);
        return;
    }
    // destaca o espaço para onde a janela vai (a área visível da vizinha)
    const Item& o = g_items[nb];
    RECT v = o.to;
    v.left += o.lastInset.left;
    v.top += o.lastInset.top;
    v.right -= o.lastInset.right;
    v.bottom -= o.lastInset.bottom;
    SetWindowPos(R.prev, HWND_TOPMOST, v.left, v.top, v.right - v.left, v.bottom - v.top, SWP_NOACTIVATE | SWP_SHOWWINDOW);
    SetWindowPos(R.ring, HWND_TOPMOST, 0, 0, 0, 0, SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE);  // o anel fica por cima do destaque
}

// Devolve ao app um evento de botão que o gancho de mouse segurou. btn: 0 = esquerdo, 1 = meio, 2 = direito.
// Eventos injetados são ignorados pelo gancho.
static void InjectButton(int btn, bool down) {
    static const DWORD kDown[3] = {MOUSEEVENTF_LEFTDOWN, MOUSEEVENTF_MIDDLEDOWN, MOUSEEVENTF_RIGHTDOWN};
    static const DWORD kUp[3] = {MOUSEEVENTF_LEFTUP, MOUSEEVENTF_MIDDLEUP, MOUSEEVENTF_RIGHTUP};
    INPUT in{};
    in.type = INPUT_MOUSE;
    in.mi.dwFlags = down ? kDown[btn] : kUp[btn];
    SendInput(1, &in, sizeof(INPUT));
}

static void ReinjectClick(int btn) {
    InjectButton(btn, true);
    InjectButton(btn, false);
}

// O botão foi pressionado fora de uma janela da grade: devolve o "pressionar" ao app já, para que clicar e
// arrastar funcionem como sempre, e pede ao gancho que deixe passar o "soltar".
static void MousePassThrough(int btn) {
    InjectButton(btn, true);
    g_mouseDownInjected = true;
    g_mhPassUp = true;
}

// O gancho avisou do "soltar" depois de um clique devolvido ao app. Retorna true se o caso foi tratado aqui
// (o gancho segurou o "soltar" antes de ver o pedido para deixá-lo passar: devolve-o agora).
static bool MouseFinishPassThrough(int btn) {
    if (!g_mouseDownInjected) return false;
    g_mouseDownInjected = false;
    g_mhPassUp = false;
    InjectButton(btn, false);
    return true;
}

// O gancho de mouse avisou que o botão do menu radial foi pressionado (down) ou solto.
// O clique foi segurado pelo gancho; se o menu não moveu nada, ele é devolvido ao app aqui.
static void OnRadialMouse(bool down) {
    const int btn = g_mouseMode == 1 ? 1 : g_mouseMode == 4 ? 2 : 0;
    if (down) {
        g_mouseCanceled = false;
        g_mouseDownInjected = false;
        if (!RadialBegin()) MousePassThrough(btn);
        return;
    }
    g_ringNav = false;
    if (MouseFinishPassThrough(btn)) return;
    const bool wasActive = g_radial.active;
    const bool chose = wasActive && g_radial.dir >= 0;
    const bool moved = RadialEnd(true);
    // não devolve o clique se a janela foi movida, se uma direção foi escolhida (mesmo sem vizinha) ou se foi cancelado com Esc
    if (moved || chose || g_mouseCanceled) return;
    ReinjectClick(btn);
}

// Roda do mouse com o botão do anel pressionado: troca de tela na área de trabalho sem fim. O anel fecha sem
// mexer na janela, e o botão, ao ser solto, não chega ao app. d > 0 = próxima tela.
static void OnRadialWheel(int d) {
    static int acc = 0;
    if (!g_radial.active && !g_ringNav) return;
    if (g_radial.active) {
        g_mouseCanceled = true;
        RadialEnd(false);
    }
    if (!g_ringNav) acc = 0;
    g_ringNav = true;
    acc += d;
    if (std::abs(acc) < WHEEL_DELTA) return;  // touchpads mandam passos pequenos: soma até um clique
    int dir = acc > 0 ? 1 : -1;
    acc = 0;
    idesk::RequestPages(dir);
}

// ---------------------------------------------------------------------------
// Redimensionar com Alt + botão direito
// ---------------------------------------------------------------------------
// Segurar Alt + botão direito sobre uma janela e arrastar: a lateral mais próxima do cursor (no eixo do
// arrasto) acompanha o mouse, para aumentar ou diminuir a janela. Ao soltar, a grade se ajusta como quando a borda da janela é arrastada (ApplyResize).

struct MouseResize {
    bool active = false;
    bool free = false;  // janela fora da grade: só ela muda de tamanho
    HWND h = nullptr;
    POINT origin{};
    RECT start{};   // retângulo da janela quando o botão foi pressionado
    RECT last{};    // retângulo pedido pelo cursor (a grade pode limitar o que a janela de fato ocupa)
    int edge = -1;  // lateral em movimento: 0 = cima, 1 = esquerda, 2 = direita, 3 = baixo; -1 = ainda não escolhida
    LONG minW = 0, minH = 0;
    double scale = 1.0;
};
static MouseResize g_mres;
static bool g_mresCanceled = false;

static void MouseResizeBegin() {
    MouseResize& R = g_mres;
    if (R.active || g_live.active) return;
    POINT pt{};
    GetCursorPos(&pt);
    HWND under = WindowFromPoint(pt);
    if (under) under = GetAncestor(under, GA_ROOT);
    int i = FindItem(under);
    if (i < 0 && !FreeMovable(under)) return;
    if (IsZoomed(under)) return;
    R = MouseResize{};
    R.h = under;
    R.free = i < 0;
    R.origin = pt;
    GetWindowRect(under, &R.start);
    R.last = R.start;
    R.minW = i < 0 ? 120 : std::max<LONG>(120, std::max(g_items[i].minW, g_items[i].lW));
    R.minH = i < 0 ? 80 : std::max<LONG>(80, std::max(g_items[i].minH, g_items[i].lH));
    R.scale = MonScale(MonitorFromPoint(pt, MONITOR_DEFAULTTONEAREST));
    R.active = true;
}

// Fecha o modo. apply = ajustar a grade ao novo tamanho; senão a janela volta ao espaço dela.
static void MouseResizeFinish(bool apply) {
    MouseResize& R = g_mres;
    if (!R.active) return;
    R.active = false;
    if (R.edge < 0) return;  // não chegou a arrastar: nada mudou
    g_dragHwnd = nullptr;
    int i = FindItem(R.h);
    if (i < 0 && !R.free) {
        LiveEnd();
        return;
    }
    if (!R.free && g_stripCont && g_items[i].strip && !g_items[i].floating) {
        if (apply) {
            RECT now{};
            GetWindowRect(R.h, &now);
            StripResized(i, now);
        }
        for (auto& o : g_items) o.to = RECT{0, 0, 0, 0};
        ScheduleRetile(R.h, 30);
        return;
    }
    if (R.free || g_items[i].floating) {
        if (!apply) {
            SetWindowPos(R.h, nullptr, R.start.left, R.start.top, R.start.right - R.start.left, R.start.bottom - R.start.top,
                         SWP_NOZORDER | SWP_NOACTIVATE | SWP_NOOWNERZORDER | SWP_ASYNCWINDOWPOS);
        }
        return;
    }
    // pesos finais calculados a partir da grade do início do arrasto (ou os do início, se cancelado)
    g_dragStart = R.start;
    if (LiveRestoreBase() && apply && ApplyResize((size_t)i, R.last)) {
        Wh_Log(L"Alt + right button: window resized, grid adjusted");
    } else {
        LiveRestoreBase();
    }
    LiveEnd();
    // as janelas já estão praticamente no lugar: a grade só confere e acerta o que faltar
    for (auto& o : g_items) {
        o.anim = false;
        o.to = RECT{0, 0, 0, 0};
    }
    ScheduleRetile(R.h, 30);
}

// Chamada a cada volta do laço da thread de trabalho enquanto o botão está pressionado.
static void MouseResizeTick() {
    MouseResize& R = g_mres;
    if (!R.active) return;
    int i = R.free ? -1 : FindItem(R.h);
    if ((i < 0 && !R.free) || (R.free && !IsWindow(R.h))) {
        R.active = false;
        g_dragHwnd = nullptr;
        LiveEnd();
        return;
    }
    if (KeyIsDown(VK_ESCAPE)) {
        g_mresCanceled = true;
        MouseResizeFinish(false);
        return;
    }
    // (faixa contínua: a coluna muda sozinha de largura, como uma janela solta; as outras andam no fim)
    const bool floating = R.free || g_items[i].floating || (g_stripCont && g_items[i].strip);
    POINT pt{};
    GetCursorPos(&pt);
    const LONG dx = pt.x - R.origin.x, dy = pt.y - R.origin.y;
    if (R.edge < 0) {
        // O primeiro movimento escolhe o eixo (horizontal ou vertical); a lateral é a da metade da janela onde
        // o cursor estava. Assim, arrastar para fora aumenta a janela e arrastar para dentro diminui.
        const LONG thr = (LONG)std::lround(8 * R.scale);
        if (std::abs(dx) < thr && std::abs(dy) < thr) return;
        const bool horizontal = std::abs(dx) >= std::abs(dy);
        int edge, other;
        if (horizontal) {
            const bool rightHalf = R.origin.x >= (R.start.left + R.start.right) / 2;
            edge = rightHalf ? 2 : 1;
            other = rightHalf ? 1 : 2;
        } else {
            const bool bottomHalf = R.origin.y >= (R.start.top + R.start.bottom) / 2;
            edge = bottomHalf ? 3 : 0;
            other = bottomHalf ? 0 : 3;
        }
        // na grade, uma lateral junto da borda da tela não tem vizinha para ceder ou receber espaço:
        // usa a lateral oposta, se ela tiver vizinha
        if (!floating && FindNeighbor(i, edge) < 0 && FindNeighbor(i, other) >= 0) edge = other;
        R.edge = edge;
        if (i >= 0) g_items[i].anim = false;
        g_dragHwnd = R.h;  // outros eventos de grade não animam a janela enquanto ela é redimensionada
        if (!floating) LiveBegin(R.h, R.start, false);
    }
    RECT r = R.start;
    if (R.edge == 1) r.left = std::min(R.start.left + dx, r.right - R.minW);
    else if (R.edge == 2) r.right = std::max(R.start.right + dx, r.left + R.minW);
    else if (R.edge == 0) r.top = std::min(R.start.top + dy, r.bottom - R.minH);
    else r.bottom = std::max(R.start.bottom + dy, r.top + R.minH);
    const bool changed = !EqualRect(&r, &R.last);
    R.last = r;
    if (floating) {
        // janela solta: só ela muda de tamanho
        if (changed && !IsHungAppWindow(R.h)) {
            SetWindowPos(R.h, nullptr, r.left, r.top, r.right - r.left, r.bottom - r.top,
                         SWP_NOZORDER | SWP_NOACTIVATE | SWP_NOOWNERZORDER | SWP_ASYNCWINDOWPOS);
        }
        return;
    }
    // janela da grade: recalcula a grade para a posição do cursor e avança no ritmo das janelas
    if (changed && !LiveCompute(r)) {
        // a grade mudou durante o arrasto (janela aberta/fechada): encerra, e a grade se refaz sozinha
        R.active = false;
        g_dragHwnd = nullptr;
        LiveEnd();
        for (auto& o : g_items) o.to = RECT{0, 0, 0, 0};
        ScheduleRetile(R.h, 30);
        return;
    }
    LivePump();
}

// O gancho de mouse avisou que Alt + botão direito foi pressionado (down) ou solto.
static void OnResizeMouse(bool down) {
    if (down) {
        g_mresCanceled = false;
        g_mouseDownInjected = false;
        MouseResizeBegin();
        if (!g_mres.active) MousePassThrough(2);
        return;
    }
    if (MouseFinishPassThrough(2)) return;
    const bool dragged = g_mres.active && g_mres.edge >= 0;
    MouseResizeFinish(true);
    g_mres.active = false;
    // sem arrasto, foi só um Alt + clique direito: devolve o clique ao app
    if (!dragged && !g_mresCanceled) ReinjectClick(2);
}

// ---------------------------------------------------------------------------
// Mover uma janela solta com Alt + botão esquerdo
// ---------------------------------------------------------------------------
// Segurar Alt + botão esquerdo em qualquer ponto de uma janela e arrastar a leva junto com o cursor. Uma
// janela solta só se move; uma janela da grade é antes arrancada da grade (depois de um arrasto de uns 40 px)
// e passa a ser uma janela solta. Para devolvê-la: o atalho de soltar/prender ou o centro do menu radial.

struct MouseMove {
    bool active = false;
    bool dragged = false;   // a janela já está acompanhando o cursor
    bool moved = false;     // o cursor saiu do lugar (senão foi só um Alt + clique, devolvido ao app)
    bool viaRadial = false; // o clique foi entregue ao menu radial (modo Alt + esquerdo sobre janela da grade)
    bool free = false;      // janela fora da grade: só ela se move
    bool tear = false;      // janela da grade: ainda presa, será arrancada se o arrasto passar do limite
    bool torn = false;      // foi arrancada da grade neste arrasto (Esc a devolve)
    double scale = 1.0;
    HWND h = nullptr;
    POINT origin{};
    RECT start{};
    POINT last{};
};
static MouseMove g_mmove;
static bool g_mmoveCanceled = false;

static void MouseMoveFinish(bool keep) {
    MouseMove& M = g_mmove;
    if (!M.active) return;
    M.active = false;
    if (!M.dragged) return;
    if (g_dragHwnd == M.h) g_dragHwnd = nullptr;
    if (M.free) {
        if (!keep)
            SetWindowPos(M.h, nullptr, M.start.left, M.start.top, 0, 0,
                         SWP_NOSIZE | SWP_NOZORDER | SWP_NOACTIVATE | SWP_NOOWNERZORDER | SWP_ASYNCWINDOWPOS);
        return;
    }
    int i = FindItem(M.h);
    if (i < 0) return;
    if (!keep) {
        if (M.torn && g_items[i].floating) {
            ToggleFloatItem(i);  // cancelado: a janela arrancada volta para a grade
            return;
        }
        SetWindowPos(M.h, nullptr, M.start.left, M.start.top, 0, 0,
                     SWP_NOSIZE | SWP_NOZORDER | SWP_NOACTIVATE | SWP_NOOWNERZORDER | SWP_ASYNCWINDOWPOS);
        return;
    }
    // a janela pode ter ido para outro monitor
    {
        HMONITOR nm = MonitorFromWindow(M.h, MONITOR_DEFAULTTONEAREST);
        if (nm != g_items[i].mon && nm != PrimaryMon()) g_items[i].strip = false;  // levada a outro monitor
        g_items[i].mon = nm;
    }
    GetWindowRect(M.h, &g_items[i].cur);
}

// Chamada a cada volta do laço da thread de trabalho enquanto o botão está pressionado.
static void MouseMoveTick() {
    MouseMove& M = g_mmove;
    if (!M.active) return;
    int i = M.free ? -1 : FindItem(M.h);
    if (M.free ? !IsWindow(M.h) : (i < 0 || (!g_items[i].floating && !M.tear))) {
        M.active = false;
        if (g_dragHwnd == M.h) g_dragHwnd = nullptr;
        return;
    }
    if (KeyIsDown(VK_ESCAPE)) {
        g_mmoveCanceled = true;
        MouseMoveFinish(false);
        return;
    }
    POINT pt{};
    GetCursorPos(&pt);
    const LONG dx = pt.x - M.origin.x, dy = pt.y - M.origin.y;
    if (M.tear) {
        // janela da grade: só é arrancada depois de um arrasto decidido, para não sair por engano
        if (std::abs(dx) >= 3 || std::abs(dy) >= 3) M.moved = true;
        const double limit = 40.0 * M.scale;
        if ((double)dx * dx + (double)dy * dy < limit * limit) return;
        M.tear = false;
        M.torn = true;
        M.dragged = true;
        Wh_Log(L"Alt + left button: window pulled out of the grid");
        ToggleFloatItem(i);  // as outras ocupam o espaço dela
        g_items[i].anim = false;
        g_dragHwnd = M.h;
    }
    if (!M.dragged) {
        if (std::abs(dx) < 3 && std::abs(dy) < 3) return;
        M.dragged = true;
        M.moved = true;
        if (i >= 0) g_items[i].anim = false;
        g_dragHwnd = M.h;
    }
    if (pt.x == M.last.x && pt.y == M.last.y) return;
    M.last = pt;
    if (IsHungAppWindow(M.h)) return;
    SetWindowPos(M.h, nullptr, M.start.left + dx, M.start.top + dy, 0, 0,
                 SWP_NOSIZE | SWP_NOZORDER | SWP_NOACTIVATE | SWP_NOOWNERZORDER | SWP_ASYNCWINDOWPOS);
}

// O gancho de mouse avisou que Alt + botão esquerdo foi pressionado (down) ou solto.
static void OnMoveMouse(bool down) {
    MouseMove& M = g_mmove;
    if (down) {
        g_mmoveCanceled = false;
        g_mouseDownInjected = false;
        M = MouseMove{};
        POINT pt{};
        GetCursorPos(&pt);
        HWND under = WindowFromPoint(pt);
        if (under) under = GetAncestor(under, GA_ROOT);
        int i = FindItem(under);
        const bool managed = i >= 0 && !IsZoomed(under);
        // the radial menu uses the same key + left button (Alt or Win): on a grid window the click is the menu's
        const bool radialSameKey = (g_mouseMode == 2 && g_dragMods == MOD_ALT) || (g_mouseMode == 3 && g_dragMods == MOD_WIN);
        if (radialSameKey && managed && !g_items[i].floating) {
            // janela da grade, e Alt + botão esquerdo é também o botão do menu radial: o clique é dele
            M.viaRadial = true;
            OnRadialMouse(true);
            return;
        }
        if (g_moveMouse && (managed || (i < 0 && FreeMovable(under)))) {
            M.active = true;
            M.free = i < 0;
            M.tear = !M.free && !g_items[i].floating;
            M.h = under;
            M.origin = pt;
            M.last = pt;
            M.scale = MonScale(MonitorFromPoint(pt, MONITOR_DEFAULTTONEAREST));
            GetWindowRect(under, &M.start);
            return;
        }
        MousePassThrough(0);
        return;
    }
    if (M.viaRadial) {
        M.viaRadial = false;
        OnRadialMouse(false);
        return;
    }
    if (MouseFinishPassThrough(0)) return;
    const bool moved = M.active && (M.dragged || M.moved);
    MouseMoveFinish(true);
    // O cursor não saiu do lugar: foi só um Alt + clique, devolvido ao app. Um arrasto curto sobre uma janela
    // da grade (menor que o limite de arrancar) não vira clique: ele cairia longe de onde o botão foi pressionado.
    if (!moved && !g_mmoveCanceled) ReinjectClick(0);
}

struct HotkeyDef { int id; UINT mods, vk; };
static std::vector<HotkeyDef> g_keys;

// Saved arrangements: where each open window is (monitor, order, segment, place in the row, column width,
// stacked or floating), kept in the mod's storage under "arrangementN". Bringing one back puts the windows that
// are open now in those places again, matching them by program and window class; it doesn't open programs.
static void NotifyArrangement(int kind, int slot);  // tray notification (the panel's thread shows it)

static std::wstring MonKey(HMONITOR m) {
    MONITORINFO mi{sizeof(mi)};
    if (!m || !GetMonitorInfoW(m, &mi)) return L"0,0";
    return std::to_wstring(mi.rcMonitor.left) + L"," + std::to_wstring(mi.rcMonitor.top);
}

static HMONITOR MonFromKey(const std::wstring& k) {
    const size_t c = k.find(L',');
    if (c == std::wstring::npos) return nullptr;
    POINT pt{_wtoi(k.substr(0, c).c_str()), _wtoi(k.substr(c + 1).c_str())};
    HMONITOR m = MonitorFromPoint(pt, MONITOR_DEFAULTTONULL);
    MONITORINFO mi{sizeof(mi)};
    return m && GetMonitorInfoW(m, &mi) && mi.rcMonitor.left == pt.x && mi.rcMonitor.top == pt.y ? m : nullptr;
}

// Stored as arrangementN_count plus one value per window (arrangementN_0, arrangementN_1...), each one
// tab-separated line: portable Windhawk keeps mod storage in an INI file, which can't hold line breaks.
static std::wstring ArrKey(int slot, int k) {
    return L"arrangement" + std::to_wstring(slot) + (k < 0 ? std::wstring(L"_count") : L"_" + std::to_wstring(k));
}

static void SaveArrangement(int slot) {
    const int before = std::max(0, Wh_GetIntValue(ArrKey(slot, -1).c_str(), 0));
    int n = 0;
    bool ok = true;
    for (const auto& it : g_items) {
        if (!IsWindow(it.h)) continue;
        if (n >= 200) break;
        wchar_t cls[64] = L"";
        GetClassNameW(it.h, cls, 64);
        wchar_t line[512];
        swprintf(line, 512, L"%s\t%s\t%s\t%d\t%d\t%.4f\t%d\t%ld\t%d\t%.4f\t%.4f", Lower(WindowExeName(it.h)).c_str(), cls,
                 MonKey(it.mon).c_str(), (int)it.strip, it.seg, it.pos, (int)it.stacked, (long)it.colW, (int)it.floating,
                 it.wx, it.wy);
        if (!Wh_SetStringValue(ArrKey(slot, n).c_str(), line)) {
            ok = false;
            break;
        }
        n++;
    }
    if (ok) ok = Wh_SetIntValue(ArrKey(slot, -1).c_str(), n) != FALSE;
    if (ok) {  // a failed save keeps whatever was there before
        for (int k = n; k < before; k++) Wh_DeleteValue(ArrKey(slot, k).c_str());  // windows of an older, longer save
        Wh_DeleteValue((L"arrangement" + std::to_wstring(slot)).c_str());          // the old one-value format
    }
    if (!ok) {
        Wh_Log(L"Arrangement %d could not be saved (the mod's storage refused it)", slot);
        NotifyArrangement(4, slot);
        return;
    }
    Wh_Log(L"Arrangement %d saved (%d windows)", slot, n);
    NotifyArrangement(1, slot);
}

// The endless desktop asked for a row column to be wider by add px, so the windows in view fill the screen
// exactly instead of leaving a sliver of the next one (see FillSliver).
static void FillColumn(HWND h, LONG add) {
    const int i = FindItem(h);
    if (i < 0 || add <= 0) return;
    Item& me = g_items[i];
    if (!me.strip || me.floating || me.col < 0 || IsZoomed(h) || IsIconic(h)) return;
    for (const auto& o : g_items)
        if (o.strip && o.col == me.col && o.filled) return;  // this column already filled one: widths don't drift
    MONITORINFO mi{sizeof(mi)};
    if (!GetMonitorInfoW(PrimaryMon(), &mi)) return;
    const LONG maxW = std::max<LONG>(200, (mi.rcWork.right - mi.rcWork.left) - 2 * Px(g_cfg.padding));
    const int c = me.col;
    LONG cur = 0;
    for (const auto& o : g_items) {
        if (!o.strip || o.floating || o.col != c || IsZoomed(o.h) || IsIconic(o.h)) continue;
        RECT r{}, oi = FrameInset(o.h);
        if (o.hasStripOuter) r = o.stripOuter;
        else GetWindowRect(o.h, &r);
        cur = std::max<LONG>(cur, (r.right - r.left) - oi.left - oi.right);
    }
    if (cur <= 0) return;
    const LONG w = std::min<LONG>(maxW, cur + add);
    if (w <= cur) return;
    for (auto& o : g_items)
        if (o.strip && !o.floating && o.col == c) {
            o.colW = w;
            o.filled = true;
            o.maxCol = false;
            o.extraW = 0;
            o.lW = 0;
        }
    for (auto& o : g_items)
        if (o.strip) o.adaptOff = INT_MIN;
    Wh_Log(L"Row: column %d widens from %ld to %ld px to fill the screen", c, (long)cur, (long)w);
    Retile();
}

static void LoadArrangement(int slot) {
    if (g_radial.active || g_mres.active || g_mmove.active) return;  // a mouse gesture holds a window right now
    std::wstring all;
    const int count = std::clamp(Wh_GetIntValue(ArrKey(slot, -1).c_str(), 0), 0, 200);
    for (int k = 0; k < count; k++) {
        wchar_t line[512] = L"";
        Wh_GetStringValue(ArrKey(slot, k).c_str(), line, 512);
        if (line[0]) all += std::wstring(line) + L"\n";
    }
    if (all.empty()) {
        Wh_Log(L"Arrangement %d: nothing saved yet", slot);
        NotifyArrangement(3, slot);
        return;
    }
    struct Want { std::wstring exe, cls, mon; int strip, seg; double pos; int stacked; long colW; int floating; double wx, wy; };
    std::vector<Want> wants;
    size_t a = 0;
    while (a < all.size()) {
        size_t b = all.find(L'\n', a);
        if (b == std::wstring::npos) b = all.size();
        std::vector<std::wstring> f;
        size_t i = a;
        while (i <= b) {
            size_t j = all.find(L'\t', i);
            if (j == std::wstring::npos || j > b) j = b;
            f.push_back(all.substr(i, j - i));
            i = j + 1;
        }
        if (f.size() >= 11)
            wants.push_back({f[0], f[1], f[2], _wtoi(f[3].c_str()), _wtoi(f[4].c_str()), _wtof(f[5].c_str()), _wtoi(f[6].c_str()),
                             _wtol(f[7].c_str()), _wtoi(f[8].c_str()), _wtof(f[9].c_str()), _wtof(f[10].c_str())});
        a = b + 1;
    }
    // match: the same program and window class first, then the same program
    std::vector<int> taken(g_items.size(), 0);
    std::vector<int> pick(wants.size(), -1);
    std::vector<std::wstring> exes(g_items.size()), classes(g_items.size());
    for (size_t k = 0; k < g_items.size(); k++) {
        wchar_t cls[64] = L"";
        GetClassNameW(g_items[k].h, cls, 64);
        exes[k] = Lower(WindowExeName(g_items[k].h));
        classes[k] = cls;
    }
    for (int pass = 0; pass < 2; pass++)
        for (size_t w = 0; w < wants.size(); w++) {
            if (pick[w] >= 0) continue;
            for (size_t k = 0; k < g_items.size(); k++) {
                if (taken[k] || exes[k] != wants[w].exe || (pass == 0 && classes[k] != wants[w].cls)) continue;
                pick[w] = (int)k;
                taken[k] = 1;
                break;
            }
        }
    int placed = 0;
    long seq = 0;
    for (size_t w = 0; w < wants.size(); w++) {
        if (pick[w] < 0) continue;
        Item& it = g_items[pick[w]];
        const Want& W = wants[w];
        it.seq = ++seq;  // the saved order
        if (HMONITOR m = MonFromKey(W.mon)) it.mon = m;
        it.strip = StripActive() && it.mon == PrimaryMon();  // the same rule as a new window (OnAdd)
        it.seg = W.seg;
        // saved outside smooth scrolling (no row position): the saved order becomes the row's order
        it.pos = (it.strip && g_stripCont && W.pos <= 0) ? 1000.0 * seq : W.pos;
        it.stacked = W.stacked != 0;
        it.stackSet = true;
        it.colW = W.colW;
        it.maxCol = false;
        it.extraW = 0;
        it.floating = W.floating != 0;
        it.wx = W.wx > 0 ? W.wx : 1;
        it.wy = W.wy > 0 ? W.wy : 1;
        it.to = RECT{0, 0, 0, 0};
        placed++;
    }
    // windows that weren't in the arrangement keep their order, after the ones that were (in the row too)
    double lastPos = 0;
    for (size_t k = 0; k < g_items.size(); k++)
        if (taken[k] && g_items[k].strip) lastPos = std::max(lastPos, g_items[k].pos);
    std::vector<size_t> rest;
    for (size_t k = 0; k < g_items.size(); k++)
        if (!taken[k]) rest.push_back(k);
    std::stable_sort(rest.begin(), rest.end(), [](size_t x, size_t y) { return g_items[x].pos < g_items[y].pos; });
    for (size_t k : rest) {
        Item& it = g_items[k];
        it.seq = ++seq;
        it.to = RECT{0, 0, 0, 0};
        if (it.strip) {
            lastPos += 1000;
            it.pos = lastPos;
            it.stacked = false;
            it.stackSet = true;
        }
    }
    std::stable_sort(g_items.begin(), g_items.end(), [](const Item& x, const Item& y) { return x.seq < y.seq; });
    g_seqNext = std::max<long>(g_seqNext, seq);
    Wh_Log(L"Arrangement %d brought back: %d of %d windows placed", slot, placed, (int)wants.size());
    Retile();
    NotifyArrangement(2, slot);
}

static void OnHotkey(int id) {
    if (id > HK_ARR_SAVE && id <= HK_ARR_SAVE + 3) {
        SaveArrangement(id - HK_ARR_SAVE);
        return;
    }
    if (id > HK_ARR_LOAD && id <= HK_ARR_LOAD + 3) {
        LoadArrangement(id - HK_ARR_LOAD);
        return;
    }
    if (id == HK_ESC || id == HK_ESC_ALT || id == HK_ESC_WIN || id == HK_ESC_CTRLALT) {
        // Esc com o menu radial ou o redimensionamento pelo mouse em curso: cancela (a tecla não chega ao app)
        if (g_radial.active) {
            g_mouseCanceled = true;
            RadialEnd(false);
        }
        if (g_mres.active) {
            g_mresCanceled = true;
            MouseResizeFinish(false);
        }
        if (g_mmove.active) {
            g_mmoveCanceled = true;
            MouseMoveFinish(false);
        }
        return;
    }
    HWND fg = GetForegroundWindow();
    switch (id) {
        case HK_FLOAT: {
            int i = FindItem(fg);
            {
                wchar_t cls[64] = L"", ttl[48] = L"";
                GetClassNameW(fg, cls, 64);
                GetWindowTextW(fg, ttl, 48);
                Wh_Log(L"Float/tile shortcut: focused window [%s] \"%s\" %s", cls, ttl, i < 0 ? L"(outside the grid)" : (g_items[i].floating ? L"(floating)" : L"(in the grid)"));
            }
            if (i < 0) {
                OnAdd(fg);
                i = FindItem(fg);
                if (i < 0) {
                    Wh_Log(L"Float/tile shortcut: this window can't join the grid (see 'Ignored' in the log)");
                    return;
                }
            } else {
                g_items[i].floating = !g_items[i].floating;
            }
            if (!g_items[i].floating) {
                g_items[i].to = RECT{0, 0, 0, 0};
                // never had a place in the row (it floated from the start, e.g. a small window): the end, like a new one
                if (g_items[i].strip && g_stripCont && g_items[i].pos == 0) g_items[i].pos = StripPosEnd(&g_items[i]);
            }
            Retile();
            break;
        }
        case HK_MONOCLE:
            g_monocle = !g_monocle;
            for (auto& it : g_items) it.to = RECT{0, 0, 0, 0};
            Retile();
            break;
        case HK_LAYOUT: {
            if (StripActive()) {  // na área sem fim, troca só o layout do trecho à vista
                StripAction(6);
                break;
            }
            int cur = g_layoutRt >= 0 ? g_layoutRt : g_cfg.layout;
            g_layoutRt = (cur + 1) % 6;
            ResetWeights();
            for (auto& it : g_items) { it.lW = it.lH = 0; it.learned = 0; }  // descarta mínimos aprendidos (podem ter sido tamanhos transitórios)
            for (auto& it : g_items) it.to = RECT{0, 0, 0, 0};
            Retile();
            break;
        }
        // na faixa contínua: ←/→ mudam a janela de lugar na fila, ↑/↓ a deixam mais larga ou mais estreita
        case HK_UP: if (StripActive() && g_stripCont && FindItem(fg) >= 0 && g_items[FindItem(fg)].strip) StripAction(9); else SwapFocusedDir(0); break;
        case HK_LEFT: if (StripActive() && g_stripCont && FindItem(fg) >= 0 && g_items[FindItem(fg)].strip) StripAction(5); else SwapFocusedDir(1); break;
        case HK_RIGHT: if (StripActive() && g_stripCont && FindItem(fg) >= 0 && g_items[FindItem(fg)].strip) StripAction(4); else SwapFocusedDir(2); break;
        case HK_DOWN: if (StripActive() && g_stripCont && FindItem(fg) >= 0 && g_items[FindItem(fg)].strip) StripAction(10); else SwapFocusedDir(3); break;
        // colunas como no niri: ←/→ põem a janela na coluna vizinha ou a tiram da coluna, ↑/↓ a sobem ou descem nela
        case HK_STK_LEFT: case HK_STK_RIGHT: case HK_STK_UP: case HK_STK_DOWN:
            if (StripActive() && g_stripCont)
                StripAction(id == HK_STK_LEFT ? 11 : id == HK_STK_RIGHT ? 12 : id == HK_STK_UP ? 13 : 14);
            break;
        case HK_RETILE:
            ResetWeights();
            for (auto& it : g_items) { it.lW = it.lH = 0; it.learned = 0; }
            for (auto& it : g_items) { it.floating = false; it.to = RECT{0, 0, 0, 0}; }
            Retile();
            break;
    }
}

// ---------------------------------------------------------------------------
// Thread de trabalho
// ---------------------------------------------------------------------------

// ---------------------------------------------------------------------------
// Ritmo dos quadros
// ---------------------------------------------------------------------------

#ifndef CREATE_WAITABLE_TIMER_HIGH_RESOLUTION
#define CREATE_WAITABLE_TIMER_HIGH_RESOLUTION 0x00000002
#endif

static HANDLE g_frameTimer = nullptr;
static double g_nextFrame = 0;

static BOOL CALLBACK MaxHzProc(HMONITOR m, HDC, LPRECT, LPARAM lp) {
    MONITORINFOEXW mi{};
    mi.cbSize = sizeof(mi);
    if (!GetMonitorInfoW(m, &mi)) return TRUE;
    DEVMODEW dm{};
    dm.dmSize = sizeof(dm);
    if (EnumDisplaySettingsW(mi.szDevice, ENUM_CURRENT_SETTINGS, &dm) && dm.dmDisplayFrequency > 1) {
        int* best = (int*)lp;
        *best = std::max<int>(*best, (int)dm.dmDisplayFrequency);
    }
    return TRUE;
}

// Intervalo entre quadros em ms; 0 = sincronizar com o DWM.
static double FrameIntervalMs() {
    int hz = g_cfg.hz;
    if (hz < 0) {
        int best = 0;
        EnumDisplayMonitors(nullptr, nullptr, MaxHzProc, (LPARAM)&best);
        hz = best >= 30 ? best : 60;
        Wh_Log(L"Highest refresh rate found: %d Hz", hz);
    }
    return hz > 0 ? 1000.0 / hz : 0.0;
}

static double g_intervalMs = 0;  // calculado ao iniciar e quando as configurações mudam
static void UpdateInterval() { g_intervalMs = FrameIntervalMs(); }

static void WaitFrame() {
    double interval = g_intervalMs;
    if (interval <= 0.0) {
        g_nextFrame = 0;
        if (FAILED(DwmFlush())) Sleep(8);  // DWM indisponível
        return;
    }
    double now = NowMs();
    if (g_nextFrame < now - interval * 4) g_nextFrame = now;  // atrasou muito: ressincroniza
    g_nextFrame += interval;
    double wait = g_nextFrame - NowMs();
    if (wait <= 0.2) return;
    if (g_frameTimer) {
        LARGE_INTEGER due;
        due.QuadPart = -(LONGLONG)(wait * 10000.0);  // 100 ns, relativo
        if (SetWaitableTimer(g_frameTimer, &due, 0, nullptr, nullptr, FALSE)) {
            WaitForSingleObject(g_frameTimer, 100);
            return;
        }
    }
    Sleep((DWORD)wait);
}

// Estatísticas (só aparecem no log do Windhawk, quando o registro está ligado)
static struct {
    int frames = 0;
    double start = 0, last = 0, maxDt = 0, maxCost = 0;
    double maxPump = 0, maxPend = 0, maxVerify = 0, maxWait = 0;
} g_stats;

static void StatsFrame(double begin, double cost) {
    if (g_stats.frames == 0) g_stats.start = begin;
    else g_stats.maxDt = std::max(g_stats.maxDt, begin - g_stats.last);
    g_stats.last = begin;
    g_stats.maxCost = std::max(g_stats.maxCost, cost);
    g_stats.frames++;
}

static void StatsFlush() {
    if (g_stats.frames > 1) {
        double total = g_stats.last - g_stats.start;
        Wh_Log(L"Animation: %d frames in %.0f ms (average %.1f ms/frame, worst gap %.1f ms, worst window-move cost %.1f ms; slowest phases: messages %.1f, new %.1f, check %.1f, wait %.1f ms)",
               g_stats.frames, total, total / (g_stats.frames - 1), g_stats.maxDt, g_stats.maxCost,
               g_stats.maxPump, g_stats.maxPend, g_stats.maxVerify, g_stats.maxWait);
    }
    g_stats = {};
}

static BOOL CALLBACK EnumProc(HWND h, LPARAM) {
    if (IsManageable(h) && FindItem(h) < 0) {
        Item it;
        it.h = h;
        it.fresh = false;  // janelas que já existiam não "entram"; só se ajustam
        it.mon = EntryMon(h);
        GetWindowRect(h, &it.cur);
        it.to = RECT{0, 0, 0, 0};
        if (IsZoomed(h)) {
            // já estava maximizada quando o mod carregou: devolve ao modo normal para entrar na grade
            it.zoomed = true;
            if (!g_cfg.keepMaximized) ShowWindowAsync(h, SW_RESTORE);
        }
        {
            wchar_t cls[64] = L"", ttl[48] = L"";
            GetClassNameW(h, cls, 64);
            GetWindowTextW(h, ttl, 48);
            Wh_Log(L"Window already open [%s] \"%s\"%s", cls, ttl, it.zoomed ? L" (was maximized)" : L"");
        }
        it.seq = ++g_seqNext;
        g_items.push_back(it);
    }
    return TRUE;
}

// ---------------------------------------------------------------------------
// Mudanças de tela (monitor conectado/removido, resolução, barra de tarefas movida ou com ocultar
// automaticamente): o Windows avisa por mensagens enviadas a janelas de nível superior, então a
// thread de trabalho tem uma janela invisível só para recebê-las e refazer a grade.
// ---------------------------------------------------------------------------

static ULONGLONG g_displayAt = 0;  // quando refazer a grade depois de uma mudança de tela (0 = nada pendente)
static HWND g_watcher = nullptr;

static LRESULT CALLBACK WatcherProc(HWND h, UINT m, WPARAM w, LPARAM l) {
    if (m == WM_DISPLAYCHANGE || (m == WM_SETTINGCHANGE && w == SPI_SETWORKAREA)) {
        // espera o Windows terminar de reposicionar as janelas (monitores que acordam chegam um de cada vez)
        g_displayAt = GetTickCount64() + 800;
        return 0;
    }
    if (m == WM_POWERBROADCAST && (w == PBT_APMRESUMEAUTOMATIC || w == PBT_APMRESUMESUSPEND)) {
        // back from sleep: monitors and work areas may have changed with no WM_DISPLAYCHANGE at all
        g_displayAt = GetTickCount64() + 2000;
        return TRUE;
    }
    return DefWindowProcW(h, m, w, l);
}

static void CreateWatcher() {
    WNDCLASSW wc{};
    wc.lpfnWndProc = WatcherProc;
    wc.hInstance = THIS_INSTANCE;
    wc.lpszClassName = L"EndlessDesktop_DisplayWatcher";
    RegisterClassW(&wc);
    g_watcher = CreateWindowExW(WS_EX_TOOLWINDOW | WS_EX_NOACTIVATE, wc.lpszClassName, L"", WS_POPUP, 0, 0, 0, 0,
                                nullptr, nullptr, wc.hInstance, nullptr);
    if (!g_watcher) Wh_Log(L"Could not create the window that watches display changes (error %lu)", GetLastError());
}

static void DestroyWatcher() {
    if (g_watcher) { DestroyWindow(g_watcher); g_watcher = nullptr; }
    UnregisterClassW(L"EndlessDesktop_DisplayWatcher", THIS_INSTANCE);
}

static void RunDisplayRetile() {
    if (!g_displayAt || GetTickCount64() < g_displayAt) return;
    g_displayAt = 0;
    // o monitor guardado em cada janela pode ter deixado de existir: relê de onde a janela está agora
    for (auto& it : g_items) {
        // janelas da faixa podem estar fora de todos os monitores: continuam no principal
        it.mon = (it.strip && StripActive()) ? PrimaryMon() : MonitorFromWindow(it.h, MONITOR_DEFAULTTONEAREST);
        it.to = RECT{0, 0, 0, 0};
    }
    for (auto& e : g_minimized) {
        MONITORINFO mi{sizeof(mi)};
        if (!GetMonitorInfoW(e.mon, &mi)) e.mon = MonitorFromWindow(e.h, MONITOR_DEFAULTTOPRIMARY);
        e.last = RECT{0, 0, 0, 0};
    }
    Wh_Log(L"Display change detected: rearranging the grid");
    Retile();
    if (g_canvasActive) idesk::RequestDisplayChanged();
}

// Atalhos que o RegisterHotKey recusou (erro 1409: o Windows ou outro programa já os registrou, como o
// Win+Alt+Seta para cima). Um gancho de teclado de baixo nível os captura antes do sistema e avisa a thread
// de trabalho (sempre que há um atalho recusado; o README explica).
// O gancho roda numa thread própria que só bombeia mensagens: cada tecla do sistema espera o retorno do
// callback, e a thread de trabalho passa longos trechos sem bombear (animação, SendMessageTimeout...).
static const UINT WM_APP_LLHK = WM_APP + 2;
static std::vector<HotkeyDef> g_hookKeys;  // só a thread do gancho lê; quem as escreve é a de trabalho, com o gancho parado
static DWORD g_hookTarget = 0;             // thread de trabalho, que recebe WM_APP_LLHK
static int g_hookHeldId = 0;               // só a thread do gancho usa (evita repetir ao segurar a tecla)
static HANDLE g_hookThreadH = nullptr;
static DWORD g_hookThreadId = 0;

static bool KeyIsDown(int vk) { return (GetAsyncKeyState(vk) & 0x8000) != 0; }

static LRESULT CALLBACK LowLevelKbProc(int code, WPARAM wp, LPARAM lp) {
    if (code == HC_ACTION) {
        const KBDLLHOOKSTRUCT* k = (const KBDLLHOOKSTRUCT*)lp;
        if (!(k->flags & LLKHF_INJECTED)) {  // ignora o que o próprio mod injeta
            const bool down = wp == WM_KEYDOWN || wp == WM_SYSKEYDOWN;
            const bool up = wp == WM_KEYUP || wp == WM_SYSKEYUP;
            for (const auto& hk : g_hookKeys) {
                if (k->vkCode != hk.vk) continue;
                if (down) {
                    UINT now = 0;
                    if (KeyIsDown(VK_CONTROL)) now |= MOD_CONTROL;
                    if (KeyIsDown(VK_MENU)) now |= MOD_ALT;
                    if (KeyIsDown(VK_SHIFT)) now |= MOD_SHIFT;
                    if (KeyIsDown(VK_LWIN) || KeyIsDown(VK_RWIN)) now |= MOD_WIN;
                    if (now != (hk.mods & 0xF)) continue;  // só vale com exatamente esses modificadores
                    if (g_hookHeldId != hk.id) {
                        g_hookHeldId = hk.id;
                        PostThreadMessageW(g_hookTarget, WM_APP_LLHK, (WPARAM)hk.id, 0);
                        // tecla "vazia" no meio da combinação: impede que soltar Win/Alt abra o menu Iniciar ou a barra de menus
                        INPUT in[2] = {};
                        in[0].type = in[1].type = INPUT_KEYBOARD;
                        in[0].ki.wVk = in[1].ki.wVk = 0xFF;
                        in[1].ki.dwFlags = KEYEVENTF_KEYUP;
                        SendInput(2, in, sizeof(INPUT));
                    }
                    return 1;  // engole a tecla: o Windows não a recebe
                }
                if (up && g_hookHeldId == hk.id) { g_hookHeldId = 0; return 1; }
            }
        }
    }
    return CallNextHookEx(nullptr, code, wp, lp);
}

struct HookStart { HANDLE ready; bool ok; };

static DWORD WINAPI HookThread(LPVOID param) {
    HookStart* st = (HookStart*)param;
    MSG msg;
    PeekMessageW(&msg, nullptr, WM_USER, WM_USER, PM_NOREMOVE);  // cria a fila de mensagens antes de avisar
    HHOOK hook = SetWindowsHookExW(WH_KEYBOARD_LL, LowLevelKbProc, THIS_INSTANCE, 0);
    if (!hook) Wh_Log(L"Could not install the keyboard hook (error %lu)", GetLastError());
    st->ok = hook != nullptr;
    SetEvent(st->ready);  // st deixa de valer a partir daqui
    if (!hook) return 0;
    while (GetMessageW(&msg, nullptr, 0, 0) > 0) {
        TranslateMessage(&msg);
        DispatchMessageW(&msg);
    }
    UnhookWindowsHookEx(hook);
    return 0;
}

// Chamadas só pela thread de trabalho. g_hookKeys já deve estar preenchida.
static void StartHookThread() {
    g_hookTarget = GetCurrentThreadId();
    g_hookHeldId = 0;
    HookStart st{CreateEventW(nullptr, TRUE, FALSE, nullptr), false};
    if (!st.ready) { g_hookKeys.clear(); return; }
    g_hookThreadH = CreateThread(nullptr, 0, HookThread, &st, 0, &g_hookThreadId);
    if (g_hookThreadH) WaitForSingleObject(st.ready, INFINITE);  // a thread só instala o gancho e sinaliza
    CloseHandle(st.ready);
    if (!g_hookThreadH || !st.ok) {
        if (g_hookThreadH) { WaitForSingleObject(g_hookThreadH, INFINITE); CloseHandle(g_hookThreadH); }
        g_hookThreadH = nullptr;
        g_hookKeys.clear();
    }
}

static void StopHookThread() {
    if (g_hookThreadH) {
        do {
            PostThreadMessageW(g_hookThreadId, WM_QUIT, 0, 0);
        } while (WaitForSingleObject(g_hookThreadH, 100) == WAIT_TIMEOUT);
        CloseHandle(g_hookThreadH);
        g_hookThreadH = nullptr;
    }
    g_hookKeys.clear();
    g_hookHeldId = 0;
}

// ---- gancho de mouse do menu radial (só existe quando a opção está ligada) ----
static const UINT WM_APP_MOUSE = WM_APP + 3;
// Retângulos das janelas que o mod administra, para o gancho decidir na hora: um clique fora de todos eles
// passa intocado (sem ser segurado e reenviado). A thread de trabalho atualiza a lista; o gancho só lê.
static std::mutex g_mhRectsLock;
static std::vector<RECT> g_mhRects;

// O ponto está sobre alguma janela administrada (da grade ou solta)?
static bool MousePointOverManaged(POINT pt) {
    std::lock_guard<std::mutex> lock(g_mhRectsLock);
    for (const RECT& r : g_mhRects)
        if (PtInRect(&r, pt)) return true;
    return false;
}

static int g_mhMode = 0;         // cópias de g_mouseMode / g_resizeMouse / g_moveMouse lidas pela thread
static bool g_mhResize = false;  // do gancho (escritas com o gancho parado)
static bool g_mhMove = false;
static UINT g_mhDragMods = MOD_ALT;
static WPARAM g_mhUpMsg = 0;     // só a thread do gancho usa: mensagem de "soltar" do botão que ela segurou (0 = nenhum)
static WPARAM g_mhUpCode = 0;    // o que avisar à thread de trabalho quando esse botão for solto
static DWORD g_mhTarget = 0;
static HANDLE g_mhThreadH = nullptr;
static DWORD g_mhThreadId = 0;

// Alt ou Win pressionado e solto sem nenhuma outra tecla abre a barra de menus do app ou o menu Iniciar.
// Como o clique que viria no meio foi segurado, injeta uma tecla "vazia" para o Windows não ver a tecla sozinha.
static void MouseHookDummyKey() {
    INPUT in[2] = {};
    in[0].type = INPUT_KEYBOARD;
    in[1].type = INPUT_KEYBOARD;
    in[0].ki.wVk = 0xFF;
    in[1].ki.wVk = 0xFF;
    in[1].ki.dwFlags = KEYEVENTF_KEYUP;
    SendInput(2, in, sizeof(INPUT));
}

// Avisos à thread de trabalho (wParam de WM_APP_MOUSE): 1/0 = menu radial pressionado/solto, 3/2 = redimensionar,
// 5/4 = mover.
static LRESULT CALLBACK LowLevelMouseProc(int code, WPARAM wp, LPARAM lp) {
    if (code != HC_ACTION) return CallNextHookEx(nullptr, code, wp, lp);
    const MSLLHOOKSTRUCT* m = (const MSLLHOOKSTRUCT*)lp;
    if (m->flags & LLMHF_INJECTED) return CallNextHookEx(nullptr, code, wp, lp);
    // the release of the radial button can be lost (secure desktop, a restart): with no button held, the
    // gesture is over and the wheel is the wheel again
    if (g_ringNav && !g_ringOpen && GetAsyncKeyState(VK_LBUTTON) >= 0 && GetAsyncKeyState(VK_RBUTTON) >= 0 &&
        GetAsyncKeyState(VK_MBUTTON) >= 0)
        g_ringNav = false;
    if ((wp == WM_MOUSEWHEEL || wp == WM_MOUSEHWHEEL) && g_canvasActive && (g_ringOpen || g_ringNav)) {
        int d = (short)HIWORD(m->mouseData);
        if (wp == WM_MOUSEWHEEL) d = -d;  // roda para baixo = próxima tela; inclinar para a direita também
        PostThreadMessageW(g_mhTarget, WM_APP_MOUSE, 10, (LPARAM)d);
        return 1;
    }
    if (g_mhUpMsg && wp == g_mhUpMsg) {
        g_mhUpMsg = 0;
        // clique fora da grade, já devolvido ao app: o "soltar" verdadeiro segue normalmente
        if (g_mhPassUp.exchange(false)) return CallNextHookEx(nullptr, code, wp, lp);
        PostThreadMessageW(g_mhTarget, WM_APP_MOUSE, g_mhUpCode, 0);
        return 1;
    }
    if (g_mhUpMsg || (wp != WM_LBUTTONDOWN && wp != WM_MBUTTONDOWN && wp != WM_RBUTTONDOWN)) {
        return CallNextHookEx(nullptr, code, wp, lp);
    }
    // fora das janelas administradas (área de trabalho, barra de tarefas, outros apps) o clique segue intocado
    // fora das janelas da grade, só Alt + mouse (mover/redimensionar) vale, e só sobre uma janela comum
    const bool overGrid = MousePointOverManaged(m->pt);
    if (!overGrid && !((g_mhMove && wp == WM_LBUTTONDOWN) || (g_mhResize && wp == WM_RBUTTONDOWN)))
        return CallNextHookEx(nullptr, code, wp, lp);
    UINT now = 0;
    if (KeyIsDown(VK_CONTROL)) now |= MOD_CONTROL;
    if (KeyIsDown(VK_MENU)) now |= MOD_ALT;
    if (KeyIsDown(VK_SHIFT)) now |= MOD_SHIFT;
    if (KeyIsDown(VK_LWIN) || KeyIsDown(VK_RWIN)) now |= MOD_WIN;
    auto freeAt = [&] {
        HWND w = WindowFromPoint(m->pt);
        return FreeMovable(w ? GetAncestor(w, GA_ROOT) : nullptr);
    };
    if (g_mhResize && wp == WM_RBUTTONDOWN && now == g_mhDragMods && (overGrid || freeAt())) {
        g_mhUpMsg = WM_RBUTTONUP;
        g_mhUpCode = 2;
        PostThreadMessageW(g_mhTarget, WM_APP_MOUSE, 3, 0);
        MouseHookDummyKey();
        return 1;  // segura o clique; ele é devolvido depois se não houver arrasto
    }
    // Alt + botão esquerdo: mover uma janela solta, ou arrancar da grade uma janela presa (a thread de
    // trabalho confere a janela exata e, se não for o caso, entrega o clique ao menu radial ou o devolve ao app)
    if (g_mhMove && wp == WM_LBUTTONDOWN && now == g_mhDragMods && (overGrid || freeAt())) {
        g_mhUpMsg = WM_LBUTTONUP;
        g_mhUpCode = 4;
        PostThreadMessageW(g_mhTarget, WM_APP_MOUSE, 5, 0);
        MouseHookDummyKey();
        return 1;
    }

    if (!overGrid) return CallNextHookEx(nullptr, code, wp, lp);  // o menu radial é só para janelas da grade
    WPARAM wantDown = 0, wantUp = 0;
    UINT wantMods = 0;
    if (g_mhMode == 1) {
        wantDown = WM_MBUTTONDOWN;
        wantUp = WM_MBUTTONUP;
    } else if (g_mhMode == 2 || g_mhMode == 3) {
        wantDown = WM_LBUTTONDOWN;
        wantUp = WM_LBUTTONUP;
        wantMods = g_mhMode == 2 ? MOD_ALT : MOD_WIN;
    } else if (g_mhMode == 4) {
        wantDown = WM_RBUTTONDOWN;
        wantUp = WM_RBUTTONUP;
    }
    if (wantDown && wp == wantDown && now == wantMods) {
        g_mhUpMsg = wantUp;
        g_mhUpCode = 0;
        PostThreadMessageW(g_mhTarget, WM_APP_MOUSE, 1, 0);
        if (wantMods) MouseHookDummyKey();
        return 1;  // segura o clique; ele é devolvido depois se nada for escolhido
    }
    return CallNextHookEx(nullptr, code, wp, lp);
}

static DWORD WINAPI MouseHookThread(LPVOID param) {
    HookStart* st = (HookStart*)param;
    MSG msg;
    PeekMessageW(&msg, nullptr, WM_USER, WM_USER, PM_NOREMOVE);
    HHOOK hook = SetWindowsHookExW(WH_MOUSE_LL, LowLevelMouseProc, THIS_INSTANCE, 0);
    if (!hook) Wh_Log(L"Could not install the mouse hook (error %lu)", GetLastError());
    st->ok = hook != nullptr;
    SetEvent(st->ready);  // st deixa de valer a partir daqui
    if (!hook) return 0;
    while (GetMessageW(&msg, nullptr, 0, 0) > 0) {
        TranslateMessage(&msg);
        DispatchMessageW(&msg);
    }
    UnhookWindowsHookEx(hook);
    return 0;
}

static void StopMouseHook() {
    if (g_mhThreadH) {
        do {
            PostThreadMessageW(g_mhThreadId, WM_QUIT, 0, 0);
        } while (WaitForSingleObject(g_mhThreadH, 100) == WAIT_TIMEOUT);
        CloseHandle(g_mhThreadH);
        g_mhThreadH = nullptr;
    }
    g_mhUpMsg = 0;
    g_mhMode = 0;
    g_mhResize = false;
    g_mhMove = false;
    g_ringNav = false;
    g_mhPassUp = false;
}

// Atualiza a lista de retângulos lida pelo gancho de mouse: onde cada janela administrada está e para onde
// está indo. Chamada pela thread de trabalho a cada volta do laço (no máximo ~20 vezes por segundo).
static void RefreshHookRects(bool force = false) {
    if (!force && !g_mhThreadH) return;
    static double last = 0;
    const double now = NowMs();
    if (!force && now - last < 50.0) return;
    last = now;
    std::vector<RECT> rects;
    rects.reserve(g_items.size());
    for (const auto& it : g_items) {
        RECT r{};
        // Só entram as janelas sobre as quais o mod de fato age: nenhum dos gestos mexe em janela maximizada
        // (que cobriria o monitor inteiro). As soltas entram: todos os gestos agem sobre elas.
        if (IsIconic(it.h) || IsZoomed(it.h) || !GetWindowRect(it.h, &r)) continue;
        if (!it.floating && it.to.right > it.to.left) UnionRect(&r, &r, &it.to);
        rects.push_back(r);
    }
    std::lock_guard<std::mutex> lock(g_mhRectsLock);
    g_mhRects.swap(rects);
}

// Chamada só pela thread de trabalho, com o gancho parado.
static void StartMouseHook() {
    if (g_mouseMode == 0 && !g_resizeMouse && !g_moveMouse) return;
    RefreshHookRects(true);
    g_mhMode = g_mouseMode;
    g_mhResize = g_resizeMouse;
    g_mhMove = g_moveMouse;
    g_mhDragMods = g_dragMods;
    g_mhTarget = GetCurrentThreadId();
    HookStart st{CreateEventW(nullptr, TRUE, FALSE, nullptr), false};
    if (!st.ready) return;
    g_mhThreadH = CreateThread(nullptr, 0, MouseHookThread, &st, 0, &g_mhThreadId);
    if (g_mhThreadH) WaitForSingleObject(st.ready, INFINITE);
    CloseHandle(st.ready);
    if (g_mhThreadH && !st.ok) {
        WaitForSingleObject(g_mhThreadH, INFINITE);
        CloseHandle(g_mhThreadH);
        g_mhThreadH = nullptr;
    }
    if (g_mhThreadH) Wh_Log(L"Mouse hook on (radial menu: mode %d; resize with Alt + right button: %d; move with Alt + left button: %d)", g_mouseMode, (int)g_resizeMouse, (int)g_moveMouse);
}

static void UnregisterHotkeys() {
    for (auto& k : g_keys) UnregisterHotKey(nullptr, k.id);
    g_keys.clear();
    StopHookThread();
    StopMouseHook();
}

// Registra os atalhos a partir das configurações; pode ser chamada de novo quando elas mudam.
static void RegisterHotkeys() {
    UnregisterHotkeys();
    g_keys.clear();
    if (g_gridOn) {  // sem a grade, nenhum atalho dela
        UINT mods = 0, vk = 0;
        // "Win+Alt" + uma seta: o mesmo leitor, com uma seta qualquer no fim
        if (ParseHotkey(GetStr(L"hotkeys.swap") + L"+Left", &mods, &vk))
            g_keys = {{HK_LEFT, mods, VK_LEFT}, {HK_RIGHT, mods, VK_RIGHT}, {HK_UP, mods, VK_UP}, {HK_DOWN, mods, VK_DOWN}};
        if (ParseHotkey(GetStr(L"hotkeys.monocle"), &mods, &vk)) g_keys.push_back({HK_MONOCLE, mods, vk});
        UINT m2, k2;
        if (ParseHotkey(GetStr(L"hotkeys.layout"), &m2, &k2)) g_keys.push_back({HK_LAYOUT, m2, k2});
        if (ParseHotkey(GetStr(L"hotkeys.retile"), &m2, &k2)) g_keys.push_back({HK_RETILE, m2, k2});
        if (ParseHotkey(GetStr(L"hotkeys.float"), &m2, &k2)) g_keys.push_back({HK_FLOAT, m2, k2});
        if (ParseHotkey(GetStr(L"hotkeys.arrangements") + L"+1", &m2, &k2)) {  // arrangements: + 1..3, and + Shift to save
            for (int n = 1; n <= 3; n++) {
                g_keys.push_back({HK_ARR_LOAD + n, m2, (UINT)('0' + n)});
                g_keys.push_back({HK_ARR_SAVE + n, m2 | MOD_SHIFT, (UINT)('0' + n)});
            }
        }
        if (ParseHotkey(GetStr(L"hotkeys.stack") + L"+Left", &m2, &k2)) {  // colunas como no niri (rolagem contínua)
            g_keys.push_back({HK_STK_LEFT, m2, VK_LEFT});
            g_keys.push_back({HK_STK_RIGHT, m2, VK_RIGHT});
            g_keys.push_back({HK_STK_UP, m2, VK_UP});
            g_keys.push_back({HK_STK_DOWN, m2, VK_DOWN});
        }
    }
    // a combination another program (often Windows itself) already registered is taken over by the keyboard
    // hook while the mod runs; the README says so
    for (auto& k : g_keys) {
        if (RegisterHotKey(nullptr, k.id, k.mods, k.vk)) {
            Wh_Log(L"Hotkey registered (id %d, key %u, modifiers %x)", k.id, k.vk, k.mods & 0xff);
        } else {
            DWORD err = GetLastError();
            if (err == ERROR_HOTKEY_ALREADY_REGISTERED) {
                g_hookKeys.push_back(k);
                Wh_Log(L"Hotkey (id %d, key %u, modifiers %x) already used by another program: taken over by the keyboard hook",
                       k.id, k.vk, k.mods & 0xff);
            } else
                Wh_Log(L"Hotkey (key %u) unavailable (error %lu)", k.vk, err);
        }
    }
    if (!g_hookKeys.empty()) StartHookThread();
    {
        const bool mouseOn = CfgBool(L"general.mouseOn");
        std::wstring rm = GetStr(L"mouse.radial");
        g_mouseMode = !mouseOn ? 0 : rm == L"middle" ? 1 : rm == L"altleft" ? 2 : rm == L"winleft" ? 3 : rm == L"right" ? 4 : 0;
        g_resizeMouse = mouseOn && CfgBool(L"mouse.resize");
        g_moveMouse = mouseOn && CfgBool(L"mouse.move");
        const std::wstring dk = GetStr(L"mouse.dragKey");
        g_dragMods = dk == L"win" ? MOD_WIN : dk == L"ctrlalt" ? (MOD_CONTROL | MOD_ALT) : MOD_ALT;
        StartMouseHook();
    }
}

static DWORD WINAPI Worker(LPVOID) {
    SetThreadDpiAwarenessContext(DPI_AWARENESS_CONTEXT_PER_MONITOR_AWARE_V2);
    MSG msg;
    PeekMessageW(&msg, nullptr, WM_USER, WM_USER, PM_NOREMOVE);  // cria a fila de mensagens
    // a gesture cut short by a restart of this thread doesn't carry over (the window would keep following the cursor)
    g_mres = MouseResize{};
    g_mmove = MouseMove{};

    HWINEVENTHOOK hooks[6] = {};
    hooks[0] = SetWinEventHook(EVENT_SYSTEM_FOREGROUND, EVENT_SYSTEM_FOREGROUND, nullptr, WinEventProc, 0, 0, WINEVENT_OUTOFCONTEXT);
    hooks[1] = SetWinEventHook(EVENT_SYSTEM_MOVESIZESTART, EVENT_SYSTEM_MOVESIZEEND, nullptr, WinEventProc, 0, 0, WINEVENT_OUTOFCONTEXT);
    hooks[2] = SetWinEventHook(EVENT_SYSTEM_MINIMIZESTART, EVENT_SYSTEM_MINIMIZEEND, nullptr, WinEventProc, 0, 0, WINEVENT_OUTOFCONTEXT);
    hooks[3] = SetWinEventHook(EVENT_OBJECT_DESTROY, EVENT_OBJECT_HIDE, nullptr, WinEventProc, 0, 0, WINEVENT_OUTOFCONTEXT);  // DESTROY, SHOW, HIDE
    hooks[4] = SetWinEventHook(EVENT_OBJECT_CLOAKED, EVENT_OBJECT_UNCLOAKED, nullptr, WinEventProc, 0, 0, WINEVENT_OUTOFCONTEXT);
    hooks[5] = SetWinEventHook(EVENT_OBJECT_LOCATIONCHANGE, EVENT_OBJECT_LOCATIONCHANGE, nullptr, WinEventProc, 0, 0, WINEVENT_OUTOFCONTEXT);

    RegisterHotkeys();

    UpdateInterval();
    g_frameTimer = CreateWaitableTimerExW(nullptr, nullptr, CREATE_WAITABLE_TIMER_HIGH_RESOLUTION, TIMER_ALL_ACCESS);
    if (!g_frameTimer) g_frameTimer = CreateWaitableTimerW(nullptr, FALSE, nullptr);

    CreateWatcher();
    EnumWindows(EnumProc, 0);
    Retile();
    UpdateBorder(GetForegroundWindow());

    // Loop: quando há animação, cada quadro é sincronizado com a atualização da tela (DwmFlush);
    // quando não há, a thread dorme até chegar uma mensagem.
    while (!g_stop) {
        double tA = NowMs();
        while (PeekMessageW(&msg, nullptr, 0, 0, PM_REMOVE)) {
            if (msg.message == WM_QUIT) { g_stop = true; break; }
            if (msg.message == WM_HOTKEY || msg.message == WM_APP_LLHK) {
                OnHotkey((int)msg.wParam);
            } else if (msg.message == WM_APP_FILL) {
                FillColumn((HWND)msg.wParam, (LONG)msg.lParam);
            } else if (msg.message == WM_APP_ARR) {
                if (msg.lParam) SaveArrangement((int)msg.wParam);
                else LoadArrangement((int)msg.wParam);
            } else if (msg.message == WM_APP_STRIP) {
                StripAction((int)msg.wParam, (HWND)msg.lParam);
            } else if (msg.message == WM_APP_SEGMOVE) {
                SegMove((HWND)msg.lParam, (int)msg.wParam);
            } else if (msg.message == WM_APP_ROWMOVE) {
                RowMove((HWND)msg.lParam, (HWND)msg.wParam);
            } else if (msg.message == WM_APP_ROWSTACK || msg.message == WM_APP_ROWSTACKUP) {
                RowStack((HWND)msg.lParam, (HWND)msg.wParam, msg.message == WM_APP_ROWSTACKUP);
            } else if (msg.message == WM_APP_ALTTAB) {
                AltTabPick((HWND)msg.lParam);
            } else if (msg.message == WM_APP_SEGLAYOUT) {
                SegCycleLayout((int)msg.wParam);
            } else if (msg.message == WM_APP_MOUSE) {
                if (msg.wParam == 10) OnRadialWheel((int)msg.lParam);
                else if (msg.wParam >= 4) OnMoveMouse(msg.wParam == 5);
                else if (msg.wParam >= 2) OnResizeMouse(msg.wParam == 3);
                else OnRadialMouse(msg.wParam == 1);
            } else if (msg.message == WM_APP_RELOAD) {
                Wh_Log(L"Settings changed: reloading");
                RadialEnd(false);
                MouseResizeFinish(false);
                MouseMoveFinish(true);
                if (g_live.active) {
                    LiveRestoreBase();
                    LiveEnd();
                }
                const bool keptMaximized = g_cfg.keepMaximized;
                LoadSettings();  // g_cfg and friends are only touched by this thread after startup
                UpdateInterval();
                RegisterHotkeys();  // atalhos novos valem na hora, sem reiniciar o mod
                {
                    // a lista de janelas ignoradas mudou: tira da grade as que passaram a constar nela...
                    std::vector<HWND> drop;
                    for (const auto& it : g_items) {
                        wchar_t cls[64] = L"";
                        GetClassNameW(it.h, cls, 64);
                        if (IsIgnored(it.h, cls) || (!g_cfg.ownedWindows && GetWindow(it.h, GW_OWNER)))
                            drop.push_back(it.h);  // (secondary windows too, when that option was turned off)
                    }
                    for (HWND h : drop) {
                        OnRemove(h);  // (registra a janela como "minimizada"; aqui ela só foi ignorada)
                        g_minimized.erase(std::remove_if(g_minimized.begin(), g_minimized.end(),
                                                         [&](const MinEntry& e) { return e.h == h; }),
                                          g_minimized.end());
                    }
                    EnumWindows(EnumProc, 0);  // ...e traz as que deixaram de constar
                    // só devolve as maximizadas à grade se foi essa a opção que o usuário acabou de desligar;
                    // salvar qualquer outra configuração não mexe nelas
                    if (keptMaximized && !g_cfg.keepMaximized)
                        for (const auto& it : g_items)
                            if (!it.floating && IsZoomed(it.h)) ShowWindowAsync(it.h, SW_RESTORE);
                }
                ResetWeights();
                for (auto& it : g_items) it.to = RECT{0, 0, 0, 0};
                UpdateBorder(GetForegroundWindow());
                Retile();
            } else {
                TranslateMessage(&msg);
                DispatchMessageW(&msg);
            }
        }
        if (g_stop) break;

        {
            // área de trabalho sem fim: enquanto desliza, cancela as animações da grade (a janela fica onde
            // está e volta a ser posicionada depois); quando para, refaz a grade da tela em que se está
            static long seenSeq = -1;
            if (g_canvasBusy) {
                for (auto& it : g_items) {
                    if (it.anim) {
                        it.anim = false;
                        it.to = RECT{0, 0, 0, 0};
                    }
                    it.verifyAt = 0;
                }
            } else {
                long seq = g_canvasSettleSeq;
                if (seq != seenSeq || g_canvasRetilePending) {
                    seenSeq = seq;
                    g_canvasRetilePending = false;
                    g_settleRetile = true;
                    Retile();
                    g_settleRetile = false;
                }
            }
        }
        double tB = NowMs();
        ProcessPending();
        double tC = NowMs();
        bool verifyPending = VerifyItems();
        double tD = NowMs();
        TickBorder();
        RadialTick();
        MouseResizeTick();
        MouseMoveTick();
        {
            // Enquanto o menu radial ou um gesto do mouse está em curso, Esc é registrado como atalho global:
            // assim ele cancela a ação sem chegar ao app que está sob o cursor. Os gestos com Alt (ou Win)
            // costumam estar com a tecla ainda pressionada, então Alt + Esc e Win + Esc também são registrados;
            // senão o Alt + Esc do Windows mandaria a janela ativa para trás das outras.
            static bool wanted = false;
            static bool grabbed[4] = {};
            static const struct { int id; UINT mods; } kEsc[4] = {
                {HK_ESC, 0}, {HK_ESC_ALT, MOD_ALT}, {HK_ESC_WIN, MOD_WIN}, {HK_ESC_CTRLALT, MOD_CONTROL | MOD_ALT}};
            const bool need = g_radial.active || g_mres.active || g_mmove.active;
            if (need != wanted) {
                wanted = need;
                for (int k = 0; k < 4; k++) {
                    if (need) {
                        grabbed[k] = RegisterHotKey(nullptr, kEsc[k].id, kEsc[k].mods, VK_ESCAPE) != 0;
                    } else if (grabbed[k]) {
                        UnregisterHotKey(nullptr, kEsc[k].id);
                        grabbed[k] = false;
                    }
                }
            }
        }
        RefreshHookRects();
        NativeLiveTick();
        RunScheduledRetile();
        RunDisplayRetile();
        if (AnyAnimating()) {
            double t0 = NowMs();
            StepAnimations();
            StatsFrame(t0, NowMs() - t0);
            g_stats.maxPump = std::max(g_stats.maxPump, tB - tA);
            g_stats.maxPend = std::max(g_stats.maxPend, tC - tB);
            g_stats.maxVerify = std::max(g_stats.maxVerify, tD - tC);
            double tW = NowMs();
            WaitFrame();
            g_stats.maxWait = std::max(g_stats.maxWait, NowMs() - tW);
        } else {
            StatsFlush();
            g_nextFrame = 0;
            DWORD wait = (g_pending.empty() && !verifyPending) ? INFINITE : 20;
            if (BorderAnimated()) wait = std::min<DWORD>(wait, 33);
            if (g_retileAt) wait = std::min<DWORD>(wait, 15);
            if (g_displayAt) wait = std::min<DWORD>(wait, 50);
            if (g_radial.active || g_mres.active) wait = std::min<DWORD>(wait, 16);
            if (g_mmove.active) wait = std::min<DWORD>(wait, 8);
            if (g_live.active) wait = std::min<DWORD>(wait, 8);
            MsgWaitForMultipleObjectsEx(0, nullptr, wait, QS_ALLINPUT, MWMO_INPUTAVAILABLE);
        }
    }

    // limpeza
    if (g_frameTimer) { CloseHandle(g_frameTimer); g_frameTimer = nullptr; }
    UnregisterHotkeys();
    for (auto h : hooks) if (h) UnhookWinEvent(h);
    if (g_borderHwnd) SetBorder(g_borderHwnd, false);  // a focused window outside the grid too
    g_borderHwnd = nullptr;
    for (auto& it : g_items) {
        SetBorder(it.h, false);
        if (it.cornerApplied >= 0 && it.cornerApplied != it.origCorner) {
            DWORD v = (DWORD)it.origCorner;
            DwmSetWindowAttribute(it.h, 33, &v, sizeof(v));
        }
    }
    DestroyOverlay();
    RadialEnd(false);
    MouseResizeFinish(false);
    RadialDestroyWindows();
    DestroyWatcher();
    // janelas ainda minimizadas voltam a ter a posição normal que tinham antes do mod
    for (auto& e : g_minimized) {
        WINDOWPLACEMENT wp{sizeof(wp)};
        if (e.haveOrig && IsWindow(e.h) && IsIconic(e.h) && GetWindowPlacement(e.h, &wp)) {
            wp.rcNormalPosition = e.orig;
            wp.flags |= WPF_ASYNCWINDOWPLACEMENT;
            wp.showCmd = SW_SHOWMINNOACTIVE;
            SetWindowPlacement(e.h, &wp);
        }
    }
    g_minimized.clear();
    g_items.clear();
    g_pending.clear();
    return 0;
}

namespace idesk {

// ---------------------------------------------------------------- settings

struct Settings {
    bool enabled = true;
    bool align = true;
    bool shiftWheel = true;
    bool horizontalWheel = true;
    bool middleDrag = true;
    bool hotkeys = true;
    bool followFocus = true;
    bool showIndicator = true;
    bool ignoreTopmost = true;
    int scrollStep = 240;
    std::wstring hkPrev, hkNext, hkHome, hkOverview, hkMoveNext, hkMovePrev, hkLock;
    int stop = 0;  // where scrolling stops: 0 = a whole segment, 1 = a window's edge, 2 = wherever it stops
    bool overview = true;
    bool ovSeamless = true;
    bool fluid = true;
    bool altTab = true;
    std::vector<std::wstring> excluded;
} g_set;

std::wstring Lower(std::wstring s) {
    for (auto& c : s) c = (wchar_t)towlower(c);
    return s;
}

std::wstring Trim(const std::wstring& s) {
    size_t a = s.find_first_not_of(L" \t\"");
    if (a == std::wstring::npos) return L"";
    size_t b = s.find_last_not_of(L" \t\"");
    return s.substr(a, b - a + 1);
}

std::wstring Str(PCWSTR name) { return ::CfgStr(name); }

void LoadSettings() {
    g_set.enabled = ::CfgBool(L"general.canvasOn");
    {
        const std::wstring st = ::CfgStr(L"endless.stop");
        g_set.stop = st == L"window" ? 1 : st == L"free" ? 2 : 0;
    }
    g_set.align = g_set.stop == 0;  // whole segments: the wheel jumps one segment per notch
    g_set.shiftWheel = ::CfgBool(L"endless.wheel");
    g_set.horizontalWheel = g_set.shiftWheel;
    g_set.middleDrag = ::CfgBool(L"endless.middleDrag");
    g_set.followFocus = ::CfgBool(L"endless.followFocus");
    g_set.showIndicator = ::CfgBool(L"endless.indicator");
    g_set.ignoreTopmost = true;
    g_set.scrollStep = 240;
    g_set.hkPrev = Str(L"hotkeys.prev");
    g_set.hkNext = Str(L"hotkeys.next");
    g_set.hkHome = Str(L"hotkeys.home");
    g_set.hkOverview = Str(L"hotkeys.overview");
    g_set.hkLock = Str(L"hotkeys.presentation");
    g_set.hkMoveNext = Str(L"hotkeys.moveNext");
    g_set.hkMovePrev = Str(L"hotkeys.movePrev");
    g_set.overview = ::CfgBool(L"endless.overview");
    g_set.ovSeamless = ::CfgBool(L"endless.seamless");
    g_set.fluid = true;
    g_set.altTab = ::CfgBool(L"endless.altTab");

    g_set.excluded.clear();
    std::wstring raw = Lower(Str(L"endless.pinned"));
    size_t i = 0;
    while (i <= raw.size()) {
        size_t j = raw.find_first_of(L";\n", i);
        if (j == std::wstring::npos) j = raw.size();
        std::wstring t = Trim(raw.substr(i, j - i));
        if (!t.empty()) {
            if (t.size() <= 4 || t.compare(t.size() - 4, 4, L".exe") != 0) t += L".exe";
            g_set.excluded.push_back(t);
        }
        i = j + 1;
    }
}

// ---------------------------------------------------------------- state

struct ManagedWin {
    RECT canvas{};    // window rect when the offset is 0
    RECT lastSet{};   // last rect this mod applied
    bool iconic = false;
    bool parked = false;
    bool hasCanvas = false;
    bool strip = false;  // the grid owns it (also while it is minimized and out of the grid)
    ULONGLONG stripLostAt = 0;  // when a grid window came back and is not on the grid map yet
};

enum : UINT {
    WM_APP_SCROLLBY = WM_APP + 1,
    WM_APP_DRAG_BEGIN,
    WM_APP_DRAG_MOVE,
    WM_APP_DRAG_END,
    WM_APP_RELOAD,
    WM_APP_EXIT,
    WM_APP_PAGE,
    WM_APP_REVEAL,
    WM_APP_CLAMP,
    WM_APP_DISPLAY,
    WM_APP_SHIFTVIEW,
    WM_APP_ALTTABEND,
};

enum : UINT_PTR { TIMER_ANIM = 1, TIMER_HIDE, TIMER_FADE, TIMER_FOCUS, TIMER_REFOCUS, TIMER_ALTTAB, TIMER_WHEEL, TIMER_DISPLAY };
enum : int { HK_LEFT = 1, HK_RIGHT, HK_HOME, HK_OVERVIEW, HK_MOVENEXT, HK_MOVEPREV, HK_LOCK };

const wchar_t kMsgClass[] = L"EndlessDesktop_CanvasMsg";
const wchar_t kIndClass[] = L"EndlessDesktop_Indicator";
const int kParkGap = 64;
const ULONGLONG kSettleMs = 300;

HANDLE g_thread = nullptr;
HANDLE g_stopEvent = nullptr;
std::atomic<HWND> g_msgWnd{nullptr};
DWORD g_threadIdCanvas = 0;
HWND g_indWnd = nullptr;
HHOOK g_mouseHook = nullptr;
HWINEVENTHOOK g_fgHook = nullptr;
HWINEVENTHOOK g_moveHook = nullptr;
HWINEVENTHOOK g_minHook = nullptr;
HWINEVENTHOOK g_goneHook = nullptr;
HWINEVENTHOOK g_switchHook = nullptr;
HHOOK g_kbHook = nullptr;
std::atomic<bool> g_altTabSeen{false};
ULONG_PTR g_gdipToken = 0;
bool g_hotkeysRegistered = false;

std::unordered_map<HWND, ManagedWin> g_wins;
int g_offset = 0;
double g_current = 0;
double g_target = 0;
bool g_animating = false;
bool g_dragging = false;
int g_dragLastX = 0;
double g_dragVel = 0;
ULONGLONG g_dragLastTick = 0;
int g_iconicPending = 0;
ULONGLONG g_lastApplyTick = 0;
HWND g_userMoving = nullptr;
HWND g_focusPending = nullptr;
int g_indAlpha = 0;

std::atomic<bool> g_hookDragging{false};
std::atomic<int> g_hookDragX{0};
std::atomic<bool> g_dragMovePosted{false};

RECT g_primaryMon{};
RECT g_primaryWork{};
RECT g_virtual{};
std::vector<RECT> g_otherMons;

// Place of a strip window on the canvas, as laid out by the grid.
bool StripCanvas(HWND h, RECT* out) {
    std::lock_guard<std::mutex> lock(::g_stripLock);
    auto it = ::g_stripCanvas.find(h);
    if (it == ::g_stripCanvas.end()) return false;
    if (out) *out = it->second;
    return true;
}

// The visible part of a grid window on the canvas (without the invisible resize borders). The view lines up
// with this: lining up with the whole rectangle gave every window two stops a few pixels apart (one per side's
// invisible border), and the view hopped between them when it stopped.
RECT VisibleOf(HWND h, RECT outer) {
    RECT wr{}, fb{};
    if (GetWindowRect(h, &wr) && SUCCEEDED(DwmGetWindowAttribute(h, DWMWA_EXTENDED_FRAME_BOUNDS, &fb, sizeof(fb)))) {
        const LONG l = fb.left - wr.left, t = fb.top - wr.top, r = wr.right - fb.right, b = wr.bottom - fb.bottom;
        if (l >= 0 && l <= 48 && r >= 0 && r <= 48 && t >= 0 && t <= 48 && b >= 0 && b <= 48) {
            outer.left += l;
            outer.top += t;
            outer.right -= r;
            outer.bottom -= b;
        }
    }
    return outer;
}

bool StripVisible(HWND h, RECT* out) {
    RECT c;
    if (!StripCanvas(h, &c)) return false;
    if (out) *out = VisibleOf(h, c);
    return true;
}

// Tells the grid (worker thread) that the canvas started or stopped moving.
void NotifyGrid(bool busy) {
    bool was = ::g_canvasBusy.exchange(busy);
    if (!busy) ::g_canvasSettleSeq++;
    if (was != busy || !busy) PostThreadMessageW(::g_threadId, WM_NULL, 0, 0);
}

// ---------------------------------------------------------------- helpers

int RW(const RECT& r) { return r.right - r.left; }
int RH(const RECT& r) { return r.bottom - r.top; }

RECT Shifted(const RECT& r, int dx) {
    RECT t = r;
    OffsetRect(&t, dx, 0);
    return t;
}

bool Intersects(const RECT& a, const RECT& b) {
    RECT t;
    return IntersectRect(&t, &a, &b) != FALSE;
}

bool SameRect(const RECT& a, const RECT& b) { return EqualRect(&a, &b) != FALSE; }

BOOL CALLBACK MonEnumProc(HMONITOR mon, HDC, LPRECT, LPARAM) {
    MONITORINFO mi{sizeof(mi)};
    if (GetMonitorInfoW(mon, &mi)) {
        if (mi.dwFlags & MONITORINFOF_PRIMARY) {
            g_primaryMon = mi.rcMonitor;
            g_primaryWork = mi.rcWork;
        } else {
            g_otherMons.push_back(mi.rcMonitor);
        }
    }
    return TRUE;
}

void RefreshMonitors() {
    g_otherMons.clear();
    EnumDisplayMonitors(nullptr, nullptr, MonEnumProc, 0);
    g_virtual.left = GetSystemMetrics(SM_XVIRTUALSCREEN);
    g_virtual.top = GetSystemMetrics(SM_YVIRTUALSCREEN);
    g_virtual.right = g_virtual.left + GetSystemMetrics(SM_CXVIRTUALSCREEN);
    g_virtual.bottom = g_virtual.top + GetSystemMetrics(SM_CYVIRTUALSCREEN);
}

bool HitsOtherMonitor(const RECT& r) {
    for (const auto& m : g_otherMons)
        if (Intersects(r, m)) return true;
    return false;
}

bool HitsAnyMonitor(const RECT& r) {
    return Intersects(r, g_primaryMon) || HitsOtherMonitor(r);
}

bool CenterOnPrimary(const RECT& r) {
    POINT c{(r.left + r.right) / 2, (r.top + r.bottom) / 2};
    return PtInRect(&g_primaryMon, c) != FALSE;
}

std::wstring ProcessNameOf(HWND h) {
    DWORD pid = 0;
    GetWindowThreadProcessId(h, &pid);
    HANDLE p = OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION, FALSE, pid);
    if (!p) return L"";
    wchar_t buf[MAX_PATH];
    DWORD n = MAX_PATH;
    std::wstring r;
    if (QueryFullProcessImageNameW(p, 0, buf, &n)) {
        const wchar_t* s = wcsrchr(buf, L'\\');
        r = s ? s + 1 : buf;
    }
    CloseHandle(p);
    return Lower(r);
}

bool IsEligible(HWND h) {
    if (h == g_msgWnd.load() || h == g_indWnd || ::IsOwnWindow(h)) return false;
    if (!IsWindowVisible(h)) return false;
    if (GetAncestor(h, GA_ROOT) != h) return false;

    LONG st = GetWindowLongW(h, GWL_STYLE);
    LONG ex = GetWindowLongW(h, GWL_EXSTYLE);
    if (st & WS_CHILD) return false;
    if ((ex & WS_EX_TOOLWINDOW) && !(ex & WS_EX_APPWINDOW)) return false;
    if ((ex & WS_EX_NOACTIVATE) && !(ex & WS_EX_APPWINDOW)) return false;
    if (g_set.ignoreTopmost && (ex & WS_EX_TOPMOST)) return false;

    bool framed = (st & WS_CAPTION) == WS_CAPTION || (st & WS_THICKFRAME) ||
                  (ex & WS_EX_APPWINDOW);
    if (!framed) return false;

    BOOL cloaked = FALSE;
    DwmGetWindowAttribute(h, DWMWA_CLOAKED, &cloaked, sizeof(cloaked));
    if (cloaked) return false;

    wchar_t cls[96] = {};
    GetClassNameW(h, cls, 96);
    static const wchar_t* const kSkip[] = {
        L"Progman",
        L"WorkerW",
        L"Shell_TrayWnd",
        L"Shell_SecondaryTrayWnd",
        L"Windows.UI.Core.CoreWindow",
        L"XamlExplorerHostIslandWindow",
        L"NotifyIconOverflowWindow",
        L"TopLevelWindowForOverflowXamlIsland",
    };
    for (auto s : kSkip)
        if (!wcscmp(cls, s)) return false;

    RECT r;
    if (!GetWindowRect(h, &r) || RW(r) <= 0 || RH(r) <= 0) return false;

    // Borderless fullscreen (games, presentations, videos) stays put.
    if (!IsIconic(h) && (st & WS_CAPTION) != WS_CAPTION) {
        MONITORINFO mi{sizeof(mi)};
        if (GetMonitorInfoW(MonitorFromWindow(h, MONITOR_DEFAULTTONEAREST), &mi) &&
            r.left <= mi.rcMonitor.left && r.top <= mi.rcMonitor.top &&
            r.right >= mi.rcMonitor.right && r.bottom >= mi.rcMonitor.bottom)
            return false;
    }

    if (!g_set.excluded.empty()) {
        std::wstring name = ProcessNameOf(h);
        for (const auto& e : g_set.excluded)
            if (name == e) return false;
    }
    return true;
}

// A flag in the mod's storage that says some windows were moved off every screen. It's cleared once they have
// all been put back (RestoreAll); if the process ends without that, the next start puts them back.
std::atomic<bool> g_parkedNoted{false};
void NoteParked() {
    if (!g_parkedNoted.exchange(true)) Wh_SetIntValue(L"parked", 1);
}

void MoveWin(HWND h, int x, int y) {
    if (IsHungAppWindow(h)) return;
    SetWindowPos(h, nullptr, x, y, 0, 0,
                 SWP_NOSIZE | SWP_NOZORDER | SWP_NOACTIVATE | SWP_NOOWNERZORDER |
                     SWP_ASYNCWINDOWPOS);
}

bool Settled() { return GetTickCount64() - g_lastApplyTick > kSettleMs; }

// ---------------------------------------------------------------- canvas

BOOL CALLBACK SyncEnumProc(HWND h, LPARAM) {
    auto it = g_wins.find(h);
    if (it != g_wins.end()) {
        ManagedWin& w = it->second;
        bool wasIconic = w.iconic;
        w.iconic = IsIconic(h) != FALSE;
        if (w.iconic) w.stripLostAt = 0;
        if (w.iconic || h == g_userMoving) return TRUE;
        RECT sc;
        const bool onMap = StripCanvas(h, &sc);
        if (w.strip && !onMap) {
            // a grid window that came back: give the grid time to take it into the segment on screen;
            // if it does not (it was let loose, or went to another monitor), the canvas takes it over
            if (!w.stripLostAt) w.stripLostAt = GetTickCount64();
            if (GetTickCount64() - w.stripLostAt < 1500) return TRUE;
            w.strip = false;
            w.stripLostAt = 0;
            w.hasCanvas = false;
        }
        if (onMap) {
            w.stripLostAt = 0;
            // the grid decides where strip windows go
            w.canvas = sc;
            w.hasCanvas = true;
            w.strip = true;
            RECT r;
            if (GetWindowRect(h, &r)) w.lastSet = r;
            return TRUE;
        }

        RECT r;
        if (!GetWindowRect(h, &r)) return TRUE;
        if (!w.hasCanvas || (Settled() && !SameRect(r, w.lastSet))) {
            // Moved by the user or the app. If it was dragged to another
            // monitor, it is no longer part of the canvas.
            if (!wasIconic && !CenterOnPrimary(r) && HitsOtherMonitor(r)) {
                g_wins.erase(it);
                return TRUE;
            }
            w.canvas = Shifted(r, g_offset);
            w.lastSet = r;
            w.parked = false;
            w.hasCanvas = true;
        }
        return TRUE;
    }

    if (!IsEligible(h)) return TRUE;

    ManagedWin w;
    RECT sc;
    if (!IsIconic(h) && StripCanvas(h, &sc)) {
        // strip windows may be outside every monitor
        w.canvas = sc;
        GetWindowRect(h, &w.lastSet);
        w.hasCanvas = true;
        w.strip = true;
        g_wins[h] = w;
        return TRUE;
    }
    if (IsIconic(h)) {
        WINDOWPLACEMENT wp{sizeof(wp)};
        if (!GetWindowPlacement(h, &wp) || !CenterOnPrimary(wp.rcNormalPosition))
            return TRUE;
        w.iconic = true;
    } else {
        RECT r;
        GetWindowRect(h, &r);
        if (!CenterOnPrimary(r)) return TRUE;
        w.canvas = Shifted(r, g_offset);
        w.lastSet = r;
        w.hasCanvas = true;
    }
    g_wins[h] = w;
    return TRUE;
}

void Sync() {
    for (auto it = g_wins.begin(); it != g_wins.end();) {
        if (!IsWindow(it->first))
            it = g_wins.erase(it);
        else
            ++it;
    }
    EnumWindows(SyncEnumProc, 0);
}

bool SlideActive();
void ApplyOffset(int off, bool fixAway = false) {
    int delta = off - g_offset;
    if (!delta && !fixAway) return;

    for (auto it = g_wins.begin(); it != g_wins.end();) {
        HWND h = it->first;
        ManagedWin& w = it->second;
        if (!IsWindow(h)) {
            it = g_wins.erase(it);
            continue;
        }
        if (w.iconic || !w.hasCanvas || h == g_userMoving || (w.strip && !StripCanvas(h, nullptr))) {
            ++it;
            continue;
        }

        // grid windows: the place the grid gave them (the same one the slide copy shows), not a copy of it
        // that may be a step behind
        RECT cv = w.canvas;
        if (w.strip) StripCanvas(h, &cv);
        RECT a = Shifted(cv, -off);
        bool park = HitsOtherMonitor(a);
        if (park && w.strip) {
            std::lock_guard<std::mutex> lock(::g_stripLock);
            if (::g_stripNoPark.count(h)) park = false;  // maximizada no modo "onde parar": aparece cortada
        }
        int x = park ? g_virtual.left - RW(a) - kParkGap : a.left;
        RECT target{x, a.top, x + RW(a), a.bottom};
        // also when the window is not where it was last put (e.g. it came back from maximized to its old
        // place): before, only a different target moved it, and it showed up one wheel turn later
        RECT now{};
        const bool away = fixAway && GetWindowRect(h, &now) && (now.left != x || now.top != a.top);
        if (!SameRect(target, w.lastSet) || away) MoveWin(h, x, a.top);
        w.lastSet = target;
        w.parked = park;
        if (park) NoteParked();
        ++it;
    }

    g_iconicPending += delta;
    g_offset = off;
    ::g_canvasOffset = off;
    g_lastApplyTick = GetTickCount64();
}

void ScrollTo(double t);
int PageW();

// Without the grid (free canvas): moves a window by whole segments on the canvas. follow = the view slides
// with it (the shortcut); otherwise it just goes to its new place (a drop in the overview).
void MoveFreeBySegments(HWND h, int segs, bool follow) {
    if (!h || !segs) return;
    h = GetAncestor(h, GA_ROOT);
    auto it = g_wins.find(h);
    if (it == g_wins.end() || !it->second.hasCanvas || it->second.iconic || it->second.strip) return;
    ManagedWin& w = it->second;
    OffsetRect(&w.canvas, segs * (LONG)std::lround(PageW()), 0);
    if (follow) {
        ScrollTo(g_offset + segs * PageW());
        return;
    }
    RECT a = Shifted(w.canvas, -g_offset);
    bool park = HitsOtherMonitor(a);
    int x = park ? g_virtual.left - RW(a) - kParkGap : a.left;
    MoveWin(h, x, a.top);
    w.lastSet = RECT{x, a.top, x + RW(a), a.bottom};
    w.parked = park;
    if (park) NoteParked();
}

// Minimized windows: shift where they will reappear when restored.
void ApplyIconicPending() {
    if (!g_iconicPending) return;
    for (auto& [h, w] : g_wins) {
        if (!w.iconic || w.strip || !IsIconic(h) || IsHungAppWindow(h)) continue;  // grid windows: the grid places them
        WINDOWPLACEMENT wp{sizeof(wp)};
        if (!GetWindowPlacement(h, &wp)) continue;
        OffsetRect(&wp.rcNormalPosition, -g_iconicPending, 0);
        wp.showCmd = SW_SHOWMINNOACTIVE;
        wp.flags |= WPF_ASYNCWINDOWPLACEMENT;
        SetWindowPlacement(h, &wp);
    }
    g_iconicPending = 0;
}

bool CanvasExtent(long& l, long& r) {
    bool any = false;
    for (const auto& [h, w] : g_wins) {
        if (w.iconic || !w.hasCanvas) continue;
        if (!any) {
            l = w.canvas.left;
            r = w.canvas.right;
            any = true;
        } else {
            if (w.canvas.left < l) l = w.canvas.left;
            if (w.canvas.right > r) r = w.canvas.right;
        }
    }
    return any;
}

// Left/right of every segment on the canvas, as laid out by the grid (the last one is always empty).
bool StripEdges(std::vector<std::pair<LONG, LONG>>* out) {
    std::lock_guard<std::mutex> lock(::g_stripLock);
    *out = ::g_stripEdges;
    return !out->empty();
}

double ClampOffset(double t) {
    double W = RW(g_primaryWork);
    {
        // with segments, the view stays between the first one and the empty one at the end
        std::vector<std::pair<LONG, LONG>> e;
        if (StripEdges(&e)) {
            double lo = e.front().first - g_primaryWork.left;
            double hi = e.back().second - g_primaryWork.left - W;
            if (hi < lo) hi = lo;
            return t < lo ? lo : (t > hi ? hi : t);
        }
    }
    double lo, hi;
    long l, r;
    if (CanvasExtent(l, r)) {
        lo = l - g_primaryWork.left - W;
        hi = r - g_primaryWork.left;
    } else {
        lo = -W;
        hi = W;
    }
    double cur = g_offset;
    if (lo > 0) lo = 0;
    if (hi < 0) hi = 0;
    if (lo > cur) lo = cur;
    if (hi < cur) hi = cur;
    return t < lo ? lo : (t > hi ? hi : t);
}

// A segment's width: the whole screen or part of it ("Width of each segment").
int PageW() {
    const int W = RW(g_primaryWork) > 0 ? RW(g_primaryWork) : 1;
    return std::max(1, (int)std::lround(W * std::clamp((int)::g_cutPct, 20, 100) / 100.0));
}

// Offsets where a segment lines up with the screen. dir = 0: the nearest one to t;
// dir > 0 / < 0: the next one to the right / left of t.
double AlignedOffset(double t, int dir) {
    std::vector<std::pair<LONG, LONG>> e;
    if (!StripEdges(&e)) return ClampOffset(t);
    const double W = RW(g_primaryWork);
    std::vector<double> c;
    for (const auto& seg : e) {
        c.push_back(ClampOffset(seg.first - g_primaryWork.left));
        c.push_back(ClampOffset(seg.second - g_primaryWork.left - W));
    }
    std::sort(c.begin(), c.end());
    if (dir > 0) {
        for (double v : c) if (v > t + 2) return v;
        return c.back();
    }
    if (dir < 0) {
        for (auto i = c.rbegin(); i != c.rend(); ++i) if (*i < t - 2) return *i;
        return c.front();
    }
    double best = c.front();
    for (double v : c) if (std::fabs(v - t) < std::fabs(best - t)) best = v;
    return best;
}

bool Aligning() {
    std::vector<std::pair<LONG, LONG>> e;
    return g_set.align && StripEdges(&e);
}

double Target(double t) { return ClampOffset(t); }

// ---------------------------------------------------------------- indicator

void AddPill(Gdiplus::GraphicsPath& p, const Gdiplus::RectF& r) {
    float d = r.Height;
    if (r.Width <= d) {
        p.AddEllipse(r);
        return;
    }
    p.AddArc(r.X, r.Y, d, d, 90, 180);
    p.AddArc(r.X + r.Width - d, r.Y, d, d, 270, 180);
    p.CloseFigure();
}

void FillPill(Gdiplus::Graphics& g, const Gdiplus::RectF& r, const Gdiplus::Color& c) {
    Gdiplus::GraphicsPath p;
    AddPill(p, r);
    Gdiplus::SolidBrush b(c);
    g.FillPath(&b, &p);
}

void RenderIndicator() {
    if (!g_set.showIndicator || !g_indWnd) return;

    UINT dpi = GetDpiForWindow(g_indWnd);
    float s = dpi ? dpi / 96.0f : 1.0f;
    int W = RW(g_primaryWork);
    int tw = (int)(W * 0.26f);
    if (tw < (int)(220 * s)) tw = (int)(220 * s);
    if (tw > (int)(520 * s)) tw = (int)(520 * s);
    int th = (int)(22 * s);
    int x = g_primaryWork.left + (W - tw) / 2;
    int y = g_primaryWork.bottom - th - (int)(18 * s);

    BITMAPINFO bi{};
    bi.bmiHeader.biSize = sizeof(bi.bmiHeader);
    bi.bmiHeader.biWidth = tw;
    bi.bmiHeader.biHeight = -th;
    bi.bmiHeader.biPlanes = 1;
    bi.bmiHeader.biBitCount = 32;
    bi.bmiHeader.biCompression = BI_RGB;

    HDC screen = GetDC(nullptr);
    HDC mem = CreateCompatibleDC(screen);
    void* bits = nullptr;
    HBITMAP bmp = CreateDIBSection(mem, &bi, DIB_RGB_COLORS, &bits, nullptr, 0);
    HGDIOBJ old = SelectObject(mem, bmp);

    {
        Gdiplus::Graphics g(mem);
        g.SetSmoothingMode(Gdiplus::SmoothingModeAntiAlias);
        g.Clear(Gdiplus::Color(0, 0, 0, 0));

        float cy = th / 2.0f;
        float capH = 12 * s;
        Gdiplus::RectF cap(1, cy - capH / 2, (float)tw - 2, capH);
        FillPill(g, cap, Gdiplus::Color(135, 22, 22, 26));
        {
            Gdiplus::GraphicsPath p;
            AddPill(p, cap);
            Gdiplus::Pen pen(Gdiplus::Color(70, 255, 255, 255), 1.0f);
            g.DrawPath(&pen, &p);
        }

        double viewL = g_primaryWork.left + g_current;
        double viewR = viewL + W;
        double L = viewL, R = viewR;
        long el, er;
        if (CanvasExtent(el, er)) {
            if (el < L) L = el;
            if (er > R) R = er;
        }
        float pad = 4 * s;
        float inner = tw - 2 * pad;
        auto map = [&](double v) { return (float)(pad + (v - L) / (R - L) * inner); };

        for (const auto& [h, w] : g_wins) {
            if (w.iconic || !w.hasCanvas) continue;
            float x0 = map(w.canvas.left);
            float x1 = map(w.canvas.right);
            if (x1 - x0 < 3 * s) x1 = x0 + 3 * s;
            FillPill(g, Gdiplus::RectF(x0, cy - 1.5f * s, x1 - x0, 3 * s),
                     Gdiplus::Color(120, 255, 255, 255));
        }

        float t0 = map(viewL);
        float t1 = map(viewR);
        FillPill(g, Gdiplus::RectF(t0, cy - 3.5f * s, t1 - t0, 7 * s),
                 Gdiplus::Color(225, 255, 255, 255));
    }

    POINT pos{x, y};
    SIZE size{tw, th};
    POINT src{0, 0};
    BLENDFUNCTION bf{AC_SRC_OVER, 0, (BYTE)g_indAlpha, AC_SRC_ALPHA};
    UpdateLayeredWindow(g_indWnd, screen, &pos, &size, mem, &src, 0, &bf, ULW_ALPHA);
    if (!IsWindowVisible(g_indWnd)) {
        SetWindowPos(g_indWnd, HWND_TOPMOST, 0, 0, 0, 0,
                     SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE | SWP_SHOWWINDOW);
    }

    SelectObject(mem, old);
    DeleteObject(bmp);
    DeleteDC(mem);
    ReleaseDC(nullptr, screen);
}

void ShowIndicator() {
    if (!g_set.showIndicator || !g_indWnd) return;
    HWND mw = g_msgWnd.load();
    KillTimer(mw, TIMER_HIDE);
    KillTimer(mw, TIMER_FADE);
    g_indAlpha = 255;
    RenderIndicator();
}

void FadeTick() {
    g_indAlpha -= 26;
    if (g_indAlpha <= 0) {
        g_indAlpha = 0;
        KillTimer(g_msgWnd.load(), TIMER_FADE);
        ShowWindow(g_indWnd, SW_HIDE);
        return;
    }
    BLENDFUNCTION bf{AC_SRC_OVER, 0, (BYTE)g_indAlpha, AC_SRC_ALPHA};
    UpdateLayeredWindow(g_indWnd, nullptr, nullptr, nullptr, nullptr, nullptr, 0, &bf,
                        ULW_ALPHA);
}

// ---------------------------------------------------------------- scrolling

bool g_ovIsOpen = false;   // the overview is on screen
ULONGLONG g_holdViewUntil = 0;  // after a window in view is minimized/closed, focus changes do not slide
HWND g_ovHwnd = nullptr;


void BeginGesture() {
    if (!g_animating && !g_dragging) {
        RefreshMonitors();
        Sync();
        g_current = g_target = g_offset;
    }
}

bool g_alignPass = false;    // the current animation is already the alignment
bool g_userGesture = false;  // the movement came from the user (wheel, drag, hotkey), not from a correction

void OnSettle() {
    if (Aligning() && !g_alignPass && g_userGesture) {
        double a = AlignedOffset(g_offset, 0);
        if (std::fabs(a - g_offset) > 1) {
            g_alignPass = true;
            g_target = a;
            SetTimer(g_msgWnd.load(), TIMER_ANIM, 15, nullptr);
            g_animating = true;
            return;  // still moving: the grid waits for the real stop
        }
    }
    g_alignPass = false;
    g_userGesture = false;
    ApplyIconicPending();
    NotifyGrid(false);
    Wh_SetIntValue(L"offset", g_offset);
    if (g_set.showIndicator) SetTimer(g_msgWnd.load(), TIMER_HIDE, 900, nullptr);
}

void StartAnim() {
    NotifyGrid(true);
    if (!g_animating) {
        g_animating = true;
        SetTimer(g_msgWnd.load(), TIMER_ANIM, 15, nullptr);
    }
    ShowIndicator();
}

void AnimTick() {
    if (g_dragging) return;
    double diff = g_target - g_current;
    if (std::fabs(diff) < 0.6)
        g_current = g_target;
    else
        g_current += diff * 0.22;

    ApplyOffset((int)std::lround(g_current));
    RenderIndicator();

    if (g_current == g_target) {
        KillTimer(g_msgWnd.load(), TIMER_ANIM);
        g_animating = false;
        OnSettle();
    }
}

int g_wheelAcc = 0;
ULONGLONG g_wheelTick = 0;

// Offsets where a window's edge (with the grid's margin) lines up with the screen's edge, and the segments'.
// from = where the gesture started: the view moves on to the next edge in that direction (never back).
// Where the view can rest in "a window's edge" mode: each window's left edge at the screen's left, or its right
// edge at the screen's right (with the grid's margin), and the segments' edges. Also the windows' places, to
// measure what a stop leaves cut.
void SnapStops(std::vector<double>& c, std::vector<RECT>& wins) {
    UINT dpi = 96, dy = 96;
    GetDpiForMonitor(MonitorFromRect(&g_primaryMon, MONITOR_DEFAULTTOPRIMARY), MDT_EFFECTIVE_DPI, &dpi, &dy);
    const double margin = ::CfgInt(L"grid.padding") * dpi / 96.0, W = RW(g_primaryWork);
    auto add = [&](const RECT& r) {
        c.push_back(ClampOffset(r.left - margin - g_primaryWork.left));
        c.push_back(ClampOffset(r.right + margin - g_primaryWork.left - W));
    };
    std::vector<std::pair<HWND, RECT>> grid;
    {
        // only copy under the lock: ClampOffset (in add) takes the same lock, and taking it twice froze the mod
        std::lock_guard<std::mutex> lock(::g_stripLock);
        for (const auto& [h, r] : ::g_stripCanvas) grid.push_back({h, r});
    }
    for (const auto& [h, r] : grid) {  // the visible edges: one stop per side
        const RECT v = VisibleOf(h, r);
        add(v);
        wins.push_back(v);
    }
    for (const auto& [h, w] : g_wins)
        if (w.hasCanvas && !w.iconic && !w.strip) {
            add(w.canvas);
            wins.push_back(w.canvas);
        }
    std::vector<std::pair<LONG, LONG>> e;
    if (StripEdges(&e))
        for (const auto& seg : e) add(RECT{seg.first + (LONG)margin, 0, seg.second - (LONG)margin, 0});
}

// How much of the windows cut by the screen's edges would show with the view at v: a sliver of a window that
// is mostly off screen. 0 = every window on screen is whole.
double CutAt(double v, const std::vector<RECT>& wins) {
    const double W = RW(g_primaryWork), l = g_primaryWork.left + v, r = l + W;
    double cut = 0;
    for (const RECT& w : wins) {
        if (RW(w) >= W - 2) continue;  // wider than the screen: always cut, no stop helps
        const double vis = std::min<double>(w.right, r) - std::max<double>(w.left, l);
        if (vis > 2 && (w.left < l - 2 || w.right > r + 2)) cut += vis;
    }
    return cut;
}

// Among the stops near the chosen one, the one that leaves no window cut (or the smallest sliver), so the
// view doesn't rest with a strip of the next window showing at the other side of the screen.
double CleanStop(double best, double t, double from, double dir, const std::vector<double>& c,
                 const std::vector<RECT>& wins, const RECT* keep) {
    const double W = RW(g_primaryWork);
    auto keeps = [&](double v) {
        return !keep || (keep->left >= g_primaryWork.left + v - 1 && keep->right <= g_primaryWork.left + v + W + 1);
    };
    double bestCut = keeps(best) ? CutAt(best, wins) : 1e18;
    if (bestCut < 1) return best;
    const double reach = std::fabs(best - t) + W * 0.25;  // stay near where the gesture ended
    double pick = best;
    for (double v : c) {
        if (std::fabs(v - t) > reach || !keeps(v)) continue;
        if (dir != 0 && (v - from) * dir < 2) continue;  // never turn back
        const double cut = CutAt(v, wins);
        if (cut < bestCut - 1 || (std::fabs(cut - bestCut) <= 1 && std::fabs(v - t) < std::fabs(pick - t))) {
            bestCut = cut;
            pick = v;
        }
    }
    return pick;
}

double WindowSnap(double t, double from) {
    std::vector<double> c;
    std::vector<RECT> wins;
    SnapStops(c, wins);
    t = ClampOffset(t);
    if (c.empty()) return t;  // no window and no segment: nowhere to line up
    const double dir = t > from + 1 ? 1 : (t < from - 1 ? -1 : 0);
    if (dir == 0) {
        double best = c.front();
        for (double v : c)
            if (std::fabs(v - t) < std::fabs(best - t)) best = v;
        return CleanStop(best, t, from, 0, c, wins, nullptr);
    }
    // the first edge at or past where the wheel got to, so the view never turns back
    bool any = false;
    double best = t;
    for (double v : c) {
        if ((v - from) * dir < 2 || (v - t) * dir < -1) continue;
        if (!any || std::fabs(v - t) < std::fabs(best - t)) best = v;
        any = true;
    }
    if (any) return CleanStop(best, t, from, dir, c, wins, nullptr);
    // nothing further on (the end of the desktop): the farthest edge ahead
    for (double v : c)
        if ((v - from) * dir >= 2 && (!any || (v - best) * dir > 0)) {
            best = v;
            any = true;
        }
    return any ? best : t;
}

// Going to a window (focus, taskbar, Alt+Tab) in "a window's edge" mode: just enough to show it whole, but if
// that leaves a sliver of a neighbor, a nearby stop that keeps the window whole and the screen clean.
double CleanReveal(double t, const RECT& keep) {
    if (g_set.stop != 1) return t;
    std::vector<double> c;
    std::vector<RECT> wins;
    SnapStops(c, wins);
    if (c.empty()) return t;
    return CleanStop(t, t, t, 0, c, wins, &keep);
}

// In "a window's edge" mode, where the view will rest at v: if the windows in view don't add up to the screen's
// width, a sliver of the next window shows at one side. When that sliver is small (up to a fifth of the screen),
// the view lines up with the first whole window and the last whole one widens to reach the other edge, so no
// window is left cut. Returns where the view goes; the widening is asked of the grid's thread.
double FillSliver(double v) {
    if (g_set.stop != 1 || !::g_stripCont || !::StripActive()) return v;
    UINT dpi = 96, dy = 96;
    GetDpiForMonitor(MonitorFromRect(&g_primaryMon, MONITOR_DEFAULTTOPRIMARY), MDT_EFFECTIVE_DPI, &dpi, &dy);
    const double m = ::CfgInt(L"grid.padding") * dpi / 96.0, W = RW(g_primaryWork);
    std::vector<std::pair<HWND, RECT>> grid;
    {
        std::lock_guard<std::mutex> lock(::g_stripLock);
        for (const auto& [h, r] : ::g_stripCanvas) grid.push_back({h, r});
    }
    const double l = g_primaryWork.left + v, r = l + W;
    bool cut = false, any = false;
    RECT first{}, last{};
    HWND lastH = nullptr;
    for (const auto& [h, rc] : grid) {
        const RECT w = VisibleOf(h, rc);
        const double vis = std::min<double>(w.right, r) - std::max<double>(w.left, l);
        if (vis <= 2) continue;
        if (RW(w) >= W - 2) return v;  // a window in view as wide as the screen: nothing to fill
        if (w.left < l - 2 || w.right > r + 2) {
            cut = true;
            continue;
        }
        if (!any || w.left < first.left) first = w;
        if (!any || w.right > last.right) {
            last = w;
            lastH = h;
        }
        any = true;
    }
    if (!cut || !any || !lastH) return v;
    const double nv = ClampOffset(first.left - m - g_primaryWork.left);
    const double fill = (g_primaryWork.left + nv + W) - (last.right + m);
    if (fill < 8 || fill > W * 0.2) return v;  // nothing worth it, or a big gap: left as it is
    Wh_Log(L"Row: a sliver of %d px would show; the last whole window widens to fill the screen", (int)fill);
    PostThreadMessageW(::g_threadId, ::WM_APP_FILL, (WPARAM)lastH, (LPARAM)std::lround(fill));
    return nv;
}

// Where the view rests after a gesture, by "Scrolling stops". from = where the gesture started.
double StopAt(double t, double from) {
    if (g_set.stop == 0) return Aligning() ? AlignedOffset(t, 0) : ClampOffset(t);
    if (g_set.stop == 1) return WindowSnap(t, from);
    return ClampOffset(t);
}

// Continuous wheel: the live copy of the screen follows the wheel smoothly; when the wheel stops, the real
// windows move once (and, with "a window's edge", the view first eases onto the nearest one).
struct WheelSlide {
    bool active = false;
    bool snapped = false;
    double target = 0;
    double from = 0;  // where the view was when the wheel started
    ULONGLONG last = 0;
} g_wsl;

bool SlideBegin(double off);
void SlideApply(double off);
void SlideEnd(double off);
void SlideSettle();

double OvNow();
bool SlideActive();

// Runs the continuous slide, one step per display refresh, until the wheel has stopped and the view has
// eased onto where it rests. Messages keep being handled meanwhile, so more turns of the wheel just move
// the target. The motion is a time-based ease (it slows down smoothly, whatever the refresh rate).
void WheelSlideLoop() {
    double prev = OvNow();
    bool quit = false;
    int quitCode = 0;
    while (g_wsl.active) {
        MSG m;
        while (PeekMessageW(&m, nullptr, 0, 0, PM_REMOVE)) {
            if (m.message == WM_QUIT) {
                quit = true;
                quitCode = (int)m.wParam;
                break;
            }
            TranslateMessage(&m);
            DispatchMessageW(&m);
        }
        if (quit) break;
        const double now = OvNow(), dt = std::min(50.0, now - prev);
        prev = now;
        const double diff = g_wsl.target - g_current;
        const double k = 1.0 - std::exp(-dt / 95.0);  // ~95 ms time constant: soft, without lag
        g_current = std::fabs(diff) < 0.35 ? g_wsl.target : g_current + diff * k;
        SlideApply(g_current);
        if (g_set.showIndicator && g_indWnd) RenderIndicator();
        const bool idle = GetTickCount64() - g_wsl.last > 140;
        if (idle && !g_wsl.snapped) {
            g_wsl.snapped = true;
            g_wsl.target = StopAt(g_wsl.target, g_wsl.from);
            if (g_set.stop == 1) g_wsl.target = FillSliver(g_wsl.target);
            g_wsl.from = g_wsl.target;  // a new turn of the wheel starts from here
        }
        if (idle && g_wsl.snapped && g_current == g_wsl.target) break;
        DwmFlush();
    }
    g_wsl.active = false;
    SlideEnd(g_current);
    SlideSettle();
    if (quit) PostQuitMessage(quitCode);
}

bool WheelSlideBy(int d) {
    if (g_wsl.active) {  // already sliding: the wheel just moves the target
        g_wsl.target = ClampOffset(g_wsl.target + d);
        g_wsl.snapped = false;
        g_wsl.last = GetTickCount64();
        return true;
    }
    if (!g_set.fluid || g_ovIsOpen || g_dragging || g_animating || SlideActive()) return false;
    BeginGesture();
    NotifyGrid(true);
    if (!SlideBegin(g_offset)) {
        NotifyGrid(false);
        return false;
    }
    g_wsl = WheelSlide{};
    g_wsl.active = true;
    g_current = g_wsl.from = g_offset;
    g_wsl.target = ClampOffset(g_offset + d);
    g_wsl.last = GetTickCount64();
    ShowIndicator();
    WheelSlideLoop();
    return true;
}

void WheelSlideTick() {}  // (the slide now runs in WheelSlideLoop)

void ScrollColumns(int dir);
bool Aligning();

void ScrollBy(int d) {
    if (g_viewLocked) return;  // presentation mode
    g_userGesture = true;
    if (Aligning()) {
        // with the strip, each wheel notch moves one column
        ULONGLONG now = GetTickCount64();
        if (now - g_wheelTick > 400) g_wheelAcc = 0;
        g_wheelTick = now;
        g_wheelAcc += d;
        if (std::abs(g_wheelAcc) < g_set.scrollStep) return;
        int dir = g_wheelAcc > 0 ? 1 : -1;
        g_wheelAcc = 0;
        ScrollColumns(dir);
        return;
    }
    if (WheelSlideBy(d)) return;  // continuous: the live copy follows the wheel
    Wh_Log(L"Wheel: without the screen copy, windows move one by one");
    BeginGesture();
    g_target = ClampOffset(g_target + d);
    StartAnim();
}

bool SlideTo(double t);

void ScrollTo(double t) {
    if (g_viewLocked) return;  // presentation mode
    if (g_wsl.active) return;  // the wheel is sliding the view: it decides where it rests
    if (SlideTo(t)) return;
    BeginGesture();
    g_target = Target(t);
    StartAnim();
}

// One column to the right (dir > 0) or to the left.
void ScrollColumns(int dir) {
    if (g_viewLocked) return;  // presentation mode
    if (!g_animating && !g_dragging && SlideTo(AlignedOffset(g_offset, dir))) return;
    Wh_Log(L"Segment: without the screen copy (animating=%d), windows move one by one", (int)g_animating);
    BeginGesture();
    g_alignPass = false;
    g_target = AlignedOffset(g_target, dir);
    StartAnim();
}

bool SlideBegin(double off);
void SlideApply(double off);
void SlideAnimate(double fromOff, double toOff, double durMs);
void SlideEnd(double off);
double SlideDuration(double from, double to);
void SlideSettle();
bool g_dragSlide = false;  // the drag moves the live copy, not the real windows
double g_dragFrom = 0;     // where the view was when the drag started

void DragBegin(int x) {
    if (g_viewLocked) return;  // presentation mode
    BeginGesture();
    KillTimer(g_msgWnd.load(), TIMER_ANIM);
    if (g_animating) {  // finish the previous slide where it was going
        g_current = g_target;
        ApplyOffset((int)std::lround(g_current));
    }
    g_animating = false;
    g_dragging = true;
    g_dragLastX = x;
    g_dragVel = 0;
    g_dragLastTick = GetTickCount64();
    g_userGesture = true;
    g_dragFrom = g_offset;
    NotifyGrid(true);
    g_dragSlide = g_set.fluid && !g_ovIsOpen && SlideBegin(g_offset);
    ShowIndicator();
}

void DragMove() {
    g_dragMovePosted = false;
    if (!g_dragging) return;
    int x = g_hookDragX.load();
    int dx = x - g_dragLastX;
    if (!dx) return;

    ULONGLONG now = GetTickCount64();
    double dt = (double)(now - g_dragLastTick);
    if (dt < 1) dt = 1;
    g_dragVel = g_dragVel * 0.4 + (-dx / dt) * 0.6;

    // Grabbing the canvas: windows follow the pointer.
    g_current = g_target = ClampOffset(g_current - dx);
    if (g_dragSlide)
        SlideApply(g_current);
    else
        ApplyOffset((int)std::lround(g_current));
    RenderIndicator();

    g_dragLastX = x;
    g_dragLastTick = now;
}

void DragEnd() {
    if (!g_dragging) return;
    g_dragging = false;
    if (GetTickCount64() - g_dragLastTick > 80) g_dragVel = 0;
    double t = StopAt(Target(g_current + g_dragVel * 220.0), g_dragFrom);
    if (g_dragSlide) {
        // glide to the segment, then the real windows move once
        g_dragSlide = false;
        SlideAnimate(g_current, t, SlideDuration(g_current, t));
        SlideEnd(t);
        SlideSettle();
        return;
    }
    if (SlideTo(t)) return;
    g_target = Target(g_current + g_dragVel * 220.0);
    StartAnim();
}


// Slides just enough for the segment of a canvas rect to be fully on screen (nothing if it already is).
// Continuous strip: the view offset that shows a window (canvas rect) whole, moving as little as possible.
double StripRevealOffset(const RECT& c, double cur) {
    UINT dpi = 96, dy = 96;
    GetDpiForMonitor(MonitorFromRect(&g_primaryMon, MONITOR_DEFAULTTOPRIMARY), MDT_EFFECTIVE_DPI, &dpi, &dy);
    const double m = ::CfgInt(L"grid.padding") * dpi / 96.0, W = RW(g_primaryWork);
    const double l = c.left - m - g_primaryWork.left, r = c.right + m - g_primaryWork.left;
    double t = cur;
    if (r - l >= W || l < cur - 1) t = l;
    else if (r > cur + W + 1) t = r - W;
    return ClampOffset(t);
}

// The last window of the row adapts to the view: going to it (taskbar icon, Alt+Tab) brings it to the left of
// the screen, where it grows to the whole screen, instead of just enough to see it at its current width.
RECT AdaptiveReveal(HWND h, RECT c) {
    std::lock_guard<std::mutex> lock(::g_stripLock);
    if (::g_stripAdaptive.count(h)) c.right = std::max<LONG>(c.right, c.left + RW(g_primaryWork));
    return c;
}

void RevealSegmentOf(const RECT& c) {
    if (g_viewLocked) return;  // presentation mode: the view doesn't follow the focus
    if (::g_stripCont) {
        // continuous strip: just enough for the window itself (with the grid's margin) to be fully on screen
        const double cur = g_animating ? g_target : g_offset;
        const double t = FillSliver(CleanReveal(StripRevealOffset(c, cur), c));
        if (std::fabs(t - cur) > 1) ScrollTo(t);
        return;
    }
    const double Ws = PageW(), W = RW(g_primaryWork);
    const double segLeft = std::floor(((c.left + c.right) / 2.0 - g_primaryWork.left) / Ws) * Ws;
    const double cur = g_animating ? g_target : g_offset;
    double t = cur;
    if (segLeft < cur - 1) t = segLeft;
    else if (segLeft + Ws > cur + W + 1) t = segLeft + Ws - W;
    t = ClampOffset(t);
    if (std::fabs(t - cur) > 1) ScrollTo(t);
}

void RevealStrip(HWND h) {
    if (g_viewLocked) return;  // presentation mode
    if (g_dragging || g_userMoving || g_ovIsOpen) return;
    RefreshMonitors();
    RECT sc;
    if (StripVisible(h, &sc)) RevealSegmentOf(AdaptiveReveal(h, sc));
}

void HandleFocus(HWND h) {
    if (!h || !IsWindow(h) || g_dragging || g_userMoving || IsIconic(h)) return;
    if (GetTickCount64() < g_holdViewUntil) return;  // Windows moved the focus after a minimize/close
    {
        RECT sc;
        if (StripVisible(h, &sc)) {
            if (g_ovIsOpen || h == g_ovHwnd) return;
            RefreshMonitors();
            RevealSegmentOf(AdaptiveReveal(h, sc));
            return;
        }
    }
    auto it = g_wins.find(h);
    if (it == g_wins.end()) return;  // new windows already open inside the view
    // a grid window coming back (restored, Alt+Tab): the grid brings it to the segment on screen,
    // so the view must not slide back to where it was minimized
    if (it->second.strip) return;

    RefreshMonitors();
    ManagedWin& w = it->second;
    bool wasIconic = w.iconic;
    w.iconic = false;

    RECT r;
    if (!GetWindowRect(h, &r)) return;
    if (!w.hasCanvas || (Settled() && !SameRect(r, w.lastSet))) {
        if (!wasIconic && !CenterOnPrimary(r) && HitsOtherMonitor(r)) {
            g_wins.erase(it);
            return;
        }
        w.canvas = Shifted(r, g_offset);
        w.lastSet = r;
        w.parked = false;
        w.hasCanvas = true;
    }

    const int tol = 16;
    const int margin = 32;
    double W = RW(g_primaryWork);
    double viewL = g_primaryWork.left + g_offset;
    double cl = w.canvas.left, cr = w.canvas.right, cw = cr - cl;
    if (cl >= viewL - tol && cr <= viewL + W + tol) return;

    double newViewL;
    if (cw > W - 2 * margin)
        newViewL = cl + (cw - W) / 2;  // wide/maximized: center it
    else if (cl < viewL)
        newViewL = cl - margin;
    else
        newViewL = cr + margin - W;

    ScrollTo(newViewL - g_primaryWork.left);
}

void OnMoveSizeEnd(HWND h) {
    g_userMoving = nullptr;
    {
        RECT sc;
        if (StripCanvas(h, &sc)) return;  // the grid places it again
    }
    RefreshMonitors();
    RECT r;
    if (!GetWindowRect(h, &r)) return;
    auto it = g_wins.find(h);
    if (!CenterOnPrimary(r)) {
        if (it != g_wins.end()) g_wins.erase(it);
        return;
    }
    if (it == g_wins.end()) {
        if (!IsEligible(h)) return;
        it = g_wins.emplace(h, ManagedWin{}).first;
    }
    ManagedWin& w = it->second;
    w.canvas = Shifted(r, g_offset);
    w.lastSet = r;
    w.parked = false;
    w.iconic = false;
    w.hasCanvas = true;
}

// After an Explorer restart, windows left outside the screen are taken back.
BOOL CALLBACK AdoptEnumProc(HWND h, LPARAM) {
    if (!IsEligible(h) || IsIconic(h)) return TRUE;
    RECT r;
    if (!GetWindowRect(h, &r) || r.left <= -30000) return TRUE;
    if (HitsAnyMonitor(r)) return TRUE;

    ManagedWin w;
    bool parkedLike = r.left == g_virtual.left - RW(r) - kParkGap;
    if (parkedLike) {
        int x = g_primaryWork.left + 48;
        MoveWin(h, x, r.top);
        RECT nr{x, r.top, x + RW(r), r.bottom};
        w.canvas = Shifted(nr, g_offset);
        w.lastSet = nr;
    } else {
        w.canvas = Shifted(r, g_offset);
        w.lastSet = r;
    }
    w.hasCanvas = true;
    g_wins[h] = w;
    return TRUE;
}

void RestoreAll() {
    RefreshMonitors();
    if (!g_animating && !g_dragging) Sync();
    g_animating = g_dragging = false;
    ApplyIconicPending();
    // Every window goes to its place at the start of the desktop, and nothing is parked: a window that would
    // be on another monitor or outside every screen there comes to the primary monitor instead (before, the
    // ones in front of a monitor to the right were parked and then forgotten).
    int cascade = 0;
    for (auto& [h, w] : g_wins) {
        if (w.iconic || !w.hasCanvas || !IsWindow(h) || IsIconic(h)) continue;
        RECT a = w.canvas;  // where it is with the view at the start (offset 0)
        if (w.strip) StripCanvas(h, &a);
        if (CenterOnPrimary(a) && !HitsOtherMonitor(a)) {
            MoveWin(h, a.left, a.top);
            continue;
        }
        const int step = (cascade++ % 8) * 40;
        int x = g_primaryWork.left + 48 + step, y = g_primaryWork.top + 48 + step;
        if (x + RW(a) > g_primaryWork.right) x = std::max<int>(g_primaryWork.left, g_primaryWork.right - RW(a));
        if (y + RH(a) > g_primaryWork.bottom) y = std::max<int>(g_primaryWork.top, g_primaryWork.bottom - RH(a));
        MoveWin(h, x, y);
    }
    g_wins.clear();
    g_offset = 0;
    ::g_canvasOffset = 0;
    g_current = g_target = 0;
    Wh_SetIntValue(L"offset", 0);
    Wh_SetIntValue(L"parked", 0);
    g_parkedNoted = false;
}

// ---------------------------------------------------------------- input

bool IsOverDesktop(POINT pt) {
    HWND h = WindowFromPoint(pt);
    if (!h) return false;
    HWND root = GetAncestor(h, GA_ROOT);
    wchar_t cls[32] = {};
    GetClassNameW(root ? root : h, cls, 32);
    // a barra de tarefas (ou o dock desenhado sobre ela) nunca fica coberta pelas janelas
    return !wcscmp(cls, L"Progman") || !wcscmp(cls, L"WorkerW") || !wcscmp(cls, L"Shell_TrayWnd") ||
           !wcscmp(cls, L"Shell_SecondaryTrayWnd");
}

// Only the desktop itself, not the taskbar: a middle click on a taskbar button keeps doing what it does there
// (a new instance of the app, or closing it).
bool IsOverDesktopOnly(POINT pt) {
    HWND h = WindowFromPoint(pt);
    if (!h) return false;
    HWND root = GetAncestor(h, GA_ROOT);
    wchar_t cls[32] = {};
    GetClassNameW(root ? root : h, cls, 32);
    return !wcscmp(cls, L"Progman") || !wcscmp(cls, L"WorkerW");
}

void Post(UINT msg, int v = 0) {
    HWND w = g_msgWnd.load();
    if (w) PostMessageW(w, msg, (WPARAM)(INT_PTR)v, 0);
}

LRESULT CALLBACK MouseProc(int code, WPARAM wp, LPARAM lp) {
    if (code == HC_ACTION && g_set.enabled) {
        auto* m = (MSLLHOOKSTRUCT*)lp;
        switch (wp) {
            case WM_MOUSEWHEEL:
                if (g_set.shiftWheel && (GetAsyncKeyState(VK_SHIFT) & 0x8000) &&
                    IsOverDesktop(m->pt)) {
                    int d = (short)HIWORD(m->mouseData);
                    Post(WM_APP_SCROLLBY, -d * g_set.scrollStep / WHEEL_DELTA);
                    return 1;
                }
                break;
            case WM_MOUSEHWHEEL:
                if (g_set.horizontalWheel && IsOverDesktop(m->pt)) {
                    int d = (short)HIWORD(m->mouseData);
                    Post(WM_APP_SCROLLBY, d * g_set.scrollStep / WHEEL_DELTA);
                    return 1;
                }
                break;
            case WM_MBUTTONDOWN:
                if (g_set.middleDrag && IsOverDesktopOnly(m->pt)) {
                    g_hookDragging = true;
                    g_hookDragX = m->pt.x;
                    Post(WM_APP_DRAG_BEGIN, m->pt.x);
                    return 1;
                }
                break;
            case WM_MOUSEMOVE:
                if (g_hookDragging) {
                    g_hookDragX = m->pt.x;
                    if (!g_dragMovePosted.exchange(true)) Post(WM_APP_DRAG_MOVE);
                }
                break;
            case WM_MBUTTONUP:
                if (g_hookDragging) {
                    g_hookDragging = false;
                    Post(WM_APP_DRAG_END);
                    return 1;
                }
                break;
        }
    }
    return CallNextHookEx(nullptr, code, wp, lp);
}

HWND g_goneHwnd = nullptr;

bool CanvasRectOf(HWND h, RECT* c) {
    if (StripCanvas(h, c)) return true;
    auto it = g_wins.find(h);
    if (it == g_wins.end() || !it->second.hasCanvas) return false;
    *c = it->second.canvas;
    return true;
}

bool InView(const RECT& c) {
    double cx = (c.left + c.right) / 2.0 - g_offset;
    return cx >= g_primaryWork.left && cx < g_primaryWork.right;
}

BOOL CALLBACK RefocusEnumProc(HWND h, LPARAM lp) {
    if (h == g_goneHwnd || !IsWindowVisible(h) || IsIconic(h)) return TRUE;
    RECT c;
    if (!CanvasRectOf(h, &c) || !InView(c)) return TRUE;
    *(HWND*)lp = h;
    return FALSE;  // top-most first
}

// Focus the top window of the segment in view (instead of whatever Windows picked elsewhere).
void RefocusInView() {
    HWND fg = GetForegroundWindow();
    RECT c;
    if (fg && fg != g_goneHwnd && CanvasRectOf(fg, &c) && InView(c)) return;
    HWND pick = nullptr;
    EnumWindows(RefocusEnumProc, (LPARAM)&pick);
    if (pick && !SetForegroundWindow(pick)) SwitchToThisWindow(pick, TRUE);
}

void CALLBACK WinEventProc(HWINEVENTHOOK, DWORD ev, HWND h, LONG idObj, LONG idChild,
                           DWORD, DWORD) {
    if (!h || idObj != OBJID_WINDOW || idChild != CHILDID_SELF) return;
    switch (ev) {
        case EVENT_SYSTEM_MINIMIZESTART:
        case EVENT_OBJECT_HIDE:
        case EVENT_OBJECT_DESTROY: {
            // a window of the segment in view went away: stay here, the others take its place
            RECT c;
            if (g_wins.count(h) && CanvasRectOf(h, &c) && InView(c)) {
                g_holdViewUntil = GetTickCount64() + 450;
                g_goneHwnd = h;
                SetTimer(g_msgWnd.load(), TIMER_REFOCUS, 60, nullptr);
            }
            break;
        }
        case EVENT_SYSTEM_MOVESIZESTART:
            g_userMoving = h;
            break;
        case EVENT_SYSTEM_MOVESIZEEND:
            OnMoveSizeEnd(h);
            break;
        case EVENT_SYSTEM_FOREGROUND:
            if (g_set.followFocus) {
                g_focusPending = h;
                SetTimer(g_msgWnd.load(), TIMER_FOCUS, 90, nullptr);
            }
            break;
    }
}

void RegisterKeys() {
    HWND w = g_msgWnd.load();
    if (g_hotkeysRegistered) {
        UnregisterHotKey(w, HK_LEFT);
        UnregisterHotKey(w, HK_RIGHT);
        UnregisterHotKey(w, HK_HOME);
        UnregisterHotKey(w, HK_OVERVIEW);
        UnregisterHotKey(w, HK_MOVENEXT);
        UnregisterHotKey(w, HK_MOVEPREV);
        UnregisterHotKey(w, HK_LOCK);
        g_hotkeysRegistered = false;
    }
    if (!g_set.enabled) return;
    struct {
        int id;
        const std::wstring* text;
        const wchar_t* name;
    } const keys[] = {
        {HK_LEFT, &g_set.hkPrev, L"previous screen"},
        {HK_RIGHT, &g_set.hkNext, L"next screen"},
        {HK_HOME, &g_set.hkHome, L"start of the desktop"},
        {HK_OVERVIEW, &g_set.hkOverview, L"overview (locked)"},
        {HK_MOVENEXT, &g_set.hkMoveNext, L"send window to the next segment"},
        {HK_MOVEPREV, &g_set.hkMovePrev, L"send window to the previous segment"},
        {HK_LOCK, &g_set.hkLock, L"presentation mode"},
    };
    for (const auto& k : keys) {
        UINT mods = 0, vk = 0;
        if (k.text->empty()) continue;
        if (!::ParseHotkey(*k.text, &mods, &vk)) {
            Wh_Log(L"Canvas: invalid hotkey for %s: \"%s\"", k.name, k.text->c_str());
            continue;
        }
        if (k.id == HK_LEFT || k.id == HK_RIGHT) mods &= ~MOD_NOREPEAT;  // holding keeps moving  // holding the key keeps sliding
        if (RegisterHotKey(w, k.id, mods, vk))
            Wh_Log(L"Canvas: hotkey %s = %s", k.name, k.text->c_str());
        else
            Wh_Log(L"Canvas: hotkey %s (%s) unavailable, error %u", k.name, k.text->c_str(),
                   GetLastError());
    }
    g_hotkeysRegistered = true;
}

// ---------------------------------------------------------------- thread

// ---------------------------------------------------------------- overview
// Zoom out: the whole endless desktop shown as one huge ultrawide, each screen-sized segment as a panel
// with the wallpaper and live window thumbnails (DWM). Hold Ctrl+Win+Alt and tap the arrows to pick a
// segment, release to dive in; the "locked" overview stays open to drag windows between segments.

const wchar_t kOvClass[] = L"EndlessDesktop_Overview";
const double kOvOpenMs = 190, kOvCloseMs = 210;
enum : UINT_PTR { TIMER_OVMOD = 20, TIMER_OVREFRESH };

struct OvThumb {
    HWND h = nullptr;
    HTHUMBNAIL th = nullptr;
    RECT canvas{};
    int seg = 0;
    RECT from{}, to{}, cur{};
    bool seen = false;
};
struct OvPanel {
    HTHUMBNAIL wall = nullptr;
    RECT from{}, to{}, cur{};
};
struct Overview {
    HWND wnd = nullptr;
    bool open = false, locked = false;
    int phase = 0;  // 1 opening, 2 open, 3 closing
    double t0 = 0;
    int sel = 0;
    HWND focus = nullptr;
    std::vector<OvThumb> wins;
    std::vector<OvPanel> panels;
    RECT mon{};
    double s = 1, ox = 0, oy = 0, gap = 24;
    int dragIdx = -1;
    POINT dragStart{};
    bool dragging = false;
    HTHUMBNAIL bg = nullptr;    // wallpaper over the whole screen, behind everything
    HWND selWnd = nullptr;      // small layered window with the selection mark (above the overlay)
    HWND gearWnd = nullptr;     // the gear that opens the settings panel (clicks go through to the overlay)
    RECT gearRc{};              // where the gear is, in overlay client coordinates
    std::vector<std::pair<HWND, RECT>> sig;  // what the overview shows, to skip refreshes that change nothing
    double e = 0;       // eased progress of the current animation
    int viewSeg = 0;    // segment on screen when the overview opened
    int targetSeg = 0;  // segment being dived into
    HWND selH = nullptr;  // continuous strip: the window picked (the overview selects windows, not segments)
} g_ovw;

// Continuous strip: the overview's windows in the order of the row (indices into g_ovw.wins).
std::vector<int> OvRow() {
    std::vector<int> v;
    for (int i = 0; i < (int)g_ovw.wins.size(); i++)
        if (StripCanvas(g_ovw.wins[i].h, nullptr)) v.push_back(i);
    std::sort(v.begin(), v.end(), [](int a, int b) {
        const RECT &x = g_ovw.wins[a].canvas, &y = g_ovw.wins[b].canvas;
        return x.left != y.left ? x.left < y.left : x.top < y.top;  // empilhadas: de cima para baixo
    });
    return v;
}

int OvRowIndexOf(const std::vector<int>& row, HWND h) {
    for (int k = 0; k < (int)row.size(); k++)
        if (g_ovw.wins[row[k]].h == h) return k;
    return -1;
}

double OvNow();
double OvEase(double t);
RECT OvLerp(const RECT& a, const RECT& b, double e);

// Lets the low-level mouse hook (this thread) and sent messages run during the frame-paced loops below,
// without taking posted messages (no re-entrancy).
void PumpHooks() {
    MSG m;
    PeekMessageW(&m, nullptr, 0, 0, PM_NOREMOVE);
}

LRESULT CALLBACK OvWndProc(HWND h, UINT msg, WPARAM wp, LPARAM lp);

bool OvEnsureWnd() {
    RefreshMonitors();
    if (!g_ovw.wnd) {
        g_ovw.wnd = CreateWindowExW(WS_EX_TOPMOST | WS_EX_TOOLWINDOW | WS_EX_NOACTIVATE, kOvClass, L"", WS_POPUP,
                                    g_primaryMon.left, g_primaryMon.top, RW(g_primaryMon), RH(g_primaryMon), nullptr,
                                    nullptr, THIS_INSTANCE, nullptr);
        if (!g_ovw.wnd) return false;
    }
    if (!g_ovw.selWnd)
        g_ovw.selWnd = CreateWindowExW(WS_EX_LAYERED | WS_EX_TOOLWINDOW | WS_EX_TOPMOST | WS_EX_TRANSPARENT |
                                           WS_EX_NOACTIVATE,
                                       kIndClass, L"", WS_POPUP, 0, 0, 1, 1, nullptr, nullptr, THIS_INSTANCE, nullptr);
    if (!g_ovw.gearWnd)
        g_ovw.gearWnd = CreateWindowExW(WS_EX_LAYERED | WS_EX_TOOLWINDOW | WS_EX_TOPMOST | WS_EX_TRANSPARENT |
                                            WS_EX_NOACTIVATE,
                                        kIndClass, L"", WS_POPUP, 0, 0, 1, 1, nullptr, nullptr, THIS_INSTANCE, nullptr);
    g_ovHwnd = g_ovw.wnd;
    // one pixel short of the whole screen: a window covering it all looks like a full-screen game or video,
    // and wallpaper apps (Wallpaper Engine) then stop drawing the wallpaper, which shows up white
    SetWindowPos(g_ovw.wnd, HWND_TOPMOST, g_primaryMon.left, g_primaryMon.top, RW(g_primaryMon), RH(g_primaryMon) - 1,
                 SWP_NOACTIVATE);
    return true;
}

// The overlay never takes focus while it slides; the locked overview needs the keyboard.
void OvActivatable(bool on) {
    if (!g_ovw.wnd) return;
    LONG_PTR ex = GetWindowLongPtrW(g_ovw.wnd, GWL_EXSTYLE);
    ex = on ? (ex & ~(LONG_PTR)WS_EX_NOACTIVATE) : (ex | WS_EX_NOACTIVATE);
    SetWindowLongPtrW(g_ovw.wnd, GWL_EXSTYLE, ex);
}

// The selection mark: a bar under the chosen segment, in its own small layered window above the overlay
// (thumbnails cover anything painted in the overlay itself, and repainting the whole screen is slow).
// The gear in the top right corner of the overview: opens the settings panel.
void OvShowGear() {
    if (!g_ovw.gearWnd) return;
    if (!g_ovw.open || g_ovw.phase != 2) {
        ShowWindow(g_ovw.gearWnd, SW_HIDE);
        SetRectEmpty(&g_ovw.gearRc);
        return;
    }
    UINT dpi = GetDpiForWindow(g_ovw.wnd);
    float sc = (dpi ? dpi : 96) / 96.0f;
    const int d = (int)(40 * sc), m = (int)(20 * sc);
    const int x = g_ovw.mon.right - m - d, y = g_ovw.mon.top + m;
    g_ovw.gearRc = RECT{x - g_ovw.mon.left, y - g_ovw.mon.top, x - g_ovw.mon.left + d, y - g_ovw.mon.top + d};
    if (IsWindowVisible(g_ovw.gearWnd)) return;
    BITMAPINFO bi{};
    bi.bmiHeader.biSize = sizeof(bi.bmiHeader);
    bi.bmiHeader.biWidth = d;
    bi.bmiHeader.biHeight = -d;
    bi.bmiHeader.biPlanes = 1;
    bi.bmiHeader.biBitCount = 32;
    HDC screen = GetDC(nullptr);
    HDC mem = CreateCompatibleDC(screen);
    void* bits = nullptr;
    HBITMAP bmp = CreateDIBSection(mem, &bi, DIB_RGB_COLORS, &bits, nullptr, 0);
    HGDIOBJ old = SelectObject(mem, bmp);
    {
        Gdiplus::Graphics g(mem);
        g.SetSmoothingMode(Gdiplus::SmoothingModeAntiAlias);
        g.SetTextRenderingHint(Gdiplus::TextRenderingHintAntiAlias);
        g.Clear(Gdiplus::Color(0, 0, 0, 0));
        Gdiplus::SolidBrush bg(Gdiplus::Color(150, 40, 40, 44));
        g.FillEllipse(&bg, 0.5f, 0.5f, d - 1.0f, d - 1.0f);
        Gdiplus::Pen rim(Gdiplus::Color(90, 255, 255, 255), 1.0f * sc);
        g.DrawEllipse(&rim, 0.5f, 0.5f, d - 1.0f, d - 1.0f);
        Gdiplus::FontFamily ff(L"Segoe Fluent Icons");
        Gdiplus::FontFamily ff2(L"Segoe MDL2 Assets");
        Gdiplus::Font font(ff.IsAvailable() ? &ff : &ff2, 17.0f * sc, Gdiplus::FontStyleRegular, Gdiplus::UnitPixel);
        Gdiplus::StringFormat sf;
        sf.SetAlignment(Gdiplus::StringAlignmentCenter);
        sf.SetLineAlignment(Gdiplus::StringAlignmentCenter);
        Gdiplus::SolidBrush fg(Gdiplus::Color(235, 255, 255, 255));
        g.DrawString(L"\xE713", 1, &font, Gdiplus::RectF(0, 0, (float)d, (float)d), &sf, &fg);
    }
    POINT pos{x, y};
    SIZE size{d, d};
    POINT src{0, 0};
    BLENDFUNCTION bf{AC_SRC_OVER, 0, 255, AC_SRC_ALPHA};
    UpdateLayeredWindow(g_ovw.gearWnd, screen, &pos, &size, mem, &src, 0, &bf, ULW_ALPHA);
    SetWindowPos(g_ovw.gearWnd, HWND_TOPMOST, 0, 0, 0, 0, SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE | SWP_SHOWWINDOW);
    SelectObject(mem, old);
    DeleteObject(bmp);
    DeleteDC(mem);
    ReleaseDC(nullptr, screen);
}

void OvShowSel() {
    OvShowGear();
    if (!g_ovw.selWnd) return;
    if (!g_ovw.open || g_ovw.phase != 2 || g_ovw.sel < 0 || g_ovw.sel >= (int)g_ovw.panels.size()) {
        ShowWindow(g_ovw.selWnd, SW_HIDE);
        return;
    }
    UINT dpi = GetDpiForWindow(g_ovw.wnd);
    float sc = (dpi ? dpi : 96) / 96.0f;
    RECT all = g_ovw.panels.front().cur;
    for (auto& p : g_ovw.panels) UnionRect(&all, &all, &p.cur);
    RECT r = g_ovw.panels[g_ovw.sel].cur;
    if (::g_stripCont && g_ovw.selH)  // continuous strip: the mark sits under the picked window
        for (auto& w : g_ovw.wins)
            if (w.h == g_ovw.selH) r = w.cur;
    int bw = std::max(40, (int)(RW(r) * 0.5f)), bh = std::max(4, (int)(6 * sc));
    int x = g_ovw.mon.left + r.left + (RW(r) - bw) / 2;
    int y = g_ovw.mon.top + all.bottom + (int)(14 * sc);

    BITMAPINFO bi{};
    bi.bmiHeader.biSize = sizeof(bi.bmiHeader);
    bi.bmiHeader.biWidth = bw;
    bi.bmiHeader.biHeight = -bh;
    bi.bmiHeader.biPlanes = 1;
    bi.bmiHeader.biBitCount = 32;
    HDC screen = GetDC(nullptr);
    HDC mem = CreateCompatibleDC(screen);
    void* bits = nullptr;
    HBITMAP bmp = CreateDIBSection(mem, &bi, DIB_RGB_COLORS, &bits, nullptr, 0);
    HGDIOBJ old = SelectObject(mem, bmp);
    {
        Gdiplus::Graphics g(mem);
        g.SetSmoothingMode(Gdiplus::SmoothingModeAntiAlias);
        g.Clear(Gdiplus::Color(0, 0, 0, 0));
        Gdiplus::GraphicsPath path;
        float d = (float)bh;
        path.AddArc(0.0f, 0.0f, d, d, 90, 180);
        path.AddArc(bw - d, 0.0f, d, d, 270, 180);
        path.CloseFigure();
        Gdiplus::SolidBrush b(Gdiplus::Color(255, 123, 140, 255));
        g.FillPath(&b, &path);
    }
    POINT pos{x, y};
    SIZE size{bw, bh};
    POINT src{0, 0};
    BLENDFUNCTION bf{AC_SRC_OVER, 0, 255, AC_SRC_ALPHA};
    UpdateLayeredWindow(g_ovw.selWnd, screen, &pos, &size, mem, &src, 0, &bf, ULW_ALPHA);
    SetWindowPos(g_ovw.selWnd, HWND_TOPMOST, 0, 0, 0, 0, SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE | SWP_SHOWWINDOW);
    SelectObject(mem, old);
    DeleteObject(bmp);
    DeleteDC(mem);
    ReleaseDC(nullptr, screen);
}

// ---------------------------------------------------------------- fluid slides
// The screen is copied with live DWM thumbnails; the thumbnails slide, paced by the display refresh, and
// the real windows move once at the end, hidden by the copy. Heavy apps never stutter this way. The
// middle-button drag uses the same copy, following the pointer.

struct SlideThumb {
    HTHUMBNAIL th = nullptr;
    RECT canvas{};  // moving thumbnails: place on the canvas
    RECT fixed{};   // fixed thumbnails: place on the overlay
    bool moving = false;
    RECT ins{};     // invisible resize borders around what is drawn (the copy only covers the visible part)
    // the last window of the row, which adapts to the view: while sliding, its copy takes the width it will have
    // where the view stops (cut from the window, made as wide as the screen behind the copy), so it doesn't
    // grow or shrink in one jump after the slide ("bounce")
    HWND adaptH = nullptr;
    HWND src = nullptr;  // the window this is a copy of
    LONG lo = 0, hi = 0, w = 0, visH = 0;
    bool srcIns = false;  // the copy's source includes the invisible borders
};

BOOL CALLBACK SlideEnumProc(HWND h, LPARAM lp) {
    ((std::vector<HWND>*)lp)->push_back(h);
    return TRUE;
}

struct SlideSession {
    bool active = false;
    std::vector<SlideThumb> th;
    std::vector<HWND> parked;  // real windows taken off the screen while their copies slide
} g_slide;

bool SlideActive() { return g_slide.active; }

// The slide layer: a see-through window over the primary monitor. Only the copies of the windows are drawn
// on it; the real wallpaper (Wallpaper Engine included, which can't be copied) stays live behind it, and
// the real windows step aside (off every monitor) while their copies slide, so nothing doubles up.
const wchar_t kSlideClass[] = L"EndlessDesktop_Slide";
HWND g_slideWnd = nullptr;

LRESULT CALLBACK SlideWndProc(HWND h, UINT msg, WPARAM wp, LPARAM lp) {
    switch (msg) {
        case WM_NCHITTEST:
            return HTTRANSPARENT;
        case WM_ERASEBKGND:
            return 1;
        case WM_PAINT: {
            PAINTSTRUCT ps;
            HDC dc = BeginPaint(h, &ps);
            FillRect(dc, &ps.rcPaint, (HBRUSH)GetStockObject(BLACK_BRUSH));
            EndPaint(h, &ps);
            return 0;
        }
        case WM_MOUSEACTIVATE:
            return MA_NOACTIVATE;
    }
    return DefWindowProcW(h, msg, wp, lp);
}

bool EnsureSlideWnd() {
    if (!g_slideWnd) {
        g_slideWnd = CreateWindowExW(WS_EX_TOPMOST | WS_EX_TOOLWINDOW | WS_EX_NOACTIVATE, kSlideClass, L"", WS_POPUP, 0, 0, 1, 1,
                                     nullptr, nullptr, THIS_INSTANCE, nullptr);
        if (!g_slideWnd) return false;
        BOOL off = TRUE;
        DwmSetWindowAttribute(g_slideWnd, DWMWA_TRANSITIONS_FORCEDISABLED, &off, sizeof(off));
    }
    // (one pixel short of the whole screen: see OvEnsureWnd)
    SetWindowPos(g_slideWnd, HWND_TOPMOST, g_primaryMon.left, g_primaryMon.top, RW(g_primaryMon), RH(g_primaryMon) - 1,
                 SWP_NOACTIVATE);
    return true;
}

RECT SlideRectAt(const SlideThumb& x, double off) {
    RECT r = x.fixed;
    if (x.moving) {
        r = x.canvas;
        OffsetRect(&r, -(LONG)std::lround(off) - g_primaryMon.left, -g_primaryMon.top);
    }
    // only the visible part of the window: drawing the whole rectangle (with the invisible borders) stretched
    // the contents over the gap, and the windows touched while sliding and moved apart when it stopped
    r.left += x.ins.left;
    r.top += x.ins.top;
    r.right -= x.ins.right;
    r.bottom -= x.ins.bottom;
    if (x.adaptH) r.right = r.left + x.w;
    return r;
}

// The width the last window of the row has with the view at 'off': from its left edge to the right edge of the
// screen (minus the grid's margin), between its width in the grid and the whole screen, as the grid does.
LONG SlideAdaptWidth(const SlideThumb& x, double off) {
    UINT dpi = 96, dy = 96;
    GetDpiForMonitor(MonitorFromRect(&g_primaryMon, MONITOR_DEFAULTTOPRIMARY), MDT_EFFECTIVE_DPI, &dpi, &dy);
    const LONG pd = (LONG)std::lround(::CfgInt(L"grid.padding") * dpi / 96.0);
    const LONG left = x.canvas.left + x.ins.left - (LONG)std::lround(off);
    LONG w = std::clamp<LONG>(g_primaryWork.right - pd - left, std::min(x.lo, x.hi), x.hi);
    // never wider than the window really is (a copy can be cut, never stretched)
    SIZE ss{};
    if (SUCCEEDED(DwmQueryThumbnailSourceSize(x.th, &ss)) && ss.cx > 0)
        w = std::min<LONG>(w, ss.cx - (x.srcIns ? x.ins.left + x.ins.right : 0));
    return std::max<LONG>(1, w);
}

void SlideApply(double off) {
    for (auto& x : g_slide.th) {
        if (!x.moving) continue;
        DWM_THUMBNAIL_PROPERTIES p{};
        p.dwFlags = DWM_TNP_RECTDESTINATION;
        if (x.adaptH) {
            x.w = SlideAdaptWidth(x, off);
            p.dwFlags |= DWM_TNP_RECTSOURCE;
            const LONG sl = x.srcIns ? x.ins.left : 0, st = x.srcIns ? x.ins.top : 0;
            p.rcSource = RECT{sl, st, sl + x.w, st + x.visH};
        }
        p.rcDestination = SlideRectAt(x, off);
        DwmUpdateThumbnailProperties(x.th, &p);
    }
}

// Covers the primary monitor with a live copy of itself (wallpaper, the canvas windows that slide, and the
// fixed ones such as the dock and top bar on top), showing the view at offset 'off'.
bool SlideBegin(double off) {
    if (g_slide.active || g_ovIsOpen) return false;
    if (!EnsureSlideWnd()) {
        Wh_Log(L"Slide: could not create the layer (error %lu); windows move one by one", GetLastError());
        return false;
    }
    HWND ov = g_slideWnd;
    const RECT mon = g_primaryMon;
    g_slide.th.clear();
    g_slide.parked.clear();
    auto reg = [&](HWND src, const SlideThumb& base, const RECT* srcRect) {
        SlideThumb t = base;
        t.src = src;
        if (FAILED(DwmRegisterThumbnail(ov, src, &t.th))) return;
        RECT visSrc{};
        bool useVis = false;
        if (!srcRect) {
            // a window: the copy covers exactly its visible part, at exactly its size (1:1)
            RECT wr{}, fb{};
            SIZE ss{};
            if (GetWindowRect(src, &wr) &&
                SUCCEEDED(DwmGetWindowAttribute(src, DWMWA_EXTENDED_FRAME_BOUNDS, &fb, sizeof(fb))) &&
                SUCCEEDED(DwmQueryThumbnailSourceSize(t.th, &ss))) {
                RECT in{fb.left - wr.left, fb.top - wr.top, wr.right - fb.right, wr.bottom - fb.bottom};
                const bool sane = in.left >= 0 && in.top >= 0 && in.right >= 0 && in.bottom >= 0 && in.left <= 48 &&
                                  in.top <= 48 && in.right <= 48 && in.bottom <= 48;
                if (sane) {
                    t.ins = in;
                    if (ss.cx == wr.right - wr.left && ss.cy == wr.bottom - wr.top) {
                        // the source includes the invisible borders: take only the visible part of it
                        visSrc = RECT{in.left, in.top, ss.cx - in.right, ss.cy - in.bottom};
                        useVis = true;
                        t.srcIns = true;
                    }
                }
                t.visH = (fb.bottom - fb.top);
                if (t.adaptH) {
                    t.w = fb.right - fb.left;  // starts at the width it has now
                    visSrc = RECT{t.srcIns ? in.left : 0, t.srcIns ? in.top : 0, (t.srcIns ? in.left : 0) + t.w,
                                  (t.srcIns ? in.top : 0) + t.visH};
                    useVis = true;
                }
            }
        }
        DWM_THUMBNAIL_PROPERTIES p{};
        p.dwFlags = DWM_TNP_RECTDESTINATION | DWM_TNP_VISIBLE | DWM_TNP_OPACITY | DWM_TNP_SOURCECLIENTAREAONLY |
                    (srcRect || useVis ? DWM_TNP_RECTSOURCE : 0);
        p.rcDestination = SlideRectAt(t, off);
        if (srcRect) p.rcSource = *srcRect;
        else if (useVis) p.rcSource = visSrc;
        p.fVisible = TRUE;
        p.opacity = 255;
        p.fSourceClientAreaOnly = FALSE;
        DwmUpdateThumbnailProperties(t.th, &p);
        g_slide.th.push_back(t);
    };

    HWND shell = GetShellWindow();
    std::vector<HWND> order;
    EnumWindows(SlideEnumProc, (LPARAM)&order);
    std::reverse(order.begin(), order.end());  // bottom first: DWM draws later thumbnails on top
    // The wallpaper: Progman and the WorkerW windows behind it (where Windows, or a wallpaper app, may draw it).
    {
        const RECT client{0, 0, RW(mon), RH(mon)};
        for (HWND h : order) {
            wchar_t cls[32] = {};
            GetClassNameW(h, cls, 32);
            if ((h != shell && wcscmp(cls, L"WorkerW") && wcscmp(cls, L"Progman")) || !IsWindowVisible(h)) continue;
            RECT sr{};
            GetWindowRect(h, &sr);
            RECT tmp;
            if (!IntersectRect(&tmp, &sr, &mon)) continue;
            RECT src{mon.left - sr.left, mon.top - sr.top, mon.right - sr.left, mon.bottom - sr.top};
            SlideThumb wall;
            wall.fixed = client;
            reg(h, wall, &src);
        }
    }
    // Fixed windows that are always on top (the dock, the top bar, the dock's pictures of minimized windows)
    // are not copied: they stay live, above the copy. A window that itself shows a live picture of another
    // window comes out empty in a copy, so the dock's minimized-window pictures turned into blurred glass
    // while sliding. The copy goes right below the lowest of them.
    HWND liveAbove = nullptr;
    for (HWND h : order) {
        // (the focus border is left out: drawn fixed in the copy it came loose from its sliding window)
        if (h == ov || h == g_ovw.wnd || h == g_indWnd || h == g_ovw.selWnd || h == g_ovw.gearWnd || h == shell || h == ::g_ov ||
            !IsWindowVisible(h) || IsIconic(h))
            continue;
        BOOL cloaked = FALSE;
        DwmGetWindowAttribute(h, DWMWA_CLOAKED, &cloaked, sizeof(cloaked));
        if (cloaked) continue;
        wchar_t cls[32] = {};
        GetClassNameW(h, cls, 32);
        if (!wcscmp(cls, L"WorkerW") || !wcscmp(cls, L"Progman")) continue;
        if (IsOwnWindow(h)) continue;  // the mod's own windows (settings panel...) stay put, live
        SlideThumb t;
        auto it = g_wins.find(h);
        if (it != g_wins.end() && it->second.hasCanvas && !it->second.iconic) {
            t.moving = true;
            g_slide.parked.push_back(h);
            t.canvas = it->second.canvas;
            RECT sc;
            if (StripCanvas(h, &sc)) t.canvas = sc;
            {
                std::lock_guard<std::mutex> lock(::g_stripLock);
                auto ar = ::g_stripAdaptRange.find(h);
                if (::g_stripAdaptive.count(h) && ar != ::g_stripAdaptRange.end()) {
                    t.adaptH = h;
                    t.lo = ar->second.first;
                    t.hi = ar->second.second;
                }
            }
        } else {
            RECT r, tmp;
            if (!GetWindowRect(h, &r) || !IntersectRect(&tmp, &r, &mon)) continue;
            const LONG_PTR ex = GetWindowLongPtrW(h, GWL_EXSTYLE);
            if (ex & WS_EX_TOPMOST) {
                if (!liveAbove) liveAbove = h;  // the first one found is the lowest (bottom first)
                continue;
            }
            // see-through overlays of other programs (NVIDIA overlay, mouse trails...): a copy of them shows
            // their hidden contents ("NVIDIA Overlay"), so they stay out
            if ((ex & WS_EX_LAYERED) && (ex & (WS_EX_TRANSPARENT | WS_EX_NOACTIVATE | WS_EX_TOOLWINDOW))) continue;
            t.fixed = r;
            OffsetRect(&t.fixed, -mon.left, -mon.top);  // fixed: widgets, other windows that don't slide...
        }
        reg(h, t, nullptr);
    }

    if (liveAbove)
        SetWindowPos(ov, liveAbove, 0, 0, 0, 0, SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE | SWP_SHOWWINDOW);
    else
        ShowWindow(ov, SW_SHOWNA);
    UpdateWindow(ov);
    if (g_set.showIndicator && g_indWnd) {
        ShowIndicator();
        SetWindowPos(g_indWnd, HWND_TOPMOST, 0, 0, 0, 0, SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE);
    }
    DwmFlush();  // the copy is on screen, identical to what was there
    // behind the copy, the last window of the row becomes as wide as the screen (on the primary monitor, so
    // it never shows on another one): its copy can then take any width up to that while sliding
    for (auto& x : g_slide.th) {
        if (!x.adaptH || x.w >= x.hi || IsHungAppWindow(x.adaptH) || IsZoomed(x.adaptH)) continue;
        RECT wr{};
        if (!GetWindowRect(x.adaptH, &wr)) continue;
        const LONG ow = x.hi + x.ins.left + x.ins.right;
        SetWindowPos(x.adaptH, nullptr, g_primaryWork.left, wr.top, ow, wr.bottom - wr.top,
                     SWP_NOZORDER | SWP_NOACTIVATE | SWP_NOOWNERZORDER | SWP_ASYNCWINDOWPOS);
    }
    // (the real windows stay where they are, behind the copy: moving them off the screen first made them cross
    // monitors with another scale, resize, and "bump" in the copy)
    {
        int moving = 0;
        for (const auto& x : g_slide.th) moving += x.moving ? 1 : 0;
        wchar_t cls[64] = L"-";
        if (liveAbove) GetClassNameW(liveAbove, cls, 64);
        Wh_Log(L"Slide: copy with %d windows (%d sliding), below [%s]", (int)g_slide.th.size(), moving, cls);
    }
    g_slide.active = true;
    return true;
}

// Slides the copy from one offset to another, one step per display refresh.
void SlideAnimate(double fromOff, double toOff, double durMs) {
    const double t0 = OvNow();
    for (;;) {
        double t = (OvNow() - t0) / durMs;
        // gentle start and a long, soft landing (no jolt when it starts moving)
        const double tc = t < 0 ? 0 : (t > 1 ? 1 : t), u = 1 - tc;
        double e = 0.75 * (1 - u * u * u) + 0.25 * (tc * tc * (3 - 2 * tc));
        g_current = fromOff + (toOff - fromOff) * e;
        SlideApply(g_current);
        if (g_set.showIndicator && g_indWnd) RenderIndicator();
        PumpHooks();
        DwmFlush();
        if (t >= 1) break;
    }
}

// The real windows move once, behind the copy, which is then taken away.
void SlideEnd(double off) {
    if (!g_slide.active) return;
    ApplyOffset((int)std::lround(off), true);
    // the last window of the row gets the place and width its copy shows. (ApplyOffset went by its old width:
    // as wide as the screen it reached past the edge, was "parked" off every monitor, and the row shook while
    // the grid brought it back.) The grid then finds it already right.
    for (auto& x : g_slide.th) {
        if (!x.adaptH || IsHungAppWindow(x.adaptH) || IsZoomed(x.adaptH)) continue;
        auto wi = g_wins.find(x.adaptH);
        RECT wr{};
        if (wi == g_wins.end() || !GetWindowRect(x.adaptH, &wr)) continue;
        const LONG w = SlideAdaptWidth(x, off);
        RECT t = x.canvas;  // outer rectangle on the canvas, with the width the copy shows
        t.right = t.left + w + x.ins.left + x.ins.right;
        OffsetRect(&t, -(LONG)std::lround(off), 0);
        if (HitsOtherMonitor(t)) {
            // out of view: stays parked, just takes its width
            SetWindowPos(x.adaptH, nullptr, 0, 0, RW(t), wr.bottom - wr.top,
                         SWP_NOMOVE | SWP_NOZORDER | SWP_NOACTIVATE | SWP_NOOWNERZORDER | SWP_ASYNCWINDOWPOS);
            continue;
        }
        SetWindowPos(x.adaptH, nullptr, t.left, t.top, RW(t), RH(t),
                     SWP_NOZORDER | SWP_NOACTIVATE | SWP_NOOWNERZORDER | SWP_ASYNCWINDOWPOS);
        wi->second.lastSet = t;
        wi->second.parked = false;
    }
    // the copy only goes away once the real windows are exactly where it shows them (they move on their own
    // threads; a slow app showed up for a frame in the wrong place, and the windows "shook" when it stopped)
    int waited = 0;
    bool arrived = false;
    for (int k = 0; k < 12; k++) {
        PumpHooks();
        DwmFlush();
        waited = k + 1;
        bool there = true;
        for (HWND h : g_slide.parked) {
            auto it = g_wins.find(h);
            RECT r{};
            if (it == g_wins.end() || !GetWindowRect(h, &r) || IsHungAppWindow(h)) continue;
            const RECT& t = it->second.lastSet;
            if (r.left != t.left || r.top != t.top) there = false;
        }
        arrived = there;
        if (there && k >= 1) break;
    }
    Wh_Log(L"Slide: end, windows %s after %d frames", arrived ? L"in place" : L"STILL OUT of place", waited);
    ShowWindow(g_slideWnd, SW_HIDE);
    for (auto& x : g_slide.th)
        if (x.th) DwmUnregisterThumbnail(x.th);
    g_slide.th.clear();
    g_slide.parked.clear();
    g_slide.active = false;
}

double SlideDuration(double from, double to) {
    return 230 + std::min(170.0, std::fabs(to - from) / PageW() * 60);
}

// After a slide: the grid lays out the segment now in view.
void SlideSettle() {
    g_current = g_target = g_offset;
    g_alignPass = false;
    g_userGesture = false;
    ApplyIconicPending();
    Wh_SetIntValue(L"offset", g_offset);
    NotifyGrid(false);
    if (g_set.showIndicator) SetTimer(g_msgWnd.load(), TIMER_HIDE, 900, nullptr);
}

bool SlideTo(double t) {
    if (g_viewLocked) return true;  // presentation mode: nothing moves (and no other way is tried)
    if (!g_set.fluid || g_ovIsOpen || g_dragging || g_animating || SlideActive()) return false;
    BeginGesture();
    const double target = Target(t);
    if (std::fabs(target - g_offset) < 1) return true;
    NotifyGrid(true);
    const double from = g_offset;
    if (!SlideBegin(from)) {
        g_target = target;
        StartAnim();
        return true;
    }
    SlideAnimate(from, target, SlideDuration(from, target));
    SlideEnd(target);
    SlideSettle();
    return true;
}

double OvNow() {
    static LARGE_INTEGER f = [] { LARGE_INTEGER v; QueryPerformanceFrequency(&v); return v; }();
    LARGE_INTEGER c;
    QueryPerformanceCounter(&c);
    return (double)c.QuadPart * 1000.0 / (double)f.QuadPart;
}

double OvEase(double t) {
    t = t < 0 ? 0 : (t > 1 ? 1 : t);
    double u = 1 - t;
    return 1 - u * u * u;  // ease-out cubic: fast start, soft landing
}

RECT OvLerp(const RECT& a, const RECT& b, double e) {
    auto L = [&](LONG x, LONG y) { return (LONG)std::lround(x + (y - x) * e); };
    return RECT{L(a.left, b.left), L(a.top, b.top), L(a.right, b.right), L(a.bottom, b.bottom)};
}

int OvSegCount() {
    std::vector<std::pair<LONG, LONG>> e;
    StripEdges(&e);
    if (e.empty()) return 1;
    if (::g_stripCont)  // continuous strip: as many screen-wide panels as it spans, plus an empty one to drop into
        return std::max(1, (int)std::ceil((e.back().second - e.front().first) / (double)PageW() - 0.02)) + 1;
    return (int)e.size();
}

// Panels: where each segment sits in the overview (client coords of the overlay = monitor-relative).
void OvGeometry() {
    RefreshMonitors();
    g_ovw.mon = g_primaryMon;
    const double monW = RW(g_ovw.mon), monH = RH(g_ovw.mon);
    const double W = PageW(), H = std::max(1, RH(g_primaryWork));
    const int N = OvSegCount();
    UINT dpi = g_ovw.wnd ? GetDpiForWindow(g_ovw.wnd) : 96;
    g_ovw.gap = g_set.ovSeamless ? 0.0 : 28.0 * (dpi ? dpi : 96) / 96.0;
    double s = (0.92 * monW - (N - 1) * g_ovw.gap) / (N * W);
    s = std::min(s, 0.62);
    s = std::min(s, 0.78 * monH / H);
    s = std::max(s, 0.02);
    g_ovw.s = s;
    g_ovw.ox = (monW - (N * W * s + (N - 1) * g_ovw.gap)) / 2;
    g_ovw.oy = (monH - H * s) / 2;
    if ((int)g_ovw.panels.size() != N) {
        for (auto& p : g_ovw.panels)
            if (p.wall) DwmUnregisterThumbnail(p.wall);
        g_ovw.panels.assign(N, OvPanel{});
        HWND shell = GetShellWindow();
        RECT sr{};
        if (shell) GetWindowRect(shell, &sr);
        for (auto& p : g_ovw.panels) {
            // the continuous look shows the full-screen wallpaper behind the strip: no panel wallpapers
            if (!g_set.ovSeamless && shell && SUCCEEDED(DwmRegisterThumbnail(g_ovw.wnd, shell, &p.wall))) {
                DWM_THUMBNAIL_PROPERTIES tp{};
                tp.dwFlags = DWM_TNP_RECTSOURCE | DWM_TNP_SOURCECLIENTAREAONLY;
                tp.rcSource = RECT{g_ovw.mon.left - sr.left, g_ovw.mon.top - sr.top, g_ovw.mon.right - sr.left,
                                   g_ovw.mon.bottom - sr.top};
                tp.fSourceClientAreaOnly = FALSE;
                DwmUpdateThumbnailProperties(p.wall, &tp);
            } else {
                p.wall = nullptr;
            }
        }
    }
    for (int k = 0; k < N; k++) {
        OvPanel& p = g_ovw.panels[k];
        p.to = RECT{(LONG)std::lround(g_ovw.ox + k * (W * s + g_ovw.gap)), (LONG)std::lround(g_ovw.oy),
                    (LONG)std::lround(g_ovw.ox + k * (W * s + g_ovw.gap) + W * s), (LONG)std::lround(g_ovw.oy + H * s)};
    }
}

// The whole monitor of a segment on screen, at view offset 'off' (overlay client coords).
RECT OvPanelScreen(int k, double off) {
    const LONG W = PageW();
    LONG x = (LONG)std::lround(g_primaryWork.left + k * W - off) - g_ovw.mon.left;
    // the wallpaper thumbnail shows the whole monitor; the work area is part of it
    return RECT{x - (g_primaryWork.left - g_ovw.mon.left), 0, x - (g_primaryWork.left - g_ovw.mon.left) + RW(g_ovw.mon),
                RH(g_ovw.mon)};
}

int OvSegOf(const RECT& c) {
    const double W = PageW();
    int sg = (int)std::floor(((c.left + c.right) / 2.0 - g_primaryWork.left) / W);
    int N = (int)g_ovw.panels.size();
    return sg < 0 ? 0 : (sg >= N ? N - 1 : sg);
}

RECT OvRectOf(const RECT& c, int sg) {
    const double W = PageW(), s = g_ovw.s;
    // panels show the whole monitor; windows are placed relative to the monitor's top-left corner
    const RECT& p = g_ovw.panels[sg].to;
    double lx = c.left - (g_primaryWork.left + sg * W) + (g_primaryWork.left - g_ovw.mon.left);
    double ly = c.top - g_ovw.mon.top;
    return RECT{(LONG)std::lround(p.left + lx * s), (LONG)std::lround(p.top + ly * s),
                (LONG)std::lround(p.left + (lx + RW(c)) * s), (LONG)std::lround(p.top + (ly + RH(c)) * s)};
}

RECT OvScreenOf(const RECT& c, double off) {
    RECT r = c;
    OffsetRect(&r, -(LONG)std::lround(off) - g_ovw.mon.left, -g_ovw.mon.top);
    return r;
}

void OvPanelTargets() {
    // wallpaper panels map the work area of the panel; the wallpaper source is the whole monitor, so the
    // panel destination is grown to the monitor proportionally
    const double s = g_ovw.s;
    for (auto& p : g_ovw.panels) {
        RECT m = p.to;
        m.left -= (LONG)std::lround((g_primaryWork.left - g_ovw.mon.left) * s);
        m.top -= (LONG)std::lround((g_primaryWork.top - g_ovw.mon.top) * s);
        m.right += (LONG)std::lround((g_ovw.mon.right - g_primaryWork.right) * s);
        m.bottom += (LONG)std::lround((g_ovw.mon.bottom - g_primaryWork.bottom) * s);
        p.to = m;
    }
}

void OvSetThumb(HTHUMBNAIL th, const RECT& r, BYTE opacity = 255) {
    if (!th) return;
    DWM_THUMBNAIL_PROPERTIES tp{};
    tp.dwFlags = DWM_TNP_RECTDESTINATION | DWM_TNP_VISIBLE | DWM_TNP_OPACITY | DWM_TNP_SOURCECLIENTAREAONLY;
    tp.rcDestination = r;
    tp.fVisible = TRUE;
    tp.opacity = opacity;
    tp.fSourceClientAreaOnly = FALSE;
    DwmUpdateThumbnailProperties(th, &tp);
}

void OvApplyCur(bool paint = true) {
    // wallpaper over the whole screen: identical to the real desktop at the start, a bit darker when
    // zoomed out so the windows stand out
    const double dimTo = g_set.ovSeamless ? 0.78 : 0.55;
    double k = 1.0;
    if (g_ovw.phase == 1) k = 1 - (1 - dimTo) * g_ovw.e;
    else if (g_ovw.phase == 2) k = dimTo;
    else if (g_ovw.phase == 3) k = dimTo + (1 - dimTo) * g_ovw.e;
    if (g_ovw.bg) {
        HWND shell = GetShellWindow();
        RECT sr{};
        if (shell) GetWindowRect(shell, &sr);
        DWM_THUMBNAIL_PROPERTIES tp{};
        tp.dwFlags = DWM_TNP_RECTDESTINATION | DWM_TNP_RECTSOURCE | DWM_TNP_VISIBLE | DWM_TNP_OPACITY |
                     DWM_TNP_SOURCECLIENTAREAONLY;
        tp.rcDestination = RECT{0, 0, RW(g_ovw.mon), RH(g_ovw.mon)};
        tp.rcSource = RECT{g_ovw.mon.left - sr.left, g_ovw.mon.top - sr.top, g_ovw.mon.right - sr.left,
                           g_ovw.mon.bottom - sr.top};
        tp.fVisible = TRUE;
        tp.opacity = (BYTE)std::lround(255 * k);
        tp.fSourceClientAreaOnly = FALSE;
        DwmUpdateThumbnailProperties(g_ovw.bg, &tp);
    }
    for (auto& p : g_ovw.panels) OvSetThumb(p.wall, p.cur);
    for (auto& w : g_ovw.wins) OvSetThumb(w.th, w.cur);
    if (paint) OvShowSel();
}

// Windows shown in the overview: the canvas windows, bottom first (DWM draws later thumbnails on top).
BOOL CALLBACK OvEnumProc(HWND h, LPARAM lp) {
    auto* v = (std::vector<HWND>*)lp;
    auto it = g_wins.find(h);
    if (it != g_wins.end() && it->second.hasCanvas && !it->second.iconic && IsWindowVisible(h) && !IsIconic(h))
        v->push_back(h);
    return TRUE;
}

// Rebuilds the thumbnails (keeps the existing ones), recomputing where each one goes in the overview.
void OvCollect() {
    std::vector<HWND> order;
    EnumWindows(OvEnumProc, (LPARAM)&order);
    std::reverse(order.begin(), order.end());
    for (auto& w : g_ovw.wins) w.seen = false;
    std::vector<OvThumb> next;
    for (HWND h : order) {
        OvThumb t;
        for (auto& w : g_ovw.wins)
            if (w.h == h) {
                t = w;
                w.th = nullptr;  // moved to 'next'
                break;
            }
        t.h = h;
        t.canvas = g_wins[h].canvas;
        RECT sc;
        if (StripCanvas(h, &sc)) t.canvas = sc;
        t.seg = OvSegOf(t.canvas);
        t.to = OvRectOf(t.canvas, t.seg);
        if (!t.th && FAILED(DwmRegisterThumbnail(g_ovw.wnd, h, &t.th))) t.th = nullptr;
        next.push_back(t);
    }
    for (auto& w : g_ovw.wins)
        if (w.th) DwmUnregisterThumbnail(w.th);
    g_ovw.wins.swap(next);
}

void OvClose(int seg, HWND focus);

LRESULT CALLBACK OvWndProc(HWND h, UINT msg, WPARAM wp, LPARAM lp);

void OvOpen(bool locked) {
    if (g_viewLocked) return;  // presentation mode: the overview would show the whole desktop
    if (g_ovw.open) {
        if (locked && !g_ovw.locked) {
            g_ovw.locked = true;
            OvActivatable(true);
            SetForegroundWindow(g_ovw.wnd);
        }
        return;
    }
    if (g_dragging || g_slide.active) return;
    if (g_animating) {  // finish the slide instantly
        KillTimer(g_msgWnd.load(), TIMER_ANIM);
        g_current = g_target;
        ApplyOffset((int)std::lround(g_current));
        g_animating = false;
        OnSettle();
    }
    RefreshMonitors();
    Sync();
    if (!OvEnsureWnd()) return;
    g_ovw.open = true;
    g_ovIsOpen = true;
    g_ovHwnd = g_ovw.wnd;
    g_ovw.locked = locked;
    g_ovw.focus = nullptr;
    g_ovw.dragIdx = -1;
    g_ovw.dragging = false;
    g_ovw.sig.clear();
    {
        HWND shell = GetShellWindow();
        if (!g_ovw.bg && (!shell || FAILED(DwmRegisterThumbnail(g_ovw.wnd, shell, &g_ovw.bg)))) g_ovw.bg = nullptr;
    }
    OvGeometry();
    OvPanelTargets();
    g_ovw.sel = std::max(0, std::min((int)g_ovw.panels.size() - 1, (int)std::lround(g_offset / (double)PageW())));
    g_ovw.viewSeg = g_ovw.sel;
    g_ovw.e = 0;
    g_ovw.phase = 1;  // so the first frame shows the segment's own wallpaper
    for (int k = 0; k < (int)g_ovw.panels.size(); k++) {
        g_ovw.panels[k].from = OvPanelScreen(k, g_offset);
        g_ovw.panels[k].cur = g_ovw.panels[k].from;
    }
    OvCollect();
    if (::g_stripCont) {
        // continuous strip: start on the window in focus (or the first one on screen)
        auto row = OvRow();
        HWND fg = GetForegroundWindow();
        g_ovw.selH = OvRowIndexOf(row, fg) >= 0 ? fg : nullptr;
        for (int k : row)
            if (!g_ovw.selH && g_ovw.wins[k].canvas.right - g_offset > g_primaryWork.left) g_ovw.selH = g_ovw.wins[k].h;
        if (!g_ovw.selH && !row.empty()) g_ovw.selH = g_ovw.wins[row.front()].h;
    }
    for (auto& w : g_ovw.wins) {
        w.from = OvScreenOf(w.canvas, g_offset);
        w.cur = w.from;
    }
    OvApplyCur(false);  // first frame = exactly what is on screen, so showing the overlay does not flash
    OvActivatable(locked);
    ShowWindow(g_ovw.wnd, locked ? SW_SHOW : SW_SHOWNA);
    UpdateWindow(g_ovw.wnd);
    if (locked) SetForegroundWindow(g_ovw.wnd);
    if (g_indWnd) ShowWindow(g_indWnd, SW_HIDE);
    g_ovw.phase = 1;
    DwmFlush();
    // zoom out, one step per display refresh
    g_ovw.t0 = OvNow();
    for (;;) {
        double t = (OvNow() - g_ovw.t0) / kOvOpenMs;
        g_ovw.e = OvEase(t);
        for (auto& p : g_ovw.panels) p.cur = OvLerp(p.from, p.to, g_ovw.e);
        for (auto& w : g_ovw.wins) w.cur = OvLerp(w.from, w.to, g_ovw.e);
        OvApplyCur(false);
        PumpHooks();
        DwmFlush();
        if (t >= 1) break;
    }
    g_ovw.phase = 2;
    OvApplyCur();
    SetTimer(g_msgWnd.load(), TIMER_OVMOD, 15, nullptr);
    SetTimer(g_msgWnd.load(), TIMER_OVREFRESH, 250, nullptr);
}


void OvFinish() {
    HWND mw = g_msgWnd.load();
    KillTimer(mw, TIMER_OVMOD);
    KillTimer(mw, TIMER_OVREFRESH);
    for (auto& w : g_ovw.wins)
        if (w.th) DwmUnregisterThumbnail(w.th);
    for (auto& p : g_ovw.panels)
        if (p.wall) DwmUnregisterThumbnail(p.wall);
    if (g_ovw.bg) DwmUnregisterThumbnail(g_ovw.bg);
    g_ovw.bg = nullptr;
    if (g_ovw.selWnd) ShowWindow(g_ovw.selWnd, SW_HIDE);
    if (g_ovw.gearWnd) ShowWindow(g_ovw.gearWnd, SW_HIDE);
    g_ovw.wins.clear();
    g_ovw.panels.clear();
    if (GetCapture() == g_ovw.wnd) ReleaseCapture();
    ShowWindow(g_ovw.wnd, SW_HIDE);
    OvActivatable(false);
    g_ovw.open = g_ovw.locked = false;
    g_ovIsOpen = false;
    g_ovw.phase = 0;
    NotifyGrid(false);  // the grid lays out the segment now in view
    HWND f = g_ovw.focus;
    if (f && IsWindow(f)) {
        SetForegroundWindow(f);
    } else {
        // focus the top window of the segment in view
        std::vector<HWND> order;
        EnumWindows(OvEnumProc, (LPARAM)&order);
        const double W = PageW();
        for (HWND h : order) {
            RECT c = g_wins[h].canvas, sc;
            if (StripCanvas(h, &sc)) c = sc;
            double cx = (c.left + c.right) / 2.0 - g_offset;
            if (cx >= g_primaryWork.left && cx < g_primaryWork.left + W) {
                SetForegroundWindow(h);
                break;
            }
        }
    }
}

// Dives into segment 'seg': the real windows move there right away (hidden by the overlay) and the
// thumbnails fly to their final place.
double StripRevealOffset(const RECT& c, double cur);

void OvClose(int seg, HWND focus) {
    if (!g_ovw.open || g_ovw.phase == 3) return;
    const double W = PageW();
    double target = ClampOffset(seg * W);
    if (::g_stripCont && focus) {  // continuous strip: dive in where the picked window shows whole
        RECT sc;
        if (StripVisible(focus, &sc)) target = FillSliver(CleanReveal(StripRevealOffset(sc, g_offset), sc));
    }
    RefreshMonitors();
    Sync();
    NotifyGrid(true);
    g_current = g_target = target;
    ApplyOffset((int)std::lround(target));
    ApplyIconicPending();
    Wh_SetIntValue(L"offset", g_offset);
    g_ovw.focus = focus;
    g_ovw.targetSeg = std::max(0, std::min((int)g_ovw.panels.size() - 1, (int)std::lround(target / W)));
    g_ovw.e = 0;
    for (int k = 0; k < (int)g_ovw.panels.size(); k++) {
        g_ovw.panels[k].from = g_ovw.panels[k].cur;
        g_ovw.panels[k].to = OvPanelScreen(k, target);
    }
    for (auto& w : g_ovw.wins) {
        w.from = w.cur;
        RECT c = g_wins.count(w.h) ? g_wins[w.h].canvas : w.canvas, sc;
        if (StripCanvas(w.h, &sc)) c = sc;
        w.to = OvScreenOf(c, target);
    }
    g_ovw.phase = 3;
    KillTimer(g_msgWnd.load(), TIMER_OVMOD);
    KillTimer(g_msgWnd.load(), TIMER_OVREFRESH);
    if (g_ovw.selWnd) ShowWindow(g_ovw.selWnd, SW_HIDE);
    if (g_ovw.gearWnd) ShowWindow(g_ovw.gearWnd, SW_HIDE);
    // dive in, one step per display refresh
    g_ovw.t0 = OvNow();
    for (;;) {
        double t = (OvNow() - g_ovw.t0) / kOvCloseMs;
        g_ovw.e = OvEase(t);
        for (auto& p : g_ovw.panels) p.cur = OvLerp(p.from, p.to, g_ovw.e);
        for (auto& w : g_ovw.wins) w.cur = OvLerp(w.from, w.to, g_ovw.e);
        OvApplyCur(false);
        PumpHooks();
        DwmFlush();
        if (t >= 1) break;
    }
    for (int k = 0; k < 2; k++) {  // let the real windows reach their place before uncovering them
        PumpHooks();
        DwmFlush();
    }
    OvFinish();
}

// While open: windows may change (the grid lays out a segment after a drag, a window closes...).
void OvRefresh() {
    // also not while the button is held on a window: the drag keeps an index into g_ovw.wins
    if (!g_ovw.open || g_ovw.phase != 2 || g_ovw.dragging || g_ovw.dragIdx >= 0) return;
    Sync();
    // skip when nothing changed (this runs a few times per second while the overview is open)
    std::vector<std::pair<HWND, RECT>> sig;
    for (auto& [h, w] : g_wins) {
        if (!w.hasCanvas || w.iconic) continue;
        RECT c = w.canvas, sc;
        if (StripCanvas(h, &sc)) c = sc;
        sig.push_back({h, c});
    }
    std::sort(sig.begin(), sig.end(), [](const auto& a, const auto& b) { return a.first < b.first; });
    sig.push_back({nullptr, RECT{OvSegCount(), 0, 0, 0}});
    auto same = [](const std::vector<std::pair<HWND, RECT>>& a, const std::vector<std::pair<HWND, RECT>>& b) {
        if (a.size() != b.size()) return false;
        for (size_t i = 0; i < a.size(); i++)
            if (a[i].first != b[i].first || !EqualRect(&a[i].second, &b[i].second)) return false;
        return true;
    };
    if (same(sig, g_ovw.sig)) return;
    const bool newCount = g_ovw.sig.empty() || g_ovw.sig.back().second.left != sig.back().second.left;
    g_ovw.sig.swap(sig);
    if (newCount && !g_set.ovSeamless) {
        // new panel wallpapers must stay under the windows: register the windows again, after them
        for (auto& w : g_ovw.wins)
            if (w.th) DwmUnregisterThumbnail(w.th);
        g_ovw.wins.clear();
    }
    OvGeometry();
    OvPanelTargets();
    OvCollect();
    for (auto& p : g_ovw.panels) p.cur = p.to;
    for (auto& w : g_ovw.wins) w.cur = w.to;
    if (g_ovw.sel >= (int)g_ovw.panels.size()) g_ovw.sel = (int)g_ovw.panels.size() - 1;
    OvApplyCur();
}

// Hold Ctrl+Win+Alt and tap the arrows; releasing the keys dives into the chosen segment.
void OvCheckModifiers() {
    if (!g_ovw.open || g_ovw.locked || g_ovw.phase == 3) return;
    auto down = [](int vk) { return (GetAsyncKeyState(vk) & 0x8000) != 0; };
    if (!down(VK_CONTROL) && !down(VK_MENU) && !down(VK_LWIN) && !down(VK_RWIN))
        OvClose(g_ovw.sel, ::g_stripCont ? g_ovw.selH : nullptr);
}

// Continuous strip: moves the picked window along the row (Shift + arrows, Home/End): to = new place.
void OvMoveSelWin(int to) {
    auto row = OvRow();
    const int at = OvRowIndexOf(row, g_ovw.selH);
    if (at < 0 || row.empty()) return;
    to = std::clamp(to, 0, (int)row.size() - 1);
    if (to == at) return;
    // goes before the window now at 'to' (or after it, moving right); to the end: no "before"
    HWND before = nullptr;
    if (to < at) before = g_ovw.wins[row[to]].h;
    else if (to + 1 < (int)row.size()) before = g_ovw.wins[row[to + 1]].h;
    PostThreadMessageW(::g_threadId, ::WM_APP_ROWMOVE, (WPARAM)before, (LPARAM)g_ovw.selH);
}

void OvMoveSel(int dir) {
    if (::g_stripCont) {  // continuous strip: from window to window
        auto row = OvRow();
        if (!row.empty()) {
            int at = OvRowIndexOf(row, g_ovw.selH);
            at = at < 0 ? 0 : std::clamp(at + dir, 0, (int)row.size() - 1);
            g_ovw.selH = g_ovw.wins[row[at]].h;
            g_ovw.sel = g_ovw.wins[row[at]].seg;
            OvShowSel();
            return;
        }
    }
    int N = (int)g_ovw.panels.size();
    g_ovw.sel = std::max(0, std::min(N - 1, g_ovw.sel + dir));
    OvShowSel();
}

int OvHitWin(POINT pt) {
    for (int i = (int)g_ovw.wins.size() - 1; i >= 0; i--)
        if (PtInRect(&g_ovw.wins[i].cur, pt)) return i;
    return -1;
}

int OvHitPanel(POINT pt) {
    int best = -1;
    double bestD = 1e18;
    for (int k = 0; k < (int)g_ovw.panels.size(); k++) {
        const RECT& r = g_ovw.panels[k].cur;
        double cx = (r.left + r.right) / 2.0;
        double d = std::fabs(pt.x - cx);
        if (d < bestD) {
            bestD = d;
            best = k;
        }
    }
    return best;
}

LRESULT CALLBACK OvWndProc(HWND h, UINT msg, WPARAM wp, LPARAM lp) {
    switch (msg) {
        case WM_PAINT: {
            PAINTSTRUCT ps;
            HDC hdc = BeginPaint(h, &ps);
            FillRect(hdc, &ps.rcPaint, (HBRUSH)GetStockObject(BLACK_BRUSH));
            EndPaint(h, &ps);
            return 0;
        }
        case WM_ERASEBKGND:
            return 1;
        case WM_MOUSEACTIVATE:
            return g_ovw.open ? MA_ACTIVATE : MA_NOACTIVATE;
        case WM_KEYDOWN:
            if (::g_stripCont && (GetKeyState(VK_CONTROL) & 0x8000) && g_ovw.selH &&
                (wp == VK_LEFT || wp == VK_RIGHT || wp == VK_UP || wp == VK_DOWN)) {
                // como no niri: Ctrl + ←/→ põe na coluna vizinha ou tira da coluna; Ctrl + ↑/↓ sobe ou desce nela
                const int act = wp == VK_LEFT ? 11 : wp == VK_RIGHT ? 12 : wp == VK_UP ? 13 : 14;
                PostThreadMessageW(::g_threadId, ::WM_APP_STRIP, act, (LPARAM)g_ovw.selH);
            } else if (::g_stripCont && (GetKeyState(VK_SHIFT) & 0x8000) && g_ovw.selH && (wp == VK_LEFT || wp == VK_RIGHT)) {
                PostThreadMessageW(::g_threadId, ::WM_APP_STRIP, wp == VK_RIGHT ? 4 : 5, (LPARAM)g_ovw.selH);
            } else if (::g_stripCont && (wp == VK_UP || wp == VK_DOWN)) {
                // a janela de cima / de baixo na mesma coluna
                auto row = OvRow();
                const int at = OvRowIndexOf(row, g_ovw.selH);
                const int to = at + (wp == VK_DOWN ? 1 : -1);
                if (at >= 0 && to >= 0 && to < (int)row.size() &&
                    std::abs(g_ovw.wins[row[to]].canvas.left - g_ovw.wins[row[at]].canvas.left) <= 2)
                    OvMoveSel(wp == VK_DOWN ? 1 : -1);
            } else if (::g_stripCont && (GetKeyState(VK_SHIFT) & 0x8000) &&
                (wp == VK_LEFT || wp == VK_RIGHT || wp == VK_HOME || wp == VK_END)) {
                // continuous strip: Shift + arrows move the picked window along the row; Shift + Home/End
                // send it to the start/end
                auto row = OvRow();
                const int at = OvRowIndexOf(row, g_ovw.selH);
                if (at >= 0)
                    OvMoveSelWin(wp == VK_LEFT ? at - 1 : wp == VK_RIGHT ? at + 1 : wp == VK_HOME ? 0 : (int)row.size() - 1);
            } else if (::g_stripCont && (wp == VK_HOME || wp == VK_END)) {
                auto row = OvRow();
                if (!row.empty()) OvMoveSel(wp == VK_HOME ? -(int)row.size() : (int)row.size());
            } else if (wp == VK_LEFT) OvMoveSel(-1);
            else if (wp == VK_RIGHT) OvMoveSel(1);
            else if (wp == VK_RETURN || wp == VK_SPACE) OvClose(g_ovw.sel, ::g_stripCont ? g_ovw.selH : nullptr);
            else if (wp == VK_ESCAPE) OvClose((int)std::lround(g_offset / (double)PageW()), nullptr);
            else if (wp == 'G') PostThreadMessageW(::g_threadId, ::WM_APP_SEGLAYOUT, (WPARAM)g_ovw.sel, 0);
            return 0;
        case WM_LBUTTONDOWN: {
            if (g_ovw.phase == 3) return 0;
            POINT pt{(short)LOWORD(lp), (short)HIWORD(lp)};
            if (PtInRect(&g_ovw.gearRc, pt)) {  // the gear: settings panel
                OvClose((int)std::lround(g_offset / (double)PageW()), nullptr);
                ::panel::RequestOpen();
                return 0;
            }
            g_ovw.dragIdx = OvHitWin(pt);
            g_ovw.dragStart = pt;
            g_ovw.dragging = false;
            SetCapture(h);
            return 0;
        }
        case WM_MOUSEMOVE: {
            if (g_ovw.dragIdx < 0 || g_ovw.dragIdx >= (int)g_ovw.wins.size() || !(wp & MK_LBUTTON)) return 0;
            POINT pt{(short)LOWORD(lp), (short)HIWORD(lp)};
            int dx = pt.x - g_ovw.dragStart.x, dy = pt.y - g_ovw.dragStart.y;
            if (!g_ovw.dragging && dx * dx + dy * dy < 36) return 0;
            OvThumb& w = g_ovw.wins[g_ovw.dragIdx];
            if (!g_ovw.dragging) {
                g_ovw.dragging = true;
                // on top of the others while dragging
                if (w.th) DwmUnregisterThumbnail(w.th);
                if (FAILED(DwmRegisterThumbnail(h, w.h, &w.th))) w.th = nullptr;
                if (!g_ovw.locked) {  // a drag keeps the overview open
                    g_ovw.locked = true;
                    OvActivatable(true);
                    SetForegroundWindow(h);
                }
            }
            RECT r = w.to;
            OffsetRect(&r, dx, dy);
            w.cur = r;
            OvSetThumb(w.th, r, 220);
            int p = OvHitPanel(pt);
            if (p != g_ovw.sel) {
                g_ovw.sel = p;
                OvShowSel();
            }
            return 0;
        }
        case WM_LBUTTONUP: {
            if (GetCapture() == h) ReleaseCapture();
            POINT pt{(short)LOWORD(lp), (short)HIWORD(lp)};
            int idx = g_ovw.dragIdx;
            g_ovw.dragIdx = -1;
            if (g_ovw.dragging && idx >= 0 && idx < (int)g_ovw.wins.size()) {
                g_ovw.dragging = false;
                int p = OvHitPanel(pt);
                OvThumb& w = g_ovw.wins[idx];
                HWND onto = nullptr;
                bool upper = false;
                if (::g_stripCont && ::StripActive() && StripCanvas(w.h, nullptr))
                    for (auto& o : g_ovw.wins) {
                        if (o.h == w.h || !StripCanvas(o.h, nullptr)) continue;
                        const LONG ww = o.cur.right - o.cur.left;
                        // solta no meio de outra janela (não perto das laterais): empilha com ela
                        if (pt.y >= o.cur.top && pt.y < o.cur.bottom && pt.x >= o.cur.left + ww / 4 && pt.x < o.cur.right - ww / 4) {
                            onto = o.h;
                            upper = pt.y < (o.cur.top + o.cur.bottom) / 2;
                        }
                    }
                if (onto) {
                    g_ovw.selH = w.h;
                    PostThreadMessageW(::g_threadId, upper ? ::WM_APP_ROWSTACKUP : ::WM_APP_ROWSTACK, (WPARAM)onto, (LPARAM)w.h);
                } else if (::g_stripCont && ::StripActive() && StripCanvas(w.h, nullptr)) {
                    // continuous strip: it goes before the first window whose middle is past the drop point
                    HWND before = nullptr;
                    LONG bestX = LONG_MAX;
                    for (auto& o : g_ovw.wins) {
                        if (o.h == w.h || !StripCanvas(o.h, nullptr)) continue;
                        const LONG cx = (o.cur.left + o.cur.right) / 2;
                        if (cx > pt.x && o.canvas.left < bestX) {
                            bestX = o.canvas.left;
                            before = o.h;
                        }
                    }
                    g_ovw.selH = w.h;
                    PostThreadMessageW(::g_threadId, ::WM_APP_ROWMOVE, (WPARAM)before, (LPARAM)w.h);
                } else if (p >= 0 && p != w.seg && !::StripActive()) {
                    // without the grid: the window keeps its place inside the segment it was dropped on
                    MoveFreeBySegments(w.h, p - w.seg, false);
                    auto mw = g_wins.find(w.h);
                    if (mw != g_wins.end()) {
                        w.canvas = mw->second.canvas;
                        w.seg = OvSegOf(w.canvas);
                        w.to = OvRectOf(w.canvas, w.seg);
                    }
                } else if (p >= 0 && p != w.seg) {
                    PostThreadMessageW(::g_threadId, ::WM_APP_SEGMOVE, (WPARAM)p, (LPARAM)w.h);
                }
                w.cur = w.to;  // back to its place until the grid lays it out in the new segment
                OvSetThumb(w.th, w.cur);
                return 0;
            }
            g_ovw.dragging = false;
            if (idx >= 0 && idx < (int)g_ovw.wins.size())
                OvClose(g_ovw.wins[idx].seg, g_ovw.wins[idx].h);
            else {
                int p = OvHitPanel(pt);
                if (p >= 0) OvClose(p, nullptr);
            }
            return 0;
        }
        case WM_RBUTTONUP:
            OvClose((int)std::lround(g_offset / (double)PageW()), nullptr);
            return 0;
    }
    return DefWindowProcW(h, msg, wp, lp);
}

LRESULT CALLBACK MsgWndProc(HWND h, UINT msg, WPARAM wp, LPARAM lp) {
    switch (msg) {
        case WM_APP_SCROLLBY:
            ScrollBy((int)(INT_PTR)wp);
            return 0;
        case WM_APP_DRAG_BEGIN:
            DragBegin((int)(INT_PTR)wp);
            return 0;
        case WM_APP_DRAG_MOVE:
            DragMove();
            return 0;
        case WM_APP_DRAG_END:
            DragEnd();
            return 0;
        case WM_APP_REVEAL:
            RevealStrip((HWND)wp);
            return 0;
        case WM_APP_ALTTABEND:
            // wait for the chosen window to come to the front (and to be restored, if it was minimized)
            SetTimer(h, TIMER_ALTTAB, 140, nullptr);
            return 0;
        case WM_APP_SHIFTVIEW: {
            // empty segments before the view were removed: everything after them moved left by dx on the
            // canvas, so the view moves with it and nothing changes on screen
            const int dx = (int)(INT_PTR)wp;
            g_offset -= dx;
            g_current -= dx;
            g_target -= dx;
            for (auto& [hw, w] : g_wins) OffsetRect(&w.canvas, -dx, 0);
            Wh_SetIntValue(L"offset", g_offset);
            return 0;
        }
        case WM_APP_DISPLAY:
            // monitors changed (one plugged or unplugged, resolution, waking up): which windows have to be
            // parked depends on the other monitors, so every window is put again for the same view. Before,
            // a window parked for a monitor that was then unplugged stayed hidden until the view moved.
            if (!g_animating && !g_dragging && !SlideActive()) {
                RefreshMonitors();
                Sync();
                ApplyOffset(g_offset, true);
                Wh_Log(L"Canvas: monitors changed, windows put again for the current view");
            } else {
                SetTimer(h, TIMER_DISPLAY, 300, nullptr);  // busy: try again in a moment
            }
            return 0;
        case WM_APP_CLAMP:
            // the strip changed: keep the view inside it and lined up with a column
            if (!g_animating && !g_dragging) {
                RefreshMonitors();
                double t = StopAt(g_offset, g_offset);
                if (std::fabs(t - g_offset) > 1) ScrollTo(t);
            }
            return 0;
        case WM_APP_PAGE: {
            int dir = (int)(INT_PTR)wp;
            if (Aligning())
                ScrollColumns(dir);
            else
                ScrollBy((int)(dir * RW(g_primaryWork) / 2.0));
            return 0;
        }
        case WM_APP_RELOAD:
            LoadSettings();
            RegisterKeys();
            if (!g_set.showIndicator && g_indWnd) ShowWindow(g_indWnd, SW_HIDE);
            return 0;
        case WM_HOTKEY: {
            if (wp == HK_LOCK) {
                ::ToggleViewLock();
                return 0;
            }
            if (wp == HK_LEFT || wp == HK_RIGHT) {
                const int dir = wp == HK_LEFT ? -1 : 1;
                if (g_set.overview) {
                    // zoom out and pick a segment; releasing Ctrl+Win+Alt dives into it
                    if (!g_ovw.open) OvOpen(false);
                    if (g_ovw.open) OvMoveSel(dir);
                } else {
                    // exactly what one Shift + wheel notch does (holding the keys repeats it, so the
                    // desktop keeps sliding)
                    ScrollBy(dir * g_set.scrollStep);
                }
            } else if (wp == HK_HOME) {
                if (g_ovw.open) OvClose(0, nullptr);
                else ScrollTo(0);
            } else if (wp == HK_OVERVIEW) {
                if (!g_ovw.open) OvOpen(true);
                else if (!g_ovw.locked) OvOpen(true);
                else OvClose(g_ovw.sel, ::g_stripCont ? g_ovw.selH : nullptr);
            } else if ((wp == HK_MOVENEXT || wp == HK_MOVEPREV) && g_ovw.open && ::g_stripCont) {
                // in the overview: the picked window moves along the row
                if (g_ovw.selH)
                    PostThreadMessageW(::g_threadId, ::WM_APP_STRIP, wp == HK_MOVENEXT ? 4 : 5, (LPARAM)g_ovw.selH);
            } else if (wp == HK_MOVENEXT || wp == HK_MOVEPREV) {
                if (::StripActive())
                    PostThreadMessageW(::g_threadId, ::WM_APP_STRIP, wp == HK_MOVENEXT ? 4 : 5, 0);
                else  // without the grid the canvas moves the window itself
                    MoveFreeBySegments(GetForegroundWindow(), wp == HK_MOVENEXT ? 1 : -1, true);
            }
            return 0;
        }
        case WM_TIMER:
            switch (wp) {
                case TIMER_DISPLAY:
                    KillTimer(h, TIMER_DISPLAY);
                    PostMessageW(h, WM_APP_DISPLAY, 0, 0);
                    break;
                case TIMER_ANIM:
                    AnimTick();
                    break;
                case TIMER_HIDE:
                    KillTimer(h, TIMER_HIDE);
                    SetTimer(h, TIMER_FADE, 16, nullptr);
                    break;
                case TIMER_FADE:
                    FadeTick();
                    break;
                case TIMER_OVMOD:
                    OvCheckModifiers();
                    break;
                case TIMER_OVREFRESH:
                    OvRefresh();
                    break;
                case TIMER_ALTTAB: {
                    KillTimer(h, TIMER_ALTTAB);
                    HWND fg = GetForegroundWindow();
                    if (fg && fg != g_ovHwnd && !g_ovIsOpen) {
                        g_holdViewUntil = 0;  // a deliberate choice: never held back
                        PostThreadMessageW(::g_threadId, ::WM_APP_ALTTAB, 0, (LPARAM)fg);
                    }
                    break;
                }
                case TIMER_WHEEL:
                    WheelSlideTick();
                    break;
                case TIMER_REFOCUS:
                    KillTimer(h, TIMER_REFOCUS);
                    RefocusInView();
                    break;
                case TIMER_FOCUS:
                    KillTimer(h, TIMER_FOCUS);
                    HandleFocus(g_focusPending);
                    g_focusPending = nullptr;
                    break;
            }
            return 0;
        // (no WM_DISPLAYCHANGE here: a message-only window gets no broadcasts; the monitors are re-read
        // before every use instead)
        case WM_APP_EXIT:
            DestroyWindow(h);
            return 0;
        case WM_DESTROY:
            PostQuitMessage(0);
            return 0;
    }
    return DefWindowProcW(h, msg, wp, lp);
}

// The low-level mouse hook runs on its own thread: whatever the canvas thread is doing (a slide, the
// overview), the mouse of the whole system never waits for it.
HANDLE g_hookThread = nullptr;
DWORD g_hookThreadId = 0;

// Alt+Tab: Tab pressed while Alt is held, then Alt released = a window was chosen (Esc cancels).
LRESULT CALLBACK KeyboardProc(int code, WPARAM wp, LPARAM lp) {
    if (code == HC_ACTION && g_set.altTab) {
        const auto* k = (const KBDLLHOOKSTRUCT*)lp;
        const bool down = wp == WM_KEYDOWN || wp == WM_SYSKEYDOWN;
        const bool up = wp == WM_KEYUP || wp == WM_SYSKEYUP;
        if (down && k->vkCode == VK_TAB && (GetAsyncKeyState(VK_MENU) & 0x8000)) g_altTabSeen = true;
        else if (down && k->vkCode == VK_ESCAPE) g_altTabSeen = false;
        else if (up && (k->vkCode == VK_MENU || k->vkCode == VK_LMENU || k->vkCode == VK_RMENU) &&
                 g_altTabSeen.exchange(false))
            Post(WM_APP_ALTTABEND);
    }
    return CallNextHookEx(nullptr, code, wp, lp);
}

// The Windows task switcher also says when it ends (covers Alt+Tab replacements that swallow the keys).
void CALLBACK SwitchEventProc(HWINEVENTHOOK, DWORD ev, HWND, LONG, LONG, DWORD, DWORD) {
    if (ev == EVENT_SYSTEM_SWITCHEND && g_set.altTab) Post(WM_APP_ALTTABEND);
}

DWORD WINAPI HookThreadProc(LPVOID ready) {
    MSG m;
    PeekMessageW(&m, nullptr, WM_USER, WM_USER, PM_NOREMOVE);
    g_mouseHook = SetWindowsHookExW(WH_MOUSE_LL, MouseProc, THIS_INSTANCE, 0);
    g_kbHook = SetWindowsHookExW(WH_KEYBOARD_LL, KeyboardProc, THIS_INSTANCE, 0);
    SetEvent((HANDLE)ready);
    while (GetMessageW(&m, nullptr, 0, 0) > 0) {
        TranslateMessage(&m);
        DispatchMessageW(&m);
    }
    if (g_mouseHook) UnhookWindowsHookEx(g_mouseHook);
    if (g_kbHook) UnhookWindowsHookEx(g_kbHook);
    g_mouseHook = nullptr;
    g_kbHook = nullptr;
    return 0;
}

DWORD WINAPI ThreadProc(LPVOID) {
    SetThreadDpiAwarenessContext(DPI_AWARENESS_CONTEXT_PER_MONITOR_AWARE_V2);

    Gdiplus::GdiplusStartupInput gsi;
    Gdiplus::GdiplusStartup(&g_gdipToken, &gsi, nullptr);

    WNDCLASSW wc{};
    wc.lpfnWndProc = MsgWndProc;
    wc.hInstance = THIS_INSTANCE;
    wc.lpszClassName = kMsgClass;
    RegisterClassW(&wc);

    WNDCLASSW ic{};
    ic.lpfnWndProc = DefWindowProcW;
    ic.hInstance = THIS_INSTANCE;
    ic.lpszClassName = kIndClass;
    RegisterClassW(&ic);

    WNDCLASSW oc{};
    oc.lpfnWndProc = OvWndProc;
    oc.hInstance = THIS_INSTANCE;
    oc.lpszClassName = kOvClass;
    oc.hCursor = LoadCursorW(nullptr, IDC_ARROW);
    RegisterClassW(&oc);

    WNDCLASSW sc{};
    sc.lpfnWndProc = SlideWndProc;
    sc.hInstance = THIS_INSTANCE;
    sc.lpszClassName = kSlideClass;
    sc.hCursor = LoadCursorW(nullptr, IDC_ARROW);
    RegisterClassW(&sc);

    HWND mw = CreateWindowExW(0, kMsgClass, L"", 0, 0, 0, 0, 0, HWND_MESSAGE, nullptr,
                              THIS_INSTANCE, nullptr);
    g_indWnd = CreateWindowExW(WS_EX_LAYERED | WS_EX_TOOLWINDOW | WS_EX_TOPMOST |
                                   WS_EX_TRANSPARENT | WS_EX_NOACTIVATE,
                               kIndClass, L"", WS_POPUP, 0, 0, 1, 1, nullptr, nullptr,
                               THIS_INSTANCE, nullptr);
    g_msgWnd = mw;

    // From here on, windows can be moved off every screen (parked, or simply on a segment out of view): the
    // flag is set for the whole run and cleared by a clean RestoreAll, so a crash can never skip the rescue.
    NoteParked();
    RefreshMonitors();
    g_offset = Wh_GetIntValue(L"offset", 0);
    g_current = g_target = g_offset;
    if (g_offset) EnumWindows(AdoptEnumProc, 0);
    Sync();

    {
        HANDLE ready = CreateEventW(nullptr, TRUE, FALSE, nullptr);
        g_hookThread = CreateThread(nullptr, 0, HookThreadProc, ready, 0, &g_hookThreadId);
        if (g_hookThread) WaitForSingleObject(ready, INFINITE);  // the thread signals as soon as its hooks are set
        CloseHandle(ready);
    }
    g_fgHook = SetWinEventHook(EVENT_SYSTEM_FOREGROUND, EVENT_SYSTEM_FOREGROUND, nullptr,
                               WinEventProc, 0, 0, WINEVENT_OUTOFCONTEXT);
    g_moveHook = SetWinEventHook(EVENT_SYSTEM_MOVESIZESTART, EVENT_SYSTEM_MOVESIZEEND,
                                 nullptr, WinEventProc, 0, 0, WINEVENT_OUTOFCONTEXT);
    g_minHook = SetWinEventHook(EVENT_SYSTEM_MINIMIZESTART, EVENT_SYSTEM_MINIMIZESTART, nullptr, WinEventProc, 0,
                                0, WINEVENT_OUTOFCONTEXT);
    g_switchHook = SetWinEventHook(EVENT_SYSTEM_SWITCHSTART, EVENT_SYSTEM_SWITCHEND, nullptr, SwitchEventProc, 0, 0,
                                   WINEVENT_OUTOFCONTEXT);
    g_goneHook = SetWinEventHook(EVENT_OBJECT_DESTROY, EVENT_OBJECT_HIDE, nullptr, WinEventProc, 0, 0,
                                 WINEVENT_OUTOFCONTEXT);
    RegisterKeys();
    ::g_canvasActive = true;
    NotifyGrid(false);

    if (WaitForSingleObject(g_stopEvent, 0) == WAIT_OBJECT_0)
        PostMessageW(mw, WM_APP_EXIT, 0, 0);

    MSG msg;
    while (GetMessageW(&msg, nullptr, 0, 0) > 0) {
        TranslateMessage(&msg);
        DispatchMessageW(&msg);
    }

    // Cleanup: give every window back its original place.
    if (g_hookThread) {
        do {
            PostThreadMessageW(g_hookThreadId, WM_QUIT, 0, 0);
        } while (WaitForSingleObject(g_hookThread, 100) == WAIT_TIMEOUT);
        CloseHandle(g_hookThread);
        g_hookThread = nullptr;
    }
    if (g_fgHook) UnhookWinEvent(g_fgHook);
    if (g_moveHook) UnhookWinEvent(g_moveHook);
    if (g_minHook) UnhookWinEvent(g_minHook);
    if (g_goneHook) UnhookWinEvent(g_goneHook);
    if (g_switchHook) UnhookWinEvent(g_switchHook);
    g_switchHook = nullptr;
    g_minHook = g_goneHook = nullptr;
    g_mouseHook = nullptr;
    g_fgHook = g_moveHook = nullptr;
    g_hotkeysRegistered = false;

    if (g_ovw.open) OvFinish();
    if (g_ovw.wnd) DestroyWindow(g_ovw.wnd);
    g_ovw.wnd = nullptr;
    if (g_ovw.selWnd) DestroyWindow(g_ovw.selWnd);
    g_ovw.selWnd = nullptr;
    if (g_ovw.gearWnd) DestroyWindow(g_ovw.gearWnd);
    g_ovw.gearWnd = nullptr;
    if (g_slideWnd) DestroyWindow(g_slideWnd);
    g_slideWnd = nullptr;
    RestoreAll();
    ::g_canvasActive = false;
    NotifyGrid(false);

    g_msgWnd = nullptr;
    if (g_indWnd) DestroyWindow(g_indWnd);
    g_indWnd = nullptr;
    UnregisterClassW(kMsgClass, THIS_INSTANCE);
    UnregisterClassW(kIndClass, THIS_INSTANCE);
    UnregisterClassW(kOvClass, THIS_INSTANCE);
    UnregisterClassW(kSlideClass, THIS_INSTANCE);
    Gdiplus::GdiplusShutdown(g_gdipToken);
    return 0;
}

}  // namespace idesk

namespace idesk {

void Start() {
    LoadSettings();
    if (!g_set.enabled || g_thread) return;
    g_stopEvent = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    g_thread = CreateThread(nullptr, 0, ThreadProc, nullptr, 0, &g_threadIdCanvas);
}

void RequestShiftView(int dx) {
    HWND w = g_msgWnd.load();
    if (w) PostMessageW(w, WM_APP_SHIFTVIEW, (WPARAM)(INT_PTR)dx, 0);
}

void RequestClamp() {
    HWND w = g_msgWnd.load();
    if (w) PostMessageW(w, WM_APP_CLAMP, 0, 0);
}

void RequestDisplayChanged() {
    HWND w = g_msgWnd.load();
    if (w) PostMessageW(w, WM_APP_DISPLAY, 0, 0);
}

void RequestReveal(HWND h) {
    HWND w = g_msgWnd.load();
    if (w) PostMessageW(w, WM_APP_REVEAL, (WPARAM)h, 0);
}

void RequestPages(int dir) {
    HWND w = g_msgWnd.load();
    if (w) PostMessageW(w, WM_APP_PAGE, (WPARAM)(INT_PTR)dir, 0);
}

void Stop() {
    if (!g_stopEvent) return;
    ::g_viewLocked = false;  // presentation mode belongs to the endless desktop: it ends with it
    SetEvent(g_stopEvent);
    HWND w = g_msgWnd.load();
    if (w) PostMessageW(w, WM_APP_EXIT, 0, 0);
    if (g_thread) {
        // wait for the thread to really end (unloading the mod while it still runs would crash)
        while (WaitForSingleObject(g_thread, 100) == WAIT_TIMEOUT) {
            HWND w2 = g_msgWnd.load();
            if (w2) PostMessageW(w2, WM_APP_EXIT, 0, 0);
            else if (g_threadIdCanvas) PostThreadMessageW(g_threadIdCanvas, WM_QUIT, 0, 0);  // its window was never made
        }
        CloseHandle(g_thread);
        g_thread = nullptr;
    }
    CloseHandle(g_stopEvent);
    g_stopEvent = nullptr;
}

void SettingsChanged() {
    bool enabled = ::CfgBool(L"general.canvasOn");
    if (!enabled) {
        Stop();  // every window goes back to the first screen
        return;
    }
    if (!g_thread) {
        Start();
        return;
    }
    HWND w = g_msgWnd.load();
    if (w) PostMessageW(w, WM_APP_RELOAD, 0, 0);
}

}  // namespace idesk

// ---------------------------------------------------------------------------
// Pontos de entrada da mod (tool mod: roda no processo windhawk.exe dedicado)
// ---------------------------------------------------------------------------


////////////////////////////////////////////////////////////////////////////////
// Janelas de teste: janelas vazias, com moldura normal, numa thread só delas (a grade e o canvas mexem nelas
// de outras threads, como fariam com a janela de qualquer app). A thread termina quando a última fecha.
namespace testwin {
enum : UINT { WM_T_OPEN = WM_APP + 1, WM_T_CLOSEALL };
static std::mutex g_lock;
static HANDLE g_thr = nullptr;
static DWORD g_tid = 0;
static std::atomic<int> g_count{0};
static int g_serial = 0;
static HANDLE g_ready = nullptr;
// the settings panel: it stays above the test windows while there are any, so the next button can be clicked
static std::atomic<HWND> g_keepAbove{nullptr};

static void PanelAbove(bool on) {
    HWND p = g_keepAbove.load();
    if (p && IsWindow(p))
        // async: the panel's thread may be the one waiting for this thread to end ("close the test
        // windows"), and a synchronous call to its window would wait for it forever
        SetWindowPos(p, on ? HWND_TOPMOST : HWND_NOTOPMOST, 0, 0, 0, 0,
                     SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE | SWP_ASYNCWINDOWPOS);
}

static const UINT32 kColors[] = {0x0A84FF, 0xBF5AF2, 0xFF375F, 0xFF9F0A, 0x30D158, 0x64D2FF, 0x5E5CE6, 0xFFD60A};

static LRESULT CALLBACK Proc(HWND h, UINT msg, WPARAM wp, LPARAM lp) {
    switch (msg) {
        case WM_PAINT: {
            PAINTSTRUCT ps;
            HDC dc = BeginPaint(h, &ps);
            RECT rc;
            GetClientRect(h, &rc);
            const int n = (int)GetWindowLongPtrW(h, GWLP_USERDATA);
            const UINT32 c = kColors[(n - 1) % (int)(sizeof(kColors) / sizeof(kColors[0]))];
            HBRUSH br = CreateSolidBrush(RGB((c >> 16) & 0xFF, (c >> 8) & 0xFF, c & 0xFF));
            FillRect(dc, &rc, br);
            DeleteObject(br);
            SetBkMode(dc, TRANSPARENT);
            SetTextColor(dc, RGB(255, 255, 255));
            const UINT dpi = GetDpiForWindow(h);
            const int big = std::max<int>(MulDiv(96, dpi, 96), std::min<int>(rc.right, rc.bottom) / 3);
            HFONT f1 = CreateFontW(-big, 0, 0, 0, FW_SEMIBOLD, 0, 0, 0, DEFAULT_CHARSET, 0, 0, CLEARTYPE_QUALITY, 0, L"Segoe UI Variable Display");
            HFONT f2 = CreateFontW(-MulDiv(15, dpi, 96), 0, 0, 0, FW_NORMAL, 0, 0, 0, DEFAULT_CHARSET, 0, 0, CLEARTYPE_QUALITY, 0, L"Segoe UI");
            HGDIOBJ old = SelectObject(dc, f1);
            const std::wstring num = std::to_wstring(n);
            RECT r1 = rc;
            r1.bottom = rc.bottom / 2 + big / 2;
            r1.top = r1.bottom - big - big / 4;
            DrawTextW(dc, num.c_str(), -1, &r1, DT_CENTER | DT_SINGLELINE | DT_BOTTOM);
            SelectObject(dc, f2);
            RECT r2 = rc;
            r2.top = r1.bottom + MulDiv(12, dpi, 96);
            r2.left += 16;
            r2.right -= 16;
            const std::wstring hint = Tr(L"Close it with the X or from the settings panel.", L"Feche pelo X ou pelo painel de configurações.");
            DrawTextW(dc, hint.c_str(), -1, &r2, DT_CENTER | DT_WORDBREAK);
            SelectObject(dc, old);
            DeleteObject(f1);
            DeleteObject(f2);
            EndPaint(h, &ps);
            return 0;
        }
        case WM_SIZE:
            InvalidateRect(h, nullptr, FALSE);
            return 0;
        case WM_ERASEBKGND:
            return 1;
        case WM_DESTROY:
            if (--g_count <= 0) {
                PanelAbove(false);  // no test window left: the panel goes back to normal
                PostQuitMessage(0);
            }
            return 0;
    }
    return DefWindowProcW(h, msg, wp, lp);
}

static BOOL CALLBACK CloseEnum(HWND h, LPARAM) {
    PostMessageW(h, WM_CLOSE, 0, 0);
    return TRUE;
}

static void OpenOne() {
    const int n = ++g_serial;
    const std::wstring title = std::wstring(Tr(L"Test window", L"Janela de teste")) + L" " + std::to_wstring(n);
    POINT pt{};
    GetCursorPos(&pt);
    HMONITOR mon = MonitorFromPoint(pt, MONITOR_DEFAULTTONEAREST);
    MONITORINFO mi{sizeof(mi)};
    GetMonitorInfoW(mon, &mi);
    const int w = (mi.rcWork.right - mi.rcWork.left) / 3, hgt = (mi.rcWork.bottom - mi.rcWork.top) / 2;
    const int off = ((n - 1) % 6) * 32;
    HWND h = CreateWindowExW(0, kTestClass, title.c_str(), WS_OVERLAPPEDWINDOW, mi.rcWork.left + 80 + off, mi.rcWork.top + 80 + off, w, hgt,
                             nullptr, nullptr, THIS_INSTANCE, nullptr);
    if (!h) return;
    SetWindowLongPtrW(h, GWLP_USERDATA, n);
    g_count++;
    // shown without taking the focus: the panel stays in front, ready for the next click
    ShowWindow(h, SW_SHOWNOACTIVATE);
    PanelAbove(true);
    Wh_Log(L"Test window %d opened", n);
}

static DWORD WINAPI Thread(LPVOID) {
    SetThreadDpiAwarenessContext(DPI_AWARENESS_CONTEXT_PER_MONITOR_AWARE_V2);
    g_serial = 0;  // a numeração recomeça a cada leva
    WNDCLASSW wc{};
    wc.lpfnWndProc = Proc;
    wc.hInstance = THIS_INSTANCE;
    wc.hCursor = LoadCursorW(nullptr, IDC_ARROW);
    wc.hIcon = LoadIconW(nullptr, IDI_APPLICATION);
    wc.lpszClassName = kTestClass;
    RegisterClassW(&wc);
    MSG msg;
    PeekMessageW(&msg, nullptr, 0, 0, PM_NOREMOVE);  // cria a fila antes de avisar que está pronta
    SetEvent(g_ready);
    bool any = false;
    while (GetMessageW(&msg, nullptr, 0, 0) > 0) {
        if (!msg.hwnd && msg.message == WM_T_OPEN) {
            OpenOne();
            any = true;
            continue;
        }
        if (!msg.hwnd && msg.message == WM_T_CLOSEALL) {
            if (!any || g_count <= 0) break;
            EnumThreadWindows(GetCurrentThreadId(), CloseEnum, 0);
            continue;
        }
        TranslateMessage(&msg);
        DispatchMessageW(&msg);
    }
    UnregisterClassW(kTestClass, THIS_INSTANCE);
    g_count = 0;
    return 0;
}

// devolve false se já há janelas demais
static bool Open() {
    std::lock_guard<std::mutex> lk(g_lock);
    if (g_thr && WaitForSingleObject(g_thr, 0) == WAIT_OBJECT_0) {
        CloseHandle(g_thr);
        g_thr = nullptr;
    }
    if (g_thr && g_count >= 12) return false;
    if (!g_thr) {
        g_ready = CreateEventW(nullptr, TRUE, FALSE, nullptr);
        g_thr = CreateThread(nullptr, 0, Thread, nullptr, 0, &g_tid);
        if (!g_thr) {
            CloseHandle(g_ready);
            return true;
        }
        WaitForSingleObject(g_ready, 5000);
        CloseHandle(g_ready);
        g_ready = nullptr;
    }
    PostThreadMessageW(g_tid, WM_T_OPEN, 0, 0);
    return true;
}

// fecha todas e espera a thread acabar
static void CloseAll() {
    std::lock_guard<std::mutex> lk(g_lock);
    if (!g_thr) return;
    if (WaitForSingleObject(g_thr, 0) == WAIT_TIMEOUT) {
        PostThreadMessageW(g_tid, WM_T_CLOSEALL, 0, 0);
        if (WaitForSingleObject(g_thr, 3000) == WAIT_TIMEOUT) {
            PostThreadMessageW(g_tid, WM_QUIT, 0, 0);
            WaitForSingleObject(g_thr, INFINITE);
        }
    }
    CloseHandle(g_thr);
    g_thr = nullptr;
    g_tid = 0;
}
}  // namespace testwin

namespace panel {
void Start();
void Stop();
void SettingsChanged();
}  // namespace panel

static bool g_coreGrid = true, g_coreCanvas = true;  // com o que a grade e a área sem fim estão rodando agora
static int g_coreCut = 100;

// Liga a grade (thread de trabalho) e a área sem fim (thread do canvas) com as configurações atuais.
static bool CoreStart() {
    LoadSettings();
    g_gridOn = CfgBool(L"general.gridOn");
    g_cutPct = CfgCutPct();
    g_coreCut = g_cutPct;
    g_stop = false;
    // a grade se organiza assim que a thread começa: com a área de trabalho sem fim ligada, ela já
    // precisa ignorar as janelas que ficaram em outras telas (fora do monitor)
    g_canvasActive = CfgBool(L"general.canvasOn");
    g_canvasOffset = g_canvasActive ? Wh_GetIntValue(L"offset", 0) : 0;
    g_coreGrid = g_gridOn;
    g_coreCanvas = g_canvasActive;
    g_thread = CreateThread(nullptr, 0, Worker, nullptr, 0, &g_threadId);
    if (!g_thread) return false;
    idesk::Start();
    return true;
}

static void CoreStop() {
    idesk::Stop();  // primeiro traz todas as janelas de volta para a primeira tela
    g_stop = true;
    if (g_thread) {
        // Repete até a fila de mensagens da thread existir; depois espera ela terminar, sem limite de tempo
        // (descarregar a DLL com a thread ainda rodando derrubaria o processo).
        do {
            PostThreadMessageW(g_threadId, WM_QUIT, 0, 0);
        } while (WaitForSingleObject(g_thread, 100) == WAIT_TIMEOUT);
        CloseHandle(g_thread);
        g_thread = nullptr;
    }
    g_canvasActive = false;
    {
        std::lock_guard<std::mutex> lock(g_stripLock);
        g_stripCanvas.clear();
        g_stripEdges.clear();
    }
    g_stripMinSeg.clear();
    g_segLayout.clear();
    g_segCount = 1;
}

// As configurações mudaram (no Windhawk ou no painel): ligar/desligar a grade ou a área sem fim reinicia as
// duas (as janelas voltam à primeira tela e são organizadas de novo); o resto vale na hora.
static std::mutex g_applyLock;
static void ApplySettings();

// O painel pede para aplicar numa thread à parte: reiniciar a grade espera a thread de trabalho, e ela pode
// estar perguntando algo a uma janela do painel (que travaria se a thread do painel estivesse esperando).
static std::atomic<bool> g_applyPending{false}, g_applyRunning{false};
static HANDLE g_applyThr = nullptr;
static DWORD WINAPI ApplyThreadProc(LPVOID) {
    for (;;) {
        while (g_applyPending.exchange(false)) ApplySettings();
        g_applyRunning = false;
        if (!g_applyPending || g_applyRunning.exchange(true)) break;
    }
    return 0;
}
static void ApplyAsync() {
    g_applyPending = true;
    if (g_applyRunning.exchange(true)) return;  // a que está rodando pega este pedido também
    if (g_applyThr) {
        // the previous apply thread is past its work and only returning: let it end before forgetting its
        // handle, so ApplyWait at unload always waits for the one thread that can still be running
        WaitForSingleObject(g_applyThr, INFINITE);
        CloseHandle(g_applyThr);
    }
    g_applyThr = CreateThread(nullptr, 0, ApplyThreadProc, nullptr, 0, nullptr);
    if (!g_applyThr) g_applyRunning = false;
}
static void ApplyWait() {
    if (!g_applyThr) return;
    WaitForSingleObject(g_applyThr, INFINITE);
    CloseHandle(g_applyThr);
    g_applyThr = nullptr;
}
static void ApplySettings() {
    std::lock_guard<std::mutex> lock(g_applyLock);
    CfgReload();
    if (CfgBool(L"general.gridOn") != g_coreGrid || CfgBool(L"general.canvasOn") != g_coreCanvas ||
        CfgCutPct() != g_coreCut) {
        Wh_Log(L"Grid or endless desktop turned on/off, or segment width changed: restarting");
        CoreStop();
        CoreStart();
    } else {
        // settings are re-read on the worker thread (WM_APP_RELOAD), so no state is shared between threads
        if (g_thread) PostThreadMessageW(g_threadId, WM_APP_RELOAD, 0, 0);
        idesk::SettingsChanged();
    }
    panel::SettingsChanged();
}

// ---------------------------------------------------------------------------
// Painel de configurações (fora do Windhawk): no estilo dos Ajustes do Sistema do macOS, como o do Siri Plus.
// Abre pelo ícone na bandeja, por um atalho ou pela engrenagem da visão afastada. Cada mudança vale na hora.
// Roda numa thread própria, que também cuida do ícone na bandeja e do atalho do painel.
// ---------------------------------------------------------------------------

namespace panel {

enum : UINT { WM_P_OPEN = WM_APP + 1, WM_P_TRAY, WM_P_SETTINGS, WM_P_EXIT, WM_P_CAPTURED, WM_P_NOTIFY };
enum : UINT_PTR { TIMER_APPLY = 1, TIMER_STATUS = 2, TIMER_CARET = 3 };
enum : int { HKID_PANEL = 1 };
enum : UINT { TRAY_ID = 1, MENU_OPEN = 100, MENU_TOGGLE = 110, MENU_LOCK = 120, MENU_ARR_LOAD = 130, MENU_ARR_SAVE = 140 };

static HANDLE g_thr = nullptr;
static DWORD g_tid = 0;
static HWND g_msg = nullptr;  // janela escondida: bandeja e atalho
static HWND g_wnd = nullptr;  // o painel, quando aberto
static UINT g_taskbarCreated = 0;
static bool g_trayOn = false;
static HICON g_icon = nullptr, g_iconBig = nullptr;

static ID2D1Factory* g_d2d = nullptr;
static IDWriteFactory* g_dw = nullptr;
static ID2D1HwndRenderTarget* g_rt = nullptr;
static ID2D1SolidColorBrush* g_br = nullptr;
static std::wstring g_uiFont = L"Segoe UI Variable Text", g_iconFont = L"Segoe Fluent Icons";
static float g_scale = 1.0f;

// tamanhos (DIP); kW/kH acompanham o tamanho da janela (ela pode ser maximizada e redimensionada)
static const float kInitW = 900, kInitH = 640, kMinW = 720, kMinH = 480, kSide = 236, kPad = 28;
static const float kCapH = 32, kCapBtn = 46;  // botões do Windows no topo
static float kW = kInitW, kH = kInitH;

enum HitKind { HK_NONE, HK_CLOSE, HK_MIN, HK_MAX, HK_SECTION, HK_SEARCH, HK_ROW, HK_DROPITEM, HK_SLIDER, HK_CONFIRM, HK_HELPBACK, HK_HELPITEM };
struct Hit { D2D1_RECT_F r; HitKind k; int idx; int sub; };
static std::vector<Hit> g_hits;

static int g_sec = SEC_GENERAL;
static std::wstring g_search;
static float g_scroll = 0, g_scrollMax = 0;
static int g_hover = -1;            // índice em g_hits
static int g_drop = -1;             // configuração com a lista aberta
static D2D1_RECT_F g_dropAnchor{};
static int g_slider = -1;           // configuração cujo controle deslizante está sendo arrastado
static D2D1_RECT_F g_sliderTrack{};
static int g_edit = -1;             // configuração de texto sendo editada (-2 = a pesquisa)
static std::wstring g_editBuf;
static bool g_caretOn = true;
static int g_capture = -1;          // atalho sendo gravado
static std::wstring g_status;       // aviso curto (backup salvo...)
static bool g_exiting = false;      // o mod está sendo descarregado
static bool g_help = false;         // a página de ajuda (Backup e padrões > Ajuda) está aberta
static int g_jumpTo = -1;           // opção que a ajuda mandou mostrar (fica destacada um instante)
static bool g_confirm = false;      // pergunta "restaurar todos os padrões?" aberta (desenhada no próprio painel)

// Read once and again on WM_SETTINGCHANGE (it used to be read from the registry several times per paint).
static int g_darkCache = -1;
static bool Dark() {
    if (g_darkCache >= 0) return g_darkCache != 0;
    DWORD v = 0, sz = sizeof(v);
    const bool dark = RegGetValueW(HKEY_CURRENT_USER, L"Software\\Microsoft\\Windows\\CurrentVersion\\Themes\\Personalize",
                                   L"AppsUseLightTheme", RRF_RT_REG_DWORD, nullptr, &v, &sz) != ERROR_SUCCESS || v == 0;
    g_darkCache = dark ? 1 : 0;
    return dark;
}

static D2D1_COLOR_F Rgba(UINT32 rgb, float a) {
    return D2D1::ColorF(((rgb >> 16) & 0xFF) / 255.0f, ((rgb >> 8) & 0xFF) / 255.0f, (rgb & 0xFF) / 255.0f, a);
}

// Cores sólidas (sem vidro): o painel aparece igual em capturas de tela.
struct Theme {
    D2D1_COLOR_F base, side, card, text, sub, sep, ctl, ctlHover, sel, knob, capHover;
};
static Theme Th() {
    Theme t;
    if (Dark()) {
        t.base = Rgba(0x202020, 1); t.side = Rgba(0x1A1A1A, 1); t.card = Rgba(0x2B2B2B, 1);
        t.text = Rgba(0xFFFFFF, 0.92f); t.sub = Rgba(0xEBEBF5, 0.58f); t.sep = Rgba(0xFFFFFF, 0.08f);
        t.ctl = Rgba(0x3A3A3A, 1); t.ctlHover = Rgba(0x464646, 1); t.sel = Rgba(0x0A84FF, 1); t.knob = Rgba(0xFFFFFF, 1);
        t.capHover = Rgba(0xFFFFFF, 0.08f);
    } else {
        t.base = Rgba(0xF3F3F3, 1); t.side = Rgba(0xEAEAEA, 1); t.card = Rgba(0xFFFFFF, 1);
        t.text = Rgba(0x000000, 0.88f); t.sub = Rgba(0x3C3C43, 0.64f); t.sep = Rgba(0x000000, 0.09f);
        t.ctl = Rgba(0xE6E6E6, 1); t.ctlHover = Rgba(0xDADADA, 1); t.sel = Rgba(0x0A84FF, 1); t.knob = Rgba(0xFFFFFF, 1);
        t.capHover = Rgba(0x000000, 0.06f);
    }
    return t;
}
static const UINT32 kAccent = 0x0A84FF;

// ---------------------------------------------------------------- dependências

static bool DepOk(int dep, std::wstring* why) {
    auto no = [&](PCWSTR en, PCWSTR pt) {
        if (why) *why = Tr(en, pt);
        return false;
    };
    switch (dep) {
        case DEP_GRID:
            if (!CfgBool(L"general.gridOn")) return no(L"Turn on Automatic grid in General", L"Ligue a Grade automática em Geral");
            break;
        case DEP_CANVAS:
        case DEP_SEGMENTS:
        case DEP_SMOOTH:
            if (!CfgBool(L"general.canvasOn")) return no(L"Turn on Endless desktop in General", L"Ligue a Área de trabalho sem fim em Geral");
            if (dep == DEP_SEGMENTS && CfgStr(L"endless.stop") != L"segment")
                return no(L"Only when Scrolling stops: On a whole segment", L"Só quando A rolagem para: Num trecho inteiro");
            if (dep == DEP_SMOOTH && CfgStr(L"endless.stop") == L"segment")
                return no(L"Only with smooth scrolling (Scrolling stops: on a window's edge or wherever it stops)",
                          L"Só na rolagem contínua (A rolagem para: na borda de uma janela ou onde parar)");
            break;
        case DEP_BORDER:
        case DEP_BORDER_ANIM:
        case DEP_BORDER_GRAD:
            if (!CfgBool(L"general.bordersOn")) return no(L"Turn on Focus border in General", L"Ligue a Borda da janela em foco em Geral");
            if (dep == DEP_BORDER_ANIM && CfgStr(L"borders.style") == L"static")
                return no(L"Only for the Pulse, Rainbow and Gradient effects", L"Só para os efeitos Pulsar, Arco-íris e Degradê");
            if (dep == DEP_BORDER_GRAD && CfgStr(L"borders.style") != L"gradient")
                return no(L"Only for the Gradient effect", L"Só para o efeito Degradê");
            break;
        case DEP_MOUSE:
        case DEP_RADIAL_MENU:
        case DEP_RADIAL:
        case DEP_RADIAL_CUSTOM:
            if (!CfgBool(L"general.mouseOn"))
                return no(L"Turn on Mouse moves and resizes in General", L"Ligue Mover e redimensionar com o mouse em Geral");
            if (dep != DEP_MOUSE && !CfgBool(L"general.gridOn"))
                return no(L"The radial menu swaps windows in the grid: turn on Automatic grid",
                          L"O menu radial troca janelas de lugar na grade: ligue a Grade automática");
            if (dep != DEP_MOUSE && dep != DEP_RADIAL_MENU && CfgStr(L"mouse.radial") == L"off")
                return no(L"Choose how the radial menu opens first", L"Escolha antes como o menu radial abre");
            if (dep == DEP_RADIAL_CUSTOM && CfgStr(L"mouse.radialColors") != L"custom")
                return no(L"Choose Ring colors: Custom", L"Escolha Cores do anel: Personalizadas");
            break;
    }
    return true;
}

// ---------------------------------------------------------------- texto

static IDWriteTextFormat* Fmt(float size, DWRITE_FONT_WEIGHT w = DWRITE_FONT_WEIGHT_NORMAL, bool icon = false) {
    IDWriteTextFormat* f = nullptr;
    g_dw->CreateTextFormat(icon ? g_iconFont.c_str() : g_uiFont.c_str(), nullptr, w, DWRITE_FONT_STYLE_NORMAL, DWRITE_FONT_STRETCH_NORMAL,
                           size, L"", &f);
    if (f) {
        f->SetParagraphAlignment(DWRITE_PARAGRAPH_ALIGNMENT_CENTER);
        f->SetWordWrapping(DWRITE_WORD_WRAPPING_NO_WRAP);
    }
    return f;
}

static void Text(const std::wstring& s, D2D1_RECT_F r, float size, D2D1_COLOR_F c, DWRITE_FONT_WEIGHT w = DWRITE_FONT_WEIGHT_NORMAL,
                 DWRITE_TEXT_ALIGNMENT al = DWRITE_TEXT_ALIGNMENT_LEADING, bool icon = false, bool wrap = false) {
    IDWriteTextFormat* f = Fmt(size, w, icon);
    if (!f) return;
    f->SetTextAlignment(al);
    if (wrap) {
        f->SetWordWrapping(DWRITE_WORD_WRAPPING_WRAP);
        f->SetParagraphAlignment(DWRITE_PARAGRAPH_ALIGNMENT_NEAR);
    } else {
        DWRITE_TRIMMING tr{DWRITE_TRIMMING_GRANULARITY_CHARACTER, 0, 0};
        IDWriteInlineObject* ell = nullptr;
        g_dw->CreateEllipsisTrimmingSign(f, &ell);
        f->SetTrimming(&tr, ell);
        if (ell) ell->Release();
    }
    g_br->SetColor(c);
    g_rt->DrawText(s.c_str(), (UINT32)s.size(), f, r, g_br, D2D1_DRAW_TEXT_OPTIONS_CLIP);
    f->Release();
}

static float TextWidth(const std::wstring& s, float size, DWRITE_FONT_WEIGHT w = DWRITE_FONT_WEIGHT_NORMAL) {
    IDWriteTextFormat* f = Fmt(size, w);
    if (!f) return 0;
    IDWriteTextLayout* l = nullptr;
    float out = 0;
    if (SUCCEEDED(g_dw->CreateTextLayout(s.c_str(), (UINT32)s.size(), f, 4000, 100, &l)) && l) {
        DWRITE_TEXT_METRICS m{};
        l->GetMetrics(&m);
        out = m.widthIncludingTrailingWhitespace;
        l->Release();
    }
    f->Release();
    return out;
}

static float TextHeight(const std::wstring& s, float size, float width) {
    IDWriteTextFormat* f = Fmt(size);
    if (!f) return 0;
    f->SetWordWrapping(DWRITE_WORD_WRAPPING_WRAP);
    IDWriteTextLayout* l = nullptr;
    float out = 0;
    if (SUCCEEDED(g_dw->CreateTextLayout(s.c_str(), (UINT32)s.size(), f, width, 4000, &l)) && l) {
        DWRITE_TEXT_METRICS m{};
        l->GetMetrics(&m);
        out = m.height;
        l->Release();
    }
    f->Release();
    return out;
}

static void Fill(D2D1_RECT_F r, float rad, D2D1_COLOR_F c) {
    g_br->SetColor(c);
    g_rt->FillRoundedRectangle(D2D1::RoundedRect(r, rad, rad), g_br);
}
static void Stroke(D2D1_RECT_F r, float rad, D2D1_COLOR_F c, float w) {
    g_br->SetColor(c);
    g_rt->DrawRoundedRectangle(D2D1::RoundedRect(r, rad, rad), g_br, w);
}
static void Circle(float x, float y, float rad, D2D1_COLOR_F c) {
    g_br->SetColor(c);
    g_rt->FillEllipse(D2D1::Ellipse(D2D1::Point2F(x, y), rad, rad), g_br);
}

static void AddHit(D2D1_RECT_F r, HitKind k, int idx, int sub = 0) { g_hits.push_back({r, k, idx, sub}); }

static bool Hovered(HitKind k, int idx) {
    return g_hover >= 0 && g_hover < (int)g_hits.size() && g_hits[g_hover].k == k && g_hits[g_hover].idx == idx;
}

// ---------------------------------------------------------------- valores mostrados

static std::wstring ChoiceLabel(const CfgDef& d, const std::wstring& v) {
    for (int i = 0; i < d.no; i++)
        if (v == d.o[i].v) return Tr(d.o[i].en, d.o[i].pt);
    return d.no ? Tr(d.o[0].en, d.o[0].pt) : v;
}

// The choice shown on the button: without the explanation in parentheses (the list shows it whole), so long
// choices like "As the layout says (two columns: half, three: a third)" aren't cut with "…".
static std::wstring ChipLabel(const CfgDef& d, const std::wstring& v) {
    std::wstring lab = ChoiceLabel(d, v);
    const size_t p = lab.find(L" (");
    if (p != std::wstring::npos && p > 0) lab.resize(p);
    return lab;
}

static std::wstring HotkeyLabel(const CfgDef& d, const std::wstring& v) {
    if (v.empty()) return Tr(L"Off", L"Desligado");
    if (d.k == CK_ARROWS && !wcscmp(d.key, L"hotkeys.arrangements")) return v + L"+1/2/3";
    if (d.k == CK_ARROWS) return v + Tr(L"+Arrows", L"+Setas");
    return v;
}

static UINT32 HexColor(const std::wstring& v, bool* ok) {
    std::wstring t;
    for (wchar_t c : v)
        if (iswxdigit(c)) t += c;
    *ok = t.size() >= 6;
    return *ok ? (UINT32)wcstoul(t.substr(0, 6).c_str(), nullptr, 16) : 0;
}

static std::wstring Fold(std::wstring s) {  // minúsculas e sem acentos, para a pesquisa
    static const wchar_t* from = L"áàâãäéèêëíìîïóòôõöúùûüçñ";
    static const wchar_t* to = L"aaaaaeeeeiiiiooooouuuucn";
    for (auto& c : s) {
        c = (wchar_t)towlower(c);
        if (const wchar_t* p = wcschr(from, c)) c = to[p - from];
    }
    return s;
}

static bool Matches(const CfgDef& d, const std::wstring& q) {
    if (d.k == CK_INFO) return false;
    std::wstring hay = Fold(std::wstring(d.en) + L" " + (d.pt ? d.pt : L"") + L" " + (d.dEn ? d.dEn : L"") + L" " + (d.dPt ? d.dPt : L"") +
                            L" " + kSections[d.sec].en + L" " + kSections[d.sec].pt);
    return hay.find(Fold(q)) != std::wstring::npos;
}

// ---------------------------------------------------------------- desenho

static void DrawSectionIcon(int sec, float x, float y, float size) {
    Fill(D2D1::RectF(x, y, x + size, y + size), size * 0.26f, Rgba(kSections[sec].color, 1));
    wchar_t g[2] = {kSections[sec].glyph, 0};
    Text(g, D2D1::RectF(x, y, x + size, y + size), size * 0.56f, Rgba(0xFFFFFF, 1), DWRITE_FONT_WEIGHT_NORMAL, DWRITE_TEXT_ALIGNMENT_CENTER,
         true);
}

static void DrawSidebar(const Theme& t) {
    g_br->SetColor(t.side);
    g_rt->FillRectangle(D2D1::RectF(0, 0, kSide, kH), g_br);
    // título da janela, como nos apps do Windows
    if (g_icon) {
        // o mesmo desenho do ícone da bandeja, em miniatura
        Fill(D2D1::RectF(14, 9, 30, 25), 4, Rgba(0x3F7BFF, 1));
        g_br->SetColor(Rgba(0xFFFFFF, 0.55f));
        g_rt->FillRectangle(D2D1::RectF(16, 14, 18.5f, 20), g_br);
        g_rt->FillRectangle(D2D1::RectF(25.5f, 14, 28, 20), g_br);
        g_br->SetColor(Rgba(0xFFFFFF, 1));
        g_rt->FillRectangle(D2D1::RectF(19.5f, 12.5f, 24.5f, 21.5f), g_br);
    }
    Text(L"Endless Desktop", D2D1::RectF(38, 0, kSide - 8, kCapH + 2), 12, t.sub);

    // pesquisa
    D2D1_RECT_F sr = D2D1::RectF(14, 46, kSide - 14, 76);
    Fill(sr, 8, t.ctl);
    if (g_edit == -2) Stroke(sr, 8, Rgba(kAccent, 0.9f), 2);
    Text(L"\xE721", D2D1::RectF(sr.left + 8, sr.top, sr.left + 26, sr.bottom), 12, t.sub, DWRITE_FONT_WEIGHT_NORMAL, DWRITE_TEXT_ALIGNMENT_CENTER,
         true);
    std::wstring shown = g_edit == -2 ? g_editBuf : g_search;
    if (shown.empty() && g_edit != -2)
        Text(Tr(L"Search", L"Pesquisar"), D2D1::RectF(sr.left + 30, sr.top, sr.right - 8, sr.bottom), 13, t.sub);
    else {
        Text(shown, D2D1::RectF(sr.left + 30, sr.top, sr.right - 8, sr.bottom), 13, t.text);
        if (g_edit == -2 && g_caretOn) {
            float cx = sr.left + 30 + TextWidth(shown, 13) + 1;
            g_br->SetColor(Rgba(kAccent, 1));
            g_rt->DrawLine(D2D1::Point2F(cx, sr.top + 8), D2D1::Point2F(cx, sr.bottom - 8), g_br, 1.5f);
        }
    }
    AddHit(sr, HK_SEARCH, 0);

    // seções
    float y = 92;
    for (int i = 0; i < SEC_COUNT; i++) {
        D2D1_RECT_F r = D2D1::RectF(10, y, kSide - 10, y + 34);
        const bool sel = g_search.empty() && i == g_sec;
        if (sel) Fill(r, 8, t.sel);
        else if (Hovered(HK_SECTION, i)) Fill(r, 8, t.ctl);
        DrawSectionIcon(i, r.left + 8, r.top + 6, 22);
        Text(Tr(kSections[i].en, kSections[i].pt), D2D1::RectF(r.left + 40, r.top, r.right - 6, r.bottom), 13.5f,
             sel ? Rgba(0xFFFFFF, 1) : t.text, DWRITE_FONT_WEIGHT_NORMAL);
        AddHit(r, HK_SECTION, i);
        y += 36;
        if (i == SEC_GENERAL || i == SEC_ANIM) y += 10;  // grupos como no macOS
    }
}

// Minimizar, maximizar/restaurar e fechar, como os do Windows 11: o fundo aparece e some com um esmaecer
// curto, fica mais escuro enquanto o botão está apertado e a ação só acontece ao soltar em cima do botão.
// O fechar fica vermelho. O maximizar é o botão de verdade para o Windows (HTMAXBUTTON), então o menu de
// layouts de ajuste aparece ao parar o mouse em cima dele.
static void Redraw();
static int g_capHot = -1;      // 0 minimizar, 1 maximizar, 2 fechar
static int g_capDown = -1;     // botão apertado
static float g_capA[3] = {};   // quanto do fundo de cada botão aparece (0..1)
enum : UINT_PTR { TIMER_CAPFADE = 4, TIMER_JUMP = 5 };

static int CapAt(float x, float y) {
    if (y < 0 || y >= kCapH || x < kW - 3 * kCapBtn || x >= kW) return -1;
    return std::min(2, (int)((x - (kW - 3 * kCapBtn)) / kCapBtn));
}

static void CapSetHot(int i) {
    if (i == g_capHot) return;
    g_capHot = i;
    if (g_wnd) SetTimer(g_wnd, TIMER_CAPFADE, 15, nullptr);
}

static void CapFadeStep() {
    bool busy = false;
    for (int i = 0; i < 3; i++) {
        const float target = (i == g_capHot || i == g_capDown) ? 1.0f : 0.0f;
        if (g_capA[i] < target) g_capA[i] = std::min(target, g_capA[i] + 0.34f);       // aparece em ~45 ms
        else if (g_capA[i] > target) g_capA[i] = std::max(target, g_capA[i] - 0.14f);  // some em ~110 ms
        busy = busy || g_capA[i] != target;
    }
    if (!busy && g_wnd) KillTimer(g_wnd, TIMER_CAPFADE);
    Redraw();
}

static D2D1_COLOR_F Mix(D2D1_COLOR_F a, D2D1_COLOR_F b, float t) {
    return D2D1::ColorF(a.r + (b.r - a.r) * t, a.g + (b.g - a.g) * t, a.b + (b.b - a.b) * t, a.a + (b.a - a.a) * t);
}

static void DrawCaption(const Theme& t) {
    const bool zoomed = g_wnd && IsZoomed(g_wnd);
    const bool active = g_wnd && GetForegroundWindow() == g_wnd;
    const wchar_t glyphs[3] = {0xE921, (wchar_t)(zoomed ? 0xE923 : 0xE922), 0xE8BB};
    const bool dark = Dark();
    for (int i = 0; i < 3; i++) {
        const float x = kW - (3 - i) * kCapBtn;
        D2D1_RECT_F r = D2D1::RectF(x, 0, x + kCapBtn, kCapH);
        const bool pressed = g_capDown == i && g_capHot == i;
        const float a = g_capA[i];
        D2D1_COLOR_F fg = t.text;
        if (!active) fg.a *= 0.45f;  // janela inativa: símbolos apagados, como no Windows
        if (a > 0) {
            D2D1_COLOR_F bg;
            if (i == 2) {
                bg = pressed ? Rgba(0xC50F1F, 1) : Rgba(0xE81123, 1);
                bg.a *= a;
                fg = Mix(fg, Rgba(0xFFFFFF, 1), a);
            } else {
                bg = dark ? Rgba(0xFFFFFF, pressed ? 0.04f : 0.07f) : Rgba(0x000000, pressed ? 0.03f : 0.05f);
                bg.a *= a;
                if (pressed) fg.a *= 0.75f;
            }
            g_br->SetColor(bg);
            g_rt->FillRectangle(r, g_br);
        }
        wchar_t gl[2] = {glyphs[i], 0};
        Text(gl, r, 10, fg, DWRITE_FONT_WEIGHT_NORMAL, DWRITE_TEXT_ALIGNMENT_CENTER, true);
    }
}

static void CapAction(int i) {
    if (!g_wnd) return;
    if (i == 0) ShowWindow(g_wnd, SW_MINIMIZE);
    else if (i == 1) ShowWindow(g_wnd, IsZoomed(g_wnd) ? SW_RESTORE : SW_MAXIMIZE);
    else if (i == 2) PostMessageW(g_wnd, WM_CLOSE, 0, 0);
}

// The text under an option's name: its description, or why it's off; in a search, its section first.
static std::wstring RowDesc(const CfgDef& d, bool on, const std::wstring& why, bool showSection) {
    std::wstring desc = on ? (Tr(d.dEn, d.dPt) ? Tr(d.dEn, d.dPt) : L"") : why;
    if (showSection) desc = std::wstring(Tr(kSections[d.sec].en, kSections[d.sec].pt)) + (desc.empty() ? L"" : L"  ·  " + desc);
    return desc;
}

// How wide the control at the right of a row is (the same sizes DrawControl uses), so the texts know their room.
static float CtlWidth(const CfgDef& d) {
    const std::wstring v = CfgStr(d.key);
    switch (d.k) {
        case CK_BOOL: return 42;
        case CK_CHOICE: return std::min(300.0f, TextWidth(ChipLabel(d, v), 13) + 40);
        case CK_COLOR: {
            bool ok;
            HexColor(v, &ok);
            std::wstring lab = ok ? L"#" + v.substr(0, 6) : Tr(L"None", L"Nenhuma");
            for (auto& ch : lab) ch = (wchar_t)towupper(ch);
            return TextWidth(lab, 12.5f) + 46;
        }
        case CK_HOTKEY:
        case CK_ARROWS:  // the wider of the two labels, so the row doesn't change height while a shortcut is recorded
            return std::max({120.0f, TextWidth(HotkeyLabel(d, v), 12.5f) + 24,
                             TextWidth(Tr(L"Press the keys…", L"Aperte as teclas…"), 12.5f) + 24});
        case CK_TEXT: return 280;
        case CK_BUTTON: return TextWidth(Tr(d.en, d.pt), 13) + 28;
        default: return 0;
    }
}

// Room for the name and the description: from the row's left padding to the control (as in DrawRow).
static float TextRoom(const CfgDef& d, float rowW) {
    if (d.k == CK_INT) return rowW - 260 - 14;
    const float cw = CtlWidth(d);
    return rowW - 14 - (cw > 0 ? 14 + cw : 240) - 16;
}

// Height of wrapped text, remembered: rows are measured on every frame while the panel scrolls.
static float CachedHeight(const std::wstring& s, float size, float width) {
    static std::map<std::wstring, float> cache;
    if (s.empty() || width <= 0) return 0;
    const std::wstring key = std::to_wstring((int)(size * 10)) + L"|" + std::to_wstring((int)width) + L"|" + s;
    auto f = cache.find(key);
    if (f != cache.end()) return f->second;
    if (cache.size() > 4000) cache.clear();
    const float h = TextHeight(s, size, width);
    cache[key] = h;
    return h;
}

// A row grows to fit its name and its whole description, wrapped into lines, instead of cutting them with "…".
static float RowHeight(int idx, float width, bool showSection) {
    const CfgDef& d = kCfg[idx];
    if (d.k == CK_INFO) return TextHeight(Tr(d.en, d.pt), 12.5f, width - 28) + 24;
    std::wstring why;
    const bool on = DepOk(d.dep, &why);
    const std::wstring desc = RowDesc(d, on, why, showSection);
    const float room = TextRoom(d, width);
    if (d.k == CK_BUTTON) return std::max(46.0f, CachedHeight(desc, 12.5f, room) + 24);
    const float nameH = CachedHeight(Tr(d.en, d.pt), 13.5f, room);
    if (desc.empty()) return std::max(46.0f, nameH + 24);
    return std::max(58.0f, nameH + 2 + CachedHeight(desc, 11.5f, room) + 22);
}

// controle de um tipo, alinhado à direita em r; devolve a área clicável
static D2D1_RECT_F DrawControl(int idx, const CfgDef& d, D2D1_RECT_F row, const Theme& t, bool on) {
    const float right = row.right - 14, cy = (row.top + row.bottom) / 2;
    const std::wstring v = CfgStr(d.key);
    const float a = on ? 1.0f : 0.45f;
    auto dim = [&](D2D1_COLOR_F c) {
        c.a *= a;
        return c;
    };
    switch (d.k) {
        case CK_BOOL: {
            const bool val = v == L"1";
            D2D1_RECT_F r = D2D1::RectF(right - 42, cy - 12.5f, right, cy + 12.5f);
            Fill(r, 12.5f, dim(val ? Rgba(kAccent, 1) : t.ctlHover));
            float kx = val ? r.right - 12.5f : r.left + 12.5f;
            Circle(kx, cy, 10.5f, dim(t.knob));
            return r;
        }
        case CK_INT: {
            const float tw = 160;
            D2D1_RECT_F track = D2D1::RectF(right - tw - 56, cy - 2, right - 56, cy + 2);
            int val = _wtoi(v.c_str());
            val = std::max(d.mn, std::min(d.mx, val));
            float f = d.mx > d.mn ? (float)(val - d.mn) / (d.mx - d.mn) : 0;
            Fill(track, 2, dim(t.ctlHover));
            Fill(D2D1::RectF(track.left, track.top, track.left + (track.right - track.left) * f, track.bottom), 2, dim(Rgba(kAccent, 1)));
            float kx = track.left + (track.right - track.left) * f;
            Circle(kx, cy, 9, dim(Rgba(0x000000, 0.18f)));
            Circle(kx, cy, 8.5f, dim(t.knob));
            Text(std::to_wstring(val) + L" " + (d.unit ? d.unit : L""), D2D1::RectF(right - 50, row.top, right, row.bottom), 12.5f, dim(t.sub),
                 DWRITE_FONT_WEIGHT_NORMAL, DWRITE_TEXT_ALIGNMENT_TRAILING);
            D2D1_RECT_F hit = D2D1::RectF(track.left - 10, cy - 14, track.right + 10, cy + 14);
            if (on) AddHit(hit, HK_SLIDER, idx);
            if (g_slider == idx) g_sliderTrack = track;
            return D2D1::RectF(0, 0, 0, 0);
        }
        case CK_CHOICE: {
            std::wstring lab = ChipLabel(d, v);
            float w = std::min(300.0f, TextWidth(lab, 13) + 40);
            D2D1_RECT_F r = D2D1::RectF(right - w, cy - 14, right, cy + 14);
            Fill(r, 7, dim(Hovered(HK_ROW, idx) && on ? t.ctlHover : t.ctl));
            Text(lab, D2D1::RectF(r.left + 10, r.top, r.right - 26, r.bottom), 13, dim(t.text));
            Text(L"\xE70D", D2D1::RectF(r.right - 24, r.top, r.right - 6, r.bottom), 10, dim(t.sub), DWRITE_FONT_WEIGHT_NORMAL,
                 DWRITE_TEXT_ALIGNMENT_CENTER, true);
            if (g_drop == idx) g_dropAnchor = r;
            return r;
        }
        case CK_COLOR: {
            bool ok;
            UINT32 c = HexColor(v, &ok);
            std::wstring lab = ok ? L"#" + v.substr(0, 6) : Tr(L"None", L"Nenhuma");
            for (auto& ch : lab) ch = (wchar_t)towupper(ch);
            float w = TextWidth(lab, 12.5f) + 46;
            D2D1_RECT_F r = D2D1::RectF(right - w, cy - 14, right, cy + 14);
            Fill(r, 7, dim(Hovered(HK_ROW, idx) && on ? t.ctlHover : t.ctl));
            Circle(r.left + 16, cy, 8, dim(ok ? Rgba(c, 1) : t.ctlHover));
            Text(lab, D2D1::RectF(r.left + 30, r.top, r.right - 8, r.bottom), 12.5f, dim(t.text));
            return r;
        }
        case CK_HOTKEY:
        case CK_ARROWS: {
            const bool cap = g_capture == idx;
            std::wstring lab = cap ? Tr(L"Press the keys…", L"Aperte as teclas…") : HotkeyLabel(d, v);
            float w = std::max(120.0f, TextWidth(lab, 12.5f) + 24);
            D2D1_RECT_F r = D2D1::RectF(right - w, cy - 14, right, cy + 14);
            Fill(r, 7, dim(Hovered(HK_ROW, idx) && on ? t.ctlHover : t.ctl));
            if (cap) Stroke(r, 7, Rgba(kAccent, 1), 2);
            Text(lab, r, 12.5f, cap ? Rgba(kAccent, 1) : dim(v.empty() ? t.sub : t.text), DWRITE_FONT_WEIGHT_SEMI_BOLD,
                 DWRITE_TEXT_ALIGNMENT_CENTER);
            return r;
        }
        case CK_TEXT: {
            const bool ed = g_edit == idx;
            const std::wstring shown = ed ? g_editBuf : v;
            D2D1_RECT_F r = D2D1::RectF(right - 280, cy - 14, right, cy + 14);
            Fill(r, 7, dim(ed ? t.ctlHover : t.ctl));
            if (ed) Stroke(r, 7, Rgba(kAccent, 1), 2);
            if (shown.empty() && !ed)
                Text(Tr(L"None", L"Nenhum"), D2D1::RectF(r.left + 10, r.top, r.right - 10, r.bottom), 12.5f, dim(t.sub));
            else
                Text(shown, D2D1::RectF(r.left + 10, r.top, r.right - 10, r.bottom), 12.5f, dim(t.text));
            if (ed && g_caretOn) {
                float cx = std::min(r.right - 10, r.left + 10 + TextWidth(shown, 12.5f) + 1);
                g_br->SetColor(Rgba(kAccent, 1));
                g_rt->DrawLine(D2D1::Point2F(cx, r.top + 7), D2D1::Point2F(cx, r.bottom - 7), g_br, 1.5f);
            }
            return r;
        }
        case CK_BUTTON: {
            std::wstring lab = Tr(d.en, d.pt);
            const bool danger = !wcscmp(d.key, L"backup.reset");
            float w = TextWidth(lab, 13) + 28;
            D2D1_RECT_F r = D2D1::RectF(right - w, cy - 14, right, cy + 14);
            Fill(r, 7, Hovered(HK_ROW, idx) ? (danger ? Rgba(0xFF453A, 0.9f) : Rgba(kAccent, 1)) : (danger ? Rgba(0xFF453A, 0.75f) : Rgba(kAccent, 0.85f)));
            Text(lab, r, 13, Rgba(0xFFFFFF, 1), DWRITE_FONT_WEIGHT_SEMI_BOLD, DWRITE_TEXT_ALIGNMENT_CENTER);
            return r;
        }
        default:
            return D2D1::RectF(0, 0, 0, 0);
    }
}

static void DrawRow(int idx, D2D1_RECT_F row, const Theme& t, bool showSection) {
    const CfgDef& d = kCfg[idx];
    if (d.k == CK_INFO) {
        Text(Tr(d.en, d.pt), D2D1::RectF(row.left + 14, row.top + 12, row.right - 14, row.bottom - 8), 12.5f, t.sub, DWRITE_FONT_WEIGHT_NORMAL,
             DWRITE_TEXT_ALIGNMENT_LEADING, false, true);
        return;
    }
    std::wstring why;
    const bool on = DepOk(d.dep, &why);
    const float a = on ? 1.0f : 0.45f;
    D2D1_COLOR_F tc = t.text, sc = t.sub;
    tc.a *= a;
    sc.a *= on ? 1.0f : 0.8f;
    const std::wstring desc = RowDesc(d, on, why, showSection);
    D2D1_RECT_F ctl = DrawControl(idx, d, row, t, on);
    // the same room RowHeight measured with, so the wrapped lines fit the row exactly
    const float labelRight = row.left + 14 + TextRoom(d, row.right - row.left);
    const std::wstring name = Tr(d.en, d.pt);
    const float rowMid = (row.top + row.bottom) / 2;
    if (d.k == CK_BUTTON) {
        const float h = CachedHeight(desc, 12.5f, labelRight - row.left - 14);
        Text(desc, D2D1::RectF(row.left + 14, rowMid - h / 2, labelRight, rowMid + h / 2 + 2), 12.5f, sc,
             DWRITE_FONT_WEIGHT_NORMAL, DWRITE_TEXT_ALIGNMENT_LEADING, false, true);
    } else if (desc.empty()) {
        const float h = CachedHeight(name, 13.5f, labelRight - row.left - 14);
        Text(name, D2D1::RectF(row.left + 14, rowMid - h / 2, labelRight, rowMid + h / 2 + 2), 13.5f, tc,
             DWRITE_FONT_WEIGHT_NORMAL, DWRITE_TEXT_ALIGNMENT_LEADING, false, true);
    } else {
        // name and description as one block, centered in the row; both wrap instead of being cut with "…"
        const float w = labelRight - row.left - 14;
        const float nh = CachedHeight(name, 13.5f, w), dh = CachedHeight(desc, 11.5f, w);
        const float top = rowMid - (nh + 2 + dh) / 2;
        Text(name, D2D1::RectF(row.left + 14, top, labelRight, top + nh + 2), 13.5f, tc, DWRITE_FONT_WEIGHT_NORMAL,
             DWRITE_TEXT_ALIGNMENT_LEADING, false, true);
        Text(desc, D2D1::RectF(row.left + 14, top + nh + 2, labelRight, top + nh + 2 + dh + 2), 11.5f, sc,
             DWRITE_FONT_WEIGHT_NORMAL, DWRITE_TEXT_ALIGNMENT_LEADING, false, true);
    }
    if (on && d.k != CK_INT) AddHit(ctl.right > ctl.left ? ctl : row, HK_ROW, idx);
    if (on && (d.k == CK_BOOL || d.k == CK_CHOICE)) AddHit(row, HK_ROW, idx);  // a linha inteira também liga/abre
}

static std::wstring DefaultLabel(const CfgDef& d) {
    const std::wstring v = d.def ? d.def : L"";
    switch (d.k) {
        case CK_BOOL: return v == L"1" ? Tr(L"On", L"Ligado") : Tr(L"Off", L"Desligado");
        case CK_CHOICE: return ChoiceLabel(d, v);
        case CK_INT: return v + (d.unit ? std::wstring(L" ") + d.unit : L"");
        case CK_HOTKEY:
        case CK_ARROWS: return HotkeyLabel(d, v);
        case CK_TEXT: return v.empty() ? Tr(L"None", L"Nenhum") : v;
        case CK_COLOR: return L"#" + v;
        default: return L"";
    }
}

// Página de ajuda: cada opção do painel com uma explicação simples, por seção. Clicar num item leva até ele.
static void DrawHelp(const Theme& t) {
    const float x0 = kSide + kPad, x1 = kW - kPad, top = kCapH + 4, inW = x1 - x0 - 28;
    // alturas dos textos (só recalculadas quando a largura ou o idioma mudam)
    static std::vector<float> s_h;
    static float s_w = -1, s_intro = 0;
    static int s_lang = -1;
    if (s_w != inW || s_lang != CfgLang()) {
        s_w = inW;
        s_lang = CfgLang();
        s_h.assign(kCfgCount, 0);
        for (int i = 0; i < kCfgCount; i++) {
            PCWSTR tx = HelpText(kCfg[i].key);
            if (tx) s_h[i] = TextHeight(tx, 12.5f, inW);
        }
        s_intro = TextHeight(HelpText(L"_panel"), 12.5f, inW);
    }
    g_rt->PushAxisAlignedClip(D2D1::RectF(kSide, top, kW, kH), D2D1_ANTIALIAS_MODE_ALIASED);
    float y = top + 14 - g_scroll;
    // voltar
    {
        const std::wstring lab = Tr(L"Back to the settings", L"Voltar às configurações");
        const float bw = TextWidth(lab, 12.5f, DWRITE_FONT_WEIGHT_SEMI_BOLD) + 40;
        D2D1_RECT_F b = D2D1::RectF(x1 - bw, y + 2, x1, y + 30);
        Fill(b, 7, Hovered(HK_HELPBACK, 0) ? t.ctlHover : t.ctl);
        Text(L"\xE72B", D2D1::RectF(b.left + 8, b.top, b.left + 26, b.bottom), 11, t.text, DWRITE_FONT_WEIGHT_NORMAL, DWRITE_TEXT_ALIGNMENT_CENTER, true);
        Text(lab, D2D1::RectF(b.left + 28, b.top, b.right - 8, b.bottom), 12.5f, t.text, DWRITE_FONT_WEIGHT_SEMI_BOLD);
        if (b.bottom > top) AddHit(b, HK_HELPBACK, 0);
        Fill(D2D1::RectF(x0, y, x0 + 34, y + 34), 8, Rgba(0x5E5CE6, 1));
        Text(L"\xE897", D2D1::RectF(x0, y, x0 + 34, y + 34), 17, Rgba(0xFFFFFF, 1), DWRITE_FONT_WEIGHT_NORMAL, DWRITE_TEXT_ALIGNMENT_CENTER, true);
        Text(Tr(L"Help", L"Ajuda"), D2D1::RectF(x0 + 46, y - 2, b.left - 10, y + 22), 21, t.text, DWRITE_FONT_WEIGHT_BOLD);
        Text(Tr(L"Every setting of the mod, explained. Click one to go to it.", L"Cada opção do mod, explicada. Clique numa para ir até ela."),
             D2D1::RectF(x0 + 46, y + 20, b.left - 10, y + 38), 12.5f, t.sub);
        y += 58;
    }
    // como usar o painel
    {
        const float h = 14 + 20 + 6 + s_intro + 14;
        D2D1_RECT_F card = D2D1::RectF(x0, y, x1, y + h);
        if (card.bottom > top && card.top < kH) {
            Fill(card, 11, t.card);
            Stroke(card, 11, t.sep, 1);
            Text(Tr(L"How to use this panel", L"Como usar este painel"), D2D1::RectF(x0 + 14, y + 14, x1 - 14, y + 34), 13.5f, t.text,
                 DWRITE_FONT_WEIGHT_SEMI_BOLD);
            Text(HelpText(L"_panel"), D2D1::RectF(x0 + 14, y + 40, x1 - 14, y + 40 + s_intro + 2), 12.5f, t.sub, DWRITE_FONT_WEIGHT_NORMAL,
                 DWRITE_TEXT_ALIGNMENT_LEADING, false, true);
        }
        y += h + 22;
    }
    for (int sec = 0; sec < SEC_COUNT; sec++) {
        // título da seção
        if (y + 30 > top && y < kH) {
            DrawSectionIcon(sec, x0, y, 24);
            Text(Tr(kSections[sec].en, kSections[sec].pt), D2D1::RectF(x0 + 34, y, x1, y + 24), 15, t.text, DWRITE_FONT_WEIGHT_SEMI_BOLD);
        }
        y += 34;
        for (int i = 0; i < kCfgCount; i++) {
            const CfgDef& d = kCfg[i];
            if (d.sec != sec || d.k == CK_INFO || !HelpText(d.key) || !wcscmp(d.key, L"backup.help")) continue;
            const float h = 12 + 20 + 4 + s_h[i] + 12;
            D2D1_RECT_F card = D2D1::RectF(x0, y, x1, y + h);
            if (card.bottom > top && card.top < kH) {
                const bool hov = Hovered(HK_HELPITEM, i);
                Fill(card, 11, hov ? t.ctl : t.card);
                Stroke(card, 11, t.sep, 1);
                const std::wstring def = DefaultLabel(d);
                float nameRight = x1 - 14;
                if (!def.empty()) {
                    const std::wstring dl = std::wstring(Tr(L"Default:", L"Padrão:")) + L" " + def;
                    const float dw = std::min(TextWidth(dl, 11.5f) + 2, (x1 - x0) * 0.45f);
                    Text(dl, D2D1::RectF(x1 - 14 - dw, y + 12, x1 - 14, y + 32), 11.5f, t.sub, DWRITE_FONT_WEIGHT_NORMAL,
                         DWRITE_TEXT_ALIGNMENT_TRAILING);
                    nameRight = x1 - 14 - dw - 12;
                }
                Text(Tr(d.en, d.pt), D2D1::RectF(x0 + 14, y + 12, nameRight, y + 32), 13.5f, t.text, DWRITE_FONT_WEIGHT_SEMI_BOLD);
                Text(HelpText(d.key), D2D1::RectF(x0 + 14, y + 36, x1 - 14, y + 36 + s_h[i] + 2), 12.5f, t.sub, DWRITE_FONT_WEIGHT_NORMAL,
                     DWRITE_TEXT_ALIGNMENT_LEADING, false, true);
                AddHit(D2D1::RectF(card.left, std::max(card.top, top), card.right, card.bottom), HK_HELPITEM, i);
            }
            y += h + 8;
        }
        y += 18;
    }
    g_scrollMax = std::max(0.0f, y + g_scroll - kH + 12);
    g_rt->PopAxisAlignedClip();
}

static void DrawContent(const Theme& t) {
    const float x0 = kSide + kPad, x1 = kW - kPad;
    std::vector<int> rows;
    std::wstring title, desc;
    int iconSec = -1;
    const bool searching = !g_search.empty();
    if (g_help && !searching) {
        DrawHelp(t);
        return;
    }
    if (searching) {
        for (int i = 0; i < kCfgCount; i++)
            if (Matches(kCfg[i], g_search)) rows.push_back(i);
        title = std::wstring(Tr(L"Results for “", L"Resultados para “")) + g_search + L"”";
        desc = rows.empty() ? Tr(L"Nothing found.", L"Nada encontrado.") : L"";
    } else {
        for (int i = 0; i < kCfgCount; i++)
            if (kCfg[i].sec == g_sec) rows.push_back(i);
        title = Tr(kSections[g_sec].en, kSections[g_sec].pt);
        desc = Tr(kSections[g_sec].dEn, kSections[g_sec].dPt);
        iconSec = g_sec;
    }

    const float top = kCapH + 4;  // a faixa dos botões da janela fica livre
    g_rt->PushAxisAlignedClip(D2D1::RectF(kSide, top, kW, kH), D2D1_ANTIALIAS_MODE_ALIASED);
    float y = top + 14 - g_scroll;
    float tx = x0;
    if (iconSec >= 0) {
        DrawSectionIcon(iconSec, x0, y, 34);
        tx = x0 + 46;
    }
    Text(title, D2D1::RectF(tx, y - 2, x1, y + 22), 21, t.text, DWRITE_FONT_WEIGHT_BOLD);
    Text(desc, D2D1::RectF(tx, y + 20, x1, y + 38), 12.5f, t.sub);
    y += 58;

    // cartão com as linhas (um cartão por bloco: os botões de backup e o texto ficam em cartões próprios)
    size_t i = 0;
    while (i < rows.size()) {
        size_t j = i;
        float h = 0;
        while (j < rows.size()) {
            const CfgDef& d = kCfg[rows[j]];
            if (j > i && (d.k == CK_INFO || kCfg[rows[j - 1]].k == CK_INFO || (searching && d.sec != kCfg[rows[j - 1]].sec))) break;
            h += RowHeight(rows[j], x1 - x0, searching);
            j++;
        }
        D2D1_RECT_F card = D2D1::RectF(x0, y, x1, y + h);
        const bool info = kCfg[rows[i]].k == CK_INFO;
        if (!info) {
            Fill(card, 11, t.card);
            Stroke(card, 11, t.sep, 1);
        }
        float ry = y;
        for (size_t k = i; k < j; k++) {
            const float rh = RowHeight(rows[k], x1 - x0, searching);
            D2D1_RECT_F row = D2D1::RectF(x0, ry, x1, ry + rh);
            if (k > i && !info) {
                g_br->SetColor(t.sep);
                g_rt->DrawLine(D2D1::Point2F(x0 + 14, ry), D2D1::Point2F(x1 - 14, ry), g_br, 1);
            }
            if (rows[k] == g_jumpTo) {
                const float want = ry + g_scroll - (top + 70);  // a opção mostrada pela ajuda aparece perto do topo
                if (want > 0 && std::abs(want - g_scroll) > 1 && g_scroll == 0) {
                    g_scroll = want;
                    Redraw();
                }
                Fill(D2D1::RectF(row.left + 4, row.top + 3, row.right - 4, row.bottom - 3), 8, Rgba(kAccent, 0.16f));
            }
            if (row.bottom > top && row.top < kH) DrawRow(rows[k], row, t, searching);
            ry += rh;
        }
        y += h + 16;
        i = j;
    }
    if (!g_status.empty() && !searching && g_sec == SEC_BACKUP) {
        Text(g_status, D2D1::RectF(x0 + 4, y - 6, x1, y + 14), 12.5f, Rgba(0x30D158, 1), DWRITE_FONT_WEIGHT_SEMI_BOLD);
        y += 20;
    }
    g_scrollMax = std::max(0.0f, y + g_scroll - kH + 12);
    g_rt->PopAxisAlignedClip();

    // hits fora da área visível não valem
    for (auto& hh : g_hits)
        if ((hh.k == HK_ROW || hh.k == HK_SLIDER) && (hh.r.bottom < top || hh.r.top > kH)) hh.r = D2D1::RectF(-1, -1, -1, -1);
}

static void DrawDropdown(const Theme& t) {
    if (g_drop < 0) return;
    const CfgDef& d = kCfg[g_drop];
    const std::wstring v = CfgStr(d.key);
    float w = g_dropAnchor.right - g_dropAnchor.left;
    for (int i = 0; i < d.no; i++) w = std::max(w, TextWidth(Tr(d.o[i].en, d.o[i].pt), 13) + 44);
    const float ih = 30, h = d.no * ih + 10;
    float top = g_dropAnchor.bottom + 4;
    if (top + h > kH - 8) top = g_dropAnchor.top - 4 - h;
    float left = std::max(kSide + 8, g_dropAnchor.right - w);
    D2D1_RECT_F box = D2D1::RectF(left, top, left + w, top + h);
    Fill(D2D1::RectF(box.left + 1, box.top + 3, box.right + 1, box.bottom + 5), 10, Rgba(0x000000, 0.22f));
    Fill(box, 10, Dark() ? Rgba(0x2C2C2E, 0.98f) : Rgba(0xFFFFFF, 0.98f));
    Stroke(box, 10, t.sep, 1);
    for (int i = 0; i < d.no; i++) {
        D2D1_RECT_F r = D2D1::RectF(box.left + 5, box.top + 5 + i * ih, box.right - 5, box.top + 5 + (i + 1) * ih);
        const bool hov = Hovered(HK_DROPITEM, i);
        if (hov) Fill(r, 6, Rgba(kAccent, 1));
        if (v == d.o[i].v) Text(L"\xE73E", D2D1::RectF(r.left + 4, r.top, r.left + 22, r.bottom), 11, hov ? Rgba(0xFFFFFF, 1) : t.text,
                                DWRITE_FONT_WEIGHT_NORMAL, DWRITE_TEXT_ALIGNMENT_CENTER, true);
        Text(Tr(d.o[i].en, d.o[i].pt), D2D1::RectF(r.left + 26, r.top, r.right - 8, r.bottom), 13, hov ? Rgba(0xFFFFFF, 1) : t.text);
        g_hits.push_back({r, HK_DROPITEM, i, 0});
    }
}

// Pergunta de confirmação no próprio painel, no mesmo visual (em vez da caixa de mensagem do Windows)
static void DrawConfirm(const Theme& t) {
    if (!g_confirm) return;
    const bool dark = Dark();
    g_br->SetColor(Rgba(0x000000, dark ? 0.45f : 0.28f));
    g_rt->FillRectangle(D2D1::RectF(0, 0, kW, kH), g_br);
    const std::wstring title = Tr(L"Restore all defaults?", L"Restaurar todos os padrões?");
    const std::wstring msg = Tr(L"Forget every change made in this panel? The Windhawk settings will be used again.",
                                L"Esquecer tudo o que foi mudado neste painel? Voltam a valer as configurações do Windhawk.");
    const float w = std::min(440.0f, kW - 48), pad = 24;
    const float mh = TextHeight(msg, 13, w - 2 * pad);
    const float h = pad + 26 + 8 + mh + 24 + 32 + pad;
    const float l = (kW - w) / 2, tp = std::max(kCapH + 8, (kH - h) / 2);
    D2D1_RECT_F box = D2D1::RectF(l, tp, l + w, tp + h);
    for (int i = 3; i >= 1; i--)  // sombra suave
        Fill(D2D1::RectF(box.left - i * 2, box.top - i * 2 + 6, box.right + i * 2, box.bottom + i * 2 + 6), 14 + i * 2,
             Rgba(0x000000, 0.07f));
    Fill(box, 12, t.card);
    Stroke(box, 12, t.sep, 1);
    Text(title, D2D1::RectF(box.left + pad, box.top + pad, box.right - pad, box.top + pad + 26), 17, t.text, DWRITE_FONT_WEIGHT_SEMI_BOLD);
    Text(msg, D2D1::RectF(box.left + pad, box.top + pad + 34, box.right - pad, box.top + pad + 34 + mh + 2), 13, t.sub,
         DWRITE_FONT_WEIGHT_NORMAL, DWRITE_TEXT_ALIGNMENT_LEADING, false, true);
    const std::wstring ok = Tr(L"Restore", L"Restaurar"), no = Tr(L"Cancel", L"Cancelar");
    const float bw = std::max(96.0f, std::max(TextWidth(ok, 13, DWRITE_FONT_WEIGHT_SEMI_BOLD), TextWidth(no, 13, DWRITE_FONT_WEIGHT_SEMI_BOLD)) + 32);
    const float by = box.bottom - pad - 32;
    D2D1_RECT_F rOk = D2D1::RectF(box.right - pad - bw, by, box.right - pad, by + 32);
    D2D1_RECT_F rNo = D2D1::RectF(rOk.left - 10 - bw, by, rOk.left - 10, by + 32);
    Fill(rNo, 7, Hovered(HK_CONFIRM, 0) ? t.ctlHover : t.ctl);
    Text(no, rNo, 13, t.text, DWRITE_FONT_WEIGHT_SEMI_BOLD, DWRITE_TEXT_ALIGNMENT_CENTER);
    Fill(rOk, 7, Rgba(0xFF453A, Hovered(HK_CONFIRM, 1) ? 0.9f : 0.75f));
    Text(ok, rOk, 13, Rgba(0xFFFFFF, 1), DWRITE_FONT_WEIGHT_SEMI_BOLD, DWRITE_TEXT_ALIGNMENT_CENTER);
    AddHit(box, HK_CONFIRM, -1);  // clicar no cartão (fora dos botões) não fecha
    AddHit(rNo, HK_CONFIRM, 0);
    AddHit(rOk, HK_CONFIRM, 1);
}

static void CreateTarget() {
    if (g_rt || !g_wnd) return;
    RECT rc;
    GetClientRect(g_wnd, &rc);
    D2D1_RENDER_TARGET_PROPERTIES p = D2D1::RenderTargetProperties(
        D2D1_RENDER_TARGET_TYPE_DEFAULT, D2D1::PixelFormat(DXGI_FORMAT_B8G8R8A8_UNORM, D2D1_ALPHA_MODE_PREMULTIPLIED), 96.0f * g_scale,
        96.0f * g_scale);
    if (FAILED(g_d2d->CreateHwndRenderTarget(p, D2D1::HwndRenderTargetProperties(g_wnd, D2D1::SizeU(rc.right, rc.bottom)), &g_rt))) {
        g_rt = nullptr;
        return;
    }
    g_rt->SetTextAntialiasMode(D2D1_TEXT_ANTIALIAS_MODE_GRAYSCALE);
    g_rt->CreateSolidColorBrush(D2D1::ColorF(0, 0, 0, 1), &g_br);
}

static void DropTarget() {
    if (g_br) { g_br->Release(); g_br = nullptr; }
    if (g_rt) { g_rt->Release(); g_rt = nullptr; }
}

static void Paint() {
    CreateTarget();
    if (!g_rt) return;
    {
        RECT rc;
        GetClientRect(g_wnd, &rc);
        kW = std::max(1.0f, rc.right / g_scale);
        kH = std::max(1.0f, rc.bottom / g_scale);
    }
    const Theme t = Th();
    g_hits.clear();
    g_rt->BeginDraw();
    g_rt->Clear(t.base);
    DrawContent(t);
    DrawSidebar(t);
    g_br->SetColor(t.sep);
    g_rt->DrawLine(D2D1::Point2F(kSide, 0), D2D1::Point2F(kSide, kH), g_br, 1);
    DrawCaption(t);
    DrawDropdown(t);
    DrawConfirm(t);
    if (g_rt->EndDraw() == (HRESULT)D2DERR_RECREATE_TARGET) DropTarget();
}

static void Redraw() {
    if (g_wnd) InvalidateRect(g_wnd, nullptr, FALSE);
}

// ---------------------------------------------------------------- mudanças

static void ScheduleApply() {
    if (g_wnd) SetTimer(g_wnd, TIMER_APPLY, 250, nullptr);
    else ApplyAsync();
}

static void Set(int idx, const std::wstring& v) {
    CfgSet(kCfg[idx].key, v);
    ScheduleApply();
    Redraw();
}

static void Status(const std::wstring& s) {
    g_status = s;
    if (g_wnd) SetTimer(g_wnd, TIMER_STATUS, 4000, nullptr);
    Redraw();
}

static void SaveBackup() {
    wchar_t path[MAX_PATH] = L"Endless Desktop.edesktop";
    OPENFILENAMEW of{sizeof(of)};
    of.hwndOwner = g_wnd;
    of.lpstrFilter = L"Endless Desktop (*.edesktop)\0*.edesktop\0";
    of.lpstrFile = path;
    of.nMaxFile = MAX_PATH;
    of.lpstrDefExt = L"edesktop";
    of.Flags = OFN_OVERWRITEPROMPT | OFN_PATHMUSTEXIST;
    if (!GetSaveFileNameW(&of)) return;
    std::wstring out = L"# Endless Desktop\n";
    for (int i = 0; i < kCfgCount; i++)
        if (CfgHasValue(kCfg[i])) out += std::wstring(kCfg[i].key) + L"=" + CfgStr(kCfg[i].key) + L"\n";
    int n = WideCharToMultiByte(CP_UTF8, 0, out.c_str(), (int)out.size(), nullptr, 0, nullptr, nullptr);
    std::string u(n, '\0');
    WideCharToMultiByte(CP_UTF8, 0, out.c_str(), (int)out.size(), &u[0], n, nullptr, nullptr);
    HANDLE f = CreateFileW(path, GENERIC_WRITE, 0, nullptr, CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, nullptr);
    DWORD wr = 0;
    const bool ok = f != INVALID_HANDLE_VALUE && WriteFile(f, u.data(), (DWORD)u.size(), &wr, nullptr) && wr == u.size();
    if (f != INVALID_HANDLE_VALUE) CloseHandle(f);
    Status(ok ? Tr(L"Backup saved.", L"Backup salvo.") : Tr(L"Could not save the backup.", L"Não foi possível salvar o backup."));
}

// A value read from a backup file, checked like the panel checks what is typed: false = not usable.
static bool CfgSanitize(const CfgDef& d, std::wstring v, std::wstring* out) {
    switch (d.k) {
        case CK_BOOL:
            if (v != L"0" && v != L"1") return false;
            break;
        case CK_INT: {
            if (v.empty() || v.size() > 9) return false;
            for (size_t i = 0; i < v.size(); i++)
                if (!iswdigit(v[i]) && !(i == 0 && v[i] == L'-')) return false;
            v = std::to_wstring(std::clamp(_wtoi(v.c_str()), d.mn, d.mx));
            break;
        }
        case CK_CHOICE: {
            bool ok = false;
            for (int i = 0; i < d.no; i++) ok = ok || v == d.o[i].v;
            if (!ok) return false;
            break;
        }
        case CK_COLOR: {  // "#7B8CFF" (as Windhawk accepts it) is stored as the six digits
            size_t k = 0;
            while (k < v.size() && (v[k] == L'#' || iswspace(v[k]))) k++;
            v = v.substr(k);
            while (!v.empty() && iswspace(v.back())) v.pop_back();
            COLORREF c;
            if (v.size() != 6 || !ParseHexColor(v, &c)) return false;
            break;
        }
        case CK_HOTKEY: {
            UINT m, k;
            if (!v.empty() && !ParseHotkey(v, &m, &k)) return false;
            break;
        }
        case CK_ARROWS: {  // only modifiers, like "Win+Alt"
            size_t i = 0;
            while (i <= v.size()) {
                size_t j = v.find(L'+', i);
                if (j == std::wstring::npos) j = v.size();
                const std::wstring t = v.substr(i, j - i);
                if (t != L"Win" && t != L"Ctrl" && t != L"Alt" && t != L"Shift" && !(t.empty() && v.empty())) return false;
                i = j + 1;
            }
            break;
        }
        case CK_TEXT: {
            std::wstring t;
            for (wchar_t c : v)
                if (c >= 32) t += c;  // no control characters (a lone \r included)
            v = t.substr(0, 400);    // the same limit as typing in the panel
            break;
        }
        default:
            return false;
    }
    *out = v;
    return true;
}

static void LoadBackup() {
    wchar_t path[MAX_PATH] = L"";
    OPENFILENAMEW of{sizeof(of)};
    of.hwndOwner = g_wnd;
    of.lpstrFilter = L"Endless Desktop (*.edesktop)\0*.edesktop\0";
    of.lpstrFile = path;
    of.nMaxFile = MAX_PATH;
    of.Flags = OFN_FILEMUSTEXIST | OFN_PATHMUSTEXIST;
    if (!GetOpenFileNameW(&of)) return;
    HANDLE f = CreateFileW(path, GENERIC_READ, FILE_SHARE_READ, nullptr, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, nullptr);
    if (f == INVALID_HANDLE_VALUE) return;
    std::string u;
    char buf[4096];
    DWORD rd = 0;
    while (ReadFile(f, buf, sizeof(buf), &rd, nullptr) && rd && u.size() < (1 << 20)) u.append(buf, rd);
    CloseHandle(f);
    int n = MultiByteToWideChar(CP_UTF8, 0, u.data(), (int)u.size(), nullptr, 0);
    std::wstring w(n, L'\0');
    MultiByteToWideChar(CP_UTF8, 0, u.data(), (int)u.size(), &w[0], n);
    int count = 0;
    size_t i = 0;
    while (i < w.size()) {
        size_t j = w.find(L'\n', i);
        if (j == std::wstring::npos) j = w.size();
        std::wstring line = w.substr(i, j - i);
        if (!line.empty() && line.back() == L'\r') line.pop_back();
        size_t eq = line.find(L'=');
        if (eq != std::wstring::npos && line[0] != L'#') {
            const std::wstring key = line.substr(0, eq);
            const CfgDef* d = CfgFind(key.c_str());
            std::wstring v;
            if (d && CfgHasValue(*d) && CfgSanitize(*d, line.substr(eq + 1), &v)) {
                CfgSet(d->key, v);
                count++;
            } else if (d) {
                Wh_Log(L"Backup: the value of %s is not valid and was skipped", d->key);
            }
        }
        i = j + 1;
    }
    ScheduleApply();
    Status(count ? Tr(L"Backup restored.", L"Backup restaurado.") : Tr(L"This file has no settings.", L"Este arquivo não tem configurações."));
}

static void ResetAll() {
    g_confirm = false;
    CfgResetAll();
    ScheduleApply();
    Status(Tr(L"Defaults restored.", L"Padrões restaurados."));
}

static void PickColor(int idx) {
    static COLORREF custom[16] = {};
    bool ok;
    UINT32 c = HexColor(CfgStr(kCfg[idx].key), &ok);
    CHOOSECOLORW cc{sizeof(cc)};
    cc.hwndOwner = g_wnd;
    cc.rgbResult = RGB((c >> 16) & 0xFF, (c >> 8) & 0xFF, c & 0xFF);
    cc.lpCustColors = custom;
    cc.Flags = CC_FULLOPEN | CC_RGBINIT;
    if (!ChooseColorW(&cc)) return;
    wchar_t hex[8];
    swprintf(hex, 8, L"%02X%02X%02X", GetRValue(cc.rgbResult), GetGValue(cc.rgbResult), GetBValue(cc.rgbResult));
    Set(idx, hex);
}

// ---------------------------------------------------------------- gravar atalhos (gancho de teclado)

static HHOOK g_kbHook = nullptr;
static bool g_modDown[4] = {};  // win, ctrl, alt, shift (vistos pelo gancho: as teclas não chegam ao Windows)
static bool g_capDone = false;

static int ModIndex(DWORD vk) {
    switch (vk) {
        case VK_LWIN: case VK_RWIN: return 0;
        case VK_CONTROL: case VK_LCONTROL: case VK_RCONTROL: return 1;
        case VK_MENU: case VK_LMENU: case VK_RMENU: return 2;
        case VK_SHIFT: case VK_LSHIFT: case VK_RSHIFT: return 3;
    }
    return -1;
}

static void EndCaptureHook() {
    if (g_kbHook) {
        UnhookWindowsHookEx(g_kbHook);
        g_kbHook = nullptr;
    }
}

static LRESULT CALLBACK KbProc(int code, WPARAM wp, LPARAM lp) {
    if (code != HC_ACTION) return CallNextHookEx(nullptr, code, wp, lp);
    // only keys typed into the panel are recorded (and held back); with another window in front they go to it
    if (GetForegroundWindow() != g_wnd) {
        if (g_capDone) PostMessageW(g_msg, WM_P_CAPTURED, 2, 0);
        return CallNextHookEx(nullptr, code, wp, lp);
    }
    const KBDLLHOOKSTRUCT* k = (const KBDLLHOOKSTRUCT*)lp;
    const bool down = wp == WM_KEYDOWN || wp == WM_SYSKEYDOWN;
    const int mi = ModIndex(k->vkCode);
    // a key-up that never came (Win+L, Ctrl+Alt+Del): what the keyboard really has pressed decides
    if (g_capDone && (GetAsyncKeyState(VK_LWIN) | GetAsyncKeyState(VK_RWIN) | GetAsyncKeyState(VK_CONTROL) |
                      GetAsyncKeyState(VK_MENU) | GetAsyncKeyState(VK_SHIFT)) >= 0)
        PostMessageW(g_msg, WM_P_CAPTURED, 2, 0);
    if (mi >= 0) {
        g_modDown[mi] = down;
        // depois de gravar, espera soltar os modificadores (engolidos também, para o Iniciar não abrir)
        if (g_capDone && !g_modDown[0] && !g_modDown[1] && !g_modDown[2] && !g_modDown[3]) PostMessageW(g_msg, WM_P_CAPTURED, 2, 0);
        return 1;
    }
    if (!down || g_capDone) return 1;
    std::wstring mods;
    if (g_modDown[0]) mods += L"Win+";
    if (g_modDown[1]) mods += L"Ctrl+";
    if (g_modDown[2]) mods += L"Alt+";
    if (g_modDown[3]) mods += L"Shift+";
    std::wstring* res = new std::wstring;
    UINT kind = 1;  // 1 = gravado, 0 = cancelado, 3 = limpo
    if (mods.empty() && k->vkCode == VK_ESCAPE) kind = 0;
    else if (mods.empty() && (k->vkCode == VK_BACK || k->vkCode == VK_DELETE)) kind = 3;
    else {
        const bool arrows = g_capture >= 0 && kCfg[g_capture].k == CK_ARROWS;
        // the arrangements row: the modifiers + any key (1, 2, 3...), without Shift (Shift is what saves)
        const bool anyKey = arrows && !wcscmp(kCfg[g_capture].key, L"hotkeys.arrangements");
        std::wstring name = KeyName(k->vkCode);
        if (anyKey && mods.find(L"Shift+") != std::wstring::npos) {
            delete res;
            return 1;
        }
        if (mods.empty() || name.empty() ||
            (arrows && !anyKey && k->vkCode != VK_LEFT && k->vkCode != VK_RIGHT && k->vkCode != VK_UP && k->vkCode != VK_DOWN)) {
            delete res;
            return 1;  // precisa de um modificador e de uma tecla conhecida (e, nas setas, de uma seta)
        }
        *res = arrows ? mods.substr(0, mods.size() - 1) : mods + name;
    }
    g_capDone = true;
    PostMessageW(g_msg, WM_P_CAPTURED, kind, (LPARAM)res);
    if (!g_modDown[0] && !g_modDown[1] && !g_modDown[2] && !g_modDown[3]) PostMessageW(g_msg, WM_P_CAPTURED, 2, 0);
    return 1;
}

static void StartCapture(int idx) {
    g_capture = idx;
    g_capDone = false;
    for (bool& b : g_modDown) b = false;
    // modificadores já apertados quando o gancho entra
    g_modDown[0] = (GetAsyncKeyState(VK_LWIN) | GetAsyncKeyState(VK_RWIN)) < 0;
    g_modDown[1] = GetAsyncKeyState(VK_CONTROL) < 0;
    g_modDown[2] = GetAsyncKeyState(VK_MENU) < 0;
    g_modDown[3] = GetAsyncKeyState(VK_SHIFT) < 0;
    if (!g_kbHook) g_kbHook = SetWindowsHookExW(WH_KEYBOARD_LL, KbProc, THIS_INSTANCE, 0);
    Redraw();
}

static void CancelCapture() {
    if (g_capture < 0) return;
    g_capture = -1;
    EndCaptureHook();
    Redraw();
}

// ---------------------------------------------------------------- edição de texto

static void CommitEdit() {
    if (g_edit == -2) g_search = g_editBuf;
    else if (g_edit >= 0 && g_editBuf != CfgStr(kCfg[g_edit].key)) Set(g_edit, g_editBuf);
    g_edit = -1;
    if (g_wnd) KillTimer(g_wnd, TIMER_CARET);
    Redraw();
}

static void StartEdit(int idx) {
    if (g_edit != -1) CommitEdit();
    g_edit = idx;
    g_editBuf = idx == -2 ? g_search : CfgStr(kCfg[idx].key);
    g_caretOn = true;
    SetTimer(g_wnd, TIMER_CARET, 530, nullptr);
    Redraw();
}

// ---------------------------------------------------------------- entrada

static int HitAt(float x, float y) {
    for (int i = (int)g_hits.size() - 1; i >= 0; i--) {
        const D2D1_RECT_F& r = g_hits[i].r;
        if (x >= r.left && x < r.right && y >= r.top && y < r.bottom) {
            if (g_drop >= 0 && g_hits[i].k != HK_DROPITEM) return -1;  // a lista aberta fica por cima de tudo
            if (g_confirm && g_hits[i].k != HK_CONFIRM) return -1;    // a pergunta também
            return i;
        }
    }
    return -1;
}

static void SliderTo(int idx, float x) {
    const CfgDef& d = kCfg[idx];
    float f = (x - g_sliderTrack.left) / std::max(1.0f, g_sliderTrack.right - g_sliderTrack.left);
    f = std::max(0.0f, std::min(1.0f, f));
    int v = d.mn + (int)std::lround(f * (d.mx - d.mn));
    std::wstring s = std::to_wstring(v);
    if (s != CfgStr(d.key)) {
        CfgSet(d.key, s);
        Redraw();
    }
}

static void Click(float x, float y) {
    if (g_capture >= 0) {
        CancelCapture();
        return;
    }
    const int hi = HitAt(x, y);
    if (g_confirm) {
        if (hi < 0) g_confirm = false;  // clicar fora: cancela
        else if (g_hits[hi].idx == 0) g_confirm = false;
        else if (g_hits[hi].idx == 1) ResetAll();
        Redraw();
        return;
    }
    if (g_drop >= 0) {
        if (hi >= 0 && g_hits[hi].k == HK_DROPITEM) Set(g_drop, kCfg[g_drop].o[g_hits[hi].idx].v);
        g_drop = -1;
        Redraw();
        return;
    }
    if (g_edit != -1 && !(hi >= 0 && ((g_hits[hi].k == HK_SEARCH && g_edit == -2) || (g_hits[hi].k == HK_ROW && g_hits[hi].idx == g_edit))))
        CommitEdit();
    if (hi < 0) return;
    const Hit h = g_hits[hi];
    switch (h.k) {
        case HK_HELPBACK:
            g_help = false;
            g_scroll = 0;
            break;
        case HK_HELPITEM:
            g_help = false;
            g_sec = kCfg[h.idx].sec;
            g_scroll = 0;
            g_jumpTo = h.idx;
            SetTimer(g_wnd, TIMER_JUMP, 1600, nullptr);
            break;
        case HK_SECTION:
            g_help = false;
            g_jumpTo = -1;
            g_sec = h.idx;
            g_search.clear();
            if (g_edit == -2) {
                g_edit = -1;
                KillTimer(g_wnd, TIMER_CARET);
            }
            g_scroll = 0;
            break;
        case HK_SEARCH:
            if (g_edit != -2) StartEdit(-2);
            break;
        case HK_SLIDER:
            g_slider = h.idx;
            SetCapture(g_wnd);
            Paint();  // grava a trilha do controle
            SliderTo(h.idx, x);
            break;
        case HK_ROW: {
            const CfgDef& d = kCfg[h.idx];
            switch (d.k) {
                case CK_BOOL: Set(h.idx, CfgBool(d.key) ? L"0" : L"1"); break;
                case CK_CHOICE: g_drop = h.idx; break;
                case CK_COLOR: PickColor(h.idx); break;
                case CK_HOTKEY:
                case CK_ARROWS: StartCapture(h.idx); break;
                case CK_TEXT:
                    if (g_edit != h.idx) StartEdit(h.idx);
                    break;
                case CK_BUTTON:
                    if (!wcscmp(d.key, L"backup.save")) SaveBackup();
                    else if (!wcscmp(d.key, L"backup.load")) LoadBackup();
                    else if (!wcscmp(d.key, L"backup.reset")) g_confirm = true;
                    else if (!wcscmp(d.key, L"backup.help")) {
                        g_help = true;
                        g_scroll = 0;
                    } else if (!wcscmp(d.key, L"backup.testOpen")) {
                        testwin::g_keepAbove = g_wnd;
                        if (!testwin::Open()) Status(Tr(L"There are already 12 test windows.", L"Já há 12 janelas de teste."));
                    } else if (!wcscmp(d.key, L"backup.testClose")) {
                        testwin::CloseAll();
                        Status(Tr(L"Test windows closed.", L"Janelas de teste fechadas."));
                    }
                    break;
                default: break;
            }
            break;
        }
        default: break;
    }
    Redraw();
}

static void OnChar(wchar_t c) {
    if (g_edit == -1) return;
    if (c == 22) {  // Ctrl+V
        if (OpenClipboard(g_wnd)) {
            if (HANDLE hd = GetClipboardData(CF_UNICODETEXT)) {
                if (const wchar_t* p = (const wchar_t*)GlobalLock(hd)) {
                    for (; *p && g_editBuf.size() < 400; p++)
                        if (*p >= 32) g_editBuf += *p;
                    GlobalUnlock(hd);
                }
            }
            CloseClipboard();
        }
    } else if (c == 8) {
        if (!g_editBuf.empty()) g_editBuf.pop_back();
    } else if (c == 13) {
        CommitEdit();
        return;
    } else if (c == 27) {
        if (g_edit == -2) g_search.clear();  // Esc na pesquisa: volta para a seção
        g_edit = -1;
        KillTimer(g_wnd, TIMER_CARET);  // no caret left blinking (and repainting) after Esc
        Redraw();
        return;
    } else if (c >= 32 && g_editBuf.size() < 400) {
        g_editBuf += c;
    }
    if (g_edit == -2) {  // a pesquisa filtra enquanto digita
        g_search = g_editBuf;
        g_scroll = 0;
    }
    g_caretOn = true;
    Redraw();
}

// ---------------------------------------------------------------- janela

static LRESULT CALLBACK WndProc(HWND h, UINT msg, WPARAM wp, LPARAM lp) {
    switch (msg) {
        case WM_NCCALCSIZE:
            if (wp) {
                // a área inteira é nossa (a moldura do DWM continua: sombra e cantos); maximizada, o Windows põe
                // a janela um pouco além da tela, então tira essa sobra
                if (IsZoomed(h)) {
                    const UINT dpi = GetDpiForWindow(h);
                    const int f = GetSystemMetricsForDpi(SM_CXFRAME, dpi) + GetSystemMetricsForDpi(SM_CXPADDEDBORDER, dpi);
                    RECT& r = ((NCCALCSIZE_PARAMS*)lp)->rgrc[0];
                    r.left += f;
                    r.right -= f;
                    r.top += f;
                    r.bottom -= f;
                }
                return 0;
            }
            break;
        case WM_NCHITTEST: {
            POINT p{(short)LOWORD(lp), (short)HIWORD(lp)};
            ScreenToClient(h, &p);
            const float x = p.x / g_scale, y = p.y / g_scale;
            if (g_drop < 0) {
                // os botões da janela (a borda de cima ainda redimensiona, como no Windows)
                const int c = CapAt(x, y);
                if (c >= 0 && (IsZoomed(h) || y >= 4 || x < kW - 6)) return c == 0 ? HTMINBUTTON : c == 1 ? HTMAXBUTTON : HTCLOSE;
            }
            if (!IsZoomed(h)) {  // bordas para redimensionar
                const float e = 6;
                const bool l = x < e, r = x >= kW - e, t = y < e, b = y >= kH - e;
                if (t && l) return HTTOPLEFT;
                if (t && r) return HTTOPRIGHT;
                if (b && l) return HTBOTTOMLEFT;
                if (b && r) return HTBOTTOMRIGHT;
                if (l) return HTLEFT;
                if (r) return HTRIGHT;
                if (t) return HTTOP;
                if (b) return HTBOTTOM;
            }
            if (y < kCapH + 4 && HitAt(x, y) < 0) return HTCAPTION;  // arrastar pelo topo
            return HTCLIENT;
        }
        case WM_GETMINMAXINFO: {
            MINMAXINFO* mm = (MINMAXINFO*)lp;
            mm->ptMinTrackSize.x = (LONG)(kMinW * g_scale);
            mm->ptMinTrackSize.y = (LONG)(kMinH * g_scale);
            return 0;
        }
        case WM_ERASEBKGND:
            return 1;
        case WM_PAINT: {
            PAINTSTRUCT ps;
            BeginPaint(h, &ps);
            Paint();
            EndPaint(h, &ps);
            return 0;
        }
        case WM_SIZE:
            if (g_rt) g_rt->Resize(D2D1::SizeU(LOWORD(lp), HIWORD(lp)));
            g_capDown = -1;  // maximizou/restaurou: o botão sob o mouse muda de lugar
            CapSetHot(-1);
            g_scroll = std::min(g_scroll, g_scrollMax);
            Redraw();
            return 0;
        case WM_DPICHANGED: {
            g_scale = HIWORD(wp) / 96.0f;
            DropTarget();
            const RECT* r = (const RECT*)lp;
            SetWindowPos(h, nullptr, r->left, r->top, r->right - r->left, r->bottom - r->top, SWP_NOZORDER | SWP_NOACTIVATE);
            return 0;
        }
        // botões da janela: o mouse sobre eles chega como mensagens da área "não cliente"
        case WM_NCMOUSEMOVE: {
            const int c = wp == HTMINBUTTON ? 0 : wp == HTMAXBUTTON ? 1 : wp == HTCLOSE ? 2 : -1;
            CapSetHot(c);
            if (g_hover != -1) {
                g_hover = -1;
                Redraw();
            }
            TRACKMOUSEEVENT tme{sizeof(tme), TME_LEAVE | TME_NONCLIENT, h, 0};
            TrackMouseEvent(&tme);
            if (c < 0) break;
            return 0;
        }
        case WM_NCMOUSELEAVE:
            CapSetHot(-1);
            if (g_capDown >= 0 && GetKeyState(VK_LBUTTON) >= 0) g_capDown = -1;
            break;
        case WM_NCLBUTTONDOWN:
        case WM_NCLBUTTONDBLCLK:
            if (wp == HTMINBUTTON || wp == HTMAXBUTTON || wp == HTCLOSE) {
                g_capDown = wp == HTMINBUTTON ? 0 : wp == HTMAXBUTTON ? 1 : 2;
                CapSetHot(g_capDown);
                if (g_drop >= 0) g_drop = -1;
                SetTimer(h, TIMER_CAPFADE, 15, nullptr);
                return 0;  // sem isso o Windows desenharia os botões antigos
            }
            break;
        case WM_NCLBUTTONUP:
            if (wp == HTMINBUTTON || wp == HTMAXBUTTON || wp == HTCLOSE) {
                const int c = wp == HTMINBUTTON ? 0 : wp == HTMAXBUTTON ? 1 : 2;
                const int down = g_capDown;
                g_capDown = -1;
                SetTimer(h, TIMER_CAPFADE, 15, nullptr);
                if (down == c) CapAction(c);  // só age ao soltar no mesmo botão
                return 0;
            }
            g_capDown = -1;
            break;
        case WM_NCRBUTTONDOWN:
        case WM_NCRBUTTONUP:
            if (wp == HTMINBUTTON || wp == HTMAXBUTTON || wp == HTCLOSE) return 0;
            break;
        case WM_MOUSEMOVE: {
            const float x = (short)LOWORD(lp) / g_scale, y = (short)HIWORD(lp) / g_scale;
            CapSetHot(-1);
            if (g_capDown >= 0 && !(wp & MK_LBUTTON)) g_capDown = -1;
            if (g_slider >= 0) {
                SliderTo(g_slider, x);
                return 0;
            }
            int hv = HitAt(x, y);
            if (hv != g_hover) {
                g_hover = hv;
                Redraw();
            }
            TRACKMOUSEEVENT tme{sizeof(tme), TME_LEAVE, h, 0};
            TrackMouseEvent(&tme);
            return 0;
        }
        case WM_MOUSELEAVE:
            if (g_hover != -1) {
                g_hover = -1;
                Redraw();
            }
            return 0;
        case WM_LBUTTONDOWN:
            Click((short)LOWORD(lp) / g_scale, (short)HIWORD(lp) / g_scale);
            return 0;
        case WM_LBUTTONUP:
            if (g_slider >= 0) {
                g_slider = -1;
                ReleaseCapture();
                ScheduleApply();
                Redraw();
            }
            return 0;
        case WM_MOUSEWHEEL: {
            if (g_drop >= 0 || g_confirm) return 0;
            g_scroll -= GET_WHEEL_DELTA_WPARAM(wp) / 120.0f * 60;
            g_scroll = std::max(0.0f, std::min(g_scrollMax, g_scroll));
            Redraw();
            return 0;
        }
        case WM_CHAR:
            OnChar((wchar_t)wp);
            return 0;
        case WM_KEYDOWN:
            if (g_confirm) {
                if (wp == VK_ESCAPE) g_confirm = false;
                else if (wp == VK_RETURN) ResetAll();
                Redraw();
                return 0;
            }
            if (wp == VK_ESCAPE) {
                if (g_drop >= 0) g_drop = -1;
                else if (g_edit != -1) OnChar(27);
                else if (g_help && g_search.empty()) {
                    g_help = false;
                    g_scroll = 0;
                }
                else DestroyWindow(h);
                Redraw();
            } else if (wp == 'F' && GetKeyState(VK_CONTROL) < 0) {
                StartEdit(-2);
            }
            return 0;
        case WM_TIMER:
            if (wp == TIMER_APPLY) {
                KillTimer(h, TIMER_APPLY);
                ApplyAsync();
                Redraw();
            } else if (wp == TIMER_STATUS) {
                KillTimer(h, TIMER_STATUS);
                g_status.clear();
                Redraw();
            } else if (wp == TIMER_CARET) {
                g_caretOn = !g_caretOn;
                Redraw();
            } else if (wp == TIMER_CAPFADE) {
                CapFadeStep();
            } else if (wp == TIMER_JUMP) {
                KillTimer(h, TIMER_JUMP);
                g_jumpTo = -1;
                Redraw();
            }
            return 0;
        case WM_SETTINGCHANGE: {
            g_darkCache = -1;
            BOOL dark = Dark();  // tema claro/escuro
            DwmSetWindowAttribute(h, 20, &dark, sizeof(dark));
            COLORREF border = dark ? RGB(0x3A, 0x3A, 0x3A) : RGB(0xD0, 0xD0, 0xD0);
            DwmSetWindowAttribute(h, 34, &border, sizeof(border));
            Redraw();
            break;
        }
        case WM_ACTIVATE:
            if (LOWORD(wp) == WA_INACTIVE && g_drop >= 0) g_drop = -1;
            if (LOWORD(wp) == WA_INACTIVE) {
                // another window came to the front: recording a shortcut stops, and the keyboard is let go
                if (g_capture >= 0 && !g_capDone) CancelCapture();
                else if (g_capDone) EndCaptureHook();
            }
            Redraw();  // símbolos dos botões acesos/apagados
            break;
        case WM_NCACTIVATE:
            Redraw();
            return DefWindowProcW(h, msg, TRUE, -1);  // sem a moldura antiga do Windows
        case WM_DESTROY:
            if (g_edit != -1) CommitEdit();
            CancelCapture();
            KillTimer(h, TIMER_APPLY);
            if (!g_exiting) ApplyAsync();  // o que ainda estava esperando vale agora
            DropTarget();
            g_wnd = nullptr;
            g_drop = g_slider = -1;
            g_confirm = false;
            g_help = false;
            g_jumpTo = -1;
            g_hover = -1;
            g_capHot = g_capDown = -1;
            for (float& a : g_capA) a = 0;
            return 0;
    }
    return DefWindowProcW(h, msg, wp, lp);
}

static void SetTaskbarIdentity(HWND w);

static void Open() {
    if (g_wnd) {
        if (IsIconic(g_wnd)) ShowWindow(g_wnd, SW_RESTORE);
        SetForegroundWindow(g_wnd);
        return;
    }
    POINT pt;
    GetCursorPos(&pt);
    HMONITOR mon = MonitorFromPoint(pt, MONITOR_DEFAULTTOPRIMARY);
    MONITORINFO mi{sizeof(mi)};
    GetMonitorInfoW(mon, &mi);
    UINT dx = 96, dy = 96;
    GetDpiForMonitor(mon, MDT_EFFECTIVE_DPI, &dx, &dy);
    g_scale = dx / 96.0f;
    const int w = (int)(kInitW * g_scale), hgt = (int)(kInitH * g_scale);
    const RECT& wa = mi.rcWork;
    g_wnd = CreateWindowExW(WS_EX_APPWINDOW, L"EndlessDesktopPanel", L"Endless Desktop",
                            WS_POPUP | WS_CAPTION | WS_SYSMENU | WS_MINIMIZEBOX | WS_MAXIMIZEBOX | WS_THICKFRAME, wa.left + ((wa.right - wa.left) - w) / 2,
                            wa.top + ((wa.bottom - wa.top) - hgt) / 2, w, hgt, nullptr, nullptr, THIS_INSTANCE, nullptr);
    if (!g_wnd) return;
    BOOL dark = Dark();
    DwmSetWindowAttribute(g_wnd, 20, &dark, sizeof(dark));  // DWMWA_USE_IMMERSIVE_DARK_MODE
    int corner = 2;  // cantos arredondados
    DwmSetWindowAttribute(g_wnd, 33, &corner, sizeof(corner));
    // contorno neutro (sem isso o Windows pode pintar a linha de cima com a cor de destaque)
    COLORREF border = dark ? RGB(0x3A, 0x3A, 0x3A) : RGB(0xD0, 0xD0, 0xD0);
    DwmSetWindowAttribute(g_wnd, 34, &border, sizeof(border));  // DWMWA_BORDER_COLOR
    COLORREF cap = dark ? RGB(0x1A, 0x1A, 0x1A) : RGB(0xEA, 0xEA, 0xEA);
    DwmSetWindowAttribute(g_wnd, 35, &cap, sizeof(cap));  // DWMWA_CAPTION_COLOR
    SetTaskbarIdentity(g_wnd);
    if (g_icon) SendMessageW(g_wnd, WM_SETICON, ICON_SMALL, (LPARAM)g_icon);
    if (g_iconBig) SendMessageW(g_wnd, WM_SETICON, ICON_BIG, (LPARAM)g_iconBig);
    SetWindowPos(g_wnd, nullptr, 0, 0, 0, 0, SWP_NOMOVE | SWP_NOSIZE | SWP_NOZORDER | SWP_FRAMECHANGED);
    ShowWindow(g_wnd, SW_SHOW);
    SetForegroundWindow(g_wnd);
}

// ---------------------------------------------------------------- bandeja e atalho

// O ícone do mod (desenhado em qualquer tamanho): um quadrado arredondado em degradê com três trechos lado
// a lado, o do meio à vista.
static void AddRoundRect(Gdiplus::GraphicsPath& p, float x, float y, float w, float h, float r) {
    r = std::min(r, std::min(w, h) / 2);
    p.AddArc(x, y, 2 * r, 2 * r, 180, 90);
    p.AddArc(x + w - 2 * r, y, 2 * r, 2 * r, 270, 90);
    p.AddArc(x + w - 2 * r, y + h - 2 * r, 2 * r, 2 * r, 0, 90);
    p.AddArc(x, y + h - 2 * r, 2 * r, 2 * r, 90, 90);
    p.CloseFigure();
}

static Gdiplus::Bitmap* DrawIconBitmap(int S) {
    Gdiplus::Bitmap* bmp = new Gdiplus::Bitmap(S, S, PixelFormat32bppARGB);
    Gdiplus::Graphics g(bmp);
    g.SetSmoothingMode(Gdiplus::SmoothingModeHighQuality);
    g.SetPixelOffsetMode(Gdiplus::PixelOffsetModeHighQuality);
    g.SetCompositingQuality(Gdiplus::CompositingQualityHighQuality);
    g.Clear(Gdiplus::Color(0, 0, 0, 0));
    const float k = S / 32.0f;
    // fundo: quadrado arredondado em degradê, com um brilho suave em cima
    Gdiplus::GraphicsPath p;
    AddRoundRect(p, 1 * k, 1 * k, S - 2 * k, S - 2 * k, 7.5f * k);
    Gdiplus::LinearGradientBrush bg(Gdiplus::PointF(0, 0), Gdiplus::PointF(0, (float)S), Gdiplus::Color(255, 108, 99, 255),
                                    Gdiplus::Color(255, 10, 110, 240));
    g.FillPath(&bg, &p);
    {
        Gdiplus::GraphicsPath gl;
        AddRoundRect(gl, 1 * k, 1 * k, S - 2 * k, (S - 2 * k) * 0.5f, 7.5f * k);
        Gdiplus::LinearGradientBrush shine(Gdiplus::PointF(0, 1 * k), Gdiplus::PointF(0, S * 0.5f), Gdiplus::Color(60, 255, 255, 255),
                                           Gdiplus::Color(0, 255, 255, 255));
        g.FillPath(&shine, &gl);
    }
    if (S >= 48) {  // contorno fino, só onde aparece
        Gdiplus::Pen rim(Gdiplus::Color(70, 255, 255, 255), std::max(1.0f, 0.6f * k));
        g.DrawPath(&rim, &p);
    }
    // três trechos lado a lado, o do meio à vista
    Gdiplus::SolidBrush dim(Gdiplus::Color(120, 255, 255, 255)), full(Gdiplus::Color(255, 255, 255, 255));
    Gdiplus::GraphicsPath a, b, c;
    AddRoundRect(a, 4.5f * k, 11.5f * k, 4.5f * k, 9 * k, 1.4f * k);
    AddRoundRect(b, 11 * k, 9 * k, 10 * k, 14 * k, 2.2f * k);
    AddRoundRect(c, 23 * k, 11.5f * k, 4.5f * k, 9 * k, 1.4f * k);
    g.FillPath(&dim, &a);
    g.FillPath(&dim, &c);
    g.FillPath(&full, &b);
    return bmp;
}

static HICON MakeIcon(int S = 32) {
    Gdiplus::Bitmap* bmp = DrawIconBitmap(S);
    HICON ic = nullptr;
    bmp->GetHICON(&ic);
    delete bmp;
    return ic;
}

// Grava o ícone num arquivo .ico (uma imagem PNG de 256 px dentro), para a barra de tarefas e docks que
// mostram o ícone pelo "ID do app" da janela.
// It lives in the mod's own storage folder (Windhawk removes it with the mod) and is written only once.
static std::wstring WriteIconFile() {
    wchar_t dir[MAX_PATH] = L"";
    if (!Wh_GetModStoragePath(dir, MAX_PATH) || !dir[0]) return L"";
    CreateDirectoryW(dir, nullptr);
    const std::wstring path = std::wstring(dir) + L"\\icon.ico";
    if (GetFileAttributesW(path.c_str()) != INVALID_FILE_ATTRIBUTES) return path;
    Gdiplus::Bitmap* bmp = DrawIconBitmap(256);
    IStream* st = nullptr;
    std::string png;
    if (SUCCEEDED(CreateStreamOnHGlobal(nullptr, TRUE, &st)) && st) {
        CLSID pngClsid = {0x557CF406, 0x1A04, 0x11D3, {0x9A, 0x73, 0x00, 0x00, 0xF8, 0x1E, 0xF3, 0x2E}};
        if (bmp->Save(st, &pngClsid, nullptr) == Gdiplus::Ok) {
            STATSTG ss{};
            st->Stat(&ss, STATFLAG_NONAME);
            png.resize((size_t)ss.cbSize.QuadPart);
            LARGE_INTEGER zero{};
            st->Seek(zero, STREAM_SEEK_SET, nullptr);
            ULONG rd = 0;
            st->Read(&png[0], (ULONG)png.size(), &rd);
            png.resize(rd);
        }
        st->Release();
    }
    delete bmp;
    if (png.empty()) return L"";
    // ICONDIR (6 bytes) + ICONDIRENTRY (16 bytes) + PNG
    std::string ico(22, '\0');
    auto put16 = [&](size_t at, uint16_t v) { ico[at] = (char)(v & 0xFF); ico[at + 1] = (char)(v >> 8); };
    auto put32 = [&](size_t at, uint32_t v) { for (int i = 0; i < 4; i++) ico[at + i] = (char)((v >> (8 * i)) & 0xFF); };
    put16(2, 1);   // tipo: ícone
    put16(4, 1);   // uma imagem
    ico[6] = 0;    // largura 256
    ico[7] = 0;    // altura 256
    put16(10, 1);  // planos
    put16(12, 32); // bits por pixel
    put32(14, (uint32_t)png.size());
    put32(18, 22);
    ico += png;
    HANDLE f = CreateFileW(path.c_str(), GENERIC_WRITE, 0, nullptr, CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, nullptr);
    if (f == INVALID_HANDLE_VALUE) return L"";
    DWORD wr = 0;
    const bool ok = WriteFile(f, ico.data(), (DWORD)ico.size(), &wr, nullptr) && wr == ico.size();
    CloseHandle(f);
    return ok ? path : L"";
}

static void SetProp(IPropertyStore* ps, const PROPERTYKEY& key, const std::wstring& v) {
    PROPVARIANT pv;
    PropVariantInit(&pv);
    pv.vt = VT_LPWSTR;
    pv.pwszVal = (LPWSTR)CoTaskMemAlloc((v.size() + 1) * sizeof(wchar_t));
    if (!pv.pwszVal) return;
    memcpy(pv.pwszVal, v.c_str(), (v.size() + 1) * sizeof(wchar_t));
    ps->SetValue(key, pv);
    PropVariantClear(&pv);
}

static const wchar_t kPanelAppId[] = L"ThiagoSilva.EndlessDesktop.Settings";

static void SetTaskbarIdentity(HWND w) {
    static const PROPERTYKEY kAppId = {{0x9F4C2855, 0x9F79, 0x4B39, {0xA8, 0xD0, 0xE1, 0xD4, 0x2D, 0xE1, 0xD5, 0xF3}}, 5};
    static const PROPERTYKEY kRelaunchCmd = {{0x9F4C2855, 0x9F79, 0x4B39, {0xA8, 0xD0, 0xE1, 0xD4, 0x2D, 0xE1, 0xD5, 0xF3}}, 2};
    static const PROPERTYKEY kRelaunchIcon = {{0x9F4C2855, 0x9F79, 0x4B39, {0xA8, 0xD0, 0xE1, 0xD4, 0x2D, 0xE1, 0xD5, 0xF3}}, 3};
    static const PROPERTYKEY kRelaunchName = {{0x9F4C2855, 0x9F79, 0x4B39, {0xA8, 0xD0, 0xE1, 0xD4, 0x2D, 0xE1, 0xD5, 0xF3}}, 4};
    static const IID kIIDPropertyStore = {0x886D8EEB, 0x8CF2, 0x4446, {0x8D, 0x02, 0xCD, 0xBA, 0x1D, 0xBD, 0xCF, 0x99}};
    IPropertyStore* ps = nullptr;
    if (FAILED(SHGetPropertyStoreForWindow(w, kIIDPropertyStore, (void**)&ps)) || !ps) return;
    SetProp(ps, kAppId, kPanelAppId);
    const std::wstring ico = WriteIconFile();
    if (!ico.empty()) {
        wchar_t exe[MAX_PATH] = L"";
        GetModuleFileNameW(nullptr, exe, MAX_PATH);  // windhawk.exe: fixar o painel na barra abre o Windhawk
        SetProp(ps, kRelaunchCmd, std::wstring(L"\"") + exe + L"\"");
        SetProp(ps, kRelaunchIcon, ico + L",0");
        SetProp(ps, kRelaunchName, L"Endless Desktop");
    }
    ps->Commit();
    ps->Release();
}

static void TrayUpdate() {
    const bool want = CfgBool(L"general.trayIcon");
    NOTIFYICONDATAW nd{};
    nd.cbSize = sizeof(nd);
    nd.hWnd = g_msg;
    nd.uID = TRAY_ID;
    if (!want) {
        if (g_trayOn) Shell_NotifyIconW(NIM_DELETE, &nd);
        g_trayOn = false;
        return;
    }
    nd.uFlags = NIF_ICON | NIF_TIP | NIF_MESSAGE;
    nd.uCallbackMessage = WM_P_TRAY;
    nd.hIcon = g_icon;
    wcsncpy(nd.szTip, L"Endless Desktop", 127);
    if (g_trayOn) Shell_NotifyIconW(NIM_MODIFY, &nd);
    else g_trayOn = Shell_NotifyIconW(NIM_ADD, &nd) != FALSE;
}

static void HotkeyUpdate() {
    UnregisterHotKey(g_msg, HKID_PANEL);
    UINT mods, vk;
    if (ParseHotkey(CfgStr(L"hotkeys.panel"), &mods, &vk) && !RegisterHotKey(g_msg, HKID_PANEL, mods, vk))
        Wh_Log(L"Settings panel hotkey unavailable (error %lu)", GetLastError());
}

static void TrayMenu() {
    static const PCWSTR keys[] = {L"general.gridOn", L"general.canvasOn", L"general.bordersOn", L"general.mouseOn"};
    HMENU m = CreatePopupMenu();
    AppendMenuW(m, MF_STRING | MF_DEFAULT, MENU_OPEN, Tr(L"Settings…", L"Configurações…"));
    AppendMenuW(m, MF_SEPARATOR, 0, nullptr);
    for (int i = 0; i < 4; i++) {
        const CfgDef* d = CfgFind(keys[i]);
        AppendMenuW(m, MF_STRING | (CfgBool(keys[i]) ? MF_CHECKED : 0), MENU_TOGGLE + i, Tr(d->en, d->pt));
    }
    if (CfgBool(L"general.canvasOn")) {
        AppendMenuW(m, MF_SEPARATOR, 0, nullptr);
        AppendMenuW(m, MF_STRING | (g_viewLocked ? MF_CHECKED : 0), MENU_LOCK, Tr(L"Presentation mode", L"Modo apresentação"));
    }
    if (CfgBool(L"general.gridOn")) {
        HMENU sub = CreatePopupMenu();
        for (int n = 1; n <= 3; n++) {
            wchar_t t[96];
            swprintf(t, 96, Tr(L"Bring back arrangement %d", L"Voltar ao arranjo %d"), n);
            AppendMenuW(sub, MF_STRING, MENU_ARR_LOAD + n, t);
        }
        AppendMenuW(sub, MF_SEPARATOR, 0, nullptr);
        for (int n = 1; n <= 3; n++) {
            wchar_t t[96];
            swprintf(t, 96, Tr(L"Save as arrangement %d", L"Salvar como arranjo %d"), n);
            AppendMenuW(sub, MF_STRING, MENU_ARR_SAVE + n, t);
        }
        AppendMenuW(m, MF_POPUP, (UINT_PTR)sub, Tr(L"Arrangements", L"Arranjos"));
    }
    POINT pt;
    GetCursorPos(&pt);
    SetForegroundWindow(g_msg);
    const UINT cmd = TrackPopupMenu(m, TPM_RETURNCMD | TPM_RIGHTBUTTON | TPM_NONOTIFY, pt.x, pt.y, 0, g_msg, nullptr);
    DestroyMenu(m);
    if (cmd == MENU_OPEN) Open();
    else if (cmd == MENU_LOCK) ToggleViewLock();
    else if (cmd > MENU_ARR_LOAD && cmd <= MENU_ARR_LOAD + 3)
        PostThreadMessageW(g_threadId, WM_APP_ARR, cmd - MENU_ARR_LOAD, 0);
    else if (cmd > MENU_ARR_SAVE && cmd <= MENU_ARR_SAVE + 3)
        PostThreadMessageW(g_threadId, WM_APP_ARR, cmd - MENU_ARR_SAVE, 1);
    else if (cmd >= MENU_TOGGLE && cmd < MENU_TOGGLE + 4) {
        const PCWSTR k = keys[cmd - MENU_TOGGLE];
        CfgSet(k, CfgBool(k) ? L"0" : L"1");
        ApplyAsync();
        Redraw();
    }
}

static LRESULT CALLBACK MsgProc(HWND h, UINT msg, WPARAM wp, LPARAM lp) {
    if (msg == g_taskbarCreated && g_taskbarCreated) {
        g_trayOn = false;  // o Explorer reiniciou: o ícone precisa voltar
        TrayUpdate();
        return 0;
    }
    switch (msg) {
        case WM_P_OPEN:
            Open();
            return 0;
        case WM_HOTKEY:
            if (wp == HKID_PANEL) Open();
            return 0;
        case WM_P_TRAY:
            if (LOWORD(lp) == WM_LBUTTONUP) Open();
            else if (LOWORD(lp) == WM_RBUTTONUP || LOWORD(lp) == WM_CONTEXTMENU) TrayMenu();
            return 0;
        case WM_P_NOTIFY: {
            // a short notification by the tray icon: presentation mode (wp 0/1) or an arrangement (wp 10 + kind)
            if (!g_trayOn) return 0;
            NOTIFYICONDATAW nd{};
            nd.cbSize = sizeof(nd);
            nd.hWnd = g_msg;
            nd.uID = TRAY_ID;
            nd.uFlags = NIF_INFO;
            nd.dwInfoFlags = NIIF_INFO | NIIF_NOSOUND;
            if (wp >= 10) {
                wchar_t title[64];
                swprintf(title, 64, Tr(L"Arrangement %d", L"Arranjo %d"), (int)lp);
                wcsncpy(nd.szInfoTitle, title, 63);
                wcsncpy(nd.szInfo, wp == 11 ? Tr(L"Saved.", L"Salvo.")
                                   : wp == 14 ? Tr(L"Could not be saved.", L"Não foi possível salvar.")
                                   : wp == 12 ? Tr(L"Windows put back in place.", L"Janelas de volta ao lugar.")
                                              : Tr(L"Nothing saved in this one yet.", L"Ainda não há nada salvo neste."), 255);
            } else {
                wcsncpy(nd.szInfoTitle, Tr(L"Presentation mode", L"Modo apresentação"), 63);
                wcsncpy(nd.szInfo, wp ? Tr(L"On: the view stays where it is.", L"Ligado: a visão fica parada.")
                                      : Tr(L"Off: the view moves again.", L"Desligado: a visão volta a se mover."), 255);
            }
            Shell_NotifyIconW(NIM_MODIFY, &nd);
            return 0;
        }
        case WM_P_SETTINGS:
            TrayUpdate();
            HotkeyUpdate();
            Redraw();
            return 0;
        case WM_P_CAPTURED: {
            if (wp == 2) {  // todas as teclas soltas: o gancho sai
                if (g_capDone) EndCaptureHook();
                return 0;
            }
            std::wstring* res = (std::wstring*)lp;
            const int idx = g_capture;
            g_capture = -1;
            if (idx >= 0 && wp == 1 && res) Set(idx, *res);
            else if (idx >= 0 && wp == 3) Set(idx, L"");
            delete res;
            Redraw();
            return 0;
        }
        case WM_P_EXIT:
            g_exiting = true;
            if (g_wnd) DestroyWindow(g_wnd);
            PostQuitMessage(0);
            return 0;
    }
    return DefWindowProcW(h, msg, wp, lp);
}

static void PickFonts() {
    IDWriteFontCollection* col = nullptr;
    if (FAILED(g_dw->GetSystemFontCollection(&col, FALSE)) || !col) return;
    UINT32 i;
    BOOL ex = FALSE;
    col->FindFamilyName(L"Segoe UI Variable Text", &i, &ex);
    if (!ex) g_uiFont = L"Segoe UI";
    ex = FALSE;
    col->FindFamilyName(L"Segoe Fluent Icons", &i, &ex);
    if (!ex) g_iconFont = L"Segoe MDL2 Assets";
    col->Release();
}

static DWORD WINAPI ThreadProc(LPVOID) {
    SetThreadDpiAwarenessContext(DPI_AWARENESS_CONTEXT_PER_MONITOR_AWARE_V2);
    const HRESULT com = CoInitializeEx(nullptr, COINIT_APARTMENTTHREADED);  // ícone na barra e diálogos de arquivo
    Gdiplus::GdiplusStartupInput gi;
    ULONG_PTR gdipToken = 0;
    Gdiplus::GdiplusStartup(&gdipToken, &gi, nullptr);
    D2D1CreateFactory(D2D1_FACTORY_TYPE_SINGLE_THREADED, __uuidof(ID2D1Factory), nullptr, (void**)&g_d2d);
    DWriteCreateFactory(DWRITE_FACTORY_TYPE_SHARED, __uuidof(IDWriteFactory), (IUnknown**)&g_dw);
    if (g_dw) PickFonts();
    g_icon = MakeIcon(GetSystemMetricsForDpi(SM_CXSMICON, GetDpiForSystem()) >= 24 ? 32 : 16);
    g_iconBig = MakeIcon(256);  // grande e nítido: a barra de tarefas e as docks reduzem sem borrar

    HINSTANCE hi = THIS_INSTANCE;
    WNDCLASSW wc{};
    wc.lpfnWndProc = MsgProc;
    wc.hInstance = hi;
    wc.lpszClassName = L"EndlessDesktopTray";
    RegisterClassW(&wc);
    WNDCLASSEXW pc{sizeof(pc)};
    pc.lpfnWndProc = WndProc;
    pc.hInstance = hi;
    pc.hCursor = LoadCursorW(nullptr, IDC_ARROW);
    pc.hIcon = g_iconBig;  // a barra de tarefas e as docks que leem o ícone da classe também veem o do mod
    pc.hIconSm = g_icon;
    pc.lpszClassName = L"EndlessDesktopPanel";
    RegisterClassExW(&pc);
    g_msg = CreateWindowExW(0, wc.lpszClassName, L"", WS_POPUP, 0, 0, 0, 0, nullptr, nullptr, hi, nullptr);
    g_taskbarCreated = RegisterWindowMessageW(L"TaskbarCreated");
    if (g_msg && g_d2d && g_dw) {
        TrayUpdate();
        HotkeyUpdate();
        MSG msg;
        while (GetMessageW(&msg, nullptr, 0, 0) > 0) {
            TranslateMessage(&msg);
            DispatchMessageW(&msg);
        }
    }
    if (g_wnd) DestroyWindow(g_wnd);
    EndCaptureHook();
    if (g_trayOn) {
        NOTIFYICONDATAW nd{};
        nd.cbSize = sizeof(nd);
        nd.hWnd = g_msg;
        nd.uID = TRAY_ID;
        Shell_NotifyIconW(NIM_DELETE, &nd);
        g_trayOn = false;
    }
    if (g_msg) {
        UnregisterHotKey(g_msg, HKID_PANEL);
        DestroyWindow(g_msg);
        g_msg = nullptr;
    }
    UnregisterClassW(L"EndlessDesktopTray", hi);
    UnregisterClassW(L"EndlessDesktopPanel", hi);
    DropTarget();
    if (g_dw) { g_dw->Release(); g_dw = nullptr; }
    if (g_d2d) { g_d2d->Release(); g_d2d = nullptr; }
    if (g_icon) { DestroyIcon(g_icon); g_icon = nullptr; }
    if (g_iconBig) { DestroyIcon(g_iconBig); g_iconBig = nullptr; }
    Gdiplus::GdiplusShutdown(gdipToken);
    if (SUCCEEDED(com)) CoUninitialize();
    return 0;
}

void Start() {
    if (g_thr) return;
    g_exiting = false;
    g_thr = CreateThread(nullptr, 0, ThreadProc, nullptr, 0, &g_tid);
}

void Stop() {
    if (!g_thr) return;
    // espera a janela de mensagens existir para pedir a saída (ou a thread terminar sozinha)
    while (!g_msg && WaitForSingleObject(g_thr, 20) == WAIT_TIMEOUT) {
    }
    if (g_msg) PostMessageW(g_msg, WM_P_EXIT, 0, 0);
    WaitForSingleObject(g_thr, INFINITE);
    CloseHandle(g_thr);
    g_thr = nullptr;
    g_tid = 0;
}

// as configurações mudaram: o ícone, o atalho e o painel aberto se atualizam
void SettingsChanged() {
    if (g_msg) PostMessageW(g_msg, WM_P_SETTINGS, 0, 0);
}

// para a engrenagem da visão afastada
void RequestOpen() {
    if (g_msg) PostMessageW(g_msg, WM_P_OPEN, 0, 0);
}

}  // namespace panel

static void NotifyViewLock(bool on) {
    if (panel::g_msg) PostMessageW(panel::g_msg, panel::WM_P_NOTIFY, on ? 1 : 0, 0);
}

static void NotifyArrangement(int kind, int slot) {
    if (panel::g_msg) PostMessageW(panel::g_msg, panel::WM_P_NOTIFY, 10 + kind, slot);
}


// The last run ended with windows moved off every screen (a crash or a killed process): they are put back on
// the primary monitor. Only when the endless desktop will not bring them back itself, which it does when it is on
// and the view was away from the start.
static BOOL CALLBACK RescueProc(HWND h, LPARAM lp) {
    if (!IsWindowVisible(h) || IsIconic(h) || GetWindow(h, GW_OWNER)) return TRUE;
    const LONG_PTR st = GetWindowLongPtrW(h, GWL_STYLE), ex = GetWindowLongPtrW(h, GWL_EXSTYLE);
    if (!(st & WS_CAPTION) || (ex & WS_EX_TOOLWINDOW)) return TRUE;
    BOOL cloaked = FALSE;
    DwmGetWindowAttribute(h, DWMWA_CLOAKED, &cloaked, sizeof(cloaked));
    if (cloaked) return TRUE;
    RECT r{};
    if (!GetWindowRect(h, &r) || MonitorFromRect(&r, MONITOR_DEFAULTTONULL) || IsHungAppWindow(h)) return TRUE;
    int& n = *(int*)lp;
    MONITORINFO mi{sizeof(mi)};
    GetMonitorInfoW(MonitorFromPoint(POINT{0, 0}, MONITOR_DEFAULTTOPRIMARY), &mi);
    const RECT& wa = mi.rcWork;
    const int step = (n++ % 8) * 40;
    int x = wa.left + 48 + step, y = wa.top + 48 + step;
    if (x + (r.right - r.left) > wa.right) x = std::max<int>(wa.left, wa.right - (r.right - r.left));
    if (y + (r.bottom - r.top) > wa.bottom) y = std::max<int>(wa.top, wa.bottom - (r.bottom - r.top));
    SetWindowPos(h, nullptr, x, y, 0, 0, SWP_NOSIZE | SWP_NOZORDER | SWP_NOACTIVATE | SWP_ASYNCWINDOWPOS);
    return TRUE;
}

static void RescueParkedWindows() {
    if (!Wh_GetIntValue(L"parked", 0)) return;
    if (CfgInt(L"general.canvasOn") && Wh_GetIntValue(L"offset", 0) != 0) return;  // the endless desktop adopts them
    int n = 0;
    EnumWindows(RescueProc, (LPARAM)&n);
    Wh_Log(L"The last run did not end cleanly: %d window(s) outside every screen put back on the primary monitor", n);
    Wh_SetIntValue(L"parked", 0);
}

BOOL WhTool_ModInit() {
    Wh_Log(L"Endless Desktop " WH_MOD_VERSION L" loaded");
    CfgReload();
    RescueParkedWindows();
    if (!CoreStart()) return FALSE;
    panel::Start();
    return TRUE;
}

void WhTool_ModSettingsChanged() {
    ApplySettings();
}

void WhTool_ModUninit() {
    Wh_Log(L"Shutting down (update, turned off or a change in Windhawk)");
    testwin::CloseAll();
    panel::Stop();
    ApplyWait();
    CoreStop();
    // window classes of the grid thread (its windows are gone once the thread has ended)
    UnregisterClassW(L"EndlessDesktop_Border", THIS_INSTANCE);
    UnregisterClassW(L"EndlessDesktop_RadialRing", THIS_INSTANCE);
    UnregisterClassW(L"EndlessDesktop_RadialPreview", THIS_INSTANCE);
    Wh_Log(L"Shut down");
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